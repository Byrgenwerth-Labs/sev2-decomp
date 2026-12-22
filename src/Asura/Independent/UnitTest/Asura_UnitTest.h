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
    { if (!(condition)) { \
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, __FILE__, __LINE__, #condition)); \
        __debugbreak(); \
    } }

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
// match: 0x00CD99C0
inline Asura_UnitTest_Test::~Asura_UnitTest_Test()
{
}

// match: 0x012345F0
inline void Asura_UnitTest_Test::Run(Asura_UnitTest_TestResult &xResult)
{
    m_pxResult = &xResult;

    PerformTest();

    m_pxResult = NULL;
}

// vtable: 0x019B205C
class Asura_AVector3ConstructorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3ConstructorsTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3ConstructorsTest Asura_AVector3ConstructorsInstance;

// vtable: 0x019B208C
class Asura_AVector3AssignmentTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3AssignmentTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3AssignmentTest Asura_AVector3AssignmentInstance;

// vtable: 0x019B20B8
class Asura_AVector3LoadAndStoreTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3LoadAndStoreTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3LoadAndStoreTest Asura_AVector3LoadAndStoreInstance;

// vtable: 0x019B20E8
class Asura_AVector3PlusEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3PlusEqualsTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3PlusEqualsTest Asura_AVector3PlusEqualsInstance;

// vtable: 0x019B2114
class Asura_AVector3MinusEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3MinusEqualsTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3MinusEqualsTest Asura_AVector3MinusEqualsInstance;

// vtable: 0x019B2144
class Asura_AVector3TimesEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3TimesEqualsTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3TimesEqualsTest Asura_AVector3TimesEqualsInstance;

// vtable: 0x019B2174
class Asura_AVector3DivideEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3DivideEqualsTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3DivideEqualsTest Asura_AVector3DivideEqualsInstance;

// vtable: 0x019B21A4
class Asura_AVector3UnaryMinusTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3UnaryMinusTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3UnaryMinusTest Asura_AVector3UnaryMinusInstance;

// vtable: 0x019B21D0
class Asura_AVector3AdditionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3AdditionTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3AdditionTest Asura_AVector3AdditionInstance;

// vtable: 0x019B21FC
class Asura_AVector3SubtractionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3SubtractionTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3SubtractionTest Asura_AVector3SubtractionInstance;

// vtable: 0x019B222C
class Asura_AVector3ScalarMultiplicationTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3ScalarMultiplicationTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3ScalarMultiplicationTest Asura_AVector3ScalarMultiplicationInstance;

// vtable: 0x019B2264
class Asura_AVector3ScalarDivisionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3ScalarDivisionTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3ScalarDivisionTest Asura_AVector3ScalarDivisionInstance;

// vtable: 0x019B2298
class Asura_AVector3DotProductTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3DotProductTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3DotProductTest Asura_AVector3DotProductInstance;

// vtable: 0x019B22C4
class Asura_AVector3CrossProductTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3CrossProductTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3CrossProductTest Asura_AVector3CrossProductInstance;

// vtable: 0x019B22F4
class Asura_AVector3EqualityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3EqualityTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3EqualityTest Asura_AVector3EqualityInstance;

// vtable: 0x019B2320
class Asura_AVector3ApproximateEqualityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3ApproximateEqualityTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3ApproximateEqualityTest Asura_AVector3ApproximateEqualityInstance;

// vtable: 0x019B2358
class Asura_AVector3InequalityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3InequalityTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3InequalityTest Asura_AVector3InequalityInstance;

// vtable: 0x019B2384
class Asura_AVector3ComparisonsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3ComparisonsTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3ComparisonsTest Asura_AVector3ComparisonsInstance;

// vtable: 0x019B23B4
class Asura_AVector3VectorTimesEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3VectorTimesEqualsTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3VectorTimesEqualsTest Asura_AVector3VectorTimesEqualsInstance;

// vtable: 0x019B23E8
class Asura_AVector3NormaliseTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3NormaliseTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3NormaliseTest Asura_AVector3NormaliseInstance;

// vtable: 0x019B2414
class Asura_AVector3NormaliseReturningMagnitudeTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3NormaliseReturningMagnitudeTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3NormaliseReturningMagnitudeTest Asura_AVector3NormaliseReturningMagnitudeInstance;

// vtable: 0x019B2454
class Asura_AVector3FloorTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3FloorTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3FloorTest Asura_AVector3FloorInstance;

// vtable: 0x019B247C
class Asura_AVector3CeilingTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3CeilingTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3CeilingTest Asura_AVector3CeilingInstance;

// vtable: 0x019B24A4
class Asura_AVector3MagnitudeTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3MagnitudeTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3MagnitudeTest Asura_AVector3MagnitudeInstance;

// vtable: 0x019B24D0
class Asura_AVector3MagnitudeSquaredTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3MagnitudeSquaredTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3MagnitudeSquaredTest Asura_AVector3MagnitudeSquaredInstance;

// vtable: 0x019B2504
class Asura_AVector3ZeroTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3ZeroTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3ZeroTest Asura_AVector3ZeroInstance;

// vtable: 0x019B252C
class Asura_AVector3GetXYZTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3GetXYZTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3GetXYZTest Asura_AVector3GetXYZInstance;

// vtable: 0x019B2554
class Asura_AVector3SetXYZTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3SetXYZTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3SetXYZTest Asura_AVector3SetXYZInstance;

// vtable: 0x019B257C
class Asura_AVector3GetElementTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3GetElementTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3GetElementTest Asura_AVector3GetElementInstance;

// vtable: 0x019B25A8
class Asura_AVector3SetElementTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3SetElementTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3SetElementTest Asura_AVector3SetElementInstance;

// vtable: 0x019B25D4
class Asura_AVector3SelectTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector3SelectTest();

protected:
    virtual void PerformTest();
};

extern Asura_AVector3SelectTest Asura_AVector3SelectInstance;

// vtable: 0x019B25FC
class Asura_AMatrix3x3ConstructorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix3x3ConstructorsTest();

protected:
    virtual void PerformTest();
};

extern Asura_AMatrix3x3ConstructorsTest Asura_AMatrix3x3ConstructorsInstance;

// vtable: 0x019B2630
class Asura_AMatrix3x3FromToMat3Test : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix3x3FromToMat3Test();

protected:
    virtual void PerformTest();
};

extern Asura_AMatrix3x3FromToMat3Test Asura_AMatrix3x3FromToMat3Instance;

// vtable: 0x019B2660
class Asura_AMatrix3x3AssignmentTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix3x3AssignmentTest();

protected:
    virtual void PerformTest();
};

extern Asura_AMatrix3x3AssignmentTest Asura_AMatrix3x3AssignmentInstance;

// vtable: 0x019B2690
class Asura_AMatrix3x3GetColumnsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix3x3GetColumnsTest();

protected:
    virtual void PerformTest();
};

extern Asura_AMatrix3x3GetColumnsTest Asura_AMatrix3x3GetColumnsInstance;

// vtable: 0x019B26C0
class Asura_AMatrix3x3TransposeTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix3x3TransposeTest();

protected:
    virtual void PerformTest();
};

extern Asura_AMatrix3x3TransposeTest Asura_AMatrix3x3TransposeInstance;

// vtable: 0x019B26F0
class Asura_AMatrix3x3ApplyMatrixToVectorTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix3x3ApplyMatrixToVectorTest();

protected:
    virtual void PerformTest();
};

extern Asura_AMatrix3x3ApplyMatrixToVectorTest Asura_AMatrix3x3ApplyMatrixToVectorInstance;

