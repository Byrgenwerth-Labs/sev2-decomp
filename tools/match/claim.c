/* claim.c: MATCH functions that no `// match:` line claims, and those lines written without moving a line
 * (match.exe --claim, docs/match.md).
 *
 * Every unit of the run records the functions it compiles that are MATCH and neither claimed nor counted otherwise
 * (an INSTANCE, a compiler-generated function), with the file and line of their first line entry in our object. At the
 * end, the functions that some `// match:` line under src\ already names, or whose definition another annotated
 * address shares (a template's instantiation, a header static's copy), are set aside; the others are listed with the
 * place of their definition, and --write puts `// match: 0x<va>` on the blank line above each definition (or above the
 * comment lines directly above it), checked by scanning the edited text as match.exe does. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "match.h"
#include "sev2/fs.h"

typedef enum {
    CL_CLAIM,    /* written (or, without --write, to write) */
    CL_NOSLOT,   /* no blank line to take above the definition */
    CL_VERIFY,   /* the edited text does not read back as this function's annotation */
    CL_INSTANCE, /* another instantiation or static copy of a definition chosen for another address */
    CL_OWNER,    /* SHARED: the module that owns the kept copy is a unit, and it was not in the run */
    CL_OUTSIDE,  /* defined outside src\ (a system header), or without line entries in our object */
    CL_WRONGMOD, /* defined in the unit while the PDB places this copy in another module */
    CL_RTC,      /* a unit that emits it would claim its .rtc sections, which are not MATCH */
    CL_COUNT
} ClaimKind;

static const char *const KIND_NAMES[CL_COUNT] = {"CLAIM",   "NOSLOT",  "VERIFY", "INSTANCE",
                                                 "OWNER",   "OUTSIDE", "MODULE", "RTC"};

typedef struct {
    u32 va;
    const PdbFunc *pdb;
    char *file;       /* our definition's file, as our object's line table names it (NULL: none) */
    u32 first_line;   /* our first line entry */
    char *unit;       /* the unit (relative) whose copy decided */
    char *unit_path;  /* that unit's absolute path */
    bool own;         /* the unit's own copy (not SHARED) */
    bool owner_unit;  /* SHARED and the owning module is a unit under src\ */
    bool not_match;   /* the deciding copy is not MATCH */
    bool covered;     /* claimed, an INSTANCE, or counted without an annotation */
    bool seen_match;  /* some copy recorded MATCH */
    char *rtc_unit;   /* a unit that emits it, claims nothing yet, and has an .rtc section that is not MATCH */
    /* the plan */
    ClaimKind kind;
    u32 def_line, slot; /* 1-based: the definition's first line and the line the annotation takes */
    u32 instance_of;
    char *why;
} ClaimCand;

struct ClaimTracker {
    Ctx *c;
    bool verbose;
    VEC(ClaimCand) cands;
    U32Map by_va; /* va -> index + 1 */
};

ClaimTracker *claim_new(Ctx *c, bool verbose) {
    ClaimTracker *t = xcalloc(1, sizeof *t);
    t->c = c;
    t->verbose = verbose;
    return t;
}

static ClaimCand *cand_get(ClaimTracker *t, u32 va, bool *inserted) {
    bool ins = false;
    u64 *slot = umap_put(&t->by_va, va, &ins);
    if (ins) {
        ClaimCand *cd = vec_push_zero(&t->cands);
        *slot = t->cands.len;
        cd->va = va;
        if (inserted) *inserted = true;
        return cd;
    }
    if (inserted) *inserted = false;
    return &t->cands.data[*slot - 1];
}

static void cand_set_place(ClaimCand *cd, const Unit *u, const ObjLines *ol, const FuncResult *f) {
    free(cd->file);
    free(cd->unit);
    free(cd->unit_path);
    cd->file = NULL;
    cd->first_line = 0;
    char *file = NULL;
    u32 line = 0;
    if (ol && f->section && obj_lines_first(ol, f->section, f->sec_offset, f->length, &file, &line)) {
        cd->file = fs_abspath(file);
        cd->first_line = line;
    }
    free(file);
    cd->unit = xstrdup(u->rel);
    cd->unit_path = xstrdup(u->path);
}

