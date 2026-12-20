#include "UnitTest/Asura_UnitTest.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_HalfFloat.h"

// data: 0x01E5BFF8
bool evilg_Asura_UnitTest_Maths_Vector4;
// data: 0x01E5BFFC
static Asura_AVector4 xVec1234(1.0f, 2.0f, 3.0f, 4.0f);
// data: 0x01E5C00C
static Asura_AVector4 xVec4567(4.0f, 5.0f, 6.0f, 7.0f);
// data: 0x01E5C01C
static Asura_AVector4 xVec78910(7.0f, 8.0f, 9.0f, 10.0f);
// data: 0x01E5C02C
static Asura_AVector4 xVec2468(2.0f, 4.0f, 6.0f, 8.0f);
// data: 0x01E5C03C
static Asura_AVector4 xVec1000(1.0f, 0.0f, 0.0f, 0.0f);
// data: 0x01E5C04C
static Asura_AVector4 xVec0100(0.0f, 1.0f, 0.0f, 0.0f);
// data: 0x01E5C05C
static Asura_AVector4 xVec0010(0.0f, 0.0f, 1.0f, 0.0f);
// data: 0x01E5C06C
static Asura_AVector4 xVec0001(0.0f, 0.0f, 0.0f, 1.0f);
// data: 0x01E5C07C
static Asura_AVector4 xVec2000(2.0f, 0.0f, 0.0f, 0.0f);
// data: 0x01E5C08C
static Asura_AVector4 xVec0200(0.0f, 2.0f, 0.0f, 0.0f);
// data: 0x01E5C09C
static Asura_AVector4 xVec0020(0.0f, 0.0f, 2.0f, 0.0f);
// data: 0x01E5C0AC
static Asura_AVector4 xVec0002(0.0f, 0.0f, 0.0f, 2.0f);
// data: 0x01E5C0BC
static Asura_AVector4 xVec1111(1.0f, 1.0f, 1.0f, 1.0f);
// data: 0x01E5C0CC
static Asura_AVector4 xVec2222(2.0f, 2.0f, 2.0f, 2.0f);
// data: 0x01E5C0DC
static Asura_AVector4 xVec3333(3.0f, 3.0f, 3.0f, 3.0f);
// data: 0x01E5C0EC
static Asura_AVector4 xVec4444(4.0f, 4.0f, 4.0f, 4.0f);
// data: 0x01E5C0FC
static Asura_AVector4 xVecMinus1111(-1.0f, -1.0f, -1.0f, -1.0f);
// data: 0x01E5C10C
static Asura_AVector4 xVecMinus1234(-1.0f, -2.0f, -3.0f, -4.0f);
// vtable: 0x19b5084
class Asura_AVector4LoadAndStoreTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138D400
    Asura_AVector4LoadAndStoreTest() : PARENT("Asura_AVector4: LoadAndStore") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C11C
Asura_AVector4LoadAndStoreTest Asura_AVector4LoadAndStoreInstance;
// match: 0x0136B240
// stop: incomplete: stub
void Asura_AVector4LoadAndStoreTest::PerformTest()
{
}

// vtable: 0x19b50b4
class Asura_AVector4PlusEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:






























    // match: 0x0138D550
    Asura_AVector4PlusEqualsTest() : PARENT("Asura_AVector4: PlusEquals") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C134
Asura_AVector4PlusEqualsTest Asura_AVector4PlusEqualsInstance;
// match: 0x0136C0A0
// stop: incomplete: stub
void Asura_AVector4PlusEqualsTest::PerformTest()
{
}
// vtable: 0x19b50e0
class Asura_AVector4MinusEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138D6A0
    Asura_AVector4MinusEqualsTest() : PARENT("Asura_AVector4: MinusEquals") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C14C
Asura_AVector4MinusEqualsTest Asura_AVector4MinusEqualsInstance;
// match: 0x0136C3B0
// stop: incomplete: stub
void Asura_AVector4MinusEqualsTest::PerformTest()
{
}
// vtable: 0x19b5110
class Asura_AVector4TimesEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138D7F0
    Asura_AVector4TimesEqualsTest() : PARENT("Asura_AVector4: TimesEquals") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C164
