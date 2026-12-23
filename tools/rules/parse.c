/* The structure of a source file, found without a full parse: matching brackets, namespaces, class definitions
 * and their members, function bodies, and the namespace-scope declarations that R2 is about. */
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "internal.h"

/* ---- brackets -------------------------------------------------------------------------------------------------- */

static char punct1(const SrcFile *f, u32 ci) {
    const Tok *t = rl_ctok(f, ci);
    return t->kind == TK_PUNCT && t->len == 1 ? f->text[t->off] : 0;
}

void rl_parse_brackets(SrcFile *f) {
    size_t n = f->code.len;
    f->match = xmalloc((n + 1) * sizeof *f->match);
    for (size_t i = 0; i <= n; i++) f->match[i] = NONE;
    U32Vec stack = {0};
    for (u32 i = 0; i < n; i++) {
        char ch = punct1(f, i);
        if (ch == '(' || ch == '[' || ch == '{') {
            vec_push(&stack, i);
        } else if (ch == ')' || ch == ']' || ch == '}') {
            char want = ch == ')' ? '(' : ch == ']' ? '[' : '{';
            size_t k = stack.len;
            /* a ')' or ']' matches above the innermost '{' only; a '}' closes what is open inside its '{' */
            while (k > 0 && punct1(f, stack.data[k - 1]) != want) {
                if (ch != '}' && punct1(f, stack.data[k - 1]) == '{') {
                    k = 0;
                    break;
                }
                k--;
            }
            if (k == 0) continue;
            u32 o = stack.data[k - 1];
            f->match[o] = i;
            f->match[i] = o;
            stack.len = k - 1;
        }
    }
    vec_free(&stack);
}

/* ---- names ----------------------------------------------------------------------------------------------------- */

static bool word_char(char c) { return isalnum((unsigned char)c) || c == '_' || c == '$' || (unsigned char)c >= 0x80; }

char *rl_join_tokens(const SrcFile *f, u32 a, u32 b) {
    StrBuf sb = {0};
    for (u32 i = a; i < b && i < f->code.len; i++) {
        const Tok *t = rl_ctok(f, i);
        const char *s = f->text + t->off;
        if (sb.len && word_char(sb.data[sb.len - 1]) && word_char(s[0])) sb_putc(&sb, ' ');
        sb_append(&sb, s, t->len);
    }
    return sb_detach(&sb);
}

char *rl_name_key(const char *name) {
    StrBuf sb = {0};
    for (const char *p = name; *p; p++) {
        if (*p != ' ' && *p != '\t') sb_putc(&sb, *p);
    }
    return sb_detach(&sb);
}

char *rl_name_erased(const char *key) {
    StrBuf sb = {0};
    int depth = 0;
    for (const char *p = key; *p; p++) {
        if (*p == '<') depth++;
        else if (*p == '>' && depth) depth--;
        else if (!depth) sb_putc(&sb, *p);
    }
    return sb_detach(&sb);
}

static const char *const KEYWORDS[] = {"alignof",      "asm",         "auto",        "bool",
                                       "break",        "case",        "catch",       "char",
                                       "class",        "const",       "const_cast",  "continue",
                                       "default",      "delete",      "do",          "double",
                                       "dynamic_cast", "else",        "enum",        "explicit",
                                       "export",       "extern",      "false",       "float",
                                       "for",          "friend",      "goto",        "if",
                                       "inline",       "int",         "long",        "mutable",
                                       "namespace",    "new",         "operator",    "private",
                                       "protected",    "public",      "register",    "reinterpret_cast",
                                       "return",       "short",       "signed",      "sizeof",
                                       "static",       "static_cast", "struct",      "switch",
                                       "template",     "this",        "throw",       "true",
                                       "try",          "typedef",     "typeid",      "typename",
                                       "union",        "unsigned",    "using",       "virtual",
                                       "void",         "volatile",    "wchar_t",     "while",
                                       "__asm",        "_asm",        "__declspec",  "__forceinline",
                                       "__inline",     "__int8",      "__int16",     "__int32",
                                       "__int64",      "__cdecl",     "__stdcall",   "__fastcall",
                                       "__thiscall",   "__try",       "__except",    "__finally",
                                       "__leave",      "__pragma",    "__alignof",   "__uuidof",
                                       "__assume",     "__restrict",  "__unaligned", "__ptr64",
                                       "__w64"};

