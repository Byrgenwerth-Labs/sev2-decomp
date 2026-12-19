/* Work on a pool of threads whose results are taken in order: the items are worked on in parallel, and each one is
 * handed back to the calling thread in index order, as soon as it and every item before it are done. What `work`
 * touches must be safe to use from several threads at once; `done` runs on the calling thread only. */
#pragma once
#include "base.h"

typedef void (*PoolFn)(void *arg, size_t i);

/* Calls work(arg, i) for every i in [0, n) on up to `threads` threads, and done(arg, i) on the calling thread for
 * i = 0, 1, ... n - 1, each once work(arg, i) has returned. No item is started while `ahead` or more items wait for
 * their done (or are being worked on) past the last one done: it bounds what waits (0: threads * 4). With threads <= 1,
 * or when no thread can be started, every item is worked on and done on the calling thread, one after the other. */
void pool_run(size_t n, unsigned threads, size_t ahead, PoolFn work, PoolFn done, void *arg);

/* The number of logical processors (at least 1). */
unsigned pool_cpu_count(void);
