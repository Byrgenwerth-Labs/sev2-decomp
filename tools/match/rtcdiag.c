/* .rtc association diagnostic (match.h, docs/match.md): explains which section our .rtc$IMZ/.rtc$TMZ COMDATs
 * associate with, whether the target module has .rtc contributions, and when it has none, which VC9 mechanism
 * caused the original object to attach .rtc to a discarded COMDAT:
 *   1. Header early COMDAT (extern inline emitted before unit code, e.g. first .text contrib of an earlier module);
 *   2. Immediate synthetic helper (??_I vector dtor, ??_E vector deleting dtor, ??__G vector copy ctor);
 *   3. PCH ??_H ex-stream offset race (c2.dll sorts functions by ex-file offset without checking the PCH bit, so
 *      once parsed header inline IL before the first .cpp function reaches the PCH's ??_H offset, ??_H is compiled
 *      first and discarded by the linker along with its associative .rtc sections). */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "match.h"
#include "rules.h"
#include "sev2/fs.h"

const char *rtc_selection_name(u8 selection) {
    switch (selection) {
    case 0: return "none";
    case COFF_COMDAT_NODUPLICATES: return "NODUPLICATES";
    case COFF_COMDAT_ANY: return "ANY";
    case COFF_COMDAT_SAME_SIZE: return "SAME_SIZE";
    case COFF_COMDAT_EXACT_MATCH: return "EXACT_MATCH";
    case COFF_COMDAT_ASSOCIATIVE: return "ASSOCIATIVE";
    case COFF_COMDAT_LARGEST: return "LARGEST";
    default: return "UNKNOWN";
    }
}

bool rtc_section_comdat(const Coff *obj, int secno, u8 *selection_out, int *assoc_sec_out) {
    if (selection_out) *selection_out = 0;
    if (assoc_sec_out) *assoc_sec_out = 0;
    if (!obj || secno <= 0 || secno > obj->nsections) return false;
    for (u32 i = 0; i < obj->nsymbols; i++) {
        const CoffSymbol *s = &obj->symbols[i];
        if (!s->is_aux && s->section == secno && s->aux_kind == COFF_AUX_SECTION) {
            if (selection_out) *selection_out = s->section_def.selection;
            if (assoc_sec_out && s->section_def.selection == COFF_COMDAT_ASSOCIATIVE) {
                *assoc_sec_out = s->section_def.number;
            }
            return true;
        }
    }
    return false;
}

static const CoffSymbol *primary_sec_symbol(const Coff *obj, int secno) {
    const CoffSymbol *fallback = NULL;
    for (u32 i = 0; i < obj->nsymbols; i++) {
        const CoffSymbol *s = &obj->symbols[i];
        if (s->is_aux || s->section != secno || s->aux_kind == COFF_AUX_SECTION) continue;
        if (s->storage_class == COFF_CLASS_STATIC && s->value == 0 && s->type == 0 && s->naux == 0 &&
            s->name[0] == '.') {
            continue;
        }
        if (s->value == 0 && (s->storage_class == COFF_CLASS_EXTERNAL || s->storage_class == COFF_CLASS_STATIC)) {
            if (((s->type >> 4) & 3) == 2) return s;
            if (!fallback) fallback = s;
        }
    }
    return fallback;
}

static const FuncResult *find_func_in_section(const FuncResult *funcs, size_t nfuncs, int secno) {
    for (size_t i = 0; i < nfuncs; i++) {
        if (funcs[i].section == secno) return &funcs[i];
    }
    return NULL;
}

char *rtc_assoc_summary(const Coff *obj, const FuncResult *funcs, size_t nfuncs, int secno) {
    u8 sel = 0;
    int assoc = 0;
    rtc_section_comdat(obj, secno, &sel, &assoc);
    if (sel != COFF_COMDAT_ASSOCIATIVE || assoc <= 0 || assoc > obj->nsections) {
        return xprintf("selection %u (%s)", sel, rtc_selection_name(sel));
    }
    const CoffSection *asec = &obj->sections[assoc - 1];
    const FuncResult *fr = find_func_in_section(funcs, nfuncs, assoc);
    if (fr) {
        if (fr->shared) {
            return xprintf("associated with sec %d (%s) %s (selection %u %s, SHARED kept in %s)", assoc, asec->name,
                           fr->name ? fr->name : "?", sel, rtc_selection_name(sel),
                           fr->owner ? fr->owner->object : "another module");
        }
        if (!fr->pdb) {
            return xprintf("associated with sec %d (%s) %s (selection %u %s, EXTRA)", assoc, asec->name,
                           fr->name ? fr->name : "?", sel, rtc_selection_name(sel));
        }
        return xprintf("associated with sec %d (%s) %s (selection %u %s, module-owned)", assoc, asec->name,
                       fr->name ? fr->name : "?", sel, rtc_selection_name(sel));
    }
    const CoffSymbol *sym = primary_sec_symbol(obj, assoc);
    char *und = sym ? undecorate_name(sym->name) : xstrdup("(unnamed)");
    char *res = xprintf("associated with sec %d (%s) %s (selection %u %s)", assoc, asec->name, und, sel,
                        rtc_selection_name(sel));
    free(und);
    return res;
}

/* ---- name helpers for classes and ctor/dtor matching ----------------------------------------------------------- */

/* Pointer to the last "::" outside angle brackets, or NULL. */
static const char *last_scope_sep(const char *s) {
    const char *last = NULL;
    int angle = 0;
    for (const char *p = s; *p; p++) {
        if (*p == '<') angle++;
        else if (*p == '>' && angle > 0) angle--;
        else if (angle == 0 && p[0] == ':' && p[1] == ':') {
            last = p;
            p++;
        }
    }
    return last;
}

/* Base class identifier of a possibly qualified / templated class name ("ns::Foo<int>" -> "Foo"). */
static char *class_base_ident(const char *cls) {
    const char *sep = last_scope_sep(cls);
    const char *tail = sep ? sep + 2 : cls;
    const char *lt = strchr(tail, '<');
    size_t len = lt ? (size_t)(lt - tail) : strlen(tail);
    while (len && tail[len - 1] == ' ') len--;
    return xstrndup(tail, len);
}

/* Strips template arguments and spaces: "ns::Foo<int>::Bar<char>" -> "ns::Foo::Bar". */
static char *erase_name(const char *name) {
    StrBuf sb = {0};
    int angle = 0;
    for (const char *p = name; *p; p++) {
        if (*p == '<') {
            angle++;
        } else if (*p == '>') {
            if (angle > 0) angle--;
        } else if (angle == 0 && *p != ' ' && *p != '\t') {
            sb_putc(&sb, *p);
        }
    }
    return sb_detach(&sb);
}

/* Classifies a PDB procedure as constructor (1), destructor (2), or neither (0), returning the owning class name. */
static int classify_ctor_dtor(const PdbFunc *f, char **class_out) {
    *class_out = NULL;
    if (f->kind == PDB_THUNK || !*f->name || strchr(f->name, '`')) return 0;
    const char *sep = last_scope_sep(f->name);
    if (!sep || sep == f->name) return 0;
    int kind = 0;
    if (str_prefix(f->mangled, "??0")) kind = 1;
    else if (str_prefix(f->mangled, "??1")) kind = 2;
    else {
        const char *meth = sep + 2;
        char *cls = xstrndup(f->name, (size_t)(sep - f->name));
        char *base = class_base_ident(cls);
        if (meth[0] == '~') {
            size_t blen = strlen(base);
            if (strncmp(meth + 1, base, blen) == 0 && (meth[1 + blen] == 0 || meth[1 + blen] == '<')) kind = 2;
        } else {
            size_t blen = strlen(base);
            if (strncmp(meth, base, blen) == 0 && (meth[blen] == 0 || meth[blen] == '<')) kind = 1;
        }
        free(base);
        if (kind) {
            *class_out = cls;
            return kind;
        }
        free(cls);
        return 0;
    }
    *class_out = xstrndup(f->name, (size_t)(sep - f->name));
    return kind;
}

/* ---- fast TSV column finder ------------------------------------------------------------------------------------ */

