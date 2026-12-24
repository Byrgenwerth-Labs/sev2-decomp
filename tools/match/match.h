/* match.exe internals (docs/match.md): the library sev2match (every .c here but main.c), shared with the tests.
 *
 *   unit.c     unit -> module, the rewritten command line, the precompiled header, the compile or its reuse
 *   deps.c     the deps records of a compile: its command line and the files it read, to tell when to compile again
 *   compare.c  the object's functions against the target's: bytes, relocations, referents, statuses
 *   annot.c    the // match: annotations of the unit and of the headers it read
 *   view.c     names of target addresses, --diff and --disasm listings, instruction similarity */
#pragma once
#include <stdio.h>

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
    u32 func_va;
    u32 va;
    char *name;
    u32 depth;
    u32 block_start;
    u32 block_len;
    u32 ordinal; /* 1-based index among statics of the same name in func_va */
} LocalStatic;

typedef struct {
    u32 func_va;
    u16 reg;    /* Capstone X86_REG_EBP or X86_REG_ESP */
    i32 offset; /* signed displacement */
    u32 size;   /* byte size (at least 1) */
} FrameLocal;

typedef struct {
    u32 func_va;
    u32 offset;
    u32 line;
} PdbLineRec;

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
    U32Map mod_has_unit;  /* module index -> 2 if its source exists under src\, 1 if not (cached) */
    bool local_statics_loaded; /* lazy-loaded ldata records from locals.tsv, in PDB declaration order */
    LocalStatic *local_statics;
    size_t nlocal_statics;
    U32Map local_statics_first; /* func_va -> first index into local_statics */
    bool frame_locals_loaded;   /* lazy-loaded bprel/regrel/framecookie ranges from locals.tsv + types.tsv */
    FrameLocal *frame_locals;
    size_t nframe_locals;
    U32Map frame_locals_first;  /* func_va -> first index into frame_locals */
    bool pdb_lines_loaded;      /* lazy-loaded C13 line entries from lines.tsv */
    bool have_pdb_lines;        /* true when lines.tsv existed and was parsed */
    PdbLineRec *pdb_lines;
    size_t npdb_lines;
    U32Map pdb_lines_first;     /* func_va -> first index into pdb_lines */
    U32Map pdb_lines_count;     /* func_va -> count of entries for func_va */
    Disasm *dis;
    bool keep;    /* --keep: leave the scratch folders */
    bool verbose; /* --verbose: compile output even on success */
    bool rebuild; /* --rebuild: compile (the precompiled header once) whatever the deps records say */
} Ctx;

/* Loads config, path rewrites and, when asked, the target and the PDB tables. Errors leave err_msg set. */
bool ctx_open(Ctx *c, bool need_target);
void ctx_close(Ctx *c);
/* Lazy-loads named ldata rows from locals.tsv (in PDB declaration order) once per context. */
void ctx_load_local_statics(Ctx *c);
/* Lazy-loads PDB named-local frame ranges (bprel, ebp/esp regrel, framecookie) from locals.tsv + types.tsv. */
void ctx_load_frame_locals(Ctx *c);
/* Lazy-loads C13 line entries from lines.tsv once per context. */
void ctx_load_pdb_lines(Ctx *c);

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

/* What a unit's compile prints: notes for stderr ("match: ..."), the compiler's output for stdout. Printed as it comes
 * when `live`; else kept until unit_log_print prints it with the unit's results, so that compiles running in parallel
 * print in unit order. */
typedef struct {
    bool err; /* stderr, else stdout */
    char *text;
} LogChunk;

typedef struct {
    bool live;
    VEC(LogChunk) chunks;
} UnitLog;

typedef struct {
    char *path;        /* absolute path of the unit (src\...) */
    char *rel;         /* relative to src\ */
    const PdbModule *mod;
    char *obj_path;    /* build\obj\<rel without extension>.obj */
    StrList read_files; /* every file the compile read (the PCH's included), absolute, lower case */
    UnitLog log;
} Unit;

/* The module whose `source`, rewritten through config/paths.tsv, is the unit (case-insensitive). */
bool unit_resolve(Ctx *c, const char *unit_arg, Unit *out);
/* True when the PDB module's source exists as a unit file under src\ (cached per module on c). */
bool unit_exists_for_module(Ctx *c, const PdbModule *m);
/* Every .c/.cpp under src\ that maps to a module, sorted. Files that map to none are listed in `unmapped`. */
bool unit_list_all(Ctx *c, StrList *units, StrList *unmapped);
/* On one thread, in unit order, before the compiles: makes the precompiled header of the unit's line current (built
 * when it is not, which the unit's log tells), so that compiles running in parallel find it ready and the output
 * does not depend on which one came first. True for a unit without one. */
