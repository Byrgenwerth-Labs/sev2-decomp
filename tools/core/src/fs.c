/* Files and paths (fs.h). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "sev2/fs.h"
#include "sev2/str.h"
#include "sev2/win.h"

static bool fail(const char *what, const char *path) {
    return err_set("%s: %s: %s", path, what, win_error_text(GetLastError()));
}

bool fs_read(const char *path, u8 **data, size_t *size) {
    wchar_t *w = win_long_path(path);
    HANDLE h = CreateFileW(w, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE, NULL, OPEN_EXISTING,
                           FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    free(w);
    if (h == INVALID_HANDLE_VALUE) return fail("cannot open", path);
    LARGE_INTEGER len;
    if (!GetFileSizeEx(h, &len) || (u64)len.QuadPart >= SIZE_MAX) {
        CloseHandle(h);
        return fail("cannot get the size", path);
    }
    size_t n = (size_t)len.QuadPart;
    u8 *buf = xmalloc(n + 1);
    size_t done = 0;
    while (done < n) {
        DWORD chunk = n - done > (1u << 30) ? (1u << 30) : (DWORD)(n - done), got = 0;
        if (!ReadFile(h, buf + done, chunk, &got, NULL) || got == 0) {
            free(buf);
            CloseHandle(h);
            return fail("cannot read", path);
        }
        done += got;
    }
    CloseHandle(h);
    buf[n] = 0;
    *data = buf;
    *size = n;
    return true;
}

bool fs_read_text(const char *path, char **text_out, size_t *len_out, FsTextEncoding *enc_out) {
    u8 *data = NULL;
    size_t size = 0;
    if (!fs_read(path, &data, &size)) return false;
    FsTextEncoding enc = FS_TEXT_UTF8;
    char *text = NULL;
    size_t len = 0;
    if (size >= 2 && ((data[0] == 0xFF && data[1] == 0xFE) || (data[0] == 0xFE && data[1] == 0xFF))) {
        bool be = data[0] == 0xFE;
        enc = be ? FS_TEXT_UTF16BE : FS_TEXT_UTF16LE;
        size_t nunits = (size - 2) / 2;
        wchar_t *w = xmalloc((nunits + 1) * sizeof *w);
        for (size_t i = 0; i < nunits; i++) {
            u8 b0 = data[2 + i * 2], b1 = data[2 + i * 2 + 1];
            w[i] = (wchar_t)(be ? ((u16)b0 << 8 | b1) : ((u16)b1 << 8 | b0));
        }
        w[nunits] = 0;
        text = wide_to_utf8(w);
        len = strlen(text);
        free(w);
        free(data);
    } else if (size >= 3 && data[0] == 0xEF && data[1] == 0xBB && data[2] == 0xBF) {
        enc = FS_TEXT_UTF8_BOM;
        len = size - 3;
        memmove(data, data + 3, len);
        data[len] = 0;
        text = (char *)data;
    } else {
        text = (char *)data;
        len = size;
    }
    if (enc_out) *enc_out = enc;
    *text_out = text;
    if (len_out) *len_out = len;
    return true;
}

bool fs_write_atomic(const char *path, const void *data, size_t size) {
    char *tmp = xprintf("%s.tmp%lu", path, (unsigned long)GetCurrentProcessId());
    wchar_t *wtmp = win_long_path(tmp), *wpath = win_long_path(path);
    bool ok = false;
    HANDLE h = CreateFileW(wtmp, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        fail("cannot create", tmp);
        goto done;
    }
    const u8 *p = data;
    for (size_t done = 0; done < size;) {
        DWORD chunk = size - done > (1u << 30) ? (1u << 30) : (DWORD)(size - done), put = 0;
        if (!WriteFile(h, p + done, chunk, &put, NULL)) {
            fail("cannot write", tmp);
            CloseHandle(h);
            DeleteFileW(wtmp);
            goto done;
        }
        done += put;
    }
    CloseHandle(h);
    if (!MoveFileExW(wtmp, wpath, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        fail("cannot replace", path);
        DeleteFileW(wtmp);
        goto done;
    }
    ok = true;
done:
    free(wtmp);
    free(wpath);
    free(tmp);
    return ok;
}

static DWORD attributes(const char *path) {
    wchar_t *w = win_long_path(path);
    DWORD a = GetFileAttributesW(w);
    free(w);
    return a;
}

bool fs_exists(const char *path) { return attributes(path) != INVALID_FILE_ATTRIBUTES; }

bool fs_is_dir(const char *path) {
    DWORD a = attributes(path);
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
}

bool fs_is_file(const char *path) {
    DWORD a = attributes(path);
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

bool fs_mkdirs(const char *path) {
    if (fs_is_dir(path)) return true;
    char *parent = path_dirname(path);
    bool ok = !*parent || strcmp(parent, path) == 0 || fs_mkdirs(parent);
    free(parent);
    if (!ok) return false;
    wchar_t *w = win_long_path(path);
    ok = CreateDirectoryW(w, NULL) || GetLastError() == ERROR_ALREADY_EXISTS;
    free(w);
    return ok ? true : fail("cannot create the folder", path);
}

static bool file_info(const char *path, WIN32_FILE_ATTRIBUTE_DATA *info) {
    wchar_t *w = win_long_path(path);
    bool ok = GetFileAttributesExW(w, GetFileExInfoStandard, info);
    free(w);
    return ok ? true : fail("cannot stat", path);
}

bool fs_size(const char *path, u64 *size) {
    WIN32_FILE_ATTRIBUTE_DATA info;
    if (!file_info(path, &info)) return false;
    *size = (u64)info.nFileSizeHigh << 32 | info.nFileSizeLow;
    return true;
}

bool fs_mtime(const char *path, u64 *mtime) {
    WIN32_FILE_ATTRIBUTE_DATA info;
    if (!file_info(path, &info)) return false;
    *mtime = (u64)info.ftLastWriteTime.dwHighDateTime << 32 | info.ftLastWriteTime.dwLowDateTime;
    return true;
}

bool fs_stat(const char *path, u64 *size, u64 *mtime) {
    WIN32_FILE_ATTRIBUTE_DATA info;
    if (!file_info(path, &info)) return false;
    *size = (u64)info.nFileSizeHigh << 32 | info.nFileSizeLow;
    *mtime = (u64)info.ftLastWriteTime.dwHighDateTime << 32 | info.ftLastWriteTime.dwLowDateTime;
    return true;
}

/* The coarse system time (as of the last clock tick): never later than the stamp of a write that follows it, whether
 * the file system stamps with it or with the precise time. */
