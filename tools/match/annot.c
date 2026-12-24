/* The // match: annotations of a unit and of the headers its compile read (match.h, AGENTS.md "Units"). */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "match.h"
#include "sev2/fs.h"
#include "sev2/srcdef.h"

static bool is_ident(char ch) { return isalnum((unsigned char)ch) || ch == '_'; }

static const char *skip_space_c(const char *s) {
    while (*s == ' ' || *s == '\t') s++;
    return s;
}

static bool at_keyword(const char *text, const char *p, const char *kw) {
    size_t n = strlen(kw);
    if (p > text && is_ident(p[-1])) return false;
    return strncmp(p, kw, n) == 0 && !is_ident(p[n]);
}

/* Given `p` pointing at `open`, returns the pointer right after the matching `close`, or NULL. */
static const char *skip_balanced(const char *p, char open, char close) {
    if (*p != open) return NULL;
    int depth = 0;
    for (; *p; p++) {
        if (*p == open) depth++;
        else if (*p == close && --depth == 0) return p + 1;
    }
    return NULL;
}

/* Skips any leading `template <...>` prefix(es). Sets *saw_template when at least one is skipped. */
static const char *skip_template_prefixes(const char *p, bool *saw_template) {
    for (;;) {
        const char *q = skip_space_c(p);
        if (!at_keyword(p, q, "template")) return q;
        const char *lt = skip_space_c(q + 8);
        if (*lt != '<') return q;
        const char *after = skip_balanced(lt, '<', '>');
        if (!after) return q;
        if (saw_template) *saw_template = true;
        p = after;
    }
}

/* Scans back from `p` over a qualified name: identifiers, "::", '~' and template arguments in <...>. */
static const char *scan_back_name(const char *text, const char *p) {
    while (p > text) {
        char ch = p[-1];
        if (is_ident(ch) || ch == ':' || ch == '~') {
            p--;
        } else if (ch == '>') {
            int depth = 0;
            const char *q = p;
            while (q > text) {
                q--;
                if (*q == '>') depth++;
                if (*q == '<' && --depth == 0) break;
            }
            if (depth) return p;
            p = q;
        } else {
            break;
        }
    }
    return p;
}

/* Counts parameters inside the parameter list `paren` ('(' .. matching ')'). Returns false if ')' is absent. */
static bool count_params(const char *paren, u32 *out) {
    if (*paren != '(') return false;
    const char *close = skip_balanced(paren, '(', ')');
    if (!close) return false;
    const char *a = skip_space_c(paren + 1), *b = close - 1;
    while (b > a && (b[-1] == ' ' || b[-1] == '\t')) b--;
    if (a == b || (b - a == 4 && memcmp(a, "void", 4) == 0)) {
        *out = 0;
        return true;
    }
    /* First try tracking <> alongside (), [], {}; if <> does not balance (e.g. a default arg using '<'), recount
     * without tracking <>. */
    for (int track_angle = 1; track_angle >= 0; track_angle--) {
        int paren_d = 0, brack_d = 0, brace_d = 0, angle_d = 0;
        u32 commas = 0;
        for (const char *p = a; p < b; p++) {
            char ch = *p;
            if (ch == '(') paren_d++;
            else if (ch == ')' && paren_d) paren_d--;
            else if (ch == '[') brack_d++;
            else if (ch == ']' && brack_d) brack_d--;
            else if (ch == '{') brace_d++;
            else if (ch == '}' && brace_d) brace_d--;
            else if (track_angle && ch == '<') angle_d++;
            else if (track_angle && ch == '>' && angle_d) angle_d--;
            else if (ch == ',' && !paren_d && !brack_d && !brace_d && !angle_d) commas++;
        }
        if (!track_angle || angle_d == 0) {
            *out = 1 + commas;
            return true;
        }
    }
    return false;
}

static bool is_bad_func_name(const char *name) {
    static const char *const bad[] = {"if", "while", "for", "switch", "return", "else", "do", "case", "sizeof", "void"};
    for (size_t i = 0; i < COUNTOF(bad); i++) {
        if (strcmp(name, bad[i]) == 0) return true;
    }
    return false;
}

/* Parses a function definition or declaration header: qualified name (including every C++03 operator: new[],
 * delete[], (), [], punctuation, conversion and template operators), parameter count, and template flag. */
static char *parse_func_sig(const char *text, u32 *nparams_out, bool *has_nparams_out, bool *is_template_out) {
    if (nparams_out) *nparams_out = 0;
    if (has_nparams_out) *has_nparams_out = false;
    if (is_template_out) *is_template_out = false;
    bool saw_tpl = false;
    const char *base = skip_template_prefixes(text, &saw_tpl);
    /* Scan forward for `operator` or the parameter list's `(`. Skip `__declspec(...)`. */
    const char *op = NULL, *paren = NULL;
    for (const char *p = base; *p; p++) {
        if (*p == ';' || *p == '{' || *p == '}') break;
        if (at_keyword(base, p, "__declspec")) {
            const char *lp = skip_space_c(p + 10);
            const char *after = *lp == '(' ? skip_balanced(lp, '(', ')') : NULL;
            if (after) {
                p = after - 1;
                continue;
            }
        }
        if (at_keyword(base, p, "operator")) {
            op = p;
            break;
        }
        if (*p == '(') {
            /* A function pointer variable declaration `void (__cdecl *g_pfn)(int)` is not a function name,
             * whereas a function returning a function pointer `void (__cdecl *Foo::Bar(int))(int)` has a
             * nested '(' for its own parameter list inside the outer `(...)`. */
            const char *q = skip_space_c(p + 1);
            while (str_prefix(q, "__")) {
                while (is_ident(*q)) q++;
                q = skip_space_c(q);
            }
            if (*q == '*' || *q == '&') {
                const char *close = skip_balanced(p, '(', ')');
                if (!close) return NULL;
                const char *inner = q + 1;
                const char *inner_paren = NULL;
                for (const char *r = inner; r < close - 1; r++) {
                    if (at_keyword(inner, r, "operator")) {
                        op = r;
                        break;
                    }
                    if (*r == '(') {
                        inner_paren = r;
                        break;
                    }
                }
                if (!op && !inner_paren) return NULL;
                if (inner_paren) paren = inner_paren;
                base = inner;
                break;
            }
            paren = p;
            break;
        }
    }
    const char *start = NULL, *end = NULL;
    if (op) {
        start = scan_back_name(base, op);
        const char *q = skip_space_c(op + 8);
        if (*q == '(') {
            /* operator() */
            const char *close = skip_balanced(q, '(', ')');
            if (!close) return NULL;
            end = close;
            const char *r = skip_space_c(close);
            if (*r == '<') {
                const char *after = skip_balanced(r, '<', '>');
                if (after) {
                    end = after;
                    r = skip_space_c(after);
                }
            }
            if (*r != '(') return NULL;
            paren = r;
        } else {
            /* operator new, new[], delete, delete[], [], punctuation, template, or conversion operator:
             * everything from `operator` up to the parameter list's `(` belongs to the operator name. */
            const char *r = q;
            while (*r && *r != '(' && *r != ';' && *r != '{' && *r != '}') r++;
            if (*r != '(') return NULL;
            paren = r;
            end = paren;
            while (end > op && (end[-1] == ' ' || end[-1] == '\t')) end--;
        }
    } else if (paren) {
        end = paren;
        while (end > base && (end[-1] == ' ' || end[-1] == '\t')) end--;
        start = scan_back_name(base, end);
    } else {
        return NULL;
    }
    if (!start || start >= end) return NULL;
    char *name = xstrndup(start, (size_t)(end - start));
    if (!*name || is_bad_func_name(name)) {
        free(name);
        return NULL;
    }
    if (is_template_out) *is_template_out = saw_tpl || (!op && strchr(name, '<') != NULL);
    if (paren && nparams_out && has_nparams_out) {
        u32 np = 0;
        if (count_params(paren, &np)) {
            *nparams_out = np;
            *has_nparams_out = true;
        }
    }
    return name;
}

