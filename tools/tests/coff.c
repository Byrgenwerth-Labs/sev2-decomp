/* COFF reader: a hand-built object (long names, aux records, a relocation), the rejected formats, truncated and
 * damaged input; then the x86 fixture object compiled by the build (argv[1]: its folder). */
#include <stdlib.h>

#include "sev2/coff.h"
#include "sev2/fs.h"
#include "test.h"

static void put16(u8 *p, u16 v) {
    p[0] = (u8)v;
    p[1] = (u8)(v >> 8);
}

static void put32(u8 *p, u32 v) {
    put16(p, (u16)v);
    put16(p + 2, (u16)(v >> 16));
}

/* header 0..20, section headers 20..100, .text data 100..108, one relocation 108..118, six symbols 118..226,
 * the string table 226..261 */
static size_t build_object(u8 *o) {
    memset(o, 0, 300);
    put16(o, 0x14C);
    put16(o + 2, 2);
    put32(o + 8, 118);
    put32(o + 12, 6);
    u8 *s = o + 20; /* section 1: "/4" -> ".text$long_name", a COMDAT with code */
    memcpy(s, "/4", 2);
    put32(s + 16, 8);
    put32(s + 20, 100);
    put32(s + 24, 108);
    put16(s + 32, 1);
    put32(s + 36, 0x60501020);
    s = o + 60; /* section 2: .bss, no raw data */
    memcpy(s, ".bss", 4);
    put32(s + 16, 16);
    put32(s + 36, 0xC0300080);
    memcpy(o + 100, "\xE8\x00\x00\x00\x00\xC3\x90\x90", 8);
    put32(o + 108, 1); /* REL32 at offset 1 to symbol 5 */
    put32(o + 112, 5);
    put16(o + 116, COFF_REL_I386_REL32);
    u8 *sym = o + 118;
    put32(sym + 4, 4); /* 0: the section symbol, its name in the string table */
    put16(sym + 12, 1);
    sym[16] = COFF_CLASS_STATIC;
    sym[17] = 1;
    sym += 18; /* 1: its section definition */
    put32(sym, 8);
    put16(sym + 4, 1);
    put32(sym + 8, 0x12345678);
    sym[14] = COFF_COMDAT_ANY;
    sym += 18; /* 2: _func, an external function in section 1 */
    memcpy(sym, "_func", 5);
    put16(sym + 12, 1);
    put16(sym + 14, 0x20);
    sym[16] = COFF_CLASS_EXTERNAL;
    sym += 18; /* 3: .file, its name in one aux record */
    memcpy(sym, ".file", 5);
    put16(sym + 12, (u16)COFF_SYM_DEBUG);
    sym[16] = COFF_CLASS_FILE;
    sym[17] = 1;
    sym += 18;
    memcpy(sym, "x.c", 3);
    sym += 18; /* 5: an undefined external with a long name */
    put32(sym + 4, 20);
    sym[16] = COFF_CLASS_EXTERNAL;
    u8 *str = o + 226;
    put32(str, 35);
    memcpy(str + 4, ".text$long_name", 16);
    memcpy(str + 20, "_extern_target", 15);
    return 261;
}

