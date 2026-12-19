/* COFF object reader (coff.h). Every read of the file is bounds-checked. */
#include <stdlib.h>
#include <string.h>

#include "sev2/coff.h"
#include "sev2/fs.h"

static u16 rd16(const u8 *p) { return (u16)(p[0] | p[1] << 8); }
static u32 rd32(const u8 *p) { return (u32)p[0] | (u32)p[1] << 8 | (u32)p[2] << 16 | (u32)p[3] << 24; }

static bool in_file(const Coff *c, u64 offset, u64 n) { return offset <= c->size && n <= c->size - offset; }

/* {D1BAA1C7-BAEE-4BA9-AF20-FAF66AA4DCB8}, as stored in an ANON_OBJECT_HEADER_BIGOBJ */
static const u8 BIGOBJ_CLASS[16] = {0xC7, 0xA1, 0xBA, 0xD1, 0xEE, 0xBA, 0xA9, 0x4B,
                                    0xAF, 0x20, 0xFA, 0xF6, 0x6A, 0xA4, 0xDC, 0xB8};

/* A string-table string at offset, or NULL. */
static const char *strtab_at(const Coff *c, u32 offset) {
    if (offset < 4 || offset >= c->strtab_size) return NULL;
    const char *s = (const char *)c->strtab + offset;
    return memchr(s, 0, c->strtab_size - offset) ? s : NULL;
}

