/* match.exe: compiles a unit with its original object's command line and compares each function's bytes and
 * relocations with the target exe (docs/match.md).
 *
 *   match.exe src/<path>.cpp [--summary] [--keep] [--verbose]   compile and compare one unit
 *   match.exe src/<path>.cpp --diff <name|0xVA> [--diff ...]    ours against the target's, side by side
 *   match.exe src/<path>.cpp --diff-all                          the --diff view of every function that is not MATCH
 *   match.exe src/<path>.cpp --temp-offset                       measure the VC9 -ZI $T counter offset (mod 1024)
 *   match.exe src/<path>.cpp --cmd                               the command lines and the environment
 *   match.exe --all [--summary] [--jobs N]                       every unit under src/
 *   match.exe --gate [--report <file>] [--jobs N]                every unit, spliced into a copy of the target
 *   match.exe --temp-stops [<unit>...] [--write] [--jobs N]      stop temp-layout DIFFs, lift temp stops that MATCH
 *   match.exe [<unit>...] --claim [--make-room] [--write] [--jobs N]   the MATCH functions no // match: line claims
 *   match.exe src/<path>.cpp --missing-inlines                   the MISSING inline functions of headers under src\
 *   match.exe --disasm 0x<va> [--size N]                         the target's code, referents named
 *
 * A unit's object is reused while its deps record is current (--rebuild: compile anyway). --all and --gate compile
 * on --jobs N threads (default: one per logical processor, at most 32), then compare and print in unit order on the
 * main thread, as --jobs 1 does.
 *
 * Exit codes: 0 every claimed function and global MATCH (--gate: the gate passes); 1 a claimed function or global
 * not MATCH, or an annotation error (--gate: the gate fails); 2 usage, setup or compile error. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "match.h"
#include "sev2/fs.h"
#include "sev2/pool.h"

enum { MAX_JOBS = 64, MAX_DEFAULT_JOBS = 32 };

typedef struct {
    const char *unit;
    bool all, gate, summary, keep, cmd, verbose;
    bool rebuild;
    unsigned jobs; /* --jobs; 0: the default */
    const char *report;
    StrList diffs;
    bool diff_all;
    bool lines;
    bool temp_offset;
    bool includes;
    bool temp_stops;
    bool claim;
    bool make_room;
    bool missing_inlines;
    StrList claim_units;
    bool merge_check;
    const char *merge_rev;
    bool write;
    StrList temp_stop_units;
    bool disasm;
    StrList disasm_targets;
    u32 disasm_size;
} Options;

static int usage(void) {
    fprintf(stderr,
            "usage: match.exe <src/unit.cpp> [--summary] [--diff <name|0xVA> ... | --diff-all | --lines | --temp-offset | --includes | --missing-inlines] [--cmd] [--keep] [--verbose] [--rebuild]\n"
            "       match.exe --all [--summary] [--keep] [--verbose] [--rebuild] [--jobs N]\n"
            "       match.exe --gate [--report <report.json>] [--keep] [--rebuild] [--jobs N]\n"
            "       match.exe --temp-stops [<src/unit.cpp> ...] [--write] [--keep] [--verbose] [--rebuild] [--jobs N]\n"
            "       match.exe [<src/unit.cpp> ...] --claim [--make-room] [--write] [--verbose] [--rebuild] [--jobs N]\n"
            "       match.exe --merge-check [<git-rev>]\n"
            "       match.exe --disasm <0xVA|name> [<0xVA|name> ...] [--size N]\n");
    return 2;
}

typedef struct {
    u32 va;
    char *name;
    char *owner_object;
    bool matched;
    u32 nfailed;
    char *first_unit;
    Status first_status;
} SharedClaim;

typedef struct {
    u32 counts[ST_COUNT], shared[ST_COUNT], globals[ST_COUNT], rtcs[ST_COUNT], vtables[ST_COUNT];
    u32 instances, claims, data_claims, vtable_claims, claims_failed, annot_errors;
    u32 lines_match_total, lines_match_exact, lines_match_structural, lines_match_placement;
    VEC(SharedClaim) shared_claims;
    U32Map shared_claim_idx; /* va -> index + 1 into shared_claims */
    Gate *gate; /* --gate */
    TempStopTracker *temp_stops; /* --temp-stops */
    ClaimTracker *claim;         /* --claim */
} Totals;

