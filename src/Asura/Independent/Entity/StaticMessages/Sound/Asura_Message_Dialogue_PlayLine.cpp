#include "Entity/StaticMessages/Sound/Asura_Message_Dialogue_PlayLine.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"








































// match: 0x00F55AE0
// Asura_Message_Dialogue_PlayLine::Initialise
void Asura_Message_Dialogue_PlayLine::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uLineID = 0u;
    m_uHandlerID = 0u;
}


// match: 0x00F55B30
// Asura_Message_Dialogue_PlayLine::ReadFromChunkStream
void Asura_Message_Dialogue_PlayLine::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= CURRENT_VERSION) {

        xStream >> m_uLineID;
        xStream >> m_uHandlerID;
    }
}
