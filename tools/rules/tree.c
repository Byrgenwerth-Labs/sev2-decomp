/* The checks that span files or read the PDB's types: types defined once (R1), globals declared once (R2),
 * addresses annotated once, placeholder and invented names (R7), class members against the PDB (R13, R17, R1)
 * and volatile globals (R17). */
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "internal.h"

typedef struct {
    const char *key;
    SrcFile *f;
    u32 idx; /* into the file's classes, externs or annots */
} Site;
typedef VEC(Site) SiteVec;

static int site_cmp(const void *a, const void *b) {
    const Site *x = a, *y = b;
    int c = strcmp(x->key, y->key);
    if (c) return c;
    if (x->f->header != y->f->header) return x->f->header ? -1 : 1; /* the header first: the home */
    c = str_icmp(x->f->path, y->f->path);
    if (c) return c;
    return x->idx < y->idx ? -1 : x->idx > y->idx;
}

static const char *kw_name(u8 kw) {
    return kw == KEY_CLASS ? "class" : kw == KEY_STRUCT ? "struct" : kw == KEY_UNION ? "union" : "enum";
}

/* ---- R1: one definition per type -------------------------------------------------------------------------------- */

static void types_once(Run *run) {
    SiteVec sites = {0};
    for (size_t i = 0; i < run->files.len; i++) {
        SrcFile *f = run->files.data[i];
        for (size_t c = 0; c < f->classes.len; c++) {
            const ClassDef *cd = &f->classes.data[c];
            if (cd->anonymous || cd->local) continue;
            Site s = {cd->key, f, (u32)c};
            vec_push(&sites, s);
        }
    }
    if (sites.len) qsort(sites.data, sites.len, sizeof *sites.data, site_cmp);
    /* A unit's definition of a type a header defines is the copy; between headers, or between units, every
     * definition is reported, naming another. The headers sort first in a group. */
    for (size_t i = 0; i < sites.len;) {
        size_t j = i + 1, headers = 0;
        while (j < sites.len && strcmp(sites.data[j].key, sites.data[i].key) == 0) j++;
        for (size_t k = i; k < j; k++) headers += sites.data[k].f->header;
        for (size_t k = i; k < j && j - i > 1; k++) {
            const Site *s = &sites.data[k];
            if (s->f->header && headers == 1) continue;
            const Site *other = &sites.data[k == i ? i + 1 : i];
            if (!s->f->header && headers) other = &sites.data[i];
            const ClassDef *cd = &s->f->classes.data[s->idx];
            rl_finding(run, s->f, cd->line, "R1", RULES_ERROR,
                       "%s `%s` is defined again (also at %s:%u): one definition, in its header", kw_name(cd->kw),
                       cd->name, other->f->path, other->f->classes.data[other->idx].line);
        }
        i = j;
    }
    /* the class keyword of forward declarations against the definitions */
    StrMap def_kw = {0};
    for (size_t i = 0; i < sites.len; i++) {
        const ClassDef *cd = &sites.data[i].f->classes.data[sites.data[i].idx];
        bool ins;
        u64 *v = smap_put(&def_kw, cd->key, &ins);
        if (ins) *v = (u64)cd->kw | (u64)i << 8;
    }
    for (size_t i = 0; i < run->files.len; i++) {
        SrcFile *f = run->files.data[i];
        if (!f->target) continue;
        for (size_t d = 0; d < f->fwds.len; d++) {
            const FwdDecl *fd = &f->fwds.data[d];
            u64 *v = smap_get(&def_kw, fd->key);
            if (v && (u8)(*v & 0xFF) != fd->kw && fd->kw != KEY_ENUM) {
                const Site *s = &sites.data[*v >> 8];
                rl_finding(run, f, fd->line, "R1", RULES_ERROR,
                           "`%s %s;` but %s:%u defines it as a %s: the keyword is part of the decorated name",
                           kw_name(fd->kw), fd->name, s->f->path, s->f->classes.data[s->idx].line,
                           kw_name((u8)(*v & 0xFF)));
            }
        }
    }
    /* a forward declaration the tree defines was compared above; the rest are compared with the PDB */
    for (size_t i = 0; i < run->files.len; i++) {
        SrcFile *f = run->files.data[i];
        for (size_t d = 0; d < f->fwds.len; d++)
            f->fwds.data[d].defined = smap_get(&def_kw, f->fwds.data[d].key) != NULL;
    }
    smap_free(&def_kw);
    vec_free(&sites);
}