static void record_shared_claim(Totals *tot, const Unit *u, const FuncResult *f) {
    bool inserted = false;
    u64 *slot = umap_put(&tot->shared_claim_idx, f->va, &inserted);
    SharedClaim *sc;
    if (inserted) {
        sc = vec_push_zero(&tot->shared_claims);
        *slot = tot->shared_claims.len;
        sc->va = f->va;
        sc->name = xstrdup(f->name ? f->name : "?");
        sc->owner_object = xstrdup(f->owner ? f->owner->object : "another module");
    } else {
        sc = &tot->shared_claims.data[*slot - 1];
    }
    if (f->status == ST_MATCH) {
        sc->matched = true;
    } else {
        if (!sc->nfailed) {
            sc->first_unit = xstrdup(u->rel);
            sc->first_status = f->status;
        }
        sc->nfailed++;
    }
}

static void totals_free(Totals *tot) {
    for (size_t i = 0; i < tot->shared_claims.len; i++) {
        free(tot->shared_claims.data[i].name);
        free(tot->shared_claims.data[i].owner_object);
        free(tot->shared_claims.data[i].first_unit);
    }
    vec_free(&tot->shared_claims);
    umap_free(&tot->shared_claim_idx);
}

static void print_counts(StrBuf *sb, const u32 counts[ST_COUNT]) {
    bool any = false;
    for (int s = 0; s < ST_COUNT; s++) {
        if (!counts[s]) continue;
        sb_printf(sb, "%s%u %s", any ? ", " : "", counts[s], status_name((Status)s));
        any = true;
    }
    if (!any) sb_puts(sb, "none");
}

static u32 sum_counts(const u32 counts[ST_COUNT]) {
    u32 n = 0;
    for (int s = 0; s < ST_COUNT; s++) n += counts[s];
    return n;
}

static bool show_lines_in_func(const FuncResult *f) {
    return f->lines.checked && f->lines.has_entries && f->lines.summary &&
           (f->status == ST_MATCH || f->status == ST_CRC || f->status == ST_REFERENT || f->status == ST_MATCHQ);
}

static void print_func(const FuncResult *f) {
    char status[64];
    snprintf(status, sizeof status, "%s",
             f->instance ? "INSTANCE" : f->shared ? "SHARED" : status_name(f->status));
    u32 size = f->pdb ? f->expected : f->length;
    bool show_lines = show_lines_in_func(f);
    StrBuf detail = {0};
    if (f->instance) {
        sb_printf(&detail, "instance of 0x%08X", f->instance_of);
        if (show_lines) sb_printf(&detail, "; lines: %s", f->lines.summary);
        if (f->shared) {
            sb_printf(&detail, "; the linker kept %s's copy", f->owner ? f->owner->object : "another module");
        }
    } else if (f->shared) {
        sb_printf(&detail, "%s", status_name(f->status));
        if (f->detail) sb_printf(&detail, ": %s", f->detail);
        if (show_lines) sb_printf(&detail, "; lines: %s", f->lines.summary);
        sb_printf(&detail, "; the linker kept %s's copy", f->owner ? f->owner->object : "another module");
    } else {
        if (f->detail) sb_puts(&detail, f->detail);
        if (show_lines) {
            if (detail.len) sb_puts(&detail, "; ");
            sb_printf(&detail, "lines: %s", f->lines.summary);
        }
    }
    if (f->claim_failed) sb_puts(&detail, detail.len ? "  [claimed]" : "[claimed]");
    if (f->pdb) {
        printf("%-8s 0x%08X %6u  %s%s%s\n", status, f->va, size, f->name, detail.len ? "  " : "", sb_cstr(&detail));
    } else {
        printf("%-8s %-10s %6u  %s%s%s\n", status, "-", size, f->name, detail.len ? "  " : "", sb_cstr(&detail));
    }
    sb_free(&detail);
}

static void print_data(const DataResult *d) {
    StrBuf detail = {0};
    if (d->shared) {
        sb_printf(&detail, "%s", status_name(d->status));
        if (d->detail) sb_printf(&detail, ": %s", d->detail);
        sb_puts(&detail, "; a global of another module");
    } else if (d->detail) {
        sb_puts(&detail, d->detail);
    }
    if (d->claim_failed) sb_puts(&detail, detail.len ? "  [claimed]" : "[claimed]");
    const char *status = d->shared ? "SHARED" : status_name(d->status);
    u32 size = d->has_target ? d->expected : d->length;
    if (d->has_target) {
        printf("%-8s 0x%08X %6u  %s%s%s\n", status, d->va, size, d->name, detail.len ? "  " : "", sb_cstr(&detail));
    } else {
        printf("%-8s %-10s %6u  %s%s%s\n", status, "-", size, d->name, detail.len ? "  " : "", sb_cstr(&detail));
    }
    sb_free(&detail);
}

