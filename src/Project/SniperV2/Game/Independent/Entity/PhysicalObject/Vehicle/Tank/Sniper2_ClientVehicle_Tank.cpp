#include "Entity/PhysicalObject/Vehicle/Tank/Sniper2_ClientVehicle_Tank.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_Vehicle_Messages.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ClientEntity_Vehicle.h"
#include "Entity/PhysicalObject/Vehicle/Tank/Sniper2_ServerVehicle_Tank.h"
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
#include "Inventory/Sniper2_Inventory_Item.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Vehicle/Sniper2_Tank_AnimationHandler.h"









// data: 0x01E64C40
Asura_Hashed_List<Sniper2_ClientVehicle_Tank> Sniper2_ClientVehicle_Tank::s_xList(2, false);

// data: 0x01A35B78
static float dbg_fDontPlaySound = 0.05f;













// match: 0x015E3D10
Sniper2_ClientVehicle_Tank::Sniper2_ClientVehicle_Tank(unsigned short usClassification)
    : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED), Asura_ClientEntity_PhysicalObject(usClassification), Sniper2_ClientEntity_Vehicle(usClassification), m_fTimeToPlayTurretAnimUntil(0.0f), m_bTurretAnimDirectionIsLeft(false), m_fTankMovingPitchScale(1.0f), m_pxInventorySystem(NULL), m_eKnowledgeState(0u), m_fMinPitchScale(0.0f), m_fMaxPitchScale(10.0f), m_bOpenHatch(false), m_bHatchOpen(false), m_bCloseHatch(false), m_bHasFuelTanks(false), m_bDriverKilled(false)
{
    for (unsigned int u = 0; u < TANK_SOUNDS_NUM_SOUNDS; ++u) {

        m_aiSoundEventHandles[u] = -1;
        m_apxSoundEvent[u] = NULL;
    }

    m_auSoundEventBPParamHashIDs[TANK_SOUNDS_ENGINE_IDLE] = 0x19AEAF55;
    m_auSoundEventBPParamHashIDs[TANK_SOUNDS_ENGINE_MOVE] = 0x19B0AB52;
    m_auSoundEventBPParamHashIDs[TANK_SOUNDS_TRACKS_MOVE_1] = 0x0A0A5698;
    m_auSoundEventBPParamHashIDs[TANK_SOUNDS_TRACKS_MOVE_2] = 0x0A0A5698;
    m_auSoundEventBPParamHashIDs[TANK_SOUNDS_TURRET_MOVE] = 0xBC1A1B00;
    m_auSoundEventBPParamHashIDs[TANK_SOUNDS_TURRET_ELEVATE] = 0xF656CFF2;
    m_auSoundEventBPParamHashIDs[TANK_SOUNDS_MG_PIVOT] = 0x504E8909;

    m_fAIVisionTimer_P1 = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
    m_fAIVisionTimer_P2 = fSNIPER2_KNOWLEDGE_INVALID_TIMER;

    m_xAIVisionTimerInterp_P1.Reset(m_fAIVisionTimer_P1, -1.0f);
    m_xAIVisionTimerInterp_P2.Reset(m_fAIVisionTimer_P2, -1.0f);

    s_xList.AddToList(this, true);
}

