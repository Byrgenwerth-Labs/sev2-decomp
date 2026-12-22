





















#include "Core/Asura_Maths.h"
#include "Physics/Asura_ConvexHull.h"
#include "Physics/Asura_ConvexHull_Types.h"
#include "Rendering/Asura_Colour.h"

namespace Asura_Maths {
    // data: 0x01A488A4
    const Asura_IntVector_2 ZeroIntVector2(0, 0);
    // data: 0x01A488AC
    const Asura_Euler_3 ZeroEuler3(0.0f, 0.0f, 0.0f);
    // data: 0x01A488C0
    const Asura_AVector3 ZeroAVector3(0.0f, 0.0f, 0.0f);
    // data: 0x01A488D0
    const Asura_AVector4 ZeroAVector4W0(0.0f, 0.0f, 0.0f, 0.0f);
    // data: 0x01A488E0
    const Asura_AVector4 ZeroAVector4W1(0.0f, 0.0f, 0.0f, 1.0f);
    // data: 0x01A488F0
    const Asura_AMatrix3x3 IdentityAMatrix3x3(1.0f, 0.0f, 0.0f,
                                              0.0f, 1.0f, 0.0f,
                                              0.0f, 0.0f, 1.0f);
    // data: 0x01A48920
    const Asura_AMatrix4x4 IdentityAMatrix4x4(1.0f, 0.0f, 0.0f, 0.0f,
                                              0.0f, 1.0f, 0.0f, 0.0f,
                                              0.0f, 0.0f, 1.0f, 0.0f,
                                              0.0f, 0.0f, 0.0f, 1.0f);
}

// data: 0x01A488B8
Asura_RandomGenerator Asura_Random::s_xSharedGenerator;

