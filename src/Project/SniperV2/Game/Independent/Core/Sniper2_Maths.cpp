#include "Core/Sniper2_Maths.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_LOS.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Camera/Asura_Camera.h"
#include "Rendering/Asura_Viewport.h"

using namespace Asura_Maths;























// match: 0x01501810
// Sniper2_Maths::ForceMajorAxisPositive
bool Sniper2_Maths::ForceMajorAxisPositive(const Asura_AVector3 &xInput, Asura_AVector3 &xOutput)
{
    float fSign;

    if (Asura_Maths::Abs(xInput.GetX()) > Asura_Maths::Abs(xInput.GetY())) {
        fSign = (Asura_Maths::Abs(xInput.GetX()) > Asura_Maths::Abs(xInput.GetZ()))
            ? Asura_Maths::Sign(xInput.GetX())
            : Asura_Maths::Sign(xInput.GetZ());
    } else {
        fSign = (Asura_Maths::Abs(xInput.GetY()) > Asura_Maths::Abs(xInput.GetZ()))
            ? Asura_Maths::Sign(xInput.GetY())
            : Asura_Maths::Sign(xInput.GetZ());
    }

    xOutput = xInput * fSign;
    return fSign < 0.0f;
}









// match: 0x01501A40
// Sniper2_Maths::ExtractTurnFrom
void Sniper2_Maths::ExtractTurnFrom(const Asura_Matrix_3x3 &xOrientation, Asura_Matrix_3x3 &xResult)
{
    Asura_Euler_3 xEuler;
    xEuler.FromMatrix(xOrientation);
    xEuler.x = 0.0f;
    xEuler.ToMatrix(xResult);
}

// match: 0x01501AF0
// Sniper2_Maths::ExtractTiltFrom
void Sniper2_Maths::ExtractTiltFrom(const Asura_Matrix_3x3 &xOrientation, Asura_Matrix_3x3 &xResult)
{
    Asura_Euler_3 xEuler;
    xEuler.FromMatrix(xOrientation);
    xEuler.y = 0.0f;
    xEuler.ToMatrix(xResult);
}

// match: 0x01501BA0
// Sniper2_Maths::LOSEverything
float Sniper2_Maths::LOSEverything(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xNonNormalisedDirection, float fMaximumDistance, unsigned int uGuidToIgnore)
{
    Asura_Vector_3 xDirection(xNonNormalisedDirection);
    xDirection.Normalise();
    Asura_LOS_InputData xInputData(xStart, xDirection, uGuidToIgnore, fMaximumDistance);
    const Asura_LOS_OutputData *pxOutputData = Asura_LOS::TestAgainstEverything(&xInputData);
    return pxOutputData->m_fDistanceToIntersection;
}

// match: 0x01501C90
// Sniper2_Maths::LOSEnvironment
float Sniper2_Maths::LOSEnvironment(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xNonNormalisedDirection, float fMaximumDistance)
{
    Asura_Vector_3 xDirection(xNonNormalisedDirection);
    xDirection.Normalise();
    Asura_LOS_InputData xInputData(xStart, xDirection, Asura_LOS::uNO_ENTITY, fMaximumDistance);
    const Asura_LOS_OutputData *pxOutputData = Asura_LOS::TestAgainstEnvironment(&xInputData);
    return pxOutputData->m_fDistanceToIntersection;
}

// match: 0x01501D80
// Sniper2_Maths::MirrorYZ
void Sniper2_Maths::MirrorYZ(const Asura_Vector_3 &xInput, Asura_Vector_3 &xOutput)
{
    xOutput.x = -xInput.x;
    xOutput.y = xInput.y;
    xOutput.z = xInput.z;
}

// match: 0x01501DF0
// Sniper2_Maths::MirrorYZ
void Sniper2_Maths::MirrorYZ(const Asura_Euler_3 &xInput, Asura_Euler_3 &xOutput)
{
    xOutput.x = xInput.x;
    xOutput.y = -xInput.y;
    xOutput.z = xInput.z;
}

