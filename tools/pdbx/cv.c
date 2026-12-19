/* CodeView helpers: the arena, text, numeric leaves, register, calling convention, leaf and symbol names. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pdbx.h"

/* ---- arena ----------------------------------------------------------------------------------------------------- */

struct ArenaBlock {
    ArenaBlock *next;
    char *data;
    size_t used, cap;
};

void *arena_alloc(Arena *a, size_t n) {
    n = (n + 15) & ~(size_t)15;
    ArenaBlock *b = a->head;
    if (!b || b->cap - b->used < n) {
        size_t cap = n > (1u << 20) ? n : (1u << 20);
        b = xmalloc(sizeof *b + 16 + cap);
        b->next = a->head;
        b->data = (char *)(((uintptr_t)(b + 1) + 15) & ~(uintptr_t)15);
        b->used = 0;
        b->cap = cap;
        a->head = b;
    }
    void *p = b->data + b->used;
    b->used += n;
    return p;
}

char *arena_strndup(Arena *a, const char *s, size_t n) {
    char *p = arena_alloc(a, n + 1);
    memcpy(p, s, n);
    p[n] = 0;
    return p;
}

char *arena_strdup(Arena *a, const char *s) { return arena_strndup(a, s, strlen(s)); }

char *arena_printf(Arena *a, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(NULL, 0, fmt, ap);
    va_end(ap);
    char *p = arena_alloc(a, (size_t)n + 1);
    va_start(ap, fmt);
    vsnprintf(p, (size_t)n + 1, fmt, ap);
    va_end(ap);
    return p;
}

void arena_free(Arena *a) {
    for (ArenaBlock *b = a->head, *next; b; b = next) {
        next = b->next;
        free(b);
    }
    a->head = NULL;
}

/* ---- text ------------------------------------------------------------------------------------------------------ */

static bool valid_utf8(const u8 *s) {
    while (*s) {
        if (*s < 0x80) {
            s++;
            continue;
        }
        int n = (*s & 0xE0) == 0xC0 ? 1 : (*s & 0xF0) == 0xE0 ? 2 : (*s & 0xF8) == 0xF0 ? 3 : -1;
        if (n < 0 || (*s & 0xFE) == 0xC0) return false;
        for (int i = 1; i <= n; i++)
            if ((s[i] & 0xC0) != 0x80) return false;
        s += n + 1;
    }
    return true;
}

/* Windows-1252's 0x80..0x9F; the rest of the high half is Latin-1. */
static const u16 CP1252_HIGH[32] = {0x20AC, 0xFFFD, 0x201A, 0x0192, 0x201E, 0x2026, 0x2020, 0x2021,
                                    0x02C6, 0x2030, 0x0160, 0x2039, 0x0152, 0xFFFD, 0x017D, 0xFFFD,
                                    0xFFFD, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022, 0x2013, 0x2014,
                                    0x02DC, 0x2122, 0x0161, 0x203A, 0x0153, 0xFFFD, 0x017E, 0x0178};

const char *text_utf8(Arena *a, const char *s) {
    const u8 *u = (const u8 *)s;
    bool ascii = true;
    for (const u8 *q = u; *q; q++)
        if (*q >= 0x80) {
            ascii = false;
            break;
        }
    if (ascii || valid_utf8(u)) return s;
    StrBuf sb = {0};
    for (; *u; u++) {
        u32 c = *u < 0x80 ? *u : *u < 0xA0 ? CP1252_HIGH[*u - 0x80] : *u;
        if (c < 0x80) {
            sb_putc(&sb, (char)c);
        } else if (c < 0x800) {
            sb_putc(&sb, (char)(0xC0 | c >> 6));
            sb_putc(&sb, (char)(0x80 | (c & 0x3F)));
        } else {
            sb_putc(&sb, (char)(0xE0 | c >> 12));
            sb_putc(&sb, (char)(0x80 | (c >> 6 & 0x3F)));
            sb_putc(&sb, (char)(0x80 | (c & 0x3F)));
        }
    }
    char *out = arena_strdup(a, sb_cstr(&sb));
    sb_free(&sb);
    return out;
}

/* ---- reader ---------------------------------------------------------------------------------------------------- */

const char *rd_str(Rd *r) {
    if (r->bad) return "";
    const u8 *z = memchr(r->p + r->pos, 0, r->size - r->pos);
    if (!z) {
        r->bad = true;
        r->pos = r->size;
        return "";
    }
    const char *s = (const char *)r->p + r->pos;
    r->pos = (u32)(z - r->p) + 1;
    return s;
}

static u64 rd_u64(Rd *r) {
    u64 lo = rd_u32(r);
    return lo | (u64)rd_u32(r) << 32;
}

