#include "Asura_Volume_Sphere.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Rendering/Asura_Primitive_Render.h"





















// data: 0x019B8C80
const unsigned int Asura_Volume_Sphere::s_uCHUNKVERSION = 0;


// match: 0x013ADAF0
Asura_Volume_Sphere::Asura_Volume_Sphere()
{
    m_fRadius = 1.0f;

    m_xOrient.Identity();
}
// match: 0x013ADD40
Asura_Volume_Sphere::~Asura_Volume_Sphere()
{

}
// match: 0x013ADDA0
void Asura_Volume_Sphere::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{



    unsigned int uVersion;
    xStream >> uVersion;
    ASURA_ASSERT(uVersion == s_uCHUNKVERSION, "Unknown chunk version loading Asura_Volume_Sphere");
    if (uVersion != s_uCHUNKVERSION) { return; }


    xStream >> m_xPosition;
    xStream >> m_fRadius;
    xStream >> m_xOrient;
}
// match: 0x013ADEE0
void Asura_Volume_Sphere::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    xStream << s_uCHUNKVERSION;


    xStream << m_xPosition;
    xStream << m_fRadius;
    xStream << m_xOrient;
}
// match: 0x013ADF70
bool Asura_Volume_Sphere::Contains(const Asura_Vector_3 &xPosition) const
{
    float fRadiusSqr = m_fRadius * m_fRadius;
    float fToSqr = (m_xPosition - xPosition).MagnitudeSquared();

    if (fToSqr < fRadiusSqr) {

        return true;
    }
    else {

        return false;
    }
}
// match: 0x013AE020
bool Asura_Volume_Sphere::Overlaps(const Asura_Bounding_Box &xBB) const
{
    float fMinDistSquared = 0.0f;

    if (m_xPosition.x < xBB.MinX) {

        float fDiff = m_xPosition.x - xBB.MinX;
        fMinDistSquared += fDiff * fDiff;
    }
    else if (m_xPosition.x > xBB.MaxX) {

        float fDiff = m_xPosition.x - xBB.MaxX;
        fMinDistSquared += fDiff * fDiff;
    }

    if (m_xPosition.y < xBB.MinY) {

        float fDiff = m_xPosition.y - xBB.MinY;
        fMinDistSquared += fDiff * fDiff;
    }
    else if (m_xPosition.y > xBB.MaxY) {

        float fDiff = m_xPosition.y - xBB.MaxY;
        fMinDistSquared += fDiff * fDiff;
    }

    if (m_xPosition.z < xBB.MinZ) {

        float fDiff = m_xPosition.z - xBB.MinZ;
        fMinDistSquared += fDiff * fDiff;
    }
    else if (m_xPosition.z > xBB.MaxZ) {

        float fDiff = m_xPosition.z - xBB.MaxZ;
        fMinDistSquared += fDiff * fDiff;
    }

    return fMinDistSquared <= m_fRadius * m_fRadius;

}
// match: 0x013AE260
bool Asura_Volume_Sphere::IntersectsOBB(const Asura_OBB &xOBB) const
{
    return xOBB.IntersectsSphere(Asura_AVector3(m_xPosition), m_fRadius);
}
// match: 0x013AE2E0
bool Asura_Volume_Sphere::ReduceSphereRadius(const Asura_Vector_3 &xCentre, float &fRadius) const
{
    Asura_Vector_3 xSeparation = m_xPosition - xCentre;
    const float fDistance = xSeparation.Magnitude();
    const bool bOverlaps = fDistance < m_fRadius + fRadius;
    if (bOverlaps) {

        fRadius = Asura_Maths::ClampToRange(fDistance - m_fRadius, 0.0f, fRadius);
    }
    return bOverlaps;
}