// match: 0x01501E60
// Sniper2_Maths::TurnLinearlyTowards
void Sniper2_Maths::TurnLinearlyTowards(Asura_Euler_3 &xCurrent, const Asura_Euler_3 &xTarget, float fAngularVelocity)
{
    float fTargetTurn = xTarget[1];
    float fCurrentTurn = xCurrent[1];
    if (fTargetTurn - fCurrentTurn > Deg180) {
        fCurrentTurn += Deg360;
    }
    if (fTargetTurn - fCurrentTurn < -Deg180) {
        fCurrentTurn -= Deg360;
    }
    xCurrent[1] = fCurrentTurn;
    float fStep = Asura_Timers::GetGameTimeSlice() * fAngularVelocity;
    if (xCurrent[1] + fStep < xTarget[1]) {
        xCurrent[1] += fStep;
    } else if (xCurrent[1] - fStep > xTarget[1]) {
        xCurrent[1] -= fStep;
    } else {
        xCurrent[1] = xTarget[1];
    }
    xCurrent[1] = Asura_Maths::RadiansToZeroCentredRange(xCurrent[1]);
}
// match: 0x015020F0
void Sniper2_Maths::TurnExponentiallyTowards(Asura_Euler_3 &xCurrent, const Asura_Euler_3 &xTarget, float fInitialAngularVelocity) {
    float fTargetTurn = xTarget[1];
    float fCurrentTurn = xCurrent[1];
    if (fTargetTurn - fCurrentTurn > Deg180) {
        fCurrentTurn += Deg360;
    }
    if (fTargetTurn - fCurrentTurn < -Deg180) {
        fCurrentTurn -= Deg360;
    }
    xCurrent[1] = fCurrentTurn;
    xCurrent += (xTarget - xCurrent) * Asura_Maths::Min<float>(Asura_Timers::GetGameTimeSlice() * fInitialAngularVelocity, 1.0f);
    xCurrent[1] = Asura_Maths::RadiansToZeroCentredRange(xCurrent[1]);
}
// match: 0x01502290
// Sniper2_Maths::LinearlyTowards
void Sniper2_Maths::LinearlyTowards(float &fCurrent, const float fTarget, const float fSpeed)
{
    float fStep = Asura_Timers::GetGameTimeSlice() * fSpeed;
    if (fTarget > fCurrent + fStep) {
        fCurrent += fStep;
    } else if (fCurrent - fStep > fTarget) {
        fCurrent -= fStep;
    } else {
        fCurrent = fTarget;
    }
}





// match: 0x01502360
// Sniper2_Maths::ExponentiallyTowards
void Sniper2_Maths::ExponentiallyTowards(float &fCurrent, const float fTarget, const float fInitialSpeed)
{
    fCurrent += (fTarget - fCurrent) * Asura_Maths::Min<float>(Asura_Timers::GetGameTimeSlice() * fInitialSpeed, 1.0f);
}
// match: 0x01502410
// Sniper2_Maths::RayOffsetFromPoint
void Sniper2_Maths::RayOffsetFromPoint(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, const Asura_Vector_3 &xPoint, Asura_Vector_3 &xOffset)
{
    ASURA_ASSERT(Asura_Maths::Abs( xRayDirection.MagnitudeSquared() - 1.0f ) < 1.0e-4f, "Direction should be normalised");
    Asura_Vector_3 xDisplacement = xPoint - xRayOrigin;
    xOffset = (xRayDirection * (xDisplacement * xRayDirection)) - xDisplacement;
}



// match: 0x01502570
// Sniper2_Maths::DrawLine
void Sniper2_Maths::DrawLine(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xNonNormalisedDirection, float fLength, unsigned int uColour)
{
    Asura_Vector_3 xDirection(xNonNormalisedDirection);
    xDirection.Normalise();
    Asura_DebugLineRender::AddLine(xStart, xStart + xDirection * fLength, uColour);
}

// match: 0x01502650
// Sniper2_Maths::CreateLine
void Sniper2_Maths::CreateLine(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xNonNormalisedDirection, float fLength, unsigned int uColour, float fDuration, float fFadeDuration)
{
    Asura_Vector_3 xDirection(xNonNormalisedDirection);
    xDirection.Normalise();
    Asura_DebugLineRender_LineSet *pxLineSet = Asura_DebugLineRender::CreateTimedLineSet(1, fDuration, fFadeDuration);
    pxLineSet->AddLine(xStart, xStart + xDirection * fLength, uColour);
}