bool unit_prepare(Ctx *c, Unit *u);
/* Compiles the unit (the precompiled header first when the line has -Yu) into u->obj_path, or reuses the object of
 * an earlier compile when its deps record (build\obj\<rel without extension>.deps) is current. A compile error
 * logs the compiler's output and returns false with err_msg "compile failed". Units can compile on several threads
 * at once: everything they print goes to u->log. */
bool unit_compile(Ctx *c, Unit *u);
/* Prints what u->log kept, and empties it. */
void unit_log_print(Unit *u);
/* --cmd: prints the PCH line (when there is one), the unit's line, the working directory and the environment. */
bool unit_print_cmd(Ctx *c, const Unit *u);
void unit_free(Unit *u);

/* Compiles `source_path` (a scratch copy) with the unit's rewritten command line in `scratch_dir`, adding
 * `-I<dirname of u->path>` so relative includes resolve, and optionally `-FAs -Fa<asm_out_path>` when
 * `asm_out_path` is non-NULL. Copies the PCH's PDB/IDB under the PCH lock. Never modifies src/ or build/obj/. */
bool unit_compile_scratch(Ctx *c, const Unit *u, const char *source_path, const char *scratch_dir,
                          const char *obj_out_path, const char *asm_out_path, char **compile_err_out);
/* Creates a fresh unique scratch directory under build\tmp\ and removes a directory tree. */
char *unit_scratch_dir(Ctx *c);
bool unit_remove_tree(const char *dir);

/* Header verification over a real C++ module's command line (reuses match's command construction, PCH and cl runner).
 * Call verify_pick_module + verify_prepare_pch once on the main thread, then verify_compile_snippet from any thread. */
const PdbModule *verify_pick_module(Ctx *c);
bool verify_prepare_pch(Ctx *c, const PdbModule *mod, char **error_out);
bool verify_compile_snippet(Ctx *c, const PdbModule *mod, const char *const *extra_includes, size_t nextra,
                            const char *source_text, bool *ok_out, char **output_out);

/* ---- deps records (deps.c) ------------------------------------------------------------------------------------
 * What a compile was and what it read, so that its outputs are reused while nothing changed: build\obj\<unit>.deps,
 * build\pch\<object stem>\pch.deps. Text, one record per line:
 *     cmd<TAB><the command line>
 *     cwd<TAB><the working directory>
 *     file<TAB><path><TAB><size><TAB><last write time, FILETIME units; 0: changed during the compile>
 * A record is current when the command line and the working directory are the same, and every file is there with
 * its recorded size and time. */

typedef struct {
    char *path; /* absolute, normalised, lower case */
    u64 size, mtime;
} DepFile;

typedef struct {
    char *cmd, *cwd;
    VEC(DepFile) files; /* each path once, in the order added */
    StrMap seen;        /* path -> 1 */
} Deps;

void deps_init(Deps *d, const char *cmd, const char *cwd);
/* Adds a file (once: a path already there is skipped) with its size and time now. A time at or after `since` (fs_now
 * before the compile) is recorded as 0, and so is a file that cannot be read: the next check finds it changed. */
void deps_add(Deps *d, const char *path, u64 since);
char *deps_format(const Deps *d);
/* Parses deps_format's text; false on anything else, err_msg naming `source` and the line. */
bool deps_parse(const char *text, const char *source, Deps *out);
bool deps_read(const char *path, Deps *out);
bool deps_write(const Deps *d, const char *path);
/* True when the record is current for this command line and working directory; else false, err_msg saying what
 * changed. */
bool deps_current(const Deps *d, const char *cmd, const char *cwd);
void deps_free(Deps *d);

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
    ST_MERGED, /* DATA_GLOBAL only: an EXTRA `$initializer$` pointer that the linker merged (compare.c, merged_pointer) */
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
    u32 offset;
    u32 line;
} CodeLine;

typedef enum {
    LINE_EXACT,
    LINE_SHIFTED, /* same offset, different line (placement) */
    LINE_EXTRA,   /* in ours, not in target (structural) */
    LINE_MISSING, /* in target, not in ours (structural) */
} LineDiffKind;

typedef struct {
    LineDiffKind kind;
    u32 offset;
    u32 ours_line;   /* valid for EXACT, SHIFTED, EXTRA */
    u32 target_line; /* valid for EXACT, SHIFTED, MISSING */
} LineDiffEntry;

