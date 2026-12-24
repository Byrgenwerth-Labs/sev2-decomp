/* pdbx: the type printer on a type stream built in memory, and the tables extracted from the x86 pdbx fixture
 * (fixture/pdbx_fixture.cpp; argv[1]: the fixture folder, argv[2]: a scratch folder for the tables). The fixture
 * part is skipped where the x86 tools did not build it. */
#include <stdlib.h>

#include "pdbx.h"
#include "rules.h"
#include "sev2/fs.h"
#include "test.h"

/* ---- a type stream in memory ------------------------------------------------------------------------------------ */

typedef struct {
    StrBuf b;
    u32 ti;    /* the next type index */
    u32 start; /* the open record */
} Types;

static void p16(StrBuf *b, u32 v) {
    u8 x[2] = {(u8)v, (u8)(v >> 8)};
    sb_append(b, x, 2);
}

static void p32(StrBuf *b, u32 v) {
    u8 x[4] = {(u8)v, (u8)(v >> 8), (u8)(v >> 16), (u8)(v >> 24)};
    sb_append(b, x, 4);
}

static void pstr(StrBuf *b, const char *s) { sb_append(b, s, strlen(s) + 1); }

/* LF_PAD bytes to a multiple of 4, as the compiler writes them inside field lists and at record ends */
static void pad(StrBuf *b) {
    while (b->len % 4) sb_putc(b, (char)(0xF0 | (4 - b->len % 4)));
}

static void begin(Types *t, u32 leaf) {
    t->start = (u32)t->b.len;
    p16(&t->b, 0);
    p16(&t->b, leaf);
}

static u32 end(Types *t) {
    pad(&t->b);
    u32 len = (u32)t->b.len - t->start - 2;
    t->b.data[t->start] = (char)len;
    t->b.data[t->start + 1] = (char)(len >> 8);
    return t->ti++;
}

static void check_decl(Tpi *tpi, u32 ti, const char *name, const char *want) {
    char *d = tpi_decl(tpi, ti, name);
    CHECK_STR(d, want);
    free(d);
}

static int test_printer(void) {
    Types t = {{0}, 0x1000, 0};
    /* the header: version, header size, ti_min, ti_max (patched), record bytes (patched), hash fields */
    p32(&t.b, 20040203);
    p32(&t.b, 56);
    p32(&t.b, 0x1000);
    p32(&t.b, 0);
    p32(&t.b, 0);
    for (int i = 0; i < 9; i++) p32(&t.b, 0);

    begin(&t, 0x1001); /* 0x1000 const char */
    p32(&t.b, 0x0070), p16(&t.b, 1);
    u32 const_char = end(&t);
    begin(&t, 0x1002); /* 0x1001 const char * */
    p32(&t.b, const_char), p32(&t.b, 0x0A | 4 << 13);
    u32 pconst_char = end(&t);
    begin(&t, 0x1001); /* 0x1002 const char *const */
    p32(&t.b, pconst_char), p16(&t.b, 1);
    u32 cpconst_char = end(&t);
    begin(&t, 0x1201); /* 0x1003 (int, const char *) */
    p32(&t.b, 2), p32(&t.b, 0x0074), p32(&t.b, pconst_char);
    u32 args2 = end(&t);
    begin(&t, 0x1008); /* 0x1004 void __cdecl(int, const char *) */
    p32(&t.b, 0x0003), sb_putc(&t.b, 0x00), sb_putc(&t.b, 0), p16(&t.b, 2), p32(&t.b, args2);
    u32 proc = end(&t);
    begin(&t, 0x1002); /* 0x1005 void (__cdecl *)(int, const char *) */
    p32(&t.b, proc), p32(&t.b, 0x0A | 4 << 13);
    u32 pproc = end(&t);
    begin(&t, 0x1503); /* 0x1006 int [4] */
    p32(&t.b, 0x0074), p32(&t.b, 0x0022), p16(&t.b, 16), pstr(&t.b, "");
    u32 arr = end(&t);
    begin(&t, 0x1002); /* 0x1007 int (*)[4] */
    p32(&t.b, arr), p32(&t.b, 0x0A | 4 << 13);
    u32 parr = end(&t);
    begin(&t, 0x1505); /* 0x1008 struct Foo, a forward reference */
    p16(&t.b, 0), p16(&t.b, 0x0280), p32(&t.b, 0), p32(&t.b, 0), p32(&t.b, 0), p16(&t.b, 0), pstr(&t.b, "Foo"),
        pstr(&t.b, ".?AUFoo@@");
    u32 foo_fwd = end(&t);
    begin(&t, 0x1002); /* 0x1009 Foo & */
    p32(&t.b, foo_fwd), p32(&t.b, 0x0A | 1 << 5 | 4 << 13);
    u32 rfoo = end(&t);
    begin(&t, 0x1001); /* 0x100A const Foo */
    p32(&t.b, foo_fwd), p16(&t.b, 1);
    u32 cfoo = end(&t);
    begin(&t, 0x1002); /* 0x100B const Foo *: `this` of a const member function */
    p32(&t.b, cfoo), p32(&t.b, 0x0A | 4 << 13);
    u32 this_ti = end(&t);
    begin(&t, 0x1201); /* 0x100C () */
    p32(&t.b, 0);
    u32 args0 = end(&t);
    begin(&t, 0x1009); /* 0x100D bool __thiscall() const */
    p32(&t.b, 0x0030), p32(&t.b, foo_fwd), p32(&t.b, this_ti), sb_putc(&t.b, 0x0B), sb_putc(&t.b, 0), p16(&t.b, 0),
        p32(&t.b, args0), p32(&t.b, 0);
    u32 mfunc = end(&t);
    begin(&t, 0x1002); /* 0x100E bool (__thiscall Foo::*)() const */
    p32(&t.b, mfunc), p32(&t.b, 0x0A | 3 << 5 | 4 << 13), p32(&t.b, foo_fwd), p16(&t.b, 3);
    u32 pmf = end(&t);
    begin(&t, 0x1205); /* 0x100F unsigned int : 3 at bit 5 */
    p32(&t.b, 0x0075), sb_putc(&t.b, 3), sb_putc(&t.b, 5);
    u32 bits = end(&t);
    begin(&t, 0x1203); /* 0x1010 the field list: two members and an introducing virtual */
    p16(&t.b, 0x150D), p16(&t.b, 3), p32(&t.b, 0x0074), p16(&t.b, 4), pstr(&t.b, "m_i");
    pad(&t.b);
    p16(&t.b, 0x150D), p16(&t.b, 3), p32(&t.b, bits), p16(&t.b, 8), pstr(&t.b, "m_uBits");
    pad(&t.b);
    p16(&t.b, 0x1511), p16(&t.b, 3 | 4 << 2), p32(&t.b, mfunc), p32(&t.b, 0), pstr(&t.b, "IsOk");
    u32 fields = end(&t);
    begin(&t, 0x1505); /* 0x1011 struct Foo, complete: 12 bytes */
    p16(&t.b, 3), p16(&t.b, 0x0200), p32(&t.b, fields), p32(&t.b, 0), p32(&t.b, 0), p16(&t.b, 12), pstr(&t.b, "Foo"),
        pstr(&t.b, ".?AUFoo@@");
    u32 foo = end(&t);

    /* patch ti_max and the record bytes */
    u32 ti_max = t.ti, records = (u32)t.b.len - 56;
    memcpy(t.b.data + 12, &ti_max, 4);
    memcpy(t.b.data + 16, &records, 4);
    Tpi tpi;
    u8 *data = xmalloc(t.b.len);
    memcpy(data, t.b.data, t.b.len);
    REQUIRE(tpi_load(&tpi, data, (u32)t.b.len, "memory"));
    sb_free(&t.b);

    CHECK_STR(tpi_name(&tpi, 0x0074), "int");
    CHECK_STR(tpi_name(&tpi, 0x0020), "unsigned char");
    CHECK_STR(tpi_name(&tpi, 0x0013), "__int64");
    CHECK_STR(tpi_name(&tpi, 0x0071), "wchar_t");
    CHECK_STR(tpi_name(&tpi, 0x0030), "bool");
    CHECK_STR(tpi_name(&tpi, 0x0040), "float");
    CHECK_STR(tpi_name(&tpi, 0x0008), "HRESULT");
    CHECK_STR(tpi_name(&tpi, 0x0470), "char *");
    CHECK_STR(tpi_name(&tpi, 0x0403), "void *");
    CHECK_STR(tpi_name(&tpi, cpconst_char), "const char *const");
    CHECK_STR(tpi_name(&tpi, proc), "void __cdecl(int, const char *)");
    CHECK_STR(tpi_name(&tpi, pproc), "void (__cdecl *)(int, const char *)");
    CHECK_STR(tpi_name(&tpi, arr), "int [4]");
    CHECK_STR(tpi_name(&tpi, parr), "int (*)[4]");
    CHECK_STR(tpi_name(&tpi, rfoo), "Foo &");
    CHECK_STR(tpi_name(&tpi, mfunc), "bool __thiscall() const");
    CHECK_STR(tpi_name(&tpi, pmf), "bool (__thiscall Foo::*)() const");
    CHECK_STR(tpi_name(&tpi, bits), "unsigned int : 3");
    check_decl(&tpi, pproc, "pfn", "void (__cdecl *pfn)(int, const char *)");
    check_decl(&tpi, parr, "p", "int (*p)[4]");
    check_decl(&tpi, arr, "a", "int a[4]");
    check_decl(&tpi, cpconst_char, "s", "const char *const s");
    check_decl(&tpi, pmf, "pmf", "bool (__thiscall Foo::*pmf)() const");
    check_decl(&tpi, bits, "b", "unsigned int b : 3");
    check_decl(&tpi, proc, "Foo::Run", "void __cdecl Foo::Run(int, const char *)");
    CHECK_U64(tpi_complete(&tpi, foo_fwd), foo);
    CHECK_U64(tpi_size(&tpi, foo_fwd), 12);
    CHECK_U64(tpi_size(&tpi, rfoo), 4);
    CHECK_U64(tpi_size(&tpi, arr), 16);
    CHECK(tpi_is_fwdref(&tpi, foo_fwd) && !tpi_is_fwdref(&tpi, foo));
    TpiProc tp;
    REQUIRE(tpi_proc(&tpi, mfunc, &tp));
    CHECK(tp.member && tp.cc == 0x0B && tpi_this_const(&tpi, &tp));
    CHECK_STR(cv_callconv(tp.cc), "__thiscall");
    CHECK_U64(tpi.nbad, 0);
    /* a reference to a missing record prints, and counts as bad */
    CHECK_STR(tpi_name(&tpi, 0x5000), "<type 0x5000>");
    CHECK_U64(tpi.nbad, 1);
    tpi_free(&tpi);
    return 0;
}

/* ---- the fixture's tables --------------------------------------------------------------------------------------- */

/* the row where column `key` is `value`, or -1 */
static i64 row(const Tsv *t, const char *key, const char *value) {
    int c = tsv_col(t, key);
    for (size_t r = 0; c >= 0 && r < t->nrows; r++)
        if (strcmp(tsv_cell(t, r, (size_t)c), value) == 0) return (i64)r;
    return -1;
}

static const char *cell(const Tsv *t, i64 r, const char *column) {
    int c = tsv_col(t, column);
    if (r < 0 || c < 0) return "(missing)";
    return tsv_cell(t, (size_t)r, (size_t)c);
}

/* the row of a member of owner, or of a function's local */
static i64 row2(const Tsv *t, const char *k1, const char *v1, const char *k2, const char *v2) {
    int c1 = tsv_col(t, k1), c2 = tsv_col(t, k2);
    for (size_t r = 0; c1 >= 0 && c2 >= 0 && r < t->nrows; r++)
        if (strcmp(tsv_cell(t, r, (size_t)c1), v1) == 0 && strcmp(tsv_cell(t, r, (size_t)c2), v2) == 0) return (i64)r;
    return -1;
}

/* line n (1-based) of a draft */
static const char *line_of(const StrList *lines, u64 n) { return n && n <= lines->len ? lines->data[n - 1] : "(none)"; }

static bool has_line(const StrList *lines, const char *text) {
    for (size_t i = 0; i < lines->len; i++)
        if (!strcmp(lines->data[i], text)) return true;
    return false;
}

/* header: the draft of fixture/pdbx_fixture.h, its inline functions on their lines in their classes, a template's
 * instances listed, the classes of pdbx_fixture.cpp guessed; and --list. t: the fixture's tables, by T_ index. */
