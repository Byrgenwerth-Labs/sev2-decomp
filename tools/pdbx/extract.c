/* extract: the PDB and the exe into the tables of docs/pdb-tables.md. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <windows.h>

#include <dbghelp.h>

#include "pdbx.h"
#include "sev2/fs.h"
#include "sev2/pe.h"

const char *const PDBX_TABLES[] = {"modules", "functions", "publics", "globals", "contribs", "thunks",
                                   "locals",  "lines",     "types",   "members", "vtables",  "sections", "files", "xrefs", NULL};

typedef struct {
    const char *mangled;
    u32 contrib_size;
    i32 contrib_mod;
    bool has_contrib;
    u32 first_line, nlines; /* range of Pdb.lines */
    const char *file;
    u32 line, end_line;
} ProcInfo;

typedef struct {
    Pdb *p;
    const Pe *pe;
    const char *dir;
    ProcInfo *pi;
    i32 *line_proc;   /* per line: the procedure holding it, or -1 */
    const char **undecorated; /* per public */
    u32 *pub_order;   /* publics sorted by address */
    u32 *contrib_order; /* contributions sorted by address */
    U32Map contrib_at;  /* address -> first contribution starting there (index + 1) */
    U32Map thunk_at;    /* address -> thunk index */
    U32Map proc_at;     /* address -> first procedure there */
    u8 *param;          /* per local: 0 not a parameter, 1 a parameter, 2 not applicable */
    u64 rows[16];
    u64 nvtables, nvslots, orphan_lines, dup_lines, nparams, nparam_procs;
    u64 complete_udts, complete_enums;
    u64 contrib_mismatch, size_differs, jump_tables, multi_defs;
    u64 files_checksummed, files_modules_differ, files_chk_extra, files_chk_extra_mods, files_case_differs;
    XrefStats xrefs;
} Ctx;

/* ---- helpers ---------------------------------------------------------------------------------------------------- */

static void cell_hex(TsvWriter *w, const char *fmt, u64 v) {
    char buf[32];
    snprintf(buf, sizeof buf, fmt, (unsigned long long)v);
    tsv_str(w, buf);
}

static void cell_va(TsvWriter *w, u32 va) {
    if (va) tsv_hex32(w, va);
    else tsv_str(w, NULL);
}

static void cell_rva(TsvWriter *w, const Ctx *c, u32 va) {
    if (va) tsv_hex32(w, va - c->p->image_base);
    else tsv_str(w, NULL);
}

static void cell_ti(TsvWriter *w, u32 ti) { cell_hex(w, "0x%04llX", ti); }

static bool save(Ctx *c, int which, TsvWriter *w, u64 rows) {
    char *path = xprintf("%s\\%s.tsv", c->dir, PDBX_TABLES[which]);
    bool ok = tsv_save(w, path);
    free(path);
    c->rows[which] = rows;
    return ok;
}

static const char *undecorate(Arena *a, const char *name, DWORD flags) {
    char buf[4096];
    if (name[0] != '?' || !UnDecorateSymbolName(name, buf, sizeof buf, flags)) return "";
    return text_utf8(a, arena_strdup(a, buf));
}

static int cmp_u32_by_va_public(void *ctx, const void *a, const void *b) {
    const Pdb *p = ctx;
    const PdbPublic *x = &p->publics.data[*(const u32 *)a], *y = &p->publics.data[*(const u32 *)b];
    if (x->va != y->va) return x->va < y->va ? -1 : 1;
    return strcmp(x->name, y->name);
}

static int cmp_u32_by_va_contrib(void *ctx, const void *a, const void *b) {
    const Pdb *p = ctx;
    u32 i = *(const u32 *)a, j = *(const u32 *)b;
    const PdbContrib *x = &p->contribs.data[i], *y = &p->contribs.data[j];
    if (x->va != y->va) return x->va < y->va ? -1 : 1;
    return i < j ? -1 : i > j;
}

/* The first procedure at or below va that holds it, preferring procedures over thunks at one address. */
static i32 proc_holding(const Pdb *p, u32 va) {
    size_t lo = 0, hi = p->procs.len;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (p->procs.data[mid].va <= va) lo = mid + 1;
        else hi = mid;
    }
    if (!lo) return -1;
    u32 start = p->procs.data[lo - 1].va;
    size_t first = lo - 1;
    while (first && p->procs.data[first - 1].va == start) first--;
    const PdbProc *pr = &p->procs.data[first];
    if (va == pr->va || va - pr->va < pr->size) return (i32)first;
    return -1;
}

/* The contribution holding va (sorted search), or -1. */
static i32 contrib_holding(const Ctx *c, u32 va) {
    const Pdb *p = c->p;
    size_t lo = 0, hi = p->contribs.len;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (p->contribs.data[c->contrib_order[mid]].va <= va) lo = mid + 1;
        else hi = mid;
    }
    while (lo) {
        const PdbContrib *k = &p->contribs.data[c->contrib_order[lo - 1]];
        if (k->va && va - k->va < k->size) return (i32)c->contrib_order[lo - 1];
        if (k->va != va) break;
        lo--;
    }
    return -1;
}

static bool special_line(u32 line) { return line >= 0xF00000; }

/* A parameter's frame record and the signature can differ in the top-level const of the value ("const unsigned int"
 * against "unsigned int", "const char *const" against "const char *"). */
static bool same_param_type(Tpi *t, u32 a, u32 b) {
    if (a == b) return true;
    a = tpi_strip_modifiers(t, a, NULL);
    b = tpi_strip_modifiers(t, b, NULL);
    if (a == b) return true;
    const TpiRec *ra = tpi_rec(t, a), *rb = tpi_rec(t, b);
    if (ra && rb && ra->leaf == 0x1002 && rb->leaf == 0x1002) {
        Rd x = tpi_body(t, ra), y = tpi_body(t, rb);
        u32 pa = rd_u32(&x), aa = rd_u32(&x), pb = rd_u32(&y), ab = rd_u32(&y);
        /* the same pointee and mode, without const, volatile, unaligned and restrict */
        if (pa == pb && (aa & ~0x1E00u) == (ab & ~0x1E00u)) return true;
    }
    return strcmp(tpi_name(t, a), tpi_name(t, b)) == 0;
}

/* ---- indexes ---------------------------------------------------------------------------------------------------- */