// match: 0x01502750
// Sniper2_Maths::CreateArrow
void Sniper2_Maths::CreateArrow(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xEnd, unsigned int uColour, float fDuration, float fFadeDuration)
{
    Asura_DebugLineRender_LineSet *pxLineSet = Asura_DebugLineRender::CreateTimedLineSet(1, fDuration, fFadeDuration);
    float fDistance = (xStart - xEnd).Magnitude();
    pxLineSet->AddLine(xStart, xEnd, uColour);
    pxLineSet->AddLine(xStart + Asura_Vector_3(fDistance * 0.1f, -fDistance * 0.1f, 0.0f), xEnd, uColour);
}
// match: 0x01502870
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Sniper2_Maths::RayIntersectsOBB
bool Sniper2_Maths::RayIntersectsOBB(const Asura_AVector3 &xRayOrigin, const Asura_AVector3 &xRayDirection, const Asura_OBB &xOBB, float *pfDistance, Asura_AVector3 *pxHitPosition, bool *pbInside, Asura_AVector3 *pxNormal)
{
    float fRadius = Asura_Maths::Sqrt(xOBB.GetHalfExtents() * xOBB.GetHalfExtents());

    if (Asura_Maths::RayIntersectsSphere(Asura_Vector_3(xRayOrigin), Asura_Vector_3(xRayDirection), Asura_Vector_3(xOBB.GetCentre()), fRadius, NULL, false)) {
        Asura_AVector3 xOSOrigin = xRayOrigin;
        Asura_AVector3 xOSDirection = xRayDirection;
        Asura_AMatrix3x3 xMat = xOBB.GetOrientation();
        xMat.Transpose();

        xOSOrigin -= xOBB.GetCentre();
        xOSOrigin = xOSOrigin * xMat;
        xOSDirection = xOSDirection * xMat;

        Asura_Bounding_Box xBB;
        xBB.MinX = -xOBB.GetHalfExtentX();
        xBB.MaxX = xOBB.GetHalfExtentX();
        xBB.MinY = -xOBB.GetHalfExtentY();
        xBB.MaxY = xOBB.GetHalfExtentY();
        xBB.MinZ = -xOBB.GetHalfExtentZ();
        xBB.MaxZ = xOBB.GetHalfExtentZ();

        Asura_Vector_3 xHitPosition3;
        Asura_Vector_3 xHitNormal3;

        if (Asura_Maths::RayIntersectsBoundingBox(
                Asura_Vector_3(xOSOrigin),
                Asura_Vector_3(xOSDirection),
                xBB,
                pfDistance,
                pxHitPosition ? &xHitPosition3 : NULL,
                pbInside,
                pxNormal ? &xHitNormal3 : NULL)) {
            if (pxHitPosition != NULL) {
                *pxHitPosition = Asura_AVector3(xHitPosition3);
                *pxHitPosition = *pxHitPosition * xOBB.GetOrientation();
                *pxHitPosition += xOBB.GetCentre();
            }
            if (pxNormal != NULL) {
                *pxNormal = Asura_AVector3(xHitNormal3);
                *pxNormal = *pxNormal * xOBB.GetOrientation();
            }
            return true;
        }
    }
    return false;
}

