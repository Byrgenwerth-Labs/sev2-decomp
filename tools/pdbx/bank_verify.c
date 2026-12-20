/* Parallel header verification for `pdbx.exe header --bank --verify`: compiles each generated header in a scratch
 * unit under build\ using match's exact command construction, precompiled header and cl.exe runner. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bank_int.h"
#include "match.h"
#include "sev2/fs.h"
#include "sev2/pool.h"
#include "sev2/str.h"

static const char *const INCLUDE_ROOTS[] = {
    "Project\\SniperV2\\Workspaces\\SniperV2_PC-CLI",
    "Asura\\Independent",
    "Asura\\PC-CLI",
    "Project\\SniperV2\\Game\\Independent",
    "Project\\SniperV2\\Game\\PC-CLI",
    "Middleware",
    "Project\\Axon",
    "Project\\SniperV2\\Axon",
};

static char *extract_first_error(const char *output) {
    if (!output || !*output) return xstrdup("compile failed (no output)");
    StrList lines = str_split(output, '\n');
    char *best = NULL;
    char *first_warn = NULL;
    for (size_t i = 0; i < lines.len; i++) {
        char *l = str_trim(lines.data[i]);
        if (!*l) continue;
        if (!first_warn && strstr(l, ": warning C")) first_warn = xstrdup(l);
        if (strstr(l, ": error ") || strstr(l, ": fatal error ") || strstr(l, "error C") ||
            strstr(l, "fatal error ")) {
            /* C2220 ("warning treated as error"): keep looking for the actual warning line! */
            if (strstr(l, "error C2220:")) {
                if (!best) best = xstrdup(l);
                continue;
            }
            free(best);
            best = xstrdup(l);
            break;
        }
    }
    if (best && strstr(best, "error C2220:") && first_warn) {
        char *combined = xprintf("%s (C2220)", first_warn);
        free(best);
        best = combined;
    }
    free(first_warn);
    if (!best) {
        for (size_t i = 0; i < lines.len; i++) {
            char *l = str_trim(lines.data[i]);
            if (*l && !str_ieq(l, "verify.cpp")) {
                best = xstrdup(l);
                break;
            }
        }
    }
    strlist_free(&lines);
    return best ? best : xstrdup("compile failed");
}

typedef struct {
    Ctx *ctx;
    const PdbModule *mod;
    StrList extra_inc;
    VerifyItem *items;
} VerifyJob;

static void verify_work(void *arg, size_t i) {
    VerifyJob *j = arg;
    VerifyItem *it = &j->items[i];
    const char *inc = (str_prefix(it->include_path, "../PC/") && it->abs_path) ? it->abs_path : it->include_path;
    char *src = xprintf("#include \"%s\"\n", inc);
    bool ok = false;
    char *out = NULL;
    bool ran = verify_compile_snippet(j->ctx, j->mod, (const char *const *)j->extra_inc.data, j->extra_inc.len, src,
                                      &ok, &out);
    it->ok = ran && ok;
    if (!it->ok) it->first_error = extract_first_error(out ? out : err_msg());
    free(out);
    free(src);
}

static void verify_done(void *arg, size_t i) {
    (void)arg;
    (void)i;
}

bool bank_verify_headers(const char *out_dir, VerifyItem *items, size_t nitems, unsigned jobs) {
    if (!nitems) return true;
    Ctx ctx = {0};
    if (!ctx_open(&ctx, false)) return false;
    const PdbModule *mod = verify_pick_module(&ctx);
    if (!mod) {
        ctx_close(&ctx);
        return false;
    }
    char *pch_err = NULL;
    if (!verify_prepare_pch(&ctx, mod, &pch_err)) {
        err_set("precompiled header failed: %s", pch_err ? pch_err : err_msg());
        free(pch_err);
        ctx_close(&ctx);
        return false;
    }

    VerifyJob job = {&ctx, mod, {0}, items};
    char *abs_out = fs_abspath(out_dir);
    if (!str_ieq(abs_out, ctx.src_dir)) {
        for (size_t k = 0; k < COUNTOF(INCLUDE_ROOTS); k++) {
            char *d = path_join(abs_out, INCLUDE_ROOTS[k]);
            if (fs_is_dir(d)) vec_push(&job.extra_inc, d);
            else free(d);
        }
    }
    free(abs_out);

    unsigned threads = jobs ? jobs : pool_cpu_count();
    if (threads > 16) threads = 16;
    if (threads > nitems) threads = (unsigned)nitems;
    pool_run(nitems, threads, 0, verify_work, verify_done, &job);

    strlist_free(&job.extra_inc);
    ctx_close(&ctx);
    return true;
}
