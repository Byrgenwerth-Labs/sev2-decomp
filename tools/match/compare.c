/* The object's functions against the target's: bytes, relocations, referents, statuses (match.h, docs/match.md). */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <capstone/x86.h>

#include "match.h"
#include "sev2/hash.h"

static const char *const STATUS_NAMES[ST_COUNT] = {"MATCH", "MATCH?", "REFERENT", "CRC",
                                                   "DIFF",  "SIZE",   "MISSING",  "EXTRA", "MERGED"};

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

static const char *comdat_symbol(const Coff *obj, int secno);

/* The name a section's relocation CRC starts with: a code COMDAT's symbol (its function); none for a data COMDAT,
 * an associative one (.rtc, .debug$S) or a section that is not a COMDAT. */
static const char *reloc_crc_start(const Coff *obj, int secno) {
    const CoffSection *sec = &obj->sections[secno - 1];
    if (!(sec->characteristics & COFF_SCN_LNK_COMDAT) || !(sec->characteristics & COFF_SCN_CNT_CODE)) return "";
    const char *s = comdat_symbol(obj, secno);
    return s ? s : "";
}

const char *contrib_reloc_crc_start(const Coff *obj, int secno) { return reloc_crc_start(obj, secno); }

/* A relocation's symbol name as the CRC takes it: the symbol record's 8-byte name field, NUL-padded, when the name
 * fits in it (cl writes such names there), else the name from the string table without its NUL. */
static u32 crc_symbol_name(u32 st, const char *name) {
    size_t n = strlen(name);
    if (n <= 8) {
        u8 field[8] = {0};
        memcpy(field, name, n);
        return crc32_update(contrib_crc(), st, field, sizeof field);
    }
    return crc32_update(contrib_crc(), st, name, n);
}

u32 contrib_reloc_crc(const Coff *obj, int secno, const char *const *names) {
    const Crc32 *c = contrib_crc();
    const CoffSection *sec = &obj->sections[secno - 1];
    const char *start = reloc_crc_start(obj, secno);
    u32 st = crc32_update(c, 0, start, strlen(start));
    /* cl keeps a section's fixups in runs of 10, 20, 40, ...: the runs in order, each from its last to its first */
    for (u32 first = 0, run = 10; first < sec->nrelocs; first += run, run *= 2) {
        u32 end = first + run < sec->nrelocs ? first + run : sec->nrelocs;
        for (u32 i = end; i-- > first;) {
            const CoffReloc *r = &sec->relocs[i];
            const CoffSymbol *s = coff_symbol(obj, r->symbol);
            const char *name = names && names[i] ? names[i] : s ? s->name : "";
            u8 field[6] = {(u8)r->offset, (u8)(r->offset >> 8), (u8)(r->offset >> 16), (u8)(r->offset >> 24),
                           (u8)r->type, (u8)(r->type >> 8)};
            st = crc_symbol_name(st, name);
            st = crc32_update(c, st, field, sizeof field);
        }
    }
    return st;
}

bool contrib_reloc_crc_stored(const Coff *obj, int secno, u32 *out) {
    for (u32 i = 0; i < obj->nsymbols; i++) {
        const CoffSymbol *s = &obj->symbols[i];
        if (!s->is_aux && s->section == secno && s->aux_kind == COFF_AUX_SECTION) {
            if (s->naux < 2 || !s->aux) return false;
            *out = rd32(s->aux + 18);
            return true;
        }
    }
    return false;
}

/* Translates an "@<hash>" suffix using either the unit's or its precompiled header's source path hash. */
static char *translate_suffix_any(const char *name, u32 hash_ours, u32 hash_theirs, u32 pch_ours, u32 pch_theirs) {
    char *t = translate_suffix(name, hash_ours, hash_theirs);
    if (!t && pch_ours != pch_theirs) t = translate_suffix(name, pch_ours, pch_theirs);
    return t;
}

/* The name relocation i of the section had in the original object where ours differs honestly (allocated), or
 * NULL: a __LINE__Var's source path hash (unit's or PCH's, translate_suffix_any); a __FILE__ literal's name, which
 * encodes its content: the target's public at the DIR32 field's referent. */
char *contrib_reloc_original_name(Ctx *c, const Coff *obj, int secno, u32 va, u16 i, u32 hash_ours, u32 hash_theirs,
                                  u32 pch_ours, u32 pch_theirs) {
    const CoffSection *sec = &obj->sections[secno - 1];
    const CoffReloc *r = &sec->relocs[i];
    const CoffSymbol *s = coff_symbol(obj, r->symbol);
    if (!s) return NULL;
    char *theirs = translate_suffix_any(s->name, hash_ours, hash_theirs, pch_ours, pch_theirs);
    if (theirs || !str_prefix(s->name, "??_C@") || r->type != COFF_REL_I386_DIR32 || !sec->data ||
        r->offset + 4 > sec->raw_size || !c->have_pe || !c->have_tabs) {
        return theirs;
    }
    const u8 *field = pe_va_ptr(&c->pe, va + r->offset, 4);
    const PdbPublic *pub = field ? pdbtab_public_at(&c->tabs, rd32(field) - rd32(sec->data + r->offset)) : NULL;
    return pub && str_prefix(pub->name, "??_C@") && strcmp(pub->name, s->name) != 0 ? xstrdup(pub->name) : NULL;
}

u32 contrib_reloc_crc_original_ex(Ctx *c, const Coff *obj, int secno, u32 va, u32 hash_ours, u32 hash_theirs,
                                  u32 pch_ours, u32 pch_theirs) {
    const CoffSection *sec = &obj->sections[secno - 1];
    char **names = xcalloc(sec->nrelocs ? sec->nrelocs : 1, sizeof *names);
    for (u16 i = 0; i < sec->nrelocs; i++) {
        names[i] = contrib_reloc_original_name(c, obj, secno, va, i, hash_ours, hash_theirs, pch_ours, pch_theirs);
    }
    u32 crc = contrib_reloc_crc(obj, secno, (const char *const *)names);
    for (u16 i = 0; i < sec->nrelocs; i++) free(names[i]);
    free(names);
    return crc;
}

u32 contrib_reloc_crc_original(Ctx *c, const Coff *obj, int secno, u32 va, u32 hash_ours, u32 hash_theirs) {
    return contrib_reloc_crc_original_ex(c, obj, secno, va, hash_ours, hash_theirs, 0, 0);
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
    u32 stored;
    return contrib_reloc_crc_stored(obj, secno, &stored) && contrib_reloc_crc(obj, secno, NULL) == stored;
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
    U32Vec data_globals; /* the module's globals (global_of_module) */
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

/* The parameter list "(...)" that ends `sig` (a trailing cv-qualifier aside), without spaces and class-key words, a
 * leading `const`/`volatile` of a parameter after its type name (UnDecorateSymbolName writes `char const *`, the
 * PDB's signature `const char *`). NULL when `sig` has no parameter list. */
static char *canonical_params(const char *sig) {
    const char *end = strrchr(sig, ')');
    if (!end) return NULL;
    const char *p = end;
    int depth = 0;
    for (;; p--) {
        if (*p == ')') depth++;
        else if (*p == '(' && --depth == 0) break;
        if (p == sig) return NULL;
    }
    static const char *const KEYS[] = {"class", "struct", "union", "enum", "__w64"};
    StrBuf out = {0}, cv = {0};
    bool type_seen = false; /* the parameter's type name has begun */
    depth = 0;
    for (p++; p < end;) {
        if (isalnum((unsigned char)*p) || *p == '_') {
            const char *q = p;
            while (q < end && (isalnum((unsigned char)*q) || *q == '_')) q++;
            size_t n = (size_t)(q - p);
            bool key = false;
            for (size_t i = 0; i < sizeof KEYS / sizeof *KEYS; i++) {
                key = key || (strlen(KEYS[i]) == n && memcmp(KEYS[i], p, n) == 0);
            }
            bool is_cv = (n == 5 && memcmp(p, "const", 5) == 0) || (n == 8 && memcmp(p, "volatile", 8) == 0);
            if (is_cv && depth == 0 && !type_seen) {
                sb_append(&cv, p, n);
            } else if (!key) {
                sb_append(&out, p, n);
                type_seen = type_seen || depth == 0;
            }
            p = q;
            continue;
        }
        if (depth == 0 && cv.len && (*p == '*' || *p == '&' || *p == ',')) {
            sb_puts(&out, sb_cstr(&cv));
            sb_free(&cv);
            memset(&cv, 0, sizeof cv);
        }
        if (*p == '<' || *p == '(') depth++;
        if (*p == '>' || *p == ')') depth--;
        if (*p == ',' && depth == 0) type_seen = false;
        if (*p != ' ') sb_putc(&out, *p);
        p++;
    }
    if (cv.len) sb_puts(&out, sb_cstr(&cv));
    sb_free(&cv);
    char *r = xstrdup(sb_cstr(&out));
    sb_free(&out);
    return r;
}

bool same_parameters(const char *a, const char *b) {
    char *pa = canonical_params(a), *pb = canonical_params(b);
    bool same = pa && pb && strcmp(pa, pb) == 0;
    free(pa);
    free(pb);
    return same;
}

/* The PDB procedure of one of our function symbols: by decorated name (publics, mangled), else by name among the
 * unit module's procedures (statics). `length`, then the parameter types, break ties between overloads. */
static const PdbFunc *find_pdb_func(Cmp *m, const CoffSymbol *s, u32 length, bool skip_taken, bool *ambiguous) {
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
        if (skip_taken && umap_get(&m->taken, f->va)) continue;
        n++;
        best = f;
        u32 expect = f->has_contrib ? f->contrib_size : f->size;
        if (expect == length) {
            nfit++;
            fit = f;
        }
    }
    if (n > 1 && nfit != 1) {
        /* static overloads of one size: the PDB gives no decorated name, but its signature names the parameters */
        char *full = undecorate_full(s->name);
        nfit = 0;
        for (size_t i = 0; i < m->mod_funcs.len; i++) {
            const PdbFunc *f = &t->funcs[m->mod_funcs.data[i]];
            if (*f->mangled && s->storage_class == COFF_CLASS_EXTERNAL) continue;
            if (!name_eq_nospace(f->name, und) || !same_parameters(full, f->sig)) continue;
            if (skip_taken && umap_get(&m->taken, f->va)) continue;
            nfit++;
            fit = f;
        }
        free(full);
    }
    free(und);
    if (n <= 1) return best;
    if (nfit == 1) return fit;
    *ambiguous = true;
    return NULL;
}

/* For a SHARED function whose kept copy lives in `owner`, a call to a module-local static helper (static inline
 * in a header) calls our module's copy while the target's kept copy calls `owner`'s copy of the same static (same
 * name, same defining header file and line). Returns `owner`'s copy, or NULL if no matching static exists there. */
static const PdbFunc *find_shared_static_callee(Cmp *m, const PdbModule *owner, const CoffSymbol *sym, u32 length,
                                                const PdbFunc *ours_f) {
    const PdbTables *t = &m->c->tabs;
    const PdbFunc *best = NULL, *fit = NULL;
    u32 n = 0, nfit = 0;
    if (ours_f) {
        if (ours_f->kind != PDB_LPROC || !*ours_f->file || !ours_f->line) return NULL;
        for (size_t i = 0; i < t->nfuncs; i++) {
            const PdbFunc *f = &t->funcs[i];
            if (f->mod != owner->mod || f->kind != PDB_LPROC) continue;
            if (!name_eq_nospace(f->name, ours_f->name)) continue;
            if (!*f->file || !str_ieq(f->file, ours_f->file) || f->line != ours_f->line) continue;
            n++;
            best = f;
            u32 expect = f->has_contrib ? f->contrib_size : f->size;
            if (expect == length) {
                nfit++;
                fit = f;
            }
        }
        return n == 1 ? best : (n > 1 && nfit == 1 ? fit : NULL);
    }
    /* our module has no PDB copy of this helper (e.g. discarded by the linker): allow a unique header lproc in
     * `owner` of the same name and size */
    char *und = undecorate_name(sym->name);
    for (size_t i = 0; i < t->nfuncs; i++) {
        const PdbFunc *f = &t->funcs[i];
        if (f->mod != owner->mod || f->kind != PDB_LPROC) continue;
        if (!name_eq_nospace(f->name, und)) continue;
        if (!*f->file || (*owner->source && str_ieq(f->file, owner->source))) continue;
        u32 expect = f->has_contrib ? f->contrib_size : f->size;
        if (expect != length) continue;
        n++;
        best = f;
    }
    free(und);
    return n == 1 ? best : NULL;
}

/* Where a compared item (a function, a global, a section) lies: in our object and in the target. */
typedef struct {
    int section;    /* our object section (1-based) */
    u32 sec_offset; /* the item's start in it */
    u32 va;         /* the item's address in the target */
    u32 hash_ours, hash_theirs;         /* source path hashes (translate_suffix) */
    u32 pch_hash_ours, pch_hash_theirs; /* PCH source path hashes when compiled with -Yu (0: none) */
    const PdbFunc *func;        /* the target procedure when comparing a function, else NULL */
    const PdbModule *owner;     /* the kept copy's module (for SHARED functions, differs from m->mod) */
    bool shared;
} Place;