void claim_record(ClaimTracker *t, const Unit *u, const Coff *obj, const UnitResult *r) {
    /* A unit that claims anything claims its .rtc sections: a first claim in a unit whose .rtc sections are not MATCH
     * would fail it, so what that unit emits is not claimed from here. */
    bool claims = false, rtc_bad = false;
    for (size_t i = 0; i < r->nfuncs; i++) claims |= r->funcs[i].claimed;
    for (size_t i = 0; i < r->ndata; i++) {
        claims |= r->data[i].claimed && r->data[i].kind != DATA_RTC;
        rtc_bad |= r->data[i].kind == DATA_RTC && r->data[i].status != ST_MATCH;
    }
    ObjLines *ol = NULL;
    for (size_t i = 0; i < r->nfuncs; i++) {
        const FuncResult *f = &r->funcs[i];
        if (!f->pdb || f->status == ST_EXTRA) continue;
        if (!claims && rtc_bad && f->section) {
            ClaimCand *cd = cand_get(t, f->va, NULL);
            if (!cd->pdb) cd->pdb = f->pdb;
            if (!cd->rtc_unit) cd->rtc_unit = xstrdup(u->rel);
        }
        if (f->status == ST_MISSING || !f->section) {
            /* the owning unit does not compile it: no other unit's SHARED copy decides */
            if (f->shared) continue;
            ClaimCand *cd = cand_get(t, f->va, NULL);
            cd->pdb = f->pdb;
            cd->own = true;
            cd->not_match = true;
            cd->seen_match = false;
            continue;
        }
        bool owner_unit = f->shared && unit_exists_for_module(t->c, f->owner);
        bool inserted = false;
        ClaimCand *cd = cand_get(t, f->va, &inserted);
        if (inserted) cd->pdb = f->pdb;
        if (f->claimed || f->instance || func_auto_counts(f->pdb)) {
            cd->covered = true;
            continue;
        }
        if (cd->own) continue; /* the unit that owns it decided */
        if (!f->shared) {
            /* the owning unit's copy decides, whatever other units saw */
            cd->own = true;
            cd->owner_unit = false;
            cd->not_match = f->status != ST_MATCH;
            cd->seen_match = f->status == ST_MATCH;
            if (!ol) ol = obj_lines_open(obj);
            cand_set_place(cd, u, ol, f);
            continue;
        }
        if (f->status != ST_MATCH || cd->seen_match) continue;
        /* a SHARED copy that is MATCH: it decides when the owning module is not a unit under src\ */
        cd->seen_match = true;
        cd->owner_unit = owner_unit;
        if (!ol) ol = obj_lines_open(obj);
        cand_set_place(cd, u, ol, f);
    }
    obj_lines_close(ol);
}

/* ---- the definition and the line its annotation takes -------------------------------------------------------- */

static const char *skip_ws(const char *s) {
    while (*s == ' ' || *s == '\t') s++;
    return s;
}

static bool is_blank(const char *s) { return !*skip_ws(s); }

/* The body of a line that is only a `//` comment, or NULL. */
static const char *line_comment(const char *s) {
    const char *p = skip_ws(s);
    return p[0] == '/' && p[1] == '/' ? skip_ws(p + 2) : NULL;
}

static bool is_annotation_body(const char *b) {
    return str_prefix(b, "match:") || str_prefix(b, "data:") || str_prefix(b, "vtable:") || str_prefix(b, "addr:");
}

/* The code of a line without its trailing `//` comment and surrounding blanks (allocated). */
static char *line_code(const char *s) {
    bool in_str = false, in_chr = false;
    const char *end = s + strlen(s);
    for (const char *p = s; *p; p++) {
        if ((in_str || in_chr) && *p == '\\' && p[1]) {
            p++;
            continue;
        }
        if (*p == '"' && !in_chr) in_str = !in_str;
        else if (*p == '\'' && !in_str) in_chr = !in_chr;
        else if (!in_str && !in_chr && p[0] == '/' && p[1] == '/') {
            end = p;
            break;
        }
    }
    const char *b = skip_ws(s);
    if (b > end) b = end;
    while (end > b && (end[-1] == ' ' || end[-1] == '\t' || end[-1] == '\r')) end--;
    return xstrndup(b, (size_t)(end - b));
}

