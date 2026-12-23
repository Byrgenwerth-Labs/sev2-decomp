/* tempstops.c: mechanical management of VC9 -ZI temp-layout stops across units and headers (match.exe --temp-stops).
 *
 * Stops each claimed function that `match.exe` labels `temp layout: $T wrap` and lifts each such stop whose function
 * is MATCH again, honouring the SHARED linker rule for header inline functions, never touching functions stopped for
 * any other reason, and never moving any line. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "match.h"
#include "sev2/fs.h"
#include "sev2/srcdef.h"

const char TEMP_STOP_PREFIX[] = "// stop: VC9 -ZI temp layout";
const char TEMP_STOP_LINE[] =
    "// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)";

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

static bool is_standalone_open_brace(const char *s) {
    const char *p = skip_ws(s);
    if (*p != '{') return false;
    p = skip_ws(p + 1);
    return *p == '\0';
}

/* True if `line` contains a `//` comment outside string/char literals. */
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

static const char *slash_body(const char *s) {
    const char *p = skip_ws(s);
    if (p[0] != '/' || p[1] != '/') return NULL;
    return skip_ws(p + 2);
}

static bool is_any_annot(const char *s) {
    const char *p = slash_body(s);
    if (!p) return false;
    return str_prefix(p, "match:") || str_prefix(p, "data:") || str_prefix(p, "vtable:") || str_prefix(p, "addr:");
}

static bool parse_match_va(const char *s, u32 *va_out) {
    const char *p = slash_body(s);
    if (!p || !str_prefix(p, "match:")) return false;
    p = skip_ws(p + 6);
    const char *e = p;
    while (*e && *e != ' ' && *e != '\t') e++;
    char *tok = xstrndup(p, (size_t)(e - p));
    u32 va = 0;
    bool ok = str_iprefix(tok, "0x") && str_parse_u32(tok, &va);
    free(tok);
    if (ok) *va_out = va;
    return ok;
}

static void split_lines_preserve(const char *text, size_t len, StrList *out, bool *crlf_out, bool *trailing_nl_out) {
    *crlf_out = len >= 2 && memchr(text, '\r', len) != NULL;
    *trailing_nl_out = len > 0 && (text[len - 1] == '\n' || text[len - 1] == '\r');
    *out = str_split_lines(text, len);
}

/* The stop of an annotation at the end of a one-line definition's line: it ends that line. */
static void line_end_edit(char **line, const SrcLineMatch *lm, TempStopEdit *e) {
    const char *stop = srcdef_line_mark(*line + lm->marks, "stop:");
    if (e->op == TS_STOP) {
        if (stop || srcdef_line_mark(*line + lm->marks, "pending:")) {
            e->method = xstrdup("already has // stop: or // pending:");
            return;
        }
        size_t n = strlen(*line);
        while (n && ((*line)[n - 1] == ' ' || (*line)[n - 1] == '\t')) n--;
        char *with = xprintf("%.*s %s", (int)n, *line, TEMP_STOP_LINE);
        free(*line);
        *line = with;
        e->method = xstrdup("at the end of its line");
    } else {
        if (!stop || !str_prefix(stop, TEMP_STOP_PREFIX + 3)) {
            e->method = xstrdup("temp-layout // stop: line not found");
            return;
        }
        char *at = *line + (stop - *line);
        while (at > *line && at[-1] != '/') at--; /* past the `//` */
        at -= 2;
        while (at > *line && (at[-1] == ' ' || at[-1] == '\t')) at--;
        *at = 0;
        e->method = xstrdup("taken off the end of its line");
    }
    e->applied = true;
}