// match: 0x01502CA0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Sniper2_Maths::RayIntersectsOBB_AllowInside
bool Sniper2_Maths::RayIntersectsOBB_AllowInside(const Asura_AVector3 &xRayOrigin, const Asura_AVector3 &xRayDirection, const Asura_OBB &xOBB, float *pfDistance, Asura_AVector3 *pxHitPosition, bool *pbInside, Asura_AVector3 *pxNormal)
{
    float fRadius = Asura_Maths::Sqrt(xOBB.GetHalfExtents() * xOBB.GetHalfExtents());

    if (Asura_Maths::RayIntersectsSphere(Asura_Vector_3(xRayOrigin), Asura_Vector_3(xRayDirection), Asura_Vector_3(xOBB.GetCentre()), fRadius, NULL, false)) {
        Asura_AVector3 xOSOrigin = xRayOrigin;
        Asura_AVector3 xOSDirection = xRayDirection;
        Asura_AMatrix3x3 xMat = xOBB.GetOrientation();
        xMat.Transpose();

        xOSOrigin -= xOBB.GetCentre();
        xOSOrigin = xOSOrigin * xMat;
        xOSDirection = xOSDirection * xMat;

        Asura_Bounding_Box xBB;
        xBB.MinX = -xOBB.GetHalfExtentX();
        xBB.MaxX = xOBB.GetHalfExtentX();
        xBB.MinY = -xOBB.GetHalfExtentY();
        xBB.MaxY = xOBB.GetHalfExtentY();
        xBB.MinZ = -xOBB.GetHalfExtentZ();
        xBB.MaxZ = xOBB.GetHalfExtentZ();

        Asura_Vector_3 xHitPosition3;
        Asura_Vector_3 xHitNormal3;

        if (Asura_Maths::RayIntersectsBoundingBox_AllowInside(
                Asura_Vector_3(xOSOrigin),
                Asura_Vector_3(xOSDirection),
                xBB,
                pfDistance,
                pxHitPosition ? &xHitPosition3 : NULL,
                pbInside,
                pxNormal ? &xHitNormal3 : NULL)) {
            if (pxHitPosition != NULL) {
                *pxHitPosition = Asura_AVector3(xHitPosition3);
                *pxHitPosition = *pxHitPosition * xOBB.GetOrientation();
                *pxHitPosition += xOBB.GetCentre();
            }
            if (pxNormal != NULL) {
                *pxNormal = Asura_AVector3(xHitNormal3);
                *pxNormal = *pxNormal * xOBB.GetOrientation();
            }
            return true;
        }
    }
    return false;
}

// match: 0x015030D0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Sniper2_Maths::PointInOBB
bool Sniper2_Maths::PointInOBB(const Asura_Vector_3 &xPosition, const Asura_OBB &xOBB)
{
    Asura_AVector3 xOSPosition(xPosition);
    Asura_AMatrix3x3 xMat = xOBB.GetOrientation();
    xMat.Transpose();

    xOSPosition -= xOBB.GetCentre();
    xOSPosition = xOSPosition * xMat;

    Asura_Bounding_Box xBB;
    xBB.MinX = -xOBB.GetHalfExtentX();
    xBB.MaxX = xOBB.GetHalfExtentX();
    xBB.MinY = -xOBB.GetHalfExtentY();
    xBB.MaxY = xOBB.GetHalfExtentY();
    xBB.MinZ = -xOBB.GetHalfExtentZ();
    xBB.MaxZ = xOBB.GetHalfExtentZ();

    return xBB.Contains(Asura_Vector_3(xOSPosition));
}
// match: 0x01503270
// Sniper2_Maths::IsAngleInRange
bool Sniper2_Maths::IsAngleInRange(float fAngle, float fACWBound, float fCWBound, float *pfLerpParametric)
{
    fAngle = Asura_Maths::RadiansToZeroMinimumRange(fAngle);
    fACWBound = Asura_Maths::RadiansToZeroMinimumRange(fACWBound);
    fCWBound = Asura_Maths::RadiansToZeroMinimumRange(fCWBound);

    if (fACWBound >= fCWBound) {
        if (fAngle >= fACWBound) {
            fCWBound += 2.0f * Pi;
        } else {
            fAngle += 2.0f * Pi;
            fCWBound += 2.0f * Pi;
        }
    }

    if (pfLerpParametric != NULL) {
        *pfLerpParametric = (fAngle - fACWBound) / (fCWBound - fACWBound);
    }

    return (fAngle >= fACWBound && fAngle <= fCWBound);
}


