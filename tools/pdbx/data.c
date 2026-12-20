/* pdbx.exe data <0xVA|name> [--count N] [--as float|double|int|uint|str|wstr|bytes] (docs/pdbx.md).
 * Prints the value of a global or constant from the target PE image, typed from the PDB when known, raw otherwise. */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pdbx.h"

typedef enum {
    AS_AUTO,
    AS_FLOAT,
    AS_DOUBLE,
    AS_INT,
    AS_UINT,
    AS_STR,
    AS_WSTR,
    AS_BYTES,
} DataAs;

static u64 parse_num(const char *s) {
    u64 v = 0;
    if (*s && !str_parse_u64(s, &v)) v = 0;
    return v;
}

static i64 parse_snum(const char *s) {
    i64 v = 0;
    if (*s && !str_parse_i64(s, &v)) v = 0;
    return v;
}

static u16 rd16(const u8 *p) { return (u16)((u16)p[0] | (u16)p[1] << 8); }
static u32 rd32(const u8 *p) { return (u32)p[0] | (u32)p[1] << 8 | (u32)p[2] << 16 | (u32)p[3] << 24; }
static u64 rd64(const u8 *p) { return (u64)rd32(p) | ((u64)rd32(p + 4) << 32); }

static void append_escaped(StrBuf *sb, u32 ch) {
    if (ch == '\n') sb_puts(sb, "\\n");
    else if (ch == '\t') sb_puts(sb, "\\t");
    else if (ch == '\r') sb_puts(sb, "\\r");
    else if (ch == '\\') sb_puts(sb, "\\\\");
    else if (ch == '"') sb_puts(sb, "\\\"");
    else if (ch >= 0x20 && ch < 0x7F) sb_putc(sb, (char)ch);
    else if (ch < 0x100) sb_printf(sb, "\\x%02X", ch);
    else sb_printf(sb, "\\x%04X", ch);
}

static void fmt_float(float v, StrBuf *sb) {
    char buf[64];
    snprintf(buf, sizeof buf, "%.9g", (double)v);
    if (!strchr(buf, '.') && !strchr(buf, 'e') && !strchr(buf, 'E') && !strchr(buf, 'n') && !strchr(buf, 'i') &&
        !strchr(buf, 'N') && !strchr(buf, 'I')) {
        sb_printf(sb, "%s.0f", buf);
    } else {
        sb_printf(sb, "%sf", buf);
    }
}

static void fmt_double(double v, StrBuf *sb) {
    char buf[64];
    snprintf(buf, sizeof buf, "%.17g", v);
    if (!strchr(buf, '.') && !strchr(buf, 'e') && !strchr(buf, 'E') && !strchr(buf, 'n') && !strchr(buf, 'i') &&
        !strchr(buf, 'N') && !strchr(buf, 'I')) {
        sb_printf(sb, "%s.0", buf);
    } else {
        sb_puts(sb, buf);
    }
}

/* Reads `size` bytes from the PE at `va` into `buf` (zero-filling uninitialized .bss tail within a section).
 * Returns false if `va` is outside any PE section. Sets `*uninit_out` to true if the entire range is uninitialized. */
static bool read_pe_bytes(const Pe *pe, u32 va, u32 size, u8 *buf, bool *uninit_out) {
    if (uninit_out) *uninit_out = false;
    if (va < pe->image_base) return false;
    u32 rva = va - pe->image_base;
    const PeSection *sec = pe_section_at(pe, rva);
    if (!sec) return false;
    u32 avail_v = sec->vsize > (rva - sec->rva) ? sec->vsize - (rva - sec->rva) : 0;
    if (size > avail_v && avail_v == 0) return false;
    const u8 *p = pe_va_ptr(pe, va, size);
    if (p) {
        memcpy(buf, p, size);
        return true;
    }
    /* Partial or full uninitialised tail (.bss / virtual-only part of .data). */
    u32 off_in_sec = rva - sec->rva;
    memset(buf, 0, size);
    if (off_in_sec >= sec->raw_size) {
        if (uninit_out) *uninit_out = true;
        return true;
    }
    u32 file_avail = sec->raw_size - off_in_sec;
    u32 to_copy = file_avail < size ? file_avail : size;
    if (sec->raw_offset + off_in_sec + to_copy <= pe->size) {
        memcpy(buf, pe->data + sec->raw_offset + off_in_sec, to_copy);
    }
    return true;
}

static char *read_narrow_str(const Pe *pe, u32 va, u32 max_len, u32 *len_out) {
    if (va < pe->image_base) return NULL;
    u32 rva = va - pe->image_base;
    const PeSection *sec = pe_section_at(pe, rva);
    if (!sec) return NULL;
    u32 off = 0;
    if (!pe_rva_to_offset(pe, rva, &off) || off >= sec->raw_offset + sec->raw_size) return NULL;
    u32 avail = sec->raw_offset + sec->raw_size - off;
    if (max_len && avail > max_len) avail = max_len;
    if (avail > 65536) avail = 65536;
    const u8 *p = pe->data + off;
    u32 n = 0;
    while (n < avail && p[n] != 0) n++;
    if (len_out) *len_out = n;
    StrBuf sb = {0};
    sb_putc(&sb, '"');
    for (u32 i = 0; i < n; i++) append_escaped(&sb, p[i]);
    sb_putc(&sb, '"');
    return sb_detach(&sb);
}

