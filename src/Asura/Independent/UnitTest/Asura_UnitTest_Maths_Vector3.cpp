#include "UnitTest/Asura_UnitTest.h"
#include "Core/Maths/Asura_CompressedVector.h"

// data: 0x01E5B900
bool evilg_Asura_UnitTest_Maths_Vector3;



// data: 0x01E5B910
static Asura_AVector3 xVec123(1.0f, 2.0f, 3.0f);
// data: 0x01E5B920
static Asura_AVector3 xVec456(4.0f, 5.0f, 6.0f);
// data: 0x01E5B930
static Asura_AVector3 xVec789(7.0f, 8.0f, 9.0f);
// data: 0x01E5B940
static Asura_AVector3 xVec246(2.0f, 4.0f, 6.0f);
// data: 0x01E5B950
static Asura_AVector3 xVec100(1.0f, 0.0f, 0.0f);
// data: 0x01E5B960
static Asura_AVector3 xVec010(0.0f, 1.0f, 0.0f);
// data: 0x01E5B970
static Asura_AVector3 xVec001(0.0f, 0.0f, 1.0f);
// data: 0x01E5B980
static Asura_AVector3 xVec200(2.0f, 0.0f, 0.0f);
// data: 0x01E5B990
static Asura_AVector3 xVec020(0.0f, 2.0f, 0.0f);
// data: 0x01E5B9A0
static Asura_AVector3 xVec002(0.0f, 0.0f, 2.0f);
// data: 0x01E5B9B0
static Asura_AVector3 xVec111(1.0f, 1.0f, 1.0f);
// data: 0x01E5B9C0
static Asura_AVector3 xVec222(2.0f, 2.0f, 2.0f);
// data: 0x01E5B9D0
static Asura_AVector3 xVec333(3.0f, 3.0f, 3.0f);
// data: 0x01E5B9E0
static Asura_AVector3 xVecMinus111(-1.0f, -1.0f, -1.0f);
// data: 0x01E5B9F0
static Asura_AVector3 xVecMinus123(-1.0f, -2.0f, -3.0f);
// data: 0x01E5BA00
static Asura_AMatrix3x3 xMatrix1to9(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
// data: 0x01E5BA30
static Asura_AMatrix3x3 xMatrix9to1(9.0f, 8.0f, 7.0f, 6.0f, 5.0f, 4.0f, 3.0f, 2.0f, 1.0f);






// match: 0x01351CB0
void Asura_AVector3ConstructorsTest::PerformTest()
{

    Asura_AVector3 xVectorFromOtherVec(xVec123);
    ASURA_UNITTEST_CHECK(xVec123 == xVectorFromOtherVec);


    Asura_AVector3 xVectorFrom3Floats(1.0f, 2.0f, 3.0f);
    ASURA_UNITTEST_CHECK(xVec123 == xVectorFrom3Floats);


    Asura_Vector_3 xVec3(1.0f, 2.0f, 3.0f);
    Asura_AVector3 xVectorFromVec3(xVec3);
    ASURA_UNITTEST_CHECK(xVec123 == xVectorFromVec3);
}

// match: 0x01352050
void Asura_AVector3AssignmentTest::PerformTest() {

    Asura_Vector_3 xVector3(1.0f, 2.0f, 3.0f);
    Asura_AVector3 xVectorFromOtherVec(0.0f, 0.0f, 0.0f);
    xVectorFromOtherVec = xVector3;
    ASURA_UNITTEST_CHECK(xVec123 == xVectorFromOtherVec);


    Asura_AVector3 xVector4(1.0f, 2.0f, 3.0f);
    Asura_AVector3 xVectorFromVec4(0.0f, 0.0f, 0.0f);
    xVectorFromVec4 = xVector4;
    ASURA_UNITTEST_CHECK(xVec123 == xVectorFromVec4);
}
// match: 0x01352360
void Asura_AVector3LoadAndStoreTest::PerformTest()
{

    float *pfFloats = static_cast<float *>(Asura_AllocateAlign(sizeof(float) * 6, ASURA_ALIGN_16_BYTE, __FILE__, __LINE__, 0));

    {
        float afFloats[6] = { 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f };
        memcpy(pfFloats, afFloats, sizeof(afFloats));
    }
    Asura_AVector3 xVectorFromFloats;

    xVectorFromFloats.Zero();
    xVectorFromFloats.LoadAligned(pfFloats);
    ASURA_UNITTEST_CHECK(xVec123 == xVectorFromFloats);

    xVectorFromFloats.Zero();
    xVectorFromFloats.LoadUnaligned(pfFloats + 3);
    ASURA_UNITTEST_CHECK(xVec456 == xVectorFromFloats);


    memset(pfFloats, 0, sizeof(float) * 6);
    xVec456.StoreAligned(pfFloats);
    xVec123.StoreUnaligned(pfFloats + 3);
    ASURA_UNITTEST_CHECK(pfFloats[0] == 4.0f);
    ASURA_UNITTEST_CHECK(pfFloats[1] == 5.0f);
    ASURA_UNITTEST_CHECK(pfFloats[2] == 6.0f);
    ASURA_UNITTEST_CHECK(pfFloats[3] == 1.0f);
    ASURA_UNITTEST_CHECK(pfFloats[4] == 2.0f);
    ASURA_UNITTEST_CHECK(pfFloats[5] == 3.0f);

    Asura_DeallocateAlign(pfFloats, __FILE__, __LINE__);


    Asura_HalfFloat axHalves[6];
    xVec456.StoreAlignedHalf(axHalves);
    xVec123.StoreAlignedHalf(axHalves + 3);
    ASURA_UNITTEST_CHECK(axHalves[0] == 4.0f);
    ASURA_UNITTEST_CHECK(axHalves[1] == 5.0f);
    ASURA_UNITTEST_CHECK(axHalves[2] == 6.0f);
    ASURA_UNITTEST_CHECK(axHalves[3] == 1.0f);
    ASURA_UNITTEST_CHECK(axHalves[4] == 2.0f);
    ASURA_UNITTEST_CHECK(axHalves[5] == 3.0f);
}
// match: 0x01352F90
void Asura_AVector3PlusEqualsTest::PerformTest()
{
    Asura_AVector3 xVector;
    xVector.Zero();
    xVector += xVec100;
    ASURA_UNITTEST_CHECK(xVector == xVec100);
    xVector += xVec010;
    xVector += xVec001;
    ASURA_UNITTEST_CHECK(xVector == xVec111);
    xVector = xVec123;
    xVector += xVecMinus123;
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector3);
}

// match: 0x01353290
void Asura_AVector3MinusEqualsTest::PerformTest() {
    Asura_AVector3 xVector;
    xVector.Zero();
    xVector -= xVec100;
    xVector -= xVec010;
    xVector -= xVec001;
    ASURA_UNITTEST_CHECK(xVector == xVecMinus111);

    xVector = xVec123;
    xVector -= xVec123;
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector3);
}
// match: 0x013534E0
void Asura_AVector3TimesEqualsTest::PerformTest()
{
    Asura_AVector3 xVector(xVec123);
    xVector *= 2.0f;
    ASURA_UNITTEST_CHECK(xVector == xVec246);

    xVector = xVec123;
    xVector *= -1.0f;
    ASURA_UNITTEST_CHECK(xVector == xVecMinus123);

    xVector = xVec123;
    xVector *= 0.0f;
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector3);
}