// match: 0x015033E0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Sniper2_Maths::FindClosestPointOnEdge
void Sniper2_Maths::FindClosestPointOnEdge(const Asura_AVector3 &xPoint, const Asura_AVector3 &xV0, const Asura_AVector3 &xV1, Asura_AVector3 &xClosestPointOnEdge)
{
    Asura_AVector3 xEdgeDirection = xV1 - xV0;
    float fEdgeLength = xEdgeDirection.NormaliseReturningMagnitude();
    float fDistanceAlongEgde = Asura_Maths::ClampToRange<float>((xPoint - xV0) * xEdgeDirection, 0.0f, fEdgeLength);
    xClosestPointOnEdge = xV0 + xEdgeDirection * fDistanceAlongEgde;
}










// match: 0x01503550
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Sniper2_Maths::OffsetDirectionInCone
Asura_Vector_3 Sniper2_Maths::OffsetDirectionInCone(const Asura_Vector_3 &xOriginalDirection, const Asura_Vector_2 &xNewDirection, const float fMaxTheta)
{
    Asura_Vector_3 xDirection(xOriginalDirection);
    xDirection.Normalise();

    if (fMaxTheta < 0.0f) {
        return xDirection;
    }
    float fAbsX = Asura_Maths::Abs(xDirection.x);
    float fAbsY = Asura_Maths::Abs(xDirection.y);
    float fAbsZ = Asura_Maths::Abs(xDirection.z);

    Asura_Vector_3 xNormal;
    if (fAbsX > fAbsY) {
        if (fAbsY > fAbsZ) {
            xNormal.x = xDirection.y;
            xNormal.y = -xDirection.x;
            xNormal.z = 0.0f;
        } else {
            xNormal.x = -xDirection.z;
            xNormal.y = 0.0f;
            xNormal.z = xDirection.x;
        }
    } else {
        if (fAbsX > fAbsZ) {
            xNormal.x = xDirection.y;
            xNormal.y = -xDirection.x;
            xNormal.z = 0.0f;
        } else {
            xNormal.x = 0.0f;
            xNormal.y = xDirection.z;
            xNormal.z = -xDirection.y;
        }
    }

    xNormal.Normalise();
    Asura_Vector_3 xNormal2 = xDirection ^ xNormal;

    float fScale = Asura_Maths::Cosine(fMaxTheta);
    if (fScale > 1.0f) {
        fScale = 1.0f;
    } else if (fScale < -1.0f) {
        fScale = -1.0f;
    }

    xDirection += ((xNormal * xNewDirection.x) + (xNormal2 * xNewDirection.y)) * (Asura_Maths::Sqrt(1.0f - fScale * fScale) * fScale);
    xDirection.Normalise();

    return xDirection;
}






















// match: 0x015038D0
// Sniper2_Maths::CalculateProjectileDirection
bool Sniper2_Maths::CalculateProjectileDirection(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xEnd, float fGravity, float fSpeed, Asura_Vector_3 &xVelocity1, Asura_Vector_3 &xVelocity2)
{
    Asura_Vector_3 xDelta = xEnd - xStart;
    float fHight = xDelta.y;
    xDelta.y = 0.0f;
    float fDist = xDelta.Normalise();

    float fA = fGravity * fGravity;
    float fB = -(4.0f * fHight * fGravity + 4.0f * fSpeed * fSpeed);
    float fC = 4.0f * fDist * fDist + 4.0f * fHight * fHight;

    if (fB * fB - 4.0f * fA * fC < 0.0f && Asura_Maths::Abs(fA) > 1.0e-4f) {
        return false;
    }

    float fTimeSq1 = (-fB + Asura_Maths::Sqrt(fB * fB - 4.0f * fA * fC)) / (2.0f * fA);
    float fTimeSq2 = (-fB - Asura_Maths::Sqrt(fB * fB - 4.0f * fA * fC)) / (2.0f * fA);
    float fAngle1;
    float fAngle2;

    if (fTimeSq1 < 0.0f && fTimeSq2 < 0.0f) {
        return false;
    } else if (fTimeSq1 < 0.0f) {
        float fTime = Asura_Maths::Sqrt(fTimeSq2);
        fAngle2 = Asura_Maths::ArcSine((2.0f * fHight - fGravity * fTime * fTime) / (2.0f * fSpeed * fTime));
        fAngle1 = fAngle2;
    } else if (fTimeSq2 < 0.0f) {
        float fTime = Asura_Maths::Sqrt(fTimeSq1);
        fAngle2 = Asura_Maths::ArcSine((2.0f * fHight - fGravity * fTime * fTime) / (2.0f * fSpeed * fTime));
        fAngle1 = fAngle2;
    } else {
        float fTime1 = Asura_Maths::Sqrt(Asura_Maths::Min<float>(fTimeSq1, fTimeSq2));
        float fTime2 = Asura_Maths::Sqrt(Asura_Maths::Max<float>(fTimeSq1, fTimeSq2));
        fAngle1 = Asura_Maths::ArcSine((2.0f * fHight - fGravity * fTime1 * fTime1) / (2.0f * fSpeed * fTime1));
        fAngle2 = Asura_Maths::ArcSine((2.0f * fHight - fGravity * fTime2 * fTime2) / (2.0f * fSpeed * fTime2));
    }

    Asura_Vector_3 xUp(0.0f, 1.0f, 0.0f);
    Asura_Vector_3 xRotateAxis = xDelta ^ xUp;
    Asura_Quat xRotate;
    xRotate.FromRotation(fAngle1, xRotateAxis);
    xVelocity1 = xRotate.RotateVector(xDelta) * fSpeed;
    xRotate.FromRotation(fAngle2, xRotateAxis);
    xVelocity2 = xRotate.RotateVector(xDelta) * fSpeed;

    return true;
}








