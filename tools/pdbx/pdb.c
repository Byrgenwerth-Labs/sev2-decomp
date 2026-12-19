/* The PDB: the DBI stream (header, modules, section contributions, section map, file info, debug header and the
 * section headers), the module streams (symbols and C13 lines), the public and global symbol streams, the symbol
 * record stream, /names and the type stream. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pdbx.h"
#include "sev2/fs.h"

const char *const PROC_KIND_NAMES[] = {"gproc", "lproc", "thunk"};
const char *const DATA_KIND_NAMES[] = {"gdata", "ldata", "gthread", "lthread"};
const char *const LOC_KIND_NAMES[] = {"bprel", "regrel", "register", "block", "end",
                                      "label", "constant", "udt",      "ldata", "framecookie", "callsite"};

enum {
    S_COMPILE = 0x0001,
    S_END = 0x0006,
    S_FRAMEPROC = 0x1012,
    S_OBJNAME = 0x1101,
    S_THUNK32 = 0x1102,
    S_BLOCK32 = 0x1103,
    S_WITH32 = 0x1104,
    S_LABEL32 = 0x1105,
    S_REGISTER = 0x1106,
    S_CONSTANT = 0x1107,
    S_UDT = 0x1108,
    S_BPREL32 = 0x110B,
    S_LDATA32 = 0x110C,
    S_GDATA32 = 0x110D,
    S_PUB32 = 0x110E,
    S_LPROC32 = 0x110F,
    S_GPROC32 = 0x1110,
    S_REGREL32 = 0x1111,
    S_LTHREAD32 = 0x1112,
    S_GTHREAD32 = 0x1113,
    S_COMPILE2 = 0x1116,
    S_UNAMESPACE = 0x1124,
    S_PROCREF = 0x1125,
    S_DATAREF = 0x1126,
    S_LPROCREF = 0x1127,
    S_GMANPROC = 0x112A,
    S_LMANPROC = 0x112B,
    S_TRAMPOLINE = 0x112C,
    S_SEPCODE = 0x1132,
    S_SECTION = 0x1136,
    S_COFFGROUP = 0x1137,
    S_EXPORT = 0x1138,
    S_CALLSITEINFO = 0x1139,
    S_FRAMECOOKIE = 0x113A,
    S_COMPILE3 = 0x113C,
    S_ENVBLOCK = 0x113D,
    S_LPROC32_ID = 0x1146,
    S_GPROC32_ID = 0x1147,
    S_BUILDINFO = 0x114C,
    S_INLINESITE = 0x114D,
    S_INLINESITE_END = 0x114E,
    S_PROC_ID_END = 0x114F,
    S_INLINESITE2 = 0x115D,
};

#define DBI_SC_VER60 0xF12EBA2Du /* 0xEFFE0000 + 19970605 */
#define DBI_SC_VER2 0xF13151E4u  /* 0xEFFE0000 + 20140516 */
#define GSI_HASH_SIG 0xFFFFFFFFu
#define GSI_HASH_V70 0xF12F091Au /* 0xEFFE0000 + 19990810 */

/* Text from a buffer freed after parsing (the DBI and module streams), kept in the arena. */
static const char *keep(Pdb *p, const char *s) {
    const char *u = text_utf8(&p->arena, s);
    return u == s ? arena_strdup(&p->arena, s) : u;
}

static u16 le16(const u8 *p) { return (u16)(p[0] | p[1] << 8); }
static u32 le32(const u8 *p) { return (u32)p[0] | (u32)p[1] << 8 | (u32)p[2] << 16 | (u32)p[3] << 24; }

bool pdb_va(const Pdb *p, u16 seg, u32 off, u32 *va) {
    if (seg == 0 || seg > p->nsections) return false;
    *va = p->image_base + p->sections[seg - 1].rva + off;
    return true;
}

u64 pdb_sym_count(const Pdb *p, u16 type) {
    u64 *v = umap_get(&p->sym_counts, type);
    return v ? *v : 0;
}

static void count(U32Map *m, u32 key) {
    bool inserted;
    (*umap_put(m, key, &inserted))++;
}

static const char *sym_label(u16 type, char buf[16]) {
    const char *n = cv_sym_name(type);
    if (n) return n;
    snprintf(buf, 16, "symbol 0x%04X", type);
    return buf;
}

/* ---- the DBI stream --------------------------------------------------------------------------------------------- */

typedef struct {
    u32 modi, sc, secmap, fileinfo, tsmap, ec, dbghdr; /* sizes */
} DbiSizes;

