/* Readers of the PDB tables in build/pdb (pdbtab.h). */
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "sev2/config.h"
#include "sev2/fs.h"
#include "sev2/pdbtab.h"
#include "sev2/str.h"
#include "sev2/win.h"

enum { T_MODULES, T_FUNCTIONS, T_PUBLICS, T_GLOBALS, T_CONTRIBS, T_THUNKS };
static const char *const TABLE_FILES[6] = {"modules.tsv",  "functions.tsv", "publics.tsv",
                                           "globals.tsv",  "contribs.tsv",  "thunks.tsv"};

/* ---- cell readers: a column that the table lacks reads as empty ------------------------------------------------ */

typedef struct {
    const Tsv *t;
    const char *file;
    size_t row;
    bool ok;
} Row;

static const char *cell(Row *r, int col) {
    if (col < 0) return "";
    return tsv_cell(r->t, r->row, (size_t)col);
}

static u32 cell_u32(Row *r, int col, bool *has) {
    const char *s = cell(r, col);
    if (has) *has = *s != 0;
    if (!*s) return 0;
    u32 v = 0;
    if (!str_parse_u32(s, &v)) {
        if (r->ok) err_set("%s: row %zu, column %s: \"%s\" is not a number", r->file, r->row + 1,
                           r->t->columns[col], s);
        r->ok = false;
    }
    return v;
}

static u32 cell_hex(Row *r, int col, bool *has) {
    const char *s = cell(r, col);
    if (has) *has = *s != 0;
    if (!*s) return 0;
    u64 v = 0;
    if (!str_parse_hex(s, &v) || v > 0xFFFFFFFFu) {
        if (r->ok) err_set("%s: row %zu, column %s: \"%s\" is not a 32-bit hex number", r->file, r->row + 1,
                           r->t->columns[col], s);
        r->ok = false;
    }
    return (u32)v;
}

static i32 cell_i32(Row *r, int col, i32 empty) {
    const char *s = cell(r, col);
    if (!*s) return empty;
    i64 v = 0;
    if (!str_parse_i64(s, &v) || v < INT32_MIN || v > INT32_MAX) {
        if (r->ok) err_set("%s: row %zu, column %s: \"%s\" is not an integer", r->file, r->row + 1,
                           r->t->columns[col], s);
        r->ok = false;
    }
    return (i32)v;
}

static bool need_cols(const Tsv *t, const char *file, const char *const *names, size_t n) {
    for (size_t i = 0; i < n; i++) {
        if (tsv_col(t, names[i]) < 0) return err_set("%s: no column \"%s\" (docs/pdb-tables.md)", file, names[i]);
    }
    return true;
}

/* ---- the tables ------------------------------------------------------------------------------------------------ */

static bool load_modules(PdbTables *pt, const char *file) {
    const Tsv *t = &pt->tsv[T_MODULES];
    static const char *const need[] = {"mod", "object", "source", "cwd", "cmd"};
    if (!need_cols(t, file, need, COUNTOF(need))) return false;
    int c_mod = tsv_col(t, "mod"), c_obj = tsv_col(t, "object"), c_lib = tsv_col(t, "library"),
        c_path = tsv_col(t, "obj_path"), c_src = tsv_col(t, "source"), c_cwd = tsv_col(t, "cwd"),
        c_cl = tsv_col(t, "compiler"), c_cmd = tsv_col(t, "cmd"), c_pdb = tsv_col(t, "module_pdb");
    pt->modules = xcalloc(t->nrows ? t->nrows : 1, sizeof *pt->modules);
    Row r = {t, file, 0, true};
    for (r.row = 0; r.row < t->nrows && r.ok; r.row++) {
        PdbModule *m = &pt->modules[r.row];
        m->mod = cell_i32(&r, c_mod, -1);
        m->object = cell(&r, c_obj);
        m->library = cell(&r, c_lib);
        m->obj_path = cell(&r, c_path);
        m->source = cell(&r, c_src);
        m->cwd = cell(&r, c_cwd);
        m->compiler = cell(&r, c_cl);
        m->cmd = cell(&r, c_cmd);
        m->module_pdb = cell(&r, c_pdb);
    }
    pt->nmodules = t->nrows;
    return r.ok;
}

