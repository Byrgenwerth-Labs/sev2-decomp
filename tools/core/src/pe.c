/* PE32 reader (pe.h). Every read of the file goes through the bounds-checked helpers below. */
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "sev2/fs.h"
#include "sev2/pe.h"
#include "sev2/vec.h"
#include "sev2/win.h"

static u16 rd16(const u8 *p) { return (u16)(p[0] | p[1] << 8); }
static u32 rd32(const u8 *p) { return (u32)p[0] | (u32)p[1] << 8 | (u32)p[2] << 16 | (u32)p[3] << 24; }

/* Is [offset, offset + n) inside the file? */
static bool in_file(const Pe *pe, u64 offset, u64 n) { return offset <= pe->size && n <= pe->size - offset; }

static bool parse(Pe *pe, const char *name) {
    const u8 *data = pe->data;
    if (!in_file(pe, 0, 64) || data[0] != 'M' || data[1] != 'Z') return err_set("%s: not an MZ executable", name);
    u32 nt = rd32(data + 0x3C);
    if (!in_file(pe, nt, 24) || memcmp(data + nt, "PE\0\0", 4) != 0)
        return err_set("%s: offset 0x%X: no PE signature", name, nt);
    const u8 *fh = data + nt + 4;
    pe->machine = rd16(fh);
    pe->nsections = rd16(fh + 2);
    pe->timestamp = rd32(fh + 4);
    u16 opt_size = rd16(fh + 16);
    pe->characteristics = rd16(fh + 18);
    if (pe->machine != PE_MACHINE_I386)
        return err_set("%s: offset 0x%X: machine 0x%04X, not x86", name, nt + 4, pe->machine);
    u32 opt = nt + 24;
    if (opt_size < 96 || !in_file(pe, opt, opt_size))
        return err_set("%s: offset 0x%X: optional header of %u bytes does not fit", name, opt, opt_size);
    const u8 *oh = data + opt;
    if (rd16(oh) != 0x10B) return err_set("%s: offset 0x%X: optional header magic 0x%X, not PE32", name, opt, rd16(oh));
    pe->linker_major = oh[2];
    pe->linker_minor = oh[3];
    pe->entry_rva = rd32(oh + 16);
    pe->image_base = rd32(oh + 28);
    pe->section_alignment = rd32(oh + 32);
    pe->file_alignment = rd32(oh + 36);
    pe->size_of_image = rd32(oh + 56);
    pe->size_of_headers = rd32(oh + 60);
    pe->checksum = rd32(oh + 64);
    pe->subsystem = rd16(oh + 68);
    pe->dll_characteristics = rd16(oh + 70);
    u32 ndirs = rd32(oh + 92);
    if (ndirs > 16) ndirs = 16;
    if (96 + ndirs * 8 > opt_size)
        return err_set("%s: offset 0x%X: %u data directories do not fit the optional header", name, opt, ndirs);
    for (u32 i = 0; i < ndirs; i++) {
        pe->dirs[i].rva = rd32(oh + 96 + 8 * i);
        pe->dirs[i].size = rd32(oh + 100 + 8 * i);
    }
    u32 sh = opt + opt_size;
    if (!in_file(pe, sh, (u64)pe->nsections * 40))
        return err_set("%s: offset 0x%X: %u section headers do not fit", name, sh, pe->nsections);
    pe->sections = xcalloc(pe->nsections ? pe->nsections : 1, sizeof *pe->sections);
    for (u16 i = 0; i < pe->nsections; i++) {
        const u8 *s = data + sh + 40 * i;
        PeSection *sec = &pe->sections[i];
        memcpy(sec->name, s, 8);
        sec->vsize = rd32(s + 8);
        sec->rva = rd32(s + 12);
        sec->raw_size = rd32(s + 16);
        sec->raw_offset = rd32(s + 20);
        sec->characteristics = rd32(s + 36);
        if (sec->raw_size && !in_file(pe, sec->raw_offset, sec->raw_size))
            return err_set("%s: offset 0x%X: section %s: raw data 0x%X+0x%X is past the end of the file", name,
                           sh + 40 * i, sec->name, sec->raw_offset, sec->raw_size);
    }
    return true;
}

bool pe_parse(Pe *pe, const u8 *data, size_t size, const char *name) {
    memset(pe, 0, sizeof *pe);
    pe->path = xstrdup(name);
    pe->data = (u8 *)data;
    pe->size = size;
    if (parse(pe, name)) return true;
    pe_free(pe);
    return false;
}

bool pe_load(Pe *pe, const char *path) {
    u8 *data;
    size_t size;
    if (!fs_read(path, &data, &size)) return false;
    if (!pe_parse(pe, data, size, path)) {
        free(data);
        return false;
    }
    pe->owned = true;
    return true;
}

void pe_free(Pe *pe) {
    if (pe->owned) free(pe->data);
    free(pe->sections);
    free(pe->path);
    memset(pe, 0, sizeof *pe);
}

/* ---- addresses ------------------------------------------------------------------------------------------------- */

const PeSection *pe_section(const Pe *pe, const char *name) {
    for (u16 i = 0; i < pe->nsections; i++)
        if (strcmp(pe->sections[i].name, name) == 0) return &pe->sections[i];
    return NULL;
}