static int test_header(const char *out, const Tsv *t) {
    const Tsv *f = &t[T_FUNCTIONS], *fl = &t[T_FILES], *v = &t[T_VTABLES];
    const char *file = NULL;
    for (size_t r = 0; r < fl->nrows; r++)
        if (str_isuffix(cell(fl, (i64)r, "file"), "pdbx_fixture.h")) file = cell(fl, (i64)r, "file");
    REQUIRE(file);
    Tables ts;
    memset(&ts, 0, sizeof ts);
    ts.dir = xstrdup(out);
    StrBuf draft = {0};
    header_draft(&ts, file, &draft);
    StrList lines = str_split(sb_cstr(&draft), '\n');

    /* a body in its class, on its line: its annotation and qualified name on the lines before it */
    i64 get = row(f, "name", "Counter::Get");
    u64 get_line = strtoull(cell(f, get, "line"), NULL, 10);
    CHECK_U64(get_line, 16);
    CHECK_STR(line_of(&lines, get_line), "    int Get() const { }");
    CHECK_STR(line_of(&lines, get_line - 1), "    // Counter::Get");
    char *match = xprintf("    // match: %s", cell(f, get, "va"));
    CHECK_STR(line_of(&lines, get_line - 2), match);
    free(match);
    CHECK(has_line(&lines, "class Counter {"));
    CHECK(has_line(&lines, "    enum Limits /* : int */ {"));
    CHECK(has_line(&lines, "        LIMIT_MAX = 100,"));
    /* a body on several lines: its opening brace on the first line entry's line, its local, its closing brace */
    i64 add = row(f, "name", "Counter::Add");
    u64 add_open = strtoull(cell(f, add, "line"), NULL, 10), add_close = strtoull(cell(f, add, "end_line"), NULL, 10);
    CHECK_STR(line_of(&lines, add_open - 1), "    void Add(int iStep)");
    CHECK_STR(line_of(&lines, add_open), "    {");
    CHECK(str_prefix(line_of(&lines, add_open + 1), "        int iNext;"));
    CHECK_STR(line_of(&lines, add_close), "    }");
    /* a class template's member: one definition, its two instances listed before it */
    i64 value_int = row(f, "name", "Box<int>::Value"), value_char = row(f, "name", "Box<char>::Value");
    u64 value_line = strtoull(cell(f, value_int, "line"), NULL, 10);
    CHECK_STR(cell(f, value_char, "line"), cell(f, value_int, "line"));
    CHECK(str_suffix(line_of(&lines, value_line), " Value() const { }"));
    CHECK(strstr(line_of(&lines, value_line - 3), "2 instances of one template definition") != NULL);
    CHECK(strstr(line_of(&lines, value_line - 2), cell(f, value_char, "va")) ||
          strstr(line_of(&lines, value_line - 2), cell(f, value_int, "va")));
    CHECK(strstr(line_of(&lines, value_line - 1), cell(f, value_char, "va")) ||
          strstr(line_of(&lines, value_line - 1), cell(f, value_int, "va")));
    char *box_char = xprintf("// pdbx: a class template: 2 instances have functions here; written: %s, with the most",
                             "Box<char>");
    char *box_int = xprintf("// pdbx: a class template: 2 instances have functions here; written: %s, with the most",
                            "Box<int>");
    CHECK(has_line(&lines, box_char) || has_line(&lines, box_int));
    free(box_char), free(box_int);
    /* a function template: its signature before the opening brace's line */
    i64 twice = row(f, "name", "Twice<int>");
    u64 twice_open = strtoull(cell(f, twice, "line"), NULL, 10);
    CHECK(strstr(line_of(&lines, twice_open - 1), " Twice<") != NULL);
    CHECK_STR(line_of(&lines, twice_open), "{");
    CHECK_STR(line_of(&lines, strtoull(cell(f, twice, "end_line"), NULL, 10)), "}");
    /* the classes of the .cpp of the same name, guessed, with their vtables */
    CHECK(has_line(&lines, "// guess: Shape: its out-of-line functions are in pdbx_fixture.cpp (3)"));
    CHECK(has_line(&lines, "// guess: Base: its out-of-line functions are in pdbx_fixture.cpp (2)"));
    char *vtable = xprintf("// vtable: %s", cell(v, row2(v, "class", "Shape", "slot", "0"), "va"));
    CHECK(has_line(&lines, vtable));
    free(vtable);
    CHECK(has_line(&lines, "// pdbx: 7 inline functions in 5 definitions; modules that read it: 1"));
    strlist_free(&lines);
    sb_free(&draft);

    /* --list: procedures, definitions, classes, modules */
    StrBuf list = {0};
    header_list(&ts, NULL, &list);
    lines = str_split(sb_cstr(&list), '\n');
    REQUIRE(lines.len >= 2);
    CHECK(str_suffix(lines.data[1], "pdbx_fixture.h"));
    CHECK(str_prefix(lines.data[1], "           7           5       2       1  "));
    strlist_free(&lines);
    sb_free(&list);

    /* --bank: dry-run writes nothing; real run writes compile-ready declaration header with exact members,
     * declared-only inline functions, parameter names, guessed .cpp classes and generalised Box<T> template */
    char *bank_dry = path_join(out, "bank_dry");
    char *bank_out = path_join(out, "bank_out");
    if (fs_is_dir(bank_dry)) {
        StrList old = {0};
        if (fs_list_files(bank_dry, &old))
            for (size_t i = 0; i < old.len; i++) fs_remove(old.data[i]);
        strlist_free(&old);
    }
    if (fs_is_dir(bank_out)) {
        StrList old = {0};
        if (fs_list_files(bank_out, &old))
            for (size_t i = 0; i < old.len; i++) fs_remove(old.data[i]);
        strlist_free(&old);
    }
    char *dry_argv[] = {"--bank", "--all", "--dry-run", "--out", bank_dry};
    CHECK_U64((u64)cmd_header_bank(&ts, 5, dry_argv), 0);
    StrList dry_files = {0};
    if (fs_is_dir(bank_dry)) fs_list_files(bank_dry, &dry_files);
    CHECK_U64(dry_files.len, 0);
    strlist_free(&dry_files);

    char *run_argv[] = {"--bank", "--all", "--out", bank_out};
    CHECK_U64((u64)cmd_header_bank(&ts, 4, run_argv), 0);
    StrList bank_files = {0};
    REQUIRE(fs_is_dir(bank_out) && fs_list_files(bank_out, &bank_files));
    CHECK_U64(bank_files.len, 1);
    u8 *hdr_buf = NULL;
    size_t hdr_sz = 0;
    REQUIRE(fs_read(bank_files.data[0], &hdr_buf, &hdr_sz));
    char *hdr_text = (char *)hdr_buf;
    lines = str_split(hdr_text, '\n');
    CHECK(has_line(&lines, "#pragma once"));
    CHECK(has_line(&lines, "class Counter {"));
    CHECK(has_line(&lines, "    int Get() const;"));
    CHECK(has_line(&lines, "    void Add(int iStep);"));
    CHECK(has_line(&lines, "    /* 0x0000 */ int m_iCount;"));
    CHECK(has_line(&lines, "    enum Limits {"));
    CHECK(has_line(&lines, "        LIMIT_MAX = 100,"));
    CHECK(has_line(&lines, "template <typename T>"));
    CHECK(has_line(&lines, "struct Box {"));
    CHECK(has_line(&lines, "    /* 0x0000 */ T m_x;"));
    CHECK(has_line(&lines, "    T Value() const;"));
    CHECK(has_line(&lines, "// guess: Shape: out-of-line functions in pdbx_fixture.cpp (3)"));
    CHECK(has_line(&lines, "// guess: Base: out-of-line functions in pdbx_fixture.cpp (2)"));
    CHECK(has_line(&lines, "class Shape : public Base {"));
    CHECK(has_line(&lines, "    virtual void Set(int iValue); // vtable +0x04"));
    CHECK(has_line(&lines, "    /* 0x0008:1 */ unsigned int m_uLayer : 3;"));
    CHECK(has_line(&lines, "    /* 0x0018 */ __int64 m_iBig;"));
    CHECK(has_line(&lines, "    float Area(float fScale) const;"));
    /* declared-only: no match/vtable annotations, no compiler-generated __vecDelDtor */
    CHECK(strstr(hdr_text, "// match:") == NULL);
    CHECK(strstr(hdr_text, "// vtable:") == NULL);
    CHECK(strstr(hdr_text, "__vecDelDtor") == NULL);

    /* rules_scan_types sees every generated definition in bank_out */
    RulesTypeDefVec defs = {0};
    REQUIRE(rules_scan_types(out, bank_out, &defs));
    bool saw_counter = false, saw_shape = false, saw_base = false, saw_box = false;
    for (size_t i = 0; i < defs.len; i++) {
        if (strcmp(defs.data[i].name, "Counter") == 0) saw_counter = true;
        else if (strcmp(defs.data[i].name, "Shape") == 0) saw_shape = true;
        else if (strcmp(defs.data[i].name, "Base") == 0) saw_base = true;
        else if (strcmp(defs.data[i].name, "Box") == 0) saw_box = true;
    }
    CHECK(saw_counter && saw_shape && saw_base && saw_box);
    rules_typedefs_free(&defs);

    strlist_free(&lines);
    free(hdr_text);
    strlist_free(&bank_files);
    free(bank_dry), free(bank_out);

    for (int i = 0; i < T_COUNT; i++)
        if (ts.loaded[i]) tsv_free(&ts.t[i]);
    free(ts.dir);
    return 0;
}

/* lift: verifies Phase 1 & Phase 2 lifting on the x86 pdbx fixture (getter, setter, bitfield getter, constructor
 * member initializer, arithmetic + local assignment, for-loop float arithmetic, and CLI --stats / skeleton --lift). */
static int test_lift(const char *out, const char *exe, const Tsv *t) {
    const Tsv *f = &t[T_FUNCTIONS];
    Tables ts;
    memset(&ts, 0, sizeof ts);
    ts.dir = xstrdup(out);
    ts.exe = exe;
    LiftCtx *lc = lift_open(&ts);

    /* Base::Get -> return m_iBase; */
    LiftResult lr = {0};
    i64 r = row(f, "name", "Base::Get");
    REQUIRE(r >= 0 && lift_function(lc, (u32)r, &lr));
    CHECK(lr.ok && lr.full);
    REQUIRE(lr.stmts.len == 1);
    CHECK_STR(lr.stmts.data[0].text, "return m_iBase;");
    lift_result_free(&lr);

    /* Base::Set -> m_iBase = iValue; */
    r = row(f, "name", "Base::Set");
    REQUIRE(r >= 0 && lift_function(lc, (u32)r, &lr));
    CHECK(lr.ok && lr.full);
    REQUIRE(lr.stmts.len == 1);
    CHECK_STR(lr.stmts.data[0].text, "m_iBase = iValue;");
    lift_result_free(&lr);

    /* Shape::Get -> bitfield read: return m_uLayer; */
    r = row(f, "name", "Shape::Get");
    REQUIRE(r >= 0 && lift_function(lc, (u32)r, &lr));
    CHECK(lr.ok && lr.full);
    REQUIRE(lr.stmts.len == 1);
    CHECK_STR(lr.stmts.data[0].text, "return m_uLayer;");
    lift_result_free(&lr);

    /* Counter::Counter -> member initializer list m_iCount(0) and empty body */
    r = row(f, "name", "Counter::Counter");
    REQUIRE(r >= 0 && lift_function(lc, (u32)r, &lr));
    CHECK(lr.ok && lr.full);
    CHECK(lr.init_list != NULL && strcmp(lr.init_list, "m_iCount(0)") == 0);
    CHECK_U64(lr.stmts.len, 0);
    lift_result_free(&lr);

    /* Counter::Add -> iNext = m_iCount + iStep; m_iCount = iNext; */
    r = row(f, "name", "Counter::Add");
    REQUIRE(r >= 0 && lift_function(lc, (u32)r, &lr));
    CHECK(lr.ok && lr.full);
    REQUIRE(lr.stmts.len == 2);
    CHECK_STR(lr.stmts.data[0].text, "iNext = m_iCount + iStep;");
    CHECK_STR(lr.stmts.data[1].text, "m_iCount = iNext;");
    lift_result_free(&lr);

    /* Box<int>::Value -> return m_x; */
    r = row(f, "name", "Box<int>::Value");
    REQUIRE(r >= 0 && lift_function(lc, (u32)r, &lr));
    CHECK(lr.ok && lr.full);
    REQUIRE(lr.stmts.len == 1);
    CHECK_STR(lr.stmts.data[0].text, "return m_x;");
    lift_result_free(&lr);

    /* Twice<int> -> return x + x; */
    r = row(f, "name", "Twice<int>");
    REQUIRE(r >= 0 && lift_function(lc, (u32)r, &lr));
    CHECK(lr.ok && lr.full);
    REQUIRE(lr.stmts.len == 1);
    CHECK_STR(lr.stmts.data[0].text, "return x + x;");
    lift_result_free(&lr);

    /* fixture_wide_user -> UTF-16 string literals L"Network.DLC.OpenStore" and L"A" */
    r = row(f, "name", "fixture_wide_user");
    REQUIRE(r >= 0 && lift_function(lc, (u32)r, &lr));
    CHECK(lr.ok && lr.full);
    {
        bool saw_long = false, saw_short = false;
        for (size_t i = 0; i < lr.stmts.len; i++) {
            if (strstr(lr.stmts.data[i].text, "L\"Network.DLC.OpenStore\"")) saw_long = true;
            if (strstr(lr.stmts.data[i].text, "L\"A\"")) saw_short = true;
        }
        CHECK(saw_long);
        CHECK(saw_short);
    }
    lift_result_free(&lr);

    /* CLI entry points: lift --stats, lift Base::Get, multi-target lift, skeleton --lift */
    char *stats_args[] = {"--stats"};
    char *one_args[] = {"Base::Get"};
    char *multi_args[] = {"Base::Get", "Base::Set"};
    char *multi_bad[] = {"Base::Get", "NoSuchLiftTarget"};
    char *bad_args[] = {"NoSuchLiftTarget"};
    char *skel_args[] = {"pdbx_fixture.obj", "--lift"};
    CHECK_U64((u64)cmd_lift(&ts, 1, stats_args), 0);
    CHECK_U64((u64)cmd_lift(&ts, 1, one_args), 0);
    CHECK_U64((u64)cmd_lift(&ts, 2, multi_args), 0);
    CHECK_U64((u64)cmd_lift(&ts, 2, multi_bad), 1);
    CHECK_U64((u64)cmd_lift(&ts, 1, bad_args), 1);
    CHECK_U64((u64)cmd_skeleton(&ts, 2, skel_args), 0);

    lift_close(lc);
    for (int i = 0; i < T_COUNT; i++)
        if (ts.loaded[i]) tsv_free(&ts.t[i]);
    free(ts.dir);
    return 0;
}

static char *nth_line(const char *text, u32 one_based) {
    const char *p = text;
    u32 cur = 1;
    while (*p && cur < one_based) {
        if (*p == '\n') cur++;
        p++;
    }
    if (cur != one_based) return xstrdup("");
    const char *e = p;
    while (*e && *e != '\n' && *e != '\r') e++;
    return xstrndup(p, (size_t)(e - p));
}

