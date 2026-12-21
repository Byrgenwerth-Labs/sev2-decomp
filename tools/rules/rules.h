/* sev2rules: a checker of the code rules (AGENTS.md "Code rules", "Project profile", "Source rules", "Stop and
 * pending"; docs/rules.md lists every check).
 *
 * The checker reads C and C++ sources as tokens (comments, string and character literals and preprocessor lines
 * told apart), finds their structure (namespaces, class definitions, function bodies, statements) without a full
 * parse, and reports findings: `file:line: <severity> <rule>: <message>`. A finding of severity error breaks a
 * [match]-tier rule: a function holding one cannot count. A warning breaks a style-tier rule.
 *
 * A `// RULE-EXCEPTION: <rule>, <reason>` comment suppresses <rule> on its own line, and an exception comment on
 * a line of its own (or a block of comment lines) also covers the next line of code.
 *
 * The checks that compare the source with the PDB read the tables of `pdbx.exe extract` (types.tsv, members.tsv,
 * locals.tsv, functions.tsv, modules.tsv, globals.tsv) when a check needs them; a missing table skips those checks
 * and adds a note. */
#pragma once
#include "sev2/base.h"
#include "sev2/vec.h"

typedef enum { RULES_ERROR, RULES_WARNING } RulesSeverity;

typedef struct {
    char *file; /* the path shown: relative to the root (backslashes) when under it, else absolute */
    u32 line;   /* 1-based */
    char *rule; /* "R4", "R18", "annot" */
    RulesSeverity severity;
    char *message;
    u32 func_va; /* the // match: address of the annotated function whose lines hold the finding, else 0 */
} RulesFinding;

/* A // match: annotation of a checked file and the extent of the function definition that follows it: from the
 * first line of the definition (its signature) to the line of its closing brace, found by brace matching over the
 * tokens (comments, literals and preprocessor lines skipped). */
typedef struct {
    char *file;        /* as RulesFinding.file */
    u32 va;            /* the annotation's address (0 when it does not parse) */
    u32 annot_line;    /* the // match: line */
    u32 first_line;    /* the definition's first line; 0 when no definition follows */
    u32 last_line;     /* the line of its closing brace; 0 when no definition follows */
    char *name;        /* the qualified name before the parameter list ("Asura_Volume::Update"); "" if none */
    bool stop;         /* a // stop: line belongs to the annotation */
    bool original_asm; /* that line is // stop: ORIGINAL-ASM: */
    bool pending;      /* a // pending: line belongs to the annotation */
} RulesFunction;

typedef VEC(RulesFinding) RulesFindingVec;
typedef VEC(RulesFunction) RulesFunctionVec;

typedef struct {
    RulesFindingVec findings;   /* sorted by file, line, rule and message; no two alike */
    RulesFunctionVec functions; /* every // match: annotation of the checked files, by file and line */
    StrList notes;              /* the checks that could not run, and why */
    u32 files;                  /* files checked */
    u32 errors, warnings;       /* findings of each severity */
} RulesResult;

/* A file's text to check in place of what the disk holds (an edit planned and not written yet). */
typedef struct {
    const char *path; /* absolute; compared case-insensitively */
    const char *text;
    size_t len;
} RulesOverlay;

typedef struct {
    const char *root;    /* the repository root; NULL: sev2_root() */
    const char *pdb_dir; /* the PDB tables; NULL: <root>\build\pdb */
    bool no_pdb;         /* skip the checks that read the PDB tables */
    const RulesOverlay *overlay; /* texts read in place of these files (NULL: none) */
    size_t noverlay;
} RulesOptions;

/* Checks the given files, and the .c/.cpp/.h/.hpp/.inl files under the given folders; with npaths 0, every such
 * file under <root>\src. The checks that span files (a type defined twice, a global declared twice, an address
 * annotated twice, a placeholder name without a guess: comment) always read every file under <root>\src as well,
 * but report only on the files checked. A file that opt->overlay names is read from its overlay text (it must
 * exist on disk all the same). Fails (err_msg) when a path does not exist, a file cannot be read, or the root
 * cannot be found; out is then empty. Meant to run once per process for a whole tree: the gate checks src\ once and
 * looks findings up by address. */
bool rules_check(const RulesOptions *opt, const char *const *paths, size_t npaths, RulesResult *out);
void rules_result_free(RulesResult *r);

/* The annotated function of r whose lines [annot_line, last_line] hold file:line (file as RulesFinding.file,
 * compared case-insensitively), or NULL. */
const RulesFunction *rules_function_at(const RulesResult *r, const char *file, u32 line);

/* The error findings that lie in the annotated function of address va (0: it passes every [match] check). */
u32 rules_errors_in(const RulesResult *r, u32 va);

/* "error" or "warning". */
const char *rules_severity_name(RulesSeverity s);

/* A class, struct, union or enum definition found in a source or header file (non-anonymous, non-local). */
typedef struct {
    char *name; /* qualified name ("Asura_Chunk_Stream", "Asura_Chunk_Stream::STREAM_STATE") */
    char *file; /* path relative to root (backslashes) when under it, else absolute */
    bool templated;
    u32 line;   /* 1-based: the line of its class key (`class`, `struct`, `union`, `enum`) */
} RulesTypeDef;
typedef VEC(RulesTypeDef) RulesTypeDefVec;

/* Scans every source and header under `dir` (recursively) using the rules parser and appends every top-level and
 * nested named type definition to `out`. A missing `dir` succeeds with zero definitions. */
bool rules_scan_types(const char *root, const char *dir, RulesTypeDefVec *out);
void rules_typedefs_free(RulesTypeDefVec *v);

typedef struct {
    u32 if_id;
    u32 branch;
} RulesCondBranch;

/* A function definition (in-class or out-of-class, plain or template) found in one source or header file. */
typedef struct {
    char *name;         /* qualified name ("Asura_StringBuffer<BUFFER_SIZE>::Print") */
    char *erased_name;  /* template arguments and spaces stripped ("Asura_StringBuffer::Print") */
    char *sig_key;      /* canonical signature key for duplicate detection */
    u32 line;           /* 1-based line of signature start */
    u32 open_line;      /* 1-based line of '{' */
    u32 close_line;     /* 1-based line of '}' */
    bool in_class;
    bool templated;
    RulesCondBranch *conds; /* enclosing #if/#elif/#else stack at open_line */
    size_t nconds;
} RulesFuncDef;
typedef VEC(RulesFuncDef) RulesFuncDefVec;

/* Scans one source or header file using the rules parser and appends every function definition to `out`. */
bool rules_scan_file_defs(const char *path, RulesFuncDefVec *out);
void rules_funcdefs_free(RulesFuncDefVec *v);
/* True when two definitions lie in mutually exclusive branches of the same #if/#ifdef/#ifndef block. */
bool rules_defs_exclusive(const RulesFuncDef *a, const RulesFuncDef *b);
