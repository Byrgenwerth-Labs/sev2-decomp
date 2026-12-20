#include "Entity/StaticMessages/Rewards/Asura_Message_TriggerRewardEvent.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "ChunkSystem/Asura_Chunk_Entity.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "Entity/Asura_Entity_System.h"

// data: 0x01BA62E8
Asura_Message_TriggerRewardEvent *Asura_Message_TriggerRewardEvent::s_pxTriggerRewardEventMessage = NULL;












































// match: 0x00F57A10
// Asura_Message_TriggerRewardEvent::Initialise
void Asura_Message_TriggerRewardEvent::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uEventHash = 0u;
    m_iEventData = 0;
}


// match: 0x00F57A60
// Asura_Message_TriggerRewardEvent::ReadFromChunkStream
void Asura_Message_TriggerRewardEvent::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion == CURRENT_VERSION) {

        xStream >> m_uEventHash;
        xStream >> m_iEventData;
    }
    if (uVersion == 0u) {

        xStream >> m_uEventHash;
        unsigned int uDummy;
        xStream >> uDummy;
        m_iEventData = uDummy;
    }
}
