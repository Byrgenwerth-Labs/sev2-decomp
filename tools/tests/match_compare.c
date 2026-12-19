/* match.exe's comparison on a synthetic object, image and PDB tables: a call through an incremental-link thunk
 * (REL32), a global by its public (DIR32), a string by content (DIR32 to a static), an import slot (DIR32 to
 * __imp_), then one defect at a time: each status the referent checks can give. No target needed. */
#include <stdio.h>
#include <stdlib.h>

#include "match.h"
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

/* f: call g (via the thunk); mov eax, [g_data]; push offset "hello"; call [__imp__Sleep@4]; ret; nop; nop */
static const u8 CODE[24] = {0xE8, 0, 0, 0, 0, 0xA1, 0, 0, 0, 0, 0x68, 0, 0, 0, 0, 0xFF, 0x15, 0, 0, 0, 0, 0xC3, 0x90, 0x90};
enum { OBJ_SIZE = 351, IMG_SIZE = 0x1200, BASE = 0x400000 };

static void symbol(u8 *s, const char *name, u32 value, i16 section, u16 type, u8 cls, u8 naux) {
    memset(s, 0, 18);
    memcpy(s, name, strlen(name)); /* short names only */
    put32(s + 8, value);
    put16(s + 12, (u16)section);
    put16(s + 14, type);
    s[16] = cls;
    s[17] = naux;
}

static void section_aux(u8 *s, u32 length, u16 nrelocs, u8 selection) {
    memset(s, 0, 18);
    put32(s, length);
    put16(s + 4, nrelocs);
    s[14] = selection;
}

/* header 0..20, section headers 20..100, .text 100..124, its relocations 124..164, .rdata 164..170, symbols
 * 170..332, string table 332..351 */
static void build_object(u8 *o) {
    memset(o, 0, OBJ_SIZE);
    put16(o, COFF_MACHINE_I386);
    put16(o + 2, 2);
    put32(o + 8, 170);
    put32(o + 12, 9);
    u8 *s = o + 20;
    memcpy(s, ".text", 5);
    put32(s + 16, 24);
    put32(s + 20, 100);
    put32(s + 24, 124);
    put16(s + 32, 4);
    put32(s + 36, 0x60501020);
    s = o + 60;
    memcpy(s, ".rdata", 6);
    put32(s + 16, 6);
    put32(s + 20, 164);
    put32(s + 36, 0x40301040);
    memcpy(o + 100, CODE, sizeof CODE);
    static const u32 rel[4][3] = {{1, 3, COFF_REL_I386_REL32},
                                  {6, 4, COFF_REL_I386_DIR32},
                                  {11, 7, COFF_REL_I386_DIR32},
                                  {17, 8, COFF_REL_I386_DIR32}};
    for (int i = 0; i < 4; i++) {
        put32(o + 124 + 10 * i, rel[i][0]);
        put32(o + 128 + 10 * i, rel[i][1]);
        put16(o + 132 + 10 * i, (u16)rel[i][2]);
    }
    memcpy(o + 164, "hello", 6);
    u8 *sym = o + 170;
    symbol(sym, ".text", 0, 1, 0, COFF_CLASS_STATIC, 1);
    section_aux(sym + 18, 24, 4, COFF_COMDAT_ANY);
    symbol(sym + 36, "_f", 0, 1, 0x20, COFF_CLASS_EXTERNAL, 0);
    symbol(sym + 54, "_g", 0, 0, 0x20, COFF_CLASS_EXTERNAL, 0);
    symbol(sym + 72, "_g_data", 0, 0, 0, COFF_CLASS_EXTERNAL, 0);
    symbol(sym + 90, ".rdata", 0, 2, 0, COFF_CLASS_STATIC, 1);
    section_aux(sym + 108, 6, 0, 0);
    symbol(sym + 126, "$SG1", 0, 2, 0, COFF_CLASS_STATIC, 0);
    symbol(sym + 144, "", 0, 0, 0x20, COFF_CLASS_EXTERNAL, 0);
    put32(sym + 144 + 4, 4); /* "__imp__Sleep@4" at offset 4 of the string table */
    put32(o + 332, 19);
    memcpy(o + 336, "__imp__Sleep@4", 15);
}

