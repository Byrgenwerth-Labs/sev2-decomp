#include "Asura_ClientEntity_CutsceneController.h"
#include "Animation/Asura_Hierarchy.h"
#include "Cutscene/Asura_Cutscene.h"
#include "Cutscene/Asura_Cutscene_Actor.h"
#include "Cutscene/Asura_Cutscene_System.h"
#include "Entity/StaticMessages/Cutscene/Asura_Message_Cutscene_SetCamera.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"

























// match: 0x00DAD110
Asura_ClientEntity_CutsceneController::Asura_ClientEntity_CutsceneController(unsigned short usClassification)
    : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED), Asura_Entity_Renderable(usClassification)
{
    m_bInitialised = false;
    m_bPlaying = false;
    m_uCutsceneHash = 0;
    m_pxCutscene = NULL;
}
// match: 0x00DAD230
Asura_ClientEntity_CutsceneController::~Asura_ClientEntity_CutsceneController()
{
    if (m_uCutsceneHash != 0) {
        Asura_Cutscene *pxCutscene = Asura_Cutscene_System::GetCutsceneByHash(m_uCutsceneHash);
        if (pxCutscene != NULL && pxCutscene->IsPlaying()) {




            ASURA_ASSERT(pxCutscene == m_pxCutscene, "Found a different cutscene from expected one");
            pxCutscene->Finish();
        }
    }
    Asura_Entity_Client::RemoveFromUpdateableClientList(this);
}

// match: 0x00DAD3F0
void Asura_ClientEntity_CutsceneController::Update()
{
    ASURA_ASSERT(m_pxCutscene, "NULL cutscene pointer!");
    if (m_bPlaying) {
        if (m_pxCutscene != NULL && m_pxCutscene->IsPlaying()) {
            m_pxCutscene->Update(-1.0f);
        } else {
            m_bPlaying = false;
            Asura_Message *pxMsg = Asura_Network::CreateMessage(ASURA_MSG_DEACTIVATE, 0, 0, NULL);
            Send(pxMsg, GetGuid());
            Asura_Entity_Client::RemoveFromUpdateableClientList(this);
        }
    }
}

















// match: 0x00DAD570
void Asura_ClientEntity_CutsceneController::Render()
{
    ASURA_ASSERT(m_pxCutscene, "NULL cutscene pointer!");
    if (m_bPlaying && m_pxCutscene != NULL) {
        if (m_pxCutscene->IsPlaying()) {
            m_pxCutscene->Render();
        }
    }
}



// match: 0x00DAD670
void Asura_ClientEntity_CutsceneController::SetTexturePriority()
{
    if (m_bPlaying && m_pxCutscene != NULL) {
        if (m_pxCutscene->IsPlaying()) {
            m_pxCutscene->SetTexturePriority();
        }
    }
}



// match: 0x00DAD710
void Asura_ClientEntity_CutsceneController::GetLineOfSightAABB(Asura_Bounding_Box &xAABB) const
{
    if (m_pxCutscene == NULL) {
        xAABB.Zero();
        return;
    }
    m_pxCutscene->GetCoarseBoundingBox(xAABB);
}