// match: 0x01353800
void Asura_AVector3DivideEqualsTest::PerformTest() {
    Asura_AVector3 xVector(xVec246);
    xVector /= 2.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec123));

    xVector = xVec123;
    xVector /= -1.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals( xVecMinus123 ));

    xVector = xVec123;
    xVector /= 1.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals( xVec123 ));
}
// match: 0x01353B50
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AVector3UnaryMinusTest::PerformTest() {
    ASURA_UNITTEST_CHECK(-xVec123 == xVecMinus123);
}
// match: 0x01353C60
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AVector3AdditionTest::PerformTest() {
    Asura_AVector3 xVector;
    xVector = xVec123 + xVec123;
    ASURA_UNITTEST_CHECK(xVector == xVec246);

    xVector = xVec123 + xVecMinus123;
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector3);

    xVector = xVec123 + Asura_Maths::ZeroAVector3;
    ASURA_UNITTEST_CHECK(xVector == xVec123);

    xVector = xVec100 + xVec010 + xVec001;
    ASURA_UNITTEST_CHECK(xVector == xVec111);
}
// match: 0x01354070
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AVector3SubtractionTest::PerformTest() {
    Asura_AVector3 xVector;
    xVector = Asura_Maths::ZeroAVector3 - xVec100 - xVec010 - xVec001;
    ASURA_UNITTEST_CHECK(xVector == xVecMinus111);

    xVector = xVec123 - xVec123;
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector3);

    xVector = xVec123 - xVecMinus123;
    ASURA_UNITTEST_CHECK(xVector == xVec246);
}

// match: 0x013543C0
void Asura_AVector3ScalarMultiplicationTest::PerformTest() {
    Asura_AVector3 xVector;
    xVector = xVec123 * 2.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec246));

    xVector = xVec123 * -1.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVecMinus123));

    xVector = xVec123 * 0.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(Asura_Maths::ZeroAVector3));
}

// match: 0x01354710
void Asura_AVector3ScalarDivisionTest::PerformTest() {
    Asura_AVector3 xVector;
    xVector = xVec246 / 2.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec123));

    xVector = xVec123 / -1.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVecMinus123));

    xVector = xVec123 / 1.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec123));
}

// match: 0x01354A60
void Asura_AVector3DotProductTest::PerformTest() {
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, xVec001 * xVec100, 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, xVec010 * xVec100, 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, xVec100 * xVec010, 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec100 * xVec100, 0.0f);

    Asura_AVector3 xVector(xVec456);
    xVector.Normalise();
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVector * xVector, 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(6.0f, xVec123 * xVec111, 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec123 * xVec100, 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xVec123 * xVec010, 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(3.0f, xVec123 * xVec001, 0.000001f);
}
// match: 0x01355570
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AVector3CrossProductTest::PerformTest() {
    ASURA_UNITTEST_CHECK(xVec100.ApproximatelyEquals(xVec010 ^ xVec001));
    ASURA_UNITTEST_CHECK(xVec010.ApproximatelyEquals(xVec001 ^ xVec100));
    ASURA_UNITTEST_CHECK(xVec001.ApproximatelyEquals(xVec100 ^ xVec010));
    ASURA_UNITTEST_CHECK((xVec123 ^ xVec456) == -(xVec456 ^ xVec123));
}

// match: 0x01355930
void Asura_AVector3EqualityTest::PerformTest() {
    ASURA_UNITTEST_CHECK(xVec100 == xVec100);
    ASURA_UNITTEST_CHECK(xVec010 == xVec010);
    ASURA_UNITTEST_CHECK(xVec001 == xVec001);
    ASURA_UNITTEST_CHECK(!(xVec001 == xVec123));
    ASURA_UNITTEST_CHECK(xVecMinus123 == xVecMinus123);
    ASURA_UNITTEST_CHECK(!(xVec123 == xVecMinus123));
}
// match: 0x01355DA0
void Asura_AVector3ApproximateEqualityTest::PerformTest()
{
    Asura_AVector3 xVec1(0.1f, 0.2f, 0.3f);
    Asura_AVector3 xVec2(0.1001f, 0.2001f, 0.30001f);
    Asura_AVector3 xVec3(1.001f, 0.2001f, 0.30001f);

    ASURA_UNITTEST_CHECK(xVec1.ApproximatelyEquals(xVec2));
    ASURA_UNITTEST_CHECK(!xVec1.ApproximatelyEquals(xVec3));
}
// match: 0x01356060
void Asura_AVector3InequalityTest::PerformTest()
{
    ASURA_UNITTEST_CHECK(!(xVec100 != xVec100));
    ASURA_UNITTEST_CHECK(!(xVec010 != xVec010));
    ASURA_UNITTEST_CHECK(!(xVec001 != xVec001));
    ASURA_UNITTEST_CHECK(xVec001 != xVec123);
    ASURA_UNITTEST_CHECK(!(xVecMinus123 != xVecMinus123));
    ASURA_UNITTEST_CHECK(xVec123 != xVecMinus123);
}

// match: 0x013564D0
void Asura_AVector3ComparisonsTest::PerformTest() {

    ASURA_UNITTEST_CHECK((xVec100 <= xVec100));
    ASURA_UNITTEST_CHECK((xVec010 <= xVec010));
    ASURA_UNITTEST_CHECK((xVec001 <= xVec001));
    ASURA_UNITTEST_CHECK((xVec123 <= xVec123));
    ASURA_UNITTEST_CHECK((xVec100 >= xVec100));
    ASURA_UNITTEST_CHECK((xVec010 >= xVec010));
    ASURA_UNITTEST_CHECK((xVec001 >= xVec001));
    ASURA_UNITTEST_CHECK((xVec123 >= xVec123));


    ASURA_UNITTEST_CHECK((xVec001 < xVec123));
    ASURA_UNITTEST_CHECK((xVec123 < xVec456));
    ASURA_UNITTEST_CHECK((xVec111 <= xVec123));
    ASURA_UNITTEST_CHECK(!(xVec111 < xVec123));
    ASURA_UNITTEST_CHECK((xVecMinus123 < xVec123));
    ASURA_UNITTEST_CHECK((xVecMinus123 <= xVec123));

    ASURA_UNITTEST_CHECK(!(xVec123 < xVec001));
    ASURA_UNITTEST_CHECK(!(xVec456 < xVec123));
    ASURA_UNITTEST_CHECK(!(xVec123 <= xVec111));
    ASURA_UNITTEST_CHECK(!(xVec123 < xVec111));
    ASURA_UNITTEST_CHECK(!(xVec123 < xVecMinus123));
    ASURA_UNITTEST_CHECK(!(xVec123 <= xVecMinus123));


    ASURA_UNITTEST_CHECK(!(xVec001 > xVec123));
    ASURA_UNITTEST_CHECK(!(xVec123 > xVec456));
    ASURA_UNITTEST_CHECK(!(xVec111 >= xVec123));
    ASURA_UNITTEST_CHECK(!(xVec111 > xVec123));
    ASURA_UNITTEST_CHECK(!(xVecMinus123 > xVec123));
    ASURA_UNITTEST_CHECK(!(xVecMinus123 >= xVec123));

    ASURA_UNITTEST_CHECK((xVec123 >= xVec001));
    ASURA_UNITTEST_CHECK((xVec456 > xVec123));
    ASURA_UNITTEST_CHECK((xVec123 >= xVec111));
    ASURA_UNITTEST_CHECK((xVec123 >= xVec111));
    ASURA_UNITTEST_CHECK((xVec123 > xVecMinus123));
    ASURA_UNITTEST_CHECK((xVec123 >= xVecMinus123));
}










