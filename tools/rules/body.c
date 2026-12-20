/* The statements of function bodies: fake code (R17), goto and labels (R14), local extern declarations (R2,
 * R25), and the locals and parameters of an annotated function against the PDB's records. */
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "internal.h"

/* What a statement follows: it decides whether an empty statement or block is allowed. */
typedef enum { CTX_BLOCK, CTX_PLAIN, CTX_IF, CTX_ELSE, CTX_LOOP, CTX_DO, CTX_LABEL, CTX_FORINIT, CTX_HANDLER } Ctx;

typedef struct {
    u32 ci;
    u8 ctx;
    bool skip; /* a local class definition or a label: no statement checks */
} Start;
typedef VEC(Start) StartVec;

typedef struct {
    u32 tok; /* code index of the name */
    bool vol;
    bool ctor; /* constructed with arguments, `T x(a)`: a guard's work is its constructor and destructor */
} Local;
typedef VEC(Local) LocalVec;

static bool is_class_key(const SrcFile *f, u32 ci) {
    return rl_ceq(f, ci, "class") || rl_ceq(f, ci, "struct") || rl_ceq(f, ci, "union") || rl_ceq(f, ci, "enum");
}

static bool ckw(const SrcFile *f, u32 ci) {
    if (!rl_cident(f, ci)) return false;
    const Tok *t = rl_ctok(f, ci);
    return rl_is_keyword(f->text + t->off, t->len);
}

/* A local class definition at ci (class key ... '{' before any ';', '(' or '='): the index after its ';'. */
static u32 local_class_end(const SrcFile *f, u32 ci, u32 close) {
    for (u32 k = ci + 1; k < close; k++) {
        if (rl_ceq(f, k, ";") || rl_ceq(f, k, "(") || rl_ceq(f, k, "=")) return NONE;
        if (rl_ceq(f, k, "{")) {
            u32 e = f->match[k];
            if (e == NONE) return NONE;
            for (k = e + 1; k < close && !rl_ceq(f, k, ";"); k++) {
                if ((rl_ceq(f, k, "(") || rl_ceq(f, k, "[")) && f->match[k] != NONE) k = f->match[k];
            }
            return k + 1;
        }
    }
    return NONE;
}

