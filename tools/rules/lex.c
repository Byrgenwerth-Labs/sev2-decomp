/* The tokens and comments of a source file, its marker comments (RULE-EXCEPTION, guess:, volatile:) and its
 * annotations (AGENTS.md "Units": match:, data:, addr:, vtable:, stop:, pending:). */
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "internal.h"
#include "sev2/fs.h"
#include "sev2/srcdef.h"

static bool is_id0(unsigned char c) { return isalpha(c) || c == '_' || c == '$' || c >= 0x80; }
static bool is_id(unsigned char c) { return isalnum(c) || c == '_' || c == '$' || c >= 0x80; }

static const char *const PUNCT3[] = {"<<=", ">>=", "...", "->*"};
static const char *const PUNCT2[] = {"::", "->", "++", "--", "<<", ">>", "<=", ">=", "==", "!=", "&&",
                                     "||", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", ".*", "##"};

/* A literal's prefix: L (C++03), or u8, u, U, R and their combinations (C++11). */
static bool literal_prefix(const char *s, size_t n, bool *ext, bool *raw) {
    static const char *const P[] = {"L", "u8", "u", "U", "R", "LR", "u8R", "uR", "UR"};
    for (size_t i = 0; i < COUNTOF(P); i++) {
        if (strlen(P[i]) == n && memcmp(s, P[i], n) == 0) {
            *ext = i > 0;
            *raw = s[n - 1] == 'R';
            return true;
        }
    }
    return false;
}

typedef struct {
    SrcFile *f;
    const char *s;
    size_t n, i;
    u32 line;
    u32 dir, ndirs;
    bool line_start;
} Lexer;

static void emit(Lexer *x, TokKind kind, size_t start, u32 line, bool ext) {
    Tok t = {(u32)start, (u32)(x->i - start), line, x->dir, (u8)kind, (u8)ext};
    vec_push(&x->f->toks, t);
    x->line_start = false;
}

/* Skips a quoted literal from its opening quote; stops at an unescaped newline (an unterminated literal). */
static void skip_quoted(Lexer *x, char q) {
    x->i++;
    while (x->i < x->n && x->s[x->i] != q) {
        if (x->s[x->i] == '\n') return;
        if (x->s[x->i] == '\\' && x->i + 1 < x->n) {
            x->i++;
            if (x->s[x->i] == '\n') x->line++;
        }
        x->i++;
    }
    if (x->i < x->n) x->i++;
}

static void skip_raw(Lexer *x) {
    /* R"delim( ... )delim" from the quote */
    size_t q = x->i + 1, p = q;
    while (p < x->n && x->s[p] != '(' && x->s[p] != '\n' && p - q < 16) p++;
    if (p >= x->n || x->s[p] != '(') {
        skip_quoted(x, '"');
        return;
    }
    size_t dl = p - q;
    size_t k = p + 1;
    for (; k < x->n; k++) {
        if (x->s[k] == '\n') x->line++;
        if (x->s[k] == ')' && k + dl + 1 < x->n && memcmp(x->s + k + 1, x->s + q, dl) == 0 && x->s[k + 1 + dl] == '"') {
            x->i = k + dl + 2;
            return;
        }
    }
    x->i = x->n;
}

static void add_comment(Lexer *x, size_t start, u32 line, bool slashes) {
    bool own = true;
    for (size_t k = start; k > 0; k--) {
        char ch = x->s[k - 1];
        if (ch == '\n') break;
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\f' && ch != '\v') {
            own = false;
            break;
        }
    }
    Comment c = {(u32)start, (u32)(x->i - start), line, x->line, own, slashes};
    vec_push(&x->f->comments, c);
}