static int test_place(const char *out, const char *exe, const Tsv *t) {
    Tables ts;
    memset(&ts, 0, sizeof ts);
    ts.dir = xstrdup(out);
    ts.exe = exe;
    const Tsv *f = &t[T_FUNCTIONS];

    i64 r_add = row(f, "name", "Counter::Add");
    i64 r_get = row(f, "name", "Counter::Get");
    REQUIRE(r_add >= 0 && r_get >= 0);
    const char *va_add = cell(f, r_add, "va"), *va_get = cell(f, r_get, "va");
    u32 line_add = (u32)strtoul(cell(f, r_add, "line"), NULL, 10);
    u32 end_add = (u32)strtoul(cell(f, r_add, "end_line"), NULL, 10);
    u32 line_get = (u32)strtoul(cell(f, r_get, "line"), NULL, 10);
    REQUIRE(line_add >= 10 && end_add > line_add && line_get >= 4);

    /* Create a header with occupied markers on line 1 and line 60, blank lines in between */
    StrBuf init = {0};
    sb_puts(&init, "#pragma once\n");
    for (u32 i = 2; i < 60; i++) sb_putc(&init, '\n');
    sb_puts(&init, "// sentinel-line-60\n");
    char *hdr = path_join(out, "place_test.h");
    REQUIRE(fs_write_atomic(hdr, init.data, init.len));
    sb_free(&init);

    /* 1. Place Counter::Add (multi-line, lifted draft) with --write */
    char *a1[] = {hdr, (char *)va_add, "--write"};
    CHECK_U64((u64)cmd_place(&ts, 3, a1), 0);
    u8 *data = NULL;
    size_t sz = 0;
    REQUIRE(fs_read(hdr, &data, &sz));
    char *text = xstrndup((const char *)data, sz);
    free(data);
    char *l1 = nth_line(text, 1);
    char *l60 = nth_line(text, 60);
    char *l_ann = nth_line(text, line_add - 2);
    char *l_brace = nth_line(text, line_add);
    CHECK_STR(l1, "#pragma once");
    CHECK_STR(l60, "// sentinel-line-60");
    char *want_ann = xprintf("// match: %s", va_add);
    CHECK_STR(l_ann, want_ann);
    CHECK_STR(l_brace, "{");
    CHECK(strstr(text, "m_iCount = iNext;") != NULL);
    free(l1), free(l60), free(l_ann), free(l_brace), free(want_ann);

    /* 2. Refuses when target lines are already occupied, leaving file untouched */
    CHECK_U64((u64)cmd_place(&ts, 3, a1), 1);
    REQUIRE(fs_read(hdr, &data, &sz));
    CHECK_U64(sz, strlen(text));
    CHECK(memcmp(data, text, sz) == 0);
    free(data), free(text);

    /* 3. Place Counter::Get (one-line) from --from snippet without annotation */
    char *snip = path_join(out, "place_snip.txt");
    static const char snip_txt[] = "inline int Counter::Get() const { return m_iCount; }\n";
    REQUIRE(fs_write_atomic(snip, snip_txt, sizeof snip_txt - 1));
    char *a2[] = {hdr, (char *)va_get, "--from", snip, "--write"};
    CHECK_U64((u64)cmd_place(&ts, 5, a2), 0);
    REQUIRE(fs_read(hdr, &data, &sz));
    text = xstrndup((const char *)data, sz);
    free(data);
    l_ann = nth_line(text, line_get - 1);
    l_brace = nth_line(text, line_get);
    l60 = nth_line(text, 60);
    want_ann = xprintf("// match: %s", va_get);
    CHECK_STR(l_ann, want_ann);
    CHECK_STR(l_brace, "inline int Counter::Get() const { return m_iCount; }");
    CHECK_STR(l60, "// sentinel-line-60");
    free(l_ann), free(l_brace), free(l60), free(want_ann), free(text);

    free(hdr), free(snip);

    /* 4. place --missing: places Counter::Add and Counter::Get into a fresh header, skips already-present ones,
     * refuses occupied lines, and honours --object filter */
    StrBuf init2 = {0};
    sb_puts(&init2, "#pragma once\n");
    for (u32 i = 2; i < 60; i++) sb_putc(&init2, '\n');
    sb_puts(&init2, "// sentinel-line-60\n");
    char *mh = path_join(out, "pdbx_fixture.h");
    REQUIRE(fs_write_atomic(mh, init2.data, init2.len));
    sb_free(&init2);

    char *am1[] = {"--missing", mh, "--object", "pdbx_fixture.obj", "--write"};
    CHECK_U64((u64)cmd_place(&ts, 5, am1), 0);
    /* Running --missing a second time skips all 5 already-present functions */
    CHECK_U64((u64)cmd_place(&ts, 5, am1), 0);
    REQUIRE(fs_read(mh, &data, &sz));
    text = xstrndup((const char *)data, sz);
    free(data);
    l_ann = nth_line(text, line_add - 2);
    l_brace = nth_line(text, line_add);
    want_ann = xprintf("// match: %s", va_add);
    CHECK_STR(l_ann, want_ann);
    CHECK_STR(l_brace, "{");
    free(l_ann), free(l_brace), free(want_ann);

    /* 5. linecheck: exact lines -> exit 0; shifted by +2 -> exit 1 */
    char *lc_ok_hdr = path_join(out, "lc_ok.h");
    StrBuf lc_buf = {0};
    for (u32 i = 1; i < line_add - 2; i++) sb_putc(&lc_buf, '\n');
    sb_printf(&lc_buf, "// match: %s\n", va_add);
    sb_puts(&lc_buf, "inline int Counter::Add(int x)\n{\n");
    for (u32 i = line_add + 1; i < end_add; i++) sb_puts(&lc_buf, "    return x;\n");
    sb_puts(&lc_buf, "}\n");
    REQUIRE(fs_write_atomic(lc_ok_hdr, lc_buf.data, lc_buf.len));
    char *lc_a1[] = {lc_ok_hdr};
    CHECK_U64((u64)cmd_linecheck(&ts, 1, lc_a1), 0);
    /* Prepend 2 blank lines to shift opening brace by +2 */
    char *lc_bad_hdr = path_join(out, "lc_bad.h");
    StrBuf lc_bad = {0};
    sb_puts(&lc_bad, "\n\n");
    sb_append(&lc_bad, lc_buf.data, lc_buf.len);
    REQUIRE(fs_write_atomic(lc_bad_hdr, lc_bad.data, lc_bad.len));
    char *lc_a2[] = {lc_bad_hdr};
    CHECK_U64((u64)cmd_linecheck(&ts, 1, lc_a2), 1);
    sb_free(&lc_buf), sb_free(&lc_bad);
    free(lc_ok_hdr), free(lc_bad_hdr), free(mh), free(text);

    for (int i = 0; i < T_COUNT; i++)
        if (ts.loaded[i]) tsv_free(&ts.t[i]);
    free(ts.dir);
    return 0;
}

/* ---- module-aware types (type --module & lift) on synthetic multi-definition PDB tables ------------------------- */

static bool write_tsv(const char *dir, const char *name, const char *content) {
    char *p = path_join(dir, name);
    bool ok = fs_write_atomic(p, content, strlen(content));
    free(p);
    return ok;
}

static int test_module_aware_types(const char *base_dir) {
    char *dir = path_join(base_dir, "mod_types");
    REQUIRE(fs_mkdirs(dir));
    REQUIRE(write_tsv(dir, "modules.tsv",
                      "# mod\tobject\tobj_path\tsource\tcwd\tcmd\n"
                      "0\tmod0.obj\tC:\\\\out\\\\mod0.obj\tC:\\\\src\\\\mod0.cpp\tC:\\\\\t-Od\n"
                      "1\tmod1.obj\tC:\\\\out\\\\mod1.obj\tC:\\\\src\\\\mod1.cpp\tC:\\\\\t-Od\n"));
    /* Widget has two complete layouts:
     *   0x1002 (8 bytes: m_a@0, m_b@4) seen by mod0.obj via local + unique method 0x1006
     *   0x1003 (12 bytes: m_a@0, m_pad@4, m_b@8) seen by mod1.obj via local + unique method 0x1007
     * Inner has two complete layouts (0x100A=4 bytes, 0x100B=8 bytes), disambiguated in mod1 via enclosing
     * Holder (0x100C, 12 bytes: m_inner@0 (fwdref 0x1009), m_tail@8). */
    REQUIRE(write_tsv(dir, "types.tsv",
                      "# ti_hex\tkind\tname\tsize\tfwdref\tunique\tfields_hex\tdetail\tcomplete_hex\tproperty_hex\tndefs\n"
                      "0x1000\tclass\tWidget\t8\t1\tVWidget@@\t\tcount=0\t0x1002\t0x0280\t2\n"
                      "0x1001\tpointer\tWidget *\t4\t0\t\t\tpointee=0x1000 mode=ptr size=4\t\t\t\n"
                      "0x1002\tclass\tWidget\t8\t0\tVWidget@@\t0x1004\tcount=3\t\t0x0200\t2\n"
                      "0x1003\tclass\tWidget\t12\t0\tVWidget@@\t0x1005\tcount=4\t\t0x0200\t2\n"
                      "0x1004\tfieldlist\t\t0\t0\t\t\t\t\t\t\n"
                      "0x1005\tfieldlist\t\t0\t0\t\t\t\t\t\t\n"
                      "0x1006\tmfunction\tint __thiscall()\t0\t0\t\t\tret=0x0074 class=0x1000 this=0x1001 call=__thiscall args=0x1008 nparams=0\t\t\t\n"
                      "0x1007\tmfunction\tvoid __thiscall()\t0\t0\t\t\tret=0x0003 class=0x1000 this=0x1001 call=__thiscall args=0x1008 nparams=0\t\t\t\n"
                      "0x1008\targlist\t\t0\t0\t\t\t\t\t\t\n"
                      "0x1009\tstructure\tInner\t4\t1\tUInner@@\t\tcount=0\t0x100A\t0x0280\t2\n"
                      "0x100A\tstructure\tInner\t4\t0\tUInner@@\t0x100D\tcount=1\t\t0x0200\t2\n"
                      "0x100B\tstructure\tInner\t8\t0\tUInner@@\t0x100E\tcount=2\t\t0x0200\t2\n"
                      "0x100C\tstructure\tHolder\t12\t0\tUHolder@@\t0x100F\tcount=2\t\t0x0200\t1\n"
                      "0x100D\tfieldlist\t\t0\t0\t\t\t\t\t\t\n"
                      "0x100E\tfieldlist\t\t0\t0\t\t\t\t\t\t\n"
                      "0x100F\tfieldlist\t\t0\t0\t\t\t\t\t\t\n"));
    REQUIRE(write_tsv(dir, "members.tsv",
                      "# owner_ti_hex\towner\tkind\toffset\ttype_hex\ttype_name\tname\tattr\tvtoff\tdecl\tbitpos\tbitlen\n"
                      "0x1002\tWidget\tmember\t0\t0x0074\tint\tm_a\tpublic\t\tint m_a\t\t\n"
                      "0x1002\tWidget\tmember\t4\t0x0074\tint\tm_b\tpublic\t\tint m_b\t\t\n"
                      "0x1002\tWidget\tonemethod\t\t0x1006\tint __thiscall()\tOldGet\tpublic\t\tint OldGet()\t\t\n"
                      "0x1003\tWidget\tmember\t0\t0x0074\tint\tm_a\tpublic\t\tint m_a\t\t\n"
                      "0x1003\tWidget\tmember\t4\t0x0074\tint\tm_pad\tpublic\t\tint m_pad\t\t\n"
                      "0x1003\tWidget\tmember\t8\t0x0074\tint\tm_b\tpublic\t\tint m_b\t\t\n"
                      "0x1003\tWidget\tonemethod\t\t0x1007\tvoid __thiscall()\tNewTouch\tpublic\t\tvoid NewTouch()\t\t\n"
                      "0x100A\tInner\tmember\t0\t0x0074\tint\tx\tpublic\t\tint x\t\t\n"
                      "0x100B\tInner\tmember\t0\t0x0074\tint\tx\tpublic\t\tint x\t\t\n"
                      "0x100B\tInner\tmember\t4\t0x0074\tint\ty\tpublic\t\tint y\t\t\n"
                      "0x100C\tHolder\tmember\t0\t0x1009\tInner\tm_inner\tpublic\t\tInner m_inner\t\t\n"
                      "0x100C\tHolder\tmember\t8\t0x0074\tint\tm_tail\tpublic\t\tint m_tail\t\t\n"));
    REQUIRE(write_tsv(dir, "functions.tsv",
                      "# va\trva\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\tfile\tline\tend_line\ttype_hex\tsig\tdbg_start\tdbg_end\tframe_size\tframe_flags_hex\tcallconv\tret_type\tnparams\tclass\tmethod\n"
                      "0x00401000\t0x00001000\t16\t16\tgproc\tWidget::OldGet\t?OldGet@Widget@@QAEHXZ\t0\tmod0.obj\tc:\\\\src\\\\mod0.cpp\t10\t12\t0x1006\tint __thiscall Widget::OldGet()\t0\t16\t0\t0x0\t__thiscall\tint\t0\tWidget\tmember\n"
                      "0x00401020\t0x00001020\t16\t16\tgproc\tWidget::NewTouch\t?NewTouch@Widget@@QAEXXZ\t1\tmod1.obj\tc:\\\\src\\\\mod1.cpp\t20\t22\t0x1007\tvoid __thiscall Widget::NewTouch()\t0\t16\t0\t0x0\t__thiscall\tvoid\t0\tWidget\tmember\n"));
    REQUIRE(write_tsv(dir, "locals.tsv",
                      "# func_va\tkind\toffset\tregister\ttype_hex\ttype_name\tname\tdepth\tlength\tdecl\tva\tvalue\tparam\n"
                      "0x00401000\tbprel\t-8\t\t0x1002\tWidget\tw0\t0\t\tWidget w0\t\t\t0\n"
                      "0x00401020\tbprel\t-16\t\t0x1003\tWidget\tw1\t0\t\tWidget w1\t\t\t0\n"
                      "0x00401020\tbprel\t-32\t\t0x100C\tHolder\th\t0\t\tHolder h\t\t\t0\n"));
    REQUIRE(write_tsv(dir, "globals.tsv", "# va\trva\tkind\tname\ttype_hex\ttype_name\tmod\tfunc_va\tsize\tcontrib_mod\tdecl\n"));

    Tables ts;
    memset(&ts, 0, sizeof ts);
    ts.dir = dir;
    U32Vec cands = {0};
    vec_push(&cands, 2); /* 0x1002 */
    vec_push(&cands, 3); /* 0x1003 */
    u32 chosen = 0;
    char *ev = NULL;
    REQUIRE(type_resolve_for_module(&ts, &cands, 0, &chosen, &ev));
    CHECK_U64(chosen, 2); /* mod0 saw 0x1002 */
    free(ev);
    REQUIRE(type_resolve_for_module(&ts, &cands, 1, &chosen, &ev));
    CHECK_U64(chosen, 3); /* mod1 saw 0x1003 */
    free(ev);

    /* Transitive enclosing-member byte-span resolution for Inner in mod1 */
    cands.len = 0;
    vec_push(&cands, 10); /* 0x100A (4 bytes) */
    vec_push(&cands, 11); /* 0x100B (8 bytes) */
    REQUIRE(type_resolve_for_module(&ts, &cands, 1, &chosen, &ev));
    CHECK_U64(chosen, 11); /* Holder has m_inner@0, m_tail@8 -> span 8 -> Inner 0x100B */
    free(ev);
    vec_free(&cands);

    /* cmd_type --module */
    char *t_a0[] = {"Widget", "--module", "mod0.obj"};
    char *t_a1[] = {"Widget", "--module", "mod1.obj"};
    char *t_bad[] = {"Widget", "--module", "no_such.obj"};
    CHECK_U64((u64)cmd_type(&ts, 3, t_a0), 0);
    CHECK_U64((u64)cmd_type(&ts, 3, t_a1), 0);
    CHECK_U64((u64)cmd_type(&ts, 3, t_bad), 1);

    for (int i = 0; i < T_COUNT; i++)
        if (ts.loaded[i]) tsv_free(&ts.t[i]);
    free(dir);
    return 0;
}

