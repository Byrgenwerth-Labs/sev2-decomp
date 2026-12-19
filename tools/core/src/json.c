/* JSON reader, builders and writer (json.h). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sev2/fs.h"
#include "sev2/json.h"
#include "sev2/vec.h"

/* ---- building -------------------------------------------------------------------------------------------------- */

static Json *json_new(JsonType type) {
    Json *v = xcalloc(1, sizeof *v);
    v->type = type;
    return v;
}

Json *json_null(void) { return json_new(JSON_NULL); }

Json *json_bool(bool b) {
    Json *v = json_new(JSON_BOOL);
    v->b = b;
    return v;
}

Json *json_int(i64 i) {
    Json *v = json_new(JSON_INT);
    v->i = i;
    return v;
}

Json *json_uint(u64 u) {
    if (u <= INT64_MAX) return json_int((i64)u);
    Json *v = json_new(JSON_UINT);
    v->u = u;
    return v;
}

Json *json_double(double d) {
    Json *v = json_new(JSON_DOUBLE);
    v->d = d;
    return v;
}

Json *json_strn(const char *s, size_t len) {
    Json *v = json_new(JSON_STRING);
    v->str.s = xmalloc(len + 1);
    memcpy(v->str.s, s, len);
    v->str.s[len] = 0;
    v->str.len = len;
    return v;
}

Json *json_str(const char *s) { return s ? json_strn(s, strlen(s)) : json_null(); }

Json *json_array(void) { return json_new(JSON_ARRAY); }

Json *json_object(void) { return json_new(JSON_OBJECT); }

Json *json_push(Json *arr, Json *item) {
    vec_reserve_((void **)&arr->arr.items, &arr->arr.cap, arr->arr.len + 1, sizeof *arr->arr.items);
    arr->arr.items[arr->arr.len++] = item;
    return item;
}

Json *json_set(Json *obj, const char *key, Json *value) {
    for (size_t i = 0; i < obj->obj.len; i++) {
        JsonMember *m = &obj->obj.members[i];
        if (strcmp(m->key, key) == 0) {
            json_free(m->value);
            m->value = value;
            return value;
        }
    }
    vec_reserve_((void **)&obj->obj.members, &obj->obj.cap, obj->obj.len + 1, sizeof *obj->obj.members);
    obj->obj.members[obj->obj.len++] = (JsonMember){xstrdup(key), value};
    return value;
}

void json_free(Json *v) {
    if (!v) return;
    switch (v->type) {
    case JSON_STRING: free(v->str.s); break;
    case JSON_ARRAY:
        for (size_t i = 0; i < v->arr.len; i++) json_free(v->arr.items[i]);
        free(v->arr.items);
        break;
    case JSON_OBJECT:
        for (size_t i = 0; i < v->obj.len; i++) {
            free(v->obj.members[i].key);
            json_free(v->obj.members[i].value);
        }
        free(v->obj.members);
        break;
    default: break;
    }
    free(v);
}

/* ---- access ---------------------------------------------------------------------------------------------------- */

Json *json_get(const Json *obj, const char *key) {
    if (!obj || obj->type != JSON_OBJECT) return NULL;
    for (size_t i = 0; i < obj->obj.len; i++)
        if (strcmp(obj->obj.members[i].key, key) == 0) return obj->obj.members[i].value;
    return NULL;
}

Json *json_at(const Json *arr, size_t index) {
    return arr && arr->type == JSON_ARRAY && index < arr->arr.len ? arr->arr.items[index] : NULL;
}

size_t json_len(const Json *v) {
    if (!v) return 0;
    return v->type == JSON_ARRAY ? v->arr.len : v->type == JSON_OBJECT ? v->obj.len : 0;
}

const char *json_get_str(const Json *obj, const char *key) {
    Json *v = json_get(obj, key);
    return v && v->type == JSON_STRING ? v->str.s : NULL;
}

bool json_as_i64(const Json *v, i64 *out) {
    if (!v || v->type != JSON_INT) return false;
    *out = v->i;
    return true;
}

bool json_as_u64(const Json *v, u64 *out) {
    if (!v) return false;
    if (v->type == JSON_UINT) *out = v->u;
    else if (v->type == JSON_INT && v->i >= 0) *out = (u64)v->i;
    else return false;
    return true;
}

bool json_get_i64(const Json *obj, const char *key, i64 *out) { return json_as_i64(json_get(obj, key), out); }

bool json_get_u64(const Json *obj, const char *key, u64 *out) { return json_as_u64(json_get(obj, key), out); }

bool json_get_bool(const Json *obj, const char *key, bool *out) {
    Json *v = json_get(obj, key);
    if (!v || v->type != JSON_BOOL) return false;
    *out = v->b;
    return true;
}

