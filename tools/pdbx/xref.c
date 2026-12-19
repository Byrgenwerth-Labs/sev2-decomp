/* xref: who refers to a procedure or a global. xref_build writes xrefs.tsv at extraction (docs/pdb-tables.md); cmd_xref
 * reads it back. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <capstone/capstone.h>

#include "pdbx.h"
#include "sev2/pe.h"

/* ---- building the table ----------------------------------------------------------------------------------------- */

enum { X_CALL, X_JMP, X_ADDR, X_DATA, X_KINDS };
static const char *const XKIND[X_KINDS] = {"call", "jmp", "addr", "data"};

typedef struct {
    u32 target, off, via, va, func, holder, hoff;
    u8 kind;
} XRow;

/* a procedure's code: [va, end), end before the data the compiler put after it (the first nameless S_LDATA32) */
typedef struct {
    u32 va, end, size;
} Code;

/* a data symbol that can be a target or a holder: [va, va + ext) */
typedef struct {
    u32 va, ext;
    bool pub;
} Sym;

typedef struct {
    Pdb *p;
    const Pe *pe;
    Code *code;
    size_t ncode;
    U32Map thunk_at;
    Sym *syms;
    size_t nsyms;
    VEC(XRow) rows;
    XrefStats *st;
} Build;

static const Code *find_code(const Build *b, u32 x) {
    size_t lo = 0, hi = b->ncode;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (b->code[mid].va <= x) lo = mid + 1;
        else hi = mid;
    }
    if (!lo) return NULL;
    const Code *c = &b->code[lo - 1];
    return x - c->va < c->size ? c : NULL;
}

static const Sym *find_sym(const Build *b, u32 x) {
    size_t lo = 0, hi = b->nsyms;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (b->syms[mid].va <= x) lo = mid + 1;
        else hi = mid;
    }
    if (!lo) return NULL;
    const Sym *s = &b->syms[lo - 1];
    return x - s->va < s->ext ? s : NULL;
}

/* x is a procedure's entry or the ILT thunk of one */
static bool resolve_proc(const Build *b, u32 x, u32 *target, u32 *via) {
    u64 *t = umap_get(&b->thunk_at, x);
    if (t) {
        *via = x;
        *target = b->p->thunks.data[*t].target_va;
        return true;
    }
    const Code *c = find_code(b, x);
    if (c && c->va == x) {
        *via = 0;
        *target = x;
        return true;
    }
    return false;
}

static int cmp_sym(const void *a, const void *b) {
    const Sym *x = a, *y = b;
    if (x->va != y->va) return x->va < y->va ? -1 : 1;
    return (int)x->pub - (int)y->pub; /* a global before a public at one address */
}

static int cmp_code(const void *a, const void *b) {
    const Code *x = a, *y = b;
    return x->va < y->va ? -1 : x->va > y->va;
}

static int cmp_xrow(const void *a, const void *b) {
    const XRow *x = a, *y = b;
    if (x->target != y->target) return x->target < y->target ? -1 : 1;
    if (x->va != y->va) return x->va < y->va ? -1 : 1;
    return (int)x->kind - (int)y->kind;
}

/* publics that name no one's global: the compiler's literals and constants */
static bool literal_public(const char *n) {
    return str_prefix(n, "??_C@") || str_prefix(n, "__real@") || str_prefix(n, "__xmm@") || str_prefix(n, "??_R");
}

static bool is_code_va(const Pe *pe, u32 va) {
    if (va < pe->image_base) return false;
    const PeSection *s = pe_section_at(pe, va - pe->image_base);
    return s && (s->characteristics & (PE_SCN_CODE | 0x20000000));
}

static void build_syms(Build *b) {
    Pdb *p = b->p;
    VEC(Sym) v = {0};
    for (size_t i = 0; i < p->globals.len; i++) {
        const PdbGlobal *g = &p->globals.data[i];
        if (!*g->name || g->va < b->pe->image_base || g->kind == DATA_GTHREAD || g->kind == DATA_LTHREAD) continue;
        u64 size = tpi_size(&p->tpi, g->type);
        Sym s = {g->va, size ? (u32)size : 1, false};
        vec_push(&v, s);
    }
    for (size_t i = 0; i < p->publics.len; i++) {
        const PdbPublic *pu = &p->publics.data[i];
        if (!pu->va || is_code_va(b->pe, pu->va) || literal_public(pu->name)) continue;
        Sym s = {pu->va, 1, true};
        if (str_prefix(pu->name, "??_7")) s.ext = 0; /* a vtable: up to the next symbol, below */
        vec_push(&v, s);
    }
    qsort(v.data, v.len, sizeof *v.data, cmp_sym);
    /* one symbol per address (the global, else the first public); a vtable's extent is the gap to the next one */
    size_t n = 0;
    for (size_t i = 0; i < v.len; i++) {
        if (n && v.data[n - 1].va == v.data[i].va) {
            if (!v.data[n - 1].ext) v.data[n - 1].ext = v.data[i].ext;
            continue;
        }
        v.data[n++] = v.data[i];
    }
    for (size_t i = 0; i < n; i++)
        if (!v.data[i].ext) {
            u32 gap = i + 1 < n ? v.data[i + 1].va - v.data[i].va : 4;
            v.data[i].ext = gap < 4096 ? gap : 4096;
        }
    b->syms = v.data;
    b->nsyms = n;
}