static void lex(SrcFile *f) {
    Lexer x = {f, f->text, f->size, 0, 1, 0, 0, true};
    if (x.n >= 3 && memcmp(x.s, "\xEF\xBB\xBF", 3) == 0) {
        f->bom = true;
        x.i = 3;
    }
    while (x.i < x.n) {
        unsigned char c = (unsigned char)x.s[x.i];
        if (c == '\n') {
            x.line++;
            x.line_start = true;
            x.dir = 0;
            x.i++;
            continue;
        }
        if (c == '\\' && (x.s[x.i + 1] == '\n' || (x.s[x.i + 1] == '\r' && x.s[x.i + 2] == '\n'))) {
            x.i += x.s[x.i + 1] == '\n' ? 2 : 3; /* a line splice: a directive goes on */
            x.line++;
            continue;
        }
        if (c == '\r' && (x.i + 1 >= x.n || x.s[x.i + 1] != '\n')) {
            x.line++;
            x.line_start = true;
            x.dir = 0;
            x.i++;
            continue;
        }
        if (c == ' ' || c == '\t' || c == '\r' || c == '\f' || c == '\v') {
            x.i++;
            continue;
        }
        size_t start = x.i;
        u32 line = x.line;
        if (c == '/' && x.s[x.i + 1] == '/') {
            while (x.i < x.n && x.s[x.i] != '\n') x.i++;
            size_t e = x.i;
            if (e > start && x.s[e - 1] == '\r') e--;
            size_t save = x.i;
            x.i = e;
            add_comment(&x, start, line, true);
            x.i = save;
            continue;
        }
        if (c == '/' && x.s[x.i + 1] == '*') {
            x.i += 2;
            while (x.i < x.n && !(x.s[x.i] == '*' && x.s[x.i + 1] == '/')) {
                if (x.s[x.i] == '\n') x.line++;
                x.i++;
            }
            x.i = x.i < x.n ? x.i + 2 : x.n;
            add_comment(&x, start, line, false);
            continue;
        }
        if (c == '#' && x.line_start && !x.dir) {
            x.dir = ++x.ndirs;
            x.i++;
            emit(&x, TK_HASH, start, line, false);
            continue;
        }
        if (is_id0(c)) {
            while (x.i < x.n && is_id((unsigned char)x.s[x.i])) x.i++;
            bool ext = false, raw = false;
            if (x.i < x.n && (x.s[x.i] == '"' || x.s[x.i] == '\'') &&
                literal_prefix(x.s + start, x.i - start, &ext, &raw)) {
                char q = x.s[x.i];
                if (raw && q == '"') skip_raw(&x);
                else skip_quoted(&x, q);
                emit(&x, q == '"' ? TK_STRING : TK_CHAR, start, line, ext);
                continue;
            }
            emit(&x, TK_IDENT, start, line, false);
            continue;
        }
        if (isdigit(c) || (c == '.' && isdigit((unsigned char)x.s[x.i + 1]))) {
            x.i++;
            while (x.i < x.n) {
                char ch = x.s[x.i];
                if ((ch == '+' || ch == '-') && strchr("eEpP", x.s[x.i - 1]) &&
                    !(x.s[start] == '0' && (x.s[start + 1] == 'x' || x.s[start + 1] == 'X') &&
                      (x.s[x.i - 1] == 'e' || x.s[x.i - 1] == 'E'))) {
                    x.i++;
                } else if (is_id((unsigned char)ch) || ch == '.') {
                    x.i++;
                } else {
                    break;
                }
            }
            emit(&x, TK_NUMBER, start, line, false);
            continue;
        }
        if (c == '"' || c == '\'') {
            skip_quoted(&x, (char)c);
            emit(&x, c == '"' ? TK_STRING : TK_CHAR, start, line, false);
            continue;
        }
        size_t len = 1;
        for (size_t k = 0; k < COUNTOF(PUNCT3) && len == 1; k++) {
            if (x.i + 3 <= x.n && memcmp(x.s + x.i, PUNCT3[k], 3) == 0) len = 3;
        }
        for (size_t k = 0; k < COUNTOF(PUNCT2) && len == 1; k++) {
            if (x.i + 2 <= x.n && memcmp(x.s + x.i, PUNCT2[k], 2) == 0) len = 2;
        }
        x.i += len;
        emit(&x, TK_PUNCT, start, line, false);
    }
    f->nlines = x.line;
}

static void src_load(SrcFile *f, const char *abs, const char *shown, char *text, size_t size, FsTextEncoding enc) {
    f->text = text;
    f->size = size;
    f->bom = enc == FS_TEXT_UTF8_BOM;
    f->utf16 = enc == FS_TEXT_UTF16LE || enc == FS_TEXT_UTF16BE;
    f->abs = xstrdup(abs);
    f->path = xstrdup(shown);
    const char *ext = path_ext(abs);
    f->header = str_ieq(ext, ".h") || str_ieq(ext, ".hpp") || str_ieq(ext, ".hxx") || str_ieq(ext, ".inl");
    f->c_lang = str_ieq(ext, ".c");
    lex(f);
    f->line_code = xcalloc(f->nlines + 2, 1);
    f->line_comment = xcalloc(f->nlines + 2, 1);
    for (size_t i = 0; i < f->toks.len; i++) {
        const Tok *t = &f->toks.data[i];
        f->line_code[t->line] = 1;
        if (!t->dir && t->kind != TK_HASH) vec_push(&f->code, (u32)i);
    }
    for (size_t i = 0; i < f->comments.len; i++) {
        const Comment *c = &f->comments.data[i];
        for (u32 l = c->line; l <= c->end_line && l <= f->nlines; l++) f->line_comment[l] = 1;
    }
}

