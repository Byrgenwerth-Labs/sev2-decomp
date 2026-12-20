#include "Entity/StaticMessages/Triggers/Asura_Message_TimelineTrigger_AddTime.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
























// match: 0x00F574B0
// Asura_Message_TimelineTrigger_AddTime::Initialise
void Asura_Message_TimelineTrigger_AddTime::Initialise(Asura_StaticMessage *pxMessage)
{
    m_fTimeDelta = 0.0f;
}
// pdbx: overlap: the first line entry of Asura_Message_TimelineTrigger_AddTime::ReadFromChunkStream is line 35, but line 32 is the first free one
// match: 0x00F57500
// Asura_Message_TimelineTrigger_AddTime::ReadFromChunkStream
void Asura_Message_TimelineTrigger_AddTime::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion <= 0u) {
        xStream >> m_fTimeDelta;
    }
}
