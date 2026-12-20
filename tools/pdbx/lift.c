/* lift: VC9 -Od -RTC1 -ZI x86 machine code lifter to C++ body drafts (docs/pdbx.md).
 *
 * Uses the vendored Capstone disassembler (sev2/disasm.h) and the PDB tables (functions, locals, lines, types,
 * members, globals, publics, thunks, vtables) plus the target PE image (code bytes, base relocations, imports,
 * string and floating-point literals).
 *
 * Honesty invariant: instructions that are not cleanly recognised are never guessed -- they are emitted as
 * `// unrec +0xOFFSET: ...` comments on their original source line and counted in `insn_unrec`. */
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <capstone/x86.h>

#include "pdbx.h"
#include "sev2/disasm.h"
#include "sev2/fs.h"

/* ---- numeric helpers -------------------------------------------------------------------------------------------- */

static u64 u64_cell(const char *s) {
    u64 v = 0;
    if (*s && !str_parse_u64(s, &v)) v = 0;
    return v;
}

static i64 i64_cell(const char *s) {
    i64 v = 0;
    if (*s && !str_parse_i64(s, &v)) v = 0;
    return v;
}

static u32 rd32(const u8 *p) { return (u32)p[0] | (u32)p[1] << 8 | (u32)p[2] << 16 | (u32)p[3] << 24; }

static u64 rd64(const u8 *p) { return (u64)rd32(p) | ((u64)rd32(p + 4) << 32); }

static const char *last_comp(const char *s) {
    const char *last = s;
    int angle = 0;
    for (const char *q = s; *q; q++) {
        if (*q == '<') angle++;
        else if (*q == '>' && angle > 0) angle--;
        else if (!angle && q[0] == ':' && q[1] == ':') last = q + 2;
    }
    return last;
}

static bool same_base_ident(const char *a, const char *b) {
    size_t na = strcspn(a, "<"), nb = strcspn(b, "<");
    return na == nb && strncmp(a, b, na) == 0;
}

/* ---- cached type metadata (from types.tsv) ---------------------------------------------------------------------- */

typedef enum {
    TK_UNKNOWN = 0,
    TK_CLASS,
    TK_STRUCT,
    TK_UNION,
    TK_ENUM,
    TK_POINTER,
    TK_MODIFIER,
    TK_ARRAY,
    TK_BITFIELD,
    TK_PROC,
    TK_MFUNC,
    TK_ARGLIST,
    TK_OTHER,
} TyKind;

typedef struct {
    bool parsed;
    TyKind kind;
    bool is_ref;
    bool is_const;
    bool fwdref;
    u32 size;
    u32 target_ti;   /* modifier->type, pointer->pointee, array->elem, bitfield->type, proc->ret */
    u32 class_ti;    /* mfunction->class */
    u32 args_ti;     /* proc/mfunction->args */
    u32 complete_ti; /* fwdref->complete_hex */
    u16 nparams;
    u8 bitpos, bitlen;
    const char *name;
    const char *callconv; /* "__cdecl", "__thiscall", "__stdcall", "__fastcall" */
} TypeInfo;

typedef struct {
    u32 va, size, row;
} GlobRange;

typedef struct {
    u32 va, row;
} VaRow;

struct LiftCtx {
    Tables *ts;
    Pe pe;
    PeRelocs relocs;
    PeImport *imports;
    size_t nimports;
    U32Map import_by_iat;
    Disasm *dis;

    /* table pointers + column caches */
    const Tsv *t_func, *t_mod, *t_loc, *t_line, *t_type, *t_mem, *t_glob, *t_pub, *t_thunk, *t_vt;
    int cf_va, cf_size, cf_kind, cf_name, cf_mangled, cf_mod, cf_file, cf_line, cf_end, cf_type, cf_dbg_s, cf_dbg_e,
        cf_cc, cf_ret, cf_nparams, cf_cls, cf_method, cf_sig;
    int cl_fva, cl_kind, cl_off, cl_reg, cl_type, cl_name, cl_depth, cl_len, cl_decl, cl_va, cl_param;
    int cln_fva, cln_off, cln_line, cln_file;
    int ct_ti, ct_kind, ct_name, ct_size, ct_fwd, ct_detail, ct_complete;
    int cm_owner_ti, cm_owner, cm_kind, cm_off, cm_type, cm_tname, cm_name, cm_attr, cm_vtoff, cm_bitpos, cm_bitlen;
    int cg_va, cg_kind, cg_name, cg_type, cg_size, cg_fva, cg_mod, cg_cmod;
    int cp_va, cp_name, cp_und;
    int cv_va, cv_cls, cv_slot, cv_tva, cv_tname;

    /* fast indexes */
    U32Map func_by_va;      /* va -> functions.tsv row */
    U32Map thunk_target;    /* thunk va -> target va */
    U32Map glob_by_va;      /* va -> globals.tsv row (named) */
    U32Map pub_by_va;       /* va -> publics.tsv row */
    U32Map vtable_by_va;    /* va -> first vtables.tsv row */
    U32Map members_by_ti;   /* owner_ti -> (first << 32) | count */
    U32Map mfunc_owner_ti;  /* method/onemethod type_hex -> unique owner_ti (UINT64_MAX if ambiguous) */
    U32Map locals_by_fva;   /* func_va -> (first << 32) | count */
    U32Map lines_by_fva;    /* func_va -> (first << 32) | count */
    StrMap class_ti_by_name;/* UDT name -> latest complete ti */
    StrMap multi_cands;     /* multi-def UDT name -> index + 1 into multi_cand_vecs */
    VEC(U32Vec) multi_cand_vecs; /* complete TIs per multi-def UDT name */
    size_t nmods;
    u32 *mod_func_off, *mod_func_rows; /* CSR: functions.tsv rows per module */
    u32 *mod_glob_off, *mod_glob_rows; /* CSR: globals.tsv rows per module */
    i32 cached_mod;         /* module whose overrides are loaded in mod_class_ti (-1: none) */
    StrMap mod_class_ti;    /* multi-def UDT name -> complete ti for cached_mod */
    GlobRange *glob_ranges;
    size_t nglob_ranges;

    u32 type_first_ti;
    TypeInfo *types;
    size_t ntypes;
};

static int cmp_glob_range(const void *a, const void *b) {
    const GlobRange *x = a, *y = b;
    if (x->va != y->va) return x->va < y->va ? -1 : 1;
    return x->size > y->size ? -1 : x->size < y->size ? 1 : 0;
}

static void build_group_map(const Tsv *t, int col_hex, U32Map *out) {
    size_t r = 0;
    while (r < t->nrows) {
        u32 key = (u32)u64_cell(tsv_cell(t, r, (size_t)col_hex));
        size_t start = r++;
        while (r < t->nrows && (u32)u64_cell(tsv_cell(t, r, (size_t)col_hex)) == key) r++;
        if (key) {
            bool ins;
            u64 *v = umap_put(out, key, &ins);
            if (ins) *v = ((u64)start << 32) | (u64)(r - start);
        }
    }
}

LiftCtx *lift_open(Tables *ts) {
    if (!ts->exe || !*ts->exe) fatal("pdbx lift: target exe path is required (--exe or config/local.json)");
    LiftCtx *lc = xcalloc(1, sizeof *lc);
    lc->ts = ts;
    if (!pe_load(&lc->pe, ts->exe)) fatal("pdbx lift: %s", err_msg());
    if (!pe_relocs(&lc->pe, &lc->relocs)) fatal("pdbx lift: %s", err_msg());
    if (!pe_imports(&lc->pe, &lc->imports, &lc->nimports)) fatal("pdbx lift: %s", err_msg());
    for (size_t i = 0; i < lc->nimports; i++) {
        umap_set(&lc->import_by_iat, lc->pe.image_base + lc->imports[i].iat_rva, i);
    }
    lc->dis = dis_open();

    lc->t_func = tables_get(ts, T_FUNCTIONS);
    lc->t_mod = tables_get(ts, T_MODULES);
    lc->t_loc = tables_get(ts, T_LOCALS);
    lc->t_line = tables_get(ts, T_LINES);
    lc->t_type = tables_get(ts, T_TYPES);
    lc->t_mem = tables_get(ts, T_MEMBERS);
    lc->t_glob = tables_get(ts, T_GLOBALS);
    lc->t_pub = tables_get(ts, T_PUBLICS);
    lc->t_thunk = tables_get(ts, T_THUNKS);
    lc->t_vt = tables_get(ts, T_VTABLES);

    lc->cf_va = tcol(lc->t_func, "va");
    lc->cf_size = tcol(lc->t_func, "size");
    lc->cf_kind = tcol(lc->t_func, "kind");
    lc->cf_name = tcol(lc->t_func, "name");
    lc->cf_mangled = tcol(lc->t_func, "mangled");
    lc->cf_mod = tcol(lc->t_func, "mod");
    lc->cf_file = tcol(lc->t_func, "file");
    lc->cf_line = tcol(lc->t_func, "line");
    lc->cf_end = tcol(lc->t_func, "end_line");
    lc->cf_type = tcol(lc->t_func, "type_hex");
    lc->cf_dbg_s = tcol(lc->t_func, "dbg_start");
    lc->cf_dbg_e = tcol(lc->t_func, "dbg_end");
    lc->cf_cc = tcol(lc->t_func, "callconv");
    lc->cf_ret = tcol(lc->t_func, "ret_type");
    lc->cf_nparams = tcol(lc->t_func, "nparams");
    lc->cf_cls = tcol(lc->t_func, "class");
    lc->cf_method = tcol(lc->t_func, "method");
    lc->cf_sig = tcol(lc->t_func, "sig");

    lc->cl_fva = tcol(lc->t_loc, "func_va");
    lc->cl_kind = tcol(lc->t_loc, "kind");
    lc->cl_off = tcol(lc->t_loc, "offset");
    lc->cl_reg = tcol(lc->t_loc, "register");
    lc->cl_type = tcol(lc->t_loc, "type_hex");
    lc->cl_name = tcol(lc->t_loc, "name");
    lc->cl_depth = tcol(lc->t_loc, "depth");
    lc->cl_len = tcol(lc->t_loc, "length");
    lc->cl_decl = tcol(lc->t_loc, "decl");
    lc->cl_va = tcol(lc->t_loc, "va");
    lc->cl_param = tcol(lc->t_loc, "param");

    lc->cln_fva = tcol(lc->t_line, "func_va");
    lc->cln_off = tcol(lc->t_line, "offset");
    lc->cln_line = tcol(lc->t_line, "line");
    lc->cln_file = tcol(lc->t_line, "file");

    lc->ct_ti = tcol(lc->t_type, "ti_hex");
    lc->ct_kind = tcol(lc->t_type, "kind");
    lc->ct_name = tcol(lc->t_type, "name");
    lc->ct_size = tcol(lc->t_type, "size");
    lc->ct_fwd = tcol(lc->t_type, "fwdref");
    lc->ct_detail = tcol(lc->t_type, "detail");
    lc->ct_complete = tcol(lc->t_type, "complete_hex");

    lc->cm_owner_ti = tcol(lc->t_mem, "owner_ti_hex");
    lc->cm_owner = tcol(lc->t_mem, "owner");
    lc->cm_kind = tcol(lc->t_mem, "kind");
    lc->cm_off = tcol(lc->t_mem, "offset");
    lc->cm_type = tcol(lc->t_mem, "type_hex");
    lc->cm_tname = tcol(lc->t_mem, "type_name");
    lc->cm_name = tcol(lc->t_mem, "name");
    lc->cm_attr = tcol(lc->t_mem, "attr");
    lc->cm_vtoff = tcol(lc->t_mem, "vtoff");
    lc->cm_bitpos = tcol(lc->t_mem, "bitpos");
    lc->cm_bitlen = tcol(lc->t_mem, "bitlen");

    lc->cg_va = tcol(lc->t_glob, "va");
    lc->cg_kind = tcol(lc->t_glob, "kind");
    lc->cg_name = tcol(lc->t_glob, "name");
    lc->cg_type = tcol(lc->t_glob, "type_hex");
    lc->cg_size = tcol(lc->t_glob, "size");
    lc->cg_fva = tcol(lc->t_glob, "func_va");
    lc->cg_mod = tcol(lc->t_glob, "mod");
    lc->cg_cmod = tcol(lc->t_glob, "contrib_mod");

    lc->cp_va = tcol(lc->t_pub, "va");
    lc->cp_name = tcol(lc->t_pub, "name");
    lc->cp_und = tcol(lc->t_pub, "undecorated");

    lc->cv_va = tcol(lc->t_vt, "va");
    lc->cv_cls = tcol(lc->t_vt, "class");
    lc->cv_slot = tcol(lc->t_vt, "slot");
    lc->cv_tva = tcol(lc->t_vt, "target_va");
    lc->cv_tname = tcol(lc->t_vt, "target_name");

    /* index functions */
    for (size_t r = 0; r < lc->t_func->nrows; r++) {
        u32 va = (u32)u64_cell(tsv_cell(lc->t_func, r, (size_t)lc->cf_va));
        if (!va) continue;
        bool ins;
        u64 *v = umap_put(&lc->func_by_va, va, &ins);
        if (ins) *v = r;
        else if (strcmp(tsv_cell(lc->t_func, *v, (size_t)lc->cf_kind), "thunk") == 0 &&
                 strcmp(tsv_cell(lc->t_func, r, (size_t)lc->cf_kind), "thunk") != 0)
            *v = r;
    }

    /* index thunks */
    int cth_va = tcol(lc->t_thunk, "va"), cth_tgt = tcol(lc->t_thunk, "target_va");
    for (size_t r = 0; r < lc->t_thunk->nrows; r++) {
        u32 va = (u32)u64_cell(tsv_cell(lc->t_thunk, r, (size_t)cth_va));
        u32 tgt = (u32)u64_cell(tsv_cell(lc->t_thunk, r, (size_t)cth_tgt));
        if (va && tgt) umap_set(&lc->thunk_target, va, tgt);
    }

    /* index globals */
    VEC(GlobRange) gr = {0};
    for (size_t r = 0; r < lc->t_glob->nrows; r++) {
        const char *name = tsv_cell(lc->t_glob, r, (size_t)lc->cg_name);
        if (!*name) continue;
        u32 va = (u32)u64_cell(tsv_cell(lc->t_glob, r, (size_t)lc->cg_va));
        if (!va) continue;
        bool ins;
        u64 *v = umap_put(&lc->glob_by_va, va, &ins);
        if (ins) *v = r;
        u32 sz = (u32)u64_cell(tsv_cell(lc->t_glob, r, (size_t)lc->cg_size));
        if (sz > 0) {
            GlobRange x = {va, sz, (u32)r};
            vec_push(&gr, x);
        }
    }
    qsort(gr.data, gr.len, sizeof *gr.data, cmp_glob_range);
    lc->glob_ranges = gr.data;
    lc->nglob_ranges = gr.len;

    /* index publics */
    for (size_t r = 0; r < lc->t_pub->nrows; r++) {
        u32 va = (u32)u64_cell(tsv_cell(lc->t_pub, r, (size_t)lc->cp_va));
        if (!va) continue;
        bool ins;
        u64 *v = umap_put(&lc->pub_by_va, va, &ins);
        if (ins) *v = r;
    }

    /* index vtables */
    for (size_t r = 0; r < lc->t_vt->nrows; r++) {
        u32 va = (u32)u64_cell(tsv_cell(lc->t_vt, r, (size_t)lc->cv_va));
        if (!va) continue;
        bool ins;
        u64 *v = umap_put(&lc->vtable_by_va, va, &ins);
        if (ins) *v = r;
    }

    /* index grouped tables in O(N) */
    build_group_map(lc->t_mem, lc->cm_owner_ti, &lc->members_by_ti);
    for (size_t r = 0; r < lc->t_mem->nrows; r++) {
        const char *mk = tsv_cell(lc->t_mem, r, (size_t)lc->cm_kind);
        if (strcmp(mk, "method") != 0 && strcmp(mk, "onemethod") != 0) continue;
        u32 mti = (u32)u64_cell(tsv_cell(lc->t_mem, r, (size_t)lc->cm_type));
        u32 oti = (u32)u64_cell(tsv_cell(lc->t_mem, r, (size_t)lc->cm_owner_ti));
        if (!mti || !oti) continue;
        bool ins;
        u64 *slot = umap_put(&lc->mfunc_owner_ti, mti, &ins);
        if (ins) *slot = oti;
        else if (*slot != oti) *slot = UINT64_MAX;
    }
    build_group_map(lc->t_loc, lc->cl_fva, &lc->locals_by_fva);
    build_group_map(lc->t_line, lc->cln_fva, &lc->lines_by_fva);

    /* types array + class name -> latest complete ti + multi-def candidate lists */
    if (lc->t_type->nrows > 0) {
        lc->type_first_ti = (u32)u64_cell(tsv_cell(lc->t_type, 0, (size_t)lc->ct_ti));
        lc->ntypes = lc->t_type->nrows;
        lc->types = xcalloc(lc->ntypes, sizeof *lc->types);
        for (size_t r = 0; r < lc->t_type->nrows; r++) {
            const char *kind = tsv_cell(lc->t_type, r, (size_t)lc->ct_kind);
            if (!is_udt_kind(kind)) continue;
            if (strcmp(tsv_cell(lc->t_type, r, (size_t)lc->ct_fwd), "0") != 0) continue;
            const char *name = tsv_cell(lc->t_type, r, (size_t)lc->ct_name);
            if (!*name) continue;
            u32 ti = lc->type_first_ti + (u32)r;
            bool ins;
            u64 *prev = smap_put(&lc->class_ti_by_name, name, &ins);
            if (!ins) {
                /* second or later complete definition of `name`: track all candidates */
                bool mins;
                u64 *mi = smap_put(&lc->multi_cands, name, &mins);
                if (mins) {
                    U32Vec *v = vec_push_zero(&lc->multi_cand_vecs);
                    *mi = lc->multi_cand_vecs.len;
                    vec_push(v, (u32)*prev);
                }
                vec_push(&lc->multi_cand_vecs.data[*mi - 1], ti);
            }
            *prev = ti;
        }
    }

    /* per-module CSR indexes for functions and globals (for module-aware type resolution) */
    lc->cached_mod = -1;
    lc->nmods = lc->t_mod->nrows;
    if (lc->nmods > 0) {
        lc->mod_func_off = xcalloc(lc->nmods + 1, sizeof *lc->mod_func_off);
        for (size_t r = 0; r < lc->t_func->nrows; r++) {
            if (strcmp(tsv_cell(lc->t_func, r, (size_t)lc->cf_kind), "thunk") == 0) continue;
            i64 mod = i64_cell(tsv_cell(lc->t_func, r, (size_t)lc->cf_mod));
            if (mod >= 0 && (size_t)mod < lc->nmods) lc->mod_func_off[mod + 1]++;
        }
        for (size_t m = 0; m < lc->nmods; m++) lc->mod_func_off[m + 1] += lc->mod_func_off[m];
        u32 total_mf = lc->mod_func_off[lc->nmods];
        lc->mod_func_rows = xmalloc((total_mf ? total_mf : 1) * sizeof *lc->mod_func_rows);
        u32 *cur = xmalloc(lc->nmods * sizeof *cur);
        memcpy(cur, lc->mod_func_off, lc->nmods * sizeof *cur);
        for (size_t r = 0; r < lc->t_func->nrows; r++) {
            if (strcmp(tsv_cell(lc->t_func, r, (size_t)lc->cf_kind), "thunk") == 0) continue;
            i64 mod = i64_cell(tsv_cell(lc->t_func, r, (size_t)lc->cf_mod));
            if (mod >= 0 && (size_t)mod < lc->nmods) lc->mod_func_rows[cur[mod]++] = (u32)r;
        }

        lc->mod_glob_off = xcalloc(lc->nmods + 1, sizeof *lc->mod_glob_off);
        for (size_t r = 0; r < lc->t_glob->nrows; r++) {
            i64 mod = i64_cell(tsv_cell(lc->t_glob, r, (size_t)lc->cg_mod));
            if (mod < 0) mod = i64_cell(tsv_cell(lc->t_glob, r, (size_t)lc->cg_cmod));
            if (mod >= 0 && (size_t)mod < lc->nmods) lc->mod_glob_off[mod + 1]++;
        }
        for (size_t m = 0; m < lc->nmods; m++) lc->mod_glob_off[m + 1] += lc->mod_glob_off[m];
        u32 total_mg = lc->mod_glob_off[lc->nmods];
        lc->mod_glob_rows = xmalloc((total_mg ? total_mg : 1) * sizeof *lc->mod_glob_rows);
        memcpy(cur, lc->mod_glob_off, lc->nmods * sizeof *cur);
        for (size_t r = 0; r < lc->t_glob->nrows; r++) {
            i64 mod = i64_cell(tsv_cell(lc->t_glob, r, (size_t)lc->cg_mod));
            if (mod < 0) mod = i64_cell(tsv_cell(lc->t_glob, r, (size_t)lc->cg_cmod));
            if (mod >= 0 && (size_t)mod < lc->nmods) lc->mod_glob_rows[cur[mod]++] = (u32)r;
        }
        free(cur);
    }
    return lc;
}

void lift_close(LiftCtx *lc) {
    if (!lc) return;
    dis_close(lc->dis);
    pe_imports_free(lc->imports, lc->nimports);
    pe_relocs_free(&lc->relocs);
    pe_free(&lc->pe);
    umap_free(&lc->import_by_iat);
    umap_free(&lc->func_by_va);
    umap_free(&lc->thunk_target);
    umap_free(&lc->glob_by_va);
    umap_free(&lc->pub_by_va);
    umap_free(&lc->vtable_by_va);
    umap_free(&lc->members_by_ti);
    umap_free(&lc->mfunc_owner_ti);
    umap_free(&lc->locals_by_fva);
    umap_free(&lc->lines_by_fva);
    smap_free(&lc->class_ti_by_name);
    smap_free(&lc->multi_cands);
    for (size_t i = 0; i < lc->multi_cand_vecs.len; i++) vec_free(&lc->multi_cand_vecs.data[i]);
    vec_free(&lc->multi_cand_vecs);
    free(lc->mod_func_off);
    free(lc->mod_func_rows);
    free(lc->mod_glob_off);
    free(lc->mod_glob_rows);
    smap_free(&lc->mod_class_ti);
    free(lc->glob_ranges);
    free(lc->types);
    free(lc);
}

/* ---- type inspection helpers ------------------------------------------------------------------------------------ */

static u32 parse_detail_hex(const char *detail, const char *key) {
    const char *p = strstr(detail, key);
    if (!p) return 0;
    p += strlen(key);
    u64 v = 0;
    char buf[32];
    size_t n = 0;
    while (p[n] && p[n] != ' ' && p[n] != ',' && n + 1 < sizeof buf) buf[n] = p[n], n++;
    buf[n] = 0;
    return str_parse_u64(buf, &v) ? (u32)v : 0;
}

static const TypeInfo *ti_info(LiftCtx *lc, u32 ti) {
    if (ti < lc->type_first_ti || ti - lc->type_first_ti >= lc->ntypes) return NULL;
    size_t idx = ti - lc->type_first_ti;
    TypeInfo *t = &lc->types[idx];
    if (t->parsed) return t;
    t->parsed = true;
    const char *kind = tsv_cell(lc->t_type, idx, (size_t)lc->ct_kind);
    const char *detail = tsv_cell(lc->t_type, idx, (size_t)lc->ct_detail);
    t->name = tsv_cell(lc->t_type, idx, (size_t)lc->ct_name);
    t->size = (u32)u64_cell(tsv_cell(lc->t_type, idx, (size_t)lc->ct_size));
    t->fwdref = strcmp(tsv_cell(lc->t_type, idx, (size_t)lc->ct_fwd), "1") == 0;
    t->complete_ti = (u32)u64_cell(tsv_cell(lc->t_type, idx, (size_t)lc->ct_complete));
    if (strcmp(kind, "class") == 0) t->kind = TK_CLASS;
    else if (strcmp(kind, "structure") == 0) t->kind = TK_STRUCT;
    else if (strcmp(kind, "union") == 0) t->kind = TK_UNION;
    else if (strcmp(kind, "enum") == 0) t->kind = TK_ENUM;
    else if (strcmp(kind, "pointer") == 0) {
        t->kind = TK_POINTER;
        t->target_ti = parse_detail_hex(detail, "pointee=");
        t->is_ref = strstr(detail, "mode=ref") != NULL;
        t->is_const = strstr(detail, " const") != NULL;
    } else if (strcmp(kind, "modifier") == 0) {
        t->kind = TK_MODIFIER;
        t->target_ti = parse_detail_hex(detail, "type=");
        t->is_const = strstr(detail, "const") != NULL;
    } else if (strcmp(kind, "array") == 0) {
        t->kind = TK_ARRAY;
        t->target_ti = parse_detail_hex(detail, "elem=");
    } else if (strcmp(kind, "bitfield") == 0) {
        t->kind = TK_BITFIELD;
        t->target_ti = parse_detail_hex(detail, "type=");
        const char *bp = strstr(detail, "pos="), *bl = strstr(detail, "bits=");
        if (bp) t->bitpos = (u8)strtoul(bp + 4, NULL, 10);
        if (bl) t->bitlen = (u8)strtoul(bl + 5, NULL, 10);
    } else if (strcmp(kind, "procedure") == 0 || strcmp(kind, "mfunction") == 0) {
        t->kind = kind[0] == 'm' ? TK_MFUNC : TK_PROC;
        t->target_ti = parse_detail_hex(detail, "ret=");
        t->class_ti = parse_detail_hex(detail, "class=");
        t->args_ti = parse_detail_hex(detail, "args=");
        const char *np = strstr(detail, "nparams=");
        if (np) t->nparams = (u16)strtoul(np + 8, NULL, 10);
        if (strstr(detail, "call=__thiscall")) t->callconv = "__thiscall";
        else if (strstr(detail, "call=__stdcall")) t->callconv = "__stdcall";
        else if (strstr(detail, "call=__fastcall")) t->callconv = "__fastcall";
        else t->callconv = "__cdecl";
    } else if (strcmp(kind, "arglist") == 0) {
        t->kind = TK_ARGLIST;
    } else {
        t->kind = TK_OTHER;
    }
    return t;
}

static u32 ti_strip(LiftCtx *lc, u32 ti) {
    for (int depth = 0; depth < 8; depth++) {
        const TypeInfo *t = ti_info(lc, ti);
        if (!t || t->kind != TK_MODIFIER || !t->target_ti) break;
        ti = t->target_ti;
    }
    return ti;
}

static u32 ti_peel_udt(LiftCtx *lc, u32 ti, bool unwrap_ptr) {
    for (int depth = 0; depth < 8; depth++) {
        const TypeInfo *t = ti_info(lc, ti);
        if (!t) return ti;
        if ((t->kind == TK_MODIFIER || t->kind == TK_ARRAY || (unwrap_ptr && t->kind == TK_POINTER)) && t->target_ti) {
            ti = t->target_ti;
            continue;
        }
        return ti;
    }
    return ti;
}

static bool ti_is_complete_udt_raw(LiftCtx *lc, u32 ti) {
    const TypeInfo *t = ti_info(lc, ti);
    return t && !t->fwdref &&
           (t->kind == TK_CLASS || t->kind == TK_STRUCT || t->kind == TK_UNION || t->kind == TK_ENUM);
}

static const char *lift_last_comp(const char *s) {
    const char *last = s;
    int angle = 0;
    for (const char *p = s; *p; p++) {
        if (*p == '<') angle++;
        else if (*p == '>' && angle) angle--;
        else if (!angle && p[0] == ':' && p[1] == ':') last = p + 2;
    }
    return last;
}