/* Annotations of the unit and of the headers under src\ that its compile read. */
static void scan_annotations(Ctx *c, const Unit *u, AnnotList *annots, StrList *errors) {
    StrMap seen = {0};
    char *src_prefix = xprintf("%s\\", c->src_dir);
    char *unit_lower = xstrdup(u->path);
    str_lower(unit_lower);
    smap_set(&seen, unit_lower, 1);
    if (!annot_scan(u->path, annots, errors)) vec_push(errors, xprintf("%s", err_msg()));
    for (size_t i = 0; i < u->read_files.len; i++) {
        const char *f = u->read_files.data[i];
        if (!str_iprefix(f, src_prefix) || smap_get(&seen, f)) continue;
        smap_set(&seen, f, 1);
        if (!annot_scan(f, annots, errors)) vec_push(errors, xprintf("%s", err_msg()));
    }
    free(unit_lower);
    free(src_prefix);
    smap_free(&seen);
}

/* A unit of the run: resolved and prepared on this thread in unit order, compiled on a worker, then compared and
 * printed on this thread in unit order (run_unit). */
typedef struct {
    const char *arg; /* as given */
    Unit u;
    bool resolved, ready, compiled;
    char *error;     /* why the step that failed did */
} Job;

/* One unit: 0, 1 or 2 as the exit codes; `quiet` prints one line for the unit (--all). */
static int run_unit(Ctx *c, Job *j, const Options *o, bool quiet, Totals *tot) {
    if (!j->resolved) {
        fprintf(stderr, "match: %s\n", j->error);
        if (tot->gate) gate_unit_failed(tot->gate, j->arg, j->error);
        return 2;
    }
    Unit u = j->u;
    memset(&j->u, 0, sizeof j->u);
    unit_log_print(&u);
    if (o->cmd) {
        bool ok = unit_print_cmd(c, &u);
        if (!ok) fprintf(stderr, "match: %s\n", err_msg());
        unit_free(&u);
        return ok ? 0 : 2;
    }
    if (!j->compiled) {
        if (quiet) {
            printf("ERROR    %s  %s\n", u.rel, j->error);
        } else {
            fprintf(stderr, "match: %s\n", j->error);
        }
        if (tot->gate) gate_unit_failed(tot->gate, u.rel, j->error);
        unit_free(&u);
        return 2;
    }
    if (o->includes) {
        bool ok = run_unit_includes(c, &u, stdout);
        if (!ok) fprintf(stderr, "match: %s\n", err_msg());
        unit_free(&u);
        return ok ? 0 : 2;
    }
    Coff obj;
    if (!coff_load(&obj, u.obj_path)) {
        fprintf(stderr, "match: %s\n", err_msg());
        if (tot->gate) gate_unit_failed(tot->gate, u.rel, err_msg());
        unit_free(&u);
        return 2;
    }
    UnitResult r;
    compare_unit(c, u.mod, &obj, &r);
    AnnotList annots = {0};
    StrList errors = {0}, warnings = {0};
    scan_annotations(c, &u, &annots, &errors);
    if (tot->temp_stops) {
        temp_stops_record(tot->temp_stops, &u, &annots, &r);
        strlist_free(&warnings);
        strlist_free(&errors);
        annot_list_free(&annots);
        unit_result_free(&r);
        coff_free(&obj);
        unit_free(&u);
        return 0;
    }
    u32 failed = annot_check_ex(c, &u, &annots, &r, &errors, &warnings);
    if (tot->claim) {
        claim_record(tot->claim, &u, &obj, &r, &errors);
        for (size_t i = 0; i < errors.len; i++) printf("ERROR    %s\n", errors.data[i]);
        strlist_free(&warnings);
        strlist_free(&errors);
        annot_list_free(&annots);
        unit_result_free(&r);
        coff_free(&obj);
        unit_free(&u);
        return 0;
    }
    /* In multi-unit runs (--all / --gate), a claimed SHARED function whose owning module is not a unit counts if
     * any unit's copy is MATCH: defer its failure judgement until all units have been compared. */
    if (quiet) {
        for (size_t i = 0; i < r.nfuncs; i++) {
            FuncResult *f = &r.funcs[i];
            if (!f->shared || !f->claimed || !f->pdb || unit_exists_for_module(c, f->owner)) continue;
            record_shared_claim(tot, &u, f);
            if (f->claim_failed) {
                f->claim_failed = false;
                if (failed) failed--;
            }
        }
    }
    u32 claims = 0, instances = 0, data_claims = 0, vtable_claims = 0;
    for (size_t i = 0; i < r.nfuncs; i++) {
        claims += r.funcs[i].claimed;
        instances += r.funcs[i].instance;
    }
    for (size_t i = 0; i < r.ndata; i++) {
        if (r.data[i].kind == DATA_GLOBAL) data_claims += r.data[i].claimed;
        if (r.data[i].kind == DATA_VTABLE) vtable_claims += r.data[i].claimed;
    }
    /* a unit that claims anything claims its .rtc sections */
    for (size_t i = 0; i < r.ndata && claims + data_claims + vtable_claims; i++) {
        DataResult *d = &r.data[i];
        if (d->kind != DATA_RTC) continue;
        d->claimed = true;
        if (d->status != ST_MATCH) {
            d->claim_failed = true;
            failed++;
        }
    }
    int rc = failed || errors.len ? 1 : 0;
    if (tot->gate) {
        gate_unit(tot->gate, &u, &obj, &r, rc);
        if (failed) {
            char *why = xprintf("%u claim%s not MATCH", failed, failed == 1 ? "" : "s");
            gate_problem(tot->gate, u.rel, why);
            free(why);
        }
        if (errors.len) gate_problem(tot->gate, u.rel, "annotation errors");
    }

    if (o->diffs.len) {
        bool printed = false;
        for (size_t i = 0; i < o->diffs.len; i++) {
            FuncResult *f = unit_result_find(&r, o->diffs.data[i]);
            if (!f) {
                fprintf(stderr, "match: %s: %s\n", u.rel, err_msg());
                rc = 2;
                continue;
            }
            if (printed) printf("\n");
            if (!view_diff(c, &obj, f)) {
                fprintf(stderr, "match: %s\n", err_msg());
                rc = 2;
            } else {
                printed = true;
            }
        }
    } else if (o->temp_offset) {
        rc = run_temp_offset(c, &u, &obj, &r);
    } else if (o->lines) {
        if (!view_unit_lines(c, &u, &obj, &r, o->summary, o->verbose, stdout)) {
            fprintf(stderr, "match: %s\n", err_msg());
            rc = 2;
        }
    } else if (o->missing_inlines) {
        if (!view_missing_inlines(c, &u, &r, stdout)) {
            fprintf(stderr, "match: %s\n", err_msg());
            rc = 2;
        }
    } else if (o->diff_all) {
        u32 shown = 0;
        if (!view_diff_all(c, &obj, &r, &shown)) {
            fprintf(stderr, "match: %s\n", err_msg());
            rc = 2;
        } else if (!shown) {
            printf("%s: every function is MATCH\n", u.rel);
        }
    } else {
        if (!quiet) {
            printf("%s  %s  mod %d\n", u.rel, u.mod->object, u.mod->mod);
            for (size_t i = 0; i < r.nfuncs; i++) {
                const FuncResult *f = &r.funcs[i];
                if (o->summary && f->status == ST_MATCH && !f->claim_failed) continue;
                print_func(f);
            }
            for (size_t i = 0; i < r.ndata; i++) {
                const DataResult *d = &r.data[i];
                if (o->summary && d->status == ST_MATCH && !d->claim_failed) continue;
                print_data(d);
            }
            bool rtc_bad = false;
            for (size_t i = 0; i < r.ndata; i++) {
                if (r.data[i].kind == DATA_RTC && r.data[i].status != ST_MATCH) rtc_bad = true;
            }
            if (rtc_bad || o->verbose) rtc_diagnose_unit(c, &u, &obj, &r, stdout);
            for (size_t i = 0; i < warnings.len; i++) printf("WARN     %s\n", warnings.data[i]);
            for (size_t i = 0; i < errors.len; i++) printf("ERROR    %s\n", errors.data[i]);
        }
        StrBuf line = {0};
        u32 own = sum_counts(r.counts), shared = sum_counts(r.shared_counts);
        u32 nglobals = sum_counts(r.global_counts), nrtc = sum_counts(r.rtc_counts);
        if (quiet) sb_printf(&line, "%-60s %-36s ", u.rel, u.mod->object);
        sb_printf(&line, "%u function%s: ", own, own == 1 ? "" : "s");
        print_counts(&line, r.counts);
        sb_printf(&line, "; %u global%s", nglobals, nglobals == 1 ? "" : "s");
        if (nglobals) {
            sb_puts(&line, ": ");
            print_counts(&line, r.global_counts);
        }
        sb_printf(&line, "; .rtc %u", nrtc);
        if (nrtc) {
            sb_puts(&line, ": ");
            print_counts(&line, r.rtc_counts);
        }
        u32 nvt = sum_counts(r.vtable_counts);
        if (nvt) {
            sb_printf(&line, "; %u vtable%s: ", nvt, nvt == 1 ? "" : "s");
            print_counts(&line, r.vtable_counts);
        }
        if (shared) {
            sb_printf(&line, "; shared %u: ", shared);
            print_counts(&line, r.shared_counts);
        }
        if (instances) sb_printf(&line, "; %u instance%s", instances, instances == 1 ? "" : "s");
        sb_printf(&line, "; claimed %u", claims);
        if (data_claims) sb_printf(&line, " + %u global%s", data_claims, data_claims == 1 ? "" : "s");
        if (vtable_claims) sb_printf(&line, " + %u vtable%s", vtable_claims, vtable_claims == 1 ? "" : "s");
        if (failed) sb_printf(&line, " (%u not MATCH)", failed);
        u32 u_lines_total = 0, u_lines_exact = 0, u_lines_struct = 0, u_lines_place = 0;
        for (size_t i = 0; i < r.nfuncs; i++) {
            const FuncResult *f = &r.funcs[i];
            if (f->shared || f->status != ST_MATCH || !f->lines.checked || !f->lines.has_entries) continue;
            u_lines_total++;
            if (f->lines.exact) u_lines_exact++;
            else if (f->lines.extra || f->lines.missing) u_lines_struct++;
            else u_lines_place++;
        }
        if (u_lines_total) {
            sb_printf(&line, "; lines %u/%u exact", u_lines_exact, u_lines_total);
            if (!quiet && u_lines_exact < u_lines_total) {
                sb_printf(&line, " (%u structural, %u placement)", u_lines_struct, u_lines_place);
            }
        }
        if (warnings.len) sb_printf(&line, "; %zu annotation warning%s", warnings.len, warnings.len == 1 ? "" : "s");
        if (errors.len) sb_printf(&line, "; %zu annotation error%s", errors.len, errors.len == 1 ? "" : "s");
        printf("%s%s\n", quiet ? "" : "total: ", sb_cstr(&line));
        sb_free(&line);
        for (int s = 0; s < ST_COUNT; s++) {
            tot->counts[s] += r.counts[s];
            tot->shared[s] += r.shared_counts[s];
            tot->globals[s] += r.global_counts[s];
            tot->rtcs[s] += r.rtc_counts[s];
            tot->vtables[s] += r.vtable_counts[s];
        }
        tot->instances += instances;
        tot->claims += claims;
        tot->data_claims += data_claims;
        tot->vtable_claims += vtable_claims;
        tot->claims_failed += failed;
        tot->annot_errors += (u32)errors.len;
        tot->lines_match_total += u_lines_total;
        tot->lines_match_exact += u_lines_exact;
        tot->lines_match_structural += u_lines_struct;
        tot->lines_match_placement += u_lines_place;
    }
    strlist_free(&warnings);
    strlist_free(&errors);
    annot_list_free(&annots);
    unit_result_free(&r);
    coff_free(&obj);
    unit_free(&u);
    return rc;
}

