#include "Entity/Triggers/Sniper2_ClientEntity_InteractionTrigger.h"
#include "Entity/Triggers/Sniper2_ServerEntity_InteractionTrigger.h"
#include "Actor/Sniper2_Actor_HUDPromptHandler.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Sniper2_Game_Core.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Network/Sniper2_Player.h"













// data: 0x01E63F88
Asura_Hashed_List<Sniper2_ClientEntity_InteractionTrigger> Sniper2_ClientEntity_InteractionTrigger::s_xList(3u, false);








// match: 0x0151F110
Sniper2_ClientEntity_InteractionTrigger::Sniper2_ClientEntity_InteractionTrigger(unsigned short uClassification, unsigned int uGuid)
    : Asura_Entity(uClassification, uGuid)
    , PARENT(uClassification, uGuid)
    , m_bUseDirection(false)
    , m_fDirectionTolerance(0.0f)
    , m_xDirection(0.0f, 0.0f, 0.0f)
    , m_uPromptTextPage(0u)
    , m_uPromptTextHash(0u)
    , m_bTrigger(false)
    , m_bWaitForCrouch(false)
{
    s_xList.AddToList(this, true);
}
// match: 0x0151F280
Sniper2_ClientEntity_InteractionTrigger::~Sniper2_ClientEntity_InteractionTrigger()
{
    s_xList.RemoveFromList(this);
}
// match: 0x0151F330
Asura_Entity *Sniper2_ClientEntity_InteractionTrigger::CreateFromCreateMessage(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(pxMessage, "No message to create from!");
    if (pxMessage == NULL) {
        return NULL;
    }

    ASURA_ASSERT(pxMessage->GetMsgID() == ASURA_MSG_CLIENTCREATE, "can only create from create message");
    if (pxMessage->GetMsgID() != ASURA_MSG_CLIENTCREATE) {
        return NULL;
    }


    Sniper2_ClientEntity_InteractionTrigger *pxTrigger = new Sniper2_ClientEntity_InteractionTrigger(32794, pxMessage->GetFromGuid());
    if (pxTrigger != NULL) {
        pxTrigger->HandleMessage(pxMessage);
    }

    return pxTrigger;
}

// match: 0x0151F560
void Sniper2_ClientEntity_InteractionTrigger::ReadFromClientCreateStream(Asura_Chunk_Stream &xStream)
{
    PARENT::ReadFromClientCreateStream(xStream);
    xStream >> m_bUseDirection;
    float fToleranceInDeg = 0.0f;
    xStream >> fToleranceInDeg;
    m_fDirectionTolerance = Asura_Maths::DegToRad(fToleranceInDeg);
    xStream >> m_xDirection;
    xStream >> m_uPromptTextPage;
    xStream >> m_uPromptTextHash;
}

// match: 0x0151F6C0
bool Sniper2_ClientEntity_InteractionTrigger::ShouldTrigger()
{
    if (m_bWaitForCrouch) {
        const Sniper2_ClientEntity_Actor *pxActor = Sniper2_Game_Core::GetPlayerActor();
        if (pxActor != NULL) {
            return !pxActor->IsProneToTriggerTransitionPending();
        }
    }
    return m_bTrigger;
}

