/* match.exe --merge-check [<git-rev>] (match.h, docs/match.md): fast post-merge check without compiling.
 * Checks files changed since <git-rev> (default: merge base with `main`) for:
 *   1. inline functions or templates defined twice in one header (a clean auto-merge of two lanes' insertions),
 *   2. annotations that appear twice (same file, or match:/data:/vtable: duplicated across src\),
 *   3. PDB linecheck shifts in those files (opening brace vs PDB line, and header range end vs PDB end_line).
 * Exits non-zero (1) on any duplicate definition or duplicate annotation; 2 on git/setup error. */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "match.h"
#include "rules.h"
#include "sev2/fs.h"
#include "sev2/proc.h"

static bool is_source_ext(const char *path) {
    static const char *const E[] = {".c", ".cpp", ".cc", ".cxx", ".h", ".hpp", ".hxx", ".inl"};
    const char *ext = path_ext(path);
    for (size_t i = 0; i < COUNTOF(E); i++) {
        if (str_ieq(ext, E[i])) return true;
    }
    return false;
}

static bool is_header_ext(const char *path) {
    static const char *const E[] = {".h", ".hpp", ".hxx", ".inl"};
    const char *ext = path_ext(path);
    for (size_t i = 0; i < COUNTOF(E); i++) {
        if (str_ieq(ext, E[i])) return true;
    }
    return false;
}

static const char *rel_path(const char *root, const char *abs) {
    size_t n = root ? strlen(root) : 0;
    if (n && str_iprefix(abs, root) && abs[n] == '\\') return abs + n + 1;
    return abs;
}

static int cmp_str_icase(const void *a, const void *b) {
    return str_icmp(*(char *const *)a, *(char *const *)b);
}

static const char *annot_kind_str(AnnotKind k) {
    switch (k) {
    case ANNOT_MATCH: return "match";
    case ANNOT_DATA: return "data";
    case ANNOT_VTABLE: return "vtable";
    case ANNOT_ADDR: return "addr";
    }
    return "?";
}

/* ---- linecheck helpers (matching pdbx.exe linecheck) ---------------------------------------------------------- */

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

static bool is_any_annot_line(const char *s) {
    const char *p = skip_ws(s);
    if (p[0] != '/' || p[1] != '/') return false;
    p = skip_ws(p + 2);
    return str_prefix(p, "match:") || str_prefix(p, "data:") || str_prefix(p, "vtable:") || str_prefix(p, "addr:");
}

static bool parse_match_annot_line(const char *s, u32 *va_out) {
    const char *p = skip_ws(s);
    if (p[0] != '/' || p[1] != '/') return false;
    p = skip_ws(p + 2);
    if (!str_prefix(p, "match:")) return false;
    p = skip_ws(p + 6);
    const char *e = p;
    while (*e && *e != ' ' && *e != '\t') e++;
    char *tok = xstrndup(p, (size_t)(e - p));
    u32 va = 0;
    bool ok = str_iprefix(tok, "0x") && str_parse_u32(tok, &va);
    free(tok);
    if (ok) *va_out = va;
    return ok;
}

typedef struct {
    u32 va;
    u32 annot_line;
    u32 open_line;
    u32 close_line;
} MatchSpan;
typedef VEC(MatchSpan) MatchSpanVec;

static bool find_func_braces(const StrList *lines, size_t start_idx, u32 *open_line_out, u32 *close_line_out) {
    bool in_block = false, in_pp = false;
    int paren_depth = 0, brace_depth = 0;
    u32 open_line = 0;
    for (size_t i = start_idx; i < lines->len; i++) {
        const char *line = lines->data[i];
        if (!in_block && !in_pp && brace_depth == 0 && open_line == 0 && i > start_idx && is_any_annot_line(line)) {
            return false;
        }
        const char *p = line;
        bool in_str = false, in_chr = false;
        if (!in_block && !in_pp) {
            const char *t = skip_ws(p);
            if (*t == '#') {
                size_t len = strlen(line);
                in_pp = (len > 0 && line[len - 1] == '\\');
                continue;
            }
        } else if (in_pp) {
            size_t len = strlen(line);
            in_pp = (len > 0 && line[len - 1] == '\\');
            continue;
        }
        while (*p) {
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
            if (*p == '"') { in_str = true; p++; continue; }
            if (*p == '\'') { in_chr = true; p++; continue; }
            if (brace_depth == 0) {
                if (*p == '(') paren_depth++;
                else if (*p == ')' && paren_depth > 0) paren_depth--;
                else if (*p == ';' && paren_depth == 0) return false;
                else if (*p == '{' && paren_depth == 0) {
                    open_line = (u32)(i + 1);
                    brace_depth = 1;
                }
            } else {
                if (*p == '{') brace_depth++;
                else if (*p == '}') {
                    if (--brace_depth == 0) {
                        *open_line_out = open_line;
                        *close_line_out = (u32)(i + 1);
                        return true;
                    }
                }
            }
            p++;
        }
    }
    return false;
}