static bool load_functions(PdbTables *pt, const char *file) {
    const Tsv *t = &pt->tsv[T_FUNCTIONS];
    static const char *const need[] = {"va", "size", "kind", "name", "mod"};
    if (!need_cols(t, file, need, COUNTOF(need))) return false;
    int c_va = tsv_col(t, "va"), c_size = tsv_col(t, "size"), c_csize = tsv_col(t, "contrib_size"),
        c_kind = tsv_col(t, "kind"), c_name = tsv_col(t, "name"), c_mangled = tsv_col(t, "mangled"),
        c_mod = tsv_col(t, "mod"), c_obj = tsv_col(t, "object"), c_file = tsv_col(t, "file"),
        c_line = tsv_col(t, "line"), c_end = tsv_col(t, "end_line"), c_sig = tsv_col(t, "sig"),
        c_nparams = tsv_col(t, "nparams");
    pt->funcs = xcalloc(t->nrows ? t->nrows : 1, sizeof *pt->funcs);
    Row r = {t, file, 0, true};
    for (r.row = 0; r.row < t->nrows && r.ok; r.row++) {
        PdbFunc *f = &pt->funcs[r.row];
        f->va = cell_u32(&r, c_va, NULL);
        f->size = cell_u32(&r, c_size, NULL);
        f->contrib_size = cell_u32(&r, c_csize, &f->has_contrib);
        const char *kind = cell(&r, c_kind);
        f->kind = strcmp(kind, "gproc") == 0   ? PDB_GPROC
                  : strcmp(kind, "lproc") == 0 ? PDB_LPROC
                  : strcmp(kind, "thunk") == 0 ? PDB_THUNK
                                               : PDB_OTHER;
        f->name = cell(&r, c_name);
        f->mangled = cell(&r, c_mangled);
        f->mod = cell_i32(&r, c_mod, -1);
        f->object = cell(&r, c_obj);
        f->file = cell(&r, c_file);
        f->sig = cell(&r, c_sig);
        f->line = cell_u32(&r, c_line, NULL);
        f->end_line = cell_u32(&r, c_end, NULL);
        f->nparams = cell_u32(&r, c_nparams, &f->has_nparams);
    }
    pt->nfuncs = t->nrows;
    return r.ok;
}

static bool load_publics(PdbTables *pt, const char *file) {
    const Tsv *t = &pt->tsv[T_PUBLICS];
    static const char *const need[] = {"va", "name"};
    if (!need_cols(t, file, need, COUNTOF(need))) return false;
    int c_va = tsv_col(t, "va"), c_name = tsv_col(t, "name");
    pt->publics = xcalloc(t->nrows ? t->nrows : 1, sizeof *pt->publics);
    Row r = {t, file, 0, true};
    for (r.row = 0; r.row < t->nrows && r.ok; r.row++) {
        pt->publics[r.row].va = cell_u32(&r, c_va, NULL);
        pt->publics[r.row].name = cell(&r, c_name);
    }
    pt->npublics = t->nrows;
    return r.ok;
}

static bool load_globals(PdbTables *pt, const char *file) {
    const Tsv *t = &pt->tsv[T_GLOBALS];
    static const char *const need[] = {"va", "kind", "name", "mod"};
    if (!need_cols(t, file, need, COUNTOF(need))) return false;
    int c_va = tsv_col(t, "va"), c_kind = tsv_col(t, "kind"), c_name = tsv_col(t, "name"),
        c_type = tsv_col(t, "type_name"), c_mod = tsv_col(t, "mod"), c_func = tsv_col(t, "func_va"),
        c_size = tsv_col(t, "size"), c_cmod = tsv_col(t, "contrib_mod");
    pt->globals = xcalloc(t->nrows ? t->nrows : 1, sizeof *pt->globals);
    Row r = {t, file, 0, true};
    for (r.row = 0; r.row < t->nrows && r.ok; r.row++) {
        PdbGlobal *g = &pt->globals[r.row];
        g->va = cell_u32(&r, c_va, NULL);
        g->kind = cell(&r, c_kind);
        g->name = cell(&r, c_name);
        g->type_name = cell(&r, c_type);
        g->mod = cell_i32(&r, c_mod, -1);
        g->func_va = cell_u32(&r, c_func, &g->has_func);
        g->size = cell_u32(&r, c_size, &g->has_size);
        g->contrib_mod = cell_i32(&r, c_cmod, -1);
    }
    pt->nglobals = t->nrows;
    return r.ok;
}

