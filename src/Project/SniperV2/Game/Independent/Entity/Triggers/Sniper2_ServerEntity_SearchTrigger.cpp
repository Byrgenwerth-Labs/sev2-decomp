#include "Entity/Triggers/Sniper2_ServerEntity_SearchTrigger.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Entity/SNIPER2_ENTITY_EVENT.h"
#include "Entity/Sniper2_Messages.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Asura_Network.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"



















// data: 0x01E640B4
Asura_Hashed_List<Sniper2_ServerEntity_SearchTrigger> Sniper2_ServerEntity_SearchTrigger::s_xList(3, false);

// match: 0x015289E0
// Sniper2_ServerEntity_SearchTrigger::Sniper2_ServerEntity_SearchTrigger
Sniper2_ServerEntity_SearchTrigger::Sniper2_ServerEntity_SearchTrigger(unsigned short usClassification, unsigned int uGuid)
    : PARENT(usClassification, uGuid)
    , m_fMaxHoldTime(0.0f)
    , m_uSearchingEntity(ASURA_GUID_UNREGISTERED)
    , m_bSearching(false)
    , m_bIsSearched(false), m_bIsPlaced(false)
{
    s_xList.AddToList(this, true);
}
// match: 0x01528B60
// Sniper2_ServerEntity_SearchTrigger::~Sniper2_ServerEntity_SearchTrigger
Sniper2_ServerEntity_SearchTrigger::~Sniper2_ServerEntity_SearchTrigger() {
    s_xList.RemoveFromList(this);
}
// match: 0x01528BD0
// Sniper2_ServerEntity_SearchTrigger::WriteToChunkStream
void Sniper2_ServerEntity_SearchTrigger::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uSNIPER2_SEARCH_TRIGGER_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_fMaxHoldTime;
    xStream << m_bIsSearched;
    xStream << m_bIsPlaced;
}
// match: 0x01528C80
// Sniper2_ServerEntity_SearchTrigger::ReadFromChunkStream
void Sniper2_ServerEntity_SearchTrigger::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion = 0;
    xStream >> uVersion;
    ASURA_ASSERT(uVersion <= uSNIPER2_SEARCH_TRIGGER_CHUNK_VERSION, "Unexpected version for Sniper2 search trigger");

    PARENT::ReadFromChunkStream(xStream);

    xStream >> m_fMaxHoldTime;

    if (uVersion >= 1)
    {
        xStream >> m_bIsSearched;
        xStream >> m_bIsPlaced;
    }
}
// match: 0x01528DD0
// Sniper2_ServerEntity_SearchTrigger::WriteToClientCreateStream
void Sniper2_ServerEntity_SearchTrigger::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const {
    PARENT::WriteToClientCreateStream(xStream);

    xStream << m_fMaxHoldTime;
    xStream << m_bIsSearched;
    xStream << m_bIsPlaced;
}
// match: 0x01528E70
// Sniper2_ServerEntity_SearchTrigger::HandleMessage
bool Sniper2_ServerEntity_SearchTrigger::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage != NULL)
    {
        switch (pxMessage->GetMsgID())
        {
        case SNIPER2_MSGID_SEARCH_TRIGGER_BEGIN_SEARCH:
            {
                if (IsActive())
                {
                    const Sniper2_Message_Search_Trigger_Begin_Search *pxData = static_cast<const Sniper2_Message_Search_Trigger_Begin_Search *>(pxMessage->GetData());
                    if (pxData != NULL)
                    {
                        OnStartSearch(pxData->GetSearchingEntity());
                    }
                }

                return true;
            }

        case SNIPER2_MSGID_SEARCH_TRIGGER_CANCEL_SEARCH:
            if (IsActive())
            {
                OnCancelSearch();
            }

            return true;

        default:
            break;
        }
    }



    return PARENT::HandleMessage(pxMessage);
}
// match: 0x01528FA0
// Sniper2_ServerEntity_SearchTrigger::OnTrigger
void Sniper2_ServerEntity_SearchTrigger::OnTrigger() {
    if (!m_bHasAlreadyTriggered && m_bSearching)
    {
        PARENT::OnTrigger();

        m_bSearching = false;
    }
}
// match: 0x01529020
// Sniper2_ServerEntity_SearchTrigger::OnUnTrigger
void Sniper2_ServerEntity_SearchTrigger::OnUnTrigger() {
    if (m_bHasAlreadyTriggered)
    {
        PARENT::OnUnTrigger();

        m_bSearching = false;
        m_uSearchingEntity = ASURA_GUID_UNREGISTERED;
    }
}
// match: 0x015290A0
// Sniper2_ServerEntity_SearchTrigger::OnStartSearch
void Sniper2_ServerEntity_SearchTrigger::OnStartSearch(unsigned int uSearchingEntity) {
    if (!m_bSearching)
    {
        m_bSearching = true;
        m_uSearchingEntity = uSearchingEntity;

        Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_SEARCH_TRIGGER_BEGIN_SEARCH, sizeof(Sniper2_Message_Search_Trigger_Begin_Search), 0, NULL);
        if (pxMessage != NULL)
        {
            Sniper2_Message_Search_Trigger_Begin_Search *pxData = static_cast<Sniper2_Message_Search_Trigger_Begin_Search *>(pxMessage->GetData());
            pxData->SetSearchingEntity(m_uSearchingEntity);

            pxMessage->UseGuaranteedDelivery();
            Send(pxMessage, 2);
        }


        SendMessagesForEvent(SNIPER2_ENTITY_EVENT_ONBEGINSEARCH);
    }
}
// match: 0x01529190
// Sniper2_ServerEntity_SearchTrigger::OnCancelSearch
void Sniper2_ServerEntity_SearchTrigger::OnCancelSearch() {
    if (m_bSearching)
    {
        m_bSearching = false;

        Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_SEARCH_TRIGGER_CANCEL_SEARCH, 0, 0, NULL);
        if (pxMessage != NULL)
        {
            pxMessage->UseGuaranteedDelivery();
            Send(pxMessage, 2);
        }


        SendMessagesForEvent(SNIPER2_ENTITY_EVENT_ONCANCELSEARCH);


        m_uSearchingEntity = ASURA_GUID_UNREGISTERED;
    }
}
// match: 0x01529260
// Sniper2_Message_Search_Trigger_Begin_Search::RegisterFields
bool Sniper2_Message_Search_Trigger_Begin_Search::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    if (usMsgID == 5)
    {
        ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject( usMsgID, usEntityClassification ), "already exists");

        unsigned char ucNumFields = Sniper2_Message_Search_Trigger_Begin_Search::GetNumFields();

        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, sizeof(Sniper2_Message_Search_Trigger_Begin_Search));
        Sniper2_Message_Search_Trigger_Begin_Search::RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }

    return false;
}
// match: 0x01529400
void Sniper2_Message_Search_Trigger_Begin_Search::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Sniper2_Message_Search_Trigger_Begin_Search xDummy;
    // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterField("m_uSearchingEntity", Asura_FieldType_Guid, reinterpret_cast<unsigned int>(&xDummy.m_uSearchingEntity) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f);
}
