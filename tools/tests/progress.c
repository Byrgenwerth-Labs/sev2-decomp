/* progress.exe's pure parts: URL encoding, the report check, the token redaction. */
#include <stdlib.h>

#include "test.h"
#include "upload.h"

static void check_enc(const char *in, const char *expected) {
    StrBuf sb = {0};
    url_encode(&sb, in);
    CHECK_STR(sb_cstr(&sb), expected);
    sb_free(&sb);
}

static bool check(const char *text) { return report_check("r.json", (const u8 *)text, strlen(text)); }

static int run(int argc, char **argv) {
    (void)argc;
    (void)argv;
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
    return 0;
}

TEST_MAIN(run)
