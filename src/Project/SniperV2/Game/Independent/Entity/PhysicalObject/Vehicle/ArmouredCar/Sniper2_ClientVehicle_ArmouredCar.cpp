#include "Entity/PhysicalObject/Vehicle/ArmouredCar/Sniper2_ClientVehicle_ArmouredCar.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_Vehicle_Messages.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ClientEntity_Vehicle.h"
#include "Entity/PhysicalObject/Vehicle/ArmouredCar/Sniper2_ServerVehicle_ArmouredCar.h"
#include "Entity/PhysicalObject/Asura_PhysicalObject_AttachmentManager.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Core/Asura_HashedList.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Message.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Inventory/Sniper2_Inventory_Group.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Vehicle/Sniper2_ArmouredCar_AnimationHandler.h"
#include "Vehicle/Sniper2_Tank_AnimationHandler.h"
// data: 0x01A35D3C
unsigned int Sniper2_ClientVehicle_ArmouredCar::s_auFuelCapMarker[uNUM_FUELCAPS] = { 0xA6B7D574, 0xA6B7D575, 0xA6B7D576, 0xA6B7D577, 0x1D6BD276, 0x9064DD8D };
// data: 0x01A35D54
unsigned int Sniper2_ClientVehicle_ArmouredCar::s_auFuelCapDamagedBodyParts[uNUM_FUELCAPS] = { 0x34219648, 0x34219649, 0x3421964A, 0x3421964B, 0x9F0F50CE, 0x9F0F50CF };
// data: 0x01E64D24
Asura_Hashed_List<Sniper2_ClientVehicle_ArmouredCar> Sniper2_ClientVehicle_ArmouredCar::s_xList(2, false);

// data: 0x01A35D6C
static float fStep = 0.001f;
// data: 0x01A35D70
static float dbg_fDontPlaySound = 0.05f;




































// match: 0x015F0C10
Sniper2_ClientVehicle_ArmouredCar::Sniper2_ClientVehicle_ArmouredCar(unsigned short usClassification)
    : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED), Asura_ClientEntity_PhysicalObject(usClassification), Sniper2_ClientEntity_Vehicle(usClassification), m_xTargetTurnDirection(Asura_Maths::ZeroVector3), m_xVelocity(Asura_Maths::ZeroVector3), m_fMovementAngle(0.0f), m_fTimeToPlayTurretAnimUntil(0.0f), m_bTurretAnimDirectionIsLeft(false), m_xTurretAimDir(Asura_Maths::ZeroVector3), m_pxInventorySystem(NULL), m_eKnowledgeState(0u), m_fMinPitchScale(0.0f), m_fMaxPitchScale(10.0f), m_fActualPitchScale(1.0f), m_fTruckMovingPitchScale(1.0f), m_bStopCarSounds(false), m_xLastTurretAimDir(Asura_Maths::ZeroVector3), m_bHasFrontFuelTanks(false), m_bHasLeftFuelTanks(false), m_bHasRightFuelTanks(false)
{
    for (unsigned int u = 0; u < ARMOURED_CAR_SOUNDS_NUM_SOUNDS; ++u) {

        m_aiSoundEventHandles[u] = -1;
        m_apxSoundEvent[u] = NULL;
    }

    m_auSoundEventBPParamHashIDs[ARMOURED_CAR_SOUNDS_ENGINE_IDLE] = 0x19AEAF55;
    m_auSoundEventBPParamHashIDs[ARMOURED_CAR_SOUNDS_ENGINE_MOVE] = 0x19B0AB52;
    m_auSoundEventBPParamHashIDs[ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_1] = 0xC2A2F737;
    m_auSoundEventBPParamHashIDs[ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_2] = 0xC2A2F737;
    m_auSoundEventBPParamHashIDs[ARMOURED_CAR_SOUNDS_TURRET_MOVE] = 0xC2A2F737;
    m_auSoundEventBPParamHashIDs[ARMOURED_CAR_SOUNDS_TURRET_ELEVATE] = 0xC2A2F737;

    s_xList.AddToList(this, true);
}