namespace Asura_Maths {

// match: 0x00CC1660
bool IsAngleInRange(float fAngle, float fAntiClockwiseBound, float fClockwiseBound, float *pfLerpParametric)
{

    fAngle = Asura_Maths::RadiansToZeroMinimumRange(fAngle);
    fAntiClockwiseBound = Asura_Maths::RadiansToZeroMinimumRange(fAntiClockwiseBound);
    fClockwiseBound = Asura_Maths::RadiansToZeroMinimumRange(fClockwiseBound);

    if (fAntiClockwiseBound >= fClockwiseBound) {

        if (fAngle >= fAntiClockwiseBound) {

            fClockwiseBound = fClockwiseBound + Deg360;

        } else {

            fAntiClockwiseBound = fAntiClockwiseBound - Deg360;
        }
    }
    if (pfLerpParametric != NULL) {

        *pfLerpParametric = (fAngle - fAntiClockwiseBound) / (fClockwiseBound - fAntiClockwiseBound);
    }



    return (fAngle >= fAntiClockwiseBound) && (fAngle <= fClockwiseBound);
}
// match: 0x00CC17A0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void FindClosestPointOnTriangle(const Asura_AVector3 &xP, const Asura_AVector3 &xA, const Asura_AVector3 &xB, const Asura_AVector3 &xC, Asura_AVector3 &xClosestPoint)
{
    Asura_AVector3 xAB = xB - xA;
    Asura_AVector3 xAC = xC - xA;
    Asura_AVector3 xAP = xP - xA;
    const float fD1 = xAB * xAP;
    const float fD2 = xAC * xAP;
    if (fD1 <= 0.0f && fD2 <= 0.0f) {
        xClosestPoint = xA;
        return;
    }
    Asura_AVector3 xBP = xP - xB;
    const float fD3 = xAB * xBP;
    const float fD4 = xAC * xBP;
    if (fD3 >= 0.0f && fD4 <= fD3) {
        xClosestPoint = xB;
        return;
    }
    const float fVC = fD1 * fD4 - fD3 * fD2;
    if (fVC <= 0.0f && fD1 >= 0.0f && fD3 <= 0.0f) {
        const float fV = fD1 / (fD1 - fD3);
        xClosestPoint = xA + xAB * fV;
        return;
    }
    Asura_AVector3 xCP = xP - xC;
    const float fD5 = xAB * xCP;
    const float fD6 = xAC * xCP;
    if (fD6 >= 0.0f && fD5 <= fD6) {
        xClosestPoint = xC;
        return;
    }
    const float fVB = fD5 * fD2 - fD1 * fD6;
    if (fVB <= 0.0f && fD2 >= 0.0f && fD6 <= 0.0f) {
        const float fW = fD2 / (fD2 - fD6);
        xClosestPoint = xA + xAC * fW;
        return;
    }
    const float fVA = fD3 * fD6 - fD5 * fD4;
    if (fVA <= 0.0f && (fD4 - fD3) >= 0.0f && (fD5 - fD6) >= 0.0f) {
        const float fW = (fD4 - fD3) / ((fD4 - fD3) + (fD5 - fD6));
        xClosestPoint = xB + (xC - xB) * fW;
        return;
    }
    const float fDenom = 1.0f / (fVA + fVB + fVC);
    const float fV = fVB * fDenom;
    const float fW = fVC * fDenom;
    xClosestPoint = xA + xAB * fV + xAC * fW;
}

// match: 0x00CC1E00
void FindClosestPointOnTriangle(const Asura_Vector_3 &xP, const Asura_Vector_3 &xA, const Asura_Vector_3 &xB, const Asura_Vector_3 &xC, Asura_Vector_3 &xClosestPoint)
{
    Asura_Vector_3 xAB = xB - xA;
    Asura_Vector_3 xAC = xC - xA;
    Asura_Vector_3 xAP = xP - xA;
    const float fD1 = xAB * xAP;
    const float fD2 = xAC * xAP;
    if (fD1 <= 0.0f && fD2 <= 0.0f) {
        xClosestPoint = xA;
        return;
    }
    Asura_Vector_3 xBP = xP - xB;
    const float fD3 = xAB * xBP;
    const float fD4 = xAC * xBP;
    if (fD3 >= 0.0f && fD4 <= fD3) {
        xClosestPoint = xB;
        return;
    }
    const float fVC = fD1 * fD4 - fD3 * fD2;
    if (fVC <= 0.0f && fD1 >= 0.0f && fD3 <= 0.0f) {
        const float fV = fD1 / (fD1 - fD3);
        xClosestPoint = xA + xAB * fV;
        return;
    }
    Asura_Vector_3 xCP = xP - xC;
    const float fD5 = xAB * xCP;
    const float fD6 = xAC * xCP;
    if (fD6 >= 0.0f && fD5 <= fD6) {
        xClosestPoint = xC;
        return;
    }
    const float fVB = fD5 * fD2 - fD1 * fD6;
    if (fVB <= 0.0f && fD2 >= 0.0f && fD6 <= 0.0f) {
        const float fW = fD2 / (fD2 - fD6);
        xClosestPoint = xA + xAC * fW;
        return;
    }
    const float fVA = fD3 * fD6 - fD5 * fD4;
    if (fVA <= 0.0f && (fD4 - fD3) >= 0.0f && (fD5 - fD6) >= 0.0f) {
        const float fW = (fD4 - fD3) / ((fD4 - fD3) + (fD5 - fD6));
        xClosestPoint = xB + (xC - xB) * fW;
        return;
    }
    const float fDenom = 1.0f / (fVA + fVB + fVC);
    const float fV = fVB * fDenom;
    const float fW = fVC * fDenom;
    xClosestPoint = xA + xAB * fV + xAC * fW;
}









































































// match: 0x00CC2400
void OrientationFromNormal(Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xNormal)
{
    Asura_Vector_3 xForwards(0.0f, 0.0f, 1.0f);
    Asura_Vector_3 xRight(1.0f, 0.0f, 0.0f);
    Asura_Vector_3 xDown = -xNormal;

    ASURA_ASSERTF(Asura_Maths::Abs( 1.0f - xNormal.MagnitudeSquared() ) < 1.0e-3f, "Normal is not normalised, mag sq. is %f", xNormal.MagnitudeSquared());
    const float fDotProduct = xDown * xForwards;
    if (Asura_Maths::Abs(fDotProduct) > 0.707f) {
        xForwards = xRight ^ xDown;
        xForwards.Normalise();
        xRight = xDown ^ xForwards;
    } else {
        xRight = xDown ^ xForwards;
        xRight.Normalise();
        xForwards = xRight ^ xDown;
    }
    xOrientation.e11 = xRight[0u];
    xOrientation.e21 = xRight[1u];
    xOrientation.e31 = xRight[2u];
    xOrientation.e12 = xDown[0u];
    xOrientation.e22 = xDown[1u];
    xOrientation.e32 = xDown[2u];
    xOrientation.e13 = xForwards[0u];
    xOrientation.e23 = xForwards[1u];
    xOrientation.e33 = xForwards[2u];
}









// match: 0x00CC2750
void OrientationFromNormal(Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xNormal, const Asura_Vector_3 &xDirectionHint)
{
    if (xNormal.MagnitudeSquared() < 1.0e-6f) {
        Asura_Maths::OrientationFromDirection(xOrientation, xDirectionHint);
    } else if (xDirectionHint.MagnitudeSquared() < 1.0e-6f) {
        Asura_Maths::OrientationFromNormal(xOrientation, xNormal);
    } else {





        ASURA_ASSERT(Asura_Maths::Abs(1.0f - xNormal.MagnitudeSquared()) < 2.e-4f, "Normal used in Asura_Maths::OrientationFromDirection not normalised");
        Asura_Vector_3 xForwards(xDirectionHint);
        Asura_Vector_3 xDown = -xNormal;
        Asura_Vector_3 xRight;
        xRight = xDown ^ xForwards;
        if (xRight.MagnitudeSquared() < 1.0e-6f) {
            Asura_Maths::OrientationFromDirection(xOrientation, xDirectionHint);
            return;
        }
        xForwards = xRight ^ xDown;
        xForwards.Normalise();
        xRight.Normalise();
        xOrientation.e11 = xRight[0u];
        xOrientation.e21 = xRight[1u];
        xOrientation.e31 = xRight[2u];
        xOrientation.e12 = xDown[0u];
        xOrientation.e22 = xDown[1u];
        xOrientation.e32 = xDown[2u];
        xOrientation.e13 = xForwards[0u];
        xOrientation.e23 = xForwards[1u];
        xOrientation.e33 = xForwards[2u];
    }
}

// match: 0x00CC2A70
void OrientationFromNormalAndDirection(Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xNormal, const Asura_Vector_3 &xDirection)
{
    Asura_Maths::OrientationFromNormal(xOrientation, xNormal, xDirection);
}














// match: 0x00CC2AD0
void OrientationFromDirection(Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xDirection, const Asura_Vector_3 &xNormalHint)
{
    if (xNormalHint.MagnitudeSquared() < 1.0e-6f) {
        Asura_Maths::OrientationFromDirection(xOrientation, xDirection);
    } else if (xDirection.MagnitudeSquared() < 1.0e-6f) {
        Asura_Maths::OrientationFromNormal(xOrientation, xNormalHint);
    } else {





        ASURA_ASSERT(Asura_Maths::Abs(1.0f - xDirection.MagnitudeSquared()) < 2.e-4f, "Direction used in Asura_Maths::OrientationFromDirection not normalised");
        Asura_Vector_3 xForwards(xDirection);
        Asura_Vector_3 xDown = -xNormalHint;
        Asura_Vector_3 xRight;
        xRight = xDown ^ xForwards;
        if (xRight.MagnitudeSquared() < 1.0e-6f) {
            Asura_Maths::OrientationFromDirection(xOrientation, xDirection);
            return;
        }
        xDown = xForwards ^ xRight;
        xDown.Normalise();
        xRight.Normalise();
        xOrientation.e11 = xRight[0u];
        xOrientation.e21 = xRight[1u];
        xOrientation.e31 = xRight[2u];
        xOrientation.e12 = xDown[0u];
        xOrientation.e22 = xDown[1u];
        xOrientation.e32 = xDown[2u];
        xOrientation.e13 = xForwards[0u];
        xOrientation.e23 = xForwards[1u];
        xOrientation.e33 = xForwards[2u];
    }
}

} // namespace Asura_Maths