Asura_AVector4TimesEqualsTest Asura_AVector4TimesEqualsInstance;
// match: 0x0136C610
// stop: incomplete: stub
void Asura_AVector4TimesEqualsTest::PerformTest()
{
}
// vtable: 0x19b5140
class Asura_AVector4DivideEqualsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138D940
    Asura_AVector4DivideEqualsTest() : PARENT("Asura_AVector4: DivideEquals") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C17C
Asura_AVector4DivideEqualsTest Asura_AVector4DivideEqualsInstance;
// match: 0x0136C910
// stop: incomplete: stub
void Asura_AVector4DivideEqualsTest::PerformTest()
{
}
// vtable: 0x19b5170
class Asura_AVector4UnaryMinusTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138DA90
    Asura_AVector4UnaryMinusTest() : PARENT("Asura_AVector4: UnaryMinus") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C194
Asura_AVector4UnaryMinusTest Asura_AVector4UnaryMinusInstance;
// match: 0x0136CC30
// stop: incomplete: stub
void Asura_AVector4UnaryMinusTest::PerformTest()
{
}
// vtable: 0x19b519c
class Asura_AVector4AdditionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138DBE0
    Asura_AVector4AdditionTest() : PARENT("Asura_AVector4: Addition") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C1AC
Asura_AVector4AdditionTest Asura_AVector4AdditionInstance;
// match: 0x0136CD40
// stop: incomplete: stub
void Asura_AVector4AdditionTest::PerformTest()
{
}
// vtable: 0x19b51c8
class Asura_AVector4SubtractionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138DD30
    Asura_AVector4SubtractionTest() : PARENT("Asura_AVector4: Subtraction") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C1C4
Asura_AVector4SubtractionTest Asura_AVector4SubtractionInstance;
// match: 0x0136D150
// stop: incomplete: stub
void Asura_AVector4SubtractionTest::PerformTest()
{
}
// vtable: 0x19b51f8
class Asura_AVector4ScalarMultiplicationTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138DE80
    Asura_AVector4ScalarMultiplicationTest() : PARENT("Asura_AVector4: ScalarMultiplication") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C1DC
Asura_AVector4ScalarMultiplicationTest Asura_AVector4ScalarMultiplicationInstance;
// match: 0x0136D4B0
// stop: incomplete: stub
void Asura_AVector4ScalarMultiplicationTest::PerformTest()
{
}
// vtable: 0x19b5230
class Asura_AVector4ScalarDivisionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138DFD0
    Asura_AVector4ScalarDivisionTest() : PARENT("Asura_AVector4: ScalarDivision") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C1F4
Asura_AVector4ScalarDivisionTest Asura_AVector4ScalarDivisionInstance;
// match: 0x0136DAB0
// stop: incomplete: stub
void Asura_AVector4ScalarDivisionTest::PerformTest()
{
}
// vtable: 0x19b5264
class Asura_AVector4ScalarProductTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138E120
    Asura_AVector4ScalarProductTest() : PARENT("Asura_AVector4: ScalarProduct") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C20C
Asura_AVector4ScalarProductTest Asura_AVector4ScalarProductInstance;
// match: 0x0136DDF0
// stop: incomplete: stub
void Asura_AVector4ScalarProductTest::PerformTest()
{
}

// vtable: 0x19b5294
class Asura_AVector4CrossProductTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:





    // match: 0x0138E270
    Asura_AVector4CrossProductTest() : PARENT("Asura_AVector4: CrossProduct") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C224
Asura_AVector4CrossProductTest Asura_AVector4CrossProductInstance;
// match: 0x0136F850
// stop: incomplete: stub
void Asura_AVector4CrossProductTest::PerformTest()
{
}
// vtable: 0x19b52c4
class Asura_AVector4ApproximateEqualityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138E3C0
    Asura_AVector4ApproximateEqualityTest() : PARENT("Asura_AVector4: ApproximateEquality") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C23C
Asura_AVector4ApproximateEqualityTest Asura_AVector4ApproximateEqualityInstance;
// match: 0x0136FC10
// stop: incomplete: stub
void Asura_AVector4ApproximateEqualityTest::PerformTest()
{
}
// vtable: 0x19b52fc
class Asura_AVector4InequalityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138E510
    Asura_AVector4InequalityTest() : PARENT("Asura_AVector4: Inequality") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C254