/* The name a variable definition defines: the qualified name before its initialiser, array bounds, constructor
 * arguments or the ';' ("LargeFloat", "Asura_Foo::s_pxInstance"); for a pointer to a function, the name inside
 * the parentheses ("void (__cdecl *g_pfnCallback)(int) = 0;"). NULL when there is none. */
static char *variable_name(const char *text) {
    const char *p = skip_template_prefixes(text, NULL);
    const char *base = p;
    int angle = 0;
    for (; *p; p++) {
        if (*p == '<') angle++;
        if (*p == '>' && angle) angle--;
        if (!angle && strchr("=;{[(", *p)) break;
    }
    if (!*p) return NULL;
    const char *end = p;
    if (*p == '(') {
        const char *q = p + 1;
        for (;;) { /* a calling convention before the '*' */
            while (*q == ' ' || *q == '\t') q++;
            if (!str_prefix(q, "__")) break;
            while (is_ident(*q)) q++;
        }
        if (*q == '*' || *q == '&') {
            q++;
            while (*q == ' ' || *q == '\t' || *q == '*') q++;
            const char *e = q;
            while (is_ident(*e) || *e == ':' || *e == '~' || *e == '<') {
                const char *after = *e == '<' ? skip_balanced(e, '<', '>') : e + 1; /* a class's template arguments */
                if (!after) break;
                e = after;
            }
            return e > q ? xstrndup(q, (size_t)(e - q)) : NULL;
        }
    }
    while (end > base && (end[-1] == ' ' || end[-1] == '\t')) end--;
    const char *start = scan_back_name(base, end);
    if (start >= end) return NULL;
    char *name = xstrndup(start, (size_t)(end - start));
    if (!is_ident(name[0]) && name[0] != ':') {
        free(name);
        return NULL;
    }
    return name;
}

/* The name of the class or struct a definition defines ("class Asura_Foo : public Asura_Bar {" -> "Asura_Foo"). */
static char *class_name(const char *text) {
    static const char *const keywords[] = {"class", "struct"};
    const char *base = skip_template_prefixes(text, NULL);
    for (const char *p = base; *p; p++) {
        if (p > base && is_ident(p[-1])) continue;
        for (size_t k = 0; k < COUNTOF(keywords); k++) {
            size_t n = strlen(keywords[k]);
            if (strncmp(p, keywords[k], n) != 0 || is_ident(p[n])) continue;
            const char *q = p + n;
            while (*q == ' ' || *q == '\t') q++;
            const char *e = q;
            while (is_ident(*e) || *e == ':') e++;
            if (e > q) return xstrndup(q, (size_t)(e - q));
        }
    }
    return NULL;
}

static const char *const ANNOT_KEYWORDS[] = {"match:", "data:", "vtable:", "addr:"}; /* AnnotKind order */

/* The body of a `//` comment line after `//` and any horizontal spaces/tabs, or NULL if not a `//` line. */
static const char *slash_comment_body(const char *s) {
    s = skip_space_c(s);
    if (s[0] != '/' || s[1] != '/') return NULL;
    return skip_space_c(s + 2);
}

/* The kind of an annotation line ("// match: ...", "//match: ...", "//  match: ..."), or -1. When `after_kw` is
 * non-NULL and a kind matches, sets `*after_kw` right past the keyword. */
static int annot_kind_ex(const char *s, const char **after_kw) {
    const char *body = slash_comment_body(s);
    if (!body) return -1;
    for (int k = 0; k < (int)COUNTOF(ANNOT_KEYWORDS); k++) {
        size_t kwlen = strlen(ANNOT_KEYWORDS[k]);
        if (strncmp(body, ANNOT_KEYWORDS[k], kwlen) == 0) {
            if (after_kw) *after_kw = body + kwlen;
            return k;
        }
    }
    return -1;
}

static int annot_kind(const char *s) { return annot_kind_ex(s, NULL); }

/* Updates block-comment state across a source line (ignoring string/char literals and `//` comments). */
static void advance_block_comment(const char *line, bool *in_block) {
    bool in_str = false, in_chr = false;
    for (const char *p = line; *p;) {
        if (*in_block) {
            if (p[0] == '*' && p[1] == '/') {
                *in_block = false;
                p += 2;
            } else {
                p++;
            }
            continue;
        }
        if (in_str) {
            if (*p == '\\' && p[1]) p += 2;
            else if (*p == '"') {
                in_str = false;
                p++;
            } else {
                p++;
            }
            continue;
        }
        if (in_chr) {
            if (*p == '\\' && p[1]) p += 2;
            else if (*p == '\'') {
                in_chr = false;
                p++;
            } else {
                p++;
            }
            continue;
        }
        if (p[0] == '/' && p[1] == '/') break;
        if (p[0] == '/' && p[1] == '*') {
            *in_block = true;
            p += 2;
            continue;
        }
        if (*p == '"') {
            in_str = true;
            p++;
            continue;
        }
        if (*p == '\'') {
            in_chr = true;
            p++;
            continue;
        }
        p++;
    }
}

