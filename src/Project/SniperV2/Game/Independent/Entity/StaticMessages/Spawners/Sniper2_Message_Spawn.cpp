#include "Sniper2_Message_Spawn.h"
#include "Animation/Asura_Hierarchy.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Enum_Wrapper.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"


























// match: 0x01649250
void Sniper2_Message_Spawn::Initialise(Asura_StaticMessage *pxMessage)
{
    PARENT::Initialise(pxMessage);
    m_eAlertState = SNIPER2_ALERT_STATE_PASSIVE;
    m_bPlayerKnowledge = true;
}
// match: 0x016492C0
void Sniper2_Message_Spawn::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uSniper2Version = xStream.PeekUInt();
    if (uSniper2Version >= 1001) {
        xStream >> uSniper2Version;
    }

    PARENT::ReadFromChunkStream(xStream, pxStaticMessage);

    if (uSniper2Version < 1000) {
        xStream >> uSniper2Version;
    }

    if (uSniper2Version >= 1000) {
        Asura_ReadFromStream_Enum_Wrapper<SNIPER2_AI_ALERT_STATE> xWrapper(m_eAlertState);
        xStream >> xWrapper;
    }

    if (uSniper2Version >= 1002) {
        xStream >> m_bPlayerKnowledge;
    }

    if (uSniper2Version == 1002 || uSniper2Version == 1003) {
        xStream.Skip(3);
    }
}









// match: 0x01649440
void Sniper2_Message_Spawn::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    PARENT::WriteToChunkStream(xStream, pxStaticMessage);
    xStream << static_cast<unsigned int>(CURRENT_VERSION);
    Asura_WriteToStream_Enum_Wrapper<SNIPER2_AI_ALERT_STATE> xWrapper(m_eAlertState);
    xStream << xWrapper;
    xStream << m_bPlayerKnowledge;
}