/* Populate lc->mod_class_ti for module `mod_id` (cached across functions in the same module). */
static void lift_ensure_mod_types(LiftCtx *lc, i32 mod_id) {
    if (mod_id == lc->cached_mod) return;
    smap_free(&lc->mod_class_ti);
    memset(&lc->mod_class_ti, 0, sizeof lc->mod_class_ti);
    lc->cached_mod = mod_id;
    if (mod_id < 0 || (size_t)mod_id >= lc->nmods || !lc->multi_cand_vecs.len) return;

    U32Vec mod_udts = {0};
    U32Map mod_udt_seen = {0};
    U32Map direct_counts = {0}; /* complete ti -> hit count in this module */
    StrMap mod_multi_cls = {0}; /* multi-def class name -> 1 (classes with methods in this module) */

    u32 f_lo = lc->mod_func_off[mod_id], f_hi = lc->mod_func_off[mod_id + 1];
    for (u32 idx = f_lo; idx < f_hi; idx++) {
        u32 fr = lc->mod_func_rows[idx];
        const char *cls = tsv_cell(lc->t_func, fr, (size_t)lc->cf_cls);
        if (*cls && smap_get(&lc->multi_cands, cls)) smap_set(&mod_multi_cls, cls, 1);
        u32 fva = (u32)u64_cell(tsv_cell(lc->t_func, fr, (size_t)lc->cf_va));
        const u64 *lpacked = umap_get(&lc->locals_by_fva, fva);
        if (!lpacked) continue;
        u32 lfirst = (u32)(*lpacked >> 32), lcount = (u32)(*lpacked & 0xFFFFFFFFu);
        for (u32 j = lfirst; j < lfirst + lcount; j++) {
            u32 lti = (u32)u64_cell(tsv_cell(lc->t_loc, j, (size_t)lc->cl_type));
            if (!lti) continue;
            u32 uti = ti_peel_udt(lc, lti, true);
            if (!ti_is_complete_udt_raw(lc, uti)) continue;
            bool ins;
            umap_put(&mod_udt_seen, uti, &ins);
            if (ins) vec_push(&mod_udts, uti);
            const TypeInfo *ut = ti_info(lc, uti);
            if (ut && smap_get(&lc->multi_cands, ut->name)) {
                u64 *cnt = umap_put(&direct_counts, uti, &ins);
                *cnt = ins ? 1 : *cnt + 1;
            }
        }
    }

    u32 g_lo = lc->mod_glob_off[mod_id], g_hi = lc->mod_glob_off[mod_id + 1];
    for (u32 idx = g_lo; idx < g_hi; idx++) {
        u32 gr = lc->mod_glob_rows[idx];
        u32 gti = (u32)u64_cell(tsv_cell(lc->t_glob, gr, (size_t)lc->cg_type));
        if (!gti) continue;
        u32 uti = ti_peel_udt(lc, gti, true);
        if (!ti_is_complete_udt_raw(lc, uti)) continue;
        bool ins;
        umap_put(&mod_udt_seen, uti, &ins);
        if (ins) vec_push(&mod_udts, uti);
        const TypeInfo *ut = ti_info(lc, uti);
        if (ut && smap_get(&lc->multi_cands, ut->name)) {
            u64 *cnt = umap_put(&direct_counts, uti, &ins);
            *cnt = ins ? 1 : *cnt + 1;
        }
    }

    /* Tier 1: apply direct local/global hits (pick highest hit count, ties -> highest TI) */
    for (size_t s = 0; s < direct_counts.cap; s++) {
        if (!direct_counts.slots[s].used) continue;
        u32 ti = direct_counts.slots[s].key;
        const TypeInfo *ut = ti_info(lc, ti);
        if (!ut || smap_get(&lc->mod_class_ti, ut->name)) continue;
        const u64 *mi = smap_get(&lc->multi_cands, ut->name);
        if (!mi) continue;
        const U32Vec *cands = &lc->multi_cand_vecs.data[*mi - 1];
        u32 best_ti = 0;
        u64 best_n = 0;
        for (size_t k = 0; k < cands->len; k++) {
            const u64 *c = umap_get(&direct_counts, cands->data[k]);
            if (c && *c >= best_n) {
                best_n = *c;
                best_ti = cands->data[k];
            }
        }
        if (best_ti) smap_set(&lc->mod_class_ti, ut->name, best_ti);
    }

    /* Tier 2: score multi-def classes that have methods in this module */
    for (size_t s = 0; s < mod_multi_cls.cap; s++) {
        const char *cls = mod_multi_cls.slots[s].key;
        if (!cls || smap_get(&lc->mod_class_ti, cls)) continue;
        const u64 *mi = smap_get(&lc->multi_cands, cls);
        if (!mi) continue;
        const U32Vec *cands = &lc->multi_cand_vecs.data[*mi - 1];
        u32 max_m = 0, min_m = UINT32_MAX, best_ti = 0;
        for (size_t k = 0; k < cands->len; k++) {
            u32 cti = cands->data[k];
            const u64 *mpacked = umap_get(&lc->members_by_ti, cti);
            if (!mpacked) {
                if (0 < min_m) min_m = 0;
                continue;
            }
            u32 mfirst = (u32)(*mpacked >> 32), mcount = (u32)(*mpacked & 0xFFFFFFFFu);
            u32 hits = 0;
            for (u32 idx = f_lo; idx < f_hi; idx++) {
                u32 fr = lc->mod_func_rows[idx];
                if (strcmp(tsv_cell(lc->t_func, fr, (size_t)lc->cf_cls), cls) != 0) continue;
                u32 fti = (u32)u64_cell(tsv_cell(lc->t_func, fr, (size_t)lc->cf_type));
                const char *flast = lift_last_comp(tsv_cell(lc->t_func, fr, (size_t)lc->cf_name));
                for (u32 j = mfirst; j < mfirst + mcount; j++) {
                    const char *mk = tsv_cell(lc->t_mem, j, (size_t)lc->cm_kind);
                    if (strcmp(mk, "method") != 0 && strcmp(mk, "onemethod") != 0) continue;
                    if ((u32)u64_cell(tsv_cell(lc->t_mem, j, (size_t)lc->cm_type)) == fti &&
                        strcmp(tsv_cell(lc->t_mem, j, (size_t)lc->cm_name), flast) == 0) {
                        hits++;
                        break;
                    }
                }
            }
            if (hits >= max_m) {
                max_m = hits;
                best_ti = cti;
            }
            if (hits < min_m) min_m = hits;
        }
        if (max_m > min_m && best_ti) {
            smap_set(&lc->mod_class_ti, cls, best_ti);
            bool ins;
            umap_put(&mod_udt_seen, best_ti, &ins);
            if (ins) vec_push(&mod_udts, best_ti);
        }
    }

    /* Tier 3: transitive complete UDTs referenced by this module (direct member/base/nested or byte-span fit) */
    size_t qhead = 0, level_end = mod_udts.len;
    int depth = 0;
    while (qhead < mod_udts.len && depth < 3 && mod_udts.len < 256) {
        u32 uti = mod_udts.data[qhead++];
        const TypeInfo *ut = ti_info(lc, uti);
        const u64 *mpacked = umap_get(&lc->members_by_ti, uti);
        if (ut && mpacked) {
            u32 mfirst = (u32)(*mpacked >> 32), mcount = (u32)(*mpacked & 0xFFFFFFFFu);
            for (u32 j = mfirst; j < mfirst + mcount; j++) {
                const char *mk = tsv_cell(lc->t_mem, j, (size_t)lc->cm_kind);
                if (strcmp(mk, "member") != 0 && strcmp(mk, "base") != 0 && strcmp(mk, "vbase") != 0 &&
                    strcmp(mk, "nested") != 0)
                    continue;
                u32 raw_mti = (u32)u64_cell(tsv_cell(lc->t_mem, j, (size_t)lc->cm_type));
                u32 mti = ti_peel_udt(lc, raw_mti, false);
                const TypeInfo *mt = ti_info(lc, mti);
                if (!mt) continue;
                if (ti_is_complete_udt_raw(lc, mti)) {
                    bool ins;
                    umap_put(&mod_udt_seen, mti, &ins);
                    if (ins && mod_udts.len < 256) vec_push(&mod_udts, mti);
                    if (smap_get(&lc->multi_cands, mt->name) && !smap_get(&lc->mod_class_ti, mt->name)) {
                        smap_set(&lc->mod_class_ti, mt->name, mti);
                    }
                } else if (mt->fwdref && (strcmp(mk, "member") == 0 || strcmp(mk, "base") == 0) &&
                           !*tsv_cell(lc->t_mem, j, (size_t)lc->cm_bitpos) && ut->size > 0 &&
                           !smap_get(&lc->mod_class_ti, mt->name)) {
                    const TypeInfo *raw_t = ti_info(lc, raw_mti);
                    const u64 *mi = smap_get(&lc->multi_cands, mt->name);
                    if (!mi || (raw_t && raw_t->kind == TK_ARRAY)) continue;
                    const U32Vec *cands = &lc->multi_cand_vecs.data[*mi - 1];
                    u32 moff = (u32)u64_cell(tsv_cell(lc->t_mem, j, (size_t)lc->cm_off));
                    u32 next_off = ut->size;
                    for (u32 k = mfirst; k < mfirst + mcount; k++) {
                        const char *kk = tsv_cell(lc->t_mem, k, (size_t)lc->cm_kind);
                        if (strcmp(kk, "member") != 0 && strcmp(kk, "base") != 0) continue;
                        u32 koff = (u32)u64_cell(tsv_cell(lc->t_mem, k, (size_t)lc->cm_off));
                        if (koff > moff && koff < next_off) next_off = koff;
                    }
                    u32 span = next_off > moff ? next_off - moff : 0;
                    u32 nfit = 0, fit_ti = 0;
                    for (size_t c = 0; c < cands->len; c++) {
                        const TypeInfo *ct = ti_info(lc, cands->data[c]);
                        if (ct && ct->size > 0 && ct->size <= span && span - ct->size < 16) {
                            nfit++;
                            fit_ti = cands->data[c];
                        }
                    }
                    if (nfit == 1 && fit_ti) {
                        smap_set(&lc->mod_class_ti, mt->name, fit_ti);
                        bool ins;
                        umap_put(&mod_udt_seen, fit_ti, &ins);
                        if (ins && mod_udts.len < 256) vec_push(&mod_udts, fit_ti);
                    }
                }
            }
        }
        if (qhead == level_end) {
            level_end = mod_udts.len;
            depth++;
        }
    }

    vec_free(&mod_udts);
    umap_free(&mod_udt_seen);
    umap_free(&direct_counts);
    smap_free(&mod_multi_cls);
}

static u32 ti_resolve_name(LiftCtx *lc, const char *name) {
    if (!name || !*name) return 0;
    const u64 *mv = smap_get(&lc->mod_class_ti, name);
    if (mv) return (u32)*mv;
    const u64 *v = smap_get(&lc->class_ti_by_name, name);
    return v ? (u32)*v : 0;
}

static u32 ti_resolve(LiftCtx *lc, u32 ti) {
    ti = ti_strip(lc, ti);
    const TypeInfo *t = ti_info(lc, ti);
    if (!t) return ti;
    if (t->fwdref) {
        u32 resolved = ti_resolve_name(lc, t->name);
        if (resolved) return resolved;
        if (t->complete_ti) return t->complete_ti;
    }
    return ti;
}

static bool ti_is_ptr(LiftCtx *lc, u32 ti, u32 *pointee) {
    ti = ti_strip(lc, ti);
    if (ti < 0x1000) {
        if ((ti & 0x0F00) == 0x0400) {
            if (pointee) *pointee = ti & 0x00FF;
            return true;
        }
        return false;
    }
    const TypeInfo *t = ti_info(lc, ti);
    if (t && t->kind == TK_POINTER && !t->is_ref) {
        if (pointee) *pointee = t->target_ti;
        return true;
    }
    return false;
}

static bool ti_is_ref(LiftCtx *lc, u32 ti, u32 *pointee) {
    ti = ti_strip(lc, ti);
    const TypeInfo *t = ti_info(lc, ti);
    if (t && t->kind == TK_POINTER && t->is_ref) {
        if (pointee) *pointee = t->target_ti;
        return true;
    }
    return false;
}

static bool ti_is_array(LiftCtx *lc, u32 ti, u32 *elem, u32 *total_size) {
    ti = ti_strip(lc, ti);
    const TypeInfo *t = ti_info(lc, ti);
    if (t && t->kind == TK_ARRAY) {
        if (elem) *elem = t->target_ti;
        if (total_size) *total_size = t->size;
        return true;
    }
    return false;
}

static bool ti_is_udt(LiftCtx *lc, u32 ti) {
    const TypeInfo *t = ti_info(lc, ti_resolve(lc, ti));
    return t && (t->kind == TK_CLASS || t->kind == TK_STRUCT || t->kind == TK_UNION);
}

static bool ti_is_enum(LiftCtx *lc, u32 ti) {
    const TypeInfo *t = ti_info(lc, ti_resolve(lc, ti));
    return t && t->kind == TK_ENUM;
}

static bool ti_is_bool(LiftCtx *lc, u32 ti) { return ti_strip(lc, ti) == 0x0030; }
static bool ti_is_float(LiftCtx *lc, u32 ti) { return ti_strip(lc, ti) == 0x0040; }
static bool ti_is_double(LiftCtx *lc, u32 ti) { return ti_strip(lc, ti) == 0x0041; }
static bool ti_is_char(LiftCtx *lc, u32 ti) {
    u32 b = ti_strip(lc, ti);
    return b == 0x0070 || b == 0x0010;
}

static bool ti_is_wchar(LiftCtx *lc, u32 ti) {
    u32 b = ti_strip(lc, ti);
    return b == 0x0071;
}

static bool ti_is_char_ptr(LiftCtx *lc, u32 ti) {
    u32 pt = 0;
    return ti_is_ptr(lc, ti, &pt) && ti_is_char(lc, pt);
}

static bool ti_is_wchar_ptr(LiftCtx *lc, u32 ti) {
    u32 pt = 0;
    return ti_is_ptr(lc, ti, &pt) && ti_is_wchar(lc, pt);
}

static bool ti_is_signed(LiftCtx *lc, u32 ti) {
    u32 b = ti_strip(lc, ti);
    if (b < 0x1000) {
        return b == 0x0008 || b == 0x0010 || b == 0x0011 || b == 0x0012 || b == 0x0013 || b == 0x0070 || b == 0x0072 ||
               b == 0x0074 || b == 0x0076;
    }
    const TypeInfo *t = ti_info(lc, ti_resolve(lc, b));
    return t && t->kind == TK_ENUM;
}

static u32 ti_size(LiftCtx *lc, u32 ti) {
    ti = ti_strip(lc, ti);
    if (ti < 0x1000) {
        if ((ti & 0x0F00) == 0x0400) return 4;
        switch (ti & 0xFF) {
        case 0x03: return 0;
        case 0x10:
        case 0x20:
        case 0x30:
        case 0x70: return 1;
        case 0x11:
        case 0x21:
        case 0x71:
        case 0x72:
        case 0x73: return 2;
        case 0x08:
        case 0x12:
        case 0x22:
        case 0x40:
        case 0x74:
        case 0x75: return 4;
        case 0x13:
        case 0x23:
        case 0x41:
        case 0x76:
        case 0x77: return 8;
        default: return 0;
        }
    }
    const TypeInfo *t = ti_info(lc, ti);
    if (!t) return 0;
    if (t->fwdref) {
        u32 c = ti_resolve(lc, ti);
        const TypeInfo *ct = ti_info(lc, c);
        if (ct) return ct->size;
    }
    if (t->kind == TK_POINTER) return 4;
    if (t->kind == TK_BITFIELD) return ti_size(lc, t->target_ti);
    return t->size;
}

static const char *ti_name(LiftCtx *lc, u32 ti) {
    const TypeInfo *t = ti_info(lc, ti);
    return t ? t->name : "";
}

/* Parse the arglist type indices of a procedure/mfunction. */
static int ti_arg_types(LiftCtx *lc, u32 proc_ti, u32 *out, int cap) {
    const TypeInfo *pt = ti_info(lc, proc_ti);
    if (!pt || (pt->kind != TK_PROC && pt->kind != TK_MFUNC) || !pt->args_ti) return 0;
    if (pt->args_ti < lc->type_first_ti || pt->args_ti - lc->type_first_ti >= lc->ntypes) return 0;
    const char *detail = tsv_cell(lc->t_type, pt->args_ti - lc->type_first_ti, (size_t)lc->ct_detail);
    const char *p = strstr(detail, "args=");
    if (!p) return 0;
    p += 5;
    int n = 0;
    while (*p && *p != ' ' && n < cap) {
        char buf[32];
        size_t k = 0;
        while (p[k] && p[k] != ',' && p[k] != ' ' && k + 1 < sizeof buf) buf[k] = p[k], k++;
        buf[k] = 0;
        u64 v = 0;
        if (k && str_parse_u64(buf, &v)) out[n++] = (u32)v;
        p += k;
        if (*p == ',') p++;
    }
    return n;
}

/* Format an enumerator name for enum_ti and value val; NULL if none matches. */
static const char *ti_enum_const(LiftCtx *lc, Arena *ar, u32 enum_ti, i64 val, const char *cur_cls) {
    enum_ti = ti_resolve(lc, enum_ti);
    const u64 *packed = umap_get(&lc->members_by_ti, enum_ti);
    if (!packed) return NULL;
    u32 first = (u32)(*packed >> 32), count = (u32)(*packed & 0xFFFFFFFFu);
    for (u32 i = first; i < first + count; i++) {
        if (strcmp(tsv_cell(lc->t_mem, i, (size_t)lc->cm_kind), "enumerate") != 0) continue;
        i64 ev = i64_cell(tsv_cell(lc->t_mem, i, (size_t)lc->cm_off));
        if (ev != val && (u32)ev != (u32)val) continue;
        const char *ename = tsv_cell(lc->t_mem, i, (size_t)lc->cm_name);
        const char *owner = tsv_cell(lc->t_mem, i, (size_t)lc->cm_owner);
        /* In C++03, enumerators of a nested enum Foo::EBar are scoped to Foo::, not Foo::EBar::. */
        const char *last = last_comp(owner);
        if (last > owner + 2) {
            size_t plen = (size_t)(last - owner - 2);
            if (cur_cls && strlen(cur_cls) == plen && strncmp(owner, cur_cls, plen) == 0)
                return arena_strdup(ar, ename);
            return arena_printf(ar, "%.*s::%s", (int)plen, owner, ename);
        }
        return arena_strdup(ar, ename);
    }
    return NULL;
}

/* ---- member & vtable resolution --------------------------------------------------------------------------------- */

typedef struct {
    bool found;
    bool is_base;
    bool is_vptr;
    bool is_bitfield_word;
    const char *path; /* e.g. "m_xPos.x" or "m_aItems[2]" */
    u32 ti;
    u32 bf_owner_ti;
    u32 bf_off;
} MemberHit;

static bool resolve_member_rec(LiftCtx *lc, Arena *ar, u32 udt_ti, u32 off, u8 access_size, const char *want_cls,
                               int depth, MemberHit *out) {
    if (depth > 8) return false;
    udt_ti = ti_resolve(lc, udt_ti);
    const u64 *packed = umap_get(&lc->members_by_ti, udt_ti);
    if (!packed) return false;
    u32 first = (u32)(*packed >> 32), count = (u32)(*packed & 0xFFFFFFFFu);

    /* If we are looking for a specific base class subobject (e.g. Base::Base or Base::Method on this). */
    if (want_cls && *want_cls) {
        const char *uname = ti_name(lc, udt_ti);
        if (off == 0 && strcmp(uname, want_cls) == 0) {
            out->found = true;
            out->is_base = true;
            out->path = "";
            out->ti = udt_ti;
            return true;
        }
        for (u32 i = first; i < first + count; i++) {
            const char *mk = tsv_cell(lc->t_mem, i, (size_t)lc->cm_kind);
            if (strcmp(mk, "base") != 0) continue;
            u32 boff = (u32)u64_cell(tsv_cell(lc->t_mem, i, (size_t)lc->cm_off));
            u32 bti = (u32)u64_cell(tsv_cell(lc->t_mem, i, (size_t)lc->cm_type));
            u32 bsz = ti_size(lc, bti);
            if (off == boff && strcmp(ti_name(lc, ti_resolve(lc, bti)), want_cls) == 0) {
                out->found = true;
                out->is_base = true;
                out->path = "";
                out->ti = ti_resolve(lc, bti);
                return true;
            }
            if (off >= boff && bsz > 0 && off < boff + bsz) {
                MemberHit sub = {0};
                if (resolve_member_rec(lc, ar, bti, off - boff, access_size, want_cls, depth + 1, &sub) &&
                    sub.is_base) {
                    *out = sub;
                    return true;
                }
            }
        }
    }

    /* Check vfptr at exact offset. */
    if (!want_cls) {
        for (u32 i = first; i < first + count; i++) {
            if (strcmp(tsv_cell(lc->t_mem, i, (size_t)lc->cm_kind), "vfptr") == 0 &&
                (u32)u64_cell(tsv_cell(lc->t_mem, i, (size_t)lc->cm_off)) == off) {
                out->found = true;
                out->is_vptr = true;
                out->path = "__vfptr";
                out->ti = (u32)u64_cell(tsv_cell(lc->t_mem, i, (size_t)lc->cm_type));
                return true;
            }
        }
    }

    /* Check direct members. */
    int bf_count = 0;
    u32 single_bf_row = 0;
    for (u32 i = first; i < first + count; i++) {
        if (strcmp(tsv_cell(lc->t_mem, i, (size_t)lc->cm_kind), "member") != 0) continue;
        u32 moff = (u32)u64_cell(tsv_cell(lc->t_mem, i, (size_t)lc->cm_off));
        u32 mti = (u32)u64_cell(tsv_cell(lc->t_mem, i, (size_t)lc->cm_type));
        const char *mname = tsv_cell(lc->t_mem, i, (size_t)lc->cm_name);
        const char *bpos = tsv_cell(lc->t_mem, i, (size_t)lc->cm_bitpos);
        u32 msz = ti_size(lc, mti);

        if (*bpos) {
            if (off == moff) {
                bf_count++;
                single_bf_row = i;
            }
            continue;
        }
        if (off == moff) {
            if (want_cls && *want_cls) {
                u32 resolved_mti = ti_resolve(lc, mti);
                if (strcmp(ti_name(lc, resolved_mti), want_cls) == 0) {
                    out->found = true;
                    out->path = arena_strdup(ar, mname);
                    out->ti = resolved_mti;
                    return true;
                }
                if (ti_is_udt(lc, mti)) {
                    MemberHit sub = {0};
                    if (resolve_member_rec(lc, ar, mti, 0, access_size, want_cls, depth + 1, &sub)) {
                        out->found = true;
                        out->path = *sub.path ? arena_printf(ar, "%s.%s", mname, sub.path) : arena_strdup(ar, mname);
                        out->ti = sub.ti;
                        return true;
                    }
                }
                continue;
            }
            if (access_size > 0 && msz > access_size) {
                if (ti_is_udt(lc, mti)) {
                    MemberHit sub = {0};
                    if (resolve_member_rec(lc, ar, mti, 0, access_size, NULL, depth + 1, &sub)) {
                        out->found = true;
                        out->is_bitfield_word = sub.is_bitfield_word;
                        out->bf_owner_ti = sub.bf_owner_ti;
                        out->bf_off = sub.bf_off;
                        out->path = arena_printf(ar, "%s.%s", mname, sub.path);
                        out->ti = sub.ti;
                        return true;
                    }
                }
                u32 elem_ti = 0, arr_sz = 0;
                if (ti_is_array(lc, mti, &elem_ti, &arr_sz)) {
                    u32 esz = ti_size(lc, elem_ti);
                    if (esz > 0 && esz == access_size) {
                        out->found = true;
                        out->path = arena_printf(ar, "%s[0]", mname);
                        out->ti = elem_ti;
                        return true;
                    }
                }
            }
            out->found = true;
            out->path = arena_strdup(ar, mname);
            out->ti = mti;
            return true;
        }
        if (off > moff && msz > 0 && off < moff + msz) {
            u32 rel = off - moff;
            if (ti_is_udt(lc, mti)) {
                MemberHit sub = {0};
                if (resolve_member_rec(lc, ar, mti, rel, access_size, want_cls, depth + 1, &sub)) {
                    out->found = true;
                    out->is_bitfield_word = sub.is_bitfield_word;
                    out->bf_owner_ti = sub.bf_owner_ti;
                    out->bf_off = sub.bf_off;
                    out->path = *sub.path ? arena_printf(ar, "%s.%s", mname, sub.path) : arena_strdup(ar, mname);
                    out->ti = sub.ti;
                    return true;
                }
            }
            u32 elem_ti = 0, arr_sz = 0;
            if (ti_is_array(lc, mti, &elem_ti, &arr_sz)) {
                u32 esz = ti_size(lc, elem_ti);
                if (esz > 0) {
                    u32 idx = rel / esz, rem = rel % esz;
                    if (rem == 0 && (access_size == 0 || access_size == esz) && (!want_cls || !*want_cls)) {
                        out->found = true;
                        out->path = arena_printf(ar, "%s[%u]", mname, idx);
                        out->ti = elem_ti;
                        return true;
                    }
                    if (ti_is_udt(lc, elem_ti)) {
                        MemberHit sub = {0};
                        if (resolve_member_rec(lc, ar, elem_ti, rem, access_size, want_cls, depth + 1, &sub)) {
                            out->found = true;
                            out->is_bitfield_word = sub.is_bitfield_word;
                            out->bf_owner_ti = sub.bf_owner_ti;
                            out->bf_off = sub.bf_off;
                            out->path = *sub.path ? arena_printf(ar, "%s[%u].%s", mname, idx, sub.path)
                                                  : arena_printf(ar, "%s[%u]", mname, idx);
                            out->ti = sub.ti;
                            return true;
                        }
                    }
                }
            }
        }
    }

    if (bf_count > 0 && !want_cls) {
        out->found = true;
        out->is_bitfield_word = true;
        out->bf_owner_ti = udt_ti;
        out->bf_off = off;
        out->path = arena_strdup(ar, tsv_cell(lc->t_mem, single_bf_row, (size_t)lc->cm_name));
        out->ti = (u32)u64_cell(tsv_cell(lc->t_mem, single_bf_row, (size_t)lc->cm_type));
        return true;
    }

    /* Check base classes (inherited members accessed directly in C++). */
    for (u32 i = first; i < first + count; i++) {
        if (strcmp(tsv_cell(lc->t_mem, i, (size_t)lc->cm_kind), "base") != 0) continue;
        u32 boff = (u32)u64_cell(tsv_cell(lc->t_mem, i, (size_t)lc->cm_off));
        u32 bti = (u32)u64_cell(tsv_cell(lc->t_mem, i, (size_t)lc->cm_type));
        u32 bsz = ti_size(lc, bti);
        if (off >= boff && bsz > 0 && off < boff + bsz) {
            if (resolve_member_rec(lc, ar, bti, off - boff, access_size, want_cls, depth + 1, out)) return true;
        }
    }
    return false;
}

static const char *find_bitfield_member(LiftCtx *lc, u32 owner_ti, u32 off, u32 bitpos, u32 bitlen, u32 *out_ti) {
    owner_ti = ti_resolve(lc, owner_ti);
    const u64 *packed = umap_get(&lc->members_by_ti, owner_ti);
    if (!packed) return NULL;
    u32 first = (u32)(*packed >> 32), count = (u32)(*packed & 0xFFFFFFFFu);
    for (u32 i = first; i < first + count; i++) {
        if (strcmp(tsv_cell(lc->t_mem, i, (size_t)lc->cm_kind), "member") != 0) continue;
        if ((u32)u64_cell(tsv_cell(lc->t_mem, i, (size_t)lc->cm_off)) != off) continue;
        const char *bp = tsv_cell(lc->t_mem, i, (size_t)lc->cm_bitpos);
        const char *bl = tsv_cell(lc->t_mem, i, (size_t)lc->cm_bitlen);
        if (!*bp || !*bl) continue;
        if ((u32)u64_cell(bp) == bitpos && (bitlen == 0 || (u32)u64_cell(bl) == bitlen)) {
            if (out_ti) {
                u32 bti = (u32)u64_cell(tsv_cell(lc->t_mem, i, (size_t)lc->cm_type));
                const TypeInfo *ti = ti_info(lc, bti);
                *out_ti = (ti && ti->kind == TK_BITFIELD) ? ti->target_ti : bti;
            }
            return tsv_cell(lc->t_mem, i, (size_t)lc->cm_name);
        }
    }
    return NULL;
}

/* Find a virtual method name & function row for (udt_ti, vtable byte offset). */
static const char *find_vmethod(LiftCtx *lc, u32 udt_ti, u32 vtoff, u32 *out_mfunc_ti, int depth) {
    if (depth > 8) return NULL;
    udt_ti = ti_resolve(lc, udt_ti);
    const u64 *packed = umap_get(&lc->members_by_ti, udt_ti);
    if (!packed) return NULL;
    u32 first = (u32)(*packed >> 32), count = (u32)(*packed & 0xFFFFFFFFu);
    for (u32 i = first; i < first + count; i++) {
        const char *mk = tsv_cell(lc->t_mem, i, (size_t)lc->cm_kind);
        if (strcmp(mk, "method") != 0 && strcmp(mk, "onemethod") != 0) continue;
        const char *vt = tsv_cell(lc->t_mem, i, (size_t)lc->cm_vtoff);
        if (*vt && (u32)u64_cell(vt) == vtoff) {
            if (out_mfunc_ti) *out_mfunc_ti = (u32)u64_cell(tsv_cell(lc->t_mem, i, (size_t)lc->cm_type));
            return tsv_cell(lc->t_mem, i, (size_t)lc->cm_name);
        }
    }
    for (u32 i = first; i < first + count; i++) {
        if (strcmp(tsv_cell(lc->t_mem, i, (size_t)lc->cm_kind), "base") != 0) continue;
        if (u64_cell(tsv_cell(lc->t_mem, i, (size_t)lc->cm_off)) != 0) continue;
        u32 bti = (u32)u64_cell(tsv_cell(lc->t_mem, i, (size_t)lc->cm_type));
        const char *hit = find_vmethod(lc, bti, vtoff, out_mfunc_ti, depth + 1);
        if (hit) return hit;
    }
    return NULL;
}

/* ---- target image address & literal helpers --------------------------------------------------------------------- */

static u32 follow_thunk(LiftCtx *lc, u32 va) {
    for (int hop = 0; hop < 4; hop++) {
        const u64 *v = umap_get(&lc->thunk_target, va);
        if (!v) break;
        va = (u32)*v;
    }
    return va;
}

static i64 func_row_at(LiftCtx *lc, u32 va) {
    va = follow_thunk(lc, va);
    const u64 *v = umap_get(&lc->func_by_va, va);
    return v ? (i64)*v : -1;
}

static i64 global_row_at(LiftCtx *lc, u32 va) {
    const u64 *v = umap_get(&lc->glob_by_va, va);
    return v ? (i64)*v : -1;
}

static const GlobRange *global_containing(LiftCtx *lc, u32 va) {
    size_t lo = 0, hi = lc->nglob_ranges;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (lc->glob_ranges[mid].va <= va) lo = mid + 1;
        else hi = mid;
    }
    for (size_t back = 0; back < 4 && lo > back; back++) {
        const GlobRange *g = &lc->glob_ranges[lo - 1 - back];
        if (va >= g->va && va - g->va < g->size) return g;
    }
    return NULL;
}

static bool has_reloc(LiftCtx *lc, u32 va) {
    if (va < lc->pe.image_base) return false;
    return pe_reloc_at(&lc->relocs, va - lc->pe.image_base);
}

static bool is_vtable_va(LiftCtx *lc, u32 va) { return umap_get(&lc->vtable_by_va, va) != NULL; }

static char *read_escaped_wstr(LiftCtx *lc, Arena *ar, u32 va, bool allow_empty, bool confirmed) {
    if (va < lc->pe.image_base) return NULL;
    u32 rva = va - lc->pe.image_base;
    const PeSection *sec = pe_section_at(&lc->pe, rva);
    if (!sec || (sec->characteristics & PE_SCN_CODE)) return NULL;
    u32 off = 0;
    if (!pe_rva_to_offset(&lc->pe, rva, &off) || off >= sec->raw_offset + sec->raw_size) return NULL;
    u32 max_units = (sec->raw_offset + sec->raw_size - off) / 2;
    if (max_units > 257) max_units = 257;
    const u8 *p = lc->pe.data + off;
    u32 n = 0;
    bool nul = false;
    while (n < max_units) {
        u16 ch = (u16)((u16)p[n * 2] | ((u16)p[n * 2 + 1] << 8));
        if (ch == 0) {
            nul = true;
            break;
        }
        if (n >= 256) return NULL;
        if (!confirmed && ((ch < 0x20 && ch != '\n' && ch != '\r' && ch != '\t') || ch >= 0x7F)) return NULL;
        n++;
    }
    if (!nul) return NULL;
    if (!allow_empty && n == 0) return NULL;
    if (!confirmed && n < 2) return NULL;
    StrBuf sb = {0};
    sb_puts(&sb, "L\"");
    for (u32 i = 0; i < n; i++) {
        u16 ch = (u16)((u16)p[i * 2] | ((u16)p[i * 2 + 1] << 8));
        if (ch == '\\') sb_puts(&sb, "\\\\");
        else if (ch == '"') sb_puts(&sb, "\\\"");
        else if (ch == '\n') sb_puts(&sb, "\\n");
        else if (ch == '\r') sb_puts(&sb, "\\r");
        else if (ch == '\t') sb_puts(&sb, "\\t");
        else if (ch >= 0x20 && ch < 0x7F) sb_putc(&sb, (char)ch);
        else sb_printf(&sb, "\\x%04X", ch);
    }
    sb_putc(&sb, '"');
    char *res = arena_strdup(ar, sb_cstr(&sb));
    sb_free(&sb);
    return res;
}