/* "/123" (decimal) or "//BASE64" (six base-64 digits) to a string-table offset */
static bool long_name_offset(const char *name, u32 *offset) {
    u64 v = 0;
    if (name[1] == '/') {
        static const char digits[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
        for (const char *p = name + 2; *p; p++) {
            const char *d = strchr(digits, *p);
            if (!d) return false;
            v = v * 64 + (u64)(d - digits);
        }
    } else {
        for (const char *p = name + 1; *p; p++) {
            if (*p < '0' || *p > '9') return false;
            v = v * 10 + (u64)(*p - '0');
        }
    }
    if (v > UINT32_MAX) return false;
    *offset = (u32)v;
    return true;
}

static bool parse_sections(Coff *c, u32 headers) {
    c->sections = xcalloc(c->nsections ? c->nsections : 1, sizeof *c->sections);
    for (u16 i = 0; i < c->nsections; i++) {
        u32 at = headers + 40 * i;
        const u8 *h = c->data + at;
        CoffSection *s = &c->sections[i];
        char shortname[9] = {0};
        memcpy(shortname, h, 8);
        if (shortname[0] == '/' && shortname[1]) {
            u32 offset;
            const char *name = long_name_offset(shortname, &offset) ? strtab_at(c, offset) : NULL;
            if (!name) return err_set("%s: offset 0x%X: section %u: bad long name \"%s\"", c->path, at, i + 1, shortname);
            s->name = xstrdup(name);
        } else {
            s->name = xstrdup(shortname);
        }
        s->vsize = rd32(h + 8);
        s->vaddr = rd32(h + 12);
        s->raw_size = rd32(h + 16);
        s->raw_offset = rd32(h + 20);
        s->reloc_offset = rd32(h + 24);
        s->line_offset = rd32(h + 28);
        s->nrelocs = rd16(h + 32);
        s->nlines = rd16(h + 34);
        s->characteristics = rd32(h + 36);
        if (s->characteristics & COFF_SCN_LNK_NRELOC_OVFL)
            return err_set("%s: offset 0x%X: section %s: more than 65535 relocations (not supported)", c->path, at,
                           s->name);
        if (s->raw_offset) {
            if (!in_file(c, s->raw_offset, s->raw_size))
                return err_set("%s: offset 0x%X: section %s: raw data 0x%X+0x%X is past the end of the file", c->path,
                               at, s->name, s->raw_offset, s->raw_size);
            s->data = c->data + s->raw_offset;
        }
        if (!s->nrelocs) continue;
        if (!in_file(c, s->reloc_offset, (u64)s->nrelocs * 10))
            return err_set("%s: offset 0x%X: section %s: %u relocations at 0x%X are past the end of the file",
                           c->path, at, s->name, s->nrelocs, s->reloc_offset);
        s->relocs = xcalloc(s->nrelocs, sizeof *s->relocs);
        for (u16 r = 0; r < s->nrelocs; r++) {
            const u8 *rel = c->data + s->reloc_offset + 10 * r;
            s->relocs[r].offset = rd32(rel);
            s->relocs[r].symbol = rd32(rel + 4);
            s->relocs[r].type = rd16(rel + 8);
            if (s->relocs[r].symbol >= c->nsymbols)
                return err_set("%s: offset 0x%X: relocation of section %s names symbol %u of %u", c->path,
                               s->reloc_offset + 10 * r, s->name, s->relocs[r].symbol, c->nsymbols);
        }
    }
    return true;
}

static void decode_aux(CoffSymbol *s) {
    const u8 *a = s->aux;
    if (s->storage_class == COFF_CLASS_FILE) {
        s->aux_kind = COFF_AUX_FILE;
        s->file = xstrndup((const char *)a, (size_t)s->naux * 18);
    } else if (s->storage_class == COFF_CLASS_STATIC && s->type == 0 && s->section > 0) {
        s->aux_kind = COFF_AUX_SECTION;
        s->section_def.length = rd32(a);
        s->section_def.nrelocs = rd16(a + 4);
        s->section_def.nlines = rd16(a + 6);
        s->section_def.checksum = rd32(a + 8);
        s->section_def.number = rd16(a + 12);
        s->section_def.selection = a[14];
    } else if (s->storage_class == COFF_CLASS_EXTERNAL && (s->type >> 4) == 2 && s->section > 0) {
        s->aux_kind = COFF_AUX_FUNCTION;
        s->function_def.tag_index = rd32(a);
        s->function_def.total_size = rd32(a + 4);
        s->function_def.line_offset = rd32(a + 8);
        s->function_def.next_function = rd32(a + 12);
    } else if (s->storage_class == COFF_CLASS_WEAK_EXTERNAL && s->section == COFF_SYM_UNDEFINED) {
        s->aux_kind = COFF_AUX_WEAK;
        s->weak.tag_index = rd32(a);
        s->weak.characteristics = rd32(a + 4);
    }
}

static bool parse_symbols(Coff *c, u32 symtab) {
    c->symbols = xcalloc(c->nsymbols ? c->nsymbols : 1, sizeof *c->symbols);
    for (u32 i = 0; i < c->nsymbols; i++) {
        const u8 *p = c->data + symtab + 18 * i;
        CoffSymbol *s = &c->symbols[i];
        if (rd32(p) == 0) {
            const char *name = strtab_at(c, rd32(p + 4));
            if (!name)
                return err_set("%s: offset 0x%X: symbol %u: string table offset 0x%X is out of range", c->path,
                               symtab + 18 * i, i, rd32(p + 4));
            s->name = xstrdup(name);
        } else {
            s->name = xstrndup((const char *)p, 8);
        }
        s->value = rd32(p + 8);
        s->section = (i16)rd16(p + 12);
        s->type = rd16(p + 14);
        s->storage_class = p[16];
        s->naux = p[17];
        if (s->section > (i16)c->nsections)
            return err_set("%s: offset 0x%X: symbol %s: section %d of %u", c->path, symtab + 18 * i, s->name,
                           s->section, c->nsections);
        if (s->naux > c->nsymbols - 1 - i)
            return err_set("%s: offset 0x%X: symbol %s: %u aux records run past the table", c->path,
                           symtab + 18 * i, s->name, s->naux);
        if (s->naux) {
            s->aux = p + 18;
            decode_aux(s);
        }
        for (u32 k = 1; k <= s->naux; k++) {
            c->symbols[i + k].name = xstrdup("");
            c->symbols[i + k].is_aux = true;
        }
        i += s->naux;
    }
    return true;
}

static bool parse(Coff *c) {
    if (!in_file(c, 0, 20)) return err_set("%s: %zu bytes: too short for a COFF header", c->path, c->size);
    const u8 *h = c->data;
    if (rd16(h) == 0 && rd16(h + 2) == 0xFFFF) {
        u16 version = rd16(h + 4);
        if (version >= 2 && in_file(c, 0, 28) && memcmp(h + 12, BIGOBJ_CLASS, 16) == 0)
            return err_set("%s: a bigobj object (cl /bigobj), not supported", c->path);
        return err_set("%s: an anonymous object (version %u: an import object or a /GL object), not a COFF object",
                       c->path, version);
    }
    c->machine = rd16(h);
    c->nsections = rd16(h + 2);
    c->timestamp = rd32(h + 4);
    u32 symtab = rd32(h + 8);
    c->nsymbols = rd32(h + 12);
    u16 opt_size = rd16(h + 16);
    c->characteristics = rd16(h + 18);
    if (c->machine != COFF_MACHINE_I386)
        return err_set("%s: offset 0x0: machine 0x%04X, not x86 (0x14C)", c->path, c->machine);
    u32 headers = 20 + opt_size;
    if (!in_file(c, headers, (u64)c->nsections * 40))
        return err_set("%s: offset 0x%X: %u section headers run past the end of the file", c->path, headers,
                       c->nsections);
    if (c->nsymbols) {
        u64 strtab = symtab + (u64)c->nsymbols * 18;
        if (!in_file(c, symtab, (u64)c->nsymbols * 18) || !in_file(c, strtab, 4))
            return err_set("%s: offset 0x%X: symbol table of %u symbols runs past the end of the file", c->path,
                           symtab, c->nsymbols);
        c->strtab = c->data + strtab;
        c->strtab_size = rd32(c->strtab);
        if (c->strtab_size < 4 || !in_file(c, strtab, c->strtab_size))
            return err_set("%s: offset 0x%llX: string table of %u bytes runs past the end of the file", c->path,
                           (unsigned long long)strtab, c->strtab_size);
    }
    return parse_sections(c, headers) && parse_symbols(c, symtab);
}

bool coff_parse(Coff *c, const u8 *data, size_t size, const char *name) {
    memset(c, 0, sizeof *c);
    c->path = xstrdup(name);
    c->data = (u8 *)data;
    c->size = size;
    if (parse(c)) return true;
    coff_free(c);
    return false;
}

bool coff_load(Coff *c, const char *path) {
    u8 *data;
    size_t size;
    if (!fs_read(path, &data, &size)) return false;
    if (!coff_parse(c, data, size, path)) {
        free(data);
        return false;
    }
    c->owned = true;
    return true;
}

void coff_free(Coff *c) {
    for (u16 i = 0; c->sections && i < c->nsections; i++) {
        free(c->sections[i].name);
        free(c->sections[i].relocs);
    }
    for (u32 i = 0; c->symbols && i < c->nsymbols; i++) {
        free(c->symbols[i].name);
        if (c->symbols[i].aux_kind == COFF_AUX_FILE) free(c->symbols[i].file);
    }
    free(c->sections);
    free(c->symbols);
    free(c->path);
    if (c->owned) free(c->data);
    memset(c, 0, sizeof *c);
}

const CoffSymbol *coff_symbol(const Coff *c, u32 index) { return index < c->nsymbols ? &c->symbols[index] : NULL; }

const char *coff_reloc_type_name(u16 type) {
    switch (type) {
    case COFF_REL_I386_ABSOLUTE: return "ABSOLUTE";
    case COFF_REL_I386_DIR16: return "DIR16";
    case COFF_REL_I386_REL16: return "REL16";
    case COFF_REL_I386_DIR32: return "DIR32";
    case COFF_REL_I386_DIR32NB: return "DIR32NB";
    case COFF_REL_I386_SEG12: return "SEG12";
    case COFF_REL_I386_SECTION: return "SECTION";
    case COFF_REL_I386_SECREL: return "SECREL";
    case COFF_REL_I386_TOKEN: return "TOKEN";
    case COFF_REL_I386_SECREL7: return "SECREL7";
    case COFF_REL_I386_REL32: return "REL32";
    default: return "?";
    }
}
