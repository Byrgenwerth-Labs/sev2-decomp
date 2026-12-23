/* sev2rules: each check on a small source with one violation and on its clean counterpart, the RULE-EXCEPTION
 * comment, and the extents of annotated functions. The sources and a few rows of fake PDB tables are written to
 * the folder given as the first argument (build\tmp\test_rules), one root per case. */
#include <stdlib.h>

#include "rules.h"
#include "sev2/fs.h"
#include "sev2/str.h"
#include "test.h"

static const char *g_tmp;

typedef struct {
    const char *path; /* under the case's src\ */
    const char *text;
} Src;

static bool write_text(const char *path, const char *text) {
    char *dir = path_dirname(path);
    bool ok = fs_mkdirs(dir) && fs_write_atomic(path, text, strlen(text));
    free(dir);
    return ok;
}

/* The fake PDB tables every case reads (columns by name, as docs/pdb-tables.md gives them). */
static bool write_pdb(void) {
    char *dir = path_join(g_tmp, "pdb");
    struct {
        const char *name, *text;
    } T[] = {
        {"types.tsv", "# kind\tname\tfwdref\n"
                      "class\tVt\t0\n"
                      "class\tPdbShared\t0\n"
                      "structure\tPdbPrivate\t0\n"
                      "class\tPdbClass\t0\n"
                      "class\tFwdOnly\t1\n"
                      "structure\tGood\t0\n"
                      "class\tInterp<float>\t0\n"},
        {"members.tsv", "# owner\tkind\tname\tattr\ttype_name\n"
                        "Vt\tonemethod\tUpdate\tpublic virtual intro\tvoid __thiscall()\n"
                        "Vt\tonemethod\t~Vt\tpublic virtual intro\tvoid __thiscall()\n"
                        "Vt\tonemethod\tGet\tpublic\tint __thiscall()\n"
                        "Vt\tmember\tm_iX\tprivate\tint\n"
                        "Vt\tmember\tm_iFlag\tprivate\tvolatile int\n"
                        "Interp<float>\tmethod\tInterp<float>\tpublic\tvoid __thiscall()\n"
                        "Interp<float>\tonemethod\t~Interp<float>\tpublic virtual intro\tvoid __thiscall()\n"
                        "Interp<float>\tonemethod\toperator<\tpublic\tbool __thiscall(const Interp<float> &) const\n"},
        {"locals.tsv", "# func_va\tname\tparam\ttype_name\n"
                       "0x00401000\tthis\t1\tFoo *const\n"
                       "0x00401000\tiCount\t1\tint\n"
                       "0x00401000\tiUnusedButOriginal\t0\tint\n"
                       "0x00401000\tiTotal\t0\tint\n"
                       "0x00401000\tvSpin\t0\tvolatile int\n"},
        /* a TSV cell writes '\' as "\\" */
        {"functions.tsv", "# class\tfile\tmod\n"
                          "PdbShared\tc:\\\\sourcecode\\\\asura_root\\\\x\\\\pdbshared.h\t1\n"
                          "PdbPrivate\tc:\\\\sourcecode\\\\asura_root\\\\x\\\\unit.cpp\t1\n"},
        {"modules.tsv", "# mod\tsource\n"
                        "1\tC:\\\\SourceCode\\\\ASURA_ROOT\\\\x\\\\unit.cpp\n"},
        {"globals.tsv", "# name\ttype_name\n"
                        "g_iVolatileOk\tvolatile int\n"},
    };
    bool ok = true;
    for (size_t i = 0; i < COUNTOF(T) && ok; i++) {
        char *p = path_join(dir, T[i].name);
        ok = write_text(p, T[i].text);
        free(p);
    }
    free(dir);
    return ok;
}

/* Writes the case's files to <tmp>\<name>\src (after removing what an earlier run left) and checks them with the
 * PDB tables of <tmp>\<pdb>. */
static bool run_case_pdb(const char *name, const Src *files, size_t n, const char *pdb_name, RulesResult *r) {
    char *root = path_join(g_tmp, name);
    char *src = path_join(root, "src");
    StrList old = {0};
    if (fs_is_dir(src) && fs_list_files(src, &old)) {
        for (size_t i = 0; i < old.len; i++) fs_remove(old.data[i]);
    }
    strlist_free(&old);
    bool ok = true;
    for (size_t i = 0; i < n && ok; i++) {
        char *p = path_join(src, files[i].path);
        ok = write_text(p, files[i].text);
        free(p);
    }
    char *pdb = path_join(g_tmp, pdb_name);
    RulesOptions opt = {root, pdb, false};
    if (ok) ok = rules_check(&opt, NULL, 0, r);
    if (!ok) fprintf(stderr, "%s: %s\n", name, err_msg());
    free(pdb);
    free(src);
    free(root);
    return ok;
}

static bool run_case(const char *name, const Src *files, size_t n, RulesResult *r) {
    return run_case_pdb(name, files, n, "pdb", r);
}

/* Findings at file (a name under src\, NULL any), line (0 any), rule (NULL any) of severity (-1 any). */
static int count(const RulesResult *r, const char *file, u32 line, const char *rule, int sev) {
    int n = 0;
    for (size_t i = 0; i < r->findings.len; i++) {
        const RulesFinding *f = &r->findings.data[i];
        if (file && !str_isuffix(f->file, file)) continue;
        if (line && f->line != line) continue;
        if (rule && strcmp(f->rule, rule) != 0) continue;
        if (sev >= 0 && (int)f->severity != sev) continue;
        n++;
    }
    return n;
}

static void dump(const RulesResult *r) {
    for (size_t i = 0; i < r->findings.len; i++) {
        const RulesFinding *f = &r->findings.data[i];
        fprintf(stderr, "  %s:%u: %s %s: %s\n", f->file, f->line, rules_severity_name(f->severity), f->rule,
                f->message);
    }
    for (size_t i = 0; i < r->notes.len; i++) fprintf(stderr, "  note: %s\n", r->notes.data[i]);
}

#define E RULES_ERROR
#define W RULES_WARNING
static size_t count_rule(const RulesResult *r, const char *rule) {
    size_t n = 0;
    for (size_t i = 0; i < r->findings.len; i++) n += strcmp(r->findings.data[i].rule, rule) == 0;
    return n;
}