typedef struct {
    bool checked;     /* lines.tsv was loaded and function was compared */
    bool has_entries; /* at least one line entry on ours or target side */
    bool exact;       /* has_entries && extra == 0 && missing == 0 && shifted == 0 */
    u32 nours;
    u32 ntarget;
    u32 extra;        /* entries only in ours (structural) */
    u32 missing;      /* entries only in target (structural) */
    u32 shifted;      /* entries at same offset with different line (placement) */
    char *summary;    /* allocated: "exact" or first differences (NULL if !has_entries) */
} FuncLines;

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
    bool instance;      /* another MATCH instance of a claimed template definition, or copy of a claimed header static:
                         * it counts */
    u32 instance_of;    /* VA named by that definition's // match: annotation */
    u32 hash_ours, hash_theirs;         /* source path hashes of our compile and of the kept copy's module */
    u32 pch_hash_ours, pch_hash_theirs; /* PCH source path hashes when compiled with -Yu (0: none) */
    bool temp_layout;   /* DIFF solely in unnamed temporary [ebp/esp±disp] slots (VC9 -ZI $T mod-1024 wrap) */
    u32 temp_slots;     /* distinct unnamed temporary displacements that moved */
    i32 temp_frame_delta; /* target_frame - ours_frame when 16-byte temp alignment padding changed (0 usually) */
    FuncLines lines;    /* C13 line-table comparison against lines.tsv */
} FuncResult;

typedef enum {
    DATA_GLOBAL, /* a global of the module: a data record of the PDB */
    DATA_RTC,    /* an -RTC1 section (.rtc$IMZ, .rtc$TMZ): a pointer to _RTC_InitBase or _RTC_Shutdown */
    DATA_VTABLE, /* a vtable (??_7...): a COMDAT of its own, one address per slot */
} DataKind;

typedef struct {
    DataKind kind;
    const PdbGlobal *pdb; /* DATA_GLOBAL: the PDB's record (NULL: none at va) */
    bool has_target;      /* va is the target's copy; false: EXTRA, MERGED */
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
    u32 pch_hash_ours, pch_hash_theirs;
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
/* Same, using `source_path` for our __LINE__Var path hash (e.g. a scratch compile). */
bool compare_unit_as(Ctx *c, const PdbModule *mod, const Coff *obj, const char *source_path, UnitResult *out);

typedef struct {
    u16 base;        /* Capstone X86_REG_EBP or X86_REG_ESP */
    i32 ours_disp;   /* displacement in our code */
    i32 target_disp; /* displacement in the target */
} TempSlotMap;

/* True when a same-length, relocation-clean DIFF differs solely in [ebp-disp]/[esp+disp] displacements of unnamed
 * temporary slots (outside PDB named locals) with a 1-to-1 bijection across the function (allowing a small <=16-byte
 * frame alignment padding shift in the prologue/epilogue when 16-byte aligned temps wrap across 4-byte temps). */
bool check_temp_layout_diff(Ctx *c, const Coff *obj, const FuncResult *f, const u8 *ours, const u8 *theirs,
                            const u8 *mask, u32 len, u32 *nslots_out, i32 *frame_delta_out, TempSlotMap **maps_out,
                            size_t *nmaps_out);

/* --temp-offset: measures the VC9 -ZI $T counter offset (mod 1024) per function and per unit. */
int run_temp_offset(Ctx *c, const Unit *u, const Coff *obj, const UnitResult *r);
/* Analytical solver (exposed for tests): sets bit d in out_mask[0..15] for each Delta d in [0, 1023] such that
 * VC9 -ZI's (id + d) % 1024 bucket order (descending bucket, ascending id on collision) matches target_offs desc. */
void temp_offset_solve_deltas(const u32 *ids, const i32 *target_offs, size_t n, u64 out_mask[16]);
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

/* Parses a VC9 function-local static name "?<local>@?<scope>?<enclosing>@..." into its local name and numeric
 * lexical scope (MSVC encoding: '0'..'9' -> 1..10; 'A'..'P'+ ending in '@' -> base-16). */
bool parse_local_static(const char *name, char **local_out, u32 *scope_out);

/* Whether two function signatures (an UnDecorateSymbolName text, the PDB's) have the same parameter types. */
bool same_parameters(const char *a, const char *b);
/* Parses a VC9 internal label "$LN<n>" (n >= 1). */
bool parse_ln_label(const char *name, u32 *num_out);

typedef struct {
    const char *our_sym;
    char *local_name;
    u32 our_scope;
    u32 target_va;
    char *target_global; /* from globals.tsv (e.g. "$S4", "ucIgnore"), or NULL */
    bool is_guard;
    u32 our_guard_num;
    u32 target_guard_num;
    bool has_target_guard;
    u32 solved_scope;
    u32 solved_guard_num;
    char *solved_sym;    /* allocated when changed, else NULL */
    U32Vec reloc_idxs;
} CrcLocalGroup;

typedef struct {
    const char *our_sym;
    u32 our_num;
    u32 target_va;
    u32 solved_num;
    char *solved_sym;    /* allocated when changed, else NULL */
    U32Vec reloc_idxs;
} CrcLnGroup;

typedef struct {
    bool solved;
    bool had_vars; /* true when at least one local static or $LN label existed */
    u32 evals;
    CrcLocalGroup *locals;
    size_t nlocals;
    CrcLnGroup *lns;
    size_t nlns;
    bool ln_uniform;
    i32 ln_base_delta;
    bool ln_split;
    u32 ln_split_num;
    i32 ln_lo_delta;
    i32 ln_hi_delta;
} CrcSolveResult;

/* Searches bounded windows over function-local static scope ordinals, $S<n> guard numbers, and $LN label
 * numbering to find an assignment whose relocation CRC matches `want_crc`. */
bool crc_solve_relocs(const Coff *obj, int secno, const char *const *base_names, const u32 *reloc_target_vas,
                      const char *const *reloc_target_globals, const u32 *unpublic_idxs, size_t nunpublic,
                      u32 want_crc, CrcSolveResult *out);
void crc_solve_free(CrcSolveResult *r);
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
 * (translate_suffix, for both the unit's and its PCH's source paths), a __FILE__ literal's name (the target's
 * public at its referent). va: the section's address in the target. */