/* Whether the accumulated header text `buf` holds the complete header for an annotation of `kind`. */
static bool ends_definition(AnnotKind kind, const char *buf) {
    switch (kind) {
    case ANNOT_MATCH: {
        bool has_np = false;
        u32 np = 0;
        char *n = parse_func_sig(buf, &np, &has_np, NULL);
        free(n);
        if (has_np) return true;
        return strpbrk(buf, "{;") != NULL;
    }
    case ANNOT_DATA: return strpbrk(buf, ";={") != NULL;
    case ANNOT_VTABLE: return strpbrk(buf, "{;") != NULL;
    case ANNOT_ADDR: return strchr(buf, ';') != NULL;
    }
    return true;
}

/* Appends code characters of `line` into `dst`, stripping both `//` line comments and `/* ... * /` block comments. */
static void append_code_line(StrBuf *dst, const char *line, bool *in_block) {
    bool in_str = false, in_chr = false;
    for (const char *p = line; *p;) {
        if (*in_block) {
            if (p[0] == '*' && p[1] == '/') {
                *in_block = false;
                sb_putc(dst, ' ');
                p += 2;
            } else {
                p++;
            }
            continue;
        }
        if (in_str) {
            sb_putc(dst, *p);
            if (*p == '\\' && p[1]) {
                sb_putc(dst, p[1]);
                p += 2;
            } else if (*p == '"') {
                in_str = false;
                p++;
            } else {
                p++;
            }
            continue;
        }
        if (in_chr) {
            sb_putc(dst, *p);
            if (*p == '\\' && p[1]) {
                sb_putc(dst, p[1]);
                p += 2;
            } else if (*p == '\'') {
                in_chr = false;
                p++;
            } else {
                p++;
            }
            continue;
        }
        if (p[0] == '/' && p[1] == '/') break;
        if (p[0] == '/' && p[1] == '*') {
            *in_block = true;
            p += 2;
            continue;
        }
        if (*p == '"') in_str = true;
        else if (*p == '\'') in_chr = true;
        sb_putc(dst, *p++);
    }
    sb_putc(dst, ' ');
}

/* Returns true if the tokens starting at line `start` (after `// match:`) hit a top-level `;` before `{`, indicating
 * a function declaration rather than a definition. Stops without reporting if another annotation or EOF comes first. */
static bool is_func_decl_only(const StrList *lines, size_t start) {
    bool in_block = false, in_pp = false;
    int paren = 0;
    for (size_t k = start; k < lines->len && k < start + 64; k++) {
        const char *line = lines->data[k];
        if (!in_block && !in_pp && paren == 0 && k > start && annot_kind(line) >= 0) return false;
        if (!in_block && !in_pp && *skip_space_c(line) == '#') {
            size_t len = strlen(line);
            in_pp = len > 0 && line[len - 1] == '\\';
            continue;
        } else if (in_pp) {
            size_t len = strlen(line);
            in_pp = len > 0 && line[len - 1] == '\\';
            continue;
        }
        bool in_str = false, in_chr = false;
        for (const char *p = line; *p;) {
            if (in_block) {
                if (p[0] == '*' && p[1] == '/') { in_block = false; p += 2; }
                else p++;
                continue;
            }
            if (in_str) {
                if (*p == '\\' && p[1]) p += 2;
                else if (*p == '"') { in_str = false; p++; }
                else p++;
                continue;
            }
            if (in_chr) {
                if (*p == '\\' && p[1]) p += 2;
                else if (*p == '\'') { in_chr = false; p++; }
                else p++;
                continue;
            }
            if (p[0] == '/' && p[1] == '/') break;
            if (p[0] == '/' && p[1] == '*') { in_block = true; p += 2; continue; }
            if (*p == '"') { in_str = true; p++; continue; }
            if (*p == '\'') { in_chr = true; p++; continue; }
            if (*p == '(') paren++;
            else if (*p == ')' && paren > 0) paren--;
            else if (paren == 0 && *p == '{') return false;
            else if (paren == 0 && *p == ';') return true;
            p++;
        }
    }
    return false;
}

/* The annotation at the end of a one-line definition's own line (`int Get() const { return m_i; } // match: 0x...`),
 * a `// stop: <reason>` or `// pending: ...` after the address on the same line: appended to `out` when the line has one. */
static void line_end_match(const char *path, const char *line, u32 no, AnnotList *out, StrList *errors) {
    const char *bad = srcdef_line_end_error(line);
    if (bad) {
        vec_push(errors, xprintf("%s:%u: %s", path, no, bad));
        return;
    }
    SrcTestAddrs ta;
    char *test = srcdef_test_addrs(line, &ta) ? srcdef_test_name(line) : NULL;
    if (test) { /* a UnitTest macro line's vtable and instance; its constructor is the `// match:` below */
        if (ta.va[SRC_TEST_VTABLE]) {
            Annot v = {xstrdup(path), no,   ta.va[SRC_TEST_VTABLE], ANNOT_VTABLE, false, false, false, 0,
                       xprintf("%sTest", test), NULL, no, 0, false, false, false, false};
            vec_push(out, v);
        }
        if (ta.va[SRC_TEST_DATA]) {
            Annot d = {xstrdup(path), no,   ta.va[SRC_TEST_DATA], ANNOT_DATA, false, false, false, 0,
                       xprintf("%sInstance", test), NULL, no, 0, false, false, false, false};
            vec_push(out, d);
        }
    }
    SrcLineMatch lm = {0};
    if (!srcdef_line_match(line, &lm)) {
        free(test);
        return;
    }
    Annot a = {xstrdup(path), no,    lm.va, ANNOT_MATCH, false, false, false, 0,
               NULL,          NULL,  no,    0,           false, false, true,  false};
    const char *stop = srcdef_line_mark(line + lm.marks, "stop:");
    a.stop = stop != NULL;
    a.pending = srcdef_line_mark(line + lm.marks, "pending:") != NULL;
    if (stop && str_prefix(stop, TEMP_STOP_PREFIX + 3)) {
        a.temp_stop = true;
        a.stop_line = no;
    }
    StrBuf def = {0};
    bool blk = false;
    append_code_line(&def, line, &blk);
    if (test) {
        a.def_name = xprintf("%sTest::%sTest", test, test);
        a.has_nparams = true; /* the macro's constructor takes none */
        free(test);
    } else {
        a.def_name = parse_func_sig(sb_cstr(&def), &a.nparams, &a.has_nparams, &a.is_template);
    }
    sb_free(&def);
    if (!a.def_name) {
        a.def_name = xstrdup("");
        vec_push(errors, xprintf("%s:%u: no function definition on the line of its `// match:`", path, no));
    }
    vec_push(out, a);
}

