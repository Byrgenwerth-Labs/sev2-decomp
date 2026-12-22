#include "Volume/Asura_Volume_Cuboid.h"
#include "Core/Asura_OrientedVolume.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Rendering/Asura_Primitive_Render.h"




















// data: 0x019B89D8
const unsigned int Asura_Volume_Cuboid::s_uCHUNKVERSION = 0;


// match: 0x013A89D0
Asura_Volume_Cuboid::Asura_Volume_Cuboid()
{
    m_xBox.Zero();
    m_xBox.Grow(1.5f);
    m_xOrient.Identity();
}

// match: 0x013A8CD0
Asura_Volume_Cuboid::Asura_Volume_Cuboid(const Asura_Bounding_Box &xBox, const Asura_Quat &xOrient)
    : m_xOrient(xOrient), m_xBox(xBox)
{
}

// match: 0x013A8D90
Asura_Volume_Cuboid::~Asura_Volume_Cuboid()
{

}

// match: 0x013A8DF0
void Asura_Volume_Cuboid::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{



    unsigned int uVersion;
    xStream >> uVersion;
    ASURA_ASSERT(uVersion == s_uCHUNKVERSION, "Unknown chunk version loading Asura_Volume_Cuboid");
    if (uVersion != s_uCHUNKVERSION) {
        return;
    }
    xStream >> m_xBox;
    xStream >> m_xOrient;
}
// match: 0x013A8F10
void Asura_Volume_Cuboid::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    xStream << s_uCHUNKVERSION;


    xStream << m_xBox;
    xStream << m_xOrient;
}
// match: 0x013A8F90
bool Asura_Volume_Cuboid::Contains(const Asura_Vector_3 &xPosition) const
{

    if (m_xOrient.w == 1.0f) {


        return m_xBox.Contains(xPosition);

    } else {


        Asura_Vector_3 xCentre = m_xBox.CalculateCentre();
        Asura_Vector_3 xRelative = xPosition - xCentre;


        Asura_Quat xOrientInverse = m_xOrient;
        xOrientInverse.Invert();
        xRelative = xOrientInverse.RotateVector(xRelative);

        return m_xBox.Contains(xRelative + xCentre);
    }
}
// match: 0x013A9130
bool Asura_Volume_Cuboid::IntersectsOBB(const Asura_OBB &xOBB) const
{
    Asura_AMatrix3x3 xAOrient;
    m_xOrient.ToMatrix(xAOrient);
    Asura_OBB xVolumeOBB(m_xBox);
    xVolumeOBB.SetOrientation(xAOrient);
    return xVolumeOBB.Intersects(xOBB);
}
// match: 0x013A9230
bool Asura_Volume_Cuboid::Overlaps(const Asura_Bounding_Box &xBB) const
{
    return Asura_OrientedVolume::Overlaps(m_xOrient, m_xBox, xBB);
}
// match: 0x013A92D0
bool Asura_Volume_Cuboid::ReduceSphereRadius(const Asura_Vector_3 &xCentre, float &fRadius) const
{
    bool bOverlaps = false;


    if (m_xOrient.w == 1.0f) {


        bOverlaps = m_xBox.IntersectsSphere(xCentre, fRadius);
        if (bOverlaps) {

            const float fDistanceSq = m_xBox.GetSqdMinDistFromPoint(xCentre);
            const float fDistance = Asura_Maths::Sqrt(fDistanceSq);
            fRadius = Asura_Maths::ClampToRange(fDistance, 0.0f, fRadius);
        }

    } else {


        Asura_Vector_3 xBoxCentre = m_xBox.CalculateCentre();
        Asura_Vector_3 xRelative = xCentre - xBoxCentre;


        Asura_Quat xOrientInverse = m_xOrient;
        xOrientInverse.Invert();
        xRelative = xOrientInverse.RotateVector(xRelative);

        bOverlaps = m_xBox.IntersectsSphere(xRelative + xBoxCentre, fRadius);
        if (bOverlaps) {

            const float fDistanceSq = m_xBox.GetSqdMinDistFromPoint(xRelative + xBoxCentre);
            const float fDistance = Asura_Maths::Sqrt(fDistanceSq);
            fRadius = Asura_Maths::ClampToRange(fDistance, 0.0f, fRadius);
        }
    }

    return bOverlaps;
}