u32 contrib_reloc_crc_original(Ctx *c, const Coff *obj, int secno, u32 va, u32 hash_ours, u32 hash_theirs);
u32 contrib_reloc_crc_original_ex(Ctx *c, const Coff *obj, int secno, u32 va, u32 hash_ours, u32 hash_theirs,
                                  u32 pch_ours, u32 pch_theirs);
/* The name relocation i of the section had in the original object where ours differs honestly (allocated), or
 * NULL when the symbol's own name is used. */
char *contrib_reloc_original_name(Ctx *c, const Coff *obj, int secno, u32 va, u16 i, u32 hash_ours, u32 hash_theirs,
                                  u32 pch_ours, u32 pch_theirs);
/* The name a code COMDAT's relocation CRC starts with (empty string for non-code / associative / non-COMDAT). */
const char *contrib_reloc_crc_start(const Coff *obj, int secno);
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
    bool temp_stop; /* a // stop: line starts with TEMP_STOP_PREFIX */
    u32 stop_line;  /* 1-based line of that temp-layout // stop: line (0 if none) */
    char *def_name;  /* the name the next definition or declaration gives ("" when none was found) */
    char *alt_name;  /* ANNOT_ADDR: the name read as a variable's (def_name reads it as a function's), or NULL */
    u32 def_line;
    u32 nparams;     /* parameter count parsed from the definition's parameter list */
    bool has_nparams;
    bool is_template; /* preceded by template<...> or carrying template arguments */
    bool line_end;    /* ANNOT_MATCH at the end of a one-line definition's own line (srcdef_line_match); def_line and a
                       * temp-layout stop's stop_line are then `line` */
    bool listed;      /* ANNOT_DATA, ANNOT_VTABLE: one of several addresses, a template's instances (srcdef_addrs) */
} Annot;

typedef VEC(Annot) AnnotList;

/* Appends the annotations of one file; malformed ones become error lines. */
bool annot_scan(const char *path, AnnotList *out, StrList *errors);
/* The same over a file's text already read (`path` names it in the annotations and the error lines). */
void annot_scan_text(const char *path, const char *text, size_t size, AnnotList *out, StrList *errors);
/* The PDB's "A::B::f" and a definition's "f" or "B::f" agree (template arguments set aside when asked). */
bool annot_names_agree(const char *pdb_name, const char *def_name, bool strip_templates);
/* A PDB procedure name with template arguments (`Foo<int>::Bar`, `operator<<<256>`; not `operator<<`). */
bool annot_is_template_instance(const char *pdb_name);
/* Two procedures compiled from one source definition: instantiations of one template definition (generic name,
 * parameter count, defining file and line), or two modules' copies of one header static (lproc) definition. */
bool annot_same_definition(const PdbFunc *a, const PdbFunc *b);
/* Checks the annotations against the PDB and the unit's results: names, modules, claims. Appends error lines
 * (and optional non-fatal warning lines for unattached annotations); marks claimed results. Returns the number
 * of claims that are not MATCH. */
u32 annot_check(Ctx *c, const Unit *u, AnnotList *annots, UnitResult *r, StrList *errors);
u32 annot_check_ex(Ctx *c, const Unit *u, AnnotList *annots, UnitResult *r, StrList *errors, StrList *warnings);
void annot_list_free(AnnotList *l);

/* ---- the byte gate and the progress report (gate.c) ----------------------------------------------------------- */

typedef struct Gate Gate;

