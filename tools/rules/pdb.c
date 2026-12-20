/* The PDB tables the checks read (docs/pdb-tables.md), each loaded once and only when a check needs it. Members,
 * locals and functions keep only the rows of the classes and procedures the checked sources name (registered with
 * the pdb_want_* calls before the first load). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "internal.h"
#include "sev2/fs.h"
#include "sev2/tsv.h"

enum { NOT_LOADED, LOADED, FAILED };

typedef struct {
    bool header; /* a method's source file is a header */
    U32Vec mods; /* the modules of its methods */
} ClassFuncs;

struct Pdb {
    char *dir;
    bool disabled;
    int types, members, locals, functions, globals;
    StrMap type_kinds;  /* name key -> KEY_* of complete definitions | (KEY_* of forward references) << 8 */
    StrMap type_erased; /* erased name key -> 1 */
    StrMap want_owner, mem_owner;
    StrMap mem; /* "owner\x01name" -> 1 has | 2 virtual | 4 volatile */
    U32Map want_func, loc_known;
    StrMap loc; /* "%08X name" -> 1 has | 2 param | 4 volatile */
    StrMap want_class, class_index;
    VEC(ClassFuncs) classes;
    StrList mod_source; /* per module: its source path, lower case */
    StrMap glob;        /* name -> 1 known | 2 volatile */
};

Pdb *rl_pdb_open(const char *dir, bool disabled) {
    Pdb *p = xcalloc(1, sizeof *p);
    p->dir = xstrdup(dir ? dir : "");
    p->disabled = disabled;
    return p;
}

void rl_pdb_close(Pdb *p) {
    if (!p) return;
    free(p->dir);
    smap_free(&p->type_kinds);
    smap_free(&p->type_erased);
    smap_free(&p->want_owner);
    smap_free(&p->mem_owner);
    smap_free(&p->mem);
    umap_free(&p->want_func);
    umap_free(&p->loc_known);
    smap_free(&p->loc);
    smap_free(&p->want_class);
    smap_free(&p->class_index);
    for (size_t i = 0; i < p->classes.len; i++) vec_free(&p->classes.data[i].mods);
    vec_free(&p->classes);
    strlist_free(&p->mod_source);
    smap_free(&p->glob);
    free(p);
}

/* Loads <dir>\<name>; on failure adds a note naming the checks skipped. */
static bool load(Run *run, int *state, const char *name, const char *skipped, Tsv *t) {
    Pdb *p = run->pdb;
    if (*state != NOT_LOADED) return false;
    *state = FAILED;
    if (p->disabled) return false;
    char *path = path_join(p->dir, name);
    bool ok = fs_is_file(path) && tsv_load(t, path);
    if (!ok) {
        vec_push(&run->res->notes, xprintf("%s: %s: %s skipped", path,
                                           fs_is_file(path) ? err_msg() : "missing (run pdbx.exe extract)", skipped));
    }
    free(path);
    return ok;
}

static int col(const Tsv *t, const char *name, bool *ok) {
    int c = tsv_col(t, name);
    if (c < 0) *ok = false;
    return c;
}

static bool columns_ok(Run *run, bool ok, const char *name) {
    if (!ok) vec_push(&run->res->notes, xprintf("build\\pdb\\%s: a column is missing: rebuild the tables", name));
    return ok;
}

static u8 kind_key(const char *k) {
    return strcmp(k, "class") == 0       ? KEY_CLASS
           : strcmp(k, "structure") == 0 ? KEY_STRUCT
           : strcmp(k, "union") == 0     ? KEY_UNION
           : strcmp(k, "enum") == 0      ? KEY_ENUM
                                         : 0;
}

/* ---- types ----------------------------------------------------------------------------------------------------- */

