#include "Entity/StaticMessages/Objective/Asura_Message_Objective_SetTimerSpeed.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"































// match: 0x00F57E70
// Asura_Message_Objective_SetTimerSpeed::Initialise
void Asura_Message_Objective_SetTimerSpeed::Initialise(Asura_StaticMessage *pxMessage)
{
    m_fTimerSpeed = 0.0f;
}
// pdbx: overlap: the first line entry of Asura_Message_Objective_SetTimerSpeed::ReadFromChunkStream is line 42, but line 39 is the first free one
// match: 0x00F57EC0
// Asura_Message_Objective_SetTimerSpeed::ReadFromChunkStream
void Asura_Message_Objective_SetTimerSpeed::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion <= 0u) {
        xStream >> m_fTimerSpeed;
    }
}