/* The keyword the PDB records for a type (LF_CLASS, LF_STRUCTURE, LF_UNION, LF_ENUM), against the source's. */
static void keyword_vs_pdb(Run *run, SrcFile *f, const char *key, const char *name, u8 kw, u32 line) {
    u32 kinds = rl_pdb_type_kinds(run, key);
    u32 mask = kinds & 0xFF ? kinds & 0xFF : (kinds >> 8) & 0xFF;
    if (!mask || (mask & kw)) return;
    u8 pdb_kw = mask & KEY_CLASS ? KEY_CLASS : mask & KEY_STRUCT ? KEY_STRUCT : mask & KEY_UNION ? KEY_UNION : KEY_ENUM;
    rl_finding(run, f, line, "R1", RULES_ERROR,
               "`%s %s`: the PDB's %s is a %s (the keyword is part of the decorated name)", kw_name(kw), name, name,
               kw_name(pdb_kw));
}

/* The unit's path under src\ ("Asura\Independent\Foo.cpp"), or the shown path. */
static const char *unit_rel(const SrcFile *f) { return str_iprefix(f->path, "src\\") ? f->path + 4 : f->path; }

static void types_vs_pdb(Run *run) {
    bool have = false;
    for (size_t i = 0; i < run->files.len && !have; i++) {
        SrcFile *f = run->files.data[i];
        have = f->target && (f->classes.len || f->fwds.len);
    }
    if (!have || !rl_pdb_types(run)) return;
    /* the classes a unit defines that the PDB has: the functions table tells whether they are shared */
    for (size_t i = 0; i < run->files.len; i++) {
        SrcFile *f = run->files.data[i];
        if (!f->target || f->header) continue;
        for (size_t c = 0; c < f->classes.len; c++) {
            const ClassDef *cd = &f->classes.data[c];
            if (cd->anonymous || cd->local || !rl_pdb_type_known(run, cd->key, cd->templated)) continue;
            char *er = rl_name_erased(cd->key);
            rl_pdb_want_class(run, er);
            free(er);
        }
    }
    for (size_t i = 0; i < run->files.len; i++) {
        SrcFile *f = run->files.data[i];
        if (!f->target) continue;
        for (size_t c = 0; c < f->classes.len; c++) {
            const ClassDef *cd = &f->classes.data[c];
            if (cd->anonymous || cd->local) continue;
            bool known = rl_pdb_type_known(run, cd->key, cd->templated);
            if (!known) {
                if (!rl_marked(&f->guesses, cd->line, NULL)) {
                    rl_finding(run, f, cd->line, "R7", RULES_WARNING,
                               "%s `%s` is not a type of the PDB: an invented name is marked once with // guess: "
                               "<evidence>",
                               kw_name(cd->kw), cd->name);
                }
                continue;
            }
            if (!cd->templated) keyword_vs_pdb(run, f, cd->key, cd->name, cd->kw, cd->line);
            if (f->header) continue;
            char *er = rl_name_erased(cd->key);
            bool header = false, elsewhere = false;
            bool evidence = rl_pdb_class_shared(run, er, unit_rel(f), &header, &elsewhere);
            free(er);
            if (header || elsewhere) {
                rl_finding(run, f, cd->line, "R1", RULES_ERROR,
                           "%s `%s` is defined in a unit, but the PDB shows it shared (%s): define it once, in its "
                           "header",
                           kw_name(cd->kw), cd->name, header ? "methods in a header" : "methods in other modules");
            } else {
                rl_finding(run, f, cd->line, "R1", RULES_WARNING,
                           "%s `%s` is defined in a unit: right only if no other unit uses it (%s)", kw_name(cd->kw),
                           cd->name,
                           evidence ? "the PDB shows no method of it elsewhere" : "no PDB evidence either way");
            }
        }
        for (size_t d = 0; d < f->fwds.len; d++) {
            const FwdDecl *fd = &f->fwds.data[d];
            if (fd->kw != KEY_ENUM && !fd->defined) keyword_vs_pdb(run, f, fd->key, fd->name, fd->kw, fd->line);
        }
    }
}

/* ---- R13, R17, R1: members against the PDB ---------------------------------------------------------------------- */

static bool digits_or_hex_tail(const char *s) {
    if (*s == '_') s++;
    for (; *s; s++) {
        if (!isxdigit((unsigned char)*s) && *s != 'x' && *s != 'X') return false;
    }
    return true;
}

