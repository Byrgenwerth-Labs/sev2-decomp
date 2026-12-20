/* Names of target addresses, the --disasm and --diff listings, instruction-level similarity (match.h). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "match.h"
#include "sev2/fs.h"

static u16 rd16(const u8 *p) { return (u16)((u16)p[0] | (u16)p[1] << 8); }
static u32 rd32(const u8 *p) { return (u32)p[0] | (u32)p[1] << 8 | (u32)p[2] << 16 | (u32)p[3] << 24; }

static void format_float_lit(float v, StrBuf *sb) {
    char buf[64];
    snprintf(buf, sizeof buf, "%.9g", (double)v);
    if (!strchr(buf, '.') && !strchr(buf, 'e') && !strchr(buf, 'E') && !strchr(buf, 'n') && !strchr(buf, 'i') &&
        !strchr(buf, 'N') && !strchr(buf, 'I')) {
        sb_printf(sb, "%s.0f", buf);
    } else {
        sb_printf(sb, "%sf", buf);
    }
}

static void format_double_lit(double v, StrBuf *sb) {
    char buf[64];
    snprintf(buf, sizeof buf, "%.17g", v);
    if (!strchr(buf, '.') && !strchr(buf, 'e') && !strchr(buf, 'E') && !strchr(buf, 'n') && !strchr(buf, 'i') &&
        !strchr(buf, 'N') && !strchr(buf, 'I')) {
        sb_printf(sb, "%s.0", buf);
    } else {
        sb_puts(sb, buf);
    }
}

static bool parse_hex_bytes(const char *hex, size_t nbytes, u8 *out) {
    for (size_t i = 0; i < nbytes; i++) {
        char a = hex[i * 2], b = hex[i * 2 + 1];
        u32 hi = (a >= '0' && a <= '9')   ? (u32)(a - '0')
                 : (a >= 'a' && a <= 'f') ? (u32)(a - 'a' + 10)
                 : (a >= 'A' && a <= 'F') ? (u32)(a - 'A' + 10)
                                          : 16;
        u32 lo = (b >= '0' && b <= '9')   ? (u32)(b - '0')
                 : (b >= 'a' && b <= 'f') ? (u32)(b - 'a' + 10)
                 : (b >= 'A' && b <= 'F') ? (u32)(b - 'A' + 10)
                                          : 16;
        if (hi > 15 || lo > 15) return false;
        /* VC9 writes __real@ and __xmm@ hex big-endian (most significant byte first) */
        out[nbytes - 1 - i] = (u8)((hi << 4) | lo);
    }
    return true;
}

/* Formats a VC9 __real@<hex> or __xmm@<hex> symbol with its decoded floating-point value(s). */
static char *format_real_symbol(const char *sym_name, const u8 *bytes, size_t avail) {
    if (str_prefix(sym_name, "__real@")) {
        const char *hex = sym_name + 7;
        size_t hlen = strlen(hex);
        u8 buf[8];
        if (hlen == 8) {
            const u8 *src = (bytes && avail >= 4) ? bytes : (parse_hex_bytes(hex, 4, buf) ? buf : NULL);
            if (src) {
                float f = 0.0f;
                memcpy(&f, src, 4);
                StrBuf sb = {0};
                sb_printf(&sb, "%s (", sym_name);
                format_float_lit(f, &sb);
                sb_putc(&sb, ')');
                return sb_detach(&sb);
            }
        } else if (hlen == 16) {
            const u8 *src = (bytes && avail >= 8) ? bytes : (parse_hex_bytes(hex, 8, buf) ? buf : NULL);
            if (src) {
                double d = 0.0;
                memcpy(&d, src, 8);
                StrBuf sb = {0};
                sb_printf(&sb, "%s (", sym_name);
                format_double_lit(d, &sb);
                sb_putc(&sb, ')');
                return sb_detach(&sb);
            }
        }
        return xstrdup(sym_name);
    }
    if (str_prefix(sym_name, "__xmm@")) {
        const char *hex = sym_name + 6;
        size_t hlen = strlen(hex);
        u8 buf[16];
        if (hlen == 32) {
            const u8 *src = (bytes && avail >= 16) ? bytes : (parse_hex_bytes(hex, 16, buf) ? buf : NULL);
            if (src) {
                StrBuf sb = {0};
                sb_printf(&sb, "%s (", sym_name);
                bool all_float = true;
                for (int k = 0; k < 4; k++) {
                    u32 w = rd32(src + k * 4);
                    u32 exp = (w >> 23) & 0xFF;
                    if (exp == 0xFF || (exp == 0 && (w & 0x7FFFFFu) != 0)) all_float = false;
                }
                for (int k = 0; k < 4; k++) {
                    if (k) sb_puts(&sb, ", ");
                    if (all_float) {
                        float f = 0.0f;
                        memcpy(&f, src + k * 4, 4);
                        format_float_lit(f, &sb);
                    } else {
                        sb_printf(&sb, "0x%08X", rd32(src + k * 4));
                    }
                }
                sb_putc(&sb, ')');
                return sb_detach(&sb);
            }
        }
        return xstrdup(sym_name);
    }
    return NULL;
}

/* ---- names ----------------------------------------------------------------------------------------------------- */

static void append_escaped_char(StrBuf *sb, u32 ch) {
    if (ch == '\n') sb_puts(sb, "\\n");
    else if (ch == '\t') sb_puts(sb, "\\t");
    else if (ch == '\r') sb_puts(sb, "\\r");
    else if (ch == '"') sb_puts(sb, "\\\"");
    else if (ch >= 0x20 && ch < 0x7F) sb_putc(sb, (char)ch);
    else if (ch < 0x100) sb_printf(sb, "\\x%02X", ch);
    else sb_printf(sb, "\\x%04X", ch);
}

/* A narrow C string at va (in full); when `confirmed` is false, requires at least 3 printable ASCII characters. */
static char *narrow_string_at(Ctx *c, u32 va, bool confirmed) {
    const PeSection *s = pe_section_at(&c->pe, va - c->pe.image_base);
    if (!s || (s->characteristics & PE_SCN_CODE)) return NULL;
    const char *str = pe_rva_cstr(&c->pe, va - c->pe.image_base);
    if (!str) return NULL;
    size_t n = strlen(str);
    if (!confirmed) {
        if (n < 3) return NULL;
        for (size_t i = 0; i < n; i++) {
            unsigned char ch = (unsigned char)str[i];
            if ((ch < 0x20 && ch != '\n' && ch != '\t' && ch != '\r') || ch >= 0x7F) return NULL;
        }
    }
    StrBuf sb = {0};
    sb_putc(&sb, '"');
    for (size_t i = 0; i < n; i++) append_escaped_char(&sb, (unsigned char)str[i]);
    sb_putc(&sb, '"');
    return sb_detach(&sb);
}

/* A UTF-16LE wide string (L"...") at va (in full); when `confirmed` is false, requires at least 3 printable ASCII
 * code units before the NUL terminator. */
static char *wide_string_at(Ctx *c, u32 va, bool confirmed) {
    u32 rva = va - c->pe.image_base;
    const PeSection *s = pe_section_at(&c->pe, rva);
    if (!s || (s->characteristics & PE_SCN_CODE)) return NULL;
    u32 off = 0;
    if (!pe_rva_to_offset(&c->pe, rva, &off) || off >= s->raw_offset + s->raw_size) return NULL;
    u32 max_units = (s->raw_offset + s->raw_size - off) / 2;
    if (max_units > 65536) max_units = 65536;
    const u8 *p = c->pe.data + off;
    u32 n = 0;
    bool nul = false;
    while (n < max_units) {
        u16 ch = rd16(p + (size_t)n * 2);
        if (ch == 0) {
            nul = true;
            break;
        }
        if (!confirmed && ((ch < 0x20 && ch != '\n' && ch != '\t' && ch != '\r') || ch >= 0x7F)) return NULL;
        n++;
    }
    if (!nul || (!confirmed && n < 3)) return NULL;
    StrBuf sb = {0};
    sb_puts(&sb, "L\"");
    for (u32 i = 0; i < n; i++) append_escaped_char(&sb, rd16(p + (size_t)i * 2));
    sb_putc(&sb, '"');
    return sb_detach(&sb);
}

static char *string_at(Ctx *c, u32 va) {
    char *s = narrow_string_at(c, va, false);
    return s ? s : wide_string_at(c, va, false);
}

