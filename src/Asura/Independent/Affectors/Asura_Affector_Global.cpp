#include "Asura_Affector_Global.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

























































// match: 0x00B35BB0
void Asura_Affector_Global::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;


    xStream >> uVersion;

    if (uVersion > 2) {

        ASURA_ASSERT(false, "Unexepcted version number for affector.");

    } else {
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBitfield(m_uFlags);

        xStream >> m_fStrength;
        xStream >> xBitfield;

        if (uVersion > 1) {

            xStream >> m_fResponseScale;

        } else {

            m_fResponseScale = 1.0f;
        }
    }
}











// match: 0x00B35D30
void Asura_Affector_Global::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xBitfield(m_uFlags);


    xBitfield.Add(m_bActive, 1);


    xStream << 2u;

    xStream << m_fStrength;
    xStream << xBitfield;
    xStream << m_fResponseScale;
}
