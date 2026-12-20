#include "Entity/Triggers/Asura_ClientEntity_LookAtTrigger.h"
#include "Entity/Triggers/Asura_ServerEntity_LookAtTrigger.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Player.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_HashedList.h"

// data: 0x01A2DC50
static float dbg_fCreateRequestRegularity = 1.0f;

// data: 0x01BA3580
bool (__cdecl *Asura_ClientEntity_LookAtTrigger::s_pfnGetCanTriggerCallback)(int) = NULL;

































// match: 0x00E71DA0
Asura_ClientEntity_LookAtTrigger::Asura_ClientEntity_LookAtTrigger(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid)
    , Asura_Entity_Client(usClassification, uGuid)
    , m_fMaxDistance(0.0f)
    , m_fMinDistance(0.0f)
    , m_fMaxAngleOrEdgeDeadzone(0.0f)
    , m_fMinAngleOrCentreDeadzone(0.0f)
    , m_fInwardConeCosMaxAngle(1.0f)
    , m_uTriggeringTypes(0)
    , m_iSpecifiedPlayer(0)
    , m_xPosition(Asura_Maths::ZeroVector3)
    , m_xDirection(0.0f, 0.0f, 1.0f)
    , m_uLookAtFlags(0)
    , m_iNumberCurrentlyTriggering(0)
    , m_fUpdateTimer(dbg_fCreateRequestRegularity)
{
    Asura_Entity_Client::AddToUpdateableClientList(this);
}

// match: 0x00E71F80
Asura_ClientEntity_LookAtTrigger::~Asura_ClientEntity_LookAtTrigger()
{
}

// match: 0x00E72020
// stop: relocation CRC (bytes exact, $LN label numbering differs)
void Asura_ClientEntity_LookAtTrigger::Update()
{
    if (!m_bReceivedCreateMessage) {
        m_fUpdateTimer -= Asura_Timers::GetGameTimeSlice();
        if (m_fUpdateTimer <= 0.0f) {
            m_fUpdateTimer = dbg_fCreateRequestRegularity;
            Asura_Message *pxRequest = Asura_Network::CreateMessage(ASURA_MSG_CLIENT_REQUESTCREATEMSG, 0, 0, NULL);
            Send(pxRequest, GetGuid());
        }
    } else if (IsEntityActive()) {
        if ((m_uTriggeringTypes & 1) || m_uTriggeringTypes == 4) {
            m_fUpdateTimer -= Asura_Timers::GetGameTimeSlice();
            if (m_fUpdateTimer <= 0.0f) {
                m_fUpdateTimer += fLOOKAT_TRIGGER_UPDATE_TIME;
                int iPreviousCount = m_iNumberCurrentlyTriggering;
                m_iNumberCurrentlyTriggering = 0;

                Asura_Hashed_List_It<Asura_Entity_Player> xIt(Asura_Entity_Player::GetList(), true);
                int iCameraCount = 0;
                unsigned int uCurrentCamera = Asura_Camera::GetCameraIndex();
                while (!xIt.Done()) {
                    const Asura_Entity *pxEntity = xIt.GetCurrent();
                    xIt.Next();
                    if (iCameraCount < Asura_Camera::GetNumberOfCameras() && pxEntity != NULL) {
                        if ((m_uTriggeringTypes & 1) || pxEntity->GetGuid() == static_cast<unsigned int>(m_iSpecifiedPlayer + 1000)) {
                            if (s_pfnGetCanTriggerCallback == NULL || s_pfnGetCanTriggerCallback(iCameraCount)) {
                                Asura_Camera::SetCameraIndex(iCameraCount);
                                Asura_Vector_3 xCameraPosition(*Asura_Camera::GetPosition());
                                Asura_Vector_3 xCameraDirection;
                                Asura_Camera::GetForwardVector(xCameraDirection, false);

                                Asura_Vector_3 xCameraToTriggerDirection = m_xPosition - xCameraPosition;
                                float fCameraToTriggerDistance = xCameraToTriggerDirection.Normalise();

                                float fAdjustedMaxDistance = m_fMaxDistance;
                                float fAdjustedMinDistance = m_fMinDistance;
                                if (m_bAdjustForFOV) {
                                    float fFOVAdjustment = Asura_Camera::GetVerticalFieldOfView() * fLOOKAT_TRIGGER_ONE_OVER_STANDARD_FOV;
                                    fAdjustedMaxDistance /= fFOVAdjustment;
                                    fAdjustedMinDistance /= fFOVAdjustment;
                                }

                                if (fCameraToTriggerDistance > fAdjustedMaxDistance || fCameraToTriggerDistance < fAdjustedMinDistance) {
                                    if (m_bTriggerOnNotLooking) {
                                        m_iNumberCurrentlyTriggering++;
                                    }
                                    continue;
                                }

                                if (m_bUseScreenArea) {
                                    Asura_Vector_3 xScreenSpace(m_xPosition);
                                    Asura_Camera::ProjectWorldCoordsToScreenSpace(xScreenSpace, false);
                                    if (xScreenSpace.z <= 0.0f) {
                                        if (m_bTriggerOnNotLooking) {
                                            m_iNumberCurrentlyTriggering++;
                                        }
                                        continue;
                                    }
                                    float fActualFromCentreLivezone = (1.0f - m_fMaxAngleOrEdgeDeadzone) * 0.5f;
                                    float fActualCentreDeadzone = m_fMinAngleOrCentreDeadzone * 0.5f;
                                    float fXFromCentre = Asura_Maths::Abs(xScreenSpace.x - 0.5f);
                                    float fYFromCentre = Asura_Maths::Abs(xScreenSpace.y - 0.5f);
                                    if (fXFromCentre > fActualFromCentreLivezone || fYFromCentre > fActualFromCentreLivezone || (fXFromCentre < fActualCentreDeadzone && fYFromCentre < fActualCentreDeadzone)) {
                                        if (m_bTriggerOnNotLooking) {
                                            m_iNumberCurrentlyTriggering++;
                                        }
                                        continue;
                                    }
                                } else {
                                    float fCosAngle = xCameraDirection * xCameraToTriggerDirection;
                                    if (fCosAngle < m_fMaxAngleOrEdgeDeadzone || fCosAngle > m_fMinAngleOrCentreDeadzone) {
                                        if (m_bTriggerOnNotLooking) {
                                            m_iNumberCurrentlyTriggering++;
                                        }
                                        continue;
                                    }
                                }

                                if (m_fInwardConeCosMaxAngle < 1.0f) {
                                    float fCosOtherAngle = m_xDirection * (-xCameraToTriggerDirection);
                                    if (fCosOtherAngle < m_fInwardConeCosMaxAngle) {
                                        if (m_bTriggerOnNotLooking) {
                                            m_iNumberCurrentlyTriggering++;
                                        }
                                        continue;
                                    }
                                }

                                bool bLooking = !m_bUseLOS;
                                if (m_bUseLOS) {
                                    Asura_LOS_InputData xInput(xCameraPosition, xCameraToTriggerDirection, 0, fCameraToTriggerDistance);
                                    const Asura_LOS_OutputData *pxOutput = Asura_LOS::TestAgainstEnvironment(&xInput);
                                    if (!pxOutput->m_bHitEnvironment) {
                                        bLooking = true;
                                    }
                                }

                                const bool bTriggerOnNotLooking = static_cast<bool>(m_bTriggerOnNotLooking);
                                if (bLooking != bTriggerOnNotLooking) {
                                    m_iNumberCurrentlyTriggering++;
                                }
                            }
                        }
                    }
                    iCameraCount++;
                }

                Asura_Camera::SetCameraIndex(uCurrentCamera);

                if (iPreviousCount != m_iNumberCurrentlyTriggering) {
                    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_LOOKATTRIGGER_CLIENTCOUNTCHANGE, sizeof(Asura_Msg_LookAtTrigger_ClientCountChange), 0, NULL);
                    if (pxMessage != NULL) {
                        Asura_Msg_LookAtTrigger_ClientCountChange *pxData = static_cast<Asura_Msg_LookAtTrigger_ClientCountChange *>(pxMessage->GetData());
                        if (pxData != NULL) {
                            pxData->m_iCurrent = m_iNumberCurrentlyTriggering;
                            pxData->m_iPrevious = iPreviousCount;
                        }
                        Send(pxMessage, GetGuid());
                    }
                }
            }
        }
    }
    Asura_Entity::Update();
}



