static char *name_direct(Ctx *c, u32 va) {
    const PdbTables *t = &c->tabs;
    if (c->have_tabs) {
        const PdbFunc *f = pdbtab_func_at(t, va);
        if (f && f->kind != PDB_THUNK && *f->name) return xstrdup(f->name);
    }
    if (c->have_pe) {
        const u64 *v = umap_get(&c->import_by_iat, va);
        if (v) {
            const PeImport *imp = &c->imports[*v];
            return imp->name ? xprintf("[%s!%s]", imp->dll, imp->name) : xprintf("[%s!#%u]", imp->dll, imp->ordinal);
        }
    }
    if (c->have_tabs) {
        const PdbGlobal *g = pdbtab_global_at(t, va);
        if (g && *g->name) return xstrdup(g->name);
        const PdbPublic *p = pdbtab_public_at(t, va);
        if (p && *p->name) {
            if (str_prefix(p->name, "??_C@") && c->have_pe) {
                char *s = str_prefix(p->name, "??_C@_1")   ? wide_string_at(c, va, true)
                          : str_prefix(p->name, "??_C@_0") ? narrow_string_at(c, va, true)
                                                           : string_at(c, va);
                if (s) return s;
            }
            if (str_prefix(p->name, "__real@") || str_prefix(p->name, "__xmm@")) {
                size_t want = str_prefix(p->name, "__xmm@") ? 16 : (strlen(p->name) == 7 + 16 ? 8 : 4);
                const u8 *bytes = c->have_pe ? pe_va_ptr(&c->pe, va, (u32)want) : NULL;
                char *rf = format_real_symbol(p->name, bytes, bytes ? want : 0);
                if (rf) return rf;
            }
            return undecorate_name(p->name);
        }
        const PdbFunc *f = pdbtab_func_containing(t, va);
        if (f && *f->name) return xprintf("%s+0x%X", f->name, va - f->va);
    }
    if (c->have_pe) {
        char *s = string_at(c, va);
        if (s) return s;
    }
    if (c->have_tabs) {
        const PdbGlobal *g = pdbtab_global_containing(&c->tabs, va);
        if (g && *g->name) return xprintf("%s+0x%X", g->name, va - g->va);
    }
    return NULL;
}

char *name_target(Ctx *c, u32 va) {
    if (c->have_tabs && pdbtab_thunk_at(&c->tabs, va)) {
        u32 to = pdbtab_follow_thunks(&c->tabs, va);
        char *n = name_direct(c, to);
        char *r = n ? xprintf("%s", n) : xprintf("0x%08X", to);
        free(n);
        return r;
    }
    char *n = name_direct(c, va);
    return n ? n : xprintf("0x%08X", va);
}

/* ---- instruction lists ----------------------------------------------------------------------------------------- */

typedef struct {
    u32 off;   /* from the start of the range */
    u32 size;
    u64 key;   /* hash of the bytes with relocated fields zeroed */
    StrBuf text;
    bool bad;  /* a referent of ours that is wrong or unresolved */
    bool data; /* not decoded: one byte, or a data row */
} Line;

typedef VEC(Line) LineList;

static void lines_free(LineList *l) {
    for (size_t i = 0; i < l->len; i++) sb_free(&l->data[i].text);
    vec_free(l);
}

static u64 fnv(const u8 *p, const u8 *mask, u32 n) {
    u64 h = 1469598103934665603ull;
    for (u32 i = 0; i < n; i++) {
        h ^= mask && mask[i] ? 0 : p[i];
        h *= 1099511628211ull;
    }
    return h ^ n;
}

static bool is_branch(const char *m) {
    return strcmp(m, "call") == 0 || m[0] == 'j' || strcmp(m, "loop") == 0;
}

static void hex_bytes(char *out, size_t cap, const u8 *p, u32 n) {
    size_t at = 0;
    out[0] = 0;
    for (u32 i = 0; i < n && at + 4 < cap; i++) at += (size_t)snprintf(out + at, cap - at, "%s%02X", i ? " " : "", p[i]);
}

/* Decodes [0, code) as instructions and [code, len) as data rows of 8 bytes. */
static void decode(Ctx *c, const u8 *p, const u8 *mask, u32 code, u32 len, u32 va, LineList *out) {
    u32 at = 0;
    while (at < code) {
        Insn insn;
        Line *l = vec_push_zero(out);
        l->off = at;
        if (dis_one(c->dis, p + at, code - at, va + at, &insn)) {
            l->size = insn.size;
            sb_printf(&l->text, "%-7s %s", insn.mnemonic, insn.operands);
        } else {
            l->size = 1;
            l->data = true;
            sb_printf(&l->text, "db      %02X", p[at]);
        }
        l->key = fnv(p + at, mask ? mask + at : NULL, l->size);
        at += l->size;
    }
    while (at < len) {
        Line *l = vec_push_zero(out);
        l->off = at;
        l->size = len - at < 8 ? len - at : 8;
        l->data = true;
        char hex[64];
        hex_bytes(hex, sizeof hex, p + at, l->size);
        sb_printf(&l->text, "db      %s", hex);
        l->key = fnv(p + at, mask ? mask + at : NULL, l->size);
        at += l->size;
    }
}

static void append(Line *l, const char *s) { sb_puts(&l->text, s); }

/* Names the target's referents of a line: rel32 branches through the ILT, and the fields that carry a base
 * relocation. */
static void name_target_line(Ctx *c, Line *l, const u8 *p, u32 va, u32 fstart, u32 flen) {
    if (l->data) {
        for (u32 k = 0; c->have_pe && k + 4 <= l->size; k++) {
            if (!pe_reloc_at(&c->relocs, va + l->off + k - c->pe.image_base)) continue;
            u32 value = rd32(p + l->off + k);
            char *n = value >= fstart && value < fstart + flen ? xprintf("+0x%X", value - fstart)
                                                                 : name_target(c, value);
            append(l, "  ; ");
            append(l, n);
            free(n);
        }
        return;
    }
    Insn insn;
    if (!dis_one(c->dis, p + l->off, l->size, va + l->off, &insn)) return;
    u32 at = va + l->off;
    if (insn.imm_size == 4 && is_branch(insn.mnemonic) && insn.imm_offset + 4 == insn.size) {
        u32 to = at + insn.size + rd32(p + l->off + insn.imm_offset);
        sb_clear(&l->text);
        if (to >= fstart && to < fstart + flen) {
            sb_printf(&l->text, "%-7s +0x%X", insn.mnemonic, to - fstart);
        } else {
            char *n = name_target(c, to);
            sb_printf(&l->text, "%-7s %s", insn.mnemonic, n);
            free(n);
        }
        return;
    }
    const u8 fields[2][2] = {{insn.disp_offset, insn.disp_size}, {insn.imm_offset, insn.imm_size}};
    for (int k = 0; k < 2; k++) {
        if (fields[k][1] != 4) continue;
        u32 field_va = at + fields[k][0];
        if (!c->have_pe || !pe_reloc_at(&c->relocs, field_va - c->pe.image_base)) continue;
        u32 value = rd32(p + l->off + fields[k][0]);
        char *n = value >= fstart && value < fstart + flen ? xprintf("+0x%X", value - fstart) : name_target(c, value);
        append(l, "  ; ");
        append(l, n);
        /* For unnamed .rdata float/double loads, also print the floating constant value. */
        if (str_prefix(n, "0x") && c->have_pe) {
            const PeSection *sec = pe_section_at(&c->pe, value - c->pe.image_base);
            if (sec && !(sec->characteristics & PE_SCN_CODE)) {
                bool is_f32 = strstr(insn.operands, "dword ptr") != NULL &&
                              (str_isuffix(insn.mnemonic, "ss") || insn.mnemonic[0] == 'f');
                bool is_f64 = strstr(insn.operands, "qword ptr") != NULL &&
                              (str_isuffix(insn.mnemonic, "sd") || insn.mnemonic[0] == 'f');
                if (is_f32) {
                    const u8 *bp = pe_va_ptr(&c->pe, value, 4);
                    if (bp) {
                        float fv = 0.0f;
                        memcpy(&fv, bp, 4);
                        StrBuf sb = {0};
                        sb_puts(&sb, " (");
                        format_float_lit(fv, &sb);
                        sb_putc(&sb, ')');
                        append(l, sb_cstr(&sb));
                        sb_free(&sb);
                    }
                } else if (is_f64) {
                    const u8 *bp = pe_va_ptr(&c->pe, value, 8);
                    if (bp) {
                        double dv = 0.0;
                        memcpy(&dv, bp, 8);
                        StrBuf sb = {0};
                        sb_puts(&sb, " (");
                        format_double_lit(dv, &sb);
                        sb_putc(&sb, ')');
                        append(l, sb_cstr(&sb));
                        sb_free(&sb);
                    }
                }
            }
        }
        free(n);
    }
}

