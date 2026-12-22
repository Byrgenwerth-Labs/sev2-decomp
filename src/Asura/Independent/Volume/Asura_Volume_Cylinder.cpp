#include "Volume/Asura_Volume_Cylinder.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Physics/Asura_ConvexHull.h"
#include "Physics/Asura_ConvexHull_Types.h"
#include "Rendering/Asura_Primitive_Render.h"






















// data: 0x019B8B5C
const unsigned int Asura_Volume_Cylinder::s_uCHUNKVERSION = 0;


// match: 0x013AAEE0
Asura_Volume_Cylinder::Asura_Volume_Cylinder()
{
    m_fRadius = 1.0f;
    m_fHeight = 1.0f;

    m_xPosition.Zero();
    m_xOrient.Identity();
}


// match: 0x013AB150
Asura_Volume_Cylinder::Asura_Volume_Cylinder(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation,
                                             const float fRadius, const float fHeight)
    : m_xOrient(xOrientation),
      m_xPosition(xPosition),
      m_fRadius(fRadius),
      m_fHeight(fHeight)
{
}
// match: 0x013AB210
Asura_Volume_Cylinder::~Asura_Volume_Cylinder()
{

}
// match: 0x013AB270
void Asura_Volume_Cylinder::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;



    xStream >> uVersion;
    ASURA_ASSERT(uVersion == s_uCHUNKVERSION, "Unknown chunk version loading Asura_Volume_Cylinder");
    if (uVersion != s_uCHUNKVERSION) return;


    xStream >> m_xPosition;
    xStream >> m_fRadius;
    xStream >> m_fHeight;
    xStream >> m_xOrient;
}
// match: 0x013AB3C0
void Asura_Volume_Cylinder::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    xStream << s_uCHUNKVERSION;


    xStream << m_xPosition;
    xStream << m_fRadius;
    xStream << m_fHeight;
    xStream << m_xOrient;
}
// match: 0x013AB470
bool Asura_Volume_Cylinder::Contains(const Asura_Vector_3 &xPosition) const
{

    if (m_xOrient.w == 1.0f) {


        if (xPosition.y > m_xPosition.y) return false;
        if (xPosition.y < m_xPosition.y - m_fHeight) return false;

        const float fRadiusSqr = m_fRadius * m_fRadius;
        Asura_Vector_3 xToSqr = m_xPosition - xPosition;
        xToSqr.y = 0.0f;
        const float fToSqr = xToSqr.MagnitudeSquared();

        if (fToSqr < fRadiusSqr) {

            return true;

        } else {

            return false;
        }

    } else {



        Asura_Vector_3 xRelative = xPosition - m_xPosition;


        Asura_Quat xOrientInverse = m_xOrient;
        xOrientInverse.Invert();
        xRelative = xOrientInverse.RotateVector(xRelative);

        Asura_Vector_3 xLoc = xRelative + m_xPosition;


        if (xLoc.y > m_xPosition.y) return false;
        if (xLoc.y < m_xPosition.y - m_fHeight) return false;

        const float fRadiusSqr = m_fRadius * m_fRadius;
        Asura_Vector_3 xToSqr = m_xPosition - xLoc;
        xToSqr.y = 0.0f;
        const float fToSqr = xToSqr.MagnitudeSquared();

        if (fToSqr < fRadiusSqr) {

            return true;

        } else {

            return false;
        }
    }
}
// match: 0x013AB770
bool Asura_Volume_Cylinder::Overlaps(const Asura_Bounding_Box &xAABB) const
{
    Asura_Matrix_3x3 xCylinderOrient;
    m_xOrient.ToMatrix(xCylinderOrient);
    Asura_ConvexHull_Cylinder xCylinderHull(m_xPosition, -xCylinderOrient.GetColumn1(), m_fRadius, m_fHeight);

    Asura_ConvexHull_AABB xAABBHull(xAABB);

    return Asura_ConvexHull::Intersects(xCylinderHull, xAABBHull);
}
// match: 0x013AB9B0
bool Asura_Volume_Cylinder::IntersectsOBB(const Asura_OBB &xOBB) const
{
    Asura_Matrix_3x3 xCylinderOrient;
    m_xOrient.ToMatrix(xCylinderOrient);

    return xOBB.IntersectsCylinder(m_xPosition, -xCylinderOrient.GetColumn1(), m_fRadius, m_fHeight);
}
// match: 0x013ABAB0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Volume_Cylinder::ReduceSphereRadius(const Asura_Vector_3 &xCentre, float &fRadius) const
{
    Asura_Vector_3 xAxis(0.0f, -1.0f, 0.0f);

    if (m_xOrient.w != 1.0f) {

        Asura_Matrix_3x3 xMatrix;
        m_xOrient.ToMatrix(xMatrix);

        xAxis = xMatrix.GetColumn1();
        xAxis *= -1.0f;
    }

    Asura_Vector_3 xCentreBase = xCentre - m_xPosition;
    float fLambda = xCentreBase * xAxis;


    fLambda = Asura_Maths::ClampToRange(fLambda, 0.0f, m_fHeight);

    Asura_Vector_3 xPoint = m_xPosition + xAxis * fLambda;
    Asura_Vector_3 xPointToCentre = xCentre - xPoint;
    const float fDistance = xPointToCentre.Magnitude();
    const bool bOverlaps = fDistance < fRadius + m_fRadius;
    if (bOverlaps) {

        fRadius = Asura_Maths::ClampToRange(fDistance - m_fRadius, 0.0f, fRadius);
    }
    return bOverlaps;
}





