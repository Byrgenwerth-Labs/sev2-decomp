/* --temp-offset: measures the VC9 -ZI $T counter offset (mod 1024) for temporary-layout DIFF functions (docs/match.md).
 *
 * Under VC9 -Od -ZI, compiler temporaries are named $T<id> from a single monotonic front-end symbol counter that
 * persists through the PCH, and the back end places them in a 1024-bucket hash table keyed by (id & 1023), laying
 * out slots from bucket 1023 down to bucket 0 (earlier id first on collision). A unit's temporary layout therefore
 * depends only on the counter offset mod 1024.
 *
 * This command:
 *   1. Compiles the unit once in a scratch directory with -FAs to read each function's $T<id> list.
 *   2. Analytically computes the exact set of offsets Delta in [0, 1023] that reproduce each temp-layout DIFF
 *      function's target slot order (and preserve already-MATCHing functions' slot orders).
 *   3. Verifies candidate offset(s) by compiling a scratch copy of the unit with throwaway declarations prepended
 *      after the PCH (and #line 1 restored) and running compare_unit_as.
 *
 * Measurement only: nothing generated ever enters src/ or build/obj/. */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <capstone/x86.h>

#include "match.h"
#include "sev2/fs.h"

enum { BUCKETS = 1024 };

/* ---- 1024-bit offset set (Delta mod 1024) ---------------------------------------------------------------------- */

typedef struct {
    u64 w[BUCKETS / 64];
} DeltaSet;

static void dset_clear(DeltaSet *s) { memset(s, 0, sizeof *s); }

static void dset_all(DeltaSet *s) { memset(s, 0xFF, sizeof *s); }

static void dset_set(DeltaSet *s, u32 d) { s->w[(d & 1023u) >> 6] |= 1ull << (d & 63u); }

static bool dset_has(const DeltaSet *s, u32 d) { return (s->w[(d & 1023u) >> 6] & (1ull << (d & 63u))) != 0; }

static void dset_and(DeltaSet *dst, const DeltaSet *src) {
    for (size_t i = 0; i < COUNTOF(dst->w); i++) dst->w[i] &= src->w[i];
}

static u32 dset_count(const DeltaSet *s) {
    u32 n = 0;
    for (u32 d = 0; d < BUCKETS; d++) n += dset_has(s, d);
    return n;
}

static char *dset_format(const DeltaSet *s) {
    StrBuf sb = {0};
    bool any = false;
    for (u32 d = 0; d < BUCKETS;) {
        if (!dset_has(s, d)) {
            d++;
            continue;
        }
        u32 lo = d;
        while (d + 1 < BUCKETS && dset_has(s, d + 1)) d++;
        u32 hi = d;
        if (lo == hi) {
            sb_printf(&sb, "%s+%u", any ? ", " : "", lo);
        } else {
            sb_printf(&sb, "%s+%u..+%u", any ? ", " : "", lo, hi);
        }
        any = true;
        d++;
    }
    if (!any) sb_puts(&sb, "none");
    return sb_detach(&sb);
}

/* Picks the midpoint of the widest contiguous non-zero run in s (0 only if 0 is the sole element). */
static u32 dset_pick_rep(const DeltaSet *s) {
    u32 best_lo = 0, best_len = 0;
    for (u32 d = 1; d < BUCKETS;) {
        if (!dset_has(s, d)) {
            d++;
            continue;
        }
        u32 lo = d;
        while (d + 1 < BUCKETS && dset_has(s, d + 1)) d++;
        u32 len = d - lo + 1;
        if (len > best_len) {
            best_lo = lo;
            best_len = len;
        }
        d++;
    }
    if (best_len) return best_lo + best_len / 2;
    return 0;
}

/* ---- VC9 -FAs listing parser ($T<id> = <off> ; size = <sz>) ---------------------------------------------------- */

typedef struct {
    u32 id;
    i32 off;
    u32 size;
} AsmTemp;

typedef struct {
    char *sym;
    AsmTemp *temps;
    size_t ntemps;
} AsmFunc;