/* A short name for one of our symbols: undecorated, or the quoted text of a string literal of the object. */
static char *short_symbol(const Coff *obj, u32 index) {
    const CoffSymbol *s = coff_symbol(obj, index);
    if (!s) return xstrdup("?");
    if ((str_prefix(s->name, "??_C@") || str_prefix(s->name, "$SG")) && s->section > 0 && s->section <= obj->nsections) {
        const CoffSection *sec = &obj->sections[s->section - 1];
        if (sec->data && s->value < sec->raw_size) {
            if (str_prefix(s->name, "??_C@_0") || str_prefix(s->name, "$SG")) {
                const char *str = (const char *)sec->data + s->value;
                size_t max = sec->raw_size - s->value, n = 0;
                while (n < max && str[n]) n++;
                StrBuf sb = {0};
                sb_putc(&sb, '"');
                for (size_t i = 0; i < n; i++) append_escaped_char(&sb, (unsigned char)str[i]);
                sb_putc(&sb, '"');
                return sb_detach(&sb);
            }
            if (str_prefix(s->name, "??_C@_1")) {
                const u8 *p = sec->data + s->value;
                size_t max = (sec->raw_size - s->value) / 2, n = 0;
                while (n < max && rd16(p + n * 2) != 0) n++;
                StrBuf sb = {0};
                sb_puts(&sb, "L\"");
                for (size_t i = 0; i < n; i++) append_escaped_char(&sb, rd16(p + i * 2));
                sb_putc(&sb, '"');
                return sb_detach(&sb);
            }
        }
        return xstrdup("string");
    }
    if (str_prefix(s->name, "__real@") || str_prefix(s->name, "__xmm@")) {
        const u8 *bytes = NULL;
        size_t avail = 0;
        if (s->section > 0 && s->section <= obj->nsections) {
            const CoffSection *sec = &obj->sections[s->section - 1];
            if (sec->data && s->value < sec->raw_size) {
                bytes = sec->data + s->value;
                avail = sec->raw_size - s->value;
            }
        }
        char *rf = format_real_symbol(s->name, bytes, avail);
        if (rf) return rf;
    }
    return undecorate_name(s->name);
}

/* Names our referents of a line from the relocation checks. */
static void name_our_line(Ctx *c, Line *l, const FuncResult *f, const Coff *obj, const u8 *p, u32 va) {
    const RelocCheck *in[4];
    int n = 0;
    for (size_t i = 0; i < f->nrelocs && n < 4; i++) {
        const RelocCheck *rc = &f->relocs[i];
        if (rc->offset >= l->off && rc->offset < l->off + l->size) in[n++] = rc;
    }
    if (!n) {
        if (l->data) return;
        Insn insn; /* rel32 branches inside the function: +offset, as on the target's side */
        if (dis_one(c->dis, p + l->off, l->size, va + l->off, &insn) && insn.imm_size == 4 &&
            is_branch(insn.mnemonic) && insn.imm_offset + 4 == insn.size) {
            u32 to = l->off + insn.size + rd32(p + l->off + insn.imm_offset);
            sb_clear(&l->text);
            sb_printf(&l->text, "%-7s +0x%X", insn.mnemonic, to);
        }
        return;
    }
    for (int k = 0; k < n; k++) {
        const RelocCheck *rc = in[k];
        if (rc->state != REF_OK) l->bad = true;
        char *s = short_symbol(obj, rc->sym_index);
        const CoffSymbol *cs = coff_symbol(obj, rc->sym_index);
        bool is_fn = cs && ((cs->type >> 4) & 3) == 2;
        bool label = rc->has_ours && rc->ours >= f->va && rc->ours < f->va + f->length && !is_fn;
        char *what = label ? xprintf("+0x%X", rc->ours - f->va) : xstrdup(s);
        Insn insn;
        if (!l->data && rc->type == COFF_REL_I386_REL32 && dis_one(c->dis, p + l->off, l->size, va + l->off, &insn) &&
            is_branch(insn.mnemonic)) {
            sb_clear(&l->text);
            sb_printf(&l->text, "%-7s %s", insn.mnemonic, what);
        } else {
            append(l, "  ; ");
            append(l, what);
        }
        if (rc->state == REF_WRONG) append(l, " [WRONG]");
        if (rc->state == REF_UNRESOLVED) append(l, " [?]");
        free(what);
        free(s);
    }
}

/* ---- longest common subsequence -------------------------------------------------------------------------------- */

static u32 lcs_length(const u64 *a, size_t n, const u64 *b, size_t m) {
    u32 *prev = xcalloc(m + 1, sizeof *prev), *cur = xcalloc(m + 1, sizeof *cur);
    for (size_t i = 1; i <= n; i++) {
        for (size_t j = 1; j <= m; j++) {
            cur[j] = a[i - 1] == b[j - 1] ? prev[j - 1] + 1 : (prev[j] > cur[j - 1] ? prev[j] : cur[j - 1]);
        }
        u32 *t = prev;
        prev = cur;
        cur = t;
    }
    u32 r = prev[m];
    free(prev);
    free(cur);
    return r;
}

double code_similarity(Ctx *c, const u8 *a, const u8 *amask, u32 alen, const u8 *b, const u8 *bmask, u32 blen,
                       u32 va) {
    LineList la = {0}, lb = {0};
    decode(c, a, amask, alen, alen, va, &la);
    decode(c, b, bmask, blen, blen, va, &lb);
    double r = 0.0;
    if (!la.len && !lb.len) {
        r = 100.0;
    } else if ((double)la.len * (double)lb.len <= 2.5e8) {
        u64 *ka = xmalloc((la.len + 1) * sizeof *ka), *kb = xmalloc((lb.len + 1) * sizeof *kb);
        for (size_t i = 0; i < la.len; i++) ka[i] = la.data[i].key;
        for (size_t i = 0; i < lb.len; i++) kb[i] = lb.data[i].key;
        u32 l = lcs_length(ka, la.len, kb, lb.len);
        r = 200.0 * l / (double)(la.len + lb.len);
        free(ka);
        free(kb);
    }
    lines_free(&la);
    lines_free(&lb);
    return r;
}

/* ---- --disasm -------------------------------------------------------------------------------------------------- */

bool view_disasm(Ctx *c, u32 va, u32 size) {
    const PdbFunc *f = pdbtab_func_at(&c->tabs, va);
    u32 code = size;
    if (!size) {
        if (!f) return err_set("no procedure of the PDB starts at 0x%08X: give --size", va);
        size = f->has_contrib && f->contrib_size ? f->contrib_size : f->size;
        code = target_code_end(c, va, f->size < size ? f->size : size);
    }
    if (code > size) code = size;
    const u8 *p = pe_va_ptr(&c->pe, va, size);
    if (!p) return err_set("0x%08X+0x%X is not file-backed in the target", va, size);
    if (f) {
        const PdbModule *m = pdbtab_module(&c->tabs, f->mod);
        printf("0x%08X  %s  (%u bytes of code, %u in all; %s, %s:%u)\n", va, f->name, f->size, size,
               m ? m->object : "?", f->file, f->line);
    }
    LineList lines = {0};
    u8 *mask = xcalloc(size ? size : 1, 1);
    decode(c, p, mask, code, size, va, &lines);
    for (size_t i = 0; i < lines.len; i++) {
        Line *l = &lines.data[i];
        name_target_line(c, l, p, va, va, size);
        char hex[40];
        hex_bytes(hex, sizeof hex, p + l->off, l->size > 8 ? 8 : l->size);
        printf("  %08X  +%04X  %-24s %s\n", va + l->off, l->off, l->data ? "" : hex, sb_cstr(&l->text));
    }
    free(mask);
    lines_free(&lines);
    return true;
}

static bool disasm_ends_with_components(const char *full, const char *part, bool icase) {
    size_t nf = strlen(full), np = strlen(part);
    if (!np || nf < np) return false;
    bool tail = icase ? str_ieq(full + nf - np, part) : strcmp(full + nf - np, part) == 0;
    return tail && (nf == np || (nf > np + 1 && full[nf - np - 1] == ':' && full[nf - np - 2] == ':'));
}

static bool disasm_contains_icase(const char *s, const char *part) {
    for (; *s; s++) {
        if (str_iprefix(s, part)) return true;
    }
    return false;
}

bool view_disasm_target(Ctx *c, const char *arg, u32 size) {
    u32 va = 0;
    if (str_iprefix(arg, "0x") && str_parse_u32(arg, &va)) {
        if (!size && !pdbtab_func_at(&c->tabs, va)) {
            const PdbFunc *inside = pdbtab_func_containing(&c->tabs, va);
            if (inside) va = inside->va;
        }
        return view_disasm(c, va, size);
    }
    const PdbTables *t = &c->tabs;
    if (arg[0] == '?') {
        const u64 *v = smap_get(&t->func_by_mangled, arg);
        if (v) return view_disasm(c, t->funcs[*v].va, size);
        const PdbPublic *pub = pdbtab_public(t, arg);
        if (pub) return view_disasm(c, pub->va, size);
        return err_set("%s: no procedure of that decorated name in the PDB", arg);
    }
    for (int rule = 0; rule < 4; rule++) {
        const PdbFunc *found = NULL;
        u32 n = 0;
        StrBuf all = {0};
        for (size_t i = 0; i < t->nfuncs; i++) {
            const PdbFunc *f = &t->funcs[i];
            if (f->kind == PDB_THUNK || f->kind == PDB_OTHER || !*f->name) continue;
            bool yes = rule == 0   ? strcmp(f->name, arg) == 0
                       : rule == 1 ? disasm_ends_with_components(f->name, arg, false)
                       : rule == 2 ? disasm_ends_with_components(f->name, arg, true)
                                   : disasm_contains_icase(f->name, arg);
            if (!yes) continue;
            found = f;
            n++;
            if (n <= 12) {
                const PdbModule *m = pdbtab_module(t, f->mod);
                sb_printf(&all, "\n  0x%08X  %s  (%s)", f->va, f->name, m ? m->object : "?");
            }
        }
        if (n == 1) {
            sb_free(&all);
            return view_disasm(c, found->va, size);
        }
        if (n > 1) {
            err_set("%s matches %u procedures in the PDB; give more of the name or the address:%s%s", arg, n,
                    sb_cstr(&all), n > 12 ? "\n  ..." : "");
            sb_free(&all);
            return false;
        }
        sb_free(&all);
    }
    return err_set("%s: no procedure of that name in the PDB", arg);
}