static bool read_sections(Pdb *p, const u8 *dbg, u32 dbg_size) {
    /* the optional debug header: stream numbers; [5] the section headers, [4] OMAP from source */
    if (dbg_size < 12) return err_set("%s: DBI: no debug header, so no section headers", p->msf.path);
    u16 omap_from = le16(dbg + 8), sections = le16(dbg + 10);
    if (omap_from != 0xFFFF && msf_stream_size(&p->msf, omap_from))
        return err_set("%s: DBI: the image has an OMAP (stream %u): not supported", p->msf.path, omap_from);
    if (sections == 0xFFFF) return err_set("%s: DBI: no section header stream", p->msf.path);
    u8 *data;
    u32 size;
    if (!msf_read_stream(&p->msf, sections, &data, &size)) return false;
    if (size % 40) {
        free(data);
        return err_set("%s: stream %u (section headers): %u bytes is not a whole number of headers", p->msf.path,
                       sections, size);
    }
    p->nsections = size / 40;
    p->sections = xcalloc(p->nsections + 1, sizeof *p->sections);
    for (u32 i = 0; i < p->nsections; i++) {
        const u8 *h = data + 40 * i;
        memcpy(p->sections[i].name, h, 8);
        p->sections[i].name[8] = 0;
        p->sections[i].vsize = le32(h + 8);
        p->sections[i].rva = le32(h + 12);
        p->sections[i].characteristics = le32(h + 36);
    }
    free(data);
    return true;
}

static bool read_modules(Pdb *p, const u8 *d, u32 size) {
    Rd r = rd_make(d, size);
    while (r.pos < r.size) {
        u32 at = r.pos;
        PdbModule *m = vec_push_zero(&p->modules);
        m->index = (u32)p->modules.len - 1;
        rd_u32(&r);                       /* opened */
        rd_skip(&r, 28);                  /* the module's first section contribution */
        m->flags = rd_u16(&r);
        m->stream = rd_u16(&r);
        m->sym_bytes = rd_u32(&r);
        m->c11_bytes = rd_u32(&r);
        m->c13_bytes = rd_u32(&r);
        rd_u16(&r); /* source file count (the file info substream has the real one) */
        rd_u16(&r);
        rd_u32(&r);
        rd_u32(&r); /* source file name index */
        rd_u32(&r); /* PDB file path name index */
        const char *module = rd_str(&r), *object = rd_str(&r);
        if (r.bad)
            return err_set("%s: stream 3 (DBI): offset 0x%X: module %u record truncated", p->msf.path, 64 + at,
                           m->index);
        m->obj_path = keep(p, module);
        m->library = strcmp(module, object) == 0 ? "" : keep(p, object);
        m->object = path_basename(m->obj_path);
        r.pos = (r.pos + 3) & ~3u;
        if (r.pos > r.size) r.pos = r.size;
    }
    return true;
}

static bool read_contribs(Pdb *p, const u8 *d, u32 size, u32 base) {
    if (!size) return true;
    Rd r = rd_make(d, size);
    p->contrib_version = rd_u32(&r);
    u32 entry;
    if (p->contrib_version == DBI_SC_VER60) entry = 28;
    else if (p->contrib_version == DBI_SC_VER2) entry = 32;
    else
        return err_set("%s: stream 3 (DBI): offset 0x%X: section contribution version 0x%08X unknown", p->msf.path,
                       base, p->contrib_version);
    if ((size - 4) % entry)
        return err_set("%s: stream 3 (DBI): offset 0x%X: section contributions are not whole %u-byte entries",
                       p->msf.path, base, entry);
    while (r.pos < r.size) {
        PdbContrib *c = vec_push_zero(&p->contribs);
        c->section = rd_u16(&r);
        rd_u16(&r);
        c->offset = rd_u32(&r);
        c->size = rd_u32(&r);
        c->characteristics = rd_u32(&r);
        c->mod = rd_u16(&r);
        rd_u16(&r);
        c->data_crc = rd_u32(&r);
        c->reloc_crc = rd_u32(&r);
        if (entry == 32) {
            c->has_isect = true;
            c->isect_coff = rd_u32(&r);
        }
        if (!pdb_va(p, c->section, c->offset, &c->va)) c->va = 0;
    }
    return !r.bad;
}

static bool read_fileinfo(Pdb *p, const u8 *d, u32 size, u32 base) {
    if (!size) return true;
    Rd r = rd_make(d, size);
    u32 nmods = rd_u16(&r);
    rd_u16(&r);
    rd_skip(&r, 2 * nmods); /* the module start indices: they overflow u16, so the starts are summed instead */
    u32 *counts = xcalloc(nmods ? nmods : 1, sizeof *counts);
    u64 total = 0;
    for (u32 i = 0; i < nmods && !r.bad; i++) {
        u16 n = rd_u16(&r);
        counts[i] = n;
        total += n;
        if (i < p->modules.len) p->modules.data[i].nfiles = n;
    }
    bool ok = true;
    if (r.bad || total > (size - r.pos) / 4)
        ok = err_set("%s: stream 3 (DBI): offset 0x%X: file info truncated", p->msf.path, base);
    /* the name offsets, then the buffer of NUL-terminated names they point into */
    u32 buf_at = r.pos + (u32)total * 4;
    for (u32 i = 0, k = 0; ok && i < nmods; i++) {
        for (u32 j = 0; j < counts[i]; j++, k++) {
            u32 off = le32(d + r.pos + 4 * k);
            if (off >= size - buf_at || !memchr(d + buf_at + off, 0, size - buf_at - off)) {
                ok = err_set("%s: stream 3 (DBI): offset 0x%X: file name 0x%X of module %u is not in the file info",
                             p->msf.path, base + r.pos + 4 * k, off, i);
                break;
            }
            PdbFile *f = vec_push_zero(&p->files);
            f->mod = i;
            f->name = text_utf8(&p->arena, arena_strdup(&p->arena, (const char *)d + buf_at + off));
        }
    }
    free(counts);
    return ok;
}