static int find_tsv_col(const char *hdr, const char *hdr_end, const char *want) {
    size_t wlen = strlen(want);
    const char *p = hdr;
    if (p + 2 <= hdr_end && p[0] == '#' && p[1] == ' ') p += 2;
    int col = 0;
    while (p < hdr_end) {
        const char *tab = memchr(p, '\t', (size_t)(hdr_end - p));
        const char *ce = tab ? tab : hdr_end;
        size_t clen = (size_t)(ce - p);
        if (clen && p[clen - 1] == '\r') clen--;
        if (clen == wlen && memcmp(p, want, wlen) == 0) return col;
        col++;
        if (!tab) break;
        p = tab + 1;
    }
    return -1;
}

static char *unescape_tsv(const char *s, size_t n) {
    char *out = xmalloc(n + 1);
    size_t w = 0;
    for (size_t i = 0; i < n; i++) {
        if (s[i] == '\\' && i + 1 < n) {
            char c = s[++i];
            if (c == '\\') out[w++] = '\\';
            else if (c == 't') out[w++] = '\t';
            else if (c == 'n') out[w++] = '\n';
            else if (c == 'r') out[w++] = '\r';
            else {
                out[w++] = '\\';
                out[w++] = c;
            }
        } else {
            out[w++] = s[i];
        }
    }
    out[w] = 0;
    return out;
}

static bool parse_hex_field(const char *p, size_t n, u32 *out) {
    if (!n || n >= 24) return false;
    char buf[24];
    memcpy(buf, p, n);
    buf[n] = 0;
    return str_parse_u32(buf, out);
}

/* Parses "key=0xXXXX" inside a types.tsv detail slice. */
static u32 parse_detail_ti(const char *p, size_t n, const char *key) {
    size_t klen = strlen(key);
    for (size_t i = 0; i + klen + 3 <= n; i++) {
        if ((i == 0 || p[i - 1] == ' ' || p[i - 1] == ',') && memcmp(p + i, key, klen) == 0) {
            const char *v = p + i + klen;
            const char *ve = v;
            while (ve < p + n && *ve != ' ' && *ve != ',' && *ve != ')') ve++;
            u32 ti = 0;
            if (parse_hex_field(v, (size_t)(ve - v), &ti)) return ti;
        }
    }
    return 0;
}

/* ---- PDB type + member analysis for non-trivial member arrays -------------------------------------------------- */

typedef enum {
    RTY_NONE = 0,
    RTY_UDT,
    RTY_ARRAY,
    RTY_MODIFIER,
} RtcTyKind;

typedef struct {
    u8 kind;       /* RtcTyKind */
    u8 flags;      /* bit 0: explicit/compgen ctor or vfptr, bit 1: explicit/compgen dtor */
    u8 memo;       /* 0: unvisited, 1: visiting, 2: computed */
    u8 nontrivial; /* bit 0: has ctor, bit 1: has dtor */
    u32 target_ti; /* array -> elem_ti, modifier -> target_ti, fwdref UDT -> complete_ti */
    char *name;    /* only populated for UDTs we need to report */
} RtcTypeSlot;

typedef struct {
    u32 owner_ti;
    u32 target_ti;
} TiEdge;

typedef struct {
    u32 owner_ti;
    u32 elem_ti;
    char *decl;
} CandArrayMember;

typedef struct {
    char *orig_file; /* lower-case path from files.tsv */
    char *cls_name;  /* PDB class name (or erased + "<...>" for templates) */
    char *erased_cls;
    bool is_template;
    u32 pdb_instances;
    u32 mod_lines;   /* C13 lines mod had in orig_file */
    bool has_ctor, has_dtor;
    u32 ctor_va, ctor_line;
    u32 dtor_va, dtor_line;
    /* filled after type/member scan */
    char *array_decl;
    char *elem_name;
    bool elem_has_ctor, elem_has_dtor;
    /* filled after inspecting our source */
    char *our_path;
    bool exists;
    bool included;
    bool def_ctor, def_dtor;
    int sort_rank;
} RtcTrigger;
typedef VEC(RtcTrigger) RtcTriggerVec;

typedef struct {
    char *orig_file;
    char *func_name;
    char *erased_func;
    u32 line;
    u32 mod_lines;
    i32 owner_mod;
    const char *owner_obj;
    char *our_path;
    bool exists;
    bool included;
    bool defined;
    int sort_rank;
} RtcEarlyComdat;
typedef VEC(RtcEarlyComdat) RtcEarlyComdatVec;

typedef struct {
    char *orig_file;
    char *func_name;    /* display name (erased + "<...>" for templates) */
    char *erased_func;
    bool is_template;
    u32 pdb_instances;
    u32 line;
    u32 mod_lines;
    const char *helper; /* "vector ctor (PCH ??_H)" / "vector dtor (??_I)" / "vector del dtor (??_E)" / "vector copy ctor (??__G)" */
    bool immediate;     /* true for ??_I / ??_E / ??__G, false for PCH ??_H */
    char *our_path;
    bool exists;
    bool included;
    bool defined;
    int sort_rank;
} RtcVecCaller;
typedef VEC(RtcVecCaller) RtcVecCallerVec;

typedef struct {
    RtcTypeSlot *slots;
    size_t nslots;
    u32 *edge_off;
    u32 *edge_to;
} TypeGraph;

static u32 unwrap_type(const TypeGraph *g, u32 ti, bool unwrap_arrays) {
    for (int hop = 0; hop < 32 && ti < g->nslots; hop++) {
        const RtcTypeSlot *s = &g->slots[ti];
        if (s->kind == RTY_MODIFIER && s->target_ti) {
            ti = s->target_ti;
        } else if (unwrap_arrays && s->kind == RTY_ARRAY && s->target_ti) {
            ti = s->target_ti;
        } else if (s->kind == RTY_UDT && s->target_ti && s->target_ti != ti) {
            ti = s->target_ti; /* fwdref -> complete */
        } else {
            break;
        }
    }
    return ti;
}

/* Recursively computes bitmask (bit 0 = has ctor, bit 1 = has dtor) for type `ti`. */
static u8 compute_nontrivial(TypeGraph *g, u32 ti) {
    ti = unwrap_type(g, ti, true);
    if (ti >= g->nslots || g->slots[ti].kind != RTY_UDT) return 0;
    RtcTypeSlot *s = &g->slots[ti];
    if (s->memo == 2) return s->nontrivial;
    if (s->memo == 1) return s->flags; /* cycle guard */
    s->memo = 1;
    u8 res = s->flags;
    u32 a = g->edge_off[ti], b = g->edge_off[ti + 1];
    for (u32 k = a; k < b && res != 3; k++) {
        res |= compute_nontrivial(g, g->edge_to[k]);
    }
    s->nontrivial = res;
    s->memo = 2;
    return res;
}

static bool load_mod_files(const char *pdb_dir, i32 target_mod, const char *mod_source, StrMap *orig_hdrs) {
    char *path = path_join(pdb_dir, "files.tsv");
    u8 *data = NULL;
    size_t size = 0;
    bool ok = fs_is_file(path) && fs_read(path, &data, &size);
    free(path);
    if (!ok) return false;
    const char *p = (const char *)data, *end = p + size;
    const char *nl = memchr(p, '\n', (size_t)(end - p));
    if (!nl) {
        free(data);
        return false;
    }
    int c_mod = find_tsv_col(p, nl, "mod");
    int c_file = find_tsv_col(p, nl, "file");
    int c_lines = find_tsv_col(p, nl, "lines");
    if (c_mod < 0 || c_file < 0 || c_lines < 0) {
        free(data);
        return false;
    }
    int max_col = c_mod > c_file ? c_mod : c_file;
    if (c_lines > max_col) max_col = c_lines;
    char mod_str[32];
    int mod_slen = snprintf(mod_str, sizeof mod_str, "%d", target_mod);
    p = nl + 1;
    while (p < end) {
        nl = memchr(p, '\n', (size_t)(end - p));
        const char *le = nl ? nl : end;
        if (le > p && le[-1] == '\r') le--;
        /* Fast prefix check when mod is col 0 (always true in files.tsv). */
        if (c_mod == 0 && ((size_t)(le - p) <= (size_t)mod_slen || memcmp(p, mod_str, (size_t)mod_slen) != 0 ||
                           p[mod_slen] != '\t')) {
            p = nl ? nl + 1 : end;
            continue;
        }
        const char *mp = NULL, *fp = NULL, *lp = NULL;
        size_t mn = 0, fn = 0, ln = 0;
        const char *cp = p;
        for (int ci = 0; ci <= max_col && cp <= le; ci++) {
            const char *tab = memchr(cp, '\t', (size_t)(le - cp));
            const char *ce = tab ? tab : le;
            size_t clen = (size_t)(ce - cp);
            if (ci == c_mod) { mp = cp; mn = clen; }
            if (ci == c_file) { fp = cp; fn = clen; }
            if (ci == c_lines) { lp = cp; ln = clen; }
            if (!tab) break;
            cp = tab + 1;
        }
        if (mn == (size_t)mod_slen && memcmp(mp, mod_str, mn) == 0 && fn > 0) {
            char *f = unescape_tsv(fp, fn);
            if (!str_isuffix(f, ".pch") && (!mod_source || !str_ieq(f, mod_source))) {
                str_lower(f);
                u32 nlines = 0;
                if (ln > 0 && ln < 24) {
                    char lbuf[24];
                    memcpy(lbuf, lp, ln);
                    lbuf[ln] = 0;
                    str_parse_u32(lbuf, &nlines);
                }
                smap_set(orig_hdrs, f, (u64)nlines + 1);
            }
            free(f);
        }
        p = nl ? nl + 1 : end;
    }
    free(data);
    return true;
}

