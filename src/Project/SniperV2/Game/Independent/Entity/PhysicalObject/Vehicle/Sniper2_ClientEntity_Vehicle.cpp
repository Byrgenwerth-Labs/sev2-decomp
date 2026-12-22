#include "Entity/PhysicalObject/Vehicle/Sniper2_ClientEntity_Vehicle.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_Vehicle_Messages.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ServerEntity_Vehicle.h"
#include "Entity/PhysicalObject/Asura_PhysicalObject_AttachmentManager.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves_Vehicle.h"
#include "Entity/Damage/Sniper2_EntityDamage_Apply.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Entity/Sniper2_Messages.h"
#include "Vehicle/Sniper2_Vehicle_AnimationHandler.h"
#include "Actor/Sniper2_Actor_PhysicsObjectHandler.h"
#include "Physics/Sniper2_Collision_Descriptor.h"
#include "Physics/Asura_Physics_Object.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Multiplayer/Sniper2_Multiplayer_Game.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_PlayerStats.h"
#include "Core/Sniper2_Settings.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Timers.h"
#include "Shakes/Asura_Shake_System.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"




// data: 0x01A359F4
static float dbg_fGravityScale = 5.0f;


// data: 0x01E64A2C
Asura_Hashed_List<Sniper2_ClientEntity_Vehicle> Sniper2_ClientEntity_Vehicle::s_xList(2, false);
// data: 0x01E64A40
static Asura_Collision_Box g_xDefaultCollBox(-4.3f, 4.3f, -4.8f, 0.0f, -4.3f, 4.3f);



















// match: 0x015D6180
Sniper2_ClientEntity_Vehicle::Sniper2_ClientEntity_Vehicle(unsigned short usClassification)
    : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED), Asura_ClientEntity_PhysicalObject(usClassification), Sniper2_ClientEntity_PhysicalObject(usClassification), m_pxAnimationHandler(NULL), m_bIsDestroyed(false), m_xAIVisionTimerInterp_P1(0.0f, -1.0f), m_xAIVisionTimerInterp_P2(0.0f, -1.0f)
    , m_fAIVisionTimer_P1(0.0f), m_fAIVisionTimer_P2(0.0f), m_pxPhysicsObjectHandler(NULL), m_fVelocity(0.0f), m_eMovementMode(MOVEMENT_MODE_IDLE), m_uWheelsDestroyedFlags(0u), m_uPassengerCount(0u), m_iShakeHandle(-1), m_uShakeBP(0u), m_uBulletCamRegistrationCount(0u)
{
    SetBlueprintTypeHashID(0x14638F2C);

    CreateDefaultAttachmentManager();

    s_xList.AddToList(this, true);
}

// match: 0x015D6720
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Sniper2_ClientEntity_Vehicle::~Sniper2_ClientEntity_Vehicle()
{
    if (m_pxAnimationHandler) {

        delete m_pxAnimationHandler;
    }

    if (m_pxPhysicsObjectHandler) {

        delete m_pxPhysicsObjectHandler;
        m_pxPhysicsObjectHandler = NULL;
        m_pxDynamicObject = NULL;
    }

    s_xList.RemoveFromList(this);
}
// match: 0x015D6960
void Sniper2_ClientEntity_Vehicle::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    PARENT::InitialiseFromBlueprint(xBlueprint);

    m_uShakeBP = xBlueprint.GetParameterAsHash(0x06854F06, 0u);
}


// match: 0x015D69F0
bool Sniper2_ClientEntity_Vehicle::HandleMessage(const Asura_Message *pxMsg)
{
    switch (pxMsg->GetMsgID()) {
    case SNIPER2_MSGID_PLAY_STOP_ANIM:
    case SNIPER2_MSGID_PLAY_START_ANIM:
    {

        if (m_pxAnimationHandler) {

            m_pxAnimationHandler->HandleMessage(pxMsg);
        }

        return true;
    }
    case SNIPER2_MSGID_DESTROY_VEHICLE_VIA_FUELCAP:
    case SNIPER2_MSGID_DESTROY_VEHICLE_VIA_EXPLOSIVE:
    {

        HandleVehicleDestructionFromMessage(pxMsg);

        return true;
    }
        break;

    case ASURA_MSG_CLIENTUPDATE:
    {
        const Sniper2_Message_Vehicle_ClientUpdate *pxData = static_cast<const Sniper2_Message_Vehicle_ClientUpdate *>(pxMsg->GetData());

        ProcessClientUpdate(pxData, pxMsg->GetSentTime(), true);

        return true;
    }
        break;

    default:
    {
        return PARENT::HandleMessage(pxMsg);
    }
    }

}