/* A function that no source can annotate (a compiler-generated one: a name with a backquote, or no line entries
 * in the PDB; or one that a compiler or Windows SDK header defines) counts when it is MATCH. */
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

/* ---- temp-layout stops (tempstops.c) -------------------------------------------------------------------------- */

extern const char TEMP_STOP_PREFIX[];
extern const char TEMP_STOP_LINE[];

typedef enum { TS_NONE, TS_STOP, TS_LIFT } TempStopOp;

typedef struct {
    u32 va;
    u32 annot_line; /* 1-based line of // match: */
    u32 stop_line;  /* 1-based line of temp-layout // stop: (for TS_LIFT) */
    u32 pdb_line;   /* PDB first line entry (for joining signature onto standalone '{') */
    TempStopOp op;
    bool applied;
    char *method;   /* allocated description of edit or block reason */
} TempStopEdit;

/* Pure line-preserving editor (exposed for unit tests): applies `edits` (for one file) to `text` without ever
 * changing line count or moving any line outside a function's local annotation/signature+'{' window. Sets
 * `edits[i].applied` and `edits[i].method`. Returns the new text (allocated, caller frees). */
char *temp_stop_apply_text(const char *text, size_t len, TempStopEdit *edits, size_t nedits);

typedef struct TempStopTracker TempStopTracker;

TempStopTracker *temp_stops_new(Ctx *c);
/* Records one unit's annotations and comparison results (applying the SHARED linker rule). */
void temp_stops_record(TempStopTracker *t, const Unit *u, const AnnotList *annots, const UnitResult *r);
/* Resolves all STOP / LIFT / BLOCKED actions across recorded units, prints them, applies them atomically when
 * `do_write` is true, prints the summary, and frees `t`. Returns 0 if no blocked/IO errors, else 1. */
int temp_stops_finish(TempStopTracker *t, bool do_write, size_t nunits);
void temp_stops_free(TempStopTracker *t);

/* ---- unclaimed MATCH functions (claim.c) ---------------------------------------------------------------------- */

typedef struct {
    u32 va;
    AnnotKind kind;       /* ANNOT_MATCH (`// match:`, zero) or ANNOT_VTABLE (`// vtable:`) */
    u32 slot;             /* 1-based: the blank line that takes `// match: 0x<va>` (or `// vtable: 0x<va>`) */
    bool line_end;        /* ANNOT_MATCH: `slot` is the line of a one-line definition, which gets ` // match: 0x<va>` after
                           * its code, before any comment there */
    bool replace;         /* ANNOT_VTABLE: the slot line is a `// pdbx: ..., vtable 0x<va>` line, replaced in place */
    u32 def_line;         /* 1-based: the definition's first line, where the annotation must read it */
    const char *pdb_name; /* the PDB's name (a vtable's: its class), against the name the definition reads as */
    bool has_nparams;
    u32 nparams;
    char *indent;         /* the definition's indentation, given to the annotation (allocated, or NULL) */
    u32 first_line;       /* its first line entry (0: def_line): a trailing `// match: 0x<va>` on def_line..first_line
                           * is taken off */
    bool applied;
    u32 stripped;         /* the line whose trailing `// match: 0x<va>` was taken off (0: none) */
    char *why;            /* allocated: why the edit was dropped */
} ClaimEdit;

/* Exposed for tests: the definition whose first line entry is on 1-based `first_line` starts at *def_line_out (the
 * lines above it that continue it: return type, template header, declarator); its annotation takes the blank line
 * directly above it, or above the `//` comment lines directly above it (*slot_out). False, with *why_out allocated,
 * when there is no such blank line, or the comment lines hold an annotation, a `// stop:` or a `// pending:`. */
bool claim_find_slot(const StrList *lines, u32 first_line, u32 *def_line_out, u32 *slot_out, char **why_out);
/* Exposed for tests: the text with `// match: 0x<va>` on each edit's slot line, and a trailing `// match: 0x<va>` of
 * the same address taken off the end of the definition's lines (every other byte unchanged), keeping only the edits
 * that read back as their function's annotation (annot_scan_text: the definition at def_line, the PDB's name and
 * parameter count) and leave the file's other annotations reading as before. Sets `applied`, `stripped` and `why`. */
char *claim_apply_text(const char *path, const char *text, size_t len, ClaimEdit *edits, size_t nedits,
                       size_t *len_out);
/* Exposed for tests: the address of a `// match: 0x<va>` comment at the end of a line of code (0: none, or a line that
 * is only the comment); the annotation scan reads it on a one-line definition only (srcdef_line_match). */
u32 claim_trailing_va(const char *line);
/* Exposed for tests: the address a `// pdbx: ..., vtable 0x<va>` comment line names (0: none, or not such a line);
 * *exact (may be NULL) when nothing follows the address. */