// match: 0x015E4260
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Sniper2_ClientVehicle_Tank::~Sniper2_ClientVehicle_Tank()
{
    for (unsigned int u = 0; u < TANK_SOUNDS_NUM_SOUNDS; ++u) {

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


// match: 0x015E4460
void Sniper2_ClientVehicle_Tank::Update()
{
    PARENT::Update();

    if (!m_bIsDestroyed) {

        if (m_pxInventorySystem != NULL) {

            m_pxInventorySystem->Update();
        }

        UpdateTanksSounds();

        m_xAIVisionTimerInterp_P1.GetCurrent(m_fAIVisionTimer_P1);
        m_xAIVisionTimerInterp_P2.GetCurrent(m_fAIVisionTimer_P2);
    }
    else {

        for (unsigned int u = 0; u < TANK_SOUNDS_NUM_SOUNDS; ++u) {

            if (m_aiSoundEventHandles[u] != -1) {

                Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[u], -1.0f, true);
                m_aiSoundEventHandles[u] = -1;
            }
        }
    }
}



























// data: 0x01E64C54
static const float fANGULAR_VELOCITY_TO_SIDE_SPEED_CONSTANT = 1.0f / Asura_Maths::Deg90;
// match: 0x015E45B0
float Sniper2_ClientVehicle_Tank::GetLeftSideVelocity() const
{
    switch (GetMovementMode()) {
    case MOVEMENT_MODE_IDLE_TURNING:
    case MOVEMENT_MODE_TURNING_AWAY_FROM_ROUTE:
    case MOVEMENT_MODE_TURNING_AWAY_TURNING_TO_ROUTE:



        return GetAngVelocity() * fANGULAR_VELOCITY_TO_SIDE_SPEED_CONSTANT;

    default:

        return PARENT::GetLeftSideVelocity();
    }
}
// match: 0x015E4680
float Sniper2_ClientVehicle_Tank::GetRightSideVelocity() const
{
    switch (GetMovementMode()) {
    case MOVEMENT_MODE_IDLE_TURNING:
    case MOVEMENT_MODE_TURNING_AWAY_FROM_ROUTE:
    case MOVEMENT_MODE_TURNING_AWAY_TURNING_TO_ROUTE:



        return -GetAngVelocity() * fANGULAR_VELOCITY_TO_SIDE_SPEED_CONSTANT;

    default:

        return PARENT::GetRightSideVelocity();
    }
}


// match: 0x015E4710
void Sniper2_ClientVehicle_Tank::UpdateTanksSounds()
{
    if (!m_bIsDestroyed) {

        UpdateMovementSounds();

        UpdateTurretSounds();

        UpdateMGSounds();
    }
    else {

        for (unsigned int u = 0; u < TANK_SOUNDS_NUM_SOUNDS; ++u) {

            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[u], -1.0f, true);
        }
    }
}