static void build_indexes(Ctx *c) {
    Pdb *p = c->p;
    c->undecorated = xcalloc(p->publics.len + 1, sizeof *c->undecorated);
    c->pub_order = xcalloc(p->publics.len + 1, sizeof *c->pub_order);
    for (size_t i = 0; i < p->publics.len; i++) {
        c->pub_order[i] = (u32)i;
        c->undecorated[i] = undecorate(&p->arena, p->publics.data[i].name, UNDNAME_COMPLETE);
    }
    qsort_s(c->pub_order, p->publics.len, sizeof *c->pub_order, cmp_u32_by_va_public, p);
    c->contrib_order = xcalloc(p->contribs.len + 1, sizeof *c->contrib_order);
    for (size_t i = 0; i < p->contribs.len; i++) {
        c->contrib_order[i] = (u32)i;
        const PdbContrib *k = &p->contribs.data[i];
        bool inserted = false;
        u64 *v = k->va && k->size ? umap_put(&c->contrib_at, k->va, &inserted) : NULL;
        if (v && inserted) *v = i;
    }
    qsort_s(c->contrib_order, p->contribs.len, sizeof *c->contrib_order, cmp_u32_by_va_contrib, p);
    for (size_t i = 0; i < p->thunks.len; i++) {
        bool inserted;
        u64 *v = umap_put(&c->thunk_at, p->thunks.data[i].va, &inserted);
        if (inserted) *v = i;
    }
    for (size_t i = 0; i < p->procs.len; i++) {
        bool inserted;
        u64 *v = umap_put(&c->proc_at, p->procs.data[i].va, &inserted);
        if (inserted) *v = i;
    }

    /* lines to procedures */
    c->pi = xcalloc(p->procs.len + 1, sizeof *c->pi);
    c->line_proc = xcalloc(p->lines.len + 1, sizeof *c->line_proc);
    for (size_t i = 0; i < p->lines.len; i++) {
        i32 k = proc_holding(p, p->lines.data[i].va);
        c->line_proc[i] = k;
        if (k < 0) {
            c->orphan_lines++;
            continue;
        }
        ProcInfo *pi = &c->pi[k];
        if (!pi->nlines) pi->first_line = (u32)i;
        pi->nlines = (u32)i - pi->first_line + 1;
        if (i && p->lines.data[i - 1].va == p->lines.data[i].va && p->lines.data[i - 1].mod != p->lines.data[i].mod)
            c->dup_lines++;
    }
    for (size_t k = 0; k < p->procs.len; k++) {
        ProcInfo *pi = &c->pi[k];
        for (u32 i = pi->first_line; i < pi->first_line + pi->nlines; i++) {
            const PdbLine *l = &p->lines.data[i];
            if (c->line_proc[i] != (i32)k || special_line(l->line)) continue;
            if (!pi->file) {
                pi->file = l->file;
                pi->line = pi->end_line = l->line;
            } else if (l->file == pi->file && l->line > pi->end_line) {
                pi->end_line = l->line;
            }
        }
    }

    /* each procedure's decorated name and contribution */
    for (size_t k = 0; k < p->procs.len; k++) {
        const PdbProc *pr = &p->procs.data[k];
        ProcInfo *pi = &c->pi[k];
        pi->mangled = "";
        pi->contrib_mod = -1;
        u64 *ci = pr->va ? umap_get(&c->contrib_at, pr->va) : NULL;
        if (ci) {
            const PdbContrib *k2 = &p->contribs.data[*ci];
            pi->has_contrib = true;
            pi->contrib_size = k2->size;
            pi->contrib_mod = k2->mod;
            if (k2->mod != pr->mod) c->contrib_mismatch++;
            if (k2->size != pr->size && pr->kind != PROC_THUNK) c->size_differs++;
        }
        if (!pr->va) continue;
        /* the publics at this address */
        size_t lo = 0, hi = p->publics.len;
        while (lo < hi) {
            size_t mid = (lo + hi) / 2;
            if (p->publics.data[c->pub_order[mid]].va < pr->va) lo = mid + 1;
            else hi = mid;
        }
        int best = -1, best_score = -1;
        for (size_t i = lo; i < p->publics.len && p->publics.data[c->pub_order[i]].va == pr->va; i++) {
            u32 j = c->pub_order[i];
            int score = (p->publics.data[j].flags & 2) ? 2 : 0;
            if (score == 2 && best_score >= 2) {
                const char *only = undecorate(&p->arena, p->publics.data[j].name, UNDNAME_NAME_ONLY);
                if (strcmp(only, pr->name) == 0) score = 3;
            }
            if (score > best_score) best = (int)j, best_score = score;
        }
        if (best >= 0) pi->mangled = p->publics.data[best].name;
    }

    /* parameters: the first S_BPREL32/S_REGREL32/S_REGISTER records at function scope whose types are this and the
     * arguments, in order */
    c->param = xcalloc(p->locals.len + 1, 1);
    memset(c->param, 2, p->locals.len);
    U32Vec args = {0}, want = {0};
    for (size_t k = 0; k < p->procs.len; k++) {
        const PdbProc *pr = &p->procs.data[k];
        TpiProc tp;
        if (!pr->nlocals || !tpi_proc(&p->tpi, pr->type, &tp)) continue;
        bool frame = false;
        for (u32 i = pr->first_local; i < pr->first_local + pr->nlocals && !frame; i++)
            frame = p->locals.data[i].kind == LOC_BPREL || p->locals.data[i].kind == LOC_REGREL;
        want.len = 0;
        if (tp.member && tp.this_ti) vec_push(&want, tp.this_ti);
        if (tpi_args(&p->tpi, tp.args, &args))
            for (size_t i = 0; i < args.len; i++)
                if (args.data[i]) vec_push(&want, args.data[i]);
        size_t next = 0;
        for (u32 i = pr->first_local; i < pr->first_local + pr->nlocals; i++) {
            const PdbLocal *l = &p->locals.data[i];
            if (l->depth || (l->kind != LOC_BPREL && l->kind != LOC_REGREL && l->kind != LOC_REGISTER)) continue;
            bool is = next < want.len && same_param_type(&p->tpi, l->type, want.data[next]);
            c->param[i] = is;
            if (is) next++;
            else next = want.len; /* the parameters come first: no more after a local */
        }
        if (want.len && frame) {
            c->nparams++;
            c->nparam_procs += next == want.len;
        }
    }
    vec_free(&args);
    vec_free(&want);
}

/* ---- tables ----------------------------------------------------------------------------------------------------- */

static bool write_sections(Ctx *c) {
    static const char *const COLS[] = {"index", "name", "va", "vsize", "characteristics_hex"};
    TsvWriter w;
    tsv_begin(&w, COLS, COUNTOF(COLS));
    for (u32 i = 0; i < c->p->nsections; i++) {
        const PdbSection *s = &c->p->sections[i];
        tsv_u64(&w, i + 1);
        tsv_str(&w, s->name);
        tsv_hex32(&w, c->p->image_base + s->rva);
        tsv_u64(&w, s->vsize);
        cell_hex(&w, "0x%08llX", s->characteristics);
        tsv_end_row(&w);
    }
    return save(c, T_SECTIONS, &w, c->p->nsections);
}

static const char *machine_name(u16 m) {
    switch (m) {
    case 0x03: return "80386";
    case 0x04: return "80486";
    case 0x05: return "pentium";
    case 0x06: return "pentiumpro";
    case 0x07: return "pentium3";
    case 0xD0: return "x64";
    default: return NULL;
    }
}

