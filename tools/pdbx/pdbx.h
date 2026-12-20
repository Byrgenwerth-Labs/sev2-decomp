/* pdbx: the target's PDB read into memory (pdb.c, tpi.c), written as the tables of docs/pdb-tables.md
 * (extract.c), and the lookup commands that read the tables back (query.c, skeleton.c, header.c).
 *
 * Everything read from the PDB is bounds-checked: a malformed record fails the extraction with the stream and the
 * offset ("stream 15 (module 12 Asura_Volume.obj): offset 0x1A4: S_GPROC32 truncated"), never a crash. */
#pragma once
#include <stdio.h>
#include <string.h>

#include "sev2/base.h"
#include "sev2/map.h"
#include "sev2/msf.h"
#include "sev2/pe.h"
#include "sev2/str.h"
#include "sev2/tsv.h"
#include "sev2/vec.h"

/* ---- arena: many small strings freed together ------------------------------------------------------------------ */
typedef struct ArenaBlock ArenaBlock;
typedef struct {
    ArenaBlock *head;
} Arena;

void *arena_alloc(Arena *a, size_t n);
char *arena_strdup(Arena *a, const char *s);
char *arena_strndup(Arena *a, const char *s, size_t n);
char *arena_printf(Arena *a, const char *fmt, ...);
void arena_free(Arena *a);

/* Text from the PDB as UTF-8: s itself when it is valid UTF-8 (the usual case: ASCII), else a copy read as
 * Windows-1252. */
const char *text_utf8(Arena *a, const char *s);

/* ---- a bounds-checked little-endian reader over one record or stream ------------------------------------------
 * A read past the end sets `bad` (sticky) and returns 0 or ""; the caller checks `bad` once per record. */
typedef struct {
    const u8 *p;
    u32 size, pos;
    bool bad;
} Rd;

static inline Rd rd_make(const u8 *p, u32 size) {
    Rd r = {p, size, 0, false};
    return r;
}
static inline bool rd_has(const Rd *r, u32 n) { return !r->bad && n <= r->size - r->pos; }
static inline u8 rd_u8(Rd *r) {
    if (!rd_has(r, 1)) return r->bad = true, (u8)0;
    return r->p[r->pos++];
}
static inline u16 rd_u16(Rd *r) {
    if (!rd_has(r, 2)) return r->bad = true, (u16)0;
    u16 v = (u16)(r->p[r->pos] | r->p[r->pos + 1] << 8);
    r->pos += 2;
    return v;
}
static inline u32 rd_u32(Rd *r) {
    if (!rd_has(r, 4)) return r->bad = true, 0u;
    const u8 *q = r->p + r->pos;
    r->pos += 4;
    return (u32)q[0] | (u32)q[1] << 8 | (u32)q[2] << 16 | (u32)q[3] << 24;
}
static inline void rd_skip(Rd *r, u32 n) {
    if (!rd_has(r, n)) {
        r->bad = true;
        r->pos = r->size;
        return;
    }
    r->pos += n;
}
/* A NUL-terminated string inside the buffer (a view into it); "" and bad when there is no NUL before the end. */
const char *rd_str(Rd *r);

/* A numeric leaf (a value below 0x8000, or LF_CHAR .. LF_UQUADWORD, the reals and the rest). */
typedef struct {
    u16 leaf;     /* 0: an immediate value */
    bool integer; /* an integer: u (and i, when is_signed) */
    bool is_signed;
    u64 u;
    i64 i;
    double d; /* the reals */
} CvNum;

bool rd_num(Rd *r, CvNum *n); /* false (and bad) for an unknown leaf */
u64 cvnum_u64(const CvNum *n);
void cvnum_print(StrBuf *sb, const CvNum *n); /* decimal (signed when the leaf is), %.17g for reals */

const char *cv_reg_name(u16 reg);   /* x86 CV_HREG_e: "ebp"; "reg<N>" for unknown ones (a static buffer) */
const char *cv_callconv(u8 cc);     /* CV_call_e: "__cdecl", "__thiscall", ...; NULL for an unknown value */
const char *cv_leaf_name(u16 leaf); /* lower-case LF_ name without the prefix: "class"; NULL when unknown */
const char *cv_language(u32 lang);  /* CV_CFL_LANG: "c", "c++", "masm", "cvtres", "link"...; NULL when unknown */
const char *cv_sym_name(u16 type);  /* "S_GPROC32", ... or NULL */

