/* place: insert an inline function definition into an existing header so that its opening brace lands on its first
 * PDB line and its annotation precedes it, without moving any occupied line (docs/pdbx.md).
 * With --missing, inserts every inline function the PDB places in that header that the header lacks (optionally
 * filtered to those a given module's object needs), refusing and listing any whose lines are occupied. */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pdbx.h"
#include "sev2/fs.h"
#include "sev2/pathmap.h"
#include "sev2/srcdef.h"

static u64 parse_num(const char *s) {
    u64 v = 0;
    if (*s && !str_parse_u64(s, &v)) v = 0;
    return v;
}

static bool line_is_blank(const char *s) {
    for (; *s; s++) {
        if (*s != ' ' && *s != '\t' && *s != '\r') return false;
    }
    return true;
}

static const char *skip_ws(const char *s) {
    while (*s == ' ' || *s == '\t') s++;
    return s;
}

static void split_lines(const char *text, size_t len, StrList *out) {
    *out = str_split_lines(text, len);
}

/* 0-based index of the first line containing an opening brace '{' outside comments and string/char literals, or
 * -1 if none exists. */
static int find_open_brace_line(const StrList *lines) {
    bool in_block = false;
    for (size_t i = 0; i < lines->len; i++) {
        const char *p = lines->data[i];
        bool in_str = false, in_chr = false;
        while (*p) {
            if (in_block) {
                if (p[0] == '*' && p[1] == '/') {
                    in_block = false;
                    p += 2;
                } else {
                    p++;
                }
                continue;
            }
            if (in_str) {
                if (*p == '\\' && p[1]) p += 2;
                else if (*p == '"') {
                    in_str = false;
                    p++;
                } else p++;
                continue;
            }
            if (in_chr) {
                if (*p == '\\' && p[1]) p += 2;
                else if (*p == '\'') {
                    in_chr = false;
                    p++;
                } else p++;
                continue;
            }
            if (p[0] == '/' && p[1] == '/') break;
            if (p[0] == '/' && p[1] == '*') {
                in_block = true;
                p += 2;
                continue;
            }
            if (*p == '"') {
                in_str = true;
                p++;
                continue;
            }
            if (*p == '\'') {
                in_chr = true;
                p++;
                continue;
            }
            if (*p == '{') return (int)i;
            p++;
        }
    }
    return -1;
}

static bool has_match_annotation(const StrList *lines, int up_to) {
    for (int i = 0; i <= up_to && (size_t)i < lines->len; i++) {
        const char *p = skip_ws(lines->data[i]);
        if (srcdef_line_match(p, NULL)) return true;
        if (p[0] != '/' || p[1] != '/') continue;
        p = skip_ws(p + 2);
        if (str_prefix(p, "match:")) return true;
    }
    return false;
}

static void build_lifted_block_ctx(Tables *ts, LiftCtx *lc, u32 fr, u32 va, u32 open_line, StrList *block,
                                   int *brace_idx) {
    LiftResult lr = {0};
    bool lifted = lc && lift_function(lc, fr, &lr);
    char *raw_sig = draft_signature(ts, fr, false, false);
    char *sig = str_prefix(raw_sig, "static ") ? xprintf("static inline %s", raw_sig + 7)
                                               : xprintf("inline %s", raw_sig);
    free(raw_sig);

    Writer bw = {{0}, open_line};
    if (lifted) draft_body_lifted(ts, &bw, fr, &lr);
    else draft_body(ts, &bw, fr);
    StrList body = {0};
    split_lines(bw.out.data ? bw.out.data : "", bw.out.len, &body);
    sb_free(&bw.out);

    bool has_init = lifted && lr.init_list && *lr.init_list;
    vec_push(block, xprintf("// match: 0x%08X", va));
    if (body.len == 1 && !has_init) {
        *brace_idx = (int)block->len;
        vec_push(block, xprintf("%s %s", sig, body.data[0]));
    } else {
        vec_push(block, xstrdup(sig));
        if (has_init) vec_push(block, xprintf("    : %s", lr.init_list));
        *brace_idx = (int)block->len;
        for (size_t i = 0; i < body.len; i++) vec_push(block, xstrdup(body.data[i]));
    }
    free(sig);
    strlist_free(&body);
    if (lifted) lift_result_free(&lr);
}

