/* inlines.c: the MISSING functions of a unit that are inline bodies of a header under src\, and whether our header
 * declares them, defines them or lacks them (match.exe --missing-inlines, docs/match.md). */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "match.h"
#include "sev2/fs.h"
#include "sev2/srcdef.h"

static bool is_ident_char(char c) { return isalnum((unsigned char)c) || c == '_'; }

static const char *skip_sp(const char *s) {
    while (*s == ' ' || *s == '\t') s++;
    return s;
}

/* The name without template arguments at its end ("Bar<int>" -> "Bar"; allocated). */
static char *strip_args(const char *s, size_t n) {
    StrBuf b = {0};
    int depth = 0;
    for (size_t i = 0; i < n; i++) {
        if (s[i] == '<') depth++;
        else if (s[i] == '>' && depth > 0) depth--;
        else if (!depth && s[i] != ' ') sb_putc(&b, s[i]);
    }
    return sb_detach(&b);
}

/* The function's own name (an operator keeps its symbol: "operator==", "operator()") and its class or namespace's
 * name (NULL for a free function), template arguments removed; allocated. */
static void split_name(const char *name, char **func_out, char **owner_out) {
    size_t n = strlen(name), op = n;
    int depth = 0;
    for (size_t i = 0; i < n && op == n; i++) {
        if (!depth && strncmp(name + i, "operator", 8) == 0 && (i == 0 || !is_ident_char(name[i - 1])) &&
            !is_ident_char(name[i + 8])) {
            op = i;
        } else if (name[i] == '<') {
            depth++;
        } else if (name[i] == '>' && depth > 0) {
            depth--;
        }
    }
    /* the last two `::` at template depth 0 before the function's own name */
    size_t last = n, prev = n;
    depth = 0;
    for (size_t i = 0; i < op; i++) {
        if (name[i] == '<') depth++;
        else if (name[i] == '>' && depth > 0) depth--;
        else if (!depth && name[i] == ':' && name[i + 1] == ':') {
            prev = last;
            last = i;
            i++;
        }
    }
    if (op < n) {
        StrBuf b = {0};
        for (const char *p = name + op; *p; p++) {
            if (*p != ' ') sb_putc(&b, *p);
        }
        *func_out = sb_detach(&b);
    } else {
        size_t f = last == n ? 0 : last + 2;
        *func_out = strip_args(name + f, n - f);
    }
    if (last == n) {
        *owner_out = NULL;
        return;
    }
    size_t o = prev == n ? 0 : prev + 2;
    *owner_out = strip_args(name + o, last - o);
}

/* Code of every line, and the brace depth at each line's start. */
typedef struct {
    char **code;
    i32 *depth;
    size_t n;
} Lexed;

static void lex_lines(const StrList *lines, Lexed *x) {
    x->n = lines->len;
    x->code = xcalloc(x->n ? x->n : 1, sizeof *x->code);
    x->depth = xcalloc(x->n ? x->n : 1, sizeof *x->depth);
    SrcLex st = {0};
    i32 depth = 0;
    for (size_t i = 0; i < lines->len; i++) {
        x->depth[i] = depth;
        x->code[i] = srcdef_line_code(lines->data[i], &st);
        for (const char *p = x->code[i]; *p; p++) {
            if (*p == '{') depth++;
            else if (*p == '}') depth--;
        }
    }
}

static void lexed_free(Lexed *x) {
    for (size_t i = 0; i < x->n; i++) free(x->code[i]);
    free(x->code);
    free(x->depth);
}

/* The brace depth just before column `col` of line i. */
static i32 depth_at(const Lexed *x, size_t i, size_t col) {
    i32 d = x->depth[i];
    for (size_t k = 0; k < col && x->code[i][k]; k++) {
        if (x->code[i][k] == '{') d++;
        else if (x->code[i][k] == '}') d--;
    }
    return d;
}

static bool word_at(const char *s, size_t col, const char *w) {
    size_t n = strlen(w);
    return strncmp(s + col, w, n) == 0 && (col == 0 || !is_ident_char(s[col - 1])) && !is_ident_char(s[col + n]);
}

typedef struct {
    u32 open, close; /* 1-based lines of the body's `{` and `}` */
    i32 depth;       /* the depth inside the body */
} Body;
typedef VEC(Body) BodyVec;

/* Where the code continues after (i, col): the next character that is not a blank, across lines. */
static bool next_char(const Lexed *x, size_t *i, size_t *col) {
    while (*i < x->n) {
        const char *s = x->code[*i];
        while (s[*col] == ' ' || s[*col] == '\t') (*col)++;
        if (s[*col]) return true;
        (*i)++;
        *col = 0;
    }
    return false;
}

