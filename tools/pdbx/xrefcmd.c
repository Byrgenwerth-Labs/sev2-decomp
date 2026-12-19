/* The xref command: the references to a procedure or a global (xrefs.tsv), and what one procedure refers to. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pdbx.h"

enum { SUBJ_FUNC, SUBJ_GLOBAL, SUBJ_PUBLIC };

typedef struct {
    int kind;
    u32 row; /* in functions.tsv, globals.tsv or publics.tsv */
    u32 va;
} Subject;
typedef VEC(Subject) SubjectVec;

/* va -> row of each table, built on first use */
typedef struct {
    Tables *ts;
    U32Map func, glob, pub;
    bool has_func, has_glob, has_pub;
} Names;

static u32 hexnum(const char *s) {
    u32 v = 0;
    if (*s && !str_parse_u32(s, &v)) v = 0;
    return v;
}

static void index_table(Names *n, int which, const char *col_va, const char *col_name, U32Map *m, bool prefer_proc) {
    const Tsv *t = tables_get(n->ts, which);
    int c_va = tcol(t, col_va), c_name = tcol(t, col_name), c_kind = prefer_proc ? tcol(t, "kind") : -1;
    for (size_t r = 0; r < t->nrows; r++) {
        if (!*tsv_cell(t, r, (size_t)c_name)) continue;
        u32 va = hexnum(tsv_cell(t, r, (size_t)c_va));
        if (!va) continue;
        bool inserted;
        u64 *v = umap_put(m, va, &inserted);
        if (inserted) *v = r;
        else if (prefer_proc && strcmp(tsv_cell(t, *v, (size_t)c_kind), "thunk") == 0 &&
                 strcmp(tsv_cell(t, r, (size_t)c_kind), "thunk") != 0)
            *v = r;
    }
}

static const U32Map *names_func(Names *n) {
    if (!n->has_func) index_table(n, T_FUNCTIONS, "va", "name", &n->func, true), n->has_func = true;
    return &n->func;
}

static const U32Map *names_glob(Names *n) {
    if (!n->has_glob) index_table(n, T_GLOBALS, "va", "name", &n->glob, false), n->has_glob = true;
    return &n->glob;
}

static const U32Map *names_pub(Names *n) {
    if (!n->has_pub) index_table(n, T_PUBLICS, "va", "name", &n->pub, false), n->has_pub = true;
    return &n->pub;
}

/* the name of the procedure, global or public that starts at va ("" when there is none) */
static const char *sym_name(Names *n, u32 va) {
    u64 *r = umap_get(names_func(n), va);
    if (r) return tcell(tables_get(n->ts, T_FUNCTIONS), *r, "name");
    r = umap_get(names_glob(n), va);
    if (r) return tcell(tables_get(n->ts, T_GLOBALS), *r, "name");
    r = umap_get(names_pub(n), va);
    if (r) {
        const Tsv *p = tables_get(n->ts, T_PUBLICS);
        const char *und = tcell(p, *r, "undecorated");
        return *und ? und : tcell(p, *r, "name");
    }
    return "";
}

static const char *func_object(Names *n, u32 va) {
    u64 *r = umap_get(names_func(n), va);
    return r ? tcell(tables_get(n->ts, T_FUNCTIONS), *r, "object") : "";
}

static void hexva(char *buf, size_t n, u32 va) { snprintf(buf, n, "0x%08X", va); }

/* ---- finding the subject ---------------------------------------------------------------------------------------- */

static bool has_subject(const SubjectVec *v, u32 va) {
    for (size_t i = 0; i < v->len; i++)
        if (v->data[i].va == va) return true;
    return false;
}

static void add_subject(SubjectVec *v, int kind, u32 row, u32 va) {
    if (has_subject(v, va)) return;
    Subject s = {kind, row, va};
    vec_push(v, s);
}

static bool name_ends_with_component(const char *name, const char *arg) {
    size_t n = strlen(arg), len = strlen(name);
    return len > n + 2 && strcmp(name + len - n, arg) == 0 && name[len - n - 1] == ':' && name[len - n - 2] == ':';
}