static char *read_escaped_cstr(LiftCtx *lc, Arena *ar, u32 va, bool allow_empty) {
    if (va < lc->pe.image_base) return NULL;
    u32 rva = va - lc->pe.image_base;
    const PeSection *sec = pe_section_at(&lc->pe, rva);
    if (!sec || (sec->characteristics & PE_SCN_CODE)) return NULL;
    const char *s = pe_rva_cstr(&lc->pe, rva);
    if (!s) return NULL;
    size_t n = strlen(s);
    if (!allow_empty && n == 0) return NULL;
    if (n > 256) return NULL;
    for (size_t i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if ((c < 0x20 && c != '\n' && c != '\r' && c != '\t') || c >= 0x7F) return NULL;
    }
    StrBuf sb = {0};
    sb_putc(&sb, '"');
    for (size_t i = 0; i < n; i++) {
        char c = s[i];
        if (c == '\\') sb_puts(&sb, "\\\\");
        else if (c == '"') sb_puts(&sb, "\\\"");
        else if (c == '\n') sb_puts(&sb, "\\n");
        else if (c == '\r') sb_puts(&sb, "\\r");
        else if (c == '\t') sb_puts(&sb, "\\t");
        else sb_putc(&sb, c);
    }
    sb_putc(&sb, '"');
    char *res = arena_strdup(ar, sb_cstr(&sb));
    sb_free(&sb);
    return res;
}

static char *read_raw_cstr(LiftCtx *lc, Arena *ar, u32 va) {
    if (va < lc->pe.image_base) return NULL;
    u32 rva = va - lc->pe.image_base;
    const PeSection *sec = pe_section_at(&lc->pe, rva);
    if (!sec || (sec->characteristics & PE_SCN_CODE)) return NULL;
    const char *s = pe_rva_cstr(&lc->pe, rva);
    if (!s) return NULL;
    size_t n = strlen(s);
    if (n > 512) return NULL;
    for (size_t i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if ((c < 0x20 && c != '\n' && c != '\r' && c != '\t') || c >= 0x7F) return NULL;
    }
    return arena_strdup(ar, s);
}

static const char *fmt_float(Arena *ar, double v, bool is_double) {
    if (isnan(v) || isinf(v)) return NULL;
    char buf[64];
    if (is_double) {
        snprintf(buf, sizeof buf, "%.17g", v);
        if (!strchr(buf, '.') && !strchr(buf, 'e') && !strchr(buf, 'E')) strcat(buf, ".0");
        return arena_strdup(ar, buf);
    }
    float fv = (float)v;
    snprintf(buf, sizeof buf, "%.9g", (double)fv);
    if (!strchr(buf, '.') && !strchr(buf, 'e') && !strchr(buf, 'E')) strcat(buf, ".0");
    strcat(buf, "f");
    return arena_strdup(ar, buf);
}

static bool read_f32(LiftCtx *lc, u32 va, float *out) {
    const u8 *p = pe_va_ptr(&lc->pe, va, 4);
    if (!p) return false;
    u32 bits = rd32(p);
    memcpy(out, &bits, 4);
    return true;
}

static bool read_f64(LiftCtx *lc, u32 va, double *out) {
    const u8 *p = pe_va_ptr(&lc->pe, va, 8);
    if (!p) return false;
    u64 bits = rd64(p);
    memcpy(out, &bits, 8);
    return true;
}

/* ---- per-function symbolic state -------------------------------------------------------------------------------- */

typedef enum {
    VK_NONE = 0,
    VK_INT,
    VK_FLOAT,
    VK_EXPR,
    VK_ADDR,
    VK_CMP,
    VK_BITFIELD,
    VK_SBB, /* carry-flag boolean mask: -1 if cf_true else 0 */
    VK_VPTR, /* loaded vtable pointer of udt_ti */
} ValKind;

typedef struct {
    ValKind kind;
    const char *expr;
    const char *inv_expr; /* for VK_SBB: inverted condition */
    u32 ti;
    u8 size;
    u8 prec; /* 15=atom, 14=postfix, 13=unary, 12=mul, 11=add, 10=shift, 9=rel, 8=eq, 7=bitand, 6=bitxor, 5=bitor, 4=and, 3=or, 2=ternary */
    i64 ival;
    double fval;
    bool is_double;
    bool is_this;
    bool is_ref;
    bool is_temp;
    bool is_sret;
    bool is_local_addr;
    bool is_vptr;
    bool is_str;
    bool is_new_ptr;
    bool side_effect;
    u32 side_effect_line;
    i32 temp_bp;
    u32 local_row; /* if is_local_addr, locals.tsv row */
    u32 udt_ti;
    i32 addr_off;
    u32 reloc_va;
    u32 bf_owner_ti;
    u32 bf_off;
    const char *arr_count; /* for array-new mul/seto/neg/or byte-size computation */
} Val;

typedef struct {
    u32 va;
    u32 type_ti;
} CallSite;

typedef struct {
    u16 base_reg; /* X86_REG_EBP or X86_REG_EBX */
    i32 bp_off;
    u32 ti;
    const char *name;
    const char *decl;
    bool is_param;
    bool is_this;
    u32 scope_start, scope_end;
    u32 local_row;
} LocVar;

typedef struct {
    u32 va;
    u32 ti;
    const char *name;
} LocStatic;

typedef struct {
    i32 bp_off;
    Val val;
} TempSlot;

typedef struct {
    u32 start_idx;
    u32 end_idx; /* exclusive */
    const char *cond;
    const char *desc;
    u32 line;
} AssertSpan;

typedef struct {
    u32 open_idx;   /* branch insn opening this structure */
    u32 else_idx;   /* start of else block (0 = none) */
    u32 close_idx;  /* exclusive end insn index */
    int kind;       /* 1=if, 2=while, 3=for, 4=do */
    u32 step_start, step_end; /* for: step instructions */
    u32 body_start;
    u32 back_jmp_idx;
} CfRegion;

typedef struct {
    LiftCtx *lc;
    Arena ar;
    u32 fr;
    u32 func_va;
    u32 func_size;
    u32 code_end;
    const char *func_name;
    const char *cls_name;
    u32 cls_ti;
    u32 ret_ti;
    u32 open_line, end_line;
    bool is_ctor, is_dtor, is_member, is_static_method, is_void;
    i32 this_bp;
    u16 this_base_reg;
    bool has_this;
    bool has_sret;
    u16 sret_base_reg;
    i32 sret_bp;
    const char *sret_expr;

    VEC(LocVar) locals;
    VEC(LocStatic) statics;
    VEC(CallSite) callsites;
    u32 block_starts[64];
    u32 block_ends[64];
    bool block_only_ucignore[64];
    size_t nblocks;

    X86Insn *insns;
    u32 *insn_lines;
    size_t ninsns;

    VEC(AssertSpan) asserts;
    VEC(CfRegion) regions;

    /* symbolic register & stack state */
    Val gpr[8]; /* 0:EAX 1:ECX 2:EDX 3:EBX 4:ESP 5:EBP 6:ESI 7:EDI */
    Val xmm[8];
    Val st[8];
    int st_top;
    bool has_flags;
    Val cmp_lhs, cmp_rhs;
    bool cmp_is_test;
    bool cmp_is_float;
    bool ah_has_fp_flags;
    u8 cmp_ah_mask;
    bool has_cf;
    const char *cf_true;
    const char *cf_false;
    Val pushes[32];
    int npush;
    TempSlot temps[64];
    int ntemps;
    /* active new-expression wrapper capture */
    bool in_new_ctor;
    const char *new_ctor_cls;
    const char *new_ctor_args;
    const char *new_arr_count;
    bool new_is_array;

    /* outputs */
    StrBuf init_list;
    LiftResult *out;
    int indent;
    bool seen_body_stmt;
} FuncCtx;

static int reg_to_gpr(u16 reg) {
    switch (reg) {
    case X86_REG_EAX:
    case X86_REG_AX:
    case X86_REG_AL:
    case X86_REG_AH: return 0;
    case X86_REG_ECX:
    case X86_REG_CX:
    case X86_REG_CL:
    case X86_REG_CH: return 1;
    case X86_REG_EDX:
    case X86_REG_DX:
    case X86_REG_DL:
    case X86_REG_DH: return 2;
    case X86_REG_EBX:
    case X86_REG_BX:
    case X86_REG_BL:
    case X86_REG_BH: return 3;
    case X86_REG_ESP:
    case X86_REG_SP: return 4;
    case X86_REG_EBP:
    case X86_REG_BP: return 5;
    case X86_REG_ESI:
    case X86_REG_SI: return 6;
    case X86_REG_EDI:
    case X86_REG_DI: return 7;
    default: return -1;
    }
}

static int reg_to_xmm(u16 reg) {
    if (reg >= X86_REG_XMM0 && reg <= X86_REG_XMM7) return (int)(reg - X86_REG_XMM0);
    return -1;
}

static int reg_to_st(u16 reg) {
    if (reg >= X86_REG_ST0 && reg <= X86_REG_ST7) return (int)(reg - X86_REG_ST0);
    return -1;
}

static Val val_none(void) {
    Val v;
    memset(&v, 0, sizeof v);
    return v;
}

static Val val_int(i64 x, u8 size) {
    Val v = val_none();
    v.kind = VK_INT;
    v.ival = x;
    v.size = size ? size : 4;
    v.prec = 15;
    return v;
}

static Val val_float(double x, bool is_double) {
    Val v = val_none();
    v.kind = VK_FLOAT;
    v.fval = x;
    v.is_double = is_double;
    v.ti = is_double ? 0x0041 : 0x0040;
    v.size = is_double ? 8 : 4;
    v.prec = 15;
    return v;
}

static Val val_expr(const char *e, u32 ti, u8 size, u8 prec) {
    Val v = val_none();
    v.kind = VK_EXPR;
    v.expr = e;
    v.ti = ti;
    v.size = size;
    v.prec = prec;
    return v;
}

static void flush_side_effect(FuncCtx *fc, Val *slot, u32 fallback_line);

static void flush_all_side_effects(FuncCtx *fc, u32 fallback_line) {
    for (int i = 0; i < 8; i++) flush_side_effect(fc, &fc->gpr[i], fallback_line);
    for (int i = 0; i < fc->st_top; i++) flush_side_effect(fc, &fc->st[i], fallback_line);
}

static void state_clear_regs(FuncCtx *fc) {
    for (int i = 0; i < 8; i++) fc->gpr[i] = val_none();
    for (int i = 0; i < 8; i++) fc->xmm[i] = val_none();
    fc->st_top = 0;
    fc->has_flags = false;
    fc->ah_has_fp_flags = false;
    fc->cmp_ah_mask = 0;
    fc->has_cf = false;
    fc->npush = 0;
}

static TempSlot *temp_find(FuncCtx *fc, i32 bp_off) {
    for (int i = 0; i < fc->ntemps; i++)
        if (fc->temps[i].bp_off == bp_off) return &fc->temps[i];
    return NULL;
}

static void temp_set(FuncCtx *fc, i32 bp_off, Val v) {
    TempSlot *s = temp_find(fc, bp_off);
    if (s) {
        s->val = v;
        return;
    }
    if (fc->ntemps < (int)COUNTOF(fc->temps)) {
        fc->temps[fc->ntemps].bp_off = bp_off;
        fc->temps[fc->ntemps].val = v;
        fc->ntemps++;
    }
}

static void emit_stmt(FuncCtx *fc, u32 line, bool is_comment, const char *text) {
    LiftStmt s;
    s.line = line;
    s.indent = fc->indent;
    s.is_comment = is_comment;
    s.text = xstrdup(text);
    vec_push(&fc->out->stmts, s);
}

static void emit_unrec(FuncCtx *fc, const X86Insn *in, u32 line) {
    fc->out->insn_unrec++;
    StrBuf sb = {0};
    sb_printf(&sb, "// unrec +0x%04X: %s%s%s", in->va - fc->func_va, in->mnemonic, *in->operands ? " " : "",
              in->operands);
    emit_stmt(fc, line, true, sb_cstr(&sb));
    sb_free(&sb);
}

/* Format a Val as C++ text, applying target type hints (enum, bool, pointer NULL, char, ref/addr). */
static const char *val_fmt(FuncCtx *fc, const Val *v, u32 want_ti, u8 min_prec) {
    LiftCtx *lc = fc->lc;
    u32 eff_ti = want_ti ? want_ti : v->ti;
    if (v->kind == VK_NONE) return NULL;
    if (v->kind == VK_INT) {
        if (v->reloc_va && want_ti) {
            if (ti_is_wchar_ptr(lc, want_ti)) {
                char *ws = read_escaped_wstr(lc, &fc->ar, v->reloc_va, true, true);
                if (ws) return ws;
            } else if (ti_is_char_ptr(lc, want_ti)) {
                char *cs = read_escaped_cstr(lc, &fc->ar, v->reloc_va, true);
                if (cs) return cs;
            }
        }
        if (v->expr && v->is_str) return v->expr;
        if (v->expr && v->reloc_va) return v->expr;
        if (eff_ti) {
            if (ti_is_bool(lc, eff_ti)) return v->ival ? "true" : "false";
            if (ti_is_ptr(lc, eff_ti, NULL) && v->ival == 0) return "NULL";
            if (ti_is_enum(lc, eff_ti)) {
                const char *ec = ti_enum_const(lc, &fc->ar, eff_ti, v->ival, fc->cls_name);
                if (ec) return ec;
            }
            if (ti_is_char(lc, eff_ti)) {
                if (v->ival == '\\') return "'\\\\'";
                if (v->ival == '\'') return "'\\''";
                if (v->ival == '\n') return "'\\n'";
                if (v->ival == '\r') return "'\\r'";
                if (v->ival == '\t') return "'\\t'";
                if (v->ival == 0) return "'\\0'";
                if (v->ival >= 0x20 && v->ival < 0x7F) return arena_printf(&fc->ar, "'%c'", (char)v->ival);
            }
            if (ti_is_float(lc, eff_ti) || ti_is_double(lc, eff_ti)) {
                if (v->ival == 0) return ti_is_double(lc, eff_ti) ? "0.0" : "0.0f";
                if (ti_is_float(lc, eff_ti)) {
                    u32 bits = (u32)v->ival;
                    float fv;
                    memcpy(&fv, &bits, 4);
                    const char *fs = fmt_float(&fc->ar, (double)fv, false);
                    if (fs) return fs;
                }
            }
        }
        if (want_ti) {
            u32 wbase = ti_strip(lc, want_ti);
            if ((wbase == 0x0075 || wbase == 0x0022) && v->ival >= 0 && v->ival <= 65535)
                return arena_printf(&fc->ar, "%lluu", (unsigned long long)v->ival);
        }
        if (v->ival < 0 && v->ival > -1000000) return arena_printf(&fc->ar, "%lld", (long long)v->ival);
        if (v->ival >= 0 && v->ival <= 65535) return arena_printf(&fc->ar, "%lld", (long long)v->ival);
        if (eff_ti && ti_is_signed(lc, eff_ti) && (i32)v->ival < 0 && (i32)v->ival > -1000000)
            return arena_printf(&fc->ar, "%d", (i32)v->ival);
        return arena_printf(&fc->ar, "0x%X", (u32)v->ival);
    }
    if (v->kind == VK_FLOAT) {
        bool dbl = want_ti ? ti_is_double(lc, want_ti) : v->is_double;
        const char *fs = fmt_float(&fc->ar, v->fval, dbl);
        return fs ? fs : (dbl ? "0.0" : "0.0f");
    }
    if (v->kind == VK_ADDR) {
        u32 ref_pointee = 0;
        bool want_ref = want_ti && ti_is_ref(lc, want_ti, &ref_pointee);
        if (v->is_sret) {
            return fc->sret_expr;
        }
        if (v->is_temp) {
            TempSlot *ts = temp_find(fc, v->temp_bp);
            if (ts && ts->val.kind != VK_NONE) return val_fmt(fc, &ts->val, want_ti, min_prec);
            return NULL;
        }
        /* Resolve subobject at addr_off if nonzero or if we want a reference/pointer to a member. */
        if (v->udt_ti && (v->addr_off > 0 || (v->is_this && want_ti && !ti_is_ptr(lc, want_ti, NULL)))) {
            const char *want_cls = NULL;
            if (want_ref && ti_is_udt(lc, ref_pointee)) want_cls = ti_name(lc, ti_resolve(lc, ref_pointee));
            u32 ptr_pointee = 0;
            if (!want_cls && want_ti && ti_is_ptr(lc, want_ti, &ptr_pointee) && ti_is_udt(lc, ptr_pointee))
                want_cls = ti_name(lc, ti_resolve(lc, ptr_pointee));
            MemberHit mh = {0};
            if (resolve_member_rec(lc, &fc->ar, v->udt_ti, (u32)v->addr_off, 0, want_cls, 0, &mh) && !mh.is_base) {
                const char *mem_expr = v->is_this
                                           ? mh.path
                                           : arena_printf(&fc->ar, "%s%s%s", v->expr, v->is_ref ? "." : "->", mh.path);
                if (want_ref) return mem_expr;
                const char *r = arena_printf(&fc->ar, "&%s", mem_expr);
                return min_prec > 13 ? arena_printf(&fc->ar, "(%s)", r) : r;
            }
        }
        if (v->addr_off == 0) {
            if (v->is_this) return want_ref ? "*this" : "this";
            if (v->is_ref) {
                if (want_ref) return v->expr;
                /* If passing a local/member address to a pointer parameter, emit &expr. */
                const char *r = arena_printf(&fc->ar, "&%s", v->expr);
                return min_prec > 13 ? arena_printf(&fc->ar, "(%s)", r) : r;
            }
            if (want_ref) return arena_printf(&fc->ar, "*%s", v->expr);
            return v->expr;
        }
        /* Pointer arithmetic: ptr + N / ptr - N */
        u32 pt = 0;
        if (!v->is_this && !v->is_ref && ti_is_ptr(lc, v->ti, &pt)) {
            u32 esz = ti_size(lc, pt);
            if (esz == 0) esz = 1;
            if (v->addr_off % (i32)esz == 0) {
                i32 delta = v->addr_off / (i32)esz;
                const char *r = delta > 0 ? arena_printf(&fc->ar, "%s + %d", v->expr, delta)
                                          : arena_printf(&fc->ar, "%s - %d", v->expr, -delta);
                return min_prec > 11 ? arena_printf(&fc->ar, "(%s)", r) : r;
            }
        }
        return NULL;
    }
    if (v->kind == VK_EXPR || v->kind == VK_CMP) {
        if (!v->expr) return NULL;
        if (min_prec > 0 && v->prec < min_prec) return arena_printf(&fc->ar, "(%s)", v->expr);
        return v->expr;
    }
    if (v->kind == VK_BITFIELD) {
        return v->expr;
    }
    return NULL;
}

static const LocVar *find_local_bp(const FuncCtx *fc, u16 base_reg, i32 bp_off, u32 insn_off) {
    const LocVar *best = NULL;
    u32 best_span = 0xFFFFFFFFu;
    for (size_t i = 0; i < fc->locals.len; i++) {
        const LocVar *lv = &fc->locals.data[i];
        if (lv->base_reg != base_reg || lv->bp_off != bp_off) continue;
        if (insn_off >= lv->scope_start && insn_off <= lv->scope_end) {
            u32 span = lv->scope_end - lv->scope_start;
            if (span <= best_span) {
                best_span = span;
                best = lv;
            }
        }
    }
    if (!best) {
        for (size_t i = 0; i < fc->locals.len; i++) {
            if (fc->locals.data[i].base_reg == base_reg && fc->locals.data[i].bp_off == bp_off)
                return &fc->locals.data[i];
        }
    }
    return best;
}

/* Also check if bp_off falls inside a struct/array local variable at [lv->bp_off, lv->bp_off + size). */
static const LocVar *find_local_containing(const FuncCtx *fc, u16 base_reg, i32 bp_off, u32 insn_off, u32 *inner_off) {
    for (size_t i = 0; i < fc->locals.len; i++) {
        const LocVar *lv = &fc->locals.data[i];
        if (lv->base_reg != base_reg || insn_off < lv->scope_start || insn_off > lv->scope_end) continue;
        u32 sz = ti_size(fc->lc, lv->ti);
        if (sz > 4 && bp_off >= lv->bp_off && bp_off < lv->bp_off + (i32)sz) {
            if (inner_off) *inner_off = (u32)(bp_off - lv->bp_off);
            return lv;
        }
    }
    return NULL;
}

static const LocStatic *find_local_static(const FuncCtx *fc, u32 va) {
    for (size_t i = 0; i < fc->statics.len; i++)
        if (fc->statics.data[i].va == va) return &fc->statics.data[i];
    return NULL;
}

/* Make a Val representing a named variable (local, param, global) of type ti. */
static Val make_var_val(FuncCtx *fc, const char *name, u32 ti, u8 access_size, bool is_this) {
    LiftCtx *lc = fc->lc;
    u32 pointee = 0;
    if (is_this) {
        Val v = val_none();
        v.kind = VK_ADDR;
        v.expr = "this";
        v.ti = ti;
        v.size = 4;
        v.prec = 15;
        v.is_this = true;
        if (fc->cls_ti) v.udt_ti = fc->cls_ti;
        else if (ti_is_ptr(lc, ti, &pointee)) v.udt_ti = ti_resolve(lc, pointee);
        return v;
    }
    if (ti_is_ref(lc, ti, &pointee)) {
        Val v = val_none();
        v.kind = VK_ADDR;
        v.expr = arena_strdup(&fc->ar, name);
        v.ti = pointee;
        v.size = 4;
        v.prec = 15;
        v.is_ref = true;
        if (ti_is_udt(lc, pointee)) v.udt_ti = ti_resolve(lc, pointee);
        return v;
    }
    if (ti_is_ptr(lc, ti, &pointee)) {
        Val v = val_none();
        v.kind = VK_ADDR;
        v.expr = arena_strdup(&fc->ar, name);
        v.ti = ti;
        v.size = 4;
        v.prec = 15;
        v.is_ref = false;
        if (ti_is_udt(lc, pointee)) v.udt_ti = ti_resolve(lc, pointee);
        return v;
    }
    return val_expr(arena_strdup(&fc->ar, name), ti, access_size ? access_size : (u8)ti_size(lc, ti), 15);
}

/* Resolve a memory operand `[mem]` to either its lvalue Val (for read) or target lvalue string + type (for write). */
typedef struct {
    bool ok;
    bool is_temp;
    bool is_vptr;
    bool is_bitfield_word;
    i32 temp_bp;
    const char *lval;
    u32 ti;
    u8 size;
    u32 bf_owner_ti;
    u32 bf_off;
    Val read_val; /* for reads: may be VK_ADDR (for pointers/refs) or VK_FLOAT (for .rdata float literals) */
} MemRef;

