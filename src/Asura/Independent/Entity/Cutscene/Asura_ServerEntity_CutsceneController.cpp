#include "Entity/Cutscene/Asura_ServerEntity_CutsceneController.h"

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Timers.h"
#include "Cutscene/Asura_Cutscene.h"
#include "Cutscene/Asura_Cutscene_System.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/Cutscene/Asura_ClientEntity_CutsceneController.h"
#include "Entity/StaticMessages/Cutscene/Asura_Message_ActivateCutsceneWithTime.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"

























enum { CHUNK_VERSION = 7 };
// data: 0x01BA2A3C
Asura_Hashed_List<Asura_ServerEntity_CutsceneController> Asura_ServerEntity_CutsceneController::s_xList(4);


// match: 0x00DAE0F0
// Asura_ServerEntity_CutsceneController::Asura_ServerEntity_CutsceneController
Asura_ServerEntity_CutsceneController::Asura_ServerEntity_CutsceneController(unsigned short usClassification, const Asura_String &cutsceneName, unsigned int guid)
    : PARENT(usClassification, guid)
{
    s_xList.AddToList(this, true);

    CutsceneName = cutsceneName;
    m_uStateFlags = 0;
    m_uCheckStartActiveFlag = 1;
    m_fTimer = 0.0f;
    m_uEnabledEvents = 0xFFFFFFFF;

    SetNeverUpdateClient();
}


// match: 0x00DAE290
// Asura_ServerEntity_CutsceneController::Asura_ServerEntity_CutsceneController
Asura_ServerEntity_CutsceneController::Asura_ServerEntity_CutsceneController(unsigned short usClassification, unsigned int guid)
    : PARENT(usClassification, guid), m_uStateFlags(0), m_uEnabledEvents(0xFFFFFFFF), m_fTimer(0.0f)
{
    s_xList.AddToList(this, true);

    m_uCheckStartActiveFlag = 1;

    SetNeverUpdateClient();
}