bool rl_pdb_types(Run *run) {
    Pdb *p = run->pdb;
    if (p->types == LOADED) return true;
    Tsv t;
    if (!load(run, &p->types, "types.tsv",
              "the checks against the PDB's types (R1 unit copies and keywords, R7 "
              "invented type names)",
              &t))
        return false;
    bool ok = true;
    int ckind = col(&t, "kind", &ok), cname = col(&t, "name", &ok), cfwd = col(&t, "fwdref", &ok);
    if (columns_ok(run, ok, "types.tsv")) {
        for (size_t r = 0; r < t.nrows; r++) {
            u8 k = kind_key(tsv_cell(&t, r, (size_t)ckind));
            const char *name = tsv_cell(&t, r, (size_t)cname);
            if (!k || !*name || strstr(name, "<unnamed-")) continue;
            char *key = rl_name_key(name);
            u64 *v = smap_put(&p->type_kinds, key, NULL);
            *v |= strcmp(tsv_cell(&t, r, (size_t)cfwd), "1") == 0 ? (u64)k << 8 : k;
            char *er = rl_name_erased(key);
            smap_set(&p->type_erased, er, 1);
            free(er);
            free(key);
        }
        p->types = LOADED;
    }
    tsv_free(&t);
    return p->types == LOADED;
}

u32 rl_pdb_type_kinds(Run *run, const char *key) {
    if (!rl_pdb_types(run)) return 0;
    u64 *v = smap_get(&run->pdb->type_kinds, key);
    return v ? (u32)*v : 0;
}

bool rl_pdb_type_known(Run *run, const char *key, bool templated) {
    if (!rl_pdb_types(run)) return false;
    if (smap_get(&run->pdb->type_kinds, key)) return true;
    if (!templated) return false;
    char *er = rl_name_erased(key);
    bool yes = smap_get(&run->pdb->type_erased, er) != NULL;
    free(er);
    return yes;
}

/* ---- members --------------------------------------------------------------------------------------------------- */

void rl_pdb_want_owner(Run *run, const char *erased_key) { smap_set(&run->pdb->want_owner, erased_key, 1); }

/* Member name key: spaces removed, and template arguments erased (for template constructors, destructors like
 * ~Sniper2_Interpolator<float>, and member templates), except for operator punctuators (operator<, operator<<,
 * operator->, ...). */
static char *member_name_key(const char *name) {
    char *k = rl_name_key(name);
    if (str_prefix(k, "operator")) {
        char ch = k[8];
        if (ch == '<' || ch == '>' || ch == '-' || ch == '=' || ch == '!' || ch == '&' || ch == '|' || ch == '+' ||
            ch == '*' || ch == '/' || ch == '%' || ch == '^' || ch == '~' || ch == '(' || ch == '[' || ch == ',') {
            return k;
        }
    }
    char *er = rl_name_erased(k);
    free(k);
    return er;
}

bool rl_pdb_members(Run *run) {
    Pdb *p = run->pdb;
    if (p->members == LOADED) return true;
    Tsv t;
    if (!load(run, &p->members, "members.tsv", "R13 against the PDB's vtables and the member checks", &t)) return false;
    bool ok = true;
    int cowner = col(&t, "owner", &ok), ckind = col(&t, "kind", &ok), cname = col(&t, "name", &ok),
        cattr = col(&t, "attr", &ok), ctype = col(&t, "type_name", &ok);
    if (columns_ok(run, ok, "members.tsv")) {
        StrBuf k = {0};
        for (size_t r = 0; r < t.nrows; r++) {
            char *okey = rl_name_key(tsv_cell(&t, r, (size_t)cowner));
            char *er = rl_name_erased(okey);
            free(okey);
            if (!smap_get(&p->want_owner, er)) {
                free(er);
                continue;
            }
            smap_set(&p->mem_owner, er, 1);
            const char *kind = tsv_cell(&t, r, (size_t)ckind);
            char *nkey = member_name_key(tsv_cell(&t, r, (size_t)cname));
            sb_clear(&k);
            sb_printf(&k, "%s\x01%s", er, nkey);
            u64 *v = smap_put(&p->mem, sb_cstr(&k), NULL);
            *v |= 1;
            bool method = strcmp(kind, "method") == 0 || strcmp(kind, "onemethod") == 0;
            if (method && strstr(tsv_cell(&t, r, (size_t)cattr), "virtual")) *v |= 2;
            if (!method && strstr(tsv_cell(&t, r, (size_t)ctype), "volatile")) *v |= 4;
            free(nkey);
            free(er);
        }
        sb_free(&k);
        p->members = LOADED;
    }
    tsv_free(&t);
    return p->members == LOADED;
}

