/* linealign: align annotated (`// match:`) functions in a .cpp unit or header so each opening brace lands on its
 * PDB first line entry, inserting or deleting blank lines only in gaps outside function bodies, never deleting a
 * non-blank line, and reporting per-function statement line differences against `lines.tsv` (docs/pdbx.md). */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pdbx.h"
#include "sev2/config.h"
#include "sev2/fs.h"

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

static bool is_source_ext(const char *path) {
    static const char *const E[] = {".c", ".cpp", ".cc", ".cxx", ".h", ".hpp", ".hxx", ".inl"};
    const char *ext = path_ext(path);
    for (size_t i = 0; i < COUNTOF(E); i++) {
        if (str_ieq(ext, E[i])) return true;
    }
    return false;
}

static int cmp_str_icase(const void *a, const void *b) {
    return str_icmp(*(char *const *)a, *(char *const *)b);
}

static const char *shown_path(const char *root, const char *abs) {
    size_t n = root ? strlen(root) : 0;
    if (n && str_iprefix(abs, root) && abs[n] == '\\') return abs + n + 1;
    return abs;
}

/* ---- annotation and brace scanning ----------------------------------------------------------------------------- */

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

static bool parse_match_annot_line(const char *s, u32 *va_out) {
    const char *p = slash_body(s);
    if (!p || !str_prefix(p, "match:")) return false;
    p = skip_ws(p + 6);
    const char *e = p;
    while (*e && *e != ' ' && *e != '\t') e++;
    char *tok = xstrndup(p, (size_t)(e - p));
    u32 va = 0;
    bool ok = str_iprefix(tok, "0x") && str_parse_u32(tok, &va) && !*skip_ws(e);
    free(tok);
    if (ok) *va_out = va;
    return ok;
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
    u32 frow;        /* row in functions.tsv */
    u32 block_start; /* 1-based first line moving with the function (attached comments + annotation) */
    u32 annot_line;  /* 1-based line of // match: */
    u32 open_line;   /* 1-based line of '{' */
    u32 close_line;  /* 1-based line of '}' */
    u32 pdb_line;    /* PDB first line */
    u32 pdb_end;     /* PDB end line (0 if absent) */
    bool nested;     /* inside a preceding annotated function */
} AlignSpan;

typedef VEC(AlignSpan) AlignSpanVec;

static void scan_align_spans(const StrList *lines, const Tsv *f, const U32Map *va_to_row, int cf_line, int cf_end,
                             AlignSpanVec *out) {
    bool in_block = false;
    for (size_t i = 0; i < lines->len; i++) {
        const char *line = lines->data[i];
        u32 va = 0;
        if (!in_block && parse_match_annot_line(line, &va)) {
            const u64 *rowp = umap_get(va_to_row, va);
            if (rowp) {
                size_t fr = (size_t)*rowp;
                u32 pdb_line = (u32)parse_num(tsv_cell(f, fr, (size_t)cf_line));
                u32 pdb_end = (u32)parse_num(tsv_cell(f, fr, (size_t)cf_end));
                if (pdb_line) {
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
                    u32 open_line = 0, close_line = 0;
                    if (j < lines->len && !is_any_annot_line(lines->data[j]) &&
                        find_func_braces(lines, j, &open_line, &close_line)) {
                        /* Walk upward over contiguous non-annotation `//` comment lines directly above `// match:`. */
                        u32 bstart = (u32)(i + 1);
                        while (bstart > 1) {
                            const char *prev = lines->data[bstart - 2];
                            const char *pb = slash_body(prev);
                            if (!pb || is_any_annot_line(prev) || is_stop_or_pending_line(prev)) break;
                            bstart--;
                        }
                        AlignSpan sp = {va, (u32)fr, bstart, (u32)(i + 1), open_line, close_line, pdb_line, pdb_end,
                                        false};
                        vec_push(out, sp);
                    }
                }
            }
        }
        advance_block_comment(line, &in_block);
    }

    /* Mark any span nested inside or overlapping an earlier span so we never edit inside a function body. */
    u32 max_close = 0;
    for (size_t k = 0; k < out->len; k++) {
        if (out->data[k].block_start <= max_close) {
            if (out->data[k].annot_line <= max_close) {
                out->data[k].nested = true;
            } else {
                /* Attached comment walked into previous function's closing line; clamp to annot_line. */
                out->data[k].block_start = max_close + 1;
                if (out->data[k].block_start > out->data[k].annot_line) {
                    out->data[k].block_start = out->data[k].annot_line;
                }
            }
        }
        if (!out->data[k].nested && out->data[k].close_line > max_close) max_close = out->data[k].close_line;
    }
}

