/* skeleton: a starting .cpp for one module. Its functions in source-line order, each with its `// match:` line (and
 * the qualified name of a method), its signature with the parameter names of its frame records, its locals in
 * their blocks, and its opening brace on the line of its first line entry; the lines that have code carry a
 * `// +0xOFFSET` marker and the closing brace sits on the last line. A draft for a person or an agent: it does not
 * compile as it stands. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pdbx.h"

void put_line(Writer *w, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    sb_vprintf(&w->out, fmt, ap);
    va_end(ap);
    sb_putc(&w->out, '\n');
    w->line++;
}

void pad_to(Writer *w, u32 line) {
    while (w->line < line) {
        sb_putc(&w->out, '\n');
        w->line++;
    }
}

static u64 num(const char *s) {
    u64 v = 0;
    if (*s && !str_parse_u64(s, &v)) v = 0;
    return v;
}

/* The last "::" component, ignoring those inside template arguments. */
static const char *last_component(const char *s) {
    const char *last = s;
    int angle = 0;
    for (const char *q = s; *q; q++) {
        if (*q == '<') angle++;
        else if (*q == '>') angle--;
        else if (!angle && q[0] == ':' && q[1] == ':') last = q + 2;
    }
    return last;
}

/* a and b equal up to the first '<' of either (a template's constructor may be named without its arguments) */
static bool same_base_name(const char *a, const char *b) {
    size_t na = strcspn(a, "<"), nb = strcspn(b, "<");
    return na == nb && strncmp(a, b, na) == 0;
}

static bool is_structor(const char *name, const char *cls) {
    if (!*cls) return false;
    const char *n = last_component(name), *c = last_component(cls);
    if (*n == '~') n++;
    return strcmp(n, c) == 0 || same_base_name(n, c);
}

/* The parameter list from the signature: the text between "<name>(" and its closing parenthesis. */
static char *args_from_sig(const char *sig, const char *name) {
    const char *at = strstr(sig, name);
    if (!at) return NULL;
    const char *open = at + strlen(name);
    if (*open != '(') return NULL;
    int depth = 0;
    for (const char *q = open; *q; q++) {
        if (*q == '(') depth++;
        else if (*q == ')' && --depth == 0) return xstrndup(open + 1, (size_t)(q - open - 1));
    }
    return NULL;
}

