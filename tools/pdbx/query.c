/* The lookups: func, module, type and find, over the tables of build/pdb/. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pdbx.h"
#include "sev2/config.h"
#include "sev2/fs.h"
#include "sev2/pathmap.h"

/* ---- tables ----------------------------------------------------------------------------------------------------- */

const Tsv *tables_get(Tables *ts, int which) {
    if (!ts->loaded[which]) {
        char *path = xprintf("%s\\%s.tsv", ts->dir, PDBX_TABLES[which]);
        if (!tsv_load(&ts->t[which], path)) fatal("%s", err_msg());
        free(path);
        ts->loaded[which] = true;
    }
    return &ts->t[which];
}

int tcol(const Tsv *t, const char *column) {
    int c = tsv_col(t, column);
    if (c < 0) fatal("a table has no column %s: run pdbx.exe extract --force", column);
    return c;
}

const char *tcell(const Tsv *t, size_t row, const char *column) { return tsv_cell(t, row, (size_t)tcol(t, column)); }

void rows_where(const Tsv *t, int col, const char *value, U32Vec *rows) {
    for (size_t r = 0; r < t->nrows; r++)
        if (strcmp(tsv_cell(t, r, (size_t)col), value) == 0) vec_push(rows, (u32)r);
}

static u64 num(const char *s) {
    u64 v = 0;
    if (*s && !str_parse_u64(s, &v)) v = 0;
    return v;
}

static i64 snum(const char *s) {
    i64 v = 0;
    if (*s && !str_parse_i64(s, &v)) v = 0;
    return v;
}

void group_rows(const Tsv *t, int col, const char *value, u32 *first, u32 *count) {
    /* the tables are sorted by address: binary search on the hex value */
    u64 want = 0, v = 0;
    str_parse_u64(value, &want);
    size_t lo = 0, hi = t->nrows;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        const char *cell = tsv_cell(t, mid, (size_t)col);
        if (!*cell || !str_parse_u64(cell, &v)) v = 0xFFFFFFFFFFFFFFFFull; /* empty cells sort last */
        if (v < want) lo = mid + 1;
        else hi = mid;
    }
    *first = (u32)lo;
    *count = 0;
    while (lo < t->nrows && strcmp(tsv_cell(t, lo, (size_t)col), value) == 0) lo++, (*count)++;
}

void find_modules(Tables *ts, const char *arg, U32Vec *rows) {
    const Tsv *m = tables_get(ts, T_MODULES);
    int c_mod = tcol(m, "mod"), c_obj = tcol(m, "object"), c_src = tcol(m, "source"), c_path = tcol(m, "obj_path");
    rows->len = 0;
    u64 index;
    if (str_parse_u64(arg, &index) && !strchr(arg, 'x')) {
        for (size_t r = 0; r < m->nrows; r++)
            if (num(tsv_cell(m, r, (size_t)c_mod)) == index) vec_push(rows, (u32)r);
        return;
    }
    for (size_t r = 0; r < m->nrows; r++)
        if (str_ieq(tsv_cell(m, r, (size_t)c_obj), arg)) vec_push(rows, (u32)r);
    if (rows->len) return;
    for (size_t r = 0; r < m->nrows; r++)
        if (name_matches(arg, tsv_cell(m, r, (size_t)c_src)) || name_matches(arg, tsv_cell(m, r, (size_t)c_path)))
            vec_push(rows, (u32)r);
}

static void list_modules(Tables *ts, const U32Vec *rows) {
    const Tsv *m = tables_get(ts, T_MODULES);
    for (size_t i = 0; i < rows->len; i++)
        printf("  %5s  %-50s %s\n", tcell(m, rows->data[i], "mod"), tcell(m, rows->data[i], "object"),
               tcell(m, rows->data[i], "source"));
}

/* ---- func ------------------------------------------------------------------------------------------------------- */

static void find_functions(Tables *ts, const char *arg, U32Vec *rows) {
    const Tsv *f = tables_get(ts, T_FUNCTIONS);
    int c_va = tcol(f, "va"), c_size = tcol(f, "size"), c_name = tcol(f, "name"), c_mangled = tcol(f, "mangled");
    rows->len = 0;
    u64 va;
    if (str_iprefix(arg, "0x") && str_parse_u64(arg, &va)) {
        for (size_t r = 0; r < f->nrows; r++) {
            u64 start = num(tsv_cell(f, r, (size_t)c_va)), size = num(tsv_cell(f, r, (size_t)c_size));
            if (va == start || (va > start && va - start < size)) vec_push(rows, (u32)r);
        }
        return;
    }
    if (arg[0] == '?') {
        rows_where(f, c_mangled, arg, rows);
        return;
    }
    rows_where(f, c_name, arg, rows);
    if (rows->len) return;
    size_t n = strlen(arg);
    for (size_t r = 0; r < f->nrows; r++) {
        const char *name = tsv_cell(f, r, (size_t)c_name);
        size_t len = strlen(name);
        if (len > n + 2 && strcmp(name + len - n, arg) == 0 && name[len - n - 1] == ':' && name[len - n - 2] == ':')
            vec_push(rows, (u32)r);
    }
    if (rows->len) return;
    for (size_t r = 0; r < f->nrows; r++)
        if (name_matches(arg, tsv_cell(f, r, (size_t)c_name))) vec_push(rows, (u32)r);
}

static void list_functions(const Tsv *f, const U32Vec *rows) {
    for (size_t i = 0; i < rows->len && i < 200; i++) {
        u32 r = rows->data[i];
        printf("  %s %6s  %-5s  %s  (%s)\n", tcell(f, r, "va"), tcell(f, r, "size"), tcell(f, r, "kind"),
               tcell(f, r, "name"), tcell(f, r, "object"));
    }
    if (rows->len > 200) printf("  ... %zu more\n", rows->len - 200);
}

static void print_local(const Tsv *l, u32 r) {
    const char *kind = tcell(l, r, "kind"), *offset = tcell(l, r, "offset"), *reg = tcell(l, r, "register");
    int depth = (int)num(tcell(l, r, "depth"));
    char where[64] = "";
    i64 off = snum(offset);
    if (strcmp(kind, "bprel") == 0) snprintf(where, sizeof where, "[ebp%+lld]", (long long)off);
    else if (strcmp(kind, "regrel") == 0) snprintf(where, sizeof where, "[%s%+lld]", reg, (long long)off);
    else if (strcmp(kind, "register") == 0) snprintf(where, sizeof where, "%s", reg);
    else if (strcmp(kind, "framecookie") == 0) snprintf(where, sizeof where, "[%s%+lld]", reg, (long long)off);
    else if (*offset) snprintf(where, sizeof where, "+0x%04llX", (unsigned long long)off);
    else if (strcmp(kind, "ldata") == 0) snprintf(where, sizeof where, "%s", tcell(l, r, "va"));
    const char *decl = tcell(l, r, "decl");
    char extra[160] = "";
    if (strcmp(kind, "block") == 0)
        snprintf(extra, sizeof extra, "  // +0x%04llX..+0x%04llX", (unsigned long long)off,
                 (unsigned long long)(off + snum(tcell(l, r, "length"))));
    else if (strcmp(kind, "framecookie") == 0) snprintf(extra, sizeof extra, "frame cookie (%s)", tcell(l, r, "value"));
    else if (strcmp(kind, "callsite") == 0)
        snprintf(extra, sizeof extra, "indirect call: %s", tcell(l, r, "type_name"));
    else if (strcmp(tcell(l, r, "param"), "1") == 0) snprintf(extra, sizeof extra, "  // parameter");
    if (strcmp(kind, "ldata") == 0 && !*tcell(l, r, "name"))
        decl = "", snprintf(extra, sizeof extra, "data in the code (an RTC frame descriptor, a switch table)");
    printf("  %-11s %-12s %*s%s%s\n", kind, where, 2 * depth, "", decl, extra);
}

/* Fast lookup of thunks and vtables by target VA when printing multiple function cards (batched func, module --cards). */
typedef struct {
    u32 va;
    u32 row;
} VaRow;

typedef struct {
    VaRow *thunks;
    size_t nthunks;
    VaRow *vtables;
    size_t nvtables;
} CardIndex;

static int cmp_varow(const void *a, const void *b) {
    const VaRow *x = a, *y = b;
    if (x->va != y->va) return x->va < y->va ? -1 : 1;
    return x->row < y->row ? -1 : x->row > y->row ? 1 : 0;
}

