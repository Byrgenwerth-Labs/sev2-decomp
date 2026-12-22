#include "Entity/PhysicalObject/Vehicle/PassengerCar/Sniper2_ClientVehicle_PassengerCar.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_Vehicle_Messages.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ClientEntity_Vehicle.h"
#include "Entity/PhysicalObject/Asura_PhysicalObject_AttachmentManager.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Core/Asura_HashedList.h"
#include "Vehicle/Sniper2_PassengerCar_AnimationHandler.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Core/Sniper2_TacticalNavigation.h"
// data: 0x01A35E60
static float fStep = 0.001f;
// data: 0x01E64D90
Asura_Hashed_List<Sniper2_ClientVehicle_PassengerCar> Sniper2_ClientVehicle_PassengerCar::s_xList(2, false);















// match: 0x015F69B0
Sniper2_ClientVehicle_PassengerCar::Sniper2_ClientVehicle_PassengerCar(unsigned short usClassification)
    : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED), Asura_ClientEntity_PhysicalObject(usClassification), Sniper2_ClientEntity_Vehicle(usClassification), m_xTargetTurnDirection(Asura_Maths::ZeroVector3), m_xVelocity(Asura_Maths::ZeroVector3), m_fMovementAngle(0.0f), m_fMinPitchScale(0.0f), m_fMaxPitchScale(10.0f), m_fTruckMovingPitchScale(1.0f), m_fActualPitchScale(1.0f), m_bStopCarSounds(false), m_bSoundsStopped(false)
{
    for (unsigned int u = 0; u < PASSENGER_CAR_SOUNDS_NUM_SOUNDS; ++u) {

        m_aiSoundEventHandles[u] = -1;
        m_apxSoundEvent[u] = NULL;
    }

    m_auSoundEventBPParamHashIDs[PASSENGER_CAR_SOUNDS_ENGINE_IDLE] = 0x19AEAF55;
    m_auSoundEventBPParamHashIDs[PASSENGER_CAR_SOUNDS_ENGINE_MOVE] = 0x19B0AB52;
    m_auSoundEventBPParamHashIDs[PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_1] = 0xC2A2F737;
    m_auSoundEventBPParamHashIDs[PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_2] = 0xC2A2F737;

    s_xList.AddToList(this, true);
}


// match: 0x015F6CF0
Sniper2_ClientVehicle_PassengerCar::~Sniper2_ClientVehicle_PassengerCar()
{
    for (unsigned int u = 0; u < PASSENGER_CAR_SOUNDS_NUM_SOUNDS; ++u) {

        if (m_aiSoundEventHandles[u] != -1) {

            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[u], -1.0f, true);

            m_aiSoundEventHandles[u] = -1;
        }
    }

    s_xList.RemoveFromList(this);
}


// match: 0x015F6E80
void Sniper2_ClientVehicle_PassengerCar::PostCreateInitialise()
{
    PARENT::PostCreateInitialise();

    m_pxAnimationHandler = new Sniper2_PassengerCar_AnimationHandler(*this);
    m_pxAnimationHandler->Initialise();



    if (!m_bIsDestroyed) {

        Asura_Blueprint *pxBlueprint = GetBlueprint();

        if (pxBlueprint == NULL) {

            return;
        }

        Asura_Value xValue;

        m_uAttachmentIDHashIDs[PASSENGER_CAR_ATTACHMENT_WHEEL_FRONT_LEFT] = 0xE9D961A8;
        m_uAttachmentIDHashIDs[PASSENGER_CAR_ATTACHMENT_WHEEL_FRONT_RIGHT] = 0x51A9349B;
        m_uAttachmentIDHashIDs[PASSENGER_CAR_ATTACHMENT_WHEEL_BACK_LEFT] = 0x8EEE4832;
        m_uAttachmentIDHashIDs[PASSENGER_CAR_ATTACHMENT_WHEEL_BACK_RIGHT] = 0x4F311F51;
        m_uAttachmentIDHashIDs[PASSENGER_CAR_ATTACHMENT_DOOR_FRONT_LEFT] = 0x6E5E9143;
        m_uAttachmentIDHashIDs[PASSENGER_CAR_ATTACHMENT_DOOR_FRONT_RIGHT] = 0x5DC9F860;
        m_uAttachmentIDHashIDs[PASSENGER_CAR_ATTACHMENT_DOOR_BACK_LEFT] = 0xDD873937;
        m_uAttachmentIDHashIDs[PASSENGER_CAR_ATTACHMENT_DOOR_BACK_RIGHT] = 0xD3B64EEC;
        m_uAttachmentIDHashIDs[PASSENGER_CAR_ATTACHMENT_WINDSCREEN] = 0xA5A54DBD;


        for (unsigned int u = 0; u < NUM_PASSENGER_CAR_ATTACHMENTS; ++u) {

            if (pxBlueprint->GetParameterValueByHashID(m_uAttachmentIDHashIDs[u], xValue)) {

                m_uAttachmentBPHashIDs[u] = xValue.GetHashIDValue();
            }
        }

        for (unsigned int u = 0; u < NUM_PASSENGER_CAR_ATTACHMENTS; ++u) {

            Asura_Blueprint *pxAttachBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(GetBlueprintTypeHashID(), m_uAttachmentBPHashIDs[u]);

            if (pxAttachBlueprint != NULL) {

                AddVehicleAttachment(pxAttachBlueprint, m_uAttachmentIDHashIDs[u]);
            }
        }

        m_pxAnimationHandler->UpdateSkin();

        CreateSounds();
    }
}


