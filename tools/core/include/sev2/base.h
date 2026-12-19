/* Base types, checked allocation, the error convention and the tools' entry point.
 *
 * Errors: a function that can fail returns false (or NULL) and records one message for the calling thread with
 * err_set; the caller reads it with err_msg, adds context with err_prefix or reports it. Messages name what caused
 * them: "<file>: offset 0x1234: <what>". Running out of memory is not an error a caller handles: the x* allocators
 * print a message and exit with code 3. */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

#define COUNTOF(a) (sizeof(a) / sizeof((a)[0]))

/* ---- checked allocation: never NULL ---------------------------------------------------------------------------- */
void *xmalloc(size_t size);
void *xcalloc(size_t count, size_t size);
void *xrealloc(void *p, size_t size);
char *xstrdup(const char *s);
char *xstrndup(const char *s, size_t n); /* at most n bytes of s, NUL-terminated */
char *xprintf(const char *fmt, ...);     /* an allocated, formatted string */

/* ---- errors ---------------------------------------------------------------------------------------------------- */
bool err_set(const char *fmt, ...);         /* records the message; returns false, for `return err_set(...)` */
void err_prefix(const char *fmt, ...);      /* prepends "<formatted>: " to the current message */
const char *err_msg(void);                  /* the last message ("" if none) */
_Noreturn void fatal(const char *fmt, ...); /* prints "error: <message>" to stderr and exits with 1 */

/* ---- entry point ------------------------------------------------------------------------------------------------
 * A tool writes `static int run(int argc, char **argv)` and SEV2_MAIN(run). The arguments arrive in UTF-8, the
 * console prints UTF-8, and a crash ends the process without a Windows error dialog. */
int sev2_start(int argc, wchar_t **wargv, int (*run)(int argc, char **argv));
#define SEV2_MAIN(run)                                                                                            \
    int wmain(int argc, wchar_t **argv) { return sev2_start(argc, argv, run); }