// match: 0x013A95C0
bool Asura_Volume_Cuboid::RayIntersects(const Asura_Vector_3 &xRayOrigin,
                                        const Asura_Vector_3 &xRayDirection,
                                        float *pfDistance,
                                        Asura_Vector_3 *pxHitPosition,
                                        bool *pbInside,
                                        Asura_Vector_3 *pxNormal) const
{
    if (m_xOrient.w == 1.0f) {

        return Asura_Maths::RayIntersectsBoundingBox(xRayOrigin, xRayDirection, m_xBox, pfDistance, pxHitPosition, pbInside, pxNormal);
    }


    Asura_Vector_3 xBoxCentre = m_xBox.CalculateCentre();
    Asura_Vector_3 xRelativeOrigin = xRayOrigin - xBoxCentre;


    Asura_Quat xOrientInverse = m_xOrient;
    xOrientInverse.Invert();
    xRelativeOrigin = xOrientInverse.RotateVector(xRelativeOrigin);
    xRelativeOrigin += xBoxCentre;

    Asura_Vector_3 xRelativeDirection = xRayDirection;
    xRelativeDirection = xOrientInverse.RotateVector(xRelativeDirection);



    const bool bIntersects = Asura_Maths::RayIntersectsBoundingBox(xRelativeOrigin, xRelativeDirection,
        m_xBox, pfDistance, pxHitPosition, pbInside, pxNormal);
    if (bIntersects) {

        if (pxHitPosition) {

            *pxHitPosition -= xBoxCentre;
            *pxHitPosition = m_xOrient.RotateVector(*pxHitPosition);
            *pxHitPosition += xBoxCentre;
        }
        if (pxNormal) {

            *pxNormal = m_xOrient.RotateVector(*pxNormal);
        }
    }
    return bIntersects;
}
// match: 0x013A9880
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
float Asura_Volume_Cuboid::GetSqdMinDistFromPoint(const Asura_Vector_3 &xPosition) const {
    if (m_xOrient.w == 1.0f) {

        return m_xBox.GetSqdMinDistFromPoint(xPosition);

    } else {


        Asura_Vector_3 xCentre = m_xBox.CalculateCentre();
        Asura_Vector_3 xRelative = xPosition - xCentre;


        Asura_Quat xOrientInverse = m_xOrient;
        xOrientInverse.Invert();
        xRelative = xOrientInverse.RotateVector(xRelative);

        return m_xBox.GetSqdMinDistFromPoint(xRelative + xCentre);
    }
}
// match: 0x013A9A20
void Asura_Volume_Cuboid::CalcMinVectorIntoVolume(const Asura_Vector_3 &xPosition, Asura_Vector_3 &xVector) const
{
    if (m_xOrient.w == 1.0f) {

        m_xBox.CalcMinVectorIntoBox(xPosition, xVector);

    } else {


        Asura_Vector_3 xCentre = m_xBox.CalculateCentre();
        Asura_Vector_3 xRelative = xPosition - xCentre;


        Asura_Quat xOrientInverse = m_xOrient;
        xOrientInverse.Invert();
        xRelative = xOrientInverse.RotateVector(xRelative);

        m_xBox.CalcMinVectorIntoBox(xRelative + xCentre, xVector);


        xVector = m_xOrient.RotateVector(xVector);
    }
}
// match: 0x013A9BF0
Asura_Volume *Asura_Volume_Cuboid::Duplicate() const
{
    Asura_Volume_Cuboid *pxNew = new Asura_Volume_Cuboid;
    pxNew->Copy(this);
    return pxNew;
}
// match: 0x013A9CB0
void Asura_Volume_Cuboid::Copy(const Asura_Volume_Cuboid *pxFrom)
{
    m_xBox = pxFrom->m_xBox;
    m_xOrient = pxFrom->m_xOrient;
}
// match: 0x013A9D50
void Asura_Volume_Cuboid::GetAABB(Asura_Bounding_Box &xBB) const
{

    Asura_Vector_3 xCentre = m_xBox.CalculateCentre();
    Asura_Bounding_Box xCentredBB = m_xBox;
    xCentredBB.Displace(-xCentre);

    Asura_Matrix_3x3 xOrient;
    m_xOrient.ToMatrix(xOrient);
    xBB.FromOBB(xCentredBB, xOrient, false);

    xBB.Displace(xCentre);
}