static void build_lifted_block(Tables *ts, u32 fr, u32 va, u32 open_line, StrList *block, int *brace_idx) {
    LiftCtx *lc = lift_open(ts);
    build_lifted_block_ctx(ts, lc, fr, va, open_line, block, brace_idx);
    if (lc) lift_close(lc);
}

static bool load_from_block(const char *from_path, u32 va, StrList *block, int *brace_idx) {
    char *text = NULL;
    size_t size = 0;
    if (!fs_read_text(from_path, &text, &size, NULL)) {
        fprintf(stderr, "pdbx: place: %s: %s\n", from_path, err_msg());
        return false;
    }
    StrList raw = {0};
    split_lines(text, size, &raw);
    free(text);

    size_t first = 0, last = raw.len;
    while (first < last && line_is_blank(raw.data[first])) first++;
    while (last > first && line_is_blank(raw.data[last - 1])) last--;
    if (first == last) {
        fprintf(stderr, "pdbx: place: %s is empty\n", from_path);
        strlist_free(&raw);
        return false;
    }
    for (size_t i = first; i < last; i++) vec_push(block, xstrdup(raw.data[i]));
    strlist_free(&raw);

    int bidx = find_open_brace_line(block);
    if (bidx < 0) {
        fprintf(stderr, "pdbx: place: %s contains no opening brace '{'\n", from_path);
        return false;
    }
    if (!has_match_annotation(block, bidx)) {
        const char *p = block->data[0];
        size_t indent = (size_t)(skip_ws(p) - p);
        char *ann = xprintf("%.*s// match: 0x%08X", (int)indent, p, va);
        vec_push(block, NULL);
        memmove(&block->data[1], &block->data[0], (block->len - 1) * sizeof *block->data);
        block->data[0] = ann;
        bidx++;
    }
    *brace_idx = bidx;
    return true;
}

/* ---- --missing batch placement ---------------------------------------------------------------------------------- */

static bool ident_ch(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

static bool op_ch(char c) { return c && strchr("=!+-*/%^&|~,[]()>", c) != NULL; }

/* Strips template argument lists so multiple instantiations of one template definition group together. */
static char *generic_func_name(const char *s) {
    StrBuf sb = {0};
    int depth = 0;
    for (const char *p = s; *p;) {
        if (!depth && str_prefix(p, "operator") && !ident_ch(p[8]) && (p == s || !ident_ch(p[-1]))) {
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
                if (k == COUNTOF(tokens)) {
                    sb_puts(&sb, " ?");
                    break;
                }
                sb_append(&sb, p, n);
                p += n;
                continue;
            }
            while (op_ch(*p)) sb_putc(&sb, *p++);
            continue;
        }
        if (*p == '<') depth++;
        else if (*p == '>') depth -= depth > 0;
        else if (!depth) sb_putc(&sb, *p);
        p++;
    }
    return sb_detach(&sb);
}

