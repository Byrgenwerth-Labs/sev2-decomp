/* The context of a run (the configuration, the target, its tables) and symbol names (match.h). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <dbghelp.h>

#include "match.h"
#include "sev2/fs.h"

bool ctx_open(Ctx *c, bool need_target) {
    memset(c, 0, sizeof *c);
    c->root = sev2_root();
    if (!c->root) return false;
    c->src_dir = path_join(c->root, "src");
    c->build_dir = path_join(c->root, "build");
    if (!config_load(&c->local, "local.json")) return false;
    const char *vc9 = config_str(&c->local, "vc9");
    if (!vc9) return false;
    c->vc9 = xstrdup(vc9);
    if (!pathmap_load_default(&c->paths)) return false;
    if (!pdbtab_load(&c->tabs, NULL, PDBTAB_ALL)) return false;
    c->have_tabs = true;
    for (size_t i = 0; i < c->tabs.nglobals; i++) {
        const PdbGlobal *g = &c->tabs.globals[i];
        if (g->has_func || !*g->name || g->mod < 0 || strcmp(g->kind, "ldata") != 0) continue;
        (*smap_put(&c->ldata_modules, g->name, NULL))++;
    }
    for (size_t i = 0; i < c->tabs.nthunks; i++) {
        const PdbThunk *th = &c->tabs.thunks[i];
        bool inserted = false;
        u64 *first = umap_put(&c->ilt_first, th->target, &inserted);
        if (inserted) *first = th->va;
        (*umap_put(&c->ilt_count, th->target, NULL))++;
    }
    if (need_target) {
        const char *exe = config_str(&c->local, "exe");
        if (!exe || !pe_load(&c->pe, exe)) return false;
        c->have_pe = true;
        if (!pe_relocs(&c->pe, &c->relocs)) return false;
        if (!pe_imports(&c->pe, &c->imports, &c->nimports)) return false;
        for (size_t i = 0; i < c->nimports; i++) {
            umap_set(&c->import_by_iat, c->pe.image_base + c->imports[i].iat_rva, i);
        }
    }
    c->dis = dis_open();
    return true;
}

void ctx_load_local_statics(Ctx *c) {
    if (c->local_statics_loaded || !c->have_tabs || !c->tabs.dir) return;
    c->local_statics_loaded = true;
    char *path = path_join(c->tabs.dir, "locals.tsv");
    if (!fs_is_file(path)) {
        free(path);
        return;
    }
    u8 *data = NULL;
    size_t size = 0;
    if (!fs_read(path, &data, &size)) {
        free(path);
        return;
    }
    free(path);
    const char *p = (const char *)data, *end = p + size;
    const char *nl = memchr(p, '\n', (size_t)(end - p));
    if (!nl) {
        free(data);
        return;
    }
    /* parse header columns (# func_va\tkind\t...) */
    int c_func = -1, c_kind = -1, c_name = -1, c_va = -1;
    const char *hp = p;
    if (hp + 2 <= nl && hp[0] == '#' && hp[1] == ' ') hp += 2;
    int col = 0;
    while (hp < nl) {
        const char *tab = memchr(hp, '\t', (size_t)(nl - hp));
        const char *ce = tab ? tab : nl;
        size_t clen = (size_t)(ce - hp);
        if (clen && hp[clen - 1] == '\r') clen--;
        if (clen == 7 && memcmp(hp, "func_va", 7) == 0) c_func = col;
        else if (clen == 4 && memcmp(hp, "kind", 4) == 0) c_kind = col;
        else if (clen == 4 && memcmp(hp, "name", 4) == 0) c_name = col;
        else if (clen == 2 && memcmp(hp, "va", 2) == 0) c_va = col;
        col++;
        if (!tab) break;
        hp = tab + 1;
    }
    if (c_func < 0 || c_kind < 0 || c_name < 0 || c_va < 0) {
        free(data);
        return;
    }
    int max_col = c_func;
    if (c_kind > max_col) max_col = c_kind;
    if (c_name > max_col) max_col = c_name;
    if (c_va > max_col) max_col = c_va;
    VEC(LocalStatic) list = {0};
    p = nl + 1;
    while (p < end) {
        nl = memchr(p, '\n', (size_t)(end - p));
        const char *le = nl ? nl : end;
        if (le > p && le[-1] == '\r') le--;
        /* fast filter: skip lines without "\tldata\t" */
        bool has_ldata = false;
        const char *s = p;
        while (s + 7 <= le) {
            const char *t = memchr(s, '\t', (size_t)(le - s));
            if (!t || t + 7 > le) break;
            if (memcmp(t, "\tldata\t", 7) == 0) {
                has_ldata = true;
                break;
            }
            s = t + 1;
        }
        if (has_ldata) {
            const char *f_p = NULL, *k_p = NULL, *n_p = NULL, *v_p = NULL;
            size_t f_n = 0, k_n = 0, n_n = 0, v_n = 0;
            const char *cp = p;
            for (int ci = 0; ci <= max_col && cp <= le; ci++) {
                const char *tab = memchr(cp, '\t', (size_t)(le - cp));
                const char *ce = tab ? tab : le;
                size_t clen = (size_t)(ce - cp);
                if (ci == c_func) { f_p = cp; f_n = clen; }
                if (ci == c_kind) { k_p = cp; k_n = clen; }
                if (ci == c_name) { n_p = cp; n_n = clen; }
                if (ci == c_va) { v_p = cp; v_n = clen; }
                if (!tab) break;
                cp = tab + 1;
            }
            if (k_n == 5 && memcmp(k_p, "ldata", 5) == 0 && n_n > 0 && f_n > 0 && v_n > 0) {
                char fbuf[32], vbuf[32];
                if (f_n < sizeof fbuf && v_n < sizeof vbuf) {
                    memcpy(fbuf, f_p, f_n);
                    fbuf[f_n] = 0;
                    memcpy(vbuf, v_p, v_n);
                    vbuf[v_n] = 0;
                    u32 fva = 0, dva = 0;
                    if (str_parse_u32(fbuf, &fva) && str_parse_u32(vbuf, &dva)) {
                        LocalStatic ls = {fva, dva, xstrndup(n_p, n_n)};
                        vec_push(&list, ls);
                    }
                }
            }
        }
        p = nl ? nl + 1 : end;
    }
    free(data);
    c->local_statics = list.data;
    c->nlocal_statics = list.len;
    for (size_t i = 0; i < c->nlocal_statics; i++) {
        bool inserted = false;
        u64 *first = umap_put(&c->local_statics_first, c->local_statics[i].func_va, &inserted);
        if (inserted) *first = i;
    }
}

