/* match.exe: compiles a unit with its original object's command line and compares each function's bytes and
 * relocations with the target exe (docs/match.md).
 *
 *   match.exe src/<path>.cpp [--summary] [--keep] [--verbose]   compile and compare one unit
 *   match.exe src/<path>.cpp --diff <name|0xVA>                  ours against the target's, side by side
 *   match.exe src/<path>.cpp --cmd                               the command lines and the environment
 *   match.exe --all [--summary]                                  every unit under src/
 *   match.exe --disasm 0x<va> [--size N]                         the target's code, referents named
 *
 * Exit codes: 0 every claimed function MATCH; 1 a claimed function not MATCH or an annotation error; 2 usage,
 * setup or compile error. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "match.h"
#include "sev2/fs.h"

typedef struct {
    const char *unit;
    bool all, summary, keep, cmd, verbose;
    const char *diff;
    bool disasm;
    u32 disasm_va, disasm_size;
} Options;

static int usage(void) {
    fprintf(stderr,
            "usage: match.exe <src/unit.cpp> [--summary] [--diff <name|0xVA>] [--cmd] [--keep] [--verbose]\n"
            "       match.exe --all [--summary] [--keep]\n"
            "       match.exe --disasm 0x<va> [--size N]\n");
    return 2;
}

typedef struct {
    u32 counts[ST_COUNT], shared[ST_COUNT];
    u32 claims, claims_failed, annot_errors;
} Totals;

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

static void print_func(const FuncResult *f) {
    char status[64];
    snprintf(status, sizeof status, "%s", f->shared ? "SHARED" : status_name(f->status));
    u32 size = f->pdb ? f->expected : f->length;
    StrBuf detail = {0};
    if (f->shared) {
        sb_printf(&detail, "%s", status_name(f->status));
        if (f->detail) sb_printf(&detail, ": %s", f->detail);
        sb_printf(&detail, "; the linker kept %s's copy", f->owner ? f->owner->object : "another module");
    } else if (f->detail) {
        sb_puts(&detail, f->detail);
    }
    if (f->claim_failed) sb_puts(&detail, detail.len ? "  [claimed]" : "[claimed]");
    if (f->pdb) {
        printf("%-8s 0x%08X %6u  %s%s%s\n", status, f->va, size, f->name, detail.len ? "  " : "", sb_cstr(&detail));
    } else {
        printf("%-8s %-10s %6u  %s%s%s\n", status, "-", size, f->name, detail.len ? "  " : "", sb_cstr(&detail));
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

/* One unit: 0, 1 or 2 as the exit codes; `quiet` prints one line for the unit (--all). */
static int run_unit(Ctx *c, const char *unit_arg, const Options *o, bool quiet, Totals *tot) {
    Unit u;
    if (!unit_resolve(c, unit_arg, &u)) {
        fprintf(stderr, "match: %s\n", err_msg());
        return 2;
    }
    if (o->cmd) {
        bool ok = unit_print_cmd(c, &u);
        if (!ok) fprintf(stderr, "match: %s\n", err_msg());
        unit_free(&u);
        return ok ? 0 : 2;
    }
    if (!unit_compile(c, &u)) {
        if (quiet) {
            printf("ERROR    %s  %s\n", u.rel, err_msg());
        } else {
            fprintf(stderr, "match: %s\n", err_msg());
        }
        unit_free(&u);
        return 2;
    }
    Coff obj;
    if (!coff_load(&obj, u.obj_path)) {
        fprintf(stderr, "match: %s\n", err_msg());
        unit_free(&u);
        return 2;
    }
    UnitResult r;
    compare_unit(c, u.mod, &obj, &r);
    AnnotList annots = {0};
    StrList errors = {0};
    scan_annotations(c, &u, &annots, &errors);
    u32 failed = annot_check(c, &u, &annots, &r, &errors);
    int rc = failed || errors.len ? 1 : 0;

    if (o->diff) {
        FuncResult *f = unit_result_find(&r, o->diff);
        if (!f) {
            fprintf(stderr, "match: %s: no function of that name or address in %s or its object\n", o->diff, u.rel);
            rc = 2;
        } else if (!view_diff(c, &obj, f)) {
            fprintf(stderr, "match: %s\n", err_msg());
            rc = 2;
        }
    } else {
        u32 claims = 0;
        for (size_t i = 0; i < r.nfuncs; i++) claims += r.funcs[i].claimed;
        if (!quiet) {
            printf("%s  %s  mod %d\n", u.rel, u.mod->object, u.mod->mod);
            for (size_t i = 0; i < r.nfuncs; i++) {
                const FuncResult *f = &r.funcs[i];
                if (o->summary && f->status == ST_MATCH && !f->claim_failed) continue;
                print_func(f);
            }
            for (size_t i = 0; i < errors.len; i++) printf("ERROR    %s\n", errors.data[i]);
        }
        StrBuf line = {0};
        u32 own = sum_counts(r.counts), shared = sum_counts(r.shared_counts);
        if (quiet) sb_printf(&line, "%-60s %-36s ", u.rel, u.mod->object);
        sb_printf(&line, "%u function%s: ", own, own == 1 ? "" : "s");
        print_counts(&line, r.counts);
        if (shared) {
            sb_printf(&line, "; shared %u: ", shared);
            print_counts(&line, r.shared_counts);
        }
        sb_printf(&line, "; claimed %u", claims);
        if (failed) sb_printf(&line, " (%u not MATCH)", failed);
        if (errors.len) sb_printf(&line, "; %zu annotation error%s", errors.len, errors.len == 1 ? "" : "s");
        printf("%s%s\n", quiet ? "" : "total: ", sb_cstr(&line));
        sb_free(&line);
        for (int s = 0; s < ST_COUNT; s++) {
            tot->counts[s] += r.counts[s];
            tot->shared[s] += r.shared_counts[s];
        }
        tot->claims += claims;
        tot->claims_failed += failed;
        tot->annot_errors += (u32)errors.len;
    }
    strlist_free(&errors);
    annot_list_free(&annots);
    unit_result_free(&r);
    coff_free(&obj);
    unit_free(&u);
    return rc;
}

