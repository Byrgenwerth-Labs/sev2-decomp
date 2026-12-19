/* The type stream (TPI): records by type index, forward references resolved to complete definitions, C++ type
 * names and declarations, sizes, field lists. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pdbx.h"

enum {
    LF_VTSHAPE = 0x000A,
    LF_MODIFIER = 0x1001,
    LF_POINTER = 0x1002,
    LF_PROCEDURE = 0x1008,
    LF_MFUNCTION = 0x1009,
    LF_ARGLIST = 0x1201,
    LF_FIELDLIST = 0x1203,
    LF_BITFIELD = 0x1205,
    LF_METHODLIST = 0x1206,
    LF_BCLASS = 0x1400,
    LF_VBCLASS = 0x1401,
    LF_IVBCLASS = 0x1402,
    LF_INDEX = 0x1404,
    LF_VFUNCTAB = 0x1409,
    LF_FRIENDCLS = 0x140A,
    LF_VFUNCOFF = 0x140C,
    LF_ENUMERATE = 0x1502,
    LF_ARRAY = 0x1503,
    LF_CLASS = 0x1504,
    LF_STRUCTURE = 0x1505,
    LF_UNION = 0x1506,
    LF_ENUM = 0x1507,
    LF_FRIENDFCN = 0x150C,
    LF_MEMBER = 0x150D,
    LF_STMEMBER = 0x150E,
    LF_METHOD = 0x150F,
    LF_NESTTYPE = 0x1510,
    LF_ONEMETHOD = 0x1511,
    LF_NESTTYPEEX = 0x1512,
    LF_MEMBERMODIFY = 0x1513,
    LF_INTERFACE = 0x1519,
};

#define PROP_FWDREF 0x80
#define PROP_UNIQUE 0x200

static bool is_udt_leaf(u16 leaf) {
    return leaf == LF_CLASS || leaf == LF_STRUCTURE || leaf == LF_UNION || leaf == LF_ENUM || leaf == LF_INTERFACE;
}

/* ---- loading ---------------------------------------------------------------------------------------------------- */

const TpiRec *tpi_rec(const Tpi *t, u32 ti) {
    if (ti < t->ti_min || ti >= t->ti_max) return NULL;
    return &t->recs[ti - t->ti_min];
}

Rd tpi_body(const Tpi *t, const TpiRec *rec) { return rd_make(t->data + rec->off, rec->len); }

bool tpi_udt(const Tpi *t, u32 ti, TpiUdt *out) {
    memset(out, 0, sizeof *out);
    const TpiRec *rec = tpi_rec(t, ti);
    if (!rec || !is_udt_leaf(rec->leaf)) return false;
    Rd r = tpi_body(t, rec);
    out->leaf = rec->leaf;
    out->count = rd_u16(&r);
    out->prop = rd_u16(&r);
    if (rec->leaf == LF_ENUM) {
        out->utype = rd_u32(&r);
        out->fields = rd_u32(&r);
    } else {
        out->fields = rd_u32(&r);
        if (rec->leaf != LF_UNION) {
            out->derived = rd_u32(&r);
            out->vshape = rd_u32(&r);
        }
        CvNum n;
        rd_num(&r, &n);
        out->size = cvnum_u64(&n);
    }
    out->name = rd_str(&r);
    out->unique = out->prop & PROP_UNIQUE ? rd_str(&r) : "";
    return !r.bad;
}

