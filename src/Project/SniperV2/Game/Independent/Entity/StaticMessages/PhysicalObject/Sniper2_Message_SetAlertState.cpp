#include "Entity/StaticMessages/PhysicalObject/Sniper2_Message_SetAlertState.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Animation/Asura_Hierarchy.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Core/Sniper2_TacticalNavigation.h"




























// match: 0x01647800
// Sniper2_Message_SetAlertState::Initialise
void Sniper2_Message_SetAlertState::Initialise(Asura_StaticMessage *pxMessage)
{
    m_eAlertState = SNIPER2_ALERT_STATE_PASSIVE;
    m_bPlayerKnowledge = true;
}
// match: 0x01647850
// Sniper2_Message_SetAlertState::ReadFromChunkStream
void Sniper2_Message_SetAlertState::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    Asura_ReadFromStream_Enum_Wrapper<SNIPER2_AI_ALERT_STATE> xWrapper(m_eAlertState);
    xStream >> xWrapper;

    if (uVersion >= 1u) {
        xStream >> m_bPlayerKnowledge;
    } else {
        m_bPlayerKnowledge = true;
    }

    if (uVersion == 1u) {
        xStream.Skip(3u);
    }
}




// match: 0x01647970
// Sniper2_Message_SetAlertState::WriteToChunkStream
void Sniper2_Message_SetAlertState::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << static_cast<unsigned int>(CURRENT_VERSION);
    Asura_WriteToStream_Enum_Wrapper<SNIPER2_AI_ALERT_STATE> xWrapper(m_eAlertState);
    xStream << m_eAlertState;
    xStream << m_bPlayerKnowledge;
}
