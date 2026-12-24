/* stop.c: line-neutral insertion and removal of `// stop:` annotations (pdbx.exe stop, docs/pdbx.md).
 *
 * Inserts `// stop: <reason>` after a `// match:` (or `// data:`) annotation without moving any annotated function's
 * lines, by removing one unprotected blank line above the annotation (or replacing a blank between the annotation
 * and definition, or joining the signature onto a standalone `{` on the function's PDB line). `--lift` removes a
 * `// stop:` line and restores a blank line above the annotation so every line below stays in place. */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pdbx.h"
#include "sev2/config.h"
#include "sev2/fs.h"
#include "sev2/srcdef.h"

static u64 parse_num(const char *s) {
    u64 v = 0;
    if (*s && !str_parse_u64(s, &v)) v = 0;
    return v;
}

static bool line_is_blank(const char *s) {
    for (; *s; s++) {
        if (*s != ' ' && *s != '\t' && *s != '\r') return false;
    }
    return true;
}

static const char *skip_ws(const char *s) {
    while (*s == ' ' || *s == '\t') s++;
    return s;
}

static bool is_ident_ch(char c) { return isalnum((unsigned char)c) || c == '_'; }

static bool has_word(const char *s, const char *kw) {
    size_t n = strlen(kw);
    for (const char *p = s; *p; p++) {
        if ((p == s || !is_ident_ch(p[-1])) && strncmp(p, kw, n) == 0 && !is_ident_ch(p[n])) return true;
    }
    return false;
}

static const char *slash_body(const char *s) {
    const char *p = skip_ws(s);
    if (p[0] != '/' || p[1] != '/') return NULL;
    return skip_ws(p + 2);
}

static bool is_any_annot_line(const char *s) {
    const char *p = slash_body(s);
    if (!p) return false;
    return str_prefix(p, "match:") || str_prefix(p, "data:") || str_prefix(p, "vtable:") || str_prefix(p, "addr:");
}

static bool is_stop_or_pending_line(const char *s) {
    const char *p = slash_body(s);
    if (!p) return false;
    return str_prefix(p, "stop:") || str_prefix(p, "pending:");
}

/* Reads a `// match:` line's address, or those of a `// data:` line (several: a template's instances) into *vas. */
static bool parse_annot_vas(const char *s, bool *is_match_out, U32Vec *vas) {
    const char *p = slash_body(s);
    if (!p) return false;
    bool is_match = false;
    if (str_prefix(p, "match:")) {
        is_match = true;
        p = skip_ws(p + 6);
    } else if (str_prefix(p, "data:")) {
        is_match = false;
        p = skip_ws(p + 5);
    } else {
        return false;
    }
    const char *end = NULL;
    if (!srcdef_addrs(p, vas, &end) || *end || (is_match && vas->len > 1)) {
        vas->len = 0;
        return false;
    }
    *is_match_out = is_match;
    return true;
}

static bool is_standalone_open_brace(const char *s) {
    const char *p = skip_ws(s);
    if (*p != '{') return false;
    p = skip_ws(p + 1);
    return *p == '\0';
}

static bool has_line_comment(const char *line) {
    bool in_str = false, in_chr = false;
    for (const char *p = line; *p; p++) {
        if (*p == '\\' && (in_str || in_chr) && p[1]) {
            p++;
            continue;
        }
        if (*p == '"' && !in_chr) in_str = !in_str;
        else if (*p == '\'' && !in_str) in_chr = !in_chr;
        else if (!in_str && !in_chr && p[0] == '/' && p[1] == '/') return true;
    }
    return false;
}

static void advance_block_comment(const char *line, bool *in_block) {
    bool in_str = false, in_chr = false;
    for (const char *p = line; *p;) {
        if (*in_block) {
            if (p[0] == '*' && p[1] == '/') {
                *in_block = false;
                p += 2;
            } else {
                p++;
            }
            continue;
        }
        if (in_str) {
            if (*p == '\\' && p[1]) p += 2;
            else if (*p == '"') { in_str = false; p++; }
            else p++;
            continue;
        }
        if (in_chr) {
            if (*p == '\\' && p[1]) p += 2;
            else if (*p == '\'') { in_chr = false; p++; }
            else p++;
            continue;
        }
        if (p[0] == '/' && p[1] == '/') break;
        if (p[0] == '/' && p[1] == '*') {
            *in_block = true;
            p += 2;
            continue;
        }
        if (*p == '"') in_str = true;
        else if (*p == '\'') in_chr = true;
        p++;
    }
}