static void find_subjects(Tables *ts, const char *arg, SubjectVec *out) {
    const Tsv *f = tables_get(ts, T_FUNCTIONS), *g = tables_get(ts, T_GLOBALS), *p = tables_get(ts, T_PUBLICS);
    int f_va = tcol(f, "va"), f_size = tcol(f, "size"), f_name = tcol(f, "name"), f_mang = tcol(f, "mangled");
    int g_va = tcol(g, "va"), g_size = tcol(g, "size"), g_name = tcol(g, "name"), g_kind = tcol(g, "kind");
    int p_va = tcol(p, "va"), p_name = tcol(p, "name"), p_und = tcol(p, "undecorated");
    u32 want;
    if (str_iprefix(arg, "0x") && str_parse_u32(arg, &want)) {
        /* a procedure that starts at the address, else the one that holds it */
        for (int pass = 0; pass < 2 && !out->len; pass++)
            for (size_t r = 0; r < f->nrows; r++) {
                u32 va = hexnum(tsv_cell(f, r, (size_t)f_va)), size = hexnum(tsv_cell(f, r, (size_t)f_size));
                if (pass == 0 ? va == want : (want > va && want - va < size)) add_subject(out, SUBJ_FUNC, (u32)r, va);
            }
        for (size_t r = 0; r < g->nrows; r++) {
            if (!*tsv_cell(g, r, (size_t)g_name) || !strstr(tsv_cell(g, r, (size_t)g_kind), "data")) continue;
            u32 va = hexnum(tsv_cell(g, r, (size_t)g_va)), size = hexnum(tsv_cell(g, r, (size_t)g_size));
            if (va == want || (want > va && want - va < size)) add_subject(out, SUBJ_GLOBAL, (u32)r, va);
        }
        if (!out->len)
            for (size_t r = 0; r < p->nrows; r++)
                if (hexnum(tsv_cell(p, r, (size_t)p_va)) == want)
                    add_subject(out, SUBJ_PUBLIC, (u32)r, want);
        return;
    }
    if (arg[0] == '?') {
        for (size_t r = 0; r < f->nrows; r++)
            if (strcmp(tsv_cell(f, r, (size_t)f_mang), arg) == 0)
                add_subject(out, SUBJ_FUNC, (u32)r, hexnum(tsv_cell(f, r, (size_t)f_va)));
        for (size_t r = 0; r < p->nrows; r++)
            if (strcmp(tsv_cell(p, r, (size_t)p_name), arg) == 0)
                add_subject(out, SUBJ_PUBLIC, (u32)r, hexnum(tsv_cell(p, r, (size_t)p_va)));
        return;
    }
    /* exact names, then a last component, then a substring or glob; procedures and globals together */
    for (int step = 0; step < 3 && !out->len; step++) {
        for (size_t r = 0; r < f->nrows; r++) {
            const char *name = tsv_cell(f, r, (size_t)f_name);
            bool hit = step == 0   ? strcmp(name, arg) == 0
                       : step == 1 ? name_ends_with_component(name, arg)
                                   : name_matches(arg, name);
            if (hit) add_subject(out, SUBJ_FUNC, (u32)r, hexnum(tsv_cell(f, r, (size_t)f_va)));
        }
        for (size_t r = 0; r < g->nrows; r++) {
            const char *name = tsv_cell(g, r, (size_t)g_name);
            if (!*name || !hexnum(tsv_cell(g, r, (size_t)g_va))) continue;
            bool hit = step == 0   ? strcmp(name, arg) == 0
                       : step == 1 ? name_ends_with_component(name, arg)
                                   : name_matches(arg, name);
            if (hit) add_subject(out, SUBJ_GLOBAL, (u32)r, hexnum(tsv_cell(g, r, (size_t)g_va)));
        }
    }
    if (out->len) return;
    for (size_t r = 0; r < p->nrows; r++) {
        const char *und = tsv_cell(p, r, (size_t)p_und);
        if (*und && name_matches(arg, und)) add_subject(out, SUBJ_PUBLIC, (u32)r, hexnum(tsv_cell(p, r, (size_t)p_va)));
    }
}