typedef struct {
    Ctx *c;
    Job *jobs;
    const Options *o;
    bool quiet;
    Totals *tot;
    int rc;
} Batch;

/* On a worker: everything unit_compile touches is safe there (unit.c). */
static void batch_compile(void *arg, size_t i) {
    Batch *b = arg;
    Job *j = &b->jobs[i];
    if (!j->ready) return;
    j->compiled = unit_compile(b->c, &j->u);
    if (!j->compiled) j->error = xstrdup(err_msg());
}

/* On this thread, in unit order. */
static void batch_done(void *arg, size_t i) {
    Batch *b = arg;
    int r = run_unit(b->c, &b->jobs[i], b->o, b->quiet, b->tot);
    if (r > b->rc) b->rc = r;
}

/* The units, compiled on o->jobs threads (resolved and their precompiled headers prepared first, in order), then
 * compared and printed in order: the highest exit code. */
static int run_units(Ctx *c, const StrList *units, const Options *o, bool quiet, Totals *tot) {
    Job *jobs = xcalloc(units->len ? units->len : 1, sizeof *jobs);
    for (size_t i = 0; i < units->len; i++) {
        Job *j = &jobs[i];
        j->arg = units->data[i];
        j->resolved = unit_resolve(c, j->arg, &j->u);
        if (!j->resolved) {
            j->error = xstrdup(err_msg());
            continue;
        }
        j->u.log.live = !quiet;
        if (o->cmd) continue;
        j->ready = unit_prepare(c, &j->u);
        if (!j->ready) j->error = xstrdup(err_msg());
    }
    unsigned threads = o->jobs;
    if (!threads) {
        threads = pool_cpu_count();
        if (threads > MAX_DEFAULT_JOBS) threads = MAX_DEFAULT_JOBS;
    }
    Batch b = {c, jobs, o, quiet, tot, 0};
    pool_run(units->len, threads, (size_t)threads * 4, batch_compile, batch_done, &b);
    for (size_t i = 0; i < units->len; i++) {
        unit_free(&jobs[i].u);
        free(jobs[i].error);
    }
    free(jobs);
    return b.rc;
}

