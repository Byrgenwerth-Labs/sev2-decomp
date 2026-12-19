/* The object's functions against the target's: bytes, relocations, referents, statuses (match.h, docs/match.md). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "match.h"
#include "sev2/hash.h"

static const char *const STATUS_NAMES[ST_COUNT] = {"MATCH", "MATCH?", "REFERENT", "CRC",
                                                   "DIFF",  "SIZE",   "MISSING",  "EXTRA"};

const char *status_name(Status s) { return s < ST_COUNT ? STATUS_NAMES[s] : "?"; }

static u32 rd32(const u8 *p) { return (u32)p[0] | (u32)p[1] << 8 | (u32)p[2] << 16 | (u32)p[3] << 24; }

/* ---- the CRCs of the section contributions (docs/pdb-tables.md, contribs.tsv) ---------------------------------- */

/* Both are CRC-32 with the reflected polynomial 0xEDB88320, initial value 0 and no final XOR (docs/match.md). */
static const bool crc_variant_known = true;

static const Crc32 *contrib_crc(void) {
    static Crc32 crc; /* set up once; read-only afterwards */
    static bool ready;
    if (!ready) {
        crc32_setup(&crc, 0xEDB88320u, 0, 0);
        ready = true;
    }
    return &crc;
}

u32 contrib_data_crc(const u8 *data, size_t n) { return crc32_calc(contrib_crc(), data, n); }

u32 contrib_reloc_crc(const Coff *obj, int secno, const char *comdat_name, u32 hash_ours, u32 hash_theirs) {
    const Crc32 *c = contrib_crc();
    const CoffSection *sec = &obj->sections[secno - 1];
    u32 st = crc32_update(c, 0, comdat_name, strlen(comdat_name));
    for (u16 i = sec->nrelocs; i-- > 0;) {
        const CoffReloc *r = &sec->relocs[i];
        const CoffSymbol *s = coff_symbol(obj, r->symbol);
        char *theirs = s ? translate_suffix(s->name, hash_ours, hash_theirs) : NULL;
        const char *name = theirs ? theirs : s ? s->name : "";
        u8 field[6] = {(u8)r->offset, (u8)(r->offset >> 8), (u8)(r->offset >> 16), (u8)(r->offset >> 24),
                       (u8)r->type, (u8)(r->type >> 8)};
        st = crc32_update(c, st, name, strlen(name));
        st = crc32_update(c, st, field, sizeof field);
        free(theirs);
    }
    return st;
}

u32 source_path_hash(const char *path) {
    static Crc32 crc; /* set up on the first call (one thread) */
    static bool ready;
    if (!ready) {
        crc32_setup(&crc, 0xEDB88320u, 0xFFFFFFFFu, 0);
        ready = true;
    }
    char *lower = xstrdup(path);
    str_lower(lower);
    u32 h = crc32_calc(&crc, lower, strlen(lower));
    free(lower);
    return h;
}

char *translate_suffix(const char *name, u32 hash_ours, u32 hash_theirs) {
    size_t n = strlen(name);
    if (hash_ours == hash_theirs || n < 10 || name[n - 9] != '@') return NULL;
    char ours[9];
    snprintf(ours, sizeof ours, "%08x", hash_ours);
    if (strcmp(name + n - 8, ours) != 0) return NULL;
    return xprintf("%.*s%08x", (int)(n - 8), name, hash_theirs);
}

bool contrib_reloc_crc_comparable(const Coff *obj, int secno) {
    const CoffSection *sec = &obj->sections[secno - 1];
    for (u16 i = 0; i < sec->nrelocs; i++) {
        const CoffSymbol *s = coff_symbol(obj, sec->relocs[i].symbol);
        if (!s || s->storage_class != COFF_CLASS_EXTERNAL || str_prefix(s->name, "??_C@")) return false;
    }
    return true;
}

/* ---- the object's functions ------------------------------------------------------------------------------------ */

typedef struct {
    int section; /* 1-based */
    u32 start, end;
    const CoffSymbol *sym; /* NULL: a code section without a function symbol */
} ObjFunc;

static bool is_code_section(const CoffSection *s) {
    return (s->characteristics & COFF_SCN_CNT_CODE) && s->data && s->raw_size;
}