static void scan_starts(const SrcFile *f, u32 open, u32 close, StartVec *out) {
    u32 i = open + 1;
    bool expect = true;
    u8 ctx = CTX_BLOCK;
    while (i < close) {
        if (expect && !rl_ceq(f, i, "}")) {
            Start s = {i, ctx, false};
            expect = false;
            if (is_class_key(f, i)) {
                u32 e = local_class_end(f, i, close);
                if (e != NONE) {
                    s.skip = true;
                    vec_push(out, s);
                    i = e;
                    expect = true;
                    ctx = CTX_PLAIN;
                    continue;
                }
            }
            if (rl_ceq(f, i, "case")) {
                u32 k = i + 1;
                int q = 0;
                for (; k < close; k++) {
                    if (rl_ceq(f, k, "?")) q++;
                    if (rl_ceq(f, k, ":")) {
                        if (!q) break;
                        q--;
                    }
                    if ((rl_ceq(f, k, "(") || rl_ceq(f, k, "[")) && f->match[k] != NONE) k = f->match[k];
                }
                i = k + 1;
                expect = true;
                ctx = CTX_LABEL;
                continue;
            }
            if (rl_ceq(f, i, "default") && rl_ceq(f, i + 1, ":")) {
                i += 2;
                expect = true;
                ctx = CTX_LABEL;
                continue;
            }
            if (rl_cident(f, i) && !ckw(f, i) && rl_ceq(f, i + 1, ":")) {
                s.skip = true;
                vec_push(out, s); /* a label: reported by the caller */
                i += 2;
                expect = true;
                ctx = CTX_LABEL;
                continue;
            }
            vec_push(out, s);
            if (rl_ceq(f, i, "else")) {
                i++;
                expect = true;
                ctx = CTX_ELSE;
                continue;
            }
            if (rl_ceq(f, i, "do")) {
                i++;
                expect = true;
                ctx = CTX_DO;
                continue;
            }
            if (rl_ceq(f, i, "try") || rl_ceq(f, i, "__try") || rl_ceq(f, i, "__finally")) {
                i++;
                expect = true;
                ctx = CTX_HANDLER;
                continue;
            }
            if ((rl_ceq(f, i, "if") || rl_ceq(f, i, "while") || rl_ceq(f, i, "for") || rl_ceq(f, i, "switch") ||
                 rl_ceq(f, i, "catch") || rl_ceq(f, i, "__except")) &&
                rl_ceq(f, i + 1, "(") && f->match[i + 1] != NONE) {
                if (rl_ceq(f, i, "for")) {
                    Start fi = {i + 2, CTX_FORINIT, false};
                    vec_push(out, fi);
                }
                ctx = rl_ceq(f, i, "if")                               ? CTX_IF
                      : (rl_ceq(f, i, "while") || rl_ceq(f, i, "for")) ? CTX_LOOP
                                                                       : CTX_HANDLER;
                i = f->match[i + 1] + 1;
                expect = true;
                continue;
            }
            if (rl_ceq(f, i, "{")) {
                i++;
                expect = true;
                /* a loop's body block: its first statement may be the empty one, `while (*p++) { ; }` */
                ctx = ctx == CTX_LOOP || ctx == CTX_DO ? CTX_LOOP : CTX_BLOCK;
                continue;
            }
            if (rl_ceq(f, i, ";")) {
                i++;
                expect = true;
                ctx = CTX_PLAIN;
                continue;
            }
        }
        if ((rl_ceq(f, i, "(") || rl_ceq(f, i, "[") || rl_ceq(f, i, "{")) && f->match[i] != NONE) {
            i = f->match[i] + 1; /* in a statement, a '{' opens an initializer */
            continue;
        }
        if (rl_ceq(f, i, ";") || rl_ceq(f, i, "}")) {
            expect = true;
            ctx = CTX_PLAIN;
        }
        i++;
    }
}

/* The ';' that ends the statement starting at ci (brackets skipped), or `close`. */
static u32 stmt_end(const SrcFile *f, u32 ci, u32 close) {
    for (u32 k = ci; k < close; k++) {
        if (rl_ceq(f, k, ";")) return k;
        if ((rl_ceq(f, k, "(") || rl_ceq(f, k, "[") || rl_ceq(f, k, "{")) && f->match[k] != NONE) k = f->match[k];
    }
    return close;
}

static bool same_tokens(const SrcFile *f, u32 a, u32 b, u32 c, u32 d) {
    if (b - a != d - c || a == b) return false;
    for (u32 k = 0; k < b - a; k++) {
        const Tok *x = rl_ctok(f, a + k), *y = rl_ctok(f, c + k);
        if (x->len != y->len || memcmp(f->text + x->off, f->text + y->off, x->len) != 0) return false;
    }
    return true;
}

static bool decl_specifier(const SrcFile *f, u32 ci) {
    static const char *const S[] = {"const", "volatile", "static", "register", "mutable", "extern", "typename"};
    for (size_t i = 0; i < COUNTOF(S); i++) {
        if (rl_ceq(f, ci, S[i])) return true;
    }
    return false;
}

static bool ptr_op(const SrcFile *f, u32 ci) {
    return rl_ceq(f, ci, "*") || rl_ceq(f, ci, "&") || rl_ceq(f, ci, "const") || rl_ceq(f, ci, "volatile") ||
           rl_ceq(f, ci, "__cdecl") || rl_ceq(f, ci, "__stdcall") || rl_ceq(f, ci, "__restrict") ||
           rl_ceq(f, ci, "__unaligned");
}

