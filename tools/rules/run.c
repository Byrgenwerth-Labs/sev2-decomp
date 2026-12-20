/* rules_check: reads the files, runs the checks, and orders the findings (rules.h). */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "internal.h"
#include "sev2/config.h"
#include "sev2/fs.h"

static bool source_ext(const char *path) {
    static const char *const E[] = {".c", ".cpp", ".cc", ".cxx", ".h", ".hpp", ".hxx", ".inl"};
    const char *ext = path_ext(path);
    for (size_t i = 0; i < COUNTOF(E); i++) {
        if (str_ieq(ext, E[i])) return true;
    }
    return false;
}

void rl_finding(Run *run, SrcFile *f, u32 line, const char *rule, RulesSeverity sev, const char *fmt, ...) {
    if (!f->target || rl_marked(&f->excepts, line, rule)) return;
    va_list ap;
    va_start(ap, fmt);
    StrBuf sb = {0};
    sb_vprintf(&sb, fmt, ap);
    va_end(ap);
    RulesFinding r = {xstrdup(f->path), line, xstrdup(rule), sev, sb_detach(&sb), 0};
    vec_push(&run->res->findings, r);
}

/* The path shown for an absolute path: relative to the root when under it. */
static char *shown_path(const char *root, const char *abs) {
    size_t n = root ? strlen(root) : 0;
    if (n && str_iprefix(abs, root) && abs[n] == '\\') return xstrdup(abs + n + 1);
    return xstrdup(abs);
}

static void add_file(Run *run, StrMap *seen, const char *abs, bool target) {
    char *key = xstrdup(abs);
    str_lower(key);
    u64 *v = smap_get(seen, key);
    if (v) {
        if (target) run->files.data[*v]->target = true;
        free(key);
        return;
    }
    smap_set(seen, key, run->files.len);
    free(key);
    SrcFile *f = xcalloc(1, sizeof *f);
    f->abs = xstrdup(abs); /* src_load replaces it; kept for the error path */
    vec_push(&run->files, f);
    f->target = target;
}

static int finding_cmp(const void *a, const void *b) {
    const RulesFinding *x = a, *y = b;
    int c = str_icmp(x->file, y->file);
    if (c) return c;
    if (x->line != y->line) return x->line < y->line ? -1 : 1;
    c = strcmp(x->rule, y->rule);
    if (c) return c;
    return strcmp(x->message, y->message);
}

static void finding_free(RulesFinding *f) {
    free(f->file);
    free(f->rule);
    free(f->message);
}

/* Each finding once (file, line, rule and message); then sorted. */
static void finish_findings(Run *run) {
    RulesResult *r = run->res;
    StrMap seen = {0};
    size_t out = 0;
    for (size_t i = 0; i < r->findings.len; i++) {
        RulesFinding *f = &r->findings.data[i];
        char *key = xprintf("%s\x01%u\x01%s\x01%s", f->file, f->line, f->rule, f->message);
        str_lower(key);
        bool ins;
        smap_put(&seen, key, &ins);
        free(key);
        if (!ins) {
            finding_free(f);
            continue;
        }
        r->findings.data[out++] = *f;
    }
    r->findings.len = out;
    smap_free(&seen);
    if (r->findings.len) qsort(r->findings.data, r->findings.len, sizeof *r->findings.data, finding_cmp);
    for (size_t i = 0; i < r->findings.len; i++) {
        RulesFinding *f = &r->findings.data[i];
        if (f->severity == RULES_ERROR) r->errors++;
        else r->warnings++;
        const RulesFunction *fn = rules_function_at(r, f->file, f->line);
        f->func_va = fn ? fn->va : 0;
    }
}

static bool collect(Run *run, StrMap *seen, const char *path, bool target) {
    char *abs = fs_abspath(path);
    bool ok = true;
    if (fs_is_dir(abs)) {
        StrList files = {0};
        if (!fs_list_files(abs, &files)) {
            ok = false;
        } else {
            for (size_t i = 0; i < files.len; i++) {
                if (source_ext(files.data[i])) add_file(run, seen, files.data[i], target);
            }
        }
        strlist_free(&files);
    } else if (fs_is_file(abs)) {
        add_file(run, seen, abs, target);
    } else {
        ok = err_set("%s: no such file or folder", path);
    }
    free(abs);
    return ok;
}