Asura_AVector4InequalityTest Asura_AVector4InequalityInstance;
// match: 0x0136FEF0
// stop: incomplete: stub
void Asura_AVector4InequalityTest::PerformTest()
{
}
// vtable: 0x19b5328
class Asura_AVector4ComponentwiseProductTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138E660
    Asura_AVector4ComponentwiseProductTest() : PARENT("Asura_AVector4: ComponentwiseProduct") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C26C
Asura_AVector4ComponentwiseProductTest Asura_AVector4ComponentwiseProductInstance;
// match: 0x01370410
// stop: incomplete: stub
void Asura_AVector4ComponentwiseProductTest::PerformTest()
{
}
// vtable: 0x19b5360
class Asura_AVector4NormaliseTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138E7B0
    Asura_AVector4NormaliseTest() : PARENT("Asura_AVector4: Normalise") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C284
Asura_AVector4NormaliseTest Asura_AVector4NormaliseInstance;
// match: 0x01370C50
// stop: incomplete: stub
void Asura_AVector4NormaliseTest::PerformTest()
{
}

// vtable: 0x19b538c
class Asura_AVector4NormaliseReturningMagnitudeTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:












    // match: 0x0138E900
    Asura_AVector4NormaliseReturningMagnitudeTest() : PARENT("Asura_AVector4: NormaliseReturningMagnitude") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C29C
Asura_AVector4NormaliseReturningMagnitudeTest Asura_AVector4NormaliseReturningMagnitudeInstance;
// match: 0x01371920
// stop: incomplete: stub
void Asura_AVector4NormaliseReturningMagnitudeTest::PerformTest()
{
}

// vtable: 0x19b53cc
class Asura_AVector4FloorTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
























































































    // match: 0x0138EA50
    Asura_AVector4FloorTest() : PARENT("Asura_AVector4: Floor") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C2B4
Asura_AVector4FloorTest Asura_AVector4FloorInstance;
// match: 0x013745E0
// stop: incomplete: stub
void Asura_AVector4FloorTest::PerformTest()
{
}
// vtable: 0x19b53f4
class Asura_AVector4CeilingTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138EBA0
    Asura_AVector4CeilingTest() : PARENT("Asura_AVector4: Ceiling") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C2CC
Asura_AVector4CeilingTest Asura_AVector4CeilingInstance;
// match: 0x013747B0
// stop: incomplete: stub
void Asura_AVector4CeilingTest::PerformTest()
{
}
// vtable: 0x19b541c
class Asura_AVector4MagnitudeTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138ECF0
    Asura_AVector4MagnitudeTest() : PARENT("Asura_AVector4: Magnitude") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C2E4
Asura_AVector4MagnitudeTest Asura_AVector4MagnitudeInstance;
// match: 0x01374980
// stop: incomplete: stub
void Asura_AVector4MagnitudeTest::PerformTest()
{
}
// vtable: 0x19b5448
class Asura_AVector4MagnitudeSquaredTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138EE40
    Asura_AVector4MagnitudeSquaredTest() : PARENT("Asura_AVector4: MagnitudeSquared") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C2FC
Asura_AVector4MagnitudeSquaredTest Asura_AVector4MagnitudeSquaredInstance;
// match: 0x013751A0
// stop: incomplete: stub
void Asura_AVector4MagnitudeSquaredTest::PerformTest()
{
}
// vtable: 0x19b547c
class Asura_AVector4GetXYZWTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138EF90
    Asura_AVector4GetXYZWTest() : PARENT("Asura_AVector4: GetXYZW") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C314
Asura_AVector4GetXYZWTest Asura_AVector4GetXYZWInstance;
// match: 0x013759B0
// stop: incomplete: stub
void Asura_AVector4GetXYZWTest::PerformTest()
{
}
// vtable: 0x19b54a4
class Asura_AVector4SetXYZWTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138F0E0
    Asura_AVector4SetXYZWTest() : PARENT("Asura_AVector4: SetXYZW") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C32C
Asura_AVector4SetXYZWTest Asura_AVector4SetXYZWInstance;
// match: 0x013762C0
// stop: incomplete: stub
void Asura_AVector4SetXYZWTest::PerformTest()
{
}
// vtable: 0x19b54cc
class Asura_AVector4GetElementTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138F230
    Asura_AVector4GetElementTest() : PARENT("Asura_AVector4: GetElement") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C344