PdbMember rl_pdb_member(Run *run, const char *erased_owner, const char *name) {
    PdbMember m = {0};
    if (!rl_pdb_members(run) || !smap_get(&run->pdb->mem_owner, erased_owner)) return m;
    m.known = true;
    char *nkey = member_name_key(name);
    char *k = xprintf("%s\x01%s", erased_owner, nkey);
    u64 *v = smap_get(&run->pdb->mem, k);
    if (v) {
        m.has = true;
        m.virt = (*v & 2) != 0;
        m.vol = (*v & 4) != 0;
    }
    free(k);
    free(nkey);
    return m;
}

/* ---- locals ---------------------------------------------------------------------------------------------------- */

void rl_pdb_want_func(Run *run, u32 va) { umap_set(&run->pdb->want_func, va, 1); }

static bool parse_va(const char *s, u32 *va) { return str_parse_u32(s, va); }

bool rl_pdb_locals(Run *run) {
    Pdb *p = run->pdb;
    if (p->locals == LOADED) return true;
    Tsv t;
    if (!load(run, &p->locals, "locals.tsv", "the locals and parameters against the PDB", &t)) return false;
    bool ok = true;
    int cva = col(&t, "func_va", &ok), cname = col(&t, "name", &ok), cparam = col(&t, "param", &ok),
        ctype = col(&t, "type_name", &ok);
    if (columns_ok(run, ok, "locals.tsv")) {
        StrBuf k = {0};
        for (size_t r = 0; r < t.nrows; r++) {
            u32 va;
            if (!parse_va(tsv_cell(&t, r, (size_t)cva), &va) || !umap_get(&p->want_func, va)) continue;
            umap_set(&p->loc_known, va, 1);
            const char *name = tsv_cell(&t, r, (size_t)cname);
            if (!*name) continue;
            sb_clear(&k);
            sb_printf(&k, "%08X %s", va, name);
            u64 *v = smap_put(&p->loc, sb_cstr(&k), NULL);
            *v |= 1;
            if (strcmp(tsv_cell(&t, r, (size_t)cparam), "1") == 0) *v |= 2;
            if (strstr(tsv_cell(&t, r, (size_t)ctype), "volatile")) *v |= 4;
        }
        sb_free(&k);
        p->locals = LOADED;
    }
    tsv_free(&t);
    return p->locals == LOADED;
}

PdbLocal rl_pdb_local(Run *run, u32 va, const char *name) {
    PdbLocal l = {0};
    if (!rl_pdb_locals(run) || !umap_get(&run->pdb->loc_known, va)) return l;
    l.known = true;
    char *k = xprintf("%08X %s", va, name);
    u64 *v = smap_get(&run->pdb->loc, k);
    if (v) {
        l.has = true;
        l.param = (*v & 2) != 0;
        l.vol = (*v & 4) != 0;
    }
    free(k);
    return l;
}

/* ---- functions and modules ------------------------------------------------------------------------------------- */

void rl_pdb_want_class(Run *run, const char *erased_key) { smap_set(&run->pdb->want_class, erased_key, 1); }