// match: 0x015F71D0
void Sniper2_ClientVehicle_PassengerCar::CreateSounds()
{
    Asura_Blueprint *pxBlueprint = GetBlueprint();

    if (pxBlueprint == NULL) {

        return;
    }

    Asura_Value xValue;

    unsigned int uSoundEventHash = 0;

    for (unsigned int u = 0; u < PASSENGER_CAR_SOUNDS_NUM_SOUNDS; ++u) {

        if (pxBlueprint->GetParameterValueByHashID(m_auSoundEventBPParamHashIDs[u], xValue)) {

            uSoundEventHash = xValue.GetHashIDValue();
            m_apxSoundEvent[u] = Asura_Sound_Event_Storage::FindEvent(uSoundEventHash);
            uSoundEventHash = 0;
        }
    }

    m_fMinPitchScale = pxBlueprint->GetParameterAsFloat(0xF2F66440, 0.0f);
    m_fMaxPitchScale = pxBlueprint->GetParameterAsFloat(0x865834D2, 10.0f);
}




// match: 0x015F7360
void Sniper2_ClientVehicle_PassengerCar::UpdateCarSounds()
{
    Asura_Vector_3 xFrontSoundPos(GetCurrentPosition());
    Asura_Vector_3 xBackSoundPos(GetCurrentPosition());
    Asura_Vector_3 xOurPos(GetCurrentPosition());

    float fMaxVelocity = 10.0f;

    Asura_Vector_3 xBackLeft(GetCurrentPosition());
    Asura_Vector_3 xBackRight(GetCurrentPosition());

    Asura_Vector_3 xFrontLeft(GetCurrentPosition());
    Asura_Vector_3 xFrontRight(GetCurrentPosition());

    GetWorldSpaceMarkerPoint(0x8EEE4832, &xBackLeft, NULL);
    GetWorldSpaceMarkerPoint(0x4F311F51, &xBackRight, NULL);

    xBackSoundPos = xBackLeft - xBackRight;
    float fDist = xBackSoundPos.Normalise();
    xBackSoundPos = xBackRight + (xBackSoundPos * (fDist * 0.5f));

    GetWorldSpaceMarkerPoint(0xE9D961A8, &xFrontLeft, NULL);
    GetWorldSpaceMarkerPoint(0x51A9349B, &xFrontRight, NULL);

    xFrontSoundPos = xFrontLeft - xFrontRight;
    fDist = xFrontSoundPos.Normalise();
    xFrontSoundPos = xFrontRight + (xFrontSoundPos * (fDist * 0.5f));

    if (m_bStopCarSounds) {

        if (!m_bSoundsStopped) {

            m_bSoundsStopped = true;
            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ENGINE_IDLE], -1.0f, true);
            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ENGINE_MOVE], -1.0f, true);
            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_1], -1.0f, true);
            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_2], -1.0f, true);

            if (!m_bIsDestroyed) {

                Asura_Blueprint *pxBlueprint = GetBlueprint();

                if (pxBlueprint != NULL) {

                    unsigned int uSoundEventHash = pxBlueprint->GetParameterAsHash(0xCF47C9CE, 0);

                    if (uSoundEventHash != 0) {

                        const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(uSoundEventHash);

                        if (pxEvent != NULL) {

                            Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, &xOurPos, 1.0f, GetGuid(), 1.0f);
                        }
                    }
                }
            }
        }
    }
    else {


        if (GetVelocity() == 0.0f) {



            if (m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ENGINE_MOVE] != -1) {

                Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ENGINE_MOVE], -1.0f, true);
                m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ENGINE_MOVE] = -1;
            }



            if (m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_1] != -1) {

                Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_1], -1.0f, true);
                m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_1] = -1;
            }



            if (m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_2] != -1) {

                Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_2], -1.0f, true);
                m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_2] = -1;
            }



            if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ENGINE_IDLE])) {


                Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ENGINE_IDLE], xOurPos);
            }
            else {

                if (m_apxSoundEvent[PASSENGER_CAR_SOUNDS_ENGINE_IDLE] != NULL) {

                    Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[PASSENGER_CAR_SOUNDS_ENGINE_IDLE], &m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ENGINE_IDLE], &xOurPos, 1.0f, GetGuid(), 1.0f);
                }
            }

        }
        else {



            if (m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ENGINE_IDLE] != -1) {

                Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ENGINE_IDLE], -1.0f, true);
                m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ENGINE_IDLE] = -1;
            }



            if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ENGINE_MOVE])) {


                Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ENGINE_MOVE], xOurPos);
                float fNewPitchScale = (GetVelocity() / fMaxVelocity) * m_fTruckMovingPitchScale;

                if (fNewPitchScale > m_fActualPitchScale + fStep) {

                    m_fActualPitchScale += fStep;
                }
                else {

                    m_fActualPitchScale = fNewPitchScale;
                }

                m_fActualPitchScale = Asura_Maths::ClampToRange<float>(m_fActualPitchScale, m_fMinPitchScale, m_fMaxPitchScale);

                Asura_Sound_Event_System::SetPitchScale(m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ENGINE_MOVE], m_fActualPitchScale);
            }
            else {

                if (m_apxSoundEvent[PASSENGER_CAR_SOUNDS_ENGINE_IDLE] != NULL) {

                    Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[PASSENGER_CAR_SOUNDS_ENGINE_MOVE], &m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ENGINE_MOVE], &xOurPos, 1.0f, GetGuid(), 1.0f);
                    m_fTruckMovingPitchScale = Asura_Sound_Event_System::GetPitchScale(m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ENGINE_MOVE]);
                }
            }



            if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_1])) {


                Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_1], xFrontSoundPos);
            }
            else {

                if (m_apxSoundEvent[PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_1] != NULL) {

                    Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_1], &m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_1], &xFrontSoundPos, 1.0f, GetGuid(), 1.0f);
                }
            }



            if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_2])) {


                Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_2], xBackSoundPos);
            }
            else {

                if (m_apxSoundEvent[PASSENGER_CAR_SOUNDS_ENGINE_IDLE] != NULL) {

                    Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_2], &m_aiSoundEventHandles[PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_2], &xBackSoundPos, 1.0f, GetGuid(), 1.0f);
                }
            }
        }
    }
}