char *draft_signature(Tables *ts, u32 fr, bool c_lang, bool in_class) {
    const Tsv *f = tables_get(ts, T_FUNCTIONS), *l = tables_get(ts, T_LOCALS);
    const char *va = tcell(f, fr, "va"), *name = tcell(f, fr, "name"), *ret = tcell(f, fr, "ret_type");
    const char *cc = tcell(f, fr, "callconv"), *cls = tcell(f, fr, "class"), *method = tcell(f, fr, "method");
    const char *sig = tcell(f, fr, "sig"), *kind = tcell(f, fr, "kind");
    StrBuf sb = {0};
    if (!*cc) { /* no type: the name alone */
        sb_printf(&sb, "%s()", name);
        return sb_detach(&sb);
    }
    bool member = *cls != 0, is_static = strcmp(method, "static") == 0, has_this = member && !is_static;
    bool varargs = strstr(sig, "...)") != NULL;
    u64 want = num(tcell(f, fr, "nparams")) - (varargs ? 1 : 0);
    /* parameter names from the frame records */
    StrBuf params = {0};
    u32 first, n, got = 0;
    group_rows(l, tcol(l, "func_va"), va, &first, &n);
    bool skipped_this = !has_this;
    for (u32 i = first; i < first + n; i++) {
        if (strcmp(tcell(l, i, "param"), "1") != 0) continue;
        if (!skipped_this) {
            skipped_this = true;
            continue;
        }
        if (got++) sb_puts(&params, ", ");
        sb_puts(&params, tcell(l, i, "decl"));
    }
    bool unprototyped = c_lang && varargs && want == (u64)-1;
    if (unprototyped) {
        /* an unprototyped C function (`f()`): its argument list is a lone "..." */
        got = 0, want = 0, varargs = false;
    } else if (got != want) {
        sb_free(&params);
        char *args = args_from_sig(sig, name);
        if (args) {
            sb_puts(&params, args);
            free(args);
        }
    } else if (varargs) {
        sb_puts(&params, got ? ", ..." : "...");
    }
    if (!params.len && c_lang && !unprototyped) sb_puts(&params, "void");

    if (strchr(ret, '(')) { /* a function pointer return type: the signature as printed */
        sb_puts(&sb, sig);
    } else {
        if (strcmp(kind, "lproc") == 0 && !member) sb_puts(&sb, "static ");
        if (!is_structor(name, cls) || strcmp(ret, "void") != 0) {
            sb_puts(&sb, ret);
            if (ret[strlen(ret) - 1] != '*' && ret[strlen(ret) - 1] != '&') sb_putc(&sb, ' ');
        }
        const char *default_cc = has_this ? "__thiscall" : "__cdecl";
        if (strcmp(cc, default_cc) != 0) sb_printf(&sb, "%s ", cc);
        const char *shown = in_class ? last_component(name) : name;
        if (in_class && is_structor(name, cls)) sb_printf(&sb, "%.*s", (int)strcspn(shown, "<"), shown);
        else sb_puts(&sb, shown);
        sb_printf(&sb, "(%s)", sb_cstr(&params));
        if (strcmp(method, "member const") == 0) sb_puts(&sb, " const");
    }
    sb_free(&params);
    return sb_detach(&sb);
}

typedef struct {
    u32 line;
    u64 offset;
} Mark;

static int cmp_mark_offset(const void *a, const void *b) {
    const Mark *x = a, *y = b;
    return x->offset < y->offset ? -1 : x->offset > y->offset;
}

/* One source line of a function's body: block openings with their declarations, closings, a comment. */
typedef struct {
    StrBuf head, note;
    int opens, closes;
} BodyLine;

typedef struct {
    u64 start, end;
    StrBuf decls;
} OpenBlock;

/* The line of a block's first code (the first entry at or after start), else of the code before it. */
static u32 block_first_line(const Mark *m, size_t n, u64 start, u64 end) {
    for (size_t i = 0; i < n; i++)
        if (m[i].offset >= start && m[i].offset < end) return m[i].line;
    u32 line = 0;
    for (size_t i = 0; i < n && m[i].offset <= start; i++) line = m[i].line;
    return line;
}

static u32 block_last_line(const Mark *m, size_t n, u64 start, u64 end) {
    u32 line = 0;
    for (size_t i = 0; i < n; i++)
        if (m[i].offset >= start && m[i].offset < end) line = m[i].line;
    return line;
}

static void write_function(Tables *ts, LiftCtx *lc, Writer *w, u32 fr, bool c_lang) {
    const Tsv *f = tables_get(ts, T_FUNCTIONS);
    const char *va = tcell(f, fr, "va"), *name = tcell(f, fr, "name");
    u32 open = (u32)num(tcell(f, fr, "line"));
    bool method = *tcell(f, fr, "class") != 0;
    LiftResult lr = {0};
    bool lifted = lc && lift_function(lc, fr, &lr);
    u32 header = method ? 3 : 2;
    if (lifted && lr.init_list && *lr.init_list) header++;
    char *sig = draft_signature(ts, fr, c_lang, false);
    if (w->line + header <= open) {
        pad_to(w, open - header);
    } else if (open > 0) {
        put_line(w, "// pdbx: overlap: the first line entry of %s is line %u, but line %u is the first free one", name,
                 open, w->line - 1);
    }
    put_line(w, "// match: %s", va);
    if (method) put_line(w, "// %s", name);
    put_line(w, "%s", sig);
    free(sig);
    if (lifted && lr.init_list && *lr.init_list) put_line(w, "    : %s", lr.init_list);
    if (lifted) {
        draft_body_lifted(ts, w, fr, &lr);
        lift_result_free(&lr);
    } else {
        draft_body(ts, w, fr);
    }
}