/* One section at rva 0x1000: f at 0x401000, the thunk at 0x401100, g at 0x401200, h at 0x401300, g_data at
 * 0x401800, "hello" at 0x401900, the IAT slot at 0x401A00. */
static void build_image(u8 *img) {
    memset(img, 0, IMG_SIZE);
    img[0] = 'M';
    img[1] = 'Z';
    put32(img + 0x3C, 0x40);
    memcpy(img + 0x40, "PE\0\0", 4);
    put16(img + 0x44, PE_MACHINE_I386);
    put16(img + 0x46, 1);
    put16(img + 0x54, 224);
    put16(img + 0x56, 0x102);
    u8 *oh = img + 0x58;
    put16(oh, 0x10B);
    put32(oh + 28, BASE);
    put32(oh + 32, 0x1000);
    put32(oh + 36, 0x200);
    put32(oh + 56, 0x2000);
    put32(oh + 60, 0x200);
    put32(oh + 92, 16);
    u8 *sh = img + 0x58 + 224;
    memcpy(sh, ".text", 5);
    put32(sh + 8, 0x1000);
    put32(sh + 12, 0x1000);
    put32(sh + 16, 0x1000);
    put32(sh + 20, 0x200);
    put32(sh + 36, 0x60000020);
    u8 *t = img + 0x200; /* rva 0x1000 */
    memcpy(t, CODE, sizeof CODE);
    put32(t + 1, 0x401100 - (0x401000 + 5));
    put32(t + 6, 0x401800);
    put32(t + 11, 0x401900);
    put32(t + 17, 0x401A00);
    t[0x100] = 0xE9;
    put32(t + 0x101, 0x401200 - (0x401100 + 5));
    t[0x200] = 0xC3;
    t[0x300] = 0xC3;
    memcpy(t + 0x900, "hello", 6);
}

static bool write_table(const char *dir, const char *name, const char *text) {
    char *path = path_join(dir, name);
    bool ok = fs_write_atomic(path, text, strlen(text));
    free(path);
    return ok;
}

static int write_tables(const char *dir, u32 data_crc, u32 reloc_crc) {
    REQUIRE(fs_mkdirs(dir));
    REQUIRE(write_table(dir, "modules.tsv", "# mod\tobject\tsource\tcwd\tcmd\n0\tf.obj\tC:/f.cpp\tC:/\t-Od\n"
                                            "1\tg.obj\tC:/g.cpp\tC:/\t-Od\n"));
    REQUIRE(write_table(dir, "functions.tsv",
                        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\n"
                        "0x00401000\t24\t24\tgproc\tf\t_f\t0\tf.obj\n"
                        "0x00401200\t1\t1\tgproc\tg\t_g\t1\tg.obj\n"
                        "0x00401300\t1\t1\tgproc\th\t_h\t1\tg.obj\n"));
    REQUIRE(write_table(dir, "publics.tsv", "# va\tname\n0x00401000\t_f\n0x00401200\t_g\n0x00401300\t_h\n"
                                            "0x00401800\t_g_data\n"));
    REQUIRE(write_table(dir, "globals.tsv", "# va\tkind\tname\tmod\n0x00401800\tgdata\tg_data\t-1\n"));
    char contribs[200];
    snprintf(contribs, sizeof contribs,
             "# va\tsize\tmod\tdata_crc_hex\treloc_crc_hex\n0x00401000\t24\t0\t0x%08X\t0x%08X\n", data_crc,
             reloc_crc);
    REQUIRE(write_table(dir, "contribs.tsv", contribs));
    REQUIRE(write_table(dir, "thunks.tsv", "# va\tsize\ttarget_va\n0x00401100\t5\t0x00401200\n"));
    return 0;
}