typedef struct {
    VEC(AsmFunc) funcs;
    StrMap by_sym; /* sym -> index into funcs */
} AsmListing;

static void asm_listing_free(AsmListing *al) {
    for (size_t i = 0; i < al->funcs.len; i++) {
        free(al->funcs.data[i].sym);
        free(al->funcs.data[i].temps);
    }
    vec_free(&al->funcs);
    smap_free(&al->by_sym);
}

static bool parse_asm_temp_line(const char *line, AsmTemp *out) {
    if (line[0] != '$' || line[1] != 'T' || !isdigit((unsigned char)line[2])) return false;
    const char *p = line + 2;
    u32 id = 0;
    while (isdigit((unsigned char)*p)) {
        id = id * 10 + (u32)(*p - '0');
        p++;
    }
    while (*p == ' ' || *p == '\t') p++;
    if (*p != '=') return false;
    p++;
    while (*p == ' ' || *p == '\t') p++;
    bool neg = false;
    if (*p == '-') {
        neg = true;
        p++;
    }
    if (!isdigit((unsigned char)*p)) return false;
    i64 val = 0;
    while (isdigit((unsigned char)*p)) {
        val = val * 10 + (*p - '0');
        p++;
    }
    if (neg) val = -val;
    u32 sz = 1;
    const char *szp = strstr(p, "size = ");
    if (szp) {
        szp += 7;
        u32 v = 0;
        while (isdigit((unsigned char)*szp)) {
            v = v * 10 + (u32)(*szp - '0');
            szp++;
        }
        if (v > 0) sz = v;
    }
    out->id = id;
    out->off = (i32)val;
    out->size = sz;
    return true;
}

static bool parse_asm_listing(const char *path, AsmListing *out) {
    memset(out, 0, sizeof *out);
    u8 *data = NULL;
    size_t size = 0;
    if (!fs_read(path, &data, &size)) return false;
    VEC(AsmTemp) cur = {0};
    const char *p = (const char *)data, *end = p + size;
    while (p < end) {
        const char *nl = memchr(p, '\n', (size_t)(end - p));
        const char *le = nl ? nl : end;
        if (le > p && le[-1] == '\r') le--;
        size_t len = (size_t)(le - p);
        if (len > 0 && p[0] != ';') {
            char *line = xstrndup(p, len);
            AsmTemp t;
            if (parse_asm_temp_line(line, &t)) {
                vec_push(&cur, t);
            } else if (line[0] != ' ' && line[0] != '\t') {
                const char *sp = line;
                while (*sp && *sp != ' ' && *sp != '\t') sp++;
                const char *tok2 = sp;
                while (*tok2 == ' ' || *tok2 == '\t') tok2++;
                if (str_prefix(tok2, "PROC") && (tok2[4] == 0 || tok2[4] == ' ' || tok2[4] == '\t' || tok2[4] == ';')) {
                    char *sym = xstrndup(line, (size_t)(sp - line));
                    AsmFunc *af = vec_push_zero(&out->funcs);
                    af->sym = sym;
                    if (cur.len) {
                        af->temps = xmalloc(cur.len * sizeof *af->temps);
                        memcpy(af->temps, cur.data, cur.len * sizeof *af->temps);
                        af->ntemps = cur.len;
                    }
                    smap_set(&out->by_sym, sym, out->funcs.len - 1);
                    cur.len = 0;
                } else if (str_prefix(tok2, "SEGMENT") || str_prefix(tok2, "ENDS")) {
                    cur.len = 0;
                }
            }
            free(line);
        }
        p = nl ? nl + 1 : end;
    }
    vec_free(&cur);
    free(data);
    return true;
}

static const AsmFunc *asm_find(const AsmListing *al, const char *sym) {
    if (!sym) return NULL;
    const u64 *idx = smap_get(&al->by_sym, sym);
    return idx ? &al->funcs.data[*idx] : NULL;
}

/* ---- analytical DeltaSet from $T IDs and target offsets -------------------------------------------------------- */

typedef struct {
    u32 id;
    i32 target_off;
} KnownTemp;

