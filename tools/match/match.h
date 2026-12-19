/* match.exe internals (docs/match.md): the library sev2match (every .c here but main.c), shared with the tests.
 *
 *   unit.c     unit -> module, the rewritten command line, the precompiled header, the compile
 *   compare.c  the object's functions against the target's: bytes, relocations, referents, statuses
 *   annot.c    the // match: annotations of the unit and of the headers it read
 *   view.c     names of target addresses, --diff and --disasm listings, instruction similarity */
#pragma once
#include "sev2/base.h"
#include "sev2/coff.h"
#include "sev2/config.h"
#include "sev2/disasm.h"
#include "sev2/map.h"
#include "sev2/pathmap.h"
#include "sev2/pdbtab.h"
#include "sev2/pe.h"
#include "sev2/str.h"
#include "sev2/vec.h"

/* ---- context: the target, its tables, the configuration ------------------------------------------------------- */

typedef struct {
    const char *root; /* repository root */
    char *src_dir;    /* root\src */
    char *build_dir;  /* root\build */
    Config local;
    char *vc9;        /* local.json "vc9" */
    PathMap paths;
    PdbTables tabs;
    bool have_tabs;
    Pe pe;
    bool have_pe;
    PeRelocs relocs;
    PeImport *imports;
    size_t nimports;
    U32Map import_by_iat; /* IAT slot va -> index into imports */
    StrMap ldata_modules; /* name of an internal-linkage global -> the number of modules that have one */
    U32Map ilt_first;     /* procedure va -> the first incremental-link thunk that jumps to it */
    U32Map ilt_count;     /* procedure va -> how many thunks jump to it */
    Disasm *dis;
    bool keep;    /* --keep: leave the scratch folders */
    bool verbose; /* --verbose: compile output even on success */
} Ctx;

/* Loads config, path rewrites and, when asked, the target and the PDB tables. Errors leave err_msg set. */
bool ctx_open(Ctx *c, bool need_target);
void ctx_close(Ctx *c);

/* ---- names ----------------------------------------------------------------------------------------------------- */

/* The undecorated name of a decorated symbol, as the PDB's procedure and data records spell it: "Class::Method"
 * for a C++ name, the bare name for a C name ("_foo" -> "foo", "_foo@8" -> "foo", "@foo@8" -> "foo"). */
char *undecorate_name(const char *decorated);
/* The full undecorated declaration (UnDecorateSymbolName, complete), or a copy of the name. */
char *undecorate_full(const char *decorated);

/* ---- the command line (unit.c) -------------------------------------------------------------------------------- */

typedef struct {
    StrList args;   /* every argument after the program name, rewritten, in the original order */
    char *cwd;      /* the rewritten working directory */
    char *source;   /* the rewritten source path */
    int i_fo, i_fd, i_fp; /* indexes into args of -Fo, -Fd, -Fp (-1: absent) */
    char *pch_header;     /* the -Yu/-Yc header, or NULL */
    bool yc, yu;
    char *orig_fp;  /* the original -Fp value, or NULL */
    char *orig_fd;  /* the original -Fd value, or NULL */
    bool is_c;      /* compiled as C (-Tc or a .c source without -TP) */
} CmdLine;

/* Splits a module's `cmd` as cl does, rewrites the paths of path options with the PathMap (-I, -FI, -AI, -FU,
 * -Fe, -Fa, -FR, -Fr, -Fm, -Tp, -Tc, and the source). The outputs (-Fo, -Fd, -Fp) keep their original values here:
 * cmdline_set_outputs points them into build/. */
bool cmdline_parse(const PathMap *paths, const char *cmd, const char *cwd, const char *source, CmdLine *out);
/* Replaces the values of -Fo, -Fd and -Fp (a NULL leaves that one alone); adds -Fo/-Fd at the end when the line
 * has none. */
void cmdline_set_outputs(CmdLine *c, const char *fo, const char *fd, const char *fp);
/* The final argument list: every argument, then the extras (may be NULL), then the source. */
void cmdline_final(const CmdLine *c, const char *const *extra, size_t nextra, StrList *out);
/* As one Windows command line (program first). */
char *cmdline_join(const char *program, const StrList *args);
void cmdline_free(CmdLine *c);