/* The bodies of every class, struct, union or namespace named `owner`. */
static void find_bodies(const Lexed *x, const char *owner, BodyVec *out) {
    static const char *const KEYS[] = {"class", "struct", "union", "namespace"};
    for (size_t i = 0; i < x->n; i++) {
        const char *s = x->code[i];
        for (size_t col = 0; s[col]; col++) {
            size_t key = COUNTOF(KEYS);
            for (size_t k = 0; k < COUNTOF(KEYS) && key == COUNTOF(KEYS); k++) {
                if (word_at(s, col, KEYS[k])) key = k;
            }
            if (key == COUNTOF(KEYS)) continue;
            const char *p = skip_sp(s + col + strlen(KEYS[key]));
            size_t on = strlen(owner);
            if (strncmp(p, owner, on) != 0 || is_ident_char(p[on])) continue;
            /* the head runs to its `{` (a definition) or `;` (a declaration) */
            size_t li = i, lc = (size_t)(p - s) + on;
            int paren = 0;
            bool open = false;
            while (li < x->n) {
                const char *t = x->code[li];
                char ch = t[lc];
                if (!ch) {
                    li++;
                    lc = 0;
                    continue;
                }
                if (ch == '(') paren++;
                else if (ch == ')') paren--;
                else if (!paren && ch == ';') break;
                else if (!paren && ch == '{') {
                    open = true;
                    break;
                }
                lc++;
            }
            if (!open) continue;
            i32 d = depth_at(x, li, lc) + 1;
            size_t ci = li, cc = lc + 1;
            i32 cur = d;
            bool closed = false;
            while (ci < x->n && !closed) {
                const char *t = x->code[ci];
                for (; t[cc]; cc++) {
                    if (t[cc] == '{') cur++;
                    else if (t[cc] == '}' && --cur < d) {
                        closed = true;
                        break;
                    }
                }
                if (!closed) {
                    ci++;
                    cc = 0;
                }
            }
            Body b = {(u32)(li + 1), closed ? (u32)(ci + 1) : (u32)x->n, d};
            vec_push(out, b);
        }
    }
}

/* The parameter count of the list whose `(` is at (i, col), or -1 when it does not close; *end_line and *end_col get
 * the position after its `)`. */
static int count_params(const Lexed *x, size_t i, size_t col, size_t *end_line, size_t *end_col) {
    int depth = 0, commas = 0;
    bool any = false;
    StrBuf first = {0};
    for (size_t li = i, c = col; li < x->n && li < i + 32; li++, c = 0) {
        const char *s = x->code[li];
        for (; s[c]; c++) {
            char ch = s[c];
            if (ch == '(' || ch == '<' || ch == '[' || ch == '{') {
                depth++;
                if (depth == 1) continue;
            } else if (ch == ')' || ch == '>' || ch == ']' || ch == '}') {
                depth--;
                if (depth == 0) {
                    bool is_void = strcmp(sb_cstr(&first), "void") == 0 && commas == 0;
                    sb_free(&first);
                    *end_line = li;
                    *end_col = c + 1;
                    return any && !is_void ? commas + 1 : 0;
                }
            } else if (ch == ',' && depth == 1) {
                commas++;
                continue;
            }
            if (depth >= 1 && ch != ' ' && ch != '\t') {
                any = true;
                if (!commas && depth == 1) sb_putc(&first, ch);
            }
        }
    }
    sb_free(&first);
    return -1;
}

/* After a parameter list: a body (`{`, after any qualifiers and initializer list) or the end of a declaration (`;`, or
 * `= 0`). True for a body, with the 1-based line of its `}`. */
static bool body_follows(const Lexed *x, size_t li, size_t c, u32 *close_line) {
    int paren = 0;
    for (; li < x->n; li++, c = 0) {
        const char *s = x->code[li];
        for (; s[c]; c++) {
            char ch = s[c];
            if (ch == '(') paren++;
            else if (ch == ')') paren--;
            else if (!paren && (ch == ';' || ch == '=')) return false;
            else if (!paren && ch == '{') {
                int depth = 0;
                for (; li < x->n; li++, c = 0) {
                    for (s = x->code[li]; s[c]; c++) {
                        if (s[c] == '{') depth++;
                        else if (s[c] == '}' && --depth == 0) {
                            *close_line = (u32)(li + 1);
                            return true;
                        }
                    }
                }
                return false;
            }
        }
    }
    return false;
}

/* The qualifier directly before column `col` ("Owner::" or "Owner<...>::"; allocated without template arguments),
 * or NULL when the name is not qualified. */