/* ---- --diff ---------------------------------------------------------------------------------------------------- */

typedef struct {
    int a, b; /* line indexes, -1: none */
} Pair;

typedef VEC(Pair) PairList;

static void align(const LineList *x, const LineList *y, PairList *out) {
    size_t n = x->len, m = y->len;
    if ((double)(n + 1) * (double)(m + 1) > 3.0e7) { /* too large for the table: line by line */
        for (size_t i = 0; i < (n > m ? n : m); i++) {
            Pair p = {i < n ? (int)i : -1, i < m ? (int)i : -1};
            vec_push(out, p);
        }
        return;
    }
    u16 *t = xcalloc((n + 1) * (m + 1), sizeof *t);
#define T(i, j) t[(size_t)(i) * (m + 1) + (j)]
    for (size_t i = n; i-- > 0;) {
        for (size_t j = m; j-- > 0;) {
            T(i, j) = x->data[i].key == y->data[j].key ? (u16)(T(i + 1, j + 1) + 1)
                                                         : (T(i + 1, j) > T(i, j + 1) ? T(i + 1, j) : T(i, j + 1));
        }
    }
    size_t i = 0, j = 0;
    while (i < n || j < m) {
        Pair p;
        if (i < n && j < m && x->data[i].key == y->data[j].key) {
            p = (Pair){(int)i++, (int)j++};
        } else if (j < m && (i == n || T(i, j + 1) >= T(i + 1, j))) {
            p = (Pair){-1, (int)j++};
        } else {
            p = (Pair){(int)i++, -1};
        }
        vec_push(out, p);
    }
#undef T
    free(t);
}

/* ---- CRC relocation diagnostics (for ST_CRC in --diff) -------------------------------------------------------- */

typedef struct {
    u32 offset;
    u16 type;
} TargetReloc;

/* All publics at `va` in `publics.tsv`: sets [*lo_out, *hi_out) to the range of matching indices. */
static void publics_at_range(const PdbTables *t, u32 va, size_t *lo_out, size_t *hi_out) {
    size_t lo = 0, hi = t->npublics;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (t->publics[mid].va < va) lo = mid + 1;
        else hi = mid;
    }
    size_t end = lo;
    while (end < t->npublics && t->publics[end].va == va) end++;
    *lo_out = lo;
    *hi_out = end;
}

/* Whether any public at `va` in `publics.tsv` has `name`; if `first_out` is non-NULL, sets it to the first public
 * at `va` (or NULL when none exists). */
static bool public_at_matches(const PdbTables *t, u32 va, const char *name, const PdbPublic **first_out) {
    size_t lo, hi;
    publics_at_range(t, va, &lo, &hi);
    if (first_out) *first_out = lo < hi ? &t->publics[lo] : NULL;
    for (size_t i = lo; i < hi; i++) {
        if (strcmp(t->publics[i].name, name) == 0) return true;
    }
    return false;
}

static int cmp_target_reloc(const void *a, const void *b) {
    const TargetReloc *x = a, *y = b;
    if (x->offset != y->offset) return x->offset < y->offset ? -1 : 1;
    return x->type < y->type ? -1 : x->type > y->type ? 1 : 0;
}

/* Reconstructs the target's relocations in [f->va, f->va + tlen): DIR32 from PE base relocations, and REL32 from
 * branches targeting addresses outside [f->va, f->va + tlen). */
static void collect_target_relocs(Ctx *c, const FuncResult *f, const u8 *theirs, u32 tcode, u32 tlen,
                                  TargetReloc **out, size_t *nout) {
    VEC(TargetReloc) list = {0};
    u32 rva = f->va - c->pe.image_base;
    for (size_t k = pe_reloc_lower_bound(&c->relocs, rva); k < c->relocs.count && c->relocs.rvas[k] < rva + tlen;
         k++) {
        TargetReloc tr = {c->relocs.rvas[k] - rva, COFF_REL_I386_DIR32};
        vec_push(&list, tr);
    }
    u32 at = 0;
    while (at < tcode) {
        Insn insn;
        if (!dis_one(c->dis, theirs + at, tcode - at, f->va + at, &insn)) {
            at++;
            continue;
        }
        if (insn.imm_size == 4 && is_branch(insn.mnemonic) && insn.imm_offset + 4 == insn.size) {
            u32 to = f->va + at + insn.size + rd32(theirs + at + insn.imm_offset);
            if (to < f->va || to >= f->va + tlen) {
                TargetReloc tr = {at + insn.imm_offset, COFF_REL_I386_REL32};
                vec_push(&list, tr);
            }
        }
        at += insn.size;
    }
    if (list.len > 1) qsort(list.data, list.len, sizeof *list.data, cmp_target_reloc);
    *out = list.data;
    *nout = list.len;
}

/* ---- MSVC local-static scope encoding & PDB block/line lookup (for ST_CRC diagnostics) ------------------------ */

static void encode_msvc_scope(u32 scope, char *buf, size_t cap) {
    if (scope >= 1 && scope <= 10) {
        snprintf(buf, cap, "%u", scope - 1);
        return;
    }
    char rev[16];
    size_t n = 0;
    u32 v = scope;
    do {
        rev[n++] = (char)('A' + (v & 0xF));
        v >>= 4;
    } while (v && n < sizeof rev - 1);
    size_t o = 0;
    while (n > 0 && o + 2 < cap) buf[o++] = rev[--n];
    if (o + 1 < cap) buf[o++] = '@';
    buf[o] = 0;
}

/* Replaces the local name (if new_local != NULL) and/or lexical scope ordinal in "?<local>@?<scope>?<rest>". */
static char *rebuild_local_static_sym(const char *sym, const char *new_local, u32 new_scope) {
    if (sym[0] != '?') return NULL;
    const char *at = strchr(sym + 1, '@');
    if (!at || at == sym + 1 || at[1] != '?') return NULL;
    const char *p = at + 2;
    if (*p >= '0' && *p <= '9') {
        p++;
    } else if (*p >= 'A' && *p <= 'P' && !str_prefix(p, "A0x")) {
        while (*p >= 'A' && *p <= 'P') p++;
        if (*p != '@') return NULL;
        p++;
    } else {
        return NULL;
    }
    if (*p != '?') return NULL;
    char sc_buf[20];
    encode_msvc_scope(new_scope, sc_buf, sizeof sc_buf);
    if (new_local) return xprintf("?%s@?%s%s", new_local, sc_buf, p);
    return xprintf("%.*s@?%s%s", (int)(at - sym), sym, sc_buf, p);
}

static bool is_guard_local(const char *s, u32 *num_out) {
    if (!s || s[0] != '$' || s[1] != 'S' || s[2] < '0' || s[2] > '9') return false;
    u32 v = 0;
    for (const char *p = s + 2; *p; p++) {
        if (*p < '0' || *p > '9') return false;
        v = v * 10 + (u32)(*p - '0');
    }
    if (num_out) *num_out = v;
    return true;
}

static const char *ord_suffix(u32 n) {
    if (n % 100 >= 11 && n % 100 <= 13) return "th";
    if (n % 10 == 1) return "st";
    if (n % 10 == 2) return "nd";
    if (n % 10 == 3) return "rd";
    return "th";
}

static const LocalStatic *find_local_static_info(Ctx *c, u32 func_va, u32 va) {
    ctx_load_local_statics(c);
    const u64 *first = umap_get(&c->local_statics_first, func_va);
    if (!first) return NULL;
    for (size_t i = (size_t)*first; i < c->nlocal_statics && c->local_statics[i].func_va == func_va; i++) {
        if (c->local_statics[i].va == va) return &c->local_statics[i];
    }
    return NULL;
}