/* ---- reading --------------------------------------------------------------------------------------------------- */

typedef struct {
    const char *p, *start, *end;
    const char *source;
    int depth;
} Parser;

static bool parse_error(const Parser *ps, const char *what) {
    int line = 1, col = 1;
    for (const char *q = ps->start; q < ps->p; q++) {
        if (*q == '\n') {
            line++;
            col = 1;
        } else {
            col++;
        }
    }
    return err_set("%s:%d:%d: %s", ps->source, line, col, what);
}

static void skip_ws(Parser *ps) {
    while (ps->p < ps->end && (*ps->p == ' ' || *ps->p == '\t' || *ps->p == '\n' || *ps->p == '\r')) ps->p++;
}

static bool literal(Parser *ps, const char *word) {
    size_t n = strlen(word);
    if ((size_t)(ps->end - ps->p) < n || memcmp(ps->p, word, n) != 0) return false;
    ps->p += n;
    return true;
}

static int hexval(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static bool read_u16_escape(Parser *ps, u32 *out) {
    if (ps->end - ps->p < 4) return parse_error(ps, "truncated \\u escape");
    u32 v = 0;
    for (int i = 0; i < 4; i++) {
        int d = hexval(ps->p[i]);
        if (d < 0) return parse_error(ps, "bad \\u escape");
        v = v << 4 | (u32)d;
    }
    ps->p += 4;
    *out = v;
    return true;
}

static void put_utf8(StrBuf *sb, u32 cp) {
    char b[4];
    if (cp < 0x80) {
        sb_putc(sb, (char)cp);
    } else if (cp < 0x800) {
        b[0] = (char)(0xC0 | cp >> 6);
        b[1] = (char)(0x80 | (cp & 0x3F));
        sb_append(sb, b, 2);
    } else if (cp < 0x10000) {
        b[0] = (char)(0xE0 | cp >> 12);
        b[1] = (char)(0x80 | (cp >> 6 & 0x3F));
        b[2] = (char)(0x80 | (cp & 0x3F));
        sb_append(sb, b, 3);
    } else {
        b[0] = (char)(0xF0 | cp >> 18);
        b[1] = (char)(0x80 | (cp >> 12 & 0x3F));
        b[2] = (char)(0x80 | (cp >> 6 & 0x3F));
        b[3] = (char)(0x80 | (cp & 0x3F));
        sb_append(sb, b, 4);
    }
}

/* at the opening quote; the decoded bytes go to sb */
static bool parse_string(Parser *ps, StrBuf *sb) {
    ps->p++;
    for (;;) {
        if (ps->p >= ps->end) return parse_error(ps, "unterminated string");
        char c = *ps->p;
        if (c == '"') {
            ps->p++;
            return true;
        }
        if ((unsigned char)c < 0x20) return parse_error(ps, "control character in a string");
        if (c != '\\') {
            const char *run = ps->p;
            while (ps->p < ps->end && *ps->p != '"' && *ps->p != '\\' && (unsigned char)*ps->p >= 0x20) ps->p++;
            sb_append(sb, run, (size_t)(ps->p - run));
            continue;
        }
        if (++ps->p >= ps->end) return parse_error(ps, "unterminated string");
        c = *ps->p++;
        switch (c) {
        case '"': sb_putc(sb, '"'); break;
        case '\\': sb_putc(sb, '\\'); break;
        case '/': sb_putc(sb, '/'); break;
        case 'b': sb_putc(sb, '\b'); break;
        case 'f': sb_putc(sb, '\f'); break;
        case 'n': sb_putc(sb, '\n'); break;
        case 'r': sb_putc(sb, '\r'); break;
        case 't': sb_putc(sb, '\t'); break;
        case 'u': {
            u32 cp;
            if (!read_u16_escape(ps, &cp)) return false;
            if (cp >= 0xD800 && cp < 0xDC00 && ps->end - ps->p >= 6 && ps->p[0] == '\\' && ps->p[1] == 'u') {
                Parser save = *ps;
                u32 lo;
                ps->p += 2;
                if (!read_u16_escape(ps, &lo)) return false;
                if (lo >= 0xDC00 && lo < 0xE000) cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                else *ps = save;
            }
            if (cp >= 0xD800 && cp < 0xE000) cp = 0xFFFD; /* an unpaired surrogate */
            put_utf8(sb, cp);
            break;
        }
        default: ps->p--; return parse_error(ps, "bad escape");
        }
    }
}

static Json *parse_number(Parser *ps) {
    const char *s = ps->p;
    bool neg = false, integer = true;
    if (ps->p < ps->end && *ps->p == '-') {
        neg = true;
        ps->p++;
    }
    const char *digits = ps->p;
    while (ps->p < ps->end && *ps->p >= '0' && *ps->p <= '9') ps->p++;
    if (ps->p == digits || (*digits == '0' && ps->p - digits > 1)) {
        parse_error(ps, "bad number");
        return NULL;
    }
    if (ps->p < ps->end && *ps->p == '.') {
        integer = false;
        const char *frac = ++ps->p;
        while (ps->p < ps->end && *ps->p >= '0' && *ps->p <= '9') ps->p++;
        if (ps->p == frac) {
            parse_error(ps, "bad number");
            return NULL;
        }
    }
    if (ps->p < ps->end && (*ps->p == 'e' || *ps->p == 'E')) {
        integer = false;
        ps->p++;
        if (ps->p < ps->end && (*ps->p == '+' || *ps->p == '-')) ps->p++;
        const char *exp = ps->p;
        while (ps->p < ps->end && *ps->p >= '0' && *ps->p <= '9') ps->p++;
        if (ps->p == exp) {
            parse_error(ps, "bad number");
            return NULL;
        }
    }
    char buf[400];
    size_t n = (size_t)(ps->p - s);
    if (n >= sizeof buf) {
        parse_error(ps, "number too long");
        return NULL;
    }
    memcpy(buf, s, n);
    buf[n] = 0;
    if (integer) {
        /* exact when it fits in i64 (or u64 for a large positive value), else a double */
        u64 mag = 0;
        bool fits = true;
        for (const char *q = digits; q < ps->p; q++) {
            u32 d = (u32)(*q - '0');
            if (mag > (UINT64_MAX - d) / 10) {
                fits = false;
                break;
            }
            mag = mag * 10 + d;
        }
        if (fits && !neg) return json_uint(mag);
        if (fits && mag <= (u64)INT64_MAX + 1) return json_int(mag == (u64)INT64_MAX + 1 ? INT64_MIN : -(i64)mag);
    }
    return json_double(strtod(buf, NULL));
}

static Json *parse_value(Parser *ps);

static Json *parse_array(Parser *ps) {
    Json *arr = json_array();
    ps->p++;
    skip_ws(ps);
    if (ps->p < ps->end && *ps->p == ']') {
        ps->p++;
        return arr;
    }
    for (;;) {
        Json *item = parse_value(ps);
        if (!item) break;
        json_push(arr, item);
        skip_ws(ps);
        if (ps->p < ps->end && *ps->p == ',') {
            ps->p++;
            continue;
        }
        if (ps->p < ps->end && *ps->p == ']') {
            ps->p++;
            return arr;
        }
        parse_error(ps, "expected ',' or ']'");
        break;
    }
    json_free(arr);
    return NULL;
}

static Json *parse_object(Parser *ps) {
    Json *obj = json_object();
    StrBuf key = {0};
    ps->p++;
    skip_ws(ps);
    if (ps->p < ps->end && *ps->p == '}') {
        ps->p++;
        return obj;
    }
    for (;;) {
        skip_ws(ps);
        if (ps->p >= ps->end || *ps->p != '"') {
            parse_error(ps, "expected a member name");
            break;
        }
        sb_clear(&key);
        if (!parse_string(ps, &key)) break;
        skip_ws(ps);
        if (ps->p >= ps->end || *ps->p != ':') {
            parse_error(ps, "expected ':'");
            break;
        }
        ps->p++;
        Json *value = parse_value(ps);
        if (!value) break;
        json_set(obj, sb_cstr(&key), value);
        skip_ws(ps);
        if (ps->p < ps->end && *ps->p == ',') {
            ps->p++;
            continue;
        }
        if (ps->p < ps->end && *ps->p == '}') {
            ps->p++;
            sb_free(&key);
            return obj;
        }
        parse_error(ps, "expected ',' or '}'");
        break;
    }
    sb_free(&key);
    json_free(obj);
    return NULL;
}

static Json *parse_value(Parser *ps) {
    skip_ws(ps);
    if (ps->p >= ps->end) {
        parse_error(ps, "expected a value");
        return NULL;
    }
    if (++ps->depth > 512) {
        parse_error(ps, "nested too deeply");
        return NULL;
    }
    Json *v = NULL;
    char c = *ps->p;
    if (c == '{') {
        v = parse_object(ps);
    } else if (c == '[') {
        v = parse_array(ps);
    } else if (c == '"') {
        StrBuf sb = {0};
        if (parse_string(ps, &sb)) v = json_strn(sb_cstr(&sb), sb.len);
        sb_free(&sb);
    } else if (c == '-' || (c >= '0' && c <= '9')) {
        v = parse_number(ps);
    } else if (literal(ps, "true")) {
        v = json_bool(true);
    } else if (literal(ps, "false")) {
        v = json_bool(false);
    } else if (literal(ps, "null")) {
        v = json_null();
    } else {
        parse_error(ps, "expected a value");
    }
    ps->depth--;
    return v;
}

Json *json_parse(const char *text, size_t len, const char *source) {
    Parser ps = {text, text, text + len, source, 0};
    /* a UTF-8 byte order mark is allowed */
    if (len >= 3 && memcmp(text, "\xEF\xBB\xBF", 3) == 0) ps.p += 3;
    Json *v = parse_value(&ps);
    if (!v) return NULL;
    skip_ws(&ps);
    if (ps.p != ps.end) {
        parse_error(&ps, "text after the value");
        json_free(v);
        return NULL;
    }
    return v;
}

Json *json_load(const char *path) {
    u8 *data;
    size_t size;
    if (!fs_read(path, &data, &size)) return NULL;
    Json *v = json_parse((const char *)data, size, path);
    free(data);
    return v;
}

/* ---- writing --------------------------------------------------------------------------------------------------- */

static void write_string(StrBuf *out, const char *s, size_t len) {
    sb_putc(out, '"');
    size_t run = 0;
    for (size_t i = 0; i < len; i++) {
        unsigned char c = (unsigned char)s[i];
        if (c >= 0x20 && c != '"' && c != '\\') continue;
        sb_append(out, s + run, i - run);
        run = i + 1;
        switch (c) {
        case '"': sb_puts(out, "\\\""); break;
        case '\\': sb_puts(out, "\\\\"); break;
        case '\n': sb_puts(out, "\\n"); break;
        case '\r': sb_puts(out, "\\r"); break;
        case '\t': sb_puts(out, "\\t"); break;
        default: sb_printf(out, "\\u%04x", c); break;
        }
    }
    sb_append(out, s + run, len - run);
    sb_putc(out, '"');
}

static void write_double(StrBuf *out, double d) {
    if (!isfinite(d)) {
        sb_puts(out, "null"); /* JSON has no infinities or NaN */
        return;
    }
    char buf[40];
    if (d == floor(d) && fabs(d) < 1e15) {
        snprintf(buf, sizeof buf, "%.1f", d); /* "1000.0": stays a double when read back */
    } else {
        /* the fewest digits that read back as the same value */
        for (int prec = 1; prec <= 17; prec++) {
            snprintf(buf, sizeof buf, "%.*g", prec, d);
            if (strtod(buf, NULL) == d) break;
        }
    }
    sb_puts(out, buf);
}

static void indent(StrBuf *out, int depth) {
    sb_putc(out, '\n');
    for (int i = 0; i < depth; i++) sb_puts(out, "  ");
}

static void write_value(const Json *v, StrBuf *out, bool pretty, int depth) {
    switch (v->type) {
    case JSON_NULL: sb_puts(out, "null"); break;
    case JSON_BOOL: sb_puts(out, v->b ? "true" : "false"); break;
    case JSON_INT: sb_printf(out, "%lld", (long long)v->i); break;
    case JSON_UINT: sb_printf(out, "%llu", (unsigned long long)v->u); break;
    case JSON_DOUBLE: write_double(out, v->d); break;
    case JSON_STRING: write_string(out, v->str.s, v->str.len); break;
    case JSON_ARRAY:
        sb_putc(out, '[');
        for (size_t i = 0; i < v->arr.len; i++) {
            if (i) sb_putc(out, ',');
            if (pretty) indent(out, depth + 1);
            write_value(v->arr.items[i], out, pretty, depth + 1);
        }
        if (pretty && v->arr.len) indent(out, depth);
        sb_putc(out, ']');
        break;
    case JSON_OBJECT:
        sb_putc(out, '{');
        for (size_t i = 0; i < v->obj.len; i++) {
            if (i) sb_putc(out, ',');
            if (pretty) indent(out, depth + 1);
            write_string(out, v->obj.members[i].key, strlen(v->obj.members[i].key));
            sb_puts(out, pretty ? ": " : ":");
            write_value(v->obj.members[i].value, out, pretty, depth + 1);
        }
        if (pretty && v->obj.len) indent(out, depth);
        sb_putc(out, '}');
        break;
    }
}

void json_write(const Json *v, StrBuf *out, bool pretty) { write_value(v, out, pretty, 0); }

bool json_save(const char *path, const Json *v) {
    StrBuf sb = {0};
    json_write(v, &sb, true);
    sb_putc(&sb, '\n');
    bool ok = fs_write_atomic(path, sb.data, sb.len);
    sb_free(&sb);
    return ok;
}
