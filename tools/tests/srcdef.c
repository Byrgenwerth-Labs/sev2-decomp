/* The line VC9 records first for a function definition (srcdef.h), on the shapes measured in docs/pdbx.md. */
#include <stdlib.h>

#include "sev2/srcdef.h"
#include "sev2/str.h"
#include "test.h"

static const char SRC[] =
    "class Plain {\n"                                        /* 1 */
    "public:\n"                                              /* 2 */
    "    Plain()\n"                                          /* 3: in-class constructor, no initializers: 3 */
    "    {\n"                                                /* 4 */
    "        m_a = 0;\n"                                     /* 5 */
    "    }\n"                                                /* 6 */
    "    Plain(int a)\n"                                     /* 7: initializers below its name, `{` there: 7 */
    "        : m_a(a) {}\n"                                  /* 8 */
    "    Plain(int a, int b)\n"                              /* 9: initializers on their own lines: `{` (11) */
    "        : m_a(a + b)\n"                                 /* 10 */
    "    {\n"                                                /* 11 */
    "    }\n"                                                /* 12 */
    "    Plain(const char *) : m_a(1)\n"                     /* 13: initializers on its name's line: `{` (14) */
    "    {\n"                                                /* 14 */
    "    }\n"                                                /* 15 */
    "    ~Plain()\n"                                         /* 16: a destructor: `{` (17) */
    "    {\n"                                                /* 17 */
    "    }\n"                                                /* 18 */
    "    template <class T>\n"                               /* 19: a constructor template: `{` (21) */
    "    Plain(const T &x)\n"                                /* 20 */
    "    {\n"                                                /* 21 */
    "    }\n"                                                /* 22 */
    "    int Get() const\n"                                  /* 23: a method: `{` (24) */
    "    {\n"                                                /* 24 */
    "        return m_a; /* { */\n"                          /* 25 */
    "    }\n"                                                /* 26 */
    "    int m_a;\n"                                         /* 27 */
    "};\n"                                                   /* 28 */
    "template <class T>\n"                                   /* 29 */
    "class Tpl {\n"                                          /* 30 */
    "public:\n"                                              /* 31 */
    "    Tpl()\n"                                            /* 32: in a class template, no initializers: 32 */
    "    {\n"                                                /* 33 */
    "    }\n"                                                /* 34 */
    "    Tpl(const Tpl &o)\n"                                /* 35: `: ... {}` below its name, class template: 36 */
    "        : m_p(o.m_p) {}\n"                              /* 36 */
    "    template <typename U>\n"                            /* 37: a member template: its name's line (38) */
    "    void Add(U *p)\n"                                   /* 38 */
    "    {\n"                                                /* 39 */
    "    }\n"                                                /* 40 */
    "    void Clear()\n"                                     /* 41: a method of a class template: `{` (42) */
    "    {\n"                                                /* 42 */
    "    }\n"                                                /* 43 */
    "    T *m_p;\n"                                          /* 44 */
    "};\n"                                                   /* 45 */
    "Plain::Plain(short s)\n"                                /* 46: out of its class: `{` (47) */
    "{\n"                                                    /* 47 */
    "}\n"                                                    /* 48 */
    "int Declared(int);\n";                                  /* 49: a declaration */

static u32 first_of(const StrList *lines, const SrcScopes *sc, u32 line, bool ctor, u32 *open, u32 *close) {
    SrcDef d;
    if (!srcdef_find(lines, sc, line - 1, ctor, &d)) return 0;
    if (open) *open = d.open_line;
    if (close) *close = d.close_line;
    return d.first_line;
}