static void card_index_build(Tables *ts, CardIndex *idx) {
    memset(idx, 0, sizeof *idx);
    const Tsv *th = tables_get(ts, T_THUNKS), *vt = tables_get(ts, T_VTABLES);
    int c_th = tcol(th, "target_va"), c_vt = tcol(vt, "target_va");
    idx->nthunks = th->nrows;
    idx->thunks = xmalloc((th->nrows ? th->nrows : 1) * sizeof *idx->thunks);
    for (size_t i = 0; i < th->nrows; i++) {
        idx->thunks[i].va = (u32)num(tsv_cell(th, i, (size_t)c_th));
        idx->thunks[i].row = (u32)i;
    }
    if (idx->nthunks > 1) qsort(idx->thunks, idx->nthunks, sizeof *idx->thunks, cmp_varow);

    idx->nvtables = vt->nrows;
    idx->vtables = xmalloc((vt->nrows ? vt->nrows : 1) * sizeof *idx->vtables);
    for (size_t i = 0; i < vt->nrows; i++) {
        idx->vtables[i].va = (u32)num(tsv_cell(vt, i, (size_t)c_vt));
        idx->vtables[i].row = (u32)i;
    }
    if (idx->nvtables > 1) qsort(idx->vtables, idx->nvtables, sizeof *idx->vtables, cmp_varow);
}

static void card_index_free(CardIndex *idx) {
    free(idx->thunks);
    free(idx->vtables);
    memset(idx, 0, sizeof *idx);
}

static void card_index_find(const VaRow *arr, size_t n, u32 va, U32Vec *out) {
    out->len = 0;
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (arr[mid].va < va) lo = mid + 1;
        else hi = mid;
    }
    while (lo < n && arr[lo].va == va) vec_push(out, arr[lo++].row);
}

static void func_card_indexed(Tables *ts, u32 r, const CardIndex *idx) {
    const Tsv *f = tables_get(ts, T_FUNCTIONS), *l = tables_get(ts, T_LOCALS), *ln = tables_get(ts, T_LINES);
    const Tsv *th = tables_get(ts, T_THUNKS), *vt = tables_get(ts, T_VTABLES);
    const char *va = tcell(f, r, "va");
    u32 va_num = (u32)num(va);
    printf("%s  %s\n", va, tcell(f, r, "name"));
    printf("  kind        %s%s%s\n", tcell(f, r, "kind"), *tcell(f, r, "thunk_kind") ? " " : "",
           tcell(f, r, "thunk_kind"));
    printf("  size        %s (contribution %s), rva %s\n", tcell(f, r, "size"),
           *tcell(f, r, "contrib_size") ? tcell(f, r, "contrib_size") : "none", tcell(f, r, "rva"));
    printf("  decorated   %s\n", tcell(f, r, "mangled"));
    printf("  signature   %s\n", tcell(f, r, "sig"));
    if (*tcell(f, r, "callconv"))
        printf("  type        %s %s, %s parameters%s%s\n", tcell(f, r, "type_hex"), tcell(f, r, "callconv"),
               tcell(f, r, "nparams"), *tcell(f, r, "method") ? ", " : "", tcell(f, r, "method"));
    printf("  module      %s %s\n", tcell(f, r, "mod"), tcell(f, r, "object"));
    const Tsv *m = tables_get(ts, T_MODULES);
    u64 mod = num(tcell(f, r, "mod"));
    if (mod < m->nrows) printf("  source      %s\n", tcell(m, mod, "source"));
    if (*tcell(f, r, "file"))
        printf("  lines       %s..%s in %s\n", tcell(f, r, "line"), tcell(f, r, "end_line"), tcell(f, r, "file"));
    if (*tcell(f, r, "frame_size"))
        printf("  frame       %s bytes, flags %s; debug start +%s, end +%s\n", tcell(f, r, "frame_size"),
               tcell(f, r, "frame_flags_hex"), tcell(f, r, "dbg_start"), tcell(f, r, "dbg_end"));
    /* calls reach it through the ILT; vtables may hold it */
    U32Vec hits = {0};
    if (idx) card_index_find(idx->thunks, idx->nthunks, va_num, &hits);
    else rows_where(th, tcol(th, "target_va"), va, &hits);
    for (size_t i = 0; i < hits.len; i++) printf("  ilt         %s\n", tcell(th, hits.data[i], "va"));
    hits.len = 0;
    if (idx) card_index_find(idx->vtables, idx->nvtables, va_num, &hits);
    else rows_where(vt, tcol(vt, "target_va"), va, &hits);
    for (size_t i = 0; i < hits.len && i < 20; i++)
        printf("  vtable      %s slot %s (%s%s%s)\n", tcell(vt, hits.data[i], "va"), tcell(vt, hits.data[i], "slot"),
               tcell(vt, hits.data[i], "class"), *tcell(vt, hits.data[i], "for_class") ? " for " : "",
               tcell(vt, hits.data[i], "for_class"));
    if (hits.len > 20) printf("  vtable      ... %zu more\n", hits.len - 20);
    vec_free(&hits);

    u32 first, n;
    group_rows(l, tcol(l, "func_va"), va, &first, &n);
    printf("locals (%u):\n", n);
    for (u32 i = first; i < first + n; i++) print_local(l, i);
    group_rows(ln, tcol(ln, "func_va"), va, &first, &n);
    printf("lines (%u):\n", n);
    const char *file = tcell(f, r, "file");
    for (u32 i = first; i < first + n; i++) {
        const char *lf = tcell(ln, i, "file");
        printf("  +0x%04llX  %s%s%s\n", (unsigned long long)num(tcell(ln, i, "offset")), tcell(ln, i, "line"),
               strcmp(lf, file) ? "  " : "", strcmp(lf, file) ? lf : "");
    }
}

int cmd_func(Tables *ts, int argc, char **argv) {
    if (argc <= 0) {
        fprintf(stderr, "usage: pdbx.exe func <0xVA|name|decorated name> [<0xVA|name> ...]\n");
        return 2;
    }
    const Tsv *f = tables_get(ts, T_FUNCTIONS);
    CardIndex idx;
    bool use_idx = argc > 1;
    if (use_idx) card_index_build(ts, &idx);
    U32Vec rows = {0};
    int rc = 0;
    bool printed = false;
    for (int i = 0; i < argc; i++) {
        find_functions(ts, argv[i], &rows);
        if (!rows.len) {
            fprintf(stderr, "pdbx: no function matches %s\n", argv[i]);
            rc = 1;
        } else if (rows.len == 1) {
            if (printed) printf("\n");
            func_card_indexed(ts, rows.data[0], use_idx ? &idx : NULL);
            printed = true;
        } else {
            if (printed) printf("\n");
            printf("%zu functions match %s:\n", rows.len, argv[i]);
            list_functions(f, &rows);
            printed = true;
        }
    }
    if (use_idx) card_index_free(&idx);
    vec_free(&rows);
    return rc;
}

/* ---- module ----------------------------------------------------------------------------------------------------- */

typedef struct {
    const Tsv *f;
    const char *source;
} LineOrder;

static LineOrder g_order;

static int cmp_by_line(const void *a, const void *b) {
    const Tsv *f = g_order.f;
    u32 x = *(const u32 *)a, y = *(const u32 *)b;
    const char *fx = tcell(f, x, "file"), *fy = tcell(f, y, "file");
    int ox = !*fx ? 2 : str_ieq(fx, g_order.source) ? 0 : 1, oy = !*fy ? 2 : str_ieq(fy, g_order.source) ? 0 : 1;
    if (ox != oy) return ox - oy;
    int c = str_icmp(fx, fy);
    if (c) return c;
    u64 lx = num(tcell(f, x, "line")), ly = num(tcell(f, y, "line"));
    if (lx != ly) return lx < ly ? -1 : 1;
    u64 vx = num(tcell(f, x, "va")), vy = num(tcell(f, y, "va"));
    return vx < vy ? -1 : vx > vy;
}