static bool find_func_braces(const StrList *lines, size_t start_idx, u32 *open_line_out, u32 *close_line_out) {
    bool in_block = false, in_pp = false;
    int paren_depth = 0, brace_depth = 0;
    u32 open_line = 0;

    for (size_t i = start_idx; i < lines->len; i++) {
        const char *line = lines->data[i];
        if (!in_block && !in_pp && brace_depth == 0 && open_line == 0 && i > start_idx && is_any_annot_line(line)) {
            return false;
        }
        const char *p = line;
        bool in_str = false, in_chr = false;
        if (!in_block && !in_pp) {
            if (*skip_ws(p) == '#') {
                size_t len = strlen(line);
                in_pp = len > 0 && line[len - 1] == '\\';
                continue;
            }
        } else if (in_pp) {
            size_t len = strlen(line);
            in_pp = len > 0 && line[len - 1] == '\\';
            continue;
        }
        while (*p) {
            if (in_block) {
                if (p[0] == '*' && p[1] == '/') { in_block = false; p += 2; }
                else p++;
                continue;
            }
            if (in_str) {
                if (*p == '\\' && p[1]) p += 2;
                else if (*p == '"') { in_str = false; p++; }
                else p++;
                continue;
            }
            if (in_chr) {
                if (*p == '\\' && p[1]) p += 2;
                else if (*p == '\'') { in_chr = false; p++; }
                else p++;
                continue;
            }
            if (p[0] == '/' && p[1] == '/') break;
            if (p[0] == '/' && p[1] == '*') { in_block = true; p += 2; continue; }
            if (*p == '"') { in_str = true; p++; continue; }
            if (*p == '\'') { in_chr = true; p++; continue; }
            if (brace_depth == 0) {
                if (*p == '(') paren_depth++;
                else if (*p == ')' && paren_depth > 0) paren_depth--;
                else if (*p == ';' && paren_depth == 0) return false;
                else if (*p == '{' && paren_depth == 0) {
                    open_line = (u32)(i + 1);
                    brace_depth = 1;
                }
            } else {
                if (*p == '{') brace_depth++;
                else if (*p == '}') {
                    if (--brace_depth == 0) {
                        *open_line_out = open_line;
                        *close_line_out = (u32)(i + 1);
                        return true;
                    }
                }
            }
            p++;
        }
    }
    return false;
}

typedef struct {
    u32 va;
    bool is_match;
    u32 annot_line; /* 1-based */
    u32 open_line;  /* 1-based (0 for // data: or when no braces found) */
    u32 close_line; /* 1-based */
    bool line_end;  /* at the end of the definition's own line (srcdef_line_match, srcdef_line_data) */
    bool listed;    /* one of several addresses, a template's instances: a stop there would bound them all */
} AnnotSpan;

typedef VEC(AnnotSpan) AnnotSpanVec;

static void scan_annots(const StrList *lines, AnnotSpanVec *out) {
    bool in_block = false;
    for (size_t i = 0; i < lines->len; i++) {
        const char *line = lines->data[i];
        bool is_match = false;
        U32Vec vas = {0};
        SrcLineMatch lm = {0};
        SrcLineData ld;
        const char *bad = NULL;
        if (!in_block && srcdef_line_match(line, &lm)) {
            AnnotSpan sp = {lm.va, true, (u32)(i + 1), (u32)(i + 1), (u32)(i + 1), true, false};
            vec_push(out, sp);
        } else if (!in_block && srcdef_line_data(lines, i, &ld, &bad)) {
            for (size_t k = 0; k < ld.vas.len; k++) {
                AnnotSpan sp = {ld.vas.data[k], false, (u32)(i + 1), 0, 0, true, ld.vas.len > 1};
                vec_push(out, sp);
            }
            vec_free(&ld.vas);
        } else if (!in_block && parse_annot_vas(line, &is_match, &vas)) {
            u32 open_line = 0, close_line = 0;
            if (is_match) {
                size_t j = i + 1;
                bool skip_blk = false;
                while (j < lines->len) {
                    if (skip_blk) {
                        advance_block_comment(lines->data[j], &skip_blk);
                        j++;
                        continue;
                    }
                    const char *t = skip_ws(lines->data[j]);
                    if (!*t) { j++; continue; }
                    if (t[0] == '/' && t[1] == '*') {
                        const char *cl = strstr(t + 2, "*/");
                        if (!cl) { skip_blk = true; j++; continue; }
                        const char *after = skip_ws(cl + 2);
                        if (!*after || (after[0] == '/' && after[1] == '/')) { j++; continue; }
                        break;
                    }
                    if (t[0] == '/' && t[1] == '/' && !is_any_annot_line(t)) { j++; continue; }
                    break;
                }
                if (j < lines->len && !is_any_annot_line(lines->data[j])) {
                    find_func_braces(lines, j, &open_line, &close_line);
                }
            }
            for (size_t k = 0; k < vas.len; k++) {
                AnnotSpan sp = {vas.data[k], is_match, (u32)(i + 1), open_line, close_line, false, vas.len > 1};
                vec_push(out, sp);
            }
        }
        vec_free(&vas);
        advance_block_comment(line, &in_block);
    }
}