// match: 0x015E47E0
void Sniper2_ClientVehicle_Tank::UpdateMovementSounds()
{
    Asura_Vector_3 xTracks1Pos(GetCurrentPosition());
    Asura_Vector_3 xTracks2Pos(GetCurrentPosition());
    Asura_Vector_3 xOurPos(GetCurrentPosition());

    float fMaxVelocity = 10.0f;
    float fMaxAngVelocity = 3.0f;

    GetWorldSpaceMarkerPoint(0x803D355E, &xTracks1Pos, NULL);
    GetWorldSpaceMarkerPoint(0x87BFD7A5, &xTracks2Pos, NULL);


    if (GetMovementMode() == MOVEMENT_MODE_IDLE) {



        if (m_aiSoundEventHandles[TANK_SOUNDS_ENGINE_MOVE] != -1) {

            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[TANK_SOUNDS_ENGINE_MOVE], -1.0f, true);
            m_aiSoundEventHandles[TANK_SOUNDS_ENGINE_MOVE] = -1;
        }



        if (m_aiSoundEventHandles[TANK_SOUNDS_TRACKS_MOVE_1] != -1) {

            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[TANK_SOUNDS_TRACKS_MOVE_1], -1.0f, true);
            m_aiSoundEventHandles[TANK_SOUNDS_TRACKS_MOVE_1] = -1;
        }



        if (m_aiSoundEventHandles[TANK_SOUNDS_TRACKS_MOVE_2] != -1) {

            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[TANK_SOUNDS_TRACKS_MOVE_2], -1.0f, true);
            m_aiSoundEventHandles[TANK_SOUNDS_TRACKS_MOVE_2] = -1;
        }



        if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[TANK_SOUNDS_ENGINE_IDLE])) {


            Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[TANK_SOUNDS_ENGINE_IDLE], xOurPos);
        }
        else {

            if (m_apxSoundEvent[TANK_SOUNDS_ENGINE_IDLE] != NULL) {

                Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[TANK_SOUNDS_ENGINE_IDLE], &m_aiSoundEventHandles[TANK_SOUNDS_ENGINE_IDLE], &xOurPos, 1.0f, GetGuid(), 1.0f);
            }
        }

    }
    else {



        if (m_aiSoundEventHandles[TANK_SOUNDS_ENGINE_IDLE] != -1) {

            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[TANK_SOUNDS_ENGINE_IDLE], -1.0f, true);
            m_aiSoundEventHandles[TANK_SOUNDS_ENGINE_IDLE] = -1;
        }



        if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[TANK_SOUNDS_ENGINE_MOVE])) {


            Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[TANK_SOUNDS_ENGINE_MOVE], xOurPos);
            float fPitchScale = (GetVelocity() / fMaxVelocity) * m_fTankMovingPitchScale;

            if (GetMovementMode() == MOVEMENT_MODE_IDLE_TURNING) {

                fPitchScale = (Asura_Maths::Abs(GetAngVelocity()) / fMaxAngVelocity) * m_fTankMovingPitchScale;
            }

            fPitchScale = Asura_Maths::ClampToRange<float>(fPitchScale, m_fMinPitchScale, m_fMaxPitchScale);

            Asura_Sound_Event_System::SetPitchScale(m_aiSoundEventHandles[TANK_SOUNDS_ENGINE_MOVE], fPitchScale);

        }
        else {

            if (m_apxSoundEvent[TANK_SOUNDS_ENGINE_IDLE] != NULL) { // BUG: the original tests the idle event, not ENGINE_MOVE, which it plays

                Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[TANK_SOUNDS_ENGINE_MOVE], &m_aiSoundEventHandles[TANK_SOUNDS_ENGINE_MOVE], &xOurPos, 1.0f, GetGuid(), 1.0f);
                m_fTankMovingPitchScale = Asura_Sound_Event_System::GetPitchScale(m_aiSoundEventHandles[TANK_SOUNDS_ENGINE_MOVE]);
            }
        }



        if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[TANK_SOUNDS_TRACKS_MOVE_1])) {


            Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[TANK_SOUNDS_TRACKS_MOVE_1], xTracks1Pos);
        }
        else {

            if (m_apxSoundEvent[TANK_SOUNDS_TRACKS_MOVE_1] != NULL) {

                Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[TANK_SOUNDS_TRACKS_MOVE_1], &m_aiSoundEventHandles[TANK_SOUNDS_TRACKS_MOVE_1], &xTracks1Pos, 1.0f, GetGuid(), 1.0f);
            }
        }



        if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[TANK_SOUNDS_TRACKS_MOVE_2])) {


            Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[TANK_SOUNDS_TRACKS_MOVE_2], xTracks2Pos);
        }
        else {

            if (m_apxSoundEvent[TANK_SOUNDS_ENGINE_IDLE] != NULL) { // BUG: the original tests the idle event, not TRACKS_MOVE_2, which it plays

                Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[TANK_SOUNDS_TRACKS_MOVE_2], &m_aiSoundEventHandles[TANK_SOUNDS_TRACKS_MOVE_2], &xTracks2Pos, 1.0f, GetGuid(), 1.0f);
            }
        }
    }
}




