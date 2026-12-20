/* place: insert an inline function definition into an existing header so that its opening brace lands on its first
 * PDB line and its annotation precedes it, without moving any occupied line (docs/pdbx.md). */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pdbx.h"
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

static void split_lines(const char *text, size_t len, StrList *out) {
    const char *p = text, *end = text + len;
    while (p < end) {
        const char *nl = memchr(p, '\n', (size_t)(end - p));
        const char *le = nl ? nl : end;
        if (le > p && le[-1] == '\r') le--;
        vec_push(out, xstrndup(p, (size_t)(le - p)));
        p = nl ? nl + 1 : end;
    }
}

/* 0-based index of the first line containing an opening brace '{' outside comments and string/char literals, or
 * -1 if none exists. */
static int find_open_brace_line(const StrList *lines) {
    bool in_block = false;
    for (size_t i = 0; i < lines->len; i++) {
        const char *p = lines->data[i];
        bool in_str = false, in_chr = false;
        while (*p) {
            if (in_block) {
                if (p[0] == '*' && p[1] == '/') {
                    in_block = false;
                    p += 2;
                } else {
                    p++;
                }
                continue;
            }
            if (in_str) {
                if (*p == '\\' && p[1]) p += 2;
                else if (*p == '"') {
                    in_str = false;
                    p++;
                } else p++;
                continue;
            }
            if (in_chr) {
                if (*p == '\\' && p[1]) p += 2;
                else if (*p == '\'') {
                    in_chr = false;
                    p++;
                } else p++;
                continue;
            }
            if (p[0] == '/' && p[1] == '/') break;
            if (p[0] == '/' && p[1] == '*') {
                in_block = true;
                p += 2;
                continue;
            }
            if (*p == '"') {
                in_str = true;
                p++;
                continue;
            }
            if (*p == '\'') {
                in_chr = true;
                p++;
                continue;
            }
            if (*p == '{') return (int)i;
            p++;
        }
    }
    return -1;
}

static bool has_match_annotation(const StrList *lines, int up_to) {
    for (int i = 0; i <= up_to && (size_t)i < lines->len; i++) {
        const char *p = skip_ws(lines->data[i]);
        if (p[0] != '/' || p[1] != '/') continue;
        p = skip_ws(p + 2);
        if (str_prefix(p, "match:")) return true;
    }
    return false;
}

static void build_lifted_block(Tables *ts, u32 fr, u32 va, u32 open_line, StrList *block, int *brace_idx) {
    LiftCtx *lc = lift_open(ts);
    LiftResult lr = {0};
    bool lifted = lc && lift_function(lc, fr, &lr);
    char *raw_sig = draft_signature(ts, fr, false, false);
    char *sig = str_prefix(raw_sig, "static ") ? xprintf("static inline %s", raw_sig + 7)
                                               : xprintf("inline %s", raw_sig);
    free(raw_sig);

    Writer bw = {{0}, open_line};
    if (lifted) draft_body_lifted(ts, &bw, fr, &lr);
    else draft_body(ts, &bw, fr);
    StrList body = {0};
    split_lines(bw.out.data ? bw.out.data : "", bw.out.len, &body);
    sb_free(&bw.out);

    bool has_init = lifted && lr.init_list && *lr.init_list;
    vec_push(block, xprintf("// match: 0x%08X", va));
    if (body.len == 1 && !has_init) {
        *brace_idx = (int)block->len;
        vec_push(block, xprintf("%s %s", sig, body.data[0]));
    } else {
        vec_push(block, xstrdup(sig));
        if (has_init) vec_push(block, xprintf("    : %s", lr.init_list));
        *brace_idx = (int)block->len;
        for (size_t i = 0; i < body.len; i++) vec_push(block, xstrdup(body.data[i]));
    }
    free(sig);
    strlist_free(&body);
    if (lifted) lift_result_free(&lr);
    if (lc) lift_close(lc);
}

static bool load_from_block(const char *from_path, u32 va, StrList *block, int *brace_idx) {
    u8 *data = NULL;
    size_t size = 0;
    if (!fs_read(from_path, &data, &size)) {
        fprintf(stderr, "pdbx: place: %s: %s\n", from_path, err_msg());
        return false;
    }
    StrList raw = {0};
    split_lines((const char *)data, size, &raw);
    free(data);

    size_t first = 0, last = raw.len;
    while (first < last && line_is_blank(raw.data[first])) first++;
    while (last > first && line_is_blank(raw.data[last - 1])) last--;
    if (first == last) {
        fprintf(stderr, "pdbx: place: %s is empty\n", from_path);
        strlist_free(&raw);
        return false;
    }
    for (size_t i = first; i < last; i++) vec_push(block, xstrdup(raw.data[i]));
    strlist_free(&raw);

    int bidx = find_open_brace_line(block);
    if (bidx < 0) {
        fprintf(stderr, "pdbx: place: %s contains no opening brace '{'\n", from_path);
        return false;
    }
    if (!has_match_annotation(block, bidx)) {
        const char *p = block->data[0];
        size_t indent = (size_t)(skip_ws(p) - p);
        char *ann = xprintf("%.*s// match: 0x%08X", (int)indent, p, va);
        vec_push(block, NULL);
        memmove(&block->data[1], &block->data[0], (block->len - 1) * sizeof *block->data);
        block->data[0] = ann;
        bidx++;
    }
    *brace_idx = bidx;
    return true;
}