bool rl_is_keyword(const char *s, size_t n) {
    for (size_t i = 0; i < COUNTOF(KEYWORDS); i++) {
        if (strlen(KEYWORDS[i]) == n && memcmp(KEYWORDS[i], s, n) == 0) return true;
    }
    return false;
}

static const char *const BUILTIN[] = {"void",    "bool",   "char",    "short",   "int",
                                      "long",    "float",  "double",  "signed",  "unsigned",
                                      "wchar_t", "__int8", "__int16", "__int32", "__int64"};

bool rl_is_builtin_type(const SrcFile *f, u32 ci) {
    if (!rl_cident(f, ci)) return false;
    for (size_t i = 0; i < COUNTOF(BUILTIN); i++) {
        if (rl_ceq(f, ci, BUILTIN[i])) return true;
    }
    return false;
}

static bool ckeyword(const SrcFile *f, u32 ci) {
    if (!rl_cident(f, ci)) return false;
    const Tok *t = rl_ctok(f, ci);
    return rl_is_keyword(f->text + t->off, t->len);
}

u32 rl_skip_angles(const SrcFile *f, u32 ci, u32 end) {
    int depth = 0;
    for (u32 k = ci; k < end && k < f->code.len; k++) {
        if (rl_ceq(f, k, "<")) {
            depth++;
        } else if (rl_ceq(f, k, ">")) {
            if (--depth <= 0) return k + 1;
        } else if (rl_ceq(f, k, ">>")) {
            depth -= 2;
            if (depth <= 0) return k + 1;
        } else if (rl_ceq(f, k, "(") || rl_ceq(f, k, "[")) {
            if (f->match[k] == NONE) return NONE;
            k = f->match[k];
        } else if (rl_ceq(f, k, ";") || rl_ceq(f, k, "{") || rl_ceq(f, k, "}")) {
            return NONE;
        }
    }
    return NONE;
}

/* From '>' at ci back to its '<'; NONE when there is none. */
static u32 back_angles(const SrcFile *f, u32 ci, u32 floor) {
    int depth = 0;
    for (u32 k = ci + 1; k-- > floor;) {
        if (rl_ceq(f, k, ">")) depth++;
        else if (rl_ceq(f, k, ">>")) depth += 2;
        else if (rl_ceq(f, k, "<") && --depth == 0) return k;
        else if (rl_ceq(f, k, ";") || rl_ceq(f, k, "{") || rl_ceq(f, k, "}")) return NONE;
    }
    return NONE;
}

/* Extends a name starting at `start` backwards over "A::", "A<T>::" and a leading "::". */
static u32 qualify_back(const SrcFile *f, u32 start, u32 floor) {
    while (start > floor && rl_ceq(f, start - 1, "::")) {
        u32 k = start - 1;
        if (k > floor && rl_ceq(f, k - 1, ">")) {
            u32 lt = back_angles(f, k - 1, floor);
            if (lt == NONE || lt == floor || !rl_cident(f, lt - 1)) break;
            start = lt - 1;
        } else if (k > floor && rl_cident(f, k - 1) && !ckeyword(f, k - 1)) {
            start = k - 1;
        } else {
            start = k; /* "::f" */
            break;
        }
    }
    return start;
}

char *rl_qualified_name_before(const SrcFile *f, u32 lparen, u32 floor) {
    if (lparen == NONE || lparen <= floor) return NULL;
    u32 k = lparen - 1, start = NONE;
    if (rl_ceq(f, k, ")") && k >= floor + 2 && rl_ceq(f, k - 1, "(") && rl_ceq(f, k - 2, "operator")) {
        start = k - 2; /* operator() */
    } else {
        for (u32 b = k + 1; b-- > floor && k - b < 6;) {
            if (rl_ceq(f, b, "operator")) {
                start = b;
                break;
            }
            if (rl_ceq(f, b, "(") || rl_ceq(f, b, ")") || rl_ceq(f, b, ";") || rl_ceq(f, b, ",") || rl_ceq(f, b, "{") ||
                rl_ceq(f, b, "}"))
                break;
        }
        if (start == NONE) {
            if (!rl_cident(f, k)) return NULL;
            start = k;
            if (start > floor && rl_ceq(f, start - 1, "~")) start--;
        }
    }
    start = qualify_back(f, start, floor);
    char *name = rl_join_tokens(f, start, lparen);
    if (!*name || rl_is_keyword(name, strlen(name))) {
        free(name);
        return NULL;
    }
    return name;
}