/* Union bitfield grouping in udt_write (used by `type` and `header`) and udt_emit_member_run (`header --bank`). */
static int test_union_bitfields(const char *base_dir) {
    char *dir = path_join(base_dir, "union_bf");
    REQUIRE(fs_mkdirs(dir));

    static const char types_tsv[] =
        "# ti_hex\tkind\tname\tsize\tfwdref\tunique\tfields_hex\tdetail\tcomplete_hex\tproperty_hex\tndefs\n"
        "0x1000\tbitfield\tunsigned int : 3\t4\t0\t\t\ttype=0x0075 bits=3 pos=0\t\t0x0000\t0\n"
        "0x1001\tbitfield\tunsigned int : 7\t4\t0\t\t\ttype=0x0075 bits=7 pos=3\t\t0x0000\t0\n"
        "0x1002\tbitfield\tunsigned int : 1\t4\t0\t\t\ttype=0x0075 bits=1 pos=10\t\t0x0000\t0\n"
        "0x1003\tbitfield\tunsigned int : 1\t4\t0\t\t\ttype=0x0075 bits=1 pos=0\t\t0x0000\t0\n"
        "0x1004\tbitfield\tunsigned int : 1\t4\t0\t\t\ttype=0x0075 bits=1 pos=1\t\t0x0000\t0\n"
        "0x1005\tclass\tNode\t12\t0\tVNode@@\t0x2000\tcount=8\t\t0x0200\t1\n"
        "0x1006\tstructure\tBfFirst\t4\t0\tUBfFirst@@\t0x2001\tcount=3\t\t0x0200\t1\n"
        "0x1007\tunion\tExplicitUnion\t4\t0\tTExplicitUnion@@\t0x2002\tcount=5\t\t0x0200\t1\n"
        "0x1008\tstructure\tPlainBf\t4\t0\tUPlainBf@@\t0x2003\tcount=2\t\t0x0200\t1\n";

    static const char members_tsv[] =
        "# owner_ti_hex\towner\tkind\toffset\ttype_hex\ttype_name\tname\tattr\tvtoff\tdecl\tbitpos\tbitlen\n"
        /* Node: scalar + 3 consecutive bitfields at 0x0, then 2 scalars at 0x4 */
        "0x1005\tNode\tmember\t0\t0x0075\tunsigned int\tm_uFlags\tpublic\t\tunsigned int m_uFlags\t\t\n"
        "0x1005\tNode\tmember\t0\t0x1000\tunsigned int : 3\tm_eType\tpublic\t\tunsigned int m_eType : 3\t0\t3\n"
        "0x1005\tNode\tmember\t0\t0x1001\tunsigned int : 7\tm_uBone\tpublic\t\tunsigned int m_uBone : 7\t3\t7\n"
        "0x1005\tNode\tmember\t0\t0x1002\tunsigned int : 1\tm_bKill\tpublic\t\tunsigned int m_bKill : 1\t10\t1\n"
        "0x1005\tNode\tmember\t4\t0x0075\tunsigned int\tm_uMeta\tpublic\t\tunsigned int m_uMeta\t\t\n"
        "0x1005\tNode\tmember\t4\t0x0075\tunsigned int\tm_uEnt\tpublic\t\tunsigned int m_uEnt\t\t\n"
        /* BfFirst: bitfields BEFORE overlapping scalar */
        "0x1006\tBfFirst\tmember\t0\t0x1003\tunsigned int : 1\tm_bA\tpublic\t\tunsigned int m_bA : 1\t0\t1\n"
        "0x1006\tBfFirst\tmember\t0\t0x1004\tunsigned int : 1\tm_bB\tpublic\t\tunsigned int m_bB : 1\t1\t1\n"
        "0x1006\tBfFirst\tmember\t0\t0x0075\tunsigned int\tm_uRaw\tpublic\t\tunsigned int m_uRaw\t\t\n"
        /* ExplicitUnion: scalar + two separate bitfield arms (resetting bitpos to 0) */
        "0x1007\tExplicitUnion\tmember\t0\t0x0075\tunsigned int\tm_uRaw\tpublic\t\tunsigned int m_uRaw\t\t\n"
        "0x1007\tExplicitUnion\tmember\t0\t0x1003\tunsigned int : 1\tm_bA\tpublic\t\tunsigned int m_bA : 1\t0\t1\n"
        "0x1007\tExplicitUnion\tmember\t0\t0x1004\tunsigned int : 1\tm_bB\tpublic\t\tunsigned int m_bB : 1\t1\t1\n"
        "0x1007\tExplicitUnion\tmember\t0\t0x1000\tunsigned int : 3\tm_uX\tpublic\t\tunsigned int m_uX : 3\t0\t3\n"
        "0x1007\tExplicitUnion\tmember\t0\t0x1001\tunsigned int : 7\tm_uY\tpublic\t\tunsigned int m_uY : 7\t3\t7\n"
        /* PlainBf: non-overlapping bitfields (must NOT wrap in union or struct) */
        "0x1008\tPlainBf\tmember\t0\t0x1003\tunsigned int : 1\tm_bP\tpublic\t\tunsigned int m_bP : 1\t0\t1\n"
        "0x1008\tPlainBf\tmember\t0\t0x1004\tunsigned int : 1\tm_bQ\tpublic\t\tunsigned int m_bQ : 1\t1\t1\n";

    char *tp = path_join(dir, "types.tsv"), *mp = path_join(dir, "members.tsv");
    REQUIRE(fs_write_atomic(tp, types_tsv, sizeof types_tsv - 1));
    REQUIRE(fs_write_atomic(mp, members_tsv, sizeof members_tsv - 1));
    free(tp), free(mp);

    Tables ts;
    memset(&ts, 0, sizeof ts);
    ts.dir = dir;

    /* 1. Node */
    {
        Writer w = {{0}, 1};
        udt_write(&ts, 5, &w, 0, NULL);
        const char *out = sb_cstr(&w.out);
        CHECK(strstr(out, "    union {\n"
                          "        /* 0x0000 */ unsigned int m_uFlags;\n"
                          "        struct {\n"
                          "            /* 0x0000:0 */ unsigned int m_eType : 3;\n"
                          "            /* 0x0000:3 */ unsigned int m_uBone : 7;\n"
                          "            /* 0x0000:10 */ unsigned int m_bKill : 1;\n"
                          "        };\n"
                          "    };\n") != NULL);
        CHECK(strstr(out, "    union {\n"
                          "        /* 0x0004 */ unsigned int m_uMeta;\n"
                          "        /* 0x0004 */ unsigned int m_uEnt;\n"
                          "    };\n") != NULL);
        sb_free(&w.out);
    }

    /* 2. BfFirst (bitfields before scalar) */
    {
        Writer w = {{0}, 1};
        udt_write(&ts, 6, &w, 0, NULL);
        const char *out = sb_cstr(&w.out);
        CHECK(strstr(out, "    union {\n"
                          "        struct {\n"
                          "            /* 0x0000:0 */ unsigned int m_bA : 1;\n"
                          "            /* 0x0000:1 */ unsigned int m_bB : 1;\n"
                          "        };\n"
                          "        /* 0x0000 */ unsigned int m_uRaw;\n"
                          "    };\n") != NULL);
        sb_free(&w.out);
    }

    /* 3. ExplicitUnion (scalar + two separate bitfield arms) */
    {
        Writer w = {{0}, 1};
        udt_write(&ts, 7, &w, 0, NULL);
        const char *out = sb_cstr(&w.out);
        CHECK(strstr(out, "    /* 0x0000 */ unsigned int m_uRaw;\n"
                          "    struct {\n"
                          "        /* 0x0000:0 */ unsigned int m_bA : 1;\n"
                          "        /* 0x0000:1 */ unsigned int m_bB : 1;\n"
                          "    };\n"
                          "    struct {\n"
                          "        /* 0x0000:0 */ unsigned int m_uX : 3;\n"
                          "        /* 0x0000:3 */ unsigned int m_uY : 7;\n"
                          "    };\n") != NULL);
        sb_free(&w.out);
    }

    /* 4. PlainBf (no union/struct wrapper) */
    {
        Writer w = {{0}, 1};
        udt_write(&ts, 8, &w, 0, NULL);
        const char *out = sb_cstr(&w.out);
        CHECK(strstr(out, "union {") == NULL);
        CHECK(strstr(out, "    struct {") == NULL);
        CHECK(strstr(out, "    /* 0x0000:0 */ unsigned int m_bP : 1;\n"
                          "    /* 0x0000:1 */ unsigned int m_bQ : 1;\n") != NULL);
        sb_free(&w.out);
    }

    for (int i = 0; i < T_COUNT; i++)
        if (ts.loaded[i]) tsv_free(&ts.t[i]);
    free(dir);
    return 0;
}

/* linealign: blank-gap alignment for .cpp and .h, partial-gap handling, token neutrality, and statement report. */
static int test_linealign(const char *base_dir) {
    char *dir = path_join(base_dir, "linealign");
    REQUIRE(fs_mkdirs(dir));

    static const char funcs_tsv[] =
        "# va\trva\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\tfile\tline\tend_line\tret_type\tnparams\n"
        "0x00401000\t0x00001000\t32\t32\tgproc\tFoo::Alpha\t?Alpha@Foo@@QAEXXZ\t0\tu.obj\tu.cpp\t10\t14\tvoid\t0\n"
        "0x00401040\t0x00001040\t32\t32\tgproc\tFoo::Beta\t?Beta@Foo@@QAEXXZ\t0\tu.obj\tu.cpp\t24\t26\tvoid\t0\n"
        "0x00401080\t0x00001080\t32\t32\tgproc\tFoo::Gamma\t?Gamma@Foo@@QAEXXZ\t0\tu.obj\tu.cpp\t27\t29\tvoid\t0\n"
        "0x00402000\t0x00002000\t16\t16\tgproc\tBar::Get\t?Get@Bar@@QBEHXZ\t0\tu.obj\tu.h\t12\t12\tint\t0\n";
    static const char lines_tsv[] =
        "# func_va\toffset\tline\tis_statement\tfile\tmod\tva\n"
        "0x00401000\t0\t10\t1\tu.cpp\t0\t0x00401000\n"
        "0x00401000\t16\t11\t1\tu.cpp\t0\t0x00401010\n"
        "0x00401000\t24\t14\t1\tu.cpp\t0\t0x00401018\n"
        "0x00401040\t0\t24\t1\tu.cpp\t0\t0x00401040\n"
        "0x00401040\t16\t25\t1\tu.cpp\t0\t0x00401050\n"
        "0x00401040\t24\t26\t1\tu.cpp\t0\t0x00401058\n"
        "0x00401080\t0\t27\t1\tu.cpp\t0\t0x00401080\n"
        "0x00401080\t24\t29\t1\tu.cpp\t0\t0x00401098\n"
        "0x00402000\t0\t12\t1\tu.h\t0\t0x00402000\n";

    char *fp = path_join(dir, "functions.tsv"), *lp = path_join(dir, "lines.tsv");
    REQUIRE(fs_write_atomic(fp, funcs_tsv, sizeof funcs_tsv - 1));
    REQUIRE(fs_write_atomic(lp, lines_tsv, sizeof lines_tsv - 1));
    free(fp), free(lp);

    /* Case 1: .cpp with Alpha shifted down (+3, 6 blanks above -> exact), Beta shifted up (-2 -> exact),
     * Gamma impossible to reach line 27 right after Beta's close at 26 because Gamma has 3 header lines
     * (so gap exhausts and Gamma lands at 30 instead of 32, preserving all non-blank lines). */
    char *cpp_path = path_join(dir, "u.cpp");
    static const char orig_cpp[] =
        "#include \"u.h\"\r\n"           /* L1 */
        "\r\n"                           /* L2 */
        "\r\n"                           /* L3 */
        "\r\n"                           /* L4 */
        "\r\n"                           /* L5 */
        "\r\n"                           /* L6 */
        "\r\n"                           /* L7 */
        "\r\n"                           /* L8 */
        "\r\n"                           /* L9 */
        "// helper doc\r\n"              /* L10 */
        "// match: 0x00401000\r\n"       /* L11 */
        "// Foo::Alpha\r\n"              /* L12 */
        "void Foo::Alpha()\r\n"          /* L13 */
        "{\r\n"                          /* L14 (PDB 10 -> -4) */
        "    int x = 1;\r\n"             /* L15 -> L11 (exact) */
        "\r\n"                           /* L16 -> L12 (blank inside body MUST stay!) */
        "    x = 2;\r\n"                 /* L17 -> L13 (off-table stmt!) */
        "}\r\n"                          /* L18 -> L14 */
        "\r\n"                           /* L19 */
        "// match: 0x00401040\r\n"       /* L20 */
        "// Foo::Beta\r\n"               /* L21 */
        "void Foo::Beta()\r\n"           /* L22 */
        "{\r\n"                          /* L23 -> L19 -> insert 5 -> L24 (PDB 24!) */
        "    Alpha();\r\n"               /* L24 -> L25 */
        "}\r\n"                          /* L25 -> L26 */
        "\r\n"                           /* L26 */
        "\r\n"                           /* L27 */
        "// match: 0x00401080\r\n"       /* L28 */
        "// Foo::Gamma\r\n"              /* L29 */
        "void Foo::Gamma()\r\n"          /* L30 */
        "{\r\n"                          /* L31 -> delete 2 blanks -> L30 (PDB 27, +3 partial) */
        "    Beta();\r\n"
        "}\r\n";
    REQUIRE(fs_write_atomic(cpp_path, orig_cpp, sizeof orig_cpp - 1));

    Tables ts;
    memset(&ts, 0, sizeof ts);
    ts.dir = dir;

    /* Dry-run must not modify file and returns 1 because Gamma is partial. */
    char *dry_argv[] = {cpp_path};
    CHECK_U64((u64)cmd_linealign(&ts, 1, dry_argv), 1);
    {
        u8 *now = NULL;
        size_t nsz = 0;
        REQUIRE(fs_read(cpp_path, &now, &nsz));
        CHECK(nsz == sizeof orig_cpp - 1 && memcmp(now, orig_cpp, nsz) == 0);
        free(now);
    }

    /* Apply with --write. */
    char *wr_argv[] = {cpp_path, "--write"};
    CHECK_U64((u64)cmd_linealign(&ts, 2, wr_argv), 1);
    {
        u8 *now = NULL;
        size_t nsz = 0;
        REQUIRE(fs_read(cpp_path, &now, &nsz));
        /* Token stream unchanged, CRLF preserved. */
        CHECK(linealign_tokens_equal(orig_cpp, sizeof orig_cpp - 1, (const char *)now, nsz));
        CHECK(strstr((const char *)now, "\r\n") != NULL);
        StrList lines = str_split_lines((const char *)now, nsz);
        /* Alpha's '{' at L10, doc comment at L6, internal blank at L12 preserved. */
        CHECK(lines.len >= 32);
        CHECK_STR(lines.data[5], "// helper doc");
        CHECK_STR(lines.data[9], "{");
        CHECK_STR(lines.data[11], "");
        CHECK_STR(lines.data[13], "}");
        /* Beta's '{' at L24, '}' at L26. */
        CHECK_STR(lines.data[23], "{");
        CHECK_STR(lines.data[25], "}");
        /* Gamma immediately follows Beta (2 blanks deleted): // match: at L27, '{' at L30. */
        CHECK_STR(lines.data[26], "// match: 0x00401080");
        CHECK_STR(lines.data[29], "{");
        strlist_free(&lines);
        free(now);
    }

    /* Case 2: LF-only header with inline method inside class -> aligns cleanly to PDB line 12, preserves LF. */
    char *h_path = path_join(dir, "u.h");
    static const char orig_h[] =
        "#pragma once\n"
        "class Bar {\n"
        "public:\n"
        "    int m_v;\n"
        "    // match: 0x00402000\n"
        "    // Bar::Get\n"
        "    int Get() const { return m_v; }\n" /* L7 -> PDB 12 (+5 blanks above) */
        "};\n";
    REQUIRE(fs_write_atomic(h_path, orig_h, sizeof orig_h - 1));
    char *h_argv[] = {h_path, "--write"};
    CHECK_U64((u64)cmd_linealign(&ts, 2, h_argv), 0);
    {
        u8 *now = NULL;
        size_t nsz = 0;
        REQUIRE(fs_read(h_path, &now, &nsz));
        CHECK(linealign_tokens_equal(orig_h, sizeof orig_h - 1, (const char *)now, nsz));
        CHECK(memchr(now, '\r', nsz) == NULL); /* LF preserved */
        StrList lines = str_split_lines((const char *)now, nsz);
        REQUIRE(lines.len >= 13);
        CHECK(strstr(lines.data[11], "int Get() const { return m_v; }") != NULL);
        strlist_free(&lines);
        free(now);
    }
    /* linecheck on aligned header now returns 0! */
    char *lc_argv[] = {h_path};
    CHECK_U64((u64)cmd_linecheck(&ts, 1, lc_argv), 0);

    /* Case 3: downstream already-aligned function caps earlier insertion so it stays on its PDB line. */
    char *pin_path = path_join(dir, "pin.cpp");
    static const char orig_pin[] =
        "// match: 0x00401000\n"
        "void Foo::Alpha()\n"
        "{\n"  /* L3 vs PDB 10 (wants +7), but only 2 blanks before already-aligned Beta at L24 */
        "}\n"  /* L4 */
        "\n"   /* L5 (blank 1) */
        "\n"   /* L6 (blank 2) */
        "int g_sep1;\n" /* L7 */
        "int g_sep2;\n" /* L8 */
        "int g_sep3;\n" /* L9 */
        "int g_sep4;\n" /* L10 */
        "int g_sep5;\n" /* L11 */
        "int g_sep6;\n" /* L12 */
        "int g_sep7;\n" /* L13 */
        "int g_sep8;\n" /* L14 */
        "int g_sep9;\n" /* L15 */
        "int g_sep10;\n" /* L16 */
        "int g_sep11;\n" /* L17 */
        "int g_sep12;\n" /* L18 */
        "int g_sep13;\n" /* L19 */
        "int g_sep14;\n" /* L20 */
        "int g_sep15;\n" /* L21 */
        "// match: 0x00401040\n" /* L22 */
        "void Foo::Beta()\n"     /* L23 */
        "{\n"                    /* L24 == PDB 24 (already aligned!) */
        "}\n";                   /* L25 */
    REQUIRE(fs_write_atomic(pin_path, orig_pin, sizeof orig_pin - 1));
    char *pin_argv[] = {pin_path, "--write"};
    CHECK_U64((u64)cmd_linealign(&ts, 2, pin_argv), 1); /* Alpha capped at +2 (L5 vs PDB 10) */
    {
        u8 *now = NULL;
        size_t nsz = 0;
        REQUIRE(fs_read(pin_path, &now, &nsz));
        CHECK(linealign_tokens_equal(orig_pin, sizeof orig_pin - 1, (const char *)now, nsz));
        StrList lines = str_split_lines((const char *)now, nsz);
        REQUIRE(lines.len >= 25);
        CHECK_STR(lines.data[4], "{");  /* Alpha moved from L3 -> L5 (+2) */
        CHECK_STR(lines.data[23], "{"); /* Beta STAYED at L24 (PDB 24) */
        strlist_free(&lines);
        free(now);
    }
    free(pin_path);

    for (int i = 0; i < T_COUNT; i++)
        if (ts.loaded[i]) tsv_free(&ts.t[i]);
    free(cpp_path), free(h_path), free(dir);
    return 0;
}