void module_functions_by_line(Tables *ts, u32 mod_row, U32Vec *rows) {
    const Tsv *m = tables_get(ts, T_MODULES), *f = tables_get(ts, T_FUNCTIONS);
    rows->len = 0;
    rows_where(f, tcol(f, "mod"), tcell(m, mod_row, "mod"), rows);
    size_t keep = 0;
    for (size_t i = 0; i < rows->len; i++)
        if (strcmp(tcell(f, rows->data[i], "kind"), "thunk") != 0) rows->data[keep++] = rows->data[i];
    rows->len = keep;
    g_order.f = f;
    g_order.source = tcell(m, mod_row, "source");
    qsort(rows->data, rows->len, sizeof *rows->data, cmp_by_line);
}

void module_globals(Tables *ts, const char *mod, U32Vec *rows) {
    const Tsv *g = tables_get(ts, T_GLOBALS);
    int c_mod = tcol(g, "mod"), c_cmod = tcol(g, "contrib_mod");
    rows->len = 0;
    for (size_t r = 0; r < g->nrows; r++) {
        const char *gm = tsv_cell(g, r, (size_t)c_mod);
        if (strcmp(gm, mod) == 0 || (strcmp(gm, "-1") == 0 && strcmp(tsv_cell(g, r, (size_t)c_cmod), mod) == 0))
            vec_push(rows, (u32)r);
    }
}

/* The files the module read, one line each: '>' marks the module's source, '*' a file this repository already has
 * under src/ (the original prefix mapped by config/paths.tsv; without the map no file is marked). */
static void module_files(Tables *ts, const char *mod, const char *source, U32Vec *rows) {
    const Tsv *t = tables_get(ts, T_FILES);
    PathMap map = {0};
    bool mapped = pathmap_load_default(&map);
    char *src = mapped ? sev2_path("src\\") : NULL;
    rows->len = 0;
    rows_where(t, tcol(t, "mod"), mod, rows);
    printf("files read (%zu): index, line entries, checksum, path; > the module's source, * in src/:\n", rows->len);
    for (size_t i = 0; i < rows->len; i++) {
        u32 k = rows->data[i];
        const char *file = tcell(t, k, "file"), *kind = tcell(t, k, "checksum_kind"), *hex = tcell(t, k, "checksum_hex");
        char sum[32];
        snprintf(sum, sizeof sum, "%s%s%.8s", kind, *hex ? ":" : "", hex);
        char *local = mapped ? pathmap_apply(&map, file) : NULL;
        bool have = local && src && str_iprefix(local, src) && fs_is_file(local);
        free(local);
        printf("  %c%c %3s %5s  %-12s %s\n", str_ieq(file, source) ? '>' : ' ', have ? '*' : ' ',
               tcell(t, k, "index"), tcell(t, k, "lines"), sum, file);
    }
    free(src);
    if (mapped) pathmap_free(&map);
}

static void module_card(Tables *ts, u32 r) {
    const Tsv *m = tables_get(ts, T_MODULES), *f = tables_get(ts, T_FUNCTIONS), *g = tables_get(ts, T_GLOBALS);
    const Tsv *c = tables_get(ts, T_CONTRIBS);
    const char *mod = tcell(m, r, "mod"), *source = tcell(m, r, "source");
    printf("module %s  %s\n", mod, tcell(m, r, "object"));
    printf("  obj_path    %s\n", tcell(m, r, "obj_path"));
    if (*tcell(m, r, "library")) printf("  library     %s\n", tcell(m, r, "library"));
    printf("  source      %s\n", source);
    printf("  cwd         %s\n", tcell(m, r, "cwd"));
    printf("  compiler    %s\n", tcell(m, r, "compiler"));
    printf("  versions    front end %s, back end %s; %s, %s, flags %s (%s)\n", tcell(m, r, "fe_ver"),
           tcell(m, r, "be_ver"), tcell(m, r, "language"), tcell(m, r, "machine"), tcell(m, r, "flags_hex"),
           tcell(m, r, "compiler_string"));
    printf("  module_pdb  %s\n", tcell(m, r, "module_pdb"));
    printf("  stream      %s (%s bytes of symbols, %s of C13 lines), %s files\n", tcell(m, r, "stream"),
           tcell(m, r, "sym_bytes"), tcell(m, r, "c13_bytes"), tcell(m, r, "nfiles"));
    printf("  cmd         %s\n", tcell(m, r, "cmd"));

    U32Vec rows = {0};
    rows_where(f, tcol(f, "mod"), mod, &rows);
    printf("functions by address (%zu):\n", rows.len);
    for (size_t i = 0; i < rows.len; i++) {
        u32 k = rows.data[i];
        printf("  %s %6s %6s %6s  %-5s %s\n", tcell(f, k, "va"), tcell(f, k, "size"), tcell(f, k, "contrib_size"),
               tcell(f, k, "line"), tcell(f, k, "kind"), tcell(f, k, "name"));
    }
    module_functions_by_line(ts, r, &rows);
    printf("functions by line (%zu; the module's source first, then headers):\n", rows.len);
    const char *last_file = NULL;
    for (size_t i = 0; i < rows.len; i++) {
        u32 k = rows.data[i];
        const char *file = tcell(f, k, "file");
        if (!last_file || strcmp(file, last_file) != 0) {
            printf("  %s\n", *file ? file : "(no line entries)");
            last_file = file;
        }
        printf("    %6s..%-6s %s %6s  %s\n", tcell(f, k, "line"), tcell(f, k, "end_line"), tcell(f, k, "va"),
               tcell(f, k, "size"), tcell(f, k, "name"));
    }
    module_globals(ts, mod, &rows);
    printf("globals (%zu):\n", rows.len);
    for (size_t i = 0; i < rows.len; i++) {
        u32 k = rows.data[i];
        printf("  %s %-7s %6s  %s%s%s\n", tcell(g, k, "va"), tcell(g, k, "kind"), tcell(g, k, "size"),
               tcell(g, k, "decl"), *tcell(g, k, "func_va") ? "  // in " : "", tcell(g, k, "func_va"));
    }
    rows.len = 0;
    rows_where(c, tcol(c, "mod"), mod, &rows);
    printf("contributions (%zu): va, size, section:offset, characteristics, data CRC, reloc CRC\n", rows.len);
    for (size_t i = 0; i < rows.len; i++) {
        u32 k = rows.data[i];
        printf("  %s %8s  %s:%s  %s  %s  %s\n", tcell(c, k, "va"), tcell(c, k, "size"), tcell(c, k, "section"),
               tcell(c, k, "offset_hex"), tcell(c, k, "characteristics_hex"), tcell(c, k, "data_crc_hex"),
               tcell(c, k, "reloc_crc_hex"));
    }
    module_files(ts, mod, source, &rows);
    vec_free(&rows);
}

int cmd_module(Tables *ts, int argc, char **argv) {
    const char *arg = NULL;
    bool cards = false;
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--cards") == 0) cards = true;
        else if (argv[i][0] == '-' && argv[i][1] == '-') {
            fprintf(stderr, "pdbx: module: unknown option %s\n", argv[i]);
            return 2;
        } else if (!arg) {
            arg = argv[i];
        } else {
            fprintf(stderr, "usage: pdbx.exe module <object|index|path substring> [--cards]\n");
            return 2;
        }
    }
    if (!arg) {
        fprintf(stderr, "usage: pdbx.exe module <object|index|path substring> [--cards]\n");
        return 2;
    }
    U32Vec rows = {0};
    find_modules(ts, arg, &rows);
    int rc = 0;
    if (!rows.len) {
        fprintf(stderr, "pdbx: no module matches %s\n", arg);
        rc = 1;
    } else if (rows.len == 1) {
        module_card(ts, rows.data[0]);
        if (cards) {
            U32Vec frows = {0};
            module_functions_by_line(ts, rows.data[0], &frows);
            CardIndex idx;
            card_index_build(ts, &idx);
            for (size_t i = 0; i < frows.len; i++) {
                printf("\n");
                func_card_indexed(ts, frows.data[i], &idx);
            }
            card_index_free(&idx);
            vec_free(&frows);
        }
    } else {
        printf("%zu modules match %s:\n", rows.len, arg);
        list_modules(ts, &rows);
    }
    vec_free(&rows);
    return rc;
}

/* ---- type ------------------------------------------------------------------------------------------------------- */

bool is_udt_kind(const char *kind) {
    return strcmp(kind, "class") == 0 || strcmp(kind, "structure") == 0 || strcmp(kind, "union") == 0 ||
           strcmp(kind, "enum") == 0 || strcmp(kind, "interface") == 0;
}