static bool is_callconv(const SrcFile *f, u32 ci) {
    static const char *const CC[] = {"__cdecl",  "__stdcall", "__fastcall", "__thiscall", "WINAPI",
                                     "APIENTRY", "CALLBACK",  "__clrcall",  "_cdecl",     "_stdcall"};
    for (size_t i = 0; i < COUNTOF(CC); i++) {
        if (rl_ceq(f, ci, CC[i])) return true;
    }
    return false;
}

u32 rl_decl_name(const SrcFile *f, u32 a, u32 end, bool *func) {
    *func = false;
    u32 last = NONE;
    bool op = false;
    for (u32 j = a; j < end && j < f->code.len; j++) {
        const Tok *t = rl_ctok(f, j);
        if (rl_ceq(f, j, "<") && j > a && rl_cident(f, j - 1) && !op) {
            u32 k = rl_skip_angles(f, j, end);
            if (k == NONE) return last;
            j = k - 1;
            continue;
        }
        if (rl_ceq(f, j, "(")) {
            u32 k = j + 1;
            while (is_callconv(f, k)) k++;
            bool member_ptr = rl_cident(f, k) && rl_ceq(f, k + 1, "::") && rl_ceq(f, k + 2, "*");
            if (!op && (rl_ceq(f, k, "*") || rl_ceq(f, k, "&") || member_ptr)) {
                while (k < end &&
                       (rl_ceq(f, k, "*") || rl_ceq(f, k, "&") || rl_ceq(f, k, "const") || rl_ceq(f, k, "volatile") ||
                        (rl_cident(f, k) && rl_ceq(f, k + 1, "::")) || rl_ceq(f, k, "::"))) {
                    k += rl_cident(f, k) && rl_ceq(f, k + 1, "::") ? 2 : 1;
                }
                return rl_cident(f, k) ? k : NONE;
            }
            if (last != NONE) *func = true;
            return last;
        }
        if (rl_ceq(f, j, "[") || rl_ceq(f, j, "=") || rl_ceq(f, j, ";") || rl_ceq(f, j, ",") || rl_ceq(f, j, ":") ||
            rl_ceq(f, j, "{")) {
            if (rl_ceq(f, j, "=") && op) continue; /* operator= */
            return last;
        }
        if (rl_ceq(f, j, "operator")) {
            op = true;
            last = j;
            if (rl_ceq(f, j + 1, "(") && rl_ceq(f, j + 2, ")")) j += 2;
            continue;
        }
        if (t->kind == TK_IDENT && !op) last = j;
    }
    return last;
}

/* The name of a member function from its name token (decl_name's) to its '(': "~Foo", "operator==". */
static char *member_func_name(const SrcFile *f, u32 name, u32 lparen) {
    if (rl_ceq(f, name, "operator")) {
        u32 e = lparen;
        if (rl_ceq(f, name + 1, "(") && rl_ceq(f, name + 2, ")")) e = name + 3;
        for (u32 k = name + 1; k < f->code.len && e == lparen; k++) {
            if (rl_ceq(f, k, "(")) {
                e = k;
                break;
            }
        }
        return rl_join_tokens(f, name, e);
    }
    if (name > 0 && rl_ceq(f, name - 1, "~")) return rl_join_tokens(f, name - 1, name + 1);
    return rl_ctext(f, name);
}

/* ---- the scope walk -------------------------------------------------------------------------------------------- */

typedef struct {
    Run *run;
    SrcFile *f;
} Ps;

static void parse_scope(Ps *ps, u32 i, u32 end, u32 cls, const char *prefix);

static bool is_class_key(const SrcFile *f, u32 ci) {
    return rl_ceq(f, ci, "class") || rl_ceq(f, ci, "struct") || rl_ceq(f, ci, "union") || rl_ceq(f, ci, "enum");
}

static u8 key_of(const SrcFile *f, u32 ci) {
    return rl_ceq(f, ci, "class")    ? KEY_CLASS
           : rl_ceq(f, ci, "struct") ? KEY_STRUCT
           : rl_ceq(f, ci, "union")  ? KEY_UNION
                                     : KEY_ENUM;
}