// match: 0x0151F790
bool Sniper2_ClientEntity_InteractionTrigger::CanBeTriggered()
{
    if ((IsVolumeOccupied() || m_bTriggerOnNotOccupied) && !m_bHasAlreadyTriggered) {
        bool bDirectionTestPassed = false;
        if (m_bUseDirection) {
            const Sniper2_ClientEntity_Actor *pxActor = Sniper2_Game_Core::GetPlayerActor();
            if (pxActor != NULL) {
                Asura_AVector3 xTemp;
                pxActor->GetAimDirection(xTemp);
                Asura_Vector_3 xPlayerDirection(xTemp);
                xPlayerDirection.y = 0.0f;
                xPlayerDirection.Normalise();
                float fDot = xPlayerDirection * m_xDirection;
                if (fDot > Asura_Maths::Cosine(m_fDirectionTolerance)) {
                    bDirectionTestPassed = true;
                }
            }
        }
        if (bDirectionTestPassed || !m_bUseDirection) {
            if (Asura_HashedLocalisedText::IsValidString(m_uPromptTextPage, m_uPromptTextHash) &&
                Sniper2_Actor_HUDPromptHandler::CanRenderPromptForButtonPress(45u)) {
                const wchar_t *szString = Asura_HashedLocalisedText::GetString(m_uPromptTextPage, m_uPromptTextHash);
                Sniper2_Actor_HUDPromptHandler::AddPrompt(HP_TYPE_ACTION, HP_ID_MAX_SUPPORT_BY_MESSAGE, szString, 999u);
            }
            return true;
        }
    }
    return false;
}

// match: 0x0151FAE0
bool Sniper2_ClientEntity_InteractionTrigger::ShouldUnTrigger()
{
    bool bShouldUntrigger = m_bTriggerOnNotOccupied ? IsVolumeOccupied() : !IsVolumeOccupied();
    return bShouldUntrigger && m_bHasAlreadyTriggered;
}

// match: 0x0151FBE0
bool Sniper2_ClientEntity_InteractionTrigger::IsVolumeOccupied()
{
    if (Sniper2_Game_Core::GetPlayerActor()) {
        const Sniper2_ClientEntity_Actor *pxActor = Sniper2_Game_Core::GetPlayerActor();
        if (Contains(pxActor->GetCurrentPosition())) {
            return true;
        }
    }
    return false;
}



























// match: 0x0151FCA0
void Sniper2_ClientEntity_InteractionTrigger::OnTrigger()
{
    ASURA_ASSERTF(Sniper2_Game_Core::GetPlayer(), "The interaction trigger '%u' has triggered but the local player instance cannot be found.", GetGuid());
    if (!m_bHasAlreadyTriggered && Sniper2_Game_Core::GetPlayer()) {
        m_bHasAlreadyTriggered = 1;
        if (m_bWaitForCrouch) {
            m_bWaitForCrouch = false;
        }
        if (m_bTrigger) {
            Sniper2_ClientEntity_Actor *pxTriggering = Sniper2_ClientEntity_Actor::FindEntity(Sniper2_Game_Core::GetPlayer()->GetPuppetGuid());
            if (pxTriggering != NULL) {
                if (pxTriggering->IsProned()) {
                    pxTriggering->SetStance(SNIPER2_CROUCH, false);
                    pxTriggering->SetProneToTriggerTransitionPending(true);
                    m_bWaitForCrouch = true;
                }
            }
            if (m_bWaitForCrouch) {
                m_bHasAlreadyTriggered = 0;
            } else {
                m_bTrigger = false;
                Asura_Message *pxMessage = Asura_Network::CreateMessage(5, 4u, 0, NULL);
                if (pxMessage != NULL) {
                    Sniper2_Message_Interaction_Trigger_Triggered *pxData = static_cast<Sniper2_Message_Interaction_Trigger_Triggered *>(pxMessage->GetData());
                    pxData->SetTriggeringEntity(Sniper2_Game_Core::GetPlayer()->GetPuppetGuid());
                    pxMessage->UseGuaranteedDelivery();
                    Send(pxMessage, GetGuid());
                }
            }
        }
    }
    Sniper2_Actor_HUDPromptHandler::RemovePrompt(HP_ID_MAX_SUPPORT_BY_MESSAGE, GetGuid());
}

// match: 0x0151FFE0
void Sniper2_ClientEntity_InteractionTrigger::OnUnTrigger()
{
    if (m_bHasAlreadyTriggered) {
        m_bHasAlreadyTriggered = 0;
        Asura_Message *pxMessage = Asura_Network::CreateMessage(10, 0u, 0, NULL);
        if (pxMessage != NULL) {
            pxMessage->UseGuaranteedDelivery();
            Send(pxMessage, GetGuid());
        }
    }
}