// match: 0x013ABDC0
bool Asura_Volume_Cylinder::RayIntersects(const Asura_Vector_3 &xRayOrigin,
    const Asura_Vector_3 &xRayDirection, float *pfDistance, Asura_Vector_3 *pxHitPosition,
    bool *pbInside, Asura_Vector_3 *pxNormal) const
{
    Asura_Vector_3 xCylinderVector(0.0f, -m_fHeight, 0.0f);

    if (m_xOrient.w != 1.0f) {

        Asura_Matrix_3x3 xMatrix;
        m_xOrient.ToMatrix(xMatrix);

        xCylinderVector = xMatrix.GetColumn1();
        xCylinderVector *= -m_fHeight;
    }

    float fIntersectionDistance = 0.0f;
    int iHitFace = 0;



    const bool bIntersects = Asura_Maths::RayIntersectsCylinder(
        xRayOrigin, xRayDirection, m_xPosition, xCylinderVector, m_fRadius,
        &fIntersectionDistance, &iHitFace);
    if (bIntersects) {

        if (pfDistance) {

            *pfDistance = fIntersectionDistance;
        }

        if (pxHitPosition || pxNormal) {

            Asura_Vector_3 xHitPosition = xRayOrigin + xRayDirection * fIntersectionDistance;
            if (pxHitPosition) {

                *pxHitPosition = xHitPosition;
            }

            if (pxNormal) {

                switch (iHitFace) {

                default:
                    ASURA_ASSERTF(0, "Invalid hit face (%d)", iHitFace);

                case -1:

                    *pxNormal = -xCylinderVector;
                    break;

                case 1:

                    *pxNormal = xCylinderVector;
                    break;

                case 0: {

                    Asura_Vector_3 xBaseToHit = xHitPosition - m_xPosition;
                    xCylinderVector.Normalise();
                    const float fDistAlongAxis = xBaseToHit * xCylinderVector;

                    Asura_Vector_3 xNormal = xBaseToHit - xCylinderVector * fDistAlongAxis;
                    *pxNormal = xNormal;
                    break;
                }
                }

                pxNormal->Normalise();
            }
        }

        if (pbInside) {

            *pbInside = (fIntersectionDistance == 0.0f);
            if (pxNormal && *pbInside) {

                *pxNormal = -xRayDirection;
            }
        }
    }

    return bIntersects;
}
// match: 0x013AC2A0
Asura_Volume *Asura_Volume_Cylinder::Duplicate() const
{
    Asura_Volume_Cylinder *pxNew = new Asura_Volume_Cylinder;
    pxNew->Copy(this);
    return pxNew;
}
// match: 0x013AC360
void Asura_Volume_Cylinder::Copy(const Asura_Volume_Cylinder *pxFrom)
{
    m_xPosition = pxFrom->m_xPosition;
    m_fRadius = pxFrom->m_fRadius;
    m_fHeight = pxFrom->m_fHeight;
    m_xOrient = pxFrom->m_xOrient;
}
// match: 0x013AC410
void Asura_Volume_Cylinder::GetAABB(Asura_Bounding_Box &xBB) const
{
    Asura_Bounding_Box xOBB;

    xOBB.MinX = -m_fRadius;
    xOBB.MaxX = m_fRadius;
    xOBB.MinY = -m_fHeight;
    xOBB.MaxY = 0.0f;
    xOBB.MinZ = -m_fRadius;
    xOBB.MaxZ = m_fRadius;

    Asura_Matrix_3x3 xOrient;
    m_xOrient.ToMatrix(xOrient);
    xBB.FromOBB(xOBB, xOrient, false);

    xBB.Displace(m_xPosition);
}