static const char *udt_keyword(const char *kind) {
    if (strcmp(kind, "structure") == 0) return "struct";
    return kind;
}

/* "0x%04X" keys: the type rows are in index order, so a TI is a row number away */
i64 type_row(const Tsv *t, const char *ti_hex) {
    u64 ti;
    if (!str_parse_u64(ti_hex, &ti) || !t->nrows) return -1;
    u64 first;
    if (!str_parse_u64(tsv_cell(t, 0, 0), &first) || ti < first || ti - first >= t->nrows) return -1;
    return (i64)(ti - first);
}

void udt_rows(Tables *ts, u32 r, bool declaration_order, U32Vec *rows) {
    const Tsv *t = tables_get(ts, T_TYPES), *mem = tables_get(ts, T_MEMBERS);
    u32 first, n;
    rows->len = 0;
    group_rows(mem, tcol(mem, "owner_ti_hex"), tcell(t, r, "ti_hex"), &first, &n);
    for (u32 i = first; i < first + n; i++) vec_push(rows, i);
    if (!declaration_order) return;
    /* each run of one method's overloads, reversed */
    for (size_t i = 0; i < rows->len;) {
        size_t j = i + 1;
        if (!strcmp(tcell(mem, rows->data[i], "kind"), "method"))
            while (j < rows->len && !strcmp(tcell(mem, rows->data[j], "kind"), "method") &&
                   !strcmp(tcell(mem, rows->data[j], "name"), tcell(mem, rows->data[i], "name")))
                j++;
        for (size_t a = i, b = j - 1; a < b; a++, b--) {
            u32 x = rows->data[a];
            rows->data[a] = rows->data[b], rows->data[b] = x;
        }
        i = j;
    }
}

u64 udt_member_size(const Tsv *t, const Tsv *mem, u32 mem_row) {
    const char *thex = tcell(mem, mem_row, "type_hex");
    i64 tr = type_row(t, thex);
    if (tr >= 0) {
        u64 sz = num(tcell(t, (size_t)tr, "size"));
        if (sz) return sz;
        if (strcmp(tcell(t, (size_t)tr, "fwdref"), "1") == 0) {
            i64 ctr = type_row(t, tcell(t, (size_t)tr, "complete_hex"));
            if (ctr >= 0) {
                sz = num(tcell(t, (size_t)ctr, "size"));
                if (sz) return sz;
            }
        }
    }
    u64 ti = num(thex);
    if (ti < 0x1000) {
        if (ti >= 0x0400) return 4; /* 32-bit pointer */
        u32 base = (u32)(ti & 0xFF);
        if (base == 0x10 || base == 0x20 || base == 0x30 || base == 0x68 || base == 0x69 || base == 0x70) return 1;
        if (base == 0x11 || base == 0x21 || base == 0x71 || base == 0x72 || base == 0x73) return 2;
        if (base == 0x12 || base == 0x22 || base == 0x40 || base == 0x74 || base == 0x75 || base == 0x08) return 4;
        if (base == 0x13 || base == 0x23 || base == 0x41 || base == 0x76 || base == 0x77) return 8;
    }
    return 1;
}

/* Partition [start, end) of `mrows` inside a union into one arm [start, e): consecutive bitfields sharing a storage
 * unit (same byte offset, same storage unit size, strictly increasing bitpos) or non-overlapping sequential fields
 * (offset >= arm_end) belong to the same anonymous struct arm. */
static size_t next_union_arm(const Tsv *t, const Tsv *mem, const U32Vec *mrows, size_t start, size_t end) {
    u32 r0 = mrows->data[start];
    u64 aoff = num(tcell(mem, r0, "offset"));
    u64 asz = udt_member_size(t, mem, r0);
    u64 aend = aoff + asz;
    bool last_bf = *tcell(mem, r0, "bitpos") != 0;
    u64 last_bf_off = last_bf ? aoff : UINT64_MAX;
    u64 last_bf_pos = last_bf ? num(tcell(mem, r0, "bitpos")) : 0;
    u64 last_bf_sz = last_bf ? asz : 0;

    size_t e = start + 1;
    while (e < end) {
        u32 re = mrows->data[e];
        u64 eo = num(tcell(mem, re, "offset"));
        u64 esz = udt_member_size(t, mem, re);
        bool ebf = *tcell(mem, re, "bitpos") != 0;
        u64 epos = ebf ? num(tcell(mem, re, "bitpos")) : 0;
        if (ebf && last_bf && eo == last_bf_off && esz == last_bf_sz && epos > last_bf_pos) {
            last_bf_pos = epos;
            if (eo + esz > aend) aend = eo + esz;
            e++;
        } else if (eo >= aend) {
            aend = eo + esz;
            last_bf = ebf;
            last_bf_off = ebf ? eo : UINT64_MAX;
            last_bf_pos = epos;
            last_bf_sz = ebf ? esz : 0;
            e++;
        } else {
            break;
        }
    }
    return e;
}

static void emit_union_arms(const Tsv *t, const Tsv *mem, const U32Vec *mrows, size_t start, size_t end, Writer *w,
                            int depth, UdtMemberEmitFn emit_one, void *ctx) {
    int in = 4 * depth;
    for (size_t a = start; a < end;) {
        size_t e = next_union_arm(t, mem, mrows, a, end);
        if (e - a > 1) {
            put_line(w, "%*sstruct {", in, "");
            for (size_t k = a; k < e; k++) emit_one(ctx, mrows->data[k], w, depth + 1);
            put_line(w, "%*s};", in, "");
        } else {
            emit_one(ctx, mrows->data[a], w, depth);
        }
        a = e;
    }
}

void udt_emit_member_run(const Tsv *t, const Tsv *mem, const U32Vec *mrows, bool in_union, Writer *w, int depth,
                         UdtMemberEmitFn emit_one, void *ctx) {
    if (!mrows->len) return;
    int in = 4 * depth;
    if (in_union) {
        emit_union_arms(t, mem, mrows, 0, mrows->len, w, depth, emit_one, ctx);
        return;
    }

    /* Suffix minimum offset lets us detect multi-field struct arms followed by an overlapping union arm. */
    u64 *min_after = xmalloc(mrows->len * sizeof *min_after);
    min_after[mrows->len - 1] = num(tcell(mem, mrows->data[mrows->len - 1], "offset"));
    for (size_t k = mrows->len - 1; k-- > 0;) {
        u64 o = num(tcell(mem, mrows->data[k], "offset"));
        min_after[k] = o < min_after[k + 1] ? o : min_after[k + 1];
    }

    for (size_t i = 0; i < mrows->len;) {
        u32 ri = mrows->data[i];
        u64 cur_off = num(tcell(mem, ri, "offset"));
        u64 cur_sz = udt_member_size(t, mem, ri);
        u64 max_end = cur_off + cur_sz;
        bool cur_bf = *tcell(mem, ri, "bitpos") != 0;
        u64 last_bf_off = cur_bf ? cur_off : UINT64_MAX;
        u64 last_bf_pos = cur_bf ? num(tcell(mem, ri, "bitpos")) : 0;
        u64 last_bf_sz = cur_bf ? cur_sz : 0;

        size_t j = i + 1;
        bool has_overlap = false;
        while (j < mrows->len) {
            u32 rj = mrows->data[j];
            u64 noff = num(tcell(mem, rj, "offset"));
            u64 nsz = udt_member_size(t, mem, rj);
            bool nbf = *tcell(mem, rj, "bitpos") != 0;
            u64 npos = nbf ? num(tcell(mem, rj, "bitpos")) : 0;
            if (nbf && last_bf_off != UINT64_MAX && noff == last_bf_off && nsz == last_bf_sz && npos > last_bf_pos) {
                last_bf_pos = npos;
                if (noff + nsz > max_end) max_end = noff + nsz;
                j++;
                continue;
            }
            if (noff < max_end) {
                has_overlap = true;
                if (noff + nsz > max_end) max_end = noff + nsz;
                last_bf_off = nbf ? noff : UINT64_MAX;
                last_bf_pos = npos;
                last_bf_sz = nbf ? nsz : 0;
                j++;
                continue;
            }
            if (min_after[j] < max_end) {
                if (noff + nsz > max_end) max_end = noff + nsz;
                last_bf_off = nbf ? noff : UINT64_MAX;
                last_bf_pos = npos;
                last_bf_sz = nbf ? nsz : 0;
                j++;
                continue;
            }
            break;
        }

        if (!has_overlap) {
            for (size_t k = i; k < j; k++) emit_one(ctx, mrows->data[k], w, depth);
        } else {
            put_line(w, "%*sunion {", in, "");
            emit_union_arms(t, mem, mrows, i, j, w, depth + 1, emit_one, ctx);
            put_line(w, "%*s};", in, "");
        }
        i = j;
    }
    free(min_after);
}