static char *qualifier_before(const char *s, size_t col) {
    size_t e = col;
    while (e > 0 && (s[e - 1] == ' ' || s[e - 1] == '\t')) e--;
    if (e < 2 || s[e - 1] != ':' || s[e - 2] != ':') return NULL;
    e -= 2;
    while (e > 0 && (s[e - 1] == ' ' || s[e - 1] == '\t')) e--;
    if (e > 0 && s[e - 1] == '>') {
        int depth = 0;
        while (e > 0) {
            e--;
            if (s[e] == '>') depth++;
            else if (s[e] == '<' && --depth == 0) break;
        }
        while (e > 0 && (s[e - 1] == ' ' || s[e - 1] == '\t')) e--;
    }
    size_t b = e;
    while (b > 0 && is_ident_char(s[b - 1])) b--;
    return b < e ? xstrndup(s + b, e - b) : NULL;
}

/* Where the name `func` is on line i at or after column `from` as a function's name (followed by its `(`): its column
 * (a destructor's `~`), where to look on from (*next), and the position of its `(` (*paren_line, *paren_col). */
static bool find_name(const Lexed *x, size_t i, size_t from, const char *func, size_t *at, size_t *next,
                      size_t *paren_line, size_t *paren_col) {
    const char *s = x->code[i];
    bool op = strncmp(func, "operator", 8) == 0;
    bool dtor = func[0] == '~';
    const char *word = op ? "operator" : dtor ? func + 1 : func;
    for (size_t col = from; s[col]; col++) {
        if (!word_at(s, col, word)) continue;
        size_t start = col;
        if (dtor) {
            size_t b = col;
            while (b > 0 && (s[b - 1] == ' ' || s[b - 1] == '\t')) b--;
            if (b == 0 || s[b - 1] != '~') continue;
            start = b - 1;
        }
        size_t li = i, lc = col + strlen(word);
        if (op) {
            /* the operator's symbol, blanks set aside */
            const char *sym = func + 8;
            bool ok = true;
            for (const char *q = sym; *q && ok; q++) {
                if (!next_char(x, &li, &lc)) ok = false;
                else if (x->code[li][lc] != *q) ok = false;
                else lc++;
            }
            if (!ok) continue;
        }
        if (!next_char(x, &li, &lc) || x->code[li][lc] != '(') continue;
        *at = start;
        *next = col + 1;
        *paren_line = li;
        *paren_col = lc;
        return true;
    }
    return false;
}

void inline_find(const StrList *lines, const char *pdb_name, bool has_nparams, u32 nparams, InlineFind *out) {
    memset(out, 0, sizeof *out);
    char *func = NULL, *owner = NULL;
    split_name(pdb_name, &func, &owner);
    Lexed x;
    lex_lines(lines, &x);
    BodyVec bodies = {0};
    if (owner) find_bodies(&x, owner, &bodies);
    if (bodies.len) {
        out->class_open = bodies.data[0].open;
        out->class_close = bodies.data[0].close;
    }
    for (size_t i = 0; i < x.n; i++) {
        size_t from = 0, at = 0, next = 0, pl = 0, pc = 0;
        while (find_name(&x, i, from, func, &at, &next, &pl, &pc)) {
            from = next;
            const char *s = x.code[i];
            if (at > 0 && (s[at - 1] == '.' || (at > 1 && s[at - 1] == '>' && s[at - 2] == '-'))) continue;
            char *q = qualifier_before(s, at);
            bool ok = false;
            if (q) {
                ok = owner && strcmp(q, owner) == 0;
            } else if (owner) {
                /* directly in the body of its class (not a call inside a member's body) */
                i32 d = depth_at(&x, i, at);
                for (size_t b = 0; b < bodies.len && !ok; b++) {
                    ok = i + 1 >= bodies.data[b].open && i + 1 <= bodies.data[b].close && d == bodies.data[b].depth;
                }
            } else {
                ok = depth_at(&x, i, at) == 0;
            }
            free(q);
            if (!ok) continue;
            size_t el = 0, ec = 0;
            int np = count_params(&x, pl, pc, &el, &ec);
            if (np < 0 || (has_nparams && (u32)np != nparams)) continue;
            u32 close = 0;
            bool defined = body_follows(&x, el, ec, &close);
            if (!out->line || (defined && out->state != INL_DEFINED)) {
                out->state = defined ? INL_DEFINED : INL_DECLARED;
                out->line = (u32)(i + 1);
                out->close_line = defined ? close : 0;
            }
        }
        if (out->state == INL_DEFINED) break;
    }
    vec_free(&bodies);
    lexed_free(&x);
    free(func);
    free(owner);
}