/* Marks lines where blank lines must NEVER be deleted: inside multiline block comments, backslash-continued
 * preprocessor macros, or non-annotated function bodies. Returns a 0/1 array of length `lines->len`. */
static u8 *mark_protected_lines(const StrList *lines, const AlignSpanVec *spans) {
    u8 *prot = xcalloc(lines->len ? lines->len : 1, 1);

    /* 1. Every annotated function's rigid block [block_start, close_line]. */
    for (size_t k = 0; k < spans->len; k++) {
        for (u32 l = spans->data[k].block_start; l <= spans->data[k].close_line && l <= lines->len; l++) {
            prot[l - 1] = 1;
        }
    }

    /* 2. Multiline block comments, backslash-continued macros, and non-annotated function bodies. */
    bool in_block = false, in_pp = false;
    int paren_depth = 0;
    bool saw_paren = false;
    bool saw_type_or_ns = false;
    bool saw_assign = false;
    int func_brace_depth = 0;
    /* Stack of brace kinds: 0 = class/struct/union/enum/namespace/extern, 1 = function body. */
    u8 brace_kind[64];
    int bsp = 0;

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
                    if (func_brace_depth == 0) {
                        saw_paren = saw_type_or_ns = saw_assign = false;
                    }
                }
                p++;
                continue;
            }

            if (isalpha((unsigned char)*p) || *p == '_') {
                const char *q = p;
                while (is_ident_ch(*q)) q++;
                size_t len = (size_t)(q - p);
                if (paren_depth == 0 && !saw_paren &&
                    ((len == 5 && memcmp(p, "class", 5) == 0) || (len == 6 && memcmp(p, "struct", 6) == 0) ||
                     (len == 5 && memcmp(p, "union", 5) == 0) || (len == 4 && memcmp(p, "enum", 4) == 0) ||
                     (len == 9 && memcmp(p, "namespace", 9) == 0) || (len == 6 && memcmp(p, "extern", 6) == 0))) {
                    saw_type_or_ns = true;
                }
                p = q;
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
                saw_paren = saw_type_or_ns = saw_assign = false;
            } else if (*p == '{' && paren_depth == 0) {
                bool is_func = saw_paren && !saw_assign;
                if (is_func) {
                    func_brace_depth = 1;
                    prot[i] = 1;
                } else if (bsp < (int)COUNTOF(brace_kind)) {
                    brace_kind[bsp++] = 0;
                }
                saw_paren = saw_type_or_ns = saw_assign = false;
            } else if (*p == '}' && paren_depth == 0) {
                if (bsp > 0) bsp--;
                saw_paren = saw_type_or_ns = saw_assign = false;
            }
            p++;
        }
        if (in_block || func_brace_depth > 0) prot[i] = 1;
    }
    return prot;
}

/* ---- blank-line alignment engine ------------------------------------------------------------------------------- */

typedef struct {
    u32 va;
    u32 frow;
    u32 old_open;
    u32 new_open;
    u32 new_close;
    u32 pdb_line;
    u32 pdb_end;
    i32 moved; /* signed change applied to open_line */
    bool partial;
    bool nested;
    bool pinned_below; /* insertion capped to avoid pushing a downstream already-aligned function */
} AlignOutcome;

typedef VEC(AlignOutcome) AlignOutcomeVec;

/* Pure whitespace-only alignment: returns a new StrList with blank lines inserted or deleted only in unprotected gaps
 * between functions. Every non-blank line is preserved identically in order, and insertions are capped so no
 * downstream already-aligned function is pushed off its PDB line. */