static Status run_compare(Ctx *c, const Coff *obj, const char **detail_out) {
    UnitResult r;
    compare_unit(c, &c->tabs.modules[0], obj, &r);
    Status st = ST_COUNT;
    static char detail[400];
    detail[0] = 0;
    if (r.nfuncs == 1 && r.funcs[0].va == 0x401000) {
        st = r.funcs[0].status;
        snprintf(detail, sizeof detail, "%s", r.funcs[0].detail ? r.funcs[0].detail : "");
        if (getenv("TEST_VERBOSE")) {
            for (size_t i = 0; i < r.funcs[0].nrelocs; i++) {
                const RelocCheck *rc = &r.funcs[0].relocs[i];
                fprintf(stderr, "  +0x%X %s state %d content %d target 0x%08X %s\n", rc->offset, rc->sym, rc->state,
                        rc->content, rc->target, rc->detail ? rc->detail : "");
            }
        }
    } else {
        fprintf(stderr, "  %zu results\n", r.nfuncs);
    }
    if (detail_out) *detail_out = detail;
    unit_result_free(&r);
    return st;
}

/* The gate's values of f's four relocated fields, computed from our referents, against the image's fields. */
static u32 linked_mismatches(Ctx *c, const Coff *obj, const u8 *img) {
    UnitResult r;
    compare_unit(c, &c->tabs.modules[0], obj, &r);
    u32 bad = 0;
    for (size_t i = 0; r.nfuncs == 1 && i < r.funcs[0].nrelocs; i++) {
        u32 value = 0;
        const RelocCheck *rc = &r.funcs[0].relocs[i];
        const u8 *f = img + 0x200 + rc->offset;
        u32 want = (u32)f[0] | (u32)f[1] << 8 | (u32)f[2] << 16 | (u32)f[3] << 24;
        if (!reloc_linked_value(c, obj, 1, 0, 0x401000, rc, &value)) {
            fprintf(stderr, "  +0x%X: %s\n", rc->offset, err_msg());
            bad++;
        } else if (value != want) {
            if (getenv("TEST_VERBOSE")) fprintf(stderr, "  +0x%X: 0x%08X, the image's 0x%08X\n", rc->offset, value, want);
            bad++;
        }
    }
    if (r.nfuncs != 1 || r.funcs[0].nrelocs != 4) bad += 100;
    unit_result_free(&r);
    return bad;
}

/* --diff's names: exact, last components, case-insensitive, substring; several is an error */
static void test_find(void) {
    static FuncResult funcs[4];
    memset(funcs, 0, sizeof funcs);
    static const char *const names[4] = {"A::B::Init", "C::Init", "A::B::Update", "A::B::UpdateAll"};
    for (int i = 0; i < 4; i++) {
        funcs[i].name = (char *)names[i];
        funcs[i].va = 0x1000 + 0x10 * (u32)i;
        funcs[i].pdb = (const PdbFunc *)&funcs[i]; /* any non-NULL: a function of the PDB */
    }
    UnitResult r;
    memset(&r, 0, sizeof r);
    r.funcs = funcs;
    r.nfuncs = 4;
    CHECK(unit_result_find(&r, "C::Init") == &funcs[1]);
    CHECK(unit_result_find(&r, "B::Init") == &funcs[0]);
    CHECK(unit_result_find(&r, "Init") == NULL); /* two of them */
    CHECK(strstr(err_msg(), "A::B::Init") && strstr(err_msg(), "C::Init"));
    CHECK(unit_result_find(&r, "Update") == &funcs[2]); /* the last component, before a substring */
    CHECK(unit_result_find(&r, "updateall") == &funcs[3]);
    CHECK(unit_result_find(&r, "dateAl") == &funcs[3]);
    CHECK(unit_result_find(&r, "0x1010") == &funcs[1]);
    CHECK(unit_result_find(&r, "Nothing") == NULL);
}

