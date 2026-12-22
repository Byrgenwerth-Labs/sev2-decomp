#include "UnitTest/Asura_UnitTest.h"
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
// data: 0x01E5C438
static Asura_AMatrix4x4 xMat1To16(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
// data: 0x01E5C478
static Asura_AMatrix4x4 xMatMinus1To16(-1.0f, -2.0f, -3.0f, -4.0f, -5.0f, -6.0f, -7.0f, -8.0f, -9.0f, -10.0f, -11.0f, -12.0f, -13.0f, -14.0f, -15.0f, -16.0f);
// data: 0x01E5C4B8
static Asura_AMatrix4x4 xMat1To16T(1.0f, 5.0f, 9.0f, 13.0f, 2.0f, 6.0f, 10.0f, 14.0f, 3.0f, 7.0f, 11.0f, 15.0f, 4.0f, 8.0f, 12.0f, 16.0f);
// match: 0x0136B240
void Asura_AVector4LoadAndStoreTest::PerformTest()
{

    float *pfFloats = static_cast<float *>(Asura_AllocateAlign(7 * sizeof(float), ASURA_ALIGN_16_BYTE, __FILE__, __LINE__, 0));


    float afFloats[7] = { 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f };
    memcpy(pfFloats, afFloats, sizeof(afFloats));

    Asura_AVector4 xVectorFromFloats;

    xVectorFromFloats.ZeroW0();
    xVectorFromFloats.LoadAligned(pfFloats);
    ASURA_UNITTEST_CHECK(xVec1234 == xVectorFromFloats);

    xVectorFromFloats.ZeroW0();
    xVectorFromFloats.LoadUnaligned(pfFloats + 3);
    ASURA_UNITTEST_CHECK(xVec4567 == xVectorFromFloats);


    memset(pfFloats, 0, 7 * sizeof(float));
    xVec4567.StoreAligned(pfFloats);
    xVec1234.StoreUnaligned(pfFloats + 3);
    ASURA_UNITTEST_CHECK(pfFloats[0] == 4.0f);
    ASURA_UNITTEST_CHECK(pfFloats[1] == 5.0f);
    ASURA_UNITTEST_CHECK(pfFloats[2] == 6.0f);
    ASURA_UNITTEST_CHECK(pfFloats[3] == 1.0f);
    ASURA_UNITTEST_CHECK(pfFloats[4] == 2.0f);
    ASURA_UNITTEST_CHECK(pfFloats[5] == 3.0f);
    ASURA_UNITTEST_CHECK(pfFloats[6] == 4.0f);

    Asura_DeallocateAlign(pfFloats, __FILE__, __LINE__);


    Asura_HalfFloat axHalves[8];
    xVec4567.StoreAlignedHalf(axHalves);
    xVec1234.StoreAlignedHalf(axHalves + 4);
    ASURA_UNITTEST_CHECK(axHalves[0] == 4.0f);
    ASURA_UNITTEST_CHECK(axHalves[1] == 5.0f);
    ASURA_UNITTEST_CHECK(axHalves[2] == 6.0f);
    ASURA_UNITTEST_CHECK(axHalves[3] == 7.0f);
    ASURA_UNITTEST_CHECK(axHalves[4] == 1.0f);
    ASURA_UNITTEST_CHECK(axHalves[5] == 2.0f);
    ASURA_UNITTEST_CHECK(axHalves[6] == 3.0f);
    ASURA_UNITTEST_CHECK(axHalves[7] == 4.0f);
}
// match: 0x0136C0A0
void Asura_AVector4PlusEqualsTest::PerformTest()
{
    Asura_AVector4 xVector;
    xVector.ZeroW0();
    xVector += xVec1000;
    ASURA_UNITTEST_CHECK(xVector == xVec1000);
    xVector += xVec0100;
    xVector += xVec0010;
    xVector += xVec0001;
    ASURA_UNITTEST_CHECK(xVector == xVec1111);
    xVector = xVec1234;
    xVector += xVecMinus1234;
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector4W0);
}
// match: 0x0136C3B0
void Asura_AVector4MinusEqualsTest::PerformTest()
{
    Asura_AVector4 xVector;
    xVector.ZeroW0();
    xVector -= xVec1000;
    xVector -= xVec0100;
    xVector -= xVec0010;
    xVector -= xVec0001;
    ASURA_UNITTEST_CHECK(xVector == xVecMinus1111);

    xVector = xVec1234;
    xVector -= xVec1234;
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector4W0);
}
// match: 0x0136C610
void Asura_AVector4TimesEqualsTest::PerformTest()
{
    Asura_AVector4 xVector(xVec1234);
    xVector *= 2.0f;
    ASURA_UNITTEST_CHECK(xVector == xVec2468);

    xVector = xVec1234;
    xVector *= -1.0f;
    ASURA_UNITTEST_CHECK(xVector == xVecMinus1234);

    xVector = xVec1234;
    xVector *= 0.0f;
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector4W0);
}
// match: 0x0136C910
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AVector4DivideEqualsTest::PerformTest() {
    Asura_AVector4 xVector(xVec2468);
    xVector /= 2.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec1234, 1.0e-3f));

    xVector = xVec1234;
    xVector /= -1.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals( xVecMinus1234, 1.0e-3f ));

    xVector = xVec1234;
    xVector /= 1.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals( xVec1234, 1.0e-3f ));
}
// match: 0x0136CC30
void Asura_AVector4UnaryMinusTest::PerformTest()
{
    ASURA_UNITTEST_CHECK(-xVec1234 == xVecMinus1234);
}
// match: 0x0136CD40
void Asura_AVector4AdditionTest::PerformTest()
{
    Asura_AVector4 xVector;
    xVector = xVec1234 + xVec1234;
    ASURA_UNITTEST_CHECK(xVector == xVec2468);

    xVector = xVec1234 + xVecMinus1234;
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector4W0);

    xVector = xVec1234 + Asura_Maths::ZeroAVector4W0;
    ASURA_UNITTEST_CHECK(xVector == xVec1234);

    xVector = xVec1000 + xVec0100 + xVec0010 + xVec0001;
    ASURA_UNITTEST_CHECK(xVector == xVec1111);
}
// match: 0x0136D150
void Asura_AVector4SubtractionTest::PerformTest()
{
    Asura_AVector4 xVector;
    xVector = Asura_Maths::ZeroAVector4W0 - xVec1000 - xVec0100 - xVec0010 - xVec0001;
    ASURA_UNITTEST_CHECK(xVector == xVecMinus1111);

    xVector = xVec1234 - xVec1234;
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector4W0);

    xVector = xVec1234 - xVecMinus1234;
    ASURA_UNITTEST_CHECK(xVector == xVec2468);
}
// match: 0x0136D4B0
void Asura_AVector4ScalarMultiplicationTest::PerformTest()
{
    Asura_AVector4 xVector;
    xVector = xVec1234 * 2.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec2468, 1.0e-3f));

    xVector = xVec1234 * -1.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVecMinus1234, 1.0e-3f));

    xVector = xVec1234 * 0.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(Asura_Maths::ZeroAVector4W0));

    xVector = 2.0f * xVec1234;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec2468));

    xVector = -1.0f * xVec1234;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVecMinus1234));

    xVector = 0.0f * xVec1234;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(Asura_Maths::ZeroAVector4W0));

}
// match: 0x0136DAB0
void Asura_AVector4ScalarDivisionTest::PerformTest()
{
    Asura_AVector4 xVector;
    xVector = xVec2468 / 2.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec1234));

    xVector = xVec1234 / -1.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVecMinus1234));

    xVector = xVec1234 / 1.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec1234));
}
// match: 0x0136DDF0
void Asura_AVector4ScalarProductTest::PerformTest()
{
    Asura_AVector4 xVector(xVec4567);
    xVector.Normalise();


    ASURA_UNITTEST_CHECK_FLOAT(0.0f, xVec0001.DotProduct3(xVec1000), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, xVec0010.DotProduct3(xVec1000), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, xVec0100.DotProduct3(xVec1000), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, xVec1000.DotProduct3(xVec0100), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec1000.DotProduct3(xVec1000), 0.0f);

    ASURA_UNITTEST_CHECK_FLOAT(0.611f, xVector.DotProduct3(xVector), 0.001f);

    ASURA_UNITTEST_CHECK_FLOAT(6.0f, xVec1234.DotProduct3(xVec1111), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec1234.DotProduct3(xVec1000), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xVec1234.DotProduct3(xVec0100), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(3.0f, xVec1234.DotProduct3(xVec0010), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, xVec1234.DotProduct3(xVec0001), 0.001f);


    ASURA_UNITTEST_CHECK_FLOAT(0.0f, xVec0001.DotProduct3(xVec1000), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, xVec0010.DotProduct3(xVec1000), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, xVec0100.DotProduct3(xVec1000), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, xVec1000.DotProduct3(xVec0100), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec1000.DotProduct3(xVec1000), 0.0f);

    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVector.DotProduct4(xVector), 0.001f);

    ASURA_UNITTEST_CHECK_FLOAT(10.0f, xVec1234.DotProduct4(xVec1111), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec1234.DotProduct4(xVec1000), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xVec1234.DotProduct4(xVec0100), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(3.0f, xVec1234.DotProduct4(xVec0010), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(4.0f, xVec1234.DotProduct4(xVec0001), 0.001f);
}
// match: 0x0136F850
void Asura_AVector4CrossProductTest::PerformTest()
{
    ASURA_UNITTEST_CHECK(xVec1000.ApproximatelyEquals(xVec0100 ^ xVec0010));
    ASURA_UNITTEST_CHECK(xVec0100.ApproximatelyEquals(xVec0010 ^ xVec1000));
    ASURA_UNITTEST_CHECK(xVec0010.ApproximatelyEquals(xVec1000 ^ xVec0100));
    ASURA_UNITTEST_CHECK((xVec1234 ^ xVec4567) == -(xVec4567 ^ xVec1234));
}
// match: 0x0136FC10
void Asura_AVector4ApproximateEqualityTest::PerformTest()
{
    Asura_AVector4 xVec1(0.1f, 0.2f, 0.3f, 0.4f);
    Asura_AVector4 xVec2(0.1001f, 0.2001f, 0.30001f, 0.40001f);
    Asura_AVector4 xVec3(1.001f, 0.2001f, 0.30001f, 0.40001f);

    ASURA_UNITTEST_CHECK(xVec1.ApproximatelyEquals(xVec2));
    ASURA_UNITTEST_CHECK(!xVec1.ApproximatelyEquals(xVec3));
}
// match: 0x0136FEF0
void Asura_AVector4InequalityTest::PerformTest()
{
    ASURA_UNITTEST_CHECK(!(xVec1000 != xVec1000));
    ASURA_UNITTEST_CHECK(!(xVec0100 != xVec0100));
    ASURA_UNITTEST_CHECK(!(xVec0010 != xVec0010));
    ASURA_UNITTEST_CHECK(!(xVec0001 != xVec0001));
    ASURA_UNITTEST_CHECK(xVec0010 != xVec1234);
    ASURA_UNITTEST_CHECK(!(xVecMinus1234 != xVecMinus1234));
    ASURA_UNITTEST_CHECK(xVec1234 != xVecMinus1234);
}
// match: 0x01370410
void Asura_AVector4ComponentwiseProductTest::PerformTest()
{
    ASURA_UNITTEST_CHECK((xVec1000.ComponentwiseProduct( xVec1000 )) == xVec1000);
    ASURA_UNITTEST_CHECK((xVec0100.ComponentwiseProduct( xVec0100 )) == xVec0100);
    ASURA_UNITTEST_CHECK((xVec0010.ComponentwiseProduct( xVec0010 )) == xVec0010);
    ASURA_UNITTEST_CHECK((xVec0001.ComponentwiseProduct( xVec0001 )) == xVec0001);
    ASURA_UNITTEST_CHECK((xVec1234.ComponentwiseProduct( xVec0001 )) == Asura_AVector4(0.0f, 0.0f, 0.0f, 4.0f));
    ASURA_UNITTEST_CHECK((xVec1234.ComponentwiseProduct( xVec0010 )) == Asura_AVector4(0.0f, 0.0f, 3.0f, 0.0f));
    ASURA_UNITTEST_CHECK((xVec1234.ComponentwiseProduct( xVec0100 )) == Asura_AVector4(0.0f, 2.0f, 0.0f, 0.0f));
    ASURA_UNITTEST_CHECK((xVec1234.ComponentwiseProduct( xVec1000 )) == Asura_AVector4(1.0f, 0.0f, 0.0f, 0.0f));
    ASURA_UNITTEST_CHECK((xVec1234.ComponentwiseProduct( xVec1234 )) == Asura_AVector4(1.0f, 4.0f, 9.0f, 16.0f));
}
// match: 0x01370C50
void Asura_AVector4NormaliseTest::PerformTest()
{
    Asura_AVector4 xVector(xVec0001);
    xVector.Normalise();
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec0001));
    xVector = xVec0010;
    xVector.Normalise();
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec0010));
    xVector = xVec0100;
    xVector.Normalise();
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec0100));
    xVector = xVec1000;
    xVector.Normalise();
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec1000));

    Asura_AVector4 xVector2;
    xVector = xVec0001;
    xVector2 = xVector;
    xVector2.Normalise();
    ASURA_UNITTEST_CHECK(xVector2.ApproximatelyEquals(xVec0001));
    xVector = xVec0010;
    xVector2 = xVector;
    xVector2.Normalise();
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec0010));
    xVector = xVec0100;
    xVector2 = xVector;
    xVector2.Normalise();
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec0100));
    xVector = xVec1000;
    xVector2 = xVector;
    xVector2.Normalise();
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec1000));

    xVector = Asura_AVector4(2.0f, 0.0f, 0.0f, 0.0f);
    xVector.Normalise();
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec1000));
    xVector = Asura_AVector4(0.0f, 2.0f, 0.0f, 0.0f);
    xVector.Normalise();
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec0100));
    xVector = Asura_AVector4(0.0f, 0.0f, 2.0f, 0.0f);
    xVector.Normalise();
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec0010));
    xVector = Asura_AVector4(0.0f, 0.0f, 0.0f, 2.0f);
    xVector.Normalise();
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec0001));

    xVector = xVec4567;
    xVector.Normalise();
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVector.Magnitude(), 0.001f);
}
// match: 0x01371920
void Asura_AVector4NormaliseReturningMagnitudeTest::PerformTest()
{

    float fMagnitude; Asura_AVector4 xVector, xVector2;

    xVector = xVec0001;
    fMagnitude = xVector.NormaliseReturningMagnitude();
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, fMagnitude, 0.001f);
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec0001));
    xVector = xVec0010;
    fMagnitude = xVector.NormaliseReturningMagnitude();
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, fMagnitude, 0.001f);
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec0010));
    xVector = xVec0100;
    fMagnitude = xVector.NormaliseReturningMagnitude();
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, fMagnitude, 0.001f);
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec0100));
    xVector = xVec1000;
    fMagnitude = xVector.NormaliseReturningMagnitude();
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, fMagnitude, 0.001f);
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec1000));

    xVector = xVec0001;
    xVector2 = xVector;
    fMagnitude = xVector2.NormaliseReturningMagnitude();
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, fMagnitude, 0.001f);
    ASURA_UNITTEST_CHECK(xVector2.ApproximatelyEquals(xVec0001));
    xVector = xVec0010;
    xVector2 = xVector;
    fMagnitude = xVector2.NormaliseReturningMagnitude();
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, fMagnitude, 0.001f);
    ASURA_UNITTEST_CHECK(xVector2.ApproximatelyEquals(xVec0010));
    xVector = xVec0100;
    xVector2 = xVector;
    fMagnitude = xVector2.NormaliseReturningMagnitude();
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, fMagnitude, 0.001f);
    ASURA_UNITTEST_CHECK(xVector2.ApproximatelyEquals(xVec0100));
    xVector = xVec1000;
    xVector2 = xVector;
    fMagnitude = xVector2.NormaliseReturningMagnitude();
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, fMagnitude, 0.001f);
    ASURA_UNITTEST_CHECK(xVector2.ApproximatelyEquals(xVec1000));

    xVector = Asura_AVector4(2.0f, 0.0f, 0.0f, 0.0f);
    fMagnitude = xVector.NormaliseReturningMagnitude();
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, fMagnitude, 0.001f);
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec1000));
    xVector = Asura_AVector4(0.0f, 2.0f, 0.0f, 0.0f);
    fMagnitude = xVector.NormaliseReturningMagnitude();
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, fMagnitude, 0.001f);
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec0100));
    xVector = Asura_AVector4(0.0f, 0.0f, 2.0f, 0.0f);
    fMagnitude = xVector.NormaliseReturningMagnitude();
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, fMagnitude, 0.001f);
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec0010));
    xVector = Asura_AVector4(0.0f, 0.0f, 0.0f, 2.0f);
    fMagnitude = xVector.NormaliseReturningMagnitude();
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, fMagnitude, 0.001f);
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec0001));

    xVector = Asura_AVector4(2.0f, 0.0f, 0.0f, 0.0f);
    xVector2 = xVector;
    fMagnitude = xVector2.NormaliseReturningMagnitude();
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, fMagnitude, 0.001f);
    ASURA_UNITTEST_CHECK(xVector2.ApproximatelyEquals(xVec1000));
    xVector = Asura_AVector4(0.0f, 2.0f, 0.0f, 0.0f);
    xVector2 = xVector;
    fMagnitude = xVector2.NormaliseReturningMagnitude();
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, fMagnitude, 0.001f);
    ASURA_UNITTEST_CHECK(xVector2.ApproximatelyEquals(xVec0100));
    xVector = Asura_AVector4(0.0f, 0.0f, 2.0f, 0.0f);
    xVector2 = xVector;
    fMagnitude = xVector2.NormaliseReturningMagnitude();
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, fMagnitude, 0.001f);
    ASURA_UNITTEST_CHECK(xVector2.ApproximatelyEquals(xVec0010));
    xVector = Asura_AVector4(0.0f, 0.0f, 0.0f, 2.0f);
    xVector2 = xVector;
    fMagnitude = xVector2.NormaliseReturningMagnitude();
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, fMagnitude, 0.001f);
    ASURA_UNITTEST_CHECK(xVector2.ApproximatelyEquals(xVec0001));

    xVector = xVec4567;
    fMagnitude = xVector.NormaliseReturningMagnitude();
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Sqrt(126.0f), fMagnitude, 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVector.Magnitude(), 0.001f);
    xVector = xVec4567;
    xVector2 = xVector;
    fMagnitude = xVector2.NormaliseReturningMagnitude();
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Sqrt(126.0f), fMagnitude, 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVector2.Magnitude(), 0.001f);


    xVector.ZeroW0();
    Asura_AVector4 xVecZero(xVector);
    xVector2 = xVector;
    fMagnitude = xVector2.NormaliseReturningMagnitude();
    ASURA_UNITTEST_CHECK(fMagnitude == 0.0f);
    ASURA_UNITTEST_CHECK(xVector2 == xVecZero);
    ASURA_UNITTEST_CHECK((xVector2 + xVec1234) == xVec1234);
    fMagnitude = xVector.NormaliseReturningMagnitude();
    ASURA_UNITTEST_CHECK(fMagnitude == 0.0f);
    ASURA_UNITTEST_CHECK(xVector == xVecZero);
    ASURA_UNITTEST_CHECK((xVector + xVec1234) == xVec1234);
}
// match: 0x013745E0
void Asura_AVector4FloorTest::PerformTest()
{
    Asura_AVector4 xFloats(-5.8f, 1.0f, 2.3f, 32.58f);
    Asura_AVector4 xInts(-6.0f, 1.0f, 2.0f, 32.0f);
    xFloats.Floor();
    ASURA_UNITTEST_CHECK(xFloats.ApproximatelyEquals( xInts ));
}
// match: 0x013747B0
void Asura_AVector4CeilingTest::PerformTest()
{
    Asura_AVector4 xFloats(-5.8f, 1.0f, 2.3f, 32.58f);
    Asura_AVector4 xInts(-5.0f, 1.0f, 3.0f, 33.0f);
    xFloats.Ceiling();
    ASURA_UNITTEST_CHECK(xFloats.ApproximatelyEquals( xInts ));
}
// match: 0x01374980
void Asura_AVector4MagnitudeTest::PerformTest()
{
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec0001.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec0010.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec0100.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec1000.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xVec1111.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Sqrt(120.0f), xVec2468.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Sqrt(30.0f), xVec1234.Magnitude(), 0.001f);
}
// match: 0x013751A0
void Asura_AVector4MagnitudeSquaredTest::PerformTest()
{
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec0001.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec0010.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec0100.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec1000.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(4.0f, xVec1111.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(120.0f, xVec2468.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(30.0f, xVec1234.MagnitudeSquared(), 0.001f);
}
// match: 0x013759B0
void Asura_AVector4GetXYZWTest::PerformTest()
{
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec1234.GetX(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xVec1234.GetY(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(3.0f, xVec1234.GetZ(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(4.0f, xVec1234.GetW(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(4.0f, xVec4567.GetX(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(5.0f, xVec4567.GetY(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(6.0f, xVec4567.GetZ(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(7.0f, xVec4567.GetW(), 0.0f);
}
// match: 0x013762C0
void Asura_AVector4SetXYZWTest::PerformTest()
{
    Asura_AVector4 xVec4;

    xVec4.ZeroW0();
    xVec4.SetX(1.0f);
    ASURA_UNITTEST_CHECK(xVec4 == xVec1000);

    xVec4.ZeroW0();
    xVec4.SetY(1.0f);
    ASURA_UNITTEST_CHECK(xVec4 == xVec0100);

    xVec4.ZeroW0();
    xVec4.SetZ(1.0f);
    ASURA_UNITTEST_CHECK(xVec4 == xVec0010);

    xVec4.ZeroW0();
    xVec4.SetW(1.0f);
    ASURA_UNITTEST_CHECK(xVec4 == xVec0001);

    xVec4.ZeroW0();
    xVec4.SetX(4.0f);
    xVec4.SetY(5.0f);
    xVec4.SetZ(6.0f);
    xVec4.SetW(7.0f);
    ASURA_UNITTEST_CHECK(xVec4 == xVec4567);
}
// match: 0x01376790
void Asura_AVector4GetElementTest::PerformTest()
{
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec1234.GetElement(0u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xVec1234.GetElement(1u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(3.0f, xVec1234.GetElement(2u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(4.0f, xVec1234.GetElement(3u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(4.0f, xVec4567.GetElement(0u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(5.0f, xVec4567.GetElement(1u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(6.0f, xVec4567.GetElement(2u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(7.0f, xVec4567.GetElement(3u), 0.0f);
}
// match: 0x013770B0
void Asura_AVector4SetElementTest::PerformTest()
{
    Asura_AVector4 xVec4;

    xVec4.ZeroW0();
    xVec4.SetElement(0u, 1.0f);
    ASURA_UNITTEST_CHECK(xVec4 == xVec1000);

    xVec4.ZeroW0();
    xVec4.SetElement(1u, 1.0f);
    ASURA_UNITTEST_CHECK(xVec4 == xVec0100);

    xVec4.ZeroW0();
    xVec4.SetElement(2u, 1.0f);
    ASURA_UNITTEST_CHECK(xVec4 == xVec0010);

    xVec4.ZeroW0();
    xVec4.SetElement(3u, 1.0f);
    ASURA_UNITTEST_CHECK(xVec4 == xVec0001);

    xVec4.ZeroW0();
    xVec4.SetElement(0u, 4.0f);
    xVec4.SetElement(1u, 5.0f);
    xVec4.SetElement(2u, 6.0f);
    xVec4.SetElement(3u, 7.0f);
    ASURA_UNITTEST_CHECK(xVec4 == xVec4567);
}
// match: 0x01377590
void Asura_AVector4SelectTest::PerformTest()
{

    Asura_AVector4 xVector;

    xVector.SelectEQ(xVec1234, xVec1234, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(xVec4567 == xVector);

    xVector.SelectEQ(xVec1234, xVec1111, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(4.0f, 8.0f, 9.0f, 10.f) == xVector);

    xVector.SelectEQ(xVec1234, xVec2222, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(7.0f, 5.0f, 9.0f, 10.f) == xVector);

    xVector.SelectEQ(xVec1234, xVec3333, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(7.0f, 8.0f, 6.0f, 10.f) == xVector);

    xVector.SelectEQ(xVec1234, xVec4444, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(7.0f, 8.0f, 9.0f, 7.f) == xVector);


    xVector.SelectNE(xVec1234, xVec1234, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(xVec78910 == xVector);

    xVector.SelectNE(xVec1234, xVec1111, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(7.0f, 5.0f, 6.0f, 7.0f) == xVector);

    xVector.SelectNE(xVec1234, xVec2222, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(4.0f, 8.0f, 6.0f, 7.0f) == xVector);

    xVector.SelectNE(xVec1234, xVec3333, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(4.0f, 5.0f, 9.0f, 7.0f) == xVector);

    xVector.SelectNE(xVec1234, xVec4444, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(4.0f, 5.0f, 6.0f,10.0f) == xVector);


    xVector.SelectLT(xVec1234, xVec1234, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(xVec78910 == xVector);

    xVector.SelectLT(xVec4567, xVec1234, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(xVec78910 == xVector);

    xVector.SelectLT(xVec1234, xVec4567, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(xVec4567 == xVector);

    xVector.SelectLT(xVec0001, xVec1111, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(4.0f, 5.0f, 6.0f, 10.0f) == xVector);

    xVector.SelectLT(xVec0010, xVec1111, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(4.0f, 5.0f, 9.0f, 7.0f) == xVector);

    xVector.SelectLT(xVec0100, xVec1111, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(4.0f, 8.0f, 6.0f, 7.0f) == xVector);

    xVector.SelectLT(xVec1000, xVec1111, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(7.0f, 5.0f, 6.0f, 7.0f) == xVector);


    xVector.SelectLE(xVec1234, xVec1234, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(xVec4567 == xVector);

    xVector.SelectLE(xVec4567, xVec1234, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(xVec78910 == xVector);

    xVector.SelectLE(xVec1234, xVec4567, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(xVec4567 == xVector);

    xVector.SelectLE(xVec0002, xVec1111, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(4.0f, 5.0f, 6.0f, 10.0f) == xVector);

    xVector.SelectLE(xVec0020, xVec1111, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(4.0f, 5.0f, 9.0f, 7.0f) == xVector);

    xVector.SelectLE(xVec0200, xVec1111, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(4.0f, 8.0f, 6.0f, 7.0f) == xVector);

    xVector.SelectLE(xVec2000, xVec1111, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(7.0f, 5.0f, 6.0f, 7.0f) == xVector);


    xVector.SelectGT(xVec1234, xVec1234, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(xVec78910 == xVector);

    xVector.SelectGT(xVec1234, xVec4567, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(xVec78910 == xVector);

    xVector.SelectGT(xVec4567, xVec1234, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(xVec4567 == xVector);

    xVector.SelectGT(xVec1111, xVec0001, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(4.0f, 5.0f, 6.0f, 10.0f) == xVector);

    xVector.SelectGT(xVec1111, xVec0010, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(4.0f, 5.0f, 9.0f, 7.0f) == xVector);

    xVector.SelectGT(xVec1111, xVec0100, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(4.0f, 8.0f, 6.0f, 7.0f) == xVector);

    xVector.SelectGT(xVec1111, xVec1000, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(7.0f, 5.0f, 6.0f, 7.0f) == xVector);


    xVector.SelectGE(xVec1234, xVec1234, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(xVec4567 == xVector);

    xVector.SelectGE(xVec1234, xVec4567, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(xVec78910 == xVector);

    xVector.SelectGE(xVec4567, xVec1234, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(xVec4567 == xVector);

    xVector.SelectGE(xVec1111, xVec0002, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(4.0f, 5.0f, 6.0f, 10.0f) == xVector);

    xVector.SelectGE(xVec1111, xVec0020, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(4.0f, 5.0f, 9.0f, 7.0f) == xVector);

    xVector.SelectGE(xVec1111, xVec0200, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(4.0f, 8.0f, 6.0f, 7.0f) == xVector);

    xVector.SelectGE(xVec1111, xVec2000, xVec4567, xVec78910);
    ASURA_UNITTEST_CHECK(Asura_AVector4(7.0f, 5.0f, 6.0f, 7.0f) == xVector);
}
// match: 0x01379F10
void Asura_AVector4ZeroW0Test::PerformTest()
{
    Asura_AVector4 xVector(xVec0001);
    xVector.ZeroW0();
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector4W0);
    xVector = xVec0010;
    xVector.ZeroW0();
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector4W0);
    xVector = xVec0100;
    xVector.ZeroW0();
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector4W0);
    xVector = xVec1000;
    xVector.ZeroW0();
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector4W0);
    xVector = xVec4567;
    xVector.ZeroW0();
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector4W0);
}
// match: 0x0137AC30
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AVector4ZeroW1Test::PerformTest() {
    Asura_AVector4 xVector(xVec0001);
    xVector.ZeroW1();
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector4W1);
    xVector = xVec0010;
    xVector.ZeroW1();
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector4W1);
    xVector = xVec0100;
    xVector.ZeroW1();
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector4W1);
    xVector = xVec1000;
    xVector.ZeroW1();
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector4W1);
    xVector = xVec4567;
    xVector.ZeroW1();
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector4W1);
}
// match: 0x0137B5E0
void Asura_AVector4MinTest::PerformTest()
{
    Asura_AVector4 xVector;

    xVector.Min(xVec1234, xVec4567);
    ASURA_UNITTEST_CHECK(xVec1234 == xVector);
    xVector.Min(xVec0002, xVec1234);
    ASURA_UNITTEST_CHECK(Asura_AVector4(0.0f, 0.0f, 0.0f, 2.0f) == xVector);
}
// match: 0x0137BD70
void Asura_AVector4MaxTest::PerformTest()
{
    Asura_AVector4 xVector;

    xVector.Max(xVec1234, xVec4567);
    ASURA_UNITTEST_CHECK(xVec4567 == xVector);
    xVector.Max(xVec2000, xVec1234);
    ASURA_UNITTEST_CHECK(Asura_AVector4(2.0f, 2.0f, 3.0f, 4.0f) == xVector);
}
// match: 0x0137C490
void Asura_AVector4ConstructorsTest::PerformTest()
{

    Asura_AVector4 xVectorFrom4Floats(1.0f, 2.0f, 3.0f, 4.0f);
    ASURA_UNITTEST_CHECK(xVec1234 == xVectorFrom4Floats);


    Asura_AVector4 xVectorFromOtherVec(xVec1234);
    ASURA_UNITTEST_CHECK(xVec1234 == xVectorFromOtherVec);


    Asura_Vector_3 xVec3(1.0f, 2.0f, 3.0f);
    Asura_AVector4 xVectorFromVec3(xVec3, 4.0f);
    ASURA_UNITTEST_CHECK(xVec1234 == xVectorFromVec3);


    Asura_AVector3 xAVec3(1.0f, 2.0f, 3.0f);
    Asura_AVector4 xVectorFromAVec3(xAVec3, 4.0f);
    ASURA_UNITTEST_CHECK(xVec1234 == xVectorFromAVec3);
}
// match: 0x0137CAE0
void Asura_AVector4AssignmentTest::PerformTest()
{

    Asura_AVector4 xVector4(1.0f, 2.0f, 3.0f, 4.0f);
    Asura_AVector4 xVectorFromVec4(0.0f, 0.0f, 0.0f, 0.0f);
    xVectorFromVec4 = xVector4;
    ASURA_UNITTEST_CHECK(xVec1234 == xVectorFromVec4);
}
// match: 0x0137CCB0
void Asura_AVector4EqualityTest::PerformTest()
{
    ASURA_UNITTEST_CHECK(xVec1000 == xVec1000);
    ASURA_UNITTEST_CHECK(xVec0100 == xVec0100);
    ASURA_UNITTEST_CHECK(xVec0010 == xVec0010);
    ASURA_UNITTEST_CHECK(xVec0001 == xVec0001);
    ASURA_UNITTEST_CHECK(!(xVec0010 == xVec1234));
    ASURA_UNITTEST_CHECK(xVecMinus1234 == xVecMinus1234);
    ASURA_UNITTEST_CHECK(!(xVec1234 == xVecMinus1234));
}
// data: 0x01E5C4F8
static Asura_AMatrix4x4 xMat4To19(4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f, 17.0f, 18.0f, 19.0f);
// data: 0x01E5C538
static Asura_AMatrix4x4 xMat4To19T(4.0f, 8.0f, 12.0f, 16.0f, 5.0f, 9.0f, 13.0f, 17.0f, 6.0f, 10.0f, 14.0f, 18.0f, 7.0f, 11.0f, 15.0f, 19.0f);




// match: 0x0137D1D0
void Asura_AMatrix4x4ConstructorsTest::PerformTest()
{

    ASURA_UNITTEST_CHECK(1.0f == xMat1To16.GetElement(0,0));
    ASURA_UNITTEST_CHECK(2.0f == xMat1To16.GetElement(0,1));
    ASURA_UNITTEST_CHECK(3.0f == xMat1To16.GetElement(0,2));
    ASURA_UNITTEST_CHECK(4.0f == xMat1To16.GetElement(0,3));
    ASURA_UNITTEST_CHECK(5.0f == xMat1To16.GetElement(1,0));
    ASURA_UNITTEST_CHECK(6.0f == xMat1To16.GetElement(1,1));
    ASURA_UNITTEST_CHECK(7.0f == xMat1To16.GetElement(1,2));
    ASURA_UNITTEST_CHECK(8.0f == xMat1To16.GetElement(1,3));
    ASURA_UNITTEST_CHECK(9.0f == xMat1To16.GetElement(2,0));
    ASURA_UNITTEST_CHECK(10.0f == xMat1To16.GetElement(2,1));
    ASURA_UNITTEST_CHECK(11.0f == xMat1To16.GetElement(2,2));
    ASURA_UNITTEST_CHECK(12.0f == xMat1To16.GetElement(2,3));
    ASURA_UNITTEST_CHECK(13.0f == xMat1To16.GetElement(3,0));
    ASURA_UNITTEST_CHECK(14.0f == xMat1To16.GetElement(3,1));
    ASURA_UNITTEST_CHECK(15.0f == xMat1To16.GetElement(3,2));
    ASURA_UNITTEST_CHECK(16.0f == xMat1To16.GetElement(3,3));


    Asura_AMatrix4x4 xMatrixFromColumns;
    xMatrixFromColumns.SetColumns(xVec1111, xVec1234, xVec4567, xVec78910);

    Asura_AVector4 xVector = xMatrixFromColumns.GetColumn(0);
    ASURA_UNITTEST_CHECK(xVec1111 == xVector);

    xVector = xMatrixFromColumns.GetColumn0();
    ASURA_UNITTEST_CHECK(xVec1111 == xVector);

    xVector = xMatrixFromColumns.GetColumn(1);
    ASURA_UNITTEST_CHECK(xVec1234 == xVector);

    xVector = xMatrixFromColumns.GetColumn1();
    ASURA_UNITTEST_CHECK(xVec1234 == xVector);

    xVector = xMatrixFromColumns.GetColumn(2);
    ASURA_UNITTEST_CHECK(xVec4567 == xVector);

    xVector = xMatrixFromColumns.GetColumn2();
    ASURA_UNITTEST_CHECK(xVec4567 == xVector);

    xVector = xMatrixFromColumns.GetColumn(3);
    ASURA_UNITTEST_CHECK(xVec78910 == xVector);

    xVector = xMatrixFromColumns.GetColumn3();
    ASURA_UNITTEST_CHECK(xVec78910 == xVector);


    Asura_AMatrix4x4 xMatrixFromRows;
    xMatrixFromRows.SetRows(xVec1111, xVec1234, xVec4567, xVec78910);

    xVector = xMatrixFromRows.GetRow(0);
    ASURA_UNITTEST_CHECK(xVec1111 == xVector);

    xVector = xMatrixFromRows.GetRow0();
    ASURA_UNITTEST_CHECK(xVec1111 == xVector);

    xVector = xMatrixFromRows.GetRow(1);
    ASURA_UNITTEST_CHECK(xVec1234 == xVector);

    xVector = xMatrixFromRows.GetRow1();
    ASURA_UNITTEST_CHECK(xVec1234 == xVector);

    xVector = xMatrixFromRows.GetRow(2);
    ASURA_UNITTEST_CHECK(xVec4567 == xVector);

    xVector = xMatrixFromRows.GetRow2();
    ASURA_UNITTEST_CHECK(xVec4567 == xVector);

    xVector = xMatrixFromRows.GetRow(3);
    ASURA_UNITTEST_CHECK(xVec78910 == xVector);

    xVector = xMatrixFromRows.GetRow3();
    ASURA_UNITTEST_CHECK(xVec78910 == xVector);


    Asura_AMatrix4x4 xMatrixFromOtherMatrix(xMat1To16);
    ASURA_UNITTEST_CHECK(xMat1To16 == xMatrixFromOtherMatrix);


    {
        float fAngle = Asura_Maths::DegToRad(45.0f);

        Asura_Quat xQuat;
        xQuat.FromRotation(fAngle, Asura_Vector_3(1.0f, 0.0f, 0.0f));

        Asura_AMatrix4x4 xMat(xQuat, Asura_Vector_3(1.0f, 2.0f, 3.0f));

        float fCos = Asura_Maths::Cosine(fAngle);
        float fSin = Asura_Maths::Sine(fAngle);



        ASURA_UNITTEST_CHECK(xMat.ApproximatelyEquals(Asura_AMatrix4x4(1.0f, 0.0f, 0.0f, 1.0f, 0.0f, fCos, -fSin, 2.0f, 0.0f, fSin, fCos, 3.0f, 0.0f, 0.0f, 0.0f, 1.0f)));
    }


    {
        Asura_Quat xQuat;
        xQuat.FromRotation(Asura_Maths::DegToRad(15.0f), Asura_Vector_3(0.577350259f, 0.577350259f, 0.577350259f));

        Asura_Matrix_3x3 x3x3Mat;
        xQuat.ToMatrix(x3x3Mat);

        Asura_AMatrix4x4 xMat1(xQuat, Asura_Vector_3(5.0f, 6.0f, 7.0f));
        Asura_AMatrix4x4 xMat2(x3x3Mat, Asura_Vector_3(5.0f, 6.0f, 7.0f));
        ASURA_UNITTEST_CHECK(xMat1.ApproximatelyEquals(xMat2));
    }
}
// match: 0x0137FAA0
void Asura_AMatrix4x4UnaryMinusTest::PerformTest()
{
    ASURA_UNITTEST_CHECK(-xMat1To16 == xMatMinus1To16);
}
// match: 0x0137FCC0
void Asura_AMatrix4x4GetElementTest::PerformTest()
{
    Asura_AMatrix4x4 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);

    ASURA_UNITTEST_CHECK(xMatrix.GetElement(0, 0) == 1.0f);
    ASURA_UNITTEST_CHECK(xMatrix.GetElement(2, 3) == 12.0f);
    ASURA_UNITTEST_CHECK(xMatrix.GetElement(3, 3) == 16.0f);
}

// match: 0x01380040
void Asura_AMatrix4x4SetElementTest::PerformTest()
{
    Asura_AMatrix4x4 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);

    xMatrix.SetElement(0u, 0u, -1.0f);
    ASURA_UNITTEST_CHECK(xMatrix == Asura_AMatrix4x4(-1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f));

    xMatrix.SetElement(2u, 3u, -1.0f);
    ASURA_UNITTEST_CHECK(xMatrix == Asura_AMatrix4x4(-1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, -1.0f, 13.0f, 14.0f, 15.0f, 16.0f));

    xMatrix.SetElement(3u, 3u, -1.0f);
    ASURA_UNITTEST_CHECK(xMatrix == Asura_AMatrix4x4(-1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, -1.0f, 13.0f, 14.0f, 15.0f, -1.0f));
}

// match: 0x01380660
void Asura_AMatrix4x4AssignmentTest::PerformTest()
{
    Asura_AMatrix4x4 xMatrix1to16(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix(xMatrix1to16);
    ASURA_UNITTEST_CHECK(xMatrix1to16 == xMatrix);
}
// match: 0x013808A0
void Asura_AMatrix4x4GetColumnsTest::PerformTest()
{
    Asura_AMatrix4x4 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AVector4 xVector = xMatrix.GetColumn(0u);
    ASURA_UNITTEST_CHECK(Asura_AVector4(1.0f, 5.0f, 9.0f, 13.0f) == xVector);

    xVector = xMatrix.GetColumn0();
    ASURA_UNITTEST_CHECK(Asura_AVector4(1.0f, 5.0f, 9.0f, 13.0f) == xVector);

    xVector = xMatrix.GetColumn(1u);
    ASURA_UNITTEST_CHECK(Asura_AVector4(2.0f, 6.0f, 10.0f, 14.0f) == xVector);

    xVector = xMatrix.GetColumn1();
    ASURA_UNITTEST_CHECK(Asura_AVector4(2.0f, 6.0f, 10.0f, 14.0f) == xVector);

    xVector = xMatrix.GetColumn(2u);
    ASURA_UNITTEST_CHECK(Asura_AVector4(3.0f, 7.0f, 11.0f, 15.0f) == xVector);

    xVector = xMatrix.GetColumn2();
    ASURA_UNITTEST_CHECK(Asura_AVector4(3.0f, 7.0f, 11.0f, 15.0f) == xVector);

    xVector = xMatrix.GetColumn(3u);
    ASURA_UNITTEST_CHECK(Asura_AVector4(4.0f, 8.0f, 12.0f, 16.0f) == xVector);

    xVector = xMatrix.GetColumn3();
    ASURA_UNITTEST_CHECK(Asura_AVector4(4.0f, 8.0f, 12.0f, 16.0f) == xVector);
}

// match: 0x01381250
void Asura_AMatrix4x4TransposeTest::PerformTest()
{
    Asura_AMatrix4x4 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatT;
    xMatrix.Transpose(xMatT);
    ASURA_UNITTEST_CHECK(Asura_AMatrix4x4(1.0f, 5.0f, 9.0f, 13.0f, 2.0f, 6.0f, 10.0f, 14.0f, 3.0f, 7.0f, 11.0f, 15.0f, 4.0f, 8.0f, 12.0f, 16.0f) == xMatT);
    xMatrix.Transpose();
    ASURA_UNITTEST_CHECK(Asura_AMatrix4x4(1.0f, 5.0f, 9.0f, 13.0f, 2.0f, 6.0f, 10.0f, 14.0f, 3.0f, 7.0f, 11.0f, 15.0f, 4.0f, 8.0f, 12.0f, 16.0f) == xMatrix);
}
// match: 0x013817F0
void Asura_AMatrix4x4ApplyMatrixToVectorTest::PerformTest()
{
    Asura_AMatrix4x4 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AVector4 xVec = xVec1111 * xMatrix;
    ASURA_UNITTEST_CHECK(xVec.ApproximatelyEquals(Asura_AVector4(10.0f, 26.0f, 42.0f, 58.0f)));
}
// match: 0x01381A70
void Asura_AMatrix4x4ApplyMatrixToVectorArrayTest::PerformTest()
{
    Asura_AVector4 xVecIn[4];
    Asura_AVector4 xVecOut[4];
    Asura_AMatrix4x4 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);

    xVecIn[0] = xVec1111;
    xVecIn[1] = xVec2222;
    xVecIn[2] = xVec3333;
    xVecIn[3] = xVec4444;

    xMatrix.ApplyToArray(xVecIn, 4, xVecOut);

    for (int i = 1; i <= 4; ++i)
    {
        ASURA_UNITTEST_CHECK(xVecOut[i-1].ApproximatelyEquals(Asura_AVector4(i*10.0f, i*26.0f, i*42.0f, i*58.0f)));
    }
}
// match: 0x01381FB0
void Asura_AMatrix4x4IdentityTest::PerformTest()
{
    Asura_AMatrix4x4 xMatrix(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    Asura_AMatrix4x4 xMatrix2;
    xMatrix2.Identity();
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityAMatrix4x4 == xMatrix);
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityAMatrix4x4 == xMatrix2);
}
// match: 0x01382250
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AMatrix4x4MatrixMultiplyTest::PerformTest() {
    Asura_AMatrix4x4 xMatrix1(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix2(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);

    for (unsigned int u = 0; u < 6; ++u)
    {
        Asura_AMatrix4x4 xMatrix3;
        switch (u)
        {
        case 0: xMatrix3 = xMatrix1 * xMatrix2; break;
        case 1: xMatrix3 = xMatrix2 * xMatrix1; break;
        case 2: xMatrix2.Apply(xMatrix1, xMatrix3); break;
        case 3: xMatrix1.Apply(xMatrix2, xMatrix3); break;
        case 4: xMatrix3 = xMatrix2; xMatrix3.Apply(xMatrix1, xMatrix3); break;
        case 5: xMatrix3 = xMatrix2; xMatrix1.Apply(xMatrix3, xMatrix3); break;
        default: xMatrix3 = Asura_Maths::IdentityAMatrix4x4;
        }


        Asura_AVector4 xVector = xMatrix3.GetColumn0();
        ASURA_UNITTEST_CHECK(Asura_AVector4( 90.0f, 202.0f, 314.0f, 426.0f).ApproximatelyEquals( xVector ));

        xVector = xMatrix3.GetColumn1();
        ASURA_UNITTEST_CHECK(Asura_AVector4(100.0f, 228.0f, 356.0f, 484.0f).ApproximatelyEquals( xVector ));

        xVector = xMatrix3.GetColumn2();
        ASURA_UNITTEST_CHECK(Asura_AVector4(110.0f, 254.0f, 398.0f, 542.0f).ApproximatelyEquals( xVector ));

        xVector = xMatrix3.GetColumn3();
        ASURA_UNITTEST_CHECK(Asura_AVector4(120.0f, 280.0f, 440.0f, 600.0f).ApproximatelyEquals( xVector ));
    }
}
// match: 0x01382BA0
void Asura_AMatrix4x4ApplyMatrixToMatrixArrayTest::PerformTest()
{
    Asura_AMatrix4x4 xMatIn[4];
    Asura_AMatrix4x4 xMatOut[4];
    Asura_AMatrix4x4 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);

    xMatIn[0] = Asura_AMatrix4x4(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    xMatIn[1] = Asura_AMatrix4x4(2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f);
    xMatIn[2] = Asura_AMatrix4x4(3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f);
    xMatIn[3] = Asura_AMatrix4x4(4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f);

    xMatrix.ApplyToArray(xMatIn, 4, xMatOut);

    for (int i = 1; i <= 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            Asura_AVector4 xVector = xMatOut[i - 1].GetColumn(j);
            ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(Asura_AVector4(i*10.0f, i*26.0f, i*42.0f, i*58.0f)));
        }
    }
}
// match: 0x01383690
void Asura_AMatrix4x4ScalingTest::PerformTest()
{

    Asura_AMatrix4x4 xMatrix = Asura_AMatrix4x4(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f) * 2.0f;
    Asura_AVector4 xVector = xMatrix.GetColumn0();
    ASURA_UNITTEST_CHECK(Asura_AVector4(2.0f, 10.0f, 18.0f, 26.0f).ApproximatelyEquals( xVector ));

    xVector = xMatrix.GetColumn1();
    ASURA_UNITTEST_CHECK(Asura_AVector4(4.0f, 12.0f, 20.0f, 28.0f).ApproximatelyEquals( xVector ));

    xVector = xMatrix.GetColumn2();
    ASURA_UNITTEST_CHECK(Asura_AVector4(6.0f, 14.0f, 22.0f, 30.0f).ApproximatelyEquals( xVector ));

    xVector = xMatrix.GetColumn3();
    ASURA_UNITTEST_CHECK(Asura_AVector4(8.0f, 16.0f, 24.0f, 32.0f).ApproximatelyEquals( xVector ));


    Asura_AMatrix4x4 xMatrix2(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    xMatrix2 *= 2.0f;

    xVector = xMatrix2.GetColumn0();
    ASURA_UNITTEST_CHECK(Asura_AVector4(2.0f, 10.0f, 18.0f, 26.0f).ApproximatelyEquals( xVector ));

    xVector = xMatrix2.GetColumn1();
    ASURA_UNITTEST_CHECK(Asura_AVector4(4.0f, 12.0f, 20.0f, 28.0f).ApproximatelyEquals( xVector ));

    xVector = xMatrix2.GetColumn2();
    ASURA_UNITTEST_CHECK(Asura_AVector4(6.0f, 14.0f, 22.0f, 30.0f).ApproximatelyEquals( xVector ));

    xVector = xMatrix2.GetColumn3();
    ASURA_UNITTEST_CHECK(Asura_AVector4(8.0f, 16.0f, 24.0f, 32.0f).ApproximatelyEquals( xVector ));
}
// match: 0x01384360
void Asura_AMatrix4x4ZeroTest::PerformTest()
{
    Asura_AMatrix4x4 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    xMatrix.Zero();
    for (unsigned int u = 0; u < 16; ++u)
    {
        ASURA_UNITTEST_CHECK_EQUAL(0.0f, xMatrix.GetElement(u / 4, u % 4));
    }
}
// match: 0x01384680
void Asura_AMatrix4x4EqualityTest::PerformTest()
{
    Asura_AMatrix4x4 xMatrix0(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix1(0.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix2(1.0f, 0.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix3(1.0f, 2.0f, 0.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix4(1.0f, 2.0f, 3.0f, 0.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix5(1.0f, 2.0f, 3.0f, 4.0f, 0.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix6(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 0.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix7(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 0.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix8(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 0.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix9(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 0.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix10(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 0.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix11(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 0.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix12(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 0.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix13(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 0.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix14(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 0.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix15(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 0.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix16(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 0.0f);
    Asura_AMatrix4x4 xMatrix17(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    ASURA_UNITTEST_CHECK(xMatrix0 == xMatrix0);
    ASURA_UNITTEST_CHECK(xMatrix0 == xMatrix17);
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix1));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix2));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix3));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix4));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix5));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix6));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix7));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix8));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix9));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix10));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix11));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix12));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix13));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix14));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix15));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix16));
}
// match: 0x013863A0
void Asura_AMatrix4x4InqualityTest::PerformTest()
{
    Asura_AMatrix4x4 xMatrix0(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix1(0.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix2(1.0f, 0.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix3(1.0f, 2.0f, 0.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix4(1.0f, 2.0f, 3.0f, 0.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix5(1.0f, 2.0f, 3.0f, 4.0f, 0.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix6(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 0.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix7(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 0.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix8(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 0.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix9(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 0.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix10(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 0.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix11(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 0.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix12(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 0.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix13(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 0.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix14(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 0.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix15(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 0.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix16(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 0.0f);
    Asura_AMatrix4x4 xMatrix17(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    ASURA_UNITTEST_CHECK(!(xMatrix0 != xMatrix0));
    ASURA_UNITTEST_CHECK(!(xMatrix0 != xMatrix17));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix1));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix2));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix3));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix4));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix5));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix6));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix7));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix8));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix9));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix10));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix11));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix12));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix13));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix14));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix15));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix16));
}
// match: 0x01388280
void Asura_AMatrix4x4DeterminantTest::PerformTest()
{
    Asura_AMatrix4x4 xMatrix1(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, xMatrix1.Determinant(), 0.0001f);

    Asura_AMatrix4x4 xMatrix2(1.0f, 0.0f, 0.0f, 4.0f, 0.0f, 1.0f, 0.0f, 3.0f, 0.0f, 0.0f, 1.0f, 2.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xMatrix2.Determinant(), 0.0001f);
}
// match: 0x013886C0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AMatrix4x4InverseTest::PerformTest() {
    Asura_AMatrix4x4 xMatrix2(1.0f, 0.0f, 0.0f, 4.0f, 0.0f, 1.0f, 0.0f, 3.0f, 0.0f, 0.0f, 1.0f, 2.0f, 0.0f, 0.0f, 0.0f, 1.0f);

    Asura_AMatrix4x4 xInverse;
    xMatrix2.Invert(xInverse);

    Asura_AMatrix4x4 xExpectedInverse(1.0f, 0.0f, 0.0f, -4.0f, 0.0f, 1.0f, 0.0f, -3.0f, 0.0f, 0.0f, 1.0f, -2.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    ASURA_UNITTEST_CHECK(xInverse == xExpectedInverse);




    xMatrix2 = Asura_AMatrix4x4(7.0f, 0.0f, 3.0f, 4.0f, 0.0f, 1.0f, 0.0f, 3.0f, 4.0f, 2.0f, -2.0f, 2.0f, 0.0f, 5.0f, 0.0f, 1.0f);
    xMatrix2.Invert(xInverse);



    xExpectedInverse = Asura_AMatrix4x4(0.077f, -0.176f, 0.115f, -0.011f, 0.0f, -0.071f, 0.0f, 0.214f, 0.154f, -0.066f, -0.269f, 0.121f, 0.0f, 0.357f, 0.0f, -0.071f);
    ASURA_UNITTEST_CHECK(xInverse.ApproximatelyEquals(xExpectedInverse, 0.001f));

    ASURA_UNITTEST_CHECK((xInverse * xMatrix2).ApproximatelyEquals(Asura_Maths::IdentityAMatrix4x4));
}