static void udt_emit_one_member(void *ctx, u32 k, Writer *w, int depth) {
    const Tsv *mem = ctx;
    int in = 4 * depth;
    u64 off = num(tcell(mem, k, "offset"));
    const char *decl = tcell(mem, k, "decl");
    if (*tcell(mem, k, "bitpos"))
        put_line(w, "%*s/* 0x%04llX:%s */ %s;", in, "", (unsigned long long)off, tcell(mem, k, "bitpos"), decl);
    else put_line(w, "%*s/* 0x%04llX */ %s;", in, "", (unsigned long long)off, decl);
}

void udt_write(Tables *ts, u32 r, Writer *w, int depth, const UdtOptions *opt) {
    const Tsv *t = tables_get(ts, T_TYPES), *mem = tables_get(ts, T_MEMBERS);
    const char *ti = tcell(t, r, "ti_hex"), *kind = tcell(t, r, "kind"), *name = tcell(t, r, "name");
    bool is_enum = strcmp(kind, "enum") == 0;
    bool is_union = strcmp(kind, "union") == 0;
    int in = 4 * depth;
    StrBuf sb = {0};
    sb_printf(&sb, "%*s// %s: %s bytes", in, "", ti, tcell(t, r, "size"));
    if (*tcell(t, r, "unique")) sb_printf(&sb, ", unique name %s", tcell(t, r, "unique"));
    sb_printf(&sb, ", property %s", tcell(t, r, "property_hex"));
    put_line(w, "%s", sb_cstr(&sb));
    sb_clear(&sb);
    U32Vec rows = {0};
    udt_rows(ts, r, opt && opt->declaration_order, &rows);
    /* the header: bases */
    if (opt && opt->short_name) {
        const char *last = name;
        for (const char *q = name; *q; q++)
            if (q[0] == ':' && q[1] == ':') last = q + 2;
        if (!strcmp(last, "<unnamed-tag>")) sb_printf(&sb, "%*s%s", in, "", udt_keyword(kind));
        else sb_printf(&sb, "%*s%s %s", in, "", udt_keyword(kind), last);
    } else {
        sb_printf(&sb, "%*s%s %s", in, "", udt_keyword(kind), name);
    }
    if (is_enum) {
        /* detail: "count=3 utype=0x0074 (int)" */
        const char *u = strstr(tcell(t, r, "detail"), "utype=");
        const char *open = u ? strchr(u, '(') : NULL;
        const char *close = open ? strrchr(open, ')') : NULL;
        if (close) sb_printf(&sb, " /* : %.*s */", (int)(close - open - 1), open + 1);
    }
    int nbases = 0;
    for (size_t i = 0; i < rows.len; i++) {
        const char *k = tcell(mem, rows.data[i], "kind");
        if (strcmp(k, "base") && strcmp(k, "vbase") && strcmp(k, "ivbase")) continue;
        if (!strcmp(k, "ivbase")) continue; /* indirect virtual bases are not written */
        sb_printf(&sb, "%s%s", nbases++ ? ", " : " : ", tcell(mem, rows.data[i], "decl"));
    }
    put_line(w, "%s {", sb_cstr(&sb));
    sb_free(&sb);
    for (size_t i = 0; i < rows.len; i++) {
        const char *k = tcell(mem, rows.data[i], "kind");
        if (!strcmp(k, "base") || !strcmp(k, "vbase") || !strcmp(k, "ivbase"))
            put_line(w, "%*s    // %s %s at %s%s", in, "", k, tcell(mem, rows.data[i], "name"),
                     tcell(mem, rows.data[i], "offset"),
                     !strcmp(k, "base") ? "" : " (vbptr offset; virtual base index in vtoff)");
    }
    const char *access = strcmp(kind, "class") == 0 ? "private" : "public";
    U32Vec pending_members = {0};
    for (size_t i = 0; i < rows.len; i++) {
        u32 k = rows.data[i];
        const char *mk = tcell(mem, k, "kind"), *attr = tcell(mem, k, "attr"), *decl = tcell(mem, k, "decl");
        if (!strcmp(mk, "base") || !strcmp(mk, "vbase") || !strcmp(mk, "ivbase")) continue;
        if (is_enum) {
            put_line(w, "%*s    %s,", in, "", decl);
            continue;
        }
        if (opt && opt->no_compgen && strstr(attr, "compgen") && (!strcmp(mk, "method") || !strcmp(mk, "onemethod")))
            continue;
        const char *acc = str_prefix(attr, "private") ? "private" : str_prefix(attr, "protected") ? "protected"
                          : str_prefix(attr, "public")  ? "public"
                                                         : NULL;
        if (acc && strcmp(acc, access) != 0) {
            if (pending_members.len) {
                udt_emit_member_run(t, mem, &pending_members, is_union, w, depth + 1, udt_emit_one_member,
                                    (void *)mem);
                pending_members.len = 0;
            }
            put_line(w, "%*s%s:", in, "", acc);
            access = acc;
        }
        if (!strcmp(mk, "member")) {
            vec_push(&pending_members, k);
            continue;
        }
        if (pending_members.len) {
            udt_emit_member_run(t, mem, &pending_members, is_union, w, depth + 1, udt_emit_one_member, (void *)mem);
            pending_members.len = 0;
        }
        bool hooked = !strcmp(mk, "method") || !strcmp(mk, "onemethod") || !strcmp(mk, "nested");
        if (hooked && opt && opt->hook && opt->hook(opt->ctx, w, k, depth + 1)) continue;
        if (!strcmp(mk, "vfptr")) {
            put_line(w, "%*s    /* 0x%04llX */ // vfptr (%s)", in, "", (unsigned long long)num(tcell(mem, k, "offset")),
                     tcell(mem, k, "type_name"));
        } else if (!strcmp(mk, "method") || !strcmp(mk, "onemethod")) {
            const char *vtoff = tcell(mem, k, "vtoff");
            if (*vtoff) put_line(w, "%*s    %s; // vtable +0x%02llX", in, "", decl, (unsigned long long)num(vtoff));
            else put_line(w, "%*s    %s;%s%s", in, "", decl, strstr(attr, "compgen") ? " // compiler-generated" : "",
                          strstr(attr, "pseudo") ? " // pseudo" : "");
        } else if (!strcmp(mk, "nested")) {
            const char *nt = tcell(mem, k, "type_hex");
            put_line(w, "%*s    %s; // %s", in, "", decl, nt);
        } else {
            put_line(w, "%*s    %s;", in, "", decl);
        }
    }
    if (pending_members.len) {
        udt_emit_member_run(t, mem, &pending_members, is_union, w, depth + 1, udt_emit_one_member, (void *)mem);
    }
    vec_free(&pending_members);
    put_line(w, "%*s};", in, "");
    vec_free(&rows);
}

static void print_udt(Tables *ts, u32 r) {
    Writer w = {{0}, 1};
    udt_write(ts, r, &w, 0, NULL);
    fwrite(w.out.data ? w.out.data : "", 1, w.out.len, stdout);
    sb_free(&w.out);
}

/* Parse a `key=0xHEX` field out of types.tsv `detail`. */
static bool detail_hex(const char *detail, const char *key, char *buf, size_t cap) {
    const char *p = strstr(detail, key);
    if (!p) return false;
    p += strlen(key);
    size_t n = 0;
    while (p[n] && p[n] != ' ' && p[n] != ',' && n + 1 < cap) buf[n] = p[n], n++;
    buf[n] = 0;
    return n > 0 && str_iprefix(buf, "0x");
}