static bool is_section_symbol(const CoffSymbol *s) {
    return s->aux_kind == COFF_AUX_SECTION || (s->storage_class == COFF_CLASS_STATIC && s->value == 0 &&
                                               s->type == 0 && s->naux == 0 && s->name[0] == '.');
}

static bool is_function_symbol(const CoffSymbol *s) {
    return !s->is_aux && s->section > 0 && !is_section_symbol(s) && ((s->type >> 4) & 3) == 2 &&
           (s->storage_class == COFF_CLASS_EXTERNAL || s->storage_class == COFF_CLASS_STATIC);
}

static int cmp_objfunc(const void *a, const void *b) {
    const ObjFunc *x = a, *y = b;
    if (x->section != y->section) return x->section < y->section ? -1 : 1;
    return x->start < y->start ? -1 : x->start > y->start ? 1 : 0;
}

typedef VEC(ObjFunc) ObjFuncList;

static void object_functions(const Coff *obj, ObjFuncList *out) {
    for (u32 i = 0; i < obj->nsymbols; i++) {
        const CoffSymbol *s = &obj->symbols[i];
        if (!is_function_symbol(s) || s->section > obj->nsections) continue;
        const CoffSection *sec = &obj->sections[s->section - 1];
        if (!is_code_section(sec) || s->value >= sec->raw_size) continue;
        ObjFunc f = {s->section, s->value, sec->raw_size, s};
        vec_push(out, f);
    }
    if (out->len) qsort(out->data, out->len, sizeof *out->data, cmp_objfunc);
    for (size_t i = 0; i + 1 < out->len; i++) {
        if (out->data[i + 1].section == out->data[i].section) out->data[i].end = out->data[i + 1].start;
    }
    /* code sections with no function symbol */
    for (u16 n = 1; n <= obj->nsections; n++) {
        if (!is_code_section(&obj->sections[n - 1])) continue;
        bool has = false;
        for (size_t i = 0; i < out->len && !has; i++) has = out->data[i].section == n;
        if (!has) {
            ObjFunc f = {n, 0, obj->sections[n - 1].raw_size, NULL};
            vec_push(out, f);
        }
    }
}

/* The next symbol's start in a section after `start` (the end of a symbol's data), else the section's end. */
static u32 symbol_end(const Coff *obj, int secno, u32 start) {
    u32 end = obj->sections[secno - 1].raw_size;
    for (u32 i = 0; i < obj->nsymbols; i++) {
        const CoffSymbol *s = &obj->symbols[i];
        if (s->is_aux || s->section != secno || is_section_symbol(s)) continue;
        if (s->value > start && s->value < end) end = s->value;
    }
    return end;
}

/* ---- PDB lookups for our symbols ------------------------------------------------------------------------------- */

typedef struct {
    Ctx *c;
    const PdbModule *mod;
    const Coff *obj;
    U32Vec mod_funcs;   /* function indexes of the unit's module (gproc, lproc, thunk) */
    U32Vec mod_globals; /* global indexes of the unit's module */
    U32Map taken;       /* PDB va -> 1 once a result claims it */
} Cmp;

static bool name_eq_nospace(const char *a, const char *b) {
    for (;;) {
        while (*a == ' ') a++;
        while (*b == ' ') b++;
        if (*a != *b) return false;
        if (!*a) return true;
        a++;
        b++;
    }
}

/* The PDB procedure of one of our function symbols: by decorated name (publics, mangled), else by name among the
 * unit module's procedures (statics). `length` breaks ties between overloads. */
static const PdbFunc *find_pdb_func(Cmp *m, const CoffSymbol *s, u32 length, bool *ambiguous) {
    const PdbTables *t = &m->c->tabs;
    *ambiguous = false;
    if (s->storage_class == COFF_CLASS_EXTERNAL) {
        const PdbPublic *pub = pdbtab_public(t, s->name);
        const PdbFunc *f = pub ? pdbtab_func_at(t, pub->va) : NULL;
        if (f) return f;
        const u64 *v = smap_get(&t->func_by_mangled, s->name);
        if (v) return &t->funcs[*v];
    }
    char *und = undecorate_name(s->name);
    const PdbFunc *best = NULL;
    u32 n = 0, nfit = 0;
    const PdbFunc *fit = NULL;
    for (size_t i = 0; i < m->mod_funcs.len; i++) {
        const PdbFunc *f = &t->funcs[m->mod_funcs.data[i]];
        if (*f->mangled && s->storage_class == COFF_CLASS_EXTERNAL) continue; /* it would have been found */
        if (!name_eq_nospace(f->name, und)) continue;
        if (umap_get(&m->taken, f->va)) continue;
        n++;
        best = f;
        u32 expect = f->has_contrib ? f->contrib_size : f->size;
        if (expect == length) {
            nfit++;
            fit = f;
        }
    }
    free(und);
    if (n <= 1) return best;
    if (nfit == 1) return fit;
    *ambiguous = true;
    return NULL;
}