// match: 0x01388CC0
void Asura_AMatrix4x4InvertOrthogonalTest::PerformTest()
{
    float fAngle = Asura_Maths::DegToRad(45.0f);
    float fCos = Asura_Maths::Cosine(fAngle);
    float fSin = Asura_Maths::Sine(fAngle);





    Asura_AMatrix4x4 xMat(1.0f, 0.0f, 0.0f, 1.0f, 0.0f, fCos, fSin, 2.0f, 0.0f, -fSin, fCos, 3.0f, 0.0f, 0.0f, 0.0f, 1.0f);

    Asura_AVector4 xInVec(0.1f, 0.2f, 0.3f, 1.0f);

    Asura_AMatrix4x4 xInverseMat;
    xMat.InvertOrthogonal(xInverseMat);

    Asura_AVector4 xOutVec = (xInVec * xMat) * xInverseMat;
    ASURA_UNITTEST_CHECK(xOutVec.ApproximatelyEquals(xInVec));




    Asura_AMatrix4x4 xExpectedInverseMat(1.0f, 0.0f, 0.0f, -1.0f, 0.0f, fCos, -fSin, -(fCos * 2.0f - fSin * 3.0f), 0.0f, fSin, fCos, -(fSin * 2.0f + fCos * 3.0f), 0.0f, 0.0f, 0.0f, 1.0f);
    ASURA_UNITTEST_CHECK(xInverseMat.ApproximatelyEquals(xExpectedInverseMat));

    Asura_AMatrix4x4 xExpectedIdentityMat = xMat * xInverseMat;
    ASURA_UNITTEST_CHECK(xExpectedIdentityMat.ApproximatelyEquals(Asura_Maths::IdentityAMatrix4x4));





    Asura_AMatrix4x4 xMat2(fCos, fSin, 0.0f, 4.0f, -fSin, fCos, 0.0f, 5.0f, 0.0f, 0.0f, 1.0f, 6.0f, 0.0f, 0.0f, 0.0f, 1.0f);


    Asura_AMatrix4x4 xInverseMat2(xMat2);
    xInverseMat2.InvertOrthogonal();


    xOutVec = (xInVec * (xMat * xMat2)) * (xInverseMat2 * xInverseMat);
    ASURA_UNITTEST_CHECK(xOutVec.ApproximatelyEquals(xInVec));




    Asura_AMatrix4x4 xExpectedInverseMat2(fCos, -fSin, 0.0f, -(fCos * 4.0f - fSin * 5.0f), fSin, fCos, 0.0f, -(fSin * 4.0f + fCos * 5.0f), 0.0f, 0.0f, 1.0f, -6.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    ASURA_UNITTEST_CHECK((xInverseMat * xInverseMat2).ApproximatelyEquals(xExpectedInverseMat * xExpectedInverseMat2));

    xExpectedIdentityMat = (xMat * xMat2) * (xInverseMat2 * xInverseMat);
    ASURA_UNITTEST_CHECK(xExpectedIdentityMat.ApproximatelyEquals(Asura_Maths::IdentityAMatrix4x4));
}

// match: 0x01389850
void Asura_AMatrix4x4IdentityTransformTest::PerformTest()
{
    Asura_AVector4 xVec;

    xVec = xVec1234 * Asura_Maths::IdentityAMatrix4x4;
    ASURA_UNITTEST_CHECK(xVec == xVec1234);
}
// match: 0x013899B0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AMatrix4x4TranslationTest::PerformTest() {
    Asura_AMatrix4x4 xTransMat;
    Asura_AVector3 xVec3;
    Asura_AVector4 xVec4;

    xTransMat.Identity();
    xTransMat.SetTranslation(Asura_AVector3(1.0f, 1.0f, 1.0f));
    xVec4 = xVec1111 * xTransMat;
    ASURA_UNITTEST_CHECK(Asura_AVector4(2.0f, 2.0f, 2.0f, 1.0f) == xVec4);

    xVec3 = xTransMat.GetATranslation();
    ASURA_UNITTEST_CHECK(xVec3 == Asura_AVector3(1.0f, 1.0f, 1.0f));

    xTransMat.Identity();
    xTransMat.SetTranslation(Asura_AVector4(1.0f, 1.0f, 1.0f, 1.0f));
    xVec4 = xVec1111 * xTransMat;
    ASURA_UNITTEST_CHECK(Asura_AVector4(2.0f, 2.0f, 2.0f, 1.0f) == xVec4);

    xVec4 = xTransMat.GetA4Translation();
    ASURA_UNITTEST_CHECK(xVec4 == Asura_AVector4(1.0f, 1.0f, 1.0f, 1.0f));
}
// match: 0x0138A100
void Asura_AMatrix4x4RotationTest::PerformTest()
{
    Asura_Matrix_3x3 xRotMat3x3;
    xRotMat3x3.Identity();
    xRotMat3x3.e11 = xRotMat3x3.e22 = -1.0f;

    Asura_AMatrix4x4 xRotMat;
    xRotMat.Identity();
    xRotMat.FromMatrix(xRotMat3x3);
    ASURA_UNITTEST_CHECK(Asura_AVector4(0, -1, 0, 1).ApproximatelyEquals(Asura_AVector4(0, 1, 0, 1) * xRotMat));
}
// match: 0x0138A420
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AMatrix4x4MultiplySequenceTest::PerformTest() {
    Asura_AMatrix4x4 xTransMat;
    xTransMat.Identity();
    xTransMat.SetTranslation(Asura_AVector3(0.0f, 1.0f, 0.0f));
    Asura_AMatrix4x4 xRotMat;
    xRotMat.Identity();
    xRotMat.FromMatrix(Asura_Matrix_3x3(-1.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f));

    Asura_AVector4 xVec(Asura_Maths::ZeroAVector4W1);
    Asura_AMatrix4x4 xMat = xTransMat * xRotMat;
    xVec = xVec * xMat;
    ASURA_UNITTEST_CHECK(Asura_AVector4(0, -1, 0, 1).ApproximatelyEquals(xVec, 1.0e-3f));
}
// match: 0x0138A710
void Asura_AMatrix4x4FromAndToMatrixTest::PerformTest()
{



    Asura_AMatrix4x4 xAMat4(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);

    Asura_Matrix_3x3 xMat3;
    xAMat4.ToMatrix(xMat3);


    ASURA_UNITTEST_CHECK(xMat3 == Asura_Matrix_3x3(1.0f, 2.0f, 3.0f, 5.0f, 6.0f, 7.0f, 9.0f, 10.0f, 11.0f));

    xAMat4.FromMatrix(xMat3);



    ASURA_UNITTEST_CHECK(xAMat4 == Asura_AMatrix4x4(1.0f, 2.0f, 3.0f, 0.0f, 5.0f, 6.0f, 7.0f, 0.0f, 9.0f, 10.0f, 11.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f));
}
// match: 0x0138AB20
void Asura_AMatrix4x4LoadAndStoreTest::PerformTest()
{
    float *pfFloats = static_cast<float *>(Asura_AllocateAlign(19 * sizeof(float), ASURA_ALIGN_16_BYTE, __FILE__, __LINE__, 0));

    Asura_AMatrix4x4 xMatrixFromFloats;


    {
        float afFloats[19] = { 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f, 17.0f, 18.0f, 19.0f };
        memcpy(pfFloats, afFloats, sizeof(afFloats));
    }
    xMatrixFromFloats.Zero();
    xMatrixFromFloats.LoadRowsAligned(pfFloats);
    ASURA_UNITTEST_CHECK(xMat1To16 == xMatrixFromFloats);

    xMatrixFromFloats.Zero();
    xMatrixFromFloats.LoadRowsUnaligned(pfFloats + 3);
    ASURA_UNITTEST_CHECK(xMat4To19 == xMatrixFromFloats);


    memset(pfFloats, 0, 19 * sizeof(float));
    xMat4To19.StoreRowsAligned(pfFloats);
    xMat1To16.StoreRowsUnaligned(pfFloats + 3);
    ASURA_UNITTEST_CHECK(pfFloats[0] == 4.0f);
    ASURA_UNITTEST_CHECK(pfFloats[1] == 5.0f);
    ASURA_UNITTEST_CHECK(pfFloats[2] == 6.0f);
    ASURA_UNITTEST_CHECK(pfFloats[3] == 1.0f);
    ASURA_UNITTEST_CHECK(pfFloats[4] == 2.0f);
    ASURA_UNITTEST_CHECK(pfFloats[5] == 3.0f);
    ASURA_UNITTEST_CHECK(pfFloats[6] == 4.0f);
    ASURA_UNITTEST_CHECK(pfFloats[7] == 5.0f);
    ASURA_UNITTEST_CHECK(pfFloats[8] == 6.0f);
    ASURA_UNITTEST_CHECK(pfFloats[9] == 7.0f);
    ASURA_UNITTEST_CHECK(pfFloats[10] == 8.0f);
    ASURA_UNITTEST_CHECK(pfFloats[11] == 9.0f);
    ASURA_UNITTEST_CHECK(pfFloats[12] == 10.0f);
    ASURA_UNITTEST_CHECK(pfFloats[13] == 11.0f);
    ASURA_UNITTEST_CHECK(pfFloats[14] == 12.0f);
    ASURA_UNITTEST_CHECK(pfFloats[15] == 13.0f);


    {
        float afFloats[19] = { 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f, 17.0f, 18.0f, 19.0f };
        memcpy(pfFloats, afFloats, sizeof(afFloats));
    }
    xMatrixFromFloats.Zero();
    xMatrixFromFloats.LoadColsAligned(pfFloats);
    ASURA_UNITTEST_CHECK(xMat1To16T == xMatrixFromFloats);

    xMatrixFromFloats.Zero();
    xMatrixFromFloats.LoadColsUnaligned(pfFloats + 3);
    ASURA_UNITTEST_CHECK(xMat4To19T == xMatrixFromFloats);


    memset(pfFloats, 0, 19 * sizeof(float));
    xMat4To19T.StoreColsAligned(pfFloats);
    xMat1To16T.StoreColsUnaligned(pfFloats + 3);
    ASURA_UNITTEST_CHECK(pfFloats[0] == 4.0f);
    ASURA_UNITTEST_CHECK(pfFloats[1] == 5.0f);
    ASURA_UNITTEST_CHECK(pfFloats[2] == 6.0f);
    ASURA_UNITTEST_CHECK(pfFloats[3] == 1.0f);
    ASURA_UNITTEST_CHECK(pfFloats[4] == 2.0f);
    ASURA_UNITTEST_CHECK(pfFloats[5] == 3.0f);
    ASURA_UNITTEST_CHECK(pfFloats[6] == 4.0f);
    ASURA_UNITTEST_CHECK(pfFloats[7] == 5.0f);
    ASURA_UNITTEST_CHECK(pfFloats[8] == 6.0f);
    ASURA_UNITTEST_CHECK(pfFloats[9] == 7.0f);
    ASURA_UNITTEST_CHECK(pfFloats[10] == 8.0f);
    ASURA_UNITTEST_CHECK(pfFloats[11] == 9.0f);
    ASURA_UNITTEST_CHECK(pfFloats[12] == 10.0f);
    ASURA_UNITTEST_CHECK(pfFloats[13] == 11.0f);
    ASURA_UNITTEST_CHECK(pfFloats[14] == 12.0f);
    ASURA_UNITTEST_CHECK(pfFloats[15] == 13.0f);


    xMat1To16.StoreRowsAligned(pfFloats);
    xMatrixFromFloats.LoadColsAligned(pfFloats);
    ASURA_UNITTEST_CHECK(xMatrixFromFloats == xMat1To16T);

    xMat4To19.StoreRowsUnaligned(pfFloats + 3);
    xMatrixFromFloats.LoadColsUnaligned(pfFloats + 3);
    ASURA_UNITTEST_CHECK(xMatrixFromFloats == xMat4To19T);


    Asura_DeallocateAlign(pfFloats, __FILE__, __LINE__);
}
// match: 0x0138CF40
void Asura_AMatrix4x4ProjectionTest::PerformTest()
{
    const float fFovY = Asura_Maths::DegToRad(75.0f);
    const float fAspectRatio = 4.0f / 3.0f;
    const float fWidth = 1024.0f;
    const float fHeight = 768.0f;
    const float fNearZ = 1.0f;
    const float fFarZ = 1000.0f;

    Asura_AMatrix4x4 xTestMatrix;


    {
        xTestMatrix.SetPerspectiveForLH(fFovY, fAspectRatio, fNearZ, fFarZ);




        Asura_AMatrix4x4 xPerspMatrix(0.9774f, 0.0f, 0.0f, 0.0f, 0.0f, -1.3032f, 0.0f, 0.0f, 0.0f, 0.0f, 1.001f, -1.001f, 0.0f, 0.0f, 1.0f, 0.0f);






        ASURA_UNITTEST_CHECK(xTestMatrix.ApproximatelyEquals(xPerspMatrix, 0.0001f));
    }


    {
        xTestMatrix.SetOrthographicForLH(fWidth, fHeight, fNearZ, fFarZ);




        Asura_AMatrix4x4 xOrthoMatrix(0.002f, 0.0f, 0.0f, 0.0f, 0.0f, -0.0026f, 0.0f, 0.0f, 0.0f, 0.0f, 0.001f, -0.001f, 0.0f, 0.0f, 0.0f, 1.0f);






        ASURA_UNITTEST_CHECK(xTestMatrix.ApproximatelyEquals(xOrthoMatrix, 0.0001f));
    }
}