// vtable: 0x019B272C
class Asura_AMatrix3x3ApplyTransposeToVectorTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix3x3ApplyTransposeToVectorTest();

protected:
    virtual void PerformTest();
};

extern Asura_AMatrix3x3ApplyTransposeToVectorTest Asura_AMatrix3x3ApplyTransposeToVectorInstance;

// vtable: 0x019B276C
class Asura_AMatrix3x3IdentityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix3x3IdentityTest();

protected:
    virtual void PerformTest();
};

extern Asura_AMatrix3x3IdentityTest Asura_AMatrix3x3IdentityInstance;

// vtable: 0x019B2798
class Asura_AMatrix3x3MatrixMultiplyTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix3x3MatrixMultiplyTest();

protected:
    virtual void PerformTest();
};

extern Asura_AMatrix3x3MatrixMultiplyTest Asura_AMatrix3x3MatrixMultiplyInstance;

// vtable: 0x019B27CC
class Asura_AMatrix3x3ScalingTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix3x3ScalingTest();

protected:
    virtual void PerformTest();
};

extern Asura_AMatrix3x3ScalingTest Asura_AMatrix3x3ScalingInstance;

// vtable: 0x019B27F8
class Asura_AMatrix3x3ZeroTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix3x3ZeroTest();

protected:
    virtual void PerformTest();
};

extern Asura_AMatrix3x3ZeroTest Asura_AMatrix3x3ZeroInstance;

// vtable: 0x019B2820
class Asura_AMatrix3x3EqualityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix3x3EqualityTest();

protected:
    virtual void PerformTest();
};

extern Asura_AMatrix3x3EqualityTest Asura_AMatrix3x3EqualityInstance;

// vtable: 0x019B284C
class Asura_AMatrix3x3InqualityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix3x3InqualityTest();

protected:
    virtual void PerformTest();
};

extern Asura_AMatrix3x3InqualityTest Asura_AMatrix3x3InqualityInstance;

// vtable: 0x019B287C
class Asura_QuatRotateVectorAlignedTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatRotateVectorAlignedTest();

protected:
    virtual void PerformTest();
};

extern Asura_QuatRotateVectorAlignedTest Asura_QuatRotateVectorAlignedInstance;

// vtable: 0x019B28B0
class Asura_QuatFromRotationAlignedTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatFromRotationAlignedTest();

protected:
    virtual void PerformTest();
};

extern Asura_QuatFromRotationAlignedTest Asura_QuatFromRotationAlignedInstance;

// vtable: 0x019B28E4
class Asura_CompressedVector3CompressionAndExtractionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_CompressedVector3CompressionAndExtractionTest();

protected:
    virtual void PerformTest();
};

extern Asura_CompressedVector3CompressionAndExtractionTest Asura_CompressedVector3CompressionAndExtractionInstance;

// guess: the equality checks differ only in their conversion or comparison.
#define ASURA_UNITTEST_CHECK_HEX(expected, actual) \
    if ((expected) != (actual)) { \
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, __FILE__, __LINE__, HexStringFrom(expected), HexStringFrom(actual))); \
        __debugbreak(); \
    }

#define ASURA_UNITTEST_CHECK_VECTOR3(expected, actual, tolerance) \
    if (!(expected).ApproximatelyEquals((actual), (tolerance))) { \
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, __FILE__, __LINE__, StringFrom(expected), StringFrom(actual))); \
        __debugbreak(); \
    }

// vtable: 0x019ADE9C
class SegmentNearestPointOnLineSegmentTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SegmentNearestPointOnLineSegmentTest();
protected:
    virtual void PerformTest();
};
extern SegmentNearestPointOnLineSegmentTest SegmentNearestPointOnLineSegmentInstance;

// vtable: 0x019ADED4
class SegmentGetMinDistSqdBetweenLineSegmentAndRayTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SegmentGetMinDistSqdBetweenLineSegmentAndRayTest();
protected:
    virtual void PerformTest();
};
extern SegmentGetMinDistSqdBetweenLineSegmentAndRayTest SegmentGetMinDistSqdBetweenLineSegmentAndRayInstance;

// vtable: 0x019ADF18
class SegmentRayIntersectsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SegmentRayIntersectsTest();
protected:
    virtual void PerformTest();
};
extern SegmentRayIntersectsTest SegmentRayIntersectsInstance;

// vtable: 0x019ADF40
class IntVector2ArrayAccessorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    IntVector2ArrayAccessorsTest();
protected:
    virtual void PerformTest();
};
extern IntVector2ArrayAccessorsTest IntVector2ArrayAccessorsInstance;

// vtable: 0x019ADF6C
class IntVector2ScalingTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    IntVector2ScalingTest();
protected:
    virtual void PerformTest();
};
extern IntVector2ScalingTest IntVector2ScalingInstance;

// vtable: 0x019ADF90
class IntVector2AdditionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    IntVector2AdditionTest();
protected:
    virtual void PerformTest();
};
extern IntVector2AdditionTest IntVector2AdditionInstance;

// vtable: 0x019ADFB8
class IntVector2PlusEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    IntVector2PlusEqualsTest();
protected:
    virtual void PerformTest();
};
extern IntVector2PlusEqualsTest IntVector2PlusEqualsInstance;

// vtable: 0x019ADFE0
class IntVector2SubtractionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    IntVector2SubtractionTest();
protected:
    virtual void PerformTest();
};
extern IntVector2SubtractionTest IntVector2SubtractionInstance;

// vtable: 0x019AE008
class IntVector2MinusEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    IntVector2MinusEqualsTest();
protected:
    virtual void PerformTest();
};
extern IntVector2MinusEqualsTest IntVector2MinusEqualsInstance;

// vtable: 0x019AE030
class IntVector2TimesTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    IntVector2TimesTest();
protected:
    virtual void PerformTest();
};
extern IntVector2TimesTest IntVector2TimesInstance;

// vtable: 0x019AE054
class IntVector2TimesEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    IntVector2TimesEqualsTest();
protected:
    virtual void PerformTest();
};
extern IntVector2TimesEqualsTest IntVector2TimesEqualsInstance;

// vtable: 0x019AE07C
class IntVector2DivideEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    IntVector2DivideEqualsTest();
protected:
    virtual void PerformTest();
};
extern IntVector2DivideEqualsTest IntVector2DivideEqualsInstance;

// vtable: 0x019AE0A8
class IntVector2EqualityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    IntVector2EqualityTest();
protected:
    virtual void PerformTest();
};
extern IntVector2EqualityTest IntVector2EqualityInstance;

// vtable: 0x019AE0D0
class IntVector2InequalityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    IntVector2InequalityTest();
protected:
    virtual void PerformTest();
};
extern IntVector2InequalityTest IntVector2InequalityInstance;

// vtable: 0x019AE0F8
class FloatingPointEnvironmentRoundingModeTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    FloatingPointEnvironmentRoundingModeTest();
protected:
    virtual void PerformTest();
};
extern FloatingPointEnvironmentRoundingModeTest FloatingPointEnvironmentRoundingModeInstance;

// vtable: 0x019AE134
class Asura_MathsAbsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsAbsTest();
protected:
    virtual void PerformTest();
};
extern Asura_MathsAbsTest Asura_MathsAbsInstance;

// vtable: 0x019AE154
class Asura_MathsSignTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsSignTest();
protected:
    virtual void PerformTest();
};
extern Asura_MathsSignTest Asura_MathsSignInstance;

// vtable: 0x019AE178
class Asura_MathsMinAndMaxTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsMinAndMaxTest();
protected:
    virtual void PerformTest();
};
extern Asura_MathsMinAndMaxTest Asura_MathsMinAndMaxInstance;

