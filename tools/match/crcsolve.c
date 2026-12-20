/* crcsolve.c: bounded relocation-CRC solver for VC9 -ZI function-local static scopes, $S<n> guards, and $LN
 * labels (docs/match.md "The contribution CRCs" and "VC9 lexical scope and static-guard numbering"). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "match.h"
#include "sev2/hash.h"

/* ---- symbol parsing and formatting ---------------------------------------------------------------------------- */

static void encode_msvc_scope(u32 scope, char *buf, size_t cap) {
    if (scope >= 1 && scope <= 10) {
        snprintf(buf, cap, "%u", scope - 1);
        return;
    }
    char rev[16];
    size_t n = 0;
    u32 v = scope;
    do {
        rev[n++] = (char)('A' + (v & 0xFu));
        v >>= 4;
    } while (v && n < sizeof rev - 1);
    size_t o = 0;
    while (n > 0 && o + 2 < cap) buf[o++] = rev[--n];
    if (o + 1 < cap) buf[o++] = '@';
    buf[o] = 0;
}

static char *rebuild_local_static_sym(const char *sym, const char *new_local, u32 new_scope) {
    if (!sym || sym[0] != '?') return NULL;
    const char *at = strchr(sym + 1, '@');
    if (!at || at == sym + 1 || at[1] != '?') return NULL;
    const char *p = at + 2;
    if (*p >= '0' && *p <= '9') {
        p++;
    } else if (*p >= 'A' && *p <= 'P' && !str_prefix(p, "A0x")) {
        while (*p >= 'A' && *p <= 'P') p++;
        if (*p != '@') return NULL;
        p++;
    } else {
        return NULL;
    }
    if (*p != '?') return NULL;
    char sc_buf[20];
    encode_msvc_scope(new_scope, sc_buf, sizeof sc_buf);
    if (new_local) return xprintf("?%s@?%s%s", new_local, sc_buf, p);
    return xprintf("%.*s@?%s%s", (int)(at - sym), sym, sc_buf, p);
}

static bool is_guard_local(const char *s, u32 *num_out) {
    if (!s || s[0] != '$' || s[1] != 'S' || s[2] < '0' || s[2] > '9') return false;
    u32 v = 0;
    for (const char *p = s + 2; *p; p++) {
        if (*p < '0' || *p > '9') return false;
        v = v * 10u + (u32)(*p - '0');
    }
    if (num_out) *num_out = v;
    return true;
}

bool parse_ln_label(const char *name, u32 *num_out) {
    if (!name || name[0] != '$' || name[1] != 'L' || name[2] != 'N' || name[3] < '0' || name[3] > '9') return false;
    u64 v = 0;
    for (const char *p = name + 3; *p; p++) {
        if (*p < '0' || *p > '9') return false;
        v = v * 10u + (u64)(*p - '0');
        if (v > 99999u) return false;
    }
    if (v == 0) return false;
    if (num_out) *num_out = (u32)v;
    return true;
}

/* ---- fast GF(2) collapsed CRC evaluator ----------------------------------------------------------------------- */

static const Crc32 *solver_crc(void) {
    static Crc32 crc;
    static bool ready;
    if (!ready) {
        crc32_setup(&crc, 0xEDB88320u, 0, 0);
        ready = true;
    }
    return &crc;
}

static u32 gf2_apply(const u32 mat[32], u32 vec) {
    u32 r = 0;
    for (int b = 0; vec; b++, vec >>= 1) {
        if (vec & 1u) r ^= mat[b];
    }
    return r;
}

static void gf2_mul(u32 out[32], const u32 a[32], const u32 b[32]) {
    u32 tmp[32];
    for (int i = 0; i < 32; i++) tmp[i] = gf2_apply(a, b[i]);
    memcpy(out, tmp, sizeof tmp);
}

static void gf2_advance_mat(u32 out[32], size_t nbytes) {
    const Crc32 *c = solver_crc();
    u32 base[32], res[32];
    u8 zero = 0;
    for (int b = 0; b < 32; b++) {
        base[b] = crc32_update(c, 1u << b, &zero, 1);
        res[b] = 1u << b;
    }
    while (nbytes) {
        if (nbytes & 1u) gf2_mul(res, base, res);
        nbytes >>= 1;
        if (nbytes) gf2_mul(base, base, base);
    }
    memcpy(out, res, sizeof res);
}

typedef struct {
    u32 tab[4][256];
    u32 crc;
} FixedChunk;

static void chunk_build(FixedChunk *fc, const u8 *data, size_t len) {
    const Crc32 *c = solver_crc();
    fc->crc = crc32_update(c, 0, data, len);
    u32 mat[32];
    gf2_advance_mat(mat, len);
    for (int k = 0; k < 4; k++) {
        fc->tab[k][0] = 0;
        for (int bit = 0; bit < 8; bit++) {
            u32 col = mat[k * 8 + bit];
            for (int m = 0; m < (1 << bit); m++) {
                fc->tab[k][m | (1 << bit)] = fc->tab[k][m] ^ col;
            }
        }
    }
}

static inline u32 chunk_apply(const FixedChunk *fc, u32 st) {
    return fc->tab[0][st & 0xFFu] ^ fc->tab[1][(st >> 8) & 0xFFu] ^ fc->tab[2][(st >> 16) & 0xFFu] ^
           fc->tab[3][(st >> 24) & 0xFFu] ^ fc->crc;
}