/* Field attributes (CV_fldattr_t) and method properties as words: "public virtual intro pure static". */
void cv_attr_text(StrBuf *sb, u16 attr);

/* ---- the type stream (tpi.c) ------------------------------------------------------------------------------------ */
typedef struct {
    u16 leaf;
    u16 len; /* bytes after the leaf */
    u32 off; /* stream offset of the bytes after the leaf */
} TpiRec;

typedef struct {
    u8 *data; /* the stream (owned) */
    u32 size;
    u32 ti_min, ti_max;
    u32 nrecs;
    TpiRec *recs;
    char **names;    /* memoised tpi_name */
    char **prims;    /* memoised tpi_name of the primitives (0x1000 entries) */
    u32 *complete;   /* per record: the complete definition of a forward-declared udt (0 if none) */
    u8 *busy;        /* per record: being printed (cycle guard) */
    Arena arena;
    u32 nbad;        /* references to missing or malformed records met while printing */
} Tpi;

bool tpi_load(Tpi *t, u8 *data, u32 size, const char *what); /* takes data */
void tpi_free(Tpi *t);
const TpiRec *tpi_rec(const Tpi *t, u32 ti); /* NULL for a primitive or a missing index */
Rd tpi_body(const Tpi *t, const TpiRec *rec);
const char *tpi_name(Tpi *t, u32 ti);                  /* the C++ type name ("const char *"), memoised */
char *tpi_decl(Tpi *t, u32 ti, const char *name);      /* "char *(*name)[4]": allocated */
u64 tpi_size(Tpi *t, u32 ti);                          /* bytes; 0 when unknown */
u32 tpi_complete(const Tpi *t, u32 ti);                /* the complete definition of a forward reference, else ti */
bool tpi_is_fwdref(const Tpi *t, u32 ti);
u32 tpi_strip_modifiers(const Tpi *t, u32 ti, u16 *cv); /* the type under LF_MODIFIERs; *cv gets their bits */

typedef struct {
    u16 leaf; /* LF_CLASS, LF_STRUCTURE, LF_UNION, LF_ENUM, LF_INTERFACE */
    u16 count, prop;
    u32 fields, derived, vshape, utype;
    u64 size;
    const char *name, *unique; /* unique: "" when absent */
} TpiUdt;
bool tpi_udt(const Tpi *t, u32 ti, TpiUdt *out);

typedef struct {
    bool member; /* LF_MFUNCTION */
    u32 ret, cls, this_ti, args;
    u8 cc, attr;
    u16 nparams;
    i32 this_adjust;
} TpiProc;
bool tpi_proc(const Tpi *t, u32 ti, TpiProc *out);
bool tpi_args(const Tpi *t, u32 arglist, U32Vec *out);
bool tpi_this_const(const Tpi *t, const TpiProc *p); /* a const member function: `this` points to const */

typedef struct {
    u16 leaf;
    u16 attr;     /* CV_fldattr_t */
    u32 type;     /* member, base, method, nested type, vfptr type */
    u32 vbptr;    /* LF_VBCLASS, LF_IVBCLASS: the vbptr's type */
    CvNum offset; /* member or base offset, enumerator value, vbptr offset */
    CvNum vbind;  /* virtual base index */
    bool has_vtoff;
    u32 vtoff;    /* an introducing virtual's vtable offset */
    u16 count;    /* LF_METHOD: overloads */
    const char *name;
} TpiField;

typedef bool (*TpiFieldFn)(void *ctx, const TpiField *f);
/* Every entry of a field list, following LF_INDEX continuations; LF_METHOD is reported once (count, mlist in
 * type), its overloads come from tpi_methods. False + err on a malformed list or when fn returns false. */
bool tpi_fields(Tpi *t, u32 fieldlist, TpiFieldFn fn, void *ctx);

typedef struct {
    u16 attr;
    u32 type;
    bool has_vtoff;
    u32 vtoff;
} TpiMethod;
typedef VEC(TpiMethod) TpiMethodVec;
bool tpi_methods(const Tpi *t, u32 mlist, TpiMethodVec *out);

/* types.tsv's `detail` cell for a record */
void tpi_detail(Tpi *t, u32 ti, StrBuf *sb);

