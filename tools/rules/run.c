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
        const RulesOverlay *over = NULL;
        for (size_t k = 0; k < opt->noverlay && !over; k++) {
            if (str_ieq(opt->overlay[k].path, abs)) over = &opt->overlay[k];
        }
        if (over) {
            rl_src_load_text(f, abs, shown, over->text, over->len);
        } else if (!rl_src_load(f, abs, shown)) {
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
                fn.first_line = an->open != NONE ? rl_ctok(f, an->def_tok)->line : an->last_line;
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
                RulesTypeDef td = {xstrdup(cd->name), xstrdup(f->path), cd->templated, cd->line};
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

/* ---- rules_scan_file_defs: function definitions and canonical signatures for a single file -------------------- */

typedef struct {
    u32 line;
    RulesCondBranch *stack;
    size_t len;
} CondSnap;
typedef VEC(CondSnap) CondSnapVec;

static void build_cond_snaps(const SrcFile *f, CondSnapVec *snaps) {
    VEC(RulesCondBranch) st = {0};
    u32 next_id = 1;
    for (size_t i = 0; i < f->toks.len; i++) {
        const Tok *t = &f->toks.data[i];
        if (t->kind != TK_HASH || !t->dir || i + 1 >= f->toks.len) continue;
        const Tok *kw = &f->toks.data[i + 1];
        if (kw->dir != t->dir || kw->kind != TK_IDENT) continue;
        bool changed = false;
        if (rl_teq(f, kw, "if") || rl_teq(f, kw, "ifdef") || rl_teq(f, kw, "ifndef")) {
            RulesCondBranch b = {next_id++, 0};
            vec_push(&st, b);
            changed = true;
        } else if (rl_teq(f, kw, "elif") || rl_teq(f, kw, "else")) {
            if (st.len) st.data[st.len - 1].branch++;
            changed = true;
        } else if (rl_teq(f, kw, "endif")) {
            if (st.len) st.len--;
            changed = true;
        }
        if (changed) {
            CondSnap sn = {t->line, NULL, st.len};
            if (st.len) {
                sn.stack = xmalloc(st.len * sizeof *sn.stack);
                memcpy(sn.stack, st.data, st.len * sizeof *sn.stack);
            }
            vec_push(snaps, sn);
        }
    }
    vec_free(&st);
}

static void copy_cond_at(const CondSnapVec *snaps, u32 line, RulesCondBranch **out, size_t *nout) {
    *out = NULL;
    *nout = 0;
    const CondSnap *best = NULL;
    for (size_t i = 0; i < snaps->len; i++) {
        if (snaps->data[i].line <= line) best = &snaps->data[i];
        else break;
    }
    if (!best || !best->len) return;
    *out = xmalloc(best->len * sizeof **out);
    memcpy(*out, best->stack, best->len * sizeof **out);
    *nout = best->len;
}

/* Walks backwards from `gt` (a '>' token) to its matching '<' within [0, gt]. Returns NONE if unbalanced. */
static u32 scan_back_angles(const SrcFile *f, u32 gt) {
    int depth = 0;
    for (u32 k = gt + 1; k-- > 0;) {
        if (rl_ceq(f, k, ">")) depth++;
        else if (rl_ceq(f, k, ">>")) depth += 2;
        else if (rl_ceq(f, k, "<") && --depth == 0) return k;
        else if (rl_ceq(f, k, ";") || rl_ceq(f, k, "{") || rl_ceq(f, k, "}")) return NONE;
    }
    return NONE;
}

/* Extracts template parameter names from a `template <...>` list spanning (lt, gt) and appends them to `tparams`. */
static void collect_tparams_from_angles(const SrcFile *f, u32 lt, u32 gt, StrList *tparams) {
    u32 cur = lt + 1;
    while (cur < gt) {
        u32 end = cur;
        int pd = 0, ad = 0, bd = 0;
        while (end < gt) {
            if (rl_ceq(f, end, "(")) pd++;
            else if (rl_ceq(f, end, ")") && pd) pd--;
            else if (rl_ceq(f, end, "<")) ad++;
            else if (rl_ceq(f, end, ">") && ad) ad--;
            else if (rl_ceq(f, end, "[")) bd++;
            else if (rl_ceq(f, end, "]") && bd) bd--;
            else if (rl_ceq(f, end, ",") && !pd && !ad && !bd) break;
            end++;
        }
        /* Truncate at top-level '=' (default template argument). */
        u32 cut = end;
        pd = ad = bd = 0;
        for (u32 k = cur; k < end; k++) {
            if (rl_ceq(f, k, "(")) pd++;
            else if (rl_ceq(f, k, ")") && pd) pd--;
            else if (rl_ceq(f, k, "<")) ad++;
            else if (rl_ceq(f, k, ">") && ad) ad--;
            else if (rl_ceq(f, k, "[")) bd++;
            else if (rl_ceq(f, k, "]") && bd) bd--;
            else if (rl_ceq(f, k, "=") && !pd && !ad && !bd) {
                cut = k;
                break;
            }
        }
        if (cut > cur && rl_cident(f, cut - 1) && !rl_is_builtin_type(f, cut - 1) &&
            !rl_ceq(f, cut - 1, "class") && !rl_ceq(f, cut - 1, "typename")) {
            vec_push(tparams, rl_ctext(f, cut - 1));
        }
        cur = end < gt ? end + 1 : gt;
    }
}

/* Collects template parameter names from any `template<...>` immediately preceding code token `tok`. Returns true if
 * at least one `template<...>` prefix was found. */
static bool collect_preceding_tparams(const SrcFile *f, u32 tok, StrList *tparams) {
    bool found = false;
    /* Collect outermost-first by recording ranges then adding in forward order. */
    u32 lts[8], gts[8];
    size_t n = 0;
    u32 cur = tok;
    while (cur >= 2 && rl_ceq(f, cur - 1, ">") && n < COUNTOF(lts)) {
        u32 lt = scan_back_angles(f, cur - 1);
        if (lt == NONE || lt == 0 || !rl_ceq(f, lt - 1, "template")) break;
        lts[n] = lt;
        gts[n] = cur - 1;
        n++;
        cur = lt - 1;
    }
    for (size_t i = n; i-- > 0;) {
        found = true;
        collect_tparams_from_angles(f, lts[i], gts[i], tparams);
    }
    return found;
}

static int find_tparam(const StrList *tparams, const char *s, size_t n) {
    for (size_t i = 0; i < tparams->len; i++) {
        if (strlen(tparams->data[i]) == n && memcmp(tparams->data[i], s, n) == 0) return (int)i;
    }
    return -1;
}

static bool is_word_char_byte(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '$';
}

static void sb_append_tok_norm(StrBuf *sb, const char *s, size_t n, const StrList *tparams) {
    char tbuf[32];
    int tp = find_tparam(tparams, s, n);
    if (tp >= 0) {
        int wn = snprintf(tbuf, sizeof tbuf, "$T%d", tp);
        s = tbuf;
        n = (size_t)wn;
    }
    if (sb->len && n && is_word_char_byte(sb->data[sb->len - 1]) && is_word_char_byte(s[0])) sb_putc(sb, ' ');
    sb_append(sb, s, n);
}

/* Normalizes a name string (e.g. "Asura_StringBuffer<BUFFER_SIZE>::Print") by substituting template params and
 * removing extraneous whitespace. */
static void normalize_name_str(const char *name, const StrList *tparams, StrBuf *sb) {
    const char *p = name;
    while (*p) {
        while (*p == ' ' || *p == '\t') p++;
        if (!*p) break;
        if (is_word_char_byte(*p)) {
            const char *s = p;
            while (is_word_char_byte(*p)) p++;
            sb_append_tok_norm(sb, s, (size_t)(p - s), tparams);
        } else if (p[0] == ':' && p[1] == ':') {
            sb_puts(sb, "::");
            p += 2;
        } else {
            sb_putc(sb, *p++);
        }
    }
}

static bool is_type_kw_or_qual(const SrcFile *f, u32 ci) {
    return rl_is_builtin_type(f, ci) || rl_ceq(f, ci, "const") || rl_ceq(f, ci, "volatile") ||
           rl_ceq(f, ci, "struct") || rl_ceq(f, ci, "class") || rl_ceq(f, ci, "union") || rl_ceq(f, ci, "enum") ||
           rl_ceq(f, ci, "typename");
}

static void normalize_one_param(const SrcFile *f, u32 pa, u32 pb, const StrList *tparams, StrBuf *sb) {
    /* Strip default value '= ...'. */
    int pd = 0, ad = 0, bd = 0;
    for (u32 k = pa; k < pb; k++) {
        if (rl_ceq(f, k, "(")) pd++;
        else if (rl_ceq(f, k, ")") && pd) pd--;
        else if (rl_ceq(f, k, "<")) ad++;
        else if (rl_ceq(f, k, ">") && ad) ad--;
        else if (rl_ceq(f, k, "[")) bd++;
        else if (rl_ceq(f, k, "]") && bd) bd--;
        else if (rl_ceq(f, k, "=") && !pd && !ad && !bd) {
            pb = k;
            break;
        }
    }
    while (pa < pb && rl_ceq(f, pa, "register")) pa++;
    if (pa >= pb) return;
    if (rl_ceq(f, pa, "...")) {
        sb_puts(sb, "...");
        return;
    }

    /* Locate optional parameter declarator name to omit (e.g. `int x`, `int a[4]`, `void (*pfn)(int)`). */
    u32 omit = NONE;
    /* Check function-pointer / member-pointer declarator: `(... * [const] name ...)(...)`. */
    for (u32 k = pa; k < pb; k++) {
        if (!rl_ceq(f, k, "(")) continue;
        u32 rp = f->match[k];
        if (rp == NONE || rp >= pb) continue;
        bool has_ptr = false;
        u32 last_id = NONE;
        for (u32 m = k + 1; m < rp; m++) {
            if (rl_ceq(f, m, "*") || rl_ceq(f, m, "&")) has_ptr = true;
            else if (rl_cident(f, m) && !is_type_kw_or_qual(f, m)) last_id = m;
        }
        if (has_ptr && last_id != NONE && rp + 1 < pb && (rl_ceq(f, rp + 1, "(") || rl_ceq(f, rp + 1, "["))) {
            omit = last_id;
            break;
        }
    }
    if (omit == NONE) {
        /* Find end before any trailing array bounds `[...]`. */
        u32 base_end = pb;
        while (base_end > pa && rl_ceq(f, base_end - 1, "]")) {
            u32 lb = f->match[base_end - 1];
            if (lb == NONE || lb < pa) break;
            base_end = lb;
        }
        if (base_end > pa + 1 && rl_cident(f, base_end - 1) && !is_type_kw_or_qual(f, base_end - 1) &&
            !rl_ceq(f, base_end - 2, "::")) {
            omit = base_end - 1;
        }
    }

    /* Check top-level const/volatile to drop (C++ ignores top-level cv-qualifiers on parameter types). */
    bool has_indirection = false;
    u32 last_star = NONE;
    for (u32 k = pa; k < pb; k++) {
        if (k == omit) continue;
        if (rl_ceq(f, k, "*") || rl_ceq(f, k, "&")) {
            has_indirection = true;
            if (rl_ceq(f, k, "*")) last_star = k;
        }
    }
    for (u32 k = pa; k < pb; k++) {
        if (k == omit) continue;
        /* Drop top-level const/volatile when no pointer/ref at all, or after the last '*' (not inside parens). */
        if (rl_ceq(f, k, "const") || rl_ceq(f, k, "volatile")) {
            if (!has_indirection) continue;
            if (last_star != NONE && k > last_star) {
                bool after_only_cv_or_omit = true;
                for (u32 m = last_star + 1; m < pb; m++) {
                    if (m == omit) continue;
                    if (!rl_ceq(f, m, "const") && !rl_ceq(f, m, "volatile")) {
                        after_only_cv_or_omit = false;
                        break;
                    }
                }
                if (after_only_cv_or_omit) continue;
            }
        }
        const Tok *t = rl_ctok(f, k);
        sb_append_tok_norm(sb, f->text + t->off, t->len, tparams);
    }
}

static char *build_body_sig_key(const SrcFile *f, const Body *b, bool *templated_out) {
    StrList tparams = {0};
    bool tpl = false;
    /* Collect template parameters from enclosing templated classes first (outermost -> innermost). */
    if (b->cls != NONE) {
        u32 chain[16];
        size_t nc = 0;
        for (u32 ci = b->cls; ci != NONE && nc < COUNTOF(chain); ci = f->classes.data[ci].owner) {
            chain[nc++] = ci;
        }
        for (size_t i = nc; i-- > 0;) {
            const ClassDef *cd = &f->classes.data[chain[i]];
            if (cd->templated) {
                tpl = true;
                collect_preceding_tparams(f, cd->key_tok, &tparams);
            }
        }
    }
    if (collect_preceding_tparams(f, b->sig, &tparams)) tpl = true;
    if (strchr(b->name, '<')) tpl = true;
    *templated_out = tpl;

    StrBuf sb = {0};
    normalize_name_str(b->name, &tparams, &sb);
    sb_putc(&sb, '(');
    u32 lp = b->lparen, rp = b->rparen;
    if (lp != NONE && rp != NONE && rp > lp) {
        bool only_void = (rp == lp + 2 && rl_ceq(f, lp + 1, "void"));
        if (!only_void) {
            u32 cur = lp + 1;
            bool first = true;
            while (cur < rp) {
                u32 end = cur;
                int pd = 0, ad = 0, bd = 0;
                while (end < rp) {
                    if (rl_ceq(f, end, "(")) pd++;
                    else if (rl_ceq(f, end, ")") && pd) pd--;
                    else if (rl_ceq(f, end, "<")) ad++;
                    else if (rl_ceq(f, end, ">") && ad) ad--;
                    else if (rl_ceq(f, end, "[")) bd++;
                    else if (rl_ceq(f, end, "]") && bd) bd--;
                    else if (rl_ceq(f, end, ",") && !pd && !ad && !bd) break;
                    end++;
                }
                if (!first) sb_putc(&sb, ',');
                first = false;
                normalize_one_param(f, cur, end, &tparams, &sb);
                cur = end < rp ? end + 1 : rp;
            }
        }
    }
    sb_putc(&sb, ')');
    /* Trailing cv-qualifiers between ')' and '{' (before any ':' ctor init list or 'throw'). */
    if (rp != NONE && b->open != NONE) {
        for (u32 k = rp + 1; k < b->open; k++) {
            if (rl_ceq(f, k, ":") || rl_ceq(f, k, "throw")) break;
            if (rl_ceq(f, k, "const")) sb_puts(&sb, " const");
            else if (rl_ceq(f, k, "volatile")) sb_puts(&sb, " volatile");
        }
    }
    strlist_free(&tparams);
    return sb_detach(&sb);
}

bool rules_scan_file_defs(const char *path, RulesFuncDefVec *out) {
    memset(out, 0, sizeof *out);
    char *abs = fs_abspath(path);
    SrcFile sf;
    if (!rl_src_load(&sf, abs, path)) {
        free(abs);
        return false;
    }
    free(abs);
    RulesResult dummy = {0};
    Run run = {&dummy, NULL, {0}, NULL};
    rl_parse_brackets(&sf);
    rl_parse_structure(&run, &sf);

    CondSnapVec snaps = {0};
    build_cond_snaps(&sf, &snaps);

    for (size_t i = 0; i < sf.bodies.len; i++) {
        const Body *b = &sf.bodies.data[i];
        if (!b->name || !*b->name) continue;
        RulesFuncDef d = {0};
        d.name = xstrdup(b->name);
        char *nk = rl_name_key(b->name);
        d.erased_name = rl_name_erased(nk);
        free(nk);
        d.sig_key = build_body_sig_key(&sf, b, &d.templated);
        d.line = b->sig < sf.code.len ? rl_ctok(&sf, b->sig)->line : 0;
        d.open_line = b->open < sf.code.len ? rl_ctok(&sf, b->open)->line : 0;
        d.close_line = b->close < sf.code.len ? rl_ctok(&sf, b->close)->line : 0;
        d.in_class = b->cls != NONE;
        copy_cond_at(&snaps, d.open_line ? d.open_line : d.line, &d.conds, &d.nconds);
        vec_push(out, d);
    }

    for (size_t i = 0; i < snaps.len; i++) free(snaps.data[i].stack);
    vec_free(&snaps);
    rl_src_free(&sf);
    rules_result_free(&dummy);
    return true;
}

void rules_funcdefs_free(RulesFuncDefVec *v) {
    for (size_t i = 0; i < v->len; i++) {
        free(v->data[i].name);
        free(v->data[i].erased_name);
        free(v->data[i].sig_key);
        free(v->data[i].conds);
    }
    vec_free(v);
}

bool rules_defs_exclusive(const RulesFuncDef *a, const RulesFuncDef *b) {
    for (size_t i = 0; i < a->nconds; i++) {
        for (size_t j = 0; j < b->nconds; j++) {
            if (a->conds[i].if_id == b->conds[j].if_id && a->conds[i].branch != b->conds[j].branch) return true;
        }
    }
    return false;
}
