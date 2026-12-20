#include "Entity/StaticMessages/Triggers/Asura_Message_TimeTrigger_SetTriggerTime.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





































// match: 0x00F57920
// Asura_Message_TimeTrigger_SetTriggerTime::Initialise
void Asura_Message_TimeTrigger_SetTriggerTime::Initialise(Asura_StaticMessage *pxMessage)
{
}


// match: 0x00F57960
// Asura_Message_TimeTrigger_SetTriggerTime::ReadFromChunkStream
void Asura_Message_TimeTrigger_SetTriggerTime::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion <= 0u) {

        xStream >> m_fTriggerTime;
    }
}
