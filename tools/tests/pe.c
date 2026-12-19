/* PE reader, MSF reader and disassembler on the x86 fixture image and its PDB (argv[1]: their folder), plus
 * decoding known bytes and parsing truncated and damaged copies of the image. */
#include <stdlib.h>

#include "sev2/disasm.h"
#include "sev2/fs.h"
#include "sev2/msf.h"
#include "sev2/pe.h"
#include "sev2/str.h"
#include "test.h"

static int test_known_bytes(void) {
    /* push ebp; mov ebp, esp; mov eax, [0x12345678]; call +0x10; ret */
    static const u8 code[] = {0x55, 0x8B, 0xEC, 0xA1, 0x78, 0x56, 0x34, 0x12, 0xE8, 0x10, 0x00, 0x00, 0x00, 0xC3};
    Disasm *d = dis_open();
    Insn in;
    REQUIRE(dis_one(d, code, sizeof code, 0x401000, &in));
    CHECK_STR(in.mnemonic, "push");
    CHECK_STR(in.operands, "ebp");
    REQUIRE(dis_one(d, code + 3, sizeof code - 3, 0x401003, &in));
    CHECK_STR(in.mnemonic, "mov");
    CHECK_STR(in.operands, "eax, dword ptr [0x12345678]");
    CHECK(in.size == 5 && in.disp_offset == 1 && in.disp_size == 4 && in.imm_size == 0);
    REQUIRE(dis_one(d, code + 8, sizeof code - 8, 0x401008, &in));
    CHECK_STR(in.mnemonic, "call");
    CHECK_STR(in.operands, "0x40101d");
    CHECK(in.imm_offset == 1 && in.imm_size == 4);
    CHECK(in.bytes[0] == 0xE8 && in.size == 5);
    CHECK(!dis_one(d, code + 8, 3, 0x401008, &in)); /* a truncated call does not decode */
    dis_close(d);
    return 0;
}

/* Every prefix of the file, and a few damaged headers, parse or fail without reading outside the buffer. */
static void test_damage(const u8 *data, size_t size) {
    Pe pe;
    for (size_t n = 0; n < size; n += n < 1024 ? 1 : 509) {
        u8 *copy = malloc(n ? n : 1);
        memcpy(copy, data, n);
        if (pe_parse(&pe, copy, n, "cut.exe")) {
            PeRelocs r;
            PeImport *imps;
            size_t count;
            PeCodeView cv;
            if (pe_relocs(&pe, &r)) pe_relocs_free(&r);
            if (pe_imports(&pe, &imps, &count)) pe_imports_free(imps, count);
            if (pe_codeview(&pe, &cv)) pe_codeview_free(&cv);
            pe_free(&pe);
        }
        free(copy);
    }
    u8 *copy = malloc(size);
    memcpy(copy, data, size);
    u32 nt = *(const u32 *)(data + 0x3C);
    copy[nt] = 'X';
    CHECK(!pe_parse(&pe, copy, size, "sig.exe"));
    memcpy(copy, data, size);
    *(u32 *)(copy + 0x3C) = 0x7FFFFFF0;
    CHECK(!pe_parse(&pe, copy, size, "lfanew.exe"));
    CHECK(strstr(err_msg(), "lfanew.exe: offset 0x7FFFFFF0: no PE signature") != NULL);
    free(copy);
}