/* The `// data:` at the end of a variable definition's own line (srcdef_line_data), with a `// stop: <reason>` after its
 * addresses: one annotation per address appended to `out`. */
static void line_end_data(const char *path, const StrList *lines, size_t at, AnnotList *out, StrList *errors) {
    const char *line = lines->data[at], *bad = NULL;
    u32 no = (u32)(at + 1);
    SrcLineData ld;
    if (!srcdef_line_data(lines, at, &ld, &bad)) {
        if (bad) vec_push(errors, xprintf("%s:%u: %s", path, no, bad));
        return;
    }
    StrBuf def = {0};
    bool blk = false;
    append_code_line(&def, line, &blk);
    char *name = variable_name(sb_cstr(&def));
    sb_free(&def);
    if (!name) vec_push(errors, xprintf("%s:%u: no variable definition on the line of its `// data:`", path, no));
    bool stop = srcdef_line_mark(line + ld.marks, "stop:") != NULL;
    bool pending = srcdef_line_mark(line + ld.marks, "pending:") != NULL;
    for (size_t i = 0; i < ld.vas.len; i++) {
        Annot a = {xstrdup(path),
                   no,
                   ld.vas.data[i],
                   ANNOT_DATA,
                   stop,
                   pending,
                   false,
                   0,
                   xstrdup(name ? name : ""),
                   NULL,
                   no,
                   0,
                   false,
                   ld.is_template,
                   false,
                   ld.vas.len > 1};
        vec_push(out, a);
    }
    free(name);
    vec_free(&ld.vas);
}

bool annot_scan(const char *path, AnnotList *out, StrList *errors) {
    char *text = NULL;
    size_t size = 0;
    if (!fs_read_text(path, &text, &size, NULL)) return false;
    annot_scan_text(path, text, size, out, errors);
    free(text);
    return true;
}

void annot_scan_text(const char *path, const char *text, size_t size, AnnotList *out, StrList *errors) {
    StrList lines = str_split_lines(text, size);
    bool in_block = false;
    const char *temp_stop_body = TEMP_STOP_PREFIX + 3; /* "stop: VC9 -ZI temp layout" */
    for (size_t i = 0; i < lines.len; i++) {
        if (in_block) {
            advance_block_comment(lines.data[i], &in_block);
            continue;
        }
        const char *after_kw = NULL;
        int kind = annot_kind_ex(lines.data[i], &after_kw);
        if (kind < 0) {
            line_end_match(path, lines.data[i], (u32)(i + 1), out, errors);
            line_end_data(path, &lines, i, out, errors);
            advance_block_comment(lines.data[i], &in_block);
            continue;
        }
        const char *kw = ANNOT_KEYWORDS[kind];
        const char *endv = NULL;
        bool lists = kind == ANNOT_DATA || kind == ANNOT_VTABLE; /* a template's instances */
        U32Vec vas = {0};
        if (!srcdef_addrs(after_kw, &vas, &endv) || *endv || (vas.len > 1 && !lists)) {
            vec_push(errors, lists ? xprintf("%s:%zu: `// %s` takes one address (0x%%08X), or those of a template's "
                                             "instances (0x%%08X, 0x%%08X)",
                                             path, i + 1, kw)
                                   : xprintf("%s:%zu: `// %s` takes one address (0x%%08X)", path, i + 1, kw));
            vec_free(&vas);
            continue;
        }
        Annot a = {xstrdup(path), (u32)(i + 1), vas.data[0], (AnnotKind)kind, false, false, false, 0,
                   NULL,          NULL,         0,           0,               false, false, false, vas.len > 1};
        size_t j = i + 1;
        bool skip_block = false;
        bool past_vtable = false;
        for (; j < lines.len; j++) {
            const char *s = skip_space_c(lines.data[j]);
            if (skip_block) {
                advance_block_comment(lines.data[j], &skip_block);
                continue;
            }
            if (!*s) continue;
            if (s[0] == '/' && s[1] == '*') {
                /* Skip block comments on their own lines; if code follows the closing `* /` on the same line, stop. */
                const char *close = strstr(s + 2, "*/");
                if (!close) {
                    skip_block = true;
                    continue;
                }
                const char *after = skip_space_c(close + 2);
                if (!*after || (after[0] == '/' && after[1] == '/')) continue;
                break;
            }
            const char *cbody = slash_comment_body(s);
            if (!cbody) break;
            int next_kind = annot_kind(s);
            if (next_kind >= 0) {
                /* Multiple-inheritance classes carry one `// vtable:` line per vtable before the class definition. */
                if (a.kind == ANNOT_VTABLE && next_kind == ANNOT_VTABLE) {
                    past_vtable = true;
                    continue;
                }
                break;
            }
            if (!past_vtable) {
                if (str_prefix(cbody, "stop:")) {
                    a.stop = true;
                    if (str_prefix(cbody, temp_stop_body)) {
                        a.temp_stop = true;
                        a.stop_line = (u32)(j + 1);
                    }
                }
                if (str_prefix(cbody, "pending:")) a.pending = true;
            }
        }
        StrBuf def = {0};
        bool def_block = false, def_pp = false;
        for (size_t k = j; k < lines.len && k < j + 64; k++) {
            const char *ln = lines.data[k];
            if (!def_block && !def_pp && annot_kind(ln) >= 0) break;
            if (!def_block && !def_pp && *skip_space_c(ln) == '#') {
                size_t len = strlen(ln);
                def_pp = len > 0 && ln[len - 1] == '\\';
                continue;
            } else if (def_pp) {
                size_t len = strlen(ln);
                def_pp = len > 0 && ln[len - 1] == '\\';
                continue;
            }
            append_code_line(&def, ln, &def_block);
            if (!def_block && ends_definition(a.kind, sb_cstr(&def))) break;
        }
        char *name = NULL;
        bool decl_only = false;
        if (j < lines.len && annot_kind(lines.data[j]) < 0) {
            const char *text_def = sb_cstr(&def);
            switch (a.kind) {
            case ANNOT_MATCH: {
                name = parse_func_sig(text_def, &a.nparams, &a.has_nparams, &a.is_template);
                if (name && is_func_decl_only(&lines, j)) decl_only = true;
                char *test = srcdef_test_name(lines.data[j]);
                if (test) { /* a UnitTest macro line: the body below it is PerformTest's */
                    free(name);
                    name = xprintf("%sTest::PerformTest", test);
                    a.nparams = 0;
                    a.has_nparams = true;
                    free(test);
                }
                break;
            }
            case ANNOT_DATA:
                name = variable_name(text_def);
                a.is_template = srcdef_is_template(text_def);
                break;
            case ANNOT_VTABLE:
                name = class_name(text_def);
                a.is_template = srcdef_is_template(text_def);
                break;
            case ANNOT_ADDR:
                name = parse_func_sig(text_def, &a.nparams, &a.has_nparams, &a.is_template);
                a.alt_name = variable_name(text_def);
                if (!name && a.alt_name) {
                    name = a.alt_name;
                    a.alt_name = NULL;
                }
                break;
            }
        }
        sb_free(&def);
        a.def_name = name ? name : xstrdup("");
        a.def_line = (u32)(j + 1);
        if (!name) {
            static const char *const what[] = {"function definition", "variable definition", "class definition",
                                               "declaration"};
            vec_push(errors, xprintf("%s:%zu: no %s follows the annotation", path, i + 1, what[a.kind]));
        } else if (decl_only) {
            vec_push(errors, xprintf("%s:%zu: a declaration follows `// match:` (no function definition)", path, i + 1));
        }
        vec_push(out, a);
        for (size_t n = 1; n < vas.len; n++) { /* the other instances: the same definition and marks */
            Annot more = a;
            more.va = vas.data[n];
            more.file = xstrdup(a.file);
            more.def_name = xstrdup(a.def_name);
            vec_push(out, more);
        }
        vec_free(&vas);
    }
    strlist_free(&lines);
}

