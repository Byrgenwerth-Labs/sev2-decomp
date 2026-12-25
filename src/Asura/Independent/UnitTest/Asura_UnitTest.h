#pragma once

#include "Core/Asura_String.h"

class Asura_UnitTest_TestResult;

// vtable: 0x019389BC
class Asura_UnitTest_Test {
public:
    // addr: 0x01234670
    Asura_UnitTest_Test(const Asura_String &);
    // addr: 0x00CD99C0
    virtual ~Asura_UnitTest_Test();
    void Run(Asura_UnitTest_TestResult &);
    void SetNext(Asura_UnitTest_Test *);
    Asura_UnitTest_Test *GetNext() const;
    const char *GetName() const;

protected:
    Asura_String m_xName;
    Asura_UnitTest_TestResult *m_pxResult;
    Asura_UnitTest_Test *m_pxNext;
    virtual void PerformTest() = 0;
};

class Asura_UnitTest_Failure {
public:
    Asura_UnitTest_Failure(const Asura_String &, const Asura_String &, int, const Asura_String &, const Asura_String &);
    Asura_UnitTest_Failure(const Asura_String &, const Asura_String &, int, const Asura_String &);
    Asura_String m_xMessage;
    Asura_String m_xTestName;
    Asura_String m_xFileName;
    int m_iLineNumber;
};

class Asura_UnitTest_TestResult {
public:
    Asura_UnitTest_TestResult();
    void TestsStarted();
    void AddFailure(const Asura_UnitTest_Failure &);
    void TestsEnded(unsigned int);
    int GetFailureCount();

private:
    int m_iFailureCount;
};

class Asura_UnitTest_TestRegistry {
public:
    static void AddTest(Asura_UnitTest_Test *);
    static void RunAllTests(Asura_UnitTest_TestResult &);

private:
    static Asura_UnitTest_TestRegistry &GetInstance();
    void Add(Asura_UnitTest_Test *);
    void Run(Asura_UnitTest_TestResult &);
    Asura_UnitTest_Test *m_pxTests;
};

// addr: 0x012348F0
Asura_String StringFrom(bool);
// addr: 0x012349E0
Asura_String StringFrom(const char *);
// addr: 0x01234A40
Asura_String StringFrom(int);
// addr: 0x01234B10
Asura_String StringFrom(unsigned int);
// addr: 0x01234BE0
Asura_String HexStringFrom(unsigned int);
// addr: 0x01234CB0
Asura_String StringFrom(float);
// addr: 0x01234DB0
Asura_String StringFrom(const Asura_String &);
// addr: 0x01234E10
Asura_String StringFrom(const Asura_Vector_3 &);

// guess: the names, the argument order and the split into two macros. The PDB has the class (base, PARENT, members), and in the
// 352 tests the constructor and the instance stand on one line, right above PerformTest's `{`.
#define ASURA_UNITTEST_TEST_DERIVED(base, group, name) \
    class group##name##Test : public base { \
        typedef base PARENT; \
    public: \
        group##name##Test() : PARENT(#group ": " #name) {} \
    protected: \
        virtual void PerformTest(); \
    }; \
    group##name##Test group##name##Instance; \
    void group##name##Test::PerformTest()

#define ASURA_UNITTEST_TEST(group, name) ASURA_UNITTEST_TEST_DERIVED(Asura_UnitTest_Test, group, name)

// guess: macro names from the test failure paths and single-line expansions; outer { ... } matches CppUnitLite CHECK,
// Asura statement-macro style (-W4 -WX rejects do/while(0)), MemHeap's +1 scope/check (0x01392170) and CrossProduct's c_p1=0 (0x01355570).
#define ASURA_UNITTEST_CHECK(condition) \
    { if (!(condition)) { \
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, __FILE__, __LINE__, #condition)); \
        __debugbreak(); \
    } }