/* ---- /names ----------------------------------------------------------------------------------------------------- */

static const char *names_at(Pdb *p, u32 off) {
    if (p->names_size < 12) return NULL;
    u32 buf = le32(p->names + 8);
    if (buf > p->names_size - 12 || off >= buf) return NULL;
    const u8 *s = p->names + 12 + off;
    if (!memchr(s, 0, buf - off)) return NULL;
    return text_utf8(&p->arena, (const char *)s);
}

/* ---- the global and public symbol streams ----------------------------------------------------------------------- */

/* The record offsets a GSI hash table lists (its HRFile entries store offset + 1). */
static bool gsi_offsets(Pdb *p, const u8 *d, u32 size, u32 stream, U32Vec *out) {
    Rd r = rd_make(d, size);
    u32 sig = rd_u32(&r), ver = rd_u32(&r), hr = rd_u32(&r);
    rd_u32(&r);
    if (r.bad || sig != GSI_HASH_SIG || ver != GSI_HASH_V70 || hr > size - 16 || hr % 8)
        return err_set("%s: stream %u: not a VC7 symbol hash table", p->msf.path, stream);
    for (u32 i = 0; i < hr / 8; i++) {
        u32 off = rd_u32(&r);
        rd_u32(&r);
        if (off) vec_push(out, off - 1);
    }
    return true;
}

/* The record at off of the symbol record stream: its type and body. */
static bool symrec_at(Pdb *p, u32 off, u16 *type, Rd *body) {
    if (off >= p->symrec_size || p->symrec_size - off < 4)
        return err_set("%s: stream %u (symbol records): offset 0x%X: past the end", p->msf.path, p->symrec_stream,
                       off);
    u16 len = le16(p->symrec + off);
    if (len < 2 || len > p->symrec_size - off - 2)
        return err_set("%s: stream %u (symbol records): offset 0x%X: record length %u runs past the end", p->msf.path,
                       p->symrec_stream, off, len);
    *type = le16(p->symrec + off + 2);
    *body = rd_make(p->symrec + off + 4, len - 2u);
    return true;
}

static bool read_publics(Pdb *p) {
    if (p->psi_stream == 0xFFFF) return true;
    u8 *d;
    u32 size;
    if (!msf_read_stream(&p->msf, p->psi_stream, &d, &size)) return false;
    bool ok = size >= 28;
    U32Vec offs = {0};
    if (ok) {
        u32 hash = le32(d);
        ok = hash <= size - 28 && gsi_offsets(p, d + 28, hash, p->psi_stream, &offs);
    } else {
        err_set("%s: stream %u (publics): header truncated", p->msf.path, p->psi_stream);
    }
    for (size_t i = 0; ok && i < offs.len; i++) {
        u16 type;
        Rd r;
        if (!(ok = symrec_at(p, offs.data[i], &type, &r))) break;
        if (type != S_PUB32) continue;
        PdbPublic *pub = vec_push_zero(&p->publics);
        pub->flags = rd_u32(&r);
        pub->off = rd_u32(&r);
        pub->seg = rd_u16(&r);
        pub->name = text_utf8(&p->arena, rd_str(&r));
        if (r.bad) ok = err_set("%s: stream %u (symbol records): offset 0x%X: S_PUB32 truncated", p->msf.path,
                                p->symrec_stream, offs.data[i]);
        if (!pdb_va(p, pub->seg, pub->off, &pub->va)) pub->va = 0;
    }
    vec_free(&offs);
    free(d);
    return ok;
}

static u8 data_kind(u16 type) {
    switch (type) {
    case S_GDATA32: return DATA_GDATA;
    case S_LDATA32: return DATA_LDATA;
    case S_GTHREAD32: return DATA_GTHREAD;
    default: return DATA_LTHREAD;
    }
}

static bool is_data(u16 type) {
    return type == S_GDATA32 || type == S_LDATA32 || type == S_GTHREAD32 || type == S_LTHREAD32;
}

