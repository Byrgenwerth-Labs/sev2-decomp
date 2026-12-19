/* The // match: annotations of a unit and of the headers its compile read (match.h, AGENTS.md "Units"). */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "match.h"
#include "sev2/fs.h"

static bool is_ident(char ch) { return isalnum((unsigned char)ch) || ch == '_'; }

static char *skip_space(char *s) {
    while (*s == ' ' || *s == '\t') s++;
    return s;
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

static bool ends_with_operator(const char *text, const char *end) {
    return end - text >= 8 && strncmp(end - 8, "operator", 8) == 0 && (end - 8 == text || !is_ident(end[-9]));
}

/* The name of the function a definition declares: the qualified name before its parameter list
 * ("Asura_Volume::Update", "Foo::operator==", "Foo::operator()", "Foo::~Foo"). NULL when there is none. */
static char *definition_name(const char *text) {
    const char *paren = strchr(text, '(');
    if (!paren) return NULL;
    const char *e = paren;
    while (e > text && (e[-1] == ' ' || e[-1] == '\t')) e--;
    const char *end, *start;
    if (ends_with_operator(text, e)) { /* operator() */
        const char *close = strchr(paren, ')');
        if (!close) return NULL;
        end = close + 1;
        start = e - 8;
    } else {
        end = e;
        const char *p = end;
        while (p > text && strchr("=+-*/%<>!&|^~[],", p[-1])) p--;
        const char *q = p;
        while (q > text && q[-1] == ' ') q--;
        if (p != end && ends_with_operator(text, q)) {
            start = q - 8; /* operator== and the like */
        } else {
            start = scan_back_name(text, end);
            const char *r = start;
            while (r > text && r[-1] == ' ') r--;
            if (r != start && ends_with_operator(text, r)) start = r - 8; /* operator <type> */
        }
    }
    start = scan_back_name(text, start);
    if (start >= end) return NULL;
    char *name = xstrndup(start, (size_t)(end - start));
    if (!*name || strcmp(name, "if") == 0 || strcmp(name, "while") == 0) {
        free(name);
        return NULL;
    }
    return name;
}

/* The name a variable definition defines: the qualified name before its initialiser, array bounds, constructor
 * arguments or the ';' ("LargeFloat", "Asura_Foo::s_pxInstance"); for a pointer to a function, the name inside
 * the parentheses ("void (__cdecl *g_pfnCallback)(int) = 0;"). NULL when there is none. */
static char *variable_name(const char *text) {
    const char *p = text;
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
            while (is_ident(*e) || *e == ':' || *e == '~') e++;
            return e > q ? xstrndup(q, (size_t)(e - q)) : NULL;
        }
    }
    while (end > text && (end[-1] == ' ' || end[-1] == '\t')) end--;
    const char *start = scan_back_name(text, end);
    if (start >= end) return NULL;
    char *name = xstrndup(start, (size_t)(end - start));
    if (!is_ident(name[0]) && name[0] != ':') {
        free(name);
        return NULL;
    }
    return name;
}

bool annot_scan(const char *path, AnnotList *out, StrList *errors) {
    u8 *data = NULL;
    size_t size = 0;
    if (!fs_read(path, &data, &size)) return false;
    StrList lines = str_split((const char *)data, '\n');
    free(data);
    for (size_t i = 0; i < lines.len; i++) {
        size_t n = strlen(lines.data[i]);
        if (n && lines.data[i][n - 1] == '\r') lines.data[i][n - 1] = 0;
    }
    for (size_t i = 0; i < lines.len; i++) {
        char *t = skip_space(lines.data[i]);
        bool is_data = str_prefix(t, "// data:");
        if (!is_data && !str_prefix(t, "// match:")) continue;
        const char *kw = is_data ? "data:" : "match:";
        char *v = skip_space(t + 3 + strlen(kw));
        char *endv = v;
        while (*endv && *endv != ' ' && *endv != '\t') endv++;
        char *tok = xstrndup(v, (size_t)(endv - v));
        u32 va = 0;
        bool ok = str_iprefix(tok, "0x") && str_parse_u32(tok, &va) && !*skip_space(endv);
        free(tok);
        if (!ok) {
            vec_push(errors, xprintf("%s:%zu: `// %s` takes one address (0x%%08X)", path, i + 1, kw));
            continue;
        }
        Annot a = {xstrdup(path), (u32)(i + 1), va, is_data, false, false, NULL, 0};
        size_t j = i + 1;
        for (; j < lines.len; j++) {
            char *s = skip_space(lines.data[j]);
            if (!*s) continue;
            if (!str_prefix(s, "//")) break;
            if (str_prefix(s, "// match:") || str_prefix(s, "// data:")) break;
            if (str_prefix(s, "// stop:")) a.stop = true;
            if (str_prefix(s, "// pending:")) a.pending = true;
        }
        StrBuf def = {0};
        for (size_t k = j; k < lines.len && k < j + 4; k++) {
            sb_printf(&def, "%s ", lines.data[k]);
            if (strchr(lines.data[k], is_data ? ';' : '(') || (is_data && strpbrk(lines.data[k], "={"))) break;
        }
        bool next_is_annot = j < lines.len && (str_prefix(skip_space(lines.data[j]), "// match:") ||
                                               str_prefix(skip_space(lines.data[j]), "// data:"));
        char *name = j < lines.len && !next_is_annot
                         ? (is_data ? variable_name(sb_cstr(&def)) : definition_name(sb_cstr(&def)))
                         : NULL;
        sb_free(&def);
        a.def_name = name ? name : xstrdup("");
        a.def_line = (u32)(j + 1);
        if (!name) {
            vec_push(errors, xprintf("%s:%zu: no %s definition follows the annotation", path, i + 1,
                                     is_data ? "variable" : "function"));
        }
        vec_push(out, a);
    }
    strlist_free(&lines);
    return true;
}