/* ---- name canonicalisation (operators, conversion types, template arguments) ----------------------------------- */

/* Canonicalises a conversion operator's target type (after `operator `): optionally strips template arguments
 * `<...>`, and moves leading west-const/volatile (`const void *`, `const Foo &`) to east-const (`void const*`,
 * `Foo const&`), matching the PDB's undecorated spelling. */
static void canonicalize_conv_type(const char *s, bool strip_templates, StrBuf *out) {
    StrBuf tmp = {0};
    for (const char *p = s; *p;) {
        if (strip_templates && *p == '<') {
            const char *after = skip_balanced(p, '<', '>');
            if (after) {
                p = after;
                continue;
            }
        }
        sb_putc(&tmp, *p++);
    }
    typedef struct {
        const char *p;
        size_t n;
        bool word; /* identifier/keyword/:: token (vs * or &) */
    } Tok;
    VEC(Tok) toks = {0};
    const char *p = sb_cstr(&tmp);
    while (*p) {
        if (*p == ' ' || *p == '\t') {
            p++;
            continue;
        }
        if (*p == '*' || *p == '&') {
            Tok tk = {p, 1, false};
            vec_push(&toks, tk);
            p++;
        } else {
            const char *q = p;
            while (*q && *q != ' ' && *q != '\t' && *q != '*' && *q != '&') q++;
            Tok tk = {p, (size_t)(q - p), true};
            vec_push(&toks, tk);
            p = q;
        }
    }
    /* Move leading `const` / `volatile` qualifiers past the base type words (before the first `*` or `&`). */
    size_t lead = 0;
    while (lead < toks.len && toks.data[lead].word &&
           ((toks.data[lead].n == 5 && memcmp(toks.data[lead].p, "const", 5) == 0) ||
            (toks.data[lead].n == 8 && memcmp(toks.data[lead].p, "volatile", 8) == 0))) {
        lead++;
    }
    size_t base_end = lead;
    while (base_end < toks.len && toks.data[base_end].word) base_end++;
    if (lead > 0 && base_end > lead) {
        Tok *reord = xmalloc(toks.len * sizeof *reord);
        size_t o = 0;
        for (size_t i = lead; i < base_end; i++) reord[o++] = toks.data[i];
        for (size_t i = 0; i < lead; i++) reord[o++] = toks.data[i];
        for (size_t i = base_end; i < toks.len; i++) reord[o++] = toks.data[i];
        memcpy(toks.data, reord, toks.len * sizeof *reord);
        free(reord);
    }
    for (size_t i = 0; i < toks.len; i++) {
        if (i > 0 && toks.data[i - 1].word && toks.data[i].word) sb_putc(out, ' ');
        sb_append(out, toks.data[i].p, toks.data[i].n);
    }
    vec_free(&toks);
    sb_free(&tmp);
}

/* Canonicalises a qualified C++ name for comparison: removes spaces outside `operator <type>` / `operator new`,
 * handles every C++03 operator (including new[], delete[], (), [], punctuation, template and conversion operators),
 * and strips template arguments `<...>` when `strip_templates` is true. */
