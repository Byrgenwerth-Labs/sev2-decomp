/* match.exe's command lines: splitting as the VC9 CRT does, the path rewrites of config/paths.tsv, the rewritten
 * cl line with its outputs pointed elsewhere, and the annotation scanner on a small file. No target needed. */
#include <stdlib.h>

#include "match.h"
#include "sev2/cmdline.h"
#include "sev2/fs.h"
#include "sev2/json.h"
#include "test.h"

static void check_split(const char *line, const char *const *want, size_t n) {
    StrList out = {0};
    cmdline_split(line, &out);
    CHECK_U64(out.len, n);
    for (size_t i = 0; i < n && i < out.len; i++) CHECK_STR(out.data[i], want[i]);
    strlist_free(&out);
}

static void test_split(void) {
    static const char *const a[] = {"-Od", "-DPROGRAMMER_INITIALS=\"NY\"", "-Ic:\\Program Files (x86)\\VC\\include",
                                    "-X"};
    check_split("-Od -DPROGRAMMER_INITIALS=\\\"NY\\\" -I\"c:\\Program Files (x86)\\VC\\include\"  -X", a,
                COUNTOF(a));
    static const char *const b[] = {"a\\\\b", "c\\\"d", "e\\\\", "x y"};
    check_split("a\\\\b c\\\\\\\"d \"e\\\\\\\\\" \"x y\"", b, COUNTOF(b));
    static const char *const c[] = {"say \"hi\" now", ""};
    check_split("\"say \"\"hi\"\" now\" \"\"", c, COUNTOF(c));
    static const char *const d[] = {"a", "b"};
    check_split("\t a\t\tb \t", d, COUNTOF(d));
    check_split("   ", NULL, 0);
    /* proc_quote is the inverse */
    static const char *const e[] = {"-DX=\"Y Z\"", "C:\\dir with space\\", "plain", "a\\\"b"};
    StrList args = {0};
    for (size_t i = 0; i < COUNTOF(e); i++) vec_push(&args, xstrdup(e[i]));
    char *joined = cmdline_join("cl.exe", &args);
    StrList back = {0};
    cmdline_split(joined, &back);
    CHECK_U64(back.len, COUNTOF(e) + 1);
    for (size_t i = 0; i < COUNTOF(e) && i + 1 < back.len; i++) CHECK_STR(back.data[i + 1], e[i]);
    free(joined);
    strlist_free(&args);
    strlist_free(&back);
}

static const char PATHS[] = "# original_prefix\treplacement\n"
                            "# a comment\n"
                            "C:\\SourceCode\\ASURA_ROOT\\\t${root}\\src\\\n"
                            "c:\\Program Files (x86)\\Microsoft Visual Studio 9.0\\VC\\\t${vc9}\\\n"
                            "C:\\Program Files\\Microsoft SDKs\\Windows\\v6.0A\\\t${winsdk}\n";

static int test_pathmap(PathMap *m) {
    const char *json = "{\"vc9\": \"E:\\\\tc\\\\VC\", \"winsdk\": \"E:\\\\sdk\"}";
    Json *local = json_parse(json, strlen(json), "local");
    REQUIRE(local);
    REQUIRE(pathmap_parse(m, PATHS, "paths", local, "E:\\repo"));
    CHECK_U64(m->count, 3);
    char *r = pathmap_apply(m, "c:\\sourcecode\\asura_root\\Asura\\Independent\\A.cpp");
    CHECK_STR(r, "E:\\repo\\src\\Asura\\Independent\\A.cpp");
    free(r);
    r = pathmap_apply(m, "C:\\Program Files\\Microsoft SDKs\\Windows\\v6.0A\\include");
    CHECK_STR(r, "E:\\sdk\\include"); /* a missing final separator is added */
    free(r);
    CHECK(pathmap_apply(m, "D:\\elsewhere") == NULL);
    r = pathmap_unapply(m, "E:\\repo\\src\\Asura\\X.h");
    CHECK_STR(r, "C:\\SourceCode\\ASURA_ROOT\\Asura\\X.h");
    free(r);
    PathMap bad;
    CHECK(!pathmap_parse(&bad, "C:\\x\\\t${nokey}\\\n", "paths", local, "E:\\repo"));
    CHECK(!pathmap_parse(&bad, "C:\\x\\ no tab\n", "paths", local, "E:\\repo"));
    json_free(local);
    return 0;
}