/* Looks up the source line for code offset `off` inside `func_va` from lines.tsv (only called on --diff CRC). */
static u32 find_func_line_at(Ctx *c, u32 func_va, u32 off) {
    if (!c->have_tabs || !c->tabs.dir) return 0;
    char *path = path_join(c->tabs.dir, "lines.tsv");
    u8 *data = NULL;
    size_t size = 0;
    if (!fs_read(path, &data, &size)) {
        free(path);
        return 0;
    }
    free(path);
    char needle[16];
    snprintf(needle, sizeof needle, "0x%08X\t", func_va);
    size_t nlen = strlen(needle);
    u32 best_line = 0, best_off = 0;
    bool have = false;
    const char *p = (const char *)data, *end = p + size;
    while (p < end) {
        const char *nl = memchr(p, '\n', (size_t)(end - p));
        const char *le = nl ? nl : end;
        if ((size_t)(le - p) > nlen && memcmp(p, needle, nlen) == 0) {
            /* columns: func_va \t offset \t line \t ... */
            const char *q = p + nlen;
            const char *t1 = memchr(q, '\t', (size_t)(le - q));
            if (t1) {
                const char *t2 = memchr(t1 + 1, '\t', (size_t)(le - (t1 + 1)));
                const char *l_end = t2 ? t2 : le;
                char obuf[32], lbuf[32];
                size_t olen = (size_t)(t1 - q), llen = (size_t)(l_end - (t1 + 1));
                if (olen < sizeof obuf && llen < sizeof lbuf) {
                    memcpy(obuf, q, olen);
                    obuf[olen] = 0;
                    memcpy(lbuf, t1 + 1, llen);
                    lbuf[llen] = 0;
                    u32 loff = 0, lnum = 0;
                    if (str_parse_u32(obuf, &loff) && str_parse_u32(lbuf, &lnum) && loff <= off &&
                        (!have || loff >= best_off)) {
                        best_off = loff;
                        best_line = lnum;
                        have = true;
                    }
                }
            }
        }
        p = nl ? nl + 1 : end;
    }
    free(data);
    return best_line;
}

typedef struct {
    const char *our_sym;
    char *local_name;
    u32 our_scope;
    u32 target_va;
    char *target_global; /* from globals.tsv (e.g. "$S4", "ucIgnore"), or NULL */
    bool is_guard;
    u32 our_guard_num;
    u32 target_guard_num;
    bool has_target_guard;
    u32 solved_scope;
    char *solved_sym;
    U32Vec reloc_idxs;
} LocalSymGroup;

static bool try_scope_assignment(const Coff *obj, int secno, char **base_names, u16 nrelocs,
                                 const LocalSymGroup *groups, size_t ngroups, const u32 *scopes,
                                 const char *const *local_names, u32 want_crc, char **built_syms) {
    char **trial = xmalloc((nrelocs ? nrelocs : 1) * sizeof *trial);
    for (u16 i = 0; i < nrelocs; i++) trial[i] = base_names[i];
    char **tmp = xcalloc(ngroups ? ngroups : 1, sizeof *tmp);
    for (size_t g = 0; g < ngroups; g++) {
        const char *ln = local_names && local_names[g] ? local_names[g] : groups[g].local_name;
        if (scopes[g] != groups[g].our_scope || strcmp(ln, groups[g].local_name) != 0) {
            tmp[g] = rebuild_local_static_sym(groups[g].our_sym, ln, scopes[g]);
            if (!tmp[g]) {
                for (size_t k = 0; k <= g; k++) free(tmp[k]);
                free(tmp);
                free(trial);
                return false;
            }
            for (size_t r = 0; r < groups[g].reloc_idxs.len; r++) trial[groups[g].reloc_idxs.data[r]] = tmp[g];
        }
    }
    u32 got = contrib_reloc_crc(obj, secno, (const char *const *)trial);
    free(trial);
    if (got == want_crc) {
        for (size_t g = 0; g < ngroups; g++) built_syms[g] = tmp[g];
        free(tmp);
        return true;
    }
    for (size_t g = 0; g < ngroups; g++) free(tmp[g]);
    free(tmp);
    return false;
}

/* Prints which relocations differ between our section and the target (symbol name, offset, type, or addend) when
 * a byte-equal function has a contribution CRC mismatch. */