bool rd_num(Rd *r, CvNum *n) {
    memset(n, 0, sizeof *n);
    u16 leaf = rd_u16(r);
    if (r->bad) return false;
    n->integer = true;
    if (leaf < 0x8000) {
        n->u = leaf;
        n->i = leaf;
        return true;
    }
    n->leaf = leaf;
    switch (leaf) {
    case 0x8000: n->i = (i8)rd_u8(r), n->is_signed = true; break;   /* LF_CHAR */
    case 0x8001: n->i = (i16)rd_u16(r), n->is_signed = true; break; /* LF_SHORT */
    case 0x8002: n->u = rd_u16(r); break;                           /* LF_USHORT */
    case 0x8003: n->i = (i32)rd_u32(r), n->is_signed = true; break; /* LF_LONG */
    case 0x8004: n->u = rd_u32(r); break;                           /* LF_ULONG */
    case 0x8009: n->i = (i64)rd_u64(r), n->is_signed = true; break; /* LF_QUADWORD */
    case 0x800A: n->u = rd_u64(r); break;                           /* LF_UQUADWORD */
    case 0x8005: {                                                  /* LF_REAL32 */
        u32 bits = rd_u32(r);
        float f;
        memcpy(&f, &bits, 4);
        n->d = f;
        n->integer = false;
        break;
    }
    case 0x8006: { /* LF_REAL64 */
        u64 bits = rd_u64(r);
        memcpy(&n->d, &bits, 8);
        n->integer = false;
        break;
    }
    case 0x8007: rd_skip(r, 10), n->integer = false; break; /* LF_REAL80 */
    case 0x8008: rd_skip(r, 16), n->integer = false; break; /* LF_REAL128 */
    case 0x800B: rd_skip(r, 6), n->integer = false; break;  /* LF_REAL48 */
    case 0x800C: rd_skip(r, 8), n->integer = false; break;  /* LF_COMPLEX32 */
    case 0x800D: rd_skip(r, 16), n->integer = false; break; /* LF_COMPLEX64 */
    case 0x800E: rd_skip(r, 20), n->integer = false; break; /* LF_COMPLEX80 */
    case 0x800F: rd_skip(r, 32), n->integer = false; break; /* LF_COMPLEX128 */
    case 0x8010: rd_skip(r, rd_u16(r)), n->integer = false; break; /* LF_VARSTRING */
    case 0x8017:                                                   /* LF_OCTWORD */
    case 0x8018:                                                   /* LF_UOCTWORD */
    case 0x8019: rd_skip(r, 16), n->integer = false; break;        /* LF_DECIMAL */
    case 0x801A: rd_skip(r, 8), n->integer = false; break;         /* LF_DATE */
    case 0x801B: rd_str(r), n->integer = false; break;             /* LF_UTF8STRING */
    case 0x801C: rd_skip(r, 2), n->integer = false; break;         /* LF_REAL16 */
    default: r->bad = true; return false;
    }
    if (n->is_signed) n->u = (u64)n->i;
    else n->i = (i64)n->u;
    return !r->bad;
}

u64 cvnum_u64(const CvNum *n) { return n->integer ? n->u : 0; }

void cvnum_print(StrBuf *sb, const CvNum *n) {
    if (n->integer) {
        if (n->is_signed) sb_printf(sb, "%lld", (long long)n->i);
        else sb_printf(sb, "%llu", (unsigned long long)n->u);
    } else if (n->leaf == 0x8005 || n->leaf == 0x8006) {
        sb_printf(sb, "%.17g", n->d);
    } else {
        sb_printf(sb, "<leaf 0x%04X>", n->leaf);
    }
}

/* ---- names ----------------------------------------------------------------------------------------------------- */

const char *cv_reg_name(u16 reg) {
    static const char *const REGS[] = {
        "none", "al",  "cl",  "dl",  "bl", "ah", "ch", "dh", "bh",  "ax",     "cx",  "dx",     "bx", "sp", "bp",
        "si",   "di",  "eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi", "es",  "cs",    "ss", "ds", "fs",
        "gs",   "ip",  "flags", "eip", "eflags"};
    static char buf[16];
    if (reg < COUNTOF(REGS)) return REGS[reg];
    if (reg >= 128 && reg <= 135) return snprintf(buf, sizeof buf, "st%u", reg - 128), buf;
    if (reg >= 146 && reg <= 153) return snprintf(buf, sizeof buf, "mm%u", reg - 146), buf;
    if (reg >= 154 && reg <= 161) return snprintf(buf, sizeof buf, "xmm%u", reg - 154), buf;
    snprintf(buf, sizeof buf, "reg%u", reg);
    return buf;
}