Asura_AVector4GetElementTest Asura_AVector4GetElementInstance;
// match: 0x01376790
// stop: incomplete: stub
void Asura_AVector4GetElementTest::PerformTest()
{
}
// vtable: 0x19b54f8
class Asura_AVector4SetElementTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138F380
    Asura_AVector4SetElementTest() : PARENT("Asura_AVector4: SetElement") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C35C
Asura_AVector4SetElementTest Asura_AVector4SetElementInstance;
// match: 0x013770B0
// stop: incomplete: stub
void Asura_AVector4SetElementTest::PerformTest()
{
}
// vtable: 0x19b5524
class Asura_AVector4SelectTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138F4D0
    Asura_AVector4SelectTest() : PARENT("Asura_AVector4: Select") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C374
Asura_AVector4SelectTest Asura_AVector4SelectInstance;
// match: 0x01377590
// stop: incomplete: stub
void Asura_AVector4SelectTest::PerformTest()
{
}

// vtable: 0x19b554c
class Asura_AVector4ZeroW0Test : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:


































































































    // match: 0x0138F620
    Asura_AVector4ZeroW0Test() : PARENT("Asura_AVector4: ZeroW0") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C38C
Asura_AVector4ZeroW0Test Asura_AVector4ZeroW0Instance;
// match: 0x01379F10
// stop: incomplete: stub
void Asura_AVector4ZeroW0Test::PerformTest()
{
}

// vtable: 0x19b5574
class Asura_AVector4ZeroW1Test : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:


    // match: 0x0138F770
    Asura_AVector4ZeroW1Test() : PARENT("Asura_AVector4: ZeroW1") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C3A4
Asura_AVector4ZeroW1Test Asura_AVector4ZeroW1Instance;
// match: 0x0137AC30
// stop: incomplete: stub
void Asura_AVector4ZeroW1Test::PerformTest()
{
}

// vtable: 0x19b559c
class Asura_AVector4MinTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:


    // match: 0x0138F8C0
    Asura_AVector4MinTest() : PARENT("Asura_AVector4: Min") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C3BC
Asura_AVector4MinTest Asura_AVector4MinInstance;
// match: 0x0137B5E0
// stop: incomplete: stub
void Asura_AVector4MinTest::PerformTest()
{
}
// vtable: 0x19b55c0
class Asura_AVector4MaxTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138FA10
    Asura_AVector4MaxTest() : PARENT("Asura_AVector4: Max") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C3D4
Asura_AVector4MaxTest Asura_AVector4MaxInstance;
// match: 0x0137BD70
// stop: incomplete: stub
void Asura_AVector4MaxTest::PerformTest()
{
}
// vtable: 0x19b55e4
class Asura_AVector4ConstructorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138FB60
    Asura_AVector4ConstructorsTest() : PARENT("Asura_AVector4: Constructors") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C3EC
Asura_AVector4ConstructorsTest Asura_AVector4ConstructorsInstance;
// match: 0x0137C490
// stop: incomplete: stub
void Asura_AVector4ConstructorsTest::PerformTest()
{
}
// vtable: 0x19b5614
class Asura_AVector4AssignmentTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138FCB0
    Asura_AVector4AssignmentTest() : PARENT("Asura_AVector4: Assignment") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C404
Asura_AVector4AssignmentTest Asura_AVector4AssignmentInstance;
// match: 0x0137CAE0
// stop: incomplete: stub
void Asura_AVector4AssignmentTest::PerformTest()
{
}
// vtable: 0x19b5640
class Asura_AVector4EqualityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138FE00
    Asura_AVector4EqualityTest() : PARENT("Asura_AVector4: Equality") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C41C
Asura_AVector4EqualityTest Asura_AVector4EqualityInstance;
// match: 0x0137CCB0
// stop: incomplete: stub
void Asura_AVector4EqualityTest::PerformTest()
{
}
// vtable: 0x19b568c
class Asura_AMatrix4x4ConstructorsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x0138FF50
    Asura_AMatrix4x4ConstructorsTest() : PARENT("Asura_AMatrix4x4: Constructors") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C578