static char *read_wide_str(const Pe *pe, u32 va, u32 max_units, u32 *units_out) {
    if (va < pe->image_base) return NULL;
    u32 rva = va - pe->image_base;
    const PeSection *sec = pe_section_at(pe, rva);
    if (!sec) return NULL;
    u32 off = 0;
    if (!pe_rva_to_offset(pe, rva, &off) || off >= sec->raw_offset + sec->raw_size) return NULL;
    u32 avail = (sec->raw_offset + sec->raw_size - off) / 2;
    if (max_units && avail > max_units) avail = max_units;
    if (avail > 65536) avail = 65536;
    const u8 *p = pe->data + off;
    u32 n = 0;
    while (n < avail && rd16(p + (size_t)n * 2) != 0) n++;
    if (units_out) *units_out = n;
    StrBuf sb = {0};
    sb_puts(&sb, "L\"");
    for (u32 i = 0; i < n; i++) append_escaped(&sb, rd16(p + (size_t)i * 2));
    sb_putc(&sb, '"');
    return sb_detach(&sb);
}

/* ---- PDB symbol lookup at an address (for pointer targets) ------------------------------------------------------ */

static const char *symbol_at_va(Tables *ts, u32 va, char *buf, size_t cap) {
    char va_hex[16];
    snprintf(va_hex, sizeof va_hex, "0x%08X", va);
    const Tsv *th = tables_get(ts, T_THUNKS);
    u32 first = 0, count = 0;
    group_rows(th, tcol(th, "va"), va_hex, &first, &count);
    if (count) {
        const char *tn = tcell(th, first, "target_name");
        if (*tn) {
            snprintf(buf, cap, "%s (via ilt)", tn);
            return buf;
        }
        const char *tva = tcell(th, first, "target_va");
        snprintf(buf, cap, "ilt -> %s", tva);
        return buf;
    }
    const Tsv *fn = tables_get(ts, T_FUNCTIONS);
    group_rows(fn, tcol(fn, "va"), va_hex, &first, &count);
    if (count && *tcell(fn, first, "name")) return tcell(fn, first, "name");
    const Tsv *gl = tables_get(ts, T_GLOBALS);
    group_rows(gl, tcol(gl, "va"), va_hex, &first, &count);
    for (u32 i = first; i < first + count; i++) {
        if (*tcell(gl, i, "name")) return tcell(gl, i, "name");
    }
    const Tsv *pb = tables_get(ts, T_PUBLICS);
    group_rows(pb, tcol(pb, "va"), va_hex, &first, &count);
    if (count) {
        const char *und = tcell(pb, first, "undecorated");
        return *und ? und : tcell(pb, first, "name");
    }
    return NULL;
}

/* ---- type inspection from types.tsv / members.tsv --------------------------------------------------------------- */

static bool parse_detail_hex(const char *detail, const char *key, u32 *out) {
    const char *p = strstr(detail, key);
    if (!p) return false;
    p += strlen(key);
    char tok[32];
    size_t n = 0;
    while (p[n] && p[n] != ' ' && p[n] != ')' && n + 1 < sizeof tok) tok[n] = p[n], n++;
    tok[n] = 0;
    return str_parse_u32(tok, out);
}

static bool parse_detail_u32(const char *detail, const char *key, u32 *out) {
    return parse_detail_hex(detail, key, out);
}

static u32 strip_modifiers_ti(Tables *ts, u32 ti) {
    const Tsv *types = tables_get(ts, T_TYPES);
    for (int guard = 0; guard < 16 && ti >= 0x1000; guard++) {
        char hex[16];
        snprintf(hex, sizeof hex, "0x%04X", ti);
        i64 r = type_row(types, hex);
        if (r < 0) break;
        if (strcmp(tcell(types, (size_t)r, "kind"), "modifier") != 0) break;
        u32 next = 0;
        if (!parse_detail_hex(tcell(types, (size_t)r, "detail"), "type=", &next)) break;
        ti = next;
    }
    return ti;
}

static u32 type_byte_size(Tables *ts, u32 ti) {
    ti = strip_modifiers_ti(ts, ti);
    if (ti < 0x1000) {
        u32 mode = (ti >> 8) & 0xF;
        if (mode != 0) return 4;
        switch (ti & 0xFF) {
        case 0x10:
        case 0x20:
        case 0x30:
        case 0x70: return 1;
        case 0x11:
        case 0x21:
        case 0x71:
        case 0x72:
        case 0x73: return 2;
        case 0x08:
        case 0x12:
        case 0x22:
        case 0x40:
        case 0x74:
        case 0x75: return 4;
        case 0x13:
        case 0x23:
        case 0x41:
        case 0x76:
        case 0x77: return 8;
        default: return 0;
        }
    }
    const Tsv *types = tables_get(ts, T_TYPES);
    char hex[16];
    snprintf(hex, sizeof hex, "0x%04X", ti);
    i64 r = type_row(types, hex);
    if (r < 0) return 0;
    if (strcmp(tcell(types, (size_t)r, "fwdref"), "1") == 0) {
        const char *comp = tcell(types, (size_t)r, "complete_hex");
        if (*comp) r = type_row(types, comp);
        if (r < 0) return 0;
    }
    return (u32)parse_num(tcell(types, (size_t)r, "size"));
}

static bool is_char_ti(Tables *ts, u32 ti) {
    ti = strip_modifiers_ti(ts, ti);
    return ti == 0x0070 || ti == 0x0010 || ti == 0x0020;
}

static bool is_wchar_ti(Tables *ts, u32 ti) {
    ti = strip_modifiers_ti(ts, ti);
    return ti == 0x0071;
}

static void print_pointer_value(Tables *ts, const Pe *pe, u32 ptr, u32 pointee_ti, StrBuf *sb) {
    if (ptr == 0) {
        sb_puts(sb, "NULL");
        return;
    }
    sb_printf(sb, "0x%08X", ptr);
    if (pointee_ti && is_char_ti(ts, pointee_ti)) {
        char *s = read_narrow_str(pe, ptr, 128, NULL);
        if (s) {
            sb_printf(sb, " %s", s);
            free(s);
            return;
        }
    }
    if (pointee_ti && is_wchar_ti(ts, pointee_ti)) {
        char *s = read_wide_str(pe, ptr, 128, NULL);
        if (s) {
            sb_printf(sb, " %s", s);
            free(s);
            return;
        }
    }
    char symbuf[256];
    const char *sym = symbol_at_va(ts, ptr, symbuf, sizeof symbuf);
    if (sym) sb_printf(sb, " (%s)", sym);
}