// match: 0x015E4F90
void Sniper2_ClientVehicle_Tank::UpdateTurretSounds()
{
    Sniper2_Tank_AnimationHandler *pxTankAnimHandler = static_cast<Sniper2_Tank_AnimationHandler *>(m_pxAnimationHandler);

    if (pxTankAnimHandler == NULL) {

        return;
    }

    Asura_Vector_3 xTurretPivotPos(GetCurrentPosition());

    GetWorldSpaceMarkerPoint(0x11147152, &xTurretPivotPos, NULL);

    float fTargetTime = GetTimeToPlayTurretAnimUntil();
    float fCurrentTime = pxTankAnimHandler->GetTurretCurrentTime();

    float fTimeDiff = Asura_Maths::Abs(fCurrentTime - fTargetTime);

    if (fTimeDiff > dbg_fDontPlaySound) {



        if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[TANK_SOUNDS_TURRET_MOVE])) {

            Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[TANK_SOUNDS_TURRET_MOVE], xTurretPivotPos);
        }
        else {

            if (m_apxSoundEvent[TANK_SOUNDS_TURRET_MOVE] != NULL) {

                Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[TANK_SOUNDS_TURRET_MOVE], &m_aiSoundEventHandles[TANK_SOUNDS_TURRET_MOVE], &xTurretPivotPos, 1.0f, GetGuid(), 1.0f);
            }
        }
    }
    else {



        if (m_aiSoundEventHandles[TANK_SOUNDS_TURRET_MOVE] != -1) {

            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[TANK_SOUNDS_TURRET_MOVE], -1.0f, true);
            m_aiSoundEventHandles[TANK_SOUNDS_TURRET_MOVE] = -1;
        }
    }

    if (!m_xTurretAimDir.ApproximatelyEquals(m_xLastTurretAimDir, 0.001f)) {



        if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[TANK_SOUNDS_TURRET_ELEVATE])) {

            Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[TANK_SOUNDS_TURRET_ELEVATE], xTurretPivotPos);
        }
        else {

            if (m_apxSoundEvent[TANK_SOUNDS_TURRET_ELEVATE] != NULL) {

                Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[TANK_SOUNDS_TURRET_ELEVATE], &m_aiSoundEventHandles[TANK_SOUNDS_TURRET_ELEVATE], &xTurretPivotPos, 1.0f, GetGuid(), 1.0f);
            }
        }
    }
    else {



        if (m_aiSoundEventHandles[TANK_SOUNDS_TURRET_ELEVATE] != -1) {

            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[TANK_SOUNDS_TURRET_ELEVATE], -1.0f, true);
            m_aiSoundEventHandles[TANK_SOUNDS_TURRET_ELEVATE] = -1;
        }
    }

    m_xLastTurretAimDir = m_xTurretAimDir;
}


// match: 0x015E5380
void Sniper2_ClientVehicle_Tank::UpdateMGSounds()
{
    Asura_Vector_3 xMGPivotPos(GetCurrentPosition());

    GetWorldSpaceMarkerPoint(0x2BFA215D, &xMGPivotPos, NULL);


    if (!m_xMGAimDir.ApproximatelyEquals(m_xLastMGAimDir, 0.000001f)) {



        if (Asura_Sound_Event_System::IsPlaying(m_aiSoundEventHandles[TANK_SOUNDS_MG_PIVOT])) {

            Asura_Sound_Event_System::UpdatePosition(m_aiSoundEventHandles[TANK_SOUNDS_MG_PIVOT], xMGPivotPos);
        }
        else {

            if (m_apxSoundEvent[TANK_SOUNDS_MG_PIVOT] != NULL) {

                Asura_Sound_Event_System::PlayEvent(m_apxSoundEvent[TANK_SOUNDS_MG_PIVOT], &m_aiSoundEventHandles[TANK_SOUNDS_MG_PIVOT], &xMGPivotPos, 1.0f, GetGuid(), 1.0f);
            }
        }
    }
    else {



        if (m_aiSoundEventHandles[TANK_SOUNDS_MG_PIVOT] != -1) {

            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[TANK_SOUNDS_MG_PIVOT], -1.0f, true);
            m_aiSoundEventHandles[TANK_SOUNDS_MG_PIVOT] = -1;
        }
    }

    m_xLastMGAimDir = m_xMGAimDir;

}


// match: 0x015E55A0
void Sniper2_ClientVehicle_Tank::StopAllSounds()
{
    for (unsigned int u = 0; u < TANK_SOUNDS_NUM_SOUNDS; ++u)

        if (m_aiSoundEventHandles[u] != -1) {

            Asura_Sound_Event_System::Stop(m_aiSoundEventHandles[u], -1.0f, true);
        }

}


// match: 0x015E5650
void Sniper2_ClientVehicle_Tank::SetupDynamicObject(unsigned int uPhysicalObjectFlags)
{

}


