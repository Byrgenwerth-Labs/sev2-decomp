/* Checked allocation, the per-thread error message, the entry point and the growable-array helper. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "sev2/base.h"
#include "sev2/vec.h"
#include "sev2/win.h"

static _Noreturn void out_of_memory(size_t size) {
    fprintf(stderr, "error: out of memory (%zu bytes)\n", size);
    exit(3);
}

void *xmalloc(size_t size) {
    void *p = malloc(size ? size : 1);
    if (!p) out_of_memory(size);
    return p;
}

void *xcalloc(size_t count, size_t size) {
    void *p = calloc(count ? count : 1, size ? size : 1);
    if (!p) out_of_memory(count * size);
    return p;
}

void *xrealloc(void *p, size_t size) {
    void *q = realloc(p, size ? size : 1);
    if (!q) out_of_memory(size);
    return q;
}

char *xstrndup(const char *s, size_t n) {
    size_t len = strnlen(s, n);
    char *d = xmalloc(len + 1);
    memcpy(d, s, len);
    d[len] = 0;
    return d;
}

char *xstrdup(const char *s) { return xstrndup(s, SIZE_MAX); }

static char *vformat(const char *fmt, va_list ap) {
    va_list ap2;
    va_copy(ap2, ap);
    int n = vsnprintf(NULL, 0, fmt, ap2);
    va_end(ap2);
    if (n < 0) n = 0;
    char *s = xmalloc((size_t)n + 1);
    vsnprintf(s, (size_t)n + 1, fmt, ap);
    return s;
}

char *xprintf(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    char *s = vformat(fmt, ap);
    va_end(ap);
    return s;
}

/* ---- errors ---------------------------------------------------------------------------------------------------- */

static __declspec(thread) char *g_err;

bool err_set(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    char *s = vformat(fmt, ap);
    va_end(ap);
    free(g_err);
    g_err = s;
    return false;
}

void err_prefix(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    char *prefix = vformat(fmt, ap);
    va_end(ap);
    char *s = xprintf("%s: %s", prefix, g_err ? g_err : "");
    free(prefix);
    free(g_err);
    g_err = s;
}

const char *err_msg(void) { return g_err ? g_err : ""; }

_Noreturn void fatal(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    char *s = vformat(fmt, ap);
    va_end(ap);
    fflush(stdout);
    fprintf(stderr, "error: %s\n", s);
    exit(1);
}

/* ---- entry point ----------------------------------------------------------------------------------------------- */

int sev2_start(int argc, wchar_t **wargv, int (*run)(int argc, char **argv)) {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
    SetConsoleOutputCP(CP_UTF8);
    char **argv = xcalloc((size_t)argc + 1, sizeof *argv);
    for (int i = 0; i < argc; i++) argv[i] = wide_to_utf8(wargv[i]);
    int rc = run(argc, argv);
    fflush(stdout);
    fflush(stderr);
    return rc;
}

/* ---- growable arrays ------------------------------------------------------------------------------------------- */

void vec_reserve_(void **data, size_t *cap, size_t need, size_t elem) {
    if (need <= *cap) return;
    size_t n = *cap ? *cap : 8;
    while (n < need) {
        if (n > SIZE_MAX / 2 / elem) out_of_memory(SIZE_MAX);
        n *= 2;
    }
    *data = xrealloc(*data, n * elem);
    *cap = n;
}

void strlist_free(StrList *list) {
    for (size_t i = 0; i < list->len; i++) free(list->data[i]);
    vec_free(list);
}