static void print_primitive_inline(Tables *ts, const Pe *pe, u32 ti, const u8 *p, u32 avail, StrBuf *sb) {
    u32 mode = (ti >> 8) & 0xF;
    if (mode != 0) {
        if (avail < 4) {
            sb_puts(sb, "<truncated>");
            return;
        }
        print_pointer_value(ts, pe, rd32(p), ti & 0xFF, sb);
        return;
    }
    switch (ti & 0xFF) {
    case 0x30: /* bool */
        if (avail < 1) sb_puts(sb, "<truncated>");
        else if (p[0] == 0) sb_puts(sb, "false");
        else if (p[0] == 1) sb_puts(sb, "true");
        else sb_printf(sb, "true (0x%02X)", p[0]);
        break;
    case 0x70: /* char */
    case 0x10: /* signed char */
        if (avail < 1) sb_puts(sb, "<truncated>");
        else if (p[0] >= 0x20 && p[0] < 0x7F) sb_printf(sb, "%d '%c'", (int)(i8)p[0], (char)p[0]);
        else sb_printf(sb, "%d (0x%02X)", (int)(i8)p[0], p[0]);
        break;
    case 0x20: /* unsigned char */
        if (avail < 1) sb_puts(sb, "<truncated>");
        else sb_printf(sb, "%u (0x%02X)", p[0], p[0]);
        break;
    case 0x71: /* wchar_t */
        if (avail < 2) sb_puts(sb, "<truncated>");
        else {
            u16 w = rd16(p);
            if (w >= 0x20 && w < 0x7F) sb_printf(sb, "L'%c' (0x%04X)", (char)w, w);
            else sb_printf(sb, "0x%04X", w);
        }
        break;
    case 0x11:
    case 0x72: /* short */
        if (avail < 2) sb_puts(sb, "<truncated>");
        else sb_printf(sb, "%d (0x%04X)", (int)(i16)rd16(p), rd16(p));
        break;
    case 0x21:
    case 0x73: /* unsigned short */
        if (avail < 2) sb_puts(sb, "<truncated>");
        else sb_printf(sb, "%u (0x%04X)", rd16(p), rd16(p));
        break;
    case 0x08: /* HRESULT */
    case 0x12: /* long */
    case 0x74: /* int */
        if (avail < 4) sb_puts(sb, "<truncated>");
        else {
            u32 u = rd32(p);
            sb_printf(sb, "%d (0x%08X)", (i32)u, u);
        }
        break;
    case 0x22: /* unsigned long */
    case 0x75: /* unsigned int */
        if (avail < 4) sb_puts(sb, "<truncated>");
        else {
            u32 u = rd32(p);
            sb_printf(sb, "%u (0x%08X)", u, u);
        }
        break;
    case 0x13:
    case 0x76: /* __int64 */
        if (avail < 8) sb_puts(sb, "<truncated>");
        else {
            u64 u = rd64(p);
            sb_printf(sb, "%lld (0x%016llX)", (long long)(i64)u, (unsigned long long)u);
        }
        break;
    case 0x23:
    case 0x77: /* unsigned __int64 */
        if (avail < 8) sb_puts(sb, "<truncated>");
        else {
            u64 u = rd64(p);
            sb_printf(sb, "%llu (0x%016llX)", (unsigned long long)u, (unsigned long long)u);
        }
        break;
    case 0x40: /* float */
        if (avail < 4) sb_puts(sb, "<truncated>");
        else {
            float f = 0.0f;
            memcpy(&f, p, 4);
            fmt_float(f, sb);
            sb_printf(sb, " (0x%08X)", rd32(p));
        }
        break;
    case 0x41: /* double */
        if (avail < 8) sb_puts(sb, "<truncated>");
        else {
            double d = 0.0;
            memcpy(&d, p, 8);
            fmt_double(d, sb);
            sb_printf(sb, " (0x%016llX)", (unsigned long long)rd64(p));
        }
        break;
    default: sb_printf(sb, "<primitive 0x%04X>", ti); break;
    }
}

/* Forward declaration for recursive typed printing. */
static void print_typed_value(Tables *ts, const Pe *pe, u32 va, u32 ti, int depth, u32 max_elems, bool has_count);

static bool is_scalar_type(Tables *ts, u32 ti) {
    ti = strip_modifiers_ti(ts, ti);
    if (ti < 0x1000) return true;
    const Tsv *types = tables_get(ts, T_TYPES);
    char hex[16];
    snprintf(hex, sizeof hex, "0x%04X", ti);
    i64 r = type_row(types, hex);
    if (r < 0) return true;
    const char *kind = tcell(types, (size_t)r, "kind");
    return strcmp(kind, "pointer") == 0 || strcmp(kind, "enum") == 0 || strcmp(kind, "bitfield") == 0;
}