// match: 0x013A9EB0
void Asura_Volume_Cuboid::AddToLineSet(const unsigned int uARGB, Asura_DebugLineRender_LineSet &xLineSet) const
{
    Asura_Bounding_Box xRecentredBB = m_xBox;
    Asura_Vector_3 xCentre = xRecentredBB.CalculateCentre();
    xRecentredBB.Displace(-xCentre);

    xLineSet.AddBoundingBox(xRecentredBB, xCentre, m_xOrient, uARGB);
}
// match: 0x013AA0B0
void Asura_Volume_Cuboid::DebugRender(const unsigned int uARGB)
{
    Asura_Bounding_Box xRecentredBB = m_xBox;
    Asura_Vector_3 xCentre = xRecentredBB.CalculateCentre();
    xRecentredBB.Displace(-xCentre);

    Asura_Primitive_Render::DrawBoundingBoxWorld(xRecentredBB, xCentre, m_xOrient, uARGB);
}













// match: 0x013AA1E0
void Asura_Volume_Cuboid::RotateAbout(const Asura_Vector_3 &xCentre, const Asura_Matrix_3x3 &xOri)
{
    Asura_Matrix_3x3 xCur;
    m_xOrient.ToMatrix(xCur);
    xCur = xOri * xCur;
    m_xOrient.FromMatrix(xCur);

    Asura_Vector_3 xOldCentre = m_xBox.CalculateCentre();
    Asura_Vector_3 xPos = xOldCentre - xCentre;
    xPos = xPos * xOri;
    xPos += xCentre;

    Asura_Vector_3 xDisp = xPos - xOldCentre;
    m_xBox.Displace(xDisp);

}
// match: 0x013AA380
void Asura_Volume_Cuboid::MoveVolume(const Asura_Quat &xRotate, const Asura_Vector_3 &xOffset)
{
    if (xRotate.w == 1.0f) {

        m_xBox.Displace(xOffset);

    } else {

        Asura_Vector_3 xCentre = m_xBox.CalculateCentre();
        Asura_Vector_3 xNewCentre = xOffset + xRotate.RotateVector(xCentre);
        m_xBox.Displace(xNewCentre - xCentre);

        m_xOrient = xRotate * m_xOrient;
        m_xOrient.Normalise();
    }
}
// match: 0x013AA500
void Asura_Volume_Cuboid::Contract(const float fDistance)
{
    m_xBox.Shrink(fDistance);
}

// match: 0x013AA780
float Asura_Volume_Cuboid::GetDistanceToPoint(const Asura_Vector_3 &xPoint) const
{
    if (!Contains(xPoint)) {

        return Asura_Maths::Sqrt(GetSqdMinDistFromPoint(xPoint));
    }




    Asura_Vector_3 xCentre = m_xBox.CalculateCentre();
    Asura_Vector_3 xRelative = xPoint - xCentre;


    Asura_Quat xOrientInverse = m_xOrient;
    xOrientInverse.Invert();
    xRelative = xOrientInverse.RotateVector(xRelative) + xCentre;

    float fMinDist = 9999999.0f;

    fMinDist = Asura_Maths::Min(Asura_Maths::Abs(m_xBox.MinX - xRelative.x), fMinDist);
    fMinDist = Asura_Maths::Min(Asura_Maths::Abs(m_xBox.MaxX - xRelative.x), fMinDist);

    fMinDist = Asura_Maths::Min(Asura_Maths::Abs(m_xBox.MinY - xRelative.y), fMinDist);
    fMinDist = Asura_Maths::Min(Asura_Maths::Abs(m_xBox.MaxY - xRelative.y), fMinDist);

    fMinDist = Asura_Maths::Min(Asura_Maths::Abs(m_xBox.MinZ - xRelative.z), fMinDist);
    fMinDist = Asura_Maths::Min(Asura_Maths::Abs(m_xBox.MaxZ - xRelative.z), fMinDist);

    return fMinDist;
}
