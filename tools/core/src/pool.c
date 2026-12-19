/* Work on a pool of threads, results taken in order (pool.h). */
#include <process.h>
#include <stdlib.h>
#include <windows.h>

#include "sev2/pool.h"

typedef struct {
    SRWLOCK lock;
    CONDITION_VARIABLE changed; /* an item finished, or done took one */
    size_t n, ahead;
    size_t next;                /* the next item to start */
    size_t taken;               /* the items done has had */
    bool *finished;
    PoolFn work;
    void *arg;
} Pool;

static unsigned __stdcall worker(void *param) {
    Pool *p = param;
    AcquireSRWLockExclusive(&p->lock);
    for (;;) {
        while (p->next < p->n && p->next >= p->taken + p->ahead) {
            SleepConditionVariableSRW(&p->changed, &p->lock, INFINITE, 0);
        }
        if (p->next >= p->n) break;
        size_t i = p->next++;
        ReleaseSRWLockExclusive(&p->lock);
        p->work(p->arg, i);
        AcquireSRWLockExclusive(&p->lock);
        p->finished[i] = true;
        WakeAllConditionVariable(&p->changed);
    }
    ReleaseSRWLockExclusive(&p->lock);
    return 0;
}

void pool_run(size_t n, unsigned threads, size_t ahead, PoolFn work, PoolFn done, void *arg) {
    if (threads > n) threads = (unsigned)n;
    Pool p = {SRWLOCK_INIT, CONDITION_VARIABLE_INIT, n, ahead ? ahead : (size_t)threads * 4, 0, 0, NULL, work, arg};
    HANDLE *handles = NULL;
    unsigned started = 0;
    if (threads > 1) {
        p.finished = xcalloc(n, sizeof *p.finished);
        handles = xcalloc(threads, sizeof *handles);
        for (unsigned t = 0; t < threads; t++) {
            uintptr_t h = _beginthreadex(NULL, 0, worker, &p, 0, NULL);
            if (!h) break;
            handles[started++] = (HANDLE)h;
        }
    }
    if (!started) {
        for (size_t i = 0; i < n; i++) {
            work(arg, i);
            done(arg, i);
        }
    } else {
        for (size_t i = 0; i < n; i++) {
            AcquireSRWLockExclusive(&p.lock);
            while (!p.finished[i]) SleepConditionVariableSRW(&p.changed, &p.lock, INFINITE, 0);
            ReleaseSRWLockExclusive(&p.lock);
            done(arg, i);
            AcquireSRWLockExclusive(&p.lock);
            p.taken = i + 1;
            WakeAllConditionVariable(&p.changed);
            ReleaseSRWLockExclusive(&p.lock);
        }
        for (unsigned t = 0; t < started; t++) {
            WaitForSingleObject(handles[t], INFINITE);
            CloseHandle(handles[t]);
        }
    }
    free(handles);
    free(p.finished);
}

unsigned pool_cpu_count(void) {
    DWORD n = GetActiveProcessorCount(ALL_PROCESSOR_GROUPS);
    return n ? (unsigned)n : 1;
}