#define EXPECT(r, file, line, rule, sev)                                                                               \
    do {                                                                                                               \
        if (count(r, file, line, rule, sev) == 0) {                                                                    \
            fprintf(stderr, "%s:%d: no %s %s at %s:%u\n", __FILE__, __LINE__, (sev) == E ? "error" : "warning", rule,  \
                    file, (u32)(line));                                                                                \
            dump(r);                                                                                                   \
            g_test_failures++;                                                                                         \
        }                                                                                                              \
    } while (0)
#define NOTHING(r, file, line, rule)                                                                                   \
    do {                                                                                                               \
        if (count(r, file, line, rule, -1) != 0) {                                                                     \
            fprintf(stderr, "%s:%d: unexpected %s at %s:%u\n", __FILE__, __LINE__, rule ? rule : "finding", file,      \
                    (u32)(line));                                                                                      \
            dump(r);                                                                                                   \
            g_test_failures++;                                                                                         \
        }                                                                                                              \
    } while (0)

/* ---- R18 and steering ------------------------------------------------------------------------------------------ */

static int test_asm_steering(void) {
    static const Src S[] = {
        {"asm.cpp", "// match: 0x00402000\n"                               /* 1 */
                    "void A()\n"                                           /* 2 */
                    "{\n"                                                  /* 3 */
                    "    __asm { nop }\n"                                  /* 4: R18 */
                    "    __asm { nop }\n"                                  /* 5: reported once per function */
                    "}\n"                                                  /* 6 */
                    "// match: 0x00402010\n"                               /* 7 */
                    "// stop: ORIGINAL-ASM: a MASM object's code\n"        /* 8 */
                    "void B()\n"                                           /* 9 */
                    "{\n"                                                  /* 10 */
                    "    __asm { nop }\n"                                  /* 11: allowed */
                    "}\n"                                                  /* 12 */
                    "// RULE-EXCEPTION: R18, the original's imul helper\n" /* 13 */
                    "int C()\n"                                            /* 14 */
                    "{\n"                                                  /* 15 */
                    "    _asm mov eax, 1\n"                                /* 16: excepted */
                    "}\n"},                                                /* 17 */
        {"steer.cpp", "#pragma once\n"                                     /* 1 */
                      "#pragma warning(disable : 4100)\n"                  /* 2 */
                      "#pragma pack(push, 4)\n"                            /* 3 */
                      "#pragma optimize(\"\", off)\n"                      /* 4: R17 */
                      "#pragma inline_depth(0)\n"                          /* 5: R17 */
                      "#pragma data_seg(\".x\")\n"                         /* 6: R17 warning */
                      "__forceinline int F() { return 1; }\n"              /* 7: R17 */
                      "__declspec(noinline) int G() { return 2; }\n"       /* 8: R17 */
                      "__declspec(naked) void H() {}\n"},                  /* 9: R18 */
    };
    RulesResult r;
    REQUIRE(run_case("asm", S, COUNTOF(S), &r));
    EXPECT(&r, "asm.cpp", 4, "R18", E);
    NOTHING(&r, "asm.cpp", 5, "R18");
    NOTHING(&r, "asm.cpp", 11, "R18");
    NOTHING(&r, "asm.cpp", 16, "R18");
    NOTHING(&r, "steer.cpp", 1, NULL);
    NOTHING(&r, "steer.cpp", 2, NULL);
    NOTHING(&r, "steer.cpp", 3, NULL);
    EXPECT(&r, "steer.cpp", 4, "R17", E);
    EXPECT(&r, "steer.cpp", 5, "R17", E);
    EXPECT(&r, "steer.cpp", 6, "R17", W);
    EXPECT(&r, "steer.cpp", 7, "R17", E);
    EXPECT(&r, "steer.cpp", 8, "R17", E);
    EXPECT(&r, "steer.cpp", 9, "R18", E);
    /* the R18 finding lies in the annotated function A */
    CHECK_U64(rules_errors_in(&r, 0x00402000), 1);
    CHECK_U64(rules_errors_in(&r, 0x00402010), 0);
    rules_result_free(&r);
    return 0;
}

/* ---- R4 and R19: casts ----------------------------------------------------------------------------------------- */

static int test_casts(void) {
    static const Src S[] = {
        {"casts.cpp", "void Foo::Bar(char *pBuf, unsigned int uOffset, int iValue)\n" /* 1 */
                      "{\n"                                                           /* 2 */
                      "    char *p = (char *)this;\n"                                 /* 3: R4 */
                      "    int *q = reinterpret_cast<int *>(pBuf);\n"                 /* 4: R4 */
                      "    float r = *(float *)((char *)pBuf + 0x58);\n"              /* 5: R4 */
                      "    int s = ((int *)pBuf)[3];\n"                               /* 6: R4 */
                      "    int t = *(int *)(iValue + 0x10);\n"                        /* 7: R4 */
                      "    Base *b = static_cast<Base *>(this);\n"                    /* 8 */
                      "    float u = (float)iValue;\n"                                /* 9 */
                      "    char *v = (char *)pBuf + uOffset;\n"                       /* 10 */
                      "    (*m_pfnCallback)(this);\n"                                 /* 11 */
                      "    Foo *w = const_cast<Foo *>(this);\n"                       /* 12 */
                      "    Register((void *)this);\n"                                 /* 13: R19 warning */
                      "    int x = *(int *)((char *)pBuf + 4); // RULE-EXCEPTION: R4, a file header\n" /* 14 */
                      "    // RULE-EXCEPTION: R4, the record's raw bytes:\n"                           /* 15 */
                      "    // a variable-length header\n"                                              /* 16 */
                      "    int y = *(int *)((char *)pBuf + 8);\n"      /* 17: excepted */
                      "\n"                                             /* 18 */
                      "    int z = *(int *)((char *)pBuf + 12);\n"     /* 19: R4 */
                      "    Use(p, q, r, s, t, b, u, v, w, x, y, z);\n" /* 20 */
                      "}\n"},
    };
    RulesResult r;
    REQUIRE(run_case("casts", S, COUNTOF(S), &r));
    EXPECT(&r, "casts.cpp", 3, "R4", E);
    EXPECT(&r, "casts.cpp", 4, "R4", E);
    EXPECT(&r, "casts.cpp", 5, "R4", E);
    EXPECT(&r, "casts.cpp", 6, "R4", E);
    EXPECT(&r, "casts.cpp", 7, "R4", E);
    for (u32 line = 8; line <= 12; line++) NOTHING(&r, "casts.cpp", line, NULL);
    EXPECT(&r, "casts.cpp", 13, "R19", W);
    NOTHING(&r, "casts.cpp", 13, "R4");
    NOTHING(&r, "casts.cpp", 14, "R4");
    NOTHING(&r, "casts.cpp", 17, "R4");
    EXPECT(&r, "casts.cpp", 19, "R4", E);
    CHECK_U64(count(&r, "casts.cpp", 5, "R4", -1), 1); /* one finding for the expression, none for its inner cast */
    rules_result_free(&r);
    return 0;
}

