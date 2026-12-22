#include "Entity/PhysicalObject/Vehicle/Truck/Sniper2_ClientVehicle_Truck.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_Vehicle_Messages.h"
#include "Vehicle/Sniper2_Truck_AnimationHandler.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Asura_PhysicalObject_AttachmentManager.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Entity/Sniper2_Messages.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Core/Sniper2_TacticalNavigation.h"
// data: 0x01A35C64
static float fStep = 0.001f;














// data: 0x01E64CB8
Asura_Hashed_List<Sniper2_ClientVehicle_Truck> Sniper2_ClientVehicle_Truck::s_xList(2, false);












// match: 0x015EAEB0
Sniper2_ClientVehicle_Truck::Sniper2_ClientVehicle_Truck(unsigned short usClassification)
    : Asura_Entity(usClassification, 999u), Asura_ClientEntity_PhysicalObject(usClassification), Sniper2_ClientEntity_Vehicle(usClassification), m_fMovementAngle(0.0f), m_xVelocity(Asura_Maths::ZeroVector3)
{
    m_fTruckMovingPitchScale = 1.0f;
    m_fActualPitchScale = 1.0f;
    m_fMinPitchScale = 0.0f;
    m_fMaxPitchScale = 10.0f;
    m_bStopTruckSounds = false;
    m_bSoundsStopped = false;
    m_bHasLeftFuelTanks = false;
    m_bHasRightFuelTanks = false;
    m_bDriverHasDismounted = false;
    for (unsigned int u = 0; u < TRUCK_SOUNDS_NUM_SOUNDS; ++u) {
        m_aiSoundEventHandles[u] = -1;
        m_apxSoundEvent[u] = NULL;
    }
    m_auSoundEventBPParamHashIDs[TRUCK_SOUNDS_ENGINE_IDLE] = 0x19AEAF55;
    m_auSoundEventBPParamHashIDs[TRUCK_SOUNDS_ENGINE_MOVE] = 0x19B0AB52;
    m_auSoundEventBPParamHashIDs[TRUCK_SOUNDS_ADDITIONAL_MOVE_1] = 0xC2A2F737;
    m_auSoundEventBPParamHashIDs[TRUCK_SOUNDS_ADDITIONAL_MOVE_2] = 0xC2A2F737;
    s_xList.AddToList(this, true);
}
// match: 0x015EB250
Sniper2_ClientVehicle_Truck::~Sniper2_ClientVehicle_Truck()
{
    for (unsigned int u = 0; u < TRUCK_SOUNDS_NUM_SOUNDS; ++u) {
        if (m_aiSoundEventHandles[u] != -1) {
            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[u], -1.0f, true);
            m_aiSoundEventHandles[u] = -1;
        }
    }
    s_xList.RemoveFromList(this);
}





