/* progress.exe's pure parts: upload helpers and the status page / progress map generator. */
#include <math.h>
#include <stdlib.h>

#include "status.h"
#include "test.h"
#include "upload.h"

static void check_enc(const char *in, const char *expected) {
    StrBuf sb = {0};
    url_encode(&sb, in);
    CHECK_STR(sb_cstr(&sb), expected);
    sb_free(&sb);
}

static bool check(const char *text) { return report_check("r.json", (const u8 *)text, strlen(text)); }

static void test_upload(void) {
    check_enc("AZaz09-._~", "AZaz09-._~");
    check_enc("match: a b/c&d=e", "match%3A%20a%20b%2Fc%26d%3De");
    check_enc("2026-01-02T03:04:05+01:00", "2026-01-02T03%3A04%3A05%2B01%3A00");
    check_enc("\xC3\xA9", "%C3%A9");
    check_enc("", "");

    CHECK(check("{\"version\":2,\"measures\":{}}"));
    CHECK(!check(""));
    CHECK(!check("\n{\"version\":2}"));
    CHECK(!check("[1]"));
    CHECK(!check("{\"version\":1}"));
    CHECK(!check("{\"measures\":{}}"));
    CHECK(!check("{\"version\":2"));
    CHECK(!check("{\"version\":\"2\"}"));

    StrBuf sb = {0};
    token_redact(&sb, "bm_secret");
    CHECK_STR(sb_cstr(&sb), "bm_\xE2\x80\xA6");
    sb_free(&sb);
}

static void test_layout_helpers(void) {
    CHECK(status_text_width("Asura", 11, true) > status_text_width("Asura", 11, false));
    CHECK(status_text_width("iii", 10, false) < status_text_width("mmm", 10, false));

    StrList lines = {0};
    CHECK(status_wrap_name("Asura_Message_TimelineTrigger", 10, 120.0, &lines));
    CHECK(lines.len >= 2);
    CHECK(!status_wrap_name("SuperLongUnbreakableIdentifier", 11, 20.0, &lines));
    CHECK(lines.len == 0);
    strlist_free(&lines);

    SquarifyItem items[4] = {{10, 0}, {30, 1}, {20, 2}, {0, 3}};
    SquarifyRectVec rects = {0};
    status_squarify(items, 4, 10.0, 20.0, 120.0, 60.0, &rects);
    CHECK_U64(rects.len, 3);
    /* First placed item is the largest value (index 1, value 30). */
    CHECK_U64(rects.data[0].index, 1);
    double area = 0.0;
    for (size_t i = 0; i < rects.len; i++) {
        CHECK(rects.data[i].x >= 9.999 && rects.data[i].x + rects.data[i].w <= 130.001);
        CHECK(rects.data[i].y >= 19.999 && rects.data[i].y + rects.data[i].h <= 80.001);
        CHECK(rects.data[i].w > 0.0 && rects.data[i].h > 0.0);
        area += rects.data[i].w * rects.data[i].h;
    }
    CHECK(fabs(area - 7200.0) < 1e-6);
    vec_free(&rects);
}