// match: 0x013AC570
void Asura_Volume_Cylinder::AddToLineSet(const unsigned int uARGB, Asura_DebugLineRender_LineSet &xLineSet) const
{
    xLineSet.AddCylinder(m_xPosition, m_xOrient, m_fRadius, -m_fHeight, uARGB, 8);
}
// match: 0x013AC610
void Asura_Volume_Cylinder::DebugRender(const unsigned int uARGB)
{
    Asura_Primitive_Render::DrawCylinderWorld(m_xPosition, m_xOrient, -m_fHeight, m_fRadius, 8, uARGB);
}









// match: 0x013AC780
void Asura_Volume_Cylinder::RotateAbout(const Asura_Vector_3 &xCentre, const Asura_Matrix_3x3 &xOri)
{
    Asura_Matrix_3x3 xCur;
    m_xOrient.ToMatrix(xCur);
    xCur = xOri * xCur;
    m_xOrient.FromMatrix(xCur);

    m_xPosition -= xCentre;
    m_xPosition = m_xPosition * xOri;
    m_xPosition += xCentre;
}

// match: 0x013AC8A0
void Asura_Volume_Cylinder::MoveVolume(const Asura_Quat &xRotate, const Asura_Vector_3 &xOffset) {
    if (xRotate.w == 1.0f) {

        m_xPosition += xOffset;

    } else {

        m_xPosition = xOffset + xRotate.RotateVector(m_xPosition);
        m_xOrient = xRotate * m_xOrient;
        m_xOrient.Normalise();
    }
}

// match: 0x013AC9B0
void Asura_Volume_Cylinder::Contract(const float fDistance) {
    m_fRadius -= fDistance * 2.0f;
    m_fHeight -= fDistance;


    m_xPosition.y -= fDistance * 0.5f;

    m_fRadius = Asura_Maths::Max(0.0f, m_fRadius);
    m_fHeight = Asura_Maths::Max(0.0f, m_fHeight);
}

// match: 0x013ACAE0
float Asura_Volume_Cylinder::GetDistanceToPoint(const Asura_Vector_3 &xPoint) const
{

    Asura_Vector_3 xRelative = xPoint - m_xPosition;


    Asura_Quat xOrientInverse = m_xOrient;
    xOrientInverse.Invert();
    xRelative = xOrientInverse.RotateVector(xRelative);





    float fEndDiscY = 0.0f;

    if (xRelative.y < -m_fHeight * 0.5f) {



        fEndDiscY = -m_fHeight;
    }

    float fNorm = Asura_Maths::InvSqrt(xRelative.x * xRelative.x + xRelative.z * xRelative.z) * m_fRadius;

    Asura_Vector_3 xLine1;
    Asura_Vector_3 xLine2;

    xLine1 = xRelative;
    xLine1.x *= fNorm;
    xLine1.y = fEndDiscY;
    xLine1.z *= fNorm;

    xLine2.x = 0.0f;
    xLine2.y = fEndDiscY;
    xLine2.z = 0.0f;

    Asura_Vector_3 xNearest;
    Asura_Maths::GetNearestPointOnLineSegment(xLine1, xLine2, xRelative, xNearest);

    const float fToEnd = (xNearest - xRelative).Magnitude();





    xLine2 = xLine1;


    if (xLine2.y == 0.0f) {

        xLine2.y = -m_fHeight;

    } else {

        xLine2.y = 0.0f;
    }

    Asura_Maths::GetNearestPointOnLineSegment(xLine1, xLine2, xRelative, xNearest);

    const float fToCylinder = (xNearest - xRelative).Magnitude();



    return Asura_Maths::Min(fToEnd, fToCylinder);
}