u64 fs_now(void) {
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    return (u64)ft.dwHighDateTime << 32 | ft.dwLowDateTime;
}

bool fs_remove(const char *path) {
    wchar_t *w = win_long_path(path);
    bool ok = DeleteFileW(w) || GetLastError() == ERROR_FILE_NOT_FOUND;
    free(w);
    return ok ? true : fail("cannot delete", path);
}

static bool list_into(const char *dir, StrList *out) {
    char *pattern = path_join(dir, "*");
    wchar_t *w = win_long_path(pattern);
    free(pattern);
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileExW(w, FindExInfoBasic, &fd, FindExSearchNameMatch, NULL, FIND_FIRST_EX_LARGE_FETCH);
    free(w);
    if (h == INVALID_HANDLE_VALUE) return fail("cannot list", dir);
    bool ok = true;
    do {
        if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
        char *name = wide_to_utf8(fd.cFileName);
        char *full = path_join(dir, name);
        free(name);
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            vec_push(out, full);
            continue;
        }
        /* a junction or symbolic link to a folder is not followed */
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) ok = list_into(full, out);
        free(full);
    } while (ok && FindNextFileW(h, &fd));
    FindClose(h);
    return ok;
}

static int cmp_str(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }

bool fs_list_files(const char *dir, StrList *out) {
    StrList files = {0};
    if (!list_into(dir, &files)) {
        strlist_free(&files);
        return false;
    }
    if (files.len) qsort(files.data, files.len, sizeof *files.data, cmp_str);
    *out = files;
    return true;
}

char *fs_cwd(void) {
    DWORD n = GetCurrentDirectoryW(0, NULL);
    wchar_t *w = xmalloc((size_t)n * sizeof *w);
    GetCurrentDirectoryW(n, w);
    char *s = wide_to_utf8(w);
    free(w);
    return s;
}