static void test_status_synthetic(void) {
    /* Synthetic v2 objdiff report: 2 categories, 4 units (complete, partial, unstarted, data-only), 6 functions. */
    static const char synth[] =
        "{"
        "\"version\":2,"
        "\"measures\":{"
        "  \"fuzzy_match_percent\":60.0,"
        "  \"total_code\":\"6144\",\"matched_code\":\"3072\",\"matched_code_percent\":50.0,"
        "  \"total_data\":\"2048\",\"matched_data\":\"1024\",\"matched_data_percent\":50.0,"
        "  \"total_functions\":6,\"matched_functions\":3,\"matched_functions_percent\":50.0,"
        "  \"complete_code\":\"2048\",\"complete_code_percent\":33.3,"
        "  \"complete_data\":\"1024\",\"complete_data_percent\":50.0,"
        "  \"total_units\":4,\"complete_units\":1"
        "},"
        "\"categories\":["
        "  {\"id\":\"asura\",\"name\":\"Asura engine\",\"measures\":{"
        "    \"total_code\":\"4096\",\"matched_code\":\"3072\","
        "    \"total_data\":\"2048\",\"matched_data\":\"1024\","
        "    \"total_functions\":4,\"matched_functions\":3,\"total_units\":3,\"complete_units\":1}},"
        "  {\"id\":\"game\",\"name\":\"Sniper Elite V2\",\"measures\":{"
        "    \"total_code\":\"2048\",\"matched_code\":\"0\","
        "    \"total_data\":\"0\",\"matched_data\":\"0\","
        "    \"total_functions\":2,\"matched_functions\":0,\"total_units\":1,\"complete_units\":0}}"
        "],"
        "\"units\":["
        "  {\"name\":\"Asura/Core/Asura_Done\",\"measures\":{\"total_code\":\"2048\",\"matched_code\":\"2048\","
        "    \"total_data\":\"1024\",\"matched_data\":\"1024\",\"total_functions\":2,\"matched_functions\":2},"
        "   \"functions\":["
        "     {\"name\":\"f2\",\"size\":\"1024\",\"fuzzy_match_percent\":100.0,\"metadata\":{\"virtual_address\":\"4202512\"}},"
        "     {\"name\":\"f1\",\"size\":\"1024\",\"fuzzy_match_percent\":100.0,\"metadata\":{\"virtual_address\":\"4202496\"}}"
        "   ],"
        "   \"metadata\":{\"complete\":true,\"progress_categories\":[\"asura\"]}},"
        "  {\"name\":\"Asura/Core/Asura_Part&1\",\"measures\":{\"total_code\":\"2048\",\"matched_code\":\"1024\","
        "    \"total_data\":\"0\",\"matched_data\":\"0\",\"total_functions\":2,\"matched_functions\":1},"
        "   \"functions\":["
        "     {\"name\":\"f3\",\"size\":\"1024\",\"fuzzy_match_percent\":100.0,\"metadata\":{\"virtual_address\":\"4202528\"}},"
        "     {\"name\":\"f4\",\"size\":\"1024\",\"fuzzy_match_percent\":65.5,\"metadata\":{\"virtual_address\":\"4202544\"}}"
        "   ],"
        "   \"metadata\":{\"complete\":false,\"progress_categories\":[\"asura\"]}},"
        "  {\"name\":\"Asura/Core/Asura_DataOnly\",\"measures\":{\"total_code\":\"0\",\"matched_code\":\"0\","
        "    \"total_data\":\"1024\",\"matched_data\":\"0\",\"total_functions\":0,\"matched_functions\":0},"
        "   \"functions\":[],"
        "   \"metadata\":{\"complete\":false,\"progress_categories\":[\"asura\"]}},"
        "  {\"name\":\"Project/SniperV2/Game_Todo\",\"measures\":{\"total_code\":\"2048\",\"matched_code\":\"0\","
        "    \"total_data\":\"0\",\"matched_data\":\"0\",\"total_functions\":2,\"matched_functions\":0},"
        "   \"functions\":["
        "     {\"name\":\"g1\",\"size\":\"1024\",\"fuzzy_match_percent\":0.0,\"metadata\":{\"virtual_address\":\"4202560\"}},"
        "     {\"name\":\"g2\",\"size\":\"1024\",\"fuzzy_match_percent\":0.0,\"metadata\":{\"virtual_address\":\"4202576\"}}"
        "   ],"
        "   \"metadata\":{\"complete\":false,\"progress_categories\":[\"game\"]}}"
        "]}";

    StatusReport r;
    CHECK(status_parse_report("synth.json", (const u8 *)synth, sizeof synth - 1, &r));
    CHECK_U64(r.total.total_functions, 6);
    CHECK_U64(r.total.matched_functions, 3);
    CHECK_U64(r.total.in_progress_functions, 1);
    CHECK_U64(r.total.total_units, 4);
    CHECK_U64(r.total.complete_units, 1);
    CHECK_U64(r.funcs.len, 6);
    /* Functions must be sorted by virtual address ascending. */
    CHECK_U64(r.funcs.data[0].va, 4202496);
    CHECK_U64(r.funcs.data[1].va, 4202512);
    CHECK_U64(r.funcs.data[3].state, STATUS_FUNC_PROGRESS);
    CHECK_U64(r.funcs.data[4].state, STATUS_FUNC_ORIGINAL);

    StrBuf svg1 = {0}, svg2 = {0};
    status_render_svg(&r, &svg1);
    status_render_svg(&r, &svg2);
    CHECK_STR(sb_cstr(&svg1), sb_cstr(&svg2)); /* deterministic */
    CHECK(str_prefix(sb_cstr(&svg1), "<svg "));
    CHECK(str_suffix(sb_cstr(&svg1), "</svg>\n"));
    CHECK(strstr(sb_cstr(&svg1), "id=\"hatch\"") != NULL);
    CHECK(strstr(sb_cstr(&svg1), "3 of 6 functions") != NULL);
    CHECK(strstr(sb_cstr(&svg1), "1 in progress") != NULL);
    CHECK(strstr(sb_cstr(&svg1), "Asura_Part&amp;1") != NULL); /* XML escaped */
    CHECK(strstr(sb_cstr(&svg1), "url(#hatch)") != NULL);      /* unstarted game unit hatched */
    /* 3 matched > 2 original, so matched is the base fill and original + in-progress are overlaid as paths. */
    CHECK(strstr(sb_cstr(&svg1), "fill=\"url(#cd)\"") != NULL);
    CHECK(strstr(sb_cstr(&svg1), "<path fill=\"url(#co)\"") != NULL);
    CHECK(strstr(sb_cstr(&svg1), "<path fill=\"url(#cp)\"") != NULL);

    StrBuf md1 = {0}, md2 = {0};
    status_render_markdown(&r, "status.svg", &md1);
    status_render_markdown(&r, "status.svg", &md2);
    CHECK_STR(sb_cstr(&md1), sb_cstr(&md2)); /* deterministic */
    CHECK(strstr(sb_cstr(&md1), "![Progress map](status.svg)") != NULL);
    CHECK(strstr(sb_cstr(&md1), "| Asura engine (`asura`) | 3 of 4 (75.0%) | 3 KB of 4 KB (75.0%) | 1 KB of 2 KB (50.0%) | 1 of 3 |") != NULL);
    CHECK(strstr(sb_cstr(&md1), "| **Total** | **3 of 6 (50.0%)** | **3 KB of 6 KB (50.0%)** | **1 KB of 2 KB (50.0%)** | **1 of 4** |") != NULL);

    /* README rewrite: preserves surrounding text and CRLF, idempotent, fails on missing markers. */
    static const char readme_in[] =
        "# Title\r\n\r\n## Status\r\n\r\n<!-- status:begin -->\r\nold text\r\n<!-- status:end -->\r\n\r\n## End\r\n";
    StrBuf rm1 = {0}, rm2 = {0};
    CHECK(status_rewrite_readme_text("README.md", readme_in, &r, "docs/status.svg", &rm1));
    CHECK(status_rewrite_readme_text("README.md", sb_cstr(&rm1), &r, "docs/status.svg", &rm2));
    CHECK_STR(sb_cstr(&rm1), sb_cstr(&rm2));
    CHECK(strstr(sb_cstr(&rm1), "![Progress map](docs/status.svg)\r\n") != NULL);
    CHECK(strstr(sb_cstr(&rm1), "3 of 6 functions matched (50.0%), 3 of 6 KB of code.\r\n") != NULL);
    CHECK(strstr(sb_cstr(&rm1), "old text") == NULL);
    CHECK(strstr(sb_cstr(&rm1), "## End\r\n") != NULL);

    /* The README's banner: the same output as the rules written in Python (the snippet that made banner_out), filling
     * twice changes nothing, a key without a value is kept; and the figures of the report. */
    {
        static const char banner_in[] = "<defs><path id=\"figure-glyph-30\" d=\"M0 0\"/></defs><g data-figure=\"functions\" data-end=\"1224\" data-advance=\"11.837\" data-spacing=\"1\" fill=\"#a3a3a3\" transform=\"translate(0 290)\"><use href=\"#figure-glyph-31\" x=\"1\"/></g><rect data-bar=\"functions\" data-full=\"679\" x=\"545\" y=\"300\" height=\"6\" rx=\"3\" fill=\"#f4f4f4\" width=\"6\"/><rect data-bar=\"code\" data-full=\"679\" x=\"545\" y=\"344\" height=\"6\" rx=\"3\" fill=\"#f4f4f4\" width=\"631.2\"/><g data-figure=\"other\" data-end=\"10\" data-advance=\"1\" data-spacing=\"0\">keep</g>";
        static const char banner_out[] = "<defs><path id=\"figure-glyph-30\" d=\"M0 0\"/></defs><g data-figure=\"functions\" data-end=\"1224\" data-advance=\"11.837\" data-spacing=\"1\" fill=\"#a3a3a3\" transform=\"translate(0 290)\"><use href=\"#figure-glyph-32\" x=\"1047.4\"/><use href=\"#figure-glyph-30\" x=\"1059.3\"/><use href=\"#figure-glyph-36\" x=\"1083.0\"/><use href=\"#figure-glyph-32\" x=\"1094.8\"/><use href=\"#figure-glyph-35\" x=\"1106.6\"/><use href=\"#figure-glyph-2f\" x=\"1130.3\"/><use href=\"#figure-glyph-32\" x=\"1154.0\"/><use href=\"#figure-glyph-32\" x=\"1165.8\"/><use href=\"#figure-glyph-31\" x=\"1189.5\"/><use href=\"#figure-glyph-38\" x=\"1201.3\"/><use href=\"#figure-glyph-35\" x=\"1213.2\"/></g><rect data-bar=\"functions\" data-full=\"679\" x=\"545\" y=\"300\" height=\"6\" rx=\"3\" fill=\"#f4f4f4\" width=\"631.3\"/><rect data-bar=\"code\" data-full=\"679\" x=\"545\" y=\"344\" height=\"6\" rx=\"3\" fill=\"#f4f4f4\" width=\"6.0\"/><g data-figure=\"other\" data-end=\"10\" data-advance=\"1\" data-spacing=\"0\">keep</g>";
        StatusBannerFigure values[2] = {{"functions", "20 625 / 22 185", 20625.0 / 22185.0}, {"code", "2 962 / 4 117 KB", 0.0001}};
        StrBuf b1 = {0}, b2 = {0};
        status_fill_banner(banner_in, values, 2, &b1);
        CHECK_STR(sb_cstr(&b1), banner_out);
        status_fill_banner(sb_cstr(&b1), values, 2, &b2);
        CHECK_STR(sb_cstr(&b2), banner_out);
        sb_free(&b1);
        sb_free(&b2);
        StatusBannerFigure figures[2];
        status_banner_figures(&r, figures);
        CHECK_STR(figures[0].text, "3 / 6");
        CHECK_STR(figures[1].text, "50.0 %");
    }

    StrBuf bad = {0};
    CHECK(!status_rewrite_readme_text("README.md", "# No markers here\n", &r, "docs/status.svg", &bad));
    sb_free(&bad);

    sb_free(&rm1);
    sb_free(&rm2);
    sb_free(&md1);
    sb_free(&md2);
    sb_free(&svg1);
    sb_free(&svg2);
    status_report_free(&r);
}

