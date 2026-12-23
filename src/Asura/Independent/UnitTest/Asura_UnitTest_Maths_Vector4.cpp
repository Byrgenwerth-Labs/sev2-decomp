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
ASURA_UNITTEST_TEST(Asura_AVector4, LoadAndStore) // vtable: 0x019B5084 // data: 0x01E5C11C // match: 0x0138D400
{

    float *pfFloats = static_cast<float *>(Asura_AllocateAlign(7 * sizeof(float), ASURA_ALIGN_16_BYTE, __FILE__, __LINE__, 0));

    {
        float afFloats[7] = { 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f };
        memcpy(pfFloats, afFloats, sizeof(afFloats));
    }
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
ASURA_UNITTEST_TEST(Asura_AVector4, PlusEquals) // vtable: 0x019B50B4 // data: 0x01E5C134 // match: 0x0138D550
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
ASURA_UNITTEST_TEST(Asura_AVector4, MinusEquals) // vtable: 0x019B50E0 // data: 0x01E5C14C // match: 0x0138D6A0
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
ASURA_UNITTEST_TEST(Asura_AVector4, TimesEquals) // vtable: 0x019B5110 // data: 0x01E5C164 // match: 0x0138D7F0
{
    Asura_AVector4 xVector(xVec1234);
    xVector *= 2.0f;
    ASURA_UNITTEST_CHECK(xVector == xVec2468);

    xVector = xVec1234;
    xVector *= -1.0f;
    ASURA_UNITTEST_CHECK(xVector == xVecMinus1234);

    xVector = xVec1234;
    xVector *= 0.0f;
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector4W0); }
// match: 0x0136C910
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
ASURA_UNITTEST_TEST(Asura_AVector4, DivideEquals) // vtable: 0x019B5140 // data: 0x01E5C17C // match: 0x0138D940
{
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
ASURA_UNITTEST_TEST(Asura_AVector4, UnaryMinus) // vtable: 0x019B5170 // data: 0x01E5C194 // match: 0x0138DA90
{
    ASURA_UNITTEST_CHECK(-xVec1234 == xVecMinus1234);
}
// match: 0x0136CD40
ASURA_UNITTEST_TEST(Asura_AVector4, Addition) // vtable: 0x019B519C // data: 0x01E5C1AC // match: 0x0138DBE0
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
ASURA_UNITTEST_TEST(Asura_AVector4, Subtraction) // vtable: 0x019B51C8 // data: 0x01E5C1C4 // match: 0x0138DD30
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
ASURA_UNITTEST_TEST(Asura_AVector4, ScalarMultiplication) // vtable: 0x019B51F8 // data: 0x01E5C1DC // match: 0x0138DE80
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
ASURA_UNITTEST_TEST(Asura_AVector4, ScalarDivision) // vtable: 0x019B5230 // data: 0x01E5C1F4 // match: 0x0138DFD0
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
ASURA_UNITTEST_TEST(Asura_AVector4, ScalarProduct) // vtable: 0x019B5264 // data: 0x01E5C20C // match: 0x0138E120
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
ASURA_UNITTEST_TEST(Asura_AVector4, CrossProduct) // vtable: 0x019B5294 // data: 0x01E5C224 // match: 0x0138E270
{
    ASURA_UNITTEST_CHECK(xVec1000.ApproximatelyEquals(xVec0100 ^ xVec0010));
    ASURA_UNITTEST_CHECK(xVec0100.ApproximatelyEquals(xVec0010 ^ xVec1000));
    ASURA_UNITTEST_CHECK(xVec0010.ApproximatelyEquals(xVec1000 ^ xVec0100));
    ASURA_UNITTEST_CHECK((xVec1234 ^ xVec4567) == -(xVec4567 ^ xVec1234));
}
// match: 0x0136FC10
ASURA_UNITTEST_TEST(Asura_AVector4, ApproximateEquality) // vtable: 0x019B52C4 // data: 0x01E5C23C // match: 0x0138E3C0
{
    Asura_AVector4 xVec1(0.1f, 0.2f, 0.3f, 0.4f);
    Asura_AVector4 xVec2(0.1001f, 0.2001f, 0.30001f, 0.40001f);
    Asura_AVector4 xVec3(1.001f, 0.2001f, 0.30001f, 0.40001f);

    ASURA_UNITTEST_CHECK(xVec1.ApproximatelyEquals(xVec2));
    ASURA_UNITTEST_CHECK(!xVec1.ApproximatelyEquals(xVec3));
}
// match: 0x0136FEF0
ASURA_UNITTEST_TEST(Asura_AVector4, Inequality) // vtable: 0x019B52FC // data: 0x01E5C254 // match: 0x0138E510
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
ASURA_UNITTEST_TEST(Asura_AVector4, ComponentwiseProduct) // vtable: 0x019B5328 // data: 0x01E5C26C // match: 0x0138E660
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
ASURA_UNITTEST_TEST(Asura_AVector4, Normalise) // vtable: 0x019B5360 // data: 0x01E5C284 // match: 0x0138E7B0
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
ASURA_UNITTEST_TEST(Asura_AVector4, NormaliseReturningMagnitude) // vtable: 0x019B538C // data: 0x01E5C29C // match: 0x0138E900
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
ASURA_UNITTEST_TEST(Asura_AVector4, Floor) // vtable: 0x019B53CC // data: 0x01E5C2B4 // match: 0x0138EA50
{
    Asura_AVector4 xFloats(-5.8f, 1.0f, 2.3f, 32.58f);
    Asura_AVector4 xInts(-6.0f, 1.0f, 2.0f, 32.0f);
    xFloats.Floor();
    ASURA_UNITTEST_CHECK(xFloats.ApproximatelyEquals( xInts ));
}
// match: 0x013747B0
ASURA_UNITTEST_TEST(Asura_AVector4, Ceiling) // vtable: 0x019B53F4 // data: 0x01E5C2CC // match: 0x0138EBA0
{
    Asura_AVector4 xFloats(-5.8f, 1.0f, 2.3f, 32.58f);
    Asura_AVector4 xInts(-5.0f, 1.0f, 3.0f, 33.0f);
    xFloats.Ceiling();
    ASURA_UNITTEST_CHECK(xFloats.ApproximatelyEquals( xInts ));
}
// match: 0x01374980
ASURA_UNITTEST_TEST(Asura_AVector4, Magnitude) // vtable: 0x019B541C // data: 0x01E5C2E4 // match: 0x0138ECF0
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
ASURA_UNITTEST_TEST(Asura_AVector4, MagnitudeSquared) // vtable: 0x019B5448 // data: 0x01E5C2FC // match: 0x0138EE40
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
ASURA_UNITTEST_TEST(Asura_AVector4, GetXYZW) // vtable: 0x019B547C // data: 0x01E5C314 // match: 0x0138EF90
{
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec1234.GetX(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xVec1234.GetY(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(3.0f, xVec1234.GetZ(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(4.0f, xVec1234.GetW(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(4.0f, xVec4567.GetX(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(5.0f, xVec4567.GetY(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(6.0f, xVec4567.GetZ(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(7.0f, xVec4567.GetW(), 0.0f); }
// match: 0x013762C0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
ASURA_UNITTEST_TEST(Asura_AVector4, SetXYZW) // vtable: 0x019B54A4 // data: 0x01E5C32C // match: 0x0138F0E0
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
ASURA_UNITTEST_TEST(Asura_AVector4, GetElement) // vtable: 0x019B54CC // data: 0x01E5C344 // match: 0x0138F230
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
ASURA_UNITTEST_TEST(Asura_AVector4, SetElement) // vtable: 0x019B54F8 // data: 0x01E5C35C // match: 0x0138F380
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
ASURA_UNITTEST_TEST(Asura_AVector4, Select) // vtable: 0x019B5524 // data: 0x01E5C374 // match: 0x0138F4D0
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
ASURA_UNITTEST_TEST(Asura_AVector4, ZeroW0) // vtable: 0x019B554C // data: 0x01E5C38C // match: 0x0138F620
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
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector4W0); }
// match: 0x0137AC30
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
ASURA_UNITTEST_TEST(Asura_AVector4, ZeroW1) // vtable: 0x019B5574 // data: 0x01E5C3A4 // match: 0x0138F770
{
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
ASURA_UNITTEST_TEST(Asura_AVector4, Min) // vtable: 0x019B559C // data: 0x01E5C3BC // match: 0x0138F8C0
{
    Asura_AVector4 xVector;

    xVector.Min(xVec1234, xVec4567);
    ASURA_UNITTEST_CHECK(xVec1234 == xVector);
    xVector.Min(xVec0002, xVec1234);
    ASURA_UNITTEST_CHECK(Asura_AVector4(0.0f, 0.0f, 0.0f, 2.0f) == xVector);
}
// match: 0x0137BD70
ASURA_UNITTEST_TEST(Asura_AVector4, Max) // vtable: 0x019B55C0 // data: 0x01E5C3D4 // match: 0x0138FA10
{
    Asura_AVector4 xVector;

    xVector.Max(xVec1234, xVec4567);
    ASURA_UNITTEST_CHECK(xVec4567 == xVector);
    xVector.Max(xVec2000, xVec1234);
    ASURA_UNITTEST_CHECK(Asura_AVector4(2.0f, 2.0f, 3.0f, 4.0f) == xVector);
}
// match: 0x0137C490
ASURA_UNITTEST_TEST(Asura_AVector4, Constructors) // vtable: 0x019B55E4 // data: 0x01E5C3EC // match: 0x0138FB60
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
ASURA_UNITTEST_TEST(Asura_AVector4, Assignment) // vtable: 0x019B5614 // data: 0x01E5C404 // match: 0x0138FCB0
{

    Asura_AVector4 xVector4(1.0f, 2.0f, 3.0f, 4.0f);
    Asura_AVector4 xVectorFromVec4(0.0f, 0.0f, 0.0f, 0.0f);
    xVectorFromVec4 = xVector4;
    ASURA_UNITTEST_CHECK(xVec1234 == xVectorFromVec4);
}
// match: 0x0137CCB0
ASURA_UNITTEST_TEST(Asura_AVector4, Equality) // vtable: 0x019B5640 // data: 0x01E5C41C // match: 0x0138FE00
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
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, Constructors) // vtable: 0x019B568C // data: 0x01E5C578 // match: 0x0138FF50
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
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, UnaryMinus) // vtable: 0x019B56C0 // data: 0x01E5C590 // match: 0x013900A0
{
    ASURA_UNITTEST_CHECK(-xMat1To16 == xMatMinus1To16);
}
// match: 0x0137FCC0
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, GetElement) // vtable: 0x019B56F0 // data: 0x01E5C5A8 // match: 0x013901F0
{
    Asura_AMatrix4x4 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);

    ASURA_UNITTEST_CHECK(xMatrix.GetElement(0, 0) == 1.0f);
    ASURA_UNITTEST_CHECK(xMatrix.GetElement(2, 3) == 12.0f);
    ASURA_UNITTEST_CHECK(xMatrix.GetElement(3, 3) == 16.0f);
}

// match: 0x01380040
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, SetElement) // vtable: 0x019B5720 // data: 0x01E5C5C0 // match: 0x01390340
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
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, Assignment) // vtable: 0x019B5750 // data: 0x01E5C5D8 // match: 0x01390490
{
    Asura_AMatrix4x4 xMatrix1to16(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatrix(xMatrix1to16);
    ASURA_UNITTEST_CHECK(xMatrix1to16 == xMatrix);
}
// match: 0x013808A0
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, GetColumns) // vtable: 0x019B5780 // data: 0x01E5C5F0 // match: 0x013905E0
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
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, Transpose) // vtable: 0x019B57B0 // data: 0x01E5C608 // match: 0x01390730
{
    Asura_AMatrix4x4 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AMatrix4x4 xMatT;
    xMatrix.Transpose(xMatT);
    ASURA_UNITTEST_CHECK(Asura_AMatrix4x4(1.0f, 5.0f, 9.0f, 13.0f, 2.0f, 6.0f, 10.0f, 14.0f, 3.0f, 7.0f, 11.0f, 15.0f, 4.0f, 8.0f, 12.0f, 16.0f) == xMatT);
    xMatrix.Transpose();
    ASURA_UNITTEST_CHECK(Asura_AMatrix4x4(1.0f, 5.0f, 9.0f, 13.0f, 2.0f, 6.0f, 10.0f, 14.0f, 3.0f, 7.0f, 11.0f, 15.0f, 4.0f, 8.0f, 12.0f, 16.0f) == xMatrix);
}
// match: 0x013817F0
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, ApplyMatrixToVector) // vtable: 0x019B57E0 // data: 0x01E5C620 // match: 0x01390880
{
    Asura_AMatrix4x4 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    Asura_AVector4 xVec = xVec1111 * xMatrix;
    ASURA_UNITTEST_CHECK(xVec.ApproximatelyEquals(Asura_AVector4(10.0f, 26.0f, 42.0f, 58.0f)));
}
// match: 0x01381A70
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, ApplyMatrixToVectorArray) // vtable: 0x019B581C // data: 0x01E5C638 // match: 0x013909D0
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
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, Identity) // vtable: 0x019B585C // data: 0x01E5C650 // match: 0x01390B20
{
    Asura_AMatrix4x4 xMatrix(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    Asura_AMatrix4x4 xMatrix2;
    xMatrix2.Identity();
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityAMatrix4x4 == xMatrix);
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityAMatrix4x4 == xMatrix2);
}
// match: 0x01382250
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, MatrixMultiply) // vtable: 0x019B5888 // data: 0x01E5C668 // match: 0x01390C70
{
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
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, ApplyMatrixToMatrixArray) // vtable: 0x019B58BC // data: 0x01E5C680 // match: 0x01390DC0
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
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, Scaling) // vtable: 0x019B58FC // data: 0x01E5C698 // match: 0x01390F10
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
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, Zero) // vtable: 0x019B5928 // data: 0x01E5C6B0 // match: 0x01391060
{
    Asura_AMatrix4x4 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    xMatrix.Zero();
    for (unsigned int u = 0; u < 16; ++u)
    {
        ASURA_UNITTEST_CHECK_EQUAL(0.0f, xMatrix.GetElement(u / 4, u % 4));
    }
}
// match: 0x01384680
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, Equality) // vtable: 0x019B5950 // data: 0x01E5C6C8 // match: 0x013911B0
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
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, Inquality) // vtable: 0x019B597C // data: 0x01E5C6E0 // match: 0x01391300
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
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, Determinant) // vtable: 0x019B59AC // data: 0x01E5C6F8 // match: 0x01391450
{
    Asura_AMatrix4x4 xMatrix1(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, xMatrix1.Determinant(), 0.0001f);

    Asura_AMatrix4x4 xMatrix2(1.0f, 0.0f, 0.0f, 4.0f, 0.0f, 1.0f, 0.0f, 3.0f, 0.0f, 0.0f, 1.0f, 2.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xMatrix2.Determinant(), 0.0001f); }