static bool load_contribs(PdbTables *pt, const char *file) {
    const Tsv *t = &pt->tsv[T_CONTRIBS];
    static const char *const need[] = {"va", "size", "mod"};
    if (!need_cols(t, file, need, COUNTOF(need))) return false;
    int c_va = tsv_col(t, "va"), c_size = tsv_col(t, "size"), c_sec = tsv_col(t, "section"),
        c_mod = tsv_col(t, "mod"), c_ch = tsv_col(t, "characteristics_hex"), c_dc = tsv_col(t, "data_crc_hex"),
        c_rc = tsv_col(t, "reloc_crc_hex");
    pt->contribs = xcalloc(t->nrows ? t->nrows : 1, sizeof *pt->contribs);
    Row r = {t, file, 0, true};
    for (r.row = 0; r.row < t->nrows && r.ok; r.row++) {
        PdbContrib *c = &pt->contribs[r.row];
        c->va = cell_u32(&r, c_va, NULL);
        c->size = cell_u32(&r, c_size, NULL);
        c->section = (u16)cell_u32(&r, c_sec, NULL);
        c->mod = cell_i32(&r, c_mod, -1);
        c->characteristics = cell_hex(&r, c_ch, NULL);
        bool has_d = false, has_r = false;
        c->data_crc = cell_hex(&r, c_dc, &has_d);
        c->reloc_crc = cell_hex(&r, c_rc, &has_r);
        c->has_crc = has_d && has_r;
    }
    pt->ncontribs = t->nrows;
    return r.ok;
}

static bool load_thunks(PdbTables *pt, const char *file) {
    const Tsv *t = &pt->tsv[T_THUNKS];
    static const char *const need[] = {"va", "target_va"};
    if (!need_cols(t, file, need, COUNTOF(need))) return false;
    int c_va = tsv_col(t, "va"), c_size = tsv_col(t, "size"), c_target = tsv_col(t, "target_va");
    pt->thunks = xcalloc(t->nrows ? t->nrows : 1, sizeof *pt->thunks);
    Row r = {t, file, 0, true};
    for (r.row = 0; r.row < t->nrows && r.ok; r.row++) {
        pt->thunks[r.row].va = cell_u32(&r, c_va, NULL);
        pt->thunks[r.row].size = cell_u32(&r, c_size, NULL);
        pt->thunks[r.row].target = cell_u32(&r, c_target, NULL);
    }
    pt->nthunks = t->nrows;
    return r.ok;
}

/* ---- indexes --------------------------------------------------------------------------------------------------- */

static void index_first(U32Map *m, u32 key, size_t i) {
    bool inserted = false;
    u64 *v = umap_put(m, key, &inserted);
    if (inserted) *v = i;
}

static const PdbTables *g_sort_tables; /* qsort context (loading is single-threaded) */

static int cmp_func_va(const void *a, const void *b) {
    const PdbFunc *x = &g_sort_tables->funcs[*(const u32 *)a], *y = &g_sort_tables->funcs[*(const u32 *)b];
    if (x->va != y->va) return x->va < y->va ? -1 : 1;
    return x->size < y->size ? -1 : x->size > y->size ? 1 : 0;
}

static int cmp_global_va(const void *a, const void *b) {
    const PdbGlobal *x = &g_sort_tables->globals[*(const u32 *)a], *y = &g_sort_tables->globals[*(const u32 *)b];
    return x->va < y->va ? -1 : x->va > y->va ? 1 : 0;
}

static int cmp_contrib_va(const void *a, const void *b) {
    const PdbContrib *x = &g_sort_tables->contribs[*(const u32 *)a], *y = &g_sort_tables->contribs[*(const u32 *)b];
    return x->va < y->va ? -1 : x->va > y->va ? 1 : 0;
}