static int cmp_early_comdat(const void *a, const void *b) {
    const RtcEarlyComdat *x = a, *y = b;
    if (x->sort_rank != y->sort_rank) return x->sort_rank < y->sort_rank ? -1 : 1;
    int c = str_icmp(x->orig_file, y->orig_file);
    if (c) return c;
    return strcmp(x->func_name, y->func_name);
}

static int cmp_trigger(const void *a, const void *b) {
    const RtcTrigger *x = a, *y = b;
    bool xi = x->has_dtor && x->elem_has_dtor;
    bool yi = y->has_dtor && y->elem_has_dtor;
    if (xi != yi) return xi ? -1 : 1; /* immediate ??_I triggers before PCH ??_H triggers */
    if (x->is_template != y->is_template) return x->is_template ? 1 : -1;
    if (x->sort_rank != y->sort_rank) return x->sort_rank < y->sort_rank ? -1 : 1;
    int c = str_icmp(x->orig_file, y->orig_file);
    if (c) return c;
    return strcmp(x->cls_name, y->cls_name);
}

static int cmp_vec_caller(const void *a, const void *b) {
    const RtcVecCaller *x = a, *y = b;
    if (x->immediate != y->immediate) return x->immediate ? -1 : 1;
    if (x->is_template != y->is_template) return x->is_template ? 1 : -1;
    if (x->sort_rank != y->sort_rank) return x->sort_rank < y->sort_rank ? -1 : 1;
    int c = str_icmp(x->orig_file, y->orig_file);
    if (c) return c;
    return strcmp(x->func_name, y->func_name);
}

/* Finds header-defined functions that were emitted as the very first .text contribution of another module
 * (typically an extern inline function in a header, which VC9 emits immediately even when uncalled). */
static void find_early_comdats(Ctx *c, const Unit *u, const StrMap *orig_hdrs, const StrMap *our_read,
                               RtcEarlyComdatVec *out) {
    if (!c->tabs.ncontribs || !c->tabs.nmodules) return;
    /* Find the minimum code-contribution VA for every module. */
    U32Map min_code_va = {0};
    for (size_t i = 0; i < c->tabs.ncontribs; i++) {
        const PdbContrib *pc = &c->tabs.contribs[i];
        if (!(pc->characteristics & COFF_SCN_CNT_CODE) || pc->mod < 0) continue;
        u32 key = (u32)pc->mod;
        bool ins = false;
        u64 *slot = umap_put(&min_code_va, key, &ins);
        if (ins || pc->va < (u32)*slot) *slot = pc->va;
    }

    VEC(RulesFuncDefVec) parsed_defs = {0};
    StrMap parsed_idx = {0};
    StrMap dedup = {0};

    for (size_t i = 0; i < c->tabs.nmodules; i++) {
        const PdbModule *m = &c->tabs.modules[i];
        if (m->mod == u->mod->mod || m->mod < 0) continue;
        const u64 *mvp = umap_get(&min_code_va, (u32)m->mod);
        if (!mvp) continue;
        const PdbFunc *fn = pdbtab_func_at(&c->tabs, (u32)*mvp);
        if (!fn || !*fn->file || !fn->line || strchr(fn->name, '`') || strchr(fn->name, '<')) continue;
        if (str_isuffix(fn->file, ".cpp") || str_isuffix(fn->file, ".c")) continue;
        char *fl = xstrdup(fn->file);
        str_lower(fl);
        const u64 *hp = smap_get(orig_hdrs, fl);
        if (!hp) {
            free(fl);
            continue;
        }
        char *erased = erase_name(fn->name);
        char *key = xprintf("%s\t%s", fl, erased);
        bool ins = false;
        smap_put(&dedup, key, &ins);
        free(key);
        if (!ins) {
            free(erased);
            free(fl);
            continue;
        }
        RtcEarlyComdat *ec = vec_push_zero(out);
        ec->orig_file = fl;
        ec->func_name = xstrdup(fn->name);
        ec->erased_func = erased;
        ec->line = fn->line;
        ec->mod_lines = (u32)(*hp - 1);
        ec->owner_mod = m->mod;
        ec->owner_obj = m->object;
        char *mapped = pathmap_apply(&c->paths, ec->orig_file);
        if (mapped) {
            ec->our_path = path_normalise(mapped);
            free(mapped);
            ec->exists = fs_is_file(ec->our_path);
            char *low = xstrdup(ec->our_path);
            str_lower(low);
            ec->included = smap_get(our_read, low) != NULL;
            if (ec->exists) {
                bool pins = false;
                u64 *pslot = smap_put(&parsed_idx, low, &pins);
                if (pins) {
                    RulesFuncDefVec *dv = vec_push_zero(&parsed_defs);
                    *pslot = parsed_defs.len;
                    if (!rules_scan_file_defs(ec->our_path, dv)) rules_funcdefs_free(dv);
                }
                const RulesFuncDefVec *dv = &parsed_defs.data[*pslot - 1];
                for (size_t d = 0; d < dv->len; d++) {
                    if (strcmp(dv->data[d].erased_name, ec->erased_func) == 0) {
                        ec->defined = true;
                        break;
                    }
                }
            }
            free(low);
        }
        if (ec->included && !ec->defined) ec->sort_rank = 0;
        else if (ec->exists && !ec->included) ec->sort_rank = 1;
        else if (!ec->exists) ec->sort_rank = 2;
        else ec->sort_rank = 3;
    }

    if (out->len > 1) qsort(out->data, out->len, sizeof *out->data, cmp_early_comdat);
    for (size_t i = 0; i < parsed_defs.len; i++) rules_funcdefs_free(&parsed_defs.data[i]);
    vec_free(&parsed_defs);
    smap_free(&parsed_idx);
    smap_free(&dedup);
    umap_free(&min_code_va);
}

/* Shortens a templated member array declaration like "Foo<Bar<int>, Baz> m_xArr[32]" to "Foo<...> m_xArr[32]". */
static char *shorten_template_decl(const char *decl) {
    StrBuf sb = {0};
    int angle = 0;
    for (const char *p = decl; *p; p++) {
        if (*p == '<') {
            if (angle == 0) sb_puts(&sb, "<...>");
            angle++;
        } else if (*p == '>') {
            if (angle > 0) angle--;
        } else if (angle == 0) {
            sb_putc(&sb, *p);
        }
    }
    return sb_detach(&sb);
}