/* True when `line`, directly above a definition's line, is part of that definition: the return type, a template
 * header, the first lines of a declarator. False for what ends a declaration or opens a scope (`;`, `}`, `{`), a blank
 * line, a comment line, a preprocessor line or an access specifier. */
static bool continues_definition(const char *line) {
    const char *p = skip_ws(line);
    if (!*p || *p == '#' || (p[0] == '/' && (p[1] == '/' || p[1] == '*')) || p[0] == '*') return false;
    if (strstr(line, "*/")) return false;
    char *code = line_code(line);
    size_t n = strlen(code);
    bool yes = n > 0 && code[n - 1] != ';' && code[n - 1] != '}' && code[n - 1] != '{' && code[n - 1] != '\\' &&
               strcmp(code, "public:") != 0 && strcmp(code, "protected:") != 0 && strcmp(code, "private:") != 0;
    free(code);
    return yes;
}

bool claim_find_slot(const StrList *lines, u32 first_line, u32 *def_line_out, u32 *slot_out, char **why_out) {
    *def_line_out = *slot_out = 0;
    *why_out = NULL;
    if (!first_line || first_line > lines->len) {
        *why_out = xprintf("line %u is not in the file", first_line);
        return false;
    }
    size_t s = first_line - 1;
    for (;;) {
        while (s > 0 && continues_definition(lines->data[s - 1])) s--;
        /* a body's `{` (or an initializer list's `:`) after blank lines: the declarator is above them */
        const char *code = skip_ws(lines->data[s]);
        if (*code != '{' && *code != ':') break;
        if (code[0] == ':' && code[1] == ':') break;
        size_t k = s;
        while (k > 0 && is_blank(lines->data[k - 1])) k--;
        if (k == s || k == 0 || !continues_definition(lines->data[k - 1])) break;
        s = k - 1;
    }
    *def_line_out = (u32)(s + 1);
    size_t p = s; /* lines [p, s) are comment lines directly above the definition */
    while (p > 0) {
        const char *b = line_comment(lines->data[p - 1]);
        if (!b) break;
        if (is_annotation_body(b)) {
            *why_out = xprintf("line %zu holds `%s`", p, skip_ws(lines->data[p - 1]));
            return false;
        }
        if (str_prefix(b, "stop:") || str_prefix(b, "pending:")) {
            *why_out = xprintf("line %zu holds a `// %.*s` under no annotation", p, str_prefix(b, "stop:") ? 5 : 8, b);
            return false;
        }
        p--;
    }
    if (p == 0) {
        *why_out = xstrdup("no line above the definition");
        return false;
    }
    if (!is_blank(lines->data[p - 1])) {
        const char *shown = skip_ws(lines->data[p - 1]);
        size_t n = strlen(shown);
        *why_out = xprintf("line %zu is not blank: `%.*s%s`", p, (int)(n > 60 ? 60 : n), shown, n > 60 ? "..." : "");
        return false;
    }
    *slot_out = (u32)p;
    return true;
}

/* ---- the edit of one file ---------------------------------------------------------------------------------- */

typedef struct {
    size_t start, len; /* the line's bytes, without its terminator */
} Span;
typedef VEC(Span) SpanVec;

static void line_spans(const char *text, size_t len, SpanVec *out) {
    size_t i = 0, start = 0;
    while (i < len) {
        if (text[i] == '\n' || text[i] == '\r') {
            Span sp = {start, i - start};
            vec_push(out, sp);
            if (text[i] == '\r' && i + 1 < len && text[i + 1] == '\n') i++;
            start = ++i;
            continue;
        }
        i++;
    }
    if (start < len) {
        Span sp = {start, len - start};
        vec_push(out, sp);
    }
}

/* The text with each applied edit's slot line replaced by its annotation, every other byte unchanged. */
static char *edit_text(const char *text, size_t len, const ClaimEdit *edits, size_t nedits, size_t *len_out) {
    SpanVec spans = {0};
    line_spans(text, len, &spans);
    StrBuf out = {0};
    size_t at = 0;
    for (size_t li = 0; li < spans.len; li++) {
        const ClaimEdit *e = NULL;
        for (size_t k = 0; k < nedits; k++) {
            if (edits[k].applied && edits[k].slot == li + 1) e = &edits[k];
        }
        if (!e) continue;
        const Span *sp = &spans.data[li];
        sb_append(&out, text + at, sp->start - at);
        sb_append(&out, e->indent ? e->indent : "", e->indent ? strlen(e->indent) : 0);
        sb_printf(&out, "// match: 0x%08X", e->va);
        at = sp->start + sp->len;
    }
    sb_append(&out, text + at, len - at);
    vec_free(&spans);
    *len_out = out.len;
    return sb_detach(&out);
}

