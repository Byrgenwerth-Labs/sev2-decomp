/* The token patterns of a whole file: assembly (R18), steering (R17), casts (R4, R19), decompiler names and
 * placeholders (R7), the dialect (R22) and the encoding (R23). */
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "internal.h"

/* ---- helpers over every token (directives included) ----------------------------------------------------------- */

static const Tok *tk(const SrcFile *f, size_t i) { return i < f->toks.len ? &f->toks.data[i] : NULL; }

static bool tkeq(const SrcFile *f, size_t i, const char *s) {
    const Tok *t = tk(f, i);
    return t && rl_teq(f, t, s);
}

/* The token after i in the same stream: inside one directive, or in the code. */
static bool same_stream(const SrcFile *f, size_t i, size_t j) {
    const Tok *a = tk(f, i), *b = tk(f, j);
    return a && b && a->dir == b->dir;
}

static bool next_is(const SrcFile *f, size_t i, const char *s) { return same_stream(f, i, i + 1) && tkeq(f, i + 1, s); }

static char *ttext(const SrcFile *f, size_t i) {
    const Tok *t = tk(f, i);
    return xstrndup(f->text + t->off, t->len);
}

/* The code index of token i, or NONE for a directive's token. */
static u32 code_index(const SrcFile *f, size_t i) {
    size_t lo = 0, hi = f->code.len;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (f->code.data[mid] < i) lo = mid + 1;
        else hi = mid;
    }
    return lo < f->code.len && f->code.data[lo] == i ? (u32)lo : NONE;
}

/* The function body holding code index ci, or NONE. */
static u32 body_at(const SrcFile *f, u32 ci) {
    if (ci == NONE) return NONE;
    for (size_t b = 0; b < f->bodies.len; b++) {
        if (ci > f->bodies.data[b].open && ci < f->bodies.data[b].close) return (u32)b;
    }
    return NONE;
}

static const Annot *annot_of_body(const SrcFile *f, u32 b) {
    if (b == NONE) return NULL;
    for (size_t i = 0; i < f->annots.len; i++) {
        const Annot *a = &f->annots.data[i];
        if (a->kind == ANN_MATCH && a->open == f->bodies.data[b].open) return a;
    }
    return NULL;
}

static bool is_hex(const char *s, size_t n) {
    if (!n) return false;
    for (size_t i = 0; i < n; i++) {
        if (!isxdigit((unsigned char)s[i])) return false;
    }
    return true;
}

static bool is_dec(const char *s, size_t n) {
    if (!n) return false;
    for (size_t i = 0; i < n; i++) {
        if (!isdigit((unsigned char)s[i])) return false;
    }
    return true;
}

/* ---- R18: assembly --------------------------------------------------------------------------------------------- */

static void check_asm(Run *run, SrcFile *f, size_t i, u8 *body_done, const char *what) {
    u32 ci = code_index(f, i);
    u32 b = body_at(f, ci);
    const Annot *a = annot_of_body(f, b);
    if (a && a->original_asm) return;
    u32 line = tk(f, i)->line;
    if (b != NONE) {
        if (body_done[b]) return;
        /* an exception above the function covers its body: an original __asm helper */
        if (rl_marked(&f->excepts, rl_ctok(f, f->bodies.data[b].sig)->line, "R18")) return;
        if (rl_marked(&f->excepts, line, "R18")) return;
        body_done[b] = 1;
    }
    rl_finding(run, f, line, "R18", RULES_ERROR,
               "%s: a function the original wrote in assembly is `// stop: ORIGINAL-ASM: <evidence>`; an original "
               "__asm helper keeps `// RULE-EXCEPTION: R18, <evidence>`",
               what);
}

/* ---- R17: steering ------------------------------------------------------------------------------------------- */

static const char *const PRAGMA_OK[] = {"once",       "warning",   "pack",       "comment",        "message",
                                        "region",     "endregion", "push_macro", "pop_macro",      "include_alias",
                                        "deprecated", "hdrstop",   "component",  "detect_mismatch"};
static const char *const PRAGMA_STEER[] = {
    "optimize",  "inline_depth", "inline_recursion", "auto_inline",   "check_stack", "runtime_checks", "code_seg",
    "intrinsic", "function",     "strict_gs_check",  "float_control", "fenv_access", "fp_contract",    "alloc_text",
    "loop",      "omp"};