/* The address of one of our data symbols in the target, by name: publics, then the module's globals and
 * function-local statics. */
static bool data_address(Cmp *m, const CoffSymbol *s, const char *public_name, u32 *addr) {
    const PdbTables *t = &m->c->tabs;
    const PdbPublic *pub = pdbtab_public(t, public_name);
    if (pub) {
        *addr = pub->va;
        return true;
    }
    if (s->section == 0) return false;
    /* a function-local static: ?name@?N??enclosing...: the module's global of that name whose procedure's
     * decorated name is inside ours */
    const char *name = s->name;
    if (name[0] == '?' && strstr(name, "@?")) {
        const char *at = strchr(name + 1, '@');
        if (at) {
            char *local = xstrndup(name + 1, (size_t)(at - name - 1));
            const PdbGlobal *found = NULL;
            u32 n = 0;
            for (size_t i = 0; i < m->mod_globals.len; i++) {
                const PdbGlobal *g = &t->globals[m->mod_globals.data[i]];
                if (!g->has_func || strcmp(g->name, local) != 0) continue;
                const PdbFunc *f = pdbtab_func_at(t, g->func_va);
                if (f && *f->mangled && !strstr(name, f->mangled + 1)) continue;
                found = g;
                n++;
            }
            free(local);
            if (n == 1) {
                *addr = found->va;
                return true;
            }
        }
    }
    char *und = undecorate_name(s->name);
    const PdbGlobal *found = NULL;
    u32 n = 0;
    for (size_t i = 0; i < m->mod_globals.len; i++) {
        const PdbGlobal *g = &t->globals[m->mod_globals.data[i]];
        if (g->has_func || !name_eq_nospace(g->name, und)) continue;
        found = g;
        n++;
    }
    free(und);
    if (n == 1) {
        *addr = found->va;
        return true;
    }
    return false;
}

/* "__imp__GetTickCount@0" against an import entry: the name without __imp_, its C decoration stripped. */
static bool import_matches(const char *sym, const PeImport *imp) {
    if (!imp->name) return false;
    const char *s = sym + 6; /* after "__imp_" */
    if (strcmp(s, imp->name) == 0) return true;
    char *bare = undecorate_name(s);
    bool yes = s[0] != '?' && strcmp(bare, imp->name) == 0;
    free(bare);
    return yes;
}

/* ---- content comparison of compiler-generated referents -------------------------------------------------------- */

static RefState compare_content(Cmp *m, int secno, u32 start, u32 exe_addr, char **detail) {
    const CoffSection *sec = &m->obj->sections[secno - 1];
    if (!sec->data) {
        *detail = xprintf("%s: uninitialised data with no PDB name", sec->name);
        return REF_UNRESOLVED;
    }
    u32 end = symbol_end(m->obj, secno, start);
    if (end <= start) {
        *detail = xprintf("%s+0x%X: an empty referent", sec->name, start);
        return REF_UNRESOLVED;
    }
    u32 n = end - start;
    const u8 *ours = sec->data + start;
    const u8 *theirs = pe_va_ptr(&m->c->pe, exe_addr, n);
    if (theirs) {
        u8 *mask = xcalloc(n, 1);
        for (u16 i = 0; i < sec->nrelocs; i++) {
            const CoffReloc *r = &sec->relocs[i];
            for (u32 k = 0; k < 4; k++) {
                if (r->offset + k >= start && r->offset + k < end) mask[r->offset + k - start] = 1;
            }
        }
        u32 diffs = 0;
        for (u32 i = 0; i < n; i++) diffs += !mask[i] && ours[i] != theirs[i];
        free(mask);
        if (!diffs) return REF_OK;
    }
    /* a string holding a path (__FILE__): equal once the target's is rewritten by config/paths.tsv */
    if (memchr(ours, 0, n)) {
        const char *ts = pe_rva_cstr(&m->c->pe, exe_addr - m->c->pe.image_base);
        if (ts) {
            char *rw = pathmap_apply(&m->c->paths, ts);
            bool same = rw && str_ieq(rw, (const char *)ours);
            free(rw);
            if (same) return REF_OK;
        }
    }
    char *what = name_target(m->c, exe_addr);
    *detail = xprintf("content of %s+0x%X (%u bytes) differs from the target's at %s", sec->name, start, n, what);
    free(what);
    return REF_WRONG;
}