// match: 0x015EB3E0
void Sniper2_ClientVehicle_Truck::PostCreateInitialise()
{
    PARENT::PostCreateInitialise();

    m_pxAnimationHandler = new Sniper2_Truck_AnimationHandler(*this);
    m_pxAnimationHandler->Initialise();

    if (!IsVehicleDestroyed()) {
        Asura_Blueprint *pxBlueprint = GetBlueprint();
        if (pxBlueprint == NULL) {
            return;
        }

        m_bHasLeftFuelTanks = pxBlueprint->GetParameterAsBool(0x54C07E4B, false);
        m_bHasRightFuelTanks = pxBlueprint->GetParameterAsBool(0x1F93A184, false);

        Asura_Value xValue;
        m_uAttachmentIDHashIDs[TRUCK_ATTACHMENT_BACK] = 0xD07A72F0;
        m_uAttachmentIDHashIDs[TRUCK_ATTACHMENT_CANVAS] = 0x9D638521;
        m_uAttachmentIDHashIDs[TRUCK_ATTACHMENT_DOOR_LEFT] = 0xEE18C1DE;
        m_uAttachmentIDHashIDs[TRUCK_ATTACHMENT_DOOR_RIGHT] = 0xD555DB25;
        m_uAttachmentIDHashIDs[TRUCK_ATTACHMENT_SHELL] = 0x3FC6B147;
        m_uAttachmentIDHashIDs[TRUCK_ATTACHMENT_WHEELS_BACK_LEFT] = 0x8EEE4832;
        m_uAttachmentIDHashIDs[TRUCK_ATTACHMENT_WHEELS_BACK_RIGHT] = 0x4F311F51;
        m_uAttachmentIDHashIDs[TRUCK_ATTACHMENT_WHEELS_FRONT_LEFT] = 0xE9D961A8;
        m_uAttachmentIDHashIDs[TRUCK_ATTACHMENT_WHEELS_FRONT_RIGHT] = 0x51A9349B;
        m_uAttachmentIDHashIDs[TRUCK_ATTACHMENT_WINDSCREEN] = 0xA5A54DBD;
        m_uAttachmentIDHashIDs[TRUCK_ATTACHMENT_FUEL_TANK_LEFT] = 0x2289E7A4;
        m_uAttachmentIDHashIDs[TRUCK_ATTACHMENT_FUEL_CAP_LEFT] = 0x15183612;
        m_uAttachmentIDHashIDs[TRUCK_ATTACHMENT_FUEL_TANK_RIGHT] = 0x2F096E1F;
        m_uAttachmentIDHashIDs[TRUCK_ATTACHMENT_FUEL_CAP_RIGHT] = 0x8E44ED71;

        for (unsigned int u = 0; u < NUM_TRUCK_ATTACHMENTS; ++u) {
            bool bProcess = false;
            switch (u) {
            case TRUCK_ATTACHMENT_BACK:
            case TRUCK_ATTACHMENT_CANVAS:
            case TRUCK_ATTACHMENT_DOOR_LEFT:
            case TRUCK_ATTACHMENT_DOOR_RIGHT:
            case TRUCK_ATTACHMENT_SHELL:
            case TRUCK_ATTACHMENT_WHEELS_BACK_LEFT:
            case TRUCK_ATTACHMENT_WHEELS_BACK_RIGHT:
            case TRUCK_ATTACHMENT_WHEELS_FRONT_LEFT:
            case TRUCK_ATTACHMENT_WHEELS_FRONT_RIGHT:
            case TRUCK_ATTACHMENT_WINDSCREEN:
                bProcess = true;
                break;

            case TRUCK_ATTACHMENT_FUEL_TANK_LEFT:
            case TRUCK_ATTACHMENT_FUEL_CAP_LEFT:
                if (m_bHasLeftFuelTanks) {
                    bProcess = true;
                }
                break;

            case TRUCK_ATTACHMENT_FUEL_TANK_RIGHT:
            case TRUCK_ATTACHMENT_FUEL_CAP_RIGHT:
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
    }

    CreateSounds();
}



















// match: 0x015EB890
void Sniper2_ClientVehicle_Truck::CreateSounds()
{
    Asura_Blueprint *pxBlueprint = GetBlueprint();
    if (pxBlueprint == NULL) {
        return;
    }

    Asura_Value xValue;
    unsigned int uSoundEventHash = 0;
    for (unsigned int u = 0; u < TRUCK_SOUNDS_NUM_SOUNDS; ++u) {
        if (pxBlueprint->GetParameterValueByHashID(m_auSoundEventBPParamHashIDs[u], xValue)) {
            uSoundEventHash = xValue.GetHashIDValue();
            m_apxSoundEvent[u] = Asura_Sound_Event_Storage::FindEvent(uSoundEventHash);
            uSoundEventHash = 0;
        }
    }

    m_fMinPitchScale = pxBlueprint->GetParameterAsFloat(0xF2F66440, 0.0f);
    m_fMaxPitchScale = pxBlueprint->GetParameterAsFloat(0x865834D2, 10.0f);
}








// match: 0x015EBA20
Asura_AnimationAttachment_Animation *Sniper2_ClientVehicle_Truck::GetWheelAnimationAttachment(unsigned int uAttachmentID)
{
    if (GetAttachmentManager()) {
        return static_cast<Asura_AnimationAttachment_Animation *>(GetAttachmentManager()->GetAnimationAttachment(uAttachmentID));
    }
    return NULL;
}




// match: 0x015EBAC0
Asura_AnimationAttachment_Animation *Sniper2_ClientVehicle_Truck::GetLeftDoorAnimationAttachment()
{
    if (GetAttachmentManager()) {
        return static_cast<Asura_AnimationAttachment_Animation *>(GetAttachmentManager()->GetAnimationAttachment(m_uAttachmentIDHashIDs[TRUCK_ATTACHMENT_DOOR_LEFT]));
    }
    return NULL;
}




// match: 0x015EBB60
Asura_AnimationAttachment_Animation *Sniper2_ClientVehicle_Truck::GetRightDoorAnimationAttachment()
{
    if (GetAttachmentManager()) {
        return static_cast<Asura_AnimationAttachment_Animation *>(GetAttachmentManager()->GetAnimationAttachment(m_uAttachmentIDHashIDs[TRUCK_ATTACHMENT_DOOR_RIGHT]));
    }
    return NULL;
}




// match: 0x015EBC00
bool Sniper2_ClientVehicle_Truck::HandleMessage(const Asura_Message *pxMsg)
{
    switch (pxMsg->GetMsgID()) {
    case SNIPER2_MSGID_OPENDOOR:
        m_pxAnimationHandler->HandleMessage(pxMsg);
        return true;

    case ASURA_MSG_CLIENTUPDATE:
    {
        const Sniper2_Message_Truck_ClientUpdate *pxData = static_cast<const Sniper2_Message_Truck_ClientUpdate *>(pxMsg->GetData());
        ProcessClientUpdate(pxData, pxMsg->GetSentTime(), true);
        return true;
    }
    break;

    default:
        return PARENT::HandleMessage(pxMsg);
    }
}



























// match: 0x015EBD10
void Sniper2_ClientVehicle_Truck::ProcessClientUpdate(const Sniper2_Message_Truck_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri)
{
    PARENT::ProcessClientUpdate(pxData, fServerTime, bProcessPosAndOri);
    m_fMovementAngle = pxData->GetMovementAngle();
    m_xTargetTurnDirection = pxData->GetTargetTurnDirection();
    m_xVelocity = pxData->GetVelocity();
    if (pxData->GetDriverHasDismounted() == 0) {
        m_bDriverHasDismounted = false;
    } else {
        m_bDriverHasDismounted = true;
    }
}






// match: 0x015EBEF0
void Sniper2_ClientVehicle_Truck::Update()
{
    PARENT::Update();
    UpdateTruckSounds();
}





// match: 0x015EBF60
void Sniper2_ClientVehicle_Truck::UpdateTruckSounds()
{
    if (m_bDriverHasDismounted) {
        m_bStopTruckSounds = true;
    }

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

    if (m_bStopTruckSounds) {
        if (!m_bSoundsStopped) {
            m_bSoundsStopped = true;
            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[TRUCK_SOUNDS_ENGINE_IDLE], -1.0f, true);
            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[TRUCK_SOUNDS_ENGINE_MOVE], -1.0f, true);
            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[TRUCK_SOUNDS_ADDITIONAL_MOVE_1], -1.0f, true);
            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[TRUCK_SOUNDS_ADDITIONAL_MOVE_2], -1.0f, true);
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
    } else if (GetMovementMode() == MOVEMENT_MODE_IDLE) {
        if (m_aiSoundEventHandles[TRUCK_SOUNDS_ENGINE_MOVE] != -1) {
            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[TRUCK_SOUNDS_ENGINE_MOVE], -1.0f, true);
            m_aiSoundEventHandles[TRUCK_SOUNDS_ENGINE_MOVE] = -1;
        }
        if (m_aiSoundEventHandles[TRUCK_SOUNDS_ADDITIONAL_MOVE_1] != -1) {
            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[TRUCK_SOUNDS_ADDITIONAL_MOVE_1], -1.0f, true);
            m_aiSoundEventHandles[TRUCK_SOUNDS_ADDITIONAL_MOVE_1] = -1;
        }
        if (m_aiSoundEventHandles[TRUCK_SOUNDS_ADDITIONAL_MOVE_2] != -1) {
            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[TRUCK_SOUNDS_ADDITIONAL_MOVE_2], -1.0f, true);
            m_aiSoundEventHandles[TRUCK_SOUNDS_ADDITIONAL_MOVE_2] = -1;
        }

        if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[TRUCK_SOUNDS_ENGINE_IDLE])) {
            Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[TRUCK_SOUNDS_ENGINE_IDLE], xOurPos);
        } else if (m_apxSoundEvent[TRUCK_SOUNDS_ENGINE_IDLE] != NULL) {
            Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[TRUCK_SOUNDS_ENGINE_IDLE], &m_aiSoundEventHandles[TRUCK_SOUNDS_ENGINE_IDLE], &xOurPos, 1.0f, GetGuid(), 1.0f);
        }
    } else {
        if (m_aiSoundEventHandles[TRUCK_SOUNDS_ENGINE_IDLE] != -1) {
            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[TRUCK_SOUNDS_ENGINE_IDLE], -1.0f, true);
            m_aiSoundEventHandles[TRUCK_SOUNDS_ENGINE_IDLE] = -1;
        }

        if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[TRUCK_SOUNDS_ENGINE_MOVE])) {
            Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[TRUCK_SOUNDS_ENGINE_MOVE], xOurPos);
            float fNewPitchScale = (GetVelocity() / fMaxVelocity) * m_fTruckMovingPitchScale;
            if (fNewPitchScale > m_fActualPitchScale + fStep) {
                m_fActualPitchScale += fStep;
            } else {
                m_fActualPitchScale = fNewPitchScale;
            }
            m_fActualPitchScale = Asura_Maths::ClampToRange<float>(m_fActualPitchScale, m_fMinPitchScale, m_fMaxPitchScale);
            Asura_Sound_Event_System::SetPitchScale(m_aiSoundEventHandles[TRUCK_SOUNDS_ENGINE_MOVE], m_fActualPitchScale);
        } else if (m_apxSoundEvent[TRUCK_SOUNDS_ENGINE_IDLE] != NULL) {
            Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[TRUCK_SOUNDS_ENGINE_MOVE], &m_aiSoundEventHandles[TRUCK_SOUNDS_ENGINE_MOVE], &xOurPos, 1.0f, GetGuid(), 1.0f);
            m_fTruckMovingPitchScale = Asura_Sound_Event_System::GetPitchScale(m_aiSoundEventHandles[TRUCK_SOUNDS_ENGINE_MOVE]);
        }

        if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[TRUCK_SOUNDS_ADDITIONAL_MOVE_1])) {
            Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[TRUCK_SOUNDS_ADDITIONAL_MOVE_1], xFrontSoundPos);
        } else if (m_apxSoundEvent[TRUCK_SOUNDS_ADDITIONAL_MOVE_1] != NULL) {
            Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[TRUCK_SOUNDS_ADDITIONAL_MOVE_1], &m_aiSoundEventHandles[TRUCK_SOUNDS_ADDITIONAL_MOVE_1], &xFrontSoundPos, 1.0f, GetGuid(), 1.0f);
        }

        if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[TRUCK_SOUNDS_ADDITIONAL_MOVE_2])) {
            Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[TRUCK_SOUNDS_ADDITIONAL_MOVE_2], xBackSoundPos);
        } else if (m_apxSoundEvent[TRUCK_SOUNDS_ENGINE_IDLE] != NULL) {
            Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[TRUCK_SOUNDS_ADDITIONAL_MOVE_2], &m_aiSoundEventHandles[TRUCK_SOUNDS_ADDITIONAL_MOVE_2], &xBackSoundPos, 1.0f, GetGuid(), 1.0f);
        }
    }
}


















































