/* `// data:` annotations: the name of the variable defined next */
static int test_data_annotations(const char *dir) {
    char *path = path_join(dir, "annot.cpp");
    static const char text[] =
        "// data: 0x01A3004A\n"
        "bool Asura_Viewport::s_bChanged = true;\n"
        "// data: 0x01BE5D24\n"
        "// stop: test\n"
        "int Asura_Viewport::s_iWidth;\n"
        "// data: 0x01A361C4\n"
        "static const char *szNAME = \".Name\";\n"
        "// data: 0x01000000\n"
        "float g_afTable[4][4] = {\n"
        "// data: 0x01000040\n"
        "void (__cdecl *g_pfnCallback)(int) = 0;\n"
        "// data: 0x01000044\n"
        "Asura_Array<int, 4> g_xArray(1, 2);\n"
        "// match: 0x00401000\n"
        "void Foo::Bar(int i)\n";
    REQUIRE(fs_write_atomic(path, text, sizeof text - 1));
    AnnotList l = {0};
    StrList errors = {0};
    REQUIRE(annot_scan(path, &l, &errors));
    CHECK_U64(errors.len, 0);
    REQUIRE(l.len == 7);
    CHECK(l.data[0].data && !l.data[0].stop);
    CHECK_STR(l.data[0].def_name, "Asura_Viewport::s_bChanged");
    CHECK(l.data[1].stop);
    CHECK_STR(l.data[1].def_name, "Asura_Viewport::s_iWidth");
    CHECK_STR(l.data[2].def_name, "szNAME");
    CHECK_STR(l.data[3].def_name, "g_afTable");
    CHECK_STR(l.data[4].def_name, "g_pfnCallback");
    CHECK_STR(l.data[5].def_name, "g_xArray");
    CHECK(!l.data[6].data);
    CHECK_STR(l.data[6].def_name, "Foo::Bar");
    annot_list_free(&l);
    strlist_free(&errors);
    free(path);
    return 0;
}

#define CHECK_STATUS(c, obj, want)                                                                               \
    do {                                                                                                          \
        const char *d_;                                                                                           \
        Status s_ = run_compare((c), (obj), &d_);                                                                 \
        if (s_ != (want)) {                                                                                       \
            fprintf(stderr, "%s:%d: status %s (%s), expected %s\n", __FILE__, __LINE__, status_name(s_), d_,       \
                    status_name(want));                                                                           \
            g_test_failures++;                                                                                    \
        }                                                                                                         \
    } while (0)

