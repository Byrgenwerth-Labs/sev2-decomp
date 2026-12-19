/* JSON: parsing, 64-bit integers, escapes, errors with positions, and pretty output that round-trips. */
#include <stdlib.h>

#include "sev2/json.h"
#include "test.h"

static char *write_text(const Json *v, bool pretty) {
    StrBuf sb = {0};
    json_write(v, &sb, pretty);
    return sb_detach(&sb);
}

static void check_error(const char *text, const char *expected) {
    Json *v = json_parse(text, strlen(text), "t.json");
    CHECK(v == NULL);
    json_free(v);
    CHECK_STR(err_msg(), expected);
}

static int run(int argc, char **argv) {
    (void)argc;
    (void)argv;
    const char *text = "{\"name\": \"a\\\"b\\\\c\\n\\u00e9\\ud83d\\ude00\", \"big\": 18446744073709551615,\n"
                       " \"min\": -9223372036854775808, \"max\": 9223372036854775807, \"pi\": 3.25, \"e\": 1e3,\n"
                       " \"list\": [true, false, null, [], {}], \"nul\": \"x\\u0000y\"}";
    Json *v = json_parse(text, strlen(text), "t.json");
    REQUIRE(v != NULL);
    CHECK_STR(json_get_str(v, "name"), "a\"b\\c\n\xC3\xA9\xF0\x9F\x98\x80");
    u64 u;
    i64 i;
    CHECK(json_get(v, "big")->type == JSON_UINT);
    CHECK(json_get_u64(v, "big", &u) && u == UINT64_MAX);
    CHECK(!json_get_i64(v, "big", &i));
    CHECK(json_get_i64(v, "min", &i) && i == INT64_MIN);
    CHECK(json_get_i64(v, "max", &i) && i == INT64_MAX);
    CHECK(!json_get_u64(v, "min", &u));
    CHECK(json_get(v, "pi")->type == JSON_DOUBLE && json_get(v, "pi")->d == 3.25);
    CHECK(json_get(v, "e")->type == JSON_DOUBLE && json_get(v, "e")->d == 1000.0);
    CHECK(json_len(json_get(v, "list")) == 5);
    CHECK(json_at(json_get(v, "list"), 2)->type == JSON_NULL);
    CHECK(json_get(v, "nul")->str.len == 3);

    /* compact and pretty output both read back to the same compact text */
    char *compact = write_text(v, false);
    CHECK_STR(compact, "{\"name\":\"a\\\"b\\\\c\\n\xC3\xA9\xF0\x9F\x98\x80\",\"big\":18446744073709551615,"
                       "\"min\":-9223372036854775808,\"max\":9223372036854775807,\"pi\":3.25,\"e\":1000.0,"
                       "\"list\":[true,false,null,[],{}],\"nul\":\"x\\u0000y\"}");
    char *pretty = write_text(v, true);
    Json *back = json_parse(pretty, strlen(pretty), "pretty");
    REQUIRE(back != NULL);
    char *again = write_text(back, false);
    CHECK_STR(again, compact);
    free(again);
    free(pretty);
    free(compact);
    json_free(back);
    json_free(v);

    /* the builders, and the exact pretty layout */
    Json *o = json_object();
    json_set(o, "a", json_int(1));
    Json *arr = json_set(o, "b", json_array());
    json_push(arr, json_str("x"));
    json_push(arr, json_double(0.1));
    json_set(o, "a", json_uint(UINT64_MAX)); /* replaces in place */
    json_set(o, "c", json_str(NULL));
    char *p = write_text(o, true);
    CHECK_STR(p, "{\n  \"a\": 18446744073709551615,\n  \"b\": [\n    \"x\",\n    0.1\n  ],\n  \"c\": null\n}");
    free(p);
    json_free(o);

    check_error("{\"a\": 1,\n  \"b\" 2}", "t.json:2:7: expected ':'");
    check_error("[1, 2", "t.json:1:6: expected ',' or ']'");
    check_error("[01]", "t.json:1:4: bad number");
    check_error("{} x", "t.json:1:4: text after the value");
    check_error("\"\\q\"", "t.json:1:3: bad escape");
    return 0;
}

TEST_MAIN(run)