static MemRef resolve_mem(FuncCtx *fc, const X86Insn *in, const X86Op *op, u32 insn_off, bool is_write) {
    MemRef mr;
    memset(&mr, 0, sizeof mr);
    mr.size = op->size;
    LiftCtx *lc = fc->lc;

    /* 1. [ebp + disp] or [ebx + disp] (local, parameter, hidden sret, or compiler temp) */
    if ((op->base == X86_REG_EBP || (op->base == X86_REG_EBX && fc->gpr[3].kind == VK_NONE)) &&
        op->index == X86_REG_INVALID) {
        u16 breg = op->base;
        i32 off = (i32)op->disp;
        /* Hidden sret pointer (usually [ebp+8] or [ebx+8] when returning UDT by value). */
        if (fc->has_sret && breg == fc->sret_base_reg && off == fc->sret_bp) {
            mr.ok = true;
            mr.ti = fc->ret_ti;
            Val sv = val_none();
            sv.kind = VK_ADDR;
            sv.is_sret = true;
            sv.ti = fc->ret_ti;
            sv.udt_ti = ti_resolve(lc, fc->ret_ti);
            sv.size = 4;
            sv.prec = 15;
            mr.read_val = sv;
            return mr;
        }
        const LocVar *lv = find_local_bp(fc, breg, off, insn_off);
        if (lv) {
            u32 lsz = ti_size(lc, lv->ti);
            if (op->size > 0 && lsz > op->size) {
                MemberHit mh = {0};
                if (ti_is_udt(lc, lv->ti) &&
                    resolve_member_rec(lc, &fc->ar, lv->ti, 0, op->size, NULL, 0, &mh)) {
                    mr.ok = true;
                    mr.lval = arena_printf(&fc->ar, "%s.%s", lv->name, mh.path);
                    mr.ti = mh.ti;
                    mr.read_val = make_var_val(fc, mr.lval, mh.ti, op->size, false);
                    return mr;
                }
                u32 elem_ti = 0, arr_sz = 0;
                if (ti_is_array(lc, lv->ti, &elem_ti, &arr_sz) && ti_size(lc, elem_ti) == op->size) {
                    mr.ok = true;
                    mr.lval = arena_printf(&fc->ar, "%s[0]", lv->name);
                    mr.ti = elem_ti;
                    mr.read_val = make_var_val(fc, mr.lval, elem_ti, op->size, false);
                    return mr;
                }
            }
            mr.ok = true;
            mr.lval = arena_strdup(&fc->ar, lv->name);
            mr.ti = lv->ti;
            mr.read_val = make_var_val(fc, lv->name, lv->ti, op->size, lv->is_this);
            return mr;
        }
        u32 inner = 0;
        const LocVar *cont = find_local_containing(fc, breg, off, insn_off, &inner);
        if (cont) {
            MemberHit mh = {0};
            if (ti_is_udt(lc, cont->ti) &&
                resolve_member_rec(lc, &fc->ar, cont->ti, inner, op->size, NULL, 0, &mh)) {
                mr.ok = true;
                mr.lval = arena_printf(&fc->ar, "%s.%s", cont->name, mh.path);
                mr.ti = mh.ti;
                mr.read_val = make_var_val(fc, mr.lval, mh.ti, op->size, false);
                return mr;
            }
            u32 elem_ti = 0, arr_sz = 0;
            if (ti_is_array(lc, cont->ti, &elem_ti, &arr_sz)) {
                u32 esz = ti_size(lc, elem_ti);
                if (esz > 0 && inner % esz == 0) {
                    mr.ok = true;
                    mr.lval = arena_printf(&fc->ar, "%s[%u]", cont->name, inner / esz);
                    mr.ti = elem_ti;
                    mr.read_val = make_var_val(fc, mr.lval, elem_ti, op->size, false);
                    return mr;
                }
            }
        }
        /* Unnamed negative stack offset = compiler temporary! */
        if (breg == X86_REG_EBP && off < 0) {
            mr.ok = true;
            mr.is_temp = true;
            mr.temp_bp = off;
            TempSlot *ts = temp_find(fc, off);
            if (ts) mr.read_val = ts->val;
            return mr;
        }
        return mr;
    }

    /* 2. [disp] (absolute address: global, static, float/double constant in .rdata) */
    if (op->base == X86_REG_INVALID && op->index == X86_REG_INVALID && op->seg == X86_REG_INVALID) {
        u32 va = (u32)op->disp;
        if (in->disp_size == 4 && has_reloc(lc, in->va + in->disp_offset)) {
            const LocStatic *ls = find_local_static(fc, va);
            if (ls) {
                mr.ok = true;
                mr.lval = arena_strdup(&fc->ar, ls->name);
                mr.ti = ls->ti;
                mr.read_val = make_var_val(fc, ls->name, ls->ti, op->size, false);
                return mr;
            }
            i64 gr = global_row_at(lc, va);
            if (gr >= 0) {
                const char *gname = tsv_cell(lc->t_glob, (size_t)gr, (size_t)lc->cg_name);
                u32 gti = (u32)u64_cell(tsv_cell(lc->t_glob, (size_t)gr, (size_t)lc->cg_type));
                u32 gsz = ti_size(lc, gti);
                if (op->size > 0 && gsz > op->size) {
                    MemberHit mh = {0};
                    if (ti_is_udt(lc, gti) &&
                        resolve_member_rec(lc, &fc->ar, gti, 0, op->size, NULL, 0, &mh)) {
                        mr.ok = true;
                        mr.lval = arena_printf(&fc->ar, "%s.%s", gname, mh.path);
                        mr.ti = mh.ti;
                        mr.read_val = make_var_val(fc, mr.lval, mh.ti, op->size, false);
                        return mr;
                    }
                    u32 elem_ti = 0, arr_sz = 0;
                    if (ti_is_array(lc, gti, &elem_ti, &arr_sz) && ti_size(lc, elem_ti) == op->size) {
                        mr.ok = true;
                        mr.lval = arena_printf(&fc->ar, "%s[0]", gname);
                        mr.ti = elem_ti;
                        mr.read_val = make_var_val(fc, mr.lval, elem_ti, op->size, false);
                        return mr;
                    }
                }
                mr.ok = true;
                mr.lval = arena_strdup(&fc->ar, gname);
                mr.ti = gti;
                mr.read_val = make_var_val(fc, gname, gti, op->size, false);
                return mr;
            }
            const GlobRange *gc = global_containing(lc, va);
            if (gc) {
                const char *gname = tsv_cell(lc->t_glob, gc->row, (size_t)lc->cg_name);
                u32 gti = (u32)u64_cell(tsv_cell(lc->t_glob, gc->row, (size_t)lc->cg_type));
                u32 rel = va - gc->va;
                MemberHit mh = {0};
                if (ti_is_udt(lc, gti) && resolve_member_rec(lc, &fc->ar, gti, rel, op->size, NULL, 0, &mh)) {
                    mr.ok = true;
                    mr.lval = arena_printf(&fc->ar, "%s.%s", gname, mh.path);
                    mr.ti = mh.ti;
                    mr.read_val = make_var_val(fc, mr.lval, mh.ti, op->size, false);
                    return mr;
                }
                u32 elem_ti = 0, arr_sz = 0;
                if (ti_is_array(lc, gti, &elem_ti, &arr_sz)) {
                    u32 esz = ti_size(lc, elem_ti);
                    if (esz > 0 && rel % esz == 0) {
                        mr.ok = true;
                        mr.lval = arena_printf(&fc->ar, "%s[%u]", gname, rel / esz);
                        mr.ti = elem_ti;
                        mr.read_val = make_var_val(fc, mr.lval, elem_ti, op->size, false);
                        return mr;
                    }
                }
            }
            /* __LINE__Var static (in publics.tsv, not globals.tsv) */
            if (!is_write && op->size == 4) {
                const u64 *pr = umap_get(&lc->pub_by_va, va);
                if (pr && str_prefix(tsv_cell(lc->t_pub, *pr, (size_t)lc->cp_name), "?__LINE__Var@")) {
                    const u8 *lp = pe_va_ptr(&lc->pe, va, 4);
                    if (lp) {
                        mr.ok = true;
                        mr.ti = 0x0074;
                        mr.read_val = val_int((i32)rd32(lp), 4);
                        return mr;
                    }
                }
            }
            /* Floating-point constant in .rdata (__real@...) */
            if (!is_write && (op->size == 4 || op->size == 8)) {
                const u64 *pr = umap_get(&lc->pub_by_va, va);
                bool is_real_pub = pr && str_prefix(tsv_cell(lc->t_pub, *pr, (size_t)lc->cp_name), "__real@");
                const PeSection *sec = va >= lc->pe.image_base ? pe_section_at(&lc->pe, va - lc->pe.image_base) : NULL;
                bool is_rdata = sec && !(sec->characteristics & PE_SCN_CODE) && strcmp(sec->name, ".rdata") == 0;
                if (is_real_pub || is_rdata) {
                    if (op->size == 4) {
                        float fv;
                        if (read_f32(lc, va, &fv)) {
                            mr.ok = true;
                            mr.ti = 0x0040;
                            mr.read_val = val_float((double)fv, false);
                            return mr;
                        }
                    } else {
                        double dv;
                        if (read_f64(lc, va, &dv)) {
                            mr.ok = true;
                            mr.ti = 0x0041;
                            mr.read_val = val_float(dv, true);
                            return mr;
                        }
                    }
                }
            }
        }
        return mr;
    }

    /* 3. [base + disp] (deref pointer, member access, reference access, vtable slot lookup) */
    if (op->base != X86_REG_INVALID && op->index == X86_REG_INVALID) {
        int b = reg_to_gpr(op->base);
        if (b < 0 || fc->gpr[b].kind == VK_NONE) return mr;
        const Val *bv = &fc->gpr[b];
        if (bv->kind == VK_VPTR && !is_write && op->disp >= 0) {
            u32 mfunc_ti = 0;
            const char *vname = find_vmethod(lc, bv->udt_ti, (u32)op->disp, &mfunc_ti, 0);
            if (vname) {
                mr.ok = true;
                mr.is_vptr = true;
                mr.ti = mfunc_ti;
                mr.read_val = val_expr(arena_strdup(&fc->ar, vname), mfunc_ti, 4, 15);
                mr.read_val.is_vptr = true;
                return mr;
            }
            return mr;
        }
        if (bv->kind == VK_ADDR) {
            i64 tot = (i64)bv->addr_off + op->disp;
            if (tot >= 0 && bv->udt_ti) {
                MemberHit mh = {0};
                if (resolve_member_rec(lc, &fc->ar, bv->udt_ti, (u32)tot, op->size, NULL, 0, &mh)) {
                    mr.ok = true;
                    mr.is_vptr = mh.is_vptr;
                    mr.is_bitfield_word = mh.is_bitfield_word;
                    mr.bf_owner_ti = mh.bf_owner_ti;
                    mr.bf_off = mh.bf_off;
                    mr.ti = mh.ti;
                    mr.lval = bv->is_this ? mh.path
                                          : arena_printf(&fc->ar, "%s%s%s", bv->expr, bv->is_ref ? "." : "->", mh.path);
                    if (mh.is_vptr && !is_write) {
                        Val vv = val_none();
                        vv.kind = VK_VPTR;
                        vv.udt_ti = bv->udt_ti;
                        vv.size = 4;
                        mr.read_val = vv;
                    } else if (mh.is_bitfield_word) {
                        Val v = val_none();
                        v.kind = VK_BITFIELD;
                        v.expr = mr.lval;
                        v.ti = mh.ti;
                        v.size = op->size;
                        v.bf_owner_ti = mh.bf_owner_ti;
                        v.bf_off = mh.bf_off;
                        mr.read_val = v;
                    } else {
                        mr.read_val = make_var_val(fc, mr.lval, mh.ti, op->size, false);
                    }
                    return mr;
                }
                if (tot == 0 && !is_write && op->size == 4 && find_vmethod(lc, bv->udt_ti, 0, NULL, 0) != NULL) {
                    mr.ok = true;
                    mr.is_vptr = true;
                    Val vv = val_none();
                    vv.kind = VK_VPTR;
                    vv.udt_ti = bv->udt_ti;
                    vv.size = 4;
                    mr.read_val = vv;
                    return mr;
                }
            }
            if (tot == 0 && !bv->is_this) {
                u32 pointee = 0;
                if (bv->is_ref) {
                    mr.ok = true;
                    mr.lval = bv->expr;
                    mr.ti = bv->ti;
                    mr.read_val = make_var_val(fc, bv->expr, bv->ti, op->size, false);
                    return mr;
                }
                if (ti_is_ptr(lc, bv->ti, &pointee)) {
                    mr.ok = true;
                    mr.lval = arena_printf(&fc->ar, "*%s", bv->expr);
                    mr.ti = pointee;
                    mr.read_val = make_var_val(fc, mr.lval, pointee, op->size, false);
                    return mr;
                }
            }
            /* Pointer indexing with constant offset: ptr[idx] */
            u32 pointee = 0;
            if (tot > 0 && !bv->is_this && !bv->is_ref && ti_is_ptr(lc, bv->ti, &pointee)) {
                u32 esz = ti_size(lc, pointee);
                if (esz > 0 && tot % esz == 0) {
                    mr.ok = true;
                    mr.lval = arena_printf(&fc->ar, "%s[%lld]", bv->expr, (long long)(tot / esz));
                    mr.ti = pointee;
                    mr.read_val = make_var_val(fc, mr.lval, pointee, op->size, false);
                    return mr;
                }
            }
        }
        return mr;
    }

    /* 4. [base + index*scale + disp] (array indexing: arr[idx] or ptr[idx]) */
    if (op->base != X86_REG_INVALID && op->index != X86_REG_INVALID) {
        int b = reg_to_gpr(op->base), x = reg_to_gpr(op->index);
        if (b >= 0 && x >= 0 && fc->gpr[b].kind == VK_ADDR && fc->gpr[x].kind != VK_NONE) {
            const Val *bv = &fc->gpr[b];
            const char *idx_s = val_fmt(fc, &fc->gpr[x], 0, 0);
            if (!idx_s) return mr;
            i64 tot = (i64)bv->addr_off + op->disp;
            u32 pointee = 0;
            if (tot == 0 && !bv->is_this && !bv->is_ref && ti_is_ptr(lc, bv->ti, &pointee)) {
                u32 esz = ti_size(lc, pointee);
                if (esz == op->scale || (op->scale == 1 && esz == 1)) {
                    mr.ok = true;
                    mr.lval = arena_printf(&fc->ar, "%s[%s]", bv->expr, idx_s);
                    mr.ti = pointee;
                    mr.read_val = make_var_val(fc, mr.lval, pointee, op->size, false);
                    return mr;
                }
            }
            if (tot >= 0 && bv->udt_ti) {
                MemberHit mh = {0};
                if (resolve_member_rec(lc, &fc->ar, bv->udt_ti, (u32)tot, 0, NULL, 0, &mh)) {
                    u32 elem_ti = 0, arr_sz = 0;
                    if (ti_is_array(lc, mh.ti, &elem_ti, &arr_sz) && ti_size(lc, elem_ti) == op->scale) {
                        const char *base_s = bv->is_this ? mh.path
                                                         : arena_printf(&fc->ar, "%s%s%s", bv->expr,
                                                                        bv->is_ref ? "." : "->", mh.path);
                        mr.ok = true;
                        mr.lval = arena_printf(&fc->ar, "%s[%s]", base_s, idx_s);
                        mr.ti = elem_ti;
                        mr.read_val = make_var_val(fc, mr.lval, elem_ti, op->size, false);
                        return mr;
                    }
                }
            }
        }
    }

    /* 5. [index*scale + disp] (global array: g_arr[idx]) */
    if (op->base == X86_REG_INVALID && op->index != X86_REG_INVALID && in->disp_size == 4 &&
        has_reloc(lc, in->va + in->disp_offset)) {
        int x = reg_to_gpr(op->index);
        u32 va = (u32)op->disp;
        i64 gr = global_row_at(lc, va);
        if (x >= 0 && gr >= 0 && fc->gpr[x].kind != VK_NONE) {
            const char *idx_s = val_fmt(fc, &fc->gpr[x], 0, 0);
            const char *gname = tsv_cell(lc->t_glob, (size_t)gr, (size_t)lc->cg_name);
            u32 gti = (u32)u64_cell(tsv_cell(lc->t_glob, (size_t)gr, (size_t)lc->cg_type));
            u32 elem_ti = 0, arr_sz = 0;
            if (idx_s && ti_is_array(lc, gti, &elem_ti, &arr_sz) && ti_size(lc, elem_ti) == op->scale) {
                mr.ok = true;
                mr.lval = arena_printf(&fc->ar, "%s[%s]", gname, idx_s);
                mr.ti = elem_ti;
                mr.read_val = make_var_val(fc, mr.lval, elem_ti, op->size, false);
                return mr;
            }
        }
    }

    return mr;
}

/* Read an operand (REG, IMM, or MEM) into a Val. */
static Val read_op(FuncCtx *fc, const X86Insn *in, const X86Op *op, u32 insn_off) {
    LiftCtx *lc = fc->lc;
    if (op->kind == X86OP_REG) {
        int g = reg_to_gpr(op->reg);
        if (g >= 0) {
            Val v = fc->gpr[g];
            fc->gpr[g].side_effect = false;
            v.side_effect = false;
            return v;
        }
        int x = reg_to_xmm(op->reg);
        if (x >= 0) return fc->xmm[x];
        int s = reg_to_st(op->reg);
        if (s >= 0 && s < fc->st_top) {
            Val v = fc->st[fc->st_top - 1 - s];
            fc->st[fc->st_top - 1 - s].side_effect = false;
            v.side_effect = false;
            return v;
        }
        return val_none();
    }
    if (op->kind == X86OP_IMM) {
        Val v = val_int(op->imm, op->size);
        if (in->imm_size == 4 && has_reloc(lc, in->va + in->imm_offset)) {
            u32 va = (u32)op->imm;
            v.reloc_va = va;
            if (is_vtable_va(lc, va)) {
                v.is_vptr = true;
                return v;
            }
            const LocStatic *ls = find_local_static(fc, va);
            if (ls) {
                v.kind = VK_ADDR;
                v.expr = arena_strdup(&fc->ar, ls->name);
                v.ti = ls->ti;
                v.is_ref = true;
                if (ti_is_udt(lc, ls->ti)) v.udt_ti = ti_resolve(lc, ls->ti);
                return v;
            }
            i64 gr = global_row_at(lc, va);
            if (gr >= 0) {
                const char *gn = tsv_cell(lc->t_glob, (size_t)gr, (size_t)lc->cg_name);
                u32 gti = (u32)u64_cell(tsv_cell(lc->t_glob, (size_t)gr, (size_t)lc->cg_type));
                v.kind = VK_ADDR;
                v.expr = arena_strdup(&fc->ar, gn);
                v.ti = gti;
                v.is_ref = true;
                if (ti_is_udt(lc, gti)) v.udt_ti = ti_resolve(lc, gti);
                return v;
            }
            i64 fr = func_row_at(lc, va);
            if (fr >= 0) {
                v.kind = VK_EXPR;
                v.expr = arena_strdup(&fc->ar, tsv_cell(lc->t_func, (size_t)fr, (size_t)lc->cf_name));
                return v;
            }
            const u64 *pubr = umap_get(&lc->pub_by_va, va);
            const char *pname = pubr ? tsv_cell(lc->t_pub, (size_t)*pubr, (size_t)lc->cp_name) : NULL;
            if (pname && str_prefix(pname, "??_C@_1")) {
                char *ws = read_escaped_wstr(lc, &fc->ar, va, true, true);
                if (ws) {
                    v.expr = ws;
                    v.is_str = true;
                    v.ti = 0x0471;
                    return v;
                }
            }
            if (!pname || !str_prefix(pname, "??_C@_0")) {
                char *ws = read_escaped_wstr(lc, &fc->ar, va, false, false);
                if (ws) {
                    v.expr = ws;
                    v.is_str = true;
                    v.ti = 0x0471;
                    return v;
                }
            }
            char *cs = read_escaped_cstr(lc, &fc->ar, va, true);
            if (cs) {
                v.expr = cs;
                v.is_str = true;
                v.ti = 0x0470;
                return v;
            }
        }
        return v;
    }
    if (op->kind == X86OP_MEM) {
        MemRef mr = resolve_mem(fc, in, op, insn_off, false);
        if (mr.ok) return mr.read_val;
    }
    return val_none();
}

/* Flush any unconsumed side-effect call result sitting in EAX/ST0 before it is overwritten. */
static void flush_side_effect(FuncCtx *fc, Val *slot, u32 fallback_line) {
    if (slot->side_effect && slot->expr) {
        emit_stmt(fc, slot->side_effect_line ? slot->side_effect_line : fallback_line, false,
                  arena_printf(&fc->ar, "%s;", slot->expr));
        slot->side_effect = false;
    }
}

/* ---- condition & comparison helpers ----------------------------------------------------------------------------- */

static const char *jcc_op(u32 id, bool invert, bool is_float) {
    switch (id) {
    case X86_INS_JE: return invert ? "!=" : "==";
    case X86_INS_JNE: return invert ? "==" : "!=";
    case X86_INS_JL: return invert ? ">=" : "<";
    case X86_INS_JLE: return invert ? ">" : "<=";
    case X86_INS_JG: return invert ? "<=" : ">";
    case X86_INS_JGE: return invert ? "<" : ">=";
    case X86_INS_JB: return invert ? (is_float ? ">=" : ">=") : "<";
    case X86_INS_JBE: return invert ? ">" : "<=";
    case X86_INS_JA: return invert ? "<=" : ">";
    case X86_INS_JAE: return invert ? "<" : ">=";
    default: return NULL;
    }
}

static const char *setcc_op(u32 id) {
    switch (id) {
    case X86_INS_SETE: return "==";
    case X86_INS_SETNE: return "!=";
    case X86_INS_SETL:
    case X86_INS_SETB: return "<";
    case X86_INS_SETLE:
    case X86_INS_SETBE: return "<=";
    case X86_INS_SETG:
    case X86_INS_SETA: return ">";
    case X86_INS_SETGE:
    case X86_INS_SETAE: return ">=";
    default: return NULL;
    }
}

static bool is_jcc(u32 id) {
    return jcc_op(id, false, false) != NULL || id == X86_INS_JP || id == X86_INS_JNP;
}

static const char *fp_ah_jcc_op(u8 mask, u32 jcc_id, bool invert) {
    /* Taken-branch condition for x87 fnstsw / SSE2 lahf + `test ah, mask` + jcc. */
    const char *taken = NULL, *fall = NULL;
    if (mask == 0x44) { /* ZF|PF (C3|C2): odd parity (jnp) iff equal; even parity (jp) iff != or NaN */
        if (jcc_id == X86_INS_JP) { taken = "!="; fall = "=="; }
        else if (jcc_id == X86_INS_JNP) { taken = "=="; fall = "!="; }
    } else if (mask == 0x41) { /* C3|C0: 0 if >; 1 bit if < or ==; 2 bits if NaN */
        if (jcc_id == X86_INS_JP || jcc_id == X86_INS_JE) { taken = ">"; fall = "<="; }
        else if (jcc_id == X86_INS_JNP || jcc_id == X86_INS_JNE) { taken = "<="; fall = ">"; }
    } else if (mask == 0x05) { /* C2|C0: 0 if >=; 1 bit if <; 2 bits if NaN */
        if (jcc_id == X86_INS_JP || jcc_id == X86_INS_JE) { taken = ">="; fall = "<"; }
        else if (jcc_id == X86_INS_JNP || jcc_id == X86_INS_JNE) { taken = "<"; fall = ">="; }
    } else if (mask == 0x01) { /* C0: 1 if < */
        if (jcc_id == X86_INS_JE) { taken = ">="; fall = "<"; }
        else if (jcc_id == X86_INS_JNE) { taken = "<"; fall = ">="; }
    } else if (mask == 0x40) { /* C3: 1 if == */
        if (jcc_id == X86_INS_JE) { taken = "!="; fall = "=="; }
        else if (jcc_id == X86_INS_JNE) { taken = "=="; fall = "!="; }
    }
    return invert ? fall : taken;
}

static const char *format_condition(FuncCtx *fc, u32 jcc_id, bool invert) {
    if (!fc->has_flags) return NULL;
    const char *op = fc->cmp_ah_mask ? fp_ah_jcc_op(fc->cmp_ah_mask, jcc_id, invert)
                                     : jcc_op(jcc_id, invert, fc->cmp_is_float);
    if (!op) return NULL;
    const Val *l = &fc->cmp_lhs, *r = &fc->cmp_rhs;
    if (fc->cmp_is_test) {
        const char *ls = val_fmt(fc, l, 0, 0);
        if (!ls) return NULL;
        /* test reg, reg -> reg != 0 / reg == 0 */
        if (r->kind == VK_NONE || (l->expr && r->expr && strcmp(l->expr, r->expr) == 0)) {
            if (strcmp(op, "!=") == 0) return ls;
            if (strcmp(op, "==") == 0) {
                if (l->prec < 13) return arena_printf(&fc->ar, "!(%s)", ls);
                return arena_printf(&fc->ar, "!%s", ls);
            }
            return arena_printf(&fc->ar, "%s %s 0", ls, op);
        }
        const char *rs = val_fmt(fc, r, 0, 7);
        if (!rs) return NULL;
        return arena_printf(&fc->ar, "(%s & %s) %s 0", ls, rs, op);
    }
    /* cmp lhs, rhs */
    if (l->kind == VK_CMP && r->kind == VK_INT && r->ival == 0) {
        if (strcmp(op, "!=") == 0) return l->expr;
        if (strcmp(op, "==") == 0) return arena_printf(&fc->ar, "!(%s)", l->expr);
    }
    u32 hint = l->ti ? l->ti : r->ti;
    const char *ls = val_fmt(fc, l, r->ti ? r->ti : 0, 10);
    const char *rs = val_fmt(fc, r, hint, 10);
    if (!ls || !rs) return NULL;
    /* bool == true -> bool; bool == false -> !bool */
    if (ti_is_bool(fc->lc, l->ti) && r->kind == VK_INT) {
        bool want_true = (strcmp(op, "!=") == 0 && r->ival == 0) || (strcmp(op, "==") == 0 && r->ival != 0);
        bool want_false = (strcmp(op, "==") == 0 && r->ival == 0) || (strcmp(op, "!=") == 0 && r->ival != 0);
        if (want_true) return ls;
        if (want_false) return l->prec < 13 ? arena_printf(&fc->ar, "!(%s)", ls) : arena_printf(&fc->ar, "!%s", ls);
    }
    return arena_printf(&fc->ar, "%s %s %s", ls, op, rs);
}

/* ---- binary / assignment operator sugar ------------------------------------------------------------------------- */

static bool is_binary_op_method(const char *mname, const char **sym) {
    static const char *const ops[] = {">>", "<<", "=", "+=", "-=", "*=", "/=", "==", "!=", "<=", ">=", "<", ">", "+",
                                      "-",  "*",  "/", "&",  "|",  "^"};
    if (!str_prefix(mname, "operator")) return false;
    const char *rest = mname + 8;
    for (size_t i = 0; i < COUNTOF(ops); i++) {
        size_t len = strlen(ops[i]);
        if (strncmp(rest, ops[i], len) == 0 &&
            (rest[len] == '\0' || (rest[len] == '<' && (ops[i][0] != '<' || len == 2)))) {
            *sym = ops[i];
            return true;
        }
    }
    return false;
}

static bool is_ctor_name(const char *name, const char *cls) {
    if (!*cls) return false;
    const char *ln = last_comp(name), *lc = last_comp(cls);
    return *ln != '~' && (strcmp(ln, lc) == 0 || same_base_ident(ln, lc));
}

static bool is_dtor_name(const char *name, const char *cls) {
    if (!*cls) return false;
    const char *ln = last_comp(name), *lc = last_comp(cls);
    return *ln == '~' && (strcmp(ln + 1, lc) == 0 || same_base_ident(ln + 1, lc));
}

/* ---- call lifting ----------------------------------------------------------------------------------------------- */

static i64 find_insn_at_va(const FuncCtx *fc, u32 va, u32 epilogue_va);
static bool lift_one_insn(FuncCtx *fc, size_t *idx_io, u32 epilogue_va, bool *stop_for_branch);

static u32 find_callsite_ti(const FuncCtx *fc, u32 call_va) {
    for (size_t i = 0; i < fc->callsites.len; i++) {
        if (fc->callsites.data[i].va == call_va) return fc->callsites.data[i].type_ti;
    }
    return 0;
}

static bool try_lift_new_wrapper(FuncCtx *fc, size_t *idx_io, u32 epilogue_va, bool is_arr_new) {
    LiftCtx *lc = fc->lc;
    size_t i1 = *idx_io + 1;
    if (i1 + 4 >= fc->ninsns) return false;
    const X86Insn *m1 = &fc->insns[i1], *c2 = &fc->insns[i1 + 1], *j3 = &fc->insns[i1 + 2];
    if (m1->id != X86_INS_MOV || m1->ops[0].kind != X86OP_MEM || m1->ops[0].base != X86_REG_EBP ||
        m1->ops[0].index != X86_REG_INVALID || m1->ops[0].disp >= 0 || m1->ops[1].kind != X86OP_REG ||
        m1->ops[1].reg != X86_REG_EAX)
        return false;
    i32 t_raw = (i32)m1->ops[0].disp;
    if (c2->id != X86_INS_CMP || c2->ops[0].kind != X86OP_MEM || c2->ops[0].base != X86_REG_EBP ||
        c2->ops[0].disp != t_raw || c2->ops[1].kind != X86OP_IMM || c2->ops[1].imm != 0)
        return false;
    if (j3->id != X86_INS_JE || j3->ops[0].kind != X86OP_IMM) return false;
    i64 l_null = find_insn_at_va(fc, (u32)j3->ops[0].imm, epilogue_va);
    if (l_null <= (i64)(i1 + 3) || l_null >= (i64)fc->ninsns) return false;
    const X86Insn *mnull = &fc->insns[l_null];
    const X86Insn *jdone = &fc->insns[l_null - 1];
    const X86Insn *mres = &fc->insns[l_null - 2];
    if (mnull->id != X86_INS_MOV || mnull->ops[0].kind != X86OP_MEM || mnull->ops[0].base != X86_REG_EBP ||
        mnull->ops[0].disp >= 0 || mnull->ops[1].kind != X86OP_IMM || mnull->ops[1].imm != 0)
        return false;
    i32 t_res = (i32)mnull->ops[0].disp;
    if (jdone->id != X86_INS_JMP || jdone->ops[0].kind != X86OP_IMM ||
        find_insn_at_va(fc, (u32)jdone->ops[0].imm, epilogue_va) != l_null + 1)
        return false;
    if (mres->id != X86_INS_MOV || mres->ops[0].kind != X86OP_MEM || mres->ops[0].base != X86_REG_EBP ||
        mres->ops[0].disp != t_res || mres->ops[1].kind != X86OP_REG)
        return false;

    Val np = val_none();
    np.kind = VK_ADDR;
    np.is_new_ptr = true;
    np.expr = "__new_ptr";
    np.size = 4;
    np.prec = 15;
    temp_set(fc, t_raw, np);

    size_t prev_stmts = fc->out->stmts.len;
    u32 prev_unrec = fc->out->insn_unrec;
    fc->in_new_ctor = true;
    fc->new_ctor_cls = NULL;
    fc->new_ctor_args = NULL;
    fc->new_arr_count = NULL;
    fc->new_is_array = is_arr_new;
    bool ok = true;
    for (size_t k = i1 + 3; k < (size_t)(l_null - 2); k++) {
        bool br = false;
        if (!lift_one_insn(fc, &k, epilogue_va, &br)) {
            ok = false;
            break;
        }
    }
    fc->in_new_ctor = false;
    if (ok && fc->new_ctor_cls && fc->out->insn_unrec == prev_unrec && fc->out->stmts.len == prev_stmts) {
        const char *nexpr;
        if (fc->new_is_array) {
            nexpr = arena_printf(&fc->ar, "new %s[%s]", fc->new_ctor_cls,
                                 fc->new_arr_count ? fc->new_arr_count : "");
        } else if (fc->new_ctor_args && *fc->new_ctor_args) {
            nexpr = arena_printf(&fc->ar, "new %s(%s)", fc->new_ctor_cls, fc->new_ctor_args);
        } else {
            nexpr = arena_printf(&fc->ar, "new %s", fc->new_ctor_cls);
        }
        Val nv = val_none();
        nv.kind = VK_ADDR;
        nv.expr = nexpr;
        nv.size = 4;
        nv.prec = 13;
        nv.udt_ti = ti_resolve_name(lc, fc->new_ctor_cls);
        temp_set(fc, t_res, nv);
        fc->gpr[0] = val_none();
        fc->gpr[1] = val_none();
        fc->gpr[2] = val_none();
        fc->has_flags = false;
        fc->ah_has_fp_flags = false;
        fc->cmp_ah_mask = 0;
        fc->has_cf = false;
        *idx_io = (size_t)l_null;
        return true;
    }
    for (size_t k = prev_stmts; k < fc->out->stmts.len; k++) free(fc->out->stmts.data[k].text);
    fc->out->stmts.len = prev_stmts;
    fc->out->insn_unrec = prev_unrec;
    return false;
}

