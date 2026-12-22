/* Function definitions in source text and the line VC9 records first (srcdef.h). */
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "sev2/srcdef.h"
#include "sev2/str.h"

/* ---- code of a line: comments and preprocessor lines removed, literals blanked ------------------------------------ */

char *srcdef_line_code(const char *line, SrcLex *st) {
    size_t n = strlen(line);
    char *out = xmalloc(n + 1);
    memset(out, ' ', n);
    out[n] = 0;
    if (st->in_pp) {
        st->in_pp = n > 0 && line[n - 1] == '\\';
        return out;
    }
    if (!st->in_block) {
        const char *t = line;
        while (*t == ' ' || *t == '\t') t++;
        if (*t == '#') {
            st->in_pp = n > 0 && line[n - 1] == '\\';
            return out;
        }
    }
    bool in_str = false, in_chr = false;
    for (size_t i = 0; i < n; i++) {
        char c = line[i];
        if (st->in_block) {
            if (c == '*' && line[i + 1] == '/') {
                st->in_block = false;
                i++;
            }
            continue;
        }
        if (in_str || in_chr) {
            if (c == '\\' && i + 1 < n) {
                i++;
                continue;
            }
            if ((in_str && c == '"') || (in_chr && c == '\'')) {
                out[i] = c;
                in_str = in_chr = false;
            }
            continue;
        }
        if (c == '/' && line[i + 1] == '/') break;
        if (c == '/' && line[i + 1] == '*') {
            st->in_block = true;
            i++;
            continue;
        }
        if (c == '"') in_str = true;
        else if (c == '\'') in_chr = true;
        out[i] = c;
    }
    return out;
}

static bool is_ident(char c) { return isalnum((unsigned char)c) || c == '_'; }

/* `word` as a whole word in s */
static bool has_word(const char *s, const char *word) {
    size_t n = strlen(word);
    for (const char *p = strstr(s, word); p; p = strstr(p + 1, word)) {
        if ((p == s || !is_ident(p[-1])) && !is_ident(p[n])) return true;
    }
    return false;
}

/* `template <` with at least one parameter at the start of s (not `template <>`) */
static bool starts_template_header(const char *s) {
    while (*s == ' ' || *s == '\t') s++;
    if (strncmp(s, "template", 8) != 0 || is_ident(s[8])) return false;
    s += 8;
    while (*s == ' ' || *s == '\t') s++;
    if (*s != '<') return false;
    s++;
    while (*s == ' ' || *s == '\t') s++;
    return *s && *s != '>';
}

static bool is_annotation_line(const char *s) {
    while (*s == ' ' || *s == '\t') s++;
    if (s[0] != '/' || s[1] != '/') return false;
    s += 2;
    while (*s == ' ' || *s == '\t') s++;
    return str_prefix(s, "match:") || str_prefix(s, "data:") || str_prefix(s, "vtable:") || str_prefix(s, "addr:");
}

/* ---- scopes --------------------------------------------------------------------------------------------------- */

enum { SCOPE_OTHER, SCOPE_NAMESPACE, SCOPE_CLASS, SCOPE_CLASS_TPL };

void srcscopes_build(const StrList *lines, SrcScopes *out) {
    out->n = lines->len;
    out->in_class = xcalloc(lines->len ? lines->len : 1, 1);
    out->in_class_tpl = xcalloc(lines->len ? lines->len : 1, 1);
    VEC(u8) stack = {0};
    u32 tpl_depth = 0; /* class-template scopes on the stack */
    StrBuf head = {0};  /* code since the last `;`, `{` or `}` */
    SrcLex st = {0};
    int paren = 0;
    for (size_t li = 0; li < lines->len; li++) {
        u8 top = stack.len ? stack.data[stack.len - 1] : SCOPE_NAMESPACE;
        out->in_class[li] = top == SCOPE_CLASS || top == SCOPE_CLASS_TPL;
        out->in_class_tpl[li] = tpl_depth > 0;
        char *code = srcdef_line_code(lines->data[li], &st);
        for (const char *p = code; *p; p++) {
            char c = *p;
            if (c == '(') paren++;
            else if (c == ')' && paren > 0) paren--;
            if (c == ';' && paren == 0) {
                sb_clear(&head);
            } else if (c == '{') {
                const char *h = sb_cstr(&head);
                u8 kind = SCOPE_OTHER;
                if (has_word(h, "namespace")) {
                    kind = SCOPE_NAMESPACE;
                } else if ((has_word(h, "class") || has_word(h, "struct") || has_word(h, "union")) && !strchr(h, '(') &&
                           !strchr(h, '=') && paren == 0) {
                    kind = starts_template_header(h) ? SCOPE_CLASS_TPL : SCOPE_CLASS;
                }
                vec_push(&stack, kind);
                if (kind == SCOPE_CLASS_TPL) tpl_depth++;
                sb_clear(&head);
                paren = 0;
            } else if (c == '}') {
                if (stack.len) {
                    if (stack.data[stack.len - 1] == SCOPE_CLASS_TPL) tpl_depth--;
                    stack.len--;
                }
                sb_clear(&head);
                paren = 0;
            } else {
                sb_putc(&head, c);
            }
        }
        sb_putc(&head, ' ');
        free(code);
    }
    sb_free(&head);
    vec_free(&stack);
}