void ctx_close(Ctx *c) {
    free(c->src_dir);
    free(c->build_dir);
    config_free(&c->local);
    free(c->vc9);
    pathmap_free(&c->paths);
    if (c->have_tabs) pdbtab_free(&c->tabs);
    smap_free(&c->ldata_modules);
    umap_free(&c->ilt_first);
    umap_free(&c->ilt_count);
    for (size_t i = 0; i < c->nlocal_statics; i++) free(c->local_statics[i].name);
    free(c->local_statics);
    umap_free(&c->local_statics_first);
    if (c->have_pe) {
        pe_relocs_free(&c->relocs);
        pe_imports_free(c->imports, c->nimports);
        umap_free(&c->import_by_iat);
        pe_free(&c->pe);
    }
    if (c->dis) dis_close(c->dis);
    memset(c, 0, sizeof *c);
}

/* ---- names ----------------------------------------------------------------------------------------------------- */

/* UnDecorateSymbolName is not thread-safe; the tool calls it from one thread. */
static char *undname(const char *decorated, DWORD flags) {
    char buf[4096];
    DWORD n = UnDecorateSymbolName(decorated, buf, (DWORD)sizeof buf, flags);
    if (!n || n >= sizeof buf) return NULL;
    return xstrdup(buf);
}

char *undecorate_name(const char *decorated) {
    if (decorated[0] == '?') {
        char *r = undname(decorated, UNDNAME_NAME_ONLY);
        return r ? r : xstrdup(decorated);
    }
    /* C names: _cdecl, _stdcall@N, @fastcall@N */
    const char *s = decorated;
    if (*s == '_' || *s == '@') s++;
    const char *at = strrchr(s, '@');
    if (at && at != s) {
        const char *d = at + 1;
        while (*d >= '0' && *d <= '9') d++;
        if (!*d && d != at + 1) return xstrndup(s, (size_t)(at - s));
    }
    return xstrdup(s);
}

char *undecorate_full(const char *decorated) {
    if (decorated[0] != '?') return undecorate_name(decorated);
    char *r = undname(decorated, UNDNAME_COMPLETE);
    return r ? r : xstrdup(decorated);
}
