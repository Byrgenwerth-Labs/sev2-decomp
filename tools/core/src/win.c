/* UTF-8 <-> UTF-16 and Win32 error texts (win.h). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "sev2/fs.h"
#include "sev2/win.h"

wchar_t *utf8_to_wide(const char *s) {
    int n = MultiByteToWideChar(CP_UTF8, 0, s, -1, NULL, 0);
    wchar_t *w = xmalloc((size_t)n * sizeof *w);
    MultiByteToWideChar(CP_UTF8, 0, s, -1, w, n);
    return w;
}

char *wide_to_utf8(const wchar_t *s) {
    int n = WideCharToMultiByte(CP_UTF8, 0, s, -1, NULL, 0, NULL, NULL);
    char *u = xmalloc((size_t)n);
    WideCharToMultiByte(CP_UTF8, 0, s, -1, u, n, NULL, NULL);
    return u;
}

static bool is_sep(char c) { return c == '\\' || c == '/'; }

wchar_t *win_long_path(const char *path) {
    bool drive = ((path[0] | 0x20) >= 'a' && (path[0] | 0x20) <= 'z') && path[1] == ':' && is_sep(path[2]);
    bool unc = is_sep(path[0]) && is_sep(path[1]);
    if (strncmp(path, "\\\\?\\", 4) == 0 || !(drive || unc)) return utf8_to_wide(path);
    /* Windows does not normalise a \\?\ path: no '/', ".", ".." or doubled separators may remain */
    char *norm = path_normalise(path);
    char *s = norm[0] == '\\' ? xprintf("\\\\?\\UNC\\%s", norm + 2) : xprintf("\\\\?\\%s", norm);
    wchar_t *w = utf8_to_wide(s);
    free(s);
    free(norm);
    return w;
}

const char *win_error_text(u32 code) {
    static __declspec(thread) char buf[512];
    wchar_t msg[400];
    DWORD n = FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, code, 0, msg,
                             (DWORD)COUNTOF(msg), NULL);
    while (n && (msg[n - 1] == L'\r' || msg[n - 1] == L'\n' || msg[n - 1] == L'.')) n--;
    msg[n] = 0;
    char *u = wide_to_utf8(msg);
    snprintf(buf, sizeof buf, "%s (code %lu)", n ? u : "unknown error", (unsigned long)code);
    free(u);
    return buf;
}