/* ---- the PDB (pdb.c) -------------------------------------------------------------------------------------------- */
enum { PROC_GPROC, PROC_LPROC, PROC_THUNK };
enum { DATA_GDATA, DATA_LDATA, DATA_GTHREAD, DATA_LTHREAD };
enum {
    LOC_BPREL,
    LOC_REGREL,
    LOC_REGISTER,
    LOC_BLOCK,
    LOC_END,
    LOC_LABEL,
    LOC_CONSTANT,
    LOC_UDT,
    LOC_LDATA,
    LOC_FRAMECOOKIE,
    LOC_CALLSITE,
};
extern const char *const PROC_KIND_NAMES[];
extern const char *const DATA_KIND_NAMES[];
extern const char *const LOC_KIND_NAMES[];

typedef struct {
    char name[9];
    u32 rva, vsize, characteristics;
} PdbSection;

typedef struct {
    u32 index;
    const char *obj_path; /* the DBI module name */
    const char *library;  /* the DBI object file name when it differs from the module name (a .lib), else "" */
    const char *object;   /* basename of obj_path */
    u16 stream;           /* 0xFFFF: none */
    u16 flags;
    u32 sym_bytes, c11_bytes, c13_bytes;
    u32 nfiles; /* from the file info substream */
    /* S_ENVBLOCK */
    const char *source, *cwd, *compiler, *cmd, *module_pdb;
    bool has_env;
    /* S_COMPILE3 or S_COMPILE2 */
    bool has_compile;
    char fe_ver[48], be_ver[48];
    u32 cflags;
    u16 machine;
    const char *compiler_string;
    u32 nprocs;
} PdbModule;

typedef struct {
    u32 va; /* 0 when the section is unknown */
    u16 section;
    u32 offset, size, characteristics;
    u16 mod;
    u32 data_crc, reloc_crc;
    bool has_isect;
    u32 isect_coff;
} PdbContrib;

typedef struct {
    u32 va;
    u16 seg;
    u32 off, flags;
    const char *name;
} PdbPublic;

typedef struct {
    u32 va;
    u16 seg;
    u32 off;
    u8 kind;
    const char *name;
    u32 type;
    i32 mod;     /* -1: only in the global symbol stream */
    u32 func_va; /* the enclosing procedure of a function-local static, else 0 */
} PdbGlobal;

typedef struct {
    u32 va;
    u16 seg;
    u32 off, size;
    u8 kind, flags;
    u8 thunk_ord;    /* S_THUNK32: 0 notype, 1 adjustor, 2 vcall, 3 pcode, 4 load */
    u16 thunk_delta; /* adjustor: the this adjustment; vcall: the vtable offset */
    const char *name;
    u32 type;
    u32 mod;
    u32 dbg_start, dbg_end;
    bool has_frame;
    u32 frame_size, frame_flags;
    u32 first_local, nlocals; /* range of Pdb.locals */
} PdbProc;

typedef struct {
    u32 proc; /* index into Pdb.procs (in record order, before sorting: see pdb_load) */
    u8 kind;
    i32 offset;
    u16 reg;
    u32 type;
    const char *name;
    u16 depth;
    u32 length;
    u32 va;    /* blocks, labels, static data, call sites */
    CvNum value;
    u8 cookie; /* S_FRAMECOOKIE: 0 copy, 1 xor sp, 2 xor bp, 3 xor r13 */
} PdbLocal;

typedef struct {
    u32 va; /* the entry's address */
    u32 line;
    u8 stmt;
    u16 mod;
    const char *file;
    u32 order; /* position in the PDB, for stable sorting */
} PdbLine;

typedef struct {
    u32 va, target_va;
    u16 size;
    u8 kind; /* 0 incremental, 1 branch island */
} PdbThunk;

/* A file the module read, from the DBI file info substream (PdbFile, in the substream's order) or a DEBUG_S_FILECHKSMS
 * entry of the module (PdbChk, in the subsection's order). */
typedef struct {
    u32 mod;
    const char *name;
} PdbFile;

typedef struct {
    u32 mod;
    const char *name;
    u8 kind; /* CV_FILE_CHECKSUM_TYPE: 0 none, 1 MD5, 2 SHA1, 3 SHA256 */
    u8 size;
    const u8 *sum; /* size bytes, in the arena */
} PdbChk;

