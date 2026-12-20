/* Readers of the PDB tables that pdbx.exe writes to build/pdb/ (docs/pdb-tables.md), with lookup indexes.
 *
 * Strings point into the loaded tables and live until pdbtab_free. A table that was not asked for, or is missing
 * where PDBTAB_OPTIONAL allows that, is empty. Numbers that the table leaves empty read as 0 with their `has_`
 * flag false. */
#pragma once
#include "base.h"
#include "map.h"
#include "tsv.h"

enum {
    PDBTAB_MODULES = 1 << 0,
    PDBTAB_FUNCTIONS = 1 << 1,
    PDBTAB_PUBLICS = 1 << 2,
    PDBTAB_GLOBALS = 1 << 3,
    PDBTAB_CONTRIBS = 1 << 4,
    PDBTAB_THUNKS = 1 << 5,
    PDBTAB_ALL = 0x3F,
};

typedef struct {
    i32 mod;
    const char *object, *library, *obj_path, *source, *cwd, *compiler, *cmd, *module_pdb;
} PdbModule;

typedef enum { PDB_GPROC, PDB_LPROC, PDB_THUNK, PDB_OTHER } PdbFuncKind;

typedef struct {
    u32 va, size;
    u32 contrib_size;
    bool has_contrib;
    PdbFuncKind kind;
    const char *name, *mangled; /* mangled "" when the PDB has no public at the address */
    i32 mod;
    const char *object, *file, *sig;
    u32 line, end_line;
    u32 nparams;
    bool has_nparams;
} PdbFunc;

typedef struct {
    u32 va;
    const char *name; /* decorated */
} PdbPublic;

typedef struct {
    u32 va;
    const char *kind, *name, *type_name;
    i32 mod;        /* -1: only in the global symbol stream */
    u32 func_va;    /* enclosing procedure of a function-local static */
    bool has_func;
    u32 size;
    bool has_size;
    i32 contrib_mod; /* the module of the section contribution that holds va (-1: none) */
} PdbGlobal;

typedef struct {
    u32 va, size;
    u16 section;
    i32 mod;
    u32 characteristics;
    u32 data_crc, reloc_crc;
    bool has_crc;
} PdbContrib;

typedef struct {
    u32 va, size, target;
} PdbThunk;

typedef struct {
    char *dir;
    Tsv tsv[6]; /* storage of the strings */
    PdbModule *modules;
    size_t nmodules;
    PdbFunc *funcs;
    size_t nfuncs;
    PdbPublic *publics;
    size_t npublics;
    PdbGlobal *globals;
    size_t nglobals;
    PdbContrib *contribs;
    size_t ncontribs;
    PdbThunk *thunks;
    size_t nthunks;
    /* indexes: values are indexes into the arrays above (the first row of a key) */
    U32Map func_by_va, pub_by_va, glob_by_va, contrib_by_va, thunk_by_va;
    StrMap pub_by_name, func_by_mangled;
    u32 *funcs_sorted; /* function indexes by va, then size (for containment lookups) */
    u32 *globals_sorted;
    u32 *contribs_sorted; /* contribution indexes by va */
} PdbTables;

/* The tables of `which` from dir (NULL: build/pdb of the repository, or SEV2_PDB_DIR when that is set). A missing
 * table fails with a message that says to run `pdbx.exe extract`. */
bool pdbtab_load(PdbTables *t, const char *dir, unsigned which);
void pdbtab_free(PdbTables *t);

const PdbModule *pdbtab_module(const PdbTables *t, i32 mod);       /* by module index, or NULL */
const PdbFunc *pdbtab_func_at(const PdbTables *t, u32 va);          /* the procedure that starts at va, or NULL */
const PdbFunc *pdbtab_func_containing(const PdbTables *t, u32 va);  /* the procedure whose [va, va+size) holds va */
const PdbPublic *pdbtab_public(const PdbTables *t, const char *name);
const PdbPublic *pdbtab_public_at(const PdbTables *t, u32 va);
const PdbGlobal *pdbtab_global_at(const PdbTables *t, u32 va);
const PdbGlobal *pdbtab_global_containing(const PdbTables *t, u32 va); /* needs the global's size */
const PdbContrib *pdbtab_contrib_at(const PdbTables *t, u32 va);
const PdbContrib *pdbtab_contrib_containing(const PdbTables *t, u32 va); /* [va, va + size) holds va */
/* The incremental-link thunk at va (an S_TRAMPOLINE), or NULL. */
const PdbThunk *pdbtab_thunk_at(const PdbTables *t, u32 va);
/* va followed through incremental-link thunks (at most 4 hops). */
u32 pdbtab_follow_thunks(const PdbTables *t, u32 va);
