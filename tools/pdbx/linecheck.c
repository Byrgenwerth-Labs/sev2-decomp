/* linecheck: verify that every `// match:` function's opening brace (and, for header inline functions, its whole
 * line range) matches the PDB's line entries, reporting any shift and the nearest blank lines that would absorb it
 * (docs/pdbx.md). */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pdbx.h"
#include "sev2/config.h"
#include "sev2/fs.h"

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

static void split_lines(const char *text, size_t len, StrList *out) {
    const char *p = text, *end = text + len;
    while (p < end) {
        const char *nl = memchr(p, '\n', (size_t)(end - p));
        const char *le = nl ? nl : end;
        if (le > p && le[-1] == '\r') le--;
        vec_push(out, xstrndup(p, (size_t)(le - p)));
        p = nl ? nl + 1 : end;
    }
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
    u32 annot_line; /* 1-based */
    u32 open_line;  /* 1-based line of '{' */
    u32 close_line; /* 1-based line of matching '}' */
} MatchSpan;

typedef VEC(MatchSpan) MatchSpanVec;

/* Find the opening '{' and matching '}' of the function definition starting at 0-based line `start_idx`, skipping
 * comments, string/char literals, and preprocessor directives. Returns false if no function body is found (e.g. a
 * declaration ending in ';' or another annotation is reached first). */
static bool find_func_braces(const StrList *lines, size_t start_idx, u32 *open_line_out, u32 *close_line_out) {
    bool in_block = false;
    bool in_pp = false;
    int paren_depth = 0;
    int brace_depth = 0;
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
                } else {
                    p++;
                }
                continue;
            }
            if (in_chr) {
                if (*p == '\\' && p[1]) p += 2;
                else if (*p == '\'') {
                    in_chr = false;
                    p++;
                } else {
                    p++;
                }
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
            if (brace_depth == 0) {
                if (*p == '(') paren_depth++;
                else if (*p == ')' && paren_depth > 0) paren_depth--;
                else if (*p == ';' && paren_depth == 0) return false;
                else if (*p == '{' && paren_depth == 0) {
                    open_line = (u32)(i + 1);
                    brace_depth = 1;
                }
            } else {
                if (*p == '{') {
                    brace_depth++;
                } else if (*p == '}') {
                    brace_depth--;
                    if (brace_depth == 0) {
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
                if (!*t) {
                    j++;
                    continue;
                }
                if (t[0] == '/' && t[1] == '/' && !is_any_annot_line(t)) {
                    j++;
                    continue;
                }
                break;
            }
            u32 open_line = 0, close_line = 0;
            if (j < lines->len && !is_any_annot_line(lines->data[j]) &&
                find_func_braces(lines, j, &open_line, &close_line)) {
                MatchSpan ms = {va, (u32)(i + 1), open_line, close_line};
                vec_push(out, ms);
            }
        }
        /* Update block comment state across this line. */
        bool in_str = false, in_chr = false;
        for (const char *p = line; *p;) {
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
                } else {
                    p++;
                }
                continue;
            }
            if (in_chr) {
                if (*p == '\\' && p[1]) p += 2;
                else if (*p == '\'') {
                    in_chr = false;
                    p++;
                } else {
                    p++;
                }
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
            p++;
        }
    }
}

/* ---- blank-line absorption search ------------------------------------------------------------------------------- */