static int cmp_known_desc(const void *a, const void *b) {
    const KnownTemp *x = a, *y = b;
    if (x->target_off != y->target_off) return x->target_off > y->target_off ? -1 : 1;
    return x->id < y->id ? -1 : x->id > y->id ? 1 : 0;
}

typedef VEC(i32) I32Vec;

/* Collects unchanged [ebp-disp] offsets referenced by identical instructions (so unmoved temps constrain Delta too). */
static void collect_unchanged_ebp(Ctx *c, const Coff *obj, const FuncResult *f, const u8 *ours, const u8 *theirs,
                                  const u8 *mask, u32 len, I32Vec *out) {
    u32 ocode = func_code_length_ours(obj, f);
    if (ocode > len) ocode = len;
    for (u32 off = 0; off < ocode;) {
        X86Insn io;
        if (!dis_one_x86(c->dis, ours + off, ocode - off, f->va + off, &io)) break;
        bool diff = false;
        for (u8 b = 0; b < io.size; b++) {
            if ((!mask || !mask[off + b]) && ours[off + b] != theirs[off + b]) {
                diff = true;
                break;
            }
        }
        if (!diff && !(io.id == X86_INS_LEA && io.op_count == 2 && io.ops[0].kind == X86OP_REG &&
                       io.ops[0].reg == X86_REG_EDI)) {
            for (u8 k = 0; k < io.op_count; k++) {
                if (io.ops[k].kind == X86OP_MEM && io.ops[k].base == X86_REG_EBP && io.ops[k].disp < 0 &&
                    io.ops[k].disp >= (i64)INT32_MIN) {
                    i32 d = (i32)io.ops[k].disp;
                    bool seen = false;
                    for (size_t i = 0; i < out->len; i++) {
                        if (out->data[i] == d) {
                            seen = true;
                            break;
                        }
                    }
                    if (!seen) vec_push(out, d);
                }
            }
        }
        off += io.size;
    }
}

/* Valid Delta values in [0, 1023] for a function whose known temporaries must lay out in `known` order. */
static void solve_deltas_from_known(KnownTemp *known, size_t nknown, DeltaSet *out) {
    if (nknown < 2) {
        dset_all(out);
        return;
    }
    qsort(known, nknown, sizeof *known, cmp_known_desc);
    dset_clear(out);
    for (u32 d = 0; d < BUCKETS; d++) {
        bool ok = true;
        for (size_t i = 0; i + 1 < nknown; i++) {
            if (known[i].target_off == known[i + 1].target_off) continue;
            u32 ba = (known[i].id + d) & 1023u;
            u32 bb = (known[i + 1].id + d) & 1023u;
            if (ba < bb || (ba == bb && known[i].id > known[i + 1].id)) {
                ok = false;
                break;
            }
        }
        if (ok) dset_set(out, d);
    }
}

void temp_offset_solve_deltas(const u32 *ids, const i32 *target_offs, size_t n, u64 out_mask[16]) {
    DeltaSet ds;
    if (n < 2) {
        dset_all(&ds);
    } else {
        KnownTemp *known = xmalloc(n * sizeof *known);
        for (size_t i = 0; i < n; i++) known[i] = (KnownTemp){ids[i], target_offs[i]};
        solve_deltas_from_known(known, n, &ds);
        free(known);
    }
    memcpy(out_mask, ds.w, sizeof ds.w);
}