/* --claim --make-room --write: the units that read a changed file, compiled and compared again (claim_finish). */
typedef struct {
    Ctx *c;
    const Options *o;
    Totals *tot;
} ClaimRerunArg;

static int claim_rerun(void *arg, const StrList *units) {
    ClaimRerunArg *a = arg;
    return run_units(a->c, units, a->o, true, a->tot);
}

static bool parse_args(int argc, char **argv, Options *o) {
    memset(o, 0, sizeof *o);
    for (int i = 1; i < argc; i++) {
        const char *a = argv[i];
        if (strcmp(a, "--all") == 0) {
            o->all = true;
        } else if (strcmp(a, "--gate") == 0) {
            o->gate = true;
        } else if (strcmp(a, "--report") == 0 && i + 1 < argc) {
            o->report = argv[++i];
        } else if (strcmp(a, "--summary") == 0) {
            o->summary = true;
        } else if (strcmp(a, "--keep") == 0) {
            o->keep = true;
        } else if (strcmp(a, "--cmd") == 0) {
            o->cmd = true;
        } else if (strcmp(a, "--verbose") == 0) {
            o->verbose = true;
        } else if (strcmp(a, "--rebuild") == 0) {
            o->rebuild = true;
        } else if (strcmp(a, "--jobs") == 0 && i + 1 < argc) {
            if (!str_parse_u32(argv[++i], &o->jobs) || !o->jobs || o->jobs > MAX_JOBS) {
                fprintf(stderr, "match: --jobs: \"%s\" is not a number from 1 to %d\n", argv[i], MAX_JOBS);
                return false;
            }
        } else if (strcmp(a, "--diff") == 0 && i + 1 < argc) {
            vec_push(&o->diffs, xstrdup(argv[++i]));
        } else if (strcmp(a, "--diff-all") == 0) {
            o->diff_all = true;
        } else if (strcmp(a, "--lines") == 0) {
            o->lines = true;
        } else if (strcmp(a, "--temp-offset") == 0) {
            o->temp_offset = true;
        } else if (strcmp(a, "--includes") == 0) {
            o->includes = true;
        } else if (strcmp(a, "--temp-stops") == 0) {
            o->temp_stops = true;
        } else if (strcmp(a, "--claim") == 0) {
            o->claim = true;
        } else if (strcmp(a, "--make-room") == 0) {
            o->make_room = true;
        } else if (strcmp(a, "--missing-inlines") == 0) {
            o->missing_inlines = true;
        } else if (strcmp(a, "--merge-check") == 0) {
            o->merge_check = true;
        } else if (strcmp(a, "--write") == 0) {
            o->write = true;
        } else if (strcmp(a, "--disasm") == 0 && i + 1 < argc) {
            o->disasm = true;
            if (!str_prefix(argv[i + 1], "--")) vec_push(&o->disasm_targets, xstrdup(argv[++i]));
        } else if (strcmp(a, "--size") == 0 && i + 1 < argc) {
            if (!str_parse_u32(argv[++i], &o->disasm_size)) {
                fprintf(stderr, "match: --size: \"%s\" is not a number\n", argv[i]);
                return false;
            }
        } else if (a[0] == '-' && a[1] == '-') {
            fprintf(stderr, "match: unknown option %s\n", a);
            return false;
        } else if (o->disasm) {
            vec_push(&o->disasm_targets, xstrdup(a));
        } else if (o->temp_stops) {
            vec_push(&o->temp_stop_units, xstrdup(a));
        } else if (o->claim) {
            vec_push(&o->claim_units, xstrdup(a));
        } else if (o->merge_check) {
            if (o->merge_rev) {
                fprintf(stderr, "match: --merge-check takes at most one git revision (%s, %s)\n", o->merge_rev, a);
                return false;
            }
            o->merge_rev = a;
        } else if (!o->unit) {
            o->unit = a;
        } else {
            fprintf(stderr, "match: one unit at a time (%s, %s)\n", o->unit, a);
            return false;
        }
    }
    if (o->claim && o->unit) {
        /* `match.exe <unit> --claim`: the units given before --claim too */
        vec_push(&o->claim_units, xstrdup(o->unit));
        o->unit = NULL;
    }
    int modes = (o->unit != NULL) + o->all + o->gate + o->temp_stops + o->claim + o->merge_check + o->disasm;
    if (modes != 1) return false;
    if (o->disasm && !o->disasm_targets.len) return false;
    if ((o->diffs.len || o->diff_all || o->lines || o->temp_offset || o->includes || o->cmd || o->missing_inlines) &&
        !o->unit) {
        return false;
    }
    if ((o->diffs.len != 0) + o->diff_all + o->lines + o->temp_offset + o->includes + o->cmd + o->missing_inlines > 1) {
        return false;
    }
    if (o->make_room && !o->claim) return false;
    if (o->report && !o->gate) return false;
    if (o->write && !o->temp_stops && !o->claim) return false;
    if (o->jobs && !o->all && !o->gate && !o->temp_stops && !o->claim) return false;
    return true;
}