static void find_vec_iter_callers(Ctx *c, const Unit *u, const StrMap *orig_hdrs, const StrMap *our_read,
                                  const StrMap *already_seen_keys, RtcVecCallerVec *out) {
    /* Locate the vector constructor/destructor/copy-constructor iterator helpers and all ??_E vector deleting
     * destructors in functions.tsv. */
    U32Map target_kind = {0}; /* VA -> 1: ??_H (PCH), 2: ??_I (imm), 3: ??__G (imm), 4: ??_E (imm) */
    for (size_t i = 0; i < c->tabs.nfuncs; i++) {
        const PdbFunc *f = &c->tabs.funcs[i];
        if (strcmp(f->name, "`vector constructor iterator'") == 0 || str_prefix(f->mangled, "??_H@")) {
            umap_set(&target_kind, f->va, 1);
        } else if (strcmp(f->name, "`vector destructor iterator'") == 0 || str_prefix(f->mangled, "??_I@")) {
            umap_set(&target_kind, f->va, 2);
        } else if (strcmp(f->name, "`vector copy constructor iterator'") == 0 || str_prefix(f->mangled, "??__G@")) {
            umap_set(&target_kind, f->va, 3);
        } else if (str_prefix(f->mangled, "??_E")) {
            umap_set(&target_kind, f->va, 4);
        }
    }
    if (!target_kind.len) {
        umap_free(&target_kind);
        return;
    }
    static const char *const helper_labels[5] = {
        "",
        "vector ctor (PCH ??_H)",
        "vector dtor (immediate ??_I)",
        "vector copy ctor (immediate ??__G)",
        "vector deleting dtor (immediate ??_E)",
    };

    char *xpath = path_join(c->tabs.dir, "xrefs.tsv");
    u8 *xdata = NULL;
    size_t xsize = 0;
    if (!fs_is_file(xpath) || !fs_read(xpath, &xdata, &xsize)) {
        free(xpath);
        umap_free(&target_kind);
        return;
    }
    free(xpath);

    const char *p = (const char *)xdata, *end = p + xsize;
    const char *nl = memchr(p, '\n', (size_t)(end - p));
    if (!nl) {
        free(xdata);
        umap_free(&target_kind);
        return;
    }
    int c_tva = find_tsv_col(p, nl, "target_va");
    int c_kind = find_tsv_col(p, nl, "kind");
    int c_fva = find_tsv_col(p, nl, "func_va");
    if (c_tva < 0 || c_kind < 0 || c_fva < 0) {
        free(xdata);
        umap_free(&target_kind);
        return;
    }
    int max_col = c_tva > c_kind ? c_tva : c_kind;
    if (c_fva > max_col) max_col = c_fva;

    StrMap dedup = {0};
    VEC(RulesFuncDefVec) parsed_defs = {0};
    StrMap parsed_idx = {0};

    p = nl + 1;
    while (p < end) {
        nl = memchr(p, '\n', (size_t)(end - p));
        const char *le = nl ? nl : end;
        if (le > p && le[-1] == '\r') le--;
        u32 tva = 0;
        const u64 *tk = NULL;
        if (c_tva == 0 && (size_t)(le - p) > 10 && p[10] == '\t') {
            if (!parse_hex_field(p, 10, &tva) || !(tk = umap_get(&target_kind, tva))) {
                p = nl ? nl + 1 : end;
                continue;
            }
        }
        const char *tvp = NULL, *kp = NULL, *fvp = NULL;
        size_t tvn = 0, kn = 0, fvn = 0;
        const char *cur = p;
        for (int ci = 0; ci <= max_col && cur <= le; ci++) {
            const char *tab = memchr(cur, '\t', (size_t)(le - cur));
            const char *ce = tab ? tab : le;
            size_t clen = (size_t)(ce - cur);
            if (ci == c_tva) { tvp = cur; tvn = clen; }
            if (ci == c_kind) { kp = cur; kn = clen; }
            if (ci == c_fva) { fvp = cur; fvn = clen; }
            if (!tab) break;
            cur = tab + 1;
        }
        if (!tk && parse_hex_field(tvp, tvn, &tva)) tk = umap_get(&target_kind, tva);
        u32 fva = 0;
        if (tk && kn == 4 && memcmp(kp, "call", 4) == 0 && parse_hex_field(fvp, fvn, &fva)) {
            int kind = (int)*tk;
            const PdbFunc *fn = pdbtab_func_at(&c->tabs, fva);
            if (fn && *fn->file && fn->line && !strchr(fn->name, '`')) {
                char *fl = xstrdup(fn->file);
                str_lower(fl);
                const u64 *hp = smap_get(orig_hdrs, fl);
                if (hp) {
                    char *erased = erase_name(fn->name);
                    char *key = xprintf("%s\t%s", fl, erased);
                    if (!smap_get(already_seen_keys, key)) {
                        bool ins = false;
                        u64 *slot = smap_put(&dedup, key, &ins);
                        if (ins) {
                            RtcVecCaller *vc = vec_push_zero(out);
                            *slot = out->len;
                            vc->orig_file = xstrdup(fl);
                            vc->erased_func = xstrdup(erased);
                            vc->is_template = strchr(fn->name, '<') != NULL;
                            vc->func_name = vc->is_template ? shorten_template_decl(fn->name) : xstrdup(fn->name);
                            vc->pdb_instances = 1;
                            vc->line = fn->line;
                            vc->mod_lines = (u32)(*hp - 1);
                            vc->helper = helper_labels[kind];
                            vc->immediate = (kind != 1);
                        } else {
                            out->data[*slot - 1].pdb_instances++;
                            if (kind != 1) {
                                out->data[*slot - 1].immediate = true;
                                out->data[*slot - 1].helper = helper_labels[kind];
                            }
                        }
                    }
                    free(key);
                    free(erased);
                }
                free(fl);
            }
        }
        p = nl ? nl + 1 : end;
    }
    free(xdata);
    smap_free(&dedup);
    umap_free(&target_kind);

    for (size_t i = 0; i < out->len; i++) {
        RtcVecCaller *vc = &out->data[i];
        char *mapped = pathmap_apply(&c->paths, vc->orig_file);
        if (mapped) {
            vc->our_path = path_normalise(mapped);
            free(mapped);
            vc->exists = fs_is_file(vc->our_path);
            char *low = xstrdup(vc->our_path);
            str_lower(low);
            vc->included = smap_get(our_read, low) != NULL;
            if (vc->exists) {
                bool ins = false;
                u64 *pslot = smap_put(&parsed_idx, low, &ins);
                if (ins) {
                    RulesFuncDefVec *dv = vec_push_zero(&parsed_defs);
                    *pslot = parsed_defs.len;
                    if (!rules_scan_file_defs(vc->our_path, dv)) rules_funcdefs_free(dv);
                }
                const RulesFuncDefVec *dv = &parsed_defs.data[*pslot - 1];
                for (size_t d = 0; d < dv->len; d++) {
                    if (strcmp(dv->data[d].erased_name, vc->erased_func) == 0) {
                        vc->defined = true;
                        break;
                    }
                }
            }
            free(low);
        }
        if (vc->included && !vc->defined) vc->sort_rank = 0;
        else if (vc->exists && !vc->included) vc->sort_rank = 1;
        else if (!vc->exists) vc->sort_rank = 2;
        else vc->sort_rank = 3;
    }
    if (out->len > 1) qsort(out->data, out->len, sizeof *out->data, cmp_vec_caller);

    for (size_t i = 0; i < parsed_defs.len; i++) rules_funcdefs_free(&parsed_defs.data[i]);
    vec_free(&parsed_defs);
    smap_free(&parsed_idx);
    (void)u;
}

