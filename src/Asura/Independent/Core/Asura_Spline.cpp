#include "Core/Asura_Spline.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"




























































































































// match: 0x00CD9BE0
Asura_Oriented_Spline::Asura_Oriented_Spline()
{
}
// match: 0x00CD9CC0
Asura_Oriented_Spline::~Asura_Oriented_Spline()
{
}
// match: 0x00CD9D30
void Asura_Oriented_Spline::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    ASURA_ASSERT(uVersion <= CHUNK_VERSION, "Unrecognised chunk version");

    PARENT::ReadFromChunkStream(xStream);

    const unsigned int uNumberOfPositionsIgnoringEnds = m_uNumberOfPoints - 2;
    m_xOrientations.Reserve(uNumberOfPositionsIgnoringEnds);

    if (uVersion == 0)
    {
        Asura_Quat xOrient;

        for (unsigned int u = 0; u < uNumberOfPositionsIgnoringEnds; ++u)
        {
            xStream >> xOrient;
            m_xOrientations.PushBack(xOrient);
        }
    }
    else
    {
        Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xOrientations, xStream);
    }
}

// match: 0x00CD9EE0
void Asura_Oriented_Spline::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    Asura_CollectionHelper_Serialisation::WriteToChunkStream(m_xOrientations, xStream);
}
// match: 0x00CD9F60
const Asura_Quat &Asura_Oriented_Spline::GetPointOrientation(unsigned int uIndex) const
{
    ASURA_ASSERT(uIndex < m_uNumberOfPoints - 2, "Index out of range");
    return m_xOrientations[uIndex];
}
// match: 0x00CDA020
float Asura_Oriented_Spline::GetPosAndOriFromDistance(float fDistance, Asura_Vector_3 &xPosition, Asura_Quat &xOrientation) const
{
    unsigned int uSection = 0;
    float fLerp = 0.0f;
    const float fActualDistance = GetLerpAndSectionFromDistance(fDistance, fLerp, uSection);
    GetPositionInSection(uSection, fLerp, xPosition);
    xOrientation.Slerp(m_xOrientations[uSection], m_xOrientations[uSection + 1], fLerp);
    return fActualDistance;
}
// match: 0x00CDA150
void Asura_Oriented_Spline::CopyFrom(const Asura_Oriented_Spline *pxFrom)
{
    PARENT::CopyFrom(pxFrom);

    m_xOrientations = pxFrom->m_xOrientations;
}
