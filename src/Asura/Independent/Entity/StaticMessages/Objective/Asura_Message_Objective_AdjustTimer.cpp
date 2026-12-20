#include "Entity/StaticMessages/Objective/Asura_Message_Objective_AdjustTimer.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"































// match: 0x00F57C70
// Asura_Message_Objective_AdjustTimer::Initialise
void Asura_Message_Objective_AdjustTimer::Initialise(Asura_StaticMessage *pxMessage)
{
    m_fTimeDelta = 0.0f;
}
// pdbx: overlap: the first line entry of Asura_Message_Objective_AdjustTimer::ReadFromChunkStream is line 42, but line 39 is the first free one
// match: 0x00F57CC0
// Asura_Message_Objective_AdjustTimer::ReadFromChunkStream
void Asura_Message_Objective_AdjustTimer::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion <= 0u) {
        xStream >> m_fTimeDelta;
    }
}
