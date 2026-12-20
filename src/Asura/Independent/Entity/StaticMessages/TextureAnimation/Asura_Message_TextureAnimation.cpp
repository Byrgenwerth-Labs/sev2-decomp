#include "Entity/StaticMessages/TextureAnimation/Asura_Message_TextureAnimation.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01BA62E4
Asura_Message_TextureAnimation *Asura_Message_TextureAnimation::s_pxEditedMessage = 0;




































// match: 0x00F56850
// Asura_Message_TextureAnimation::Initialise
void Asura_Message_TextureAnimation::Initialise(Asura_StaticMessage *pxMessage)
{
}


// match: 0x00F56890
// Asura_Message_TextureAnimation::ReadFromChunkStream
void Asura_Message_TextureAnimation::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= CURRENT_VERSION) {

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBitfield(m_uFlags);
        xStream >> xBitfield;

        xStream >> m_uSequence;
        xStream >> m_fSpeed;
    }
}
