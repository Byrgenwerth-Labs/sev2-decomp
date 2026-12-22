#include "Attractors/Asura_Attractor_Compiled.h"
















// match: 0x013B28E0
bool Asura_Attractor_Compiled::Contains(const Asura_Vector_3 &xPos, float fEndAdjustment, float fRadiusOverride) const
{
    const Asura_Vector_3 &xNode1 = m_axNodes[0].GetPosition();
    const Asura_Vector_3 &xNode2 = m_axNodes[1].GetPosition();


    Asura_Vector_3 xAxis = xNode2 - xNode1;
    const float fAxisLength = xAxis.Normalise();
    ASURA_ASSERTF(fAxisLength > 0.0001f, "Ridiculously short attractor? (ID: %i)", GetID());


    Asura_Vector_3 xNode1ToPos = xPos - xNode1;
    const float fAxisDistance = xNode1ToPos * xAxis;
    if (fAxisDistance < -fEndAdjustment || fAxisDistance > fAxisLength + fEndAdjustment) {

        return false;
    }


    const float fRadius = fRadiusOverride > 0.0f ? fRadiusOverride : GetRadius();
    const float fRadiusSquared = fRadius * fRadius;
    Asura_Vector_3 xClosestPointOnAxis = xNode1 + xAxis * fAxisDistance;
    Asura_Vector_3 xPerpendicularDir = xPos - xClosestPointOnAxis;
    if (xPerpendicularDir.MagnitudeSquared() > fRadiusSquared) {

        return false;
    }


    return true;
}