// match: 0x00DAD810
// stop: CRC relocation CRC only (data CRC 0x622494AE exact, all switch $LN labels exact; 5 ucIgnore scope numbers)
bool Asura_ClientEntity_CutsceneController::HandleMessage(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(pxMessage, "");
    if (pxMessage == NULL) return false;


    switch (pxMessage->GetMsgID()) {
    default:
        break;
    case ASURA_MSG_CUTSCENECONTROLLER_PROFILE_CUTSCENE:
    case ASURA_MSG_CUTSCENECONTROLLER_ACTIVATE:
        {
            const Asura_Msg_ActivateCutscene *pxData = static_cast<const Asura_Msg_ActivateCutscene *>(pxMessage->GetData());
            if (!m_bInitialised) {
                m_pxCutscene = Asura_Cutscene_System::GetCutsceneByHash(pxData->m_uHash);
                m_uCutsceneHash = pxData->m_uHash;
                if (m_pxCutscene == NULL) {
                    return false;
                }









                ASURA_ASSERT(m_pxCutscene!=NULL, "Unable to find cutscene");
                m_bInitialised = true;
            }












            ASURA_ASSERT(!m_pxCutscene->IsPlaying(), "cutscene already playing when activated");
            if (!m_pxCutscene->IsPlaying()) {
                bool bProfile = (pxMessage->GetMsgID() == ASURA_MSG_CUTSCENECONTROLLER_PROFILE_CUTSCENE);
                float fTimer = 0.0f;
                if (!bProfile) {
                    fTimer = pxData->m_fTimer;
                }

                const bool bSkipMessagesAfterLoad = ((pxData->m_ucFlags & Asura_Msg_ActivateCutscene::FLAG_SKIP_MESSSAGES_AFTER_LOAD) != 0);
                const bool bOldUseSoundTrack = m_pxCutscene->UseSoundTrack;
                const bool bOldCameraDisable = Asura_ClientCutscene_Actor_Camera::Disable;

                if (bSkipMessagesAfterLoad && (fTimer >= m_pxCutscene->CutsceneEndTime) && (m_pxCutscene->CutsceneEndTime != 0.0f) && ((m_pxCutscene->m_iCutsceneFlags & 2) == 0)) {
                    m_pxCutscene->UseSoundTrack = false;
                    Asura_ClientCutscene_Actor_Camera::Disable = true;
                }

                const bool bDoInitialUpdate = (fTimer == 0.0f);
                m_pxCutscene->Initialise(bDoInitialUpdate);
                m_pxCutscene->m_uEnabledEvents = pxData->m_uEnabledEvents;
                m_pxCutscene->SetProfiling(bProfile);
                m_bPlaying = true;
                Asura_Entity_Client::AddToUpdateableClientList(this);

                if (fTimer != 0.0f) {
                    m_pxCutscene->m_bSkipMessagesAfterLoad = bSkipMessagesAfterLoad;
                    m_pxCutscene->AdvanceToTime(fTimer);
                    m_pxCutscene->m_bSkipMessagesAfterLoad = false;
                }

                if (bSkipMessagesAfterLoad) {
                    m_pxCutscene->UseSoundTrack = bOldUseSoundTrack;
                    Asura_ClientCutscene_Actor_Camera::Disable = bOldCameraDisable;
                }
            }
            return true;
        }
    case ASURA_MSG_DEACTIVATE:
        if (m_pxCutscene != NULL) {
            if (m_pxCutscene->IsPlaying()) {
                m_pxCutscene->Finish();
                m_bPlaying = false;
            }
        }
        Asura_Entity_Client::RemoveFromUpdateableClientList(this);
        return true;
    case ASURA_MSG_CUTSCENECONTROLLER_CLIENTUPDATE:





























        ASURA_ASSERT(0, "Unable to find cutscene");
        return true;
    case ASURA_MSG_CUTSCENECONTROLLER_UPDATEEVENTSTATE:
        if (m_pxCutscene != NULL) {
            const Asura_Message_CutsceneEventState *pxCutsceneMessage = static_cast<const Asura_Message_CutsceneEventState *>(pxMessage->GetData());
            m_pxCutscene->m_uEnabledEvents = pxCutsceneMessage->m_uEnabledEvents;
        }
        return true;
    case ASURA_MSG_CUTSCENE_SETCAMERA:
        {
            const Asura_Message_Cutscene_SetCamera *pxCutsceneMessage = static_cast<const Asura_Message_Cutscene_SetCamera *>(pxMessage->GetData());
            if (m_pxCutscene != NULL && m_pxCutscene->IsPlaying() && pxCutsceneMessage->m_uCameraHash != 0) {
                m_pxCutscene->SetActiveCameraByHash(pxCutsceneMessage->m_uCameraHash);
            }
            return true;
        }
    }










    ASURA_ASSERT(0, "Unhandled message");
    return false;
}
