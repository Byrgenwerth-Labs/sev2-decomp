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

// data: 0x01A35E60
static float fStep = 0.001f;



// data: 0x01E64D90
Asura_Hashed_List<Sniper2_ClientVehicle_PassengerCar> Sniper2_ClientVehicle_PassengerCar::s_xList(2, false);












// match: 0x015F69B0
// Sniper2_ClientVehicle_PassengerCar::Sniper2_ClientVehicle_PassengerCar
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
// Sniper2_ClientVehicle_PassengerCar::~Sniper2_ClientVehicle_PassengerCar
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
// stop: incomplete: animation handler, attachment hashes/blueprints and CreateSounds call not yet reconstructed
void Sniper2_ClientVehicle_PassengerCar::PostCreateInitialise()
{



















































}

// match: 0x015F71D0
// Sniper2_ClientVehicle_PassengerCar::CreateSounds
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
// stop: incomplete: sound state machine (engine/moving pitch scaling, start/stop events) not yet reconstructed
void Sniper2_ClientVehicle_PassengerCar::UpdateCarSounds()
{













































































































































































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