static bool write_modules(Ctx *c) {
    static const char *const COLS[] = {"mod",        "object",    "library",   "obj_path", "source",   "cwd",
                                       "compiler",   "cmd",       "module_pdb", "fe_ver",  "be_ver",   "language",
                                       "machine",    "flags_hex", "nprocs",    "stream",   "sym_bytes", "c11_bytes",
                                       "c13_bytes",  "nfiles",    "compiler_string"};
    TsvWriter w;
    tsv_begin(&w, COLS, COUNTOF(COLS));
    for (size_t i = 0; i < c->p->modules.len; i++) {
        const PdbModule *m = &c->p->modules.data[i];
        tsv_u64(&w, i);
        tsv_str(&w, m->object);
        tsv_str(&w, m->library);
        tsv_str(&w, m->obj_path);
        tsv_str(&w, m->source);
        tsv_str(&w, m->cwd);
        tsv_str(&w, m->compiler);
        tsv_str(&w, m->cmd);
        tsv_str(&w, m->module_pdb);
        tsv_str(&w, m->fe_ver);
        tsv_str(&w, m->be_ver);
        if (m->has_compile) {
            const char *lang = cv_language(m->cflags & 0xFF);
            if (lang) tsv_str(&w, lang);
            else tsv_u64(&w, m->cflags & 0xFF);
            const char *mach = machine_name(m->machine);
            if (mach) tsv_str(&w, mach);
            else cell_hex(&w, "0x%02llX", m->machine);
            cell_hex(&w, "0x%08llX", m->cflags);
        } else {
            tsv_str(&w, NULL), tsv_str(&w, NULL), tsv_str(&w, NULL);
        }
        tsv_u64(&w, m->nprocs);
        if (m->stream != 0xFFFF) tsv_u64(&w, m->stream);
        else tsv_str(&w, NULL);
        tsv_u64(&w, m->sym_bytes);
        tsv_u64(&w, m->c11_bytes);
        tsv_u64(&w, m->c13_bytes);
        tsv_u64(&w, m->nfiles);
        tsv_str(&w, m->compiler_string);
        tsv_end_row(&w);
    }
    return save(c, T_MODULES, &w, c->p->modules.len);
}

static bool write_functions(Ctx *c) {
    static const char *const COLS[] = {
        "va",        "rva",      "size",     "contrib_size", "kind",      "name",           "mangled",
        "mod",       "object",   "file",     "line",         "end_line",  "type_hex",       "sig",
        "dbg_start", "dbg_end",  "frame_size", "frame_flags_hex", "callconv", "ret_type", "nparams",
        "class",     "method",   "proc_flags_hex", "contrib_mod", "thunk_kind"};
    Pdb *p = c->p;
    TsvWriter w;
    tsv_begin(&w, COLS, COUNTOF(COLS));
    for (size_t k = 0; k < p->procs.len; k++) {
        const PdbProc *pr = &p->procs.data[k];
        const ProcInfo *pi = &c->pi[k];
        cell_va(&w, pr->va);
        cell_rva(&w, c, pr->va);
        tsv_u64(&w, pr->size);
        if (pi->has_contrib) tsv_u64(&w, pi->contrib_size);
        else tsv_str(&w, NULL);
        tsv_str(&w, PROC_KIND_NAMES[pr->kind]);
        tsv_str(&w, pr->name);
        tsv_str(&w, pi->mangled);
        tsv_u64(&w, pr->mod);
        tsv_str(&w, p->modules.data[pr->mod].object);
        tsv_str(&w, pi->file);
        if (pi->file) tsv_u64(&w, pi->line), tsv_u64(&w, pi->end_line);
        else tsv_str(&w, NULL), tsv_str(&w, NULL);
        TpiProc tp = {0};
        bool typed = pr->kind != PROC_THUNK && tpi_proc(&p->tpi, pr->type, &tp);
        if (pr->kind != PROC_THUNK) cell_ti(&w, pr->type);
        else tsv_str(&w, NULL);
        if (typed) {
            char *sig = tpi_decl(&p->tpi, pr->type, pr->name);
            bool is_static = tp.member && !tp.this_ti;
            if (is_static) tsv_fmt(&w, "static %s", sig);
            else tsv_str(&w, sig);
            free(sig);
        } else {
            tsv_str(&w, NULL);
        }
        if (pr->kind != PROC_THUNK) tsv_u64(&w, pr->dbg_start), tsv_u64(&w, pr->dbg_end);
        else tsv_str(&w, NULL), tsv_str(&w, NULL);
        if (pr->has_frame) tsv_u64(&w, pr->frame_size), cell_hex(&w, "0x%08llX", pr->frame_flags);
        else tsv_str(&w, NULL), tsv_str(&w, NULL);
        if (typed) {
            tsv_str(&w, cv_callconv(tp.cc));
            tsv_str(&w, tpi_name(&p->tpi, tp.ret));
            tsv_u64(&w, tp.nparams);
            tsv_str(&w, tp.member ? tpi_name(&p->tpi, tp.cls) : NULL);
            tsv_str(&w, !tp.member ? NULL : !tp.this_ti ? "static" : tpi_this_const(&p->tpi, &tp) ? "member const"
                                                                                                    : "member");
        } else {
            for (int i = 0; i < 5; i++) tsv_str(&w, NULL);
        }
        cell_hex(&w, "0x%02llX", pr->flags);
        if (pi->has_contrib) tsv_u64(&w, (u64)pi->contrib_mod);
        else tsv_str(&w, NULL);
        if (pr->kind != PROC_THUNK) tsv_str(&w, NULL);
        else if (pr->thunk_ord == 1) tsv_fmt(&w, "adjustor{%u}", pr->thunk_delta);
        else if (pr->thunk_ord == 2) tsv_fmt(&w, "vcall{%u}", pr->thunk_delta);
        else if (pr->thunk_ord == 3) tsv_str(&w, "ordinal3"); /* CodeView's "pcode": VC9's vtordisp thunks */
        else if (pr->thunk_ord == 4) tsv_str(&w, "load");
        else if (pr->thunk_ord == 0) tsv_str(&w, "standard");
        else tsv_fmt(&w, "ord%u", pr->thunk_ord);
        tsv_end_row(&w);
    }
    return save(c, T_FUNCTIONS, &w, p->procs.len);
}

static bool write_publics(Ctx *c) {
    static const char *const COLS[] = {"va", "rva", "flags_hex", "name", "undecorated"};
    Pdb *p = c->p;
    TsvWriter w;
    tsv_begin(&w, COLS, COUNTOF(COLS));
    for (size_t i = 0; i < p->publics.len; i++) {
        u32 j = c->pub_order[i];
        const PdbPublic *pub = &p->publics.data[j];
        cell_va(&w, pub->va);
        cell_rva(&w, c, pub->va);
        cell_hex(&w, "0x%08llX", pub->flags);
        tsv_str(&w, pub->name);
        tsv_str(&w, c->undecorated[j]);
        tsv_end_row(&w);
    }
    return save(c, T_PUBLICS, &w, p->publics.len);
}

static int cmp_global(const void *a, const void *b) {
    const PdbGlobal *x = a, *y = b;
    if (x->va != y->va) return x->va < y->va ? -1 : 1;
    if (x->mod != y->mod) return x->mod < y->mod ? -1 : 1;
    return strcmp(x->name, y->name);
}

static bool write_globals(Ctx *c) {
    static const char *const COLS[] = {"va",  "rva",     "kind", "name",        "type_hex", "type_name",
                                       "mod", "func_va", "size", "contrib_mod", "decl"};
    Pdb *p = c->p;
    qsort(p->globals.data, p->globals.len, sizeof *p->globals.data, cmp_global);
    TsvWriter w;
    tsv_begin(&w, COLS, COUNTOF(COLS));
    for (size_t i = 0; i < p->globals.len; i++) {
        const PdbGlobal *g = &p->globals.data[i];
        cell_va(&w, g->va);
        cell_rva(&w, c, g->va);
        tsv_str(&w, DATA_KIND_NAMES[g->kind]);
        tsv_str(&w, g->name);
        cell_ti(&w, g->type);
        tsv_str(&w, tpi_name(&p->tpi, g->type));
        tsv_i64(&w, g->mod);
        cell_va(&w, g->func_va);
        u64 size = tpi_size(&p->tpi, g->type);
        if (size) tsv_u64(&w, size);
        else tsv_str(&w, NULL);
        i32 ci = g->va ? contrib_holding(c, g->va) : -1;
        if (ci >= 0) tsv_u64(&w, p->contribs.data[ci].mod);
        else tsv_str(&w, NULL);
        char *decl = tpi_decl(&p->tpi, g->type, g->name);
        tsv_str(&w, decl);
        free(decl);
        tsv_end_row(&w);
    }
    return save(c, T_GLOBALS, &w, p->globals.len);
}