/* vfunc3, Virtual12, dummy, dummy2, pad4, unk1, unknown3 (case-insensitive; an m_ or _ prefix allowed) */
static bool dummy_name(const char *name, bool virt) {
    const char *s = name;
    if (str_iprefix(s, "m_")) s += 2;
    while (*s == '_') s++;
    static const char *const ANY[] = {"dummy", "pad", "padding", "unk", "unknown", "spare"};
    for (size_t i = 0; i < COUNTOF(ANY); i++) {
        if (str_iprefix(s, ANY[i]) && digits_or_hex_tail(s + strlen(ANY[i]))) return true;
    }
    if (virt) {
        static const char *const V[] = {"vfunc", "virtual", "vf", "vfn", "func"};
        for (size_t i = 0; i < COUNTOF(V); i++) {
            size_t n = strlen(V[i]);
            if (strlen(s) > n && str_iprefix(s, V[i]) && digits_or_hex_tail(s + n)) return true;
        }
    }
    return false;
}

static void members_vs_pdb(Run *run) {
    for (size_t i = 0; i < run->files.len; i++) {
        SrcFile *f = run->files.data[i];
        if (!f->target) continue;
        for (size_t c = 0; c < f->classes.len; c++) {
            const ClassDef *cd = &f->classes.data[c];
            u32 own = cd->anonymous ? cd->owner : (u32)c;
            if (own == NONE || cd->local) continue;
            char *er = rl_name_erased(f->classes.data[own].key);
            rl_pdb_want_owner(run, er);
            free(er);
        }
    }
    for (size_t i = 0; i < run->files.len; i++) {
        SrcFile *f = run->files.data[i];
        if (!f->target) continue;
        for (size_t c = 0; c < f->classes.len; c++) {
            const ClassDef *cd = &f->classes.data[c];
            if (cd->local) continue;
            u32 own = cd->anonymous ? cd->owner : (u32)c;
            const ClassDef *oc = own == NONE ? NULL : &f->classes.data[own];
            char *er = oc ? rl_name_erased(oc->key) : NULL;
            for (size_t k = 0; k < cd->members.len; k++) {
                const Member *m = &cd->members.data[k];
                if (m->typedef_) continue;
                PdbMember pm = er ? rl_pdb_member(run, er, m->name) : (PdbMember){0};
                const char *cname = oc ? oc->name : "(anonymous)";
                if (dummy_name(m->name, m->virt) && !(pm.known && pm.has) && (m->virt || !m->func)) {
                    if (m->virt) {
                        rl_finding(run, f, m->line, "R13", RULES_ERROR,
                                   "virtual `%s` of %s: a padding virtual (every declared virtual is a slot of the "
                                   "binary's vtable)",
                                   m->name, cname);
                    } else {
                        rl_finding(run, f, m->line, "R17", RULES_ERROR,
                                   "member `%s` of %s: a padding member (the PDB gives every member)", m->name, cname);
                    }
                    continue;
                }
                if (pm.known) {
                    if (m->virt && !pm.virt) {
                        rl_finding(run, f, m->line, "R13", RULES_ERROR,
                                   "virtual `%s`: the PDB's %s has no virtual method of that name", m->name, cname);
                    } else if (!pm.has && !cd->anonymous) {
                        rl_finding(run, f, m->line, "R1", RULES_WARNING,
                                   "`%s` is not a member of the PDB's %s (in any of its definitions)", m->name, cname);
                    }
                }
                if (m->vol && !(pm.known && pm.vol) && !rl_marked(&f->volatiles, m->line, NULL)) {
                    rl_finding(run, f, m->line, "R17", RULES_ERROR, "volatile member `%s`: %s", m->name,
                               pm.known ? "the PDB's member is not volatile"
                                        : "a volatile member or global needs // volatile: <evidence>");
                }
            }
            free(er);
        }
    }
}

/* ---- R2: one declaration per global --------------------------------------------------------------------------- */

