#include "Entity/StaticMessages/PhysicalObject/Sniper2_Message_SetTargetingPriority.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// match: 0x01647A40
void Sniper2_Message_SetTargetingPriority::Initialise(Asura_StaticMessage *pxMessage)
{
    m_iTargetingPriority = SNIPER2_TARGETING_IGNORE;
    m_iTargetType = SNIPER2_TARGET_TYPE_NONE;
    m_uFaction = 0;
    m_uSpecificGuid = 999;
}

// match: 0x01647AB0
void Sniper2_Message_SetTargetingPriority::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= CURRENT_VERSION)
    {
        xStream >> m_iTargetingPriority;
        xStream >> m_iTargetType;
        xStream >> m_uFaction;
        xStream >> m_uSpecificGuid;
    }
}

// match: 0x01647BA0
void Sniper2_Message_SetTargetingPriority::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << (unsigned int)CURRENT_VERSION;
    xStream << m_iTargetingPriority;
    xStream << m_iTargetType;
    xStream << m_uFaction;
    xStream << m_uSpecificGuid;
}
