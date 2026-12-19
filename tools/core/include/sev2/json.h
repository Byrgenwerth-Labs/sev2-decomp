/* JSON: a parsed tree, builders and a writer.
 *
 * Numbers: an integer literal (no fraction, no exponent) is JSON_INT when it fits in i64, JSON_UINT when it is
 * larger but fits in u64; any other number is JSON_DOUBLE. Strings are UTF-8 with an explicit length (\u0000 is
 * kept). Objects keep their members in insertion order, and the writer prints them in that order, so a file
 * written twice from the same data is byte-identical.
 *
 * Ownership: a value belongs to its parent once pushed or set; json_free frees a tree. */
#pragma once
#include "base.h"
#include "str.h"

typedef enum { JSON_NULL, JSON_BOOL, JSON_INT, JSON_UINT, JSON_DOUBLE, JSON_STRING, JSON_ARRAY, JSON_OBJECT } JsonType;

typedef struct Json Json;
typedef struct {
    char *key;
    Json *value;
} JsonMember;

struct Json {
    JsonType type;
    union {
        bool b;
        i64 i;
        u64 u;
        double d;
        struct {
            char *s;
            size_t len;
        } str;
        struct {
            Json **items;
            size_t len, cap;
        } arr;
        struct {
            JsonMember *members;
            size_t len, cap;
        } obj;
    };
};

/* ---- reading --------------------------------------------------------------------------------------------------
 * Errors name the source and position: "config/local.json:3:12: expected ',' or '}'". */
Json *json_parse(const char *text, size_t len, const char *source);
Json *json_load(const char *path);
void json_free(Json *v);

/* ---- access: NULL / false when the value is absent or of another type ----------------------------------------- */
Json *json_get(const Json *obj, const char *key);
Json *json_at(const Json *arr, size_t index);
size_t json_len(const Json *v);                        /* items of an array, members of an object, else 0 */
const char *json_get_str(const Json *obj, const char *key);
bool json_as_i64(const Json *v, i64 *out);             /* JSON_INT, or JSON_UINT up to INT64_MAX */
bool json_as_u64(const Json *v, u64 *out);             /* JSON_UINT, or a non-negative JSON_INT */
bool json_get_i64(const Json *obj, const char *key, i64 *out);
bool json_get_u64(const Json *obj, const char *key, u64 *out);
bool json_get_bool(const Json *obj, const char *key, bool *out);

/* ---- building -------------------------------------------------------------------------------------------------- */
Json *json_null(void);
Json *json_bool(bool b);
Json *json_int(i64 i);
Json *json_uint(u64 u); /* stored as JSON_INT when it fits */
Json *json_double(double d);
Json *json_str(const char *s); /* NULL gives JSON null */
Json *json_strn(const char *s, size_t len);
Json *json_array(void);
Json *json_object(void);
Json *json_push(Json *arr, Json *item);                /* returns item */
Json *json_set(Json *obj, const char *key, Json *value); /* replaces a member of that key in place; returns value */

/* ---- writing ---------------------------------------------------------------------------------------------------
 * Compact, or pretty: two-space indentation, one member or item per line, "key": value. Non-ASCII text is written
 * as UTF-8; control characters, '"' and '\' are escaped. A double is written with enough digits to read back the
 * same value. */
void json_write(const Json *v, StrBuf *out, bool pretty);
bool json_save(const char *path, const Json *v); /* pretty, with a final newline, written atomically */