static void align_lines(const StrList *orig, const AlignSpanVec *spans, StrList *out_lines, AlignOutcomeVec *outcomes) {
    u8 *prot = mark_protected_lines(orig, spans);

    /* Prefix sum of deletable blank lines in `orig`: pref_blanks[i] = count in [0, i). */
    u32 *pref_blanks = xcalloc(orig->len + 1, sizeof *pref_blanks);
    for (size_t i = 0; i < orig->len; i++) {
        pref_blanks[i + 1] = pref_blanks[i] + ((!prot[i] && line_is_blank(orig->data[i])) ? 1u : 0u);
    }

    /* Per-line edit plan on `orig`:
     *   del[i] = 1      -> delete blank line i
     *   ins_before[i]   -> number of blank lines to insert immediately before line i */
    u8 *del = xcalloc(orig->len ? orig->len : 1, 1);
    u32 *ins_before = xcalloc(orig->len + 1, sizeof *ins_before);

    i64 cum_shift = 0;  /* net line delta applied strictly above current function */
    size_t gap_lo = 0;  /* 0-based lower bound of deletable gap (immediately after previous function's close_line) */

    for (size_t k = 0; k < spans->len; k++) {
        const AlignSpan *sp = &spans->data[k];
        AlignOutcome oc = {sp->va,
                           sp->frow,
                           sp->open_line,
                           (u32)((i64)sp->open_line + cum_shift),
                           (u32)((i64)sp->close_line + cum_shift),
                           sp->pdb_line,
                           sp->pdb_end,
                           0,
                           false,
                           sp->nested,
                           false};
        if (sp->nested) {
            oc.partial = (oc.new_open != sp->pdb_line);
            vec_push(outcomes, oc);
            continue;
        }

        i64 cur_open = (i64)sp->open_line + cum_shift;
        i64 delta = cur_open - (i64)sp->pdb_line; /* > 0: delete blanks above; < 0: insert blanks above */
        size_t bstart = sp->block_start - 1;      /* 0-based index in `orig` */

        if (delta > 0) {
            u32 need = (u32)delta;
            u32 deleted = 0;
            /* Pass 1: shrink multi-line blank runs (preserving one separator blank line when possible), walking
             * upward from closest to `bstart`. */
            for (size_t i = bstart; i-- > gap_lo && deleted < need;) {
                if (del[i] || prot[i] || !line_is_blank(orig->data[i])) continue;
                bool has_adj_blank = (i > gap_lo && !del[i - 1] && !prot[i - 1] && line_is_blank(orig->data[i - 1]));
                if (has_adj_blank) {
                    del[i] = 1;
                    deleted++;
                }
            }
            /* Pass 2: if still short, delete remaining single blank lines in `[gap_lo, bstart)`. */
            for (size_t i = bstart; i-- > gap_lo && deleted < need;) {
                if (del[i] || prot[i] || !line_is_blank(orig->data[i])) continue;
                del[i] = 1;
                deleted++;
            }
            cum_shift -= (i64)deleted;
            oc.moved = -(i32)deleted;
            oc.new_open = (u32)((i64)sp->open_line + cum_shift);
            oc.new_close = (u32)((i64)sp->close_line + cum_shift);
            if (oc.new_open != sp->pdb_line) oc.partial = true;
        } else if (delta < 0) {
            u32 need = (u32)(-delta);
            /* Cap insertion so no downstream function that is already aligned in `orig` gets pushed off its PDB line. */
            u32 max_ins = need;
            u32 down_slack = 0;
            size_t prev_end = sp->close_line;
            for (size_t m = k + 1; m < spans->len; m++) {
                const AlignSpan *sm = &spans->data[m];
                if (sm->nested) continue;
                size_t mb = sm->block_start - 1;
                if (mb > prev_end) down_slack += pref_blanks[mb] - pref_blanks[prev_end];
                if (sm->open_line == sm->pdb_line) {
                    i64 allow = (i64)down_slack - cum_shift;
                    if (allow < 0) allow = 0;
                    if ((u32)allow < max_ins) max_ins = (u32)allow;
                }
                if (sm->close_line > prev_end) prev_end = sm->close_line;
            }
            u32 ins = max_ins;
            if (ins > 0) {
                /* Pick insertion point at `bstart`, walking up only if the immediately preceding line ends in `\`. */
                size_t ins_at = bstart;
                while (ins_at > gap_lo) {
                    const char *prev = orig->data[ins_at - 1];
                    size_t plen = strlen(prev);
                    if (plen > 0 && prev[plen - 1] == '\\') ins_at--;
                    else break;
                }
                ins_before[ins_at] += ins;
                cum_shift += (i64)ins;
                oc.moved = (i32)ins;
                oc.new_open = (u32)((i64)sp->open_line + cum_shift);
                oc.new_close = (u32)((i64)sp->close_line + cum_shift);
            }
            if (oc.new_open != sp->pdb_line) {
                oc.partial = true;
                oc.pinned_below = true;
            }
        }

        if (sp->close_line > gap_lo) gap_lo = sp->close_line;
        vec_push(outcomes, oc);
    }

    for (size_t i = 0; i < orig->len; i++) {
        for (u32 n = 0; n < ins_before[i]; n++) vec_push(out_lines, xstrdup(""));
        if (!del[i]) vec_push(out_lines, xstrdup(orig->data[i]));
    }

    free(pref_blanks);
    free(prot);
    free(del);
    free(ins_before);
}

