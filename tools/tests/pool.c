/* The thread pool: every item worked on once, handed back in order on the calling thread, no more threads at once
 * than asked, no item started past the window; and the one-thread form, work then done item by item. */
#include <stdlib.h>
#include <windows.h>

#include "sev2/pool.h"
#include "test.h"

typedef struct {
    size_t n, ahead;
    DWORD caller;
    volatile LONG running, most, worked;
    volatile LONG *state; /* per item: 0 not started, 1 worked on, 2 done */
    volatile LONG taken;  /* the items done has had */
    LONG bad_order, bad_thread, bad_window, twice;
    char *trace;          /* threads <= 1: "w0 d0 w1 d1 ..." */
    size_t trace_len;
} Probe;

static void work(void *arg, size_t i) {
    Probe *p = arg;
    LONG now = InterlockedIncrement(&p->running);
    for (LONG most = p->most; now > most; most = p->most) InterlockedCompareExchange(&p->most, now, most);
    if (i >= (size_t)p->taken + p->ahead) InterlockedIncrement(&p->bad_window);
    if (InterlockedCompareExchange(&p->state[i], 1, 0) != 0) InterlockedIncrement(&p->twice);
    if (p->trace) p->trace_len += (size_t)sprintf(p->trace + p->trace_len, "w%zu ", i);
    Sleep((DWORD)(i * 7 % 3)); /* uneven: later items often finish first */
    InterlockedIncrement(&p->worked);
    InterlockedDecrement(&p->running);
}

static void done(void *arg, size_t i) {
    Probe *p = arg;
    if (GetCurrentThreadId() != p->caller) p->bad_thread++;
    if ((size_t)p->taken != i || p->state[i] != 1) p->bad_order++;
    p->state[i] = 2;
    if (p->trace) p->trace_len += (size_t)sprintf(p->trace + p->trace_len, "d%zu ", i);
    InterlockedIncrement(&p->taken);
}

static void run_probe(size_t n, unsigned threads, size_t ahead, Probe *p) {
    memset(p, 0, sizeof *p);
    p->n = n;
    p->ahead = ahead ? ahead : (size_t)threads * 4;
    p->caller = GetCurrentThreadId();
    p->state = xcalloc(n ? n : 1, sizeof *p->state);
    if (threads <= 1) p->trace = xcalloc(n * 16 + 1, 1);
    pool_run(n, threads, ahead, work, done, p);
}

static void free_probe(Probe *p) {
    free((void *)p->state);
    free(p->trace);
}

static int run_tests(int argc, char **argv) {
    (void)argc;
    (void)argv;
    CHECK(pool_cpu_count() >= 1);

    Probe p;
    run_probe(300, 8, 12, &p);
    CHECK_U64(p.worked, 300);
    CHECK_U64(p.taken, 300);
    CHECK_U64(p.twice, 0);
    CHECK_U64(p.bad_order, 0);
    CHECK_U64(p.bad_thread, 0);
    CHECK_U64(p.bad_window, 0);
    CHECK(p.most >= 1 && p.most <= 8);
    free_probe(&p);

    /* more threads than items, the default window */
    run_probe(3, 16, 0, &p);
    CHECK_U64(p.worked, 3);
    CHECK_U64(p.bad_order, 0);
    CHECK(p.most <= 3);
    free_probe(&p);

    /* one thread: on the caller, work then done, item by item */
    run_probe(4, 1, 0, &p);
    CHECK_STR(p.trace, "w0 d0 w1 d1 w2 d2 w3 d3 ");
    CHECK_U64(p.bad_thread, 0);
    CHECK_U64(p.most, 1);
    free_probe(&p);

    run_probe(0, 8, 0, &p);
    CHECK_U64(p.worked, 0);
    free_probe(&p);
    return 0;
}

TEST_MAIN(run_tests)