const char *cv_callconv(u8 cc) {
    switch (cc) {
    case 0x00: return "__cdecl";
    case 0x01: return "__far __cdecl";
    case 0x02: return "__pascal";
    case 0x03: return "__far __pascal";
    case 0x04: return "__fastcall";
    case 0x05: return "__far __fastcall";
    case 0x07: return "__stdcall";
    case 0x08: return "__far __stdcall";
    case 0x09: return "__syscall";
    case 0x0A: return "__far __syscall";
    case 0x0B: return "__thiscall";
    case 0x0D: return "__generic";
    case 0x16: return "__clrcall";
    case 0x17: return "__inline";
    case 0x18: return "__vectorcall";
    default: return NULL;
    }
}

const char *cv_language(u32 lang) {
    static const char *const LANGS[] = {"c",   "c++",    "fortran", "masm", "pascal", "basic", "cobol",
                                        "link", "cvtres", "cvtpgd",  "c#",   "vb",     "ilasm", "java",
                                        "jscript", "msil", "hlsl"};
    return lang < COUNTOF(LANGS) ? LANGS[lang] : NULL;
}

typedef struct {
    u16 leaf;
    const char *name;
} LeafName;

static const LeafName LEAVES[] = {
    {0x000A, "vtshape"},      {0x000E, "label"},        {0x000F, "null"},          {0x0014, "endprecomp"},
    {0x1001, "modifier"},     {0x1002, "pointer"},      {0x1008, "procedure"},     {0x1009, "mfunction"},
    {0x100A, "cobol0"},       {0x100B, "barray"},       {0x100D, "vftpath"},       {0x100F, "oem"},
    {0x1011, "oem2"},         {0x1200, "skip"},         {0x1201, "arglist"},       {0x1203, "fieldlist"},
    {0x1204, "derived"},      {0x1205, "bitfield"},     {0x1206, "methodlist"},    {0x1207, "dimconu"},
    {0x1208, "dimconlu"},     {0x1209, "dimvaru"},      {0x120A, "dimvarlu"},      {0x1400, "bclass"},
    {0x1401, "vbclass"},      {0x1402, "ivbclass"},     {0x1404, "index"},         {0x1409, "vfunctab"},
    {0x140A, "friendcls"},    {0x140C, "vfuncoff"},     {0x1501, "typeserver"},    {0x1502, "enumerate"},
    {0x1503, "array"},        {0x1504, "class"},        {0x1505, "structure"},     {0x1506, "union"},
    {0x1507, "enum"},         {0x1508, "dimarray"},     {0x1509, "precomp"},       {0x150A, "alias"},
    {0x150B, "defarg"},       {0x150C, "friendfcn"},    {0x150D, "member"},        {0x150E, "stmember"},
    {0x150F, "method"},       {0x1510, "nesttype"},     {0x1511, "onemethod"},     {0x1512, "nesttypeex"},
    {0x1513, "membermodify"}, {0x1514, "managed"},      {0x1515, "typeserver2"},   {0x1516, "strided_array"},
    {0x1517, "hlsl"},         {0x1518, "modifier_ex"},  {0x1519, "interface"},     {0x151A, "binterface"},
    {0x151B, "vector"},       {0x151C, "matrix"},       {0x151D, "vftable"},       {0x1601, "func_id"},
    {0x1602, "mfunc_id"},     {0x1603, "buildinfo"},    {0x1604, "substr_list"},   {0x1605, "string_id"},
    {0x1606, "udt_src_line"}, {0x1607, "udt_mod_src_line"},
};

const char *cv_leaf_name(u16 leaf) {
    for (size_t i = 0; i < COUNTOF(LEAVES); i++)
        if (LEAVES[i].leaf == leaf) return LEAVES[i].name;
    return NULL;
}