bool tpi_load(Tpi *t, u8 *data, u32 size, const char *what) {
    memset(t, 0, sizeof *t);
    t->data = data;
    t->size = size;
    Rd r = rd_make(data, size);
    rd_u32(&r); /* version */
    u32 header = rd_u32(&r), ti_min = rd_u32(&r), ti_max = rd_u32(&r), records = rd_u32(&r);
    if (r.bad || header < 20 || header > size || records > size - header || ti_min < 0x1000 || ti_max < ti_min ||
        ti_max - ti_min > records / 4)
        return err_set("%s: offset 0x0: malformed TPI header (%u bytes)", what, size);
    t->ti_min = ti_min;
    t->ti_max = ti_max;
    t->nrecs = ti_max - ti_min;
    t->recs = xcalloc(t->nrecs + 1, sizeof *t->recs);
    t->names = xcalloc(t->nrecs + 1, sizeof *t->names);
    t->complete = xcalloc(t->nrecs + 1, sizeof *t->complete);
    t->busy = xcalloc(t->nrecs + 1, 1);
    u32 pos = header, end = header + records;
    for (u32 i = 0; i < t->nrecs; i++) {
        if (end - pos < 4) return err_set("%s: offset 0x%X: type 0x%X: record truncated", what, pos, ti_min + i);
        u16 len = (u16)(data[pos] | data[pos + 1] << 8);
        if (len < 2 || len > end - pos - 2)
            return err_set("%s: offset 0x%X: type 0x%X: record length %u runs past the records", what, pos,
                           ti_min + i, len);
        t->recs[i].leaf = (u16)(data[pos + 2] | data[pos + 3] << 8);
        t->recs[i].off = pos + 4;
        t->recs[i].len = (u16)(len - 2);
        pos += 2u + len;
    }
    /* forward references: by unique name, else by name */
    StrMap by_unique = {0}, by_name = {0};
    for (u32 i = 0; i < t->nrecs; i++) {
        TpiUdt u;
        if (!is_udt_leaf(t->recs[i].leaf)) continue;
        if (!tpi_udt(t, ti_min + i, &u))
            return err_set("%s: offset 0x%X: type 0x%X: malformed %s", what, t->recs[i].off - 4, ti_min + i,
                           cv_leaf_name(t->recs[i].leaf));
        if (u.prop & PROP_FWDREF) continue;
        bool inserted;
        if (*u.unique) {
            u64 *v = smap_put(&by_unique, u.unique, &inserted);
            if (inserted) *v = ti_min + i;
        }
        u64 *v = smap_put(&by_name, u.name, &inserted);
        if (inserted) *v = ti_min + i;
    }
    for (u32 i = 0; i < t->nrecs; i++) {
        TpiUdt u;
        if (!is_udt_leaf(t->recs[i].leaf) || !tpi_udt(t, ti_min + i, &u) || !(u.prop & PROP_FWDREF)) continue;
        u64 *v = *u.unique ? smap_get(&by_unique, u.unique) : NULL;
        if (!v) v = smap_get(&by_name, u.name);
        if (v && tpi_rec(t, (u32)*v)->leaf == t->recs[i].leaf) t->complete[i] = (u32)*v;
    }
    smap_free(&by_unique);
    smap_free(&by_name);
    return true;
}

void tpi_free(Tpi *t) {
    free(t->data);
    free(t->recs);
    free(t->names);
    free(t->prims);
    free(t->complete);
    free(t->busy);
    arena_free(&t->arena);
    memset(t, 0, sizeof *t);
}

bool tpi_is_fwdref(const Tpi *t, u32 ti) {
    TpiUdt u;
    return tpi_udt(t, ti, &u) && (u.prop & PROP_FWDREF);
}

u32 tpi_complete(const Tpi *t, u32 ti) {
    const TpiRec *rec = tpi_rec(t, ti);
    if (!rec) return ti;
    u32 c = t->complete[ti - t->ti_min];
    return c ? c : ti;
}

bool tpi_proc(const Tpi *t, u32 ti, TpiProc *out) {
    memset(out, 0, sizeof *out);
    const TpiRec *rec = tpi_rec(t, ti);
    if (!rec || (rec->leaf != LF_PROCEDURE && rec->leaf != LF_MFUNCTION)) return false;
    Rd r = tpi_body(t, rec);
    out->ret = rd_u32(&r);
    if (rec->leaf == LF_MFUNCTION) {
        out->member = true;
        out->cls = rd_u32(&r);
        out->this_ti = rd_u32(&r);
    }
    out->cc = rd_u8(&r);
    out->attr = rd_u8(&r);
    out->nparams = rd_u16(&r);
    out->args = rd_u32(&r);
    if (out->member) out->this_adjust = (i32)rd_u32(&r);
    return !r.bad;
}