bool rl_src_load(SrcFile *f, const char *abs, const char *shown) {
    memset(f, 0, sizeof *f);
    char *text = NULL;
    size_t size = 0;
    FsTextEncoding enc = FS_TEXT_UTF8;
    if (!fs_read_text(abs, &text, &size, &enc)) return false;
    src_load(f, abs, shown, text, size, enc);
    return true;
}

void rl_src_load_text(SrcFile *f, const char *abs, const char *shown, const char *text, size_t len) {
    memset(f, 0, sizeof *f);
    src_load(f, abs, shown, xstrndup(text, len), len, FS_TEXT_UTF8);
}

static void markers_free(MarkerVec *v) { vec_free(v); }

void rl_src_free(SrcFile *f) {
    free(f->path);
    free(f->abs);
    free(f->text);
    vec_free(&f->toks);
    vec_free(&f->code);
    free(f->match);
    vec_free(&f->comments);
    free(f->line_code);
    free(f->line_comment);
    markers_free(&f->excepts);
    markers_free(&f->guesses);
    markers_free(&f->volatiles);
    for (size_t i = 0; i < f->annots.len; i++) free(f->annots.data[i].name);
    vec_free(&f->annots);
    for (size_t i = 0; i < f->classes.len; i++) {
        ClassDef *c = &f->classes.data[i];
        free(c->name);
        free(c->key);
        for (size_t k = 0; k < c->members.len; k++) free(c->members.data[k].name);
        vec_free(&c->members);
    }
    vec_free(&f->classes);
    for (size_t i = 0; i < f->bodies.len; i++) free(f->bodies.data[i].name);
    vec_free(&f->bodies);
    for (size_t i = 0; i < f->fwds.len; i++) {
        free(f->fwds.data[i].name);
        free(f->fwds.data[i].key);
    }
    vec_free(&f->fwds);
    for (size_t i = 0; i < f->externs.len; i++) {
        free(f->externs.data[i].name);
        free(f->externs.data[i].type);
    }
    vec_free(&f->externs);
    for (size_t i = 0; i < f->placeholders.len; i++) free(f->placeholders.data[i].name);
    vec_free(&f->placeholders);
    for (size_t i = 0; i < f->vol_globals.len; i++) free(f->vol_globals.data[i].name);
    vec_free(&f->vol_globals);
}

/* ---- token access ---------------------------------------------------------------------------------------------- */

const Tok *rl_ctok(const SrcFile *f, u32 ci) { return &f->toks.data[f->code.data[ci]]; }

bool rl_teq(const SrcFile *f, const Tok *t, const char *s) {
    size_t n = strlen(s);
    return t->len == n && memcmp(f->text + t->off, s, n) == 0;
}

bool rl_ceq(const SrcFile *f, u32 ci, const char *s) { return ci < f->code.len && rl_teq(f, rl_ctok(f, ci), s); }

bool rl_cident(const SrcFile *f, u32 ci) { return ci < f->code.len && rl_ctok(f, ci)->kind == TK_IDENT; }

char *rl_ctext(const SrcFile *f, u32 ci) {
    const Tok *t = rl_ctok(f, ci);
    return xstrndup(f->text + t->off, t->len);
}

char *rl_comment_body(const SrcFile *f, const Comment *c) {
    const char *s = f->text + c->off + 2;
    size_t n = c->len >= 2 ? c->len - 2 : 0;
    if (!c->slashes && n >= 2) n -= 2;
    while (n && (*s == ' ' || *s == '\t' || *s == '/')) s++, n--;
    while (n && (s[n - 1] == ' ' || s[n - 1] == '\t' || s[n - 1] == '\r')) n--;
    return xstrndup(s, n);
}

/* ---- markers --------------------------------------------------------------------------------------------------- */

/* The line of code a comment stands above: own-line comments only, through the comment-only lines below it. */
static u32 next_code_line(const SrcFile *f, const Comment *c) {
    if (!c->own_line) return 0;
    for (u32 l = c->end_line + 1; l <= f->nlines; l++) {
        if (f->line_code[l]) return l;
        if (!f->line_comment[l]) return 0;
    }
    return 0;
}

bool rl_marked(const MarkerVec *v, u32 line, const char *rule) {
    for (size_t i = 0; i < v->len; i++) {
        const Marker *m = &v->data[i];
        if (!((line >= m->first && line <= m->last) || line == m->next)) continue;
        if (!rule || str_ieq(m->rule, rule)) return true;
    }
    return false;
}