/* The names a declaration statement at ci declares (code indices into names); false when it is no declaration. */
static bool parse_local(const SrcFile *f, u32 ci, u32 end, LocalVec *out, bool *ext) {
    u32 k = ci;
    bool type = false, vol = false, has_kw = false;
    *ext = false;
    for (; k < end; k++) {
        if (decl_specifier(f, k)) {
            if (rl_ceq(f, k, "volatile")) vol = true;
            if (rl_ceq(f, k, "extern")) *ext = true;
            has_kw = true;
            continue;
        }
        if (rl_is_builtin_type(f, k)) {
            type = true;
            has_kw = true;
            continue;
        }
        if (!type && is_class_key(f, k) && rl_cident(f, k + 1)) {
            k++;
            while (rl_ceq(f, k + 1, "::") && rl_cident(f, k + 2)) k += 2;
            type = true;
            has_kw = true;
            continue;
        }
        if (!type && rl_cident(f, k) && !ckw(f, k)) {
            if (rl_ceq(f, k + 1, "::") && rl_cident(f, k + 2) == false) return false;
            while (true) {
                if (rl_ceq(f, k + 1, "<")) {
                    u32 e = rl_skip_angles(f, k + 1, end);
                    if (e == NONE) return false;
                    k = e - 1;
                }
                if (rl_ceq(f, k + 1, "::") && rl_cident(f, k + 2)) {
                    k += 2;
                    continue;
                }
                break;
            }
            type = true;
            continue;
        }
        break;
    }
    if (!type || k >= end) return false;
    bool bare_ident_type = !has_kw;
    size_t before = out->len;
    for (;;) {
        while (k < end && ptr_op(f, k)) {
            if (rl_ceq(f, k, "volatile")) vol = true;
            k++;
        }
        u32 name = NONE;
        if (rl_ceq(f, k, "(") && (rl_ceq(f, k + 1, "*") || rl_ceq(f, k + 1, "&"))) {
            u32 rparen = f->match[k];
            if (rparen == NONE || rparen >= end) break;
            u32 q = k + 1;
            while (q < rparen && ptr_op(f, q)) {
                if (rl_ceq(f, q, "volatile")) vol = true;
                q++;
            }
            if (!rl_cident(f, q) || ckw(f, q)) break;
            u32 tail = q + 1;
            while (tail < rparen && rl_ceq(f, tail, "[") && f->match[tail] != NONE && f->match[tail] < rparen)
                tail = f->match[tail] + 1;
            if (tail != rparen) break;
            u32 after = rparen + 1;
            /* A call statement like InitializeCriticalSection(&m_xCriticalSection); or Foo(*p); ends at ';'
             * after ')'; a parenthesized pointer/reference declarator is followed by '(' (function), '[' (array),
             * or '=' when preceded by a type keyword/specifier. */
            bool declarator = rl_ceq(f, after, "(") || rl_ceq(f, after, "[") ||
                              (!bare_ident_type && rl_ceq(f, after, "="));
            if (!declarator) break;
            name = q;
            k = after;
        } else if (rl_cident(f, k) && !ckw(f, k)) {
            name = k++;
        } else {
            break;
        }
        if (!(rl_ceq(f, k, "=") || rl_ceq(f, k, ";") || rl_ceq(f, k, ",") || rl_ceq(f, k, "[") || rl_ceq(f, k, "(") ||
              k == end))
            break;
        Local l = {name, vol, rl_ceq(f, k, "(")};
        vec_push(out, l);
        /* the initializer, array bounds or constructor arguments */
        while (k < end && !rl_ceq(f, k, ",")) {
            if ((rl_ceq(f, k, "(") || rl_ceq(f, k, "[") || rl_ceq(f, k, "{")) && f->match[k] != NONE) k = f->match[k];
            k++;
        }
        if (k >= end) break;
        k++; /* ',' */
    }
    return out->len > before;
}