bool tpi_args(const Tpi *t, u32 arglist, U32Vec *out) {
    out->len = 0;
    const TpiRec *rec = tpi_rec(t, arglist);
    if (!rec || rec->leaf != LF_ARGLIST) return false;
    Rd r = tpi_body(t, rec);
    u32 n = rd_u32(&r);
    if (r.bad || n > (u32)rec->len / 4) return false;
    for (u32 i = 0; i < n; i++) vec_push(out, rd_u32(&r));
    return !r.bad;
}

u32 tpi_strip_modifiers(const Tpi *t, u32 ti, u16 *cv) {
    if (cv) *cv = 0;
    for (int guard = 0; guard < 16; guard++) {
        const TpiRec *rec = tpi_rec(t, ti);
        if (!rec || rec->leaf != LF_MODIFIER) return ti;
        Rd r = tpi_body(t, rec);
        u32 under = rd_u32(&r);
        u16 bits = rd_u16(&r);
        if (r.bad) return ti;
        if (cv) *cv |= bits;
        ti = under;
    }
    return ti;
}

bool tpi_this_const(const Tpi *t, const TpiProc *p) {
    if (!p->member || !p->this_ti) return false;
    const TpiRec *rec = tpi_rec(t, p->this_ti);
    if (!rec || rec->leaf != LF_POINTER) return false;
    Rd r = tpi_body(t, rec);
    u32 pointee = rd_u32(&r);
    u16 cv;
    tpi_strip_modifiers(t, pointee, &cv);
    return !r.bad && (cv & 1);
}

/* ---- primitives ------------------------------------------------------------------------------------------------- */

static const char *prim_name(u32 base) {
    switch (base) {
    case 0x00: return "<notype>";
    case 0x01: return "<abs>";
    case 0x02: return "<segment>";
    case 0x03: return "void";
    case 0x04: return "CURRENCY";
    case 0x05: return "<nbasicstr>";
    case 0x06: return "<fbasicstr>";
    case 0x07: return "<nottrans>";
    case 0x08: return "HRESULT";
    case 0x10: return "signed char";
    case 0x11: return "short";
    case 0x12: return "long";
    case 0x13: return "__int64";
    case 0x14: return "__int128";
    case 0x20: return "unsigned char";
    case 0x21: return "unsigned short";
    case 0x22: return "unsigned long";
    case 0x23: return "unsigned __int64";
    case 0x24: return "unsigned __int128";
    case 0x30: return "bool";
    case 0x31: return "__bool16";
    case 0x32: return "__bool32";
    case 0x33: return "__bool64";
    case 0x40: return "float";
    case 0x41: return "double";
    case 0x42: return "long double";
    case 0x43: return "__float128";
    case 0x44: return "__float48";
    case 0x46: return "__float16";
    case 0x50: return "_Complex float";
    case 0x51: return "_Complex double";
    case 0x52: return "_Complex long double";
    case 0x60: return "<bit>";
    case 0x61: return "<paschar>";
    case 0x62: return "<bool32ff>";
    case 0x68: return "__int8";
    case 0x69: return "unsigned __int8";
    case 0x70: return "char";
    case 0x71: return "wchar_t";
    case 0x72: return "__int16";
    case 0x73: return "unsigned __int16";
    case 0x74: return "int";
    case 0x75: return "unsigned int";
    case 0x76: return "__int64";
    case 0x77: return "unsigned __int64";
    case 0x78: return "__int128";
    case 0x79: return "unsigned __int128";
    case 0x7A: return "char16_t";
    case 0x7B: return "char32_t";
    case 0x7C: return "char8_t";
    default: return NULL;
    }
}