u32 claim_pdbx_vtable(const char *line, bool *exact);
/* Exposed for tests: where the `// vtable:` lines of a class go, its class key (`class`, `struct`) on 1-based
 * `key_line`: the class head's first line (*def_line_out: the lines above that continue it, a `template <...>` line
 * included), the top of the `//` comment lines and `#pragma` lines (not `#pragma warning(pop)`) directly above it
 * (*top_out), and the line an annotation above them reads as its definition's (*read_line_out: the first `#pragma`
 * line, or the head's); for each of the n addresses vas[i], the line of a `// pdbx: ..., vtable 0x<vas[i]>` line among
 * those comment lines, which the annotation replaces (pdbx_out[i]; 0: none). False, with *why_out allocated, when
 * those comment lines hold an annotation other than a `// vtable:` line, a `// stop:` or `// pending:` under no
 * `// vtable:` line, or a `// pdbx:` line naming one of the addresses with more after it. */
bool claim_class_place(const StrList *lines, u32 key_line, const u32 *vas, size_t n, u32 *def_line_out,
                       u32 *read_line_out, u32 *top_out, u32 *pdbx_out, char **why_out);

/* --make-room: a definition with code directly above it gets `// match: 0x<va>` inserted above it (above the `//`
 * comment lines directly above it), and a blank line is taken out: the nearest one below it in its own scope (in a
 * class body without one: just after the body, before an `#include` or a class head), so that only the lines between
 * move, each down by one; or the nearest one above it (in a class body without one: just before the class head, after
 * any `#include` or other class head), so that only the lines between move, each up by one, and the definition stays
 * on its line. */
typedef struct {
    u32 va;
    AnnotKind kind;       /* ANNOT_MATCH (zero) or ANNOT_VTABLE: the annotation inserted */
    u32 top;              /* 1-based, the input text: the line the annotation is inserted above */
    u32 def_line;         /* the definition's first line, where the annotation must read it */
    u32 first_line;       /* its first line entry (0: unknown) */
    u32 pdb_line;         /* the PDB's first line entry (0: unknown) */
    const char *pdb_name; /* the PDB's name (a vtable's: its class) */
    bool has_nparams;
    u32 nparams;
    const char *indent;   /* the definition's indentation (NULL: none) */
    /* out */
    bool applied;
    u32 blank;            /* the input text's blank line taken (0: none, the end of the file took the line) */
    bool above;           /* the blank line taken is above the definition (the lines between moved up) */
    u32 moved;            /* the lines that moved, each by one */
    u32 stripped;         /* the input text's line whose trailing `// match: 0x<va>` was taken off (0: none) */
    char *why;            /* allocated: why there is no room, or why the edit does not read back */
} RoomEdit;

/* A function whose first line entry is known: it may move down by one only while that keeps it above its PDB line, and
 * up by one only while that keeps it below its PDB line. */
typedef struct {
    u32 first_line; /* 1-based, the input text */
    u32 pdb_line;
    const char *name;
} RoomFunc;

/* The PDB's first line entry and name of the procedure at `va` (0 when unknown): for the `// match:` lines of the text,
 * whose first lines are measured as `pdbx linecheck` does (srcdef.h). */
typedef u32 (*RoomPdbLine)(void *arg, u32 va, const char **name_out);

/* Exposed for tests: the text with room made for each edit, bottom-up, every edit's room checked against the current
 * text: the blank line taken is in the definition's scope (the same brace scope and preprocessor branch), or, for a
 * definition in a class body that has none, in the enclosing scope just after that body (before any `#include` or
 * class head there) or just before it (after any `#include` or other class head there); above the definition, never
 * past an `#include`, nor a blank line inside an annotation's lines or a definition's head; no line that moves holds
 * `__LINE__`, `__FILE__`, `new` or an upper-case macro call; no function that moves (the edits' definitions, `funcs`,
 * and the text's `// match:` functions through `pdb_line`) moves off its PDB line or further from it. Of the two
 * directions that have room, the one that moves fewer lines (below on a tie). The result must read back as for
 * claim_apply_text (every other annotation as before, at its moved line); an edit that does not is dropped and the
 * others planned again. Sets `applied`, `blank`, `above`, `stripped` and `why`. */
char *claim_room_text(const char *path, const char *text, size_t len, RoomEdit *edits, size_t nedits,
                      const RoomFunc *funcs, size_t nfuncs, RoomPdbLine pdb_line, void *pdb_arg, size_t *len_out);
/* Exposed for tests: why a line's code (srcdef_line_code) is `__LINE__`-sensitive (allocated), or NULL: `__LINE__`,
 * `__FILE__`, `new`, or an upper-case name called like a macro that `types` (may be NULL) does not hold. */