static bool is_header(const char *path) {
    const char *e = path_ext(path);
    return str_ieq(e, ".h") || str_ieq(e, ".hpp") || str_ieq(e, ".hxx") || str_ieq(e, ".inl");
}

typedef struct {
    const FuncResult *f;
    const char *header; /* as the folder spells it */
} MissingInline;

static int cmp_missing(const void *a, const void *b) {
    const MissingInline *x = a, *y = b;
    int c = str_icmp(x->header, y->header);
    if (c) return c;
    if (x->f->pdb->line != y->f->pdb->line) return x->f->pdb->line < y->f->pdb->line ? -1 : 1;
    return x->f->va < y->f->va ? -1 : x->f->va > y->f->va ? 1 : 0;
}

bool view_missing_inlines(Ctx *c, const Unit *u, const UnitResult *r, FILE *out) {
    StrList files = {0};
    if (!fs_list_files(c->src_dir, &files)) return false;
    StrMap by_lower = {0};
    for (size_t i = 0; i < files.len; i++) {
        char *lower = xstrdup(files.data[i]);
        str_lower(lower);
        smap_set(&by_lower, lower, i + 1);
        free(lower);
    }
    VEC(MissingInline) items = {0};
    u32 missing = 0, in_source = 0, no_header = 0;
    for (size_t i = 0; i < r->nfuncs; i++) {
        const FuncResult *f = &r->funcs[i];
        if (f->status != ST_MISSING || !f->pdb || f->shared) continue;
        missing++;
        if (!*f->pdb->file || !is_header(f->pdb->file)) {
            in_source++;
            continue;
        }
        char *mapped = pathmap_apply(&c->paths, f->pdb->file);
        const u64 *slot = NULL;
        if (mapped) {
            char *abs = fs_abspath(mapped);
            str_lower(abs);
            slot = smap_get(&by_lower, abs);
            free(abs);
        }
        free(mapped);
        if (!slot) {
            no_header++;
            continue;
        }
        MissingInline m = {f, files.data[*slot - 1]};
        vec_push(&items, m);
    }
    if (items.len > 1) qsort(items.data, items.len, sizeof *items.data, cmp_missing);

    size_t nsrc = strlen(c->src_dir);
    u32 counts[3] = {0};
    const char *cur = NULL;
    StrList lines = {0};
    for (size_t i = 0; i < items.len; i++) {
        const MissingInline *m = &items.data[i];
        if (!cur || !str_ieq(cur, m->header)) {
            strlist_free(&lines);
            char *text = NULL;
            size_t len = 0;
            if (fs_read_text(m->header, &text, &len, NULL)) lines = str_split_lines(text, len);
            free(text);
            cur = m->header;
        }
        const PdbFunc *p = m->f->pdb;
        InlineFind fd;
        inline_find(&lines, p->name, p->has_nparams, p->nparams, &fd);
        counts[fd.state]++;
        const char *shown = str_iprefix(m->header, c->src_dir) && m->header[nsrc] == '\\' ? m->header + nsrc + 1
                                                                                          : m->header;
        fprintf(out, "MISSING  0x%08X  %s:%u..%u  %s  (", m->f->va, shown, p->line, p->end_line,
                *p->sig ? p->sig : p->name);
        if (fd.state == INL_DEFINED) {
            fprintf(out, "defined on lines %u..%u, not emitted by this unit", fd.line, fd.close_line);
        } else if (fd.state == INL_DECLARED) {
            fprintf(out, "declared on line %u, no body", fd.line);
        } else if (fd.class_open) {
            fprintf(out, "lacks it; its class is on lines %u..%u", fd.class_open, fd.class_close);
        } else {
            char *func = NULL, *owner = NULL;
            split_name(p->name, &func, &owner);
            if (owner) fprintf(out, "lacks it; no class %s in the header", owner);
            else fprintf(out, "lacks it");
            free(func);
            free(owner);
        }
        fprintf(out, ")\n");
    }
    fprintf(out,
            "missing-inlines: %s: %u MISSING function%s: %zu in headers under src\\ (%u declared, %u defined, %u "
            "lacking), %u in headers src\\ lacks, %u in source files\n",
            u->rel, missing, missing == 1 ? "" : "s", items.len, counts[INL_DECLARED], counts[INL_DEFINED],
            counts[INL_LACKS], no_header, in_source);
    strlist_free(&lines);
    vec_free(&items);
    smap_free(&by_lower);
    strlist_free(&files);
    return true;
}