/* Where the marks of an annotation at the end of 0-based line `m` start (srcdef_line_match, srcdef_line_data). */
static const char *line_end_marks(const StrList *lines, size_t m) {
    const char *line = lines->data[m], *bad = NULL;
    SrcLineMatch lm = {0};
    if (srcdef_line_match(line, &lm)) return line + lm.marks;
    SrcLineData ld;
    if (!srcdef_line_data(lines, m, &ld, &bad)) return line + strlen(line);
    vec_free(&ld.vas);
    return line + ld.marks;
}

/* Marks lines where blank lines must NEVER be deleted: inside multiline block comments, backslash-continued macros,
 * non-annotated function bodies, and every annotated function body other than `skip_annot_idx`. */
static u8 *mark_protected(const StrList *lines, const AnnotSpanVec *spans, size_t skip_annot_idx) {
    u8 *prot = xcalloc(lines->len ? lines->len : 1, 1);
    for (size_t k = 0; k < spans->len; k++) {
        if (k == skip_annot_idx || !spans->data[k].open_line) continue;
        for (u32 l = spans->data[k].annot_line; l <= spans->data[k].close_line && l <= lines->len; l++) {
            prot[l - 1] = 1;
        }
    }

    bool in_block = false, in_pp = false;
    int paren_depth = 0;
    bool saw_paren = false, saw_assign = false;
    int func_brace_depth = 0;

    for (size_t i = 0; i < lines->len; i++) {
        const char *line = lines->data[i];
        if (in_block || in_pp || func_brace_depth > 0) prot[i] = 1;

        if (!in_block && !in_pp && *skip_ws(line) == '#') {
            size_t len = strlen(line);
            if (len > 0 && line[len - 1] == '\\') {
                in_pp = true;
                prot[i] = 1;
            }
            continue;
        } else if (in_pp) {
            prot[i] = 1;
            size_t len = strlen(line);
            in_pp = len > 0 && line[len - 1] == '\\';
            continue;
        }

        bool in_str = false, in_chr = false;
        for (const char *p = line; *p;) {
            if (in_block) {
                if (p[0] == '*' && p[1] == '/') { in_block = false; p += 2; }
                else p++;
                continue;
            }
            if (in_str) {
                if (*p == '\\' && p[1]) p += 2;
                else if (*p == '"') { in_str = false; p++; }
                else p++;
                continue;
            }
            if (in_chr) {
                if (*p == '\\' && p[1]) p += 2;
                else if (*p == '\'') { in_chr = false; p++; }
                else p++;
                continue;
            }
            if (p[0] == '/' && p[1] == '/') break;
            if (p[0] == '/' && p[1] == '*') { in_block = true; p += 2; continue; }
            if (*p == '"') { in_str = true; p++; continue; }
            if (*p == '\'') { in_chr = true; p++; continue; }

            if (func_brace_depth > 0) {
                if (*p == '{') func_brace_depth++;
                else if (*p == '}') {
                    func_brace_depth--;
                    if (func_brace_depth == 0) saw_paren = saw_assign = false;
                }
                p++;
                continue;
            }

            if (*p == '(') {
                if (paren_depth == 0) saw_paren = true;
                paren_depth++;
            } else if (*p == ')' && paren_depth > 0) {
                paren_depth--;
            } else if (*p == '=' && paren_depth == 0) {
                saw_assign = true;
            } else if (*p == ';' && paren_depth == 0) {
                saw_paren = saw_assign = false;
            } else if (*p == '{' && paren_depth == 0) {
                if (saw_paren && !saw_assign) {
                    func_brace_depth = 1;
                    prot[i] = 1;
                }
                saw_paren = saw_assign = false;
            } else if (*p == '}' && paren_depth == 0) {
                saw_paren = saw_assign = false;
            }
            p++;
        }
        if (in_block || func_brace_depth > 0) prot[i] = 1;
    }
    return prot;
}

static bool verify_spans_preserved(const AnnotSpanVec *before, const StrList *after_lines) {
    AnnotSpanVec after = {0};
    scan_annots(after_lines, &after);
    bool ok = (before->len == after.len);
    for (size_t i = 0; ok && i < before->len; i++) {
        if (before->data[i].va != after.data[i].va || before->data[i].is_match != after.data[i].is_match) {
            ok = false;
        } else if (before->data[i].is_match &&
                   (before->data[i].open_line != after.data[i].open_line ||
                    before->data[i].close_line != after.data[i].close_line)) {
            ok = false;
        }
    }
    vec_free(&after);
    return ok;
}

static char *join_lines_preserve(const StrList *lines, bool crlf, bool trailing_nl) {
    StrBuf out = {0};
    const char *eol = crlf ? "\r\n" : "\n";
    for (size_t i = 0; i < lines->len; i++) {
        sb_puts(&out, lines->data[i]);
        if (i + 1 < lines->len || trailing_nl) sb_puts(&out, eol);
    }
    return sb_detach(&out);
}