static bool compute_diff_func_deltas(Ctx *c, const Coff *obj, const FuncResult *f, const AsmFunc *af, DeltaSet *out) {
    dset_clear(out);
    if (!af || af->ntemps < 2) return false;
    const CoffSection *sec = &obj->sections[f->section - 1];
    const u8 *ours = sec->data + f->sec_offset;
    const u8 *theirs = pe_va_ptr(&c->pe, f->va, f->length);
    if (!ours || !theirs) return false;
    u8 *mask = xcalloc(f->length ? f->length : 1, 1);
    for (size_t i = 0; i < f->nrelocs; i++) {
        for (u32 b = 0; b < 4 && f->relocs[i].offset + b < f->length; b++) mask[f->relocs[i].offset + b] = 1;
    }
    TempSlotMap *maps = NULL;
    size_t nmaps = 0;
    bool ok = check_temp_layout_diff(c, obj, f, ours, theirs, mask, f->length, NULL, NULL, &maps, &nmaps);
    I32Vec unchanged = {0};
    if (ok) collect_unchanged_ebp(c, obj, f, ours, theirs, mask, f->length, &unchanged);
    free(mask);
    if (!ok) {
        free(maps);
        vec_free(&unchanged);
        return false;
    }
    VEC(KnownTemp) known = {0};
    for (size_t i = 0; i < af->ntemps; i++) {
        const AsmTemp *t = &af->temps[i];
        if (t->off >= 0) continue;
        bool found = false;
        i32 toff = 0;
        for (size_t m = 0; m < nmaps; m++) {
            if (maps[m].base != X86_REG_EBP && maps[m].base != X86_REG_EBX) continue;
            if (maps[m].ours_disp >= t->off && maps[m].ours_disp < t->off + (i32)t->size) {
                toff = maps[m].target_disp - (maps[m].ours_disp - t->off);
                found = true;
                break;
            }
        }
        if (!found) {
            for (size_t u = 0; u < unchanged.len; u++) {
                if (unchanged.data[u] >= t->off && unchanged.data[u] < t->off + (i32)t->size) {
                    toff = t->off;
                    found = true;
                    break;
                }
            }
        }
        if (found) {
            KnownTemp kt = {t->id, toff};
            vec_push(&known, kt);
        }
    }
    solve_deltas_from_known(known.data, known.len, out);
    vec_free(&known);
    vec_free(&unchanged);
    free(maps);
    return true;
}

static void compute_match_func_deltas(const AsmFunc *af, DeltaSet *out) {
    if (!af || af->ntemps < 2) {
        dset_all(out);
        return;
    }
    VEC(KnownTemp) known = {0};
    for (size_t i = 0; i < af->ntemps; i++) {
        if (af->temps[i].off < 0) {
            KnownTemp kt = {af->temps[i].id, af->temps[i].off};
            vec_push(&known, kt);
        }
    }
    solve_deltas_from_known(known.data, known.len, out);
    vec_free(&known);
}

/* ---- scratch padded source writer and verifier ----------------------------------------------------------------- */

static void append_c_escaped(StrBuf *sb, const char *s) {
    for (; *s; s++) {
        if (*s == '\\' || *s == '"') sb_putc(sb, '\\');
        sb_putc(sb, *s);
    }
}

/* Writes a scratch copy of `orig_path` into `dst_path` whose $T counter is advanced by exactly `delta` (1..1023)
 * using throwaway declarations right after the PCH, with `#line` restoring original line numbers and __FILE__.
 * Note: VC9's `#line` itself consumes 1 symbol ID, `struct X;` consumes 1, and `enum E { a_0..a_{k-1} };` consumes
 * k + 1. So total increment is exact: delta == 1 -> `#line` alone; delta == 2 -> `struct` + `#line`; delta >= 3 ->
 * `enum` with (delta - 2) enumerators + `#line`. */