/* ---- R7: names ------------------------------------------------------------------------------------------------- */

static int test_names(void) {
    static const Src S[] = {
        {"names.cpp", "int Use(int iVar1, int param_1)\n"                              /* 1: R7 x2 */
                      "{\n"                                                            /* 2 */
                      "    int local_8 = FUN_00401000();\n"                            /* 3: R7 x2 */
                      "    undefined4 uStack_c = DAT_00a1b2c3;\n"                      /* 4: R7 x3 */
                      "    sub_401000();\n"                                            /* 5: R7 */
                      "    return in_EAX + PTR_WIRE_SIZE + uVariable + in_progress;\n" /* 6: R7 once */
                      "}\n"},
        {"names.h", "#pragma once\n"
                    "// guess: an unnamed helper the PDB has no symbol for\n" /* 2 */
                    "void sub_00401000();\n"                                  /* 3 */
                    "void sub_00402000();\n"                                  /* 4: R7 warning */
                    "extern int g_unk_00C31002;\n"},                          /* 5: R7 warning */
        {"uses.cpp", "#include \"names.h\"\n"
                     "void X() { sub_00401000(); sub_00402000(); }\n"},
    };
    RulesResult r;
    REQUIRE(run_case("names", S, COUNTOF(S), &r));
    CHECK_U64(count(&r, "names.cpp", 1, "R7", E), 2);
    CHECK_U64(count(&r, "names.cpp", 3, "R7", E), 2);
    CHECK_U64(count(&r, "names.cpp", 4, "R7", E), 3);
    EXPECT(&r, "names.cpp", 5, "R7", E);
    CHECK_U64(count(&r, "names.cpp", 6, "R7", E), 1);
    NOTHING(&r, "names.h", 3, "R7");
    EXPECT(&r, "names.h", 4, "R7", W);
    EXPECT(&r, "names.h", 5, "R7", W);
    NOTHING(&r, "uses.cpp", 0, "R7"); /* each placeholder is reported once, at its first use */
    rules_result_free(&r);
    return 0;
}

/* ---- R22 and R23: dialect and encoding -------------------------------------------------------------------------- */

static int test_dialect(void) {
    static const Src S[] = {
        {"dialect.h", "#pragma once\n"                              /* 1 */
                      "struct Good {\n"                             /* 2 */
                      "    virtual void A() override;\n"            /* 3: R22 */
                      "    Good(const Good &) = delete;\n"          /* 4: R22 */
                      "    int final;\n"                            /* 5: a member named final */
                      "};\n"                                        /* 6 */
                      "enum class Mode { A };\n"                    /* 7: R22 */
                      "using Alias = int;\n"                        /* 8: R22 */
                      "static_assert(sizeof(int) == 4, \"x\");\n"}, /* 9: R22 */
        {"dialect.cpp", "void F()\n"                                /* 1 */
                        "{\n"                                       /* 2 */
                        "    auto x = 5;\n"                         /* 3: R22 */
                        "    int *p = nullptr;\n"                   /* 4: R22 */
                        "    const char *s = u8\"x\";\n"            /* 5: R22 */
                        "    constexpr int k = 1;\n"                /* 6: R22 */
                        "    decltype(x) y = k;\n"                  /* 7: R22 */
                        "    Use(x, p, s, y);\n"                    /* 8 */
                        "}\n"},
        {"bom.cpp", "\xEF\xBB\xBFint g_iBom;\n"},
    };
    RulesResult r;
    REQUIRE(run_case("dialect", S, COUNTOF(S), &r));
    EXPECT(&r, "dialect.h", 3, "R22", E);
    EXPECT(&r, "dialect.h", 4, "R22", E);
    NOTHING(&r, "dialect.h", 5, "R22");
    EXPECT(&r, "dialect.h", 7, "R22", E);
    EXPECT(&r, "dialect.h", 8, "R22", E);
    EXPECT(&r, "dialect.h", 9, "R22", E);
    for (u32 line = 3; line <= 7; line++) EXPECT(&r, "dialect.cpp", line, "R22", E);
    EXPECT(&r, "bom.cpp", 1, "R23", E);
    rules_result_free(&r);
    return 0;
}

/* ---- R1: one definition per type ------------------------------------------------------------------------------ */

static int test_types(void) {
    static const Src S[] = {
        {"a.h", "#pragma once\n"
                "struct Twice { int a; };\n"    /* 2: R1 (two headers) */
                "struct Home { int a; };\n"     /* 3: the home */
                "class Fwd;\n"                  /* 4: R1, keyword */
                "struct PdbClass { int a; };\n" /* 5: R1, the PDB says class */
                "class FwdOnly;\n"              /* 6 */
                "struct Good { int a; };\n"},   /* 7 */
        {"b.h", "#pragma once\n"
                "struct Twice { int a; };\n"        /* 2: R1 */
                "struct Fwd { int a; };\n"          /* 3 */
                "typedef struct { int a; } Td;\n"   /* 4: R1 (typedef'd, twice) */
                "typedef struct { int a; } Td;\n"}, /* 5: R1 */
        {"x\\unit.cpp", "#include \"a.h\"\n"
                        "struct Home { int a; };\n"       /* 2: R1, a copy of a.h's */
                        "class PdbShared { int m; };\n"   /* 3: R1, the PDB shows it shared */
                        "struct PdbPrivate { int m; };\n" /* 4: R1 warning, unit-private */
                        "// guess: a helper the PDB has no type for\n"
                        "struct Invented { int m; };\n"    /* 6 */
                        "struct Invented2 { int m; };\n"}, /* 7: R7 warning */
    };
    RulesResult r;
    REQUIRE(run_case("types", S, COUNTOF(S), &r));
    EXPECT(&r, "a.h", 2, "R1", E);
    EXPECT(&r, "b.h", 2, "R1", E);
    NOTHING(&r, "a.h", 3, "R1");
    EXPECT(&r, "unit.cpp", 2, "R1", E);
    EXPECT(&r, "a.h", 4, "R1", E);
    NOTHING(&r, "b.h", 3, "R1");
    EXPECT(&r, "a.h", 5, "R1", E);
    NOTHING(&r, "a.h", 6, NULL);
    NOTHING(&r, "a.h", 7, NULL);
    EXPECT(&r, "b.h", 5, "R1", E);
    EXPECT(&r, "unit.cpp", 3, "R1", E);
    EXPECT(&r, "unit.cpp", 4, "R1", W);
    NOTHING(&r, "unit.cpp", 4, "R7");
    NOTHING(&r, "unit.cpp", 6, NULL);
    EXPECT(&r, "unit.cpp", 7, "R7", W);
    rules_result_free(&r);
    return 0;
}