/* ---- one relocation -------------------------------------------------------------------------------------------- */

static void set_detail(RelocCheck *rc, RefState st, char *detail) {
    rc->state = st;
    free(rc->detail);
    rc->detail = detail;
}

/* theirs: our symbol's name as the original object had it (translate_suffix), or NULL */
static void check_reloc_as(Cmp *m, const FuncResult *fr, const CoffReloc *rel, RelocCheck *rc, const char *theirs) {
    Ctx *c = m->c;
    const CoffSection *sec = &m->obj->sections[fr->section - 1];
    memset(rc, 0, sizeof *rc);
    rc->offset = rel->offset - fr->sec_offset;
    rc->type = rel->type;
    const CoffSymbol *sym = coff_symbol(m->obj, rel->symbol);
    rc->sym = xstrdup(sym ? sym->name : "?");
    rc->sym_index = rel->symbol;
    if (!sym || sym->is_aux) {
        set_detail(rc, REF_WRONG, xprintf("+0x%X: relocation symbol %u is not a symbol", rc->offset, rel->symbol));
        return;
    }
    if (rel->offset + 4 > sec->raw_size) {
        set_detail(rc, REF_WRONG, xprintf("+0x%X: relocation past the section's end", rc->offset));
        return;
    }
    u32 addend = rd32(sec->data + rel->offset);
    u32 place = fr->va + rc->offset;
    u32 field = 0;
    if (!pe_read_u32(&c->pe, place, &field)) {
        set_detail(rc, REF_UNRESOLVED, xprintf("+0x%X: the target's field is not file-backed", rc->offset));
        return;
    }
    u32 target_raw;
    if (rel->type == COFF_REL_I386_DIR32) {
        if (!pe_reloc_at(&c->relocs, place - c->pe.image_base)) {
            set_detail(rc, REF_WRONG,
                       xprintf("+0x%X %s: the target has no base relocation here (a constant, not an address)",
                               rc->offset, sym->name));
            return;
        }
        target_raw = field - addend;
    } else if (rel->type == COFF_REL_I386_REL32) {
        target_raw = place + 4 + field - addend;
    } else {
        set_detail(rc, REF_UNRESOLVED,
                   xprintf("+0x%X %s: relocation type %s is not checked", rc->offset, sym->name,
                           coff_reloc_type_name(rel->type)));
        return;
    }
    u32 followed = pdbtab_follow_thunks(&c->tabs, target_raw);
    rc->target = followed;

    /* a label or the section itself: the same offset in the target's copy */
    if (sym->section == fr->section) {
        u32 ours = fr->va + sym->value - fr->sec_offset;
        rc->ours = ours;
        rc->has_ours = true;
        rc->target = target_raw;
        if (target_raw != ours) {
            set_detail(rc, REF_WRONG,
                       xprintf("+0x%X: ours points at +0x%X of the function, the target at 0x%08X", rc->offset,
                               sym->value - fr->sec_offset, target_raw));
        }
        return;
    }
    u32 ours = 0;
    bool known = false;
    if (sym->section > 0 && sym->section <= m->obj->nsections) {
        const CoffSection *dsec = &m->obj->sections[sym->section - 1];
        if (is_section_symbol(sym)) {
            /* an anonymous referent: the section from the addend on */
            u32 start = addend;
            u32 exe_at = rel->type == COFF_REL_I386_DIR32 ? field : place + 4 + field;
            char *detail = NULL;
            rc->content = true;
            rc->target = exe_at;
            RefState st = compare_content(m, sym->section, start, exe_at, &detail);
            set_detail(rc, st, detail);
            return;
        }
        if (is_code_section(dsec) && is_function_symbol(sym)) {
            bool ambiguous = false;
            const PdbFunc *f = find_pdb_func(m, sym, symbol_end(m->obj, sym->section, sym->value) - sym->value,
                                             &ambiguous);
            if (f) {
                ours = f->va;
                known = true;
            }
        } else {
            known = data_address(m, sym, theirs ? theirs : sym->name, &ours);
            /* a function-local static with initialised data belongs to the function: its content too (-ZI's
             * __LINE__Var holds the function's first line) */
            if (known && sym->name[0] == '?' && strstr(sym->name, "@?") && dsec->data && target_raw == ours) {
                char *detail = NULL;
                if (compare_content(m, sym->section, sym->value, ours, &detail) != REF_OK) {
                    rc->target = target_raw;
                    rc->ours = ours;
                    rc->has_ours = true;
                    set_detail(rc, REF_WRONG,
                               xprintf("+0x%X %s%s", rc->offset, detail,
                                       str_prefix(sym->name, "?__LINE__Var@")
                                           ? " (__LINE__Var holds the function's first line: the function is not at "
                                             "its original line)"
                                           : ""));
                    free(detail);
                    return;
                }
                free(detail);
            }
        }
        if (!known) {
            char *detail = NULL;
            rc->content = true;
            rc->target = target_raw;
            RefState st = compare_content(m, sym->section, sym->value, target_raw, &detail);
            set_detail(rc, st, detail);
            return;
        }
    } else if (sym->section == COFF_SYM_UNDEFINED) {
        const PdbPublic *pub = pdbtab_public(&c->tabs, theirs ? theirs : sym->name);
        if (pub) {
            ours = pub->va;
            known = true;
        } else if (str_prefix(sym->name, "__imp_")) {
            const u64 *v = umap_get(&c->import_by_iat, target_raw);
            rc->target = target_raw;
            if (!v) {
                set_detail(rc, REF_WRONG,
                           xprintf("+0x%X %s: the target's 0x%08X is no import slot", rc->offset, sym->name,
                                   target_raw));
            } else if (!import_matches(sym->name, &c->imports[*v])) {
                const PeImport *imp = &c->imports[*v];
                set_detail(rc, REF_WRONG,
                           xprintf("+0x%X %s: the target imports %s!%s", rc->offset, sym->name, imp->dll,
                                   imp->name ? imp->name : "(ordinal)"));
            }
            return;
        } else {
            set_detail(rc, REF_UNRESOLVED, xprintf("+0x%X %s: no public of that name in the PDB", rc->offset,
                                                   sym->name));
            return;
        }
    } else {
        set_detail(rc, REF_UNRESOLVED,
                   xprintf("+0x%X %s: an absolute or debug symbol", rc->offset, sym->name));
        return;
    }
    rc->ours = ours;
    rc->has_ours = true;
    if (target_raw == ours || followed == ours || followed == pdbtab_follow_thunks(&c->tabs, ours)) {
        rc->target = ours;
        return;
    }
    char *want = name_target(c, ours), *got = name_target(c, followed);
    set_detail(rc, REF_WRONG, xprintf("+0x%X: ours %s (%s), the target's %s", rc->offset, sym->name, want, got));
    free(want);
    free(got);
}

