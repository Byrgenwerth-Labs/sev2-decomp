/* Running a process with a given command line, working directory and environment, its stdout and stderr captured
 * together (in the order the child wrote them, as one pipe), with a time limit.
 *
 * The child and everything it starts run in a job object: on timeout the whole tree is killed. Grandchildren that
 * outlive the child (mspdbsrv.exe) do not hold up proc_run: it stops reading once the child has exited and the pipe
 * has nothing more to give. */
#pragma once
#include "base.h"
#include "str.h"

typedef struct {
    const char *program;    /* the executable's path; NULL: the first token of cmdline, searched on OUR PATH */
    const char *cmdline;    /* the whole command line, program name first (quote with proc_quote) */
    const char *cwd;        /* working directory; NULL: ours */
    const char *const *env; /* "NAME=value" strings, NULL-terminated: the child's whole environment; NULL: ours.
                               Give SystemRoot, and TEMP/TMP, to anything that needs them (cl.exe and link.exe do) */
    u32 timeout_ms;         /* 0: no limit */
} ProcSpec;

typedef struct {
    char *output; /* stdout and stderr, NUL-terminated (never NULL after a successful proc_run) */
    size_t output_len;
    u32 exit_code; /* the process's exit code (an NTSTATUS such as 0xC0000005 after a crash) */
    bool timed_out; /* killed at the time limit; exit_code is then meaningless */
} ProcResult;

/* false only when the process could not be started (err_msg says why). */
bool proc_run(const ProcSpec *spec, ProcResult *out);
void proc_result_free(ProcResult *r);

/* Appends arg to a command line, quoted as CommandLineToArgvW and the CRT read it back, after a space unless the
 * line is empty. */
void proc_quote(StrBuf *cmdline, const char *arg);