// vtable: 0x019AE1A0
class Asura_MathsPowerTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsPowerTest();
protected:
    virtual void PerformTest();
};
extern Asura_MathsPowerTest Asura_MathsPowerInstance;

// vtable: 0x019AE1C4
class Asura_MathsClampToRangeTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsClampToRangeTest();
protected:
    virtual void PerformTest();
};
extern Asura_MathsClampToRangeTest Asura_MathsClampToRangeInstance;

// vtable: 0x019AE1F0
class Asura_MathsSmoothStepTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsSmoothStepTest();
protected:
    virtual void PerformTest();
};
extern Asura_MathsSmoothStepTest Asura_MathsSmoothStepInstance;

// vtable: 0x019AE218
class Asura_MathsSortTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsSortTest();
protected:
    virtual void PerformTest();
};
extern Asura_MathsSortTest Asura_MathsSortInstance;

// vtable: 0x019AE23C
class Asura_MathsFtoDTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsFtoDTest();
protected:
    virtual void PerformTest();
};
extern Asura_MathsFtoDTest Asura_MathsFtoDInstance;

// vtable: 0x019AE260
class Asura_MathsFloorTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsFloorTest();
protected:
    virtual void PerformTest();
};
extern Asura_MathsFloorTest Asura_MathsFloorInstance;

// vtable: 0x019AE284
class Asura_MathsCeilTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsCeilTest();
protected:
    virtual void PerformTest();
};
extern Asura_MathsCeilTest Asura_MathsCeilInstance;

// vtable: 0x019AE2A8
class Asura_MathsRoundTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsRoundTest();
protected:
    virtual void PerformTest();
};
extern Asura_MathsRoundTest Asura_MathsRoundInstance;

// vtable: 0x019AE2CC
class Asura_MathsFloatModTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsFloatModTest();
protected:
    virtual void PerformTest();
};
extern Asura_MathsFloatModTest Asura_MathsFloatModInstance;

// vtable: 0x019AE2F4
class Asura_MathsLerpTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsLerpTest();
protected:
    virtual void PerformTest();
};
extern Asura_MathsLerpTest Asura_MathsLerpInstance;

// vtable: 0x019AE318
class Asura_MathsNaNTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsNaNTest();
protected:
    virtual void PerformTest();
};
extern Asura_MathsNaNTest Asura_MathsNaNInstance;

// vtable: 0x019AE338
class Asura_MathsIsPowerOf2Test : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsIsPowerOf2Test();
protected:
    virtual void PerformTest();
};
extern Asura_MathsIsPowerOf2Test Asura_MathsIsPowerOf2Instance;

// vtable: 0x019AE360
class Asura_MathsIntegerPowerTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsIntegerPowerTest();
protected:
    virtual void PerformTest();
};
extern Asura_MathsIntegerPowerTest Asura_MathsIntegerPowerInstance;

// vtable: 0x019AE38C
class Asura_MathsFloorLog2Test : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsFloorLog2Test();
protected:
    virtual void PerformTest();
};
extern Asura_MathsFloorLog2Test Asura_MathsFloorLog2Instance;

// vtable: 0x019AE3B4
class Asura_MathsCeilLog2Test : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsCeilLog2Test();
protected:
    virtual void PerformTest();
};
extern Asura_MathsCeilLog2Test Asura_MathsCeilLog2Instance;

// vtable: 0x019AE3DC
class Asura_MathsFloorPow2Test : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsFloorPow2Test();
protected:
    virtual void PerformTest();
};
extern Asura_MathsFloorPow2Test Asura_MathsFloorPow2Instance;

// vtable: 0x019AE404
class Asura_MathsCeilPow2Test : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsCeilPow2Test();
protected:
    virtual void PerformTest();
};
extern Asura_MathsCeilPow2Test Asura_MathsCeilPow2Instance;

// vtable: 0x019AE42C
class Asura_RandomFloatsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_RandomFloatsTest();
protected:
    virtual void PerformTest();
};
extern Asura_RandomFloatsTest Asura_RandomFloatsInstance;

// vtable: 0x019AE454
class AngleToRangeRadiansToZeroCentredRangeTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    AngleToRangeRadiansToZeroCentredRangeTest();
protected:
    virtual void PerformTest();
};
extern AngleToRangeRadiansToZeroCentredRangeTest AngleToRangeRadiansToZeroCentredRangeInstance;

// vtable: 0x019AE490
class AngleToRangeRadiansToZeroMinimumRangeTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    AngleToRangeRadiansToZeroMinimumRangeTest();
protected:
    virtual void PerformTest();
};
extern AngleToRangeRadiansToZeroMinimumRangeTest AngleToRangeRadiansToZeroMinimumRangeInstance;

// vtable: 0x019AE4CC
class Asura_Vector_2RandomVec2Test : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_2RandomVec2Test();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_2RandomVec2Test Asura_Vector_2RandomVec2Instance;

// vtable: 0x019AE4F8
class Asura_Vector_2ConstructorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_2ConstructorsTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_2ConstructorsTest Asura_Vector_2ConstructorsInstance;

// vtable: 0x019AE528
class Asura_Vector_2BinaryOperatorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_2BinaryOperatorsTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_2BinaryOperatorsTest Asura_Vector_2BinaryOperatorsInstance;

// vtable: 0x019AE55C
class Asura_Vector_2DotProductTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_2DotProductTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_2DotProductTest Asura_Vector_2DotProductInstance;

// vtable: 0x019AE588
class Asura_Vector_2MagnitudeTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_2MagnitudeTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_2MagnitudeTest Asura_Vector_2MagnitudeInstance;

// vtable: 0x019AE5B4
class Asura_Vector_2ZeroTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_2ZeroTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_2ZeroTest Asura_Vector_2ZeroInstance;

// vtable: 0x019AE5DC
class Asura_Vector_3ConstructorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3ConstructorsTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3ConstructorsTest Asura_Vector_3ConstructorsInstance;

// vtable: 0x019AE60C
class Asura_Vector_3AssignmentTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3AssignmentTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3AssignmentTest Asura_Vector_3AssignmentInstance;

// vtable: 0x019AE638
class Asura_Vector_3PlusEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3PlusEqualsTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3PlusEqualsTest Asura_Vector_3PlusEqualsInstance;

// vtable: 0x019AE664
class Asura_Vector_3MinusEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3MinusEqualsTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3MinusEqualsTest Asura_Vector_3MinusEqualsInstance;

// vtable: 0x019AE694
class Asura_Vector_3TimesEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3TimesEqualsTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3TimesEqualsTest Asura_Vector_3TimesEqualsInstance;

// vtable: 0x019AE6C4
class Asura_Vector_3DivideEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3DivideEqualsTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3DivideEqualsTest Asura_Vector_3DivideEqualsInstance;

// vtable: 0x019AE6F4
class Asura_Vector_3UnaryMinusTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3UnaryMinusTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3UnaryMinusTest Asura_Vector_3UnaryMinusInstance;

// vtable: 0x019AE720
class Asura_Vector_3AdditionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3AdditionTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3AdditionTest Asura_Vector_3AdditionInstance;

// vtable: 0x019AE74C
class Asura_Vector_3SubtractionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3SubtractionTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3SubtractionTest Asura_Vector_3SubtractionInstance;

// vtable: 0x019AE77C
class Asura_Vector_3ScalarMultiplicationTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3ScalarMultiplicationTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3ScalarMultiplicationTest Asura_Vector_3ScalarMultiplicationInstance;

