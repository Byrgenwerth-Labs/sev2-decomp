/* Strings, paths, hex and GUIDs, growable arrays and hash maps. */
#include <stdlib.h>

#include "sev2/fs.h"
#include "sev2/map.h"
#include "sev2/str.h"
#include "test.h"

static void check_norm(const char *in, const char *expected) {
    char *s = path_normalise(in);
    CHECK_STR(s, expected);
    free(s);
}

static int run(int argc, char **argv) {
    (void)argc;
    (void)argv;
    CHECK(str_ieq("Asura_Volume.CPP", "asura_volume.cpp"));
    CHECK(str_icmp("a", "B") < 0);
    CHECK(str_iprefix("L:\\SniperV2\\Src\\x.cpp", "l:\\sniperv2\\"));
    CHECK(!str_iprefix("L:\\", "l:\\sniperv2\\"));
    CHECK(str_prefix("abc", "ab") && !str_prefix("abc", "aB"));
    CHECK(str_suffix("x.obj", ".obj") && str_isuffix("X.OBJ", ".obj") && !str_suffix("obj", "x.obj"));
    char *r = str_replace_iprefix("L:\\SniperV2\\Src\\x.cpp", "l:\\sniperv2\\", "E:\\sev2-decomp\\");
    CHECK_STR(r, "E:\\sev2-decomp\\Src\\x.cpp");
    free(r);
    CHECK(str_replace_iprefix("C:\\x", "l:\\", "") == NULL);

    char buf[] = "  \tMiXed Case \r\n";
    char *t = str_trim(buf);
    str_lower(t);
    CHECK_STR(t, "mixed case");
    StrList parts = str_split("a,,b,", ',');
    CHECK(parts.len == 4);
    CHECK_STR(parts.data[0], "a");
    CHECK_STR(parts.data[1], "");
    CHECK_STR(parts.data[3], "");
    strlist_free(&parts);

    /* str_split_lines: LF, CRLF, bare CR produce identical lines */
    {
        const char lf[] = "a\n\nb\n";
        const char crlf[] = "a\r\n\r\nb\r\n";
        const char cr[] = "a\r\rb\r";
        StrList l1 = str_split_lines(lf, sizeof lf - 1);
        StrList l2 = str_split_lines(crlf, sizeof crlf - 1);
        StrList l3 = str_split_lines(cr, sizeof cr - 1);
        CHECK(l1.len == 3 && l2.len == 3 && l3.len == 3);
        if (l1.len == 3 && l2.len == 3 && l3.len == 3) {
            CHECK_STR(l1.data[0], "a");
            CHECK_STR(l1.data[1], "");
            CHECK_STR(l1.data[2], "b");
            CHECK_STR(l2.data[0], "a");
            CHECK_STR(l2.data[1], "");
            CHECK_STR(l2.data[2], "b");
            CHECK_STR(l3.data[0], "a");
            CHECK_STR(l3.data[1], "");
            CHECK_STR(l3.data[2], "b");
        }
        strlist_free(&l1), strlist_free(&l2), strlist_free(&l3);
    }

    u64 v;
    u32 v32;
    i64 iv;
    CHECK(str_parse_u64("0x4F0EFD47", &v) && v == 0x4F0EFD47);
    CHECK(str_parse_u64("18446744073709551615", &v) && v == UINT64_MAX);
    CHECK(!str_parse_u64("18446744073709551616", &v));
    CHECK(!str_parse_u64("12x", &v) && !str_parse_u64("", &v) && !str_parse_u64("0x", &v));
    CHECK(str_parse_hex("00ADF000", &v) && v == 0xADF000);
    CHECK(str_parse_u32("4294967295", &v32) && v32 == UINT32_MAX);
    CHECK(!str_parse_u32("0x100000000", &v32));
    CHECK(str_parse_i64("-9223372036854775808", &iv) && iv == INT64_MIN);
    CHECK(!str_parse_i64("9223372036854775808", &iv));

    u8 bytes[3] = {0x00, 0xAB, 0xFF}, back[3];
    char hex[7];
    hex_encode(bytes, 3, hex);
    CHECK_STR(hex, "00abff");
    CHECK(hex_decode("00ABff", back, 3) && memcmp(back, bytes, 3) == 0);
    CHECK(!hex_decode("00ABf", back, 3) && !hex_decode("00ABffee", back, 3));
    const u8 guid[16] = {0x1A, 0x67, 0xDB, 0x56, 0x4B, 0xA1, 0x04, 0x49,
                         0x9D, 0xA1, 0x2F, 0xBF, 0xFB, 0xD9, 0x1F, 0x46};
    char g[39];
    guid_format(guid, g);
    CHECK_STR(g, "{56DB671A-A14B-4904-9DA1-2FBFFBD91F46}");

    check_norm("C:/a/./b//c/../d/", "C:\\a\\b\\d");
    check_norm("C:\\..\\x", "C:\\x");
    check_norm("..\\a\\..\\..\\b", "..\\..\\b");
    check_norm("a\\..", ".");
    check_norm("\\\\server\\share\\x\\..\\y", "\\\\server\\share\\y");
    check_norm("/x/y", "\\x\\y");
    check_norm("C:\\", "C:\\");
    char *j = path_join("E:\\sev2-decomp", "config/local.json");
    CHECK_STR(j, "E:\\sev2-decomp\\config\\local.json");
    free(j);
    j = path_join("E:\\x", "D:\\abs");
    CHECK_STR(j, "D:\\abs");
    free(j);
    CHECK(path_is_absolute("C:\\x") && path_is_absolute("\\\\s\\x") && !path_is_absolute("x\\y"));
    CHECK_STR(path_basename("a\\b/c.obj"), "c.obj");
    CHECK_STR(path_ext("a.b\\c.obj"), ".obj");
    CHECK_STR(path_ext("a.b\\c"), "");
    char *d = path_dirname("C:\\a\\b.obj");
    CHECK_STR(d, "C:\\a");
    free(d);
    d = path_dirname("C:\\b.obj");
    CHECK_STR(d, "C:\\");
    free(d);

    U32Vec vec = {0};
    for (u32 i = 0; i < 1000; i++) vec_push(&vec, i * 2);
    CHECK(vec.len == 1000 && vec.data[999] == 1998);
    vec_free(&vec);

    StrMap sm = {0};
    char key[32];
    for (u32 i = 0; i < 5000; i++) {
        snprintf(key, sizeof key, "sym%u", i);
        smap_set(&sm, key, i);
    }
    bool inserted = true;
    *smap_put(&sm, "sym7", &inserted) += 100;
    CHECK(!inserted);
    CHECK(sm.len == 5000);
    CHECK(smap_get(&sm, "sym4999") && *smap_get(&sm, "sym4999") == 4999);
    CHECK(*smap_get(&sm, "sym7") == 107);
    CHECK(smap_get(&sm, "missing") == NULL);
    smap_free(&sm);

    U32Map um = {0};
    for (u32 i = 0; i < 5000; i++) umap_set(&um, 0x00400000 + i * 16, i);
    umap_set(&um, 0, 42); /* key 0 is a key like any other */
    CHECK(um.len == 5001);
    CHECK(umap_get(&um, 0) && *umap_get(&um, 0) == 42);
    CHECK(umap_get(&um, 0x00400000 + 4999 * 16) && *umap_get(&um, 0x00400000 + 4999 * 16) == 4999);
    CHECK(umap_get(&um, 0x00400001) == NULL);
    umap_free(&um);
    return 0;
}

TEST_MAIN(run)