/* Unwrap LF_MODIFIER / LF_ARRAY / LF_POINTER layers to the underlying types.tsv row (or -1). */
static i64 peel_type_row(const Tsv *t, const char *ti_hex, bool unwrap_ptr) {
    char cur[32];
    snprintf(cur, sizeof cur, "%s", ti_hex);
    int c_kind = tcol(t, "kind"), c_detail = tcol(t, "detail");
    for (int depth = 0; depth < 8; depth++) {
        i64 r = type_row(t, cur);
        if (r < 0) return -1;
        const char *kind = tsv_cell(t, (size_t)r, (size_t)c_kind);
        const char *detail = tsv_cell(t, (size_t)r, (size_t)c_detail);
        if (strcmp(kind, "modifier") == 0) {
            if (!detail_hex(detail, "type=", cur, sizeof cur)) return r;
        } else if (strcmp(kind, "array") == 0) {
            if (!detail_hex(detail, "elem=", cur, sizeof cur)) return r;
        } else if (unwrap_ptr && strcmp(kind, "pointer") == 0) {
            if (!detail_hex(detail, "pointee=", cur, sizeof cur)) return r;
        } else {
            return r;
        }
    }
    return type_row(t, cur);
}

static const char *last_component_name(const char *s) {
    const char *last = s;
    int angle = 0;
    for (const char *p = s; *p; p++) {
        if (*p == '<') angle++;
        else if (*p == '>' && angle) angle--;
        else if (!angle && p[0] == ':' && p[1] == ':') last = p + 2;
    }
    return last;
}

bool type_resolve_for_module(Tables *ts, const U32Vec *cands, u32 mod_row, u32 *chosen_out, char **evidence_out) {
    if (!cands || !cands->len) return false;
    if (cands->len == 1) {
        *chosen_out = cands->data[0];
        if (evidence_out) *evidence_out = xstrdup("only complete definition");
        return true;
    }
    const Tsv *m = tables_get(ts, T_MODULES), *t = tables_get(ts, T_TYPES);
    const Tsv *f = tables_get(ts, T_FUNCTIONS), *l = tables_get(ts, T_LOCALS), *mem = tables_get(ts, T_MEMBERS);
    const Tsv *g = tables_get(ts, T_GLOBALS);
    const char *mod_str = tcell(m, mod_row, "mod");
    const char *target_name = tcell(t, cands->data[0], "name");

    size_t nc = cands->len;
    U32Map cand_idx = {0}; /* types.tsv row -> 1-based index in cands */
    u64 *cand_size = xcalloc(nc, sizeof *cand_size);
    u32 *direct_loc = xcalloc(nc, sizeof *direct_loc);
    u32 *direct_glob = xcalloc(nc, sizeof *direct_glob);
    u32 *method_hits = xcalloc(nc, sizeof *method_hits);
    u32 *trans_direct = xcalloc(nc, sizeof *trans_direct);
    u32 *trans_span = xcalloc(nc, sizeof *trans_span);
    bool *alive = xmalloc(nc * sizeof *alive);
    for (size_t i = 0; i < nc; i++) {
        umap_set(&cand_idx, cands->data[i], i + 1);
        cand_size[i] = num(tcell(t, cands->data[i], "size"));
        alive[i] = true;
    }

    int c_kind = tcol(t, "kind"), c_fwd = tcol(t, "fwdref"), c_name = tcol(t, "name");
    U32Vec mod_udts = {0};
    U32Map mod_udt_seen = {0};
    /* Tier 1a: locals of every function in this module */
    U32Vec frows = {0};
    rows_where(f, tcol(f, "mod"), mod_str, &frows);
    int fl_fva = tcol(l, "func_va"), fl_type = tcol(l, "type_hex");
    int ff_kind = tcol(f, "kind"), ff_va = tcol(f, "va"), ff_cls = tcol(f, "class");
    int ff_type = tcol(f, "type_hex"), ff_name = tcol(f, "name");
    U32Vec cls_methods = {0};
    for (size_t i = 0; i < frows.len; i++) {
        u32 fr = frows.data[i];
        if (strcmp(tsv_cell(f, fr, (size_t)ff_kind), "thunk") == 0) continue;
        if (strcmp(tsv_cell(f, fr, (size_t)ff_cls), target_name) == 0) vec_push(&cls_methods, fr);
        u32 first = 0, count = 0;
        group_rows(l, fl_fva, tsv_cell(f, fr, (size_t)ff_va), &first, &count);
        for (u32 j = first; j < first + count; j++) {
            const char *lt = tsv_cell(l, j, (size_t)fl_type);
            if (!*lt) continue;
            i64 r = peel_type_row(t, lt, true);
            if (r < 0) continue;
            const u64 *ci = umap_get(&cand_idx, (u32)r);
            if (ci) direct_loc[*ci - 1]++;
            if (is_udt_kind(tsv_cell(t, (size_t)r, (size_t)c_kind)) &&
                strcmp(tsv_cell(t, (size_t)r, (size_t)c_fwd), "0") == 0) {
                bool ins;
                umap_put(&mod_udt_seen, (u32)r, &ins);
                if (ins) vec_push(&mod_udts, (u32)r);
            }
        }
    }

    /* Tier 1b: globals of this module */
    U32Vec grows = {0};
    module_globals(ts, mod_str, &grows);
    int fg_type = tcol(g, "type_hex");
    for (size_t i = 0; i < grows.len; i++) {
        const char *gt = tsv_cell(g, grows.data[i], (size_t)fg_type);
        if (!*gt) continue;
        i64 r = peel_type_row(t, gt, true);
        if (r < 0) continue;
        const u64 *ci = umap_get(&cand_idx, (u32)r);
        if (ci) direct_glob[*ci - 1]++;
        if (is_udt_kind(tsv_cell(t, (size_t)r, (size_t)c_kind)) &&
            strcmp(tsv_cell(t, (size_t)r, (size_t)c_fwd), "0") == 0) {
            bool ins;
            umap_put(&mod_udt_seen, (u32)r, &ins);
            if (ins) vec_push(&mod_udts, (u32)r);
        }
    }

    size_t best_direct = nc;
    u32 best_direct_n = 0;
    for (size_t i = 0; i < nc; i++) {
        u32 n = direct_loc[i] + direct_glob[i];
        if (n > 0 && n >= best_direct_n) {
            best_direct_n = n;
            best_direct = i;
        }
    }
    if (best_direct < nc) {
        *chosen_out = cands->data[best_direct];
        if (evidence_out) {
            StrBuf sb = {0};
            sb_puts(&sb, "from ");
            if (direct_loc[best_direct])
                sb_printf(&sb, "%u local%s", direct_loc[best_direct], direct_loc[best_direct] == 1 ? "" : "s");
            if (direct_loc[best_direct] && direct_glob[best_direct]) sb_puts(&sb, " and ");
            if (direct_glob[best_direct])
                sb_printf(&sb, "%u global%s", direct_glob[best_direct], direct_glob[best_direct] == 1 ? "" : "s");
            sb_puts(&sb, " in module");
            *evidence_out = sb_detach(&sb);
        }
        goto done;
    }

    /* Tier 2: methods of target_name defined in this module */
    int cm_owner = tcol(mem, "owner_ti_hex"), cm_kind = tcol(mem, "kind"), cm_type = tcol(mem, "type_hex");
    int cm_name = tcol(mem, "name"), cm_off = tcol(mem, "offset"), cm_bitpos = tcol(mem, "bitpos");
    if (cls_methods.len) {
        u32 max_m = 0, min_m = UINT32_MAX;
        for (size_t i = 0; i < nc; i++) {
            u32 first = 0, count = 0;
            group_rows(mem, cm_owner, tcell(t, cands->data[i], "ti_hex"), &first, &count);
            StrMap mkeys = {0};
            for (u32 j = first; j < first + count; j++) {
                const char *mk = tsv_cell(mem, j, (size_t)cm_kind);
                if (strcmp(mk, "method") != 0 && strcmp(mk, "onemethod") != 0) continue;
                char *k = xprintf("%s\t%s", tsv_cell(mem, j, (size_t)cm_type), tsv_cell(mem, j, (size_t)cm_name));
                smap_set(&mkeys, k, 1);
                free(k);
            }
            for (size_t k = 0; k < cls_methods.len; k++) {
                u32 fr = cls_methods.data[k];
                const char *last = last_component_name(tsv_cell(f, fr, (size_t)ff_name));
                char *key = xprintf("%s\t%s", tsv_cell(f, fr, (size_t)ff_type), last);
                if (smap_get(&mkeys, key)) method_hits[i]++;
                free(key);
            }
            smap_free(&mkeys);
            if (method_hits[i] > max_m) max_m = method_hits[i];
            if (method_hits[i] < min_m) min_m = method_hits[i];
        }
        if (max_m > min_m) {
            size_t nalive = 0, last_alive = 0;
            for (size_t i = 0; i < nc; i++) {
                alive[i] = (method_hits[i] == max_m);
                if (alive[i]) nalive++, last_alive = i;
            }
            if (nalive == 1) {
                *chosen_out = cands->data[last_alive];
                if (evidence_out) {
                    *evidence_out = xprintf("from %u of %zu class method%s in module", max_m, cls_methods.len,
                                            cls_methods.len == 1 ? "" : "s");
                }
                goto done;
            }
        }
    }

    /* Tier 3: transitive complete UDTs referenced by this module (direct member/base/nested or byte-span fit) */
    const char *span_enclosing = NULL;
    size_t qhead = 0, level_end = mod_udts.len;
    int depth = 0;
    while (qhead < mod_udts.len && depth < 3 && mod_udts.len < 512) {
        u32 ur = mod_udts.data[qhead++];
        u64 usize = num(tcell(t, ur, "size"));
        u32 first = 0, count = 0;
        group_rows(mem, cm_owner, tcell(t, ur, "ti_hex"), &first, &count);
        for (u32 j = first; j < first + count; j++) {
            const char *mk = tsv_cell(mem, j, (size_t)cm_kind);
            if (strcmp(mk, "member") != 0 && strcmp(mk, "base") != 0 && strcmp(mk, "vbase") != 0 &&
                strcmp(mk, "nested") != 0)
                continue;
            const char *mt = tsv_cell(mem, j, (size_t)cm_type);
            i64 mr = peel_type_row(t, mt, false);
            if (mr < 0) continue;
            const u64 *ci = umap_get(&cand_idx, (u32)mr);
            if (ci && alive[*ci - 1]) trans_direct[*ci - 1]++;
            if (is_udt_kind(tsv_cell(t, (size_t)mr, (size_t)c_kind))) {
                if (strcmp(tsv_cell(t, (size_t)mr, (size_t)c_fwd), "0") == 0) {
                    bool ins;
                    umap_put(&mod_udt_seen, (u32)mr, &ins);
                    if (ins && mod_udts.len < 512) vec_push(&mod_udts, (u32)mr);
                } else if ((strcmp(mk, "member") == 0 || strcmp(mk, "base") == 0) &&
                           !*tsv_cell(mem, j, (size_t)cm_bitpos) &&
                           strcmp(tsv_cell(t, (size_t)mr, (size_t)c_name), target_name) == 0 &&
                           strcmp(tcell(t, (size_t)type_row(t, mt), "kind"), "array") != 0 && usize > 0) {
                    u64 moff = num(tsv_cell(mem, j, (size_t)cm_off));
                    u64 next_off = usize;
                    for (u32 k = first; k < first + count; k++) {
                        const char *kk = tsv_cell(mem, k, (size_t)cm_kind);
                        if (strcmp(kk, "member") != 0 && strcmp(kk, "base") != 0) continue;
                        u64 koff = num(tsv_cell(mem, k, (size_t)cm_off));
                        if (koff > moff && koff < next_off) next_off = koff;
                    }
                    u64 span = next_off > moff ? next_off - moff : 0;
                    u32 nfit = 0, nnofit = 0;
                    for (size_t i = 0; i < nc; i++) {
                        if (!alive[i]) continue;
                        if (cand_size[i] > 0 && cand_size[i] <= span && span - cand_size[i] < 16) nfit++;
                        else nnofit++;
                    }
                    if (nfit > 0 && nnofit > 0) {
                        for (size_t i = 0; i < nc; i++) {
                            if (alive[i] && cand_size[i] > 0 && cand_size[i] <= span && span - cand_size[i] < 16)
                                trans_span[i]++;
                        }
                        if (!span_enclosing) span_enclosing = tcell(t, ur, "name");
                    }
                }
            }
        }
        if (qhead == level_end) {
            level_end = mod_udts.len;
            depth++;
        }
    }

    size_t best_td = nc;
    u32 best_td_n = 0;
    for (size_t i = 0; i < nc; i++) {
        if (alive[i] && trans_direct[i] > 0 && trans_direct[i] >= best_td_n) {
            best_td_n = trans_direct[i];
            best_td = i;
        }
    }
    if (best_td < nc) {
        *chosen_out = cands->data[best_td];
        if (evidence_out) *evidence_out = xprintf("from enclosing type%s in module", best_td_n == 1 ? "" : "s");
        goto done;
    }

    size_t best_ts = nc;
    u32 best_ts_n = 0;
    for (size_t i = 0; i < nc; i++) {
        if (alive[i] && trans_span[i] > 0 && trans_span[i] >= best_ts_n) {
            best_ts_n = trans_span[i];
            best_ts = i;
        }
    }
    if (best_ts < nc) {
        *chosen_out = cands->data[best_ts];
        if (evidence_out) {
            *evidence_out = xprintf("from member layout inside %s", span_enclosing ? span_enclosing : "enclosing type");
        }
        goto done;
    }

    /* Tier 4: fallback to latest merged among surviving candidates */
    size_t fallback = nc - 1;
    for (size_t i = nc; i-- > 0;) {
        if (alive[i]) {
            fallback = i;
            break;
        }
    }
    *chosen_out = cands->data[fallback];
    if (evidence_out) {
        *evidence_out = xprintf("no disambiguating symbol in module (%zu candidates; using latest merged)", nc);
    }

done:
    vec_free(&cls_methods);
    vec_free(&frows);
    vec_free(&grows);
    vec_free(&mod_udts);
    umap_free(&mod_udt_seen);
    umap_free(&cand_idx);
    free(cand_size);
    free(direct_loc);
    free(direct_glob);
    free(method_hits);
    free(trans_direct);
    free(trans_span);
    free(alive);
    return true;
}