static void format_scalar_value(Tables *ts, const Pe *pe, u32 va, u32 ti, StrBuf *sb) {
    ti = strip_modifiers_ti(ts, ti);
    u32 sz = type_byte_size(ts, ti);
    if (sz == 0 || sz > 16) sz = 4;
    u8 buf[16] = {0};
    bool uninit = false;
    if (!read_pe_bytes(pe, va, sz, buf, &uninit)) {
        sb_puts(sb, "<unreadable>");
        return;
    }
    if (ti < 0x1000) {
        print_primitive_inline(ts, pe, ti, buf, sz, sb);
        return;
    }
    const Tsv *types = tables_get(ts, T_TYPES);
    char hex[16];
    snprintf(hex, sizeof hex, "0x%04X", ti);
    i64 r = type_row(types, hex);
    if (r < 0) {
        sb_printf(sb, "<type 0x%04X>", ti);
        return;
    }
    const char *kind = tcell(types, (size_t)r, "kind");
    const char *detail = tcell(types, (size_t)r, "detail");
    if (strcmp(kind, "pointer") == 0) {
        u32 pointee = 0;
        parse_detail_hex(detail, "pointee=", &pointee);
        if (sz == 4) {
            print_pointer_value(ts, pe, rd32(buf), pointee, sb);
        } else {
            for (u32 i = 0; i < sz; i++) sb_printf(sb, "%s%02X", i ? " " : "", buf[i]);
        }
        return;
    }
    if (strcmp(kind, "enum") == 0) {
        u32 utype = 0x0074;
        parse_detail_hex(detail, "utype=", &utype);
        u32 usz = type_byte_size(ts, utype);
        if (!usz || usz > 8) usz = 4;
        i64 val = 0;
        if (usz == 1) val = (i8)buf[0];
        else if (usz == 2) val = (i16)rd16(buf);
        else if (usz == 4) val = (i32)rd32(buf);
        else val = (i64)rd64(buf);
        const Tsv *mem = tables_get(ts, T_MEMBERS);
        u32 first = 0, cnt = 0;
        group_rows(mem, tcol(mem, "owner_ti_hex"), hex, &first, &cnt);
        for (u32 i = first; i < first + cnt; i++) {
            if (strcmp(tcell(mem, i, "kind"), "enumerate") == 0 && parse_snum(tcell(mem, i, "offset")) == val) {
                sb_printf(sb, "%s (%lld)", tcell(mem, i, "name"), (long long)val);
                return;
            }
        }
        sb_printf(sb, "%lld (0x%llX)", (long long)val, (unsigned long long)(u64)val);
        return;
    }
    if (strcmp(kind, "bitfield") == 0) {
        u32 base_ti = 0x0075, bits = 1, pos = 0;
        parse_detail_hex(detail, "type=", &base_ti);
        parse_detail_u32(detail, "bits=", &bits);
        parse_detail_u32(detail, "pos=", &pos);
        u32 bsz = type_byte_size(ts, base_ti);
        if (!bsz || bsz > 8) bsz = 4;
        u8 bbuf[8] = {0};
        read_pe_bytes(pe, va, bsz, bbuf, NULL);
        u64 raw = bsz == 1 ? bbuf[0] : bsz == 2 ? rd16(bbuf) : bsz == 4 ? rd32(bbuf) : rd64(bbuf);
        u64 mask = bits >= 64 ? ~0ull : ((1ull << bits) - 1ull);
        u64 v = (raw >> pos) & mask;
        sb_printf(sb, "%llu (bits %u..%u)", (unsigned long long)v, pos, pos + bits - 1);
        return;
    }
    sb_printf(sb, "<%s>", kind);
}

static void print_hex_dump(const Pe *pe, u32 va, u32 count) {
    if (!count) count = 64;
    u8 *buf = xcalloc(count, 1);
    bool uninit = false;
    if (!read_pe_bytes(pe, va, count, buf, &uninit)) {
        free(buf);
        printf("  <0x%08X is outside any PE section>\n", va);
        return;
    }
    if (uninit) {
        printf("  (uninitialised / zero-filled: %u bytes)\n", count);
        free(buf);
        return;
    }
    for (u32 off = 0; off < count; off += 16) {
        u32 n = count - off < 16 ? count - off : 16;
        printf("  %08X  +%04X  ", va + off, off);
        for (u32 i = 0; i < 16; i++) {
            if (i == 8) printf(" ");
            if (i < n) printf("%02X ", buf[off + i]);
            else printf("   ");
        }
        printf(" |");
        for (u32 i = 0; i < n; i++) {
            u8 ch = buf[off + i];
            printf("%c", ch >= 0x20 && ch < 0x7F ? (char)ch : '.');
        }
        printf("|\n");
    }
    free(buf);
}