/* ---- R2: one declaration per global, defined in its unit --------------------------------------------------- */

static int test_globals(void) {
    static const Src S[] = {
        {"g.h", "#pragma once\n"
                "int g_iInHeader;\n"                      /* 2: R2 */
                "const int kConst = 1;\n"                 /* 3 */
                "static int s_iStatic;\n"                 /* 4 */
                "extern int g_iTwice;\n"                  /* 5: the first */
                "int Func(int);\n"                        /* 6 */
                "typedef int Int;\n"                      /* 7 */
                "const char *g_pszText = \"x\";\n"        /* 8: R2 (the pointer is not const) */
                "char *const g_pszConst = 0;\n"           /* 9 */
                "volatile int g_iVolatileOk;\n"           /* 10: R2 only: the PDB's global is volatile */
                "extern volatile int g_iVolatileBad;\n"}, /* 11: R17 */
        {"h.h", "#pragma once\n"
                "extern long g_iTwice;\n"}, /* 2: R2 */
        {"g.cpp", "#include \"g.h\"\n"
                  "extern int g_iScattered;\n" /* 2: R2 */
                  "extern void Helper();\n"    /* 3: R25 warning */
                  "int g_iTwice;\n"            /* 4 */
                  "void F()\n"
                  "{\n"
                  "    extern int g_iLocal;\n" /* 7: R2 */
                  "    g_iLocal = 1;\n"
                  "}\n"},
    };
    RulesResult r;
    REQUIRE(run_case("globals", S, COUNTOF(S), &r));
    EXPECT(&r, "g.h", 2, "R2", E);
    for (u32 line = 3; line <= 7; line++) NOTHING(&r, "g.h", line, NULL);
    EXPECT(&r, "g.h", 8, "R2", E);
    NOTHING(&r, "g.h", 9, NULL);
    EXPECT(&r, "g.h", 10, "R2", E);
    NOTHING(&r, "g.h", 10, "R17");
    EXPECT(&r, "g.h", 11, "R17", E);
    EXPECT(&r, "h.h", 2, "R2", E);
    EXPECT(&r, "g.cpp", 2, "R2", E);
    EXPECT(&r, "g.cpp", 3, "R25", W);
    NOTHING(&r, "g.cpp", 4, NULL);
    EXPECT(&r, "g.cpp", 7, "R2", E);
    rules_result_free(&r);
    return 0;
}

/* ---- R13 and the members against the PDB --------------------------------------------------------------------- */

static int test_members(void) {
    static const Src S[] = {
        {"vt.h", "#pragma once\n"
                 "class Vt {\n" /* 2 */
                 "public:\n"
                 "    virtual ~Vt();\n"                   /* 4 */
                 "    virtual void Update();\n"           /* 5 */
                 "    virtual void Extra();\n"            /* 6: R13 */
                 "    virtual void vfunc7();\n"           /* 7: R13 */
                 "    int Get() const { return m_iX; }\n" /* 8 */
                 "    void Mine();\n"                     /* 9: R1 warning */
                 "private:\n"
                 "    int m_iX;\n"              /* 11 */
                 "    int pad1;\n"              /* 12: R17 */
                 "    volatile int m_iFlag;\n"  /* 13: volatile in the PDB */
                 "    volatile int m_iOther;\n" /* 14: R17 */
                 "    typedef Vt PARENT;\n"     /* 15 */
                 "};\n"
                 "class NotPdb {\n"               /* 17 */
                 "    virtual void Virtual3();\n" /* 18: R13 */
                 "    char m_acPad[4];\n"         /* 19 */
                 "    char unknown2;\n"           /* 20: R17 */
                 "};\n"
                 "template <class T>\n"                           /* 22 */
                 "class Interp {\n"                               /* 23 */
                 "public:\n"                                      /* 24 */
                 "    Interp();\n"                                /* 25: template ctor matches Interp<float> */
                 "    virtual ~Interp() { }\n"                    /* 26: template dtor matches ~Interp<float> */
                 "    bool operator<(const Interp &o) const;\n"   /* 27: operator< preserved */
                 "    virtual void NotInPdb();\n"                 /* 28: R13 */
                 "};\n"},
    };
    RulesResult r;
    REQUIRE(run_case("members", S, COUNTOF(S), &r));
    NOTHING(&r, "vt.h", 4, NULL);
    NOTHING(&r, "vt.h", 5, NULL);
    EXPECT(&r, "vt.h", 6, "R13", E);
    EXPECT(&r, "vt.h", 7, "R13", E);
    NOTHING(&r, "vt.h", 8, NULL);
    EXPECT(&r, "vt.h", 9, "R1", W);
    NOTHING(&r, "vt.h", 11, NULL);
    EXPECT(&r, "vt.h", 12, "R17", E);
    NOTHING(&r, "vt.h", 13, NULL);
    EXPECT(&r, "vt.h", 14, "R17", E);
    NOTHING(&r, "vt.h", 15, NULL);
    EXPECT(&r, "vt.h", 18, "R13", E);
    NOTHING(&r, "vt.h", 19, NULL);
    EXPECT(&r, "vt.h", 20, "R17", E);
    NOTHING(&r, "vt.h", 25, NULL);
    NOTHING(&r, "vt.h", 26, NULL);
    NOTHING(&r, "vt.h", 27, NULL);
    EXPECT(&r, "vt.h", 28, "R13", E);
    rules_result_free(&r);
    return 0;
}

/* ---- annotations ----------------------------------------------------------------------------------------------- */