static const LeafName SYMS[] = {
    {0x0001, "S_COMPILE"},     {0x0006, "S_END"},          {0x000D, "S_RETURN"},      {0x0207, "S_LABEL32_16t"},
    {0x1012, "S_FRAMEPROC"},   {0x1019, "S_ANNOTATION"},   {0x1101, "S_OBJNAME"},     {0x1102, "S_THUNK32"},
    {0x1103, "S_BLOCK32"},     {0x1104, "S_WITH32"},       {0x1105, "S_LABEL32"},     {0x1106, "S_REGISTER"},
    {0x1107, "S_CONSTANT"},    {0x1108, "S_UDT"},          {0x1109, "S_COBOLUDT"},    {0x110A, "S_MANYREG"},
    {0x110B, "S_BPREL32"},     {0x110C, "S_LDATA32"},      {0x110D, "S_GDATA32"},     {0x110E, "S_PUB32"},
    {0x110F, "S_LPROC32"},     {0x1110, "S_GPROC32"},      {0x1111, "S_REGREL32"},    {0x1112, "S_LTHREAD32"},
    {0x1113, "S_GTHREAD32"},   {0x1116, "S_COMPILE2"},     {0x1117, "S_MANYREG2"},    {0x111A, "S_LOCALSLOT"},
    {0x111B, "S_PARAMSLOT"},   {0x1124, "S_UNAMESPACE"},   {0x1125, "S_PROCREF"},     {0x1126, "S_DATAREF"},
    {0x1127, "S_LPROCREF"},    {0x1128, "S_ANNOTATIONREF"}, {0x1129, "S_TOKENREF"},   {0x112A, "S_GMANPROC"},
    {0x112B, "S_LMANPROC"},    {0x112C, "S_TRAMPOLINE"},   {0x112D, "S_MANCONSTANT"}, {0x1132, "S_SEPCODE"},
    {0x1136, "S_SECTION"},     {0x1137, "S_COFFGROUP"},    {0x1138, "S_EXPORT"},      {0x1139, "S_CALLSITEINFO"},
    {0x113A, "S_FRAMECOOKIE"}, {0x113B, "S_DISCARDED"},    {0x113C, "S_COMPILE3"},    {0x113D, "S_ENVBLOCK"},
    {0x113E, "S_LOCAL"},       {0x113F, "S_DEFRANGE"},     {0x1140, "S_DEFRANGE_SUBFIELD"},
    {0x1141, "S_DEFRANGE_REGISTER"}, {0x1142, "S_DEFRANGE_FRAMEPOINTER_REL"},
    {0x1143, "S_DEFRANGE_SUBFIELD_REGISTER"}, {0x1144, "S_DEFRANGE_FRAMEPOINTER_REL_FULL_SCOPE"},
    {0x1145, "S_DEFRANGE_REGISTER_REL"}, {0x1146, "S_LPROC32_ID"}, {0x1147, "S_GPROC32_ID"},
    {0x114C, "S_BUILDINFO"},   {0x114D, "S_INLINESITE"},   {0x114E, "S_INLINESITE_END"}, {0x114F, "S_PROC_ID_END"},
    {0x1153, "S_FILESTATIC"},  {0x115A, "S_CALLEES"},      {0x115B, "S_CALLERS"},     {0x115C, "S_POGODATA"},
    {0x115D, "S_INLINESITE2"}, {0x115E, "S_HEAPALLOCSITE"},
};

const char *cv_sym_name(u16 type) {
    for (size_t i = 0; i < COUNTOF(SYMS); i++)
        if (SYMS[i].leaf == type) return SYMS[i].name;
    return NULL;
}

void cv_attr_text(StrBuf *sb, u16 attr) {
    static const char *const ACCESS[] = {"", "private", "protected", "public"};
    static const char *const MPROP[] = {"",       "virtual",      "static",       "friend",
                                        "virtual intro", "virtual pure", "virtual intro pure", "mprop7"};
    size_t start = sb->len;
#define WORD(w)                                                                                                   \
    do {                                                                                                          \
        if (sb->len > start) sb_putc(sb, ' ');                                                                    \
        sb_puts(sb, (w));                                                                                         \
    } while (0)
    if (attr & 3) WORD(ACCESS[attr & 3]);
    if (attr >> 2 & 7) WORD(MPROP[attr >> 2 & 7]);
    if (attr & 0x20) WORD("pseudo");
    if (attr & 0x40) WORD("noinherit");
    if (attr & 0x80) WORD("noconstruct");
    if (attr & 0x100) WORD("compgen");
    if (attr & 0x200) WORD("sealed");
#undef WORD
}

/* ---- matching names --------------------------------------------------------------------------------------------- */

static char fold(char c) { return c >= 'A' && c <= 'Z' ? (char)(c - 'A' + 'a') : c; }

static bool glob_at(const char *p, const char *s) {
    for (; *p; p++, s++) {
        if (*p == '*') {
            while (p[1] == '*') p++;
            if (!p[1]) return true;
            for (; *s; s++)
                if (glob_at(p + 1, s)) return true;
            return false;
        }
        if (!*s) return false;
        if (*p != '?' && fold(*p) != fold(*s)) return false;
    }
    return !*s;
}

bool name_matches(const char *pattern, const char *s) {
    if (strpbrk(pattern, "*?")) return glob_at(pattern, s);
    size_t n = strlen(pattern);
    for (; *s; s++) {
        size_t i = 0;
        while (i < n && s[i] && fold(s[i]) == fold(pattern[i])) i++;
        if (i == n) return true;
    }
    return n == 0;
}