// match: 0x00CC2DF0
void Asura_Random::Initialise()
{
    int iHigh;
    int iLow;
    Asura_Random::s_xSharedGenerator.GetCurrentState(iLow, iHigh);



    ASURA_ASSERT(iLow != 0 || iHigh != ~0, "random number generator not seeded");
}

// match: 0x00CC2FC0
void Asura_Random::Shutdown()
{
}

// match: 0x00CC2FF0
bool Asura_Matrix_3x3::ApproximatelyEquals(const Asura_Matrix_3x3 &xMat, float fEpsilon) const
{
    return (Asura_Maths::Abs(e11 - xMat.e11) < fEpsilon) &&
           (Asura_Maths::Abs(e12 - xMat.e12) < fEpsilon) &&
           (Asura_Maths::Abs(e13 - xMat.e13) < fEpsilon) &&
           (Asura_Maths::Abs(e21 - xMat.e21) < fEpsilon) &&
           (Asura_Maths::Abs(e22 - xMat.e22) < fEpsilon) &&
           (Asura_Maths::Abs(e23 - xMat.e23) < fEpsilon) &&
           (Asura_Maths::Abs(e31 - xMat.e31) < fEpsilon) &&
           (Asura_Maths::Abs(e32 - xMat.e32) < fEpsilon) &&
           (Asura_Maths::Abs(e33 - xMat.e33) < fEpsilon);
}












