void srcscopes_free(SrcScopes *s) {
    free(s->in_class);
    free(s->in_class_tpl);
    memset(s, 0, sizeof *s);
}

/* ---- one definition ------------------------------------------------------------------------------------------- */

bool srcdef_find(const StrList *lines, const SrcScopes *scopes, size_t start, bool is_ctor, SrcDef *out) {
    memset(out, 0, sizeof *out);
    if (start >= lines->len) return false;
    SrcLex st = {0};
    int paren = 0, brace = 0;
    bool params_done = false; /* the parameter list after the name has closed */
    StrBuf head = {0};
    bool found = false;
    for (size_t i = start; i < lines->len && !found; i++) {
        if (!brace && !out->open_line && i > start && is_annotation_line(lines->data[i])) break;
        char *code = srcdef_line_code(lines->data[i], &st);
        bool stop = false;
        for (const char *p = code; *p && !stop; p++) {
            char c = *p;
            if (brace) {
                if (c == '{') brace++;
                else if (c == '}' && --brace == 0) {
                    out->close_line = (u32)(i + 1);
                    found = true;
                    stop = true;
                }
                continue;
            }
            if (!out->open_line && !out->name_line) sb_putc(&head, c);
            if (c == '(') {
                if (paren == 0 && !out->name_line) out->name_line = (u32)(i + 1);
                paren++;
            } else if (c == ')' && paren > 0) {
                if (--paren == 0 && out->name_line) params_done = true;
            } else if (paren == 0 && c == ';') {
                stop = true;
            } else if (paren == 0 && c == ':' && p[1] == ':') {
                p++;
            } else if (paren == 0 && c == ':' && params_done && !out->init_line) {
                out->init_line = (u32)(i + 1);
            } else if (paren == 0 && c == '{') {
                out->open_line = (u32)(i + 1);
                brace = 1;
            }
        }
        free(code);
        if (stop && !found) break;
        if (!out->name_line) sb_putc(&head, ' ');
    }
    out->member_template = starts_template_header(sb_cstr(&head));
    sb_free(&head);
    if (!found) {
        memset(out, 0, sizeof *out);
        return false;
    }
    if (scopes && start < scopes->n) {
        out->in_class = scopes->in_class[start] != 0;
        out->in_class_tpl = scopes->in_class_tpl[start] != 0;
    }
    out->first_line = out->open_line;
    if (out->name_line && out->name_line < out->open_line && out->in_class) {
        if (out->member_template && out->in_class_tpl) {
            out->first_line = out->name_line;
            out->rule = "member template in a class template's body: its name's line";
        } else if (is_ctor && !out->member_template && !out->init_line) {
            out->first_line = out->name_line;
            out->rule = "constructor in its class's body: its name's line";
        } else if (is_ctor && !out->member_template && out->init_line > out->name_line &&
                   out->init_line == out->open_line && !out->in_class_tpl) {
            out->first_line = out->name_line;
            out->rule = "constructor in its class's body, `: ... {` below its name: its name's line";
        }
    }
    return true;
}

/* ---- a one-line definition's `// match:` comment --------------------------------------------------------------- */