char *temp_stop_apply_text(const char *text, size_t len, TempStopEdit *edits, size_t nedits) {
    StrList lines = {0};
    bool crlf = false, trailing_nl = true;
    split_lines_preserve(text, len, &lines, &crlf, &trailing_nl);

    for (size_t ei = 0; ei < nedits; ei++) {
        TempStopEdit *e = &edits[ei];
        e->applied = false;
        free(e->method);
        e->method = NULL;
        if (e->op == TS_NONE || !e->annot_line || e->annot_line > lines.len) {
            e->method = xstrdup("annotation line out of range");
            continue;
        }
        size_t m = e->annot_line - 1;
        u32 found_va = 0;
        SrcLineMatch lm = {0};
        if (srcdef_line_match(lines.data[m], &lm) && lm.va == e->va) { /* at the end of the definition's line */
            line_end_edit(&lines.data[m], &lm, e);
            continue;
        }
        if (!parse_match_va(lines.data[m], &found_va) || found_va != e->va) {
            e->method = xstrdup("expected // match: annotation not found on line");
            continue;
        }
        size_t ind_len = (size_t)(skip_ws(lines.data[m]) - lines.data[m]);

        if (e->op == TS_STOP) {
            /* Guard: never touch if a // stop: or // pending: already follows in the annotation block. */
            bool already_marked = false;
            size_t code_idx = m + 1;
            for (; code_idx < lines.len; code_idx++) {
                const char *t = skip_ws(lines.data[code_idx]);
                if (!*t) continue;
                const char *cb = slash_body(t);
                if (!cb || is_any_annot(t)) break;
                if (str_prefix(cb, "stop:") || str_prefix(cb, "pending:")) already_marked = true;
            }
            if (already_marked) {
                e->method = xstrdup("already has // stop: or // pending:");
                continue;
            }

            /* Strategy 1: take the blank line immediately above // match:. */
            if (m > 0 && line_is_blank(lines.data[m - 1])) {
                char *stop_str = xprintf("%.*s%s", (int)ind_len, lines.data[m], TEMP_STOP_LINE);
                free(lines.data[m - 1]);
                lines.data[m - 1] = lines.data[m];
                lines.data[m] = stop_str;
                e->applied = true;
                e->method = xstrdup("blank line above");
                continue;
            }

            /* Strategy 2: blank line immediately below // match: before the signature. */
            if (m + 1 < code_idx && line_is_blank(lines.data[m + 1])) {
                free(lines.data[m + 1]);
                lines.data[m + 1] = xprintf("%.*s%s", (int)ind_len, lines.data[m], TEMP_STOP_LINE);
                e->applied = true;
                e->method = xstrdup("blank line below");
                continue;
            }

            /* Strategy 3: join the signature onto its standalone '{' line on the function's PDB line. */
            size_t brace_idx = 0;
            bool found_brace = false;
            for (size_t k = code_idx; k < lines.len && k < code_idx + 64; k++) {
                if (k > code_idx && is_any_annot(lines.data[k])) break;
                if (is_standalone_open_brace(lines.data[k])) {
                    brace_idx = k;
                    found_brace = true;
                    break;
                }
                if (strchr(lines.data[k], '{') != NULL) break;
            }
            if (found_brace && brace_idx > m + 1 && e->pdb_line > 0 && (u32)(brace_idx + 1) == e->pdb_line) {
                const char *prev = lines.data[brace_idx - 1];
                const char *prev_ws = skip_ws(prev);
                char *test = srcdef_test_name(prev); /* its constructor stands on its line, which must not move */
                free(test);
                if (*prev_ws && *prev_ws != '#' && !has_line_comment(prev) && !test) {
                    size_t plen = strlen(prev);
                    while (plen > 0 && (prev[plen - 1] == ' ' || prev[plen - 1] == '\t')) plen--;
                    char *joined = xprintf("%.*s {", (int)plen, prev);
                    char *stop_str = xprintf("%.*s%s", (int)ind_len, lines.data[m], TEMP_STOP_LINE);
                    free(lines.data[brace_idx]);
                    free(lines.data[brace_idx - 1]);
                    lines.data[brace_idx] = joined;
                    for (size_t k = brace_idx - 1; k > m + 1; k--) {
                        lines.data[k] = lines.data[k - 1];
                    }
                    lines.data[m + 1] = stop_str;
                    e->applied = true;
                    e->method = xstrdup("joined signature onto {");
                    continue;
                }
            }

            if (e->pdb_line > 0) {
                e->method = xprintf("no blank line above and '{' does not stand alone on PDB line %u", e->pdb_line);
            } else {
                e->method = xstrdup("no blank line above and no PDB line for '{'");
            }
        } else if (e->op == TS_LIFT) {
            /* Find the temp-layout // stop: line in the annotation block. */
            size_t s = 0;
            bool found_stop = false;
            const char *ts_body = TEMP_STOP_PREFIX + 3;
            const char *cb0 = (e->stop_line > e->annot_line && e->stop_line <= lines.len)
                                  ? slash_body(lines.data[e->stop_line - 1])
                                  : NULL;
            if (cb0 && str_prefix(cb0, ts_body)) {
                s = e->stop_line - 1;
                found_stop = true;
            } else {
                for (size_t k = m + 1; k < lines.len; k++) {
                    const char *t = skip_ws(lines.data[k]);
                    if (!*t) continue;
                    const char *cb = slash_body(t);
                    if (!cb || is_any_annot(t)) break;
                    if (str_prefix(cb, ts_body)) {
                        s = k;
                        found_stop = true;
                        break;
                    }
                }
            }
            if (!found_stop) {
                e->method = xstrdup("temp-layout // stop: line not found");
                continue;
            }
            free(lines.data[s]);
            for (size_t k = s; k > m; k--) {
                lines.data[k] = lines.data[k - 1];
            }
            lines.data[m] = xstrdup("");
            e->applied = true;
            e->method = xstrdup("blank line restored");
        }
    }

    StrBuf out = {0};
    const char *eol = crlf ? "\r\n" : "\n";
    for (size_t i = 0; i < lines.len; i++) {
        sb_puts(&out, lines.data[i]);
        if (i + 1 < lines.len || trailing_nl) sb_puts(&out, eol);
    }
    strlist_free(&lines);
    return sb_detach(&out);
}