// match: 0x00DAE370
// Asura_ServerEntity_CutsceneController::~Asura_ServerEntity_CutsceneController
Asura_ServerEntity_CutsceneController::~Asura_ServerEntity_CutsceneController()
{


    if (m_uPlaying)
    {
        Asura_Cutscene *pxCutscene = Asura_Cutscene_System::GetCutscene(CutsceneName.GetString());
        if (pxCutscene != NULL && pxCutscene->PlaysOnServer && pxCutscene->IsPlaying())
        {
            pxCutscene->Finish();
        }
    }

    s_xList.RemoveFromList(this);
}
// match: 0x00DAE460
Asura_Entity *Asura_ServerEntity_CutsceneController::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_CutsceneController(3, uGuid);
}
// match: 0x00DAE510
// stop: bytes identical; reloc CRC only (ucIgnore scope ordinals/LN labels), crcsolve: no solution in the window
bool Asura_ServerEntity_CutsceneController::HandleMessage(const Asura_Message *pxMessage) {
    ASURA_ASSERT(pxMessage, "");
    if (!pxMessage) { return false; }

    switch (pxMessage->GetMsgID()) {


    case ASURA_MSG_CUTSCENECONTROLLER_REQ_PROFILE_CUTSCENE:
        {
            const unsigned int uCutsceneHash = Asura_GetHashID(CutsceneName.GetString());
            Asura_Cutscene *pxCutscene = Asura_Cutscene_System::GetCutsceneByHash(uCutsceneHash);
            ASURA_ASSERT(pxCutscene, "Failed to find cutscene");
            if (pxCutscene == NULL) { break; }


            if (pxCutscene != NULL && pxCutscene->PlaysOnServer) {

                ASURA_ASSERT(false, "Not implemented.");

            } else {

                Asura_Message *pxMsg = Asura_Network::CreateMessage(ASURA_MSG_CUTSCENECONTROLLER_PROFILE_CUTSCENE, sizeof(Asura_Msg_ActivateCutscene), 0, NULL);
                if (pxMsg == NULL) { break; }

                Asura_Msg_ActivateCutscene *pxData = static_cast<Asura_Msg_ActivateCutscene *>(pxMsg->GetData());
                if (pxData != NULL) {

                    pxData->m_uHash = uCutsceneHash;
                    pxData->m_ucFlags = 0;

                    if (pxCutscene->m_iCutsceneFlags & 8) {

                        pxData->m_ucFlags |= Asura_Msg_ActivateCutscene::FLAG_STARTS_ACTIVE;
                    }

                    pxData->m_fTimer = 0.0f;
                    pxData->m_uEnabledEvents = pxCutscene->m_uEnabledEvents;
                }

                pxMsg->To = 2;
                pxMsg->From = GetGuid();

                Asura_Network::Send(pxMsg, true, true);
            }
            return true;
        }
    case ASURA_MSG_ACTIVATECUTSCENEWITHTIME:
        {
            const Asura_Message_ActivateCutsceneWithTime *pxCutsceneMessage = static_cast<const Asura_Message_ActivateCutsceneWithTime *>(pxMessage->GetData());
            if (!m_uDisabled) {

                UpdatePlayingFlag();
                if (!m_uPlaying) {

                    Activate(false, pxCutsceneMessage->GetStartTime());
                }
            }
            return true;
        }

    case ASURA_MSG_ACTIVATE:
        {
            if (!m_uDisabled) {

                UpdatePlayingFlag();
                if (!m_uPlaying) {

                    Activate(false, 0.0f);
                }
            }
            return true;
        }
    case ASURA_MSG_DEACTIVATE:
        {
            if (!m_uDisabled) {


                Asura_Cutscene *pxCutscene = Asura_Cutscene_System::GetCutscene(CutsceneName.GetString());
                ASURA_ASSERT(pxCutscene, "failed to find cutscene");
                if (pxCutscene != NULL && pxCutscene->PlaysOnServer) {

                    pxCutscene->Finish();

                } else {

                    Asura_Message *pxMsg = Asura_Network::CreateMessage(ASURA_MSG_DEACTIVATE, 0, 0, NULL);
                    Send(pxMsg, 2);
                }
                m_uPlaying = 0;
            }
            return true;
        }
    case ASURA_MSG_CUTSCENE_ENABLEEVENT:
    case ASURA_MSG_CUTSCENE_DISABLEEVENT:
        {

            const Asura_Message_CutsceneEventID *pxCutsceneMessage = static_cast<const Asura_Message_CutsceneEventID *>(pxMessage->GetData());
            const unsigned int uEventBit = 1 << (pxCutsceneMessage->m_iEventID - 1);


            if (pxMessage->GetMsgID() == ASURA_MSG_CUTSCENE_ENABLEEVENT)
                m_uEnabledEvents |= uEventBit;
            else
                m_uEnabledEvents &= ~uEventBit;


            Asura_Cutscene *pxCutscene = Asura_Cutscene_System::GetCutscene(CutsceneName.GetString());
            ASURA_ASSERT(pxCutscene, "failed to find cutscene");

            if (pxCutscene != NULL && pxCutscene->PlaysOnServer) {


                pxCutscene->m_uEnabledEvents = m_uEnabledEvents;

            } else {


                Asura_Message *pxCurrentStateMessage = Asura_Network::CreateMessage(ASURA_MSG_CUTSCENECONTROLLER_UPDATEEVENTSTATE, sizeof(Asura_Message_CutsceneEventState), 0, NULL);
                Asura_Message_CutsceneEventState *pxData = static_cast<Asura_Message_CutsceneEventState *>(pxCurrentStateMessage->GetData());
                pxData->m_uEnabledEvents = m_uEnabledEvents;

                pxCurrentStateMessage->To = 2;
                pxCurrentStateMessage->From = GetGuid();

                Asura_Network::Send(pxCurrentStateMessage, true, true);
            }
            return true;
        }
    case ASURA_MSG_CUTSCENE_SETCAMERA:
        {

            const Asura_Message_Cutscene_SetCamera *pxCutsceneMessage = static_cast<const Asura_Message_Cutscene_SetCamera *>(pxMessage->GetData());

            Asura_Cutscene *pxCutscene = Asura_Cutscene_System::GetCutscene(CutsceneName.GetString());
            ASURA_ASSERT(pxCutscene, "failed to find cutscene");

            if (pxCutscene != NULL && pxCutscene->PlaysOnServer) {


                if (pxCutscene->IsPlaying() && pxCutsceneMessage->m_uCameraHash != 0) {

                    pxCutscene->SetActiveCameraByHash(pxCutsceneMessage->m_uCameraHash);
                }

            } else {


                Asura_Network::Forward(pxMessage, 2, GetGuid(), false, true);
            }
            return true;
        }
    }






    ASURA_ASSERT(0, "Unhandled message");
    return false;



}



















































