// match: 0x015D6B50
void Sniper2_ClientEntity_Vehicle::SetupDynamicObject(unsigned int uPhysicalObjectFlags)
{

}


// match: 0x015D6B90
void Sniper2_ClientEntity_Vehicle::OnDeath(const Sniper2_EntityDamage_ApplyToEntity &xDamage)
{

    if (Sniper2_Game_Core::IsLocalPlayer(xDamage.GetAttackerGuid()) || Sniper2_Game_Core::IsLocalPlayer(xDamage.GetParentGuid())) {

        Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_VEHICLESDESTROYED, 1u);
    }





    if (IsHostileToPlayer(true) && Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_KILL_TALLY) {

        Sniper2_Multiplayer_Game::SetRemainingEnemies(Sniper2_Multiplayer_Game::GetRemainingHostileAI() - 1);
    }
}


// match: 0x015D6C70
void Sniper2_ClientEntity_Vehicle::SetupPhysics()
{

    m_pxPhysicsObjectHandler = new Sniper2_Actor_PhysicsObjectHandler(GetGuid(), Sniper2_Actor_PhysicsObjectHandler::TYPE_REMOTE_CLIENT, g_xDefaultCollBox, Asura_Physics_Object::COLLISION_PROXY_OBB, 0x104);
    m_pxDynamicObject = m_pxPhysicsObjectHandler->GetPhysicsObject();

    if (m_pxDynamicObject) {

        m_pxDynamicObject->SetIgnore(false);
        m_pxDynamicObject->SetAxisConstraint(Asura_Physics_Object::AXIS_CONSTRAINT_NONE);
        m_pxDynamicObject->SetCollisionProxy(Sniper2_Actor_PhysicsObjectHandler::GetActorCollisionProxy(GetClassification(), false));
        m_pxDynamicObject->SetAssociatedEntityGuid(GetGuid());
        m_pxDynamicObject->SetActorsShouldSlideOffMe(true);
        m_pxDynamicObject->SetFlagsOfPolysToIgnore(0x104);
        m_pxDynamicObject->SetGravityScale(dbg_fGravityScale);
        m_pxDynamicObject->SetActorsDontPushMe(true);
        m_pxDynamicObject->SetActorDontPushActors(false);
        m_pxDynamicObject->SetCollisionGroups(2u);
        m_pxDynamicObject->SetCollisionGroupsToCollideWith(~0x18u);
        m_pxDynamicObject->SetInvMass(0.00001f);
        m_pxDynamicObject->SetActorMoveAsVehicle(true);
        m_pxDynamicObject->SetReportObjectCollisions(true);
    }
}


// match: 0x015D6EC0
const Sniper2_Collision_Descriptor *Sniper2_ClientEntity_Vehicle::GetDefaultCollisionDescriptor()
{
    Asura_Blueprint *pxBlueprint = GetBlueprint();

    if (!pxBlueprint)

        return NULL;


    unsigned int uCollisionBPHash = pxBlueprint->GetParameterAsHash(0xFCB85BA1, 0u);

    const Sniper2_Collision_Descriptor *pxCollDesc = Sniper2_Collision_Descriptor::GetDataByHash(uCollisionBPHash);
    return pxCollDesc;
}


// match: 0x015D6F60
void Sniper2_ClientEntity_Vehicle::PostCreateInitialise()
{




    if (!Asura_Network::IsServer()) {

        if (!m_pxDynamicObject) {

            SetupPhysics();
        }

        const Sniper2_Collision_Descriptor *pxCollDesc = GetDefaultCollisionDescriptor();
        if (pxCollDesc) {

            const Asura_Collision_Object *pxCollObj = pxCollDesc->GetCollisionBox();

            ASURA_ASSERT(pxCollObj, "Actor has no default collision object, physics won't be set up");
            if (pxCollObj) {

                m_pxDynamicObject->SetCollisionObject(pxCollObj);
            }
        }
    }
}


// match: 0x015D7080
void Sniper2_ClientEntity_Vehicle::PreDestructionShutdown()
{
    if (m_pxAnimationHandler) {

        m_pxAnimationHandler->Shutdown();
    }

    PARENT::PreDestructionShutdown();

    if (m_pxPhysicsObjectHandler) {

        delete m_pxPhysicsObjectHandler;
        m_pxPhysicsObjectHandler = NULL;
        m_pxDynamicObject = NULL;
    }
}