static int run(int argc, char **argv) {
    (void)argc;
    (void)argv;
    StrList lines = str_split_lines(SRC, sizeof SRC - 1);
    SrcScopes sc;
    srcscopes_build(&lines, &sc);
    CHECK(sc.in_class[2] && !sc.in_class_tpl[2]);
    CHECK(sc.in_class[31] && sc.in_class_tpl[31]);
    CHECK(!sc.in_class[45]);

    u32 open = 0, close = 0;
    CHECK_U64(first_of(&lines, &sc, 3, true, &open, &close), 3);
    CHECK_U64(open, 4);
    CHECK_U64(close, 6);
    CHECK_U64(first_of(&lines, &sc, 7, true, NULL, NULL), 7);
    CHECK_U64(first_of(&lines, &sc, 9, true, NULL, NULL), 11);
    CHECK_U64(first_of(&lines, &sc, 13, true, NULL, NULL), 14);
    CHECK_U64(first_of(&lines, &sc, 16, false, NULL, NULL), 17);
    CHECK_U64(first_of(&lines, &sc, 19, true, NULL, NULL), 21);
    CHECK_U64(first_of(&lines, &sc, 23, false, &open, &close), 24);
    CHECK_U64(close, 26);
    CHECK_U64(first_of(&lines, &sc, 32, true, NULL, NULL), 32);
    CHECK_U64(first_of(&lines, &sc, 35, true, NULL, NULL), 36);
    CHECK_U64(first_of(&lines, &sc, 37, false, NULL, NULL), 38);
    CHECK_U64(first_of(&lines, &sc, 41, false, NULL, NULL), 42);
    CHECK_U64(first_of(&lines, &sc, 46, true, NULL, NULL), 47);
    CHECK_U64(first_of(&lines, &sc, 49, false, NULL, NULL), 0);
    /* without scopes every definition is taken as one outside a class */
    CHECK_U64(first_of(&lines, NULL, 3, true, NULL, NULL), 4);

    /* a `// match:` comment at the end of a one-line definition's line */
    static const struct {
        const char *line;
        u32 va;
        const char *marks;
    } ENDS[] = {
        {"    int Get() const { return m_a; } // match: 0x00401000", 0x00401000, ""},
        {"Foo::Foo() : m_a(1), m_b(f(2)) { }  //match: 0x004010aB  ", 0x004010AB, ""},
        {"bool operator()(int a) const { return a == '}'; } // match: 0x00401010 // vtable +0x04", 0x00401010,
         "// vtable +0x04"},
        {"T *Get() { if (a) { return \"{\"; } return 0; }; // match: 0x00401020 // stop: CRC", 0x00401020, "// stop: CRC"},
        {"void F() { /* { */ } /* } */ // match: 0x00401030", 0x00401030, ""},
        {"} // match: 0x00401000", 0, NULL},                             /* a longer definition's last line */
        {"int F() { // match: 0x00401000", 0, NULL},                     /* ... its first line */
        {"int F(); // match: 0x00401000", 0, NULL},                      /* a declaration */
        {"int x; int F() { return x; } // match: 0x00401000", 0, NULL},  /* more than the definition */
        {"int F() { return 1; } int x; // match: 0x00401000", 0, NULL},
        {"int F() { return 1; } int G() { return 2; } // match: 0x00401000", 0, NULL},
        {"struct S { int F() { return 1; } }; // match: 0x00401000", 0, NULL},
        {"#define F() { } // match: 0x00401000", 0, NULL},
        {"// int F() { return 1; } // match: 0x00401000", 0, NULL},
        {"int F() { return 1; } // match: 0x00401000 (old)", 0, NULL},
        {"int F() { return 1; } // match: 401000h", 0, NULL},
        {"int F() { return 1; } // was match: 0x00401000", 0, NULL},
        {"int F() { return \"// match: 0x00401000\"; }", 0, NULL},
    };
    for (size_t i = 0; i < COUNTOF(ENDS); i++) {
        SrcLineMatch lm = {0};
        bool yes = srcdef_line_match(ENDS[i].line, &lm);
        CHECK_U64(yes ? lm.va : 0, ENDS[i].va);
        if (yes && ENDS[i].marks) CHECK_STR(ENDS[i].line + lm.marks, ENDS[i].marks);
    }
    CHECK_STR(srcdef_line_mark("// vtable +0x04 // stop: a // pending: b", "stop:"), "stop: a // pending: b");
    CHECK(srcdef_line_mark("// stop: a // pending: b", "pending:") == NULL);
    CHECK(srcdef_line_mark("", "stop:") == NULL);

    /* UnitTest macro lines: the names, and the addresses at the line's end */
    static const struct {
        const char *line, *name;
    } TESTS[] = {
        {"ASURA_UNITTEST_TEST(Asura_Foo, Equality)", "Asura_FooEquality"},
        {"  ASURA_UNITTEST_TEST ( A , B )  // vtable: 0x00401000\r", "AB"},
        {"ASURA_UNITTEST_TEST_DERIVED(Base, A, B) /* x */", "AB"},
        {"ASURA_UNITTEST_TEST(A, B) {", NULL},
        {"ASURA_UNITTEST_TEST(A, B);", NULL},
        {"ASURA_UNITTEST_TEST(A)", NULL},
        {"ASURA_UNITTEST_TEST(A, B, C)", NULL},
        {"ASURA_UNITTEST_TEST_DERIVED(A, B)", NULL},
        {"ASURA_UNITTEST_TESTS(A, B)", NULL},
        {"ASURA_UNITTEST_CHECK(a, b)", NULL},
        {"#define ASURA_UNITTEST_TEST(group, name)", NULL},
        {"// ASURA_UNITTEST_TEST(A, B)", NULL},
        {"void F(int a)", NULL},
    };
    for (size_t i = 0; i < COUNTOF(TESTS); i++) {
        char *name = srcdef_test_name(TESTS[i].line);
        CHECK((name != NULL) == (TESTS[i].name != NULL));
        if (name && TESTS[i].name) CHECK_STR(name, TESTS[i].name);
        free(name);
    }
    SrcTestAddrs ta;
    SrcLineMatch lm = {0};
    const char *full = "ASURA_UNITTEST_TEST(A, B) // vtable: 0x00403000 // data: 0x00404000 // match: 0x00401000 // stop: CRC // x";
    CHECK(srcdef_test_addrs(full, &ta) && !srcdef_line_end_error(full));
    CHECK(ta.va[SRC_TEST_VTABLE] == 0x00403000 && ta.va[SRC_TEST_DATA] == 0x00404000 && ta.va[SRC_TEST_MATCH] == 0x00401000);
    CHECK(srcdef_line_match(full, &lm) && lm.va == 0x00401000);
    CHECK_STR(full + lm.comment, "// match: 0x00401000 // stop: CRC // x");
    CHECK_STR(full + lm.marks, "// stop: CRC // x");
    CHECK(srcdef_test_addrs("ASURA_UNITTEST_TEST(A, B)", &ta) && !ta.va[0] && !ta.va[1] && !ta.va[2]);
    CHECK(!srcdef_line_match("ASURA_UNITTEST_TEST(A, B) // data: 0x00404000", &lm));
    static const char *const BAD[] = {
        "ASURA_UNITTEST_TEST(A, B) // match: 0x00401000 // data: 0x00404000",      /* the order */
        "ASURA_UNITTEST_TEST(A, B) // data: 0x00404000 // data: 0x00404010",       /* two of a kind */
        "ASURA_UNITTEST_TEST(A, B) // data: 0x00404000 // stop: a reason",         /* only the constructor's */
        "ASURA_UNITTEST_TEST(A, B) // stop: a reason",
        "ASURA_UNITTEST_TEST(A, B) // addr: 0x00404000",
        "ASURA_UNITTEST_TEST(A, B) // vtable: 403000h",
        "ASURA_UNITTEST_TEST(A, B) // vtable: 0x00403000 0x00404000",
        "int F() { return 1; } // match: 0x00401000 // match: 0x00401010",         /* not a macro line */
        "void ABTest::PerformTest() // vtable: 0x00403000 // match: 0x00401000",
        "ASURA_UNITTEST_TEST(A, B); // vtable: 0x00403000 // match: 0x00401000",
    };
    for (size_t i = 0; i < COUNTOF(BAD); i++) {
        CHECK(srcdef_line_end_error(BAD[i]) != NULL);
        if (str_prefix(BAD[i], "ASURA")) {
            CHECK(!srcdef_test_addrs(BAD[i], &ta));
            CHECK(!srcdef_line_match(BAD[i], &lm));
        }
    }
    CHECK(srcdef_line_end_error("int g_iA = 1; // data: 0x00404000") == NULL);
    CHECK(srcdef_line_end_error("int F() { return 1; } // match: 0x00401000 // stop: as // match: 0x00401010") == NULL);
    CHECK(srcdef_line_end_error("// match: 0x00401000 // match: 0x00401010") == NULL); /* no code: the line readers' */
    {
        static const char T[] = "ASURA_UNITTEST_TEST(A, B)\n{\n}\n";
        StrList tl = str_split_lines(T, sizeof T - 1);
        SrcDef d;
        CHECK(srcdef_find(&tl, NULL, 0, false, &d) && d.first_line == 2 && d.close_line == 3); /* PerformTest */
        CHECK(srcdef_find_line_end(&tl, NULL, 0, true, &d) && d.first_line == 1 && d.close_line == 1);
        strlist_free(&tl);
    }

    /* `// data:` at the end of a variable definition's line */
    {
        static const struct {
            const char *src;
            u32 line, n, first; /* 0-based line; the addresses (0: none read), the first of them */
            bool tpl, bad;
        } D[] = {
            {"static float g_fA = 1.0f; // data: 0x00404000\n", 0, 1, 0x00404000, false, false},
            {"int Foo::s_aiB[2] = { 1, 2 }; // data: 0x00404000 // stop: CRC // x\n", 0, 1, 0x00404000, false, false},
            {"Foo Foo::s_xC(1, NULL); /* c */ // data: 0x00404000\n", 0, 1, 0x00404000, false, false},
            {"Map<int, Foo> g_xD; // data: 0x00404000\n", 0, 1, 0x00404000, false, false},
            {"const Foo *const *g_ppE = 0; // data: 0x00404000\n", 0, 1, 0x00404000, false, false},
            {"void (__cdecl *g_pfn)(int) = 0; // data: 0x00404000\n", 0, 1, 0x00404000, false, false},
            {"}\n\n// note\n#define X(a) \\\n  a +\nint g_iF; // data: 0x00404000\n", 5, 1, 0x00404000, false, false},
            {"template <class T>\nint L<T>::s_i = 0; // data: 0x00404000, 0x00404010,0x00404020\n", 1, 3, 0x00404000, true, false},
            {"template <class T> int L<T>::s_i; // data: 0x00404000\n", 0, 1, 0x00404000, true, false},
            {"template<class T>\nvoid *(__cdecl *L<T>::s_p)() = 0; // data: 0x00404000\n", 1, 1, 0x00404000, true, false},
            {"template <>\nint L<int>::s_i = 0; // data: 0x00404000\n", 1, 1, 0x00404000, false, false},
            /* none: no comment of that kind, or no code before it */
            {"int g_i; // the data: 0x00404000\n", 0, 0, 0, false, false},
            {"// data: 0x00404000\n", 0, 0, 0, false, false},
            {"int g_i;\n", 0, 0, 0, false, false},
            {"ASURA_UNITTEST_TEST(A, B) // data: 0x00404000\n", 0, 0, 0, false, false},
            /* malformed */
            {"int g_i; // data: 0x00404000 on the next line\n", 0, 0, 0, false, true},
            {"int g_i; // data: 404000h\n", 0, 0, 0, false, true},
            {"int g_i; // data:\n", 0, 0, 0, false, true},
            {"int g_i; // data: 0x00404000,\n", 0, 0, 0, false, true},
            {"int g_i; // data: 0x00404000 0x00404004\n", 0, 0, 0, false, true},
            /* no whole definition of one variable on the line */
            {"int g_i = 0; int g_j = 0; // data: 0x00404000\n", 0, 0, 0, false, true},
            {"int g_i, g_j; // data: 0x00404000\n", 0, 0, 0, false, true},
            {"int g_i =\n    1; // data: 0x00404000\n", 1, 0, 0, false, true},
            {"int g_ai[] = { // data: 0x00404000\n    1 };\n", 0, 0, 0, false, true},
            {"static\nint g_i; // data: 0x00404000\n", 1, 0, 0, false, true},
            {"extern int g_i; // data: 0x00404000\n", 0, 0, 0, false, true},
            {"{\n    g_i = 0; // data: 0x00404000\n", 1, 0, 0, false, true},
            {"{\n    p->g_i = 0; // data: 0x00404000\n", 1, 0, 0, false, true},
            {"{\n    x.g_i = 0; // data: 0x00404000\n", 1, 0, 0, false, true},
            {"{\n    return g_i; // data: 0x00404000\n", 1, 0, 0, false, true},
            {"{\n    Set(g_i); // data: 0x00404000\n", 1, 0, 0, false, true},
            {"int F() { return g_i; } // data: 0x00404000\n", 0, 0, 0, false, true},
            {"class A { // data: 0x00404000\n", 0, 0, 0, false, true},
        };
        for (size_t i = 0; i < COUNTOF(D); i++) {
            StrList dl = str_split_lines(D[i].src, strlen(D[i].src));
            SrcLineData ld;
            const char *bad = NULL;
            bool got = srcdef_line_data(&dl, D[i].line, &ld, &bad);
            if (got != (D[i].n > 0) || (bad != NULL) != D[i].bad || ld.vas.len != D[i].n || ld.is_template != D[i].tpl ||
                (got && ld.vas.data[0] != D[i].first)) {
                fprintf(stderr, "data case %u: %s", (u32)i, D[i].src);
                g_test_failures++;
            }
            if (got) {
                CHECK(str_prefix(dl.data[D[i].line] + ld.comment, "// data:"));
                CHECK(str_prefix(dl.data[D[i].line] + ld.addrs, "0x00404000"));
            }
            if (i == 1) CHECK_STR(dl.data[0] + ld.marks, "// stop: CRC // x");
            vec_free(&ld.vas);
            strlist_free(&dl);
        }
    }

    CHECK(srcdef_is_ctor_name("Foo::Foo"));
    CHECK(srcdef_is_ctor_name("Ns::Bar<int,Baz<char> >::Bar<int,Baz<char> >"));
    CHECK(srcdef_is_ctor_name("Asura_Any_Type::Asura_Any_Type<float>"));
    CHECK(!srcdef_is_ctor_name("Foo::~Foo"));
    CHECK(!srcdef_is_ctor_name("Foo::Get"));
    CHECK(!srcdef_is_ctor_name("Foo"));
    srcscopes_free(&sc);
    strlist_free(&lines);
    return 0;
}

TEST_MAIN(run)
