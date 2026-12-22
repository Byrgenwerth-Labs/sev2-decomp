#include "UnitTest/Asura_UnitTest.h"
#include "Core/Asura_LOS.h"
#include "Core/Maths/Asura_Interpolator.h"
#include <limits>
// data: 0x01E59EC0
bool evilg_Asura_UnitTest_Maths;
// data: 0x019A96F4
const float fEPSILON = 0.00002f;
// data: 0x019A96F8
const float fEPSILON_LARGE = 0.002f;
// data: 0x01E5A26C
static Asura_Vector_2 xVec12(1.0f, 2.0f);
// data: 0x01E5A274
static Asura_Vector_2 xVec34(3.0f, 4.0f);
// data: 0x01E5A27C
static Asura_Vector_2 xVec56(5.0f, 6.0f);
// data: 0x01E5A2FC
static Asura_Vector_3 xVec123(1.0f, 2.0f, 3.0f);
// data: 0x01E5A308
static Asura_Vector_3 xVec456(4.0f, 5.0f, 6.0f);
// data: 0x01E5A314
static Asura_Vector_3 xVec789(7.0f, 8.0f, 9.0f);
// data: 0x01E5A320
static Asura_Vector_3 xVec246(2.0f, 4.0f, 6.0f);
// data: 0x01E5A32C
static Asura_Vector_3 xVec100(1.0f, 0.0f, 0.0f);
// data: 0x01E5A338
static Asura_Vector_3 xVec010(0.0f, 1.0f, 0.0f);
// data: 0x01E5A344
static Asura_Vector_3 xVec001(0.0f, 0.0f, 1.0f);
// data: 0x01E5A350
static Asura_Vector_3 xVecMinus001(0.0f, 0.0f, -1.0f);
// data: 0x01E5A35C
static Asura_Vector_3 xVec111(1.0f, 1.0f, 1.0f);
// data: 0x01E5A368
static Asura_Vector_3 xVecMinus111(-1.0f, -1.0f, -1.0f);
// data: 0x01E5A374
static Asura_Vector_3 xVecMinus123(-1.0f, -2.0f, -3.0f);
// match: 0x012EF600
void SegmentNearestPointOnLineSegmentTest::PerformTest()
{
    Asura_Vector_3 xLineStart(0.0f, 2.0f, 0.0f);
    Asura_Vector_3 xLineEnd(2.0f, 0.0f, 0.0f);
    Asura_Vector_3 xPoint(0.0f, 0.0f, 0.0f);
    Asura_Vector_3 xTarget(1.0f, 1.0f, 0.0f);
    Asura_Vector_3 xNearest;
    Asura_Maths::GetNearestPointOnLineSegment(xLineStart, xLineEnd, xPoint, xNearest);
    ASURA_UNITTEST_CHECK(xNearest.ApproximatelyEquals(xTarget));
    Asura_AVector3 xALineStart(xLineStart);
    Asura_AVector3 xALineEnd(xLineEnd);
    Asura_AVector3 xAPoint(xPoint);
    Asura_AVector3 xATarget(xTarget);
    Asura_AVector3 xANearest;
    Asura_Maths::GetNearestPointOnLineSegment(xALineStart, xALineEnd, xAPoint, xANearest);
    ASURA_UNITTEST_CHECK(xANearest.ApproximatelyEquals(xATarget));
}
// match: 0x012EFA30
void SegmentGetMinDistSqdBetweenLineSegmentAndRayTest::PerformTest()
{
    Asura_Vector_3 xRayOrigin(0.0f, 0.0f, 0.0f);
    Asura_Vector_3 xRayDirection(0.0f, 0.0f, 1.0f);
    Asura_Vector_3 xLineSegmentOrigin(0.0f, 1.0f, 0.0f);
    Asura_Vector_3 xLineSegmentVector(0.0f, 0.0f, 1.0f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, Asura_Maths::GetMinDistSqdBetweenLineSegmentAndRay(xRayOrigin, xRayDirection, xLineSegmentOrigin, xLineSegmentVector), 0.000001f);
}

// match: 0x012EFCD0
void SegmentRayIntersectsTest::PerformTest() {
    Asura_Vector_3 xAlpha(0.0f, 0.0f, 0.0f);
    Asura_Vector_3 xBeta(0.0f, 0.0f, 1.0f);
    Asura_Vector_3 xCentre(1.0f, 1.0f, 1.0f);
    ASURA_UNITTEST_CHECK(Asura_Maths::RayIntersectsSphere( xAlpha, xBeta, xCentre, 1.5f ));
    ASURA_UNITTEST_CHECK(! Asura_Maths::RayIntersectsSphere( xAlpha, xBeta, xCentre, 0.8f ));
    Asura_Vector_3 xSecondPoint(-1.0f, 1.0f, 1.0f);
    Asura_Vector_3 xThirdPoint(0.0f, -1.0f, 1.0f);
    Asura_Vector_3 xFourthPoint(0.0f, 2.0f, 1.0f);
    bool b = false;
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, Asura_Maths::RayIntersectsTri(xAlpha, xBeta, xCentre, xSecondPoint, xThirdPoint, b), 0.000001f);
    ASURA_UNITTEST_CHECK(!b);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, Asura_Maths::RayIntersectsTri(xAlpha, xBeta, xCentre, xThirdPoint, xSecondPoint, b), 0.000001f);
    ASURA_UNITTEST_CHECK(b);
    ASURA_UNITTEST_CHECK(ASURA_LOS_MAX_DISTANCE == Asura_Maths::RayIntersectsTri( xAlpha, xBeta, xCentre, xSecondPoint, xFourthPoint, b ));
    Asura_Vector_3 xSecondBeta(0.0f, 1.0f, 0.0f);
    ASURA_UNITTEST_CHECK(ASURA_LOS_MAX_DISTANCE == Asura_Maths::RayIntersectsTri( xAlpha, xSecondBeta, xCentre, xSecondPoint, xThirdPoint, b ));
    Asura_AVector3 xAAlpha(xAlpha);
    Asura_AVector3 xABeta(xBeta);
    Asura_AVector3 xACentre(xCentre);
    Asura_AVector3 xASecondPoint(xSecondPoint);
    Asura_AVector3 xAThirdPoint(xThirdPoint);
    Asura_AVector3 xAFourthPoint(xFourthPoint);
    Asura_AVector3 xASecondBeta(xSecondBeta);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, Asura_Maths::RayIntersectsTri(xAAlpha, xABeta, xACentre, xASecondPoint, xAThirdPoint, b), 0.000001f);
    ASURA_UNITTEST_CHECK(!b);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, Asura_Maths::RayIntersectsTri(xAAlpha, xABeta, xACentre, xAThirdPoint, xASecondPoint, b), 0.000001f);
    ASURA_UNITTEST_CHECK(b);
    ASURA_UNITTEST_CHECK(ASURA_LOS_MAX_DISTANCE == Asura_Maths::RayIntersectsTri( xAAlpha, xABeta, xACentre, xASecondPoint, xAFourthPoint, b ));
    ASURA_UNITTEST_CHECK(ASURA_LOS_MAX_DISTANCE == Asura_Maths::RayIntersectsTri( xAAlpha, xASecondBeta, xACentre, xASecondPoint, xAThirdPoint, b ));
    Asura_Bounding_Box xBB;
    xBB.MaxX = 1.0f;
    xBB.MinX = -1.0f;
    xBB.MaxY = 1.0f;
    xBB.MinY = -1.0f;
    xBB.MinZ = 1.0f;
    xBB.MaxZ = 2.0f;
    float fDistance;
    Asura_Vector_3 xHitPosition;
    Asura_Vector_3 xNormal;
    ASURA_UNITTEST_CHECK(Asura_Maths::RayIntersectsBoundingBox( xAlpha, xBeta, xBB, &fDistance, &xHitPosition, &b, &xNormal ));
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, fDistance, 0.000001f);
    ASURA_UNITTEST_CHECK(!b);
    ASURA_UNITTEST_CHECK_EQUAL(xBeta, xHitPosition);
    ASURA_UNITTEST_CHECK_EQUAL(-xBeta, xNormal);
    Asura_Vector_3 xAlphaTwo(0.0f, 0.0f, 1.5f);
    ASURA_UNITTEST_CHECK(Asura_Maths::RayIntersectsBoundingBox( xAlphaTwo, xBeta, xBB, &fDistance, &xHitPosition, &b, &xNormal ));
    ASURA_UNITTEST_CHECK(b);
    ASURA_UNITTEST_CHECK(! Asura_Maths::RayIntersectsBoundingBox( xAlpha, xSecondBeta, xBB, &fDistance, &xHitPosition, &b, &xNormal ));

    xBB.MinZ = -1.0f;
    xBB.MaxZ = 1.0f;

    for (int i = 0; i < 100; ++i) {

        xAlpha.x = Asura_Random::GetFloat(-1.0f, 1.0f);
        xAlpha.y = Asura_Random::GetFloat(-1.0f, 1.0f);
        xAlpha.z = Asura_Random::GetFloat(-1.0f, 1.0f);


        if (i > 90) {

            int iFace = Asura_Random::GetInt(0, 5);
            xAlpha.SetElement(iFace >> 1, (iFace & 1) ? 1.0f : -1.0f);
        }

        xBeta.RandomDirection();

        ASURA_UNITTEST_CHECK(Asura_Maths::RayIntersectsBoundingBox_AllowInside(xAlpha, xBeta, xBB, &fDistance, &xHitPosition, &b, &xNormal));
        ASURA_UNITTEST_CHECK(b);







        {
            unsigned int uAxis;
            for (uAxis = 0; uAxis < 3; ++uAxis) {

                if (Asura_Maths::Abs(xAlpha.GetElement(uAxis)) > 0.99f) {

                    Asura_Vector_3 xFaceNormal;
                    xFaceNormal.Zero();
                    xFaceNormal.SetElement(uAxis, 1.0f);
                    if (Asura_Maths::Abs(xFaceNormal * xBeta) < 0.001f) {

                        break;
                    }
                }
            }
            if (uAxis < 3) { continue; }



            unsigned int uNumLargeHitPosComponents = 0;
            for (uAxis = 0; uAxis < 3; ++uAxis) {

                if (Asura_Maths::Abs(xHitPosition.GetElement(uAxis)) > 0.99999f) {

                    ++uNumLargeHitPosComponents;
                }
            }
            if (uNumLargeHitPosComponents > 1) { continue; }
        }

        xAlphaTwo = xAlpha + xBeta * 4.0f;
        float fDistance2;
        Asura_Vector_3 xHitPosition2, xNormal2;
        ASURA_UNITTEST_CHECK(Asura_Maths::RayIntersectsBoundingBox(xAlphaTwo, -xBeta, xBB, &fDistance2, &xHitPosition2, &b, &xNormal2));
        ASURA_UNITTEST_CHECK(!b);
        ASURA_UNITTEST_CHECK_FLOAT(fDistance, 4.0f - fDistance2, 0.0001f);
        ASURA_UNITTEST_CHECK_VECTOR3(xHitPosition, xHitPosition2, 0.000001f);
        ASURA_UNITTEST_CHECK_VECTOR3(xNormal, -xNormal2, 0.000001f);
    }
}


// match: 0x012F1F80
void IntVector2ArrayAccessorsTest::PerformTest()
{
    Asura_IntVector_2 xVec(0, 1);
    ASURA_UNITTEST_CHECK_EQUAL(1, xVec[1]);
    ASURA_UNITTEST_CHECK_EQUAL(0, xVec[0]);
}
// match: 0x012F2210
void IntVector2ScalingTest::PerformTest()
{
    ASURA_UNITTEST_CHECK_EQUAL(Asura_IntVector_2(1, 2), Asura_IntVector_2(1, 2) * 1); // RULE-EXCEPTION: R17, target calls Asura_IntVector_2::operator* with scale 1 to test identity scaling
    ASURA_UNITTEST_CHECK_EQUAL(Asura_IntVector_2(-2, -4), Asura_IntVector_2(1, 2) * -2);
    ASURA_UNITTEST_CHECK_EQUAL(Asura_IntVector_2(6, -33), Asura_IntVector_2(2, -11) * 3);
}
// match: 0x012F2700
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void IntVector2AdditionTest::PerformTest() {
    ASURA_UNITTEST_CHECK_EQUAL(Asura_IntVector_2(2, 4), Asura_IntVector_2(1, 2) + Asura_IntVector_2(1, 2));
    ASURA_UNITTEST_CHECK_EQUAL(Asura_IntVector_2(5, 16), Asura_IntVector_2(3, 5) + Asura_IntVector_2(2, 11));
    ASURA_UNITTEST_CHECK_EQUAL(Asura_Maths::ZeroIntVector2, Asura_IntVector_2(-2, -4) + Asura_IntVector_2(2, 4));
}
// match: 0x012F2C30
void IntVector2PlusEqualsTest::PerformTest()
{
    Asura_IntVector_2 xTemp(2, 4);
    xTemp += Asura_IntVector_2(1, 2);
    ASURA_UNITTEST_CHECK_EQUAL(xTemp, Asura_IntVector_2(3, 6));
}

// match: 0x012F2E30
void IntVector2SubtractionTest::PerformTest() {
    ASURA_UNITTEST_CHECK_EQUAL(Asura_IntVector_2(1, 2), Asura_IntVector_2(2, 4) - Asura_IntVector_2(1, 2));
    ASURA_UNITTEST_CHECK_EQUAL(Asura_IntVector_2(1, -6), Asura_IntVector_2(3, 5) - Asura_IntVector_2(2, 11));
    ASURA_UNITTEST_CHECK_EQUAL(Asura_Maths::ZeroIntVector2, Asura_IntVector_2(2, 4) - Asura_IntVector_2(2, 4));
}
// match: 0x012F3300
void IntVector2MinusEqualsTest::PerformTest()
{
    Asura_IntVector_2 xTemp(-2, 4);
    xTemp -= Asura_IntVector_2(1, 2);
    ASURA_UNITTEST_CHECK_EQUAL(xTemp, Asura_IntVector_2(-3, 2));
}
// match: 0x012F3500
void IntVector2TimesTest::PerformTest()
{
    Asura_IntVector_2 xTemp(1, 1);
    Asura_IntVector_2 xTemp2(2, 2);
    ASURA_UNITTEST_CHECK_EQUAL(xTemp2, xTemp * 2);
}
// match: 0x012F36B0
void IntVector2TimesEqualsTest::PerformTest()
{
    Asura_IntVector_2 xTemp(-2, 4);
    xTemp *= 3;
    ASURA_UNITTEST_CHECK_EQUAL(xTemp, Asura_IntVector_2(-6, 12));
}
// match: 0x012F38A0
void IntVector2DivideEqualsTest::PerformTest()
{
    Asura_IntVector_2 xTemp(-6, 12);
    xTemp /= 3;
    ASURA_UNITTEST_CHECK_EQUAL(xTemp, Asura_IntVector_2(-2, 4));
}
// match: 0x012F3A90
void IntVector2EqualityTest::PerformTest()
{
    Asura_IntVector_2 xTemp(-6, 12);
    Asura_IntVector_2 xTemp2(-6, 12);
    ASURA_UNITTEST_CHECK(xTemp == xTemp2);
}
// match: 0x012F3C70
void IntVector2InequalityTest::PerformTest()
{
    Asura_IntVector_2 xTemp(-6, 12);
    Asura_IntVector_2 xTemp2(3, 12);
    ASURA_UNITTEST_CHECK(xTemp != xTemp2);
}


// match: 0x012F3DD0
void FloatingPointEnvironmentRoundingModeTest::PerformTest()
{




    ASURA_UNITTEST_CHECK_EQUAL(0, Asura_Maths::FloatToInt_Chop(0.5f));
    ASURA_UNITTEST_CHECK_EQUAL(0, Asura_Maths::FloatToInt_Chop(0.999f));
    ASURA_UNITTEST_CHECK_EQUAL(0, Asura_Maths::FloatToInt_Near(0.499f));
    ASURA_UNITTEST_CHECK_EQUAL(1, Asura_Maths::FloatToInt_Near(0.501f));
    ASURA_UNITTEST_CHECK_EQUAL(1, Asura_Maths::FloatToInt_Chop(1.5f));
    ASURA_UNITTEST_CHECK_EQUAL(1, Asura_Maths::FloatToInt_Chop(1.999f));
    ASURA_UNITTEST_CHECK_EQUAL(1, Asura_Maths::FloatToInt_Near(1.499f));
    ASURA_UNITTEST_CHECK_EQUAL(2, Asura_Maths::FloatToInt_Near(1.501f));

    ASURA_UNITTEST_CHECK_EQUAL(0, Asura_Maths::FloatToInt_Chop(-0.5f));
    ASURA_UNITTEST_CHECK_EQUAL(0, Asura_Maths::FloatToInt_Chop(-0.999f));
    ASURA_UNITTEST_CHECK_EQUAL(0, Asura_Maths::FloatToInt_Near(-0.499f));
    ASURA_UNITTEST_CHECK_EQUAL(-1, Asura_Maths::FloatToInt_Near(-0.501f));
    ASURA_UNITTEST_CHECK_EQUAL(-1, Asura_Maths::FloatToInt_Chop(-1.5f));
    ASURA_UNITTEST_CHECK_EQUAL(-1, Asura_Maths::FloatToInt_Chop(-1.999f));
    ASURA_UNITTEST_CHECK_EQUAL(-1, Asura_Maths::FloatToInt_Near(-1.499f));
    ASURA_UNITTEST_CHECK_EQUAL(-2, Asura_Maths::FloatToInt_Near(-1.501f));
}
// match: 0x012F4E60
void Asura_MathsAbsTest::PerformTest()
{
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, Asura_Maths::Abs(0.0f));
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::Abs(1.0f));
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::Abs(-1.0f));
    ASURA_UNITTEST_CHECK_EQUAL(985.452f, Asura_Maths::Abs(985.452f));
    ASURA_UNITTEST_CHECK_EQUAL(985.452f, Asura_Maths::Abs(-985.452f));

    ASURA_UNITTEST_CHECK_EQUAL(0, Asura_Maths::Abs(0));
    ASURA_UNITTEST_CHECK_EQUAL(1, Asura_Maths::Abs(1));
    ASURA_UNITTEST_CHECK_EQUAL(1, Asura_Maths::Abs(-1));
    ASURA_UNITTEST_CHECK_EQUAL(985, Asura_Maths::Abs(985));
    ASURA_UNITTEST_CHECK_EQUAL(985, Asura_Maths::Abs(-985));
}

// match: 0x012F5820
void Asura_MathsSignTest::PerformTest() {
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, Asura_Maths::Sign(0.0f));
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::Sign(1.0f));
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::Sign(2.0f));
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::Sign(999.9f));
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::Sign(1.2435344f));
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::Sign(LargeFloat));
    ASURA_UNITTEST_CHECK_EQUAL(-1.0f, Asura_Maths::Sign(-1.0f));
    ASURA_UNITTEST_CHECK_EQUAL(-1.0f, Asura_Maths::Sign(-2.0f));
    ASURA_UNITTEST_CHECK_EQUAL(-1.0f, Asura_Maths::Sign(-999.9f));
    ASURA_UNITTEST_CHECK_EQUAL(-1.0f, Asura_Maths::Sign(-1.2435344f));
    ASURA_UNITTEST_CHECK_EQUAL(-1.0f, Asura_Maths::Sign(-LargeFloat));

    ASURA_UNITTEST_CHECK_EQUAL(0, Asura_Maths::Sign(0));
    ASURA_UNITTEST_CHECK_EQUAL(1, Asura_Maths::Sign(1));
    ASURA_UNITTEST_CHECK_EQUAL(1, Asura_Maths::Sign(2));
    ASURA_UNITTEST_CHECK_EQUAL(1, Asura_Maths::Sign(999));
    ASURA_UNITTEST_CHECK_EQUAL(1, Asura_Maths::Sign(INT_MAX));
    ASURA_UNITTEST_CHECK_EQUAL(-1, Asura_Maths::Sign(-1));
    ASURA_UNITTEST_CHECK_EQUAL(-1, Asura_Maths::Sign(-2));
    ASURA_UNITTEST_CHECK_EQUAL(-1, Asura_Maths::Sign(-999));
    ASURA_UNITTEST_CHECK_EQUAL(-1, Asura_Maths::Sign(-INT_MAX));
}

// match: 0x012F6BC0
void Asura_MathsMinAndMaxTest::PerformTest() {
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, Asura_Maths::Min(0.0f, 0.0f));
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::Min(1.0f, 1.0f));
    ASURA_UNITTEST_CHECK_EQUAL(-1.0f, Asura_Maths::Min(-1.0f, -1.0f));
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, Asura_Maths::Min(0.0f, 1.0f));
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, Asura_Maths::Min(1.0f, 0.0f));
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, Asura_Maths::Min(0.0f, 0.001f));
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, Asura_Maths::Min(0.001f, 0.0f));
    ASURA_UNITTEST_CHECK_EQUAL(0.001f, Asura_Maths::Min(1.0f, 0.001f));
    ASURA_UNITTEST_CHECK_EQUAL(0.001f, Asura_Maths::Min(0.001f, 1.0f));
    ASURA_UNITTEST_CHECK_EQUAL(999.8f, Asura_Maths::Min(999.8f, 999.9f));
    ASURA_UNITTEST_CHECK_EQUAL(-1.0f, Asura_Maths::Min(0.0f, -1.0f));
    ASURA_UNITTEST_CHECK_EQUAL(-1.0f, Asura_Maths::Min(-1.0f, 0.0f));
    ASURA_UNITTEST_CHECK_EQUAL(-0.001f, Asura_Maths::Min(0.0f, -0.001f));
    ASURA_UNITTEST_CHECK_EQUAL(-0.001f, Asura_Maths::Min(-0.001f, 0.0f));
    ASURA_UNITTEST_CHECK_EQUAL(-1.0f, Asura_Maths::Min(-1.0f, -0.001f));
    ASURA_UNITTEST_CHECK_EQUAL(-1.0f, Asura_Maths::Min(-0.001f, -1.0f));
    ASURA_UNITTEST_CHECK_EQUAL(-999.9f, Asura_Maths::Min(-999.8f, -999.9f));

    ASURA_UNITTEST_CHECK_EQUAL(0.0f, Asura_Maths::Max(0.0f, 0.0f));
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::Max(1.0f, 1.0f));
    ASURA_UNITTEST_CHECK_EQUAL(-1.0f, Asura_Maths::Max(-1.0f, -1.0f));
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::Max(0.0f, 1.0f));
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::Max(1.0f, 0.0f));
    ASURA_UNITTEST_CHECK_EQUAL(0.001f, Asura_Maths::Max(0.0f, 0.001f));
    ASURA_UNITTEST_CHECK_EQUAL(0.001f, Asura_Maths::Max(0.001f, 0.0f));
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::Max(1.0f, 0.001f));
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::Max(0.001f, 1.0f));
    ASURA_UNITTEST_CHECK_EQUAL(999.9f, Asura_Maths::Max(999.8f, 999.9f));
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, Asura_Maths::Max(0.0f, -1.0f));
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, Asura_Maths::Max(-1.0f, 0.0f));
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, Asura_Maths::Max(0.0f, -0.001f));
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, Asura_Maths::Max(-0.001f, 0.0f));
    ASURA_UNITTEST_CHECK_EQUAL(-0.001f, Asura_Maths::Max(-1.0f, -0.001f));
    ASURA_UNITTEST_CHECK_EQUAL(-0.001f, Asura_Maths::Max(-0.001f, -1.0f));
    ASURA_UNITTEST_CHECK_EQUAL(-999.8f, Asura_Maths::Max(-999.8f, -999.9f));

    ASURA_UNITTEST_CHECK_EQUAL(0, Asura_Maths::Min(0, 1));
    ASURA_UNITTEST_CHECK_EQUAL(0, Asura_Maths::Min(1, 0));
    ASURA_UNITTEST_CHECK_EQUAL(0, Asura_Maths::Min(0, 0));
    ASURA_UNITTEST_CHECK_EQUAL(1, Asura_Maths::Min(1, 1));
    ASURA_UNITTEST_CHECK_EQUAL(1, Asura_Maths::Min(1, 2));
    ASURA_UNITTEST_CHECK_EQUAL(1, Asura_Maths::Min(2, 1));
    ASURA_UNITTEST_CHECK_EQUAL(998, Asura_Maths::Min(998, 999));
    ASURA_UNITTEST_CHECK_EQUAL(-1, Asura_Maths::Min(0, -1));
    ASURA_UNITTEST_CHECK_EQUAL(-1, Asura_Maths::Min(-1, 0));
    ASURA_UNITTEST_CHECK_EQUAL(-2, Asura_Maths::Min(-2, -1));
    ASURA_UNITTEST_CHECK_EQUAL(-2, Asura_Maths::Min(-1, -2));
    ASURA_UNITTEST_CHECK_EQUAL(-999, Asura_Maths::Min(-998, -999));

    ASURA_UNITTEST_CHECK_EQUAL(1, Asura_Maths::Max(0, 1));
    ASURA_UNITTEST_CHECK_EQUAL(1, Asura_Maths::Max(1, 0));
    ASURA_UNITTEST_CHECK_EQUAL(0, Asura_Maths::Max(0, 0));
    ASURA_UNITTEST_CHECK_EQUAL(1, Asura_Maths::Max(1, 1));
    ASURA_UNITTEST_CHECK_EQUAL(2, Asura_Maths::Max(1, 2));
    ASURA_UNITTEST_CHECK_EQUAL(2, Asura_Maths::Max(2, 1));
    ASURA_UNITTEST_CHECK_EQUAL(999, Asura_Maths::Max(998, 999));
    ASURA_UNITTEST_CHECK_EQUAL(0, Asura_Maths::Max(0, -1));
    ASURA_UNITTEST_CHECK_EQUAL(0, Asura_Maths::Max(-1, 0));
    ASURA_UNITTEST_CHECK_EQUAL(-1, Asura_Maths::Max(-2, -1));
    ASURA_UNITTEST_CHECK_EQUAL(-1, Asura_Maths::Max(-1, -2));
    ASURA_UNITTEST_CHECK_EQUAL(-998, Asura_Maths::Max(-998, -999));
}