static char *normalize_reason(const char *reason) {
    if (!reason) return NULL;
    char *copy = xstrdup(reason);
    char *s = str_trim(copy);
    if (str_prefix(s, "//")) {
        s = (char *)skip_ws(s + 2);
        if (str_prefix(s, "stop:")) s = (char *)skip_ws(s + 5);
    }
    char *res = *s ? xstrdup(s) : NULL;
    free(copy);
    return res;
}

void stop_plan_free(StopPlan *p) {
    if (!p) return;
    free(p->method);
    free(p->stop_text);
    memset(p, 0, sizeof *p);
}

/* ---- pure line-neutral insert and lift ------------------------------------------------------------------------ */

char *stop_insert_text(const char *text, size_t len, u32 va, u32 pdb_line, const char *reason, StopPlan *plan) {
    memset(plan, 0, sizeof *plan);
    char *clean_reason = normalize_reason(reason);
    if (!clean_reason) {
        plan->method = xstrdup("stop reason must not be empty");
        return NULL;
    }

    bool crlf = len >= 2 && memchr(text, '\r', len) != NULL;
    bool trailing_nl = len > 0 && (text[len - 1] == '\n' || text[len - 1] == '\r');
    StrList lines = str_split_lines(text, len);

    AnnotSpanVec spans = {0};
    scan_annots(&lines, &spans);

    size_t target_k = spans.len;
    for (size_t k = 0; k < spans.len; k++) {
        if (spans.data[k].va == va) {
            target_k = k;
            break;
        }
    }
    if (target_k == spans.len) {
        plan->method = xprintf("0x%08X: no // match: or // data: annotation found in file", va);
        free(clean_reason);
        vec_free(&spans);
        strlist_free(&lines);
        return NULL;
    }

    const AnnotSpan *sp = &spans.data[target_k];
    size_t m = sp->annot_line - 1;
    plan->annot_line = sp->annot_line;
    if (sp->listed) {
        plan->method = xprintf("0x%08X: line %u lists several instances, which one // stop: would all bound", va,
                               sp->annot_line);
        free(clean_reason);
        vec_free(&spans);
        strlist_free(&lines);
        return NULL;
    }
    size_t ind_len = (size_t)(skip_ws(lines.data[m]) - lines.data[m]);
    char *stop_str = xprintf("%.*s// stop: %s", (int)ind_len, lines.data[m], clean_reason);
    plan->stop_text = xprintf("// stop: %s", clean_reason);
    free(clean_reason);

    if (sp->line_end) { /* the stop ends the definition's line */
        char *line = lines.data[m], *result = NULL;
        const char *marks = line_end_marks(&lines, m);
        if (srcdef_line_mark(marks, "stop:") || srcdef_line_mark(marks, "pending:")) {
            plan->method = xstrdup("annotation already has // stop: or // pending:");
        } else {
            size_t n = strlen(line);
            while (n && (line[n - 1] == ' ' || line[n - 1] == '\t')) n--;
            lines.data[m] = xprintf("%.*s %s", (int)n, line, plan->stop_text);
            free(line);
            plan->stop_line = sp->annot_line;
            plan->method = xstrdup("at the end of the definition's line");
            plan->applied = true;
            result = join_lines_preserve(&lines, crlf, trailing_nl);
        }
        free(stop_str);
        vec_free(&spans);
        strlist_free(&lines);
        return result;
    }

    /* Guard: refuse if a // stop: or // pending: already exists in the annotation block. */
    size_t code_idx = m + 1;
    bool already_marked = false;
    for (; code_idx < lines.len; code_idx++) {
        const char *t = skip_ws(lines.data[code_idx]);
        if (!*t) continue;
        const char *cb = slash_body(t);
        if (!cb || is_any_annot_line(t)) break;
        if (str_prefix(cb, "stop:") || str_prefix(cb, "pending:")) already_marked = true;
    }
    if (already_marked) {
        plan->method = xstrdup("annotation already has // stop: or // pending:");
        free(stop_str);
        vec_free(&spans);
        strlist_free(&lines);
        return NULL;
    }

    u8 *prot = mark_protected(&lines, &spans, target_k);

    /* Walk upward over contiguous attached non-annotation // comments directly above // match:. */
    size_t bstart = m;
    while (bstart > 0 && !prot[bstart - 1]) {
        const char *prev = lines.data[bstart - 1];
        const char *pb = slash_body(prev);
        if (!pb || is_any_annot_line(prev) || is_stop_or_pending_line(prev)) break;
        bstart--;
    }

    /* Compute gap_lo: highest line above m we must not cross upward (any protected line, other annotation, or
     * __LINE__/ASURA_ASSERT statement). */
    size_t gap_lo = 0;
    for (size_t i = m; i-- > 0;) {
        const char *ln = lines.data[i];
        if (prot[i] || is_any_annot_line(ln) || is_stop_or_pending_line(ln) || has_word(ln, "__LINE__") ||
            has_word(ln, "ASURA_ASSERT")) {
            gap_lo = i + 1;
            break;
        }
    }

    bool done = false;

    /* Strategy 1a: blank line immediately above // match:. */
    if (!done && m > 0 && !prot[m - 1] && line_is_blank(lines.data[m - 1])) {
        free(lines.data[m - 1]);
        lines.data[m - 1] = lines.data[m];
        lines.data[m] = stop_str;
        plan->stop_line = (u32)(m + 1);
        plan->blank_line = (u32)m;
        plan->method = xstrdup("deleted blank line immediately above annotation");
        done = true;
    }

    /* Strategy 1b: blank line immediately above attached // comments. */
    if (!done && bstart > 0 && bstart < m && !prot[bstart - 1] && line_is_blank(lines.data[bstart - 1])) {
        free(lines.data[bstart - 1]);
        for (size_t k = bstart - 1; k < m; k++) lines.data[k] = lines.data[k + 1];
        lines.data[m] = stop_str;
        plan->stop_line = (u32)(m + 1);
        plan->blank_line = (u32)bstart;
        plan->method = xstrdup("deleted blank line above attached comment");
        done = true;
    }

    /* Strategy 2: blank line immediately below // match: before the definition. */
    if (!done && m + 1 < code_idx && !prot[m + 1] && line_is_blank(lines.data[m + 1])) {
        free(lines.data[m + 1]);
        lines.data[m + 1] = stop_str;
        plan->stop_line = (u32)(m + 2);
        plan->blank_line = (u32)(m + 2);
        plan->method = xstrdup("replaced blank line below annotation");
        done = true;
    }

    /* Strategy 3: nearest blank in a multi-line blank run within [gap_lo, m - 1]. */
    if (!done) {
        for (size_t i = m; i-- > gap_lo;) {
            if (prot[i] || !line_is_blank(lines.data[i])) continue;
            bool has_adj = (i > gap_lo && !prot[i - 1] && line_is_blank(lines.data[i - 1]));
            if (!has_adj) continue;
            free(lines.data[i]);
            for (size_t k = i; k < m; k++) lines.data[k] = lines.data[k + 1];
            lines.data[m] = stop_str;
            plan->stop_line = (u32)(m + 1);
            plan->blank_line = (u32)(i + 1);
            plan->method = xprintf("deleted blank line %u from blank run above annotation", (u32)(i + 1));
            done = true;
            break;
        }
    }

    /* Strategy 4: nearest single blank line within [gap_lo, m - 1]. */
    if (!done) {
        for (size_t i = m; i-- > gap_lo;) {
            if (prot[i] || !line_is_blank(lines.data[i])) continue;
            free(lines.data[i]);
            for (size_t k = i; k < m; k++) lines.data[k] = lines.data[k + 1];
            lines.data[m] = stop_str;
            plan->stop_line = (u32)(m + 1);
            plan->blank_line = (u32)(i + 1);
            plan->method = xprintf("deleted blank line %u above annotation", (u32)(i + 1));
            done = true;
            break;
        }
    }

    /* Strategy 5: for // match:, join the signature onto a standalone '{' on the function's PDB line. */
    if (!done && sp->is_match) {
        size_t brace_idx = 0;
        bool found_brace = false;
        for (size_t k = code_idx; k < lines.len && k < code_idx + 64; k++) {
            if (k > code_idx && is_any_annot_line(lines.data[k])) break;
            if (is_standalone_open_brace(lines.data[k])) {
                brace_idx = k;
                found_brace = true;
                break;
            }
            if (strchr(lines.data[k], '{') != NULL) break;
        }
        u32 target_brace = pdb_line ? pdb_line : sp->open_line;
        if (found_brace && brace_idx > m + 1 && target_brace > 0 && (u32)(brace_idx + 1) == target_brace) {
            const char *prev = lines.data[brace_idx - 1];
            const char *prev_ws = skip_ws(prev);
            char *test = srcdef_test_name(prev); /* its constructor stands on its line, which must not move */
            free(test);
            if (*prev_ws && *prev_ws != '#' && !has_line_comment(prev) && !test) {
                size_t plen = strlen(prev);
                while (plen > 0 && (prev[plen - 1] == ' ' || prev[plen - 1] == '\t')) plen--;
                char *joined = xprintf("%.*s {", (int)plen, prev);
                free(lines.data[brace_idx]);
                free(lines.data[brace_idx - 1]);
                lines.data[brace_idx] = joined;
                for (size_t k = brace_idx - 1; k > m + 1; k--) lines.data[k] = lines.data[k - 1];
                lines.data[m + 1] = stop_str;
                plan->stop_line = (u32)(m + 2);
                plan->blank_line = 0;
                plan->method = xprintf("joined signature onto standalone '{' on line %u", target_brace);
                done = true;
            }
        }
    }

    free(prot);

    if (!done) {
        free(stop_str);
        if (sp->is_match && (pdb_line || sp->open_line)) {
            plan->method = xprintf("no unprotected blank line above line %u (barrier at line %u) and '{' does not "
                                   "stand alone on line %u",
                                   sp->annot_line, (u32)gap_lo, pdb_line ? pdb_line : sp->open_line);
        } else {
            plan->method = xprintf("no unprotected blank line above line %u (barrier at line %u)", sp->annot_line,
                                   (u32)gap_lo);
        }
        vec_free(&spans);
        strlist_free(&lines);
        return NULL;
    }

    if (!verify_spans_preserved(&spans, &lines)) {
        free(plan->method);
        plan->method = xstrdup("internal check failed: edit would shift an annotated function's lines");
        vec_free(&spans);
        strlist_free(&lines);
        return NULL;
    }

    plan->applied = true;
    char *result = join_lines_preserve(&lines, crlf, trailing_nl);
    vec_free(&spans);
    strlist_free(&lines);
    return result;
}