// match: 0x01503F60
// Sniper2_Maths::NormaliseGuaranteed
float Sniper2_Maths::NormaliseGuaranteed(Asura_Vector_3 &xVector)
{
    float fMag = xVector.Normalise();
    if (fMag == 0.0f) {
        xVector = Asura_Vector_3(0.0f, 0.0f, 1.0f);
        return 1.0f;
    }
    return fMag;
}



// match: 0x01504000
// Sniper2_Maths::GetClosestPointOnLine
float Sniper2_Maths::GetClosestPointOnLine(const Asura_Vector_3 &xPos1, const Asura_Vector_3 &xPos2, const Asura_Vector_3 &xTarget)
{
    if (xPos1.ApproximatelyEquals(xPos2, 1.0e-6f)) {
        return 0.0f;
    }
    return ((xTarget.GetX() - xPos1.GetX()) * (xPos2.GetX() - xPos1.GetX())
          + (xTarget.GetY() - xPos1.GetY()) * (xPos2.GetY() - xPos1.GetY())
          + (xTarget.GetZ() - xPos1.GetZ()) * (xPos2.GetZ() - xPos1.GetZ()))
         / (xPos2 - xPos1).MagnitudeSquared();
}





// match: 0x015041C0
// Sniper2_Maths::GetPositionFromLineAndParameter
void Sniper2_Maths::GetPositionFromLineAndParameter(const Asura_Vector_3 &xPos1, const Asura_Vector_3 &xPos2, const float fParam, Asura_Vector_3 &xOut)
{
    xOut = xPos1 + (xPos2 - xPos1) * fParam;
}
// match: 0x01504250
// Sniper2_Maths::RotateAround2DPoint
void Sniper2_Maths::RotateAround2DPoint(const Asura_Vector_2 &xPivotPoint, Asura_Vector_2 &xPoint, float fRadians)
{
    float fCosine = Asura_Maths::Cosine(fRadians);
    float fSine = Asura_Maths::Sine(fRadians);
    xPoint.x -= xPivotPoint.x;
    xPoint.y -= xPivotPoint.y;
    float fNewX = xPoint.x * fCosine - xPoint.y * fSine;
    float fNewY = xPoint.x * fSine + xPoint.y * fCosine;
    xPoint.x = fNewX + xPivotPoint.x;
    xPoint.y = fNewY + xPivotPoint.y;
}