// match: 0x0138D400
Asura_AVector4LoadAndStoreTest::Asura_AVector4LoadAndStoreTest() : PARENT("Asura_AVector4: LoadAndStore") {}
// data: 0x01E5C11C
Asura_AVector4LoadAndStoreTest Asura_AVector4LoadAndStoreInstance;

// match: 0x0138D550
Asura_AVector4PlusEqualsTest::Asura_AVector4PlusEqualsTest() : PARENT("Asura_AVector4: PlusEquals") {}
// data: 0x01E5C134
Asura_AVector4PlusEqualsTest Asura_AVector4PlusEqualsInstance;

// match: 0x0138D6A0
Asura_AVector4MinusEqualsTest::Asura_AVector4MinusEqualsTest() : PARENT("Asura_AVector4: MinusEquals") {}
// data: 0x01E5C14C
Asura_AVector4MinusEqualsTest Asura_AVector4MinusEqualsInstance;

// match: 0x0138D7F0
Asura_AVector4TimesEqualsTest::Asura_AVector4TimesEqualsTest() : PARENT("Asura_AVector4: TimesEquals") {}
// data: 0x01E5C164
Asura_AVector4TimesEqualsTest Asura_AVector4TimesEqualsInstance;

// match: 0x0138D940
Asura_AVector4DivideEqualsTest::Asura_AVector4DivideEqualsTest() : PARENT("Asura_AVector4: DivideEquals") {}
// data: 0x01E5C17C
Asura_AVector4DivideEqualsTest Asura_AVector4DivideEqualsInstance;

