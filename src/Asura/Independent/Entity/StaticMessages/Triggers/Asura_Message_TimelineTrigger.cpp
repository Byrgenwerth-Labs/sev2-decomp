#include "Entity/StaticMessages/Triggers/Asura_Message_TimelineTrigger.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"







































// match: 0x00F573C0
// Asura_Message_TimelineTrigger::Initialise
void Asura_Message_TimelineTrigger::Initialise(Asura_StaticMessage *pxMessage)
{
}


// match: 0x00F57400
// Asura_Message_TimelineTrigger::ReadFromChunkStream
void Asura_Message_TimelineTrigger::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0u) {

        xStream >> m_uMessageHash;
    }
}