static void build_indexes(PdbTables *t) {
    for (size_t i = 0; i < t->nfuncs; i++) {
        /* a procedure wins over a thunk record at the same address */
        u64 *v = umap_get(&t->func_by_va, t->funcs[i].va);
        if (!v) {
            umap_set(&t->func_by_va, t->funcs[i].va, i);
        } else if (t->funcs[*v].kind == PDB_THUNK && t->funcs[i].kind != PDB_THUNK) {
            *v = i;
        }
        if (*t->funcs[i].mangled) {
            bool inserted = false;
            u64 *m = smap_put(&t->func_by_mangled, t->funcs[i].mangled, &inserted);
            if (inserted) *m = i;
        }
    }
    for (size_t i = 0; i < t->npublics; i++) {
        index_first(&t->pub_by_va, t->publics[i].va, i);
        bool inserted = false;
        u64 *v = smap_put(&t->pub_by_name, t->publics[i].name, &inserted);
        if (inserted) *v = i;
    }
    for (size_t i = 0; i < t->nglobals; i++) index_first(&t->glob_by_va, t->globals[i].va, i);
    for (size_t i = 0; i < t->ncontribs; i++) index_first(&t->contrib_by_va, t->contribs[i].va, i);
    for (size_t i = 0; i < t->nthunks; i++) index_first(&t->thunk_by_va, t->thunks[i].va, i);
    g_sort_tables = t;
    t->funcs_sorted = xmalloc((t->nfuncs ? t->nfuncs : 1) * sizeof *t->funcs_sorted);
    for (size_t i = 0; i < t->nfuncs; i++) t->funcs_sorted[i] = (u32)i;
    if (t->nfuncs) qsort(t->funcs_sorted, t->nfuncs, sizeof *t->funcs_sorted, cmp_func_va);
    t->globals_sorted = xmalloc((t->nglobals ? t->nglobals : 1) * sizeof *t->globals_sorted);
    for (size_t i = 0; i < t->nglobals; i++) t->globals_sorted[i] = (u32)i;
    if (t->nglobals) qsort(t->globals_sorted, t->nglobals, sizeof *t->globals_sorted, cmp_global_va);
    t->contribs_sorted = xmalloc((t->ncontribs ? t->ncontribs : 1) * sizeof *t->contribs_sorted);
    for (size_t i = 0; i < t->ncontribs; i++) t->contribs_sorted[i] = (u32)i;
    if (t->ncontribs) qsort(t->contribs_sorted, t->ncontribs, sizeof *t->contribs_sorted, cmp_contrib_va);
    g_sort_tables = NULL;
}

bool pdbtab_load(PdbTables *t, const char *dir, unsigned which) {
    memset(t, 0, sizeof *t);
    if (dir) {
        t->dir = fs_abspath(dir);
    } else {
        wchar_t buf[2048];
        DWORD n = GetEnvironmentVariableW(L"SEV2_PDB_DIR", buf, (DWORD)COUNTOF(buf));
        if (n && n < COUNTOF(buf)) {
            char *env = wide_to_utf8(buf);
            t->dir = fs_abspath(env);
            free(env);
        } else {
            t->dir = sev2_path("build\\pdb");
            if (!t->dir) return false;
        }
    }
    typedef bool (*Loader)(PdbTables *, const char *);
    static const Loader loaders[6] = {load_modules,  load_functions, load_publics,
                                      load_globals, load_contribs,  load_thunks};
    for (int i = 0; i < 6; i++) {
        if (!(which & (1u << i))) continue;
        char *path = path_join(t->dir, TABLE_FILES[i]);
        if (!fs_is_file(path)) {
            err_set("%s is missing: run `pdbx.exe extract` first", path);
            free(path);
            pdbtab_free(t);
            return false;
        }
        bool ok = tsv_load(&t->tsv[i], path) && loaders[i](t, path);
        free(path);
        if (!ok) {
            pdbtab_free(t);
            return false;
        }
    }
    build_indexes(t);
    return true;
}