static void check_reloc(Cmp *m, const FuncResult *fr, const CoffReloc *rel, RelocCheck *rc) {
    const CoffSymbol *sym = coff_symbol(m->obj, rel->symbol);
    char *theirs = sym ? translate_suffix(sym->name, fr->hash_ours, fr->hash_theirs) : NULL;
    check_reloc_as(m, fr, rel, rc, theirs);
    free(theirs);
}

/* ---- one function ---------------------------------------------------------------------------------------------- */

static void compare_func(Cmp *m, FuncResult *fr) {
    Ctx *c = m->c;
    const CoffSection *sec = &m->obj->sections[fr->section - 1];
    const u8 *ours = sec->data + fr->sec_offset;
    u32 len = fr->length;
    fr->expected = fr->pdb->has_contrib ? fr->pdb->contrib_size : fr->pdb->size;
    u32 cmp_len = len < fr->expected ? len : fr->expected;
    const u8 *theirs = pe_va_ptr(&c->pe, fr->va, cmp_len);
    if (!theirs) {
        fr->status = ST_DIFF;
        fr->detail = xprintf("the target's 0x%08X+0x%X is not file-backed", fr->va, cmp_len);
        return;
    }
    u8 *mask = xcalloc(len ? len : 1, 1);
    u8 *dir32 = xcalloc(len ? len : 1, 1);
    VEC(RelocCheck) checks = {0};
    for (u16 i = 0; i < sec->nrelocs; i++) {
        const CoffReloc *r = &sec->relocs[i];
        if (r->offset < fr->sec_offset || r->offset >= fr->sec_offset + len) continue;
        u32 off = r->offset - fr->sec_offset;
        u32 width = r->type == COFF_REL_I386_DIR16 || r->type == COFF_REL_I386_REL16 ||
                            r->type == COFF_REL_I386_SECTION
                        ? 2
                        : r->type == COFF_REL_I386_SECREL7 ? 1 : 4;
        for (u32 k = 0; k < width && off + k < len; k++) mask[off + k] = 1;
        if (r->type == COFF_REL_I386_DIR32) dir32[off] = 1;
        RelocCheck *rc = vec_push_zero(&checks);
        check_reloc(m, fr, r, rc);
    }
    fr->relocs = checks.data;
    fr->nrelocs = checks.len;

    u32 ndiff = 0, first = 0;
    for (u32 i = 0; i < cmp_len; i++) {
        if (!mask[i] && ours[i] != theirs[i]) {
            if (!ndiff) first = i;
            ndiff++;
        }
    }
    /* addresses in the target that ours does not have */
    u32 extra_addr = 0, first_extra = 0;
    u32 rva = fr->va - c->pe.image_base;
    for (size_t k = pe_reloc_lower_bound(&c->relocs, rva); k < c->relocs.count && c->relocs.rvas[k] < rva + cmp_len;
         k++) {
        u32 off = c->relocs.rvas[k] - rva;
        if (!dir32[off]) {
            if (!extra_addr) first_extra = off;
            extra_addr++;
        }
    }
    u32 wrong = 0, unresolved = 0;
    const RelocCheck *first_wrong = NULL, *first_unres = NULL;
    for (size_t i = 0; i < fr->nrelocs; i++) {
        if (fr->relocs[i].state == REF_WRONG) {
            if (!wrong) first_wrong = &fr->relocs[i];
            wrong++;
        } else if (fr->relocs[i].state == REF_UNRESOLVED) {
            if (!unresolved) first_unres = &fr->relocs[i];
            unresolved++;
        }
    }
    fr->ndiff = ndiff;
    fr->first_diff = first;
    if (len != fr->expected || ndiff) {
        u32 la = func_code_length_ours(m->obj, fr), lb = func_code_length_target(c, fr);
        const u8 *tcode = pe_va_ptr(&c->pe, fr->va, lb);
        u8 *tmask = xcalloc(lb ? lb : 1, 1);
        for (size_t k = pe_reloc_lower_bound(&c->relocs, rva); k < c->relocs.count && c->relocs.rvas[k] < rva + lb;
             k++) {
            for (u32 b = 0; b < 4 && c->relocs.rvas[k] - rva + b < lb; b++) tmask[c->relocs.rvas[k] - rva + b] = 1;
        }
        fr->similarity = tcode ? code_similarity(c, ours, mask, la, tcode, tmask, lb, fr->va) : 0.0;
        free(tmask);
    } else {
        fr->similarity = 100.0;
    }
    if (len != fr->expected) {
        fr->status = ST_SIZE;
        fr->detail = xprintf("ours %u bytes, the target's %u; %.1f%%", len, fr->expected, fr->similarity);
    } else if (ndiff) {
        fr->status = ST_DIFF;
        fr->detail = xprintf("%u bytes differ, first at +0x%X; %.1f%%", ndiff, first, fr->similarity);
    } else if (wrong || extra_addr) {
        fr->status = ST_REFERENT;
        char more[48] = "";
        if (wrong + extra_addr > 1) snprintf(more, sizeof more, " (and %u more)", wrong + extra_addr - 1);
        if (first_wrong) {
            fr->detail = xprintf("%s%s", first_wrong->detail, more);
        } else {
            fr->detail = xprintf("+0x%X: the target has an address here, ours a constant%s", first_extra, more);
        }
    } else if (unresolved) {
        fr->status = ST_MATCHQ;
        char more[48] = "";
        if (unresolved > 1) snprintf(more, sizeof more, " (and %u more)", unresolved - 1);
        fr->detail = xprintf("%s%s", first_unres->detail, more);
    } else {
        fr->status = ST_MATCH;
    }
    /* byte-equal: the contribution's CRCs prove the object section's raw data (addends included) and its
     * relocations' target names; a numbered or path-hashed name ($SG, $LN, ??_C@) can differ honestly */
    const PdbContrib *pc = pdbtab_contrib_at(&c->tabs, fr->va);
    if (crc_variant_known && (fr->status == ST_MATCH || fr->status == ST_MATCHQ) && pc && pc->has_crc &&
        fr->sec_offset == 0 && len == sec->raw_size && pc->size == len) {
        u32 dcrc = contrib_data_crc(sec->data, sec->raw_size);
        u32 rcrc = contrib_reloc_crc(m->obj, fr->section, fr->sym, fr->hash_ours, fr->hash_theirs);
        bool generated = !contrib_reloc_crc_comparable(m->obj, fr->section);
        if (dcrc != pc->data_crc) {
            free(fr->detail);
            fr->status = ST_CRC;
            fr->detail = xprintf("data CRC 0x%08X, the target's 0x%08X: an addend or other relocated field differs",
                                 dcrc, pc->data_crc);
        } else if (rcrc != pc->reloc_crc && !generated) {
            free(fr->detail);
            fr->status = ST_CRC;
            fr->detail = xprintf("relocation CRC 0x%08X, the target's 0x%08X: a relocation's symbol name, offset or "
                                 "type differs",
                                 rcrc, pc->reloc_crc);
        }
    }
    free(mask);
    free(dir32);
}