// match: 0x015F7FF0
void Sniper2_ClientVehicle_PassengerCar::StopAllSounds()
{
    for (unsigned int u = 0; u < PASSENGER_CAR_SOUNDS_NUM_SOUNDS; ++u) {

        if (m_aiSoundEventHandles[u] != -1) {

            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[u], -1.0f, true);
        }
    }
}


// match: 0x015F80A0
bool Sniper2_ClientVehicle_PassengerCar::HandleMessage(const Asura_Message *pxMsg)
{
    switch (pxMsg->GetMsgID()) {
    case SNIPER2_MSGID_OPENDOOR:


        m_pxAnimationHandler->HandleMessage(pxMsg);
        return true;

    case ASURA_MSG_CLIENTUPDATE:
    {

















        const Sniper2_Message_PassengerCar_ClientUpdate *pxData = static_cast<const Sniper2_Message_PassengerCar_ClientUpdate *>(pxMsg->GetData());

        ProcessClientUpdate(pxData, pxMsg->GetSentTime(), true);

        return true;

        break;
    }

    default:
        return PARENT::HandleMessage(pxMsg);
    }


}


// match: 0x015F81B0
void Sniper2_ClientVehicle_PassengerCar::ProcessClientUpdate(const Sniper2_Message_PassengerCar_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri)
{
    PARENT::ProcessClientUpdate(pxData, fServerTime, bProcessPosAndOri);

    m_fMovementAngle = pxData->GetMovementAngle();
    m_xTargetTurnDirection = pxData->GetTargetTurnDirection();
    m_xVelocity = pxData->GetVelocity();
}


// match: 0x015F8330
void Sniper2_ClientVehicle_PassengerCar::Update()
{
    PARENT::Update();

    UpdateCarSounds();
}


// match: 0x015F83A0
Asura_Entity *Sniper2_ClientVehicle_PassengerCar::Create(const Asura_Message *pxMsg)
{
    Sniper2_ClientVehicle_PassengerCar *pxTruck = new Sniper2_ClientVehicle_PassengerCar(SNIPER2_ENTITYCLASS_PASSENGERCAR);

    pxTruck->HandleMessage(pxMsg);

    return pxTruck;
}


// match: 0x015F84D0
Asura_AnimationAttachment_Animation *Sniper2_ClientVehicle_PassengerCar::GetAnimationAttachment(unsigned int uAttachmentID)
{
    if (GetAttachmentManager()) {

        return static_cast<Asura_AnimationAttachment_Animation *>(GetAttachmentManager()->GetAnimationAttachment(uAttachmentID));
    }

    return NULL;
}