// match: 0x012FB7E0
void Asura_MathsPowerTest::PerformTest() {
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::Power(0.0f, 0.0f));

    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::Power(1.0f, 0.0f));
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::Power(1.0f, 1.0f));
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::Power(1.0f, 2.0f));

    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::Power(2.0f, 0.0f));
    ASURA_UNITTEST_CHECK_EQUAL(2.0f, Asura_Maths::Power(2.0f, 1.0f));
    ASURA_UNITTEST_CHECK_EQUAL(4.0f, Asura_Maths::Power(2.0f, 2.0f));
    ASURA_UNITTEST_CHECK_EQUAL(8.0f, Asura_Maths::Power(2.0f, 3.0f));

    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::Power(3.0f, 0.0f));
    ASURA_UNITTEST_CHECK_EQUAL(3.0f, Asura_Maths::Power(3.0f, 1.0f));
    ASURA_UNITTEST_CHECK_FLOAT(9.0f, Asura_Maths::Power(3.0f, 2.0f), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(27.0f, Asura_Maths::Power(3.0f, 3.0f), fEPSILON);

    ASURA_UNITTEST_CHECK_FLOAT(2.0f, Asura_Maths::Power(4.0f, 0.5f), 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, Asura_Maths::Power(8.0f, 1.0f / 3.0f), 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, Asura_Maths::Power(16.0f, 0.25f), 0.000001f);

    ASURA_UNITTEST_CHECK_FLOAT(3.0f, Asura_Maths::Power(9.0f, 0.5f), 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(3.0f, Asura_Maths::Power(27.0f, 1.0f / 3.0f), 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(3.0f, Asura_Maths::Power(81.0f, 0.25f), 0.000001f);

    ASURA_UNITTEST_CHECK_FLOAT(1.626707f, Asura_Maths::Power(1.5f, 1.2f), 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.764118f, Asura_Maths::Power(1.5f, 1.4f), 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.913136f, Asura_Maths::Power(1.5f, 1.6f), 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(2.074742f, Asura_Maths::Power(1.5f, 1.8f), 0.000001f);

}
// match: 0x012FD1C0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_MathsClampToRangeTest::PerformTest()
{
    ASURA_UNITTEST_CHECK_EQUAL(3, Asura_Maths::ClampToRange(1, 3, 5));
    ASURA_UNITTEST_CHECK_EQUAL(20, Asura_Maths::ClampToRange(192, 12, 20));
    ASURA_UNITTEST_CHECK_EQUAL(7, Asura_Maths::ClampToRange(7, 1, 10));
    ASURA_UNITTEST_CHECK_EQUAL(12.0f, Asura_Maths::ClampToRange(2.0f, 12.0f, 15.0f));
    ASURA_UNITTEST_CHECK_EQUAL(12.0f, Asura_Maths::ClampToRange(22.0f, 2.0f, 12.0f));
    ASURA_UNITTEST_CHECK_EQUAL(12.0f, Asura_Maths::ClampToRange(12.0f, 2.0f, 15.0f));
}

// match: 0x012FDAD0
void Asura_MathsSmoothStepTest::PerformTest() {
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, Asura_Maths::SmoothStep<float>(1.0f, 2.0f, 3.0f));
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, Asura_Maths::SmoothStep<float>(2.0f, 2.0f, 3.0f));
    ASURA_UNITTEST_CHECK(Asura_Maths::SmoothStep<float>(2.1f, 2.0f, 3.0f) > Asura_Maths::SmoothStep<float>(2.0f, 2.0f, 3.0f));
    ASURA_UNITTEST_CHECK(Asura_Maths::SmoothStep<float>(2.2f, 2.0f, 3.0f) > Asura_Maths::SmoothStep<float>(2.1f, 2.0f, 3.0f));
    ASURA_UNITTEST_CHECK(Asura_Maths::SmoothStep<float>(2.3f, 2.0f, 3.0f) > Asura_Maths::SmoothStep<float>(2.2f, 2.0f, 3.0f));
    ASURA_UNITTEST_CHECK(Asura_Maths::SmoothStep<float>(2.4f, 2.0f, 3.0f) > Asura_Maths::SmoothStep<float>(2.3f, 2.0f, 3.0f));
    ASURA_UNITTEST_CHECK(Asura_Maths::SmoothStep<float>(2.5f, 2.0f, 3.0f) > Asura_Maths::SmoothStep<float>(2.4f, 2.0f, 3.0f));
    ASURA_UNITTEST_CHECK(Asura_Maths::SmoothStep<float>(2.6f, 2.0f, 3.0f) > Asura_Maths::SmoothStep<float>(2.5f, 2.0f, 3.0f));
    ASURA_UNITTEST_CHECK(Asura_Maths::SmoothStep<float>(2.7f, 2.0f, 3.0f) > Asura_Maths::SmoothStep<float>(2.6f, 2.0f, 3.0f));
    ASURA_UNITTEST_CHECK(Asura_Maths::SmoothStep<float>(2.8f, 2.0f, 3.0f) > Asura_Maths::SmoothStep<float>(2.7f, 2.0f, 3.0f));
    ASURA_UNITTEST_CHECK(Asura_Maths::SmoothStep<float>(2.9f, 2.0f, 3.0f) > Asura_Maths::SmoothStep<float>(2.8f, 2.0f, 3.0f));
    ASURA_UNITTEST_CHECK(Asura_Maths::SmoothStep<float>(3.0f, 2.0f, 3.0f) > Asura_Maths::SmoothStep<float>(2.9f, 2.0f, 3.0f));
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::SmoothStep<float>(3.0f, 2.0f, 3.0f));
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, Asura_Maths::SmoothStep<float>(4.0f, 2.0f, 3.0f));
}