char *stop_lift_text(const char *text, size_t len, u32 va, StopPlan *plan) {
    memset(plan, 0, sizeof *plan);
    bool crlf = len >= 2 && memchr(text, '\r', len) != NULL;
    bool trailing_nl = len > 0 && (text[len - 1] == '\n' || text[len - 1] == '\r');
    StrList lines = str_split_lines(text, len);

    AnnotSpanVec spans = {0};
    scan_annots(&lines, &spans);

    size_t target_k = spans.len;
    for (size_t k = 0; k < spans.len; k++) {
        if (spans.data[k].va == va) {
            target_k = k;
            break;
        }
    }
    if (target_k == spans.len) {
        plan->method = xprintf("0x%08X: no // match: or // data: annotation found in file", va);
        vec_free(&spans);
        strlist_free(&lines);
        return NULL;
    }

    const AnnotSpan *sp = &spans.data[target_k];
    size_t m = sp->annot_line - 1;
    plan->annot_line = sp->annot_line;

    if (sp->line_end) { /* the stop ends the definition's line */
        char *line = lines.data[m], *result = NULL;
        const char *mark = srcdef_line_mark(line_end_marks(&lines, m), "stop:");
        if (!mark) {
            plan->method = xprintf("0x%08X: no // stop: at the end of line %u", va, sp->annot_line);
        } else {
            char *at = line + (mark - line);
            while (at > line && at[-1] != '/') at--; /* past the `//` */
            at -= 2;
            plan->stop_line = sp->annot_line;
            plan->stop_text = xstrdup(at);
            while (at > line && (at[-1] == ' ' || at[-1] == '\t')) at--;
            *at = 0;
            plan->method = xprintf("removed // stop: from the end of line %u", sp->annot_line);
            plan->applied = true;
            result = join_lines_preserve(&lines, crlf, trailing_nl);
        }
        vec_free(&spans);
        strlist_free(&lines);
        return result;
    }

    /* Find the // stop: line in the annotation block. */
    size_t s = 0;
    bool found_stop = false;
    for (size_t k = m + 1; k < lines.len; k++) {
        const char *t = skip_ws(lines.data[k]);
        if (!*t) continue;
        const char *cb = slash_body(t);
        if (!cb || is_any_annot_line(t)) break;
        if (str_prefix(cb, "stop:")) {
            s = k;
            found_stop = true;
            break;
        }
    }
    if (!found_stop) {
        plan->method = xprintf("0x%08X: no // stop: line found after line %u", va, sp->annot_line);
        vec_free(&spans);
        strlist_free(&lines);
        return NULL;
    }

    plan->stop_line = (u32)(s + 1);
    plan->stop_text = xstrdup(skip_ws(lines.data[s]));

    /* Walk upward over contiguous attached non-annotation // comments directly above // match:. */
    size_t bstart = m;
    while (bstart > 0) {
        const char *prev = lines.data[bstart - 1];
        const char *pb = slash_body(prev);
        if (!pb || is_any_annot_line(prev) || is_stop_or_pending_line(prev)) break;
        bstart--;
    }

    /* Do not insert a blank line right after a backslash-continued macro line. */
    bool prev_cont = false;
    if (bstart > 0) {
        const char *prev = lines.data[bstart - 1];
        size_t plen = strlen(prev);
        prev_cont = plen > 0 && prev[plen - 1] == '\\';
    }

    if (prev_cont) {
        free(lines.data[s]);
        lines.data[s] = xstrdup("");
        plan->blank_line = (u32)(s + 1);
        plan->method = xprintf("replaced // stop: at line %u with blank line", (u32)(s + 1));
    } else {
        free(lines.data[s]);
        for (size_t k = s; k > bstart; k--) lines.data[k] = lines.data[k - 1];
        lines.data[bstart] = xstrdup("");
        plan->blank_line = (u32)(bstart + 1);
        plan->method = xprintf("removed // stop: at line %u and restored blank line at line %u", (u32)(s + 1),
                               (u32)(bstart + 1));
    }

    if (!verify_spans_preserved(&spans, &lines)) {
        free(plan->method);
        plan->method = xstrdup("internal check failed: edit would shift an annotated function's lines");
        vec_free(&spans);
        strlist_free(&lines);
        return NULL;
    }

    plan->applied = true;
    char *result = join_lines_preserve(&lines, crlf, trailing_nl);
    vec_free(&spans);
    strlist_free(&lines);
    return result;
}