static inline u32 crc_sym_fast(const Crc32 *c, u32 st, const char *name, size_t len) {
    if (len <= 8) {
        u8 field[8] = {0};
        memcpy(field, name, len);
        return crc32_update(c, st, field, 8);
    }
    return crc32_update(c, st, name, len);
}

enum { PV_LOCAL = 1, PV_LN = 2 };

typedef struct {
    u8 kind;
    u32 group;
    FixedChunk after; /* includes this reloc's own 6-byte (offset, type) + all fixed relocs until next var */
} PlanVar;

typedef struct {
    const Crc32 *crc;
    u32 init_crc;
    PlanVar *vars;
    size_t nvars;
} CrcPlan;

static void append_sym_bytes(StrBuf *sb, const char *name) {
    size_t n = strlen(name);
    if (n <= 8) {
        char field[8] = {0};
        memcpy(field, name, n);
        sb_append(sb, field, 8);
    } else {
        sb_append(sb, name, n);
    }
}

static void plan_build(CrcPlan *pl, const Coff *obj, int secno, const char *const *base_names,
                       const u8 *reloc_kind, const u32 *reloc_group) {
    memset(pl, 0, sizeof *pl);
    pl->crc = solver_crc();
    const CoffSection *sec = &obj->sections[secno - 1];
    const char *start = contrib_reloc_crc_start(obj, secno);

    /* Walk relocations in cl's exact run-reversed order (runs of 10, 20, 40, ...). */
    VEC(PlanVar) vars = {0};
    StrBuf buf = {0};
    sb_append(&buf, start, strlen(start));
    bool seen_var = false;

    for (u32 first = 0, run = 10; first < sec->nrelocs; first += run, run *= 2) {
        u32 end = first + run < sec->nrelocs ? first + run : sec->nrelocs;
        for (u32 i = end; i-- > first;) {
            const CoffReloc *r = &sec->relocs[i];
            u8 field[6] = {(u8)r->offset, (u8)(r->offset >> 8), (u8)(r->offset >> 16), (u8)(r->offset >> 24),
                           (u8)r->type,   (u8)(r->type >> 8)};
            if (reloc_kind[i]) {
                if (!seen_var) {
                    pl->init_crc = crc32_update(pl->crc, 0, buf.data, buf.len);
                    seen_var = true;
                } else {
                    chunk_build(&vars.data[vars.len - 1].after, (const u8 *)buf.data, buf.len);
                }
                sb_clear(&buf);
                PlanVar *pv = vec_push_zero(&vars);
                pv->kind = reloc_kind[i];
                pv->group = reloc_group[i];
                sb_append(&buf, (const char *)field, sizeof field);
            } else {
                const CoffSymbol *s = coff_symbol(obj, r->symbol);
                const char *name = base_names && base_names[i] ? base_names[i] : s ? s->name : "";
                append_sym_bytes(&buf, name);
                sb_append(&buf, (const char *)field, sizeof field);
            }
        }
    }
    if (!seen_var) {
        pl->init_crc = crc32_update(pl->crc, 0, buf.data, buf.len);
    } else {
        chunk_build(&vars.data[vars.len - 1].after, (const u8 *)buf.data, buf.len);
    }
    sb_free(&buf);
    pl->vars = vars.data;
    pl->nvars = vars.len;
}

static void plan_free(CrcPlan *pl) {
    free(pl->vars);
    memset(pl, 0, sizeof *pl);
}

/* ---- pre-cached symbol strings for fast evaluation ------------------------------------------------------------ */

typedef struct {
    char *s;
    size_t len;
} SymStr;

enum { SCOPE_CACHE_MAX = 544, LN_CACHE_MAX = 1024 };

typedef struct {
    CrcPlan plan;
    u32 want_crc;
    u32 evals;
    const CrcLocalGroup *locals;
    size_t nlocals;
    const CrcLnGroup *lns;
    size_t nlns;
    /* Per local group g: pre-built sym for scope s in [1..SCOPE_CACHE_MAX] (lazy per s, or built on demand). */
    SymStr **local_cache;
    const char **local_base_name; /* guard target name if known, else local_name */
    /* Pre-built "$LN<n>" for n in [1..LN_CACHE_MAX]. */
    SymStr ln_cache[LN_CACHE_MAX + 1];
    /* Current assignment pointers. */
    const SymStr **cur_local;
    const SymStr **cur_ln;
} SolveCtx;

static const SymStr *get_local_sym(SolveCtx *sc, size_t g, u32 scope) {
    if (scope < 1 || scope > SCOPE_CACHE_MAX) return NULL;
    SymStr *slot = &sc->local_cache[g][scope];
    if (!slot->s) {
        slot->s = rebuild_local_static_sym(sc->locals[g].our_sym, sc->local_base_name[g], scope);
        if (!slot->s) return NULL;
        slot->len = strlen(slot->s);
    }
    return slot;
}

static const SymStr *get_ln_sym(SolveCtx *sc, u32 num) {
    if (num < 1 || num > LN_CACHE_MAX) return NULL;
    SymStr *slot = &sc->ln_cache[num];
    if (!slot->s) {
        slot->s = xprintf("$LN%u", num);
        slot->len = strlen(slot->s);
    }
    return slot;
}