// match: 0x015F10C0
Sniper2_ClientVehicle_ArmouredCar::~Sniper2_ClientVehicle_ArmouredCar()
{
    for (unsigned int u = 0; u < ARMOURED_CAR_SOUNDS_NUM_SOUNDS; ++u) {

        if (m_aiSoundEventHandles[u] != -1) {

            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[u], -1.0f, true);

            m_aiSoundEventHandles[u] = -1;
        }
    }

    if (m_pxInventorySystem != NULL) {

        delete m_pxInventorySystem;
        m_pxInventorySystem = NULL;
    }

    s_xList.RemoveFromList(this);
}


// match: 0x015F12C0
void Sniper2_ClientVehicle_ArmouredCar::PostCreateInitialise()
{
    PARENT::PostCreateInitialise();

    m_pxAnimationHandler = new Sniper2_ArmouredCar_AnimationHandler(*this);
    m_pxAnimationHandler->Initialise();



    Asura_Blueprint *pxBlueprint = GetBlueprint();

    if (pxBlueprint == NULL) {

        return;
    }

    if (!m_bIsDestroyed) {

        Asura_Value xValue;

        m_uAttachmentIDHashIDs[ARMOURED_CAR_ATTACHMENT_WHEEL_FRONT_LEFT] = 0xE9D961A8;
        m_uAttachmentIDHashIDs[ARMOURED_CAR_ATTACHMENT_WHEEL_FRONT_RIGHT] = 0x51A9349B;
        m_uAttachmentIDHashIDs[ARMOURED_CAR_ATTACHMENT_WHEEL_BACK_LEFT] = 0x8EEE4832;
        m_uAttachmentIDHashIDs[ARMOURED_CAR_ATTACHMENT_WHEEL_BACK_RIGHT] = 0x4F311F51;
        m_uAttachmentIDHashIDs[ARMOURED_CAR_ATTACHMENT_FUEL_TANKS_FRONT] = 0x2E648A2C;
        m_uAttachmentIDHashIDs[ARMOURED_CAR_ATTACHMENT_FUELCAP_FRONT_1] = 0xA5C3A7C1;
        m_uAttachmentIDHashIDs[ARMOURED_CAR_ATTACHMENT_FUELCAP_FRONT_2] = 0xA5C3A7C2;
        m_uAttachmentIDHashIDs[ARMOURED_CAR_ATTACHMENT_FUELCAP_FRONT_3] = 0xA5C3A7C3;
        m_uAttachmentIDHashIDs[ARMOURED_CAR_ATTACHMENT_FUELCAP_FRONT_4] = 0xA5C3A7C4;
        m_uAttachmentIDHashIDs[ARMOURED_CAR_ATTACHMENT_FUEL_TANKS_LEFT] = 0x3CE4BF31;
        m_uAttachmentIDHashIDs[ARMOURED_CAR_ATTACHMENT_FUELCAP_BACK_LEFT] = 0x88CC4583;
        m_uAttachmentIDHashIDs[ARMOURED_CAR_ATTACHMENT_FUEL_TANKS_RIGHT] = 0x60098832;
        m_uAttachmentIDHashIDs[ARMOURED_CAR_ATTACHMENT_FUELCAP_BACK_RIGHT] = 0x9112CC20;

        m_bHasFrontFuelTanks = pxBlueprint->GetParameterAsBool(0x5FCC1211, false);
        m_bHasLeftFuelTanks = pxBlueprint->GetParameterAsBool(0x54C07E4B, false);
        m_bHasRightFuelTanks = pxBlueprint->GetParameterAsBool(0x1F93A184, false);

        for (unsigned int u = 0; u < NUM_ARMOURED_CAR_ATTACHMENTS; ++u) {

            bool bProcess = false;
            switch (u) {
            case ARMOURED_CAR_ATTACHMENT_WHEEL_FRONT_LEFT:
            case ARMOURED_CAR_ATTACHMENT_WHEEL_FRONT_RIGHT:
            case ARMOURED_CAR_ATTACHMENT_WHEEL_BACK_LEFT:
            case ARMOURED_CAR_ATTACHMENT_WHEEL_BACK_RIGHT:


                bProcess = true;
                break;
            case ARMOURED_CAR_ATTACHMENT_FUEL_TANKS_FRONT:
            case ARMOURED_CAR_ATTACHMENT_FUELCAP_FRONT_1:
            case ARMOURED_CAR_ATTACHMENT_FUELCAP_FRONT_2:
            case ARMOURED_CAR_ATTACHMENT_FUELCAP_FRONT_3:
            case ARMOURED_CAR_ATTACHMENT_FUELCAP_FRONT_4:

                if (m_bHasFrontFuelTanks) {

                    bProcess = true;
                }
                break;

            case ARMOURED_CAR_ATTACHMENT_FUEL_TANKS_LEFT:
            case ARMOURED_CAR_ATTACHMENT_FUELCAP_BACK_LEFT:

                if (m_bHasLeftFuelTanks) {

                    bProcess = true;
                }
                break;

            case ARMOURED_CAR_ATTACHMENT_FUEL_TANKS_RIGHT:
            case ARMOURED_CAR_ATTACHMENT_FUELCAP_BACK_RIGHT:

                if (m_bHasRightFuelTanks) {

                    bProcess = true;
                }
                break;
            default:
                break;
            }

            if (bProcess) {

                if (pxBlueprint->GetParameterValueByHashID(m_uAttachmentIDHashIDs[u], xValue)) {

                    m_uAttachmentBPHashIDs[u] = xValue.GetHashIDValue();
                }

                if (m_uAttachmentBPHashIDs[u] != 0) {

                    Asura_Blueprint *pxAttachBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(GetBlueprintTypeHashID(), m_uAttachmentBPHashIDs[u]);

                    if (pxAttachBlueprint != NULL) {

                        AddVehicleAttachment(pxAttachBlueprint, m_uAttachmentIDHashIDs[u]);
                    }
                }
            }
        }

        m_pxAnimationHandler->UpdateSkin();

        if (m_pxInventorySystem != NULL) {

            m_pxInventorySystem->PostLoadInitialise();
        }

        CreateSounds();
    }
}