static bool name_used(const SrcFile *f, u32 open, u32 close, u32 decl) {
    const Tok *d = rl_ctok(f, decl);
    for (u32 k = open + 1; k < close; k++) {
        if (k == decl) continue;
        const Tok *t = rl_ctok(f, k);
        if (t->kind == TK_IDENT && t->len == d->len && memcmp(f->text + t->off, f->text + d->off, d->len) == 0)
            return true;
    }
    return false;
}

/* The parameters of an annotated function against the PDB's parameter records. */
static void check_params(Run *run, SrcFile *f, const Body *b, u32 va) {
    if (b->rparen == NONE) return;
    u32 seg = b->lparen + 1;
    for (u32 k = b->lparen + 1; k <= b->rparen; k++) {
        if (k < b->rparen && rl_ceq(f, k, "<") && rl_cident(f, k - 1)) {
            u32 e = rl_skip_angles(f, k, b->rparen);
            if (e == NONE) return;
            k = e - 1;
            continue;
        }
        if (k < b->rparen && (rl_ceq(f, k, "(") || rl_ceq(f, k, "[")) && f->match[k] != NONE) {
            k = f->match[k];
            continue;
        }
        if (k < b->rparen && !rl_ceq(f, k, ",")) continue;
        u32 end = k;
        for (u32 q = seg; q < k; q++) {
            if (rl_ceq(f, q, "=")) {
                end = q;
                break;
            }
        }
        bool fn;
        u32 name = rl_decl_name(f, seg, end, &fn);
        bool named = false;
        if (name != NONE && !ckw(f, name) && !(name > seg && rl_ceq(f, name - 1, "::"))) {
            for (u32 q = seg; q < name; q++) {
                if (rl_cident(f, q) && !rl_ceq(f, q, "const") && !rl_ceq(f, q, "volatile")) named = true;
            }
        }
        if (named) {
            char *n = rl_ctext(f, name);
            PdbLocal pl = rl_pdb_local(run, va, n);
            if (pl.known && !pl.param) {
                rl_finding(run, f, rl_ctok(f, name)->line, "R7", RULES_WARNING,
                           "parameter `%s`: the PDB names no parameter so in 0x%08X", n, va);
            }
            free(n);
        }
        seg = k + 1;
    }
}