// vtable: 0x019AE7B4
class Asura_Vector_3ScalarDivisionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3ScalarDivisionTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3ScalarDivisionTest Asura_Vector_3ScalarDivisionInstance;

// vtable: 0x019AE7E8
class Asura_Vector_3DotProductTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3DotProductTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3DotProductTest Asura_Vector_3DotProductInstance;

// vtable: 0x019AE814
class Asura_Vector_3CrossProductTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3CrossProductTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3CrossProductTest Asura_Vector_3CrossProductInstance;

// vtable: 0x019AE844
class Asura_Vector_3EqualityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3EqualityTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3EqualityTest Asura_Vector_3EqualityInstance;

// vtable: 0x019AE870
class Asura_Vector_3ApproximateEqualityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3ApproximateEqualityTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3ApproximateEqualityTest Asura_Vector_3ApproximateEqualityInstance;

// vtable: 0x019AE8A8
class Asura_Vector_3InequalityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3InequalityTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3InequalityTest Asura_Vector_3InequalityInstance;

// vtable: 0x019AE8D4
class Asura_Vector_3VectorMultiplyTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3VectorMultiplyTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3VectorMultiplyTest Asura_Vector_3VectorMultiplyInstance;

// vtable: 0x019AE908
class Asura_Vector_3NormaliseTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3NormaliseTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3NormaliseTest Asura_Vector_3NormaliseInstance;

// vtable: 0x019AE934
class Asura_Vector_3MagnitudeTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3MagnitudeTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3MagnitudeTest Asura_Vector_3MagnitudeInstance;

// vtable: 0x019AE960
class Asura_Vector_3MagnitudeSquaredTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3MagnitudeSquaredTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3MagnitudeSquaredTest Asura_Vector_3MagnitudeSquaredInstance;

// vtable: 0x019AE994
class Asura_Vector_3LerpTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3LerpTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3LerpTest Asura_Vector_3LerpInstance;

// vtable: 0x019AE9BC
class Asura_Vector_3ZeroTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3ZeroTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3ZeroTest Asura_Vector_3ZeroInstance;

// vtable: 0x019AE9E4
class Asura_Vector_3GetXYZTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3GetXYZTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3GetXYZTest Asura_Vector_3GetXYZInstance;

// vtable: 0x019AEA0C
class Asura_Vector_3SetXYZTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3SetXYZTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3SetXYZTest Asura_Vector_3SetXYZInstance;

// vtable: 0x019AEA34
class Asura_Vector_3GetElementTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3GetElementTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3GetElementTest Asura_Vector_3GetElementInstance;

// vtable: 0x019AEA60
class Asura_Vector_3SetElementTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3SetElementTest();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3SetElementTest Asura_Vector_3SetElementInstance;

// vtable: 0x019AEA8C
class Asura_Vector_3RandomVec3Test : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Vector_3RandomVec3Test();
protected:
    virtual void PerformTest();
};
extern Asura_Vector_3RandomVec3Test Asura_Vector_3RandomVec3Instance;

// vtable: 0x019AEAB8
class Asura_Matrix_3x3ConstructorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Matrix_3x3ConstructorsTest();
protected:
    virtual void PerformTest();
};
extern Asura_Matrix_3x3ConstructorsTest Asura_Matrix_3x3ConstructorsInstance;

// vtable: 0x019AEAEC
class Asura_Matrix_3x3AssignmentTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Matrix_3x3AssignmentTest();
protected:
    virtual void PerformTest();
};
extern Asura_Matrix_3x3AssignmentTest Asura_Matrix_3x3AssignmentInstance;

// vtable: 0x019AEB1C
class Asura_Matrix_3x3ArrayOperatorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Matrix_3x3ArrayOperatorsTest();
protected:
    virtual void PerformTest();
};
extern Asura_Matrix_3x3ArrayOperatorsTest Asura_Matrix_3x3ArrayOperatorsInstance;

// vtable: 0x019AEB50
class Asura_Matrix_3x3TransposeTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Matrix_3x3TransposeTest();
protected:
    virtual void PerformTest();
};
extern Asura_Matrix_3x3TransposeTest Asura_Matrix_3x3TransposeInstance;

// vtable: 0x019AEB80
class Asura_Matrix_3x3ApplyMatrixToVectorTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Matrix_3x3ApplyMatrixToVectorTest();
protected:
    virtual void PerformTest();
};
extern Asura_Matrix_3x3ApplyMatrixToVectorTest Asura_Matrix_3x3ApplyMatrixToVectorInstance;

// vtable: 0x019AEBBC
class Asura_Matrix_3x3ApplyTransposeToVectorTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Matrix_3x3ApplyTransposeToVectorTest();
protected:
    virtual void PerformTest();
};
extern Asura_Matrix_3x3ApplyTransposeToVectorTest Asura_Matrix_3x3ApplyTransposeToVectorInstance;

// vtable: 0x019AEBFC
class Asura_Matrix_3x3IdentityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Matrix_3x3IdentityTest();
protected:
    virtual void PerformTest();
};
extern Asura_Matrix_3x3IdentityTest Asura_Matrix_3x3IdentityInstance;

// vtable: 0x019AEC28
class Asura_Matrix_3x3OriFromDirectionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Matrix_3x3OriFromDirectionTest();
protected:
    virtual void PerformTest();
};
extern Asura_Matrix_3x3OriFromDirectionTest Asura_Matrix_3x3OriFromDirectionInstance;

// vtable: 0x019AEC60
class Asura_Matrix_3x3OriFromNormalTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Matrix_3x3OriFromNormalTest();
protected:
    virtual void PerformTest();
};
extern Asura_Matrix_3x3OriFromNormalTest Asura_Matrix_3x3OriFromNormalInstance;

// vtable: 0x019AEC94
class Asura_Matrix_3x3MatrixMultiplyTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Matrix_3x3MatrixMultiplyTest();
protected:
    virtual void PerformTest();
};
extern Asura_Matrix_3x3MatrixMultiplyTest Asura_Matrix_3x3MatrixMultiplyInstance;

// vtable: 0x019AECC8
class Asura_Matrix_3x3ScalingTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Matrix_3x3ScalingTest();
protected:
    virtual void PerformTest();
};
extern Asura_Matrix_3x3ScalingTest Asura_Matrix_3x3ScalingInstance;

// vtable: 0x019AECF4
class Asura_Matrix_3x3ZeroTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Matrix_3x3ZeroTest();
protected:
    virtual void PerformTest();
};
extern Asura_Matrix_3x3ZeroTest Asura_Matrix_3x3ZeroInstance;

// vtable: 0x019AED1C
class Asura_Matrix_3x3EqualityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Matrix_3x3EqualityTest();
protected:
    virtual void PerformTest();
};
extern Asura_Matrix_3x3EqualityTest Asura_Matrix_3x3EqualityInstance;

// vtable: 0x019AED48
class Asura_Matrix_3x3InqualityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Matrix_3x3InqualityTest();
protected:
    virtual void PerformTest();
};
extern Asura_Matrix_3x3InqualityTest Asura_Matrix_3x3InqualityInstance;

// vtable: 0x019AED78
class Asura_Matrix_3x3ApproxEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Matrix_3x3ApproxEqualsTest();
protected:
    virtual void PerformTest();
};
extern Asura_Matrix_3x3ApproxEqualsTest Asura_Matrix_3x3ApproxEqualsInstance;

// vtable: 0x019AEDAC
class Asura_Euler_3ToAndFromMatrixTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Euler_3ToAndFromMatrixTest();
protected:
    virtual void PerformTest();
};
extern Asura_Euler_3ToAndFromMatrixTest Asura_Euler_3ToAndFromMatrixInstance;