static void collect_existing_match_vas(const StrList *hdr, U32Map *vas) {
    bool in_block = false;
    for (size_t i = 0; i < hdr->len; i++) {
        const char *line = hdr->data[i];
        if (!in_block) {
            const char *p = skip_ws(line);
            if (p[0] == '/' && p[1] == '/') {
                p = skip_ws(p + 2);
                if (str_prefix(p, "match:")) {
                    p = skip_ws(p + 6);
                    const char *e = p;
                    while (*e && *e != ' ' && *e != '\t') e++;
                    char *tok = xstrndup(p, (size_t)(e - p));
                    u32 va = 0;
                    if (str_iprefix(tok, "0x") && str_parse_u32(tok, &va)) umap_set(vas, va, 1);
                    free(tok);
                    continue;
                }
            }
            SrcLineMatch lm = {0};
            if (srcdef_line_match(line, &lm)) umap_set(vas, lm.va, 1);
        }
        bool in_str = false, in_chr = false;
        for (const char *p = line; *p;) {
            if (in_block) {
                if (p[0] == '*' && p[1] == '/') { in_block = false; p += 2; }
                else p++;
                continue;
            }
            if (in_str) {
                if (*p == '\\' && p[1]) p += 2;
                else if (*p == '"') { in_str = false; p++; }
                else p++;
                continue;
            }
            if (in_chr) {
                if (*p == '\\' && p[1]) p += 2;
                else if (*p == '\'') { in_chr = false; p++; }
                else p++;
                continue;
            }
            if (p[0] == '/' && p[1] == '/') break;
            if (p[0] == '/' && p[1] == '*') { in_block = true; p += 2; continue; }
            if (*p == '"') in_str = true;
            else if (*p == '\'') in_chr = true;
            p++;
        }
    }
}

typedef struct {
    u32 va, end;
} ContribSpan;

static int cmp_cspan(const void *a, const void *b) {
    const ContribSpan *x = a, *y = b;
    return x->va < y->va ? -1 : x->va > y->va ? 1 : 0;
}

static bool in_contrib_spans(const ContribSpan *spans, size_t n, u32 va) {
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (spans[mid].va <= va) lo = mid + 1;
        else hi = mid;
    }
    if (!lo) return false;
    return va >= spans[lo - 1].va && va < spans[lo - 1].end;
}

/* Map a local header path to the PDB's `file` path in functions.tsv / files.tsv. */
static bool resolve_header_pdb_file(Tables *ts, const char *header_path, char **pdb_file_out) {
    *pdb_file_out = NULL;
    char *abs = fs_abspath(header_path);
    char *norm_arg = path_normalise(header_path);
    char *unapplied = NULL;
    PathMap pm = {0};
    if (pathmap_load_default(&pm)) {
        unapplied = pathmap_unapply(&pm, abs);
        pathmap_free(&pm);
    }

    const Tsv *f = tables_get(ts, T_FUNCTIONS);
    int cf_file = tcol(f, "file");
    const char *want_base = path_basename(abs);
    StrList exact = {0}, base_hits = {0};
    StrMap seen = {0};

    for (size_t r = 0; r < f->nrows; r++) {
        const char *file = tsv_cell(f, r, (size_t)cf_file);
        if (!*file) continue;
        char *low = xstrdup(file);
        str_lower(low);
        bool ins;
        smap_put(&seen, low, &ins);
        if (!ins) {
            free(low);
            continue;
        }
        if ((unapplied && str_ieq(low, unapplied)) || str_ieq(low, abs) || str_ieq(low, norm_arg)) {
            vec_push(&exact, xstrdup(file));
        } else if (str_ieq(path_basename(low), want_base)) {
            vec_push(&base_hits, xstrdup(file));
        }
        free(low);
    }

    bool ok = false;
    if (exact.len == 1) {
        *pdb_file_out = xstrdup(exact.data[0]);
        ok = true;
    } else if (!exact.len && base_hits.len == 1) {
        *pdb_file_out = xstrdup(base_hits.data[0]);
        ok = true;
    } else if (base_hits.len > 1) {
        fprintf(stderr, "pdbx: place: %s matches %zu PDB headers:\n", header_path, base_hits.len);
        for (size_t i = 0; i < base_hits.len && i < 20; i++) fprintf(stderr, "  %s\n", base_hits.data[i]);
    } else {
        /* Check files.tsv: a valid header might simply have zero inline functions in functions.tsv. */
        const Tsv *tf = tables_get(ts, T_FILES);
        int c_file = tcol(tf, "file");
        bool known_file = false;
        for (size_t r = 0; r < tf->nrows; r++) {
            const char *file = tsv_cell(tf, r, (size_t)c_file);
            if ((unapplied && str_ieq(file, unapplied)) || str_ieq(file, abs) || str_ieq(file, norm_arg) ||
                str_ieq(path_basename(file), want_base)) {
                *pdb_file_out = xstrdup(file);
                known_file = true;
                break;
            }
        }
        if (known_file) {
            ok = true;
        } else {
            fprintf(stderr, "pdbx: place: no PDB header matches %s\n", header_path);
        }
    }

    strlist_free(&exact);
    strlist_free(&base_hits);
    smap_free(&seen);
    free(unapplied);
    free(norm_arg);
    free(abs);
    return ok;
}