// match: 0x01504380
// Sniper2_Maths::FindAngleBetweenTwoPoints
float Sniper2_Maths::FindAngleBetweenTwoPoints(const Asura_Vector_2 &xFirst, const Asura_Vector_2 &xSecond)
{
    const float fDot = xFirst.x * xSecond.x + xFirst.y * xSecond.y;
    const float fMagSq = (xFirst.x * xFirst.x + xFirst.y * xFirst.y) * (xSecond.x * xSecond.x + xSecond.y * xSecond.y);
    float fAngle = 0.0f;

    if (fMagSq > 0.0f) {
        fAngle = Asura_Maths::ArcCosine(Asura_Maths::ClampToRange<float>(fDot / Asura_Maths::Sqrt(fMagSq), -1.0f, 1.0f));
        if (xFirst.x * xSecond.y > xFirst.y * xSecond.x) {
            fAngle = Pi * 2.0f - fAngle;
        }
    }

    return fAngle;
}
















// match: 0x01504550
// Sniper2_Maths::ProjectWorldSpaceCoordinatesToScreenSpace
void Sniper2_Maths::ProjectWorldSpaceCoordinatesToScreenSpace(Asura_Vector_3 &xWorldPosition)
{
    Asura_Vector_3 xForwardVector;
    Asura_Camera::GetForwardVector(xForwardVector, false);
    const float fDistanceFromViewportPlane = xForwardVector * (xWorldPosition - *Asura_Camera::GetPosition());

    if (fDistanceFromViewportPlane > 0.0f) {
        Asura_Camera::ProjectWorldCoordsToScreenSpace(xWorldPosition, true);
    } else {
        xForwardVector.x = fDistanceFromViewportPlane * 2.0f * xForwardVector.x;
        xForwardVector.y = fDistanceFromViewportPlane * 2.0f * xForwardVector.y;
        xForwardVector.z = fDistanceFromViewportPlane * 2.0f * xForwardVector.z;
        xWorldPosition -= xForwardVector;
        Asura_Camera::ProjectWorldCoordsToScreenSpace(xWorldPosition, true);
        xWorldPosition.z = -xWorldPosition.z;
    }
}










// match: 0x015046D0
// Sniper2_Maths::ProjectToScreenEdge
void Sniper2_Maths::ProjectToScreenEdge(Asura_Vector_3 &xPosition, const float &fRotation)
{
    float fHalfViewportWidth = (float)Asura_Viewport::GetWidth() * 0.5f;
    float fHalfViewportHeight = (float)Asura_Viewport::GetHeight() * 0.5f;
    float fTopLeftAngle = Sniper2_Maths::FindAngleBetweenTwoPoints(Asura_Vector_2(0.0f, -1.0f), Asura_Vector_2(fHalfViewportWidth, -fHalfViewportHeight));
    float fBottomLeftAngle = Sniper2_Maths::FindAngleBetweenTwoPoints(Asura_Vector_2(0.0f, -1.0f), Asura_Vector_2(fHalfViewportWidth, fHalfViewportHeight));
    float fTopRightAngle = Sniper2_Maths::FindAngleBetweenTwoPoints(Asura_Vector_2(0.0f, -1.0f), Asura_Vector_2(-fHalfViewportWidth, -fHalfViewportHeight));
    float fBottomRightAngle = Sniper2_Maths::FindAngleBetweenTwoPoints(Asura_Vector_2(0.0f, -1.0f), Asura_Vector_2(-fHalfViewportWidth, fHalfViewportHeight));

    if (fRotation > fTopLeftAngle || fRotation < fTopRightAngle) {
        const float fY = -fHalfViewportHeight;
        xPosition.x *= fY;
        if (xPosition.y != 0.0f) {
            xPosition.x /= xPosition.y;
        }
        xPosition.y = fY;
    } else if (fRotation < fBottomRightAngle) {
        const float fX = -fHalfViewportWidth;
        xPosition.y *= fX;
        if (xPosition.x != 0.0f) {
            xPosition.y /= xPosition.x;
        }
        xPosition.x = fX;
    } else if (fRotation < fBottomLeftAngle) {
        const float fY = fHalfViewportHeight;
        xPosition.x *= fY;
        if (xPosition.y != 0.0f) {
            xPosition.x /= xPosition.y;
        }
        xPosition.y = fY;
    } else {
        const float fX = fHalfViewportWidth;
        xPosition.y *= fX;
        if (xPosition.x != 0.0f) {
            xPosition.y /= xPosition.x;
        }
        xPosition.x = fX;
    }
}
