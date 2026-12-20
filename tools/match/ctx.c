/* The context of a run (the configuration, the target, its tables) and symbol names (match.h). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <dbghelp.h>

#include <capstone/x86.h>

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
    int c_func = -1, c_kind = -1, c_off = -1, c_name = -1, c_depth = -1, c_len = -1, c_va = -1;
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
        else if (clen == 6 && memcmp(hp, "offset", 6) == 0) c_off = col;
        else if (clen == 4 && memcmp(hp, "name", 4) == 0) c_name = col;
        else if (clen == 5 && memcmp(hp, "depth", 5) == 0) c_depth = col;
        else if (clen == 6 && memcmp(hp, "length", 6) == 0) c_len = col;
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
    if (c_off > max_col) max_col = c_off;
    if (c_name > max_col) max_col = c_name;
    if (c_depth > max_col) max_col = c_depth;
    if (c_len > max_col) max_col = c_len;
    if (c_va > max_col) max_col = c_va;
    VEC(LocalStatic) list = {0};
    enum { MAX_BLK_DEPTH = 64 };
    u32 cur_func = 0;
    u32 blk_start[MAX_BLK_DEPTH] = {0}, blk_len[MAX_BLK_DEPTH] = {0};
    bool blk_valid[MAX_BLK_DEPTH] = {0};
    p = nl + 1;
    while (p < end) {
        nl = memchr(p, '\n', (size_t)(end - p));
        const char *le = nl ? nl : end;
        if (le > p && le[-1] == '\r') le--;
        /* fast filter: only inspect lines with "\tldata\t", "\tblock\t", or "\tend\t" */
        int row_kind = 0; /* 1=ldata, 2=block, 3=end */
        const char *s = p;
        while (s + 5 <= le) {
            const char *t = memchr(s, '\t', (size_t)(le - s));
            if (!t) break;
            if (t + 7 <= le && memcmp(t, "\tldata\t", 7) == 0) {
                row_kind = 1;
                break;
            }
            if (t + 7 <= le && memcmp(t, "\tblock\t", 7) == 0) {
                row_kind = 2;
                break;
            }
            if (t + 5 <= le && memcmp(t, "\tend\t", 5) == 0) {
                row_kind = 3;
                break;
            }
            s = t + 1;
        }
        if (row_kind) {
            const char *f_p = NULL, *k_p = NULL, *o_p = NULL, *n_p = NULL, *d_p = NULL, *l_p = NULL, *v_p = NULL;
            size_t f_n = 0, k_n = 0, o_n = 0, n_n = 0, d_n = 0, l_n = 0, v_n = 0;
            const char *cp = p;
            for (int ci = 0; ci <= max_col && cp <= le; ci++) {
                const char *tab = memchr(cp, '\t', (size_t)(le - cp));
                const char *ce = tab ? tab : le;
                size_t clen = (size_t)(ce - cp);
                if (ci == c_func) { f_p = cp; f_n = clen; }
                if (ci == c_kind) { k_p = cp; k_n = clen; }
                if (ci == c_off) { o_p = cp; o_n = clen; }
                if (ci == c_name) { n_p = cp; n_n = clen; }
                if (ci == c_depth) { d_p = cp; d_n = clen; }
                if (ci == c_len) { l_p = cp; l_n = clen; }
                if (ci == c_va) { v_p = cp; v_n = clen; }
                if (!tab) break;
                cp = tab + 1;
            }
            char fbuf[32];
            u32 fva = 0;
            if (f_n > 0 && f_n < sizeof fbuf) {
                memcpy(fbuf, f_p, f_n);
                fbuf[f_n] = 0;
                if (str_parse_u32(fbuf, &fva)) {
                    if (fva != cur_func) {
                        cur_func = fva;
                        memset(blk_valid, 0, sizeof blk_valid);
                    }
                    u32 depth = 0;
                    if (d_n > 0 && d_n < sizeof fbuf) {
                        memcpy(fbuf, d_p, d_n);
                        fbuf[d_n] = 0;
                        str_parse_u32(fbuf, &depth);
                    }
                    if (k_n == 5 && memcmp(k_p, "block", 5) == 0) {
                        u32 boff = 0, blen = 0;
                        if (o_n > 0 && o_n < sizeof fbuf) {
                            memcpy(fbuf, o_p, o_n);
                            fbuf[o_n] = 0;
                            str_parse_u32(fbuf, &boff);
                        }
                        if (l_n > 0 && l_n < sizeof fbuf) {
                            memcpy(fbuf, l_p, l_n);
                            fbuf[l_n] = 0;
                            str_parse_u32(fbuf, &blen);
                        }
                        if (depth < MAX_BLK_DEPTH) {
                            blk_start[depth] = boff;
                            blk_len[depth] = blen;
                            blk_valid[depth] = true;
                        }
                    } else if (k_n == 3 && memcmp(k_p, "end", 3) == 0) {
                        if (depth < MAX_BLK_DEPTH) blk_valid[depth] = false;
                    } else if (k_n == 5 && memcmp(k_p, "ldata", 5) == 0 && n_n > 0 && v_n > 0 && v_n < sizeof fbuf) {
                        memcpy(fbuf, v_p, v_n);
                        fbuf[v_n] = 0;
                        u32 dva = 0;
                        if (str_parse_u32(fbuf, &dva)) {
                            u32 bs = 0, bl = 0;
                            if (depth > 0 && depth - 1 < MAX_BLK_DEPTH && blk_valid[depth - 1]) {
                                bs = blk_start[depth - 1];
                                bl = blk_len[depth - 1];
                            }
                            u32 ord = 1;
                            for (size_t j = list.len; j-- > 0 && list.data[j].func_va == fva;) {
                                if (strlen(list.data[j].name) == n_n && memcmp(list.data[j].name, n_p, n_n) == 0) {
                                    ord = list.data[j].ordinal + 1;
                                    break;
                                }
                            }
                            LocalStatic ls = {fva, dva, xstrndup(n_p, n_n), depth, bs, bl, ord};
                            vec_push(&list, ls);
                        }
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

static u32 cv_prim_size(u32 ti) {
    u32 mode = ti & 0xFF00u;
    if (mode == 0x0600u) return 8;
    if (mode >= 0x0400u) return 4;
    switch (ti & 0xFFu) {
        case 0x10: case 0x20: case 0x30: case 0x70: return 1;
        case 0x11: case 0x21: case 0x31: case 0x71: case 0x72: case 0x73: return 2;
        case 0x12: case 0x22: case 0x32: case 0x40: case 0x74: case 0x75: return 4;
        case 0x13: case 0x23: case 0x33: case 0x41: case 0x76: case 0x77: return 8;
        case 0x14: case 0x24: case 0x43: case 0x78: case 0x79: return 16;
        default: return 4;
    }
}

static void load_type_sizes(const char *dir, U32Map *out) {
    char *path = path_join(dir, "types.tsv");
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
    int c_ti = -1, c_sz = -1;
    const char *hp = p;
    if (hp + 2 <= nl && hp[0] == '#' && hp[1] == ' ') hp += 2;
    int col = 0;
    while (hp < nl) {
        const char *tab = memchr(hp, '\t', (size_t)(nl - hp));
        const char *ce = tab ? tab : nl;
        size_t clen = (size_t)(ce - hp);
        if (clen && hp[clen - 1] == '\r') clen--;
        if (clen == 6 && memcmp(hp, "ti_hex", 6) == 0) c_ti = col;
        else if (clen == 4 && memcmp(hp, "size", 4) == 0) c_sz = col;
        col++;
        if (!tab) break;
        hp = tab + 1;
    }
    if (c_ti < 0 || c_sz < 0) {
        free(data);
        return;
    }
    int max_col = c_ti > c_sz ? c_ti : c_sz;
    p = nl + 1;
    while (p < end) {
        nl = memchr(p, '\n', (size_t)(end - p));
        const char *le = nl ? nl : end;
        if (le > p && le[-1] == '\r') le--;
        const char *ti_p = NULL, *sz_p = NULL;
        size_t ti_n = 0, sz_n = 0;
        const char *cp = p;
        for (int ci = 0; ci <= max_col && cp <= le; ci++) {
            const char *tab = memchr(cp, '\t', (size_t)(le - cp));
            const char *ce = tab ? tab : le;
            size_t clen = (size_t)(ce - cp);
            if (ci == c_ti) { ti_p = cp; ti_n = clen; }
            if (ci == c_sz) { sz_p = cp; sz_n = clen; }
            if (!tab) break;
            cp = tab + 1;
        }
        if (ti_n > 0 && sz_n > 0 && ti_n < 24 && sz_n < 24) {
            char tbuf[24], sbuf[24];
            memcpy(tbuf, ti_p, ti_n);
            tbuf[ti_n] = 0;
            memcpy(sbuf, sz_p, sz_n);
            sbuf[sz_n] = 0;
            u32 ti = 0, sz = 0;
            if (str_parse_u32(tbuf, &ti) && str_parse_u32(sbuf, &sz) && sz > 0) umap_set(out, ti, sz);
        }
        p = nl ? nl + 1 : end;
    }
    free(data);
}

void ctx_load_frame_locals(Ctx *c) {
    if (c->frame_locals_loaded || !c->have_tabs || !c->tabs.dir) return;
    c->frame_locals_loaded = true;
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
    int c_func = -1, c_kind = -1, c_off = -1, c_reg = -1, c_ti = -1;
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
        else if (clen == 6 && memcmp(hp, "offset", 6) == 0) c_off = col;
        else if (clen == 8 && memcmp(hp, "register", 8) == 0) c_reg = col;
        else if (clen == 8 && memcmp(hp, "type_hex", 8) == 0) c_ti = col;
        col++;
        if (!tab) break;
        hp = tab + 1;
    }
    if (c_func < 0 || c_kind < 0 || c_off < 0) {
        free(data);
        return;
    }
    U32Map type_sizes = {0};
    load_type_sizes(c->tabs.dir, &type_sizes);
    int max_col = c_func;
    if (c_kind > max_col) max_col = c_kind;
    if (c_off > max_col) max_col = c_off;
    if (c_reg > max_col) max_col = c_reg;
    if (c_ti > max_col) max_col = c_ti;
    VEC(FrameLocal) list = {0};
    p = nl + 1;
    while (p < end) {
        nl = memchr(p, '\n', (size_t)(end - p));
        const char *le = nl ? nl : end;
        if (le > p && le[-1] == '\r') le--;
        const char *f_p = NULL, *k_p = NULL, *o_p = NULL, *r_p = NULL, *t_p = NULL;
        size_t f_n = 0, k_n = 0, o_n = 0, r_n = 0, t_n = 0;
        const char *cp = p;
        for (int ci = 0; ci <= max_col && cp <= le; ci++) {
            const char *tab = memchr(cp, '\t', (size_t)(le - cp));
            const char *ce = tab ? tab : le;
            size_t clen = (size_t)(ce - cp);
            if (ci == c_func) { f_p = cp; f_n = clen; }
            if (ci == c_kind) { k_p = cp; k_n = clen; }
            if (ci == c_off) { o_p = cp; o_n = clen; }
            if (ci == c_reg) { r_p = cp; r_n = clen; }
            if (ci == c_ti) { t_p = cp; t_n = clen; }
            if (!tab) break;
            cp = tab + 1;
        }
        u16 reg = 0;
        bool is_cookie = false;
        if (k_n == 5 && memcmp(k_p, "bprel", 5) == 0) {
            reg = X86_REG_EBP;
        } else if (k_n == 6 && memcmp(k_p, "regrel", 6) == 0) {
            if (r_n == 3 && memcmp(r_p, "ebp", 3) == 0) reg = X86_REG_EBP;
            else if (r_n == 3 && memcmp(r_p, "esp", 3) == 0) reg = X86_REG_ESP;
            else if (r_n == 3 && memcmp(r_p, "ebx", 3) == 0) reg = X86_REG_EBX;
        } else if (k_n == 11 && memcmp(k_p, "framecookie", 11) == 0) {
            reg = X86_REG_EBP;
            is_cookie = true;
        }
        if (reg && f_n > 0 && o_n > 0 && f_n < 24 && o_n < 24) {
            char fbuf[24], obuf[24];
            memcpy(fbuf, f_p, f_n);
            fbuf[f_n] = 0;
            memcpy(obuf, o_p, o_n);
            obuf[o_n] = 0;
            u32 fva = 0;
            i64 off = 0;
            if (str_parse_u32(fbuf, &fva) && str_parse_i64(obuf, &off)) {
                u32 sz = 4;
                if (!is_cookie && t_n > 0 && t_n < 24) {
                    char tbuf[24];
                    memcpy(tbuf, t_p, t_n);
                    tbuf[t_n] = 0;
                    u32 ti = 0;
                    if (str_parse_u32(tbuf, &ti)) {
                        if (ti < 0x1000u) {
                            sz = cv_prim_size(ti);
                        } else {
                            const u64 *v = umap_get(&type_sizes, ti);
                            if (v && *v > 0) sz = (u32)*v;
                        }
                    }
                }
                if (!sz) sz = 1;
                FrameLocal fl = {fva, reg, (i32)off, sz};
                vec_push(&list, fl);
            }
        }
        p = nl ? nl + 1 : end;
    }
    umap_free(&type_sizes);
    free(data);
    c->frame_locals = list.data;
    c->nframe_locals = list.len;
    for (size_t i = 0; i < c->nframe_locals; i++) {
        bool inserted = false;
        u64 *first = umap_put(&c->frame_locals_first, c->frame_locals[i].func_va, &inserted);
        if (inserted) *first = i;
    }
}

static bool parse_u32_span(const char *s, size_t n, u32 *out) {
    if (!n) return false;
    u64 v = 0;
    if (n > 2 && s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {
        for (size_t i = 2; i < n; i++) {
            unsigned char ch = (unsigned char)s[i];
            u32 d = (ch >= '0' && ch <= '9')   ? (u32)(ch - '0')
                    : (ch >= 'a' && ch <= 'f') ? (u32)(ch - 'a' + 10)
                    : (ch >= 'A' && ch <= 'F') ? (u32)(ch - 'A' + 10)
                                               : 16u;
            if (d > 15u) return false;
            v = (v << 4) | d;
            if (v > UINT32_MAX) return false;
        }
    } else {
        for (size_t i = 0; i < n; i++) {
            unsigned char ch = (unsigned char)s[i];
            if (ch < '0' || ch > '9') return false;
            v = v * 10u + (u32)(ch - '0');
            if (v > UINT32_MAX) return false;
        }
    }
    *out = (u32)v;
    return true;
}

typedef struct {
    u32 func_va;
    u32 offset;
    u32 line;
    u32 order;
} PdbLineSort;

static int cmp_pdb_line_sort(const void *a, const void *b) {
    const PdbLineSort *x = a, *y = b;
    if (x->func_va != y->func_va) return x->func_va < y->func_va ? -1 : 1;
    if (x->offset != y->offset) return x->offset < y->offset ? -1 : 1;
    return x->order < y->order ? -1 : x->order > y->order ? 1 : 0;
}

void ctx_load_pdb_lines(Ctx *c) {
    if (c->pdb_lines_loaded || !c->have_tabs || !c->tabs.dir) return;
    c->pdb_lines_loaded = true;
    char *path = path_join(c->tabs.dir, "lines.tsv");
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
    int c_func = -1, c_off = -1, c_line = -1;
    const char *hp = p;
    if (hp + 2 <= nl && hp[0] == '#' && hp[1] == ' ') hp += 2;
    int col = 0;
    while (hp < nl) {
        const char *tab = memchr(hp, '\t', (size_t)(nl - hp));
        const char *ce = tab ? tab : nl;
        size_t clen = (size_t)(ce - hp);
        if (clen && hp[clen - 1] == '\r') clen--;
        if (clen == 7 && memcmp(hp, "func_va", 7) == 0) c_func = col;
        else if (clen == 6 && memcmp(hp, "offset", 6) == 0) c_off = col;
        else if (clen == 4 && memcmp(hp, "line", 4) == 0) c_line = col;
        col++;
        if (!tab) break;
        hp = tab + 1;
    }
    if (c_func < 0 || c_off < 0 || c_line < 0) {
        free(data);
        return;
    }
    c->have_pdb_lines = true;
    int max_col = c_func;
    if (c_off > max_col) max_col = c_off;
    if (c_line > max_col) max_col = c_line;
    VEC(PdbLineRec) list = {0};
    bool need_sort = false;
    u32 prev_fva = 0, prev_off = 0;
    bool have_prev = false;
    p = nl + 1;
    while (p < end) {
        nl = memchr(p, '\n', (size_t)(end - p));
        const char *le = nl ? nl : end;
        if (le > p && le[-1] == '\r') le--;
        const char *f_p = NULL, *o_p = NULL, *l_p = NULL;
        size_t f_n = 0, o_n = 0, l_n = 0;
        const char *cp = p;
        for (int ci = 0; ci <= max_col && cp <= le; ci++) {
            const char *tab = memchr(cp, '\t', (size_t)(le - cp));
            const char *ce = tab ? tab : le;
            size_t clen = (size_t)(ce - cp);
            if (ci == c_func) { f_p = cp; f_n = clen; }
            if (ci == c_off) { o_p = cp; o_n = clen; }
            if (ci == c_line) { l_p = cp; l_n = clen; }
            if (!tab) break;
            cp = tab + 1;
        }
        u32 fva = 0, off = 0, lno = 0;
        if (f_n && o_n && l_n && parse_u32_span(f_p, f_n, &fva) && parse_u32_span(o_p, o_n, &off) &&
            parse_u32_span(l_p, l_n, &lno)) {
            if (have_prev && (fva < prev_fva || (fva == prev_fva && off < prev_off))) need_sort = true;
            prev_fva = fva;
            prev_off = off;
            have_prev = true;
            PdbLineRec rec = {fva, off, lno};
            vec_push(&list, rec);
        }
        p = nl ? nl + 1 : end;
    }
    free(data);
    if (need_sort && list.len > 1) {
        PdbLineSort *tmp = xmalloc(list.len * sizeof *tmp);
        for (size_t i = 0; i < list.len; i++) {
            tmp[i] = (PdbLineSort){list.data[i].func_va, list.data[i].offset, list.data[i].line, (u32)i};
        }
        qsort(tmp, list.len, sizeof *tmp, cmp_pdb_line_sort);
        for (size_t i = 0; i < list.len; i++) {
            list.data[i] = (PdbLineRec){tmp[i].func_va, tmp[i].offset, tmp[i].line};
        }
        free(tmp);
    }
    c->pdb_lines = list.data;
    c->npdb_lines = list.len;
    for (size_t i = 0; i < c->npdb_lines;) {
        u32 fva = c->pdb_lines[i].func_va;
        size_t j = i + 1;
        while (j < c->npdb_lines && c->pdb_lines[j].func_va == fva) j++;
        umap_set(&c->pdb_lines_first, fva, i);
        umap_set(&c->pdb_lines_count, fva, j - i);
        i = j;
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
    umap_free(&c->mod_has_unit);
    for (size_t i = 0; i < c->nlocal_statics; i++) free(c->local_statics[i].name);
    free(c->local_statics);
    umap_free(&c->local_statics_first);
    free(c->frame_locals);
    umap_free(&c->frame_locals_first);
    free(c->pdb_lines);
    umap_free(&c->pdb_lines_first);
    umap_free(&c->pdb_lines_count);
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