static void scan_file_matches(const StrList *lines, MatchSpanVec *out) {
    bool in_block = false;
    for (size_t i = 0; i < lines->len; i++) {
        const char *line = lines->data[i];
        u32 va = 0;
        if (!in_block && parse_match_annot_line(line, &va)) {
            size_t j = i + 1;
            while (j < lines->len) {
                const char *t = skip_ws(lines->data[j]);
                if (!*t) { j++; continue; }
                if (t[0] == '/' && t[1] == '/' && !is_any_annot_line(t)) { j++; continue; }
                break;
            }
            u32 open_line = 0, close_line = 0;
            if (j < lines->len && !is_any_annot_line(lines->data[j]) &&
                find_func_braces(lines, j, &open_line, &close_line)) {
                MatchSpan ms = {va, (u32)(i + 1), open_line, close_line};
                vec_push(out, ms);
            }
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
            if (*p == '"') { in_str = true; p++; continue; }
            if (*p == '\'') { in_chr = true; p++; continue; }
            p++;
        }
    }
}

typedef struct {
    u32 lo, hi;
} BlankRun;

static void format_runs(const BlankRun *runs, size_t nruns, u32 total, u32 need, const char *dir_label, StrBuf *sb) {
    if (!nruns) {
        sb_printf(sb, "no blank lines %s", dir_label);
        return;
    }
    sb_printf(sb, "blank %s: ", dir_label);
    for (size_t i = 0; i < nruns; i++) {
        u32 cnt = runs[i].hi - runs[i].lo + 1;
        if (i) sb_puts(sb, ", ");
        if (runs[i].lo == runs[i].hi) sb_printf(sb, "L%u", runs[i].lo);
        else sb_printf(sb, "L%u..%u (%u)", runs[i].lo, runs[i].hi, cnt);
    }
    if (total < need) sb_printf(sb, " (only %u of %u needed)", total, need);
}

static void find_blanks_above(const StrList *lines, u32 annot_line, u32 need, StrBuf *sb) {
    BlankRun runs[4];
    size_t nruns = 0;
    u32 total = 0;
    i64 i = (i64)annot_line - 2;
    while (i >= 0 && total < need && nruns < COUNTOF(runs)) {
        if (!line_is_blank(lines->data[i])) { i--; continue; }
        i64 hi = i;
        while (i > 0 && line_is_blank(lines->data[i - 1])) i--;
        runs[nruns].lo = (u32)(i + 1);
        runs[nruns].hi = (u32)(hi + 1);
        total += (u32)(hi - i + 1);
        nruns++;
        i--;
    }
    format_runs(runs, nruns, total, need, "above", sb);
}

static void find_blanks_below(const StrList *lines, u32 close_line, u32 need, StrBuf *sb) {
    bool any_nonblank_after = false;
    for (size_t i = close_line; i < lines->len; i++) {
        if (!line_is_blank(lines->data[i])) { any_nonblank_after = true; break; }
    }
    if (!any_nonblank_after) {
        sb_puts(sb, "below: EOF absorbs");
        return;
    }
    BlankRun runs[4];
    size_t nruns = 0;
    u32 total = 0;
    size_t i = close_line;
    while (i < lines->len && total < need && nruns < COUNTOF(runs)) {
        if (!line_is_blank(lines->data[i])) { i++; continue; }
        size_t lo = i;
        while (i + 1 < lines->len && line_is_blank(lines->data[i + 1])) i++;
        runs[nruns].lo = (u32)(lo + 1);
        runs[nruns].hi = (u32)(i + 1);
        total += (u32)(i - lo + 1);
        nruns++;
        i++;
    }
    format_runs(runs, nruns, total, need, "below", sb);
}