Asura_AMatrix4x4ConstructorsTest Asura_AMatrix4x4ConstructorsInstance;
// match: 0x0137D1D0
// stop: incomplete: stub
void Asura_AMatrix4x4ConstructorsTest::PerformTest()
{
}

// vtable: 0x19b56c0
class Asura_AMatrix4x4UnaryMinusTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:



















































































    // match: 0x013900A0
    Asura_AMatrix4x4UnaryMinusTest() : PARENT("Asura_AMatrix4x4: UnaryMinus") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C590
Asura_AMatrix4x4UnaryMinusTest Asura_AMatrix4x4UnaryMinusInstance;
// match: 0x0137FAA0
// stop: incomplete: stub
void Asura_AMatrix4x4UnaryMinusTest::PerformTest()
{
}
// vtable: 0x19b56f0
class Asura_AMatrix4x4GetElementTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x013901F0
    Asura_AMatrix4x4GetElementTest() : PARENT("Asura_AMatrix4x4: GetElement") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C5A8
Asura_AMatrix4x4GetElementTest Asura_AMatrix4x4GetElementInstance;
// match: 0x0137FCC0
// stop: incomplete: stub
void Asura_AMatrix4x4GetElementTest::PerformTest()
{
}
// vtable: 0x19b5720
class Asura_AMatrix4x4SetElementTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x01390340
    Asura_AMatrix4x4SetElementTest() : PARENT("Asura_AMatrix4x4: SetElement") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C5C0
Asura_AMatrix4x4SetElementTest Asura_AMatrix4x4SetElementInstance;
// match: 0x01380040
// stop: incomplete: stub
void Asura_AMatrix4x4SetElementTest::PerformTest()
{
}
// vtable: 0x19b5750
class Asura_AMatrix4x4AssignmentTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x01390490
    Asura_AMatrix4x4AssignmentTest() : PARENT("Asura_AMatrix4x4: Assignment") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C5D8
Asura_AMatrix4x4AssignmentTest Asura_AMatrix4x4AssignmentInstance;
// match: 0x01380660
// stop: incomplete: stub
void Asura_AMatrix4x4AssignmentTest::PerformTest()
{
}
// vtable: 0x19b5780
class Asura_AMatrix4x4GetColumnsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x013905E0
    Asura_AMatrix4x4GetColumnsTest() : PARENT("Asura_AMatrix4x4: GetColumns") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C5F0
Asura_AMatrix4x4GetColumnsTest Asura_AMatrix4x4GetColumnsInstance;
// match: 0x013808A0
// stop: incomplete: stub
void Asura_AMatrix4x4GetColumnsTest::PerformTest()
{
}
// vtable: 0x19b57b0
class Asura_AMatrix4x4TransposeTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x01390730
    Asura_AMatrix4x4TransposeTest() : PARENT("Asura_AMatrix4x4: Transpose") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C608
Asura_AMatrix4x4TransposeTest Asura_AMatrix4x4TransposeInstance;
// match: 0x01381250
// stop: incomplete: stub
void Asura_AMatrix4x4TransposeTest::PerformTest()
{
}
// vtable: 0x19b57e0
class Asura_AMatrix4x4ApplyMatrixToVectorTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x01390880
    Asura_AMatrix4x4ApplyMatrixToVectorTest() : PARENT("Asura_AMatrix4x4: ApplyMatrixToVector") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C620
Asura_AMatrix4x4ApplyMatrixToVectorTest Asura_AMatrix4x4ApplyMatrixToVectorInstance;
// match: 0x013817F0
// stop: incomplete: stub
void Asura_AMatrix4x4ApplyMatrixToVectorTest::PerformTest()
{
}
// vtable: 0x19b581c
class Asura_AMatrix4x4ApplyMatrixToVectorArrayTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x013909D0
    Asura_AMatrix4x4ApplyMatrixToVectorArrayTest() : PARENT("Asura_AMatrix4x4: ApplyMatrixToVectorArray") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C638