// vtable: 0x019AEDE0
class Asura_Euler_3OrthogonalTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Euler_3OrthogonalTest();
protected:
    virtual void PerformTest();
};
extern Asura_Euler_3OrthogonalTest Asura_Euler_3OrthogonalInstance;

// vtable: 0x019AEE0C
class Asura_Euler_3RotateTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Euler_3RotateTest();
protected:
    virtual void PerformTest();
};
extern Asura_Euler_3RotateTest Asura_Euler_3RotateInstance;

// vtable: 0x019AEE34
class Asura_Euler_3MultiRotateTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Euler_3MultiRotateTest();
protected:
    virtual void PerformTest();
};
extern Asura_Euler_3MultiRotateTest Asura_Euler_3MultiRotateInstance;

// vtable: 0x019AEE60
class Asura_Euler_3BinaryOperatorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Euler_3BinaryOperatorsTest();
protected:
    virtual void PerformTest();
};
extern Asura_Euler_3BinaryOperatorsTest Asura_Euler_3BinaryOperatorsInstance;

// vtable: 0x019AEE94
class Asura_Euler_3ArrayOperatorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_Euler_3ArrayOperatorsTest();
protected:
    virtual void PerformTest();
};
extern Asura_Euler_3ArrayOperatorsTest Asura_Euler_3ArrayOperatorsInstance;

// vtable: 0x019AEEC4
class Asura_QuatConstructorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatConstructorsTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatConstructorsTest Asura_QuatConstructorsInstance;

// vtable: 0x019AEEF0
class Asura_QuatIdentityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatIdentityTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatIdentityTest Asura_QuatIdentityInstance;

// vtable: 0x019AEF18
class Asura_QuatInvertTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatInvertTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatInvertTest Asura_QuatInvertInstance;

// vtable: 0x019AEF3C
class Asura_QuatScalingTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatScalingTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatScalingTest Asura_QuatScalingInstance;

// vtable: 0x019AEF60
class Asura_QuatRotateVectorTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatRotateVectorTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatRotateVectorTest Asura_QuatRotateVectorInstance;

// vtable: 0x019AEF8C
class Asura_QuatMultiplyTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatMultiplyTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatMultiplyTest Asura_QuatMultiplyInstance;

// vtable: 0x019AEFB4
class Asura_QuatNegateTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatNegateTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatNegateTest Asura_QuatNegateInstance;

// vtable: 0x019AEFD8
class Asura_QuatAddTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatAddTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatAddTest Asura_QuatAddInstance;

// vtable: 0x019AEFF8
class Asura_QuatApproxEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatApproxEqualsTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatApproxEqualsTest Asura_QuatApproxEqualsInstance;

// vtable: 0x019AF024
class Asura_QuatEqualityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatEqualityTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatEqualityTest Asura_QuatEqualityInstance;

// vtable: 0x019AF04C
class Asura_QuatInequalityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatInequalityTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatInequalityTest Asura_QuatInequalityInstance;

// vtable: 0x019AF074
class Asura_QuatMagnitudeTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatMagnitudeTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatMagnitudeTest Asura_QuatMagnitudeInstance;

// vtable: 0x019AF09C
class Asura_QuatToAndFromMatrixTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatToAndFromMatrixTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatToAndFromMatrixTest Asura_QuatToAndFromMatrixInstance;

// vtable: 0x019AF0CC
class Asura_QuatToAndFromEulerTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatToAndFromEulerTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatToAndFromEulerTest Asura_QuatToAndFromEulerInstance;

// vtable: 0x019AF0F8
class Asura_QuatFromRotationTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatFromRotationTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatFromRotationTest Asura_QuatFromRotationInstance;

// vtable: 0x019AF124
class Asura_QuatToRotationTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatToRotationTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatToRotationTest Asura_QuatToRotationInstance;

// vtable: 0x019AF14C
class Asura_QuatRotationFromAToBTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatRotationFromAToBTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatRotationFromAToBTest Asura_QuatRotationFromAToBInstance;

// vtable: 0x019AF17C
class Asura_QuatNormaliseTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatNormaliseTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatNormaliseTest Asura_QuatNormaliseInstance;

// vtable: 0x019AF1A4
class Asura_QuatDotTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatDotTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatDotTest Asura_QuatDotInstance;

// vtable: 0x019AF1C4
class Asura_QuatSlerpTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatSlerpTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatSlerpTest Asura_QuatSlerpInstance;

// vtable: 0x019AF1E8
class Asura_QuatNLerpTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatNLerpTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatNLerpTest Asura_QuatNLerpInstance;

// vtable: 0x019AF20C
class Asura_QuatPakTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatPakTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatPakTest Asura_QuatPakInstance;

// vtable: 0x019AF22C
class Asura_QuatFastPakTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_QuatFastPakTest();
protected:
    virtual void PerformTest();
};
extern Asura_QuatFastPakTest Asura_QuatFastPakInstance;

// vtable: 0x019AF250
class Asura_ComplexConstructorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_ComplexConstructorsTest();
protected:
    virtual void PerformTest();
};
extern Asura_ComplexConstructorsTest Asura_ComplexConstructorsInstance;

// vtable: 0x019AF280
class Asura_ComplexAddTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_ComplexAddTest();
protected:
    virtual void PerformTest();
};
extern Asura_ComplexAddTest Asura_ComplexAddInstance;

// vtable: 0x019AF2A4
class Asura_ComplexAddEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_ComplexAddEqualsTest();
protected:
    virtual void PerformTest();
};
extern Asura_ComplexAddEqualsTest Asura_ComplexAddEqualsInstance;

// vtable: 0x019AF2D0
class Asura_ComplexSubtractTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_ComplexSubtractTest();
protected:
    virtual void PerformTest();
};
extern Asura_ComplexSubtractTest Asura_ComplexSubtractInstance;

// vtable: 0x019AF2F8
class Asura_ComplexSubtractEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_ComplexSubtractEqualsTest();
protected:
    virtual void PerformTest();
};
extern Asura_ComplexSubtractEqualsTest Asura_ComplexSubtractEqualsInstance;

// vtable: 0x019AF328
class Asura_ComplexMultiplyTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_ComplexMultiplyTest();
protected:
    virtual void PerformTest();
};
extern Asura_ComplexMultiplyTest Asura_ComplexMultiplyInstance;

// vtable: 0x019AF350
class Asura_ComplexMultiplyEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_ComplexMultiplyEqualsTest();
protected:
    virtual void PerformTest();
};
extern Asura_ComplexMultiplyEqualsTest Asura_ComplexMultiplyEqualsInstance;

// vtable: 0x019AF380
class Asura_ComplexConjugateTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_ComplexConjugateTest();
protected:
    virtual void PerformTest();
};
extern Asura_ComplexConjugateTest Asura_ComplexConjugateInstance;

// vtable: 0x019AF3AC
class Bounding_BoxAssignmentTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Bounding_BoxAssignmentTest();
protected:
    virtual void PerformTest();
};
extern Bounding_BoxAssignmentTest Bounding_BoxAssignmentInstance;

// vtable: 0x019AF3D8
class Bounding_BoxOperatorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Bounding_BoxOperatorsTest();
protected:
    virtual void PerformTest();
};
extern Bounding_BoxOperatorsTest Bounding_BoxOperatorsInstance;

// vtable: 0x019AF400
class Bounding_BoxZeroTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Bounding_BoxZeroTest();
protected:
    virtual void PerformTest();
};
extern Bounding_BoxZeroTest Bounding_BoxZeroInstance;