static int test_annotations(void) {
    static const Src S[] = {
        {"annot.cpp", "// match: 0x00403000\n"                /* 1 */
                      "// stop: a reason\n"                   /* 2 */
                      "// pending: R4 a cast\n"               /* 3 */
                      "void A() {}\n"                         /* 4 (line 1: stop and pending) */
                      "// match: 0x00403010\n"                /* 5 */
                      "// pending: a reason without a rule\n" /* 6: error */
                      "void B() {}\n"
                      "// match: 0x00403020\n" /* 8: error, a declaration */
                      "void C();\n"
                      "// stop: orphan\n" /* 10: error */
                      "\n"
                      "// match: 0x403030\n" /* 12: warning, 8 digits */
                      "void D() {}\n"
                      "// match: 0x00403000\n" /* 14: error, annotated again */
                      "void E() {}\n"
                      "// data: 0x00403040\n" /* 16: error, extern */
                      "extern int g_x;\n"
                      "// vtable: 0x00403050\n" /* 18: error, no class */
                      "int F();\n"
                      "// data: 0x00403060\n" /* 20 */
                      "int g_iDefined = 1;\n"
                      "// match: 0x00403070\n"               /* 22 */
                      "// pending: R4 a byte-pointer read\n" /* 23 */
                      "void G() {}\n"
                      "// match: 0x00403080\n" /* 25: error */
                      "// match: 0x00403090\n" /* 26 */
                      "void H() {}\n"
                      "// data: 0x004030A0\n" /* 28: a global with constructor arguments */
                      "Asura_Foo g_xFoo(1, 2);\n"
                      "// data: 0x004030B0\n" /* 30: error, a function declaration */
                      "int GetFoo(int);\n"
                      "// vtable: 0x004030C0\n" /* 32: consecutive vtables on one class (OK) */
                      "// vtable: 0x004030D0\n" /* 33 */
                      "// pdbx: multi-inheritance\n" /* 34 */
                      "class MultiVt { int x; };\n"  /* 35 */
                      "// vtable: 0x004030C0\n" /* 36: error, duplicate vtable VA */
                      "class MultiVtDup { int x; };\n" /* 37 */
                      "// vtable: 0x004030E0\n" /* 38: error, no class follows */
                      "// vtable: 0x004030F0\n" /* 39: error, no class follows */
                      "int NotAClass();\n"     /* 40 */
                      "int I() { return 1; } // match: 0x00403100\n"  /* 41: at the end of its line */
                      "int J() { return 1; } // match: 0x00403110 // stop:\n" /* 42: error, no reason */
                      "int K() { return 1; } // match: 0x00403100\n"  /* 43: error, annotated again */
                      "int L(); // match: 0x00403120\n"},             /* 44: a declaration: not an annotation */
    };
    RulesResult r;
    REQUIRE(run_case("annot", S, COUNTOF(S), &r));
    EXPECT(&r, "annot.cpp", 1, "annot", E);
    EXPECT(&r, "annot.cpp", 6, "annot", E);
    EXPECT(&r, "annot.cpp", 8, "annot", E);
    EXPECT(&r, "annot.cpp", 10, "annot", E);
    EXPECT(&r, "annot.cpp", 12, "annot", W);
    EXPECT(&r, "annot.cpp", 14, "annot", E);
    EXPECT(&r, "annot.cpp", 16, "annot", E);
    EXPECT(&r, "annot.cpp", 18, "annot", E);
    NOTHING(&r, "annot.cpp", 20, NULL);
    NOTHING(&r, "annot.cpp", 22, NULL);
    NOTHING(&r, "annot.cpp", 23, NULL);
    EXPECT(&r, "annot.cpp", 25, "annot", E);
    NOTHING(&r, "annot.cpp", 26, NULL);
    NOTHING(&r, "annot.cpp", 28, NULL);
    EXPECT(&r, "annot.cpp", 30, "annot", E);
    NOTHING(&r, "annot.cpp", 32, "annot");
    NOTHING(&r, "annot.cpp", 33, "annot");
    EXPECT(&r, "annot.cpp", 36, "annot", E);
    EXPECT(&r, "annot.cpp", 38, "annot", E);
    EXPECT(&r, "annot.cpp", 39, "annot", E);
    NOTHING(&r, "annot.cpp", 41, NULL);
    EXPECT(&r, "annot.cpp", 42, "annot", E);
    EXPECT(&r, "annot.cpp", 43, "annot", E);
    NOTHING(&r, "annot.cpp", 44, "annot");
    bool ends = false;
    for (size_t i = 0; i < r.functions.len; i++) {
        const RulesFunction *fn = &r.functions.data[i];
        ends |= fn->va == 0x00403100 && fn->annot_line == 41 && fn->last_line == 41 && !fn->stop;
    }
    CHECK(ends);
    rules_result_free(&r);
    return 0;
}

/* ---- R17, R14, locals and parameters in function bodies ------------------------------------------------------ */