// match: 0x015F1750
void Sniper2_ClientVehicle_ArmouredCar::CreateSounds()
{
    Asura_Blueprint *pxBlueprint = GetBlueprint();

    if (pxBlueprint == NULL) {

        return;
    }

    Asura_Value xValue;

    unsigned int uSoundEventHash = 0;

    for (unsigned int u = 0; u < ARMOURED_CAR_SOUNDS_NUM_SOUNDS; ++u) {

        if (pxBlueprint->GetParameterValueByHashID(m_auSoundEventBPParamHashIDs[u], xValue)) {

            uSoundEventHash = xValue.GetHashIDValue();
            m_apxSoundEvent[u] = Asura_Sound_Event_Storage::FindEvent(uSoundEventHash);
            uSoundEventHash = 0;
        }
    }

    m_fMinPitchScale = pxBlueprint->GetParameterAsFloat(0xF2F66440, 0.0f);
    m_fMaxPitchScale = pxBlueprint->GetParameterAsFloat(0x865834D2, 10.0f);
}



// match: 0x015F18E0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_ClientVehicle_ArmouredCar::UpdateCarSounds()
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

        Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ENGINE_IDLE], -1.0f, true);
        Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ENGINE_MOVE], -1.0f, true);
        Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_1], -1.0f, true);
        Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_2], -1.0f, true);
    }
    else {


        if (GetVelocity() == 0.0f) {



            if (m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ENGINE_MOVE] != -1) {

                Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ENGINE_MOVE], -1.0f, true);
                m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ENGINE_MOVE] = -1;
            }



            if (m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_1] != -1) {

                Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_1], -1.0f, true);
                m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_1] = -1;
            }



            if (m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_2] != -1) {

                Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_2], -1.0f, true);
                m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_2] = -1;
            }



            if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ENGINE_IDLE])) {


                Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ENGINE_IDLE], xOurPos);
            }
            else {

                if (m_apxSoundEvent[ARMOURED_CAR_SOUNDS_ENGINE_IDLE] != NULL) {

                    Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[ARMOURED_CAR_SOUNDS_ENGINE_IDLE], &m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ENGINE_IDLE], &xOurPos, 1.0f, GetGuid(), 1.0f);
                }
            }

        }
        else {



            if (m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ENGINE_IDLE] != -1) {

                Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ENGINE_IDLE], -1.0f, true);
                m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ENGINE_IDLE] = -1;
            }



            if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ENGINE_MOVE])) {


                Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ENGINE_MOVE], xOurPos);
                float fNewPitchScale = (GetVelocity() / fMaxVelocity) * m_fTruckMovingPitchScale;

                if (fNewPitchScale > m_fActualPitchScale + fStep) {

                    m_fActualPitchScale += fStep;
                }
                else {

                    m_fActualPitchScale = fNewPitchScale;
                }

                m_fActualPitchScale = Asura_Maths::ClampToRange<float>(m_fActualPitchScale, m_fMinPitchScale, m_fMaxPitchScale);

                Asura_Sound_Event_System::SetPitchScale(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ENGINE_MOVE], m_fActualPitchScale);
            }
            else {

                if (m_apxSoundEvent[ARMOURED_CAR_SOUNDS_ENGINE_MOVE] != NULL) {

                    Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[ARMOURED_CAR_SOUNDS_ENGINE_MOVE], &m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ENGINE_MOVE], &xOurPos, 1.0f, GetGuid(), 1.0f);
                    m_fTruckMovingPitchScale = Asura_Sound_Event_System::GetPitchScale(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ENGINE_MOVE]);
                }
            }



            if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_1])) {


                Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_1], xFrontSoundPos);
            }
            else {

                if (m_apxSoundEvent[ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_1] != NULL) {

                    Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_1], &m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_1], &xFrontSoundPos, 1.0f, GetGuid(), 1.0f);
                }
            }



            if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_2])) {


                Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_2], xBackSoundPos);
            }
            else {

                if (m_apxSoundEvent[ARMOURED_CAR_SOUNDS_ENGINE_IDLE] != NULL) { // BUG: the original tests the idle event, not ADDITIONAL_MOVE_2, which it plays

                    Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_2], &m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_2], &xBackSoundPos, 1.0f, GetGuid(), 1.0f);
                }
            }
        }
    }
}