static bool read_globals(Pdb *p) {
    if (p->gsi_stream == 0xFFFF) return true;
    u8 *d;
    u32 size;
    if (!msf_read_stream(&p->msf, p->gsi_stream, &d, &size)) return false;
    U32Vec offs = {0};
    bool ok = gsi_offsets(p, d, size, p->gsi_stream, &offs);
    /* the module streams' data symbols, by address and name */
    StrMap seen = {0};
    StrBuf key = {0};
    for (size_t i = 0; i < p->globals.len; i++) {
        sb_clear(&key);
        sb_printf(&key, "%u:%u %s", p->globals.data[i].seg, p->globals.data[i].off, p->globals.data[i].name);
        smap_set(&seen, sb_cstr(&key), 1);
    }
    for (size_t i = 0; ok && i < offs.len; i++) {
        u16 type;
        Rd r;
        if (!(ok = symrec_at(p, offs.data[i], &type, &r))) break;
        if (!is_data(type)) continue;
        PdbGlobal g = {0};
        g.kind = data_kind(type);
        g.type = rd_u32(&r);
        g.off = rd_u32(&r);
        g.seg = rd_u16(&r);
        g.name = text_utf8(&p->arena, rd_str(&r));
        g.mod = -1;
        if (r.bad) {
            ok = err_set("%s: stream %u (symbol records): offset 0x%X: data symbol truncated", p->msf.path,
                         p->symrec_stream, offs.data[i]);
            break;
        }
        sb_clear(&key);
        sb_printf(&key, "%u:%u %s", g.seg, g.off, g.name);
        if (smap_get(&seen, sb_cstr(&key))) continue;
        smap_set(&seen, sb_cstr(&key), 1);
        if (!pdb_va(p, g.seg, g.off, &g.va)) g.va = 0;
        vec_push(&p->globals, g);
    }
    sb_free(&key);
    smap_free(&seen);
    vec_free(&offs);
    free(d);
    return ok;
}

/* S_PUB32 records in a walk of the whole symbol record stream (the hash tables list the live ones). */
static void count_symrec_publics(Pdb *p) {
    for (u32 pos = 0; p->symrec_size - pos >= 4;) {
        u16 len = le16(p->symrec + pos);
        if (len < 2 || len > p->symrec_size - pos - 2) break;
        if (le16(p->symrec + pos + 2) == S_PUB32) p->symrec_pub32++;
        pos += 2u + len;
    }
}

/* ---- module streams --------------------------------------------------------------------------------------------- */

typedef struct {
    u16 type;
    i32 proc; /* the procedure this scope belongs to, or -1 */
    bool block;
} Scope;

typedef struct {
    Pdb *p;
    PdbModule *m;
    const char *what; /* "stream N (module M obj)" for messages */
    Scope stack[512];
    u32 depth;
    i32 proc;      /* innermost procedure, or -1 */
    u16 block_depth;
} Walk;

static bool opens_scope(u16 type) {
    switch (type) {
    case S_GPROC32:
    case S_LPROC32:
    case S_GPROC32_ID:
    case S_LPROC32_ID:
    case S_THUNK32:
    case S_BLOCK32:
    case S_WITH32:
    case S_SEPCODE:
    case S_INLINESITE:
    case S_INLINESITE2:
    case S_GMANPROC:
    case S_LMANPROC: return true;
    default: return false;
    }
}

static PdbLocal *add_local(Walk *w, u8 kind) {
    PdbLocal *l = vec_push_zero(&w->p->locals);
    l->proc = (u32)w->proc;
    l->kind = kind;
    l->depth = w->block_depth;
    l->name = "";
    return l;
}

static void env_block(Walk *w, Rd *r) {
    PdbModule *m = w->m;
    rd_u8(r);
    while (r->pos < r->size && !r->bad) {
        const char *key = rd_str(r);
        if (!*key) break;
        const char *value = keep(w->p, rd_str(r));
        if (strcmp(key, "cwd") == 0) m->cwd = value;
        else if (strcmp(key, "cl") == 0) m->compiler = value;
        else if (strcmp(key, "cmd") == 0) m->cmd = value;
        else if (strcmp(key, "src") == 0) m->source = value;
        else if (strcmp(key, "pdb") == 0) m->module_pdb = value;
    }
    m->has_env = true;
}

static void compile_record(Walk *w, u16 type, Rd *r) {
    PdbModule *m = w->m;
    if (m->has_compile) return;
    m->has_compile = true;
    if (type == S_COMPILE) {
        m->machine = rd_u8(r);
        u32 f = rd_u8(r);
        f |= (u32)rd_u8(r) << 8;
        f |= (u32)rd_u8(r) << 16;
        m->cflags = f;
        u8 n = rd_u8(r);
        if (rd_has(r, n)) m->compiler_string = arena_strndup(&w->p->arena, (const char *)r->p + r->pos, n);
        rd_skip(r, n);
        return;
    }
    m->cflags = rd_u32(r);
    m->machine = rd_u16(r);
    u16 v[8];
    int nv = type == S_COMPILE3 ? 8 : 6;
    for (int i = 0; i < nv; i++) v[i] = rd_u16(r);
    if (type == S_COMPILE3) {
        snprintf(m->fe_ver, sizeof m->fe_ver, "%u.%u.%u.%u", v[0], v[1], v[2], v[3]);
        snprintf(m->be_ver, sizeof m->be_ver, "%u.%u.%u.%u", v[4], v[5], v[6], v[7]);
    } else {
        snprintf(m->fe_ver, sizeof m->fe_ver, "%u.%u.%u", v[0], v[1], v[2]);
        snprintf(m->be_ver, sizeof m->be_ver, "%u.%u.%u", v[3], v[4], v[5]);
    }
    m->compiler_string = keep(w->p, rd_str(r));
}

