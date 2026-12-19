/* The lookups: func, module, type and find, over the tables of build/pdb/. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pdbx.h"
#include "sev2/fs.h"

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

int cmd_func(Tables *ts, const char *arg) {
    (void)ts, (void)arg;
    return 2;
}
int cmd_module(Tables *ts, const char *arg) {
    (void)ts, (void)arg;
    return 2;
}
int cmd_type(Tables *ts, const char *arg) {
    (void)ts, (void)arg;
    return 2;
}
int cmd_find(Tables *ts, const char *arg) {
    (void)ts, (void)arg;
    return 2;
}
int cmd_skeleton(Tables *ts, const char *arg) {
    (void)ts, (void)arg;
    return 2;
}