// match: 0x013886C0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, Inverse) // vtable: 0x019B59DC // data: 0x01E5C710 // match: 0x013915A0
{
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
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, InvertOrthogonal) // vtable: 0x019B5A08 // data: 0x01E5C728 // match: 0x013916F0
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
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, IdentityTransform) // vtable: 0x019B5A40 // data: 0x01E5C740 // match: 0x01391840
{
    Asura_AVector4 xVec;

    xVec = xVec1234 * Asura_Maths::IdentityAMatrix4x4;
    ASURA_UNITTEST_CHECK(xVec == xVec1234);
}
// match: 0x013899B0
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, Translation) // vtable: 0x019B5A78 // data: 0x01E5C758 // match: 0x01391990
{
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
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, Rotation) // vtable: 0x019B5AA8 // data: 0x01E5C770 // match: 0x01391AE0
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
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, MultiplySequence) // vtable: 0x019B5AD4 // data: 0x01E5C788 // match: 0x01391C30
{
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
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, FromAndToMatrix) // vtable: 0x019B5B0C // data: 0x01E5C7A0 // match: 0x01391D80
{



    Asura_AMatrix4x4 xAMat4(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);

    Asura_Matrix_3x3 xMat3;
    xAMat4.ToMatrix(xMat3);


    ASURA_UNITTEST_CHECK(xMat3 == Asura_Matrix_3x3(1.0f, 2.0f, 3.0f, 5.0f, 6.0f, 7.0f, 9.0f, 10.0f, 11.0f));

    xAMat4.FromMatrix(xMat3);



    ASURA_UNITTEST_CHECK(xAMat4 == Asura_AMatrix4x4(1.0f, 2.0f, 3.0f, 0.0f, 5.0f, 6.0f, 7.0f, 0.0f, 9.0f, 10.0f, 11.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f));
}
// match: 0x0138AB20
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, LoadAndStore) // vtable: 0x019B5B40 // data: 0x01E5C7B8 // match: 0x01391ED0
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
ASURA_UNITTEST_TEST(Asura_AMatrix4x4, Projection) // vtable: 0x019B5B74 // data: 0x01E5C7D0 // match: 0x01392020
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