/* ---- the unit -------------------------------------------------------------------------------------------------- */

static int result_rank(const FuncResult *r) {
    if (r->status == ST_EXTRA) return 2;
    return r->shared ? 1 : 0;
}

static int cmp_result(const void *a, const void *b) {
    const FuncResult *x = a, *y = b;
    int rx = result_rank(x), ry = result_rank(y);
    if (rx != ry) return rx < ry ? -1 : 1;
    if (x->va != y->va) return x->va < y->va ? -1 : 1;
    return strcmp(x->name ? x->name : "", y->name ? y->name : "");
}

bool compare_unit(Ctx *c, const PdbModule *mod, const Coff *obj, UnitResult *out) {
    memset(out, 0, sizeof *out);
    out->crc_checked = crc_variant_known;
    Cmp m = {c, mod, obj, {0}, {0}, {0}};
    /* the path our compile was given: the module's source, rewritten */
    char *our_source = pathmap_apply(&c->paths, mod->source);
    u32 hash_ours = source_path_hash(our_source ? our_source : mod->source);
    free(our_source);
    for (size_t i = 0; i < c->tabs.nfuncs; i++) {
        if (c->tabs.funcs[i].mod == mod->mod && c->tabs.funcs[i].kind != PDB_OTHER) vec_push(&m.mod_funcs, (u32)i);
    }
    for (size_t i = 0; i < c->tabs.nglobals; i++) {
        if (c->tabs.globals[i].mod == mod->mod) vec_push(&m.mod_globals, (u32)i);
    }
    ObjFuncList ofs = {0};
    object_functions(obj, &ofs);
    VEC(FuncResult) results = {0};
    for (size_t i = 0; i < ofs.len; i++) {
        const ObjFunc *of = &ofs.data[i];
        FuncResult *fr = vec_push_zero(&results);
        fr->section = of->section;
        fr->sec_offset = of->start;
        fr->length = of->end - of->start;
        fr->sym = of->sym ? of->sym->name : NULL;
        if (!of->sym) {
            fr->status = ST_EXTRA;
            fr->name = xprintf("%s (section %d)", obj->sections[of->section - 1].name, of->section);
            fr->detail = xstrdup("code with no function symbol");
            continue;
        }
        bool ambiguous = false;
        const PdbFunc *f = find_pdb_func(&m, of->sym, fr->length, &ambiguous);
        if (f && umap_get(&m.taken, f->va)) f = NULL;
        if (!f) {
            fr->status = ST_EXTRA;
            fr->name = undecorate_name(of->sym->name);
            fr->detail = ambiguous ? xprintf("%s: several procedures of the module have that name", of->sym->name)
                                   : xprintf("%s: nowhere in the PDB", of->sym->name);
            continue;
        }
        umap_set(&m.taken, f->va, 1);
        fr->pdb = f;
        fr->va = f->va;
        fr->name = xstrdup(*f->name ? f->name : of->sym->name);
        fr->shared = f->mod != mod->mod;
        fr->owner = pdbtab_module(&c->tabs, f->mod);
        fr->hash_ours = hash_ours;
        fr->hash_theirs = source_path_hash(fr->owner && *fr->owner->source ? fr->owner->source : mod->source);
        compare_func(&m, fr);
    }
    for (size_t i = 0; i < m.mod_funcs.len; i++) {
        const PdbFunc *f = &c->tabs.funcs[m.mod_funcs.data[i]];
        if (f->kind == PDB_THUNK || umap_get(&m.taken, f->va)) continue;
        FuncResult *fr = vec_push_zero(&results);
        fr->pdb = f;
        fr->va = f->va;
        fr->name = xstrdup(f->name);
        fr->status = ST_MISSING;
        fr->expected = f->has_contrib ? f->contrib_size : f->size;
        fr->detail = xstrdup(*f->mangled ? f->mangled : "not compiled by the unit");
    }
    if (results.len) qsort(results.data, results.len, sizeof *results.data, cmp_result);
    out->funcs = results.data;
    out->nfuncs = results.len;
    for (size_t i = 0; i < out->nfuncs; i++) {
        const FuncResult *fr = &out->funcs[i];
        if (fr->shared) {
            out->shared_counts[fr->status]++;
        } else {
            out->counts[fr->status]++;
        }
    }
    vec_free(&ofs);
    vec_free(&m.mod_funcs);
    vec_free(&m.mod_globals);
    umap_free(&m.taken);
    return true;
}