static void print_crc_diagnostics(Ctx *c, const Coff *obj, const FuncResult *f, const PdbContrib *pc,
                                  const u8 *theirs, u32 tcode, u32 tlen, u32 our_dcrc, u32 our_rcrc) {
    const CoffSection *sec = &obj->sections[f->section - 1];
    if (our_dcrc != pc->data_crc) {
        printf("  CRC data mismatch (ours 0x%08X, target 0x%08X): stored addends in relocated fields:\n", our_dcrc,
               pc->data_crc);
        for (u16 i = 0; i < sec->nrelocs; i++) {
            const CoffReloc *r = &sec->relocs[i];
            if (r->offset + 4 > sec->raw_size) continue;
            u32 addend = rd32(sec->data + r->offset);
            if (!addend) continue;
            const CoffSymbol *s = coff_symbol(obj, r->symbol);
            printf("    +0x%04X  %-6s  addend 0x%08X  %s\n", r->offset, coff_reloc_type_name(r->type), addend,
                   s ? s->name : "?");
        }
    }
    if (our_rcrc == pc->reloc_crc || !contrib_reloc_crc_comparable(obj, f->section)) return;
    printf("  CRC relocation diagnostics (ours 0x%08X, target 0x%08X):\n", our_rcrc, pc->reloc_crc);
    const char *our_start = contrib_reloc_crc_start(obj, f->section);
    if (f->pdb && *f->pdb->mangled && strcmp(our_start, f->pdb->mangled) != 0) {
        printf("    section symbol: ours %s, target %s\n", our_start, f->pdb->mangled);
    }
    TargetReloc *trels = NULL;
    size_t ntrels = 0;
    collect_target_relocs(c, f, theirs, tcode, tlen, &trels, &ntrels);
    u32 nstruct = 0;
    for (u16 i = 0; i < sec->nrelocs; i++) {
        const CoffReloc *r = &sec->relocs[i];
        bool found = false;
        for (size_t k = 0; k < ntrels; k++) {
            if (trels[k].offset == r->offset && trels[k].type == r->type) {
                found = true;
                break;
            }
        }
        if (!found) {
            const CoffSymbol *s = coff_symbol(obj, r->symbol);
            printf("    +0x%04X  %-6s  only in ours: %s\n", r->offset, coff_reloc_type_name(r->type),
                   s ? s->name : "?");
            nstruct++;
        }
    }
    for (size_t k = 0; k < ntrels; k++) {
        bool found = false;
        for (u16 i = 0; i < sec->nrelocs; i++) {
            if (sec->relocs[i].offset == trels[k].offset && sec->relocs[i].type == trels[k].type) {
                found = true;
                break;
            }
        }
        if (!found) {
            u32 field = trels[k].offset + 4 <= tlen ? rd32(theirs + trels[k].offset) : 0;
            u32 tgt = trels[k].type == COFF_REL_I386_DIR32 ? field : f->va + trels[k].offset + 4 + field;
            char *tn = name_target(c, tgt);
            printf("    +0x%04X  %-6s  only in target: %s\n", trels[k].offset, coff_reloc_type_name(trels[k].type),
                   tn);
            free(tn);
            nstruct++;
        }
    }
    free(trels);

    char **tgt_names = xcalloc(sec->nrelocs ? sec->nrelocs : 1, sizeof *tgt_names);
    U32Vec unpublic = {0};
    u32 nmismatch = 0;
    for (u16 i = 0; i < sec->nrelocs; i++) {
        const CoffReloc *r = &sec->relocs[i];
        const CoffSymbol *s = coff_symbol(obj, r->symbol);
        char *orig = contrib_reloc_original_name(c, obj, f->section, f->va, i, f->hash_ours, f->hash_theirs,
                                                 f->pch_hash_ours, f->pch_hash_theirs);
        const char *our_name = orig ? orig : (s ? s->name : "");
        u32 addend = r->offset + 4 <= sec->raw_size ? rd32(sec->data + r->offset) : 0;
        u32 field = r->offset + 4 <= tlen ? rd32(theirs + r->offset) : 0;
        u32 target_raw = r->type == COFF_REL_I386_DIR32 ? field - addend : f->va + r->offset + 4 + field - addend;
        u32 followed = pdbtab_follow_thunks(&c->tabs, target_raw);
        const PdbPublic *pub_raw = NULL, *pub_fol = NULL;
        bool ok = public_at_matches(&c->tabs, target_raw, our_name, &pub_raw) ||
                  (followed != target_raw && public_at_matches(&c->tabs, followed, our_name, &pub_fol));
        if (!ok && followed != target_raw && !pub_fol) public_at_matches(&c->tabs, followed, our_name, &pub_fol);
        if (ok) {
            tgt_names[i] = xstrdup(our_name);
        } else {
            const PdbPublic *tpub = r->type == COFF_REL_I386_REL32 ? (pub_fol ? pub_fol : pub_raw)
                                                                   : (pub_raw ? pub_raw : pub_fol);
            if (tpub) {
                printf("    +0x%04X  %-6s  ours %s, target %s\n", r->offset, coff_reloc_type_name(r->type), our_name,
                       tpub->name);
                tgt_names[i] = xstrdup(tpub->name);
                nmismatch++;
            } else {
                tgt_names[i] = xstrdup(our_name);
                vec_push(&unpublic, i);
            }
        }
        free(orig);
    }
    u32 model_crc = contrib_reloc_crc(obj, f->section, (const char *const *)tgt_names);
    /* When a VA has multiple publics (e.g. oldnames.lib aliases __imp___wcsicmp / __imp__wcsicmp at one IAT slot),
     * try each alternate public at a single relocation (or all of one symbol's relocations at once) to see if it
     * reproduces the target's relocation CRC. */
    if (model_crc != pc->reloc_crc) {
        for (u16 i = 0; i < sec->nrelocs && model_crc != pc->reloc_crc; i++) {
            const CoffReloc *r = &sec->relocs[i];
            u32 addend = r->offset + 4 <= sec->raw_size ? rd32(sec->data + r->offset) : 0;
            u32 field = r->offset + 4 <= tlen ? rd32(theirs + r->offset) : 0;
            u32 target_raw = r->type == COFF_REL_I386_DIR32 ? field - addend : f->va + r->offset + 4 + field - addend;
            u32 followed = pdbtab_follow_thunks(&c->tabs, target_raw);
            u32 vas[2] = {target_raw, followed != target_raw ? followed : 0};
            for (int v = 0; v < 2 && vas[v] && model_crc != pc->reloc_crc; v++) {
                size_t lo, hi;
                publics_at_range(&c->tabs, vas[v], &lo, &hi);
                if (hi - lo < 2) continue;
                char *saved_name = tgt_names[i];
                for (size_t pi = lo; pi < hi; pi++) {
                    const char *alt = c->tabs.publics[pi].name;
                    if (strcmp(alt, saved_name) == 0) continue;
                    /* replace every relocation using this same symbol with `alt` */
                    char **trial = xmalloc((sec->nrelocs ? sec->nrelocs : 1) * sizeof *trial);
                    u32 nrep = 0;
                    for (u16 j = 0; j < sec->nrelocs; j++) {
                        if (strcmp(tgt_names[j], saved_name) == 0) {
                            trial[j] = (char *)alt;
                            nrep++;
                        } else {
                            trial[j] = tgt_names[j];
                        }
                    }
                    u32 tcrc = contrib_reloc_crc(obj, f->section, (const char *const *)trial);
                    free(trial);
                    if (tcrc == pc->reloc_crc) {
                        for (u16 j = 0; j < sec->nrelocs; j++) {
                            if (strcmp(tgt_names[j], saved_name) != 0) continue;
                            printf("    +0x%04X  %-6s  ours %s, target %s (alias at 0x%08X)\n", sec->relocs[j].offset,
                                   coff_reloc_type_name(sec->relocs[j].type), saved_name, alt, vas[v]);
                            if (j != i) {
                                free(tgt_names[j]);
                                tgt_names[j] = xstrdup(alt);
                            }
                        }
                        free(saved_name);
                        tgt_names[i] = xstrdup(alt);
                        nmismatch += nrep;
                        model_crc = tcrc;
                        break;
                    }
                }
            }
        }
    }
    if (nmismatch && model_crc == pc->reloc_crc) {
        printf("    (replacing %u relocation name%s above gives the target's relocation CRC 0x%08X)\n", nmismatch,
               nmismatch == 1 ? "" : "s", pc->reloc_crc);
    } else if (unpublic.len) {
        /* Group function-local static symbols in unpublic so we can decode scopes and solve the target's
         * relocation CRC for scope ordinals and $S<n> guard numbers. */
        VEC(LocalSymGroup) lgroups = {0};
        for (size_t k = 0; k < unpublic.len; k++) {
            u16 i = (u16)unpublic.data[k];
            const CoffReloc *r = &sec->relocs[i];
            const CoffSymbol *s = coff_symbol(obj, r->symbol);
            if (!s) continue;
            char *lname = NULL;
            u32 lscope = 0;
            if (!parse_local_static(s->name, &lname, &lscope)) continue;
            size_t found = lgroups.len;
            for (size_t g = 0; g < lgroups.len; g++) {
                if (strcmp(lgroups.data[g].our_sym, s->name) == 0) {
                    found = g;
                    break;
                }
            }
            if (found == lgroups.len) {
                LocalSymGroup *gr = vec_push_zero(&lgroups);
                gr->our_sym = s->name;
                gr->local_name = lname;
                gr->our_scope = lscope;
                gr->solved_scope = lscope;
                u32 addend = r->offset + 4 <= sec->raw_size ? rd32(sec->data + r->offset) : 0;
                u32 field = r->offset + 4 <= tlen ? rd32(theirs + r->offset) : 0;
                gr->target_va = r->type == COFF_REL_I386_DIR32 ? field - addend : f->va + r->offset + 4 + field - addend;
                const PdbGlobal *pg = pdbtab_global_at(&c->tabs, gr->target_va);
                if (pg && *pg->name) gr->target_global = xstrdup(pg->name);
                gr->is_guard = is_guard_local(lname, &gr->our_guard_num);
                if (gr->is_guard && gr->target_global) {
                    gr->has_target_guard = is_guard_local(gr->target_global, &gr->target_guard_num);
                }
            } else {
                free(lname);
            }
            vec_push(&lgroups.data[found].reloc_idxs, i);
        }

        bool solved = false;
        if (lgroups.len > 0) {
            size_t ng = lgroups.len;
            u32 *cand_scopes = xmalloc(ng * sizeof *cand_scopes);
            const char **cand_names = xmalloc(ng * sizeof *cand_names);
            char **built = xcalloc(ng, sizeof *built);
            for (size_t g = 0; g < ng; g++) {
                cand_scopes[g] = lgroups.data[g].our_scope;
                cand_names[g] = lgroups.data[g].has_target_guard ? lgroups.data[g].target_global
                                                                 : lgroups.data[g].local_name;
            }
            /* 1. Try guard name substitution alone ($S1 -> $S4 with same scopes). */
            solved = try_scope_assignment(obj, f->section, tgt_names, sec->nrelocs, lgroups.data, ng, cand_scopes,
                                          cand_names, pc->reloc_crc, built);
            /* 2. Single-point shift: every local static from index p onward shifted by delta in [-32..+64]. */
            for (size_t p = 0; !solved && p < ng; p++) {
                for (int d = -32; !solved && d <= 64; d++) {
                    if (d == 0) continue;
                    bool valid = true;
                    for (size_t g = 0; g < ng; g++) {
                        int s = (int)lgroups.data[g].our_scope + (g >= p ? d : 0);
                        if (s < 1) {
                            valid = false;
                            break;
                        }
                        cand_scopes[g] = (u32)s;
                    }
                    if (valid) {
                        solved = try_scope_assignment(obj, f->section, tgt_names, sec->nrelocs, lgroups.data, ng,
                                                      cand_scopes, cand_names, pc->reloc_crc, built);
                    }
                }
            }
            /* 3. Single local static scope in [1..512]. */
            for (size_t p = 0; !solved && p < ng; p++) {
                for (size_t g = 0; g < ng; g++) cand_scopes[g] = lgroups.data[g].our_scope;
                for (u32 s = 1; !solved && s <= 512; s++) {
                    if (s == lgroups.data[p].our_scope) continue;
                    cand_scopes[p] = s;
                    solved = try_scope_assignment(obj, f->section, tgt_names, sec->nrelocs, lgroups.data, ng,
                                                  cand_scopes, cand_names, pc->reloc_crc, built);
                }
            }
            /* 4. Two local statics: independent search around ours. */
            if (!solved && ng == 2) {
                for (int d0 = -16; !solved && d0 <= 48; d0++) {
                    int s0 = (int)lgroups.data[0].our_scope + d0;
                    if (s0 < 1) continue;
                    cand_scopes[0] = (u32)s0;
                    for (int d1 = -16; !solved && d1 <= 64; d1++) {
                        int s1 = (int)lgroups.data[1].our_scope + d1;
                        if (s1 < 1) continue;
                        cand_scopes[1] = (u32)s1;
                        solved = try_scope_assignment(obj, f->section, tgt_names, sec->nrelocs, lgroups.data, ng,
                                                      cand_scopes, cand_names, pc->reloc_crc, built);
                    }
                }
            }
            if (solved) {
                for (size_t g = 0; g < ng; g++) {
                    lgroups.data[g].solved_scope = cand_scopes[g];
                    lgroups.data[g].solved_sym = built[g];
                }
            }
            free(cand_scopes);
            free(cand_names);
            free(built);
        }

        if (solved) {
            u32 nrep = 0;
            int prev_delta = 0;
            bool have_prev_delta = false;
            for (size_t g = 0; g < lgroups.len; g++) {
                const LocalSymGroup *gr = &lgroups.data[g];
                if (!gr->solved_sym) {
                    if (!gr->is_guard) {
                        prev_delta = 0;
                        have_prev_delta = true;
                    }
                    continue;
                }
                for (size_t ri = 0; ri < gr->reloc_idxs.len; ri++) {
                    const CoffReloc *r = &sec->relocs[gr->reloc_idxs.data[ri]];
                    printf("    +0x%04X  %-6s  ours %s (scope %u / 0x%X), target %s (scope %u / 0x%X)\n", r->offset,
                           coff_reloc_type_name(r->type), gr->our_sym, gr->our_scope, gr->our_scope, gr->solved_sym,
                           gr->solved_scope, gr->solved_scope);
                    nrep++;
                }
                if (gr->is_guard && gr->has_target_guard && gr->target_guard_num != gr->our_guard_num) {
                    int gd = (int)gr->target_guard_num - (int)gr->our_guard_num;
                    printf("      guard %s -> %s (0x%08X): the target has %d %s function-local static guard%s earlier "
                           "in the translation unit\n",
                           gr->local_name, gr->target_global, gr->target_va, gd > 0 ? gd : -gd,
                           gd > 0 ? "more" : "fewer", (gd == 1 || gd == -1) ? "" : "s");
                }
                if (gr->solved_scope != gr->our_scope) {
                    int delta = (int)gr->solved_scope - (int)gr->our_scope;
                    const LocalStatic *ls = find_local_static_info(c, f->va, gr->target_va);
                    StrBuf desc = {0};
                    if (ls) {
                        sb_printf(&desc, "the %u%s %s static (0x%08X", ls->ordinal, ord_suffix(ls->ordinal), ls->name,
                                  gr->target_va);
                        if (ls->block_len || ls->block_start) {
                            u32 bline = find_func_line_at(c, f->va, ls->block_start);
                            sb_printf(&desc, ", block +0x%04X..+0x%04X, depth %u", ls->block_start,
                                      ls->block_start + ls->block_len, ls->depth);
                            if (bline) sb_printf(&desc, ", line %u", bline);
                        }
                        sb_putc(&desc, ')');
                    } else {
                        sb_printf(&desc, "%s static (0x%08X)", gr->local_name, gr->target_va);
                    }
                    printf("      %s is in scope 0x%X (%u) in the target, 0x%X (%u) in ours: the target has %d %s "
                           "scope%s before it",
                           sb_cstr(&desc), gr->solved_scope, gr->solved_scope, gr->our_scope, gr->our_scope,
                           delta > 0 ? delta : -delta, delta > 0 ? "more" : "fewer",
                           (delta == 1 || delta == -1) ? "" : "s");
                    if (have_prev_delta && delta != prev_delta) {
                        int step = delta - prev_delta;
                        printf(" (%+d since the previous local static)", step);
                    }
                    printf("\n");
                    sb_free(&desc);
                    if (!gr->is_guard) {
                        prev_delta = delta;
                        have_prev_delta = true;
                    }
                }
            }
            printf("    (replacing %u relocation name%s above gives the target's relocation CRC 0x%08X)\n", nrep,
                   nrep == 1 ? "" : "s", pc->reloc_crc);
        } else {
            printf("    non-public relocation%s (static/local names not in publics.tsv):\n",
                   unpublic.len == 1 ? "" : "s");
            for (size_t k = 0; k < unpublic.len; k++) {
                u16 i = (u16)unpublic.data[k];
                const CoffReloc *r = &sec->relocs[i];
                const CoffSymbol *s = coff_symbol(obj, r->symbol);
                u32 addend = r->offset + 4 <= sec->raw_size ? rd32(sec->data + r->offset) : 0;
                u32 field = r->offset + 4 <= tlen ? rd32(theirs + r->offset) : 0;
                u32 target_raw = r->type == COFF_REL_I386_DIR32 ? field - addend : f->va + r->offset + 4 + field - addend;
                char *tn = target_raw >= f->va && target_raw < f->va + tlen ? xprintf("+0x%X", target_raw - f->va)
                                                                            : name_target(c, target_raw);
                char *lname = NULL;
                u32 lscope = 0;
                if (s && parse_local_static(s->name, &lname, &lscope)) {
                    const LocalStatic *ls = find_local_static_info(c, f->va, target_raw);
                    StrBuf extra = {0};
                    sb_printf(&extra, " [scope %u / 0x%X", lscope, lscope);
                    if (ls) {
                        sb_printf(&extra, "; %u%s %s", ls->ordinal, ord_suffix(ls->ordinal), ls->name);
                        if (ls->block_len || ls->block_start) {
                            u32 bline = find_func_line_at(c, f->va, ls->block_start);
                            sb_printf(&extra, ", block +0x%04X..+0x%04X", ls->block_start,
                                      ls->block_start + ls->block_len);
                            if (bline) sb_printf(&extra, ", line %u", bline);
                        }
                    }
                    sb_putc(&extra, ']');
                    printf("    +0x%04X  %-6s  ours %s, target %s (0x%08X)%s\n", r->offset,
                           coff_reloc_type_name(r->type), s->name, tn, target_raw, sb_cstr(&extra));
                    sb_free(&extra);
                    free(lname);
                } else {
                    printf("    +0x%04X  %-6s  ours %s, target %s (0x%08X)\n", r->offset,
                           coff_reloc_type_name(r->type), s ? s->name : "?", tn, target_raw);
                }
                free(tn);
            }
        }
        for (size_t g = 0; g < lgroups.len; g++) {
            free(lgroups.data[g].local_name);
            free(lgroups.data[g].target_global);
            free(lgroups.data[g].solved_sym);
            vec_free(&lgroups.data[g].reloc_idxs);
        }
        vec_free(&lgroups);
    } else if (!nmismatch && !nstruct) {
        printf("    (every relocation offset, type and public name matches; relocation order may differ)\n");
    }
    for (u16 i = 0; i < sec->nrelocs; i++) free(tgt_names[i]);
    free(tgt_names);
    vec_free(&unpublic);
}