// match: 0x00E72A80
bool Asura_ClientEntity_LookAtTrigger::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case ASURA_MSG_CLIENTCREATE:
    {






        ASURA_ASSERT(pxMessage->GetEntityClassification() == GetClassification(), "Create message sent to wrong entity type.");
        const Asura_Msg_LookAtTrigger_ClientCreate *pxData = static_cast<const Asura_Msg_LookAtTrigger_ClientCreate *>(pxMessage->GetData());
        if (pxData != NULL) {
            m_fMaxDistance = pxData->m_fMaxDistance;
            m_fMinDistance = pxData->m_fMinDistance;
            m_bUseScreenArea = pxData->m_bUseScreenArea;
            m_fMaxAngleOrEdgeDeadzone = pxData->m_fMaxAngleOrEdgeDeadzone;
            m_fMinAngleOrCentreDeadzone = pxData->m_fMinAngleOrCentreDeadzone;
            m_bUseLOS = pxData->m_bUseLOS;
            m_bTriggerOnNotLooking = pxData->m_bTriggerOnNotLooking;
            m_fInwardConeCosMaxAngle = pxData->m_fInwardConeCosMaxAngle;
            m_bAdjustForFOV = pxData->m_bAdjustForFOV;
            m_uTriggeringTypes = pxData->m_uTriggeringTypes;
            m_iSpecifiedPlayer = pxData->m_iSpecifiedPlayer;
            m_xPosition = pxData->m_xPosition;
            m_xDirection = pxData->m_xDirection;
        }
        m_fUpdateTimer = Asura_Random::GetSeededFloat(0.0f, fLOOKAT_TRIGGER_UPDATE_TIME);
        m_bReceivedCreateMessage = 1;
        return true;
    }
    }
    return Asura_Entity::HandleMessage(pxMessage);
}



// match: 0x00E72D90
Asura_Entity *Asura_ClientEntity_LookAtTrigger::CreateFromCreateMessage(const Asura_Message *pxMessage)
{
    if (pxMessage == NULL) {
        return NULL;
    }



    ASURA_ASSERTF(pxMessage->GetMsgID() == ASURA_MSG_CLIENTCREATE, "Invalid message (%s) to create client look-at trigger with.", Asura_Network::GetMsgIDDesc(pxMessage->GetMsgID()));
    if (pxMessage->GetMsgID() != ASURA_MSG_CLIENTCREATE) {
        return NULL;
    }
    Asura_ClientEntity_LookAtTrigger *pxEntity = new Asura_ClientEntity_LookAtTrigger(AsuraEntityClass_LookAtTrigger, pxMessage->GetFromGuid());
    if (pxEntity != NULL) {
        pxEntity->HandleMessage(pxMessage);
    }

    return pxEntity;
}