static bool in_list(const char *s, const char *const *list, size_t n) {
    for (size_t i = 0; i < n; i++) {
        if (strcmp(s, list[i]) == 0) return true;
    }
    return false;
}

static void check_pragma(Run *run, SrcFile *f, size_t name_tok) {
    const Tok *t = tk(f, name_tok);
    if (!t || t->kind != TK_IDENT) return;
    char *name = ttext(f, name_tok);
    if (in_list(name, PRAGMA_STEER, COUNTOF(PRAGMA_STEER))) {
        rl_finding(run, f, t->line, "R17", RULES_ERROR,
                   "#pragma %s steers code generation: a unit compiles with its module's own command line, unchanged",
                   name);
    } else if (!in_list(name, PRAGMA_OK, COUNTOF(PRAGMA_OK))) {
        rl_finding(run, f, t->line, "R17", RULES_WARNING,
                   "#pragma %s: not one of the pragmas the original plausibly used (once, warning, pack, comment, "
                   "...); it needs evidence",
                   name);
    }
    free(name);
}

/* ---- R7: names ------------------------------------------------------------------------------------------------- */

static bool prefix_hex(const char *s, size_t n, const char *prefix) {
    size_t p = strlen(prefix);
    return n > p && memcmp(s, prefix, p) == 0 && is_hex(s + p, n - p);
}

/* A name a decompiler makes up: Ghidra's FUN_00401000, DAT_, iVar1, local_8, param_1, in_EAX..., IDA's
 * sub_401000, loc_, dword_..., var_8, arg_4. */
static const char *decompiler_name(const char *s, size_t n) {
    static const char *const HEX[] = {"FUN_",       "DAT_",   "LAB_",    "SUB_",    "UNK_", "switchD_", "caseD_",
                                      "thunk_FUN_", "local_", "stack0x", "loc_",    "off_", "unk_",     "byte_",
                                      "word_",      "dword_", "qword_",  "flt_",    "dbl_", "stru_",    "asc_",
                                      "var_",       "arg_",   "j_sub_",  "nullsub_"};
    for (size_t i = 0; i < COUNTOF(HEX); i++) {
        if (prefix_hex(s, n, HEX[i])) return "a decompiler's name";
    }
    if (n > 4 && memcmp(s, "PTR_", 4) == 0) { /* PTR_FUN_00401000, PTR_s_text_00405000: ends with the address */
        size_t h = 0;
        while (h < n - 4 && isxdigit((unsigned char)s[n - 1 - h])) h++;
        if (h >= 6 && s[n - 1 - h] == '_') return "a decompiler's name";
    }
    if (n > 10 && memcmp(s, "extraout_", 9) == 0) return "a decompiler's name";
    if (n > 6 && memcmp(s, "unaff_", 6) == 0) return "a decompiler's name";
    if (n > 6 && memcmp(s, "param_", 6) == 0 && is_dec(s + 6, n - 6)) return "a decompiler's name";
    if (n > 9 && memcmp(s, "in_stack_", 9) == 0) return "a decompiler's name";
    if (n >= 5 && memcmp(s, "in_", 3) == 0 && isupper((unsigned char)s[3]) && isupper((unsigned char)s[4]))
        return "a decompiler's name";
    if ((n == 9 && memcmp(s, "undefined", 9) == 0) ||
        (n == 10 && memcmp(s, "undefined", 9) == 0 && strchr("1248", s[9])))
        return "a decompiler's type";
    /* [a-z]{1,5}Var\d+ and [a-z]{1,5}Stack_<hex> */
    size_t k = 0;
    while (k < n && k < 6 && islower((unsigned char)s[k])) k++;
    if (k >= 1 && k <= 5) {
        if (n > k + 3 && memcmp(s + k, "Var", 3) == 0 && is_dec(s + k + 3, n - k - 3)) return "a decompiler's name";
        if (n > k + 6 && memcmp(s + k, "Stack_", 6) == 0 && is_hex(s + k + 6, n - k - 6)) return "a decompiler's name";
    }
    if (prefix_hex(s, n, "sub_") && n - 4 != 8) return "a decompiler's name (the placeholder is sub_%08X)";
    return NULL;
}

