/* The string builder and string helpers (str.h). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sev2/str.h"

/* ---- string builder -------------------------------------------------------------------------------------------- */

static void sb_reserve(StrBuf *sb, size_t extra) {
    size_t need = sb->len + extra + 1;
    if (need <= sb->cap) return;
    size_t cap = sb->cap ? sb->cap : 64;
    while (cap < need) cap *= 2;
    sb->data = xrealloc(sb->data, cap);
    sb->cap = cap;
}

void sb_append(StrBuf *sb, const void *bytes, size_t n) {
    sb_reserve(sb, n);
    memcpy(sb->data + sb->len, bytes, n);
    sb->len += n;
    sb->data[sb->len] = 0;
}

void sb_puts(StrBuf *sb, const char *s) { sb_append(sb, s, strlen(s)); }

void sb_putc(StrBuf *sb, char c) { sb_append(sb, &c, 1); }

void sb_vprintf(StrBuf *sb, const char *fmt, va_list ap) {
    va_list ap2;
    va_copy(ap2, ap);
    int n = vsnprintf(NULL, 0, fmt, ap2);
    va_end(ap2);
    if (n <= 0) return;
    sb_reserve(sb, (size_t)n);
    vsnprintf(sb->data + sb->len, (size_t)n + 1, fmt, ap);
    sb->len += (size_t)n;
}

void sb_printf(StrBuf *sb, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    sb_vprintf(sb, fmt, ap);
    va_end(ap);
}

void sb_clear(StrBuf *sb) {
    sb->len = 0;
    if (sb->data) sb->data[0] = 0;
}

const char *sb_cstr(const StrBuf *sb) { return sb->data ? sb->data : ""; }

char *sb_detach(StrBuf *sb) {
    char *s = sb->data ? sb->data : xstrdup("");
    sb->data = NULL;
    sb->len = sb->cap = 0;
    return s;
}

void sb_free(StrBuf *sb) {
    free(sb->data);
    sb->data = NULL;
    sb->len = sb->cap = 0;
}

/* ---- comparison ------------------------------------------------------------------------------------------------ */

static int lower(int c) { return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c; }

int str_icmp(const char *a, const char *b) {
    for (;; a++, b++) {
        int ca = lower((unsigned char)*a), cb = lower((unsigned char)*b);
        if (ca != cb || !ca) return ca - cb;
    }
}

bool str_ieq(const char *a, const char *b) { return str_icmp(a, b) == 0; }

bool str_prefix(const char *s, const char *prefix) { return strncmp(s, prefix, strlen(prefix)) == 0; }

bool str_iprefix(const char *s, const char *prefix) {
    for (; *prefix; s++, prefix++)
        if (lower((unsigned char)*s) != lower((unsigned char)*prefix)) return false;
    return true;
}

bool str_suffix(const char *s, const char *suffix) {
    size_t n = strlen(s), m = strlen(suffix);
    return m <= n && memcmp(s + n - m, suffix, m) == 0;
}

bool str_isuffix(const char *s, const char *suffix) {
    size_t n = strlen(s), m = strlen(suffix);
    return m <= n && str_ieq(s + n - m, suffix);
}

char *str_replace_iprefix(const char *s, const char *prefix, const char *replacement) {
    if (!str_iprefix(s, prefix)) return NULL;
    return xprintf("%s%s", replacement, s + strlen(prefix));
}

/* ---- editing --------------------------------------------------------------------------------------------------- */

void str_lower(char *s) {
    for (; *s; s++) *s = (char)lower((unsigned char)*s);
}

static bool is_space(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }

char *str_trim(char *s) {
    while (is_space(*s)) s++;
    size_t n = strlen(s);
    while (n && is_space(s[n - 1])) n--;
    s[n] = 0;
    return s;
}

StrList str_split(const char *s, char sep) {
    StrList out = {0};
    for (;;) {
        const char *end = strchr(s, sep);
        if (!end) {
            vec_push(&out, xstrdup(s));
            return out;
        }
        vec_push(&out, xstrndup(s, (size_t)(end - s)));
        s = end + 1;
    }
}

StrList str_split_lines(const char *text, size_t len) {
    StrList out = {0};
    const char *p = text, *end = text + len;
    while (p < end) {
        const char *q = p;
        while (q < end && *q != '\n' && *q != '\r') q++;
        const char *le = q;
        while (le > p && le[-1] == '\r') le--;
        vec_push(&out, xstrndup(p, (size_t)(le - p)));
        if (q < end) {
            if (*q == '\r' && q + 1 < end && q[1] == '\n') q += 2;
            else q++;
        }
        p = q;
    }
    return out;
}

/* ---- numbers and hex ------------------------------------------------------------------------------------------- */

static int hex_digit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static bool parse_digits(const char *s, unsigned base, u64 *out) {
    if (!*s) return false;
    u64 v = 0;
    for (; *s; s++) {
        int d = hex_digit(*s);
        if (d < 0 || (unsigned)d >= base) return false;
        if (v > (UINT64_MAX - (unsigned)d) / base) return false;
        v = v * base + (unsigned)d;
    }
    *out = v;
    return true;
}

bool str_parse_hex(const char *s, u64 *out) {
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) s += 2;
    return parse_digits(s, 16, out);
}

bool str_parse_u64(const char *s, u64 *out) {
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) return parse_digits(s + 2, 16, out);
    return parse_digits(s, 10, out);
}

bool str_parse_u32(const char *s, u32 *out) {
    u64 v;
    if (!str_parse_u64(s, &v) || v > UINT32_MAX) return false;
    *out = (u32)v;
    return true;
}

bool str_parse_i64(const char *s, i64 *out) {
    bool neg = *s == '-';
    u64 v;
    if (!parse_digits(s + neg, 10, &v)) return false;
    if (neg) {
        if (v > (u64)INT64_MAX + 1) return false;
        *out = v == (u64)INT64_MAX + 1 ? INT64_MIN : -(i64)v;
    } else {
        if (v > INT64_MAX) return false;
        *out = (i64)v;
    }
    return true;
}

void hex_encode(const void *bytes, size_t n, char *out) {
    static const char digits[] = "0123456789abcdef";
    const u8 *p = bytes;
    for (size_t i = 0; i < n; i++) {
        out[2 * i] = digits[p[i] >> 4];
        out[2 * i + 1] = digits[p[i] & 15];
    }
    out[2 * n] = 0;
}

bool hex_decode(const char *hex, void *out, size_t n) {
    u8 *p = out;
    for (size_t i = 0; i < n; i++) {
        int hi = hex_digit(hex[2 * i]);
        int lo = hi < 0 ? -1 : hex_digit(hex[2 * i + 1]);
        if (lo < 0) return false;
        p[i] = (u8)(hi << 4 | lo);
    }
    return hex[2 * n] == 0;
}

void guid_format(const u8 g[16], char out[39]) {
    snprintf(out, 39, "{%02X%02X%02X%02X-%02X%02X-%02X%02X-%02X%02X-%02X%02X%02X%02X%02X%02X}", g[3], g[2], g[1],
             g[0], g[5], g[4], g[7], g[6], g[8], g[9], g[10], g[11], g[12], g[13], g[14], g[15]);
}