// match: 0x01357B50
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AVector3VectorTimesEqualsTest::PerformTest()
{
    Asura_AVector3 xTemp;
    xTemp = xVec100;
    xTemp *= xVec100;
    ASURA_UNITTEST_CHECK(xTemp == xVec100);

    xTemp = xVec010;
    xTemp *= xVec010;
    ASURA_UNITTEST_CHECK(xTemp == xVec010);

    xTemp = xVec001;
    xTemp *= xVec001;
    ASURA_UNITTEST_CHECK(xTemp == xVec001);

    xTemp = xVec123;
    xTemp *= xVec001;
    ASURA_UNITTEST_CHECK(Asura_AVector3(0.0f, 0.0f, 3.0f) == xTemp);

    xTemp = xVec123;
    xTemp *= xVec010;
    ASURA_UNITTEST_CHECK(Asura_AVector3(0.0f, 2.0f, 0.0f) == xTemp);

    xTemp = xVec123;
    xTemp *= xVec100;
    ASURA_UNITTEST_CHECK(Asura_AVector3(1.0f, 0.0f, 0.0f) == xTemp);
}
// match: 0x01358130
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AVector3NormaliseTest::PerformTest() {
    Asura_AVector3 xVector(xVec001);
    xVector.Normalise();
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec001));
    xVector = xVec010;
    xVector.Normalise();
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec010));
    xVector = xVec100;
    xVector.Normalise();
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec100));

    xVector = Asura_AVector3(2.0f, 0.0f, 0.0f);
    xVector.Normalise();
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec100));
    xVector = Asura_AVector3(0.0f, 2.0f, 0.0f);
    xVector.Normalise();
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec010));
    xVector = Asura_AVector3(0.0f, 0.0f, 2.0f);
    xVector.Normalise();
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec001));

    xVector = xVec456;
    xVector.Normalise();
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVector.Magnitude(), 0.001f);



    xVector = Asura_AVector3(1.0f, 2.0f, 3.0f);
    xVector.Normalise();
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVector.MagnitudeSquared(), 0.000001f);
}
// match: 0x013589D0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AVector3NormaliseReturningMagnitudeTest::PerformTest() {
    Asura_AVector3 xVector(xVec001);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVector.NormaliseReturningMagnitude(), 0.001f);
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec001));
    xVector = xVec010;
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVector.NormaliseReturningMagnitude(), 0.001f);
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec010));
    xVector = xVec100;
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVector.NormaliseReturningMagnitude(), 0.001f);
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec100));

    xVector = Asura_AVector3(2.0f, 0.0f, 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xVector.NormaliseReturningMagnitude(), 0.001f);
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec100));
    xVector = Asura_AVector3(0.0f, 2.0f, 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xVector.NormaliseReturningMagnitude(), 0.001f);
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec010));
    xVector = Asura_AVector3(0.0f, 0.0f, 2.0f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xVector.NormaliseReturningMagnitude(), 0.001f);
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec001));

    xVector = xVec456;
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Sqrt(77.0f), xVector.NormaliseReturningMagnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVector.Magnitude(), 0.001f);

    xVector.Zero();
    Asura_AVector3 xVecZero(xVector);
    ASURA_UNITTEST_CHECK(xVector.NormaliseReturningMagnitude() == 0.0f);
    ASURA_UNITTEST_CHECK(xVector == xVecZero);
    ASURA_UNITTEST_CHECK((xVector + xVec123) == xVec123);
}
// match: 0x01359BD0
void Asura_AVector3FloorTest::PerformTest()
{
    Asura_AVector3 xFloats(-5.8f, 1.0f, 2.3f);
    Asura_AVector3 xInts(-6.0f, 1.0f, 2.0f);
    xFloats.Floor();
    ASURA_UNITTEST_CHECK(xFloats.ApproximatelyEquals( xInts ));
}
// match: 0x01359D90
void Asura_AVector3CeilingTest::PerformTest()
{
    Asura_AVector3 xFloats(-5.8f, 1.0f, 2.3f);
    Asura_AVector3 xInts(-5.0f, 1.0f, 3.0f);
    xFloats.Ceiling();
    ASURA_UNITTEST_CHECK(xFloats.ApproximatelyEquals( xInts ));
}