static bool write_padded_source(const Unit *u, const char *dst_path, u32 delta, bool need_after_include,
                                const char *pch_header) {
    u8 *raw = NULL;
    size_t raw_size = 0;
    if (!fs_read(u->path, &raw, &raw_size)) return false;
    const char *src = (const char *)raw;
    size_t split_pos = 0;
    u32 resume_line = 1;
    if (need_after_include && pch_header && *pch_header) {
        const char *p = src, *end = src + raw_size;
        u32 line_no = 1;
        while (p < end) {
            const char *nl = memchr(p, '\n', (size_t)(end - p));
            const char *next = nl ? nl + 1 : end;
            char *line = xstrndup(p, (size_t)(next - p));
            const char *t = line;
            while (*t == ' ' || *t == '\t') t++;
            if (str_prefix(t, "#include")) {
                char *low = xstrdup(t);
                char *pl = xstrdup(pch_header);
                str_lower(low);
                str_lower(pl);
                bool hit = strstr(low, pl) != NULL;
                free(low);
                free(pl);
                if (hit) {
                    free(line);
                    split_pos = (size_t)(next - src);
                    resume_line = line_no + 1;
                    break;
                }
            }
            free(line);
            p = next;
            line_no++;
        }
    }
    StrBuf sb = {0};
    if (split_pos > 0) sb_append(&sb, src, split_pos);
    if (delta == 2) {
        sb_puts(&sb, "struct __sev2_tpad_0;\n");
    } else if (delta >= 3) {
        u32 nenum = delta - 2;
        sb_puts(&sb, "enum __sev2_tpad { ");
        for (u32 i = 0; i < nenum; i++) {
            sb_printf(&sb, "%s__sev2_tp_%u", i ? "," : "", i);
            if ((i & 15u) == 15u && i + 1 < nenum) sb_putc(&sb, '\n');
        }
        sb_puts(&sb, " };\n");
    }
    if (delta >= 1) {
        sb_printf(&sb, "#line %u \"", resume_line);
        append_c_escaped(&sb, u->path);
        sb_puts(&sb, "\"\n");
    }
    sb_append(&sb, src + split_pos, raw_size - split_pos);
    bool ok = fs_write_atomic(dst_path, sb_cstr(&sb), sb.len);
    sb_free(&sb);
    free(raw);
    return ok;
}

typedef struct {
    u32 delta;
    bool ok;
    UnitResult res;
} Trial;

typedef struct {
    Ctx *c;
    const Unit *u;
    const char *scratch;
    bool need_after_include;
    const char *pch_header;
    VEC(Trial) trials;
} TrialCache;

static void trial_cache_free(TrialCache *tc) {
    for (size_t i = 0; i < tc->trials.len; i++) unit_result_free(&tc->trials.data[i].res);
    vec_free(&tc->trials);
}

static const Trial *trial_run(TrialCache *tc, u32 delta) {
    delta &= 1023u;
    for (size_t i = 0; i < tc->trials.len; i++) {
        if (tc->trials.data[i].delta == delta) return &tc->trials.data[i];
    }
    Trial *tr = vec_push_zero(&tc->trials);
    tr->delta = delta;
    char *sub = xprintf("%s\\d%u", tc->scratch, delta);
    char *cpp = xprintf("%s\\pad_%u.cpp", sub, delta);
    char *obj_path = xprintf("%s\\pad_%u.obj", sub, delta);
    char *cerr = NULL;
    bool ok = fs_mkdirs(sub) && write_padded_source(tc->u, cpp, delta, tc->need_after_include, tc->pch_header) &&
              unit_compile_scratch(tc->c, tc->u, cpp, sub, obj_path, NULL, &cerr);
    if (ok) {
        Coff sobj;
        if (coff_load(&sobj, obj_path)) {
            /* With `#line 1 "<u->path>"`, VC9 -ZI keeps `__LINE__Var` hashed against the #line path (u->path). */
            compare_unit_as(tc->c, tc->u->mod, &sobj, tc->u->path, &tr->res);
            coff_free(&sobj);
            tr->ok = true;
        }
    } else if (cerr) {
        fprintf(stderr, "match: --temp-offset: scratch compile at +%u failed:\n%s", delta, cerr);
    }
    free(cerr);
    free(obj_path);
    free(cpp);
    free(sub);
    return tr;
}

static const FuncResult *find_func_va(const UnitResult *r, u32 va) {
    for (size_t i = 0; i < r->nfuncs; i++) {
        if (r->funcs[i].pdb && r->funcs[i].va == va) return &r->funcs[i];
    }
    return NULL;
}

/* ---- entry point ----------------------------------------------------------------------------------------------- */

typedef struct {
    const FuncResult *f;
    const AsmFunc *af;
    u32 id_min, id_max;
    bool ours_wraps;
    DeltaSet valid;
    bool verified;
    u32 verified_delta;
} DiffItem;