static inline bool eval_current(SolveCtx *sc) {
    sc->evals++;
    const Crc32 *crc = sc->plan.crc;
    u32 st = sc->plan.init_crc;
    for (size_t v = 0; v < sc->plan.nvars; v++) {
        const PlanVar *pv = &sc->plan.vars[v];
        const SymStr *ss = pv->kind == PV_LOCAL ? sc->cur_local[pv->group] : sc->cur_ln[pv->group];
        st = crc_sym_fast(crc, st, ss->s, ss->len);
        st = chunk_apply(&pv->after, st);
    }
    return st == sc->want_crc;
}

static bool set_all_default_locals(SolveCtx *sc, u32 *scopes) {
    for (size_t g = 0; g < sc->nlocals; g++) {
        scopes[g] = sc->locals[g].our_scope;
        sc->cur_local[g] = get_local_sym(sc, g, scopes[g]);
        if (!sc->cur_local[g]) return false;
    }
    return true;
}

static bool set_all_default_lns(SolveCtx *sc, u32 *lnums) {
    for (size_t l = 0; l < sc->nlns; l++) {
        lnums[l] = sc->lns[l].our_num;
        sc->cur_ln[l] = get_ln_sym(sc, lnums[l]);
        if (!sc->cur_ln[l]) return false;
    }
    return true;
}

static bool apply_ln_uniform(SolveCtx *sc, int d_ln, u32 *lnums) {
    for (size_t l = 0; l < sc->nlns; l++) {
        int v = (int)sc->lns[l].our_num + d_ln;
        if (v < 1 || v > LN_CACHE_MAX) return false;
        lnums[l] = (u32)v;
        sc->cur_ln[l] = get_ln_sym(sc, (u32)v);
    }
    return true;
}

static bool apply_ln_split(SolveCtx *sc, size_t split, int d_lo, int d_hi, u32 *lnums) {
    for (size_t l = 0; l < sc->nlns; l++) {
        int v = (int)sc->lns[l].our_num + (l < split ? d_lo : d_hi);
        if (v < 1 || v > LN_CACHE_MAX) return false;
        lnums[l] = (u32)v;
        sc->cur_ln[l] = get_ln_sym(sc, (u32)v);
    }
    return true;
}

static bool apply_local_shift(SolveCtx *sc, size_t from, int delta, u32 *scopes) {
    for (size_t g = 0; g < sc->nlocals; g++) {
        int v = (int)sc->locals[g].our_scope + (g >= from ? delta : 0);
        if (v < 1 || v > SCOPE_CACHE_MAX) return false;
        scopes[g] = (u32)v;
        sc->cur_local[g] = get_local_sym(sc, g, (u32)v);
        if (!sc->cur_local[g]) return false;
    }
    return true;
}

static bool apply_local_two_point(SolveCtx *sc, size_t p1, int d1, size_t p2, int d2, u32 *scopes) {
    for (size_t g = 0; g < sc->nlocals; g++) {
        int v = (int)sc->locals[g].our_scope + (g >= p1 ? d1 : 0) + (g >= p2 ? d2 : 0);
        if (v < 1 || v > SCOPE_CACHE_MAX) return false;
        scopes[g] = (u32)v;
        sc->cur_local[g] = get_local_sym(sc, g, (u32)v);
        if (!sc->cur_local[g]) return false;
    }
    return true;
}

static bool apply_local_steps(SolveCtx *sc, const int *steps, u32 *scopes) {
    int cum = 0;
    for (size_t g = 0; g < sc->nlocals; g++) {
        cum += steps[g];
        int v = (int)sc->locals[g].our_scope + cum;
        if (v < 1 || v > SCOPE_CACHE_MAX) return false;
        scopes[g] = (u32)v;
        sc->cur_local[g] = get_local_sym(sc, g, (u32)v);
        if (!sc->cur_local[g]) return false;
    }
    return true;
}

/* Generates delta sequence 0, +1, -1, +2, -2, ... covering [lo, hi] ordered by |d|. */
static size_t build_delta_order(int lo, int hi, bool include_zero, int *out) {
    size_t n = 0;
    if (include_zero && lo <= 0 && hi >= 0) out[n++] = 0;
    int max_abs = (-lo > hi) ? -lo : hi;
    for (int d = 1; d <= max_abs; d++) {
        if (d <= hi) out[n++] = d;
        if (-d >= lo) out[n++] = -d;
    }
    return n;
}

/* ---- sorting comparators -------------------------------------------------------------------------------------- */

static int cmp_local_group(const void *a, const void *b) {
    const CrcLocalGroup *x = a, *y = b;
    if (x->our_scope != y->our_scope) return x->our_scope < y->our_scope ? -1 : 1;
    u32 rx = x->reloc_idxs.len ? x->reloc_idxs.data[0] : 0;
    u32 ry = y->reloc_idxs.len ? y->reloc_idxs.data[0] : 0;
    return rx < ry ? -1 : rx > ry ? 1 : 0;
}

static int cmp_ln_group(const void *a, const void *b) {
    const CrcLnGroup *x = a, *y = b;
    return x->our_num < y->our_num ? -1 : x->our_num > y->our_num ? 1 : 0;
}

/* ---- solver entry point --------------------------------------------------------------------------------------- */

