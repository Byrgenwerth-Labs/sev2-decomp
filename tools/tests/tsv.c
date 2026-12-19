/* TSV: escaping round trip, column lookup, header and width errors. */
#include <stdlib.h>

#include "sev2/tsv.h"
#include "test.h"

static int run(int argc, char **argv) {
    (void)argc;
    (void)argv;
    static const char *const cols[] = {"va", "name", "note"};
    TsvWriter w;
    tsv_begin(&w, cols, 3);
    tsv_hex32(&w, 0x00401000);
    tsv_str(&w, "a\tb\\c\nd\re");
    tsv_str(&w, NULL);
    tsv_end_row(&w);
    tsv_u64(&w, 42);
    tsv_fmt(&w, "%s::%s", "Asura_Volume", "Update");
    tsv_i64(&w, -7);
    tsv_end_row(&w);
    const char *expected = "# va\tname\tnote\n0x00401000\ta\\tb\\\\c\\nd\\re\t\n42\tAsura_Volume::Update\t-7\n";
    CHECK_STR(sb_cstr(&w.buf), expected);

    Tsv t;
    REQUIRE(tsv_parse(&t, w.buf.data, w.buf.len, "t.tsv"));
    tsv_writer_free(&w);
    CHECK(t.ncols == 3 && t.nrows == 2);
    CHECK(tsv_col(&t, "name") == 1);
    CHECK(tsv_col(&t, "missing") == -1);
    CHECK_STR(tsv_cell(&t, 0, 1), "a\tb\\c\nd\re");
    CHECK_STR(tsv_cell(&t, 0, 2), "");
    CHECK_STR(tsv_cell(&t, 1, 1), "Asura_Volume::Update");
    tsv_free(&t);

    /* CRLF line ends are read too */
    const char *crlf = "# a\tb\r\n1\t2\r\n";
    REQUIRE(tsv_parse(&t, crlf, strlen(crlf), "crlf.tsv"));
    CHECK_STR(tsv_cell(&t, 0, 1), "2");
    tsv_free(&t);

    const char *narrow = "# a\tb\n1\t2\n3\n";
    CHECK(!tsv_parse(&t, narrow, strlen(narrow), "n.tsv"));
    CHECK_STR(err_msg(), "n.tsv:3: 1 cells, the header has 2");
    const char *noheader = "a\tb\n";
    CHECK(!tsv_parse(&t, noheader, strlen(noheader), "h.tsv"));
    CHECK_STR(err_msg(), "h.tsv:1: the header line does not start with \"# \"");
    const char *bad = "# a\nx\\q\n";
    CHECK(!tsv_parse(&t, bad, strlen(bad), "b.tsv"));
    CHECK_STR(err_msg(), "b.tsv:2: bad '\\' escape in a cell");
    return 0;
}

TEST_MAIN(run)