static char *canonicalize_name(const char *name, bool strip_templates) {
    StrBuf out = {0};
    for (const char *p = name; *p;) {
        if (at_keyword(name, p, "operator")) {
            sb_puts(&out, "operator");
            p = skip_space_c(p + 8);
            if (at_keyword(name, p, "new") || at_keyword(name, p, "delete")) {
                size_t kw = *p == 'n' ? 3 : 6;
                sb_putc(&out, ' ');
                sb_append(&out, p, kw);
                p = skip_space_c(p + kw);
                if (*p == '[') {
                    const char *q = skip_space_c(p + 1);
                    if (*q == ']') {
                        sb_puts(&out, "[]");
                        p = skip_space_c(q + 1);
                    }
                }
                if (strip_templates && *p == '<') {
                    const char *after = skip_balanced(p, '<', '>');
                    if (after) p = after;
                }
                continue;
            }
            if (*p == '(') {
                const char *after = skip_balanced(p, '(', ')');
                if (after) {
                    sb_puts(&out, "()");
                    p = skip_space_c(after);
                    if (strip_templates && *p == '<') {
                        const char *t = skip_balanced(p, '<', '>');
                        if (t) p = t;
                    }
                    continue;
                }
            }
            if (*p == '[') {
                const char *q = skip_space_c(p + 1);
                if (*q == ']') {
                    sb_puts(&out, "[]");
                    p = skip_space_c(q + 1);
                    if (strip_templates && *p == '<') {
                        const char *t = skip_balanced(p, '<', '>');
                        if (t) p = t;
                    }
                    continue;
                }
            }
            /* PDB templated conversion operator: `operator<Arg> RetType` (followed by a conversion type). */
            if (*p == '<') {
                const char *after = skip_balanced(p, '<', '>');
                if (after && (*after == ' ' || *after == '\t')) {
                    const char *rest = skip_space_c(after);
                    if (*rest && *rest != '=') {
                        if (!strip_templates) {
                            for (const char *q = p; q < after; q++) {
                                if (*q != ' ' && *q != '\t') sb_putc(&out, *q);
                            }
                        }
                        sb_putc(&out, ' ');
                        canonicalize_conv_type(rest, strip_templates, &out);
                        break;
                    }
                }
            }
            /* Punctuation operators (ordered longest first, with `<` / `<<` disambiguated against template `<...>`). */
            const char *op_tok = NULL;
            size_t op_len = 0;
            if (p[0] == '<') {
                if (p[1] == '<' && p[2] == '=') { op_tok = "<<="; op_len = 3; }
                else if (p[1] == '<' && (p[2] == '<' || p[2] == 0 || p[2] == ' ' || p[2] == '\t')) {
                    op_tok = "<<"; op_len = 2;
                } else if (p[1] == '=') { op_tok = "<="; op_len = 2; }
                else { op_tok = "<"; op_len = 1; }
            } else {
                static const char *const OPS[] = {"->*", ">>=", ">>", ">=", "==", "!=", "+=", "-=", "*=", "/=",
                                                  "%=",  "&=",  "|=", "^=", "&&", "||", "++", "--", "->", "+",
                                                  "-",   "*",   "/",  "%",  "&",  "|",  "^",  "~",  "!",  "=",
                                                  ">",   ","};
                for (size_t k = 0; k < COUNTOF(OPS); k++) {
                    size_t n = strlen(OPS[k]);
                    if (strncmp(p, OPS[k], n) == 0) {
                        op_tok = OPS[k];
                        op_len = n;
                        break;
                    }
                }
            }
            if (op_tok) {
                sb_append(&out, op_tok, op_len);
                p = skip_space_c(p + op_len);
                if (strip_templates && *p == '<') {
                    const char *after = skip_balanced(p, '<', '>');
                    if (after) p = after;
                }
                continue;
            }
            /* Conversion operator: `operator <type>` */
            sb_putc(&out, ' ');
            canonicalize_conv_type(p, strip_templates, &out);
            break;
        }
        if (strip_templates && *p == '<') {
            const char *after = skip_balanced(p, '<', '>');
            if (after) {
                p = after;
                continue;
            }
        }
        if (*p == ' ' || *p == '\t') {
            p++;
            continue;
        }
        sb_putc(&out, *p++);
    }
    return sb_detach(&out);
}

/* A class template's conversion operator whose target is one of the class's template arguments ("Wrap<Foo>::operator
 * Foo const &"), with that argument by its position: "Wrap::operator $0 const&". NULL for every other name. */
static char *generic_conversion(const char *pdb) {
    char *full = canonicalize_name(pdb, false);
    const char *args = NULL, *args_end = NULL, *target = NULL;
    for (const char *p = full; *p && !target;) {
        const char *after = *p == '<' ? skip_balanced(p, '<', '>') : NULL;
        if (after) {
            args = p + 1;
            args_end = after - 1;
            p = after;
        } else if (args && p == args_end + 1 && str_prefix(p, "::operator ")) {
            target = p + 11;
        } else {
            p++;
        }
    }
    char *out = NULL;
    if (target) {
        size_t n = 0;
        while (target[n] && !strchr(" *&", target[n])) {
            const char *after = target[n] == '<' ? skip_balanced(target + n, '<', '>') : NULL;
            n = after ? (size_t)(after - target) : n + 1;
        }
        u32 index = 0;
        for (const char *p = args; n && p < args_end; index++) {
            const char *q = p;
            while (q < args_end && *q != ',') {
                const char *after = *q == '<' ? skip_balanced(q, '<', '>') : NULL;
                q = after ? after : q + 1;
            }
            if ((size_t)(q - p) == n && memcmp(p, target, n) == 0) {
                char *cls = xstrndup(full, (size_t)(args_end + 1 - full));
                char *bare = canonicalize_name(cls, true);
                out = xprintf("%s::operator $%u%s", bare, index, target + n);
                free(bare);
                free(cls);
                break;
            }
            p = q + 1;
        }
    }
    free(full);
    return out;
}

/* `generic` (generic_conversion) and a definition's "operator T const&" or "Wrap::operator T const&": the same but for
 * the template parameter's name. */
static bool conversion_agrees(const char *generic, const char *def) {
    const char *op = str_prefix(def, "operator ") ? def : strstr(def, "::operator ");
    if (!op) return false;
    const char *word = op + (op == def ? 9 : 11);
    const char *rest = word;
    while (is_ident(*rest)) rest++;
    const char *slot = strchr(generic, '$');
    const char *tail = slot + 1;
    while (*tail >= '0' && *tail <= '9') tail++;
    size_t nd = (size_t)(word - def), ng = (size_t)(slot - generic);
    if (rest == word || strcmp(rest, tail) != 0 || nd > ng || memcmp(slot - nd, def, nd) != 0) return false;
    return nd == ng || (ng >= nd + 2 && slot[-(ptrdiff_t)nd - 1] == ':' && slot[-(ptrdiff_t)nd - 2] == ':');
}

/* The PDB's "A::B::f" and a definition's "f" or "B::f" agree (spaces normalised; template arguments stripped when
 * `strip_templates` is true). */
static bool names_agree_ex(const char *pdb, const char *def, bool strip_templates) {
    char *x = canonicalize_name(pdb, strip_templates);
    char *y = canonicalize_name(def, strip_templates);
    size_t nx = strlen(x), ny = strlen(y);
    bool yes = strcmp(x, y) == 0 || (nx > ny + 2 && strcmp(x + nx - ny, y) == 0 && x[nx - ny - 1] == ':' &&
                                     x[nx - ny - 2] == ':');
    if (!yes && strip_templates) {
        char *g = generic_conversion(pdb);
        yes = g && conversion_agrees(g, y);
        free(g);
    }
    free(x);
    free(y);
    return yes;
}

/* True when a PDB procedure name carries template arguments (distinguishing `Foo<int>` and `operator<<<256>` from
 * non-template `operator<` / `operator<<`). */
