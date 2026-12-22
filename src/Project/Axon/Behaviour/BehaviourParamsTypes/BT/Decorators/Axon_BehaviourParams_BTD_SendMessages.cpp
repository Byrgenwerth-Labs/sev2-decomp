#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_SendMessages.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"
// data: 0x01A3B398
const char *Axon_BehaviourParams_BTD_SendMessages::s_aszEventStrings[4] = {
    "On Entry",
    "On Exit",
    "On Success",
    "On Failure"
};















































// match: 0x0186E7D0
// Axon_BTD_SendMessages_Messages::Axon_BTD_SendMessages_Messages
Axon_BTD_SendMessages_Messages::Axon_BTD_SendMessages_Messages()
    : m_usMessageBlock(0xffff), m_uOwnerEventBlock(0u)
{
}

















// match: 0x0186E830
// Axon_BehaviourParams_BTD_SendMessages::Axon_BehaviourParams_BTD_SendMessages
Axon_BehaviourParams_BTD_SendMessages::Axon_BehaviourParams_BTD_SendMessages(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTD_SEND_MESSAGES, uBehaviourType)
{
}
// match: 0x0186EA20
bool Axon_BehaviourParams_BTD_SendMessages::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTD_SEND_MESSAGES) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x0186EAA0
void Axon_BehaviourParams_BTD_SendMessages::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTD_SendMessages::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0) {

        unsigned int uNumEvents;
        xStream >> uNumEvents;
        ASURA_ASSERT(uNumEvents <= AXON_BTD_SENDMESSAGES_LASTEVENT, "Too many events saved in behaviour!\n");
        for (unsigned int u = 0; u < uNumEvents; ++u) {

            xStream >> m_axMessages[u].m_uOwnerEventBlock;
            xStream >> m_axMessages[u].m_usMessageBlock;



            Asura_String xTmp;
            xStream >> xTmp;

        }
    }
}
// match: 0x0186ECF0
void Axon_BehaviourParams_BTD_SendMessages::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << AXON_BTD_SENDMESSAGES_LASTEVENT;
    for (unsigned int u = 0; u < AXON_BTD_SENDMESSAGES_LASTEVENT; ++u) {

        xStream << m_axMessages[u].m_uOwnerEventBlock;
        xStream << m_axMessages[u].m_usMessageBlock;



        Asura_String xTmp;
        xStream << xTmp;

    }
}