Asura_AMatrix4x4ApplyMatrixToVectorArrayTest Asura_AMatrix4x4ApplyMatrixToVectorArrayInstance;
// match: 0x01381A70
// stop: incomplete: stub
void Asura_AMatrix4x4ApplyMatrixToVectorArrayTest::PerformTest()
{
}
// vtable: 0x19b585c
class Asura_AMatrix4x4IdentityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x01390B20
    Asura_AMatrix4x4IdentityTest() : PARENT("Asura_AMatrix4x4: Identity") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C650
Asura_AMatrix4x4IdentityTest Asura_AMatrix4x4IdentityInstance;
// match: 0x01381FB0
// stop: incomplete: stub
void Asura_AMatrix4x4IdentityTest::PerformTest()
{
}
// vtable: 0x19b5888
class Asura_AMatrix4x4MatrixMultiplyTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x01390C70
    Asura_AMatrix4x4MatrixMultiplyTest() : PARENT("Asura_AMatrix4x4: MatrixMultiply") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C668
Asura_AMatrix4x4MatrixMultiplyTest Asura_AMatrix4x4MatrixMultiplyInstance;
// match: 0x01382250
// stop: incomplete: stub
void Asura_AMatrix4x4MatrixMultiplyTest::PerformTest()
{
}
// vtable: 0x19b58bc
class Asura_AMatrix4x4ApplyMatrixToMatrixArrayTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x01390DC0
    Asura_AMatrix4x4ApplyMatrixToMatrixArrayTest() : PARENT("Asura_AMatrix4x4: ApplyMatrixToMatrixArray") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C680
Asura_AMatrix4x4ApplyMatrixToMatrixArrayTest Asura_AMatrix4x4ApplyMatrixToMatrixArrayInstance;
// match: 0x01382BA0
// stop: incomplete: stub
void Asura_AMatrix4x4ApplyMatrixToMatrixArrayTest::PerformTest()
{
}
// vtable: 0x19b58fc
class Asura_AMatrix4x4ScalingTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x01390F10
    Asura_AMatrix4x4ScalingTest() : PARENT("Asura_AMatrix4x4: Scaling") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C698
Asura_AMatrix4x4ScalingTest Asura_AMatrix4x4ScalingInstance;
// match: 0x01383690
// stop: incomplete: stub
void Asura_AMatrix4x4ScalingTest::PerformTest()
{
}

// vtable: 0x19b5928
class Asura_AMatrix4x4ZeroTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:








    // match: 0x01391060
    Asura_AMatrix4x4ZeroTest() : PARENT("Asura_AMatrix4x4: Zero") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C6B0
Asura_AMatrix4x4ZeroTest Asura_AMatrix4x4ZeroInstance;
// match: 0x01384360
// stop: incomplete: stub
void Asura_AMatrix4x4ZeroTest::PerformTest()
{
}
// vtable: 0x19b5950
class Asura_AMatrix4x4EqualityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x013911B0
    Asura_AMatrix4x4EqualityTest() : PARENT("Asura_AMatrix4x4: Equality") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C6C8
Asura_AMatrix4x4EqualityTest Asura_AMatrix4x4EqualityInstance;
// match: 0x01384680
// stop: incomplete: stub
void Asura_AMatrix4x4EqualityTest::PerformTest()
{
}

// vtable: 0x19b597c
class Asura_AMatrix4x4InqualityTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:

















    // match: 0x01391300
    Asura_AMatrix4x4InqualityTest() : PARENT("Asura_AMatrix4x4: Inquality") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C6E0
Asura_AMatrix4x4InqualityTest Asura_AMatrix4x4InqualityInstance;
// match: 0x013863A0
// stop: incomplete: stub
void Asura_AMatrix4x4InqualityTest::PerformTest()
{
}

// vtable: 0x19b59ac
class Asura_AMatrix4x4DeterminantTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:























    // match: 0x01391450
    Asura_AMatrix4x4DeterminantTest() : PARENT("Asura_AMatrix4x4: Determinant") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C6F8
Asura_AMatrix4x4DeterminantTest Asura_AMatrix4x4DeterminantInstance;
// match: 0x01388280
// stop: incomplete: stub
void Asura_AMatrix4x4DeterminantTest::PerformTest()
{
}
// vtable: 0x19b59dc
class Asura_AMatrix4x4InverseTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x013915A0
    Asura_AMatrix4x4InverseTest() : PARENT("Asura_AMatrix4x4: Inverse") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C710