// vtable: 0x019AF424
class Bounding_BoxGrowTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Bounding_BoxGrowTest();
protected:
    virtual void PerformTest();
};
extern Bounding_BoxGrowTest Bounding_BoxGrowInstance;

// vtable: 0x019AF448
class Bounding_BoxDisplaceTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Bounding_BoxDisplaceTest();
protected:
    virtual void PerformTest();
};
extern Bounding_BoxDisplaceTest Bounding_BoxDisplaceInstance;

// vtable: 0x019AF470
class Bounding_BoxVolumeTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Bounding_BoxVolumeTest();
protected:
    virtual void PerformTest();
};
extern Bounding_BoxVolumeTest Bounding_BoxVolumeInstance;

// vtable: 0x019AF498
class Bounding_BoxSurfaceTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Bounding_BoxSurfaceTest();
protected:
    virtual void PerformTest();
};
extern Bounding_BoxSurfaceTest Bounding_BoxSurfaceInstance;

// vtable: 0x019AF4C0
class Bounding_BoxCentreTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Bounding_BoxCentreTest();
protected:
    virtual void PerformTest();
};
extern Bounding_BoxCentreTest Bounding_BoxCentreInstance;

// vtable: 0x019AF4E8
class Bounding_BoxExtentTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Bounding_BoxExtentTest();
protected:
    virtual void PerformTest();
};
extern Bounding_BoxExtentTest Bounding_BoxExtentInstance;

// vtable: 0x019AF510
class Bounding_BoxRadiusTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Bounding_BoxRadiusTest();
protected:
    virtual void PerformTest();
};
extern Bounding_BoxRadiusTest Bounding_BoxRadiusInstance;

// vtable: 0x019AF538
class Bounding_BoxIntersectSphereTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Bounding_BoxIntersectSphereTest();
protected:
    virtual void PerformTest();
};
extern Bounding_BoxIntersectSphereTest Bounding_BoxIntersectSphereInstance;

// vtable: 0x019AF568
class Bounding_BoxIntersectBoxTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Bounding_BoxIntersectBoxTest();
protected:
    virtual void PerformTest();
};
extern Bounding_BoxIntersectBoxTest Bounding_BoxIntersectBoxInstance;

// vtable: 0x019AF594
class Bounding_BoxIntersectDisplacedBoxTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Bounding_BoxIntersectDisplacedBoxTest();
protected:
    virtual void PerformTest();
};
extern Bounding_BoxIntersectDisplacedBoxTest Bounding_BoxIntersectDisplacedBoxInstance;

// vtable: 0x019AF5CC
class Bounding_BoxIntersectionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Bounding_BoxIntersectionTest();
protected:
    virtual void PerformTest();
};
extern Bounding_BoxIntersectionTest Bounding_BoxIntersectionInstance;

// vtable: 0x019AF5F8
class Bounding_BoxContainsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Bounding_BoxContainsTest();
protected:
    virtual void PerformTest();
};
extern Bounding_BoxContainsTest Bounding_BoxContainsInstance;

// vtable: 0x019AF620
class Bounding_BoxMinDistanceTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Bounding_BoxMinDistanceTest();
protected:
    virtual void PerformTest();
};
extern Bounding_BoxMinDistanceTest Bounding_BoxMinDistanceInstance;

// vtable: 0x019AF64C
class Bounding_BoxFromOBBTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Bounding_BoxFromOBBTest();
protected:
    virtual void PerformTest();
};
extern Bounding_BoxFromOBBTest Bounding_BoxFromOBBInstance;

// vtable: 0x019AF674
class Bounding_RectangleShrinkTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Bounding_RectangleShrinkTest();
protected:
    virtual void PerformTest();
};
extern Bounding_RectangleShrinkTest Bounding_RectangleShrinkInstance;

// vtable: 0x019AF6A0
class Bounding_RectangleGrowTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Bounding_RectangleGrowTest();
protected:
    virtual void PerformTest();
};
extern Bounding_RectangleGrowTest Bounding_RectangleGrowInstance;

// vtable: 0x019AF6CC
class Bounding_RectangleOperatorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Bounding_RectangleOperatorsTest();
protected:
    virtual void PerformTest();
};
extern Bounding_RectangleOperatorsTest Bounding_RectangleOperatorsInstance;

// vtable: 0x019AF6FC
class Hermite_SplineGetTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Hermite_SplineGetTest();
protected:
    virtual void PerformTest();
};
extern Hermite_SplineGetTest Hermite_SplineGetInstance;

// vtable: 0x019AF720
class SphericalHarmonics_3ZeroTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SphericalHarmonics_3ZeroTest();
protected:
    virtual void PerformTest();
};
extern SphericalHarmonics_3ZeroTest SphericalHarmonics_3ZeroInstance;

// vtable: 0x019AF74C
class SphericalHarmonics_3EqualityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SphericalHarmonics_3EqualityTest();
protected:
    virtual void PerformTest();
};
extern SphericalHarmonics_3EqualityTest SphericalHarmonics_3EqualityInstance;

// vtable: 0x019AF780
class SphericalHarmonics_3AddSampleForDirectionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SphericalHarmonics_3AddSampleForDirectionTest();
protected:
    virtual void PerformTest();
};
extern SphericalHarmonics_3AddSampleForDirectionTest SphericalHarmonics_3AddSampleForDirectionInstance;

// vtable: 0x019AF7C0
class SphericalHarmonics_3ZerothOrderTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SphericalHarmonics_3ZerothOrderTest();
protected:
    virtual void PerformTest();
};
extern SphericalHarmonics_3ZerothOrderTest SphericalHarmonics_3ZerothOrderInstance;

// vtable: 0x019AF7F4
class SphericalHarmonics_3EvaluateInDirectionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SphericalHarmonics_3EvaluateInDirectionTest();
protected:
    virtual void PerformTest();
};
extern SphericalHarmonics_3EvaluateInDirectionTest SphericalHarmonics_3EvaluateInDirectionInstance;

// vtable: 0x019AF834
class SphericalHarmonics_3IntegrateTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SphericalHarmonics_3IntegrateTest();
protected:
    virtual void PerformTest();
};
extern SphericalHarmonics_3IntegrateTest SphericalHarmonics_3IntegrateInstance;

// vtable: 0x019AF868
class SphericalHarmonics_3ScaleTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SphericalHarmonics_3ScaleTest();
protected:
    virtual void PerformTest();
};
extern SphericalHarmonics_3ScaleTest SphericalHarmonics_3ScaleInstance;

// vtable: 0x019AF898
class SphericalHarmonics_3PlusEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SphericalHarmonics_3PlusEqualsTest();
protected:
    virtual void PerformTest();
};
extern SphericalHarmonics_3PlusEqualsTest SphericalHarmonics_3PlusEqualsInstance;

// vtable: 0x019AF8CC
class SphericalHarmonics_3TimesEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SphericalHarmonics_3TimesEqualsTest();
protected:
    virtual void PerformTest();
};
extern SphericalHarmonics_3TimesEqualsTest SphericalHarmonics_3TimesEqualsInstance;

// vtable: 0x019AF900
class SphericalHarmonics_2SetTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SphericalHarmonics_2SetTest();
protected:
    virtual void PerformTest();
};
extern SphericalHarmonics_2SetTest SphericalHarmonics_2SetInstance;

// vtable: 0x019AF92C
class SphericalHarmonics_2ScaledAddTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SphericalHarmonics_2ScaledAddTest();
protected:
    virtual void PerformTest();
};
extern SphericalHarmonics_2ScaledAddTest SphericalHarmonics_2ScaledAddInstance;