// match: 0x015E5690
Asura_Entity *Sniper2_ClientVehicle_Tank::Create(const Asura_Message *pxMsg)
{
    Sniper2_ClientVehicle_Tank *pxTank = new Sniper2_ClientVehicle_Tank(SNIPER2_ENTITYCLASS_TANK);

    pxTank->HandleMessage(pxMsg);

    return pxTank;
}




// match: 0x015E57C0
void Sniper2_ClientVehicle_Tank::PostCreateInitialise()
{
    PARENT::PostCreateInitialise();

    if (m_bIsDestroyed) {

        return;
    }

    m_pxAnimationHandler = new Sniper2_Tank_AnimationHandler(*this);
    m_pxAnimationHandler->Initialise();

    if (!m_bIsDestroyed) {

        Asura_Blueprint *pxBlueprint = GetBlueprint();

        if (pxBlueprint == NULL) {

            return;
        }

        Asura_Value xValue;

        m_uAttachmentIDHashIDs[TANK_ATTACHMENT_TRACKS_LEFT] = 0x4639548F;
        m_uAttachmentIDHashIDs[TANK_ATTACHMENT_TRACKS_RIGHT] = 0x81479E94;
        m_uAttachmentIDHashIDs[TANK_ATTACHMENT_FUEL_TANK_LEFT] = 0x2289E7A4;
        m_uAttachmentIDHashIDs[TANK_ATTACHMENT_FUEL_TANK_RIGHT] = 0x2F096E1F;
        m_uAttachmentIDHashIDs[TANK_ATTACHMENT_FUEL_CAP_LEFT] = 0x15183612;
        m_uAttachmentIDHashIDs[TANK_ATTACHMENT_FUEL_CAP_RIGHT] = 0x8E44ED71;
        m_uAttachmentIDHashIDs[TANK_ATTACHMENT_VIEWPORT] = 0x5841BB6B;

        m_bHasFuelTanks = pxBlueprint->GetParameterAsBool(0x267EBFD6, false);

        for (unsigned int u = 0; u < NUM_TANK_ATTACHMENTS; ++u) {




            if (u == TANK_ATTACHMENT_TRACKS_LEFT || u == TANK_ATTACHMENT_TRACKS_RIGHT || u == TANK_ATTACHMENT_VIEWPORT || ((u == TANK_ATTACHMENT_FUEL_TANK_LEFT || u == TANK_ATTACHMENT_FUEL_TANK_RIGHT || u == TANK_ATTACHMENT_FUEL_CAP_LEFT || u == TANK_ATTACHMENT_FUEL_CAP_RIGHT) && m_bHasFuelTanks)) {

                if (pxBlueprint->GetParameterValueByHashID(m_uAttachmentIDHashIDs[u], xValue)) {

                    m_uAttachmentBPHashIDs[u] = xValue.GetHashIDValue();
                }
            }
        }

        for (unsigned int u = 0; u < NUM_TANK_ATTACHMENTS; ++u) {




            if (u == TANK_ATTACHMENT_TRACKS_LEFT || u == TANK_ATTACHMENT_TRACKS_RIGHT || u == TANK_ATTACHMENT_VIEWPORT || ((u == TANK_ATTACHMENT_FUEL_TANK_LEFT || u == TANK_ATTACHMENT_FUEL_TANK_RIGHT || u == TANK_ATTACHMENT_FUEL_CAP_LEFT || u == TANK_ATTACHMENT_FUEL_CAP_RIGHT) && m_bHasFuelTanks)) {

                Asura_Blueprint *pxAttachBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(GetBlueprintTypeHashID(), m_uAttachmentBPHashIDs[u]);

                if (pxAttachBlueprint != NULL) {

                    AddVehicleAttachment(pxAttachBlueprint, m_uAttachmentIDHashIDs[u]);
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


// match: 0x015E5BE0
void Sniper2_ClientVehicle_Tank::CreateSounds()
{
    Asura_Blueprint *pxBlueprint = GetBlueprint();

    if (pxBlueprint == NULL) {

        return;
    }

    Asura_Value xValue;

    unsigned int uSoundEventHash = 0;

    for (unsigned int u = 0; u < TANK_SOUNDS_NUM_SOUNDS; ++u) {

        if (pxBlueprint->GetParameterValueByHashID(m_auSoundEventBPParamHashIDs[u], xValue)) {

            uSoundEventHash = xValue.GetHashIDValue();
            m_apxSoundEvent[u] = Asura_Sound_Event_Storage::FindEvent(uSoundEventHash);
            uSoundEventHash = 0;
        }
    }

    m_fMinPitchScale = pxBlueprint->GetParameterAsFloat(0xF2F66440, 0.0f);
    m_fMaxPitchScale = pxBlueprint->GetParameterAsFloat(0x865834D2, 10.0f);
}


// match: 0x015E5D70
void Sniper2_ClientVehicle_Tank::PreDestructionShutdown()
{
    PARENT::PreDestructionShutdown();

    if (m_pxInventorySystem != NULL) {

        m_pxInventorySystem->Shutdown();
    }
}


// match: 0x015E5DE0
void Sniper2_ClientVehicle_Tank::OnEntityActivate()
{
    PARENT::OnEntityActivate();

    Sniper2_Inventory_Item *pxCurrentWeapon = m_pxInventorySystem != NULL ? m_pxInventorySystem->GetCurrentItem(0xA4EE0986) : NULL;
    if (pxCurrentWeapon != NULL) {

        pxCurrentWeapon->RequestActivation(true, 0);
    }

    pxCurrentWeapon = m_pxInventorySystem != NULL ? m_pxInventorySystem->GetCurrentItem(0xD0CDC21C) : NULL;
    if (pxCurrentWeapon != NULL) {

        pxCurrentWeapon->RequestActivation(true, 0);
    }
}


// match: 0x015E5F00
void Sniper2_ClientVehicle_Tank::OnEntityDeactivate()
{
    Sniper2_Inventory_Item *pxCurrentWeapon = m_pxInventorySystem != NULL ? m_pxInventorySystem->GetCurrentItem(0xA4EE0986) : NULL;
    if (pxCurrentWeapon != NULL) {

        pxCurrentWeapon->RequestDeactivation(true, 0);
    }

    pxCurrentWeapon = m_pxInventorySystem != NULL ? m_pxInventorySystem->GetCurrentItem(0xD0CDC21C) : NULL;
    if (pxCurrentWeapon != NULL) {

        pxCurrentWeapon->RequestDeactivation(true, 0);
    }

    PARENT::OnEntityDeactivate();
}


// match: 0x015E6020
void Sniper2_ClientVehicle_Tank::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime)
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

    xStream >> m_bDriverKilled;

    if (!m_bIsDestroyed) {

        ASURA_ASSERT(m_pxInventorySystem, "We REALLY need to have an inventory system to read into as otherwise the chunk data will be wrong");

        if (m_pxInventorySystem != NULL) {

            m_pxInventorySystem->ReadFromClientCreateStream(xStream);
        }
    }
}


// match: 0x015E6230
bool Sniper2_ClientVehicle_Tank::HandleMessage(const Asura_Message *pxMsg)
{
    switch (pxMsg->GetMsgID()) {
    case ASURA_MSG_CLIENTUPDATE:
    {

        const Sniper2_Message_Tank_ClientUpdate *pxData = static_cast<const Sniper2_Message_Tank_ClientUpdate *>(pxMsg->GetData());

        ProcessClientUpdate(pxData, pxMsg->GetSentTime(), true);

        return true;
    }

    case SNIPER2_MSGID_ITEM_BEGIN_USING:
    case SNIPER2_MSGID_ITEM_BEGIN_IDLING:
    case SNIPER2_MSGID_ITEM_REQUEST_BEGIN_USAGE:
    case SNIPER2_MSGID_ITEM_REQUEST_END_USAGE:

        if (m_pxInventorySystem != NULL) {

            m_pxInventorySystem->HandleMessage(pxMsg);
        }
        return true;
    case SNIPER2_MSGID_COMMANDER_EMERGE:



        if (!m_bHatchOpen) {

            m_bOpenHatch = true;
        }
        return true;
    case SNIPER2_MSGID_COMMANDER_UNEMERGE:



        if (m_bHatchOpen) {

            m_bCloseHatch = true;
        }

        return true;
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


// match: 0x015E64B0
void Sniper2_ClientVehicle_Tank::ProcessClientUpdate(const Sniper2_Message_Tank_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri)
{
    PARENT::ProcessClientUpdate(pxData, fServerTime, bProcessPosAndOri);

    m_fTimeToPlayTurretAnimUntil = pxData->GetTimeToPlayTurretAnimUntil();
    if (pxData->GetTurretAnimIsToTheLeft() == 0) {

        m_bTurretAnimDirectionIsLeft = false;
    }
    else {

        m_bTurretAnimDirectionIsLeft = true;
    }

    m_xMGAimDir = pxData->GetMGAimDirection();
    m_xTurretAimDir = pxData->GetTurretAimDirection();

    m_bDriverKilled = pxData->GetIsDriverKilled();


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


// match: 0x015E69E0
void Sniper2_ClientVehicle_Tank::InitialiseInventorySystem()
{
    if (!m_bIsDestroyed) {


        if (m_pxInventorySystem == NULL) {

            m_pxInventorySystem = new Sniper2_Inventory_System(*this);
            m_pxInventorySystem->Reset();
            m_pxInventorySystem->SetAsMaster();
        }
    }
}


// match: 0x015E6AE0
Asura_AnimationAttachment_Animation *Sniper2_ClientVehicle_Tank::GetLeftTrackAnimationAttachment()
{
    if (GetAttachmentManager()) {

        return static_cast<Asura_AnimationAttachment_Animation *>(GetAttachmentManager()->GetAnimationAttachment(m_uAttachmentIDHashIDs[TANK_ATTACHMENT_TRACKS_LEFT]));
    }

    return NULL;
}


// match: 0x015E6B80
Asura_AnimationAttachment_Animation *Sniper2_ClientVehicle_Tank::GetRightTrackAnimationAttachment()
{
    if (GetAttachmentManager()) {

        return static_cast<Asura_AnimationAttachment_Animation *>(GetAttachmentManager()->GetAnimationAttachment(m_uAttachmentIDHashIDs[TANK_ATTACHMENT_TRACKS_RIGHT]));
    }

    return NULL;
}
// match: 0x015E6C20
bool Sniper2_ClientVehicle_Tank::IsAttachWeakSpot(const unsigned int uAttachMarker) const
{
    Asura_Blueprint *pxBlueprint = GetBlueprint();

    if (pxBlueprint != NULL) {

        if (pxBlueprint->GetParameterAsBool(0x267EBFD6, false)) {

            unsigned int uLeftFuelCapMarkerHash = pxBlueprint->GetParameterAsHash(0xB9FB1D3F, 0);
            if (uAttachMarker == uLeftFuelCapMarkerHash) {

                return true;
            }
            unsigned int uRightFuelCapMarkerHash = pxBlueprint->GetParameterAsHash(0x85BEEBE4, 0);
            if (uAttachMarker == uRightFuelCapMarkerHash) {

                return true;
            }
        }
    }
    return false;
}
// match: 0x015E6D00
unsigned int Sniper2_ClientVehicle_Tank::GetDamagedBodyPartFromMarker(unsigned int uMarker) const
{
    const Asura_Blueprint *pxBlueprint = GetBlueprint();

    if (pxBlueprint != NULL && pxBlueprint->GetParameterAsBool(0x267EBFD6, false)) {


        unsigned int uLeftFuelCapMarkerHash = pxBlueprint->GetParameterAsHash(0xB9FB1D3F, 0);
        if (uMarker == uLeftFuelCapMarkerHash) {


            return pxBlueprint->GetParameterAsHash(0xE7F12CEB, 0);
        }

        unsigned int uRightFuelCapMarkerHash = pxBlueprint->GetParameterAsHash(0x85BEEBE4, 0);
        if (uMarker == uRightFuelCapMarkerHash) {


            return pxBlueprint->GetParameterAsHash(0x168AD1B8, 0);
        }
    }
    return 0;
}
