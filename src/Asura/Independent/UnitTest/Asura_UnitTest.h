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
// addr: 0x01234CB0
Asura_String StringFrom(float);
// addr: 0x01234DB0
Asura_String StringFrom(const Asura_String &);
// addr: 0x01234E10
Asura_String StringFrom(const Asura_Vector_3 &);

// guess: macro names from the test failure paths and the single-line expansions.
#define ASURA_UNITTEST_CHECK(condition) \
    if (!(condition)) { \
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, __FILE__, __LINE__, #condition)); \
        __debugbreak(); \
    }

#define ASURA_UNITTEST_CHECK_EQUAL(expected, actual) \
    if ((expected) != (actual)) { \
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, __FILE__, __LINE__, StringFrom(expected), StringFrom(actual))); \
        __debugbreak(); \
    }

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

// vtable: 0x019B5FA0
class Asura_PhysicsRayIntersectsTriTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_PhysicsRayIntersectsTriTest();

protected:
    virtual void PerformTest();
};

extern bool evilg_Asura_UnitTest_Physics_Ragdoll;
extern Asura_PhysicsRayIntersectsTriTest Asura_PhysicsRayIntersectsTriInstance;