typedef struct {
    u32 line;
    char *generic;
    U32Vec frows;
    u32 rep_fr;
    u32 rep_va;
    bool present;
} MissingDef;

static int cmp_missing_def(const void *a, const void *b) {
    const MissingDef *x = a, *y = b;
    if (x->line != y->line) return x->line < y->line ? -1 : 1;
    return x->rep_va < y->rep_va ? -1 : x->rep_va > y->rep_va ? 1 : 0;
}

static int run_place_missing(Tables *ts, const char *header_path, const char *obj_arg, bool do_write) {
    char *pdb_file = NULL;
    if (!resolve_header_pdb_file(ts, header_path, &pdb_file)) return 1;

    /* Optional --object filter: collect VAs owned by or referenced from that module. */
    bool filter_obj = obj_arg != NULL;
    u32 want_mod = 0;
    const char *want_obj_name = NULL;
    U32Map needed_vas = {0};
    if (filter_obj) {
        U32Vec mrows = {0};
        find_modules(ts, obj_arg, &mrows);
        if (!mrows.len) {
            fprintf(stderr, "pdbx: place: no module matches %s\n", obj_arg);
            vec_free(&mrows);
            free(pdb_file);
            return 1;
        }
        if (mrows.len > 1) {
            const Tsv *m = tables_get(ts, T_MODULES);
            fprintf(stderr, "pdbx: place: %zu modules match %s:\n", mrows.len, obj_arg);
            for (size_t i = 0; i < mrows.len && i < 20; i++) {
                fprintf(stderr, "  %5s  %s\n", tcell(m, mrows.data[i], "mod"), tcell(m, mrows.data[i], "object"));
            }
            vec_free(&mrows);
            free(pdb_file);
            return 1;
        }
        const Tsv *m = tables_get(ts, T_MODULES);
        want_mod = (u32)parse_num(tcell(m, mrows.data[0], "mod"));
        want_obj_name = tcell(m, mrows.data[0], "object");
        const char *mod_str = tcell(m, mrows.data[0], "mod");
        vec_free(&mrows);

        const Tsv *f = tables_get(ts, T_FUNCTIONS);
        U32Map mod_fvas = {0};
        int cf_mod = tcol(f, "mod"), cf_va = tcol(f, "va"), cf_kind = tcol(f, "kind");
        for (size_t r = 0; r < f->nrows; r++) {
            if (strcmp(tsv_cell(f, r, (size_t)cf_kind), "thunk") == 0) continue;
            if (strcmp(tsv_cell(f, r, (size_t)cf_mod), mod_str) != 0) continue;
            u32 va = (u32)parse_num(tsv_cell(f, r, (size_t)cf_va));
            if (va) {
                umap_set(&mod_fvas, va, 1);
                umap_set(&needed_vas, va, 1);
            }
        }
        const Tsv *ct = tables_get(ts, T_CONTRIBS);
        VEC(ContribSpan) cspans = {0};
        int cc_mod = tcol(ct, "mod"), cc_va = tcol(ct, "va"), cc_sz = tcol(ct, "size");
        for (size_t r = 0; r < ct->nrows; r++) {
            if (strcmp(tsv_cell(ct, r, (size_t)cc_mod), mod_str) != 0) continue;
            u32 cva = (u32)parse_num(tsv_cell(ct, r, (size_t)cc_va));
            u32 csz = (u32)parse_num(tsv_cell(ct, r, (size_t)cc_sz));
            if (cva && csz) {
                ContribSpan sp = {cva, cva + csz};
                vec_push(&cspans, sp);
            }
        }
        if (cspans.len > 1) qsort(cspans.data, cspans.len, sizeof *cspans.data, cmp_cspan);

        const Tsv *xr = tables_get(ts, T_XREFS);
        int cx_tgt = tcol(xr, "target_va"), cx_fva = tcol(xr, "func_va"), cx_va = tcol(xr, "va");
        int cx_hva = tcol(xr, "holder_va");
        for (size_t r = 0; r < xr->nrows; r++) {
            const char *fva_s = tsv_cell(xr, r, (size_t)cx_fva);
            bool from_mod = false;
            if (*fva_s) {
                u32 fva = (u32)parse_num(fva_s);
                from_mod = umap_get(&mod_fvas, fva) != NULL;
            } else if (cspans.len) {
                u32 ref_va = (u32)parse_num(tsv_cell(xr, r, (size_t)cx_va));
                const char *hva_s = tsv_cell(xr, r, (size_t)cx_hva);
                from_mod = in_contrib_spans(cspans.data, cspans.len, ref_va) ||
                           (*hva_s && in_contrib_spans(cspans.data, cspans.len, (u32)parse_num(hva_s)));
            }
            if (from_mod) {
                u32 tgt = (u32)parse_num(tsv_cell(xr, r, (size_t)cx_tgt));
                if (tgt) umap_set(&needed_vas, tgt, 1);
            }
        }
        vec_free(&cspans);
        umap_free(&mod_fvas);
    }

    char *hdr_data = NULL;
    size_t hdr_size = 0;
    if (!fs_read_text(header_path, &hdr_data, &hdr_size, NULL)) {
        fprintf(stderr, "pdbx: place: %s: %s\n", header_path, err_msg());
        umap_free(&needed_vas);
        free(pdb_file);
        return 1;
    }
    bool crlf = hdr_size >= 2 && memchr(hdr_data, '\r', hdr_size) != NULL;
    StrList hdr = {0};
    split_lines(hdr_data, hdr_size, &hdr);
    free(hdr_data);

    U32Map existing_vas = {0};
    collect_existing_match_vas(&hdr, &existing_vas);

    /* Collect and group every non-generated inline function of pdb_file by (line, generic_name). */
    const Tsv *f = tables_get(ts, T_FUNCTIONS);
    int cf_kind = tcol(f, "kind"), cf_file = tcol(f, "file"), cf_name = tcol(f, "name");
    int cf_line = tcol(f, "line"), cf_va = tcol(f, "va"), cf_mod = tcol(f, "mod");
    VEC(MissingDef) defs = {0};
    StrMap def_idx = {0};
    for (size_t r = 0; r < f->nrows; r++) {
        if (strcmp(tsv_cell(f, r, (size_t)cf_kind), "thunk") == 0) continue;
        if (!str_ieq(tsv_cell(f, r, (size_t)cf_file), pdb_file)) continue;
        const char *name = tsv_cell(f, r, (size_t)cf_name);
        if (strchr(name, '`') != NULL) continue;
        u32 line = (u32)parse_num(tsv_cell(f, r, (size_t)cf_line));
        if (!line) continue;
        char *gen = generic_func_name(name);
        char *key = xprintf("%u\t%s", line, gen);
        bool ins;
        u64 *slot = smap_put(&def_idx, key, &ins);
        MissingDef *d;
        if (ins) {
            d = vec_push_zero(&defs);
            *slot = defs.len;
            d->line = line;
            d->generic = gen;
        } else {
            free(gen);
            d = &defs.data[*slot - 1];
        }
        free(key);
        vec_push(&d->frows, (u32)r);
    }
    smap_free(&def_idx);

    /* Filter to missing definitions (and --object filter if requested) and choose each representative. */
    VEC(MissingDef) missing = {0};
    size_t already_present = 0;
    for (size_t i = 0; i < defs.len; i++) {
        MissingDef *d = &defs.data[i];
        bool present = false;
        bool needed = !filter_obj;
        u32 best_fr = 0, best_va = UINT32_MAX;
        bool best_owned = false;
        for (size_t k = 0; k < d->frows.len; k++) {
            u32 fr = d->frows.data[k];
            u32 va = (u32)parse_num(tsv_cell(f, fr, (size_t)cf_va));
            if (umap_get(&existing_vas, va)) present = true;
            if (filter_obj && !umap_get(&needed_vas, va)) continue;
            needed = true;
            bool owned = filter_obj && (u32)parse_num(tsv_cell(f, fr, (size_t)cf_mod)) == want_mod;
            if ((owned && !best_owned) || (owned == best_owned && va < best_va)) {
                best_owned = owned;
                best_va = va;
                best_fr = fr;
            }
        }
        if (!needed) {
            free(d->generic);
            vec_free(&d->frows);
            continue;
        }
        if (present) {
            already_present++;
            free(d->generic);
            vec_free(&d->frows);
            continue;
        }
        d->rep_fr = best_fr;
        d->rep_va = best_va;
        vec_push(&missing, *d);
    }
    vec_free(&defs);
    if (missing.len > 1) qsort(missing.data, missing.len, sizeof *missing.data, cmp_missing_def);

    LiftCtx *lc = missing.len ? lift_open(ts) : NULL;
    size_t placed = 0, refused = 0;
    for (size_t i = 0; i < missing.len; i++) {
        const MissingDef *d = &missing.data[i];
        const char *name = tsv_cell(f, d->rep_fr, (size_t)cf_name);
        StrList block = {0};
        int brace_idx = -1;
        build_lifted_block_ctx(ts, lc, d->rep_fr, d->rep_va, d->line, &block, &brace_idx);
        if (brace_idx < 0 || d->line <= (u32)brace_idx) {
            fprintf(stderr,
                    "pdbx: place: refused %s (0x%08X): PDB first line %u leaves no room for %d preceding line%s\n",
                    name, d->rep_va, d->line, brace_idx, brace_idx == 1 ? "" : "s");
            refused++;
            strlist_free(&block);
            continue;
        }
        u32 start_line = d->line - (u32)brace_idx;
        u32 finish_line = start_line + (u32)block.len - 1;
        U32Vec conflicts = {0};
        for (u32 line = start_line; line <= finish_line; line++) {
            if (line <= hdr.len && !line_is_blank(hdr.data[line - 1])) vec_push(&conflicts, line);
        }
        if (conflicts.len) {
            u32 first_c = conflicts.data[0];
            fprintf(stderr, "pdbx: place: refused %s (0x%08X) at lines %u..%u: line %u is occupied: %s", name, d->rep_va,
                    start_line, finish_line, first_c, skip_ws(hdr.data[first_c - 1]));
            if (conflicts.len > 1) fprintf(stderr, " (+%zu more)", conflicts.len - 1);
            fprintf(stderr, "\n");
            refused++;
            vec_free(&conflicts);
            strlist_free(&block);
            continue;
        }
        vec_free(&conflicts);

        while (hdr.len < finish_line) vec_push(&hdr, xstrdup(""));
        for (size_t k = 0; k < block.len; k++) {
            free(hdr.data[start_line - 1 + k]);
            hdr.data[start_line - 1 + k] = xstrdup(block.data[k]);
        }
        if (do_write) {
            printf("placed %s (0x%08X) at lines %u..%u\n", name, d->rep_va, start_line, finish_line);
        }
        placed++;
        strlist_free(&block);
    }
    if (lc) lift_close(lc);

    StrBuf out = {0};
    const char *eol = crlf ? "\r\n" : "\n";
    for (size_t i = 0; i < hdr.len; i++) {
        sb_puts(&out, hdr.data[i]);
        sb_puts(&out, eol);
    }
    int rc = refused ? 1 : 0;
    if (do_write) {
        if (placed > 0 && !fs_write_atomic(header_path, out.data ? out.data : "", out.len)) {
            fprintf(stderr, "pdbx: place: writing %s: %s\n", header_path, err_msg());
            rc = 1;
        } else {
            printf("place --missing%s%s: placed %zu, refused %zu (of %zu missing, %zu already present) in %s\n",
                   want_obj_name ? " --object " : "", want_obj_name ? want_obj_name : "", placed, refused, missing.len,
                   already_present, header_path);
        }
    } else {
        fwrite(out.data ? out.data : "", 1, out.len, stdout);
        fprintf(stderr,
                "pdbx: place --missing%s%s: placed %zu, refused %zu (of %zu missing, %zu already present) in %s\n",
                want_obj_name ? " --object " : "", want_obj_name ? want_obj_name : "", placed, refused, missing.len,
                already_present, header_path);
    }

    sb_free(&out);
    for (size_t i = 0; i < missing.len; i++) {
        free(missing.data[i].generic);
        vec_free(&missing.data[i].frows);
    }
    vec_free(&missing);
    umap_free(&existing_vas);
    umap_free(&needed_vas);
    strlist_free(&hdr);
    free(pdb_file);
    return rc;
}

