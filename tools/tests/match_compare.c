/* match.exe's comparison on a synthetic object, image and PDB tables: a call through an incremental-link thunk
 * (REL32), a global by its public (DIR32), a string by content (DIR32 to a static), an import slot (DIR32 to
 * __imp_), then one defect at a time: each status the referent checks can give. Then the relocation CRC model on
 * sections cl wrote. No target needed. */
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
enum { OBJ_SIZE = 369, IMG_SIZE = 0x1200, BASE = 0x400000, STORED_CRC = 170 + 36 };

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
 * 170..350 (.text's second aux record, at STORED_CRC, holds cl's relocation CRC), string table 350..369 */
static void build_object(u8 *o) {
    memset(o, 0, OBJ_SIZE);
    put16(o, COFF_MACHINE_I386);
    put16(o + 2, 2);
    put32(o + 8, 170);
    put32(o + 12, 10);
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
    static const u32 rel[4][3] = {{1, 4, COFF_REL_I386_REL32},
                                  {6, 5, COFF_REL_I386_DIR32},
                                  {11, 8, COFF_REL_I386_DIR32},
                                  {17, 9, COFF_REL_I386_DIR32}};
    for (int i = 0; i < 4; i++) {
        put32(o + 124 + 10 * i, rel[i][0]);
        put32(o + 128 + 10 * i, rel[i][1]);
        put16(o + 132 + 10 * i, (u16)rel[i][2]);
    }
    memcpy(o + 164, "hello", 6);
    u8 *sym = o + 170;
    symbol(sym, ".text", 0, 1, 0, COFF_CLASS_STATIC, 2);
    section_aux(sym + 18, 24, 4, COFF_COMDAT_ANY);
    memset(sym + 36, 0, 18); /* the relocation CRC: set once the object is parsed */
    symbol(sym + 54, "_f", 0, 1, 0x20, COFF_CLASS_EXTERNAL, 0);
    symbol(sym + 72, "_g", 0, 0, 0x20, COFF_CLASS_EXTERNAL, 0);
    symbol(sym + 90, "_g_data", 0, 0, 0, COFF_CLASS_EXTERNAL, 0);
    symbol(sym + 108, ".rdata", 0, 2, 0, COFF_CLASS_STATIC, 1);
    section_aux(sym + 126, 6, 0, 0);
    symbol(sym + 144, "$SG1", 0, 2, 0, COFF_CLASS_STATIC, 0);
    symbol(sym + 162, "", 0, 0, 0x20, COFF_CLASS_EXTERNAL, 0);
    put32(sym + 162 + 4, 4); /* "__imp__Sleep@4" at offset 4 of the string table */
    put32(o + 350, 19);
    memcpy(o + 354, "__imp__Sleep@4", 15);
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
                                            "0x00401800\t_g_data\n0x00401900\t??_C@_05THEIRS@hello?$AA@\n"));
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
        "void Foo::Bar(int i)\n"
        "// vtable: 0x019194F0\n"
        "// stop: test\n"
        "class Asura_Tracking_Handle_List : public Asura_Handle_List\n"
        "{\n"
        "    // addr: 0x00B3B6E0\n"
        "    virtual void ReleaseHandle(int);\n"
        "};\n"
        "// addr: 0x01000048\n"
        "extern void (__cdecl *g_pfnOther)(int);\n";
    REQUIRE(fs_write_atomic(path, text, sizeof text - 1));
    AnnotList l = {0};
    StrList errors = {0};
    REQUIRE(annot_scan(path, &l, &errors));
    CHECK_U64(errors.len, 0);
    REQUIRE(l.len == 10);
    CHECK(l.data[0].kind == ANNOT_DATA && !l.data[0].stop);
    CHECK_STR(l.data[0].def_name, "Asura_Viewport::s_bChanged");
    CHECK(l.data[1].stop);
    CHECK_STR(l.data[1].def_name, "Asura_Viewport::s_iWidth");
    CHECK_STR(l.data[2].def_name, "szNAME");
    CHECK_STR(l.data[3].def_name, "g_afTable");
    CHECK_STR(l.data[4].def_name, "g_pfnCallback");
    CHECK_STR(l.data[5].def_name, "g_xArray");
    CHECK(l.data[6].kind == ANNOT_MATCH);
    CHECK_STR(l.data[6].def_name, "Foo::Bar");
    CHECK(l.data[7].kind == ANNOT_VTABLE && l.data[7].stop);
    CHECK_STR(l.data[7].def_name, "Asura_Tracking_Handle_List");
    CHECK(l.data[8].kind == ANNOT_ADDR);
    CHECK_STR(l.data[8].def_name, "ReleaseHandle");
    CHECK(l.data[9].kind == ANNOT_ADDR);
    CHECK(strcmp(l.data[9].def_name, "g_pfnOther") == 0 ||
          (l.data[9].alt_name && strcmp(l.data[9].alt_name, "g_pfnOther") == 0));
    annot_list_free(&l);
    strlist_free(&errors);
    free(path);
    return 0;
}

/* A code COMDAT of one function named comdat, with n relocations (to undefined symbols), for the CRC model. */
typedef struct {
    u32 offset;
    u16 type;
    const char *name;
} ModelReloc;

static u32 model_crc(const char *comdat, const ModelReloc *rel, u32 n) {
    static CoffSymbol syms[64];
    static CoffReloc relocs[64];
    static CoffSection sec;
    memset(syms, 0, sizeof syms);
    syms[0].name = ".text";
    syms[0].section = 1;
    syms[0].storage_class = COFF_CLASS_STATIC;
    syms[0].aux_kind = COFF_AUX_SECTION;
    syms[0].section_def.selection = COFF_COMDAT_NODUPLICATES;
    syms[1].name = (char *)comdat;
    syms[1].section = 1;
    syms[1].type = 0x20;
    syms[1].storage_class = COFF_CLASS_EXTERNAL;
    for (u32 i = 0; i < n; i++) {
        syms[2 + i].name = (char *)rel[i].name;
        syms[2 + i].storage_class = rel[i].name[0] == '$' ? COFF_CLASS_STATIC : COFF_CLASS_EXTERNAL;
        relocs[i] = (CoffReloc){rel[i].offset, 2 + i, rel[i].type};
    }
    memset(&sec, 0, sizeof sec);
    sec.name = ".text";
    sec.characteristics = 0x60501020; /* code, COMDAT */
    sec.nrelocs = (u16)n;
    sec.relocs = relocs;
    Coff obj;
    memset(&obj, 0, sizeof obj);
    obj.sections = &sec;
    obj.nsections = 1;
    obj.symbols = syms;
    obj.nsymbols = 2 + n;
    return contrib_reloc_crc(&obj, 1, NULL);
}

/* the relocation CRC model against CRCs cl wrote: short names as their 8-byte field, the runs of 10, 20, 40 */
static void test_reloc_crc_model(void) {
    /* __Asura_OutputToDebugger (0x013F1640): our compile's stored CRC and the PDB's contribution CRC */
    static const ModelReloc logf[] = {{0x09, COFF_REL_I386_REL32, "__chkstk"},
                                      {0x23, COFF_REL_I386_DIR32, "___security_cookie"},
                                      {0x49, COFF_REL_I386_REL32, "?Asura_PrintfToBfr@@YAIPADPBD0I_N@Z"},
                                      {0x71, COFF_REL_I386_DIR32, "__imp__OutputDebugStringA@4"},
                                      {0x78, COFF_REL_I386_REL32, "__RTC_CheckEsp"},
                                      {0x8B, COFF_REL_I386_DIR32,
                                       "??_C@_0BN@NAELDIGI@logfiles?2debugger_output?4txt?$AA@"},
                                      {0x90, COFF_REL_I386_REL32, "?__Asura_Logfile_Retail_PreFormatted@@YAXPBD0I@Z"},
                                      {0x9D, COFF_REL_I386_DIR32, "$LN6"},
                                      {0xA2, COFF_REL_I386_REL32, "@_RTC_CheckStackVars@8"},
                                      {0xB1, COFF_REL_I386_REL32, "@__security_check_cookie@4"},
                                      {0xBE, COFF_REL_I386_REL32, "__RTC_CheckEsp"},
                                      {0xCC, COFF_REL_I386_DIR32, "$LN5"},
                                      {0xD8, COFF_REL_I386_DIR32, "$LN4"}};
    CHECK_U64(model_crc("?__Asura_OutputToDebugger@@YAXPBDZZ", logf, COUNTOF(logf)), 0x26596D8C);
    /* void F() { char b[4]; M0(b); ... M29(b); }: 35 relocations, cl's stored CRC */
    static char names[30][16];
    ModelReloc many[35];
    for (u32 i = 0; i < 30; i++) {
        snprintf(names[i], sizeof names[i], "?M%u@@YAXPAD@Z", i);
        many[i] = (ModelReloc){0x23 + 12 * i, COFF_REL_I386_REL32, names[i]};
    }
    many[30] = (ModelReloc){0x18C, COFF_REL_I386_DIR32, "$LN5"};
    many[31] = (ModelReloc){0x191, COFF_REL_I386_REL32, "@_RTC_CheckStackVars@8"};
    many[32] = (ModelReloc){0x1A3, COFF_REL_I386_REL32, "__RTC_CheckEsp"};
    many[33] = (ModelReloc){0x1B0, COFF_REL_I386_DIR32, "$LN4"};
    many[34] = (ModelReloc){0x1BC, COFF_REL_I386_DIR32, "$LN3"};
    CHECK_U64(model_crc("?F@@YAXXZ", many, 35), 0x6BFF3B38);
}

/* ---- repeated function-local statics and back-reference resolution -------------------------------------------- */

/* Synthetic COFF in memory: code section 1 (24 bytes), .bss section 2 (uninitialised).
 * Tests: (1) back-reference mismatch (?ucIgnore@?5??Create@Foo@@SAPAV2@H@Z@4EA vs ?Create@Foo@@SAPAV1@H@Z),
 * (2) two ucIgnore statics in one function with out-of-order VAs in locals.tsv,
 * (3) swapped pairing -> REFERENT, (4) count mismatch (1 vs 2) -> REFERENT. */
static int test_local_statics(const char *base_dir) {
    char *dir = path_join(base_dir, "local_statics");
    REQUIRE(fs_mkdirs(dir));
    /* Create@Foo: mov al, [ucIgnore]; ret (6 bytes)
     * Check@Foo:  mov al, [ucIgnore1]; mov al, [ucIgnore2]; ret (11 bytes) */
    static u8 code_create[6] = {0xA0, 0, 0, 0, 0, 0xC3};
    static u8 code_check[11] = {0xA0, 0, 0, 0, 0, 0xA0, 0, 0, 0, 0, 0xC3};
    static u8 img[IMG_SIZE];
    build_image(img);
    u8 *t = img + 0x200;
    memcpy(t + 0x000, code_create, sizeof code_create);
    put32(t + 0x001, 0x401800); /* Create's ucIgnore */
    memcpy(t + 0x100, code_check, sizeof code_check);
    put32(t + 0x101, 0x401910); /* Check's first ucIgnore (higher VA!) */
    put32(t + 0x106, 0x401900); /* Check's second ucIgnore (lower VA!) */

    REQUIRE(write_table(dir, "modules.tsv", "# mod\tobject\tsource\tcwd\tcmd\n0\tfoo.obj\tC:/foo.cpp\tC:/\t-Od\n"));
    REQUIRE(write_table(dir, "functions.tsv",
                        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\n"
                        "0x00401000\t6\t6\tgproc\tFoo::Create\t?Create@Foo@@SAPAV1@H@Z\t0\tfoo.obj\n"
                        "0x00401100\t11\t11\tgproc\tFoo::Check\t?Check@Foo@@SAXXZ\t0\tfoo.obj\n"));
    REQUIRE(write_table(dir, "publics.tsv",
                        "# va\tname\n"
                        "0x00401000\t?Create@Foo@@SAPAV1@H@Z\n"
                        "0x00401100\t?Check@Foo@@SAXXZ\n"));
    REQUIRE(write_table(dir, "globals.tsv",
                        "# va\tkind\tname\tmod\tfunc_va\tsize\tcontrib_mod\n"
                        "0x00401800\tldata\tucIgnore\t0\t0x00401000\t1\t0\n"
                        "0x00401900\tldata\tucIgnore\t0\t0x00401100\t1\t0\n"
                        "0x00401910\tldata\tucIgnore\t0\t0x00401100\t1\t0\n"));
    REQUIRE(write_table(dir, "locals.tsv",
                        "# func_va\tkind\toffset\tregister\ttype_hex\ttype_name\tname\tdepth\tlength\tdecl\tva\n"
                        "0x00401000\tldata\t\t\t0x0020\tunsigned char\tucIgnore\t1\t\tstatic unsigned char ucIgnore\t0x00401800\n"
                        "0x00401100\tldata\t\t\t0x0020\tunsigned char\tucIgnore\t1\t\tstatic unsigned char ucIgnore\t0x00401910\n"
                        "0x00401100\tldata\t\t\t0x0020\tunsigned char\tucIgnore\t1\t\tstatic unsigned char ucIgnore\t0x00401900\n"));
    REQUIRE(write_table(dir, "contribs.tsv", "# va\tsize\tmod\tdata_crc_hex\treloc_crc_hex\n"));
    REQUIRE(write_table(dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));

    Ctx c;
    memset(&c, 0, sizeof c);
    REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
    c.have_tabs = true;
    REQUIRE(pe_parse(&c.pe, img, sizeof img, "local_statics.exe"));
    c.have_pe = true;
    static u32 rels[3] = {0x1001, 0x1101, 0x1106};
    c.relocs.rvas = rels;
    c.relocs.count = 3;
    c.dis = dis_open();

    /* Build in-memory Coff with 3 sections: sec1=Create, sec2=Check, sec3=.bss */
    CoffSection secs[3];
    memset(secs, 0, sizeof secs);
    CoffReloc r_create[1] = {{1, 2, COFF_REL_I386_DIR32}};
    CoffReloc r_check[2] = {{1, 3, COFF_REL_I386_DIR32}, {6, 4, COFF_REL_I386_DIR32}};
    secs[0] = (CoffSection){.name = ".text",
                            .raw_size = 6,
                            .nrelocs = 1,
                            .characteristics = COFF_SCN_CNT_CODE | COFF_SCN_LNK_COMDAT,
                            .data = code_create,
                            .relocs = r_create};
    secs[1] = (CoffSection){.name = ".text",
                            .raw_size = 11,
                            .nrelocs = 2,
                            .characteristics = COFF_SCN_CNT_CODE | COFF_SCN_LNK_COMDAT,
                            .data = code_check,
                            .relocs = r_check};
    secs[2] = (CoffSection){.name = ".bss", .raw_size = 3, .characteristics = COFF_SCN_CNT_UNINIT_DATA};
    CoffSymbol syms[5];
    memset(syms, 0, sizeof syms);
    syms[0] = (CoffSymbol){.name = "?Create@Foo@@SAPAV1@H@Z",
                           .section = 1,
                           .type = 0x20,
                           .storage_class = COFF_CLASS_EXTERNAL};
    syms[1] = (CoffSymbol){.name = "?Check@Foo@@SAXXZ",
                           .section = 2,
                           .type = 0x20,
                           .storage_class = COFF_CLASS_EXTERNAL};
    syms[2] = (CoffSymbol){.name = "?ucIgnore@?5??Create@Foo@@SAPAV2@H@Z@4EA",
                           .value = 0,
                           .section = 3,
                           .storage_class = COFF_CLASS_STATIC};
    syms[3] = (CoffSymbol){.name = "?ucIgnore@?5??Check@Foo@@SAXXZ@4EA",
                           .value = 1,
                           .section = 3,
                           .storage_class = COFF_CLASS_STATIC};
    syms[4] = (CoffSymbol){.name = "?ucIgnore@?BA@??Check@Foo@@SAXXZ@4EA",
                           .value = 2,
                           .section = 3,
                           .storage_class = COFF_CLASS_STATIC};
    Coff obj = {0};
    obj.sections = secs;
    obj.nsections = 3;
    obj.symbols = syms;
    obj.nsymbols = 5;

    UnitResult r;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    REQUIRE(r.nfuncs == 2);
    CHECK(r.funcs[0].status == ST_MATCH); /* Create: back-ref SAPAV2 vs SAPAV1 resolved */
    CHECK(r.funcs[1].status == ST_MATCH); /* Check: two ucIgnore paired in locals.tsv order (0x401910, 0x401900) */
    u32 val = 0;
    CHECK(reloc_linked_value(&c, &obj, 2, 0, 0x401100, &r.funcs[1].relocs[0], &val) && val == 0x401910);
    CHECK(reloc_linked_value(&c, &obj, 2, 0, 0x401100, &r.funcs[1].relocs[1], &val) && val == 0x401900);
    unit_result_free(&r);

    /* Swapped in the target (0x401900 first, 0x401910 second): must be REFERENT */
    put32(t + 0x101, 0x401900);
    put32(t + 0x106, 0x401910);
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    REQUIRE(r.nfuncs == 2);
    CHECK(r.funcs[1].status == ST_REFERENT);
    unit_result_free(&r);
    put32(t + 0x101, 0x401910);
    put32(t + 0x106, 0x401900);

    /* Count mismatch: our object has only 1 ucIgnore (used twice) while the PDB has 2 -> REFERENT */
    r_check[1].symbol = 3;
    obj.nsymbols = 4;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    REQUIRE(r.nfuncs == 2);
    CHECK(r.funcs[1].status == ST_REFERENT);
    unit_result_free(&r);

    dis_close(c.dis);
    for (size_t i = 0; i < c.nlocal_statics; i++) free(c.local_statics[i].name);
    free(c.local_statics);
    umap_free(&c.local_statics_first);
    pdbtab_free(&c.tabs);
    pe_free(&c.pe);
    free(dir);
    return 0;
}

/* ---- uninitialised data reached through its section's symbol -------------------------------------------------- */

/* WinMain: mov al, [.bss + 1] (by_name: mov al, [ucIgnore], at .bss + 1); ret. The module's .bss contribution is at
 * 0x401800, 3 bytes. */
static Status bss_place_status(const char *base_dir, const char *name, const char *local, bool by_name, u32 field, u32 bss_size,
                               const char *record) {
    char *dir = path_join(base_dir, name);
    if (!fs_mkdirs(dir)) return ST_COUNT;
    static u8 code[6] = {0xA0, 1, 0, 0, 0, 0xC3};
    code[1] = by_name ? 0 : 1;
    static u8 img[IMG_SIZE];
    build_image(img);
    u8 *t = img + 0x200;
    memcpy(t, code, sizeof code);
    put32(t + 1, field);
    char contribs[256], globals[256];
    snprintf(contribs, sizeof contribs,
             "# va\tsize\tcharacteristics_hex\tmod\tdata_crc_hex\treloc_crc_hex\n"
             "0x00401000\t6\t0x60500020\t0\t\t\n0x00401800\t%u\t0xC0100080\t0\t\t\n"
             "0x00401900\t8\t0xC0100080\t1\t\t\n",
             bss_size);
    snprintf(globals, sizeof globals, "# va\tkind\tname\tmod\tfunc_va\tsize\tcontrib_mod\n%s", record);
    if (!write_table(dir, "modules.tsv",
                     "# mod\tobject\tsource\tcwd\tcmd\n0\tfoo.obj\tC:/foo.cpp\tC:/\t-Od\n"
                     "1\tbar.obj\tC:/bar.cpp\tC:/\t-Od\n") ||
        !write_table(dir, "functions.tsv",
                     "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\n"
                     "0x00401000\t6\t6\tgproc\tWinMain\t_WinMain@16\t0\tfoo.obj\n") ||
        !write_table(dir, "publics.tsv", "# va\tname\n0x00401000\t_WinMain@16\n") ||
        !write_table(dir, "globals.tsv", globals) ||
        !write_table(dir, "locals.tsv",
                     "# func_va\tkind\toffset\tregister\ttype_hex\ttype_name\tname\tdepth\tlength\tdecl\tva\n") ||
        !write_table(dir, "contribs.tsv", contribs) || !write_table(dir, "thunks.tsv", "# va\tsize\ttarget_va\n")) {
        return ST_COUNT;
    }
    Ctx c;
    memset(&c, 0, sizeof c);
    if (!pdbtab_load(&c.tabs, dir, PDBTAB_ALL) || !pe_parse(&c.pe, img, sizeof img, "bss_place.exe")) return ST_COUNT;
    c.have_tabs = c.have_pe = true;
    static u32 rels[1] = {0x1001};
    c.relocs.rvas = rels;
    c.relocs.count = 1;
    c.dis = dis_open();
    CoffReloc r_main[1] = {{1, by_name ? 2 : 1, COFF_REL_I386_DIR32}};
    CoffSection secs[2];
    memset(secs, 0, sizeof secs);
    secs[0] = (CoffSection){.name = ".text",
                            .raw_size = 6,
                            .nrelocs = 1,
                            .characteristics = COFF_SCN_CNT_CODE | COFF_SCN_LNK_COMDAT,
                            .data = code,
                            .relocs = r_main};
    secs[1] = (CoffSection){.name = ".bss", .raw_size = 3, .characteristics = COFF_SCN_CNT_UNINIT_DATA};
    CoffSymbol syms[3];
    memset(syms, 0, sizeof syms);
    syms[0] = (CoffSymbol){.name = "_WinMain@16", .section = 1, .type = 0x20, .storage_class = COFF_CLASS_EXTERNAL};
    syms[1] = (CoffSymbol){.name = ".bss", .section = 2, .storage_class = COFF_CLASS_STATIC, .aux_kind = COFF_AUX_SECTION};
    char sym[64];
    snprintf(sym, sizeof sym, "?%s@?2??WinMain@@9@16@4EA", local);
    syms[2] = (CoffSymbol){.name = sym,
                           .value = 1,
                           .section = 2,
                           .storage_class = COFF_CLASS_STATIC};
    Coff obj = {0};
    obj.sections = secs;
    obj.nsections = 2;
    obj.symbols = syms;
    obj.nsymbols = 3;
    UnitResult r;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    Status st = r.nfuncs == 1 ? r.funcs[0].status : ST_COUNT;
    u32 val = 0;
    if (st == ST_MATCH && !(reloc_linked_value(&c, &obj, 1, 0, 0x401000, &r.funcs[0].relocs[0], &val) && val == field)) {
        st = ST_COUNT;
    }
    unit_result_free(&r);
    dis_close(c.dis);
    for (size_t i = 0; i < c.nlocal_statics; i++) free(c.local_statics[i].name);
    free(c.local_statics);
    umap_free(&c.local_statics_first);
    pdbtab_free(&c.tabs);
    pe_free(&c.pe);
    free(dir);
    return st;
}

static int test_bss_place(const char *dir) {
    const char *own = "0x00401801\tldata\tucIgnore\t0\t0x00401000\t1\t0\n";
    const char *other = "0x00401801\tldata\tucIgnore\t0\t0x00401400\t1\t0\n";
    const char *renamed = "0x00401801\tldata\tg_bOther\t0\t\t1\t0\n";
    for (int by_name = 0; by_name < 2; by_name++) {
        CHECK(bss_place_status(dir, "bss_unnamed", "ucIgnore", by_name, 0x401801, 3, "") == ST_MATCH);
        CHECK(bss_place_status(dir, "bss_offset", "ucIgnore", by_name, 0x401802, 3, "") == ST_REFERENT);
        CHECK(bss_place_status(dir, "bss_size", "ucIgnore", by_name, 0x401801, 4, "") == ST_MATCHQ);
        CHECK(bss_place_status(dir, "bss_module", "ucIgnore", by_name, 0x401901, 3, "") == ST_MATCHQ);
        CHECK(bss_place_status(dir, "bss_other_func", "ucIgnore", by_name, 0x401801, 3, other) == ST_REFERENT);
        CHECK(bss_place_status(dir, "bss_other_name", "ucIgnore", by_name, 0x401801, 3, renamed) == ST_REFERENT);
    }
    CHECK(bss_place_status(dir, "bss_named", "ucIgnore", false, 0x401801, 3, own) == ST_MATCH);
    /* $S1 where the PDB has $S4: the same guard word, another number */
    CHECK(bss_place_status(dir, "bss_guard", "$S1", true, 0x401801, 3, "0x00401801\tldata\t$S4\t0\t\t1\t0\n") == ST_MATCH);
    CHECK(bss_place_status(dir, "bss_guard_other", "$S1", true, 0x401801, 3, renamed) == ST_REFERENT);
    return 0;
}

/* ---- the statics of a dropped static function ------------------------------------------------------------------ */

/* Maths::Lerp is a static function the object does not define; cl kept its two initialised statics, which the PDB has
 * at module scope in module 0. Module 1 has none. */
static int test_dropped_statics(const char *base_dir) {
    char *dir = path_join(base_dir, "dropped_statics");
    REQUIRE(fs_mkdirs(dir));
    static u8 img[IMG_SIZE];
    build_image(img);
    u8 *t = img + 0x200;
    t[0xA00] = t[0xA01] = 0;
    REQUIRE(write_table(dir, "modules.tsv",
                        "# mod\tobject\tsource\tcwd\tcmd\n0\tfoo.obj\tC:/foo.cpp\tC:/\t-Od\n"
                        "1\tbar.obj\tC:/bar.cpp\tC:/\t-Od\n"));
    REQUIRE(write_table(dir, "functions.tsv", "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\n"));
    REQUIRE(write_table(dir, "publics.tsv", "# va\tname\n"));
    REQUIRE(write_table(dir, "globals.tsv",
                        "# va\tkind\tname\ttype_name\tmod\tfunc_va\tsize\tcontrib_mod\n"
                        "0x00401A00\tldata\tucIgnore\tunsigned char\t0\t\t1\t0\n"
                        "0x00401A01\tldata\tucIgnore\tunsigned char\t0\t\t1\t0\n"));
    REQUIRE(write_table(dir, "locals.tsv",
                        "# func_va\tkind\toffset\tregister\ttype_hex\ttype_name\tname\tdepth\tlength\tdecl\tva\n"));
    REQUIRE(write_table(dir, "contribs.tsv",
                        "# va\tsize\tcharacteristics_hex\tmod\tdata_crc_hex\treloc_crc_hex\n"
                        "0x00401A00\t2\t0xC0000080\t0\t\t\n"));
    REQUIRE(write_table(dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));

    Ctx c;
    memset(&c, 0, sizeof c);
    REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
    c.have_tabs = true;
    REQUIRE(pe_parse(&c.pe, img, sizeof img, "dropped_statics.exe"));
    c.have_pe = true;
    c.dis = dis_open();

    static u8 bytes[2] = {0, 0};
    CoffSection secs[1];
    memset(secs, 0, sizeof secs);
    secs[0] = (CoffSection){.name = ".bss", .raw_size = 2, .characteristics = 0xC0000080u};
    /* the later address first: pairs go by address, not by symbol order */
    CoffSymbol syms[2];
    memset(syms, 0, sizeof syms);
    syms[0] = (CoffSymbol){.name = "?ucIgnore@?BH@??Lerp@Maths@@YAMMMM@Z@4EA",
                           .value = 1,
                           .section = 1,
                           .storage_class = COFF_CLASS_STATIC};
    syms[1] = (CoffSymbol){.name = "?ucIgnore@?8??Lerp@Maths@@YAMMMM@Z@4EA",
                           .value = 0,
                           .section = 1,
                           .storage_class = COFF_CLASS_STATIC};
    Coff obj = {.sections = secs, .nsections = 1, .symbols = syms, .nsymbols = 2};

    /* a true pair */
    UnitResult r;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    REQUIRE(r.ndata == 2);
    CHECK(r.data[0].status == ST_MATCH && r.data[0].va == 0x401A00 && r.data[0].sec_offset == 0);
    CHECK(r.data[1].status == ST_MATCH && r.data[1].va == 0x401A01 && r.data[1].sec_offset == 1);
    unit_result_free(&r);

    /* a module that must not have it */
    compare_unit(&c, &c.tabs.modules[1], &obj, &r);
    REQUIRE(r.ndata == 2);
    CHECK(r.data[0].status == ST_EXTRA && r.data[1].status == ST_EXTRA);
    unit_result_free(&r);

    /* a wrong count: one of ours for the PDB's two */
    obj.nsymbols = 1;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    REQUIRE(r.ndata == 3);
    CHECK(r.data[0].status == ST_MISSING && r.data[1].status == ST_MISSING);
    CHECK(r.data[2].status == ST_EXTRA);
    unit_result_free(&r);
    obj.nsymbols = 2;

    /* a wrong value: the target's second byte is not zero */
    t[0xA01] = 1;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    REQUIRE(r.ndata == 2);
    CHECK(r.data[0].status == ST_MATCH && r.data[1].status == ST_DIFF);
    unit_result_free(&r);
    t[0xA01] = 0;

    /* a wrong section: ours is initialised data */
    secs[0] = (CoffSection){.name = ".data", .raw_size = 2, .characteristics = 0xC0000040u, .data = bytes};
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    REQUIRE(r.ndata == 2);
    CHECK(r.data[0].status == ST_DIFF && r.data[1].status == ST_DIFF);
    unit_result_free(&r);
    secs[0] = (CoffSection){.name = ".bss", .raw_size = 2, .characteristics = 0xC0000080u};

    /* a wrong type: ours is a bool */
    syms[0].name = "?ucIgnore@?BH@??Lerp@Maths@@YAMMMM@Z@4_NA";
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    REQUIRE(r.ndata == 2);
    CHECK(r.data[0].status == ST_MATCH && r.data[1].status == ST_DIFF);
    unit_result_free(&r);
    syms[0].name = "?ucIgnore@?BH@??Lerp@Maths@@YAMMMM@Z@4EA";

    /* a wrong size: ours has one byte left in its section, the target's record has four */
    ((PdbGlobal *)&c.tabs.globals[1])->size = 4;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    REQUIRE(r.ndata == 2);
    CHECK(r.data[1].status == ST_SIZE);
    unit_result_free(&r);

    dis_close(c.dis);
    pdbtab_free(&c.tabs);
    pe_free(&c.pe);
    free(dir);
    return 0;
}

/* ---- module-local static helper copies in SHARED functions ----------------------------------------------------- */

static int test_shared_static_helpers(const char *base_dir) {
    char *dir = path_join(base_dir, "shared_helpers");
    REQUIRE(fs_mkdirs(dir));
    /* Vec::Zero (SHARED, kept in mod 1): call _mm_zero; ret (6 bytes)
     * _mm_zero (static inline in header): ret (1 byte) */
    static u8 code_zero[6] = {0xE8, 0, 0, 0, 0, 0xC3};
    static u8 code_helper[1] = {0xC3};
    static u8 img[IMG_SIZE];
    build_image(img);
    u8 *t = img + 0x200;
    memcpy(t + 0x000, code_zero, sizeof code_zero);
    put32(t + 0x001, 0x401100 - (0x401000 + 5)); /* calls ILT 0x401100 -> mod 1's _mm_zero at 0x401300 */
    t[0x100] = 0xE9;
    put32(t + 0x101, 0x401300 - (0x401100 + 5));
    t[0x200] = 0xC3; /* mod 0's _mm_zero */
    t[0x300] = 0xC3; /* mod 1's _mm_zero */
    t[0x400] = 0xC3; /* mod 1's _mm_other */

    REQUIRE(write_table(dir, "modules.tsv",
                        "# mod\tobject\tsource\tcwd\tcmd\n"
                        "0\ta.obj\tC:/a.cpp\tC:/\t-Od\n"
                        "1\tb.obj\tC:/b.cpp\tC:/\t-Od\n"));
    REQUIRE(write_table(dir, "functions.tsv",
                        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\tfile\tline\n"
                        "0x00401000\t6\t6\tgproc\tVec::Zero\t?Zero@Vec@@QAEXXZ\t1\tb.obj\tc:\\\\h.h\t249\n"
                        "0x00401200\t1\t1\tlproc\t_mm_zero\t\t0\ta.obj\tc:\\\\h.h\t92\n"
                        "0x00401300\t1\t1\tlproc\t_mm_zero\t\t1\tb.obj\tc:\\\\h.h\t92\n"
                        "0x00401400\t1\t1\tlproc\t_mm_other\t\t1\tb.obj\tc:\\\\h.h\t100\n"));
    REQUIRE(write_table(dir, "publics.tsv", "# va\tname\n0x00401000\t?Zero@Vec@@QAEXXZ\n"));
    REQUIRE(write_table(dir, "globals.tsv", "# va\tkind\tname\tmod\n"));
    REQUIRE(write_table(dir, "contribs.tsv", "# va\tsize\tmod\tdata_crc_hex\treloc_crc_hex\n"));
    REQUIRE(write_table(dir, "thunks.tsv", "# va\tsize\ttarget_va\n0x00401100\t5\t0x00401300\n"));

    Ctx c;
    memset(&c, 0, sizeof c);
    REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
    c.have_tabs = true;
    umap_set(&c.ilt_first, 0x401300, 0x401100);
    umap_set(&c.ilt_count, 0x401300, 1);
    REQUIRE(pe_parse(&c.pe, img, sizeof img, "shared_helpers.exe"));
    c.have_pe = true;
    c.dis = dis_open();

    CoffReloc rel[1] = {{1, 1, COFF_REL_I386_REL32}};
    CoffSection secs[2] = {
        {.name = ".text",
         .raw_size = 6,
         .nrelocs = 1,
         .characteristics = COFF_SCN_CNT_CODE | COFF_SCN_LNK_COMDAT,
         .data = code_zero,
         .relocs = rel},
        {.name = ".text",
         .raw_size = 1,
         .characteristics = COFF_SCN_CNT_CODE | COFF_SCN_LNK_COMDAT,
         .data = code_helper},
    };
    CoffSymbol syms[2] = {
        {.name = "?Zero@Vec@@QAEXXZ", .section = 1, .type = 0x20, .storage_class = COFF_CLASS_EXTERNAL},
        {.name = "?_mm_zero@@YAXXZ", .section = 2, .type = 0x20, .storage_class = COFF_CLASS_STATIC},
    };
    Coff obj = {0};
    obj.sections = secs;
    obj.nsections = 2;
    obj.symbols = syms;
    obj.nsymbols = 2;

    /* Same name and same header line -> SHARED MATCH, and gate links to mod 1's ILT */
    UnitResult r;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    FuncResult *fz = unit_result_find(&r, "Vec::Zero");
    REQUIRE(fz != NULL);
    CHECK(fz->shared && fz->status == ST_MATCH);
    u32 val = 0;
    CHECK(reloc_linked_value(&c, &obj, 1, 0, 0x401000, &fz->relocs[0], &val) && val == 0x401100 - (0x401000 + 5));
    unit_result_free(&r);

    /* Different header line (99 vs 92) -> must remain REFERENT */
    c.tabs.funcs[1].line = 99;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    fz = unit_result_find(&r, "Vec::Zero");
    REQUIRE(fz != NULL);
    CHECK(fz->shared && fz->status == ST_REFERENT);
    unit_result_free(&r);
    c.tabs.funcs[1].line = 92;

    /* Different defining file (c:\a.cpp vs c:\h.h) -> must remain REFERENT */
    const char *orig_file = c.tabs.funcs[1].file;
    c.tabs.funcs[1].file = "c:\\a.cpp";
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    fz = unit_result_find(&r, "Vec::Zero");
    REQUIRE(fz != NULL);
    CHECK(fz->shared && fz->status == ST_REFERENT);
    unit_result_free(&r);
    c.tabs.funcs[1].file = orig_file;

    /* Target calls a differently named static (_mm_other at 0x401400) -> REFERENT */
    put32(t + 0x001, 0x401400 - (0x401000 + 5));
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    fz = unit_result_find(&r, "Vec::Zero");
    REQUIRE(fz != NULL);
    CHECK(fz->shared && fz->status == ST_REFERENT);
    unit_result_free(&r);

    dis_close(c.dis);
    umap_free(&c.ilt_first);
    umap_free(&c.ilt_count);
    pdbtab_free(&c.tabs);
    pe_free(&c.pe);
    free(dir);
    return 0;
}