// match: 0x00CC3230
// Asura_Quat::ToRotation
float Asura_Quat::ToRotation(Asura_Vector_3 &xAxis) const
{
    xAxis.x = x;
    xAxis.y = y;
    xAxis.z = z;
    if (xAxis.ApproximatelyEquals(Asura_Maths::ZeroVector3, 1.0e-6f)) {
        xAxis.y = 1.0f;
        return 0.0f;
    } else {
        xAxis.Normalise();
        const float fAngle = 2.0f * Asura_Maths::ArcCosine(w);
        return (fAngle > Asura_Maths::Deg180) ? (fAngle - Asura_Maths::Deg360) : fAngle;
    }
}

// match: 0x00CC3360
// Asura_Quat::ToRotation
float Asura_Quat::ToRotation(Asura_AVector3 &xAxis) const
{
    xAxis.SetX(x);
    xAxis.SetY(y);
    xAxis.SetZ(z);
    if (xAxis.ApproximatelyEquals(Asura_Maths::ZeroAVector3, 1.0e-6f)) {
        xAxis.SetY(1.0f);
        return 0.0f;
    } else {
        xAxis.Normalise();
        const float fAngle = 2.0f * Asura_Maths::ArcCosine(w);
        return (fAngle > Asura_Maths::Deg180) ? (fAngle - Asura_Maths::Deg360) : fAngle;
    }
}
// pdbx: overlap: the first line entry of Asura_Quat::RotationFromAToB is line 538, but line 535 is the first free one
// match: 0x00CC34A0
// Asura_Quat::RotationFromAToB
void Asura_Quat::RotationFromAToB(const Asura_Vector_3 &xA, const Asura_Vector_3 &xB)
{
    const float fDot = xA * xB;
    if (fDot < -0.999f) {
        if (Asura_Maths::Abs(xA.GetY()) > 0.999f) {
            x = -xA.y;
            y = 0.0f;
            z = 0.0f;
            w = 0.0f;
        } else {
            x = xA.z;
            y = 0.0f;
            z = -xA.x;
            w = 0.0f;
        }
    } else {
        Asura_Vector_3 xAxis = xA ^ xB;
        x = xAxis.x;
        y = xAxis.y;
        z = xAxis.z;
        w = fDot + 1.0f;
    }
    Normalise();
}

// match: 0x00CC3690
// Asura_Quat::RotationFromAToB
void Asura_Quat::RotationFromAToB(const Asura_AVector3 &xA, const Asura_AVector3 &xB)
{
    const float fDot = xA * xB;
    if (Asura_Maths::ApproximatelyEquals(fDot, -1.0f, 1.0e-6f)) {
        if (Asura_Maths::Abs(xA.GetY()) > 0.999f) {
            x = -xA.GetY();
            y = 0.0f;
            z = 0.0f;
            w = 0.0f;
        } else {
            x = xA.GetZ();
            y = 0.0f;
            z = -xA.GetX();
            w = 0.0f;
        }
    } else {
        Asura_AVector3 xAxis = xA ^ xB;
        x = xAxis.GetX();
        y = xAxis.GetY();
        z = xAxis.GetZ();
        w = fDot + 1.0f;
    }
    Normalise();
}