static int test_fixture(const char *dir) {
    char *exe_path = path_join(dir, "fixture32.exe"), *pdb_path = path_join(dir, "fixture32.pdb");
    Pe pe;
    REQUIRE(pe_load(&pe, exe_path));
    CHECK(pe.machine == PE_MACHINE_I386);
    CHECK_U64(pe.image_base, 0x400000);
    CHECK(pe.dll_characteristics & 0x40); /* /dynamicbase */
    const PeSection *text = pe_section(&pe, ".text");
    REQUIRE(text != NULL);
    CHECK(text->characteristics & PE_SCN_CODE);
    CHECK(pe_section(&pe, ".reloc") != NULL);
    CHECK(pe_section_at(&pe, pe.entry_rva) == text);
    u32 off, rva;
    CHECK(pe_rva_to_offset(&pe, text->rva + 3, &off) && off == text->raw_offset + 3);
    CHECK(pe_offset_to_rva(&pe, off, &rva) && rva == text->rva + 3);
    CHECK(pe_va_ptr(&pe, pe.image_base + text->rva, text->vsize) != NULL);
    CHECK(pe_va_ptr(&pe, pe.image_base + text->rva, text->vsize + 0x10000) == NULL);
    CHECK(pe_va_ptr(&pe, 0x10, 4) == NULL);

    /* base relocations: sorted, unique, each one a pointer into the image */
    PeRelocs relocs;
    REQUIRE(pe_relocs(&pe, &relocs));
    CHECK(relocs.count >= 2);
    for (size_t i = 0; i < relocs.count; i++) {
        u32 target;
        CHECK(i == 0 || relocs.rvas[i - 1] < relocs.rvas[i]);
        CHECK(pe_read_u32(&pe, pe.image_base + relocs.rvas[i], &target));
        CHECK(target - pe.image_base < pe.size_of_image);
    }
    CHECK(pe_reloc_at(&relocs, relocs.rvas[0]) && !pe_reloc_at(&relocs, relocs.rvas[0] + 1));
    CHECK(pe_reloc_lower_bound(&relocs, 0) == 0 && pe_reloc_lower_bound(&relocs, 0xFFFFFFFF) == relocs.count);

    /* imports: one by name, one by ordinal */
    PeImport *imps;
    size_t nimps;
    REQUIRE(pe_imports(&pe, &imps, &nimps));
    CHECK(nimps == 2);
    u32 iat_by_name = 0;
    for (size_t i = 0; i < nimps; i++) {
        CHECK_STR(imps[i].dll, "fixture.dll");
        if (imps[i].name) {
            CHECK_STR(imps[i].name, "fixture_import");
            iat_by_name = imps[i].iat_rva;
        } else {
            CHECK(imps[i].ordinal == 7);
        }
    }
    pe_imports_free(imps, nimps);

    /* the entry point calls through the IAT slot, and the slot's address in the call carries a relocation */
    Disasm *d = dis_open();
    Insn *insns;
    size_t ninsns;
    u32 entry = pe.image_base + pe.entry_rva, len = text->vsize - (pe.entry_rva - text->rva);
    const u8 *code = pe_va_ptr(&pe, entry, len);
    REQUIRE(code != NULL);
    u32 span = 0; /* the function ends at its first ret */
    for (Insn in; span < len && dis_one(d, code + span, len - span, entry + span, &in);) {
        span += in.size;
        if (strcmp(in.mnemonic, "ret") == 0) break;
    }
    REQUIRE(dis_range(d, &pe, entry, span, &insns, &ninsns));
    bool found = false;
    for (size_t i = 0; i < ninsns; i++) {
        const Insn *in = &insns[i];
        if (in->disp_size != 4) continue;
        u32 disp = *(const u32 *)(in->bytes + in->disp_offset);
        if (disp == pe.image_base + iat_by_name) {
            found = true;
            CHECK(pe_reloc_at(&relocs, in->va - pe.image_base + in->disp_offset));
        }
    }
    CHECK(found);
    free(insns);
    dis_close(d);
    pe_relocs_free(&relocs);

    /* the CodeView record and the PDB it names */
    PeCodeView cv;
    REQUIRE(pe_codeview(&pe, &cv));
    CHECK(str_isuffix(cv.pdb_path, "fixture32.pdb"));
    Msf msf;
    REQUIRE(msf_open(&msf, pdb_path));
    CHECK(msf.block_size == 4096 && msf.nstreams > 4);
    CHECK(msf_stream_size(&msf, msf.nstreams) == 0);
    PdbInfo info;
    REQUIRE(pdb_info_read(&msf, &info));
    CHECK(info.version == 20000404);
    CHECK(memcmp(info.guid, cv.guid, 16) == 0);
    CHECK(info.age == cv.age);
    u32 link_info = pdb_named_stream(&info, "/LinkInfo"); /* no "/names" here: the fixture has no line info */
    CHECK(link_info != MSF_NIL_STREAM && link_info < msf.nstreams);
    CHECK(pdb_named_stream(&info, "/no-such-stream") == MSF_NIL_STREAM);
    u8 *dbi;
    u32 dbi_size;
    REQUIRE(msf_read_stream(&msf, 3, &dbi, &dbi_size));
    CHECK(dbi_size >= 64 && *(const i32 *)dbi == -1 && *(const u32 *)(dbi + 4) == 19990903);
    free(dbi);
    CHECK(!msf_read_stream(&msf, msf.nstreams, &dbi, &dbi_size));
    pdb_info_free(&info);
    msf_close(&msf);
    pe_codeview_free(&cv);

    test_damage(pe.data, pe.size);
    pe_free(&pe);
    free(exe_path);
    free(pdb_path);
    return 0;
}

static int run(int argc, char **argv) {
    int rc = test_known_bytes();
    if (rc) return rc;
    if (argc < 2) {
        printf("no fixture folder: the fixture image is not checked\n");
        return 0;
    }
    return test_fixture(argv[1]);
}

TEST_MAIN(run)