int cmd_type(Tables *ts, int argc, char **argv) {
    const char *arg = NULL, *mod_arg = NULL;
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--module") == 0 && i + 1 < argc) {
            mod_arg = argv[++i];
        } else if (argv[i][0] == '-' && argv[i][1] == '-') {
            fprintf(stderr, "pdbx: type: unknown option %s\n", argv[i]);
            fprintf(stderr, "usage: pdbx.exe type <name|0xTI> [--module <object|index|path>]\n");
            return 2;
        } else if (!arg) {
            arg = argv[i];
        } else {
            fprintf(stderr, "usage: pdbx.exe type <name|0xTI> [--module <object|index|path>]\n");
            return 2;
        }
    }
    if (!arg) {
        fprintf(stderr, "usage: pdbx.exe type <name|0xTI> [--module <object|index|path>]\n");
        return 2;
    }
    u32 mod_row = 0;
    if (mod_arg) {
        U32Vec mrows = {0};
        find_modules(ts, mod_arg, &mrows);
        if (!mrows.len) {
            fprintf(stderr, "pdbx: no module matches %s\n", mod_arg);
            vec_free(&mrows);
            return 1;
        }
        if (mrows.len > 1) {
            printf("%zu modules match %s:\n", mrows.len, mod_arg);
            list_modules(ts, &mrows);
            vec_free(&mrows);
            return 1;
        }
        mod_row = mrows.data[0];
        vec_free(&mrows);
    }

    const Tsv *t = tables_get(ts, T_TYPES);
    int c_name = tcol(t, "name"), c_kind = tcol(t, "kind"), c_fwd = tcol(t, "fwdref"), c_unique = tcol(t, "unique");
    U32Vec rows = {0};
    if (str_iprefix(arg, "0x")) {
        i64 r = type_row(t, arg);
        if (r < 0) {
            u64 ti;
            if (str_parse_u64(arg, &ti) && ti < 0x1000) {
                fprintf(stderr, "pdbx: %s is a primitive type\n", arg);
                return 1;
            }
            fprintf(stderr, "pdbx: no type %s\n", arg);
            return 1;
        }
        const char *kind = tsv_cell(t, (size_t)r, (size_t)c_kind);
        if (!is_udt_kind(kind)) {
            printf("%s  %s  %s  size %s  %s\n", tcell(t, (size_t)r, "ti_hex"), kind, tcell(t, (size_t)r, "name"),
                   tcell(t, (size_t)r, "size"), tcell(t, (size_t)r, "detail"));
            return 0;
        }
        if (strcmp(tsv_cell(t, (size_t)r, (size_t)c_fwd), "1") == 0) {
            const char *complete = tcell(t, (size_t)r, "complete_hex");
            printf("// %s is a forward reference%s%s\n", arg,
                   *complete ? "; complete definition " : " with no complete definition", complete);
            if (!*complete) return 0;
            r = type_row(t, complete);
            if (r < 0) return 1;
        }
        /* every complete definition of that name */
        const char *key = *tsv_cell(t, (size_t)r, (size_t)c_unique) ? tsv_cell(t, (size_t)r, (size_t)c_unique)
                                                                     : tsv_cell(t, (size_t)r, (size_t)c_name);
        int c_key = *tsv_cell(t, (size_t)r, (size_t)c_unique) ? c_unique : c_name;
        for (size_t i = 0; i < t->nrows; i++)
            if (is_udt_kind(tsv_cell(t, i, (size_t)c_kind)) && strcmp(tsv_cell(t, i, (size_t)c_fwd), "0") == 0 &&
                strcmp(tsv_cell(t, i, (size_t)c_key), key) == 0)
                vec_push(&rows, (u32)i);
        if (rows.len > 1 && !mod_arg) {
            /* the index asked for first */
            for (size_t i = 0; i < rows.len; i++)
                if (rows.data[i] == (u32)r) rows.data[i] = rows.data[0], rows.data[0] = (u32)r;
        }
    } else {
        for (size_t i = 0; i < t->nrows; i++)
            if (is_udt_kind(tsv_cell(t, i, (size_t)c_kind)) && strcmp(tsv_cell(t, i, (size_t)c_fwd), "0") == 0 &&
                strcmp(tsv_cell(t, i, (size_t)c_name), arg) == 0)
                vec_push(&rows, (u32)i);
        if (!rows.len) {
            for (size_t i = 0; i < t->nrows; i++)
                if (is_udt_kind(tsv_cell(t, i, (size_t)c_kind)) && strcmp(tsv_cell(t, i, (size_t)c_name), arg) == 0) {
                    printf("// %s %s has only a forward reference (%s)\n", tsv_cell(t, i, (size_t)c_kind), arg,
                           tcell(t, i, "ti_hex"));
                    return 0;
                }
            U32Vec like = {0};
            for (size_t i = 0; i < t->nrows; i++)
                if (is_udt_kind(tsv_cell(t, i, (size_t)c_kind)) && strcmp(tsv_cell(t, i, (size_t)c_fwd), "0") == 0 &&
                    name_matches(arg, tsv_cell(t, i, (size_t)c_name)))
                    vec_push(&like, (u32)i);
            if (!like.len) {
                fprintf(stderr, "pdbx: no class, struct, union or enum matches %s\n", arg);
                return 1;
            }
            printf("%zu types match %s:\n", like.len, arg);
            for (size_t i = 0; i < like.len && i < 200; i++)
                printf("  %s  %-9s %6s  %s\n", tcell(t, like.data[i], "ti_hex"), tcell(t, like.data[i], "kind"),
                       tcell(t, like.data[i], "size"), tcell(t, like.data[i], "name"));
            if (like.len > 200) printf("  ... %zu more\n", like.len - 200);
            vec_free(&like);
            return 0;
        }
    }
    if (mod_arg && rows.len) {
        const Tsv *m = tables_get(ts, T_MODULES);
        u32 chosen = rows.data[0];
        char *ev = NULL;
        type_resolve_for_module(ts, &rows, mod_row, &chosen, &ev);
        printf("// module %s %s: %s (%s bytes; %s)\n", tcell(m, mod_row, "mod"), tcell(m, mod_row, "object"),
               tcell(t, chosen, "ti_hex"), tcell(t, chosen, "size"), ev ? ev : "");
        free(ev);
        print_udt(ts, chosen);
        vec_free(&rows);
        return 0;
    }
    if (rows.len > 1) {
        printf("// %zu complete definitions of %s (several layouts/type indexes across modules; use --module <object> "
               "to pick one module's layout):",
               rows.len, tcell(t, rows.data[0], "name"));
        for (size_t i = 0; i < rows.len; i++)
            printf(" %s (%s bytes)", tcell(t, rows.data[i], "ti_hex"), tcell(t, rows.data[i], "size"));
        printf("\n");
    }
    for (size_t i = 0; i < rows.len; i++) {
        if (i) printf("\n");
        print_udt(ts, rows.data[i]);
    }
    vec_free(&rows);
    return 0;
}

