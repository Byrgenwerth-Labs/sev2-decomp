#include "Entity/StaticMessages/Triggers/Asura_Message_TimeTrigger_AddToTriggerTime.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





































// match: 0x00F57820
// Asura_Message_TimeTrigger_AddToTriggerTime::Initialise
void Asura_Message_TimeTrigger_AddToTriggerTime::Initialise(Asura_StaticMessage *pxMessage)
{
    m_fTriggerTimeDelta = 0.0f;
}


// match: 0x00F57870
// Asura_Message_TimeTrigger_AddToTriggerTime::ReadFromChunkStream
void Asura_Message_TimeTrigger_AddToTriggerTime::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0u) {

        xStream >> m_fTriggerTimeDelta;
    }
}
