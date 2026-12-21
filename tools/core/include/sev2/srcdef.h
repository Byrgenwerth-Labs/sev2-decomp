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

/* True when a PDB procedure name is a constructor's: its last two `::` components (template arguments aside) are the
 * same name ("Foo::Foo", "Bar<int>::Bar<int>", "Ns::Baz::Baz"). */
bool srcdef_is_ctor_name(const char *pdb_name);