/* Verifies that `a` and `b` are byte-for-byte identical when all ASCII whitespace is stripped. */
bool linealign_tokens_equal(const char *a, size_t alen, const char *b, size_t blen) {
    size_t i = 0, j = 0;
    for (;;) {
        while (i < alen && (a[i] == ' ' || a[i] == '\t' || a[i] == '\r' || a[i] == '\n')) i++;
        while (j < blen && (b[j] == ' ' || b[j] == '\t' || b[j] == '\r' || b[j] == '\n')) j++;
        if (i == alen || j == blen) return i == alen && j == blen;
        if (a[i] != b[j]) return false;
        i++;
        j++;
    }
}

/* ---- per-function statement line report ------------------------------------------------------------------------ */

typedef struct {
    u32 line;
    u64 offset;
} PdbLineEntry;

static int cmp_pdb_line(const void *a, const void *b) {
    const PdbLineEntry *x = a, *y = b;
    if (x->line != y->line) return x->line < y->line ? -1 : 1;
    return x->offset < y->offset ? -1 : x->offset > y->offset ? 1 : 0;
}

static bool has_word(const char *s, const char *kw) {
    size_t n = strlen(kw);
    for (const char *p = s; *p; p++) {
        if ((p == s || !is_ident_ch(p[-1])) && strncmp(p, kw, n) == 0 && !is_ident_ch(p[n])) return true;
    }
    return false;
}

/* Strips comments from one line (updating `in_block`), returning trimmed code text. Also computes paren delta and
 * whether the line ends with an obvious continuation token. */
static char *strip_line_code(const char *line, bool *in_block, int *paren_delta_out, bool *ends_cont_out) {
    StrBuf sb = {0};
    bool in_str = false, in_chr = false;
    int pd = 0;
    for (const char *p = line; *p;) {
        if (*in_block) {
            if (p[0] == '*' && p[1] == '/') { *in_block = false; p += 2; }
            else p++;
            continue;
        }
        if (in_str) {
            sb_putc(&sb, *p);
            if (*p == '\\' && p[1]) { sb_putc(&sb, p[1]); p += 2; }
            else if (*p == '"') { in_str = false; p++; }
            else p++;
            continue;
        }
        if (in_chr) {
            sb_putc(&sb, *p);
            if (*p == '\\' && p[1]) { sb_putc(&sb, p[1]); p += 2; }
            else if (*p == '\'') { in_chr = false; p++; }
            else p++;
            continue;
        }
        if (p[0] == '/' && p[1] == '/') break;
        if (p[0] == '/' && p[1] == '*') { *in_block = true; sb_putc(&sb, ' '); p += 2; continue; }
        if (*p == '"') in_str = true;
        else if (*p == '\'') in_chr = true;
        else if (*p == '(') pd++;
        else if (*p == ')') pd--;
        sb_putc(&sb, *p++);
    }
    char *s = sb_detach(&sb);
    char *trimmed = xstrdup(str_trim(s));
    free(s);
    *paren_delta_out = pd;
    size_t n = strlen(trimmed);
    bool cont = false;
    if (n > 0) {
        char last = trimmed[n - 1];
        if (last == ',' || last == '(' || last == '=' || last == '?' || last == '+' || last == '-' || last == '*' ||
            last == '/' || last == '&' || last == '|' || last == '^' || last == '<' || last == '>' || last == '.') {
            if (!(n >= 2 && ((last == '+' && trimmed[n - 2] == '+') || (last == '-' && trimmed[n - 2] == '-')))) {
                cont = true;
            }
        }
    }
    *ends_cont_out = cont;
    return trimmed;
}