/* ---- units and compiles (unit.c) ------------------------------------------------------------------------------ */

typedef struct {
    char *path;        /* absolute path of the unit (src\...) */
    char *rel;         /* relative to src\ */
    const PdbModule *mod;
    char *obj_path;    /* build\obj\<rel without extension>.obj */
    StrList read_files; /* every file the compile read (the PCH's included), absolute, lower case */
} Unit;

/* The module whose `source`, rewritten through config/paths.tsv, is the unit (case-insensitive). */
bool unit_resolve(Ctx *c, const char *unit_arg, Unit *out);
/* Every .c/.cpp under src\ that maps to a module, sorted. Files that map to none are listed in `unmapped`. */
bool unit_list_all(Ctx *c, StrList *units, StrList *unmapped);
/* Compiles the unit (the precompiled header first when the line has -Yu) into u->obj_path. A compile error prints
 * the compiler's output and returns false with err_msg "compile failed". */
bool unit_compile(Ctx *c, Unit *u);
/* --cmd: prints the PCH line (when there is one), the unit's line, the working directory and the environment. */
bool unit_print_cmd(Ctx *c, const Unit *u);
void unit_free(Unit *u);

/* ---- comparison (compare.c) ----------------------------------------------------------------------------------- */

typedef enum {
    ST_MATCH,
    ST_MATCHQ,    /* MATCH? */
    ST_REFERENT,
    ST_CRC,
    ST_DIFF,
    ST_SIZE,
    ST_MISSING,
    ST_EXTRA,
    ST_COUNT
} Status;

const char *status_name(Status s);

typedef enum { REF_OK, REF_WRONG, REF_UNRESOLVED } RefState;

typedef struct {
    u32 offset;     /* of the field, from the function's start */
    u16 type;       /* COFF_REL_I386_* */
    RefState state;
    bool content;   /* resolved by comparing the referent's content */
    u32 target;     /* what the target's field points at (after the ILT) */
    u32 ours;       /* our referent's address in the target, when it has one */
    bool has_ours;
    char *sym;      /* our symbol (decorated) */
    u32 sym_index;  /* its index in the object's symbol table */
    char *detail;   /* why it is not OK */
} RelocCheck;

typedef struct {
    const PdbFunc *pdb; /* NULL: EXTRA */
    u32 va;             /* the target's copy */
    int section;        /* our object section (1-based); 0: MISSING */
    u32 sec_offset;     /* the function's start in that section */
    u32 length;         /* our bytes (the section's, or the range up to the next function) */
    u32 expected;       /* the target's contribution size (or the procedure size) */
    const char *sym;    /* our decorated name; NULL for MISSING */
    char *name;         /* display name (the PDB's, else undecorated) */
    bool shared;        /* compiled here, the linker kept another module's copy */
    const PdbModule *owner; /* the module of the target's copy */
    Status status;
    char *detail;
    u32 ndiff, first_diff;
    double similarity;  /* 0..100, instruction-level; 100 for byte-equal */
    RelocCheck *relocs;
    size_t nrelocs;
    bool claimed;       /* an annotation claims it (match without stop/pending) */
    bool claim_failed;
    u32 hash_ours, hash_theirs; /* source path hashes of our compile and of the kept copy's module */
} FuncResult;

typedef enum {
    DATA_GLOBAL, /* a global of the module: a data record of the PDB */
    DATA_RTC,    /* an -RTC1 section (.rtc$IMZ, .rtc$TMZ): a pointer to _RTC_InitBase or _RTC_Shutdown */
    DATA_VTABLE, /* a vtable (??_7...): a COMDAT of its own, one address per slot */
} DataKind;

typedef struct {
    DataKind kind;
    const PdbGlobal *pdb; /* DATA_GLOBAL: the PDB's record (NULL: none at va) */
    bool has_target;      /* va is the target's copy; false: EXTRA */
    u32 va;
    int section;          /* our object section (1-based); 0: MISSING */
    u32 sec_offset;       /* our symbol's offset in that section */
    u32 length;           /* our bytes compared (the target's size, or ours to the next symbol) */
    u32 expected;         /* the target's size */
    bool uninit;          /* ours is uninitialised data */
    const char *sym;      /* our symbol (decorated); NULL for MISSING */
    char *name;
    bool shared;          /* a global of another module (a COMDAT kept elsewhere) */
    bool auto_count;      /* counts when MATCH without an annotation: a generated global ($initializer$), or a
                           * constant a header gives every object (an internal-linkage name in several modules) */
    Status status;
    char *detail;
    RelocCheck *relocs;
    size_t nrelocs;
    bool claimed;
    bool claim_failed;
    u32 hash_ours, hash_theirs;
} DataResult;