static bool write_contribs(Ctx *c) {
    static const char *const COLS[] = {"va",           "rva",          "section", "offset_hex",
                                       "size",         "characteristics_hex", "mod", "data_crc_hex",
                                       "reloc_crc_hex", "isect_coff"};
    Pdb *p = c->p;
    TsvWriter w;
    tsv_begin(&w, COLS, COUNTOF(COLS));
    for (size_t i = 0; i < p->contribs.len; i++) {
        const PdbContrib *k = &p->contribs.data[i];
        cell_va(&w, k->va);
        cell_rva(&w, c, k->va);
        tsv_u64(&w, k->section);
        cell_hex(&w, "0x%08llX", k->offset);
        tsv_u64(&w, k->size);
        cell_hex(&w, "0x%08llX", k->characteristics);
        tsv_u64(&w, k->mod);
        cell_hex(&w, "0x%08llX", k->data_crc);
        cell_hex(&w, "0x%08llX", k->reloc_crc);
        if (k->has_isect) tsv_u64(&w, k->isect_coff);
        else tsv_str(&w, NULL);
        tsv_end_row(&w);
    }
    return save(c, T_CONTRIBS, &w, p->contribs.len);
}

static const char *proc_name_at(const Ctx *c, u32 va) {
    u64 *k = umap_get(&c->proc_at, va);
    return k ? c->p->procs.data[*k].name : NULL;
}

static bool write_thunks(Ctx *c) {
    static const char *const COLS[] = {"va", "size", "target_va", "kind", "target_name"};
    Pdb *p = c->p;
    TsvWriter w;
    tsv_begin(&w, COLS, COUNTOF(COLS));
    for (size_t i = 0; i < p->thunks.len; i++) {
        const PdbThunk *t = &p->thunks.data[i];
        cell_va(&w, t->va);
        tsv_u64(&w, t->size);
        cell_va(&w, t->target_va);
        tsv_str(&w, t->kind == 0 ? "incremental" : t->kind == 1 ? "branch_island" : "other");
        tsv_str(&w, proc_name_at(c, t->target_va));
        tsv_end_row(&w);
    }
    return save(c, T_THUNKS, &w, p->thunks.len);
}

static const char *udt_word(Tpi *t, u32 ti) {
    TpiUdt u;
    if (!tpi_udt(t, ti, &u)) return NULL;
    switch (u.leaf) {
    case 0x1504: return "class";
    case 0x1505: return "struct";
    case 0x1506: return "union";
    case 0x1507: return "enum";
    default: return "interface";
    }
}

static bool write_locals(Ctx *c) {
    static const char *const COLS[] = {"func_va", "kind",  "offset", "register", "type_hex", "type_name", "name",
                                       "depth",   "length", "decl",  "va",       "value",    "param"};
    Pdb *p = c->p;
    TsvWriter w;
    tsv_begin(&w, COLS, COUNTOF(COLS));
    StrBuf sb = {0};
    u64 rows = 0;
    for (size_t k = 0; k < p->procs.len; k++) {
        const PdbProc *pr = &p->procs.data[k];
        for (u32 i = pr->first_local; i < pr->first_local + pr->nlocals; i++) {
            const PdbLocal *l = &p->locals.data[i];
            bool typed = l->kind != LOC_BLOCK && l->kind != LOC_END && l->kind != LOC_LABEL &&
                         l->kind != LOC_FRAMECOOKIE;
            if (l->kind == LOC_LDATA && !*l->name && !l->type) c->jump_tables++;
            cell_va(&w, pr->va);
            tsv_str(&w, LOC_KIND_NAMES[l->kind]);
            bool has_offset = l->kind == LOC_BPREL || l->kind == LOC_REGREL || l->kind == LOC_BLOCK ||
                              l->kind == LOC_LABEL || l->kind == LOC_FRAMECOOKIE || l->kind == LOC_CALLSITE;
            if (has_offset) tsv_i64(&w, l->offset);
            else tsv_str(&w, NULL);
            tsv_str(&w, l->kind == LOC_REGREL || l->kind == LOC_REGISTER || l->kind == LOC_FRAMECOOKIE
                            ? cv_reg_name(l->reg)
                            : NULL);
            if (typed) cell_ti(&w, l->type), tsv_str(&w, tpi_name(&p->tpi, l->type));
            else tsv_str(&w, NULL), tsv_str(&w, NULL);
            tsv_str(&w, l->name);
            tsv_u64(&w, l->depth);
            if (l->kind == LOC_BLOCK) tsv_u64(&w, l->length);
            else tsv_str(&w, NULL);
            sb_clear(&sb);
            switch (l->kind) {
            case LOC_BLOCK: sb_puts(&sb, "{"); break;
            case LOC_END: sb_puts(&sb, "}"); break;
            case LOC_FRAMECOOKIE: break;
            case LOC_CALLSITE: break;
            case LOC_LABEL: sb_printf(&sb, "%s:", l->name); break;
            case LOC_UDT: {
                const char *word = udt_word(&p->tpi, l->type);
                if (word && strcmp(tpi_name(&p->tpi, l->type), l->name) == 0) {
                    sb_printf(&sb, "%s %s", word, l->name);
                    break;
                }
                char *d = tpi_decl(&p->tpi, l->type, l->name);
                sb_printf(&sb, "typedef %s", d);
                free(d);
                break;
            }
            default: {
                char *d = tpi_decl(&p->tpi, l->type, l->name);
                if (l->kind == LOC_LDATA) sb_puts(&sb, "static ");
                if (l->kind == LOC_REGISTER) sb_puts(&sb, "register ");
                sb_puts(&sb, d);
                free(d);
                if (l->kind == LOC_CONSTANT) {
                    sb_puts(&sb, " = ");
                    cvnum_print(&sb, &l->value);
                }
                break;
            }
            }
            tsv_str(&w, sb_cstr(&sb));
            if (l->kind == LOC_BLOCK || l->kind == LOC_LABEL || l->kind == LOC_LDATA || l->kind == LOC_CALLSITE)
                cell_va(&w, l->va);
            else
                tsv_str(&w, NULL);
            if (l->kind == LOC_FRAMECOOKIE) {
                static const char *const COOKIES[] = {"copy", "xor_sp", "xor_bp", "xor_r13"};
                if (l->cookie < 4) tsv_str(&w, COOKIES[l->cookie]);
                else tsv_u64(&w, l->cookie);
            } else if (l->kind == LOC_CONSTANT) {
                sb_clear(&sb);
                cvnum_print(&sb, &l->value);
                tsv_str(&w, sb_cstr(&sb));
            } else {
                tsv_str(&w, NULL);
            }
            if (c->param[i] != 2) tsv_u64(&w, c->param[i]);
            else tsv_str(&w, NULL);
            tsv_end_row(&w);
            rows++;
        }
    }
    sb_free(&sb);
    return save(c, T_LOCALS, &w, rows);
}