void rl_lex_markers(Run *run, SrcFile *f) {
    for (size_t i = 0; i < f->comments.len; i++) {
        const Comment *c = &f->comments.data[i];
        char *body = rl_comment_body(f, c);
        Marker m = {c->line, c->end_line, next_code_line(f, c), ""};
        const char *ex = strstr(body, "RULE-EXCEPTION:");
        if (ex) {
            const char *p = ex + strlen("RULE-EXCEPTION:");
            while (*p == ' ' || *p == '\t') p++;
            size_t n = 0;
            while (n < sizeof m.rule - 1 && (isalnum((unsigned char)p[n]) || p[n] == '-' || p[n] == '_')) {
                m.rule[n] = p[n];
                n++;
            }
            m.rule[n] = 0;
            const char *reason = p + n;
            while (*reason == ',' || *reason == ' ' || *reason == '\t' || *reason == ':') reason++;
            if (!n || !*reason) {
                rl_finding(run, f, c->line, "annot", RULES_WARNING,
                           "RULE-EXCEPTION takes a rule and the reason the bytes give: "
                           "// RULE-EXCEPTION: <rule>, <reason>");
            }
            if (n) vec_push(&f->excepts, m);
        }
        if (str_prefix(body, "guess:") || strstr(body, " guess:")) {
            vec_push(&f->guesses, m);
        }
        if (str_prefix(body, "volatile:")) vec_push(&f->volatiles, m);
        free(body);
    }
}

/* ---- annotations ----------------------------------------------------------------------------------------------- */

static const char *const ANN_WORDS[] = {"match:", "data:", "addr:", "vtable:"};

static int ann_kind(const char *body) {
    for (int k = 0; k < (int)COUNTOF(ANN_WORDS); k++) {
        if (str_prefix(body, ANN_WORDS[k])) return k;
    }
    return -1;
}

static bool is_match_rule(const char *r) {
    static const char *const M[] = {"R1", "R2", "R4", "R13", "R17", "R18"};
    for (size_t i = 0; i < COUNTOF(M); i++) {
        if (str_ieq(r, M[i])) return true;
    }
    return false;
}

static const char *skip_ws(const char *s) {
    while (*s == ' ' || *s == '\t') s++;
    return s;
}

/* The first code token at or after a line. */
static u32 code_at_line(const SrcFile *f, u32 line) {
    size_t lo = 0, hi = f->code.len;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (rl_ctok(f, (u32)mid)->line < line) lo = mid + 1;
        else hi = mid;
    }
    return lo < f->code.len ? (u32)lo : NONE;
}

static void annot_address(Run *run, SrcFile *f, Annot *a, const char *rest, const char *kw);

/* Reads the addresses after the keyword: one 0x%08X, or several separated by commas after data: and vtable:, a
 * template's instances (srcdef_addrs). The first goes to `a`, the others to *more. */
static void annot_addresses(Run *run, SrcFile *f, Annot *a, const char *rest, const char *kw, U32Vec *more) {
    U32Vec vas = {0};
    const char *end = NULL;
    bool lists = (a->kind == ANN_DATA || a->kind == ANN_VTABLE) && strchr(rest, ',');
    if (lists && srcdef_addrs(rest, &vas, &end) && !*end) {
        a->va = vas.data[0];
        a->va_ok = true;
        for (size_t i = 1; i < vas.len; i++) vec_push(more, vas.data[i]);
        for (const char *p = skip_ws(rest); *p;) {
            size_t n = strcspn(p, ", \t\r");
            if (n != 10) {
                rl_finding(run, f, a->line, "annot", RULES_WARNING, "the address takes 8 hex digits after 0x: `%.*s`",
                           (int)n, p);
            }
            p += n;
            p += strspn(p, ", \t\r");
        }
    } else {
        annot_address(run, f, a, rest, kw);
    }
    vec_free(&vas);
}

/* Stores an annotation, and one more for each other address of its list; the definition must then be a template's. */
static void annot_store(Run *run, SrcFile *f, const Annot *a, U32Vec *more) {
    if (more->len && a->def_tok != NONE &&
        !(rl_ceq(f, a->def_tok, "template") && !rl_ceq(f, a->def_tok + 2, ">"))) {
        rl_finding(run, f, a->line, "annot", RULES_ERROR,
                   "several addresses on one annotation are for a template's instances: the definition is not a "
                   "template's");
    }
    vec_push(&f->annots, *a);
    for (size_t i = 0; i < more->len; i++) {
        Annot b = *a;
        b.va = more->data[i];
        b.name = xstrdup(a->name);
        vec_push(&f->annots, b);
    }
    vec_free(more);
}