static int test_bodies(void) {
    static const Src S[] = {
        {"body.cpp", "// match: 0x00401000\n"                  /* 1 */
                     "void Foo::Bar(int iCount, int iWrong)\n" /* 2: R7 warning (iWrong) */
                     "{\n"                                     /* 3 */
                     "    int iUnusedButOriginal;\n"           /* 4 */
                     "    int iDummy;\n"                       /* 5: R17 error */
                     "    int iTotal = 0;\n"                   /* 6 */
                     "    int iExtra = iTotal;\n"              /* 7: R17 warning */
                     "    volatile int vSpin = 0;\n"           /* 8 */
                     "    volatile int vCarrier = 0;\n"        /* 9: R17 */
                     "    (void)iCount;\n"                     /* 10: R17 */
                     "    iTotal;\n"                           /* 11: R17 */
                     "    iTotal = iTotal;\n"                  /* 12: R17 */
                     "    iTotal = iCount + 0;\n"              /* 13: R17 */
                     "    iTotal = iCount * 1;\n"              /* 14: R17 */
                     "    if (iCount) { }\n"                   /* 15: R17 */
                     "    ;\n"                                 /* 16: R17 */
                     "    do { iTotal++; } while (0);\n"       /* 17: R17 */
                     "    if (0) iTotal = 2;\n"                /* 18: R17 */
                     "    goto done;\n"                        /* 19: R14 warning */
                     "done:\n"                                 /* 20: R14 warning */
                     "    Use(iExtra, vSpin, vCarrier);\n"     /* 21 */
                     "}\n"
                     "void Idioms(char *d, const char *s, int x, int y)\n" /* 23 */
                     "{\n"
                     "    while (*d++ = *s++) ;\n"                    /* 25 */
                     "    for (;;) { break; }\n"                      /* 26 */
                     "    while (x) { ; }\n"                          /* 27 */
                     "    switch (x) { case 1: break; default: ; }\n" /* 28 */
                     "    x = y = 0;\n"                               /* 29 */
                     "    Lock lock(&g_cs);\n"                                  /* 30 */
                     "    for (int i = 0; i < y; i++) x += i;\n"                /* 31 */
                     "    if (x) return; else { Use(x); }\n"                    /* 32 */
                     "    InitializeCriticalSection(&m_xCriticalSection);\n"    /* 33: call, not local decl */
                     "    DeleteCriticalSection(&m_xCriticalSection);\n"        /* 34: call, not local decl */
                     "    Consume(*pPtr);\n"                                    /* 35: call, not local decl */
                     "    Pair(&m_a, 1);\n"                                     /* 36: call, not local decl */
                     "    int (*paUnused)[4];\n"                                /* 37: real unused ptr to array (R17 W) */
                     "    int (&raUnused)[4] = arr;\n"                          /* 38: real unused ref to array (R17 W) */
                     "}\n"},
    };
    RulesResult r;
    REQUIRE(run_case("body", S, COUNTOF(S), &r));
    EXPECT(&r, "body.cpp", 2, "R7", W);
    NOTHING(&r, "body.cpp", 4, NULL);
    EXPECT(&r, "body.cpp", 5, "R17", E);
    NOTHING(&r, "body.cpp", 6, NULL);
    EXPECT(&r, "body.cpp", 7, "R17", W);
    NOTHING(&r, "body.cpp", 8, NULL);
    EXPECT(&r, "body.cpp", 9, "R17", E);
    for (u32 line = 10; line <= 18; line++) EXPECT(&r, "body.cpp", line, "R17", E);
    EXPECT(&r, "body.cpp", 19, "R14", W);
    EXPECT(&r, "body.cpp", 20, "R14", W);
    for (u32 line = 23; line <= 36; line++) NOTHING(&r, "body.cpp", line, NULL);
    EXPECT(&r, "body.cpp", 37, "R17", W);
    EXPECT(&r, "body.cpp", 38, "R17", W);
    /* errors inside the annotated function count against it; the idioms' function is not annotated */
    CHECK(rules_errors_in(&r, 0x00401000) >= 11);
    rules_result_free(&r);
    return 0;
}

/* ---- an overlay: a planned edit checked before it is written; the class keys' lines ---------------------------- */

static int test_overlay(void) {
    static const Src S[] = {
        {"ov.cpp", "\n"                                    /* 1: the annotation's line in the overlay */
                   "void Foo::Bar(int iCount, int iWrong)\n" /* 2: R7 warning once annotated */
                   "{\n"                                     /* 3 */
                   "    int iTotal = iCount;\n"              /* 4 */
                   "    Use(iTotal, iWrong);\n"              /* 5 */
                   "}\n"                                     /* 6 */
                   "\n"                                      /* 7 */
                   "template <class T>\n"                    /* 8 */
                   "class Holder {\n"                        /* 9: its class key's line */
                   "    struct Inner { int m; };\n"          /* 10 */
                   "};\n"},
    };
    RulesResult r;
    REQUIRE(run_case("overlay", S, COUNTOF(S), &r));
    NOTHING(&r, "ov.cpp", 2, "R7"); /* not annotated on disk: no PDB address to check the names against */
    rules_result_free(&r);

    char *root = path_join(g_tmp, "overlay");
    char *file = path_join(root, "src\\ov.cpp");
    char *pdb = path_join(g_tmp, "pdb");
    static const char planned[] = "// match: 0x00401000\n"
                                  "void Foo::Bar(int iCount, int iWrong)\n"
                                  "{\n"
                                  "    int iTotal = iCount;\n"
                                  "    Use(iTotal, iWrong);\n"
                                  "}\n";
    RulesOverlay ov = {file, planned, sizeof planned - 1};
    RulesOptions opt = {root, pdb, false, &ov, 1};
    const char *paths[] = {file};
    REQUIRE(rules_check(&opt, paths, 1, &r));
    EXPECT(&r, "ov.cpp", 2, "R7", W);
    bool at_va = false;
    for (size_t i = 0; i < r.findings.len; i++) {
        const RulesFinding *f = &r.findings.data[i];
        if (strcmp(f->rule, "R7") == 0 && f->line == 2 && f->func_va == 0x00401000) at_va = true;
    }
    CHECK(at_va);
    rules_result_free(&r);
    /* the disk is untouched */
    char *text = NULL;
    size_t len = 0;
    REQUIRE(fs_read_text(file, &text, &len, NULL));
    CHECK(len == strlen(S[0].text) && memcmp(text, S[0].text, len) == 0);
    free(text);

    char *src = path_join(root, "src");
    RulesTypeDefVec defs = {0};
    REQUIRE(rules_scan_types(root, src, &defs));
    bool holder = false, inner = false;
    for (size_t i = 0; i < defs.len; i++) {
        if (strcmp(defs.data[i].name, "Holder") == 0) holder = defs.data[i].line == 9 && defs.data[i].templated;
        if (strcmp(defs.data[i].name, "Holder::Inner") == 0) inner = defs.data[i].line == 10;
    }
    CHECK(holder && inner);
    rules_typedefs_free(&defs);
    free(src);
    free(pdb);
    free(file);
    free(root);
    return 0;
}

/* ---- extents --------------------------------------------------------------------------------------------------- */