const PeSection *pe_section_at(const Pe *pe, u32 rva) {
    for (u16 i = 0; i < pe->nsections; i++) {
        const PeSection *s = &pe->sections[i];
        if (rva >= s->rva && rva - s->rva < s->vsize) return s;
    }
    return NULL;
}

/* bytes of the section backed by its raw data */
static u32 backed(const PeSection *s) { return s->raw_size < s->vsize ? s->raw_size : s->vsize; }

bool pe_rva_to_offset(const Pe *pe, u32 rva, u32 *offset) {
    const PeSection *s = pe_section_at(pe, rva);
    if (!s || rva - s->rva >= backed(s)) return false;
    *offset = s->raw_offset + (rva - s->rva);
    return true;
}

bool pe_offset_to_rva(const Pe *pe, u32 offset, u32 *rva) {
    for (u16 i = 0; i < pe->nsections; i++) {
        const PeSection *s = &pe->sections[i];
        if (offset >= s->raw_offset && offset - s->raw_offset < backed(s)) {
            *rva = s->rva + (offset - s->raw_offset);
            return true;
        }
    }
    return false;
}

const u8 *pe_rva_ptr(const Pe *pe, u32 rva, u32 n) {
    const PeSection *s = pe_section_at(pe, rva);
    if (!s) return NULL;
    u32 at = rva - s->rva;
    if (at >= backed(s) || n > backed(s) - at) return NULL;
    return pe->data + s->raw_offset + at;
}

const u8 *pe_va_ptr(const Pe *pe, u32 va, u32 n) {
    return va < pe->image_base ? NULL : pe_rva_ptr(pe, va - pe->image_base, n);
}

bool pe_read_u32(const Pe *pe, u32 va, u32 *out) {
    const u8 *p = pe_va_ptr(pe, va, 4);
    if (!p) return false;
    *out = rd32(p);
    return true;
}

const char *pe_rva_cstr(const Pe *pe, u32 rva) {
    const PeSection *s = pe_section_at(pe, rva);
    if (!s || rva - s->rva >= backed(s)) return NULL;
    const char *p = (const char *)pe->data + s->raw_offset + (rva - s->rva);
    return memchr(p, 0, backed(s) - (rva - s->rva)) ? p : NULL;
}

/* A data directory's bytes, or NULL (with err set) when it does not lie in one section's raw data. */
static const u8 *directory(const Pe *pe, int index, const char *what) {
    const PeDataDir *d = &pe->dirs[index];
    const u8 *p = pe_rva_ptr(pe, d->rva, d->size);
    if (!p) err_set("%s: %s directory at RVA 0x%X (0x%X bytes) is not in the file", pe->path, what, d->rva, d->size);
    return p;
}

/* ---- base relocations ------------------------------------------------------------------------------------------ */

static int cmp_u32(const void *a, const void *b) {
    u32 x = *(const u32 *)a, y = *(const u32 *)b;
    return x < y ? -1 : x > y;
}

bool pe_relocs(const Pe *pe, PeRelocs *out) {
    memset(out, 0, sizeof *out);
    if (!pe->dirs[PE_DIR_BASERELOC].size) return true;
    const u8 *p = directory(pe, PE_DIR_BASERELOC, "base relocation");
    if (!p) return false;
    u32 size = pe->dirs[PE_DIR_BASERELOC].size, base_offset = (u32)(p - pe->data);
    U32Vec rvas = {0};
    for (u32 at = 0; at + 8 <= size;) {
        u32 page = rd32(p + at), block = rd32(p + at + 4);
        if (block < 8 || block > size - at || block % 2) {
            vec_free(&rvas);
            return err_set("%s: offset 0x%X: bad relocation block size %u", pe->path, base_offset + at, block);
        }
        for (u32 e = at + 8; e + 2 <= at + block; e += 2) {
            u16 entry = rd16(p + e);
            int type = entry >> 12;
            if (type == PE_REL_ABSOLUTE) continue;
            if (type != PE_REL_HIGHLOW) {
                vec_free(&rvas);
                return err_set("%s: offset 0x%X: relocation type %d (only HIGHLOW is expected)", pe->path,
                               base_offset + e, type);
            }
            vec_push(&rvas, page + (entry & 0xFFF));
        }
        at += block;
    }
    if (rvas.len) qsort(rvas.data, rvas.len, sizeof *rvas.data, cmp_u32);
    size_t n = 0;
    for (size_t i = 0; i < rvas.len; i++)
        if (!n || rvas.data[n - 1] != rvas.data[i]) rvas.data[n++] = rvas.data[i];
    out->rvas = rvas.data;
    out->count = n;
    return true;
}