typedef VEC(DataResult) DataResultList;

typedef struct {
    FuncResult *funcs;
    size_t nfuncs;
    u32 counts[ST_COUNT];        /* the unit's own functions */
    u32 shared_counts[ST_COUNT]; /* SHARED lines */
    bool crc_checked;            /* the CRC variant is known (docs/match.md) */
    DataResult *data;            /* the globals, then the .rtc sections */
    size_t ndata;
    u32 global_counts[ST_COUNT]; /* the unit's own globals */
    u32 rtc_counts[ST_COUNT];
    u32 vtable_counts[ST_COUNT]; /* the vtables whose kept copy is the module's */
} UnitResult;

/* Compares every function the PDB places in mod and every function of the object, then the module's globals and
 * the object's data symbols, then the object's .rtc sections and the module's. */
bool compare_unit(Ctx *c, const PdbModule *mod, const Coff *obj, UnitResult *out);
/* The module's globals: data records of the PDB, not function-local, named, whose module (or, for a record of the
 * global stream only, whose contribution's module) is mod. */
bool global_of_module(const PdbGlobal *g, i32 mod);
/* The class of a vtable's decorated name ("??_7Foo@@6B@" -> "Foo"), allocated. */
char *vtable_class(const char *decorated);
void unit_result_free(UnitResult *r);
/* The function of a result by its address ("0x..."), its PDB name or decorated name, or a short form of the name:
 * its last components ("ReadFromChunkStream", "SetTriggerTime::ReadFromChunkStream"), then the same
 * case-insensitively, then a case-insensitive substring. The first of these rules that finds anything must find
 * one function: NULL (err_msg lists the candidates) when it finds several, or when none finds any. */
FuncResult *unit_result_find(UnitResult *r, const char *name);

/* The 4 bytes the linker writes at one of our relocated fields whose referent is right (rc->state REF_OK), computed
 * from our referent: its address in the target (a procedure's through its incremental-link thunk: the only one,
 * or, when it has several, the one the target's field reaches) plus the addend stored in our object, relative to
 * the field's end for REL32. secno, sec_offset and va place the item that holds the field. False (err_msg says
 * why) for a field that has no such value. */
bool reloc_linked_value(Ctx *c, const Coff *obj, int secno, u32 sec_offset, u32 va, const RelocCheck *rc,
                        u32 *out);

/* The code length of a function (without the RTC descriptors and other data after the code). */
u32 func_code_length_target(Ctx *c, const FuncResult *f);
/* The end of the code in the target's [va, va + len): where the data its own fields point at begins. */
u32 target_code_end(Ctx *c, u32 va, u32 len);
u32 func_code_length_ours(const Coff *obj, const FuncResult *f);

/* The CRC variant of contribs.tsv (compare.c): data CRC of the object section's raw bytes. */
u32 contrib_data_crc(const u8 *data, size_t n);
/* reloc CRC as cl computes it: a code COMDAT's symbol name (no name for other sections), then the relocations in
 * runs of 10, 20, 40, ..., each run from its last to its first: the symbol's name (one of up to 8 characters as its
 * 8-byte NUL-padded name field), the offset (4 bytes) and the type (2). names[i]: the name to take for relocation
 * i, NULL (or names NULL) for its symbol's own. */
u32 contrib_reloc_crc(const Coff *obj, int secno, const char *const *names);
/* The relocation CRC that cl -ZI stores in the second aux record of a section's symbol; false when it has none. */
bool contrib_reloc_crc_stored(const Coff *obj, int secno, u32 *out);
/* The section's reloc CRC with the names the original object had where ours differ honestly: a __LINE__Var's hash
 * (translate_suffix), a __FILE__ literal's name (the target's public at its referent). va: the section's address
 * in the target. */