bool srcdef_one_line_def(const char *line, size_t *end) {
    const char *t = line;
    while (*t == ' ' || *t == '\t') t++;
    if (!*t || *t == '#') return false;
    SrcLex st = {0};
    char *code = srcdef_line_code(line, &st);
    int paren = 0, brace = 0;
    bool params = false, closed = false, ok = !st.in_block;
    size_t last = 0; /* past the closing brace, or a `;` after it */
    for (size_t i = 0; code[i] && ok; i++) {
        char c = code[i];
        if (c == ' ' || c == '\t' || c == '\r') continue;
        if (closed) {
            ok = c == ';' && code[last - 1] == '}';
            last = i + 1;
        } else if (brace) {
            if (c == '{') brace++;
            else if (c == '}' && --brace == 0) {
                closed = true;
                last = i + 1;
            }
        } else if (c == '(') {
            paren++;
        } else if (c == ')') {
            ok = --paren >= 0;
            params = true;
        } else if (c == '{') {
            ok = params && paren == 0;
            brace = 1;
        } else if (c == '}' || (c == ';' && paren == 0) || c == '\\') {
            ok = false;
        }
    }
    free(code);
    if (!ok || !closed) return false;
    if (end) *end = last;
    return true;
}

bool srcdef_line_match(const char *line, SrcLineMatch *out) {
    size_t at = 0;
    if (!strstr(line, "match:") || !srcdef_one_line_def(line, &at)) return false;
    const char *p = line + at;
    for (;;) {
        while (*p == ' ' || *p == '\t') p++;
        const char *close = p[0] == '/' && p[1] == '*' ? strstr(p + 2, "*/") : NULL;
        if (!close) break;
        p = close + 2;
    }
    if (p[0] != '/' || p[1] != '/') return false;
    size_t comment = (size_t)(p - line);
    p += 2;
    while (*p == ' ' || *p == '\t') p++;
    if (!str_prefix(p, "match:")) return false;
    p += 6;
    while (*p == ' ' || *p == '\t') p++;
    const char *e = p;
    while (*e && *e != ' ' && *e != '\t' && *e != '\r') e++;
    char *tok = xstrndup(p, (size_t)(e - p));
    u32 va = 0;
    bool ok = str_iprefix(tok, "0x") && str_parse_u32(tok, &va) && va;
    free(tok);
    while (*e == ' ' || *e == '\t' || *e == '\r') e++;
    if (!ok || (*e && (e[0] != '/' || e[1] != '/'))) return false;
    if (out) {
        out->va = va;
        out->comment = comment;
        out->marks = (size_t)(e - line);
    }
    return true;
}

const char *srcdef_line_mark(const char *marks, const char *word) {
    for (const char *p = strstr(marks, "//"); p; p = strstr(p + 2, "//")) {
        const char *b = p + 2;
        while (*b == ' ' || *b == '\t') b++;
        if (str_prefix(b, word)) return b;
        /* the rest of a mark's reason may hold `//`: a stop: or pending: runs to the end of the line */
        if (str_prefix(b, "stop:") || str_prefix(b, "pending:")) return NULL;
    }
    return NULL;
}

/* ---- constructor names ---------------------------------------------------------------------------------------- */

/* The last `::` component of s[0, n) at template depth 0, template arguments removed (allocated); *rest_n gets the
 * length before its `::` (0 when none). */
static char *last_component(const char *s, size_t n, size_t *rest_n) {
    int depth = 0;
    size_t cut = 0;
    bool any = false;
    for (size_t i = 0; i + 1 < n; i++) {
        if (s[i] == '<') depth++;
        else if (s[i] == '>' && depth > 0) depth--;
        else if (depth == 0 && s[i] == ':' && s[i + 1] == ':') {
            cut = i;
            any = true;
            i++;
        }
    }
    size_t from = any ? cut + 2 : 0;
    *rest_n = any ? cut : 0;
    StrBuf b = {0};
    depth = 0;
    for (size_t i = from; i < n; i++) {
        if (s[i] == '<') depth++;
        else if (s[i] == '>' && depth > 0) depth--;
        else if (!depth && s[i] != ' ') sb_putc(&b, s[i]);
    }
    return sb_detach(&b);
}

bool srcdef_is_ctor_name(const char *pdb_name) {
    size_t rest = 0;
    char *fn = last_component(pdb_name, strlen(pdb_name), &rest);
    bool yes = false;
    if (rest) {
        size_t rest2 = 0;
        char *cls = last_component(pdb_name, rest, &rest2);
        yes = *fn && strcmp(fn, cls) == 0;
        free(cls);
    }
    free(fn);
    return yes;
}