int run_temp_offset(Ctx *c, const Unit *u, const Coff *obj, const UnitResult *r) {
    VEC(DiffItem) items = {0};
    u32 orig_own_total = 0;
    for (size_t i = 0; i < r->nfuncs; i++) {
        const FuncResult *f = &r->funcs[i];
        if (f->shared || !f->pdb) continue;
        orig_own_total++;
        if (f->status == ST_DIFF && f->temp_layout) {
            DiffItem *it = vec_push_zero(&items);
            it->f = f;
        }
    }
    printf("%s  %s  mod %d\n", u->rel, u->mod->object, u->mod->mod);
    if (!items.len) {
        printf("no temporary-layout DIFF functions in %s\n", u->rel);
        vec_free(&items);
        return 0;
    }

    CmdLine line;
    cmdline_parse(&c->paths, u->mod->cmd, u->mod->cwd, u->mod->source, &line);
    bool has_fi = false;
    for (size_t i = 0; i < line.args.len; i++) {
        const char *a = line.args.data[i];
        if ((a[0] == '-' || a[0] == '/') && str_prefix(a + 1, "FI")) has_fi = true;
    }
    bool need_after_include = line.yu && !has_fi;

    char *scratch = unit_scratch_dir(c);
    unit_remove_tree(scratch);
    char *asm_dir = path_join(scratch, "fas");
    char *fas_obj = path_join(asm_dir, "unit.obj");
    char *fas_asm = path_join(asm_dir, "unit.asm");
    char *cerr = NULL;
    if (!fs_mkdirs(asm_dir) || !unit_compile_scratch(c, u, u->path, asm_dir, fas_obj, fas_asm, &cerr)) {
        if (cerr) fputs(cerr, stderr);
        fprintf(stderr, "match: --temp-offset: %s\n", err_msg());
        free(cerr);
        free(fas_asm);
        free(fas_obj);
        free(asm_dir);
        if (!c->keep) unit_remove_tree(scratch);
        free(scratch);
        cmdline_free(&line);
        vec_free(&items);
        return 2;
    }
    AsmListing al;
    if (!parse_asm_listing(fas_asm, &al)) {
        fprintf(stderr, "match: --temp-offset: %s\n", err_msg());
        free(fas_asm);
        free(fas_obj);
        free(asm_dir);
        if (!c->keep) unit_remove_tree(scratch);
        free(scratch);
        cmdline_free(&line);
        vec_free(&items);
        return 2;
    }
    free(fas_asm);
    free(fas_obj);
    free(asm_dir);

    DeltaSet unit_diffs, unit_all;
    dset_all(&unit_diffs);
    dset_all(&unit_all);
    for (size_t i = 0; i < items.len; i++) {
        DiffItem *it = &items.data[i];
        it->af = asm_find(&al, it->f->sym);
        if (it->af && it->af->ntemps) {
            it->id_min = it->id_max = it->af->temps[0].id;
            for (size_t k = 1; k < it->af->ntemps; k++) {
                u32 id = it->af->temps[k].id;
                if (id < it->id_min) it->id_min = id;
                if (id > it->id_max) it->id_max = id;
            }
            it->ours_wraps = (it->id_min >> 10) != (it->id_max >> 10);
        }
        if (compute_diff_func_deltas(c, obj, it->f, it->af, &it->valid)) {
            dset_and(&unit_diffs, &it->valid);
            dset_and(&unit_all, &it->valid);
        } else {
            dset_clear(&it->valid);
            dset_clear(&unit_diffs);
            dset_clear(&unit_all);
        }
    }
    /* Constrain unit_all so already-MATCHing functions with >=2 temporaries stay MATCH. */
    for (size_t i = 0; i < r->nfuncs; i++) {
        const FuncResult *f = &r->funcs[i];
        if (f->shared || !f->pdb || f->status != ST_MATCH) continue;
        const AsmFunc *af = asm_find(&al, f->sym);
        if (!af || af->ntemps < 2) continue;
        DeltaSet ms;
        compute_match_func_deltas(af, &ms);
        dset_and(&unit_all, &ms);
    }

    TrialCache tc = {c, u, scratch, need_after_include, line.pch_header, {0}};
    bool unit_verified = false;
    u32 unit_rep = 0;
    u32 unit_matched_diffs = 0;
    u32 unit_matched_total = 0;
    bool unit_broke_match = false;

    const DeltaSet *best_unit = dset_count(&unit_all) ? &unit_all : dset_count(&unit_diffs) ? &unit_diffs : NULL;
    if (best_unit) {
        unit_rep = dset_pick_rep(best_unit);
        const Trial *tr = trial_run(&tc, unit_rep);
        if (tr->ok) {
            unit_verified = true;
            unit_matched_total = tr->res.counts[ST_MATCH];
            for (size_t i = 0; i < items.len; i++) {
                const FuncResult *sf = find_func_va(&tr->res, items.data[i].f->va);
                if (sf && sf->status == ST_MATCH) {
                    items.data[i].verified = true;
                    items.data[i].verified_delta = unit_rep;
                    unit_matched_diffs++;
                }
            }
            for (size_t i = 0; i < r->nfuncs; i++) {
                const FuncResult *f = &r->funcs[i];
                if (f->shared || !f->pdb || f->status != ST_MATCH) continue;
                const FuncResult *sf = find_func_va(&tr->res, f->va);
                if (!sf || sf->status != ST_MATCH) unit_broke_match = true;
            }
        }
    }

    /* Verify any remaining function individually. */
    for (size_t i = 0; i < items.len; i++) {
        DiffItem *it = &items.data[i];
        if (it->verified || !dset_count(&it->valid)) continue;
        u32 rep = dset_pick_rep(&it->valid);
        const Trial *tr = trial_run(&tc, rep);
        if (tr->ok) {
            const FuncResult *sf = find_func_va(&tr->res, it->f->va);
            if (sf && sf->status == ST_MATCH) {
                it->verified = true;
                it->verified_delta = rep;
            }
        }
    }

    for (size_t i = 0; i < items.len; i++) {
        const DiffItem *it = &items.data[i];
        char *rng = dset_format(&it->valid);
        printf("0x%08X  %s\n", it->f->va, it->f->name);
        if (it->af && it->af->ntemps) {
            printf("  $T range: %u..%u (%zu temps, mod 1024: %u..%u, %s)\n", it->id_min, it->id_max, it->af->ntemps,
                   it->id_min & 1023u, it->id_max & 1023u, it->ours_wraps ? "ours wraps" : "ours contiguous");
        } else {
            printf("  $T range: none found in -FAs listing\n");
        }
        if (it->verified) {
            printf("  offset mod 1024: %s  (verified at +%u -> MATCH)\n", rng, it->verified_delta);
        } else {
            printf("  offset mod 1024: %s  (unverified)\n", rng);
        }
        free(rng);
    }

    char *uall_str = dset_format(&unit_all);
    char *udiff_str = dset_format(&unit_diffs);
    if (dset_count(&unit_all)) {
        printf("unit offset mod 1024: %s", uall_str);
        if (strcmp(uall_str, udiff_str) != 0) printf("  (DIFFs alone: %s)", udiff_str);
        printf("\n");
    } else if (dset_count(&unit_diffs)) {
        printf("unit offset mod 1024: %s  (note: no offset preserves every currently-MATCHing function)\n", udiff_str);
    } else {
        printf("unit offset mod 1024: none (functions disagree)\n");
    }
    if (unit_verified) {
        printf("verified at +%u: %u of %zu temp-layout DIFF%s -> MATCH (%u of %u unit functions MATCH%s)\n", unit_rep,
               unit_matched_diffs, items.len, items.len == 1 ? "" : "s", unit_matched_total, orig_own_total,
               unit_broke_match ? "; broke an existing MATCH" : "");
    }
    free(uall_str);
    free(udiff_str);

    trial_cache_free(&tc);
    asm_listing_free(&al);
    if (!c->keep) {
        unit_remove_tree(scratch);
    } else {
        fprintf(stderr, "match: scratch kept in %s\n", scratch);
    }
    free(scratch);
    cmdline_free(&line);
    vec_free(&items);
    return 0;
}
