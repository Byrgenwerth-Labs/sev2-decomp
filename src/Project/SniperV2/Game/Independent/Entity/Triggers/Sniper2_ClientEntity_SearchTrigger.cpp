#include "Sniper2_ClientEntity_SearchTrigger.h"
#include "Actor/Sniper2_Actor_HUDHandler.h"
#include "Actor/Sniper2_Actor_HUDPromptHandler.h"
#include "Actor/Sniper2_Actor_InputHandler.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Game_Core.h"
#include "Network/Sniper2_Player.h"
#include "Core/Sniper2_PlayerStats.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/Triggers/Sniper2_ServerEntity_SearchTrigger.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"

// data: 0x01E63FC0
Asura_Hashed_List<Sniper2_ClientEntity_SearchTrigger> Sniper2_ClientEntity_SearchTrigger::s_xList(3, false);















// match: 0x01520B70
Sniper2_ClientEntity_SearchTrigger::Sniper2_ClientEntity_SearchTrigger(unsigned short uClassification, unsigned int uGuid)
    : Asura_Entity(uClassification, uGuid)
    , PARENT(uClassification, uGuid)
    , m_fMaxHoldTime(0.0f)
    , m_fCurrentHoldTimer(0.0f)
    , m_bSearching(false)
    , m_bIsSearched(false)
    , m_bIsPlaced(false)
    , m_uSearchingEntity(ASURA_GUID_UNREGISTERED)
{
    s_xList.AddToList(this, true);
}


// match: 0x01520CC0
Sniper2_ClientEntity_SearchTrigger::~Sniper2_ClientEntity_SearchTrigger()
{
    s_xList.RemoveFromList(this);
}
// match: 0x01520D70
Asura_Entity *Sniper2_ClientEntity_SearchTrigger::CreateFromCreateMessage(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(pxMessage, "No message to create from!");
    if (pxMessage == NULL)
    {
        return NULL;
    }
    ASURA_ASSERT(pxMessage->GetMsgID() == ASURA_MSG_CLIENTCREATE, "can only create from create message");
    if (pxMessage->GetMsgID() != ASURA_MSG_CLIENTCREATE)
    {
        return NULL;
    }

    Sniper2_ClientEntity_SearchTrigger *pxTrigger = new Sniper2_ClientEntity_SearchTrigger(SNIPER2_ENTITYCLASS_SEARCH_TRIGGER, pxMessage->GetFromGuid());
    if (pxTrigger != NULL)
    {
        pxTrigger->HandleMessage(pxMessage);
    }

    return pxTrigger;
}




// match: 0x01520FA0
void Sniper2_ClientEntity_SearchTrigger::ReadFromClientCreateStream(Asura_Chunk_Stream &xStream)
{
    PARENT::ReadFromClientCreateStream(xStream);
    xStream >> m_fMaxHoldTime;
    xStream >> m_bIsSearched;
    xStream >> m_bIsPlaced;
}

// match: 0x01521030
bool Sniper2_ClientEntity_SearchTrigger::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage != NULL)
    {
        switch (pxMessage->GetMsgID())
        {
        case SNIPER2_MSGID_SEARCH_TRIGGER_BEGIN_SEARCH:
            if (IsActive())
            {
                const Sniper2_Message_Search_Trigger_Begin_Search *pxData = static_cast<const Sniper2_Message_Search_Trigger_Begin_Search *>(pxMessage->GetData());
                if (pxData != NULL)
                {
                    OnStartSearch(pxData->GetSearchingEntity(), false);
                }
            }
            return true;

        case SNIPER2_MSGID_SEARCH_TRIGGER_CANCEL_SEARCH:
            if (IsActive())
            {
                OnCancelSearch();
            }
            return true;
        }
    }

    return PARENT::HandleMessage(pxMessage);
}