static void data_symbol(Walk *w, u16 type, Rd *r) {
    Pdb *p = w->p;
    PdbGlobal g = {0};
    g.kind = data_kind(type);
    g.type = rd_u32(r);
    g.off = rd_u32(r);
    g.seg = rd_u16(r);
    g.name = keep(p, rd_str(r));
    g.mod = (i32)w->m->index;
    if (!pdb_va(p, g.seg, g.off, &g.va)) g.va = 0;
    if (w->proc >= 0) {
        g.func_va = p->procs.data[w->proc].va;
        PdbLocal *l = add_local(w, LOC_LDATA);
        l->type = g.type;
        l->name = g.name;
        l->va = g.va;
        l->offset = (i32)(g.va - g.func_va);
    }
    if (!r->bad) vec_push(&p->globals, g);
}

static void proc_record(Walk *w, u16 type, Rd *r) {
    Pdb *p = w->p;
    PdbProc *pr = vec_push_zero(&p->procs);
    if (type == S_THUNK32) {
        rd_u32(r), rd_u32(r), rd_u32(r);
        pr->kind = PROC_THUNK;
        pr->off = rd_u32(r);
        pr->seg = rd_u16(r);
        pr->size = rd_u16(r);
        pr->thunk_ord = rd_u8(r);
    } else {
        rd_u32(r), rd_u32(r), rd_u32(r);
        pr->kind = type == S_GPROC32 || type == S_GPROC32_ID ? PROC_GPROC : PROC_LPROC;
        pr->size = rd_u32(r);
        pr->dbg_start = rd_u32(r);
        pr->dbg_end = rd_u32(r);
        pr->type = rd_u32(r);
        pr->off = rd_u32(r);
        pr->seg = rd_u16(r);
        pr->flags = rd_u8(r);
    }
    pr->name = keep(p, rd_str(r));
    if (type == S_THUNK32 && (pr->thunk_ord == 1 || pr->thunk_ord == 2)) pr->thunk_delta = rd_u16(r);
    pr->mod = w->m->index;
    if (!pdb_va(p, pr->seg, pr->off, &pr->va)) pr->va = 0;
    pr->first_local = (u32)p->locals.len;
    w->m->nprocs += pr->kind != PROC_THUNK;
}