static const char *subject_name(Tables *ts, const Subject *s) {
    if (s->kind == SUBJ_FUNC) return tcell(tables_get(ts, T_FUNCTIONS), s->row, "name");
    if (s->kind == SUBJ_GLOBAL) return tcell(tables_get(ts, T_GLOBALS), s->row, "name");
    const Tsv *p = tables_get(ts, T_PUBLICS);
    const char *und = tcell(p, s->row, "undecorated");
    return *und ? und : tcell(p, s->row, "name");
}

static const char *subject_what(const Subject *s) {
    return s->kind == SUBJ_FUNC ? "procedure" : s->kind == SUBJ_GLOBAL ? "global" : "public";
}

static void print_subject(Tables *ts, const Subject *s) {
    printf("0x%08X  %s  (%s", s->va, subject_name(ts, s), subject_what(s));
    if (s->kind == SUBJ_FUNC) {
        const Tsv *f = tables_get(ts, T_FUNCTIONS);
        printf(", module %s %s", tcell(f, s->row, "mod"), tcell(f, s->row, "object"));
    }
    printf(")\n");
}

static u32 count_refs_to(Tables *ts, u32 va) {
    const Tsv *x = tables_get(ts, T_XREFS);
    char key[16];
    hexva(key, sizeof key, va);
    u32 first, n;
    group_rows(x, tcol(x, "target_va"), key, &first, &n);
    return n;
}

/* ---- the reference lines ---------------------------------------------------------------------------------------- */

static void print_where(Names *n, const Tsv *x, u32 r) {
    const char *func = tcell(x, r, "func_va"), *holder = tcell(x, r, "holder_va");
    if (*func) {
        u32 fva = hexnum(func), va = hexnum(tcell(x, r, "va"));
        const char *name = sym_name(n, fva);
        printf("%s  +0x%X  (%s)", *name ? name : func, va - fva, func_object(n, fva));
    } else if (*holder) {
        const char *name = sym_name(n, hexnum(holder));
        printf("in %s +0x%X", *name ? name : holder, (u32)strtoul(tcell(x, r, "holder_off"), NULL, 10));
    } else {
        printf(strcmp(tcell(x, r, "kind"), "data") == 0 ? "(unnamed data)" : "(code outside any procedure)");
    }
}

static void print_ref(Names *n, const Tsv *x, u32 r) {
    printf("  %-4s  %s  ", tcell(x, r, "kind"), tcell(x, r, "va"));
    print_where(n, x, r);
    if (*tcell(x, r, "via")) printf("  via ilt %s", tcell(x, r, "via"));
    if (strcmp(tcell(x, r, "target_off"), "0") != 0) printf("  target +0x%X", (u32)strtoul(tcell(x, r, "target_off"), NULL, 10));
    printf("\n");
}

static int kind_index(const char *kind) {
    static const char *const K[] = {"call", "jmp", "addr", "data"};
    for (int i = 0; i < 4; i++)
        if (strcmp(kind, K[i]) == 0) return i;
    return -1;
}

typedef struct {
    u32 mod, count;
} ModCount;

static int cmp_modcount(const void *a, const void *b) {
    const ModCount *x = a, *y = b;
    if (x->count != y->count) return x->count > y->count ? -1 : 1;
    return x->mod < y->mod ? -1 : x->mod > y->mod;
}

/* ---- xref <subject> --------------------------------------------------------------------------------------------- */