bool rules_check(const RulesOptions *opt, const char *const *paths, size_t npaths, RulesResult *out) {
    memset(out, 0, sizeof *out);
    RulesOptions none = {0};
    if (!opt) opt = &none;
    const char *root_in = opt->root ? opt->root : sev2_root();
    if (!root_in && !npaths) return false; /* sev2_root set the error */
    char *root = root_in ? fs_abspath(root_in) : NULL;
    char *src = root ? path_join(root, "src") : NULL;
    char *pdb_dir = opt->pdb_dir ? fs_abspath(opt->pdb_dir) : root ? path_join(root, "build\\pdb") : xstrdup("");

    Run run = {out, root, {0}, rl_pdb_open(pdb_dir, opt->no_pdb)};
    StrMap seen = {0};
    bool ok = true;
    if (!npaths) {
        if (!fs_is_dir(src)) ok = err_set("%s: no such folder", src);
        else ok = collect(&run, &seen, src, true);
    }
    for (size_t i = 0; ok && i < npaths; i++) ok = collect(&run, &seen, paths[i], true);
    if (ok && npaths && src && fs_is_dir(src)) ok = collect(&run, &seen, src, false);

    for (size_t i = 0; ok && i < run.files.len; i++) {
        SrcFile *f = run.files.data[i];
        char *abs = f->abs;
        bool target = f->target;
        char *shown = shown_path(root, abs);
        if (!rl_src_load(f, abs, shown)) {
            ok = false;
            f->abs = NULL;
        }
        f->target = target;
        free(shown);
        free(abs);
    }
    if (ok) {
        for (size_t i = 0; i < run.files.len; i++) {
            SrcFile *f = run.files.data[i];
            if (f->target) out->files++;
            rl_parse_brackets(f);
            rl_lex_markers(&run, f);
            rl_lex_annots(&run, f);
            rl_parse_structure(&run, f);
        }
        /* what the PDB checks will ask for */
        for (size_t i = 0; i < run.files.len; i++) {
            SrcFile *f = run.files.data[i];
            if (!f->target) continue;
            for (size_t a = 0; a < f->annots.len; a++) {
                const Annot *an = &f->annots.data[a];
                if (an->kind == ANN_MATCH && an->va_ok) rl_pdb_want_func(&run, an->va);
            }
        }
        /* the annotated functions of the targets */
        for (size_t i = 0; i < run.files.len; i++) {
            SrcFile *f = run.files.data[i];
            if (!f->target) continue;
            for (size_t a = 0; a < f->annots.len; a++) {
                const Annot *an = &f->annots.data[a];
                if (an->kind != ANN_MATCH) continue;
                RulesFunction fn = {0};
                fn.file = xstrdup(f->path);
                fn.va = an->va;
                fn.annot_line = an->line;
                fn.first_line = an->open != NONE ? rl_ctok(f, an->def_tok)->line : 0;
                fn.last_line = an->last_line;
                fn.name = xstrdup(an->name ? an->name : "");
                fn.stop = an->stop;
                fn.original_asm = an->original_asm;
                fn.pending = an->pending;
                vec_push(&out->functions, fn);
            }
        }
        for (size_t i = 0; i < run.files.len; i++) {
            SrcFile *f = run.files.data[i];
            if (!f->target) continue;
            rl_check_tokens(&run, f);
            rl_check_bodies(&run, f);
        }
        rl_check_tree(&run);
        finish_findings(&run);
    }
    for (size_t i = 0; i < run.files.len; i++) {
        rl_src_free(run.files.data[i]);
        free(run.files.data[i]);
    }
    vec_free(&run.files);
    smap_free(&seen);
    rl_pdb_close(run.pdb);
    free(pdb_dir);
    free(src);
    free(root);
    if (!ok) {
        char *msg = xstrdup(err_msg());
        rules_result_free(out);
        err_set("%s", msg);
        free(msg);
    }
    return ok;
}

void rules_result_free(RulesResult *r) {
    for (size_t i = 0; i < r->findings.len; i++) finding_free(&r->findings.data[i]);
    vec_free(&r->findings);
    for (size_t i = 0; i < r->functions.len; i++) {
        free(r->functions.data[i].file);
        free(r->functions.data[i].name);
    }
    vec_free(&r->functions);
    strlist_free(&r->notes);
    memset(r, 0, sizeof *r);
}

const RulesFunction *rules_function_at(const RulesResult *r, const char *file, u32 line) {
    for (size_t i = 0; i < r->functions.len; i++) {
        const RulesFunction *fn = &r->functions.data[i];
        if (fn->last_line && line >= fn->annot_line && line <= fn->last_line && str_ieq(fn->file, file)) return fn;
    }
    return NULL;
}

u32 rules_errors_in(const RulesResult *r, u32 va) {
    u32 n = 0;
    for (size_t i = 0; i < r->findings.len; i++) {
        if (r->findings.data[i].severity == RULES_ERROR && r->findings.data[i].func_va == va && va) n++;
    }
    return n;
}

const char *rules_severity_name(RulesSeverity s) { return s == RULES_ERROR ? "error" : "warning"; }

bool rules_scan_types(const char *root_in, const char *dir, RulesTypeDefVec *out) {
    memset(out, 0, sizeof *out);
    if (!dir || !fs_is_dir(dir)) return true;
    char *root = root_in ? fs_abspath(root_in) : NULL;
    RulesResult dummy = {0};
    Run run = {&dummy, root, {0}, NULL};
    StrMap seen = {0};
    bool ok = collect(&run, &seen, dir, true);
    for (size_t i = 0; ok && i < run.files.len; i++) {
        SrcFile *f = run.files.data[i];
        char *abs = f->abs;
        char *shown = shown_path(root, abs);
        if (!rl_src_load(f, abs, shown)) {
            ok = false;
            f->abs = NULL;
        }
        free(shown);
        free(abs);
    }
    if (ok) {
        for (size_t i = 0; i < run.files.len; i++) {
            SrcFile *f = run.files.data[i];
            rl_parse_brackets(f);
            rl_parse_structure(&run, f);
            for (size_t c = 0; c < f->classes.len; c++) {
                const ClassDef *cd = &f->classes.data[c];
                if (cd->anonymous || cd->local || !cd->name || !*cd->name) continue;
                RulesTypeDef td = {xstrdup(cd->name), xstrdup(f->path), cd->templated};
                vec_push(out, td);
            }
        }
    }
    for (size_t i = 0; i < run.files.len; i++) {
        rl_src_free(run.files.data[i]);
        free(run.files.data[i]);
    }
    vec_free(&run.files);
    smap_free(&seen);
    rules_result_free(&dummy);
    free(root);
    if (!ok) rules_typedefs_free(out);
    return ok;
}

void rules_typedefs_free(RulesTypeDefVec *v) {
    for (size_t i = 0; i < v->len; i++) {
        free(v->data[i].name);
        free(v->data[i].file);
    }
    vec_free(v);
}