static u64 prim_size(u32 ti) {
    u32 mode = ti >> 8 & 7, base = ti & 0xFF;
    switch (mode) {
    case 0: break;
    case 1: return 2;
    case 6: return 8;
    case 7: return 16;
    default: return 4;
    }
    switch (base) {
    case 0x08: case 0x12: case 0x22: case 0x32: case 0x40: case 0x74: case 0x75: case 0x7B: return 4;
    case 0x10: case 0x20: case 0x30: case 0x68: case 0x69: case 0x70: case 0x7C: return 1;
    case 0x11: case 0x21: case 0x31: case 0x71: case 0x72: case 0x73: case 0x7A: case 0x46: return 2;
    case 0x13: case 0x23: case 0x33: case 0x41: case 0x76: case 0x77: case 0x04: case 0x50: return 8;
    case 0x14: case 0x24: case 0x43: case 0x78: case 0x79: case 0x51: return 16;
    case 0x42: return 10;
    case 0x44: return 6;
    case 0x52: return 20;
    default: return 0;
    }
}

u64 tpi_size(Tpi *t, u32 ti) {
    for (int guard = 0; guard < 32; guard++) {
        if (ti < 0x1000) return prim_size(ti);
        const TpiRec *rec = tpi_rec(t, ti);
        if (!rec) return 0;
        Rd r = tpi_body(t, rec);
        switch (rec->leaf) {
        case LF_MODIFIER: ti = rd_u32(&r); break;
        case LF_BITFIELD: ti = rd_u32(&r); break;
        case LF_POINTER: {
            rd_u32(&r);
            u32 attr = rd_u32(&r);
            u32 n = attr >> 13 & 0x3F;
            return n ? n : 4;
        }
        case LF_ARRAY: {
            rd_u32(&r);
            rd_u32(&r);
            CvNum n;
            return rd_num(&r, &n) ? cvnum_u64(&n) : 0;
        }
        case LF_CLASS:
        case LF_STRUCTURE:
        case LF_UNION:
        case LF_INTERFACE:
        case LF_ENUM: {
            TpiUdt u;
            if (!tpi_udt(t, tpi_complete(t, ti), &u)) return 0;
            if (u.leaf != LF_ENUM) return u.size;
            ti = u.utype;
            break;
        }
        default: return 0;
        }
        if (r.bad) return 0;
    }
    return 0;
}

/* ---- declarations ----------------------------------------------------------------------------------------------
 * A declaration is built inside out, as C's declarator grammar reads: decl(T, D) writes the type specifier of T
 * and the declarator D, where D grows around the name ("*p", "(*p)[4]", "__cdecl f(int)"). */

static void decl_rec(Tpi *t, u32 ti, const char *inner, bool cc_done, StrBuf *out, int depth);

static void put_spec(StrBuf *out, const char *spec, const char *inner) {
    sb_puts(out, spec);
    if (*inner) {
        sb_putc(out, ' ');
        sb_puts(out, inner);
    }
}

static const char *cv_words(u16 bits) {
    switch (bits & 7) {
    case 1: return "const";
    case 2: return "volatile";
    case 3: return "const volatile";
    case 4: return "__unaligned";
    case 5: return "const __unaligned";
    case 6: return "volatile __unaligned";
    case 7: return "const volatile __unaligned";
    default: return "";
    }
}

static bool is_pointer_type(const Tpi *t, u32 ti) {
    if (ti < 0x1000) return (ti >> 8 & 7) != 0;
    const TpiRec *rec = tpi_rec(t, ti);
    return rec && rec->leaf == LF_POINTER;
}

static u16 leaf_of(const Tpi *t, u32 ti) {
    const TpiRec *rec = tpi_rec(t, ti);
    return rec ? rec->leaf : 0;
}

static void args_text(Tpi *t, u32 arglist, StrBuf *sb) {
    U32Vec args = {0};
    sb_putc(sb, '(');
    if (!tpi_args(t, arglist, &args)) {
        t->nbad++;
        sb_puts(sb, "<bad arglist>");
    }
    for (size_t i = 0; i < args.len; i++) {
        if (i) sb_puts(sb, ", ");
        sb_puts(sb, args.data[i] == 0 ? "..." : tpi_name(t, args.data[i]));
    }
    sb_putc(sb, ')');
    vec_free(&args);
}