// match: 0x015ECC00
void Sniper2_ClientVehicle_Truck::StopAllSounds()
{
    for (unsigned int u = 0; u < TRUCK_SOUNDS_NUM_SOUNDS; ++u) {
        if (m_aiSoundEventHandles[u] != -1) {
            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[u], -1.0f, true);
        }
    }
}




// match: 0x015ECCB0
Asura_Entity *Sniper2_ClientVehicle_Truck::Create(const Asura_Message *pxMsg)
{
    Sniper2_ClientVehicle_Truck *pxTruck = new Sniper2_ClientVehicle_Truck(32790);
    pxTruck->HandleMessage(pxMsg);
    return pxTruck;
}




// match: 0x015ECDE0
unsigned int Sniper2_ClientVehicle_Truck::GetPassengerFlinchBPHash(Sniper2_ClientEntity_Actor &xActor)
{
    if (xActor.GetIsTruckDriver() ||
        xActor.GetIsTruckFrontPassenger() ||
        xActor.GetIsTruckTrooper1() ||
        xActor.GetIsTruckTrooper2() ||
        xActor.GetIsTruckTrooper3() ||
        xActor.GetIsTruckTrooper4() ||
        xActor.GetIsTruckTrooper5() ||
        xActor.GetIsTruckTrooper6())
    {
        Asura_Blueprint *pxTruckBlueprint = GetBlueprint();
        if (pxTruckBlueprint == NULL) {
            return 0;
        }

        unsigned int uPassengersBPHash = pxTruckBlueprint->GetParameterAsHash(0x8C67E927, 0);
        if (uPassengersBPHash == 0) {
            return 0;
        }

        Asura_Blueprint *pxPassengersBP = Asura_Blueprint_System::GetBlueprintByHashID(0x14638F2C, uPassengersBPHash);
        if (pxPassengersBP == NULL) {
            return 0;
        }

        unsigned int uPassengerBPHash = 0;
        if (xActor.GetIsTruckDriver()) {
            uPassengerBPHash = pxPassengersBP->GetParameterAsHash(0x992C9C1B, 0);
        } else if (xActor.GetIsTruckFrontPassenger()) {
            uPassengerBPHash = pxPassengersBP->GetParameterAsHash(0x992C9C1C, 0);
        } else if (xActor.GetIsTruckTrooper1()) {
            uPassengerBPHash = pxPassengersBP->GetParameterAsHash(0x992C9C1D, 0);
        } else if (xActor.GetIsTruckTrooper2()) {
            uPassengerBPHash = pxPassengersBP->GetParameterAsHash(0x992C9C1E, 0);
        } else if (xActor.GetIsTruckTrooper3()) {
            uPassengerBPHash = pxPassengersBP->GetParameterAsHash(0x992C9C1F, 0);
        } else if (xActor.GetIsTruckTrooper4()) {
            uPassengerBPHash = pxPassengersBP->GetParameterAsHash(0x992C9C20, 0);
        } else if (xActor.GetIsTruckTrooper5()) {
            uPassengerBPHash = pxPassengersBP->GetParameterAsHash(0x992C9C21, 0);
        } else if (xActor.GetIsTruckTrooper6()) {
            uPassengerBPHash = pxPassengersBP->GetParameterAsHash(0x992C9C22, 0);
        }

        if (uPassengerBPHash != 0) {
            Asura_Blueprint *pxPassengerBP = Asura_Blueprint_System::GetBlueprintByHashID(0x14638F2C, uPassengerBPHash);
            if (pxPassengerBP != NULL) {
                return pxPassengerBP->GetParameterAsHash(0x611596E7, 0);
            }
        }
    }

    return 0;
}



