static void find_rtc_triggers(Ctx *c, const Unit *u, RtcEarlyComdatVec *early_out, RtcTriggerVec *out,
                              RtcVecCallerVec *callers_out, size_t *n_orig_hdrs_out, size_t *n_our_orig_out) {
    if (n_orig_hdrs_out) *n_orig_hdrs_out = 0;
    if (n_our_orig_out) *n_our_orig_out = 0;
    if (!c->have_tabs || !c->tabs.dir) return;
    StrMap orig_hdrs = {0};
    if (!load_mod_files(c->tabs.dir, u->mod->mod, u->mod->source, &orig_hdrs)) {
        smap_free(&orig_hdrs);
        return;
    }

    /* Index our compiled read_files for fast membership test (needed for early COMDATs, triggers, and callers). */
    StrMap our_read = {0};
    for (size_t i = 0; i < u->read_files.len; i++) smap_set(&our_read, u->read_files.data[i], 1);

    /* Count how many of the original module's headers our compile read. */
    if (n_orig_hdrs_out || n_our_orig_out) {
        size_t n_orig = 0, n_inc = 0;
        for (size_t i = 0; i < orig_hdrs.cap; i++) {
            const char *orig = orig_hdrs.slots[i].key;
            if (!orig) continue;
            n_orig++;
            char *mapped = pathmap_apply(&c->paths, orig);
            if (mapped) {
                char *norm = path_normalise(mapped);
                free(mapped);
                str_lower(norm);
                if (smap_get(&our_read, norm)) n_inc++;
                free(norm);
            }
        }
        if (n_orig_hdrs_out) *n_orig_hdrs_out = n_orig;
        if (n_our_orig_out) *n_our_orig_out = n_inc;
    }

    if (early_out) find_early_comdats(c, u, &orig_hdrs, &our_read, early_out);

    /* Collect all inline ctors/dtors that the PDB places in any header read by u->mod. */
    VEC(RtcTrigger) cands = {0};
    StrMap cand_key_idx = {0}; /* "<file>\t<class>" -> index + 1 in cands */
    StrMap cand_cls_set = {0}; /* class_name -> 1 */
    for (size_t i = 0; i < c->tabs.nfuncs; i++) {
        const PdbFunc *f = &c->tabs.funcs[i];
        if (!*f->file || !f->line) continue;
        char *fl = xstrdup(f->file);
        str_lower(fl);
        const u64 *hp = smap_get(&orig_hdrs, fl);
        if (!hp) {
            free(fl);
            continue;
        }
        char *cls = NULL;
        int ck = classify_ctor_dtor(f, &cls);
        if (!ck) {
            free(fl);
            continue;
        }
        char *key = xprintf("%s\t%s", fl, cls);
        bool ins = false;
        u64 *slot = smap_put(&cand_key_idx, key, &ins);
        RtcTrigger *tr;
        if (ins) {
            tr = vec_push_zero(&cands);
            *slot = cands.len;
            tr->orig_file = fl;
            tr->cls_name = cls;
            tr->mod_lines = (u32)(*hp - 1);
            smap_set(&cand_cls_set, tr->cls_name, 1);
        } else {
            tr = &cands.data[*slot - 1];
            free(fl);
            free(cls);
        }
        free(key);
        if (ck == 1 && !tr->has_ctor) {
            tr->has_ctor = true;
            tr->ctor_va = f->va;
            tr->ctor_line = f->line;
        } else if (ck == 2 && !tr->has_dtor) {
            tr->has_dtor = true;
            tr->dtor_va = f->va;
            tr->dtor_line = f->line;
        }
    }
    smap_free(&cand_key_idx);
    StrMap seen_trigger_funcs = {0};
    if (!cands.len) {
        if (callers_out) find_vec_iter_callers(c, u, &orig_hdrs, &our_read, &seen_trigger_funcs, callers_out);
        smap_free(&seen_trigger_funcs);
        smap_free(&our_read);
        smap_free(&orig_hdrs);
        smap_free(&cand_cls_set);
        vec_free(&cands);
        return;
    }

    /* Load types.tsv into a flat array indexed by TI. */
    char *tpath = path_join(c->tabs.dir, "types.tsv");
    u8 *tdata = NULL;
    size_t tsize = 0;
    if (!fs_is_file(tpath) || !fs_read(tpath, &tdata, &tsize)) {
        free(tpath);
        goto cleanup_cands;
    }
    free(tpath);

    TypeGraph g = {0};
    U32Map cand_ti_set = {0}; /* complete TI of a candidate class -> index into cand_cls_names */
    StrMap cls_to_ti_head = {0};
    typedef struct {
        u32 ti;
        u32 next; /* 1-based next index into ti_links, 0 = end */
    } TiLink;
    VEC(TiLink) ti_links = {0};
    {
        const char *p = (const char *)tdata, *end = p + tsize;
        const char *nl = memchr(p, '\n', (size_t)(end - p));
        if (!nl) {
            free(tdata);
            goto cleanup_cands;
        }
        int c_ti = find_tsv_col(p, nl, "ti_hex");
        int c_kind = find_tsv_col(p, nl, "kind");
        int c_name = find_tsv_col(p, nl, "name");
        int c_fwd = find_tsv_col(p, nl, "fwdref");
        int c_det = find_tsv_col(p, nl, "detail");
        int c_comp = find_tsv_col(p, nl, "complete_hex");
        if (c_ti < 0 || c_kind < 0 || c_name < 0 || c_det < 0) {
            free(tdata);
            goto cleanup_cands;
        }
        int max_col = c_ti;
        if (c_kind > max_col) max_col = c_kind;
        if (c_name > max_col) max_col = c_name;
        if (c_fwd > max_col) max_col = c_fwd;
        if (c_det > max_col) max_col = c_det;
        if (c_comp > max_col) max_col = c_comp;

        /* Pre-size slots array with headroom; grow dynamically as needed. */
        size_t cap = 0x40000;
        g.slots = xcalloc(cap, sizeof *g.slots);
        g.nslots = cap;
        u32 max_ti = 0;

        p = nl + 1;
        while (p < end) {
            nl = memchr(p, '\n', (size_t)(end - p));
            const char *le = nl ? nl : end;
            if (le > p && le[-1] == '\r') le--;
            const char *tip = NULL, *kp = NULL, *np = NULL, *fp = NULL, *dp = NULL, *cp2 = NULL;
            size_t tin = 0, kn = 0, nn = 0, fn = 0, dn = 0, cn2 = 0;
            const char *cur = p;
            for (int ci = 0; ci <= max_col && cur <= le; ci++) {
                const char *tab = memchr(cur, '\t', (size_t)(le - cur));
                const char *ce = tab ? tab : le;
                size_t clen = (size_t)(ce - cur);
                if (ci == c_ti) { tip = cur; tin = clen; }
                if (ci == c_kind) { kp = cur; kn = clen; }
                if (ci == c_name) { np = cur; nn = clen; }
                if (ci == c_fwd) { fp = cur; fn = clen; }
                if (ci == c_det) { dp = cur; dn = clen; }
                if (ci == c_comp) { cp2 = cur; cn2 = clen; }
                if (!tab) break;
                cur = tab + 1;
            }
            u32 ti = 0;
            if (parse_hex_field(tip, tin, &ti) && ti < 0x1000000u) {
                if (ti >= g.nslots) {
                    size_t ncap = g.nslots;
                    while (ti >= ncap) ncap *= 2;
                    g.slots = xrealloc(g.slots, ncap * sizeof *g.slots);
                    memset(g.slots + g.nslots, 0, (ncap - g.nslots) * sizeof *g.slots);
                    g.nslots = ncap;
                }
                if (ti > max_ti) max_ti = ti;
                if ((kn == 5 && memcmp(kp, "class", 5) == 0) || (kn == 9 && memcmp(kp, "structure", 9) == 0) ||
                    (kn == 5 && memcmp(kp, "union", 5) == 0)) {
                    g.slots[ti].kind = RTY_UDT;
                    bool is_fwd = fn == 1 && fp[0] == '1';
                    if (is_fwd && cn2 > 0) {
                        u32 comp = 0;
                        if (parse_hex_field(cp2, cn2, &comp)) g.slots[ti].target_ti = comp;
                    }
                    if (!is_fwd && nn > 0) {
                        char *nm = unescape_tsv(np, nn);
                        g.slots[ti].name = nm;
                        if (smap_get(&cand_cls_set, nm)) {
                            umap_set(&cand_ti_set, ti, 1);
                            u64 *head = smap_put(&cls_to_ti_head, nm, NULL);
                            TiLink lk = {ti, (u32)*head};
                            vec_push(&ti_links, lk);
                            *head = ti_links.len;
                        }
                    }
                } else if (kn == 5 && memcmp(kp, "array", 5) == 0) {
                    g.slots[ti].kind = RTY_ARRAY;
                    g.slots[ti].target_ti = parse_detail_ti(dp, dn, "elem=");
                } else if (kn == 8 && memcmp(kp, "modifier", 8) == 0) {
                    g.slots[ti].kind = RTY_MODIFIER;
                    g.slots[ti].target_ti = parse_detail_ti(dp, dn, "type=");
                }
            }
            p = nl ? nl + 1 : end;
        }
        g.nslots = (size_t)max_ti + 1;
    }
    free(tdata);

    /* Scan members.tsv: collect ctor/dtor/vfptr flags, base/member dependency edges, and candidate array members. */
    VEC(TiEdge) edges = {0};
    VEC(CandArrayMember) cand_arrays = {0};
    char *mpath = path_join(c->tabs.dir, "members.tsv");
    u8 *mdata = NULL;
    size_t msize = 0;
    if (fs_is_file(mpath) && fs_read(mpath, &mdata, &msize)) {
        const char *p = (const char *)mdata, *end = p + msize;
        const char *nl = memchr(p, '\n', (size_t)(end - p));
        if (nl) {
            int c_oti = find_tsv_col(p, nl, "owner_ti_hex");
            int c_own = find_tsv_col(p, nl, "owner");
            int c_kind = find_tsv_col(p, nl, "kind");
            int c_type = find_tsv_col(p, nl, "type_hex");
            int c_name = find_tsv_col(p, nl, "name");
            int c_decl = find_tsv_col(p, nl, "decl");
            if (c_oti >= 0 && c_own >= 0 && c_kind >= 0 && c_type >= 0 && c_name >= 0 && c_decl >= 0) {
                int max_col = c_oti;
                if (c_own > max_col) max_col = c_own;
                if (c_kind > max_col) max_col = c_kind;
                if (c_type > max_col) max_col = c_type;
                if (c_name > max_col) max_col = c_name;
                if (c_decl > max_col) max_col = c_decl;
                p = nl + 1;
                while (p < end) {
                    nl = memchr(p, '\n', (size_t)(end - p));
                    const char *le = nl ? nl : end;
                    if (le > p && le[-1] == '\r') le--;
                    const char *otip = NULL, *ownp = NULL, *kp = NULL, *tp = NULL, *np = NULL, *dp = NULL;
                    size_t otin = 0, ownn = 0, kn = 0, tn = 0, nn = 0, dn = 0;
                    const char *cur = p;
                    for (int ci = 0; ci <= max_col && cur <= le; ci++) {
                        const char *tab = memchr(cur, '\t', (size_t)(le - cur));
                        const char *ce = tab ? tab : le;
                        size_t clen = (size_t)(ce - cur);
                        if (ci == c_oti) { otip = cur; otin = clen; }
                        if (ci == c_own) { ownp = cur; ownn = clen; }
                        if (ci == c_kind) { kp = cur; kn = clen; }
                        if (ci == c_type) { tp = cur; tn = clen; }
                        if (ci == c_name) { np = cur; nn = clen; }
                        if (ci == c_decl) { dp = cur; dn = clen; }
                        if (!tab) break;
                        cur = tab + 1;
                    }
                    u32 oti = 0;
                    if (parse_hex_field(otip, otin, &oti) && oti < g.nslots && g.slots[oti].kind == RTY_UDT) {
                        if ((kn == 6 && memcmp(kp, "method", 6) == 0) ||
                            (kn == 9 && memcmp(kp, "onemethod", 9) == 0)) {
                            if (nn > 0 && ownn > 0) {
                                /* Check if method name matches owner's base ident (ctor) or '~' + base (dtor). */
                                const char *obase = ownp;
                                int angle = 0;
                                for (size_t k = 0; k + 1 < ownn; k++) {
                                    if (ownp[k] == '<') angle++;
                                    else if (ownp[k] == '>' && angle > 0) angle--;
                                    else if (angle == 0 && ownp[k] == ':' && ownp[k + 1] == ':') obase = ownp + k + 2;
                                }
                                size_t olen = (size_t)((ownp + ownn) - obase);
                                const char *lt = memchr(obase, '<', olen);
                                if (lt) olen = (size_t)(lt - obase);
                                if (np[0] == '~') {
                                    if (nn > 1 && nn - 1 >= olen && memcmp(np + 1, obase, olen) == 0 &&
                                        (nn - 1 == olen || np[1 + olen] == '<')) {
                                        g.slots[oti].flags |= 2;
                                    }
                                } else if (nn >= olen && memcmp(np, obase, olen) == 0 &&
                                           (nn == olen || np[olen] == '<')) {
                                    g.slots[oti].flags |= 1;
                                }
                            }
                        } else if (kn == 5 && memcmp(kp, "vfptr", 5) == 0) {
                            g.slots[oti].flags |= 1;
                        } else if ((kn == 6 && memcmp(kp, "member", 6) == 0) ||
                                   (kn == 4 && memcmp(kp, "base", 4) == 0) ||
                                   (kn == 5 && memcmp(kp, "vbase", 5) == 0) ||
                                   (kn == 6 && memcmp(kp, "ivbase", 6) == 0)) {
                            u32 mti = 0;
                            if (parse_hex_field(tp, tn, &mti) && mti < g.nslots) {
                                u32 raw_mti = unwrap_type(&g, mti, false);
                                u32 elem_ti = unwrap_type(&g, mti, true);
                                if (elem_ti < g.nslots && g.slots[elem_ti].kind == RTY_UDT) {
                                    TiEdge e = {oti, elem_ti};
                                    vec_push(&edges, e);
                                }
                                if (kn == 6 && memcmp(kp, "member", 6) == 0 && umap_get(&cand_ti_set, oti) &&
                                    raw_mti < g.nslots && g.slots[raw_mti].kind == RTY_ARRAY &&
                                    elem_ti < g.nslots && g.slots[elem_ti].kind == RTY_UDT) {
                                    CandArrayMember cam = {oti, elem_ti, unescape_tsv(dp, dn)};
                                    vec_push(&cand_arrays, cam);
                                }
                            }
                        }
                    }
                    p = nl ? nl + 1 : end;
                }
            }
        }
        free(mdata);
    }
    free(mpath);

    /* Build CSR adjacency for recursive non-triviality check. */
    g.edge_off = xcalloc(g.nslots + 1, sizeof *g.edge_off);
    for (size_t i = 0; i < edges.len; i++) g.edge_off[edges.data[i].owner_ti + 1]++;
    for (size_t i = 0; i < g.nslots; i++) g.edge_off[i + 1] += g.edge_off[i];
    g.edge_to = xmalloc((edges.len ? edges.len : 1) * sizeof *g.edge_to);
    u32 *cursor = xmalloc((g.nslots ? g.nslots : 1) * sizeof *cursor);
    memcpy(cursor, g.edge_off, g.nslots * sizeof *cursor);
    for (size_t i = 0; i < edges.len; i++) g.edge_to[cursor[edges.data[i].owner_ti]++] = edges.data[i].target_ti;
    free(cursor);
    vec_free(&edges);

    /* Cache parsed function definitions per local header file. */
    VEC(RulesFuncDefVec) parsed_defs = {0};
    StrMap parsed_idx = {0}; /* lower path -> index + 1 in parsed_defs */
    StrMap out_dedup = {0};  /* "<file>\t<erased_cls>" -> index + 1 in out */

    /* Match candidate classes against their non-trivial member arrays, grouping template instances by erased class. */
    for (size_t i = 0; i < cands.len; i++) {
        RtcTrigger *tr = &cands.data[i];
        const u64 *head = smap_get(&cls_to_ti_head, tr->cls_name);
        if (!head) continue;
        bool matched = false;
        for (u32 idx = (u32)*head; idx && !matched; idx = ti_links.data[idx - 1].next) {
            u32 cti = ti_links.data[idx - 1].ti;
            for (size_t k = 0; k < cand_arrays.len; k++) {
                const CandArrayMember *cam = &cand_arrays.data[k];
                if (cam->owner_ti != cti) continue;
                u8 nt = compute_nontrivial(&g, cam->elem_ti);
                if (!nt) continue;
                bool ctor_hit = tr->has_ctor && (nt & 1);
                bool dtor_hit = tr->has_dtor && (nt & 2);
                if (!ctor_hit && !dtor_hit) continue;
                tr->is_template = strchr(tr->cls_name, '<') != NULL;
                tr->array_decl = tr->is_template ? shorten_template_decl(cam->decl) : xstrdup(cam->decl);
                tr->elem_name = xstrdup(g.slots[cam->elem_ti].name ? g.slots[cam->elem_ti].name : "?");
                tr->elem_has_ctor = (nt & 1) != 0;
                tr->elem_has_dtor = (nt & 2) != 0;
                matched = true;
                break;
            }
        }
        if (!matched) continue;

        char *cls_erased = erase_name(tr->cls_name);
        char *base = class_base_ident(tr->cls_name);
        char *want_ctor = xprintf("%s::%s", cls_erased, base);
        char *want_dtor = xprintf("%s::~%s", cls_erased, base);
        char *k_ctor = xprintf("%s\t%s", tr->orig_file, want_ctor);
        char *k_dtor = xprintf("%s\t%s", tr->orig_file, want_dtor);
        smap_set(&seen_trigger_funcs, k_ctor, 1);
        smap_set(&seen_trigger_funcs, k_dtor, 1);
        free(k_ctor);
        free(k_dtor);

        char *dkey = xprintf("%s\t%s", tr->orig_file, cls_erased);
        bool ins_out = false;
        u64 *dslot = smap_put(&out_dedup, dkey, &ins_out);
        free(dkey);
        if (!ins_out) {
            RtcTrigger *prev = &out->data[*dslot - 1];
            prev->pdb_instances++;
            if (tr->has_ctor && !prev->has_ctor) {
                prev->has_ctor = true;
                prev->ctor_va = tr->ctor_va;
                prev->ctor_line = tr->ctor_line;
            }
            if (tr->has_dtor && !prev->has_dtor) {
                prev->has_dtor = true;
                prev->dtor_va = tr->dtor_va;
                prev->dtor_line = tr->dtor_line;
            }
            prev->elem_has_ctor |= tr->elem_has_ctor;
            prev->elem_has_dtor |= tr->elem_has_dtor;
            free(want_dtor);
            free(want_ctor);
            free(base);
            free(cls_erased);
            continue;
        }
        tr->erased_cls = cls_erased;
        tr->pdb_instances = 1;
        if (tr->is_template) {
            char *short_cls = shorten_template_decl(tr->cls_name);
            free(tr->cls_name);
            tr->cls_name = short_cls;
        }

        /* Check whether our source includes the header and defines the inline ctor/dtor. */
        char *mapped = pathmap_apply(&c->paths, tr->orig_file);
        if (mapped) {
            char *norm = path_normalise(mapped);
            free(mapped);
            tr->our_path = norm;
            tr->exists = fs_is_file(tr->our_path);
            char *low = xstrdup(tr->our_path);
            str_lower(low);
            tr->included = smap_get(&our_read, low) != NULL;
            if (tr->exists) {
                bool ins = false;
                u64 *pslot = smap_put(&parsed_idx, low, &ins);
                if (ins) {
                    RulesFuncDefVec *dv = vec_push_zero(&parsed_defs);
                    *pslot = parsed_defs.len;
                    if (!rules_scan_file_defs(tr->our_path, dv)) rules_funcdefs_free(dv);
                }
                const RulesFuncDefVec *dv = &parsed_defs.data[*pslot - 1];
                for (size_t d = 0; d < dv->len; d++) {
                    const char *en = dv->data[d].erased_name;
                    if (strcmp(en, want_ctor) == 0) tr->def_ctor = true;
                    if (strcmp(en, want_dtor) == 0) tr->def_dtor = true;
                }
            }
            free(low);
        }
        free(want_dtor);
        free(want_ctor);
        free(base);

        bool need_ctor_def = tr->has_ctor && tr->elem_has_ctor && !tr->def_ctor;
        bool need_dtor_def = tr->has_dtor && tr->elem_has_dtor && !tr->def_dtor;
        if (tr->included && (need_ctor_def || need_dtor_def)) tr->sort_rank = 0;      /* smoking gun */
        else if (tr->exists && !tr->included) tr->sort_rank = 1;                       /* on disk, not included */
        else if (!tr->exists) tr->sort_rank = 2;                                       /* missing header */
        else tr->sort_rank = 3;                                                        /* already included & defined */

        vec_push(out, *tr);
        *dslot = out->len;
        memset(tr, 0, sizeof *tr);
    }

    if (out->len > 1) qsort(out->data, out->len, sizeof *out->data, cmp_trigger);
    if (callers_out) find_vec_iter_callers(c, u, &orig_hdrs, &our_read, &seen_trigger_funcs, callers_out);

    smap_free(&out_dedup);
    for (size_t i = 0; i < parsed_defs.len; i++) rules_funcdefs_free(&parsed_defs.data[i]);
    vec_free(&parsed_defs);
    smap_free(&parsed_idx);
    for (size_t i = 0; i < cand_arrays.len; i++) free(cand_arrays.data[i].decl);
    vec_free(&cand_arrays);
    for (size_t i = 0; i < g.nslots; i++) free(g.slots[i].name);
    free(g.slots);
    free(g.edge_off);
    free(g.edge_to);
    vec_free(&ti_links);
    smap_free(&cls_to_ti_head);
    umap_free(&cand_ti_set);

cleanup_cands:
    smap_free(&seen_trigger_funcs);
    smap_free(&our_read);
    smap_free(&orig_hdrs);
    for (size_t i = 0; i < cands.len; i++) {
        free(cands.data[i].orig_file);
        free(cands.data[i].cls_name);
        free(cands.data[i].erased_cls);
        free(cands.data[i].array_decl);
        free(cands.data[i].elem_name);
        free(cands.data[i].our_path);
    }
    vec_free(&cands);
    smap_free(&cand_cls_set);
}

