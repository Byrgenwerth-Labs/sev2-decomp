#include "Entity/StaticMessages/Spawners/Asura_Message_Spawn.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Animation/Asura_Hierarchy.h"
#include "Entity/Asura_Entity.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"

































// match: 0x00F563A0
void Asura_Message_Spawn::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uBPHashID = 0u;
    m_uBPTypeHashID = 0u;
    m_uBTHashID = 0u;
    m_uSpawnPointGuid = 999u;
    m_bAllowMaxInPlayOverload = false;
    m_bAllowSpawnWhenInactive = false;
}
// match: 0x00F56420
void Asura_Message_Spawn::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 6u) {
        if (uVersion == 6u) {
            xStream >> m_uBPHashID;
            xStream >> m_uBPTypeHashID;
            xStream >> m_uBTHashID;
            xStream >> m_uSpawnPointGuid;
            xStream >> m_bAllowMaxInPlayOverload;
            xStream >> m_bAllowSpawnWhenInactive;
        }
        else if (uVersion == 5u) {
            xStream >> m_uBPHashID;
            xStream >> m_uBPTypeHashID;
            xStream >> m_uBTHashID;
            xStream >> m_uSpawnPointGuid;
            xStream >> m_bAllowMaxInPlayOverload;
            xStream >> m_bAllowSpawnWhenInactive;
            xStream.SkipPadding(2u);
        }
        else if (uVersion == 4u) {
            xStream >> m_uBPHashID;
            xStream >> m_uBPTypeHashID;
            xStream >> m_uBTHashID;
            xStream >> m_uSpawnPointGuid;
            xStream >> m_bAllowMaxInPlayOverload;
            xStream >> m_bAllowSpawnWhenInactive;
            xStream.SkipPadding(2u);
        }
        else if (uVersion == 3u) {
            xStream >> m_uBPHashID;
            xStream >> m_uBPTypeHashID;
            xStream >> m_uBTHashID;
            xStream >> m_uSpawnPointGuid;
            xStream >> m_bAllowMaxInPlayOverload;
            xStream.SkipPadding(3u);
        }
        else if (uVersion == 2u) {
            xStream >> m_uBPHashID;
            xStream >> m_uBPTypeHashID;
            xStream >> m_uBTHashID;
            xStream >> m_uSpawnPointGuid;
        }
        else if (uVersion == 1u) {
            xStream >> m_uBPHashID;
            xStream >> m_uBPTypeHashID;
            xStream >> m_uBTHashID;
        }
        else if (uVersion == 0u) {
            xStream >> m_uBPHashID;
            xStream >> m_uBPTypeHashID;
        }
    }
}








// match: 0x00F56780
void Asura_Message_Spawn::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 6u;
    xStream << m_uBPHashID;
    xStream << m_uBPTypeHashID;
    xStream << m_uBTHashID;
    xStream << m_uSpawnPointGuid;
    xStream << m_bAllowMaxInPlayOverload;
    xStream << m_bAllowSpawnWhenInactive;
}