size_t pe_reloc_lower_bound(const PeRelocs *r, u32 rva) {
    size_t lo = 0, hi = r->count;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (r->rvas[mid] < rva) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

bool pe_reloc_at(const PeRelocs *r, u32 rva) {
    size_t i = pe_reloc_lower_bound(r, rva);
    return i < r->count && r->rvas[i] == rva;
}

void pe_relocs_free(PeRelocs *r) {
    free(r->rvas);
    memset(r, 0, sizeof *r);
}

/* ---- imports --------------------------------------------------------------------------------------------------- */

bool pe_imports(const Pe *pe, PeImport **out, size_t *count) {
    *out = NULL;
    *count = 0;
    if (!pe->dirs[PE_DIR_IMPORT].size) return true;
    const PeDataDir *dir = &pe->dirs[PE_DIR_IMPORT];
    VEC(PeImport) list = {0};
    for (u32 d = dir->rva;; d += 20) {
        const u8 *desc = pe_rva_ptr(pe, d, 20);
        if (!desc) {
            pe_imports_free(list.data, list.len);
            return err_set("%s: import descriptor at RVA 0x%X is not in the file", pe->path, d);
        }
        u32 lookup = rd32(desc), name_rva = rd32(desc + 12), iat = rd32(desc + 16);
        if (!name_rva && !iat) break;
        const char *dll = pe_rva_cstr(pe, name_rva);
        if (!dll) {
            pe_imports_free(list.data, list.len);
            return err_set("%s: import descriptor at RVA 0x%X: bad DLL name RVA 0x%X", pe->path, d, name_rva);
        }
        u32 thunks = lookup ? lookup : iat;
        for (u32 i = 0;; i++) {
            const u8 *t = pe_rva_ptr(pe, thunks + 4 * i, 4);
            if (!t) {
                pe_imports_free(list.data, list.len);
                return err_set("%s: import thunk at RVA 0x%X is not in the file", pe->path, thunks + 4 * i);
            }
            u32 v = rd32(t);
            if (!v) break;
            PeImport imp = {xstrdup(dll), NULL, 0, iat + 4 * i};
            if (v & 0x80000000u) {
                imp.ordinal = (u16)v;
            } else {
                const u8 *hint = pe_rva_ptr(pe, v, 2);
                const char *name = pe_rva_cstr(pe, v + 2);
                if (!hint || !name) {
                    free(imp.dll);
                    pe_imports_free(list.data, list.len);
                    return err_set("%s: import name at RVA 0x%X is not in the file", pe->path, v);
                }
                imp.ordinal = rd16(hint);
                imp.name = xstrdup(name);
            }
            vec_push(&list, imp);
        }
    }
    *out = list.data;
    *count = list.len;
    return true;
}

void pe_imports_free(PeImport *imports, size_t count) {
    for (size_t i = 0; i < count; i++) {
        free(imports[i].dll);
        free(imports[i].name);
    }
    free(imports);
}

/* ---- CodeView -------------------------------------------------------------------------------------------------- */

bool pe_codeview(const Pe *pe, PeCodeView *out) {
    memset(out, 0, sizeof *out);
    if (!pe->dirs[PE_DIR_DEBUG].size) return err_set("%s: no debug directory", pe->path);
    const u8 *dir = directory(pe, PE_DIR_DEBUG, "debug");
    if (!dir) return false;
    for (u32 at = 0; at + 28 <= pe->dirs[PE_DIR_DEBUG].size; at += 28) {
        const u8 *e = dir + at;
        u32 type = rd32(e + 12), size = rd32(e + 16), offset = rd32(e + 24);
        if (type != PE_DEBUG_CODEVIEW) continue;
        if (size < 24 || !in_file(pe, offset, size) || memcmp(pe->data + offset, "RSDS", 4) != 0) continue;
        const u8 *cv = pe->data + offset;
        if (!memchr(cv + 24, 0, size - 24))
            return err_set("%s: offset 0x%X: CodeView record without a terminated PDB path", pe->path, offset);
        memcpy(out->guid, cv + 4, 16);
        out->age = rd32(cv + 20);
        out->pdb_path = xstrdup((const char *)cv + 24);
        out->file_offset = offset;
        return true;
    }
    return err_set("%s: no CodeView (RSDS) debug record", pe->path);
}

void pe_codeview_free(PeCodeView *cv) {
    free(cv->pdb_path);
    memset(cv, 0, sizeof *cv);
}

/* ---- version resource ------------------------------------------------------------------------------------------ */

bool pe_file_version(const char *path, u16 version[4]) {
    wchar_t *w = utf8_to_wide(path);
    DWORD ignored = 0, size = GetFileVersionInfoSizeW(w, &ignored);
    bool ok = false;
    if (size) {
        void *info = xmalloc(size);
        VS_FIXEDFILEINFO *fixed = NULL;
        UINT len = 0;
        if (GetFileVersionInfoW(w, 0, size, info) && VerQueryValueW(info, L"\\", (void **)&fixed, &len) && fixed &&
            len >= sizeof *fixed) {
            version[0] = HIWORD(fixed->dwFileVersionMS);
            version[1] = LOWORD(fixed->dwFileVersionMS);
            version[2] = HIWORD(fixed->dwFileVersionLS);
            version[3] = LOWORD(fixed->dwFileVersionLS);
            ok = true;
        }
        free(info);
    }
    DWORD error = GetLastError();
    free(w);
    return ok ? true : err_set("%s: no version resource: %s", path, win_error_text(error));
}
