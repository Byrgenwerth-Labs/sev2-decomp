#include "Entity/StaticMessages/Triggers/Asura_Message_TimelineTrigger_AddToTriggerTime.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
























// match: 0x00F575B0
// Asura_Message_TimelineTrigger_AddToTriggerTime::Initialise
void Asura_Message_TimelineTrigger_AddToTriggerTime::Initialise(Asura_StaticMessage *pxMessage)
{
    m_fTimeDelta = 0.0f;
}
// pdbx: overlap: the first line entry of Asura_Message_TimelineTrigger_AddToTriggerTime::ReadFromChunkStream is line 35, but line 32 is the first free one
// match: 0x00F57600
// Asura_Message_TimelineTrigger_AddToTriggerTime::ReadFromChunkStream
void Asura_Message_TimelineTrigger_AddToTriggerTime::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    Asura_Message_TimelineTrigger::ReadFromChunkStream(xStream, pxStaticMessage);
    xStream >> m_fTimeDelta;
} // pdbx: the closing brace's line entry is line 38
