/* A minimal test harness: CHECK* macros count failures and report file:line; TEST_MAIN runs a test function and
 * turns the count into the exit code (0 pass, 1 fail; a test returns TEST_SKIP, 77, when its input is missing). */
#pragma once
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#include "sev2/base.h"

#define TEST_SKIP 77

static int g_test_failures;

static inline void test_fail(const char *file, int line, const char *what) {
    fprintf(stderr, "%s:%d: CHECK failed: %s\n", file, line, what);
    g_test_failures++;
}

#define CHECK(cond) ((cond) ? (void)0 : test_fail(__FILE__, __LINE__, #cond))

#define CHECK_U64(actual, expected)                                                                              \
    do {                                                                                                          \
        u64 a_ = (u64)(actual), e_ = (u64)(expected);                                                             \
        if (a_ != e_) {                                                                                           \
            fprintf(stderr, "%s:%d: %s is 0x%" PRIX64 ", expected 0x%" PRIX64 "\n", __FILE__, __LINE__, #actual,  \
                    a_, e_);                                                                                      \
            g_test_failures++;                                                                                    \
        }                                                                                                         \
    } while (0)

#define CHECK_STR(actual, expected)                                                                              \
    do {                                                                                                          \
        const char *a_ = (actual), *e_ = (expected);                                                              \
        if (!a_ || strcmp(a_, e_) != 0) {                                                                         \
            fprintf(stderr, "%s:%d: %s is \"%s\", expected \"%s\"\n", __FILE__, __LINE__, #actual,                \
                    a_ ? a_ : "(null)", e_);                                                                      \
            g_test_failures++;                                                                                    \
        }                                                                                                         \
    } while (0)

/* A check that must hold for the rest of the test to make sense: reports and returns 1. */
#define REQUIRE(cond)                                                                                             \
    do {                                                                                                          \
        if (!(cond)) {                                                                                            \
            test_fail(__FILE__, __LINE__, #cond);                                                                 \
            fprintf(stderr, "  (last error: %s)\n", err_msg());                                                   \
            return 1;                                                                                             \
        }                                                                                                         \
    } while (0)

#define TEST_MAIN(fn)                                                                                             \
    static int test_run_(int argc, char **argv) {                                                                \
        int rc = fn(argc, argv);                                                                                  \
        if (rc == TEST_SKIP) return TEST_SKIP;                                                                    \
        if (rc || g_test_failures) {                                                                              \
            fprintf(stderr, "FAILED (%d checks)\n", g_test_failures);                                            \
            return 1;                                                                                             \
        }                                                                                                         \
        printf("passed\n");                                                                                       \
        return 0;                                                                                                 \
    }                                                                                                             \
    SEV2_MAIN(test_run_)