// match: 0x015ED100
bool Sniper2_ClientVehicle_Truck::IsAttachWeakSpot(const unsigned int uAttachMarker) const
{
    Asura_Blueprint *pxBlueprint = GetBlueprint();
    if (pxBlueprint != NULL) {
        for (unsigned int u = 0; u < 6; ++u) {
            if ((u == 0 && m_bHasLeftFuelTanks) || (u == 1 && m_bHasRightFuelTanks)) {
                unsigned int uFuelCapMarkerHash = pxBlueprint->GetParameterAsHash(GetFuelCapMarkerParam(u), 0);
                if (uAttachMarker == uFuelCapMarkerHash) {
                    return true;
                }
            }
        }
    }
    return false;
}





// match: 0x015ED200
unsigned int Sniper2_ClientVehicle_Truck::GetFuelCapMarkerParam(unsigned int uIndex)
{
    if (uIndex == 0) {
        return 0xB9FB1D3F;
    } else {
        return 0x85BEEBE4;
    }
}



// match: 0x015ED250
unsigned int Sniper2_ClientVehicle_Truck::GetDamagedBodyPartFromMarker(unsigned int uMarker) const
{
    const Asura_Blueprint *pxBlueprint = GetBlueprint();
    if (pxBlueprint != NULL) {
        if (pxBlueprint->GetParameterAsBool(0x267EBFD6, false)) {
            unsigned int uLeftFuelCapMarkerHash = pxBlueprint->GetParameterAsHash(0xB9FB1D3F, 0);
            if (uMarker == uLeftFuelCapMarkerHash) {
                return pxBlueprint->GetParameterAsHash(0xE7F12CEB, 0);
            }
        }
    }
    return 0;
}
