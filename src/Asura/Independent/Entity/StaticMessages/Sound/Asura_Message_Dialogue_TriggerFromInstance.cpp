#include "Entity/StaticMessages/Sound/Asura_Message_Dialogue_TriggerFromInstance.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





































// match: 0x00F55D20
// Asura_Message_Dialogue_TriggerFromInstance::Initialise
void Asura_Message_Dialogue_TriggerFromInstance::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uMessageIndex = 0u;
}


// match: 0x00F55D70
// Asura_Message_Dialogue_TriggerFromInstance::ReadFromChunkStream
void Asura_Message_Dialogue_TriggerFromInstance::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0u) {

        xStream >> m_uMessageIndex;
    }
}