Asura_AMatrix4x4InverseTest Asura_AMatrix4x4InverseInstance;
// match: 0x013886C0
// stop: incomplete: stub
void Asura_AMatrix4x4InverseTest::PerformTest()
{
}

// vtable: 0x19b5a08
class Asura_AMatrix4x4InvertOrthogonalTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:

    // match: 0x013916F0
    Asura_AMatrix4x4InvertOrthogonalTest() : PARENT("Asura_AMatrix4x4: InvertOrthogonal") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C728
Asura_AMatrix4x4InvertOrthogonalTest Asura_AMatrix4x4InvertOrthogonalInstance;
// match: 0x01388CC0
// stop: incomplete: stub
void Asura_AMatrix4x4InvertOrthogonalTest::PerformTest()
{
}

// vtable: 0x19b5a40
class Asura_AMatrix4x4IdentityTransformTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:





































    // match: 0x01391840
    Asura_AMatrix4x4IdentityTransformTest() : PARENT("Asura_AMatrix4x4: IdentityTransform") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C740
Asura_AMatrix4x4IdentityTransformTest Asura_AMatrix4x4IdentityTransformInstance;
// match: 0x01389850
// stop: incomplete: stub
void Asura_AMatrix4x4IdentityTransformTest::PerformTest()
{
}
// vtable: 0x19b5a78
class Asura_AMatrix4x4TranslationTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x01391990
    Asura_AMatrix4x4TranslationTest() : PARENT("Asura_AMatrix4x4: Translation") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C758
Asura_AMatrix4x4TranslationTest Asura_AMatrix4x4TranslationInstance;
// match: 0x013899B0
// stop: incomplete: stub
void Asura_AMatrix4x4TranslationTest::PerformTest()
{
}
// vtable: 0x19b5aa8
class Asura_AMatrix4x4RotationTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x01391AE0
    Asura_AMatrix4x4RotationTest() : PARENT("Asura_AMatrix4x4: Rotation") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C770
Asura_AMatrix4x4RotationTest Asura_AMatrix4x4RotationInstance;
// match: 0x0138A100
// stop: incomplete: stub
void Asura_AMatrix4x4RotationTest::PerformTest()
{
}
// vtable: 0x19b5ad4
class Asura_AMatrix4x4MultiplySequenceTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x01391C30
    Asura_AMatrix4x4MultiplySequenceTest() : PARENT("Asura_AMatrix4x4: MultiplySequence") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C788
Asura_AMatrix4x4MultiplySequenceTest Asura_AMatrix4x4MultiplySequenceInstance;
// match: 0x0138A420
// stop: incomplete: stub
void Asura_AMatrix4x4MultiplySequenceTest::PerformTest()
{
}
// vtable: 0x19b5b0c
class Asura_AMatrix4x4FromAndToMatrixTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x01391D80
    Asura_AMatrix4x4FromAndToMatrixTest() : PARENT("Asura_AMatrix4x4: FromAndToMatrix") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C7A0
Asura_AMatrix4x4FromAndToMatrixTest Asura_AMatrix4x4FromAndToMatrixInstance;
// match: 0x0138A710
// stop: incomplete: stub
void Asura_AMatrix4x4FromAndToMatrixTest::PerformTest()
{
}
// vtable: 0x19b5b40
class Asura_AMatrix4x4LoadAndStoreTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x01391ED0
    Asura_AMatrix4x4LoadAndStoreTest() : PARENT("Asura_AMatrix4x4: LoadAndStore") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C7B8
Asura_AMatrix4x4LoadAndStoreTest Asura_AMatrix4x4LoadAndStoreInstance;
// match: 0x0138AB20
// stop: incomplete: stub
void Asura_AMatrix4x4LoadAndStoreTest::PerformTest()
{
}

// vtable: 0x19b5b74
class Asura_AMatrix4x4ProjectionTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:




































































    // match: 0x01392020
    Asura_AMatrix4x4ProjectionTest() : PARENT("Asura_AMatrix4x4: Projection") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5C7D0
Asura_AMatrix4x4ProjectionTest Asura_AMatrix4x4ProjectionInstance;
// match: 0x0138CF40
// stop: incomplete: stub
void Asura_AMatrix4x4ProjectionTest::PerformTest()
{
}

