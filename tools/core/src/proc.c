/* Running a process with captured output and a time limit (proc.h). */
#include <stdlib.h>
#include <string.h>
#include <wctype.h>
#include <windows.h>

#include "sev2/proc.h"
#include "sev2/win.h"

void proc_quote(StrBuf *cmd, const char *arg) {
    if (cmd->len) sb_putc(cmd, ' ');
    if (*arg && !strpbrk(arg, " \t\n\v\"")) {
        sb_puts(cmd, arg);
        return;
    }
    /* backslashes are literal except before a '"': then each one is doubled */
    sb_putc(cmd, '"');
    for (const char *p = arg;; p++) {
        size_t slashes = 0;
        while (*p == '\\') {
            slashes++;
            p++;
        }
        if (!*p) {
            for (size_t i = 0; i < slashes * 2; i++) sb_putc(cmd, '\\');
            break;
        }
        if (*p == '"') {
            for (size_t i = 0; i < slashes * 2 + 1; i++) sb_putc(cmd, '\\');
        } else {
            for (size_t i = 0; i < slashes; i++) sb_putc(cmd, '\\');
        }
        sb_putc(cmd, *p);
    }
    sb_putc(cmd, '"');
}

static int cmp_env_name(const void *a, const void *b) {
    const wchar_t *x = *(const wchar_t *const *)a, *y = *(const wchar_t *const *)b;
    for (;; x++, y++) {
        wchar_t cx = *x == L'=' ? 0 : towupper(*x), cy = *y == L'=' ? 0 : towupper(*y);
        if (cx != cy || !cx) return (int)cx - (int)cy;
    }
}

/* The environment block CreateProcessW takes: "NAME=value\0...\0\0", sorted by name, case-insensitively. */
static wchar_t *env_block(const char *const *env) {
    size_t n = 0;
    while (env[n]) n++;
    wchar_t **vars = xcalloc(n ? n : 1, sizeof *vars);
    size_t total = 2;
    for (size_t i = 0; i < n; i++) {
        vars[i] = utf8_to_wide(env[i]);
        total += wcslen(vars[i]) + 1;
    }
    qsort(vars, n, sizeof *vars, cmp_env_name);
    wchar_t *block = xcalloc(total, sizeof *block), *p = block;
    for (size_t i = 0; i < n; i++) {
        size_t len = wcslen(vars[i]) + 1;
        memcpy(p, vars[i], len * sizeof *p);
        p += len;
        free(vars[i]);
    }
    free(vars);
    return block;
}

/* Reads what the pipe holds now, without blocking. */
static void drain(HANDLE pipe, StrBuf *out) {
    for (;;) {
        DWORD avail = 0;
        if (!PeekNamedPipe(pipe, NULL, 0, NULL, &avail, NULL) || avail == 0) return;
        char buf[65536];
        DWORD got = 0;
        if (!ReadFile(pipe, buf, avail < sizeof buf ? avail : (DWORD)sizeof buf, &got, NULL) || got == 0) return;
        sb_append(out, buf, got);
    }
}

bool proc_run(const ProcSpec *spec, ProcResult *out) {
    memset(out, 0, sizeof *out);
    SECURITY_ATTRIBUTES sa = {sizeof sa, NULL, TRUE};
    HANDLE rd, wr;
    if (!CreatePipe(&rd, &wr, &sa, 1 << 20)) return err_set("cannot create a pipe: %s", win_error_text(GetLastError()));
    SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
    HANDLE nul = CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, OPEN_EXISTING, 0, NULL);

    /* only the three standard handles are inherited */
    HANDLE inherit[2] = {wr, nul};
    SIZE_T attr_size = 0;
    InitializeProcThreadAttributeList(NULL, 1, 0, &attr_size);
    LPPROC_THREAD_ATTRIBUTE_LIST attrs = xmalloc(attr_size);
    InitializeProcThreadAttributeList(attrs, 1, 0, &attr_size);
    UpdateProcThreadAttribute(attrs, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, inherit,
                              nul == INVALID_HANDLE_VALUE ? sizeof(HANDLE) : sizeof inherit, NULL, NULL);
    STARTUPINFOEXW si = {0};
    si.StartupInfo.cb = sizeof si;
    si.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
    si.StartupInfo.hStdInput = nul;
    si.StartupInfo.hStdOutput = wr;
    si.StartupInfo.hStdError = wr;
    si.lpAttributeList = attrs;

    wchar_t *wprogram = spec->program ? utf8_to_wide(spec->program) : NULL;
    wchar_t *wcmd = utf8_to_wide(spec->cmdline);
    wchar_t *wcwd = spec->cwd ? utf8_to_wide(spec->cwd) : NULL;
    wchar_t *wenv = spec->env ? env_block(spec->env) : NULL;
    HANDLE job = CreateJobObjectW(NULL, NULL);
    PROCESS_INFORMATION pi = {0};
    BOOL started = CreateProcessW(wprogram, wcmd, NULL, NULL, TRUE,
                                  CREATE_SUSPENDED | CREATE_NO_WINDOW | CREATE_UNICODE_ENVIRONMENT |
                                      EXTENDED_STARTUPINFO_PRESENT,
                                  wenv, wcwd, &si.StartupInfo, &pi);
    DWORD start_error = GetLastError();
    free(wprogram);
    free(wcmd);
    free(wcwd);
    free(wenv);
    DeleteProcThreadAttributeList(attrs);
    free(attrs);
    CloseHandle(wr);
    if (nul != INVALID_HANDLE_VALUE) CloseHandle(nul);
    if (!started) {
        CloseHandle(rd);
        if (job) CloseHandle(job);
        return err_set("cannot start %s: %s", spec->program ? spec->program : spec->cmdline,
                       win_error_text(start_error));
    }
    if (job) AssignProcessToJobObject(job, pi.hProcess);
    ResumeThread(pi.hThread);
    CloseHandle(pi.hThread);

    StrBuf output = {0};
    ULONGLONG deadline = spec->timeout_ms ? GetTickCount64() + spec->timeout_ms : 0;
    for (;;) {
        drain(rd, &output);
        if (WaitForSingleObject(pi.hProcess, 10) == WAIT_OBJECT_0) break;
        if (deadline && GetTickCount64() >= deadline) {
            if (!job || !TerminateJobObject(job, 1)) TerminateProcess(pi.hProcess, 1);
            WaitForSingleObject(pi.hProcess, 5000);
            out->timed_out = true;
            break;
        }
    }
    drain(rd, &output);
    DWORD code = 0;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hProcess);
    CloseHandle(rd);
    if (job) CloseHandle(job);
    out->exit_code = code;
    out->output_len = output.len;
    out->output = sb_detach(&output);
    return true;
}

void proc_result_free(ProcResult *r) {
    free(r->output);
    memset(r, 0, sizeof *r);
}
