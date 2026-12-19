/* The readers on the real target: the exe and PDB of config/local.json. Skipped (exit 77) where they are not
 * configured or not present. */
#include <stdlib.h>

#include "sev2/config.h"
#include "sev2/disasm.h"
#include "sev2/fs.h"
#include "sev2/msf.h"
#include "sev2/pe.h"
#include "test.h"

static int run(int argc, char **argv) {
    (void)argc;
    (void)argv;
    Config local;
    if (!config_load(&local, "local.json")) {
        printf("skipped: %s\n", err_msg());
        return TEST_SKIP;
    }
    const char *exe = json_get_str(local.json, "exe"), *pdb = json_get_str(local.json, "pdb");
    if (!exe || !pdb || !fs_is_file(exe) || !fs_is_file(pdb)) {
        printf("skipped: the exe or PDB of %s is not there\n", local.path);
        config_free(&local);
        return TEST_SKIP;
    }

    Pe pe;
    REQUIRE(pe_load(&pe, exe));
    CHECK_U64(pe.size, 16711168);
    CHECK_U64(pe.timestamp, 0x4F0EFD47);
    CHECK_U64(pe.image_base, 0x400000);
    CHECK(pe.linker_major == 9 && pe.linker_minor == 0);
    const PeSection *textbss = pe_section(&pe, ".textbss");
    REQUIRE(textbss != NULL);
    CHECK(textbss->raw_size == 0 && textbss->rva == 0x1000);
    CHECK(pe_rva_ptr(&pe, textbss->rva, 1) == NULL); /* no file bytes behind .textbss */
    CHECK(pe_section(&pe, ".text") && pe_section(&pe, ".rdata") && pe_section(&pe, ".data"));
    CHECK(pe_section(&pe, ".idata") && pe_section(&pe, ".reloc"));

    PeRelocs relocs;
    REQUIRE(pe_relocs(&pe, &relocs));
    CHECK(relocs.count > 100000);
    pe_relocs_free(&relocs);
    PeImport *imps;
    size_t nimps;
    REQUIRE(pe_imports(&pe, &imps, &nimps));
    bool kernel32 = false;
    for (size_t i = 0; i < nimps; i++) kernel32 |= str_ieq(imps[i].dll, "kernel32.dll");
    CHECK(nimps > 50 && kernel32);
    pe_imports_free(imps, nimps);

    /* the entry point is an incremental-link thunk: a jmp into .text */
    Disasm *d = dis_open();
    Insn in;
    u32 entry = pe.image_base + pe.entry_rva;
    const u8 *code = pe_va_ptr(&pe, entry, 5);
    REQUIRE(code != NULL);
    REQUIRE(dis_one(d, code, 5, entry, &in));
    CHECK_STR(in.mnemonic, "jmp");
    dis_close(d);

    PeCodeView cv;
    REQUIRE(pe_codeview(&pe, &cv));
    CHECK(cv.age == 6);
    CHECK(str_isuffix(cv.pdb_path, "SniperV2_CLI_Debug.pdb"));

    Msf msf;
    REQUIRE(msf_open(&msf, pdb));
    CHECK_U64(msf.size, 78998528);
    PdbInfo info;
    REQUIRE(pdb_info_read(&msf, &info));
    CHECK(memcmp(info.guid, cv.guid, 16) == 0);
    CHECK(pdb_named_stream(&info, "/names") != MSF_NIL_STREAM);
    u8 *dbi;
    u32 dbi_size;
    REQUIRE(msf_read_stream(&msf, 3, &dbi, &dbi_size));
    CHECK(dbi_size >= 64 && *(const i32 *)dbi == -1 && *(const u32 *)(dbi + 4) == 19990903);
    free(dbi);
    pdb_info_free(&info);
    msf_close(&msf);
    pe_codeview_free(&cv);
    pe_free(&pe);
    config_free(&local);
    return 0;
}

TEST_MAIN(run)