void pdbtab_free(PdbTables *t) {
    free(t->dir);
    for (int i = 0; i < 6; i++) tsv_free(&t->tsv[i]);
    free(t->modules);
    free(t->funcs);
    free(t->publics);
    free(t->globals);
    free(t->contribs);
    free(t->thunks);
    umap_free(&t->func_by_va);
    umap_free(&t->pub_by_va);
    umap_free(&t->glob_by_va);
    umap_free(&t->contrib_by_va);
    umap_free(&t->thunk_by_va);
    smap_free(&t->pub_by_name);
    smap_free(&t->func_by_mangled);
    free(t->funcs_sorted);
    free(t->globals_sorted);
    free(t->contribs_sorted);
    memset(t, 0, sizeof *t);
}

/* ---- lookups --------------------------------------------------------------------------------------------------- */

const PdbModule *pdbtab_module(const PdbTables *t, i32 mod) {
    if (mod >= 0 && (size_t)mod < t->nmodules && t->modules[mod].mod == mod) return &t->modules[mod];
    for (size_t i = 0; i < t->nmodules; i++) {
        if (t->modules[i].mod == mod) return &t->modules[i];
    }
    return NULL;
}

const PdbFunc *pdbtab_func_at(const PdbTables *t, u32 va) {
    const u64 *v = umap_get(&t->func_by_va, va);
    return v ? &t->funcs[*v] : NULL;
}

const PdbFunc *pdbtab_func_containing(const PdbTables *t, u32 va) {
    size_t lo = 0, hi = t->nfuncs; /* the last function with start <= va */
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (t->funcs[t->funcs_sorted[mid]].va <= va) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    for (size_t i = lo; i-- > 0;) {
        const PdbFunc *f = &t->funcs[t->funcs_sorted[i]];
        u32 extent = f->has_contrib && f->contrib_size > f->size ? f->contrib_size : f->size;
        if (va < f->va + (extent ? extent : 1) && f->kind != PDB_THUNK) return f;
        if (lo - i > 4) break; /* procedures do not nest: a few neighbours are enough */
    }
    return NULL;
}

const PdbPublic *pdbtab_public(const PdbTables *t, const char *name) {
    const u64 *v = smap_get(&t->pub_by_name, name);
    return v ? &t->publics[*v] : NULL;
}

const PdbPublic *pdbtab_public_at(const PdbTables *t, u32 va) {
    const u64 *v = umap_get(&t->pub_by_va, va);
    return v ? &t->publics[*v] : NULL;
}

const PdbGlobal *pdbtab_global_at(const PdbTables *t, u32 va) {
    const u64 *v = umap_get(&t->glob_by_va, va);
    return v ? &t->globals[*v] : NULL;
}

const PdbGlobal *pdbtab_global_containing(const PdbTables *t, u32 va) {
    size_t lo = 0, hi = t->nglobals;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (t->globals[t->globals_sorted[mid]].va <= va) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    for (size_t i = lo; i-- > 0;) {
        const PdbGlobal *g = &t->globals[t->globals_sorted[i]];
        if (g->has_size && va < g->va + (g->size ? g->size : 1)) return g;
        if (lo - i > 8) break;
    }
    return NULL;
}

const PdbContrib *pdbtab_contrib_at(const PdbTables *t, u32 va) {
    const u64 *v = umap_get(&t->contrib_by_va, va);
    return v ? &t->contribs[*v] : NULL;
}

const PdbContrib *pdbtab_contrib_containing(const PdbTables *t, u32 va) {
    size_t lo = 0, hi = t->ncontribs; /* the last contribution with start <= va: contributions do not overlap */
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (t->contribs[t->contribs_sorted[mid]].va <= va) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (!lo) return NULL;
    const PdbContrib *c = &t->contribs[t->contribs_sorted[lo - 1]];
    return va < c->va + c->size ? c : NULL;
}

const PdbThunk *pdbtab_thunk_at(const PdbTables *t, u32 va) {
    const u64 *v = umap_get(&t->thunk_by_va, va);
    return v ? &t->thunks[*v] : NULL;
}

u32 pdbtab_follow_thunks(const PdbTables *t, u32 va) {
    for (int hop = 0; hop < 4; hop++) {
        const PdbThunk *th = pdbtab_thunk_at(t, va);
        if (!th || th->target == va) break;
        va = th->target;
    }
    return va;
}