static void trigger_free_list(RtcTriggerVec *v) {
    for (size_t i = 0; i < v->len; i++) {
        free(v->data[i].orig_file);
        free(v->data[i].cls_name);
        free(v->data[i].erased_cls);
        free(v->data[i].array_decl);
        free(v->data[i].elem_name);
        free(v->data[i].our_path);
    }
    vec_free(v);
}

static void early_free_list(RtcEarlyComdatVec *v) {
    for (size_t i = 0; i < v->len; i++) {
        free(v->data[i].orig_file);
        free(v->data[i].func_name);
        free(v->data[i].erased_func);
        free(v->data[i].our_path);
    }
    vec_free(v);
}

static bool obj_defines_symbol_prefix(const Coff *obj, const char *prefix) {
    if (!obj) return false;
    for (u32 i = 0; i < obj->nsymbols; i++) {
        const CoffSymbol *s = &obj->symbols[i];
        if (s->is_aux || s->section <= 0) continue;
        if (str_prefix(s->name, prefix)) return true;
    }
    return false;
}

static bool cmd_uses_pch(const char *cmd) {
    if (!cmd) return false;
    return strstr(cmd, "-Yu") != NULL || strstr(cmd, "/Yu") != NULL;
}

static void callers_free_list(RtcVecCallerVec *v) {
    for (size_t i = 0; i < v->len; i++) {
        free(v->data[i].orig_file);
        free(v->data[i].func_name);
        free(v->data[i].erased_func);
        free(v->data[i].our_path);
    }
    vec_free(v);
}

