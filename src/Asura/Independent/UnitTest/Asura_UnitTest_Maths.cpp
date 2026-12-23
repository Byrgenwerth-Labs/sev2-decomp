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
ASURA_UNITTEST_TEST(Segment, NearestPointOnLineSegment) // vtable: 0x019ADE9C // data: 0x01E59EC4 // match: 0x013343B0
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
ASURA_UNITTEST_TEST(Segment, GetMinDistSqdBetweenLineSegmentAndRay) // vtable: 0x019ADED4 // data: 0x01E59EDC // match: 0x01334500
{
    Asura_Vector_3 xRayOrigin(0.0f, 0.0f, 0.0f);
    Asura_Vector_3 xRayDirection(0.0f, 0.0f, 1.0f);
    Asura_Vector_3 xLineSegmentOrigin(0.0f, 1.0f, 0.0f);
    Asura_Vector_3 xLineSegmentVector(0.0f, 0.0f, 1.0f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, Asura_Maths::GetMinDistSqdBetweenLineSegmentAndRay(xRayOrigin, xRayDirection, xLineSegmentOrigin, xLineSegmentVector), 0.000001f);
}
// match: 0x012EFCD0
ASURA_UNITTEST_TEST(Segment, RayIntersects) // vtable: 0x019ADF18 // data: 0x01E59EF4 // match: 0x01334650
{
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
ASURA_UNITTEST_TEST(IntVector2, ArrayAccessors) // vtable: 0x019ADF40 // data: 0x01E59F0C // match: 0x013347A0
{
    Asura_IntVector_2 xVec(0, 1);
    ASURA_UNITTEST_CHECK_EQUAL(1, xVec[1]);
    ASURA_UNITTEST_CHECK_EQUAL(0, xVec[0]);
}
// match: 0x012F2210
ASURA_UNITTEST_TEST(IntVector2, Scaling) // vtable: 0x019ADF6C // data: 0x01E59F24 // match: 0x013348F0
{
    ASURA_UNITTEST_CHECK_EQUAL(Asura_IntVector_2(1, 2), Asura_IntVector_2(1, 2) * 1); // RULE-EXCEPTION: R17, target calls Asura_IntVector_2::operator* with scale 1 to test identity scaling
    ASURA_UNITTEST_CHECK_EQUAL(Asura_IntVector_2(-2, -4), Asura_IntVector_2(1, 2) * -2);
    ASURA_UNITTEST_CHECK_EQUAL(Asura_IntVector_2(6, -33), Asura_IntVector_2(2, -11) * 3);
}
// match: 0x012F2700
ASURA_UNITTEST_TEST(IntVector2, Addition) // vtable: 0x019ADF90 // data: 0x01E59F3C // match: 0x01334A40
{
    ASURA_UNITTEST_CHECK_EQUAL(Asura_IntVector_2(2, 4), Asura_IntVector_2(1, 2) + Asura_IntVector_2(1, 2));
    ASURA_UNITTEST_CHECK_EQUAL(Asura_IntVector_2(5, 16), Asura_IntVector_2(3, 5) + Asura_IntVector_2(2, 11));
    ASURA_UNITTEST_CHECK_EQUAL(Asura_Maths::ZeroIntVector2, Asura_IntVector_2(-2, -4) + Asura_IntVector_2(2, 4));
}
// match: 0x012F2C30
ASURA_UNITTEST_TEST(IntVector2, PlusEquals) // vtable: 0x019ADFB8 // data: 0x01E59F54 // match: 0x01334B90
{
    Asura_IntVector_2 xTemp(2, 4);
    xTemp += Asura_IntVector_2(1, 2);
    ASURA_UNITTEST_CHECK_EQUAL(xTemp, Asura_IntVector_2(3, 6));
}
// match: 0x012F2E30
ASURA_UNITTEST_TEST(IntVector2, Subtraction) // vtable: 0x019ADFE0 // data: 0x01E59F6C // match: 0x01334CE0
{
    ASURA_UNITTEST_CHECK_EQUAL(Asura_IntVector_2(1, 2), Asura_IntVector_2(2, 4) - Asura_IntVector_2(1, 2));
    ASURA_UNITTEST_CHECK_EQUAL(Asura_IntVector_2(1, -6), Asura_IntVector_2(3, 5) - Asura_IntVector_2(2, 11));
    ASURA_UNITTEST_CHECK_EQUAL(Asura_Maths::ZeroIntVector2, Asura_IntVector_2(2, 4) - Asura_IntVector_2(2, 4));
}
// match: 0x012F3300
ASURA_UNITTEST_TEST(IntVector2, MinusEquals) // vtable: 0x019AE008 // data: 0x01E59F84 // match: 0x01334E30
{
    Asura_IntVector_2 xTemp(-2, 4);
    xTemp -= Asura_IntVector_2(1, 2);
    ASURA_UNITTEST_CHECK_EQUAL(xTemp, Asura_IntVector_2(-3, 2));
}
// match: 0x012F3500
ASURA_UNITTEST_TEST(IntVector2, Times) // vtable: 0x019AE030 // data: 0x01E59F9C // match: 0x01334F80
{
    Asura_IntVector_2 xTemp(1, 1);
    Asura_IntVector_2 xTemp2(2, 2);
    ASURA_UNITTEST_CHECK_EQUAL(xTemp2, xTemp * 2);
}
// match: 0x012F36B0
ASURA_UNITTEST_TEST(IntVector2, TimesEquals) // vtable: 0x019AE054 // data: 0x01E59FB4 // match: 0x013350D0
{
    Asura_IntVector_2 xTemp(-2, 4);
    xTemp *= 3;
    ASURA_UNITTEST_CHECK_EQUAL(xTemp, Asura_IntVector_2(-6, 12));
}
// match: 0x012F38A0
ASURA_UNITTEST_TEST(IntVector2, DivideEquals) // vtable: 0x019AE07C // data: 0x01E59FCC // match: 0x01335220
{
    Asura_IntVector_2 xTemp(-6, 12);
    xTemp /= 3;
    ASURA_UNITTEST_CHECK_EQUAL(xTemp, Asura_IntVector_2(-2, 4));
}
// match: 0x012F3A90
ASURA_UNITTEST_TEST(IntVector2, Equality) // vtable: 0x019AE0A8 // data: 0x01E59FE4 // match: 0x01335370
{
    Asura_IntVector_2 xTemp(-6, 12);
    Asura_IntVector_2 xTemp2(-6, 12);
    ASURA_UNITTEST_CHECK(xTemp == xTemp2);
}
// match: 0x012F3C70
ASURA_UNITTEST_TEST(IntVector2, Inequality) // vtable: 0x019AE0D0 // data: 0x01E59FFC // match: 0x013354C0
{
    Asura_IntVector_2 xTemp(-6, 12);
    Asura_IntVector_2 xTemp2(3, 12);
    ASURA_UNITTEST_CHECK(xTemp != xTemp2);
}


// match: 0x012F3DD0
ASURA_UNITTEST_TEST(FloatingPointEnvironment, RoundingMode) // vtable: 0x019AE0F8 // data: 0x01E5A014 // match: 0x01335610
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
ASURA_UNITTEST_TEST(Asura_Maths, Abs) // vtable: 0x019AE134 // data: 0x01E5A02C // match: 0x01335760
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
ASURA_UNITTEST_TEST(Asura_Maths, Sign) // vtable: 0x019AE154 // data: 0x01E5A044 // match: 0x013358B0
{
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
ASURA_UNITTEST_TEST(Asura_Maths, MinAndMax) // vtable: 0x019AE178 // data: 0x01E5A05C // match: 0x01335A00
{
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
ASURA_UNITTEST_TEST(Asura_Maths, Power) // vtable: 0x019AE1A0 // data: 0x01E5A074 // match: 0x01335B50
{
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
ASURA_UNITTEST_TEST(Asura_Maths, ClampToRange) // vtable: 0x019AE1C4 // data: 0x01E5A08C // match: 0x01335CA0
{
    ASURA_UNITTEST_CHECK_EQUAL(3, Asura_Maths::ClampToRange(1, 3, 5));
    ASURA_UNITTEST_CHECK_EQUAL(20, Asura_Maths::ClampToRange(192, 12, 20));
    ASURA_UNITTEST_CHECK_EQUAL(7, Asura_Maths::ClampToRange(7, 1, 10));
    ASURA_UNITTEST_CHECK_EQUAL(12.0f, Asura_Maths::ClampToRange(2.0f, 12.0f, 15.0f));
    ASURA_UNITTEST_CHECK_EQUAL(12.0f, Asura_Maths::ClampToRange(22.0f, 2.0f, 12.0f));
    ASURA_UNITTEST_CHECK_EQUAL(12.0f, Asura_Maths::ClampToRange(12.0f, 2.0f, 15.0f)); }
// match: 0x012FDAD0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
ASURA_UNITTEST_TEST(Asura_Maths, SmoothStep) // vtable: 0x019AE1F0 // data: 0x01E5A0A4 // match: 0x01335DF0
{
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
ASURA_UNITTEST_TEST(Asura_Maths, Sort) // vtable: 0x019AE218 // data: 0x01E5A0BC // match: 0x01335F40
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
ASURA_UNITTEST_TEST(Asura_Maths, FtoD) // vtable: 0x019AE23C // data: 0x01E5A0D4 // match: 0x01336090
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
ASURA_UNITTEST_TEST(Asura_Maths, Floor) // vtable: 0x019AE260 // data: 0x01E5A0EC // match: 0x013361E0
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
ASURA_UNITTEST_TEST(Asura_Maths, Ceil) // vtable: 0x019AE284 // data: 0x01E5A104 // match: 0x01336330
{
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
ASURA_UNITTEST_TEST(Asura_Maths, Round) // vtable: 0x019AE2A8 // data: 0x01E5A11C // match: 0x01336480
{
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
ASURA_UNITTEST_TEST(Asura_Maths, FloatMod) // vtable: 0x019AE2CC // data: 0x01E5A134 // match: 0x013365D0
{
    ASURA_UNITTEST_CHECK_FLOAT(0.3f, Asura_Maths::FloatMod(4.3f, 1.0f), 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(0.1f, Asura_Maths::FloatMod(5.5f, 0.2f), 0.000001f);
}
// match: 0x01301590
ASURA_UNITTEST_TEST(Asura_Maths, Lerp) // vtable: 0x019AE2F4 // data: 0x01E5A14C // match: 0x01336720
{
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, Asura_Maths::Lerp(0.0f, 2.0f, 0.5f), 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(0.8f, Asura_Maths::Lerp(0.0f, 1.0f, 0.8f), 0.000001f);
}

// match: 0x013019E0
ASURA_UNITTEST_TEST(Asura_Maths, NaN) // vtable: 0x019AE318 // data: 0x01E5A164 // match: 0x01336870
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
ASURA_UNITTEST_TEST(Asura_Maths, IsPowerOf2) // vtable: 0x019AE338 // data: 0x01E5A17C // match: 0x013369C0
{
    ASURA_UNITTEST_CHECK(Asura_Maths::IsPowerOf2(1u << 0));
    ASURA_UNITTEST_CHECK(Asura_Maths::IsPowerOf2(1u << 31));

    ASURA_UNITTEST_CHECK(!Asura_Maths::IsPowerOf2(7));
    ASURA_UNITTEST_CHECK(!Asura_Maths::IsPowerOf2(38127613));
}
// match: 0x01302040
ASURA_UNITTEST_TEST(Asura_Maths, IntegerPower) // vtable: 0x019AE360 // data: 0x01E5A194 // match: 0x01336B10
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
ASURA_UNITTEST_TEST(Asura_Maths, FloorLog2) // vtable: 0x019AE38C // data: 0x01E5A1AC // match: 0x01336C60
{
    ASURA_UNITTEST_CHECK_EQUAL(5, Asura_Maths::GetFloorLog2(50u));
    ASURA_UNITTEST_CHECK_EQUAL(10, Asura_Maths::GetFloorLog2(1024u));
}
// match: 0x01302AE0
ASURA_UNITTEST_TEST(Asura_Maths, CeilLog2) // vtable: 0x019AE3B4 // data: 0x01E5A1C4 // match: 0x01336DB0
{
    ASURA_UNITTEST_CHECK_EQUAL(6, Asura_Maths::GetCeilLog2(50u));
}
// match: 0x01302C70
ASURA_UNITTEST_TEST(Asura_Maths, FloorPow2) // vtable: 0x019AE3DC // data: 0x01E5A1DC // match: 0x01336F00
{
    ASURA_UNITTEST_CHECK_EQUAL(8, Asura_Maths::GetFloorPow2(10u));
    ASURA_UNITTEST_CHECK_EQUAL(1024, Asura_Maths::GetFloorPow2(2000u));
}
// match: 0x01302F10
ASURA_UNITTEST_TEST(Asura_Maths, CeilPow2) // vtable: 0x019AE404 // data: 0x01E5A1F4 // match: 0x01337050
{
    ASURA_UNITTEST_CHECK_EQUAL(16, Asura_Maths::GetCeilPow2(10u));
    ASURA_UNITTEST_CHECK_EQUAL(256, Asura_Maths::GetCeilPow2(129u));
}


// match: 0x013031B0
ASURA_UNITTEST_TEST(Asura_Random, Floats) // vtable: 0x019AE42C // data: 0x01E5A20C // match: 0x013371A0
{























}


// match: 0x013031F0
ASURA_UNITTEST_TEST(AngleToRange, RadiansToZeroCentredRange) // vtable: 0x019AE454 // data: 0x01E5A224 // match: 0x013372F0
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
ASURA_UNITTEST_TEST(AngleToRange, RadiansToZeroMinimumRange) // vtable: 0x019AE490 // data: 0x01E5A23C // match: 0x01337440
{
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
ASURA_UNITTEST_TEST(Asura_Vector_2, RandomVec2) // vtable: 0x019AE4CC // data: 0x01E5A254 // match: 0x01337590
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
ASURA_UNITTEST_TEST(Asura_Vector_2, Constructors) // vtable: 0x019AE4F8 // data: 0x01E5A284 // match: 0x013376E0
{
    Asura_Vector_2 xVector1(2.0f, 1.0f);
    Asura_Vector_2 xVector2(xVector1);
    ASURA_UNITTEST_CHECK(xVector1 == xVector2);
}
// match: 0x01308250
ASURA_UNITTEST_TEST(Asura_Vector_2, BinaryOperators) // vtable: 0x019AE528 // data: 0x01E5A29C // match: 0x01337830
{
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
ASURA_UNITTEST_TEST(Asura_Vector_2, DotProduct) // vtable: 0x019AE55C // data: 0x01E5A2B4 // match: 0x01337980
{
    ASURA_UNITTEST_CHECK_FLOAT(11.0f, xVec12 * xVec34, 0.000001f);
}
// match: 0x01308AE0
ASURA_UNITTEST_TEST(Asura_Vector_2, Magnitude) // vtable: 0x019AE588 // data: 0x01E5A2CC // match: 0x01337AD0
{
    ASURA_UNITTEST_CHECK_FLOAT(5.0f, xVec34.Magnitude(), 0.000001f);
    ASURA_UNITTEST_CHECK_FLOAT(5.0f, xVec12.MagnitudeSquared(), 0.000001f);

    Asura_Vector_2 xVector1(2.0f, 0.0f);
    xVector1.Normalise();

    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVector1.Magnitude(), 0.000001f);
}
// match: 0x01308ED0
ASURA_UNITTEST_TEST(Asura_Vector_2, Zero) // vtable: 0x019AE5B4 // data: 0x01E5A2E4 // match: 0x01337C20
{
    Asura_Vector_2 xVector1(xVec56);
    xVector1.Zero();
    Asura_Vector_2 xZeroVector(0.0f, 0.0f);
    ASURA_UNITTEST_CHECK(xVector1 == xZeroVector);
}













// match: 0x01309050
ASURA_UNITTEST_TEST(Asura_Vector_3, Constructors) // vtable: 0x019AE5DC // data: 0x01E5A380 // match: 0x01337D70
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
ASURA_UNITTEST_TEST(Asura_Vector_3, Assignment) // vtable: 0x019AE60C // data: 0x01E5A398 // match: 0x01337EC0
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
ASURA_UNITTEST_TEST(Asura_Vector_3, PlusEquals) // vtable: 0x019AE638 // data: 0x01E5A3B0 // match: 0x01338010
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
ASURA_UNITTEST_TEST(Asura_Vector_3, MinusEquals) // vtable: 0x019AE664 // data: 0x01E5A3C8 // match: 0x01338160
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
ASURA_UNITTEST_TEST(Asura_Vector_3, TimesEquals) // vtable: 0x019AE694 // data: 0x01E5A3E0 // match: 0x013382B0
{
    Asura_Vector_3 xVector(xVec123);
    xVector *= 2.0f;
    ASURA_UNITTEST_CHECK(xVector == xVec246);

    xVector = xVec123;
    xVector *= -1.0f;
    ASURA_UNITTEST_CHECK(xVector == xVecMinus123);

    xVector = xVec123;
    xVector *= 0.0f;
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroVector3); }
// match: 0x01309F40
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
ASURA_UNITTEST_TEST(Asura_Vector_3, DivideEquals) // vtable: 0x019AE6C4 // data: 0x01E5A3F8 // match: 0x01338400
{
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
ASURA_UNITTEST_TEST(Asura_Vector_3, UnaryMinus) // vtable: 0x019AE6F4 // data: 0x01E5A410 // match: 0x01338550
{
    ASURA_UNITTEST_CHECK(-xVec123 == xVecMinus123);
}
// match: 0x0130A360
ASURA_UNITTEST_TEST(Asura_Vector_3, Addition) // vtable: 0x019AE720 // data: 0x01E5A428 // match: 0x013386A0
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
ASURA_UNITTEST_TEST(Asura_Vector_3, Subtraction) // vtable: 0x019AE74C // data: 0x01E5A440 // match: 0x013387F0
{
    Asura_Vector_3 xVector;
    xVector = Asura_Maths::ZeroVector3 - xVec100 - xVec010 - xVec001;
    ASURA_UNITTEST_CHECK(xVector == xVecMinus111);

    xVector = xVec123 - xVec123;
    ASURA_UNITTEST_CHECK(xVector == Asura_Maths::ZeroVector3);

    xVector = xVec123 - xVecMinus123;
    ASURA_UNITTEST_CHECK(xVector == xVec246);
}
// match: 0x0130AAA0
ASURA_UNITTEST_TEST(Asura_Vector_3, ScalarMultiplication) // vtable: 0x019AE77C // data: 0x01E5A458 // match: 0x01338940
{
    Asura_Vector_3 xVector;
    xVector = xVec123 * 2.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVec246));

    xVector = xVec123 * -1.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(xVecMinus123));

    xVector = xVec123 * 0.0f;
    ASURA_UNITTEST_CHECK(xVector.ApproximatelyEquals(Asura_Maths::ZeroVector3));
}
// match: 0x0130ADE0
ASURA_UNITTEST_TEST(Asura_Vector_3, ScalarDivision) // vtable: 0x019AE7B4 // data: 0x01E5A470 // match: 0x01338A90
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
ASURA_UNITTEST_TEST(Asura_Vector_3, DotProduct) // vtable: 0x019AE7E8 // data: 0x01E5A488 // match: 0x01338BE0
{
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
ASURA_UNITTEST_TEST(Asura_Vector_3, CrossProduct) // vtable: 0x019AE814 // data: 0x01E5A4A0 // match: 0x01338D30
{
    ASURA_UNITTEST_CHECK(xVec100.ApproximatelyEquals(xVec010 ^ xVec001));
    ASURA_UNITTEST_CHECK(xVec010.ApproximatelyEquals(xVec001 ^ xVec100));
    ASURA_UNITTEST_CHECK(xVec001.ApproximatelyEquals(xVec100 ^ xVec010));
    ASURA_UNITTEST_CHECK((xVec123 ^ xVec456) == -(xVec456 ^ xVec123));
}
// match: 0x0130BFD0
ASURA_UNITTEST_TEST(Asura_Vector_3, Equality) // vtable: 0x019AE844 // data: 0x01E5A4B8 // match: 0x01338E80
{
    ASURA_UNITTEST_CHECK(xVec100 == xVec100);
    ASURA_UNITTEST_CHECK(xVec010 == xVec010);
    ASURA_UNITTEST_CHECK(xVec001 == xVec001);
    ASURA_UNITTEST_CHECK(!(xVec001 == xVec123));
    ASURA_UNITTEST_CHECK(xVecMinus123 == xVecMinus123);
    ASURA_UNITTEST_CHECK(!(xVec123 == xVecMinus123));
}
// match: 0x0130C440
ASURA_UNITTEST_TEST(Asura_Vector_3, ApproximateEquality) // vtable: 0x019AE870 // data: 0x01E5A4D0 // match: 0x01338FD0
{
    Asura_Vector_3 xVec1(0.1f, 0.2f, 0.3f);
    Asura_Vector_3 xVec2(0.1001f, 0.2001f, 0.30001f);
    Asura_Vector_3 xVec3(1.001f, 0.2001f, 0.30001f);

    ASURA_UNITTEST_CHECK(xVec1.ApproximatelyEquals(xVec2));
    ASURA_UNITTEST_CHECK(!xVec1.ApproximatelyEquals(xVec3));
}
// match: 0x0130C6F0
ASURA_UNITTEST_TEST(Asura_Vector_3, Inequality) // vtable: 0x019AE8A8 // data: 0x01E5A4E8 // match: 0x01339120
{
    ASURA_UNITTEST_CHECK(!(xVec100 != xVec100));
    ASURA_UNITTEST_CHECK(!(xVec010 != xVec010));
    ASURA_UNITTEST_CHECK(!(xVec001 != xVec001));
    ASURA_UNITTEST_CHECK(xVec001 != xVec123);
    ASURA_UNITTEST_CHECK(!(xVecMinus123 != xVecMinus123));
    ASURA_UNITTEST_CHECK(xVec123 != xVecMinus123);
}
// match: 0x0130CB60
ASURA_UNITTEST_TEST(Asura_Vector_3, VectorMultiply) // vtable: 0x019AE8D4 // data: 0x01E5A500 // match: 0x01339270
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
ASURA_UNITTEST_TEST(Asura_Vector_3, Normalise) // vtable: 0x019AE908 // data: 0x01E5A518 // match: 0x013393C0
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
ASURA_UNITTEST_TEST(Asura_Vector_3, Magnitude) // vtable: 0x019AE934 // data: 0x01E5A530 // match: 0x01339510
{
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec001.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec010.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec100.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Sqrt(3.0f), xVec111.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Sqrt(56.0f), xVec246.Magnitude(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Sqrt(14.0f), xVec123.Magnitude(), 0.001f);
}
// match: 0x0130E740
ASURA_UNITTEST_TEST(Asura_Vector_3, MagnitudeSquared) // vtable: 0x019AE960 // data: 0x01E5A548 // match: 0x01339660
{
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec001.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec010.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec100.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(3.0f, xVec111.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(56.0f, xVec246.MagnitudeSquared(), 0.001f);
    ASURA_UNITTEST_CHECK_FLOAT(14.0f, xVec123.MagnitudeSquared(), 0.001f);
}
// match: 0x0130EE20
ASURA_UNITTEST_TEST(Asura_Vector_3, Lerp) // vtable: 0x019AE994 // data: 0x01E5A560 // match: 0x013397B0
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
ASURA_UNITTEST_TEST(Asura_Vector_3, Zero) // vtable: 0x019AE9BC // data: 0x01E5A578 // match: 0x01339900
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
ASURA_UNITTEST_TEST(Asura_Vector_3, GetXYZ) // vtable: 0x019AE9E4 // data: 0x01E5A590 // match: 0x01339A50
{
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec123.GetX(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xVec123.GetY(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(3.0f, xVec123.GetZ(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(4.0f, xVec456.GetX(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(5.0f, xVec456.GetY(), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(6.0f, xVec456.GetZ(), 0.0f);
}
// match: 0x0130FB70
ASURA_UNITTEST_TEST(Asura_Vector_3, SetXYZ) // vtable: 0x019AEA0C // data: 0x01E5A5A8 // match: 0x01339BA0
{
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
ASURA_UNITTEST_TEST(Asura_Vector_3, GetElement) // vtable: 0x019AEA34 // data: 0x01E5A5C0 // match: 0x01339CF0
{
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, xVec123.GetElement(0u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, xVec123.GetElement(1u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(3.0f, xVec123.GetElement(2u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(4.0f, xVec456.GetElement(0u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(5.0f, xVec456.GetElement(1u), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(6.0f, xVec456.GetElement(2u), 0.0f);
}
// match: 0x01310620
ASURA_UNITTEST_TEST(Asura_Vector_3, SetElement) // vtable: 0x019AEA60 // data: 0x01E5A5D8 // match: 0x01339E40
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
ASURA_UNITTEST_TEST(Asura_Vector_3, RandomVec3) // vtable: 0x019AEA8C // data: 0x01E5A5F0 // match: 0x01339F90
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
ASURA_UNITTEST_TEST(Asura_Matrix_3x3, Constructors) // vtable: 0x019AEAB8 // data: 0x01E5A608 // match: 0x0133A0E0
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
ASURA_UNITTEST_TEST(Asura_Matrix_3x3, Assignment) // vtable: 0x019AEAEC // data: 0x01E5A620 // match: 0x0133A230
{
    Asura_Matrix_3x3 xMatrix1to9(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix = xMatrix1to9;
    ASURA_UNITTEST_CHECK(xMatrix1to9 == xMatrix);
}
// match: 0x01311CC0
ASURA_UNITTEST_TEST(Asura_Matrix_3x3, ArrayOperators) // vtable: 0x019AEB1C // data: 0x01E5A638 // match: 0x0133A380
{
    Asura_Matrix_3x3 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    ASURA_UNITTEST_CHECK(xVec123 == xMatrix[0]);
    ASURA_UNITTEST_CHECK(xVec456 == xMatrix[1]);
    ASURA_UNITTEST_CHECK(xVec789 == xMatrix[2]);
}
// match: 0x01312030
ASURA_UNITTEST_TEST(Asura_Matrix_3x3, Transpose) // vtable: 0x019AEB50 // data: 0x01E5A650 // match: 0x0133A4D0
{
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
ASURA_UNITTEST_TEST(Asura_Matrix_3x3, ApplyMatrixToVector) // vtable: 0x019AEB80 // data: 0x01E5A668 // match: 0x0133A620
{
    Asura_Matrix_3x3 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Vector_3 xVec = xVec111 * xMatrix;
    ASURA_UNITTEST_CHECK(xVec.ApproximatelyEquals(Asura_Vector_3(6.0f, 15.0f, 24.0f)));
}
// match: 0x01312920
ASURA_UNITTEST_TEST(Asura_Matrix_3x3, ApplyTransposeToVector) // vtable: 0x019AEBBC // data: 0x01E5A680 // match: 0x0133A770
{
    Asura_Matrix_3x3 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Vector_3 xVec = xMatrix.ApplyTranspose(xVec111);
    ASURA_UNITTEST_CHECK(xVec.ApproximatelyEquals(Asura_Vector_3(12.0f, 15.0f, 18.0f)));
}
// match: 0x01312B30
ASURA_UNITTEST_TEST(Asura_Matrix_3x3, Identity) // vtable: 0x019AEBFC // data: 0x01E5A698 // match: 0x0133A8C0
{
    Asura_Matrix_3x3 xMatrix(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    Asura_Matrix_3x3 xMatrix2;
    xMatrix2.Identity();
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityMatrix3x3 == xMatrix);
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityMatrix3x3 == xMatrix2);
}
// match: 0x01312D90
ASURA_UNITTEST_TEST(Asura_Matrix_3x3, OriFromDirection) // vtable: 0x019AEC28 // data: 0x01E5A6B0 // match: 0x0133AA10
{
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
ASURA_UNITTEST_TEST(Asura_Matrix_3x3, OriFromNormal) // vtable: 0x019AEC60 // data: 0x01E5A6C8 // match: 0x0133AB60
{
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
ASURA_UNITTEST_TEST(Asura_Matrix_3x3, MatrixMultiply) // vtable: 0x019AEC94 // data: 0x01E5A6E0 // match: 0x0133ACB0
{
    Asura_Matrix_3x3 xMatrix1(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix2(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_Matrix_3x3 xMatrix3 = xMatrix1 * xMatrix2;
    ASURA_UNITTEST_CHECK(Asura_Vector_3(30.0f, 36.0f, 42.0f).ApproximatelyEquals(xMatrix3[0]));
    ASURA_UNITTEST_CHECK(Asura_Vector_3(66.0f, 81.0f, 96.0f).ApproximatelyEquals(xMatrix3[1]));
    ASURA_UNITTEST_CHECK(Asura_Vector_3(102.0f, 126.0f, 150.0f).ApproximatelyEquals(xMatrix3[2]));
}
// match: 0x01315800
ASURA_UNITTEST_TEST(Asura_Matrix_3x3, Scaling) // vtable: 0x019AECC8 // data: 0x01E5A6F8 // match: 0x0133AE00
{
    Asura_Matrix_3x3 xMatrix = Asura_Matrix_3x3(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f) * 2.0f;
    ASURA_UNITTEST_CHECK(Asura_Vector_3(2.0f, 4.0f, 6.0f).ApproximatelyEquals(xMatrix[0]));
    ASURA_UNITTEST_CHECK(Asura_Vector_3(8.0f, 10.0f, 12.0f).ApproximatelyEquals(xMatrix[1]));
    ASURA_UNITTEST_CHECK(Asura_Vector_3(14.0f, 16.0f, 18.0f).ApproximatelyEquals(xMatrix[2]));
}
// match: 0x01315DB0
ASURA_UNITTEST_TEST(Asura_Matrix_3x3, Zero) // vtable: 0x019AECF4 // data: 0x01E5A710 // match: 0x0133AF50
{
    Asura_Matrix_3x3 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    xMatrix.Zero();
    for (unsigned int u = 0; u < 9; ++u) {

        ASURA_UNITTEST_CHECK_EQUAL(0.0f, xMatrix[u / 3][u % 3]);
    }
}
// match: 0x01316010
ASURA_UNITTEST_TEST(Asura_Matrix_3x3, Equality) // vtable: 0x019AED1C // data: 0x01E5A728 // match: 0x0133B0A0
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
    ASURA_UNITTEST_CHECK(!(xMatrix0 == xMatrix9)); }
// match: 0x01316E40
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
ASURA_UNITTEST_TEST(Asura_Matrix_3x3, Inquality) // vtable: 0x019AED48 // data: 0x01E5A740 // match: 0x0133B1F0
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
ASURA_UNITTEST_TEST(Asura_Matrix_3x3, ApproxEquals) // vtable: 0x019AED78 // data: 0x01E5A758 // match: 0x0133B340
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
ASURA_UNITTEST_TEST(Asura_Euler_3, ToAndFromMatrix) // vtable: 0x019AEDAC // data: 0x01E5A774 // match: 0x0133B490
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
ASURA_UNITTEST_TEST(Asura_Euler_3, Orthogonal) // vtable: 0x019AEDE0 // data: 0x01E5A78C // match: 0x0133B5E0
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
ASURA_UNITTEST_TEST(Asura_Euler_3, Rotate) // vtable: 0x019AEE0C // data: 0x01E5A7A4 // match: 0x0133B730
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
ASURA_UNITTEST_TEST(Asura_Euler_3, MultiRotate) // vtable: 0x019AEE34 // data: 0x01E5A7BC // match: 0x0133B880
{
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
ASURA_UNITTEST_TEST(Asura_Euler_3, BinaryOperators) // vtable: 0x019AEE60 // data: 0x01E5A7D4 // match: 0x0133B9D0
{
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
ASURA_UNITTEST_TEST(Asura_Euler_3, ArrayOperators) // vtable: 0x019AEE94 // data: 0x01E5A7EC // match: 0x0133BB20
{
    Asura_Euler_3 xE1(1.0f, 0.0f, 2.0f);
    ASURA_UNITTEST_CHECK_EQUAL(1.0f, xE1[0]);
    ASURA_UNITTEST_CHECK_EQUAL(2.0f, xE1[2]);
    ASURA_UNITTEST_CHECK_EQUAL(0.0f, xE1[1]);
    xE1[1] = 3.0f;
    ASURA_UNITTEST_CHECK_EQUAL(3.0f, xE1[1]);
}


// match: 0x0131A120
ASURA_UNITTEST_TEST(Asura_Quat, Constructors) // vtable: 0x019AEEC4 // data: 0x01E5A804 // match: 0x0133BC70
{
    Asura_Quat xTempIdentity(0.0f, 0.0f, 0.0f, 1.0f);
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityQuat == xTempIdentity);

    Asura_Quat xTempFromEuler(Asura_Euler_3(0.0f, 0.0f, 0.0f));
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityQuat.ApproximatelyEquals(xTempFromEuler));

    Asura_Quat xTempFromMatrix(Asura_Maths::IdentityMatrix3x3);
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityQuat == xTempFromMatrix);
}

// match: 0x0131A470
ASURA_UNITTEST_TEST(Asura_Quat, Identity) // vtable: 0x019AEEF0 // data: 0x01E5A81C // match: 0x0133BDC0
{
    Asura_Quat xTemp;
    xTemp.Identity();
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityQuat == xTemp);
}
// match: 0x0131A5C0
ASURA_UNITTEST_TEST(Asura_Quat, Invert) // vtable: 0x019AEF18 // data: 0x01E5A834 // match: 0x0133BF10
{
    Asura_Quat xTemp(1.0f, -2.0f, 3.0f, -0.5f);
    xTemp.Invert();
    ASURA_UNITTEST_CHECK(Asura_Quat(-1.0f, 2.0f, -3.0f, -0.5f) == xTemp);
}
// match: 0x0131A770
ASURA_UNITTEST_TEST(Asura_Quat, Scaling) // vtable: 0x019AEF3C // data: 0x01E5A84C // match: 0x0133C060
{
    Asura_Quat xTemp(1.0f, -2.0f, 3.0f, -0.5f);
    xTemp = xTemp * 2.0f;
    ASURA_UNITTEST_CHECK(Asura_Quat(2.0f, -4.0f, 6.0f, -1.0f) == xTemp);
}
// match: 0x0131A950
ASURA_UNITTEST_TEST(Asura_Quat, RotateVector) // vtable: 0x019AEF60 // data: 0x01E5A864 // match: 0x0133C1B0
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
ASURA_UNITTEST_TEST(Asura_Quat, Multiply) // vtable: 0x019AEF8C // data: 0x01E5A880 // match: 0x0133C300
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
ASURA_UNITTEST_TEST(Asura_Quat, Negate) // vtable: 0x019AEFB4 // data: 0x01E5A89C // match: 0x0133C450
{
    Asura_Quat xTemp(1.0f, -2.0f, 3.0f, -4.0f);
    xTemp = -xTemp;
    ASURA_UNITTEST_CHECK(Asura_Quat(-1.0f, 2.0f, -3.0f, 4.0f) == xTemp);
}
// match: 0x0131BB60
ASURA_UNITTEST_TEST(Asura_Quat, Add) // vtable: 0x019AEFD8 // data: 0x01E5A8B4 // match: 0x0133C5A0
{
    Asura_Quat xTemp1(1.0f, 2.0f, 3.0f, 0.5f);
    Asura_Quat xTemp2(-1.0f, -2.0f, -3.0f, -0.5f);
    Asura_Quat xTemp3(2.0f, 4.0f, 6.0f, 1.0f);
    Asura_Quat xTemp4(0.0f, 0.0f, 0.0f, 0.0f);
    ASURA_UNITTEST_CHECK(xTemp3 == xTemp1 + xTemp1);
    ASURA_UNITTEST_CHECK(xTemp4 == xTemp1 + xTemp2);
}
// match: 0x0131BE80
ASURA_UNITTEST_TEST(Asura_Quat, ApproxEquals) // vtable: 0x019AEFF8 // data: 0x01E5A8CC // match: 0x0133C6F0
{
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
ASURA_UNITTEST_TEST(Asura_Quat, Equality) // vtable: 0x019AF024 // data: 0x01E5A8E4 // match: 0x0133C840
{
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
ASURA_UNITTEST_TEST(Asura_Quat, Inequality) // vtable: 0x019AF04C // data: 0x01E5A8FC // match: 0x0133C990
{
    Asura_Quat xTemp1(1.0f, 2.0f, 3.0f, 0.5f);
    Asura_Quat xTemp2(-1.0f, 2.0f, 3.0f, 0.5f);
    ASURA_UNITTEST_CHECK(xTemp1 != xTemp2);
}
// match: 0x0131D080
ASURA_UNITTEST_TEST(Asura_Quat, Magnitude) // vtable: 0x019AF074 // data: 0x01E5A914 // match: 0x0133CAE0
{
    Asura_Quat xTemp1(4.0f, 2.0f, 3.0f, 1.0f);
    ASURA_UNITTEST_CHECK(xTemp1.MagnitudeSquared() == 30.0f);
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityQuat.MagnitudeSquared() == 1.0f);
}

// match: 0x0131D2A0
ASURA_UNITTEST_TEST(Asura_Quat, ToAndFromMatrix) // vtable: 0x019AF09C // data: 0x01E5A92C // match: 0x0133CC30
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
ASURA_UNITTEST_TEST(Asura_Quat, ToAndFromEuler) // vtable: 0x019AF0CC // data: 0x01E5A944 // match: 0x0133CD80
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
ASURA_UNITTEST_TEST(Asura_Quat, FromRotation) // vtable: 0x019AF0F8 // data: 0x01E5A95C // match: 0x0133CED0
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
ASURA_UNITTEST_TEST(Asura_Quat, ToRotation) // vtable: 0x019AF124 // data: 0x01E5A974 // match: 0x0133D020
{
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
ASURA_UNITTEST_TEST(Asura_Quat, RotationFromAToB) // vtable: 0x019AF14C // data: 0x01E5A98C // match: 0x0133D170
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
ASURA_UNITTEST_TEST(Asura_Quat, Normalise) // vtable: 0x019AF17C // data: 0x01E5A9A4 // match: 0x0133D2C0
{
    Asura_Quat xQuat(4.0f, 2.0f, 3.0f, 1.0f);
    xQuat.Normalise();
    ASURA_UNITTEST_CHECK_FLOAT(xQuat.MagnitudeSquared(), 1.0f, fEPSILON);

    xQuat = Asura_Maths::IdentityQuat;
    xQuat.Normalise();
    ASURA_UNITTEST_CHECK(Asura_Maths::IdentityQuat.ApproximatelyEquals(xQuat));
}
// match: 0x0131F580
ASURA_UNITTEST_TEST(Asura_Quat, Dot) // vtable: 0x019AF1A4 // data: 0x01E5A9BC // match: 0x0133D410
{


    Asura_Quat xQuat1(1.0f, 2.0f, 3.0f, 0.0f);
    Asura_Quat xQuat2(2.0f, 3.0f, 5.0f, -1.0f);
    Asura_Quat xQuat3(1.0f, 2.0f, 3.0f, 1.0f);
    ASURA_UNITTEST_CHECK(xQuat1.Dot(xQuat2) == (2.0f + 6.0f + 15.0f));
    ASURA_UNITTEST_CHECK(xQuat2.Dot(xQuat3) == (2.0f + 6.0f + 15.0f - 1.0f));
}
// match: 0x0131F850
ASURA_UNITTEST_TEST(Asura_Quat, Slerp) // vtable: 0x019AF1C4 // data: 0x01E5A9D4 // match: 0x0133D560
{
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
ASURA_UNITTEST_TEST(Asura_Quat, NLerp) // vtable: 0x019AF1E8 // data: 0x01E5A9EC // match: 0x0133D6B0
{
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
ASURA_UNITTEST_TEST(Asura_Quat, Pak) // vtable: 0x019AF20C // data: 0x01E5AA04 // match: 0x0133D800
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
ASURA_UNITTEST_TEST(Asura_Quat, FastPak) // vtable: 0x019AF22C // data: 0x01E5AA1C // match: 0x0133D950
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
ASURA_UNITTEST_TEST(Asura_Complex, Constructors) // vtable: 0x019AF250 // data: 0x01E5AA38 // match: 0x0133DAA0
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
ASURA_UNITTEST_TEST(Asura_Complex, Add) // vtable: 0x019AF280 // data: 0x01E5AA50 // match: 0x0133DBF0
{
    Asura_Complex xC1(1.0f, 3.0f);
    Asura_Complex xC2(2.0f, 4.0f);
    Asura_Complex xC3;

    xC3 = xC1 + xC2;

    ASURA_UNITTEST_CHECK(xC3.GetR() == 3.0f && xC3.GetI() == 7.0f);
}
// match: 0x013217B0
ASURA_UNITTEST_TEST(Asura_Complex, AddEquals) // vtable: 0x019AF2A4 // data: 0x01E5AA68 // match: 0x0133DD40
{
    Asura_Complex xC1(1.0f, 3.0f);
    Asura_Complex xC2(2.0f, 4.0f);

    xC2 += xC1;

    ASURA_UNITTEST_CHECK(xC2.GetR() == 3.0f && xC2.GetI() == 7.0f);
}
// match: 0x013219F0
ASURA_UNITTEST_TEST(Asura_Complex, Subtract) // vtable: 0x019AF2D0 // data: 0x01E5AA80 // match: 0x0133DE90
{
    Asura_Complex xC1(1.0f, 3.0f);
    Asura_Complex xC2(2.0f, 4.0f);
    Asura_Complex xC3;

    xC3 = xC1 - xC2;

    ASURA_UNITTEST_CHECK(xC3.GetR() == -1.0f && xC3.GetI() == -1.0f);
}
// match: 0x01321C70
ASURA_UNITTEST_TEST(Asura_Complex, SubtractEquals) // vtable: 0x019AF2F8 // data: 0x01E5AA98 // match: 0x0133DFE0
{
    Asura_Complex xC1(1.0f, 3.0f);
    Asura_Complex xC2(2.0f, 4.0f);

    xC2 -= xC1;

    ASURA_UNITTEST_CHECK(xC2.GetR() == 1.0f && xC2.GetI() == 1.0f);
}
// match: 0x01321EA0
ASURA_UNITTEST_TEST(Asura_Complex, Multiply) // vtable: 0x019AF328 // data: 0x01E5AAB0 // match: 0x0133E130
{
    Asura_Complex xC1(1.0f, 3.0f);
    Asura_Complex xC2(2.0f, 4.0f);
    Asura_Complex xC3;

    xC3 = xC1 * xC2;

    ASURA_UNITTEST_CHECK(xC3.GetR() == -10.0f && xC3.GetI() == 10.0f);
}
// match: 0x01322150
ASURA_UNITTEST_TEST(Asura_Complex, MultiplyEquals) // vtable: 0x019AF350 // data: 0x01E5AAC8 // match: 0x0133E280
{
    Asura_Complex xC1(1.0f, 3.0f);
    Asura_Complex xC2(2.0f, 4.0f);

    xC2 *= xC1;

    ASURA_UNITTEST_CHECK(xC2.GetR() == -10.0f && xC2.GetI() == 10.0f);
}
// match: 0x013223E0
ASURA_UNITTEST_TEST(Asura_Complex, Conjugate) // vtable: 0x019AF380 // data: 0x01E5AAE0 // match: 0x0133E3D0
{
    Asura_Complex xC1(1.0f, 3.0f);
    xC1.Conjugate();
    ASURA_UNITTEST_CHECK(xC1.GetR() == 1.0f && xC1.GetI() == -3.0f);

    Asura_Complex xC2(-5.3f, -4.2f);
    Asura_Complex xC3 = xC2.GetConjugate();
    ASURA_UNITTEST_CHECK(xC2.GetR() == -5.3f && xC2.GetI() == -4.2f);
    ASURA_UNITTEST_CHECK(xC3.GetR() == -5.3f && xC3.GetI() == 4.2f);
}


// match: 0x01322840
ASURA_UNITTEST_TEST(Bounding_Box, Assignment) // vtable: 0x019AF3AC // data: 0x01E5AAF8 // match: 0x0133E520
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
ASURA_UNITTEST_TEST(Bounding_Box, Operators) // vtable: 0x019AF3D8 // data: 0x01E5AB10 // match: 0x0133E670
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
ASURA_UNITTEST_TEST(Bounding_Box, Zero) // vtable: 0x019AF400 // data: 0x01E5AB28 // match: 0x0133E7C0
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
ASURA_UNITTEST_TEST(Bounding_Box, Grow) // vtable: 0x019AF424 // data: 0x01E5AB40 // match: 0x0133E910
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
ASURA_UNITTEST_TEST(Bounding_Box, Displace) // vtable: 0x019AF448 // data: 0x01E5AB58 // match: 0x0133EA60
{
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
ASURA_UNITTEST_TEST(Bounding_Box, Volume) // vtable: 0x019AF470 // data: 0x01E5AB70 // match: 0x0133EBB0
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
ASURA_UNITTEST_TEST(Bounding_Box, Surface) // vtable: 0x019AF498 // data: 0x01E5AB88 // match: 0x0133ED00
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
ASURA_UNITTEST_TEST(Bounding_Box, Centre) // vtable: 0x019AF4C0 // data: 0x01E5ABA0 // match: 0x0133EE50
{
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
ASURA_UNITTEST_TEST(Bounding_Box, Extent) // vtable: 0x019AF4E8 // data: 0x01E5ABB8 // match: 0x0133EFA0
{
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
ASURA_UNITTEST_TEST(Bounding_Box, Radius) // vtable: 0x019AF510 // data: 0x01E5ABD0 // match: 0x0133F0F0
{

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
ASURA_UNITTEST_TEST(Bounding_Box, IntersectSphere) // vtable: 0x019AF538 // data: 0x01E5ABE8 // match: 0x0133F240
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
ASURA_UNITTEST_TEST(Bounding_Box, IntersectBox) // vtable: 0x019AF568 // data: 0x01E5AC00 // match: 0x0133F390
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
ASURA_UNITTEST_TEST(Bounding_Box, IntersectDisplacedBox) // vtable: 0x019AF594 // data: 0x01E5AC18 // match: 0x0133F4E0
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
ASURA_UNITTEST_TEST(Bounding_Box, Intersection) // vtable: 0x019AF5CC // data: 0x01E5AC30 // match: 0x0133F630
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
ASURA_UNITTEST_TEST(Bounding_Box, Contains) // vtable: 0x019AF5F8 // data: 0x01E5AC48 // match: 0x0133F780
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
ASURA_UNITTEST_TEST(Bounding_Box, MinDistance) // vtable: 0x019AF620 // data: 0x01E5AC60 // match: 0x0133F8D0
{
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
ASURA_UNITTEST_TEST(Bounding_Box, FromOBB) // vtable: 0x019AF64C // data: 0x01E5AC78 // match: 0x0133FA20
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
ASURA_UNITTEST_TEST(Bounding_Rectangle, Shrink) // vtable: 0x019AF674 // data: 0x01E5AC90 // match: 0x0133FB70
{
    Asura_Bounding_Rectangle xBox1(3.0f, 9.0f, 9.0f, 15.0f);

    xBox1.Shrink(2.0f);


    ASURA_UNITTEST_CHECK(xBox1.MinX == 5.0f && xBox1.MaxX == 7.0f && xBox1.MinY == 11.0f && xBox1.MaxY == 13.0f);

    xBox1.Shrink(1.0f);


    ASURA_UNITTEST_CHECK(xBox1.MinX == 6.0f && xBox1.MaxX == 6.0f && xBox1.MinY == 12.0f && xBox1.MaxY == 12.0f);
}
// match: 0x01328910
ASURA_UNITTEST_TEST(Bounding_Rectangle, Grow) // vtable: 0x019AF6A0 // data: 0x01E5ACA8 // match: 0x0133FCC0
{
    Asura_Bounding_Rectangle xBox1(2.0f, 5.0f, 3.0f, 6.0f);

    xBox1.Grow(2.0f);


    ASURA_UNITTEST_CHECK(xBox1.MinX == 0.0f && xBox1.MaxX == 5.0f && xBox1.MinY == 3.0f && xBox1.MaxY == 8.0f);

    xBox1.Grow(3.0f);


    ASURA_UNITTEST_CHECK(xBox1.MinX == -3.0f && xBox1.MaxX == 8.0f && xBox1.MinY == 0.0f && xBox1.MaxY == 11.0f);
}
// match: 0x01328CF0
ASURA_UNITTEST_TEST(Bounding_Rectangle, Operators) // vtable: 0x019AF6CC // data: 0x01E5ACC0 // match: 0x0133FE10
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
ASURA_UNITTEST_TEST(Hermite_Spline, Get) // vtable: 0x019AF6FC // data: 0x01E5ACD8 // match: 0x0133FF60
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
ASURA_UNITTEST_TEST(SphericalHarmonics_3, Zero) // vtable: 0x019AF720 // data: 0x01E5ACF0 // match: 0x013400B0
{
    Asura_SphericalHarmonics_Order3 xSH;
    xSH[0] = 1.0f;
    ASURA_UNITTEST_CHECK(!xSH.IsZero());
    xSH.Zero();
    ASURA_UNITTEST_CHECK(xSH.IsZero());
}
// match: 0x01329E00
ASURA_UNITTEST_TEST(SphericalHarmonics_3, Equality) // vtable: 0x019AF74C // data: 0x01E5AD08 // match: 0x01340200
{
    Asura_SphericalHarmonics_Order3 xSH, xSH2;
    xSH[0] = 1.0f;
    xSH2 = xSH;
    ASURA_UNITTEST_CHECK(xSH == xSH2);
}
// match: 0x01329FF0
ASURA_UNITTEST_TEST(SphericalHarmonics_3, AddSampleForDirection) // vtable: 0x019AF780 // data: 0x01E5AD20 // match: 0x01340350
{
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
ASURA_UNITTEST_TEST(SphericalHarmonics_3, ZerothOrder) // vtable: 0x019AF7C0 // data: 0x01E5AD38 // match: 0x013404A0
{
    Asura_SphericalHarmonics_Order3 xSH;
    xSH[0] = 15.0f;
    ASURA_UNITTEST_CHECK_EQUAL(15.0f, xSH.GetZerothOrderOcclusionTerm());
}
// match: 0x0132AD20
ASURA_UNITTEST_TEST(SphericalHarmonics_3, EvaluateInDirection) // vtable: 0x019AF7F4 // data: 0x01E5AD50 // match: 0x013405F0
{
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
ASURA_UNITTEST_TEST(SphericalHarmonics_3, Integrate) // vtable: 0x019AF834 // data: 0x01E5AD68 // match: 0x01340740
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
ASURA_UNITTEST_TEST(SphericalHarmonics_3, Scale) // vtable: 0x019AF868 // data: 0x01E5AD80 // match: 0x01340890
{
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
ASURA_UNITTEST_TEST(SphericalHarmonics_3, PlusEquals) // vtable: 0x019AF898 // data: 0x01E5AD98 // match: 0x013409E0
{
    Asura_SphericalHarmonics_Order3 xSH, xSH2;
    xSH[0] = 2.0f;
    xSH2[0] = 3.0f;
    xSH += xSH2;
    ASURA_UNITTEST_CHECK_EQUAL(5.0f, xSH[0]);
}
// match: 0x0132BD50
ASURA_UNITTEST_TEST(SphericalHarmonics_3, TimesEquals) // vtable: 0x019AF8CC // data: 0x01E5ADB0 // match: 0x01340B30
{
    Asura_SphericalHarmonics_Order3 xSH, xSH2;
    xSH[0] = 2.0f;
    xSH2[0] = 3.0f;
    xSH *= xSH2;
    ASURA_UNITTEST_CHECK_EQUAL(6.0f, xSH[0]);
}
// match: 0x0132C060
ASURA_UNITTEST_TEST(SphericalHarmonics_2, Set) // vtable: 0x019AF900 // data: 0x01E5ADC8 // match: 0x01340C80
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
ASURA_UNITTEST_TEST(SphericalHarmonics_2, ScaledAdd) // vtable: 0x019AF92C // data: 0x01E5ADE0 // match: 0x01340DD0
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
ASURA_UNITTEST_TEST(SphericalHarmonics_2, Scale) // vtable: 0x019AF960 // data: 0x01E5ADF8 // match: 0x01340F20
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
ASURA_UNITTEST_TEST(SphericalHarmonics_2, Zero) // vtable: 0x019AF990 // data: 0x01E5AE10 // match: 0x01341070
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
ASURA_UNITTEST_TEST(SphericalHarmonics_2, PlusEquals) // vtable: 0x019AF9BC // data: 0x01E5AE28 // match: 0x013411C0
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
ASURA_UNITTEST_TEST(SphericalHarmonics_2, AddSampleForDirection) // vtable: 0x019AF9F0 // data: 0x01E5AE40 // match: 0x01341310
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
ASURA_UNITTEST_TEST(SphericalHarmonics_2, RotateToModelSpace) // vtable: 0x019AFA30 // data: 0x01E5AE58 // match: 0x01341460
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
ASURA_UNITTEST_TEST(SphericalHarmonics_2, GetBrighestDirection) // vtable: 0x019AFA70 // data: 0x01E5AE70 // match: 0x013415B0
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
ASURA_UNITTEST_TEST(SphericalHarmonics_2, Colourise) // vtable: 0x019AFAB0 // data: 0x01E5AE88 // match: 0x01341700
{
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
ASURA_UNITTEST_TEST(OBB, Constructors) // vtable: 0x019AFAE4 // data: 0x01E5AEA0 // match: 0x01341850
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
ASURA_UNITTEST_TEST(OBB, BasicAccessors) // vtable: 0x019AFB08 // data: 0x01E5AEB8 // match: 0x013419A0
{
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
ASURA_UNITTEST_TEST(OBB, GetCentreAndHalfExtentAlongAxis) // vtable: 0x019AFB2C // data: 0x01E5AED0 // match: 0x01341AF0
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
ASURA_UNITTEST_TEST(OBB, GetExtentsAlongAxis) // vtable: 0x019AFB64 // data: 0x01E5AEE8 // match: 0x01341C40
{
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
ASURA_UNITTEST_TEST(OBB, GetPrimaryAxis) // vtable: 0x019AFB90 // data: 0x01E5AF00 // match: 0x01341D90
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
ASURA_UNITTEST_TEST(OBB, Intersects) // vtable: 0x019AFBB4 // data: 0x01E5AF18 // match: 0x01341EE0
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
ASURA_UNITTEST_TEST(Asura_Maths, HalfToFloat) // vtable: 0x019AFBD4 // data: 0x01E5AF30 // match: 0x01342030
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
ASURA_UNITTEST_TEST(Asura_Maths, WrappedEulerLerp) // vtable: 0x019AFC00 // data: 0x01E5AF48 // match: 0x01342180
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
ASURA_UNITTEST_TEST(Asura_Maths, Curves) // vtable: 0x019AFC30 // data: 0x01E5AF64 // match: 0x013422D0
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