/* Skips __declspec(...) and alignas(...) groups at ci. */
static u32 skip_declspecs(const SrcFile *f, u32 ci, u32 end) {
    while (ci < end && (rl_ceq(f, ci, "__declspec") || rl_ceq(f, ci, "alignas")) && rl_ceq(f, ci + 1, "(") &&
           f->match[ci + 1] != NONE)
        ci = f->match[ci + 1] + 1;
    return ci;
}

/* A class head from its key to '{': [class|struct after enum] [__declspec(...)] [name] [final] [: bases].
 * *name_a and *name_b bound the name's tokens (equal: anonymous). */
static bool class_head(const SrcFile *f, u32 key, u32 brace, u32 *name_a, u32 *name_b) {
    u32 k = key + 1;
    if (rl_ceq(f, key, "enum") && (rl_ceq(f, k, "class") || rl_ceq(f, k, "struct"))) k++;
    k = skip_declspecs(f, k, brace);
    *name_a = *name_b = k;
    if (rl_ceq(f, k, "::")) k++;
    while (k < brace && rl_cident(f, k) && !rl_ceq(f, k, "final") && !rl_ceq(f, k, "sealed")) {
        k++;
        if (rl_ceq(f, k, "<")) {
            k = rl_skip_angles(f, k, brace);
            if (k == NONE) return false;
        }
        if (!rl_ceq(f, k, "::")) break;
        k++;
    }
    *name_b = k;
    while (rl_ceq(f, k, "final") || rl_ceq(f, k, "sealed") || rl_ceq(f, k, "abstract")) k++;
    if (k == brace) return true;
    if (!rl_ceq(f, k, ":")) return false;
    for (; k < brace; k++) {
        if (rl_ceq(f, k, ";") || rl_ceq(f, k, "=")) return false;
    }
    return true;
}

static char *qualify(const char *prefix, const char *name) {
    return *prefix ? xprintf("%s::%s", prefix, name) : xstrdup(name);
}

static bool any_token(const SrcFile *f, u32 a, u32 b, const char *s) {
    for (u32 k = a; k < b && k < f->code.len; k++) {
        if (rl_ceq(f, k, s)) return true;
    }
    return false;
}

/* The member functions and data members of a class declaration [a, end) (end: its ';' or the body's '{'). */
static void add_members(Ps *ps, u32 cls, u32 a, u32 end) {
    SrcFile *f = ps->f;
    if (rl_ceq(f, a, "friend") || rl_ceq(f, a, "using") || rl_ceq(f, a, "static_assert")) return;
    bool tdef = rl_ceq(f, a, "typedef");
    bool func = false;
    u32 name = rl_decl_name(f, a, end, &func);
    if (name == NONE) return;
    if (func) {
        u32 lparen = name + 1;
        while (lparen < end && !rl_ceq(f, lparen, "(")) lparen++;
        if (rl_ceq(f, name, "operator") && rl_ceq(f, name + 1, "(") && rl_ceq(f, name + 2, ")")) lparen = name + 3;
        Member m = {member_func_name(f, name, lparen),
                    rl_ctok(f, name)->line,
                    true,
                    any_token(f, a, name, "virtual"),
                    any_token(f, a, name, "static"),
                    tdef,
                    false};
        vec_push(&f->classes.data[cls].members, m);
        return;
    }
    /* data members: one per declarator */
    bool stat = any_token(f, a, end, "static"), vol = false;
    u32 seg = a;
    for (u32 k = a; k <= end; k++) {
        if (k < end && rl_ceq(f, k, "<") && k > a && rl_cident(f, k - 1)) {
            u32 s = rl_skip_angles(f, k, end);
            if (s == NONE) return;
            k = s - 1;
            continue;
        }
        if (k < end && (rl_ceq(f, k, "(") || rl_ceq(f, k, "[") || rl_ceq(f, k, "{"))) {
            if (f->match[k] == NONE) return;
            k = f->match[k];
            continue;
        }
        if (k < end && rl_ceq(f, k, "volatile")) vol = true;
        if (k == end || rl_ceq(f, k, ",")) {
            bool fn;
            u32 n = rl_decl_name(f, seg, k, &fn);
            if (n != NONE && !ckeyword(f, n)) {
                Member m = {rl_ctext(f, n), rl_ctok(f, n)->line, false, false, stat, tdef, vol};
                vec_push(&f->classes.data[cls].members, m);
            }
            seg = k + 1;
        }
    }
}