static void print_typed_value(Tables *ts, const Pe *pe, u32 va, u32 ti, int depth, u32 max_elems, bool has_count) {
    ti = strip_modifiers_ti(ts, ti);
    int ind = depth * 2;
    if (is_scalar_type(ts, ti)) {
        StrBuf sb = {0};
        format_scalar_value(ts, pe, va, ti, &sb);
        printf("%*s%s\n", ind, "", sb_cstr(&sb));
        sb_free(&sb);
        return;
    }
    const Tsv *types = tables_get(ts, T_TYPES);
    char hex[16];
    snprintf(hex, sizeof hex, "0x%04X", ti);
    i64 r = type_row(types, hex);
    if (r < 0) {
        print_hex_dump(pe, va, 32);
        return;
    }
    const char *kind = tcell(types, (size_t)r, "kind");
    const char *detail = tcell(types, (size_t)r, "detail");
    u32 size = (u32)parse_num(tcell(types, (size_t)r, "size"));
    if (strcmp(kind, "array") == 0) {
        u32 elem_ti = 0;
        parse_detail_hex(detail, "elem=", &elem_ti);
        u32 esz = type_byte_size(ts, elem_ti);
        u32 total = esz ? size / esz : 0;
        /* char[N] / wchar_t[N] printable string check */
        if (is_char_ti(ts, elem_ti) && total > 0 && !has_count) {
            u8 *buf = xcalloc(total, 1);
            bool uninit = false;
            if (read_pe_bytes(pe, va, total, buf, &uninit)) {
                if (uninit) {
                    printf("%*s\"\" (zero-filled char[%u])\n", ind, "", total);
                    free(buf);
                    return;
                }
                u32 nul = 0;
                while (nul < total && buf[nul] != 0) nul++;
                bool printable = nul > 0 && nul < total;
                for (u32 i = 0; i < nul && printable; i++) {
                    u8 ch = buf[i];
                    if ((ch < 0x20 && ch != '\n' && ch != '\t' && ch != '\r') || ch >= 0x7F) printable = false;
                }
                if (printable) {
                    StrBuf sb = {0};
                    sb_putc(&sb, '"');
                    for (u32 i = 0; i < nul; i++) append_escaped(&sb, buf[i]);
                    sb_putc(&sb, '"');
                    printf("%*s%s\n", ind, "", sb_cstr(&sb));
                    sb_free(&sb);
                    free(buf);
                    return;
                }
            }
            free(buf);
        }
        if (is_wchar_ti(ts, elem_ti) && total > 0 && !has_count) {
            u8 *buf = xcalloc(size, 1);
            bool uninit = false;
            if (read_pe_bytes(pe, va, size, buf, &uninit)) {
                if (uninit) {
                    printf("%*sL\"\" (zero-filled wchar_t[%u])\n", ind, "", total);
                    free(buf);
                    return;
                }
                u32 nul = 0;
                while (nul < total && rd16(buf + (size_t)nul * 2) != 0) nul++;
                bool printable = nul > 0 && nul < total;
                for (u32 i = 0; i < nul && printable; i++) {
                    u16 ch = rd16(buf + (size_t)i * 2);
                    if ((ch < 0x20 && ch != '\n' && ch != '\t' && ch != '\r') || ch >= 0x7F) printable = false;
                }
                if (printable) {
                    StrBuf sb = {0};
                    sb_puts(&sb, "L\"");
                    for (u32 i = 0; i < nul; i++) append_escaped(&sb, rd16(buf + (size_t)i * 2));
                    sb_putc(&sb, '"');
                    printf("%*s%s\n", ind, "", sb_cstr(&sb));
                    sb_free(&sb);
                    free(buf);
                    return;
                }
            }
            free(buf);
        }
        u32 show = total;
        if (has_count && max_elems < show) show = max_elems;
        else if (!has_count && show > 64) show = 64;
        if (depth >= 5) {
            printf("%*s<array of %u elements (depth limit)>\n", ind, "", total);
            return;
        }
        for (u32 i = 0; i < show; i++) {
            u32 eva = va + i * esz;
            if (is_scalar_type(ts, elem_ti)) {
                StrBuf sb = {0};
                format_scalar_value(ts, pe, eva, elem_ti, &sb);
                printf("%*s[%u]  0x%08X  %s\n", ind, "", i, eva, sb_cstr(&sb));
                sb_free(&sb);
            } else {
                printf("%*s[%u]  0x%08X  {\n", ind, "", i, eva);
                print_typed_value(ts, pe, eva, elem_ti, depth + 1, 64, false);
                printf("%*s}\n", ind, "");
            }
        }
        if (show < total) {
            printf("%*s... (%u more elements; pass --count %u to show all)\n", ind, "", total - show, total);
        }
        return;
    }
    if (is_udt_kind(kind)) {
        if (strcmp(tcell(types, (size_t)r, "fwdref"), "1") == 0) {
            const char *comp = tcell(types, (size_t)r, "complete_hex");
            if (*comp) r = type_row(types, comp);
            if (r < 0) {
                printf("%*s<forward-declared %s>\n", ind, "", kind);
                return;
            }
        }
        if (depth >= 5) {
            printf("%*s<%s %s (depth limit)>\n", ind, "", kind, tcell(types, (size_t)r, "name"));
            return;
        }
        const Tsv *mem = tables_get(ts, T_MEMBERS);
        U32Vec mrows = {0};
        udt_rows(ts, (u32)r, false, &mrows);
        for (size_t i = 0; i < mrows.len; i++) {
            u32 mr = mrows.data[i];
            const char *mk = tcell(mem, mr, "kind");
            if (strcmp(mk, "base") == 0) {
                u32 off = (u32)parse_num(tcell(mem, mr, "offset"));
                u32 bti = (u32)parse_num(tcell(mem, mr, "type_hex"));
                printf("%*s/* +0x%04X */ base %s {\n", ind, "", off, tcell(mem, mr, "name"));
                print_typed_value(ts, pe, va + off, bti, depth + 1, 64, false);
                printf("%*s}\n", ind, "");
            } else if (strcmp(mk, "vfptr") == 0) {
                u32 off = (u32)parse_num(tcell(mem, mr, "offset"));
                u8 buf[4] = {0};
                read_pe_bytes(pe, va + off, 4, buf, NULL);
                StrBuf sb = {0};
                print_pointer_value(ts, pe, rd32(buf), 0, &sb);
                printf("%*s/* +0x%04X */ vfptr = %s\n", ind, "", off, sb_cstr(&sb));
                sb_free(&sb);
            } else if (strcmp(mk, "member") == 0) {
                u32 off = (u32)parse_num(tcell(mem, mr, "offset"));
                u32 mti = (u32)parse_num(tcell(mem, mr, "type_hex"));
                const char *mname = tcell(mem, mr, "name");
                const char *mtype = tcell(mem, mr, "type_name");
                if (is_scalar_type(ts, mti)) {
                    StrBuf sb = {0};
                    format_scalar_value(ts, pe, va + off, mti, &sb);
                    printf("%*s/* +0x%04X */ %s %s = %s\n", ind, "", off, mtype, mname, sb_cstr(&sb));
                    sb_free(&sb);
                } else {
                    printf("%*s/* +0x%04X */ %s %s = {\n", ind, "", off, mtype, mname);
                    print_typed_value(ts, pe, va + off, mti, depth + 1, 64, false);
                    printf("%*s}\n", ind, "");
                }
            }
        }
        vec_free(&mrows);
        return;
    }
    print_hex_dump(pe, va, size ? size : 32);
}