/* ---- tracker across units --------------------------------------------------------------------------------------- */

typedef struct {
    u32 va;
    char *name;
    char *file;      /* absolute path holding // match: */
    u32 annot_line;  /* 1-based */
    u32 stop_line;   /* 1-based (if temp_stop) */
    u32 pdb_line;    /* PDB first line entry */
    bool have_annot;
    bool stop, temp_stop, pending;
    /* owning unit verdict (when !f->shared) */
    bool owner_seen;
    Status owner_status;
    bool owner_temp_layout;
    char *owner_unit;
    /* shared unit verdict (when f->shared && !unit_exists_for_module(c, f->owner)) */
    bool shared_seen;
    bool shared_any_match;
    bool shared_any_temp;
    bool shared_any_other_fail;
    char *shared_unit;
} TrackedFunc;

struct TempStopTracker {
    Ctx *c;
    VEC(TrackedFunc) funcs;
    U32Map by_va; /* va -> index + 1 into funcs */
};

TempStopTracker *temp_stops_new(Ctx *c) {
    TempStopTracker *t = xcalloc(1, sizeof *t);
    t->c = c;
    return t;
}

static TrackedFunc *get_tracked(TempStopTracker *t, u32 va) {
    bool ins = false;
    u64 *slot = umap_put(&t->by_va, va, &ins);
    if (ins) {
        TrackedFunc *tf = vec_push_zero(&t->funcs);
        *slot = t->funcs.len;
        tf->va = va;
        const PdbFunc *pf = pdbtab_func_at(&t->c->tabs, va);
        if (pf) {
            tf->name = xstrdup(pf->name);
            tf->pdb_line = pf->line;
        }
        return tf;
    }
    return &t->funcs.data[*slot - 1];
}