u32 contrib_reloc_crc_original(Ctx *c, const Coff *obj, int secno, u32 va, u32 hash_ours, u32 hash_theirs);
/* -ZI names a function's __LINE__Var static "<decorated>@<hash>", the hash a CRC-32 (0xEDB88320, init
 * 0xFFFFFFFF, no final xor) of the lower-case path of the compiled source: ours differs from the original's. */
u32 source_path_hash(const char *path);
/* name with its "@<hash_ours>" suffix replaced by "@<hash_theirs>" (allocated), or NULL when it has none. */
char *translate_suffix(const char *name, u32 hash_ours, u32 hash_theirs);
/* true when the object stores cl's relocation CRC of the section and contrib_reloc_crc gives it from our names */
bool contrib_reloc_crc_comparable(const Coff *obj, int secno);

/* ---- annotations (annot.c) ------------------------------------------------------------------------------------ */

typedef enum {
    ANNOT_MATCH,  /* `// match:` a function this source defines */
    ANNOT_DATA,   /* `// data:` a global this source defines */
    ANNOT_VTABLE, /* `// vtable:` the vtable of the class defined next */
    ANNOT_ADDR,   /* `// addr:` a function or global this source only declares */
} AnnotKind;

typedef struct {
    char *file;
    u32 line;
    u32 va;
    AnnotKind kind;
    bool stop, pending;
    char *def_name;  /* the name the next definition or declaration gives ("" when none was found) */
    char *alt_name;  /* ANNOT_ADDR: the name read as a variable's (def_name reads it as a function's), or NULL */
    u32 def_line;
} Annot;

typedef VEC(Annot) AnnotList;

/* Appends the annotations of one file; malformed ones become error lines. */
bool annot_scan(const char *path, AnnotList *out, StrList *errors);
/* Checks the annotations against the PDB and the unit's results: names, modules, claims. Appends error lines;
 * marks claimed results. Returns the number of claims that are not MATCH. */
u32 annot_check(Ctx *c, const Unit *u, AnnotList *annots, UnitResult *r, StrList *errors);
void annot_list_free(AnnotList *l);

/* ---- the byte gate and the progress report (gate.c) ----------------------------------------------------------- */

typedef struct Gate Gate;

/* A function that no source can annotate (a compiler-generated one: a name with a backquote, or no line entries
 * in the PDB) counts when it is MATCH. */
bool func_auto_counts(const PdbFunc *f);
/* A copy of the target to splice into (c needs the target). */
Gate *gate_new(Ctx *c);
/* Splices a unit's counted items: functions claimed (or func_auto_counts) and MATCH, globals claimed (or
 * auto_count) and MATCH, vtables and .rtc sections claimed and MATCH; unit_rc is run_unit's exit code for the
 * unit. */
void gate_unit(Gate *g, const Unit *u, const Coff *obj, const UnitResult *r, int unit_rc);
/* A unit that did not compile or compare. */
void gate_unit_failed(Gate *g, const char *unit, const char *why);
/* A problem of a unit that gate_unit took: a failed claim, an annotation error. */
void gate_problem(Gate *g, const char *unit, const char *why);
/* Writes the copy to build\gate\, checks its hashes against config/target.json, prints the result, writes the
 * progress report to report_path (NULL: none) and frees g. Returns 0 (PASS), 1 (FAIL) or 2 (the report failed). */
int gate_finish(Gate *g, const char *report_path);

/* ---- views (view.c) ------------------------------------------------------------------------------------------- */

/* A name for a target address: "Class::Method", "name+0x10", "\"string\"", "DLL!name", or "0x%08X". */
char *name_target(Ctx *c, u32 va);
/* --disasm: the target's code at [va, va + size) (size 0: the procedure's contribution). */
bool view_disasm(Ctx *c, u32 va, u32 size);
/* --diff: ours against the target's, side by side. */
bool view_diff(Ctx *c, const Coff *obj, const FuncResult *f);
/* Instruction-level similarity in percent of two code ranges (relocated fields masked by the given masks). */
double code_similarity(Ctx *c, const u8 *a, const u8 *amask, u32 alen, const u8 *b, const u8 *bmask, u32 blen,
                       u32 va);