// match: 0x00DAEDF0
void Asura_ServerEntity_CutsceneController::Activate(bool bCutsceneStartsActive, float fTimer)
{
    if (m_uDisabled) return;


    const unsigned int uCutsceneHash = Asura_GetHashID(CutsceneName.GetString());


    Asura_Cutscene *pxCutscene = Asura_Cutscene_System::GetCutsceneByHash(uCutsceneHash);
    ASURA_ASSERT(pxCutscene, "failed to find cutscene");
    if (pxCutscene == NULL) { return; }

    if (m_uTriggerMessagesOnly) {

        if (pxCutscene != NULL) {


            pxCutscene->m_uEnabledEvents = m_uEnabledEvents;
            pxCutscene->SendAllMessages();
        }

    } else {

        if (pxCutscene != NULL && pxCutscene->PlaysOnServer) {

            const bool bPlaying = pxCutscene->IsPlaying();
            ASURA_ASSERTF(!bPlaying, "cutscene '%s' already playing when activated", pxCutscene->CutsceneName.GetString());
            if (!bPlaying) {










                pxCutscene->Initialise(true);
                pxCutscene->m_uEnabledEvents = m_uEnabledEvents;


                if (fTimer != 0.0f) {

                    pxCutscene->AdvanceToTime(fTimer);
                }
            }

        } else {


            Asura_Message *m = Asura_Network::CreateMessage(ASURA_MSG_CUTSCENECONTROLLER_ACTIVATE, sizeof(Asura_Msg_ActivateCutscene), 0, NULL);
            Asura_Msg_ActivateCutscene *pxData = static_cast<Asura_Msg_ActivateCutscene *>(m->GetData());

            pxData->m_uHash = uCutsceneHash;
            pxData->m_ucFlags = 0;

            if (bCutsceneStartsActive) {

                pxData->m_ucFlags |= Asura_Msg_ActivateCutscene::FLAG_STARTS_ACTIVE;
            }
            if (m_uSkipMessagesAfterLoad) {

                pxData->m_ucFlags |= Asura_Msg_ActivateCutscene::FLAG_SKIP_MESSSAGES_AFTER_LOAD;
            }

            pxData->m_fTimer = fTimer;
            pxData->m_uEnabledEvents = m_uEnabledEvents;

            m->To = 2;
            m->From = GetGuid();

            Asura_Network::Send(m, true, true);
        }

        m_uPlaying = 1;

        SetNeverUpdates(false);

        if (pxCutscene != NULL) {


            m_fTimer = pxCutscene->Timer;

        } else {

            m_fTimer = fTimer;
        }
    }
    m_uCheckForCutsceneRestartAfterLoad = 0;
    m_uSkipMessagesAfterLoad = 0;
}
// match: 0x00DAF190
void Asura_ServerEntity_CutsceneController::Update()
{
    if (m_uPlaying) {

        m_fTimer += Asura_Timers::GetGameTimeSlice();
    }



    if (m_uCheckStartActiveFlag) {

        m_uCheckStartActiveFlag = 0;
        const unsigned int uCutsceneHash = Asura_GetHashID(CutsceneName.GetString());

        Asura_Cutscene *pxCutscene = Asura_Cutscene_System::GetCutsceneByHash(uCutsceneHash);
        ASURA_ASSERT(pxCutscene, "failed to find cutscene");
        if (pxCutscene == NULL) { return; }

        if (pxCutscene->m_iCutsceneFlags & 8) {

            Activate(true, 0.0f);
        }
    }




    if (m_uCheckForCutsceneRestartAfterLoad) {




        m_uCheckForCutsceneRestartAfterLoad = 0;
        if (m_uPlaying) {

            Activate(false, m_fTimer);
        }
        m_uSkipMessagesAfterLoad = 0;
    }


    if (!m_uPlaying) {


        SetNeverUpdates(true);
    }
}


