static bool parse_linevar_mov_reg(const char *text, char *reg_out, size_t cap) {
    if (!strstr(text, "__LINE__Var") || !str_prefix(text, "mov ")) return false;
    const char *p = text + 4;
    while (*p == ' ') p++;
    const char *comma = strchr(p, ',');
    if (!comma || comma == p || (size_t)(comma - p) >= cap) return false;
    size_t n = (size_t)(comma - p);
    memcpy(reg_out, p, n);
    reg_out[n] = 0;
    return true;
}

static bool parse_add_reg_imm(const char *text, const char *reg, i32 *imm_out) {
    if (!str_prefix(text, "add ")) return false;
    const char *p = text + 4;
    while (*p == ' ') p++;
    size_t rlen = strlen(reg);
    if (strncmp(p, reg, rlen) != 0 || p[rlen] != ',') return false;
    p += rlen + 1;
    while (*p == ' ') p++;
    char *end = NULL;
    long v = strtol(p, &end, 0);
    if (end == p) return false;
    while (*end == ' ') end++;
    if (*end && *end != ';') return false;
    *imm_out = (i32)v;
    return true;
}

/* Prints line deltas ("ours line L1, the target's line L2 (delta D)") when an `add reg, imm` line constant after a
 * __LINE__Var load differs between ours and the target. */