static void print_raw_as(const Pe *pe, u32 va, DataAs as_kind, u32 count, bool has_count, u32 known_size) {
    switch (as_kind) {
    case AS_FLOAT: {
        u32 n = has_count ? count : (known_size >= 4 ? known_size / 4 : 1);
        for (u32 i = 0; i < n; i++) {
            u8 buf[4] = {0};
            bool uninit = false;
            if (!read_pe_bytes(pe, va + i * 4, 4, buf, &uninit)) break;
            float f = 0.0f;
            memcpy(&f, buf, 4);
            StrBuf sb = {0};
            fmt_float(f, &sb);
            printf("  [%u]  0x%08X  %s (0x%08X)%s\n", i, va + i * 4, sb_cstr(&sb), rd32(buf),
                   uninit ? "  (uninit)" : "");
            sb_free(&sb);
        }
        break;
    }
    case AS_DOUBLE: {
        u32 n = has_count ? count : (known_size >= 8 ? known_size / 8 : 1);
        for (u32 i = 0; i < n; i++) {
            u8 buf[8] = {0};
            bool uninit = false;
            if (!read_pe_bytes(pe, va + i * 8, 8, buf, &uninit)) break;
            double d = 0.0;
            memcpy(&d, buf, 8);
            StrBuf sb = {0};
            fmt_double(d, &sb);
            printf("  [%u]  0x%08X  %s (0x%016llX)%s\n", i, va + i * 8, sb_cstr(&sb), (unsigned long long)rd64(buf),
                   uninit ? "  (uninit)" : "");
            sb_free(&sb);
        }
        break;
    }
    case AS_INT: {
        u32 n = has_count ? count : (known_size >= 4 ? known_size / 4 : 1);
        for (u32 i = 0; i < n; i++) {
            u8 buf[4] = {0};
            bool uninit = false;
            if (!read_pe_bytes(pe, va + i * 4, 4, buf, &uninit)) break;
            u32 u = rd32(buf);
            printf("  [%u]  0x%08X  %d (0x%08X)%s\n", i, va + i * 4, (i32)u, u, uninit ? "  (uninit)" : "");
        }
        break;
    }
    case AS_UINT: {
        u32 n = has_count ? count : (known_size >= 4 ? known_size / 4 : 1);
        for (u32 i = 0; i < n; i++) {
            u8 buf[4] = {0};
            bool uninit = false;
            if (!read_pe_bytes(pe, va + i * 4, 4, buf, &uninit)) break;
            u32 u = rd32(buf);
            printf("  [%u]  0x%08X  %u (0x%08X)%s\n", i, va + i * 4, u, u, uninit ? "  (uninit)" : "");
        }
        break;
    }
    case AS_STR: {
        u32 n = has_count ? count : 1;
        u32 cur = va;
        for (u32 i = 0; i < n; i++) {
            u32 slen = 0;
            char *s = read_narrow_str(pe, cur, 0, &slen);
            if (!s) {
                printf("  [%u]  0x%08X  <unreadable>\n", i, cur);
                break;
            }
            printf("  0x%08X  %s  (%u bytes)\n", cur, s, slen);
            free(s);
            cur += slen + 1;
        }
        break;
    }
    case AS_WSTR: {
        u32 n = has_count ? count : 1;
        u32 cur = va;
        for (u32 i = 0; i < n; i++) {
            u32 wlen = 0;
            char *s = read_wide_str(pe, cur, 0, &wlen);
            if (!s) {
                printf("  [%u]  0x%08X  <unreadable>\n", i, cur);
                break;
            }
            printf("  0x%08X  %s  (%u chars)\n", cur, s, wlen);
            free(s);
            cur += (wlen + 1) * 2;
        }
        break;
    }
    case AS_BYTES:
    case AS_AUTO: {
        u32 n = has_count ? count : (known_size ? (known_size > 4096 ? 4096 : known_size) : 64);
        print_hex_dump(pe, va, n);
        break;
    }
    }
}

/* ---- subject resolution ----------------------------------------------------------------------------------------- */

typedef struct {
    u32 va;
    i64 global_row; /* -1 if none */
    i64 public_row; /* -1 if none */
} DataHit;

typedef VEC(DataHit) DataHitVec;