/* A UnitTest macro line: its constructor stands on it, PerformTest's `{` below. linecheck measures both, linealign moves
 * them together, and stop writes the constructor's stop at the line's end. */
/* stop and lift on a `// data:` at a definition's line end; a template's instances share their line's marks */
static int test_data_line_stop(void) {
    static const char src[] = "int g_x = 1; // data: 0x01A00000\n"
                              "template <class T>\n"
                              "int L<T>::s_i; // data: 0x01A00010, 0x01A00014\n"
                              "// data: 0x01A00020, 0x01A00024\n"
                              "template <class T> int L<T>::s_j;\n";
    StopPlan p;
    char *stopped = stop_insert_text(src, sizeof src - 1, 0x01A00000, 0, "data CRC", &p);
    REQUIRE(stopped != NULL && p.applied);
    CHECK(str_prefix(stopped, "int g_x = 1; // data: 0x01A00000 // stop: data CRC\ntemplate"));
    stop_plan_free(&p);
    char *lifted = stop_lift_text(stopped, strlen(stopped), 0x01A00000, &p);
    REQUIRE(lifted != NULL && p.applied);
    CHECK_STR(lifted, src);
    stop_plan_free(&p);
    free(stopped), free(lifted);
    static const u32 LISTED[] = {0x01A00010, 0x01A00014, 0x01A00020, 0x01A00024};
    for (size_t i = 0; i < COUNTOF(LISTED); i++) {
        stopped = stop_insert_text(src, sizeof src - 1, LISTED[i], 0, "data CRC", &p);
        CHECK(stopped == NULL && !p.applied && p.method && strstr(p.method, "lists several instances"));
        stop_plan_free(&p);
        free(stopped);
    }
    return 0;
}

static int test_unittest_line(const char *base_dir) {
    char *dir = path_join(base_dir, "unittest_line");
    REQUIRE(fs_mkdirs(dir));
    static const char funcs_tsv[] =
        "# va\trva\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\tfile\tline\tend_line\tret_type\tnparams\n"
        "0x00401000\t0x00001000\t32\t32\tgproc\tABTest::ABTest\t??0ABTest@@QAE@XZ\t0\tu.obj\tu.cpp\t4\t4\tvoid\t0\n"
        "0x00401040\t0x00001040\t32\t32\tgproc\tABTest::PerformTest\t?PerformTest@ABTest@@MAEXXZ\t0\tu.obj\tu.cpp\t5\t6\tvoid\t0\n";
    static const char lines_tsv[] = "# func_va\toffset\tline\tis_statement\tfile\tmod\tva\n"
                                    "0x00401000\t0\t4\t1\tu.cpp\t0\t0x00401000\n"
                                    "0x00401040\t0\t5\t1\tu.cpp\t0\t0x00401040\n";
    char *fp = path_join(dir, "functions.tsv"), *lp = path_join(dir, "lines.tsv"), *cpp = path_join(dir, "u.cpp");
    REQUIRE(fs_write_atomic(fp, funcs_tsv, sizeof funcs_tsv - 1));
    REQUIRE(fs_write_atomic(lp, lines_tsv, sizeof lines_tsv - 1));
    static const char exact[] = "int g_i;\n\n// match: 0x00401040\n"
                                "ASURA_UNITTEST_TEST(A, B) // data: 0x00404000 // match: 0x00401000\n{\n}\n";
    static const char above[] = "int g_i;\n// match: 0x00401040\n"
                                "ASURA_UNITTEST_TEST(A, B) // data: 0x00404000 // match: 0x00401000\n{\n}\n";
    Tables ts;
    memset(&ts, 0, sizeof ts);
    ts.dir = dir;
    char *argv[] = {cpp, "--write"};
    REQUIRE(fs_write_atomic(cpp, exact, sizeof exact - 1));
    CHECK_U64((u64)cmd_linecheck(&ts, 1, argv), 0);
    REQUIRE(fs_write_atomic(cpp, above, sizeof above - 1));
    CHECK_U64((u64)cmd_linecheck(&ts, 1, argv), 1);
    CHECK_U64((u64)cmd_linealign(&ts, 2, argv), 0);
    char *txt = NULL;
    REQUIRE(fs_read_text(cpp, &txt, NULL, NULL));
    CHECK_STR(txt, exact);
    free(txt);

    StopPlan p;
    char *stopped = stop_insert_text(exact, sizeof exact - 1, 0x00401000, 4, "CRC", &p);
    REQUIRE(stopped != NULL && p.applied);
    CHECK(strstr(stopped, "// data: 0x00404000 // match: 0x00401000 // stop: CRC\n{\n") != NULL);
    stop_plan_free(&p);
    char *lifted = stop_lift_text(stopped, strlen(stopped), 0x00401000, &p);
    REQUIRE(lifted != NULL && p.applied);
    CHECK_STR(lifted, exact);
    stop_plan_free(&p);
    free(stopped), free(lifted);
    static const char tight[] = "int g_i;\n// match: 0x00401040\nASURA_UNITTEST_TEST(A, B)\n{\n}\n";
    stopped = stop_insert_text(tight, sizeof tight - 1, 0x00401040, 4, "CRC", &p); /* the macro line stays */
    CHECK(stopped == NULL && !p.applied);
    stop_plan_free(&p);

    for (int i = 0; i < T_COUNT; i++)
        if (ts.loaded[i]) tsv_free(&ts.t[i]);
    free(fp), free(lp), free(cpp), free(dir);
    return 0;
}

/* linealign --statements: statements onto their PDB lines inside the body, nothing outside it moved, __LINE__ users
 * left where they are. */
static int test_linealign_statements(const char *base_dir) {
    char *dir = path_join(base_dir, "linealign_stmts");
    REQUIRE(fs_mkdirs(dir));
    static const char funcs_tsv[] =
        "# va\trva\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\tfile\tline\tend_line\tret_type\tnparams\n"
        "0x00401000\t0x00001000\t32\t32\tgproc\tFoo::Delta\t?Delta@Foo@@QAEXXZ\t0\tu.obj\tu.cpp\t3\t9\tvoid\t0\n"
        "0x00401040\t0x00001040\t32\t32\tgproc\tFoo::Eps\t?Eps@Foo@@QAEXXZ\t0\tu.obj\tu.cpp\t15\t19\tvoid\t0\n"
        "0x00401080\t0x00001080\t32\t32\tgproc\tFoo::Zeta\t?Zeta@Foo@@QAEXXZ\t0\tu.obj\tu.cpp\t24\t26\tvoid\t0\n";
    static const char lines_tsv[] =
        "# func_va\toffset\tline\tis_statement\tfile\tmod\tva\n"
        "0x00401000\t0\t3\t1\tu.cpp\t0\t0x00401000\n"
        "0x00401000\t8\t4\t1\tu.cpp\t0\t0x00401008\n"
        "0x00401000\t16\t6\t1\tu.cpp\t0\t0x00401010\n"
        "0x00401000\t20\t8\t1\tu.cpp\t0\t0x00401014\n"
        "0x00401000\t24\t9\t1\tu.cpp\t0\t0x00401018\n"
        "0x00401040\t0\t15\t1\tu.cpp\t0\t0x00401040\n"
        "0x00401040\t8\t16\t1\tu.cpp\t0\t0x00401048\n"
        "0x00401040\t16\t18\t1\tu.cpp\t0\t0x00401050\n"
        "0x00401040\t24\t19\t1\tu.cpp\t0\t0x00401058\n"
        "0x00401080\t0\t24\t1\tu.cpp\t0\t0x00401080\n"
        "0x00401080\t8\t25\t1\tu.cpp\t0\t0x00401088\n"
        "0x00401080\t24\t26\t1\tu.cpp\t0\t0x00401098\n";
    char *fp = path_join(dir, "functions.tsv"), *lp = path_join(dir, "lines.tsv");
    REQUIRE(fs_write_atomic(fp, funcs_tsv, sizeof funcs_tsv - 1));
    REQUIRE(fs_write_atomic(lp, lines_tsv, sizeof lines_tsv - 1));
    free(fp), free(lp);
    static const char orig[] =
        "// match: 0x00401000\n"         /* 1 */
        "void Foo::Delta()\n"            /* 2 */
        "{\n"                            /* 3: PDB 3 */
        "    int a = 1;\n"               /* 4: PDB 4 */
        "    a = 2;\n"                   /* 5 -> 6 */
        "    a = 3;\n"                   /* 6 -> 8 */
        "}\n"                            /* 7 -> 9 */
        "\n"                             /* 8: three blank lines absorb +2 */
        "\n"                             /* 9 */
        "\n"                             /* 10 */
        "// stays at 11\n"               /* 11 */
        "\n"                             /* 12 */
        "// match: 0x00401040\n"         /* 13 */
        "void Foo::Eps()\n"              /* 14 */
        "{\n"                            /* 15: PDB 15 */
        "    int b = 1;\n"               /* 16 */
        "    ASURA_ASSERT(b, \"b\");\n"  /* 17: PDB 18, a __LINE__ user: not moved */
        "}\n"                            /* 18 */
        "\n"                             /* 19 */
        "\n"                             /* 20 */
        "\n"                             /* 21 */
        "// match: 0x00401080\n"         /* 22 */
        "void Foo::Zeta()\n"             /* 23 */
        "{\n"                            /* 24: PDB 24 */
        "\n"                             /* 25 */
        "    Eps();\n"                   /* 26 -> 25 */
        "\n"                             /* 27 */
        "}\n";                           /* 28 -> 26, two blank lines below it then */
    char *path = path_join(dir, "u.cpp");
    REQUIRE(fs_write_atomic(path, orig, sizeof orig - 1));
    Tables ts;
    memset(&ts, 0, sizeof ts);
    ts.dir = dir;
    char *argv[] = {path, "--statements", "--write"};
    cmd_linealign(&ts, 3, argv);
    u8 *now = NULL;
    size_t nsz = 0;
    REQUIRE(fs_read(path, &now, &nsz));
    CHECK(linealign_tokens_equal(orig, sizeof orig - 1, (const char *)now, nsz));
    StrList lines = str_split_lines((const char *)now, nsz);
    REQUIRE(lines.len >= 28);
    CHECK_STR(lines.data[3], "    int a = 1;");
    CHECK_STR(lines.data[5], "    a = 2;");
    CHECK_STR(lines.data[7], "    a = 3;");
    CHECK_STR(lines.data[8], "}");
    CHECK_STR(lines.data[10], "// stays at 11");
    CHECK_STR(lines.data[16], "    ASURA_ASSERT(b, \"b\");"); /* Eps left as it was */
    CHECK_STR(lines.data[24], "    Eps();");
    CHECK_STR(lines.data[25], "}");
    CHECK_STR(lines.data[26], "");
    strlist_free(&lines);
    free(now);
    for (int i = 0; i < T_COUNT; i++)
        if (ts.loaded[i]) tsv_free(&ts.t[i]);
    free(path), free(dir);
    return 0;
}