static void find_blanks_inside(const StrList *lines, u32 open_line, u32 close_line, u32 need, StrBuf *sb) {
    BlankRun runs[4];
    size_t nruns = 0;
    u32 total = 0;
    for (size_t i = open_line; i + 1 < close_line && i < lines->len && total < need && nruns < COUNTOF(runs); i++) {
        if (!line_is_blank(lines->data[i])) continue;
        size_t lo = i;
        while (i + 1 < close_line - 1 && i + 1 < lines->len && line_is_blank(lines->data[i + 1])) i++;
        runs[nruns].lo = (u32)(lo + 1);
        runs[nruns].hi = (u32)(i + 1);
        total += (u32)(i - lo + 1);
        nruns++;
    }
    format_runs(runs, nruns, total, need, "inside body", sb);
}

/* ---- cross-file annotation index ------------------------------------------------------------------------------ */

typedef struct {
    char *file; /* absolute normalised path */
    u32 line;
    u32 va;
    AnnotKind kind;
    bool in_target;
} AnnotOcc;
typedef VEC(AnnotOcc) AnnotOccVec;

/* Fast line-level annotation scanner for non-target files under src\ (only records match:/data:/vtable:). */
static void scan_annots_light(const char *path, bool in_target, AnnotOccVec *out) {
    char *data = NULL;
    size_t size = 0;
    if (!fs_read_text(path, &data, &size, NULL)) return;
    StrList lines = str_split_lines(data, size);
    free(data);
    bool in_block = false;
    for (size_t i = 0; i < lines.len; i++) {
        const char *line = lines.data[i];
        if (!in_block) {
            const char *s = skip_ws(line);
            if (s[0] == '/' && s[1] == '/') {
                s = skip_ws(s + 2);
                int kind = -1;
                size_t klen = 0;
                if (str_prefix(s, "match:")) { kind = ANNOT_MATCH; klen = 6; }
                else if (str_prefix(s, "data:")) { kind = ANNOT_DATA; klen = 5; }
                else if (str_prefix(s, "vtable:")) { kind = ANNOT_VTABLE; klen = 7; }
                else if (in_target && str_prefix(s, "addr:")) { kind = ANNOT_ADDR; klen = 5; }
                if (kind >= 0) {
                    s = skip_ws(s + klen);
                    const char *e = s;
                    while (*e && *e != ' ' && *e != '\t') e++;
                    if (e > s + 2 && s[0] == '0' && (s[1] == 'x' || s[1] == 'X') && (size_t)(e - s) < 24) {
                        char buf[24];
                        memcpy(buf, s, (size_t)(e - s));
                        buf[e - s] = 0;
                        u32 va = 0;
                        if (str_parse_u32(buf, &va)) {
                            AnnotOcc occ = {xstrdup(path), (u32)(i + 1), va, (AnnotKind)kind, in_target};
                            vec_push(out, occ);
                        }
                    }
                }
                continue;
            }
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
    strlist_free(&lines);
}

/* ---- merge_check_files ---------------------------------------------------------------------------------------- */

static const PdbFunc *find_non_thunk_func(const PdbTables *tabs, u32 va) {
    if (!tabs || !tabs->nfuncs) return NULL;
    const PdbFunc *f = pdbtab_func_at(tabs, va);
    if (f && f->kind != PDB_THUNK) return f;
    /* In case a thunk shares the address, scan neighbours in funcs_sorted or funcs. */
    for (size_t i = 0; i < tabs->nfuncs; i++) {
        if (tabs->funcs[i].va == va && tabs->funcs[i].kind != PDB_THUNK) return &tabs->funcs[i];
    }
    return f;
}

static void load_ref_aligned_maps(const MergeCheckRefs *refs, const char *rel, const PdbTables *tabs, bool is_hdr,
                                  U32Map *was_open_aligned, U32Map *was_range_aligned) {
    if (!refs || !refs->nrefs || !refs->read_file) return;
    for (size_t ri = 0; ri < refs->nrefs; ri++) {
        char *text = NULL;
        size_t len = 0;
        if (!refs->read_file(refs->ctx, rel, ri, &text, &len) || !text) {
            free(text);
            continue;
        }
        const char *body = text;
        size_t blen = len;
        if (blen >= 3 && (u8)body[0] == 0xEF && (u8)body[1] == 0xBB && (u8)body[2] == 0xBF) {
            body += 3;
            blen -= 3;
        }
        StrList lines = {0};
        split_lines(body, blen, &lines);
        free(text);
        MatchSpanVec spans = {0};
        scan_file_matches(&lines, &spans);
        for (size_t k = 0; k < spans.len; k++) {
            const MatchSpan *ms = &spans.data[k];
            const PdbFunc *fn = find_non_thunk_func(tabs, ms->va);
            if (!fn || !fn->line) continue;
            if (ms->open_line == fn->line) {
                if (!umap_get(was_open_aligned, ms->va)) umap_set(was_open_aligned, ms->va, ri + 1);
                if (is_hdr && fn->end_line > 0 && ms->close_line == fn->end_line) {
                    if (!umap_get(was_range_aligned, ms->va)) umap_set(was_range_aligned, ms->va, ri + 1);
                }
            }
        }
        vec_free(&spans);
        strlist_free(&lines);
    }
}

int merge_check_files_ex(const char *root, const char *src_dir, const PdbTables *tabs, const StrList *files,
                         const MergeCheckRefs *refs, MergeCheckCounts *counts_out, FILE *out) {
    MergeCheckCounts cnt = {0};
    cnt.files_checked = files->len;

    StrMap target_set = {0};
    for (size_t i = 0; i < files->len; i++) {
        char *low = path_normalise(files->data[i]);
        str_lower(low);
        smap_set(&target_set, low, 1);
        free(low);
    }

    /* 1. Duplicate inline/template function definitions within each changed header. */
    for (size_t fi = 0; fi < files->len; fi++) {
        const char *path = files->data[fi];
        if (!is_header_ext(path)) continue;
        RulesFuncDefVec defs = {0};
        if (!rules_scan_file_defs(path, &defs)) continue;
        bool *reported = xcalloc(defs.len ? defs.len : 1, sizeof *reported);
        const char *disp = rel_path(root, path);
        for (size_t i = 0; i < defs.len; i++) {
            for (size_t j = i + 1; j < defs.len; j++) {
                if (reported[j]) continue;
                if (strcmp(defs.data[i].sig_key, defs.data[j].sig_key) != 0) continue;
                if (rules_defs_exclusive(&defs.data[i], &defs.data[j])) continue;
                reported[j] = true;
                cnt.dup_defs++;
                fprintf(out, "DUPDEF   %s:%u  %s  defined twice in one header (first at L%u)\n", disp,
                        defs.data[j].line ? defs.data[j].line : defs.data[j].open_line, defs.data[j].name,
                        defs.data[i].line ? defs.data[i].line : defs.data[i].open_line);
            }
        }
        free(reported);
        rules_funcdefs_free(&defs);
    }

    /* 2. Duplicate annotations (same VA twice in one changed file, or match:/data:/vtable: duplicated across src\). */
    AnnotOccVec occs = {0};
    for (size_t fi = 0; fi < files->len; fi++) {
        scan_annots_light(files->data[fi], true, &occs);
    }
    if (src_dir && fs_is_dir(src_dir)) {
        StrList all_src = {0};
        if (fs_list_files(src_dir, &all_src)) {
            for (size_t i = 0; i < all_src.len; i++) {
                if (!is_source_ext(all_src.data[i])) continue;
                char *low = path_normalise(all_src.data[i]);
                str_lower(low);
                bool already = smap_get(&target_set, low) != NULL;
                free(low);
                if (!already) scan_annots_light(all_src.data[i], false, &occs);
            }
            strlist_free(&all_src);
        }
    }

    /* Check duplicates:
     * - For ANNOT_MATCH / ANNOT_DATA / ANNOT_VTABLE: key on (kind, va) across all scanned files, reporting any
     *   duplicate where at least one side is in the changed file set.
     * - For ANNOT_ADDR: key on (file, va) within each changed file. */
    U32Map first_by_kind[3] = {{0}, {0}, {0}}; /* MATCH=0, DATA=1, VTABLE=2 -> index + 1 into occs */
    for (size_t i = 0; i < occs.len; i++) {
        const AnnotOcc *o = &occs.data[i];
        if (o->kind == ANNOT_ADDR) continue;
        bool ins = false;
        u64 *slot = umap_put(&first_by_kind[o->kind], o->va, &ins);
        if (ins) {
            *slot = i + 1;
        } else {
            const AnnotOcc *first = &occs.data[*slot - 1];
            if (o->in_target || first->in_target) {
                /* Report with the changed file's occurrence first when the second came from outside target_set. */
                const AnnotOcc *rep = o->in_target ? o : first;
                const AnnotOcc *other = o->in_target ? first : o;
                cnt.dup_annots++;
                fprintf(out, "DUPANNOT %s:%u  0x%08X  duplicate // %s: annotation (also at %s:%u)\n",
                        rel_path(root, rep->file), rep->line, rep->va, annot_kind_str(rep->kind),
                        rel_path(root, other->file), other->line);
            }
        }
    }
    for (int k = 0; k < 3; k++) umap_free(&first_by_kind[k]);

    /* Same-file duplicate // addr: annotations in changed files. */
    StrMap seen_addr = {0};
    for (size_t i = 0; i < occs.len; i++) {
        const AnnotOcc *o = &occs.data[i];
        if (o->kind != ANNOT_ADDR || !o->in_target) continue;
        char *low = path_normalise(o->file);
        str_lower(low);
        char *key = xprintf("%s\t0x%08X", low, o->va);
        free(low);
        bool ins = false;
        u64 *slot = smap_put(&seen_addr, key, &ins);
        free(key);
        if (ins) {
            *slot = i + 1;
        } else {
            const AnnotOcc *first = &occs.data[*slot - 1];
            cnt.dup_annots++;
            fprintf(out, "DUPANNOT %s:%u  0x%08X  duplicate // addr: annotation (first at L%u)\n",
                    rel_path(root, o->file), o->line, o->va, first->line);
        }
    }
    smap_free(&seen_addr);
    for (size_t i = 0; i < occs.len; i++) free(occs.data[i].file);
    vec_free(&occs);

    /* 3. PDB linecheck shifts in changed files, separating newly introduced shifts when `refs` is provided. */
    bool have_refs = refs && refs->nrefs > 0 && refs->read_file != NULL;
    StrList new_lines = {0}, old_lines = {0};
    if (tabs && tabs->nfuncs) {
        for (size_t fi = 0; fi < files->len; fi++) {
            const char *path = files->data[fi];
            char *data = NULL;
            size_t size = 0;
            if (!fs_read_text(path, &data, &size, NULL)) continue;
            StrList lines = {0};
            split_lines(data, size, &lines);
            free(data);

            MatchSpanVec spans = {0};
            scan_file_matches(&lines, &spans);
            bool is_hdr = is_header_ext(path);
            const char *disp = rel_path(root, path);

            /* Lazy baseline load: only read git/baseline blobs if this file has at least one shift. */
            bool has_any_shift = false;
            for (size_t k = 0; k < spans.len; k++) {
                const MatchSpan *ms = &spans.data[k];
                const PdbFunc *fn = find_non_thunk_func(tabs, ms->va);
                if (!fn || !fn->line) continue;
                bool report_open = ms->open_line != fn->line;
                bool report_range = is_hdr && fn->end_line > 0 && ms->close_line != fn->end_line;
                if (report_open || report_range) {
                    has_any_shift = true;
                    break;
                }
            }
            U32Map was_open_aligned = {0}, was_range_aligned = {0};
            if (has_any_shift && have_refs) {
                load_ref_aligned_maps(refs, disp, tabs, is_hdr, &was_open_aligned, &was_range_aligned);
            }

            for (size_t k = 0; k < spans.len; k++) {
                const MatchSpan *ms = &spans.data[k];
                const PdbFunc *fn = find_non_thunk_func(tabs, ms->va);
                if (!fn || !fn->line) continue;
                i32 open_delta = (i32)ms->open_line - (i32)fn->line;
                i32 end_delta = fn->end_line ? ((i32)ms->close_line - (i32)fn->end_line) : 0;
                bool report_open = open_delta != 0;
                bool report_range = is_hdr && fn->end_line > 0 && end_delta != 0;
                if (!report_open && !report_range) continue;

                const u64 *ref_hit = have_refs ? umap_get(report_open ? &was_open_aligned : &was_range_aligned, ms->va)
                                               : NULL;
                bool is_new = ref_hit != NULL;
                const char *ref_label = (is_new && refs->labels && *ref_hit - 1 < refs->nrefs)
                                            ? refs->labels[*ref_hit - 1]
                                            : NULL;

                StrBuf advice = {0};
                StrBuf row = {0};
                const char *tag = is_new ? "NEWSHIFT" : "SHIFT   ";
                if (report_open) {
                    cnt.line_shifts++;
                    if (is_new) cnt.new_line_shifts++;
                    if (open_delta > 0) {
                        u32 need = (u32)open_delta;
                        sb_printf(&advice, "delete %u ", need);
                        find_blanks_above(&lines, ms->annot_line, need, &advice);
                    } else {
                        u32 need = (u32)(-open_delta);
                        sb_printf(&advice, "insert %u above L%u; ", need, ms->annot_line);
                        find_blanks_below(&lines, ms->close_line, need, &advice);
                    }
                    if (is_hdr && fn->end_line > 0) {
                        sb_printf(&row, "%s %s:%u  0x%08X  %s  open %u vs PDB %u (%+d); range %u..%u vs %u..%u", tag,
                                  disp, ms->open_line, ms->va, fn->name, ms->open_line, fn->line, open_delta,
                                  ms->open_line, ms->close_line, fn->line, fn->end_line);
                    } else {
                        sb_printf(&row, "%s %s:%u  0x%08X  %s  open %u vs PDB %u (%+d)", tag, disp, ms->open_line,
                                  ms->va, fn->name, ms->open_line, fn->line, open_delta);
                    }
                } else {
                    cnt.line_end_diffs++;
                    if (is_new) cnt.new_line_end_diffs++;
                    if (end_delta > 0) {
                        u32 need = (u32)end_delta;
                        sb_printf(&advice, "shrink %u: ", need);
                        find_blanks_inside(&lines, ms->open_line, ms->close_line, need, &advice);
                    } else {
                        u32 need = (u32)(-end_delta);
                        sb_printf(&advice, "expand %u; ", need);
                        find_blanks_below(&lines, ms->close_line, need, &advice);
                    }
                    sb_printf(&row, "%s %s:%u  0x%08X  %s  range %u..%u vs PDB %u..%u (end %+d)", tag, disp,
                              ms->open_line, ms->va, fn->name, ms->open_line, ms->close_line, fn->line, fn->end_line,
                              end_delta);
                }
                if (ref_label) sb_printf(&row, "  [was aligned at %s]", ref_label);
                sb_printf(&row, "  | %s", sb_cstr(&advice));
                vec_push(is_new ? &new_lines : &old_lines, sb_detach(&row));
                sb_free(&advice);
            }
            umap_free(&was_open_aligned);
            umap_free(&was_range_aligned);
            vec_free(&spans);
            strlist_free(&lines);
        }
    }

    if (have_refs) {
        if (old_lines.len) {
            fprintf(out, "pre-existing linecheck shifts (%zu):\n", old_lines.len);
            for (size_t i = 0; i < old_lines.len; i++) fprintf(out, "%s\n", old_lines.data[i]);
        }
        if (new_lines.len) {
            fprintf(out, "new linecheck shifts introduced by this merge (%zu):\n", new_lines.len);
            for (size_t i = 0; i < new_lines.len; i++) fprintf(out, "%s\n", new_lines.data[i]);
        }
    } else {
        for (size_t i = 0; i < old_lines.len; i++) fprintf(out, "%s\n", old_lines.data[i]);
    }
    strlist_free(&new_lines);
    strlist_free(&old_lines);

    smap_free(&target_set);
    if (counts_out) *counts_out = cnt;

    if (have_refs) {
        size_t old_shifts = cnt.line_shifts - cnt.new_line_shifts;
        size_t old_ends = cnt.line_end_diffs - cnt.new_line_end_diffs;
        fprintf(out,
                "merge-check: %zu file%s checked: %zu duplicate definition%s, %zu duplicate annotation%s, "
                "%zu new linecheck shift%s",
                cnt.files_checked, cnt.files_checked == 1 ? "" : "s", cnt.dup_defs, cnt.dup_defs == 1 ? "" : "s",
                cnt.dup_annots, cnt.dup_annots == 1 ? "" : "s", cnt.new_line_shifts,
                cnt.new_line_shifts == 1 ? "" : "s");
        if (cnt.new_line_end_diffs) {
            fprintf(out, " (+ %zu new header range-end diff%s)", cnt.new_line_end_diffs,
                    cnt.new_line_end_diffs == 1 ? "" : "s");
        }
        fprintf(out, ", %zu pre-existing shift%s", old_shifts, old_shifts == 1 ? "" : "s");
        if (old_ends) {
            fprintf(out, " (+ %zu pre-existing range-end diff%s)", old_ends, old_ends == 1 ? "" : "s");
        }
        fprintf(out, "\n");
    } else {
        fprintf(out,
                "merge-check: %zu file%s checked: %zu duplicate definition%s, %zu duplicate annotation%s, %zu linecheck shift%s",
                cnt.files_checked, cnt.files_checked == 1 ? "" : "s", cnt.dup_defs, cnt.dup_defs == 1 ? "" : "s",
                cnt.dup_annots, cnt.dup_annots == 1 ? "" : "s", cnt.line_shifts, cnt.line_shifts == 1 ? "" : "s");
        if (cnt.line_end_diffs) {
            fprintf(out, " (+ %zu header range-end diff%s)", cnt.line_end_diffs, cnt.line_end_diffs == 1 ? "" : "s");
        }
        fprintf(out, "\n");
    }
    return (cnt.dup_defs || cnt.dup_annots) ? 1 : 0;
}

int merge_check_files(const char *root, const char *src_dir, const PdbTables *tabs, const StrList *files,
                      MergeCheckCounts *counts_out, FILE *out) {
    return merge_check_files_ex(root, src_dir, tabs, files, NULL, counts_out, out);
}

/* ---- git integration ------------------------------------------------------------------------------------------ */

static bool run_git(const char *cwd, const char *const *argv, size_t argc, char **out_text) {
    *out_text = NULL;
    StrBuf cmd = {0};
    proc_quote(&cmd, "git");
    for (size_t i = 0; i < argc; i++) proc_quote(&cmd, argv[i]);
    ProcSpec spec = {NULL, sb_cstr(&cmd), cwd, NULL, 60000};
    ProcResult res = {0};
    bool started = proc_run(&spec, &res);
    sb_free(&cmd);
    if (!started) return false;
    if (res.timed_out || res.exit_code != 0) {
        char *msg = str_trim(res.output ? res.output : "");
        err_set("git failed (exit %d)%s%s", res.exit_code, *msg ? ": " : "", msg);
        proc_result_free(&res);
        return false;
    }
    *out_text = xstrdup(res.output ? res.output : "");
    proc_result_free(&res);
    return true;
}

typedef struct {
    const char *cwd;
    StrList shas;
} GitRefCtx;

static bool git_read_ref_file(void *ctx, const char *rel, size_t ref_idx, char **text_out, size_t *len_out) {
    GitRefCtx *g = ctx;
    if (ref_idx >= g->shas.len) return false;
    char *gpath = xstrdup(rel);
    for (char *p = gpath; *p; p++) {
        if (*p == '\\') *p = '/';
    }
    char *spec = xprintf("%s:%s", g->shas.data[ref_idx], gpath);
    free(gpath);
    const char *show_args[] = {"show", spec};
    char *text = NULL;
    bool ok = run_git(g->cwd, show_args, COUNTOF(show_args), &text);
    free(spec);
    if (!ok) return false;
    *text_out = text;
    *len_out = strlen(text);
    return true;
}

static void add_git_ref(const char *cwd, const char *rev_expr, const char *label, GitRefCtx *g, StrList *labels,
                        StrMap *seen_shas) {
    const char *args[] = {"rev-parse", "--verify", "-q", rev_expr};
    char *sha = NULL;
    if (!run_git(cwd, args, COUNTOF(args), &sha)) return;
    char *t = str_trim(sha);
    if (*t) {
        bool ins = false;
        smap_put(seen_shas, t, &ins);
        if (ins) {
            vec_push(&g->shas, xstrdup(t));
            vec_push(labels, xstrdup(label));
        }
    }
    free(sha);
}

int run_merge_check(Ctx *c, const char *rev, FILE *out) {
    char *base_alloc = NULL;
    const char *base_rev = rev;
    if (!base_rev) {
        const char *mb_args[] = {"merge-base", "HEAD", "main"};
        if (!run_git(c->root, mb_args, COUNTOF(mb_args), &base_alloc)) {
            fprintf(stderr, "match: --merge-check: cannot find merge base with main (%s); pass <git-rev>\n",
                    err_msg());
            return 2;
        }
        char *trimmed = str_trim(base_alloc);
        if (!*trimmed) {
            free(base_alloc);
            fprintf(stderr, "match: --merge-check: empty merge base with main; pass <git-rev>\n");
            return 2;
        }
        base_rev = trimmed;
    }

    const char *diff_args[] = {"diff", "--name-only", "--diff-filter=ACMR", base_rev};
    char *diff_out = NULL;
    if (!run_git(c->root, diff_args, COUNTOF(diff_args), &diff_out)) {
        fprintf(stderr, "match: --merge-check: %s\n", err_msg());
        free(base_alloc);
        return 2;
    }

    StrList lines = str_split(diff_out, '\n');
    free(diff_out);
    char *src_prefix = c->src_dir ? xprintf("%s\\", c->src_dir) : NULL;
    StrList files = {0};
    StrMap seen = {0};
    for (size_t i = 0; i < lines.len; i++) {
        char *line = str_trim(lines.data[i]);
        if (!*line || !is_source_ext(line)) continue;
        char *joined = path_join(c->root, line);
        char *abs = path_normalise(joined);
        free(joined);
        if ((src_prefix && !str_iprefix(abs, src_prefix)) || !fs_is_file(abs)) {
            free(abs);
            continue;
        }
        char *low = xstrdup(abs);
        str_lower(low);
        bool ins = false;
        smap_put(&seen, low, &ins);
        free(low);
        if (ins) vec_push(&files, abs);
        else free(abs);
    }
    free(src_prefix);
    strlist_free(&lines);
    smap_free(&seen);
    if (files.len > 1) qsort(files.data, files.len, sizeof *files.data, cmp_str_icase);

    /* Collect baseline refs: base_rev, plus merge parents if a merge is in progress (MERGE_HEAD) or HEAD is a merge
     * commit (HEAD^1, HEAD^2). */
    GitRefCtx gctx = {c->root, {0}};
    StrList ref_labels = {0};
    StrMap seen_shas = {0};
    add_git_ref(c->root, base_rev, rev ? rev : "merge-base", &gctx, &ref_labels, &seen_shas);
    {
        const char *mh_args[] = {"rev-parse", "--verify", "-q", "MERGE_HEAD"};
        char *mh = NULL;
        if (run_git(c->root, mh_args, COUNTOF(mh_args), &mh)) {
            free(mh);
            add_git_ref(c->root, "HEAD", "HEAD", &gctx, &ref_labels, &seen_shas);
            add_git_ref(c->root, "MERGE_HEAD", "MERGE_HEAD", &gctx, &ref_labels, &seen_shas);
        } else {
            const char *p2_args[] = {"rev-parse", "--verify", "-q", "HEAD^2"};
            char *p2 = NULL;
            if (run_git(c->root, p2_args, COUNTOF(p2_args), &p2)) {
                free(p2);
                add_git_ref(c->root, "HEAD^1", "HEAD^1", &gctx, &ref_labels, &seen_shas);
                add_git_ref(c->root, "HEAD^2", "HEAD^2", &gctx, &ref_labels, &seen_shas);
            }
        }
    }
    smap_free(&seen_shas);

    MergeCheckRefs refs = {
        (const char *const *)ref_labels.data,
        gctx.shas.len,
        git_read_ref_file,
        &gctx,
    };
    int rc = merge_check_files_ex(c->root, c->src_dir, c->have_tabs ? &c->tabs : NULL, &files,
                                  refs.nrefs ? &refs : NULL, NULL, out);
    strlist_free(&gctx.shas);
    strlist_free(&ref_labels);
    strlist_free(&files);
    free(base_alloc);
    return rc;
}
