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