// match: 0x0138DA90
Asura_AVector4UnaryMinusTest::Asura_AVector4UnaryMinusTest() : PARENT("Asura_AVector4: UnaryMinus") {}
// data: 0x01E5C194
Asura_AVector4UnaryMinusTest Asura_AVector4UnaryMinusInstance;

// match: 0x0138DBE0
Asura_AVector4AdditionTest::Asura_AVector4AdditionTest() : PARENT("Asura_AVector4: Addition") {}
// data: 0x01E5C1AC
Asura_AVector4AdditionTest Asura_AVector4AdditionInstance;

// match: 0x0138DD30
Asura_AVector4SubtractionTest::Asura_AVector4SubtractionTest() : PARENT("Asura_AVector4: Subtraction") {}
// data: 0x01E5C1C4
Asura_AVector4SubtractionTest Asura_AVector4SubtractionInstance;

// match: 0x0138DE80
Asura_AVector4ScalarMultiplicationTest::Asura_AVector4ScalarMultiplicationTest() : PARENT("Asura_AVector4: ScalarMultiplication") {}
// data: 0x01E5C1DC
Asura_AVector4ScalarMultiplicationTest Asura_AVector4ScalarMultiplicationInstance;

// match: 0x0138DFD0
Asura_AVector4ScalarDivisionTest::Asura_AVector4ScalarDivisionTest() : PARENT("Asura_AVector4: ScalarDivision") {}
// data: 0x01E5C1F4
Asura_AVector4ScalarDivisionTest Asura_AVector4ScalarDivisionInstance;