static bool write_lines(Ctx *c) {
    static const char *const COLS[] = {"func_va", "offset", "line", "is_statement", "file", "mod", "va"};
    Pdb *p = c->p;
    TsvWriter w;
    tsv_begin(&w, COLS, COUNTOF(COLS));
    for (size_t i = 0; i < p->lines.len; i++) {
        const PdbLine *l = &p->lines.data[i];
        i32 k = c->line_proc[i];
        if (k >= 0) {
            tsv_hex32(&w, p->procs.data[k].va);
            tsv_u64(&w, l->va - p->procs.data[k].va);
        } else {
            tsv_str(&w, NULL), tsv_str(&w, NULL);
        }
        tsv_u64(&w, l->line);
        tsv_u64(&w, l->stmt);
        tsv_str(&w, l->file);
        tsv_u64(&w, l->mod);
        tsv_hex32(&w, l->va);
        tsv_end_row(&w);
    }
    return save(c, T_LINES, &w, p->lines.len);
}

static bool write_types(Ctx *c) {
    static const char *const COLS[] = {"ti_hex", "kind",   "name",   "size",         "fwdref",
                                       "unique", "fields_hex", "detail", "complete_hex", "property_hex", "ndefs"};
    Tpi *t = &c->p->tpi;
    /* complete definitions per unique name (or name): an incremental link keeps every version a header had */
    StrMap defs = {0};
    for (u32 ti = t->ti_min; ti < t->ti_max; ti++) {
        TpiUdt u;
        if (tpi_udt(t, ti, &u) && !(u.prop & 0x80)) {
            bool inserted;
            (*smap_put(&defs, *u.unique ? u.unique : u.name, &inserted))++;
        }
    }
    TsvWriter w;
    tsv_begin(&w, COLS, COUNTOF(COLS));
    StrBuf sb = {0};
    for (u32 ti = t->ti_min; ti < t->ti_max; ti++) {
        const TpiRec *rec = tpi_rec(t, ti);
        const char *kind = cv_leaf_name(rec->leaf);
        TpiUdt u;
        bool udt = tpi_udt(t, ti, &u);
        bool fwd = udt && (u.prop & 0x80);
        if (udt && !fwd) {
            if (u.leaf == 0x1507) c->complete_enums++;
            else c->complete_udts++;
        }
        cell_ti(&w, ti);
        if (kind) tsv_str(&w, kind);
        else tsv_fmt(&w, "leaf_0x%04X", rec->leaf);
        bool unnamed = rec->leaf == 0x1203 || rec->leaf == 0x1201 || rec->leaf == 0x1206 || rec->leaf == 0x000A;
        tsv_str(&w, unnamed ? NULL : udt ? text_utf8(&t->arena, u.name) : tpi_name(t, ti));
        u64 size = unnamed ? 0 : tpi_size(t, ti);
        if (size || (udt && !fwd)) tsv_u64(&w, size);
        else tsv_str(&w, NULL);
        if (udt) tsv_u64(&w, fwd);
        else tsv_str(&w, NULL);
        tsv_str(&w, udt ? text_utf8(&t->arena, u.unique) : NULL);
        if (udt && u.fields) cell_ti(&w, u.fields);
        else tsv_str(&w, NULL);
        sb_clear(&sb);
        tpi_detail(t, ti, &sb);
        tsv_str(&w, sb_cstr(&sb));
        u32 complete = fwd ? tpi_complete(t, ti) : ti;
        if (fwd && complete != ti) cell_ti(&w, complete);
        else tsv_str(&w, NULL);
        if (udt) cell_hex(&w, "0x%04llX", u.prop);
        else tsv_str(&w, NULL);
        u64 *nd = udt ? smap_get(&defs, *u.unique ? u.unique : u.name) : NULL;
        if (udt) tsv_u64(&w, nd ? *nd : 0);
        else tsv_str(&w, NULL);
        if (udt && !fwd && nd && *nd > 1) c->multi_defs++;
        tsv_end_row(&w);
    }
    smap_free(&defs);
    sb_free(&sb);
    return save(c, T_TYPES, &w, t->nrecs);
}

typedef struct {
    Ctx *c;
    TsvWriter *w;
    u32 owner;
    const char *owner_name;
    const char *short_name; /* the owner's name after the last "::" (constructors and destructors) */
    u64 rows;
    TpiMethodVec methods;
    StrBuf sb;
} MemberCtx;

/* "virtual void Update(float) const = 0" */
static void method_decl(MemberCtx *mc, u32 type, const char *name, u16 attr, StrBuf *out) {
    Tpi *t = &mc->c->p->tpi;
    u32 mprop = attr >> 2 & 7;
    TpiProc tp;
    bool typed = tpi_proc(t, type, &tp);
    if (mprop == 2 || (typed && tp.member && !tp.this_ti)) sb_puts(out, "static ");
    else if (mprop == 1 || mprop == 4 || mprop == 5 || mprop == 6) sb_puts(out, "virtual ");
    else if (mprop == 3) sb_puts(out, "friend ");
    if (!typed) {
        sb_printf(out, "%s <type 0x%04X>", name, type);
        return;
    }
    StrBuf d = {0};
    const char *cc = cv_callconv(tp.cc);
    bool default_cc = tp.cc == (tp.this_ti ? 0x0B : 0x00);
    if (!default_cc) sb_printf(&d, "%s ", cc ? cc : "<callconv>");
    sb_puts(&d, name);
    U32Vec args = {0};
    sb_putc(&d, '(');
    if (tpi_args(t, tp.args, &args))
        for (size_t i = 0; i < args.len; i++) {
            if (i) sb_puts(&d, ", ");
            sb_puts(&d, args.data[i] ? tpi_name(t, args.data[i]) : "...");
        }
    vec_free(&args);
    sb_putc(&d, ')');
    if (tpi_this_const(t, &tp)) sb_puts(&d, " const");
    /* a constructor or destructor: the class's name, with or without its template arguments */
    const char *bare = name[0] == '~' ? name + 1 : name;
    size_t nb = strcspn(bare, "<"), ns = strcspn(mc->short_name, "<");
    bool structor = nb == ns && strncmp(bare, mc->short_name, nb) == 0;
    if (structor && tp.ret == 0x0003) {
        sb_puts(out, sb_cstr(&d));
    } else {
        char *full = tpi_decl(t, tp.ret, sb_cstr(&d));
        sb_puts(out, full);
        free(full);
    }
    sb_free(&d);
    if (mprop == 5 || mprop == 6) sb_puts(out, " = 0");
}