typedef VEC(PdbModule) PdbModuleVec;
typedef VEC(PdbContrib) PdbContribVec;
typedef VEC(PdbPublic) PdbPublicVec;
typedef VEC(PdbGlobal) PdbGlobalVec;
typedef VEC(PdbProc) PdbProcVec;
typedef VEC(PdbLocal) PdbLocalVec;
typedef VEC(PdbLine) PdbLineVec;
typedef VEC(PdbThunk) PdbThunkVec;
typedef VEC(PdbFile) PdbFileVec;
typedef VEC(PdbChk) PdbChkVec;

typedef struct {
    u32 type;
    u64 count;
} SymCount;

typedef struct {
    Msf msf;
    PdbInfo info;
    Arena arena;
    u32 image_base;
    u16 dbi_machine;
    u32 dbi_age;
    u16 gsi_stream, psi_stream, symrec_stream;
    u32 contrib_version;
    u32 nsecmap;
    PdbSection *sections;
    u32 nsections;
    PdbModuleVec modules;
    PdbContribVec contribs;
    PdbPublicVec publics;
    PdbGlobalVec globals;
    PdbProcVec procs; /* sorted by address after pdb_load */
    PdbLocalVec locals;
    PdbLineVec lines; /* sorted by address after pdb_load */
    PdbThunkVec thunks;
    PdbFileVec files; /* file info substream: every module's files, module by module */
    PdbChkVec chks;   /* every module's DEBUG_S_FILECHKSMS entries, module by module */
    Tpi tpi;
    u8 *names; /* the /names stream */
    u32 names_size;
    u8 *symrec;
    u32 symrec_size;
    /* record counts: every symbol record type met in the module streams, and those left unread inside a
     * procedure or at module scope */
    U32Map sym_counts, unread_in_proc, unread_at_module;
    u64 symrec_pub32; /* S_PUB32 records in the symbol record stream (live and dead) */
    StrMap chk_files; /* the distinct file names of every module's DEBUG_S_FILECHKSMS */
    u64 ndup_lines;
} Pdb;

bool pdb_load(Pdb *p, const char *path, u32 image_base);
void pdb_free(Pdb *p);
bool pdb_va(const Pdb *p, u16 seg, u32 off, u32 *va); /* false when seg is not a section */
u64 pdb_sym_count(const Pdb *p, u16 type);

/* ---- tables (extract.c) ----------------------------------------------------------------------------------------- */
extern const char *const PDBX_TABLES[]; /* the table names without ".tsv", NULL-terminated */

/* Reads the PDB and the exe and writes every table to out_dir; prints the counts and the time to `report` (NULL:
 * quiet). */
bool pdbx_extract(const char *pdb_path, const char *exe_path, const char *out_dir, FILE *report);
/* True when every table exists and is newer than each input (the PDB, the exe, pdbx.exe). */
bool pdbx_tables_fresh(const char *out_dir, const char *const *inputs, size_t ninputs);

/* ---- cross references (xref.c) ------------------------------------------------------------------------------------ */
typedef struct {
    u64 rows;
    u64 nrefs[4];     /* calls, jumps, addresses in code, addresses in data */
    u64 undecoded;    /* procedures whose code stopped decoding before its end */
    u64 unreadable;   /* procedures with no file-backed code */
} XrefStats;

/* The references of the image to procedures (their entry or an ILT thunk) and to data symbols, as the rows of xrefs.tsv
 * written to w. Needs the sorted globals, so it runs after write_globals. */
bool xref_build(Pdb *p, const Pe *pe, TsvWriter *w, XrefStats *st);

/* ---- lookups (query.c, skeleton.c) ------------------------------------------------------------------------------ */
typedef struct {
    char *dir;
    const char *exe; /* target exe path, for lift and skeleton --lift */
    Tsv t[16];
    bool loaded[16];
} Tables;

enum {
    T_MODULES,
    T_FUNCTIONS,
    T_PUBLICS,
    T_GLOBALS,
    T_CONTRIBS,
    T_THUNKS,
    T_LOCALS,
    T_LINES,
    T_TYPES,
    T_MEMBERS,
    T_VTABLES,
    T_SECTIONS,
    T_FILES,
    T_XREFS,
    T_COUNT
};

/* The table, loaded on first use; fatal when it cannot be read. */
const Tsv *tables_get(Tables *ts, int which);
/* The cell of `column` in row `row`; fatal when the table has no such column. */
const char *tcell(const Tsv *t, size_t row, const char *column);
int tcol(const Tsv *t, const char *column);

/* case-insensitive glob ('*', '?') when the pattern has one, else a case-insensitive substring */
bool name_matches(const char *pattern, const char *s);