static void globals_once(Run *run) {
    SiteVec sites = {0};
    for (size_t i = 0; i < run->files.len; i++) {
        SrcFile *f = run->files.data[i];
        for (size_t e = 0; e < f->externs.len; e++) {
            Site s = {f->externs.data[e].name, f, (u32)e};
            vec_push(&sites, s);
        }
    }
    if (sites.len) qsort(sites.data, sites.len, sizeof *sites.data, site_cmp);
    for (size_t i = 0; i < sites.len;) {
        size_t j = i + 1;
        while (j < sites.len && strcmp(sites.data[j].key, sites.data[i].key) == 0) j++;
        const ExternDecl *home = &sites.data[i].f->externs.data[sites.data[i].idx];
        for (size_t k = i + 1; k < j; k++) {
            const Site *s = &sites.data[k];
            const ExternDecl *e = &s->f->externs.data[s->idx];
            bool differs = strcmp(e->type, home->type) != 0;
            rl_finding(run, s->f, e->line, "R2", RULES_ERROR, "`%s` is declared again (first at %s:%u)%s", e->name,
                       sites.data[i].f->path, home->line, differs ? ", with a different type" : "");
        }
        i = j;
    }
    vec_free(&sites);
    for (size_t i = 0; i < run->files.len; i++) {
        SrcFile *f = run->files.data[i];
        if (!f->target) continue;
        for (size_t v = 0; v < f->vol_globals.len; v++) {
            const NameUse *g = &f->vol_globals.data[v];
            if (rl_marked(&f->volatiles, g->line, NULL)) continue;
            bool known = false;
            bool vol = rl_pdb_global_volatile(run, g->name, &known);
            if (!vol) {
                rl_finding(run, f, g->line, "R17", RULES_ERROR, "volatile global `%s`: %s", g->name,
                           known ? "the PDB's global is not volatile"
                                 : "a volatile member or global needs // volatile: <evidence>");
            }
        }
    }
}

/* ---- annotations: one claim per address ----------------------------------------------------------------------- */

static void addresses_once(Run *run) {
    SiteVec sites = {0};
    StrList keys = {0};
    for (size_t i = 0; i < run->files.len; i++) {
        SrcFile *f = run->files.data[i];
        for (size_t a = 0; a < f->annots.len; a++) {
            const Annot *an = &f->annots.data[a];
            if (!an->va_ok || (an->kind != ANN_MATCH && an->kind != ANN_DATA && an->kind != ANN_VTABLE)) continue;
            vec_push(&keys, xprintf("%08X", an->va));
        }
    }
    size_t n = 0;
    for (size_t i = 0; i < run->files.len; i++) {
        SrcFile *f = run->files.data[i];
        for (size_t a = 0; a < f->annots.len; a++) {
            const Annot *an = &f->annots.data[a];
            if (!an->va_ok || (an->kind != ANN_MATCH && an->kind != ANN_DATA && an->kind != ANN_VTABLE)) continue;
            Site s = {keys.data[n++], f, (u32)a};
            vec_push(&sites, s);
        }
    }
    if (sites.len) qsort(sites.data, sites.len, sizeof *sites.data, site_cmp);
    for (size_t i = 0; i < sites.len;) {
        size_t j = i + 1;
        while (j < sites.len && strcmp(sites.data[j].key, sites.data[i].key) == 0) j++;
        const Annot *home = &sites.data[i].f->annots.data[sites.data[i].idx];
        for (size_t k = i + 1; k < j; k++) {
            const Annot *an = &sites.data[k].f->annots.data[sites.data[k].idx];
            rl_finding(run, sites.data[k].f, an->line, "annot", RULES_ERROR,
                       "0x%08X is annotated again (first at %s:%u)", an->va, sites.data[i].f->path, home->line);
        }
        i = j;
    }
    vec_free(&sites);
    strlist_free(&keys);
}

/* ---- R7: placeholders carry a guess: ------------------------------------------------------------------------- */

static void placeholders_guessed(Run *run) {
    StrMap guessed = {0};
    for (size_t i = 0; i < run->files.len; i++) {
        SrcFile *f = run->files.data[i];
        for (size_t p = 0; p < f->placeholders.len; p++) {
            const NameUse *u = &f->placeholders.data[p];
            u64 *v = smap_put(&guessed, u->name, NULL);
            if (rl_marked(&f->guesses, u->line, NULL)) *v = 1;
        }
    }
    StrMap reported = {0};
    for (size_t i = 0; i < run->files.len; i++) {
        SrcFile *f = run->files.data[i];
        if (!f->target) continue;
        for (size_t p = 0; p < f->placeholders.len; p++) {
            const NameUse *u = &f->placeholders.data[p];
            bool ins;
            if (*smap_get(&guessed, u->name) || (smap_put(&reported, u->name, &ins), !ins)) continue;
            rl_finding(run, f, u->line, "R7", RULES_WARNING,
                       "placeholder `%s`: its declaration carries no // guess: <what the evidence shows>", u->name);
        }
    }
    smap_free(&reported);
    smap_free(&guessed);
}

void rl_check_tree(Run *run) {
    types_once(run);
    types_vs_pdb(run);
    members_vs_pdb(run);
    globals_once(run);
    addresses_once(run);
    placeholders_guessed(run);
}
