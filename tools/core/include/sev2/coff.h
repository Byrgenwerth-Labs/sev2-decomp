/* COFF objects (x86, the classic format), read-only and bounds-checked. A bigobj (cl /bigobj) and the other
 * "anonymous" objects (import objects, /GL objects) are rejected with a message saying which they are.
 *
 * Numbering is the file's: sections are numbered from 1 (sections[number - 1]); symbols are indexed by their slot
 * in the symbol table, auxiliary slots included, so a relocation's symbol index is an index into `symbols` (the aux
 * slots are there too, flagged `is_aux`). Names are copied out and NUL-terminated: "/123" section names and
 * symbols whose name lives in the string table are resolved. */
#pragma once
#include "base.h"

enum {
    COFF_MACHINE_I386 = 0x14C,
    /* section characteristics */
    COFF_SCN_CNT_CODE = 0x20,
    COFF_SCN_CNT_INIT_DATA = 0x40,
    COFF_SCN_CNT_UNINIT_DATA = 0x80,
    COFF_SCN_LNK_INFO = 0x200,
    COFF_SCN_LNK_REMOVE = 0x800,
    COFF_SCN_LNK_COMDAT = 0x1000,
    COFF_SCN_LNK_NRELOC_OVFL = 0x01000000,
    /* special section numbers of a symbol */
    COFF_SYM_UNDEFINED = 0,
    COFF_SYM_ABSOLUTE = -1,
    COFF_SYM_DEBUG = -2,
    /* storage classes */
    COFF_CLASS_EXTERNAL = 2,
    COFF_CLASS_STATIC = 3,
    COFF_CLASS_LABEL = 6,
    COFF_CLASS_FUNCTION = 101,
    COFF_CLASS_FILE = 103,
    COFF_CLASS_WEAK_EXTERNAL = 105,
    /* COMDAT selection */
    COFF_COMDAT_NODUPLICATES = 1,
    COFF_COMDAT_ANY = 2,
    COFF_COMDAT_SAME_SIZE = 3,
    COFF_COMDAT_EXACT_MATCH = 4,
    COFF_COMDAT_ASSOCIATIVE = 5,
    COFF_COMDAT_LARGEST = 6,
    /* x86 relocation types */
    COFF_REL_I386_ABSOLUTE = 0x00,
    COFF_REL_I386_DIR16 = 0x01,
    COFF_REL_I386_REL16 = 0x02,
    COFF_REL_I386_DIR32 = 0x06,
    COFF_REL_I386_DIR32NB = 0x07,
    COFF_REL_I386_SEG12 = 0x09,
    COFF_REL_I386_SECTION = 0x0A,
    COFF_REL_I386_SECREL = 0x0B,
    COFF_REL_I386_TOKEN = 0x0C,
    COFF_REL_I386_SECREL7 = 0x0D,
    COFF_REL_I386_REL32 = 0x14,
};

typedef struct {
    u32 offset; /* VirtualAddress: the offset of the patched field in the section's data */
    u32 symbol; /* symbol table index */
    u16 type;   /* COFF_REL_I386_* */
} CoffReloc;

typedef struct {
    char *name;         /* resolved: "/4" becomes ".rdata$longname" */
    u32 vsize, vaddr;   /* both 0 in objects normally */
    u32 raw_size, raw_offset;
    u32 reloc_offset, line_offset;
    u16 nrelocs, nlines;
    u32 characteristics;
    const u8 *data;     /* raw_size bytes in the file; NULL for uninitialised data (raw_offset 0) */
    CoffReloc *relocs;  /* nrelocs entries */
} CoffSection;

typedef enum {
    COFF_AUX_NONE,     /* no aux record, or one this reader does not decode (raw bytes in `aux`) */
    COFF_AUX_SECTION,  /* section definition: a STATIC symbol, type 0, named like its section */
    COFF_AUX_FUNCTION, /* function definition: an EXTERNAL function symbol defined in a section */
    COFF_AUX_WEAK,     /* weak external */
    COFF_AUX_FILE,     /* .file: the name is in `file` */
} CoffAuxKind;

typedef struct {
    char *name;      /* "" for an aux slot */
    u32 value;
    i16 section;     /* 1-based section number, or COFF_SYM_UNDEFINED / ABSOLUTE / DEBUG */
    u16 type;        /* 0x20: a function */
    u8 storage_class;
    u8 naux;         /* aux records that follow */
    bool is_aux;     /* this slot is an aux record of the symbol before it */
    const u8 *aux;   /* the first aux record (naux * 18 bytes), NULL if none */
    CoffAuxKind aux_kind;
    union {
        struct {
            u32 length;      /* size of the section's data */
            u16 nrelocs, nlines;
            u32 checksum;    /* CRC of a COMDAT section's data (cl writes one for every section) */
            u16 number;      /* associated section of an ASSOCIATIVE COMDAT (1-based), else 0 */
            u8 selection;    /* COFF_COMDAT_*, 0 for a section that is not a COMDAT */
        } section_def;
        struct {
            u32 tag_index, total_size, line_offset, next_function;
        } function_def;
        struct {
            u32 tag_index, characteristics;
        } weak;
        char *file;
    };
} CoffSymbol;

typedef struct {
    char *path;
    u8 *data; /* the whole file (allocated by coff_load, borrowed by coff_parse) */
    size_t size;
    bool owned;
    u16 machine;
    u32 timestamp;
    u16 characteristics;
    CoffSection *sections;
    u16 nsections;
    CoffSymbol *symbols;
    u32 nsymbols;
    const u8 *strtab; /* the string table, its 4-byte size field included */
    u32 strtab_size;
} Coff;

bool coff_parse(Coff *c, const u8 *data, size_t size, const char *name); /* data must outlive c */
bool coff_load(Coff *c, const char *path);
void coff_free(Coff *c);

const CoffSymbol *coff_symbol(const Coff *c, u32 index); /* NULL for an index past the table */
const char *coff_reloc_type_name(u16 type);             /* "DIR32", "REL32", ...; "?" for an unknown type */