bool rl_pdb_functions(Run *run) {
    Pdb *p = run->pdb;
    if (p->functions == LOADED) return true;
    Tsv m;
    const char *skipped = "R1's evidence that a type is shared (a unit's copy of a PDB type is then a warning)";
    if (!load(run, &p->functions, "modules.tsv", skipped, &m)) return false;
    bool ok = true;
    int cmod = col(&m, "mod", &ok), csrc = col(&m, "source", &ok);
    if (!columns_ok(run, ok, "modules.tsv")) {
        tsv_free(&m);
        return false;
    }
    for (size_t r = 0; r < m.nrows; r++) {
        u32 mod;
        if (!str_parse_u32(tsv_cell(&m, r, (size_t)cmod), &mod)) continue;
        while (p->mod_source.len <= mod) vec_push(&p->mod_source, xstrdup(""));
        free(p->mod_source.data[mod]);
        p->mod_source.data[mod] = xstrdup(tsv_cell(&m, r, (size_t)csrc));
        str_lower(p->mod_source.data[mod]);
    }
    tsv_free(&m);
    p->functions = NOT_LOADED;
    Tsv t;
    if (!load(run, &p->functions, "functions.tsv", skipped, &t)) return false;
    int ccls = col(&t, "class", &ok), cfile = col(&t, "file", &ok), cfmod = col(&t, "mod", &ok);
    if (columns_ok(run, ok, "functions.tsv")) {
        for (size_t r = 0; r < t.nrows; r++) {
            const char *cls = tsv_cell(&t, r, (size_t)ccls);
            if (!*cls) continue;
            char *key = rl_name_key(cls), *er = rl_name_erased(key);
            free(key);
            if (!smap_get(&p->want_class, er)) {
                free(er);
                continue;
            }
            bool inserted;
            u64 *idx = smap_put(&p->class_index, er, &inserted);
            if (inserted) {
                *idx = p->classes.len;
                vec_push_zero(&p->classes);
            }
            ClassFuncs *cf = &p->classes.data[*idx];
            const char *ext = path_ext(tsv_cell(&t, r, (size_t)cfile));
            if (str_ieq(ext, ".h") || str_ieq(ext, ".hpp") || str_ieq(ext, ".inl") || str_ieq(ext, ".hxx"))
                cf->header = true;
            u32 mod;
            if (str_parse_u32(tsv_cell(&t, r, (size_t)cfmod), &mod)) {
                bool have = false;
                for (size_t k = 0; k < cf->mods.len; k++) have |= cf->mods.data[k] == mod;
                if (!have) vec_push(&cf->mods, mod);
            }
            free(er);
        }
        p->functions = LOADED;
    }
    tsv_free(&t);
    return p->functions == LOADED;
}

bool rl_pdb_class_shared(Run *run, const char *erased_key, const char *unit_rel, bool *header, bool *elsewhere) {
    *header = *elsewhere = false;
    if (!rl_pdb_functions(run)) return false;
    Pdb *p = run->pdb;
    u64 *idx = smap_get(&p->class_index, erased_key);
    if (!idx) return true;
    const ClassFuncs *cf = &p->classes.data[*idx];
    *header = cf->header;
    char *tail = xprintf("\\%s", unit_rel);
    str_lower(tail);
    for (size_t k = 0; k < cf->mods.len; k++) {
        u32 mod = cf->mods.data[k];
        if (mod >= p->mod_source.len || !str_suffix(p->mod_source.data[mod], tail)) *elsewhere = true;
    }
    free(tail);
    return true;
}

/* ---- globals --------------------------------------------------------------------------------------------------- */

bool rl_pdb_globals(Run *run) {
    Pdb *p = run->pdb;
    if (p->globals == LOADED) return true;
    Tsv t;
    if (!load(run, &p->globals, "globals.tsv", "volatile globals against the PDB", &t)) return false;
    bool ok = true;
    int cname = col(&t, "name", &ok), ctype = col(&t, "type_name", &ok);
    if (columns_ok(run, ok, "globals.tsv")) {
        for (size_t r = 0; r < t.nrows; r++) {
            const char *name = tsv_cell(&t, r, (size_t)cname);
            if (!*name) continue;
            u64 *v = smap_put(&p->glob, name, NULL);
            *v |= 1;
            if (strstr(tsv_cell(&t, r, (size_t)ctype), "volatile")) *v |= 2;
        }
        p->globals = LOADED;
    }
    tsv_free(&t);
    return p->globals == LOADED;
}

bool rl_pdb_global_volatile(Run *run, const char *name, bool *known) {
    *known = false;
    if (!rl_pdb_globals(run)) return false;
    u64 *v = smap_get(&run->pdb->glob, name);
    if (!v) return false;
    *known = true;
    return (*v & 2) != 0;
}