static void member_row(MemberCtx *mc, const char *kind, const CvNum *offset, u32 type, bool has_type,
                       const char *name, u16 attr, bool has_attr, const u32 *vtoff, const char *decl) {
    Tpi *t = &mc->c->p->tpi;
    TsvWriter *w = mc->w;
    cell_ti(w, mc->owner);
    tsv_str(w, mc->owner_name);
    tsv_str(w, kind);
    if (offset) {
        StrBuf sb = {0};
        cvnum_print(&sb, offset);
        tsv_str(w, sb_cstr(&sb));
        sb_free(&sb);
    } else {
        tsv_str(w, NULL);
    }
    if (has_type) cell_ti(w, type), tsv_str(w, tpi_name(t, type));
    else tsv_str(w, NULL), tsv_str(w, NULL);
    tsv_str(w, name);
    if (has_attr) {
        StrBuf sb = {0};
        cv_attr_text(&sb, attr);
        tsv_str(w, sb_cstr(&sb));
        sb_free(&sb);
    } else {
        tsv_str(w, NULL);
    }
    if (vtoff) tsv_u64(w, *vtoff);
    else tsv_str(w, NULL);
    tsv_str(w, decl);
    /* bit fields */
    const TpiRec *rec = has_type ? tpi_rec(t, type) : NULL;
    if (rec && rec->leaf == 0x1205) {
        Rd r = tpi_body(t, rec);
        rd_u32(&r);
        u8 len = rd_u8(&r), pos = rd_u8(&r);
        tsv_u64(w, pos);
        tsv_u64(w, len);
    } else {
        tsv_str(w, NULL), tsv_str(w, NULL);
    }
    tsv_end_row(w);
    mc->rows++;
}

static bool member_fn(void *ctx, const TpiField *f) {
    MemberCtx *mc = ctx;
    Tpi *t = &mc->c->p->tpi;
    StrBuf *sb = &mc->sb;
    sb_clear(sb);
    static const char *const ACCESS[] = {"", "private ", "protected ", "public "};
    switch (f->leaf) {
    case 0x1400: /* LF_BCLASS */
        sb_printf(sb, "%s%s", ACCESS[f->attr & 3], tpi_name(t, f->type));
        member_row(mc, "base", &f->offset, f->type, true, tpi_name(t, f->type), f->attr, true, NULL, sb_cstr(sb));
        break;
    case 0x1401: /* LF_VBCLASS */
    case 0x1402: { /* LF_IVBCLASS */
        u32 index = (u32)cvnum_u64(&f->vbind);
        sb_printf(sb, "virtual %s%s", ACCESS[f->attr & 3], tpi_name(t, f->type));
        member_row(mc, f->leaf == 0x1401 ? "vbase" : "ivbase", &f->offset, f->type, true, tpi_name(t, f->type),
                   f->attr, true, &index, sb_cstr(sb));
        break;
    }
    case 0x1409: /* LF_VFUNCTAB */
    case 0x140C: { /* LF_VFUNCOFF */
        CvNum zero = {0};
        zero.integer = true;
        member_row(mc, "vfptr", f->leaf == 0x140C ? &f->offset : &zero, f->type, true, "", 0, false, NULL, "vfptr");
        break;
    }
    case 0x150D: { /* LF_MEMBER */
        char *d = tpi_decl(t, f->type, f->name);
        member_row(mc, "member", &f->offset, f->type, true, f->name, f->attr, true, NULL, d);
        free(d);
        break;
    }
    case 0x150E: { /* LF_STMEMBER */
        char *d = tpi_decl(t, f->type, f->name);
        sb_printf(sb, "static %s", d);
        free(d);
        member_row(mc, "static", NULL, f->type, true, f->name, f->attr, true, NULL, sb_cstr(sb));
        break;
    }
    case 0x150F: { /* LF_METHOD */
        if (!tpi_methods(t, f->type, &mc->methods)) return false;
        for (size_t i = 0; i < mc->methods.len; i++) {
            const TpiMethod *m = &mc->methods.data[i];
            sb_clear(sb);
            method_decl(mc, m->type, f->name, m->attr, sb);
            member_row(mc, "method", NULL, m->type, true, f->name, m->attr, true, m->has_vtoff ? &m->vtoff : NULL,
                       sb_cstr(sb));
        }
        break;
    }
    case 0x1511: /* LF_ONEMETHOD */
        method_decl(mc, f->type, f->name, f->attr, sb);
        member_row(mc, "onemethod", NULL, f->type, true, f->name, f->attr, true, f->has_vtoff ? &f->vtoff : NULL,
                   sb_cstr(sb));
        break;
    case 0x1510:   /* LF_NESTTYPE */
    case 0x1512: { /* LF_NESTTYPEEX */
        const char *word = udt_word(t, f->type);
        const char *tn = tpi_name(t, f->type);
        size_t on = strlen(mc->owner_name);
        bool own = word && strncmp(tn, mc->owner_name, on) == 0 && strncmp(tn + on, "::", 2) == 0 &&
                   strcmp(tn + on + 2, f->name) == 0;
        if (own) {
            sb_printf(sb, "%s %s", word, f->name);
        } else {
            char *d = tpi_decl(t, f->type, f->name);
            sb_printf(sb, "typedef %s", d);
            free(d);
        }
        member_row(mc, "nested", NULL, f->type, true, f->name, f->attr, f->leaf == 0x1512, NULL, sb_cstr(sb));
        break;
    }
    case 0x1502: /* LF_ENUMERATE */
        sb_printf(sb, "%s = ", f->name);
        cvnum_print(sb, &f->offset);
        member_row(mc, "enumerate", &f->offset, 0, false, f->name, f->attr, true, NULL, sb_cstr(sb));
        break;
    case 0x140A: /* LF_FRIENDCLS */
        sb_printf(sb, "friend %s", tpi_name(t, f->type));
        member_row(mc, "friend", NULL, f->type, true, tpi_name(t, f->type), 0, false, NULL, sb_cstr(sb));
        break;
    case 0x150C: /* LF_FRIENDFCN */
        sb_printf(sb, "friend %s", f->name);
        member_row(mc, "friend", NULL, f->type, true, f->name, 0, false, NULL, sb_cstr(sb));
        break;
    default: /* LF_MEMBERMODIFY */
        member_row(mc, "membermodify", NULL, f->type, true, f->name, f->attr, true, NULL, f->name);
        break;
    }
    return true;
}

static bool write_members(Ctx *c) {
    static const char *const COLS[] = {"owner_ti_hex", "owner", "kind", "offset", "type_hex", "type_name", "name",
                                       "attr",         "vtoff", "decl", "bitpos", "bitlen"};
    Tpi *t = &c->p->tpi;
    TsvWriter w;
    tsv_begin(&w, COLS, COUNTOF(COLS));
    MemberCtx mc;
    memset(&mc, 0, sizeof mc);
    mc.c = c;
    mc.w = &w;
    for (u32 ti = t->ti_min; ti < t->ti_max; ti++) {
        TpiUdt u;
        if (!tpi_udt(t, ti, &u) || (u.prop & 0x80) || !u.fields) continue;
        mc.owner = ti;
        mc.owner_name = text_utf8(&t->arena, u.name);
        const char *s = mc.owner_name, *last = s;
        /* the last component, skipping "::" inside template arguments */
        int angle = 0;
        for (const char *q = s; *q; q++) {
            if (*q == '<') angle++;
            else if (*q == '>') angle--;
            else if (!angle && q[0] == ':' && q[1] == ':') last = q + 2;
        }
        mc.short_name = last;
        if (!tpi_fields(t, u.fields, member_fn, &mc)) {
            err_prefix("type 0x%X (%s)", ti, u.name);
            tsv_writer_free(&w);
            return false;
        }
    }
    vec_free(&mc.methods);
    sb_free(&mc.sb);
    return save(c, T_MEMBERS, &w, mc.rows);
}

/* the image section holding va is code */
static bool is_code(const Ctx *c, u32 va) {
    if (va < c->pe->image_base) return false;
    const PeSection *s = pe_section_at(c->pe, va - c->pe->image_base);
    return s && (s->characteristics & (0x20 | 0x20000000));
}