/* True if `code` is purely structural punctuation / label / `else` / `do` that emits no VC9 -Od line entry. */
static bool is_structural_line(const char *code) {
    if (!*code) return true;
    if (!strcmp(code, "{") || !strcmp(code, "}") || !strcmp(code, "};") || !strcmp(code, "else") ||
        !strcmp(code, "else {") || !strcmp(code, "} else") || !strcmp(code, "} else {") || !strcmp(code, "do") ||
        !strcmp(code, "do {") || !strcmp(code, "try") || !strcmp(code, "try {") || !strcmp(code, "default:")) {
        return true;
    }
    size_t n = strlen(code);
    if (code[n - 1] == ':') {
        if (str_prefix(code, "case ") || str_prefix(code, "case\t") || str_prefix(code, "default")) return true;
        /* Goto label: single identifier + ':' */
        size_t k = 0;
        while (k < n - 1 && is_ident_ch(code[k])) k++;
        if (k > 0 && k == n - 1) return true;
    }
    return false;
}

/* True if `code` looks like an executable statement (not an uninitialized POD/pointer local declaration). */
static bool is_exec_stmt(const char *code) {
    if (is_structural_line(code)) return false;
    if (*code == '#') return false;
    if (has_word(code, "ASURA_ASSERT") || has_word(code, "__LINE__") || has_word(code, "new") ||
        has_word(code, "delete") || has_word(code, "return") || has_word(code, "if") || has_word(code, "for") ||
        has_word(code, "while") || has_word(code, "switch") || has_word(code, "break") || has_word(code, "continue") ||
        has_word(code, "goto") || has_word(code, "throw") || strchr(code, '=') != NULL ||
        strchr(code, '(') != NULL || strstr(code, "++") != NULL || strstr(code, "--") != NULL) {
        return true;
    }
    return false;
}

typedef struct {
    u32 line;
    char *snippet;
    bool line_macro; /* contains ASURA_ASSERT, new, or __LINE__ */
} SrcStmt;