// vtable: 0x019AF960
class SphericalHarmonics_2ScaleTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SphericalHarmonics_2ScaleTest();
protected:
    virtual void PerformTest();
};
extern SphericalHarmonics_2ScaleTest SphericalHarmonics_2ScaleInstance;

// vtable: 0x019AF990
class SphericalHarmonics_2ZeroTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SphericalHarmonics_2ZeroTest();
protected:
    virtual void PerformTest();
};
extern SphericalHarmonics_2ZeroTest SphericalHarmonics_2ZeroInstance;

// vtable: 0x019AF9BC
class SphericalHarmonics_2PlusEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SphericalHarmonics_2PlusEqualsTest();
protected:
    virtual void PerformTest();
};
extern SphericalHarmonics_2PlusEqualsTest SphericalHarmonics_2PlusEqualsInstance;

// vtable: 0x019AF9F0
class SphericalHarmonics_2AddSampleForDirectionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SphericalHarmonics_2AddSampleForDirectionTest();
protected:
    virtual void PerformTest();
};
extern SphericalHarmonics_2AddSampleForDirectionTest SphericalHarmonics_2AddSampleForDirectionInstance;

// vtable: 0x019AFA30
class SphericalHarmonics_2RotateToModelSpaceTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SphericalHarmonics_2RotateToModelSpaceTest();
protected:
    virtual void PerformTest();
};
extern SphericalHarmonics_2RotateToModelSpaceTest SphericalHarmonics_2RotateToModelSpaceInstance;

// vtable: 0x019AFA70
class SphericalHarmonics_2GetBrighestDirectionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SphericalHarmonics_2GetBrighestDirectionTest();
protected:
    virtual void PerformTest();
};
extern SphericalHarmonics_2GetBrighestDirectionTest SphericalHarmonics_2GetBrighestDirectionInstance;

// vtable: 0x019AFAB0
class SphericalHarmonics_2ColouriseTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    SphericalHarmonics_2ColouriseTest();
protected:
    virtual void PerformTest();
};
extern SphericalHarmonics_2ColouriseTest SphericalHarmonics_2ColouriseInstance;

// vtable: 0x019AFAE4
class OBBConstructorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    OBBConstructorsTest();
protected:
    virtual void PerformTest();
};
extern OBBConstructorsTest OBBConstructorsInstance;

// vtable: 0x019AFB08
class OBBBasicAccessorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    OBBBasicAccessorsTest();
protected:
    virtual void PerformTest();
};
extern OBBBasicAccessorsTest OBBBasicAccessorsInstance;

// vtable: 0x019AFB2C
class OBBGetCentreAndHalfExtentAlongAxisTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    OBBGetCentreAndHalfExtentAlongAxisTest();
protected:
    virtual void PerformTest();
};
extern OBBGetCentreAndHalfExtentAlongAxisTest OBBGetCentreAndHalfExtentAlongAxisInstance;

// vtable: 0x019AFB64
class OBBGetExtentsAlongAxisTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    OBBGetExtentsAlongAxisTest();
protected:
    virtual void PerformTest();
};
extern OBBGetExtentsAlongAxisTest OBBGetExtentsAlongAxisInstance;

// vtable: 0x019AFB90
class OBBGetPrimaryAxisTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    OBBGetPrimaryAxisTest();
protected:
    virtual void PerformTest();
};
extern OBBGetPrimaryAxisTest OBBGetPrimaryAxisInstance;

// vtable: 0x019AFBB4
class OBBIntersectsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    OBBIntersectsTest();
protected:
    virtual void PerformTest();
};
extern OBBIntersectsTest OBBIntersectsInstance;

// vtable: 0x019AFBD4
class Asura_MathsHalfToFloatTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsHalfToFloatTest();
protected:
    virtual void PerformTest();
};
extern Asura_MathsHalfToFloatTest Asura_MathsHalfToFloatInstance;

// vtable: 0x019AFC00
class Asura_MathsWrappedEulerLerpTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsWrappedEulerLerpTest();
protected:
    virtual void PerformTest();
};
extern Asura_MathsWrappedEulerLerpTest Asura_MathsWrappedEulerLerpInstance;

// vtable: 0x019AFC30
class Asura_MathsCurvesTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_MathsCurvesTest();
protected:
    virtual void PerformTest();
};
extern Asura_MathsCurvesTest Asura_MathsCurvesInstance;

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

// The Vector4 tests: the PDB puts their constructors in Asura_UnitTest_Maths_Vector4.cpp, each on the line above its test.
// vtable: 0x019B5084
class Asura_AVector4LoadAndStoreTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4LoadAndStoreTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4LoadAndStoreTest Asura_AVector4LoadAndStoreInstance;

// vtable: 0x019B50B4
class Asura_AVector4PlusEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4PlusEqualsTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4PlusEqualsTest Asura_AVector4PlusEqualsInstance;

// vtable: 0x019B50E0
class Asura_AVector4MinusEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4MinusEqualsTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4MinusEqualsTest Asura_AVector4MinusEqualsInstance;

// vtable: 0x019B5110
class Asura_AVector4TimesEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4TimesEqualsTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4TimesEqualsTest Asura_AVector4TimesEqualsInstance;

// vtable: 0x019B5140
class Asura_AVector4DivideEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4DivideEqualsTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4DivideEqualsTest Asura_AVector4DivideEqualsInstance;

// vtable: 0x019B5170
class Asura_AVector4UnaryMinusTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4UnaryMinusTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4UnaryMinusTest Asura_AVector4UnaryMinusInstance;

// vtable: 0x019B519C
class Asura_AVector4AdditionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4AdditionTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4AdditionTest Asura_AVector4AdditionInstance;

// vtable: 0x019B51C8
class Asura_AVector4SubtractionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4SubtractionTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4SubtractionTest Asura_AVector4SubtractionInstance;

// vtable: 0x019B51F8
class Asura_AVector4ScalarMultiplicationTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4ScalarMultiplicationTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4ScalarMultiplicationTest Asura_AVector4ScalarMultiplicationInstance;

// vtable: 0x019B5230
class Asura_AVector4ScalarDivisionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4ScalarDivisionTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4ScalarDivisionTest Asura_AVector4ScalarDivisionInstance;

// vtable: 0x019B5264
class Asura_AVector4ScalarProductTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4ScalarProductTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4ScalarProductTest Asura_AVector4ScalarProductInstance;

// vtable: 0x019B5294
class Asura_AVector4CrossProductTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4CrossProductTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4CrossProductTest Asura_AVector4CrossProductInstance;

// vtable: 0x019B52C4
class Asura_AVector4ApproximateEqualityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4ApproximateEqualityTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4ApproximateEqualityTest Asura_AVector4ApproximateEqualityInstance;

// vtable: 0x019B52FC
class Asura_AVector4InequalityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4InequalityTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4InequalityTest Asura_AVector4InequalityInstance;

// vtable: 0x019B5328
class Asura_AVector4ComponentwiseProductTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4ComponentwiseProductTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4ComponentwiseProductTest Asura_AVector4ComponentwiseProductInstance;

// vtable: 0x019B5360
class Asura_AVector4NormaliseTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4NormaliseTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4NormaliseTest Asura_AVector4NormaliseInstance;

// vtable: 0x019B538C
class Asura_AVector4NormaliseReturningMagnitudeTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4NormaliseReturningMagnitudeTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4NormaliseReturningMagnitudeTest Asura_AVector4NormaliseReturningMagnitudeInstance;

// vtable: 0x019B53CC
class Asura_AVector4FloorTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4FloorTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4FloorTest Asura_AVector4FloorInstance;

