/* sev2rules' internals: the tokens of a source file (lex.c), its structure (parse.c), the checks (check.c,
 * body.c, tree.c) and the PDB tables they read (pdb.c). */
#pragma once
#include "rules.h"
#include "sev2/map.h"
#include "sev2/str.h"
#include "sev2/vec.h"

#define NONE UINT32_MAX

/* ---- tokens and comments (lex.c) ------------------------------------------------------------------------------ */
typedef enum { TK_IDENT, TK_NUMBER, TK_STRING, TK_CHAR, TK_PUNCT, TK_HASH } TokKind;

typedef struct {
    u32 off, len; /* the token's text in the file */
    u32 line;     /* 1-based */
    u32 dir;      /* 0: code; else the serial number of the preprocessor directive that holds the token */
    u8 kind;      /* TokKind */
    u8 ext;       /* a literal with a prefix C++03 lacks (u8, u, U, R) */
} Tok;

typedef struct {
    u32 off, len; /* the comment with its markers */
    u32 line, end_line;
    bool own_line; /* nothing but white space before it on its line */
    bool slashes;  /* a // comment */
} Comment;

/* A marker comment and the lines it covers: RULE-EXCEPTION (rule = the rule id), guess:, volatile:. */
typedef struct {
    u32 first, last; /* the comment's lines */
    u32 next;        /* the line of code it stands above (own-line comments), else 0 */
    char rule[24];
} Marker;

typedef enum { ANN_MATCH, ANN_DATA, ANN_ADDR, ANN_VTABLE } AnnKind;

typedef struct {
    u32 line;
    u8 kind;    /* AnnKind */
    bool va_ok; /* the address parses */
    u32 va;
    bool stop, pending, original_asm;
    u32 def_line;    /* the first line of code after the annotation's comment block; 0: none */
    u32 def_tok;     /* its first code token (index into SrcFile.code), NONE when none */
    u32 open, close; /* code indices of the definition's braces (match: and vtable:), NONE when none */
    u32 last_line;   /* the line of the closing brace, 0 when none */
    char *name;      /* the definition's qualified name ("" when none) */
} Annot;

/* ---- structure (parse.c) -------------------------------------------------------------------------------------- */
enum { KEY_CLASS = 1, KEY_STRUCT = 2, KEY_UNION = 4, KEY_ENUM = 8 };

typedef struct {
    char *name; /* "m_iCount", "Update", "~Foo", "operator>>" */
    u32 line;
    bool func, virt, stat, typedef_, vol;
} Member;
typedef VEC(Member) MemberVec;

typedef struct {
    char *name;  /* qualified, with the template arguments of a specialization: "ns::Outer::Inner", "Foo<int>" */
    char *key;   /* rl_name_key(name): no white space, for comparisons */
    u32 line;    /* the class key's line */
    u32 key_tok; /* code index of the class key */
    u32 open, close;
    u8 kw; /* KEY_* */
    bool templated, anonymous, local;
    u32 owner; /* the nearest named class around an anonymous one (index into classes), else NONE */
    MemberVec members;
} ClassDef;
typedef VEC(ClassDef) ClassVec;

typedef struct {
    u32 sig;            /* code index of the declaration's first token */
    u32 lparen, rparen; /* the parameter list */
    u32 open, close;    /* the body's braces */
    char *name;         /* qualified name ("" when none) */
    u32 cls;            /* the class whose body holds an inline member function, else NONE */
} Body;
typedef VEC(Body) BodyVec;

typedef struct {
    char *name, *key;
    u32 line;
    u8 kw;
    bool defined; /* a checked file defines the type */
} FwdDecl;
typedef VEC(FwdDecl) FwdVec;

typedef struct {
    char *name; /* the global's name */
    char *type; /* the declaration's tokens without the name, white space folded */
    u32 line;
} ExternDecl;
typedef VEC(ExternDecl) ExternVec;

typedef struct {
    char *name;
    u32 line;
} NameUse;
typedef VEC(NameUse) NameUseVec;

/* ---- a source file ------------------------------------------------------------------------------------------- */
typedef VEC(Tok) TokVec;
typedef VEC(Comment) CommentVec;
typedef VEC(Marker) MarkerVec;
typedef VEC(Annot) AnnotVec;

typedef struct {
    char *path; /* as shown in findings */
    char *abs;  /* absolute, normalised */
    char *text;
    size_t size;
    bool header, c_lang; /* .h/.hpp/.hxx/.inl; .c */
    bool target;         /* findings are reported for it */
    bool bom;
    bool utf16;
    TokVec toks; /* every token, those of preprocessor directives included */
    U32Vec code; /* indices into toks of the tokens outside directives */
    u32 *match;  /* per code token: the matching bracket's code index for ( ) [ ] { }, else NONE */
    CommentVec comments;
    u32 nlines;
    u8 *line_code;    /* per line, 1-based: 1 when a token starts on it */
    u8 *line_comment; /* per line: 1 when a comment covers part of it */
    MarkerVec excepts, guesses, volatiles;
    AnnotVec annots;
    /* structure */
    ClassVec classes;
    BodyVec bodies;
    FwdVec fwds;
    ExternVec externs;       /* extern variables declared at namespace scope (headers) */
    NameUseVec placeholders; /* placeholder names (sub_..., g_unk_..., field..) and their lines */
    NameUseVec vol_globals;  /* volatile globals and static data members (name, line) */
} SrcFile;
typedef VEC(SrcFile *) FileVec;

/* ---- the run ------------------------------------------------------------------------------------------------- */
typedef struct Pdb Pdb;