static bool write_vtables(Ctx *c) {
    static const char *const COLS[] = {"va",        "name",        "class",    "slot",     "slot_va",
                                       "target_va", "target_name", "thunk_va", "for_class"};
    Pdb *p = c->p;
    TsvWriter w;
    tsv_begin(&w, COLS, COUNTOF(COLS));
    u64 rows = 0;
    for (size_t i = 0; i < p->publics.len; i++) {
        const PdbPublic *pub = &p->publics.data[c->pub_order[i]];
        if (strncmp(pub->name, "??_7", 4) != 0 || !pub->va) continue;
        c->nvtables++;
        /* the class, and the base of a secondary vtable: "const Foo::`vftable'{for `Bar'}" */
        const char *und = c->undecorated[c->pub_order[i]];
        char cls[2048] = "", base[2048] = "";
        const char *s = str_prefix(und, "const ") ? und + 6 : und;
        const char *v = strstr(s, "::`vftable'");
        if (v && (size_t)(v - s) < sizeof cls) {
            memcpy(cls, s, (size_t)(v - s));
            cls[v - s] = 0;
            const char *f = strstr(v, "{for `");
            const char *e = f ? strstr(f, "'}") : NULL;
            if (e && (size_t)(e - f - 6) < sizeof base) {
                memcpy(base, f + 6, (size_t)(e - f - 6));
                base[e - f - 6] = 0;
            }
        }
        /* the slots run to the next public */
        u32 end = 0xFFFFFFFFu;
        for (size_t j = i + 1; j < p->publics.len; j++)
            if (p->publics.data[c->pub_order[j]].va > pub->va) {
                end = p->publics.data[c->pub_order[j]].va;
                break;
            }
        for (u32 slot = 0; slot < 4096; slot++) {
            u32 slot_va = pub->va + 4 * slot, value;
            if (slot_va >= end || end - slot_va < 4 || !pe_read_u32(c->pe, slot_va, &value) || !is_code(c, value))
                break;
            u32 target = value, thunk = 0;
            u64 *ti = umap_get(&c->thunk_at, value);
            if (ti) {
                thunk = value;
                target = p->thunks.data[*ti].target_va;
            } else if (!umap_get(&c->proc_at, value)) {
                const u8 *code = pe_va_ptr(c->pe, value, 5);
                if (code && code[0] == 0xE9) {
                    thunk = value;
                    target = value + 5 + (u32)(code[1] | code[2] << 8 | code[3] << 16 | (u32)code[4] << 24);
                }
            }
            const char *tn = proc_name_at(c, target);
            tsv_hex32(&w, pub->va);
            tsv_str(&w, pub->name);
            tsv_str(&w, cls);
            tsv_u64(&w, slot);
            tsv_hex32(&w, slot_va);
            tsv_hex32(&w, target);
            tsv_str(&w, tn);
            cell_va(&w, thunk);
            tsv_str(&w, base);
            tsv_end_row(&w);
            rows++;
        }
    }
    c->nvslots = rows;
    return save(c, T_VTABLES, &w, rows);
}

static const char *chk_kind_name(u8 kind) {
    static const char *const NAMES[] = {"none", "md5", "sha1", "sha256"};
    return kind < COUNTOF(NAMES) ? NAMES[kind] : NULL;
}

/* The key of a module's file in a map: the module, then the name in lower case (the compiler's paths differ in case
 * between the file info substream and the line records). */
static void file_key(char *buf, size_t n, u32 mod, const char *name) {
    snprintf(buf, n, "%u|%s", mod, name);
    str_lower(buf);
}

/* One row per file of each module, in the file info substream's order, with the checksum its DEBUG_S_FILECHKSMS gives
 * and the number of its C13 line entries. The checksum entries naming a file the substream lacks are counted only. */
static bool write_files(Ctx *c) {
    static const char *const COLS[] = {"mod", "object", "index", "file", "checksum_kind", "checksum_hex", "lines"};
    Pdb *p = c->p;
    StrMap nlines = {0};
    char key[2048];
    for (size_t i = 0; i < p->lines.len; i++) {
        file_key(key, sizeof key, p->lines.data[i].mod, p->lines.data[i].file);
        (*smap_put(&nlines, key, NULL))++;
    }
    TsvWriter w;
    tsv_begin(&w, COLS, COUNTOF(COLS));
    size_t fi = 0, ci = 0, rows = 0;
    for (u32 m = 0; m < p->modules.len; m++) {
        size_t f0 = fi, c0 = ci;
        while (fi < p->files.len && p->files.data[fi].mod == m) fi++;
        while (ci < p->chks.len && p->chks.data[ci].mod == m) ci++;
        StrMap chk_of = {0}, in_list = {0};
        for (size_t k = c0; k < ci; k++) {
            file_key(key, sizeof key, m, p->chks.data[k].name);
            bool fresh;
            u64 *slot = smap_put(&chk_of, key, &fresh);
            if (fresh) *slot = k + 1;
        }
        bool same = fi - f0 == ci - c0;
        for (size_t k = f0; k < fi; k++) {
            const PdbFile *f = &p->files.data[k];
            file_key(key, sizeof key, m, f->name);
            smap_set(&in_list, key, 1);
            const u64 *hit = smap_get(&chk_of, key);
            const PdbChk *chk = hit ? &p->chks.data[*hit - 1] : NULL;
            if (same) {
                char key2[2048];
                file_key(key2, sizeof key2, m, p->chks.data[c0 + (k - f0)].name);
                same = !strcmp(key, key2);
            }
            tsv_u64(&w, m);
            tsv_str(&w, p->modules.data[m].object);
            tsv_u64(&w, k - f0);
            tsv_str(&w, f->name);
            if (chk) {
                const char *kn = chk_kind_name(chk->kind);
                if (kn) tsv_str(&w, kn);
                else tsv_u64(&w, chk->kind);
                char hex[2 * 255 + 1];
                hex_encode(chk->sum, chk->size, hex);
                tsv_str(&w, hex);
                c->files_checksummed++;
                c->files_case_differs += strcmp(f->name, chk->name) != 0;
            } else {
                tsv_str(&w, NULL), tsv_str(&w, NULL);
            }
            const u64 *n = smap_get(&nlines, key);
            tsv_u64(&w, n ? *n : 0);
            tsv_end_row(&w);
            rows++;
        }
        u64 extra = 0;
        for (size_t k = c0; k < ci; k++) {
            file_key(key, sizeof key, m, p->chks.data[k].name);
            extra += !smap_get(&in_list, key);
        }
        c->files_chk_extra += extra;
        c->files_chk_extra_mods += extra != 0;
        c->files_modules_differ += !same;
        smap_free(&chk_of);
        smap_free(&in_list);
    }
    smap_free(&nlines);
    return save(c, T_FILES, &w, rows);
}

static bool write_xrefs(Ctx *c) {
    TsvWriter w;
    if (!xref_build(c->p, c->pe, &w, &c->xrefs)) return false;
    return save(c, T_XREFS, &w, c->xrefs.rows);
}

/* ---- driver ----------------------------------------------------------------------------------------------------- */