// vtable: 0x019B53F4
class Asura_AVector4CeilingTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4CeilingTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4CeilingTest Asura_AVector4CeilingInstance;

// vtable: 0x019B541C
class Asura_AVector4MagnitudeTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4MagnitudeTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4MagnitudeTest Asura_AVector4MagnitudeInstance;

// vtable: 0x019B5448
class Asura_AVector4MagnitudeSquaredTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4MagnitudeSquaredTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4MagnitudeSquaredTest Asura_AVector4MagnitudeSquaredInstance;

// vtable: 0x019B547C
class Asura_AVector4GetXYZWTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4GetXYZWTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4GetXYZWTest Asura_AVector4GetXYZWInstance;

// vtable: 0x019B54A4
class Asura_AVector4SetXYZWTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4SetXYZWTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4SetXYZWTest Asura_AVector4SetXYZWInstance;

// vtable: 0x019B54CC
class Asura_AVector4GetElementTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4GetElementTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4GetElementTest Asura_AVector4GetElementInstance;

// vtable: 0x019B54F8
class Asura_AVector4SetElementTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4SetElementTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4SetElementTest Asura_AVector4SetElementInstance;

// vtable: 0x019B5524
class Asura_AVector4SelectTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4SelectTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4SelectTest Asura_AVector4SelectInstance;

// vtable: 0x019B554C
class Asura_AVector4ZeroW0Test : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4ZeroW0Test();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4ZeroW0Test Asura_AVector4ZeroW0Instance;

// vtable: 0x019B5574
class Asura_AVector4ZeroW1Test : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4ZeroW1Test();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4ZeroW1Test Asura_AVector4ZeroW1Instance;

// vtable: 0x019B559C
class Asura_AVector4MinTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4MinTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4MinTest Asura_AVector4MinInstance;

// vtable: 0x019B55C0
class Asura_AVector4MaxTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4MaxTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4MaxTest Asura_AVector4MaxInstance;

// vtable: 0x019B55E4
class Asura_AVector4ConstructorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4ConstructorsTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4ConstructorsTest Asura_AVector4ConstructorsInstance;

// vtable: 0x019B5614
class Asura_AVector4AssignmentTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4AssignmentTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4AssignmentTest Asura_AVector4AssignmentInstance;

// vtable: 0x019B5640
class Asura_AVector4EqualityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AVector4EqualityTest();
protected:
    virtual void PerformTest();
};
extern Asura_AVector4EqualityTest Asura_AVector4EqualityInstance;

// vtable: 0x019B568C
class Asura_AMatrix4x4ConstructorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4ConstructorsTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4ConstructorsTest Asura_AMatrix4x4ConstructorsInstance;

// vtable: 0x019B56C0
class Asura_AMatrix4x4UnaryMinusTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4UnaryMinusTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4UnaryMinusTest Asura_AMatrix4x4UnaryMinusInstance;

// vtable: 0x019B56F0
class Asura_AMatrix4x4GetElementTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4GetElementTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4GetElementTest Asura_AMatrix4x4GetElementInstance;

// vtable: 0x019B5720
class Asura_AMatrix4x4SetElementTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4SetElementTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4SetElementTest Asura_AMatrix4x4SetElementInstance;

// vtable: 0x019B5750
class Asura_AMatrix4x4AssignmentTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4AssignmentTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4AssignmentTest Asura_AMatrix4x4AssignmentInstance;

// vtable: 0x019B5780
class Asura_AMatrix4x4GetColumnsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4GetColumnsTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4GetColumnsTest Asura_AMatrix4x4GetColumnsInstance;

// vtable: 0x019B57B0
class Asura_AMatrix4x4TransposeTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4TransposeTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4TransposeTest Asura_AMatrix4x4TransposeInstance;

// vtable: 0x019B57E0
class Asura_AMatrix4x4ApplyMatrixToVectorTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4ApplyMatrixToVectorTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4ApplyMatrixToVectorTest Asura_AMatrix4x4ApplyMatrixToVectorInstance;

// vtable: 0x019B581C
class Asura_AMatrix4x4ApplyMatrixToVectorArrayTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4ApplyMatrixToVectorArrayTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4ApplyMatrixToVectorArrayTest Asura_AMatrix4x4ApplyMatrixToVectorArrayInstance;

// vtable: 0x019B585C
class Asura_AMatrix4x4IdentityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4IdentityTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4IdentityTest Asura_AMatrix4x4IdentityInstance;

// vtable: 0x019B5888
class Asura_AMatrix4x4MatrixMultiplyTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4MatrixMultiplyTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4MatrixMultiplyTest Asura_AMatrix4x4MatrixMultiplyInstance;

// vtable: 0x019B58BC
class Asura_AMatrix4x4ApplyMatrixToMatrixArrayTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4ApplyMatrixToMatrixArrayTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4ApplyMatrixToMatrixArrayTest Asura_AMatrix4x4ApplyMatrixToMatrixArrayInstance;

// vtable: 0x019B58FC
class Asura_AMatrix4x4ScalingTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4ScalingTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4ScalingTest Asura_AMatrix4x4ScalingInstance;

// vtable: 0x019B5928
class Asura_AMatrix4x4ZeroTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4ZeroTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4ZeroTest Asura_AMatrix4x4ZeroInstance;

// vtable: 0x019B5950
class Asura_AMatrix4x4EqualityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4EqualityTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4EqualityTest Asura_AMatrix4x4EqualityInstance;

// vtable: 0x019B597C
class Asura_AMatrix4x4InqualityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4InqualityTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4InqualityTest Asura_AMatrix4x4InqualityInstance;

// vtable: 0x019B59AC
class Asura_AMatrix4x4DeterminantTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4DeterminantTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4DeterminantTest Asura_AMatrix4x4DeterminantInstance;

// vtable: 0x019B59DC
class Asura_AMatrix4x4InverseTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4InverseTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4InverseTest Asura_AMatrix4x4InverseInstance;

// vtable: 0x019B5A08
class Asura_AMatrix4x4InvertOrthogonalTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4InvertOrthogonalTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4InvertOrthogonalTest Asura_AMatrix4x4InvertOrthogonalInstance;

// vtable: 0x019B5A40
class Asura_AMatrix4x4IdentityTransformTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4IdentityTransformTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4IdentityTransformTest Asura_AMatrix4x4IdentityTransformInstance;

// vtable: 0x019B5A78
class Asura_AMatrix4x4TranslationTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4TranslationTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4TranslationTest Asura_AMatrix4x4TranslationInstance;

// vtable: 0x019B5AA8
class Asura_AMatrix4x4RotationTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4RotationTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4RotationTest Asura_AMatrix4x4RotationInstance;

// vtable: 0x019B5AD4
class Asura_AMatrix4x4MultiplySequenceTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4MultiplySequenceTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4MultiplySequenceTest Asura_AMatrix4x4MultiplySequenceInstance;

// vtable: 0x019B5B0C
class Asura_AMatrix4x4FromAndToMatrixTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4FromAndToMatrixTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4FromAndToMatrixTest Asura_AMatrix4x4FromAndToMatrixInstance;

// vtable: 0x019B5B40
class Asura_AMatrix4x4LoadAndStoreTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4LoadAndStoreTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4LoadAndStoreTest Asura_AMatrix4x4LoadAndStoreInstance;

// vtable: 0x019B5B74
class Asura_AMatrix4x4ProjectionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    Asura_AMatrix4x4ProjectionTest();
protected:
    virtual void PerformTest();
};
extern Asura_AMatrix4x4ProjectionTest Asura_AMatrix4x4ProjectionInstance;