static void test_left_grid_merge(void) {
    /* 204 functions (row 0 = 200, row 1 = 4): first 3 cells of row 0 and first 3 of row 1 matched ->
     * must merge vertically into a single 6x4 rect "M0 0h6v4h-6z" on top of the original base. */
    StatusReport r = {0};
    StatusCategory *cat = vec_push_zero(&r.categories);
    cat->id = xstrdup("asura");
    cat->name = xstrdup("Asura engine");
    cat->m.total_functions = 204;
    cat->m.matched_functions = 6;
    cat->m.total_units = 1;
    StatusUnit *u = vec_push_zero(&r.units);
    u->name = xstrdup("Asura/TestUnit");
    u->short_name = xstrdup("TestUnit");
    u->category = xstrdup("asura");
    u->total = 204;
    u->matched = 6;
    r.total = cat->m;
    for (u32 i = 0; i < 204; i++) {
        StatusFunc f = {
            .va = 0x401000u + i * 16u,
            .size = 16,
            .order = i,
            .state = (i < 3 || (i >= 200 && i < 203)) ? STATUS_FUNC_MATCHED : STATUS_FUNC_ORIGINAL,
        };
        vec_push(&r.funcs, f);
    }
    StrBuf svg = {0};
    status_render_svg(&r, &svg);
    CHECK(strstr(sb_cstr(&svg), "<path fill=\"url(#cd)\" d=\"M0 0h6v4h-6z\"/>") != NULL);
    sb_free(&svg);
    status_report_free(&r);
}

static int run(int argc, char **argv) {
    (void)argc;
    (void)argv;
    test_upload();
    test_layout_helpers();
    test_status_synthetic();
    test_left_grid_merge();
    return 0;
}

TEST_MAIN(run)