// match: 0x015F2470
bool Sniper2_ClientVehicle_ArmouredCar::HandleMessage(const Asura_Message *pxMsg)
{
    switch (pxMsg->GetMsgID()) {
    case ASURA_MSG_CLIENTUPDATE:
    {

        const Sniper2_Message_ArmouredCar_ClientUpdate *pxData = static_cast<const Sniper2_Message_ArmouredCar_ClientUpdate *>(pxMsg->GetData());

        ProcessClientUpdate(pxData, pxMsg->GetSentTime(), true);

        return true;
    }
    break;

    case SNIPER2_MSGID_ITEM_BEGIN_USING:
    case SNIPER2_MSGID_ITEM_BEGIN_IDLING:
    case SNIPER2_MSGID_ITEM_REQUEST_BEGIN_USAGE:
    case SNIPER2_MSGID_ITEM_REQUEST_END_USAGE:

        if (m_pxInventorySystem != NULL) {

            m_pxInventorySystem->HandleMessage(pxMsg);
        }
        return true;
        break;
    case SNIPER2_MSGID_DESTROY_VEHICLE_VIA_FUELCAP:
    case SNIPER2_MSGID_DESTROY_VEHICLE_VIA_EXPLOSIVE:


        if (m_pxInventorySystem != NULL) {

            delete m_pxInventorySystem;
            m_pxInventorySystem = NULL;
        }

        return PARENT::HandleMessage(pxMsg);
        break;

    default:

        return PARENT::HandleMessage(pxMsg);
    }


}