static void report_func_statements(const Tables *ts_const, const StrList *lines, const AlignOutcome *oc,
                                   const char *disp, bool print_details, size_t *stmt_diffs_out) {
    Tables *ts = (Tables *)ts_const;
    const Tsv *f = tables_get(ts, T_FUNCTIONS);
    const Tsv *ln = tables_get(ts, T_LINES);
    const char *va_s = tcell(f, oc->frow, "va");
    const char *file = tcell(f, oc->frow, "file");
    const char *name = tcell(f, oc->frow, "name");

    u32 first = 0, count = 0;
    group_rows(ln, tcol(ln, "func_va"), va_s, &first, &count);
    if (!count) return;

    int cl_line = tcol(ln, "line"), cl_off = tcol(ln, "offset"), cl_file = tcol(ln, "file");
    VEC(PdbLineEntry) raw = {0};
    for (u32 i = first; i < first + count; i++) {
        if (strcmp(tsv_cell(ln, i, (size_t)cl_file), file) != 0) continue;
        u32 lno = (u32)parse_num(tsv_cell(ln, i, (size_t)cl_line));
        if (!lno || lno >= 0xF00000) continue;
        PdbLineEntry e = {lno, parse_num(tsv_cell(ln, i, (size_t)cl_off))};
        vec_push(&raw, e);
    }
    if (!raw.len) return;
    if (raw.len > 1) qsort(raw.data, raw.len, sizeof *raw.data, cmp_pdb_line);

    /* Deduplicate to distinct PDB lines (keeping earliest offset per line). */
    VEC(PdbLineEntry) pdb_lines = {0};
    U32Map pdb_set = {0};
    for (size_t i = 0; i < raw.len; i++) {
        if (i == 0 || raw.data[i].line != raw.data[i - 1].line) {
            vec_push(&pdb_lines, raw.data[i]);
            umap_set(&pdb_set, raw.data[i].line, 1);
        }
    }
    vec_free(&raw);

    /* Collect executable statement-start lines and code-presence inside [new_open, new_close]. */
    VEC(SrcStmt) off_stmts = {0};
    U32Map code_lines = {0};
    bool in_block = false, in_pp = false, prev_cont = false;
    int paren_depth = 0;
    for (u32 lno = oc->new_open; lno <= oc->new_close && lno <= lines->len; lno++) {
        const char *raw_line = lines->data[lno - 1];
        if (!in_block && !in_pp && *skip_ws(raw_line) == '#') {
            size_t len = strlen(raw_line);
            in_pp = len > 0 && raw_line[len - 1] == '\\';
            continue;
        } else if (in_pp) {
            size_t len = strlen(raw_line);
            in_pp = len > 0 && raw_line[len - 1] == '\\';
            continue;
        }
        int pd = 0;
        bool ends_cont = false;
        char *code = strip_line_code(raw_line, &in_block, &pd, &ends_cont);
        bool starts_cont = (paren_depth > 0) || prev_cont;
        paren_depth += pd;
        if (paren_depth < 0) paren_depth = 0;
        if (*code) {
            umap_set(&code_lines, lno, 1);
            prev_cont = ends_cont;
        }
        bool is_lm = has_word(code, "ASURA_ASSERT") || has_word(code, "__LINE__") || has_word(code, "new");
        if (lno > oc->new_open && lno < oc->new_close && (!starts_cont || is_lm) && is_exec_stmt(code) &&
            !umap_get(&pdb_set, lno)) {
            SrcStmt st = {lno, xstrdup(code), is_lm};
            vec_push(&off_stmts, st);
        }
        free(code);
    }

    /* Find PDB body lines (strictly between pdb_line and pdb_end) that have no code on that line. */
    VEC(PdbLineEntry) missing_pdb = {0};
    for (size_t i = 0; i < pdb_lines.len; i++) {
        u32 pl = pdb_lines.data[i].line;
        if (pl == oc->pdb_line || (oc->pdb_end && pl == oc->pdb_end)) continue;
        if (!umap_get(&code_lines, pl)) vec_push(&missing_pdb, pdb_lines.data[i]);
    }

    bool close_diff = (oc->pdb_end > 0 && oc->new_close != oc->pdb_end);
    size_t ndiffs = off_stmts.len + (close_diff ? 1 : 0);
    if (stmt_diffs_out) *stmt_diffs_out += off_stmts.len;

    if (print_details && (off_stmts.len || missing_pdb.len || close_diff)) {
        printf("STMTS    %s:%u  0x%08X  %s  (%zu off-table statement%s", disp, oc->new_open, oc->va, name,
               off_stmts.len, off_stmts.len == 1 ? "" : "s");
        if (missing_pdb.len) printf(", %zu PDB line%s without code", missing_pdb.len, missing_pdb.len == 1 ? "" : "s");
        if (close_diff) {
            printf(", close L%u vs PDB L%u (%+d)", oc->new_close, oc->pdb_end, (i32)oc->new_close - (i32)oc->pdb_end);
        }
        printf(")\n");

        u8 *used_pdb = xcalloc(missing_pdb.len ? missing_pdb.len : 1, 1);
        for (size_t i = 0; i < off_stmts.len; i++) {
            const SrcStmt *st = &off_stmts.data[i];
            /* Pair with the nearest unused missing PDB line if within reasonable proximity. */
            i64 best = -1;
            u32 best_dist = UINT32_MAX;
            for (size_t p = 0; p < missing_pdb.len; p++) {
                if (used_pdb[p]) continue;
                u32 pl = missing_pdb.data[p].line;
                u32 d = st->line > pl ? st->line - pl : pl - st->line;
                if (d < best_dist) {
                    best_dist = d;
                    best = (i64)p;
                }
            }
            const char *tag = st->line_macro ? " [__LINE__]" : "";
            if (best >= 0 && best_dist <= 32) {
                used_pdb[best] = 1;
                u32 pl = missing_pdb.data[best].line;
                printf("  stmt  L%-5u -> PDB L%-5u (%+d)%s  %s\n", st->line, pl, (i32)st->line - (i32)pl, tag,
                       st->snippet);
            } else {
                printf("  stmt  L%-5u (not in PDB line table)%s  %s\n", st->line, tag, st->snippet);
            }
        }
        for (size_t p = 0; p < missing_pdb.len; p++) {
            if (used_pdb[p]) continue;
            printf("  pdb   L%-5u (+0x%04llX)  no code on line\n", missing_pdb.data[p].line,
                   (unsigned long long)missing_pdb.data[p].offset);
        }
        free(used_pdb);
    }

    (void)ndiffs;
    for (size_t i = 0; i < off_stmts.len; i++) free(off_stmts.data[i].snippet);
    vec_free(&off_stmts);
    vec_free(&missing_pdb);
    vec_free(&pdb_lines);
    umap_free(&pdb_set);
    umap_free(&code_lines);
}

