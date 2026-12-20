/* Strings: a string builder and helpers over NUL-terminated UTF-8. Case-insensitive operations fold ASCII letters
 * only (the PDB's paths and names are compared that way). */
#pragma once
#include <stdarg.h>

#include "base.h"
#include "vec.h"

/* ---- string builder: data is NUL-terminated whenever it is not NULL ------------------------------------------- */
typedef struct {
    char *data;
    size_t len, cap;
} StrBuf;

void sb_append(StrBuf *sb, const void *bytes, size_t n);
void sb_puts(StrBuf *sb, const char *s);
void sb_putc(StrBuf *sb, char c);
void sb_printf(StrBuf *sb, const char *fmt, ...);
void sb_vprintf(StrBuf *sb, const char *fmt, va_list ap);
void sb_clear(StrBuf *sb);            /* length 0, storage kept */
const char *sb_cstr(const StrBuf *sb); /* "" for an empty builder */
char *sb_detach(StrBuf *sb);          /* the allocated string (never NULL); the builder is left empty */
void sb_free(StrBuf *sb);

/* ---- comparison ------------------------------------------------------------------------------------------------ */
int str_icmp(const char *a, const char *b);
bool str_ieq(const char *a, const char *b);
bool str_prefix(const char *s, const char *prefix);
bool str_iprefix(const char *s, const char *prefix);
bool str_suffix(const char *s, const char *suffix);
bool str_isuffix(const char *s, const char *suffix);

/* s with a leading `prefix` (compared case-insensitively) replaced by `replacement`, allocated; NULL if s does not
 * start with prefix. Maps the PDB's original paths (`l:\sniperv2\`) to local ones. */
char *str_replace_iprefix(const char *s, const char *prefix, const char *replacement);

/* ---- editing --------------------------------------------------------------------------------------------------- */
void str_lower(char *s);                         /* ASCII letters, in place */
char *str_trim(char *s);                         /* strips spaces, tabs, CR and LF at both ends, in place */
StrList str_split(const char *s, char sep);      /* every field, empty ones included: "a,,b" -> 3 fields */
/* Splits text into lines on CRLF, LF, or bare CR, stripping line terminators ("a\nb\n" -> ["a", "b"]). */
StrList str_split_lines(const char *text, size_t len);

/* ---- numbers and hex -------------------------------------------------------------------------------------------
 * The parsers accept the whole string only (no spaces, no trailing text) and fail on overflow. str_parse_u64 and
 * str_parse_u32 read decimal, or hex after "0x"/"0X"; str_parse_hex reads hex with or without the "0x". */
bool str_parse_u64(const char *s, u64 *out);
bool str_parse_u32(const char *s, u32 *out);
bool str_parse_i64(const char *s, i64 *out); /* decimal with an optional '-' */
bool str_parse_hex(const char *s, u64 *out);

void hex_encode(const void *bytes, size_t n, char *out);       /* lower case; out holds 2n + 1 bytes */
bool hex_decode(const char *hex, void *out, size_t n);         /* exactly 2n hex digits, either case */

/* A GUID as the PDB tools print it: "{56DB671A-A14B-4904-9DA1-2FBFFBD91F46}" (the first three fields are
 * little-endian in the 16 bytes). out holds 39 bytes. */
void guid_format(const u8 guid[16], char out[39]);