/* AGENTS.md's placeholders: sub_<8 hex>, g_unk_<8 hex>, field<hex offset> (at least one digit). */
static int placeholder(const char *s, size_t n) {
    if (prefix_hex(s, n, "sub_") && n == 12) return 1;
    if (prefix_hex(s, n, "g_unk_")) return n == 14 ? 1 : 2;
    if (prefix_hex(s, n, "field")) {
        for (size_t i = 5; i < n; i++) {
            if (isdigit((unsigned char)s[i])) return 1;
        }
    }
    if (n > 8 && memcmp(s, "field_0x", 8) == 0) return 3;
    return 0;
}

/* ---- R4 and R19: casts ----------------------------------------------------------------------------------------- */

static bool operand_start(const SrcFile *f, u32 ci) {
    if (ci >= f->code.len) return false;
    const Tok *t = rl_ctok(f, ci);
    if (t->kind == TK_NUMBER || t->kind == TK_STRING || t->kind == TK_CHAR) return true;
    if (t->kind == TK_IDENT) {
        if (rl_ceq(f, ci, "this") || rl_ceq(f, ci, "sizeof") || rl_ceq(f, ci, "new") || rl_ceq(f, ci, "static_cast") ||
            rl_ceq(f, ci, "reinterpret_cast") || rl_ceq(f, ci, "const_cast") || rl_ceq(f, ci, "dynamic_cast"))
            return true;
        return !rl_is_keyword(f->text + t->off, t->len);
    }
    static const char *const P[] = {"(", "*", "&", "-", "+", "!", "~", "::", "++", "--"};
    for (size_t i = 0; i < COUNTOF(P); i++) {
        if (rl_teq(f, t, P[i])) return true;
    }
    return false;
}

typedef struct {
    u32 rp;        /* the ')' */
    bool ptr;      /* the type ends in '*' or '&' */
    bool void_ptr; /* void * or const void * */
    bool address;  /* a byte pointer or an integer: the types of address arithmetic */
} Cast;

static const char *const BYTE_TYPES[] = {"char", "BYTE",  "u8",   "uint8", "uint8_t",
                                         "byte", "UCHAR", "int8", "i8",    "__int8"};
static const char *const INT_TYPES[] = {"int",       "long",     "DWORD",    "u32",       "uint",
                                        "uint32",    "uint32_t", "int32",    "int32_t",   "size_t",
                                        "uintptr_t", "intptr_t", "UINT_PTR", "DWORD_PTR", "INT_PTR",
                                        "ULONG_PTR", "LONG_PTR", "unsigned", "UINT",      "ULONG"};

/* A C-style cast at '(' lp: a parenthesised type followed by an operand. */
static bool c_cast(const SrcFile *f, u32 lp, Cast *c) {
    if (!rl_ceq(f, lp, "(")) return false;
    u32 rp = f->match[lp];
    if (rp == NONE || rp == lp + 1) return false;
    if (lp > 0) {
        const Tok *p = rl_ctok(f, lp - 1);
        if (p->kind == TK_IDENT && !(rl_teq(f, p, "return") || rl_teq(f, p, "case") || rl_teq(f, p, "else") ||
                                     rl_teq(f, p, "throw") || rl_teq(f, p, "do") || rl_teq(f, p, "delete")))
            return false;
        if (p->kind == TK_NUMBER || p->kind == TK_STRING || rl_teq(f, p, ")") || rl_teq(f, p, "]") || rl_teq(f, p, ">"))
            return false;
    }
    if (!rl_cident(f, lp + 1) && !rl_ceq(f, lp + 1, "::")) return false; /* (*pfn)(x) calls through a pointer */
    u32 idents = 0, last_ident = NONE;
    for (u32 k = lp + 1; k < rp; k++) {
        const Tok *t = rl_ctok(f, k);
        if (t->kind == TK_IDENT) {
            idents++;
            last_ident = k;
        } else if (rl_teq(f, t, "<")) {
            u32 e = rl_skip_angles(f, k, rp);
            if (e == NONE) return false;
            k = e - 1;
        } else if (!(rl_teq(f, t, "::") || rl_teq(f, t, "*") || rl_teq(f, t, "&"))) {
            return false;
        }
    }
    if (!idents || !operand_start(f, rp + 1)) return false;
    /* "(a) - b" and "(a) * b" read as a cast only when the type is plainly one */
    if (idents == 1 && !rl_ceq(f, rp - 1, "*") && !rl_ceq(f, rp - 1, "&") && !rl_is_builtin_type(f, last_ident) &&
        (rl_ceq(f, rp + 1, "-") || rl_ceq(f, rp + 1, "+") || rl_ceq(f, rp + 1, "*") || rl_ceq(f, rp + 1, "&")))
        return false;
    c->rp = rp;
    c->ptr = rl_ceq(f, rp - 1, "*") || rl_ceq(f, rp - 1, "&");
    c->void_ptr = c->ptr && rl_ceq(f, rp - 2, "void") && rp - 2 > lp;
    c->address = false;
    u32 stars = 0;
    for (u32 k = lp + 1; k < rp; k++) stars += rl_ceq(f, k, "*");
    for (u32 k = lp + 1; k < rp && !c->address; k++) {
        for (size_t b = 0; b < COUNTOF(BYTE_TYPES); b++) {
            if (rl_ceq(f, k, BYTE_TYPES[b]) && stars == 1) c->address = true;
        }
        for (size_t b = 0; b < COUNTOF(INT_TYPES); b++) {
            if (rl_ceq(f, k, INT_TYPES[b]) && (stars == 0 || stars == 1)) c->address = true;
        }
    }
    return true;
}