static void find_data_hits(Tables *ts, const char *arg, DataHitVec *hits) {
    const Tsv *gl = tables_get(ts, T_GLOBALS), *pb = tables_get(ts, T_PUBLICS);
    u64 va_u64 = 0;
    if (str_iprefix(arg, "0x") && str_parse_u64(arg, &va_u64)) {
        u32 va = (u32)va_u64;
        char va_hex[16];
        snprintf(va_hex, sizeof va_hex, "0x%08X", va);
        i64 gr = -1, pr = -1;
        u32 first = 0, cnt = 0;
        group_rows(gl, tcol(gl, "va"), va_hex, &first, &cnt);
        for (u32 i = first; i < first + cnt; i++) {
            if (*tcell(gl, i, "name")) {
                gr = (i64)i;
                break;
            }
        }
        if (gr < 0 && cnt) gr = (i64)first;
        group_rows(pb, tcol(pb, "va"), va_hex, &first, &cnt);
        if (cnt) pr = (i64)first;
        DataHit h = {va, gr, pr};
        vec_push(hits, h);
        return;
    }
    U32Map seen = {0};
    int g_name = tcol(gl, "name"), g_va = tcol(gl, "va");
    int p_name = tcol(pb, "name"), p_und = tcol(pb, "undecorated"), p_va = tcol(pb, "va");
    /* 1. exact decorated public match (e.g. __real@3f800000 or ?g_x...) */
    for (size_t r = 0; r < pb->nrows; r++) {
        if (strcmp(tsv_cell(pb, r, (size_t)p_name), arg) != 0) continue;
        u32 va = (u32)parse_num(tsv_cell(pb, r, (size_t)p_va));
        if (umap_get(&seen, va)) continue;
        umap_set(&seen, va, 1);
        DataHit h = {va, -1, (i64)r};
        vec_push(hits, h);
    }
    if (hits->len) {
        /* attach matching global row if any */
        for (size_t i = 0; i < hits->len; i++) {
            char va_hex[16];
            snprintf(va_hex, sizeof va_hex, "0x%08X", hits->data[i].va);
            u32 first = 0, cnt = 0;
            group_rows(gl, g_va, va_hex, &first, &cnt);
            if (cnt) hits->data[i].global_row = (i64)first;
        }
        umap_free(&seen);
        return;
    }
    /* 2. exact global name match */
    for (size_t r = 0; r < gl->nrows; r++) {
        const char *nm = tsv_cell(gl, r, (size_t)g_name);
        if (!*nm || strcmp(nm, arg) != 0) continue;
        u32 va = (u32)parse_num(tsv_cell(gl, r, (size_t)g_va));
        if (umap_get(&seen, va)) continue;
        umap_set(&seen, va, 1);
        DataHit h = {va, (i64)r, -1};
        vec_push(hits, h);
    }
    if (hits->len) {
        umap_free(&seen);
        return;
    }
    /* 3. ::last component match on globals */
    size_t alen = strlen(arg);
    for (size_t r = 0; r < gl->nrows; r++) {
        const char *nm = tsv_cell(gl, r, (size_t)g_name);
        size_t nlen = strlen(nm);
        if (nlen <= alen + 2 || strcmp(nm + nlen - alen, arg) != 0 || nm[nlen - alen - 1] != ':' ||
            nm[nlen - alen - 2] != ':')
            continue;
        u32 va = (u32)parse_num(tsv_cell(gl, r, (size_t)g_va));
        if (umap_get(&seen, va)) continue;
        umap_set(&seen, va, 1);
        DataHit h = {va, (i64)r, -1};
        vec_push(hits, h);
    }
    if (hits->len) {
        umap_free(&seen);
        return;
    }
    /* 4. substring/glob match on globals and data publics */
    for (size_t r = 0; r < gl->nrows; r++) {
        const char *nm = tsv_cell(gl, r, (size_t)g_name);
        if (!*nm || !name_matches(arg, nm)) continue;
        u32 va = (u32)parse_num(tsv_cell(gl, r, (size_t)g_va));
        if (umap_get(&seen, va)) continue;
        umap_set(&seen, va, 1);
        DataHit h = {va, (i64)r, -1};
        vec_push(hits, h);
    }
    for (size_t r = 0; r < pb->nrows; r++) {
        const char *nm = tsv_cell(pb, r, (size_t)p_name);
        const char *und = tsv_cell(pb, r, (size_t)p_und);
        if (!name_matches(arg, nm) && !(*und && name_matches(arg, und))) continue;
        u32 va = (u32)parse_num(tsv_cell(pb, r, (size_t)p_va));
        if (umap_get(&seen, va)) continue;
        umap_set(&seen, va, 1);
        DataHit h = {va, -1, (i64)r};
        vec_push(hits, h);
    }
    umap_free(&seen);
}