static void print_line_delta_diagnostics(Ctx *c, const Coff *obj, const FuncResult *f, const LineList *lo,
                                         const LineList *lt, const PairList *pairs) {
    i32 base_ours = f->pdb && f->pdb->line ? (i32)f->pdb->line : 0;
    i32 base_target = base_ours;
    bool have_base = base_target != 0;
    for (size_t i = 0; i < f->nrelocs; i++) {
        const RelocCheck *rc = &f->relocs[i];
        if (!str_prefix(rc->sym, "?__LINE__Var@")) continue;
        const CoffSymbol *sym = coff_symbol(obj, rc->sym_index);
        if (sym && sym->section > 0 && sym->section <= obj->nsections) {
            const CoffSection *dsec = &obj->sections[sym->section - 1];
            if (dsec->data && sym->value + 4 <= dsec->raw_size) {
                base_ours = (i32)rd32(dsec->data + sym->value);
                have_base = true;
            }
        }
        u32 tval = 0;
        if (rc->target && pe_read_u32(&c->pe, rc->target, &tval)) {
            base_target = (i32)tval;
            have_base = true;
        }
        break;
    }
    if (!have_base) return;
    char cur_reg[16] = "";
    int since_load = 0;
    for (size_t i = 0; i < pairs->len; i++) {
        const Line *a = pairs->data[i].a >= 0 ? &lo->data[pairs->data[i].a] : NULL;
        const Line *b = pairs->data[i].b >= 0 ? &lt->data[pairs->data[i].b] : NULL;
        char reg[16];
        if (a && parse_linevar_mov_reg(sb_cstr(&a->text), reg, sizeof reg)) {
            snprintf(cur_reg, sizeof cur_reg, "%s", reg);
            since_load = 0;
            continue;
        }
        if (b && parse_linevar_mov_reg(sb_cstr(&b->text), reg, sizeof reg)) {
            snprintf(cur_reg, sizeof cur_reg, "%s", reg);
            since_load = 0;
            continue;
        }
        if (!cur_reg[0]) continue;
        bool same = a && b && a->key == b->key && !a->bad;
        if (same) {
            if (++since_load > 4) cur_reg[0] = 0;
            continue;
        }
        /* Inspect this contiguous mismatch run for differing `add <cur_reg>, <imm>` line offsets. */
        size_t j = i;
        bool has_our_add = false, has_tgt_add = false;
        i32 imm_ours = 0, imm_tgt = 0;
        u32 report_off = a ? a->off : (b ? b->off : 0);
        while (j < pairs->len) {
            const Line *la = pairs->data[j].a >= 0 ? &lo->data[pairs->data[j].a] : NULL;
            const Line *lb = pairs->data[j].b >= 0 ? &lt->data[pairs->data[j].b] : NULL;
            if (la && lb && la->key == lb->key && !la->bad) break;
            i32 v = 0;
            if (!has_our_add && la && parse_add_reg_imm(sb_cstr(&la->text), cur_reg, &v)) {
                has_our_add = true;
                imm_ours = v;
                report_off = la->off;
            }
            if (!has_tgt_add && lb && parse_add_reg_imm(sb_cstr(&lb->text), cur_reg, &v)) {
                has_tgt_add = true;
                imm_tgt = v;
                if (!has_our_add) report_off = lb->off;
            }
            j++;
        }
        if (has_our_add || has_tgt_add) {
            i32 l1 = base_ours + (has_our_add ? imm_ours : 0);
            i32 l2 = base_target + (has_tgt_add ? imm_tgt : 0);
            if (l1 != l2 || imm_ours != imm_tgt) {
                printf("  __LINE__ at +0x%04X (add %s, 0x%X vs 0x%X): ours line %d, the target's line %d (delta %+d)\n",
                       report_off, cur_reg, (u32)(has_our_add ? imm_ours : 0), (u32)(has_tgt_add ? imm_tgt : 0), l1, l2,
                       l2 - l1);
            }
            cur_reg[0] = 0;
        } else if (++since_load > 4) {
            cur_reg[0] = 0;
        }
        i = j > i ? j - 1 : i;
    }
}

bool view_diff(Ctx *c, const Coff *obj, const FuncResult *f) {
    if (f->status == ST_MISSING) {
        printf("%s is MISSING from the object: the target's code follows\n", f->name);
        return view_disasm(c, f->va, 0);
    }
    if (!f->pdb) return err_set("%s is not in the PDB (EXTRA): nothing to compare with", f->name);
    const CoffSection *sec = &obj->sections[f->section - 1];
    const u8 *ours = sec->data + f->sec_offset;
    u32 olen = f->length, ocode = func_code_length_ours(obj, f);
    u32 tlen = f->expected, tcode = func_code_length_target(c, f);
    const u8 *theirs = pe_va_ptr(&c->pe, f->va, tlen);
    if (!theirs) return err_set("0x%08X+0x%X is not file-backed in the target", f->va, tlen);
    u8 *omask = xcalloc(olen ? olen : 1, 1), *tmask = xcalloc(tlen ? tlen : 1, 1);
    for (size_t i = 0; i < f->nrelocs; i++) {
        for (u32 k = 0; k < 4 && f->relocs[i].offset + k < olen; k++) omask[f->relocs[i].offset + k] = 1;
    }
    u32 rva = f->va - c->pe.image_base;
    for (size_t k = pe_reloc_lower_bound(&c->relocs, rva); k < c->relocs.count && c->relocs.rvas[k] < rva + tlen; k++) {
        for (u32 b = 0; b < 4 && c->relocs.rvas[k] - rva + b < tlen; b++) tmask[c->relocs.rvas[k] - rva + b] = 1;
    }
    /* rel32 fields of our relocations are masked; so are the target's branch displacements at the same place
     * (they point at the ILT, ours at nothing yet) */
    for (size_t i = 0; i < f->nrelocs; i++) {
        if (f->relocs[i].type != COFF_REL_I386_REL32) continue;
        for (u32 k = 0; k < 4 && f->relocs[i].offset + k < tlen; k++) tmask[f->relocs[i].offset + k] = 1;
    }
    LineList lo = {0}, lt = {0};
    decode(c, ours, omask, ocode, olen, f->va, &lo);
    decode(c, theirs, tmask, tcode, tlen, f->va, &lt);
    for (size_t i = 0; i < lo.len; i++) name_our_line(c, &lo.data[i], f, obj, ours, f->va);
    for (size_t i = 0; i < lt.len; i++) name_target_line(c, &lt.data[i], theirs, f->va, f->va, tlen);
    PairList pairs = {0};
    align(&lo, &lt, &pairs);
    printf("%s  0x%08X  %s%s%s\n", status_name(f->status), f->va, f->name, f->detail ? "  " : "",
           f->detail ? f->detail : "");
    const PdbContrib *pc = pdbtab_contrib_at(&c->tabs, f->va);
    u32 dcrc = 0, rcrc = 0;
    bool have_crc = pc && pc->has_crc && f->sec_offset == 0 && f->length == sec->raw_size;
    if (have_crc) {
        dcrc = contrib_data_crc(sec->data, sec->raw_size);
        rcrc = contrib_reloc_crc_original_ex(c, obj, f->section, f->va, f->hash_ours, f->hash_theirs, f->pch_hash_ours,
                                             f->pch_hash_theirs);
        char dt[48] = " (the same)", rt[120] = " (the same)";
        if (dcrc != pc->data_crc) snprintf(dt, sizeof dt, " (the target's 0x%08X)", pc->data_crc);
        if (rcrc != pc->reloc_crc) {
            snprintf(rt, sizeof rt, " (the target's 0x%08X%s)", pc->reloc_crc,
                     contrib_reloc_crc_comparable(obj, f->section)
                         ? ""
                         : "; not compared: the object stores no relocation CRC that the model gives");
        }
        printf("  contribution CRCs: data 0x%08X%s, relocations 0x%08X%s\n", dcrc, dt, rcrc, rt);
    }
    printf("  %-62s | %s\n", "ours", "target");
    u32 marked = 0;
    for (size_t i = 0; i < pairs.len; i++) {
        const Line *a = pairs.data[i].a >= 0 ? &lo.data[pairs.data[i].a] : NULL;
        const Line *b = pairs.data[i].b >= 0 ? &lt.data[pairs.data[i].b] : NULL;
        bool same = a && b && a->key == b->key && !a->bad;
        char left[80] = "";
        if (a) snprintf(left, sizeof left, "+%04X %s", a->off, sb_cstr(&a->text));
        if (b) {
            printf("%c %-62.62s | +%04X %s\n", same ? ' ' : (a && a->bad && a->key == b->key ? '?' : '*'), left, b->off,
                   sb_cstr(&b->text));
        } else {
            printf("%c %-62.62s | \n", same ? ' ' : '*', left);
        }
        marked += !same;
    }
    printf("%u of %zu lines differ\n", marked, pairs.len);
    for (size_t i = 0; i < f->nrelocs; i++) {
        const RelocCheck *rc = &f->relocs[i];
        if (rc->state == REF_OK) continue;
        printf("  %s %s\n", rc->state == REF_WRONG ? "WRONG     " : "UNRESOLVED", rc->detail ? rc->detail : "");
    }
    if (marked > 0) print_line_delta_diagnostics(c, obj, f, &lo, &lt, &pairs);
    if (have_crc && (f->status == ST_CRC || (marked == 0 && (dcrc != pc->data_crc || rcrc != pc->reloc_crc)) ||
                     (f->temp_slots > 0 && rcrc != pc->reloc_crc))) {
        print_crc_diagnostics(c, obj, f, pc, theirs, tcode, tlen, marked == 0 ? dcrc : pc->data_crc, rcrc);
    }
    vec_free(&pairs);
    lines_free(&lo);
    lines_free(&lt);
    free(omask);
    free(tmask);
    return true;
}

bool view_diff_all(Ctx *c, const Coff *obj, const UnitResult *r, u32 *shown) {
    u32 n = 0;
    for (size_t i = 0; i < r->nfuncs; i++) {
        const FuncResult *f = &r->funcs[i];
        if (f->status == ST_MATCH) continue;
        if (n++) printf("\n");
        if (!f->pdb) {
            printf("EXTRA  -  %s  (not in the PDB: nothing to compare with)\n", f->name);
            continue;
        }
        if (!view_diff(c, obj, f)) {
            if (shown) *shown = n;
            return false;
        }
    }
    if (shown) *shown = n;
    return true;
}