static void xref_to(Names *n, const Subject *s, int kind_filter, u32 max) {
    Tables *ts = n->ts;
    const Tsv *x = tables_get(ts, T_XREFS);
    char key[16];
    hexva(key, sizeof key, s->va);
    print_subject(ts, s);
    if (s->kind == SUBJ_FUNC) {
        const Tsv *th = tables_get(ts, T_THUNKS);
        U32Vec hits = {0};
        rows_where(th, tcol(th, "target_va"), key, &hits);
        for (size_t i = 0; i < hits.len; i++) printf("  ilt   %s\n", tcell(th, hits.data[i], "va"));
        vec_free(&hits);
    }

    u32 first, count;
    group_rows(x, tcol(x, "target_va"), key, &first, &count);
    u32 by_kind[4] = {0}, shown_total = 0;
    U32Map funcs = {0}, mods = {0};
    for (u32 i = first; i < first + count; i++) {
        int k = kind_index(tcell(x, i, "kind"));
        if (k >= 0) by_kind[k]++;
        if (kind_filter >= 0 && k != kind_filter) continue;
        shown_total++;
        const char *fva = tcell(x, i, "func_va");
        if (*fva) {
            bool inserted;
            umap_put(&funcs, hexnum(fva), &inserted);
            if (inserted) {
                u64 *fr = umap_get(names_func(n), hexnum(fva));
                if (fr) {
                    bool ins2;
                    u64 *c = umap_put(&mods, hexnum(tcell(tables_get(ts, T_FUNCTIONS), *fr, "mod")), &ins2);
                    (*c)++;
                }
            }
        }
    }
    printf("  %u references: %u calls, %u jmps, %u addresses in code, %u in data", count, by_kind[0], by_kind[1],
           by_kind[2], by_kind[3]);
    if (kind_filter >= 0) printf("; %u of the kind asked for", shown_total);
    printf("\n  from %zu procedures in %zu modules\n", funcs.len, mods.len);
    if (!count) {
        umap_free(&funcs);
        umap_free(&mods);
        return;
    }
    if (max && shown_total > max && mods.len > 1) {
        VEC(ModCount) top = {0};
        for (size_t i = 0; i < mods.cap; i++)
            if (mods.slots[i].used) {
                ModCount mc = {mods.slots[i].key, (u32)mods.slots[i].value};
                vec_push(&top, mc);
            }
        qsort(top.data, top.len, sizeof *top.data, cmp_modcount);
        const Tsv *m = tables_get(ts, T_MODULES);
        printf("  most from (procedures per module):");
        for (size_t i = 0; i < top.len && i < 6; i++)
            printf("%s %s %u", i ? "," : "", top.data[i].mod < m->nrows ? tcell(m, top.data[i].mod, "object") : "?",
                   top.data[i].count);
        printf("\n");
        vec_free(&top);
    }
    u32 shown = 0;
    for (u32 i = first; i < first + count && (!max || shown < max); i++) {
        if (kind_filter >= 0 && kind_index(tcell(x, i, "kind")) != kind_filter) continue;
        print_ref(n, x, i);
        shown++;
    }
    if (shown < shown_total) printf("  ... %u more (--max 0 prints all)\n", shown_total - shown);
    umap_free(&funcs);
    umap_free(&mods);
}

/* ---- xref --from <subject> -------------------------------------------------------------------------------------- */

static const Tsv *g_sort_t;

static int cmp_row_va(const void *a, const void *b) {
    u32 x = hexnum(tcell(g_sort_t, *(const u32 *)a, "va")), y = hexnum(tcell(g_sort_t, *(const u32 *)b, "va"));
    return x < y ? -1 : x > y;
}