/* Reads the address after the keyword: one 0x%08X. */
static void annot_address(Run *run, SrcFile *f, Annot *a, const char *rest, const char *kw) {
    rest = skip_ws(rest);
    const char *e = rest;
    while (*e && *e != ' ' && *e != '\t') e++;
    char *tok = xstrndup(rest, (size_t)(e - rest));
    bool hex = str_iprefix(tok, "0x") && tok[2];
    size_t digits = 0;
    for (const char *p = tok + 2; hex && *p; p++, digits++) {
        if (!isxdigit((unsigned char)*p)) hex = false;
    }
    if (!hex || digits > 8 || *skip_ws(e)) {
        rl_finding(run, f, a->line, "annot", RULES_ERROR, "`// %s` takes one address, 0x%%08X: `%s`", kw, tok);
    } else {
        a->va = (u32)strtoul(tok + 2, NULL, 16);
        a->va_ok = true;
        if (digits != 8) {
            rl_finding(run, f, a->line, "annot", RULES_WARNING, "the address takes 8 hex digits after 0x: 0x%08X",
                       a->va);
        }
    }
    free(tok);
}

/* Whether the parentheses at lp hold parameters (a function declarator) rather than a constructor's arguments:
 * empty, or holding a type keyword, '...', or a declarator ending in '*' or '&'. */
static bool params_like(const SrcFile *f, u32 lp) {
    u32 rp = f->match[lp];
    if (rp == NONE || rp == lp + 1) return true;
    for (u32 k = lp + 1; k < rp; k++) {
        if (rl_is_builtin_type(f, k) || rl_ceq(f, k, "const") || rl_ceq(f, k, "volatile") || rl_ceq(f, k, "..."))
            return true;
        if ((rl_ceq(f, k, "*") || rl_ceq(f, k, "&")) && (rl_ceq(f, k + 1, ",") || k + 1 == rp)) return true;
    }
    return false;
}

/* The line of f's text that holds offset off (allocated); *start gets its first offset. */
static char *line_text(const SrcFile *f, size_t off, size_t *start) {
    size_t from = off, to = off;
    while (from > 0 && f->text[from - 1] != '\n' && f->text[from - 1] != '\r') from--;
    while (f->text[to] && f->text[to] != '\n' && f->text[to] != '\r') to++;
    if (start) *start = from;
    return xstrndup(f->text + from, to - from);
}

char *rl_test_name(const SrcFile *f, u32 off) {
    char *line = line_text(f, off, NULL);
    char *name = srcdef_test_name(line);
    free(line);
    return name;
}

