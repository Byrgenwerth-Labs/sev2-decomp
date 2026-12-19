/* TSV tables (docs/pdb-tables.md): UTF-8, LF line ends, a header line "# col1<TAB>col2...", then one line per row
 * with exactly as many cells as columns.
 *
 * Escaping: a cell never holds a tab or a line break. The writer stores '\' as "\\", TAB as "\t", LF as "\n" and
 * CR as "\r"; the reader turns them back (and fails on any other '\' sequence). Text without those four characters
 * is stored unchanged. An empty cell means "not known". */
#pragma once
#include "base.h"
#include "str.h"

typedef struct {
    StrBuf buf;
    size_t ncols, col; /* columns, and cells written in the current row */
} TsvWriter;

void tsv_begin(TsvWriter *w, const char *const *columns, size_t ncols); /* writes the header line */
void tsv_str(TsvWriter *w, const char *s);                              /* NULL writes an empty cell */
void tsv_fmt(TsvWriter *w, const char *fmt, ...);                       /* formatted, then escaped */
void tsv_u64(TsvWriter *w, u64 v);                                      /* decimal */
void tsv_i64(TsvWriter *w, i64 v);
void tsv_hex32(TsvWriter *w, u32 v);                                    /* "0x%08X" (addresses) */
void tsv_end_row(TsvWriter *w);                                         /* the row must be complete */
bool tsv_save(TsvWriter *w, const char *path);                          /* atomic; frees the writer */
void tsv_writer_free(TsvWriter *w);

typedef struct {
    size_t ncols, nrows;
    char **columns; /* ncols names */
    char **cells;   /* nrows * ncols cells, row-major, unescaped */
    char *text;     /* the storage the names and cells point into */
} Tsv;

/* Errors name the file and line: "build/pdb/functions.tsv:12: 9 cells, the header has 10". */
bool tsv_parse(Tsv *t, const char *text, size_t len, const char *source);
bool tsv_load(Tsv *t, const char *path);
int tsv_col(const Tsv *t, const char *name); /* the column's index, or -1 */
const char *tsv_cell(const Tsv *t, size_t row, size_t col);
void tsv_free(Tsv *t);
