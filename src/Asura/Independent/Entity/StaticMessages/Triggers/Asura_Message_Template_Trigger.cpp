#include "Entity/StaticMessages/Triggers/Asura_Message_Template_Trigger.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"









































// match: 0x00F571C0
// Asura_Message_Template_Trigger::Initialise
void Asura_Message_Template_Trigger::Initialise(Asura_StaticMessage *pxMessage)
{
}


// match: 0x00F57200
// Asura_Message_Template_Trigger::ReadFromChunkStream
void Asura_Message_Template_Trigger::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0u) {

        xStream >> m_uNameHash;
    }
}
