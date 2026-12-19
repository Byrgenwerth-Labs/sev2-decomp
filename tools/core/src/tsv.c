/* TSV writer and reader (tsv.h). */
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

#include "sev2/fs.h"
#include "sev2/tsv.h"

/* ---- writing --------------------------------------------------------------------------------------------------- */

static void put_escaped(StrBuf *sb, const char *s) {
    for (; *s; s++) {
        switch (*s) {
        case '\\': sb_puts(sb, "\\\\"); break;
        case '\t': sb_puts(sb, "\\t"); break;
        case '\n': sb_puts(sb, "\\n"); break;
        case '\r': sb_puts(sb, "\\r"); break;
        default: sb_putc(sb, *s); break;
        }
    }
}

static void begin_cell(TsvWriter *w) {
    if (w->col >= w->ncols) fatal("tsv: row has more than %zu cells", w->ncols);
    if (w->col++) sb_putc(&w->buf, '\t');
}

void tsv_begin(TsvWriter *w, const char *const *columns, size_t ncols) {
    memset(w, 0, sizeof *w);
    w->ncols = ncols;
    sb_puts(&w->buf, "# ");
    for (size_t i = 0; i < ncols; i++) {
        if (i) sb_putc(&w->buf, '\t');
        put_escaped(&w->buf, columns[i]);
    }
    sb_putc(&w->buf, '\n');
}

void tsv_str(TsvWriter *w, const char *s) {
    begin_cell(w);
    if (s) put_escaped(&w->buf, s);
}

void tsv_fmt(TsvWriter *w, const char *fmt, ...) {
    StrBuf cell = {0};
    va_list ap;
    va_start(ap, fmt);
    sb_vprintf(&cell, fmt, ap);
    va_end(ap);
    tsv_str(w, sb_cstr(&cell));
    sb_free(&cell);
}

void tsv_u64(TsvWriter *w, u64 v) {
    begin_cell(w);
    sb_printf(&w->buf, "%llu", (unsigned long long)v);
}

void tsv_i64(TsvWriter *w, i64 v) {
    begin_cell(w);
    sb_printf(&w->buf, "%lld", (long long)v);
}

void tsv_hex32(TsvWriter *w, u32 v) {
    begin_cell(w);
    sb_printf(&w->buf, "0x%08X", v);
}

void tsv_end_row(TsvWriter *w) {
    if (w->col != w->ncols) fatal("tsv: row has %zu cells, the header has %zu", w->col, w->ncols);
    sb_putc(&w->buf, '\n');
    w->col = 0;
}

bool tsv_save(TsvWriter *w, const char *path) {
    bool ok = fs_write_atomic(path, w->buf.data, w->buf.len);
    tsv_writer_free(w);
    return ok;
}

void tsv_writer_free(TsvWriter *w) { sb_free(&w->buf); }

/* ---- reading --------------------------------------------------------------------------------------------------- */

/* Unescapes s in place (the result is never longer); false on a bad '\' sequence. */
static bool unescape(char *s) {
    char *out = s;
    for (; *s; s++) {
        if (*s != '\\') {
            *out++ = *s;
            continue;
        }
        switch (*++s) {
        case '\\': *out++ = '\\'; break;
        case 't': *out++ = '\t'; break;
        case 'n': *out++ = '\n'; break;
        case 'r': *out++ = '\r'; break;
        default: return false;
        }
    }
    *out = 0;
    return true;
}

/* Splits line (NUL-terminated, no line end) at tabs, unescaping each field, into cells. */
static bool split_line(char *line, StrList *cells, const char *source, size_t lineno) {
    cells->len = 0;
    for (char *field = line;;) {
        char *tab = strchr(field, '\t');
        if (tab) *tab = 0;
        if (!unescape(field)) return err_set("%s:%zu: bad '\\' escape in a cell", source, lineno);
        vec_push(cells, field);
        if (!tab) return true;
        field = tab + 1;
    }
}

bool tsv_parse(Tsv *t, const char *text, size_t len, const char *source) {
    memset(t, 0, sizeof *t);
    t->text = xmalloc(len + 1);
    memcpy(t->text, text, len);
    t->text[len] = 0;
    StrList cells = {0};
    VEC(char *) all = {0};
    size_t lineno = 0;
    bool ok = true;
    for (char *line = t->text; ok && *line;) {
        char *nl = strchr(line, '\n');
        char *next = nl ? nl + 1 : line + strlen(line);
        if (nl) *nl = 0;
        size_t n = strlen(line);
        if (n && line[n - 1] == '\r') line[n - 1] = 0;
        lineno++;
        if (lineno == 1) {
            if (strncmp(line, "# ", 2) != 0) {
                ok = err_set("%s:1: the header line does not start with \"# \"", source);
                break;
            }
            ok = split_line(line + 2, &cells, source, lineno);
            if (!ok) break;
            t->ncols = cells.len;
            t->columns = xmalloc(cells.len * sizeof *t->columns);
            memcpy(t->columns, cells.data, cells.len * sizeof *t->columns);
        } else {
            ok = split_line(line, &cells, source, lineno);
            if (ok && cells.len != t->ncols)
                ok = err_set("%s:%zu: %zu cells, the header has %zu", source, lineno, cells.len, t->ncols);
            for (size_t i = 0; ok && i < cells.len; i++) vec_push(&all, cells.data[i]);
            t->nrows++;
        }
        line = next;
    }
    if (ok && lineno == 0) ok = err_set("%s: empty file (no header line)", source);
    vec_free(&cells);
    t->cells = all.data;
    if (!ok) tsv_free(t);
    return ok;
}

bool tsv_load(Tsv *t, const char *path) {
    u8 *data;
    size_t size;
    if (!fs_read(path, &data, &size)) return false;
    bool ok = tsv_parse(t, (const char *)data, size, path);
    free(data);
    return ok;
}

int tsv_col(const Tsv *t, const char *name) {
    for (size_t i = 0; i < t->ncols; i++)
        if (strcmp(t->columns[i], name) == 0) return (int)i;
    return -1;
}

const char *tsv_cell(const Tsv *t, size_t row, size_t col) { return t->cells[row * t->ncols + col]; }

void tsv_free(Tsv *t) {
    free(t->columns);
    free(t->cells);
    free(t->text);
    memset(t, 0, sizeof *t);
}