// match: 0x00CC3930
// Asura_SphericalHarmonics_Order2_RGB::EvaluateInDirection
void Asura_SphericalHarmonics_Order2_RGB::EvaluateInDirection(const Asura_Vector_3 &xNormal, Asura_RGBA &xValue) const
{
    xValue.m_fR = m_afRedCoefficients[0];
    xValue.m_fR = m_afRedCoefficients[1] * xNormal.x + xValue.m_fR;
    xValue.m_fR = m_afRedCoefficients[2] * xNormal.y + xValue.m_fR;
    xValue.m_fR = m_afRedCoefficients[3] * xNormal.z + xValue.m_fR;
    xValue.m_fR = Asura_Maths::Max<float>(xValue.m_fR, 0.0f);

    xValue.m_fG = m_afGreenCoefficients[0];
    xValue.m_fG = m_afGreenCoefficients[1] * xNormal.x + xValue.m_fG;
    xValue.m_fG = m_afGreenCoefficients[2] * xNormal.y + xValue.m_fG;
    xValue.m_fG = m_afGreenCoefficients[3] * xNormal.z + xValue.m_fG;
    xValue.m_fG = Asura_Maths::Max<float>(xValue.m_fG, 0.0f);

    xValue.m_fB = m_afBlueCoefficients[0];
    xValue.m_fB = m_afBlueCoefficients[1] * xNormal.x + xValue.m_fB;
    xValue.m_fB = m_afBlueCoefficients[2] * xNormal.y + xValue.m_fB;
    xValue.m_fB = m_afBlueCoefficients[3] * xNormal.z + xValue.m_fB;
    xValue.m_fB = Asura_Maths::Max<float>(xValue.m_fB, 0.0f);

    xValue.m_fA = 1.0f;
}
// pdbx: overlap: the first line entry of Asura_SphericalHarmonics_Order2_RGB::operator== is line 672, but line 669 is the first free one
// match: 0x00CC3BC0
// Asura_SphericalHarmonics_Order2_RGB::operator==
bool Asura_SphericalHarmonics_Order2_RGB::operator==(const Asura_SphericalHarmonics_Order2_RGB &xOther) const
{
    return Asura_Mem::Compare(this, &xOther, 48u) == 0;
} // pdbx: the closing brace's line entry is line 674