void draft_body(Tables *ts, Writer *w, u32 fr) {
    const Tsv *f = tables_get(ts, T_FUNCTIONS), *l = tables_get(ts, T_LOCALS), *ln = tables_get(ts, T_LINES);
    const char *va = tcell(f, fr, "va"), *file = tcell(f, fr, "file");
    u32 open = (u32)num(tcell(f, fr, "line")), end_line = (u32)num(tcell(f, fr, "end_line"));
    u32 brace = w->line;
    put_line(w, "{");

    /* the line entries inside the body, by offset */
    VEC(Mark) marks = {0};
    u32 first, n;
    group_rows(ln, tcol(ln, "func_va"), va, &first, &n);
    for (u32 i = first; i < first + n; i++) {
        u32 line = (u32)num(tcell(ln, i, "line"));
        if (line >= 0xF00000 || strcmp(tcell(ln, i, "file"), file) != 0) continue;
        Mark m = {line, num(tcell(ln, i, "offset"))};
        vec_push(&marks, m);
    }
    qsort(marks.data, marks.len, sizeof *marks.data, cmp_mark_offset);

    /* the body's lines: open + 1 .. end_line - 1 (none for a function on one or two lines) */
    u32 lo = open + 1, hi = end_line > open + 1 ? end_line - 1 : open;
    u32 nlines = hi >= lo ? hi - lo + 1 : 0;
    BodyLine *body = xcalloc(nlines + 1, sizeof *body);
#define AT(line) (&body[(line) < lo ? 0 : (line) > hi ? nlines - 1 : (line) - lo])
    for (size_t i = 0; nlines && i < marks.len; i++) {
        u32 line = marks.data[i].line;
        if (line < lo || line > hi) continue;
        sb_printf(&AT(line)->note, " +0x%04llX", (unsigned long long)marks.data[i].offset);
    }

    /* locals: those at function scope on the first lines, a block's on the line where its code starts */
    StrList top = {0};
    VEC(OpenBlock) stack = {0};
    group_rows(l, tcol(l, "func_va"), va, &first, &n);
    for (u32 i = first; i < first + n; i++) {
        const char *kind = tcell(l, i, "kind");
        if (!strcmp(kind, "framecookie") || !strcmp(kind, "callsite") || !strcmp(tcell(l, i, "param"), "1")) continue;
        if (!strcmp(kind, "ldata") && !*tcell(l, i, "name")) continue; /* data in the code: RTC frame descriptors */
        if (!strcmp(kind, "block")) {
            OpenBlock *b = vec_push_zero(&stack);
            b->start = num(tcell(l, i, "offset"));
            b->end = b->start + num(tcell(l, i, "length"));
            continue;
        }
        if (!strcmp(kind, "end")) {
            if (!stack.len) continue;
            OpenBlock *b = &stack.data[--stack.len];
            if (nlines) {
                u32 first_line = block_first_line(marks.data, marks.len, b->start, b->end);
                u32 last_line = block_last_line(marks.data, marks.len, b->start, b->end);
                if (!last_line || last_line < first_line) last_line = first_line;
                BodyLine *at = AT(first_line);
                char *text = xprintf("{%s", sb_cstr(&b->decls));
                /* an enclosing block's opening on the same line comes first */
                StrBuf h = {0};
                sb_puts(&h, sb_cstr(&at->head));
                if (h.len) sb_putc(&h, ' ');
                sb_puts(&h, text);
                sb_free(&at->head);
                at->head = h;
                free(text);
                at->opens++;
                AT(last_line)->closes++;
            } else {
                char *text = xprintf("{%s }", sb_cstr(&b->decls));
                vec_push(&top, text);
            }
            sb_free(&b->decls);
            continue;
        }
        char *text;
        if (!strcmp(kind, "label")) text = xprintf("/* label %s */", tcell(l, i, "name"));
        else text = xprintf("%s;", tcell(l, i, "decl"));
        if (stack.len) {
            sb_putc(&stack.data[stack.len - 1].decls, ' ');
            sb_puts(&stack.data[stack.len - 1].decls, text);
            free(text);
        } else {
            vec_push(&top, text);
        }
    }
    vec_free(&stack);

    /* a brace written after its line: blank lines (not those of the declarations) dropped to keep the closing brace
     * on its line, the others shifted */
    u32 room = end_line > brace + 1 ? end_line - brace - 1 : 0;
    u32 excess = nlines > room ? nlines - room : 0, kept = nlines;
    u8 *keep = xcalloc(nlines + 1, 1);
    for (u32 k = 0; k < nlines; k++) {
        const BodyLine *b = &body[k];
        keep[k] = !(excess && k >= top.len && !b->head.len && !b->note.len && !b->opens && !b->closes);
        if (!keep[k]) excess--, kept--;
    }

    /* write the body: the declarations at function scope first, one per line, sharing lines with code */
    size_t next_top = 0;
    int depth = 0;
    for (u32 k = 0, written = 0; k < nlines; k++) {
        BodyLine *b = &body[k];
        if (!keep[k]) continue;
        bool last = ++written == kept;
        StrBuf text = {0};
        while (next_top < top.len && (!last || next_top + 1 == top.len || !text.len)) {
            sb_printf(&text, "%s%s", text.len ? " " : "", top.data[next_top++]);
            if (!last) break;
        }
        if (b->head.len) sb_printf(&text, "%s%s", text.len ? " " : "", sb_cstr(&b->head));
        for (int c = 0; c < b->closes; c++) sb_puts(&text, text.len ? " }" : "}");
        if (b->note.len) sb_printf(&text, "%s//%s", text.len ? "  " : "", sb_cstr(&b->note));
        int indent = 4 * (1 + depth - (!b->head.len && b->closes ? b->closes : 0));
        if (indent < 4) indent = 4;
        if (text.len) put_line(w, "%*s%s", indent, "", sb_cstr(&text));
        else put_line(w, "");
        depth += b->opens - b->closes;
        sb_free(&text);
        sb_free(&b->head);
        sb_free(&b->note);
    }
    for (; next_top < top.len; next_top++) put_line(w, "    %s", top.data[next_top]);
#undef AT
    free(keep);
    free(body);
    strlist_free(&top);
    vec_free(&marks);
    if (end_line >= w->line) {
        pad_to(w, end_line);
        put_line(w, "}");
    } else {
        put_line(w, "} // pdbx: the closing brace's line entry is line %u", end_line);
    }
}