/* The definition after an annotation: the braces of a function or class body, or the ';' of a declaration. */
static void annot_definition(Run *run, SrcFile *f, Annot *a) {
    static const char *const WHAT[] = {"function definition", "variable definition", "declaration", "class definition"};
    if (!a->def_line || (a->def_tok = code_at_line(f, a->def_line)) == NONE) {
        a->name = xstrdup("");
        rl_finding(run, f, a->line, "annot", RULES_ERROR, "no %s follows the annotation", WHAT[a->kind]);
        return;
    }
    u32 j = a->def_tok, lparen = NONE;
    bool assign = false, ext = rl_ceq(f, j, "extern");
    for (; j < f->code.len; j++) {
        if (rl_ceq(f, j, "(") || rl_ceq(f, j, "[")) {
            bool spec = j > a->def_tok &&
                        (rl_ceq(f, j - 1, "__declspec") || rl_ceq(f, j - 1, "alignas") || rl_ceq(f, j - 1, "__pragma"));
            bool call_op = j > 0 && rl_ceq(f, j - 1, "operator") && rl_ceq(f, j + 1, ")"); /* operator()(...) */
            if (rl_ceq(f, j, "(") && lparen == NONE && !spec && !call_op) lparen = j;
            if (f->match[j] == NONE) break;
            j = f->match[j];
        } else if (rl_ceq(f, j, "=") && !(j > a->def_tok && rl_ceq(f, j - 1, "operator"))) { /* not operator=(...) */
            assign = true;
        } else if (rl_ceq(f, j, ";") || rl_ceq(f, j, "{") || rl_ceq(f, j, "}")) {
            break;
        }
    }
    bool brace = j < f->code.len && rl_ceq(f, j, "{") && f->match[j] != NONE;
    bool semi = j < f->code.len && rl_ceq(f, j, ";");
    bool fptr = lparen != NONE && (rl_ceq(f, lparen + 1, "*") || rl_ceq(f, lparen + 1, "&") ||
                                   (rl_cident(f, lparen + 1) && rl_ceq(f, lparen + 2, "*")));
    bool is_class = false;
    if (lparen == NONE) {
        for (u32 k = a->def_tok; k < j && k < f->code.len; k++) {
            if (rl_ceq(f, k, "(")) {
                if (f->match[k] != NONE) k = f->match[k];
                continue;
            }
            if (rl_ceq(f, k, "template") && k + 1 < j && rl_ceq(f, k + 1, "<")) {
                u32 after = rl_skip_angles(f, k + 1, j);
                if (after != NONE) {
                    k = after - 1;
                    continue;
                }
            }
            if (rl_ceq(f, k, "class") || rl_ceq(f, k, "struct") || rl_ceq(f, k, "union")) is_class = true;
        }
    }
    if (lparen != NONE) {
        char *name = rl_qualified_name_before(f, lparen, a->def_tok);
        a->name = name;
        char *test = a->kind == ANN_MATCH ? rl_test_name(f, rl_ctok(f, a->def_tok)->off) : NULL;
        if (test) { /* a UnitTest macro line: the body below it is PerformTest's */
            free(a->name);
            a->name = xprintf("%sTest::PerformTest", test);
            free(test);
        }
    }
    if (!a->name) a->name = xstrdup("");
    switch (a->kind) {
    case ANN_MATCH:
        if (brace && lparen != NONE && !assign && !is_class) {
            a->open = j;
            a->close = f->match[j];
            a->last_line = rl_ctok(f, a->close)->line;
        } else if (semi && lparen != NONE) {
            rl_finding(run, f, a->line, "annot", RULES_ERROR,
                       "a declaration follows `// match:`: a definition takes match:, a declaration addr:");
        } else {
            rl_finding(run, f, a->line, "annot", RULES_ERROR, "no function definition follows `// match:`");
        }
        break;
    case ANN_DATA:
        if (ext) {
            rl_finding(run, f, a->line, "annot", RULES_ERROR,
                       "`// data:` on an extern declaration: the definition, in the owner's unit, takes data:; "
                       "a declaration takes addr:");
        } else if (!(semi || (assign && brace)) || (lparen != NONE && !fptr && !assign && params_like(f, lparen))) {
            rl_finding(run, f, a->line, "annot", RULES_ERROR, "no variable definition follows `// data:`");
        }
        break;
    case ANN_VTABLE:
        if (!(brace && is_class)) {
            rl_finding(run, f, a->line, "annot", RULES_ERROR, "no class definition follows `// vtable:`");
        } else {
            a->open = j;
            a->close = f->match[j];
            a->last_line = rl_ctok(f, a->close)->line;
        }
        break;
    case ANN_ADDR:
        if (brace && lparen != NONE && !assign && !is_class) {
            rl_finding(run, f, a->line, "annot", RULES_WARNING,
                       "`// addr:` on a definition: addr: marks a declaration, a definition takes match:");
        } else if (!semi && !brace) {
            rl_finding(run, f, a->line, "annot", RULES_ERROR, "no declaration follows `// addr:`");
        }
        break;
    }
}

/* A `stop:` or `pending:` comment (its body b, on line l) that marks an annotation: true when it is one. */
static bool annot_mark(Run *run, SrcFile *f, Annot *a, const char *b, u32 l) {
    if (str_prefix(b, "stop:")) {
        a->stop = true;
        const char *r = skip_ws(b + 5);
        if (str_prefix(r, "ORIGINAL-ASM:")) {
            a->original_asm = true;
            if (!*skip_ws(r + strlen("ORIGINAL-ASM:"))) {
                rl_finding(run, f, l, "annot", RULES_ERROR, "`// stop: ORIGINAL-ASM:` takes its evidence");
            }
        } else if (!*r) {
            rl_finding(run, f, l, "annot", RULES_ERROR, "`// stop:` takes a reason (one line of evidence)");
        }
        if (a->kind == ANN_ADDR || a->kind == ANN_VTABLE) {
            rl_finding(run, f, l, "annot", RULES_ERROR, "`// stop:` follows a match: or data: line only");
        }
        return true;
    }
    if (str_prefix(b, "pending:")) {
        a->pending = true;
        const char *r = skip_ws(b + 8);
        size_t n = 0;
        while (isalnum((unsigned char)r[n])) n++;
        char *rule = xstrndup(r, n);
        bool rid = n >= 2 && (rule[0] == 'R' || rule[0] == 'r') && strspn(rule + 1, "0123456789") == n - 1;
        const char *reason = skip_ws(r + n);
        while (*reason == ',' || *reason == ':') reason = skip_ws(reason + 1);
        if (!rid) {
            rl_finding(run, f, l, "annot", RULES_ERROR,
                       "`// pending:` takes the [match] rule that fails and a reason: // pending: R4 <reason>");
        } else if (!*reason) {
            rl_finding(run, f, l, "annot", RULES_ERROR, "`// pending: %s` takes a reason", rule);
        } else if (!is_match_rule(rule)) {
            rl_finding(run, f, l, "annot", RULES_WARNING,
                       "`// pending: %s`: not a [match] rule (R1, R2, R4, R13, R17, R18)", rule);
        }
        free(rule);
        if (a->kind != ANN_MATCH) {
            rl_finding(run, f, l, "annot", RULES_ERROR, "`// pending:` follows a match: line only");
        }
        return true;
    }
    return false;
}