static int test_extents(void) {
    static const Src S[] = {
        {"ext.cpp", "#include \"ext.h\"\n"                    /* 1 */
                    "\n"                                      /* 2 */
                    "// match: 0x00405000\n"                  /* 3 */
                    "// a comment line between\n"             /* 4 */
                    "\n"                                      /* 5 */
                    "int Ext::Get(const char *psz) const\n"   /* 6 */
                    "{\n"                                     /* 7 */
                    "    /* } */ const char *a = \"}\";\n"    /* 8 */
                    "    char c = '{';\n"                     /* 9 */
                    "    // }\n"                              /* 10 */
                    "#if 0\n"                                 /* 11 */
                    "#define X }\n"                           /* 12 */
                    "#endif\n"                                /* 13 */
                    "    if (psz) {\n"                        /* 14 */
                    "        return a[0] + c;\n"              /* 15 */
                    "    }\n"                                 /* 16 */
                    "    return 0;\n"                         /* 17 */
                    "}\n"                                     /* 18 */
                    "\n"                                      /* 19 */
                    "// match: 0x00405100\n"                  /* 20 */
                    "// stop: ORIGINAL-ASM: a MASM routine\n" /* 21 */
                    "void __cdecl Ext::operator()(int)\n"     /* 22 */
                    "{ }\n"                                   /* 23 */
                    "Ext::Ext() : m_i(0) {}\n"                /* 24 */
                    "// match: 0x00405500\n"                  /* 25 */
                    "Ext &Ext::operator=(const Ext &x)\n"     /* 26 */
                    "{ m_i = x.m_i; return *this; }\n"},      /* 27 */
        {"ext.h", "#pragma once\n"                            /* 1 */
                  "class Ext {\n"                             /* 2 */
                  "public:\n"                                 /* 3 */
                  "    // match: 0x00405200\n"                /* 4 */
                  "    // pending: R17 a probe\n"             /* 5 */
                  "    int Inline() const { return m_i; }\n"  /* 6 */
                  "    // match: 0x00405300\n"                /* 7 */
                  "    template<class T> static T Swap(const T x) { return x; }\n" /* 8 */
                  "    // match: 0x00405400\n"                /* 9 */
                  "    Ext &operator=(const Ext &o) { m_i = o.m_i; return *this; }\n" /* 10 */
                  "    int m_i;\n"                            /* 11 */
                  "};\n"},
    };
    RulesResult r;
    REQUIRE(run_case("extents", S, COUNTOF(S), &r));
    CHECK_U64(r.errors, 0);
    REQUIRE(r.functions.len == 6);
    const RulesFunction *a = NULL, *b = NULL, *c = NULL, *d = NULL;
    for (size_t i = 0; i < r.functions.len; i++) {
        const RulesFunction *x = &r.functions.data[i];
        if (x->va == 0x00405000) a = x;
        if (x->va == 0x00405100) b = x;
        if (x->va == 0x00405200) c = x;
        if (x->va == 0x00405500) d = x; /* operator=: its `=` is not an assignment */
    }
    REQUIRE(a && b && c && d);
    CHECK_STR(d->name, "Ext::operator=");
    CHECK_U64(d->first_line, 26);
    CHECK_U64(d->last_line, 27);
    CHECK(str_isuffix(a->file, "ext.cpp"));
    CHECK_U64(a->va, 0x00405000);
    CHECK_U64(a->annot_line, 3);
    CHECK_U64(a->first_line, 6);
    CHECK_U64(a->last_line, 18);
    CHECK_STR(a->name, "Ext::Get");
    CHECK(!a->stop && !a->pending && !a->original_asm);
    CHECK_U64(b->va, 0x00405100);
    CHECK_U64(b->first_line, 22);
    CHECK_U64(b->last_line, 23);
    CHECK_STR(b->name, "Ext::operator()");
    CHECK(b->stop && b->original_asm && !b->pending);
    CHECK(str_isuffix(c->file, "ext.h"));
    CHECK_U64(c->va, 0x00405200);
    CHECK_U64(c->first_line, 6);
    CHECK_U64(c->last_line, 6);
    CHECK_STR(c->name, "Inline");
    CHECK(c->pending && !c->stop);
    const RulesFunction *at = rules_function_at(&r, a->file, 12);
    CHECK(at && at->va == 0x00405000);
    CHECK(rules_function_at(&r, a->file, 19) == NULL);
    CHECK(rules_function_at(&r, a->file, 24) == NULL);
    rules_result_free(&r);
    return 0;
}

/* ---- UnitTest macro lines --------------------------------------------------------------------------------------- */

static int test_unittest_lines(void) {
    static const Src S[] = {
        {"ut.cpp", "// match: 0x00406100\n"                                                                     /* 1 */
                   "ASURA_UNITTEST_TEST(A, B) // vtable: 0x00407000 // data: 0x00408000 // match: 0x00406000\n" /* 2 */
                   "{\n"                                                                                        /* 3 */
                   "    __asm nop\n"                                                                            /* 4 */
                   "}\n"                                                                                        /* 5 */
                   "\n"
                   "ASURA_UNITTEST_TEST(A, C) // match: 0x00406200 // pending: R4 a cast\n"                     /* 7 */
                   "{\n"
                   "}\n"},
    };
    RulesResult r;
    REQUIRE(run_case("unittest", S, COUNTOF(S), &r));
    CHECK_U64(r.errors, 1); /* the body below the line is checked, as PerformTest's */
    EXPECT(&r, "ut.cpp", 4, "R18", E);
    REQUIRE(r.functions.len == 3);
    for (size_t i = 0; i < r.functions.len; i++) {
        const RulesFunction *x = &r.functions.data[i];
        if (x->va == 0x00406100) {
            CHECK_STR(x->name, "ABTest::PerformTest");
            CHECK(x->annot_line == 1 && x->first_line == 2 && x->last_line == 5);
        } else if (x->va == 0x00406000) {
            CHECK_STR(x->name, "ABTest::ABTest");
            CHECK(x->annot_line == 2 && x->first_line == 2 && x->last_line == 2 && !x->pending);
        } else {
            CHECK_STR(x->name, "ACTest::ACTest");
            CHECK(x->va == 0x00406200 && x->pending && x->annot_line == 7);
        }
    }
    const RulesFunction *at = rules_function_at(&r, r.functions.data[0].file, 4);
    CHECK(at && at->va == 0x00406100);
    rules_result_free(&r);

    static const Src BAD[] = {
        {"bad.cpp", "ASURA_UNITTEST_TEST(A, B) // match: 0x00406000 // data: 0x00408000\n" /* 1: the order */
                    "{\n"
                    "}\n"
                    "void ACTest::PerformTest() // vtable: 0x00407000 // match: 0x00406200\n" /* 4: not a macro line */
                    "{\n"
                    "}\n"
                    "ASURA_UNITTEST_TEST(A, D) // data: 0x00408100\n" /* 7 */
                    "{\n"
                    "}\n"
                    "ASURA_UNITTEST_TEST(A, E) // data: 0x00408100\n" /* 10: annotated again */
                    "{\n"
                    "}\n"},
    };
    REQUIRE(run_case("unittest_bad", BAD, COUNTOF(BAD), &r));
    CHECK_U64(r.errors, 3);
    EXPECT(&r, "bad.cpp", 1, "annot", E);
    EXPECT(&r, "bad.cpp", 4, "annot", E);
    EXPECT(&r, "bad.cpp", 10, "annot", E);
    rules_result_free(&r);
    return 0;
}