static bool u32vec_has(const U32Vec *v, u32 x) {
    for (size_t i = 0; i < v->len; i++)
        if (v->data[i] == x) return true;
    return false;
}

void draft_body_lifted(Tables *ts, Writer *w, u32 fr, const LiftResult *lr) {
    const Tsv *f = tables_get(ts, T_FUNCTIONS), *l = tables_get(ts, T_LOCALS);
    const char *va = tcell(f, fr, "va");
    u32 open = (u32)num(tcell(f, fr, "line")), end_line = (u32)num(tcell(f, fr, "end_line"));

    /* Collect non-parameter locals not emitted inline and not inside suppressed assert blocks. */
    StrList top = {0};
    StrMap seen_names = {0};
    u32 first, n;
    group_rows(l, tcol(l, "func_va"), va, &first, &n);
    int skip_depth = 0;
    int depth = 0;
    for (u32 i = first; i < first + n; i++) {
        const char *kind = tcell(l, i, "kind");
        if (!strcmp(kind, "block")) {
            u32 off = (u32)num(tcell(l, i, "offset"));
            depth++;
            if (skip_depth > 0 || u32vec_has(&lr->skip_blocks, off)) skip_depth++;
            continue;
        }
        if (!strcmp(kind, "end")) {
            if (skip_depth > 0) skip_depth--;
            if (depth > 0) depth--;
            continue;
        }
        if (skip_depth > 0) continue;
        if (!strcmp(kind, "framecookie") || !strcmp(kind, "callsite") || !strcmp(kind, "label") ||
            !strcmp(tcell(l, i, "param"), "1"))
            continue;
        if (!strcmp(kind, "ldata") && !*tcell(l, i, "name")) continue;
        if (u32vec_has(&lr->inline_locals, i)) continue;
        const char *lname = tcell(l, i, "name");
        if (*lname && smap_get(&seen_names, lname)) continue;
        if (*lname) smap_set(&seen_names, lname, 1);
        vec_push(&top, xprintf("%s;", tcell(l, i, "decl")));
    }
    smap_free(&seen_names);

    /* One-line function with 0 or 1 statement and no separate local declarations. */
    if (open > 0 && end_line == open && lr->full && top.len == 0 && lr->stmts.len <= 1) {
        if (lr->stmts.len == 0) put_line(w, "{ }");
        else put_line(w, "{ %s }", lr->stmts.data[0].text);
        strlist_free(&top);
        return;
    }

    put_line(w, "{");
    if (!lr->full) {
        put_line(w, "    // pdbx: partial lift (%u of %u instructions unrecognised)", lr->insn_unrec, lr->insn_total);
    }

    for (size_t i = 0; i < top.len; i++) put_line(w, "    %s", top.data[i]);
    strlist_free(&top);

    for (size_t i = 0; i < lr->stmts.len; i++) {
        const LiftStmt *s = &lr->stmts.data[i];
        if (open > 0 && s->line > w->line && (end_line == 0 || s->line < end_line)) pad_to(w, s->line);
        int ind = 4 * (1 + (s->indent > 0 ? s->indent : 0));
        put_line(w, "%*s%s", ind, "", s->text);
    }

    if (end_line >= w->line && open > 0) {
        pad_to(w, end_line);
        put_line(w, "}");
    } else if (open > 0 && end_line > open && w->line > end_line) {
        put_line(w, "} // pdbx: the closing brace's line entry is line %u", end_line);
    } else {
        put_line(w, "}");
    }
}

