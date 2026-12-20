#include "Entity/StaticMessages/Triggers/Asura_Message_CountedTrigger_MessageHash.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"









































// match: 0x00F56AE0
// Asura_Message_CountedTrigger_MessageHash::Initialise
void Asura_Message_CountedTrigger_MessageHash::Initialise(Asura_StaticMessage *pxMessage)
{
}


// match: 0x00F56B20
// Asura_Message_CountedTrigger_MessageHash::ReadFromChunkStream
void Asura_Message_CountedTrigger_MessageHash::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0u) {

        xStream >> m_uMessageHash;
    }
}