char *claim_line_sensitive(const char *code, const StrMap *types);

typedef struct ClaimTracker ClaimTracker;

/* `make_room`: --make-room (the run also records every function's first line and status, for the plan and for the
 * comparison after --write). */
ClaimTracker *claim_new(Ctx *c, bool verbose, bool make_room);
/* Records one unit's functions after annot_check (claims and instances marked): the MATCH ones nothing counts yet,
 * with the file and line of their first line entry in `obj`, following the SHARED rule (an owning unit decides). While
 * claim_finish recompiles after --make-room --write, compares them with the first run instead (`errors`: the unit's
 * annotation errors). */
void claim_record(ClaimTracker *t, const Unit *u, const Coff *obj, const UnitResult *r, const StrList *errors);
/* Compiles, compares and records (claim_record) each unit of `units` again: returns the highest exit code. */
typedef int (*ClaimRerun)(void *arg, const StrList *units);
/* Sets aside what a `// match:` line under src\ names or covers (another instantiation, another static copy), picks
 * one address per definition, finds each one's line (--make-room: makes room where there is no blank line), writes it
 * when `do_write`, and after --make-room --write recompiles every unit that read a changed file through `rerun`,
 * reverting a file whose edit changed a function that was MATCH; then prints the plan and the summary. Returns 0, 1
 * when a function is left without its annotation (no blank line or no room, not read back, reverted), 2 on a write
 * error. */
int claim_finish(ClaimTracker *t, bool do_write, size_t nunits, ClaimRerun rerun, void *rerun_arg);
void claim_free(ClaimTracker *t);

/* ---- .rtc association diagnostic (rtcdiag.c) ------------------------------------------------------------------ */

/* Human-readable COFF COMDAT selection name ("ASSOCIATIVE", "ANY", ...). */
const char *rtc_selection_name(u8 selection);
/* Reads an object section's COMDAT selection and (for ASSOCIATIVE) associated 1-based section number. */
bool rtc_section_comdat(const Coff *obj, int secno, u8 *selection_out, int *assoc_sec_out);
/* Formats the short association description for an .rtc section of `obj` (allocated). */
char *rtc_assoc_summary(const Coff *obj, const FuncResult *funcs, size_t nfuncs, int secno);
/* Prints the full .rtc association diagnostic (our .rtc COMDAT associations, target module .rtc contributions, and
 * when the target has none, likely header-inline ctor/dtor triggers with non-trivial member arrays and whether our
 * source includes and defines them). */
void rtc_diagnose_unit(Ctx *c, const Unit *u, const Coff *obj, const UnitResult *r, FILE *out);

/* ---- --includes comparison (includes.c) ----------------------------------------------------------------------- */

/* Compares the headers the original object read (files.tsv + MD5 checksums) against the headers our compile read
 * (deps record / u->read_files) and prints missing, extra, and MD5-compared headers to `out`. */
bool run_unit_includes(Ctx *c, const Unit *u, FILE *out);

/* ---- C13 line-table comparison (lines.c) ---------------------------------------------------------------------- */

/* Extracts sorted (offset, line) entries from all .debug$S C13 DEBUG_S_LINES subsections of `obj` belonging to
 * `[sec_offset, sec_offset + length)` in 1-based section `secno`. */
void obj_extract_lines(const Coff *obj, int secno, u32 sec_offset, u32 length, CodeLine **out, size_t *nout);
/* An object's line tables, read once for many lookups. */
typedef struct ObjLines ObjLines;
ObjLines *obj_lines_open(const Coff *obj);
/* The first line entry of [sec_offset, sec_offset + length) in 1-based section `secno` and its source file as the
 * object's DEBUG_S_FILECHKSMS and DEBUG_S_STRINGTABLE name it (allocated); false when the range has none. */
bool obj_lines_first(const ObjLines *l, int secno, u32 sec_offset, u32 length, char **file_out, u32 *line_out);
void obj_lines_close(ObjLines *l);
/* Aligns sorted `ours` and `target` line tables, producing per-entry diffs (when `diffs_out` is non-NULL) and
 * filling `summary_out` (counts + allocated summary string). */
void compare_func_line_entries(const CodeLine *ours, size_t nours, const CodeLine *target, size_t ntarget,
                               LineDiffEntry **diffs_out, size_t *ndiffs_out, FuncLines *summary_out);
/* Populates `f->lines` for every compared function in `r` from `obj`'s .debug$S sections and `c`'s `lines.tsv`. */
void compare_unit_lines(Ctx *c, const Coff *obj, UnitResult *r);
/* `--lines`: prints the line-table comparison for every compared function of `r` to `out`. */
bool view_unit_lines(Ctx *c, const Unit *u, const Coff *obj, const UnitResult *r, bool summary_only, bool verbose,
                     FILE *out);