// match: 0x0138E120
Asura_AVector4ScalarProductTest::Asura_AVector4ScalarProductTest() : PARENT("Asura_AVector4: ScalarProduct") {}
// data: 0x01E5C20C
Asura_AVector4ScalarProductTest Asura_AVector4ScalarProductInstance;

// match: 0x0138E270
Asura_AVector4CrossProductTest::Asura_AVector4CrossProductTest() : PARENT("Asura_AVector4: CrossProduct") {}
// data: 0x01E5C224
Asura_AVector4CrossProductTest Asura_AVector4CrossProductInstance;

// match: 0x0138E3C0
Asura_AVector4ApproximateEqualityTest::Asura_AVector4ApproximateEqualityTest() : PARENT("Asura_AVector4: ApproximateEquality") {}
// data: 0x01E5C23C
Asura_AVector4ApproximateEqualityTest Asura_AVector4ApproximateEqualityInstance;

// match: 0x0138E510
Asura_AVector4InequalityTest::Asura_AVector4InequalityTest() : PARENT("Asura_AVector4: Inequality") {}
// data: 0x01E5C254
Asura_AVector4InequalityTest Asura_AVector4InequalityInstance;

// match: 0x0138E660
Asura_AVector4ComponentwiseProductTest::Asura_AVector4ComponentwiseProductTest() : PARENT("Asura_AVector4: ComponentwiseProduct") {}
// data: 0x01E5C26C
Asura_AVector4ComponentwiseProductTest Asura_AVector4ComponentwiseProductInstance;