/* The PDB's "A::B::f" and a definition's "f" or "B::f" (spaces ignored) agree. */
static bool names_agree(const char *pdb, const char *def) {
    StrBuf a = {0}, b = {0};
    for (const char *p = pdb; *p; p++) {
        if (*p != ' ') sb_putc(&a, *p);
    }
    for (const char *p = def; *p; p++) {
        if (*p != ' ') sb_putc(&b, *p);
    }
    const char *x = sb_cstr(&a), *y = sb_cstr(&b);
    size_t nx = strlen(x), ny = strlen(y);
    bool yes = strcmp(x, y) == 0 || (nx > ny + 2 && strcmp(x + nx - ny, y) == 0 && x[nx - ny - 1] == ':' &&
                                     x[nx - ny - 2] == ':');
    sb_free(&a);
    sb_free(&b);
    return yes;
}

static const char *shown_path(const Ctx *c, const char *path) {
    size_t n = strlen(c->root);
    return str_iprefix(path, c->root) && (path[n] == '\\') ? path + n + 1 : path;
}

u32 annot_check(Ctx *c, const Unit *u, AnnotList *annots, UnitResult *r, StrList *errors) {
    U32Map seen = {0};
    u32 failed = 0;
    for (size_t i = 0; i < annots->len; i++) {
        Annot *a = &annots->data[i];
        const char *where = shown_path(c, a->file);
        if (a->stop && a->pending) {
            vec_push(errors, xprintf("%s:%u: 0x%08X has both `// stop:` and `// pending:`", where, a->line, a->va));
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
        if (a->data) {
            const PdbGlobal *g = pdbtab_global_at(&c->tabs, a->va);
            if (!g || g->has_func || !*g->name) {
                vec_push(errors, xprintf("%s:%u: no global of the PDB is at 0x%08X", where, a->line, a->va));
                continue;
            }
            if (*a->def_name && !names_agree(g->name, a->def_name)) {
                vec_push(errors, xprintf("%s:%u: the annotation's global is %s, the PDB's 0x%08X is %s", where,
                                         a->def_line, a->def_name, a->va, g->name));
            }
            if (str_ieq(a->file, u->path) && !global_of_module(g, u->mod->mod)) {
                i32 m = g->mod >= 0 ? g->mod : g->contrib_mod;
                const PdbModule *owner = pdbtab_module(&c->tabs, m);
                vec_push(errors, xprintf("%s:%u: the PDB places %s (0x%08X) in %s, not in %s", where, a->line,
                                         g->name, a->va, owner ? owner->object : "another module", u->mod->object));
            }
            for (size_t k = 0; k < r->ndata; k++) {
                DataResult *d = &r->data[k];
                if (d->kind != DATA_GLOBAL || !d->has_target || d->va != a->va) continue;
                d->claimed = claimed;
                if (claimed && d->status != ST_MATCH) {
                    d->claim_failed = true;
                    failed++;
                }
                break;
            }
            continue;
        }
        const PdbFunc *f = pdbtab_func_at(&c->tabs, a->va);
        if (!f || f->kind == PDB_OTHER) {
            vec_push(errors, xprintf("%s:%u: no procedure of the PDB starts at 0x%08X", where, a->line, a->va));
            continue;
        }
        if (*a->def_name && !names_agree(f->name, a->def_name)) {
            vec_push(errors, xprintf("%s:%u: the annotation's function is %s, the PDB's 0x%08X is %s", where,
                                     a->def_line, a->def_name, a->va, f->name));
        }
        if (str_ieq(a->file, u->path) && f->mod != u->mod->mod) {
            const PdbModule *owner = pdbtab_module(&c->tabs, f->mod);
            vec_push(errors, xprintf("%s:%u: the PDB places %s (0x%08X) in %s, not in %s", where, a->line, f->name,
                                     a->va, owner ? owner->object : "another module", u->mod->object));
        }
        for (size_t k = 0; k < r->nfuncs; k++) {
            FuncResult *fr = &r->funcs[k];
            if (!fr->pdb || fr->va != a->va) continue;
            fr->claimed = claimed;
            if (claimed && fr->status != ST_MATCH) {
                fr->claim_failed = true;
                failed++;
            }
            break;
        }
    }
    umap_free(&seen);
    return failed;
}

void annot_list_free(AnnotList *l) {
    for (size_t i = 0; i < l->len; i++) {
        free(l->data[i].file);
        free(l->data[i].def_name);
    }
    vec_free(l);
}