static int test_fixture(const char *dir, const char *out) {
    char *pdb = path_join(dir, "pdbx_fixture.pdb"), *exe = path_join(dir, "pdbx_fixture.exe");
    if (!fs_is_file(pdb) || !fs_is_file(exe)) {
        printf("fixture part skipped: no %s\n", pdb);
        free(pdb), free(exe);
        return TEST_SKIP;
    }
    REQUIRE(pdbx_extract(pdb, exe, out, NULL));
    const char *inputs[] = {pdb, exe};
    CHECK(pdbx_tables_fresh(out, inputs, 2));
    Tsv t[T_COUNT];
    for (int i = 0; i < T_COUNT; i++) {
        char *path = xprintf("%s\\%s.tsv", out, PDBX_TABLES[i]);
        REQUIRE(tsv_load(&t[i], path));
        free(path);
    }
    const Tsv *f = &t[T_FUNCTIONS], *m = &t[T_MEMBERS], *l = &t[T_LOCALS], *v = &t[T_VTABLES], *g = &t[T_GLOBALS];

    /* calling conventions, signatures and the method column */
    i64 area = row(f, "name", "Shape::Area");
    CHECK_STR(cell(f, area, "sig"), "float __thiscall Shape::Area(float) const");
    CHECK_STR(cell(f, area, "callconv"), "__thiscall");
    CHECK_STR(cell(f, area, "method"), "member const");
    CHECK_STR(cell(f, area, "class"), "Shape");
    CHECK_STR(cell(f, area, "kind"), "gproc");
    CHECK_STR(cell(f, area, "mangled"), "?Area@Shape@@QBEMM@Z");
    CHECK_STR(cell(f, row(f, "name", "Base::Set"), "method"), "member");
    CHECK_STR(cell(f, row(f, "name", "StdcallHelper"), "sig"),
              "HRESULT __stdcall StdcallHelper(const char *const, Colour)");
    CHECK_STR(cell(f, row(f, "name", "StdcallHelper"), "kind"), "lproc");
    CHECK_STR(cell(f, row(f, "name", "FastHelper"), "callconv"), "__fastcall");
    CHECK_STR(cell(f, row(f, "name", "fixture_entry"), "callconv"), "__cdecl");
    /* lines: the opening and the closing brace */
    i64 get = row(f, "name", "Base::Get");
    CHECK_STR(cell(f, get, "line"), "38");
    CHECK_STR(cell(f, get, "end_line"), "40");
    CHECK(str_isuffix(cell(f, get, "file"), "pdbx_fixture.cpp"));

    /* locals: parameters, nested blocks, a function-local static */
    const char *area_va = cell(f, area, "va");
    CHECK_STR(cell(l, row2(l, "func_va", area_va, "name", "fScale"), "param"), "1");
    CHECK_STR(cell(l, row2(l, "func_va", area_va, "name", "fResult"), "param"), "0");
    CHECK_STR(cell(l, row2(l, "func_va", area_va, "name", "i"), "depth"), "1");
    CHECK_STR(cell(l, row2(l, "func_va", area_va, "name", "fStep"), "depth"), "2");
    CHECK_STR(cell(l, row2(l, "func_va", area_va, "name", "fStep"), "decl"), "float fStep");
    CHECK_STR(cell(l, row2(l, "func_va", cell(f, row(f, "name", "fixture_entry"), "va"), "name", "s_iCalls"), "decl"),
              "static int s_iCalls");
    CHECK_STR(cell(l, row2(l, "func_va", cell(f, row(f, "name", "StdcallHelper"), "va"), "name", "szName"), "decl"),
              "const char *const szName");

    /* members: bit fields, arrays, pointers to functions and members, the primitives, an enum */
    CHECK_STR(cell(m, row2(m, "owner", "Shape", "name", "m_uLayer"), "decl"), "unsigned int m_uLayer : 3");
    CHECK_STR(cell(m, row2(m, "owner", "Shape", "name", "m_uLayer"), "bitpos"), "1");
    CHECK_STR(cell(m, row2(m, "owner", "Shape", "name", "m_uLayer"), "bitlen"), "3");
    CHECK_STR(cell(m, row2(m, "owner", "Shape", "name", "m_aucBytes"), "decl"), "unsigned char m_aucBytes[4]");
    CHECK_STR(cell(m, row2(m, "owner", "Shape", "name", "m_wcLetter"), "decl"), "wchar_t m_wcLetter");
    CHECK_STR(cell(m, row2(m, "owner", "Shape", "name", "m_iBig"), "decl"), "__int64 m_iBig");
    CHECK_STR(cell(m, row2(m, "owner", "Shape", "name", "m_bFlag"), "decl"), "bool m_bFlag");
    CHECK_STR(cell(m, row2(m, "owner", "Shape", "name", "m_pfnCallback"), "decl"),
              "void (__cdecl *m_pfnCallback)(int, const char *)");
    CHECK_STR(cell(m, row2(m, "owner", "Shape", "name", "m_pmfGetter"), "decl"),
              "int (__thiscall Shape::*m_pmfGetter)() const");
    CHECK_STR(cell(m, row2(m, "owner", "Shape", "name", "m_iBig"), "offset"), "24");
    CHECK_STR(cell(m, row2(m, "owner", "Shape", "name", "s_iCount"), "kind"), "static");
    CHECK_STR(cell(m, row2(m, "owner", "Shape", "kind", "base"), "decl"), "public Base");
    CHECK_STR(cell(m, row2(m, "owner", "Base", "name", "Set"), "decl"), "virtual void Set(int)");
    CHECK_STR(cell(m, row2(m, "owner", "Base", "name", "Set"), "vtoff"), "4");
    CHECK_STR(cell(m, row2(m, "owner", "Colour", "name", "COLOUR_BIG"), "offset"), "2147483647");
    CHECK_STR(cell(m, row2(m, "owner", "Shape", "decl", "Shape()"), "kind"), "method");

    /* vtables, followed through the incremental-link thunks */
    i64 slot = row2(v, "class", "Shape", "slot", "1");
    CHECK_STR(cell(v, slot, "target_name"), "Base::Set");
    CHECK_STR(cell(v, slot, "target_va"), cell(f, row(f, "name", "Base::Set"), "va"));
    CHECK(*cell(v, slot, "thunk_va"));
    CHECK_STR(cell(v, row2(v, "class", "Shape", "slot", "0"), "target_name"), "Shape::Get");
    CHECK(t[T_THUNKS].nrows >= 8);

    /* xrefs: fixture_entry calls the static FastHelper directly, Shape::Get through its incremental-link thunk, and\n     * takes the addresses of two globals */
    const Tsv *x = &t[T_XREFS];
    const char *fast = cell(f, row(f, "name", "FastHelper"), "va"), *entry = cell(f, row(f, "name", "fixture_entry"), "va");
    i64 xr = row2(x, "target_va", fast, "kind", "call");
    REQUIRE(xr >= 0);
    CHECK_STR(cell(x, xr, "func_va"), entry);
    CHECK_STR(cell(x, xr, "via"), "");
    CHECK_STR(cell(x, xr, "target_off"), "0");
    CHECK(strtoul(cell(x, xr, "va"), NULL, 16) > strtoul(entry, NULL, 16));
    const char *shape_get = cell(f, row(f, "name", "Shape::Get"), "va");
    i64 xg = row2(x, "target_va", shape_get, "func_va", entry);
    REQUIRE(xg >= 0);
    CHECK_STR(cell(x, xg, "via"), cell(&t[T_THUNKS], row(&t[T_THUNKS], "target_va", shape_get), "va"));
    i64 xc = row2(x, "target_va", cell(g, row(g, "name", "s_iCalls"), "va"), "func_va", entry);
    REQUIRE(xc >= 0);
    CHECK_STR(cell(x, xc, "kind"), "addr");
    CHECK(row2(x, "target_va", cell(f, row(f, "name", "StdcallHelper"), "va"), "func_va", entry) >= 0);
    CHECK(row(x, "target_va", cell(f, row(f, "name", "Shape::Area"), "va")) < 0); /* nobody calls it */

    /* the commands over those tables */
    Tables ts;
    memset(&ts, 0, sizeof ts);
    ts.dir = (char *)out;
    ts.exe = exe;
    char *to_fast[] = {"FastHelper"}, *from_entry[] = {"--from", "fixture_entry"}, *nobody[] = {"Shape::Area"},
         *unknown[] = {"NoSuchFunction"};
    CHECK_U64((u64)cmd_xref(&ts, 1, to_fast), 0);
    CHECK_U64((u64)cmd_xref(&ts, 2, from_entry), 0);
    CHECK_U64((u64)cmd_xref(&ts, 1, nobody), 0);
    CHECK_U64((u64)cmd_xref(&ts, 1, unknown), 1);
    /* batched func, module --cards, and data */
    char *batch_fn[] = {"Base::Get", "Shape::Get"};
    CHECK_U64((u64)cmd_func(&ts, 2, batch_fn), 0);
    char *mod_cards[] = {"pdbx_fixture.obj", "--cards"};
    CHECK_U64((u64)cmd_module(&ts, 2, mod_cards), 0);
    char *data_typed[] = {"Shape::s_iCount"};
    CHECK_U64((u64)cmd_data(&ts, 1, data_typed), 0);
    char *data_raw[] = {"Shape::s_iCount", "--as", "int", "--count", "1"};
    CHECK_U64((u64)cmd_data(&ts, 5, data_raw), 0);
    char *data_missing[] = {"NoSuchGlobalSymbol"};
    CHECK_U64((u64)cmd_data(&ts, 1, data_missing), 1);
    for (int i = 0; i < T_COUNT; i++)
        if (ts.loaded[i]) tsv_free(&ts.t[i]);

    /* globals: a static member, a function-local static */
    CHECK_STR(cell(g, row(g, "name", "Shape::s_iCount"), "decl"), "int Shape::s_iCount");
    CHECK_STR(cell(g, row(g, "name", "s_iCalls"), "func_va"), cell(f, row(f, "name", "fixture_entry"), "va"));
    CHECK_STR(cell(&t[T_TYPES], row(&t[T_TYPES], "name", "Shape"), "kind"), "class");

    /* files: the source with its checksum and line entries; every module's files in order, every row complete */
    const Tsv *fl = &t[T_FILES];
    i64 src = -1;
    for (size_t r = 0; r < fl->nrows; r++)
        if (str_isuffix(cell(fl, (i64)r, "file"), "pdbx_fixture.cpp")) src = (i64)r;
    REQUIRE(src >= 0);
    CHECK(!strcmp(cell(fl, src, "checksum_kind"), "md5") || !strcmp(cell(fl, src, "checksum_kind"), "sha1") ||
          !strcmp(cell(fl, src, "checksum_kind"), "sha256"));
    CHECK(*cell(fl, src, "checksum_hex") != 0);
    CHECK(strtoul(cell(fl, src, "lines"), NULL, 10) > 0);
    CHECK(*cell(fl, src, "object") != 0);
    u64 total = 0;
    for (size_t r = 0; r < t[T_MODULES].nrows; r++) total += strtoull(cell(&t[T_MODULES], (i64)r, "nfiles"), NULL, 10);
    CHECK_U64(fl->nrows, total);

    int rc = test_header(out, &t[0]);
    if (!rc) rc = test_lift(out, exe, &t[0]);
    if (!rc) rc = test_place(out, exe, &t[0]);
    if (!rc) rc = test_module_aware_types(out);
    if (!rc) rc = test_union_bitfields(out);
    if (!rc) rc = test_linealign(out);
    if (!rc) rc = test_linealign_statements(out);
    for (int i = 0; i < T_COUNT; i++) tsv_free(&t[i]);
    free(pdb), free(exe);
    return rc;
}

static int test_pick_busy(void) {
    StrBuf sb = {0};
    sb_puts(&sb, "lane 1: 2 modules, effort 100, 55 missing headers to write\r\n");
    sb_puts(&sb, "   123  Foo_Unit.obj  10 procs 500 bytes  score 50.0\r\n");
    sb_puts(&sb, "   124  Bar_Unit.obj, Baz_Unit.obj\r\n");
    for (u32 i = 0; i < 55; i++) {
        if (i == 50) sb_printf(&sb, "    writes\tsrc/Asura/Independent/Hdr_%02u.h\r\n", i);
        else if (i == 51) sb_printf(&sb, "    writes  E:\\repo\\src\\Asura\\Independent\\Hdr_%02u.h\r\n", i);
        else sb_printf(&sb, "    writes  src\\Asura\\Independent\\Hdr_%02u.h\r\n", i);
    }
    sb_puts(&sb, "    writes  ... 12 more\r\n");
    sb_puts(&sb, "deferred (their missing headers belong to more than one lane): 1 modules: Def_Unit.obj\r\n");
    sb_puts(&sb, "held (they need a header a running lane writes): 1 modules: Held_Unit.obj\r\n");

    StrMap objs = {0}, hdrs = {0};
    pick_parse_busy_text(sb_cstr(&sb), sb.len, "E:\\repo\\", &objs, &hdrs);

    CHECK(smap_get(&objs, "foo_unit.obj") != NULL);
    CHECK(smap_get(&objs, "bar_unit.obj") != NULL);
    CHECK(smap_get(&objs, "baz_unit.obj") != NULL);
    CHECK(smap_get(&objs, "def_unit.obj") == NULL);
    CHECK(smap_get(&objs, "held_unit.obj") == NULL);
    for (u32 i = 0; i < 55; i++) {
        char *key = xprintf("src\\asura\\independent\\hdr_%02u.h", i);
        CHECK(smap_get(&hdrs, key) != NULL);
        free(key);
    }
    CHECK(smap_get(&hdrs, "... 12 more") == NULL);
    smap_free(&objs);
    smap_free(&hdrs);
    sb_free(&sb);
    return 0;
}

/* Declaration bank fixes: top-level const stripping & src header scanning, array-of-unnamed-union unwrapping,
 * covariant virtual returns, 1-instance template explicit specialisation (+ nested template + ?$ skip),
 * generalized template nested classes, diamond C4250 pragma, and -2147483648 enum literal. */