// match: 0x013B2C90
void Asura_Attractor_Compiled::GetRelativePosition(const Asura_Vector_3 &xPos, float fEndAdjustment,
    float *pfDistanceAlongAxis, Asura_Vector_3 *pxClosestPointOnAxis, float *pfDistanceFromAxis,
    Asura_Vector_3 *pxVectorFromAxis, bool bClampClosestPosToEnds) const
{
    const Asura_Vector_3 &xNode1 = m_axNodes[0].GetPosition();
    const Asura_Vector_3 &xNode2 = m_axNodes[1].GetPosition();


    Asura_Vector_3 xAxis = xNode2 - xNode1;
    const float fAxisLength = xAxis.Normalise();

    ASURA_ASSERTF(fAxisLength > 0.0001f, "Ridiculously short attractor? (ID: %i)", GetID());

    Asura_Vector_3 xNode1ToPos = xPos - xNode1;
    const float fUnclampedAxisDistance = xNode1ToPos * xAxis;
    const float fOutputAxisDistance = bClampClosestPosToEnds ? Asura_Maths::ClampToRange(fUnclampedAxisDistance, -fEndAdjustment, fAxisLength + fEndAdjustment) : fUnclampedAxisDistance;
    Asura_Vector_3 xClosestPointOnAxis = xNode1 + xAxis * fOutputAxisDistance;
    Asura_Vector_3 xPerpendicularDir = xPos - xClosestPointOnAxis;




    if (pfDistanceAlongAxis) {

        *pfDistanceAlongAxis = fOutputAxisDistance;
    }
    if (pxClosestPointOnAxis) {

        *pxClosestPointOnAxis = xClosestPointOnAxis;
    }
    if (pfDistanceFromAxis) {

        *pfDistanceFromAxis = xPerpendicularDir.Magnitude();
    }
    if (pxVectorFromAxis) {

        *pxVectorFromAxis = xPerpendicularDir;
    }
}
// match: 0x013B2FE0
float Asura_Attractor_Compiled::GetAxisLength() const
{
    const Asura_Vector_3 &xNode1 = m_axNodes[0].GetPosition();
    const Asura_Vector_3 &xNode2 = m_axNodes[1].GetPosition();
    Asura_Vector_3 xAxis = xNode2 - xNode1;
    return xAxis.Magnitude();
}
// match: 0x013B30A0
void Asura_Attractor_Compiled::GetAxisDirection(Asura_Vector_3 &xDirection) const
{
    const Asura_Vector_3 &xNode1 = m_axNodes[0].GetPosition();
    const Asura_Vector_3 &xNode2 = m_axNodes[1].GetPosition();
    Asura_Vector_3 xAxis = xNode2 - xNode1;
    xDirection = xAxis;
    xDirection.Normalise();
}
// match: 0x013B3170
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Attractor_Compiled::LOSTest(const Asura_Vector_3 &xPos, const Asura_Vector_3 &xDir, float fDistance) const {

    const float fRadius = GetRadius();
    if (fRadius <= 0.0f) { return false; }
    const float fRadiusSquared = fRadius * fRadius;


    const Asura_Vector_3 &xNode1 = m_axNodes[0].GetPosition();
    const Asura_Vector_3 &xNode2 = m_axNodes[1].GetPosition();


    Asura_Vector_3 xAxis = xNode2 - xNode1;
    float fMag = xAxis.Magnitude();
    if (fMag < 0.0001f) { return false; }
    xAxis /= fMag;


    Asura_Vector_3 xCentre = (xNode1 + xNode2) * 0.5f;
    float fIntersectionDist;
    if (!Asura_Maths::RayIntersectsSphere(xPos, xDir, xCentre, fRadius + fMag, &fIntersectionDist, false)) { return false; }
    if (fIntersectionDist > fDistance) { return false; }


    if (Asura_Maths::RayIntersectsSphere(xPos, xDir, xNode1, fRadius, &fIntersectionDist, false)) {

        if (fIntersectionDist <= fDistance) { return true; }
    }
    if (Asura_Maths::RayIntersectsSphere(xPos, xDir, xNode2, fRadius, &fIntersectionDist, false)) {

        if (fIntersectionDist <= fDistance) { return true; }
    }




    Asura_Vector_3 xPerp = xAxis ^ xDir;
    Asura_Vector_3 xAxisPerp = xAxis ^ xPerp;
    fMag = xAxisPerp.Magnitude();

    if (fMag > 0.0001f) {

        xAxisPerp /= fMag;


        fIntersectionDist = ((xNode1 - xPos) * xAxisPerp) / (xDir * xAxisPerp);

        if (fIntersectionDist >= 0.0f && fIntersectionDist <= fDistance) {


            Asura_Vector_3 xIntersection = xPos + xDir * fIntersectionDist;
            Asura_Vector_3 xOffset = xIntersection - xNode1;
            xOffset -= xAxis * (xOffset * xAxis);
            if (xOffset.MagnitudeSquared() <= fRadiusSquared) {


                float fDot1 = (xIntersection - xNode1) * xAxis;
                float fDot2 = (xNode2 - xIntersection) * xAxis;
                if (fDot1 * fDot2 >= 0.0f) { return true; }
            }
        }
    }


    {
        const Asura_Vector_3 &xIntersection = xPos;
        Asura_Vector_3 xPerpOffset = xIntersection - xNode1;
        xPerpOffset -= xAxis * (xPerpOffset * xAxis);
        if (xPerpOffset.MagnitudeSquared() <= fRadiusSquared) {

            float fDot1 = (xIntersection - xNode1) * xAxis;
            float fDot2 = (xNode2 - xIntersection) * xAxis;
            if (fDot1 * fDot2 >= 0.0f) { return true; }
        }
    }

    {
        Asura_Vector_3 xIntersection = xPos + xDir * fDistance;
        Asura_Vector_3 xPerpOffset = xIntersection - xNode1;
        xPerpOffset -= xAxis * (xPerpOffset * xAxis);
        if (xPerpOffset.MagnitudeSquared() <= fRadiusSquared) {

            float fDot1 = (xIntersection - xNode1) * xAxis;
            float fDot2 = (xNode2 - xIntersection) * xAxis;
            if (fDot1 * fDot2 >= 0.0f) { return true; }
        }
    }


    return false;
}
// match: 0x013B3900
bool Asura_Attractor_Compiled::CouldIntersect(const Asura_Bounding_Box &xBB) const
{
    Asura_Bounding_Box xAttractorBB;

    xAttractorBB.Reset();
    xAttractorBB.Set(m_axNodes[0].GetPosition());
    xAttractorBB.Set(m_axNodes[1].GetPosition());
    xAttractorBB.Grow(GetRadius());
    return xAttractorBB.Intersects(xBB);
}