// match: 0x0138E7B0
Asura_AVector4NormaliseTest::Asura_AVector4NormaliseTest() : PARENT("Asura_AVector4: Normalise") {}
// data: 0x01E5C284
Asura_AVector4NormaliseTest Asura_AVector4NormaliseInstance;

// match: 0x0138E900
Asura_AVector4NormaliseReturningMagnitudeTest::Asura_AVector4NormaliseReturningMagnitudeTest() : PARENT("Asura_AVector4: NormaliseReturningMagnitude") {}
// data: 0x01E5C29C
Asura_AVector4NormaliseReturningMagnitudeTest Asura_AVector4NormaliseReturningMagnitudeInstance;

// match: 0x0138EA50
Asura_AVector4FloorTest::Asura_AVector4FloorTest() : PARENT("Asura_AVector4: Floor") {}
// data: 0x01E5C2B4
Asura_AVector4FloorTest Asura_AVector4FloorInstance;

// match: 0x0138EBA0
Asura_AVector4CeilingTest::Asura_AVector4CeilingTest() : PARENT("Asura_AVector4: Ceiling") {}
// data: 0x01E5C2CC
Asura_AVector4CeilingTest Asura_AVector4CeilingInstance;

// match: 0x0138ECF0
Asura_AVector4MagnitudeTest::Asura_AVector4MagnitudeTest() : PARENT("Asura_AVector4: Magnitude") {}
// data: 0x01E5C2E4
Asura_AVector4MagnitudeTest Asura_AVector4MagnitudeInstance;

