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

/* The name of the class or struct a definition defines ("class Asura_Foo : public Asura_Bar {" -> "Asura_Foo"). */
static char *class_name(const char *text) {
    static const char *const keywords[] = {"class", "struct"};
    for (const char *p = text; *p; p++) {
        if (p > text && is_ident(p[-1])) continue;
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

/* The kind of an annotation line ("// match: ..."), or -1. */
static int annot_kind(const char *s) {
    if (!str_prefix(s, "// ")) return -1;
    for (int k = 0; k < (int)COUNTOF(ANNOT_KEYWORDS); k++) {
        if (str_prefix(s + 3, ANNOT_KEYWORDS[k])) return k;
    }
    return -1;
}

/* Whether a line ends the text of the definition that an annotation of `kind` reads. */
static bool ends_definition(AnnotKind kind, const char *line) {
    switch (kind) {
    case ANNOT_MATCH: return strchr(line, '(') != NULL;
    case ANNOT_DATA: return strpbrk(line, ";={") != NULL;
    case ANNOT_VTABLE: return strpbrk(line, "{;") != NULL;
    case ANNOT_ADDR: return strchr(line, ';') != NULL;
    }
    return true;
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
        int kind = annot_kind(t);
        if (kind < 0) continue;
        const char *kw = ANNOT_KEYWORDS[kind];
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
        Annot a = {xstrdup(path), (u32)(i + 1), va, (AnnotKind)kind, false, false, NULL, NULL, 0};
        size_t j = i + 1;
        for (; j < lines.len; j++) {
            char *s = skip_space(lines.data[j]);
            if (!*s) continue;
            if (!str_prefix(s, "//") || annot_kind(s) >= 0) break;
            if (str_prefix(s, "// stop:")) a.stop = true;
            if (str_prefix(s, "// pending:")) a.pending = true;
        }
        StrBuf def = {0};
        for (size_t k = j; k < lines.len && k < j + 4; k++) {
            sb_printf(&def, "%s ", lines.data[k]);
            if (ends_definition(a.kind, lines.data[k])) break;
        }
        char *name = NULL;
        if (j < lines.len && annot_kind(skip_space(lines.data[j])) < 0) {
            const char *text = sb_cstr(&def);
            switch (a.kind) {
            case ANNOT_MATCH: name = definition_name(text); break;
            case ANNOT_DATA: name = variable_name(text); break;
            case ANNOT_VTABLE: name = class_name(text); break;
            case ANNOT_ADDR:
                name = definition_name(text);
                a.alt_name = variable_name(text);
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
            } else if (*a->def_name && !names_agree(pdb_name, a->def_name) &&
                       !(a->alt_name && names_agree(pdb_name, a->alt_name))) {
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
            if (*a->def_name && !names_agree(cls, a->def_name)) {
                vec_push(errors, xprintf("%s:%u: the annotation's class is %s, the PDB's 0x%08X is the vtable of %s",
                                         where, a->def_line, a->def_name, a->va, cls));
            }
            free(cls);
            for (size_t k = 0; k < r->ndata; k++) {
                DataResult *d = &r->data[k];
                if (d->kind != DATA_VTABLE || !d->has_target || d->va != a->va) continue;
                d->claimed = claimed;
                if (claimed && d->status != ST_MATCH) {
                    d->claim_failed = true;
                    failed++;
                }
                break;
            }
            continue;
        }
        if (a->kind == ANNOT_DATA) {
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
        free(l->data[i].alt_name);
    }
    vec_free(l);
}