static bool int_literal(const SrcFile *f, u32 ci) {
    if (ci >= f->code.len || rl_ctok(f, ci)->kind != TK_NUMBER) return false;
    const Tok *t = rl_ctok(f, ci);
    const char *s = f->text + t->off;
    if (t->len > 2 && s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) return true;
    for (u32 k = 0; k < t->len; k++) {
        if (s[k] == '.' || s[k] == 'e' || s[k] == 'E' || s[k] == 'f' || s[k] == 'F') return false;
    }
    return true;
}

/* A parenthesised group [lp, rp] whose top level ends in "+ N" or "- N" with an integer literal N; *operand is
 * the first token of what the offset is added to. */
static bool offset_sum(const SrcFile *f, u32 lp, u32 *operand) {
    u32 rp = f->match[lp];
    if (rp == NONE || rp < lp + 4) return false;
    if (!int_literal(f, rp - 1) || !(rl_ceq(f, rp - 2, "+") || rl_ceq(f, rp - 2, "-"))) return false;
    *operand = lp + 1;
    return true;
}

static char *snippet(const SrcFile *f, u32 a, u32 b) {
    char *s = rl_join_tokens(f, a, b);
    if (strlen(s) > 70) strcpy(s + 64, " ...");
    return s;
}

static void check_casts(Run *run, SrcFile *f) {
    for (u32 i = 0; i < f->code.len; i++) {
        const Tok *t = rl_ctok(f, i);
        if (rl_teq(f, t, "reinterpret_cast")) {
            bool of_this = false;
            if (rl_ceq(f, i + 1, "<")) {
                u32 k = rl_skip_angles(f, i + 1, (u32)f->code.len);
                of_this = k != NONE && rl_ceq(f, k, "(") && rl_ceq(f, k + 1, "this") && rl_ceq(f, k + 2, ")");
            }
            if (of_this) {
                rl_finding(run, f, t->line, "R4", RULES_ERROR,
                           "reinterpret_cast of `this`: use the class's typed members (a base or derived class takes "
                           "static_cast)");
            } else {
                rl_finding(run, f, t->line, "R4", RULES_ERROR,
                           "reinterpret_cast: a pun the PDB's types remove; a pun the original needed keeps "
                           "`// RULE-EXCEPTION: R4, <reason>`");
            }
            continue;
        }
        Cast c;
        if (!rl_ceq(f, i, "(") || !c_cast(f, i, &c)) continue;
        u32 op = c.rp + 1;
        bool this_op =
            (c.ptr || c.address) &&
            (rl_ceq(f, op, "this") || (rl_ceq(f, op, "(") && rl_ceq(f, op + 1, "this") && rl_ceq(f, op + 2, ")")));
        if (this_op) {
            char *ty = rl_join_tokens(f, i + 1, c.rp);
            if (c.void_ptr) {
                rl_finding(run, f, t->line, "R19", RULES_WARNING,
                           "(%s)this: the conversion to void * is implicit; a void * boundary takes static_cast", ty);
            } else {
                rl_finding(run, f, t->line, "R4", RULES_ERROR,
                           "a cast of `this` to `%s`: use the class's typed members (a base or derived class takes "
                           "static_cast)",
                           ty);
            }
            free(ty);
            continue;
        }
        u32 operand;
        if (c.ptr && rl_ceq(f, op, "(") && offset_sum(f, op, &operand)) {
            Cast inner;
            bool p2 = rl_ceq(f, operand, "(") && c_cast(f, operand, &inner) && inner.address;
            bool deref = i > 0 && rl_ceq(f, i - 1, "*");
            u32 close = f->match[op];
            bool member = i > 0 && rl_ceq(f, i - 1, "(") && f->match[i - 1] == close + 1 &&
                          (rl_ceq(f, close + 2, "->") || rl_ceq(f, close + 2, "[") || rl_ceq(f, close + 2, "."));
            if (p2 || deref || member) {
                char *s = snippet(f, deref ? i - 1 : i, close + 1);
                rl_finding(run, f, t->line, "R4", RULES_ERROR,
                           "fixed-offset access `%s`: use the typed member the offset names", s);
                free(s);
                i = close; /* one finding for the expression: not its inner cast too */
                continue;
            }
        }
        /* ((T *)p)[N] */
        if (i > 0 && rl_ceq(f, i - 1, "(") && c.ptr && !c.void_ptr) {
            u32 close = f->match[i - 1];
            if (close != NONE && rl_ceq(f, close + 1, "[") && int_literal(f, close + 2) && rl_ceq(f, close + 3, "]")) {
                char *s = snippet(f, i - 1, close + 4);
                rl_finding(run, f, t->line, "R4", RULES_ERROR,
                           "indexing through a pointer cast `%s`: use the typed member the index names", s);
                free(s);
            }
        }
    }
}