#define ASURA_UNITTEST_CHECK_EQUAL(expected, actual) \
    { if ((expected) != (actual)) { \
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, __FILE__, __LINE__, StringFrom(expected), StringFrom(actual))); \
        __debugbreak(); \
    } }

#define ASURA_UNITTEST_CHECK_HEX_EQUAL(expected, actual) \
    { if ((expected) != (actual)) { \
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, __FILE__, __LINE__, HexStringFrom(expected), HexStringFrom(actual))); \
        __debugbreak(); \
    } }

#define ASURA_UNITTEST_CHECK_FLOAT(expected, actual, tolerance) \
    { \
        float fExpectedTemp = (expected); \
        float fActualTemp = (actual); \
        if (fabsf(fExpectedTemp - fActualTemp) > (tolerance)) { \
            m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, __FILE__, __LINE__, \
                StringFrom(fExpectedTemp), StringFrom(fActualTemp))); \
            __debugbreak(); \
        } \
    }

extern bool evilg_Asura_UnitTest_Physics_Ragdoll;

extern bool evilg_Asura_UnitTest_Maths_SoA;

void Asura_UnitTest_RunAllTests();
void Asura_UnitTest_RunAllTests(Asura_UnitTest_TestResult &);
Asura_String HexStringFrom(unsigned int);
Asura_String StringFrom(const Asura_IntVector_2 &);

extern bool evilg_Asura_UnitTest_64Bit;
extern bool evilg_Asura_UnitTest_BitPacker;
extern bool evilg_Asura_UnitTest_ChunkSystem;
extern bool evilg_Asura_UnitTest_FixedArray;
extern bool evilg_Asura_UnitTest_HeapArray;
extern bool evilg_Asura_UnitTest_ListsPoolsEtc;
extern bool evilg_Asura_UnitTest_Maths;
extern bool evilg_Asura_UnitTest_Maths_Trig;
extern bool evilg_Asura_UnitTest_Maths_Vector3;
extern bool evilg_Asura_UnitTest_Maths_Vector4;
extern bool evilg_Asura_UnitTest_Memheap;
extern bool evilg_Asura_UnitTest_Multithread;
extern bool evilg_Asura_UnitTest_String;
























































































// match: 0x00CD99C0
inline Asura_UnitTest_Test::~Asura_UnitTest_Test() { }
// match: 0x012345F0
inline void Asura_UnitTest_Test::Run(Asura_UnitTest_TestResult &xResult)
{
    m_pxResult = &xResult;

    PerformTest();

    m_pxResult = NULL;
}

// guess: the equality checks differ only in their conversion or comparison; outer { ... } by symmetry with ASURA_UNITTEST_CHECK.
#define ASURA_UNITTEST_CHECK_HEX(expected, actual) \
    { if ((expected) != (actual)) { \
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, __FILE__, __LINE__, HexStringFrom(expected), HexStringFrom(actual))); \
        __debugbreak(); \
    } }

#define ASURA_UNITTEST_CHECK_VECTOR3(expected, actual, tolerance) \
    { if (!(expected).ApproximatelyEquals((actual), (tolerance))) { \
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, __FILE__, __LINE__, StringFrom(expected), StringFrom(actual))); \
        __debugbreak(); \
    } }

// guess: matching single-line expansions in the two random vector tests.
#define ASURA_UNITTEST_CHECK_DISTRIBUTION(values, count) \
    { \
        float fMean = 0.0f; \
        for (int i = 0; i < (count); ++i) { \
            fMean += (values)[i]; \
        } \
        fMean /= (count); \
        float fStandardDeviation = Asura_Maths::Sqrt(fMean); \
        for (int i = 0; i < (count); ++i) { \
            if ((fMean - (values)[i]) / fStandardDeviation > 5.0f) { \
                m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, __FILE__, __LINE__, \
                    "app. equal array element pop.", " not the case here: one or more array elements out of bounds")); \
                __debugbreak(); \
                return; \
            } \
        } \
    }