static bool walk_symbols(Walk *w, const u8 *s, u32 size) {
    Pdb *p = w->p;
    char label[16];
    if (size < 4) return err_set("%s: symbols truncated", w->what);
    u32 sig = le32(s);
    if (sig != 4) return err_set("%s: offset 0x0: symbol signature %u is not C13 (4)", w->what, sig);
    for (u32 pos = 4; pos < size;) {
        if (size - pos < 4) return err_set("%s: offset 0x%X: record header truncated", w->what, pos);
        u16 len = le16(s + pos), type = le16(s + pos + 2);
        if (len < 2 || len > size - pos - 2)
            return err_set("%s: offset 0x%X: %s: length %u runs past the symbols (%u bytes)", w->what, pos,
                           sym_label(type, label), len, size);
        Rd r = rd_make(s + pos + 4, len - 2u);
        count(&p->sym_counts, type);
        bool in_proc = w->proc >= 0;
        PdbProc *cur = in_proc ? &p->procs.data[w->proc] : NULL;
        switch (type) {
        case S_GPROC32:
        case S_LPROC32:
        case S_GPROC32_ID:
        case S_LPROC32_ID:
        case S_THUNK32:
            proc_record(w, type, &r);
            w->proc = (i32)p->procs.len - 1;
            w->block_depth = 0;
            break;
        case S_BLOCK32: {
            if (!in_proc) {
                count(&p->unread_at_module, type);
                break;
            }
            rd_u32(&r), rd_u32(&r);
            u32 length = rd_u32(&r), off = rd_u32(&r);
            u16 seg = rd_u16(&r);
            const char *name = rd_str(&r);
            PdbLocal *l = add_local(w, LOC_BLOCK);
            l->length = length;
            l->name = keep(p, name);
            if (pdb_va(p, seg, off, &l->va)) l->offset = (i32)(l->va - cur->va);
            break;
        }
        case S_END:
        case S_PROC_ID_END:
        case S_INLINESITE_END: {
            if (!w->depth) return err_set("%s: offset 0x%X: %s without an open scope", w->what, pos,
                                          sym_label(type, label));
            Scope sc = w->stack[--w->depth];
            if (sc.block && w->proc >= 0) {
                w->block_depth--;
                add_local(w, LOC_END);
            } else if (sc.proc >= 0 && (w->depth == 0 || w->stack[w->depth - 1].proc != sc.proc)) {
                PdbProc *done = &p->procs.data[sc.proc];
                done->nlocals = (u32)p->locals.len - done->first_local;
                w->proc = w->depth ? w->stack[w->depth - 1].proc : -1;
                w->block_depth = 0;
            }
            break;
        }
        case S_FRAMEPROC:
            if (in_proc && !cur->has_frame) {
                cur->frame_size = rd_u32(&r);
                rd_u32(&r), rd_u32(&r), rd_u32(&r), rd_u32(&r), rd_u16(&r);
                cur->frame_flags = rd_u32(&r);
                cur->has_frame = true;
            } else {
                count(in_proc ? &p->unread_in_proc : &p->unread_at_module, type);
            }
            break;
        case S_BPREL32:
        case S_REGREL32:
        case S_REGISTER: {
            if (!in_proc) {
                count(&p->unread_at_module, type);
                break;
            }
            PdbLocal *l = add_local(w, type == S_BPREL32 ? LOC_BPREL : type == S_REGREL32 ? LOC_REGREL : LOC_REGISTER);
            if (type == S_BPREL32) {
                l->offset = (i32)rd_u32(&r);
                l->type = rd_u32(&r);
            } else if (type == S_REGREL32) {
                l->offset = (i32)rd_u32(&r);
                l->type = rd_u32(&r);
                l->reg = rd_u16(&r);
            } else {
                l->type = rd_u32(&r);
                l->reg = rd_u16(&r);
            }
            l->name = keep(p, rd_str(&r));
            break;
        }
        case S_LABEL32: {
            if (!in_proc) {
                count(&p->unread_at_module, type);
                break;
            }
            u32 off = rd_u32(&r);
            u16 seg = rd_u16(&r);
            rd_u8(&r);
            PdbLocal *l = add_local(w, LOC_LABEL);
            l->name = keep(p, rd_str(&r));
            if (pdb_va(p, seg, off, &l->va)) l->offset = (i32)(l->va - cur->va);
            break;
        }
        case S_CONSTANT:
        case S_UDT: {
            if (!in_proc) break; /* module scope: the type stream has them */
            PdbLocal *l = add_local(w, type == S_CONSTANT ? LOC_CONSTANT : LOC_UDT);
            l->type = rd_u32(&r);
            if (type == S_CONSTANT) rd_num(&r, &l->value);
            l->name = keep(p, rd_str(&r));
            break;
        }
        case S_GDATA32:
        case S_LDATA32:
        case S_GTHREAD32:
        case S_LTHREAD32: data_symbol(w, type, &r); break;
        case S_OBJNAME: break;
        case S_COMPILE:
        case S_COMPILE2:
        case S_COMPILE3: compile_record(w, type, &r); break;
        case S_ENVBLOCK: env_block(w, &r); break;
        case S_TRAMPOLINE: {
            PdbThunk *t = vec_push_zero(&p->thunks);
            t->kind = (u8)rd_u16(&r);
            t->size = rd_u16(&r);
            u32 off = rd_u32(&r), target = rd_u32(&r);
            u16 seg = rd_u16(&r), target_seg = rd_u16(&r);
            if (!pdb_va(p, seg, off, &t->va)) t->va = 0;
            if (!pdb_va(p, target_seg, target, &t->target_va)) t->target_va = 0;
            break;
        }
        case S_FRAMECOOKIE: {
            if (!in_proc) {
                count(&p->unread_at_module, type);
                break;
            }
            PdbLocal *l = add_local(w, LOC_FRAMECOOKIE);
            l->offset = (i32)rd_u32(&r);
            l->reg = rd_u16(&r);
            l->cookie = rd_u8(&r);
            break;
        }
        case S_CALLSITEINFO: {
            if (!in_proc) {
                count(&p->unread_at_module, type);
                break;
            }
            u32 off = rd_u32(&r);
            u16 seg = rd_u16(&r);
            rd_u16(&r);
            PdbLocal *l = add_local(w, LOC_CALLSITE);
            l->type = rd_u32(&r);
            if (pdb_va(p, seg, off, &l->va)) l->offset = (i32)(l->va - cur->va);
            break;
        }
        case S_UNAMESPACE:
        case S_SECTION:
        case S_COFFGROUP:
        case S_EXPORT:
        case S_BUILDINFO:
            if (in_proc) count(&p->unread_in_proc, type);
            break;
        default:
            if (opens_scope(type)) break; /* pushed below */
            count(in_proc ? &p->unread_in_proc : &p->unread_at_module, type);
            break;
        }
        if (r.bad) return err_set("%s: offset 0x%X: %s truncated", w->what, pos, sym_label(type, label));
        if (opens_scope(type)) {
            if (w->depth == COUNTOF(w->stack))
                return err_set("%s: offset 0x%X: scopes nested deeper than %zu", w->what, pos, COUNTOF(w->stack));
            Scope *sc = &w->stack[w->depth++];
            sc->type = type;
            sc->proc = w->proc;
            sc->block = type == S_BLOCK32 && in_proc;
            if (sc->block) w->block_depth++;
        }
        pos += 2u + len;
    }
    if (w->depth) return err_set("%s: %u scopes left open at the end of the symbols", w->what, w->depth);
    return true;
}