// match: 0x015F2630
void Sniper2_ClientVehicle_ArmouredCar::ProcessClientUpdate(const Sniper2_Message_ArmouredCar_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri)
{
    PARENT::ProcessClientUpdate(pxData, fServerTime, bProcessPosAndOri);

    m_fMovementAngle = pxData->GetMovementAngle();
    m_xTargetTurnDirection = pxData->GetTargetTurnDirection();
    m_xVelocity = pxData->GetVelocity();

    m_fTimeToPlayTurretAnimUntil = pxData->GetTimeToPlayTurretAnimUntil();

    if (pxData->GetTurretAnimIsToTheLeft() == 0) {

        m_bTurretAnimDirectionIsLeft = false;
    }
    else {

        m_bTurretAnimDirectionIsLeft = true;
    }

    m_xTurretAimDir = pxData->GetTurretAimDirection();


    if (m_pxInventorySystem == NULL) {

        InitialiseInventorySystem();
        InitialiseInstancePositionAndOrientation();


        if (m_pxInventorySystem != NULL && m_pxInventorySystem->IsMaster()) {

            Sniper2_Inventory_Group *pxWeaponGroup = m_pxInventorySystem->GetGroup(0xA4EE0986);

            if (pxWeaponGroup != NULL) {

                pxWeaponGroup->SetCurrentItemToDefaultItem(true);
            }

            pxWeaponGroup = NULL;
            pxWeaponGroup = m_pxInventorySystem->GetGroup(0xD0CDC21C);

            if (pxWeaponGroup != NULL) {

                pxWeaponGroup->SetCurrentItemToDefaultItem(true);
            }
        }
    }

    unsigned int eKnowledgeState = pxData->GetKnowledgeState();


    float fVisionTimer = pxData->GetPlayerVisionTimer(1000);

    if (fVisionTimer == fMAX_VISION_TIMER) {



        fVisionTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
    }

    {
        float fValue;

        m_xAIVisionTimerInterp_P1.GetCurrent(fValue);

        if (fVisionTimer > fValue) {

            m_xAIVisionTimerInterp_P1.Reset(fVisionTimer, -1.0f);
        }
        else {

            m_xAIVisionTimerInterp_P1.Update(fVisionTimer, fServerTime);
        }
    }


    fVisionTimer = pxData->GetPlayerVisionTimer(1001);

    if (fVisionTimer == fMAX_VISION_TIMER) {



        fVisionTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
    }

    {
        float fValue;

        m_xAIVisionTimerInterp_P2.GetCurrent(fValue);

        if (fVisionTimer > fValue) {

            m_xAIVisionTimerInterp_P2.Reset(fVisionTimer, -1.0f);
        }
        else {

            m_xAIVisionTimerInterp_P2.Update(fVisionTimer, fServerTime);
        }
    }

    m_eKnowledgeState = eKnowledgeState;
}


// match: 0x015F2BA0
void Sniper2_ClientVehicle_ArmouredCar::Update()
{
    PARENT::Update();

    if (m_pxInventorySystem != NULL) {

        m_pxInventorySystem->Update();
    }

    m_xAIVisionTimerInterp_P1.GetCurrent(m_fAIVisionTimer_P1);
    m_xAIVisionTimerInterp_P2.GetCurrent(m_fAIVisionTimer_P2);

    if (IsVehicleDestroyed()) {

        m_bStopCarSounds = true;
    }

    UpdateCarSounds();
    UpdateTurretSounds();

}