static void decl_pointer(Tpi *t, Rd *r, const char *inner, StrBuf *out, int depth) {
    u32 pointee = rd_u32(r), attr = rd_u32(r);
    u32 mode = attr >> 5 & 7;
    u32 cls = 0;
    if (mode == 2 || mode == 3) cls = rd_u32(r);
    if (r->bad) {
        t->nbad++;
        put_spec(out, "<bad pointer>", inner);
        return;
    }
    StrBuf d = {0};
    u32 under = tpi_strip_modifiers(t, pointee, NULL);
    u16 leaf = leaf_of(t, under);
    bool function = leaf == LF_PROCEDURE || leaf == LF_MFUNCTION, array = leaf == LF_ARRAY;
    if (function || array) sb_putc(&d, '(');
    if (function) {
        TpiProc p;
        const char *cc = tpi_proc(t, under, &p) ? cv_callconv(p.cc) : NULL;
        if (cc) {
            sb_puts(&d, cc);
            sb_putc(&d, ' ');
        }
    }
    switch (mode) {
    case 1: sb_putc(&d, '&'); break;
    case 4: sb_puts(&d, "&&"); break;
    case 2:
    case 3:
        sb_puts(&d, tpi_name(t, cls));
        sb_puts(&d, "::*");
        break;
    default: sb_putc(&d, '*'); break;
    }
    u16 cv = (attr & 0x400 ? 1 : 0) | (attr & 0x200 ? 2 : 0) | (attr & 0x800 ? 4 : 0);
    if (cv) sb_puts(&d, cv_words(cv));
    if (attr & 0x1000) sb_puts(&d, cv ? " __restrict" : "__restrict");
    if (*inner) {
        if (cv || (attr & 0x1000)) sb_putc(&d, ' ');
        sb_puts(&d, inner);
    }
    if (function || array) sb_putc(&d, ')');
    decl_rec(t, pointee, sb_cstr(&d), function, out, depth + 1);
    sb_free(&d);
}