static int usage(void) {
    fprintf(stderr, "usage: pdbx.exe place <header> <0xVA> [--from <file>] [--write]\n"
                    "       pdbx.exe place --missing <header> [--object <obj>] [--write]\n");
    return 2;
}

int cmd_place(Tables *ts, int argc, char **argv) {
    const char *header_path = NULL, *va_arg = NULL, *from_path = NULL, *obj_arg = NULL;
    bool do_write = false, do_missing = false;
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--write") == 0) do_write = true;
        else if (strcmp(argv[i], "--missing") == 0) do_missing = true;
        else if (strcmp(argv[i], "--from") == 0 && i + 1 < argc) from_path = argv[++i];
        else if (strcmp(argv[i], "--object") == 0 && i + 1 < argc) obj_arg = argv[++i];
        else if (argv[i][0] == '-') {
            fprintf(stderr, "pdbx: place: unknown option %s\n", argv[i]);
            return usage();
        } else if (!header_path) header_path = argv[i];
        else if (!va_arg) va_arg = argv[i];
        else return usage();
    }
    if (do_missing) {
        if (!header_path || va_arg || from_path) return usage();
        return run_place_missing(ts, header_path, obj_arg, do_write);
    }
    if (obj_arg || !header_path || !va_arg) return usage();

    u32 va = 0;
    if (!str_parse_u32(va_arg, &va)) {
        fprintf(stderr, "pdbx: place: invalid address %s\n", va_arg);
        return 2;
    }
    const Tsv *f = tables_get(ts, T_FUNCTIONS);
    char va_hex[16];
    snprintf(va_hex, sizeof va_hex, "0x%08X", va);
    u32 first = 0, count = 0;
    group_rows(f, tcol(f, "va"), va_hex, &first, &count);
    i64 found = -1;
    for (u32 i = first; i < first + count; i++) {
        if (strcmp(tcell(f, i, "kind"), "thunk") != 0) {
            found = (i64)i;
            break;
        }
    }
    if (found < 0 && count > 0) found = (i64)first;
    if (found < 0) {
        fprintf(stderr, "pdbx: place: no procedure of the PDB starts at 0x%08X\n", va);
        return 1;
    }
    u32 fr = (u32)found;
    const char *name = tcell(f, fr, "name");
    u32 open_line = (u32)parse_num(tcell(f, fr, "line"));
    if (!open_line) {
        fprintf(stderr, "pdbx: place: 0x%08X (%s) has no PDB line entry\n", va, name);
        return 1;
    }

    char *hdr_data = NULL;
    size_t hdr_size = 0;
    if (!fs_read_text(header_path, &hdr_data, &hdr_size, NULL)) {
        fprintf(stderr, "pdbx: place: %s: %s\n", header_path, err_msg());
        return 1;
    }
    bool crlf = hdr_size >= 2 && memchr(hdr_data, '\r', hdr_size) != NULL;
    StrList hdr = {0};
    split_lines(hdr_data, hdr_size, &hdr);
    free(hdr_data);

    StrList block = {0};
    int brace_idx = -1;
    if (from_path) {
        if (!load_from_block(from_path, va, &block, &brace_idx)) {
            strlist_free(&block);
            strlist_free(&hdr);
            return 1;
        }
    } else {
        build_lifted_block(ts, fr, va, open_line, &block, &brace_idx);
    }

    if (brace_idx < 0 || open_line <= (u32)brace_idx) {
        fprintf(stderr,
                "pdbx: place: cannot place %s (0x%08X): PDB first line %u leaves no room for %d preceding line%s\n",
                name, va, open_line, brace_idx, brace_idx == 1 ? "" : "s");
        strlist_free(&block);
        strlist_free(&hdr);
        return 1;
    }
    u32 start_line = open_line - (u32)brace_idx;
    u32 finish_line = start_line + (u32)block.len - 1;

    U32Vec conflicts = {0};
    for (u32 line = start_line; line <= finish_line; line++) {
        if (line <= hdr.len && !line_is_blank(hdr.data[line - 1])) vec_push(&conflicts, line);
    }
    if (conflicts.len) {
        fprintf(stderr, "pdbx: place: cannot place %s (0x%08X) at lines %u..%u in %s:\n", name, va, start_line,
                finish_line, header_path);
        size_t shown = conflicts.len < 10 ? conflicts.len : 10;
        for (size_t i = 0; i < shown; i++) {
            u32 line = conflicts.data[i];
            fprintf(stderr, "  line %u is occupied: %s\n", line, skip_ws(hdr.data[line - 1]));
        }
        if (conflicts.len > shown) {
            fprintf(stderr, "  ... and %zu more occupied line%s\n", conflicts.len - shown,
                    conflicts.len - shown == 1 ? "" : "s");
        }
        vec_free(&conflicts);
        strlist_free(&block);
        strlist_free(&hdr);
        return 1;
    }
    vec_free(&conflicts);

    while (hdr.len < finish_line) vec_push(&hdr, xstrdup(""));
    for (size_t k = 0; k < block.len; k++) {
        free(hdr.data[start_line - 1 + k]);
        hdr.data[start_line - 1 + k] = xstrdup(block.data[k]);
    }

    StrBuf out = {0};
    const char *eol = crlf ? "\r\n" : "\n";
    for (size_t i = 0; i < hdr.len; i++) {
        sb_puts(&out, hdr.data[i]);
        sb_puts(&out, eol);
    }
    int rc = 0;
    if (do_write) {
        if (!fs_write_atomic(header_path, out.data ? out.data : "", out.len)) {
            fprintf(stderr, "pdbx: place: writing %s: %s\n", header_path, err_msg());
            rc = 1;
        } else {
            printf("placed %s (0x%08X) at lines %u..%u in %s\n", name, va, start_line, finish_line, header_path);
        }
    } else {
        fwrite(out.data ? out.data : "", 1, out.len, stdout);
    }
    sb_free(&out);
    strlist_free(&block);
    strlist_free(&hdr);
    return rc;
}