int cmd_func(Tables *ts, int argc, char **argv);
int cmd_module(Tables *ts, int argc, char **argv);
int cmd_type(Tables *ts, int argc, char **argv);
int cmd_find(Tables *ts, const char *arg);
int cmd_skeleton(Tables *ts, int argc, char **argv);
int cmd_header(Tables *ts, int argc, char **argv);
int cmd_header_bank(Tables *ts, int argc, char **argv);
/* pick (pick.c), xref (xrefcmd.c), lift (lift.c) and header (header.c) take their own options: argv[0] is the first
 * argument after the command. */
int cmd_pick(Tables *ts, int argc, char **argv);
/* Parses a --busy file's text into lower-case .obj names and normalised header paths (exposed for tests). */
void pick_parse_busy_text(const char *text, size_t len, const char *repo, StrMap *objs, StrMap *hdrs);
int cmd_xref(Tables *ts, int argc, char **argv);
int cmd_lift(Tables *ts, int argc, char **argv);
int cmd_place(Tables *ts, int argc, char **argv);
int cmd_linecheck(Tables *ts, int argc, char **argv);
int cmd_linealign(Tables *ts, int argc, char **argv);
int cmd_stop(Tables *ts, int argc, char **argv);
int cmd_data(Tables *ts, int argc, char **argv);
/* True when `a` and `b` are byte-identical with ASCII whitespace stripped (token-stream neutrality check). */
bool linealign_tokens_equal(const char *a, size_t alen, const char *b, size_t blen);

typedef struct {
    bool applied;
    u32 annot_line;  /* 1-based line of // match: or // data: in the original file */
    u32 stop_line;   /* 1-based line where // stop: is inserted (or removed for --lift) */
    u32 blank_line;  /* 1-based line of deleted/restored blank (0 if signature joined onto '{') */
    char *method;    /* allocated description of the edit or refusal reason */
    char *stop_text; /* allocated trimmed text of inserted/removed // stop: line */
} StopPlan;

void stop_plan_free(StopPlan *p);
/* Pure line-neutral stop insertion/lift (exposed for unit tests): keeps total line count and every annotated
 * function's opening/closing brace lines identical, or sets plan->applied = false and returns NULL. */
char *stop_insert_text(const char *text, size_t len, u32 va, u32 pdb_line, const char *reason, StopPlan *plan);
char *stop_lift_text(const char *text, size_t len, u32 va, StopPlan *plan);

/* Shared by the lookups: the module rows that match arg (index, object, path substring). */
void find_modules(Tables *ts, const char *arg, U32Vec *rows);
/* The rows of a table whose column `col` equals value (exact), via a linear scan. */
void rows_where(const Tsv *t, int col, const char *value, U32Vec *rows);
/* The rows whose column `col` (a hex number, the table sorted by it) equals value: [*first, *first + *count). */
void group_rows(const Tsv *t, int col, const char *value, u32 *first, u32 *count);
/* The module's globals: its own data records and those only in the global stream whose contribution is the
 * module's. */
void module_globals(Tables *ts, const char *mod, U32Vec *rows);
/* The module's functions (no thunks) in source-line order: its own source first, then other files, then those
 * without line entries. */
void module_functions_by_line(Tables *ts, u32 mod_row, U32Vec *rows);

/* ---- drafts (skeleton.c, header.c): text written line by line, functions on their original lines -------------- */
typedef struct {
    StrBuf out;
    u32 line; /* the number of the next line written (1-based) */
} Writer;

void put_line(Writer *w, const char *fmt, ...);
void pad_to(Writer *w, u32 line); /* blank lines until `line` is the next one */
/* The function of functions.tsv row fr as a definition's first line, with the parameter names of its frame records;
 * in_class: the last name component (a constructor's without template arguments), for a body inside its class. */
char *draft_signature(Tables *ts, u32 fr, bool c_lang, bool in_class);
/* Its body: the opening brace on the next line, the locals in their blocks, `// +0x0010` markers on the lines that
 * have code, the closing brace on its last line (or later, with a note, when the text has passed it). */
void draft_body(Tables *ts, Writer *w, u32 fr);

/* ---- lifter (lift.c): VC9 -Od machine code -> C++ body drafts --------------------------------------------------- */
typedef struct LiftCtx LiftCtx;