bool pdbx_tables_fresh(const char *out_dir, const char *const *inputs, size_t ninputs) {
    u64 newest = 0;
    for (size_t i = 0; i < ninputs; i++) {
        u64 m;
        if (!fs_mtime(inputs[i], &m)) return false;
        if (m > newest) newest = m;
    }
    for (int i = 0; PDBX_TABLES[i]; i++) {
        char *path = xprintf("%s\\%s.tsv", out_dir, PDBX_TABLES[i]);
        u64 m;
        bool ok = fs_mtime(path, &m) && m > newest;
        free(path);
        if (!ok) return false;
    }
    return true;
}

static void print_unread(FILE *out, const char *what, const U32Map *m) {
    if (!m->len) return;
    fprintf(out, "  %s:", what);
    for (size_t i = 0; i < m->cap; i++)
        if (m->slots[i].used) {
            const char *n = cv_sym_name((u16)m->slots[i].key);
            if (n) fprintf(out, " %s x%llu", n, (unsigned long long)m->slots[i].value);
            else fprintf(out, " 0x%04X x%llu", m->slots[i].key, (unsigned long long)m->slots[i].value);
        }
    fprintf(out, "\n");
}

static void report(FILE *out, const Ctx *c, u64 ms) {
    const Pdb *p = c->p;
    u64 gproc = 0, lproc = 0, thunk = 0, env = 0, bprel = 0, regrel = 0;
    for (size_t i = 0; i < p->procs.len; i++) {
        u8 k = p->procs.data[i].kind;
        gproc += k == PROC_GPROC, lproc += k == PROC_LPROC, thunk += k == PROC_THUNK;
    }
    for (size_t i = 0; i < p->modules.len; i++) env += p->modules.data[i].has_env;
    for (size_t i = 0; i < p->locals.len; i++)
        bprel += p->locals.data[i].kind == LOC_BPREL, regrel += p->locals.data[i].kind == LOC_REGREL;
    StrMap files = {0};
    for (size_t i = 0; i < p->lines.len; i++) smap_set(&files, p->lines.data[i].file, 1);
    fprintf(out, "modules    %8llu  (%llu with S_ENVBLOCK)\n", (unsigned long long)c->rows[T_MODULES],
           (unsigned long long)env);
    fprintf(out,
            "functions  %8llu  (S_GPROC32 %llu, S_LPROC32 %llu, S_THUNK32 %llu; %llu with a contribution of another "
            "size; all parameters named in %llu of the %llu with frame records and parameters)\n",
            (unsigned long long)c->rows[T_FUNCTIONS], (unsigned long long)gproc, (unsigned long long)lproc,
            (unsigned long long)thunk, (unsigned long long)c->size_differs, (unsigned long long)c->nparam_procs,
            (unsigned long long)c->nparams);
    fprintf(out, "publics    %8llu  (S_PUB32 records in the symbol record stream: %llu)\n",
            (unsigned long long)c->rows[T_PUBLICS], (unsigned long long)p->symrec_pub32);
    fprintf(out, "globals    %8llu\n", (unsigned long long)c->rows[T_GLOBALS]);
    fprintf(out, "contribs   %8llu  (version 0x%08X)\n", (unsigned long long)c->rows[T_CONTRIBS], p->contrib_version);
    fprintf(out, "thunks     %8llu  (S_TRAMPOLINE)\n", (unsigned long long)c->rows[T_THUNKS]);
    fprintf(out,
            "locals     %8llu  (S_BPREL32 %llu, S_REGREL32 %llu; %llu unnamed untyped S_LDATA32: data inside "
            "procedures)\n",
            (unsigned long long)c->rows[T_LOCALS], (unsigned long long)bprel, (unsigned long long)regrel,
            (unsigned long long)c->jump_tables);
    fprintf(out,
            "lines      %8llu  (%zu files, %zu in the file checksum tables; %llu outside any procedure, %llu at an "
            "address another module also gives)\n",
            (unsigned long long)c->rows[T_LINES], files.len, p->chk_files.len, (unsigned long long)c->orphan_lines,
            (unsigned long long)c->dup_lines);
    fprintf(out, "types      %8llu  (%llu complete class/struct/union, %llu complete enums; %u bad references)\n",
           (unsigned long long)c->rows[T_TYPES], (unsigned long long)c->complete_udts,
           (unsigned long long)c->complete_enums, p->tpi.nbad);
    fprintf(out, "           %8s  (%llu complete definitions share their name with another one)\n", "",
            (unsigned long long)c->multi_defs);
    fprintf(out, "members    %8llu\n", (unsigned long long)c->rows[T_MEMBERS]);
    fprintf(out, "vtables    %8llu  (%llu vtables)\n", (unsigned long long)c->rows[T_VTABLES],
           (unsigned long long)c->nvtables);
    fprintf(out, "sections   %8llu\n", (unsigned long long)c->rows[T_SECTIONS]);
    fprintf(out,
            "files      %8llu  (%llu with a checksum; %llu modules whose checksum list differs from the file list in "
            "names or order, %llu checksum entries in %llu modules name a file the file list lacks; %llu names differ "
            "in case)\n",
            (unsigned long long)c->rows[T_FILES], (unsigned long long)c->files_checksummed,
            (unsigned long long)c->files_modules_differ, (unsigned long long)c->files_chk_extra,
            (unsigned long long)c->files_chk_extra_mods, (unsigned long long)c->files_case_differs);
    fprintf(out,
            "xrefs      %8llu  (%llu calls, %llu jumps, %llu addresses in code, %llu in data; %llu procedures whose "
            "code stops decoding early, %llu without file-backed code)\n",
            (unsigned long long)c->rows[T_XREFS], (unsigned long long)c->xrefs.nrefs[0],
            (unsigned long long)c->xrefs.nrefs[1], (unsigned long long)c->xrefs.nrefs[2],
            (unsigned long long)c->xrefs.nrefs[3], (unsigned long long)c->xrefs.undecoded,
            (unsigned long long)c->xrefs.unreadable);
    print_unread(out, "records not read inside procedures", &p->unread_in_proc);
    print_unread(out, "records not read at module scope", &p->unread_at_module);
    fprintf(out, "%.1f s\n", (double)ms / 1000.0);
    smap_free(&files);
}

bool pdbx_extract(const char *pdb_path, const char *exe_path, const char *out_dir, FILE *show) {
    u64 t0 = GetTickCount64();
    Pe pe;
    if (!pe_load(&pe, exe_path)) return false;
    Pdb *p = xcalloc(1, sizeof *p);
    Ctx c;
    memset(&c, 0, sizeof c);
    bool ok = pdb_load(p, pdb_path, pe.image_base) && fs_mkdirs(out_dir);
    if (ok) {
        c.p = p;
        c.pe = &pe;
        c.dir = out_dir;
        build_indexes(&c);
        ok = write_sections(&c) && write_modules(&c) && write_functions(&c) && write_publics(&c) &&
             write_globals(&c) && write_contribs(&c) && write_thunks(&c) && write_locals(&c) && write_lines(&c) &&
             write_types(&c) && write_members(&c) && write_vtables(&c) && write_files(&c) &&
             write_xrefs(&c);
    }
    if (ok && show) report(show, &c, GetTickCount64() - t0);
    free(c.pi);
    free(c.line_proc);
    free(c.undecorated);
    free(c.pub_order);
    free(c.contrib_order);
    free(c.param);
    umap_free(&c.contrib_at);
    umap_free(&c.thunk_at);
    umap_free(&c.proc_at);
    pdb_free(p);
    free(p);
    pe_free(&pe);
    return ok;
}