// match: 0x013AE430
bool Asura_Volume_Sphere::RayIntersects(const Asura_Vector_3 &xRayOrigin,
                                        const Asura_Vector_3 &xRayDirection,
                                        float *pfDistance,
                                        Asura_Vector_3 *pxHitPosition,
                                        bool *pbInside,
                                        Asura_Vector_3 *pxNormal) const
{
    float fIntersectionDistance = 0.0f;



    const bool bIntersects = Asura_Maths::RayIntersectsSphere(xRayOrigin, xRayDirection, m_xPosition,
                                                              m_fRadius, &fIntersectionDistance, false);
    if (bIntersects) {

        if (pfDistance) {

            *pfDistance = fIntersectionDistance;
        }
        if (pbInside) {

            *pbInside = fIntersectionDistance == 0.0f;
        }
        if (pxHitPosition || pxNormal) {

            Asura_Vector_3 xHitPosition = xRayOrigin + xRayDirection * fIntersectionDistance;
            if (pxHitPosition) {

                *pxHitPosition = xHitPosition;
            }
            if (pxNormal) {

                Asura_Vector_3 xNormal = xHitPosition - m_xPosition;
                if (xNormal.Normalise() == 0.0f) {

                    xNormal = -xRayDirection;
                }
                *pxNormal = xNormal;
            }
        }
    }

    return bIntersects;
}
// match: 0x013AE670
Asura_Volume *Asura_Volume_Sphere::Duplicate() const
{
    Asura_Volume_Sphere *pxNew = new Asura_Volume_Sphere;
    pxNew->Copy(this);
    return pxNew;
}
// match: 0x013AE730
void Asura_Volume_Sphere::Copy(const Asura_Volume_Sphere *pxFrom)
{
    m_xPosition = pxFrom->m_xPosition;
    m_fRadius = pxFrom->m_fRadius;
    m_xOrient = pxFrom->m_xOrient;
}
// match: 0x013AE7D0
void Asura_Volume_Sphere::GetAABB(Asura_Bounding_Box &xBB) const
{
    xBB.Zero();
    xBB.Grow(m_fRadius);
    xBB.Displace(m_xPosition);
}

// match: 0x013AE850
void Asura_Volume_Sphere::AddToLineSet(const unsigned int uARGB, Asura_DebugLineRender_LineSet &xLineSet) const
{
    xLineSet.AddSphere(m_xPosition, m_fRadius, uARGB, 16, 8);
}
// match: 0x013AE8C0
void Asura_Volume_Sphere::DebugRender(const unsigned int uARGB)
{
    Asura_Primitive_Render::DrawSphereWorld(m_xPosition, m_fRadius, uARGB, 16, 8);
}









// match: 0x013AE930
void Asura_Volume_Sphere::RotateAbout(const Asura_Vector_3 &xCentre, const Asura_Matrix_3x3 &xOri)
{
    Asura_Matrix_3x3 xCur;
    m_xOrient.ToMatrix(xCur);
    xCur = xOri * xCur;
    m_xOrient.FromMatrix(xCur);

    m_xPosition -= xCentre;
    m_xPosition = m_xPosition * xOri;
    m_xPosition += xCentre;
}
// match: 0x013AEA50
void Asura_Volume_Sphere::MoveVolume(const Asura_Quat &xRotate, const Asura_Vector_3 &xOffset)
{
    if (xRotate.w == 1.0f) {

        m_xPosition += xOffset;
    }
    else {

        m_xPosition = xOffset + xRotate.RotateVector(m_xPosition);
        m_xOrient = xRotate * m_xOrient;
        m_xOrient.Normalise();
    }
}

// match: 0x013AEB60
void Asura_Volume_Sphere::Contract(const float fDistance)
{
    m_fRadius -= fDistance;
    m_fRadius = Asura_Maths::Max(0.0f, m_fRadius);
}

// match: 0x013AEC00
float Asura_Volume_Sphere::GetDistanceToPoint(const Asura_Vector_3 &xPoint) const
{
    float fDist = (xPoint - m_xPosition).Magnitude();
    fDist -= m_fRadius;

    return Asura_Maths::Abs(fDist);
}