typedef struct {
    u32 line;        /* original source line (0 if unmapped) */
    int indent;      /* nesting depth inside function body */
    bool is_comment; /* true for unrecognised instruction comment */
    char *text;
} LiftStmt;

typedef struct {
    bool ok;
    bool full;            /* true when zero unrecognised instructions remain in the body */
    u32 body_bytes;       /* code bytes between prologue (dbg_start) and epilogue (dbg_end) */
    u32 insn_total;       /* body instructions examined */
    u32 insn_unrec;       /* body instructions not recognised */
    char *init_list;      /* constructor member initializer list (without leading ": "), or NULL */
    VEC(LiftStmt) stmts;
    U32Vec skip_blocks;   /* locals.tsv block start offsets suppressed (e.g. collapsed assert blocks) */
    U32Vec inline_locals; /* locals.tsv row indices declared inline at their constructor call */
} LiftResult;

LiftCtx *lift_open(Tables *ts);
void lift_close(LiftCtx *lc);
bool lift_function(LiftCtx *lc, u32 func_row, LiftResult *out);
void lift_result_free(LiftResult *r);
/* Writes a lifted body into w, keeping statements on their original lines and locals in their scopes. */
void draft_body_lifted(Tables *ts, Writer *w, u32 fr, const LiftResult *lr);
/* Whether a function is considered trivial for --all-trivial (hand-written, empty or <= 32 body bytes). */
bool lift_is_trivial(const Tsv *funcs, u32 fr);
/* A draft of one header (header.c, docs/pdbx.md "header"): file is a path as files.tsv has it. */
void header_draft(Tables *ts, const char *file, StrBuf *out);
/* The project headers with their counts, most procedures first; pattern NULL: all. */
void header_list(Tables *ts, const char *pattern, StrBuf *out);

/* ---- types (query.c) --------------------------------------------------------------------------------------------- */
/* Called for each method and nested type of a class being written; true when it wrote the entry itself. */
typedef bool (*UdtHook)(void *ctx, Writer *w, u32 member_row, int depth);
typedef struct {
    UdtHook hook;
    void *ctx;
    bool declaration_order; /* the overloads of a method in declaration order: the reverse of the PDB's method list */
    bool short_name;        /* a nested type's own name ("enum STATE {"; "enum {" for <unnamed-tag>) */
    bool no_compgen;        /* without the compiler-generated methods (copy constructors, __vecDelDtor) */
} UdtOptions;
bool is_udt_kind(const char *kind);
i64 type_row(const Tsv *types, const char *ti_hex); /* the types.tsv row of a type index, or -1 */
/* The members.tsv rows of a class's field list, in the PDB's order or with overloads in declaration order. */
void udt_rows(Tables *ts, u32 row, bool declaration_order, U32Vec *rows);
/* Resolves which complete definition among `cands` (rows in types.tsv) module `mod_row` (row in modules.tsv) saw,
 * using the module's locals, globals, methods, and enclosing UDT layouts, falling back to the latest merged
 * definition. Sets *chosen_out to the winning types.tsv row; if evidence_out is non-NULL, sets it to an allocated
 * description of the evidence used. */
bool type_resolve_for_module(Tables *ts, const U32Vec *cands, u32 mod_row, u32 *chosen_out, char **evidence_out);
/* A class, struct, union or enum (types.tsv row) as `pdbx.exe type` prints it, indented by depth levels; opt NULL:
 * as the PDB has it, no hook. */
void udt_write(Tables *ts, u32 row, Writer *w, int depth, const UdtOptions *opt);
/* Byte size of a member row's type from types.tsv (at least 1 when unknown). */
u64 udt_member_size(const Tsv *t, const Tsv *mem, u32 mem_row);
typedef void (*UdtMemberEmitFn)(void *ctx, u32 mem_row, Writer *w, int depth);
/* Emits a contiguous run of `member` rows, wrapping overlapping offset ranges in anonymous `union { ... };` and
 * grouping multi-field or shared-storage-unit bitfield union arms in anonymous `struct { ... };`. */
void udt_emit_member_run(const Tsv *t, const Tsv *mem, const U32Vec *mrows, bool in_union, Writer *w, int depth,
                         UdtMemberEmitFn emit_one, void *ctx);

/* Bank declaration helpers exposed for unit testing. */
char *bank_strip_decl_top_cv(const char *decl);
bool bank_scan_header_const_mask(const char *path, const char *cls, const char *method, size_t nparams, bool is_const,
                                 u64 *out_mask);
