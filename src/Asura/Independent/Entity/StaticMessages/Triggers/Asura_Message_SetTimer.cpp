#include "Entity/StaticMessages/Triggers/Asura_Message_SetTimer.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





































// match: 0x00F56FD0
// Asura_Message_SetTimer::Initialise
void Asura_Message_SetTimer::Initialise(Asura_StaticMessage *pxMessage)
{
}


// match: 0x00F57010
// Asura_Message_SetTimer::ReadFromChunkStream
void Asura_Message_SetTimer::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0u) {

        xStream >> m_fTimer;

    }
}
