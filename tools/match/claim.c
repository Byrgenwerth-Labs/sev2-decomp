/* claim.c: MATCH functions that no `// match:` line claims, and those lines written without moving a line
 * (match.exe --claim, docs/match.md).
 *
 * Every unit of the run records the functions it compiles that are MATCH and neither claimed nor counted otherwise
 * (an INSTANCE, a compiler-generated function), with the file and line of their first line entry in our object. At the
 * end, the functions that some `// match:` line under src\ already names, or whose definition another annotated
 * address shares (a template's instantiation, a header static's copy), are set aside; the others are listed with the
 * place of their definition, and --write puts `// match: 0x<va>` on the blank line above each definition (or above the
 * comment lines directly above it), checked by scanning the edited text as match.exe does.
 *
 * --make-room: where code stands directly above the definition, the annotation is inserted there and a blank line is
 * taken out: the nearest one below in the definition's scope (in a class body without one: just after the body), so
 * that the lines between move down by one, or the nearest one above (in a class body without one: just before its
 * head), so that the lines between move up by one and the definition stays; whichever moves fewer lines. Each move is
 * checked (no `__LINE__`-sensitive line moves, no function moves off or further from its PDB line). After --write,
 * every unit that read a changed file is compiled and compared again; a file whose edit turned a MATCH function into
 * anything else is written back as it was.
 *
 * A one-line definition without such a line gets ` // match: 0x<va>` at the end of its own line (srcdef_line_match). A
 * trailing `// match: 0x<va>` comment elsewhere (a declaration, the last line of a longer definition) is taken off when
 * its function's annotation is written; the others in the run's files are listed (TRAILING), never deleted. */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "match.h"
#include "rules.h"
#include "sev2/fs.h"
#include "sev2/srcdef.h"

typedef enum {
    CL_CLAIM,    /* written (or, without --write, to write) */
    CL_ROOM,     /* --make-room: written above the definition, a blank line below taken out */
    CL_NOSLOT,   /* no blank line to take above the definition */
    CL_NOROOM,   /* --make-room: no room could be made */
    CL_VERIFY,   /* the edited text does not read back as this function's annotation */
    CL_REVERTED, /* --make-room --write: its file was written back, an edit there changed a function */
    CL_INSTANCE, /* another instantiation or static copy of a definition chosen for another address */
    CL_OWNER,    /* SHARED: the module that owns the kept copy is a unit, and it was not in the run */
    CL_OUTSIDE,  /* defined outside src\ (a system header), or without line entries in our object */
    CL_WRONGMOD, /* defined in the unit while the PDB places this copy in another module */
    CL_RTC,      /* a unit that emits it would claim its .rtc sections, which are not MATCH */
    CL_NAMES,    /* a function: its definition's parameter or local names are not the PDB's (rules.exe R7, R17) */
    CL_RULES,    /* a function: its definition holds a code-rule error (the gate refuses it claimed) */
    CL_NOCLASS,  /* a vtable: its class has no single definition in the files under src\ that its unit read */
    CL_COPY,     /* a vtable: another unit's SHARED copy is not MATCH, and an annotation would claim it there */
    CL_COUNT
} ClaimKind;

static const char *const KIND_NAMES[CL_COUNT] = {"CLAIM",    "ROOM",  "NOSLOT",  "NOROOM", "VERIFY", "REVERTED",
                                                 "INSTANCE", "OWNER", "OUTSIDE", "MODULE", "RTC",    "NAMES",
                                                 "RULES",    "NOCLASS", "COPY"};

typedef struct {
    u32 va;
    const PdbFunc *pdb; /* NULL for a vtable */
    /* a vtable (??_7): its names, the deciding unit's files, and where its class is */
    bool vtable;
    char *vt_name;    /* "Class::`vftable'", "Class::`vftable'{for `Base'}" */
    char *cls;        /* its class, as vtable_class gives it */
    i32 urec;         /* the deciding unit's record (into ClaimTracker.units), -1: none */
    char *copy_bad;   /* a unit whose SHARED copy is not MATCH (and its status) */
    bool replace;     /* CLAIM: the slot line is a `// pdbx: ..., vtable 0x<va>` line, replaced in place */
    u32 read_line;    /* a vtable: the line its annotation reads as the definition's (a `#pragma` line, or def_line) */
    ClaimKind kind0;  /* the kind before the edits were planned (planned again after NAMES refusals) */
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
    bool line_end;      /* CLAIM: the annotation ends the one-line definition's own line (slot) */
    u32 top;            /* --make-room: the line the annotation is inserted above */
    bool room;          /* --make-room: code above the definition, room is to be made */
    u32 blank;          /* ROOM: the blank line taken (0: the end of the file) */
    bool above;         /* ROOM: that blank line is above the definition */
    u32 moved;          /* ROOM: the lines that moved, each by one */
    u32 stripped;       /* CLAIM, ROOM: the line whose trailing `// match: 0x<va>` is taken off (0: none) */
    u32 instance_of;
    char *why;
} ClaimCand;

/* --make-room: a function compiled in the run, where our object puts its first line entry. */
typedef struct {
    char *file; /* absolute, lower case */
    u32 first_line;
    u32 pdb_line;
    const char *name;
} Placed;

/* --make-room: a unit of the first run, for the comparison after --write. */
typedef struct {
    char *rel;
    char *path;
    U32Vec files; /* ids (into ClaimTracker.file_names) of the files under src\ that its compile read */
    U32Map funcs; /* va -> status + 1 */
    U32Map data;  /* va -> status + 1 */
} UnitRec;

/* --make-room --write: a file written, and its text before. */
typedef struct {
    char *path;
    char *text;
    size_t len;
    u32 id; /* into ClaimTracker.file_names */
    bool reverted;
    char *why; /* why it was reverted */
} Changed;

/* --make-room --write: what was MATCH before the edits and is not after, or an annotation error after them. */
typedef struct {
    char *unit;
    u32 va;
    char *what; /* "<name>: MATCH, now DIFF", or the error */
    char *file; /* the definition's file (absolute, lower case), or NULL: any changed file the unit read */
} Regress;

struct ClaimTracker {
    Ctx *c;
    bool verbose;
    bool make_room;
    VEC(ClaimCand) cands;
    U32Map by_va; /* va -> index + 1 */
    char *src_lower;   /* "<src>\" in lower case */
    StrMap run_files;  /* lower-case paths of the files under src\ that the run's units read */
    /* --make-room */
    VEC(Placed) placed;
    U32Map placed_by_va;
    VEC(UnitRec) units;
    StrMap unit_by_rel; /* lower-case rel -> index + 1 */
    StrList file_names; /* lower case */
    StrMap file_ids;    /* lower-case path -> id + 1 */
    VEC(Changed) changed;
    /* the comparison after --write */
    bool verifying;
    StrMap seen;       /* units recorded in this round */
    VEC(Regress) regress;
    U32Map counted_after; /* va -> 1: claimed (or an INSTANCE) and MATCH after the edits */
    u32 rerun_units, compared, regressions;
};

ClaimTracker *claim_new(Ctx *c, bool verbose, bool make_room) {
    ClaimTracker *t = xcalloc(1, sizeof *t);
    t->c = c;
    t->verbose = verbose;
    t->make_room = make_room;
    t->src_lower = xprintf("%s\\", c->src_dir ? c->src_dir : "");
    str_lower(t->src_lower);
    return t;
}

static char *lower_dup(const char *s) {
    char *d = xstrdup(s);
    str_lower(d);
    return d;
}