/* ---- vtables holding _purecall (PDB_THUNK routed through ILT in the gate) -------------------------------------- */

static int test_purecall_vtable_gate(const char *base_dir) {
    char *dir = path_join(base_dir, "purecall_vt");
    REQUIRE(fs_mkdirs(dir));
    static u8 vt_bytes[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    static u8 img[IMG_SIZE];
    build_image(img);
    u8 *t = img + 0x200;
    /* vtable at 0x401800: slot 0 -> ILT 0x401100 (_purecall thunk at 0x401500),
     * slot 1 -> ILT 0x401110 (dtor gproc at 0x401600) */
    put32(t + 0x800, 0x401100);
    put32(t + 0x804, 0x401110);
    t[0x100] = 0xE9;
    put32(t + 0x101, 0x401500 - (0x401100 + 5));
    t[0x110] = 0xE9;
    put32(t + 0x111, 0x401600 - (0x401110 + 5));
    t[0x500] = 0xC3;
    t[0x600] = 0xC3;

    REQUIRE(write_table(dir, "modules.tsv", "# mod\tobject\tsource\tcwd\tcmd\n0\tm.obj\tC:/m.cpp\tC:/\t-Od\n"));
    REQUIRE(write_table(dir, "functions.tsv",
                        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\n"
                        "0x00401500\t6\t6\tthunk\t_purecall\t__purecall\t1\tImport:MSVCR90.dll\n"
                        "0x00401600\t1\t1\tgproc\tBase::`scalar deleting destructor'\t??_GBase@@UAEPAXI@Z\t0\tm.obj\n"));
    REQUIRE(write_table(dir, "publics.tsv",
                        "# va\tname\n"
                        "0x00401500\t__purecall\n"
                        "0x00401600\t??_GBase@@UAEPAXI@Z\n"
                        "0x00401800\t??_7Base@@6B@\n"));
    REQUIRE(write_table(dir, "globals.tsv", "# va\tkind\tname\tmod\n"));
    REQUIRE(write_table(dir, "contribs.tsv", "# va\tsize\tmod\tcharacteristics_hex\tdata_crc_hex\treloc_crc_hex\n"
                                             "0x00401800\t8\t0\t0x40301040\t0x00000000\t0x00000000\n"));
    REQUIRE(write_table(dir, "thunks.tsv",
                        "# va\tsize\ttarget_va\n"
                        "0x00401100\t5\t0x00401500\n"
                        "0x00401110\t5\t0x00401600\n"));

    Ctx c;
    memset(&c, 0, sizeof c);
    REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
    c.have_tabs = true;
    umap_set(&c.ilt_first, 0x401500, 0x401100);
    umap_set(&c.ilt_count, 0x401500, 1);
    umap_set(&c.ilt_first, 0x401600, 0x401110);
    umap_set(&c.ilt_count, 0x401600, 1);
    REQUIRE(pe_parse(&c.pe, img, sizeof img, "purecall_vt.exe"));
    c.have_pe = true;
    static u32 rels[2] = {0x1800, 0x1804};
    c.relocs.rvas = rels;
    c.relocs.count = 2;
    c.dis = dis_open();

    CoffReloc vrels[2] = {{0, 1, COFF_REL_I386_DIR32}, {4, 2, COFF_REL_I386_DIR32}};
    CoffSection sec = {.name = ".rdata",
                       .raw_size = 8,
                       .nrelocs = 2,
                       .characteristics = COFF_SCN_CNT_INIT_DATA | COFF_SCN_LNK_COMDAT,
                       .data = vt_bytes,
                       .relocs = vrels};
    CoffSymbol syms[3] = {
        {.name = "??_7Base@@6B@", .section = 1, .storage_class = COFF_CLASS_EXTERNAL},
        {.name = "__purecall", .section = COFF_SYM_UNDEFINED, .type = 0x20, .storage_class = COFF_CLASS_EXTERNAL},
        {.name = "??_GBase@@UAEPAXI@Z",
         .section = COFF_SYM_UNDEFINED,
         .type = 0x20,
         .storage_class = COFF_CLASS_EXTERNAL},
    };
    Coff obj = {0};
    obj.sections = &sec;
    obj.nsections = 1;
    obj.symbols = syms;
    obj.nsymbols = 3;

    UnitResult r;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    DataResult *vt = NULL;
    for (size_t i = 0; i < r.ndata; i++) {
        if (r.data[i].kind == DATA_VTABLE) vt = &r.data[i];
    }
    REQUIRE(vt != NULL);
    CHECK(vt->status == ST_MATCH);
    REQUIRE(vt->nrelocs == 2);
    u32 slot0 = 0, slot1 = 0;
    CHECK(reloc_linked_value(&c, &obj, 1, 0, 0x401800, &vt->relocs[0], &slot0) && slot0 == 0x401100);
    CHECK(reloc_linked_value(&c, &obj, 1, 0, 0x401800, &vt->relocs[1], &slot1) && slot1 == 0x401110);
    unit_result_free(&r);

    dis_close(c.dis);
    umap_free(&c.ilt_first);
    umap_free(&c.ilt_count);
    pdbtab_free(&c.tabs);
    pe_free(&c.pe);
    free(dir);
    return 0;
}

/* ---- copies of a claimed header static (INSTANCE) ---------------------------------------------------------------- */

static int test_header_static_copies(const char *base_dir) {
    char *dir = path_join(base_dir, "static_copies");
    REQUIRE(fs_mkdirs(dir));
    REQUIRE(write_table(dir, "modules.tsv",
                        "# mod\tobject\tsource\tcwd\tcmd\n0\tu.obj\tC:/u.cpp\tC:/\t-Od\n1\tv.obj\tC:/v.cpp\tC:/\t-Od\n"));
    REQUIRE(write_table(
        dir, "functions.tsv",
        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\tfile\tline\tsig\tnparams\n"
        "0x00402000\t16\t16\tlproc\tMaths::Abs\t\t1\tv.obj\tc:\\\\maths.h\t50\tfloat (float)\t1\n"
        "0x00402020\t16\t16\tlproc\tMaths::Abs\t\t0\tu.obj\tc:\\\\maths.h\t50\tfloat (float)\t1\n"   /* the copy */
        "0x00402040\t16\t16\tlproc\tMaths::Abs\t\t0\tu.obj\tc:\\\\maths.h\t60\tint (int)\t1\n"       /* an overload */
        "0x00402060\t16\t16\tlproc\tMaths::Sqrt\t\t1\tv.obj\tc:\\\\maths.h\t70\tfloat (float)\t1\n"
        "0x00402080\t16\t16\tlproc\tMaths::Sqrt\t\t0\tu.obj\tc:\\\\maths.h\t70\tfloat (float)\t1\n"  /* not MATCH */
        "0x004020A0\t16\t16\tlproc\tMaths::Min\t\t1\tv.obj\tc:\\\\maths.h\t80\tint (int, int)\t2\n"
        "0x004020C0\t16\t16\tlproc\tMaths::Min\t\t0\tu.obj\tc:\\\\maths.h\t80\tint (int, int)\t2\n"  /* stopped */
        "0x004020E0\t16\t16\tgproc\tMaths::Max\t?m1\t1\tv.obj\tc:\\\\maths.h\t90\tint (int, int)\t2\n"
        "0x00402100\t16\t16\tgproc\tMaths::Max\t?m2\t0\tu.obj\tc:\\\\maths.h\t90\tint (int, int)\t2\n" /* no static */
        "0x00402120\t16\t16\tlproc\tHelper\t\t0\tu.obj\tc:\\\\u.cpp\t10\tvoid ()\t0\n"));             /* unannotated */
    REQUIRE(write_table(dir, "publics.tsv", "# va\tname\n"));
    REQUIRE(write_table(dir, "globals.tsv", "# va\tkind\tname\tmod\n"));
    REQUIRE(write_table(dir, "contribs.tsv", "# va\tsize\tmod\tdata_crc_hex\treloc_crc_hex\n"));
    REQUIRE(write_table(dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));

    Ctx c;
    memset(&c, 0, sizeof c);
    c.root = dir;
    REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
    c.have_tabs = true;

    char *path = path_join(dir, "maths.h");
    static const char src[] = "// match: 0x00402000\n"
                              "static inline float Abs(float x) { return x < 0.0f ? -x : x; }\n"
                              "// match: 0x00402060\n"
                              "static inline float Sqrt(float x) { return x; }\n"
                              "// match: 0x004020A0\n"
                              "// stop: a reason\n"
                              "static inline int Min(int a, int b) { return a < b ? a : b; }\n"
                              "// match: 0x004020E0\n"
                              "inline int Max(int a, int b) { return a > b ? a : b; }\n";
    REQUIRE(fs_write_atomic(path, src, sizeof src - 1));
    AnnotList annots = {0};
    StrList errors = {0};
    REQUIRE(annot_scan(path, &annots, &errors));
    CHECK_U64(errors.len, 0);
    REQUIRE(annots.len == 4);

    /* unit u's own copies: only the MATCH copy of the claimed static counts */
    static const u32 vas[] = {0x00402020, 0x00402040, 0x00402080, 0x004020C0, 0x00402100, 0x00402120};
    FuncResult funcs[6];
    memset(funcs, 0, sizeof funcs);
    for (size_t i = 0; i < 6; i++) {
        const PdbFunc *f = pdbtab_func_at(&c.tabs, vas[i]);
        REQUIRE(f);
        funcs[i] = (FuncResult){.pdb = f, .va = vas[i], .status = vas[i] == 0x00402080 ? ST_DIFF : ST_MATCH};
    }
    UnitResult r;
    memset(&r, 0, sizeof r);
    r.funcs = funcs;
    r.nfuncs = 6;
    Unit u = {0};
    u.path = "u.cpp";
    u.mod = &c.tabs.modules[0];
    CHECK_U64(annot_check(&c, &u, &annots, &r, &errors), 0);
    CHECK_U64(errors.len, 0);
    CHECK(!funcs[0].claimed && funcs[0].instance && funcs[0].instance_of == 0x00402000);
    for (size_t i = 1; i < 6; i++) CHECK(!funcs[i].claimed && !funcs[i].instance);
    annot_list_free(&annots);
    strlist_free(&errors);
    pdbtab_free(&c.tabs);
    free(path);
    free(dir);
    return 0;
}

/* ---- conversions to the class's template argument, and functions of the toolchain's headers -------------------- */

static int test_template_conversions(void) {
    CHECK(annot_names_agree("Wrap<Foo>::operator Foo &", "operator T &", true));
    CHECK(annot_names_agree("Wrap<Foo>::operator Foo const &", "operator const T &", true));
    CHECK(annot_names_agree("Wrap<Foo>::operator Foo const &", "Wrap::operator T const &", true));
    CHECK(annot_names_agree("N::Pair<A,B<C> >::operator B<C> *", "Pair<K,V>::operator V *", true));
    CHECK(!annot_names_agree("Wrap<Foo>::operator Foo &", "operator const T &", true));
    CHECK(!annot_names_agree("Wrap<Foo>::operator Foo const &", "operator T &", true));
    CHECK(!annot_names_agree("Wrap<Foo>::operator Foo &", "Other::operator T &", true));
    CHECK(!annot_names_agree("Wrap<Foo>::operator Bar &", "operator T &", true)); /* not the class's argument */
    CHECK(!annot_names_agree("Foo::operator Bar &", "operator T &", true));       /* not a template */
    CHECK(!annot_names_agree("Wrap<Foo>::operator Foo &", "operator T &", false));

    PdbFunc a = {.va = 0x1000, .name = "Wrap<Foo>::operator Foo &", .file = "c:\\w.h", .sig = "", .line = 5};
    PdbFunc b = {.va = 0x2000, .name = "Wrap<Bar>::operator Bar &", .file = "c:\\w.h", .sig = "", .line = 5};
    PdbFunc d = {.va = 0x3000, .name = "Wrap<Bar>::operator Bar const &", .file = "c:\\w.h", .sig = "", .line = 5};
    CHECK(annot_same_definition(&a, &b));
    CHECK(!annot_same_definition(&a, &d));

    PdbFunc crt = {.name = "sqrtf", .file = "c:\\program files (x86)\\microsoft visual studio 9.0\\vc\\include\\math.h"};
    PdbFunc sdk = {.name = "f", .file = "c:\\program files\\microsoft sdks\\windows\\v6.0a\\include\\winbase.h"};
    CHECK(func_auto_counts(&crt));
    CHECK(func_auto_counts(&sdk));
    CHECK(!func_auto_counts(&a));
    return 0;
}

/* ---- template annotations (with INSTANCE reporting) and all C++03 operator names ------------------------------- */

static int test_template_and_operator_annotations(const char *base_dir) {
    char *dir = path_join(base_dir, "tpl_ops");
    REQUIRE(fs_mkdirs(dir));
    REQUIRE(write_table(dir, "modules.tsv", "# mod\tobject\tsource\tcwd\tcmd\n0\tu.obj\tC:/u.cpp\tC:/\t-Od\n"));
    REQUIRE(write_table(
        dir, "functions.tsv",
        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\tfile\tline\tnparams\n"
        "0x00402000\t16\t16\tgproc\tAsura_Endian::SwapBytes<unsigned int>\t?s1\t0\tu.obj\tc:\\\\endian.h\t93\t1\n"
        "0x00402020\t16\t16\tgproc\tAsura_Endian::SwapBytes<int>\t?s2\t0\tu.obj\tc:\\\\endian.h\t93\t1\n"
        "0x00402040\t16\t16\tgproc\tAsura_Endian::SwapBytes<short>\t?s3\t0\tu.obj\tc:\\\\endian.h\t93\t1\n"
        "0x00402100\t16\t16\tgproc\tListNode<Item>::ListNode<Item>\t?n1\t0\tu.obj\tc:\\\\list.h\t298\t0\n"
        "0x00402120\t16\t16\tgproc\tList<Item>::~List<Item>\t?l1\t0\tu.obj\tc:\\\\list.h\t345\t0\n"
        "0x00402140\t16\t16\tgproc\tAlloc::Allocate<Node<Item> >\t?a1\t0\tu.obj\tc:\\\\alloc.h\t47\t1\n"
        "0x00402200\t16\t16\tgproc\toperator new\t?nw\t0\tu.obj\tc:\\\\mem.h\t8\t4\n"
        "0x00402220\t16\t16\tgproc\toperator new[]\t?nwa\t0\tu.obj\tc:\\\\mem.h\t9\t4\n"
        "0x00402240\t16\t16\tgproc\toperator delete[]\t?dla\t0\tu.obj\tc:\\\\mem.h\t10\t1\n"
        "0x00402260\t16\t16\tgproc\tFoo::operator void const *\t?op1\t0\tu.obj\tc:\\\\foo.h\t10\t0\n"
        "0x00402280\t16\t16\tgproc\tFoo::operator Bar const &\t?op2\t0\tu.obj\tc:\\\\foo.h\t11\t0\n"
        "0x004022A0\t16\t16\tgproc\tFoo::operator Bar &\t?op3\t0\tu.obj\tc:\\\\foo.h\t12\t0\n"
        "0x004022C0\t16\t16\tgproc\tStream::operator<<<256>\t?op4\t0\tu.obj\tc:\\\\foo.h\t13\t1\n"
        "0x004022E0\t16\t16\tgproc\tIter::operator<List<int> > Adapter<List<int> >\t?op5\t0\tu.obj\tc:\\\\foo.h\t14\t0\n"
        "0x00402300\t16\t16\tgproc\tFoo::operator()\t?op6\t0\tu.obj\tc:\\\\foo.h\t15\t2\n"
        "0x00402320\t16\t16\tgproc\tFoo::operator[]\t?op7\t0\tu.obj\tc:\\\\foo.h\t16\t1\n"
        "0x00402340\t16\t16\tgproc\tFoo::operator->\t?op8\t0\tu.obj\tc:\\\\foo.h\t17\t0\n"));
    REQUIRE(write_table(dir, "publics.tsv", "# va\tname\n"));
    REQUIRE(write_table(dir, "globals.tsv", "# va\tkind\tname\tmod\n"));
    REQUIRE(write_table(dir, "contribs.tsv", "# va\tsize\tmod\tdata_crc_hex\treloc_crc_hex\n"));
    REQUIRE(write_table(dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));

    Ctx c;
    memset(&c, 0, sizeof c);
    c.root = dir;
    REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
    c.have_tabs = true;

    /* Valid annotations: templates + all operators */
    char *good_path = path_join(dir, "good.h");
    static const char good_src[] =
        "// match: 0x00402000\n"
        "template<class T> static T SwapBytes(const T xValue)\n"
        "{ return xValue; }\n"
        "// match: 0x00402100\n"
        "template<class T>\n"
        "ListNode<T>::ListNode()\n"
        "{}\n"
        "// match: 0x00402120\n"
        "~List()\n"
        "{}\n"
        "// match: 0x00402140\n"
        "template<class T>\n"
        "void Allocate(T *&pxData) {}\n"
        "// addr: 0x00402200\n"
        "void *operator new(unsigned int uNumBytes, const char *szFile, int iLine, unsigned int uReturnAddr);\n"
        "// addr: 0x00402220\n"
        "void *operator new[](unsigned int uNumBytes, const char *szFile, int iLine, unsigned int uReturnAddr);\n"
        "// addr: 0x00402240\n"
        "void operator delete[](void *pMem);\n"
        "// match: 0x00402260\n"
        "operator const void *() const { return 0; }\n"
        "// match: 0x00402280\n"
        "operator const Bar &() const { return m_b; }\n"
        "// match: 0x004022C0\n"
        "template<class T> Stream &operator<<(const T &x) { return *this; }\n"
        "// match: 0x004022E0\n"
        "template<class T> operator Adapter<T>() const { return Adapter<T>(); }\n"
        "// match: 0x00402300\n"
        "void Foo::operator()(int a, int b) {}\n"
        "// match: 0x00402320\n"
        "int &Foo::operator[](unsigned int i) { return m_a[i]; }\n"
        "// match: 0x00402340\n"
        "Foo *Foo::operator->() const { return m_p; }\n";
    REQUIRE(fs_write_atomic(good_path, good_src, sizeof good_src - 1));

    AnnotList annots = {0};
    StrList errors = {0};
    REQUIRE(annot_scan(good_path, &annots, &errors));
    CHECK_U64(errors.len, 0);
    REQUIRE(annots.len == 14);
    CHECK_STR(annots.data[5].def_name, "operator new[]");
    CHECK_U64(annots.data[5].nparams, 4);
    CHECK_STR(annots.data[6].def_name, "operator delete[]");
    CHECK_STR(annots.data[7].def_name, "operator const void *");
    CHECK_STR(annots.data[11].def_name, "Foo::operator()");
    CHECK_U64(annots.data[11].nparams, 2);

    /* Build a UnitResult with SwapBytes<unsigned int> (MATCH, annotated), SwapBytes<int> (MATCH, other instance),
     * and SwapBytes<short> (DIFF, other instance not MATCH). */
    FuncResult funcs[3];
    memset(funcs, 0, sizeof funcs);
    funcs[0] = (FuncResult){.pdb = &c.tabs.funcs[0], .va = 0x00402000, .status = ST_MATCH};
    funcs[1] = (FuncResult){.pdb = &c.tabs.funcs[1], .va = 0x00402020, .status = ST_MATCH};
    funcs[2] = (FuncResult){.pdb = &c.tabs.funcs[2], .va = 0x00402040, .status = ST_DIFF};
    UnitResult r;
    memset(&r, 0, sizeof r);
    r.funcs = funcs;
    r.nfuncs = 3;
    Unit u = {0};
    u.path = "other.cpp";
    u.mod = &c.tabs.modules[0];

    u32 failed = annot_check(&c, &u, &annots, &r, &errors);
    CHECK_U64(failed, 0);
    CHECK_U64(errors.len, 0);
    CHECK(funcs[0].claimed && !funcs[0].instance);
    CHECK(!funcs[1].claimed && funcs[1].instance && funcs[1].instance_of == 0x00402000);
    CHECK(!funcs[2].claimed && !funcs[2].instance); /* DIFF instance is not marked INSTANCE */
    annot_list_free(&annots);
    strlist_free(&errors);

    /* Negative checks: wrong parameter count on template, operator new[] vs operator new, const & vs & */
    char *bad_path = path_join(dir, "bad.h");
    static const char bad_src[] =
        "// match: 0x00402000\n"
        "static void SwapBytes(void *p, unsigned int n) {}\n" /* 2 params vs PDB's 1 */
        "// addr: 0x00402200\n"
        "void *operator new[](unsigned int u, const char *f, int l, unsigned int r);\n" /* new[] vs new */
        "// match: 0x004022A0\n"
        "operator const Bar &() const { return m_b; }\n"; /* const & vs non-const & */
    REQUIRE(fs_write_atomic(bad_path, bad_src, sizeof bad_src - 1));
    REQUIRE(annot_scan(bad_path, &annots, &errors));
    CHECK_U64(errors.len, 0);
    annot_check(&c, &u, &annots, &r, &errors);
    CHECK_U64(errors.len, 3);
    annot_list_free(&annots);
    strlist_free(&errors);

    pdbtab_free(&c.tabs);
    free(good_path);
    free(bad_path);
    free(dir);
    return 0;
}

/* ---- Item 1: function-local static guard ($S1) and compiler-generated SEH table (__sehtable$) ------------------ */

static int test_guard_and_sehtable(const char *base_dir) {
    char *dir = path_join(base_dir, "guard_seh");
    REQUIRE(fs_mkdirs(dir));
    /* code at 0x401000: mov eax, [0x401800 ($S1)]; push 0x401810 (__sehtable$); ret -> 11 bytes */
    static u8 code[11] = {0xA1, 0, 0, 0, 0, 0x68, 0, 0, 0, 0, 0xC3};
    static u8 seh[8] = {0xFE, 0xFF, 0xFF, 0xFF, 0x01, 0x02, 0x03, 0x04};
    static u8 img[IMG_SIZE];
    build_image(img);
    u8 *t = img + 0x200;
    memcpy(t, code, sizeof code);
    put32(t + 1, 0x401800); /* $S1 in .bss (zero) */
    put32(t + 6, 0x401810); /* __sehtable$ in .rdata */
    memcpy(t + 0x810, seh, sizeof seh);

    REQUIRE(write_table(dir, "modules.tsv", "# mod\tobject\tsource\tcwd\tcmd\n0\tm.obj\tC:/m.cpp\tC:/\t-Od\n"));
    REQUIRE(write_table(dir, "functions.tsv",
                        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\n"
                        "0x00401000\t11\t11\tgproc\tSetName\t?SetName@@YAXXZ\t0\tm.obj\n"));
    REQUIRE(write_table(dir, "publics.tsv", "# va\tname\n0x00401000\t?SetName@@YAXXZ\n"));
    REQUIRE(write_table(dir, "globals.tsv",
                        "# va\tkind\tname\ttype_name\tmod\tfunc_va\tsize\tcontrib_mod\n"
                        "0x00401800\tldata\t$S1\tunsigned int\t0\t\t4\t0\n"));
    REQUIRE(write_table(dir, "contribs.tsv",
                        "# va\tsize\tmod\tcharacteristics_hex\tdata_crc_hex\treloc_crc_hex\n"
                        "0x00401800\t4\t0\t0xC0300080\t0x00000000\t0x00000000\n"));
    REQUIRE(write_table(dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));

    Ctx c;
    memset(&c, 0, sizeof c);
    REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
    c.have_tabs = true;
    REQUIRE(pe_parse(&c.pe, img, sizeof img, "guard_seh.exe"));
    c.have_pe = true;
    static u32 rels[2] = {0x1001, 0x1006};
    c.relocs.rvas = rels;
    c.relocs.count = 2;
    c.dis = dis_open();

    CoffReloc frels[2] = {{1, 1, COFF_REL_I386_DIR32}, {6, 2, COFF_REL_I386_DIR32}};
    CoffSection secs[3] = {
        {.name = ".text", .raw_size = 11, .nrelocs = 2, .characteristics = COFF_SCN_CNT_CODE, .data = code, .relocs = frels},
        {.name = ".bss", .raw_size = 4, .characteristics = COFF_SCN_CNT_UNINIT_DATA | 0xC0000000u, .data = NULL},
        {.name = ".rdata", .raw_size = 8, .characteristics = COFF_SCN_CNT_INIT_DATA | 0x40000000u, .data = seh},
    };
    CoffSymbol syms[3] = {
        {.name = "?SetName@@YAXXZ", .section = 1, .type = 0x20, .storage_class = COFF_CLASS_EXTERNAL},
        {.name = "?$S1@?8??SetName@@YAXXZ@4IA", .section = 2, .storage_class = COFF_CLASS_STATIC},
        {.name = "__sehtable$?SetName@@YAXXZ", .section = 3, .storage_class = COFF_CLASS_STATIC},
    };
    Coff obj = {0};
    obj.sections = secs;
    obj.nsections = 3;
    obj.symbols = syms;
    obj.nsymbols = 3;

    UnitResult r;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    CHECK_U64(r.counts[ST_MATCH], 1);
    CHECK_U64(r.global_counts[ST_MATCH], 1);
    CHECK_U64(r.global_counts[ST_MISSING], 0);
    CHECK_U64(r.global_counts[ST_EXTRA], 0);
    REQUIRE(r.ndata == 1 && r.data[0].kind == DATA_GLOBAL);
    CHECK_STR(r.data[0].name, "$S1");
    CHECK(r.data[0].status == ST_MATCH && r.data[0].auto_count);
    /* verify linked values splice exact */
    u32 v0 = 0, v1 = 0;
    CHECK(reloc_linked_value(&c, &obj, 1, 0, 0x401000, &r.funcs[0].relocs[0], &v0) && v0 == 0x401800);
    CHECK(reloc_linked_value(&c, &obj, 1, 0, 0x401000, &r.funcs[0].relocs[1], &v1) && v1 == 0x401810);
    unit_result_free(&r);

    dis_close(c.dis);
    pdbtab_free(&c.tabs);
    pe_free(&c.pe);
    free(dir);
    return 0;
}

/* ---- Item 2: .rtc sections associated with a SHARED COMDAT (kept in target vs dropped by linker) --------------- */

static int test_shared_comdat_rtc(const char *base_dir) {
    char *dir = path_join(base_dir, "shared_rtc");
    REQUIRE(fs_mkdirs(dir));
    static u8 code[1] = {0xC3};
    static u8 rtc_data[4] = {0, 0, 0, 0};
    static u8 img[IMG_SIZE];
    build_image(img);
    u8 *t = img + 0x200;
    t[0x000] = 0xC3;         /* SHARED vector constructor iterator at 0x401000 */
    t[0x500] = 0xC3;         /* _RTC_InitBase at 0x401500 */
    put32(t + 0x800, 0x401500); /* .rtc$IMZ at 0x401800 */

    REQUIRE(write_table(dir, "modules.tsv",
                        "# mod\tobject\tsource\tcwd\tcmd\n"
                        "0\tm.obj\tC:/m.cpp\tC:/\t-Od\n"
                        "1\tother.obj\tC:/other.cpp\tC:/\t-Od\n"));
    REQUIRE(write_table(dir, "functions.tsv",
                        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\n"
                        "0x00401000\t1\t1\tgproc\t`vector constructor iterator'\t??_H@YGXPAX@Z\t1\tother.obj\n"
                        "0x00401500\t1\t1\tgproc\t_RTC_InitBase\t__RTC_InitBase\t1\tother.obj\n"));
    REQUIRE(write_table(dir, "publics.tsv",
                        "# va\tname\n"
                        "0x00401000\t??_H@YGXPAX@Z\n"
                        "0x00401500\t__RTC_InitBase\n"));
    REQUIRE(write_table(dir, "globals.tsv", "# va\tkind\tname\tmod\n"));
    REQUIRE(write_table(dir, "contribs.tsv",
                        "# va\tsize\tmod\tcharacteristics_hex\tdata_crc_hex\treloc_crc_hex\n"
                        "0x00401800\t4\t0\t0x40301040\t0x00000000\t0x00000000\n"));
    REQUIRE(write_table(dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));

    Ctx c;
    memset(&c, 0, sizeof c);
    REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
    c.have_tabs = true;
    REQUIRE(pe_parse(&c.pe, img, sizeof img, "shared_rtc.exe"));
    c.have_pe = true;
    static u32 rels[1] = {0x1800};
    c.relocs.rvas = rels;
    c.relocs.count = 1;
    c.dis = dis_open();

    CoffReloc rrel = {0, 3, COFF_REL_I386_DIR32};
    CoffSection secs[2] = {
        {.name = ".text", .raw_size = 1, .characteristics = COFF_SCN_CNT_CODE | COFF_SCN_LNK_COMDAT, .data = code},
        {.name = ".rtc$IMZ",
         .raw_size = 4,
         .nrelocs = 1,
         .characteristics = 0x40301040u,
         .data = rtc_data,
         .relocs = &rrel},
    };
    CoffSymbol syms[4] = {
        {.name = "??_H@YGXPAX@Z", .section = 1, .type = 0x20, .storage_class = COFF_CLASS_EXTERNAL},
        {.name = ".rtc$IMZ",
         .section = 2,
         .storage_class = COFF_CLASS_STATIC,
         .aux_kind = COFF_AUX_SECTION,
         .section_def = {.length = 4, .nrelocs = 1, .number = 1, .selection = COFF_COMDAT_ASSOCIATIVE}},
        {.name = "__RTC_InitBase.rtc$IMZ", .section = 2, .storage_class = COFF_CLASS_STATIC},
        {.name = "__RTC_InitBase", .section = COFF_SYM_UNDEFINED, .type = 0x20, .storage_class = COFF_CLASS_EXTERNAL},
    };
    Coff obj = {0};
    obj.sections = secs;
    obj.nsections = 2;
    obj.symbols = syms;
    obj.nsymbols = 4;

    /* Target kept .rtc$IMZ in mod 0 even though section 1 is SHARED -> must MATCH */
    UnitResult r;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    CHECK_U64(r.shared_counts[ST_MATCH], 1);
    CHECK_U64(r.rtc_counts[ST_MATCH], 1);
    CHECK_U64(r.rtc_counts[ST_MISSING], 0);
    CHECK_U64(r.rtc_counts[ST_EXTRA], 0);
    unit_result_free(&r);

    /* Target dropped .rtc$IMZ (no contrib in mod 0) -> skipped without EXTRA or MISSING */
    c.tabs.contribs[0].mod = 1;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    CHECK_U64(r.rtc_counts[ST_MATCH], 0);
    CHECK_U64(r.rtc_counts[ST_MISSING], 0);
    CHECK_U64(r.rtc_counts[ST_EXTRA], 0);
    unit_result_free(&r);

    dis_close(c.dis);
    pdbtab_free(&c.tabs);
    pe_free(&c.pe);
    free(dir);
    return 0;
}

/* ---- the initializer pointers the linker merged ---------------------------------------------------------------- */

typedef struct {
    const char *var, *name;   /* the static: its symbol and its undecorated name */
    const char *pdb_name;     /* the kept pointer's static in the PDB, NULL for no kept pointer */
    int kept_mod;             /* the module of the kept pointer */
    int kept_again;           /* a second pointer of that name */
    int static_mod;           /* the module that kept the static */
    const char *crc_symbol;   /* the symbol the kept pointer's relocation names, NULL for ours */
    u32 image_target;         /* where the image's kept pointer points */
    bool init_differs;        /* our dynamic initializer is not a MATCH */
    bool not_comdat;          /* our pointer is not in a COMDAT */
    bool other_target;        /* our pointer points at another function */
    u8 selection;             /* the static's COMDAT selection */
    bool bad_base_reloc;      /* the image has no base relocation at the kept pointer */
} MergedCase;

#define MERGED_CASE                                                                                                    \
    {                                                                                                                  \
        .var = "?s_xPool@?$Search@H@@2HA", .name = "Search<int>::s_xPool", .pdb_name = "Search<int>::s_xPool",         \
        .kept_mod = 1, .static_mod = 1, .image_target = 0x401200, .selection = COFF_COMDAT_ANY                         \
    }

/* The verdict of an object whose pointer (0x401800 is the kept one) the PDB does not have in module 0. A `$S1` guard
 * word stands beside it, which stays EXTRA in every case. */
static int merged_case(const char *base_dir, const MergedCase *mc, Status want, const char *why) {
    char *dir = path_join(base_dir, "merged");
    REQUIRE(fs_mkdirs(dir));
    static u8 code[2] = {0x90, 0xC3}, other_code[1] = {0xC3}, zero[4];
    static u8 img[IMG_SIZE], aux[36];
    build_image(img);
    u8 *t = img + 0x200;
    t[0x000] = mc->init_differs ? 0xCC : 0x90; /* module 0's dynamic initializer */
    t[0x001] = 0xC3;
    t[0x100] = 0xC3; /* a function of module 0 */
    t[0x200] = 0x90; /* module 1's dynamic initializer */
    t[0x201] = 0xC3;
    t[0x300] = 0xC3; /* a function of module 1 */
    put32(t + 0x800, mc->image_target);

    char *init = xprintf("??__E%s@@YAXXZ", mc->var);
    char *pointer = xprintf("?s_xPool$initializer$%s0P6AXXZA", mc->var + strlen("?s_xPool"));
    /* "...@@2HA": the pointer's type replaces the static's */
    char *tail = strstr(pointer, "2HA");
    REQUIRE(tail);
    memmove(tail, tail + 3, strlen(tail + 3) + 1);

    CoffReloc rel = {0, mc->other_target ? 1 : 0, COFF_REL_I386_DIR32};
    CoffSection secs[5] = {
        {.name = ".text", .raw_size = 2, .characteristics = 0x60501020u, .data = code},
        {.name = ".text", .raw_size = 1, .characteristics = 0x60501020u, .data = other_code},
        {.name = ".bss", .raw_size = 4, .characteristics = 0xC0301080u},
        {.name = ".CRT$XCU",
         .raw_size = 4,
         .nrelocs = 1,
         .characteristics = mc->not_comdat ? 0x40300040u : 0x40301040u,
         .data = zero,
         .relocs = &rel},
        {.name = ".bss", .raw_size = 4, .characteristics = 0xC0300080u},
    };
    CoffSymbol syms[7] = {
        {.name = init, .section = 1, .type = 0x20, .storage_class = COFF_CLASS_STATIC},
        {.name = "?Other@@YAXXZ", .section = 2, .type = 0x20, .storage_class = COFF_CLASS_EXTERNAL},
        {.name = ".bss",
         .section = 3,
         .storage_class = COFF_CLASS_STATIC,
         .aux_kind = COFF_AUX_SECTION,
         .section_def = {.length = 4, .selection = mc->selection}},
        {.name = (char *)mc->var, .section = 3, .storage_class = COFF_CLASS_EXTERNAL},
        {.name = ".CRT$XCU",
         .section = 4,
         .storage_class = COFF_CLASS_STATIC,
         .naux = 2,
         .aux = aux,
         .aux_kind = COFF_AUX_SECTION,
         .section_def = {.length = 4, .nrelocs = 1, .number = 3, .selection = COFF_COMDAT_ASSOCIATIVE}},
        {.name = pointer, .section = 4, .storage_class = COFF_CLASS_STATIC},
        {.name = "?$S1@?1??Other@@YAXXZ@4IA", .section = 5, .storage_class = COFF_CLASS_STATIC},
    };
    Coff obj = {.sections = secs, .nsections = 5, .symbols = syms, .nsymbols = 7};
    memset(aux, 0, sizeof aux);
    put32(aux + 18, contrib_reloc_crc(&obj, 4, NULL));
    const char *names[1] = {mc->crc_symbol};
    u32 rcrc = contrib_reloc_crc(&obj, 4, mc->crc_symbol ? names : NULL);

    REQUIRE(write_table(dir, "modules.tsv",
                        "# mod\tobject\tsource\tcwd\tcmd\n0\tm.obj\tC:/m.cpp\tC:/\t-Od\n"
                        "1\tother.obj\tC:/other.cpp\tC:/\t-Od\n2\tthird.obj\tC:/third.cpp\tC:/\t-Od\n"));
    char *funcs = xprintf("# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\n"
                          "0x00401000\t2\t2\tlproc\t`dynamic initializer for '%s''\t\t0\tm.obj\n"
                          "0x00401100\t1\t1\tgproc\tOther\t?Other@@YAXXZ\t0\tm.obj\n"
                          "0x00401200\t2\t2\tlproc\t`dynamic initializer for '%s''\t\t1\tother.obj\n"
                          "0x00401300\t1\t1\tgproc\tFar\t?Far@@YAXXZ\t1\tother.obj\n",
                          mc->name, mc->name);
    REQUIRE(write_table(dir, "functions.tsv", funcs));
    char *pubs = xprintf("# va\tname\n0x00401100\t?Other@@YAXXZ\n0x00401300\t?Far@@YAXXZ\n0x00401900\t%s\n", mc->var);
    REQUIRE(write_table(dir, "publics.tsv", pubs));
    StrBuf globals = {0}, contribs = {0};
    sb_puts(&globals, "# va\tkind\tname\ttype_name\tmod\tfunc_va\tsize\tcontrib_mod\n");
    sb_printf(&globals, "0x00401900\tgdata\t%s\tint\t-1\t\t4\t%d\n", mc->name, mc->static_mod);
    sb_puts(&contribs, "# va\tsize\tmod\tcharacteristics_hex\tdata_crc_hex\treloc_crc_hex\n");
    for (int i = 0; mc->pdb_name && i < 1 + mc->kept_again; i++) {
        int mod = mc->kept_mod + i;
        sb_printf(&globals, "0x%08X\tldata\t%s$initializer$\tvoid (__cdecl *)()\t%d\t\t4\t%d\n", 0x401800 + 4 * i,
                  mc->pdb_name, mod, mod);
        sb_printf(&contribs, "0x%08X\t4\t%d\t0x40301040\t0x00000000\t0x%08X\n", 0x401800 + 4 * i, mod, rcrc);
    }
    sb_printf(&contribs, "0x00401900\t4\t%d\t0xC0301080\t0x00000000\t0x00000000\n", mc->static_mod);
    REQUIRE(write_table(dir, "globals.tsv", sb_cstr(&globals)));
    REQUIRE(write_table(dir, "contribs.tsv", sb_cstr(&contribs)));
    REQUIRE(write_table(dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));

    Ctx c;
    memset(&c, 0, sizeof c);
    REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
    c.have_tabs = true;
    REQUIRE(pe_parse(&c.pe, img, sizeof img, "merged.exe"));
    c.have_pe = true;
    static u32 rels[1];
    rels[0] = 0x1800;
    c.relocs.rvas = rels;
    c.relocs.count = mc->bad_base_reloc ? 0 : 1;
    c.dis = dis_open();

    UnitResult r;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    const DataResult *ptr = NULL, *guard = NULL;
    for (size_t i = 0; i < r.ndata; i++) {
        if (r.data[i].section == 4) ptr = &r.data[i];
        if (r.data[i].section == 5) guard = &r.data[i];
    }
    REQUIRE(ptr && ptr->detail);
    CHECK_STR(status_name(ptr->status), status_name(want));
    CHECK(!ptr->has_target && !ptr->auto_count); /* never spliced or counted */
    CHECK(strstr(ptr->detail, why) != NULL);
    if (!strstr(ptr->detail, why)) fprintf(stderr, "wanted \"%s\" in \"%s\"\n", why, ptr->detail);
    CHECK(guard && guard->status == ST_EXTRA && !strstr(guard->detail, "merged"));
    CHECK_U64(r.global_counts[ST_MERGED], want == ST_MERGED);
    CHECK_U64(r.global_counts[ST_EXTRA], want == ST_MERGED ? 1 : 2);
    unit_result_free(&r);

    dis_close(c.dis);
    pdbtab_free(&c.tabs);
    pe_free(&c.pe);
    sb_free(&globals);
    sb_free(&contribs);
    free(funcs);
    free(pubs);
    free(init);
    free(pointer);
    free(dir);
    return 0;
}

static int test_merged_pointers(const char *dir) {
    MergedCase ok = MERGED_CASE, mc = ok;
    if (merged_case(dir, &mc, ST_MERGED, "the linker kept other.obj's copy, 0x00401800")) return 1;

    mc = ok, mc.pdb_name = NULL;
    if (merged_case(dir, &mc, ST_EXTRA, "the PDB has 0 pointers of that name")) return 1;
    mc = ok, mc.kept_again = 1;
    if (merged_case(dir, &mc, ST_EXTRA, "the PDB has 2 pointers of that name")) return 1;
    mc = ok, mc.pdb_name = "Search<char>::s_xPool"; /* another instance's */
    if (merged_case(dir, &mc, ST_EXTRA, "the PDB has 0 pointers of that name")) return 1;
    mc = ok, mc.crc_symbol = "??__E?s_xPool@?$Search@D@@2HA@@YAXXZ"; /* the same name, another symbol */
    if (merged_case(dir, &mc, ST_EXTRA, "do not show the same relocation as ours")) return 1;
    mc = ok, mc.static_mod = 2;
    if (merged_case(dir, &mc, ST_EXTRA, "is not the one that kept its static")) return 1;
    mc = ok, mc.init_differs = true;
    if (merged_case(dir, &mc, ST_EXTRA, "the dynamic initializer, is DIFF in this unit")) return 1;
    mc = ok, mc.other_target = true;
    if (merged_case(dir, &mc, ST_EXTRA, "its target is not the dynamic initializer of its static")) return 1;
    mc = ok, mc.image_target = 0x401300;
    if (merged_case(dir, &mc, ST_EXTRA, "does not point at its module's dynamic initializer")) return 1;
    mc = ok, mc.image_target = 0x401000; /* ours, not the keeping module's */
    if (merged_case(dir, &mc, ST_EXTRA, "does not point at its module's dynamic initializer")) return 1;
    mc = ok, mc.bad_base_reloc = true;
    if (merged_case(dir, &mc, ST_EXTRA, "does not point at its module's dynamic initializer")) return 1;
    mc = ok, mc.not_comdat = true;
    if (merged_case(dir, &mc, ST_EXTRA, "it is not in a COMDAT associated with its static's")) return 1;
    mc = ok, mc.selection = COFF_COMDAT_NODUPLICATES;
    if (merged_case(dir, &mc, ST_EXTRA, "is not one the linker keeps any one copy of")) return 1;
    mc = ok, mc.var = "?s_xPool@Search@@2HA", mc.name = mc.pdb_name = "Search::s_xPool"; /* no template */
    if (merged_case(dir, &mc, ST_EXTRA, "it is not the pointer of a template's static")) return 1;
    return 0;
}

/* ---- Item 3: __LINE__Var of a PCH header inline function carries the PCH source path's hash -------------------- */

static int test_pch_linevar_hash(const char *base_dir) {
    char *dir = path_join(base_dir, "pch_linevar");
    REQUIRE(fs_mkdirs(dir));
    u32 pch_orig = source_path_hash("C:\\orig\\MyPch.cpp");
    u32 pch_ours = source_path_hash("E:\\ours\\MyPch.cpp");
    REQUIRE(pch_orig != pch_ours);
    char *sym_orig = xprintf("?__LINE__Var@?1??InlineFn@@YAXXZ@4JA@%08x", pch_orig);
    char *sym_ours = xprintf("?__LINE__Var@?1??InlineFn@@YAXXZ@4JA@%08x", pch_ours);

    static u8 code[6] = {0xA1, 0, 0, 0, 0, 0xC3};
    static u8 linevar[4] = {100, 0, 0, 0};
    static u8 img[IMG_SIZE];
    build_image(img);
    u8 *t = img + 0x200;
    memcpy(t, code, sizeof code);
    put32(t + 1, 0x401800);
    memcpy(t + 0x800, linevar, 4);

    CoffReloc frel = {1, 2, COFF_REL_I386_DIR32};
    static u8 aux_bytes[36];
    memset(aux_bytes, 0, sizeof aux_bytes);
    CoffSection secs[2] = {
        {.name = ".text",
         .raw_size = 6,
         .nrelocs = 1,
         .characteristics = COFF_SCN_CNT_CODE | COFF_SCN_LNK_COMDAT,
         .data = code,
         .relocs = &frel},
        {.name = ".data", .raw_size = 4, .characteristics = COFF_SCN_CNT_INIT_DATA, .data = linevar},
    };
    CoffSymbol syms[3] = {
        {.name = ".text",
         .section = 1,
         .storage_class = COFF_CLASS_STATIC,
         .naux = 2,
         .aux_kind = COFF_AUX_SECTION,
         .aux = aux_bytes},
        {.name = "?InlineFn@@YAXXZ", .section = 1, .type = 0x20, .storage_class = COFF_CLASS_EXTERNAL},
        {.name = sym_ours, .section = 2, .storage_class = COFF_CLASS_EXTERNAL},
    };
    Coff obj = {0};
    obj.sections = secs;
    obj.nsections = 2;
    obj.symbols = syms;
    obj.nsymbols = 3;

    u32 dcrc = contrib_data_crc(code, sizeof code);
    u32 rcrc_ours = contrib_reloc_crc(&obj, 1, NULL);
    const char *orig_names[1] = {sym_orig};
    u32 rcrc_theirs = contrib_reloc_crc(&obj, 1, orig_names);
    REQUIRE(rcrc_ours != rcrc_theirs);
    put32(aux_bytes + 18, rcrc_ours);

    REQUIRE(write_table(
        dir, "modules.tsv",
        "# mod\tobject\tsource\tcwd\tcmd\n"
        "0\tunit.obj\tC:\\\\orig\\\\unit.cpp\tC:\\\\orig\t-Od -YuMyPch.h -FpC:\\\\orig\\\\My.pch\n"
        "1\tpch.obj\tC:\\\\orig\\\\MyPch.cpp\tC:\\\\orig\t-Od -YcMyPch.h -FpC:\\\\orig\\\\My.pch\n"));
    REQUIRE(write_table(dir, "functions.tsv",
                        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\n"
                        "0x00401000\t6\t6\tgproc\tInlineFn\t?InlineFn@@YAXXZ\t0\tunit.obj\n"));
    char *pubs = xprintf("# va\tname\n0x00401000\t?InlineFn@@YAXXZ\n0x00401800\t%s\n", sym_orig);
    REQUIRE(write_table(dir, "publics.tsv", pubs));
    free(pubs);
    REQUIRE(write_table(dir, "globals.tsv", "# va\tkind\tname\tmod\n"));
    char *contribs = xprintf("# va\tsize\tmod\tcharacteristics_hex\tdata_crc_hex\treloc_crc_hex\n"
                             "0x00401000\t6\t0\t0x60501020\t0x%08X\t0x%08X\n",
                             dcrc, rcrc_theirs);
    REQUIRE(write_table(dir, "contribs.tsv", contribs));
    free(contribs);
    REQUIRE(write_table(dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));

    Ctx c;
    memset(&c, 0, sizeof c);
    static const char pm_txt[] = "# original_prefix\treplacement\nC:\\orig\\\tE:\\ours\\\n";
    REQUIRE(pathmap_parse(&c.paths, pm_txt, "paths.tsv", NULL, NULL));
    REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
    c.have_tabs = true;
    REQUIRE(pe_parse(&c.pe, img, sizeof img, "pch_linevar.exe"));
    c.have_pe = true;
    static u32 rels[1] = {0x1001};
    c.relocs.rvas = rels;
    c.relocs.count = 1;
    c.dis = dis_open();

    UnitResult r;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    CHECK_U64(r.counts[ST_MATCH], 1);
    CHECK_U64(r.counts[ST_CRC], 0);
    unit_result_free(&r);

    pathmap_free(&c.paths);
    dis_close(c.dis);
    pdbtab_free(&c.tabs);
    pe_free(&c.pe);
    free(sym_orig);
    free(sym_ours);
    free(dir);
    return 0;
}

/* ---- Items 4 & 5: CRT import thunk through ILT (memset) and self-recursive call through ILT -------------------- */

static int test_ilt_import_and_recursive_call(const char *base_dir) {
    char *dir = path_join(base_dir, "ilt_rec");
    REQUIRE(fs_mkdirs(dir));
    /* code at 0x401000: call _memset (0x401100 -> 0x401600); call Rec (0x401110 -> 0x401000); ret -> 11 bytes */
    static u8 code[11] = {0xE8, 0, 0, 0, 0, 0xE8, 0, 0, 0, 0, 0xC3};
    static u8 img[IMG_SIZE];
    build_image(img);
    u8 *t = img + 0x200;
    memcpy(t, code, sizeof code);
    put32(t + 1, 0x401100u - (0x401000u + 5u)); /* call ILT(_memset) */
    put32(t + 6, 0x401110u - (0x401005u + 5u)); /* call ILT(Rec) */
    t[0x100] = 0xE9;
    put32(t + 0x101, 0x401600u - (0x401100u + 5u));
    t[0x110] = 0xE9;
    put32(t + 0x111, 0x401000u - (0x401110u + 5u));
    t[0x600] = 0xC3;

    REQUIRE(write_table(dir, "modules.tsv", "# mod\tobject\tsource\tcwd\tcmd\n0\tm.obj\tC:/m.cpp\tC:/\t-Od\n"));
    REQUIRE(write_table(dir, "functions.tsv",
                        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\n"
                        "0x00401000\t11\t11\tgproc\tRec\t?Rec@@YAXXZ\t0\tm.obj\n"
                        "0x00401600\t6\t6\tthunk\tmemset\t_memset\t1\tImport:MSVCR90.dll\n"));
    REQUIRE(write_table(dir, "publics.tsv",
                        "# va\tname\n"
                        "0x00401000\t?Rec@@YAXXZ\n"
                        "0x00401600\t_memset\n"));
    REQUIRE(write_table(dir, "globals.tsv", "# va\tkind\tname\tmod\n"));
    REQUIRE(write_table(dir, "contribs.tsv", "# va\tsize\tmod\tdata_crc_hex\treloc_crc_hex\n"));
    REQUIRE(write_table(dir, "thunks.tsv",
                        "# va\tsize\ttarget_va\n"
                        "0x00401100\t5\t0x00401600\n"
                        "0x00401110\t5\t0x00401000\n"));

    Ctx c;
    memset(&c, 0, sizeof c);
    REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
    c.have_tabs = true;
    umap_set(&c.ilt_first, 0x401600, 0x401100);
    umap_set(&c.ilt_count, 0x401600, 1);
    umap_set(&c.ilt_first, 0x401000, 0x401110);
    umap_set(&c.ilt_count, 0x401000, 1);
    REQUIRE(pe_parse(&c.pe, img, sizeof img, "ilt_rec.exe"));
    c.have_pe = true;
    c.dis = dis_open();

    CoffReloc frels[2] = {{1, 1, COFF_REL_I386_REL32}, {6, 0, COFF_REL_I386_REL32}};
    CoffSection sec = {.name = ".text", .raw_size = 11, .nrelocs = 2, .characteristics = COFF_SCN_CNT_CODE, .data = code, .relocs = frels};
    CoffSymbol syms[2] = {
        {.name = "?Rec@@YAXXZ", .section = 1, .type = 0x20, .storage_class = COFF_CLASS_EXTERNAL},
        {.name = "_memset", .section = COFF_SYM_UNDEFINED, .type = 0x20, .storage_class = COFF_CLASS_EXTERNAL},
    };
    Coff obj = {0};
    obj.sections = &sec;
    obj.nsections = 1;
    obj.symbols = syms;
    obj.nsymbols = 2;

    UnitResult r;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    CHECK_U64(r.counts[ST_MATCH], 1);
    CHECK_U64(r.counts[ST_REFERENT], 0);
    REQUIRE(r.nfuncs == 1 && r.funcs[0].nrelocs == 2);
    u32 v_memset = 0, v_rec = 0;
    CHECK(reloc_linked_value(&c, &obj, 1, 0, 0x401000, &r.funcs[0].relocs[0], &v_memset) &&
          v_memset == 0x401100 - (0x401000 + 5));
    CHECK(reloc_linked_value(&c, &obj, 1, 0, 0x401000, &r.funcs[0].relocs[1], &v_rec) &&
          v_rec == 0x401110 - (0x401005 + 5));
    unit_result_free(&r);

    dis_close(c.dis);
    umap_free(&c.ilt_first);
    umap_free(&c.ilt_count);
    pdbtab_free(&c.tabs);
    pe_free(&c.pe);
    free(dir);
    return 0;
}

/* ---- Items 6 & 7: CRC relocation diagnostics and full narrow + UTF-16LE wide strings in --disasm --------------- */

static int test_crc_diagnostics_and_disasm_strings(const char *base_dir) {
    char *dir = path_join(base_dir, "disasm_str");
    REQUIRE(fs_mkdirs(dir));
    static const char long_str[] =
        "c:\\sourcecode\\asura_root\\asura\\independent\\core\\asura_very_long_header_name_over_48_chars.h";
    static const char wide_ascii[] = "Failed to load config '%s'";
    static u8 img[IMG_SIZE];
    build_image(img);
    u8 *t = img + 0x200;
    /* build_image's section header sits at 0x58 + 224 = 0x138, characteristics at +36 (0x15C). Clear PE_SCN_CODE
     * (0x20) so string_at inspects literals in that section. */
    put32(img + 0x58 + 224 + 36, 0x40000040);
    memcpy(t + 0x800, long_str, sizeof long_str);
    for (size_t i = 0; i <= strlen(wide_ascii); i++) {
        t[0x900 + i * 2] = (u8)wide_ascii[i];
        t[0x900 + i * 2 + 1] = 0;
    }

    REQUIRE(write_table(dir, "modules.tsv", "# mod\tobject\tsource\tcwd\tcmd\n0\tm.obj\tC:/m.cpp\tC:/\t-Od\n"));
    REQUIRE(write_table(dir, "functions.tsv",
                        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\n"
                        "0x00401000\t7\t7\tgproc\tAliasCall\t?AliasCall@@YAXXZ\t0\tm.obj\n"));
    REQUIRE(write_table(dir, "publics.tsv",
                        "# va\tname\n"
                        "0x00401000\t?AliasCall@@YAXXZ\n"
                        "0x00401700\t__imp___wcsicmp\n"
                        "0x00401700\t__imp__wcsicmp\n"
                        "0x00401800\t??_C@_0FN@ABCD@long?$AA@\n"
                        "0x00401900\t??_C@_1DG@EFGH@wide?$AA@\n"));
    REQUIRE(write_table(dir, "globals.tsv", "# va\tkind\tname\tmod\n"));
    /* code at 0x401000: call dword ptr [0x401700]; ret -> FF 15 00 17 40 00 C3 */
    static u8 code[7] = {0xFF, 0x15, 0, 0, 0, 0, 0xC3};
    memcpy(t, code, sizeof code);
    put32(t + 2, 0x401700);
    CoffReloc crel = {2, 2, COFF_REL_I386_DIR32};
    static u8 aux_bytes[36];
    memset(aux_bytes, 0, sizeof aux_bytes);
    CoffSection sec = {.name = ".text",
                       .raw_size = 7,
                       .nrelocs = 1,
                       .characteristics = COFF_SCN_CNT_CODE | COFF_SCN_LNK_COMDAT,
                       .data = code,
                       .relocs = &crel};
    CoffSymbol syms[3] = {
        {.name = ".text",
         .section = 1,
         .storage_class = COFF_CLASS_STATIC,
         .naux = 2,
         .aux_kind = COFF_AUX_SECTION,
         .aux = aux_bytes},
        {.name = "?AliasCall@@YAXXZ", .section = 1, .type = 0x20, .storage_class = COFF_CLASS_EXTERNAL},
        {.name = "__imp___wcsicmp", .section = COFF_SYM_UNDEFINED, .storage_class = COFF_CLASS_EXTERNAL},
    };
    Coff obj = {0};
    obj.sections = &sec;
    obj.nsections = 1;
    obj.symbols = syms;
    obj.nsymbols = 3;
    u32 dcrc = contrib_data_crc(code, sizeof code);
    u32 rcrc_ours = contrib_reloc_crc(&obj, 1, NULL);
    const char *alias_names[1] = {"__imp__wcsicmp"};
    u32 rcrc_alias = contrib_reloc_crc(&obj, 1, alias_names);
    REQUIRE(rcrc_ours != rcrc_alias);
    put32(aux_bytes + 18, rcrc_ours);
    char *contribs = xprintf("# va\tsize\tmod\tcharacteristics_hex\tdata_crc_hex\treloc_crc_hex\n"
                             "0x00401000\t7\t0\t0x60501020\t0x%08X\t0x%08X\n",
                             dcrc, rcrc_alias);
    REQUIRE(write_table(dir, "contribs.tsv", contribs));
    free(contribs);
    REQUIRE(write_table(dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));

    Ctx c;
    memset(&c, 0, sizeof c);
    REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
    c.have_tabs = true;
    REQUIRE(pe_parse(&c.pe, img, sizeof img, "disasm_str.exe"));
    c.have_pe = true;
    static u32 rels[1] = {0x1002};
    c.relocs.rvas = rels;
    c.relocs.count = 1;
    c.dis = dis_open();

    /* Exercise ST_CRC diagnostics on an oldnames alias (__imp___wcsicmp vs __imp__wcsicmp at 0x401700) */
    UnitResult r;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    CHECK_U64(r.counts[ST_CRC], 1);
    REQUIRE(r.nfuncs == 1 && r.funcs[0].status == ST_CRC);
    REQUIRE(view_diff(&c, &obj, &r.funcs[0]));
    unit_result_free(&r);

    char *n_long = name_target(&c, 0x401800);
    char *want_long = xprintf("\"%s\"", long_str);
    CHECK_STR(n_long, want_long);
    free(n_long);
    free(want_long);

    char *n_wide = name_target(&c, 0x401900);
    CHECK_STR(n_wide, "L\"Failed to load config '%s'\"");
    free(n_wide);

    /* Without ??_C@_1 public, heuristic still detects UTF-16LE wide string */
    memcpy(t + 0x980, t + 0x900, (strlen(wide_ascii) + 1) * 2);
    char *n_wide_nopub = name_target(&c, 0x401980);
    CHECK_STR(n_wide_nopub, "L\"Failed to load config '%s'\"");
    free(n_wide_nopub);

    dis_close(c.dis);
    pdbtab_free(&c.tabs);
    pe_free(&c.pe);
    free(dir);
    return 0;
}

/* ---- Batch 3 tests: local static scope CRC diagnostics, PDB gap pairing, __LINE__Var deltas, __real@ values,
 * batched --disasm by name, and linker-following SHARED header rule ---------------------------------------------- */

static int test_batch3_match_features(const char *base_dir) {
    char *dir = path_join(base_dir, "batch3");
    REQUIRE(fs_mkdirs(dir));

    /* 1. parse_local_static: 1..10 ('0'..'9') and >=11 ('A'..'P' + '@') */
    char *ln = NULL;
    u32 sc = 0;
    CHECK(parse_local_static("?ucIgnore@?0??F@@YAXXZ@4EA", &ln, &sc) && strcmp(ln, "ucIgnore") == 0 && sc == 1);
    free(ln);
    CHECK(parse_local_static("?ucIgnore@?8??F@@YAXXZ@4EA", &ln, &sc) && sc == 9);
    free(ln);
    CHECK(parse_local_static("?ucIgnore@?9??F@@YAXXZ@4EA", &ln, &sc) && sc == 10);
    free(ln);
    CHECK(parse_local_static("?ucIgnore@?L@??F@@YAXXZ@4EA", &ln, &sc) && sc == 11);
    free(ln);
    CHECK(parse_local_static("?ucIgnore@?BE@??F@@YAXXZ@4EA", &ln, &sc) && sc == 20);
    free(ln);
    CHECK(parse_local_static("?ucIgnore@?GJ@??F@@YAXXZ@4EA", &ln, &sc) && sc == 105);
    free(ln);
    CHECK(parse_local_static("?ucIgnore@?HG@??F@@YAXXZ@4EA", &ln, &sc) && sc == 118);
    free(ln);

    /* 2. Local static scope CRC mismatch + PDB S_BLOCK32 lookup + __real@3f800000 + __real@40000000 (all-digit hex) */
    static u8 code_sc[12] = {0xA0, 0, 0, 0, 0, 0xA0, 0, 0, 0, 0, 0xC3, 0x90}; /* mov al, [u1]; mov al, [u2]; ret; nop */
    static u8 img[IMG_SIZE];
    build_image(img);
    u8 *t = img + 0x200;
    put32(img + 0x58 + 224 + 36, 0x60000020);
    memcpy(t, code_sc, sizeof code_sc);
    put32(t + 1, 0x401800);
    put32(t + 6, 0x401801);
    /* __real@3f800000 (1.0f) at 0x401820, __real@40000000 (2.0f) at 0x401824, __real@3ff0000000000000 (1.0) at 0x401828 */
    put32(t + 0x820, 0x3F800000u);
    put32(t + 0x824, 0x40000000u);
    put32(t + 0x828, 0x00000000u);
    put32(t + 0x82C, 0x3FF00000u);

    REQUIRE(write_table(dir, "modules.tsv", "# mod\tobject\tsource\tcwd\tcmd\n0\tm.obj\tC:/m.cpp\tC:/\t-Od\n"));
    REQUIRE(write_table(dir, "functions.tsv",
                        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\tfile\tline\n"
                        "0x00401000\t12\t12\tgproc\tScopeFn\t?ScopeFn@@YAXXZ\t0\tm.obj\tc:/m.cpp\t50\n"));
    REQUIRE(write_table(dir, "publics.tsv",
                        "# va\tname\n"
                        "0x00401000\t?ScopeFn@@YAXXZ\n"
                        "0x00401820\t__real@3f800000\n"
                        "0x00401824\t__real@40000000\n"
                        "0x00401828\t__real@3ff0000000000000\n"));
    REQUIRE(write_table(dir, "globals.tsv",
                        "# va\tkind\tname\ttype_name\tmod\tfunc_va\tsize\tcontrib_mod\n"
                        "0x00401800\tldata\tucIgnore\tunsigned char\t0\t0x00401000\t1\t0\n"));
    /* Only 1 ucIgnore in locals.tsv (testing PDB gap pairing when code has 2 statics 0x401800 and 0x401801!) */
    REQUIRE(write_table(dir, "locals.tsv",
                        "# func_va\tkind\toffset\tregister\ttype_hex\ttype_name\tname\tdepth\tlength\tdecl\tva\tvalue\tparam\n"
                        "0x00401000\tblock\t0\t\t\t\t\t0\t5\t{\t0x00401000\t\t\n"
                        "0x00401000\tldata\t\t\t0x0020\tunsigned char\tucIgnore\t1\t\tstatic unsigned char ucIgnore\t0x00401800\t\t\n"
                        "0x00401000\tend\t\t\t\t\t\t0\t\t}\t\t\t\n"));
    REQUIRE(write_table(dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));

    CoffReloc frels[2] = {{1, 2, COFF_REL_I386_DIR32}, {6, 3, COFF_REL_I386_DIR32}};
    static u8 aux_sc[36];
    memset(aux_sc, 0, sizeof aux_sc);
    CoffSection secs[2] = {
        {.name = ".text",
         .raw_size = 12,
         .nrelocs = 2,
         .characteristics = COFF_SCN_CNT_CODE | COFF_SCN_LNK_COMDAT,
         .data = code_sc,
         .relocs = frels},
        {.name = ".bss", .raw_size = 2, .characteristics = COFF_SCN_CNT_UNINIT_DATA | 0xC0000000u, .data = NULL},
    };
    CoffSymbol syms[4] = {
        {.name = ".text", .section = 1, .storage_class = COFF_CLASS_STATIC, .naux = 2, .aux_kind = COFF_AUX_SECTION, .aux = aux_sc},
        {.name = "?ScopeFn@@YAXXZ", .section = 1, .type = 0x20, .storage_class = COFF_CLASS_EXTERNAL},
        {.name = "?ucIgnore@?8??ScopeFn@@YAXXZ@4EA", .section = 2, .value = 0, .storage_class = COFF_CLASS_STATIC},
        {.name = "?ucIgnore@?BD@??ScopeFn@@YAXXZ@4EA", .section = 2, .value = 1, .storage_class = COFF_CLASS_STATIC},
    };
    Coff obj = {0};
    obj.sections = secs;
    obj.nsections = 2;
    obj.symbols = syms;
    obj.nsymbols = 4;
    u32 dcrc = contrib_data_crc(code_sc, sizeof code_sc);
    u32 rcrc_ours = contrib_reloc_crc(&obj, 1, NULL);
    put32(aux_sc + 18, rcrc_ours);
    const char *tgt_names[2] = {"?ucIgnore@?9??ScopeFn@@YAXXZ@4EA", "?ucIgnore@?BE@??ScopeFn@@YAXXZ@4EA"};
    u32 rcrc_shifted = contrib_reloc_crc(&obj, 1, tgt_names);

    char *contribs = xprintf("# va\tsize\tmod\tcharacteristics_hex\tdata_crc_hex\treloc_crc_hex\n"
                             "0x00401000\t12\t0\t0x60501020\t0x%08X\t0x%08X\n"
                             "0x00401800\t16\t0\t0xC0300080\t0x00000000\t0x00000000\n",
                             dcrc, rcrc_ours);
    REQUIRE(write_table(dir, "contribs.tsv", contribs));
    free(contribs);

    Ctx c;
    memset(&c, 0, sizeof c);
    REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
    c.have_tabs = true;
    REQUIRE(pe_parse(&c.pe, img, sizeof img, "batch3.exe"));
    c.have_pe = true;
    static u32 rels[2] = {0x1001, 0x1006};
    c.relocs.rvas = rels;
    c.relocs.count = 2;
    c.dis = dis_open();

    /* PDB-omitted local static gap (2 in code, 1 in PDB) resolves and matches when CRCs match */
    UnitResult r;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    CHECK_U64(r.counts[ST_MATCH], 1);
    REQUIRE(r.nfuncs == 1 && r.funcs[0].nrelocs == 2);
    u32 v0 = 0, v1 = 0;
    CHECK(reloc_linked_value(&c, &obj, 1, 0, 0x401000, &r.funcs[0].relocs[0], &v0) && v0 == 0x401800);
    CHECK(reloc_linked_value(&c, &obj, 1, 0, 0x401000, &r.funcs[0].relocs[1], &v1) && v1 == 0x401801);
    unit_result_free(&r);

    /* Shifted scopes (9->10, 19->20) -> ST_CRC and view_diff solves both scopes */
    c.tabs.contribs[0].reloc_crc = rcrc_shifted;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    CHECK_U64(r.counts[ST_CRC], 1);
    REQUIRE(r.nfuncs == 1 && view_diff(&c, &obj, &r.funcs[0]));
    unit_result_free(&r);

    /* __real@ float/double constant naming (including all-digit hex __real@40000000) */
    char *r1 = name_target(&c, 0x401820);
    CHECK_STR(r1, "__real@3f800000 (1.0f)");
    free(r1);
    char *r2 = name_target(&c, 0x401824);
    CHECK_STR(r2, "__real@40000000 (2.0f)");
    free(r2);
    char *r3 = name_target(&c, 0x401828);
    CHECK_STR(r3, "__real@3ff0000000000000 (1.0)");
    free(r3);

    /* view_disasm_target resolves by exact name and decorated name */
    CHECK(view_disasm_target(&c, "ScopeFn", 0));
    CHECK(view_disasm_target(&c, "?ScopeFn@@YAXXZ", 0));
    CHECK(!view_disasm_target(&c, "NoSuchFuncName", 0));

    /* 3. __LINE__Var delta in compare_unit + add reg, imm delta in view_diff */
    static u8 code_ln[10] = {0xA1, 0, 0, 0, 0, 0x83, 0xC0, 0x05, 0xC3, 0x90}; /* mov eax, [__LINE__Var]; add eax, 5; ret; nop */
    static u8 lv_ours[4] = {100, 0, 0, 0};
    memcpy(t, code_ln, sizeof code_ln);
    put32(t + 1, 0x401840);
    t[7] = 0x08; /* target has add eax, 8 */
    put32(t + 0x840, 105); /* target __LINE__Var = 105 (ours = 100, delta +5) */

    char *dir2 = path_join(dir, "linevar");
    REQUIRE(fs_mkdirs(dir2));
    REQUIRE(write_table(dir2, "modules.tsv", "# mod\tobject\tsource\tcwd\tcmd\n0\tm.obj\tC:/m.cpp\tC:/\t-Od\n"));
    REQUIRE(write_table(dir2, "functions.tsv",
                        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\tfile\tline\n"
                        "0x00401000\t10\t10\tgproc\tLineFn\t?LineFn@@YAXXZ\t0\tm.obj\tc:/m.cpp\t105\n"));
    REQUIRE(write_table(dir2, "publics.tsv",
                        "# va\tname\n"
                        "0x00401000\t?LineFn@@YAXXZ\n"
                        "0x00401840\t?__LINE__Var@?1??LineFn@@YAXXZ@4JA\n"));
    REQUIRE(write_table(dir2, "globals.tsv", "# va\tkind\tname\tmod\n"));
    REQUIRE(write_table(dir2, "contribs.tsv", "# va\tsize\tmod\tdata_crc_hex\treloc_crc_hex\n"));
    REQUIRE(write_table(dir2, "thunks.tsv", "# va\tsize\ttarget_va\n"));

    Ctx c2;
    memset(&c2, 0, sizeof c2);
    REQUIRE(pdbtab_load(&c2.tabs, dir2, PDBTAB_ALL));
    c2.have_tabs = true;
    REQUIRE(pe_parse(&c2.pe, img, sizeof img, "linevar.exe"));
    c2.have_pe = true;
    static u32 rels2[1] = {0x1001};
    c2.relocs.rvas = rels2;
    c2.relocs.count = 1;
    c2.dis = dis_open();

    CoffReloc lrel = {1, 1, COFF_REL_I386_DIR32};
    CoffSection lsecs[2] = {
        {.name = ".text", .raw_size = 10, .nrelocs = 1, .characteristics = COFF_SCN_CNT_CODE, .data = code_ln, .relocs = &lrel},
        {.name = ".data", .raw_size = 4, .characteristics = COFF_SCN_CNT_INIT_DATA, .data = lv_ours},
    };
    CoffSymbol lsyms[2] = {
        {.name = "?LineFn@@YAXXZ", .section = 1, .type = 0x20, .storage_class = COFF_CLASS_EXTERNAL},
        {.name = "?__LINE__Var@?1??LineFn@@YAXXZ@4JA", .section = 2, .value = 0, .storage_class = COFF_CLASS_EXTERNAL},
    };
    Coff lobj = {0};
    lobj.sections = lsecs;
    lobj.nsections = 2;
    lobj.symbols = lsyms;
    lobj.nsymbols = 2;

    compare_unit(&c2, &c2.tabs.modules[0], &lobj, &r);
    REQUIRE(r.nfuncs == 1 && r.funcs[0].nrelocs == 1);
    CHECK(r.funcs[0].relocs[0].state == REF_WRONG);
    CHECK(r.funcs[0].relocs[0].detail &&
          strstr(r.funcs[0].relocs[0].detail, "ours line 100, the target's line 105 (delta +5)") != NULL);
    REQUIRE(view_diff(&c2, &lobj, &r.funcs[0]));
    unit_result_free(&r);

    /* 4. Linker-following SHARED rule: owner exists under src\ -> non-owner SHARED claim does not fail */
    char *src_root = path_join(dir, "src");
    REQUIRE(fs_mkdirs(src_root));
    char *owner_file = path_join(src_root, "owner.cpp");
    char *hdr_file = path_join(src_root, "shared.h");
    REQUIRE(fs_write_atomic(owner_file, "void dummy() {}\n", 16));
    static const char hdr_src[] = "// match: 0x00401000\ninline void SharedFn() {}\n";
    REQUIRE(fs_write_atomic(hdr_file, hdr_src, sizeof hdr_src - 1));

    char *dir3 = path_join(dir, "shared_rule");
    REQUIRE(fs_mkdirs(dir3));
    REQUIRE(write_table(dir3, "modules.tsv",
                        "# mod\tobject\tsource\tcwd\tcmd\n"
                        "0\towner.obj\tc:/asura/owner.cpp\tc:/asura\t-Od\n"
                        "1\tother.obj\tc:/asura/other.cpp\tc:/asura\t-Od\n"
                        "2\tabsent.obj\tc:/asura/absent.cpp\tc:/asura\t-Od\n"));
    REQUIRE(write_table(dir3, "functions.tsv",
                        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\n"
                        "0x00401000\t10\t10\tgproc\tSharedFn\t?SharedFn@@YAXXZ\t0\towner.obj\n"
                        "0x00401020\t10\t10\tgproc\tAbsentFn\t?AbsentFn@@YAXXZ\t2\tabsent.obj\n"));
    REQUIRE(write_table(dir3, "publics.tsv", "# va\tname\n"));
    REQUIRE(write_table(dir3, "globals.tsv", "# va\tkind\tname\tmod\n"));
    REQUIRE(write_table(dir3, "contribs.tsv", "# va\tsize\tmod\tdata_crc_hex\treloc_crc_hex\n"));
    REQUIRE(write_table(dir3, "thunks.tsv", "# va\tsize\ttarget_va\n"));

    Ctx c3;
    memset(&c3, 0, sizeof c3);
    c3.root = dir;
    c3.src_dir = src_root;
    char *pm_text = xprintf("c:/asura/\t%s\\\n", src_root);
    REQUIRE(pathmap_parse(&c3.paths, pm_text, "test", NULL, NULL));
    free(pm_text);
    REQUIRE(pdbtab_load(&c3.tabs, dir3, PDBTAB_ALL));
    c3.have_tabs = true;
    CHECK(unit_exists_for_module(&c3, &c3.tabs.modules[0]));
    CHECK(!unit_exists_for_module(&c3, &c3.tabs.modules[2]));

    AnnotList annots = {0};
    StrList errors = {0};
    REQUIRE(annot_scan(hdr_file, &annots, &errors));
    FuncResult fr_sh = {.pdb = &c3.tabs.funcs[0],
                        .va = 0x00401000,
                        .shared = true,
                        .owner = &c3.tabs.modules[0],
                        .status = ST_DIFF};
    UnitResult ur_sh = {.funcs = &fr_sh, .nfuncs = 1};
    Unit u_other = {.path = "other.cpp", .mod = &c3.tabs.modules[1]};
    /* Owner IS a unit -> non-owner DIFF does not fail claim */
    u32 failed_owner_exists = annot_check(&c3, &u_other, &annots, &ur_sh, &errors);
    CHECK_U64(failed_owner_exists, 0);
    CHECK(!fr_sh.claim_failed);

    /* Owner is NOT a unit -> single-unit DIFF fails claim */
    fr_sh.owner = &c3.tabs.modules[2];
    u32 failed_owner_absent = annot_check(&c3, &u_other, &annots, &ur_sh, &errors);
    CHECK_U64(failed_owner_absent, 1);
    CHECK(fr_sh.claim_failed);

    annot_list_free(&annots);
    strlist_free(&errors);
    pathmap_free(&c3.paths);
    umap_free(&c3.mod_has_unit);
    pdbtab_free(&c3.tabs);

    dis_close(c2.dis);
    pdbtab_free(&c2.tabs);
    pe_free(&c2.pe);
    dis_close(c.dis);
    pdbtab_free(&c.tabs);
    pe_free(&c.pe);
    for (size_t i = 0; i < c.nlocal_statics; i++) free(c.local_statics[i].name);
    free(c.local_statics);
    umap_free(&c.local_statics_first);
    free(owner_file);
    free(hdr_file);
    free(src_root);
    free(dir2);
    free(dir3);
    free(dir);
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

/* ---- temporary-layout DIFF detection and $T mod-1024 offset solver --------------------------------------------- */

static int test_temp_layout_and_offset(const char *base_dir) {
    char *dir = path_join(base_dir, "temp_layout");
    REQUIRE(fs_mkdirs(dir));

    /* 61-byte VC9 -RTC1 -ZI function:
     *   +00 push ebp; mov ebp, esp; sub esp, 0x140; lea edi, [ebp-0x140]; mov ecx, 0x50; mov eax, 0xCCCCCCCC; rep stosd
     *   +1B lea ecx, [ebp-0x100]; mov [ebp-0x120], eax; mov eax, [ebp-0x100]; mov edx, [ebp-0x120]
     *   +33 add esp, 0x140; mov esp, ebp; pop ebp; ret */
    static const u8 BASE_CODE[61] = {
        0x55, 0x8B, 0xEC,
        0x81, 0xEC, 0x40, 0x01, 0x00, 0x00,
        0x8D, 0xBD, 0xC0, 0xFE, 0xFF, 0xFF,
        0xB9, 0x50, 0x00, 0x00, 0x00,
        0xB8, 0xCC, 0xCC, 0xCC, 0xCC,
        0xF3, 0xAB,
        0x8D, 0x8D, 0x00, 0xFF, 0xFF, 0xFF,
        0x89, 0x85, 0xE0, 0xFE, 0xFF, 0xFF,
        0x8B, 0x85, 0x00, 0xFF, 0xFF, 0xFF,
        0x8B, 0x95, 0xE0, 0xFE, 0xFF, 0xFF,
        0x81, 0xC4, 0x40, 0x01, 0x00, 0x00,
        0x8B, 0xE5, 0x5D, 0xC3,
    };
    u8 ours[61];
    memcpy(ours, BASE_CODE, sizeof ours);

    static u8 img[IMG_SIZE];
    build_image(img);
    u8 *t = img + 0x200;
    memcpy(t, BASE_CODE, sizeof BASE_CODE);

    /* Case 1: swap [ebp-0x100] <-> [ebp-0x120] in target (same frame size) */
    put32(t + 29, (u32)(i32)-0x120);
    put32(t + 35, (u32)(i32)-0x100);
    put32(t + 41, (u32)(i32)-0x120);
    put32(t + 47, (u32)(i32)-0x100);

    REQUIRE(write_table(dir, "modules.tsv", "# mod\tobject\tsource\tcwd\tcmd\n0\tt.obj\tC:/t.cpp\tC:/\t-Od -ZI\n"));
    REQUIRE(write_table(dir, "functions.tsv",
                        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\n"
                        "0x00401000\t61\t61\tgproc\tTWrap\t?TWrap@@YAXXZ\t0\tt.obj\n"));
    REQUIRE(write_table(dir, "publics.tsv", "# va\tname\n0x00401000\t?TWrap@@YAXXZ\n"));
    REQUIRE(write_table(dir, "globals.tsv", "# va\tkind\tname\tmod\n"));
    REQUIRE(write_table(dir, "contribs.tsv", "# va\tsize\tmod\tdata_crc_hex\treloc_crc_hex\n"));
    REQUIRE(write_table(dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));
    REQUIRE(write_table(dir, "types.tsv", "# ti_hex\tkind\tname\tsize\n0x1000\tstructure\tBigLocal\t16\n"));
    REQUIRE(write_table(dir, "locals.tsv",
                        "# func_va\tkind\toffset\tregister\ttype_hex\ttype_name\tname\tdepth\tlength\tdecl\tva\n"
                        "0x00401000\tbprel\t-16\t\t0x0074\tint\txNamed\t0\t\tint xNamed\t\n"));

    CoffSection sec;
    memset(&sec, 0, sizeof sec);
    sec.name = ".text";
    sec.characteristics = 0x60501020;
    sec.data = ours;
    sec.raw_size = sizeof ours;
    CoffSymbol syms[2];
    memset(syms, 0, sizeof syms);
    syms[0].name = ".text";
    syms[0].section = 1;
    syms[0].storage_class = COFF_CLASS_STATIC;
    syms[0].aux_kind = COFF_AUX_SECTION;
    syms[1].name = "?TWrap@@YAXXZ";
    syms[1].section = 1;
    syms[1].type = 0x20;
    syms[1].storage_class = COFF_CLASS_EXTERNAL;
    Coff obj;
    memset(&obj, 0, sizeof obj);
    obj.sections = &sec;
    obj.nsections = 1;
    obj.symbols = syms;
    obj.nsymbols = 2;

    Ctx c;
    memset(&c, 0, sizeof c);
    REQUIRE(pe_parse(&c.pe, img, sizeof img, "temp_layout.exe"));
    c.have_pe = true;
    REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
    c.have_tabs = true;
    c.dis = dis_open();

    /* Case 1: pure 2-slot temporary swap -> DIFF with temp_layout=true */
    UnitResult r;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    REQUIRE(r.nfuncs == 1);
    CHECK(r.funcs[0].status == ST_DIFF);
    CHECK(r.funcs[0].temp_layout);
    CHECK_U64(r.funcs[0].temp_slots, 2);
    CHECK_U64((u64)(i64)r.funcs[0].temp_frame_delta, 0);
    CHECK(r.funcs[0].detail && strstr(r.funcs[0].detail, "temp layout: $T wrap (2 slots)"));
    unit_result_free(&r);

    /* Case 2: +0x10 alignment frame shift alongside the 2-slot temporary swap */
    put32(t + 5, 0x150);
    put32(t + 11, (u32)(i32)-0x150);
    put32(t + 16, 0x54);
    put32(t + 53, 0x150);
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    REQUIRE(r.nfuncs == 1);
    CHECK(r.funcs[0].status == ST_DIFF);
    CHECK(r.funcs[0].temp_layout);
    CHECK_U64(r.funcs[0].temp_slots, 2);
    CHECK(r.funcs[0].temp_frame_delta == 0x10);
    CHECK(r.funcs[0].detail && strstr(r.funcs[0].detail, "frame +0x10"));
    unit_result_free(&r);

    /* Case 3: frame shift > 0x10 (+0x20) -> NOT temp_layout */
    put32(t + 5, 0x160);
    put32(t + 11, (u32)(i32)-0x160);
    put32(t + 16, 0x58);
    put32(t + 53, 0x160);
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    REQUIRE(r.nfuncs == 1);
    CHECK(r.funcs[0].status == ST_DIFF);
    CHECK(!r.funcs[0].temp_layout);
    unit_result_free(&r);

    /* Restore frame size to 0x140 */
    put32(t + 5, 0x140);
    put32(t + 11, (u32)(i32)-0x140);
    put32(t + 16, 0x50);
    put32(t + 53, 0x140);

    /* Case 4: inconsistent (non-bijective) mapping -> NOT temp_layout */
    put32(t + 41, (u32)(i32)-0x130); /* [ebp-0x100] mapped to -0x120 at +29 and -0x130 at +41 */
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    REQUIRE(r.nfuncs == 1);
    CHECK(r.funcs[0].status == ST_DIFF);
    CHECK(!r.funcs[0].temp_layout);
    unit_result_free(&r);
    put32(t + 41, (u32)(i32)-0x120);

    /* Case 5: real instruction change (mov edx -> mov ebx at +45) -> NOT temp_layout */
    t[46] = 0x9D; /* mov ebx, [ebp-0x100] */
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    REQUIRE(r.nfuncs == 1);
    CHECK(r.funcs[0].status == ST_DIFF);
    CHECK(!r.funcs[0].temp_layout);
    unit_result_free(&r);
    t[46] = 0x95;

    /* Case 6: moved slot overlaps a PDB named local -> NOT temp_layout */
    REQUIRE(write_table(dir, "locals.tsv",
                        "# func_va\tkind\toffset\tregister\ttype_hex\ttype_name\tname\tdepth\tlength\tdecl\tva\n"
                        "0x00401000\tbprel\t-260\t\t0x1000\tBigLocal\txLocal\t0\t\tBigLocal xLocal\t\n"));
    /* Reset lazy cache so updated locals.tsv is loaded */
    free(c.frame_locals);
    c.frame_locals = NULL;
    c.nframe_locals = 0;
    umap_free(&c.frame_locals_first);
    c.frame_locals_loaded = false;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    REQUIRE(r.nfuncs == 1);
    CHECK(r.funcs[0].status == ST_DIFF);
    CHECK(!r.funcs[0].temp_layout); /* -0x100 = -256 lies inside [-260, -244) */
    unit_result_free(&r);

    /* Analytical mod-1024 solver tests */
    {
        /* FloatConstructorsTest: IDs 68822,68828 (mod 214,220) placed above 69501..69506 (mod 893..898) -> +131..+803 */
        static const u32 ids[8] = {68822, 68828, 69501, 69502, 69503, 69504, 69505, 69506};
        static const i32 toffs[8] = {-256, -224, -432, -384, -364, -344, -296, -276};
        u64 mask[16];
        temp_offset_solve_deltas(ids, toffs, 8, mask);
        for (u32 d = 0; d < 1024; d++) {
            bool got = (mask[d >> 6] & (1ull << (d & 63))) != 0;
            bool want = d >= 131 && d <= 803;
            CHECK(got == want);
        }
    }
    {
        /* Mod-1024 collision (e2_coll2): 3498 (-224), 4522 (-256), 3497 (-288), 4521 (-320) -> valid when
         * bucket(426 + d) > bucket(425 + d), i.e., every d except d == 598 (where 426+598=1024=0 < 1023). */
        static const u32 ids[4] = {3498, 4522, 3497, 4521};
        static const i32 toffs[4] = {-224, -256, -288, -320};
        u64 mask[16];
        temp_offset_solve_deltas(ids, toffs, 4, mask);
        for (u32 d = 0; d < 1024; d++) {
            bool got = (mask[d >> 6] & (1ull << (d & 63))) != 0;
            bool want = d != 598;
            CHECK(got == want);
        }
    }
    {
        /* Non-cyclic impossible permutation (middle element swapped out of order) -> 0 valid deltas */
        static const u32 ids[4] = {10, 20, 30, 40};
        static const i32 toffs[4] = {-100, -300, -200, -400};
        u64 mask[16];
        temp_offset_solve_deltas(ids, toffs, 4, mask);
        u64 any = 0;
        for (int i = 0; i < 16; i++) any |= mask[i];
        CHECK_U64(any, 0);
    }

    free(c.frame_locals);
    umap_free(&c.frame_locals_first);
    dis_close(c.dis);
    pdbtab_free(&c.tabs);
    pe_free(&c.pe);
    free(dir);
    return 0;
}

/* ---- --temp-stops: line-preserving editor & SHARED-rule tracker ------------------------------------------------ */

static u32 count_lines_in(const char *s) {
    u32 n = 0;
    for (const char *p = s; *p; p++)
        if (*p == '\n') n++;
    return n;
}

static char *nth_line_copy(const char *s, u32 n) {
    u32 cur = 1;
    const char *p = s;
    while (*p && cur < n) {
        if (*p == '\n') cur++;
        p++;
    }
    if (cur != n) return xstrdup("");
    const char *e = p;
    while (*e && *e != '\n' && *e != '\r') e++;
    return xstrndup(p, (size_t)(e - p));
}

static int test_temp_stops(const char *base_dir) {
    /* 1. STOP via blank line above // match: (preserving indentation and exact line count) */
    {
        static const char src[] =
            "class C {\n"
            "\n"
            "    // match: 0x00401000\n"
            "    // C::F\n"
            "    void F()\n"
            "    {\n"
            "        return;\n"
            "    }\n"
            "};\n";
        TempStopEdit e = {0x00401000, 3, 0, 6, TS_STOP, false, NULL};
        char *out = temp_stop_apply_text(src, sizeof src - 1, &e, 1);
        CHECK(e.applied);
        CHECK_U64(count_lines_in(out), count_lines_in(src));
        char *l2 = nth_line_copy(out, 2), *l3 = nth_line_copy(out, 3), *l4 = nth_line_copy(out, 4),
             *l6 = nth_line_copy(out, 6);
        CHECK_STR(l2, "    // match: 0x00401000");
        char *want_stop = xprintf("    %s", TEMP_STOP_LINE);
        CHECK_STR(l3, want_stop);
        CHECK_STR(l4, "    // C::F");
        CHECK_STR(l6, "    {");
        free(want_stop), free(l2), free(l3), free(l4), free(l6), free(out), free(e.method);
    }

    /* 2. STOP with NO blank line above: joins signature onto standalone '{' on PDB line */
    {
        static const char src[] =
            "void Prev() {}\n"
            "// match: 0x00401010\n"
            "void Curr()\n"
            "{\n"
            "    return;\n"
            "}\n";
        TempStopEdit e = {0x00401010, 2, 0, 4, TS_STOP, false, NULL};
        char *out = temp_stop_apply_text(src, sizeof src - 1, &e, 1);
        CHECK(e.applied);
        CHECK_U64(count_lines_in(out), count_lines_in(src));
        char *l1 = nth_line_copy(out, 1), *l2 = nth_line_copy(out, 2), *l3 = nth_line_copy(out, 3),
             *l4 = nth_line_copy(out, 4), *l5 = nth_line_copy(out, 5);
        CHECK_STR(l1, "void Prev() {}");
        CHECK_STR(l2, "// match: 0x00401010");
        CHECK_STR(l3, TEMP_STOP_LINE);
        CHECK_STR(l4, "void Curr() {");
        CHECK_STR(l5, "    return;");
        free(l1), free(l2), free(l3), free(l4), free(l5), free(out), free(e.method);
    }

    /* 3. STOP with NO blank line above + intervening // Class::Method comment + standalone '{' on PDB line */
    {
        static const char src[] =
            "    void Prev();\n"
            "    // match: 0x00401020\n"
            "    // C::M\n"
            "    void M()\n"
            "    {\n"
            "        return;\n"
            "    }\n";
        TempStopEdit e = {0x00401020, 2, 0, 5, TS_STOP, false, NULL};
        char *out = temp_stop_apply_text(src, sizeof src - 1, &e, 1);
        CHECK(e.applied);
        CHECK_U64(count_lines_in(out), count_lines_in(src));
        char *l2 = nth_line_copy(out, 2), *l3 = nth_line_copy(out, 3), *l4 = nth_line_copy(out, 4),
             *l5 = nth_line_copy(out, 5);
        CHECK_STR(l2, "    // match: 0x00401020");
        char *want_stop = xprintf("    %s", TEMP_STOP_LINE);
        CHECK_STR(l3, want_stop);
        CHECK_STR(l4, "    // C::M");
        CHECK_STR(l5, "    void M() {");
        free(want_stop), free(l2), free(l3), free(l4), free(l5), free(out), free(e.method);
    }

    /* 4. STOP refused when no blank line above and '{' is NOT standalone on PDB line (never moves lines) */
    {
        static const char src[] =
            "void Prev() {}\n"
            "// match: 0x00401030\n"
            "void OneLiner() { return; }\n";
        TempStopEdit e = {0x00401030, 2, 0, 3, TS_STOP, false, NULL};
        char *out = temp_stop_apply_text(src, sizeof src - 1, &e, 1);
        CHECK(!e.applied);
        CHECK_STR(out, src);
        free(out), free(e.method);
    }

    /* 5. LIFT restores blank line above // match: without moving any line */
    {
        char *src = xprintf("void Prev() {}\n"
                            "    // match: 0x00401040\n"
                            "    %s\n"
                            "    void F() {\n"
                            "        return;\n"
                            "    }\n",
                            TEMP_STOP_LINE);
        TempStopEdit e = {0x00401040, 2, 3, 4, TS_LIFT, false, NULL};
        char *out = temp_stop_apply_text(src, strlen(src), &e, 1);
        CHECK(e.applied);
        CHECK_U64(count_lines_in(out), count_lines_in(src));
        char *l2 = nth_line_copy(out, 2), *l3 = nth_line_copy(out, 3), *l4 = nth_line_copy(out, 4);
        CHECK_STR(l2, "");
        CHECK_STR(l3, "    // match: 0x00401040");
        CHECK_STR(l4, "    void F() {");
        free(l2), free(l3), free(l4), free(out), free(src), free(e.method);
    }

    /* 6. Tracker + SHARED rule + never touching other stop reasons */
    char *dir = path_join(base_dir, "temp_stops");
    char *src_dir = path_join(dir, "src");
    REQUIRE(fs_mkdirs(src_dir));
    char *u0_path = path_join(src_dir, "u0.cpp");
    char *u1_path = path_join(src_dir, "u1.cpp");
    char *hdr_path = path_join(src_dir, "h.h");
    char *u0_src = xprintf("\n"
                           "// match: 0x00401000\n"
                           "void F0()\n"
                           "{\n"
                           "}\n"
                           "// match: 0x00401020\n"
                           "%s\n"
                           "void F1() {\n"
                           "}\n"
                           "// match: 0x00401040\n"
                           "// stop: CRC relocation CRC differs\n"
                           "void F2() {\n"
                           "}\n",
                           TEMP_STOP_LINE);
    char *h_src = xprintf("\n"
                          "// match: 0x00402000\n"
                          "inline void H0() {}\n"
                          "\n"
                          "// match: 0x00402020\n"
                          "inline void H1() {}\n"
                          "// match: 0x00402040\n"
                          "%s\n"
                          "inline void H2() {}\n",
                          TEMP_STOP_LINE);
    REQUIRE(fs_write_atomic(u0_path, u0_src, strlen(u0_src)));
    REQUIRE(fs_write_atomic(u1_path, "// u1\n", 6));
    REQUIRE(fs_write_atomic(hdr_path, h_src, strlen(h_src)));
    free(u0_src), free(h_src);

    char *pm_text = xprintf("C:\\src\t%s\n", src_dir);
    Ctx c;
    memset(&c, 0, sizeof c);
    c.root = dir;
    c.src_dir = src_dir;
    REQUIRE(pathmap_parse(&c.paths, pm_text, "mem", NULL, dir));
    free(pm_text);

    REQUIRE(write_table(dir, "modules.tsv",
                        "# mod\tobject\tsource\tcwd\tcmd\n"
                        "0\tu0.obj\tC:\\\\src\\\\u0.cpp\tC:\\\\\t-Od\n"
                        "1\tu1.obj\tC:\\\\src\\\\u1.cpp\tC:\\\\\t-Od\n"
                        "2\tabsent.obj\tC:\\\\src\\\\absent.cpp\tC:\\\\\t-Od\n"));
    REQUIRE(write_table(dir, "functions.tsv",
                        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\tfile\tline\n"
                        "0x00401000\t16\t16\tgproc\tF0\t?F0\t0\tu0.obj\tC:\\\\src\\\\u0.cpp\t4\n"
                        "0x00401020\t16\t16\tgproc\tF1\t?F1\t0\tu0.obj\tC:\\\\src\\\\u0.cpp\t8\n"
                        "0x00401040\t16\t16\tgproc\tF2\t?F2\t0\tu0.obj\tC:\\\\src\\\\u0.cpp\t12\n"
                        "0x00402000\t16\t16\tgproc\tH0\t?H0\t0\tu0.obj\tC:\\\\src\\\\h.h\t3\n"
                        "0x00402020\t16\t16\tgproc\tH1\t?H1\t2\tabsent.obj\tC:\\\\src\\\\h.h\t6\n"
                        "0x00402040\t16\t16\tgproc\tH2\t?H2\t2\tabsent.obj\tC:\\\\src\\\\h.h\t9\n"));
    REQUIRE(write_table(dir, "publics.tsv", "# va\tname\n"));
    REQUIRE(write_table(dir, "globals.tsv", "# va\tkind\tname\tmod\n"));
    REQUIRE(write_table(dir, "contribs.tsv", "# va\tsize\tmod\tdata_crc_hex\treloc_crc_hex\n"));
    REQUIRE(write_table(dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));
    REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
    c.have_tabs = true;

    AnnotList a0 = {0}, a1 = {0};
    StrList errs = {0};
    REQUIRE(annot_scan(u0_path, &a0, &errs));
    REQUIRE(annot_scan(hdr_path, &a0, &errs));
    REQUIRE(annot_scan(hdr_path, &a1, &errs));
    CHECK_U64(errs.len, 0);

    Unit u0 = {.path = u0_path, .rel = "u0.cpp", .mod = &c.tabs.modules[0]};
    Unit u1 = {.path = u1_path, .rel = "u1.cpp", .mod = &c.tabs.modules[1]};
    FuncResult r0f[6];
    memset(r0f, 0, sizeof r0f);
    for (int i = 0; i < 6; i++) {
        r0f[i].pdb = &c.tabs.funcs[i];
        r0f[i].va = c.tabs.funcs[i].va;
        r0f[i].name = (char *)c.tabs.funcs[i].name;
        r0f[i].owner = pdbtab_module(&c.tabs, c.tabs.funcs[i].mod);
        r0f[i].shared = (c.tabs.funcs[i].mod != 0);
    }
    r0f[0].status = ST_DIFF; r0f[0].temp_layout = true;
    r0f[1].status = ST_MATCH;
    r0f[2].status = ST_MATCH;
    r0f[3].status = ST_MATCH;
    r0f[4].status = ST_DIFF; r0f[4].temp_layout = true;
    r0f[5].status = ST_DIFF; r0f[5].temp_layout = true;
    UnitResult r0 = {.funcs = r0f, .nfuncs = 6};

    FuncResult r1f[3];
    memset(r1f, 0, sizeof r1f);
    for (int i = 0; i < 3; i++) {
        r1f[i].pdb = &c.tabs.funcs[3 + i];
        r1f[i].va = c.tabs.funcs[3 + i].va;
        r1f[i].name = (char *)c.tabs.funcs[3 + i].name;
        r1f[i].owner = pdbtab_module(&c.tabs, c.tabs.funcs[3 + i].mod);
        r1f[i].shared = true;
    }
    r1f[0].status = ST_DIFF; r1f[0].temp_layout = true;
    r1f[1].status = ST_DIFF; r1f[1].temp_layout = true;
    r1f[2].status = ST_MATCH;
    UnitResult r1 = {.funcs = r1f, .nfuncs = 3};

    TempStopTracker *tr = temp_stops_new(&c);
    temp_stops_record(tr, &u0, &a0, &r0);
    temp_stops_record(tr, &u1, &a1, &r1);
    CHECK_U64((u64)temp_stops_finish(tr, true, 2), 0);

    u8 *d0 = NULL, *dh = NULL;
    size_t s0 = 0, sh = 0;
    REQUIRE(fs_read(u0_path, &d0, &s0));
    REQUIRE(fs_read(hdr_path, &dh, &sh));
    char *t0 = xstrndup((const char *)d0, s0), *th = xstrndup((const char *)dh, sh);
    free(d0), free(dh);
    char *u_l1 = nth_line_copy(t0, 1), *u_l2 = nth_line_copy(t0, 2), *u_l6 = nth_line_copy(t0, 6),
         *u_l7 = nth_line_copy(t0, 7), *u_l11 = nth_line_copy(t0, 11);
    CHECK_STR(u_l1, "// match: 0x00401000");
    CHECK_STR(u_l2, TEMP_STOP_LINE);
    CHECK_STR(u_l6, "");
    CHECK_STR(u_l7, "// match: 0x00401020");
    CHECK_STR(u_l11, "// stop: CRC relocation CRC differs");
    free(u_l1), free(u_l2), free(u_l6), free(u_l7), free(u_l11);
    char *h_l2 = nth_line_copy(th, 2), *h_l3 = nth_line_copy(th, 3), *h_l4 = nth_line_copy(th, 4),
         *h_l5 = nth_line_copy(th, 5), *h_l7 = nth_line_copy(th, 7), *h_l8 = nth_line_copy(th, 8);
    CHECK_STR(h_l2, "// match: 0x00402000");
    CHECK_STR(h_l3, "inline void H0() {}");
    CHECK_STR(h_l4, "// match: 0x00402020");
    CHECK_STR(h_l5, TEMP_STOP_LINE);
    CHECK_STR(h_l7, "");
    CHECK_STR(h_l8, "// match: 0x00402040");
    free(h_l2), free(h_l3), free(h_l4), free(h_l5), free(h_l7), free(h_l8);

    free(t0), free(th);
    annot_list_free(&a0), annot_list_free(&a1), strlist_free(&errs);
    umap_free(&c.mod_has_unit);
    pathmap_free(&c.paths);
    pdbtab_free(&c.tabs);
    free(u0_path), free(u1_path), free(hdr_path), free(src_dir), free(dir);
    return 0;
}

static int test_rtc_diagnostic(const char *base_dir) {
    char *dir = path_join(base_dir, "rtc_diag");
    char *src_dir = path_join(dir, "src");
    char *pdb_dir = path_join(dir, "pdb");
    REQUIRE(fs_mkdirs(src_dir));
    REQUIRE(fs_mkdirs(pdb_dir));

    static u8 code[1] = {0xC3};
    static u8 rtc_data[4] = {0, 0, 0, 0};
    static u8 img[IMG_SIZE];
    build_image(img);
    u8 *t = img + 0x200;
    t[0x000] = 0xC3;
    t[0x500] = 0xC3;

    REQUIRE(write_table(pdb_dir, "modules.tsv",
                        "# mod\tobject\tsource\tcwd\tcmd\n"
                        "0\tm.obj\tC:\\\\orig\\\\m.cpp\tC:\\\\orig\t-Od -YuPCH.h\n"
                        "1\tother.obj\tC:\\\\orig\\\\other.cpp\tC:\\\\orig\t-Od\n"));
    REQUIRE(write_table(pdb_dir, "functions.tsv",
                        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\tfile\tline\tend_line\n"
                        "0x00401000\t1\t1\tgproc\tFoo::Run\t?Run@Foo@@QAEXXZ\t0\tm.obj\tc:\\\\orig\\\\m.cpp\t10\t10\n"
                        "0x00401400\t1\t1\tgproc\tEarlyHelper\t?EarlyHelper@@YA_NXZ\t1\tother.obj\tc:\\\\orig\\\\early.h\t21\t21\n"
                        "0x00401500\t1\t1\tgproc\t_RTC_InitBase\t__RTC_InitBase\t1\tother.obj\t\t0\t0\n"
                        "0x00401600\t1\t1\tgproc\tTrackData::TrackData\t??0TrackData@@QAE@XZ\t1\tother.obj\tc:\\\\orig\\\\track.h\t12\t12\n"
                        "0x00401700\t1\t1\tgproc\tMyStr::`vector deleting destructor'\t??_EMyStr@@QAEPAXI@Z\t1\tother.obj\t\t0\t0\n"
                        "0x00401720\t1\t1\tgproc\tNameList::Clear\t?Clear@NameList@@QAEXXZ\t1\tother.obj\tc:\\\\orig\\\\track.h\t20\t20\n"));
    REQUIRE(write_table(pdb_dir, "publics.tsv",
                        "# va\tname\n"
                        "0x00401000\t?Run@Foo@@QAEXXZ\n"
                        "0x00401400\t?EarlyHelper@@YA_NXZ\n"
                        "0x00401500\t__RTC_InitBase\n"
                        "0x00401600\t??0TrackData@@QAE@XZ\n"
                        "0x00401700\t??_EMyStr@@QAEPAXI@Z\n"
                        "0x00401720\t?Clear@NameList@@QAEXXZ\n"));
    REQUIRE(write_table(pdb_dir, "globals.tsv", "# va\tkind\tname\tmod\n"));
    REQUIRE(write_table(pdb_dir, "contribs.tsv",
                        "# va\tsize\tmod\tcharacteristics_hex\tdata_crc_hex\treloc_crc_hex\n"
                        "0x00401000\t1\t0\t0x60501020\t0x00000000\t0x00000000\n"
                        "0x00401400\t1\t1\t0x60501020\t0x00000000\t0x00000000\n"));
    REQUIRE(write_table(pdb_dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));
    REQUIRE(write_table(pdb_dir, "xrefs.tsv",
                        "# target_va\ttarget_off\tkind\tvia\tva\tfunc_va\tholder_va\tholder_off\n"
                        "0x00401700\t0\tcall\t\t0x00401721\t0x00401720\t0\t0\n"));
    REQUIRE(write_table(pdb_dir, "files.tsv",
                        "# mod\tobject\tindex\tfile\tchecksum_kind\tchecksum_hex\tlines\n"
                        "0\tm.obj\t0\tc:\\\\orig\\\\track.h\tmd5\t0123456789abcdef0123456789abcdef\t0\n"
                        "0\tm.obj\t1\tc:\\\\orig\\\\early.h\tmd5\t11111111111111111111111111111111\t0\n"
                        "0\tm.obj\t2\tc:\\\\orig\\\\m.cpp\tmd5\tfedcba9876543210fedcba9876543210\t1\n"));
    REQUIRE(write_table(pdb_dir, "types.tsv",
                        "# ti_hex\tkind\tname\tsize\tfwdref\tunique\tfields_hex\tdetail\tcomplete_hex\tproperty_hex\tndefs\n"
                        "0x1000\tclass\tMyStr\t4\t0\t\t\t\t\t\t1\n"
                        "0x1001\tarray\tMyStr [3]\t12\t0\t\t\telem=0x1000 index=0x0022\t\t\t\n"
                        "0x1002\tclass\tTrackData\t12\t0\t\t\t\t\t\t1\n"));
    REQUIRE(write_table(pdb_dir, "members.tsv",
                        "# owner_ti_hex\towner\tkind\toffset\ttype_hex\ttype_name\tname\tattr\tvtoff\tdecl\tbitpos\tbitlen\n"
                        "0x1000\tMyStr\tonemethod\t\t0x1010\tvoid __thiscall()\tMyStr\tpublic\t\tMyStr()\t\t\n"
                        "0x1002\tTrackData\tonemethod\t\t0x1011\tvoid __thiscall()\tTrackData\tpublic\t\tTrackData()\t\t\n"
                        "0x1002\tTrackData\tmember\t0\t0x1001\tMyStr [3]\tm_a\tpublic\t\tMyStr m_a[3]\t\t\n"));

    char *hdr_path = path_join(src_dir, "track.h");
    const char *hdr_decl_only = "class TrackData {\npublic:\n    TrackData();\n};\n";
    REQUIRE(fs_write_atomic(hdr_path, hdr_decl_only, strlen(hdr_decl_only)));

    Ctx c;
    memset(&c, 0, sizeof c);
    c.root = dir;
    c.src_dir = xstrdup(src_dir);
    REQUIRE(pdbtab_load(&c.tabs, pdb_dir, PDBTAB_ALL));
    c.have_tabs = true;
    REQUIRE(pe_parse(&c.pe, img, sizeof img, "rtc_diag.exe"));
    c.have_pe = true;
    c.dis = dis_open();
    /* PathMap mapping C:\orig -> src_dir */
    char *pm_text = xprintf("C:\\orig\t%s\n", src_dir);
    REQUIRE(pathmap_parse(&c.paths, pm_text, "paths.tsv", NULL, dir));
    free(pm_text);

    CoffReloc rrel = {0, 3, COFF_REL_I386_DIR32};
    CoffSection secs[2] = {
        {.name = ".text", .raw_size = 1, .characteristics = COFF_SCN_CNT_CODE | COFF_SCN_LNK_COMDAT, .data = code},
        {.name = ".rtc$IMZ",
         .raw_size = 4,
         .nrelocs = 1,
         .characteristics = 0x40301040u,
         .data = rtc_data,
         .relocs = &rrel},
    };
    CoffSymbol syms[4] = {
        {.name = "?Run@Foo@@QAEXXZ", .section = 1, .type = 0x20, .storage_class = COFF_CLASS_EXTERNAL},
        {.name = ".rtc$IMZ",
         .section = 2,
         .storage_class = COFF_CLASS_STATIC,
         .aux_kind = COFF_AUX_SECTION,
         .section_def = {.length = 4, .nrelocs = 1, .number = 1, .selection = COFF_COMDAT_ASSOCIATIVE}},
        {.name = "__RTC_InitBase.rtc$IMZ", .section = 2, .storage_class = COFF_CLASS_STATIC},
        {.name = "__RTC_InitBase", .section = COFF_SYM_UNDEFINED, .type = 0x20, .storage_class = COFF_CLASS_EXTERNAL},
    };
    Coff obj = {0};
    obj.sections = secs;
    obj.nsections = 2;
    obj.symbols = syms;
    obj.nsymbols = 4;

    CHECK_STR(rtc_selection_name(COFF_COMDAT_ASSOCIATIVE), "ASSOCIATIVE");
    u8 sel = 0;
    int assoc = 0;
    REQUIRE(rtc_section_comdat(&obj, 2, &sel, &assoc));
    CHECK_U64(sel, COFF_COMDAT_ASSOCIATIVE);
    CHECK_U64((u64)assoc, 1);

    UnitResult r;
    compare_unit(&c, &c.tabs.modules[0], &obj, &r);
    CHECK_U64(r.rtc_counts[ST_EXTRA], 1);
    CHECK(strstr(r.data[0].detail, "Foo::Run") != NULL);
    CHECK(strstr(r.data[0].detail, "ASSOCIATIVE") != NULL);

    Unit u;
    memset(&u, 0, sizeof u);
    u.mod = &c.tabs.modules[0];
    char *hdr_low = path_normalise(hdr_path);
    str_lower(hdr_low);
    vec_push(&u.read_files, hdr_low);

    char *out_path = path_join(dir, "diag1.txt");
    FILE *fp = fopen(out_path, "wb");
    REQUIRE(fp != NULL);
    rtc_diagnose_unit(&c, &u, &obj, &r, fp);
    fclose(fp);
    u8 *buf = NULL;
    size_t sz = 0;
    REQUIRE(fs_read(out_path, &buf, &sz));
    CHECK(strstr((const char *)buf, "Foo::Run (selection 5 ASSOCIATIVE, module-owned)") != NULL);
    CHECK(strstr((const char *)buf, "has no .rtc contribution") != NULL);
    CHECK(strstr((const char *)buf, "header early COMDAT") != NULL);
    CHECK(strstr((const char *)buf, "EarlyHelper") != NULL);
    CHECK(strstr((const char *)buf, "PCH ??_H ex-offset race: our object does not emit ??_H yet") != NULL);
    CHECK(strstr((const char *)buf, "TrackData") != NULL);
    CHECK(strstr((const char *)buf, "MyStr m_a[3]") != NULL);
    CHECK(strstr((const char *)buf, "PCH ??_H race") != NULL);
    CHECK(strstr((const char *)buf, "included, inline ctor NOT defined") != NULL);
    CHECK(strstr((const char *)buf, "NameList::Clear") != NULL);
    CHECK(strstr((const char *)buf, "immediate ??_E") != NULL);
    free(buf);
    free(out_path);

    /* Now define TrackData() inline in track.h and add ??_H to our object after Foo::Run -> must report
     * "included, defined" and "emits ??_H AFTER unit code". */
    const char *hdr_def = "class TrackData {\npublic:\n    TrackData() {}\n};\n";
    REQUIRE(fs_write_atomic(hdr_path, hdr_def, strlen(hdr_def)));
    CoffSection secs2[3] = {
        secs[0],
        secs[1],
        {.name = ".text", .raw_size = 1, .characteristics = COFF_SCN_CNT_CODE | COFF_SCN_LNK_COMDAT, .data = code},
    };
    CoffSymbol syms2[5] = {
        syms[0],
        syms[1],
        syms[2],
        syms[3],
        {.name = "??_H@YGXPAXIHP6EPAX0@Z@Z", .section = 3, .type = 0x20, .storage_class = COFF_CLASS_EXTERNAL},
    };
    obj.sections = secs2;
    obj.nsections = 3;
    obj.symbols = syms2;
    obj.nsymbols = 5;
    out_path = path_join(dir, "diag2.txt");
    fp = fopen(out_path, "wb");
    REQUIRE(fp != NULL);
    rtc_diagnose_unit(&c, &u, &obj, &r, fp);
    fclose(fp);
    REQUIRE(fs_read(out_path, &buf, &sz));
    CHECK(strstr((const char *)buf, "included, defined") != NULL);
    CHECK(strstr((const char *)buf, "PCH ??_H ex-offset race: our object emits ??_H AFTER unit code") != NULL);
    free(buf);
    free(out_path);

    strlist_free(&u.read_files);
    unit_result_free(&r);
    pathmap_free(&c.paths);
    dis_close(c.dis);
    pdbtab_free(&c.tabs);
    pe_free(&c.pe);
    free(c.src_dir);
    free(hdr_path);
    free(pdb_dir);
    free(src_dir);
    free(dir);
    return 0;
}

static int test_includes_diff(const char *base_dir) {
    char *dir = path_join(base_dir, "includes_diff");
    char *src_dir = path_join(dir, "src");
    char *pdb_dir = path_join(dir, "pdb");
    char *build_dir = path_join(dir, "build");
    REQUIRE(fs_mkdirs(src_dir));
    REQUIRE(fs_mkdirs(pdb_dir));
    REQUIRE(fs_mkdirs(build_dir));

    /* Files on disk: same.h ("abc" -> MD5 90015098...), diff.h ("xyz"), miss_on_disk.h ("abc"), extra.h ("extra"). */
    char *same_h = path_join(src_dir, "same.h");
    char *diff_h = path_join(src_dir, "diff.h");
    char *miss_disk_h = path_join(src_dir, "miss_disk.h");
    char *extra_h = path_join(src_dir, "extra.h");
    char *unit_cpp = path_join(src_dir, "m.cpp");
    REQUIRE(fs_write_atomic(same_h, "abc", 3));
    REQUIRE(fs_write_atomic(diff_h, "xyz", 3));
    REQUIRE(fs_write_atomic(miss_disk_h, "abc", 3));
    REQUIRE(fs_write_atomic(extra_h, "extra", 5));
    REQUIRE(fs_write_atomic(unit_cpp, "", 0));

    REQUIRE(write_table(pdb_dir, "modules.tsv",
                        "# mod\tobject\tsource\tcwd\tcmd\n"
                        "0\tm.obj\tC:\\\\orig\\\\m.cpp\tC:\\\\orig\t-Od\n"));
    REQUIRE(write_table(pdb_dir, "functions.tsv", "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\n"));
    REQUIRE(write_table(pdb_dir, "publics.tsv", "# va\tname\n"));
    REQUIRE(write_table(pdb_dir, "globals.tsv", "# va\tkind\tname\tmod\n"));
    REQUIRE(write_table(pdb_dir, "contribs.tsv", "# va\tsize\tmod\tcharacteristics_hex\tdata_crc_hex\treloc_crc_hex\n"));
    REQUIRE(write_table(pdb_dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));
    REQUIRE(write_table(pdb_dir, "files.tsv",
                        "# mod\tobject\tindex\tfile\tchecksum_kind\tchecksum_hex\tlines\n"
                        "0\tm.obj\t0\tc:\\\\orig\\\\same.h\tmd5\t900150983cd24fb0d6963f7d28e17f72\t0\n"
                        "0\tm.obj\t1\tc:\\\\orig\\\\diff.h\tmd5\t900150983cd24fb0d6963f7d28e17f72\t4\n"
                        "0\tm.obj\t2\tc:\\\\orig\\\\miss_disk.h\tmd5\t900150983cd24fb0d6963f7d28e17f72\t0\n"
                        "0\tm.obj\t3\tc:\\\\orig\\\\miss_gone.h\tmd5\t0cc175b9c0f1b6a831c399e269772661\t0\n"
                        "0\tm.obj\t4\tc:\\\\orig\\\\m.cpp\tmd5\td41d8cd98f00b204e9800998ecf8427e\t1\n"));

    Ctx c;
    memset(&c, 0, sizeof c);
    c.root = dir;
    c.src_dir = xstrdup(src_dir);
    c.build_dir = xstrdup(build_dir);
    REQUIRE(pdbtab_load(&c.tabs, pdb_dir, PDBTAB_ALL));
    c.have_tabs = true;
    char *pm_text = xprintf("C:\\orig\t%s\n", src_dir);
    REQUIRE(pathmap_parse(&c.paths, pm_text, "paths.tsv", NULL, dir));
    free(pm_text);

    Unit u;
    memset(&u, 0, sizeof u);
    u.path = xstrdup(unit_cpp);
    u.rel = xstrdup("m.cpp");
    u.mod = &c.tabs.modules[0];
    const char *ours[] = {same_h, diff_h, extra_h, unit_cpp};
    for (size_t i = 0; i < COUNTOF(ours); i++) {
        char *p = path_normalise(ours[i]);
        str_lower(p);
        vec_push(&u.read_files, p);
    }

    char *out_path = path_join(dir, "inc.txt");
    FILE *fp = fopen(out_path, "wb");
    REQUIRE(fp != NULL);
    REQUIRE(run_unit_includes(&c, &u, fp));
    fclose(fp);

    u8 *buf = NULL;
    size_t sz = 0;
    REQUIRE(fs_read(out_path, &buf, &sz));
    const char *txt = (const char *)buf;
    CHECK(strstr(txt, "original headers not included by ours (2):") != NULL);
    CHECK(strstr(txt, "miss_disk.h  [on disk, md5 same (90015098)]") != NULL);
    CHECK(strstr(txt, "miss_gone.h  [missing on disk; orig md5:0cc175b9]") != NULL);
    CHECK(strstr(txt, "our headers not read by original (1):") != NULL);
    CHECK(strstr(txt, "extra.h") != NULL);
    CHECK(strstr(txt, "included in both (2: 1 md5 same, 1 md5 differs):") != NULL);
    CHECK(strstr(txt, "same.h  [md5 same (90015098)]") != NULL);
    CHECK(strstr(txt, "diff.h  [md5 differs: ours d16fb36f vs orig 90015098; has lines]") != NULL);
    CHECK(strstr(txt, "md5 (4 recorded): 2 same, 1 differs, 1 missing on disk") != NULL);
    free(buf);
    free(out_path);

    unit_free(&u);
    pathmap_free(&c.paths);
    pdbtab_free(&c.tabs);
    free(c.src_dir);
    free(c.build_dir);
    free(same_h);
    free(diff_h);
    free(miss_disk_h);
    free(extra_h);
    free(unit_cpp);
    free(build_dir);
    free(pdb_dir);
    free(src_dir);
    free(dir);
    return 0;
}

static int test_merge_check(const char *base_dir) {
    char *dir = path_join(base_dir, "merge_check");
    char *src_dir = path_join(dir, "src");
    char *pdb_dir = path_join(dir, "pdb");
    REQUIRE(fs_mkdirs(src_dir));
    REQUIRE(fs_mkdirs(pdb_dir));

    REQUIRE(write_table(pdb_dir, "modules.tsv", "# mod\tobject\tsource\tcwd\tcmd\n0\tm.obj\tC:\\\\orig\\\\m.cpp\tC:\\\\orig\t-Od\n"));
    REQUIRE(write_table(pdb_dir, "functions.tsv",
                        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\tfile\tline\tend_line\n"
                        "0x00401000\t10\t10\tgproc\tBuf<32>::Print\t?Print@?$Buf@$0CA@@@QAAHPBDZZ\t0\tm.obj\tc:\\\\orig\\\\buf.h\t10\t12\n"
                        "0x00401020\t10\t10\tgproc\tBuf<64>::Print\t?Print@?$Buf@$0EA@@@QAAHPBDZZ\t0\tm.obj\tc:\\\\orig\\\\buf.h\t10\t12\n"
                        "0x00401040\t10\t10\tgproc\tBar::Get\t?Get@Bar@@QAEHXZ\t0\tm.obj\tc:\\\\orig\\\\clean.h\t4\t4\n"));
    REQUIRE(write_table(pdb_dir, "publics.tsv", "# va\tname\n"));
    REQUIRE(write_table(pdb_dir, "globals.tsv", "# va\tkind\tname\tmod\n"));
    REQUIRE(write_table(pdb_dir, "contribs.tsv", "# va\tsize\tmod\tcharacteristics_hex\tdata_crc_hex\treloc_crc_hex\n"));
    REQUIRE(write_table(pdb_dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));

    PdbTables tabs;
    REQUIRE(pdbtab_load(&tabs, pdb_dir, PDBTAB_ALL));

    /* Case 1: Clean header with valid overloads and #ifdef/#else branches, plus a 1-line shift -> rc 0 (no dups). */
    char *clean_h = path_join(src_dir, "clean.h");
    const char *clean_src =
        "class Bar {\n"
        "public:\n"
        "    // match: 0x00401040\n"
        "    int Get()\n"
        "    { return 1; }\n" /* open line 5 vs PDB 4 -> +1 shift */
        "    int Get() const { return 2; }\n"
        "    void Set(int x) { (void)x; }\n"
        "    void Set(float y) { (void)y; }\n"
        "#ifdef FOO\n"
        "    int Branch() { return 1; }\n"
        "#else\n"
        "    int Branch() { return 2; }\n"
        "#endif\n"
        "};\n";
    REQUIRE(fs_write_atomic(clean_h, clean_src, strlen(clean_src)));

    /* Case 2: Duplicate template definition (even with renamed template param & top-level const) + dup // match: */
    char *buf_h = path_join(src_dir, "buf.h");
    const char *buf_src =
        "template<unsigned int N> class Buf { public: int __cdecl Print(const char *const fmt, ...); };\n"
        "// match: 0x00401000\n"
        "template<unsigned int BUFFER_SIZE>\n"
        "inline int __cdecl Buf<BUFFER_SIZE>::Print(const char *const szFormat, ...)\n"
        "{\n"
        "    return 0;\n"
        "}\n"
        "// match: 0x00401020\n"
        "template <unsigned int SZ>\n"
        "inline int __cdecl Buf<SZ>::Print(const char *szFmt, ...)\n"
        "{\n"
        "    return 0;\n"
        "}\n";
    REQUIRE(fs_write_atomic(buf_h, buf_src, strlen(buf_src)));

    /* Case 3: Duplicate annotation across two files + // addr: sharing with // match: (allowed). */
    char *other_h = path_join(src_dir, "other.h");
    const char *other_src =
        "// addr: 0x00401040\n"
        "int Get();\n"
        "// match: 0x00401000\n"
        "void DupElsewhere() {}\n";
    REQUIRE(fs_write_atomic(other_h, other_src, strlen(other_src)));

    /* Run on clean.h only -> 0 dups, 1 line shift -> exit code 0. */
    StrList only_clean = {0};
    vec_push(&only_clean, xstrdup(clean_h));
    char *out1 = path_join(dir, "mc1.txt");
    FILE *fp = fopen(out1, "wb");
    REQUIRE(fp != NULL);
    MergeCheckCounts c1 = {0};
    int rc1 = merge_check_files(dir, src_dir, &tabs, &only_clean, &c1, fp);
    fclose(fp);
    CHECK_U64((u64)rc1, 0);
    CHECK_U64(c1.dup_defs, 0);
    CHECK_U64(c1.dup_annots, 0);
    CHECK_U64(c1.line_shifts, 1);
    u8 *b1 = NULL;
    size_t s1 = 0;
    REQUIRE(fs_read(out1, &b1, &s1));
    CHECK(strstr((const char *)b1, "SHIFT") != NULL);
    CHECK(strstr((const char *)b1, "Bar::Get") != NULL);
    free(b1);
    free(out1);
    strlist_free(&only_clean);

    /* Run on buf.h -> 1 duplicate template def + 1 cross-file duplicate // match: (with other.h) -> exit code 1. */
    StrList only_buf = {0};
    vec_push(&only_buf, xstrdup(buf_h));
    char *out2 = path_join(dir, "mc2.txt");
    fp = fopen(out2, "wb");
    REQUIRE(fp != NULL);
    MergeCheckCounts c2 = {0};
    int rc2 = merge_check_files(dir, src_dir, &tabs, &only_buf, &c2, fp);
    fclose(fp);
    CHECK_U64((u64)rc2, 1);
    CHECK_U64(c2.dup_defs, 1);
    CHECK_U64(c2.dup_annots, 1);
    u8 *b2 = NULL;
    size_t s2 = 0;
    REQUIRE(fs_read(out2, &b2, &s2));
    CHECK(strstr((const char *)b2, "DUPDEF") != NULL);
    CHECK(strstr((const char *)b2, "Buf<SZ>::Print") != NULL);
    CHECK(strstr((const char *)b2, "DUPANNOT") != NULL);
    CHECK(strstr((const char *)b2, "0x00401000") != NULL);
    free(b2);
    free(out2);
    strlist_free(&only_buf);

    pdbtab_free(&tabs);
    free(clean_h);
    free(buf_h);
    free(other_h);
    free(pdb_dir);
    free(src_dir);
    free(dir);
    return 0;
}

typedef struct {
    const char *rev0;
    const char *rev1;
} MockMergeRefs;

static bool mock_read_ref(void *ctx, const char *rel, size_t ref_idx, char **text_out, size_t *len_out) {
    const MockMergeRefs *mr = ctx;
    (void)rel;
    const char *src = ref_idx == 0 ? mr->rev0 : ref_idx == 1 ? mr->rev1 : NULL;
    if (!src) return false;
    *text_out = xstrdup(src);
    *len_out = strlen(src);
    return true;
}

static int test_merge_check_new_shifts(const char *base_dir) {
    char *dir = path_join(base_dir, "merge_check_new");
    char *src_dir = path_join(dir, "src");
    char *pdb_dir = path_join(dir, "pdb");
    REQUIRE(fs_mkdirs(src_dir));
    REQUIRE(fs_mkdirs(pdb_dir));

    REQUIRE(write_table(pdb_dir, "modules.tsv", "# mod\tobject\tsource\tcwd\tcmd\n0\tm.obj\tC:\\\\orig\\\\m.cpp\tC:\\\\orig\t-Od\n"));
    REQUIRE(write_table(pdb_dir, "functions.tsv",
                        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\tfile\tline\tend_line\n"
                        "0x00401000\t10\t10\tgproc\tFoo::OldShift\t?OldShift@Foo@@QAEXXZ\t0\tm.obj\tc:\\\\orig\\\\f.h\t2\t2\n"
                        "0x00401020\t10\t10\tgproc\tFoo::BrokeFromBase\t?BrokeFromBase@Foo@@QAEXXZ\t0\tm.obj\tc:\\\\orig\\\\f.h\t6\t6\n"
                        "0x00401040\t10\t10\tgproc\tFoo::BrokeFromP2\t?BrokeFromP2@Foo@@QAEXXZ\t0\tm.obj\tc:\\\\orig\\\\f.h\t10\t10\n"
                        "0x00401060\t10\t10\tgproc\tFoo::EndExpanded\t?EndExpanded@Foo@@QAEXXZ\t0\tm.obj\tc:\\\\orig\\\\f.h\t14\t14\n"));
    REQUIRE(write_table(pdb_dir, "publics.tsv", "# va\tname\n"));
    REQUIRE(write_table(pdb_dir, "globals.tsv", "# va\tkind\tname\tmod\n"));
    REQUIRE(write_table(pdb_dir, "contribs.tsv", "# va\tsize\tmod\tcharacteristics_hex\tdata_crc_hex\treloc_crc_hex\n"));
    REQUIRE(write_table(pdb_dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));

    PdbTables tabs;
    REQUIRE(pdbtab_load(&tabs, pdb_dir, PDBTAB_ALL));

    /* Base (rev0): OldShift is already shifted (L3 vs PDB 2); BrokeFromBase is aligned (L6 == PDB 6); EndExpanded is
     * aligned (14..14 == PDB 14..14); BrokeFromP2 is absent. */
    const char *rev0 =
        "class Foo {\n"                         /* L1 */
        "    // match: 0x00401000\n"            /* L2 */
        "    void OldShift() {}\n"              /* L3 vs PDB 2 (already shifted) */
        "\n"                                    /* L4 */
        "    // match: 0x00401020\n"            /* L5 */
        "    void BrokeFromBase() {}\n"         /* L6 == PDB 6 */
        "\n\n\n\n\n\n"                          /* L7..12 */
        "    // match: 0x00401060\n"            /* L13 */
        "    void EndExpanded() {}\n"           /* L14..14 == PDB 14..14 */
        "};\n";
    /* Parent 2 (rev1): has BrokeFromP2 aligned at L10 == PDB 10. */
    const char *rev1 =
        "class Foo {\n"                         /* L1 */
        "\n\n\n\n\n\n\n"                        /* L2..8 */
        "    // match: 0x00401040\n"            /* L9 */
        "    void BrokeFromP2() {}\n"           /* L10 == PDB 10 */
        "};\n";
    /* Current merged file: OldShift still L3 (pre-existing), BrokeFromBase pushed to L7 (new), BrokeFromP2 pushed to
     * L11 (new), EndExpanded still opens at L14 but ends at L15 (new range-end diff). */
    const char *cur =
        "class Foo {\n"                         /* L1 */
        "    // match: 0x00401000\n"            /* L2 */
        "    void OldShift() {}\n"              /* L3 vs PDB 2 (pre-existing) */
        "\n\n"                                  /* L4..5 */
        "    // match: 0x00401020\n"            /* L6 */
        "    void BrokeFromBase() {}\n"         /* L7 vs PDB 6 (NEW!) */
        "\n\n"                                  /* L8..9 */
        "    // match: 0x00401040\n"            /* L10 */
        "    void BrokeFromP2() {}\n"           /* L11 vs PDB 10 (NEW!) */
        "\n"                                    /* L12 */
        "    // match: 0x00401060\n"            /* L13 */
        "    void EndExpanded() {\n"            /* L14 == PDB 14, close L15 vs PDB 14 (NEW range-end!) */
        "    }\n"                               /* L15 */
        "};\n";

    char *fh = path_join(src_dir, "f.h");
    REQUIRE(fs_write_atomic(fh, cur, strlen(cur)));

    StrList files = {0};
    vec_push(&files, xstrdup(fh));
    MockMergeRefs mr = {rev0, rev1};
    const char *labels[2] = {"base", "HEAD^2"};
    MergeCheckRefs refs = {labels, 2, mock_read_ref, &mr};

    char *out_path = path_join(dir, "out.txt");
    FILE *fp = fopen(out_path, "wb");
    REQUIRE(fp != NULL);
    MergeCheckCounts cnt = {0};
    int rc = merge_check_files_ex(dir, src_dir, &tabs, &files, &refs, &cnt, fp);
    fclose(fp);

    CHECK_U64((u64)rc, 0);
    CHECK_U64(cnt.line_shifts, 3);
    CHECK_U64(cnt.new_line_shifts, 2);
    CHECK_U64(cnt.line_end_diffs, 1);
    CHECK_U64(cnt.new_line_end_diffs, 1);

    u8 *buf = NULL;
    size_t sz = 0;
    REQUIRE(fs_read(out_path, &buf, &sz));
    const char *txt = (const char *)buf;
    CHECK(strstr(txt, "pre-existing linecheck shifts (1):") != NULL);
    CHECK(strstr(txt, "SHIFT    src\\f.h:3") != NULL);
    CHECK(strstr(txt, "new linecheck shifts introduced by this merge (3):") != NULL);
    CHECK(strstr(txt, "NEWSHIFT src\\f.h:7") != NULL);
    CHECK(strstr(txt, "[was aligned at base]") != NULL);
    CHECK(strstr(txt, "NEWSHIFT src\\f.h:11") != NULL);
    CHECK(strstr(txt, "[was aligned at HEAD^2]") != NULL);
    CHECK(strstr(txt, "NEWSHIFT src\\f.h:14") != NULL);
    CHECK(strstr(txt, "2 new linecheck shifts (+ 1 new header range-end diff), 1 pre-existing shift") != NULL);
    free(buf);
    free(out_path);
    strlist_free(&files);
    pdbtab_free(&tabs);
    free(fh);
    free(pdb_dir);
    free(src_dir);
    free(dir);
    return 0;
}

static int test_aligned_ebx_temp_layout(const char *base_dir) {
    char *dir = path_join(base_dir, "ebx_temp");
    REQUIRE(fs_mkdirs(dir));
    REQUIRE(write_table(dir, "modules.tsv", "# mod\tobject\tsource\tcwd\tcmd\n0\tm.obj\tC:\\\\m.cpp\tC:\\\\t\t-Od\n"));
    REQUIRE(write_table(dir, "functions.tsv",
                        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\n"
                        "0x00401000\t27\t27\tgproc\tAlignedFn\t?AlignedFn@@YAXH@Z\t0\tm.obj\n"));
    REQUIRE(write_table(dir, "publics.tsv", "# va\tname\n0x00401000\t?AlignedFn@@YAXH@Z\n"));
    REQUIRE(write_table(dir, "globals.tsv", "# va\tkind\tname\tmod\n"));
    REQUIRE(write_table(dir, "contribs.tsv", "# va\tsize\tmod\tcharacteristics_hex\tdata_crc_hex\treloc_crc_hex\n"));
    REQUIRE(write_table(dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));
    /* Named parameter at regrel [ebx+8] (must never be treated as a temporary). */
    REQUIRE(write_table(dir, "locals.tsv",
                        "# func_va\tkind\toffset\tregister\ttype_hex\ttype_name\tname\tdepth\tparam\tdecl\tva\n"
                        "0x00401000\tregrel\t8\tebx\t0x0074\tint\txParam\t0\t1\tint xParam\t\n"));
    REQUIRE(write_table(dir, "types.tsv", "# ti_hex\tsize\n"));

    Ctx c;
    memset(&c, 0, sizeof c);
    REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
    c.have_tabs = true;
    c.dis = dis_open();

    /* SSE-aligned frame:
     *   push ebx               (53)
     *   mov  ebx, esp          (8B DC)
     *   sub  esp, 8            (83 EC 08)
     *   and  esp, -16          (83 E4 F0)
     *   mov  eax, [ebx + 8]    (8B 43 08)  <- named param (unchanged)
     *   mov  [ebx - 0x20], eax (89 43 E0)  <- temp slot A
     *   mov  [ebx - 0x30], eax (89 43 D0)  <- temp slot B
     *   mov  ecx, [ebx - 0x20] (8B 4B E0)  <- temp slot A
     *   mov  esp, ebx          (8B E3)
     *   pop  ebx               (5B)
     *   ret                    (C3)
     * Total: 25 bytes. */
    static const u8 ours_ebx[25] = {
        0x53, 0x8B, 0xDC, 0x83, 0xEC, 0x08, 0x83, 0xE4, 0xF0,
        0x8B, 0x43, 0x08,
        0x89, 0x43, 0xE0,
        0x89, 0x43, 0xD0,
        0x8B, 0x4B, 0xE0,
        0x8B, 0xE3, 0x5B, 0xC3,
    };
    /* Target swaps temp slots -0x20 <-> -0x30. */
    static const u8 tgt_ebx[25] = {
        0x53, 0x8B, 0xDC, 0x83, 0xEC, 0x08, 0x83, 0xE4, 0xF0,
        0x8B, 0x43, 0x08,
        0x89, 0x43, 0xD0,
        0x89, 0x43, 0xE0,
        0x8B, 0x4B, 0xD0,
        0x8B, 0xE3, 0x5B, 0xC3,
    };
    /* Target wrongly changes named param [ebx+8] -> [ebx+12] -> must be rejected! */
    static const u8 tgt_param[25] = {
        0x53, 0x8B, 0xDC, 0x83, 0xEC, 0x08, 0x83, 0xE4, 0xF0,
        0x8B, 0x43, 0x0C,
        0x89, 0x43, 0xE0,
        0x89, 0x43, 0xD0,
        0x8B, 0x4B, 0xE0,
        0x8B, 0xE3, 0x5B, 0xC3,
    };
    /* Non-aligned function where ebx is a GP pointer: [ebx+0x10] vs [ebx+0x14] must be rejected! */
    static const u8 ours_gp[9] = {0x53, 0x8B, 0xD9, 0x8B, 0x43, 0x10, 0x5B, 0xC3, 0x90};
    static const u8 tgt_gp[9] = {0x53, 0x8B, 0xD9, 0x8B, 0x43, 0x14, 0x5B, 0xC3, 0x90};

    CoffSection sec = {.name = ".text", .raw_size = 25, .characteristics = COFF_SCN_CNT_CODE, .data = (u8 *)ours_ebx};
    Coff obj = {0};
    obj.sections = &sec;
    obj.nsections = 1;
    FuncResult fr = {0};
    fr.pdb = &c.tabs.funcs[0];
    fr.va = 0x00401000;
    fr.section = 1;
    fr.length = 25;
    fr.expected = 25;
    c.tabs.funcs[0].size = 25;
    c.tabs.funcs[0].contrib_size = 25;

    u32 nslots = 0;
    i32 fdelta = 0;
    CHECK(check_temp_layout_diff(&c, &obj, &fr, ours_ebx, tgt_ebx, NULL, 25, &nslots, &fdelta, NULL, NULL));
    CHECK_U64(nslots, 2);
    CHECK_U64((u64)fdelta, 0);
    /* Changing named param [ebx+8] must be rejected! */
    CHECK(!check_temp_layout_diff(&c, &obj, &fr, ours_ebx, tgt_param, NULL, 25, &nslots, &fdelta, NULL, NULL));

    /* Non-aligned GP ebx pointer diff must be rejected! */
    sec.raw_size = 9;
    sec.data = (u8 *)ours_gp;
    fr.length = 9;
    fr.expected = 9;
    c.tabs.funcs[0].size = 9;
    c.tabs.funcs[0].contrib_size = 9;
    CHECK(!check_temp_layout_diff(&c, &obj, &fr, ours_gp, tgt_gp, NULL, 9, &nslots, &fdelta, NULL, NULL));

    dis_close(c.dis);
    free(c.frame_locals);
    umap_free(&c.frame_locals_first);
    pdbtab_free(&c.tabs);
    free(dir);
    return 0;
}

    /* Call test_rtc_diagnostic from run_tests below */
/* Annotation parsing: LF vs CRLF vs UTF-16LE, // Class::Method + multi-line signature, block comments,
 * flexible spacing, declaration-only rejection, and unattached annotation warnings. */
static int test_annotation_parsing_edge_cases(const char *base_dir) {
    char *dir = path_join(base_dir, "annot_edge");
    REQUIRE(fs_mkdirs(dir));

    static const char lf_src[] =
        "// match: 0x00403000\n"
        "// Foo::MultiLine\n"
        "void\n"
        "Foo::MultiLine(\n"
        "    int a,\n"
        "    /* comment (not params) */\n"
        "    int b)\n"
        "{\n"
        "}\n"
        "//match: 0x00403040\n"
        "//  Foo::FlexSpace\n"
        "int Foo::FlexSpace(void)\n"
        "{\n"
        "    return 0;\n"
        "}\n"
        "/*\n"
        "// match: 0x00403080\n"
        "void InsideBlockComment() {}\n"
        "*/\n"
        "// match: 0x004030C0\n"
        "// Foo::RetFnPtr\n"
        "void (*Foo::RetFnPtr(int x))(int)\n"
        "{\n"
        "    return 0;\n"
        "}\n";

    /* Write as LF, CRLF, and UTF-16LE (LF), and verify all three parse identically. */
    char *p_lf = path_join(dir, "lf.cpp");
    char *p_crlf = path_join(dir, "crlf.cpp");
    char *p_u16 = path_join(dir, "u16le.cpp");
    REQUIRE(fs_write_atomic(p_lf, lf_src, sizeof lf_src - 1));
    StrBuf crlf_buf = {0};
    for (const char *q = lf_src; *q; q++) {
        if (*q == '\n') sb_puts(&crlf_buf, "\r\n");
        else sb_putc(&crlf_buf, *q);
    }
    REQUIRE(fs_write_atomic(p_crlf, sb_cstr(&crlf_buf), crlf_buf.len));
    sb_free(&crlf_buf);
    size_t u16_len = 2 + (sizeof lf_src - 1) * 2;
    u8 *u16 = xmalloc(u16_len);
    u16[0] = 0xFF;
    u16[1] = 0xFE;
    for (size_t k = 0; k < sizeof lf_src - 1; k++) {
        u16[2 + k * 2] = (u8)lf_src[k];
        u16[2 + k * 2 + 1] = 0;
    }
    REQUIRE(fs_write_atomic(p_u16, u16, u16_len));
    free(u16);

    const char *paths[3] = {p_lf, p_crlf, p_u16};
    for (int pi = 0; pi < 3; pi++) {
        AnnotList al = {0};
        StrList errs = {0};
        REQUIRE(annot_scan(paths[pi], &al, &errs));
        CHECK_U64(errs.len, 0);
        REQUIRE(al.len == 3);
        CHECK_U64(al.data[0].va, 0x00403000);
        CHECK_STR(al.data[0].def_name, "Foo::MultiLine");
        CHECK(al.data[0].has_nparams && al.data[0].nparams == 2);
        CHECK_U64(al.data[1].va, 0x00403040);
        CHECK_STR(al.data[1].def_name, "Foo::FlexSpace");
        CHECK(al.data[1].has_nparams && al.data[1].nparams == 0);
        CHECK_U64(al.data[2].va, 0x004030C0);
        CHECK_STR(al.data[2].def_name, "Foo::RetFnPtr");
        CHECK(al.data[2].has_nparams && al.data[2].nparams == 1);
        annot_list_free(&al);
        strlist_free(&errs);
    }

    /* Declaration-only after // match: is flagged, never silently accepted. */
    char *p_decl = path_join(dir, "decl.cpp");
    static const char decl_src[] =
        "// match: 0x00403000\n"
        "// Foo::MultiLine\n"
        "void Foo::MultiLine(int a, int b);\n";
    REQUIRE(fs_write_atomic(p_decl, decl_src, sizeof decl_src - 1));
    {
        AnnotList al = {0};
        StrList errs = {0};
        REQUIRE(annot_scan(p_decl, &al, &errs));
        CHECK_U64(errs.len, 1);
        if (errs.len) CHECK(strstr(errs.data[0], "declaration") != NULL);
        annot_list_free(&al);
        strlist_free(&errs);
    }

    /* annot_check_ex warns when a unit's own // match: did not attach to any function in UnitResult. */
    {
        static const char mods_tsv[] = "# mod\tobject\tlibrary\tobj_path\tsource\tcwd\tcompiler\tcmd\tmodule_pdb\n"
                                       "0\tu.obj\t\tu.obj\tu.cpp\t.\tcl\t\t\n";
        static const char funcs_tsv[] =
            "# va\trva\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\tfile\tline\tend_line\tret_type\tnparams\n"
            "0x00403000\t0x00003000\t16\t16\tgproc\tFoo::MultiLine\t?MultiLine@Foo@@QAEXHH@Z\t0\tu.obj\tu.cpp\t8\t9\tvoid\t2\n";
        static const char empty_pub[] = "# va\trva\tflags_hex\tname\tundecorated\n";
        static const char empty_glob[] = "# va\trva\tkind\tname\ttype_hex\ttype_name\tmod\tfunc_va\tsize\tcontrib_mod\tdecl\n";
        static const char empty_ct[] = "# va\trva\tsection\toffset_hex\tsize\tcharacteristics_hex\tmod\tdata_crc_hex\treloc_crc_hex\n";
        static const char empty_th[] = "# va\tsize\ttarget_va\tkind\ttarget_name\n";
        char *mpath = path_join(dir, "modules.tsv"), *fpath = path_join(dir, "functions.tsv"),
             *ppath = path_join(dir, "publics.tsv"), *gpath = path_join(dir, "globals.tsv"),
             *cpath = path_join(dir, "contribs.tsv"), *tpath = path_join(dir, "thunks.tsv");
        REQUIRE(fs_write_atomic(mpath, mods_tsv, sizeof mods_tsv - 1));
        REQUIRE(fs_write_atomic(fpath, funcs_tsv, sizeof funcs_tsv - 1));
        REQUIRE(fs_write_atomic(ppath, empty_pub, sizeof empty_pub - 1));
        REQUIRE(fs_write_atomic(gpath, empty_glob, sizeof empty_glob - 1));
        REQUIRE(fs_write_atomic(cpath, empty_ct, sizeof empty_ct - 1));
        REQUIRE(fs_write_atomic(tpath, empty_th, sizeof empty_th - 1));
        free(mpath), free(fpath), free(ppath), free(gpath), free(cpath), free(tpath);

        Ctx c;
        memset(&c, 0, sizeof c);
        c.root = dir;
        REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
        c.have_tabs = true;

        char *u_path = path_join(dir, "u.cpp");
        static const char u_src[] =
            "// match: 0x00403000\n"
            "// Foo::MultiLine\n"
            "void\n"
            "Foo::MultiLine(int a, int b)\n"
            "{\n"
            "}\n";
        REQUIRE(fs_write_atomic(u_path, u_src, sizeof u_src - 1));
        AnnotList al = {0};
        StrList errs = {0}, warns = {0};
        REQUIRE(annot_scan(u_path, &al, &errs));
        CHECK_U64(errs.len, 0);
        Unit u = {0};
        u.path = u_path;
        u.mod = &c.tabs.modules[0];
        UnitResult empty_r;
        memset(&empty_r, 0, sizeof empty_r);
        annot_check_ex(&c, &u, &al, &empty_r, &errs, &warns);
        CHECK_U64(errs.len, 0);
        CHECK_U64(warns.len, 1);
        if (warns.len) CHECK(strstr(warns.data[0], "did not attach") != NULL);
        annot_list_free(&al);
        strlist_free(&errs);
        strlist_free(&warns);
        pdbtab_free(&c.tabs);
        free(u_path);
    }

    free(p_lf), free(p_crlf), free(p_u16), free(p_decl), free(dir);
    return 0;
}

/* ---- line-table comparison (.debug$S C13 lines vs lines.tsv) --------------------------------------------------- */

static void append_le16(StrBuf *sb, u16 v) {
    u8 b[2] = {(u8)v, (u8)(v >> 8)};
    sb_append(sb, b, 2);
}

static void append_le32(StrBuf *sb, u32 v) {
    u8 b[4] = {(u8)v, (u8)(v >> 8), (u8)(v >> 16), (u8)(v >> 24)};
    sb_append(sb, b, 4);
}

static int test_line_table_comparison(const char *base_dir) {
    /* 1. Pure line-table alignment tests */
    {
        static const CodeLine a[] = {{0x00, 10}, {0x10, 12}, {0x18, 14}, {0x24, 16}};
        static const CodeLine b_exact[] = {{0x00, 10}, {0x10, 12}, {0x18, 14}, {0x24, 16}};
        static const CodeLine b_shift[] = {{0x00, 10}, {0x10, 13}, {0x18, 14}, {0x24, 16}};
        static const CodeLine b_struct[] = {{0x00, 10}, {0x10, 13}, {0x20, 15}, {0x24, 16}};
        FuncLines fl;
        LineDiffEntry *diffs = NULL;
        size_t ndiffs = 0;

        compare_func_line_entries(a, COUNTOF(a), b_exact, COUNTOF(b_exact), &diffs, &ndiffs, &fl);
        CHECK(fl.checked && fl.has_entries && fl.exact);
        CHECK_U64(fl.extra, 0);
        CHECK_U64(fl.missing, 0);
        CHECK_U64(fl.shifted, 0);
        CHECK_STR(fl.summary, "exact");
        CHECK_U64(ndiffs, 4);
        free(fl.summary);
        free(diffs);

        compare_func_line_entries(a, COUNTOF(a), b_shift, COUNTOF(b_shift), &diffs, &ndiffs, &fl);
        CHECK(fl.checked && fl.has_entries && !fl.exact);
        CHECK_U64(fl.extra, 0);
        CHECK_U64(fl.missing, 0);
        CHECK_U64(fl.shifted, 1);
        CHECK(fl.summary && strstr(fl.summary, "1 shifted (+0x0010 L12 vs L13)") != NULL);
        free(fl.summary);
        free(diffs);

        compare_func_line_entries(a, COUNTOF(a), b_struct, COUNTOF(b_struct), &diffs, &ndiffs, &fl);
        CHECK(fl.checked && fl.has_entries && !fl.exact);
        CHECK_U64(fl.extra, 1);
        CHECK_U64(fl.missing, 1);
        CHECK_U64(fl.shifted, 1);
        CHECK(fl.summary && strstr(fl.summary, "1 extra (+0x0018 L14)") != NULL);
        CHECK(fl.summary && strstr(fl.summary, "1 missing (+0x0020 L15)") != NULL);
        CHECK(fl.summary && strstr(fl.summary, "1 shifted (+0x0010 L12 vs L13)") != NULL);
        CHECK_U64(ndiffs, 5);
        CHECK(diffs[1].kind == LINE_SHIFTED && diffs[1].offset == 0x10);
        CHECK(diffs[2].kind == LINE_EXTRA && diffs[2].offset == 0x18 && diffs[2].ours_line == 14);
        CHECK(diffs[3].kind == LINE_MISSING && diffs[3].offset == 0x20 && diffs[3].target_line == 15);
        free(fl.summary);
        free(diffs);

        /* Empty on both sides: no line table */
        compare_func_line_entries(NULL, 0, NULL, 0, NULL, NULL, &fl);
        CHECK(fl.checked && !fl.has_entries && !fl.exact && fl.summary == NULL);
    }

    /* 2. Synthetic COFF .debug$S C13 DEBUG_S_LINES extraction + compare_unit */
    {
        char *dir = path_join(base_dir, "line_cmp");
        REQUIRE(fs_mkdirs(dir));
        static u8 code[12] = {0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0xC3};
        static u8 img[IMG_SIZE];
        build_image(img);
        memcpy(img + 0x200, code, sizeof code);

        /* Build C13 .debug$S payload: sig=4, DEBUG_S_LINES (0xF2) with 3 entries: (0,10), (4,11), (11,12). */
        StrBuf ds = {0};
        append_le32(&ds, 4);                /* CV_SIGNATURE_C13 */
        append_le32(&ds, 0xF2);             /* DEBUG_S_LINES */
        append_le32(&ds, 12 + 12 + 3 * 8);  /* sub_len = 48 */
        u32 off_con_pos = (u32)ds.len;
        append_le32(&ds, 0);                /* off_con (SECREL -> _f) */
        append_le16(&ds, 0);                /* seg_con (SECTION -> _f) */
        append_le16(&ds, 0);                /* flags */
        append_le32(&ds, sizeof code);      /* cb_contrib */
        append_le32(&ds, 0);                /* file_id */
        append_le32(&ds, 3);                /* n = 3 */
        append_le32(&ds, 12 + 3 * 8);       /* cb = 36 */
        append_le32(&ds, 0);  append_le32(&ds, 0x80000000u | 10u);
        append_le32(&ds, 4);  append_le32(&ds, 0x80000000u | 11u);
        append_le32(&ds, 11); append_le32(&ds, 0x80000000u | 12u);

        CoffReloc ds_relocs[2] = {
            {off_con_pos, 1, COFF_REL_I386_SECREL},
            {off_con_pos + 4, 1, COFF_REL_I386_SECTION},
        };
        CoffSection secs[2];
        memset(secs, 0, sizeof secs);
        secs[0].name = ".text";
        secs[0].characteristics = COFF_SCN_CNT_CODE | COFF_SCN_LNK_COMDAT;
        secs[0].data = code;
        secs[0].raw_size = sizeof code;
        secs[1].name = ".debug$S";
        secs[1].characteristics = COFF_SCN_CNT_INIT_DATA | COFF_SCN_LNK_COMDAT;
        secs[1].data = (const u8 *)ds.data;
        secs[1].raw_size = (u32)ds.len;
        secs[1].relocs = ds_relocs;
        secs[1].nrelocs = 2;

        CoffSymbol syms[2];
        memset(syms, 0, sizeof syms);
        syms[0].name = ".text";
        syms[0].section = 1;
        syms[0].storage_class = COFF_CLASS_STATIC;
        syms[0].aux_kind = COFF_AUX_SECTION;
        syms[0].section_def.selection = COFF_COMDAT_NODUPLICATES;
        syms[1].name = "_f";
        syms[1].section = 1;
        syms[1].type = 0x20;
        syms[1].storage_class = COFF_CLASS_EXTERNAL;

        Coff obj;
        memset(&obj, 0, sizeof obj);
        obj.sections = secs;
        obj.nsections = 2;
        obj.symbols = syms;
        obj.nsymbols = 2;

        CodeLine *extracted = NULL;
        size_t nextracted = 0;
        obj_extract_lines(&obj, 1, 0, sizeof code, &extracted, &nextracted);
        REQUIRE(nextracted == 3);
        CHECK_U64(extracted[0].offset, 0); CHECK_U64(extracted[0].line, 10);
        CHECK_U64(extracted[1].offset, 4); CHECK_U64(extracted[1].line, 11);
        CHECK_U64(extracted[2].offset, 11); CHECK_U64(extracted[2].line, 12);
        free(extracted);

        u32 dcrc = contrib_data_crc(code, sizeof code);
        u32 rcrc = contrib_reloc_crc(&obj, 1, NULL);
        REQUIRE(write_table(dir, "modules.tsv", "# mod\tobject\tsource\tcwd\tcmd\n0\tf.obj\tC:/f.cpp\tC:/\t-Od\n"));
        REQUIRE(write_table(dir, "functions.tsv",
                            "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\tfile\tline\tend_line\n"
                            "0x00401000\t12\t12\tgproc\tf\t_f\t0\tf.obj\tc:/f.cpp\t10\t12\n"));
        REQUIRE(write_table(dir, "publics.tsv", "# va\tname\n0x00401000\t_f\n"));
        REQUIRE(write_table(dir, "globals.tsv", "# va\tkind\tname\tmod\n"));
        char contribs[200];
        snprintf(contribs, sizeof contribs,
                 "# va\tsize\tmod\tdata_crc_hex\treloc_crc_hex\n0x00401000\t12\t0\t0x%08X\t0x%08X\n", dcrc, rcrc);
        REQUIRE(write_table(dir, "contribs.tsv", contribs));
        REQUIRE(write_table(dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));

        /* Case A: exact line table */
        REQUIRE(write_table(dir, "lines.tsv",
                            "# func_va\toffset\tline\tis_statement\tfile\tmod\tva\n"
                            "0x00401000\t0\t10\t1\tc:/f.cpp\t0\t0x00401000\n"
                            "0x00401000\t4\t11\t1\tc:/f.cpp\t0\t0x00401004\n"
                            "0x00401000\t11\t12\t1\tc:/f.cpp\t0\t0x0040100B\n"));
        Ctx c;
        memset(&c, 0, sizeof c);
        REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
        c.have_tabs = true;
        REQUIRE(pe_parse(&c.pe, img, sizeof img, "img"));
        c.have_pe = true;
        c.dis = dis_open();
        UnitResult r;
        compare_unit(&c, &c.tabs.modules[0], &obj, &r);
        REQUIRE(r.nfuncs == 1);
        CHECK(r.funcs[0].status == ST_MATCH);
        CHECK(r.funcs[0].lines.checked && r.funcs[0].lines.exact);
        CHECK_STR(r.funcs[0].lines.summary, "exact");
        unit_result_free(&r);
        ctx_close(&c);

        /* Case B: structural extra entry (target lacks offset 4) -> still MATCH, lines flag extra */
        REQUIRE(write_table(dir, "lines.tsv",
                            "# func_va\toffset\tline\tis_statement\tfile\tmod\tva\n"
                            "0x00401000\t0\t10\t1\tc:/f.cpp\t0\t0x00401000\n"
                            "0x00401000\t11\t12\t1\tc:/f.cpp\t0\t0x0040100B\n"));
        memset(&c, 0, sizeof c);
        REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
        c.have_tabs = true;
        REQUIRE(pe_parse(&c.pe, img, sizeof img, "img"));
        c.have_pe = true;
        c.dis = dis_open();
        compare_unit(&c, &c.tabs.modules[0], &obj, &r);
        REQUIRE(r.nfuncs == 1);
        CHECK(r.funcs[0].status == ST_MATCH);
        CHECK(r.funcs[0].lines.checked && !r.funcs[0].lines.exact);
        CHECK_U64(r.funcs[0].lines.extra, 1);
        CHECK(r.funcs[0].lines.summary && strstr(r.funcs[0].lines.summary, "1 extra (+0x0004 L11)") != NULL);
        unit_result_free(&r);
        ctx_close(&c);

        sb_free(&ds);
        free(dir);
    }
    return 0;
}

/* ---- relocation-CRC solver ($LN labels, multi-static scopes, joint, guards, unsolvable) ----------------------- */

static void make_crc_obj(const char *comdat, const ModelReloc *rel, u32 n, Coff *obj, CoffSection *sec,
                         CoffSymbol *syms, CoffReloc *relocs) {
    memset(obj, 0, sizeof *obj);
    memset(sec, 0, sizeof *sec);
    memset(syms, 0, (2 + n) * sizeof *syms);
    syms[0].name = ".text";
    syms[0].section = 1;
    syms[0].storage_class = COFF_CLASS_STATIC;
    syms[0].aux_kind = COFF_AUX_SECTION;
    syms[0].section_def.selection = COFF_COMDAT_NODUPLICATES;
    syms[1].name = (char *)comdat;
    syms[1].section = 1;
    syms[1].type = 0x20;
    syms[1].storage_class = COFF_CLASS_EXTERNAL;
    for (u32 i = 0; i < n; i++) {
        syms[2 + i].name = (char *)rel[i].name;
        syms[2 + i].storage_class = rel[i].name[0] == '$' ? COFF_CLASS_STATIC : COFF_CLASS_EXTERNAL;
        relocs[i] = (CoffReloc){rel[i].offset, 2 + i, rel[i].type};
    }
    sec->name = ".text";
    sec->characteristics = 0x60501020;
    sec->nrelocs = (u16)n;
    sec->relocs = relocs;
    obj->sections = sec;
    obj->nsections = 1;
    obj->symbols = syms;
    obj->nsymbols = 2 + n;
}

static void test_crc_solver(void) {
    /* 1. Uniform $LN base shift (+3) */
    {
        static const ModelReloc ours[] = {
            {0x05, COFF_REL_I386_REL32, "?Helper@@YAXXZ"},
            {0x20, COFF_REL_I386_DIR32, "$LN14"},
            {0x30, COFF_REL_I386_DIR32, "$LN13"},
            {0x40, COFF_REL_I386_DIR32, "$LN12"},
        };
        static const char *const base[] = {"?Helper@@YAXXZ", "$LN14", "$LN13", "$LN12"};
        static const char *const tgt[] = {"?Helper@@YAXXZ", "$LN17", "$LN16", "$LN15"};
        static const u32 unpub[] = {1, 2, 3};
        Coff obj;
        CoffSection sec;
        CoffSymbol syms[8];
        CoffReloc relocs[8];
        make_crc_obj("?Fn@@YAXXZ", ours, COUNTOF(ours), &obj, &sec, syms, relocs);
        u32 want = contrib_reloc_crc(&obj, 1, tgt);
        CrcSolveResult sr;
        CHECK(crc_solve_relocs(&obj, 1, base, NULL, NULL, unpub, COUNTOF(unpub), want, &sr));
        CHECK(sr.solved && sr.ln_uniform && sr.ln_base_delta == 3);
        CHECK_U64(sr.nlns, 3);
        CHECK_U64(sr.lns[0].solved_num, 15);
        CHECK_U64(sr.lns[2].solved_num, 17);
        crc_solve_free(&sr);

        /* Unsolvable CRC -> no solution in window */
        CHECK(!crc_solve_relocs(&obj, 1, base, NULL, NULL, unpub, COUNTOF(unpub), want ^ 0x12345678u, &sr));
        CHECK(!sr.solved && sr.had_vars);
        crc_solve_free(&sr);
    }

    /* 2. Split $LN shift (lo unchanged, hi +2 at $LN20) */
    {
        static const ModelReloc ours[] = {
            {0x10, COFF_REL_I386_DIR32, "$LN5"},
            {0x14, COFF_REL_I386_DIR32, "$LN10"},
            {0x40, COFF_REL_I386_DIR32, "$LN20"},
            {0x4C, COFF_REL_I386_DIR32, "$LN21"},
        };
        static const char *const base[] = {"$LN5", "$LN10", "$LN20", "$LN21"};
        static const char *const tgt[] = {"$LN5", "$LN10", "$LN22", "$LN23"};
        static const u32 unpub[] = {0, 1, 2, 3};
        Coff obj;
        CoffSection sec;
        CoffSymbol syms[8];
        CoffReloc relocs[8];
        make_crc_obj("?Sw@@YAXH@Z", ours, COUNTOF(ours), &obj, &sec, syms, relocs);
        u32 want = contrib_reloc_crc(&obj, 1, tgt);
        CrcSolveResult sr;
        CHECK(crc_solve_relocs(&obj, 1, base, NULL, NULL, unpub, COUNTOF(unpub), want, &sr));
        CHECK(sr.solved && sr.ln_split && sr.ln_split_num == 20 && sr.ln_lo_delta == 0 && sr.ln_hi_delta == 2);
        crc_solve_free(&sr);
    }

    /* 3. Four ucIgnore statics with per-gap steps (+4, +1, +1, +1 -> 8->12, 22->27, 32->38, 49->56) */
    {
        static const ModelReloc ours[] = {
            {0x10, COFF_REL_I386_DIR32, "?ucIgnore@?7??Proc@@YAXXZ@4EA"},
            {0x20, COFF_REL_I386_DIR32, "?ucIgnore@?BG@??Proc@@YAXXZ@4EA"},
            {0x30, COFF_REL_I386_DIR32, "?ucIgnore@?CA@??Proc@@YAXXZ@4EA"},
            {0x40, COFF_REL_I386_DIR32, "?ucIgnore@?DB@??Proc@@YAXXZ@4EA"},
        };
        static const char *const base[] = {
            "?ucIgnore@?7??Proc@@YAXXZ@4EA",
            "?ucIgnore@?BG@??Proc@@YAXXZ@4EA",
            "?ucIgnore@?CA@??Proc@@YAXXZ@4EA",
            "?ucIgnore@?DB@??Proc@@YAXXZ@4EA",
        };
        static const char *const tgt[] = {
            "?ucIgnore@?M@??Proc@@YAXXZ@4EA",
            "?ucIgnore@?BL@??Proc@@YAXXZ@4EA",
            "?ucIgnore@?CG@??Proc@@YAXXZ@4EA",
            "?ucIgnore@?DI@??Proc@@YAXXZ@4EA",
        };
        static const u32 unpub[] = {0, 1, 2, 3};
        Coff obj;
        CoffSection sec;
        CoffSymbol syms[8];
        CoffReloc relocs[8];
        make_crc_obj("?Proc@@YAXXZ", ours, COUNTOF(ours), &obj, &sec, syms, relocs);
        u32 want = contrib_reloc_crc(&obj, 1, tgt);
        CrcSolveResult sr;
        CHECK(crc_solve_relocs(&obj, 1, base, NULL, NULL, unpub, COUNTOF(unpub), want, &sr));
        CHECK(sr.solved && sr.nlocals == 4);
        CHECK_U64(sr.locals[0].solved_scope, 12);
        CHECK_U64(sr.locals[1].solved_scope, 27);
        CHECK_U64(sr.locals[2].solved_scope, 38);
        CHECK_U64(sr.locals[3].solved_scope, 56);
        crc_solve_free(&sr);
    }

    /* 4. Joint local static + split $LN shift */
    {
        static const ModelReloc ours[] = {
            {0x10, COFF_REL_I386_DIR32, "?ucIgnore@?GO@??Cam@@YAXXZ@4EA"},
            {0x20, COFF_REL_I386_DIR32, "$LN15"},
            {0x30, COFF_REL_I386_DIR32, "$LN26"},
            {0x40, COFF_REL_I386_DIR32, "$LN52"},
        };
        static const char *const base[] = {"?ucIgnore@?GO@??Cam@@YAXXZ@4EA", "$LN15", "$LN26", "$LN52"};
        static const char *const tgt[] = {"?ucIgnore@?GK@??Cam@@YAXXZ@4EA", "$LN14", "$LN24", "$LN50"};
        static const u32 unpub[] = {0, 1, 2, 3};
        Coff obj;
        CoffSection sec;
        CoffSymbol syms[8];
        CoffReloc relocs[8];
        make_crc_obj("?Cam@@YAXXZ", ours, COUNTOF(ours), &obj, &sec, syms, relocs);
        u32 want = contrib_reloc_crc(&obj, 1, tgt);
        CrcSolveResult sr;
        CHECK(crc_solve_relocs(&obj, 1, base, NULL, NULL, unpub, COUNTOF(unpub), want, &sr));
        CHECK(sr.solved && sr.nlocals == 1 && sr.nlns == 3);
        CHECK_U64(sr.locals[0].solved_scope, 106);
        CHECK(sr.ln_split && sr.ln_split_num == 26 && sr.ln_lo_delta == -1 && sr.ln_hi_delta == -2);
        crc_solve_free(&sr);
    }

    /* 5. Static guard $S1 -> $S4 + scope shift 5 -> 7 */
    {
        static const ModelReloc ours[] = {
            {0x10, COFF_REL_I386_DIR32, "?$S1@?4??Init@@YAXXZ@4IA"},
        };
        static const char *const base[] = {"?$S1@?4??Init@@YAXXZ@4IA"};
        static const char *const tgt[] = {"?$S4@?6??Init@@YAXXZ@4IA"};
        static const char *const tglobs[] = {"$S4"};
        static const u32 unpub[] = {0};
        Coff obj;
        CoffSection sec;
        CoffSymbol syms[4];
        CoffReloc relocs[4];
        make_crc_obj("?Init@@YAXXZ", ours, COUNTOF(ours), &obj, &sec, syms, relocs);
        u32 want = contrib_reloc_crc(&obj, 1, tgt);
        CrcSolveResult sr;
        CHECK(crc_solve_relocs(&obj, 1, base, NULL, tglobs, unpub, COUNTOF(unpub), want, &sr));
        CHECK(sr.solved && sr.nlocals == 1);
        CHECK_U64(sr.locals[0].solved_guard_num, 4);
        CHECK_U64(sr.locals[0].solved_scope, 7);
        crc_solve_free(&sr);
    }
}

/* ---- consecutive // vtable: annotations on one multiple-inheritance class ------------------------------------- */

static int test_multi_vtable_annotations(const char *base_dir) {
    char *dir = path_join(base_dir, "multi_vt");
    REQUIRE(fs_mkdirs(dir));
    REQUIRE(write_table(dir, "modules.tsv", "# mod\tobject\tsource\tcwd\tcmd\n0\tu.obj\tC:/u.cpp\tC:/\t-Od\n"));
    REQUIRE(write_table(dir, "functions.tsv", "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\n"));
    REQUIRE(write_table(dir, "publics.tsv",
                        "# va\tname\n"
                        "0x0194DEDC\t??_7Asura_ServerNode_Spline@@6BAsura_Oriented_Spline@@@\n"
                        "0x0194DF08\t??_7Asura_ServerNode_Spline@@6BAsura_ServerEntity_Node@@@\n"
                        "0x0194E000\t??_7Other_Class@@6B@\n"));
    REQUIRE(write_table(dir, "globals.tsv", "# va\tkind\tname\tmod\n"));
    REQUIRE(write_table(dir, "contribs.tsv", "# va\tsize\tmod\tdata_crc_hex\treloc_crc_hex\n"));
    REQUIRE(write_table(dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));

    Ctx c;
    memset(&c, 0, sizeof c);
    c.root = dir;
    REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
    c.have_tabs = true;

    char *hdr = path_join(dir, "spline.h");
    static const char good_src[] =
        "// vtable: 0x0194DF08\n"
        "// for Asura_ServerEntity_Node\n"
        "// vtable: 0x0194DEDC\n"
        "// pdbx: 0x7F53, 168 bytes\n"
        "class Asura_ServerNode_Spline : public Asura_ServerEntity_Node, public Asura_Oriented_Spline {\n"
        "public:\n"
        "    virtual ~Asura_ServerNode_Spline();\n"
        "};\n";
    REQUIRE(fs_write_atomic(hdr, good_src, sizeof good_src - 1));

    AnnotList annots = {0};
    StrList errors = {0};
    REQUIRE(annot_scan(hdr, &annots, &errors));
    CHECK_U64(errors.len, 0);
    REQUIRE(annots.len == 2);
    CHECK(annots.data[0].kind == ANNOT_VTABLE && annots.data[0].va == 0x0194DF08);
    CHECK_STR(annots.data[0].def_name, "Asura_ServerNode_Spline");
    CHECK(annots.data[1].kind == ANNOT_VTABLE && annots.data[1].va == 0x0194DEDC);
    CHECK_STR(annots.data[1].def_name, "Asura_ServerNode_Spline");

    DataResult dr[2];
    memset(dr, 0, sizeof dr);
    dr[0] = (DataResult){.kind = DATA_VTABLE, .has_target = true, .va = 0x0194DF08, .status = ST_MATCH};
    dr[1] = (DataResult){.kind = DATA_VTABLE, .has_target = true, .va = 0x0194DEDC, .status = ST_MATCH};
    UnitResult r = {0};
    r.data = dr;
    r.ndata = 2;
    Unit u = {0};
    u.path = path_join(dir, "u.cpp");
    u.mod = &c.tabs.modules[0];

    u32 failed = annot_check(&c, &u, &annots, &r, &errors);
    CHECK_U64(failed, 0);
    CHECK_U64(errors.len, 0);
    CHECK(dr[0].claimed && dr[1].claimed);
    annot_list_free(&annots);
    strlist_free(&errors);

    /* One vtable belonging to a different class must error while the matching one still claims cleanly. */
    char *bad_hdr = path_join(dir, "spline_bad.h");
    static const char bad_src[] =
        "// vtable: 0x0194DF08\n"
        "// vtable: 0x0194E000\n"
        "class Asura_ServerNode_Spline { int x; };\n"
        "// vtable: 0x0194DEDC\n"
        "// vtable: 0x0194DF08\n"
        "int NotAClass();\n";
    REQUIRE(fs_write_atomic(bad_hdr, bad_src, sizeof bad_src - 1));
    REQUIRE(annot_scan(bad_hdr, &annots, &errors));
    /* Two errors from scan: the trailing pair has no class definition. */
    CHECK_U64(errors.len, 2);
    strlist_free(&errors);
    dr[0].claimed = dr[1].claimed = false;
    annot_check(&c, &u, &annots, &r, &errors);
    /* 0x0194E000 is Other_Class (mismatch), and 0x0194DF08 is annotated twice. */
    CHECK(errors.len >= 2);
    CHECK(dr[0].claimed);
    annot_list_free(&annots);
    strlist_free(&errors);

    free(u.path);
    free(hdr);
    free(bad_hdr);
    pdbtab_free(&c.tabs);
    free(dir);
    return 0;
}

/* ---- --claim: the definition's line, the annotation's slot, the line-neutral edit ------------------------------- */

static int test_claim_slots(void) {
    static const char src[] =
        "struct Foo {\r\n"                                   /* 1 */
        "public:\r\n"                                        /* 2 */
        "    int GetA() const { return m_a; }\r\n"           /* 3: no blank above (an access specifier) */
        "\r\n"                                               /* 4 */
        "    // Foo::GetB\r\n"                               /* 5 */
        "    int GetB() const { return m_b; }\r\n"           /* 6: slot 4, above the comment */
        "    int m_a, m_b;\r\n"                              /* 7 */
        "};\r\n"                                             /* 8 */
        "\r\n"                                               /* 9 */
        "template <class T>\r\n"                             /* 10 */
        "static inline int Twice(const T &x,\r\n"            /* 11 */
        "                        int n)\r\n"                 /* 12 */
        "{\r\n"                                              /* 13: first line entry; slot 9 */
        "    return x * n;\r\n"                              /* 14 */
        "}\r\n"                                              /* 15 */
        "\r\n"                                               /* 16 */
        "Foo::Foo()\r\n"                                     /* 17 */
        "    : m_a(0),\r\n"                                  /* 18 */
        "      m_b(0)\r\n"                                   /* 19 */
        "\r\n"                                               /* 20 */
        "{\r\n"                                              /* 21: first line entry after a blank; slot 16 */
        "}\r\n"                                              /* 22 */
        "void Bar() {}\r\n"                                  /* 23: `}` above */
        "\r\n"                                               /* 24 */
        "// stop: bounded\r\n"                               /* 25 */
        "void Baz() {}\r\n"                                  /* 26: an orphan stop above */
        "\r\n"                                               /* 27 */
        "// match: 0x00401000\r\n"                           /* 28 */
        "void Qux() {}\r\n";                                 /* 29: annotated (another address) */
    StrList lines = str_split_lines(src, sizeof src - 1);
    u32 def = 0, slot = 0;
    char *why = NULL;
    CHECK(!claim_find_slot(&lines, 3, &def, &slot, &why) && def == 3 && why && strstr(why, "line 2 is not blank"));
    free(why);
    CHECK(claim_find_slot(&lines, 6, &def, &slot, &why) && def == 6 && slot == 4);
    CHECK(claim_find_slot(&lines, 13, &def, &slot, &why) && def == 10 && slot == 9);
    CHECK(claim_find_slot(&lines, 21, &def, &slot, &why) && def == 17 && slot == 16);
    CHECK(!claim_find_slot(&lines, 23, &def, &slot, &why) && why && strstr(why, "line 22 is not blank"));
    free(why);
    CHECK(!claim_find_slot(&lines, 26, &def, &slot, &why) && why && strstr(why, "stop"));
    free(why);
    CHECK(!claim_find_slot(&lines, 29, &def, &slot, &why) && why && strstr(why, "match: 0x00401000"));
    free(why);
    CHECK(!claim_find_slot(&lines, 99, &def, &slot, &why));
    free(why);
    strlist_free(&lines);

    /* the edit: slots 4, 9 and 16 take their annotations; a wrong name and a slot that is not blank do not */
    ClaimEdit edits[5];
    memset(edits, 0, sizeof edits);
    edits[0] = (ClaimEdit){.va = 0x00401010, .slot = 4, .def_line = 6, .pdb_name = "Foo::GetB", .indent = "    "};
    edits[1] = (ClaimEdit){.va = 0x00401020, .slot = 9, .def_line = 10, .pdb_name = "Twice<int>",
                           .has_nparams = true, .nparams = 2};
    edits[2] = (ClaimEdit){.va = 0x00401030, .slot = 16, .def_line = 17, .pdb_name = "Foo::Foo"};
    edits[3] = (ClaimEdit){.va = 0x00401040, .slot = 24, .def_line = 26, .pdb_name = "Foo::NotBaz"};
    edits[4] = (ClaimEdit){.va = 0x00401050, .slot = 23, .def_line = 23, .pdb_name = "Bar"};
    size_t out_len = 0;
    char *out = claim_apply_text("t.h", src, sizeof src - 1, edits, 5, &out_len);
    CHECK(edits[0].applied && edits[1].applied && edits[2].applied);
    CHECK(!edits[3].applied && edits[3].why);
    CHECK(!edits[4].applied && edits[4].why && strstr(edits[4].why, "not blank"));
    StrList after = str_split_lines(out, out_len);
    CHECK_U64(after.len, 29);
    if (after.len == 29) {
        CHECK_STR(after.data[3], "    // match: 0x00401010");
        CHECK_STR(after.data[8], "// match: 0x00401020");
        CHECK_STR(after.data[15], "// match: 0x00401030");
        CHECK_STR(after.data[23], "");
    }
    /* every byte but the three slot lines is unchanged (CRLF kept) */
    CHECK_U64(out_len, sizeof src - 1 + strlen("    // match: 0x00401010") - 0 + 2 * strlen("// match: 0x00401020"));
    CHECK(strstr(out, "// match: 0x00401010\r\n    // Foo::GetB\r\n") != NULL);
    strlist_free(&after);
    free(out);
    for (size_t i = 0; i < 5; i++) free(edits[i].why);
    return 0;
}

/* ---- --claim --make-room: room above a definition, a blank line below taken out ------------------------------- */

static u32 room_pdb_50(void *arg, u32 va, const char **name) {
    (void)arg;
    *name = "Ma";
    return va == 0x00402000 ? 50 : 0;
}

static u32 room_pdb_34(void *arg, u32 va, const char **name) {
    (void)arg;
    *name = "Ma";
    return va == 0x00402000 ? 34 : 0;
}

static int test_claim_room(void) {
    /* the line sensitivity of a line's code */
    StrMap types = {0};
    smap_set(&types, "PARENT", 1);
    char *s = NULL;
    CHECK_STR(s = claim_line_sensitive("    x = new Foo;", NULL), "`new`");
    free(s);
    CHECK_STR(s = claim_line_sensitive("ASURA_ASSERT (a, b);", NULL), "`ASURA_ASSERT(`");
    free(s);
    CHECK_STR(s = claim_line_sensitive("Log(__FILE__, __LINE__);", NULL), "`__FILE__`");
    free(s);
    CHECK_STR(s = claim_line_sensitive("Foo() : PARENT(1) {}", NULL), "`PARENT(`");
    free(s);
    CHECK(claim_line_sensitive("Foo() : PARENT(1) {}", &types) == NULL);
    CHECK(claim_line_sensitive("int renew = NULL; float f = 1.0E5f; T(x);", NULL) == NULL);
    smap_free(&types);

    static const char src[] =
        "#pragma once\r\n"                                    /* 1 */
        "class Foo {\r\n"                                     /* 2 */
        "public:\r\n"                                         /* 3 */
        "    typedef Bar PARENT;\r\n"                         /* 4 */
        "    int A() const { return m_a; }\r\n"               /* 5: e0, NOROOM: below 19 moves 18; nothing above */
        "    int B() const { return m_b; }\r\n"               /* 6: e1, takes 14 below (10 is in C's body) */
        "    void C()\r\n"                                    /* 7 */
        "    {\r\n"                                           /* 8 */
        "        int x = 0;\r\n"                              /* 9 */
        "\r\n"                                                /* 10 */
        "        m_a = x;\r\n"                                /* 11 */
        "    }\r\n"                                           /* 12 */
        "    Foo() : PARENT(1) {}\r\n"                        /* 13: a typedef, not a macro */
        "\r\n"                                                /* 14 */
        "    int D() const { return m_d; }\r\n"               /* 15 */
        "};\r\n"                                              /* 16 */
        "int Ga() { return 1; }\r\n"                          /* 17: e2, NOROOM: 18 below, Foo's head above */
        "int Gb() { ASURA_ASSERT(g, \"g\"); return 2; }\r\n"  /* 18 */
        "\r\n"                                                /* 19 */
        "int Ha() { return 0; }\r\n"                          /* 20 */
        "int Hb() { return 1; }\r\n"                          /* 21: e3, on its PDB line: takes 19 above */
        "int Hc() { return 2; }\r\n"                          /* 22: e4, Hb above: takes 35 below */
        "\r\n"                                                /* 23 */
        "int Ka() { return 0; }\r\n"                          /* 24 */
        "int Kb() { return 1; }\r\n"                          /* 25: e5, takes 23 above */
        "#if BAR\r\n"                                         /* 26 */
        "int Kc() { return 3; }\r\n"                          /* 27 */
        "\r\n"                                                /* 28 */
        "#endif\r\n"                                          /* 29 */
        "\r\n"                                                /* 30 */
        "int Lz() { return 9; }\r\n"                          /* 31 */
        "int La() { return 0; }\r\n"                          /* 32: e6, takes 30 above (1 line, not 3 below) */
        "// match: 0x00402000\r\n"                            /* 33 */
        "int Ma() { return 1; }\r\n"                          /* 34 */
        "\r\n"                                                /* 35 */
        "int Na() { return 0; }\r\n"                          /* 36 */
        "int Nb() { return 1; }\r\n";                         /* 37: e7, the end of the file (a tie) */
    RoomEdit e[8];
    memset(e, 0, sizeof e);
    static const struct {
        u32 va, top, pdb_line;
        const char *name, *indent;
    } SPEC[8] = {
        {0x00401000, 5, 40, "Foo::A", "    "}, {0x00401010, 6, 20, "Foo::B", "    "}, {0x00401020, 17, 50, "Ga", ""},
        {0x00401030, 21, 21, "Hb", ""},         {0x00401040, 22, 60, "Hc", ""},         {0x00401050, 25, 70, "Kb", ""},
        {0x00401060, 32, 75, "La", ""},         {0x00401070, 37, 90, "Nb", ""},
    };
    for (size_t k = 0; k < 8; k++) {
        e[k].va = SPEC[k].va;
        e[k].top = e[k].def_line = e[k].first_line = SPEC[k].top;
        e[k].pdb_line = SPEC[k].pdb_line;
        e[k].pdb_name = SPEC[k].name;
        e[k].has_nparams = true;
        e[k].indent = SPEC[k].indent;
    }
    RoomFunc funcs[1] = {{27, 80, "Kc"}};
    size_t out_len = 0;
    char *out = claim_room_text("t.h", src, sizeof src - 1, e, 8, funcs, 1, room_pdb_50, NULL, &out_len);
    /* no blank line left in the class body: the one after it (19) would move the assert on line 18, and nothing is
     * above the class */
    CHECK(!e[0].applied && e[0].why &&
          strstr(e[0].why, "below: line 18 would move and holds `ASURA_ASSERT(` (__LINE__); above: no blank line "
                           "above it in its class body, which opens on line 2, nor before it, up to the start of the "
                           "file"));
    CHECK(e[1].applied && e[1].blank == 14 && !e[1].above && e[1].moved == 8);
    CHECK(!e[2].applied && e[2].why && strstr(e[2].why, "below: line 18 would move and holds `ASURA_ASSERT(`") &&
          strstr(e[2].why, "; above: no blank line above it in its scope after the class head on line 2"));
    /* on its PDB line: below would move it off; above, it stays */
    CHECK(e[3].applied && e[3].blank == 19 && e[3].above && e[3].moved == 1);
    /* above would move Hb off its PDB line: below, past the blank lines taken above by Kb and La */
    CHECK(e[4].applied && e[4].blank == 35 && !e[4].above && e[4].moved == 13);
    CHECK(e[5].applied && e[5].blank == 23 && e[5].above && e[5].moved == 1);
    /* the direction that moves fewer lines: 1 above, 3 below */
    CHECK(e[6].applied && e[6].blank == 30 && e[6].above && e[6].moved == 1);
    /* a tie (1 line each way): below, the end of the file */
    CHECK(e[7].applied && e[7].blank == 0 && !e[7].above && e[7].moved == 1 && e[7].stripped == 0);
    StrList after = str_split_lines(out, out_len);
    static const char *const WANT[38] = {
        "#pragma once", "class Foo {", "public:", "    typedef Bar PARENT;", "    int A() const { return m_a; }",
        "    // match: 0x00401010", "    int B() const { return m_b; }", "    void C()", "    {", "        int x = 0;", "",
        "        m_a = x;", "    }", "    Foo() : PARENT(1) {}", "    int D() const { return m_d; }", "};",
        "int Ga() { return 1; }", "int Gb() { ASURA_ASSERT(g, \"g\"); return 2; }", "int Ha() { return 0; }",
        "// match: 0x00401030", "int Hb() { return 1; }", "// match: 0x00401040", "int Hc() { return 2; }",
        "int Ka() { return 0; }", "// match: 0x00401050", "int Kb() { return 1; }", "#if BAR", "int Kc() { return 3; }",
        "", "#endif", "int Lz() { return 9; }", "// match: 0x00401060", "int La() { return 0; }",
        "// match: 0x00402000", "int Ma() { return 1; }", "int Na() { return 0; }", "// match: 0x00401070",
        "int Nb() { return 1; }",
    };
    CHECK_U64(after.len, 38);
    for (size_t i = 0; i < after.len && i < 38; i++) CHECK_STR(after.data[i], WANT[i]);
    CHECK(strstr(out, "    // match: 0x00401010\r\n    int B()") != NULL); /* the file's line ending */
    strlist_free(&after);
    free(out);
    for (size_t k = 0; k < 8; k++) {
        free(e[k].why);
        e[k].why = NULL;
    }

    /* Ma on its PDB line: La's room above leaves it there; Hc's room would move Ma (below) or Hb (above) off */
    out = claim_room_text("t.h", src, sizeof src - 1, e, 8, funcs, 1, room_pdb_34, NULL, &out_len);
    CHECK(e[6].applied && e[6].blank == 30 && e[6].above);
    CHECK(!e[4].applied && e[4].why &&
          strstr(e[4].why, "below: it would move Ma off its PDB line 34; above: it would move Hb off its PDB line 21"));
    CHECK(e[5].applied && e[5].blank == 23 && e[5].above);
    free(out);
    for (size_t k = 0; k < 8; k++) free(e[k].why);

    /* a class body without a blank line: the blank line just after it, unless an #include, a class head or the end of
     * the enclosing scope comes first, or just before its head; a namespace body is not a class body */
    static const char outside[] =
        "class P {\n"                          /* 1 */
        "public:\n"                            /* 2 */
        "    int Pa() const { return 1; }\n"   /* 3: o0, NOROOM: 5 taken by o1, then Q's head; nothing above */
        "};\n"                                 /* 4 */
        "\n"                                   /* 5 */
        "class Q {\n"                          /* 6 */
        "public:\n"                            /* 7 */
        "    int Qa() const { return 1; }\n"   /* 8: o1, the #include on 10 below: takes 5 above */
        "};\n"                                 /* 9 */
        "#include \"x.h\"\n"                   /* 10 */
        "\n"                                   /* 11 */
        "struct R {\n"                         /* 12 */
        "    int Ra() const { return 1; }\n"   /* 13: o2, the class head on 20 below (17 is in a body): takes 11 */
        "};\n"                                 /* 14 */
        "inline int Rf()\n"                    /* 15 */
        "{\n"                                  /* 16 */
        "\n"                                   /* 17 */
        "    return 0;\n"                      /* 18 */
        "}\n"                                  /* 19 */
        "class S {\n"                          /* 20 */
        "    int Sa() const { return 1; }\n"   /* 21: o3, takes 24, moving Sb (R's head above) */
        "}; inline int Sb() { return 2; }\n"   /* 22 */
        "inline int Sc() { return 3; }\n"      /* 23 */
        "\n"                                   /* 24 */
        "namespace N {\n"                      /* 25 */
        "    int Na() { return 1; }\n"         /* 26: o4, NOROOM: a namespace */
        "}\n"                                  /* 27 */
        "\n"                                   /* 28 */
        "class T { public:\n"                  /* 29 */
        "    int Ta() const { return 1; }\n"   /* 30: o5, Tb on its PDB line 32 below: takes 28 above */
        "};\n"                                 /* 31 */
        "inline int Tb() { return 2; }\n"      /* 32 */
        "\n";                                  /* 33 */
    RoomEdit o[6];
    memset(o, 0, sizeof o);
    static const u32 TOPS[6] = {3, 8, 13, 21, 26, 30};
    static const char *const NAMES[6] = {"P::Pa", "Q::Qa", "R::Ra", "S::Sa", "N::Na", "T::Ta"};
    for (size_t k = 0; k < 6; k++) {
        o[k].va = 0x00501000 + (u32)k * 0x10;
        o[k].top = o[k].def_line = o[k].first_line = TOPS[k];
        o[k].pdb_line = 100;
        o[k].pdb_name = NAMES[k];
        o[k].has_nparams = true;
        o[k].indent = "    ";
    }
    RoomFunc ofuncs[2] = {{23, 40, "Sc"}, {32, 32, "Tb"}};
    out = claim_room_text("o.h", outside, sizeof outside - 1, o, 6, ofuncs, 2, NULL, NULL, &out_len);
    CHECK(!o[0].applied && o[0].why &&
          strstr(o[0].why, "below: no blank line below it in its class body, which closes on line 4, nor after it "
                           "before the class head on line 6; above: no blank line above it in its class body, which "
                           "opens on line 1, nor before it, up to the start of the file"));
    CHECK(o[1].applied && o[1].blank == 5 && o[1].above && o[1].moved == 2);
    CHECK(o[2].applied && o[2].blank == 11 && o[2].above && o[2].moved == 1);
    CHECK(o[3].applied && o[3].blank == 24 && !o[3].above && o[3].moved == 3);
    CHECK(!o[4].applied && o[4].why &&
          strstr(o[4].why, "below: no blank line below it in its scope, which closes on line 27; above: no blank line "
                           "above it in its scope, which opens on line 25"));
    CHECK(o[5].applied && o[5].blank == 28 && o[5].above && o[5].moved == 1);
    after = str_split_lines(out, out_len);
    static const char *const OWANT[33] = {
        "class P {", "public:", "    int Pa() const { return 1; }", "};", "class Q {", "public:",
        "    // match: 0x00501010", "    int Qa() const { return 1; }", "};", "#include \"x.h\"", "struct R {",
        "    // match: 0x00501020", "    int Ra() const { return 1; }", "};", "inline int Rf()", "{", "",
        "    return 0;", "}", "class S {", "    // match: 0x00501030", "    int Sa() const { return 1; }",
        "}; inline int Sb() { return 2; }", "inline int Sc() { return 3; }", "namespace N {",
        "    int Na() { return 1; }", "}", "class T { public:", "    // match: 0x00501050",
        "    int Ta() const { return 1; }", "};", "inline int Tb() { return 2; }", "",
    };
    CHECK_U64(after.len, 33);
    for (size_t i = 0; i < after.len && i < 33; i++) CHECK_STR(after.data[i], OWANT[i]);
    strlist_free(&after);
    free(out);
    for (size_t k = 0; k < 6; k++) free(o[k].why);

    /* an #include stops the search both ways */
    static const char incl[] = "class Q {\n"                         /* 1 */
                               "    int Qa() const { return 1; }\n"  /* 2 */
                               "};\n"                                /* 3 */
                               "#include \"x.h\"\n"                  /* 4 */
                               "\n"                                  /* 5 */
                               "#include \"y.h\"\n"                  /* 6 */
                               "int F() { return 0; }\n"             /* 7 */
                               "int G() { return 1; }\n";            /* 8 */
    RoomEdit q[2];
    memset(q, 0, sizeof q);
    q[0] = (RoomEdit){.va = 0x00502000, .top = 2, .def_line = 2, .first_line = 2, .pdb_line = 100,
                      .pdb_name = "Q::Qa", .indent = "    "};
    q[1] = (RoomEdit){.va = 0x00502010, .top = 8, .def_line = 8, .first_line = 8, .pdb_line = 8,
                      .pdb_name = "G", .indent = ""};
    out = claim_room_text("q.h", incl, sizeof incl - 1, q, 2, NULL, 0, NULL, NULL, &out_len);
    CHECK(!q[0].applied && q[0].why &&
          strstr(q[0].why, "below: no blank line below it in its class body, which closes on line 3, nor after it "
                           "before line 4 (`#include \"x.h\"`); above: no blank line above it in its class body, which "
                           "opens on line 1, nor before it, up to the start of the file"));
    CHECK(!q[1].applied && q[1].why &&
          strstr(q[1].why, "below: it is on its PDB line 8; above: no blank line above it in its scope after line 6 "
                           "(`#include \"y.h\"`)"));
    CHECK(out_len == sizeof incl - 1 && memcmp(out, incl, out_len) == 0);
    free(out);
    for (size_t k = 0; k < 2; k++) free(q[k].why);

    /* a class head with members on its line is not part of the definition below it */
    static const char head[] = "\nclass X { public:\n    X() {}\n};\n";
    StrList lines = str_split_lines(head, sizeof head - 1);
    u32 def = 0, slot = 0;
    char *why = NULL;
    CHECK(!claim_find_slot(&lines, 3, &def, &slot, &why) && def == 3 && why && strstr(why, "line 2 is not blank"));
    free(why);
    strlist_free(&lines);
    return 0;
}

/* --make-room, the room above a definition: the definition stays, the lines between move up by one */
static u32 room_above_fb_line;

static u32 room_pdb_fb(void *arg, u32 va, const char **name) {
    (void)arg;
    *name = "Fb";
    return va == 0x00600100 ? room_above_fb_line : 0;
}

static int test_claim_room_above(void) {
    {
        /* a trailing `// match:` on a longer definition's line, which the scan does not read, is taken off */
        static const char src[] = "int Na() { return 0; }\n"
                                  "int Nb() // match: 0x00401070\n"
                                  "{ return 1; }\n";
        RoomEdit e = {0};
        e.va = 0x00401070, e.top = 2, e.def_line = 2, e.first_line = 3, e.pdb_line = 90, e.pdb_name = "Nb";
        size_t n = 0;
        char *out = claim_room_text("t.h", src, sizeof src - 1, &e, 1, NULL, 0, room_pdb_50, NULL, &n);
        CHECK(e.applied && e.stripped == 2);
        CHECK_STR(out, "int Na() { return 0; }\n// match: 0x00401070\nint Nb()\n{ return 1; }\n");
        free(out);
        free(e.why);
    }
    static const char up[] =
        "#pragma once\n"                                        /* 1 */
        "#include \"a.h\"\n"                                    /* 2 */
        "class U {\n"                                           /* 3 */
        "public:\n"                                             /* 4 */
        "    int Ua() const { return 1; }\n"                    /* 5: u0, NOROOM: V's head below, the #include above */
        "};\n"                                                  /* 6 */
        "\n"                                                    /* 7 */
        "// V's comment\n"                                      /* 8 */
        "template <class T>\n"                                  /* 9 */
        "class V : public U {\n"                                /* 10 */
        "public:\n"                                             /* 11 */
        "    int Va() const { return 1; }\n"                    /* 12: u1, takes 7, before V's head (8..11 move) */
        "};\n"                                                  /* 13 */
        "#include \"b.h\"\n"                                    /* 14 */
        "\n"                                                    /* 15 */
        "int Fa() { return 0; }\n"                              /* 16 */
        "// match: 0x00600100\n"                                /* 17 */
        "\n"                                                    /* 18: among the annotation's lines */
        "int Fb() { return 1; }\n"                              /* 19 */
        "int Fc() { return 2; }\n"                              /* 20: u2, takes 15 (16..19 move) */
        "int Fd() { ASURA_ASSERT(1); return 3; }\n"             /* 21 */
        "\n"                                                    /* 22 */
        "int Ga() { return 0; }\n"                              /* 23 */
        "int Gb() { return 1; }\n"                              /* 24: on its PDB line */
        "int Gc() { return 2; }\n"                              /* 25: u3, NOROOM: Gd below, Gb above */
        "int Gd() { return NEW_ITEM(1); }\n"                    /* 26 */
        "\n"                                                    /* 27 */
        "int Ha() { return 0; }\n"                              /* 28: above its PDB line 40 */
        "int Hb() { return 1; }\n"                              /* 29: u4, NOROOM: Hc below, Ha above */
        "int Hc() { int *p = new int(2); return *p; }\n"        /* 30 */
        "\n"                                                    /* 31 */
        "#if FOO\n"                                             /* 32 */
        "int Ma() { return 0; }\n"                              /* 33 */
        "int Mb() { return 1; }\n"                              /* 34: u5, NOROOM: its #if branch both ways */
        "#endif\n"                                              /* 35 */
        "\n"                                                    /* 36 */
        "Foo::Foo()\n"                                          /* 37 */
        "    : m_a(0)\n"                                        /* 38 */
        "\n"                                                    /* 39: inside Foo::Foo's head */
        "{\n"                                                   /* 40 */
        "}\n"                                                   /* 41 */
        "int Nb() { return 1; }\n"                              /* 42: u6, takes 36 (37..41 move) */
        "int Nc() { ASURA_ASSERT(2); return 0; }\n"             /* 43 */
        "class X {\n"                                           /* 44 */
        "public:\n"                                             /* 45 */
        "    int Xa();\n"                                       /* 46 */
        "\n"                                                    /* 47 */
        "    int Xb() const { return 1; }\n"                    /* 48 */
        "    int Xc() const { return 2; }\n"                    /* 49: u7, takes 47 in its class body */
        "};\n"                                                  /* 50 */
        "class Y {\n"                                           /* 51 */
        "};\n";                                                 /* 52 */
    static const u32 TOPS[8] = {5, 12, 20, 25, 29, 34, 42, 49};
    static const char *const NAMES[8] = {"U::Ua", "V::Va", "Fc", "Gc", "Hb", "Mb", "Nb", "X::Xc"};
    RoomEdit u[8];
    memset(u, 0, sizeof u);
    for (size_t k = 0; k < 8; k++) {
        u[k].va = 0x00700000 + (u32)k * 0x10;
        u[k].top = u[k].def_line = u[k].first_line = TOPS[k];
        u[k].pdb_line = 100;
        u[k].pdb_name = NAMES[k];
        u[k].has_nparams = true;
        u[k].indent = TOPS[k] == 5 || TOPS[k] == 12 || TOPS[k] == 49 ? "    " : "";
    }
    RoomFunc funcs[2] = {{24, 24, "Gb"}, {28, 40, "Ha"}};
    room_above_fb_line = 10; /* Fb below its PDB line: it may move up */
    size_t out_len = 0;
    char *out = claim_room_text("u.h", up, sizeof up - 1, u, 8, funcs, 2, room_pdb_fb, NULL, &out_len);
    CHECK(!u[0].applied && u[0].why &&
          strstr(u[0].why, "below: no blank line below it in its class body, which closes on line 6, nor after it "
                           "before the class head on line 9; above: no blank line above it in its class body, which "
                           "opens on line 3, nor before it after line 2 (`#include \"a.h\"`)"));
    CHECK(u[1].applied && u[1].blank == 7 && u[1].above && u[1].moved == 4);
    CHECK(u[2].applied && u[2].blank == 15 && u[2].above && u[2].moved == 4 && u[2].stripped == 0);
    CHECK(!u[3].applied && u[3].why &&
          strstr(u[3].why, "below: line 26 would move and holds `NEW_ITEM(` (__LINE__); above: it would move Gb off "
                           "its PDB line 24"));
    CHECK(!u[4].applied && u[4].why &&
          strstr(u[4].why, "below: line 30 would move and holds `new` (__LINE__); above: it would move Ha further "
                           "above its PDB line 40"));
    CHECK(!u[5].applied && u[5].why &&
          strstr(u[5].why, "below: no blank line below it in its preprocessor branch, which ends on line 35 "
                           "(`#endif`); above: no blank line above it in its preprocessor branch, which starts on "
                           "line 32 (`#if FOO`)"));
    CHECK(u[6].applied && u[6].blank == 36 && u[6].above && u[6].moved == 5);
    CHECK(u[7].applied && u[7].blank == 47 && u[7].above && u[7].moved == 1);
    StrList after = str_split_lines(out, out_len);
    static const char *const WANT[52] = {
        "#pragma once", "#include \"a.h\"", "class U {", "public:", "    int Ua() const { return 1; }", "};",
        "// V's comment", "template <class T>", "class V : public U {", "public:", "    // match: 0x00700010",
        "    int Va() const { return 1; }", "};", "#include \"b.h\"", "int Fa() { return 0; }",
        "// match: 0x00600100", "", "int Fb() { return 1; }", "// match: 0x00700020", "int Fc() { return 2; }",
        "int Fd() { ASURA_ASSERT(1); return 3; }", "", "int Ga() { return 0; }", "int Gb() { return 1; }",
        "int Gc() { return 2; }", "int Gd() { return NEW_ITEM(1); }", "", "int Ha() { return 0; }",
        "int Hb() { return 1; }", "int Hc() { int *p = new int(2); return *p; }", "", "#if FOO",
        "int Ma() { return 0; }", "int Mb() { return 1; }", "#endif", "Foo::Foo()", "    : m_a(0)", "", "{", "}",
        "// match: 0x00700060", "int Nb() { return 1; }", "int Nc() { ASURA_ASSERT(2); return 0; }", "class X {",
        "public:", "    int Xa();", "    int Xb() const { return 1; }", "    // match: 0x00700070",
        "    int Xc() const { return 2; }", "};", "class Y {", "};",
    };
    CHECK_U64(after.len, 52);
    for (size_t i = 0; i < after.len && i < 52; i++) CHECK_STR(after.data[i], WANT[i]);
    strlist_free(&after);
    free(out);
    for (size_t k = 0; k < 8; k++) {
        free(u[k].why);
        u[k].why = NULL;
    }

    /* Fb on its PDB line: Fc's room above would move it off */
    room_above_fb_line = 19;
    out = claim_room_text("u.h", up, sizeof up - 1, u, 8, funcs, 2, room_pdb_fb, NULL, &out_len);
    CHECK(!u[2].applied && u[2].why &&
          strstr(u[2].why, "below: line 21 would move and holds `ASURA_ASSERT(` (__LINE__); above: it would move Fb "
                           "off its PDB line 19"));
    CHECK(u[2].stripped == 0);
    CHECK(u[1].applied && u[6].applied && u[7].applied);
    free(out);
    for (size_t k = 0; k < 8; k++) free(u[k].why);

    /* trailing `// match:` comments: read, and taken off the definition's lines when its annotation is written */
    CHECK_U64(claim_trailing_va("int f() { return 1; } // match: 0x00401000"), 0x00401000);
    CHECK_U64(claim_trailing_va("}// match: 0x01419DE0"), 0x01419DE0);
    CHECK_U64(claim_trailing_va("    float operator[](unsigned int) const;    // match: 0x0101eb80"), 0x0101EB80);
    CHECK_U64(claim_trailing_va("    // match: 0x00401000"), 0);
    CHECK_U64(claim_trailing_va("const char *s = \"// match: 0x00401000\";"), 0);
    CHECK_U64(claim_trailing_va("int f(); // match: 0x00401000 (old)"), 0);
    CHECK_U64(claim_trailing_va("int f(); // matches 0x00401000"), 0);
    static const char cl[] =
        "\r\n"                                                  /* 1: 0x00401000's slot */
        "int F() { // match: 0x00401000\r\n"                    /* 2 */
        "    return 1; }\r\n"                                   /* 3 */
        "\r\n"                                                  /* 4: 0x00401010's slot */
        "int G() {  // match: 0x00409990\r\n"                   /* 5: another address: kept */
        "    return 2; }\r\n";                                  /* 6 */
    ClaimEdit ce[2];
    memset(ce, 0, sizeof ce);
    ce[0] = (ClaimEdit){.va = 0x00401000, .slot = 1, .def_line = 2, .pdb_name = "F", .first_line = 2};
    ce[1] = (ClaimEdit){.va = 0x00401010, .slot = 4, .def_line = 5, .pdb_name = "G", .first_line = 5};
    out = claim_apply_text("c.cpp", cl, sizeof cl - 1, ce, 2, &out_len);
    CHECK(ce[0].applied && ce[0].stripped == 2 && ce[1].applied && ce[1].stripped == 0);
    static const char cl_want[] = "// match: 0x00401000\r\n"
                                  "int F() {\r\n"
                                  "    return 1; }\r\n"
                                  "// match: 0x00401010\r\n"
                                  "int G() {  // match: 0x00409990\r\n"
                                  "    return 2; }\r\n";
    CHECK(out_len == sizeof cl_want - 1 && memcmp(out, cl_want, out_len) == 0);
    free(out);
    for (size_t k = 0; k < 2; k++) free(ce[k].why);
    return 0;
}

/* ---- the annotation at the end of a one-line definition's line ------------------------------------------------ */

static int test_line_end_annotations(void) {
    static const char src[] =
        "class Foo {\r\n"                                                             /* 1 */
        "    int A() const { return m_a; } // match: 0x00401000\r\n"                 /* 2 */
        "    int B(int x, int y) { return x; }  // vtable +0x04\r\n"                 /* 3 */
        "    int C() { return 3; } // match: 0x00401020 // stop: CRC\r\n"            /* 4 */
        "    int D(); // match: 0x00401030\r\n"                                      /* 5: a declaration: not read */
        "    /* int E() { return 5; } // match: 0x00401040\r\n"                      /* 6: in a comment */
        "    int F() { return 6; } // match: 0x00401050 */\r\n"                      /* 7: in a comment */
        "    // match: 0x00401060\r\n"                                               /* 8 */
        "    int G() { return 7; }\r\n"                                              /* 9 */
        "    int H() { return 8; } // match: 0x00401070 // pending: R4 a pun\r\n"    /* 10 */
        "};\r\n";
    AnnotList l = {0};
    StrList err = {0};
    annot_scan_text("t.h", src, sizeof src - 1, &l, &err);
    CHECK_U64(err.len, 0);
    CHECK_U64(l.len, 4);
    if (l.len == 4) {
        const Annot *a = l.data;
        CHECK(a[0].va == 0x00401000 && a[0].line == 2 && a[0].def_line == 2 && a[0].line_end && !a[0].stop);
        CHECK_STR(a[0].def_name, "A");
        CHECK(a[1].va == 0x00401020 && a[1].stop && !a[1].temp_stop && !a[1].pending && a[1].line_end);
        CHECK(a[2].va == 0x00401060 && a[2].line == 8 && a[2].def_line == 9 && !a[2].line_end);
        CHECK(a[3].va == 0x00401070 && a[3].pending && !a[3].stop);
    }
    annot_list_free(&l);
    strlist_free(&err);

    /* --claim writes one: before the comment that is there; not on a line that has one, nor on a declaration */
    ClaimEdit e[4];
    memset(e, 0, sizeof e);
    e[0] = (ClaimEdit){.va = 0x00401010, .slot = 3, .line_end = true, .def_line = 3, .pdb_name = "Foo::B",
                       .has_nparams = true, .nparams = 2};
    e[1] = (ClaimEdit){.va = 0x00401021, .slot = 4, .line_end = true, .def_line = 4, .pdb_name = "Foo::C"};
    e[2] = (ClaimEdit){.va = 0x00401030, .slot = 5, .line_end = true, .def_line = 5, .pdb_name = "Foo::D"};
    e[3] = (ClaimEdit){.va = 0x00401061, .slot = 9, .line_end = true, .def_line = 9, .pdb_name = "Foo::Other"};
    size_t n = 0;
    char *out = claim_apply_text("t.h", src, sizeof src - 1, e, 4, &n);
    CHECK(e[0].applied && !e[1].applied && !e[2].applied && !e[3].applied && e[1].why && e[2].why && e[3].why);
    CHECK(strstr(out, "    int B(int x, int y) { return x; } // match: 0x00401010  // vtable +0x04\r\n") != NULL);
    CHECK_U64(n, sizeof src - 1 + strlen(" // match: 0x00401010"));
    for (size_t k = 0; k < 4; k++) free(e[k].why);
    free(out);

    /* a temp-layout stop goes to the end of the line and comes off again */
    TempStopEdit t = {0x00401000, 2, 0, 0, TS_STOP, false, NULL};
    char *stopped = temp_stop_apply_text(src, sizeof src - 1, &t, 1);
    CHECK(t.applied);
    char *l2 = nth_line_copy(stopped, 2), *want = xprintf("    int A() const { return m_a; } // match: 0x00401000 %s",
                                                          TEMP_STOP_LINE);
    CHECK_STR(l2, want);
    free(l2), free(want), free(t.method);
    annot_scan_text("t.h", stopped, strlen(stopped), &l, &err);
    CHECK(l.len == 4 && l.data[0].stop && l.data[0].temp_stop && l.data[0].stop_line == 2);
    annot_list_free(&l);
    strlist_free(&err);
    t = (TempStopEdit){0x00401000, 2, 2, 0, TS_LIFT, false, NULL};
    char *lifted = temp_stop_apply_text(stopped, strlen(stopped), &t, 1);
    CHECK(t.applied);
    CHECK_STR(lifted, src);
    free(t.method), free(lifted), free(stopped);
    t = (TempStopEdit){0x00401020, 4, 0, 0, TS_STOP, false, NULL};
    char *held = temp_stop_apply_text(src, sizeof src - 1, &t, 1);
    CHECK(!t.applied);
    free(t.method), free(held);
    return 0;
}

/* ---- the addresses at the end of a UnitTest macro line --------------------------------------------------------- */

/* Scans and checks `src`: the error lines, joined (allocated). */
static char *unittest_errors(Ctx *c, const char *src, UnitResult *r) {
    AnnotList l = {0};
    StrList err = {0};
    Unit u = {0};
    u.path = "t.cpp";
    u.mod = &c->tabs.modules[0];
    annot_scan_text("t.cpp", src, strlen(src), &l, &err);
    annot_check(c, &u, &l, r, &err);
    StrBuf sb = {0};
    for (size_t i = 0; i < err.len; i++) sb_printf(&sb, "%s\n", err.data[i]);
    annot_list_free(&l);
    strlist_free(&err);
    char *out = xstrdup(sb.len ? sb_cstr(&sb) : "");
    sb_free(&sb);
    return out;
}

static int test_unittest_lines(const char *base_dir) {
    char *dir = path_join(base_dir, "unittest");
    REQUIRE(fs_mkdirs(dir));
    REQUIRE(write_table(dir, "modules.tsv", "# mod\tobject\tsource\tcwd\tcmd\n0\tt.obj\tC:/t.cpp\tC:/\t-Od\n"));
    REQUIRE(write_table(dir, "functions.tsv",
                        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\tfile\tline\tnparams\n"
                        "0x00401000\t16\t16\tgproc\tABTest::ABTest\t??0ABTest@@QAE@XZ\t0\tt.obj\tc:\\t.cpp\t2\t0\n"
                        "0x00401100\t16\t16\tgproc\tABTest::PerformTest\t?PerformTest@ABTest@@MAEXXZ\t0\tt.obj\tc:\\t.cpp\t3\t0\n"
                        "0x00401200\t16\t16\tgproc\tACTest::ACTest\t??0ACTest@@QAE@XZ\t0\tt.obj\tc:\\t.cpp\t7\t0\n"
                        "0x00401300\t16\t16\tgproc\tACTest::PerformTest\t?PerformTest@ACTest@@MAEXXZ\t0\tt.obj\tc:\\t.cpp\t8\t0\n"));
    REQUIRE(write_table(dir, "publics.tsv", "# va\tname\n0x00403000\t??_7ABTest@@6B@\n0x00403100\t??_7ACTest@@6B@\n"));
    REQUIRE(write_table(dir, "globals.tsv", "# va\tkind\tname\tmod\n0x00404000\tgdata\tABInstance\t0\n"
                                            "0x00404100\tgdata\tACInstance\t0\n"));
    REQUIRE(write_table(dir, "contribs.tsv", "# va\tsize\tmod\tdata_crc_hex\treloc_crc_hex\n"));
    REQUIRE(write_table(dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));
    Ctx c;
    memset(&c, 0, sizeof c);
    c.root = dir;
    REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
    c.have_tabs = true;

    static const char good[] =
        "// match: 0x00401100\n"
        "ASURA_UNITTEST_TEST(A, B) // vtable: 0x00403000 // data: 0x00404000 // match: 0x00401000\n"
        "{\n"
        "}\n"
        "\n"
        "// match: 0x00401300\n"
        "ASURA_UNITTEST_TEST_DERIVED(Base, A, C) // data: 0x00404100 // match: 0x00401200\n"
        "{\n"
        "}\n";
    FuncResult funcs[2];
    DataResult data[2];
    memset(funcs, 0, sizeof funcs);
    memset(data, 0, sizeof data);
    funcs[0] = (FuncResult){.pdb = pdbtab_func_at(&c.tabs, 0x00401000), .va = 0x00401000, .status = ST_MATCH};
    funcs[1] = (FuncResult){.pdb = pdbtab_func_at(&c.tabs, 0x00401100), .va = 0x00401100, .status = ST_MATCH};
    data[0] = (DataResult){.kind = DATA_VTABLE, .has_target = true, .va = 0x00403000, .status = ST_MATCH};
    data[1] = (DataResult){.kind = DATA_GLOBAL, .has_target = true, .va = 0x00404000, .status = ST_MATCH};
    UnitResult r;
    memset(&r, 0, sizeof r);
    r.funcs = funcs, r.nfuncs = 2, r.data = data, r.ndata = 2;
    char *e = unittest_errors(&c, good, &r);
    CHECK_STR(e, "");
    free(e);
    CHECK(funcs[0].claimed && funcs[1].claimed && data[0].claimed && data[1].claimed);

    /* a stop at the end is the constructor's, and only its */
    e = unittest_errors(&c, "ASURA_UNITTEST_TEST(A, B) // vtable: 0x00403000 // match: 0x00401000 // stop: CRC\n{\n}\n", &r);
    CHECK_STR(e, "");
    free(e);
    CHECK(!funcs[0].claimed && data[0].claimed);

    /* refusals */
    static const struct {
        const char *src, *want;
    } BAD[] = {
        /* addresses that are not in the PDB */
        {"ASURA_UNITTEST_TEST(A, B) // match: 0x00409000\n{\n}\n", "no procedure of the PDB starts at 0x00409000"},
        {"ASURA_UNITTEST_TEST(A, B) // data: 0x00409000\n{\n}\n", "no global of the PDB is at 0x00409000"},
        {"ASURA_UNITTEST_TEST(A, B) // vtable: 0x00409000\n{\n}\n", "no vtable of the PDB is at 0x00409000"},
        /* one address twice: on two lines, on one */
        {"// match: 0x00401000\nASURA_UNITTEST_TEST(A, B) // match: 0x00401000\n{\n}\n",
         "t.cpp:2: 0x00401000 is annotated twice (also t.cpp:1)"},
        {"ASURA_UNITTEST_TEST(A, B) // data: 0x00404000\n{\n}\nASURA_UNITTEST_TEST(A, B) // data: 0x00404000\n{\n}\n",
         "t.cpp:4: 0x00404000 is annotated twice (also t.cpp:1)"},
        {"ASURA_UNITTEST_TEST(A, B) // match: 0x00401000 // match: 0x00401000\n{\n}\n", "one address of a kind"},
        /* the wrong line: another test's, or one that is not a macro line */
        {"ASURA_UNITTEST_TEST(A, B) // match: 0x00401200\n{\n}\n",
         "the annotation's function is ABTest::ABTest, the PDB's 0x00401200 is ACTest::ACTest"},
        {"ASURA_UNITTEST_TEST(A, B) // data: 0x00404100\n{\n}\n", "ACInstance"},
        {"ASURA_UNITTEST_TEST(A, B) // vtable: 0x00403100\n{\n}\n", "is the vtable of ACTest"},
        {"ASURA_UNITTEST_TEST(A, B)\n{ // vtable: 0x00403000 // match: 0x00401000\n}\n",
         "t.cpp:2: only a UnitTest macro line"},
        {"void ABTest::PerformTest() // vtable: 0x00403000 // match: 0x00401000\n{\n}\n",
         "t.cpp:1: only a UnitTest macro line"},
        /* the constructor's address above the line is PerformTest's place */
        {"// match: 0x00401000\nASURA_UNITTEST_TEST(A, B)\n{\n}\n",
         "the annotation's function is ABTest::PerformTest, the PDB's 0x00401000 is ABTest::ABTest"},
        {"ASURA_UNITTEST_TEST(A, B) // match: 0x00401000 // vtable: 0x00403000\n{\n}\n", "stand in the order"},
    };
    for (size_t i = 0; i < COUNTOF(BAD); i++) {
        e = unittest_errors(&c, BAD[i].src, &r);
        if (!strstr(e, BAD[i].want)) {
            fprintf(stderr, "case %u: no `%s` in: %s\n", (u32)i, BAD[i].want, e);
            g_test_failures++;
        }
        free(e);
    }

    /* a temp-layout stop of the constructor goes to the end of its line and comes off again; one of PerformTest never
     * joins the macro line onto the `{`, which would move the constructor */
    TempStopEdit t = {0x00401000, 2, 0, 0, TS_STOP, false, NULL};
    char *stopped = temp_stop_apply_text(good, sizeof good - 1, &t, 1);
    CHECK(t.applied);
    free(t.method);
    t = (TempStopEdit){0x00401000, 2, 2, 0, TS_LIFT, false, NULL};
    char *lifted = temp_stop_apply_text(stopped, strlen(stopped), &t, 1);
    CHECK(t.applied);
    CHECK_STR(lifted, good);
    free(t.method), free(stopped), free(lifted);
    static const char tight[] = "int g_i;\n// match: 0x00401100\nASURA_UNITTEST_TEST(A, B)\n{\n}\n";
    t = (TempStopEdit){0x00401100, 2, 0, 4, TS_STOP, false, NULL};
    char *held = temp_stop_apply_text(tight, sizeof tight - 1, &t, 1);
    CHECK(!t.applied);
    CHECK_STR(held, tight);
    free(t.method), free(held);
    pdbtab_free(&c.tabs);
    free(dir);
    return 0;
}

/* ---- `// data:` at a definition's line end, and a template's instances ------------------------------------------ */

static int test_data_lines(const char *base_dir) {
    char *dir = path_join(base_dir, "data_lines");
    char *src_dir = path_join(dir, "src");
    REQUIRE(fs_mkdirs(src_dir));
    REQUIRE(write_table(dir, "modules.tsv", "# mod\tobject\tsource\tcwd\tcmd\n0\tt.obj\tC:/t.cpp\tC:/\t-Od\n"
                                            "1\tu.obj\tC:/u.cpp\tC:/\t-Od\n"));
    REQUIRE(write_table(dir, "functions.tsv",
                        "# va\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\tfile\tline\tnparams\n"));
    REQUIRE(write_table(dir, "publics.tsv", "# va\tname\n0x00403000\t??_7?$Desc@H@@6B@\n0x00403010\t??_7?$Desc@M@@6B@\n"
                                            "0x00403020\t??_7?$Other@H@@6B@\n0x00403030\t??_7Plain@@6B@\n"
                                            "0x00403040\t??_7Plain@@6BBase@@@\n"));
    REQUIRE(write_table(dir, "globals.tsv", "# va\tkind\tname\tmod\n"
                                            "0x00404000\tgdata\tg_iA\t0\n"
                                            "0x00404004\tgdata\tg_iB\t0\n"
                                            "0x00404008\tgdata\tg_iElsewhere\t1\n"
                                            "0x00404010\tgdata\tL<int>::s_p\t0\n"
                                            "0x00404014\tgdata\tL<float>::s_p\t0\n"
                                            "0x00404018\tgdata\tL<int>::s_q\t0\n"
                                            "0x0040401C\tgdata\tM<int>::s_p\t0\n"));
    REQUIRE(write_table(dir, "contribs.tsv", "# va\tsize\tmod\tdata_crc_hex\treloc_crc_hex\n"));
    REQUIRE(write_table(dir, "thunks.tsv", "# va\tsize\ttarget_va\n"));
    Ctx c;
    memset(&c, 0, sizeof c);
    c.root = dir;
    REQUIRE(pdbtab_load(&c.tabs, dir, PDBTAB_ALL));
    c.have_tabs = true;

    static const char good[] = "int g_iA = 1; // data: 0x00404000\n"
                               "static int g_iB; // data: 0x00404004 // stop: CRC\n"
                               "template <class T>\n"
                               "void *(__cdecl *L<T>::s_p)() = 0; // data: 0x00404010, 0x00404014\n"
                               "// vtable: 0x00403000, 0x00403010\n"
                               "template <class T>\n"
                               "class Desc {\n"
                               "};\n"
                               "// data: 0x00404018\n"
                               "template <class T> int L<T>::s_q = 0;\n";
    static const u32 VAS[] = {0x00404000, 0x00404004, 0x00404010, 0x00404014, 0x00404018, 0x00403000, 0x00403010};
    DataResult data[COUNTOF(VAS)];
    memset(data, 0, sizeof data);
    for (size_t i = 0; i < COUNTOF(VAS); i++) {
        data[i] = (DataResult){.kind = VAS[i] < 0x00404000 ? DATA_VTABLE : DATA_GLOBAL, .has_target = true, .va = VAS[i],
                               .status = ST_MATCH};
    }
    UnitResult r;
    memset(&r, 0, sizeof r);
    r.data = data, r.ndata = COUNTOF(VAS);
    char *e = unittest_errors(&c, good, &r);
    CHECK_STR(e, "");
    free(e);
    for (size_t i = 0; i < COUNTOF(VAS); i++) CHECK(data[i].claimed == (VAS[i] != 0x00404004)); /* the stop's */

    /* an instance that is not MATCH fails its claim, and only its */
    data[3].status = ST_DIFF;
    e = unittest_errors(&c, good, &r);
    CHECK_STR(e, "");
    free(e);
    CHECK(data[3].claim_failed && !data[2].claim_failed);
    data[3].status = ST_MATCH;

    static const struct {
        const char *src, *want;
    } BAD[] = {
        /* addresses that are not in the PDB, or in another module */
        {"int g_iA; // data: 0x00409000\n", "t.cpp:1: no global of the PDB is at 0x00409000"},
        {"template <class T>\nint L<T>::s_q; // data: 0x00404018, 0x00409000\n", "t.cpp:2: no global of the PDB is at 0x00409000"},
        {"// vtable: 0x00403000, 0x00409000\ntemplate <class T> class Desc {\n};\n", "no vtable of the PDB is at 0x00409000"},
        {"int g_iElsewhere; // data: 0x00404008\n", "in u.obj, not in t.obj"},
        /* one address twice: on two lines, in one list, above the line and at its end */
        {"int g_iA; // data: 0x00404000\nint g_iA; // data: 0x00404000\n",
         "t.cpp:2: 0x00404000 is annotated twice (also t.cpp:1)"},
        {"template <class T>\nint L<T>::s_q; // data: 0x00404018, 0x00404018\n", "0x00404018 is annotated twice"},
        {"// data: 0x00404000\nint g_iA; // data: 0x00404000\n", "t.cpp:2: 0x00404000 is annotated twice (also t.cpp:1)"},
        {"// vtable: 0x00403000, 0x00403000\ntemplate <class T> class Desc {\n};\n", "0x00403000 is annotated twice"},
        /* the wrong symbol */
        {"int g_iA; // data: 0x00404004\n", "the annotation's global is g_iA, the PDB's 0x00404004 is g_iB"},
        {"template <class T>\nint L<T>::s_q; // data: 0x00404018, 0x00404014\n", "the PDB's 0x00404014 is L<float>::s_p"},
        /* the wrong instance: another template's, an explicit specialization's sibling */
        {"template <class T>\nint L<T>::s_p; // data: 0x00404010, 0x0040401C\n", "the PDB's 0x0040401C is M<int>::s_p"},
        {"template <>\nint L<int>::s_p; // data: 0x00404014\n", "the annotation's global is L<int>::s_p, the PDB's 0x00404014 is L<float>::s_p"},
        {"// vtable: 0x00403000, 0x00403020\ntemplate <class T> class Desc {\n};\n", "is the vtable of Other<int>"},
        /* several addresses on what has no instances */
        {"int g_iA; // data: 0x00404000, 0x00404004\n", "several addresses are for a template's instances"},
        {"template <>\nint L<int>::s_p; // data: 0x00404010, 0x00404014\n", "several addresses are for a template's instances"},
        {"// data: 0x00404000, 0x00404004\nint g_iA;\n", "several addresses are for a template's instances"},
        {"// vtable: 0x00403030, 0x00403040\nclass Plain {\n};\n", "several addresses are for a template's instances"},
        {"// match: 0x00401000, 0x00401010\nvoid F()\n{\n}\n", "`// match:` takes one address"},
        /* the wrong line */
        {"int g_iA; // data: 0x00404004 on the next line\nint g_iB;\n", "t.cpp:1: `// data:` at the end of a line takes"},
        {"void F()\n{\n    g_iA = 0; // data: 0x00404000\n}\n", "t.cpp:3: no whole variable definition"},
        {"int g_iA =\n    1; // data: 0x00404000\n", "t.cpp:2: no whole variable definition"},
        {"int g_iA; int g_iB; // data: 0x00404000\n", "t.cpp:1: no whole variable definition"},
    };
    for (size_t i = 0; i < COUNTOF(BAD); i++) {
        e = unittest_errors(&c, BAD[i].src, &r);
        if (!strstr(e, BAD[i].want)) {
            fprintf(stderr, "case %u: no `%s` in: %s\n", (u32)i, BAD[i].want, e);
            g_test_failures++;
        }
        free(e);
    }

    /* --merge-check reads the same addresses */
    static const char other[] = "// data: 0x00404014\nint g_iC;\n// vtable: 0x00403010\nclass X {\n};\nint g_iD; // data: 0x00404000\n";
    char *ph = path_join(src_dir, "t.cpp"), *po = path_join(src_dir, "o.cpp"), *log = path_join(dir, "mc.txt");
    REQUIRE(fs_write_atomic(ph, good, sizeof good - 1));
    REQUIRE(fs_write_atomic(po, other, sizeof other - 1));
    StrList files = {0};
    vec_push(&files, xstrdup(ph));
    FILE *fp = fopen(log, "wb");
    REQUIRE(fp != NULL);
    MergeCheckCounts mc = {0};
    merge_check_files(dir, src_dir, &c.tabs, &files, &mc, fp);
    fclose(fp);
    CHECK_U64(mc.dup_annots, 3);
    strlist_free(&files);

    /* a claim edit leaves a listed line's annotations as they were */
    static const char room[] = "// vtable: 0x00403000, 0x00403010\ntemplate <class T>\nclass Desc {\n};\n\nvoid F()\n{\n}\n";
    ClaimEdit ce = {0};
    ce.va = 0x00401000;
    ce.kind = ANNOT_MATCH;
    ce.slot = 5;
    ce.def_line = 6;
    ce.pdb_name = "F";
    size_t n = 0;
    char *out = claim_apply_text("t.cpp", room, sizeof room - 1, &ce, 1, &n);
    CHECK(ce.applied);
    CHECK(strstr(out, "};\n// match: 0x00401000\nvoid F()\n") != NULL);
    free(out), free(ce.why);

    pdbtab_free(&c.tabs);
    free(ph), free(po), free(log), free(src_dir), free(dir);
    return 0;
}

/* ---- --claim: a class's `// vtable:` lines ------------------------------------------------------------------- */

static int test_claim_vtables(void) {
    bool exact = false;
    CHECK_U64(claim_pdbx_vtable("// pdbx: 0x3DDD, 24 bytes, vtable 0x019199A4", &exact), 0x019199A4);
    CHECK(exact);
    CHECK_U64(claim_pdbx_vtable("    // pdbx: 0x3DDD, 24 bytes, vtable 0x019199A4  ", &exact), 0x019199A4);
    CHECK(exact);
    CHECK_U64(claim_pdbx_vtable("// pdbx: vtable 0x01A18630 (stopped for EXTRA .rtc$IMZ/.rtc$TMZ)", &exact), 0x01A18630);
    CHECK(!exact);
    CHECK_U64(claim_pdbx_vtable("// pdbx: 0x3DDD, 24 bytes", &exact), 0);
    CHECK_U64(claim_pdbx_vtable("// vtable: 0x019199A4", &exact), 0);
    CHECK_U64(claim_pdbx_vtable("int x; // pdbx: 0x3DDD, 4 bytes, vtable 0x019199A4", &exact), 0);

    static const char src[] =
        "#pragma once\n"                                        /* 1 */
        "#include \"a.h\"\n"                                    /* 2 */
        "\n"                                                    /* 3 */
        "// pdbx: 0x1000, 8 bytes, vtable 0x01900000\n"         /* 4: A's, replaced in place */
        "class A {\n"                                           /* 5 */
        "public:\n"                                             /* 6 */
        "    virtual ~A();\n"                                   /* 7 */
        "};\n"                                                  /* 8 */
        "\n"                                                    /* 9 */
        "\n"                                                    /* 10: B's second vtable */
        "// guess: B: two bases\n"                              /* 11 */
        "// pdbx: 0x1001, 12 bytes, vtable 0x01900010\n"        /* 12: B's first, replaced in place */
        "class B : public A,\n"                                 /* 13 */
        "          public C {\n"                                /* 14 */
        "    virtual ~B();\n"                                   /* 15 */
        "};\n"                                                  /* 16 */
        "\n"                                                    /* 17: D's new one */
        "// vtable: 0x01900030\n"                               /* 18: D's, there already */
        "// stop: bounded\n"                                    /* 19: its stop */
        "#pragma warning(push)\n"                               /* 20: read across */
        "class D : public A {\n"                                /* 21 */
        "};\n"                                                  /* 22 */
        "#pragma warning(pop)\n"                                /* 23: not read across */
        "class Dd : public A {};\n"                             /* 24 */
        "\n"                                                    /* 25 */
        "// pdbx: vtable 0x01900040 (stopped)\n"                /* 26: a person decides */
        "class E {};\n"                                         /* 27 */
        "\n"                                                    /* 28 */
        "// stop: orphan\n"                                     /* 29 */
        "class F {};\n"                                         /* 30 */
        "\n"                                                    /* 31: G's */
        "template <class T>\n"                                  /* 32 */
        "class G {};\n";                                        /* 33 */
    StrList lines = str_split_lines(src, sizeof src - 1);
    u32 def = 0, read = 0, top = 0, pdbx[2] = {0};
    char *why = NULL;
    u32 va_a = 0x01900000;
    CHECK(claim_class_place(&lines, 5, &va_a, 1, &def, &read, &top, pdbx, &why) && def == 5 && read == 5 &&
          top == 4 && pdbx[0] == 4);
    u32 va_b[2] = {0x01900010, 0x01900020};
    CHECK(claim_class_place(&lines, 13, va_b, 2, &def, &read, &top, pdbx, &why) && def == 13 && read == 13 &&
          top == 11 && pdbx[0] == 12 && pdbx[1] == 0);
    u32 va_d = 0x01900031;
    CHECK(claim_class_place(&lines, 21, &va_d, 1, &def, &read, &top, pdbx, &why) && def == 21 && read == 20 &&
          top == 18 && pdbx[0] == 0);
    u32 va_dd = 0x01900032;
    CHECK(claim_class_place(&lines, 24, &va_dd, 1, &def, &read, &top, pdbx, &why) && def == 24 && top == 24);
    u32 va_e = 0x01900040;
    CHECK(!claim_class_place(&lines, 27, &va_e, 1, &def, &read, &top, pdbx, &why) && why &&
          strstr(why, "a person decides"));
    free(why);
    u32 va_f = 0x01900050;
    CHECK(!claim_class_place(&lines, 30, &va_f, 1, &def, &read, &top, pdbx, &why) && why && strstr(why, "stop"));
    free(why);
    u32 va_g = 0x01900060;
    CHECK(claim_class_place(&lines, 33, &va_g, 1, &def, &read, &top, pdbx, &why) && def == 32 && top == 32);
    strlist_free(&lines);

    /* the edits: in place of a `// pdbx:` line, on a blank line; read back as the class's */
    ClaimEdit e[6];
    memset(e, 0, sizeof e);
    e[0] = (ClaimEdit){.va = 0x01900000, .kind = ANNOT_VTABLE, .slot = 4, .replace = true, .def_line = 5,
                       .pdb_name = "A"};
    e[1] = (ClaimEdit){.va = 0x01900010, .kind = ANNOT_VTABLE, .slot = 12, .replace = true, .def_line = 13,
                       .pdb_name = "B"};
    e[2] = (ClaimEdit){.va = 0x01900020, .kind = ANNOT_VTABLE, .slot = 10, .def_line = 13, .pdb_name = "B"};
    e[3] = (ClaimEdit){.va = 0x01900031, .kind = ANNOT_VTABLE, .slot = 17, .def_line = 20, .pdb_name = "D"};
    e[4] = (ClaimEdit){.va = 0x01900060, .kind = ANNOT_VTABLE, .slot = 31, .def_line = 32, .pdb_name = "G<int>"};
    /* the wrong class, and a `// pdbx:` line that does not name the address */
    e[5] = (ClaimEdit){.va = 0x01900070, .kind = ANNOT_VTABLE, .slot = 28, .def_line = 30, .pdb_name = "Other"};
    size_t out_len = 0;
    char *out = claim_apply_text("v.h", src, sizeof src - 1, e, 6, &out_len);
    CHECK(e[0].applied && e[1].applied && e[2].applied && e[3].applied && e[4].applied);
    CHECK(!e[5].applied && e[5].why);
    StrList after = str_split_lines(out, out_len);
    CHECK_U64(after.len, 33);
    if (after.len == 33) {
        CHECK_STR(after.data[3], "// vtable: 0x01900000");
        CHECK_STR(after.data[9], "// vtable: 0x01900020");
        CHECK_STR(after.data[11], "// vtable: 0x01900010");
        CHECK_STR(after.data[16], "// vtable: 0x01900031");
        CHECK_STR(after.data[17], "// vtable: 0x01900030"); /* still there, its stop still its own */
        CHECK_STR(after.data[30], "// vtable: 0x01900060");
    }
    AnnotList annots = {0};
    StrList errors = {0};
    annot_scan_text("v.h", out, out_len, &annots, &errors);
    CHECK_U64(errors.len, 0);
    for (size_t i = 0; i < annots.len; i++) {
        const Annot *a = &annots.data[i];
        if (a->va == 0x01900030) CHECK(a->stop && strcmp(a->def_name, "D") == 0);
        if (a->va == 0x01900031) CHECK(!a->stop && strcmp(a->def_name, "D") == 0);
        if (a->va == 0x01900020) CHECK(!a->stop && strcmp(a->def_name, "B") == 0);
    }
    annot_list_free(&annots);
    strlist_free(&errors);
    strlist_free(&after);
    free(out);
    e[5] = (ClaimEdit){.va = 0x01900071, .kind = ANNOT_VTABLE, .slot = 26, .replace = true, .def_line = 27,
                       .pdb_name = "E"};
    out = claim_apply_text("v.h", src, sizeof src - 1, &e[5], 1, &out_len);
    CHECK(!e[5].applied && e[5].why && strstr(e[5].why, "pdbx"));
    free(out);
    for (size_t k = 0; k < 6; k++) free(e[k].why);

    /* in place of a `// pdbx:` line between a `// vtable:` line and its stop: the stop would change hands */
    static const char held[] = "// vtable: 0x01900080\n"
                               "// pdbx: 0x1, 4 bytes, vtable 0x01900084\n"
                               "// stop: bounded\n"
                               "class H {};\n";
    ClaimEdit h = {.va = 0x01900084, .kind = ANNOT_VTABLE, .slot = 2, .replace = true, .def_line = 4,
                   .pdb_name = "H"};
    out = claim_apply_text("h.h", held, sizeof held - 1, &h, 1, &out_len);
    CHECK(!h.applied && h.why);
    CHECK(out_len == sizeof held - 1 && memcmp(out, held, out_len) == 0);
    free(out);
    free(h.why);

    /* --make-room: two vtables of one class, inserted above its head in address order */
    static const char room[] = "#pragma once\n"   /* 1 */
                               "\n"               /* 2: the first one's room, above */
                               "int y;\n"         /* 3 */
                               "class Q {\n"      /* 4 */
                               "};\n"             /* 5 */
                               "\n"               /* 6: the second one's room, below */
                               "int z;\n";        /* 7 */
    RoomEdit r[2];
    memset(r, 0, sizeof r);
    r[0] = (RoomEdit){.va = 0x01900094, .kind = ANNOT_VTABLE, .top = 4, .def_line = 4, .pdb_name = "Q"};
    r[1] = (RoomEdit){.va = 0x01900090, .kind = ANNOT_VTABLE, .top = 4, .def_line = 4, .pdb_name = "Q"};
    out = claim_room_text("q.h", room, sizeof room - 1, r, 2, NULL, 0, NULL, NULL, &out_len);
    CHECK(r[0].applied && r[1].applied);
    CHECK(r[1].above && r[1].blank == 2 && !r[0].above && r[0].blank == 6);
    static const char room_want[] = "#pragma once\n"
                                    "int y;\n"
                                    "// vtable: 0x01900090\n"
                                    "// vtable: 0x01900094\n"
                                    "class Q {\n"
                                    "};\n"
                                    "int z;\n";
    CHECK(out_len == sizeof room_want - 1 && memcmp(out, room_want, out_len) == 0);
    free(out);
    for (size_t k = 0; k < 2; k++) free(r[k].why);
    return 0;
}

/* ---- --missing-inlines: where a header declares or defines a function ---------------------------------------- */

static int test_inline_find(void) {
    static const char src[] =
        "class Foo {\n"                                       /* 1 */
        "public:\n"                                           /* 2 */
        "    void Bar(int a);\n"                              /* 3 */
        "    int Baz() const { return 1; }\n"                 /* 4 */
        "    void Over(int a);\n"                             /* 5 */
        "    void Over(int a, int b);\n"                      /* 6 */
        "    bool operator==(const Foo &x) const;\n"          /* 7 */
        "    ~Foo() { }\n"                                    /* 8 */
        "    void Call() { Zed(1); }\n"                       /* 9 */
        "};\n"                                                /* 10 */
        "inline void Foo::Qux(int a, Asura_Pair<int, int> b)\n" /* 11 */
        "{\n"                                                 /* 12 */
        "}\n"                                                 /* 13 */
        "template <typename T> struct Tpl {\n"                /* 14 */
        "    T Get() const { return T(); }\n"                 /* 15 */
        "    virtual void Pure() = 0;\n"                      /* 16 */
        "};\n";                                               /* 17 */
    StrList lines = str_split_lines(src, sizeof src - 1);
    InlineFind f;
    inline_find(&lines, "Foo::Bar", true, 1, &f);
    CHECK(f.state == INL_DECLARED && f.line == 3 && f.class_open == 1 && f.class_close == 10);
    inline_find(&lines, "Foo::Baz", true, 0, &f);
    CHECK(f.state == INL_DEFINED && f.line == 4 && f.close_line == 4);
    inline_find(&lines, "Foo::Over", true, 2, &f);
    CHECK(f.state == INL_DECLARED && f.line == 6);
    inline_find(&lines, "Foo::Over", true, 3, &f);
    CHECK(f.state == INL_LACKS && f.class_open == 1);
    inline_find(&lines, "Foo::operator==", true, 1, &f);
    CHECK(f.state == INL_DECLARED && f.line == 7);
    inline_find(&lines, "Foo::~Foo", true, 0, &f);
    CHECK(f.state == INL_DEFINED && f.line == 8);
    inline_find(&lines, "Foo::Zed", false, 0, &f); /* a call in a member's body is not a declaration */
    CHECK(f.state == INL_LACKS);
    inline_find(&lines, "Foo::Qux", true, 2, &f);
    CHECK(f.state == INL_DEFINED && f.line == 11 && f.close_line == 13);
    inline_find(&lines, "Tpl<int>::Get", true, 0, &f);
    CHECK(f.state == INL_DEFINED && f.line == 15 && f.class_open == 14 && f.class_close == 17);
    inline_find(&lines, "Tpl<int>::Pure", true, 0, &f);
    CHECK(f.state == INL_DECLARED && f.line == 16);
    inline_find(&lines, "Other::Thing", false, 0, &f);
    CHECK(f.state == INL_LACKS && f.class_open == 0);
    strlist_free(&lines);
    return 0;
}

/* Parameter types of a static overload: UnDecorateSymbolName's text against the PDB's signature. */
static int test_same_parameters(void) {
    CHECK(same_parameters("void __cdecl N(char const * *)", "void __cdecl N(const char **)"));
    CHECK(!same_parameters("void __cdecl N(char const * *)", "void __cdecl N(const wchar_t **)"));
    CHECK(!same_parameters("void __cdecl N(char const * *)", "void __cdecl N(char **)"));
    CHECK(same_parameters("class S & __cdecl operator>>(class S &,struct A<int,class T> const &)",
                          "S &__cdecl operator>>(S &, const A<int,T> &)"));
    CHECK(!same_parameters("class S & __cdecl operator>>(class S &,struct A &)", "S &__cdecl operator>>(S &, B &)"));
    CHECK(same_parameters("void __cdecl F(void (__cdecl*)(class T *),int)", "void __cdecl F(void (__cdecl *)(T *), int)"));
    CHECK(!same_parameters("F", "F"));
    return 0;
}

static int run_tests(int argc, char **argv) {
    (void)argc;
    (void)argv;
    static u8 obj_bytes[OBJ_SIZE], img[IMG_SIZE];
    build_object(obj_bytes);
    build_image(img);
    Coff obj;
    REQUIRE(coff_parse(&obj, obj_bytes, sizeof obj_bytes, "synthetic.obj"));
    const char *dir = "build\\tmp\\test_match_compare";
    u32 dcrc = contrib_data_crc(obj.sections[0].data, 24), rcrc = contrib_reloc_crc(&obj, 1, NULL);
    put32(obj_bytes + STORED_CRC, rcrc); /* what cl -ZI stores: the parsed aux record points here */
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

    /* everything right; the relocation CRC is checked, the static string's relocation included */
    CHECK(contrib_reloc_crc_comparable(&obj, 1));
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
    char *saved = obj.symbols[5].name;
    obj.symbols[5].name = "_g_other";
    CHECK_STATUS(&c, &obj, ST_MATCHQ);
    obj.symbols[5].name = saved;

    /* the data CRC of the original object differs: an addend */
    c.tabs.contribs[0].data_crc ^= 1;
    CHECK_STATUS(&c, &obj, ST_CRC);
    c.tabs.contribs[0].data_crc ^= 1;

    /* the relocation CRC of the original object differs: a static's name ($SG1 against $SG2) */
    c.tabs.contribs[0].reloc_crc ^= 1;
    CHECK_STATUS(&c, &obj, ST_CRC);
    /* ... not compared when the CRC cl stored in our object is not the model's */
    put32(obj_bytes + STORED_CRC, rcrc ^ 1);
    CHECK(!contrib_reloc_crc_comparable(&obj, 1));
    CHECK_STATUS(&c, &obj, ST_MATCH);
    put32(obj_bytes + STORED_CRC, rcrc);
    c.tabs.contribs[0].reloc_crc ^= 1;

    /* a __FILE__ literal: our name encodes our path; the original's is the target's public at the referent */
    char *sg = obj.symbols[8].name;
    obj.symbols[8].name = "??_C@_05OURS@hello?$AA@";
    const char *names[4] = {NULL, NULL, "??_C@_05THEIRS@hello?$AA@", NULL};
    u32 ours_crc = contrib_reloc_crc(&obj, 1, NULL), theirs_crc = contrib_reloc_crc(&obj, 1, names);
    put32(obj_bytes + STORED_CRC, ours_crc);
    c.tabs.contribs[0].reloc_crc = theirs_crc;
    CHECK(ours_crc != theirs_crc);
    CHECK_U64(contrib_reloc_crc_original(&c, &obj, 1, 0x401000, 0, 0), theirs_crc);
    CHECK_STATUS(&c, &obj, ST_MATCH);
    obj.symbols[8].name = sg;
    put32(obj_bytes + STORED_CRC, rcrc);
    c.tabs.contribs[0].reloc_crc = rcrc;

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

    /* view_diff_all: skips MATCH, prints non-MATCH (DIFF and EXTRA) */
    {
        UnitResult r;
        compare_unit(&c, &c.tabs.modules[0], &obj, &r);
        u32 shown = 99;
        REQUIRE(view_diff_all(&c, &obj, &r, &shown));
        CHECK_U64(shown, 0);
        unit_result_free(&r);
        img[0x200 + 0x15] = 0xC2;
        compare_unit(&c, &c.tabs.modules[0], &obj, &r);
        REQUIRE(view_diff_all(&c, &obj, &r, &shown));
        CHECK_U64(shown, 1);
        unit_result_free(&r);
        img[0x200 + 0x15] = 0xC3;
    }

    test_find();
    if (test_data_annotations(dir)) return 1;

    test_reloc_crc_model();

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

    if (test_local_statics(dir)) return 1;
    if (test_bss_place(dir)) return 1;
    if (test_dropped_statics(dir)) return 1;
    if (test_shared_static_helpers(dir)) return 1;
    if (test_purecall_vtable_gate(dir)) return 1;
    if (test_template_conversions()) return 1;
    if (test_template_and_operator_annotations(dir)) return 1;
    if (test_header_static_copies(dir)) return 1;
    if (test_guard_and_sehtable(dir)) return 1;
    if (test_shared_comdat_rtc(dir)) return 1;
    if (test_merged_pointers(dir)) return 1;
    if (test_pch_linevar_hash(dir)) return 1;
    if (test_ilt_import_and_recursive_call(dir)) return 1;
    if (test_crc_diagnostics_and_disasm_strings(dir)) return 1;
    if (test_batch3_match_features(dir)) return 1;
    if (test_temp_stops(dir)) return 1;
    if (test_rtc_diagnostic(dir)) return 1;
    if (test_includes_diff(dir)) return 1;
    if (test_merge_check(dir)) return 1;
    if (test_merge_check_new_shifts(dir)) return 1;
    if (test_aligned_ebx_temp_layout(dir)) return 1;
    if (test_annotation_parsing_edge_cases(dir)) return 1;
    if (test_line_table_comparison(dir)) return 1;
    if (test_multi_vtable_annotations(dir)) return 1;
    if (test_claim_slots()) return 1;
    if (test_claim_room()) return 1;
    if (test_claim_room_above()) return 1;
    if (test_line_end_annotations()) return 1;
    if (test_unittest_lines(dir)) return 1;
    if (test_data_lines(dir)) return 1;
    if (test_claim_vtables()) return 1;
    if (test_inline_find()) return 1;
    if (test_same_parameters()) return 1;
    test_crc_solver();
    return 0;
}

TEST_MAIN(run_tests)
