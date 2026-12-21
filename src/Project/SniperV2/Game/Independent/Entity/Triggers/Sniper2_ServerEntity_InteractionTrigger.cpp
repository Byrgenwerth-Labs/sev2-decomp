#include "Entity/Triggers/Sniper2_ServerEntity_InteractionTrigger.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Asura_Network.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_CollectionHelper_Algorithms.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"
#include "Collections/Asura_Iterator_RandomAccessData.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "Collections/Deprecated/Asura_TemplateTree.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Maths/Asura_Interpolator.h"
#include "Core/MetaElements/Asura_MetaTag_ReferenceList.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "Entity/Asura_StaticMessage_System.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "Input/Asura_ControlMap.h"
#include "Input/Asura_ControlMapping.h"
#include "Input/Asura_ControlMapping_Axis.h"
#include "Input/Asura_ControlMapping_Combination.h"
#include "Input/Asura_ControlMapping_CursorSwipe.h"
#include "Input/Asura_ControlMapping_HoldKey.h"
// data: 0x01E64054
Asura_Hashed_List<Sniper2_ServerEntity_InteractionTrigger> Sniper2_ServerEntity_InteractionTrigger::s_xList(3, false);

// match: 0x015254D0
// Sniper2_ServerEntity_InteractionTrigger::Sniper2_ServerEntity_InteractionTrigger
Sniper2_ServerEntity_InteractionTrigger::Sniper2_ServerEntity_InteractionTrigger(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_VolumeTrigger(usClassification, uGuid)
    , m_bUseDirection(false)
    , m_fDirectionTolerance(0.0f)
    , m_xDirection(0.0f, 0.0f, 0.0f)
{
    m_uPromptTextPage = 0u;
    m_uPromptTextHash = 0u;
    m_uTriggeringEntity = ASURA_GUID_UNREGISTERED;
    s_xList.AddToList(this, true);
}
// match: 0x01525770
// Sniper2_ServerEntity_InteractionTrigger::~Sniper2_ServerEntity_InteractionTrigger
Sniper2_ServerEntity_InteractionTrigger::~Sniper2_ServerEntity_InteractionTrigger()
{
    s_xList.RemoveFromList(this);
}
// match: 0x015257E0
// Sniper2_ServerEntity_InteractionTrigger::WriteToChunkStream
void Sniper2_ServerEntity_InteractionTrigger::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uSNIPER2_INTERACTION_TRIGGER_CHUNK_VERSION;
    Asura_ServerEntity_VolumeTrigger::WriteToChunkStream(xStream);
    xStream << m_bUseDirection;
    xStream << m_fDirectionTolerance;
    xStream << m_xDirection;
    xStream << m_uPromptTextPage;
    xStream << m_uPromptTextHash;
}
// match: 0x015258B0
// Sniper2_ServerEntity_InteractionTrigger::WriteToClientCreateStream
void Sniper2_ServerEntity_InteractionTrigger::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    Asura_ServerEntity_VolumeTrigger::WriteToClientCreateStream(xStream);
    xStream << m_bUseDirection;
    xStream << m_fDirectionTolerance;
    xStream << m_xDirection;
    xStream << m_uPromptTextPage;
    xStream << m_uPromptTextHash;
}
// match: 0x01525970
// Sniper2_ServerEntity_InteractionTrigger::ReadFromChunkStream
void Sniper2_ServerEntity_InteractionTrigger::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion = 0u;
    xStream >> uVersion;
    ASURA_ASSERT(uVersion <= uSNIPER2_INTERACTION_TRIGGER_CHUNK_VERSION, "Unexpected version for Sniper2 interaction trigger");
    Asura_ServerEntity_VolumeTrigger::ReadFromChunkStream(xStream);
    xStream >> m_bUseDirection;
    xStream >> m_fDirectionTolerance;
    xStream >> m_xDirection;
    if (uVersion >= 1u) {
        xStream >> m_uPromptTextPage;
        xStream >> m_uPromptTextHash;
    }
    if (uVersion == 1u) {
        unsigned int uTemp;
        xStream >> uTemp;
        if (uTemp > 64u) {
            m_uPromptTextHash = 0u;
            m_uPromptTextPage = 0u;
        }
    }
}





// match: 0x01525B30
// Sniper2_ServerEntity_InteractionTrigger::HandleMessage
bool Sniper2_ServerEntity_InteractionTrigger::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage != NULL) {
        switch (pxMessage->GetMsgID()) {
        case 5: {
            if (IsActive()) {
                const Sniper2_Message_Interaction_Trigger_Triggered *pxData = static_cast<const Sniper2_Message_Interaction_Trigger_Triggered *>(pxMessage->GetData());
                if (pxData != NULL) {
                    m_uTriggeringEntity = pxData->GetTriggeringEntity();
                }

                OnTrigger();
            }

            return true;
        }
        default:
            break;
        }
    }

    return Asura_ServerEntity_Activatable::HandleMessage(pxMessage);
}




// match: 0x01525C50
// Sniper2_ServerEntity_InteractionTrigger::OnTrigger
void Sniper2_ServerEntity_InteractionTrigger::OnTrigger()
{
    if (!m_bHasAlreadyTriggered) {
        Asura_ServerEntity_Trigger::OnTrigger();
        m_bHasAlreadyTriggered = 1;
        Asura_Message *pxMessage = Asura_Network::CreateMessage(5, 0u, 0, NULL);
        if (pxMessage != NULL) {
            pxMessage->UseGuaranteedDelivery();
            Send(pxMessage, 2u);
        }
    }
}

// match: 0x01525D00
// Sniper2_ServerEntity_InteractionTrigger::OnUnTrigger
void Sniper2_ServerEntity_InteractionTrigger::OnUnTrigger()
{
    if (m_bHasAlreadyTriggered) {
        Asura_ServerEntity_VolumeTrigger::OnUnTrigger();
        m_bHasAlreadyTriggered = 0;
        m_uTriggeringEntity = ASURA_GUID_UNREGISTERED;
        Asura_Message *pxMessage = Asura_Network::CreateMessage(10, 0u, 0, NULL);
        if (pxMessage != NULL) {
            pxMessage->UseGuaranteedDelivery();
            Send(pxMessage, 2u);
        }
    }
}












// match: 0x01525DC0
// Sniper2_Message_Interaction_Trigger_Triggered::RegisterFields
bool Sniper2_Message_Interaction_Trigger_Triggered::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    if (usMsgID == 5) {

        ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject( usMsgID, usEntityClassification ), "already exists");

        unsigned char ucNumFields = Sniper2_Message_Interaction_Trigger_Triggered::GetNumFields();

        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, sizeof(Sniper2_Message_Interaction_Trigger_Triggered));
        Sniper2_Message_Interaction_Trigger_Triggered::RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }

    return false;
}

// match: 0x01525F60
// Sniper2_Message_Interaction_Trigger_Triggered::RegisterFields
void Sniper2_Message_Interaction_Trigger_Triggered::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Sniper2_Message_Interaction_Trigger_Triggered xDummy;
    pxNetMsg->RegisterField("m_uTriggeringEntity", Asura_FieldType_Guid, reinterpret_cast<unsigned int>(&xDummy.m_uTriggeringEntity) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
}