// match: 0x0138EE40
Asura_AVector4MagnitudeSquaredTest::Asura_AVector4MagnitudeSquaredTest() : PARENT("Asura_AVector4: MagnitudeSquared") {}
// data: 0x01E5C2FC
Asura_AVector4MagnitudeSquaredTest Asura_AVector4MagnitudeSquaredInstance;

// match: 0x0138EF90
Asura_AVector4GetXYZWTest::Asura_AVector4GetXYZWTest() : PARENT("Asura_AVector4: GetXYZW") {}
// data: 0x01E5C314
Asura_AVector4GetXYZWTest Asura_AVector4GetXYZWInstance;

// match: 0x0138F0E0
Asura_AVector4SetXYZWTest::Asura_AVector4SetXYZWTest() : PARENT("Asura_AVector4: SetXYZW") {}
// data: 0x01E5C32C
Asura_AVector4SetXYZWTest Asura_AVector4SetXYZWInstance;

// match: 0x0138F230
Asura_AVector4GetElementTest::Asura_AVector4GetElementTest() : PARENT("Asura_AVector4: GetElement") {}
// data: 0x01E5C344
Asura_AVector4GetElementTest Asura_AVector4GetElementInstance;

// match: 0x0138F380
Asura_AVector4SetElementTest::Asura_AVector4SetElementTest() : PARENT("Asura_AVector4: SetElement") {}
// data: 0x01E5C35C
Asura_AVector4SetElementTest Asura_AVector4SetElementInstance;

// match: 0x0138F4D0
Asura_AVector4SelectTest::Asura_AVector4SelectTest() : PARENT("Asura_AVector4: Select") {}
// data: 0x01E5C374
Asura_AVector4SelectTest Asura_AVector4SelectInstance;

