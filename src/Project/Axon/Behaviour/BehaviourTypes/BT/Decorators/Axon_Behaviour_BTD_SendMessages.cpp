#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_SendMessages.h"

#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_String.h"
#include "Core/Axon_Brain.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/StaticMessages/PhysicalObject/Asura_Message_TriggerEvent.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Font_System.h"


























// match: 0x01847C10
Axon_Behaviour_BTD_SendMessages::Axon_Behaviour_BTD_SendMessages(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTD_SEND_MESSAGES, xBrain)
{
}
// match: 0x01847D60
void Axon_Behaviour_BTD_SendMessages::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTD_SendMessages::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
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





// match: 0x01847FB0
void Axon_Behaviour_BTD_SendMessages::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    const unsigned int uNumEvents = AXON_BTD_SENDMESSAGES_LASTEVENT;
    xStream << uNumEvents;
    for (unsigned int u = 0; u < uNumEvents; ++u) {
        xStream << m_axMessages[u].m_uOwnerEventBlock;
        xStream << m_axMessages[u].m_usMessageBlock;
        Asura_String xEmptyString;
        xStream << xEmptyString;
    }
}






// match: 0x018480E0
bool Axon_Behaviour_BTD_SendMessages::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTD_SEND_MESSAGES) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01848160
void Axon_Behaviour_BTD_SendMessages::HandleParams(const Axon_BehaviourParams *pxParams)
{
    Axon_Behaviour_BT_Base::HandleParams(pxParams);
    if (pxParams->IsBaseOrDerivativeOf(AXON_BP_TYPE_BTD_SEND_MESSAGES)) {
        const Axon_BehaviourParams_BTD_SendMessages *pxSMParams = static_cast<const Axon_BehaviourParams_BTD_SendMessages *>(pxParams);
        for (unsigned int u = 0; u < AXON_BTD_SENDMESSAGES_LASTEVENT; ++u) {
            m_axMessages[u] = pxSMParams->m_axMessages[u];
        }
    }
}




// match: 0x01848230
bool Axon_Behaviour_BTD_SendMessages::Activate()
{
    if (!Axon_Behaviour::Activate()) {
        return false;
    }

    TriggerEvent(AXON_BTD_SENDMESSAGES_ONENTRY);

    if (!GetChild()) {
        SetFinished(true);
        return true;
    } else {
        if (!GetChild()->Activate()) {
            SetFinished(true);
            SetInError(true);
            return false;
        } else {
            if (GetChild()->IsFinished()) {
                if (GetChild()->IsInError()) {
                    TriggerEvent(AXON_BTD_SENDMESSAGES_ONFAILURE);
                    SetInError(true);
                } else {
                    TriggerEvent(AXON_BTD_SENDMESSAGES_ONSUCCESS);
                }
                SetFinished(true);
            }
        }
    }
    return true;
}







// match: 0x018483A0
void Axon_Behaviour_BTD_SendMessages::Deactivate()
{
    TriggerEvent(AXON_BTD_SENDMESSAGES_ONEXIT);
    Axon_Behaviour::Deactivate();
}


// match: 0x01848400
void Axon_Behaviour_BTD_SendMessages::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_String xDebugString("D: ");
    xDebugString += GetParams().GetName();
    xDebugString += ": (";
    for (unsigned int u = 0; u < AXON_BTD_SENDMESSAGES_LASTEVENT; ++u) {
        if (m_axMessages[u].m_uOwnerEventBlock != 0) {
            xDebugString += " ";
            xDebugString += Axon_BehaviourParams_BTD_SendMessages::s_aszEventStrings[u];
            xDebugString += ",";
        }
    }
    xDebugString += " )";
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 2u, xDebugString.GetString());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}





































// match: 0x018485F0
void Axon_Behaviour_BTD_SendMessages::Update(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);

    if (IsFinished()) {
        return;
    }

    if (!GetChild()) {
        SetFinished(true);
        return;
    }

    if (GetChild()->IsFinished()) {
        if (GetChild()->IsInError()) {
            TriggerEvent(AXON_BTD_SENDMESSAGES_ONFAILURE);
            SetInError(true);
        } else {
            TriggerEvent(AXON_BTD_SENDMESSAGES_ONSUCCESS);
        }
        SetFinished(true);
    }
}








// match: 0x018486F0
void Axon_Behaviour_BTD_SendMessages::TriggerEvent(Axon_BTD_SendMessage_Event eEvent)
{
    if (m_axMessages[eEvent].m_uOwnerEventBlock != 0) {
        Asura_Message *pxMsg = Asura_Network::CreateMessage(ASURA_MSG_TRIGGER_EVENT, sizeof(Asura_Message_TriggerEvent), 0, NULL);
        if (pxMsg != NULL) {
            pxMsg->SetToGuid(GetBrain().GetOwnerGuid());
            pxMsg->SetFromGuid(GetBrain().GetOwnerGuid());
            Asura_Message_TriggerEvent *pxData = static_cast<Asura_Message_TriggerEvent *>(pxMsg->GetData());
            pxData->SetNameHash(m_axMessages[eEvent].m_uOwnerEventBlock);
            Asura_Network::Send(pxMsg, true, true);
        }
    }
}