static bool parse_args(int argc, char **argv, Options *o) {
    memset(o, 0, sizeof *o);
    for (int i = 1; i < argc; i++) {
        const char *a = argv[i];
        if (strcmp(a, "--all") == 0) {
            o->all = true;
        } else if (strcmp(a, "--summary") == 0) {
            o->summary = true;
        } else if (strcmp(a, "--keep") == 0) {
            o->keep = true;
        } else if (strcmp(a, "--cmd") == 0) {
            o->cmd = true;
        } else if (strcmp(a, "--verbose") == 0) {
            o->verbose = true;
        } else if (strcmp(a, "--diff") == 0 && i + 1 < argc) {
            o->diff = argv[++i];
        } else if (strcmp(a, "--disasm") == 0 && i + 1 < argc) {
            o->disasm = true;
            if (!str_parse_u32(argv[++i], &o->disasm_va)) {
                fprintf(stderr, "match: --disasm: \"%s\" is not an address\n", argv[i]);
                return false;
            }
        } else if (strcmp(a, "--size") == 0 && i + 1 < argc) {
            if (!str_parse_u32(argv[++i], &o->disasm_size)) {
                fprintf(stderr, "match: --size: \"%s\" is not a number\n", argv[i]);
                return false;
            }
        } else if (a[0] == '-' && a[1] == '-') {
            fprintf(stderr, "match: unknown option %s\n", a);
            return false;
        } else if (!o->unit) {
            o->unit = a;
        } else {
            fprintf(stderr, "match: one unit at a time (%s, %s)\n", o->unit, a);
            return false;
        }
    }
    int modes = (o->unit != NULL) + o->all + o->disasm;
    if (modes != 1) return false;
    if ((o->diff || o->cmd) && !o->unit) return false;
    return true;
}

static int run(int argc, char **argv) {
    Options o;
    if (!parse_args(argc, argv, &o)) return usage();
    Ctx c;
    if (!ctx_open(&c, !o.cmd)) {
        fprintf(stderr, "match: %s\n", err_msg());
        ctx_close(&c);
        return 2;
    }
    c.keep = o.keep;
    c.verbose = o.verbose;
    int rc = 0;
    Totals tot = {0};
    if (o.disasm) {
        if (!view_disasm(&c, o.disasm_va, o.disasm_size)) {
            fprintf(stderr, "match: %s\n", err_msg());
            rc = 2;
        }
    } else if (o.unit) {
        rc = run_unit(&c, o.unit, &o, false, &tot);
    } else {
        StrList units = {0}, unmapped = {0};
        if (!unit_list_all(&c, &units, &unmapped)) {
            fprintf(stderr, "match: %s\n", err_msg());
            rc = 2;
        }
        for (size_t i = 0; i < units.len; i++) {
            int r = run_unit(&c, units.data[i], &o, true, &tot);
            if (r > rc) rc = r;
        }
        for (size_t i = 0; i < unmapped.len; i++) {
            printf("NOMODULE %s  (no module of the PDB has this source)\n", unmapped.data[i]);
        }
        StrBuf line = {0};
        sb_printf(&line, "total: %zu unit%s, %u functions: ", units.len, units.len == 1 ? "" : "s",
                  sum_counts(tot.counts));
        print_counts(&line, tot.counts);
        sb_printf(&line, "; shared %u; claimed %u", sum_counts(tot.shared), tot.claims);
        if (tot.claims_failed) sb_printf(&line, " (%u not MATCH)", tot.claims_failed);
        if (tot.annot_errors) sb_printf(&line, "; %u annotation errors", tot.annot_errors);
        printf("%s\n", sb_cstr(&line));
        sb_free(&line);
        strlist_free(&units);
        strlist_free(&unmapped);
    }
    ctx_close(&c);
    return rc;
}

SEV2_MAIN(run)
