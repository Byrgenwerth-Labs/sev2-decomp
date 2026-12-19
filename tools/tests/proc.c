/* Processes: the test runs itself as the child (--child-*), with an explicit environment, a working directory,
 * an exit code, interleaved stdout/stderr and a timeout. */
#include <stdlib.h>
#include <windows.h>
#include <shellapi.h>

#include "sev2/fs.h"
#include "sev2/proc.h"
#include "sev2/win.h"
#include "test.h"

static int child(const char *mode) {
    if (strcmp(mode, "--child-env") == 0) {
        char value[64];
        DWORD n = GetEnvironmentVariableA("SEV2_TEST_VAR", value, sizeof value);
        DWORD path = GetEnvironmentVariableA("PATH", NULL, 0);
        char *cwd = fs_cwd();
        printf("var=%s path=%s cwd=%s\n", n ? value : "(unset)", path ? "set" : "unset", path_basename(cwd));
        fflush(stdout);
        fprintf(stderr, "to stderr\n");
        free(cwd);
        return 7;
    }
    if (strcmp(mode, "--child-sleep") == 0) {
        Sleep(30000);
        return 0;
    }
    return 99;
}

static char *self_path(void) {
    wchar_t w[MAX_PATH];
    GetModuleFileNameW(NULL, w, MAX_PATH);
    return wide_to_utf8(w);
}

static int run(int argc, char **argv) {
    if (argc == 2) exit(child(argv[1])); /* the child bypasses TEST_MAIN: its exit code is the point */
    char *self = self_path();
    char sysroot[MAX_PATH];
    GetEnvironmentVariableA("SystemRoot", sysroot, sizeof sysroot);
    char *sysvar = xprintf("SystemRoot=%s", sysroot);
    const char *env[] = {"SEV2_TEST_VAR=hello world", sysvar, NULL};

    StrBuf cmd = {0};
    proc_quote(&cmd, self);
    proc_quote(&cmd, "--child-env");
    char *windir = path_dirname(self); /* the tests folder: its basename is "tests" */
    ProcSpec spec = {self, cmd.data, windir, env, 20000};
    ProcResult r;
    REQUIRE(proc_run(&spec, &r));
    CHECK(!r.timed_out);
    CHECK_U64(r.exit_code, 7);
    CHECK_STR(r.output, "var=hello world path=unset cwd=tests\r\nto stderr\r\n");
    proc_result_free(&r);

    /* the time limit kills the child */
    sb_clear(&cmd);
    proc_quote(&cmd, self);
    proc_quote(&cmd, "--child-sleep");
    ProcSpec slow = {self, cmd.data, NULL, NULL, 300};
    ULONGLONG start = GetTickCount64();
    REQUIRE(proc_run(&slow, &r));
    CHECK(r.timed_out);
    CHECK(GetTickCount64() - start < 10000);
    proc_result_free(&r);

    ProcSpec missing = {"Z:\\no\\such\\program.exe", "program.exe", NULL, NULL, 0};
    CHECK(!proc_run(&missing, &r));
    CHECK(strstr(err_msg(), "cannot start Z:\\no\\such\\program.exe") != NULL);

    /* quoting as CommandLineToArgvW reads it back */
    StrBuf q = {0};
    proc_quote(&q, "plain");
    proc_quote(&q, "two words");
    proc_quote(&q, "tail\\");
    proc_quote(&q, "with \"quote\" and \\\\\"");
    proc_quote(&q, "C:\\dir with space\\");
    proc_quote(&q, "");
    CHECK_STR(q.data, "plain \"two words\" tail\\ \"with \\\"quote\\\" and \\\\\\\\\\\"\" \"C:\\dir with space\\\\\" \"\"");
    wchar_t *wq = utf8_to_wide(q.data);
    int n = 0;
    wchar_t **args = CommandLineToArgvW(wq, &n);
    CHECK(n == 6);
    if (n == 6) {
        char *a3 = wide_to_utf8(args[3]), *a4 = wide_to_utf8(args[4]), *a5 = wide_to_utf8(args[5]);
        CHECK_STR(a3, "with \"quote\" and \\\\\"");
        CHECK_STR(a4, "C:\\dir with space\\");
        CHECK_STR(a5, "");
        free(a3);
        free(a4);
        free(a5);
    }
    LocalFree(args);
    free(wq);
    sb_free(&q);

    sb_free(&cmd);
    free(windir);
    free(sysvar);
    free(self);
    return 0;
}

TEST_MAIN(run)