// match: 0x0138F620
Asura_AVector4ZeroW0Test::Asura_AVector4ZeroW0Test() : PARENT("Asura_AVector4: ZeroW0") {}
// data: 0x01E5C38C
Asura_AVector4ZeroW0Test Asura_AVector4ZeroW0Instance;

// match: 0x0138F770
Asura_AVector4ZeroW1Test::Asura_AVector4ZeroW1Test() : PARENT("Asura_AVector4: ZeroW1") {}
// data: 0x01E5C3A4
Asura_AVector4ZeroW1Test Asura_AVector4ZeroW1Instance;

// match: 0x0138F8C0
Asura_AVector4MinTest::Asura_AVector4MinTest() : PARENT("Asura_AVector4: Min") {}
// data: 0x01E5C3BC
Asura_AVector4MinTest Asura_AVector4MinInstance;

// match: 0x0138FA10
Asura_AVector4MaxTest::Asura_AVector4MaxTest() : PARENT("Asura_AVector4: Max") {}
// data: 0x01E5C3D4
Asura_AVector4MaxTest Asura_AVector4MaxInstance;

// match: 0x0138FB60
Asura_AVector4ConstructorsTest::Asura_AVector4ConstructorsTest() : PARENT("Asura_AVector4: Constructors") {}
// data: 0x01E5C3EC
Asura_AVector4ConstructorsTest Asura_AVector4ConstructorsInstance;

// match: 0x0138FCB0
Asura_AVector4AssignmentTest::Asura_AVector4AssignmentTest() : PARENT("Asura_AVector4: Assignment") {}
// data: 0x01E5C404
Asura_AVector4AssignmentTest Asura_AVector4AssignmentInstance;

// match: 0x0138FE00
Asura_AVector4EqualityTest::Asura_AVector4EqualityTest() : PARENT("Asura_AVector4: Equality") {}
// data: 0x01E5C41C
Asura_AVector4EqualityTest Asura_AVector4EqualityInstance;

// match: 0x0138FF50
Asura_AMatrix4x4ConstructorsTest::Asura_AMatrix4x4ConstructorsTest() : PARENT("Asura_AMatrix4x4: Constructors") {}
// data: 0x01E5C578
Asura_AMatrix4x4ConstructorsTest Asura_AMatrix4x4ConstructorsInstance;

// match: 0x013900A0
Asura_AMatrix4x4UnaryMinusTest::Asura_AMatrix4x4UnaryMinusTest() : PARENT("Asura_AMatrix4x4: UnaryMinus") {}
// data: 0x01E5C590
Asura_AMatrix4x4UnaryMinusTest Asura_AMatrix4x4UnaryMinusInstance;

// match: 0x013901F0
Asura_AMatrix4x4GetElementTest::Asura_AMatrix4x4GetElementTest() : PARENT("Asura_AMatrix4x4: GetElement") {}
// data: 0x01E5C5A8
Asura_AMatrix4x4GetElementTest Asura_AMatrix4x4GetElementInstance;

// match: 0x01390340
Asura_AMatrix4x4SetElementTest::Asura_AMatrix4x4SetElementTest() : PARENT("Asura_AMatrix4x4: SetElement") {}
// data: 0x01E5C5C0
Asura_AMatrix4x4SetElementTest Asura_AMatrix4x4SetElementInstance;

// match: 0x01390490
Asura_AMatrix4x4AssignmentTest::Asura_AMatrix4x4AssignmentTest() : PARENT("Asura_AMatrix4x4: Assignment") {}
// data: 0x01E5C5D8
Asura_AMatrix4x4AssignmentTest Asura_AMatrix4x4AssignmentInstance;

// match: 0x013905E0
Asura_AMatrix4x4GetColumnsTest::Asura_AMatrix4x4GetColumnsTest() : PARENT("Asura_AMatrix4x4: GetColumns") {}
// data: 0x01E5C5F0
Asura_AMatrix4x4GetColumnsTest Asura_AMatrix4x4GetColumnsInstance;

// match: 0x01390730
Asura_AMatrix4x4TransposeTest::Asura_AMatrix4x4TransposeTest() : PARENT("Asura_AMatrix4x4: Transpose") {}
// data: 0x01E5C608
Asura_AMatrix4x4TransposeTest Asura_AMatrix4x4TransposeInstance;

// match: 0x01390880
Asura_AMatrix4x4ApplyMatrixToVectorTest::Asura_AMatrix4x4ApplyMatrixToVectorTest() : PARENT("Asura_AMatrix4x4: ApplyMatrixToVector") {}
// data: 0x01E5C620
Asura_AMatrix4x4ApplyMatrixToVectorTest Asura_AMatrix4x4ApplyMatrixToVectorInstance;

// match: 0x013909D0
Asura_AMatrix4x4ApplyMatrixToVectorArrayTest::Asura_AMatrix4x4ApplyMatrixToVectorArrayTest() : PARENT("Asura_AMatrix4x4: ApplyMatrixToVectorArray") {}
// data: 0x01E5C638
Asura_AMatrix4x4ApplyMatrixToVectorArrayTest Asura_AMatrix4x4ApplyMatrixToVectorArrayInstance;

// match: 0x01390B20
Asura_AMatrix4x4IdentityTest::Asura_AMatrix4x4IdentityTest() : PARENT("Asura_AMatrix4x4: Identity") {}
// data: 0x01E5C650
Asura_AMatrix4x4IdentityTest Asura_AMatrix4x4IdentityInstance;

// match: 0x01390C70
Asura_AMatrix4x4MatrixMultiplyTest::Asura_AMatrix4x4MatrixMultiplyTest() : PARENT("Asura_AMatrix4x4: MatrixMultiply") {}
// data: 0x01E5C668
Asura_AMatrix4x4MatrixMultiplyTest Asura_AMatrix4x4MatrixMultiplyInstance;

// match: 0x01390DC0
Asura_AMatrix4x4ApplyMatrixToMatrixArrayTest::Asura_AMatrix4x4ApplyMatrixToMatrixArrayTest() : PARENT("Asura_AMatrix4x4: ApplyMatrixToMatrixArray") {}
// data: 0x01E5C680
Asura_AMatrix4x4ApplyMatrixToMatrixArrayTest Asura_AMatrix4x4ApplyMatrixToMatrixArrayInstance;

// match: 0x01390F10
Asura_AMatrix4x4ScalingTest::Asura_AMatrix4x4ScalingTest() : PARENT("Asura_AMatrix4x4: Scaling") {}
// data: 0x01E5C698
Asura_AMatrix4x4ScalingTest Asura_AMatrix4x4ScalingInstance;

// match: 0x01391060
Asura_AMatrix4x4ZeroTest::Asura_AMatrix4x4ZeroTest() : PARENT("Asura_AMatrix4x4: Zero") {}
// data: 0x01E5C6B0
Asura_AMatrix4x4ZeroTest Asura_AMatrix4x4ZeroInstance;

// match: 0x013911B0
Asura_AMatrix4x4EqualityTest::Asura_AMatrix4x4EqualityTest() : PARENT("Asura_AMatrix4x4: Equality") {}
// data: 0x01E5C6C8
Asura_AMatrix4x4EqualityTest Asura_AMatrix4x4EqualityInstance;

// match: 0x01391300
Asura_AMatrix4x4InqualityTest::Asura_AMatrix4x4InqualityTest() : PARENT("Asura_AMatrix4x4: Inquality") {}
// data: 0x01E5C6E0
Asura_AMatrix4x4InqualityTest Asura_AMatrix4x4InqualityInstance;

// match: 0x01391450
Asura_AMatrix4x4DeterminantTest::Asura_AMatrix4x4DeterminantTest() : PARENT("Asura_AMatrix4x4: Determinant") {}
// data: 0x01E5C6F8
Asura_AMatrix4x4DeterminantTest Asura_AMatrix4x4DeterminantInstance;

// match: 0x013915A0
Asura_AMatrix4x4InverseTest::Asura_AMatrix4x4InverseTest() : PARENT("Asura_AMatrix4x4: Inverse") {}
// data: 0x01E5C710
Asura_AMatrix4x4InverseTest Asura_AMatrix4x4InverseInstance;

// match: 0x013916F0
Asura_AMatrix4x4InvertOrthogonalTest::Asura_AMatrix4x4InvertOrthogonalTest() : PARENT("Asura_AMatrix4x4: InvertOrthogonal") {}
// data: 0x01E5C728
Asura_AMatrix4x4InvertOrthogonalTest Asura_AMatrix4x4InvertOrthogonalInstance;

// match: 0x01391840
Asura_AMatrix4x4IdentityTransformTest::Asura_AMatrix4x4IdentityTransformTest() : PARENT("Asura_AMatrix4x4: IdentityTransform") {}
// data: 0x01E5C740
Asura_AMatrix4x4IdentityTransformTest Asura_AMatrix4x4IdentityTransformInstance;

// match: 0x01391990
Asura_AMatrix4x4TranslationTest::Asura_AMatrix4x4TranslationTest() : PARENT("Asura_AMatrix4x4: Translation") {}
// data: 0x01E5C758
Asura_AMatrix4x4TranslationTest Asura_AMatrix4x4TranslationInstance;

// match: 0x01391AE0
Asura_AMatrix4x4RotationTest::Asura_AMatrix4x4RotationTest() : PARENT("Asura_AMatrix4x4: Rotation") {}
// data: 0x01E5C770
Asura_AMatrix4x4RotationTest Asura_AMatrix4x4RotationInstance;

// match: 0x01391C30
Asura_AMatrix4x4MultiplySequenceTest::Asura_AMatrix4x4MultiplySequenceTest() : PARENT("Asura_AMatrix4x4: MultiplySequence") {}
// data: 0x01E5C788
Asura_AMatrix4x4MultiplySequenceTest Asura_AMatrix4x4MultiplySequenceInstance;

// match: 0x01391D80
Asura_AMatrix4x4FromAndToMatrixTest::Asura_AMatrix4x4FromAndToMatrixTest() : PARENT("Asura_AMatrix4x4: FromAndToMatrix") {}
// data: 0x01E5C7A0
Asura_AMatrix4x4FromAndToMatrixTest Asura_AMatrix4x4FromAndToMatrixInstance;

// match: 0x01391ED0
Asura_AMatrix4x4LoadAndStoreTest::Asura_AMatrix4x4LoadAndStoreTest() : PARENT("Asura_AMatrix4x4: LoadAndStore") {}
// data: 0x01E5C7B8
Asura_AMatrix4x4LoadAndStoreTest Asura_AMatrix4x4LoadAndStoreInstance;

// match: 0x01392020
Asura_AMatrix4x4ProjectionTest::Asura_AMatrix4x4ProjectionTest() : PARENT("Asura_AMatrix4x4: Projection") {}
// data: 0x01E5C7D0
Asura_AMatrix4x4ProjectionTest Asura_AMatrix4x4ProjectionInstance;