/* ---- MISSING inline functions of headers (inlines.c) ---------------------------------------------------------- */

/* How a header's text holds a function. */
typedef enum {
    INL_LACKS,    /* no declaration or definition of it */
    INL_DECLARED, /* declared (no body) */
    INL_DEFINED,  /* defined (a body) */
} InlineState;

typedef struct {
    InlineState state;
    u32 line;       /* 1-based: the line of its name (0: lacks it) */
    u32 close_line; /* INL_DEFINED: its body's `}` */
    u32 class_open, class_close; /* its class's body in the header (0: none found) */
} InlineFind;

/* Exposed for tests: where `lines` (a header) declares or defines the procedure `pdb_name` (qualified, with template
 * arguments) with `nparams` parameters (has_nparams false: any count). A member is looked for in its class's body, or
 * qualified by its class's name; overloads are told apart by their parameter count. */
void inline_find(const StrList *lines, const char *pdb_name, bool has_nparams, u32 nparams, InlineFind *out);
/* --missing-inlines: each MISSING function of `r` whose PDB file is a header under src\: the header, the PDB's line
 * range, the signature and whether our header declares it, defines it, or lacks it. */
bool view_missing_inlines(Ctx *c, const Unit *u, const UnitResult *r, FILE *out);

/* ---- post-merge check (mergecheck.c) -------------------------------------------------------------------------- */

typedef struct {
    size_t files_checked;
    size_t dup_defs;
    size_t dup_annots;
    size_t new_line_shifts;
    size_t new_line_end_diffs;
    size_t line_shifts;    /* total opening-brace shifts (new + pre-existing) */
    size_t line_end_diffs; /* total header range-end diffs (new + pre-existing) */
} MergeCheckCounts;

typedef struct {
    const char *const *labels; /* human-readable baseline labels (e.g. "<rev>", "HEAD^1", "HEAD^2") */
    size_t nrefs;
    /* Returns true and allocates *text_out (length *len_out) when repo-relative `rel_path` exists at ref `ref_idx`. */
    bool (*read_file)(void *ctx, const char *rel_path, size_t ref_idx, char **text_out, size_t *len_out);
    void *ctx;
} MergeCheckRefs;

/* Checks `files` (absolute paths) without compiling for: duplicate inline/template definitions in a header,
 * duplicate annotations (within a file or across `src_dir`), and PDB linecheck shifts. Returns 0 when no
 * duplicates were found, 1 on any duplicate. */
int merge_check_files(const char *root, const char *src_dir, const PdbTables *tabs, const StrList *files,
                      MergeCheckCounts *counts_out, FILE *out);
/* Same as merge_check_files, separating shifts newly introduced relative to `refs` (functions whose opening brace
 * was on its PDB line in at least one baseline ref and is not now) from pre-existing shifts. */
int merge_check_files_ex(const char *root, const char *src_dir, const PdbTables *tabs, const StrList *files,
                         const MergeCheckRefs *refs, MergeCheckCounts *counts_out, FILE *out);
/* --merge-check [<git-rev>]: runs merge_check_files_ex on source/header files changed since `rev` (NULL: merge base
 * with `main`), classifying new shifts against `rev` and any merge parents. Returns 0 (no duplicates), 1 (duplicate
 * found), or 2 (git/setup error). */
int run_merge_check(Ctx *c, const char *rev, FILE *out);

/* ---- views (view.c) ------------------------------------------------------------------------------------------- */

/* A name for a target address: "Class::Method", "name+0x10", "\"string\"", "DLL!name", or "0x%08X". */
char *name_target(Ctx *c, u32 va);
/* --disasm: the target's code at [va, va + size) (size 0: the procedure's contribution). */
bool view_disasm(Ctx *c, u32 va, u32 size);
/* --disasm target resolver: accepts 0xVA, decorated name, exact name, ::last component, or substring. */
bool view_disasm_target(Ctx *c, const char *arg, u32 size);
/* --diff: ours against the target's, side by side. */
bool view_diff(Ctx *c, const Coff *obj, const FuncResult *f);
/* --diff-all: the --diff view of every function of r that is not MATCH; *shown gets the count printed. */
bool view_diff_all(Ctx *c, const Coff *obj, const UnitResult *r, u32 *shown);
/* Instruction-level similarity in percent of two code ranges (relocated fields masked by the given masks). */
double code_similarity(Ctx *c, const u8 *a, const u8 *amask, u32 alen, const u8 *b, const u8 *bmask, u32 blen,
                       u32 va);
