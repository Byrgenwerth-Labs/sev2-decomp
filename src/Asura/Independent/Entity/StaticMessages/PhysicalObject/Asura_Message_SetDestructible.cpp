#include "Entity/StaticMessages/PhysicalObject/Asura_Message_SetDestructible.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





































// match: 0x00F55660
// Asura_Message_SetDestructible::Initialise
void Asura_Message_SetDestructible::Initialise(Asura_StaticMessage *pxMessage)
{
    m_bDestructible = false;
}


// match: 0x00F556A0
// Asura_Message_SetDestructible::ReadFromChunkStream
void Asura_Message_SetDestructible::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;


    xStream >> m_bDestructible;
    if (uVersion == 0u) {


        xStream.Skip(3u);
    }
}