/* The scan's error about line `line`, without its "path:line: " (allocated), or NULL. */
static char *error_at(const StrList *errors, const char *path, u32 line) {
    char *prefix = xprintf("%s:%u: ", path, line);
    size_t n = strlen(prefix);
    char *found = NULL;
    for (size_t i = 0; i < errors->len && !found; i++) {
        if (str_prefix(errors->data[i], prefix)) found = xstrdup(errors->data[i] + n);
    }
    free(prefix);
    return found;
}

/* Why the annotation the edited text holds at e->slot is not this function's (allocated), or NULL when it is. */
static char *check_edit(const char *path, const AnnotList *after, const StrList *errors, const ClaimEdit *e) {
    const Annot *a = NULL;
    for (size_t i = 0; i < after->len; i++) {
        if (after->data[i].line == e->slot) a = &after->data[i];
    }
    if (!a || a->kind != ANNOT_MATCH || a->va != e->va) return xstrdup("the annotation does not read back");
    char *err = error_at(errors, path, e->slot);
    if (err) return err;
    if (a->def_line != e->def_line) {
        return xprintf("the annotation reads the definition at line %u, not %u", a->def_line, e->def_line);
    }
    bool strip = a->is_template || annot_is_template_instance(e->pdb_name);
    if (!annot_names_agree(e->pdb_name, a->def_name, strip)) {
        return xprintf("the definition reads as %s, the PDB's is %s", a->def_name, e->pdb_name);
    }
    if (a->has_nparams && e->has_nparams && a->nparams != e->nparams) {
        return xprintf("the definition has %u parameters, the PDB's %u", a->nparams, e->nparams);
    }
    return NULL;
}

static bool same_annot(const Annot *x, const Annot *y) {
    return x->line == y->line && x->va == y->va && x->kind == y->kind && x->stop == y->stop &&
           x->pending == y->pending && x->def_line == y->def_line && strcmp(x->def_name, y->def_name) == 0;
}

char *claim_apply_text(const char *path, const char *text, size_t len, ClaimEdit *edits, size_t nedits,
                       size_t *len_out) {
    AnnotList before = {0};
    StrList before_errors = {0};
    annot_scan_text(path, text, len, &before, &before_errors);
    StrList lines = str_split_lines(text, len);
    for (size_t k = 0; k < nedits; k++) {
        ClaimEdit *e = &edits[k];
        free(e->why);
        e->why = NULL;
        e->applied = false;
        if (!e->slot || e->slot > lines.len || !is_blank(lines.data[e->slot - 1])) {
            e->why = xprintf("line %u is not blank", e->slot);
            continue;
        }
        bool twice = false;
        for (size_t j = 0; j < k; j++) twice |= edits[j].applied && edits[j].slot == e->slot;
        if (twice) {
            e->why = xprintf("line %u is taken by another annotation", e->slot);
            continue;
        }
        e->applied = true;
    }
    char *out = NULL;
    size_t out_len = 0;
    /* drop the edits that do not read back, until every one left does and the file's other annotations read the same */
    for (int round = 0; round < 64; round++) {
        free(out);
        out = edit_text(text, len, edits, nedits, &out_len);
        AnnotList after = {0};
        StrList errors = {0};
        annot_scan_text(path, out, out_len, &after, &errors);
        bool dropped = false;
        for (size_t k = 0; k < nedits; k++) {
            ClaimEdit *e = &edits[k];
            if (!e->applied) continue;
            char *why = check_edit(path, &after, &errors, e);
            if (why) {
                e->applied = false;
                e->why = why;
                dropped = true;
            }
        }
        if (!dropped) {
            /* the annotations that were there read as before */
            size_t ai = 0;
            for (size_t bi = 0; bi < before.len; bi++) {
                while (ai < after.len && after.data[ai].line < before.data[bi].line) ai++;
                if (ai >= after.len || !same_annot(&before.data[bi], &after.data[ai])) {
                    /* blame the nearest applied edit below it */
                    ClaimEdit *blame = NULL;
                    for (size_t k = 0; k < nedits; k++) {
                        if (edits[k].applied && edits[k].slot > before.data[bi].line &&
                            (!blame || edits[k].slot < blame->slot)) {
                            blame = &edits[k];
                        }
                    }
                    if (blame) {
                        blame->applied = false;
                        blame->why = xprintf("it changes how the annotation at line %u reads",
                                             before.data[bi].line);
                        dropped = true;
                    }
                    break;
                }
            }
        }
        annot_list_free(&after);
        strlist_free(&errors);
        if (!dropped) break;
    }
    strlist_free(&lines);
    annot_list_free(&before);
    strlist_free(&before_errors);
    *len_out = out_len;
    return out;
}

