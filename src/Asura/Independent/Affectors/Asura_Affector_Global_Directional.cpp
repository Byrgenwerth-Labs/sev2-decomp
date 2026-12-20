#include "Affectors/Asura_Affector_Global_Directional.h"
#include "Affectors/Asura_Affector_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01A3C7D4
Asura_Bounding_Box Asura_Affector_Global_Directional::s_xBBGlobalConstraints;


















// match: 0x00B35E30
Asura_Affector_Global_Directional::~Asura_Affector_Global_Directional()
{
    Asura_Bounding_Box xTempBB;
    xTempBB.MinX = xTempBB.MinY = xTempBB.MinZ = xTempBB.MaxX = xTempBB.MaxY = xTempBB.MaxZ = 0.0f;
    SetConstraints(xTempBB);
}

// match: 0x00B35F10
void Asura_Affector_Global_Directional::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion = 0;
    Asura_Chunk_Stream_ReadHelper<uMIN_SUPPORTED_CHUNK_VERSION> xReadHelper(xStream);
    if (!xReadHelper.SetAndCheckVersion(uVersion, uCURRENT_CHUNK_VERSION))
    {
        return;
    }
    Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBitfield(m_uFlags);
    xReadHelper.Read(0, xBitfield);
    xReadHelper.Read(0, m_xVelocity);
}

// match: 0x00B36020
void Asura_Affector_Global_Directional::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xBitfield(m_uFlags);
    xBitfield.Add(m_bActive, 1);
    xStream << uCURRENT_CHUNK_VERSION;
    xStream << xBitfield;
    xStream << m_xVelocity;
}

// match: 0x00B36100
void Asura_Affector_Global_Directional::SetConstraints(const Asura_Bounding_Box &xBB)
{
    m_xBBConstraints = xBB;
    ResizeGlobalDirectionalAffectorBoundingBoxConstraints();
}

// match: 0x00B36190
void Asura_Affector_Global_Directional::ResizeGlobalDirectionalAffectorBoundingBoxConstraints()
{
    Asura_Bounding_Box xTempBB;
    xTempBB.MinX = xTempBB.MinY = xTempBB.MinZ = xTempBB.MaxX = xTempBB.MaxY = xTempBB.MaxZ = 0.0f;
    Asura_TrackingHandlePool_Iterator<Asura_Affector_Global_Directional> xIteratorAffector = Asura_Affector_System::GetGlobalDirectionalAffectorList()->GetIterator();
    for (xIteratorAffector.Begin(); !xIteratorAffector.End(); xIteratorAffector.Next())
    {
        Asura_Affector_Global_Directional *const pxAffector = xIteratorAffector.GetCurrentPointer();
        if (pxAffector)
        {
            xTempBB.MinX = Asura_Maths::Min(xTempBB.MinX, pxAffector->GetAffectorBoundingBox().MinX);
            xTempBB.MinY = Asura_Maths::Min(xTempBB.MinY, pxAffector->GetAffectorBoundingBox().MinY);
            xTempBB.MinZ = Asura_Maths::Min(xTempBB.MinZ, pxAffector->GetAffectorBoundingBox().MinZ);
            xTempBB.MaxX = Asura_Maths::Max(xTempBB.MaxX, pxAffector->GetAffectorBoundingBox().MaxX);
            xTempBB.MaxY = Asura_Maths::Max(xTempBB.MaxY, pxAffector->GetAffectorBoundingBox().MaxY);
            xTempBB.MaxZ = Asura_Maths::Max(xTempBB.MaxZ, pxAffector->GetAffectorBoundingBox().MaxZ);
        }
    }
    SetGlobalDirectionalAffectorBoundingBoxConstraints(xTempBB);
}