static int test_bank_fixes(const char *base_dir) {
    /* 1. Parameter top-level const/volatile stripping */
    {
        char *s1 = bank_strip_decl_top_cv(
            "virtual void Foo(const int a, float const b, const Bar * const p, const Bar &r, const float v[3], Box<const int> x) const");
        CHECK_STR(s1, "virtual void Foo(int a, float b, const Bar * p, const Bar &r, const float v[3], Box<const int> x) const");
        free(s1);
    }

    char *dir = path_join(base_dir, "bank_fixes");
    char *out_dir = path_join(dir, "out");
    REQUIRE(fs_mkdirs(dir));
    REQUIRE(fs_mkdirs(out_dir));

    /* 2. Existing src\ header virtual method top-level const bitmask scanner */
    {
        char *hdr_path = path_join(dir, "SrcBase.h");
        static const char src_hdr[] =
            "#pragma once\n"
            "class SrcBase {\n"
            "public:\n"
            "    enum Mode { M0 = 0 };\n"
            "    virtual bool Check(const Mode m, const bool flag = false) const = 0;\n"
            "    virtual void Change(const unsigned int uGuid) { m_u = uGuid; }\n"
            "    virtual void Mix(const SrcBase *p, const bool a, float b, const float c) = 0;\n"
            "private:\n"
            "    unsigned int m_u;\n"
            "};\n";
        REQUIRE(fs_write_atomic(hdr_path, src_hdr, sizeof src_hdr - 1));
        u64 mask = 0;
        REQUIRE(bank_scan_header_const_mask(hdr_path, "SrcBase", "Check", 2, true, &mask));
        CHECK_U64(mask, 3); /* bits 0 and 1 */
        REQUIRE(bank_scan_header_const_mask(hdr_path, "SrcBase", "Change", 1, false, &mask));
        CHECK_U64(mask, 1); /* bit 0 */
        REQUIRE(bank_scan_header_const_mask(hdr_path, "SrcBase", "Mix", 4, false, &mask));
        CHECK_U64(mask, (1ULL << 1) | (1ULL << 3)); /* p is pointee const, b is non-const, a and c are top-level const */
        free(hdr_path);
    }

    /* 3. End-to-end cmd_header_bank over synthetic PDB TSV tables */
    REQUIRE(write_tsv(dir, "modules.tsv",
                      "# mod\tobject\tobj_path\tsource\tcwd\tcmd\tlibrary\n"
                      "0\tsynth.obj\tC:\\\\out\\\\synth.obj\tC:\\\\SourceCode\\\\ASURA_ROOT\\\\Asura\\\\Independent\\\\Core\\\\Synth.cpp\tC:\\\\\t-Od -YuPCH.h\t\n"
                      "1\tdummy.obj\tC:\\\\out\\\\dummy.obj\tC:\\\\SourceCode\\\\ASURA_ROOT\\\\Project\\\\SniperV2\\\\Game\\\\Independent\\\\Dummy.cpp\tC:\\\\\t-Od -YuPCH.h\t\n"));
    REQUIRE(write_tsv(dir, "files.tsv",
                      "# mod\tobject\tfile\tchecksum_kind\tchecksum_hex\tlines\n"
                      "0\tsynth.obj\tc:\\\\sourcecode\\\\asura_root\\\\asura\\\\independent\\\\core\\\\synth.cpp\tmd5\t00\t10\n"
                      "0\tsynth.obj\tc:\\\\sourcecode\\\\asura_root\\\\asura\\\\independent\\\\core\\\\synth_retbase.h\tmd5\t00\t1\n"
                      "0\tsynth.obj\tc:\\\\sourcecode\\\\asura_root\\\\asura\\\\independent\\\\core\\\\synth_retderived.h\tmd5\t00\t1\n"
                      "0\tsynth.obj\tc:\\\\sourcecode\\\\asura_root\\\\asura\\\\independent\\\\core\\\\synth_cover.h\tmd5\t00\t1\n"
                      "0\tsynth.obj\tc:\\\\sourcecode\\\\asura_root\\\\asura\\\\independent\\\\core\\\\synth_seq.h\tmd5\t00\t1\n"
                      "0\tsynth.obj\tc:\\\\sourcecode\\\\asura_root\\\\asura\\\\independent\\\\core\\\\synth_lib.h\tmd5\t00\t1\n"
                      "0\tsynth.obj\tc:\\\\sourcecode\\\\asura_root\\\\asura\\\\independent\\\\core\\\\synth_diamond.h\tmd5\t00\t1\n"));
    REQUIRE(write_tsv(dir, "types.tsv",
                      "# ti_hex\tkind\tname\tsize\tfwdref\tunique\tfields_hex\tdetail\tcomplete_hex\tproperty_hex\tndefs\n"
                      /* Contiguous type indices 0x1000..0x1012 (matches real TPI invariant used by type_row) */
                      "0x1000\tunion\tSynth_Cover::<unnamed-type-m_flags>\t1\t0\t\t0x2000\tcount=1\t\t0x0000\t1\n"
                      "0x1001\tarray\tSynth_Cover::<unnamed-type-m_flags> [2]\t2\t0\t\t\telem=0x1000 index=0x0075 count=2\t\t0x0000\t0\n"
                      "0x1002\tclass\tSynth_Cover\t4\t0\tVSynth_Cover@@\t0x2002\tcount=3\t\t0x0200\t1\n"
                      "0x1003\tenum\tSynth_Cover::Flags\t4\t0\tW4Flags@Synth_Cover@@\t0x2003\tcount=1\t\t0x0200\t1\n"
                      "0x1004\tclass\tSynth_RetBase\t4\t0\tVSynth_RetBase@@\t0x2004\tcount=1\t\t0x0200\t1\n"
                      "0x1005\tclass\tSynth_RetDerived\t4\t0\tVSynth_RetDerived@@\t0x2005\tcount=1\t\t0x0200\t1\n"
                      "0x1006\tclass\tSynth_SysBase\t4\t0\tVSynth_SysBase@@\t0x2006\tcount=1\t\t0x0200\t1\n"
                      "0x1007\tclass\tSynth_SysDerived\t4\t0\tVSynth_SysDerived@@\t0x2007\tcount=2\t\t0x0200\t1\n"
                      "0x1008\tclass\tSynth_SeqT<void>::Node<void>\t4\t0\tV?$Node@X@?$Synth_SeqT@X@@\t0x2008\tcount=2\t\t0x0200\t1\n"
                      "0x1009\tclass\tSynth_SeqT<void>\t4\t0\tV?$Synth_SeqT@X@@\t0x2009\tcount=3\t\t0x0200\t1\n"
                      "0x100A\tclass\tSynth_Seq\t4\t0\tVSynth_Seq@@\t0x200A\tcount=1\t\t0x0200\t1\n"
                      "0x100B\tclass\tSynth_Lib<Synth_RetBase>\t4\t0\tV?$Synth_Lib@VSynth_RetBase@@@@\t0x200B\tcount=2\t\t0x0200\t1\n"
                      "0x100C\tclass\tSynth_Lib<Synth_RetDerived>\t4\t0\tV?$Synth_Lib@VSynth_RetDerived@@@@\t0x200C\tcount=2\t\t0x0200\t1\n"
                      "0x100D\tclass\tSynth_Lib<Synth_RetDerived>::Functor\t4\t0\tVFunctor@?$Synth_Lib@VSynth_RetDerived@@@@\t0x200D\tcount=2\t\t0x0200\t1\n"
                      "0x100E\tclass\tSynth_VRoot\t4\t0\tVSynth_VRoot@@\t0x200E\tcount=1\t\t0x0200\t1\n"
                      "0x100F\tclass\tSynth_VLeft\t8\t0\tVSynth_VLeft@@\t0x200F\tcount=1\t\t0x0200\t1\n"
                      "0x1010\tclass\tSynth_VRight\t8\t0\tVSynth_VRight@@\t0x2010\tcount=1\t\t0x0200\t1\n"
                      "0x1011\tclass\tSynth_Diamond\t12\t0\tVSynth_Diamond@@\t0x2011\tcount=3\t\t0x0200\t1\n"
                      "0x1012\tmfunction\tvoid __thiscall()\t0\t0\t\t\tret=0x0003 class=0x1002 call=__thiscall nparams=0\t\t\t\n"));
    REQUIRE(write_tsv(dir, "members.tsv",
                      "# owner_ti_hex\towner\tkind\toffset\ttype_hex\ttype_name\tname\tattr\tvtoff\tdecl\tbitpos\tbitlen\n"
                      "0x1000\tSynth_Cover::<unnamed-type-m_flags>\tmember\t0\t0x0020\tunsigned char\tm_ucRaw\tpublic\t\tunsigned char m_ucRaw\t\t\n"
                      "0x1002\tSynth_Cover\tnested\t\t0x1003\tSynth_Cover::Flags\tFlags\tpublic\t\tenum Flags\t\t\n"
                      "0x1002\tSynth_Cover\tmember\t0\t0x1001\tSynth_Cover::<unnamed-type-m_flags> [2]\tm_flags\tpublic\t\tSynth_Cover::<unnamed-type-m_flags> m_flags[2]\t\t\n"
                      "0x1002\tSynth_Cover\tonemethod\t\t0x1012\tvoid __thiscall(const int)\tTouch\tpublic\t\tvoid Touch(const int)\t\t\n"
                      "0x1003\tSynth_Cover::Flags\tenumerate\t\t\t\tFLAG_MIN\t\t\tFLAG_MIN = -2147483648\t\t\n"
                      "0x1004\tSynth_RetBase\tmember\t0\t0x0074\tint\tm_a\tpublic\t\tint m_a\t\t\n"
                      "0x1005\tSynth_RetDerived\tbase\t0\t0x1004\tSynth_RetBase\t\tpublic\t\tpublic Synth_RetBase\t\t\n"
                      "0x1006\tSynth_SysBase\tonemethod\t\t0x1012\tSynth_RetBase * __thiscall()\tMake\tpublic virtual intro\t0\tvirtual Synth_RetBase *Make()\t\t\n"
                      "0x1007\tSynth_SysDerived\tbase\t0\t0x1006\tSynth_SysBase\t\tpublic\t\tpublic Synth_SysBase\t\t\n"
                      "0x1007\tSynth_SysDerived\tonemethod\t\t0x1012\tSynth_RetDerived * __thiscall()\tMake\tpublic virtual\t\tvirtual Synth_RetDerived *Make()\t\t\n"
                      "0x1008\tSynth_SeqT<void>::Node<void>\tonemethod\t\t0x1012\tvoid __thiscall()\tNode<void>\tpublic\t\tNode<void>()\t\t\n"
                      "0x1008\tSynth_SeqT<void>::Node<void>\tmember\t0\t0x0074\tint\tm_id\tpublic\t\tint m_id\t\t\n"
                      "0x1009\tSynth_SeqT<void>\tnested\t\t0x1008\tSynth_SeqT<void>::Node<void>\t?$Node@X\tpublic\t\ttypedef Synth_SeqT<void>::Node<void> ?$Node@X\t\t\n"
                      "0x1009\tSynth_SeqT<void>\tonemethod\t\t0x1012\tvoid __thiscall()\tSynth_SeqT<void>\tpublic\t\tSynth_SeqT<void>()\t\t\n"
                      "0x1009\tSynth_SeqT<void>\tmember\t0\t0x0074\tint\tm_n\tpublic\t\tint m_n\t\t\n"
                      "0x100A\tSynth_Seq\tbase\t0\t0x1009\tSynth_SeqT<void>\t\tpublic\t\tpublic Synth_SeqT<void>\t\t\n"
                      "0x100B\tSynth_Lib<Synth_RetBase>\tmember\t0\t0x0074\tSynth_RetBase *\tm_p\tpublic\t\tSynth_RetBase *m_p\t\t\n"
                      "0x100B\tSynth_Lib<Synth_RetBase>\tonemethod\t\t0x1012\tvoid __thiscall(const int)\tAdd\tpublic\t\tvoid Add(const int)\t\t\n"
                      "0x100C\tSynth_Lib<Synth_RetDerived>\tmember\t0\t0x0074\tSynth_RetDerived *\tm_p\tpublic\t\tSynth_RetDerived *m_p\t\t\n"
                      "0x100C\tSynth_Lib<Synth_RetDerived>\tonemethod\t\t0x1012\tvoid __thiscall(const int)\tAdd\tpublic\t\tvoid Add(const int)\t\t\n"
                      "0x100D\tSynth_Lib<Synth_RetDerived>::Functor\tonemethod\t\t0x1012\tvoid __thiscall(const Synth_RetDerived &)\tRun\tpublic virtual intro\t0\tvirtual void Run(const Synth_RetDerived &)\t\t\n"
                      "0x100D\tSynth_Lib<Synth_RetDerived>::Functor\tmember\t0\t0x1004\tSynth_RetBase\tm_dep\tpublic\t\tSynth_RetBase m_dep\t\t\n"
                      "0x100E\tSynth_VRoot\tmember\t0\t0x0074\tint\tm_r\tpublic\t\tint m_r\t\t\n"
                      "0x100F\tSynth_VLeft\tvbase\t0\t0x100E\tSynth_VRoot\t\tpublic\t\tpublic virtual Synth_VRoot\t\t\n"
                      "0x1010\tSynth_VRight\tvbase\t0\t0x100E\tSynth_VRoot\t\tpublic\t\tpublic virtual Synth_VRoot\t\t\n"
                      "0x1011\tSynth_Diamond\tbase\t0\t0x100F\tSynth_VLeft\t\tpublic\t\tpublic Synth_VLeft\t\t\n"
                      "0x1011\tSynth_Diamond\tbase\t4\t0x1010\tSynth_VRight\t\tpublic\t\tpublic Synth_VRight\t\t\n"
                      "0x1011\tSynth_Diamond\tivbase\t8\t0x100E\tSynth_VRoot\t\tpublic\t\tpublic virtual Synth_VRoot\t\t\n"));
    REQUIRE(write_tsv(dir, "functions.tsv",
                      "# va\trva\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\tfile\tline\tend_line\ttype_hex\tsig\tdbg_start\tdbg_end\tframe_size\tframe_flags_hex\tcallconv\tret_type\tnparams\tclass\tmethod\n"
                      "0x00401000\t0x1000\t16\t16\tgproc\tSynth_RetBase::F\t?F@Synth_RetBase@@QAEXXZ\t0\tsynth.obj\tc:\\\\sourcecode\\\\asura_root\\\\asura\\\\independent\\\\core\\\\synth_retbase.h\t10\t11\t0x1012\tvoid Synth_RetBase::F()\t0\t16\t0\t0x0\t__thiscall\tvoid\t0\tSynth_RetBase\tmember\n"
                      "0x00401010\t0x1010\t16\t16\tgproc\tSynth_RetDerived::F\t?F@Synth_RetDerived@@QAEXXZ\t0\tsynth.obj\tc:\\\\sourcecode\\\\asura_root\\\\asura\\\\independent\\\\core\\\\synth_retderived.h\t10\t11\t0x1012\tvoid Synth_RetDerived::F()\t0\t16\t0\t0x0\t__thiscall\tvoid\t0\tSynth_RetDerived\tmember\n"
                      "0x00401020\t0x1020\t16\t16\tgproc\tSynth_Cover::Touch\t?Touch@Synth_Cover@@QAEXH@Z\t0\tsynth.obj\tc:\\\\sourcecode\\\\asura_root\\\\asura\\\\independent\\\\core\\\\synth_cover.h\t10\t11\t0x1012\tvoid Synth_Cover::Touch(int)\t0\t16\t0\t0x0\t__thiscall\tvoid\t1\tSynth_Cover\tmember\n"
                      "0x00401030\t0x1030\t16\t16\tgproc\tSynth_SysBase::Make\t?Make@Synth_SysBase@@UAEPAVSynth_RetBase@@XZ\t0\tsynth.obj\tc:\\\\sourcecode\\\\asura_root\\\\asura\\\\independent\\\\core\\\\synth_cover.h\t20\t21\t0x1012\tSynth_RetBase *Synth_SysBase::Make()\t0\t16\t0\t0x0\t__thiscall\tSynth_RetBase *\t0\tSynth_SysBase\tmember\n"
                      "0x00401040\t0x1040\t16\t16\tgproc\tSynth_SysDerived::Make\t?Make@Synth_SysDerived@@UAEPAVSynth_RetDerived@@XZ\t0\tsynth.obj\tc:\\\\sourcecode\\\\asura_root\\\\asura\\\\independent\\\\core\\\\synth_cover.h\t30\t31\t0x1012\tSynth_RetDerived *Synth_SysDerived::Make()\t0\t16\t0\t0x0\t__thiscall\tSynth_RetDerived *\t0\tSynth_SysDerived\tmember\n"
                      "0x00401050\t0x1050\t16\t16\tgproc\tSynth_SeqT<void>::Synth_SeqT<void>\t??0?$Synth_SeqT@X@@QAE@XZ\t0\tsynth.obj\tc:\\\\sourcecode\\\\asura_root\\\\asura\\\\independent\\\\core\\\\synth_seq.h\t10\t11\t0x1012\tvoid Synth_SeqT<void>::Synth_SeqT<void>()\t0\t16\t0\t0x0\t__thiscall\tvoid\t0\tSynth_SeqT<void>\tmember\n"
                      "0x00401060\t0x1060\t16\t16\tgproc\tSynth_Seq::F\t?F@Synth_Seq@@QAEXXZ\t0\tsynth.obj\tc:\\\\sourcecode\\\\asura_root\\\\asura\\\\independent\\\\core\\\\synth_seq.h\t20\t21\t0x1012\tvoid Synth_Seq::F()\t0\t16\t0\t0x0\t__thiscall\tvoid\t0\tSynth_Seq\tmember\n"
                      "0x00401070\t0x1070\t16\t16\tgproc\tSynth_Lib<Synth_RetBase>::Add\t?Add@?$Synth_Lib@VSynth_RetBase@@@@QAEXH@Z\t0\tsynth.obj\tc:\\\\sourcecode\\\\asura_root\\\\asura\\\\independent\\\\core\\\\synth_lib.h\t10\t11\t0x1012\tvoid Synth_Lib<Synth_RetBase>::Add(int)\t0\t16\t0\t0x0\t__thiscall\tvoid\t1\tSynth_Lib<Synth_RetBase>\tmember\n"
                      "0x00401080\t0x1080\t16\t16\tgproc\tSynth_VRoot::F\t?F@Synth_VRoot@@QAEXXZ\t0\tsynth.obj\tc:\\\\sourcecode\\\\asura_root\\\\asura\\\\independent\\\\core\\\\synth_diamond.h\t10\t11\t0x1012\tvoid Synth_VRoot::F()\t0\t16\t0\t0x0\t__thiscall\tvoid\t0\tSynth_VRoot\tmember\n"
                      "0x00401090\t0x1090\t16\t16\tgproc\tSynth_VLeft::F\t?F@Synth_VLeft@@QAEXXZ\t0\tsynth.obj\tc:\\\\sourcecode\\\\asura_root\\\\asura\\\\independent\\\\core\\\\synth_diamond.h\t20\t21\t0x1012\tvoid Synth_VLeft::F()\t0\t16\t0\t0x0\t__thiscall\tvoid\t0\tSynth_VLeft\tmember\n"
                      "0x004010A0\t0x10A0\t16\t16\tgproc\tSynth_VRight::F\t?F@Synth_VRight@@QAEXXZ\t0\tsynth.obj\tc:\\\\sourcecode\\\\asura_root\\\\asura\\\\independent\\\\core\\\\synth_diamond.h\t30\t31\t0x1012\tvoid Synth_VRight::F()\t0\t16\t0\t0x0\t__thiscall\tvoid\t0\tSynth_VRight\tmember\n"
                      "0x004010B0\t0x10B0\t16\t16\tgproc\tSynth_Diamond::F\t?F@Synth_Diamond@@QAEXXZ\t0\tsynth.obj\tc:\\\\sourcecode\\\\asura_root\\\\asura\\\\independent\\\\core\\\\synth_diamond.h\t40\t41\t0x1012\tvoid Synth_Diamond::F()\t0\t16\t0\t0x0\t__thiscall\tvoid\t0\tSynth_Diamond\tmember\n"));
    REQUIRE(write_tsv(dir, "locals.tsv", "# func_va\tkind\toffset\tregister\ttype_hex\ttype_name\tname\tdepth\tlength\tdecl\tva\tvalue\tparam\n"));
    REQUIRE(write_tsv(dir, "globals.tsv", "# va\trva\tkind\tname\ttype_hex\ttype_name\tmod\tfunc_va\tsize\tcontrib_mod\tdecl\n"));
    REQUIRE(write_tsv(dir, "vtables.tsv", "# va\tname\tclass\tslot\tslot_va\ttarget_va\ttarget_name\tthunk_va\tfor_class\n"));

    Tables ts;
    memset(&ts, 0, sizeof ts);
    ts.dir = dir;
    char *argv[] = {"--bank", "--all", "--out", out_dir};
    CHECK_U64((u64)cmd_header_bank(&ts, 4, argv), 0);

    /* Verify Synth_Cover.h: unnamed union array unwrapped, -2147483648 rewritten, top-level const stripped,
     * covariant virtual return #includes Synth_RetDerived.h */
    {
        char *p = path_join(out_dir, "Asura\\Independent\\Core\\Synth_Cover.h");
        char *txt = NULL;
        REQUIRE(fs_read_text(p, &txt, NULL, NULL));
        CHECK(strstr(txt, "<unnamed-type-") == NULL);
        CHECK(strstr(txt, "} m_flags[2];") != NULL);
        CHECK(strstr(txt, "FLAG_MIN = (-2147483647 - 1),") != NULL);
        CHECK(strstr(txt, "void Touch(int);") != NULL);
        CHECK(strstr(txt, "#include \"Core/Synth_RetDerived.h\"") != NULL);
        free(txt), free(p);
    }
    /* Verify Synth_Seq.h: 1-instance explicit specialisation + nested Node<void> + ?$ skipped + ctor stripped */
    {
        char *p = path_join(out_dir, "Asura\\Independent\\Core\\Synth_Seq.h");
        char *txt = NULL;
        REQUIRE(fs_read_text(p, &txt, NULL, NULL));
        CHECK(strstr(txt, "template <typename T> class Synth_SeqT;") != NULL);
        CHECK(strstr(txt, "template <>") != NULL);
        CHECK(strstr(txt, "class Synth_SeqT<void>") != NULL);
        CHECK(strstr(txt, "template <typename T> class Node;") != NULL);
        CHECK(strstr(txt, "class Node<void>") != NULL);
        CHECK(strstr(txt, "Node();") != NULL);
        CHECK(strstr(txt, "Synth_SeqT();") != NULL);
        CHECK(strstr(txt, "?$Node@X") == NULL);
        free(txt), free(p);
    }
    /* Verify Synth_Lib.h: generalized nested class Functor defined completely + #includes Synth_RetBase.h */
    {
        char *p = path_join(out_dir, "Asura\\Independent\\Core\\Synth_Lib.h");
        char *txt = NULL;
        REQUIRE(fs_read_text(p, &txt, NULL, NULL));
        CHECK(strstr(txt, "#include \"Core/Synth_RetBase.h\"") != NULL);
        CHECK(strstr(txt, "class Functor {") != NULL);
        CHECK(strstr(txt, "virtual void Run(const T &);") != NULL);
        CHECK(strstr(txt, "Synth_RetBase m_dep;") != NULL);
        CHECK(strstr(txt, "void Add(int);") != NULL);
        free(txt), free(p);
    }
    /* Verify Synth_Diamond.h: C4250 pragma wrapper around diamond class only */
    {
        char *p = path_join(out_dir, "Asura\\Independent\\Core\\Synth_Diamond.h");
        char *txt = NULL;
        REQUIRE(fs_read_text(p, &txt, NULL, NULL));
        CHECK(strstr(txt, "#pragma warning(push)\n#pragma warning(disable : 4250)\nclass Synth_Diamond") != NULL);
        CHECK(strstr(txt, "#pragma warning(pop)") != NULL);
        free(txt), free(p);
    }

    for (int i = 0; i < T_COUNT; i++)
        if (ts.loaded[i]) tsv_free(&ts.t[i]);
    free(out_dir), free(dir);
    return 0;
}