static int run_tests(int argc, char **argv) {
    (void)argc;
    (void)argv;
    static u8 obj_bytes[OBJ_SIZE], img[IMG_SIZE];
    build_object(obj_bytes);
    build_image(img);
    Coff obj;
    REQUIRE(coff_parse(&obj, obj_bytes, sizeof obj_bytes, "synthetic.obj"));
    const char *dir = "build\\tmp\\test_match_compare";
    u32 dcrc = contrib_data_crc(obj.sections[0].data, 24), rcrc = contrib_reloc_crc(&obj, 1, "_f", 0, 0);
    if (write_tables(dir, dcrc, rcrc)) return 1;

    Ctx c;
    memset(&c, 0, sizeof c);
    REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
    c.have_tabs = true;
    REQUIRE(pe_parse(&c.pe, img, sizeof img, "synthetic.exe"));
    c.have_pe = true;
    static u32 relocs[3] = {0x1006, 0x100B, 0x1011};
    c.relocs.rvas = relocs;
    c.relocs.count = 3;
    PeImport imp = {"KERNEL32.dll", "Sleep", 0, 0x1A00};
    c.imports = &imp;
    c.nimports = 1;
    umap_set(&c.import_by_iat, BASE + 0x1A00, 0);
    c.dis = dis_open();

    /* everything right: the static string's relocation keeps the relocation CRC out of the check */
    CHECK(!contrib_reloc_crc_comparable(&obj, 1));
    CHECK_STATUS(&c, &obj, ST_MATCH);

    /* the call goes to h: its referent is wrong */
    put32(img + 0x200 + 1, 0x401300 - (0x401000 + 5));
    CHECK_STATUS(&c, &obj, ST_REFERENT);
    put32(img + 0x200 + 1, 0x401100 - (0x401000 + 5));

    /* the string differs */
    img[0x200 + 0x904] = 'O';
    CHECK_STATUS(&c, &obj, ST_REFERENT);
    img[0x200 + 0x904] = 'o';

    /* the target holds a constant where we have an address */
    c.relocs.rvas = relocs + 1;
    c.relocs.count = 2;
    CHECK_STATUS(&c, &obj, ST_REFERENT);
    c.relocs.rvas = relocs;
    c.relocs.count = 3;

    /* the import slot is another function's */
    imp.name = "Beep";
    CHECK_STATUS(&c, &obj, ST_REFERENT);
    imp.name = "Sleep";

    /* a byte differs */
    img[0x200 + 0x15] = 0xC2;
    CHECK_STATUS(&c, &obj, ST_DIFF);
    img[0x200 + 0x15] = 0xC3;

    /* a referent with no public */
    char *saved = obj.symbols[4].name;
    obj.symbols[4].name = "_g_other";
    CHECK_STATUS(&c, &obj, ST_MATCHQ);
    obj.symbols[4].name = saved;

    /* the data CRC of the original object differs: an addend */
    c.tabs.contribs[0].data_crc ^= 1;
    CHECK_STATUS(&c, &obj, ST_CRC);
    c.tabs.contribs[0].data_crc ^= 1;

    /* the contribution is larger */
    c.tabs.funcs[0].contrib_size = 28;
    CHECK_STATUS(&c, &obj, ST_SIZE);
    c.tabs.funcs[0].contrib_size = 24;

    CHECK_STATUS(&c, &obj, ST_MATCH);

    /* the gate: each field's value from our referent (the call through g's only thunk, the global, the string
     * where the target has the same content, the import slot) is the image's */
    umap_set(&c.ilt_first, 0x401200, 0x401100);
    umap_set(&c.ilt_count, 0x401200, 1);
    CHECK_U64(linked_mismatches(&c, &obj, img), 0);
    /* g with no thunk: the linker would call it directly, and the gate's bytes differ from the image's */
    umap_free(&c.ilt_first);
    umap_free(&c.ilt_count);
    CHECK_U64(linked_mismatches(&c, &obj, img), 1);
    /* g with two thunks: the one the target's field reaches */
    umap_set(&c.ilt_first, 0x401200, 0x401180);
    umap_set(&c.ilt_count, 0x401200, 2);
    CHECK_U64(linked_mismatches(&c, &obj, img), 0);
    umap_free(&c.ilt_first);
    umap_free(&c.ilt_count);

    test_find();
    if (test_data_annotations(dir)) return 1;

    /* the relocation CRC: a section whose relocations all name externals is checked */
    obj.sections[0].relocs[2].symbol = 8; /* the string's field names __imp__Sleep@4: externals only */
    CHECK(contrib_reloc_crc_comparable(&obj, 1));
    obj.sections[0].relocs[2].symbol = 7;

    /* -ZI's __LINE__Var names end in a hash of the compiled source's path: ours becomes the original's */
    CHECK_U64(source_path_hash("C:\\SourceCode\\ASURA_ROOT\\Asura\\PC-CLI\\Core\\Asura_Windows.cpp"), 0x1fd7e91d);
    char *t = translate_suffix("?__LINE__Var@?1??F@@YAXXZ@4JA@917a4a0e", 0x917a4a0e, 0x1fd7e91d);
    CHECK_STR(t, "?__LINE__Var@?1??F@@YAXXZ@4JA@1fd7e91d");
    free(t);
    CHECK(translate_suffix("?g_x@@3HA", 0x917a4a0e, 0x1fd7e91d) == NULL);

    dis_close(c.dis);
    umap_free(&c.import_by_iat);
    pdbtab_free(&c.tabs);
    pe_free(&c.pe);
    coff_free(&obj);
    return 0;
}

TEST_MAIN(run_tests)