/* ---- the plan, printed and written ---------------------------------------------------------------------------- */

static const char *shown_path(const Ctx *c, const char *path) {
    size_t n = c->src_dir ? strlen(c->src_dir) : 0;
    if (n && str_iprefix(path, c->src_dir) && path[n] == '\\') return path + n + 1;
    return path;
}

static int cmp_cand_ptr(const void *a, const void *b) {
    const ClaimCand *x = *(const ClaimCand *const *)a, *y = *(const ClaimCand *const *)b;
    if (x->kind != y->kind) return x->kind < y->kind ? -1 : 1;
    int c = str_icmp(x->file ? x->file : "", y->file ? y->file : "");
    if (c) return c;
    if (x->first_line != y->first_line) return x->first_line < y->first_line ? -1 : 1;
    return x->va < y->va ? -1 : x->va > y->va ? 1 : 0;
}

/* By the key kept in `why` while grouping (the PDB's defining file and line), then one whose claim fails no unit's
 * .rtc sections, then a unit's own copy, then the lowest address. */
static int cmp_cand_key(const void *a, const void *b) {
    const ClaimCand *x = *(const ClaimCand *const *)a, *y = *(const ClaimCand *const *)b;
    int c = strcmp(x->why, y->why);
    if (c) return c;
    if (!x->rtc_unit != !y->rtc_unit) return x->rtc_unit ? 1 : -1;
    if (x->own != y->own) return x->own ? -1 : 1;
    return x->va < y->va ? -1 : x->va > y->va ? 1 : 0;
}

/* The `// match:` addresses under src\ (any stop: or pending:), and their procedures by defining file and line. */
typedef struct {
    U32Map vas;
    StrMap by_def; /* "<file lower>:<line>" -> index + 1 into funcs (the first) */
    VEC(const PdbFunc *) funcs;
    StrList files; /* every file under src\, as the folder spells it */
    StrMap file_by_lower; /* lower-case path -> index + 1 into files */
} AnnotIndex;

static char *def_key(const PdbFunc *f) {
    char *k = xprintf("%s:%u", f->file, f->line);
    str_lower(k);
    return k;
}

static void index_src(Ctx *c, AnnotIndex *ix) {
    if (!fs_list_files(c->src_dir, &ix->files)) return;
    const StrList files = ix->files;
    for (size_t i = 0; i < files.len; i++) {
        char *lower = xstrdup(files.data[i]);
        str_lower(lower);
        smap_set(&ix->file_by_lower, lower, i + 1);
        free(lower);
        const char *ext = path_ext(files.data[i]);
        if (!str_ieq(ext, ".c") && !str_ieq(ext, ".cpp") && !str_ieq(ext, ".h") && !str_ieq(ext, ".hpp") &&
            !str_ieq(ext, ".inl")) {
            continue;
        }
        AnnotList annots = {0};
        StrList errors = {0};
        annot_scan(files.data[i], &annots, &errors);
        for (size_t a = 0; a < annots.len; a++) {
            if (annots.data[a].kind != ANNOT_MATCH) continue;
            umap_set(&ix->vas, annots.data[a].va, 1);
            const PdbFunc *f = pdbtab_func_at(&c->tabs, annots.data[a].va);
            if (!f || !*f->file || !f->line) continue;
            vec_push(&ix->funcs, f);
            char *k = def_key(f);
            u64 *slot = smap_put(&ix->by_def, k, NULL);
            if (!*slot) *slot = ix->funcs.len;
            free(k);
        }
        annot_list_free(&annots);
        strlist_free(&errors);
    }
}

