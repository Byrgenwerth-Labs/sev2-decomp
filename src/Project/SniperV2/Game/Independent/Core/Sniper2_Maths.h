#pragma once

class Asura_AVector3;
class Asura_Euler_3;
class Asura_Matrix_3x3;
class Asura_OBB;
class Asura_Vector_2;
class Asura_Vector_3;

// guess: Sniper2_Maths: out-of-line functions in Sniper2_Maths.cpp (29)
// pdbx: 0xF36B, 1 bytes
class Sniper2_Maths {
public:
    static bool ForceMajorAxisPositive(const Asura_AVector3 &xInput, Asura_AVector3 &xOutput);
    static void ExtractTurnFrom(const Asura_Matrix_3x3 &xOrientation, Asura_Matrix_3x3 &xResult);
    static void ExtractTiltFrom(const Asura_Matrix_3x3 &xOrientation, Asura_Matrix_3x3 &xResult);
    static float LOSEverything(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xNonNormalisedDirection, float fMaximumDistance, unsigned int uGuidToIgnore);
    static float LOSEnvironment(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xNonNormalisedDirection, float fMaximumDistance);
    static void MirrorYZ(const Asura_Vector_3 &xInput, Asura_Vector_3 &xOutput);
    static void MirrorYZ(const Asura_Euler_3 &xInput, Asura_Euler_3 &xOutput);
    static void TurnLinearlyTowards(Asura_Euler_3 &xCurrent, const Asura_Euler_3 &xTarget, float fAngularVelocity);
    static void TurnExponentiallyTowards(Asura_Euler_3 &xCurrent, const Asura_Euler_3 &xTarget, float fInitialAngularVelocity);
    static void LinearlyTowards(float &fCurrent, const float fTarget, const float fSpeed);
    static void ExponentiallyTowards(float &fCurrent, const float fTarget, const float fInitialSpeed);
    static void RayOffsetFromPoint(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, const Asura_Vector_3 &xPoint, Asura_Vector_3 &xOffset);
    static bool RayIntersectsOBB(const Asura_AVector3 &xRayOrigin, const Asura_AVector3 &xRayDirection, const Asura_OBB &xOBB, float *pfDistance, Asura_AVector3 *pxHitPosition, bool *pbInside, Asura_AVector3 *pxNormal);
    static bool RayIntersectsOBB_AllowInside(const Asura_AVector3 &xRayOrigin, const Asura_AVector3 &xRayDirection, const Asura_OBB &xOBB, float *pfDistance, Asura_AVector3 *pxHitPosition, bool *pbInside, Asura_AVector3 *pxNormal);
    static bool PointInOBB(const Asura_Vector_3 &xPosition, const Asura_OBB &xOBB);
    static bool IsAngleInRange(float fAngle, float fACWBound, float fCWBound, float *pfLerpParametric);
    static void FindClosestPointOnEdge(const Asura_AVector3 &xPoint, const Asura_AVector3 &xV0, const Asura_AVector3 &xV1, Asura_AVector3 &xClosestPointOnEdge);
    static Asura_Vector_3 OffsetDirectionInCone(const Asura_Vector_3 &xOriginalDirection, const Asura_Vector_2 &xNewDirection, const float fMaxTheta);
    static bool CalculateProjectileDirection(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xEnd, float fGravity, float fSpeed, Asura_Vector_3 &xVelocity1, Asura_Vector_3 &xVelocity2);
    static float NormaliseGuaranteed(Asura_Vector_3 &xVector);
    static float GetClosestPointOnLine(const Asura_Vector_3 &xPos1, const Asura_Vector_3 &xPos2, const Asura_Vector_3 &xTarget);
    static void GetPositionFromLineAndParameter(const Asura_Vector_3 &xPos1, const Asura_Vector_3 &xPos2, const float fParam, Asura_Vector_3 &xOut);
    static void RotateAround2DPoint(const Asura_Vector_2 &xPivotPoint, Asura_Vector_2 &xPoint, float fRadians);
    static float FindAngleBetweenTwoPoints(const Asura_Vector_2 &xFirst, const Asura_Vector_2 &xSecond);
    static void ProjectWorldSpaceCoordinatesToScreenSpace(Asura_Vector_3 &xWorldPosition);
    static void ProjectToScreenEdge(Asura_Vector_3 &xPosition, const float &fRotation);
    static void DrawLine(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xNonNormalisedDirection, float fLength, unsigned int uColour);
    static void CreateLine(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xNonNormalisedDirection, float fLength, unsigned int uColour, float fDuration, float fFadeDuration);
    static void CreateArrow(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xEnd, unsigned int uColour, float fDuration, float fFadeDuration);
};