static void both_marks(Run *run, SrcFile *f, const Annot *a) {
    if (!a->stop || !a->pending) return;
    rl_finding(run, f, a->line, "annot", RULES_ERROR,
               "`// stop:` and `// pending:` on one annotation: pending marks exact bytes, stop a bound");
}

/* The addresses at the end of a UnitTest macro line (srcdef_test_addrs): its class's vtable, its instance and its
 * constructor, which the macro defines on that line. */
static void annot_test_line(Run *run, SrcFile *f, const char *line, const char *test, const SrcTestAddrs *ta, u32 l) {
    static const u8 KIND[SRC_TEST_COUNT] = {ANN_VTABLE, ANN_DATA, ANN_MATCH};
    static const char *const WORD[SRC_TEST_COUNT] = {"vtable:", "data:", "match:"};
    for (int k = 0; k < SRC_TEST_COUNT; k++) {
        if (!ta->va[k]) continue;
        Annot a = {l, KIND[k], false, 0, false, false, false, l, NONE, NONE, NONE, l, NULL};
        const char *at = line + ta->at[k];
        char *addr = xstrndup(at, strcspn(at, " \t"));
        annot_address(run, f, &a, addr, WORD[k]);
        free(addr);
        if (k == SRC_TEST_MATCH) {
            const char *stop = srcdef_line_mark(line + ta->marks, "stop:");
            const char *pending = srcdef_line_mark(line + ta->marks, "pending:");
            if (stop) annot_mark(run, f, &a, stop, l);
            if (pending) annot_mark(run, f, &a, pending, l);
            both_marks(run, f, &a);
            a.name = xprintf("%sTest::%sTest", test, test);
        } else {
            a.name = xprintf(k == SRC_TEST_DATA ? "%sInstance" : "%sTest", test);
        }
        vec_push(&f->annots, a);
    }
}

/* A `// data:` comment at the end of a variable definition's own line (srcdef_line_data). */
static void annot_line_data(Run *run, SrcFile *f, const Comment *c, const char *line, size_t from) {
    char *body = rl_comment_body(f, c);
    bool data = str_prefix(body, "data:");
    free(body);
    if (!data) return;
    StrList lines = str_split_lines(f->text, f->size);
    SrcLineData ld = {0};
    const char *bad = NULL;
    if (c->line <= lines.len && srcdef_line_data(&lines, c->line - 1, &ld, &bad) && ld.comment == c->off - from) {
        Annot a = {c->line, ANN_DATA, false, 0, false, false, false, 0, NONE, NONE, NONE, 0, NULL};
        U32Vec more = {0};
        char *addr = xstrndup(line + ld.addrs, ld.marks - ld.addrs);
        annot_addresses(run, f, &a, addr, "data:", &more);
        free(addr);
        const char *stop = srcdef_line_mark(line + ld.marks, "stop:");
        const char *pending = srcdef_line_mark(line + ld.marks, "pending:");
        if (stop) annot_mark(run, f, &a, stop, c->line);
        if (pending) annot_mark(run, f, &a, pending, c->line);
        both_marks(run, f, &a);
        a.def_line = c->line;
        /* the definition's `template <...>` header may stand on a line above */
        u32 l = c->line;
        while (ld.is_template && l > 1 && !rl_ceq(f, code_at_line(f, l), "template")) l--;
        a.def_line = l;
        annot_definition(run, f, &a);
        annot_store(run, f, &a, &more);
    }
    if (bad) rl_finding(run, f, c->line, "annot", RULES_ERROR, "%s", bad);
    vec_free(&ld.vas);
    strlist_free(&lines);
}

