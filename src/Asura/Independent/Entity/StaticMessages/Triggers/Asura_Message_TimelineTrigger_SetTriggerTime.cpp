#include "Asura_Message_TimelineTrigger_SetTriggerTime.h"

#include "ChunkSystem/Asura_Chunk_Stream.h"







































// match: 0x00F57670
void Asura_Message_TimelineTrigger_SetTriggerTime::Initialise(Asura_StaticMessage *pxMessage)
{
}



// match: 0x00F576B0
void Asura_Message_TimelineTrigger_SetTriggerTime::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    PARENT::ReadFromChunkStream(xStream, pxStaticMessage);
    xStream >> m_fTriggerTime;
}