typedef struct {
    RulesResult *res;
    const char *root;
    FileVec files; /* every file read: the targets and the rest of src\ */
    Pdb *pdb;
} Run;

/* Adds a finding for a target file unless a RULE-EXCEPTION for the rule covers the line. */
void rl_finding(Run *run, SrcFile *f, u32 line, const char *rule, RulesSeverity sev, const char *fmt, ...);
/* A marker of the vector covers the line (for exceptions: of that rule; rule NULL: any). */
bool rl_marked(const MarkerVec *v, u32 line, const char *rule);

/* ---- lex.c ---------------------------------------------------------------------------------------------------- */
bool rl_src_load(SrcFile *f, const char *abs, const char *shown);
/* The same from a text in memory (plain UTF-8, copied): an overlay of rules_check. */
void rl_src_load_text(SrcFile *f, const char *abs, const char *shown, const char *text, size_t len);
void rl_src_free(SrcFile *f);
/* The text of a code token (index into f->code), and comparisons. */
const Tok *rl_ctok(const SrcFile *f, u32 ci);
bool rl_ceq(const SrcFile *f, u32 ci, const char *s);       /* false past the end */
bool rl_cident(const SrcFile *f, u32 ci);                   /* an identifier */
char *rl_ctext(const SrcFile *f, u32 ci);                   /* allocated copy */
bool rl_teq(const SrcFile *f, const Tok *t, const char *s); /* a token's text equals s */
/* The text of a comment after its marker and white space ("match: 0x..." for "// match: 0x..."). */
char *rl_comment_body(const SrcFile *f, const Comment *c);
void rl_lex_markers(Run *run, SrcFile *f); /* RULE-EXCEPTION, guess:, volatile: */
char *rl_test_name(const SrcFile *f, u32 off); /* srcdef_test_name of the line that holds offset off */
void rl_lex_annots(Run *run, SrcFile *f);  /* the annotations and their checks */

/* ---- parse.c -------------------------------------------------------------------------------------------------- */
void rl_parse_brackets(SrcFile *f);
void rl_parse_structure(Run *run, SrcFile *f);
/* Joins code tokens [a, b) into a name: identifiers apart by a space where two meet, else no space. */
char *rl_join_tokens(const SrcFile *f, u32 a, u32 b);
char *rl_name_key(const char *name);   /* white space removed */
char *rl_name_erased(const char *key); /* template arguments removed: "Foo<int>::Bar" -> "Foo::Bar" */
bool rl_is_keyword(const char *s, size_t n);
bool rl_is_builtin_type(const SrcFile *f, u32 ci);
/* From '<' at code index ci: the index after the matching '>' within [ci, end), or NONE. */
u32 rl_skip_angles(const SrcFile *f, u32 ci, u32 end);
/* The declarator name of a declaration [a, end): its index (NONE: none); *func set for a function declarator. */
u32 rl_decl_name(const SrcFile *f, u32 a, u32 end, bool *func);
/* The qualified name ending at code index ci (the token before a '('): "A::B::f", "Foo::~Foo", "operator==". */
char *rl_qualified_name_before(const SrcFile *f, u32 lparen, u32 floor);

/* ---- check.c: token patterns over a whole file ---------------------------------------------------------------- */
void rl_check_tokens(Run *run, SrcFile *f);

/* ---- body.c: statements of function bodies -------------------------------------------------------------------- */
void rl_check_bodies(Run *run, SrcFile *f);

/* ---- pdb.c ---------------------------------------------------------------------------------------------------- */
Pdb *rl_pdb_open(const char *dir, bool disabled);
void rl_pdb_close(Pdb *p);
/* Each loader reads its table once; false (and a note in the run) when it is missing or does not parse. */
bool rl_pdb_types(Run *run);
/* kinds (KEY_*) of the complete definitions of a type (by name_key), and of its forward references (<< 8) */
u32 rl_pdb_type_kinds(Run *run, const char *key);
bool rl_pdb_type_known(Run *run, const char *key, bool templated);
/* members: owners are registered first (by erased key), then loaded together */
void rl_pdb_want_owner(Run *run, const char *erased_key);
bool rl_pdb_members(Run *run);
typedef struct {
    bool known; /* the PDB defines a class of that name */
    bool has;   /* it has a member of that name (any kind) */
    bool virt;  /* a virtual method of that name */
    bool vol;   /* a data member of that name whose type is volatile */
} PdbMember;
PdbMember rl_pdb_member(Run *run, const char *erased_owner, const char *name);
/* locals: addresses registered first */
void rl_pdb_want_func(Run *run, u32 va);
bool rl_pdb_locals(Run *run);
typedef struct {
    bool known; /* the PDB has symbol records for the procedure */
    bool has;   /* a symbol of that name */
    bool param; /* a parameter of that name */
    bool vol;   /* its type is volatile */
} PdbLocal;
PdbLocal rl_pdb_local(Run *run, u32 va, const char *name);
/* functions and modules: classes registered first (by erased key) */
void rl_pdb_want_class(Run *run, const char *erased_key);
bool rl_pdb_functions(Run *run);
/* Where the PDB shows a class's methods: in a header (*header), in modules other than the unit's (*elsewhere). */
bool rl_pdb_class_shared(Run *run, const char *erased_key, const char *unit_rel, bool *header, bool *elsewhere);
bool rl_pdb_globals(Run *run);
bool rl_pdb_global_volatile(Run *run, const char *name, bool *known);

/* ---- tree.c --------------------------------------------------------------------------------------------------- */
void rl_check_tree(Run *run);