static void decl_rec(Tpi *t, u32 ti, const char *inner, bool cc_done, StrBuf *out, int depth) {
    if (depth > 64) {
        t->nbad++;
        put_spec(out, "<too deep>", inner);
        return;
    }
    if (ti < 0x1000) {
        u32 mode = ti >> 8 & 7, base = ti & 0xFF;
        const char *name = prim_name(base);
        if (!name) {
            char buf[32];
            snprintf(buf, sizeof buf, "<primitive 0x%04X>", ti);
            put_spec(out, buf, inner);
            return;
        }
        if (mode) {
            char *d = xprintf(*inner ? "*%s" : "*", inner);
            put_spec(out, name, d);
            free(d);
            return;
        }
        put_spec(out, name, inner);
        return;
    }
    const TpiRec *rec = tpi_rec(t, ti);
    if (!rec) {
        t->nbad++;
        char buf[32];
        snprintf(buf, sizeof buf, "<type 0x%04X>", ti);
        put_spec(out, buf, inner);
        return;
    }
    u8 *busy = &t->busy[ti - t->ti_min];
    if (*busy) {
        t->nbad++;
        put_spec(out, "<cycle>", inner);
        return;
    }
    *busy = 1;
    Rd r = tpi_body(t, rec);
    switch (rec->leaf) {
    case LF_CLASS:
    case LF_STRUCTURE:
    case LF_UNION:
    case LF_ENUM:
    case LF_INTERFACE: {
        TpiUdt u;
        if (tpi_udt(t, ti, &u)) put_spec(out, text_utf8(&t->arena, u.name), inner);
        else put_spec(out, "<bad udt>", inner), t->nbad++;
        break;
    }
    case LF_MODIFIER: {
        u32 under = rd_u32(&r);
        u16 bits = rd_u16(&r);
        if (r.bad) {
            put_spec(out, "<bad modifier>", inner), t->nbad++;
            break;
        }
        const char *words = cv_words(bits);
        if (is_pointer_type(t, under)) {
            char *d = xprintf(*inner ? "%s %s" : "%s", words, inner);
            decl_rec(t, under, d, false, out, depth + 1);
            free(d);
        } else {
            if (*words) {
                sb_puts(out, words);
                sb_putc(out, ' ');
            }
            decl_rec(t, under, inner, false, out, depth + 1);
        }
        break;
    }
    case LF_POINTER: decl_pointer(t, &r, inner, out, depth); break;
    case LF_ARRAY: {
        u32 elem = rd_u32(&r);
        rd_u32(&r);
        CvNum n;
        rd_num(&r, &n);
        if (r.bad) {
            put_spec(out, "<bad array>", inner), t->nbad++;
            break;
        }
        u64 esize = tpi_size(t, elem), total = cvnum_u64(&n);
        char *d = esize && total ? xprintf("%s[%llu]", inner, (unsigned long long)(total / esize))
                                 : xprintf("%s[]", inner);
        decl_rec(t, elem, d, false, out, depth + 1);
        free(d);
        break;
    }
    case LF_PROCEDURE:
    case LF_MFUNCTION: {
        TpiProc p;
        if (!tpi_proc(t, ti, &p)) {
            put_spec(out, "<bad procedure>", inner), t->nbad++;
            break;
        }
        StrBuf d = {0};
        const char *cc = cv_callconv(p.cc);
        if (!cc_done) {
            if (cc) sb_puts(&d, cc);
            else sb_printf(&d, "<callconv 0x%02X>", p.cc);
            if (*inner) sb_putc(&d, ' ');
        }
        sb_puts(&d, inner);
        args_text(t, p.args, &d);
        if (tpi_this_const(t, &p)) sb_puts(&d, " const");
        decl_rec(t, p.ret, sb_cstr(&d), false, out, depth + 1);
        sb_free(&d);
        break;
    }
    case LF_BITFIELD: {
        u32 under = rd_u32(&r);
        u8 len = rd_u8(&r);
        if (r.bad) {
            put_spec(out, "<bad bitfield>", inner), t->nbad++;
            break;
        }
        char *d = *inner ? xprintf("%s : %u", inner, len) : xprintf(": %u", len);
        decl_rec(t, under, d, false, out, depth + 1);
        free(d);
        break;
    }
    case LF_VTSHAPE: {
        char buf[32];
        snprintf(buf, sizeof buf, "<vtshape %u>", rd_u16(&r));
        put_spec(out, buf, inner);
        break;
    }
    default: {
        const char *leaf = cv_leaf_name(rec->leaf);
        char buf[48];
        if (leaf) snprintf(buf, sizeof buf, "<%s 0x%04X>", leaf, ti);
        else snprintf(buf, sizeof buf, "<leaf 0x%04X 0x%04X>", rec->leaf, ti);
        put_spec(out, buf, inner);
        break;
    }
    }
    *busy = 0;
}

const char *tpi_name(Tpi *t, u32 ti) {
    if (!t->prims) t->prims = xcalloc(0x1000, sizeof *t->prims);
    char **slot = ti < 0x1000 ? &t->prims[ti] : tpi_rec(t, ti) ? &t->names[ti - t->ti_min] : NULL;
    if (slot && *slot) return *slot;
    StrBuf sb = {0};
    decl_rec(t, ti, "", false, &sb, 0);
    char *name = arena_strdup(&t->arena, sb_cstr(&sb));
    sb_free(&sb);
    if (slot) *slot = name;
    return name;
}

char *tpi_decl(Tpi *t, u32 ti, const char *name) {
    StrBuf sb = {0};
    decl_rec(t, ti, name ? name : "", false, &sb, 0);
    return sb_detach(&sb);
}

/* ---- field lists ------------------------------------------------------------------------------------------------ */

static void skip_pad(Rd *r) {
    while (r->pos < r->size && r->p[r->pos] >= 0xF0) {
        u32 n = r->p[r->pos] & 0x0F;
        rd_skip(r, n ? n : 1);
    }
}

static bool intro(u16 attr) {
    u32 mprop = attr >> 2 & 7;
    return mprop == 4 || mprop == 6;
}

