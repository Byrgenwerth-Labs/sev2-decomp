/* rules.exe: a checker of the code rules (docs/rules.md).
 *
 *   rules.exe [<path>...] [--json] [--warnings] [--no-pdb]
 *
 * Checks src\ (default) or the given files and folders. One line per finding, `file:line: <severity> <rule>:
 * <message>`; warnings only with --warnings. Exit codes: 0 no errors, 1 errors, 2 usage or setup error. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rules.h"
#include "sev2/json.h"
#include "sev2/str.h"

static int usage(void) {
    fprintf(stderr, "usage: rules.exe [<path>...] [--json] [--warnings] [--no-pdb]\n"
                    "  check the code rules in src\\ (default) or in the given files and folders\n"
                    "  --json      the findings and the annotated functions' extents as JSON on stdout\n"
                    "  --warnings  the style-tier findings too\n"
                    "  --no-pdb    skip the checks that read build\\pdb\n");
    return 2;
}

static Json *to_json(const RulesResult *r, bool warnings) {
    Json *root = json_object();
    json_set(root, "files", json_uint(r->files));
    json_set(root, "errors", json_uint(r->errors));
    json_set(root, "warnings", json_uint(r->warnings));
    Json *fs = json_set(root, "findings", json_array());
    for (size_t i = 0; i < r->findings.len; i++) {
        const RulesFinding *f = &r->findings.data[i];
        if (f->severity == RULES_WARNING && !warnings) continue;
        Json *o = json_push(fs, json_object());
        json_set(o, "file", json_str(f->file));
        json_set(o, "line", json_uint(f->line));
        json_set(o, "severity", json_str(rules_severity_name(f->severity)));
        json_set(o, "rule", json_str(f->rule));
        json_set(o, "message", json_str(f->message));
        if (f->func_va) {
            char va[16];
            snprintf(va, sizeof va, "0x%08X", f->func_va);
            json_set(o, "function", json_str(va));
        }
    }
    Json *fns = json_set(root, "functions", json_array());
    for (size_t i = 0; i < r->functions.len; i++) {
        const RulesFunction *fn = &r->functions.data[i];
        Json *o = json_push(fns, json_object());
        char va[16];
        snprintf(va, sizeof va, "0x%08X", fn->va);
        json_set(o, "va", json_str(va));
        json_set(o, "file", json_str(fn->file));
        json_set(o, "annot_line", json_uint(fn->annot_line));
        json_set(o, "first_line", json_uint(fn->first_line));
        json_set(o, "last_line", json_uint(fn->last_line));
        json_set(o, "name", json_str(fn->name));
        json_set(o, "stop", json_bool(fn->stop));
        json_set(o, "original_asm", json_bool(fn->original_asm));
        json_set(o, "pending", json_bool(fn->pending));
    }
    Json *notes = json_set(root, "notes", json_array());
    for (size_t i = 0; i < r->notes.len; i++) json_push(notes, json_str(r->notes.data[i]));
    return root;
}

static int run(int argc, char **argv) {
    bool json = false, warnings = false;
    RulesOptions opt = {0};
    StrList paths = {0};
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--json") == 0) json = true;
        else if (strcmp(argv[i], "--warnings") == 0) warnings = true;
        else if (strcmp(argv[i], "--no-pdb") == 0) opt.no_pdb = true;
        else if (argv[i][0] == '-' && argv[i][1]) return usage();
        else vec_push(&paths, xstrdup(argv[i]));
    }
    RulesResult r;
    bool ok = rules_check(&opt, (const char *const *)paths.data, paths.len, &r);
    strlist_free(&paths);
    if (!ok) {
        fprintf(stderr, "error: %s\n", err_msg());
        return 2;
    }
    if (json) {
        Json *j = to_json(&r, warnings);
        StrBuf sb = {0};
        json_write(j, &sb, true);
        printf("%s\n", sb_cstr(&sb));
        sb_free(&sb);
        json_free(j);
    } else {
        for (size_t i = 0; i < r.findings.len; i++) {
            const RulesFinding *f = &r.findings.data[i];
            if (f->severity == RULES_WARNING && !warnings) continue;
            printf("%s:%u: %s %s: %s\n", f->file, f->line, rules_severity_name(f->severity), f->rule, f->message);
        }
    }
    fflush(stdout);
    for (size_t i = 0; i < r.notes.len; i++) fprintf(stderr, "note: %s\n", r.notes.data[i]);
    fprintf(stderr, "rules: %u file%s, %u error%s, %u warning%s%s\n", r.files, r.files == 1 ? "" : "s", r.errors,
            r.errors == 1 ? "" : "s", r.warnings, r.warnings == 1 ? "" : "s",
            r.warnings && !warnings ? " (--warnings shows them)" : "");
    int rc = r.errors ? 1 : 0;
    rules_result_free(&r);
    return rc;
}

SEV2_MAIN(run)