void unit_result_free(UnitResult *r) {
    for (size_t i = 0; i < r->nfuncs; i++) {
        FuncResult *f = &r->funcs[i];
        for (size_t k = 0; k < f->nrelocs; k++) {
            free(f->relocs[k].sym);
            free(f->relocs[k].detail);
        }
        free(f->relocs);
        free(f->name);
        free(f->detail);
    }
    free(r->funcs);
    memset(r, 0, sizeof *r);
}

FuncResult *unit_result_find(UnitResult *r, const char *name) {
    u32 va = 0;
    bool is_va = str_iprefix(name, "0x") && str_parse_u32(name, &va);
    for (size_t i = 0; i < r->nfuncs; i++) {
        FuncResult *f = &r->funcs[i];
        if (is_va ? f->va == va && f->pdb : (f->name && strcmp(f->name, name) == 0) || (f->sym && strcmp(f->sym, name) == 0)) {
            return f;
        }
    }
    return NULL;
}

/* Data inside a procedure (RTC frame descriptors, jump tables) follows its code, and the code addresses it: the
 * lowest address in the procedure that one of its own fields points at, past that field, is where the data
 * starts. */
u32 target_code_end(Ctx *c, u32 va, u32 len) {
    if (!c->have_pe) return len;
    u32 rva = va - c->pe.image_base;
    for (size_t k = pe_reloc_lower_bound(&c->relocs, rva); k < c->relocs.count && c->relocs.rvas[k] < rva + len; k++) {
        u32 off = c->relocs.rvas[k] - rva, value = 0;
        if (!pe_read_u32(&c->pe, va + off, &value)) continue;
        if (value > va + off && value < va + len) len = value - va;
    }
    return len;
}

u32 func_code_length_target(Ctx *c, const FuncResult *f) {
    if (!f->pdb) return f->length;
    return target_code_end(c, f->va, f->pdb->size < f->expected ? f->pdb->size : f->expected);
}

u32 func_code_length_ours(const Coff *obj, const FuncResult *f) {
    u32 len = f->length;
    if (!f->section) return len;
    const CoffSection *sec = &obj->sections[f->section - 1];
    for (u16 i = 0; i < sec->nrelocs; i++) {
        const CoffReloc *r = &sec->relocs[i];
        const CoffSymbol *s = coff_symbol(obj, r->symbol);
        if (!s || s->section != f->section || r->type != COFF_REL_I386_DIR32 || r->offset < f->sec_offset ||
            r->offset + 4 > f->sec_offset + f->length) {
            continue;
        }
        u32 at = s->value + (is_section_symbol(s) ? rd32(sec->data + r->offset) : 0);
        if (at > r->offset && at >= f->sec_offset && at - f->sec_offset < len) len = at - f->sec_offset;
    }
    return len;
}