/* DEBUG_S_FILECHKSMS gives each line block's file: the /names offset of its name. */
static bool walk_lines(Walk *w, const u8 *c13, u32 size, u32 base) {
    Pdb *p = w->p;
    const u8 *chk = NULL;
    u32 chk_size = 0;
    for (u32 pass = 0; pass < 2; pass++) {
        for (u32 pos = 0; pos < size;) {
            if (size - pos < 8) return err_set("%s: offset 0x%X: C13 subsection header truncated", w->what, base + pos);
            u32 type = le32(c13 + pos), len = le32(c13 + pos + 4);
            if (len > size - pos - 8)
                return err_set("%s: offset 0x%X: C13 subsection 0x%X of %u bytes runs past the end", w->what,
                               base + pos, type, len);
            const u8 *sub = c13 + pos + 8;
            u32 sub_at = base + pos + 8;
            pos += 8 + ((len + 3) & ~3u);
            if (pos > size) pos = size;
            if (type & 0x80000000u) continue; /* DEBUG_S_IGNORE */
            if (pass == 0) {
                if (type == 0xF4) {
                    chk = sub, chk_size = len;
                    /* entries: name offset, checksum size and kind, checksum, padded to 4 */
                    for (u32 q = 0; chk_size >= 6 && q <= chk_size - 6;) {
                        const char *name = names_at(p, le32(chk + q));
                        if (name) smap_set(&p->chk_files, name, 1);
                        if (chk[q + 4] > chk_size - q - 6)
                            return err_set("%s: offset 0x%X: DEBUG_S_FILECHKSMS entry truncated", w->what,
                                           sub_at + q);
                        if (name) {
                            PdbChk *k = vec_push_zero(&p->chks);
                            k->mod = (u32)w->m->index;
                            k->name = name;
                            k->kind = chk[q + 5];
                            k->size = chk[q + 4];
                            u8 *sum = arena_alloc(&p->arena, k->size ? k->size : 1);
                            memcpy(sum, chk + q + 6, k->size);
                            k->sum = sum;
                        }
                        q = (q + 6 + chk[q + 4] + 3) & ~3u;
                    }
                }
                continue;
            }
            if (type != 0xF2) continue;
            Rd r = rd_make(sub, len);
            u32 off_con = rd_u32(&r);
            u16 seg_con = rd_u16(&r), flags = rd_u16(&r);
            rd_u32(&r);
            u32 start;
            if (r.bad) return err_set("%s: offset 0x%X: DEBUG_S_LINES header truncated", w->what, sub_at);
            if (!pdb_va(p, seg_con, off_con, &start))
                return err_set("%s: offset 0x%X: DEBUG_S_LINES in section %u, which the image lacks", w->what, sub_at,
                               seg_con);
            while (r.pos < r.size) {
                u32 block_at = r.pos;
                u32 file_id = rd_u32(&r), n = rd_u32(&r), cb = rd_u32(&r);
                u32 need = 12 + n * 8 + (flags & 1 ? n * 4 : 0);
                if (r.bad || n > (r.size - block_at) / 8 || cb < need || cb > r.size - block_at)
                    return err_set("%s: offset 0x%X: DEBUG_S_LINES block malformed", w->what, sub_at + block_at);
                const char *file = NULL;
                if (chk && chk_size >= 6 && file_id <= chk_size - 6) file = names_at(p, le32(chk + file_id));
                if (!file)
                    return err_set("%s: offset 0x%X: line block file 0x%X is not in DEBUG_S_FILECHKSMS", w->what,
                                   sub_at + block_at, file_id);
                for (u32 i = 0; i < n; i++) {
                    u32 off = rd_u32(&r), bits = rd_u32(&r);
                    PdbLine *l = vec_push_zero(&p->lines);
                    l->va = start + off;
                    l->line = bits & 0xFFFFFF;
                    l->stmt = (u8)(bits >> 31);
                    l->mod = (u16)w->m->index;
                    l->file = file;
                    l->order = (u32)p->lines.len - 1;
                }
                r.pos = block_at + cb;
            }
        }
    }
    return true;
}

static bool read_module_streams(Pdb *p) {
    for (size_t i = 0; i < p->modules.len; i++) {
        PdbModule *m = &p->modules.data[i];
        if (m->stream == 0xFFFF) continue;
        u8 *s;
        u32 size;
        if (!msf_read_stream(&p->msf, m->stream, &s, &size)) return false;
        char *what = xprintf("%s: stream %u (module %zu %s)", p->msf.path, m->stream, i, m->object);
        bool ok = true;
        if ((u64)m->sym_bytes + m->c11_bytes + m->c13_bytes > size)
            ok = err_set("%s: symbols, C11 and C13 lines (%u + %u + %u bytes) exceed the stream (%u bytes)", what,
                         m->sym_bytes, m->c11_bytes, m->c13_bytes, size);
        Walk w;
        memset(&w, 0, sizeof w);
        w.p = p;
        w.m = m;
        w.what = what;
        w.proc = -1;
        if (ok && m->sym_bytes) ok = walk_symbols(&w, s, m->sym_bytes);
        if (ok && m->c13_bytes)
            ok = walk_lines(&w, s + m->sym_bytes + m->c11_bytes, m->c13_bytes, m->sym_bytes + m->c11_bytes);
        free(what);
        free(s);
        if (!ok) return false;
    }
    return true;
}