// match: 0x015D71A0
void Sniper2_ClientEntity_Vehicle::ProcessClientUpdate(const Sniper2_Message_Vehicle_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri)
{
    bool bProcessingPosAndOriAllowed = bProcessPosAndOri && !m_bControlledByBulletCam;

    PARENT::ProcessClientUpdate(pxData, fServerTime, bProcessingPosAndOriAllowed);

    if (Asura_Timers::GetGameTimeScale() > 0.1f) {

        m_fVelocity = pxData->GetVelocity();
        m_fAngVelocity = pxData->GetAngVelocity();
    }

    m_eMovementMode = pxData->GetMovementMode();

    if (!pxData->GetisVehicleDestroyed()) {

        m_bIsDestroyed = false;

    } else {

        m_bIsDestroyed = true;
    }

    m_uWheelsDestroyedFlags = pxData->GetWheelsDestroyedFlags();
    m_uPassengerCount = pxData->GetPassengerCount();

    if (!GetMovementSystem()) {

        InitialiseMovementSystem();
    }
}


// match: 0x015D74B0
void Sniper2_ClientEntity_Vehicle::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime)
{
    PARENT::ReadFromClientCreateStream(xStream, fServerTime);

    xStream >> m_bIsDestroyed;
    xStream >> m_uWheelsDestroyedFlags;
}


// match: 0x015D7540
float Sniper2_ClientEntity_Vehicle::GetCurrentAIVisionTimer(unsigned int uPlayer) const
{
    switch (uPlayer) {
    case 1000:
    {

        return m_fAIVisionTimer_P1;
    }
    case 1001:
    {
        return m_fAIVisionTimer_P2;
    }
    default:
    {
        return fSNIPER2_KNOWLEDGE_INVALID_TIMER;
    }
    }
}






// match: 0x015D75D0
void Sniper2_ClientEntity_Vehicle::RegisterControlledByBulletCam(const Asura_Vector_3 &xPredictedPosition, const Asura_Matrix_3x3 &xPredictedOrientation, const bool bFatalHit, const bool bFirer, const bool bIndirectRegistration)
{

    ++m_uBulletCamRegistrationCount;

    if (m_uBulletCamRegistrationCount > 1 && !bIndirectRegistration) {



        return;
    }


    PARENT::RegisterControlledByBulletCam(xPredictedPosition, xPredictedOrientation, bFatalHit, bFirer, bIndirectRegistration);

    TeleportTo(xPredictedPosition, xPredictedOrientation);
}
// match: 0x015D76C0
void Sniper2_ClientEntity_Vehicle::UnregisterControlledByBulletCam()
{
    ASURA_ASSERT(m_uBulletCamRegistrationCount > 0, "Bullet cam registration count mismatch.");
    if (m_uBulletCamRegistrationCount > 0) {

        --m_uBulletCamRegistrationCount;
    }


    if (m_uBulletCamRegistrationCount == 0) {

        PARENT::UnregisterControlledByBulletCam();
    }
}



// match: 0x015D77B0
void Sniper2_ClientEntity_Vehicle::Update()
{
    PARENT::Update();

    if (m_pxAnimationHandler) {

        m_pxAnimationHandler->Update();
    }

    UpdateShake();

    if (m_pxPhysicsObjectHandler) {

        const float fTimeStep = Asura_Timers::GetGameTimeSlice();
        Asura_Quat xWSCharacterOrient(GetCurrentOrientation());
        Asura_AVector3 xPosition(GetCurrentPosition());

        m_pxPhysicsObjectHandler->CalculateMovementUsingOrientationAndPosition(fTimeStep, xWSCharacterOrient, xPosition, true);
    }
}