/* Whether the declaration [a, name) makes the declared object const at its top level. */
static bool top_level_const(const SrcFile *f, u32 a, u32 name) {
    u32 last_ptr = NONE;
    for (u32 k = a; k < name; k++) {
        if (rl_ceq(f, k, "*") || rl_ceq(f, k, "&")) last_ptr = k;
    }
    for (u32 k = last_ptr == NONE ? a : last_ptr + 1; k < name; k++) {
        if (rl_ceq(f, k, "const")) return true;
    }
    return any_token(f, a, name, "constexpr");
}

/* A namespace-scope declaration [a, semi): forward declarations, extern declarations, globals in headers. */
static void namespace_decl(Ps *ps, u32 a, u32 semi, const char *prefix, bool templated) {
    SrcFile *f = ps->f;
    Run *run = ps->run;
    if (rl_ceq(f, a, "typedef") || rl_ceq(f, a, "using") || rl_ceq(f, a, "friend") || rl_ceq(f, a, "static_assert"))
        return;
    bool func = false;
    u32 name = rl_decl_name(f, a, semi, &func);
    if (name == NONE || ckeyword(f, name)) return;
    bool ext = any_token(f, a, name, "extern");
    if (!func && any_token(f, a, semi, "volatile")) {
        NameUse v = {rl_ctext(f, name), rl_ctok(f, name)->line};
        vec_push(&f->vol_globals, v);
    }
    if (ext) {
        if (!f->header) {
            if (func) {
                rl_finding(run, f, rl_ctok(f, a)->line, "R25", RULES_WARNING,
                           "an extern function declaration in a unit: declare it once, in its module's header");
            } else {
                char *n = rl_ctext(f, name);
                rl_finding(run, f, rl_ctok(f, a)->line, "R2", RULES_ERROR,
                           "extern `%s` in a unit: declare the global once, in its owner's header", n);
                free(n);
            }
        } else if (!func) {
            u32 start = name;
            start = qualify_back(f, start, a);
            StrBuf type = {0};
            char *t1 = rl_join_tokens(f, a, start), *t2 = rl_join_tokens(f, name + 1, semi);
            sb_printf(&type, "%s%s%s", t1, *t2 ? " " : "", t2);
            free(t1);
            free(t2);
            ExternDecl e = {rl_join_tokens(f, start, name + 1), sb_detach(&type), rl_ctok(f, a)->line};
            char *q = qualify(prefix, e.name);
            free(e.name);
            e.name = q;
            vec_push(&f->externs, e);
        }
        return;
    }
    if (func) return;
    if (!f->header || templated || any_token(f, a, name, "static") || top_level_const(f, a, name)) return;
    for (u32 k = a; k < name; k++) {
        if (rl_ceq(f, k, "__declspec") && rl_ceq(f, k + 2, "selectany")) return;
    }
    char *n = rl_join_tokens(f, qualify_back(f, name, a), name + 1);
    rl_finding(run, f, rl_ctok(f, name)->line, "R2", RULES_ERROR,
               "`%s` is defined in a header: every unit that includes it defines it; declare it extern here and "
               "define it in its owner's unit",
               n);
    free(n);
}

/* A class definition: key at `key`, body [open, close]. Returns its index. */
static u32 add_class(Ps *ps, u32 a, u32 key, u32 open, u32 close, u32 cls, const char *prefix, bool templated) {
    SrcFile *f = ps->f;
    u32 na, nb;
    class_head(f, key, open, &na, &nb);
    ClassDef c = {0};
    c.kw = key_of(f, key);
    c.line = rl_ctok(f, key)->line;
    c.key_tok = key;
    c.open = open;
    c.close = close;
    c.templated = templated;
    c.anonymous = na == nb;
    c.owner = NONE;
    if (cls != NONE) c.owner = f->classes.data[cls].anonymous ? f->classes.data[cls].owner : cls;
    if (c.anonymous) {
        /* typedef struct { ... } Name; names it */
        c.name = xstrdup("");
        if (rl_ceq(f, a, "typedef")) {
            u32 k = close + 1;
            while (k < f->code.len && (rl_ceq(f, k, "*") || rl_ceq(f, k, "const"))) k++;
            if (rl_cident(f, k) && !ckeyword(f, k)) {
                char *n = rl_ctext(f, k);
                free(c.name);
                c.name = qualify(prefix, n);
                free(n);
                c.anonymous = false;
            }
        }
    } else {
        char *n = rl_join_tokens(f, na, nb);
        c.name = qualify(prefix, n);
        free(n);
    }
    c.key = rl_name_key(c.name);
    vec_push(&f->classes, c);
    u32 ci = (u32)(f->classes.len - 1);
    if (c.kw != KEY_ENUM) {
        const ClassDef *cd = &f->classes.data[ci];
        char *inner = xstrdup(cd->anonymous ? prefix : cd->name);
        parse_scope(ps, open + 1, close, ci, inner);
        free(inner);
    }
    return ci;
}