static int test_cmdline(const PathMap *m) {
    const char *cmd =
        "-Od -IC:\\SourceCode\\ASURA_ROOT\\Asura\\Independent -I C:\\SourceCode\\ASURA_ROOT\\Middleware "
        "-FISniper2_PC_PCH.h -DPROGRAMMER_INITIALS=\\\"NY\\\" -YuSniper2_PC_PCH.h "
        "-FpC:\\SourceCode\\ASURA_ROOT\\W\\Debug\\SniperV2_CLI_Debug.pch -FoC:\\SourceCode\\ASURA_ROOT\\W\\Debug\\ "
        "-FdC:\\SourceCode\\ASURA_ROOT\\W\\Debug\\vc90_ib_10.pdb -RTC1 -TP -ZI "
        "-I\"c:\\Program Files (x86)\\Microsoft Visual Studio 9.0\\VC\\include\" -X";
    CmdLine c;
    REQUIRE(cmdline_parse(m, cmd, "C:\\SourceCode\\ASURA_ROOT\\W", "C:\\SourceCode\\ASURA_ROOT\\Asura\\A.cpp", &c));
    CHECK_STR(c.cwd, "E:\\repo\\src\\W");
    CHECK_STR(c.source, "E:\\repo\\src\\Asura\\A.cpp");
    CHECK(c.yu && !c.yc && !c.is_c);
    CHECK_STR(c.pch_header, "Sniper2_PC_PCH.h");
    CHECK_STR(c.orig_fp, "C:\\SourceCode\\ASURA_ROOT\\W\\Debug\\SniperV2_CLI_Debug.pch");
    CHECK_STR(c.orig_fd, "C:\\SourceCode\\ASURA_ROOT\\W\\Debug\\vc90_ib_10.pdb");
    cmdline_set_outputs(&c, "E:\\o\\A.obj", "E:\\o\\vc90.pdb", "E:\\p\\x.pch");
    const char *const extra[] = {"-showIncludes"};
    StrList fin = {0};
    cmdline_final(&c, extra, 1, &fin);
    static const char *const want[] = {"-Od",
                                       "-IE:\\repo\\src\\Asura\\Independent",
                                       "-I",
                                       "E:\\repo\\src\\Middleware",
                                       "-FISniper2_PC_PCH.h",
                                       "-DPROGRAMMER_INITIALS=\"NY\"",
                                       "-YuSniper2_PC_PCH.h",
                                       "-FpE:\\p\\x.pch",
                                       "-FoE:\\o\\A.obj",
                                       "-FdE:\\o\\vc90.pdb",
                                       "-RTC1",
                                       "-TP",
                                       "-ZI",
                                       "-IE:\\tc\\VC\\include",
                                       "-X",
                                       "-showIncludes",
                                       "E:\\repo\\src\\Asura\\A.cpp"};
    CHECK_U64(fin.len, COUNTOF(want));
    for (size_t i = 0; i < COUNTOF(want) && i < fin.len; i++) CHECK_STR(fin.data[i], want[i]);
    strlist_free(&fin);
    cmdline_free(&c);

    /* zlib: C, no PCH, no -Fo: one is added */
    REQUIRE(cmdline_parse(m, "-Od -W3 -c", "C:\\SourceCode\\ASURA_ROOT\\W",
                          "C:\\SourceCode\\ASURA_ROOT\\Middleware\\zlib\\adler32.c", &c));
    CHECK(c.is_c && !c.yu && !c.yc);
    cmdline_set_outputs(&c, "E:\\o\\adler32.obj", "E:\\o\\vc90.pdb", NULL);
    CHECK(c.i_fo == 3 && c.i_fd == 4 && c.i_fp == -1);
    CHECK_STR(c.args.data[3], "-FoE:\\o\\adler32.obj");
    cmdline_free(&c);
    return 0;
}