// match: 0x00CC3C30
// Asura_OBB::GetSupportFeature
unsigned int Asura_OBB::GetSupportFeature(Asura_AVector3 *pxSupportPoints, const Asura_AVector3 &xAxis) const
{
    const float fX = -xAxis * m_xOrientation.GetColumn0();
    const float fY = -xAxis * m_xOrientation.GetColumn1();
    const float fZ = -xAxis * m_xOrientation.GetColumn2();
    Asura_AVector3 xXOffset = m_xOrientation.GetColumn0() * m_xHalfExtents.GetX();
    Asura_AVector3 xYOffset = m_xOrientation.GetColumn1() * m_xHalfExtents.GetY();
    Asura_AVector3 xZOffset = m_xOrientation.GetColumn2() * m_xHalfExtents.GetZ();
    const float fFaceDotThreshold = 0.9999f;
    if (Asura_Maths::Abs(fX) > fFaceDotThreshold) {
        Asura_AVector3 xCentreOfFace = m_xCentre + (xXOffset * Asura_Maths::Sign(fX));
        pxSupportPoints[0] = xCentreOfFace + xYOffset + xZOffset;
        pxSupportPoints[1] = xCentreOfFace + xYOffset - xZOffset;
        pxSupportPoints[2] = xCentreOfFace - xYOffset - xZOffset;
        pxSupportPoints[3] = xCentreOfFace - xYOffset + xZOffset;
        return 4u;
    } else if (Asura_Maths::Abs(fY) > fFaceDotThreshold) {
        Asura_AVector3 xCentreOfFace = m_xCentre + (xYOffset * Asura_Maths::Sign(fY));
        pxSupportPoints[0] = xCentreOfFace + xXOffset + xZOffset;
        pxSupportPoints[1] = xCentreOfFace + xXOffset - xZOffset;
        pxSupportPoints[2] = xCentreOfFace - xXOffset - xZOffset;
        pxSupportPoints[3] = xCentreOfFace - xXOffset + xZOffset;
        return 4u;
    } else if (Asura_Maths::Abs(fZ) > fFaceDotThreshold) {
        Asura_AVector3 xCentreOfFace = m_xCentre + (xZOffset * Asura_Maths::Sign(fZ));
        pxSupportPoints[0] = xCentreOfFace + xYOffset + xXOffset;
        pxSupportPoints[1] = xCentreOfFace + xYOffset - xXOffset;
        pxSupportPoints[2] = xCentreOfFace - xYOffset - xXOffset;
        pxSupportPoints[3] = xCentreOfFace - xYOffset + xXOffset;
        return 4u;
    }
    const float fEdgeDotThreshold = 0.0026f;
    if (Asura_Maths::Abs(fX) < fEdgeDotThreshold) {
        Asura_AVector3 xCentreOfEdge = m_xCentre + (xYOffset * Asura_Maths::Sign(fY)) + (xZOffset * Asura_Maths::Sign(fZ));
        pxSupportPoints[0] = xCentreOfEdge + xXOffset;
        pxSupportPoints[1] = xCentreOfEdge - xXOffset;
        return 2u;
    } else if (Asura_Maths::Abs(fY) < fEdgeDotThreshold) {
        Asura_AVector3 xCentreOfEdge = m_xCentre + (xXOffset * Asura_Maths::Sign(fX)) + (xZOffset * Asura_Maths::Sign(fZ));
        pxSupportPoints[0] = xCentreOfEdge + xYOffset;
        pxSupportPoints[1] = xCentreOfEdge - xYOffset;
        return 2u;
    } else if (Asura_Maths::Abs(fZ) < fEdgeDotThreshold) {
        Asura_AVector3 xCentreOfEdge = m_xCentre + (xYOffset * Asura_Maths::Sign(fY)) + (xXOffset * Asura_Maths::Sign(fX));
        pxSupportPoints[0] = xCentreOfEdge + xZOffset;
        pxSupportPoints[1] = xCentreOfEdge - xZOffset;
        return 2u;
    }
    pxSupportPoints[0] = m_xCentre + (xXOffset * Asura_Maths::Sign(fX)) + (xYOffset * Asura_Maths::Sign(fY)) + (xZOffset * Asura_Maths::Sign(fZ));
    return 1u;
}
// pdbx: overlap: the first line entry of Asura_OBB::IntersectsCylinder is line 770, but line 787 is the first free one
// match: 0x00CC4780
// Asura_OBB::IntersectsCylinder
bool Asura_OBB::IntersectsCylinder(const Asura_Vector_3 &xBottomPosition, const Asura_Vector_3 &xAxis, float fRadius, float fHeight) const
{
    Asura_ConvexHull_Cylinder xCylinder(xBottomPosition, xAxis, fRadius, fHeight);
    Asura_ConvexHull_OBB xOBB(*this);
    return Asura_ConvexHull::Intersects<Asura_ConvexHull_Cylinder,Asura_ConvexHull_OBB>(xCylinder, xOBB);
} // pdbx: the closing brace's line entry is line 775

// pdbx: globals the PDB places in Asura_Maths.obj (their lines are not recorded):
//   0x01936294  const float Pi;
//   0x01A488A4  Asura_IntVector_2 Asura_Maths::ZeroIntVector2;
//   0x01A488AC  Asura_Euler_3 Asura_Maths::ZeroEuler3;
//   0x01A488C0  Asura_AVector3 Asura_Maths::ZeroAVector3;
//   0x01A488D0  Asura_AVector4 Asura_Maths::ZeroAVector4W0;
//   0x01A488E0  Asura_AVector4 Asura_Maths::ZeroAVector4W1;
//   0x01A488F0  Asura_AMatrix3x3 Asura_Maths::IdentityAMatrix3x3;
//   0x01A48920  Asura_AMatrix4x4 Asura_Maths::IdentityAMatrix4x4;
//   0x01A48960  const float Deg360;
//   0x01A48964  const float Deg180;