/* ---- loading ---------------------------------------------------------------------------------------------------- */

static int cmp_proc(const void *a, const void *b) {
    const PdbProc *x = a, *y = b;
    if (x->va != y->va) return x->va < y->va ? -1 : 1;
    if (x->kind != y->kind) return x->kind < y->kind ? -1 : 1;
    return x->mod < y->mod ? -1 : x->mod > y->mod;
}

static int cmp_line(const void *a, const void *b) {
    const PdbLine *x = a, *y = b;
    if (x->va != y->va) return x->va < y->va ? -1 : 1;
    return x->order < y->order ? -1 : x->order > y->order;
}

bool pdb_load(Pdb *p, const char *path, u32 image_base) {
    memset(p, 0, sizeof *p);
    p->image_base = image_base;
    if (!msf_open(&p->msf, path)) return false;
    if (!pdb_info_read(&p->msf, &p->info)) return false;
    u8 *dbi;
    u32 dbi_size;
    if (!msf_read_stream(&p->msf, 3, &dbi, &dbi_size)) return false;
    bool ok = false;
    do {
        if (dbi_size < 64 || le32(dbi) != 0xFFFFFFFFu) {
            err_set("%s: stream 3 (DBI): offset 0x0: not a VC7 DBI header", path);
            break;
        }
        p->dbi_age = le32(dbi + 8);
        p->gsi_stream = le16(dbi + 12);
        p->psi_stream = le16(dbi + 16);
        p->symrec_stream = le16(dbi + 20);
        DbiSizes z;
        z.modi = le32(dbi + 24);
        z.sc = le32(dbi + 28);
        z.secmap = le32(dbi + 32);
        z.fileinfo = le32(dbi + 36);
        z.tsmap = le32(dbi + 40);
        z.dbghdr = le32(dbi + 48);
        z.ec = le32(dbi + 52);
        p->dbi_machine = le16(dbi + 58);
        u64 total = 64ull + z.modi + z.sc + z.secmap + z.fileinfo + z.tsmap + z.ec + z.dbghdr;
        if (total > dbi_size) {
            err_set("%s: stream 3 (DBI): the substreams (%llu bytes) exceed the stream (%u bytes)", path,
                    (unsigned long long)total, dbi_size);
            break;
        }
        u32 at_modi = 64, at_sc = at_modi + z.modi, at_secmap = at_sc + z.sc, at_file = at_secmap + z.secmap;
        u32 at_ts = at_file + z.fileinfo, at_ec = at_ts + z.tsmap, at_dbg = at_ec + z.ec;
        if (!read_sections(p, dbi + at_dbg, z.dbghdr)) break;
        if (!read_modules(p, dbi + at_modi, z.modi)) break;
        if (!read_contribs(p, dbi + at_sc, z.sc, at_sc)) break;
        if (z.secmap >= 4) p->nsecmap = le16(dbi + at_secmap);
        if (!read_fileinfo(p, dbi + at_file, z.fileinfo, at_file)) break;
        ok = true;
    } while (0);
    free(dbi);
    if (!ok) return false;

    u8 *tpi;
    u32 tpi_size;
    if (!msf_read_stream(&p->msf, 2, &tpi, &tpi_size)) return false;
    char *what = xprintf("%s: stream 2 (TPI)", path);
    ok = tpi_load(&p->tpi, tpi, tpi_size, what);
    free(what);
    if (!ok) return false;

    u32 names = pdb_named_stream(&p->info, "/names");
    if (names != MSF_NIL_STREAM && !msf_read_stream(&p->msf, names, &p->names, &p->names_size)) return false;
    if (p->names && (p->names_size < 12 || le32(p->names) != 0xEFFEEFFEu))
        return err_set("%s: stream %u (/names): not a string table", path, names);
    if (p->symrec_stream != 0xFFFF && !msf_read_stream(&p->msf, p->symrec_stream, &p->symrec, &p->symrec_size))
        return false;
    count_symrec_publics(p);
    if (!read_module_streams(p)) return false;
    if (!read_publics(p) || !read_globals(p)) return false;
    qsort(p->procs.data, p->procs.len, sizeof *p->procs.data, cmp_proc);
    qsort(p->lines.data, p->lines.len, sizeof *p->lines.data, cmp_line);
    return true;
}

void pdb_free(Pdb *p) {
    msf_close(&p->msf);
    pdb_info_free(&p->info);
    arena_free(&p->arena);
    free(p->sections);
    vec_free(&p->modules);
    vec_free(&p->contribs);
    vec_free(&p->publics);
    vec_free(&p->globals);
    vec_free(&p->procs);
    vec_free(&p->locals);
    vec_free(&p->lines);
    vec_free(&p->thunks);
    vec_free(&p->files);
    vec_free(&p->chks);
    tpi_free(&p->tpi);
    free(p->names);
    free(p->symrec);
    umap_free(&p->sym_counts);
    umap_free(&p->unread_in_proc);
    umap_free(&p->unread_at_module);
    smap_free(&p->chk_files);
    memset(p, 0, sizeof *p);
}