bool tpi_fields(Tpi *t, u32 fieldlist, TpiFieldFn fn, void *ctx) {
    for (u32 hops = 0; fieldlist; hops++) {
        const TpiRec *rec = tpi_rec(t, fieldlist);
        if (!rec || rec->leaf != LF_FIELDLIST || hops > 100000)
            return err_set("TPI: type 0x%X: not a field list", fieldlist);
        Rd r = tpi_body(t, rec);
        u32 next = 0;
        while (r.pos < r.size) {
            u32 at = r.pos;
            TpiField f;
            memset(&f, 0, sizeof f);
            f.leaf = rd_u16(&r);
            f.name = "";
            switch (f.leaf) {
            case LF_BCLASS:
                f.attr = rd_u16(&r);
                f.type = rd_u32(&r);
                rd_num(&r, &f.offset);
                break;
            case LF_VBCLASS:
            case LF_IVBCLASS:
                f.attr = rd_u16(&r);
                f.type = rd_u32(&r);
                f.vbptr = rd_u32(&r);
                rd_num(&r, &f.offset);
                rd_num(&r, &f.vbind);
                break;
            case LF_INDEX:
                rd_u16(&r);
                next = rd_u32(&r);
                break;
            case LF_VFUNCTAB:
            case LF_FRIENDCLS:
                rd_u16(&r);
                f.type = rd_u32(&r);
                break;
            case LF_VFUNCOFF:
                rd_u16(&r);
                f.type = rd_u32(&r);
                f.offset.integer = f.offset.is_signed = true;
                f.offset.i = (i32)rd_u32(&r);
                f.offset.u = (u64)f.offset.i;
                break;
            case LF_ENUMERATE:
                f.attr = rd_u16(&r);
                rd_num(&r, &f.offset);
                f.name = rd_str(&r);
                break;
            case LF_MEMBER:
                f.attr = rd_u16(&r);
                f.type = rd_u32(&r);
                rd_num(&r, &f.offset);
                f.name = rd_str(&r);
                break;
            case LF_STMEMBER:
            case LF_NESTTYPEEX:
            case LF_MEMBERMODIFY:
                f.attr = rd_u16(&r);
                f.type = rd_u32(&r);
                f.name = rd_str(&r);
                break;
            case LF_METHOD:
                f.count = rd_u16(&r);
                f.type = rd_u32(&r);
                f.name = rd_str(&r);
                break;
            case LF_NESTTYPE:
            case LF_FRIENDFCN:
                rd_u16(&r);
                f.type = rd_u32(&r);
                f.name = rd_str(&r);
                break;
            case LF_ONEMETHOD:
                f.attr = rd_u16(&r);
                f.type = rd_u32(&r);
                if (intro(f.attr)) {
                    f.has_vtoff = true;
                    f.vtoff = rd_u32(&r);
                }
                f.name = rd_str(&r);
                break;
            default:
                return err_set("TPI: offset 0x%X: field list 0x%X: unknown entry leaf 0x%04X", rec->off + at,
                               fieldlist, f.leaf);
            }
            if (r.bad)
                return err_set("TPI: offset 0x%X: field list 0x%X: entry 0x%04X truncated", rec->off + at, fieldlist,
                               f.leaf);
            f.name = text_utf8(&t->arena, f.name);
            if (f.leaf != LF_INDEX && !fn(ctx, &f)) return false;
            skip_pad(&r);
        }
        fieldlist = next;
    }
    return true;
}

bool tpi_methods(const Tpi *t, u32 mlist, TpiMethodVec *out) {
    out->len = 0;
    const TpiRec *rec = tpi_rec(t, mlist);
    if (!rec || rec->leaf != LF_METHODLIST) return err_set("TPI: type 0x%X: not a method list", mlist);
    Rd r = tpi_body(t, rec);
    while (r.pos < r.size && !r.bad) {
        TpiMethod m = {0};
        m.attr = rd_u16(&r);
        rd_u16(&r);
        m.type = rd_u32(&r);
        if (intro(m.attr)) {
            m.has_vtoff = true;
            m.vtoff = rd_u32(&r);
        }
        if (!r.bad) vec_push(out, m);
    }
    if (r.bad) return err_set("TPI: offset 0x%X: method list 0x%X truncated", rec->off, mlist);
    return true;
}