// match: 0x015211B0
void Sniper2_ClientEntity_SearchTrigger::SendStartSearchMessage()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_SEARCH_TRIGGER_BEGIN_SEARCH, sizeof(Sniper2_Message_Search_Trigger_Begin_Search), 0, NULL);
    if (pxMessage != NULL)
    {
        Sniper2_Message_Search_Trigger_Begin_Search *pxData = static_cast<Sniper2_Message_Search_Trigger_Begin_Search *>(pxMessage->GetData());
        pxData->SetSearchingEntity(Sniper2_Game_Core::GetPlayer()->GetPuppetGuid());
        pxMessage->UseGuaranteedDelivery();
        Send(pxMessage, GetGuid());
    }
}

// match: 0x015212E0
void Sniper2_ClientEntity_SearchTrigger::SendCancelSearchMessage()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_SEARCH_TRIGGER_CANCEL_SEARCH, 0, 0, NULL);
    if (pxMessage != NULL)
    {
        pxMessage->UseGuaranteedDelivery();
        Send(pxMessage, GetGuid());
    }
}
// match: 0x01521390
bool Sniper2_ClientEntity_SearchTrigger::ProcessInput(bool bControlActive)
{
    if ((!m_bSearching || m_uSearchingEntity == Sniper2_Game_Core::GetPlayer()->GetPuppetGuid()) && (IsVolumeOccupied() || m_bTriggerOnNotOccupied) && !m_bHasAlreadyTriggered)
    {
        bool bDirectionTestPassed = false;
        if (m_bUseDirection)
        {
            const Sniper2_ClientEntity_Actor *pxActor = Sniper2_Game_Core::GetPlayerActor();
            if (pxActor != NULL)
            {
                Asura_AVector3 xTemp;
                pxActor->GetAimDirection(xTemp);
                Asura_Vector_3 xPlayerDirection(xTemp);
                xPlayerDirection.y = 0.0f;
                xPlayerDirection.Normalise();
                float fDot = xPlayerDirection * m_xDirection;
                if (fDot > Asura_Maths::Cosine(m_fDirectionTolerance))
                {
                    bDirectionTestPassed = true;
                }
            }
        }

        const bool bCanTestForKeyPress = m_bIsPlaced ? Sniper2_Actor_HUDHandler::IsCarryingPart() : true;
        if ((bDirectionTestPassed || !m_bUseDirection) && bCanTestForKeyPress)
        {
            if (bControlActive)
            {
                if (Sniper2_Game_Core::GetPlayer() != NULL)
                {
                    Sniper2_ClientEntity_Actor *pxTriggering = Sniper2_ClientEntity_Actor::FindEntity(Sniper2_Game_Core::GetPlayer()->GetPuppetGuid());
                    if (pxTriggering != NULL)
                    {
                        if (!m_bSearching && !pxTriggering->IsIncapacitated())
                        {
                            if (pxTriggering->IsProned())
                            {
                                pxTriggering->SetStance(SNIPER2_CROUCH, false);
                                pxTriggering->SetProneToTriggerTransitionPending(true);
                                m_bWaitForCrouch = true;
                            }
                            else if (!pxTriggering->IsProneToTriggerTransitionPending() && m_bWaitForCrouch)
                            {
                                m_bWaitForCrouch = false;
                            }

                            if (!m_bWaitForCrouch)
                            {
                                OnStartSearch(Sniper2_Game_Core::GetPlayer()->GetPuppetGuid(), true);
                            }
                        }

                        if (m_bSearching)
                        {
                            Sniper2_Actor_HUDHandler::ShowSearchProgressBar(m_bIsPlaced);
                            Sniper2_Actor_HUDHandler::SetSearchProgress(m_fCurrentHoldTimer / m_fMaxHoldTime);
                            m_fCurrentHoldTimer += Asura_Timers::GetGameTimeSlice();
                            if (m_fCurrentHoldTimer >= m_fMaxHoldTime)
                            {
                                m_bTrigger = true;
                            }

                            if (pxTriggering->IsIncapacitated())
                            {
                                OnCancelSearch();
                            }
                        }
                    }
                }
            }
            else
            {
                if (m_bSearching)
                {
                    OnCancelSearch();
                }
                else
                {
                    Sniper2_ClientEntity_Actor *pxTriggering = Sniper2_ClientEntity_Actor::FindEntity(Sniper2_Game_Core::GetPlayer()->GetPuppetGuid());
                    if (pxTriggering != NULL && !pxTriggering->IsIncapacitated())
                    {
                        if (Asura_HashedLocalisedText::IsValidString(m_uPromptTextPage, m_uPromptTextHash) && Sniper2_Actor_HUDPromptHandler::CanRenderPromptForButtonPress(Sniper2_Actor_InputHandler::SEARCH))
                        {
                            const wchar_t *szString = Asura_HashedLocalisedText::GetString(m_uPromptTextPage, m_uPromptTextHash);
                            Sniper2_Actor_HUDPromptHandler::AddPrompt(HP_TYPE_ACTION, HP_ID_MAX_SUPPORT_BY_MESSAGE, szString, ASURA_GUID_UNREGISTERED);
                        }
                    }
                }
            }
            return true;
        }
    }
    return false;
}