/* ---- stop: line-neutral stop insertion and --lift ------------------------------------------------------------- */

static int test_stop_cmd(const char *tmp_base) {
    /* 1. Immediate blank above // match: -> insert + lift round-trips byte-for-byte */
    {
        static const char orig[] =
            "// match: 0x00401000\n"
            "void A()\n"
            "{\n"
            "}\n"
            "\n"
            "// match: 0x00401020\n"
            "void B()\n"
            "{\n"
            "    int x = 1;\n"
            "}\n";
        StopPlan p;
        char *stopped = stop_insert_text(orig, sizeof orig - 1, 0x00401020, 8, "CRC ($LN base +1)", &p);
        REQUIRE(stopped != NULL && p.applied);
        CHECK_U64(p.annot_line, 6);
        CHECK_U64(p.stop_line, 6);
        CHECK_U64(p.blank_line, 5);
        CHECK(strstr(stopped, "// match: 0x00401020\n// stop: CRC ($LN base +1)\nvoid B()\n{\n") != NULL);
        stop_plan_free(&p);

        /* Refusal when already stopped */
        char *dup = stop_insert_text(stopped, strlen(stopped), 0x00401020, 8, "second reason", &p);
        CHECK(dup == NULL && !p.applied);
        stop_plan_free(&p);

        /* Lift restores original byte-for-byte */
        char *lifted = stop_lift_text(stopped, strlen(stopped), 0x00401020, &p);
        REQUIRE(lifted != NULL && p.applied);
        CHECK_STR(lifted, orig);
        stop_plan_free(&p);

        /* Lift refusal when no // stop: present */
        char *nolift = stop_lift_text(lifted, strlen(lifted), 0x00401020, &p);
        CHECK(nolift == NULL && !p.applied);
        stop_plan_free(&p);
        free(lifted);
        free(stopped);
    }

    /* An annotation at the end of a one-line definition's line: the stop ends that line, and round-trips */
    {
        static const char orig[] = "int A() { return 0; } // match: 0x00401000 // vtable +0x04\n"
                                   "int B() { return 1; } // match: 0x00401020\n";
        StopPlan p;
        char *stopped = stop_insert_text(orig, sizeof orig - 1, 0x00401000, 1, "CRC", &p);
        REQUIRE(stopped != NULL && p.applied);
        CHECK_STR(stopped, "int A() { return 0; } // match: 0x00401000 // vtable +0x04 // stop: CRC\n"
                           "int B() { return 1; } // match: 0x00401020\n");
        stop_plan_free(&p);
        char *dup = stop_insert_text(stopped, strlen(stopped), 0x00401000, 1, "again", &p);
        CHECK(dup == NULL && !p.applied);
        stop_plan_free(&p);
        char *lifted = stop_lift_text(stopped, strlen(stopped), 0x00401000, &p);
        REQUIRE(lifted != NULL && p.applied);
        CHECK_STR(lifted, orig);
        stop_plan_free(&p);
        char *nolift = stop_lift_text(orig, sizeof orig - 1, 0x00401020, &p);
        CHECK(nolift == NULL && !p.applied);
        stop_plan_free(&p);
        free(lifted), free(stopped);
    }

    /* 2. Attached comment above // match: keeps comment attached and round-trips */
    {
        static const char orig[] =
            "// match: 0x00401000\n"
            "void A() {}\n"
            "\n"
            "// note about B\n"
            "// match: 0x00401020\n"
            "void B()\n"
            "{\n"
            "}\n";
        StopPlan p;
        char *stopped = stop_insert_text(orig, sizeof orig - 1, 0x00401020, 7, "scope delta", &p);
        REQUIRE(stopped != NULL && p.applied);
        CHECK(strstr(stopped, "void A() {}\n// note about B\n// match: 0x00401020\n// stop: scope delta\nvoid B()\n{\n") !=
              NULL);
        stop_plan_free(&p);
        char *lifted = stop_lift_text(stopped, strlen(stopped), 0x00401020, &p);
        REQUIRE(lifted != NULL && p.applied);
        CHECK_STR(lifted, orig);
        stop_plan_free(&p);
        free(lifted);
        free(stopped);
    }

    /* 3. Blank run separated by a plain declaration above // match: (line-neutral for all functions) */
    {
        static const char orig[] =
            "// match: 0x00401000\n"
            "void A()\n"
            "{\n"
            "}\n"
            "\n"
            "\n"
            "static const int kVal = 42;\n"
            "// match: 0x00401020\n"
            "void B()\n"
            "{\n"
            "}\n";
        StopPlan p;
        char *stopped = stop_insert_text(orig, sizeof orig - 1, 0x00401020, 10, "CRC", &p);
        REQUIRE(stopped != NULL && p.applied);
        CHECK_U64(p.blank_line, 6); /* shrinks the 2-line blank run leaving 1 blank separator */
        CHECK(strstr(stopped, "}\n\nstatic const int kVal = 42;\n// match: 0x00401020\n// stop: CRC\nvoid B()\n{\n") !=
              NULL);
        stop_plan_free(&p);
        free(stopped);
    }

    /* 4. Tightly packed: joins signature onto standalone '{' on PDB line, keeping '{' on line 5 */
    {
        static const char orig[] =
            "// match: 0x00401000\n"
            "void A() {}\n"
            "// match: 0x00401020\n"
            "void B()\n"
            "{\n"
            "}\n";
        StopPlan p;
        char *stopped = stop_insert_text(orig, sizeof orig - 1, 0x00401020, 5, "tight stop", &p);
        REQUIRE(stopped != NULL && p.applied);
        CHECK_U64(p.blank_line, 0);
        CHECK_U64(p.stop_line, 4);
        CHECK_STR(stopped,
                  "// match: 0x00401000\n"
                  "void A() {}\n"
                  "// match: 0x00401020\n"
                  "// stop: tight stop\n"
                  "void B() {\n"
                  "}\n");
        stop_plan_free(&p);
        free(stopped);
    }

    /* 5. Refusal when no blank above and '{' is NOT standalone */
    {
        static const char orig[] =
            "// match: 0x00401000\n"
            "void A() {}\n"
            "// match: 0x00401020\n"
            "void B() {}\n";
        StopPlan p;
        char *stopped = stop_insert_text(orig, sizeof orig - 1, 0x00401020, 4, "impossible", &p);
        CHECK(stopped == NULL && !p.applied);
        stop_plan_free(&p);
    }

    /* 6. CRLF preservation and // data: stop + lift */
    {
        static const char orig[] = "\r\n// data: 0x01A00000\r\nint g_x = 1;\r\n";
        StopPlan p;
        char *stopped = stop_insert_text(orig, sizeof orig - 1, 0x01A00000, 0, "data CRC", &p);
        REQUIRE(stopped != NULL && p.applied);
        CHECK_STR(stopped, "// data: 0x01A00000\r\n// stop: data CRC\r\nint g_x = 1;\r\n");
        stop_plan_free(&p);
        char *lifted = stop_lift_text(stopped, strlen(stopped), 0x01A00000, &p);
        REQUIRE(lifted != NULL && p.applied);
        CHECK_STR(lifted, orig);
        stop_plan_free(&p);
        free(lifted);
        free(stopped);
    }

    /* 7. End-to-end cmd_stop CLI (dry-run, --write, --lift --write by short name) */
    {
        char *dir = path_join(tmp_base, "stop_cli");
        REQUIRE(fs_mkdirs(dir));
        REQUIRE(write_tsv(dir, "functions.tsv",
                          "# va\trva\tsize\tcontrib_size\tkind\tname\tmangled\tmod\tobject\tfile\tline\tend_line\t"
                          "type_hex\tsig\tdbg_start\tdbg_end\tframe_size\tframe_flags_hex\tcallconv\tret_type\t"
                          "nparams\tclass\tmethod\n"
                          "0x00401000\t0x1000\t16\t16\tgproc\tFoo::Alpha\t?Alpha@Foo@@QAEXXZ\t0\tfoo.obj\tc:/foo.cpp\t3\t4\t"
                          "0x1000\tvoid Foo::Alpha()\t0\t16\t0\t0x0\t__thiscall\tvoid\t0\tFoo\tmember\n"
                          "0x00401020\t0x1020\t16\t16\tgproc\tFoo::Beta\t?Beta@Foo@@QAEXXZ\t0\tfoo.obj\tc:/foo.cpp\t8\t9\t"
                          "0x1000\tvoid Foo::Beta()\t0\t16\t0\t0x0\t__thiscall\tvoid\t0\tFoo\tmember\n"));
        REQUIRE(write_tsv(dir, "globals.tsv", "# va\trva\tkind\tname\ttype_hex\ttype_name\tmod\tfunc_va\tsize\tcontrib_mod\tdecl\n"));

        char *cpp = path_join(dir, "foo.cpp");
        static const char src[] =
            "// match: 0x00401000\n"
            "void Foo::Alpha()\n"
            "{\n"
            "}\n"
            "\n"
            "// match: 0x00401020\n"
            "void Foo::Beta()\n"
            "{\n"
            "}\n";
        REQUIRE(fs_write_atomic(cpp, src, sizeof src - 1));

        Tables ts;
        memset(&ts, 0, sizeof ts);
        ts.dir = dir;

        /* Dry-run leaves file unchanged */
        char *argv_dry[] = {cpp, "Beta", "CRC ($LN base -1)"};
        CHECK_U64((u64)cmd_stop(&ts, 3, argv_dry), 0);
        char *txt = NULL;
        REQUIRE(fs_read_text(cpp, &txt, NULL, NULL));
        CHECK_STR(txt, src);
        free(txt);

        /* --write applies line-neutral stop */
        char *argv_wr[] = {cpp, "Beta", "CRC ($LN base -1)", "--write"};
        CHECK_U64((u64)cmd_stop(&ts, 4, argv_wr), 0);
        REQUIRE(fs_read_text(cpp, &txt, NULL, NULL));
        CHECK(strstr(txt, "// match: 0x00401020\n// stop: CRC ($LN base -1)\nvoid Foo::Beta()\n{\n") != NULL);
        free(txt);

        /* --lift --write restores original file */
        char *argv_lift[] = {"--lift", cpp, "0x00401020", "--write"};
        CHECK_U64((u64)cmd_stop(&ts, 4, argv_lift), 0);
        REQUIRE(fs_read_text(cpp, &txt, NULL, NULL));
        CHECK_STR(txt, src);
        free(txt);

        for (int i = 0; i < T_COUNT; i++)
            if (ts.loaded[i]) tsv_free(&ts.t[i]);
        free(cpp);
        free(dir);
    }

    return 0;
}

static int run(int argc, char **argv) {
    if (test_printer()) return 1;
    if (test_pick_busy()) return 1;
    if (argc < 3 || !*argv[1]) {
        printf("fixture part skipped: no fixture folder\n");
        return 0;
    }
    int rc = test_fixture(argv[1], argv[2]);
    if (!rc) rc = test_bank_fixes(argv[2]);
    if (!rc) rc = test_stop_cmd(argv[2]);
    if (!rc) rc = test_unittest_line(argv[2]);
    if (!rc) rc = test_data_line_stop();
    return rc == TEST_SKIP ? 0 : rc;
}

TEST_MAIN(run)