static void build_code(Build *b) {
    Pdb *p = b->p;
    Code *c = xcalloc(p->procs.len + 1, sizeof *c);
    size_t n = 0;
    for (size_t i = 0; i < p->procs.len; i++) {
        const PdbProc *pr = &p->procs.data[i];
        if (!pr->va || !pr->size) continue;
        if (n && c[n - 1].va == pr->va) continue; /* a thunk at the address of a procedure */
        u32 end = pr->va + pr->size;
        for (u32 k = 0; k < pr->nlocals; k++) {
            const PdbLocal *l = &p->locals.data[pr->first_local + k];
            if (l->kind == LOC_LDATA && !*l->name && l->va > pr->va && l->va < end) end = l->va;
        }
        Code x = {pr->va, end, pr->size};
        c[n++] = x;
    }
    qsort(c, n, sizeof *c, cmp_code);
    b->code = c;
    b->ncode = n;
}

static void add_row(Build *b, u8 kind, u32 target, u32 off, u32 via, u32 va, u32 func, u32 holder, u32 hoff) {
    XRow r = {target, off, via, va, func, holder, hoff, kind};
    vec_push(&b->rows, r);
    b->st->nrefs[kind]++;
}

static void scan_code(Build *b, csh h, cs_insn *in) {
    for (size_t i = 0; i < b->ncode; i++) {
        const Code *c = &b->code[i];
        u32 len = c->end - c->va;
        const u8 *bytes = pe_va_ptr(b->pe, c->va, len);
        if (!bytes) {
            b->st->unreadable++;
            continue;
        }
        const u8 *cp = bytes;
        size_t sz = len;
        u64 addr = c->va;
        while (sz && cs_disasm_iter(h, &cp, &sz, &addr, in)) {
            if (in->size != 5 || (in->bytes[0] != 0xE8 && in->bytes[0] != 0xE9)) continue;
            u32 rel = (u32)in->bytes[1] | (u32)in->bytes[2] << 8 | (u32)in->bytes[3] << 16 | (u32)in->bytes[4] << 24;
            u32 x = (u32)in->address + 5 + rel, target, via;
            if (!resolve_proc(b, x, &target, &via)) continue;
            bool call = in->bytes[0] == 0xE8;
            if (!call && target == c->va) continue; /* a jump inside the procedure */
            add_row(b, call ? X_CALL : X_JMP, target, 0, via, (u32)in->address, c->va, 0, 0);
        }
        if (sz) b->st->undecoded++;
    }
}

static void scan_relocs(Build *b) {
    PeRelocs rel;
    if (!pe_relocs(b->pe, &rel)) return;
    u32 base = b->pe->image_base;
    for (size_t i = 0; i < rel.count; i++) {
        u32 loc = base + rel.rvas[i], value;
        if (!pe_read_u32(b->pe, loc, &value) || value < base) continue;
        u32 target, via = 0, off = 0;
        if (!resolve_proc(b, value, &target, &via)) {
            const Sym *s = find_sym(b, value);
            if (!s) continue;
            target = s->va;
            off = value - s->va;
        }
        const Code *c = find_code(b, loc);
        if (c && loc < c->end) {
            if (target == c->va) continue;
            add_row(b, X_ADDR, target, off, via, loc, c->va, 0, 0);
        } else if (c) {
            if (target == c->va) continue; /* a switch table of the procedure: its own labels */
            add_row(b, X_DATA, target, off, via, loc, c->va, 0, 0);
        } else if (is_code_va(b->pe, loc)) {
            add_row(b, X_ADDR, target, off, via, loc, 0, 0, 0);
        } else {
            const Sym *h = find_sym(b, loc);
            add_row(b, X_DATA, target, off, via, loc, 0, h ? h->va : 0, h ? loc - h->va : 0);
        }
    }
    pe_relocs_free(&rel);
}

static const char *const XREF_COLS[] = {"target_va", "target_off", "kind", "via", "va", "func_va", "holder_va", "holder_off"};

bool xref_build(Pdb *p, const Pe *pe, TsvWriter *w, XrefStats *st) {
    Build b;
    memset(&b, 0, sizeof b);
    b.p = p;
    b.pe = pe;
    b.st = st;
    memset(st, 0, sizeof *st);
    for (size_t i = 0; i < p->thunks.len; i++) {
        bool inserted;
        u64 *v = umap_put(&b.thunk_at, p->thunks.data[i].va, &inserted);
        if (inserted) *v = i;
    }
    build_code(&b);
    build_syms(&b);

    csh h;
    if (cs_open(CS_ARCH_X86, CS_MODE_32, &h) != CS_ERR_OK) return err_set("xrefs: capstone did not open");
    cs_option(h, CS_OPT_DETAIL, CS_OPT_OFF);
    cs_insn *in = cs_malloc(h);
    scan_code(&b, h, in);
    cs_free(in, 1);
    cs_close(&h);
    scan_relocs(&b);

    qsort(b.rows.data, b.rows.len, sizeof *b.rows.data, cmp_xrow);
    tsv_begin(w, XREF_COLS, COUNTOF(XREF_COLS));
    for (size_t i = 0; i < b.rows.len; i++) {
        const XRow *r = &b.rows.data[i];
        tsv_hex32(w, r->target);
        tsv_u64(w, r->off);
        tsv_str(w, XKIND[r->kind]);
        if (r->via) tsv_hex32(w, r->via);
        else tsv_str(w, NULL);
        tsv_hex32(w, r->va);
        if (r->func) tsv_hex32(w, r->func);
        else tsv_str(w, NULL);
        if (r->holder) {
            tsv_hex32(w, r->holder);
            tsv_u64(w, r->hoff);
        } else {
            tsv_str(w, NULL);
            tsv_str(w, NULL);
        }
        tsv_end_row(w);
    }
    st->rows = b.rows.len;
    vec_free(&b.rows);
    free(b.code);
    free(b.syms);
    umap_free(&b.thunk_at);
    return true;
}