static bool is_template_instance_name(const char *pdb_name) {
    if (!strchr(pdb_name, '<')) return false;
    char *a = canonicalize_name(pdb_name, false);
    char *b = canonicalize_name(pdb_name, true);
    bool yes = strcmp(a, b) != 0;
    free(a);
    free(b);
    return yes;
}

/* True when `f` is another instantiation of the same template definition as `f_annot`. */
static bool same_template_def(const PdbFunc *f_annot, const PdbFunc *f) {
    if (!f_annot || !f || f_annot->va == f->va) return false;
    if (f_annot->has_nparams && f->has_nparams && f_annot->nparams != f->nparams) return false;
    if (*f_annot->file && *f->file && (!str_ieq(f_annot->file, f->file) || f_annot->line != f->line)) return false;
    char *a = canonicalize_name(f_annot->name, true);
    char *b = canonicalize_name(f->name, true);
    bool yes = strcmp(a, b) == 0;
    if (!yes) { /* a conversion to the class's own template argument */
        char *ga = generic_conversion(f_annot->name), *gb = generic_conversion(f->name);
        yes = ga && gb && strcmp(ga, gb) == 0;
        free(ga);
        free(gb);
    }
    free(a);
    free(b);
    return yes;
}

typedef VEC(const PdbFunc *) PdbFuncPtrVec;

/* True when `f` is another module's copy of the same header `static` (`lproc`) definition as `f_annot`. */
static bool same_header_static_def(const PdbFunc *f_annot, const PdbFunc *f) {
    if (!f_annot || !f || f_annot->va == f->va) return false;
    if (f_annot->kind != PDB_LPROC || f->kind != PDB_LPROC) return false;
    if (f_annot->mod == f->mod) return false;
    if (!*f_annot->file || !*f->file || !f_annot->line || f_annot->line != f->line) return false;
    if (!str_ieq(f_annot->file, f->file)) return false;
    if (strcmp(f_annot->name, f->name) != 0) return false;
    if (f_annot->has_nparams && f->has_nparams && f_annot->nparams != f->nparams) return false;
    if (*f_annot->sig && *f->sig && strcmp(f_annot->sig, f->sig) != 0) return false;
    return true;
}

static const char *shown_path(const Ctx *c, const char *path) {
    size_t n = strlen(c->root);
    return str_iprefix(path, c->root) && (path[n] == '\\') ? path + n + 1 : path;
}

/* Several addresses on one annotation are a template's instances: an error for anything else at one of them. */
static void list_check(const Annot *a, const char *pdb_name, const char *where, StrList *errors) {
    if (!a->listed || (a->is_template && is_template_instance_name(pdb_name))) return;
    vec_push(errors, xprintf("%s:%u: several addresses are for a template's instances: %s", where, a->line,
                             a->is_template ? pdb_name : "the definition is not a template's"));
}

