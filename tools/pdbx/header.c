/* header: a draft of one project header (docs/pdbx.md "header"). The procedures whose first line entry is in the
 * header, grouped into definitions (the instances of a template, the copies of a static function), each on its
 * original line where the lines before it allow; the classes they belong to as the type printer writes them, with
 * their inline functions inside their bodies; and the classes, constants and static members the evidence ties to the
 * header less firmly, marked as such. A draft for a person or an agent: it does not compile as it stands. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pdbx.h"
#include "sev2/fs.h"

#define INLINE_LIST_MAX 3 /* instances listed at their definition; more are listed at the end */

static u64 num(const char *s) {
    u64 v = 0;
    if (*s && !str_parse_u64(s, &v)) v = 0;
    return v;
}

static bool ident_char(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

/* The last "::" component, ignoring those inside template arguments. */
static const char *name_last(const char *s) {
    const char *last = s;
    int angle = 0;
    for (const char *q = s; *q; q++) {
        if (*q == '<') angle++;
        else if (*q == '>') angle--;
        else if (!angle && q[0] == ':' && q[1] == ':') last = q + 2;
    }
    return last;
}

static bool op_char(char c) { return c && strchr("=!+-*/%^&|~,[]()>", c) != NULL; }

/* s without its template argument lists ("A<int>::B<char>::f<float>" is "A::B::f"), and with "?" for the type of a
 * conversion operator ("A<T>::operator T &" is "A::operator ?"): the instances of one template share it. */
static char *name_generic(const char *s) {
    StrBuf sb = {0};
    int depth = 0;
    for (const char *p = s; *p;) {
        if (!depth && str_prefix(p, "operator") && !ident_char(p[8]) && (p == s || !ident_char(p[-1]))) {
            sb_puts(&sb, "operator");
            p += 8;
            if (*p == ' ') {
                if (str_prefix(p + 1, "new") || str_prefix(p + 1, "delete")) sb_puts(&sb, p);
                else sb_puts(&sb, " ?");
                break;
            }
            if (*p == '<') {
                static const char *const tokens[] = {"<<=", "<<", "<=", "<"};
                size_t k = 0, n = 0;
                for (; k < COUNTOF(tokens); k++) {
                    n = strlen(tokens[k]);
                    if (strncmp(p, tokens[k], n) == 0 && (!p[n] || p[n] == '<' || p[n] == '(')) break;
                }
                if (k == COUNTOF(tokens)) { /* a conversion to a template: "operator<A> A<B>" */
                    sb_puts(&sb, " ?");
                    break;
                }
                sb_append(&sb, p, n);
                p += n;
                continue;
            }
            while (op_char(*p)) sb_putc(&sb, *p++);
            continue;
        }
        if (*p == '<') depth++;
        else if (*p == '>') depth -= depth > 0;
        else if (!depth) sb_putc(&sb, *p);
        p++;
    }
    return sb_detach(&sb);
}

/* ---- the evidence ------------------------------------------------------------------------------------------------ */

typedef struct {
    u32 row; /* functions.tsv */
    u32 va, line, end;
    const char *name, *cls, *type_hex;
    char *generic, *last; /* name_generic of the name and of its last component */
    bool lproc;
} Proc;

typedef struct {
    u32 line, end;
    U32Vec procs;  /* Proc indices, by address */
    u32 rep;       /* the Proc written: the first, or the instance of its group's class */
    int group;     /* -1: not a member of a class with a definition here */
    i64 member;    /* the members.tsv row it defines inside its class's body, else -1 */
    u32 nshared;   /* definitions whose first line is its line, itself included */
    bool first_on_line, at_end, done;
} Def;

typedef struct {
    u32 row; /* types.tsv */
    u32 here, all; /* the class's functions whose method this definition declares: of this header, of any file */
} Cand;

typedef VEC(Cand) CandVec;

typedef struct {
    char *generic;    /* the class name without template arguments */
    char *cls;        /* the class written: the instance with the most functions here */
    u32 ninstances;   /* classes with functions here (several: a class template) */
    u32 nhere, nall;  /* the class's functions: of this header, of any file */
    CandVec cands;    /* its complete definitions */
    i64 type;         /* the chosen one (types.tsv row), -1: none */
    U32Vec defs;      /* its definitions, in line order */
    i64 trigger;      /* the definition at which its body is written (its outermost class's, for a nested one) */
    int outer;        /* the group of the class it is nested in, -1: none */
    char *elsewhere;  /* the other headers that hold its inline functions ("" if none) */
    StrList vtables;  /* its vtables' lines */
    char *guess;      /* the evidence of a guessed class, NULL for a class with inline functions here */
    bool emitted;
} Group;

/* A global initialized at run time whose dynamic initializers have their first line here: its definition's line. */
typedef struct {
    u32 line;
    char *name;     /* the global's name ("Deg90", "A<int>::s_x") */
    char *scope;    /* the initializer's scope ("Asura_Maths::"), "" at file scope */
    u32 count, va;  /* its initializers (one per module for a static), the first one's address */
    const char *decl; /* the global's declaration (globals.tsv), NULL when no record has its name */
} Data;

typedef VEC(Proc) ProcVec;
typedef VEC(Def) DefVec;
typedef VEC(Group) GroupVec;
typedef VEC(Data) DataVec;

typedef struct {
    Tables *ts;
    const Tsv *f, *m, *t, *mem, *l;
    const char *file;
    ProcVec procs;
    U32Vec generated; /* functions.tsv rows of compiler-generated functions with their first line here */
    DataVec data;     /* the globals their dynamic initializers place, by line */
    DefVec defs;
    GroupVec groups;
    U32Map member_def; /* members.tsv row -> Def index */
    StrList msrc;      /* each module's source, lower case, by module row ("" when not known) */
    StrMap sources;    /* the same as a set */
    Writer w;
    /* the measuring pass of a class body: the first inline function it meets, and the offset of its opening line */
    bool measuring;
    i64 measured, measured_def;
} Ctx;

/* Each module's source, lower case, by module row: its S_ENVBLOCK's, else the file it read that is named like its
 * object with a C or C++ extension (a compiler that writes no S_ENVBLOCK); "" when neither. */
static StrList module_sources(Tables *ts) {
    const Tsv *m = tables_get(ts, T_MODULES), *t = tables_get(ts, T_FILES);
    StrList out = {0};
    for (size_t r = 0; r < m->nrows; r++) {
        char *low = xstrdup(tcell(m, r, "source"));
        str_lower(low);
        vec_push(&out, low);
    }
    int c_mod = tcol(t, "mod"), c_file = tcol(t, "file");
    for (size_t r = 0; r < t->nrows; r++) {
        u64 mod = num(tsv_cell(t, r, (size_t)c_mod));
        if (mod >= out.len || *out.data[mod]) continue;
        const char *file = tsv_cell(t, r, (size_t)c_file), *base = path_basename(file), *ext = path_ext(base);
        const char *obj = tcell(m, mod, "object");
        size_t stem = strlen(base) - strlen(ext);
        if (!str_ieq(ext, ".c") && !str_ieq(ext, ".cpp") && !str_ieq(ext, ".cxx") && !str_ieq(ext, ".cc")) continue;
        if (strlen(obj) - strlen(path_ext(obj)) != stem || _strnicmp(base, obj, stem) != 0) continue;
        free(out.data[mod]);
        out.data[mod] = xstrdup(file);
        str_lower(out.data[mod]);
    }
    return out;
}

static void source_set(const StrList *srcs, StrMap *set) {
    for (size_t i = 0; i < srcs->len; i++)
        if (*srcs->data[i]) smap_set(set, srcs->data[i], 1);
}

static bool c_lang(const Ctx *c, u32 frow) {
    u64 mod = num(tcell(c->f, frow, "mod"));
    return mod < c->m->nrows && strcmp(tcell(c->m, mod, "language"), "c") == 0;
}

static bool is_source(const Ctx *c, const char *file) {
    char *low = xstrdup(file);
    str_lower(low);
    bool yes = smap_get(&c->sources, low) != NULL;
    free(low);
    return yes;
}

static int cmp_data(const void *a, const void *b) {
    const Data *x = a, *y = b;
    if (x->line != y->line) return x->line < y->line ? -1 : 1;
    return strcmp(x->name, y->name);
}

static int cmp_proc(const void *a, const void *b) {
    const Proc *x = a, *y = b;
    if (x->line != y->line) return x->line < y->line ? -1 : 1;
    return x->va < y->va ? -1 : x->va > y->va;
}

/* The procedures of the file, grouped into definitions: one first line and one generic name. */
static void collect(Ctx *c) {
    int c_kind = tcol(c->f, "kind"), c_file = tcol(c->f, "file");
    for (size_t r = 0; r < c->f->nrows; r++) {
        if (!strcmp(tsv_cell(c->f, r, (size_t)c_kind), "thunk") || !str_ieq(tsv_cell(c->f, r, (size_t)c_file), c->file))
            continue;
        const char *name = tcell(c->f, r, "name");
        if (strchr(name, '`')) {
            vec_push(&c->generated, (u32)r);
            continue;
        }
        Proc *p = vec_push_zero(&c->procs);
        p->row = (u32)r;
        p->va = (u32)num(tcell(c->f, r, "va"));
        p->line = (u32)num(tcell(c->f, r, "line"));
        p->end = (u32)num(tcell(c->f, r, "end_line"));
        p->name = name;
        p->cls = tcell(c->f, r, "class");
        p->type_hex = tcell(c->f, r, "type_hex");
        p->generic = name_generic(name);
        p->last = name_generic(name_last(name));
        p->lproc = !strcmp(tcell(c->f, r, "kind"), "lproc");
    }
    qsort(c->procs.data, c->procs.len, sizeof *c->procs.data, cmp_proc);
    /* the globals of the dynamic initializers: "Scope::`dynamic initializer for 'Name''" */
    for (size_t i = 0; i < c->generated.len; i++) {
        u32 r = c->generated.data[i];
        const char *name = tcell(c->f, r, "name"), *at = strstr(name, "`dynamic initializer for '");
        size_t len = at ? strlen(at) : 0;
        if (!at || len < 29 || strcmp(at + len - 2, "''") != 0) continue;
        char *gname = xstrndup(at + 26, len - 28), *scope = xstrndup(name, (size_t)(at - name));
        u32 line = (u32)num(tcell(c->f, r, "line")), va = (u32)num(tcell(c->f, r, "va"));
        Data *d = NULL;
        for (size_t k = 0; k < c->data.len && !d; k++)
            if (!strcmp(c->data.data[k].name, gname) && !strcmp(c->data.data[k].scope, scope)) d = &c->data.data[k];
        if (d) {
            free(gname), free(scope);
            if (line < d->line) d->line = line;
            if (va < d->va) d->va = va;
            d->count++;
            continue;
        }
        d = vec_push_zero(&c->data);
        d->line = line, d->name = gname, d->scope = scope, d->count = 1, d->va = va;
    }
    if (c->data.len) {
        StrMap want = {0};
        for (size_t k = 0; k < c->data.len; k++) smap_set(&want, c->data.data[k].name, k + 1);
        const Tsv *g = tables_get(c->ts, T_GLOBALS);
        int c_name = tcol(g, "name"), c_func = tcol(g, "func_va"), c_decl = tcol(g, "decl");
        for (size_t r = 0; r < g->nrows; r++) {
            u64 *k = smap_get(&want, tsv_cell(g, r, (size_t)c_name));
            if (k && !*tsv_cell(g, r, (size_t)c_func) && !c->data.data[*k - 1].decl)
                c->data.data[*k - 1].decl = tsv_cell(g, r, (size_t)c_decl);
        }
        smap_free(&want);
        qsort(c->data.data, c->data.len, sizeof *c->data.data, cmp_data);
    }
    for (size_t i = 0; i < c->procs.len;) {
        size_t j = i;
        while (j < c->procs.len && c->procs.data[j].line == c->procs.data[i].line) j++;
        size_t first_def = c->defs.len;
        for (size_t k = i; k < j; k++) {
            const Proc *p = &c->procs.data[k];
            Def *d = NULL;
            for (size_t e = first_def; e < c->defs.len && !d; e++)
                if (!strcmp(c->procs.data[c->defs.data[e].procs.data[0]].generic, p->generic)) d = &c->defs.data[e];
            if (!d) {
                d = vec_push_zero(&c->defs);
                d->line = p->line;
                d->rep = (u32)k;
                d->group = -1;
                d->member = -1;
            }
            vec_push(&d->procs, (u32)k);
            if (p->end > d->end) d->end = p->end;
        }
        for (size_t e = first_def; e < c->defs.len; e++) {
            c->defs.data[e].nshared = (u32)(c->defs.len - first_def);
            c->defs.data[e].first_on_line = e == first_def;
        }
        i = j;
    }
}

static int cmp_str(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }

/* The keys of a map, sorted. */
static void sorted_keys(const StrMap *m, StrList *out) {
    for (size_t i = 0; i < m->cap; i++)
        if (m->slots[i].key) vec_push(out, xstrdup(m->slots[i].key));
    qsort(out->data, out->len, sizeof *out->data, cmp_str);
}

static int group_of(const Ctx *c, const char *generic) {
    for (size_t g = 0; g < c->groups.len; g++)
        if (!strcmp(c->groups.data[g].generic, generic)) return (int)g;
    return -1;
}

static Group *new_group(Ctx *c, const char *cls) {
    Group *g = vec_push_zero(&c->groups);
    g->generic = name_generic(cls);
    g->cls = xstrdup(cls);
    g->type = -1;
    g->trigger = -1;
    return g;
}

/* The classes of the definitions: one group per class (a class template's instances together), written as its
 * instance with the most functions here. */
static void make_groups(Ctx *c) {
    for (size_t di = 0; di < c->defs.len; di++) {
        Def *d = &c->defs.data[di];
        const Proc *p = &c->procs.data[d->procs.data[0]];
        if (!*p->cls) continue;
        char *generic = name_generic(p->cls);
        int g = group_of(c, generic);
        free(generic);
        if (g < 0) {
            new_group(c, p->cls);
            g = (int)c->groups.len - 1;
        }
        d->group = g;
        vec_push(&c->groups.data[g].defs, (u32)di);
    }
    for (size_t g = 0; g < c->groups.len; g++) {
        Group *gr = &c->groups.data[g];
        StrMap counts = {0};
        u64 best = 0;
        for (size_t i = 0; i < gr->defs.len; i++) {
            const Def *d = &c->defs.data[gr->defs.data[i]];
            for (size_t k = 0; k < d->procs.len; k++) {
                const char *cls = c->procs.data[d->procs.data[k]].cls;
                bool added;
                u64 *n = smap_put(&counts, cls, &added);
                if (added) gr->ninstances++;
                if (++*n > best) {
                    best = *n;
                    free(gr->cls);
                    gr->cls = xstrdup(cls);
                }
            }
        }
        smap_free(&counts);
        /* the written instance of each definition */
        for (size_t i = 0; i < gr->defs.len; i++) {
            Def *d = &c->defs.data[gr->defs.data[i]];
            for (size_t k = 0; k < d->procs.len; k++)
                if (!strcmp(c->procs.data[d->procs.data[k]].cls, gr->cls)) {
                    d->rep = d->procs.data[k];
                    break;
                }
        }
    }
}

/* The modules whose source has the header's base name ("asura_foo.h" and "asura_foo.cpp"), those in the header's
 * folder when there are any. */
static void same_name_modules(Ctx *c, U32Vec *mods) {
    const char *base = path_basename(c->file);
    size_t nbase = strcspn(base, ".");
    char *dir = path_dirname(c->file);
    U32Vec any = {0};
    for (size_t r = 0; r < c->m->nrows && r < c->msrc.len; r++) {
        const char *src = c->msrc.data[r];
        if (!*src) continue;
        const char *sb = path_basename(src);
        if (strcspn(sb, ".") != nbase || _strnicmp(sb, base, nbase) != 0 || str_ieq(src, c->file)) continue;
        vec_push(&any, (u32)r);
        char *sdir = path_dirname(src);
        if (str_ieq(sdir, dir)) vec_push(mods, (u32)r);
        free(sdir);
    }
    if (!mods->len)
        for (size_t i = 0; i < any.len; i++) vec_push(mods, any.data[i]);
    vec_free(&any);
    free(dir);
}

/* A class's functions and the method rows of a definition: how many of them it declares. */
static u32 declared(const Ctx *c, u32 type_row, const U32Vec *frows) {
    const char *ti = tcell(c->t, type_row, "ti_hex");
    u32 first, n, hits = 0;
    group_rows(c->mem, tcol(c->mem, "owner_ti_hex"), ti, &first, &n);
    StrMap keys = {0};
    for (u32 i = first; i < first + n; i++) {
        const char *kind = tcell(c->mem, i, "kind");
        if (strcmp(kind, "method") && strcmp(kind, "onemethod")) continue;
        char *g = name_generic(tcell(c->mem, i, "name"));
        char *key = xprintf("%s\t%s", tcell(c->mem, i, "type_hex"), g);
        smap_set(&keys, key, 1);
        free(key), free(g);
    }
    for (size_t k = 0; k < frows->len; k++) {
        char *g = name_generic(name_last(tcell(c->f, frows->data[k], "name")));
        char *key = xprintf("%s\t%s", tcell(c->f, frows->data[k], "type_hex"), g);
        if (smap_get(&keys, key)) hits++;
        free(key), free(g);
    }
    smap_free(&keys);
    return hits;
}

/* The classes: their complete definitions (the one that declares the most of the class's functions here, then of
 * any file, then the one merged last), the headers that hold their other inline functions, the guessed ones. */
static void resolve_classes(Ctx *c) {
    /* guesses from the .cpp of the same name: the classes of its out-of-line functions */
    U32Vec mods = {0};
    same_name_modules(c, &mods);
    StrMap guessed = {0}; /* class -> functions in the .cpp */
    StrMap guess_src = {0};
    for (size_t i = 0; i < mods.len; i++) {
        const char *mod = tcell(c->m, mods.data[i], "mod"), *src = c->msrc.data[mods.data[i]];
        U32Vec rows = {0};
        rows_where(c->f, tcol(c->f, "mod"), mod, &rows);
        for (size_t k = 0; k < rows.len; k++) {
            const char *cls = tcell(c->f, rows.data[k], "class");
            if (!*cls || !str_ieq(tcell(c->f, rows.data[k], "file"), src)) continue;
            char *g = name_generic(cls);
            bool have = group_of(c, g) >= 0;
            free(g);
            if (have) continue;
            bool added;
            u64 *n = smap_put(&guessed, cls, &added);
            if (added) smap_set(&guess_src, cls, (u64)(uintptr_t)path_basename(src));
            ++*n;
        }
        vec_free(&rows);
    }
    vec_free(&mods);
    size_t first_guess = c->groups.len;
    StrList names = {0};
    sorted_keys(&guessed, &names);
    for (size_t i = 0; i < names.len; i++) {
        const char *cls = names.data[i];
        Group *g = new_group(c, cls);
        g->guess = xprintf("its out-of-line functions are in %s (%llu)",
                           (const char *)(uintptr_t)*smap_get(&guess_src, cls),
                           (unsigned long long)*smap_get(&guessed, cls));
    }
    strlist_free(&names);
    smap_free(&guessed);
    smap_free(&guess_src);

    /* the complete definitions of every class, and a type named after the header */
    const char *base = path_basename(c->file);
    size_t nbase = strcspn(base, ".");
    StrMap want = {0};
    for (size_t g = 0; g < c->groups.len; g++) smap_set(&want, c->groups.data[g].cls, g + 1);
    int c_name = tcol(c->t, "name"), c_kind = tcol(c->t, "kind"), c_fwd = tcol(c->t, "fwdref");
    for (size_t r = 0; r < c->t->nrows; r++) {
        if (strcmp(tsv_cell(c->t, r, (size_t)c_fwd), "0") || !is_udt_kind(tsv_cell(c->t, r, (size_t)c_kind))) continue;
        const char *name = tsv_cell(c->t, r, (size_t)c_name);
        u64 *g = smap_get(&want, name);
        if (!g && strlen(name) == nbase && _strnicmp(name, base, nbase) == 0) {
            Group *ng = new_group(c, name);
            ng->guess = xstrdup("named after this header");
            smap_set(&want, name, c->groups.len);
            g = smap_get(&want, name);
        }
        if (!g) continue;
        Cand cand = {(u32)r, 0, 0};
        vec_push(&c->groups.data[*g - 1].cands, cand);
    }
    smap_free(&want);

    /* every function of those classes */
    StrMap index = {0};
    for (size_t g = 0; g < c->groups.len; g++) smap_set(&index, c->groups.data[g].cls, g + 1);
    U32Vec *all = xcalloc(c->groups.len + 1, sizeof *all);
    U32Vec *here = xcalloc(c->groups.len + 1, sizeof *here);
    StrMap *other = xcalloc(c->groups.len + 1, sizeof *other);
    int c_cls = tcol(c->f, "class"), c_file = tcol(c->f, "file"), c_fkind = tcol(c->f, "kind");
    for (size_t r = 0; r < c->f->nrows; r++) {
        const char *cls = tsv_cell(c->f, r, (size_t)c_cls);
        if (!*cls || !strcmp(tsv_cell(c->f, r, (size_t)c_fkind), "thunk")) continue;
        u64 *g = smap_get(&index, cls);
        if (!g) continue;
        const char *file = tsv_cell(c->f, r, (size_t)c_file);
        vec_push(&all[*g - 1], (u32)r);
        if (str_ieq(file, c->file)) vec_push(&here[*g - 1], (u32)r);
        else if (*file && !is_source(c, file) && !strchr(tcell(c->f, r, "name"), '`')) {
            bool added;
            ++*smap_put(&other[*g - 1], path_basename(file), &added);
        }
    }
    smap_free(&index);
    for (size_t g = 0; g < c->groups.len; g++) {
        Group *gr = &c->groups.data[g];
        gr->nhere = (u32)here[g].len;
        gr->nall = (u32)all[g].len;
        StrBuf sb = {0};
        StrList files = {0};
        sorted_keys(&other[g], &files);
        for (size_t i = 0; i < files.len; i++)
            sb_printf(&sb, "%s%s (%llu)", sb.len ? ", " : "", files.data[i],
                      (unsigned long long)*smap_get(&other[g], files.data[i]));
        strlist_free(&files);
        gr->elsewhere = sb_detach(&sb);
        i64 best = -1;
        for (size_t k = 0; k < gr->cands.len; k++) {
            Cand *cd = &gr->cands.data[k];
            cd->here = declared(c, cd->row, &here[g]);
            cd->all = declared(c, cd->row, &all[g]);
            if (best < 0 || cd->here > gr->cands.data[best].here ||
                (cd->here == gr->cands.data[best].here && cd->all >= gr->cands.data[best].all))
                best = (i64)k;
        }
        if (best >= 0) gr->type = gr->cands.data[best].row;
        vec_free(&all[g]), vec_free(&here[g]), smap_free(&other[g]);
    }
    free(all), free(here), free(other);
    /* a guessed class whose inline functions are in another header is defined there */
    size_t keep = first_guess;
    for (size_t g = first_guess; g < c->groups.len; g++) {
        Group *gr = &c->groups.data[g];
        if (*gr->elsewhere || gr->type < 0) {
            free(gr->generic), free(gr->cls), free(gr->elsewhere), free(gr->guess), vec_free(&gr->cands);
            vec_free(&gr->defs);
            continue;
        }
        c->groups.data[keep++] = *gr;
    }
    c->groups.len = keep;

    /* their vtables: every vtable annotated (secondary ones preceded by their base comment) */
    StrMap by_class = {0};
    for (size_t g = 0; g < c->groups.len; g++) smap_set(&by_class, c->groups.data[g].cls, g + 1);
    const Tsv *v = tables_get(c->ts, T_VTABLES);
    int c_vclass = tcol(v, "class"), c_slot = tcol(v, "slot");
    for (size_t r = 0; r < v->nrows; r++) {
        if (strcmp(tsv_cell(v, r, (size_t)c_slot), "0")) continue;
        u64 *g = smap_get(&by_class, tsv_cell(v, r, (size_t)c_vclass));
        if (!g) continue;
        const char *for_class = tcell(v, r, "for_class");
        if (*for_class) vec_push(&c->groups.data[*g - 1].vtables, xprintf("// pdbx: vtable for %s", for_class));
        vec_push(&c->groups.data[*g - 1].vtables, xprintf("// vtable: %s", tcell(v, r, "va")));
    }
    smap_free(&by_class);

    /* the definitions written in their class's body: those whose method the written definition declares, the
     * longest run of them whose lines grow in the order the class declares them (the others are written after it) */
    for (size_t g = 0; g < c->groups.len; g++) {
        Group *gr = &c->groups.data[g];
        if (gr->type < 0) continue;
        U32Vec rows = {0}, defs = {0}, members = {0};
        udt_rows(c->ts, (u32)gr->type, true, &rows);
        for (size_t r = 0; r < rows.len; r++) {
            u32 i = rows.data[r];
            const char *kind = tcell(c->mem, i, "kind");
            if ((strcmp(kind, "method") && strcmp(kind, "onemethod")) || strstr(tcell(c->mem, i, "attr"), "pure"))
                continue;
            char *mname = name_generic(tcell(c->mem, i, "name"));
            for (size_t k = 0; k < gr->defs.len; k++) {
                Def *d = &c->defs.data[gr->defs.data[k]];
                const Proc *p = &c->procs.data[d->rep];
                if (d->member >= 0 || strcmp(p->cls, gr->cls) || strcmp(p->type_hex, tcell(c->mem, i, "type_hex")) ||
                    strcmp(p->last, mname))
                    continue;
                d->member = i; /* taken; kept below when in the run */
                vec_push(&defs, gr->defs.data[k]);
                vec_push(&members, i);
                break;
            }
            free(mname);
        }
        /* the longest run of non-decreasing lines (quadratic: a class has a few hundred functions at most) */
        size_t n = defs.len, best = 0;
        u32 *len = xcalloc(n + 1, sizeof *len), *prev = xcalloc(n + 1, sizeof *prev);
        for (size_t i = 0; i < n; i++) {
            len[i] = 1, prev[i] = UINT32_MAX;
            for (size_t j = 0; j < i; j++)
                if (c->defs.data[defs.data[j]].line <= c->defs.data[defs.data[i]].line && len[j] + 1 > len[i])
                    len[i] = len[j] + 1, prev[i] = (u32)j;
            if (len[i] > len[best]) best = i;
        }
        for (size_t i = 0; i < n; i++) c->defs.data[defs.data[i]].member = -1;
        for (u32 i = n ? (u32)best : UINT32_MAX; i != UINT32_MAX; i = prev[i]) {
            c->defs.data[defs.data[i]].member = members.data[i];
            umap_set(&c->member_def, members.data[i], defs.data[i]);
        }
        free(len), free(prev);
        vec_free(&rows), vec_free(&defs), vec_free(&members);
    }

    /* nested classes are written in their outer class; a class at its first function written in its body (or a
     * nested class's), else at its first function */
    for (size_t g = 0; g < c->groups.len; g++) {
        Group *gr = &c->groups.data[g];
        gr->outer = -1;
        const char *last = name_last(gr->cls);
        if (last == gr->cls) continue;
        char *outer = xstrndup(gr->cls, (size_t)(last - gr->cls - 2));
        for (size_t k = 0; k < c->groups.len; k++)
            if (k != g && !strcmp(c->groups.data[k].cls, outer) && c->groups.data[k].type >= 0 &&
                !c->groups.data[k].guess)
                gr->outer = (int)k;
        free(outer);
    }
    for (int pass = 0; pass < 2; pass++)
        for (size_t di = 0; di < c->defs.len; di++) {
            const Def *d = &c->defs.data[di];
            if (d->group < 0 || (!pass && d->member < 0)) continue;
            int t = d->group;
            for (int hops = 0; c->groups.data[t].outer >= 0 && hops < 16; hops++) t = c->groups.data[t].outer;
            if (c->groups.data[t].trigger < 0) c->groups.data[t].trigger = (i64)di;
        }
}

/* ---- writing ---------------------------------------------------------------------------------------------------- */

static bool is_method(const Proc *p) { return *p->cls != 0; }

/* The comment lines before a definition; listed: its instances one per line. */
static u32 preamble_lines(const Ctx *c, const Def *d, bool listed) {
    u32 n = d->nshared > 1 && d->first_on_line;
    if (d->procs.len == 1) return n + 1 + is_method(&c->procs.data[d->rep]);
    return n + 1 + (listed ? (u32)d->procs.len : 0);
}

/* The instances are listed at the definition when they are few and fit before its line, else at the end. */
static bool list_here(const Ctx *c, const Def *d, const Writer *w) {
    return d->procs.len > 1 && d->procs.len <= INLINE_LIST_MAX &&
           w->line + preamble_lines(c, d, true) + (d->end > d->line) <= d->line;
}

static bool all_lproc(const Ctx *c, const Def *d) {
    for (size_t k = 0; k < d->procs.len; k++)
        if (!c->procs.data[d->procs.data[k]].lproc) return false;
    return true;
}

static void write_preamble(Ctx *c, Writer *w, Def *d, int in, bool listed) {
    if (d->nshared > 1 && d->first_on_line)
        put_line(w, "%*s// pdbx: %u definitions start on line %u (a macro, or several on one line)", in, "", d->nshared,
                 d->line);
    const Proc *p = &c->procs.data[d->rep];
    if (d->procs.len == 1) {
        put_line(w, "%*s// match: 0x%08X", in, "", p->va);
        if (is_method(p)) put_line(w, "%*s// %s", in, "", p->name);
        return;
    }
    const char *what = all_lproc(c, d) ? "copies of one static function, one per module"
                                       : "instances of one template definition";
    if (!listed) {
        put_line(w, "%*s// pdbx: %zu %s, listed at the end; written: 0x%08X", in, "", d->procs.len, what, p->va);
        d->at_end = true;
        return;
    }
    put_line(w, "%*s// pdbx: %zu %s (an annotation takes one address); written: 0x%08X", in, "", d->procs.len, what,
             p->va);
    for (size_t k = 0; k < d->procs.len; k++) {
        const Proc *q = &c->procs.data[d->procs.data[k]];
        put_line(w, "%*s//   0x%08X  %s  (%s)", in, "", q->va, q->name, tcell(c->f, q->row, "object"));
    }
}

/* The locals of a function written on one line: "int i; float f; " */
static void one_line_locals(Ctx *c, u32 frow, StrBuf *sb) {
    u32 first, n;
    group_rows(c->l, tcol(c->l, "func_va"), tcell(c->f, frow, "va"), &first, &n);
    for (u32 i = first; i < first + n; i++) {
        const char *kind = tcell(c->l, i, "kind");
        if (!strcmp(tcell(c->l, i, "param"), "1") || !*tcell(c->l, i, "name")) continue;
        if (strcmp(kind, "bprel") && strcmp(kind, "regrel") && strcmp(kind, "register") && strcmp(kind, "ldata") &&
            strcmp(kind, "constant") && strcmp(kind, "udt"))
            continue;
        sb_printf(sb, "%s; ", tcell(c->l, i, "decl"));
    }
}

/* A definition at its line (or the first free one after it, with a note): its preamble, its signature, its body. */
static void write_def(Ctx *c, Writer *w, u32 di, int depth) {
    Def *d = &c->defs.data[di];
    const Proc *p = &c->procs.data[d->rep];
    int in = 4 * depth;
    bool multi = d->end > d->line, in_class = d->member >= 0 && depth > 0, listed = list_here(c, d, w);
    u32 need = preamble_lines(c, d, listed) + multi;
    bool late = w->line + need > d->line;
    if (!late) pad_to(w, d->line - need);
    write_preamble(c, w, d, in, listed);
    StrBuf sig = {0};
    const char *vtoff = "";
    if (in_class) {
        const char *attr = tcell(c->mem, (size_t)d->member, "attr");
        if (strstr(attr, "virtual")) sb_puts(&sig, "virtual ");
        if (strstr(attr, "static")) sb_puts(&sig, "static ");
        vtoff = tcell(c->mem, (size_t)d->member, "vtoff");
    }
    char *s = draft_signature(c->ts, p->row, c_lang(c, p->row), in_class);
    sb_puts(&sig, s);
    free(s);
    StrBuf note = {0};
    if (*vtoff) sb_printf(&note, "vtable +0x%02llX", (unsigned long long)num(vtoff));
    if (late) sb_printf(&note, "%spdbx: line %u", note.len ? ", " : "", d->line);
    if (!multi) {
        StrBuf locals = {0};
        one_line_locals(c, p->row, &locals);
        put_line(w, "%*s%s { %s}%s%s", in, "", sb_cstr(&sig), sb_cstr(&locals), note.len ? "  // " : "",
                 sb_cstr(&note));
        sb_free(&locals);
    } else {
        put_line(w, "%*s%s%s%s", in, "", sb_cstr(&sig), note.len ? "  // " : "", sb_cstr(&note));
        size_t from = w->out.len;
        draft_body(c->ts, w, p->row);
        if (in) { /* indent the body's lines */
            StrBuf body = {0};
            const char *q = w->out.data + from, *end = w->out.data + w->out.len;
            while (q < end) {
                const char *nl = memchr(q, '\n', (size_t)(end - q));
                size_t len = nl ? (size_t)(nl - q) : (size_t)(end - q);
                if (len) sb_printf(&body, "%*s", in, "");
                sb_append(&body, q, len);
                if (nl) sb_putc(&body, '\n');
                q += len + (nl != NULL);
            }
            w->out.len = from;
            sb_append(&w->out, body.data ? body.data : "", body.len);
            sb_free(&body);
        }
    }
    sb_free(&sig);
    sb_free(&note);
    d->done = true;
}

static void write_group(Ctx *c, Writer *w, int g, int depth);

/* A global with dynamic initializers here: its declaration on the initializers' line, the evidence after it. */
static void write_data(Writer *w, const Data *d) {
    bool late = w->line > d->line;
    if (!late) pad_to(w, d->line);
    StrBuf note = {0};
    if (d->count > 1)
        sb_printf(&note, "dynamic initializers in %u modules (a copy in each), the first 0x%08X", d->count, d->va);
    else sb_printf(&note, "a dynamic initializer, 0x%08X", d->va);
    if (*d->scope) sb_printf(&note, "; in %.*s", (int)strlen(d->scope) - 2, d->scope);
    if (late) sb_printf(&note, "; line %u", d->line);
    put_line(w, "%s;  // pdbx: %s", d->decl, sb_cstr(&note));
    sb_free(&note);
}

/* The type printer's hook: a method with an inline function here is written with its body, a nested enum in full,
 * a nested class of this header with its own body. */
static bool body_hook(void *ctx, Writer *w, u32 member_row, int depth) {
    Ctx *c = ctx;
    const char *kind = tcell(c->mem, member_row, "kind");
    if (!strcmp(kind, "nested")) {
        char *name = xprintf("%s::%s", tcell(c->mem, member_row, "owner"), tcell(c->mem, member_row, "name"));
        i64 tr = type_row(c->t, tcell(c->mem, member_row, "type_hex"));
        if (tr >= 0 && !strcmp(tcell(c->t, (size_t)tr, "fwdref"), "1"))
            tr = type_row(c->t, tcell(c->t, (size_t)tr, "complete_hex"));
        if (tr >= 0 && !strcmp(tcell(c->t, (size_t)tr, "kind"), "enum") &&
            !strcmp(tcell(c->t, (size_t)tr, "name"), name)) {
            free(name);
            UdtOptions opt = {NULL, NULL, true, true, true};
            udt_write(c->ts, (u32)tr, w, depth, &opt);
            return true;
        }
        int g = -1;
        for (size_t k = 0; k < c->groups.len && g < 0; k++)
            if (!strcmp(c->groups.data[k].cls, name) && !c->groups.data[k].emitted && c->groups.data[k].type >= 0 &&
                !c->groups.data[k].guess)
                g = (int)k;
        free(name);
        if (g < 0) return false;
        write_group(c, w, g, depth);
        return true;
    }
    u64 *di = umap_get(&c->member_def, member_row);
    if (!di || c->defs.data[*di].done) return false;
    if (c->measuring) {
        if (c->measured_def < 0) {
            const Def *d = &c->defs.data[*di];
            c->measured_def = (i64)*di;
            c->measured =
                (i64)(w->line - 1 + preamble_lines(c, d, d->procs.len <= INLINE_LIST_MAX) + (d->end > d->line));
        }
        return false;
    }
    write_def(c, w, (u32)*di, depth);
    return true;
}

static void group_head(Ctx *c, Writer *w, const Group *gr, int in) {
    const Tsv *t = c->t;
    if (gr->guess) put_line(w, "%*s// guess: %s: %s", in, "", gr->cls, gr->guess);
    if (gr->ninstances > 1)
        put_line(w, "%*s// pdbx: a class template: %u instances have functions here; written: %s, with the most", in,
                 "", gr->ninstances, gr->cls);
    if (*gr->elsewhere) put_line(w, "%*s// pdbx: %s also has inline functions in %s", in, "", gr->cls, gr->elsewhere);
    if (gr->cands.len > 1) {
        /* the definition that declares the most of the class's functions here, then of all its functions */
        put_line(w, "%*s// pdbx: %zu complete definitions; of the class's %u functions here and %u in all, each "
                    "declares:",
                 in, "", gr->cands.len, gr->nhere, gr->nall);
        for (size_t k = 0; k < gr->cands.len; k++) {
            const Cand *cd = &gr->cands.data[k];
            put_line(w, "%*s//   %s  %s bytes  %u here, %u in all%s", in, "", tcell(t, cd->row, "ti_hex"),
                     tcell(t, cd->row, "size"), cd->here, cd->all, (i64)cd->row == gr->type ? "  (written)" : "");
        }
    }
    for (size_t k = 0; k < gr->vtables.len; k++) put_line(w, "%*s%s", in, "", gr->vtables.data[k]);
}

/* A class: placed so that the first inline function its body meets (its nested classes' included) lands on its line,
 * else so that it ends before its first function; written with its inline functions and nested classes in its body.
 * While measuring (an outer class's pass) it is only written. */
static void write_group(Ctx *c, Writer *w, int g, int depth) {
    Group *gr = &c->groups.data[g];
    int in = 4 * depth;
    UdtOptions opt = {body_hook, c, true, depth > 0, true}; /* compiler-generated methods are no source */
    if (!c->measuring) {
        Writer m = {{0}, 1};
        c->measuring = true;
        c->measured = c->measured_def = -1;
        group_head(c, &m, gr, in);
        udt_write(c->ts, (u32)gr->type, &m, depth, &opt);
        c->measuring = false;
        sb_free(&m.out);
        i64 start = (i64)w->line;
        if (c->measured_def >= 0) {
            start = (i64)c->defs.data[c->measured_def].line - c->measured;
        } else if (gr->trigger >= 0) {
            const Def *d = &c->defs.data[gr->trigger];
            start = (i64)d->line - (i64)preamble_lines(c, d, d->procs.len <= INLINE_LIST_MAX) - (d->end > d->line) -
                    (i64)(m.line - 1) - 1;
        }
        if (start > (i64)w->line) pad_to(w, (u32)start);
        gr->emitted = true;
    }
    group_head(c, w, gr, in);
    udt_write(c->ts, (u32)gr->type, w, depth, &opt);
}

static void write_end(Ctx *c, Writer *w, u32 nmods) {
    put_line(w, "");
    put_line(w, "// pdbx: %s", c->file);
    put_line(w, "// pdbx: %zu inline functions in %zu definitions; modules that read it: %u", c->procs.len, c->defs.len,
             nmods);
    put_line(w, "// pdbx: a class's inline functions are written in its body, in the order of its field list");
    put_line(w, "// (overloads in declaration order), each on its line where the lines before it allow, else with");
    put_line(w, "// its line in a comment; the PDB does not tell a body written in the class from an inline");
    put_line(w, "// definition after it. Member templates, free functions and the functions of classes without a");
    put_line(w, "// complete type are written at their lines, qualified. A template's definition is written as one");
    put_line(w, "// of its instances.");
    bool any = false;
    for (size_t di = 0; di < c->defs.len; di++) {
        const Def *d = &c->defs.data[di];
        if (!d->at_end) continue;
        if (!any) put_line(w, "// pdbx: instances and copies (an annotation takes one address):");
        any = true;
        const Proc *p = &c->procs.data[d->rep];
        put_line(w, "//   line %u  %s: %zu", d->line, p->generic, d->procs.len);
        for (size_t k = 0; k < d->procs.len; k++) {
            const Proc *q = &c->procs.data[d->procs.data[k]];
            put_line(w, "//     0x%08X  %s  (%s)", q->va, q->name, tcell(c->f, q->row, "object"));
        }
    }
    any = false;
    for (size_t g = 0; g < c->groups.len; g++) {
        const Group *gr = &c->groups.data[g];
        if (gr->type >= 0) continue;
        if (!any) put_line(w, "// pdbx: classes with inline functions here and no complete definition in the types:");
        any = true;
        put_line(w, "//   %s", gr->cls);
    }
    any = false;
    for (size_t i = 0; i < c->generated.len; i++) {
        u32 r = c->generated.data[i];
        const char *name = tcell(c->f, r, "name");
        bool placed = false;
        for (size_t k = 0; k < c->data.len && !placed; k++) {
            const Data *d = &c->data.data[k];
            const char *at = strstr(name, "`dynamic initializer for '");
            size_t n = strlen(d->name);
            placed = d->decl && at && !strncmp(at + 26, d->name, n) && !strcmp(at + 26 + n, "''");
        }
        if (placed) continue;
        if (!any) put_line(w, "// pdbx: compiler-generated functions whose first line is here:");
        any = true;
        put_line(w, "//   %s  %s  line %s  (%s)", tcell(c->f, r, "va"), name, tcell(c->f, r, "line"),
                 tcell(c->f, r, "object"));
    }
}

/* Static data members of the header's class templates: their definitions belong with the template. */
static void write_template_statics(Ctx *c, Writer *w) {
    const Tsv *g = tables_get(c->ts, T_GLOBALS);
    int c_name = tcol(g, "name"), c_func = tcol(g, "func_va");
    StrMap seen = {0};
    bool any = false;
    for (size_t r = 0; r < g->nrows; r++) {
        const char *name = tsv_cell(g, r, (size_t)c_name);
        if (!strstr(name, ">::") || *tsv_cell(g, r, (size_t)c_func) || strstr(name, "$initializer$")) continue;
        char *generic = name_generic(name);
        char *colon = (char *)name_last(generic);
        if (colon > generic + 2) colon[-2] = 0;
        int gi = colon > generic + 2 ? group_of(c, generic) : -1;
        free(generic);
        if (gi < 0 || c->groups.data[gi].ninstances < 1 || !strchr(c->groups.data[gi].cls, '<')) continue;
        bool added;
        smap_put(&seen, name, &added);
        if (!added) continue;
        if (!any) put_line(w, "// pdbx: static data members of this header's class templates (defined with them):");
        any = true;
        put_line(w, "//   %s  %s", tcell(g, r, "va"), tcell(g, r, "decl"));
    }
    smap_free(&seen);
}

/* The modules' files: a file index per name, each module's files, the modules that read each file. */
typedef struct {
    StrMap ids;     /* lower-case name -> id + 1 */
    StrList names;  /* by id */
    U32Vec *files;  /* per module: file ids */
    u32 *readers;   /* per id: modules that read it */
    size_t nmods;
} FileIndex;

static void file_index(Tables *ts, FileIndex *fi) {
    const Tsv *t = tables_get(ts, T_FILES), *m = tables_get(ts, T_MODULES);
    memset(fi, 0, sizeof *fi);
    fi->nmods = m->nrows;
    fi->files = xcalloc(m->nrows + 1, sizeof *fi->files);
    int c_mod = tcol(t, "mod"), c_file = tcol(t, "file");
    U32Vec readers = {0};
    for (size_t r = 0; r < t->nrows; r++) {
        u64 mod = num(tsv_cell(t, r, (size_t)c_mod));
        char *low = xstrdup(tsv_cell(t, r, (size_t)c_file));
        str_lower(low);
        bool added;
        u64 *id = smap_put(&fi->ids, low, &added);
        if (added) {
            *id = fi->names.len + 1;
            vec_push(&fi->names, low);
            vec_push(&readers, 0);
        } else {
            free(low);
        }
        if (mod < m->nrows) {
            vec_push(&fi->files[mod], (u32)(*id - 1));
            readers.data[*id - 1]++;
        }
    }
    fi->readers = readers.data;
}

static void file_index_free(FileIndex *fi) {
    for (size_t i = 0; i < fi->nmods; i++) vec_free(&fi->files[i]);
    free(fi->files);
    free(fi->readers);
    strlist_free(&fi->names);
    smap_free(&fi->ids);
}

static i64 file_id(const FileIndex *fi, const char *file) {
    char *low = xstrdup(file);
    str_lower(low);
    u64 *id = smap_get(&fi->ids, low);
    free(low);
    return id ? (i64)*id - 1 : -1;
}

/* Constants a header defines have a copy in each module that uses them: a module-scope static in several modules,
 * all of which read the header, with no header read by fewer of them than this one. */
static void write_constants(Ctx *c, Writer *w, const FileIndex *fi, i64 self, const u8 *reads) {
    const Tsv *g = tables_get(c->ts, T_GLOBALS);
    int c_name = tcol(g, "name"), c_kind = tcol(g, "kind"), c_func = tcol(g, "func_va"), c_mod = tcol(g, "mod");
    StrMap names = {0}; /* name -> index into mods */
    VEC(U32Vec) mods = {0};
    U32Vec decl_row = {0};
    for (size_t r = 0; r < g->nrows; r++) {
        const char *name = tsv_cell(g, r, (size_t)c_name);
        if (!*name || strcmp(tsv_cell(g, r, (size_t)c_kind), "ldata") || *tsv_cell(g, r, (size_t)c_func) ||
            strstr(name, "$initializer$"))
            continue;
        bool added;
        u64 *k = smap_put(&names, name, &added);
        if (added) {
            *k = mods.len;
            vec_push_zero(&mods);
            vec_push(&decl_row, (u32)r);
        }
        U32Vec *ms = &mods.data[*k];
        u32 mod = (u32)num(tsv_cell(g, r, (size_t)c_mod));
        if (!ms->len || ms->data[ms->len - 1] != mod) vec_push(ms, mod);
    }
    u32 *count = xcalloc(fi->names.len + 1, sizeof *count);
    bool any = false;
    for (size_t k = 0; k < mods.len; k++) {
        U32Vec *ms = &mods.data[k];
        bool all = ms->len >= 2;
        const char *name = tcell(g, decl_row.data[k], "name");
        for (size_t i = 0; all && i < c->data.len; i++) /* placed on its dynamic initializers' line */
            all = !(c->data.data[i].decl && !strcmp(c->data.data[i].name, name));
        for (size_t i = 0; all && i < ms->len; i++) all = ms->data[i] < fi->nmods && reads[ms->data[i]];
        if (!all) continue;
        /* the files every one of them read; those read by the fewest modules */
        memset(count, 0, fi->names.len * sizeof *count);
        for (size_t i = 0; i < ms->len; i++) {
            const U32Vec *fl = &fi->files[ms->data[i]];
            for (size_t j = 0; j < fl->len; j++) count[fl->data[j]]++;
        }
        u32 least = UINT32_MAX;
        for (size_t id = 0; id < fi->names.len; id++)
            if (count[id] == ms->len && !is_source(c, fi->names.data[id]) && !str_isuffix(fi->names.data[id], ".pch") &&
                fi->readers[id] < least)
                least = fi->readers[id];
        if ((u32)fi->readers[self] != least) continue;
        StrBuf also = {0};
        for (size_t id = 0; id < fi->names.len; id++)
            if ((i64)id != self && count[id] == ms->len && fi->readers[id] == least &&
                !is_source(c, fi->names.data[id]))
                sb_printf(&also, "%s%s", also.len ? ", " : "; also ", path_basename(fi->names.data[id]));
        if (!any) {
            put_line(w, "// guess: constants of this header: each a static of several modules, all of which read it,");
            put_line(w, "// and no header read by fewer of them:");
        }
        any = true;
        put_line(w, "//   %s;  // %zu modules%s", tcell(g, decl_row.data[k], "decl"), ms->len, sb_cstr(&also));
        sb_free(&also);
    }
    free(count);
    for (size_t k = 0; k < mods.len; k++) vec_free(&mods.data[k]);
    vec_free(&mods);
    vec_free(&decl_row);
    smap_free(&names);
}

void header_draft(Tables *ts, const char *file, StrBuf *out) {
    Ctx c;
    memset(&c, 0, sizeof c);
    c.ts = ts;
    c.f = tables_get(ts, T_FUNCTIONS);
    c.m = tables_get(ts, T_MODULES);
    c.t = tables_get(ts, T_TYPES);
    c.mem = tables_get(ts, T_MEMBERS);
    c.l = tables_get(ts, T_LOCALS);
    c.file = file;
    c.w.line = 1;
    c.msrc = module_sources(ts);
    source_set(&c.msrc, &c.sources);
    collect(&c);
    make_groups(&c);
    resolve_classes(&c);

    /* the modules that read the header; #pragma once where their command lines define ASURA_USE_PRAGMA_ONCE */
    FileIndex fi;
    file_index(ts, &fi);
    i64 self = file_id(&fi, file);
    u8 *reads = xcalloc(fi.nmods + 1, 1);
    u32 nmods = 0;
    bool pragma = false;
    for (size_t mod = 0; self >= 0 && mod < fi.nmods; mod++)
        for (size_t j = 0; j < fi.files[mod].len; j++)
            if (fi.files[mod].data[j] == (u32)self) {
                reads[mod] = 1;
                nmods++;
                if (strstr(tcell(c.m, mod, "cmd"), "ASURA_USE_PRAGMA_ONCE")) pragma = true;
                break;
            }
    Writer *w = &c.w;
    if (pragma) put_line(w, "#pragma once");

    size_t next_data = 0;
    for (size_t di = 0; di < c.defs.len; di++) {
        Def *d = &c.defs.data[di];
        if (d->done) continue;
        for (; next_data < c.data.len && c.data.data[next_data].line <= d->line; next_data++)
            if (c.data.data[next_data].decl) write_data(w, &c.data.data[next_data]);
        if (d->group >= 0) {
            int t = d->group;
            for (int hops = 0; c.groups.data[t].outer >= 0 && hops < 16; hops++) t = c.groups.data[t].outer;
            Group *gr = &c.groups.data[t];
            if (!gr->emitted && gr->type >= 0 && gr->trigger == (i64)di) {
                write_group(&c, w, t, 0);
                if (d->done) continue;
            }
        }
        write_def(&c, w, (u32)di, 0);
    }
    for (; next_data < c.data.len; next_data++)
        if (c.data.data[next_data].decl) write_data(w, &c.data.data[next_data]);
    /* nested classes their outer class's body did not name */
    for (size_t g = 0; g < c.groups.len; g++) {
        Group *gr = &c.groups.data[g];
        if (gr->guess || gr->emitted || gr->type < 0) continue;
        if (w->line > 1) put_line(w, "");
        write_group(&c, w, (int)g, 0);
    }
    /* the classes without inline functions here, guessed */
    for (size_t g = 0; g < c.groups.len; g++) {
        Group *gr = &c.groups.data[g];
        if (!gr->guess || gr->emitted) continue;
        if (w->line > 1) put_line(w, "");
        write_group(&c, w, (int)g, 0);
    }
    write_end(&c, w, nmods);
    write_template_statics(&c, w);
    if (self >= 0) write_constants(&c, w, &fi, self, reads);
    free(reads);
    file_index_free(&fi);

    sb_append(out, w->out.data ? w->out.data : "", w->out.len);
    sb_free(&w->out);
    for (size_t i = 0; i < c.procs.len; i++) free(c.procs.data[i].generic), free(c.procs.data[i].last);
    vec_free(&c.procs);
    for (size_t i = 0; i < c.defs.len; i++) vec_free(&c.defs.data[i].procs);
    vec_free(&c.defs);
    for (size_t g = 0; g < c.groups.len; g++) {
        Group *gr = &c.groups.data[g];
        free(gr->generic), free(gr->cls), free(gr->elsewhere), free(gr->guess);
        vec_free(&gr->cands), vec_free(&gr->defs), strlist_free(&gr->vtables);
    }
    vec_free(&c.groups);
    vec_free(&c.generated);
    for (size_t i = 0; i < c.data.len; i++) free(c.data.data[i].name), free(c.data.data[i].scope);
    vec_free(&c.data);
    umap_free(&c.member_def);
    smap_free(&c.sources);
    strlist_free(&c.msrc);
}

/* ---- the headers: selection and --list -------------------------------------------------------------------------- */

/* A file that is no module's source, a precompiled header or a resource: a header, or a source file another one
 * includes. */
static bool header_candidate(const StrMap *sources, const char *low) {
    return !smap_get(sources, low) && !str_isuffix(low, ".pch") && !str_isuffix(low, ".res");
}

/* The project's root: the folder the sources of the project's own objects (no library) share, lower case. */
static char *project_root(const Tsv *m, const StrList *srcs) {
    char *root = NULL;
    for (size_t r = 0; r < m->nrows && r < srcs->len; r++) {
        if (!*srcs->data[r] || *tcell(m, r, "library")) continue;
        char *dir = path_dirname(srcs->data[r]);
        if (!root) {
            root = dir;
            continue;
        }
        size_t n = 0;
        while (root[n] && root[n] == dir[n]) n++;
        if (!root[n] && (!dir[n] || dir[n] == '\\')) {
            /* root holds dir */
        } else if (!dir[n] && root[n] == '\\') {
            root[n] = 0;
        } else { /* back to a whole folder */
            while (n && root[n - 1] != '\\') n--;
            root[n ? n - 1 : 0] = 0;
        }
        free(dir);
    }
    if (!root) return xstrdup("");
    char *with_sep = xprintf("%s\\", root);
    free(root);
    return with_sep;
}

typedef struct {
    const char *file;
    u32 procs, defs, classes, modules;
} HeaderCount;

static int cmp_count(const void *a, const void *b) {
    const HeaderCount *x = a, *y = b;
    if (x->procs != y->procs) return x->procs > y->procs ? -1 : 1;
    if (x->modules != y->modules) return x->modules > y->modules ? -1 : 1;
    return strcmp(x->file, y->file);
}

void header_list(Tables *ts, const char *pattern, StrBuf *out) {
    const Tsv *m = tables_get(ts, T_MODULES), *f = tables_get(ts, T_FUNCTIONS);
    StrList srcs = module_sources(ts);
    StrMap sources = {0};
    source_set(&srcs, &sources);
    char *root = project_root(m, &srcs);
    FileIndex fi;
    file_index(ts, &fi);
    VEC(HeaderCount) rows = {0};
    StrMap at = {0}; /* lower-case file -> row + 1 */
    for (size_t id = 0; id < fi.names.len; id++) {
        const char *low = fi.names.data[id];
        if (!str_prefix(low, root) || !header_candidate(&sources, low)) continue;
        if (pattern && !name_matches(pattern, low)) continue;
        HeaderCount h = {low, 0, 0, 0, fi.readers[id]};
        vec_push(&rows, h);
        smap_set(&at, low, rows.len);
    }
    /* procedures, definitions (first line and generic name) and classes per header */
    StrMap defs = {0}, classes = {0};
    int c_kind = tcol(f, "kind"), c_file = tcol(f, "file"), c_name = tcol(f, "name"), c_line = tcol(f, "line");
    int c_cls = tcol(f, "class");
    for (size_t r = 0; r < f->nrows; r++) {
        const char *file = tsv_cell(f, r, (size_t)c_file), *name = tsv_cell(f, r, (size_t)c_name);
        if (!*file || !strcmp(tsv_cell(f, r, (size_t)c_kind), "thunk") || strchr(name, '`')) continue;
        char *low = xstrdup(file);
        str_lower(low);
        u64 *k = smap_get(&at, low);
        if (k) {
            HeaderCount *h = &rows.data[*k - 1];
            h->procs++;
            char *g = name_generic(name);
            char *key = xprintf("%s\t%s\t%s", low, tsv_cell(f, r, (size_t)c_line), g);
            bool added;
            smap_put(&defs, key, &added);
            h->defs += added;
            free(key), free(g);
            const char *cls = tsv_cell(f, r, (size_t)c_cls);
            if (*cls) {
                g = name_generic(cls);
                key = xprintf("%s\t%s", low, g);
                smap_put(&classes, key, &added);
                h->classes += added;
                free(key), free(g);
            }
        }
        free(low);
    }
    qsort(rows.data, rows.len, sizeof *rows.data, cmp_count);
    sb_printf(out, "# procedures definitions classes modules  header (%zu under %s)\n", rows.len, root);
    for (size_t i = 0; i < rows.len; i++) {
        const HeaderCount *h = &rows.data[i];
        sb_printf(out, "%12u %11u %7u %7u  %s\n", h->procs, h->defs, h->classes, h->modules, h->file);
    }
    smap_free(&defs), smap_free(&classes), smap_free(&at), smap_free(&sources);
    strlist_free(&srcs);
    vec_free(&rows);
    file_index_free(&fi);
    free(root);
}

int cmd_header(Tables *ts, int argc, char **argv) {
    bool list = false, bank = false;
    const char *arg = NULL;
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--bank") == 0) bank = true;
    }
    if (bank) return cmd_header_bank(ts, argc, argv);
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--list") == 0) list = true;
        else if (argv[i][0] == '-' || arg) {
            fprintf(stderr, "usage: pdbx.exe header <path|substring>\n"
                            "       pdbx.exe header --list [pattern]\n"
                            "       pdbx.exe header --bank [--top N | --all | <path>...] [--out <folder>] [--dry-run] [--verify]\n");
            return 2;
        } else {
            arg = argv[i];
        }
    }
    if (!list && !arg) {
        fprintf(stderr, "usage: pdbx.exe header <path|substring>\n"
                        "       pdbx.exe header --list [pattern]\n"
                        "       pdbx.exe header --bank [--top N | --all | <path>...] [--out <folder>] [--dry-run] [--verify]\n");
        return 2;
    }
    StrBuf out = {0};
    if (list) {
        header_list(ts, arg, &out);
        fwrite(out.data ? out.data : "", 1, out.len, stdout);
        sb_free(&out);
        return 0;
    }
    /* the files every module read (the procedures' files are among them), but sources */
    const Tsv *t = tables_get(ts, T_FILES);
    StrList srcs = module_sources(ts);
    StrMap sources = {0}, seen = {0};
    source_set(&srcs, &sources);
    char *want = path_normalise(arg);
    StrList exact = {0}, base = {0}, like = {0};
    int c_file = tcol(t, "file");
    for (size_t r = 0; r < t->nrows; r++) {
        char *low = xstrdup(tsv_cell(t, r, (size_t)c_file));
        str_lower(low);
        bool added;
        smap_put(&seen, low, &added);
        if (!added || !header_candidate(&sources, low)) {
            free(low);
            continue;
        }
        if (str_ieq(low, want)) vec_push(&exact, xstrdup(low));
        else if (str_ieq(path_basename(low), want)) vec_push(&base, xstrdup(low));
        else if (name_matches(arg, low) || name_matches(want, low)) vec_push(&like, xstrdup(low));
        free(low);
    }
    StrList *hits = exact.len ? &exact : base.len ? &base : &like;
    int rc = 0;
    if (hits->len == 1) {
        header_draft(ts, hits->data[0], &out);
        fwrite(out.data ? out.data : "", 1, out.len, stdout);
    } else if (!hits->len) {
        fprintf(stderr, "pdbx: no header matches %s\n", arg);
        rc = 1;
    } else {
        fprintf(stderr, "pdbx: %zu headers match %s:\n", hits->len, arg);
        for (size_t i = 0; i < hits->len && i < 200; i++) fprintf(stderr, "  %s\n", hits->data[i]);
        if (hits->len > 200) fprintf(stderr, "  ... %zu more\n", hits->len - 200);
        rc = 1;
    }
    sb_free(&out);
    strlist_free(&exact), strlist_free(&base), strlist_free(&like);
    smap_free(&sources), smap_free(&seen);
    strlist_free(&srcs);
    free(want);
    return rc;
}