/* ---- detail ----------------------------------------------------------------------------------------------------- */

void tpi_detail(Tpi *t, u32 ti, StrBuf *sb) {
    const TpiRec *rec = tpi_rec(t, ti);
    if (!rec) return;
    Rd r = tpi_body(t, rec);
    switch (rec->leaf) {
    case LF_MODIFIER: {
        u32 under = rd_u32(&r);
        u16 bits = rd_u16(&r);
        sb_printf(sb, "type=0x%04X %s", under, cv_words(bits));
        break;
    }
    case LF_POINTER: {
        static const char *const MODES[] = {"ptr", "ref", "pmember", "pmfunc", "rvref", "mode5", "mode6", "mode7"};
        u32 pointee = rd_u32(&r), attr = rd_u32(&r);
        u32 mode = attr >> 5 & 7;
        sb_printf(sb, "pointee=0x%04X mode=%s size=%u", pointee, MODES[mode], attr >> 13 & 0x3F);
        if (attr & 0x400) sb_puts(sb, " const");
        if (attr & 0x200) sb_puts(sb, " volatile");
        if (attr & 0x800) sb_puts(sb, " unaligned");
        if (attr & 0x1000) sb_puts(sb, " restrict");
        if (mode == 2 || mode == 3) {
            u32 cls = rd_u32(&r);
            u16 pm = rd_u16(&r);
            sb_printf(sb, " class=0x%04X pmtype=%u", cls, pm);
        }
        break;
    }
    case LF_PROCEDURE:
    case LF_MFUNCTION: {
        TpiProc p;
        if (!tpi_proc(t, ti, &p)) break;
        const char *cc = cv_callconv(p.cc);
        sb_printf(sb, "ret=0x%04X", p.ret);
        if (p.member) sb_printf(sb, " class=0x%04X this=0x%04X", p.cls, p.this_ti);
        if (cc) sb_printf(sb, " call=%s", cc);
        else sb_printf(sb, " call=0x%02X", p.cc);
        sb_printf(sb, " args=0x%04X nparams=%u", p.args, p.nparams);
        if (p.attr) sb_printf(sb, " funcattr=0x%02X", p.attr);
        if (p.member && p.this_adjust) sb_printf(sb, " thisadjust=%d", p.this_adjust);
        break;
    }
    case LF_ARGLIST: {
        U32Vec args = {0};
        tpi_args(t, ti, &args);
        sb_puts(sb, "args=");
        for (size_t i = 0; i < args.len; i++) sb_printf(sb, i ? ",0x%04X" : "0x%04X", args.data[i]);
        vec_free(&args);
        break;
    }
    case LF_ARRAY: {
        u32 elem = rd_u32(&r), index = rd_u32(&r);
        sb_printf(sb, "elem=0x%04X index=0x%04X", elem, index);
        break;
    }
    case LF_BITFIELD: {
        u32 under = rd_u32(&r);
        u8 len = rd_u8(&r), pos = rd_u8(&r);
        sb_printf(sb, "type=0x%04X bits=%u pos=%u", under, len, pos);
        break;
    }
    case LF_CLASS:
    case LF_STRUCTURE:
    case LF_UNION:
    case LF_ENUM:
    case LF_INTERFACE: {
        TpiUdt u;
        if (!tpi_udt(t, ti, &u)) break;
        sb_printf(sb, "count=%u", u.count);
        if (u.derived) sb_printf(sb, " derived=0x%04X", u.derived);
        if (u.vshape) sb_printf(sb, " vshape=0x%04X", u.vshape);
        if (u.leaf == LF_ENUM) sb_printf(sb, " utype=0x%04X (%s)", u.utype, tpi_name(t, u.utype));
        break;
    }
    case LF_METHODLIST: {
        TpiMethodVec ms = {0};
        if (tpi_methods(t, ti, &ms)) sb_printf(sb, "methods=%zu", ms.len);
        vec_free(&ms);
        break;
    }
    case LF_VTSHAPE: sb_printf(sb, "slots=%u", rd_u16(&r)); break;
    default: break;
    }
}