// match: 0x01521AD0
void Sniper2_ClientEntity_SearchTrigger::OnStartSearch(unsigned int uSearchingEntity, const bool bSearchActiveFromThisEntity)
{
    if (!m_bSearching)
    {
        m_bSearching = true;
        m_uSearchingEntity = uSearchingEntity;
        if (bSearchActiveFromThisEntity)
        {
            SendStartSearchMessage();
        }
    }
    else if (m_uSearchingEntity != uSearchingEntity)
    {
        Sniper2_Actor_HUDHandler::SetCarryingPart(false);
        Sniper2_Actor_HUDHandler::HideSearchProgressBar();
        Sniper2_Actor_HUDHandler::SetSearchProgress(0.0f);
        m_uSearchingEntity = uSearchingEntity;
    }
}






// match: 0x01521C10
void Sniper2_ClientEntity_SearchTrigger::OnCancelSearch()
{
    if (m_bSearching)
    {
        m_bSearching = false;
        if (Sniper2_Game_Core::GetPlayer() != NULL)
        {
            if (m_uSearchingEntity == Sniper2_Game_Core::GetPlayer()->GetPuppetGuid())
            {
                if (m_bIsSearched)
                {
                    Sniper2_Actor_HUDHandler::SetCarryingPart(false);
                }
                Sniper2_Actor_HUDHandler::HideSearchProgressBar();
                Sniper2_Actor_HUDHandler::SetSearchProgress(0.0f);
                SendCancelSearchMessage();
            }
        }
        m_fCurrentHoldTimer = 0.0f;
        m_uSearchingEntity = ASURA_GUID_UNREGISTERED;
    }
}



// match: 0x01521CF0
void Sniper2_ClientEntity_SearchTrigger::OnTrigger()
{
    if (!m_bHasAlreadyTriggered && m_bSearching)
    {
        PARENT::OnTrigger();
        m_bSearching = false;
        m_fCurrentHoldTimer = 0.0f;
        if (Sniper2_Game_Core::GetPlayer() != NULL)
        {
            if (m_uSearchingEntity == Sniper2_Game_Core::GetPlayer()->GetPuppetGuid())
            {
                Sniper2_Actor_HUDHandler::SetCarryingPart(m_bIsSearched);
                Sniper2_Actor_HUDHandler::HideSearchProgressBar();
                Sniper2_Actor_HUDHandler::SetSearchProgress(0.0f);
                if (Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_BOMBINGRUN) {
                    if (UsedForPlacingParts()) {
                        Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_PARTSCOLLECTED, 1);
                    }
                }
            }
        }
    }
}

// match: 0x01521E40
void Sniper2_ClientEntity_SearchTrigger::OnUnTrigger()
{
    PARENT::OnUnTrigger();
    m_bSearching = false;
    m_fCurrentHoldTimer = 0.0f;
    m_uSearchingEntity = ASURA_GUID_UNREGISTERED;
}
