/* match.exe's deps records: the text format and its reader, and when a record is current (the command line, the
 * working directory, each file's size and time, a file changed during the compile). No target needed. */
#include <ctype.h>
#include <stdlib.h>
#include <windows.h>

#include "match.h"
#include "sev2/fs.h"
#include "sev2/win.h"
#include "test.h"

static char *write_file(const char *dir, const char *name, const char *text) {
    char *path = path_join(dir, name);
    CHECK(fs_write_atomic(path, text, strlen(text)));
    return path;
}

static bool set_mtime(const char *path, u64 t) {
    wchar_t *w = win_long_path(path);
    HANDLE h = CreateFileW(w, FILE_WRITE_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
    free(w);
    if (h == INVALID_HANDLE_VALUE) return false;
    FILETIME ft = {(DWORD)t, (DWORD)(t >> 32)};
    BOOL ok = SetFileTime(h, NULL, NULL, &ft);
    CloseHandle(h);
    return ok != 0;
}

static int test_format(void) {
    Deps d;
    deps_init(&d, "cl.exe -Od \"-DX=\\\"Y\\\"\" a.cpp", "E:\\w");
    Deps parsed;
    const char text[] = "cmd\tcl.exe -c x.cpp\r\n"
                        "cwd\tE:\\Work Dir\n"
                        "\n"
                        "file\tE:\\Src\\A.h\t12\t134000000000000000\n"
                        "file\te:\\src\\a.h\t99\t1\n" /* the same file again: the first record stays */
                        "file\tE:\\src\\.\\b.h\t0\t0\n";
    REQUIRE(deps_parse(text, "t", &parsed));
    CHECK_STR(parsed.cmd, "cl.exe -c x.cpp");
    CHECK_STR(parsed.cwd, "E:\\Work Dir");
    CHECK_U64(parsed.files.len, 2);
    if (parsed.files.len == 2) {
        CHECK_STR(parsed.files.data[0].path, "e:\\src\\a.h");
        CHECK_U64(parsed.files.data[0].size, 12);
        CHECK_U64(parsed.files.data[0].mtime, 134000000000000000ull);
        CHECK_STR(parsed.files.data[1].path, "e:\\src\\b.h");
        CHECK_U64(parsed.files.data[1].mtime, 0);
    }
    /* format, then parse again: the same record */
    char *again = deps_format(&parsed);
    CHECK_STR(again, "cmd\tcl.exe -c x.cpp\ncwd\tE:\\Work Dir\n"
                     "file\te:\\src\\a.h\t12\t134000000000000000\nfile\te:\\src\\b.h\t0\t0\n");
    Deps back;
    if (deps_parse(again, "again", &back)) {
        CHECK_STR(back.cmd, parsed.cmd);
        CHECK_U64(back.files.len, parsed.files.len);
        deps_free(&back);
    } else {
        CHECK(!"the formatted record parses");
    }
    free(again);
    deps_free(&parsed);
    char *text_d = deps_format(&d);
    CHECK_STR(text_d, "cmd\tcl.exe -Od \"-DX=\\\"Y\\\"\" a.cpp\ncwd\tE:\\w\n");
    free(text_d);
    deps_free(&d);

    /* not records */
    static const char *const bad[] = {
        "cwd\tE:\\w\nfile\tE:\\a.h\t1\t2\n",                      /* no cmd */
        "cmd\tcl\nfile\tE:\\a.h\t1\t2\n",                         /* no cwd */
        "cmd\tcl\ncwd\tE:\\w\nfile\tE:\\a.h\t1\n",                /* a file without its time */
        "cmd\tcl\ncwd\tE:\\w\nfile\tE:\\a.h\tx\t2\n",             /* a size that is not a number */
        "cmd\tcl\ncwd\tE:\\w\nfile\tE:\\a.h\n",                   /* the old pch.deps form */
        "cmd\tcl\ncwd\tE:\\w\ncmd\tcl\n",                         /* two command lines */
        "cmd\tcl\ncwd\tE:\\w\nwhat\tE:\\a.h\n",                   /* an unknown record */
    };
    for (size_t i = 0; i < COUNTOF(bad); i++) {
        Deps x;
        bool ok = deps_parse(bad[i], "bad", &x);
        if (ok) {
            fprintf(stderr, "bad record %zu parsed\n", i);
            deps_free(&x);
        }
        CHECK(!ok);
    }
    Deps x;
    CHECK(!deps_parse("cmd\tcl\ncwd\tE:\\w\nfile\tE:\\a.h\n", "bad.deps", &x));
    CHECK(strstr(err_msg(), "bad.deps:3") != NULL);
    return 0;
}

static int test_current(const char *dir) {
    REQUIRE(fs_mkdirs(dir));
    char *a = write_file(dir, "a.h", "int a;\n");
    char *b = write_file(dir, "B.h", "int b;\n");
    const u64 T1 = 133000000000000000ull, T2 = 133000000010000000ull;
    REQUIRE(set_mtime(a, T1) && set_mtime(b, T1));

    Deps d;
    deps_init(&d, "cl -c x.cpp", dir);
    deps_add(&d, a, UINT64_MAX);
    deps_add(&d, b, UINT64_MAX);
    char *b_upper = xstrdup(b);
    for (char *p = b_upper; *p; p++) *p = (char)toupper((unsigned char)*p);
    deps_add(&d, b_upper, UINT64_MAX); /* the same file: listed once */
    free(b_upper);
    CHECK_U64(d.files.len, 2);
    CHECK_U64(d.files.data[0].size, 7);
    CHECK_U64(d.files.data[0].mtime, T1);
    CHECK(str_suffix(d.files.data[1].path, "\\b.h")); /* lower case */

    CHECK(deps_current(&d, "cl -c x.cpp", dir));
    CHECK(!deps_current(&d, "cl -c y.cpp", dir));
    CHECK(strstr(err_msg(), "command line") != NULL);
    CHECK(!deps_current(&d, "cl -c x.cpp", "E:\\elsewhere"));
    CHECK(strstr(err_msg(), "working directory") != NULL);

    /* written and read back: still current */
    char *path = path_join(dir, "x.deps");
    REQUIRE(deps_write(&d, path));
    Deps r;
    REQUIRE(deps_read(path, &r));
    CHECK(deps_current(&r, "cl -c x.cpp", dir));
    deps_free(&r);

    /* a newer time, then the old one again */
    REQUIRE(set_mtime(a, T2));
    CHECK(!deps_current(&d, "cl -c x.cpp", dir));
    CHECK(strstr(err_msg(), "a.h changed") != NULL);
    /* an older time counts as a change too (a file put back from elsewhere) */
    REQUIRE(set_mtime(a, T1 - 10000000));
    CHECK(!deps_current(&d, "cl -c x.cpp", dir));
    REQUIRE(set_mtime(a, T1));
    CHECK(deps_current(&d, "cl -c x.cpp", dir));

    /* another size at the same time */
    free(write_file(dir, "a.h", "int a, aa;\n"));
    REQUIRE(set_mtime(a, T1));
    CHECK(!deps_current(&d, "cl -c x.cpp", dir));
    free(write_file(dir, "a.h", "int a;\n"));
    REQUIRE(set_mtime(a, T1));
    CHECK(deps_current(&d, "cl -c x.cpp", dir));

    /* a file that is gone */
    REQUIRE(fs_remove(b));
    CHECK(!deps_current(&d, "cl -c x.cpp", dir));
    CHECK(strstr(err_msg(), "b.h is gone") != NULL);
    deps_free(&d);

    /* a file changed at or after the compile's start is recorded as changed; so is one that cannot be read */
    deps_init(&d, "cl", dir);
    deps_add(&d, a, T1);
    deps_add(&d, b, UINT64_MAX);
    CHECK_U64(d.files.data[0].mtime, 0);
    CHECK_U64(d.files.data[1].mtime, 0);
    CHECK(!deps_current(&d, "cl", dir));
    deps_free(&d);
    deps_init(&d, "cl", dir);
    deps_add(&d, a, T1 + 1);
    CHECK_U64(d.files.data[0].mtime, T1);
    CHECK(deps_current(&d, "cl", dir));
    deps_free(&d);

    /* a deps file that is missing or not a record */
    CHECK(!deps_read(b, &r));
    free(write_file(dir, "x.deps", "file\tE:\\a.h\n"));
    CHECK(!deps_read(path, &r));

    fs_remove(a);
    fs_remove(path);
    free(path);
    free(a);
    free(b);
    return 0;
}

static int run_tests(int argc, char **argv) {
    (void)argc;
    (void)argv;
    int rc = test_format();
    if (rc) return rc;
    return test_current("build\\tmp\\test_match_deps");
}

TEST_MAIN(run_tests)