/* ---- command entry point --------------------------------------------------------------------------------------- */

static int usage(void) {
    fprintf(stderr, "usage: pdbx.exe linealign <file|dir>... [--write] [--no-statements]\n");
    return 2;
}

int cmd_linealign(Tables *ts, int argc, char **argv) {
    bool do_write = false;
    bool show_stmts = true;
    bool explicit_stmts = false;
    StrList arg_paths = {0};
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--write") == 0) do_write = true;
        else if (strcmp(argv[i], "--no-statements") == 0) {
            show_stmts = false;
            explicit_stmts = true;
        } else if (strcmp(argv[i], "--statements") == 0) {
            show_stmts = true;
            explicit_stmts = true;
        } else if (argv[i][0] == '-') {
            fprintf(stderr, "pdbx: linealign: unknown option %s\n", argv[i]);
            strlist_free(&arg_paths);
            return usage();
        } else {
            vec_push(&arg_paths, xstrdup(argv[i]));
        }
    }
    if (!arg_paths.len) {
        strlist_free(&arg_paths);
        return usage();
    }

    const char *root = sev2_root();
    StrList files = {0};
    StrMap seen = {0};
    bool any_dir = false;
    for (size_t i = 0; i < arg_paths.len; i++) {
        char *abs = fs_abspath(arg_paths.data[i]);
        if (fs_is_dir(abs)) {
            any_dir = true;
            StrList sub = {0};
            if (!fs_list_files(abs, &sub)) {
                fprintf(stderr, "pdbx: linealign: %s\n", err_msg());
                free(abs);
                strlist_free(&files);
                strlist_free(&arg_paths);
                smap_free(&seen);
                return 2;
            }
            for (size_t k = 0; k < sub.len; k++) {
                if (!is_source_ext(sub.data[k])) continue;
                char *low = xstrdup(sub.data[k]);
                str_lower(low);
                bool ins;
                smap_put(&seen, low, &ins);
                free(low);
                if (ins) vec_push(&files, xstrdup(sub.data[k]));
            }
            strlist_free(&sub);
        } else if (fs_is_file(abs)) {
            char *low = xstrdup(abs);
            str_lower(low);
            bool ins;
            smap_put(&seen, low, &ins);
            free(low);
            if (ins) vec_push(&files, xstrdup(abs));
        } else {
            fprintf(stderr, "pdbx: linealign: %s: no such file or folder\n", arg_paths.data[i]);
            free(abs);
            strlist_free(&files);
            strlist_free(&arg_paths);
            smap_free(&seen);
            return 2;
        }
        free(abs);
    }
    smap_free(&seen);
    strlist_free(&arg_paths);
    if (files.len > 1) qsort(files.data, files.len, sizeof *files.data, cmp_str_icase);
    /* Suppress verbose per-statement dumps across whole-tree directory scans unless --statements was requested. */
    bool print_stmt_details = explicit_stmts ? show_stmts : (!any_dir && files.len <= 16);

    const Tsv *f = tables_get(ts, T_FUNCTIONS);
    int cf_va = tcol(f, "va"), cf_kind = tcol(f, "kind"), cf_name = tcol(f, "name");
    int cf_line = tcol(f, "line"), cf_end = tcol(f, "end_line");
    U32Map va_to_row = {0};
    for (size_t r = 0; r < f->nrows; r++) {
        u32 va = (u32)parse_num(tsv_cell(f, r, (size_t)cf_va));
        if (!va) continue;
        bool is_thunk = strcmp(tsv_cell(f, r, (size_t)cf_kind), "thunk") == 0;
        bool ins;
        u64 *slot = umap_put(&va_to_row, va, &ins);
        if (ins) *slot = r;
        else if (!is_thunk && strcmp(tsv_cell(f, (size_t)*slot, (size_t)cf_kind), "thunk") == 0) *slot = r;
    }

    size_t total_funcs = 0, already_ok = 0, fixed = 0, partial = 0, files_changed = 0, total_stmt_diffs = 0;
    int rc = 0;

    for (size_t fi = 0; fi < files.len; fi++) {
        const char *path = files.data[fi];
        char *text = NULL;
        size_t size = 0;
        if (!fs_read_text(path, &text, &size, NULL)) {
            fprintf(stderr, "pdbx: linealign: %s: %s\n", path, err_msg());
            rc = 2;
            continue;
        }
        bool crlf = size >= 2 && memchr(text, '\r', size) != NULL;
        bool trailing_nl = size > 0 && (text[size - 1] == '\n' || text[size - 1] == '\r');
        StrList orig_lines = str_split_lines(text, size);

        AlignSpanVec spans = {0};
        scan_align_spans(&orig_lines, f, &va_to_row, cf_line, cf_end, &spans);
        if (!spans.len) {
            vec_free(&spans);
            strlist_free(&orig_lines);
            free(text);
            continue;
        }

        StrList new_lines = {0};
        AlignOutcomeVec outcomes = {0};
        align_lines(&orig_lines, &spans, &new_lines, &outcomes);

        StrBuf out = {0};
        const char *eol = crlf ? "\r\n" : "\n";
        for (size_t i = 0; i < new_lines.len; i++) {
            sb_puts(&out, new_lines.data[i]);
            if (i + 1 < new_lines.len || trailing_nl) sb_puts(&out, eol);
        }

        if (!linealign_tokens_equal(text, size, sb_cstr(&out), out.len)) {
            fprintf(stderr, "pdbx: linealign: internal error: token stream changed in %s; refusing to write\n", path);
            rc = 2;
            sb_free(&out);
            vec_free(&outcomes);
            strlist_free(&new_lines);
            vec_free(&spans);
            strlist_free(&orig_lines);
            free(text);
            continue;
        }

        bool file_modified = (out.len != size || memcmp(sb_cstr(&out), text, size) != 0);
        const char *disp = shown_path(root, path);

        for (size_t k = 0; k < outcomes.len; k++) {
            const AlignOutcome *oc = &outcomes.data[k];
            const char *name = tsv_cell(f, oc->frow, (size_t)cf_name);
            total_funcs++;
            if (oc->old_open == oc->pdb_line && oc->new_open == oc->pdb_line) {
                already_ok++;
            } else if (!oc->partial && oc->new_open == oc->pdb_line) {
                fixed++;
                if (!any_dir || files.len <= 16) {
                    printf("ALIGNED  %s:%u  0x%08X  %s  %u -> %u (PDB %u; %+d)\n", disp, oc->new_open, oc->va, name,
                           oc->old_open, oc->new_open, oc->pdb_line, (i32)oc->new_open - (i32)oc->old_open);
                }
            } else {
                partial++;
                if (rc == 0) rc = 1;
                printf("%-8s %s:%u  0x%08X  %s  %u -> %u vs PDB %u (%+d%s)\n",
                       oc->moved ? "PARTIAL" : "BLOCKED", disp, oc->new_open, oc->va, name, oc->old_open, oc->new_open,
                       oc->pdb_line, (i32)oc->new_open - (i32)oc->pdb_line,
                       oc->nested         ? "; nested inside function"
                       : oc->pinned_below ? "; downstream aligned function limits insertion"
                                          : "; gap exhausted");
            }
            if (show_stmts) {
                report_func_statements(ts, &new_lines, oc, disp, print_stmt_details, &total_stmt_diffs);
            }
        }

        if (file_modified) {
            files_changed++;
            if (do_write) {
                if (!fs_write_atomic(path, sb_cstr(&out), out.len)) {
                    fprintf(stderr, "pdbx: linealign: writing %s: %s\n", path, err_msg());
                    rc = 2;
                }
            }
        }

        sb_free(&out);
        vec_free(&outcomes);
        strlist_free(&new_lines);
        vec_free(&spans);
        strlist_free(&orig_lines);
        free(text);
    }

    printf("linealign: %zu file%s (%zu %s), %zu function%s: %zu already aligned, %zu fixed, %zu could not align",
           files.len, files.len == 1 ? "" : "s", files_changed, do_write ? "written" : "to update", total_funcs,
           total_funcs == 1 ? "" : "s", already_ok, fixed, partial);
    if (show_stmts) {
        printf("; %zu off-table statement%s", total_stmt_diffs, total_stmt_diffs == 1 ? "" : "s");
    }
    if (!do_write && files_changed) printf(" (dry-run; pass --write to apply)");
    printf("\n");

    umap_free(&va_to_row);
    strlist_free(&files);
    return rc;
}