char *fs_abspath(const char *path) {
    wchar_t *w = utf8_to_wide(path);
    DWORD n = GetFullPathNameW(w, 0, NULL, NULL);
    wchar_t *full = xmalloc((size_t)(n ? n : 1) * sizeof *full);
    if (!n || !GetFullPathNameW(w, n, full, NULL)) full[0] = 0;
    char *s = wide_to_utf8(full);
    free(full);
    free(w);
    char *norm = path_normalise(*s ? s : path);
    free(s);
    return norm;
}

/* ---- paths ----------------------------------------------------------------------------------------------------- */

static bool is_sep(char c) { return c == '\\' || c == '/'; }

static bool has_drive(const char *p) {
    return ((p[0] | 0x20) >= 'a' && (p[0] | 0x20) <= 'z') && p[1] == ':';
}

bool path_is_absolute(const char *path) {
    return is_sep(path[0]) || (has_drive(path) && is_sep(path[2]));
}

char *path_normalise(const char *path) {
    StrBuf out = {0};
    const char *p = path;
    /* the fixed head: "\\server\share" (kept as one unit), "C:\", "C:", "\" */
    if (is_sep(p[0]) && is_sep(p[1])) {
        sb_puts(&out, "\\\\");
        p += 2;
        for (int part = 0; part < 2 && *p; part++) {
            while (*p && !is_sep(*p)) sb_putc(&out, *p++);
            while (is_sep(*p)) p++;
            if (part == 0 || *p) sb_putc(&out, '\\');
        }
    } else {
        if (has_drive(p)) {
            sb_append(&out, p, 2);
            p += 2;
        }
        if (is_sep(*p)) {
            sb_putc(&out, '\\');
            while (is_sep(*p)) p++;
        }
    }
    size_t head = out.len;
    bool rooted = head > 0 && out.data[head - 1] == '\\';
    /* the components, each '\'-terminated in out while being built */
    while (*p) {
        const char *end = p;
        while (*end && !is_sep(*end)) end++;
        size_t n = (size_t)(end - p);
        if (n == 1 && p[0] == '.') {
            /* dropped */
        } else if (n == 2 && p[0] == '.' && p[1] == '.') {
            /* the previous component, if there is one that is not itself ".." */
            size_t last = out.len;
            if (last > head) {
                size_t start = last - 1; /* out ends with '\' */
                while (start > head && out.data[start - 1] != '\\') start--;
                bool dotdot = last - start == 3 && memcmp(out.data + start, "..\\", 3) == 0;
                if (!dotdot) {
                    out.len = start;
                    out.data[out.len] = 0;
                } else {
                    sb_puts(&out, "..\\");
                }
            } else if (!rooted) {
                sb_puts(&out, "..\\");
            }
        } else if (n) {
            sb_append(&out, p, n);
            sb_putc(&out, '\\');
        }
        p = end;
        while (is_sep(*p)) p++;
    }
    /* drop the separator that closes the last component (not the root's) */
    if (out.len > head && out.data[out.len - 1] == '\\') out.data[--out.len] = 0;
    if (!out.len) sb_putc(&out, '.');
    return sb_detach(&out);
}

char *path_join(const char *dir, const char *name) {
    if (path_is_absolute(name) || !*dir) return path_normalise(name);
    char *s = xprintf("%s\\%s", dir, name);
    char *norm = path_normalise(s);
    free(s);
    return norm;
}

const char *path_basename(const char *path) {
    const char *base = path;
    for (const char *p = path; *p; p++)
        if (is_sep(*p) || (p == path + 1 && *p == ':')) base = p + 1;
    return base;
}

char *path_dirname(const char *path) {
    const char *base = path_basename(path);
    const char *end = base;
    /* keep the root's separator ("C:\x" -> "C:\", "\x" -> "\") */
    while (end > path && is_sep(end[-1]) && !(end - 1 == path || (end - 1 == path + 2 && has_drive(path)))) end--;
    return xstrndup(path, (size_t)(end - path));
}

const char *path_ext(const char *path) {
    const char *base = path_basename(path);
    const char *dot = strrchr(base, '.');
    return dot && dot != base ? dot : base + strlen(base);
}
