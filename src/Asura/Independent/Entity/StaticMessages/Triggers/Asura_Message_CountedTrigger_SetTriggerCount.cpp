#include "Entity/StaticMessages/Triggers/Asura_Message_CountedTrigger_SetTriggerCount.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"







































// match: 0x00F56D20
// Asura_Message_CountedTrigger_SetTriggerCount::Initialise
void Asura_Message_CountedTrigger_SetTriggerCount::Initialise(Asura_StaticMessage *pxMessage)
{
    m_iTriggerCount = 1;
}


// match: 0x00F56D70
// Asura_Message_CountedTrigger_SetTriggerCount::ReadFromChunkStream
void Asura_Message_CountedTrigger_SetTriggerCount::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    Asura_Message_CountedTrigger_MessageHash::ReadFromChunkStream(xStream, pxStaticMessage);
    xStream >> m_iTriggerCount;
}