static int usage(void) {
    fprintf(stderr, "usage: pdbx.exe place <header> <0xVA> [--from <file>] [--write]\n");
    return 2;
}

int cmd_place(Tables *ts, int argc, char **argv) {
    const char *header_path = NULL, *va_arg = NULL, *from_path = NULL;
    bool do_write = false;
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--write") == 0) do_write = true;
        else if (strcmp(argv[i], "--from") == 0 && i + 1 < argc) from_path = argv[++i];
        else if (argv[i][0] == '-') {
            fprintf(stderr, "pdbx: place: unknown option %s\n", argv[i]);
            return usage();
        } else if (!header_path) header_path = argv[i];
        else if (!va_arg) va_arg = argv[i];
        else return usage();
    }
    if (!header_path || !va_arg) return usage();

    u32 va = 0;
    if (!str_parse_u32(va_arg, &va)) {
        fprintf(stderr, "pdbx: place: invalid address %s\n", va_arg);
        return 2;
    }
    const Tsv *f = tables_get(ts, T_FUNCTIONS);
    char va_hex[16];
    snprintf(va_hex, sizeof va_hex, "0x%08X", va);
    u32 first = 0, count = 0;
    group_rows(f, tcol(f, "va"), va_hex, &first, &count);
    i64 found = -1;
    for (u32 i = first; i < first + count; i++) {
        if (strcmp(tcell(f, i, "kind"), "thunk") != 0) {
            found = (i64)i;
            break;
        }
    }
    if (found < 0 && count > 0) found = (i64)first;
    if (found < 0) {
        fprintf(stderr, "pdbx: place: no procedure of the PDB starts at 0x%08X\n", va);
        return 1;
    }
    u32 fr = (u32)found;
    const char *name = tcell(f, fr, "name");
    u32 open_line = (u32)parse_num(tcell(f, fr, "line"));
    if (!open_line) {
        fprintf(stderr, "pdbx: place: 0x%08X (%s) has no PDB line entry\n", va, name);
        return 1;
    }

    u8 *hdr_data = NULL;
    size_t hdr_size = 0;
    if (!fs_read(header_path, &hdr_data, &hdr_size)) {
        fprintf(stderr, "pdbx: place: %s: %s\n", header_path, err_msg());
        return 1;
    }
    bool crlf = hdr_size >= 2 && memchr(hdr_data, '\r', hdr_size) != NULL;
    StrList hdr = {0};
    split_lines((const char *)hdr_data, hdr_size, &hdr);
    free(hdr_data);

    StrList block = {0};
    int brace_idx = -1;
    if (from_path) {
        if (!load_from_block(from_path, va, &block, &brace_idx)) {
            strlist_free(&block);
            strlist_free(&hdr);
            return 1;
        }
    } else {
        build_lifted_block(ts, fr, va, open_line, &block, &brace_idx);
    }

    if (brace_idx < 0 || open_line <= (u32)brace_idx) {
        fprintf(stderr,
                "pdbx: place: cannot place %s (0x%08X): PDB first line %u leaves no room for %d preceding line%s\n",
                name, va, open_line, brace_idx, brace_idx == 1 ? "" : "s");
        strlist_free(&block);
        strlist_free(&hdr);
        return 1;
    }
    u32 start_line = open_line - (u32)brace_idx;
    u32 finish_line = start_line + (u32)block.len - 1;

    U32Vec conflicts = {0};
    for (u32 line = start_line; line <= finish_line; line++) {
        if (line <= hdr.len && !line_is_blank(hdr.data[line - 1])) vec_push(&conflicts, line);
    }
    if (conflicts.len) {
        fprintf(stderr, "pdbx: place: cannot place %s (0x%08X) at lines %u..%u in %s:\n", name, va, start_line,
                finish_line, header_path);
        size_t shown = conflicts.len < 10 ? conflicts.len : 10;
        for (size_t i = 0; i < shown; i++) {
            u32 line = conflicts.data[i];
            fprintf(stderr, "  line %u is occupied: %s\n", line, skip_ws(hdr.data[line - 1]));
        }
        if (conflicts.len > shown) {
            fprintf(stderr, "  ... and %zu more occupied line%s\n", conflicts.len - shown,
                    conflicts.len - shown == 1 ? "" : "s");
        }
        vec_free(&conflicts);
        strlist_free(&block);
        strlist_free(&hdr);
        return 1;
    }
    vec_free(&conflicts);

    while (hdr.len < finish_line) vec_push(&hdr, xstrdup(""));
    for (size_t k = 0; k < block.len; k++) {
        free(hdr.data[start_line - 1 + k]);
        hdr.data[start_line - 1 + k] = xstrdup(block.data[k]);
    }

    StrBuf out = {0};
    const char *eol = crlf ? "\r\n" : "\n";
    for (size_t i = 0; i < hdr.len; i++) {
        sb_puts(&out, hdr.data[i]);
        sb_puts(&out, eol);
    }
    int rc = 0;
    if (do_write) {
        if (!fs_write_atomic(header_path, out.data ? out.data : "", out.len)) {
            fprintf(stderr, "pdbx: place: writing %s: %s\n", header_path, err_msg());
            rc = 1;
        } else {
            printf("placed %s (0x%08X) at lines %u..%u in %s\n", name, va, start_line, finish_line, header_path);
        }
    } else {
        fwrite(out.data ? out.data : "", 1, out.len, stdout);
    }
    sb_free(&out);
    strlist_free(&block);
    strlist_free(&hdr);
    return rc;
}