void temp_stops_record(TempStopTracker *t, const Unit *u, const AnnotList *annots, const UnitResult *r) {
    for (size_t i = 0; i < annots->len; i++) {
        const Annot *a = &annots->data[i];
        if (a->kind != ANNOT_MATCH) continue;
        TrackedFunc *tf = get_tracked(t, a->va);
        if (!tf->have_annot) {
            tf->have_annot = true;
            tf->file = xstrdup(a->file);
            tf->annot_line = a->line;
            tf->stop = a->stop;
            tf->temp_stop = a->temp_stop;
            tf->stop_line = a->stop_line;
            tf->pending = a->pending;
        }
    }

    for (size_t i = 0; i < r->nfuncs; i++) {
        const FuncResult *f = &r->funcs[i];
        if (!f->pdb || f->status == ST_MISSING || f->status == ST_EXTRA) continue;
        const u64 *slot = umap_get(&t->by_va, f->va);
        if (!slot) continue;
        TrackedFunc *tf = &t->funcs.data[*slot - 1];
        if (!tf->name && f->name) tf->name = xstrdup(f->name);

        if (!f->shared) {
            tf->owner_seen = true;
            tf->owner_status = f->status;
            tf->owner_temp_layout = f->temp_layout;
            if (!tf->owner_unit) tf->owner_unit = xstrdup(u->rel);
        } else if (unit_exists_for_module(t->c, f->owner)) {
            /* Per the SHARED rule, the owning module is a unit under src\ so its copy decides. */
            continue;
        } else {
            tf->shared_seen = true;
            if (f->status == ST_MATCH) {
                tf->shared_any_match = true;
                free(tf->shared_unit);
                tf->shared_unit = xstrdup(u->rel);
            } else if (f->status == ST_DIFF && f->temp_layout) {
                tf->shared_any_temp = true;
                if (!tf->shared_unit) tf->shared_unit = xstrdup(u->rel);
            } else {
                tf->shared_any_other_fail = true;
            }
        }
    }
}

typedef struct {
    const TrackedFunc *tf;
    TempStopOp op;
    const char *decider;
} PlannedAction;

static int cmp_action(const void *a, const void *b) {
    const PlannedAction *x = a, *y = b;
    int c = str_icmp(x->tf->file, y->tf->file);
    if (c) return c;
    if (x->tf->annot_line != y->tf->annot_line) return x->tf->annot_line < y->tf->annot_line ? -1 : 1;
    return x->tf->va < y->tf->va ? -1 : x->tf->va > y->tf->va ? 1 : 0;
}

static const char *shown_path(const Ctx *c, const char *path) {
    size_t n = c->root ? strlen(c->root) : 0;
    if (n && str_iprefix(path, c->root) && path[n] == '\\') return path + n + 1;
    return path;
}