// pdbx: functions the PDB places in Asura_Maths.obj whose lines are in other files (or that have none):
//   0x018BDB30  Asura_Maths::`dynamic initializer for 'Deg180''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:163
//   0x018BDB80  Asura_Maths::`dynamic initializer for 'Deg360''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:165
//   0x00CC38A0  Asura_Maths::ApproximatelyEquals  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:303
//   0x00CC6680  Asura_Ranrot::Asura_Ranrot  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:426
//   0x00CC66E0  Asura_Ranrot::Initialise  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:432
//   0x00CC2F60  Asura_Ranrot::GetState  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:453
//   0x00CC6620  Asura_RandomGenerator::Asura_RandomGenerator  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:476
//   0x00CC2F00  Asura_RandomGenerator::GetCurrentState  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:505
//   0x00CC4B30  Asura_Matrix_3x3::GetColumn0  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:885
//   0x00CC4BB0  Asura_Matrix_3x3::GetColumn1  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:886
//   0x00CC6390  Asura_IntVector_2::Asura_IntVector_2  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:1813
//   0x00CC6190  Asura_OBB::GetHalfExtents  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:2718
//   0x00CC61D0  Asura_OBB::GetCentre  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:2758
//   0x00CC6210  Asura_OBB::GetOrientation  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:2763
//   0x00CC6250  Asura_Mem::Compare  c:\sourcecode\asura_root\asura\independent\core\memory\asura_mem.h:93
//   0x00CC4C30  Asura_ConvexHull::Intersects<Asura_ConvexHull_Cylinder,Asura_ConvexHull_OBB>  c:\sourcecode\asura_root\asura\independent\physics\asura_convexhull.h:52
//   0x00CC4860  Asura_ConvexHull_OBB::Asura_ConvexHull_OBB  c:\sourcecode\asura_root\asura\independent\physics\asura_convexhull_types.h:91
//   0x00CC5400  Asura_ConvexHull_OBB::GetSupportPoint  c:\sourcecode\asura_root\asura\independent\physics\asura_convexhull_types.h:106
//   0x00CC5610  Asura_ConvexHull_OBB::GetCentre  c:\sourcecode\asura_root\asura\independent\physics\asura_convexhull_types.h:129
//   0x00CC4A60  Asura_ConvexHull_Cylinder::Asura_ConvexHull_Cylinder  c:\sourcecode\asura_root\asura\independent\physics\asura_convexhull_types.h:164
//   0x00CC5670  Asura_ConvexHull_Cylinder::GetSupportPoint  c:\sourcecode\asura_root\asura\independent\physics\asura_convexhull_types.h:167
//   0x00CC5970  Asura_ConvexHull_Cylinder::GetCentre  c:\sourcecode\asura_root\asura\independent\physics\asura_convexhull_types.h:212
//   0x00CC5E40  _mm_asura_hadd3_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:74
//   0x00CC5DC0  _mm_asura_zero_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:92
//   0x00CC5CD0  Asura_AVector3::SetX  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:278
//   0x00CC5D20  Asura_AVector3::SetY  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:279
//   0x00CC5D70  Asura_AVector3::SetZ  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:280
//   0x00CC60D0  Asura_AVector3::GetElement  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:283
//   0x00CC63E0  Asura_AMatrix3x3::Asura_AMatrix3x3  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:833
//   0x00CC6120  Asura_AMatrix3x3::GetColumn  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:872
//   0x00CC6050  Asura_AMatrix3x3::GetElement  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:878
//   0x00CC5F40  Asura_AMatrix3x3::ToMat3  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:891
//   0x00CC6500  Asura_AMatrix4x4::Asura_AMatrix4x4  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:2009
//   0x00CC6320  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00CC59D0  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:68
//   0x00CC5A30  Asura_Maths::Sign  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:85
//   0x00CC5AA0  Asura_Maths::ArcCosine  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:208
//   0x00CC5C30  Asura_Maths::Sqrt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:249
//   0x00CC5B80  Asura_Maths::AngleToRange  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:341
//   0x00CC5B00  Asura_Maths::RadiansToZeroMinimumRange  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:360
//   0x00CC62C0  Asura_Mem::Platform_Compare  c:\sourcecode\asura_root\asura\pc\core\memory\asura_platform_mem.h:32