// match: 0x015F2C90
void Sniper2_ClientVehicle_ArmouredCar::UpdateTurretSounds()
{
    Sniper2_Tank_AnimationHandler *pxTankAnimHandler = static_cast<Sniper2_Tank_AnimationHandler *>(m_pxAnimationHandler); // BUG: the original casts to the tank's handler; PostCreateInitialise creates a Sniper2_ArmouredCar_AnimationHandler

    if (pxTankAnimHandler == NULL) {

        return;
    }

    Asura_Vector_3 xTurretPivotPos(GetCurrentPosition());

    GetWorldSpaceMarkerPoint(0x11147152, &xTurretPivotPos, NULL);

    float fTargetTime = GetTimeToPlayTurretAnimUntil();
    float fCurrentTime = pxTankAnimHandler->GetTurretCurrentTime();

    float fTimeDiff = Asura_Maths::Abs(fCurrentTime - fTargetTime);

    if (fTimeDiff > dbg_fDontPlaySound) {



        if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_TURRET_MOVE])) {

            Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_TURRET_MOVE], xTurretPivotPos);
        }
        else {

            if (m_apxSoundEvent[ARMOURED_CAR_SOUNDS_TURRET_MOVE] != NULL) {

                Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[ARMOURED_CAR_SOUNDS_TURRET_MOVE], &m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_TURRET_MOVE], &xTurretPivotPos, 1.0f, GetGuid(), 1.0f);
            }
        }
    }
    else {



        if (m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_TURRET_MOVE] != -1) {

            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_TURRET_MOVE], -1.0f, true);
            m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_TURRET_MOVE] = -1;
        }
    }

    if (!m_xTurretAimDir.ApproximatelyEquals(m_xLastTurretAimDir, 0.001f)) {



        if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_TURRET_ELEVATE])) {

            Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_TURRET_ELEVATE], xTurretPivotPos);
        }
        else {

            if (m_apxSoundEvent[ARMOURED_CAR_SOUNDS_TURRET_ELEVATE] != NULL) {

                Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[ARMOURED_CAR_SOUNDS_TURRET_ELEVATE], &m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_TURRET_ELEVATE], &xTurretPivotPos, 1.0f, GetGuid(), 1.0f);
            }
        }
    }
    else {



        if (m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_TURRET_ELEVATE] != -1) {

            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_TURRET_ELEVATE], -1.0f, true);
            m_aiSoundEventHandles[ARMOURED_CAR_SOUNDS_TURRET_ELEVATE] = -1;
        }
    }

    m_xLastTurretAimDir = m_xTurretAimDir;
}


// match: 0x015F30A0
void Sniper2_ClientVehicle_ArmouredCar::StopAllSounds()
{
    for (unsigned int u = 0; u < ARMOURED_CAR_SOUNDS_NUM_SOUNDS; ++u)

        if (m_aiSoundEventHandles[u] != -1) {

            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[u], -1.0f, true);
        }

}


// match: 0x015F3150
Asura_Entity *Sniper2_ClientVehicle_ArmouredCar::Create(const Asura_Message *pxMsg)
{
    Sniper2_ClientVehicle_ArmouredCar *pxTruck = new Sniper2_ClientVehicle_ArmouredCar(SNIPER2_ENTITYCLASS_ARMOUREDCAR);

    pxTruck->HandleMessage(pxMsg);

    return pxTruck;
}


// match: 0x015F3280
Asura_AnimationAttachment_Animation *Sniper2_ClientVehicle_ArmouredCar::GetAnimationAttachment(unsigned int uAttachmentID)
{
    if (GetAttachmentManager()) {

        return static_cast<Asura_AnimationAttachment_Animation *>(GetAttachmentManager()->GetAnimationAttachment(uAttachmentID));
    }

    return NULL;
}


