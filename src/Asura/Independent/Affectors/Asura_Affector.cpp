#include "Asura_Affector.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
















































// match: 0x00B35790
void Asura_Affector::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;


    xStream >> uVersion;

    if (uVersion > 1) {

        ASURA_ASSERT(false, "Unexepcted version number for affector.");

    } else {
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBitfield(m_uFlags);

        xStream >> m_xPosition;
        xStream >> m_fRange;
        xStream >> m_fStrength;
        xStream >> xBitfield;
    }
}











// match: 0x00B35900
void Asura_Affector::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xBitfield(m_uFlags);


    xBitfield.Add(m_bActive, 1);


    xStream << 1u;

    xStream << m_xPosition;
    xStream << m_fRange;
    xStream << m_fStrength;
    xStream << xBitfield;
}