/* Parses a VC9 function-local static name "?<local>@?<scope>?<enclosing>@..." into its local name and numeric
 * lexical scope (MSVC encoding: '0'..'9' -> 1..10; 'A'..'P'+ ending in '@' -> base-16). */
bool parse_local_static(const char *name, char **local_out, u32 *scope_out) {
    if (name[0] != '?') return false;
    const char *at = strchr(name + 1, '@');
    if (!at || at == name + 1 || at[1] != '?') return false;
    const char *p = at + 2;
    u32 scope = 0;
    if (*p >= '0' && *p <= '9') {
        scope = (u32)(*p - '0') + 1;
        p++;
    } else if (*p >= 'A' && *p <= 'P' && !str_prefix(p, "A0x")) {
        while (*p >= 'A' && *p <= 'P') {
            scope = scope * 16 + (u32)(*p - 'A');
            p++;
        }
        if (*p != '@') return false;
        p++;
    } else {
        return false;
    }
    if (*p != '?') return false;
    if (local_out) *local_out = xstrndup(name + 1, (size_t)(at - (name + 1)));
    if (scope_out) *scope_out = scope;
    return true;
}

/* Extracts the enclosing function's undecorated text from `<enclosing>'::`<scope>'::<local> inside `und`
 * (matching nested backtick/quote pairs such as `anonymous namespace'). NULL if not in that form. */
static char *extract_quoted_enclosing(const char *und, const char *local, u32 scope) {
    char *needle = xprintf("'::`%u'::%s", scope, local);
    size_t nlen = strlen(needle);
    const char *hit = NULL;
    for (const char *p = und; (p = strstr(p, needle)) != NULL; p++) {
        char after = p[nlen];
        if (after == 0 || after == '[' || after == ' ' || after == '(') {
            hit = p;
            break;
        }
    }
    free(needle);
    if (!hit) return NULL;
    int depth = 1;
    const char *q = hit;
    while (q > und) {
        q--;
        if (*q == '\'') {
            depth++;
        } else if (*q == '`') {
            if (--depth == 0) return xstrndup(q + 1, (size_t)(hit - (q + 1)));
        }
    }
    return NULL;
}

static char *local_static_enclosing(const char *sym_name, const char *local, u32 scope) {
    char *full = undecorate_full(sym_name);
    char *enc = extract_quoted_enclosing(full, local, scope);
    free(full);
    return enc;
}

/* Whether function-local static `sym_name` belongs to PDB procedure `f`. Uses undecorated forms so MSVC
 * name/type back-references (which shift inside local statics) resolve cleanly. */
static bool local_static_matches_func(const char *sym_name, const char *enclosing_full, const char *local, u32 scope,
                                      const PdbFunc *f) {
    if (*f->mangled) {
        if (enclosing_full) {
            char *uf = undecorate_full(f->mangled);
            bool yes = strcmp(enclosing_full, uf) == 0;
            free(uf);
            if (yes) return true;
        }
        return strstr(sym_name, f->mangled + 1) != NULL;
    }
    char *und = undecorate_name(sym_name);
    char *enc = extract_quoted_enclosing(und, local, scope);
    bool yes = enc ? name_eq_nospace(enc, f->name) : false;
    free(enc);
    free(und);
    return yes;
}

typedef struct {
    u32 scope;
    const char *name;
} ScopeSym;

static int cmp_scope_sym(const void *a, const void *b) {
    const ScopeSym *x = a, *y = b;
    if (x->scope != y->scope) return x->scope < y->scope ? -1 : 1;
    return strcmp(x->name, y->name);
}

/* Resolves a function-local static symbol by pairing our object's statics of that name in the enclosing procedure
 * (ordered by MSVC lexical scope number) against the PDB's S_LDATA32 records (in locals.tsv declaration order,
 * falling back to globals.tsv when locals.tsv is absent).
 * Returns: 1 resolved (*addr set), -1 wrong count/pairing (*wrong_detail set), 0 not a PDB local static. */
static int resolve_local_static(Cmp *m, const Place *fr, const CoffSymbol *s, u32 *addr, char **wrong_detail) {
    char *local = NULL;
    u32 scope = 0;
    if (!parse_local_static(s->name, &local, &scope)) return 0;
    char *enc = local_static_enclosing(s->name, local, scope);
    const PdbTables *t = &m->c->tabs;
    const PdbFunc *owner = NULL;
    if (fr->func && local_static_matches_func(s->name, enc, local, scope, fr->func)) {
        owner = fr->func;
    } else {
        u32 n = 0;
        for (size_t i = 0; i < m->mod_funcs.len; i++) {
            const PdbFunc *f = &t->funcs[m->mod_funcs.data[i]];
            if (f->kind == PDB_THUNK) continue;
            if (!local_static_matches_func(s->name, enc, local, scope, f)) continue;
            owner = f;
            n++;
        }
        if (n != 1) owner = NULL;
    }
    if (!owner) {
        free(enc);
        free(local);
        return 0;
    }
    U32Vec pdb_vas = {0};
    ctx_load_local_statics(m->c);
    const u64 *first = umap_get(&m->c->local_statics_first, owner->va);
    if (first) {
        for (size_t i = (size_t)*first; i < m->c->nlocal_statics && m->c->local_statics[i].func_va == owner->va; i++) {
            if (strcmp(m->c->local_statics[i].name, local) == 0) vec_push(&pdb_vas, m->c->local_statics[i].va);
        }
    }
    if (!pdb_vas.len && !m->c->nlocal_statics) {
        /* fallback when locals.tsv is absent (synthetic tests): globals.tsv rows for this procedure */
        for (size_t i = 0; i < t->nglobals; i++) {
            const PdbGlobal *g = &t->globals[i];
            if (g->has_func && g->func_va == owner->va && strcmp(g->name, local) == 0) vec_push(&pdb_vas, g->va);
        }
    }
    if (!pdb_vas.len) {
        vec_free(&pdb_vas);
        free(enc);
        free(local);
        return 0;
    }
    /* collect every distinct local static of `(owner, local)` in our object, sorted by lexical scope number */
    VEC(ScopeSym) ours = {0};
    for (u32 i = 0; i < m->obj->nsymbols; i++) {
        const CoffSymbol *os = &m->obj->symbols[i];
        if (os->is_aux || os->section <= 0 || os->section > m->obj->nsections || is_section_symbol(os)) continue;
        if (((os->type >> 4) & 3) == 2) continue;
        char *olocal = NULL;
        u32 oscope = 0;
        if (!parse_local_static(os->name, &olocal, &oscope)) continue;
        bool name_ok = strcmp(olocal, local) == 0;
        if (name_ok) {
            char *oenc = local_static_enclosing(os->name, olocal, oscope);
            bool same_fn = enc && oenc ? strcmp(enc, oenc) == 0
                                       : local_static_matches_func(os->name, oenc, olocal, oscope, owner);
            free(oenc);
            if (same_fn) {
                bool dup = false;
                for (size_t k = 0; k < ours.len; k++) {
                    if (ours.data[k].scope == oscope && strcmp(ours.data[k].name, os->name) == 0) {
                        dup = true;
                        break;
                    }
                }
                if (!dup) {
                    ScopeSym ss = {oscope, os->name};
                    vec_push(&ours, ss);
                }
            }
        }
        free(olocal);
    }
    if (ours.len > 1) qsort(ours.data, ours.len, sizeof *ours.data, cmp_scope_sym);
    int res = 0;
    if (ours.len != pdb_vas.len) {
        /* When the PDB omits an S_LDATA32 record inside one scope (e.g. CollapseTree_BottomUp: 12 assertion statics
         * in code, 11 ucIgnore records in PDB), verify a strict 1-to-1 bijection between our statics and the target's
         * DIR32 fields covering every PDB record plus unnamed slots in the same module contribution. */
        bool resolved_gap = false;
        if (ours.len > pdb_vas.len && fr->func && fr->func->va == owner->va && fr->section > 0 &&
            fr->section <= m->obj->nsections && m->c->have_pe) {
            const CoffSection *fsec = &m->obj->sections[fr->section - 1];
            const PdbContrib *c0 = pdbtab_contrib_containing(t, pdb_vas.data[0]);
            u32 *mapped = xcalloc(ours.len, sizeof *mapped);
            bool *has_map = xcalloc(ours.len, sizeof *has_map);
            bool ok = c0 != NULL;
            for (u16 ri = 0; ok && ri < fsec->nrelocs; ri++) {
                const CoffReloc *rel = &fsec->relocs[ri];
                if (rel->type != COFF_REL_I386_DIR32 || rel->offset < fr->sec_offset) continue;
                const CoffSymbol *rsym = coff_symbol(m->obj, rel->symbol);
                if (!rsym) continue;
                size_t idx = ours.len;
                for (size_t k = 0; k < ours.len; k++) {
                    if (strcmp(ours.data[k].name, rsym->name) == 0) {
                        idx = k;
                        break;
                    }
                }
                if (idx == ours.len) continue;
                u32 place = fr->va + (rel->offset - fr->sec_offset);
                u32 field = 0;
                if (!pe_reloc_at(&m->c->relocs, place - m->c->pe.image_base) || !pe_read_u32(&m->c->pe, place, &field)) {
                    ok = false;
                    break;
                }
                u32 addend = rel->offset + 4 <= fsec->raw_size ? rd32(fsec->data + rel->offset) : 0;
                u32 tva = field - addend;
                if (has_map[idx] && mapped[idx] != tva) {
                    ok = false;
                    break;
                }
                has_map[idx] = true;
                mapped[idx] = tva;
            }
            /* Every static in ours must map to a distinct VA, covering all pdb_vas, with gaps unnamed in same mod. */
            for (size_t k = 0; ok && k < ours.len; k++) {
                if (!has_map[k]) ok = false;
                for (size_t j = k + 1; ok && j < ours.len; j++) {
                    if (mapped[k] == mapped[j]) ok = false;
                }
            }
            for (size_t p = 0; ok && p < pdb_vas.len; p++) {
                bool hit = false;
                for (size_t k = 0; k < ours.len; k++) {
                    if (mapped[k] == pdb_vas.data[p]) {
                        hit = true;
                        break;
                    }
                }
                if (!hit) ok = false;
            }
            for (size_t k = 0; ok && k < ours.len; k++) {
                bool in_pdb = false;
                for (size_t p = 0; p < pdb_vas.len; p++) {
                    if (mapped[k] == pdb_vas.data[p]) {
                        in_pdb = true;
                        break;
                    }
                }
                if (!in_pdb) {
                    const PdbGlobal *pg = pdbtab_global_at(t, mapped[k]);
                    const PdbContrib *ck = pdbtab_contrib_containing(t, mapped[k]);
                    if ((pg && *pg->name) || !ck || ck->mod != c0->mod) ok = false;
                }
            }
            if (ok) {
                for (size_t k = 0; k < ours.len; k++) {
                    if (ours.data[k].scope == scope && strcmp(ours.data[k].name, s->name) == 0) {
                        *addr = mapped[k];
                        res = 1;
                        resolved_gap = true;
                        break;
                    }
                }
            }
            free(mapped);
            free(has_map);
        }
        if (!resolved_gap) {
            *wrong_detail = xprintf("ours has %zu local static%s named %s in %s, the PDB has %zu", ours.len,
                                    ours.len == 1 ? "" : "s", local, owner->name, pdb_vas.len);
            res = -1;
        }
    } else {
        for (size_t k = 0; k < ours.len; k++) {
            if (ours.data[k].scope == scope && strcmp(ours.data[k].name, s->name) == 0) {
                *addr = pdb_vas.data[k];
                res = 1;
                break;
            }
        }
    }
    vec_free(&ours);
    vec_free(&pdb_vas);
    free(enc);
    free(local);
    return res;
}

/* A VC9 function-local static guard variable name: "$S" followed by digits ("$S1", "$S4", ...). */
static bool is_guard_name(const char *s) {
    if (s[0] != '$' || s[1] != 'S' || s[2] < '0' || s[2] > '9') return false;
    for (const char *p = s + 2; *p; p++) {
        if (*p < '0' || *p > '9') return false;
    }
    return true;
}

/* Whether a decorated symbol is a function-local static guard variable ("?$S1@?1??Func@..."). When `guard_out` is
 * non-NULL, receives the allocated bare name ("$S1"). */
static bool parse_guard_symbol(const char *sym_name, char **guard_out) {
    char *local = NULL;
    if (!parse_local_static(sym_name, &local, NULL)) return false;
    if (!is_guard_name(local)) {
        free(local);
        return false;
    }
    if (guard_out) *guard_out = local;
    else free(local);
    return true;
}

/* The address of one of our data symbols in the target, by name: publics, function-local statics (including their
 * module-scope $S<n> guard words), then the module's globals. Returns: 1 resolved, -1 definitely wrong
 * (*wrong_detail set), 0 unresolved. */