static int test_built(void) {
    u8 o[300];
    size_t size = build_object(o);
    Coff c;
    REQUIRE(coff_parse(&c, o, size, "built.obj"));
    CHECK(c.nsections == 2 && c.nsymbols == 6);
    CHECK_STR(c.sections[0].name, ".text$long_name");
    CHECK(c.sections[0].data == o + 100 && c.sections[0].raw_size == 8);
    CHECK(c.sections[0].characteristics & COFF_SCN_LNK_COMDAT);
    CHECK(c.sections[0].nrelocs == 1);
    CHECK(c.sections[0].relocs[0].offset == 1 && c.sections[0].relocs[0].symbol == 5);
    CHECK_STR(coff_reloc_type_name(c.sections[0].relocs[0].type), "REL32");
    CHECK_STR(c.sections[1].name, ".bss");
    CHECK(c.sections[1].data == NULL);
    const CoffSymbol *s = coff_symbol(&c, 0);
    CHECK_STR(s->name, ".text$long_name");
    CHECK(s->aux_kind == COFF_AUX_SECTION);
    CHECK(s->section_def.length == 8 && s->section_def.nrelocs == 1);
    CHECK(s->section_def.checksum == 0x12345678 && s->section_def.selection == COFF_COMDAT_ANY);
    CHECK(coff_symbol(&c, 1)->is_aux);
    CHECK_STR(coff_symbol(&c, 2)->name, "_func");
    CHECK(coff_symbol(&c, 2)->aux_kind == COFF_AUX_NONE && coff_symbol(&c, 2)->type == 0x20);
    CHECK(coff_symbol(&c, 3)->aux_kind == COFF_AUX_FILE);
    CHECK_STR(coff_symbol(&c, 3)->file, "x.c");
    CHECK(coff_symbol(&c, 3)->section == COFF_SYM_DEBUG);
    CHECK_STR(coff_symbol(&c, 5)->name, "_extern_target");
    CHECK(coff_symbol(&c, 5)->section == COFF_SYM_UNDEFINED);
    CHECK(coff_symbol(&c, 6) == NULL);
    coff_free(&c);

    /* every truncation fails cleanly (the bounds checks hold); only the whole file parses */
    for (size_t n = 0; n < size; n++) {
        u8 *copy = malloc(n ? n : 1);
        memcpy(copy, o, n);
        if (coff_parse(&c, copy, n, "cut.obj")) {
            fprintf(stderr, "a %zu-byte prefix parsed\n", n);
            g_test_failures++;
            coff_free(&c);
        }
        free(copy);
    }

    build_object(o);
    put32(o + 112, 6); /* relocation to a symbol past the table */
    CHECK(!coff_parse(&c, o, size, "bad.obj"));
    CHECK_STR(err_msg(), "bad.obj: offset 0x6C: relocation of section .text$long_name names symbol 6 of 6");
    build_object(o);
    put16(o, 0x8664);
    CHECK(!coff_parse(&c, o, size, "x64.obj"));
    CHECK_STR(err_msg(), "x64.obj: offset 0x0: machine 0x8664, not x86 (0x14C)");
    build_object(o);
    memcpy(o + 20, "/999", 4);
    CHECK(!coff_parse(&c, o, size, "name.obj"));
    CHECK_STR(err_msg(), "name.obj: offset 0x14: section 1: bad long name \"/999\"");

    /* the anonymous formats */
    static const u8 BIGOBJ[16] = {0xC7, 0xA1, 0xBA, 0xD1, 0xEE, 0xBA, 0xA9, 0x4B,
                                  0xAF, 0x20, 0xFA, 0xF6, 0x6A, 0xA4, 0xDC, 0xB8};
    u8 anon[56] = {0};
    put16(anon + 2, 0xFFFF);
    put16(anon + 4, 2);
    put16(anon + 6, 0x14C);
    memcpy(anon + 12, BIGOBJ, 16);
    CHECK(!coff_parse(&c, anon, sizeof anon, "big.obj"));
    CHECK_STR(err_msg(), "big.obj: a bigobj object (cl /bigobj), not supported");
    put16(anon + 4, 0);
    CHECK(!coff_parse(&c, anon, sizeof anon, "imp.obj"));
    CHECK(strstr(err_msg(), "an anonymous object (version 0") != NULL);
    return 0;
}

static int find_section(const Coff *c, const char *name) {
    for (u16 i = 0; i < c->nsections; i++)
        if (strcmp(c->sections[i].name, name) == 0) return i;
    return -1;
}

/* Is there a relocation of this type to the named symbol in any section? */
static bool has_reloc(const Coff *c, const char *symbol, u16 type) {
    for (u16 i = 0; i < c->nsections; i++)
        for (u16 r = 0; r < c->sections[i].nrelocs; r++) {
            const CoffReloc *rel = &c->sections[i].relocs[r];
            if (rel->type == type && strcmp(coff_symbol(c, rel->symbol)->name, symbol) == 0) return true;
        }
    return false;
}

static int test_fixture(const char *dir) {
    char *path = path_join(dir, "fixture32.obj");
    Coff c;
    REQUIRE(coff_load(&c, path));
    CHECK(c.machine == COFF_MACHINE_I386);
    int lng = find_section(&c, ".rdata$fixture_long_name");
    CHECK(lng >= 0);
    if (lng >= 0) CHECK(c.sections[lng].raw_size >= 4 && c.sections[lng].data[0] == 7);
    /* /Gy: functions in COMDAT sections, each with a section definition naming its selection */
    int comdats = 0;
    for (u32 i = 0; i < c.nsymbols; i++) {
        const CoffSymbol *s = &c.symbols[i];
        if (s->aux_kind != COFF_AUX_SECTION) continue;
        const CoffSection *sec = &c.sections[s->section - 1];
        CHECK_STR(s->name, sec->name);
        CHECK(s->section_def.length == sec->raw_size);
        CHECK(s->section_def.nrelocs == sec->nrelocs);
        if (sec->characteristics & COFF_SCN_LNK_COMDAT) {
            comdats++;
            CHECK(s->section_def.selection != 0);
        }
    }
    CHECK(comdats >= 1);
    CHECK(has_reloc(&c, "__imp__fixture_import", COFF_REL_I386_DIR32));
    CHECK(has_reloc(&c, "_g_counter", COFF_REL_I386_DIR32));
    bool entry = false;
    for (u32 i = 0; i < c.nsymbols; i++)
        if (strcmp(c.symbols[i].name, "_fixture_entry") == 0)
            entry = c.symbols[i].section > 0 && c.symbols[i].storage_class == COFF_CLASS_EXTERNAL;
    CHECK(entry);
    coff_free(&c);
    free(path);
    return 0;
}

static int run(int argc, char **argv) {
    int rc = test_built();
    if (rc) return rc;
    if (argc < 2) {
        printf("no fixture folder: the fixture object is not checked\n");
        return 0;
    }
    return test_fixture(argv[1]);
}

TEST_MAIN(run)
