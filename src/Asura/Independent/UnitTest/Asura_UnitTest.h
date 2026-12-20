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