int cmd_skeleton(Tables *ts, int argc, char **argv) {
    const char *arg = NULL;
    bool do_lift = false;
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--lift") == 0) do_lift = true;
        else if (argv[i][0] == '-') {
            fprintf(stderr, "pdbx: skeleton: unknown option %s\n", argv[i]);
            return 2;
        } else if (!arg) arg = argv[i];
        else {
            fprintf(stderr, "pdbx: skeleton: unexpected argument %s\n", argv[i]);
            return 2;
        }
    }
    if (!arg) {
        fprintf(stderr, "usage: pdbx.exe skeleton <object|path substring> [--lift]\n");
        return 2;
    }
    U32Vec mods = {0};
    find_modules(ts, arg, &mods);
    const Tsv *m = tables_get(ts, T_MODULES), *f = tables_get(ts, T_FUNCTIONS);
    if (mods.len != 1) {
        if (!mods.len) fprintf(stderr, "pdbx: no module matches %s\n", arg);
        else {
            fprintf(stderr, "pdbx: %zu modules match %s:\n", mods.len, arg);
            for (size_t i = 0; i < mods.len; i++)
                fprintf(stderr, "  %5s  %-50s %s\n", tcell(m, mods.data[i], "mod"), tcell(m, mods.data[i], "object"),
                        tcell(m, mods.data[i], "source"));
        }
        vec_free(&mods);
        return 1;
    }
    u32 mr = mods.data[0];
    vec_free(&mods);
    LiftCtx *lc = do_lift ? lift_open(ts) : NULL;
    const char *source = tcell(m, mr, "source");
    bool c_lang = strcmp(tcell(m, mr, "language"), "c") == 0;
    U32Vec rows = {0};
    module_functions_by_line(ts, mr, &rows);
    Writer w = {{0}, 1};
    size_t others = 0;
    /* the module's globals (not function-local statics): a dynamic initializer places its global's definition */
    const Tsv *g = tables_get(ts, T_GLOBALS);
    U32Vec globals = {0};
    module_globals(ts, tcell(m, mr, "mod"), &globals);
    u8 *placed = xcalloc(globals.len + 1, 1);
    for (size_t i = 0; i < rows.len; i++) {
        u32 k = rows.data[i];
        const char *file = tcell(f, k, "file"), *name = tcell(f, k, "name");
        if (!*file || !str_ieq(file, source)) {
            others++;
            continue;
        }
        if (!strchr(name, '`')) {
            write_function(ts, lc, &w, k, c_lang);
            continue;
        }
        /* compiler-generated: "`dynamic initializer for 'g_xFoo''" */
        u32 line = (u32)num(tcell(f, k, "line"));
        const char *quoted = str_prefix(name, "`dynamic initializer for '") ? name + 26 : NULL;
        i64 gi = -1;
        for (size_t j = 0; quoted && j < globals.len && gi < 0; j++) {
            const char *gname = tcell(g, globals.data[j], "name");
            size_t gn = strlen(gname);
            if (!*tcell(g, globals.data[j], "func_va") && strncmp(quoted, gname, gn) == 0 &&
                strcmp(quoted + gn, "''") == 0)
                gi = (i64)j;
        }
        if (gi >= 0) {
            u32 gr = globals.data[gi];
            placed[gi] = 1;
            if (w.line + 1 <= line) pad_to(&w, line - 1);
            put_line(&w, "// data: %s", tcell(g, gr, "va"));
            put_line(&w, "%s; // dynamic initializer %s", tcell(g, gr, "decl"), tcell(f, k, "va"));
        } else {
            if (w.line <= line) pad_to(&w, line);
            put_line(&w, "// pdbx: %s %s (compiler-generated, line %u)", tcell(f, k, "va"), name, line);
        }
    }
    bool any_global = false;
    for (size_t j = 0; j < globals.len; j++) {
        u32 gr = globals.data[j];
        if (placed[j] || *tcell(g, gr, "func_va") || strstr(tcell(g, gr, "name"), "$initializer$")) continue;
        if (!any_global) {
            put_line(&w, "");
            put_line(&w, "// pdbx: globals the PDB places in %s (their lines are not recorded):",
                     tcell(m, mr, "object"));
            any_global = true;
        }
        put_line(&w, "//   %s  %s;", tcell(g, gr, "va"), tcell(g, gr, "decl"));
    }
    free(placed);
    vec_free(&globals);
    if (others) {
        put_line(&w, "");
        put_line(&w, "// pdbx: functions the PDB places in %s whose lines are in other files (or that have none):",
                 tcell(m, mr, "object"));
        for (size_t i = 0; i < rows.len; i++) {
            u32 k = rows.data[i];
            const char *file = tcell(f, k, "file");
            if (*file && str_ieq(file, source)) continue;
            if (*file)
                put_line(&w, "//   %s  %s  %s:%s", tcell(f, k, "va"), tcell(f, k, "name"), file, tcell(f, k, "line"));
            else put_line(&w, "//   %s  %s  (no line entries)", tcell(f, k, "va"), tcell(f, k, "name"));
        }
    }
    fwrite(w.out.data ? w.out.data : "", 1, w.out.len, stdout);
    sb_free(&w.out);
    vec_free(&rows);
    if (lc) lift_close(lc);
    return 0;
}