/* ---- target lookup in <file> ---------------------------------------------------------------------------------- */

static bool ends_with_components(const char *full, const char *part, bool icase) {
    size_t nf = strlen(full), np = strlen(part);
    if (!np || nf < np) return false;
    bool tail = icase ? str_ieq(full + nf - np, part) : strcmp(full + nf - np, part) == 0;
    return tail && (nf == np || (nf > np + 1 && full[nf - np - 1] == ':' && full[nf - np - 2] == ':'));
}

static bool contains_icase(const char *s, const char *part) {
    for (; *s; s++) {
        if (str_iprefix(s, part)) return true;
    }
    return false;
}

typedef struct {
    u32 va;
    bool is_match;
    u32 annot_line;
    u32 pdb_line;
    const char *name;
    const char *mangled;
} FileTarget;

static bool resolve_file_target(Tables *ts, const StrList *lines, const char *arg, FileTarget *out) {
    memset(out, 0, sizeof *out);
    AnnotSpanVec spans = {0};
    scan_annots(lines, &spans);
    if (!spans.len) {
        fprintf(stderr, "pdbx stop: file contains no // match: or // data: annotations\n");
        vec_free(&spans);
        return false;
    }

    const Tsv *funcs = tables_get(ts, T_FUNCTIONS);
    int cf_va = tcol(funcs, "va"), cf_name = tcol(funcs, "name"), cf_mangled = tcol(funcs, "mangled");
    int cf_line = tcol(funcs, "line");
    U32Map func_row = {0};
    for (size_t i = 0; i < funcs->nrows; i++) {
        u32 va = (u32)parse_num(tsv_cell(funcs, i, (size_t)cf_va));
        if (va) umap_set(&func_row, va, i + 1);
    }

    const Tsv *globs = tables_get(ts, T_GLOBALS);
    int cg_va = tcol(globs, "va"), cg_name = tcol(globs, "name");
    U32Map glob_row = {0};
    for (size_t i = 0; i < globs->nrows; i++) {
        u32 va = (u32)parse_num(tsv_cell(globs, i, (size_t)cg_va));
        if (va && !umap_get(&glob_row, va)) umap_set(&glob_row, va, i + 1);
    }

    VEC(FileTarget) cands = {0};
    for (size_t i = 0; i < spans.len; i++) {
        FileTarget ft = {spans.data[i].va, spans.data[i].is_match, spans.data[i].annot_line, 0, "", ""};
        if (ft.is_match) {
            const u64 *rp = umap_get(&func_row, ft.va);
            if (rp) {
                size_t r = (size_t)(*rp - 1);
                ft.name = tsv_cell(funcs, r, (size_t)cf_name);
                ft.mangled = tsv_cell(funcs, r, (size_t)cf_mangled);
                ft.pdb_line = (u32)parse_num(tsv_cell(funcs, r, (size_t)cf_line));
            }
        } else {
            const u64 *rp = umap_get(&glob_row, ft.va);
            if (rp) ft.name = tsv_cell(globs, (size_t)(*rp - 1), (size_t)cg_name);
        }
        vec_push(&cands, ft);
    }

    bool ok = false;
    u32 va = 0;
    if (str_iprefix(arg, "0x") && str_parse_u32(arg, &va)) {
        for (size_t i = 0; i < cands.len; i++) {
            if (cands.data[i].va == va) {
                *out = cands.data[i];
                ok = true;
                break;
            }
        }
        if (!ok) fprintf(stderr, "pdbx stop: 0x%08X: no // match: or // data: annotation in file\n", va);
    } else {
        for (int rule = 0; rule < 4; rule++) {
            size_t found = 0, hits = 0;
            for (size_t i = 0; i < cands.len; i++) {
                const char *fn = cands.data[i].name;
                const char *mg = cands.data[i].mangled;
                bool yes = rule == 0   ? (strcmp(fn, arg) == 0 || (*mg && strcmp(mg, arg) == 0))
                           : rule == 1 ? ends_with_components(fn, arg, false)
                           : rule == 2 ? ends_with_components(fn, arg, true)
                                       : contains_icase(fn, arg);
                if (!yes) continue;
                found = i;
                hits++;
            }
            if (hits == 1) {
                *out = cands.data[found];
                ok = true;
                break;
            }
            if (hits > 1) {
                fprintf(stderr, "pdbx stop: \"%s\" matches %zu annotations in file; give more of the name or 0xVA:\n",
                        arg, hits);
                for (size_t i = 0; i < cands.len; i++) {
                    const char *fn = cands.data[i].name;
                    const char *mg = cands.data[i].mangled;
                    bool yes = rule == 0   ? (strcmp(fn, arg) == 0 || (*mg && strcmp(mg, arg) == 0))
                               : rule == 1 ? ends_with_components(fn, arg, false)
                               : rule == 2 ? ends_with_components(fn, arg, true)
                                           : contains_icase(fn, arg);
                    if (yes) fprintf(stderr, "  0x%08X  line %-5u  %s\n", cands.data[i].va, cands.data[i].annot_line, fn);
                }
                break;
            }
        }
        if (!ok) {
            /* Only print not-found if we didn't already print ambiguity above. */
            bool any_sub = false;
            for (size_t i = 0; i < cands.len; i++) {
                if (contains_icase(cands.data[i].name, arg) || (*cands.data[i].mangled && strcmp(cands.data[i].mangled, arg) == 0)) {
                    any_sub = true;
                }
            }
            if (!any_sub) fprintf(stderr, "pdbx stop: \"%s\": no matching // match: or // data: annotation in file\n", arg);
        }
    }

    vec_free(&cands);
    umap_free(&func_row);
    umap_free(&glob_row);
    vec_free(&spans);
    return ok;
}

