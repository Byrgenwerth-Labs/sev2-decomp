/* Function definitions in C++ source text, and the line VC9 (-Od -ZI) records as a definition's first line entry
 * (docs/pdbx.md, "The first line of a definition"). Used by pdbx linecheck and linealign, match --merge-check and
 * match --claim --make-room. */
#pragma once
#include "base.h"
#include "vec.h"

/* The lexer's state from one line to the next: inside a block comment, or inside a preprocessor directive continued
 * with `\`. Zero at the start of a file. */
typedef struct {
    bool in_block;
    bool in_pp;
} SrcLex;

/* The code of one line (allocated, as long as the line): comments become spaces, a string or character literal keeps
 * its quotes with its contents blanked, a preprocessor line (and each line it continues onto) is all spaces. */
char *srcdef_line_code(const char *line, SrcLex *st);

/* What encloses each line of a file: built by one forward scan over its braces (comments, string and character
 * literals and preprocessor lines skipped). */
typedef struct {
    u8 *in_class;     /* per 0-based line: the innermost scope at the line's start is a class, struct or union body */
    u8 *in_class_tpl; /* ... and a class template's body encloses that line (`template <>` specialisations are not) */
    size_t n;
} SrcScopes;

void srcscopes_build(const StrList *lines, SrcScopes *out);
void srcscopes_free(SrcScopes *s);

typedef struct {
    u32 name_line;        /* 1-based: the line of the parameter list's `(`, which follows the function's name */
    u32 init_line;        /* the member-initializer list's `:` (0: none) */
    u32 open_line;        /* the body's `{` */
    u32 close_line;       /* its matching `}` */
    u32 first_line;       /* the line VC9 records first: open_line, or name_line when `rule` says why */
    bool member_template; /* the definition has a `template <...>` header of its own */
    bool in_class;        /* defined in its class's body */
    bool in_class_tpl;    /* ... of a class template */
    const char *rule;     /* static text, or NULL when first_line is the `{`'s */
} SrcDef;

/* The function definition that starts at 0-based line `start` (its first line, after its annotation and comments):
 * false when a `;` at depth 0, or a `// match:`/`// data:`/`// vtable:`/`// addr:` line, comes before its body.
 * `is_ctor`: the PDB names a constructor (srcdef_is_ctor_name). `scopes` may be NULL: the definition is then taken
 * as one outside any class. */
bool srcdef_find(const StrList *lines, const SrcScopes *scopes, size_t start, bool is_ctor, SrcDef *out);

/* A `// match: 0x<va>` comment at the end of the line of a one-line function definition (docs/match.md,
 * "Annotations"): the line holds the whole definition, its parameter list to its closing brace, and nothing after it but
 * comments; or the constructor's on a UnitTest macro line (below). */
typedef struct {
    u32 va;
    size_t comment; /* offset of the comment's `//` */
    size_t marks;   /* offset past the address: "" or further `// ...` comments, `// stop: <reason>` among them */
} SrcLineMatch;

/* True when `line` ends in such a comment (*out may be NULL). The line must not start inside a block comment. */
bool srcdef_line_match(const char *line, SrcLineMatch *out);

/* True when the code of `line` is one whole function definition, so that a `// match:` comment may end it; *end (may
 * be NULL) gets the offset just past its last character of code. */
bool srcdef_one_line_def(const char *line, size_t *end);

/* The body of the first `// <word>...` comment ("stop:", "pending:") in the marks of an end-of-line annotation
 * (`line + marks`), or NULL; it runs to the end of the line. */
const char *srcdef_line_mark(const char *marks, const char *word);

/* A UnitTest macro line (docs/match.md, "Annotations"): `ASURA_UNITTEST_TEST(Group, Name)` or
 * `ASURA_UNITTEST_TEST_DERIVED(Base, Group, Name)`, alone on its line but for comments. It expands to the class
 * `<Group><Name>Test` with its constructor, the global `<Group><Name>Instance`, and the head of
 * `<Group><Name>Test::PerformTest`, whose body follows on the next lines. The line's end may carry the addresses of the
 * first three, in this order, each at most once: `// vtable: 0x<va> // data: 0x<va> // match: 0x<constructor>`, then the
 * constructor's `// stop:` or `// pending:`. PerformTest's own `// match:` stands above the line, as any function's. */
enum { SRC_TEST_VTABLE, SRC_TEST_DATA, SRC_TEST_MATCH, SRC_TEST_COUNT };
typedef struct {
    u32 va[SRC_TEST_COUNT];    /* 0: not given */
    size_t at[SRC_TEST_COUNT]; /* offset of the address */
    size_t comment, marks;     /* of the constructor's `// match:`, as in SrcLineMatch */
} SrcTestAddrs;

/* "<Group><Name>" when `line` is a UnitTest macro line (allocated), else NULL. */
char *srcdef_test_name(const char *line);

/* The addresses at the end of a UnitTest macro line; false when it is not one, or when they are malformed
 * (srcdef_line_end_error says why). */
bool srcdef_test_addrs(const char *line, SrcTestAddrs *out);

/* What is wrong with the annotation comments after a line's code (static text), or NULL: malformed ones on a UnitTest
 * macro line, or several addresses at the end of any other line. The line must not start inside a block comment. */
const char *srcdef_line_end_error(const char *line);

/* The definition that an annotation at the end of 0-based line `at` describes: the line itself for a UnitTest macro
 * line's constructor, else srcdef_find's. */
bool srcdef_find_line_end(const StrList *lines, const SrcScopes *scopes, size_t at, bool is_ctor, SrcDef *out);

/* The addresses of a `// data:` or `// vtable:` annotation, after its keyword: `0x<va>`, or the instances of a template
 * separated by commas (`0x<va>, 0x<va>`), with nothing after them but the line's end or a `//` comment. Appended to
 * *out; *end (may be NULL) gets the first character past them. False, *out as before, when they are malformed. */
bool srcdef_addrs(const char *s, U32Vec *out, const char **end);

/* True when `text` starts with a `template <...>` header with parameters (not an explicit specialization's
 * `template <>`): what it defines has instances, each with an address of its own. */
bool srcdef_is_template(const char *text);

/* A `// data:` comment at the end of the line of a variable's definition (docs/match.md, "Annotations"): the line holds
 * the whole definition, one variable from its type to its `;` (a `template <...>` header may stand on the line above),
 * and nothing after it but comments, the first of them this one. */
typedef struct {
    U32Vec vas;       /* the addresses: several only for a template's instances. The caller frees them */
    size_t comment;   /* offset of the comment's `//` */
    size_t addrs;     /* offset of the first address */
    size_t marks;     /* offset past the addresses: "" or further `// ...` comments, `// stop: <reason>` among them */
    bool is_template; /* srcdef_is_template of the definition */
} SrcLineData;

/* True when 0-based line `at` ends in such a comment. False when it has none, or when *err (static text) says what is
 * wrong with it. The line must not start inside a block comment; a UnitTest macro line's is srcdef_test_addrs's. */
bool srcdef_line_data(const StrList *lines, size_t at, SrcLineData *out, const char **err);

/* True when a PDB procedure name is a constructor's: its last two `::` components (template arguments aside) are the
 * same name ("Foo::Foo", "Bar<int>::Bar<int>", "Ns::Baz::Baz"). */
bool srcdef_is_ctor_name(const char *pdb_name);
