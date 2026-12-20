#include "Entity/StaticMessages/Spawners/Asura_Message_SetMaxToSpawn.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01965B88
const int Asura_Message_SetMaxToSpawn::iMAX_TO_SPAWN_MIN = -1;
// data: 0x01965B8C
const int Asura_Message_SetMaxToSpawn::iMAX_TO_SPAWN_MAX = 9999;

// match: 0x00F561F0
void Asura_Message_SetMaxToSpawn::Initialise(Asura_StaticMessage *pxMessage)
{
    m_iMode = SET_VALUE;
    m_iMaxSpawnCount = 0;
}

// match: 0x00F56240
void Asura_Message_SetMaxToSpawn::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion == 1)
    {
        xStream >> m_iMode;
        xStream >> m_iMaxSpawnCount;
    }
    else if (uVersion == 0)
    {
        xStream >> m_iMaxSpawnCount;
    }
}

// match: 0x00F56320
void Asura_Message_SetMaxToSpawn::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << (int)CURRENT_VERSION;
    xStream << m_iMode;
    xStream << m_iMaxSpawnCount;
}