static const char *shown_path(const char *root, const char *abs) {
    size_t n = root ? strlen(root) : 0;
    if (n && str_iprefix(abs, root) && abs[n] == '\\') return abs + n + 1;
    return abs;
}

static int stop_usage(void) {
    fprintf(stderr,
            "usage: pdbx.exe stop <file> <0xVA|name> \"<reason>\" [--write]\n"
            "       pdbx.exe stop --lift <file> <0xVA|name> [--write]\n");
    return 2;
}

int cmd_stop(Tables *ts, int argc, char **argv) {
    bool do_write = false, do_lift = false;
    const char *pos[4] = {0};
    int npos = 0;
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--write") == 0) do_write = true;
        else if (strcmp(argv[i], "--lift") == 0) do_lift = true;
        else if (argv[i][0] == '-' && argv[i][1] == '-') {
            fprintf(stderr, "pdbx stop: unknown option %s\n", argv[i]);
            return stop_usage();
        } else if (npos < 4) {
            pos[npos++] = argv[i];
        } else {
            return stop_usage();
        }
    }

    if (do_lift ? npos != 2 : npos != 3) return stop_usage();
    const char *file_arg = pos[0];
    const char *target_arg = pos[1];
    const char *reason_arg = do_lift ? NULL : pos[2];

    char *abs = fs_abspath(file_arg);
    if (!abs || !fs_is_file(abs)) {
        fprintf(stderr, "pdbx stop: %s: file not found\n", file_arg);
        free(abs);
        return 2;
    }

    char *text = NULL;
    size_t len = 0;
    if (!fs_read_text(abs, &text, &len, NULL)) {
        fprintf(stderr, "pdbx stop: %s: %s\n", file_arg, err_msg());
        free(abs);
        return 2;
    }

    StrList lines = str_split_lines(text, len);
    FileTarget ft;
    if (!resolve_file_target(ts, &lines, target_arg, &ft)) {
        strlist_free(&lines);
        free(text);
        free(abs);
        return 2;
    }
    strlist_free(&lines);

    StopPlan plan;
    char *updated = do_lift ? stop_lift_text(text, len, ft.va, &plan)
                            : stop_insert_text(text, len, ft.va, ft.pdb_line, reason_arg, &plan);
    free(text);

    const char *root = sev2_root();
    const char *disp = shown_path(root, abs);
    const char *name = *ft.name ? ft.name : "?";

    if (!plan.applied || !updated) {
        fprintf(stderr, "REFUSED  0x%08X  %s:%u  %s  (%s)\n", ft.va, disp, ft.annot_line, name,
                plan.method ? plan.method : "cannot edit without shifting lines");
        stop_plan_free(&plan);
        free(updated);
        free(abs);
        return 1;
    }

    if (do_lift) {
        printf("LIFT     0x%08X  %s:%u  %s\n", ft.va, disp, plan.annot_line, name);
        printf("  remove line %u: %s\n", plan.stop_line, plan.stop_text ? plan.stop_text : "");
        printf("  %s\n", plan.method ? plan.method : "");
    } else {
        printf("STOP     0x%08X  %s:%u  %s\n", ft.va, disp, plan.annot_line, name);
        printf("  insert line %u: %s\n", plan.stop_line, plan.stop_text ? plan.stop_text : "");
        printf("  %s\n", plan.method ? plan.method : "");
    }

    int rc = 0;
    if (do_write) {
        if (!fs_write_atomic(abs, updated, strlen(updated))) {
            fprintf(stderr, "pdbx stop: writing %s: %s\n", abs, err_msg());
            rc = 2;
        } else {
            printf("  wrote %s (lines unchanged)\n", disp);
        }
    } else {
        printf("  dry-run (lines unchanged; pass --write to apply)\n");
    }

    stop_plan_free(&plan);
    free(updated);
    free(abs);
    return rc;
}
