/* PE32 (x86) images, read-only and bounds-checked: the input is untrusted, and no accessor reads outside the file.
 *
 * Addresses: an RVA is relative to the image base, a VA is image_base + RVA (what the PDB tables print). A byte is
 * "file-backed" when its section's raw data covers it: [raw_offset, raw_offset + min(raw_size, vsize)) maps to
 * [rva, rva + ...). Bytes past that (.bss tails, .textbss) read as absent, not as zero. */
#pragma once
#include "base.h"

enum {
    PE_MACHINE_I386 = 0x14C,
    PE_DIR_IMPORT = 1,
    PE_DIR_BASERELOC = 5,
    PE_DIR_DEBUG = 6,
    PE_REL_ABSOLUTE = 0,
    PE_REL_HIGHLOW = 3,
    PE_DEBUG_CODEVIEW = 2,
    PE_SCN_CODE = 0x20,
    PE_SCN_INIT_DATA = 0x40,
    PE_SCN_UNINIT_DATA = 0x80,
};

typedef struct {
    char name[9];   /* NUL-terminated (image section names have no long form) */
    u32 rva, vsize; /* VirtualAddress, VirtualSize */
    u32 raw_offset, raw_size; /* PointerToRawData, SizeOfRawData */
    u32 characteristics;
} PeSection;

typedef struct {
    u32 rva, size;
} PeDataDir;

typedef struct {
    char *path; /* the file's name, for messages */
    u8 *data;   /* the whole file (allocated by pe_load, borrowed by pe_parse) */
    size_t size;
    bool owned;
    /* file header */
    u16 machine;
    u32 timestamp;
    u16 characteristics;
    /* optional header */
    u8 linker_major, linker_minor;
    u32 entry_rva, image_base, section_alignment, file_alignment, size_of_image, size_of_headers, checksum;
    u16 subsystem, dll_characteristics;
    PeDataDir dirs[16]; /* NumberOfRvaAndSizes entries, the rest zero */
    PeSection *sections;
    u16 nsections;
} Pe;

bool pe_parse(Pe *pe, const u8 *data, size_t size, const char *name); /* data must outlive pe */
bool pe_load(Pe *pe, const char *path);
void pe_free(Pe *pe);

const PeSection *pe_section(const Pe *pe, const char *name); /* the first section of that name */
const PeSection *pe_section_at(const Pe *pe, u32 rva);       /* the section whose [rva, rva + vsize) holds rva */
bool pe_rva_to_offset(const Pe *pe, u32 rva, u32 *offset);   /* false if the byte is not file-backed */
bool pe_offset_to_rva(const Pe *pe, u32 offset, u32 *rva);   /* false outside every section's raw data */
const u8 *pe_rva_ptr(const Pe *pe, u32 rva, u32 n);          /* n file-backed bytes in one section, else NULL */
const u8 *pe_va_ptr(const Pe *pe, u32 va, u32 n);
bool pe_read_u32(const Pe *pe, u32 va, u32 *out);
const char *pe_rva_cstr(const Pe *pe, u32 rva);              /* a NUL-terminated string inside the file, or NULL */

/* ---- base relocations: the HIGHLOW entries, as sorted unique RVAs ------------------------------------------------
 * Padding (ABSOLUTE) entries are skipped; any other type fails, naming the block's file offset. */
typedef struct {
    u32 *rvas;
    size_t count;
} PeRelocs;

bool pe_relocs(const Pe *pe, PeRelocs *out);
bool pe_reloc_at(const PeRelocs *r, u32 rva);                /* is there a relocation at exactly rva? */
size_t pe_reloc_lower_bound(const PeRelocs *r, u32 rva);     /* index of the first relocation >= rva */
void pe_relocs_free(PeRelocs *r);

/* ---- imports ---------------------------------------------------------------------------------------------------- */
typedef struct {
    char *dll;
    char *name;   /* NULL for an import by ordinal */
    u16 ordinal;  /* by ordinal: the ordinal; by name: the hint */
    u32 iat_rva;  /* the IAT slot the loader fills (FirstThunk + 4 * i) */
} PeImport;

bool pe_imports(const Pe *pe, PeImport **out, size_t *count);
void pe_imports_free(PeImport *imports, size_t count);

/* ---- the CodeView (RSDS) debug record: the PDB this image pairs with ------------------------------------------- */
typedef struct {
    u8 guid[16];
    u32 age;
    char *pdb_path;
    u32 file_offset; /* of the record */
} PeCodeView;

bool pe_codeview(const Pe *pe, PeCodeView *out); /* false + err when there is no RSDS record */
void pe_codeview_free(PeCodeView *cv);

/* ---- version resource of any PE file on disk (GetFileVersionInfo: VS_FIXEDFILEINFO.dwFileVersion) -------------- */
bool pe_file_version(const char *path, u16 version[4]);