/* The file under src\ as the folder spells it (our object's line table names it in lower case), or NULL. */
static const char *src_file(const AnnotIndex *ix, const char *path) {
    char *lower = xstrdup(path);
    str_lower(lower);
    const u64 *slot = smap_get(&ix->file_by_lower, lower);
    free(lower);
    return slot ? ix->files.data[*slot - 1] : NULL;
}

/* An annotated procedure compiled from the same definition as f (another instantiation, another static copy). */
static const PdbFunc *annotated_same_def(const AnnotIndex *ix, const PdbFunc *f) {
    if (!*f->file || !f->line) return NULL;
    char *k = def_key(f);
    const u64 *slot = smap_get(&ix->by_def, k);
    free(k);
    if (!slot) return NULL;
    for (size_t i = *slot - 1; i < ix->funcs.len; i++) {
        const PdbFunc *g = ix->funcs.data[i];
        if (g->line != f->line || !str_ieq(g->file, f->file)) continue;
        if (annot_same_definition(g, f)) return g;
    }
    return NULL;
}

static bool reads_lines(const char *path, char **text, size_t *len, StrList *lines) {
    FsTextEncoding enc = FS_TEXT_UTF8;
    if (!fs_read_text(path, text, len, &enc)) return false;
    if (enc != FS_TEXT_UTF8) {
        free(*text);
        *text = NULL;
        return err_set("%s: not plain UTF-8 text (a BOM or UTF-16): not edited", path);
    }
    *lines = str_split_lines(*text, *len);
    return true;
}