typedef struct {
    u32 lo, hi; /* 1-based inclusive */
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
    i64 i = (i64)annot_line - 2; /* 0-based index immediately above annot_line */
    while (i >= 0 && total < need && nruns < COUNTOF(runs)) {
        if (!line_is_blank(lines->data[i])) {
            i--;
            continue;
        }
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
    /* If nothing non-blank follows close_line, EOF absorbs any shift for free. */
    bool any_nonblank_after = false;
    for (size_t i = close_line; i < lines->len; i++) {
        if (!line_is_blank(lines->data[i])) {
            any_nonblank_after = true;
            break;
        }
    }
    if (!any_nonblank_after) {
        sb_puts(sb, "below: EOF absorbs");
        return;
    }
    BlankRun runs[4];
    size_t nruns = 0;
    u32 total = 0;
    size_t i = close_line; /* 0-based index immediately after close_line */
    while (i < lines->len && total < need && nruns < COUNTOF(runs)) {
        if (!line_is_blank(lines->data[i])) {
            i++;
            continue;
        }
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

static int cmp_str_icase(const void *a, const void *b) {
    return str_icmp(*(char *const *)a, *(char *const *)b);
}

static const char *shown_path(const char *root, const char *abs) {
    size_t n = root ? strlen(root) : 0;
    if (n && str_iprefix(abs, root) && abs[n] == '\\') return abs + n + 1;
    return abs;
}

static int usage(void) {
    fprintf(stderr, "usage: pdbx.exe linecheck [<file|dir>...]\n");
    return 2;
}

int cmd_linecheck(Tables *ts, int argc, char **argv) {
    for (int i = 0; i < argc; i++) {
        if (argv[i][0] == '-' && argv[i][1] == '-') {
            fprintf(stderr, "pdbx: linecheck: unknown option %s\n", argv[i]);
            return usage();
        }
    }

    const char *root = sev2_root();
    StrList files = {0};
    StrMap seen = {0};
    if (argc == 0) {
        char *src_dir = sev2_path("src");
        if (!src_dir) {
            fprintf(stderr, "pdbx: linecheck: %s\n", err_msg());
            return 2;
        }
        StrList all = {0};
        if (!fs_list_files(src_dir, &all)) {
            fprintf(stderr, "pdbx: linecheck: %s\n", err_msg());
            free(src_dir);
            return 2;
        }
        for (size_t i = 0; i < all.len; i++) {
            if (!is_source_ext(all.data[i])) continue;
            char *low = xstrdup(all.data[i]);
            str_lower(low);
            bool ins;
            smap_put(&seen, low, &ins);
            free(low);
            if (ins) vec_push(&files, xstrdup(all.data[i]));
        }
        strlist_free(&all);
        free(src_dir);
    } else {
        for (int i = 0; i < argc; i++) {
            char *abs = fs_abspath(argv[i]);
            if (fs_is_dir(abs)) {
                StrList sub = {0};
                if (!fs_list_files(abs, &sub)) {
                    fprintf(stderr, "pdbx: linecheck: %s\n", err_msg());
                    free(abs);
                    strlist_free(&files);
                    smap_free(&seen);
                    return 2;
                }
                for (size_t k = 0; k < sub.len; k++) {
                    if (!is_source_ext(sub.data[k])) continue;
                    char *low = xstrdup(sub.data[k]);
                    str_lower(low);
                    bool ins;
                    smap_put(&seen, low, &ins);
                    free(low);
                    if (ins) vec_push(&files, xstrdup(sub.data[k]));
                }
                strlist_free(&sub);
            } else if (fs_is_file(abs)) {
                char *low = xstrdup(abs);
                str_lower(low);
                bool ins;
                smap_put(&seen, low, &ins);
                free(low);
                if (ins) vec_push(&files, xstrdup(abs));
            } else {
                fprintf(stderr, "pdbx: linecheck: %s: no such file or folder\n", argv[i]);
                free(abs);
                strlist_free(&files);
                smap_free(&seen);
                return 2;
            }
            free(abs);
        }
    }
    smap_free(&seen);
    if (files.len > 1) qsort(files.data, files.len, sizeof *files.data, cmp_str_icase);

    /* Index functions.tsv by VA (preferring non-thunk procedures). */
    const Tsv *f = tables_get(ts, T_FUNCTIONS);
    int cf_va = tcol(f, "va"), cf_kind = tcol(f, "kind"), cf_name = tcol(f, "name");
    int cf_line = tcol(f, "line"), cf_end = tcol(f, "end_line");
    U32Map va_to_row = {0};
    for (size_t r = 0; r < f->nrows; r++) {
        u32 va = (u32)parse_num(tsv_cell(f, r, (size_t)cf_va));
        if (!va) continue;
        bool is_thunk = strcmp(tsv_cell(f, r, (size_t)cf_kind), "thunk") == 0;
        bool ins;
        u64 *slot = umap_put(&va_to_row, va, &ins);
        if (ins) {
            *slot = r;
        } else if (!is_thunk && strcmp(tsv_cell(f, (size_t)*slot, (size_t)cf_kind), "thunk") == 0) {
            *slot = r;
        }
    }

    size_t checked = 0, shifted = 0, end_diff = 0;
    for (size_t fi = 0; fi < files.len; fi++) {
        const char *path = files.data[fi];
        u8 *data = NULL;
        size_t size = 0;
        if (!fs_read(path, &data, &size)) {
            fprintf(stderr, "pdbx: linecheck: %s: %s\n", path, err_msg());
            continue;
        }
        StrList lines = {0};
        split_lines((const char *)data, size, &lines);
        free(data);

        MatchSpanVec spans = {0};
        scan_file_matches(&lines, &spans);
        bool is_hdr = is_header_ext(path);
        const char *disp = shown_path(root, path);

        for (size_t k = 0; k < spans.len; k++) {
            const MatchSpan *ms = &spans.data[k];
            const u64 *rowp = umap_get(&va_to_row, ms->va);
            if (!rowp) continue;
            size_t fr = (size_t)*rowp;
            u32 pdb_line = (u32)parse_num(tsv_cell(f, fr, (size_t)cf_line));
            u32 pdb_end = (u32)parse_num(tsv_cell(f, fr, (size_t)cf_end));
            if (!pdb_line) continue;
            checked++;

            i32 open_delta = (i32)ms->open_line - (i32)pdb_line;
            i32 end_delta = pdb_end ? ((i32)ms->close_line - (i32)pdb_end) : 0;
            bool report_open = (open_delta != 0);
            bool report_range = is_hdr && pdb_end > 0 && end_delta != 0;
            if (!report_open && !report_range) continue;

            const char *name = tsv_cell(f, fr, (size_t)cf_name);
            StrBuf advice = {0};
            if (report_open) {
                shifted++;
                if (open_delta > 0) {
                    u32 need = (u32)open_delta;
                    sb_printf(&advice, "delete %u ", need);
                    find_blanks_above(&lines, ms->annot_line, need, &advice);
                } else {
                    u32 need = (u32)(-open_delta);
                    sb_printf(&advice, "insert %u above L%u; ", need, ms->annot_line);
                    find_blanks_below(&lines, ms->close_line, need, &advice);
                }
                if (is_hdr && pdb_end > 0) {
                    printf("%s:%u  0x%08X  %s  open %u vs PDB %u (%+d); range %u..%u vs %u..%u  | %s\n", disp,
                           ms->open_line, ms->va, name, ms->open_line, pdb_line, open_delta, ms->open_line,
                           ms->close_line, pdb_line, pdb_end, sb_cstr(&advice));
                } else {
                    printf("%s:%u  0x%08X  %s  open %u vs PDB %u (%+d)  | %s\n", disp, ms->open_line, ms->va, name,
                           ms->open_line, pdb_line, open_delta, sb_cstr(&advice));
                }
            } else {
                end_diff++;
                if (end_delta > 0) {
                    u32 need = (u32)end_delta;
                    sb_printf(&advice, "shrink %u: ", need);
                    find_blanks_inside(&lines, ms->open_line, ms->close_line, need, &advice);
                } else {
                    u32 need = (u32)(-end_delta);
                    sb_printf(&advice, "expand %u; ", need);
                    find_blanks_below(&lines, ms->close_line, need, &advice);
                }
                printf("%s:%u  0x%08X  %s  range %u..%u vs PDB %u..%u (end %+d)  | %s\n", disp, ms->open_line, ms->va,
                       name, ms->open_line, ms->close_line, pdb_line, pdb_end, end_delta, sb_cstr(&advice));
            }
            sb_free(&advice);
        }

        vec_free(&spans);
        strlist_free(&lines);
    }

    printf("linecheck: %zu file%s, %zu function%s checked: %zu shifted (opening brace), %zu header range-end diff\n",
           files.len, files.len == 1 ? "" : "s", checked, checked == 1 ? "" : "s", shifted, end_diff);
    umap_free(&va_to_row);
    strlist_free(&files);
    return (shifted || end_diff) ? 1 : 0;
}
