/* Names of target addresses, the --disasm and --diff listings, instruction-level similarity (match.h). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "match.h"

static u32 rd32(const u8 *p) { return (u32)p[0] | (u32)p[1] << 8 | (u32)p[2] << 16 | (u32)p[3] << 24; }

/* ---- names ----------------------------------------------------------------------------------------------------- */

/* A printable C string at va (at least 3 characters), quoted and shortened; NULL if there is none. */
static char *string_at(Ctx *c, u32 va) {
    const PeSection *s = pe_section_at(&c->pe, va - c->pe.image_base);
    if (!s || (s->characteristics & PE_SCN_CODE)) return NULL;
    const char *str = pe_rva_cstr(&c->pe, va - c->pe.image_base);
    if (!str) return NULL;
    size_t n = strlen(str);
    if (n < 3) return NULL;
    for (size_t i = 0; i < n; i++) {
        unsigned char ch = (unsigned char)str[i];
        if ((ch < 0x20 && ch != '\n' && ch != '\t' && ch != '\r') || ch >= 0x7F) return NULL;
    }
    StrBuf sb = {0};
    sb_putc(&sb, '"');
    for (size_t i = 0; i < n && i < 48; i++) {
        char ch = str[i];
        if (ch == '\n') {
            sb_puts(&sb, "\\n");
        } else if (ch == '\t') {
            sb_puts(&sb, "\\t");
        } else if (ch == '\r') {
            sb_puts(&sb, "\\r");
        } else if (ch == '"') {
            sb_puts(&sb, "\\\"");
        } else {
            sb_putc(&sb, ch);
        }
    }
    sb_puts(&sb, n > 48 ? "\"..." : "\"");
    return sb_detach(&sb);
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
                char *s = string_at(c, va);
                if (s) return s;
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
    char text[200];
    bool bad;  /* a referent of ours that is wrong or unresolved */
    bool data; /* not decoded: one byte, or a data row */
} Line;

typedef VEC(Line) LineList;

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
            snprintf(l->text, sizeof l->text, "%-7s %s", insn.mnemonic, insn.operands);
        } else {
            l->size = 1;
            l->data = true;
            snprintf(l->text, sizeof l->text, "db      %02X", p[at]);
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
        snprintf(l->text, sizeof l->text, "db      %s", hex);
        l->key = fnv(p + at, mask ? mask + at : NULL, l->size);
        at += l->size;
    }
}

static void append(Line *l, const char *s) {
    size_t n = strlen(l->text);
    snprintf(l->text + n, sizeof l->text - n, "%s", s);
}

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
        char buf[220];
        if (to >= fstart && to < fstart + flen) {
            snprintf(buf, sizeof buf, "%-7s +0x%X", insn.mnemonic, to - fstart);
        } else {
            char *n = name_target(c, to);
            snprintf(buf, sizeof buf, "%-7s %s", insn.mnemonic, n);
            free(n);
        }
        snprintf(l->text, sizeof l->text, "%s", buf);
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
        free(n);
    }
}

/* A short name for one of our symbols: undecorated, or the quoted text of a string literal of the object. */
static char *short_symbol(const Coff *obj, u32 index) {
    const CoffSymbol *s = coff_symbol(obj, index);
    if (!s) return xstrdup("?");
    if ((str_prefix(s->name, "??_C@") || str_prefix(s->name, "$SG")) && s->section > 0 && s->section <= obj->nsections) {
        const CoffSection *sec = &obj->sections[s->section - 1];
        if (sec->data && s->value < sec->raw_size && (str_prefix(s->name, "??_C@_0") || str_prefix(s->name, "$SG"))) {
            const char *str = (const char *)sec->data + s->value;
            size_t max = sec->raw_size - s->value, n = 0;
            while (n < max && str[n] && n < 48) n++;
            return xprintf("\"%.*s\"%s", (int)n, str, n == 48 ? "..." : "");
        }
        return xstrdup("string");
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
            snprintf(l->text, sizeof l->text, "%-7s +0x%X", insn.mnemonic, to);
        }
        return;
    }
    for (int k = 0; k < n; k++) {
        const RelocCheck *rc = in[k];
        if (rc->state != REF_OK) l->bad = true;
        char *s = short_symbol(obj, rc->sym_index);
        bool label = rc->has_ours && rc->ours >= f->va && rc->ours < f->va + f->length;
        char *what = label ? xprintf("+0x%X", rc->ours - f->va) : xstrdup(s);
        Insn insn;
        if (!l->data && rc->type == COFF_REL_I386_REL32 && dis_one(c->dis, p + l->off, l->size, va + l->off, &insn) &&
            is_branch(insn.mnemonic)) {
            snprintf(l->text, sizeof l->text, "%-7s %s", insn.mnemonic, what);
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
    vec_free(&la);
    vec_free(&lb);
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
        printf("  %08X  +%04X  %-24s %s\n", va + l->off, l->off, l->data ? "" : hex, l->text);
    }
    free(mask);
    vec_free(&lines);
    return true;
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
    if (pc && pc->has_crc && f->sec_offset == 0 && f->length == sec->raw_size) {
        u32 d = contrib_data_crc(sec->data, sec->raw_size),
            r = contrib_reloc_crc_original(c, obj, f->section, f->va, f->hash_ours, f->hash_theirs);
        char dt[48] = " (the same)", rt[120] = " (the same)";
        if (d != pc->data_crc) snprintf(dt, sizeof dt, " (the target's 0x%08X)", pc->data_crc);
        if (r != pc->reloc_crc) {
            snprintf(rt, sizeof rt, " (the target's 0x%08X%s)", pc->reloc_crc,
                     contrib_reloc_crc_comparable(obj, f->section)
                         ? ""
                         : "; not compared: the object stores no relocation CRC that the model gives");
        }
        printf("  contribution CRCs: data 0x%08X%s, relocations 0x%08X%s\n", d, dt, r, rt);
    }
    printf("  %-62s | %s\n", "ours", "target");
    u32 marked = 0;
    for (size_t i = 0; i < pairs.len; i++) {
        const Line *a = pairs.data[i].a >= 0 ? &lo.data[pairs.data[i].a] : NULL;
        const Line *b = pairs.data[i].b >= 0 ? &lt.data[pairs.data[i].b] : NULL;
        bool same = a && b && a->key == b->key && !a->bad;
        char left[80] = "", right[80] = "";
        if (a) snprintf(left, sizeof left, "+%04X %s", a->off, a->text);
        if (b) snprintf(right, sizeof right, "+%04X %s", b->off, b->text);
        printf("%c %-62.62s | %s\n", same ? ' ' : (a && a->bad && a->key == (b ? b->key : 0) ? '?' : '*'), left,
               right);
        marked += !same;
    }
    printf("%u of %zu lines differ\n", marked, pairs.len);
    for (size_t i = 0; i < f->nrelocs; i++) {
        const RelocCheck *rc = &f->relocs[i];
        if (rc->state == REF_OK) continue;
        printf("  %s %s\n", rc->state == REF_WRONG ? "WRONG     " : "UNRESOLVED", rc->detail ? rc->detail : "");
    }
    vec_free(&pairs);
    vec_free(&lo);
    vec_free(&lt);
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