static const char *rel_or_orig(const Ctx *c, const char *our_path, const char *orig) {
    if (our_path && c->root) {
        size_t n = strlen(c->root);
        if (str_iprefix(our_path, c->root) && our_path[n] == '\\') return our_path + n + 1;
    }
    return orig;
}

static u32 target_rtc_ptr(Ctx *c, u32 va) {
    u32 field = 0;
    if (!c->have_pe || !pe_reloc_at(&c->relocs, va - c->pe.image_base) || !pe_read_u32(&c->pe, va, &field)) return 0;
    return pdbtab_follow_thunks(&c->tabs, field);
}

void rtc_diagnose_unit(Ctx *c, const Unit *u, const Coff *obj, const UnitResult *r, FILE *out) {
    /* 1. Report our object's .rtc$ sections and their COMDAT associations. */
    size_t n_obj_rtc = 0;
    for (u16 n = 1; n <= obj->nsections; n++) {
        const CoffSection *sec = &obj->sections[n - 1];
        if (!str_prefix(sec->name, ".rtc$")) continue;
        n_obj_rtc++;
        const CoffSymbol *rs = sec->nrelocs == 1 ? coff_symbol(obj, sec->relocs[0].symbol) : NULL;
        char *ref = rs ? undecorate_name(rs->name) : xstrdup("?");
        char *assoc = rtc_assoc_summary(obj, r->funcs, r->nfuncs, n);
        fprintf(out, "rtc: our %s (%s) -> %s\n", sec->name, ref, assoc);
        free(assoc);
        free(ref);
    }
    if (!n_obj_rtc) fprintf(out, "rtc: our object has no .rtc$ sections\n");

    /* 2. Report whether the target module has any .rtc contributions. */
    StrBuf target_rtcs = {0};
    u32 n_target_rtc = 0;
    for (size_t i = 0; i < c->tabs.ncontribs; i++) {
        const PdbContrib *pc = &c->tabs.contribs[i];
        if (pc->mod != u->mod->mod || pc->size != 4 || (pc->characteristics & COFF_SCN_CNT_CODE)) continue;
        u32 ptr = target_rtc_ptr(c, pc->va);
        const PdbFunc *f = ptr ? pdbtab_func_at(&c->tabs, ptr) : NULL;
        if (!f || !str_prefix(f->name, "_RTC_")) continue;
        if (n_target_rtc) sb_puts(&target_rtcs, ", ");
        sb_printf(&target_rtcs, "0x%08X (%s)", pc->va, f->name);
        n_target_rtc++;
    }
    if (n_target_rtc) {
        fprintf(out, "rtc: target module %s (mod %d) has %u .rtc contribution%s: %s\n", u->mod->object, u->mod->mod,
                n_target_rtc, n_target_rtc == 1 ? "" : "s", sb_cstr(&target_rtcs));
        sb_free(&target_rtcs);
        return;
    }
    sb_free(&target_rtcs);
    fprintf(out, "rtc: target module %s (mod %d) has no .rtc contribution\n", u->mod->object, u->mod->mod);

    /* 3. Target has no .rtc contribution: diagnose all three VC9 mechanisms:
     *    (a) early header COMDAT (extern inline emitted before unit code),
     *    (b) immediate synthetic helpers (??_I / ??_E / ??__G),
     *    (c) PCH ??_H ex-stream offset race (when compiling with -Yu). */
    RtcEarlyComdatVec early = {0};
    RtcTriggerVec triggers = {0};
    RtcVecCallerVec callers = {0};
    size_t n_orig_hdrs = 0, n_our_orig = 0;
    find_rtc_triggers(c, u, &early, &triggers, &callers, &n_orig_hdrs, &n_our_orig);

    if (early.len) {
        fprintf(out, "rtc: header early COMDAT%s (extern inline emitted before unit code, %zu):\n",
                early.len == 1 ? "" : "s", early.len);
        for (size_t i = 0; i < early.len; i++) {
            const RtcEarlyComdat *ec = &early.data[i];
            const char *state = !ec->exists    ? "header missing from src"
                                : !ec->included ? (ec->defined ? "header in src, not included; defined"
                                                               : "header in src, not included; NOT defined")
                                : ec->defined   ? "included, defined"
                                                : "included, NOT defined";
            fprintf(out, "  %s  %s  (L%u; first .text of %s mod %d)%s  [%s]\n",
                    rel_or_orig(c, ec->our_path, ec->orig_file), ec->func_name, ec->line, ec->owner_obj,
                    ec->owner_mod, ec->mod_lines ? " (has lines)" : "", state);
        }
    }

    if (cmd_uses_pch(u->mod->cmd)) {
        bool have_vec_ctor = obj_defines_symbol_prefix(obj, "??_H@");
        if (have_vec_ctor) {
            fprintf(out,
                    "rtc: PCH ??_H ex-offset race: our object emits ??_H AFTER unit code (header inline IL before "
                    "first .cpp function < PCH ??_H offset; included %zu/%zu original headers); include remaining "
                    "original headers and/or define missing inline bodies in included headers\n",
                    n_our_orig, n_orig_hdrs);
        } else {
            fprintf(out,
                    "rtc: PCH ??_H ex-offset race: our object does not emit ??_H yet (included %zu/%zu original "
                    "headers); include/define a header inline referencing ??_H below and enough original header "
                    "inline IL before the first .cpp function to reach the PCH ??_H offset\n",
                    n_our_orig, n_orig_hdrs);
        }
    }

    if (!triggers.len) {
        fprintf(out, "rtc: no header-inline ctor/dtor with a non-trivial member array found in %s's PDB file list\n",
                u->mod->object);
    } else {
        fprintf(out,
                "rtc: likely triggers (%zu class%s in original headers with non-trivial member arrays and inline "
                "ctor/dtor):\n",
                triggers.len, triggers.len == 1 ? "" : "es");
        for (size_t i = 0; i < triggers.len; i++) {
            const RtcTrigger *tr = &triggers.data[i];
            StrBuf which = {0};
            if (tr->has_ctor && tr->elem_has_ctor) sb_printf(&which, "ctor@L%u", tr->ctor_line);
            if (tr->has_dtor && tr->elem_has_dtor) {
                if (which.len) sb_puts(&which, ", ");
                sb_printf(&which, "dtor@L%u", tr->dtor_line);
            }
            const char *mech = (tr->has_dtor && tr->elem_has_dtor) ? "immediate ??_I" : "PCH ??_H race";
            StrBuf state = {0};
            if (!tr->exists) {
                sb_puts(&state, "header missing from src");
            } else if (!tr->included) {
                sb_puts(&state, "header in src, not included");
                if (tr->def_ctor || tr->def_dtor) sb_puts(&state, "; defined");
                else sb_puts(&state, "; ctor/dtor not defined");
            } else {
                bool miss_c = tr->has_ctor && tr->elem_has_ctor && !tr->def_ctor;
                bool miss_d = tr->has_dtor && tr->elem_has_dtor && !tr->def_dtor;
                if (!miss_c && !miss_d) {
                    sb_puts(&state, "included, defined");
                } else {
                    sb_puts(&state, "included, ");
                    if (miss_c && miss_d) sb_puts(&state, "inline ctor & dtor NOT defined");
                    else if (miss_c) sb_puts(&state, "inline ctor NOT defined");
                    else sb_puts(&state, "inline dtor NOT defined");
                }
            }
            if (tr->is_template) {
                fprintf(out, "  %s  %s  (%s; %s; %s; template, %u PDB instance%s)%s  [%s]\n",
                        rel_or_orig(c, tr->our_path, tr->orig_file), tr->cls_name, tr->array_decl, sb_cstr(&which),
                        mech, tr->pdb_instances, tr->pdb_instances == 1 ? "" : "s",
                        tr->mod_lines ? " (has lines)" : "", sb_cstr(&state));
            } else {
                fprintf(out, "  %s  %s  (%s; %s; %s)%s  [%s]\n", rel_or_orig(c, tr->our_path, tr->orig_file),
                        tr->cls_name, tr->array_decl, sb_cstr(&which), mech, tr->mod_lines ? " (has lines)" : "",
                        sb_cstr(&state));
            }
            sb_free(&which);
            sb_free(&state);
        }
    }
    if (callers.len) {
        fprintf(out, "rtc: other header-inline callers of vector helpers (%zu):\n", callers.len);
        for (size_t i = 0; i < callers.len; i++) {
            const RtcVecCaller *vc = &callers.data[i];
            const char *state = !vc->exists    ? "header missing from src"
                                : !vc->included ? (vc->defined ? "header in src, not included; defined"
                                                               : "header in src, not included; not defined")
                                : vc->defined   ? "included, defined"
                                                : "included, NOT defined";
            if (vc->is_template) {
                fprintf(out, "  %s  %s  (L%u, calls %s; template, %u PDB instance%s)%s  [%s]\n",
                        rel_or_orig(c, vc->our_path, vc->orig_file), vc->func_name, vc->line, vc->helper,
                        vc->pdb_instances, vc->pdb_instances == 1 ? "" : "s", vc->mod_lines ? " (has lines)" : "",
                        state);
            } else {
                fprintf(out, "  %s  %s  (L%u, calls %s)%s  [%s]\n", rel_or_orig(c, vc->our_path, vc->orig_file),
                        vc->func_name, vc->line, vc->helper, vc->mod_lines ? " (has lines)" : "", state);
            }
        }
    }
    callers_free_list(&callers);
    trigger_free_list(&triggers);
    early_free_list(&early);
}