// match: 0x012FEFA0
void Asura_MathsSortTest::PerformTest()
{


    int iA = 10;
    int iB = -3;
    Asura_Maths::Sort(iA, iB);
    ASURA_UNITTEST_CHECK_EQUAL(iA, -3);
    ASURA_UNITTEST_CHECK_EQUAL(iB, 10);

    iA = 5;
    iB = 5;
    Asura_Maths::Sort(iA, iB);
    ASURA_UNITTEST_CHECK_EQUAL(iA, 5);
    ASURA_UNITTEST_CHECK_EQUAL(iB, 5);



    float fA = 0.0f;
    float fB = 1.0f;
    Asura_Maths::Sort(fA, fB);
    ASURA_UNITTEST_CHECK_FLOAT(fA, 0.0f, 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(fB, 1.0f, 0.000001f);

    fA = 100.0f;
    fB = 50.0f;
    Asura_Maths::Sort(fA, fB);
    ASURA_UNITTEST_CHECK_FLOAT(fA, 50.0f, 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(fB, 100.0f, 0.000001f);
}
// match: 0x012FF870
void Asura_MathsFtoDTest::PerformTest()
{










    char szTestBfr[32];
    float fTestValue = 1.1875f;
    Asura_PrintfToBfr(szTestBfr, "%6.4f", sizeof(szTestBfr), true, Asura_Maths::FtoD(fTestValue));
    ASURA_UNITTEST_CHECK(!strcmp(szTestBfr, "1.1875"));

    fTestValue = 0.0f;
    Asura_PrintfToBfr(szTestBfr, "%3.1f", sizeof(szTestBfr), true, Asura_Maths::FtoD(fTestValue));
    ASURA_UNITTEST_CHECK(!strcmp(szTestBfr, "0.0"));

    fTestValue = -8.046875f;
    Asura_PrintfToBfr(szTestBfr, "%9.6f", sizeof(szTestBfr), true, Asura_Maths::FtoD(fTestValue));
    ASURA_UNITTEST_CHECK(!strcmp(szTestBfr, "-8.046875"));
}
// match: 0x012FFC20
void Asura_MathsFloorTest::PerformTest()
{
    ASURA_UNITTEST_CHECK(0.0f == Asura_Maths::Floor( 0.0f ));
    ASURA_UNITTEST_CHECK(0.0f == Asura_Maths::Floor( 0.1f ));
    ASURA_UNITTEST_CHECK(1.0f == Asura_Maths::Floor( 1.0f ));
    ASURA_UNITTEST_CHECK(2.0f == Asura_Maths::Floor( 2.1f ));
    ASURA_UNITTEST_CHECK(3.0f == Asura_Maths::Floor( 3.9f ));
    ASURA_UNITTEST_CHECK(-1.0f == Asura_Maths::Floor( -0.1f ));
    ASURA_UNITTEST_CHECK(-1.0f == Asura_Maths::Floor( -1.0f ));
    ASURA_UNITTEST_CHECK(-2.0f == Asura_Maths::Floor( -1.8f ));
}

// match: 0x013002B0
void Asura_MathsCeilTest::PerformTest() {
    ASURA_UNITTEST_CHECK(0.0f == Asura_Maths::Ceil( 0.0f ));
    ASURA_UNITTEST_CHECK(1.0f == Asura_Maths::Ceil( 0.1f ));
    ASURA_UNITTEST_CHECK(1.0f == Asura_Maths::Ceil( 1.0f ));
    ASURA_UNITTEST_CHECK(2.0f == Asura_Maths::Ceil( 1.1f ));
    ASURA_UNITTEST_CHECK(3.0f == Asura_Maths::Ceil( 2.9f ));
    ASURA_UNITTEST_CHECK(0.0f == Asura_Maths::Ceil( -0.1f ));
    ASURA_UNITTEST_CHECK(-1.0f == Asura_Maths::Ceil( -1.0f ));
    ASURA_UNITTEST_CHECK(-2.0f == Asura_Maths::Ceil( -2.8f ));
}

// match: 0x01300940
void Asura_MathsRoundTest::PerformTest() {
    ASURA_UNITTEST_CHECK(0.0f == Asura_Maths::Round( 0.0f ));
    ASURA_UNITTEST_CHECK(1.0f == Asura_Maths::Round( 0.5f ));
    ASURA_UNITTEST_CHECK(1.0f == Asura_Maths::Round( 1.1f ));
    ASURA_UNITTEST_CHECK(1.0f == Asura_Maths::Round( 1.0f ));
    ASURA_UNITTEST_CHECK(2.0f == Asura_Maths::Round( 2.1f ));
    ASURA_UNITTEST_CHECK(3.0f == Asura_Maths::Round( 2.5f ));
    ASURA_UNITTEST_CHECK(3.0f == Asura_Maths::Round( 2.9f ));
    ASURA_UNITTEST_CHECK(0.0f == Asura_Maths::Round( -0.1f ));
    ASURA_UNITTEST_CHECK(0.0f == Asura_Maths::Round( -0.5f ));
    ASURA_UNITTEST_CHECK(-1.0f == Asura_Maths::Round( -0.51f ));
    ASURA_UNITTEST_CHECK(-2.0f == Asura_Maths::Round( -2.49f ));
}

// match: 0x01301210
void Asura_MathsFloatModTest::PerformTest() {
    ASURA_UNITTEST_CHECK_FLOAT(0.3f, Asura_Maths::FloatMod(4.3f, 1.0f), 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(0.1f, Asura_Maths::FloatMod(5.5f, 0.2f), 0.000001f);
}
// match: 0x01301590
void Asura_MathsLerpTest::PerformTest()
{
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, Asura_Maths::Lerp(0.0f, 2.0f, 0.5f), 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(0.8f, Asura_Maths::Lerp(0.0f, 1.0f, 0.8f), 0.000001f);
}

// match: 0x013019E0
void Asura_MathsNaNTest::PerformTest()
{














    if (std::numeric_limits<float>::has_quiet_NaN) {

        ASURA_UNITTEST_CHECK(Asura_Maths::IsNaN( std::numeric_limits<float>::quiet_NaN() ));
    }

    if (std::numeric_limits<float>::has_infinity) {

        ASURA_UNITTEST_CHECK(!Asura_Maths::IsNaN( std::numeric_limits<float>::infinity() ));
    }


    ASURA_UNITTEST_CHECK(!Asura_Maths::IsNaN( 0.0f ));

}




// match: 0x01301CF0
void Asura_MathsIsPowerOf2Test::PerformTest()
{
    ASURA_UNITTEST_CHECK(Asura_Maths::IsPowerOf2(1u << 0));
    ASURA_UNITTEST_CHECK(Asura_Maths::IsPowerOf2(1u << 31));

    ASURA_UNITTEST_CHECK(!Asura_Maths::IsPowerOf2(7));
    ASURA_UNITTEST_CHECK(!Asura_Maths::IsPowerOf2(38127613));
}
// match: 0x01302040
void Asura_MathsIntegerPowerTest::PerformTest()
{
    ASURA_UNITTEST_CHECK(Asura_Maths::Power( 1u , 0u ) == 1u);
    ASURA_UNITTEST_CHECK(Asura_Maths::Power( 1u , 1u ) == 1u);
    ASURA_UNITTEST_CHECK(Asura_Maths::Power( 1u , 10u ) == 1u);
    ASURA_UNITTEST_CHECK(Asura_Maths::Power( 2u , 0u ) == 1u);
    ASURA_UNITTEST_CHECK(Asura_Maths::Power( 2u , 1u ) == 2u);
    ASURA_UNITTEST_CHECK(Asura_Maths::Power( 2u , 2u ) == 4u);
    ASURA_UNITTEST_CHECK(Asura_Maths::Power( 2u , 8u ) == 256u);
    ASURA_UNITTEST_CHECK(Asura_Maths::Power( 2u , 31u ) == 2147483648u);
    ASURA_UNITTEST_CHECK(Asura_Maths::Power( 7u , 10u ) == 282475249u);
    ASURA_UNITTEST_CHECK(Asura_Maths::Power( 5u , 9u ) == 1953125u);
    ASURA_UNITTEST_CHECK(Asura_Maths::Power( 46u, 2u ) == 2116u);
}
// match: 0x01302870
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_MathsFloorLog2Test::PerformTest()
{
    ASURA_UNITTEST_CHECK_EQUAL(5, Asura_Maths::GetFloorLog2(50u));
    ASURA_UNITTEST_CHECK_EQUAL(10, Asura_Maths::GetFloorLog2(1024u));
}
// match: 0x01302AE0
void Asura_MathsCeilLog2Test::PerformTest()
{
    ASURA_UNITTEST_CHECK_EQUAL(6, Asura_Maths::GetCeilLog2(50u));
}
// match: 0x01302C70
void Asura_MathsFloorPow2Test::PerformTest()
{
    ASURA_UNITTEST_CHECK_EQUAL(8, Asura_Maths::GetFloorPow2(10u));
    ASURA_UNITTEST_CHECK_EQUAL(1024, Asura_Maths::GetFloorPow2(2000u));
}

// match: 0x01302F10
void Asura_MathsCeilPow2Test::PerformTest() {
    ASURA_UNITTEST_CHECK_EQUAL(16, Asura_Maths::GetCeilPow2(10u));
    ASURA_UNITTEST_CHECK_EQUAL(256, Asura_Maths::GetCeilPow2(129u));
}


// match: 0x013031B0
void Asura_RandomFloatsTest::PerformTest()
{























}


// match: 0x013031F0
void AngleToRangeRadiansToZeroCentredRangeTest::PerformTest()
{
    const float fEpsilon = 0.001f;
    const float fDelta = 0.1f;
    const float fPi = Pi;
    const float fLessThanPi = fPi - fDelta;
    const float fMoreThanPi = fPi + fDelta;

    ASURA_UNITTEST_CHECK_FLOAT(-fDelta, Asura_Maths::RadiansToZeroCentredRange(-fDelta), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Maths::RadiansToZeroCentredRange(0.0f), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fDelta, Asura_Maths::RadiansToZeroCentredRange(fDelta), fEpsilon);

    ASURA_UNITTEST_CHECK_FLOAT(fLessThanPi, Asura_Maths::RadiansToZeroCentredRange(fLessThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(-fPi, Asura_Maths::RadiansToZeroCentredRange(fPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(-fLessThanPi, Asura_Maths::RadiansToZeroCentredRange(fMoreThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(-fDelta, Asura_Maths::RadiansToZeroCentredRange(fPi + fLessThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Maths::RadiansToZeroCentredRange(fPi + fPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fDelta, Asura_Maths::RadiansToZeroCentredRange(fPi + fMoreThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fLessThanPi, Asura_Maths::RadiansToZeroCentredRange(fPi + fPi + fLessThanPi), fEpsilon);

    float fPiTest = Asura_Maths::RadiansToZeroCentredRange(fPi + fPi + fPi);
    ASURA_UNITTEST_CHECK(fPiTest >= -fPi && fPiTest < fPi);
    if (fPiTest < 0.0f) {

        ASURA_UNITTEST_CHECK_FLOAT(-fPi, fPiTest, fEpsilon);
    } else {

        ASURA_UNITTEST_CHECK_FLOAT(fPi, fPiTest, fEpsilon);
    }

    ASURA_UNITTEST_CHECK_FLOAT(-fLessThanPi, Asura_Maths::RadiansToZeroCentredRange(fPi + fPi + fMoreThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(-fDelta, Asura_Maths::RadiansToZeroCentredRange(fPi + fPi + fPi + fLessThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Maths::RadiansToZeroCentredRange(fPi + fPi + fPi + fPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fDelta, Asura_Maths::RadiansToZeroCentredRange(fPi + fPi + fPi + fMoreThanPi), fEpsilon);

    ASURA_UNITTEST_CHECK_FLOAT(-fLessThanPi, Asura_Maths::RadiansToZeroCentredRange(-fLessThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(-fPi, Asura_Maths::RadiansToZeroCentredRange(-fPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fLessThanPi, Asura_Maths::RadiansToZeroCentredRange(-fMoreThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fDelta, Asura_Maths::RadiansToZeroCentredRange(-fPi - fLessThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Maths::RadiansToZeroCentredRange(-fPi - fPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(-fDelta, Asura_Maths::RadiansToZeroCentredRange(-fPi - fMoreThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(-fLessThanPi, Asura_Maths::RadiansToZeroCentredRange(-fPi - fPi - fLessThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(-fPi, Asura_Maths::RadiansToZeroCentredRange(-fPi - fPi - fPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fLessThanPi, Asura_Maths::RadiansToZeroCentredRange(-fPi - fPi - fMoreThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fDelta, Asura_Maths::RadiansToZeroCentredRange(-fPi - fPi - fPi - fLessThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Maths::RadiansToZeroCentredRange(-fPi - fPi - fPi - fPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(-fDelta, Asura_Maths::RadiansToZeroCentredRange(-fPi - fPi - fPi - fMoreThanPi), fEpsilon);
}

// match: 0x01305770
void AngleToRangeRadiansToZeroMinimumRangeTest::PerformTest() {
    const float fEpsilon = 0.001f;
    const float fDelta = 0.1f;
    const float fPi = Pi;
    const float fLessThanPi = fPi - fDelta;
    const float fMoreThanPi = fPi + fDelta;

    ASURA_UNITTEST_CHECK_FLOAT(fPi + fLessThanPi, Asura_Maths::RadiansToZeroMinimumRange(-fDelta), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Maths::RadiansToZeroMinimumRange(0.0f), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fDelta, Asura_Maths::RadiansToZeroMinimumRange(fDelta), fEpsilon);

    ASURA_UNITTEST_CHECK_FLOAT(fLessThanPi, Asura_Maths::RadiansToZeroMinimumRange(fLessThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fPi, Asura_Maths::RadiansToZeroMinimumRange(fPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fMoreThanPi, Asura_Maths::RadiansToZeroMinimumRange(fMoreThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fPi + fLessThanPi, Asura_Maths::RadiansToZeroMinimumRange(fPi + fLessThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Maths::RadiansToZeroMinimumRange(fPi + fPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fDelta, Asura_Maths::RadiansToZeroMinimumRange(fPi + fMoreThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fLessThanPi, Asura_Maths::RadiansToZeroMinimumRange(fPi + fPi + fLessThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fPi, Asura_Maths::RadiansToZeroMinimumRange(fPi + fPi + fPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fMoreThanPi, Asura_Maths::RadiansToZeroMinimumRange(fPi + fPi + fMoreThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fPi + fLessThanPi, Asura_Maths::RadiansToZeroMinimumRange(fPi + fPi + fPi + fLessThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Maths::RadiansToZeroMinimumRange(fPi + fPi + fPi + fPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fDelta, Asura_Maths::RadiansToZeroMinimumRange(fPi + fPi + fPi + fMoreThanPi), fEpsilon);

    ASURA_UNITTEST_CHECK_FLOAT(fMoreThanPi, Asura_Maths::RadiansToZeroMinimumRange(-fLessThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fPi, Asura_Maths::RadiansToZeroMinimumRange(-fPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fLessThanPi, Asura_Maths::RadiansToZeroMinimumRange(-fMoreThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fDelta, Asura_Maths::RadiansToZeroMinimumRange(-fPi - fLessThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Maths::RadiansToZeroMinimumRange(-fPi - fPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fPi + fLessThanPi, Asura_Maths::RadiansToZeroMinimumRange(-fPi - fMoreThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fMoreThanPi, Asura_Maths::RadiansToZeroMinimumRange(-fPi - fPi - fLessThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fPi, Asura_Maths::RadiansToZeroMinimumRange(-fPi - fPi - fPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fLessThanPi, Asura_Maths::RadiansToZeroMinimumRange(-fPi - fPi - fMoreThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fDelta, Asura_Maths::RadiansToZeroMinimumRange(-fPi - fPi - fPi - fLessThanPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Maths::RadiansToZeroMinimumRange(-fPi - fPi - fPi - fPi), fEpsilon);
    ASURA_UNITTEST_CHECK_FLOAT(fPi + fLessThanPi, Asura_Maths::RadiansToZeroMinimumRange(-fPi - fPi - fPi - fMoreThanPi), fEpsilon);
}



// match: 0x01307AB0
void Asura_Vector_2RandomVec2Test::PerformTest()
{


    int iLoop = 100;
    float fMag = 0.0f;
    Asura_Vector_2 xVector;
    Asura_Vector_2 xVectorSum(0.0f, 0.0f);
    float afQuad[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

    for (int i = 0; i < iLoop; ++i) {

        xVector = xVector.RandomVector();
        fMag += xVector.Magnitude();
        xVectorSum = xVectorSum + xVector;

        int iQuad = 0;
        if (xVector[0] > 0.0f && xVector[1] > 0.0f) { iQuad = 0; }
        if (xVector[0] > 0.0f && xVector[1] < 0.0f) { iQuad = 1; }
        if (xVector[0] < 0.0f && xVector[1] > 0.0f) { iQuad = 2; }
        if (xVector[0] < 0.0f && xVector[1] < 0.0f) { iQuad = 3; }
        afQuad[iQuad] += 1.0f;
    }

    float fDen = 1.0f / powf(2.0f, 1.0f / 2.0f);
    fMag /= static_cast<float>(iLoop);
    ASURA_UNITTEST_CHECK_FLOAT(fMag, fDen, 0.75f);

    ASURA_UNITTEST_CHECK_DISTRIBUTION(afQuad, 4);
}




// match: 0x013080D0
void Asura_Vector_2ConstructorsTest::PerformTest()
{
    Asura_Vector_2 xVector1(2.0f, 1.0f);
    Asura_Vector_2 xVector2(xVector1);
    ASURA_UNITTEST_CHECK(xVector1 == xVector2);
}

// match: 0x01308250
void Asura_Vector_2BinaryOperatorsTest::PerformTest() {
    Asura_Vector_2 xVector1(2.0f, 2.0f);
    ASURA_UNITTEST_CHECK(xVec56 == xVector1 + xVec34);
    xVector1.x = 4.0f;
    xVector1.y = 6.0f;
    ASURA_UNITTEST_CHECK(xVec34 == xVector1 - xVec12);
    xVector1.x = 1.5f;
    xVector1.y = 2.0f;
    ASURA_UNITTEST_CHECK(xVec34 == xVector1 * 2.0f);
    Asura_Vector_2 xVector2(4.0f, 4.0f);
    xVector2 += xVec12;
    ASURA_UNITTEST_CHECK(xVec56 == xVector2);
    xVector2.x = 4.0f;
    xVector2 -= xVec12;
    ASURA_UNITTEST_CHECK(xVec34 == xVector2);
    xVector2 /= 2.0f;
    ASURA_UNITTEST_CHECK(Asura_Vector_2(1.5f,2.0f)==xVector2);
    ASURA_UNITTEST_CHECK(xVec34 != xVec12);
}
// match: 0x01308980
void Asura_Vector_2DotProductTest::PerformTest()
{
    ASURA_UNITTEST_CHECK_FLOAT(11.0f, xVec12 * xVec34, 0.000001f);
}
// match: 0x01308AE0
void Asura_Vector_2MagnitudeTest::PerformTest()
{
    ASURA_UNITTEST_CHECK_FLOAT(5.0f, xVec34.Magnitude(), 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(5.0f, xVec12.MagnitudeSquared(), 0.000001f);

    Asura_Vector_2 xVector1(2.0f, 0.0f);
    xVector1.Normalise();

    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVector1.Magnitude(), 0.000001f);
}
// match: 0x01308ED0
void Asura_Vector_2ZeroTest::PerformTest()
{
    Asura_Vector_2 xVector1(xVec56);
    xVector1.Zero();
    Asura_Vector_2 xZeroVector(0.0f, 0.0f);
    ASURA_UNITTEST_CHECK(xVector1 == xZeroVector);
}













// match: 0x01309050
void Asura_Vector_3ConstructorsTest::PerformTest()
{

    float afFloats[3] = { 1.0f, 2.0f, 3.0f };
    Asura_Vector_3 xVectorFromFloats(afFloats);
    ASURA_UNITTEST_CHECK(xVec123 == xVectorFromFloats);


    Asura_Vector_3 xVectorFromOtherVec(xVec123);
    ASURA_UNITTEST_CHECK(xVec123 == xVectorFromOtherVec);


    Asura_Vector_3 xVectorFrom3Floats(1.0f, 2.0f, 3.0f);
    ASURA_UNITTEST_CHECK(xVec123 == xVectorFrom3Floats);
}
// match: 0x013093E0
void Asura_Vector_3AssignmentTest::PerformTest()
{

    Asura_AVector3 xVector3(1.0f, 2.0f, 3.0f);
    Asura_Vector_3 xVectorFromOtherVec(0.0f, 0.0f, 0.0f);
    xVectorFromOtherVec = xVector3;
    ASURA_UNITTEST_CHECK(xVec123 == xVectorFromOtherVec);


    Asura_AVector3 xVector4(1.0f, 2.0f, 3.0f);
    Asura_Vector_3 xVectorFromVec4(0.0f, 0.0f, 0.0f);
    xVectorFromVec4 = xVector4;
    ASURA_UNITTEST_CHECK(xVec123 == xVectorFromVec4);
}
// match: 0x013096F0
void Asura_Vector_3PlusEqualsTest::PerformTest()
{
    Asura_Vector_3 xVector;
    xVector.Zero();
    xVector += xVec100;
    ASURA_UNITTEST_CHECK(xVector == xVec100);
    xVector += xVec010;
    xVector += xVec001;
    ASURA_UNITTEST_CHECK(xVector == xVec111);
    xVector = xVec123;
    xVector += xVecMinus123;
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroVector3);
}
// match: 0x013099F0
void Asura_Vector_3MinusEqualsTest::PerformTest()
{
    Asura_Vector_3 xVector;
    xVector.Zero();
    xVector -= xVec100;
    xVector -= xVec010;
    xVector -= xVec001;
    ASURA_UNITTEST_CHECK(xVector == xVecMinus111);

    xVector = xVec123;
    xVector -= xVec123;
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroVector3);
}
// match: 0x01309C40
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Vector_3TimesEqualsTest::PerformTest() {
    Asura_Vector_3 xVector(xVec123);
    xVector *= 2.0f;
    ASURA_UNITTEST_CHECK(xVector == xVec246);

    xVector = xVec123;
    xVector *= -1.0f;
    ASURA_UNITTEST_CHECK(xVector == xVecMinus123);

    xVector = xVec123;
    xVector *= 0.0f;
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroVector3);
}
// match: 0x01309F40
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Vector_3DivideEqualsTest::PerformTest() {
    Asura_Vector_3 xVector(xVec246);
    xVector /= 2.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec123));

    xVector = xVec123;
    xVector /= -1.0f;
    ASURA_UNITTEST_CHECK(xVector == xVecMinus123);

    xVector = xVec123;
    xVector /= 1.0f;
    ASURA_UNITTEST_CHECK(xVector == xVec123);
}
// match: 0x0130A250
void Asura_Vector_3UnaryMinusTest::PerformTest()
{
    ASURA_UNITTEST_CHECK(-xVec123 == xVecMinus123);
}
// match: 0x0130A360
void Asura_Vector_3AdditionTest::PerformTest()
{
    Asura_Vector_3 xVector;
    xVector = xVec123 + xVec123;
    ASURA_UNITTEST_CHECK(xVector == xVec246);

    xVector = xVec123 + xVecMinus123;
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroVector3);

    xVector = xVec123 + Asura_Maths::ZeroVector3;
    ASURA_UNITTEST_CHECK(xVector == xVec123);

    xVector = xVec100 + xVec010 + xVec001;
    ASURA_UNITTEST_CHECK(xVector == xVec111);
}

// match: 0x0130A760
void Asura_Vector_3SubtractionTest::PerformTest() {
    Asura_Vector_3 xVector;
    xVector = Asura_Maths::ZeroVector3 - xVec100 - xVec010 - xVec001;
    ASURA_UNITTEST_CHECK(xVector == xVecMinus111);

    xVector = xVec123 - xVec123;
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroVector3);

    xVector = xVec123 - xVecMinus123;
    ASURA_UNITTEST_CHECK(xVector == xVec246);
}

// match: 0x0130AAA0
void Asura_Vector_3ScalarMultiplicationTest::PerformTest() {
    Asura_Vector_3 xVector;
    xVector = xVec123 * 2.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec246));

    xVector = xVec123 * -1.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVecMinus123));

    xVector = xVec123 * 0.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(Asura_Maths::ZeroVector3));
}
// match: 0x0130ADE0
void Asura_Vector_3ScalarDivisionTest::PerformTest()
{
    Asura_Vector_3 xVector;
    xVector = xVec246 / 2.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec123));

    xVector = xVec123 / -1.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVecMinus123));

    xVector = xVec123 / 1.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec123));
}

// match: 0x0130B120
void Asura_Vector_3DotProductTest::PerformTest() {
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, xVec001 * xVec100, 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, xVec010 * xVec100, 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, xVec100 * xVec010, 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec100 * xVec100, 0.0f);

    Asura_Vector_3 xVector(xVec456);
    xVector.Normalise();
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVector * xVector, 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(6.0f, xVec123 * xVec111, 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec123 * xVec100, 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xVec123 * xVec010, 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(3.0f, xVec123 * xVec001, 0.000001f);
}

// match: 0x0130BC10
void Asura_Vector_3CrossProductTest::PerformTest() {
    ASURA_UNITTEST_CHECK(xVec100.ApproximatelyEquals(xVec010 ^ xVec001));
    ASURA_UNITTEST_CHECK(xVec010.ApproximatelyEquals(xVec001 ^ xVec100));
    ASURA_UNITTEST_CHECK(xVec001.ApproximatelyEquals(xVec100 ^ xVec010));
    ASURA_UNITTEST_CHECK((xVec123 ^ xVec456) == -(xVec456 ^ xVec123));
}

// match: 0x0130BFD0
void Asura_Vector_3EqualityTest::PerformTest() {
    ASURA_UNITTEST_CHECK(xVec100 == xVec100);
    ASURA_UNITTEST_CHECK(xVec010 == xVec010);
    ASURA_UNITTEST_CHECK(xVec001 == xVec001);
    ASURA_UNITTEST_CHECK(!(xVec001 == xVec123));
    ASURA_UNITTEST_CHECK(xVecMinus123 == xVecMinus123);
    ASURA_UNITTEST_CHECK(!(xVec123 == xVecMinus123));
}
// match: 0x0130C440
void Asura_Vector_3ApproximateEqualityTest::PerformTest()
{
    Asura_Vector_3 xVec1(0.1f, 0.2f, 0.3f);
    Asura_Vector_3 xVec2(0.1001f, 0.2001f, 0.30001f);
    Asura_Vector_3 xVec3(1.001f, 0.2001f, 0.30001f);

    ASURA_UNITTEST_CHECK(xVec1.ApproximatelyEquals(xVec2));
    ASURA_UNITTEST_CHECK(!xVec1.ApproximatelyEquals(xVec3));
}
// match: 0x0130C6F0
void Asura_Vector_3InequalityTest::PerformTest()
{
    ASURA_UNITTEST_CHECK(!(xVec100 != xVec100));
    ASURA_UNITTEST_CHECK(!(xVec010 != xVec010));
    ASURA_UNITTEST_CHECK(!(xVec001 != xVec001));
    ASURA_UNITTEST_CHECK(xVec001 != xVec123);
    ASURA_UNITTEST_CHECK(!(xVecMinus123 != xVecMinus123));
    ASURA_UNITTEST_CHECK(xVec123 != xVecMinus123);
}
// match: 0x0130CB60
void Asura_Vector_3VectorMultiplyTest::PerformTest()
{
    ASURA_UNITTEST_CHECK((xVec100.Vector_Multiply( xVec100 )) == xVec100);
    ASURA_UNITTEST_CHECK((xVec010.Vector_Multiply( xVec010 )) == xVec010);
    ASURA_UNITTEST_CHECK((xVec001.Vector_Multiply( xVec001 )) == xVec001);
    ASURA_UNITTEST_CHECK((xVec123.Vector_Multiply( xVec001 )) == Asura_Vector_3(0.0f, 0.0f, 3.0f));
    ASURA_UNITTEST_CHECK((xVec123.Vector_Multiply( xVec010 )) == Asura_Vector_3(0.0f, 2.0f, 0.0f));
    ASURA_UNITTEST_CHECK((xVec123.Vector_Multiply( xVec100 )) == Asura_Vector_3(1.0f, 0.0f, 0.0f));
    ASURA_UNITTEST_CHECK((xVec123.Vector_Multiply( xVec123 )) == Asura_Vector_3(1.0f, 4.0f, 9.0f));
}
// match: 0x0130D1C0
void Asura_Vector_3NormaliseTest::PerformTest()
{
    Asura_Vector_3 xVector(xVec001);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVector.Normalise(), 0.0001f);
    ASURA_UNITTEST_CHECK(xVector == xVec001);
    xVector = xVec010;
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVector.Normalise(), 0.0001f);
    ASURA_UNITTEST_CHECK(xVector == xVec010);
    xVector = xVec100;
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVector.Normalise(), 0.0001f);
    ASURA_UNITTEST_CHECK(xVector == xVec100);

    xVector = Asura_Vector_3(2.0f, 0.0f, 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xVector.Normalise(), 0.0001f);
    ASURA_UNITTEST_CHECK(xVector == xVec100);
    xVector = Asura_Vector_3(0.0f, 2.0f, 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xVector.Normalise(), 0.0001f);
    ASURA_UNITTEST_CHECK(xVector == xVec010);
    xVector = Asura_Vector_3(0.0f, 0.0f, 2.0f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xVector.Normalise(), 0.0001f);
    ASURA_UNITTEST_CHECK(xVector == xVec001);

    xVector = xVec456;
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Sqrt(77.0f), xVector.Normalise(), 0.0001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVector.Magnitude(), 0.001f);
}
// match: 0x0130E040
void Asura_Vector_3MagnitudeTest::PerformTest()
{
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec001.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec010.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec100.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Sqrt(3.0f), xVec111.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Sqrt(56.0f), xVec246.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Sqrt(14.0f), xVec123.Magnitude(), 0.001f);
}

// match: 0x0130E740
void Asura_Vector_3MagnitudeSquaredTest::PerformTest() {
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec001.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec010.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec100.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(3.0f, xVec111.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(56.0f, xVec246.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(14.0f, xVec123.MagnitudeSquared(), 0.001f);
}
// match: 0x0130EE20
void Asura_Vector_3LerpTest::PerformTest()
{
    Asura_Vector_3 xStartPoint(0.0f, 0.0f, 0.0f);
    Asura_Vector_3 xEndPoint(2.0f, 2.0f, 2.0f);
    Asura_Vector_3 xTarget(1.0f, 1.0f, 1.0f);
    xStartPoint.Lerp(xEndPoint, 0.5f);
    ASURA_UNITTEST_CHECK(xTarget == xStartPoint);
    xStartPoint.Lerp(xTarget - xTarget, xEndPoint, 0.5f);
    ASURA_UNITTEST_CHECK(xTarget == xStartPoint);
}
// match: 0x0130F100
void Asura_Vector_3ZeroTest::PerformTest()
{
    Asura_Vector_3 xVector(xVec001);
    xVector.Zero();
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroVector3);
    xVector = xVec010;
    xVector.Zero();
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroVector3);
    xVector = xVec100;
    xVector.Zero();
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroVector3);
    xVector = xVec456;
    xVector.Zero();
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroVector3);
}

// match: 0x0130F4B0
void Asura_Vector_3GetXYZTest::PerformTest() {
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec123.GetX(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xVec123.GetY(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(3.0f, xVec123.GetZ(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(4.0f, xVec456.GetX(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(5.0f, xVec456.GetY(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(6.0f, xVec456.GetZ(), 0.0f);
}

// match: 0x0130FB70
void Asura_Vector_3SetXYZTest::PerformTest() {
    Asura_Vector_3 xVec;

    xVec.Zero();
    xVec.SetX(1.0f);
    ASURA_UNITTEST_CHECK(xVec == xVec100);

    xVec.Zero();
    xVec.SetY(1.0f);
    ASURA_UNITTEST_CHECK(xVec == xVec010);

    xVec.Zero();
    xVec.SetZ(1.0f);
    ASURA_UNITTEST_CHECK(xVec == xVec001);

    xVec.Zero();
    xVec.SetX(4.0f);
    xVec.SetY(5.0f);
    xVec.SetZ(6.0f);
    ASURA_UNITTEST_CHECK(xVec == xVec456);
}
// match: 0x0130FF50
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Vector_3GetElementTest::PerformTest() {
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec123.GetElement(0u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xVec123.GetElement(1u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(3.0f, xVec123.GetElement(2u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(4.0f, xVec456.GetElement(0u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(5.0f, xVec456.GetElement(1u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(6.0f, xVec456.GetElement(2u), 0.0f);
}
// match: 0x01310620
void Asura_Vector_3SetElementTest::PerformTest()
{
    Asura_Vector_3 xVec;

    xVec.Zero();
    xVec.SetElement(0u, 1.0f);
    ASURA_UNITTEST_CHECK(xVec == xVec100);

    xVec.Zero();
    xVec.SetElement(1u, 1.0f);
    ASURA_UNITTEST_CHECK(xVec == xVec010);

    xVec.Zero();
    xVec.SetElement(2u, 1.0f);
    ASURA_UNITTEST_CHECK(xVec == xVec001);

    xVec.Zero();
    xVec.SetElement(0u, 4.0f);
    xVec.SetElement(1u, 5.0f);
    xVec.SetElement(2u, 6.0f);
    ASURA_UNITTEST_CHECK(xVec == xVec456);
}

// match: 0x01310A10
void Asura_Vector_3RandomVec3Test::PerformTest()
{


    int iLoop = 100;
    float fMag = 0.0f;
    Asura_Vector_3 xVector;
    Asura_Vector_3 xVectorSum(0.0f, 0.0f, 0.0f);
    float afOct[8] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };

    for (int i = 0; i < iLoop; ++i) {

        xVector = xVector.RandomVector();
        fMag += xVector.Magnitude();
        xVectorSum = xVectorSum + xVector;

        int iOct = 0;
        if (xVector[0] > 0.0f && xVector[1] > 0.0f && xVector[2] > 0.0f) { iOct = 0; }
        if (xVector[0] > 0.0f && xVector[1] > 0.0f && xVector[2] < 0.0f) { iOct = 1; }
        if (xVector[0] > 0.0f && xVector[1] < 0.0f && xVector[2] > 0.0f) { iOct = 2; }
        if (xVector[0] > 0.0f && xVector[1] < 0.0f && xVector[2] < 0.0f) { iOct = 3; }
        if (xVector[0] < 0.0f && xVector[1] > 0.0f && xVector[2] > 0.0f) { iOct = 4; }
        if (xVector[0] < 0.0f && xVector[1] < 0.0f && xVector[2] > 0.0f) { iOct = 5; }
        if (xVector[0] < 0.0f && xVector[1] > 0.0f && xVector[2] < 0.0f) { iOct = 6; }
        if (xVector[0] < 0.0f && xVector[1] < 0.0f && xVector[2] < 0.0f) { iOct = 7; }
        afOct[iOct] += 1.0f;
    }

    float fDen = 1.0f / powf(2.0f, 1.0f / 3.0f);
    fMag /= static_cast<float>(iLoop);
    ASURA_UNITTEST_CHECK_FLOAT(fMag, fDen, 0.75f);

    ASURA_UNITTEST_CHECK_DISTRIBUTION(afOct, 8);
}


// match: 0x013112F0
void Asura_Matrix_3x3ConstructorsTest::PerformTest()
{

    Asura_Matrix_3x3 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    ASURA_UNITTEST_CHECK(1.0f == xMatrix.e11);
    ASURA_UNITTEST_CHECK(2.0f == xMatrix.e12);
    ASURA_UNITTEST_CHECK(3.0f == xMatrix.e13);
    ASURA_UNITTEST_CHECK(4.0f == xMatrix.e21);
    ASURA_UNITTEST_CHECK(5.0f == xMatrix.e22);
    ASURA_UNITTEST_CHECK(6.0f == xMatrix.e23);
    ASURA_UNITTEST_CHECK(7.0f == xMatrix.e31);
    ASURA_UNITTEST_CHECK(8.0f == xMatrix.e32);
    ASURA_UNITTEST_CHECK(9.0f == xMatrix.e33);


    Asura_Matrix_3x3 xMatFromOtherMat(xMatrix);
    ASURA_UNITTEST_CHECK(xMatrix == xMatFromOtherMat);
}
// match: 0x01311AE0
void Asura_Matrix_3x3AssignmentTest::PerformTest()
{
    Asura_Matrix_3x3 xMatrix1to9(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix = xMatrix1to9;
    ASURA_UNITTEST_CHECK(xMatrix1to9 == xMatrix);
}

// match: 0x01311CC0
void Asura_Matrix_3x3ArrayOperatorsTest::PerformTest() {
    Asura_Matrix_3x3 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    ASURA_UNITTEST_CHECK(xVec123 == xMatrix[0]);
    ASURA_UNITTEST_CHECK(xVec456 == xMatrix[1]);
    ASURA_UNITTEST_CHECK(xVec789 == xMatrix[2]);
}

// match: 0x01312030
void Asura_Matrix_3x3TransposeTest::PerformTest() {
    Asura_Matrix_3x3 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    xMatrix.Transpose();
    ASURA_UNITTEST_CHECK(Asura_Matrix_3x3(1.0f, 4.0f, 7.0f, 2.0f, 5.0f, 8.0f, 3.0f, 6.0f, 9.0f) == xMatrix);

    xMatrix.Transpose();
    ASURA_UNITTEST_CHECK(Asura_Matrix_3x3(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f) == xMatrix);

    float afRan[18] = { 0.0f };
    for (int i = 0; i < 18; ++i) {

        afRan[i] = Asura_Random::GetFloat(-10.0f, 10.0f);
    }


    Asura_Matrix_3x3 xA(afRan[0], afRan[1], afRan[2],
                        afRan[3], afRan[4], afRan[5],
                        afRan[6], afRan[7], afRan[8]);
    Asura_Matrix_3x3 xB(afRan[9], afRan[10], afRan[11],
                        afRan[12], afRan[13], afRan[14],
                        afRan[15], afRan[16], afRan[17]);
    Asura_Matrix_3x3 xC1(0.0f, 0.0f, 0.0f,
                         0.0f, 0.0f, 0.0f,
                         0.0f, 0.0f, 0.0f);
    Asura_Matrix_3x3 xC2(0.0f, 0.0f, 0.0f,
                         0.0f, 0.0f, 0.0f,
                         0.0f, 0.0f, 0.0f);
    xC1 = xA * xB;
    xA.Transpose();
    xB.Transpose();
    xC2 = xB * xA;
    xC2.Transpose();
    ASURA_UNITTEST_CHECK(xC1 == xC2);
}

// match: 0x01312710
void Asura_Matrix_3x3ApplyMatrixToVectorTest::PerformTest() {
    Asura_Matrix_3x3 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Vector_3 xVec = xVec111 * xMatrix;
    ASURA_UNITTEST_CHECK(xVec.ApproximatelyEquals(Asura_Vector_3(6.0f, 15.0f, 24.0f)));
}
// match: 0x01312920
void Asura_Matrix_3x3ApplyTransposeToVectorTest::PerformTest()
{
    Asura_Matrix_3x3 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Vector_3 xVec = xMatrix.ApplyTranspose(xVec111);
    ASURA_UNITTEST_CHECK(xVec.ApproximatelyEquals(Asura_Vector_3(12.0f, 15.0f, 18.0f)));
}

// match: 0x01312B30
void Asura_Matrix_3x3IdentityTest::PerformTest() {
    Asura_Matrix_3x3 xMatrix(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    Asura_Matrix_3x3 xMatrix2;
    xMatrix2.Identity();
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityMatrix3x3 == xMatrix);
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityMatrix3x3 == xMatrix2);
}

// match: 0x01312D90
void Asura_Matrix_3x3OriFromDirectionTest::PerformTest() {
    Asura_Matrix_3x3 xMatrix1(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
    Asura_Matrix_3x3 xResultMatrix;
    Asura_Vector_3 xDirection(0.0f, 1.0f, 0.0f);
    Asura_Maths::OrientationFromDirection(xResultMatrix, xDirection);
    ASURA_UNITTEST_CHECK(xMatrix1 == xResultMatrix);
    ASURA_UNITTEST_CHECK_VECTOR3(Asura_Vector_3(xResultMatrix.e11, xResultMatrix.e21, xResultMatrix.e31) ^ Asura_Vector_3(xResultMatrix.e12, xResultMatrix.e22, xResultMatrix.e32), Asura_Vector_3(xResultMatrix.e13, xResultMatrix.e23, xResultMatrix.e33), fEPSILON);
    ASURA_UNITTEST_CHECK_VECTOR3(Asura_Vector_3(xResultMatrix.e12, xResultMatrix.e22, xResultMatrix.e32) ^ Asura_Vector_3(xResultMatrix.e13, xResultMatrix.e23, xResultMatrix.e33), Asura_Vector_3(xResultMatrix.e11, xResultMatrix.e21, xResultMatrix.e31), fEPSILON);
    ASURA_UNITTEST_CHECK_VECTOR3(Asura_Vector_3(xResultMatrix.e13, xResultMatrix.e23, xResultMatrix.e33) ^ Asura_Vector_3(xResultMatrix.e11, xResultMatrix.e21, xResultMatrix.e31), Asura_Vector_3(xResultMatrix.e12, xResultMatrix.e22, xResultMatrix.e32), fEPSILON);

    xDirection = Asura_Vector_3(1.0f, 2.0f, 3.0f);
    xDirection.Normalise();
    Asura_Vector_3 xFwd(0.0f, 0.0f, 1.0f);
    Asura_Maths::OrientationFromDirection(xResultMatrix, xDirection);
    Asura_Vector_3 xRotatedVector = xFwd * xResultMatrix;
    ASURA_UNITTEST_CHECK_VECTOR3(xRotatedVector, xDirection, fEPSILON);
    ASURA_UNITTEST_CHECK_VECTOR3(Asura_Vector_3(xResultMatrix.e11, xResultMatrix.e21, xResultMatrix.e31) ^ Asura_Vector_3(xResultMatrix.e12, xResultMatrix.e22, xResultMatrix.e32), Asura_Vector_3(xResultMatrix.e13, xResultMatrix.e23, xResultMatrix.e33), fEPSILON);
    ASURA_UNITTEST_CHECK_VECTOR3(Asura_Vector_3(xResultMatrix.e12, xResultMatrix.e22, xResultMatrix.e32) ^ Asura_Vector_3(xResultMatrix.e13, xResultMatrix.e23, xResultMatrix.e33), Asura_Vector_3(xResultMatrix.e11, xResultMatrix.e21, xResultMatrix.e31), fEPSILON);
    ASURA_UNITTEST_CHECK_VECTOR3(Asura_Vector_3(xResultMatrix.e13, xResultMatrix.e23, xResultMatrix.e33) ^ Asura_Vector_3(xResultMatrix.e11, xResultMatrix.e21, xResultMatrix.e31), Asura_Vector_3(xResultMatrix.e12, xResultMatrix.e22, xResultMatrix.e32), fEPSILON);
}

// match: 0x01313CD0
void Asura_Matrix_3x3OriFromNormalTest::PerformTest() {
    Asura_Matrix_3x3 xResultMatrix;
    Asura_Vector_3 xNormal(1.0f, 2.0f, 3.0f);
    xNormal.Normalise();
    Asura_Vector_3 xUp(0.0f, -1.0f, 0.0f);
    Asura_Maths::OrientationFromNormal(xResultMatrix, xNormal);
    Asura_Vector_3 xRotatedVector = xUp * xResultMatrix;
    ASURA_UNITTEST_CHECK_VECTOR3(xRotatedVector, xNormal, fEPSILON);
    ASURA_UNITTEST_CHECK_VECTOR3(Asura_Vector_3(xResultMatrix.e11, xResultMatrix.e21, xResultMatrix.e31) ^ Asura_Vector_3(xResultMatrix.e12, xResultMatrix.e22, xResultMatrix.e32), Asura_Vector_3(xResultMatrix.e13, xResultMatrix.e23, xResultMatrix.e33), fEPSILON);
    ASURA_UNITTEST_CHECK_VECTOR3(Asura_Vector_3(xResultMatrix.e12, xResultMatrix.e22, xResultMatrix.e32) ^ Asura_Vector_3(xResultMatrix.e13, xResultMatrix.e23, xResultMatrix.e33), Asura_Vector_3(xResultMatrix.e11, xResultMatrix.e21, xResultMatrix.e31), fEPSILON);
    ASURA_UNITTEST_CHECK_VECTOR3(Asura_Vector_3(xResultMatrix.e13, xResultMatrix.e23, xResultMatrix.e33) ^ Asura_Vector_3(xResultMatrix.e11, xResultMatrix.e21, xResultMatrix.e31), Asura_Vector_3(xResultMatrix.e12, xResultMatrix.e22, xResultMatrix.e32), fEPSILON);

    xNormal = Asura_Vector_3(3.0f, 2.0f, 1.0f);
    xNormal.Normalise();
    Asura_Maths::OrientationFromNormal(xResultMatrix, xNormal);
    xRotatedVector = xUp * xResultMatrix;
    ASURA_UNITTEST_CHECK_VECTOR3(xRotatedVector, xNormal, fEPSILON);
    ASURA_UNITTEST_CHECK_VECTOR3(Asura_Vector_3(xResultMatrix.e11, xResultMatrix.e21, xResultMatrix.e31) ^ Asura_Vector_3(xResultMatrix.e12, xResultMatrix.e22, xResultMatrix.e32), Asura_Vector_3(xResultMatrix.e13, xResultMatrix.e23, xResultMatrix.e33), fEPSILON);
    ASURA_UNITTEST_CHECK_VECTOR3(Asura_Vector_3(xResultMatrix.e12, xResultMatrix.e22, xResultMatrix.e32) ^ Asura_Vector_3(xResultMatrix.e13, xResultMatrix.e23, xResultMatrix.e33), Asura_Vector_3(xResultMatrix.e11, xResultMatrix.e21, xResultMatrix.e31), fEPSILON);
    ASURA_UNITTEST_CHECK_VECTOR3(Asura_Vector_3(xResultMatrix.e13, xResultMatrix.e23, xResultMatrix.e33) ^ Asura_Vector_3(xResultMatrix.e11, xResultMatrix.e21, xResultMatrix.e31), Asura_Vector_3(xResultMatrix.e12, xResultMatrix.e22, xResultMatrix.e32), fEPSILON);

    xNormal = Asura_Vector_3(1.0f, 2.0f, -3.0f);
    xNormal.Normalise();
    Asura_Maths::OrientationFromNormal(xResultMatrix, xNormal);
    xRotatedVector = xUp * xResultMatrix;
    ASURA_UNITTEST_CHECK_VECTOR3(xRotatedVector, xNormal, fEPSILON);
    ASURA_UNITTEST_CHECK_VECTOR3(Asura_Vector_3(xResultMatrix.e11, xResultMatrix.e21, xResultMatrix.e31) ^ Asura_Vector_3(xResultMatrix.e12, xResultMatrix.e22, xResultMatrix.e32), Asura_Vector_3(xResultMatrix.e13, xResultMatrix.e23, xResultMatrix.e33), fEPSILON);
    ASURA_UNITTEST_CHECK_VECTOR3(Asura_Vector_3(xResultMatrix.e12, xResultMatrix.e22, xResultMatrix.e32) ^ Asura_Vector_3(xResultMatrix.e13, xResultMatrix.e23, xResultMatrix.e33), Asura_Vector_3(xResultMatrix.e11, xResultMatrix.e21, xResultMatrix.e31), fEPSILON);
    ASURA_UNITTEST_CHECK_VECTOR3(Asura_Vector_3(xResultMatrix.e13, xResultMatrix.e23, xResultMatrix.e33) ^ Asura_Vector_3(xResultMatrix.e11, xResultMatrix.e21, xResultMatrix.e31), Asura_Vector_3(xResultMatrix.e12, xResultMatrix.e22, xResultMatrix.e32), fEPSILON);
}

// match: 0x01315310
void Asura_Matrix_3x3MatrixMultiplyTest::PerformTest() {
    Asura_Matrix_3x3 xMatrix1(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix2(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix3 = xMatrix1 * xMatrix2;
    ASURA_UNITTEST_CHECK(Asura_Vector_3(30.0f, 36.0f, 42.0f).ApproximatelyEquals(xMatrix3[0]));
    ASURA_UNITTEST_CHECK(Asura_Vector_3(66.0f, 81.0f, 96.0f).ApproximatelyEquals(xMatrix3[1]));
    ASURA_UNITTEST_CHECK(Asura_Vector_3(102.0f, 126.0f, 150.0f).ApproximatelyEquals(xMatrix3[2]));
}

// match: 0x01315800
void Asura_Matrix_3x3ScalingTest::PerformTest() {
    Asura_Matrix_3x3 xMatrix = Asura_Matrix_3x3(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f) * 2.0f;
    ASURA_UNITTEST_CHECK(Asura_Vector_3(2.0f, 4.0f, 6.0f).ApproximatelyEquals(xMatrix[0]));
    ASURA_UNITTEST_CHECK(Asura_Vector_3(8.0f, 10.0f, 12.0f).ApproximatelyEquals(xMatrix[1]));
    ASURA_UNITTEST_CHECK(Asura_Vector_3(14.0f, 16.0f, 18.0f).ApproximatelyEquals(xMatrix[2]));
}
// match: 0x01315DB0
void Asura_Matrix_3x3ZeroTest::PerformTest()
{
    Asura_Matrix_3x3 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    xMatrix.Zero();
    for (unsigned int u = 0; u < 9; ++u) {

        ASURA_UNITTEST_CHECK_EQUAL(0.0f, xMatrix[u / 3][u % 3]);
    }
}
// match: 0x01316010
void Asura_Matrix_3x3EqualityTest::PerformTest()
{
    Asura_Matrix_3x3 xMatrix0(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix1(0.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix2(1.0f, 0.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix3(1.0f, 2.0f, 0.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix4(1.0f, 2.0f, 3.0f, 0.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix5(1.0f, 2.0f, 3.0f, 4.0f, 0.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix6(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 0.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix7(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 0.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix8(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 0.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix9(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 0.0f);
    Asura_Matrix_3x3 xMatrix10(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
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
// match: 0x01316E40
void Asura_Matrix_3x3InqualityTest::PerformTest()
{
    Asura_Matrix_3x3 xMatrix0(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix1(0.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix2(1.0f, 0.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix3(1.0f, 2.0f, 0.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix4(1.0f, 2.0f, 3.0f, 0.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix5(1.0f, 2.0f, 3.0f, 4.0f, 0.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix6(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 0.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix7(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 0.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix8(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 0.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix9(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 0.0f);
    Asura_Matrix_3x3 xMatrix10(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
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
// match: 0x01317C70
void Asura_Matrix_3x3ApproxEqualsTest::PerformTest()
{
    Asura_Matrix_3x3 xMatrix0;
    Asura_Matrix_3x3 xIdentity;
    xIdentity.Identity();
    xMatrix0.Identity();
    xMatrix0.e11 += 0.000001f;
    ASURA_UNITTEST_CHECK(xMatrix0.ApproximatelyEquals( xIdentity ));
}




// match: 0x01318590
static bool EulersRepresentsSameRotation(const Asura_Euler_3 &xEuler1, const Asura_Euler_3 &xEuler2)
{
    float fEpsilon = 0.001f;
    for (unsigned int u = 0; u < 3; ++u) {


        float fDiff = Asura_Maths::Abs(xEuler1.Element[u] - xEuler2.Element[u]);
        if (fDiff > Asura_Maths::Deg360 - fEpsilon) {

            fDiff = Asura_Maths::Abs(fDiff - Asura_Maths::Deg360);
        }
        if (fDiff > fEpsilon) {

            return false;
        }
    }
    return true;
}
// match: 0x01317E10
void Asura_Euler_3ToAndFromMatrixTest::PerformTest()
{
    Asura_Euler_3 xEulerSource1(0.0f, 0.0f, 1.0f);
    Asura_Euler_3 xEulerSource2(1.0f, 0.0f, 0.0f);
    Asura_Euler_3 xEulerSource3(0.0f, 1.0f, 0.0f);
    Asura_Euler_3 xEulerSource4(1.2f, 3.0f, -2.0f);
    Asura_Matrix_3x3 xTempMat1;
    Asura_Matrix_3x3 xTempMat2;
    Asura_Matrix_3x3 xTempMat3;
    Asura_Matrix_3x3 xTempMat4;
    Asura_Euler_3 xEulerDest1;
    Asura_Euler_3 xEulerDest2;
    Asura_Euler_3 xEulerDest3;
    Asura_Euler_3 xEulerDest4;

    xEulerSource1.ToMatrix(xTempMat1);
    xEulerSource2.ToMatrix(xTempMat2);
    xEulerSource3.ToMatrix(xTempMat3);
    xEulerSource4.ToMatrix(xTempMat4);

    xEulerDest1.FromMatrix(xTempMat1);
    xEulerDest2.FromMatrix(xTempMat2);
    xEulerDest3.FromMatrix(xTempMat3);
    xEulerDest4.FromMatrix(xTempMat4);

    ASURA_UNITTEST_CHECK(EulersRepresentsSameRotation(xEulerSource1, xEulerDest1));
    ASURA_UNITTEST_CHECK(EulersRepresentsSameRotation(xEulerSource2, xEulerDest2));
    ASURA_UNITTEST_CHECK(EulersRepresentsSameRotation(xEulerSource3, xEulerDest3));
    ASURA_UNITTEST_CHECK(EulersRepresentsSameRotation(xEulerSource4, xEulerDest4));
}

// match: 0x01318690
void Asura_Euler_3OrthogonalTest::PerformTest()
{


    const float fPhi = Pi / 2.44f;
    const float fTheta = Pi / 6.2f;
    const float fPsi = Pi / 3.9f;

    Asura_Euler_3 xEul1(fPhi, fTheta, fPsi);
    Asura_Matrix_3x3 xMat1;
    xEul1.ToMatrix(xMat1);
    Asura_Matrix_3x3 xMat1t(xMat1);
    xMat1t.Transpose();

    Asura_Matrix_3x3 result = xMat1t * xMat1;
    xMat1.Identity();
    ASURA_UNITTEST_CHECK(result.ApproximatelyEquals(xMat1));
}
// match: 0x013188E0
void Asura_Euler_3RotateTest::PerformTest()
{
    const float fPhi = Pi / 2.44f;
    const float fTheta = Pi / 6.2f;
    const float fPsi = Pi / 3.9f;

    Asura_Euler_3 xEul1(fPhi, fTheta, fPsi);
    Asura_Matrix_3x3 xMat1;

    xEul1.ToMatrix(xMat1);

    float fC1;
    float fC2;
    float fC3;
    float fS1;
    float fS2;
    float fS3;

    Asura_Maths::SinCos(fPhi, fS1, fC1);
    Asura_Maths::SinCos(fTheta, fS2, fC2);
    Asura_Maths::SinCos(fPsi, fS3, fC3);


    Asura_Matrix_3x3 xRot3(fC3, -fS3, 0.0f,
                           fS3, fC3, 0.0f,
                           0.0f, 0.0f, 1.0f);
    Asura_Matrix_3x3 xRot2(fC2, 0.0f, fS2,
                           0.0f, 1.0f, 0.0f,
                           -fS2, 0.0f, fC2);
    Asura_Matrix_3x3 xRot1(1.0f, 0.0f, 0.0f,
                           0.0f, fC1, -fS1,
                           0.0f, fS1, fC1);

    Asura_Matrix_3x3 xProd = xRot2 * xRot1 * xRot3;

    ASURA_UNITTEST_CHECK(xProd.ApproximatelyEquals(xMat1));
}

// match: 0x01318D90
void Asura_Euler_3MultiRotateTest::PerformTest() {
    float fPhi;
    float fTheta;
    float fPsi;


    float fC1;
    float fC2;
    float fC3;
    float fS1;
    float fS2;
    float fS3;


    Asura_Euler_3 xEul1;
    Asura_Matrix_3x3 xRot1;
    Asura_Matrix_3x3 xRot2;
    Asura_Matrix_3x3 xRot3;
    Asura_Matrix_3x3 xProd;

    for (int i = 0; i < 100; ++i) {

        fPhi = Asura_Random::GetFloat(Pi * -2.0f, Pi * 2.0f);
        fTheta = Asura_Random::GetFloat(Pi * -2.0f, Pi * 2.0f);
        fPsi = Asura_Random::GetFloat(Pi * -2.0f, Pi * 2.0f);

        Asura_Maths::SinCos(fPhi, fS1, fC1);
        Asura_Maths::SinCos(fTheta, fS2, fC2);
        Asura_Maths::SinCos(fPsi, fS3, fC3);

        xEul1 = Asura_Euler_3(fPhi, fTheta, fPsi);
        Asura_Matrix_3x3 xMat1;
        xEul1.ToMatrix(xMat1);

        xRot3 = Asura_Matrix_3x3(fC3, -fS3, 0.0f,
                                 fS3, fC3, 0.0f,
                                 0.0f, 0.0f, 1.0f);
        xRot2 = Asura_Matrix_3x3(fC2, 0.0f, fS2,
                                 0.0f, 1.0f, 0.0f,
                                 -fS2, 0.0f, fC2);
        xRot1 = Asura_Matrix_3x3(1.0f, 0.0f, 0.0f,
                                 0.0f, fC1, -fS1,
                                 0.0f, fS1, fC1);

        xProd = xRot2 * xRot1 * xRot3;

        ASURA_UNITTEST_CHECK(xProd.ApproximatelyEquals(xMat1));
    }
}

// match: 0x01319370
void Asura_Euler_3BinaryOperatorsTest::PerformTest() {
    Asura_Euler_3 xE1(0.0f, 0.0f, 0.0f);
    Asura_Euler_3 xE2(1.0f, 1.0f, 1.0f);
    xE1 += xE2;
    ASURA_UNITTEST_CHECK(EulersRepresentsSameRotation(xE2, xE1));
    Asura_Euler_3 xE3(0.0f, 0.0f, 0.0f);
    xE1 -= xE2;
    ASURA_UNITTEST_CHECK(EulersRepresentsSameRotation(xE3, xE1));
    Asura_Euler_3 xE4(2.0f, 2.0f, 2.0f);
    xE2 *= 2.0f;
    ASURA_UNITTEST_CHECK(EulersRepresentsSameRotation(xE4, xE2));
    xE2 *= 2.0f;
    xE2 /= 2.0f;
    ASURA_UNITTEST_CHECK(EulersRepresentsSameRotation(xE4, xE2));
    xE2 /= 2.0f;
    ASURA_UNITTEST_CHECK(EulersRepresentsSameRotation(xE4, xE2 + xE2));
    ASURA_UNITTEST_CHECK(EulersRepresentsSameRotation(xE2, xE4 - xE2));
    ASURA_UNITTEST_CHECK(EulersRepresentsSameRotation(xE4, xE2 * 2 ));
    ASURA_UNITTEST_CHECK(EulersRepresentsSameRotation(xE2, xE4 / 2 ));
}
// match: 0x01319C80
void Asura_Euler_3ArrayOperatorsTest::PerformTest()
{
    Asura_Euler_3 xE1(1.0f, 0.0f, 2.0f);
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, xE1[0]);
    ASURA_UNITTEST_CHECK_EQUAL(2.0f, xE1[2]);
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, xE1[1]);
    xE1[1] = 3.0f;
    ASURA_UNITTEST_CHECK_EQUAL(3.0f, xE1[1]);
}


// match: 0x0131A120
void Asura_QuatConstructorsTest::PerformTest()
{
    Asura_Quat xTempIdentity(0.0f, 0.0f, 0.0f, 1.0f);
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityQuat == xTempIdentity);

    Asura_Quat xTempFromEuler(Asura_Euler_3(0.0f, 0.0f, 0.0f));
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityQuat.ApproximatelyEquals(xTempFromEuler));

    Asura_Quat xTempFromMatrix(Asura_Maths::IdentityMatrix3x3);
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityQuat == xTempFromMatrix);
}

// match: 0x0131A470
void Asura_QuatIdentityTest::PerformTest()
{
    Asura_Quat xTemp;
    xTemp.Identity();
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityQuat == xTemp);
}
// match: 0x0131A5C0
void Asura_QuatInvertTest::PerformTest()
{
    Asura_Quat xTemp(1.0f, -2.0f, 3.0f, -0.5f);
    xTemp.Invert();
    ASURA_UNITTEST_CHECK(Asura_Quat(-1.0f, 2.0f, -3.0f, -0.5f) == xTemp);
}
// match: 0x0131A770
void Asura_QuatScalingTest::PerformTest()
{
    Asura_Quat xTemp(1.0f, -2.0f, 3.0f, -0.5f);
    xTemp = xTemp * 2.0f;
    ASURA_UNITTEST_CHECK(Asura_Quat(2.0f, -4.0f, 6.0f, -1.0f) == xTemp);
}
// match: 0x0131A950
void Asura_QuatRotateVectorTest::PerformTest()
{
    Asura_Vector_3 xTemp = Asura_Maths::IdentityQuat.RotateVector(xVec123);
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
// match: 0x0131B2D0
void Asura_QuatMultiplyTest::PerformTest()
{
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityQuat * Asura_Maths::IdentityQuat == Asura_Maths::IdentityQuat);
    Asura_Quat xTemp1;
    Asura_Quat xTemp2;
    Asura_Quat xTemp3;
    xTemp1.FromRotation(Asura_Maths::Deg90, xVec001);
    xTemp2.FromRotation(Asura_Maths::Deg180, xVec001);
    xTemp3.FromRotation(-Asura_Maths::Deg90, xVec001);
    ASURA_UNITTEST_CHECK(xTemp2.ApproximatelyEquals(xTemp1 * xTemp1));
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityQuat.ApproximatelyEquals(xTemp1 * xTemp3));
    ASURA_UNITTEST_CHECK(xTemp1.ApproximatelyEquals(Asura_Maths::IdentityQuat * xTemp1));
    ASURA_UNITTEST_CHECK(xTemp1.ApproximatelyEquals(xTemp1 * Asura_Maths::IdentityQuat));
}
// match: 0x0131B8D0
void Asura_QuatNegateTest::PerformTest()
{
    Asura_Quat xTemp(1.0f, -2.0f, 3.0f, -4.0f);
    xTemp = -xTemp;
    ASURA_UNITTEST_CHECK(Asura_Quat(-1.0f, 2.0f, -3.0f, 4.0f) == xTemp);
}
// match: 0x0131BB60
void Asura_QuatAddTest::PerformTest()
{
    Asura_Quat xTemp1(1.0f, 2.0f, 3.0f, 0.5f);
    Asura_Quat xTemp2(-1.0f, -2.0f, -3.0f, -0.5f);
    Asura_Quat xTemp3(2.0f, 4.0f, 6.0f, 1.0f);
    Asura_Quat xTemp4(0.0f, 0.0f, 0.0f, 0.0f);
    ASURA_UNITTEST_CHECK(xTemp3 == xTemp1 + xTemp1);
    ASURA_UNITTEST_CHECK(xTemp4 == xTemp1 + xTemp2);
}
// match: 0x0131BE80
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_QuatApproxEqualsTest::PerformTest() {
    Asura_Quat xTemp1(1.0f, 2.0f, 3.0f, 0.5f);
    Asura_Quat xTemp2(-1.0f, -2.0f, -3.0f, -0.5f);
    Asura_Quat xTemp3(2.0f, 3.0f, 5.0f, 0.8f);
    xTemp1.Normalise();
    xTemp2.Normalise();
    xTemp3.Normalise();
    ASURA_UNITTEST_CHECK(xTemp1.ApproximatelyEquals(xTemp2));
    ASURA_UNITTEST_CHECK(!xTemp1.ApproximatelyEquals(xTemp3));
    ASURA_UNITTEST_CHECK(!xTemp2.ApproximatelyEquals(xTemp3));
    ASURA_UNITTEST_CHECK(xTemp1.ApproximatelyEquals(xTemp1));
    ASURA_UNITTEST_CHECK(xTemp2.ApproximatelyEquals(xTemp2));
    ASURA_UNITTEST_CHECK(!Asura_Maths::IdentityQuat.ApproximatelyEquals(xTemp1));
    ASURA_UNITTEST_CHECK(!Asura_Maths::IdentityQuat.ApproximatelyEquals(xTemp2));
    ASURA_UNITTEST_CHECK(!Asura_Maths::IdentityQuat.ApproximatelyEquals(xTemp3));
}

// match: 0x0131C5E0
void Asura_QuatEqualityTest::PerformTest() {
    Asura_Quat xTemp1(1.0f, 2.0f, 3.0f, 0.5f);
    Asura_Quat xTemp2(-1.0f, -2.0f, -3.0f, -0.5f);
    Asura_Quat xTemp3(2.0f, 4.0f, 6.0f, 1.0f);
    ASURA_UNITTEST_CHECK(xTemp1 == xTemp1);
    ASURA_UNITTEST_CHECK(xTemp2 == xTemp2);
    ASURA_UNITTEST_CHECK(xTemp3 == xTemp3);
    ASURA_UNITTEST_CHECK(!(xTemp1 == xTemp2));
    ASURA_UNITTEST_CHECK(!(xTemp1 == xTemp3));
    ASURA_UNITTEST_CHECK(!(xTemp2 == xTemp3));
    ASURA_UNITTEST_CHECK(xTemp1 == xTemp1);
    ASURA_UNITTEST_CHECK(xTemp2 == xTemp2);
    ASURA_UNITTEST_CHECK(!(Asura_Maths::IdentityQuat == xTemp1));
    ASURA_UNITTEST_CHECK(!(Asura_Maths::IdentityQuat == xTemp2));
    ASURA_UNITTEST_CHECK(!(Asura_Maths::IdentityQuat == xTemp3));
}
// match: 0x0131CEC0
void Asura_QuatInequalityTest::PerformTest()
{
    Asura_Quat xTemp1(1.0f, 2.0f, 3.0f, 0.5f);
    Asura_Quat xTemp2(-1.0f, 2.0f, 3.0f, 0.5f);
    ASURA_UNITTEST_CHECK(xTemp1 != xTemp2);
}
// match: 0x0131D080
void Asura_QuatMagnitudeTest::PerformTest()
{
    Asura_Quat xTemp1(4.0f, 2.0f, 3.0f, 1.0f);
    ASURA_UNITTEST_CHECK(xTemp1.MagnitudeSquared() == 30.0f);
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityQuat.MagnitudeSquared() == 1.0f);
}

// match: 0x0131D2A0
void Asura_QuatToAndFromMatrixTest::PerformTest()
{
    Asura_Quat xQuat1(1.0f, 2.0f, 3.0f, 0.0f);
    Asura_Quat xQuat2(2.0f, 3.0f, 5.0f, -1.0f);
    Asura_Quat xQuat3(3.0f, 2.0f, 3.0f, 1.0f);
    Asura_Quat xQuat4(1.0f, -2.0f, 4.0f, -0.2f);

    xQuat1.Normalise();
    xQuat2.Normalise();
    xQuat3.Normalise();
    xQuat4.Normalise();

    Asura_Quat xTempQuat1;
    Asura_Quat xTempQuat2;
    Asura_Quat xTempQuat3;
    Asura_Quat xTempQuat4;

    {
        Asura_Matrix_3x3 xTempMat1;
        Asura_Matrix_3x3 xTempMat2;
        Asura_Matrix_3x3 xTempMat3;
        Asura_Matrix_3x3 xTempMat4;

        xQuat1.ToMatrix(xTempMat1);
        xQuat2.ToMatrix(xTempMat2);
        xQuat3.ToMatrix(xTempMat3);
        xQuat4.ToMatrix(xTempMat4);

        xTempQuat1.FromMatrix(xTempMat1);
        xTempQuat2.FromMatrix(xTempMat2);
        xTempQuat3.FromMatrix(xTempMat3);
        xTempQuat4.FromMatrix(xTempMat4);

        ASURA_UNITTEST_CHECK(xTempQuat1.ApproximatelyEquals(xQuat1));
        ASURA_UNITTEST_CHECK(xTempQuat2.ApproximatelyEquals(xQuat2));
        ASURA_UNITTEST_CHECK(xTempQuat3.ApproximatelyEquals(xQuat3));
        ASURA_UNITTEST_CHECK(xTempQuat4.ApproximatelyEquals(xQuat4));
    }

    {
        Asura_AMatrix3x3 xTempMat1;
        Asura_AMatrix3x3 xTempMat2;
        Asura_AMatrix3x3 xTempMat3;
        Asura_AMatrix3x3 xTempMat4;

        xQuat1.ToMatrix(xTempMat1);
        xQuat2.ToMatrix(xTempMat2);
        xQuat3.ToMatrix(xTempMat3);
        xQuat4.ToMatrix(xTempMat4);

        xTempQuat1.FromMatrix(xTempMat1);
        xTempQuat2.FromMatrix(xTempMat2);
        xTempQuat3.FromMatrix(xTempMat3);
        xTempQuat4.FromMatrix(xTempMat4);

        ASURA_UNITTEST_CHECK(xTempQuat1.ApproximatelyEquals(xQuat1));
        ASURA_UNITTEST_CHECK(xTempQuat2.ApproximatelyEquals(xQuat2));
        ASURA_UNITTEST_CHECK(xTempQuat3.ApproximatelyEquals(xQuat3));
        ASURA_UNITTEST_CHECK(xTempQuat4.ApproximatelyEquals(xQuat4));
    }
}
// match: 0x0131DD90
void Asura_QuatToAndFromEulerTest::PerformTest()
{
    Asura_Quat xQuat1(1.0f, 2.0f, 3.0f, 0.0f);
    Asura_Quat xQuat2(2.0f, 3.0f, 5.0f, -1.0f);
    Asura_Quat xQuat3(3.0f, 2.0f, 3.0f, 1.0f);
    Asura_Quat xQuat4(1.0f, -2.0f, 4.0f, -0.2f);

    xQuat1.Normalise();
    xQuat2.Normalise();
    xQuat3.Normalise();
    xQuat4.Normalise();

    Asura_Euler_3 xTempEuler1;
    Asura_Euler_3 xTempEuler2;
    Asura_Euler_3 xTempEuler3;
    Asura_Euler_3 xTempEuler4;
    Asura_Quat xTempQuat1;
    Asura_Quat xTempQuat2;
    Asura_Quat xTempQuat3;
    Asura_Quat xTempQuat4;

    xQuat1.ToEuler(xTempEuler1);
    xQuat2.ToEuler(xTempEuler2);
    xQuat3.ToEuler(xTempEuler3);
    xQuat4.ToEuler(xTempEuler4);

    xTempQuat1.FromEuler(xTempEuler1);
    xTempQuat2.FromEuler(xTempEuler2);
    xTempQuat3.FromEuler(xTempEuler3);
    xTempQuat4.FromEuler(xTempEuler4);

    ASURA_UNITTEST_CHECK(xTempQuat1.ApproximatelyEquals(xQuat1));
    ASURA_UNITTEST_CHECK(xTempQuat2.ApproximatelyEquals(xQuat2));
    ASURA_UNITTEST_CHECK(xTempQuat3.ApproximatelyEquals(xQuat3));
    ASURA_UNITTEST_CHECK(xTempQuat4.ApproximatelyEquals(xQuat4));
}

// match: 0x0131E450
void Asura_QuatFromRotationTest::PerformTest()
{

    Asura_Quat xQuat;
    Asura_Vector_3 xTempVec1(xVec111);
    Asura_Vector_3 xTempVec2(xVec123);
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

// match: 0x0131E7D0
void Asura_QuatToRotationTest::PerformTest() {
    Asura_Vector_3 xAxisIn;
    Asura_Vector_3 xAxisOut;
    float fAngleOut;
    Asura_Quat xQuat;

    xAxisIn = xVec123;
    xAxisIn.Normalise();
    for (float fAngleIn = 0.0f; fAngleIn < Asura_Maths::Deg180; fAngleIn += Asura_Maths::Deg180 / 360.0f) {

        xQuat.FromRotation(fAngleIn, xAxisIn);
        fAngleOut = xQuat.ToRotation(xAxisOut);
        if (fAngleIn != 0.0f) {


            ASURA_UNITTEST_CHECK_VECTOR3(xAxisIn, xAxisOut, fEPSILON);
        }
        ASURA_UNITTEST_CHECK_FLOAT(fAngleIn, fAngleOut, fEPSILON_LARGE);
    }

    xQuat.FromRotation(Asura_Maths::Deg180, xVec001);
    fAngleOut = xQuat.ToRotation(xAxisOut);
    ASURA_UNITTEST_CHECK_VECTOR3(xVec001, xAxisOut, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Deg180, Asura_Maths::Abs(fAngleOut), fEPSILON);
}
// match: 0x0131ED90
void Asura_QuatRotationFromAToBTest::PerformTest()
{
    Asura_Vector_3 xAxisOut;
    float fAngleOut;
    Asura_Quat xQuat;
    Asura_Quat xQuat2;
    Asura_Vector_3 xCross;

    xQuat.RotationFromAToB(xVec001, xVec100);
    xCross = xVec001 ^ xVec100;
    xQuat2.FromRotation(Asura_Maths::Deg90, xCross);
    ASURA_UNITTEST_CHECK(xQuat.ApproximatelyEquals(xQuat2));

    xQuat.RotationFromAToB(xVec001, -xVec001);
    fAngleOut = xQuat.ToRotation(xAxisOut);

    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Deg180, fAngleOut, fEPSILON);

    Asura_Vector_3 xVec1(1.0f, 2.0f, 3.0f);
    xVec1.Normalise();
    Asura_Vector_3 xVec2(4.0f, 5.0f, 6.0f);
    xVec2.Normalise();
    xQuat.RotationFromAToB(xVec1, xVec2);

    Asura_Vector_3 xVecOut = xQuat.RotateVector(xVec1);
    ASURA_UNITTEST_CHECK(xVecOut.ApproximatelyEquals(xVec2));
}
// match: 0x0131F2B0
void Asura_QuatNormaliseTest::PerformTest()
{
    Asura_Quat xQuat(4.0f, 2.0f, 3.0f, 1.0f);
    xQuat.Normalise();
    ASURA_UNITTEST_CHECK_FLOAT(xQuat.MagnitudeSquared(), 1.0f, fEPSILON);

    xQuat = Asura_Maths::IdentityQuat;
    xQuat.Normalise();
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityQuat.ApproximatelyEquals(xQuat));
}
// match: 0x0131F580
void Asura_QuatDotTest::PerformTest()
{


    Asura_Quat xQuat1(1.0f, 2.0f, 3.0f, 0.0f);
    Asura_Quat xQuat2(2.0f, 3.0f, 5.0f, -1.0f);
    Asura_Quat xQuat3(1.0f, 2.0f, 3.0f, 1.0f);
    ASURA_UNITTEST_CHECK(xQuat1.Dot(xQuat2) == (2.0f + 6.0f + 15.0f));
    ASURA_UNITTEST_CHECK(xQuat2.Dot(xQuat3) == (2.0f + 6.0f + 15.0f - 1.0f));
}

// match: 0x0131F850
void Asura_QuatSlerpTest::PerformTest() {
    Asura_Quat xQuat;
    Asura_Quat xQuat1(2.0f, 3.0f, 5.0f, -1.0f);
    Asura_Quat xQuat2(1.0f, 2.0f, 3.0f, 1.0f);
    xQuat1.Normalise();
    xQuat2.Normalise();

    xQuat.Slerp(xQuat1, xQuat2, 0.0f);
    ASURA_UNITTEST_CHECK(xQuat.ApproximatelyEquals(xQuat1));
    xQuat.Slerp(xQuat1, xQuat2, 1.0f);
    ASURA_UNITTEST_CHECK(xQuat.ApproximatelyEquals(xQuat2));

    Asura_Quat xQuat3;
    Asura_Quat xQuat4;
    Asura_Quat xQuat5;
    xQuat3.FromRotation(Asura_Maths::Deg90, xVec001);
    xQuat4.FromRotation(Asura_Maths::Deg90 * 0.9f, xVec001);
    xQuat5.FromRotation(Asura_Maths::Deg90 * 1.1f, xVec001);
    xQuat3.Normalise();
    xQuat4.Normalise();
    xQuat5.Normalise();
    xQuat.Slerp(xQuat4, xQuat5, 0.5f);
    ASURA_UNITTEST_CHECK(xQuat.ApproximatelyEquals(xQuat3));


    xQuat.Slerp(-xQuat4, xQuat5, 0.5f);
    ASURA_UNITTEST_CHECK(xQuat.ApproximatelyEquals(xQuat3));

}

// match: 0x0131FE60
void Asura_QuatNLerpTest::PerformTest() {
    Asura_Quat xQuat;
    Asura_Quat xQuat1(2.0f, 3.0f, 5.0f, -1.0f);
    Asura_Quat xQuat2(1.0f, 2.0f, 3.0f, 1.0f);
    xQuat1.Normalise();
    xQuat2.Normalise();

    xQuat.NLerp(xQuat1, xQuat2, 0.0f);
    ASURA_UNITTEST_CHECK(xQuat.ApproximatelyEquals(xQuat1));
    xQuat.NLerp(xQuat1, xQuat2, 1.0f);
    ASURA_UNITTEST_CHECK(xQuat.ApproximatelyEquals(xQuat2));

    Asura_Quat xQuat3;
    Asura_Quat xQuat4;
    Asura_Quat xQuat5;
    Asura_Quat xQuat6;
    xQuat3.FromRotation(Asura_Maths::Deg90, xVec001);
    xQuat4.FromRotation(Asura_Maths::Deg90 * 0.9f, xVec001);
    xQuat5.FromRotation(Asura_Maths::Deg90 * 1.1f, xVec001);
    xQuat6.FromRotation(Asura_Maths::Deg90, xVecMinus001);
    xQuat3.Normalise();
    xQuat4.Normalise();
    xQuat5.Normalise();
    xQuat6.Normalise();
    xQuat.NLerp(xQuat4, xQuat5, 0.5f);
    ASURA_UNITTEST_CHECK(xQuat.ApproximatelyEquals(xQuat3));


    xQuat.NLerp(-xQuat4, xQuat5, 0.5f);
    ASURA_UNITTEST_CHECK(xQuat.ApproximatelyEquals(xQuat3));



    xQuat.NLerp(xQuat3, xQuat6, 0.0f);
    ASURA_UNITTEST_CHECK(xQuat.ApproximatelyEquals(xQuat3));

    xQuat.NLerp(xQuat3, xQuat6, 1.0f);
    ASURA_UNITTEST_CHECK(xQuat.ApproximatelyEquals(xQuat6));
}

// match: 0x01320620
void Asura_QuatPakTest::PerformTest()
{
    Asura_Quat xQ1(1.5f, 0.2f, 0.4f, 0.2f);
    Asura_Quat xQC = xQ1;
    xQC.Normalise();
    xQ1.Normalise();
    Asura_Comp_Quat xCQ1(xQ1);
    ASURA_UNITTEST_CHECK(xQ1.ApproximatelyEquals(xQC));
    xCQ1.ToQuat(xQC);
    ASURA_UNITTEST_CHECK(xQ1.ApproximatelyEquals(xQC,0.1e-2f));

    Asura_Vector_3 xInit(2.4f, 2.2f, 7.7f);
    Asura_Vector_3 xRot1 = xQ1.RotateVector(xInit);
    Asura_Vector_3 xRot2 = xQC.RotateVector(xInit);
    ASURA_UNITTEST_CHECK(xRot1.ApproximatelyEquals(xRot2,0.01f));
}
// match: 0x01320A20
void Asura_QuatFastPakTest::PerformTest()
{
    Asura_Quat xQ1(1.5f, 0.2f, 0.4f, 0.2f);
    Asura_Quat xQC = xQ1;
    xQC.Normalise();
    xQ1.Normalise();
    Asura_Comp_Quat_Fast xCQ1(xQ1);
    ASURA_UNITTEST_CHECK(xQ1.ApproximatelyEquals(xQC));
    xCQ1.ToQuat(xQC);
    ASURA_UNITTEST_CHECK(xQ1.ApproximatelyEquals(xQC));

    Asura_Vector_3 xInit(2.4f, 2.2f, 7.7f);
    Asura_Vector_3 xRot1 = xQ1.RotateVector(xInit);
    Asura_Vector_3 xRot2 = xQC.RotateVector(xInit);
    ASURA_UNITTEST_CHECK(xRot1.ApproximatelyEquals(xRot2,0.01f));
}


// match: 0x01320E20
void Asura_ComplexConstructorsTest::PerformTest()
{
    Asura_Complex xC1;
    xC1.SetR(3.2f);
    xC1.SetI(4.1f);
    ASURA_UNITTEST_CHECK(xC1.GetR() == 3.2f && xC1.GetI() == 4.1f);
    Asura_Complex xC2(2.0f, 5.0f);
    ASURA_UNITTEST_CHECK(xC2.GetR() == 2.0f && xC2.GetI() == 5.0f);
    Asura_Complex xC3(xC2);
    ASURA_UNITTEST_CHECK(xC3.GetR() == 2.0f && xC3.GetI() == 5.0f);
    Asura_Complex xC4 = xC2;
    ASURA_UNITTEST_CHECK(xC4.GetR() == 2.0f && xC4.GetI() == 5.0f);
}

// match: 0x013214D0
void Asura_ComplexAddTest::PerformTest()
{
    Asura_Complex xC1(1.0f, 3.0f);
    Asura_Complex xC2(2.0f, 4.0f);
    Asura_Complex xC3;

    xC3 = xC1 + xC2;

    ASURA_UNITTEST_CHECK(xC3.GetR() == 3.0f && xC3.GetI() == 7.0f);
}

// match: 0x013217B0
void Asura_ComplexAddEqualsTest::PerformTest() {
    Asura_Complex xC1(1.0f, 3.0f);
    Asura_Complex xC2(2.0f, 4.0f);

    xC2 += xC1;

    ASURA_UNITTEST_CHECK(xC2.GetR() == 3.0f && xC2.GetI() == 7.0f);
}

// match: 0x013219F0
void Asura_ComplexSubtractTest::PerformTest() {
    Asura_Complex xC1(1.0f, 3.0f);
    Asura_Complex xC2(2.0f, 4.0f);
    Asura_Complex xC3;

    xC3 = xC1 - xC2;

    ASURA_UNITTEST_CHECK(xC3.GetR() == -1.0f && xC3.GetI() == -1.0f);
}
// match: 0x01321C70
void Asura_ComplexSubtractEqualsTest::PerformTest()
{
    Asura_Complex xC1(1.0f, 3.0f);
    Asura_Complex xC2(2.0f, 4.0f);

    xC2 -= xC1;

    ASURA_UNITTEST_CHECK(xC2.GetR() == 1.0f && xC2.GetI() == 1.0f);
}
// match: 0x01321EA0
void Asura_ComplexMultiplyTest::PerformTest()
{
    Asura_Complex xC1(1.0f, 3.0f);
    Asura_Complex xC2(2.0f, 4.0f);
    Asura_Complex xC3;

    xC3 = xC1 * xC2;

    ASURA_UNITTEST_CHECK(xC3.GetR() == -10.0f && xC3.GetI() == 10.0f);
}
// match: 0x01322150
void Asura_ComplexMultiplyEqualsTest::PerformTest()
{
    Asura_Complex xC1(1.0f, 3.0f);
    Asura_Complex xC2(2.0f, 4.0f);

    xC2 *= xC1;

    ASURA_UNITTEST_CHECK(xC2.GetR() == -10.0f && xC2.GetI() == 10.0f);
}
// match: 0x013223E0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_ComplexConjugateTest::PerformTest() {
    Asura_Complex xC1(1.0f, 3.0f);
    xC1.Conjugate();
    ASURA_UNITTEST_CHECK(xC1.GetR() == 1.0f && xC1.GetI() == -3.0f);

    Asura_Complex xC2(-5.3f, -4.2f);
    Asura_Complex xC3 = xC2.GetConjugate();
    ASURA_UNITTEST_CHECK(xC2.GetR() == -5.3f && xC2.GetI() == -4.2f);
    ASURA_UNITTEST_CHECK(xC3.GetR() == -5.3f && xC3.GetI() == 4.2f);
}


// match: 0x01322840
void Bounding_BoxAssignmentTest::PerformTest()
{
    Asura_Bounding_Box xBox1;
    Asura_Vector_3 xVec1(2.0f, 5.0f, 3.0f);
    Asura_Vector_3 xVec2(1.0f, 10.0f, 1.0f);
    Asura_Vector_3 xVec3(2.5f, 7.5f, 2.0f);

    xBox1.Reset();
    xBox1.Set(xVec1);
    xBox1.Set(xVec2);




    ASURA_UNITTEST_CHECK(xBox1.MinX == 1.0f && xBox1.MaxX == 2.0f && xBox1.MinY == 5.0f && xBox1.MaxY == 10.0f && xBox1.MinZ == 1.0f && xBox1.MaxZ == 3.0f);

    Asura_Bounding_Box xBox2;
    xBox2.Reset();
    xBox2.SetToPoint(xVec3);



    ASURA_UNITTEST_CHECK(xBox2.MinX == 2.5f && xBox2.MaxX == 2.5f && xBox2.MinY == 7.5f && xBox2.MaxY == 7.5f && xBox2.MinZ == 2.0f && xBox2.MaxZ == 2.0f);

    Asura_Bounding_Box xBox3;
    xBox3.Reset();
    xBox3.Set(xBox1);



    ASURA_UNITTEST_CHECK(xBox3.MinX == 1.0f && xBox3.MaxX == 2.0f && xBox3.MinY == 5.0f && xBox3.MaxY == 10.0f && xBox3.MinZ == 1.0f && xBox3.MaxZ == 3.0f);

    xBox2.Set(xBox1);



    ASURA_UNITTEST_CHECK(xBox2.MinX == 1.0f && xBox2.MaxX == 2.5f && xBox2.MinY == 5.0f && xBox2.MaxY == 10.0f && xBox2.MinZ == 1.0f && xBox2.MaxZ == 3.0f);

}
// match: 0x01322ED0
void Bounding_BoxOperatorsTest::PerformTest()
{
    Asura_Vector_3 xVec1(8.0f, 11.0f, 9.0f);
    Asura_Bounding_Box xBox1;
    xBox1.SetToPoint(xVec1);
    xBox1.Grow(4.0f);

    Asura_Vector_3 xVec2(4.0f, 7.0f, 5.0f);
    Asura_Vector_3 xVec3(12.0f, 15.0f, 13.0f);
    Asura_Bounding_Box xBox2;
    xBox2.Reset();
    xBox2.Set(xVec2);
    xBox2.Set(xVec3);

    Asura_Vector_3 xVec4(7.0f, 9.5f, 9.5f);
    Asura_Bounding_Box xBox3;
    xBox3.SetToPoint(xVec4);
    xBox3.Grow(2.0f);

    ASURA_UNITTEST_CHECK(xBox1 == xBox2);
    ASURA_UNITTEST_CHECK(xBox2 == xBox1);

    ASURA_UNITTEST_CHECK(xBox1 != xBox3);
    ASURA_UNITTEST_CHECK(xBox3 != xBox1);

    Asura_Vector_3 xOrigin(0.0f, 0.0f, 0.0f);
    Asura_Bounding_Box xBox4;
    xBox4.SetToPoint(xOrigin);
    xBox4.Grow(2.0f);
    xBox4.Scale(2.0f);
    Asura_Bounding_Box xBox5;
    xBox5.SetToPoint(xOrigin);
    xBox5.Grow(4.0f);
    ASURA_UNITTEST_CHECK(xBox4==xBox5);
}
// match: 0x01323580
void Bounding_BoxZeroTest::PerformTest()
{
    Asura_Vector_3 xVec1(2.0f, 5.0f, 3.0f);

    Asura_Bounding_Box xBox1;
    xBox1.SetToPoint(xVec1);
    xBox1.Zero();



    ASURA_UNITTEST_CHECK(xBox1.MinX == 0.0f && xBox1.MaxX == 0.0f && xBox1.MinY == 0.0f && xBox1.MaxY == 0.0f && xBox1.MinZ == 0.0f && xBox1.MaxZ == 0.0f);

    Asura_Vector_3 xVec2(4.0f, 7.0f, 5.0f);
    Asura_Vector_3 xVec3(10.0f, 15.0f, 15.0f);
    Asura_Bounding_Box xBox2;
    xBox2.Reset();
    xBox2.Set(xVec2);
    xBox2.Set(xVec3);
    xBox2.Zero();



    ASURA_UNITTEST_CHECK(xBox2.MinX == 0.0f && xBox2.MaxX == 0.0f && xBox2.MinY == 0.0f && xBox2.MaxY == 0.0f && xBox2.MinZ == 0.0f && xBox2.MaxZ == 0.0f);

    Asura_Bounding_Box xBox3;
    xBox3.Zero();



    ASURA_UNITTEST_CHECK(xBox3.MinX == 0.0f && xBox3.MaxX == 0.0f && xBox3.MinY == 0.0f && xBox3.MaxY == 0.0f && xBox3.MinZ == 0.0f && xBox3.MaxZ == 0.0f);
}
// match: 0x01323AE0
void Bounding_BoxGrowTest::PerformTest()
{
    Asura_Vector_3 xVec1(2.0f, 5.0f, 0.0f);

    Asura_Bounding_Box xBox1;
    xBox1.SetToPoint(xVec1);
    xBox1.Grow(2.0f);



    ASURA_UNITTEST_CHECK(xBox1.MinX == 0.0f && xBox1.MaxX == 4.0f && xBox1.MinY == 3.0f && xBox1.MaxY == 7.0f && xBox1.MinZ == -2.0f && xBox1.MaxZ == 2.0f);

    xBox1.Grow(3.0f);


    ASURA_UNITTEST_CHECK(xBox1.MinX == -3.0f && xBox1.MaxX == 7.0f && xBox1.MinY == 0.0f && xBox1.MaxY == 10.0f && xBox1.MinZ == -5.0f && xBox1.MaxZ == 5.0f);
}

// match: 0x01323E20
void Bounding_BoxDisplaceTest::PerformTest() {
    Asura_Vector_3 xVec1(2.0f, 5.0f, 0.0f);
    Asura_Vector_3 xVec2(1.0f, 2.0f, 1.0f);

    Asura_Bounding_Box xBox1;
    xBox1.SetToPoint(xVec1);
    xBox1.Grow(2.0f);
    xBox1.Displace(xVec2);



    ASURA_UNITTEST_CHECK(xBox1.MinX == 1.0f && xBox1.MaxX == 5.0f && xBox1.MinY == 5.0f && xBox1.MaxY == 9.0f && xBox1.MinZ == -1.0f && xBox1.MaxZ == 3.0f);

    xBox1.Displace(xVec2);


    ASURA_UNITTEST_CHECK(xBox1.MinX == 2.0f && xBox1.MaxX == 6.0f && xBox1.MinY == 7.0f && xBox1.MaxY == 11.0f && xBox1.MinZ == 0.0f && xBox1.MaxZ == 4.0f);
}
// match: 0x013241A0
void Bounding_BoxVolumeTest::PerformTest()
{
    Asura_Vector_3 xVec1(2.0f, 5.0f, 0.0f);

    Asura_Bounding_Box xBox1;
    xBox1.SetToPoint(xVec1);
    xBox1.Grow(2.0f);
    float fVol = xBox1.GetVolume();

    ASURA_UNITTEST_CHECK_FLOAT(fVol, 64.0f, fEPSILON);

    xBox1.Grow(2.0f);
    ASURA_UNITTEST_CHECK_FLOAT(xBox1.GetVolume(), 512.0f, fEPSILON);

    Asura_Vector_3 xVec2(4.0f, 7.0f, 5.0f);
    Asura_Vector_3 xVec3(10.0f, 15.0f, 15.0f);
    Asura_Bounding_Box xBox2;
    xBox2.Reset();
    xBox2.Set(xVec2);
    xBox2.Set(xVec3);

    ASURA_UNITTEST_CHECK_FLOAT(xBox2.GetVolume(), 480.0f, fEPSILON);
}
// match: 0x013246E0
void Bounding_BoxSurfaceTest::PerformTest()
{
    Asura_Vector_3 xVec1(2.0f, 5.0f, 0.0f);

    Asura_Bounding_Box xBox1;
    xBox1.SetToPoint(xVec1);
    xBox1.Grow(2.0f);
    float fSurf = xBox1.GetSurfaceArea();

    ASURA_UNITTEST_CHECK_FLOAT(fSurf, 96.0f, fEPSILON);

    xBox1.Grow(2.0f);
    ASURA_UNITTEST_CHECK_FLOAT(xBox1.GetSurfaceArea(), 384.0f, fEPSILON);

    Asura_Vector_3 xVec2(4.0f, 7.0f, 5.0f);
    Asura_Vector_3 xVec3(10.0f, 15.0f, 15.0f);
    Asura_Bounding_Box xBox2;
    xBox2.Reset();
    xBox2.Set(xVec2);
    xBox2.Set(xVec3);

    ASURA_UNITTEST_CHECK_FLOAT(xBox2.GetSurfaceArea(), 376.0f, fEPSILON); }

// match: 0x01324C20
void Bounding_BoxCentreTest::PerformTest() {
    Asura_Vector_3 xVec1(2.0f, 5.0f, 0.0f);

    Asura_Bounding_Box xBox1;
    xBox1.SetToPoint(xVec1);
    xBox1.Grow(2.0f);
    Asura_Vector_3 xVecR = xBox1.CalculateCentre();

    ASURA_UNITTEST_CHECK_EQUAL(xVecR, xVec1);

    xBox1.Grow(3.0f);
    ASURA_UNITTEST_CHECK_EQUAL(xBox1.CalculateCentre(), xVec1);

    Asura_Bounding_Box xBox2;
    xBox2.Reset();
    xBox2.Set(Asura_Vector_3(4.0f, 7.0f, 5.0f));
    xBox2.Set(Asura_Vector_3(10.0f, 15.0f, 15.0f));

    ASURA_UNITTEST_CHECK_EQUAL(xBox2.CalculateCentre(), Asura_Vector_3(7.0f, 11.0f, 10.0f));
}

// match: 0x01325100
void Bounding_BoxExtentTest::PerformTest() {
    Asura_Vector_3 xVec1(2.0f, 5.0f, 0.0f);

    Asura_Bounding_Box xBox1;
    xBox1.SetToPoint(xVec1);
    xBox1.Grow(2.0f);
    Asura_Vector_3 xVecR = xBox1.CalculateExtents();

    ASURA_UNITTEST_CHECK_EQUAL(xVecR, Asura_Vector_3(4.0f, 4.0f, 4.0f));

    Asura_Vector_3 xVec2(4.0f, 7.0f, 5.0f);
    Asura_Vector_3 xVec3(10.0f, 15.0f, 15.0f);
    Asura_Bounding_Box xBox2;
    xBox2.Reset();
    xBox2.Set(xVec2);
    xBox2.Set(xVec3);

    ASURA_UNITTEST_CHECK_EQUAL(xBox2.CalculateExtents(), Asura_Vector_3(6.0f, 8.0f, 10.0f));
}

// match: 0x01325570
void Bounding_BoxRadiusTest::PerformTest() {

    Asura_Vector_3 xVec1(2.0f, 5.0f, 0.0f);

    Asura_Bounding_Box xBox1;
    xBox1.SetToPoint(xVec1);
    xBox1.Grow(2.0f);
    float fRad = xBox1.CalculateRadius();

    ASURA_UNITTEST_CHECK_FLOAT(fRad, sqrtf(48.0f) * 0.5f, fEPSILON);

    xBox1.Grow(2.0f);
    ASURA_UNITTEST_CHECK_FLOAT(xBox1.CalculateRadius(), sqrtf(192.0f) * 0.5f, fEPSILON);
}
// match: 0x01325930
void Bounding_BoxIntersectSphereTest::PerformTest()
{



    Asura_Vector_3 xCenS(8.0f, 11.0f, 9.0f);

    Asura_Vector_3 xVec1(2.0f, 5.0f, 3.0f);

    Asura_Bounding_Box xBox1;
    xBox1.SetToPoint(xVec1);
    xBox1.Grow(2.0f);
    bool bTest = xBox1.IntersectsSphere(xCenS, 150.1f);

    ASURA_UNITTEST_CHECK(bTest);
    ASURA_UNITTEST_CHECK(xBox1.IntersectsSphere(xCenS,4.1f));
    ASURA_UNITTEST_CHECK(!xBox1.IntersectsSphere(xCenS,3.9f));
    ASURA_UNITTEST_CHECK(xBox1.IntersectsSphere(xCenS,4.0f));
    ASURA_UNITTEST_CHECK(xBox1.IntersectsSphere(xCenS,5.5f));
}
// match: 0x01325E10
void Bounding_BoxIntersectBoxTest::PerformTest()
{
    Asura_Vector_3 xVec1(8.0f, 11.0f, 9.0f);
    Asura_Bounding_Box xBox1;
    xBox1.SetToPoint(xVec1);
    xBox1.Grow(4.0f);

    Asura_Vector_3 xVec2(2.0f, 5.0f, 3.0f);
    Asura_Bounding_Box xBox2;
    xBox2.SetToPoint(xVec2);
    xBox2.Grow(2.5f);

    Asura_Vector_3 xVec3(12.0f, -15.0f, 13.0f);
    Asura_Bounding_Box xBox3;
    xBox3.SetToPoint(xVec3);
    xBox3.Grow(1.5f);

    Asura_Vector_3 xVec4(12.0f, 15.0f, 13.0f);
    Asura_Vector_3 xVec5(16.0f, 18.0f, 35.0f);
    Asura_Bounding_Box xBox4;
    xBox4.Reset();
    xBox4.Set(xVec4);
    xBox4.Set(xVec5);

    bool bTest = xBox1.Intersects(xBox2);
    ASURA_UNITTEST_CHECK(bTest);

    ASURA_UNITTEST_CHECK(!xBox1.Intersects(xBox3));
    ASURA_UNITTEST_CHECK(!xBox2.Intersects(xBox3));

    ASURA_UNITTEST_CHECK(xBox1.Intersects(xBox4));

    xBox4.Displace(Asura_Vector_3(0.1f, 0.0f, 0.0f));
    ASURA_UNITTEST_CHECK(!xBox1.Intersects(xBox4));
}
// match: 0x013264B0
void Bounding_BoxIntersectDisplacedBoxTest::PerformTest()
{
    Asura_Vector_3 xVec1(8.0f, 11.0f, 9.0f);
    Asura_Bounding_Box xBox1;
    xBox1.SetToPoint(xVec1);
    xBox1.Grow(4.0f);

    Asura_Vector_3 xVec2(-2.0f, -5.0f, -3.0f);
    Asura_Bounding_Box xBox2;
    xBox2.SetToPoint(xVec2);
    xBox2.Grow(2.5f);

    Asura_Vector_3 xVecD(4.0f, 10.0f, 6.0f);
    bool bTest = xBox1.Intersects(xBox2, xVecD);

    ASURA_UNITTEST_CHECK(bTest);
    ASURA_UNITTEST_CHECK(!xBox1.Intersects(xBox2, Asura_Vector_3(-20.0f, -20.0f, -20.0f ) ));


    ASURA_UNITTEST_CHECK(xBox1.Intersects(xBox2, Asura_Vector_3( 3.5f, 9.5f, 6.0f ) ));

    Asura_Bounding_Box xBox3;
    xBox3.Reset();
    xBox3.Set(Asura_Vector_3(2.0f, 3.0f, 5.0f));
    xBox3.Set(Asura_Vector_3(6.0f, 8.0f, 7.0f));

    ASURA_UNITTEST_CHECK(xBox1.Intersects(xBox3, Asura_Vector_3( 0.0f, 0.0f, 0.0f ) ));
    ASURA_UNITTEST_CHECK(!xBox2.Intersects(xBox3, Asura_Vector_3( 0.0f, 0.0f, 0.0f ) ));
}
// match: 0x01326C50
void Bounding_BoxIntersectionTest::PerformTest()
{
    Asura_Vector_3 xVec1(8.0f, 11.0f, 3.0f);
    Asura_Bounding_Box xBox1;
    xBox1.SetToPoint(xVec1);
    xBox1.Grow(4.0f);

    Asura_Vector_3 xVec2(2.0f, 5.0f, 9.0f);
    Asura_Bounding_Box xBox2;
    xBox2.SetToPoint(xVec2);
    xBox2.Grow(2.5f);

    Asura_Bounding_Box xBox3;
    xBox3.Zero();
    xBox3 = xBox1.Intersection(xBox2);



    ASURA_UNITTEST_CHECK(xBox3.MinX == 4.0f && xBox3.MaxX == 4.5f && xBox3.MinY == 7.0f && xBox3.MaxY == 7.5f && xBox3.MinZ == 6.5f && xBox3.MaxZ == 7.0f);




    ASURA_UNITTEST_CHECK(xBox1.MinX == 4.0f && xBox1.MaxX == 12.0f && xBox1.MinY == 7.0f && xBox1.MaxY == 15.0f && xBox1.MinZ == -1.0f && xBox1.MaxZ == 7.0f);


    ASURA_UNITTEST_CHECK(xBox2.MinX == -0.5f && xBox2.MaxX == 4.5f && xBox2.MinY == 2.5f && xBox2.MaxY == 7.5f && xBox2.MinZ == 6.5f && xBox2.MaxZ == 11.5f);
}
// match: 0x013271A0
void Bounding_BoxContainsTest::PerformTest()
{
    Asura_Vector_3 xVec1(8.0f, 11.0f, 9.0f);
    Asura_Bounding_Box xBox1;
    xBox1.SetToPoint(xVec1);
    xBox1.Grow(4.0f);

    Asura_Vector_3 xVec2(7.0f, 9.5f, 9.5f);
    Asura_Bounding_Box xBox2;
    xBox2.SetToPoint(xVec2);
    xBox2.Grow(2.0f);

    ASURA_UNITTEST_CHECK(xBox1.Contains(xBox2));
    ASURA_UNITTEST_CHECK(!xBox2.Contains(xBox1));

    Asura_Vector_3 xVec3(2.0f, 1.5f, 3.2f);
    Asura_Vector_3 xVec4(4.0f, 6.0f, 9.0f);
    Asura_Vector_3 xVec5(10.0f, 12.0f, 11.0f);
    Asura_Vector_3 xVec6(-3.0f, 0.0f, 8.0f);

    ASURA_UNITTEST_CHECK(!xBox1.Contains(xVec3));
    ASURA_UNITTEST_CHECK(!xBox1.Contains(xVec4));
    ASURA_UNITTEST_CHECK(xBox1.Contains(xVec5));
    ASURA_UNITTEST_CHECK(!xBox1.Contains(xVec6));
}

// match: 0x01327850
void Bounding_BoxMinDistanceTest::PerformTest() {
    Asura_Vector_3 xVec1(3.0f, 1.0f, 4.0f);
    Asura_Bounding_Box xBox1;
    xBox1.SetToPoint(xVec1);
    xBox1.Grow(4.0f);

    Asura_Vector_3 xVec2(2.0f, 1.5f, 3.2f);
    Asura_Vector_3 xVec3(4.0f, 6.0f, 9.0f);
    Asura_Vector_3 xVec4(10.0f, 12.0f, 11.0f);
    Asura_Vector_3 xVec5(-3.0f, 0.0f, 8.0f);

    ASURA_UNITTEST_CHECK_FLOAT(xBox1.GetSqdMinDistFromPoint(xVec2), 0.0f, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(xBox1.GetSqdMinDistFromPoint(xVec3), 2.0f, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(xBox1.GetSqdMinDistFromPoint(xVec4), 67.0f, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(xBox1.GetSqdMinDistFromPoint(xVec5), 4.0f, fEPSILON);

    Asura_Bounding_Box xBox2;
    xBox2.SetToPoint(xVec2);
    xBox2.Grow(1.0f);

    Asura_Bounding_Box xBox3;
    xBox3.SetToPoint(xVec4);
    xBox3.Grow(1.0f);

    ASURA_UNITTEST_CHECK_FLOAT(xBox1.GetSqdMinDistFromBB(xBox2), 0.0f, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(xBox1.GetSqdMinDistFromBB(xBox3), 44.0f, fEPSILON);
}
// match: 0x013281F0
void Bounding_BoxFromOBBTest::PerformTest()
{
    Asura_Bounding_Box xObb;
    Asura_Vector_3 xOrigin(0.0f, 0.0f, 0.0f);
    xObb.SetToPoint(xOrigin);
    xObb.Grow(2.0f);
    xObb.MaxX = 4.0f;
    xObb.MinX = -4.0f;
    Asura_Matrix_3x3 xOri(0.0f, 1.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    Asura_Bounding_Box xAABB;
    xAABB.FromOBB(xObb, xOri, false);
    Asura_Bounding_Box xTarget;
    xTarget.SetToPoint(xOrigin);
    xTarget.Grow(2.0f);
    xTarget.MaxY = 4.0f;
    xTarget.MinY = -4.0f;
    ASURA_UNITTEST_CHECK(xTarget == xAABB);
}


// match: 0x013284B0
void Bounding_RectangleShrinkTest::PerformTest()
{
    Asura_Bounding_Rectangle xBox1(3.0f, 9.0f, 9.0f, 15.0f);

    xBox1.Shrink(2.0f);


    ASURA_UNITTEST_CHECK(xBox1.MinX == 5.0f && xBox1.MaxX == 7.0f && xBox1.MinY == 11.0f && xBox1.MaxY == 13.0f);

    xBox1.Shrink(1.0f);


    ASURA_UNITTEST_CHECK(xBox1.MinX == 6.0f && xBox1.MaxX == 6.0f && xBox1.MinY == 12.0f && xBox1.MaxY == 12.0f);
}

// match: 0x01328910
void Bounding_RectangleGrowTest::PerformTest() {
    Asura_Bounding_Rectangle xBox1(2.0f, 5.0f, 3.0f, 6.0f);

    xBox1.Grow(2.0f);


    ASURA_UNITTEST_CHECK(xBox1.MinX == 0.0f && xBox1.MaxX == 5.0f && xBox1.MinY == 3.0f && xBox1.MaxY == 8.0f);

    xBox1.Grow(3.0f);


    ASURA_UNITTEST_CHECK(xBox1.MinX == -3.0f && xBox1.MaxX == 8.0f && xBox1.MinY == 0.0f && xBox1.MaxY == 11.0f);
}
// match: 0x01328CF0
void Bounding_RectangleOperatorsTest::PerformTest()
{
    Asura_Bounding_Rectangle xBox1(2.0f, 5.0f, 3.0f, 6.0f);

    xBox1 *= 10.0f;


    ASURA_UNITTEST_CHECK(xBox1.MinX == 20.0f && xBox1.MaxX == 30.0f && xBox1.MinY == 50.0f && xBox1.MaxY == 60.0f);

    Asura_Bounding_Rectangle xBox2 = xBox1 * 0.5f;


    ASURA_UNITTEST_CHECK(xBox2.MinX == 10.0f && xBox2.MaxX == 15.0f && xBox2.MinY == 25.0f && xBox2.MaxY == 30.0f);

    Asura_Bounding_Rectangle xBox3(10.0f, 25.0f, 15.0f, 30.0f);

    ASURA_UNITTEST_CHECK(xBox2 == xBox3);
    ASURA_UNITTEST_CHECK(xBox1 != xBox3);
}


// match: 0x013292E0
void Hermite_SplineGetTest::PerformTest()
{
    Asura_Vector_3 xPos0(0.0f, 0.0f, 0.0f);
    Asura_Vector_3 xPos1(1.0f, 1.0f, 1.0f);
    Asura_Vector_3 xVel0(0.0f, 1.0f, 0.0f);
    Asura_Vector_3 xVel1(0.0f, 1.0f, 0.0f);

    Asura_HermiteSpline xSpline;
    xSpline.Recalculate(xPos0, xPos1, xVel0, xVel1);

    Asura_Vector_3 xOut0, xOut1, xOut2, xOut3, xOut4, xOut5;
    xSpline.GetPosition(0.0f, xOut0);
    xSpline.GetPosition(1.0f, xOut2);
    xSpline.GetPosition(0.5f, xOut4);
    xSpline.GetVelocity(0.0f, xOut1);
    xSpline.GetVelocity(1.0f, xOut3);
    xSpline.GetVelocity(0.5f, xOut5);

    Asura_Vector_3 xTargetPos(0.5f, 0.5f, 0.5f);
    Asura_Vector_3 xTargetVel(1.5f, 1.0f, 1.5f);

    ASURA_UNITTEST_CHECK(xOut0 == xPos0);
    ASURA_UNITTEST_CHECK(xOut2 == xPos1);
    ASURA_UNITTEST_CHECK(xOut4 == xTargetPos);
    ASURA_UNITTEST_CHECK(xOut1 == xVel0);
    ASURA_UNITTEST_CHECK(xOut3 == xVel1);
    ASURA_UNITTEST_CHECK(xOut5 == xTargetVel);
}


// match: 0x01329AD0
void SphericalHarmonics_3ZeroTest::PerformTest()
{
    Asura_SphericalHarmonics_Order3 xSH;
    xSH[0] = 1.0f;
    ASURA_UNITTEST_CHECK(!xSH.IsZero());
    xSH.Zero();
    ASURA_UNITTEST_CHECK(xSH.IsZero());
}
// match: 0x01329E00
void SphericalHarmonics_3EqualityTest::PerformTest()
{
    Asura_SphericalHarmonics_Order3 xSH, xSH2;
    xSH[0] = 1.0f;
    xSH2 = xSH;
    ASURA_UNITTEST_CHECK(xSH == xSH2);
}

// match: 0x01329FF0
void SphericalHarmonics_3AddSampleForDirectionTest::PerformTest() {
    Asura_SphericalHarmonics_Order3 xSH;
    xSH.Zero();
    Asura_Vector_3 xNormal(0.0f, 0.0f, 1.0f);
    xSH.AddSampleForDirection(1.0f, xNormal);
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, xSH[0]);
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, xSH[1]);
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, xSH[2]);
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, xSH[3]);
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, xSH[4]);
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, xSH[5]);
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, xSH[6]);
    ASURA_UNITTEST_CHECK_EQUAL(2.0f, xSH[7]);
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, xSH[8]);
}
// match: 0x0132AB50
void SphericalHarmonics_3ZerothOrderTest::PerformTest()
{
    Asura_SphericalHarmonics_Order3 xSH;
    xSH[0] = 15.0f;
    ASURA_UNITTEST_CHECK_EQUAL(15.0f, xSH.GetZerothOrderOcclusionTerm());
}

// match: 0x0132AD20
void SphericalHarmonics_3EvaluateInDirectionTest::PerformTest() {
    Asura_SphericalHarmonics_Order3 xSH;
    Asura_Vector_3 xNormal(0.0f, 0.0f, 1.0f);
    Asura_Vector_3 xSecond(1.0f, 1.0f, 1.0f);
    xSecond.Normalise();
    xSH.Zero();
    xSH.AddSampleForDirection(1.0f, xSecond);
    float f = xSH.EvaluateInDirection(xNormal);
    ASURA_UNITTEST_CHECK_FLOAT(1.57735f, f, 0.000001f);
}
// match: 0x0132B110
void SphericalHarmonics_3IntegrateTest::PerformTest()
{
    Asura_SphericalHarmonics_Order3 xSH1;
    Asura_SphericalHarmonics_Order3 xSH2;
    Asura_Vector_3 xNormal(2.0f, 0.0f, 1.0f);
    xNormal.Normalise();
    Asura_Vector_3 xSecond(0.0f, 1.0f, 1.0f);
    xSecond.Normalise();
    xSH1.Zero();
    xSH2.Zero();
    xSH1.AddSampleForDirection(1.0f, xNormal);
    xSH2.AddSampleForDirection(1.0f, xSecond);
    float f = xSH1.Integrate(xSH2);
    ASURA_UNITTEST_CHECK_FLOAT(0.716228f, f, 0.000001f);
}

// match: 0x0132B460
void SphericalHarmonics_3ScaleTest::PerformTest() {
    Asura_SphericalHarmonics_Order3 xSH;
    xSH[0] = 1.0f; xSH[1] = 2.0f;
    xSH.ScaleCoefficientsForNSamples(2.0f);
    ASURA_UNITTEST_CHECK_FLOAT(0.5f, xSH[0], 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xSH[1], 0.000001f);
    xSH.Scale(2.0f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xSH[0], 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xSH[1], 0.000001f);
}
// match: 0x0132BAE0
void SphericalHarmonics_3PlusEqualsTest::PerformTest()
{
    Asura_SphericalHarmonics_Order3 xSH, xSH2;
    xSH[0] = 2.0f;
    xSH2[0] = 3.0f;
    xSH += xSH2;
    ASURA_UNITTEST_CHECK_EQUAL(5.0f, xSH[0]);
}
// match: 0x0132BD50
void SphericalHarmonics_3TimesEqualsTest::PerformTest()
{
    Asura_SphericalHarmonics_Order3 xSH, xSH2;
    xSH[0] = 2.0f;
    xSH2[0] = 3.0f;
    xSH *= xSH2;
    ASURA_UNITTEST_CHECK_EQUAL(6.0f, xSH[0]);
}
// match: 0x0132C060
void SphericalHarmonics_2SetTest::PerformTest()
{
    Asura_SphericalHarmonics_Order3 xSHR, xSHG, xSHB;
    xSHR[0] = 4.0f;
    xSHG[0] = 2.0f;
    xSHB[0] = 3.0f;
    Asura_SphericalHarmonics_Order2_RGB xSH;
    xSH.Set(xSHR, xSHG, xSHB);
    ASURA_UNITTEST_CHECK_EQUAL(4.0f, xSH[0]);
    ASURA_UNITTEST_CHECK_EQUAL(2.0f, xSH[4]);
    ASURA_UNITTEST_CHECK_EQUAL(3.0f, xSH[8]);
}
// match: 0x0132C5B0
void SphericalHarmonics_2ScaledAddTest::PerformTest()
{
    Asura_SphericalHarmonics_Order3 xSHR, xSHG, xSHB;
    xSHR[0] = 4.0f;
    xSHG[0] = 2.0f;
    xSHB[0] = 3.0f;
    Asura_SphericalHarmonics_Order2_RGB xSH, xSH2;
    xSH.Set(xSHR, xSHG, xSHB);
    xSH2.Set(xSHR, xSHG, xSHB);
    xSH.ScaledAdd(xSH2, 2.0f);
    ASURA_UNITTEST_CHECK_EQUAL(12.0f, xSH[0]);
}
// match: 0x0132C840
void SphericalHarmonics_2ScaleTest::PerformTest()
{
    Asura_SphericalHarmonics_Order3 xSHR, xSHG, xSHB;
    xSHR[0] = 4.0f;
    xSHG[0] = 2.0f;
    xSHB[0] = 3.0f;
    Asura_SphericalHarmonics_Order2_RGB xSH;
    xSH.Set(xSHR, xSHG, xSHB);
    xSH.Scale(3.0f);
    ASURA_UNITTEST_CHECK_EQUAL(12.0f, xSH[0]);
}
// match: 0x0132CA90
void SphericalHarmonics_2ZeroTest::PerformTest()
{
    Asura_SphericalHarmonics_Order3 xSHR, xSHG, xSHB;
    xSHR[0] = 4.0f;
    xSHG[0] = 2.0f;
    xSHB[0] = 3.0f;
    Asura_SphericalHarmonics_Order2_RGB xSH;
    xSH.Set(xSHR, xSHG, xSHB);
    xSH.Zero();
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, xSH[0]);
}
// match: 0x0132CCD0
void SphericalHarmonics_2PlusEqualsTest::PerformTest()
{
    Asura_SphericalHarmonics_Order3 xSHR, xSHG, xSHB;
    xSHR[0] = 4.0f;
    xSHG[0] = 2.0f;
    xSHB[0] = 3.0f;
    Asura_SphericalHarmonics_Order2_RGB xSH, xSH2;
    xSH.Set(xSHR, xSHG, xSHB);
    xSH2.Set(xSHG, xSHB, xSHR);
    xSH += xSH2;
    ASURA_UNITTEST_CHECK_EQUAL(6.0f, xSH[0]);
}
// match: 0x0132CF50
void SphericalHarmonics_2AddSampleForDirectionTest::PerformTest()
{
    Asura_SphericalHarmonics_Order2_RGB xSH;
    Asura_Vector_3 xNormal(0.0f, 0.0f, 1.0f);
    xSH.Zero();
    xSH.AddSampleForDirection(0.25f, 0.5f, 1.0f, xNormal);
    ASURA_UNITTEST_CHECK_EQUAL(0.25f, xSH[0]);
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, xSH[1]);
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, xSH[2]);
    ASURA_UNITTEST_CHECK_EQUAL(0.25f, xSH[3]);
    ASURA_UNITTEST_CHECK_EQUAL(0.5f, xSH[4]);
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, xSH[8]);
}
// match: 0x0132D620
void SphericalHarmonics_2RotateToModelSpaceTest::PerformTest()
{
    Asura_Matrix_3x3 xOri(0.0f, 1.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    Asura_SphericalHarmonics_Order2_RGB xSH;
    xSH.Zero();
    xSH[0] = 1.0f;
    xSH[1] = 1.0f;
    xSH[2] = 0.3f;
    xSH.RotateToModelspace(xOri);
    ASURA_UNITTEST_CHECK_FLOAT(-0.3f, xSH[1], 0.000001f);
}
// match: 0x0132DC20
void SphericalHarmonics_2GetBrighestDirectionTest::PerformTest()
{
    Asura_Vector_3 xDirection;
    Asura_Vector_3 xNormal(1.0f, 1.0f, 0.0f);
    xNormal.Normalise();
    Asura_SphericalHarmonics_Order2_RGB xSH;
    xSH.Zero();
    xSH.AddSampleForDirection(0.2f, 0.2f, 0.2f, xNormal);
    xSH.GetBrightestDirection(xDirection);
    Asura_Vector_3 xTarget(0.707107f, 0.707107f, 0.0f);
    ASURA_UNITTEST_CHECK(xTarget.ApproximatelyEquals(xDirection));
}

// match: 0x0132DF30
void SphericalHarmonics_2ColouriseTest::PerformTest() {
    Asura_Vector_3 xDirection;
    Asura_Vector_3 xNormal(1.0f, 1.0f, 0.0f);
    xNormal.Normalise();
    Asura_SphericalHarmonics_Order2_RGB xSH;
    xSH.Zero();
    xSH.AddSampleForDirection(0.2f, 0.2f, 0.2f, xNormal);
    xSH.GetBrightestDirection(xDirection);
    xSH.Colourise(1.0f, 0.5f, 0.5f, 0.8f);
    ASURA_UNITTEST_CHECK_FLOAT(0.2f, xSH[0], 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(0.12f, xSH[4], 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(0.12f, xSH[8], 0.000001f);
}


// match: 0x0132E600
void OBBConstructorsTest::PerformTest()
{
    Asura_AVector3 xHalfExtents(2.0f, 1.0f, 1.0f);
    Asura_AVector3 xCentre(0.0f, 0.0f, 0.0f);
    Asura_Vector_3 xOrigin(0.0f, 0.0f, 0.0f);
    Asura_AMatrix3x3 xMatrix(0.0f, 1.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    Asura_Bounding_Box xBox;
    xBox.SetToPoint(xOrigin);
    xBox.Grow(1.0f);
    xBox.MaxY = 2.0f;
    xBox.MinY = -2.0f;
    Asura_OBB xOBB1(xHalfExtents, xCentre, xMatrix);
    Asura_OBB xOBB2(xBox);
    Asura_OBB xOBB3(1.0f);
    Asura_OBB xOBB4(xBox, xHalfExtents);
    Asura_OBB xOBB5(xBox, xMatrix);
    Asura_OBB xOBB6(xBox, xHalfExtents, xMatrix);

    Asura_Bounding_Box xRes1, xRes2;
    xOBB1.CalculateEnclosingAABB(xRes1);
    xOBB2.CalculateEnclosingAABB(xRes2);
    ASURA_UNITTEST_CHECK(xRes1==xRes2);
    xRes1.MinX = xRes1.MinY = xRes1.MinZ = -1.0f;
    xRes1.MaxX = xRes1.MaxY = xRes1.MaxZ = 1.0f;
    xOBB3.CalculateEnclosingAABB(xRes2);
    ASURA_UNITTEST_CHECK(xRes1==xRes2);
    xOBB4.CalculateEnclosingAABB(xRes2);
    xRes1.MinX = 1.0f; xRes1.MinY = -1.0f; xRes1.MinZ = 0.0f;
    xRes1.MaxX = 3.0f; xRes1.MaxY = 3.0f; xRes1.MaxZ = 2.0f;
    ASURA_UNITTEST_CHECK(xRes1==xRes2);
    xOBB5.CalculateEnclosingAABB(xRes2);
    xRes1.MinX = -2.0f; xRes1.MinY = -1.0f; xRes1.MinZ = -1.0f;
    xRes1.MaxX = 2.0f; xRes1.MaxY = 1.0f; xRes1.MaxZ = 1.0f;
    ASURA_UNITTEST_CHECK(xRes1==xRes2);
    xOBB6.CalculateEnclosingAABB(xRes2);
    xRes1.MinX = 0.0f; xRes1.MinY = 0.0f; xRes1.MinZ = 0.0f;
    xRes1.MaxX = 4.0f; xRes1.MaxY = 2.0f; xRes1.MaxZ = 2.0f;
    ASURA_UNITTEST_CHECK(xRes1==xRes2);
}
// match: 0x0132F0A0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void OBBBasicAccessorsTest::PerformTest() {
    Asura_Vector_3 xOrigin(0.0f, 0.0f, 0.0f);
    Asura_OBB xObb(1.0f);

    Asura_AVector3 xHalfExtents(1.0f, 1.0f, 1.0f);
    xObb.SetHalfExtents(xHalfExtents);
    xHalfExtents = xObb.GetHalfExtents();
    Asura_AVector3 xTarget(1.0f, 1.0f, 1.0f);
    ASURA_UNITTEST_CHECK(xTarget == xHalfExtents);

    Asura_Bounding_Box xBox;
    xBox.SetToPoint(xOrigin);
    xBox.Grow(1.0f);
    xObb.SetHalfExtents(xBox);
    xHalfExtents = xObb.GetHalfExtents();
    ASURA_UNITTEST_CHECK(xTarget == xHalfExtents);

    Asura_AMatrix3x3 xOri(0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    xObb.SetOrientation(xOri);
    ASURA_UNITTEST_CHECK(xOri == xObb.GetOrientation());

    xHalfExtents = Asura_AVector3(4.0f, 3.0f, 2.0f);
    xObb.SetHalfExtents(xHalfExtents);
    ASURA_UNITTEST_CHECK_EQUAL(2.0f, xObb.GetMinimumHalfExtent());
    ASURA_UNITTEST_CHECK_EQUAL(4.0f, xObb.GetMaximumHalfExtent());
    xObb.SetCentre(xHalfExtents);
    Asura_AVector3 xRes = xObb.GetMinPosition();
    Asura_AVector3 xAOrigin(0.0f, 0.0f, 0.0f);
    ASURA_UNITTEST_CHECK(xAOrigin == xRes);
    xTarget = Asura_AVector3(8.0f, 6.0f, 4.0f);
    xRes = xObb.GetMaxPosition();
    ASURA_UNITTEST_CHECK(xTarget == xRes);
}
// match: 0x0132FBB0
void OBBGetCentreAndHalfExtentAlongAxisTest::PerformTest()
{
    Asura_OBB xObb(1.0f);
    Asura_AVector3 xHalfExtents(1.0f, 2.0f, 3.0f);
    xObb.SetHalfExtents(xHalfExtents);
    xObb.SetCentre(xHalfExtents);
    Asura_AVector3 xAxis(1.0f, 1.0f, 0.0f);
    xAxis.Normalise();
    float fCentre, fHalfExtent;
    xObb.GetCentreAndHalfExtentAlongAxis(xAxis, fCentre, fHalfExtent);
    ASURA_UNITTEST_CHECK_FLOAT(2.12132f, fCentre, 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(2.12132f, fHalfExtent, 0.000001f);
}

// match: 0x0132FFB0
void OBBGetExtentsAlongAxisTest::PerformTest() {
    Asura_OBB xObb(1.0f);
    Asura_AVector3 xHalfExtents(1.0f, 2.0f, 3.0f);
    xObb.SetHalfExtents(xHalfExtents);
    xObb.SetCentre(xHalfExtents);
    Asura_AVector3 xAxis(1.0f, 1.0f, 0.0f);
    xAxis.Normalise();
    float fMinExtent, fMaxExtent;
    xObb.GetExtentsAlongAxis(xAxis, fMinExtent, fMaxExtent);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, fMinExtent, 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(4.24264f, fMaxExtent, 0.000001f);
}
// match: 0x013303B0
void OBBGetPrimaryAxisTest::PerformTest()
{
    Asura_OBB xObb(1.0f);
    Asura_AVector3 xHalfExtents(1.0f, 2.0f, 3.0f);
    xObb.SetHalfExtents(xHalfExtents);
    xObb.SetCentre(xHalfExtents);
    Asura_AMatrix3x3 xOri(0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    xObb.SetOrientation(xOri);

    Asura_AVector3 xAxis;
    float fRadius;
    xObb.GetPrimaryAxisAndItsRadius(xAxis, fRadius);
    Asura_AVector3 xTarget(0.0f, 0.0f, 3.0f);
    ASURA_UNITTEST_CHECK(xTarget == xAxis);
    ASURA_UNITTEST_CHECK_EQUAL(2.0f, fRadius);
}
// match: 0x01330760
void OBBIntersectsTest::PerformTest()
{
    Asura_OBB xObb(1.0f);
    Asura_AVector3 xHalfExtents(1.0f, 2.0f, 3.0f);
    xObb.SetHalfExtents(xHalfExtents);
    xObb.SetCentre(xHalfExtents);
    Asura_AMatrix3x3 xOri(0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    xObb.SetOrientation(xOri);

    Asura_OBB xSecondObb(1.0f);
    ASURA_UNITTEST_CHECK(xObb.Intersects( xSecondObb ));

    Asura_OBB xThirdObb(0.9f);
    ASURA_UNITTEST_CHECK(! xObb.Intersects( xThirdObb ));
}



// match: 0x01330AB0
void Asura_MathsHalfToFloatTest::PerformTest()
{

    Asura_HalfFloat h1(1.0f);
    ASURA_UNITTEST_CHECK(((float)h1) == 1.0f);


    Asura_HalfFloat h2(static_cast<unsigned short>(0x0200));
    float f2 = 1.0f / 32768.0f;
    ASURA_UNITTEST_CHECK(((float)h2) == f2);


    Asura_HalfFloat h3(f2);
    ASURA_UNITTEST_CHECK(h3 == h2);
}


// match: 0x01330E30
void Asura_MathsWrappedEulerLerpTest::PerformTest()
{
    Asura_Interpolator_WrappedEulerLerp xLerp(Asura_Euler_3(0.0f, 0.0f, 0.0f));
    xLerp.SetTargetValue(Asura_Euler_3(Asura_Maths::Deg90, Asura_Maths::Deg90, Asura_Maths::Deg90), 1.0f);
    Asura_Euler_3 xResult = xLerp.UpdateTimer(0.5f);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(45.0f), xResult.x, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(45.0f), xResult.y, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(45.0f), xResult.z, fEPSILON);





    xLerp.SetValues(Asura_Euler_3(Asura_Maths::DegToRad(30.0f), Asura_Maths::DegToRad(-150.0f), 0.0f),
                    Asura_Euler_3(Asura_Maths::Deg90, Asura_Maths::DegToRad(90.0f), 0.0f),
                    1.0f);
    xResult = xLerp.UpdateTimer(0.5f);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(60.0f), xResult.x, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(150.0f), xResult.y, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(0.0f), xResult.z, fEPSILON);
}
// match: 0x01331920
void Asura_MathsCurvesTest::PerformTest()
{
    float fRnd = Asura_Random::GetFloat(0.0f, 1.0f);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(0.0f, Asura_Interpolate::CURVE_NONE), Asura_Interpolate::CURVE_NONE), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(0.2f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(0.2f, Asura_Interpolate::CURVE_NONE), Asura_Interpolate::CURVE_NONE), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(0.5f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(0.5f, Asura_Interpolate::CURVE_NONE), Asura_Interpolate::CURVE_NONE), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(0.8f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(0.8f, Asura_Interpolate::CURVE_NONE), Asura_Interpolate::CURVE_NONE), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(1.0f, Asura_Interpolate::CURVE_NONE), Asura_Interpolate::CURVE_NONE), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(fRnd, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(fRnd, Asura_Interpolate::CURVE_NONE), Asura_Interpolate::CURVE_NONE), 0.0001);

    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(0.0f, Asura_Interpolate::CURVE_SMOOTH_START), Asura_Interpolate::CURVE_SMOOTH_START), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(0.2f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(0.2f, Asura_Interpolate::CURVE_SMOOTH_START), Asura_Interpolate::CURVE_SMOOTH_START), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(0.5f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(0.5f, Asura_Interpolate::CURVE_SMOOTH_START), Asura_Interpolate::CURVE_SMOOTH_START), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(0.8f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(0.8f, Asura_Interpolate::CURVE_SMOOTH_START), Asura_Interpolate::CURVE_SMOOTH_START), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(1.0f, Asura_Interpolate::CURVE_SMOOTH_START), Asura_Interpolate::CURVE_SMOOTH_START), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(fRnd, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(fRnd, Asura_Interpolate::CURVE_SMOOTH_START), Asura_Interpolate::CURVE_SMOOTH_START), 0.0001);

    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(0.0f, Asura_Interpolate::CURVE_SMOOTH_END), Asura_Interpolate::CURVE_SMOOTH_END), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(0.2f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(0.2f, Asura_Interpolate::CURVE_SMOOTH_END), Asura_Interpolate::CURVE_SMOOTH_END), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(0.5f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(0.5f, Asura_Interpolate::CURVE_SMOOTH_END), Asura_Interpolate::CURVE_SMOOTH_END), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(0.8f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(0.8f, Asura_Interpolate::CURVE_SMOOTH_END), Asura_Interpolate::CURVE_SMOOTH_END), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(1.0f, Asura_Interpolate::CURVE_SMOOTH_END), Asura_Interpolate::CURVE_SMOOTH_END), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(fRnd, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(fRnd, Asura_Interpolate::CURVE_SMOOTH_END), Asura_Interpolate::CURVE_SMOOTH_END), 0.0001);

    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(0.0f, Asura_Interpolate::CURVE_HERMITE_BLEND), Asura_Interpolate::CURVE_HERMITE_BLEND), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(0.2f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(0.2f, Asura_Interpolate::CURVE_HERMITE_BLEND), Asura_Interpolate::CURVE_HERMITE_BLEND), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(0.3f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(0.3f, Asura_Interpolate::CURVE_HERMITE_BLEND), Asura_Interpolate::CURVE_HERMITE_BLEND), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(0.5f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(0.5f, Asura_Interpolate::CURVE_HERMITE_BLEND), Asura_Interpolate::CURVE_HERMITE_BLEND), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(0.7f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(0.7f, Asura_Interpolate::CURVE_HERMITE_BLEND), Asura_Interpolate::CURVE_HERMITE_BLEND), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(0.8f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(0.8f, Asura_Interpolate::CURVE_HERMITE_BLEND), Asura_Interpolate::CURVE_HERMITE_BLEND), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(1.0f, Asura_Interpolate::CURVE_HERMITE_BLEND), Asura_Interpolate::CURVE_HERMITE_BLEND), 0.0001);
    ASURA_UNITTEST_CHECK_FLOAT(fRnd, Asura_Interpolate::GetInverseCurveValue(Asura_Interpolate::GetCurveValue(fRnd, Asura_Interpolate::CURVE_HERMITE_BLEND), Asura_Interpolate::CURVE_HERMITE_BLEND), 0.0001);
}

// match: 0x013343B0
inline SegmentNearestPointOnLineSegmentTest::SegmentNearestPointOnLineSegmentTest() : PARENT("Segment: NearestPointOnLineSegment") {}
// data: 0x01E59EC4
SegmentNearestPointOnLineSegmentTest SegmentNearestPointOnLineSegmentInstance;

// match: 0x01334500
inline SegmentGetMinDistSqdBetweenLineSegmentAndRayTest::SegmentGetMinDistSqdBetweenLineSegmentAndRayTest() : PARENT("Segment: GetMinDistSqdBetweenLineSegmentAndRay") {}
// data: 0x01E59EDC
SegmentGetMinDistSqdBetweenLineSegmentAndRayTest SegmentGetMinDistSqdBetweenLineSegmentAndRayInstance;

// match: 0x01334650
inline SegmentRayIntersectsTest::SegmentRayIntersectsTest() : PARENT("Segment: RayIntersects") {}
// data: 0x01E59EF4
SegmentRayIntersectsTest SegmentRayIntersectsInstance;

// match: 0x013347A0
inline IntVector2ArrayAccessorsTest::IntVector2ArrayAccessorsTest() : PARENT("IntVector2: ArrayAccessors") {}
// data: 0x01E59F0C
IntVector2ArrayAccessorsTest IntVector2ArrayAccessorsInstance;

// match: 0x013348F0
inline IntVector2ScalingTest::IntVector2ScalingTest() : PARENT("IntVector2: Scaling") {}
// data: 0x01E59F24
IntVector2ScalingTest IntVector2ScalingInstance;

// match: 0x01334A40
inline IntVector2AdditionTest::IntVector2AdditionTest() : PARENT("IntVector2: Addition") {}
// data: 0x01E59F3C
IntVector2AdditionTest IntVector2AdditionInstance;

// match: 0x01334B90
inline IntVector2PlusEqualsTest::IntVector2PlusEqualsTest() : PARENT("IntVector2: PlusEquals") {}
// data: 0x01E59F54
IntVector2PlusEqualsTest IntVector2PlusEqualsInstance;

// match: 0x01334CE0
inline IntVector2SubtractionTest::IntVector2SubtractionTest() : PARENT("IntVector2: Subtraction") {}
// data: 0x01E59F6C
IntVector2SubtractionTest IntVector2SubtractionInstance;

// match: 0x01334E30
inline IntVector2MinusEqualsTest::IntVector2MinusEqualsTest() : PARENT("IntVector2: MinusEquals") {}
// data: 0x01E59F84
IntVector2MinusEqualsTest IntVector2MinusEqualsInstance;

// match: 0x01334F80
inline IntVector2TimesTest::IntVector2TimesTest() : PARENT("IntVector2: Times") {}
// data: 0x01E59F9C
IntVector2TimesTest IntVector2TimesInstance;

// match: 0x013350D0
inline IntVector2TimesEqualsTest::IntVector2TimesEqualsTest() : PARENT("IntVector2: TimesEquals") {}
// data: 0x01E59FB4
IntVector2TimesEqualsTest IntVector2TimesEqualsInstance;

// match: 0x01335220
inline IntVector2DivideEqualsTest::IntVector2DivideEqualsTest() : PARENT("IntVector2: DivideEquals") {}
// data: 0x01E59FCC
IntVector2DivideEqualsTest IntVector2DivideEqualsInstance;

// match: 0x01335370
inline IntVector2EqualityTest::IntVector2EqualityTest() : PARENT("IntVector2: Equality") {}
// data: 0x01E59FE4
IntVector2EqualityTest IntVector2EqualityInstance;

// match: 0x013354C0
inline IntVector2InequalityTest::IntVector2InequalityTest() : PARENT("IntVector2: Inequality") {}
// data: 0x01E59FFC
IntVector2InequalityTest IntVector2InequalityInstance;

// match: 0x01335610
inline FloatingPointEnvironmentRoundingModeTest::FloatingPointEnvironmentRoundingModeTest() : PARENT("FloatingPointEnvironment: RoundingMode") {}
// data: 0x01E5A014
FloatingPointEnvironmentRoundingModeTest FloatingPointEnvironmentRoundingModeInstance;

// match: 0x01335760
inline Asura_MathsAbsTest::Asura_MathsAbsTest() : PARENT("Asura_Maths: Abs") {}
// data: 0x01E5A02C
Asura_MathsAbsTest Asura_MathsAbsInstance;

// match: 0x013358B0
inline Asura_MathsSignTest::Asura_MathsSignTest() : PARENT("Asura_Maths: Sign") {}
// data: 0x01E5A044
Asura_MathsSignTest Asura_MathsSignInstance;

// match: 0x01335A00
inline Asura_MathsMinAndMaxTest::Asura_MathsMinAndMaxTest() : PARENT("Asura_Maths: MinAndMax") {}
// data: 0x01E5A05C
Asura_MathsMinAndMaxTest Asura_MathsMinAndMaxInstance;

// match: 0x01335B50
inline Asura_MathsPowerTest::Asura_MathsPowerTest() : PARENT("Asura_Maths: Power") {}
// data: 0x01E5A074
Asura_MathsPowerTest Asura_MathsPowerInstance;

// match: 0x01335CA0
inline Asura_MathsClampToRangeTest::Asura_MathsClampToRangeTest() : PARENT("Asura_Maths: ClampToRange") {}
// data: 0x01E5A08C
Asura_MathsClampToRangeTest Asura_MathsClampToRangeInstance;

// match: 0x01335DF0
inline Asura_MathsSmoothStepTest::Asura_MathsSmoothStepTest() : PARENT("Asura_Maths: SmoothStep") {}
// data: 0x01E5A0A4
Asura_MathsSmoothStepTest Asura_MathsSmoothStepInstance;

// match: 0x01335F40
inline Asura_MathsSortTest::Asura_MathsSortTest() : PARENT("Asura_Maths: Sort") {}
// data: 0x01E5A0BC
Asura_MathsSortTest Asura_MathsSortInstance;

// match: 0x01336090
inline Asura_MathsFtoDTest::Asura_MathsFtoDTest() : PARENT("Asura_Maths: FtoD") {}
// data: 0x01E5A0D4
Asura_MathsFtoDTest Asura_MathsFtoDInstance;

// match: 0x013361E0
inline Asura_MathsFloorTest::Asura_MathsFloorTest() : PARENT("Asura_Maths: Floor") {}
// data: 0x01E5A0EC
Asura_MathsFloorTest Asura_MathsFloorInstance;

// match: 0x01336330
inline Asura_MathsCeilTest::Asura_MathsCeilTest() : PARENT("Asura_Maths: Ceil") {}
// data: 0x01E5A104
Asura_MathsCeilTest Asura_MathsCeilInstance;

// match: 0x01336480
inline Asura_MathsRoundTest::Asura_MathsRoundTest() : PARENT("Asura_Maths: Round") {}
// data: 0x01E5A11C
Asura_MathsRoundTest Asura_MathsRoundInstance;

// match: 0x013365D0
inline Asura_MathsFloatModTest::Asura_MathsFloatModTest() : PARENT("Asura_Maths: FloatMod") {}
// data: 0x01E5A134
Asura_MathsFloatModTest Asura_MathsFloatModInstance;

// match: 0x01336720
inline Asura_MathsLerpTest::Asura_MathsLerpTest() : PARENT("Asura_Maths: Lerp") {}
// data: 0x01E5A14C
Asura_MathsLerpTest Asura_MathsLerpInstance;

// match: 0x01336870
inline Asura_MathsNaNTest::Asura_MathsNaNTest() : PARENT("Asura_Maths: NaN") {}
// data: 0x01E5A164
Asura_MathsNaNTest Asura_MathsNaNInstance;

// match: 0x013369C0
inline Asura_MathsIsPowerOf2Test::Asura_MathsIsPowerOf2Test() : PARENT("Asura_Maths: IsPowerOf2") {}
// data: 0x01E5A17C
Asura_MathsIsPowerOf2Test Asura_MathsIsPowerOf2Instance;

// match: 0x01336B10
inline Asura_MathsIntegerPowerTest::Asura_MathsIntegerPowerTest() : PARENT("Asura_Maths: IntegerPower") {}
// data: 0x01E5A194
Asura_MathsIntegerPowerTest Asura_MathsIntegerPowerInstance;

// match: 0x01336C60
inline Asura_MathsFloorLog2Test::Asura_MathsFloorLog2Test() : PARENT("Asura_Maths: FloorLog2") {}
// data: 0x01E5A1AC
Asura_MathsFloorLog2Test Asura_MathsFloorLog2Instance;

// match: 0x01336DB0
inline Asura_MathsCeilLog2Test::Asura_MathsCeilLog2Test() : PARENT("Asura_Maths: CeilLog2") {}
// data: 0x01E5A1C4
Asura_MathsCeilLog2Test Asura_MathsCeilLog2Instance;

// match: 0x01336F00
inline Asura_MathsFloorPow2Test::Asura_MathsFloorPow2Test() : PARENT("Asura_Maths: FloorPow2") {}
// data: 0x01E5A1DC
Asura_MathsFloorPow2Test Asura_MathsFloorPow2Instance;

// match: 0x01337050
inline Asura_MathsCeilPow2Test::Asura_MathsCeilPow2Test() : PARENT("Asura_Maths: CeilPow2") {}
// data: 0x01E5A1F4
Asura_MathsCeilPow2Test Asura_MathsCeilPow2Instance;

// match: 0x013371A0
inline Asura_RandomFloatsTest::Asura_RandomFloatsTest() : PARENT("Asura_Random: Floats") {}
// data: 0x01E5A20C
Asura_RandomFloatsTest Asura_RandomFloatsInstance;

// match: 0x013372F0
inline AngleToRangeRadiansToZeroCentredRangeTest::AngleToRangeRadiansToZeroCentredRangeTest() : PARENT("AngleToRange: RadiansToZeroCentredRange") {}
// data: 0x01E5A224
AngleToRangeRadiansToZeroCentredRangeTest AngleToRangeRadiansToZeroCentredRangeInstance;

// match: 0x01337440
inline AngleToRangeRadiansToZeroMinimumRangeTest::AngleToRangeRadiansToZeroMinimumRangeTest() : PARENT("AngleToRange: RadiansToZeroMinimumRange") {}
// data: 0x01E5A23C
AngleToRangeRadiansToZeroMinimumRangeTest AngleToRangeRadiansToZeroMinimumRangeInstance;

// match: 0x01337590
inline Asura_Vector_2RandomVec2Test::Asura_Vector_2RandomVec2Test() : PARENT("Asura_Vector_2: RandomVec2") {}
// data: 0x01E5A254
Asura_Vector_2RandomVec2Test Asura_Vector_2RandomVec2Instance;

// match: 0x013376E0
inline Asura_Vector_2ConstructorsTest::Asura_Vector_2ConstructorsTest() : PARENT("Asura_Vector_2: Constructors") {}
// data: 0x01E5A284
Asura_Vector_2ConstructorsTest Asura_Vector_2ConstructorsInstance;

// match: 0x01337830
inline Asura_Vector_2BinaryOperatorsTest::Asura_Vector_2BinaryOperatorsTest() : PARENT("Asura_Vector_2: BinaryOperators") {}
// data: 0x01E5A29C
Asura_Vector_2BinaryOperatorsTest Asura_Vector_2BinaryOperatorsInstance;

// match: 0x01337980
inline Asura_Vector_2DotProductTest::Asura_Vector_2DotProductTest() : PARENT("Asura_Vector_2: DotProduct") {}
// data: 0x01E5A2B4
Asura_Vector_2DotProductTest Asura_Vector_2DotProductInstance;

// match: 0x01337AD0
inline Asura_Vector_2MagnitudeTest::Asura_Vector_2MagnitudeTest() : PARENT("Asura_Vector_2: Magnitude") {}
// data: 0x01E5A2CC
Asura_Vector_2MagnitudeTest Asura_Vector_2MagnitudeInstance;

// match: 0x01337C20
inline Asura_Vector_2ZeroTest::Asura_Vector_2ZeroTest() : PARENT("Asura_Vector_2: Zero") {}
// data: 0x01E5A2E4
Asura_Vector_2ZeroTest Asura_Vector_2ZeroInstance;

// match: 0x01337D70
inline Asura_Vector_3ConstructorsTest::Asura_Vector_3ConstructorsTest() : PARENT("Asura_Vector_3: Constructors") {}
// data: 0x01E5A380
Asura_Vector_3ConstructorsTest Asura_Vector_3ConstructorsInstance;

// match: 0x01337EC0
inline Asura_Vector_3AssignmentTest::Asura_Vector_3AssignmentTest() : PARENT("Asura_Vector_3: Assignment") {}
// data: 0x01E5A398
Asura_Vector_3AssignmentTest Asura_Vector_3AssignmentInstance;

// match: 0x01338010
inline Asura_Vector_3PlusEqualsTest::Asura_Vector_3PlusEqualsTest() : PARENT("Asura_Vector_3: PlusEquals") {}
// data: 0x01E5A3B0
Asura_Vector_3PlusEqualsTest Asura_Vector_3PlusEqualsInstance;

// match: 0x01338160
inline Asura_Vector_3MinusEqualsTest::Asura_Vector_3MinusEqualsTest() : PARENT("Asura_Vector_3: MinusEquals") {}
// data: 0x01E5A3C8
Asura_Vector_3MinusEqualsTest Asura_Vector_3MinusEqualsInstance;

// match: 0x013382B0
inline Asura_Vector_3TimesEqualsTest::Asura_Vector_3TimesEqualsTest() : PARENT("Asura_Vector_3: TimesEquals") {}
// data: 0x01E5A3E0
Asura_Vector_3TimesEqualsTest Asura_Vector_3TimesEqualsInstance;

// match: 0x01338400
inline Asura_Vector_3DivideEqualsTest::Asura_Vector_3DivideEqualsTest() : PARENT("Asura_Vector_3: DivideEquals") {}
// data: 0x01E5A3F8
Asura_Vector_3DivideEqualsTest Asura_Vector_3DivideEqualsInstance;

// match: 0x01338550
inline Asura_Vector_3UnaryMinusTest::Asura_Vector_3UnaryMinusTest() : PARENT("Asura_Vector_3: UnaryMinus") {}
// data: 0x01E5A410
Asura_Vector_3UnaryMinusTest Asura_Vector_3UnaryMinusInstance;

// match: 0x013386A0
inline Asura_Vector_3AdditionTest::Asura_Vector_3AdditionTest() : PARENT("Asura_Vector_3: Addition") {}
// data: 0x01E5A428
Asura_Vector_3AdditionTest Asura_Vector_3AdditionInstance;

// match: 0x013387F0
inline Asura_Vector_3SubtractionTest::Asura_Vector_3SubtractionTest() : PARENT("Asura_Vector_3: Subtraction") {}
// data: 0x01E5A440
Asura_Vector_3SubtractionTest Asura_Vector_3SubtractionInstance;

// match: 0x01338940
inline Asura_Vector_3ScalarMultiplicationTest::Asura_Vector_3ScalarMultiplicationTest() : PARENT("Asura_Vector_3: ScalarMultiplication") {}
// data: 0x01E5A458
Asura_Vector_3ScalarMultiplicationTest Asura_Vector_3ScalarMultiplicationInstance;

// match: 0x01338A90
inline Asura_Vector_3ScalarDivisionTest::Asura_Vector_3ScalarDivisionTest() : PARENT("Asura_Vector_3: ScalarDivision") {}
// data: 0x01E5A470
Asura_Vector_3ScalarDivisionTest Asura_Vector_3ScalarDivisionInstance;

// match: 0x01338BE0
inline Asura_Vector_3DotProductTest::Asura_Vector_3DotProductTest() : PARENT("Asura_Vector_3: DotProduct") {}
// data: 0x01E5A488
Asura_Vector_3DotProductTest Asura_Vector_3DotProductInstance;

// match: 0x01338D30
inline Asura_Vector_3CrossProductTest::Asura_Vector_3CrossProductTest() : PARENT("Asura_Vector_3: CrossProduct") {}
// data: 0x01E5A4A0
Asura_Vector_3CrossProductTest Asura_Vector_3CrossProductInstance;

// match: 0x01338E80
inline Asura_Vector_3EqualityTest::Asura_Vector_3EqualityTest() : PARENT("Asura_Vector_3: Equality") {}
// data: 0x01E5A4B8
Asura_Vector_3EqualityTest Asura_Vector_3EqualityInstance;

// match: 0x01338FD0
inline Asura_Vector_3ApproximateEqualityTest::Asura_Vector_3ApproximateEqualityTest() : PARENT("Asura_Vector_3: ApproximateEquality") {}
// data: 0x01E5A4D0
Asura_Vector_3ApproximateEqualityTest Asura_Vector_3ApproximateEqualityInstance;

// match: 0x01339120
inline Asura_Vector_3InequalityTest::Asura_Vector_3InequalityTest() : PARENT("Asura_Vector_3: Inequality") {}
// data: 0x01E5A4E8
Asura_Vector_3InequalityTest Asura_Vector_3InequalityInstance;

// match: 0x01339270
inline Asura_Vector_3VectorMultiplyTest::Asura_Vector_3VectorMultiplyTest() : PARENT("Asura_Vector_3: VectorMultiply") {}
// data: 0x01E5A500
Asura_Vector_3VectorMultiplyTest Asura_Vector_3VectorMultiplyInstance;

// match: 0x013393C0
inline Asura_Vector_3NormaliseTest::Asura_Vector_3NormaliseTest() : PARENT("Asura_Vector_3: Normalise") {}
// data: 0x01E5A518
Asura_Vector_3NormaliseTest Asura_Vector_3NormaliseInstance;

// match: 0x01339510
inline Asura_Vector_3MagnitudeTest::Asura_Vector_3MagnitudeTest() : PARENT("Asura_Vector_3: Magnitude") {}
// data: 0x01E5A530
Asura_Vector_3MagnitudeTest Asura_Vector_3MagnitudeInstance;

// match: 0x01339660
inline Asura_Vector_3MagnitudeSquaredTest::Asura_Vector_3MagnitudeSquaredTest() : PARENT("Asura_Vector_3: MagnitudeSquared") {}
// data: 0x01E5A548
Asura_Vector_3MagnitudeSquaredTest Asura_Vector_3MagnitudeSquaredInstance;

// match: 0x013397B0
inline Asura_Vector_3LerpTest::Asura_Vector_3LerpTest() : PARENT("Asura_Vector_3: Lerp") {}
// data: 0x01E5A560
Asura_Vector_3LerpTest Asura_Vector_3LerpInstance;

// match: 0x01339900
inline Asura_Vector_3ZeroTest::Asura_Vector_3ZeroTest() : PARENT("Asura_Vector_3: Zero") {}
// data: 0x01E5A578
Asura_Vector_3ZeroTest Asura_Vector_3ZeroInstance;

// match: 0x01339A50
inline Asura_Vector_3GetXYZTest::Asura_Vector_3GetXYZTest() : PARENT("Asura_Vector_3: GetXYZ") {}
// data: 0x01E5A590
Asura_Vector_3GetXYZTest Asura_Vector_3GetXYZInstance;

// match: 0x01339BA0
inline Asura_Vector_3SetXYZTest::Asura_Vector_3SetXYZTest() : PARENT("Asura_Vector_3: SetXYZ") {}
// data: 0x01E5A5A8
Asura_Vector_3SetXYZTest Asura_Vector_3SetXYZInstance;

// match: 0x01339CF0
inline Asura_Vector_3GetElementTest::Asura_Vector_3GetElementTest() : PARENT("Asura_Vector_3: GetElement") {}
// data: 0x01E5A5C0
Asura_Vector_3GetElementTest Asura_Vector_3GetElementInstance;

// match: 0x01339E40
inline Asura_Vector_3SetElementTest::Asura_Vector_3SetElementTest() : PARENT("Asura_Vector_3: SetElement") {}
// data: 0x01E5A5D8
Asura_Vector_3SetElementTest Asura_Vector_3SetElementInstance;

// match: 0x01339F90
inline Asura_Vector_3RandomVec3Test::Asura_Vector_3RandomVec3Test() : PARENT("Asura_Vector_3: RandomVec3") {}
// data: 0x01E5A5F0
Asura_Vector_3RandomVec3Test Asura_Vector_3RandomVec3Instance;

// match: 0x0133A0E0
inline Asura_Matrix_3x3ConstructorsTest::Asura_Matrix_3x3ConstructorsTest() : PARENT("Asura_Matrix_3x3: Constructors") {}
// data: 0x01E5A608
Asura_Matrix_3x3ConstructorsTest Asura_Matrix_3x3ConstructorsInstance;

// match: 0x0133A230
inline Asura_Matrix_3x3AssignmentTest::Asura_Matrix_3x3AssignmentTest() : PARENT("Asura_Matrix_3x3: Assignment") {}
// data: 0x01E5A620
Asura_Matrix_3x3AssignmentTest Asura_Matrix_3x3AssignmentInstance;

// match: 0x0133A380
inline Asura_Matrix_3x3ArrayOperatorsTest::Asura_Matrix_3x3ArrayOperatorsTest() : PARENT("Asura_Matrix_3x3: ArrayOperators") {}
// data: 0x01E5A638
Asura_Matrix_3x3ArrayOperatorsTest Asura_Matrix_3x3ArrayOperatorsInstance;

// match: 0x0133A4D0
inline Asura_Matrix_3x3TransposeTest::Asura_Matrix_3x3TransposeTest() : PARENT("Asura_Matrix_3x3: Transpose") {}
// data: 0x01E5A650
Asura_Matrix_3x3TransposeTest Asura_Matrix_3x3TransposeInstance;

// match: 0x0133A620
inline Asura_Matrix_3x3ApplyMatrixToVectorTest::Asura_Matrix_3x3ApplyMatrixToVectorTest() : PARENT("Asura_Matrix_3x3: ApplyMatrixToVector") {}
// data: 0x01E5A668
Asura_Matrix_3x3ApplyMatrixToVectorTest Asura_Matrix_3x3ApplyMatrixToVectorInstance;

// match: 0x0133A770
inline Asura_Matrix_3x3ApplyTransposeToVectorTest::Asura_Matrix_3x3ApplyTransposeToVectorTest() : PARENT("Asura_Matrix_3x3: ApplyTransposeToVector") {}
// data: 0x01E5A680
Asura_Matrix_3x3ApplyTransposeToVectorTest Asura_Matrix_3x3ApplyTransposeToVectorInstance;

// match: 0x0133A8C0
inline Asura_Matrix_3x3IdentityTest::Asura_Matrix_3x3IdentityTest() : PARENT("Asura_Matrix_3x3: Identity") {}
// data: 0x01E5A698
Asura_Matrix_3x3IdentityTest Asura_Matrix_3x3IdentityInstance;

// match: 0x0133AA10
inline Asura_Matrix_3x3OriFromDirectionTest::Asura_Matrix_3x3OriFromDirectionTest() : PARENT("Asura_Matrix_3x3: OriFromDirection") {}
// data: 0x01E5A6B0
Asura_Matrix_3x3OriFromDirectionTest Asura_Matrix_3x3OriFromDirectionInstance;

// match: 0x0133AB60
inline Asura_Matrix_3x3OriFromNormalTest::Asura_Matrix_3x3OriFromNormalTest() : PARENT("Asura_Matrix_3x3: OriFromNormal") {}
// data: 0x01E5A6C8
Asura_Matrix_3x3OriFromNormalTest Asura_Matrix_3x3OriFromNormalInstance;

// match: 0x0133ACB0
inline Asura_Matrix_3x3MatrixMultiplyTest::Asura_Matrix_3x3MatrixMultiplyTest() : PARENT("Asura_Matrix_3x3: MatrixMultiply") {}
// data: 0x01E5A6E0
Asura_Matrix_3x3MatrixMultiplyTest Asura_Matrix_3x3MatrixMultiplyInstance;

// match: 0x0133AE00
inline Asura_Matrix_3x3ScalingTest::Asura_Matrix_3x3ScalingTest() : PARENT("Asura_Matrix_3x3: Scaling") {}
// data: 0x01E5A6F8
Asura_Matrix_3x3ScalingTest Asura_Matrix_3x3ScalingInstance;

// match: 0x0133AF50
inline Asura_Matrix_3x3ZeroTest::Asura_Matrix_3x3ZeroTest() : PARENT("Asura_Matrix_3x3: Zero") {}
// data: 0x01E5A710
Asura_Matrix_3x3ZeroTest Asura_Matrix_3x3ZeroInstance;

// match: 0x0133B0A0
inline Asura_Matrix_3x3EqualityTest::Asura_Matrix_3x3EqualityTest() : PARENT("Asura_Matrix_3x3: Equality") {}
// data: 0x01E5A728
Asura_Matrix_3x3EqualityTest Asura_Matrix_3x3EqualityInstance;

// match: 0x0133B1F0
inline Asura_Matrix_3x3InqualityTest::Asura_Matrix_3x3InqualityTest() : PARENT("Asura_Matrix_3x3: Inquality") {}
// data: 0x01E5A740
Asura_Matrix_3x3InqualityTest Asura_Matrix_3x3InqualityInstance;

// match: 0x0133B340
inline Asura_Matrix_3x3ApproxEqualsTest::Asura_Matrix_3x3ApproxEqualsTest() : PARENT("Asura_Matrix_3x3: ApproxEquals") {}
// data: 0x01E5A758
Asura_Matrix_3x3ApproxEqualsTest Asura_Matrix_3x3ApproxEqualsInstance;

// match: 0x0133B490
inline Asura_Euler_3ToAndFromMatrixTest::Asura_Euler_3ToAndFromMatrixTest() : PARENT("Asura_Euler_3: ToAndFromMatrix") {}
// data: 0x01E5A774
Asura_Euler_3ToAndFromMatrixTest Asura_Euler_3ToAndFromMatrixInstance;

// match: 0x0133B5E0
inline Asura_Euler_3OrthogonalTest::Asura_Euler_3OrthogonalTest() : PARENT("Asura_Euler_3: Orthogonal") {}
// data: 0x01E5A78C
Asura_Euler_3OrthogonalTest Asura_Euler_3OrthogonalInstance;

// match: 0x0133B730
inline Asura_Euler_3RotateTest::Asura_Euler_3RotateTest() : PARENT("Asura_Euler_3: Rotate") {}
// data: 0x01E5A7A4
Asura_Euler_3RotateTest Asura_Euler_3RotateInstance;

// match: 0x0133B880
inline Asura_Euler_3MultiRotateTest::Asura_Euler_3MultiRotateTest() : PARENT("Asura_Euler_3: MultiRotate") {}
// data: 0x01E5A7BC
Asura_Euler_3MultiRotateTest Asura_Euler_3MultiRotateInstance;

// match: 0x0133B9D0
inline Asura_Euler_3BinaryOperatorsTest::Asura_Euler_3BinaryOperatorsTest() : PARENT("Asura_Euler_3: BinaryOperators") {}
// data: 0x01E5A7D4
Asura_Euler_3BinaryOperatorsTest Asura_Euler_3BinaryOperatorsInstance;

// match: 0x0133BB20
inline Asura_Euler_3ArrayOperatorsTest::Asura_Euler_3ArrayOperatorsTest() : PARENT("Asura_Euler_3: ArrayOperators") {}
// data: 0x01E5A7EC
Asura_Euler_3ArrayOperatorsTest Asura_Euler_3ArrayOperatorsInstance;

// match: 0x0133BC70
inline Asura_QuatConstructorsTest::Asura_QuatConstructorsTest() : PARENT("Asura_Quat: Constructors") {}
// data: 0x01E5A804
Asura_QuatConstructorsTest Asura_QuatConstructorsInstance;

// match: 0x0133BDC0
inline Asura_QuatIdentityTest::Asura_QuatIdentityTest() : PARENT("Asura_Quat: Identity") {}
// data: 0x01E5A81C
Asura_QuatIdentityTest Asura_QuatIdentityInstance;

// match: 0x0133BF10
inline Asura_QuatInvertTest::Asura_QuatInvertTest() : PARENT("Asura_Quat: Invert") {}
// data: 0x01E5A834
Asura_QuatInvertTest Asura_QuatInvertInstance;

// match: 0x0133C060
inline Asura_QuatScalingTest::Asura_QuatScalingTest() : PARENT("Asura_Quat: Scaling") {}
// data: 0x01E5A84C
Asura_QuatScalingTest Asura_QuatScalingInstance;

// match: 0x0133C1B0
inline Asura_QuatRotateVectorTest::Asura_QuatRotateVectorTest() : PARENT("Asura_Quat: RotateVector") {}
// data: 0x01E5A864
Asura_QuatRotateVectorTest Asura_QuatRotateVectorInstance;

// match: 0x0133C300
inline Asura_QuatMultiplyTest::Asura_QuatMultiplyTest() : PARENT("Asura_Quat: Multiply") {}
// data: 0x01E5A880
Asura_QuatMultiplyTest Asura_QuatMultiplyInstance;

// match: 0x0133C450
inline Asura_QuatNegateTest::Asura_QuatNegateTest() : PARENT("Asura_Quat: Negate") {}
// data: 0x01E5A89C
Asura_QuatNegateTest Asura_QuatNegateInstance;

// match: 0x0133C5A0
inline Asura_QuatAddTest::Asura_QuatAddTest() : PARENT("Asura_Quat: Add") {}
// data: 0x01E5A8B4
Asura_QuatAddTest Asura_QuatAddInstance;

// match: 0x0133C6F0
inline Asura_QuatApproxEqualsTest::Asura_QuatApproxEqualsTest() : PARENT("Asura_Quat: ApproxEquals") {}
// data: 0x01E5A8CC
Asura_QuatApproxEqualsTest Asura_QuatApproxEqualsInstance;

// match: 0x0133C840
inline Asura_QuatEqualityTest::Asura_QuatEqualityTest() : PARENT("Asura_Quat: Equality") {}
// data: 0x01E5A8E4
Asura_QuatEqualityTest Asura_QuatEqualityInstance;

// match: 0x0133C990
inline Asura_QuatInequalityTest::Asura_QuatInequalityTest() : PARENT("Asura_Quat: Inequality") {}
// data: 0x01E5A8FC
Asura_QuatInequalityTest Asura_QuatInequalityInstance;

// match: 0x0133CAE0
inline Asura_QuatMagnitudeTest::Asura_QuatMagnitudeTest() : PARENT("Asura_Quat: Magnitude") {}
// data: 0x01E5A914
Asura_QuatMagnitudeTest Asura_QuatMagnitudeInstance;

// match: 0x0133CC30
inline Asura_QuatToAndFromMatrixTest::Asura_QuatToAndFromMatrixTest() : PARENT("Asura_Quat: ToAndFromMatrix") {}
// data: 0x01E5A92C
Asura_QuatToAndFromMatrixTest Asura_QuatToAndFromMatrixInstance;

// match: 0x0133CD80
inline Asura_QuatToAndFromEulerTest::Asura_QuatToAndFromEulerTest() : PARENT("Asura_Quat: ToAndFromEuler") {}
// data: 0x01E5A944
Asura_QuatToAndFromEulerTest Asura_QuatToAndFromEulerInstance;

// match: 0x0133CED0
inline Asura_QuatFromRotationTest::Asura_QuatFromRotationTest() : PARENT("Asura_Quat: FromRotation") {}
// data: 0x01E5A95C
Asura_QuatFromRotationTest Asura_QuatFromRotationInstance;

// match: 0x0133D020
inline Asura_QuatToRotationTest::Asura_QuatToRotationTest() : PARENT("Asura_Quat: ToRotation") {}
// data: 0x01E5A974
Asura_QuatToRotationTest Asura_QuatToRotationInstance;

// match: 0x0133D170
inline Asura_QuatRotationFromAToBTest::Asura_QuatRotationFromAToBTest() : PARENT("Asura_Quat: RotationFromAToB") {}
// data: 0x01E5A98C
Asura_QuatRotationFromAToBTest Asura_QuatRotationFromAToBInstance;

// match: 0x0133D2C0
inline Asura_QuatNormaliseTest::Asura_QuatNormaliseTest() : PARENT("Asura_Quat: Normalise") {}
// data: 0x01E5A9A4
Asura_QuatNormaliseTest Asura_QuatNormaliseInstance;

// match: 0x0133D410
inline Asura_QuatDotTest::Asura_QuatDotTest() : PARENT("Asura_Quat: Dot") {}
// data: 0x01E5A9BC
Asura_QuatDotTest Asura_QuatDotInstance;

// match: 0x0133D560
inline Asura_QuatSlerpTest::Asura_QuatSlerpTest() : PARENT("Asura_Quat: Slerp") {}
// data: 0x01E5A9D4
Asura_QuatSlerpTest Asura_QuatSlerpInstance;

// match: 0x0133D6B0
inline Asura_QuatNLerpTest::Asura_QuatNLerpTest() : PARENT("Asura_Quat: NLerp") {}
// data: 0x01E5A9EC
Asura_QuatNLerpTest Asura_QuatNLerpInstance;

// match: 0x0133D800
inline Asura_QuatPakTest::Asura_QuatPakTest() : PARENT("Asura_Quat: Pak") {}
// data: 0x01E5AA04
Asura_QuatPakTest Asura_QuatPakInstance;

// match: 0x0133D950
inline Asura_QuatFastPakTest::Asura_QuatFastPakTest() : PARENT("Asura_Quat: FastPak") {}
// data: 0x01E5AA1C
Asura_QuatFastPakTest Asura_QuatFastPakInstance;

// match: 0x0133DAA0
inline Asura_ComplexConstructorsTest::Asura_ComplexConstructorsTest() : PARENT("Asura_Complex: Constructors") {}
// data: 0x01E5AA38
Asura_ComplexConstructorsTest Asura_ComplexConstructorsInstance;

// match: 0x0133DBF0
inline Asura_ComplexAddTest::Asura_ComplexAddTest() : PARENT("Asura_Complex: Add") {}
// data: 0x01E5AA50
Asura_ComplexAddTest Asura_ComplexAddInstance;

// match: 0x0133DD40
inline Asura_ComplexAddEqualsTest::Asura_ComplexAddEqualsTest() : PARENT("Asura_Complex: AddEquals") {}
// data: 0x01E5AA68
Asura_ComplexAddEqualsTest Asura_ComplexAddEqualsInstance;

// match: 0x0133DE90
inline Asura_ComplexSubtractTest::Asura_ComplexSubtractTest() : PARENT("Asura_Complex: Subtract") {}
// data: 0x01E5AA80
Asura_ComplexSubtractTest Asura_ComplexSubtractInstance;

// match: 0x0133DFE0
inline Asura_ComplexSubtractEqualsTest::Asura_ComplexSubtractEqualsTest() : PARENT("Asura_Complex: SubtractEquals") {}
// data: 0x01E5AA98
Asura_ComplexSubtractEqualsTest Asura_ComplexSubtractEqualsInstance;

// match: 0x0133E130
inline Asura_ComplexMultiplyTest::Asura_ComplexMultiplyTest() : PARENT("Asura_Complex: Multiply") {}
// data: 0x01E5AAB0
Asura_ComplexMultiplyTest Asura_ComplexMultiplyInstance;

// match: 0x0133E280
inline Asura_ComplexMultiplyEqualsTest::Asura_ComplexMultiplyEqualsTest() : PARENT("Asura_Complex: MultiplyEquals") {}
// data: 0x01E5AAC8
Asura_ComplexMultiplyEqualsTest Asura_ComplexMultiplyEqualsInstance;

// match: 0x0133E3D0
inline Asura_ComplexConjugateTest::Asura_ComplexConjugateTest() : PARENT("Asura_Complex: Conjugate") {}
// data: 0x01E5AAE0
Asura_ComplexConjugateTest Asura_ComplexConjugateInstance;

// match: 0x0133E520
inline Bounding_BoxAssignmentTest::Bounding_BoxAssignmentTest() : PARENT("Bounding_Box: Assignment") {}
// data: 0x01E5AAF8
Bounding_BoxAssignmentTest Bounding_BoxAssignmentInstance;

// match: 0x0133E670
inline Bounding_BoxOperatorsTest::Bounding_BoxOperatorsTest() : PARENT("Bounding_Box: Operators") {}
// data: 0x01E5AB10
Bounding_BoxOperatorsTest Bounding_BoxOperatorsInstance;

// match: 0x0133E7C0
inline Bounding_BoxZeroTest::Bounding_BoxZeroTest() : PARENT("Bounding_Box: Zero") {}
// data: 0x01E5AB28
Bounding_BoxZeroTest Bounding_BoxZeroInstance;

// match: 0x0133E910
inline Bounding_BoxGrowTest::Bounding_BoxGrowTest() : PARENT("Bounding_Box: Grow") {}
// data: 0x01E5AB40
Bounding_BoxGrowTest Bounding_BoxGrowInstance;

// match: 0x0133EA60
inline Bounding_BoxDisplaceTest::Bounding_BoxDisplaceTest() : PARENT("Bounding_Box: Displace") {}
// data: 0x01E5AB58
Bounding_BoxDisplaceTest Bounding_BoxDisplaceInstance;

// match: 0x0133EBB0
inline Bounding_BoxVolumeTest::Bounding_BoxVolumeTest() : PARENT("Bounding_Box: Volume") {}
// data: 0x01E5AB70
Bounding_BoxVolumeTest Bounding_BoxVolumeInstance;

// match: 0x0133ED00
inline Bounding_BoxSurfaceTest::Bounding_BoxSurfaceTest() : PARENT("Bounding_Box: Surface") {}
// data: 0x01E5AB88
Bounding_BoxSurfaceTest Bounding_BoxSurfaceInstance;

// match: 0x0133EE50
inline Bounding_BoxCentreTest::Bounding_BoxCentreTest() : PARENT("Bounding_Box: Centre") {}
// data: 0x01E5ABA0
Bounding_BoxCentreTest Bounding_BoxCentreInstance;

// match: 0x0133EFA0
inline Bounding_BoxExtentTest::Bounding_BoxExtentTest() : PARENT("Bounding_Box: Extent") {}
// data: 0x01E5ABB8
Bounding_BoxExtentTest Bounding_BoxExtentInstance;

// match: 0x0133F0F0
inline Bounding_BoxRadiusTest::Bounding_BoxRadiusTest() : PARENT("Bounding_Box: Radius") {}
// data: 0x01E5ABD0
Bounding_BoxRadiusTest Bounding_BoxRadiusInstance;

// match: 0x0133F240
inline Bounding_BoxIntersectSphereTest::Bounding_BoxIntersectSphereTest() : PARENT("Bounding_Box: IntersectSphere") {}
// data: 0x01E5ABE8
Bounding_BoxIntersectSphereTest Bounding_BoxIntersectSphereInstance;

// match: 0x0133F390
inline Bounding_BoxIntersectBoxTest::Bounding_BoxIntersectBoxTest() : PARENT("Bounding_Box: IntersectBox") {}
// data: 0x01E5AC00
Bounding_BoxIntersectBoxTest Bounding_BoxIntersectBoxInstance;

// match: 0x0133F4E0
inline Bounding_BoxIntersectDisplacedBoxTest::Bounding_BoxIntersectDisplacedBoxTest() : PARENT("Bounding_Box: IntersectDisplacedBox") {}
// data: 0x01E5AC18
Bounding_BoxIntersectDisplacedBoxTest Bounding_BoxIntersectDisplacedBoxInstance;

// match: 0x0133F630
inline Bounding_BoxIntersectionTest::Bounding_BoxIntersectionTest() : PARENT("Bounding_Box: Intersection") {}
// data: 0x01E5AC30
Bounding_BoxIntersectionTest Bounding_BoxIntersectionInstance;

// match: 0x0133F780
inline Bounding_BoxContainsTest::Bounding_BoxContainsTest() : PARENT("Bounding_Box: Contains") {}
// data: 0x01E5AC48
Bounding_BoxContainsTest Bounding_BoxContainsInstance;

// match: 0x0133F8D0
inline Bounding_BoxMinDistanceTest::Bounding_BoxMinDistanceTest() : PARENT("Bounding_Box: MinDistance") {}
// data: 0x01E5AC60
Bounding_BoxMinDistanceTest Bounding_BoxMinDistanceInstance;

// match: 0x0133FA20
inline Bounding_BoxFromOBBTest::Bounding_BoxFromOBBTest() : PARENT("Bounding_Box: FromOBB") {}
// data: 0x01E5AC78
Bounding_BoxFromOBBTest Bounding_BoxFromOBBInstance;

// match: 0x0133FB70
inline Bounding_RectangleShrinkTest::Bounding_RectangleShrinkTest() : PARENT("Bounding_Rectangle: Shrink") {}
// data: 0x01E5AC90
Bounding_RectangleShrinkTest Bounding_RectangleShrinkInstance;

// match: 0x0133FCC0
inline Bounding_RectangleGrowTest::Bounding_RectangleGrowTest() : PARENT("Bounding_Rectangle: Grow") {}
// data: 0x01E5ACA8
Bounding_RectangleGrowTest Bounding_RectangleGrowInstance;

// match: 0x0133FE10
inline Bounding_RectangleOperatorsTest::Bounding_RectangleOperatorsTest() : PARENT("Bounding_Rectangle: Operators") {}
// data: 0x01E5ACC0
Bounding_RectangleOperatorsTest Bounding_RectangleOperatorsInstance;

// match: 0x0133FF60
inline Hermite_SplineGetTest::Hermite_SplineGetTest() : PARENT("Hermite_Spline: Get") {}
// data: 0x01E5ACD8
Hermite_SplineGetTest Hermite_SplineGetInstance;

// match: 0x013400B0
inline SphericalHarmonics_3ZeroTest::SphericalHarmonics_3ZeroTest() : PARENT("SphericalHarmonics_3: Zero") {}
// data: 0x01E5ACF0
SphericalHarmonics_3ZeroTest SphericalHarmonics_3ZeroInstance;

// match: 0x01340200
inline SphericalHarmonics_3EqualityTest::SphericalHarmonics_3EqualityTest() : PARENT("SphericalHarmonics_3: Equality") {}
// data: 0x01E5AD08
SphericalHarmonics_3EqualityTest SphericalHarmonics_3EqualityInstance;

// match: 0x01340350
inline SphericalHarmonics_3AddSampleForDirectionTest::SphericalHarmonics_3AddSampleForDirectionTest() : PARENT("SphericalHarmonics_3: AddSampleForDirection") {}
// data: 0x01E5AD20
SphericalHarmonics_3AddSampleForDirectionTest SphericalHarmonics_3AddSampleForDirectionInstance;

// match: 0x013404A0
inline SphericalHarmonics_3ZerothOrderTest::SphericalHarmonics_3ZerothOrderTest() : PARENT("SphericalHarmonics_3: ZerothOrder") {}
// data: 0x01E5AD38
SphericalHarmonics_3ZerothOrderTest SphericalHarmonics_3ZerothOrderInstance;

// match: 0x013405F0
inline SphericalHarmonics_3EvaluateInDirectionTest::SphericalHarmonics_3EvaluateInDirectionTest() : PARENT("SphericalHarmonics_3: EvaluateInDirection") {}
// data: 0x01E5AD50
SphericalHarmonics_3EvaluateInDirectionTest SphericalHarmonics_3EvaluateInDirectionInstance;

// match: 0x01340740
inline SphericalHarmonics_3IntegrateTest::SphericalHarmonics_3IntegrateTest() : PARENT("SphericalHarmonics_3: Integrate") {}
// data: 0x01E5AD68
SphericalHarmonics_3IntegrateTest SphericalHarmonics_3IntegrateInstance;

// match: 0x01340890
inline SphericalHarmonics_3ScaleTest::SphericalHarmonics_3ScaleTest() : PARENT("SphericalHarmonics_3: Scale") {}
// data: 0x01E5AD80
SphericalHarmonics_3ScaleTest SphericalHarmonics_3ScaleInstance;

// match: 0x013409E0
inline SphericalHarmonics_3PlusEqualsTest::SphericalHarmonics_3PlusEqualsTest() : PARENT("SphericalHarmonics_3: PlusEquals") {}
// data: 0x01E5AD98
SphericalHarmonics_3PlusEqualsTest SphericalHarmonics_3PlusEqualsInstance;

// match: 0x01340B30
inline SphericalHarmonics_3TimesEqualsTest::SphericalHarmonics_3TimesEqualsTest() : PARENT("SphericalHarmonics_3: TimesEquals") {}
// data: 0x01E5ADB0
SphericalHarmonics_3TimesEqualsTest SphericalHarmonics_3TimesEqualsInstance;

// match: 0x01340C80
inline SphericalHarmonics_2SetTest::SphericalHarmonics_2SetTest() : PARENT("SphericalHarmonics_2: Set") {}
// data: 0x01E5ADC8
SphericalHarmonics_2SetTest SphericalHarmonics_2SetInstance;

// match: 0x01340DD0
inline SphericalHarmonics_2ScaledAddTest::SphericalHarmonics_2ScaledAddTest() : PARENT("SphericalHarmonics_2: ScaledAdd") {}
// data: 0x01E5ADE0
SphericalHarmonics_2ScaledAddTest SphericalHarmonics_2ScaledAddInstance;

// match: 0x01340F20
inline SphericalHarmonics_2ScaleTest::SphericalHarmonics_2ScaleTest() : PARENT("SphericalHarmonics_2: Scale") {}
// data: 0x01E5ADF8
SphericalHarmonics_2ScaleTest SphericalHarmonics_2ScaleInstance;

// match: 0x01341070
inline SphericalHarmonics_2ZeroTest::SphericalHarmonics_2ZeroTest() : PARENT("SphericalHarmonics_2: Zero") {}
// data: 0x01E5AE10
SphericalHarmonics_2ZeroTest SphericalHarmonics_2ZeroInstance;

// match: 0x013411C0
inline SphericalHarmonics_2PlusEqualsTest::SphericalHarmonics_2PlusEqualsTest() : PARENT("SphericalHarmonics_2: PlusEquals") {}
// data: 0x01E5AE28
SphericalHarmonics_2PlusEqualsTest SphericalHarmonics_2PlusEqualsInstance;

// match: 0x01341310
inline SphericalHarmonics_2AddSampleForDirectionTest::SphericalHarmonics_2AddSampleForDirectionTest() : PARENT("SphericalHarmonics_2: AddSampleForDirection") {}
// data: 0x01E5AE40
SphericalHarmonics_2AddSampleForDirectionTest SphericalHarmonics_2AddSampleForDirectionInstance;

// match: 0x01341460
inline SphericalHarmonics_2RotateToModelSpaceTest::SphericalHarmonics_2RotateToModelSpaceTest() : PARENT("SphericalHarmonics_2: RotateToModelSpace") {}
// data: 0x01E5AE58
SphericalHarmonics_2RotateToModelSpaceTest SphericalHarmonics_2RotateToModelSpaceInstance;

// match: 0x013415B0
inline SphericalHarmonics_2GetBrighestDirectionTest::SphericalHarmonics_2GetBrighestDirectionTest() : PARENT("SphericalHarmonics_2: GetBrighestDirection") {}
// data: 0x01E5AE70
SphericalHarmonics_2GetBrighestDirectionTest SphericalHarmonics_2GetBrighestDirectionInstance;

// match: 0x01341700
inline SphericalHarmonics_2ColouriseTest::SphericalHarmonics_2ColouriseTest() : PARENT("SphericalHarmonics_2: Colourise") {}
// data: 0x01E5AE88
SphericalHarmonics_2ColouriseTest SphericalHarmonics_2ColouriseInstance;

// match: 0x01341850
inline OBBConstructorsTest::OBBConstructorsTest() : PARENT("OBB: Constructors") {}
// data: 0x01E5AEA0
OBBConstructorsTest OBBConstructorsInstance;

// match: 0x013419A0
inline OBBBasicAccessorsTest::OBBBasicAccessorsTest() : PARENT("OBB: BasicAccessors") {}
// data: 0x01E5AEB8
OBBBasicAccessorsTest OBBBasicAccessorsInstance;

// match: 0x01341AF0
inline OBBGetCentreAndHalfExtentAlongAxisTest::OBBGetCentreAndHalfExtentAlongAxisTest() : PARENT("OBB: GetCentreAndHalfExtentAlongAxis") {}
// data: 0x01E5AED0
OBBGetCentreAndHalfExtentAlongAxisTest OBBGetCentreAndHalfExtentAlongAxisInstance;

// match: 0x01341C40
inline OBBGetExtentsAlongAxisTest::OBBGetExtentsAlongAxisTest() : PARENT("OBB: GetExtentsAlongAxis") {}
// data: 0x01E5AEE8
OBBGetExtentsAlongAxisTest OBBGetExtentsAlongAxisInstance;

// match: 0x01341D90
inline OBBGetPrimaryAxisTest::OBBGetPrimaryAxisTest() : PARENT("OBB: GetPrimaryAxis") {}
// data: 0x01E5AF00
OBBGetPrimaryAxisTest OBBGetPrimaryAxisInstance;

// match: 0x01341EE0
inline OBBIntersectsTest::OBBIntersectsTest() : PARENT("OBB: Intersects") {}
// data: 0x01E5AF18
OBBIntersectsTest OBBIntersectsInstance;

// match: 0x01342030
inline Asura_MathsHalfToFloatTest::Asura_MathsHalfToFloatTest() : PARENT("Asura_Maths: HalfToFloat") {}
// data: 0x01E5AF30
Asura_MathsHalfToFloatTest Asura_MathsHalfToFloatInstance;

// match: 0x01342180
inline Asura_MathsWrappedEulerLerpTest::Asura_MathsWrappedEulerLerpTest() : PARENT("Asura_Maths: WrappedEulerLerp") {}
// data: 0x01E5AF48
Asura_MathsWrappedEulerLerpTest Asura_MathsWrappedEulerLerpInstance;

// match: 0x013422D0
inline Asura_MathsCurvesTest::Asura_MathsCurvesTest() : PARENT("Asura_Maths: Curves") {}
// data: 0x01E5AF64
Asura_MathsCurvesTest Asura_MathsCurvesInstance;