static void add_body(Ps *ps, u32 a, u32 lparen, u32 open, u32 close, u32 cls, const char *prefix) {
    SrcFile *f = ps->f;
    Body b = {a, lparen, f->match[lparen], open, close, NULL, cls};
    char *n = rl_qualified_name_before(f, lparen, a);
    if (n && cls != NONE && !f->classes.data[cls].anonymous) {
        char *q = qualify(prefix, n);
        free(n);
        n = q;
    }
    char *test = rl_test_name(f, rl_ctok(f, a)->off);
    if (test) { /* a UnitTest macro line: its arguments are no parameters, the body is PerformTest's */
        free(n);
        n = xprintf("%sTest::PerformTest", test);
        free(test);
        b.rparen = NONE;
    }
    b.name = n ? n : xstrdup("");
    vec_push(&f->bodies, b);
}

/* Skips a macro invocation that ends without a ';' (ASURA_DECLARE_CLASS(Foo)): an upper-case name and its
 * arguments at the start of a declaration. Returns the next index, or NONE when ci starts none. */
static u32 skip_macro_call(const SrcFile *f, u32 ci, u32 end) {
    if (!rl_cident(f, ci) || !rl_ceq(f, ci + 1, "(") || f->match[ci + 1] == NONE) return NONE;
    const Tok *t = rl_ctok(f, ci);
    bool upper = false;
    for (u32 k = 0; k < t->len; k++) {
        char ch = f->text[t->off + k];
        if (islower((unsigned char)ch)) return NONE;
        if (isupper((unsigned char)ch)) upper = true;
    }
    if (!upper || t->len < 3) return NONE;
    u32 k = f->match[ci + 1] + 1;
    if (k < end && rl_ceq(f, k, ";")) k++;
    return k;
}

/* One declaration from i; returns the index after it. */
static u32 parse_decl(Ps *ps, u32 i, u32 end, u32 cls, const char *prefix, bool templated) {
    SrcFile *f = ps->f;
    u32 key = NONE, lparen = NONE;
    bool assign = false;
    for (u32 j = i; j < end; j++) {
        if (rl_ceq(f, j, "(")) {
            bool spec = j > i &&
                        (rl_ceq(f, j - 1, "__declspec") || rl_ceq(f, j - 1, "alignas") || rl_ceq(f, j - 1, "__pragma"));
            bool call_op = j > i && rl_ceq(f, j - 1, "operator") && rl_ceq(f, j + 1, ")"); /* operator()(...) */
            if (!spec && !call_op && lparen == NONE && !assign) lparen = j;
            if (f->match[j] == NONE) return end;
            j = f->match[j];
            continue;
        }
        if (rl_ceq(f, j, "[")) {
            if (f->match[j] == NONE) return end;
            j = f->match[j];
            continue;
        }
        if (rl_ceq(f, j, "=") && !(j > i && rl_ceq(f, j - 1, "operator"))) {
            assign = true;
            continue;
        }
        if (rl_ceq(f, j, ";")) {
            if (key == i) {
                /* a forward declaration: class-key [__declspec(...)] name ; */
                u32 na = skip_declspecs(f, key + 1, j), nb = na;
                while (nb < j && (rl_cident(f, nb) || rl_ceq(f, nb, "::"))) nb++;
                if (nb == j && na < j) {
                    char *n = rl_join_tokens(f, na, nb);
                    FwdDecl d = {qualify(prefix, n), NULL, rl_ctok(f, key)->line, key_of(f, key)};
                    d.key = rl_name_key(d.name);
                    free(n);
                    vec_push(&f->fwds, d);
                    return j + 1;
                }
            }
            if (cls != NONE) add_members(ps, cls, i, j);
            else namespace_decl(ps, i, j, prefix, templated);
            return j + 1;
        }
        if (rl_ceq(f, j, "{")) {
            u32 close = f->match[j];
            if (close == NONE || close > end) return end;
            u32 na, nb;
            if (key != NONE && lparen == NONE && !assign && class_head(f, key, j, &na, &nb)) {
                add_class(ps, i, key, j, close, cls, prefix, templated);
                /* the declarators after the body: a typedef's name, or variables (or members) of the class */
                u32 semi = close + 1;
                while (semi < end && !rl_ceq(f, semi, ";")) {
                    if ((rl_ceq(f, semi, "(") || rl_ceq(f, semi, "[") || rl_ceq(f, semi, "{")) &&
                        f->match[semi] != NONE)
                        semi = f->match[semi];
                    semi++;
                }
                if (semi > close + 1 && !rl_ceq(f, i, "typedef")) {
                    if (cls != NONE) add_members(ps, cls, close + 1, semi);
                    else namespace_decl(ps, close + 1, semi, prefix, templated);
                }
                return semi < end ? semi + 1 : end;
            }
            if (assign) {
                j = close;
                continue;
            }
            if (lparen != NONE) {
                if (cls != NONE) add_members(ps, cls, i, j);
                add_body(ps, i, lparen, j, close, cls, prefix);
                return close + 1;
            }
            return close + 1;
        }
        if (rl_ceq(f, j, "}")) return j + 1;
        if (key == NONE && lparen == NONE && !assign && is_class_key(f, j)) key = j;
    }
    return end;
}