bool crc_solve_relocs(const Coff *obj, int secno, const char *const *base_names, const u32 *reloc_target_vas,
                      const char *const *reloc_target_globals, const u32 *unpublic_idxs, size_t nunpublic,
                      u32 want_crc, CrcSolveResult *out) {
    memset(out, 0, sizeof *out);
    const CoffSection *sec = &obj->sections[secno - 1];
    if (!sec->nrelocs || !nunpublic) return false;

    /* 1. Group non-public function-local statics and $LN labels. */
    VEC(CrcLocalGroup) lgroups = {0};
    VEC(CrcLnGroup) lngroups = {0};

    for (size_t k = 0; k < nunpublic; k++) {
        u32 ri = unpublic_idxs[k];
        if (ri >= sec->nrelocs) continue;
        const CoffReloc *r = &sec->relocs[ri];
        const CoffSymbol *s = coff_symbol(obj, r->symbol);
        if (!s || !s->name) continue;
        const char *sym_name = base_names && base_names[ri] ? base_names[ri] : s->name;

        char *lname = NULL;
        u32 lscope = 0;
        u32 ln_num = 0;
        if (parse_local_static(sym_name, &lname, &lscope)) {
            size_t found = lgroups.len;
            for (size_t g = 0; g < lgroups.len; g++) {
                if (strcmp(lgroups.data[g].our_sym, sym_name) == 0) {
                    found = g;
                    break;
                }
            }
            if (found == lgroups.len) {
                CrcLocalGroup *gr = vec_push_zero(&lgroups);
                gr->our_sym = sym_name;
                gr->local_name = lname;
                gr->our_scope = lscope;
                gr->solved_scope = lscope;
                gr->target_va = reloc_target_vas ? reloc_target_vas[ri] : 0;
                if (reloc_target_globals && reloc_target_globals[ri] && *reloc_target_globals[ri]) {
                    gr->target_global = xstrdup(reloc_target_globals[ri]);
                }
                gr->is_guard = is_guard_local(lname, &gr->our_guard_num);
                gr->solved_guard_num = gr->our_guard_num;
                if (gr->is_guard && gr->target_global) {
                    gr->has_target_guard = is_guard_local(gr->target_global, &gr->target_guard_num);
                    if (gr->has_target_guard) gr->solved_guard_num = gr->target_guard_num;
                }
            } else {
                free(lname);
            }
            vec_push(&lgroups.data[found].reloc_idxs, ri);
        } else if (parse_ln_label(sym_name, &ln_num)) {
            size_t found = lngroups.len;
            for (size_t l = 0; l < lngroups.len; l++) {
                if (lngroups.data[l].our_num == ln_num) {
                    found = l;
                    break;
                }
            }
            if (found == lngroups.len) {
                CrcLnGroup *gr = vec_push_zero(&lngroups);
                gr->our_sym = sym_name;
                gr->our_num = ln_num;
                gr->solved_num = ln_num;
                gr->target_va = reloc_target_vas ? reloc_target_vas[ri] : 0;
            }
            vec_push(&lngroups.data[found].reloc_idxs, ri);
        }
    }

    if (!lgroups.len && !lngroups.len) {
        vec_free(&lgroups);
        vec_free(&lngroups);
        return false;
    }

    if (lgroups.len > 1) qsort(lgroups.data, lgroups.len, sizeof *lgroups.data, cmp_local_group);
    if (lngroups.len > 1) qsort(lngroups.data, lngroups.len, sizeof *lngroups.data, cmp_ln_group);

    out->had_vars = true;
    out->locals = lgroups.data;
    out->nlocals = lgroups.len;
    out->lns = lngroups.data;
    out->nlns = lngroups.len;

    size_t ng = out->nlocals;
    size_t nln = out->nlns;

    /* 2. Build the collapsed GF(2) CRC plan. */
    u8 *reloc_kind = xcalloc(sec->nrelocs, 1);
    u32 *reloc_group = xcalloc(sec->nrelocs, sizeof *reloc_group);
    for (size_t g = 0; g < ng; g++) {
        for (size_t k = 0; k < out->locals[g].reloc_idxs.len; k++) {
            u32 ri = out->locals[g].reloc_idxs.data[k];
            reloc_kind[ri] = PV_LOCAL;
            reloc_group[ri] = (u32)g;
        }
    }
    for (size_t l = 0; l < nln; l++) {
        for (size_t k = 0; k < out->lns[l].reloc_idxs.len; k++) {
            u32 ri = out->lns[l].reloc_idxs.data[k];
            reloc_kind[ri] = PV_LN;
            reloc_group[ri] = (u32)l;
        }
    }

    SolveCtx sc;
    memset(&sc, 0, sizeof sc);
    plan_build(&sc.plan, obj, secno, base_names, reloc_kind, reloc_group);
    free(reloc_kind);
    free(reloc_group);

    sc.want_crc = want_crc;
    sc.locals = out->locals;
    sc.nlocals = ng;
    sc.lns = out->lns;
    sc.nlns = nln;
    sc.local_cache = xcalloc(ng ? ng : 1, sizeof *sc.local_cache);
    sc.local_base_name = xcalloc(ng ? ng : 1, sizeof *sc.local_base_name);
    for (size_t g = 0; g < ng; g++) {
        sc.local_cache[g] = xcalloc(SCOPE_CACHE_MAX + 1, sizeof *sc.local_cache[g]);
        sc.local_base_name[g] =
            out->locals[g].has_target_guard ? out->locals[g].target_global : out->locals[g].local_name;
    }
    sc.cur_local = xcalloc(ng ? ng : 1, sizeof *sc.cur_local);
    sc.cur_ln = xcalloc(nln ? nln : 1, sizeof *sc.cur_ln);

    u32 *scopes = xcalloc(ng ? ng : 1, sizeof *scopes);
    u32 *lnums = xcalloc(nln ? nln : 1, sizeof *lnums);
    bool solved = false;
    bool ok_init = set_all_default_locals(&sc, scopes) && set_all_default_lns(&sc, lnums);

    /* Stage 0: Guard name substitution alone ($S1 -> $S4 with same scopes and $LN). */
    if (ok_init && ng > 0) {
        bool any_guard_diff = false;
        for (size_t g = 0; g < ng; g++) {
            if (out->locals[g].has_target_guard && out->locals[g].target_guard_num != out->locals[g].our_guard_num) {
                any_guard_diff = true;
            }
        }
        if (any_guard_diff) solved = eval_current(&sc);
    }

    /* Stage 0b: Unknown $S<n> guard number in [1..64] when globals.tsv didn't provide it. */
    if (ok_init && !solved && ng > 0) {
        for (size_t g = 0; !solved && g < ng; g++) {
            if (!out->locals[g].is_guard || out->locals[g].has_target_guard) continue;
            const SymStr *saved = sc.cur_local[g];
            for (u32 gn = 1; !solved && gn <= 64; gn++) {
                if (gn == out->locals[g].our_guard_num) continue;
                char gbuf[16];
                snprintf(gbuf, sizeof gbuf, "$S%u", gn);
                char *cand = rebuild_local_static_sym(out->locals[g].our_sym, gbuf, out->locals[g].our_scope);
                if (!cand) continue;
                SymStr ss = {cand, strlen(cand)};
                sc.cur_local[g] = &ss;
                if (eval_current(&sc)) {
                    solved = true;
                    out->locals[g].solved_guard_num = gn;
                    out->locals[g].solved_sym = cand;
                    cand = NULL;
                }
                free(cand);
            }
            if (!solved) sc.cur_local[g] = saved;
        }
    }

    int d_ord[160];

    /* Stage 1: Pure $LN shifts (scopes unchanged). */
    if (ok_init && !solved && nln > 0) {
        /* 1a: Uniform $LN base shift in [-64..+64]. */
        size_t nd = build_delta_order(-64, 64, false, d_ord);
        for (size_t di = 0; !solved && di < nd; di++) {
            if (apply_ln_uniform(&sc, d_ord[di], lnums) && eval_current(&sc)) solved = true;
        }
        /* 1b: Single split-point $LN shift (lo unchanged, hi shifted in [-32..+32]). */
        if (!solved && nln >= 2) {
            nd = build_delta_order(-32, 32, false, d_ord);
            for (size_t di = 0; !solved && di < nd; di++) {
                for (size_t t = 1; !solved && t < nln; t++) {
                    if (apply_ln_split(&sc, t, 0, d_ord[di], lnums) && eval_current(&sc)) solved = true;
                }
            }
        }
        /* 1c: Two-region $LN shift (lo in [-16..+16], hi in [-16..+16]). */
        if (!solved && nln >= 2) {
            nd = build_delta_order(-16, 16, true, d_ord);
            for (size_t i_lo = 0; !solved && i_lo < nd; i_lo++) {
                if (d_ord[i_lo] == 0) continue;
                for (size_t i_hi = 0; !solved && i_hi < nd; i_hi++) {
                    if (d_ord[i_hi] == d_ord[i_lo]) continue;
                    for (size_t t = 1; !solved && t < nln; t++) {
                        if (apply_ln_split(&sc, t, d_ord[i_lo], d_ord[i_hi], lnums) && eval_current(&sc)) {
                            solved = true;
                        }
                    }
                }
            }
        }
        /* 1d: Single $LN label shifted in [-32..+32]. */
        if (!solved && nln >= 2) {
            set_all_default_lns(&sc, lnums);
            nd = build_delta_order(-32, 32, false, d_ord);
            for (size_t t = 0; !solved && t < nln; t++) {
                u32 orig = out->lns[t].our_num;
                const SymStr *saved = sc.cur_ln[t];
                for (size_t di = 0; !solved && di < nd; di++) {
                    int v = (int)orig + d_ord[di];
                    if (v < 1 || v > LN_CACHE_MAX) continue;
                    lnums[t] = (u32)v;
                    sc.cur_ln[t] = get_ln_sym(&sc, (u32)v);
                    if (eval_current(&sc)) solved = true;
                }
                if (!solved) {
                    lnums[t] = orig;
                    sc.cur_ln[t] = saved;
                }
            }
        }
        if (!solved) set_all_default_lns(&sc, lnums);
    }

    /* Stage 2: Pure local-static scope shifts ($LN unchanged). */
    if (ok_init && !solved && ng > 0) {
        /* 2a: Single-point scope shift (g >= p shifted by d in [-32..+64]). */
        size_t nd = build_delta_order(-32, 64, false, d_ord);
        for (size_t di = 0; !solved && di < nd; di++) {
            for (size_t p = 0; !solved && p < ng; p++) {
                if (apply_local_shift(&sc, p, d_ord[di], scopes) && eval_current(&sc)) solved = true;
            }
        }
        /* 2b: Single local static scope in [1..512]. */
        if (!solved) {
            set_all_default_locals(&sc, scopes);
            for (size_t p = 0; !solved && p < ng; p++) {
                u32 orig = out->locals[p].our_scope;
                const SymStr *saved = sc.cur_local[p];
                for (u32 dist = 1; !solved && dist <= 512; dist++) {
                    u32 tries[2] = {orig + dist, orig > dist ? orig - dist : 0};
                    for (int k = 0; !solved && k < 2; k++) {
                        if (!tries[k] || tries[k] > 512) continue;
                        const SymStr *ss = get_local_sym(&sc, p, tries[k]);
                        if (!ss) continue;
                        scopes[p] = tries[k];
                        sc.cur_local[p] = ss;
                        if (eval_current(&sc)) solved = true;
                    }
                }
                if (!solved) {
                    scopes[p] = orig;
                    sc.cur_local[p] = saved;
                }
            }
        }
        /* 2c: Two-point scope shift (g >= p1 gets +d1, g >= p2 gets +d1+d2). */
        if (!solved && ng >= 2) {
            int d1_ord[96], d2_ord[96];
            size_t n1 = build_delta_order(-16, 48, true, d1_ord);
            size_t n2 = build_delta_order(-16, 48, false, d2_ord);
            for (size_t p1 = 0; !solved && p1 < ng; p1++) {
                for (size_t p2 = p1 + 1; !solved && p2 < ng; p2++) {
                    for (size_t i1 = 0; !solved && i1 < n1; i1++) {
                        if (d1_ord[i1] == 0) continue;
                        for (size_t i2 = 0; !solved && i2 < n2; i2++) {
                            if (apply_local_two_point(&sc, p1, d1_ord[i1], p2, d2_ord[i2], scopes) &&
                                eval_current(&sc)) {
                                solved = true;
                            }
                        }
                    }
                }
            }
        }
        /* 2d: Three local statics: independent per-gap steps in [-12..+24]. */
        if (!solved && ng == 3) {
            int s_ord[48];
            size_t ns = build_delta_order(-12, 24, true, s_ord);
            for (size_t i0 = 0; !solved && i0 < ns; i0++) {
                for (size_t i1 = 0; !solved && i1 < ns; i1++) {
                    for (size_t i2 = 0; !solved && i2 < ns; i2++) {
                        int st[3] = {s_ord[i0], s_ord[i1], s_ord[i2]};
                        if (apply_local_steps(&sc, st, scopes) && eval_current(&sc)) solved = true;
                    }
                }
            }
        }
        /* 2e: Four local statics: independent per-gap steps in [-4..+8], then [-6..+12]. */
        if (!solved && ng == 4) {
            static const int W[2][2] = {{-4, 8}, {-6, 12}};
            for (int pass = 0; !solved && pass < 2; pass++) {
                int s_ord[32];
                size_t ns = build_delta_order(W[pass][0], W[pass][1], true, s_ord);
                for (size_t i0 = 0; !solved && i0 < ns; i0++) {
                    for (size_t i1 = 0; !solved && i1 < ns; i1++) {
                        for (size_t i2 = 0; !solved && i2 < ns; i2++) {
                            for (size_t i3 = 0; !solved && i3 < ns; i3++) {
                                if (pass == 1 && s_ord[i0] >= -4 && s_ord[i0] <= 8 && s_ord[i1] >= -4 &&
                                    s_ord[i1] <= 8 && s_ord[i2] >= -4 && s_ord[i2] <= 8 && s_ord[i3] >= -4 &&
                                    s_ord[i3] <= 8) {
                                    continue;
                                }
                                int st[4] = {s_ord[i0], s_ord[i1], s_ord[i2], s_ord[i3]};
                                if (apply_local_steps(&sc, st, scopes) && eval_current(&sc)) solved = true;
                            }
                        }
                    }
                }
            }
        }
        /* 2f: Five local statics: independent per-gap steps in [-2..+6]. */
        if (!solved && ng == 5) {
            int s_ord[16];
            size_t ns = build_delta_order(-2, 6, true, s_ord);
            for (size_t i0 = 0; !solved && i0 < ns; i0++) {
                for (size_t i1 = 0; !solved && i1 < ns; i1++) {
                    for (size_t i2 = 0; !solved && i2 < ns; i2++) {
                        for (size_t i3 = 0; !solved && i3 < ns; i3++) {
                            for (size_t i4 = 0; !solved && i4 < ns; i4++) {
                                int st[5] = {s_ord[i0], s_ord[i1], s_ord[i2], s_ord[i3], s_ord[i4]};
                                if (apply_local_steps(&sc, st, scopes) && eval_current(&sc)) solved = true;
                            }
                        }
                    }
                }
            }
        }
        if (!solved) set_all_default_locals(&sc, scopes);
    }

    /* Stage 3: Joint local-static scope shifts + $LN shifts. */
    if (ok_init && !solved && ng > 0 && nln > 0) {
        int ln_ord[80], sc_ord[112];
        /* 3a: Single-point scope shift + uniform $LN base shift. */
        size_t n_ln = build_delta_order(-32, 32, false, ln_ord);
        size_t n_sc = build_delta_order(-24, 48, false, sc_ord);
        for (size_t il = 0; !solved && il < n_ln; il++) {
            if (!apply_ln_uniform(&sc, ln_ord[il], lnums)) continue;
            for (size_t is = 0; !solved && is < n_sc; is++) {
                for (size_t p = 0; !solved && p < ng; p++) {
                    if (apply_local_shift(&sc, p, sc_ord[is], scopes) && eval_current(&sc)) solved = true;
                }
            }
        }
        /* 3b: Single local static scope + uniform $LN base shift (when ng >= 2). */
        if (!solved && ng >= 2) {
            set_all_default_locals(&sc, scopes);
            size_t n_sc2 = build_delta_order(-32, 64, false, sc_ord);
            for (size_t il = 0; !solved && il < n_ln; il++) {
                if (!apply_ln_uniform(&sc, ln_ord[il], lnums)) continue;
                for (size_t p = 0; !solved && p < ng; p++) {
                    u32 orig = out->locals[p].our_scope;
                    const SymStr *saved = sc.cur_local[p];
                    for (size_t is = 0; !solved && is < n_sc2; is++) {
                        int v = (int)orig + sc_ord[is];
                        if (v < 1 || v > SCOPE_CACHE_MAX) continue;
                        const SymStr *ss = get_local_sym(&sc, p, (u32)v);
                        if (!ss) continue;
                        scopes[p] = (u32)v;
                        sc.cur_local[p] = ss;
                        if (eval_current(&sc)) solved = true;
                    }
                    if (!solved) {
                        scopes[p] = orig;
                        sc.cur_local[p] = saved;
                    }
                }
            }
        }
        /* 3c: Single-point scope shift + single split-point $LN shift. */
        if (!solved && nln >= 2) {
            size_t n_hi = build_delta_order(-16, 16, false, ln_ord);
            size_t n_sc3 = build_delta_order(-16, 32, false, sc_ord);
            for (size_t t = 1; !solved && t < nln; t++) {
                for (size_t ih = 0; !solved && ih < n_hi; ih++) {
                    if (!apply_ln_split(&sc, t, 0, ln_ord[ih], lnums)) continue;
                    for (size_t is = 0; !solved && is < n_sc3; is++) {
                        for (size_t p = 0; !solved && p < ng; p++) {
                            if (apply_local_shift(&sc, p, sc_ord[is], scopes) && eval_current(&sc)) solved = true;
                        }
                    }
                }
            }
            /* When ng == 1, also search two-region $LN (d_lo in [-8..+8], d_hi in [-16..+16]). */
            if (!solved && ng == 1) {
                int lo_ord[24];
                size_t n_lo = build_delta_order(-8, 8, false, lo_ord);
                for (size_t t = 1; !solved && t < nln; t++) {
                    for (size_t ilo = 0; !solved && ilo < n_lo; ilo++) {
                        for (size_t ih = 0; !solved && ih < n_hi; ih++) {
                            if (ln_ord[ih] == lo_ord[ilo]) continue;
                            if (!apply_ln_split(&sc, t, lo_ord[ilo], ln_ord[ih], lnums)) continue;
                            for (size_t is = 0; !solved && is < n_sc3; is++) {
                                if (apply_local_shift(&sc, 0, sc_ord[is], scopes) && eval_current(&sc)) solved = true;
                            }
                        }
                    }
                }
            }
        }
        /* 3d: Two-point scope shift + uniform $LN base shift. */
        if (!solved && ng >= 2 && ng <= 6) {
            int ln2[40], s1[48], s2[48];
            int lim_lo = ng == 2 ? -12 : -8;
            int lim_hi = ng == 2 ? 24 : 16;
            size_t n_l = build_delta_order(-16, 16, false, ln2);
            size_t n1 = build_delta_order(lim_lo, lim_hi, false, s1);
            size_t n2 = build_delta_order(lim_lo, lim_hi, false, s2);
            for (size_t il = 0; !solved && il < n_l; il++) {
                if (!apply_ln_uniform(&sc, ln2[il], lnums)) continue;
                for (size_t p1 = 0; !solved && p1 < ng; p1++) {
                    for (size_t p2 = p1 + 1; !solved && p2 < ng; p2++) {
                        for (size_t i1 = 0; !solved && i1 < n1; i1++) {
                            for (size_t i2 = 0; !solved && i2 < n2; i2++) {
                                if (apply_local_two_point(&sc, p1, s1[i1], p2, s2[i2], scopes) && eval_current(&sc)) {
                                    solved = true;
                                }
                            }
                        }
                    }
                }
            }
        }
        /* 3e: Three local statics + uniform $LN base shift. */
        if (!solved && ng == 3) {
            int ln3[24], st_ord[24];
            size_t n_l = build_delta_order(-8, 8, false, ln3);
            size_t ns = build_delta_order(-6, 12, true, st_ord);
            for (size_t il = 0; !solved && il < n_l; il++) {
                if (!apply_ln_uniform(&sc, ln3[il], lnums)) continue;
                for (size_t i0 = 0; !solved && i0 < ns; i0++) {
                    for (size_t i1 = 0; !solved && i1 < ns; i1++) {
                        for (size_t i2 = 0; !solved && i2 < ns; i2++) {
                            int st[3] = {st_ord[i0], st_ord[i1], st_ord[i2]};
                            if (apply_local_steps(&sc, st, scopes) && eval_current(&sc)) solved = true;
                        }
                    }
                }
            }
        }
        /* 3f: Four local statics + uniform $LN base shift. */
        if (!solved && ng == 4) {
            int ln4[16], st_ord[16];
            size_t n_l = build_delta_order(-6, 6, false, ln4);
            size_t ns = build_delta_order(-3, 6, true, st_ord);
            for (size_t il = 0; !solved && il < n_l; il++) {
                if (!apply_ln_uniform(&sc, ln4[il], lnums)) continue;
                for (size_t i0 = 0; !solved && i0 < ns; i0++) {
                    for (size_t i1 = 0; !solved && i1 < ns; i1++) {
                        for (size_t i2 = 0; !solved && i2 < ns; i2++) {
                            for (size_t i3 = 0; !solved && i3 < ns; i3++) {
                                int st[4] = {st_ord[i0], st_ord[i1], st_ord[i2], st_ord[i3]};
                                if (apply_local_steps(&sc, st, scopes) && eval_current(&sc)) solved = true;
                            }
                        }
                    }
                }
            }
        }
    }

    out->evals = sc.evals;

    if (solved) {
        /* Double-check the winning assignment directly with contrib_reloc_crc. */
        char **verify = xmalloc((sec->nrelocs ? sec->nrelocs : 1) * sizeof *verify);
        for (u16 i = 0; i < sec->nrelocs; i++) verify[i] = (char *)(base_names ? base_names[i] : NULL);

        for (size_t g = 0; g < ng; g++) {
            CrcLocalGroup *gr = &out->locals[g];
            gr->solved_scope = scopes[g];
            if (!gr->solved_sym) {
                const char *ln = sc.local_base_name[g];
                if (gr->solved_scope != gr->our_scope || strcmp(ln, gr->local_name) != 0) {
                    gr->solved_sym = rebuild_local_static_sym(gr->our_sym, ln, gr->solved_scope);
                }
            }
            if (gr->solved_sym) {
                for (size_t k = 0; k < gr->reloc_idxs.len; k++) verify[gr->reloc_idxs.data[k]] = gr->solved_sym;
            }
        }
        for (size_t l = 0; l < nln; l++) {
            CrcLnGroup *gr = &out->lns[l];
            gr->solved_num = lnums[l];
            if (gr->solved_num != gr->our_num) {
                gr->solved_sym = xprintf("$LN%u", gr->solved_num);
                for (size_t k = 0; k < gr->reloc_idxs.len; k++) verify[gr->reloc_idxs.data[k]] = gr->solved_sym;
            }
        }

        u32 check_crc = contrib_reloc_crc(obj, secno, (const char *const *)verify);
        free(verify);
        if (check_crc == want_crc) {
            out->solved = true;
            /* Classify the $LN delta pattern for concise reporting. */
            if (nln > 0) {
                i32 d0 = (i32)out->lns[0].solved_num - (i32)out->lns[0].our_num;
                bool all_same = true;
                for (size_t l = 1; l < nln; l++) {
                    if ((i32)out->lns[l].solved_num - (i32)out->lns[l].our_num != d0) {
                        all_same = false;
                        break;
                    }
                }
                if (all_same && d0 != 0) {
                    out->ln_uniform = true;
                    out->ln_base_delta = d0;
                } else if (!all_same) {
                    /* Check for a single split point where delta changes once. */
                    size_t nchanges = 0, split_idx = 0;
                    for (size_t l = 1; l < nln; l++) {
                        i32 dp = (i32)out->lns[l - 1].solved_num - (i32)out->lns[l - 1].our_num;
                        i32 dc = (i32)out->lns[l].solved_num - (i32)out->lns[l].our_num;
                        if (dc != dp) {
                            nchanges++;
                            split_idx = l;
                        }
                    }
                    if (nchanges == 1) {
                        out->ln_split = true;
                        out->ln_split_num = out->lns[split_idx].our_num;
                        out->ln_lo_delta = (i32)out->lns[0].solved_num - (i32)out->lns[0].our_num;
                        out->ln_hi_delta = (i32)out->lns[split_idx].solved_num - (i32)out->lns[split_idx].our_num;
                    }
                }
            }
        } else {
            /* Should never happen; clear solved strings on mismatch. */
            for (size_t g = 0; g < ng; g++) {
                free(out->locals[g].solved_sym);
                out->locals[g].solved_sym = NULL;
            }
            for (size_t l = 0; l < nln; l++) {
                free(out->lns[l].solved_sym);
                out->lns[l].solved_sym = NULL;
            }
        }
    }

    for (size_t g = 0; g < ng; g++) {
        for (size_t s = 0; s <= SCOPE_CACHE_MAX; s++) free(sc.local_cache[g][s].s);
        free(sc.local_cache[g]);
    }
    free(sc.local_cache);
    free(sc.local_base_name);
    for (size_t l = 0; l <= LN_CACHE_MAX; l++) free(sc.ln_cache[l].s);
    free(sc.cur_local);
    free(sc.cur_ln);
    free(scopes);
    free(lnums);
    plan_free(&sc.plan);
    return out->solved;
}

void crc_solve_free(CrcSolveResult *r) {
    if (!r) return;
    for (size_t g = 0; g < r->nlocals; g++) {
        free(r->locals[g].local_name);
        free(r->locals[g].target_global);
        free(r->locals[g].solved_sym);
        vec_free(&r->locals[g].reloc_idxs);
    }
    free(r->locals);
    for (size_t l = 0; l < r->nlns; l++) {
        free(r->lns[l].solved_sym);
        vec_free(&r->lns[l].reloc_idxs);
    }
    free(r->lns);
    memset(r, 0, sizeof *r);
}