static int test_annotations(const char *dir) {
    if (!fs_mkdirs(dir)) return 1;
    char *path = path_join(dir, "unit.cpp");
    const char text[] = "// match: 0x00401000\r\n"
                        "void Asura_Volume::Update()\r\n"
                        "{\r\n"
                        "}\r\n"
                        "\n"
                        "// match: 0x00401030\n"
                        "// stop: incomplete: the loop\n"
                        "// RULE-EXCEPTION: R19, a pun\n"
                        "bool Foo::operator==(const Foo &other) const\n"
                        "\n"
                        "// match: 0x00401060\n"
                        "// pending: R17 a temporary\n"
                        "int Foo::operator()(int x)\n"
                        "// match: 0x00401090\n"
                        "Asura_Container<int, Foo>::~Asura_Container()\n"
                        "// match: 0x004010C0\n"
                        "static void\n"
                        "    Helper(int a,\n"
                        "// match: 0x004010F0\n"
                        "Foo::operator bool() const\n"
                        "// match: banana\n"
                        "// match: 0x00401120\n"
                        "\n"
                        "int g_x;\n";
    REQUIRE(fs_write_atomic(path, text, sizeof text - 1));
    AnnotList l = {0};
    StrList errors = {0};
    REQUIRE(annot_scan(path, &l, &errors));
    CHECK_U64(l.len, 7);
    if (l.len == 7) {
        CHECK_U64(l.data[0].va, 0x00401000);
        CHECK_STR(l.data[0].def_name, "Asura_Volume::Update");
        CHECK(!l.data[0].stop && !l.data[0].pending);
        CHECK_STR(l.data[1].def_name, "Foo::operator==");
        CHECK(l.data[1].stop && !l.data[1].pending);
        CHECK_U64(l.data[1].def_line, 9);
        CHECK_STR(l.data[2].def_name, "Foo::operator()");
        CHECK(l.data[2].pending);
        CHECK_STR(l.data[3].def_name, "Asura_Container<int, Foo>::~Asura_Container");
        CHECK_STR(l.data[4].def_name, "Helper");
        CHECK_STR(l.data[5].def_name, "Foo::operator bool");
        CHECK_STR(l.data[6].def_name, ""); /* followed by a global: no function */
    }
    CHECK_U64(errors.len, 2); /* "banana", and the global */
    annot_list_free(&l);
    strlist_free(&errors);
    fs_remove(path);
    free(path);
    return 0;
}

static int test_names(void) {
    char *n = undecorate_name("?Update@Asura_Volume@@QAEXXZ");
    CHECK_STR(n, "Asura_Volume::Update");
    free(n);
    n = undecorate_name("_GetTickCount@0");
    CHECK_STR(n, "GetTickCount");
    free(n);
    n = undecorate_name("_adler32");
    CHECK_STR(n, "adler32");
    free(n);
    n = undecorate_name("@fast@8");
    CHECK_STR(n, "fast");
    free(n);
    return 0;
}

static int run_tests(int argc, char **argv) {
    (void)argc;
    (void)argv;
    test_split();
    PathMap m;
    int rc = test_pathmap(&m);
    if (rc) return rc;
    rc = test_cmdline(&m);
    pathmap_free(&m);
    if (rc) return rc;
    rc = test_names();
    if (rc) return rc;
    return test_annotations("build\\tmp\\test_match_cmdline");
}

TEST_MAIN(run_tests)