static void xref_from(Names *n, const Subject *s, int kind_filter, u32 max) {
    Tables *ts = n->ts;
    const Tsv *x = tables_get(ts, T_XREFS);
    char key[16];
    hexva(key, sizeof key, s->va);
    print_subject(ts, s);
    int c_func = tcol(x, "func_va"), c_holder = tcol(x, "holder_va");
    U32Vec rows = {0};
    for (size_t r = 0; r < x->nrows; r++)
        if (strcmp(tsv_cell(x, r, (size_t)c_func), key) == 0 || strcmp(tsv_cell(x, r, (size_t)c_holder), key) == 0)
            vec_push(&rows, (u32)r);
    g_sort_t = x;
    qsort(rows.data, rows.len, sizeof *rows.data, cmp_row_va);
    u32 by_kind[4] = {0}, total = 0;
    U32Map targets = {0};
    for (size_t i = 0; i < rows.len; i++) {
        int k = kind_index(tcell(x, rows.data[i], "kind"));
        if (k >= 0) by_kind[k]++;
        if (kind_filter >= 0 && k != kind_filter) continue;
        total++;
        bool inserted;
        umap_put(&targets, hexnum(tcell(x, rows.data[i], "target_va")), &inserted);
    }
    printf("  %zu references: %u calls, %u jmps, %u addresses in code, %u in data; to %zu distinct targets\n",
           rows.len, by_kind[0], by_kind[1], by_kind[2], by_kind[3], targets.len);
    u32 shown = 0;
    for (size_t i = 0; i < rows.len && (!max || shown < max); i++) {
        u32 r = rows.data[i];
        if (kind_filter >= 0 && kind_index(tcell(x, r, "kind")) != kind_filter) continue;
        u32 base = *tcell(x, r, "func_va") ? hexnum(tcell(x, r, "func_va")) : hexnum(tcell(x, r, "holder_va"));
        u32 va = hexnum(tcell(x, r, "va")), target = hexnum(tcell(x, r, "target_va"));
        const char *name = sym_name(n, target);
        printf("  +0x%04X  %-4s  %s  %s", va - base, tcell(x, r, "kind"), tcell(x, r, "target_va"),
               *name ? name : "(unnamed)");
        if (strcmp(tcell(x, r, "target_off"), "0") != 0)
            printf(" +0x%X", (u32)strtoul(tcell(x, r, "target_off"), NULL, 10));
        if (*tcell(x, r, "via")) printf("  via ilt %s", tcell(x, r, "via"));
        printf("\n");
        shown++;
    }
    if (shown < total) printf("  ... %u more (--max 0 prints all)\n", total - shown);
    vec_free(&rows);
    umap_free(&targets);
}

/* ---- command ---------------------------------------------------------------------------------------------------- */

static int xref_usage(void) {
    fprintf(stderr, "usage: pdbx.exe xref <0xVA|name> [--kind call|jmp|addr|data] [--max N]\n"
                    "       pdbx.exe xref --from <0xVA|name> [--kind ...] [--max N]\n");
    return 2;
}

int cmd_xref(Tables *ts, int argc, char **argv) {
    const char *subject = NULL;
    bool from = false;
    int kind_filter = -1;
    u32 max = 50;
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--from") == 0) from = true;
        else if (strcmp(argv[i], "--kind") == 0 && i + 1 < argc) {
            kind_filter = kind_index(argv[++i]);
            if (kind_filter < 0) return xref_usage();
        } else if (strcmp(argv[i], "--max") == 0 && i + 1 < argc) {
            if (!str_parse_u32(argv[++i], &max)) return xref_usage();
        } else if (!subject && argv[i][0] != '-') subject = argv[i];
        else return xref_usage();
    }
    if (!subject) return xref_usage();

    SubjectVec subs = {0};
    find_subjects(ts, subject, &subs);
    int rc = 0;
    if (!subs.len) {
        fprintf(stderr, "pdbx: no procedure or global matches %s\n", subject);
        rc = 1;
    } else if (subs.len > 1) {
        printf("%zu procedures and globals match %s (pick one by address):\n", subs.len, subject);
        for (size_t i = 0; i < subs.len && i < 200; i++)
            printf("  0x%08X  %-9s %6u refs  %s\n", subs.data[i].va, subject_what(&subs.data[i]),
                   count_refs_to(ts, subs.data[i].va), subject_name(ts, &subs.data[i]));
        if (subs.len > 200) printf("  ... %zu more\n", subs.len - 200);
    } else {
        Names n;
        memset(&n, 0, sizeof n);
        n.ts = ts;
        if (from) xref_from(&n, &subs.data[0], kind_filter, max);
        else xref_to(&n, &subs.data[0], kind_filter, max);
        umap_free(&n.func);
        umap_free(&n.glob);
        umap_free(&n.pub);
    }
    vec_free(&subs);
    return rc;
}