// match: 0x01359F50
void Asura_AVector3MagnitudeTest::PerformTest() {
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec001.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec010.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec100.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Sqrt(3.0f), xVec111.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Sqrt(56.0f), xVec246.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Sqrt(14.0f), xVec123.Magnitude(), 0.001f);
}
// match: 0x0135A650
void Asura_AVector3MagnitudeSquaredTest::PerformTest()
{
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec001.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec010.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec100.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(3.0f, xVec111.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(56.0f, xVec246.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(14.0f, xVec123.MagnitudeSquared(), 0.001f);
}

// match: 0x0135AD30
void Asura_AVector3ZeroTest::PerformTest() {
    Asura_AVector3 xVector(xVec001);
    xVector.Zero();
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector3);
    xVector = xVec010;
    xVector.Zero();
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector3);
    xVector = xVec100;
    xVector.Zero();
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector3);
    xVector = xVec456;
    xVector.Zero();
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroAVector3);
}
// match: 0x0135B100
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AVector3GetXYZTest::PerformTest() {
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec123.GetX(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xVec123.GetY(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(3.0f, xVec123.GetZ(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(4.0f, xVec456.GetX(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(5.0f, xVec456.GetY(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(6.0f, xVec456.GetZ(), 0.0f);
}
// match: 0x0135B7C0
void Asura_AVector3SetXYZTest::PerformTest()
{
    Asura_AVector3 xVec4;

    xVec4.Zero();
    xVec4.SetX(1.0f);
    ASURA_UNITTEST_CHECK(xVec4 == xVec100);

    xVec4.Zero();
    xVec4.SetY(1.0f);
    ASURA_UNITTEST_CHECK(xVec4 == xVec010);

    xVec4.Zero();
    xVec4.SetZ(1.0f);
    ASURA_UNITTEST_CHECK(xVec4 == xVec001);

    xVec4.Zero();
    xVec4.SetX(4.0f);
    xVec4.SetY(5.0f);
    xVec4.SetZ(6.0f);
    ASURA_UNITTEST_CHECK(xVec4 == xVec456);
}
// match: 0x0135BBB0
void Asura_AVector3GetElementTest::PerformTest()
{
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec123.GetElement(0u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xVec123.GetElement(1u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(3.0f, xVec123.GetElement(2u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(4.0f, xVec456.GetElement(0u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(5.0f, xVec456.GetElement(1u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(6.0f, xVec456.GetElement(2u), 0.0f);
}
// match: 0x0135C7A0
void Asura_AVector3SetElementTest::PerformTest()
{
    Asura_AVector3 xVec4;

    xVec4.Zero();
    xVec4.SetElement(0u, 1.0f);
    ASURA_UNITTEST_CHECK(xVec4 == xVec100);

    xVec4.Zero();
    xVec4.SetElement(1u, 1.0f);
    ASURA_UNITTEST_CHECK(xVec4 == xVec010);

    xVec4.Zero();
    xVec4.SetElement(2u, 1.0f);
    ASURA_UNITTEST_CHECK(xVec4 == xVec001);

    xVec4.Zero();
    xVec4.SetElement(0u, 4.0f);
    xVec4.SetElement(1u, 5.0f);
    xVec4.SetElement(2u, 6.0f);
    ASURA_UNITTEST_CHECK(xVec4 == xVec456);
}
// match: 0x0135CF50
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AVector3SelectTest::PerformTest() {
    Asura_AVector3 xTemp;


    xTemp.SelectEQ(xVec123, xVec123, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(xVec456 == xTemp);
    xTemp.SelectEQ(xVec123, xVec111, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(Asura_AVector3(4.0f, 8.0f, 9.0f) == xTemp);
    xTemp.SelectEQ(xVec123, xVec222, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(Asura_AVector3(7.0f, 5.0f, 9.0f) == xTemp);
    xTemp.SelectEQ(xVec123, xVec333, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(Asura_AVector3(7.0f, 8.0f, 6.0f) == xTemp);


    xTemp.SelectNE(xVec123, xVec123, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(xVec789 == xTemp);
    xTemp.SelectNE(xVec123, xVec111, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(Asura_AVector3(7.0f, 5.0f, 6.0f) == xTemp);
    xTemp.SelectNE(xVec123, xVec222, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(Asura_AVector3(4.0f, 8.0f, 6.0f) == xTemp);
    xTemp.SelectNE(xVec123, xVec333, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(Asura_AVector3(4.0f, 5.0f, 9.0f) == xTemp);


    xTemp.SelectLT(xVec123, xVec123, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(xVec789 == xTemp);
    xTemp.SelectLT(xVec456, xVec123, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(xVec789 == xTemp);
    xTemp.SelectLT(xVec123, xVec456, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(xVec456 == xTemp);
    xTemp.SelectLT(xVec001, xVec111, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(Asura_AVector3(4.0f, 5.0f, 9.0f) == xTemp);
    xTemp.SelectLT(xVec010, xVec111, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(Asura_AVector3(4.0f, 8.0f, 6.0f) == xTemp);
    xTemp.SelectLT(xVec100, xVec111, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(Asura_AVector3(7.0f, 5.0f, 6.0f) == xTemp);


    xTemp.SelectLE(xVec123, xVec123, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(xVec456 == xTemp);
    xTemp.SelectLE(xVec456, xVec123, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(xVec789 == xTemp);
    xTemp.SelectLE(xVec123, xVec456, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(xVec456 == xTemp);
    xTemp.SelectLE(xVec002, xVec111, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(Asura_AVector3(4.0f, 5.0f, 9.0f) == xTemp);
    xTemp.SelectLE(xVec020, xVec111, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(Asura_AVector3(4.0f, 8.0f, 6.0f) == xTemp);
    xTemp.SelectLE(xVec200, xVec111, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(Asura_AVector3(7.0f, 5.0f, 6.0f) == xTemp);


    xTemp.SelectGT(xVec123, xVec123, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(xVec789 == xTemp);
    xTemp.SelectGT(xVec123, xVec456, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(xVec789 == xTemp);
    xTemp.SelectGT(xVec456, xVec123, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(xVec456 == xTemp);
    xTemp.SelectGT(xVec111, xVec001, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(Asura_AVector3(4.0f, 5.0f, 9.0f) == xTemp);
    xTemp.SelectGT(xVec111, xVec010, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(Asura_AVector3(4.0f, 8.0f, 6.0f) == xTemp);
    xTemp.SelectGT(xVec111, xVec100, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(Asura_AVector3(7.0f, 5.0f, 6.0f) == xTemp);


    xTemp.SelectGE(xVec123, xVec123, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(xVec456 == xTemp);
    xTemp.SelectGE(xVec123, xVec456, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(xVec789 == xTemp);
    xTemp.SelectGE(xVec456, xVec123, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(xVec456 == xTemp);
    xTemp.SelectGE(xVec111, xVec002, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(Asura_AVector3(4.0f, 5.0f, 9.0f) == xTemp);
    xTemp.SelectGE(xVec111, xVec020, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(Asura_AVector3(4.0f, 8.0f, 6.0f) == xTemp);
    xTemp.SelectGE(xVec111, xVec200, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(Asura_AVector3(7.0f, 5.0f, 6.0f) == xTemp);
}
// match: 0x0135F760
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AMatrix3x3ConstructorsTest::PerformTest()
{

    Asura_AMatrix3x3 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    ASURA_UNITTEST_CHECK(1.0f == xMatrix.GetElement(0,0));
    ASURA_UNITTEST_CHECK(2.0f == xMatrix.GetElement(0,1));
    ASURA_UNITTEST_CHECK(3.0f == xMatrix.GetElement(0,2));
    ASURA_UNITTEST_CHECK(4.0f == xMatrix.GetElement(1,0));
    ASURA_UNITTEST_CHECK(5.0f == xMatrix.GetElement(1,1));
    ASURA_UNITTEST_CHECK(6.0f == xMatrix.GetElement(1,2));
    ASURA_UNITTEST_CHECK(7.0f == xMatrix.GetElement(2,0));
    ASURA_UNITTEST_CHECK(8.0f == xMatrix.GetElement(2,1));
    ASURA_UNITTEST_CHECK(9.0f == xMatrix.GetElement(2,2));


    Asura_AMatrix3x3 xMatrixFromColumns(xVec123, xVec456, xVec789);
    ASURA_UNITTEST_CHECK(xVec123 == xMatrixFromColumns.GetColumn0());
    ASURA_UNITTEST_CHECK(xVec456 == xMatrixFromColumns.GetColumn1());
    ASURA_UNITTEST_CHECK(xVec789 == xMatrixFromColumns.GetColumn2());


    Asura_AMatrix3x3 xMatrixFromOtherMatrix(xMatrix);
    ASURA_UNITTEST_CHECK(xMatrix == xMatrixFromOtherMatrix);
}
// match: 0x01360250
void Asura_AMatrix3x3FromToMat3Test::PerformTest()
{
    Asura_Matrix_3x3 xMat3(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMat3Temp;
    Asura_AMatrix3x3 xMat4Temp;

    xMatrix1to9.ToMat3(xMat3Temp);
    ASURA_UNITTEST_CHECK(xMat3Temp == xMat3);

    xMat4Temp.FromMat3(xMat3);
    ASURA_UNITTEST_CHECK(xMat4Temp == xMatrix1to9);
}
// match: 0x01360520
void Asura_AMatrix3x3AssignmentTest::PerformTest()
{
    Asura_AMatrix3x3 xMatrix;

    xMatrix = xMatrix1to9;
    ASURA_UNITTEST_CHECK(xMatrix1to9 == xMatrix);
}
// match: 0x01360680
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AMatrix3x3GetColumnsTest::PerformTest() {
    ASURA_UNITTEST_CHECK(Asura_AVector3(1.0f, 4.0f, 7.0f) == xMatrix1to9.GetColumn0());
    ASURA_UNITTEST_CHECK(Asura_AVector3(2.0f, 5.0f, 8.0f) == xMatrix1to9.GetColumn1());
    ASURA_UNITTEST_CHECK(Asura_AVector3(3.0f, 6.0f, 9.0f) == xMatrix1to9.GetColumn2());
}
// match: 0x013609A0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AMatrix3x3TransposeTest::PerformTest() {
    Asura_AMatrix3x3 xMatrix(xMatrix1to9);
    xMatrix.Transpose();
    ASURA_UNITTEST_CHECK(Asura_AMatrix3x3(1.0f, 4.0f, 7.0f, 2.0f, 5.0f, 8.0f, 3.0f, 6.0f, 9.0f) == xMatrix);
}
// match: 0x01360B70
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AMatrix3x3ApplyMatrixToVectorTest::PerformTest() {
    Asura_AVector3 xVec = xVec111 * xMatrix1to9;
    ASURA_UNITTEST_CHECK(xVec.ApproximatelyEquals(Asura_AVector3(6.0f, 15.0f, 24.0f)));
}

// match: 0x01360D00
void Asura_AMatrix3x3ApplyTransposeToVectorTest::PerformTest() {
    Asura_AVector3 xVec = xMatrix1to9.ApplyTranspose(xVec111);
    ASURA_UNITTEST_CHECK(xVec.ApproximatelyEquals(Asura_AVector3(12.0f, 15.0f, 18.0f)));
}
// match: 0x01360E90
void Asura_AMatrix3x3IdentityTest::PerformTest()
{
    Asura_AMatrix3x3 xMatrix(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    Asura_AMatrix3x3 xMatrix2;
    xMatrix2.Identity();
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityAMatrix3x3 == xMatrix);
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityAMatrix3x3 == xMatrix2);
}
// match: 0x01361100
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AMatrix3x3MatrixMultiplyTest::PerformTest() {
    Asura_AMatrix3x3 xMatrix = xMatrix1to9 * xMatrix9to1;
    ASURA_UNITTEST_CHECK(Asura_AVector3(90.0f, 54.0f, 18.0f).ApproximatelyEquals(xMatrix.GetColumn0()));
    ASURA_UNITTEST_CHECK(Asura_AVector3(114.0f, 69.0f, 24.0f).ApproximatelyEquals(xMatrix.GetColumn1()));
    ASURA_UNITTEST_CHECK(Asura_AVector3(138.0f, 84.0f, 30.0f).ApproximatelyEquals(xMatrix.GetColumn2()));
}
// match: 0x013614A0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AMatrix3x3ScalingTest::PerformTest() {






















    Asura_AMatrix3x3 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_AVector3 xVec1(2.0f, 8.0f, 14.0f), xVec2(4.0f, 10.0f, 16.0f), xVec3(6.0f, 12.0f, 18.0f);
    xMatrix = xMatrix * 2.0f;
    ASURA_UNITTEST_CHECK(xVec1.ApproximatelyEquals(xMatrix.GetColumn0()));
    ASURA_UNITTEST_CHECK(xVec2.ApproximatelyEquals(xMatrix.GetColumn1()));
    ASURA_UNITTEST_CHECK(xVec3.ApproximatelyEquals(xMatrix.GetColumn2()));

}
// match: 0x01361900
void Asura_AMatrix3x3ZeroTest::PerformTest()
{
    Asura_AMatrix3x3 xMatrix(xMatrix1to9);
    xMatrix.Zero();
    for (unsigned int u = 0; u < 9; ++u) {

        ASURA_UNITTEST_CHECK_EQUAL(0.0f, xMatrix.GetElement(u / 3, u % 3));
    }
}

// match: 0x01361B00
void Asura_AMatrix3x3EqualityTest::PerformTest() {
    Asura_AMatrix3x3 xMatrix0(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_AMatrix3x3 xMatrix1(0.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_AMatrix3x3 xMatrix2(1.0f, 0.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_AMatrix3x3 xMatrix3(1.0f, 2.0f, 0.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_AMatrix3x3 xMatrix4(1.0f, 2.0f, 3.0f, 0.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_AMatrix3x3 xMatrix5(1.0f, 2.0f, 3.0f, 4.0f, 0.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_AMatrix3x3 xMatrix6(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 0.0f, 7.0f, 8.0f, 9.0f);
    Asura_AMatrix3x3 xMatrix7(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 0.0f, 8.0f, 9.0f);
    Asura_AMatrix3x3 xMatrix8(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 0.0f, 9.0f);
    Asura_AMatrix3x3 xMatrix9(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 0.0f);
    Asura_AMatrix3x3 xMatrix10(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    ASURA_UNITTEST_CHECK(xMatrix0 == xMatrix0);
    ASURA_UNITTEST_CHECK(xMatrix0 == xMatrix10);
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix1));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix2));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix3));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix4));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix5));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix6));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix7));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix8));
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix9));
}

// match: 0x01362930
void Asura_AMatrix3x3InqualityTest::PerformTest() {
    Asura_AMatrix3x3 xMatrix0(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_AMatrix3x3 xMatrix1(0.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_AMatrix3x3 xMatrix2(1.0f, 0.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_AMatrix3x3 xMatrix3(1.0f, 2.0f, 0.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_AMatrix3x3 xMatrix4(1.0f, 2.0f, 3.0f, 0.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_AMatrix3x3 xMatrix5(1.0f, 2.0f, 3.0f, 4.0f, 0.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_AMatrix3x3 xMatrix6(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 0.0f, 7.0f, 8.0f, 9.0f);
    Asura_AMatrix3x3 xMatrix7(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 0.0f, 8.0f, 9.0f);
    Asura_AMatrix3x3 xMatrix8(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 0.0f, 9.0f);
    Asura_AMatrix3x3 xMatrix9(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 0.0f);
    Asura_AMatrix3x3 xMatrix10(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    ASURA_UNITTEST_CHECK(!(xMatrix0 != xMatrix0));
    ASURA_UNITTEST_CHECK(!(xMatrix0 != xMatrix10));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix1));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix2));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix3));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix4));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix5));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix6));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix7));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix8));
    ASURA_UNITTEST_CHECK((xMatrix0 != xMatrix9));
}


// match: 0x01363820
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_QuatRotateVectorAlignedTest::PerformTest() {
    Asura_AVector3 xTemp = Asura_Maths::IdentityQuat.RotateVector(xVec123);
    ASURA_UNITTEST_CHECK(xVec123 == xTemp);

    xTemp = Asura_Maths::IdentityQuat.RotateVector(xVecMinus123);
    ASURA_UNITTEST_CHECK(xVecMinus123 == xTemp);

    Asura_Matrix_3x3 xMatrix;
    Asura_Quat xQuat;
    xQuat.FromEuler(Asura_Euler_3(0.0f, Asura_Maths::Deg90, 0.0f));
    xTemp = xQuat.RotateVector(xVec010);
    ASURA_UNITTEST_CHECK(xVec010.ApproximatelyEquals(xTemp));
    xTemp = xQuat.RotateVector(xVec001);
    ASURA_UNITTEST_CHECK(xVec100.ApproximatelyEquals(xTemp));

    xQuat.FromEuler(Asura_Euler_3(-Asura_Maths::Deg90, 0.0f, 0.0f));
    xTemp = xQuat.RotateVector(xVec100);
    ASURA_UNITTEST_CHECK(xVec100.ApproximatelyEquals(xTemp));
    xTemp = xQuat.RotateVector(xVec001);
    ASURA_UNITTEST_CHECK(xVec010.ApproximatelyEquals(xTemp));
    Asura_Euler_3(-Asura_Maths::Deg90, 0.0f, 0.0f).ToMatrix(xMatrix);
    xTemp = xVec001 * xMatrix;
    ASURA_UNITTEST_CHECK(xVec010.ApproximatelyEquals(xTemp));

    xQuat.FromEuler(Asura_Euler_3(0.0f, 0.0f, Asura_Maths::Deg90));
    xTemp = xQuat.RotateVector(xVec001);
    ASURA_UNITTEST_CHECK(xVec001.ApproximatelyEquals(xTemp));
    xTemp = xQuat.RotateVector(xVec100);
    ASURA_UNITTEST_CHECK(xVec010.ApproximatelyEquals(xTemp));
}
// match: 0x01364310
void Asura_QuatFromRotationAlignedTest::PerformTest()
{

    Asura_Quat xQuat;
    Asura_AVector3 xTempVec1(xVec111);
    Asura_AVector3 xTempVec2(xVec123);
    xTempVec1.Normalise();
    xTempVec2.Normalise();
    xQuat.FromRotation(0.0f, xTempVec1);
    ASURA_UNITTEST_CHECK(xQuat.ApproximatelyEquals(Asura_Maths::IdentityQuat));
    xQuat.FromRotation(Asura_Maths::Deg90, xTempVec2);
    float fSin45 = Asura_Maths::Sqrt(0.5f);
    float fCos45 = fSin45;
    float fInvMag123 = 1.0f / Asura_Maths::Sqrt(14.0f);
    Asura_Quat xQuat2(1.0f * fSin45 * fInvMag123, 2.0f * fSin45 * fInvMag123, 3.0f * fSin45 * fInvMag123, fCos45);
    ASURA_UNITTEST_CHECK(xQuat.ApproximatelyEquals(xQuat2));
}

// match: 0x01364730
void Asura_CompressedVector3CompressionAndExtractionTest::PerformTest() {









    {
        typedef Asura_CompressedVector3<8, 8, 8, 8, 16, 24, 1, 1, 1, false, true> Vec_888;

        Vec_888 xVec(0.125f, 0.25f, 0.5f);
        ASURA_UNITTEST_CHECK_HEX(0x80402000u, xVec.GetCompressedData());

        float fX, fY, fZ;
        xVec.Extract(fX, fY, fZ);
        ASURA_UNITTEST_CHECK_FLOAT(0.125f, fX, 0.004f);
        ASURA_UNITTEST_CHECK_FLOAT(0.25f, fY, 0.004f);
        ASURA_UNITTEST_CHECK_FLOAT(0.5f, fZ, 0.004f);
    }

    {
        typedef Asura_CompressedVector3<11, 11, 10, 0, 11, 22, 1, 1, 1, true, true> Vec_111110;

        Vec_111110 xVec(0.0f, -0.5f, 1.0f);
        ASURA_UNITTEST_CHECK_HEX(0x7FF00000u, xVec.GetCompressedData());

        float fX, fY, fZ;
        xVec.Extract(fX, fY, fZ);
        ASURA_UNITTEST_CHECK_FLOAT(0.0f, fX, 0.001f);
        ASURA_UNITTEST_CHECK_FLOAT(-0.5f, fY, 0.001f);
        ASURA_UNITTEST_CHECK_FLOAT(1.0f, fZ, 0.002f);
    }


    {
        typedef Asura_CompressedVector3<7, 11, 14, 25, 14, 0, 1, 1, 1, true, true> Vec_Weird;

        Vec_Weird xVec(-0.123f, 0.345f, 0.567f);
        ASURA_UNITTEST_CHECK_HEX(0xF0585224u, xVec.GetCompressedData());

        float fX, fY, fZ;
        xVec.Extract(fX, fY, fZ);
        ASURA_UNITTEST_CHECK_FLOAT(-0.123f, fX, 0.016f);
        ASURA_UNITTEST_CHECK_FLOAT(0.345f, fY, 0.001f);
        ASURA_UNITTEST_CHECK_FLOAT(0.567f, fZ, 0.00012f);
    }




    {
        typedef Asura_CompressedVector3<8, 8, 8, 0, 8, 16, 32, 32, 32, true, true> Vec_SmallPos;

        Vec_SmallPos xVec(-10.5f, 3.3f, 16.8f);
        ASURA_UNITTEST_CHECK_HEX(0x00430DD6u, xVec.GetCompressedData());

        float fX, fY, fZ;
        xVec.Extract(fX, fY, fZ);
        ASURA_UNITTEST_CHECK_FLOAT(-10.5f, fX, 0.128f);
        ASURA_UNITTEST_CHECK_FLOAT(3.3f, fY, 0.128f);
        ASURA_UNITTEST_CHECK_FLOAT(16.8f, fZ, 0.128f);
    }
}

// match: 0x01367490
Asura_AVector3ConstructorsTest::Asura_AVector3ConstructorsTest() : PARENT("Asura_AVector3: Constructors") {}
// data: 0x01E5BA60
Asura_AVector3ConstructorsTest Asura_AVector3ConstructorsInstance;

// match: 0x013675E0
Asura_AVector3AssignmentTest::Asura_AVector3AssignmentTest() : PARENT("Asura_AVector3: Assignment") {}
// data: 0x01E5BA78
Asura_AVector3AssignmentTest Asura_AVector3AssignmentInstance;

// match: 0x01367730
Asura_AVector3LoadAndStoreTest::Asura_AVector3LoadAndStoreTest() : PARENT("Asura_AVector3: LoadAndStore") {}
// data: 0x01E5BA90
Asura_AVector3LoadAndStoreTest Asura_AVector3LoadAndStoreInstance;

// match: 0x01367880
Asura_AVector3PlusEqualsTest::Asura_AVector3PlusEqualsTest() : PARENT("Asura_AVector3: PlusEquals") {}
// data: 0x01E5BAA8
Asura_AVector3PlusEqualsTest Asura_AVector3PlusEqualsInstance;

// match: 0x013679D0
Asura_AVector3MinusEqualsTest::Asura_AVector3MinusEqualsTest() : PARENT("Asura_AVector3: MinusEquals") {}
// data: 0x01E5BAC0
Asura_AVector3MinusEqualsTest Asura_AVector3MinusEqualsInstance;

// match: 0x01367B20
Asura_AVector3TimesEqualsTest::Asura_AVector3TimesEqualsTest() : PARENT("Asura_AVector3: TimesEquals") {}
// data: 0x01E5BAD8
Asura_AVector3TimesEqualsTest Asura_AVector3TimesEqualsInstance;

// match: 0x01367C70
Asura_AVector3DivideEqualsTest::Asura_AVector3DivideEqualsTest() : PARENT("Asura_AVector3: DivideEquals") {}
// data: 0x01E5BAF0
Asura_AVector3DivideEqualsTest Asura_AVector3DivideEqualsInstance;

// match: 0x01367DC0
Asura_AVector3UnaryMinusTest::Asura_AVector3UnaryMinusTest() : PARENT("Asura_AVector3: UnaryMinus") {}
// data: 0x01E5BB08
Asura_AVector3UnaryMinusTest Asura_AVector3UnaryMinusInstance;

// match: 0x01367F10
Asura_AVector3AdditionTest::Asura_AVector3AdditionTest() : PARENT("Asura_AVector3: Addition") {}
// data: 0x01E5BB20
Asura_AVector3AdditionTest Asura_AVector3AdditionInstance;

// match: 0x01368060
Asura_AVector3SubtractionTest::Asura_AVector3SubtractionTest() : PARENT("Asura_AVector3: Subtraction") {}
// data: 0x01E5BB38
Asura_AVector3SubtractionTest Asura_AVector3SubtractionInstance;

// match: 0x013681B0
Asura_AVector3ScalarMultiplicationTest::Asura_AVector3ScalarMultiplicationTest() : PARENT("Asura_AVector3: ScalarMultiplication") {}
// data: 0x01E5BB50
Asura_AVector3ScalarMultiplicationTest Asura_AVector3ScalarMultiplicationInstance;

// match: 0x01368300
Asura_AVector3ScalarDivisionTest::Asura_AVector3ScalarDivisionTest() : PARENT("Asura_AVector3: ScalarDivision") {}
// data: 0x01E5BB68
Asura_AVector3ScalarDivisionTest Asura_AVector3ScalarDivisionInstance;

// match: 0x01368450
Asura_AVector3DotProductTest::Asura_AVector3DotProductTest() : PARENT("Asura_AVector3: DotProduct") {}
// data: 0x01E5BB80
Asura_AVector3DotProductTest Asura_AVector3DotProductInstance;

// match: 0x013685A0
Asura_AVector3CrossProductTest::Asura_AVector3CrossProductTest() : PARENT("Asura_AVector3: CrossProduct") {}
// data: 0x01E5BB98
Asura_AVector3CrossProductTest Asura_AVector3CrossProductInstance;

// match: 0x013686F0
Asura_AVector3EqualityTest::Asura_AVector3EqualityTest() : PARENT("Asura_AVector3: Equality") {}
// data: 0x01E5BBB0
Asura_AVector3EqualityTest Asura_AVector3EqualityInstance;

// match: 0x01368840
Asura_AVector3ApproximateEqualityTest::Asura_AVector3ApproximateEqualityTest() : PARENT("Asura_AVector3: ApproximateEquality") {}
// data: 0x01E5BBC8
Asura_AVector3ApproximateEqualityTest Asura_AVector3ApproximateEqualityInstance;

// match: 0x01368990
Asura_AVector3InequalityTest::Asura_AVector3InequalityTest() : PARENT("Asura_AVector3: Inequality") {}
// data: 0x01E5BBE0
Asura_AVector3InequalityTest Asura_AVector3InequalityInstance;

// match: 0x01368AE0
Asura_AVector3ComparisonsTest::Asura_AVector3ComparisonsTest() : PARENT("Asura_AVector3: Comparisons") {}
// data: 0x01E5BBF8
Asura_AVector3ComparisonsTest Asura_AVector3ComparisonsInstance;

// match: 0x01368C30
Asura_AVector3VectorTimesEqualsTest::Asura_AVector3VectorTimesEqualsTest() : PARENT("Asura_AVector3: VectorTimesEquals") {}
// data: 0x01E5BC10
Asura_AVector3VectorTimesEqualsTest Asura_AVector3VectorTimesEqualsInstance;

// match: 0x01368D80
Asura_AVector3NormaliseTest::Asura_AVector3NormaliseTest() : PARENT("Asura_AVector3: Normalise") {}
// data: 0x01E5BC28
Asura_AVector3NormaliseTest Asura_AVector3NormaliseInstance;

// match: 0x01368ED0
Asura_AVector3NormaliseReturningMagnitudeTest::Asura_AVector3NormaliseReturningMagnitudeTest() : PARENT("Asura_AVector3: NormaliseReturningMagnitude") {}
// data: 0x01E5BC40
Asura_AVector3NormaliseReturningMagnitudeTest Asura_AVector3NormaliseReturningMagnitudeInstance;

// match: 0x01369020
Asura_AVector3FloorTest::Asura_AVector3FloorTest() : PARENT("Asura_AVector3: Floor") {}
// data: 0x01E5BC58
Asura_AVector3FloorTest Asura_AVector3FloorInstance;

// match: 0x01369170
Asura_AVector3CeilingTest::Asura_AVector3CeilingTest() : PARENT("Asura_AVector3: Ceiling") {}
// data: 0x01E5BC70
Asura_AVector3CeilingTest Asura_AVector3CeilingInstance;

// match: 0x013692C0
Asura_AVector3MagnitudeTest::Asura_AVector3MagnitudeTest() : PARENT("Asura_AVector3: Magnitude") {}
// data: 0x01E5BC88
Asura_AVector3MagnitudeTest Asura_AVector3MagnitudeInstance;

// match: 0x01369410
Asura_AVector3MagnitudeSquaredTest::Asura_AVector3MagnitudeSquaredTest() : PARENT("Asura_AVector3: MagnitudeSquared") {}
// data: 0x01E5BCA0
Asura_AVector3MagnitudeSquaredTest Asura_AVector3MagnitudeSquaredInstance;

// match: 0x01369560
Asura_AVector3ZeroTest::Asura_AVector3ZeroTest() : PARENT("Asura_AVector3: Zero") {}
// data: 0x01E5BCB8
Asura_AVector3ZeroTest Asura_AVector3ZeroInstance;

// match: 0x013696B0
Asura_AVector3GetXYZTest::Asura_AVector3GetXYZTest() : PARENT("Asura_AVector3: GetXYZ") {}
// data: 0x01E5BCD0
Asura_AVector3GetXYZTest Asura_AVector3GetXYZInstance;

// match: 0x01369800
Asura_AVector3SetXYZTest::Asura_AVector3SetXYZTest() : PARENT("Asura_AVector3: SetXYZ") {}
// data: 0x01E5BCE8
Asura_AVector3SetXYZTest Asura_AVector3SetXYZInstance;

// match: 0x01369950
Asura_AVector3GetElementTest::Asura_AVector3GetElementTest() : PARENT("Asura_AVector3: GetElement") {}
// data: 0x01E5BD00
Asura_AVector3GetElementTest Asura_AVector3GetElementInstance;

// match: 0x01369AA0
Asura_AVector3SetElementTest::Asura_AVector3SetElementTest() : PARENT("Asura_AVector3: SetElement") {}
// data: 0x01E5BD18
Asura_AVector3SetElementTest Asura_AVector3SetElementInstance;

// match: 0x01369BF0
Asura_AVector3SelectTest::Asura_AVector3SelectTest() : PARENT("Asura_AVector3: Select") {}
// data: 0x01E5BD30
Asura_AVector3SelectTest Asura_AVector3SelectInstance;

// match: 0x01369D40
Asura_AMatrix3x3ConstructorsTest::Asura_AMatrix3x3ConstructorsTest() : PARENT("Asura_AMatrix3x3: Constructors") {}
// data: 0x01E5BD48
Asura_AMatrix3x3ConstructorsTest Asura_AMatrix3x3ConstructorsInstance;

// match: 0x01369E90
Asura_AMatrix3x3FromToMat3Test::Asura_AMatrix3x3FromToMat3Test() : PARENT("Asura_AMatrix3x3: FromToMat3") {}
// data: 0x01E5BD60
Asura_AMatrix3x3FromToMat3Test Asura_AMatrix3x3FromToMat3Instance;

// match: 0x01369FE0
Asura_AMatrix3x3AssignmentTest::Asura_AMatrix3x3AssignmentTest() : PARENT("Asura_AMatrix3x3: Assignment") {}
// data: 0x01E5BD78
Asura_AMatrix3x3AssignmentTest Asura_AMatrix3x3AssignmentInstance;

// match: 0x0136A130
Asura_AMatrix3x3GetColumnsTest::Asura_AMatrix3x3GetColumnsTest() : PARENT("Asura_AMatrix3x3: GetColumns") {}
// data: 0x01E5BD90
Asura_AMatrix3x3GetColumnsTest Asura_AMatrix3x3GetColumnsInstance;

// match: 0x0136A280
Asura_AMatrix3x3TransposeTest::Asura_AMatrix3x3TransposeTest() : PARENT("Asura_AMatrix3x3: Transpose") {}
// data: 0x01E5BDA8
Asura_AMatrix3x3TransposeTest Asura_AMatrix3x3TransposeInstance;

// match: 0x0136A3D0
Asura_AMatrix3x3ApplyMatrixToVectorTest::Asura_AMatrix3x3ApplyMatrixToVectorTest() : PARENT("Asura_AMatrix3x3: ApplyMatrixToVector") {}
// data: 0x01E5BDC0
Asura_AMatrix3x3ApplyMatrixToVectorTest Asura_AMatrix3x3ApplyMatrixToVectorInstance;

// match: 0x0136A520
Asura_AMatrix3x3ApplyTransposeToVectorTest::Asura_AMatrix3x3ApplyTransposeToVectorTest() : PARENT("Asura_AMatrix3x3: ApplyTransposeToVector") {}
// data: 0x01E5BDD8
Asura_AMatrix3x3ApplyTransposeToVectorTest Asura_AMatrix3x3ApplyTransposeToVectorInstance;

// match: 0x0136A670
Asura_AMatrix3x3IdentityTest::Asura_AMatrix3x3IdentityTest() : PARENT("Asura_AMatrix3x3: Identity") {}
// data: 0x01E5BDF0
Asura_AMatrix3x3IdentityTest Asura_AMatrix3x3IdentityInstance;

// match: 0x0136A7C0
Asura_AMatrix3x3MatrixMultiplyTest::Asura_AMatrix3x3MatrixMultiplyTest() : PARENT("Asura_AMatrix3x3: MatrixMultiply") {}
// data: 0x01E5BE08
Asura_AMatrix3x3MatrixMultiplyTest Asura_AMatrix3x3MatrixMultiplyInstance;

// match: 0x0136A910
Asura_AMatrix3x3ScalingTest::Asura_AMatrix3x3ScalingTest() : PARENT("Asura_AMatrix3x3: Scaling") {}
// data: 0x01E5BE20
Asura_AMatrix3x3ScalingTest Asura_AMatrix3x3ScalingInstance;

// match: 0x0136AA60
Asura_AMatrix3x3ZeroTest::Asura_AMatrix3x3ZeroTest() : PARENT("Asura_AMatrix3x3: Zero") {}
// data: 0x01E5BE38
Asura_AMatrix3x3ZeroTest Asura_AMatrix3x3ZeroInstance;

// match: 0x0136ABB0
Asura_AMatrix3x3EqualityTest::Asura_AMatrix3x3EqualityTest() : PARENT("Asura_AMatrix3x3: Equality") {}
// data: 0x01E5BE50
Asura_AMatrix3x3EqualityTest Asura_AMatrix3x3EqualityInstance;

// match: 0x0136AD00
Asura_AMatrix3x3InqualityTest::Asura_AMatrix3x3InqualityTest() : PARENT("Asura_AMatrix3x3: Inquality") {}
// data: 0x01E5BE68
Asura_AMatrix3x3InqualityTest Asura_AMatrix3x3InqualityInstance;

// match: 0x0136AE50
Asura_QuatRotateVectorAlignedTest::Asura_QuatRotateVectorAlignedTest() : PARENT("Asura_Quat: RotateVectorAligned") {}
// data: 0x01E5BE80
Asura_QuatRotateVectorAlignedTest Asura_QuatRotateVectorAlignedInstance;

// match: 0x0136AFA0
Asura_QuatFromRotationAlignedTest::Asura_QuatFromRotationAlignedTest() : PARENT("Asura_Quat: FromRotationAligned") {}
// data: 0x01E5BE9C
Asura_QuatFromRotationAlignedTest Asura_QuatFromRotationAlignedInstance;

// match: 0x0136B0F0
Asura_CompressedVector3CompressionAndExtractionTest::Asura_CompressedVector3CompressionAndExtractionTest() : PARENT("Asura_CompressedVector3: CompressionAndExtraction") {}
// data: 0x01E5BEB4
Asura_CompressedVector3CompressionAndExtractionTest Asura_CompressedVector3CompressionAndExtractionInstance;