static int run(int argc, char **argv) {
    Options o;
    if (!parse_args(argc, argv, &o)) {
        strlist_free(&o.diffs);
        strlist_free(&o.temp_stop_units);
        strlist_free(&o.claim_units);
        strlist_free(&o.disasm_targets);
        return usage();
    }
    Ctx c;
    if (!ctx_open(&c, !o.cmd && !o.includes && !o.merge_check)) {
        fprintf(stderr, "match: %s\n", err_msg());
        ctx_close(&c);
        strlist_free(&o.diffs);
        strlist_free(&o.temp_stop_units);
        strlist_free(&o.claim_units);
        strlist_free(&o.disasm_targets);
        return 2;
    }
    c.keep = o.keep;
    c.verbose = o.verbose;
    c.rebuild = o.rebuild;
    int rc = 0;
    Totals tot = {0};
    if (o.disasm) {
        bool printed = false;
        for (size_t i = 0; i < o.disasm_targets.len; i++) {
            if (printed) printf("\n");
            if (!view_disasm_target(&c, o.disasm_targets.data[i], o.disasm_size)) {
                fprintf(stderr, "match: %s\n", err_msg());
                rc = 2;
            } else {
                printed = true;
            }
        }
    } else if (o.merge_check) {
        rc = run_merge_check(&c, o.merge_rev, stdout);
    } else if (o.temp_stops) {
        tot.temp_stops = temp_stops_new(&c);
        StrList units = {0}, unmapped = {0};
        if (o.temp_stop_units.len) {
            for (size_t i = 0; i < o.temp_stop_units.len; i++) vec_push(&units, xstrdup(o.temp_stop_units.data[i]));
        } else if (!unit_list_all(&c, &units, &unmapped)) {
            fprintf(stderr, "match: %s\n", err_msg());
            rc = 2;
        }
        int r = run_units(&c, &units, &o, true, &tot);
        if (r > rc) rc = r;
        int tr = temp_stops_finish(tot.temp_stops, o.write, units.len);
        tot.temp_stops = NULL;
        if (tr > rc) rc = tr;
        strlist_free(&units);
        strlist_free(&unmapped);
    } else if (o.claim) {
        tot.claim = claim_new(&c, o.verbose, o.make_room);
        StrList units = {0}, unmapped = {0};
        if (o.claim_units.len) {
            for (size_t i = 0; i < o.claim_units.len; i++) vec_push(&units, xstrdup(o.claim_units.data[i]));
        } else if (!unit_list_all(&c, &units, &unmapped)) {
            fprintf(stderr, "match: %s\n", err_msg());
            rc = 2;
        }
        int r = run_units(&c, &units, &o, true, &tot);
        if (r > rc) rc = r;
        ClaimRerunArg ra = {&c, &o, &tot};
        int cr = claim_finish(tot.claim, o.write, units.len, claim_rerun, &ra);
        claim_free(tot.claim);
        tot.claim = NULL;
        if (cr > rc) rc = cr;
        strlist_free(&units);
        strlist_free(&unmapped);
    } else if (o.unit) {
        StrList units = {0};
        vec_push(&units, xstrdup(o.unit));
        rc = run_units(&c, &units, &o, false, &tot);
        strlist_free(&units);
    } else {
        if (o.gate) tot.gate = gate_new(&c);
        StrList units = {0}, unmapped = {0};
        if (!unit_list_all(&c, &units, &unmapped)) {
            fprintf(stderr, "match: %s\n", err_msg());
            rc = 2;
        }
        int r = run_units(&c, &units, &o, true, &tot);
        if (r > rc) rc = r;
        for (size_t i = 0; i < tot.shared_claims.len; i++) {
            const SharedClaim *sc = &tot.shared_claims.data[i];
            if (sc->matched) continue;
            tot.claims_failed++;
            if (rc < 1) rc = 1;
            printf("SHARED   0x%08X  %s  claimed in %u unit%s (first %s: %s) and MATCH in none; owner %s is not a unit\n",
                   sc->va, sc->name, sc->nfailed, sc->nfailed == 1 ? "" : "s", sc->first_unit ? sc->first_unit : "?",
                   status_name(sc->first_status), sc->owner_object);
            if (tot.gate) {
                char *why = xprintf("0x%08X %s: claimed SHARED function did not MATCH in any of %u unit%s", sc->va,
                                    sc->name, sc->nfailed, sc->nfailed == 1 ? "" : "s");
                gate_problem(tot.gate, sc->first_unit ? sc->first_unit : "(shared)", why);
                free(why);
            }
        }
        for (size_t i = 0; i < unmapped.len; i++) {
            printf("NOMODULE %s  (no module of the PDB has this source)\n", unmapped.data[i]);
        }
        StrBuf line = {0};
        sb_printf(&line, "total: %zu unit%s, %u functions: ", units.len, units.len == 1 ? "" : "s",
                  sum_counts(tot.counts));
        print_counts(&line, tot.counts);
        sb_printf(&line, "; %u globals: ", sum_counts(tot.globals));
        print_counts(&line, tot.globals);
        sb_printf(&line, "; .rtc %u: ", sum_counts(tot.rtcs));
        print_counts(&line, tot.rtcs);
        if (sum_counts(tot.vtables)) {
            sb_printf(&line, "; %u vtables: ", sum_counts(tot.vtables));
            print_counts(&line, tot.vtables);
        }
        sb_printf(&line, "; shared %u", sum_counts(tot.shared));
        if (tot.instances) sb_printf(&line, "; %u instance%s", tot.instances, tot.instances == 1 ? "" : "s");
        sb_printf(&line, "; claimed %u", tot.claims);
        if (tot.data_claims) sb_printf(&line, " + %u globals", tot.data_claims);
        if (tot.vtable_claims) sb_printf(&line, " + %u vtables", tot.vtable_claims);
        if (tot.claims_failed) sb_printf(&line, " (%u not MATCH)", tot.claims_failed);
        if (tot.lines_match_total) {
            sb_printf(&line, "; lines %u/%u exact (%u structural, %u placement)", tot.lines_match_exact,
                      tot.lines_match_total, tot.lines_match_structural, tot.lines_match_placement);
        }
        if (tot.annot_errors) sb_printf(&line, "; %u annotation errors", tot.annot_errors);
        printf("%s\n", sb_cstr(&line));
        sb_free(&line);
        strlist_free(&units);
        strlist_free(&unmapped);
        if (tot.gate) {
            int g = gate_finish(tot.gate, o.report);
            rc = g > rc ? g : rc;
        }
    }
    totals_free(&tot);
    strlist_free(&o.diffs);
    strlist_free(&o.temp_stop_units);
    strlist_free(&o.claim_units);
    strlist_free(&o.disasm_targets);
    ctx_close(&c);
    return rc;
}

SEV2_MAIN(run)