// match: 0x015D7B50
bool Sniper2_ClientEntity_Vehicle::InitialiseMovementSystem()
{
    bool bRet = PARENT::InitialiseMovementSystem();

    if (bRet) {

        new Sniper2_Move_Vehicle(*m_pxMovementSystem);
        return true;

    } else {

        return false;
    }
}
// match: 0x015D7C30
void Sniper2_ClientEntity_Vehicle::AddVehicleAttachment(const Asura_Blueprint *pxBlueprint, unsigned int uAttachID)
{
    if (GetAttachmentManager()) {

        GetAttachmentManager()->AddAttachment(pxBlueprint, uAttachID, 0, 0);
        if (m_uWheelsDestroyedFlags) {

            unsigned int uTempFlags = m_uWheelsDestroyedFlags;
            unsigned int uWheel = 0;
            while (uTempFlags) {

                if (uTempFlags & 1) {

                    if (uAttachID == Sniper2_ServerEntity_Vehicle::GetWheelAttachHash(uWheel)) {

                        GetAttachmentManager()->ChangeAttachmentState(uAttachID, 0x766B9619, 0);
                    }
                }
                ++uWheel;
                uTempFlags >>= 1;
            }
        }
    }
}
// match: 0x015D7D90
void Sniper2_ClientEntity_Vehicle::UpdateShake()
{
    if (GetCanGenerateShake()) {

        if (GetMovementMode() == MOVEMENT_MODE_MOVING && !m_bIsDestroyed) {

            if (m_iShakeHandle == -1) {

                m_iShakeHandle = Asura_Shake_System::StartShake(m_uShakeBP, GetGuid());
            }

        } else {

            if (m_iShakeHandle != -1) {

                Asura_Shake_System::StopShakeByID(m_iShakeHandle);
                m_iShakeHandle = -1;
            }
        }
    }
}

// match: 0x015D7EF0
void Sniper2_ClientEntity_Vehicle::Render()
{
    if (!m_bIsDestroyed) {

        PARENT::Render();
    }


    if (m_pxAnimationHandler) {

        m_pxAnimationHandler->RenderDebugInfo();
    }

}
// match: 0x015D7F90
void Sniper2_ClientEntity_Vehicle::HandleVehicleDestructionFromMessage(const Asura_Message *pxMsg)
{
    if (m_pxAnimationHandler) {

        m_pxAnimationHandler->DestroyBoneDataModifiers();
    }

    GetAttachmentManager()->DestroyAllAttachments();

    if (m_pxAnimationHandler) {

        m_pxAnimationHandler->Shutdown();
        delete m_pxAnimationHandler;
        m_pxAnimationHandler = NULL;
    }

    unsigned int uAttackerGuid = ASURA_GUID_UNREGISTERED;
    unsigned int uAttackerParentGuid = ASURA_GUID_UNREGISTERED;

    if (pxMsg->GetMsgID() == SNIPER2_MSGID_DESTROY_VEHICLE_VIA_FUELCAP) {

        const Sniper2_Message_Tank_FuelTankDestroy *pxMsgData = static_cast<const Sniper2_Message_Tank_FuelTankDestroy *>(pxMsg->GetData());

        if (pxMsgData) {

            uAttackerGuid = pxMsgData->m_uAttackerGuid;
            uAttackerParentGuid = pxMsgData->m_uAttackerParentGuid;
        }

    } else {

        const Sniper2_Message_Tank_ExplosionDestroy *pxMsgData = static_cast<const Sniper2_Message_Tank_ExplosionDestroy *>(pxMsg->GetData());

        if (pxMsgData) {

            uAttackerGuid = pxMsgData->m_uAttackerGuid;
            uAttackerParentGuid = pxMsgData->m_uAttackerParentGuid;
        }
    }

    SetDestroyed(uAttackerGuid, uAttackerParentGuid);

    StopAllSounds();

    Asura_Entity_Client::RemoveFromUpdateableClientList(this);

    SetInvisibleFlag(true);

    if (m_pxPhysicsObjectHandler) {

        delete m_pxPhysicsObjectHandler;
        m_pxPhysicsObjectHandler = NULL;
        m_pxDynamicObject = NULL;
    }
}

// match: 0x015D8280
void Sniper2_ClientEntity_Vehicle::SetDestroyed(unsigned int xAttackerGuid, unsigned int uAttackerParentGuid)
{
    m_bIsDestroyed = true;

    if (GetCanGenerateShake()) {

        if (m_iShakeHandle != -1) {

            Asura_Shake_System::StopShakeByID(m_iShakeHandle);
            m_iShakeHandle = -1;
        }
    }

    if (Sniper2_Game_Core::IsLocalPlayer(xAttackerGuid) || Sniper2_Game_Core::IsLocalPlayer(uAttackerParentGuid)) {

        Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_VEHICLESDESTROYED, 1u);
    }





    if (IsHostileToPlayer(true) && Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_KILL_TALLY) {

        Sniper2_Multiplayer_Game::SetRemainingEnemies(Sniper2_Multiplayer_Game::GetRemainingHostileAI() - 1);
    }
}