int temp_stops_finish(TempStopTracker *t, bool do_write, size_t nunits) {
    VEC(PlannedAction) actions = {0};
    for (size_t i = 0; i < t->funcs.len; i++) {
        const TrackedFunc *tf = &t->funcs.data[i];
        if (!tf->have_annot || !tf->file) continue;
        /* Never touch functions stopped for another reason or marked // pending:. */
        if (tf->pending || (tf->stop && !tf->temp_stop)) continue;

        bool is_match = false, is_temp_fail = false;
        const char *decider = NULL;
        if (tf->owner_seen) {
            is_match = (tf->owner_status == ST_MATCH);
            is_temp_fail = (tf->owner_status == ST_DIFF && tf->owner_temp_layout);
            decider = tf->owner_unit;
        } else if (tf->shared_seen) {
            is_match = tf->shared_any_match;
            is_temp_fail = (!tf->shared_any_match && tf->shared_any_temp && !tf->shared_any_other_fail);
            decider = tf->shared_unit;
        } else {
            continue;
        }

        TempStopOp op = TS_NONE;
        if (!tf->stop && is_temp_fail) op = TS_STOP;
        else if (tf->temp_stop && is_match) op = TS_LIFT;
        if (op == TS_NONE) continue;

        PlannedAction pa = {tf, op, decider ? decider : ""};
        vec_push(&actions, pa);
    }
    if (actions.len > 1) qsort(actions.data, actions.len, sizeof *actions.data, cmp_action);

    u32 nstop = 0, nlift = 0, nblocked = 0;
    int rc = 0;

    for (size_t i = 0; i < actions.len;) {
        const char *file = actions.data[i].tf->file;
        size_t j = i + 1;
        while (j < actions.len && str_ieq(actions.data[j].tf->file, file)) j++;
        size_t cnt = j - i;

        char *data = NULL;
        size_t size = 0;
        if (!fs_read_text(file, &data, &size, NULL)) {
            fprintf(stderr, "match: --temp-stops: %s: %s\n", file, err_msg());
            rc = 1;
            i = j;
            continue;
        }

        TempStopEdit *edits = xcalloc(cnt, sizeof *edits);
        for (size_t k = 0; k < cnt; k++) {
            const PlannedAction *pa = &actions.data[i + k];
            edits[k].va = pa->tf->va;
            edits[k].annot_line = pa->tf->annot_line;
            edits[k].stop_line = pa->tf->stop_line;
            edits[k].pdb_line = pa->tf->pdb_line;
            edits[k].op = pa->op;
        }

        char *updated = temp_stop_apply_text(data, size, edits, cnt);
        free(data);

        bool any_applied = false;
        const char *disp = shown_path(t->c, file);
        for (size_t k = 0; k < cnt; k++) {
            const PlannedAction *pa = &actions.data[i + k];
            const char *name = pa->tf->name ? pa->tf->name : "?";
            if (edits[k].applied) {
                any_applied = true;
                if (pa->op == TS_STOP) {
                    nstop++;
                    printf("STOP     0x%08X  %s:%u  %s  (%s; %s)\n", pa->tf->va, disp, pa->tf->annot_line, name,
                           edits[k].method ? edits[k].method : "", pa->decider);
                } else {
                    nlift++;
                    printf("LIFT     0x%08X  %s:%u  %s  (%s; %s)\n", pa->tf->va, disp, pa->tf->annot_line, name,
                           edits[k].method ? edits[k].method : "", pa->decider);
                }
            } else {
                nblocked++;
                rc = 1;
                printf("BLOCKED  0x%08X  %s:%u  %s  (%s)\n", pa->tf->va, disp, pa->tf->annot_line, name,
                       edits[k].method ? edits[k].method : "cannot edit without moving a line");
            }
            free(edits[k].method);
        }

        if (do_write && any_applied) {
            if (!fs_write_atomic(file, updated, strlen(updated))) {
                fprintf(stderr, "match: --temp-stops: writing %s: %s\n", file, err_msg());
                rc = 1;
            }
        }
        free(updated);
        free(edits);
        i = j;
    }

    printf("temp-stops: %zu unit%s: %u %s, %u %s, %u blocked%s\n", nunits, nunits == 1 ? "" : "s", nstop,
           do_write ? "stopped" : "to stop", nlift, do_write ? "lifted" : "to lift", nblocked,
           (!do_write && (nstop || nlift)) ? " (dry-run; pass --write to apply)" : "");

    vec_free(&actions);
    temp_stops_free(t);
    return rc;
}

void temp_stops_free(TempStopTracker *t) {
    if (!t) return;
    for (size_t i = 0; i < t->funcs.len; i++) {
        free(t->funcs.data[i].name);
        free(t->funcs.data[i].file);
        free(t->funcs.data[i].owner_unit);
        free(t->funcs.data[i].shared_unit);
    }
    vec_free(&t->funcs);
    umap_free(&t->by_va);
    free(t);
}