static bool lift_call(FuncCtx *fc, const X86Insn *in, u32 insn_off, u32 line, u32 epilogue_va, size_t *idx_io) {
    LiftCtx *lc = fc->lc;
    const X86Op *op0 = &in->ops[0];
    const char *callee_name = NULL;
    const char *callee_cls = "";
    const char *cc = "__cdecl";
    u32 callee_ti = 0, ret_ti = 0x0003;
    int nparams = 0;
    bool is_varargs = false;
    bool is_member_call = false;
    bool is_static_call = false;
    bool is_virtual_call = false;
    bool is_pmf_call = false;
    bool is_fnp_call = false;
    Val vcall_recv = val_none();

    if (op0->kind == X86OP_IMM) {
        u32 target = follow_thunk(lc, (u32)op0->imm);
        i64 fr = func_row_at(lc, target);
        if (fr < 0) return false;
        callee_name = tsv_cell(lc->t_func, (size_t)fr, (size_t)lc->cf_name);
        callee_cls = tsv_cell(lc->t_func, (size_t)fr, (size_t)lc->cf_cls);
        cc = tsv_cell(lc->t_func, (size_t)fr, (size_t)lc->cf_cc);
        callee_ti = (u32)u64_cell(tsv_cell(lc->t_func, (size_t)fr, (size_t)lc->cf_type));
        nparams = (int)u64_cell(tsv_cell(lc->t_func, (size_t)fr, (size_t)lc->cf_nparams));
        is_varargs = strstr(tsv_cell(lc->t_func, (size_t)fr, (size_t)lc->cf_sig), "...)") != NULL;
        is_static_call = strcmp(tsv_cell(lc->t_func, (size_t)fr, (size_t)lc->cf_method), "static") == 0;
        is_member_call = *callee_cls != 0 && !is_static_call;
        const TypeInfo *pt = ti_info(lc, callee_ti);
        if (pt) ret_ti = pt->target_ti;
        /* Skip -RTC1 checks if encountered mid-body. */
        if (strcmp(callee_name, "_RTC_CheckEsp") == 0 || strcmp(callee_name, "_RTC_CheckStackVars") == 0 ||
            strcmp(callee_name, "__security_check_cookie") == 0)
            return true;
        if (strcmp(callee_name, "_RTC_UninitUse") == 0) {
            if (fc->npush > 0) fc->npush--;
            size_t ni = *idx_io + 1;
            if (ni < fc->ninsns && fc->insns[ni].id == X86_INS_ADD && fc->insns[ni].ops[0].kind == X86OP_REG &&
                fc->insns[ni].ops[0].reg == X86_REG_ESP)
                *idx_io = ni;
            return true;
        }
        /* Array construction/destruction helpers: `vector constructor iterator'(ptr, size, count, ctor) */
        if (strcmp(callee_name, "`vector constructor iterator'") == 0 ||
            strcmp(callee_name, "`vector destructor iterator'") == 0 ||
            strcmp(callee_name, "`eh vector constructor iterator'") == 0 ||
            strcmp(callee_name, "`eh vector destructor iterator'") == 0) {
            bool is_eh = str_prefix(callee_name, "`eh ");
            bool is_vc = strstr(callee_name, "constructor") != NULL;
            int want = is_eh ? 5 : 4;
            if (fc->npush < want) return false;
            Val p_ptr = fc->pushes[fc->npush - 1];
            Val p_cnt = fc->pushes[fc->npush - 3];
            Val p_ctor = fc->pushes[fc->npush - 4];
            fc->npush -= want;
            if (is_vc && fc->in_new_ctor && p_ptr.kind == VK_ADDR && p_ptr.is_new_ptr) {
                i64 cfr = p_ctor.reloc_va ? func_row_at(lc, follow_thunk(lc, p_ctor.reloc_va)) : -1;
                if (cfr >= 0) {
                    const char *ccls = tsv_cell(lc->t_func, (size_t)cfr, (size_t)lc->cf_cls);
                    if (*ccls) {
                        fc->new_ctor_cls = ccls;
                        fc->new_arr_count = val_fmt(fc, &p_cnt, 0, 0);
                        fc->new_is_array = true;
                        fc->gpr[0] = p_ptr;
                        return true;
                    }
                }
            }
            /* Default construction/destruction of local, member, or temp arrays is implicit in C++. */
            if (p_ptr.kind == VK_ADDR && (p_ptr.is_local_addr || p_ptr.is_this || p_ptr.is_temp)) {
                return true;
            }
            return true;
        }
    } else if (op0->kind == X86OP_MEM && op0->base == X86_REG_INVALID && op0->index == X86_REG_INVALID &&
               in->disp_size == 4 && has_reloc(lc, in->va + in->disp_offset)) {
        /* Indirect IAT import call: call [__imp__Sleep@4] */
        const u64 *iv = umap_get(&lc->import_by_iat, (u32)op0->disp);
        if (!iv) return false;
        const PeImport *imp = &lc->imports[*iv];
        if (!imp->name) return false;
        callee_name = imp->name;
        cc = "__stdcall";
        nparams = fc->npush; /* consume currently pushed args */
        ret_ti = 0x0074;
    } else if (op0->kind == X86OP_REG || op0->kind == X86OP_MEM) {
        Val fv = read_op(fc, in, op0, insn_off);
        if (fv.kind == VK_EXPR && fv.is_vptr && fv.expr) {
            /* Virtual call via vtable slot */
            callee_name = fv.expr;
            callee_ti = fv.ti;
            is_member_call = true;
            is_virtual_call = true;
            cc = "__thiscall";
            vcall_recv = fc->gpr[1];
            const TypeInfo *pt = ti_info(lc, callee_ti);
            if (pt) {
                ret_ti = pt->target_ti;
                nparams = pt->nparams;
            }
        } else if (fv.kind != VK_NONE && fv.expr) {
            /* Indirect call through member function pointer or function pointer (with S_CALLSITEINFO fallback). */
            u32 fti = ti_strip(lc, fv.ti);
            u32 pti = 0;
            if (ti_is_ptr(lc, fti, &pti)) fti = ti_strip(lc, pti);
            const TypeInfo *pt = ti_info(lc, fti);
            if (!pt || (pt->kind != TK_PROC && pt->kind != TK_MFUNC)) {
                u32 cs_ti = find_callsite_ti(fc, in->va);
                if (cs_ti) {
                    u32 cpti = 0;
                    if (ti_is_ptr(lc, cs_ti, &cpti)) cs_ti = ti_strip(lc, cpti);
                    pt = ti_info(lc, cs_ti);
                    if (pt && (pt->kind == TK_PROC || pt->kind == TK_MFUNC)) fti = cs_ti;
                }
            }
            if (!pt || (pt->kind != TK_PROC && pt->kind != TK_MFUNC)) return false;
            callee_name = fv.expr;
            callee_ti = fti;
            ret_ti = pt->target_ti;
            nparams = pt->nparams;
            cc = pt->callconv ? pt->callconv : (pt->kind == TK_MFUNC ? "__thiscall" : "__cdecl");
            if (pt->kind == TK_MFUNC || strcmp(cc, "__thiscall") == 0) {
                is_member_call = true;
                is_pmf_call = true;
                vcall_recv = fc->gpr[1];
            } else {
                is_fnp_call = true;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }

    /* Check for following `add esp, N` (cdecl / varargs stack cleanup). */
    u32 stack_clean = 0;
    size_t next_i = *idx_io + 1;
    if (next_i < fc->ninsns && fc->insns[next_i].id == X86_INS_ADD && fc->insns[next_i].op_count == 2 &&
        fc->insns[next_i].ops[0].kind == X86OP_REG && fc->insns[next_i].ops[0].reg == X86_REG_ESP &&
        fc->insns[next_i].ops[1].kind == X86OP_IMM) {
        stack_clean = (u32)fc->insns[next_i].ops[1].imm;
        *idx_io = next_i; /* consume the add esp */
    }

    /* Special case: debug `operator new(size, file, line, 0)` / `operator new[](size, file, line, 0)`! */
    bool is_op_new = !is_member_call && callee_name &&
                     (strcmp(callee_name, "operator new") == 0 || strcmp(callee_name, "operator new[]") == 0);
    if (is_op_new && nparams <= fc->npush && nparams >= 1) {
        bool is_arr_new = strcmp(callee_name, "operator new[]") == 0;
        Val sz_val = fc->pushes[fc->npush - 1];
        fc->npush -= nparams;
        if (try_lift_new_wrapper(fc, idx_io, epilogue_va, is_arr_new)) return true;
        /* POD `new` / `new[]` with no constructor wrapper: strip debug (__FILE__, __LINE__, 0) args. */
        const char *sz_s = val_fmt(fc, &sz_val, 0x0075, 0);
        const char *nexpr = sz_s ? arena_printf(&fc->ar, "%s(%s)", callee_name, sz_s) : arena_printf(&fc->ar, "%s()", callee_name);
        flush_side_effect(fc, &fc->gpr[0], line);
        fc->gpr[1] = val_none();
        fc->gpr[2] = val_none();
        fc->has_flags = false;
        fc->ah_has_fp_flags = false;
        fc->cmp_ah_mask = 0;
        fc->has_cf = false;
        Val rv = make_var_val(fc, nexpr, 0x0403, 4, false);
        rv.prec = 14;
        rv.side_effect = true;
        rv.side_effect_line = line;
        fc->gpr[0] = rv;
        return true;
    }

    /* Determine if callee returns a UDT by value via hidden sret pointer (top of stack before call). */
    bool callee_sret = !is_member_call || (!is_ctor_name(callee_name, callee_cls) && !is_dtor_name(callee_name, callee_cls));
    callee_sret = callee_sret && ti_is_udt(lc, ret_ti);
    Val sret_dst = val_none();
    bool popped_sret = false;

    u32 arg_tis[16] = {0};
    int n_arg_tis = callee_ti ? ti_arg_types(lc, callee_ti, arg_tis, 16) : 0;

    /* Count how many push entries the declared parameters need (8-byte integer args consume 2 pushes). */
    int reg_params = strcmp(cc, "__fastcall") == 0 ? (nparams > 2 ? 2 : nparams) : 0;
    int param_count = is_varargs && stack_clean > 0 ? (int)(stack_clean / 4) : (nparams - reg_params);
    int need_pushes = 0;
    for (int a = 0; a < param_count; a++) {
        int ai = a + reg_params;
        u32 ati = ai < n_arg_tis ? arg_tis[ai] : 0;
        u32 asz = ati ? ti_size(lc, ati) : 4;
        if (asz == 8 && !ti_is_double(lc, ati)) need_pushes += 2;
        else need_pushes += 1;
    }
    if (callee_sret && fc->npush >= need_pushes + 1 && fc->pushes[fc->npush - 1].kind == VK_ADDR) {
        sret_dst = fc->pushes[--fc->npush];
        popped_sret = true;
    }
    if (need_pushes > fc->npush) return false;

    /* Collect arguments in C++ call order (push stack top = arg 0!). */
    const char *args_str[16];
    int nargs = 0;
    if (strcmp(cc, "__fastcall") == 0) {
        if (nparams >= 1) {
            const char *a0 = val_fmt(fc, &fc->gpr[1], n_arg_tis > 0 ? arg_tis[0] : 0, 0);
            if (!a0) return false;
            args_str[nargs++] = a0;
        }
        if (nparams >= 2) {
            const char *a1 = val_fmt(fc, &fc->gpr[2], n_arg_tis > 1 ? arg_tis[1] : 0, 0);
            if (!a1) return false;
            args_str[nargs++] = a1;
        }
    }
    int pcursor = fc->npush;
    for (int a = 0; a < param_count && nargs < 16; a++) {
        u32 want_ti = nargs < n_arg_tis ? arg_tis[nargs] : 0;
        u32 asz = want_ti ? ti_size(lc, want_ti) : 4;
        if (asz == 8 && !ti_is_double(lc, want_ti) && pcursor >= 2) {
            Val vlo = fc->pushes[pcursor - 1];
            Val vhi = fc->pushes[pcursor - 2];
            pcursor -= 2;
            if (vlo.kind == VK_INT && vhi.kind == VK_INT) {
                u64 full64 = ((u64)(u32)vhi.ival << 32) | (u64)(u32)vlo.ival;
                args_str[nargs++] = full64 <= 65535 ? arena_printf(&fc->ar, "%llu", (unsigned long long)full64)
                                                    : arena_printf(&fc->ar, "0x%llX", (unsigned long long)full64);
            } else {
                const char *as = val_fmt(fc, &vlo, want_ti, 0);
                if (!as) return false;
                args_str[nargs++] = as;
            }
        } else {
            Val pv = fc->pushes[--pcursor];
            const char *as = val_fmt(fc, &pv, want_ti, 0);
            if (!as) return false;
            args_str[nargs++] = as;
        }
    }
    fc->npush = pcursor;

    StrBuf arglist = {0};
    for (int a = 0; a < nargs; a++) {
        if (a) sb_puts(&arglist, ", ");
        sb_puts(&arglist, args_str[a]);
    }

    /* Special case: constructor & destructor calls! */
    bool callee_is_ctor = is_member_call && !is_pmf_call && is_ctor_name(callee_name, callee_cls);
    bool callee_is_dtor = is_member_call && !is_pmf_call && is_dtor_name(callee_name, callee_cls);
    const Val *recv = (is_virtual_call || is_pmf_call) ? &vcall_recv : &fc->gpr[1];

    if (callee_is_ctor && recv->kind == VK_ADDR) {
        /* -1. Constructing an object allocated by `new T(args)`! */
        if (fc->in_new_ctor && recv->is_new_ptr) {
            fc->new_ctor_cls = callee_cls;
            fc->new_ctor_args = arena_strdup(&fc->ar, sb_cstr(&arglist));
            fc->gpr[0] = *recv;
            sb_free(&arglist);
            return true;
        }
        /* 0. Constructing directly into our function's hidden return-value buffer (sret)! */
        if (recv->is_sret) {
            bool is_copy = false;
            if (nargs == 1 && n_arg_tis == 1) {
                u32 pt0 = 0;
                if (ti_is_ref(lc, arg_tis[0], &pt0) &&
                    strcmp(ti_name(lc, ti_resolve(lc, pt0)), callee_cls) == 0)
                    is_copy = true;
            }
            fc->sret_expr = is_copy ? args_str[0] : arena_printf(&fc->ar, "%s(%s)", callee_cls, sb_cstr(&arglist));
            fc->gpr[0] = *recv;
            sb_free(&arglist);
            return true;
        }
        /* 1. Constructing an unnamed temporary on the stack: T(args) */
        if (recv->is_temp) {
            const char *texpr = arena_printf(&fc->ar, "%s(%s)", callee_cls, sb_cstr(&arglist));
            u32 cti = ti_resolve_name(lc, callee_cls);
            Val tv = val_expr(texpr, cti, (u8)ti_size(lc, cti), 14);
            temp_set(fc, recv->temp_bp, tv);
            /* VC9 ctors return `this` in EAX (pointer to the temp). */
            fc->gpr[0] = *recv;
            sb_free(&arglist);
            return true;
        }
        /* 2. Constructing a local variable: emit `T xLocal(args);` inline! */
        if (recv->is_local_addr && recv->local_row != 0) {
            const char *decl = tsv_cell(lc->t_loc, recv->local_row, (size_t)lc->cl_decl);
            vec_push(&fc->out->inline_locals, recv->local_row);
            if (nargs > 0) emit_stmt(fc, line, false, arena_printf(&fc->ar, "%s(%s);", decl, sb_cstr(&arglist)));
            else emit_stmt(fc, line, false, arena_printf(&fc->ar, "%s;", decl));
            fc->gpr[0] = *recv;
            fc->seen_body_stmt = true;
            sb_free(&arglist);
            return true;
        }
        /* 3. Inside our own constructor: base or member construction! */
        if (fc->is_ctor && recv->is_this) {
            MemberHit mh = {0};
            if (resolve_member_rec(lc, &fc->ar, fc->cls_ti, (u32)recv->addr_off, 0, callee_cls, 0, &mh)) {
                if (mh.is_base) {
                    if (nargs > 0) {
                        if (fc->init_list.len) sb_puts(&fc->init_list, ", ");
                        sb_printf(&fc->init_list, "%s(%s)", callee_cls, sb_cstr(&arglist));
                    }
                    fc->gpr[0] = *recv;
                    sb_free(&arglist);
                    return true;
                }
                if (nargs > 0) {
                    if (fc->init_list.len) sb_puts(&fc->init_list, ", ");
                    sb_printf(&fc->init_list, "%s(%s)", mh.path, sb_cstr(&arglist));
                }
                fc->gpr[0] = *recv;
                sb_free(&arglist);
                return true;
            }
        }
    }

    if (callee_is_dtor && recv->kind == VK_ADDR) {
        /* Compiler-emitted destruction of base, member, local, or temp: never written explicitly in C++. */
        if (recv->is_temp || recv->is_local_addr || (fc->is_dtor && recv->is_this)) {
            sb_free(&arglist);
            return true;
        }
    }

    /* Format the call expression. */
    const char *call_expr = NULL;
    if (is_pmf_call) {
        if (recv->kind == VK_ADDR && recv->is_this && recv->addr_off == 0) {
            call_expr = arena_printf(&fc->ar, "(this->*%s)(%s)", callee_name, sb_cstr(&arglist));
        } else if (recv->kind == VK_ADDR && recv->expr) {
            call_expr = arena_printf(&fc->ar, "(%s%s*%s)(%s)", recv->expr, recv->is_ref ? "." : "->", callee_name,
                                     sb_cstr(&arglist));
        } else if (recv->kind == VK_EXPR && recv->expr) {
            call_expr = arena_printf(&fc->ar, "(%s->*%s)(%s)", recv->expr, callee_name, sb_cstr(&arglist));
        } else {
            sb_free(&arglist);
            return false;
        }
    } else if (is_fnp_call) {
        call_expr = arena_printf(&fc->ar, "%s(%s)", callee_name, sb_cstr(&arglist));
    } else if (is_member_call) {
        if (recv->kind != VK_ADDR && recv->kind != VK_EXPR) {
            sb_free(&arglist);
            return false;
        }
        const char *mname = is_virtual_call ? callee_name : last_comp(callee_name);
        const char *op_sym = NULL;
        bool is_binop = nargs == 1 && is_binary_op_method(mname, &op_sym);
        bool is_subscr = nargs == 1 && strcmp(mname, "operator[]") == 0;

        const char *recv_s = NULL;
        bool use_dot = false;
        bool omit_recv = false;
        bool qualify_base = false;

        if (recv->kind == VK_ADDR && recv->is_this) {
            MemberHit mh = {0};
            if (fc->cls_ti &&
                resolve_member_rec(lc, &fc->ar, fc->cls_ti, (u32)recv->addr_off, 0, callee_cls, 0, &mh)) {
                if (mh.is_base) {
                    omit_recv = true;
                    if (!is_virtual_call && *callee_cls && strcmp(callee_cls, fc->cls_name) != 0 &&
                        strcmp(mname, last_comp(fc->func_name)) == 0)
                        qualify_base = true;
                } else {
                    recv_s = mh.path;
                    use_dot = true;
                }
            } else if (recv->addr_off == 0) {
                omit_recv = true;
            } else {
                sb_free(&arglist);
                return false;
            }
        } else if (recv->kind == VK_ADDR) {
            if (recv->addr_off > 0 && recv->udt_ti) {
                MemberHit mh = {0};
                if (!resolve_member_rec(lc, &fc->ar, recv->udt_ti, (u32)recv->addr_off, 0, callee_cls, 0, &mh)) {
                    sb_free(&arglist);
                    return false;
                }
                recv_s = arena_printf(&fc->ar, "%s%s%s", recv->expr, recv->is_ref ? "." : "->", mh.path);
                use_dot = true;
            } else if (recv->is_temp) {
                recv_s = val_fmt(fc, recv, 0, 14);
                use_dot = true;
            } else {
                recv_s = recv->expr;
                use_dot = recv->is_ref;
            }
        } else {
            recv_s = recv->expr;
            use_dot = false;
        }

        if (is_binop && use_dot && recv_s) {
            call_expr = arena_printf(&fc->ar, "%s %s %s", recv_s, op_sym, args_str[0]);
        } else if (is_subscr && use_dot && recv_s) {
            call_expr = arena_printf(&fc->ar, "%s[%s]", recv_s, args_str[0]);
        } else if (omit_recv) {
            if (qualify_base) call_expr = arena_printf(&fc->ar, "%s::%s(%s)", callee_cls, mname, sb_cstr(&arglist));
            else call_expr = arena_printf(&fc->ar, "%s(%s)", mname, sb_cstr(&arglist));
        } else {
            call_expr = arena_printf(&fc->ar, "%s%s%s(%s)", recv_s, use_dot ? "." : "->", mname, sb_cstr(&arglist));
        }
    } else {
        call_expr = arena_printf(&fc->ar, "%s(%s)", callee_name, sb_cstr(&arglist));
    }
    sb_free(&arglist);

    /* Caller-saved registers are clobbered; place return value in EAX, ST(0), or sret destination. */
    flush_side_effect(fc, &fc->gpr[0], line);
    fc->gpr[1] = val_none();
    fc->gpr[2] = val_none();
    fc->has_flags = false;
    fc->ah_has_fp_flags = false;
    fc->cmp_ah_mask = 0;
    fc->has_cf = false;

    if (popped_sret) {
        if (sret_dst.is_sret) {
            fc->sret_expr = call_expr;
            fc->gpr[0] = sret_dst;
            return true;
        }
        if (sret_dst.is_temp) {
            Val tv = val_expr(call_expr, ret_ti, (u8)ti_size(lc, ret_ti), 14);
            temp_set(fc, sret_dst.temp_bp, tv);
            fc->gpr[0] = sret_dst;
            return true;
        }
        if (sret_dst.is_local_addr && sret_dst.local_row != 0) {
            const char *decl = tsv_cell(lc->t_loc, sret_dst.local_row, (size_t)lc->cl_decl);
            vec_push(&fc->out->inline_locals, sret_dst.local_row);
            emit_stmt(fc, line, false, arena_printf(&fc->ar, "%s = %s;", decl, call_expr));
            fc->gpr[0] = sret_dst;
            fc->seen_body_stmt = true;
            return true;
        }
    }

    u32 ret_base = ti_strip(lc, ret_ti);
    bool ret_void = ret_base == 0 || ret_base == 0x0003;
    if (ret_void) {
        fc->gpr[0] = val_none();
        emit_stmt(fc, line, false, arena_printf(&fc->ar, "%s;", call_expr));
        fc->seen_body_stmt = true;
    } else if (ti_is_float(lc, ret_ti) || ti_is_double(lc, ret_ti)) {
        Val rv = val_expr(call_expr, ret_ti, ti_is_double(lc, ret_ti) ? 8 : 4, 14);
        rv.side_effect = true;
        rv.side_effect_line = line;
        if (fc->st_top < 8) fc->st[fc->st_top++] = rv;
        fc->gpr[0] = val_none();
    } else {
        Val rv = make_var_val(fc, call_expr, ret_ti, (u8)ti_size(lc, ret_ti), false);
        rv.prec = 14;
        rv.side_effect = true;
        rv.side_effect_line = line;
        fc->gpr[0] = rv;
    }
    (void)insn_off;
    return true;
}

/* ---- pre-pass: detect Asura_AssertFired macro blocks ------------------------------------------------------------ */

static void detect_asserts(FuncCtx *fc) {
    LiftCtx *lc = fc->lc;
    for (size_t i = 0; i < fc->ninsns; i++) {
        const X86Insn *in = &fc->insns[i];
        if (in->id != X86_INS_CALL || in->ops[0].kind != X86OP_IMM) continue;
        i64 fr = func_row_at(lc, (u32)in->ops[0].imm);
        if (fr < 0 || strcmp(tsv_cell(lc->t_func, (size_t)fr, (size_t)lc->cf_name), "Asura_AssertFired") != 0)
            continue;

        /* Walk forwards past `add esp, 0x14; movzx r, al; test r, r; je after; int3`. */
        size_t end_i = i + 1;
        while (end_i < fc->ninsns && end_i <= i + 8) {
            if (fc->insns[end_i].id == X86_INS_INT3) {
                end_i++;
                break;
            }
            end_i++;
        }
        if (end_i > i + 8 || end_i == i + 1 || fc->insns[end_i - 1].id != X86_INS_INT3) continue;

        /* Walk backwards on the same source line to find `call AsuraAssert_CheckForInitialise` (or `ucIgnore` load). */
        u32 aline = fc->insn_lines[i];
        size_t start_i = i;
        while (start_i > 0 && fc->insn_lines[start_i - 1] == aline) {
            start_i--;
            const X86Insn *p = &fc->insns[start_i];
            if (p->id == X86_INS_CALL && p->ops[0].kind == X86OP_IMM) {
                i64 cfr = func_row_at(lc, (u32)p->ops[0].imm);
                if (cfr >= 0 &&
                    strcmp(tsv_cell(lc->t_func, (size_t)cfr, (size_t)lc->cf_name), "AsuraAssert_CheckForInitialise") ==
                        0)
                    break;
            }
        }

        /* Extract condition (3rd arg, pushed 3rd from right = 3rd push before call, skipping __FILE__ and __LINE__)
         * and desc (4th arg, pushed 4th before call).
         * Push order before Asura_AssertFired(file, line, cond, desc, &ucIgnore):
         *   push &ucIgnore  (5th)
         *   push desc       (4th)
         *   push cond       (3rd)
         *   mov/add/push line (2nd)
         *   push file       (1st)
         *   call Asura_AssertFired */
        const char *cond_str = NULL, *desc_str = NULL;
        int push_k = 0;
        for (size_t k = i; k-- > start_i && push_k < 5;) {
            const X86Insn *p = &fc->insns[k];
            if (p->id != X86_INS_PUSH) continue;
            push_k++;
            if (push_k == 3 && p->ops[0].kind == X86OP_IMM && p->imm_size == 4 &&
                has_reloc(lc, p->va + p->imm_offset)) {
                cond_str = read_raw_cstr(lc, &fc->ar, (u32)p->ops[0].imm);
            } else if (push_k == 4 && p->ops[0].kind == X86OP_IMM) {
                if (p->ops[0].imm == 0) desc_str = NULL;
                else if (p->imm_size == 4 && has_reloc(lc, p->va + p->imm_offset))
                    desc_str = read_escaped_cstr(lc, &fc->ar, (u32)p->ops[0].imm, true);
            }
        }
        if (!cond_str) continue;

        AssertSpan sp = {(u32)start_i, (u32)end_i, cond_str, desc_str, aline};
        vec_push(&fc->asserts, sp);

        /* Suppress any locals.tsv block that holds only `static unsigned char ucIgnore` covering this span. */
        u32 span_start_off = fc->insns[start_i].va - fc->func_va;
        u32 span_end_off = fc->insns[end_i - 1].va + fc->insns[end_i - 1].size - fc->func_va;
        for (size_t b = 0; b < fc->nblocks; b++) {
            if (fc->block_only_ucignore[b] && fc->block_starts[b] <= span_start_off &&
                fc->block_ends[b] >= span_end_off) {
                vec_push(&fc->out->skip_blocks, fc->block_starts[b]);
            }
        }
    }
}

static const AssertSpan *assert_at(const FuncCtx *fc, size_t idx) {
    for (size_t i = 0; i < fc->asserts.len; i++)
        if (fc->asserts.data[i].start_idx == idx) return &fc->asserts.data[i];
    return NULL;
}

static bool inside_assert(const FuncCtx *fc, size_t idx) {
    for (size_t i = 0; i < fc->asserts.len; i++)
        if (idx >= fc->asserts.data[i].start_idx && idx < fc->asserts.data[i].end_idx) return true;
    return false;
}

/* ---- pre-pass: branch targets & structured control flow --------------------------------------------------------- */

static i64 find_insn_at_va(const FuncCtx *fc, u32 va, u32 epilogue_va) {
    if (va >= epilogue_va) return (i64)fc->ninsns;
    for (size_t i = 0; i < fc->ninsns; i++)
        if (fc->insns[i].va == va) return (i64)i;
    return -1;
}

/* ---- main instruction lift loop --------------------------------------------------------------------------------- */

typedef struct {
    u32 close_idx;
    u32 else_idx;
    int kind; /* 1=if, 2=else, 3=while/for, 4=do */
    u32 skip_from, skip_to; /* for-loop back-jump or step already lifted */
    u32 step_start, step_end;
    u32 continue_va, break_va;
} OpenScope;

static const char *prim_type_name(u32 ti) {
    switch (ti) {
    case 0x0010: return "signed char";
    case 0x0020: return "unsigned char";
    case 0x0070: return "char";
    case 0x0011:
    case 0x0072: return "short";
    case 0x0021:
    case 0x0073: return "unsigned short";
    case 0x0071: return "wchar_t";
    case 0x0012: return "long";
    case 0x0022: return "unsigned long";
    case 0x0074: return "int";
    case 0x0075: return "unsigned int";
    default: return NULL;
    }
}

static bool lift_one_insn(FuncCtx *fc, size_t *idx_io, u32 epilogue_va, bool *stop_for_branch) {
    size_t i = *idx_io;
    const X86Insn *in = &fc->insns[i];
    u32 off = in->va - fc->func_va;
    u32 line = fc->insn_lines[i];
    LiftCtx *lc = fc->lc;

    switch (in->id) {
    case X86_INS_NOP: return true;

    case X86_INS_MOV:
    case X86_INS_MOVZX:
    case X86_INS_MOVSX: {
        const X86Op *dst = &in->ops[0], *src = &in->ops[1];
        /* VC9 -RTC1 indirect call stack check: `mov esi/edi/ebx, esp` before indirect call */
        if (in->id == X86_INS_MOV && dst->kind == X86OP_REG &&
            (dst->reg == X86_REG_ESI || dst->reg == X86_REG_EDI || dst->reg == X86_REG_EBX) &&
            src->kind == X86OP_REG && src->reg == X86_REG_ESP)
            return true;
        Val sv = read_op(fc, in, src, off);
        if (sv.kind == VK_NONE) return false;
        if (dst->kind == X86OP_REG) {
            int r = reg_to_gpr(dst->reg);
            if (r < 0) return false;
            flush_side_effect(fc, &fc->gpr[r], line);
            fc->gpr[r] = sv;
            if (in->id == X86_INS_MOV) fc->gpr[r].size = dst->size;
            else fc->gpr[r].size = dst->size;
            return true;
        }
        if (dst->kind == X86OP_MEM) {
            MemRef mr = resolve_mem(fc, in, dst, off, true);
            if (!mr.ok) return false;
            if (mr.is_vptr && sv.is_vptr) return true; /* compiler vptr store in ctor/dtor */
            if (mr.is_temp) {
                sv.side_effect = false;
                temp_set(fc, mr.temp_bp, sv);
                return true;
            }
            const char *rhs = val_fmt(fc, &sv, mr.ti, 0);
            if (!rhs) return false;
            /* Add static_cast<T>(...) on narrowing integer assignments so drafts compile cleanly under -W4 -WX. */
            if (sv.kind != VK_INT && mr.ti && !ti_is_bool(lc, mr.ti)) {
                u32 dti = ti_strip(lc, mr.ti);
                u32 dsz = ti_size(lc, dti);
                u32 ssz = sv.ti ? ti_size(lc, sv.ti) : 0;
                if (sv.kind == VK_EXPR && sv.prec < 15 && ssz < 4) ssz = 4; /* integer promotion in expressions */
                const char *dname = prim_type_name(dti);
                if (dname && dsz > 0 && dsz < 4 && ssz > dsz) {
                    rhs = arena_printf(&fc->ar, "static_cast<%s>(%s)", dname, rhs);
                }
            }
            /* Check for constructor member initializer on opening brace line (primitive member). */
            if (fc->is_ctor && !fc->seen_body_stmt && line <= fc->open_line &&
                dst->base != X86_REG_EBP && dst->base != X86_REG_INVALID) {
                int b = reg_to_gpr(dst->base);
                if (b >= 0 && fc->gpr[b].kind == VK_ADDR && fc->gpr[b].is_this) {
                    if (fc->init_list.len) sb_puts(&fc->init_list, ", ");
                    sb_printf(&fc->init_list, "%s(%s)", mr.lval, rhs);
                    sv.side_effect = false;
                    return true;
                }
            }
            emit_stmt(fc, line, false, arena_printf(&fc->ar, "%s = %s;", mr.lval, rhs));
            if (src->kind == X86OP_REG) {
                int sr = reg_to_gpr(src->reg);
                if (sr >= 0) fc->gpr[sr].side_effect = false;
            }
            fc->seen_body_stmt = true;
            return true;
        }
        return false;
    }

    case X86_INS_MOVSS:
    case X86_INS_MOVSD:
    case X86_INS_MOVAPS:
    case X86_INS_MOVUPS:
    case X86_INS_MOVDQA:
    case X86_INS_MOVDQU:
    case X86_INS_MOVLPS: {
        const X86Op *dst = &in->ops[0], *src = &in->ops[1];
        if (dst->kind == X86OP_REG) {
            int x = reg_to_xmm(dst->reg);
            if (x < 0) return false;
            Val sv = read_op(fc, in, src, off);
            if (sv.kind == VK_NONE) return false;
            fc->xmm[x] = sv;
            return true;
        }
        if (dst->kind == X86OP_MEM) {
            Val sv = read_op(fc, in, src, off);
            if (sv.kind == VK_NONE) return false;
            /* VC9 float arg push idiom: `push ecx; movss [esp], xmm0` */
            if (dst->base == X86_REG_ESP && dst->disp == 0 && fc->npush > 0) {
                fc->pushes[fc->npush - 1] = sv;
                return true;
            }
            MemRef mr = resolve_mem(fc, in, dst, off, true);
            if (!mr.ok) return false;
            if (mr.is_temp) {
                temp_set(fc, mr.temp_bp, sv);
                return true;
            }
            const char *rhs = val_fmt(fc, &sv, mr.ti ? mr.ti : (in->id == X86_INS_MOVSD ? 0x0041 : 0x0040), 0);
            if (!rhs) return false;
            emit_stmt(fc, line, false, arena_printf(&fc->ar, "%s = %s;", mr.lval, rhs));
            fc->seen_body_stmt = true;
            return true;
        }
        return false;
    }

    case X86_INS_CBW:
    case X86_INS_CWDE:
    case X86_INS_CDQ: return true;

    case X86_INS_LEA: {
        const X86Op *dst = &in->ops[0], *src = &in->ops[1];
        int r = reg_to_gpr(dst->reg);
        if (r < 0 || src->kind != X86OP_MEM) return false;
        flush_side_effect(fc, &fc->gpr[r], line);
        /* lea reg, [ebp - N] or [ebx + N] */
        if ((src->base == X86_REG_EBP || (src->base == X86_REG_EBX && fc->gpr[3].kind == VK_NONE)) &&
            src->index == X86_REG_INVALID) {
            i32 boff = (i32)src->disp;
            const LocVar *lv = find_local_bp(fc, src->base, boff, off);
            if (lv) {
                Val v = val_none();
                v.kind = VK_ADDR;
                v.expr = arena_strdup(&fc->ar, lv->name);
                v.ti = lv->ti;
                v.size = 4;
                v.prec = 15;
                v.is_ref = true;
                v.is_local_addr = true;
                v.local_row = lv->local_row;
                if (ti_is_udt(lc, lv->ti)) v.udt_ti = ti_resolve(lc, lv->ti);
                fc->gpr[r] = v;
                return true;
            }
            if (src->base == X86_REG_EBP && boff < 0) {
                Val v = val_none();
                v.kind = VK_ADDR;
                v.is_temp = true;
                v.temp_bp = boff;
                v.size = 4;
                v.prec = 15;
                fc->gpr[r] = v;
                return true;
            }
            return false;
        }
        /* lea reg, [base + disp] (address arithmetic or member address!) */
        if (src->base != X86_REG_INVALID && src->index == X86_REG_INVALID) {
            int b = reg_to_gpr(src->base);
            if (b < 0 || fc->gpr[b].kind == VK_NONE) return false;
            if (fc->gpr[b].kind == VK_ADDR) {
                Val v = fc->gpr[b];
                v.addr_off += (i32)src->disp;
                fc->gpr[r] = v;
                return true;
            }
            const char *bs = val_fmt(fc, &fc->gpr[b], 0, 11);
            if (!bs) return false;
            fc->gpr[r] = val_expr(arena_printf(&fc->ar, "%s + %lld", bs, (long long)src->disp), fc->gpr[b].ti, 4, 11);
            return true;
        }
        return false;
    }

    case X86_INS_ADD:
    case X86_INS_SUB:
    case X86_INS_AND:
    case X86_INS_OR:
    case X86_INS_XOR:
    case X86_INS_SHL:
    case X86_INS_SAL:
    case X86_INS_SHR:
    case X86_INS_SAR: {
        const X86Op *dst = &in->ops[0], *src = &in->ops[1];
        /* xor reg, reg -> 0 */
        if (in->id == X86_INS_XOR && dst->kind == X86OP_REG && src->kind == X86OP_REG && dst->reg == src->reg) {
            int r = reg_to_gpr(dst->reg);
            if (r < 0) return false;
            flush_side_effect(fc, &fc->gpr[r], line);
            fc->gpr[r] = val_int(0, dst->size);
            return true;
        }
        /* sub esp, N (space for double/struct arg push) */
        if (in->id == X86_INS_SUB && dst->kind == X86OP_REG && dst->reg == X86_REG_ESP && src->kind == X86OP_IMM) {
            if (src->imm == 8 && fc->npush < 32) {
                fc->pushes[fc->npush++] = val_none();
                return true;
            }
            return false;
        }
        if (dst->kind != X86OP_REG) {
            /* Memory direct modify like `add dword ptr [ebp-8], 1` */
            if (dst->kind == X86OP_MEM) {
                MemRef mr = resolve_mem(fc, in, dst, off, true);
                Val sv = read_op(fc, in, src, off);
                if (!mr.ok || sv.kind == VK_NONE || mr.is_temp) return false;
                const char *rs = val_fmt(fc, &sv, mr.ti, 0);
                if (!rs) return false;
                const char *aop = in->id == X86_INS_ADD ? "+=" : in->id == X86_INS_SUB ? "-=" : in->id == X86_INS_AND
                                  ? "&=" : in->id == X86_INS_OR ? "|=" : in->id == X86_INS_XOR ? "^=" : NULL;
                if (!aop) return false;
                emit_stmt(fc, line, false, arena_printf(&fc->ar, "%s %s %s;", mr.lval, aop, rs));
                fc->seen_body_stmt = true;
                return true;
            }
            return false;
        }
        int r = reg_to_gpr(dst->reg);
        if (r < 0 || fc->gpr[r].kind == VK_NONE) return false;
        Val sv = read_op(fc, in, src, off);
        if (sv.kind == VK_NONE) return false;

        /* Address offset arithmetic: `add/sub reg, imm` on VK_ADDR */
        if ((in->id == X86_INS_ADD || in->id == X86_INS_SUB) && fc->gpr[r].kind == VK_ADDR && sv.kind == VK_INT) {
            fc->gpr[r].addr_off += (in->id == X86_INS_ADD ? (i32)sv.ival : -(i32)sv.ival);
            return true;
        }
        /* Carry-flag boolean idioms after `sbb r, r`: `add r, 1` -> !cond, `and r, 1` -> cond */
        if (fc->gpr[r].kind == VK_SBB && sv.kind == VK_INT) {
            if (in->id == X86_INS_ADD && sv.ival == 1 && fc->gpr[r].inv_expr) {
                Val cv = val_expr(fc->gpr[r].inv_expr, 0x0030, 1, 8);
                cv.kind = VK_CMP;
                fc->gpr[r] = cv;
                return true;
            }
            if (in->id == X86_INS_AND && sv.ival == 1 && fc->gpr[r].expr) {
                Val cv = val_expr(fc->gpr[r].expr, 0x0030, 1, 8);
                cv.kind = VK_CMP;
                fc->gpr[r] = cv;
                return true;
            }
        }
        /* Bitfield extract: shr bf, pos -> and bf, mask */
        if (fc->gpr[r].kind == VK_BITFIELD && sv.kind == VK_INT) {
            if (in->id == X86_INS_SHR) {
                fc->gpr[r].ival = sv.ival; /* save shift amount */
                return true;
            }
            if (in->id == X86_INS_AND) {
                u32 mask = (u32)sv.ival;
                u32 blen = 0;
                while ((mask >> blen) & 1u) blen++;
                if (blen > 0 && ((1u << blen) - 1u) == mask) {
                    u32 bti = 0;
                    const char *bfname =
                        find_bitfield_member(lc, fc->gpr[r].bf_owner_ti, fc->gpr[r].bf_off, (u32)fc->gpr[r].ival, blen, &bti);
                    if (bfname) {
                        fc->gpr[r] = val_expr(arena_strdup(&fc->ar, bfname), bti, 4, 15);
                        return true;
                    }
                }
            }
        }

        const char *op_s = NULL;
        u8 prec = 11;
        switch (in->id) {
        case X86_INS_ADD: op_s = "+"; prec = 11; break;
        case X86_INS_SUB: op_s = "-"; prec = 11; break;
        case X86_INS_AND: op_s = "&"; prec = 7; break;
        case X86_INS_OR: op_s = "|"; prec = 5; break;
        case X86_INS_XOR: op_s = "^"; prec = 6; break;
        case X86_INS_SHL:
        case X86_INS_SAL: op_s = "<<"; prec = 10; break;
        case X86_INS_SHR:
        case X86_INS_SAR: op_s = ">>"; prec = 10; break;
        default: return false;
        }
        const char *ls = val_fmt(fc, &fc->gpr[r], 0, prec);
        const char *rs = val_fmt(fc, &sv, 0, prec + 1);
        if (!ls || !rs) return false;
        fc->gpr[r] = val_expr(arena_printf(&fc->ar, "%s %s %s", ls, op_s, rs), fc->gpr[r].ti, dst->size, prec);
        return true;
    }

    case X86_INS_IMUL: {
        if (in->op_count == 2 || in->op_count == 3) {
            int r = reg_to_gpr(in->ops[0].reg);
            if (r < 0) return false;
            Val a = in->op_count == 3 ? read_op(fc, in, &in->ops[1], off) : fc->gpr[r];
            Val b = read_op(fc, in, &in->ops[in->op_count - 1], off);
            const char *as = val_fmt(fc, &a, 0, 12), *bs = val_fmt(fc, &b, 0, 12);
            if (!as || !bs) return false;
            fc->gpr[r] = val_expr(arena_printf(&fc->ar, "%s * %s", as, bs), a.ti, in->ops[0].size, 12);
            return true;
        }
        return false;
    }

    case X86_INS_SBB: {
        /* VC9 boolean idiom: `sbb r, r` after `neg` or `cmp` produces -1 if CF else 0 */
        if (in->ops[0].kind == X86OP_REG && in->ops[1].kind == X86OP_REG && in->ops[0].reg == in->ops[1].reg &&
            fc->has_cf) {
            int r = reg_to_gpr(in->ops[0].reg);
            if (r < 0) return false;
            Val v = val_none();
            v.kind = VK_SBB;
            v.expr = fc->cf_true;
            v.inv_expr = fc->cf_false;
            v.ti = 0x0030;
            v.size = in->ops[0].size;
            v.prec = 8;
            fc->gpr[r] = v;
            return true;
        }
        return false;
    }

    case X86_INS_MUL: {
        /* Unsigned multiply (commonly VC9 `new T[N]` overflow-checked byte count: mul edx; seto cl; neg ecx; or ecx, eax) */
        Val d = read_op(fc, in, &in->ops[0], off);
        const char *ls = val_fmt(fc, &fc->gpr[0], 0, 12), *rs = val_fmt(fc, &d, 0, 12);
        if (!ls || !rs) return false;
        Val mv = val_expr(arena_printf(&fc->ar, "%s * %s", ls, rs), fc->gpr[0].ti ? fc->gpr[0].ti : 0x0075, 4, 12);
        mv.arr_count = ls;
        fc->gpr[0] = mv;
        fc->gpr[2] = val_none();
        return true;
    }

    case X86_INS_SETO: {
        /* VC9 `new T[N]` overflow saturation idiom: `seto cl; neg ecx; or ecx, eax` */
        if (in->ops[0].kind == X86OP_REG && i + 2 < fc->ninsns && fc->insns[i + 1].id == X86_INS_NEG &&
            fc->insns[i + 2].id == X86_INS_OR && fc->insns[i + 1].ops[0].kind == X86OP_REG &&
            fc->insns[i + 2].ops[0].kind == X86OP_REG && fc->insns[i + 2].ops[1].kind == X86OP_REG &&
            fc->insns[i + 2].ops[1].reg == X86_REG_EAX) {
            int r = reg_to_gpr(fc->insns[i + 2].ops[0].reg);
            if (r >= 0 && fc->gpr[0].kind != VK_NONE) {
                fc->gpr[r] = fc->gpr[0];
                *idx_io = i + 2;
                return true;
            }
        }
        return false;
    }

    case X86_INS_IDIV:
    case X86_INS_DIV: {
        Val d = read_op(fc, in, &in->ops[0], off);
        const char *ls = val_fmt(fc, &fc->gpr[0], 0, 12), *rs = val_fmt(fc, &d, 0, 13);
        if (!ls || !rs) return false;
        u32 ti = fc->gpr[0].ti;
        fc->gpr[0] = val_expr(arena_printf(&fc->ar, "%s / %s", ls, rs), ti, 4, 12);
        fc->gpr[2] = val_expr(arena_printf(&fc->ar, "%s %% %s", ls, rs), ti, 4, 12);
        return true;
    }

    case X86_INS_NEG:
    case X86_INS_NOT: {
        int r = reg_to_gpr(in->ops[0].reg);
        if (r < 0 || fc->gpr[r].kind == VK_NONE) return false;
        if (in->id == X86_INS_NEG && fc->gpr[r].kind == VK_SBB && fc->gpr[r].expr) {
            Val cv = val_expr(fc->gpr[r].expr, 0x0030, 1, 8);
            cv.kind = VK_CMP;
            fc->gpr[r] = cv;
            return true;
        }
        const char *s = val_fmt(fc, &fc->gpr[r], 0, 13);
        if (!s) return false;
        if (in->id == X86_INS_NEG) {
            /* Record CF = (x != 0) for a following `sbb r, r`! */
            fc->has_cf = true;
            if (ti_is_ptr(lc, fc->gpr[r].ti, NULL)) {
                fc->cf_true = arena_printf(&fc->ar, "%s != NULL", s);
                fc->cf_false = arena_printf(&fc->ar, "%s == NULL", s);
            } else {
                fc->cf_true = arena_printf(&fc->ar, "%s != 0", s);
                fc->cf_false = arena_printf(&fc->ar, "%s == 0", s);
            }
        }
        fc->gpr[r] =
            val_expr(arena_printf(&fc->ar, "%c%s", in->id == X86_INS_NEG ? '-' : '~', s), fc->gpr[r].ti, in->ops[0].size, 13);
        return true;
    }

    case X86_INS_INC:
    case X86_INS_DEC: {
        if (in->ops[0].kind == X86OP_REG) {
            int r = reg_to_gpr(in->ops[0].reg);
            if (r < 0 || fc->gpr[r].kind == VK_NONE) return false;
            const char *s = val_fmt(fc, &fc->gpr[r], 0, 11);
            if (!s) return false;
            fc->gpr[r] =
                val_expr(arena_printf(&fc->ar, "%s %c 1", s, in->id == X86_INS_INC ? '+' : '-'), fc->gpr[r].ti, 4, 11);
            return true;
        }
        return false;
    }

    /* SSE2 scalar float/double arithmetic & conversions */
    case X86_INS_ADDSS:
    case X86_INS_ADDSD:
    case X86_INS_SUBSS:
    case X86_INS_SUBSD:
    case X86_INS_MULSS:
    case X86_INS_MULSD:
    case X86_INS_DIVSS:
    case X86_INS_DIVSD: {
        int x = reg_to_xmm(in->ops[0].reg);
        if (x < 0 || fc->xmm[x].kind == VK_NONE) return false;
        Val sv = read_op(fc, in, &in->ops[1], off);
        if (sv.kind == VK_NONE) return false;
        bool dbl = in->id == X86_INS_ADDSD || in->id == X86_INS_SUBSD || in->id == X86_INS_MULSD ||
                   in->id == X86_INS_DIVSD;
        const char *op_s = (in->id == X86_INS_ADDSS || in->id == X86_INS_ADDSD)   ? "+"
                           : (in->id == X86_INS_SUBSS || in->id == X86_INS_SUBSD) ? "-"
                           : (in->id == X86_INS_MULSS || in->id == X86_INS_MULSD) ? "*"
                                                                                   : "/";
        u8 prec = (*op_s == '*' || *op_s == '/') ? 12 : 11;
        u32 fti = dbl ? 0x0041 : 0x0040;
        const char *ls = val_fmt(fc, &fc->xmm[x], fti, prec);
        const char *rs = val_fmt(fc, &sv, fti, prec + 1);
        if (!ls || !rs) return false;
        fc->xmm[x] = val_expr(arena_printf(&fc->ar, "%s %s %s", ls, op_s, rs), fti, dbl ? 8 : 4, prec);
        return true;
    }

    case X86_INS_XORPS:
    case X86_INS_XORPD: {
        int x = reg_to_xmm(in->ops[0].reg);
        if (x < 0) return false;
        if (in->ops[1].kind == X86OP_REG && in->ops[1].reg == in->ops[0].reg) {
            fc->xmm[x] = val_float(0.0, in->id == X86_INS_XORPD);
            return true;
        }
        /* Negation via xorps xmm, [__real@80000000] */
        if (fc->xmm[x].kind != VK_NONE && in->ops[1].kind == X86OP_MEM && in->disp_size == 4 &&
            has_reloc(lc, in->va + in->disp_offset)) {
            u32 va = (u32)in->ops[1].disp;
            const u8 *p = pe_va_ptr(&lc->pe, va, 4);
            if (p && rd32(p) == 0x80000000u) {
                const char *s = val_fmt(fc, &fc->xmm[x], 0, 13);
                if (s) {
                    fc->xmm[x] = val_expr(arena_printf(&fc->ar, "-%s", s), fc->xmm[x].ti, fc->xmm[x].size, 13);
                    return true;
                }
            }
        }
        return false;
    }

    case X86_INS_CVTSI2SS:
    case X86_INS_CVTSI2SD:
    case X86_INS_CVTSS2SD:
    case X86_INS_CVTSD2SS: {
        int x = reg_to_xmm(in->ops[0].reg);
        if (x < 0) return false;
        Val sv = read_op(fc, in, &in->ops[1], off);
        if (sv.kind == VK_NONE) return false;
        bool dbl = in->id == X86_INS_CVTSI2SD || in->id == X86_INS_CVTSS2SD;
        const char *s = val_fmt(fc, &sv, 0, 13);
        if (!s) return false;
        if (in->id == X86_INS_CVTSI2SS || in->id == X86_INS_CVTSI2SD)
            fc->xmm[x] = val_expr(arena_printf(&fc->ar, "(%s)%s", dbl ? "double" : "float", s), dbl ? 0x0041 : 0x0040,
                                  dbl ? 8 : 4, 13);
        else fc->xmm[x] = val_expr(s, dbl ? 0x0041 : 0x0040, dbl ? 8 : 4, sv.prec);
        return true;
    }

    case X86_INS_CVTTSS2SI:
    case X86_INS_CVTTSD2SI:
    case X86_INS_CVTSS2SI:
    case X86_INS_CVTSD2SI: {
        int r = reg_to_gpr(in->ops[0].reg);
        if (r < 0) return false;
        Val sv = read_op(fc, in, &in->ops[1], off);
        const char *s = val_fmt(fc, &sv, 0, 13);
        if (!s) return false;
        fc->gpr[r] = val_expr(arena_printf(&fc->ar, "(int)%s", s), 0x0074, 4, 13);
        return true;
    }

    case X86_INS_SQRTSS:
    case X86_INS_SQRTSD: {
        int x = reg_to_xmm(in->ops[0].reg);
        if (x < 0) return false;
        Val sv = read_op(fc, in, &in->ops[1], off);
        const char *s = val_fmt(fc, &sv, 0, 0);
        if (!s) return false;
        bool dbl = in->id == X86_INS_SQRTSD;
        fc->xmm[x] = val_expr(arena_printf(&fc->ar, "%s(%s)", dbl ? "sqrt" : "sqrtf", s), dbl ? 0x0041 : 0x0040,
                              dbl ? 8 : 4, 14);
        return true;
    }

    /* x87 FPU */
    case X86_INS_FLDZ:
        if (fc->st_top < 8) fc->st[fc->st_top++] = val_float(0.0, false);
        return true;

    case X86_INS_FLD1:
        if (fc->st_top < 8) fc->st[fc->st_top++] = val_float(1.0, false);
        return true;

    case X86_INS_FLD:
    case X86_INS_FILD: {
        Val sv = read_op(fc, in, &in->ops[0], off);
        if (sv.kind == VK_NONE || fc->st_top >= 8) return false;
        fc->st[fc->st_top++] = sv;
        return true;
    }

    case X86_INS_FSTP:
    case X86_INS_FST:
    case X86_INS_FISTP: {
        if (fc->st_top <= 0) return false;
        Val tv = fc->st[fc->st_top - 1];
        if (in->id != X86_INS_FST) fc->st_top--;
        if (in->ops[0].kind == X86OP_REG && reg_to_st(in->ops[0].reg) == 0) return true; /* fstp st(0) = discard */
        if (in->ops[0].kind == X86OP_MEM) {
            /* VC9 float arg push idiom: `push ecx; fld ...; fstp dword ptr [esp]` */
            if (in->ops[0].base == X86_REG_ESP && in->ops[0].disp == 0 && fc->npush > 0) {
                fc->pushes[fc->npush - 1] = tv;
                return true;
            }
            MemRef mr = resolve_mem(fc, in, &in->ops[0], off, true);
            if (!mr.ok) return false;
            if (mr.is_temp) {
                tv.side_effect = false;
                temp_set(fc, mr.temp_bp, tv);
                return true;
            }
            const char *rhs = val_fmt(fc, &tv, mr.ti, 0);
            if (!rhs) return false;
            emit_stmt(fc, line, false, arena_printf(&fc->ar, "%s = %s;", mr.lval, rhs));
            fc->seen_body_stmt = true;
            return true;
        }
        return false;
    }

    case X86_INS_FCHS:
        if (fc->st_top <= 0) return false;
        {
            const char *s = val_fmt(fc, &fc->st[fc->st_top - 1], 0, 13);
            if (!s) return false;
            fc->st[fc->st_top - 1] = val_expr(arena_printf(&fc->ar, "-%s", s), fc->st[fc->st_top - 1].ti, 4, 13);
        }
        return true;

    case X86_INS_FADD:
    case X86_INS_FSUB:
    case X86_INS_FSUBP:
    case X86_INS_FSUBR:
    case X86_INS_FSUBRP:
    case X86_INS_FMUL:
    case X86_INS_FMULP:
    case X86_INS_FDIV:
    case X86_INS_FDIVP:
    case X86_INS_FDIVR:
    case X86_INS_FDIVRP: {
        if (fc->st_top <= 0) return false;
        Val lhs = fc->st[fc->st_top - 1], rhs = val_none();
        bool pop = (in->id == X86_INS_FADD && strcmp(in->mnemonic, "faddp") == 0) || in->id == X86_INS_FSUBP ||
                   in->id == X86_INS_FSUBRP || in->id == X86_INS_FMULP || in->id == X86_INS_FDIVP ||
                   in->id == X86_INS_FDIVRP;
        bool rev = in->id == X86_INS_FSUBR || in->id == X86_INS_FSUBRP || in->id == X86_INS_FDIVR ||
                   in->id == X86_INS_FDIVRP;
        if (in->op_count == 1 && in->ops[0].kind == X86OP_MEM) {
            rhs = read_op(fc, in, &in->ops[0], off);
        } else if (fc->st_top >= 2) {
            rhs = fc->st[fc->st_top - 2];
            if (pop) fc->st_top--;
        } else return false;
        if (rhs.kind == VK_NONE) return false;
        if (rev) {
            Val tmp = lhs;
            lhs = rhs;
            rhs = tmp;
        }
        const char *op_s = (in->id == X86_INS_FADD)                              ? "+"
                           : (in->id == X86_INS_FMUL || in->id == X86_INS_FMULP) ? "*"
                           : (in->id == X86_INS_FDIV || in->id == X86_INS_FDIVP || in->id == X86_INS_FDIVR ||
                              in->id == X86_INS_FDIVRP)
                               ? "/"
                               : "-";
        u8 prec = (*op_s == '*' || *op_s == '/') ? 12 : 11;
        const char *ls = val_fmt(fc, &lhs, 0, prec), *rs = val_fmt(fc, &rhs, 0, prec + 1);
        if (!ls || !rs) return false;
        fc->st[fc->st_top - 1] = val_expr(arena_printf(&fc->ar, "%s %s %s", ls, op_s, rs), 0x0040, 4, prec);
        return true;
    }

    /* x87 FPU comparisons */
    case X86_INS_FCOM:
    case X86_INS_FCOMP:
    case X86_INS_FCOMPP:
    case X86_INS_FUCOM:
    case X86_INS_FUCOMP:
    case X86_INS_FUCOMPP:
    case X86_INS_FCOMI:
    case X86_INS_FCOMPI:
    case X86_INS_FUCOMI:
    case X86_INS_FUCOMPI: {
        if (fc->st_top <= 0) return false;
        Val lhs = fc->st[fc->st_top - 1], rhs = val_none();
        if (in->op_count == 1) {
            rhs = read_op(fc, in, &in->ops[0], off);
        } else if (in->op_count == 2) {
            lhs = read_op(fc, in, &in->ops[0], off);
            rhs = read_op(fc, in, &in->ops[1], off);
        } else if (fc->st_top >= 2) {
            rhs = fc->st[fc->st_top - 2];
        }
        if (lhs.kind == VK_NONE || rhs.kind == VK_NONE) return false;
        if (in->id == X86_INS_FCOMPP || in->id == X86_INS_FUCOMPP) {
            fc->st_top = fc->st_top >= 2 ? fc->st_top - 2 : 0;
        } else if (in->id == X86_INS_FCOMP || in->id == X86_INS_FUCOMP || in->id == X86_INS_FCOMPI ||
                   in->id == X86_INS_FUCOMPI) {
            fc->st_top--;
        }
        fc->has_flags = true;
        fc->cmp_lhs = lhs;
        fc->cmp_rhs = rhs;
        fc->cmp_is_test = false;
        fc->cmp_is_float = true;
        fc->ah_has_fp_flags = false;
        fc->cmp_ah_mask = 0;
        return true;
    }

    case X86_INS_FNSTSW:
    case X86_INS_LAHF: {
        if (!fc->has_flags || !fc->cmp_is_float) return false;
        fc->ah_has_fp_flags = true;
        return true;
    }

    case X86_INS_SAHF: {
        if (!fc->ah_has_fp_flags) return false;
        fc->cmp_ah_mask = 0;
        fc->cmp_is_test = false;
        fc->has_flags = true;
        fc->cmp_is_float = true;
        return true;
    }

    /* Comparisons */
    case X86_INS_CMP:
    case X86_INS_TEST:
    case X86_INS_UCOMISS:
    case X86_INS_UCOMISD:
    case X86_INS_COMISS:
    case X86_INS_COMISD: {
        /* VC9 -RTC1 stack check: `cmp esi/edi/ebx/ebp, esp; call _RTC_CheckEsp` */
        if (in->id == X86_INS_CMP && in->ops[0].kind == X86OP_REG &&
            (in->ops[0].reg == X86_REG_ESI || in->ops[0].reg == X86_REG_EDI || in->ops[0].reg == X86_REG_EBX ||
             in->ops[0].reg == X86_REG_EBP) &&
            in->ops[1].kind == X86OP_REG && in->ops[1].reg == X86_REG_ESP) {
            if (i + 1 < fc->ninsns && fc->insns[i + 1].id == X86_INS_CALL && fc->insns[i + 1].ops[0].kind == X86OP_IMM) {
                i64 cfr = func_row_at(lc, (u32)fc->insns[i + 1].ops[0].imm);
                if (cfr >= 0 && strcmp(tsv_cell(lc->t_func, (size_t)cfr, (size_t)lc->cf_name), "_RTC_CheckEsp") == 0)
                    *idx_io = i + 1;
            }
            return true;
        }
        /* x87 fnstsw / SSE2 lahf + `test ah, MASK` floating-point comparison */
        if (in->id == X86_INS_TEST && fc->ah_has_fp_flags && in->ops[0].kind == X86OP_REG &&
            in->ops[0].reg == X86_REG_AH && in->ops[1].kind == X86OP_IMM) {
            fc->cmp_ah_mask = (u8)in->ops[1].imm;
            fc->cmp_is_test = false;
            fc->has_flags = true;
            fc->cmp_is_float = true;
            return true;
        }
        Val l = read_op(fc, in, &in->ops[0], off);
        Val r = read_op(fc, in, &in->ops[1], off);
        if (l.kind == VK_NONE || r.kind == VK_NONE) return false;
        fc->has_flags = true;
        fc->cmp_lhs = l;
        fc->cmp_rhs = r;
        fc->cmp_is_test = (in->id == X86_INS_TEST);
        fc->cmp_is_float = (in->id != X86_INS_CMP && in->id != X86_INS_TEST);
        fc->ah_has_fp_flags = false;
        fc->cmp_ah_mask = 0;
        if (in->id == X86_INS_CMP) {
            u32 hint = l.ti ? l.ti : r.ti;
            const char *ls = val_fmt(fc, &l, r.ti ? r.ti : 0, 10);
            const char *rs = val_fmt(fc, &r, hint, 10);
            if (ls && rs) {
                fc->has_cf = true;
                fc->cf_true = arena_printf(&fc->ar, "%s < %s", ls, rs);
                fc->cf_false = arena_printf(&fc->ar, "%s >= %s", ls, rs);
            }
        }
        return true;
    }

    case X86_INS_SETE:
    case X86_INS_SETNE:
    case X86_INS_SETL:
    case X86_INS_SETLE:
    case X86_INS_SETG:
    case X86_INS_SETGE:
    case X86_INS_SETB:
    case X86_INS_SETBE:
    case X86_INS_SETA:
    case X86_INS_SETAE: {
        int r = reg_to_gpr(in->ops[0].reg);
        if (r < 0 || !fc->has_flags) return false;
        const char *op = setcc_op(in->id);
        u32 hint = fc->cmp_lhs.ti ? fc->cmp_lhs.ti : fc->cmp_rhs.ti;
        const char *ls = val_fmt(fc, &fc->cmp_lhs, fc->cmp_rhs.ti ? fc->cmp_rhs.ti : 0, 10);
        const char *rs = val_fmt(fc, &fc->cmp_rhs, hint, 10);
        if (!op || !ls || !rs) return false;
        Val cv = val_expr(arena_printf(&fc->ar, "%s %s %s", ls, op, rs), 0x0030, 1, 8);
        cv.kind = VK_CMP;
        fc->gpr[r] = cv;
        return true;
    }

    case X86_INS_PUSH: {
        if (fc->npush >= 32) return false;
        /* VC9 float push starts with `push ecx` (allocating 4 bytes on stack, overwritten by `fstp [esp]` or
         * `movss [esp], xmm0` within the next 2 instructions). */
        if (in->ops[0].kind == X86OP_REG && in->ops[0].reg == X86_REG_ECX && i + 2 < fc->ninsns &&
            (fc->insns[i + 1].id == X86_INS_FLD || fc->insns[i + 1].id == X86_INS_FLDZ ||
             fc->insns[i + 1].id == X86_INS_FLD1 || fc->insns[i + 1].id == X86_INS_MOVSS ||
             fc->insns[i + 2].id == X86_INS_FSTP || fc->insns[i + 2].id == X86_INS_MOVSS)) {
            fc->pushes[fc->npush++] = val_none();
            return true;
        }
        Val sv = read_op(fc, in, &in->ops[0], off);
        if (sv.kind == VK_NONE) return false;
        sv.side_effect = false;
        if (in->ops[0].kind == X86OP_REG) {
            int sr = reg_to_gpr(in->ops[0].reg);
            if (sr >= 0) fc->gpr[sr].side_effect = false;
        }
        fc->pushes[fc->npush++] = sv;
        return true;
    }

    case X86_INS_POP: {
        if (fc->npush > 0) fc->npush--;
        return true;
    }

    case X86_INS_CALL: {
        return lift_call(fc, in, off, line, epilogue_va, idx_io);
    }

    case X86_INS_JMP: {
        if (in->ops[0].kind != X86OP_IMM) return false;
        u32 target = (u32)in->ops[0].imm;
        if (target >= epilogue_va) {
            /* VC9 -Od emits a dead duplicate `jmp epilogue` at the end of an `if` branch that already ended in `return`. */
            if (i > 0 && fc->insns[i - 1].id == X86_INS_JMP && fc->insns[i - 1].ops[0].kind == X86OP_IMM &&
                (u32)fc->insns[i - 1].ops[0].imm >= epilogue_va) {
                return true;
            }
            /* Early return! */
            if (fc->is_void || fc->is_ctor || fc->is_dtor) {
                flush_all_side_effects(fc, line);
                emit_stmt(fc, line, false, "return;");
            } else if (fc->has_sret && fc->sret_expr) {
                emit_stmt(fc, line, false, arena_printf(&fc->ar, "return %s;", fc->sret_expr));
                fc->sret_expr = NULL;
            } else if (ti_is_float(lc, fc->ret_ti) || ti_is_double(lc, fc->ret_ti)) {
                const char *rv = fc->st_top > 0 ? val_fmt(fc, &fc->st[fc->st_top - 1], fc->ret_ti, 0) : NULL;
                if (!rv) return false;
                fc->st_top--;
                emit_stmt(fc, line, false, arena_printf(&fc->ar, "return %s;", rv));
            } else {
                const char *rv = val_fmt(fc, &fc->gpr[0], fc->ret_ti, 0);
                if (!rv) return false;
                fc->gpr[0].side_effect = false;
                emit_stmt(fc, line, false, arena_printf(&fc->ar, "return %s;", rv));
            }
            fc->seen_body_stmt = true;
            state_clear_regs(fc);
            return true;
        }
        *stop_for_branch = true;
        return false;
    }

    default: return false;
    }
}

/* Format a VK_ADDR as the full UDT object expression at addr_off (e.g. "m_xBox" or "xBox") and return its resolved UDT TI. */
static const char *addr_udt_obj(FuncCtx *fc, const Val *v, u32 *out_udt) {
    if (v->kind != VK_ADDR || !v->udt_ti) return NULL;
    if (v->addr_off == 0) {
        if (v->is_this) {
            if (out_udt) *out_udt = v->udt_ti;
            return "*this";
        }
        if (out_udt) *out_udt = v->udt_ti;
        return v->is_ref ? v->expr : arena_printf(&fc->ar, "*%s", v->expr);
    }
    if (v->addr_off > 0) {
        MemberHit mh = {0};
        if (resolve_member_rec(fc->lc, &fc->ar, v->udt_ti, (u32)v->addr_off, 0, NULL, 0, &mh) && !mh.is_base &&
            ti_is_udt(fc->lc, mh.ti)) {
            if (out_udt) *out_udt = ti_resolve(fc->lc, mh.ti);
            return v->is_this ? mh.path
                              : arena_printf(&fc->ar, "%s%s%s", v->expr, v->is_ref ? "." : "->", mh.path);
        }
    }
    return NULL;
}

/* Detect VC9 POD struct copy: consecutive 4-byte `mov tmp, [src + k]; mov [dst + k], tmp` for k = 0, 4, ..., sz-4. */
static bool try_pod_struct_copy(FuncCtx *fc, size_t *idx_io, u32 line) {
    size_t i = *idx_io;
    if (i + 3 >= fc->ninsns) return false;
    const X86Insn *i0 = &fc->insns[i], *i1 = &fc->insns[i + 1];
    if (i0->id != X86_INS_MOV || i1->id != X86_INS_MOV) return false;
    if (i0->ops[0].kind != X86OP_REG || i0->ops[1].kind != X86OP_MEM || i0->ops[1].size != 4) return false;
    if (i1->ops[0].kind != X86OP_MEM || i1->ops[1].kind != X86OP_REG || i1->ops[0].size != 4) return false;
    if (i0->ops[0].reg != i1->ops[1].reg) return false;
    if (i0->ops[1].index != X86_REG_INVALID || i1->ops[0].index != X86_REG_INVALID) return false;
    if (i0->ops[1].disp != 0 || i1->ops[0].disp != 0) return false;

    int sr = reg_to_gpr(i0->ops[1].base), dr = reg_to_gpr(i1->ops[0].base);
    if (sr < 0 || dr < 0 || sr == dr) return false;
    u32 src_udt = 0, dst_udt = 0;
    const char *src_obj = addr_udt_obj(fc, &fc->gpr[sr], &src_udt);
    const char *dst_obj = addr_udt_obj(fc, &fc->gpr[dr], &dst_udt);
    if (!src_obj || !dst_obj || !src_udt || src_udt != dst_udt) return false;
    u32 sz = ti_size(fc->lc, dst_udt);
    if (sz < 8 || (sz % 4) != 0) return false;
    u32 nwords = sz / 4;
    if (i + (size_t)nwords * 2 > fc->ninsns) return false;

    for (u32 w = 0; w < nwords; w++) {
        const X86Insn *a = &fc->insns[i + (size_t)w * 2];
        const X86Insn *b = &fc->insns[i + (size_t)w * 2 + 1];
        if (a->id != X86_INS_MOV || b->id != X86_INS_MOV) return false;
        if (a->ops[0].kind != X86OP_REG || a->ops[1].kind != X86OP_MEM || a->ops[1].size != 4) return false;
        if (b->ops[0].kind != X86OP_MEM || b->ops[1].kind != X86OP_REG || b->ops[0].size != 4) return false;
        if (a->ops[0].reg != b->ops[1].reg) return false;
        if (a->ops[1].base != i0->ops[1].base || b->ops[0].base != i1->ops[0].base) return false;
        if (a->ops[1].index != X86_REG_INVALID || b->ops[0].index != X86_REG_INVALID) return false;
        if (a->ops[1].disp != (i64)w * 4 || b->ops[0].disp != (i64)w * 4) return false;
    }

    if (fc->is_ctor && !fc->seen_body_stmt && line <= fc->open_line && fc->gpr[dr].is_this) {
        if (fc->init_list.len) sb_puts(&fc->init_list, ", ");
        sb_printf(&fc->init_list, "%s(%s)", dst_obj, src_obj);
    } else {
        emit_stmt(fc, line, false, arena_printf(&fc->ar, "%s = %s;", dst_obj, src_obj));
        fc->seen_body_stmt = true;
    }
    *idx_io = i + (size_t)nwords * 2 - 1;
    return true;
}

/* Detect virtual method lookup: `mov r1, [obj]; mov r2, [r1 + vtoff]` (before `call r2`). */
static bool try_vcall_load(FuncCtx *fc, size_t i) {
    if (i + 2 >= fc->ninsns) return false;
    const X86Insn *i0 = &fc->insns[i], *i1 = &fc->insns[i + 1];
    if (i0->id != X86_INS_MOV || i1->id != X86_INS_MOV) return false;
    if (i0->ops[0].kind != X86OP_REG || i0->ops[1].kind != X86OP_MEM) return false;
    if (i1->ops[0].kind != X86OP_REG || i1->ops[1].kind != X86OP_MEM) return false;
    if (i0->ops[1].disp != 0 || i0->ops[1].index != X86_REG_INVALID) return false;
    if (i1->ops[1].base != i0->ops[0].reg || i1->ops[1].index != X86_REG_INVALID) return false;
    int obj_r = reg_to_gpr(i0->ops[1].base), fn_r = reg_to_gpr(i1->ops[0].reg);
    if (obj_r < 0 || fn_r < 0 || fc->gpr[obj_r].kind != VK_ADDR || !fc->gpr[obj_r].udt_ti) return false;
    u32 mfunc_ti = 0;
    const char *vname = find_vmethod(fc->lc, fc->gpr[obj_r].udt_ti, (u32)i1->ops[1].disp, &mfunc_ti, 0);
    if (!vname) return false;
    Val fv = val_expr(arena_strdup(&fc->ar, vname), mfunc_ti, 4, 15);
    fv.is_vptr = true;
    fc->gpr[fn_r] = fv;
    return true;
}

/* Lift a short expression slice `[s, e)` (such as a `for`-loop step) into a single C++ expression without trailing `;`. */
static const char *lift_step_expr(FuncCtx *fc, size_t s, size_t e, u32 epilogue_va) {
    size_t prev_stmts = fc->out->stmts.len;
    u32 prev_unrec = fc->out->insn_unrec;
    state_clear_regs(fc);
    bool ok = true;
    for (size_t i = s; i < e; i++) {
        bool br = false;
        if (!lift_one_insn(fc, &i, epilogue_va, &br)) {
            ok = false;
            break;
        }
    }
    const char *res = NULL;
    if (ok && fc->out->insn_unrec == prev_unrec && fc->out->stmts.len == prev_stmts + 1 &&
        !fc->out->stmts.data[prev_stmts].is_comment) {
        char *txt = fc->out->stmts.data[prev_stmts].text;
        size_t len = strlen(txt);
        if (len > 0 && txt[len - 1] == ';') len--;
        res = arena_strndup(&fc->ar, txt, len);
    }
    for (size_t k = prev_stmts; k < fc->out->stmts.len; k++) free(fc->out->stmts.data[k].text);
    fc->out->stmts.len = prev_stmts;
    fc->out->insn_unrec = prev_unrec;
    state_clear_regs(fc);
    return res;
}

/* True if instruction `in` may read EAX/AX/AL/AH as an operand. */
static bool insn_reads_eax(const X86Insn *in) {
    for (u8 k = 0; k < in->op_count; k++) {
        const X86Op *o = &in->ops[k];
        if (k == 0 && (in->id == X86_INS_MOV || in->id == X86_INS_MOVZX || in->id == X86_INS_MOVSX ||
                       in->id == X86_INS_LEA) &&
            o->kind == X86OP_REG)
            continue;
        if (o->kind == X86OP_REG && reg_to_gpr(o->reg) == 0) return true;
        if (o->kind == X86OP_MEM && (reg_to_gpr(o->base) == 0 || reg_to_gpr(o->index) == 0)) return true;
    }
    return in->id == X86_INS_JMP || in->id == X86_INS_CDQ || in->id == X86_INS_IDIV || in->id == X86_INS_DIV;
}

/* Lift the decoded body instructions `[0, fc->ninsns)` with structured control flow. */
static void lift_body_insns(FuncCtx *fc, u32 epilogue_va) {
    OpenScope scopes[32];
    int nscopes = 0;

    for (size_t i = 0; i < fc->ninsns; i++) {
        /* Close any open control-flow scopes ending at instruction `i`. */
        while (nscopes > 0 && scopes[nscopes - 1].close_idx == i) {
            flush_all_side_effects(fc, fc->insn_lines[i > 0 ? i - 1 : 0]);
            nscopes--;
            if (fc->indent > 0) fc->indent--;
            emit_stmt(fc, fc->insn_lines[i > 0 ? i - 1 : 0], false, "}");
            state_clear_regs(fc);
        }

        /* Skip collapsed assert spans! */
        const AssertSpan *as = assert_at(fc, i);
        if (as) {
            flush_all_side_effects(fc, as->line);
            if (as->desc) emit_stmt(fc, as->line, false, arena_printf(&fc->ar, "ASURA_ASSERT(%s, %s);", as->cond, as->desc));
            else emit_stmt(fc, as->line, false, arena_printf(&fc->ar, "ASURA_ASSERT(%s);", as->cond));
            fc->seen_body_stmt = true;
            state_clear_regs(fc);
            i = as->end_idx - 1;
            continue;
        }
        if (inside_assert(fc, i)) continue;

        /* Skip `for`/`while`-loop back-edge jmp if we are at its exact index. */
        if (nscopes > 0 && scopes[nscopes - 1].kind == 3 && scopes[nscopes - 1].skip_from == i) {
            flush_all_side_effects(fc, fc->insn_lines[i]);
            state_clear_regs(fc);
            continue;
        }

        /* Skip -RTC1 _RTC_UninitUse guard blocks:
         *   cmp byte ptr [ebp-X], 0; jne L_ok; push imm; call _RTC_UninitUse; add esp, 4; L_ok: */
        if (i + 4 < fc->ninsns && fc->insns[i].id == X86_INS_CMP && fc->insns[i].ops[0].kind == X86OP_MEM &&
            fc->insns[i].ops[0].base == X86_REG_EBP && fc->insns[i].ops[0].size == 1 &&
            fc->insns[i].ops[1].kind == X86OP_IMM && fc->insns[i].ops[1].imm == 0 &&
            fc->insns[i + 1].id == X86_INS_JNE && fc->insns[i + 1].ops[0].kind == X86OP_IMM &&
            fc->insns[i + 2].id == X86_INS_PUSH && fc->insns[i + 3].id == X86_INS_CALL &&
            fc->insns[i + 3].ops[0].kind == X86OP_IMM && fc->insns[i + 4].id == X86_INS_ADD &&
            fc->insns[i + 4].ops[0].kind == X86OP_REG && fc->insns[i + 4].ops[0].reg == X86_REG_ESP) {
            i64 cfr = func_row_at(fc->lc, (u32)fc->insns[i + 3].ops[0].imm);
            if (cfr >= 0 && strcmp(tsv_cell(fc->lc->t_func, (size_t)cfr, (size_t)fc->lc->cf_name), "_RTC_UninitUse") == 0) {
                i += 4;
                continue;
            }
        }

        const X86Insn *in = &fc->insns[i];
        u32 line = fc->insn_lines[i];

        /* Flush an unconsumed call result in EAX when moving to a new source line that does not read EAX. */
        if (fc->gpr[0].side_effect && line != fc->gpr[0].side_effect_line && !insn_reads_eax(in)) {
            flush_side_effect(fc, &fc->gpr[0], line);
        }

        /* Check for `else` transition: unconditional forward jmp at `scopes[top].else_idx - 1`. */
        if (nscopes > 0 && scopes[nscopes - 1].kind == 1 && scopes[nscopes - 1].else_idx == i + 1 &&
            in->id == X86_INS_JMP && in->ops[0].kind == X86OP_IMM) {
            u32 jva = (u32)in->ops[0].imm;
            i64 tgt = find_insn_at_va(fc, jva, epilogue_va);
            if (jva < epilogue_va && tgt > (i64)(i + 1) && tgt <= (i64)fc->ninsns) {
                flush_all_side_effects(fc, line);
                if (fc->indent > 0) fc->indent--;
                emit_stmt(fc, line, false, "} else {");
                fc->indent++;
                scopes[nscopes - 1].kind = 2;
                scopes[nscopes - 1].close_idx = (u32)tgt;
                scopes[nscopes - 1].else_idx = 0;
                state_clear_regs(fc);
                continue;
            }
        }

        /* Check for `break;` / `continue;` inside an enclosing loop. */
        if (in->id == X86_INS_JMP && in->ops[0].kind == X86OP_IMM && (u32)in->ops[0].imm < epilogue_va) {
            u32 jva = (u32)in->ops[0].imm;
            bool handled_loop_jmp = false;
            for (int s = nscopes - 1; s >= 0; s--) {
                if (scopes[s].kind != 3) continue;
                if (scopes[s].continue_va && jva == scopes[s].continue_va && i != scopes[s].skip_from) {
                    flush_all_side_effects(fc, line);
                    emit_stmt(fc, line, false, "continue;");
                    fc->seen_body_stmt = true;
                    state_clear_regs(fc);
                    handled_loop_jmp = true;
                    break;
                }
                if (scopes[s].break_va && jva == scopes[s].break_va) {
                    flush_all_side_effects(fc, line);
                    emit_stmt(fc, line, false, "break;");
                    fc->seen_body_stmt = true;
                    state_clear_regs(fc);
                    handled_loop_jmp = true;
                    break;
                }
                break; /* only innermost loop */
            }
            if (handled_loop_jmp) continue;
        }

        /* Check for VC9 boolean/ternary materialization into a stack temp:
         *   jcc Lfalse; mov [ebp-T], 1; jmp Ldone; Lfalse: mov [ebp-T], 0; Ldone: */
        if (is_jcc(in->id) && in->ops[0].kind == X86OP_IMM && i + 3 < fc->ninsns) {
            i64 lfalse = find_insn_at_va(fc, (u32)in->ops[0].imm, epilogue_va);
            if (lfalse == (i64)(i + 3) && fc->insns[i + 1].id == X86_INS_MOV &&
                fc->insns[i + 1].ops[0].kind == X86OP_MEM && fc->insns[i + 1].ops[0].base == X86_REG_EBP &&
                fc->insns[i + 1].ops[0].disp < 0 && fc->insns[i + 2].id == X86_INS_JMP &&
                fc->insns[i + 2].ops[0].kind == X86OP_IMM &&
                find_insn_at_va(fc, (u32)fc->insns[i + 2].ops[0].imm, epilogue_va) == (i64)(i + 4) &&
                fc->insns[i + 3].id == X86_INS_MOV && fc->insns[i + 3].ops[0].kind == X86OP_MEM &&
                fc->insns[i + 3].ops[0].base == X86_REG_EBP &&
                fc->insns[i + 3].ops[0].disp == fc->insns[i + 1].ops[0].disp) {
                const char *cs = format_condition(fc, in->id, true);
                Val tv = read_op(fc, &fc->insns[i + 1], &fc->insns[i + 1].ops[1], fc->insns[i + 1].va - fc->func_va);
                Val fv = read_op(fc, &fc->insns[i + 3], &fc->insns[i + 3].ops[1], fc->insns[i + 3].va - fc->func_va);
                if (cs && tv.kind != VK_NONE && fv.kind != VK_NONE) {
                    Val res;
                    if (tv.kind == VK_INT && fv.kind == VK_INT && tv.ival == 1 && fv.ival == 0) {
                        res = val_expr(cs, 0x0030, 1, 8);
                        res.kind = VK_CMP;
                    } else if (tv.kind == VK_INT && fv.kind == VK_INT && tv.ival == 0 && fv.ival == 1) {
                        const char *ncs = format_condition(fc, in->id, false);
                        res = val_expr(ncs ? ncs : arena_printf(&fc->ar, "!(%s)", cs), 0x0030, 1, 8);
                        res.kind = VK_CMP;
                    } else {
                        const char *ts = val_fmt(fc, &tv, 0, 2), *fs = val_fmt(fc, &fv, 0, 2);
                        res = ts && fs ? val_expr(arena_printf(&fc->ar, "%s ? %s : %s", cs, ts, fs), tv.ti, tv.size, 2)
                                       : val_none();
                    }
                    if (res.kind != VK_NONE) {
                        temp_set(fc, (i32)fc->insns[i + 1].ops[0].disp, res);
                        i += 3;
                        continue;
                    }
                }
            }
        }

        /* Check for `for` loop header: `jmp cond; <step>; cond: <cond_insns> jcc exit; <body>; jmp step`. */
        if (in->id == X86_INS_JMP && in->ops[0].kind == X86OP_IMM && nscopes < 32) {
            i64 cond_i = find_insn_at_va(fc, (u32)in->ops[0].imm, epilogue_va);
            size_t step_i = i + 1;
            if (cond_i > (i64)step_i && cond_i < (i64)fc->ninsns) {
                /* Look for the last backward `jmp step_i` later in the function (earlier ones are `continue;`)! */
                size_t back_i = 0;
                for (size_t k = (size_t)cond_i; k < fc->ninsns; k++) {
                    if (fc->insns[k].id == X86_INS_JMP && fc->insns[k].ops[0].kind == X86OP_IMM &&
                        fc->insns[k].ops[0].imm == (i64)fc->insns[step_i].va) {
                        back_i = k;
                    }
                }
                if (back_i > (size_t)cond_i) {
                    const char *step_s = lift_step_expr(fc, step_i, (size_t)cond_i, epilogue_va);
                    /* Now lift the condition `[cond_i .. jcc_i]` jumping to `back_i + 1`! */
                    size_t jcc_i = (size_t)cond_i;
                    bool cond_ok = true;
                    StrBuf cond_sb = {0};
                    while (jcc_i < back_i) {
                        if (is_jcc(fc->insns[jcc_i].id) && fc->insns[jcc_i].ops[0].kind == X86OP_IMM) {
                            i64 jt = find_insn_at_va(fc, (u32)fc->insns[jcc_i].ops[0].imm, epilogue_va);
                            if (jt == (i64)(back_i + 1)) {
                                const char *cs = format_condition(fc, fc->insns[jcc_i].id, true);
                                if (!cs) {
                                    cond_ok = false;
                                    break;
                                }
                                if (cond_sb.len) sb_puts(&cond_sb, " && ");
                                sb_puts(&cond_sb, cs);
                                jcc_i++;
                                /* Check if another short-circuit && follows to the same exit! */
                                bool more = false;
                                for (size_t la = jcc_i; la < back_i && la < jcc_i + 6; la++) {
                                    if (fc->insn_lines[la] != fc->insn_lines[cond_i]) break;
                                    if (is_jcc(fc->insns[la].id) && fc->insns[la].ops[0].kind == X86OP_IMM &&
                                        find_insn_at_va(fc, (u32)fc->insns[la].ops[0].imm, epilogue_va) ==
                                            (i64)(back_i + 1)) {
                                        more = true;
                                        break;
                                    }
                                }
                                if (!more) break;
                                continue;
                            }
                            cond_ok = false;
                            break;
                        }
                        bool br = false;
                        if (!lift_one_insn(fc, &jcc_i, epilogue_va, &br)) {
                            cond_ok = false;
                            break;
                        }
                        jcc_i++;
                    }
                    if (step_s && cond_ok && cond_sb.len > 0) {
                        emit_stmt(fc, fc->insn_lines[step_i], false,
                                  arena_printf(&fc->ar, "for (; %s; %s) {", sb_cstr(&cond_sb), step_s));
                        sb_free(&cond_sb);
                        u32 bva = back_i + 1 < fc->ninsns ? fc->insns[back_i + 1].va : epilogue_va;
                        OpenScope sc = {(u32)(back_i + 1), 0, 3, (u32)back_i, (u32)(back_i + 1), 0, 0,
                                        fc->insns[step_i].va, bva};
                        scopes[nscopes++] = sc;
                        fc->indent++;
                        fc->seen_body_stmt = true;
                        state_clear_regs(fc);
                        i = jcc_i - 1;
                        continue;
                    }
                    sb_free(&cond_sb);
                }
            }
        }

        /* Check for `if` / `while` conditional branch (including short-circuit `&&` / `||` chains!). */
        if (is_jcc(in->id) && in->ops[0].kind == X86OP_IMM && nscopes < 32) {
            i64 tgt = find_insn_at_va(fc, (u32)in->ops[0].imm, epilogue_va);
            if (tgt > (i64)i && tgt <= (i64)fc->ninsns) {
                const char *c0 = format_condition(fc, in->id, true);
                if (c0) {
                    /* Look ahead for short-circuit `&&` jumping to the same target `tgt`! */
                    StrBuf cond = {0};
                    sb_puts(&cond, c0);
                    size_t end_cond = i;
                    for (;;) {
                        /* Peek up to 6 instructions on the same line (or before tgt) for another jcc to `tgt`. */
                        size_t next_jcc = 0;
                        for (size_t la = end_cond + 1; la < (size_t)tgt && la <= end_cond + 6; la++) {
                            if (fc->insns[la].id == X86_INS_CALL || fc->insns[la].id == X86_INS_JMP) break;
                            if (is_jcc(fc->insns[la].id)) {
                                if (fc->insns[la].ops[0].kind == X86OP_IMM &&
                                    find_insn_at_va(fc, (u32)fc->insns[la].ops[0].imm, epilogue_va) == tgt)
                                    next_jcc = la;
                                break;
                            }
                        }
                        if (!next_jcc) break;
                        size_t prev_stmts = fc->out->stmts.len;
                        bool ok = true;
                        for (size_t k = end_cond + 1; k < next_jcc; k++) {
                            bool br = false;
                            if (!lift_one_insn(fc, &k, epilogue_va, &br)) {
                                ok = false;
                                break;
                            }
                        }
                        const char *ck = ok && fc->out->stmts.len == prev_stmts
                                             ? format_condition(fc, fc->insns[next_jcc].id, true)
                                             : NULL;
                        if (!ck) break;
                        sb_printf(&cond, " && %s", ck);
                        end_cond = next_jcc;
                    }

                    /* Check if `tgt - 1` is a backward jump to a `while` header! */
                    bool is_while = false;
                    u32 while_hdr_va = 0;
                    if (tgt > (i64)(end_cond + 1) && fc->insns[tgt - 1].id == X86_INS_JMP &&
                        fc->insns[tgt - 1].ops[0].kind == X86OP_IMM) {
                        u32 btarget = (u32)fc->insns[tgt - 1].ops[0].imm;
                        i64 back = find_insn_at_va(fc, btarget, epilogue_va);
                        if (back >= 0 && back <= (i64)i && fc->insn_lines[back] == line) {
                            is_while = true;
                            while_hdr_va = btarget;
                        }
                    }

                    if (is_while) {
                        emit_stmt(fc, line, false, arena_printf(&fc->ar, "while (%s) {", sb_cstr(&cond)));
                        u32 bva = (size_t)tgt < fc->ninsns ? fc->insns[tgt].va : epilogue_va;
                        OpenScope sc = {(u32)tgt, 0, 3, (u32)(tgt - 1), (u32)tgt, 0, 0, while_hdr_va, bva};
                        scopes[nscopes++] = sc;
                    } else {
                        /* Check if there's an `else` branch: `insns[tgt - 1]` is a forward jmp past `tgt` that is
                         * neither an early return (to epilogue_va) nor a `break`/`continue` of an enclosing loop. */
                        u32 else_at = 0;
                        if (tgt > (i64)(end_cond + 1) && (size_t)tgt < fc->ninsns &&
                            fc->insns[tgt - 1].id == X86_INS_JMP && fc->insns[tgt - 1].ops[0].kind == X86OP_IMM) {
                            u32 jva = (u32)fc->insns[tgt - 1].ops[0].imm;
                            i64 et = find_insn_at_va(fc, jva, epilogue_va);
                            bool is_loop_ctl = false;
                            for (int s = nscopes - 1; s >= 0; s--) {
                                if (scopes[s].kind == 3) {
                                    if (jva == scopes[s].break_va || jva == scopes[s].continue_va) is_loop_ctl = true;
                                    break;
                                }
                            }
                            if (jva < epilogue_va && !is_loop_ctl && et > tgt && et < (i64)fc->ninsns) {
                                else_at = (u32)tgt;
                            }
                        }
                        emit_stmt(fc, line, false, arena_printf(&fc->ar, "if (%s) {", sb_cstr(&cond)));
                        OpenScope sc = {(u32)tgt, else_at, 1, 0, 0, 0, 0, 0, 0};
                        scopes[nscopes++] = sc;
                    }
                    sb_free(&cond);
                    fc->indent++;
                    fc->seen_body_stmt = true;
                    state_clear_regs(fc);
                    i = end_cond;
                    continue;
                }
            }
        }

        /* POD struct assignment sequence: `mov tmp, [src+0]; mov [dst+0], tmp; ...` */
        if (try_pod_struct_copy(fc, &i, line)) {
            continue;
        }

        /* Virtual call vtable load pair: `mov r1, [obj]; mov r2, [r1+vtoff]` */
        if (try_vcall_load(fc, i)) {
            i++;
            continue;
        }

        bool stop_br = false;
        if (!lift_one_insn(fc, &i, epilogue_va, &stop_br)) {
            emit_unrec(fc, in, line);
            state_clear_regs(fc);
        }
    }

    /* Close remaining open scopes at function end. */
    while (nscopes > 0) {
        flush_all_side_effects(fc, fc->end_line ? fc->end_line - 1 : 0);
        nscopes--;
        if (fc->indent > 0) fc->indent--;
        emit_stmt(fc, fc->end_line ? fc->end_line - 1 : 0, false, "}");
    }

    /* Final implicit return value sitting in EAX or ST(0) at end of non-void function, or flush void side effects! */
    if (fc->ninsns > 0) {
        u32 last_line = fc->insn_lines[fc->ninsns - 1];
        if (fc->is_void || fc->is_ctor || fc->is_dtor) {
            flush_all_side_effects(fc, last_line);
        } else if (ti_is_float(fc->lc, fc->ret_ti) || ti_is_double(fc->lc, fc->ret_ti)) {
            if (fc->st_top > 0) {
                const char *rv = val_fmt(fc, &fc->st[fc->st_top - 1], fc->ret_ti, 0);
                if (rv) emit_stmt(fc, last_line, false, arena_printf(&fc->ar, "return %s;", rv));
            }
        } else if (fc->gpr[0].kind != VK_NONE) {
            const char *rv = val_fmt(fc, &fc->gpr[0], fc->ret_ti, 0);
            if (rv) emit_stmt(fc, last_line, false, arena_printf(&fc->ar, "return %s;", rv));
        }
    }
}

/* ---- prologue / epilogue trimming ------------------------------------------------------------------------------- */

static bool is_rtc_or_cookie_call(LiftCtx *lc, const X86Insn *in) {
    if (in->id != X86_INS_CALL || in->ops[0].kind != X86OP_IMM) return false;
    i64 fr = func_row_at(lc, (u32)in->ops[0].imm);
    if (fr < 0) return false;
    const char *n = tsv_cell(lc->t_func, (size_t)fr, (size_t)lc->cf_name);
    return strcmp(n, "_RTC_CheckStackVars") == 0 || strcmp(n, "_RTC_CheckEsp") == 0 ||
           strcmp(n, "__security_check_cookie") == 0;
}

static size_t trim_epilogue_insns(FuncCtx *fc, size_t n) {
    LiftCtx *lc = fc->lc;
    /* Repeatedly trim compiler epilogue idioms from the end of [0, n):
     *   - trailing nop / int3
     *   - constructor `mov eax, [ebp - this_bp]` (return this)
     *   - `_RTC_CheckStackVars` wrapper (`push edx; mov ecx, ebp; push eax; lea edx, [desc]; call; pop eax; pop edx`)
     *   - `__security_check_cookie` (`mov ecx, [ebp-4]; xor ecx, ebp; call`)
     *   - SEH epilogue (`mov ecx, [ebp-0xc]; mov fs:[0], ecx; pop ecx`) */
    bool changed = true;
    while (changed && n > 0) {
        changed = false;
        const X86Insn *last = &fc->insns[n - 1];
        if (last->id == X86_INS_NOP || last->id == X86_INS_INT3) {
            n--;
            changed = true;
            continue;
        }
        /* Constructor trailing `mov eax, [ebp - this_bp]` */
        if (fc->is_ctor && fc->has_this && last->id == X86_INS_MOV && last->ops[0].kind == X86OP_REG &&
            last->ops[0].reg == X86_REG_EAX && last->ops[1].kind == X86OP_MEM && last->ops[1].base == X86_REG_EBP &&
            last->ops[1].index == X86_REG_INVALID && (i32)last->ops[1].disp == fc->this_bp) {
            n--;
            changed = true;
            continue;
        }
        /* `_RTC_CheckStackVars` block: `... call _RTC_CheckStackVars; pop eax; pop edx` */
        if (n >= 7 && last->id == X86_INS_POP && fc->insns[n - 2].id == X86_INS_POP &&
            is_rtc_or_cookie_call(lc, &fc->insns[n - 3]) && fc->insns[n - 4].id == X86_INS_LEA &&
            fc->insns[n - 5].id == X86_INS_PUSH && fc->insns[n - 6].id == X86_INS_MOV &&
            fc->insns[n - 7].id == X86_INS_PUSH) {
            n -= 7;
            changed = true;
            continue;
        }
        /* Variant without `push edx / push eax`: `mov ecx, ebp; lea edx, [desc]; call _RTC_CheckStackVars` */
        if (n >= 3 && is_rtc_or_cookie_call(lc, last) && fc->insns[n - 2].id == X86_INS_LEA &&
            fc->insns[n - 3].id == X86_INS_MOV) {
            n -= 3;
            changed = true;
            continue;
        }
        /* `__security_check_cookie`: `mov ecx, [ebp-4]; xor ecx, ebp; call __security_check_cookie` */
        if (n >= 3 && is_rtc_or_cookie_call(lc, last) && fc->insns[n - 2].id == X86_INS_XOR &&
            fc->insns[n - 3].id == X86_INS_MOV) {
            n -= 3;
            changed = true;
            continue;
        }
        /* SEH unwind: `mov ecx, [ebp-0xc]; mov fs:[0], ecx; pop ecx` */
        if (n >= 3 && last->id == X86_INS_POP && last->ops[0].reg == X86_REG_ECX &&
            fc->insns[n - 2].id == X86_INS_MOV && fc->insns[n - 2].ops[0].seg == X86_REG_FS &&
            fc->insns[n - 3].id == X86_INS_MOV) {
            n -= 3;
            changed = true;
            continue;
        }
        /* EH state reset: `mov dword ptr [ebp-4], -1` */
        if (last->id == X86_INS_MOV && last->ops[0].kind == X86OP_MEM && last->ops[0].base == X86_REG_EBP &&
            last->ops[0].disp == -4 && last->ops[1].kind == X86OP_IMM && last->ops[1].imm == -1) {
            n--;
            changed = true;
            continue;
        }
    }
    return n;
}

static size_t trim_prologue_insns(FuncCtx *fc, size_t start, size_t n) {
    /* Sometimes `mov [ebp-this], ecx` or `__security_cookie` setup sits right at dbg_start. */
    while (start < n) {
        const X86Insn *in = &fc->insns[start];
        if (fc->has_this && in->id == X86_INS_MOV && in->ops[0].kind == X86OP_MEM &&
            in->ops[0].base == X86_REG_EBP && in->ops[0].index == X86_REG_INVALID &&
            (i32)in->ops[0].disp == fc->this_bp && in->ops[1].kind == X86OP_REG && in->ops[1].reg == X86_REG_ECX) {
            start++;
            continue;
        }
        /* `mov eax, [__security_cookie]; xor eax, ebp; mov [ebp-4], eax` */
        if (start + 2 < n && in->id == X86_INS_MOV && fc->insns[start + 1].id == X86_INS_XOR &&
            fc->insns[start + 1].ops[1].reg == X86_REG_EBP && fc->insns[start + 2].id == X86_INS_MOV &&
            fc->insns[start + 2].ops[0].kind == X86OP_MEM && fc->insns[start + 2].ops[0].base == X86_REG_EBP &&
            fc->insns[start + 2].ops[0].disp == -4) {
            start += 3;
            continue;
        }
        break;
    }
    return start;
}

/* ---- public lift_function --------------------------------------------------------------------------------------- */

void lift_result_free(LiftResult *r) {
    if (!r) return;
    free(r->init_list);
    for (size_t i = 0; i < r->stmts.len; i++) free(r->stmts.data[i].text);
    vec_free(&r->stmts);
    vec_free(&r->skip_blocks);
    vec_free(&r->inline_locals);
    memset(r, 0, sizeof *r);
}

bool lift_is_trivial(const Tsv *f, u32 fr) {
    const char *kind = tcell(f, fr, "kind"), *name = tcell(f, fr, "name"), *file = tcell(f, fr, "file");
    if (strcmp(kind, "thunk") == 0 || strchr(name, '`') != NULL || !*file) return false;
    u32 ds = (u32)u64_cell(tcell(f, fr, "dbg_start")), de = (u32)u64_cell(tcell(f, fr, "dbg_end"));
    u32 sz = (u32)u64_cell(tcell(f, fr, "size"));
    if (de < ds || de > sz) return false;
    return (de - ds) <= 32;
}

bool lift_function(LiftCtx *lc, u32 fr, LiftResult *out) {
    memset(out, 0, sizeof *out);
    if (fr >= lc->t_func->nrows) return false;

    FuncCtx fc;
    memset(&fc, 0, sizeof fc);
    fc.lc = lc;
    fc.fr = fr;
    fc.out = out;
    fc.func_va = (u32)u64_cell(tsv_cell(lc->t_func, fr, (size_t)lc->cf_va));
    fc.func_size = (u32)u64_cell(tsv_cell(lc->t_func, fr, (size_t)lc->cf_size));
    fc.func_name = tsv_cell(lc->t_func, fr, (size_t)lc->cf_name);
    fc.cls_name = tsv_cell(lc->t_func, fr, (size_t)lc->cf_cls);
    fc.open_line = (u32)u64_cell(tsv_cell(lc->t_func, fr, (size_t)lc->cf_line));
    fc.end_line = (u32)u64_cell(tsv_cell(lc->t_func, fr, (size_t)lc->cf_end));
    fc.is_static_method = strcmp(tsv_cell(lc->t_func, fr, (size_t)lc->cf_method), "static") == 0;
    fc.is_member = *fc.cls_name != 0 && !fc.is_static_method;
    fc.is_ctor = fc.is_member && is_ctor_name(fc.func_name, fc.cls_name);
    fc.is_dtor = fc.is_member && is_dtor_name(fc.func_name, fc.cls_name);

    i32 func_mod = (i32)i64_cell(tsv_cell(lc->t_func, fr, (size_t)lc->cf_mod));
    lift_ensure_mod_types(lc, func_mod);

    u32 proc_ti = (u32)u64_cell(tsv_cell(lc->t_func, fr, (size_t)lc->cf_type));
    const TypeInfo *pt = ti_info(lc, proc_ti);
    const u64 *exact_owner = proc_ti ? umap_get(&lc->mfunc_owner_ti, proc_ti) : NULL;
    if (exact_owner && *exact_owner == UINT64_MAX) exact_owner = NULL;
    if (pt) {
        fc.ret_ti = pt->target_ti;
        if (*fc.cls_name) {
            const u64 *mv = smap_get(&lc->mod_class_ti, fc.cls_name);
            if (mv) fc.cls_ti = (u32)*mv;
        }
        if (!fc.cls_ti) {
            if (exact_owner) fc.cls_ti = (u32)*exact_owner;
            else if (pt->class_ti) fc.cls_ti = ti_resolve(lc, pt->class_ti);
        }
    }
    if (!fc.cls_ti && *fc.cls_name) fc.cls_ti = ti_resolve_name(lc, fc.cls_name);
    u32 ret_base = ti_strip(lc, fc.ret_ti);
    fc.is_void = fc.is_ctor || fc.is_dtor || ret_base == 0 || ret_base == 0x0003;

    /* Load locals, blocks, and clamp code_end before nameless RTC/switch data. */
    fc.code_end = fc.func_size;
    const u64 *lpacked = umap_get(&lc->locals_by_fva, fc.func_va);
    if (lpacked) {
        u32 lfirst = (u32)(*lpacked >> 32), lcount = (u32)(*lpacked & 0xFFFFFFFFu);
        u32 scope_s[16] = {0}, scope_e[16] = {fc.func_size};
        int blk_idx[16] = {-1};
        int sp = 0;
        for (u32 i = lfirst; i < lfirst + lcount; i++) {
            const char *kind = tsv_cell(lc->t_loc, i, (size_t)lc->cl_kind);
            if (strcmp(kind, "block") == 0) {
                u32 bs = (u32)u64_cell(tsv_cell(lc->t_loc, i, (size_t)lc->cl_off));
                u32 bl = (u32)u64_cell(tsv_cell(lc->t_loc, i, (size_t)lc->cl_len));
                if (sp + 1 < 16) {
                    sp++;
                    scope_s[sp] = bs;
                    scope_e[sp] = bs + bl;
                    if (fc.nblocks < COUNTOF(fc.block_starts)) {
                        int bi = (int)fc.nblocks++;
                        fc.block_starts[bi] = bs;
                        fc.block_ends[bi] = bs + bl;
                        fc.block_only_ucignore[bi] = true;
                        blk_idx[sp] = bi;
                    } else {
                        blk_idx[sp] = -1;
                    }
                }
                continue;
            }
            if (strcmp(kind, "end") == 0) {
                if (sp > 0) sp--;
                continue;
            }
            if (strcmp(kind, "callsite") == 0) {
                u32 cva = (u32)u64_cell(tsv_cell(lc->t_loc, i, (size_t)lc->cl_va));
                u32 cti = (u32)u64_cell(tsv_cell(lc->t_loc, i, (size_t)lc->cl_type));
                if (cva && cti) {
                    CallSite cs = {cva, cti};
                    vec_push(&fc.callsites, cs);
                }
                continue;
            }
            if (strcmp(kind, "ldata") == 0) {
                const char *lname = tsv_cell(lc->t_loc, i, (size_t)lc->cl_name);
                u32 lva = (u32)u64_cell(tsv_cell(lc->t_loc, i, (size_t)lc->cl_va));
                if (!*lname) {
                    if (lva > fc.func_va && lva - fc.func_va < fc.code_end) fc.code_end = lva - fc.func_va;
                } else {
                    LocStatic ls = {lva, (u32)u64_cell(tsv_cell(lc->t_loc, i, (size_t)lc->cl_type)), lname};
                    vec_push(&fc.statics, ls);
                    if (sp > 0 && blk_idx[sp] >= 0 && strcmp(lname, "ucIgnore") != 0)
                        fc.block_only_ucignore[blk_idx[sp]] = false;
                }
                continue;
            }
            bool is_bp = strcmp(kind, "bprel") == 0;
            const char *regname = is_bp ? "ebp" : tsv_cell(lc->t_loc, i, (size_t)lc->cl_reg);
            bool is_reg = strcmp(kind, "regrel") == 0 && (strcmp(regname, "ebp") == 0 || strcmp(regname, "ebx") == 0);
            if (is_bp || is_reg) {
                LocVar lv;
                lv.base_reg = (strcmp(regname, "ebx") == 0) ? (u16)X86_REG_EBX : (u16)X86_REG_EBP;
                lv.bp_off = (i32)i64_cell(tsv_cell(lc->t_loc, i, (size_t)lc->cl_off));
                lv.ti = (u32)u64_cell(tsv_cell(lc->t_loc, i, (size_t)lc->cl_type));
                lv.name = tsv_cell(lc->t_loc, i, (size_t)lc->cl_name);
                lv.decl = tsv_cell(lc->t_loc, i, (size_t)lc->cl_decl);
                lv.is_param = strcmp(tsv_cell(lc->t_loc, i, (size_t)lc->cl_param), "1") == 0;
                lv.is_this = lv.is_param && strcmp(lv.name, "this") == 0;
                lv.scope_start = scope_s[sp];
                lv.scope_end = scope_e[sp];
                lv.local_row = i;
                if (lv.is_this) {
                    fc.has_this = true;
                    fc.this_bp = lv.bp_off;
                    fc.this_base_reg = lv.base_reg;
                    if (!fc.cls_ti) {
                        u32 pti = 0;
                        if (ti_is_ptr(lc, lv.ti, &pti)) {
                            u32 resolved = ti_resolve(lc, pti);
                            if (ti_is_udt(lc, resolved)) fc.cls_ti = resolved;
                        }
                    }
                }
                if (sp > 0 && blk_idx[sp] >= 0) fc.block_only_ucignore[blk_idx[sp]] = false;
                vec_push(&fc.locals, lv);
            }
        }
    }

    /* Detect hidden sret return-value buffer parameter at [ebp+8] (or [ebx+8] for SSE-aligned frames). */
    if (!fc.is_void && !fc.is_ctor && !fc.is_dtor && ti_is_udt(lc, fc.ret_ti)) {
        bool has_bp8 = find_local_bp(&fc, X86_REG_EBP, 8, 0) != NULL;
        bool has_bx8 = find_local_bp(&fc, X86_REG_EBX, 8, 0) != NULL;
        bool uses_ebx_params = false;
        for (size_t k = 0; k < fc.locals.len; k++)
            if (fc.locals.data[k].base_reg == X86_REG_EBX && fc.locals.data[k].bp_off > 0) uses_ebx_params = true;
        if (uses_ebx_params && !has_bx8) {
            fc.has_sret = true;
            fc.sret_base_reg = X86_REG_EBX;
            fc.sret_bp = 8;
        } else if (!has_bp8) {
            fc.has_sret = true;
            fc.sret_base_reg = X86_REG_EBP;
            fc.sret_bp = 8;
        }
    }

    u32 dbg_start = (u32)u64_cell(tsv_cell(lc->t_func, fr, (size_t)lc->cf_dbg_s));
    u32 dbg_end = (u32)u64_cell(tsv_cell(lc->t_func, fr, (size_t)lc->cf_dbg_e));
    if (dbg_end == 0 || dbg_end > fc.code_end) dbg_end = fc.code_end;
    if (dbg_start > dbg_end) dbg_start = dbg_end;
    out->body_bytes = dbg_end - dbg_start;

    const u8 *code = pe_va_ptr(&lc->pe, fc.func_va, fc.code_end);
    if (!code) {
        vec_free(&fc.locals);
        vec_free(&fc.statics);
        vec_free(&fc.callsites);
        arena_free(&fc.ar);
        return false;
    }

    /* Decode instructions in [dbg_start, dbg_end). */
    VEC(X86Insn) raw = {0};
    for (u32 at = dbg_start; at < dbg_end;) {
        X86Insn *in = vec_push_zero(&raw);
        if (!dis_one_x86(lc->dis, code + at, dbg_end - at, fc.func_va + at, in)) {
            vec_free(&raw);
            vec_free(&fc.locals);
            vec_free(&fc.statics);
            vec_free(&fc.callsites);
            arena_free(&fc.ar);
            return false;
        }
        at += in->size;
    }

    fc.insns = raw.data;
    fc.ninsns = raw.len;

    /* Trim extra prologue/epilogue idioms inside [dbg_start, dbg_end). */
    size_t trim_end = trim_epilogue_insns(&fc, fc.ninsns);
    size_t trim_start = trim_prologue_insns(&fc, 0, trim_end);
    u32 epilogue_va = trim_end < fc.ninsns ? fc.insns[trim_end].va : (fc.func_va + dbg_end);

    fc.insns = raw.data + trim_start;
    fc.ninsns = trim_end - trim_start;
    out->insn_total = (u32)fc.ninsns;

    /* Map each body instruction to its source line from lines.tsv. */
    fc.insn_lines = xcalloc(fc.ninsns + 1, sizeof *fc.insn_lines);
    const u64 *lnpacked = umap_get(&lc->lines_by_fva, fc.func_va);
    const char *ffile = tsv_cell(lc->t_func, fr, (size_t)lc->cf_file);
    for (size_t i = 0; i < fc.ninsns; i++) {
        u32 off = fc.insns[i].va - fc.func_va;
        u32 best_line = fc.open_line;
        if (lnpacked) {
            u32 lf = (u32)(*lnpacked >> 32), ln = (u32)(*lnpacked & 0xFFFFFFFFu);
            u32 best_off = 0;
            bool got = false;
            for (u32 k = lf; k < lf + ln; k++) {
                u32 lo = (u32)u64_cell(tsv_cell(lc->t_line, k, (size_t)lc->cln_off));
                u32 ll = (u32)u64_cell(tsv_cell(lc->t_line, k, (size_t)lc->cln_line));
                if (ll >= 0xF00000) continue;
                if (*ffile && strcmp(tsv_cell(lc->t_line, k, (size_t)lc->cln_file), ffile) != 0) continue;
                if (lo <= off && (!got || lo >= best_off)) {
                    best_off = lo;
                    best_line = ll;
                    got = true;
                }
            }
        }
        fc.insn_lines[i] = best_line;
    }

    if (fc.ninsns > 0) {
        detect_asserts(&fc);
        lift_body_insns(&fc, epilogue_va);
    }

    out->ok = true;
    out->full = (out->insn_unrec == 0);
    if (fc.init_list.len) out->init_list = sb_detach(&fc.init_list);
    else sb_free(&fc.init_list);

    free(fc.insn_lines);
    vec_free(&raw);
    vec_free(&fc.asserts);
    vec_free(&fc.regions);
    vec_free(&fc.locals);
    vec_free(&fc.statics);
    vec_free(&fc.callsites);
    arena_free(&fc.ar);
    return true;
}

/* ---- CLI: pdbx.exe lift ----------------------------------------------------------------------------------------- */

static void print_lifted_func(Tables *ts, LiftCtx *lc, u32 fr) {
    const Tsv *f = tables_get(ts, T_FUNCTIONS), *m = tables_get(ts, T_MODULES);
    u32 mod_idx = (u32)u64_cell(tcell(f, fr, "mod"));
    bool c_lang = mod_idx < m->nrows && strcmp(tcell(m, mod_idx, "language"), "c") == 0;
    const char *va = tcell(f, fr, "va"), *name = tcell(f, fr, "name");
    bool method = *tcell(f, fr, "class") != 0;

    LiftResult lr = {0};
    if (!lift_function(lc, fr, &lr)) {
        printf("// %s  %s  (could not decode)\n", va, name);
        return;
    }
    Writer w = {{0}, 1};
    u32 open = (u32)u64_cell(tcell(f, fr, "line"));
    w.line = open > 0 ? open : 1;
    put_line(&w, "// match: %s  (%u body bytes; %s)", va, lr.body_bytes, lr.full ? "full lift" : "partial lift");
    if (method) put_line(&w, "// %s", name);
    char *sig = draft_signature(ts, fr, c_lang, false);
    put_line(&w, "%s", sig);
    free(sig);
    if (lr.init_list && *lr.init_list) put_line(&w, "    : %s", lr.init_list);
    /* Reset writer line so open brace sits at `open` without huge leading blank lines. */
    w.line = open > 0 ? open : 1;
    draft_body_lifted(ts, &w, fr, &lr);
    fwrite(w.out.data ? w.out.data : "", 1, w.out.len, stdout);
    sb_free(&w.out);
    lift_result_free(&lr);
}

typedef struct {
    const char *label;
    u32 lo, hi;
    u64 total, ok, full, insns, unrec;
} Band;

static void print_stats(Tables *ts, LiftCtx *lc, const U32Vec *rows, const char *scope) {
    Band bands[] = {
        {"0 (empty)", 0, 0, 0, 0, 0, 0, 0},
        {"1..12 B", 1, 12, 0, 0, 0, 0, 0},
        {"13..24 B", 13, 24, 0, 0, 0, 0, 0},
        {"25..32 B", 25, 32, 0, 0, 0, 0, 0},
        {"33..64 B", 33, 64, 0, 0, 0, 0, 0},
        {"65..128 B", 65, 128, 0, 0, 0, 0, 0},
        {"129+ B", 129, 0xFFFFFFFFu, 0, 0, 0, 0, 0},
    };
    Band tot = {"total", 0, 0xFFFFFFFFu, 0, 0, 0, 0, 0};
    for (size_t i = 0; i < rows->len; i++) {
        u32 fr = rows->data[i];
        LiftResult lr = {0};
        bool ok = lift_function(lc, fr, &lr);
        Band *b = &bands[COUNTOF(bands) - 1];
        for (size_t k = 0; k < COUNTOF(bands); k++) {
            if (lr.body_bytes >= bands[k].lo && lr.body_bytes <= bands[k].hi) {
                b = &bands[k];
                break;
            }
        }
        b->total++, tot.total++;
        if (ok) {
            b->ok++, tot.ok++;
            b->insns += lr.insn_total, tot.insns += lr.insn_total;
            b->unrec += lr.insn_unrec, tot.unrec += lr.insn_unrec;
            if (lr.full) b->full++, tot.full++;
        }
        lift_result_free(&lr);
    }
    printf("lift stats (%s): %llu functions\n", scope, (unsigned long long)tot.total);
    printf("  %-12s %8s %8s %7s  %10s %10s %7s\n", "body size", "funcs", "full", "full%", "insns", "lifted", "insn%");
    for (size_t k = 0; k < COUNTOF(bands); k++) {
        Band *b = &bands[k];
        if (!b->total) continue;
        double fp = 100.0 * (double)b->full / (double)b->total;
        double ip = b->insns ? 100.0 * (double)(b->insns - b->unrec) / (double)b->insns : 100.0;
        printf("  %-12s %8llu %8llu %6.1f%%  %10llu %10llu %6.1f%%\n", b->label, (unsigned long long)b->total,
               (unsigned long long)b->full, fp, (unsigned long long)b->insns,
               (unsigned long long)(b->insns - b->unrec), ip);
    }
    double fp = tot.total ? 100.0 * (double)tot.full / (double)tot.total : 0.0;
    double ip = tot.insns ? 100.0 * (double)(tot.insns - tot.unrec) / (double)tot.insns : 100.0;
    printf("  %-12s %8llu %8llu %6.1f%%  %10llu %10llu %6.1f%%\n", tot.label, (unsigned long long)tot.total,
           (unsigned long long)tot.full, fp, (unsigned long long)tot.insns, (unsigned long long)(tot.insns - tot.unrec),
           ip);
    (void)ts;
}

static bool is_handwritten_func(const Tsv *f, u32 fr) {
    const char *kind = tcell(f, fr, "kind"), *name = tcell(f, fr, "name"), *file = tcell(f, fr, "file");
    return strcmp(kind, "thunk") != 0 && !strchr(name, '`') && *file != 0;
}

/* Resolve target argument into a list of function rows (either one/more functions or a module's functions). */
static int resolve_lift_targets(Tables *ts, const char *arg, bool all_trivial, bool stats, U32Vec *rows,
                                char **scope_out) {
    const Tsv *f = tables_get(ts, T_FUNCTIONS), *m = tables_get(ts, T_MODULES);
    if (!arg) {
        for (u32 r = 0; r < f->nrows; r++) {
            if (!is_handwritten_func(f, r)) continue;
            if (all_trivial && !lift_is_trivial(f, r)) continue;
            vec_push(rows, r);
        }
        *scope_out = xstrdup(all_trivial ? "all trivial hand-written functions" : "all hand-written functions");
        return 0;
    }

    /* 1. Hex address -> function containing VA. */
    u64 va = 0;
    if (str_iprefix(arg, "0x") && str_parse_u64(arg, &va)) {
        int c_va = tcol(f, "va"), c_sz = tcol(f, "size");
        for (u32 r = 0; r < f->nrows; r++) {
            u64 s = u64_cell(tsv_cell(f, r, (size_t)c_va)), sz = u64_cell(tsv_cell(f, r, (size_t)c_sz));
            if (va == s || (va > s && va - s < sz)) vec_push(rows, r);
        }
        if (!rows->len) {
            fprintf(stderr, "pdbx: lift: no function at %s\n", arg);
            return 1;
        }
        *scope_out = xstrdup(arg);
        return 0;
    }

    /* 2. Module match first when arg looks like an object, source path, or module index. */
    bool prefer_mod = str_isuffix(arg, ".obj") || str_isuffix(arg, ".cpp") || str_isuffix(arg, ".c") ||
                      strchr(arg, '\\') || strchr(arg, '/') || (isdigit((unsigned char)arg[0]) && !strchr(arg, ':'));
    if (prefer_mod) {
        U32Vec mods = {0};
        find_modules(ts, arg, &mods);
        if (mods.len == 1) {
            U32Vec mfuncs = {0};
            module_functions_by_line(ts, mods.data[0], &mfuncs);
            for (size_t i = 0; i < mfuncs.len; i++) {
                u32 fr = mfuncs.data[i];
                if (!is_handwritten_func(f, fr)) continue;
                if (all_trivial && !lift_is_trivial(f, fr)) continue;
                vec_push(rows, fr);
            }
            *scope_out = xstrdup(tcell(m, mods.data[0], "object"));
            vec_free(&mfuncs);
            vec_free(&mods);
            return 0;
        }
        if (mods.len > 1) {
            fprintf(stderr, "pdbx: lift: %zu modules match %s:\n", mods.len, arg);
            for (size_t i = 0; i < mods.len && i < 30; i++)
                fprintf(stderr, "  %5s  %-50s %s\n", tcell(m, mods.data[i], "mod"), tcell(m, mods.data[i], "object"),
                        tcell(m, mods.data[i], "source"));
            vec_free(&mods);
            return 1;
        }
        vec_free(&mods);
    }

    /* 3. Function match (decorated, exact name, ::last_comp). */
    int c_name = tcol(f, "name"), c_mang = tcol(f, "mangled");
    if (arg[0] == '?') {
        rows_where(f, c_mang, arg, rows);
    } else {
        rows_where(f, c_name, arg, rows);
        if (!rows->len) {
            size_t n = strlen(arg);
            for (u32 r = 0; r < f->nrows; r++) {
                const char *nm = tsv_cell(f, r, (size_t)c_name);
                size_t len = strlen(nm);
                if (len > n + 2 && strcmp(nm + len - n, arg) == 0 && nm[len - n - 1] == ':' && nm[len - n - 2] == ':')
                    vec_push(rows, r);
            }
        }
    }
    if (rows->len) {
        if (all_trivial) {
            size_t keep = 0;
            for (size_t i = 0; i < rows->len; i++)
                if (lift_is_trivial(f, rows->data[i])) rows->data[keep++] = rows->data[i];
            rows->len = keep;
        }
        *scope_out = xstrdup(arg);
        return 0;
    }

    /* 4. Module substring fallback. */
    U32Vec mods = {0};
    find_modules(ts, arg, &mods);
    if (mods.len == 1) {
        U32Vec mfuncs = {0};
        module_functions_by_line(ts, mods.data[0], &mfuncs);
        for (size_t i = 0; i < mfuncs.len; i++) {
            u32 fr = mfuncs.data[i];
            if (!is_handwritten_func(f, fr)) continue;
            if (all_trivial && !lift_is_trivial(f, fr)) continue;
            vec_push(rows, fr);
        }
        *scope_out = xstrdup(tcell(m, mods.data[0], "object"));
        vec_free(&mfuncs);
        vec_free(&mods);
        return 0;
    }
    vec_free(&mods);

    /* 5. Function substring / glob fallback. */
    for (u32 r = 0; r < f->nrows; r++) {
        if (name_matches(arg, tsv_cell(f, r, (size_t)c_name))) {
            if (all_trivial && !lift_is_trivial(f, r)) continue;
            vec_push(rows, r);
        }
    }
    if (!rows->len) {
        fprintf(stderr, "pdbx: lift: no function or module matches %s\n", arg);
        return 1;
    }
    if (rows->len > 20 && !stats && !all_trivial && !strchr(arg, '*') && !strchr(arg, '?')) {
        fprintf(stderr, "pdbx: lift: %zu functions match %s (use a more specific name, 0xVA, or --stats):\n",
                rows->len, arg);
        for (size_t i = 0; i < rows->len && i < 30; i++) {
            u32 r = rows->data[i];
            fprintf(stderr, "  %s %6s  %s  (%s)\n", tcell(f, r, "va"), tcell(f, r, "size"), tcell(f, r, "name"),
                    tcell(f, r, "object"));
        }
        return 1;
    }
    *scope_out = xstrdup(arg);
    return 0;
}

int cmd_lift(Tables *ts, int argc, char **argv) {
    StrList targets = {0};
    bool all_trivial = false, stats = false;
    u32 max_out = 0;
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--all-trivial") == 0) all_trivial = true;
        else if (strcmp(argv[i], "--stats") == 0) stats = true;
        else if (strcmp(argv[i], "--max") == 0 && i + 1 < argc) {
            if (!str_parse_u32(argv[++i], &max_out)) {
                fprintf(stderr, "pdbx: lift: --max: invalid number %s\n", argv[i]);
                strlist_free(&targets);
                return 2;
            }
        } else if (argv[i][0] == '-') {
            fprintf(stderr, "pdbx: lift: unknown option %s\n", argv[i]);
            strlist_free(&targets);
            return 2;
        } else {
            vec_push(&targets, xstrdup(argv[i]));
        }
    }
    if (!targets.len && !all_trivial && !stats) {
        fprintf(stderr,
                "usage: pdbx.exe lift [<0xVA|name|object|path substring> ...] [--all-trivial] [--stats] [--max N]\n");
        strlist_free(&targets);
        return 2;
    }

    U32Vec rows = {0};
    U32Map seen = {0};
    StrBuf scope_sb = {0};
    int rc = 0;
    if (!targets.len) {
        char *scope = NULL;
        rc = resolve_lift_targets(ts, NULL, all_trivial, stats, &rows, &scope);
        if (scope) {
            sb_puts(&scope_sb, scope);
            free(scope);
        }
    } else {
        for (size_t i = 0; i < targets.len; i++) {
            U32Vec sub = {0};
            char *sub_scope = NULL;
            int arc = resolve_lift_targets(ts, targets.data[i], all_trivial, stats, &sub, &sub_scope);
            if (arc != 0) {
                if (arc > rc) rc = arc;
            } else {
                if (sub_scope && *sub_scope) {
                    if (scope_sb.len) sb_puts(&scope_sb, ", ");
                    sb_puts(&scope_sb, sub_scope);
                }
                for (size_t k = 0; k < sub.len; k++) {
                    u32 fr = sub.data[k];
                    bool ins = false;
                    umap_put(&seen, fr, &ins);
                    if (ins) vec_push(&rows, fr);
                }
            }
            vec_free(&sub);
            free(sub_scope);
        }
    }
    umap_free(&seen);
    strlist_free(&targets);

    if (rows.len) {
        LiftCtx *lc = lift_open(ts);
        if (stats) {
            print_stats(ts, lc, &rows, sb_cstr(&scope_sb));
        } else {
            size_t limit = max_out && max_out < rows.len ? max_out : rows.len;
            for (size_t i = 0; i < limit; i++) {
                if (i) printf("\n");
                print_lifted_func(ts, lc, rows.data[i]);
            }
            if (limit < rows.len) printf("\n// ... %zu more functions (--max 0 prints all)\n", rows.len - limit);
        }
        lift_close(lc);
    }
    vec_free(&rows);
    sb_free(&scope_sb);
    return rc;
}