/* ---- `// data:` at a definition's line end, and a template's instances ------------------------------------------ */

static int test_data_lines(void) {
    static const Src S[] = {
        {"dl.cpp", "int g_iA = 1; // data: 0x00408000\n"
                   "static int g_iB; // data: 0x00408004 // stop: CRC\n"
                   "Foo Foo::s_xC(1, NULL); // data: 0x00408008\n"
                   "template <class T>\n"
                   "void *(__cdecl *L<T>::s_p)() = 0; // data: 0x00408010, 0x00408014\n"
                   "template <class T> int L<T>::s_q = 0; // data: 0x00408018\n"
                   "// vtable: 0x00407000, 0x00407010\n"
                   "// vtable: 0x00407020\n"
                   "template <class T>\n"
                   "class Desc {\n"
                   "};\n"},
    };
    RulesResult r;
    REQUIRE(run_case("data_lines", S, COUNTOF(S), &r));
    CHECK_U64(count_rule(&r, "annot"), 0);
    rules_result_free(&r);

    static const Src BAD[] = {
        {"dl_bad.cpp", "int g_iA; // data: 0x00408000 on the next line\n" /* 1 */
                       "int g_iB; int g_iC; // data: 0x00408004\n"       /* 2 */
                       "extern int g_iD; // data: 0x00408008\n"          /* 3 */
                       "int g_iE; // data: 0x00408010, 0x00408014\n"     /* 4: not a template's */
                       "int g_iF; // data: 0x00408010\n"                 /* 5: again */
                       "// vtable: 0x00407000, 0x00407010\n"             /* 6: not a template's */
                       "class P {\n"
                       "};\n"
                       "int g_iG; // data: 0x00408020 // pending: R4 a cast\n" /* 9: under match: only */
                       "// data: 0x00408030, 0x00408034\n"                     /* 10: a specialization */
                       "template <> int L<int>::s_i;\n"
                       "template <class T>\n"
                       "int L<T>::s_i; // data: 0x00408040, 0x00408040\n"}, /* 13: twice in the list */
    };
    REQUIRE(run_case("data_lines_bad", BAD, COUNTOF(BAD), &r));
    static const u32 LINES[] = {1, 2, 3, 4, 5, 6, 9, 10, 13};
    for (size_t i = 0; i < COUNTOF(LINES); i++) EXPECT(&r, "dl_bad.cpp", LINES[i], "annot", E);
    CHECK_U64(count_rule(&r, "annot"), COUNTOF(LINES));
    rules_result_free(&r);
    return 0;
}

/* ---- without the PDB tables: a note, and the other checks still run ------------------------------------------ */

static int test_no_pdb(void) {
    static const Src S[] = {
        {"np.h", "#pragma once\n"
                 "class Vt {\n"
                 "    virtual void vfunc1();\n" /* 3: R13, without the PDB too */
                 "};\n"},
        {"np.cpp", "// match: 0x00406000\n"
                   "void F(char *p)\n"
                   "{\n"
                   "    int iUnused;\n"                     /* 4: R17 warning (no PDB locals) */
                   "    Use(reinterpret_cast<int *>(p));\n" /* 5: R4 */
                   "}\n"},
    };
    RulesResult r;
    REQUIRE(run_case_pdb("nopdb", S, COUNTOF(S), "no-such-pdb", &r));
    EXPECT(&r, "np.h", 3, "R13", E);
    EXPECT(&r, "np.cpp", 4, "R17", W);
    EXPECT(&r, "np.cpp", 5, "R4", E);
    CHECK(r.notes.len > 0);
    bool members = false;
    for (size_t i = 0; i < r.notes.len; i++) members |= strstr(r.notes.data[i], "members.tsv") != NULL;
    CHECK(members);
    rules_result_free(&r);
    return 0;
}

static int run(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: test_rules <temporary folder>\n");
        return 1;
    }
    g_tmp = argv[1];
    REQUIRE(fs_mkdirs(g_tmp));
    REQUIRE(write_pdb());
    int rc = 0;
    rc |= test_asm_steering();
    rc |= test_casts();
    rc |= test_names();
    rc |= test_dialect();
    rc |= test_types();
    rc |= test_globals();
    rc |= test_members();
    rc |= test_annotations();
    rc |= test_bodies();
    rc |= test_overlay();
    rc |= test_extents();
    rc |= test_unittest_lines();
    rc |= test_data_lines();
    rc |= test_no_pdb();

    /* UTF-16LE LF source with // Class::Method + multi-line signature + elaborated return type: annotations are
       read, and the encoding itself is one R23 error */
    {
        char *sub = path_join(g_tmp, "u16_annot");
        char *src_dir = path_join(sub, "src");
        REQUIRE(fs_mkdirs(src_dir));
        char *fp = path_join(src_dir, "u16.cpp");
        static const char body[] =
            "// match: 0x00409000\n"
            "// Foo::Make\n"
            "struct Foo *\n"
            "Foo::Make(\n"
            "    int a,\n"
            "    int b)\n"
            "{\n"
            "    return 0;\n"
            "}\n";
        size_t n = 2 + (sizeof body - 1) * 2;
        u8 *u16 = xmalloc(n);
        u16[0] = 0xFF;
        u16[1] = 0xFE;
        for (size_t k = 0; k < sizeof body - 1; k++) {
            u16[2 + k * 2] = (u8)body[k];
            u16[2 + k * 2 + 1] = 0;
        }
        REQUIRE(fs_write_atomic(fp, u16, n));
        free(u16);
        RulesOptions opt = {sub, NULL, true};
        RulesResult res;
        REQUIRE(rules_check(&opt, NULL, 0, &res));
        CHECK_U64(res.errors, 1);
        CHECK_U64(res.functions.len, 1);
        if (res.functions.len == 1) {
            CHECK_U64(res.functions.data[0].va, 0x00409000);
            CHECK_STR(res.functions.data[0].name, "Foo::Make");
        }
        rules_result_free(&res);
        free(fp), free(src_dir), free(sub);
    }
    return rc;
}

TEST_MAIN(run)