u32 annot_check_ex(Ctx *c, const Unit *u, AnnotList *annots, UnitResult *r, StrList *errors, StrList *warnings) {
    U32Map seen = {0};
    u32 failed = 0;
    PdbFuncPtrVec tpl_annots = {0};    /* claimed template definitions */
    PdbFuncPtrVec static_annots = {0}; /* claimed statics (lproc) */
    for (size_t i = 0; i < annots->len; i++) {
        Annot *a = &annots->data[i];
        const char *where = shown_path(c, a->file);
        bool in_unit = str_ieq(a->file, u->path);
        if (a->stop && a->pending) {
            vec_push(errors, xprintf("%s:%u: 0x%08X has both `// stop:` and `// pending:`", where, a->line, a->va));
        }
        if (a->kind == ANNOT_ADDR) {
            /* a declaration (a header's, of what another unit defines, may share an address with that unit's
             * `// match:`): the address must be the PDB's procedure or global of that name */
            const PdbFunc *f = pdbtab_func_at(&c->tabs, a->va);
            const PdbGlobal *g = pdbtab_global_at(&c->tabs, a->va);
            const PdbPublic *pub = pdbtab_public_at(&c->tabs, a->va);
            char *pub_name = pub ? undecorate_name(pub->name) : NULL;
            const char *pdb_name = f && f->kind != PDB_OTHER ? f->name : g && *g->name ? g->name : pub_name;
            if (!pdb_name) {
                vec_push(errors, xprintf("%s:%u: no procedure or global of the PDB is at 0x%08X", where, a->line,
                                         a->va));
            } else if (*a->def_name && !names_agree_ex(pdb_name, a->def_name, true) &&
                       !(a->alt_name && names_agree_ex(pdb_name, a->alt_name, true))) {
                vec_push(errors, xprintf("%s:%u: the declaration is of %s, the PDB's 0x%08X is %s", where,
                                         a->def_line, a->def_name, a->va, pdb_name));
            }
            free(pub_name);
            continue;
        }
        u64 *prev = umap_put(&seen, a->va, NULL);
        if (*prev) {
            const Annot *p = &annots->data[*prev - 1];
            vec_push(errors, xprintf("%s:%u: 0x%08X is annotated twice (also %s:%u)", where, a->line, a->va,
                                     shown_path(c, p->file), p->line));
            continue;
        }
        *prev = i + 1;
        bool claimed = !a->stop && !a->pending;
        if (a->kind == ANNOT_VTABLE) {
            const PdbPublic *pub = pdbtab_public_at(&c->tabs, a->va);
            if (!pub || !str_prefix(pub->name, "??_7")) {
                vec_push(errors, xprintf("%s:%u: no vtable of the PDB is at 0x%08X", where, a->line, a->va));
                continue;
            }
            char *cls = vtable_class(pub->name);
            list_check(a, cls, where, errors);
            if (*a->def_name && !names_agree_ex(cls, a->def_name, true)) {
                vec_push(errors, xprintf("%s:%u: the annotation's class is %s, the PDB's 0x%08X is the vtable of %s",
                                         where, a->def_line, a->def_name, a->va, cls));
            }
            bool attached = false;
            for (size_t k = 0; k < r->ndata; k++) {
                DataResult *d = &r->data[k];
                if (d->kind != DATA_VTABLE || !d->has_target || d->va != a->va) continue;
                attached = true;
                d->claimed = claimed;
                if (claimed && d->status != ST_MATCH) {
                    d->claim_failed = true;
                    failed++;
                }
                break;
            }
            if (!attached && in_unit && warnings) {
                vec_push(warnings, xprintf("%s:%u: `// vtable: 0x%08X` (%s) did not attach to any vtable in %s", where,
                                           a->line, a->va, cls, u->mod->object));
            }
            free(cls);
            continue;
        }
        if (a->kind == ANNOT_DATA) {
            const PdbGlobal *g = pdbtab_global_at(&c->tabs, a->va);
            if (!g || g->has_func || !*g->name) {
                vec_push(errors, xprintf("%s:%u: no global of the PDB is at 0x%08X", where, a->line, a->va));
                continue;
            }
            list_check(a, g->name, where, errors);
            /* a template's static: the PDB's name has the instance's arguments, the definition's the parameters */
            bool inst = a->is_template && is_template_instance_name(g->name);
            if (*a->def_name && !names_agree_ex(g->name, a->def_name, inst)) {
                vec_push(errors, xprintf("%s:%u: the annotation's global is %s, the PDB's 0x%08X is %s", where,
                                         a->def_line, a->def_name, a->va, g->name));
            }
            bool wrong_mod = in_unit && !global_of_module(g, u->mod->mod);
            if (wrong_mod) {
                i32 m = g->mod >= 0 ? g->mod : g->contrib_mod;
                const PdbModule *owner = pdbtab_module(&c->tabs, m);
                vec_push(errors, xprintf("%s:%u: the PDB places %s (0x%08X) in %s, not in %s", where, a->line,
                                         g->name, a->va, owner ? owner->object : "another module", u->mod->object));
            }
            bool attached = false;
            for (size_t k = 0; k < r->ndata; k++) {
                DataResult *d = &r->data[k];
                if (d->kind != DATA_GLOBAL || !d->has_target || d->va != a->va) continue;
                attached = true;
                d->claimed = claimed;
                if (claimed && d->status != ST_MATCH) {
                    d->claim_failed = true;
                    failed++;
                }
                break;
            }
            if (!attached && in_unit && !wrong_mod && warnings) {
                vec_push(warnings, xprintf("%s:%u: `// data: 0x%08X` (%s) did not attach to any global in %s", where,
                                           a->line, a->va, g->name, u->mod->object));
            }
            continue;
        }
        const PdbFunc *f = pdbtab_func_at(&c->tabs, a->va);
        if (!f || f->kind == PDB_OTHER) {
            vec_push(errors, xprintf("%s:%u: no procedure of the PDB starts at 0x%08X", where, a->line, a->va));
            continue;
        }
        bool is_tpl = a->is_template || is_template_instance_name(f->name);
        if (*a->def_name) {
            if (!names_agree_ex(f->name, a->def_name, is_tpl)) {
                vec_push(errors, xprintf("%s:%u: the annotation's function is %s, the PDB's 0x%08X is %s", where,
                                         a->def_line, a->def_name, a->va, f->name));
            } else if (a->has_nparams && f->has_nparams && a->nparams != f->nparams) {
                vec_push(errors, xprintf("%s:%u: the annotation's function %s has %u parameter%s, the PDB's 0x%08X "
                                         "(%s) has %u",
                                         where, a->def_line, a->def_name, a->nparams, a->nparams == 1 ? "" : "s", a->va,
                                         f->name, f->nparams));
            }
        }
        bool wrong_mod = in_unit && f->mod != u->mod->mod;
        if (wrong_mod) {
            const PdbModule *owner = pdbtab_module(&c->tabs, f->mod);
            vec_push(errors, xprintf("%s:%u: the PDB places %s (0x%08X) in %s, not in %s", where, a->line, f->name,
                                     a->va, owner ? owner->object : "another module", u->mod->object));
        }
        if (claimed) {
            if (is_template_instance_name(f->name)) vec_push(&tpl_annots, f);
            else if (f->kind == PDB_LPROC) vec_push(&static_annots, f);
        }
        bool attached = false;
        for (size_t k = 0; k < r->nfuncs; k++) {
            FuncResult *fr = &r->funcs[k];
            if (!fr->pdb || fr->va != a->va) continue;
            attached = true;
            fr->claimed = claimed;
            /* Follow the linker: when the module owning the kept copy is a unit under src\, its copy decides, so a
             * non-owning unit's SHARED copy is reported without failing the claim. */
            if (claimed && fr->status != ST_MATCH && !(fr->shared && unit_exists_for_module(c, fr->owner))) {
                fr->claim_failed = true;
                failed++;
            }
            break;
        }
        if (!attached && in_unit && !wrong_mod && warnings) {
            vec_push(warnings, xprintf("%s:%u: `// match: 0x%08X` (%s) did not attach to any function in %s", where,
                                       a->line, a->va, f->name, u->mod->object));
        }
    }
    /* Other MATCH instances of a claimed template definition, and other modules' MATCH copies of a claimed header
     * static, are reported as INSTANCE; they count (owner's rulings). */
    for (size_t k = 0; k < r->nfuncs && (tpl_annots.len || static_annots.len); k++) {
        FuncResult *fr = &r->funcs[k];
        if (!fr->pdb || fr->status != ST_MATCH || fr->claimed) continue;
        bool tpl = is_template_instance_name(fr->pdb->name);
        if (!tpl && fr->pdb->kind != PDB_LPROC) continue;
        const PdbFuncPtrVec *defs = tpl ? &tpl_annots : &static_annots;
        for (size_t di = 0; di < defs->len; di++) {
            if (annot_same_definition(defs->data[di], fr->pdb)) {
                fr->instance = true;
                fr->instance_of = defs->data[di]->va;
                break;
            }
        }
    }
    vec_free(&tpl_annots);
    vec_free(&static_annots);
    umap_free(&seen);
    return failed;
}

u32 annot_check(Ctx *c, const Unit *u, AnnotList *annots, UnitResult *r, StrList *errors) {
    return annot_check_ex(c, u, annots, r, errors, NULL);
}

void annot_list_free(AnnotList *l) {
    for (size_t i = 0; i < l->len; i++) {
        free(l->data[i].file);
        free(l->data[i].def_name);
        free(l->data[i].alt_name);
    }
    vec_free(l);
}

bool annot_names_agree(const char *pdb_name, const char *def_name, bool strip_templates) {
    return names_agree_ex(pdb_name, def_name, strip_templates);
}

bool annot_is_template_instance(const char *pdb_name) { return is_template_instance_name(pdb_name); }

bool annot_same_definition(const PdbFunc *a, const PdbFunc *b) {
    if (!a || !b || a->va == b->va) return false;
    if (is_template_instance_name(a->name) && is_template_instance_name(b->name)) return same_template_def(a, b);
    return same_header_static_def(a, b);
}