/* ---- find ------------------------------------------------------------------------------------------------------- */

#define FIND_CAP 300

int cmd_find(Tables *ts, const char *arg) {
    const Tsv *f = tables_get(ts, T_FUNCTIONS), *p = tables_get(ts, T_PUBLICS), *g = tables_get(ts, T_GLOBALS);
    const Tsv *t = tables_get(ts, T_TYPES);
    size_t total = 0, shown;
    U32Map fvas = {0};
    int c_name = tcol(f, "name"), c_mangled = tcol(f, "mangled"), c_va = tcol(f, "va");
    shown = 0;
    for (size_t r = 0; r < f->nrows; r++) {
        const char *name = tsv_cell(f, r, (size_t)c_name), *mangled = tsv_cell(f, r, (size_t)c_mangled);
        if (!name_matches(arg, name) && !(*mangled && name_matches(arg, mangled))) continue;
        u32 va = (u32)num(tsv_cell(f, r, (size_t)c_va));
        umap_set(&fvas, va, 1);
        total++;
        if (shown++ < FIND_CAP)
            printf("function  %s  %-5s %s  (%s)\n", tsv_cell(f, r, (size_t)c_va), tcell(f, r, "kind"), name,
                   tcell(f, r, "object"));
    }
    if (shown > FIND_CAP) printf("function  ... %zu more\n", shown - FIND_CAP);
    shown = 0;
    int p_name = tcol(p, "name"), p_und = tcol(p, "undecorated"), p_va = tcol(p, "va");
    for (size_t r = 0; r < p->nrows; r++) {
        const char *name = tsv_cell(p, r, (size_t)p_name), *und = tsv_cell(p, r, (size_t)p_und);
        if (!name_matches(arg, name) && !(*und && name_matches(arg, und))) continue;
        if (umap_get(&fvas, (u32)num(tsv_cell(p, r, (size_t)p_va)))) continue;
        total++;
        if (shown++ < FIND_CAP) printf("public    %s  %s  %s\n", tsv_cell(p, r, (size_t)p_va), name, und);
    }
    if (shown > FIND_CAP) printf("public    ... %zu more\n", shown - FIND_CAP);
    shown = 0;
    int g_name = tcol(g, "name");
    for (size_t r = 0; r < g->nrows; r++) {
        const char *name = tsv_cell(g, r, (size_t)g_name);
        if (!*name || !name_matches(arg, name)) continue;
        total++;
        if (shown++ < FIND_CAP)
            printf("global    %s  %-7s %s%s%s\n", tcell(g, r, "va"), tcell(g, r, "kind"), tcell(g, r, "decl"),
                   *tcell(g, r, "func_va") ? "  // in " : "", tcell(g, r, "func_va"));
    }
    if (shown > FIND_CAP) printf("global    ... %zu more\n", shown - FIND_CAP);
    shown = 0;
    int t_name = tcol(t, "name"), t_kind = tcol(t, "kind"), t_fwd = tcol(t, "fwdref");
    for (size_t r = 0; r < t->nrows; r++) {
        const char *kind = tsv_cell(t, r, (size_t)t_kind);
        if (!is_udt_kind(kind) || strcmp(tsv_cell(t, r, (size_t)t_fwd), "0") != 0) continue;
        if (!name_matches(arg, tsv_cell(t, r, (size_t)t_name))) continue;
        total++;
        if (shown++ < FIND_CAP)
            printf("type      %s  %-9s %6s  %s\n", tcell(t, r, "ti_hex"), kind, tcell(t, r, "size"),
                   tsv_cell(t, r, (size_t)t_name));
    }
    if (shown > FIND_CAP) printf("type      ... %zu more\n", shown - FIND_CAP);
    umap_free(&fvas);
    if (!total) {
        fprintf(stderr, "pdbx: nothing matches %s\n", arg);
        return 1;
    }
    return 0;
}