int cmd_data(Tables *ts, int argc, char **argv) {
    const char *target = NULL;
    DataAs as_kind = AS_AUTO;
    u32 count = 0;
    bool has_count = false;
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--count") == 0 && i + 1 < argc) {
            if (!str_parse_u32(argv[++i], &count) || !count) {
                fprintf(stderr, "pdbx: data: --count takes a positive integer\n");
                return 2;
            }
            has_count = true;
        } else if (strcmp(argv[i], "--as") == 0 && i + 1 < argc) {
            const char *f = argv[++i];
            if (strcmp(f, "float") == 0) as_kind = AS_FLOAT;
            else if (strcmp(f, "double") == 0) as_kind = AS_DOUBLE;
            else if (strcmp(f, "int") == 0) as_kind = AS_INT;
            else if (strcmp(f, "uint") == 0) as_kind = AS_UINT;
            else if (strcmp(f, "str") == 0) as_kind = AS_STR;
            else if (strcmp(f, "wstr") == 0) as_kind = AS_WSTR;
            else if (strcmp(f, "bytes") == 0) as_kind = AS_BYTES;
            else {
                fprintf(stderr, "pdbx: data: --as must be float|double|int|uint|str|wstr|bytes (got %s)\n", f);
                return 2;
            }
        } else if (argv[i][0] == '-' && argv[i][1] == '-') {
            fprintf(stderr, "pdbx: data: unknown option %s\n", argv[i]);
            return 2;
        } else if (!target) {
            target = argv[i];
        } else {
            fprintf(stderr,
                    "usage: pdbx.exe data <0xVA|name> [--count N] [--as float|double|int|uint|str|wstr|bytes]\n");
            return 2;
        }
    }
    if (!target) {
        fprintf(stderr, "usage: pdbx.exe data <0xVA|name> [--count N] [--as float|double|int|uint|str|wstr|bytes]\n");
        return 2;
    }
    if (!ts->exe) {
        fprintf(stderr, "pdbx: data: no target exe configured\n");
        return 1;
    }
    DataHitVec hits = {0};
    find_data_hits(ts, target, &hits);
    if (!hits.len) {
        fprintf(stderr, "pdbx: no global or public matches %s\n", target);
        vec_free(&hits);
        return 1;
    }
    const Tsv *gl = tables_get(ts, T_GLOBALS), *pb = tables_get(ts, T_PUBLICS), *mods = tables_get(ts, T_MODULES);
    if (hits.len > 1) {
        printf("%zu symbols match %s:\n", hits.len, target);
        for (size_t i = 0; i < hits.len && i < 100; i++) {
            const DataHit *h = &hits.data[i];
            if (h->global_row >= 0) {
                size_t gr = (size_t)h->global_row;
                i64 mod = parse_snum(tcell(gl, gr, "mod"));
                if (mod < 0) mod = parse_snum(tcell(gl, gr, "contrib_mod"));
                const char *obj = (mod >= 0 && (size_t)mod < mods->nrows) ? tcell(mods, (size_t)mod, "object") : "?";
                printf("  0x%08X  %-7s %6s  %s  (%s)\n", h->va, tcell(gl, gr, "kind"), tcell(gl, gr, "size"),
                       tcell(gl, gr, "decl"), obj);
            } else {
                size_t pr = (size_t)h->public_row;
                const char *und = tcell(pb, pr, "undecorated");
                printf("  0x%08X  public          %s%s%s\n", h->va, tcell(pb, pr, "name"), *und ? "  " : "", und);
            }
        }
        if (hits.len > 100) printf("  ... %zu more\n", hits.len - 100);
        vec_free(&hits);
        return 0;
    }

    Pe pe;
    if (!pe_load(&pe, ts->exe)) {
        fprintf(stderr, "pdbx: data: %s\n", err_msg());
        vec_free(&hits);
        return 1;
    }
    const DataHit *h = &hits.data[0];
    u32 va = h->va;
    const PeSection *sec = va >= pe.image_base ? pe_section_at(&pe, va - pe.image_base) : NULL;
    if (!sec) {
        fprintf(stderr, "pdbx: data: 0x%08X is outside any section of %s\n", va, ts->exe);
        pe_free(&pe);
        vec_free(&hits);
        return 1;
    }
    u32 sec_off = (va - pe.image_base) - sec->rva;
    const char *uninit_tag = sec_off >= sec->raw_size ? ", uninitialised in image" : "";
    u32 known_size = 0;
    u32 type_ti = 0;
    const char *pub_name = h->public_row >= 0 ? tcell(pb, (size_t)h->public_row, "name") : NULL;
    if (h->global_row >= 0) {
        size_t gr = (size_t)h->global_row;
        known_size = (u32)parse_num(tcell(gl, gr, "size"));
        type_ti = (u32)parse_num(tcell(gl, gr, "type_hex"));
        i64 mod = parse_snum(tcell(gl, gr, "mod"));
        if (mod < 0) mod = parse_snum(tcell(gl, gr, "contrib_mod"));
        const char *obj = (mod >= 0 && (size_t)mod < mods->nrows) ? tcell(mods, (size_t)mod, "object") : "?";
        printf("0x%08X  %s  (%s+0x%X, %s, %u bytes, %s%s)\n", va, tcell(gl, gr, "decl"), sec->name, sec_off,
               tcell(gl, gr, "type_hex"), known_size, obj, uninit_tag);
    } else if (pub_name) {
        const char *und = tcell(pb, (size_t)h->public_row, "undecorated");
        printf("0x%08X  %s%s%s  (%s+0x%X%s)\n", va, pub_name, *und ? "  " : "", und, sec->name, sec_off, uninit_tag);
    } else {
        printf("0x%08X  (%s+0x%X%s)\n", va, sec->name, sec_off, uninit_tag);
    }

    if (as_kind != AS_AUTO) {
        print_raw_as(&pe, va, as_kind, count, has_count, known_size);
    } else if (type_ti) {
        const Tsv *types = tables_get(ts, T_TYPES);
        u32 base_ti = strip_modifiers_ti(ts, type_ti);
        bool is_arr = false;
        if (base_ti >= 0x1000) {
            char hex[16];
            snprintf(hex, sizeof hex, "0x%04X", base_ti);
            i64 tr = type_row(types, hex);
            if (tr >= 0 && strcmp(tcell(types, (size_t)tr, "kind"), "array") == 0) is_arr = true;
        }
        if (has_count && !is_arr) {
            u32 elem_sz = type_byte_size(ts, type_ti);
            if (!elem_sz) elem_sz = known_size ? known_size : 4;
            for (u32 i = 0; i < count; i++) {
                printf("  [%u]  0x%08X:\n", i, va + i * elem_sz);
                print_typed_value(ts, &pe, va + i * elem_sz, type_ti, 2, 64, false);
            }
        } else {
            print_typed_value(ts, &pe, va, type_ti, 1, count, has_count);
        }
    } else if (pub_name && str_prefix(pub_name, "__real@")) {
        size_t hlen = strlen(pub_name + 7);
        print_raw_as(&pe, va, hlen == 16 ? AS_DOUBLE : AS_FLOAT, has_count ? count : 1, true, 0);
    } else if (pub_name && str_prefix(pub_name, "__xmm@")) {
        print_raw_as(&pe, va, AS_FLOAT, has_count ? count : 4, true, 16);
    } else if (pub_name && str_prefix(pub_name, "??_C@_1")) {
        print_raw_as(&pe, va, AS_WSTR, has_count ? count : 1, true, 0);
    } else if (pub_name && str_prefix(pub_name, "??_C@_0")) {
        print_raw_as(&pe, va, AS_STR, has_count ? count : 1, true, 0);
    } else if (pub_name && str_prefix(pub_name, "??_7")) {
        const Tsv *vt = tables_get(ts, T_VTABLES);
        char va_hex[16];
        snprintf(va_hex, sizeof va_hex, "0x%08X", va);
        u32 first = 0, cnt = 0;
        group_rows(vt, tcol(vt, "va"), va_hex, &first, &cnt);
        if (cnt) {
            for (u32 i = first; i < first + cnt; i++) {
                printf("  [%s]  %s  %s -> %s\n", tcell(vt, i, "slot"), tcell(vt, i, "slot_va"),
                       tcell(vt, i, "target_va"), tcell(vt, i, "target_name"));
            }
        } else {
            print_raw_as(&pe, va, AS_BYTES, count, has_count, known_size);
        }
    } else {
        print_raw_as(&pe, va, AS_BYTES, count, has_count, known_size);
    }

    pe_free(&pe);
    vec_free(&hits);
    return 0;
}