static int data_address(Cmp *m, const Place *fr, const CoffSymbol *s, const char *public_name, u32 *addr,
                        char **wrong_detail) {
    const PdbTables *t = &m->c->tabs;
    const PdbPublic *pub = pdbtab_public(t, public_name);
    if (pub) {
        *addr = pub->va;
        return 1;
    }
    if (s->section == 0) return 0;
    int lres = resolve_local_static(m, fr, s, addr, wrong_detail);
    if (lres != 0) return lres;
    char *guard = NULL;
    char *und = parse_guard_symbol(s->name, &guard) ? NULL : undecorate_name(s->name);
    const char *lookup = guard ? guard : und;
    const PdbGlobal *found = NULL;
    u32 n = 0;
    for (size_t i = 0; i < m->mod_globals.len; i++) {
        const PdbGlobal *g = &t->globals[m->mod_globals.data[i]];
        if (g->has_func || !name_eq_nospace(g->name, lookup)) continue;
        found = g;
        n++;
    }
    free(guard);
    free(und);
    if (n == 1) {
        *addr = found->va;
        return 1;
    }
    return 0;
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

/* An uninitialised datum whose name finds no record in the PDB (a function-local static of an extern "C" function, or
 * one the PDB leaves out): it has no content to compare, but its place proves it. The target's
 * field must point at that offset of the .bss contribution of the function's own module, which must have our section's
 * size, and a record the PDB has there must be that static of that function. */
static RefState compare_bss_place(Cmp *m, const Place *fr, int secno, u32 start, u32 exe_addr, char **detail) {
    const PdbTables *t = &m->c->tabs;
    const CoffSection *sec = &m->obj->sections[secno - 1];
    const PdbContrib *fc = pdbtab_contrib_containing(t, fr->va);
    const PdbContrib *bc = pdbtab_contrib_containing(t, exe_addr);
    if (!fc || !bc || bc->mod != fc->mod || !(bc->characteristics & COFF_SCN_CNT_UNINIT_DATA)) {
        *detail = xprintf("%s+0x%X: uninitialised data with no PDB name, and the target's 0x%08X is not in the "
                          "module's uninitialised data",
                          sec->name, start, exe_addr);
        return REF_UNRESOLVED;
    }
    if (bc->size != sec->raw_size) {
        *detail = xprintf("%s+0x%X: uninitialised data with no PDB name (our section has %u bytes, the module's %u)",
                          sec->name, start, sec->raw_size, bc->size);
        return REF_UNRESOLVED;
    }
    if (bc->va + start != exe_addr) {
        *detail = xprintf("%s: ours is at +0x%X, the target's at +0x%X", sec->name, start, exe_addr - bc->va);
        return REF_WRONG;
    }
    const PdbGlobal *g = pdbtab_global_at(t, exe_addr);
    if (!g || !*g->name) return REF_OK;
    for (u32 i = 0; i < m->obj->nsymbols; i++) {
        const CoffSymbol *s = &m->obj->symbols[i];
        char *local = NULL;
        if (s->is_aux || s->section != secno || s->value != start || is_section_symbol(s)) continue;
        if (!parse_local_static(s->name, &local, NULL)) continue;
        /* a guard word's number is the object's counter: its place is right, and the relocation CRC compares the name */
        bool same = (g->has_func && g->func_va == fr->va && strcmp(local, g->name) == 0) ||
                    (is_guard_name(local) && is_guard_name(g->name));
        free(local);
        if (same) return REF_OK;
    }
    *detail = xprintf("%s+0x%X: the PDB has %s there", sec->name, start, g->name);
    return REF_WRONG;
}

/* ---- one relocation -------------------------------------------------------------------------------------------- */

static void set_detail(RelocCheck *rc, RefState st, char *detail) {
    rc->state = st;
    free(rc->detail);
    rc->detail = detail;
}

/* theirs: our symbol's name as the original object had it (translate_suffix), or NULL */
static void check_reloc_as(Cmp *m, const Place *fr, const CoffReloc *rel, RelocCheck *rc, const char *theirs) {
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

    /* a label or the section itself: the same offset in the target's copy; a recursive call (or address-of) to the
     * section's own function symbol goes through its incremental-link thunk in the target */
    if (sym->section == fr->section) {
        u32 ours = fr->va + sym->value - fr->sec_offset;
        rc->ours = ours;
        rc->has_ours = true;
        if (is_function_symbol(sym)) {
            if (target_raw == ours || followed == ours || followed == pdbtab_follow_thunks(&c->tabs, ours)) {
                rc->target = ours;
                return;
            }
            char *want = name_target(c, ours), *got = name_target(c, followed);
            set_detail(rc, REF_WRONG,
                       xprintf("+0x%X: ours %s (%s), the target's %s", rc->offset, sym->name, want, got));
            free(want);
            free(got);
            return;
        }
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
            RefState st = dsec->data ? compare_content(m, sym->section, start, exe_at, &detail)
                                     : compare_bss_place(m, fr, sym->section, start, exe_at, &detail);
            set_detail(rc, st, detail);
            return;
        }
        if (is_code_section(dsec) && is_function_symbol(sym)) {
            bool ambiguous = false;
            u32 flen = symbol_end(m->obj, sym->section, sym->value) - sym->value;
            const PdbFunc *f = find_pdb_func(m, sym, flen, false, &ambiguous);
            if (fr->shared && fr->owner && sym->storage_class == COFF_CLASS_STATIC) {
                const PdbFunc *kept = find_shared_static_callee(m, fr->owner, sym, flen, f);
                if (kept) f = kept;
            }
            if (f) {
                ours = f->va;
                known = true;
            }
        } else {
            char *wrong_detail = NULL;
            int dres = data_address(m, fr, sym, theirs ? theirs : sym->name, &ours, &wrong_detail);
            if (dres < 0) {
                rc->target = target_raw;
                set_detail(rc, REF_WRONG, xprintf("+0x%X %s: %s", rc->offset, sym->name, wrong_detail));
                free(wrong_detail);
                return;
            }
            known = dres > 0;
            /* a function-local static with initialised data belongs to the function: its content too (-ZI's
             * __LINE__Var holds the function's first line) */
            if (known && sym->name[0] == '?' && strstr(sym->name, "@?") && dsec->data && target_raw == ours) {
                char *detail = NULL;
                if (compare_content(m, sym->section, sym->value, ours, &detail) != REF_OK) {
                    rc->target = target_raw;
                    rc->ours = ours;
                    rc->has_ours = true;
                    if (str_prefix(sym->name, "?__LINE__Var@") && sym->value + 4 <= dsec->raw_size) {
                        i32 l1 = (i32)rd32(dsec->data + sym->value);
                        u32 tval = 0;
                        if (pe_read_u32(&c->pe, ours, &tval)) {
                            i32 l2 = (i32)tval;
                            set_detail(rc, REF_WRONG,
                                       xprintf("+0x%X __LINE__Var: ours line %d, the target's line %d (delta %+d)",
                                               rc->offset, l1, l2, l2 - l1));
                            free(detail);
                            return;
                        }
                    }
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
            RefState st = dsec->data
                              ? compare_content(m, sym->section, sym->value, target_raw, &detail)
                              : compare_bss_place(m, fr, sym->section, sym->value, target_raw, &detail);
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

static void check_reloc(Cmp *m, const Place *fr, const CoffReloc *rel, RelocCheck *rc) {
    const CoffSymbol *sym = coff_symbol(m->obj, rel->symbol);
    char *theirs = sym ? translate_suffix_any(sym->name, fr->hash_ours, fr->hash_theirs, fr->pch_hash_ours,
                                              fr->pch_hash_theirs)
                       : NULL;
    check_reloc_as(m, fr, rel, rc, theirs);
    free(theirs);
}

/* ---- the linked value of a relocated field (the gate) ---------------------------------------------------------- */

/* The thunk through which the target reaches procedure f: its only one; when it has several, `raw` (the target's
 * field's referent) if that is one of them, else the first; f itself when it has none. */
static u32 ilt_entry(Ctx *c, u32 f, u32 raw) {
    const u64 *n = umap_get(&c->ilt_count, f);
    if (!n) return f;
    const u64 *first = umap_get(&c->ilt_first, f);
    if (*n > 1) {
        const PdbThunk *th = pdbtab_thunk_at(&c->tabs, raw);
        if (th && th->target == f) return raw;
    }
    return (u32)*first;
}

bool reloc_linked_value(Ctx *c, const Coff *obj, int secno, u32 sec_offset, u32 va, const RelocCheck *rc,
                        u32 *out) {
    const CoffSection *sec = &obj->sections[secno - 1];
    u32 at = sec_offset + rc->offset;
    if (rc->state != REF_OK) return err_set("+0x%X %s: the referent is not right", rc->offset, rc->sym);
    if (rc->type != COFF_REL_I386_DIR32 && rc->type != COFF_REL_I386_REL32) {
        return err_set("+0x%X %s: a %s relocation", rc->offset, rc->sym, coff_reloc_type_name(rc->type));
    }
    if (!sec->data || at + 4 > sec->raw_size) return err_set("+0x%X: the field is outside the section", rc->offset);
    u32 addend = rd32(sec->data + at);
    u32 place = va + rc->offset;
    const CoffSymbol *sym = coff_symbol(obj, rc->sym_index);
    if (!sym) return err_set("+0x%X: relocation symbol %u is not a symbol", rc->offset, rc->sym_index);
    u32 field = 0, s = 0;
    if (!pe_read_u32(&c->pe, place, &field)) return err_set("+0x%X: the target's field is not file-backed", rc->offset);
    u32 raw = rc->type == COFF_REL_I386_DIR32 ? field - addend : place + 4 + field - addend;
    if (rc->content) {
        /* compiler-generated data, placed where the target has the same content: for a section symbol the
         * referent found is the section's start plus the addend */
        s = is_section_symbol(sym) && sym->section != secno ? rc->target - addend : rc->target;
    } else if (rc->has_ours) {
        s = rc->ours;
        /* procedures and thunks (including import thunks like _purecall, _memset, _memcmp, _strlen, and
         * self-recursive calls to the section's own function symbol) go through the incremental-link thunk table
         * when the target has an ILT entry for them */
        const PdbFunc *f = (sym->section != secno || is_function_symbol(sym)) ? pdbtab_func_at(&c->tabs, s) : NULL;
        if (f && f->kind != PDB_OTHER) s = ilt_entry(c, s, raw);
    } else if (str_prefix(sym->name, "__imp_")) {
        u32 n = 0;
        for (size_t i = 0; i < c->nimports; i++) {
            if (!import_matches(sym->name, &c->imports[i])) continue;
            s = c->pe.image_base + c->imports[i].iat_rva;
            n++;
        }
        if (n != 1) return err_set("+0x%X %s: %u imports have that name", rc->offset, sym->name, n);
    } else {
        return err_set("+0x%X %s: no address for the referent", rc->offset, sym->name);
    }
    *out = rc->type == COFF_REL_I386_DIR32 ? s + addend : s + addend - (place + 4);
    return true;
}

/* ---- one range of the object against the target -------------------------------------------------------------- */

typedef struct {
    RelocCheck *relocs; /* the relocations inside the range (owned by the caller once done) */
    size_t nrelocs;
    u8 *mask;           /* len bytes: 1 on a relocated field */
    u32 ndiff, first_diff;
    u32 extra_addr, first_extra; /* base relocations of the target where ours has no DIR32 field */
    u32 wrong, unresolved;
    const RelocCheck *first_wrong, *first_unres;
} RangeCheck;

/* Our bytes [pl->sec_offset, + len) against the target's at pl->va: the bytes outside relocated fields (over
 * cmp_len; none when ours or theirs is NULL), each relocation's referent, the target's base relocations. */
static void check_range(Cmp *m, const Place *pl, u32 len, const u8 *theirs, u32 cmp_len, RangeCheck *k) {
    Ctx *c = m->c;
    const CoffSection *sec = &m->obj->sections[pl->section - 1];
    const u8 *ours = sec->data ? sec->data + pl->sec_offset : NULL;
    memset(k, 0, sizeof *k);
    k->mask = xcalloc(len ? len : 1, 1);
    u8 *dir32 = xcalloc(len ? len : 1, 1);
    VEC(RelocCheck) checks = {0};
    for (u16 i = 0; i < sec->nrelocs; i++) {
        const CoffReloc *r = &sec->relocs[i];
        if (r->offset < pl->sec_offset || r->offset >= pl->sec_offset + len) continue;
        u32 off = r->offset - pl->sec_offset;
        u32 width = r->type == COFF_REL_I386_DIR16 || r->type == COFF_REL_I386_REL16 ||
                            r->type == COFF_REL_I386_SECTION
                        ? 2
                        : r->type == COFF_REL_I386_SECREL7 ? 1 : 4;
        for (u32 b = 0; b < width && off + b < len; b++) k->mask[off + b] = 1;
        if (r->type == COFF_REL_I386_DIR32) dir32[off] = 1;
        RelocCheck *rc = vec_push_zero(&checks);
        check_reloc(m, pl, r, rc);
    }
    k->relocs = checks.data;
    k->nrelocs = checks.len;
    for (u32 i = 0; ours && theirs && i < cmp_len; i++) {
        if (!k->mask[i] && ours[i] != theirs[i]) {
            if (!k->ndiff) k->first_diff = i;
            k->ndiff++;
        }
    }
    u32 rva = pl->va - c->pe.image_base;
    for (size_t b = pe_reloc_lower_bound(&c->relocs, rva); b < c->relocs.count && c->relocs.rvas[b] < rva + cmp_len;
         b++) {
        u32 off = c->relocs.rvas[b] - rva;
        if (!dir32[off]) {
            if (!k->extra_addr) k->first_extra = off;
            k->extra_addr++;
        }
    }
    for (size_t i = 0; i < k->nrelocs; i++) {
        if (k->relocs[i].state == REF_WRONG) {
            if (!k->wrong) k->first_wrong = &k->relocs[i];
            k->wrong++;
        } else if (k->relocs[i].state == REF_UNRESOLVED) {
            if (!k->unresolved) k->first_unres = &k->relocs[i];
            k->unresolved++;
        }
    }
    free(dir32);
}

/* The status of a byte-equal range: REFERENT, MATCH? or MATCH (detail: why not MATCH). */
static Status referent_status(const RangeCheck *k, char **detail) {
    if (k->wrong || k->extra_addr) {
        char more[48] = "";
        if (k->wrong + k->extra_addr > 1) snprintf(more, sizeof more, " (and %u more)", k->wrong + k->extra_addr - 1);
        *detail = k->first_wrong ? xprintf("%s%s", k->first_wrong->detail, more)
                                 : xprintf("+0x%X: the target has an address here, ours a constant%s", k->first_extra,
                                           more);
        return ST_REFERENT;
    }
    if (k->unresolved) {
        char more[48] = "";
        if (k->unresolved > 1) snprintf(more, sizeof more, " (and %u more)", k->unresolved - 1);
        *detail = xprintf("%s%s", k->first_unres->detail, more);
        return ST_MATCHQ;
    }
    return ST_MATCH;
}

/* The contribution's CRCs (docs/match.md) of a byte-equal object section that is the whole contribution: CRC with
 * the detail when one differs, else the status unchanged. */
static Status crc_status(Cmp *m, int secno, const Place *pl, const PdbContrib *pc, Status st, char **detail) {
    const CoffSection *sec = &m->obj->sections[secno - 1];
    if (!crc_variant_known || (st != ST_MATCH && st != ST_MATCHQ) || !pc || !pc->has_crc || !sec->data ||
        pc->size != sec->raw_size) {
        return st;
    }
    u32 dcrc = contrib_data_crc(sec->data, sec->raw_size);
    if (dcrc != pc->data_crc) {
        free(*detail);
        *detail = xprintf("data CRC 0x%08X, the target's 0x%08X: an addend or other relocated field differs", dcrc,
                          pc->data_crc);
        return ST_CRC;
    }
    /* the check needs cl's own CRC of our section and the model giving it (docs/match.md) */
    if (contrib_reloc_crc_comparable(m->obj, secno)) {
        u32 rcrc = contrib_reloc_crc_original_ex(m->c, m->obj, secno, pl->va, pl->hash_ours, pl->hash_theirs,
                                                 pl->pch_hash_ours, pl->pch_hash_theirs);
        if (rcrc != pc->reloc_crc) {
            free(*detail);
            *detail = xprintf("relocation CRC 0x%08X, the target's 0x%08X: a relocation's symbol name, offset or type "
                              "differs",
                              rcrc, pc->reloc_crc);
            return ST_CRC;
        }
    }
    return st;
}

/* ---- temporary-layout DIFF detection (VC9 -ZI $T mod-1024 wrap) ------------------------------------------------ */

typedef struct {
    u16 base;
    i32 ours_disp;
    i32 target_disp;
    u32 op_size;
} TempMove;

typedef struct {
    u16 base;
    i32 disp;
} TempSlot;

static bool is_temp_base_disp(u16 base, i64 disp, bool has_ebx_frame) {
    if (base == X86_REG_EBP) return disp < 0 && disp >= (i64)INT32_MIN;
    if (base == X86_REG_ESP) return disp >= 0 && disp <= (i64)INT32_MAX;
    if (has_ebx_frame && base == X86_REG_EBX) return disp >= (i64)INT32_MIN && disp <= (i64)INT32_MAX;
    return false;
}

static bool is_rtc_frame_lea(const X86Insn *in, bool has_ebx_frame) {
    return in->id == X86_INS_LEA && in->op_count == 2 && in->ops[0].kind == X86OP_REG &&
           in->ops[0].reg == X86_REG_EDI && in->ops[1].kind == X86OP_MEM &&
           (in->ops[1].base == X86_REG_EBP || (has_ebx_frame && in->ops[1].base == X86_REG_EBX));
}

static bool is_ebx_reg(u16 reg) {
    return reg == X86_REG_EBX || reg == X86_REG_BX || reg == X86_REG_BL || reg == X86_REG_BH;
}

/* True when the function prologue establishes `ebx` as a stack-aligned frame pointer (`mov ebx, esp` +
 * `and esp/ebx, -N`) and never overwrites `ebx` in the body. */
static bool detect_ebx_frame(Ctx *c, const u8 *code, u32 code_len, u32 va) {
    bool saw_mov_ebx_esp = false, saw_align = false;
    for (u32 off = 0; off < code_len;) {
        X86Insn in;
        if (!dis_one_x86(c->dis, code + off, code_len - off, va + off, &in)) break;
        if (off < 0x24) {
            if (in.id == X86_INS_MOV && in.op_count == 2 && in.ops[0].kind == X86OP_REG &&
                in.ops[0].reg == X86_REG_EBX && in.ops[1].kind == X86OP_REG && in.ops[1].reg == X86_REG_ESP) {
                saw_mov_ebx_esp = true;
                off += in.size;
                continue;
            }
            if (in.id == X86_INS_AND && in.op_count == 2 && in.ops[0].kind == X86OP_REG &&
                (in.ops[0].reg == X86_REG_ESP || in.ops[0].reg == X86_REG_EBX) && in.ops[1].kind == X86OP_IMM &&
                (i32)in.ops[1].imm < 0 && ((u32)in.ops[1].imm & 7u) == 0) {
                saw_align = true;
                off += in.size;
                continue;
            }
        }
        if (saw_mov_ebx_esp && in.op_count >= 1 && in.ops[0].kind == X86OP_REG && is_ebx_reg(in.ops[0].reg) &&
            in.id != X86_INS_POP && in.id != X86_INS_PUSH && in.id != X86_INS_CMP && in.id != X86_INS_TEST) {
            return false;
        }
        off += in.size;
    }
    return saw_mov_ebx_esp && saw_align;
}

static int find_single_mem_op(const X86Insn *in) {
    int idx = -1;
    for (u8 k = 0; k < in->op_count; k++) {
        if (in->ops[k].kind != X86OP_MEM) continue;
        if (idx >= 0) return -1;
        idx = (int)k;
    }
    return idx;
}

static bool overlaps_named_local(Ctx *c, u32 func_va, u16 base, i32 disp, u32 op_size) {
    const u64 *first = umap_get(&c->frame_locals_first, func_va);
    if (!first) return false;
    i64 a0 = disp;
    i64 a1 = (i64)disp + (op_size ? op_size : 1);
    for (size_t i = (size_t)*first; i < c->nframe_locals && c->frame_locals[i].func_va == func_va; i++) {
        const FrameLocal *fl = &c->frame_locals[i];
        if (fl->reg != base) continue;
        i64 b0 = fl->offset;
        i64 b1 = (i64)fl->offset + fl->size;
        if (a0 < b1 && b0 < a1) return true;
    }
    return false;
}

static bool bytes_differ_only_in(const u8 *a, const u8 *b, const u8 *mask, u32 off, u8 size, u8 field_off,
                                 u8 field_size) {
    if (!field_size || field_off + field_size > size) return false;
    for (u8 i = 0; i < size; i++) {
        bool in_field = i >= field_off && i < field_off + field_size;
        if (in_field) {
            if (mask && mask[off + i]) return false;
        } else if ((!mask || !mask[off + i]) && a[off + i] != b[off + i]) {
            return false;
        }
    }
    return true;
}

bool check_temp_layout_diff(Ctx *c, const Coff *obj, const FuncResult *f, const u8 *ours, const u8 *theirs,
                            const u8 *mask, u32 len, u32 *nslots_out, i32 *frame_delta_out, TempSlotMap **maps_out,
                            size_t *nmaps_out) {
    if (nslots_out) *nslots_out = 0;
    if (frame_delta_out) *frame_delta_out = 0;
    if (maps_out) *maps_out = NULL;
    if (nmaps_out) *nmaps_out = 0;
    if (!c->dis || !ours || !theirs || !len) return false;
    u32 ocode = func_code_length_ours(obj, f);
    u32 tcode = func_code_length_target(c, f);
    if (ocode != tcode || ocode > len) return false;
    /* trailing data after code (RTC frame descriptors, jump tables) must match outside relocations */
    for (u32 i = ocode; i < len; i++) {
        if ((!mask || !mask[i]) && ours[i] != theirs[i]) return false;
    }
    bool has_ebx_frame = detect_ebx_frame(c, ours, ocode, f->va) && detect_ebx_frame(c, theirs, ocode, f->va);
    VEC(TempMove) moves = {0};
    VEC(TempSlot) unchanged = {0};
    bool have_frame_shift = false;
    i64 frame_ours = 0, frame_target = 0;
    bool ok = true;
    for (u32 off = 0; off < ocode;) {
        X86Insn io, it;
        if (!dis_one_x86(c->dis, ours + off, ocode - off, f->va + off, &io) ||
            !dis_one_x86(c->dis, theirs + off, ocode - off, f->va + off, &it) || io.size != it.size) {
            ok = false;
            break;
        }
        bool any_diff = false;
        for (u8 b = 0; b < io.size; b++) {
            if ((!mask || !mask[off + b]) && ours[off + b] != theirs[off + b]) {
                any_diff = true;
                break;
            }
        }
        if (!any_diff) {
            if (!is_rtc_frame_lea(&io, has_ebx_frame)) {
                int mi = find_single_mem_op(&io);
                if (mi >= 0 && io.disp_size > 0 && io.disp_offset + io.disp_size <= io.size) {
                    bool rel_disp = false;
                    for (u8 b = 0; b < io.disp_size; b++) {
                        if (mask && mask[off + io.disp_offset + b]) rel_disp = true;
                    }
                    if (!rel_disp && is_temp_base_disp(io.ops[mi].base, io.ops[mi].disp, has_ebx_frame)) {
                        TempSlot ts = {io.ops[mi].base, (i32)io.ops[mi].disp};
                        bool seen = false;
                        for (size_t u = 0; u < unchanged.len; u++) {
                            if (unchanged.data[u].base == ts.base && unchanged.data[u].disp == ts.disp) {
                                seen = true;
                                break;
                            }
                        }
                        if (!seen) vec_push(&unchanged, ts);
                    }
                }
            }
            off += io.size;
            continue;
        }
        if (io.id != it.id || io.op_count != it.op_count || memcmp(io.prefix, it.prefix, 4) != 0) {
            ok = false;
            break;
        }
        /* Small (<=16 byte) frame alignment shift in VC9 -RTC1 prologue/epilogue when 16-byte aligned temps wrap
         * across 4-byte temps: sub esp, F / mov eax, F (__chkstk) / lea edi, [ebp-F] / mov ecx, F/4 / add esp, F. */
        if (io.imm_size == 4 && io.imm_size == it.imm_size && io.imm_offset == it.imm_offset &&
            bytes_differ_only_in(ours, theirs, mask, off, io.size, io.imm_offset, io.imm_size) && io.op_count == 2 &&
            io.ops[0].kind == X86OP_REG && it.ops[0].kind == X86OP_REG && io.ops[0].reg == it.ops[0].reg &&
            io.ops[1].kind == X86OP_IMM && it.ops[1].kind == X86OP_IMM) {
            i64 vo = io.ops[1].imm, vt = it.ops[1].imm;
            bool is_sub = io.id == X86_INS_SUB && io.ops[0].reg == X86_REG_ESP;
            bool is_chkstk_eax = io.id == X86_INS_MOV && io.ops[0].reg == X86_REG_EAX && off < 0x30;
            bool is_stosd_ecx = io.id == X86_INS_MOV && io.ops[0].reg == X86_REG_ECX && off < 0x40;
            bool is_epilogue_add = io.id == X86_INS_ADD && io.ops[0].reg == X86_REG_ESP;
            if ((is_sub || is_chkstk_eax) && vo > 0 && vt > 0 && (vo & 3) == 0 && (vt & 3) == 0 &&
                llabs(vo - vt) <= 16) {
                if (!have_frame_shift) {
                    have_frame_shift = true;
                    frame_ours = vo;
                    frame_target = vt;
                } else if (frame_ours != vo || frame_target != vt) {
                    ok = false;
                    break;
                }
                off += io.size;
                continue;
            }
            if (is_stosd_ecx && have_frame_shift && vo * 4 == frame_ours && vt * 4 == frame_target) {
                off += io.size;
                continue;
            }
            if (is_epilogue_add && have_frame_shift && vo == frame_ours && vt == frame_target) {
                off += io.size;
                continue;
            }
            ok = false;
            break;
        }
        if (io.disp_size == 0 || io.disp_size != it.disp_size || io.disp_offset != it.disp_offset ||
            !bytes_differ_only_in(ours, theirs, mask, off, io.size, io.disp_offset, io.disp_size)) {
            ok = false;
            break;
        }
        if (is_rtc_frame_lea(&io, has_ebx_frame) && is_rtc_frame_lea(&it, has_ebx_frame) && have_frame_shift &&
            -io.ops[1].disp == frame_ours && -it.ops[1].disp == frame_target) {
            off += io.size;
            continue;
        }
        int mo = find_single_mem_op(&io), mt = find_single_mem_op(&it);
        if (mo < 0 || mo != mt) {
            ok = false;
            break;
        }
        const X86Op *oo = &io.ops[mo], *ot = &it.ops[mt];
        if (oo->seg != ot->seg || oo->base != ot->base || oo->index != ot->index || oo->scale != ot->scale ||
            oo->size != ot->size || oo->disp == ot->disp || !is_temp_base_disp(oo->base, oo->disp, has_ebx_frame) ||
            !is_temp_base_disp(ot->base, ot->disp, has_ebx_frame)) {
            ok = false;
            break;
        }
        i32 od = (i32)oo->disp, td = (i32)ot->disp;
        u32 opsz = oo->size ? oo->size : 1;
        bool matched = false;
        for (size_t i = 0; i < moves.len; i++) {
            TempMove *mv = &moves.data[i];
            if (mv->base == oo->base && mv->ours_disp == od) {
                if (mv->target_disp != td) {
                    ok = false;
                    break;
                }
                if (opsz > mv->op_size) mv->op_size = opsz;
                matched = true;
                break;
            }
            if (mv->base == oo->base && mv->target_disp == td) {
                ok = false; /* two different ours slots mapped to the same target slot */
                break;
            }
        }
        if (!ok) break;
        if (!matched) {
            TempMove mv = {oo->base, od, td, opsz};
            vec_push(&moves, mv);
        }
        off += io.size;
    }
    if (ok && !moves.len) ok = false;
    /* moved slots must not collide with any unchanged slot of the function */
    for (size_t i = 0; ok && i < moves.len; i++) {
        for (size_t u = 0; u < unchanged.len; u++) {
            if (unchanged.data[u].base != moves.data[i].base) continue;
            if (unchanged.data[u].disp == moves.data[i].ours_disp ||
                unchanged.data[u].disp == moves.data[i].target_disp) {
                ok = false;
                break;
            }
        }
    }
    /* neither side's moved displacement may overlap any PDB named local of this procedure */
    if (ok && f->pdb) {
        ctx_load_frame_locals(c);
        for (size_t i = 0; i < moves.len; i++) {
            const TempMove *mv = &moves.data[i];
            if (overlaps_named_local(c, f->va, mv->base, mv->ours_disp, mv->op_size) ||
                overlaps_named_local(c, f->va, mv->base, mv->target_disp, mv->op_size)) {
                ok = false;
                break;
            }
        }
    }
    if (ok) {
        if (nslots_out) *nslots_out = (u32)moves.len;
        if (frame_delta_out) *frame_delta_out = have_frame_shift ? (i32)(frame_target - frame_ours) : 0;
        if (maps_out && nmaps_out) {
            TempSlotMap *out = xmalloc(moves.len * sizeof *out);
            for (size_t i = 0; i < moves.len; i++) {
                out[i] = (TempSlotMap){moves.data[i].base, moves.data[i].ours_disp, moves.data[i].target_disp};
            }
            *maps_out = out;
            *nmaps_out = moves.len;
        }
    }
    vec_free(&moves);
    vec_free(&unchanged);
    return ok;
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
    Place pl = {fr->section,      fr->sec_offset,      fr->va,    fr->hash_ours, fr->hash_theirs,
                fr->pch_hash_ours, fr->pch_hash_theirs, fr->pdb,   fr->owner,     fr->shared};
    RangeCheck k;
    check_range(m, &pl, len, theirs, cmp_len, &k);
    fr->relocs = k.relocs;
    fr->nrelocs = k.nrelocs;
    fr->ndiff = k.ndiff;
    fr->first_diff = k.first_diff;
    u32 rva = fr->va - c->pe.image_base;
    if (len != fr->expected || k.ndiff) {
        u32 la = func_code_length_ours(m->obj, fr), lb = func_code_length_target(c, fr);
        const u8 *tcode = pe_va_ptr(&c->pe, fr->va, lb);
        u8 *tmask = xcalloc(lb ? lb : 1, 1);
        for (size_t b = pe_reloc_lower_bound(&c->relocs, rva); b < c->relocs.count && c->relocs.rvas[b] < rva + lb;
             b++) {
            for (u32 x = 0; x < 4 && c->relocs.rvas[b] - rva + x < lb; x++) tmask[c->relocs.rvas[b] - rva + x] = 1;
        }
        fr->similarity = tcode ? code_similarity(c, ours, k.mask, la, tcode, tmask, lb, fr->va) : 0.0;
        free(tmask);
    } else {
        fr->similarity = 100.0;
    }
    if (len != fr->expected) {
        fr->status = ST_SIZE;
        fr->detail = xprintf("ours %u bytes, the target's %u; %.1f%%", len, fr->expected, fr->similarity);
    } else if (k.ndiff) {
        fr->status = ST_DIFF;
        bool relocs_clean = k.wrong == 0 && k.unresolved == 0 && k.extra_addr == 0;
        bool reloc_crc_diff = false;
        if (relocs_clean && fr->sec_offset == 0 && len == sec->raw_size) {
            const PdbContrib *pc = pdbtab_contrib_at(&c->tabs, fr->va);
            if (pc && pc->has_crc && contrib_reloc_crc_comparable(m->obj, fr->section)) {
                u32 rcrc = contrib_reloc_crc_original_ex(c, m->obj, fr->section, fr->va, fr->hash_ours,
                                                         fr->hash_theirs, fr->pch_hash_ours, fr->pch_hash_theirs);
                if (rcrc != pc->reloc_crc) reloc_crc_diff = true;
            }
        }
        u32 nslots = 0;
        i32 fdelta = 0;
        if (relocs_clean && check_temp_layout_diff(c, m->obj, fr, ours, theirs, k.mask, len, &nslots, &fdelta, NULL,
                                                   NULL)) {
            fr->temp_layout = !reloc_crc_diff;
            fr->temp_slots = nslots;
            fr->temp_frame_delta = fdelta;
            const char *crc_note = reloc_crc_diff ? "; reloc CRC differs" : "";
            if (fdelta) {
                fr->detail = xprintf("%u bytes differ, first at +0x%X; %.1f%%; temp layout: $T wrap (%u slot%s, "
                                     "frame %c0x%X%s)",
                                     k.ndiff, k.first_diff, fr->similarity, nslots, nslots == 1 ? "" : "s",
                                     fdelta > 0 ? '+' : '-', (u32)(fdelta > 0 ? fdelta : -fdelta), crc_note);
            } else {
                fr->detail = xprintf("%u bytes differ, first at +0x%X; %.1f%%; temp layout: $T wrap (%u slot%s%s)",
                                     k.ndiff, k.first_diff, fr->similarity, nslots, nslots == 1 ? "" : "s", crc_note);
            }
        } else {
            fr->detail = xprintf("%u bytes differ, first at +0x%X; %.1f%%", k.ndiff, k.first_diff, fr->similarity);
        }
    } else {
        fr->status = referent_status(&k, &fr->detail);
    }
    /* byte-equal: the contribution's CRCs prove the object section's raw data (addends included) and its
     * relocations' target names, the static ones ($LN labels, local statics) included */
    if (fr->sec_offset == 0 && len == sec->raw_size) {
        fr->status = crc_status(m, fr->section, &pl, pdbtab_contrib_at(&c->tabs, fr->va), fr->status, &fr->detail);
    }
    free(k.mask);
}

/* ---- data: the module's globals, the .rtc sections ------------------------------------------------------------ */

bool global_of_module(const PdbGlobal *g, i32 mod) {
    if (g->has_func || !*g->name) return false;
    return g->mod == mod || (g->mod < 0 && g->contrib_mod == mod);
}

enum { SCN_ALIGN_MASK = 0x00F00000 };

static bool is_data_section(const CoffSection *s) {
    if (s->characteristics & (COFF_SCN_CNT_CODE | COFF_SCN_LNK_INFO | COFF_SCN_LNK_REMOVE)) return false;
    if (!(s->characteristics & (COFF_SCN_CNT_INIT_DATA | COFF_SCN_CNT_UNINIT_DATA))) return false;
    return !str_prefix(s->name, ".debug$") && !str_prefix(s->name, ".rtc$");
}

/* ?name@?N??function...: a function-local static (N a number: a digit, or letters A..P ending in '@'), not
 * ?name@?A0x...@ (an anonymous namespace) or ?name@?$Template... */
static bool is_local_static_name(const char *name) {
    if (name[0] != '?') return false;
    const char *at = strchr(name + 1, '@');
    if (!at || at[1] != '?') return false;
    char ch = at[2];
    return (ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'P' && !str_prefix(at + 2, "A0x"));
}

/* Data the compiler makes for the code that uses it (string literals, floating constants, labels, SEH/EH tables,
 * function-local statics other than their module-scope $S<n> guard words), and vtables (compare_vtables): not
 * compared as globals. */
static bool is_referent_data(const char *name) {
    static const char *const prefixes[] = {"$",
                                           "??_C@",
                                           "__real@",
                                           "__xmm@",
                                           "__mask@",
                                           "??_7",
                                           "??_8",
                                           "??_R",
                                           "?__LINE__Var@",
                                           "__sehtable$",
                                           "__ehfuncinfo$",
                                           "__unwindtable$",
                                           "__tryblocktable$",
                                           "__catchsym$",
                                           "__ip2state$"};
    for (size_t i = 0; i < COUNTOF(prefixes); i++) {
        if (str_prefix(name, prefixes[i])) return true;
    }
    if (parse_guard_symbol(name, NULL)) return false;
    return is_local_static_name(name);
}

/* A section's COMDAT symbol (the first symbol of the section that is not its section symbol), or "" for an
 * ASSOCIATIVE COMDAT, which has no name of its own. */
static const char *comdat_symbol(const Coff *obj, int secno) {
    for (u32 i = 0; i < obj->nsymbols; i++) {
        const CoffSymbol *s = &obj->symbols[i];
        if (!s->is_aux && s->section == secno && s->aux_kind == COFF_AUX_SECTION &&
            s->section_def.selection == COFF_COMDAT_ASSOCIATIVE) {
            return "";
        }
    }
    for (u32 i = 0; i < obj->nsymbols; i++) {
        const CoffSymbol *s = &obj->symbols[i];
        if (!s->is_aux && s->section == secno && !is_section_symbol(s)) return s->name;
    }
    return NULL;
}

/* Every byte of [va, va + n) of the target is zero or not file-backed (uninitialised). */
static bool target_zero(Ctx *c, u32 va, u32 n) {
    for (u32 i = 0; i < n; i++) {
        const u8 *p = pe_va_ptr(&c->pe, va + i, 1);
        if (p && *p) return false;
    }
    return true;
}

static void compare_global(Cmp *m, DataResult *d, const CoffSymbol *s) {
    Ctx *c = m->c;
    const CoffSection *sec = &m->obj->sections[s->section - 1];
    u32 extent = symbol_end(m->obj, s->section, s->value) - s->value;
    d->section = s->section;
    d->sec_offset = s->value;
    d->uninit = sec->data == NULL;
    d->expected = d->pdb && d->pdb->has_size ? d->pdb->size : extent;
    d->length = d->expected < extent ? d->expected : extent;
    if (extent < d->expected) {
        d->status = ST_SIZE;
        d->detail = xprintf("ours %u bytes to the next symbol or the section's end, the target's %u", extent,
                            d->expected);
        return;
    }
    const PdbContrib *pc = pdbtab_contrib_containing(&c->tabs, d->va);
    if (pc && (pc->characteristics & ~SCN_ALIGN_MASK) != (sec->characteristics & ~SCN_ALIGN_MASK)) {
        d->status = ST_DIFF;
        d->detail = xprintf("ours is in %s (characteristics 0x%08X), the target's contribution has 0x%08X%s",
                            sec->name, sec->characteristics, pc->characteristics,
                            (pc->characteristics ^ sec->characteristics) & 0x80000000u
                                ? ": writable against read-only (const)"
                                : (pc->characteristics ^ sec->characteristics) & COFF_SCN_CNT_UNINIT_DATA
                                      ? ": initialised against uninitialised"
                                      : "");
        return;
    }
    Place pl = {d->section, d->sec_offset, d->va, d->hash_ours, d->hash_theirs, d->pch_hash_ours, d->pch_hash_theirs,
                NULL,       NULL,          d->shared};
    const u8 *theirs = d->uninit ? NULL : pe_va_ptr(&c->pe, d->va, d->length);
    RangeCheck k;
    check_range(m, &pl, d->length, theirs, d->length, &k);
    d->relocs = k.relocs;
    d->nrelocs = k.nrelocs;
    if (d->uninit) {
        if (!target_zero(c, d->va, d->length)) {
            d->status = ST_DIFF;
            d->detail = xstrdup("ours is uninitialised (zero), the target's bytes are not all zero");
        } else {
            d->status = referent_status(&k, &d->detail);
        }
    } else if (!theirs) {
        d->status = ST_DIFF;
        d->detail = xprintf("ours is initialised data, the target's 0x%08X+0x%X is uninitialised", d->va, d->length);
    } else if (k.ndiff) {
        d->status = ST_DIFF;
        d->detail = xprintf("%u bytes differ, first at +0x%X", k.ndiff, k.first_diff);
    } else {
        d->status = referent_status(&k, &d->detail);
    }
    /* a global in a COMDAT of its own (selectany, a template's static member): the contribution's CRCs */
    if ((sec->characteristics & COFF_SCN_LNK_COMDAT) && d->sec_offset == 0 && pc && pc->va == d->va) {
        d->status = crc_status(m, d->section, &pl, pc, d->status, &d->detail);
    }
    free(k.mask);
}

static bool counts_without_annotation(Ctx *c, const char *name, const PdbGlobal *g) {
    if (strstr(name, "$initializer$") || is_guard_name(name)) return true;
    if (!g || strcmp(g->kind, "ldata") != 0) return false;
    const u64 *n = smap_get(&c->ldata_modules, g->name);
    return n && *n > 1;
}

/* ---- the statics of a static function cl dropped ----
 * VC9 drops an unused static function but keeps those of its local statics that have an explicit initialiser, and the
 * PDB records them at module scope (S_LDATA32 without a procedure). In our object they are function-local statics whose
 * function the object does not define. */

typedef struct {
    const CoffSymbol *s;
    char *name; /* the bare name ("ucIgnore") */
    char *type; /* as undecorated ("unsigned char") */
} DroppedStatic;

/* The full names of the functions the object defines. */
static void defined_functions(const Coff *obj, StrMap *out) {
    for (u32 i = 0; i < obj->nsymbols; i++) {
        const CoffSymbol *s = &obj->symbols[i];
        if (s->is_aux || s->section <= 0 || ((s->type >> 4) & 3) != 2) continue;
        char *full = undecorate_full(s->name);
        smap_set(out, full, 1);
        free(full);
    }
}

static bool dropped_static(const Coff *obj, const CoffSymbol *s, const StrMap *defined, DroppedStatic *out) {
    if (s->is_aux || s->section <= 0 || s->section > obj->nsections || s->storage_class != COFF_CLASS_STATIC) return false;
    if (!is_data_section(&obj->sections[s->section - 1])) return false;
    char *local = NULL;
    u32 scope = 0;
    if (!parse_local_static(s->name, &local, &scope)) return false;
    char *enc = is_guard_name(local) ? NULL : local_static_enclosing(s->name, local, scope);
    bool yes = enc && !smap_get(defined, enc);
    if (yes) {
        char *full = undecorate_full(s->name);
        const char *tick = strchr(full, '`');
        size_t n = tick ? (size_t)(tick - full) : 0;
        while (n && full[n - 1] == ' ') n--;
        *out = (DroppedStatic){s, local, xstrndup(full, n)};
        free(full);
    } else {
        free(local);
    }
    free(enc);
    return yes;
}

static int cmp_dropped(const void *a, const void *b) {
    const DroppedStatic *x = a, *y = b;
    int by_name = strcmp(x->name, y->name);
    if (by_name) return by_name;
    if (x->s->section != y->s->section) return x->s->section < y->s->section ? -1 : 1;
    return x->s->value < y->s->value ? -1 : x->s->value > y->s->value;
}

static int cmp_global_va(const void *a, const void *b) {
    const PdbGlobal *x = *(const PdbGlobal *const *)a, *y = *(const PdbGlobal *const *)b;
    return x->va < y->va ? -1 : x->va > y->va;
}

/* Compares the statics of dropped functions with the module-scope records of their name. Those of one name pair in
 * address order, and only when both sides have as many: otherwise ours are EXTRA (and the PDB's stay MISSING). A pair
 * must agree in type, then in what compare_global checks: size, section and initial value. */
static void compare_dropped_statics(Cmp *m, DataResultList *out, U32Map *taken, u32 hash_ours, u32 hash_theirs,
                                    u32 pch_ours, u32 pch_theirs) {
    Ctx *c = m->c;
    const PdbTables *t = &c->tabs;
    const Coff *obj = m->obj;
    StrMap defined = {0};
    defined_functions(obj, &defined);
    DroppedStatic *ours = xcalloc(obj->nsymbols + 1, sizeof *ours);
    const PdbGlobal **theirs = xcalloc(m->data_globals.len + 1, sizeof *theirs);
    size_t n = 0;
    for (u32 i = 0; i < obj->nsymbols; i++) n += dropped_static(obj, &obj->symbols[i], &defined, &ours[n]);
    if (n) qsort(ours, n, sizeof *ours, cmp_dropped);
    for (size_t first = 0, end; first < n; first = end) {
        for (end = first + 1; end < n && strcmp(ours[end].name, ours[first].name) == 0;) end++;
        size_t nt = 0;
        for (size_t k = 0; k < m->data_globals.len; k++) {
            const PdbGlobal *g = &t->globals[m->data_globals.data[k]];
            if (g->has_func || g->mod != m->mod->mod || strcmp(g->kind, "ldata") != 0) continue;
            if (strcmp(g->name, ours[first].name) == 0 && !umap_get(taken, g->va)) theirs[nt++] = g;
        }
        if (nt) qsort(theirs, nt, sizeof *theirs, cmp_global_va);
        for (size_t k = first; k < end; k++) {
            const CoffSymbol *s = ours[k].s;
            DataResult *d = vec_push_zero(out);
            d->kind = DATA_GLOBAL;
            d->sym = s->name;
            d->hash_ours = hash_ours;
            d->hash_theirs = hash_theirs;
            d->pch_hash_ours = pch_ours;
            d->pch_hash_theirs = pch_theirs;
            d->name = xstrdup(ours[k].name);
            d->section = s->section;
            d->sec_offset = s->value;
            d->length = symbol_end(obj, s->section, s->value) - s->value;
            if (nt != end - first) {
                d->status = ST_EXTRA;
                d->detail = xprintf("%s: ours has %zu of that name from dropped functions, the PDB %zu at module scope",
                                    s->name, end - first, nt);
                continue;
            }
            const PdbGlobal *g = theirs[k - first];
            umap_set(taken, g->va, 1);
            d->has_target = true;
            d->va = g->va;
            d->pdb = g;
            d->auto_count = counts_without_annotation(c, d->name, g);
            if (!name_eq_nospace(ours[k].type, g->type_name)) {
                d->status = ST_DIFF;
                d->detail = xprintf("ours is of type %s, the target's %s", ours[k].type, g->type_name);
            } else if (!pdbtab_contrib_containing(t, g->va)) {
                d->status = ST_DIFF;
                d->detail = xstrdup("no contribution of the target holds it: its section is unknown");
            } else {
                compare_global(m, d, s);
            }
        }
    }
    for (size_t k = 0; k < n; k++) {
        free(ours[k].name);
        free(ours[k].type);
    }
    free(ours);
    free(theirs);
    smap_free(&defined);
}

static void compare_globals(Cmp *m, DataResultList *out, u32 hash_ours, u32 hash_theirs, u32 pch_ours,
                            u32 pch_theirs) {
    Ctx *c = m->c;
    const PdbTables *t = &c->tabs;
    const Coff *obj = m->obj;
    U32Map taken = {0};
    for (u32 i = 0; i < obj->nsymbols; i++) {
        const CoffSymbol *s = &obj->symbols[i];
        if (s->is_aux || s->section <= 0 || s->section > obj->nsections) continue;
        if (s->storage_class != COFF_CLASS_EXTERNAL && s->storage_class != COFF_CLASS_STATIC) continue;
        if (is_section_symbol(s) || ((s->type >> 4) & 3) == 2) continue;
        if (!is_data_section(&obj->sections[s->section - 1]) || is_referent_data(s->name)) continue;
        DataResult *d = vec_push_zero(out);
        d->kind = DATA_GLOBAL;
        d->sym = s->name;
        d->hash_ours = hash_ours;
        d->hash_theirs = hash_theirs;
        d->pch_hash_ours = pch_ours;
        d->pch_hash_theirs = pch_theirs;
        char *guard = NULL;
        char *und = parse_guard_symbol(s->name, &guard) ? xstrdup(guard) : undecorate_name(s->name);
        free(guard);
        const PdbGlobal *g = NULL;
        bool found = false, ambiguous = false;
        u32 va = 0;
        if (s->storage_class == COFF_CLASS_EXTERNAL) {
            const PdbPublic *pub = pdbtab_public(t, s->name);
            if (pub) {
                va = pub->va;
                found = true;
                g = pdbtab_global_at(t, va);
            }
        }
        if (!found) {
            u32 n = 0;
            for (size_t k = 0; k < m->data_globals.len; k++) {
                const PdbGlobal *gg = &t->globals[m->data_globals.data[k]];
                if (umap_get(&taken, gg->va) || !name_eq_nospace(gg->name, und)) continue;
                g = gg;
                n++;
            }
            found = n == 1;
            ambiguous = n > 1;
            if (found) va = g->va;
        }
        if (!found || umap_get(&taken, va)) {
            d->status = ST_EXTRA;
            d->section = s->section;
            d->sec_offset = s->value;
            d->length = symbol_end(obj, s->section, s->value) - s->value;
            d->name = und;
            d->detail = ambiguous ? xprintf("%s: several globals of the module have that name", s->name)
                        : found   ? xprintf("%s: the PDB's 0x%08X is another symbol's", s->name, va)
                                  : xprintf("%s: no global of that name in the PDB", s->name);
            continue;
        }
        umap_set(&taken, va, 1);
        d->has_target = true;
        d->va = va;
        d->pdb = g;
        d->name = g && *g->name ? xstrdup(g->name) : xstrdup(und);
        free(und);
        if (g) {
            d->shared = !global_of_module(g, m->mod->mod);
        } else {
            const PdbContrib *pc = pdbtab_contrib_containing(t, va);
            d->shared = pc && pc->mod != m->mod->mod;
        }
        d->auto_count = counts_without_annotation(c, d->name, g);
        compare_global(m, d, s);
    }
    compare_dropped_statics(m, out, &taken, hash_ours, hash_theirs, pch_ours, pch_theirs);
    for (size_t k = 0; k < m->data_globals.len; k++) {
        const PdbGlobal *g = &t->globals[m->data_globals.data[k]];
        if (umap_get(&taken, g->va)) continue;
        DataResult *d = vec_push_zero(out);
        d->kind = DATA_GLOBAL;
        d->pdb = g;
        d->has_target = true;
        d->va = g->va;
        d->expected = g->has_size ? g->size : 0;
        d->name = xstrdup(g->name);
        d->auto_count = counts_without_annotation(c, g->name, g);
        d->status = ST_MISSING;
        d->detail = xprintf("%s: not defined by the unit", *g->type_name ? g->type_name : g->kind);
    }
    umap_free(&taken);
}

static u32 target_pointer(Ctx *c, u32 va, u32 addend);
static int associated_section(const Coff *obj, int secno);

/* ---- the initializer pointers the linker merged ----
 * cl puts the pointer to a template static's dynamic initializer (`X$initializer$`, in .CRT$XCU) in a COMDAT that is
 * ASSOCIATIVE to the static's own: the linker drops it with every copy of the static but the one it keeps, while each
 * module keeps its own initializer function. Such a pointer has no copy of its module's to compare with. */

/* Why the linker cannot be shown to have merged the unmatched pointer d into another module's copy (allocated), or
 * NULL when every step holds in the object, the PDB and the image; *kept_out then gets the PDB's kept pointer. */
static char *merged_pointer(Cmp *m, const DataResult *d, const FuncResult *funcs, size_t nfuncs,
                            const PdbGlobal **kept_out) {
    Ctx *c = m->c;
    const PdbTables *t = &c->tabs;
    const Coff *obj = m->obj;
    /* our pointer: a COMDAT of its own, one address, kept or dropped with the static's COMDAT */
    const CoffSection *sec = &obj->sections[d->section - 1];
    int parent = associated_section(obj, d->section);
    if (!(sec->characteristics & COFF_SCN_LNK_COMDAT) || parent <= 0 || parent > obj->nsections) {
        return xstrdup("it is not in a COMDAT associated with its static's");
    }
    if (d->sec_offset || sec->raw_size != 4 || !sec->data || rd32(sec->data) || sec->nrelocs != 1 ||
        sec->relocs[0].offset || sec->relocs[0].type != COFF_REL_I386_DIR32) {
        return xstrdup("its section is not one address");
    }
    const char *var = NULL; /* the static: the external symbol of a COMDAT the linker keeps one copy of */
    for (u32 i = 0; i < obj->nsymbols; i++) {
        const CoffSymbol *s = &obj->symbols[i];
        if (s->is_aux || s->section != parent) continue;
        if (s->aux_kind == COFF_AUX_SECTION && s->section_def.selection != COFF_COMDAT_ANY) {
            return xstrdup("its static's COMDAT is not one the linker keeps any one copy of");
        }
        if (!is_section_symbol(s) && s->storage_class == COFF_CLASS_EXTERNAL && s->value == 0) var = s->name;
    }
    char *var_name = var ? undecorate_name(var) : NULL;
    char *want = var ? xprintf("%s$initializer$", var_name) : NULL;
    bool named = var && annot_is_template_instance(var_name) && strcmp(want, d->name) == 0;
    free(var_name);
    free(want);
    if (!named) return xstrdup("it is not the pointer of a template's static in the COMDAT it is associated with");
    /* its target: that static's dynamic initializer, this module's own copy, MATCH */
    const CoffSymbol *ts = coff_symbol(obj, sec->relocs[0].symbol);
    char *init = xprintf("??__E%s@@YAXXZ", var);
    bool is_init = ts && strcmp(ts->name, init) == 0;
    free(init);
    if (!is_init) return xstrdup("its target is not the dynamic initializer of its static");
    const FuncResult *ours = NULL;
    for (size_t i = 0; i < nfuncs; i++) {
        if (ts->section > 0 && funcs[i].section == ts->section && funcs[i].sec_offset == ts->value) ours = &funcs[i];
    }
    if (!ours || !ours->pdb || ours->shared || ours->status != ST_MATCH) {
        return xprintf("its target, the dynamic initializer, is %s in this unit",
                       !ours || !ours->pdb ? "not a procedure of the PDB" : ours->shared ? "SHARED"
                                                                                       : status_name(ours->status));
    }
    /* the kept copy: the only record of that name in the PDB, another module's, in the module that kept the static */
    const PdbGlobal *kept = NULL;
    u32 n = 0;
    for (size_t i = 0; i < t->nglobals; i++) {
        if (!name_eq_nospace(t->globals[i].name, d->name)) continue;
        kept = &t->globals[i];
        n++;
    }
    if (n != 1) return xprintf("the PDB has %u pointers of that name, not the one kept copy", n);
    const PdbContrib *pc = pdbtab_contrib_at(t, kept->va);
    if (!pc || pc->size != 4 || !global_of_module(kept, pc->mod)) {
        return xprintf("the PDB's 0x%08X is not a contribution of 4 bytes of its module", kept->va);
    }
    if (pc->mod == m->mod->mod) return xprintf("the kept copy (0x%08X) is this module's own", kept->va);
    const PdbPublic *pub = pdbtab_public(t, var);
    const PdbContrib *vc = pub ? pdbtab_contrib_containing(t, pub->va) : NULL;
    if (!vc || vc->mod != pc->mod) {
        return xprintf("the module that kept 0x%08X is not the one that kept its static", kept->va);
    }
    /* the same symbol: the original object's section has our attributes, bytes and relocation, name included */
    if ((pc->characteristics & ~SCN_ALIGN_MASK) != (sec->characteristics & ~SCN_ALIGN_MASK)) {
        return xprintf("the kept copy (0x%08X) has characteristics 0x%08X, ours 0x%08X", kept->va,
                       pc->characteristics, sec->characteristics);
    }
    if (!pc->has_crc || !contrib_reloc_crc_comparable(obj, d->section) ||
        pc->data_crc != contrib_data_crc(sec->data, sec->raw_size) ||
        pc->reloc_crc != contrib_reloc_crc(obj, d->section, NULL)) {
        return xprintf("the kept copy's CRCs (0x%08X) do not show the same relocation as ours", kept->va);
    }
    /* the image: the kept copy points at the keeping module's own copy of that initializer */
    u32 at = target_pointer(c, kept->va, 0);
    const PdbFunc *theirs = at ? pdbtab_func_at(t, at) : NULL;
    if (!theirs || theirs->mod != pc->mod || strcmp(theirs->name, ours->pdb->name) != 0) {
        return xprintf("the image's 0x%08X does not point at its module's dynamic initializer of that static", kept->va);
    }
    *kept_out = kept;
    return NULL;
}

/* An EXTRA `$initializer$` pointer becomes MERGED when merged_pointer shows it; else its detail says what fails. */
static void find_merged_pointers(Cmp *m, const FuncResult *funcs, size_t nfuncs, DataResultList *data) {
    static const char TAIL[] = "$initializer$";
    for (size_t i = 0; i < data->len; i++) {
        DataResult *d = &data->data[i];
        size_t n = d->name ? strlen(d->name) : 0;
        if (d->kind != DATA_GLOBAL || d->status != ST_EXTRA || n < sizeof TAIL ||
            strcmp(d->name + n - (sizeof TAIL - 1), TAIL) != 0) {
            continue;
        }
        const PdbGlobal *kept = NULL;
        char *why = merged_pointer(m, d, funcs, nfuncs, &kept), *was = d->detail;
        if (why) {
            d->detail = xprintf("%s; not shown to be merged: %s", was ? was : "", why);
        } else {
            const PdbModule *owner = pdbtab_module(&m->c->tabs, pdbtab_contrib_at(&m->c->tabs, kept->va)->mod);
            d->status = ST_MERGED;
            d->detail = xprintf("the linker kept %s's copy, 0x%08X", owner ? owner->object : "another module", kept->va);
        }
        free(why);
        free(was);
    }
}

/* The target's 4-byte field at va through its base relocation, minus addend, followed through the ILT; 0 when va
 * holds no address. */
static u32 target_pointer(Ctx *c, u32 va, u32 addend) {
    u32 field = 0;
    if (!pe_reloc_at(&c->relocs, va - c->pe.image_base) || !pe_read_u32(&c->pe, va, &field)) return 0;
    return pdbtab_follow_thunks(&c->tabs, field - addend);
}

static char *rtc_name(const char *section, const char *referent) {
    return xprintf("%s (%s)", section, referent);
}

/* The section an ASSOCIATIVE COMDAT follows (0: none). */
static int associated_section(const Coff *obj, int secno) {
    for (u32 i = 0; i < obj->nsymbols; i++) {
        const CoffSymbol *s = &obj->symbols[i];
        if (!s->is_aux && s->section == secno && s->aux_kind == COFF_AUX_SECTION &&
            s->section_def.selection == COFF_COMDAT_ASSOCIATIVE) {
            return s->section_def.number;
        }
    }
    return 0;
}

/* Every -RTC1 object that has code has two 4-byte sections, .rtc$IMZ and .rtc$TMZ (pointers to _RTC_InitBase and
 * _RTC_Shutdown), each a contribution of its own, found among the module's 4-byte contributions by referent. They
 * are COMDATs associated with the object's first function: when that function is SHARED, the linker may have
 * dropped them with it (no matching contribution in the module: skip without reporting EXTRA), or kept them in the
 * module (e.g. when the first function is a compiler-generated vector constructor iterator: compare them normally). */
static void compare_rtcs(Cmp *m, const FuncResult *funcs, size_t nfuncs, DataResultList *out, u32 hash_ours,
                         u32 hash_theirs, u32 pch_ours, u32 pch_theirs) {
    Ctx *c = m->c;
    const PdbTables *t = &c->tabs;
    const Coff *obj = m->obj;
    U32Vec cands = {0};
    for (size_t i = 0; i < t->ncontribs; i++) {
        const PdbContrib *pc = &t->contribs[i];
        if (pc->mod == m->mod->mod && pc->size == 4 && !(pc->characteristics & COFF_SCN_CNT_CODE) &&
            pe_reloc_at(&c->relocs, pc->va - c->pe.image_base)) {
            vec_push(&cands, (u32)i);
        }
    }
    U32Map taken = {0};
    for (u16 n = 1; n <= obj->nsections; n++) {
        const CoffSection *sec = &obj->sections[n - 1];
        if (!str_prefix(sec->name, ".rtc$")) continue;
        int parent = associated_section(obj, n);
        bool dropped = false;
        for (size_t i = 0; i < nfuncs && parent; i++) {
            if (funcs[i].section == parent && funcs[i].shared) dropped = true;
        }
        u32 ours = 0, addend = 0;
        const CoffSymbol *rs = sec->nrelocs == 1 ? coff_symbol(obj, sec->relocs[0].symbol) : NULL;
        if (rs && sec->data && sec->raw_size >= 4 && sec->relocs[0].type == COFF_REL_I386_DIR32) {
            const PdbPublic *pub = pdbtab_public(t, rs->name);
            if (pub) ours = pdbtab_follow_thunks(t, pub->va);
            addend = rd32(sec->data + sec->relocs[0].offset);
        }
        const PdbContrib *found = NULL;
        for (size_t k = 0; k < cands.len && ours; k++) {
            const PdbContrib *pc = &t->contribs[cands.data[k]];
            if (umap_get(&taken, pc->va) || pc->size != sec->raw_size ||
                (pc->characteristics & ~SCN_ALIGN_MASK) != (sec->characteristics & ~SCN_ALIGN_MASK)) {
                continue;
            }
            if (target_pointer(c, pc->va + (sec->relocs[0].offset), addend) == ours) {
                found = pc;
                break;
            }
        }
        if (!found && dropped) continue;
        DataResult *d = vec_push_zero(out);
        d->kind = DATA_RTC;
        d->section = n;
        d->length = d->expected = sec->raw_size;
        d->sym = comdat_symbol(obj, n);
        d->hash_ours = hash_ours;
        d->hash_theirs = hash_theirs;
        d->pch_hash_ours = pch_ours;
        d->pch_hash_theirs = pch_theirs;
        char *referent = rs ? undecorate_name(rs->name) : xstrdup("?");
        d->name = rtc_name(sec->name, referent);
        if (!found) {
            d->status = ST_EXTRA;
            char *assoc = rtc_assoc_summary(obj, funcs, nfuncs, n);
            d->detail = xprintf("%s; target module has no %u-byte contribution (0x%08X) pointing at %s", assoc,
                                sec->raw_size, sec->characteristics, referent);
            free(assoc);
            free(referent);
            continue;
        }
        free(referent);
        umap_set(&taken, found->va, 1);
        d->has_target = true;
        d->va = found->va;
        Place pl = {n, 0, d->va, hash_ours, hash_theirs, pch_ours, pch_theirs, NULL, NULL, false};
        const u8 *theirs = pe_va_ptr(&c->pe, d->va, d->length);
        RangeCheck k;
        check_range(m, &pl, d->length, theirs, d->length, &k);
        d->relocs = k.relocs;
        d->nrelocs = k.nrelocs;
        if (!theirs || k.ndiff) {
            d->status = ST_DIFF;
            d->detail = theirs ? xprintf("%u bytes differ", k.ndiff) : xstrdup("the target's bytes are not file-backed");
        } else {
            d->status = referent_status(&k, &d->detail);
        }
        d->status = crc_status(m, n, &pl, found, d->status, &d->detail);
        free(k.mask);
    }
    /* the module's .rtc contributions that the object lacks */
    for (size_t k = 0; k < cands.len; k++) {
        const PdbContrib *pc = &t->contribs[cands.data[k]];
        if (umap_get(&taken, pc->va)) continue;
        const PdbFunc *f = pdbtab_func_at(t, target_pointer(c, pc->va, 0));
        if (!f || !str_prefix(f->name, "_RTC_")) continue;
        DataResult *d = vec_push_zero(out);
        d->kind = DATA_RTC;
        d->has_target = true;
        d->va = pc->va;
        d->expected = pc->size;
        d->name = rtc_name(strcmp(f->name, "_RTC_InitBase") == 0   ? ".rtc$IMZ"
                           : strcmp(f->name, "_RTC_Shutdown") == 0 ? ".rtc$TMZ"
                                                                    : ".rtc",
                           f->name);
        d->status = ST_MISSING;
        d->detail = xstrdup("the object has no .rtc section that points there");
    }
    umap_free(&taken);
    vec_free(&cands);
}

/* "Class::`vftable'" (UnDecorateSymbolName, complete: "const Class::`vftable'{for `Base'}") of a vtable's
 * decorated name, and the class alone. */
static char *vtable_name(const char *decorated) {
    char *full = undecorate_full(decorated);
    const char *p = str_prefix(full, "const ") ? full + 6 : full;
    char *r = xstrdup(p);
    free(full);
    return r;
}

char *vtable_class(const char *decorated) {
    char *n = vtable_name(decorated);
    char *at = strstr(n, "::`vftable'");
    if (at) *at = 0;
    return n;
}

/* The object's vtables (??_7 symbols, each a COMDAT of its own in .rdata) against the target's: one address per
 * slot, each slot's referent a function (through its incremental-link thunk); then the module's vtables (the
 * contributions the PDB gives the module) that the object lacks. A vtable whose kept copy is another module's is
 * SHARED. */
static void compare_vtables(Cmp *m, DataResultList *out, u32 hash_ours, u32 hash_theirs, u32 pch_ours,
                            u32 pch_theirs) {
    Ctx *c = m->c;
    const PdbTables *t = &c->tabs;
    const Coff *obj = m->obj;
    U32Map taken = {0};
    for (u32 i = 0; i < obj->nsymbols; i++) {
        const CoffSymbol *s = &obj->symbols[i];
        if (s->is_aux || s->section <= 0 || s->section > obj->nsections || !str_prefix(s->name, "??_7")) continue;
        if (s->storage_class != COFF_CLASS_EXTERNAL || !is_data_section(&obj->sections[s->section - 1])) continue;
        const CoffSection *sec = &obj->sections[s->section - 1];
        DataResult *d = vec_push_zero(out);
        d->kind = DATA_VTABLE;
        d->sym = s->name;
        d->hash_ours = hash_ours;
        d->hash_theirs = hash_theirs;
        d->pch_hash_ours = pch_ours;
        d->pch_hash_theirs = pch_theirs;
        d->name = vtable_name(s->name);
        d->section = s->section;
        d->sec_offset = s->value;
        u32 extent = symbol_end(obj, s->section, s->value) - s->value;
        const PdbPublic *pub = pdbtab_public(t, s->name);
        if (!pub || umap_get(&taken, pub->va)) {
            d->status = ST_EXTRA;
            d->length = extent;
            d->detail = xprintf("%s: no vtable of that name in the PDB", s->name);
            continue;
        }
        umap_set(&taken, pub->va, 1);
        d->has_target = true;
        d->va = pub->va;
        const PdbContrib *pc = pdbtab_contrib_at(t, d->va);
        d->expected = pc ? pc->size : extent;
        d->shared = pc && pc->mod != m->mod->mod;
        if (extent != d->expected) {
            d->length = extent < d->expected ? extent : d->expected;
            d->status = ST_SIZE;
            d->detail = xprintf("ours %u slots, the target's %u", extent / 4, d->expected / 4);
            continue;
        }
        d->length = extent;
        Place pl = {d->section, d->sec_offset, d->va, hash_ours, hash_theirs, pch_ours, pch_theirs, NULL, NULL,
                    d->shared};
        const u8 *theirs = pe_va_ptr(&c->pe, d->va, d->length);
        RangeCheck k;
        check_range(m, &pl, d->length, theirs, d->length, &k);
        d->relocs = k.relocs;
        d->nrelocs = k.nrelocs;
        if (!theirs || k.ndiff) {
            d->status = ST_DIFF;
            d->detail = theirs ? xprintf("%u bytes differ, first at +0x%X", k.ndiff, k.first_diff)
                               : xstrdup("the target's bytes are not file-backed");
        } else {
            d->status = referent_status(&k, &d->detail);
        }
        if (d->sec_offset == 0 && pc && pc->va == d->va && sec->raw_size == d->length) {
            d->status = crc_status(m, d->section, &pl, pc, d->status, &d->detail);
        }
        free(k.mask);
    }
    for (size_t i = 0; i < t->npublics; i++) {
        const PdbPublic *p = &t->publics[i];
        if (!str_prefix(p->name, "??_7") || umap_get(&taken, p->va)) continue;
        const PdbContrib *pc = pdbtab_contrib_at(t, p->va);
        if (!pc || pc->mod != m->mod->mod) continue;
        umap_set(&taken, p->va, 1);
        DataResult *d = vec_push_zero(out);
        d->kind = DATA_VTABLE;
        d->has_target = true;
        d->va = p->va;
        d->expected = pc->size;
        d->name = vtable_name(p->name);
        d->status = ST_MISSING;
        d->detail = xprintf("%s: the object has no such vtable (the linker kept this module's copy)", p->name);
    }
    umap_free(&taken);
}

static int data_rank(const DataResult *d) {
    if (d->status == ST_EXTRA || d->status == ST_MERGED) return 2;
    return d->shared ? 1 : 0;
}

static int cmp_data(const void *a, const void *b) {
    const DataResult *x = a, *y = b;
    if (x->kind != y->kind) return x->kind < y->kind ? -1 : 1;
    int rx = data_rank(x), ry = data_rank(y);
    if (rx != ry) return rx < ry ? -1 : 1;
    if (x->va != y->va) return x->va < y->va ? -1 : 1;
    return strcmp(x->name ? x->name : "", y->name ? y->name : "");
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

/* The module whose command line creates (-Yc) the precompiled header used (-Yu) by `mod`, or NULL. */
static const PdbModule *find_pch_module(Ctx *c, const PdbModule *mod) {
    if (!mod || !*mod->cmd || !strstr(mod->cmd, "Yu")) return NULL;
    CmdLine ul;
    cmdline_parse(&c->paths, mod->cmd, mod->cwd, mod->source, &ul);
    const PdbModule *found = NULL;
    if (ul.yu && ul.pch_header) {
        for (size_t i = 0; i < c->tabs.nmodules; i++) {
            const PdbModule *m = &c->tabs.modules[i];
            if (!*m->cmd || !strstr(m->cmd, "Yc")) continue;
            CmdLine l;
            cmdline_parse(&c->paths, m->cmd, m->cwd, m->source, &l);
            bool same = l.yc && l.pch_header && str_ieq(l.pch_header, ul.pch_header) &&
                        str_ieq(l.orig_fp ? l.orig_fp : "", ul.orig_fp ? ul.orig_fp : "");
            cmdline_free(&l);
            if (same) {
                found = m;
                break;
            }
        }
    }
    cmdline_free(&ul);
    return found;
}

bool compare_unit(Ctx *c, const PdbModule *mod, const Coff *obj, UnitResult *out) {
    char *our_source = pathmap_apply(&c->paths, mod->source);
    bool ok = compare_unit_as(c, mod, obj, our_source ? our_source : mod->source, out);
    free(our_source);
    return ok;
}

bool compare_unit_as(Ctx *c, const PdbModule *mod, const Coff *obj, const char *source_path, UnitResult *out) {
    memset(out, 0, sizeof *out);
    out->crc_checked = crc_variant_known;
    Cmp m = {c, mod, obj, {0}, {0}, {0}, {0}};
    /* the path our compile was given (source_path: the module's source, rewritten); and its PCH's source when
     * compiled with -Yu */
    u32 hash_ours = source_path_hash(source_path ? source_path : mod->source);
    const PdbModule *pch_mod = find_pch_module(c, mod);
    u32 pch_ours = 0, pch_theirs = 0;
    if (pch_mod && *pch_mod->source) {
        char *our_pch = pathmap_apply(&c->paths, pch_mod->source);
        pch_ours = source_path_hash(our_pch ? our_pch : pch_mod->source);
        free(our_pch);
        pch_theirs = source_path_hash(pch_mod->source);
    }
    for (size_t i = 0; i < c->tabs.nfuncs; i++) {
        if (c->tabs.funcs[i].mod == mod->mod && c->tabs.funcs[i].kind != PDB_OTHER) vec_push(&m.mod_funcs, (u32)i);
    }
    for (size_t i = 0; i < c->tabs.nglobals; i++) {
        const PdbGlobal *g = &c->tabs.globals[i];
        if (g->mod == mod->mod) vec_push(&m.mod_globals, (u32)i);
        if (global_of_module(g, mod->mod) && !pdbtab_func_containing(&c->tabs, g->va)) {
            vec_push(&m.data_globals, (u32)i);
        }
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
        const PdbFunc *f = find_pdb_func(&m, of->sym, fr->length, true, &ambiguous);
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
        fr->pch_hash_ours = pch_ours;
        if (!fr->owner || fr->owner == mod) {
            fr->pch_hash_theirs = pch_theirs;
        } else {
            const PdbModule *owner_pch = find_pch_module(c, fr->owner);
            fr->pch_hash_theirs = owner_pch && *owner_pch->source ? source_path_hash(owner_pch->source) : pch_theirs;
        }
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
    compare_unit_lines(c, obj, out);
    for (size_t i = 0; i < out->nfuncs; i++) {
        const FuncResult *fr = &out->funcs[i];
        if (fr->shared) {
            out->shared_counts[fr->status]++;
        } else {
            out->counts[fr->status]++;
        }
    }
    DataResultList data = {0};
    u32 hash_theirs = source_path_hash(mod->source);
    compare_globals(&m, &data, hash_ours, hash_theirs, pch_ours, pch_theirs);
    find_merged_pointers(&m, out->funcs, out->nfuncs, &data);
    compare_rtcs(&m, out->funcs, out->nfuncs, &data, hash_ours, hash_theirs, pch_ours, pch_theirs);
    compare_vtables(&m, &data, hash_ours, hash_theirs, pch_ours, pch_theirs);
    if (data.len) qsort(data.data, data.len, sizeof *data.data, cmp_data);
    out->data = data.data;
    out->ndata = data.len;
    for (size_t i = 0; i < out->ndata; i++) {
        const DataResult *d = &out->data[i];
        if (d->shared) {
            out->shared_counts[d->status]++;
        } else if (d->kind == DATA_RTC) {
            out->rtc_counts[d->status]++;
        } else if (d->kind == DATA_VTABLE) {
            out->vtable_counts[d->status]++;
        } else {
            out->global_counts[d->status]++;
        }
    }
    vec_free(&ofs);
    vec_free(&m.mod_funcs);
    vec_free(&m.mod_globals);
    vec_free(&m.data_globals);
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
        free(f->lines.summary);
    }
    free(r->funcs);
    for (size_t i = 0; i < r->ndata; i++) {
        DataResult *d = &r->data[i];
        for (size_t k = 0; k < d->nrelocs; k++) {
            free(d->relocs[k].sym);
            free(d->relocs[k].detail);
        }
        free(d->relocs);
        free(d->name);
        free(d->detail);
    }
    free(r->data);
    memset(r, 0, sizeof *r);
}

/* "A::B::f" ends with the components "f" or "B::f" (spaces ignored; case-insensitively when `icase`). */
static bool ends_with_components(const char *full, const char *part, bool icase) {
    StrBuf a = {0}, b = {0};
    for (const char *p = full; *p; p++) {
        if (*p != ' ') sb_putc(&a, *p);
    }
    for (const char *p = part; *p; p++) {
        if (*p != ' ') sb_putc(&b, *p);
    }
    const char *x = sb_cstr(&a), *y = sb_cstr(&b);
    size_t nx = strlen(x), ny = strlen(y);
    bool yes = ny && nx >= ny && (icase ? str_ieq(x + nx - ny, y) : strcmp(x + nx - ny, y) == 0) &&
               (nx == ny || (nx > ny + 1 && x[nx - ny - 1] == ':' && x[nx - ny - 2] == ':'));
    sb_free(&a);
    sb_free(&b);
    return yes;
}

static bool contains_icase(const char *s, const char *part) {
    for (; *s; s++) {
        if (str_iprefix(s, part)) return true;
    }
    return false;
}

FuncResult *unit_result_find(UnitResult *r, const char *name) {
    u32 va = 0;
    if (str_iprefix(name, "0x") && str_parse_u32(name, &va)) {
        for (size_t i = 0; i < r->nfuncs; i++) {
            if (r->funcs[i].pdb && r->funcs[i].va == va) return &r->funcs[i];
        }
        err_set("%s: no function of the unit or its object starts there", name);
        return NULL;
    }
    /* the exact name or decorated name, then the last components of the name, then the same case-insensitively,
     * then a substring: the first rule that finds anything decides, and it must find one function */
    for (int rule = 0; rule < 4; rule++) {
        FuncResult *found = NULL;
        u32 n = 0;
        StrBuf all = {0};
        for (size_t i = 0; i < r->nfuncs; i++) {
            FuncResult *f = &r->funcs[i];
            const char *fn = f->name ? f->name : "";
            bool yes = rule == 0   ? strcmp(fn, name) == 0 || (f->sym && strcmp(f->sym, name) == 0)
                       : rule == 1 ? ends_with_components(fn, name, false)
                       : rule == 2 ? ends_with_components(fn, name, true)
                                   : contains_icase(fn, name);
            if (!yes) continue;
            found = f;
            n++;
            if (n <= 12) {
                sb_printf(&all, "\n  %s", fn);
                if (f->pdb) sb_printf(&all, "  0x%08X", f->va);
                if (f->shared || f->status == ST_EXTRA) sb_puts(&all, f->shared ? "  (SHARED)" : "  (EXTRA)");
            }
        }
        if (n == 1) {
            sb_free(&all);
            return found;
        }
        if (n > 1) {
            err_set("%s names %u functions of the unit; give more of the name or the address:%s%s", name, n,
                    sb_cstr(&all), n > 12 ? "\n  ..." : "");
            sb_free(&all);
            return NULL;
        }
        sb_free(&all);
    }
    err_set("%s: no function of that name in the unit or its object", name);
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