int claim_finish(ClaimTracker *t, bool do_write, size_t nunits) {
    Ctx *c = t->c;
    AnnotIndex ix = {0};
    index_src(c, &ix);
    char *src_prefix = xprintf("%s\\", c->src_dir);

    /* the unclaimed MATCH functions */
    VEC(ClaimCand *) todo = {0};
    for (size_t i = 0; i < t->cands.len; i++) {
        ClaimCand *cd = &t->cands.data[i];
        if (cd->covered || !cd->seen_match || cd->not_match || umap_get(&ix.vas, cd->va)) continue;
        if (annotated_same_def(&ix, cd->pdb)) continue;
        vec_push(&todo, cd);
    }

    /* one address per definition (the procedures of one PDB file and line): a unit's own copy first, then the lowest
     * address; the others are its instances */
    for (size_t i = 0; i < todo.len; i++) {
        ClaimCand *cd = todo.data[i];
        cd->kind = CL_CLAIM;
        free(cd->why);
        cd->why = *cd->pdb->file && cd->pdb->line ? def_key(cd->pdb) : xprintf("0x%08X", cd->va);
    }
    if (todo.len > 1) qsort(todo.data, todo.len, sizeof *todo.data, cmp_cand_key);
    for (size_t i = 0; i < todo.len;) {
        size_t j = i + 1;
        while (j < todo.len && strcmp(todo.data[j]->why, todo.data[i]->why) == 0) j++;
        for (size_t x = i; x < j; x++) {
            ClaimCand *a = todo.data[x];
            if (a->kind != CL_CLAIM) continue;
            for (size_t y = x + 1; y < j; y++) {
                ClaimCand *b = todo.data[y];
                if (b->kind != CL_CLAIM || !annot_same_definition(a->pdb, b->pdb)) continue;
                b->kind = CL_INSTANCE;
                b->instance_of = a->va;
            }
        }
        i = j;
    }
    for (size_t i = 0; i < todo.len; i++) {
        free(todo.data[i]->why);
        todo.data[i]->why = NULL;
    }

    /* where each definition is and where its annotation goes */
    StrMap texts = {0}; /* file lower -> index + 1 into ftexts */
    typedef struct {
        char *path;
        char *text;
        size_t len;
        StrList lines;
        bool ok;
        char *why;
    } FileText;
    VEC(FileText) ftexts = {0};
    for (size_t i = 0; i < todo.len; i++) {
        ClaimCand *cd = todo.data[i];
        if (cd->kind != CL_CLAIM) continue;
        if (cd->owner_unit) {
            cd->kind = CL_OWNER;
            continue;
        }
        if (cd->rtc_unit) {
            cd->kind = CL_RTC;
            continue;
        }
        if (!cd->file || !cd->first_line) {
            cd->kind = CL_OUTSIDE;
            cd->why = xstrdup("no line entry in our object");
            continue;
        }
        const char *spelled = src_file(&ix, cd->file);
        if (!str_iprefix(cd->file, src_prefix) || !spelled) {
            cd->kind = CL_OUTSIDE;
            cd->why = xprintf("defined in %s, not under src\\", cd->file);
            continue;
        }
        free(cd->file);
        cd->file = xstrdup(spelled);
        if (!cd->own && str_ieq(cd->file, cd->unit_path)) {
            cd->kind = CL_WRONGMOD;
            continue;
        }
        char *key = xstrdup(cd->file);
        str_lower(key);
        u64 *slot = smap_put(&texts, key, NULL);
        free(key);
        if (!*slot) {
            FileText *ft = vec_push_zero(&ftexts);
            *slot = ftexts.len;
            ft->path = xstrdup(cd->file);
            ft->ok = reads_lines(ft->path, &ft->text, &ft->len, &ft->lines);
            if (!ft->ok) ft->why = xstrdup(err_msg());
        }
        FileText *ft = &ftexts.data[*slot - 1];
        if (!ft->ok) {
            cd->kind = CL_NOSLOT;
            cd->why = xstrdup(ft->why);
            continue;
        }
        if (!claim_find_slot(&ft->lines, cd->first_line, &cd->def_line, &cd->slot, &cd->why)) cd->kind = CL_NOSLOT;
    }

    /* the edits, file by file: each one checked by reading the edited text back */
    int rc = 0;
    for (size_t fi = 0; fi < ftexts.len; fi++) {
        FileText *ft = &ftexts.data[fi];
        if (!ft->ok) continue;
        VEC(ClaimEdit) edits = {0};
        VEC(ClaimCand *) owners = {0};
        for (size_t i = 0; i < todo.len; i++) {
            ClaimCand *cd = todo.data[i];
            if (cd->kind != CL_CLAIM || !str_ieq(cd->file, ft->path)) continue;
            ClaimEdit e = {0};
            e.va = cd->va;
            e.slot = cd->slot;
            e.def_line = cd->def_line;
            e.pdb_name = cd->pdb->name;
            e.has_nparams = cd->pdb->has_nparams;
            e.nparams = cd->pdb->nparams;
            const char *d = ft->lines.data[cd->def_line - 1];
            e.indent = xstrndup(d, (size_t)(skip_ws(d) - d));
            vec_push(&edits, e);
            vec_push(&owners, cd);
        }
        if (!edits.len) {
            vec_free(&edits);
            vec_free(&owners);
            continue;
        }
        size_t out_len = 0;
        char *out = claim_apply_text(ft->path, ft->text, ft->len, edits.data, edits.len, &out_len);
        bool any = false;
        for (size_t k = 0; k < edits.len; k++) {
            if (edits.data[k].applied) {
                any = true;
            } else {
                owners.data[k]->kind = CL_VERIFY;
                owners.data[k]->why = edits.data[k].why;
                edits.data[k].why = NULL;
            }
        }
        if (do_write && any && !fs_write_atomic(ft->path, out, out_len)) {
            fprintf(stderr, "match: --claim: writing %s: %s\n", ft->path, err_msg());
            rc = 2;
            for (size_t k = 0; k < edits.len; k++) {
                if (!edits.data[k].applied) continue;
                owners.data[k]->kind = CL_VERIFY;
                owners.data[k]->why = xprintf("not written: %s", err_msg());
            }
        }
        free(out);
        for (size_t k = 0; k < edits.len; k++) {
            free(edits.data[k].why);
            free(edits.data[k].indent);
        }
        vec_free(&edits);
        vec_free(&owners);
    }

    /* the listing */
    if (todo.len > 1) qsort(todo.data, todo.len, sizeof *todo.data, cmp_cand_ptr);
    u32 counts[CL_COUNT] = {0};
    for (size_t i = 0; i < todo.len; i++) {
        const ClaimCand *cd = todo.data[i];
        counts[cd->kind]++;
        const char *name = cd->pdb->name;
        switch (cd->kind) {
        case CL_CLAIM:
            printf("CLAIM    0x%08X  %s:%u  %s  (line %u)%s\n", cd->va, shown_path(c, cd->file), cd->def_line, name,
                   cd->slot, cd->own ? "" : "  [SHARED]");
            break;
        case CL_NOSLOT:
        case CL_VERIFY:
            printf("%-8s 0x%08X  %s:%u  %s  (%s)\n", KIND_NAMES[cd->kind], cd->va, shown_path(c, cd->file),
                   cd->def_line ? cd->def_line : cd->first_line, name, cd->why ? cd->why : "");
            break;
        case CL_INSTANCE:
            if (t->verbose) {
                printf("INSTANCE 0x%08X  %s  (counts with 0x%08X once that is claimed)\n", cd->va, name,
                       cd->instance_of);
            }
            break;
        case CL_OWNER: {
            const PdbModule *m = pdbtab_module(&c->tabs, cd->pdb->mod);
            printf("OWNER    0x%08X  %s  (SHARED: the unit of %s decides; run --claim on it)\n", cd->va, name,
                   m ? m->object : "its module");
            break;
        }
        case CL_OUTSIDE:
            printf("OUTSIDE  0x%08X  %s  (%s)\n", cd->va, name, cd->why ? cd->why : "");
            break;
        case CL_WRONGMOD: {
            const PdbModule *m = pdbtab_module(&c->tabs, cd->pdb->mod);
            printf("MODULE   0x%08X  %s:%u  %s  (defined in the unit; the PDB places it in %s)\n", cd->va,
                   shown_path(c, cd->file), cd->first_line, name, m ? m->object : "another module");
            break;
        }
        case CL_RTC:
            printf("RTC      0x%08X  %s  (%s claims nothing yet and its .rtc sections are not MATCH: a claim fails it)\n",
                   cd->va, name, cd->rtc_unit);
            break;
        default: break;
        }
    }
    u32 unclaimed = (u32)todo.len;
    printf("claim: %zu unit%s: %u unclaimed MATCH function%s: %u %s, %u without a blank line, %u not read back, "
           "%u more instance%s of those, %u decided by their owner's unit, %u outside src\\, %u in the wrong unit, "
           "%u held by a unit's .rtc sections%s\n",
           nunits, nunits == 1 ? "" : "s", unclaimed, unclaimed == 1 ? "" : "s", counts[CL_CLAIM],
           do_write ? "annotated" : "to annotate", counts[CL_NOSLOT], counts[CL_VERIFY], counts[CL_INSTANCE],
           counts[CL_INSTANCE] == 1 ? "" : "s", counts[CL_OWNER], counts[CL_OUTSIDE], counts[CL_WRONGMOD],
           counts[CL_RTC], !do_write && counts[CL_CLAIM] ? " (dry run; --write applies)" : "");
    if (!rc && (counts[CL_NOSLOT] || counts[CL_VERIFY])) rc = 1;

    for (size_t fi = 0; fi < ftexts.len; fi++) {
        free(ftexts.data[fi].path);
        free(ftexts.data[fi].text);
        free(ftexts.data[fi].why);
        strlist_free(&ftexts.data[fi].lines);
    }
    vec_free(&ftexts);
    smap_free(&texts);
    vec_free(&todo);
    free(src_prefix);
    umap_free(&ix.vas);
    smap_free(&ix.by_def);
    smap_free(&ix.file_by_lower);
    strlist_free(&ix.files);
    vec_free(&ix.funcs);
    claim_free(t);
    return rc;
}

void claim_free(ClaimTracker *t) {
    if (!t) return;
    for (size_t i = 0; i < t->cands.len; i++) {
        free(t->cands.data[i].file);
        free(t->cands.data[i].unit);
        free(t->cands.data[i].unit_path);
        free(t->cands.data[i].why);
        free(t->cands.data[i].rtc_unit);
    }
    vec_free(&t->cands);
    umap_free(&t->by_va);
    free(t);
}