// match: 0x015F3320
void Sniper2_ClientVehicle_ArmouredCar::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime)
{
    PARENT::ReadFromClientCreateStream(xStream, fServerTime);

    if (m_pxInventorySystem == NULL) {

        InitialiseInventorySystem();
        InitialiseInstancePositionAndOrientation();


        if (m_pxInventorySystem != NULL && m_pxInventorySystem->IsMaster()) {

            Sniper2_Inventory_Group *pxWeaponGroup = m_pxInventorySystem->GetGroup(0xA4EE0986);
            if (pxWeaponGroup != NULL) {

                pxWeaponGroup->SetCurrentItemToDefaultItem(true);
            }

            pxWeaponGroup = NULL;
            pxWeaponGroup = m_pxInventorySystem->GetGroup(0xD0CDC21C);
            if (pxWeaponGroup != NULL) {

                pxWeaponGroup->SetCurrentItemToDefaultItem(true);
            }
        }
    }

    xStream >> m_fTimeToPlayTurretAnimUntil;
    xStream >> m_bTurretAnimDirectionIsLeft;

    if (m_pxInventorySystem != NULL && !m_bIsDestroyed) {

        ASURA_ASSERT(m_pxInventorySystem, "We REALLY need to have an inventory system to read into as otherwise the chunk data will be wrong");

        m_pxInventorySystem->ReadFromClientCreateStream(xStream);
    }

}


// match: 0x015F3510
void Sniper2_ClientVehicle_ArmouredCar::InitialiseInventorySystem()
{
    if (!m_bIsDestroyed) {


        if (m_pxInventorySystem == NULL) {

            m_pxInventorySystem = new Sniper2_Inventory_System(*this);
            m_pxInventorySystem->Reset();
            m_pxInventorySystem->SetAsMaster();
        }
    }
}
// match: 0x015F3610
unsigned int Sniper2_ClientVehicle_ArmouredCar::GetFuelCapMarkerParam(unsigned int uIndex)
{
    if (uIndex < uNUM_FUELCAPS) {

        return s_auFuelCapMarker[uIndex];
    }
    return 0;
}

// match: 0x015F3660
bool Sniper2_ClientVehicle_ArmouredCar::IsAttachWeakSpot(const unsigned int uAttachMarker) const
{
    Asura_Blueprint *pxBlueprint = GetBlueprint();

    if (pxBlueprint != NULL) {

        for (unsigned int u = 0; u < uNUM_FUELCAPS; ++u) {

            if ((u <= 3 && m_bHasFrontFuelTanks) || (u == 4 && m_bHasLeftFuelTanks) || (u == 5 && m_bHasRightFuelTanks)) {

                unsigned int uFuelCapMarkerHash = pxBlueprint->GetParameterAsHash(GetFuelCapMarkerParam(u), 0);
                if (uAttachMarker == uFuelCapMarkerHash) {

                    return true;
                }
            }
        }
    }
    return false;
}
// match: 0x015F3770
unsigned int Sniper2_ClientVehicle_ArmouredCar::GetDamagedBodyPartFromMarker(unsigned int uMarker) const
{
    const Asura_Blueprint *pxBlueprint = GetBlueprint();

    if (pxBlueprint != NULL) {

        for (unsigned int u = 0; u < uNUM_FUELCAPS; ++u) {


            if ((u <= 3 && m_bHasFrontFuelTanks) || (u == 4 && m_bHasLeftFuelTanks) || (u == 5 && m_bHasRightFuelTanks)) {

                unsigned int uFuelCapMarkerHash = pxBlueprint->GetParameterAsHash(GetFuelCapMarkerParam(u), 0);

                if (uMarker == uFuelCapMarkerHash) {

                    return pxBlueprint->GetParameterAsHash(s_auFuelCapDamagedBodyParts[u], 0);
                }
            }
        }
    }

    return 0;
}