/* ---- the token walk -------------------------------------------------------------------------------------------- */

static const char *const CXX11[] = {"nullptr", "static_assert", "constexpr",    "decltype", "noexcept",
                                    "alignas", "alignof",       "thread_local", "char16_t", "char32_t"};

void rl_check_tokens(Run *run, SrcFile *f) {
    if (f->bom) rl_finding(run, f, 1, "R23", RULES_ERROR, "a UTF-8 BOM: sources are saved without one");
    if (f->utf16) rl_finding(run, f, 1, "R23", RULES_ERROR, "UTF-16 text: sources are saved as UTF-8 without a BOM");
    u8 *body_done = xcalloc(f->bodies.len + 1, 1);
    for (size_t i = 0; i < f->toks.len; i++) {
        const Tok *t = &f->toks.data[i];
        if ((t->kind == TK_STRING || t->kind == TK_CHAR) && t->ext) {
            rl_finding(run, f, t->line, "R22", RULES_ERROR, "a C++11 literal prefix (u8, u, U, R): VC9 is C++03");
            continue;
        }
        if (t->kind == TK_HASH) {
            if (next_is(f, i, "pragma")) check_pragma(run, f, i + 2);
            continue;
        }
        if (t->kind != TK_IDENT) continue;
        const char *s = f->text + t->off;
        size_t n = t->len;
        if (rl_teq(f, t, "__asm") || rl_teq(f, t, "_asm")) {
            check_asm(run, f, i, body_done, "inline assembly");
            continue;
        }
        if (rl_teq(f, t, "__declspec") && next_is(f, i, "(")) {
            if (tkeq(f, i + 2, "naked")) check_asm(run, f, i, body_done, "__declspec(naked)");
            if (tkeq(f, i + 2, "noinline")) {
                rl_finding(run, f, t->line, "R17", RULES_ERROR,
                           "__declspec(noinline) steers code generation (at -Od nothing is inlined)");
            }
            continue;
        }
        if (rl_teq(f, t, "__forceinline")) {
            rl_finding(run, f, t->line, "R17", RULES_ERROR, "__forceinline steers code generation");
            continue;
        }
        if ((rl_teq(f, t, "__pragma") || rl_teq(f, t, "_Pragma")) && next_is(f, i, "(")) {
            check_pragma(run, f, i + 2);
            continue;
        }
        bool cxx11 = false;
        for (size_t k = 0; k < COUNTOF(CXX11); k++) {
            if (rl_teq(f, t, CXX11[k])) cxx11 = true;
        }
        if (cxx11) {
            rl_finding(run, f, t->line, "R22", RULES_ERROR, "`%.*s` is C++11: VC9 is C++03", (int)n, s);
            continue;
        }
        if (rl_teq(f, t, "auto")) {
            bool storage = same_stream(f, i, i + 1) && tk(f, i + 1)->kind == TK_IDENT;
            if (storage) {
                char *nx = ttext(f, i + 1);
                static const char *const B[] = {"int",    "char", "short", "long",     "float",  "double", "unsigned",
                                                "signed", "bool", "const", "volatile", "struct", "class"};
                storage = in_list(nx, B, COUNTOF(B));
                free(nx);
            }
            if (!storage)
                rl_finding(run, f, t->line, "R22", RULES_ERROR, "`auto` type deduction is C++11: VC9 is C++03");
            continue;
        }
        const char *why = decompiler_name(s, n);
        if (why) {
            rl_finding(run, f, t->line, "R7", RULES_ERROR,
                       "`%.*s` is %s: use the PDB's name, or AGENTS.md's placeholder", (int)n, s, why);
            continue;
        }
        int ph = placeholder(s, n);
        if (ph == 1) {
            NameUse u = {xstrndup(s, n), t->line};
            vec_push(&f->placeholders, u);
        } else if (ph == 2) {
            rl_finding(run, f, t->line, "R7", RULES_WARNING, "`%.*s`: the placeholder of a global is g_unk_%%08X",
                       (int)n, s);
        } else if (ph == 3) {
            rl_finding(run, f, t->line, "R7", RULES_WARNING,
                       "`%.*s`: the placeholder of a member is field<hex offset> (field1C)", (int)n, s);
        }
    }
    /* contexts that need the code's structure */
    for (u32 i = 0; i < f->code.len; i++) {
        const Tok *t = rl_ctok(f, i);
        if (t->kind != TK_IDENT) continue;
        if (rl_teq(f, t, "enum") && (rl_ceq(f, i + 1, "class") || rl_ceq(f, i + 1, "struct"))) {
            rl_finding(run, f, t->line, "R22", RULES_ERROR, "`enum class` is C++11: VC9 is C++03");
        } else if ((rl_teq(f, t, "override") || rl_teq(f, t, "final") || rl_teq(f, t, "sealed")) && i > 0) {
            bool after_decl = rl_ceq(f, i - 1, ")") || rl_ceq(f, i - 1, "const") || rl_ceq(f, i - 1, "override") ||
                              rl_ceq(f, i - 1, "final") || rl_ceq(f, i - 1, "sealed");
            bool after_class =
                i > 1 && rl_cident(f, i - 1) && (rl_ceq(f, i - 2, "class") || rl_ceq(f, i - 2, "struct"));
            bool before = rl_ceq(f, i + 1, ";") || rl_ceq(f, i + 1, "{") || rl_ceq(f, i + 1, "=") ||
                          rl_ceq(f, i + 1, ":") || rl_ceq(f, i + 1, "override") || rl_ceq(f, i + 1, "final") ||
                          rl_ceq(f, i + 1, "sealed");
            if ((after_decl || after_class) && before) {
                rl_finding(run, f, t->line, "R22", RULES_ERROR,
                           "`%.*s` as a specifier: not the original's C++03 (the PDB records no such thing)",
                           (int)t->len, f->text + t->off);
            }
        } else if ((rl_teq(f, t, "delete") || rl_teq(f, t, "default")) && i > 0 && rl_ceq(f, i - 1, "=") &&
                   rl_ceq(f, i + 1, ";")) {
            rl_finding(run, f, t->line, "R22", RULES_ERROR, "`= %.*s` is C++11: VC9 is C++03", (int)t->len,
                       f->text + t->off);
        } else if (rl_teq(f, t, "using") && rl_cident(f, i + 1) && rl_ceq(f, i + 2, "=")) {
            rl_finding(run, f, t->line, "R22", RULES_ERROR,
                       "an alias declaration (`using X = ...`) is C++11: use typedef");
        }
    }
    check_casts(run, f);
    free(body_done);
}