static void parse_scope(Ps *ps, u32 i, u32 end, u32 cls, const char *prefix) {
    SrcFile *f = ps->f;
    bool templated = cls != NONE && f->classes.data[cls].templated;
    bool next_templated = false;
    while (i < end) {
        if (rl_ceq(f, i, ";")) {
            i++;
            continue;
        }
        if (cls != NONE && (rl_ceq(f, i, "public") || rl_ceq(f, i, "protected") || rl_ceq(f, i, "private")) &&
            rl_ceq(f, i + 1, ":")) {
            i += 2;
            continue;
        }
        if (rl_ceq(f, i, "namespace")) {
            u32 k = i + 1, na = k;
            while (rl_cident(f, k) || (rl_ceq(f, k, "::") && rl_cident(f, k + 1))) k++;
            char *name = rl_join_tokens(f, na, k);
            if (rl_ceq(f, k, "{") && f->match[k] != NONE && f->match[k] <= end) {
                char *inner = *name ? qualify(prefix, name) : xstrdup(prefix);
                parse_scope(ps, k + 1, f->match[k], NONE, inner);
                free(inner);
                i = f->match[k] + 1;
            } else {
                while (i < end && !rl_ceq(f, i, ";")) i++;
                i++;
            }
            free(name);
            continue;
        }
        if (rl_ceq(f, i, "extern") && i + 2 < end && rl_ctok(f, i + 1)->kind == TK_STRING && rl_ceq(f, i + 2, "{") &&
            f->match[i + 2] != NONE) {
            parse_scope(ps, i + 3, f->match[i + 2], cls, prefix);
            i = f->match[i + 2] + 1;
            continue;
        }
        if (rl_ceq(f, i, "template")) {
            if (rl_ceq(f, i + 1, "<")) {
                u32 k = rl_skip_angles(f, i + 1, end);
                if (k == NONE) {
                    i++;
                    continue;
                }
                i = k;
                next_templated = true;
            } else {
                i++;
            }
            continue;
        }
        if (rl_ceq(f, i, "using")) {
            while (i < end && !rl_ceq(f, i, ";")) i++;
            i++;
            continue;
        }
        u32 m = skip_macro_call(f, i, end);
        if (m != NONE && !rl_ceq(f, m, "{") && !rl_ceq(f, m, ":") && !rl_ceq(f, m, "const") && !rl_ceq(f, m, "=")) {
            i = m;
            continue;
        }
        u32 next = parse_decl(ps, i, end, cls, prefix, templated || next_templated);
        next_templated = false;
        i = next > i ? next : i + 1;
    }
}

void rl_parse_structure(Run *run, SrcFile *f) {
    Ps ps = {run, f};
    parse_scope(&ps, 0, (u32)f->code.len, NONE, "");
}