/* A `// match:` comment at the end of a one-line definition's own line (srcdef_line_match), with the marks after its
 * address, or the addresses at the end of a UnitTest macro line. */
static void annot_line_end(Run *run, SrcFile *f, const Comment *c) {
    size_t from = 0;
    char *line = line_text(f, c->off, &from);
    const char *bad = srcdef_line_end_error(line);
    if (bad) rl_finding(run, f, c->line, "annot", RULES_ERROR, "%s", bad);
    SrcTestAddrs ta;
    char *test = !bad && srcdef_test_addrs(line, &ta) ? srcdef_test_name(line) : NULL;
    SrcLineMatch lm = {0};
    if (test) {
        annot_test_line(run, f, line, test, &ta, c->line);
        free(test);
    } else if (!bad && srcdef_line_match(line, &lm) && lm.comment == c->off - from) {
        Annot a = {c->line, ANN_MATCH, false, 0, false, false, false, 0, NONE, NONE, NONE, 0, NULL};
        char *addr = xstrndup(line + lm.comment, lm.marks - lm.comment);
        annot_address(run, f, &a, strstr(addr, "match:") + strlen("match:"), "match:");
        free(addr);
        const char *stop = srcdef_line_mark(line + lm.marks, "stop:");
        const char *pending = srcdef_line_mark(line + lm.marks, "pending:");
        if (stop) annot_mark(run, f, &a, stop, c->line);
        if (pending) annot_mark(run, f, &a, pending, c->line);
        both_marks(run, f, &a);
        a.def_line = c->line;
        annot_definition(run, f, &a);
        vec_push(&f->annots, a);
    } else if (!bad) {
        annot_line_data(run, f, c, line, from);
    }
    free(line);
}

void rl_lex_annots(Run *run, SrcFile *f) {
    /* the own-line // comment of each line */
    u32 *on_line = xmalloc((f->nlines + 2) * sizeof *on_line);
    for (u32 l = 0; l <= f->nlines + 1; l++) on_line[l] = NONE;
    for (size_t i = 0; i < f->comments.len; i++) {
        const Comment *c = &f->comments.data[i];
        if (c->slashes && c->own_line && on_line[c->line] == NONE) on_line[c->line] = (u32)i;
    }
    u8 *attached = xcalloc(f->comments.len + 1, 1);
    for (size_t i = 0; i < f->comments.len; i++) {
        const Comment *c = &f->comments.data[i];
        if (!c->slashes) continue;
        if (!c->own_line) {
            annot_line_end(run, f, c);
            continue;
        }
        char *body = rl_comment_body(f, c);
        int kind = ann_kind(body);
        if (kind < 0) {
            free(body);
            continue;
        }
        Annot a = {c->line, (u8)kind, false, 0, false, false, false, 0, NONE, NONE, NONE, 0, NULL};
        U32Vec more = {0};
        annot_addresses(run, f, &a, body + strlen(ANN_WORDS[kind]), ANN_WORDS[kind], &more);
        free(body);
        /* the comment block below it: stop:, pending:, other comments; blank lines; or a run of vtable: lines */
        u32 l = c->line + 1;
        bool broken = false;
        bool past_vtable = false;
        for (; l <= f->nlines && !f->line_code[l]; l++) {
            u32 ci = on_line[l];
            if (ci == NONE) continue;
            char *b = rl_comment_body(f, &f->comments.data[ci]);
            int next_kind = ann_kind(b);
            if (next_kind >= 0) {
                if (a.kind == ANN_VTABLE && next_kind == ANN_VTABLE) {
                    past_vtable = true;
                    free(b);
                    continue;
                }
                broken = true;
                free(b);
                break;
            }
            if (!past_vtable && annot_mark(run, f, &a, b, l)) attached[ci] = 1;
            free(b);
        }
        both_marks(run, f, &a);
        a.def_line = !broken && l <= f->nlines ? l : 0;
        annot_definition(run, f, &a);
        annot_store(run, f, &a, &more);
    }
    for (size_t i = 0; i < f->comments.len; i++) {
        const Comment *c = &f->comments.data[i];
        if (!c->slashes || !c->own_line || attached[i]) continue;
        char *b = rl_comment_body(f, c);
        if (str_prefix(b, "stop:") || str_prefix(b, "pending:")) {
            rl_finding(run, f, c->line, "annot", RULES_ERROR,
                       "`// %s` belongs under a match: or data: annotation (comment lines and blank lines between)",
                       str_prefix(b, "stop:") ? "stop:" : "pending:");
        }
        free(b);
    }
    free(attached);
    free(on_line);
}