// match: 0x00DAF360
// Asura_ServerEntity_CutsceneController::WriteToChunkStream
void Asura_ServerEntity_CutsceneController::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_ServerEntity_CutsceneController *pxHack = const_cast<Asura_ServerEntity_CutsceneController *>(this);
    const unsigned int uChunkVersion = 7;




    pxHack->UpdatePlayingFlag();

    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xStateFlagsBitfield(m_uStateFlags);




    xStateFlagsBitfield.Add(m_uCheckStartActiveFlag, 1);
    xStateFlagsBitfield.Add(m_uDisabled, 1);
    xStateFlagsBitfield.Add(m_uManuallyDisabled, 1);
    xStateFlagsBitfield.Add(m_uPlaying, 1);
    xStateFlagsBitfield.Add(m_uCheckForCutsceneRestartAfterLoad, 1);
    xStateFlagsBitfield.Add(m_uTriggerMessagesOnly, 1);
    xStateFlagsBitfield.Add(m_uSkipMessagesAfterLoad, 1);



    xStream << uChunkVersion;


    PARENT::WriteToChunkStream(xStream);



    xStream << CutsceneName;
    xStream << xStateFlagsBitfield;
    xStream << m_fTimer;
    xStream << m_uEnabledEvents;
}
// match: 0x00DAF550
void Asura_ServerEntity_CutsceneController::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{

    unsigned int uVersion;
    xStream >> uVersion;
    ASURA_ASSERT(CHUNK_VERSION >= uVersion, "Chunk version is too new; your code is out of date wrt this data.");

    if (uVersion >= 7) {
        PARENT::ReadFromChunkStream(xStream);
    }
    xStream >> CutsceneName;

    m_uStateFlags = 0;
    if (uVersion >= 1) {

        xStream >> m_uStateFlags;

        if (uVersion == 1) {


            const bool bStartActive = m_uCheckStartActiveFlag;
            m_uStateFlags = 0;
            m_uCheckStartActiveFlag = bStartActive;
        } else if (uVersion == 2) {


            m_uManuallyDisabled = 0;
        }

    } else {

        m_uCheckStartActiveFlag = 1;
    }

    if (uVersion >= 4) {

        xStream >> m_fTimer;

    } else {

        m_fTimer = 0.0f;
    }
    if (uVersion >= 5) {

        xStream >> m_uEnabledEvents;
    }
    if (uVersion < 6) {


        m_uEnabledEvents = 0xFFFFFFFF;
    }






    Asura_Cutscene *pxCutscene = Asura_Cutscene_System::GetCutscene(CutsceneName.GetString());
    if (pxCutscene != NULL) {

        pxCutscene->m_uEnabledEvents = m_uEnabledEvents;
    }





    m_uCheckForCutsceneRestartAfterLoad = m_uPlaying;
    m_uSkipMessagesAfterLoad = 0;
}



// match: 0x00DAF7E0
void Asura_ServerEntity_CutsceneController::SetDisabled(bool bDisable)
{
    if (!bDisable && m_uManuallyDisabled) {

        m_uManuallyDisabled = bDisable;
        m_uDisabled = bDisable;

    } else if (bDisable) {

        m_uManuallyDisabled = bDisable;
        m_uDisabled = bDisable;
    }
}


// match: 0x00DAF8D0
void Asura_ServerEntity_CutsceneController::UpdatePlayingFlag()
{
    if (m_uPlaying && !m_uCheckForCutsceneRestartAfterLoad) {


        const unsigned int uCutsceneHash = Asura_GetHashID(CutsceneName.GetString());

        Asura_Cutscene *pxCutscene = Asura_Cutscene_System::GetCutsceneByHash(uCutsceneHash);
        ASURA_ASSERT(pxCutscene, "failed to find cutscene");
        if (pxCutscene == NULL) { return; }

        if (pxCutscene->PlaysOnServer) {


            m_uPlaying = pxCutscene->IsPlaying();


            if (pxCutscene->IsPlaying()) {

                m_fTimer = pxCutscene->Timer;
            }
        } else {
            if (Asura_Network::IsClient()) {




                m_uPlaying = pxCutscene->IsPlaying();


                if (pxCutscene->IsPlaying()) {

                    m_fTimer = pxCutscene->Timer;
                }

            } else {


                if (!pxCutscene->WouldCutsceneBePlayingAtThisTime(m_fTimer)) {

                    m_uPlaying = 0;
                }
            }
        }
        if (!m_uPlaying) { m_fTimer = 0.0f; }

    }
}






















// match: 0x00DAFB20
// Asura_ServerEntity_CutsceneController::ReInitialise
void Asura_ServerEntity_CutsceneController::ReInitialise(float fTimer, unsigned int uEnabledEvents, bool bPlaying, bool bDisabled, bool bCheckStartActiveFlag)
{















    Asura_Cutscene *const pxCutscene = Asura_Cutscene_System::GetCutscene(CutsceneName.GetString());
    if (pxCutscene != NULL) {


        if (m_uPlaying && pxCutscene->IsPlaying()) {


            Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_DEACTIVATE, 0, 0, NULL);
            if (pxMessage != NULL) {

                pxMessage->SetFromGuid(GetGuid());
                pxMessage->SetToGuid(GetGuid());


                HandleMessage(pxMessage);
                Asura_Network::DestroyMessage(pxMessage);
            }
        }



        if (bCheckStartActiveFlag && (pxCutscene->m_iCutsceneFlags & 8)) {


            bPlaying = true;
        }
    }









    m_uCheckStartActiveFlag = 0;

    m_uCheckForCutsceneRestartAfterLoad = 0;
    m_uEnabledEvents = uEnabledEvents;

    m_fTimer = fTimer;
    m_uPlaying = (bPlaying != 0);
    m_uDisabled = (bDisabled != 0);

    if (bPlaying && !bDisabled) {






        m_uCheckForCutsceneRestartAfterLoad = 1;
        m_uSkipMessagesAfterLoad = 1;
    }
}
