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

#define ASURA_UNITTEST_CHECK_HEX_EQUAL(expected, actual) \
    if ((expected) != (actual)) { \
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, __FILE__, __LINE__, HexStringFrom(expected), HexStringFrom(actual))); \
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

extern bool evilg_Asura_UnitTest_Maths_SoA;

// vtable: 0x019B0C44
class Asura_SoA_FloatEqualityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x01346EB0
    Asura_SoA_FloatEqualityTest() : PARENT("Asura_SoA_Float: Equality") { }

protected:
    virtual void PerformTest();
};

extern Asura_SoA_FloatEqualityTest Asura_SoA_FloatEqualityInstance;

// vtable: 0x019B0C70
class Asura_SoA_FloatInequalityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x01347000
    Asura_SoA_FloatInequalityTest() : PARENT("Asura_SoA_Float: Inequality") { }

protected:
    virtual void PerformTest();
};

extern Asura_SoA_FloatInequalityTest Asura_SoA_FloatInequalityInstance;

// vtable: 0x019B0CA0
class Asura_SoA_FloatConstructorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x01347150
    Asura_SoA_FloatConstructorsTest() : PARENT("Asura_SoA_Float: Constructors") { }

protected:
    virtual void PerformTest();
};

extern Asura_SoA_FloatConstructorsTest Asura_SoA_FloatConstructorsInstance;

// vtable: 0x019B0CD0
class Asura_SoA_FloatMultiplyTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x013472A0
    Asura_SoA_FloatMultiplyTest() : PARENT("Asura_SoA_Float: Multiply") { }

protected:
    virtual void PerformTest();
};

extern Asura_SoA_FloatMultiplyTest Asura_SoA_FloatMultiplyInstance;

// vtable: 0x019B0CFC
class Asura_SoA_FloatAdditionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x013473F0
    Asura_SoA_FloatAdditionTest() : PARENT("Asura_SoA_Float: Addition") { }

protected:
    virtual void PerformTest();
};

extern Asura_SoA_FloatAdditionTest Asura_SoA_FloatAdditionInstance;

// vtable: 0x019B0D28
class Asura_SoA_Vector_3GetTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x01347540
    Asura_SoA_Vector_3GetTest() : PARENT("Asura_SoA_Vector_3: Get") { }

protected:
    virtual void PerformTest();
};

extern Asura_SoA_Vector_3GetTest Asura_SoA_Vector_3GetInstance;

// vtable: 0x019B0D50
class Asura_SoA_Vector_3DotProductTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x01347690
    Asura_SoA_Vector_3DotProductTest() : PARENT("Asura_SoA_Vector_3: DotProduct") { }

protected:
    virtual void PerformTest();
};

extern Asura_SoA_Vector_3DotProductTest Asura_SoA_Vector_3DotProductInstance;

// vtable: 0x019B0D84
class Asura_SoA_Vector_3ApplyMatrixTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x013477E0
    Asura_SoA_Vector_3ApplyMatrixTest() : PARENT("Asura_SoA_Vector_3: ApplyMatrix") { }

protected:
    virtual void PerformTest();
};

extern Asura_SoA_Vector_3ApplyMatrixTest Asura_SoA_Vector_3ApplyMatrixInstance;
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
// match: 0x012345F0
inline void Asura_UnitTest_Test::Run(Asura_UnitTest_TestResult &xResult)
{
    m_pxResult = &xResult;

    PerformTest();

    m_pxResult = NULL;
}