static u32 file_id(ClaimTracker *t, const char *lower_path) {
    bool ins = false;
    u64 *slot = smap_put(&t->file_ids, lower_path, &ins);
    if (ins) {
        vec_push(&t->file_names, xstrdup(lower_path));
        *slot = t->file_names.len;
    }
    return (u32)(*slot - 1);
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

/* Our object's first line entry of f: the file (absolute, lower case; allocated) and line, or NULL. */
static char *func_first_line(ObjLines **ol, const Coff *obj, const FuncResult *f, u32 *line_out) {
    *line_out = 0;
    if (!f->section) return NULL;
    if (!*ol) *ol = obj_lines_open(obj);
    char *file = NULL;
    u32 line = 0;
    if (!obj_lines_first(*ol, f->section, f->sec_offset, f->length, &file, &line)) {
        free(file);
        return NULL;
    }
    char *abs = fs_abspath(file);
    free(file);
    str_lower(abs);
    *line_out = line;
    return abs;
}

/* The unit's record (an index into t->units), with the files under src\ that its compile read; *fresh when this call
 * made it. */
static i32 unit_rec(ClaimTracker *t, const Unit *u, bool *fresh) {
    char *key = lower_dup(u->rel);
    bool ins = false;
    u64 *slot = smap_put(&t->unit_by_rel, key, &ins);
    free(key);
    *fresh = ins;
    if (!ins) return (i32)(*slot - 1);
    UnitRec *ur = vec_push_zero(&t->units);
    *slot = t->units.len;
    ur->rel = xstrdup(u->rel);
    ur->path = xstrdup(u->path);
    char *self = lower_dup(u->path);
    vec_push(&ur->files, file_id(t, self));
    free(self);
    for (size_t i = 0; i < u->read_files.len; i++) {
        if (str_prefix(u->read_files.data[i], t->src_lower)) vec_push(&ur->files, file_id(t, u->read_files.data[i]));
    }
    return (i32)(t->units.len - 1);
}

/* --make-room, the first run: the unit's statuses, and where each function's first line entry is. */
static void record_before(ClaimTracker *t, i32 ui, const Coff *obj, const UnitResult *r, ObjLines **ol) {
    UnitRec *ur = &t->units.data[ui];
    for (size_t i = 0; i < r->nfuncs; i++) {
        const FuncResult *f = &r->funcs[i];
        if (!f->pdb || !f->va || f->status == ST_EXTRA) continue;
        bool fins = false;
        u64 *s = umap_put(&ur->funcs, f->va, &fins);
        if (fins) *s = (u64)f->status + 1;
        if (!f->section || !f->pdb->line || umap_get(&t->placed_by_va, f->va)) continue;
        u32 line = 0;
        char *file = func_first_line(ol, obj, f, &line);
        umap_set(&t->placed_by_va, f->va, 1);
        /* the PDB's line applies only where our definition is in the PDB's file */
        if (file && str_prefix(file, t->src_lower) && str_ieq(path_basename(file), path_basename(f->pdb->file))) {
            Placed p = {file, line, f->pdb->line, f->pdb->name};
            vec_push(&t->placed, p);
        } else {
            free(file);
        }
    }
    for (size_t i = 0; i < r->ndata; i++) {
        const DataResult *d = &r->data[i];
        if (!d->va || d->status == ST_EXTRA || d->status == ST_MERGED) continue;
        bool dins = false;
        u64 *s = umap_put(&ur->data, d->va, &dins);
        if (dins) *s = (u64)d->status + 1;
    }
}

static void add_regress(ClaimTracker *t, const char *unit, u32 va, char *what, char *file) {
    Regress g = {xstrdup(unit), va, what, file};
    vec_push(&t->regress, g);
}

/* The file of an error line "<path>:<line>: ..." (allocated, lower case), or NULL. */
static char *error_file(const char *e) {
    for (const char *p = strchr(e, ':'); p; p = strchr(p + 1, ':')) {
        if (p - e < 2 || !isdigit((unsigned char)p[1])) continue;
        const char *q = p + 1;
        while (isdigit((unsigned char)*q)) q++;
        if (*q != ':') continue;
        char *path = xstrndup(e, (size_t)(p - e));
        char *abs = fs_abspath(path);
        free(path);
        str_lower(abs);
        return abs;
    }
    return NULL;
}

/* --make-room --write, a unit compiled again: what was MATCH and is not now, the claims that hold. */
static void record_after(ClaimTracker *t, const Unit *u, const Coff *obj, const UnitResult *r, const StrList *errors) {
    char *key = lower_dup(u->rel);
    smap_set(&t->seen, key, 1);
    const u64 *slot = smap_get(&t->unit_by_rel, key);
    free(key);
    const UnitRec *ur = slot ? &t->units.data[*slot - 1] : NULL;
    ObjLines *ol = NULL;
    t->rerun_units++;
    for (size_t i = 0; i < r->nfuncs; i++) {
        const FuncResult *f = &r->funcs[i];
        if (!f->pdb || !f->va || f->status == ST_EXTRA) continue;
        if ((f->claimed || f->instance) && f->status == ST_MATCH) umap_set(&t->counted_after, f->va, 1);
        const u64 *b = ur ? umap_get(&ur->funcs, f->va) : NULL;
        if (!b || *b != (u64)ST_MATCH + 1) continue;
        t->compared++;
        if (f->status == ST_MATCH) continue;
        u32 line = 0;
        char *file = func_first_line(&ol, obj, f, &line);
        add_regress(t, u->rel, f->va, xprintf("%s: MATCH, now %s", f->name, status_name(f->status)), file);
    }
    for (size_t i = 0; i < r->ndata; i++) {
        const DataResult *d = &r->data[i];
        if (d->kind == DATA_VTABLE && d->claimed && d->has_target && d->status == ST_MATCH && !d->shared) {
            umap_set(&t->counted_after, d->va, 1);
        }
        if (d->kind == DATA_VTABLE && d->claim_failed) {
            /* a new `// vtable:` line claiming a copy that is not MATCH (another unit's SHARED one) fails the unit */
            const u64 *ci = umap_get(&t->by_va, d->va);
            const ClaimCand *cd = ci ? &t->cands.data[*ci - 1] : NULL;
            if (cd && cd->vtable && (cd->kind == CL_CLAIM || cd->kind == CL_ROOM) && cd->file) {
                add_regress(t, u->rel, d->va, xprintf("%s: claimed, %s", d->name, status_name(d->status)),
                            lower_dup(cd->file));
                continue;
            }
        }
        const u64 *b = ur && d->va ? umap_get(&ur->data, d->va) : NULL;
        if (!b || *b != (u64)ST_MATCH + 1 || d->status == ST_MATCH) continue;
        add_regress(t, u->rel, d->va, xprintf("%s: MATCH, now %s", d->name, status_name(d->status)), NULL);
    }
    for (size_t i = 0; errors && i < errors->len; i++) {
        char *file = error_file(errors->data[i]);
        if (!file || !smap_get(&t->file_ids, file)) {
            free(file);
            continue;
        }
        add_regress(t, u->rel, 0, xprintf("annotation error: %s", errors->data[i]), file);
    }
    obj_lines_close(ol);
}

void claim_record(ClaimTracker *t, const Unit *u, const Coff *obj, const UnitResult *r, const StrList *errors) {
    if (t->verifying) {
        record_after(t, u, obj, r, errors);
        return;
    }
    {
        char *self = lower_dup(u->path);
        smap_set(&t->run_files, self, 1);
        free(self);
        for (size_t i = 0; i < u->read_files.len; i++) {
            if (str_prefix(u->read_files.data[i], t->src_lower)) smap_set(&t->run_files, u->read_files.data[i], 1);
        }
    }
    /* A unit that claims anything claims its .rtc sections: a first claim in a unit whose .rtc sections are not MATCH
     * would fail it, so what that unit emits is not claimed from here. */
    bool claims = false, rtc_bad = false;
    for (size_t i = 0; i < r->nfuncs; i++) claims |= r->funcs[i].claimed;
    for (size_t i = 0; i < r->ndata; i++) {
        claims |= r->data[i].claimed && r->data[i].kind != DATA_RTC;
        rtc_bad |= r->data[i].kind == DATA_RTC && r->data[i].status != ST_MATCH;
    }
    bool fresh = false;
    i32 ui = unit_rec(t, u, &fresh);
    /* the vtables: the module's own MATCH copy that no `// vtable:` line claims; a `// vtable:` line claims the copy
     * of every unit that emits it, so every such unit's .rtc sections and SHARED copy matter too */
    for (size_t i = 0; i < r->ndata; i++) {
        const DataResult *d = &r->data[i];
        if (d->kind != DATA_VTABLE || !d->has_target || !d->va) continue;
        bool inserted = false;
        ClaimCand *cd = cand_get(t, d->va, &inserted);
        if (inserted) {
            cd->vtable = true;
            cd->urec = -1;
            const PdbPublic *pub = pdbtab_public_at(&t->c->tabs, d->va);
            cd->vt_name = xstrdup(d->name ? d->name : "");
            cd->cls = pub ? vtable_class(pub->name) : xstrdup("");
        }
        if (!cd->vtable) continue;
        if (!claims && rtc_bad && d->section && !cd->rtc_unit) cd->rtc_unit = xstrdup(u->rel);
        if (d->claimed) {
            cd->covered = true;
            continue;
        }
        if (d->shared) {
            if (d->section && d->status != ST_MATCH && !cd->copy_bad) {
                cd->copy_bad = xprintf("%s's SHARED copy is %s", u->rel, status_name(d->status));
            }
            continue;
        }
        cd->own = true;
        cd->not_match = d->status != ST_MATCH || !d->section;
        cd->seen_match = !cd->not_match;
        cd->urec = ui;
        free(cd->unit);
        free(cd->unit_path);
        cd->unit = xstrdup(u->rel);
        cd->unit_path = xstrdup(u->path);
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
    if (t->make_room && fresh) record_before(t, ui, obj, r, &ol);
    obj_lines_close(ol);
}

/* ---- the definition and the line its annotation takes -------------------------------------------------------- */

static const char *skip_ws(const char *s) {
    while (*s == ' ' || *s == '\t') s++;
    return s;
}

static bool is_blank(const char *s) { return !*skip_ws(s); }

static bool is_ident_char(char c) { return isalnum((unsigned char)c) || c == '_'; }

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

/* The `//` that starts a line's trailing comment (outside string and character literals, after code), or NULL. */
static const char *trailing_comment(const char *s) {
    bool in_str = false, in_chr = false, code = false;
    for (const char *p = s; *p; p++) {
        if ((in_str || in_chr) && *p == '\\' && p[1]) {
            p++;
            continue;
        }
        if (*p == '"' && !in_chr) {
            in_str = !in_str;
        } else if (*p == '\'' && !in_str) {
            in_chr = !in_chr;
        } else if (!in_str && !in_chr && p[0] == '/' && p[1] == '/') {
            return code ? p : NULL;
        }
        if (*p != ' ' && *p != '\t') code = true;
    }
    return NULL;
}

/* The address of a trailing `// match: 0x<va>` comment and where its `//` starts (*at_out), or 0. */
static u32 trailing_match(const char *line, const char **at_out) {
    const char *p = trailing_comment(line);
    if (!p) return 0;
    const char *b = skip_ws(p + 2);
    if (!str_prefix(b, "match:")) return 0;
    b = skip_ws(b + 6);
    const char *e = b;
    while (*e && *e != ' ' && *e != '\t') e++;
    if (*skip_ws(e)) return 0;
    char *tok = xstrndup(b, (size_t)(e - b));
    u32 va = 0;
    bool ok = str_iprefix(tok, "0x") && str_parse_u32(tok, &va);
    free(tok);
    if (!ok || !va) return 0;
    if (at_out) *at_out = p;
    return va;
}

u32 claim_trailing_va(const char *line) { return trailing_match(line, NULL); }

/* Takes a trailing `// match: 0x<va>` comment off the end of a line of code (an unrecognised annotation of the same
 * function, superseded by the one written above it), with the blanks before it: true when it did. */
static bool strip_trailing_annotation(char *line, u32 va) {
    const char *at = NULL;
    if (trailing_match(line, &at) != va) return false;
    char *e = line + (at - line);
    while (e > line && (e[-1] == ' ' || e[-1] == '\t')) e--;
    *e = 0;
    return true;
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
               !strchr(code, '{') && !str_suffix(code, "public:") && !str_suffix(code, "protected:") &&
               !str_suffix(code, "private:");
    free(code);
    return yes;
}

typedef enum {
    PLACE_BLANK, /* a blank line above the definition (or above its comment lines): the annotation takes it */
    PLACE_CODE,  /* code above (or nothing: the file's first line): room must be made */
    PLACE_NONE,  /* the comment lines above hold an annotation, a stop or a pending; or the line is not in the file */
} PlaceKind;

/* Where the definition whose first line entry is on `first_line` starts (*def_line_out), and the top of the `//`
 * comment lines directly above it (*top_out: the line an annotation goes above). *why_out (allocated) unless
 * PLACE_BLANK. */
static PlaceKind find_place(const StrList *lines, u32 first_line, u32 *def_line_out, u32 *top_out, char **why_out) {
    *def_line_out = *top_out = 0;
    *why_out = NULL;
    if (!first_line || first_line > lines->len) {
        *why_out = xprintf("line %u is not in the file", first_line);
        return PLACE_NONE;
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
            return PLACE_NONE;
        }
        if (str_prefix(b, "stop:") || str_prefix(b, "pending:")) {
            *why_out = xprintf("line %zu holds a `// %.*s` under no annotation", p, str_prefix(b, "stop:") ? 5 : 8, b);
            return PLACE_NONE;
        }
        p--;
    }
    *top_out = (u32)(p + 1);
    if (p == 0) {
        *why_out = xstrdup("no line above the definition");
        return PLACE_CODE;
    }
    if (!is_blank(lines->data[p - 1])) {
        const char *shown = skip_ws(lines->data[p - 1]);
        size_t n = strlen(shown);
        *why_out = xprintf("line %zu is not blank: `%.*s%s`", p, (int)(n > 60 ? 60 : n), shown, n > 60 ? "..." : "");
        return PLACE_CODE;
    }
    return PLACE_BLANK;
}

bool claim_find_slot(const StrList *lines, u32 first_line, u32 *def_line_out, u32 *slot_out, char **why_out) {
    u32 top = 0;
    PlaceKind k = find_place(lines, first_line, def_line_out, &top, why_out);
    *slot_out = k == PLACE_BLANK ? top - 1 : 0;
    return k == PLACE_BLANK;
}

/* ---- the edit of one file ---------------------------------------------------------------------------------- */

/* The keyword an edit writes: "match:" or "vtable:". */
static const char *annot_keyword(AnnotKind k) { return k == ANNOT_VTABLE ? "vtable:" : "match:"; }

u32 claim_pdbx_vtable(const char *line, bool *exact) {
    if (exact) *exact = false;
    const char *b = line_comment(line);
    if (!b || !str_prefix(b, "pdbx:")) return 0;
    const char *v = NULL;
    for (const char *p = strstr(b, "vtable 0x"); p; p = strstr(p + 1, "vtable 0x")) {
        if (p == b || !is_ident_char(p[-1])) v = p;
    }
    if (!v) return 0;
    const char *h = v + 9, *e = h;
    while (isxdigit((unsigned char)*e)) e++;
    if (e == h || e - h > 8 || is_ident_char(*e)) return 0;
    char *tok = xstrndup(h, (size_t)(e - h));
    u32 va = (u32)strtoul(tok, NULL, 16);
    free(tok);
    if (exact) *exact = !*skip_ws(e) || (*e == '\r' && !e[1]);
    return va;
}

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

/* The text with each applied edit's slot line replaced by its annotation, and a trailing `// match: 0x<va>` of the
 * same address taken off its definition's lines; every other byte unchanged. */
static char *edit_text(const char *text, size_t len, ClaimEdit *edits, size_t nedits, size_t *len_out) {
    SpanVec spans = {0};
    line_spans(text, len, &spans);
    for (size_t k = 0; k < nedits; k++) edits[k].stripped = 0;
    StrBuf out = {0};
    size_t at = 0;
    for (size_t li = 0; li < spans.len; li++) {
        const Span *sp = &spans.data[li];
        u32 no = (u32)(li + 1);
        const ClaimEdit *e = NULL;
        for (size_t k = 0; k < nedits; k++) {
            if (edits[k].applied && edits[k].slot == no) e = &edits[k];
        }
        if (e && e->line_end) { /* after the line's code, before any comment there */
            char *line = xstrndup(text + sp->start, sp->len);
            size_t end = 0;
            if (srcdef_one_line_def(line, &end)) {
                sb_append(&out, text + at, sp->start + end - at);
                sb_printf(&out, " // %s 0x%08X", annot_keyword(e->kind), e->va);
                at = sp->start + end;
            }
            free(line);
            continue;
        }
        if (e) {
            sb_append(&out, text + at, sp->start - at);
            sb_append(&out, e->indent ? e->indent : "", e->indent ? strlen(e->indent) : 0);
            sb_printf(&out, "// %s 0x%08X", annot_keyword(e->kind), e->va);
            at = sp->start + sp->len;
            continue;
        }
        for (size_t k = 0; k < nedits; k++) {
            ClaimEdit *d = &edits[k];
            u32 last = d->first_line > d->def_line ? d->first_line : d->def_line;
            if (!d->applied || d->kind != ANNOT_MATCH || no < d->def_line || no > last) continue;
            char *line = xstrndup(text + sp->start, sp->len);
            if (strip_trailing_annotation(line, d->va)) {
                sb_append(&out, text + at, sp->start - at);
                sb_puts(&out, line);
                at = sp->start + sp->len;
                d->stripped = no;
            }
            free(line);
            if (d->stripped == no) break;
        }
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
    if (!a || a->kind != e->kind || a->va != e->va) return xstrdup("the annotation does not read back");
    char *err = error_at(errors, path, e->slot);
    if (err) return err;
    if (a->def_line != e->def_line) {
        return xprintf("the annotation reads the definition at line %u, not %u", a->def_line, e->def_line);
    }
    if (a->stop || a->pending) {
        return xprintf("the annotation reads a `// %s` below it", a->stop ? "stop:" : "pending:");
    }
    if (e->kind == ANNOT_VTABLE) {
        if (!annot_names_agree(e->pdb_name, a->def_name, true)) {
            return xprintf("the class defined next reads as %s, the vtable's is %s", a->def_name, e->pdb_name);
        }
        return NULL;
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
        if (e->replace) {
            bool exact = false;
            if (!e->slot || e->slot > lines.len || claim_pdbx_vtable(lines.data[e->slot - 1], &exact) != e->va ||
                !exact) {
                e->why = xprintf("line %u is not a `// pdbx: ..., vtable 0x%08X` line", e->slot, e->va);
                continue;
            }
        } else if (e->line_end) {
            if (!e->slot || e->slot > lines.len || !srcdef_one_line_def(lines.data[e->slot - 1], NULL) ||
                srcdef_line_match(lines.data[e->slot - 1], NULL)) {
                e->why = xprintf("line %u is not a one-line definition without a `// match:` comment", e->slot);
                continue;
            }
        } else if (!e->slot || e->slot > lines.len || !is_blank(lines.data[e->slot - 1])) {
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
                if (ai < after.len && same_annot(&before.data[bi], &after.data[ai])) {
                    ai++; /* the next may be another address of the same line */
                } else {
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

/* ---- --make-room: an annotation inserted above a definition, a blank line below it taken out ----------------- */

char *claim_line_sensitive(const char *code, const StrMap *types) {
    for (const char *p = code; *p;) {
        if (isdigit((unsigned char)*p)) {
            while (is_ident_char(*p) || *p == '.') p++;
            continue;
        }
        if (!is_ident_char(*p)) {
            p++;
            continue;
        }
        const char *b = p;
        while (is_ident_char(*p)) p++;
        size_t n = (size_t)(p - b);
        if ((n == 8 && (memcmp(b, "__LINE__", 8) == 0 || memcmp(b, "__FILE__", 8) == 0)) ||
            (n == 3 && memcmp(b, "new", 3) == 0)) {
            return xprintf("`%.*s`", (int)n, b);
        }
        /* an upper-case macro call: ASURA_ASSERT(...), ASSERT(...) */
        bool upper = n >= 2, letter = false;
        for (size_t i = 0; i < n && upper; i++) {
            upper = isupper((unsigned char)b[i]) || isdigit((unsigned char)b[i]) || b[i] == '_';
            letter |= isupper((unsigned char)b[i]) != 0;
        }
        if (!upper || !letter || *skip_ws(p) != '(') continue;
        if (types) {
            char *name = xstrndup(b, n);
            bool type = smap_get(types, name) != NULL;
            free(name);
            if (type) continue;
        }
        return xprintf("`%.*s(`", (int)n, b);
    }
    return NULL;
}

/* The identifier that ends at `end` (exclusive) in s, or an empty view. */
static const char *ident_before(const char *s, const char *end, size_t *n) {
    while (end > s && (end[-1] == ' ' || end[-1] == '\t')) end--;
    const char *b = end;
    while (b > s && is_ident_char(b[-1])) b--;
    *n = (size_t)(end - b);
    return b;
}

/* The names the text gives types: the name a `typedef` declares, a template's type parameters. An upper-case name
 * among them followed by `(` is a functional cast or a base-class initializer (`PARENT(x)`), not a macro call. */
static void collect_type_names(char *const *code, size_t n, StrMap *types) {
    for (size_t i = 0; i < n; i++) {
        const char *s = skip_ws(code[i]);
        if (str_prefix(s, "typedef") && !is_ident_char(s[7])) {
            const char *semi = strrchr(s, ';');
            size_t len = 0;
            const char *name = semi ? ident_before(s, semi, &len) : NULL;
            if (len) {
                char *k = xstrndup(name, len);
                smap_set(types, k, 1);
                free(k);
            }
        }
        for (const char *p = strstr(s, "template"); p; p = strstr(p + 8, "template")) {
            const char *q = skip_ws(p + 8);
            if (*q != '<') continue;
            for (const char *r = q; *r && *r != '>'; r++) {
                bool tn = str_prefix(r, "typename") && !is_ident_char(r[8]);
                bool cl = str_prefix(r, "class") && !is_ident_char(r[5]);
                if ((!tn && !cl) || (r > q && is_ident_char(r[-1]))) continue;
                const char *b = skip_ws(r + (tn ? 8 : 5));
                size_t len = 0;
                while (is_ident_char(b[len])) len++;
                if (!len) continue;
                char *k = xstrndup(b, len);
                smap_set(types, k, 1);
                free(k);
            }
        }
    }
}

typedef struct {
    char *s;   /* the line, without its terminator */
    char *eol; /* its terminator ("" for a last line without one) */
    u32 orig;  /* 1-based line of the input text (0: an inserted annotation) */
    i32 edit;  /* the edit whose annotation it is (-1: none) */
} WLine;
typedef VEC(WLine) WLineVec;

static void wlines_split(const char *text, size_t len, WLineVec *out) {
    size_t i = 0, start = 0;
    u32 no = 0;
    while (start < len) {
        i = start;
        while (i < len && text[i] != '\n' && text[i] != '\r') i++;
        size_t e = i;
        if (i < len) i += text[i] == '\r' && i + 1 < len && text[i + 1] == '\n' ? 2 : 1;
        WLine w = {xstrndup(text + start, e - start), xstrndup(text + e, i - e), ++no, -1};
        vec_push(out, w);
        start = i;
    }
}

static void wlines_free(WLineVec *w) {
    for (size_t i = 0; i < w->len; i++) {
        free(w->data[i].s);
        free(w->data[i].eol);
    }
    vec_free(w);
}

static void wlines_copy(const WLineVec *from, WLineVec *to) {
    for (size_t i = 0; i < from->len; i++) {
        WLine w = {xstrdup(from->data[i].s), xstrdup(from->data[i].eol), from->data[i].orig, from->data[i].edit};
        vec_push(to, w);
    }
}

static char *wlines_join(const WLineVec *w, size_t *len_out) {
    StrBuf sb = {0};
    for (size_t i = 0; i < w->len; i++) {
        sb_puts(&sb, w->data[i].s);
        sb_puts(&sb, w->data[i].eol);
    }
    *len_out = sb.len;
    return sb_detach(&sb);
}

/* pos[orig] = the current index + 1 of the input's line `orig` (0: taken out). */
static void wlines_pos(const WLineVec *w, u32 *pos, size_t norig) {
    memset(pos, 0, (norig + 1) * sizeof *pos);
    for (size_t i = 0; i < w->len; i++) {
        if (w->data[i].orig) pos[w->data[i].orig] = (u32)(i + 1);
    }
}

/* Per line of the current text: the brace depth and the preprocessor-conditional depth at its start, and the lowest
 * each reaches on the line (`#else`/`#elif` leave one branch for another: one less), its code, whether it starts
 * inside a comment or a continued directive, and whether the scope at its start is a class, struct or union body. */
typedef struct {
    i32 *depth, *depth_min, *pp, *pp_min;
    u8 *inside;
    SrcScopes scopes;
    char **code;
    size_t n;
} RoomLex;

/* The directive of a preprocessor line ("if", "endif", ...; a view into s), or NULL. */
static const char *pp_word(const char *s, size_t *n) {
    s = skip_ws(s);
    if (*s != '#') return NULL;
    s = skip_ws(s + 1);
    *n = 0;
    while (is_ident_char(s[*n])) (*n)++;
    return s;
}

static bool word_is(const char *w, size_t n, const char *lit) { return strlen(lit) == n && memcmp(w, lit, n) == 0; }

static void room_lex(const WLineVec *w, RoomLex *x) {
    size_t n = w->len ? w->len : 1;
    x->n = w->len;
    x->depth = xcalloc(n, sizeof *x->depth);
    x->depth_min = xcalloc(n, sizeof *x->depth_min);
    x->pp = xcalloc(n, sizeof *x->pp);
    x->pp_min = xcalloc(n, sizeof *x->pp_min);
    x->inside = xcalloc(n, 1);
    x->code = xcalloc(n, sizeof *x->code);
    SrcLex st = {0};
    i32 depth = 0, pp = 0;
    for (size_t i = 0; i < w->len; i++) {
        x->depth[i] = depth;
        x->pp[i] = pp;
        x->inside[i] = st.in_block || st.in_pp;
        i32 dmin = depth, pmin = pp;
        size_t wn = 0;
        const char *word = x->inside[i] ? NULL : pp_word(w->data[i].s, &wn);
        if (word) {
            if (word_is(word, wn, "if") || word_is(word, wn, "ifdef") || word_is(word, wn, "ifndef")) {
                pp++;
            } else if (word_is(word, wn, "elif") || word_is(word, wn, "else")) {
                pmin = pp - 1;
            } else if (word_is(word, wn, "endif")) {
                pp--;
                pmin = pp;
            }
        }
        x->code[i] = srcdef_line_code(w->data[i].s, &st);
        for (const char *p = x->code[i]; *p; p++) {
            if (*p == '{') {
                depth++;
            } else if (*p == '}') {
                depth--;
                if (depth < dmin) dmin = depth;
            }
        }
        x->depth_min[i] = dmin;
        x->pp_min[i] = pmin;
    }
    StrList view = {0};
    for (size_t i = 0; i < w->len; i++) vec_push(&view, w->data[i].s);
    srcscopes_build(&view, &x->scopes);
    vec_free(&view);
}

static void room_lex_free(RoomLex *x) {
    for (size_t i = 0; i < x->n; i++) free(x->code[i]);
    free(x->code);
    free(x->depth);
    free(x->depth_min);
    free(x->pp);
    free(x->pp_min);
    free(x->inside);
    srcscopes_free(&x->scopes);
    memset(x, 0, sizeof *x);
}

static bool is_include(const char *line) {
    size_t n = 0;
    const char *word = pp_word(line, &n);
    return word && word_is(word, n, "include");
}

/* True when line i opens a class, struct or union body: the keyword, then (on it or the lines below) a `{` before any
 * `;`, `(`, `)` or `=`. */
static bool opens_class(const RoomLex *x, size_t i) {
    static const char *const KEYS[] = {"class", "struct", "union"};
    const char *s = x->code[i];
    for (size_t col = 0; s[col]; col++) {
        size_t klen = 0;
        for (size_t k = 0; k < COUNTOF(KEYS) && !klen; k++) {
            size_t n = strlen(KEYS[k]);
            if (strncmp(s + col, KEYS[k], n) == 0 && (col == 0 || !is_ident_char(s[col - 1])) &&
                !is_ident_char(s[col + n])) {
                klen = n;
            }
        }
        if (!klen) continue;
        for (size_t li = i, c = col + klen; li < x->n && li < i + 16; li++, c = 0) {
            for (const char *p = x->code[li] + c; *p; p++) {
                if (*p == '{') return true;
                if (*p == ';' || *p == '(' || *p == ')' || *p == '=') goto next;
            }
        }
    next:;
    }
    return false;
}

typedef struct {
    u32 first_line, pdb_line;
    const char *name;
    i32 edit; /* the edit whose definition it is (-1: another function) */
} Guard;
typedef VEC(Guard) GuardVec;

/* The input's line number of the current line i, for the messages. */
static u32 shown_line(const WLineVec *w, size_t i) { return i < w->len && w->data[i].orig ? w->data[i].orig : 0; }

/* Room below edit k on the current text: the index of the blank line to take out (w->len: the end of the file takes
 * the line), or SIZE_MAX with *why (allocated). The blank line is the nearest one below in the definition's scope; in a
 * class, struct or union body that has none below it, the nearest one just outside the body, in the enclosing scope,
 * before any `#include` or class head there. */
static size_t room_find_below(const WLineVec *w, const RoomLex *x, const u32 *pos, const RoomEdit *e, i32 k,
                              const GuardVec *guards, const StrMap *types, char **why) {
    *why = NULL;
    size_t t = (size_t)pos[e->top] - 1;
    i32 d0 = x->depth[t], p0 = x->pp[t];
    bool in_class = d0 > 0 && t < x->scopes.n && x->scopes.in_class[t];
    i32 d = d0;       /* the depth of the scope searched */
    u32 closed = 0;   /* the line where the class body closed (0: still in it) */
    size_t j = w->len;
    for (size_t i = t; i < w->len; i++) {
        if (i > t && x->depth[i] == d && x->pp[i] == p0 && !x->inside[i] && is_blank(w->data[i].s)) {
            j = i;
            break;
        }
        if (closed && x->depth[i] == d && is_include(w->data[i].s)) {
            *why = xprintf("no blank line below it in its class body, which closes on line %u, nor after it before "
                           "line %u (`%s`)",
                           closed, shown_line(w, i), skip_ws(w->data[i].s));
            return SIZE_MAX;
        }
        bool closes_here = false;
        if (x->depth_min[i] < d && in_class && !closed && x->depth_min[i] == d0 - 1) {
            /* the class body closes on this line: on in the enclosing scope */
            closed = shown_line(w, i);
            d = d0 - 1;
            closes_here = true;
        } else if (x->depth_min[i] < d) {
            if (closed) {
                *why = xprintf("no blank line below it in its class body, which closes on line %u, nor after it in "
                               "the enclosing scope, which closes on line %u",
                               closed, shown_line(w, i));
            } else {
                *why = xprintf("no blank line below it in its scope, which closes on line %u", shown_line(w, i));
            }
            return SIZE_MAX;
        }
        if (closed && (x->depth[i] == d || closes_here) && opens_class(x, i)) {
            *why = xprintf("no blank line below it in its class body, which closes on line %u, nor after it before "
                           "the class head on line %u",
                           closed, shown_line(w, i));
            return SIZE_MAX;
        }
        if (x->pp_min[i] < p0) {
            *why = xprintf("no blank line below it in its preprocessor branch, which ends on line %u (`%s`)",
                           shown_line(w, i), skip_ws(w->data[i].s));
            return SIZE_MAX;
        }
    }
    if (j == w->len && (d != 0 || p0 != 0)) {
        *why = xstrdup("no blank line below it in its scope before the end of the file");
        return SIZE_MAX;
    }
    /* no line that moves is __LINE__-sensitive */
    for (size_t i = t; i < j; i++) {
        if (w->data[i].edit >= 0) continue;
        char *s = claim_line_sensitive(x->code[i], types);
        if (s) {
            *why = xprintf("line %u would move and holds %s (__LINE__)", shown_line(w, i), s);
            free(s);
            return SIZE_MAX;
        }
    }
    /* no function that moves is on or below its PDB line */
    for (size_t g = 0; g < guards->len; g++) {
        const Guard *gd = &guards->data[g];
        if (!gd->pdb_line || !gd->first_line || !pos[gd->first_line]) continue;
        size_t at = (size_t)pos[gd->first_line] - 1;
        if (at < t || at >= j) continue;
        u32 now = (u32)(at + 1);
        if (now < gd->pdb_line) continue;
        bool self = gd->edit == k;
        if (now == gd->pdb_line) {
            *why = self ? xprintf("it is on its PDB line %u", gd->pdb_line)
                        : xprintf("it would move %s off its PDB line %u", gd->name, gd->pdb_line);
        } else {
            *why = self ? xprintf("it is below its PDB line %u", gd->pdb_line)
                        : xprintf("it would move %s further below its PDB line %u", gd->name, gd->pdb_line);
        }
        return SIZE_MAX;
    }
    return j;
}

/* True when blank line i must stay where it is: it is among an annotation's lines (below a `// match:`, `// data:`,
 * `// vtable:`, `// addr:`, `// stop:` or `// pending:` line, with only blank and `//` comment lines between, so that
 * the annotation still reads the definition below it), or inside a definition's head (between its declarator and a
 * `{` or an initializer list's `:` below). */
static bool blank_holds(const WLineVec *w, size_t i) {
    size_t a = i;
    for (; a > 0; a--) {
        const char *s = w->data[a - 1].s;
        if (is_blank(s)) continue;
        const char *b = line_comment(s);
        if (!b) break;
        if (is_annotation_body(b) || str_prefix(b, "stop:") || str_prefix(b, "pending:")) return true;
    }
    size_t above = i; /* the nearest line above that is not blank (0: none) */
    while (above > 0 && is_blank(w->data[above - 1].s)) above--;
    size_t z = i + 1;
    while (z < w->len && is_blank(w->data[z].s)) z++;
    if (above == 0 || z >= w->len) return false;
    const char *c = skip_ws(w->data[z].s);
    return (*c == '{' || (*c == ':' && c[1] != ':')) && continues_definition(w->data[above - 1].s);
}

/* Room above edit k on the current text: the index of the blank line to take out, or SIZE_MAX with *why (allocated).
 * The blank line is the nearest one above in the definition's scope; in a class, struct or union body that has none
 * above it, the nearest one just before the body's head, in the enclosing scope, after any `#include` or other class
 * head there. The definition stays on its line; the lines between move up by one. */
static size_t room_find_above(const WLineVec *w, const RoomLex *x, const u32 *pos, const RoomEdit *e,
                              const GuardVec *guards, const StrMap *types, char **why) {
    *why = NULL;
    size_t t = (size_t)pos[e->top] - 1;
    i32 d0 = x->depth[t], p0 = x->pp[t];
    bool in_class = d0 > 0 && t < x->scopes.n && x->scopes.in_class[t];
    i32 d = d0;           /* the depth of the scope searched */
    u32 opened = 0;       /* the line where the class body opens (0: still in it) */
    size_t head = t;      /* once the class body is left: the first line of its head */
    size_t b = SIZE_MAX;
    for (size_t i = t; i-- > 0;) {
        const char *s = w->data[i].s;
        if (x->depth[i] == d && x->pp[i] == p0 && !x->inside[i] && is_blank(s)) {
            if (blank_holds(w, i)) continue;
            b = i;
            break;
        }
        if (!x->inside[i] && is_include(s)) {
            if (opened) {
                *why = xprintf("no blank line above it in its class body, which opens on line %u, nor before it after "
                               "line %u (`%s`)",
                               opened, shown_line(w, i), skip_ws(s));
            } else {
                *why = xprintf("no blank line above it in its scope after line %u (`%s`)", shown_line(w, i), skip_ws(s));
            }
            return SIZE_MAX;
        }
        if (x->pp_min[i] < p0) {
            *why = xprintf("no blank line above it in its preprocessor branch, which starts on line %u (`%s`)",
                           shown_line(w, i), skip_ws(s));
            return SIZE_MAX;
        }
        if (x->depth_min[i] < d) {
            if (in_class && !opened && x->depth_min[i] == d0 - 1) {
                /* the class body opens on this line: on in the enclosing scope, above the class's head */
                opened = shown_line(w, i);
                d = d0 - 1;
                head = i;
                while (head > 0 && continues_definition(w->data[head - 1].s)) head--;
                continue;
            }
            if (opened) {
                *why = xprintf("no blank line above it in its class body, which opens on line %u, nor before it in "
                               "the enclosing scope, which opens on line %u",
                               opened, shown_line(w, i));
            } else {
                *why = xprintf("no blank line above it in its scope, which opens on line %u", shown_line(w, i));
            }
            return SIZE_MAX;
        }
        if (x->depth[i] == d && i < head && opens_class(x, i)) {
            if (opened) {
                *why = xprintf("no blank line above it in its class body, which opens on line %u, nor before it after "
                               "the class head on line %u",
                               opened, shown_line(w, i));
            } else {
                *why = xprintf("no blank line above it in its scope after the class head on line %u", shown_line(w, i));
            }
            return SIZE_MAX;
        }
    }
    if (b == SIZE_MAX) {
        if (opened) {
            *why = xprintf("no blank line above it in its class body, which opens on line %u, nor before it, up to "
                           "the start of the file",
                           opened);
        } else {
            *why = xstrdup("no blank line above it in its scope, up to the start of the file");
        }
        return SIZE_MAX;
    }
    /* no line that moves is __LINE__-sensitive */
    for (size_t i = b + 1; i < t; i++) {
        if (w->data[i].edit >= 0) continue;
        char *s = claim_line_sensitive(x->code[i], types);
        if (s) {
            *why = xprintf("line %u would move and holds %s (__LINE__)", shown_line(w, i), s);
            free(s);
            return SIZE_MAX;
        }
    }
    /* no function that moves up is on or above its PDB line */
    for (size_t g = 0; g < guards->len; g++) {
        const Guard *gd = &guards->data[g];
        if (!gd->pdb_line || !gd->first_line || !pos[gd->first_line]) continue;
        size_t at = (size_t)pos[gd->first_line] - 1;
        if (at <= b || at >= t) continue;
        u32 now = (u32)(at + 1);
        if (now > gd->pdb_line) continue;
        *why = now == gd->pdb_line ? xprintf("it would move %s off its PDB line %u", gd->name, gd->pdb_line)
                                   : xprintf("it would move %s further above its PDB line %u", gd->name, gd->pdb_line);
        return SIZE_MAX;
    }
    return b;
}

/* Bottom-up: the edit lower in the file first. Edits above one line (a class's vtables) are inserted there one after
 * the other, each directly above that line and so below the one before: the lower address first, so that they read
 * in address order. */
static bool edit_before(const RoomEdit *e, u32 x, u32 y) {
    if (e[x].top != e[y].top) return e[x].top > e[y].top;
    return e[x].va < e[y].va;
}

/* The current index of edit k's annotation line, or SIZE_MAX. */
static size_t edit_index(const WLineVec *w, i32 k) {
    for (size_t i = 0; i < w->len; i++) {
        if (w->data[i].edit == k) return i;
    }
    return SIZE_MAX;
}

char *claim_room_text(const char *path, const char *text, size_t len, RoomEdit *edits, size_t nedits,
                      const RoomFunc *funcs, size_t nfuncs, RoomPdbLine pdb_line, void *pdb_arg, size_t *len_out) {
    WLineVec base = {0};
    wlines_split(text, len, &base);
    size_t norig = base.len;
    const char *eol = "\n";
    for (size_t i = 0; i < base.len; i++) {
        if (*base.data[i].eol) {
            eol = base.data[i].eol;
            break;
        }
    }
    AnnotList before = {0};
    StrList before_errors = {0};
    annot_scan_text(path, text, len, &before, &before_errors);

    /* the functions that must not move off (or further below) their PDB lines: the edits' definitions first */
    GuardVec guards = {0};
    for (size_t k = 0; k < nedits; k++) {
        Guard g = {edits[k].first_line, edits[k].pdb_line, edits[k].pdb_name, (i32)k};
        vec_push(&guards, g);
    }
    for (size_t i = 0; i < nfuncs; i++) {
        Guard g = {funcs[i].first_line, funcs[i].pdb_line, funcs[i].name, -1};
        vec_push(&guards, g);
    }
    if (pdb_line) {
        /* the text's `// match:` functions, measured as linecheck does */
        StrList view = {0};
        for (size_t i = 0; i < base.len; i++) vec_push(&view, base.data[i].s);
        SrcScopes scopes;
        srcscopes_build(&view, &scopes);
        for (size_t a = 0; a < before.len; a++) {
            const Annot *an = &before.data[a];
            if (an->kind != ANNOT_MATCH || !an->def_line) continue;
            const char *name = NULL;
            u32 pl = pdb_line(pdb_arg, an->va, &name);
            SrcDef d;
            bool ctor = name && srcdef_is_ctor_name(name);
            if (!pl || !(an->line_end ? srcdef_find_line_end : srcdef_find)(&view, &scopes, an->def_line - 1, ctor, &d)) {
                continue;
            }
            Guard g = {d.first_line, pl, name ? name : an->def_name, -1};
            vec_push(&guards, g);
        }
        srcscopes_free(&scopes);
        vec_free(&view);
    }
    StrMap types = {0};
    {
        RoomLex x0;
        room_lex(&base, &x0);
        collect_type_names(x0.code, x0.n, &types);
        room_lex_free(&x0);
    }

    u32 *order = xcalloc(nedits ? nedits : 1, sizeof *order);
    for (size_t k = 0; k < nedits; k++) {
        size_t i = k;
        for (; i > 0 && edit_before(edits, (u32)k, order[i - 1]); i--) order[i] = order[i - 1];
        order[i] = (u32)k;
    }
    bool *dropped = xcalloc(nedits ? nedits : 1, sizeof *dropped);
    u32 *pos = xcalloc(norig + 1, sizeof *pos);
    for (size_t k = 0; k < nedits; k++) {
        free(edits[k].why);
        edits[k].why = NULL;
        edits[k].applied = false;
    }

    char *out = NULL;
    size_t out_len = 0;
    /* each round that does not read back drops an edit for good: at most one round more than the edits */
    for (;;) {
        WLineVec w = {0};
        wlines_copy(&base, &w);
        wlines_pos(&w, pos, norig);
        for (size_t oi = 0; oi < nedits; oi++) {
            u32 k = order[oi];
            RoomEdit *e = &edits[k];
            if (dropped[k]) continue;
            free(e->why);
            e->why = NULL;
            e->applied = false;
            e->blank = 0;
            e->above = false;
            e->moved = 0;
            e->stripped = 0;
            if (!e->top || e->top > norig || !pos[e->top] || !e->def_line || e->def_line > norig) {
                e->why = xprintf("line %u is not in the file", e->top);
                continue;
            }
            size_t t = (size_t)pos[e->top] - 1;
            RoomLex x;
            room_lex(&w, &x);
            char *why_below = NULL, *why_above = NULL;
            size_t below = room_find_below(&w, &x, pos, e, (i32)k, &guards, &types, &why_below);
            size_t above = room_find_above(&w, &x, pos, e, &guards, &types, &why_above);
            room_lex_free(&x);
            /* the direction that moves fewer lines; below on a tie */
            size_t j = below;
            if (above != SIZE_MAX && (below == SIZE_MAX || t - 1 - above < below - t)) j = above;
            if (j == SIZE_MAX) {
                e->why = xprintf("below: %s; above: %s", why_below, why_above);
                free(why_below);
                free(why_above);
                continue;
            }
            free(why_below);
            free(why_above);
            size_t at = t; /* where the annotation goes */
            e->moved = (u32)(j < t ? t - 1 - j : j - t);
            if (j < w.len) {
                e->blank = w.data[j].orig;
                e->above = j < t;
                free(w.data[j].s);
                free(w.data[j].eol);
                memmove(&w.data[j], &w.data[j + 1], (w.len - j - 1) * sizeof *w.data);
                w.len--;
                if (j < t) at--;
            }
            WLine ins = {xprintf("%s// %s 0x%08X", e->indent ? e->indent : "", annot_keyword(e->kind), e->va),
                         xstrdup(*w.data[at].eol ? w.data[at].eol : eol), 0, (i32)k};
            vec_push(&w, ins); /* room for one more */
            memmove(&w.data[at + 1], &w.data[at], (w.len - 1 - at) * sizeof *w.data);
            w.data[at] = ins;
            wlines_pos(&w, pos, norig);
            e->applied = true;
            /* a trailing `// match: 0x<va>` of the same function, on the line above or the definition's first
             * lines, is superseded */
            for (u32 o = e->top > 1 ? e->top - 1 : 1; e->kind == ANNOT_MATCH && o <= e->first_line && o <= norig; o++) {
                if ((o == e->top - 1 || o >= e->def_line) && pos[o] &&
                    strip_trailing_annotation(w.data[pos[o] - 1].s, e->va)) {
                    e->stripped = o;
                }
            }
        }
        free(out);
        out = wlines_join(&w, &out_len);

        /* read back: every edit as its function's annotation, every other annotation as before at its moved line */
        AnnotList after = {0};
        StrList errors = {0};
        annot_scan_text(path, out, out_len, &after, &errors);
        bool again = false;
        for (size_t k = 0; k < nedits; k++) {
            RoomEdit *e = &edits[k];
            if (!e->applied) continue;
            size_t at = edit_index(&w, (i32)k);
            ClaimEdit ce = {0};
            ce.va = e->va;
            ce.kind = e->kind;
            ce.slot = (u32)(at + 1);
            ce.def_line = pos[e->def_line];
            ce.pdb_name = e->pdb_name;
            ce.has_nparams = e->has_nparams;
            ce.nparams = e->nparams;
            ce.applied = true;
            char *why = at == SIZE_MAX ? xstrdup("the annotation was not inserted")
                                       : check_edit(path, &after, &errors, &ce);
            if (why) {
                e->applied = false;
                e->why = xprintf("does not read back: %s", why);
                free(why);
                dropped[k] = true;
                again = true;
            }
        }
        if (!again) {
            size_t ai = 0;
            for (size_t bi = 0; bi < before.len && !again; bi++) {
                const Annot *b = &before.data[bi];
                Annot moved = *b;
                moved.line = pos[b->line];
                moved.def_line = b->def_line ? pos[b->def_line] : 0;
                if (b->stop_line) moved.stop_line = pos[b->stop_line];
                while (ai < after.len && after.data[ai].line < moved.line) ai++;
                if (ai < after.len && same_annot(&moved, &after.data[ai])) {
                    ai++; /* the next may be another address of the same line */
                    continue;
                }
                /* blame the applied edit whose annotation is nearest below it (else the nearest one) */
                size_t best = SIZE_MAX;
                i32 blame = -1;
                for (int pass = 0; pass < 2 && blame < 0; pass++) {
                    for (size_t k = 0; k < nedits; k++) {
                        if (!edits[k].applied) continue;
                        size_t at = edit_index(&w, (i32)k);
                        if (at == SIZE_MAX || (pass == 0 && at + 1 <= moved.line)) continue;
                        size_t dist = at + 1 > moved.line ? at + 1 - moved.line : moved.line - (at + 1);
                        if (dist < best) {
                            best = dist;
                            blame = (i32)k;
                        }
                    }
                }
                if (blame < 0) break;
                edits[blame].applied = false;
                edits[blame].why =
                    xprintf("does not read back: it changes how the annotation at line %u reads", b->line);
                dropped[blame] = true;
                again = true;
            }
        }
        annot_list_free(&after);
        strlist_free(&errors);
        wlines_free(&w);
        if (!again) break;
    }
    free(pos);
    free(dropped);
    free(order);
    smap_free(&types);
    vec_free(&guards);
    annot_list_free(&before);
    strlist_free(&before_errors);
    wlines_free(&base);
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

/* A place in a file under src\: an index into AnnotIndex.files and a 1-based line. */
typedef struct {
    u32 file;
    u32 line;
    u32 va;
    bool decl; /* a trailing comment's line is a declaration (its code ends with `;` and opens no body) */
} SrcPlace;

/* The `// match:` addresses under src\ (any stop: or pending:), and their procedures by defining file and line. */
typedef struct {
    U32Map vas;    /* va -> index + 1 into at (the first annotation) */
    VEC(SrcPlace) at;
    StrMap by_def; /* "<file lower>:<line>" -> index + 1 into funcs (the first) */
    VEC(const PdbFunc *) funcs;
    StrList files; /* every file under src\, as the folder spells it */
    StrMap file_by_lower; /* lower-case path -> index + 1 into files */
    VEC(SrcPlace) trailing; /* each trailing `// match: 0x<va>` comment at the end of a line of code */
    U32Map vt_vas;          /* the `// vtable:` addresses (any stop: or pending:) */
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
        char *text = NULL;
        size_t size = 0;
        if (!fs_read_text(files.data[i], &text, &size, NULL)) continue;
        AnnotList annots = {0};
        StrList errors = {0};
        annot_scan_text(files.data[i], text, size, &annots, &errors);
        StrList lines = str_split_lines(text, size);
        for (size_t l = 0; l < lines.len; l++) {
            u32 va = trailing_match(lines.data[l], NULL);
            if (!va || srcdef_line_match(lines.data[l], NULL)) continue; /* the second: an annotation the scan reads */
            char *code = line_code(lines.data[l]);
            size_t n = strlen(code);
            SrcPlace p = {(u32)i, (u32)(l + 1), va, n > 0 && code[n - 1] == ';' && !strchr(code, '{')};
            free(code);
            vec_push(&ix->trailing, p);
        }
        strlist_free(&lines);
        free(text);
        for (size_t a = 0; a < annots.len; a++) {
            if (annots.data[a].kind == ANNOT_VTABLE) umap_set(&ix->vt_vas, annots.data[a].va, 1);
            if (annots.data[a].kind != ANNOT_MATCH) continue;
            bool first = false;
            u64 *at = umap_put(&ix->vas, annots.data[a].va, &first);
            if (first) {
                SrcPlace p = {(u32)i, annots.data[a].line, annots.data[a].va};
                vec_push(&ix->at, p);
                *at = ix->at.len;
            }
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

/* Why the trailing `// match: 0x<va>` comment at p stays, its own line aside (allocated). */
static char *trailing_why_of(const ClaimTracker *t, const AnnotIndex *ix, const SrcPlace *p, const ClaimCand *cd) {
    Ctx *c = t->c;
    const char *file = ix->files.data[p->file];
    const PdbFunc *f = pdbtab_func_at(&c->tabs, p->va);
    const char *name = f ? f->name : NULL;
    if (cd && cd->file && str_ieq(cd->file, file)) {
        /* the definition's lines and the line above them */
        u32 lo = cd->top > 1 ? cd->top - 1 : cd->def_line;
        u32 hi = cd->first_line > cd->def_line ? cd->first_line : cd->def_line;
        if (cd->def_line && p->line >= lo && p->line <= hi) {
            if (cd->kind == CL_INSTANCE) {
                return xprintf("%s counts with 0x%08X once that is claimed", cd->pdb->name, cd->instance_of);
            }
            return xprintf("%s is %s here: %s", cd->pdb->name, KIND_NAMES[cd->kind], cd->why ? cd->why : "");
        }
    }
    const u64 *a = umap_get(&ix->vas, p->va);
    if (a) {
        const SrcPlace *at = &ix->at.data[*a - 1];
        return xprintf("%s is annotated on %s:%u", name ? name : "the address",
                       shown_path(c, ix->files.data[at->file]), at->line);
    }
    if (!f) return xprintf("no PDB procedure starts at 0x%08X", p->va);
    if (cd && cd->kind == CL_INSTANCE) {
        return xprintf("%s counts with 0x%08X once that is claimed", name, cd->instance_of);
    }
    if (cd && cd->file && cd->def_line) {
        return xprintf("%s is defined on %s:%u (%s)", name, shown_path(c, cd->file), cd->def_line, KIND_NAMES[cd->kind]);
    }
    if (cd) return xprintf("%s is %s", name, KIND_NAMES[cd->kind]);
    const u64 *slot = umap_get(&t->by_va, p->va);
    if (!slot) return xprintf("no unit of the run emits %s", name);
    const ClaimCand *x = &t->cands.data[*slot - 1];
    if (x->covered) return xprintf("%s counts already (claimed, an INSTANCE, or compiler-generated)", name);
    if (x->not_match || !x->seen_match) return xprintf("%s is not MATCH in the run", name);
    return xprintf("%s counts with another annotated address of its definition", name);
}

/* Why the trailing `// match: 0x<va>` comment at p stays (allocated): `cd` is the run's unclaimed MATCH function at
 * that address (NULL: none). */
static char *trailing_why(const ClaimTracker *t, const AnnotIndex *ix, const SrcPlace *p, const ClaimCand *cd) {
    char *why = trailing_why_of(t, ix, p, cd);
    if (!p->decl) return why;
    char *both = xprintf("on a declaration; %s", why);
    free(why);
    return both;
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

/* The PDB line of a `// match:` function of the file being planned: only where the PDB names a file of its name. */
typedef struct {
    Ctx *c;
    const char *base; /* the file's name */
} RoomPdbArg;

static u32 room_pdb_line(void *arg, u32 va, const char **name_out) {
    const RoomPdbArg *a = arg;
    const PdbFunc *f = pdbtab_func_at(&a->c->tabs, va);
    if (!f || !f->line || !str_ieq(path_basename(f->file), a->base)) return 0;
    *name_out = f->name;
    return f->line;
}

static void revert_changed(Changed *ch, const Regress *why) {
    if (ch->reverted) return;
    if (!fs_write_atomic(ch->path, ch->text, ch->len)) {
        fprintf(stderr, "match: --claim: writing %s back: %s\n", ch->path, err_msg());
    }
    ch->reverted = true;
    ch->why = why->va ? xprintf("written back: 0x%08X %s (%s)", why->va, why->what, why->unit)
                      : xprintf("written back: %s (%s)", why->what, why->unit);
}

/* After --make-room --write: compiles again each unit that read a changed file, and writes back the files whose
 * edits changed a function (or a global) that was MATCH; then the units that read a file written back and a file
 * still changed, until nothing more is written back. */
static void verify_changes(ClaimTracker *t, ClaimRerun rerun, void *rerun_arg) {
    U32Map by_id = {0}; /* file id -> index + 1 into changed */
    U32Map check = {0}; /* the changed files whose readers are compiled in this round */
    for (size_t i = 0; i < t->changed.len; i++) {
        umap_set(&by_id, t->changed.data[i].id, i + 1);
        umap_set(&check, t->changed.data[i].id, 1);
    }
    for (int round = 0; round < 4; round++) {
        StrList units = {0};
        for (size_t u = 0; u < t->units.len; u++) {
            const UnitRec *ur = &t->units.data[u];
            bool reads_check = false, reads_live = false;
            for (size_t i = 0; i < ur->files.len; i++) {
                const u64 *ci = umap_get(&by_id, ur->files.data[i]);
                if (!ci) continue;
                reads_check |= umap_get(&check, ur->files.data[i]) != NULL;
                reads_live |= !t->changed.data[*ci - 1].reverted;
            }
            if (reads_check && reads_live) vec_push(&units, xstrdup(ur->path));
        }
        if (!units.len) break;
        smap_free(&t->seen);
        memset(&t->seen, 0, sizeof t->seen);
        size_t first = t->regress.len;
        u32 rerun0 = t->rerun_units, compared0 = t->compared;
        t->verifying = true;
        rerun(rerun_arg, &units);
        t->verifying = false;
        if (round > 0) {
            /* the first round's counts describe the edits */
            t->rerun_units = rerun0;
            t->compared = compared0;
        }
        for (size_t u = 0; u < t->units.len; u++) {
            const UnitRec *ur = &t->units.data[u];
            bool listed = false;
            for (size_t i = 0; i < units.len && !listed; i++) listed = str_ieq(units.data[i], ur->path);
            char *key = lower_dup(ur->rel);
            if (listed && !smap_get(&t->seen, key)) add_regress(t, ur->rel, 0, xstrdup("not compiled again"), NULL);
            free(key);
        }
        strlist_free(&units);
        umap_free(&check);
        memset(&check, 0, sizeof check);
        bool any = false;
        for (size_t g = first; g < t->regress.len; g++) {
            const Regress *rg = &t->regress.data[g];
            if (round == 0) t->regressions++;
            const u64 *id = rg->file ? smap_get(&t->file_ids, rg->file) : NULL;
            const u64 *ci = id ? umap_get(&by_id, (u32)(*id - 1)) : NULL;
            if (ci) {
                Changed *ch = &t->changed.data[*ci - 1];
                if (!ch->reverted) {
                    revert_changed(ch, rg);
                    umap_set(&check, ch->id, 1);
                    any = true;
                }
                continue;
            }
            /* not defined in a changed file: every changed file the unit read */
            char *key = lower_dup(rg->unit);
            const u64 *us = smap_get(&t->unit_by_rel, key);
            free(key);
            if (!us) continue;
            const UnitRec *ur = &t->units.data[*us - 1];
            for (size_t i = 0; i < ur->files.len; i++) {
                const u64 *c2 = umap_get(&by_id, ur->files.data[i]);
                if (!c2 || t->changed.data[*c2 - 1].reverted) continue;
                revert_changed(&t->changed.data[*c2 - 1], rg);
                umap_set(&check, ur->files.data[i], 1);
                any = true;
            }
        }
        if (!any) break;
    }
    umap_free(&by_id);
    umap_free(&check);
}

/* ---- vtables: the class a vtable belongs to, and where its `// vtable:` lines go ------------------------------ */

/* A `#pragma` line other than `#pragma warning(pop)` (which closes what is above it): the annotation scan reads a
 * class definition across it (`#pragma warning(push)`, `#pragma warning(disable : 4250)` above a class head). */
static bool is_pragma_above(const char *line) {
    size_t n = 0;
    const char *w = pp_word(line, &n);
    if (!w || !word_is(w, n, "pragma")) return false;
    char *code = line_code(line);
    size_t k = 0;
    for (const char *p = code; *p; p++) {
        if (*p != ' ' && *p != '\t') code[k++] = *p;
    }
    code[k] = 0;
    bool pop = strstr(code, "warning(pop)") != NULL;
    free(code);
    return !pop;
}

bool claim_class_place(const StrList *lines, u32 key_line, const u32 *vas, size_t n, u32 *def_line_out,
                       u32 *read_line_out, u32 *top_out, u32 *pdbx_out, char **why_out) {
    *def_line_out = *read_line_out = *top_out = 0;
    *why_out = NULL;
    for (size_t i = 0; i < n; i++) pdbx_out[i] = 0;
    if (!key_line || key_line > lines->len) {
        *why_out = xprintf("line %u is not in the file", key_line);
        return false;
    }
    size_t s = key_line - 1;
    while (s > 0 && continues_definition(lines->data[s - 1])) s--;
    *def_line_out = (u32)(s + 1);
    /* lines [p, s): the `//` comment lines (and `#pragma` lines) directly above the class head */
    size_t p = s;
    while (p > 0 && (line_comment(lines->data[p - 1]) || is_pragma_above(lines->data[p - 1]))) p--;
    *top_out = (u32)(p + 1);
    size_t r = p; /* the line an annotation above them reads as its definition's */
    while (r < s && line_comment(lines->data[r])) r++;
    *read_line_out = (u32)(r + 1);
    bool under_vtable = false; /* a `// vtable:` line above, among those comment lines */
    for (size_t l = p; l < s; l++) {
        const char *b = line_comment(lines->data[l]);
        if (!b) continue; /* a #pragma line */
        if (str_prefix(b, "vtable:")) {
            under_vtable = true;
            continue;
        }
        if (is_annotation_body(b)) {
            *why_out = xprintf("line %zu holds `%s`", l + 1, skip_ws(lines->data[l]));
            return false;
        }
        if (str_prefix(b, "stop:") || str_prefix(b, "pending:")) {
            if (under_vtable) continue;
            *why_out =
                xprintf("line %zu holds a `// %.*s` under no annotation", l + 1, str_prefix(b, "stop:") ? 5 : 8, b);
            return false;
        }
        bool exact = false;
        u32 va = claim_pdbx_vtable(lines->data[l], &exact);
        for (size_t i = 0; va && i < n; i++) {
            if (vas[i] != va) continue;
            if (!exact) {
                *why_out = xprintf("line %zu holds `%s`, with more after the address: a person decides", l + 1,
                                   skip_ws(lines->data[l]));
                return false;
            }
            pdbx_out[i] = (u32)(l + 1);
        }
    }
    return true;
}

/* A class name for comparisons (allocated): without white space, a `class`, `struct`, `union` or `enum` keyword before
 * a name (in template arguments), and `anonymous namespace'::; with `erase`, without template arguments too. */
static char *class_key(const char *name, bool erase) {
    static const char ANON[] = "`anonymous namespace'::";
    StrBuf sb = {0};
    int depth = 0;
    for (const char *p = name; *p;) {
        if (str_prefix(p, ANON)) {
            p += sizeof ANON - 1;
            continue;
        }
        if (is_ident_char(*p)) {
            const char *e = p;
            while (is_ident_char(*e)) e++;
            size_t n = (size_t)(e - p);
            bool kw = (n == 5 && (memcmp(p, "class", 5) == 0 || memcmp(p, "union", 5) == 0)) ||
                      (n == 6 && memcmp(p, "struct", 6) == 0) || (n == 4 && memcmp(p, "enum", 4) == 0);
            if (!(kw && (*e == ' ' || *e == '\t')) && (!erase || !depth)) sb_append(&sb, p, n);
            p = e;
            continue;
        }
        if (*p == '<') depth++;
        bool keep = *p != ' ' && *p != '\t' && (!erase || (!depth && *p != '>'));
        if (*p == '>' && depth) depth--;
        if (keep) sb_putc(&sb, *p);
        p++;
    }
    return sb_detach(&sb);
}

/* The class definitions under src\ (rules_scan_types), by their names without template arguments. */
typedef struct {
    char *file; /* absolute, lower case */
    char *name; /* qualified, as the source spells it */
    u32 line;   /* its class key's line */
    bool templated;
} ClassAt;

typedef struct {
    VEC(ClassAt) defs;
    VEC(U32Vec) lists;
    StrMap by_key; /* class_key(name, true) -> index + 1 into lists */
    bool ok;
    char *why;
} ClassIndex;

static void class_index_build(Ctx *c, ClassIndex *cx) {
    RulesTypeDefVec defs = {0};
    cx->ok = rules_scan_types(c->root, c->src_dir, &defs);
    if (!cx->ok) cx->why = xprintf("the class definitions under src\\ could not be read: %s", err_msg());
    for (size_t i = 0; i < defs.len; i++) {
        const RulesTypeDef *d = &defs.data[i];
        ClassAt a = {0};
        char *abs = path_is_absolute(d->file) ? xstrdup(d->file) : path_join(c->root, d->file);
        a.file = fs_abspath(abs);
        free(abs);
        str_lower(a.file);
        a.name = xstrdup(d->name);
        a.line = d->line;
        a.templated = d->templated;
        vec_push(&cx->defs, a);
        char *k = class_key(d->name, true);
        bool ins = false;
        u64 *slot = smap_put(&cx->by_key, k, &ins);
        free(k);
        if (ins) {
            vec_push_zero(&cx->lists);
            *slot = cx->lists.len;
        }
        vec_push(&cx->lists.data[*slot - 1], (u32)(cx->defs.len - 1));
    }
    rules_typedefs_free(&defs);
}

static void class_index_free(ClassIndex *cx) {
    for (size_t i = 0; i < cx->defs.len; i++) {
        free(cx->defs.data[i].file);
        free(cx->defs.data[i].name);
    }
    vec_free(&cx->defs);
    for (size_t i = 0; i < cx->lists.len; i++) vec_free(&cx->lists.data[i]);
    vec_free(&cx->lists);
    smap_free(&cx->by_key);
    free(cx->why);
}

/* "file:line, file:line" of the definitions (allocated). */
static char *class_places(const ClaimTracker *t, const ClassIndex *cx, const U32Vec *v) {
    StrBuf sb = {0};
    for (size_t i = 0; i < v->len; i++) {
        const ClassAt *a = &cx->defs.data[v->data[i]];
        sb_printf(&sb, "%s%s:%u", i ? ", " : "", shown_path(t->c, a->file), a->line);
    }
    return sb_detach(&sb);
}

/* The one definition of the vtable's class in the files under src\ that its unit read (an index into cx->defs), or -1
 * with *why (allocated): none, several, or an explicit specialization of the template spelled otherwise. */
static i32 find_class(const ClaimTracker *t, const ClassIndex *cx, const ClaimCand *cd, char **why) {
    *why = NULL;
    if (!cx->ok) {
        *why = xstrdup(cx->why);
        return -1;
    }
    if (cd->urec < 0 || !*cd->cls) {
        *why = xstrdup("no unit or class name");
        return -1;
    }
    const UnitRec *ur = &t->units.data[cd->urec];
    U32Map read = {0};
    for (size_t i = 0; i < ur->files.len; i++) umap_set(&read, ur->files.data[i], 1);
    char *ekey = class_key(cd->cls, true), *nkey = class_key(cd->cls, false);
    bool inst = strchr(cd->cls, '<') != NULL;
    const u64 *li = smap_get(&cx->by_key, ekey);
    U32Vec exact = {0}, spec = {0}, prim = {0};
    for (size_t i = 0; li && i < cx->lists.data[*li - 1].len; i++) {
        u32 di = cx->lists.data[*li - 1].data[i];
        const ClassAt *a = &cx->defs.data[di];
        const u64 *fid = smap_get(&t->file_ids, a->file);
        if (!fid || !umap_get(&read, (u32)(*fid - 1))) continue;
        bool args = strchr(a->name, '<') != NULL;
        if (args && inst) {
            char *k = class_key(a->name, false);
            if (strcmp(k, nkey) == 0) vec_push(&exact, di);
            else vec_push(&spec, di);
            free(k);
        } else if (!args && a->templated == inst) {
            vec_push(&prim, di);
        }
    }
    i32 found = -1;
    const U32Vec *pick = exact.len ? &exact : prim.len && !spec.len ? &prim : NULL;
    if (pick && pick->len == 1) {
        found = (i32)pick->data[0];
    } else if (pick) {
        char *at = class_places(t, cx, pick);
        *why = xprintf("%s is defined in %zu places: %s", cd->cls, pick->len, at);
        free(at);
    } else if (spec.len) {
        char *at = class_places(t, cx, &spec);
        *why = xprintf("%s: the specializations defined (%s) are not spelled %s", cd->cls, at, nkey);
        free(at);
    } else {
        *why = xprintf("no definition of %s%s in the files under src\\ that %s read", cd->cls,
                       inst ? " (or of its template)" : "", ur->rel);
    }
    vec_free(&exact);
    vec_free(&spec);
    vec_free(&prim);
    free(ekey);
    free(nkey);
    umap_free(&read);
    return found;
}

static int cmp_vtable_place(const void *a, const void *b) {
    const ClaimCand *x = *(const ClaimCand *const *)a, *y = *(const ClaimCand *const *)b;
    int c = str_icmp(x->file ? x->file : "", y->file ? y->file : "");
    if (c) return c;
    if (x->first_line != y->first_line) return x->first_line < y->first_line ? -1 : 1;
    return x->va < y->va ? -1 : x->va > y->va ? 1 : 0;
}

/* ---- the edits of one file, and the names check ------------------------------------------------------------- */

typedef struct {
    char *path; /* as the folder spells it */
    char *text;
    size_t len;
    StrList lines;
    bool ok;
    char *why;
    char *out; /* the text with the planned edits */
    size_t out_len;
} FileText;

typedef VEC(FileText) FileTextVec;

/* The file's text (an index into *ftexts), read once. */
static size_t file_text(FileTextVec *ftexts, StrMap *texts, const char *path) {
    char *key = lower_dup(path);
    u64 *slot = smap_put(texts, key, NULL);
    free(key);
    if (!*slot) {
        FileText *ft = vec_push_zero(ftexts);
        *slot = ftexts->len;
        ft->path = xstrdup(path);
        ft->ok = reads_lines(ft->path, &ft->text, &ft->len, &ft->lines);
        if (!ft->ok) ft->why = xstrdup(err_msg());
    }
    return (size_t)(*slot - 1);
}

typedef VEC(ClaimCand *) CandPtrVec;

/* Plans the edits of one file (ft->out): each candidate there that has a blank line (CL_CLAIM) or room to make, as
 * placed (kind0), unless refused for its names; each one checked by reading the edited text back. */
static void plan_file(ClaimTracker *t, FileText *ft, CandPtrVec *todo) {
    Ctx *c = t->c;
    VEC(ClaimEdit) edits = {0};
    CandPtrVec owners = {0};
    VEC(RoomEdit) rooms = {0};
    CandPtrVec room_owners = {0};
    for (size_t i = 0; i < todo->len; i++) {
        ClaimCand *cd = todo->data[i];
        if (cd->kind == CL_NAMES || cd->kind == CL_RULES) continue;
        if ((cd->kind0 != CL_CLAIM && !cd->room) || !cd->file || !str_ieq(cd->file, ft->path)) continue;
        cd->kind = cd->kind0;
        const char *d = ft->lines.data[cd->def_line - 1];
        const char *name = cd->vtable ? cd->cls : cd->pdb->name;
        if (cd->kind == CL_CLAIM) {
            ClaimEdit e = {0};
            e.va = cd->va;
            e.kind = cd->vtable ? ANNOT_VTABLE : ANNOT_MATCH;
            e.slot = cd->slot;
            e.line_end = cd->line_end;
            e.replace = cd->replace;
            e.def_line = cd->vtable && cd->read_line ? cd->read_line : cd->def_line;
            e.pdb_name = name;
            e.has_nparams = !cd->vtable && cd->pdb->has_nparams;
            e.nparams = cd->vtable ? 0 : cd->pdb->nparams;
            e.indent = xstrndup(d, (size_t)(skip_ws(d) - d));
            e.first_line = cd->vtable ? cd->def_line : cd->first_line;
            vec_push(&edits, e);
            vec_push(&owners, cd);
            continue;
        }
        RoomEdit e = {0};
        e.va = cd->va;
        e.kind = cd->vtable ? ANNOT_VTABLE : ANNOT_MATCH;
        e.top = cd->top;
        e.def_line = cd->vtable && cd->read_line ? cd->read_line : cd->def_line;
        e.first_line = cd->vtable ? 0 : cd->first_line;
        /* the PDB's line applies only where our definition is in the PDB's file */
        e.pdb_line = !cd->vtable && str_ieq(path_basename(cd->file), path_basename(cd->pdb->file)) ? cd->pdb->line : 0;
        e.pdb_name = name;
        e.has_nparams = !cd->vtable && cd->pdb->has_nparams;
        e.nparams = cd->vtable ? 0 : cd->pdb->nparams;
        e.indent = xstrndup(d, (size_t)(skip_ws(d) - d));
        vec_push(&rooms, e);
        vec_push(&room_owners, cd);
    }
    free(ft->out);
    ft->out = NULL;
    ft->out_len = ft->len;
    if (edits.len) {
        ft->out = claim_apply_text(ft->path, ft->text, ft->len, edits.data, edits.len, &ft->out_len);
    } else {
        ft->out = xstrndup(ft->text, ft->len);
    }
    for (size_t k = 0; k < edits.len; k++) {
        if (edits.data[k].applied) {
            owners.data[k]->stripped = edits.data[k].stripped;
            continue;
        }
        owners.data[k]->kind = CL_VERIFY;
        free(owners.data[k]->why);
        owners.data[k]->why = edits.data[k].why;
        edits.data[k].why = NULL;
    }
    if (rooms.len) {
        /* the functions whose first lines our objects give, in this file */
        VEC(RoomFunc) funcs = {0};
        char *lower = lower_dup(ft->path);
        for (size_t i = 0; i < t->placed.len; i++) {
            const Placed *p = &t->placed.data[i];
            if (strcmp(p->file, lower) != 0) continue;
            RoomFunc rf = {p->first_line, p->pdb_line, p->name};
            vec_push(&funcs, rf);
        }
        free(lower);
        RoomPdbArg pa = {c, path_basename(ft->path)};
        size_t room_len = 0;
        char *room = claim_room_text(ft->path, ft->out, ft->out_len, rooms.data, rooms.len, funcs.data, funcs.len,
                                     room_pdb_line, &pa, &room_len);
        free(ft->out);
        ft->out = room;
        ft->out_len = room_len;
        vec_free(&funcs);
        for (size_t k = 0; k < rooms.len; k++) {
            ClaimCand *cd = room_owners.data[k];
            RoomEdit *e = &rooms.data[k];
            if (e->applied) {
                cd->kind = CL_ROOM;
                cd->blank = e->blank;
                cd->above = e->above;
                cd->moved = e->moved;
                cd->stripped = e->stripped;
                continue;
            }
            cd->kind = e->why && str_prefix(e->why, "does not read back") ? CL_VERIFY : CL_NOROOM;
            free(cd->why);
            cd->why = e->why;
            e->why = NULL;
        }
    }
    for (size_t k = 0; k < edits.len; k++) {
        free(edits.data[k].why);
        free(edits.data[k].indent);
    }
    for (size_t k = 0; k < rooms.len; k++) {
        free(rooms.data[k].why);
        free((char *)rooms.data[k].indent);
    }
    vec_free(&edits);
    vec_free(&owners);
    vec_free(&rooms);
    vec_free(&room_owners);
}

/* A finding of rules.exe that refuses a claim: a name that is not the PDB's (R7: a parameter the PDB does not name,
 * a decompiler's or a malformed placeholder name; R17: a local the PDB does not list), or any error (the gate refuses a
 * claimed function with one). */
static ClaimKind refusal_of(const RulesFinding *f) {
    if (strcmp(f->rule, "R7") == 0) return CL_NAMES;
    if (strcmp(f->rule, "R17") == 0 && strstr(f->message, "the PDB lists no local of that name")) return CL_NAMES;
    if (f->severity == RULES_ERROR) return CL_RULES;
    return CL_COUNT;
}

/* Runs the code-rule checker over the planned texts and refuses each planned function whose definition (from its new
 * annotation to its closing brace) holds a refusing finding (refusal_of); then plans again the files that held one.
 * Returns the number refused, or -1 when the checker could not run (nothing is refused then). */
static int check_names(ClaimTracker *t, FileTextVec *ftexts, CandPtrVec *todo, char **why_out) {
    Ctx *c = t->c;
    *why_out = NULL;
    VEC(RulesOverlay) ov = {0};
    StrList paths = {0};
    for (size_t i = 0; i < ftexts->len; i++) {
        FileText *ft = &ftexts->data[i];
        if (!ft->ok || !ft->out || (ft->out_len == ft->len && memcmp(ft->out, ft->text, ft->len) == 0)) continue;
        RulesOverlay o = {ft->path, ft->out, ft->out_len};
        vec_push(&ov, o);
        vec_push(&paths, xstrdup(ft->path));
    }
    if (!paths.len) {
        vec_free(&ov);
        return 0;
    }
    RulesOptions opt = {c->root, NULL, false, ov.data, ov.len};
    RulesResult rr;
    if (!rules_check(&opt, (const char *const *)paths.data, paths.len, &rr)) {
        *why_out = xstrdup(err_msg());
        vec_free(&ov);
        strlist_free(&paths);
        return -1;
    }
    U32Map planned = {0}; /* va -> index + 1 into todo: a function with an edit planned */
    for (size_t i = 0; i < todo->len; i++) {
        const ClaimCand *cd = todo->data[i];
        if (!cd->vtable && (cd->kind == CL_CLAIM || cd->kind == CL_ROOM)) umap_set(&planned, cd->va, i + 1);
    }
    int refused = 0;
    StrMap again = {0}; /* the files to plan again (lower case) */
    for (size_t i = 0; i < rr.findings.len; i++) {
        const RulesFinding *f = &rr.findings.data[i];
        ClaimKind k = f->func_va ? refusal_of(f) : CL_COUNT;
        const u64 *ti = k != CL_COUNT ? umap_get(&planned, f->func_va) : NULL;
        if (!ti) continue;
        ClaimCand *cd = todo->data[*ti - 1];
        if (cd->kind == CL_NAMES || cd->kind == CL_RULES) continue; /* its first finding names the reason */
        cd->kind = k;
        free(cd->why);
        cd->why = xprintf("%s line %u: %s", f->rule, f->line, f->message);
        char *lower = lower_dup(cd->file);
        smap_set(&again, lower, 1);
        free(lower);
        refused++;
    }
    for (size_t i = 0; i < ftexts->len; i++) {
        FileText *ft = &ftexts->data[i];
        char *lower = lower_dup(ft->path);
        bool redo = smap_get(&again, lower) != NULL;
        free(lower);
        if (redo) plan_file(t, ft, todo);
    }
    smap_free(&again);
    umap_free(&planned);
    rules_result_free(&rr);
    vec_free(&ov);
    strlist_free(&paths);
    return refused;
}

int claim_finish(ClaimTracker *t, bool do_write, size_t nunits, ClaimRerun rerun, void *rerun_arg) {
    Ctx *c = t->c;
    AnnotIndex ix = {0};
    index_src(c, &ix);
    char *src_prefix = xprintf("%s\\", c->src_dir);

    /* the unclaimed MATCH functions */
    CandPtrVec todo = {0};
    for (size_t i = 0; i < t->cands.len; i++) {
        ClaimCand *cd = &t->cands.data[i];
        if (cd->vtable || cd->covered || !cd->seen_match || cd->not_match || umap_get(&ix.vas, cd->va)) continue;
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
    size_t nfuncs = todo.len;

    /* where each definition is and where its annotation goes */
    StrMap texts = {0}; /* file lower -> index + 1 into ftexts */
    FileTextVec ftexts = {0};
    ClaimKind none = t->make_room ? CL_NOROOM : CL_NOSLOT;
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
        FileText *ft = &ftexts.data[file_text(&ftexts, &texts, cd->file)];
        if (!ft->ok) {
            cd->kind = none;
            cd->why = xstrdup(ft->why);
            continue;
        }
        PlaceKind pk = find_place(&ft->lines, cd->first_line, &cd->def_line, &cd->top, &cd->why);
        char *test = cd->def_line == cd->first_line && cd->def_line
                         ? srcdef_test_name(ft->lines.data[cd->def_line - 1])
                         : NULL;
        if (test) { /* the constructor, not the PerformTest whose `// match:` stands above the line */
            free(test);
            cd->kind = none;
            free(cd->why);
            cd->why = xprintf("line %u is a UnitTest macro line: its constructor's address goes at the line's end, by hand",
                              cd->def_line);
        } else if (pk == PLACE_BLANK) {
            cd->slot = cd->top - 1;
        } else if (pk == PLACE_CODE && cd->def_line == cd->first_line &&
                   srcdef_one_line_def(ft->lines.data[cd->def_line - 1], NULL)) {
            cd->slot = cd->def_line;
            cd->line_end = true;
            free(cd->why);
            cd->why = NULL;
        } else {
            cd->kind = none;
            cd->room = pk == PLACE_CODE && t->make_room;
        }
    }

    /* the unclaimed MATCH vtables of the run's modules: each one's class, the line its `// vtable:` takes */
    CandPtrVec vts = {0};
    for (size_t i = 0; i < t->cands.len; i++) {
        ClaimCand *cd = &t->cands.data[i];
        if (!cd->vtable || cd->covered || !cd->own || !cd->seen_match || cd->not_match) continue;
        if (umap_get(&ix.vt_vas, cd->va)) continue;
        vec_push(&vts, cd);
    }
    if (vts.len) {
        ClassIndex cx = {0};
        class_index_build(c, &cx);
        for (size_t i = 0; i < vts.len; i++) {
            ClaimCand *cd = vts.data[i];
            free(cd->why);
            cd->why = NULL;
            cd->kind = CL_CLAIM;
            if (cd->rtc_unit) {
                cd->kind = CL_RTC;
                continue;
            }
            if (cd->copy_bad) {
                cd->kind = CL_COPY;
                continue;
            }
            char *why = NULL;
            i32 di = find_class(t, &cx, cd, &why);
            if (di < 0) {
                cd->kind = CL_NOCLASS;
                cd->why = why;
                continue;
            }
            const ClassAt *a = &cx.defs.data[di];
            const char *spelled = src_file(&ix, a->file);
            if (!spelled) {
                cd->kind = CL_NOCLASS;
                cd->why = xprintf("%s is defined in %s, not a file under src\\", cd->cls, a->file);
                continue;
            }
            free(cd->file);
            cd->file = xstrdup(spelled);
            cd->first_line = a->line;
        }
        class_index_free(&cx);
        if (vts.len > 1) qsort(vts.data, vts.len, sizeof *vts.data, cmp_vtable_place);
        /* a class at a time: a `// pdbx: ..., vtable 0x<va>` line above its head is replaced; the others take the blank
         * lines directly above its comment lines, the lowest address the highest line; or room is made */
        for (size_t i = 0; i < vts.len;) {
            if (vts.data[i]->kind != CL_CLAIM) {
                i++;
                continue;
            }
            size_t j = i + 1;
            while (j < vts.len && vts.data[j]->kind == CL_CLAIM && str_ieq(vts.data[j]->file, vts.data[i]->file) &&
                   vts.data[j]->first_line == vts.data[i]->first_line) {
                j++;
            }
            size_t n = j - i;
            FileText *ft = &ftexts.data[file_text(&ftexts, &texts, vts.data[i]->file)];
            u32 *vas = xcalloc(n, sizeof *vas), *pdbx = xcalloc(n, sizeof *pdbx);
            for (size_t k = 0; k < n; k++) vas[k] = vts.data[i + k]->va;
            u32 def_line = 0, read_line = 0, top = 0;
            char *why = NULL;
            bool ok = ft->ok && claim_class_place(&ft->lines, vts.data[i]->first_line, vas, n, &def_line, &read_line,
                                                  &top, pdbx, &why);
            if (!ft->ok) why = xstrdup(ft->why);
            u32 blanks = 0; /* the blank lines directly above the comment lines */
            while (ok && top > blanks + 1 && is_blank(ft->lines.data[top - blanks - 2])) blanks++;
            u32 rest = 0;
            for (size_t k = 0; k < n; k++) rest += !pdbx[k];
            u32 take = rest < blanks ? rest : blanks, taken = 0;
            for (size_t k = 0; k < n; k++) {
                ClaimCand *cd = vts.data[i + k];
                cd->def_line = def_line;
                cd->read_line = read_line;
                cd->top = top;
                if (!ok) {
                    cd->kind = none;
                    cd->why = xstrdup(why);
                } else if (pdbx[k]) {
                    /* it reads the first line below it that is not a `//` comment */
                    cd->slot = pdbx[k];
                    cd->replace = true;
                    u32 rl = pdbx[k] + 1;
                    while (rl < def_line && line_comment(ft->lines.data[rl - 1])) rl++;
                    cd->read_line = rl;
                } else if (taken < take) {
                    cd->slot = top - take + taken++;
                } else {
                    cd->kind = none;
                    cd->room = t->make_room;
                    if (top - blanks <= 1) {
                        cd->why = xstrdup("no line above the class head");
                    } else if (blanks) {
                        cd->why =
                            xprintf("no blank line left above line %u for another `// vtable:` line", top - blanks);
                    } else {
                        const char *shown = skip_ws(ft->lines.data[top - 2]);
                        size_t len = strlen(shown);
                        cd->why = xprintf("line %u is not blank: `%.*s%s`", top - 1, (int)(len > 60 ? 60 : len), shown,
                                          len > 60 ? "..." : "");
                    }
                }
            }
            free(why);
            free(vas);
            free(pdbx);
            i = j;
        }
        for (size_t i = 0; i < vts.len; i++) vec_push(&todo, vts.data[i]);
    }
    for (size_t i = 0; i < todo.len; i++) todo.data[i]->kind0 = todo.data[i]->kind;

    /* the edits, file by file: each one checked by reading the edited text back; then the names of the functions
     * planned, checked by rules.exe over the edited texts, those refused taken out and their files planned again */
    for (size_t fi = 0; fi < ftexts.len; fi++) {
        if (ftexts.data[fi].ok) plan_file(t, &ftexts.data[fi], &todo);
    }
    char *names_why = NULL;
    int names = check_names(t, &ftexts, &todo, &names_why);
    if (names < 0) fprintf(stderr, "match: --claim: the names check (rules.exe) did not run: %s\n", names_why);
    free(names_why);

    int rc = 0;
    for (size_t fi = 0; fi < ftexts.len; fi++) {
        FileText *ft = &ftexts.data[fi];
        if (!ft->ok || !ft->out) continue;
        bool changed = ft->out_len != ft->len || memcmp(ft->out, ft->text, ft->out_len) != 0;
        if (!do_write || !changed) continue;
        if (!fs_write_atomic(ft->path, ft->out, ft->out_len)) {
            fprintf(stderr, "match: --claim: writing %s: %s\n", ft->path, err_msg());
            rc = 2;
            for (size_t i = 0; i < todo.len; i++) {
                ClaimCand *cd = todo.data[i];
                if ((cd->kind != CL_CLAIM && cd->kind != CL_ROOM) || !str_ieq(cd->file, ft->path)) continue;
                cd->kind = CL_VERIFY;
                free(cd->why);
                cd->why = xprintf("not written: %s", err_msg());
            }
        } else if (t->make_room) {
            Changed *ch = vec_push_zero(&t->changed);
            ch->path = xstrdup(ft->path);
            ch->text = ft->text;
            ch->len = ft->len;
            ft->text = NULL;
            char *lp = lower_dup(ft->path);
            ch->id = file_id(t, lp);
            free(lp);
        }
    }

    /* after --make-room --write: compile again what read a changed file; write back a file whose edit changed a
     * function that was MATCH */
    bool verified = false;
    if (do_write && t->make_room && t->changed.len && rerun) {
        verify_changes(t, rerun, rerun_arg);
        verified = true;
        for (size_t ci = 0; ci < t->changed.len; ci++) {
            const Changed *ch = &t->changed.data[ci];
            if (!ch->reverted) continue;
            for (size_t i = 0; i < todo.len; i++) {
                ClaimCand *cd = todo.data[i];
                if ((cd->kind != CL_CLAIM && cd->kind != CL_ROOM) || !str_ieq(cd->file, ch->path)) continue;
                cd->kind = CL_REVERTED;
                free(cd->why);
                cd->why = xstrdup(ch->why);
            }
        }
    }

    /* the listing: the functions, then the vtables */
    if (todo.len > 1) qsort(todo.data, todo.len, sizeof *todo.data, cmp_cand_ptr);
    u32 counts[CL_COUNT] = {0}, vcounts[CL_COUNT] = {0}, line_ends = 0;
    for (int pass = 0; pass < 2; pass++) {
        for (size_t i = 0; i < todo.len; i++) {
            const ClaimCand *cd = todo.data[i];
            if (cd->vtable != (pass == 1)) continue;
            (cd->vtable ? vcounts : counts)[cd->kind]++;
            /* a vtable's line names it "vtable Class::`vftable'" */
            char *name = cd->vtable ? xprintf("vtable %s", cd->vt_name) : xstrdup(cd->pdb->name);
            char strip[96] = "";
            if (cd->stripped) {
                snprintf(strip, sizeof strip, "; the trailing `// match:` on line %u taken off", cd->stripped);
            }
            if (cd->replace) snprintf(strip, sizeof strip, ", the `// pdbx:` line it held");
            switch (cd->kind) {
            case CL_CLAIM:
                line_ends += cd->line_end;
                printf("CLAIM    0x%08X  %s:%u  %s  (%sline %u%s)%s\n", cd->va, shown_path(c, cd->file), cd->def_line,
                       name, cd->line_end ? "the end of " : "", cd->slot, strip, cd->own ? "" : "  [SHARED]");
                break;
            case CL_ROOM:
                if (cd->blank) {
                    printf("ROOM     0x%08X  %s:%u  %s  (took blank line %u %s: %u line%s moved %s%s)%s\n", cd->va,
                           shown_path(c, cd->file), cd->def_line, name, cd->blank, cd->above ? "above" : "below",
                           cd->moved, cd->moved == 1 ? "" : "s", cd->above ? "up" : "down", strip,
                           cd->own ? "" : "  [SHARED]");
                } else {
                    printf("ROOM     0x%08X  %s:%u  %s  (took the end of the file: %u line%s moved down%s)%s\n", cd->va,
                           shown_path(c, cd->file), cd->def_line, name, cd->moved, cd->moved == 1 ? "" : "s", strip,
                           cd->own ? "" : "  [SHARED]");
                }
                break;
            case CL_NOSLOT:
            case CL_NOROOM:
            case CL_VERIFY:
            case CL_REVERTED:
            case CL_NAMES:
            case CL_RULES:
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
            case CL_NOCLASS:
                printf("%-8s 0x%08X  %s  (%s)\n", KIND_NAMES[cd->kind], cd->va, name, cd->why ? cd->why : "");
                break;
            case CL_WRONGMOD: {
                const PdbModule *m = pdbtab_module(&c->tabs, cd->pdb->mod);
                printf("MODULE   0x%08X  %s:%u  %s  (defined in the unit; the PDB places it in %s)\n", cd->va,
                       shown_path(c, cd->file), cd->first_line, name, m ? m->object : "another module");
                break;
            }
            case CL_RTC:
                printf("RTC      0x%08X  %s  (%s claims nothing yet and its .rtc sections are not MATCH: a claim fails "
                       "it)\n",
                       cd->va, name, cd->rtc_unit);
                break;
            case CL_COPY:
                printf("COPY     0x%08X  %s  (%s: a `// vtable:` line claims every unit's copy, and fails that unit)\n",
                       cd->va, name, cd->copy_bad);
                break;
            default: break;
            }
            free(name);
        }
    }
    /* the trailing `// match:` comments of the run's files that no edit took off */
    u32 trailing_off = 0, trailing_left = 0;
    {
        U32Map in_todo = {0}; /* va -> index + 1 into todo */
        for (size_t i = 0; i < todo.len; i++) {
            if (!todo.data[i]->vtable) umap_set(&in_todo, todo.data[i]->va, i + 1);
        }
        for (size_t i = 0; i < ix.trailing.len; i++) {
            const SrcPlace *p = &ix.trailing.data[i];
            const char *file = ix.files.data[p->file];
            char *lower = lower_dup(file);
            bool run = smap_get(&t->run_files, lower) != NULL;
            free(lower);
            if (!run) continue;
            const u64 *ti = umap_get(&in_todo, p->va);
            const ClaimCand *cd = ti ? todo.data[*ti - 1] : NULL;
            if (cd && (cd->kind == CL_CLAIM || cd->kind == CL_ROOM) && cd->stripped == p->line && cd->file &&
                str_ieq(cd->file, file)) {
                trailing_off++;
                continue;
            }
            trailing_left++;
            char *why = trailing_why(t, &ix, p, cd);
            printf("TRAILING %s:%u  0x%08X  (%s)\n", shown_path(c, file), p->line, p->va, why);
            free(why);
        }
        umap_free(&in_todo);
    }
    u32 unclaimed = (u32)nfuncs;
    const char *done = do_write ? "annotated" : "to annotate";
    StrBuf line = {0};
    sb_printf(&line, "claim: %zu unit%s: %u unclaimed MATCH function%s: %u %s (%u at the end of their line)", nunits,
              nunits == 1 ? "" : "s", unclaimed, unclaimed == 1 ? "" : "s", counts[CL_CLAIM], done, line_ends);
    if (t->make_room) {
        sb_printf(&line, ", %u %s by making room, %u without room", counts[CL_ROOM], done, counts[CL_NOROOM]);
    } else {
        sb_printf(&line, ", %u without a blank line", counts[CL_NOSLOT]);
    }
    sb_printf(&line, ", %u not read back", counts[CL_VERIFY]);
    if (verified) sb_printf(&line, ", %u reverted", counts[CL_REVERTED]);
    sb_printf(&line, ", %u refused for their names, %u for a code-rule error", counts[CL_NAMES], counts[CL_RULES]);
    sb_printf(&line,
              ", %u more instance%s of those, %u decided by their owner's unit, %u outside src\\, %u in the wrong "
              "unit, %u held by a unit's .rtc sections; trailing `// match:` comments: %u %s, %u left",
              counts[CL_INSTANCE], counts[CL_INSTANCE] == 1 ? "" : "s", counts[CL_OWNER], counts[CL_OUTSIDE],
              counts[CL_WRONGMOD], counts[CL_RTC], trailing_off, do_write ? "taken off" : "to take off",
              trailing_left);
    u32 nvt = (u32)vts.len, replaced = 0;
    for (size_t i = 0; i < vts.len; i++) replaced += vts.data[i]->kind == CL_CLAIM && vts.data[i]->replace;
    sb_printf(&line, "; %u unclaimed MATCH vtable%s: %u %s (%u in place of a `// pdbx:` line)", nvt,
              nvt == 1 ? "" : "s", vcounts[CL_CLAIM], done, replaced);
    if (t->make_room) {
        sb_printf(&line, ", %u %s by making room, %u without room", vcounts[CL_ROOM], done, vcounts[CL_NOROOM]);
    } else {
        sb_printf(&line, ", %u without a blank line", vcounts[CL_NOSLOT]);
    }
    sb_printf(&line, ", %u not read back", vcounts[CL_VERIFY]);
    if (verified) sb_printf(&line, ", %u reverted", vcounts[CL_REVERTED]);
    sb_printf(&line,
              ", %u without one definition of their class, %u held by a unit's .rtc sections, %u by a SHARED copy%s",
              vcounts[CL_NOCLASS], vcounts[CL_RTC], vcounts[CL_COPY],
              !do_write && (counts[CL_CLAIM] || counts[CL_ROOM] || vcounts[CL_CLAIM] || vcounts[CL_ROOM])
                  ? " (dry run; --write applies)"
                  : "");
    printf("%s\n", sb_cstr(&line));
    sb_free(&line);
    if (verified) {
        /* the new annotations that now claim a MATCH function or vtable, and the instances that count with them */
        U32Map fresh = {0};
        u32 written = 0, holds = 0, instances = 0, files = 0, reverted = 0;
        for (size_t i = 0; i < todo.len; i++) {
            const ClaimCand *cd = todo.data[i];
            if (cd->kind != CL_CLAIM && cd->kind != CL_ROOM) continue;
            written++;
            umap_set(&fresh, cd->va, 1);
            if (umap_get(&t->counted_after, cd->va)) holds++;
        }
        for (size_t i = 0; i < todo.len; i++) {
            const ClaimCand *cd = todo.data[i];
            if (cd->kind == CL_INSTANCE && umap_get(&fresh, cd->instance_of) && umap_get(&t->counted_after, cd->va)) {
                instances++;
            }
        }
        for (size_t ci = 0; ci < t->changed.len; ci++) {
            files++;
            reverted += t->changed.data[ci].reverted;
        }
        for (size_t g = 0; g < t->regress.len; g++) {
            const Regress *rg = &t->regress.data[g];
            printf("REGRESS  0x%08X  %s  %s\n", rg->va, rg->unit, rg->what);
        }
        printf("make-room: %u file%s written, %u written back; %u unit%s compiled again: %u MATCH function%s (each "
               "unit's copy) compared, %u no longer MATCH; %u of the %u new annotation%s claim a MATCH function or "
               "vtable, %u more instance%s count with them\n",
               files, files == 1 ? "" : "s", reverted, t->rerun_units, t->rerun_units == 1 ? "" : "s", t->compared,
               t->compared == 1 ? "" : "s", t->regressions, holds, written, written == 1 ? "" : "s", instances,
               instances == 1 ? "" : "s");
        umap_free(&fresh);
    }
    for (int pass = 0; pass < 2 && !rc; pass++) {
        const u32 *n = pass ? vcounts : counts;
        if (n[CL_NOSLOT] || n[CL_NOROOM] || n[CL_VERIFY] || n[CL_REVERTED] || n[CL_NAMES] || n[CL_RULES] ||
            n[CL_NOCLASS] || n[CL_COPY]) {
            rc = 1;
        }
    }

    for (size_t fi = 0; fi < ftexts.len; fi++) {
        free(ftexts.data[fi].path);
        free(ftexts.data[fi].text);
        free(ftexts.data[fi].why);
        free(ftexts.data[fi].out);
        strlist_free(&ftexts.data[fi].lines);
    }
    vec_free(&ftexts);
    smap_free(&texts);
    vec_free(&todo);
    vec_free(&vts);
    free(src_prefix);
    umap_free(&ix.vas);
    umap_free(&ix.vt_vas);
    smap_free(&ix.by_def);
    smap_free(&ix.file_by_lower);
    strlist_free(&ix.files);
    vec_free(&ix.funcs);
    vec_free(&ix.at);
    vec_free(&ix.trailing);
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
        free(t->cands.data[i].vt_name);
        free(t->cands.data[i].cls);
        free(t->cands.data[i].copy_bad);
    }
    vec_free(&t->cands);
    umap_free(&t->by_va);
    free(t->src_lower);
    smap_free(&t->run_files);
    for (size_t i = 0; i < t->placed.len; i++) free(t->placed.data[i].file);
    vec_free(&t->placed);
    umap_free(&t->placed_by_va);
    for (size_t i = 0; i < t->units.len; i++) {
        UnitRec *ur = &t->units.data[i];
        free(ur->rel);
        free(ur->path);
        vec_free(&ur->files);
        umap_free(&ur->funcs);
        umap_free(&ur->data);
    }
    vec_free(&t->units);
    smap_free(&t->unit_by_rel);
    strlist_free(&t->file_names);
    smap_free(&t->file_ids);
    for (size_t i = 0; i < t->changed.len; i++) {
        free(t->changed.data[i].path);
        free(t->changed.data[i].text);
        free(t->changed.data[i].why);
    }
    vec_free(&t->changed);
    smap_free(&t->seen);
    for (size_t i = 0; i < t->regress.len; i++) {
        free(t->regress.data[i].unit);
        free(t->regress.data[i].what);
        free(t->regress.data[i].file);
    }
    vec_free(&t->regress);
    umap_free(&t->counted_after);
    free(t);
}