static void check_body(Run *run, SrcFile *f, const Body *b, const Annot *a) {
    StartVec starts = {0};
    scan_starts(f, b->open, b->close, &starts);
    u32 va = a && a->va_ok ? a->va : 0;
    bool pdb = va && rl_pdb_locals(run);
    LocalVec locals = {0};
    for (size_t s = 0; s < starts.len; s++) {
        const Start *st = &starts.data[s];
        u32 i = st->ci;
        u32 line = rl_ctok(f, i)->line;
        if (st->skip) {
            if (rl_cident(f, i) && rl_ceq(f, i + 1, ":")) {
                char *n = rl_ctext(f, i);
                rl_finding(run, f, line, "R14", RULES_WARNING,
                           "label `%s`: structured flow, unless the original's control flow needs a goto", n);
                free(n);
            }
            continue;
        }
        u32 end = stmt_end(f, i, b->close);
        if (rl_ceq(f, i, ";")) {
            if (st->ctx == CTX_IF || st->ctx == CTX_ELSE) {
                rl_finding(run, f, line, "R17", RULES_ERROR, "an empty if/else statement (fake code)");
            } else if (st->ctx == CTX_BLOCK || st->ctx == CTX_PLAIN) {
                rl_finding(run, f, line, "R17", RULES_ERROR, "a bare `;` statement (fake code)");
            }
            continue;
        }
        if (rl_ceq(f, i, "{") && rl_ceq(f, i + 1, "}")) {
            if (st->ctx == CTX_IF || st->ctx == CTX_ELSE) {
                rl_finding(run, f, line, "R17", RULES_ERROR, "an empty if/else block (fake code)");
            } else if (st->ctx == CTX_BLOCK || st->ctx == CTX_PLAIN || st->ctx == CTX_LABEL) {
                rl_finding(run, f, line, "R17", RULES_ERROR, "an empty block (fake code)");
            }
            continue;
        }
        if (rl_ceq(f, i, "goto")) {
            rl_finding(run, f, line, "R14", RULES_WARNING,
                       "goto: structured flow, unless the original's control flow "
                       "needs it");
            continue;
        }
        if (rl_ceq(f, i, "if") && rl_ceq(f, i + 1, "(") && (rl_ceq(f, i + 2, "0") || rl_ceq(f, i + 2, "false")) &&
            rl_ceq(f, i + 3, ")")) {
            rl_finding(run, f, line, "R17", RULES_ERROR, "if (%s): dead code that only steers the compiler",
                       rl_ceq(f, i + 2, "0") ? "0" : "false");
            continue;
        }
        if (rl_ceq(f, i, "do") && rl_ceq(f, i + 1, "{") && f->match[i + 1] != NONE) {
            u32 e = f->match[i + 1];
            if (rl_ceq(f, e + 1, "while") && rl_ceq(f, e + 2, "(") &&
                (rl_ceq(f, e + 3, "0") || rl_ceq(f, e + 3, "false")) && rl_ceq(f, e + 4, ")")) {
                rl_finding(run, f, line, "R17", RULES_ERROR,
                           "do { } while (0) in a function body: the original called a macro");
            }
            continue;
        }
        if (rl_ceq(f, i, "(") && rl_ceq(f, i + 1, "void") && rl_ceq(f, i + 2, ")") &&
            ((rl_cident(f, i + 3) && rl_ceq(f, i + 4, ";")) ||
             (rl_ceq(f, i + 3, "(") && rl_cident(f, i + 4) && rl_ceq(f, i + 5, ")") && rl_ceq(f, i + 6, ";")))) {
            char *n = rl_ctext(f, rl_ceq(f, i + 3, "(") ? i + 4 : i + 3);
            rl_finding(run, f, line, "R17", RULES_ERROR,
                       "(void)%s;: a statement that only keeps a name alive (fake code)", n);
            free(n);
            continue;
        }
        if (rl_cident(f, i) && !ckw(f, i) && rl_ceq(f, i + 1, ";")) {
            const Tok *t = rl_ctok(f, i);
            bool upper = true;
            for (u32 q = 0; q < t->len; q++) {
                if (islower((unsigned char)f->text[t->off + q])) upper = false;
            }
            if (!upper) {
                char *n = rl_ctext(f, i);
                rl_finding(run, f, line, "R17", RULES_ERROR, "`%s;`: a statement with no effect (fake code)", n);
                free(n);
                continue;
            }
        }
        /* self-assignment: the two sides of a top-level '=' are the same tokens */
        for (u32 k = i; k < end; k++) {
            if ((rl_ceq(f, k, "(") || rl_ceq(f, k, "[")) && f->match[k] != NONE) {
                k = f->match[k];
                continue;
            }
            if (rl_ceq(f, k, "=")) {
                if (same_tokens(f, i, k, k + 1, end)) {
                    char *n = rl_join_tokens(f, i, k);
                    rl_finding(run, f, line, "R17", RULES_ERROR, "`%s = %s;`: a self-assignment (fake code)", n, n);
                    free(n);
                }
                break;
            }
        }
        /* declarations */
        size_t before = locals.len;
        bool ext = false;
        if (parse_local(f, i, end, &locals, &ext) && ext) {
            bool fn = rl_ceq(f, locals.data[before].tok + 1, "(");
            locals.len = before;
            if (fn) {
                rl_finding(run, f, line, "R25", RULES_WARNING,
                           "a local extern function declaration: declare it once, in its module's header");
            } else {
                rl_finding(run, f, line, "R2", RULES_ERROR,
                           "a local extern declaration: declare the global once, in its owner's header");
            }
        }
    }
    /* the locals */
    for (size_t l = 0; l < locals.len; l++) {
        const Local *lo = &locals.data[l];
        u32 line = rl_ctok(f, lo->tok)->line;
        char *n = rl_ctext(f, lo->tok);
        PdbLocal pl = pdb ? rl_pdb_local(run, va, n) : (PdbLocal){0};
        bool used = lo->ctor || name_used(f, b->open, b->close, lo->tok);
        if (!used) {
            if (pl.known && !pl.has) {
                rl_finding(run, f, line, "R17", RULES_ERROR,
                           "local `%s` is never used and the PDB lists no such local in 0x%08X: a dummy local", n, va);
            } else if (!pl.known) {
                rl_finding(run, f, line, "R17", RULES_WARNING, "local `%s` is never used", n);
            }
        } else if (pl.known && !pl.has) {
            rl_finding(run, f, line, "R17", RULES_WARNING, "local `%s`: the PDB lists no local of that name in 0x%08X",
                       n, va);
        }
        if (lo->vol && !(pl.known && pl.vol) && !rl_marked(&f->volatiles, line, NULL)) {
            rl_finding(run, f, line, "R17", RULES_ERROR,
                       "volatile local `%s`: a volatile carrier (the PDB's local is not volatile)", n);
        }
        free(n);
    }
    /* expressions anywhere in the body */
    for (u32 k = b->open + 1; k < b->close; k++) {
        const Tok *t = rl_ctok(f, k);
        if (rl_teq(f, t, "volatile")) {
            bool in_decl = false;
            for (size_t l = 0; l < locals.len; l++) {
                if (rl_ctok(f, locals.data[l].tok)->line == t->line && locals.data[l].vol) in_decl = true;
            }
            if (!in_decl && !rl_marked(&f->volatiles, t->line, NULL)) {
                rl_finding(run, f, t->line, "R17", RULES_ERROR,
                           "a volatile access in a function body: a volatile carrier");
            }
            continue;
        }
        if ((rl_teq(f, t, "+") || rl_teq(f, t, "-") || rl_teq(f, t, "*")) && k > b->open + 1 && k + 2 < b->close) {
            const Tok *p = rl_ctok(f, k - 1);
            bool operand = p->kind == TK_IDENT || p->kind == TK_NUMBER || rl_teq(f, p, ")") || rl_teq(f, p, "]");
            if (operand && p->kind == TK_IDENT && ckw(f, k - 1) && !rl_ceq(f, k - 1, "this")) operand = false;
            const char *lit = rl_teq(f, t, "*") ? "1" : "0";
            if (operand && rl_ceq(f, k + 1, lit) &&
                (rl_ceq(f, k + 2, ")") || rl_ceq(f, k + 2, ";") || rl_ceq(f, k + 2, "]") || rl_ceq(f, k + 2, ","))) {
                rl_finding(run, f, t->line, "R17", RULES_ERROR, "`%.*s %s`: an operation with no effect (fake code)",
                           (int)t->len, f->text + t->off, lit);
            }
            continue;
        }
        if (rl_teq(f, t, "!") && rl_ceq(f, k + 1, "!")) {
            rl_finding(run, f, t->line, "R17", RULES_WARNING, "`!!x`: sometimes the original's, sometimes a fakematch");
            k++;
        }
    }
    if (pdb) check_params(run, f, b, va);
    vec_free(&locals);
    vec_free(&starts);
}

void rl_check_bodies(Run *run, SrcFile *f) {
    for (size_t i = 0; i < f->bodies.len; i++) {
        const Body *b = &f->bodies.data[i];
        const Annot *a = NULL;
        for (size_t k = 0; k < f->annots.len; k++) {
            if (f->annots.data[k].kind == ANN_MATCH && f->annots.data[k].open == b->open) a = &f->annots.data[k];
        }
        check_body(run, f, b, a);
    }
}
