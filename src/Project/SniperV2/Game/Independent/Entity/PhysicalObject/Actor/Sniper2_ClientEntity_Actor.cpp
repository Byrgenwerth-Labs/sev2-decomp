#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "AI/Asura_AI_Navigation.h"
#include "Actor/Sniper2_Actor_FidgetAnimHandler.h"
#include "Actor/Sniper2_Actor_HUDHandler.h"
#include "Actor/Sniper2_Actor_HUDPromptHandler.h"
#include "Actor/Sniper2_Actor_HeartRateHandler.h"
#include "Actor/Sniper2_Actor_InputHandler.h"
#include "Actor/Sniper2_Actor_Map.h"
#include "Actor/Sniper2_Actor_TaggingSystem.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "AnimTemplates/AxonSniper2_GS2_AnimTemplates.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/IK/Asura_Animation_IK_Chain_LOS.h"
#include "Animation/Sniper2_AnimFlags.h"
#include "Animation/Sniper2_AnimationEvent_System.h"
#include "Animation/Sniper2_Animation_BodyRig.h"
#include "Blackboard/Asura_Blackboard.h"
#include "Blueprint/Sniper2_Blueprint.h"
#include "CharacterAccessories/Sniper2_Character_Accessory.h"
#include "Cheat/Sniper2_Cheat_System.h"
#include "Core/Asura_AABB_Tree.h"
#include "Core/Asura_KDTree.h"
#include "Core/BrainTypes/Sniper2_Brain_Vehicle.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Maths.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Debugging/Asura_DebugOverlay.h"
#include "Debugging/Asura_DebugText.h"
#include "Decals/Asura_Decal_Manager.h"
#include "Decals/Asura_Decal_System.h"
#include "Decals/Asura_ObjectDecal_System.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "Entity/Asura_PosAndOriInterpolator.h"
#include "Entity/Damage/Sniper2_EntityDamage_Message_ApplyToEntity.h"
#include "Entity/Damage/Sniper2_EntityDamage_Message_RequestVictim.h"
#include "Entity/Damage/Sniper2_EntityDamage_Messages.h"
#include "Entity/Locations/Sniper2_ClientEntity_ViewPoint.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
#include "Entity/PhysicalObject/Actor/Sniper2_Actor_Messages.h"
#include "Entity/PhysicalObject/Asura_PhysicalObject_AttachmentManager.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Actor_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves_AI.h"
#include "Entity/PhysicalObject/Pickup/Sniper2_ClientEntity_Pickup.h"
#include "Entity/PhysicalObject/Pickup/Sniper2_Pickup_Messages.h"
#include "Entity/PhysicalObject/Pickup/Sniper2_ServerEntity_Pickup.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_ClientProjectile_GenericProjectile.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_GenericProjectileData.h"
#include "Entity/PhysicalObject/Trap/Sniper2_ClientEntity_Trap.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ClientEntity_Turret.h"
#include "Entity/PhysicalObject/Vehicle/ArmouredCar/Sniper2_ServerVehicle_ArmouredCar.h"
#include "Entity/PhysicalObject/Vehicle/PassengerCar/Sniper2_ClientVehicle_PassengerCar.h"
#include "Entity/PhysicalObject/Vehicle/PassengerCar/Sniper2_ServerVehicle_PassengerCar.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_Vehicle_Messages.h"
#include "Entity/PhysicalObject/Vehicle/Tank/Sniper2_ClientVehicle_Tank.h"
#include "Entity/PhysicalObject/Vehicle/Tank/Sniper2_ServerVehicle_Tank.h"
#include "Entity/PhysicalObject/Vehicle/Truck/Sniper2_ClientVehicle_Truck.h"
#include "Entity/PhysicalObject/Vehicle/Truck/Sniper2_ServerVehicle_Truck.h"
#include "Entity/PlayerInfo/Sniper2_ClientEntity_PlayerInfo.h"
#include "Entity/PlayerInfo/Sniper2_PlayerInfo_Stats.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Entity/Ragdoll/Asura_Ragdoll_Wrapper.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/Spawners/Asura_ClientEntity_StartPoint.h"
#include "Entity/Triggers/Asura_Project_Entity_ActionTrigger.h"
#include "Entity/Triggers/Asura_ServerEntity_ActionTrigger.h"
#include "FrontEnd/InGame/HUD/Sniper2_HUD_Scope.h"
#include "FrontEnd/Sniper2_FrontEnd_InGame.h"
#include "FrontEnd/Sniper2_Frontend_Multiplayer.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Inventory/Groups/Sniper2_InventoryGroup_Weapons.h"
#include "Inventory/Items/Sniper2_InventoryItem_Health.h"
#include "Inventory/Items/Sniper2_InventoryItem_Projectile.h"
#include "Inventory/Sniper2_AmmoStore.h"
#include "Inventory/Sniper2_InventoryItem_Messages.h"
#include "Inventory/Sniper2_Inventory_HashIDs.h"
#include "Inventory/Sniper2_Inventory_ItemTypes.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Knowledge/KnowledgeSystemTypes/Axon_Knowledge_System_Standard.h"
#include "Knowledge/Sniper2_Knowledge_System_Vehicle.h"
#include "Mesh/Asura_Mesh.h"
#include "Multiplayer/Sniper2_Multiplayer_Game.h"
#include "Network/Online/Asura_Lobby.h"
#include "Network/Sniper2_Player.h"
#include "Network/Sniper2_Stats.h"
#include "Physics/Asura_Physics.h"
#include "Physics/Asura_Physics_CollisionReport.h"
#include "Physics/Asura_Physics_Ragdoll.h"
#include "Physics/Sniper2_Collision_Descriptor.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Render.h"
#include "Rewards/Sniper2_Rewards_System.h"
#include "Shakes/Asura_Shake_System.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Sound/Asura_Sound_Mixer.h"
#include "SpecialFX/Pfx/Asura_PFX_Source.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Templates.h"
#include "SpecialFX/Pfx/Sniper2_PFX_SkinEffect.h"
#include "Teleport/Asura_Teleport_Messages.h"
#include "Teleport/Asura_Teleport_System.h"
#include "datacapture/Asura_Datacapture.h"
#include "mesh/Sniper2_PolygonFlags.h"
#include "sound/Sniper2_Sound_HashID_Constants.h"
#include "Core/Asura_TextureManagement.h"










static float dbg_fFloorLOSDistance = 1.0f; // data: 0x01A34A9C
static float dbg_fNoSpeedChangeTimer = 0.3f; // data: 0x01A34AA0
static float dbg_fPickupDelayTime = 1.0f; // data: 0x01A34AA4





static Asura_Collision_Box g_xDefaultCollBox(-0.3f, 0.3f, 0.0f, -1.8f, -0.3f, 0.3f); // data: 0x01E64314
static bool g_bRenderPosAndOri = false; // data: 0x01E64274
bool Sniper2_ClientEntity_Actor::s_bShowSectionBB = false; // data: 0x01E64275
int Sniper2_ClientEntity_Actor::s_iBodyPartToShow = SNIPER2_NUM_BODY_PARTS; // data: 0x01A34AA8
bool Sniper2_ClientEntity_Actor::s_bShowBodyLOSMesh = false; // data: 0x01E64276
float Sniper2_ClientEntity_Actor::s_fExistingRagdollHitModifier = 0.5f; // data: 0x01A34AAC
float Sniper2_ClientEntity_Actor::s_fRagdollInitialImpulseModifier = 0.5f; // data: 0x01A34AB0
bool Sniper2_ClientEntity_Actor::s_bUseBoundingBoxForTaggingLOSTest = false; // data: 0x01E64277
float Sniper2_ClientEntity_Actor::s_afFallDamages[5] = { 0.0f }; // data: 0x01E64278
float Sniper2_ClientEntity_Actor::s_afFallThresholds[5] = { 0.0f }; // data: 0x01E6428C
float Sniper2_ClientEntity_Actor::s_afImpactCamMinOffset[5] = { 0.0f }; // data: 0x01E642A0
float Sniper2_ClientEntity_Actor::s_fADSDropFallingTimeThreshold = 0.0f; // data: 0x01E642B4
unsigned int Sniper2_ClientEntity_Actor::s_auFallShakes[5] = { 0 }; // data: 0x01E642B8


static float dbg_fMaxMovingOrientationAngVel = Asura_Maths::DegToRad(360.0f); // data: 0x01E64340
static float dbg_fMaxAimRightLeftLimit = Pi; // data: 0x01E64344
static float dbg_fOutOfWorldFallThreshold = 100.0f; // data: 0x01A34AB4

static bool dvs_bRagdollWhenCarried = false; // data: 0x01E642CC

static bool dvs_bSniper2_RenderPickupBBs = false; // data: 0x01E642CD
static float dvs_fSniper2_PickupSearchBoxWidth = 1.1f; // data: 0x01A34AB8
static float dvs_fSniper2_PickupSearchBoxHeight = 1.2f; // data: 0x01A34ABC
static float dvs_fSniper2_PickupSearchBoxDepth = 1.2f; // data: 0x01A34AC0
static float dvs_fSniper2_PickupSearchBoxOffsetX = 0.1f; // data: 0x01A34AC4
static float dvs_fSniper2_PickupSearchBoxOffsetY = 0.1f; // data: 0x01A34AC8
static float dvs_fSniper2_PickupSearchCorpseWidth = 0.3f; // data: 0x01A34ACC
static float dvs_fSniper2_PickupSearchCorpseHeight = 0.5f; // data: 0x01A34AD0
static float dvs_fSniper2_PickupSearchCorpseDepth = 0.4f; // data: 0x01A34AD4

static bool dvs_bSniper2_AdjustWeaponAim = false; // data: 0x01E642CE
static float dvs_fSniper2_AdjustWeaponAimLimit = 20.0f; // data: 0x01A34AD8

static float dvs_fSniper2_WeaponDropDelay = 0.2f; // data: 0x01A34ADC

static bool dvs_bSniper2_DebugPlayerInventory = false; // data: 0x01E642CF

// data: 0x019DEFDC
static const char *const szBACK_HIT = "BackHit";
// data: 0x019DEFE0
static const char *const szFRONT_HIT = "FrontHit";
// data: 0x019DEFE4
static const char *const szLEFT_HIT = "LeftHit";
// data: 0x019DEFE8
static const char *const szRIGHT_HIT = "RightHit";
// data: 0x019DEFEC
static const char *const szNUMBER_OF_VERSIONS = ".NumberOfVersions";
// data: 0x019DEFF0
static const char *const szBASE_ANIM = ".Anim0";














Asura_Hashed_List<Sniper2_ClientEntity_Actor> Sniper2_ClientEntity_Actor::s_xList(5, NULL); // data: 0x01E64348
Asura_Hashed_List<Sniper2_ClientEntity_Actor> Sniper2_ClientEntity_Actor::s_xRagdolledList(2, NULL); // data: 0x01E6435C
// match: 0x01546D40
// Sniper2_ClientEntity_Actor::Sniper2_ClientEntity_Actor
Sniper2_ClientEntity_Actor::Sniper2_ClientEntity_Actor(unsigned short usClassification)
    : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED)
    , Asura_ClientEntity_PhysicalObject(usClassification)
    , PARENT(usClassification)
    , m_pxAnimationHandler(NULL)
    , m_pxActorCamera(NULL)
    , m_pxHUDHandler(NULL)
    , m_pxInventorySystem(NULL)
    , m_pxPhysicsObjectHandler(NULL)
    , m_pxMoveTestsHandler(NULL)
    , m_pxHeartRateHandler(NULL)
    , m_pxMoveDirInterpolator(NULL)
    , m_uLoadoutBP(0)
    , m_xAimDirection(Asura_Maths::ZeroVector3)
    , m_xMovementDirection(Asura_Maths::ZeroVector3)
    , m_fMovementDirectionMinAngVel(Asura_Maths::Deg360)
    , m_fMovementDirectionMaxAngVel(Asura_Maths::Deg360 * 2.0f)
    , m_fMovementDirectionMaxAngleForMinAngVel(Asura_Maths::Deg90)
    , m_fMovementDirectionMinAngleForMaxAngVel(Asura_Maths::Deg180)
    , m_fInitialMinAngVel(Asura_Maths::Deg360)
    , m_fInitialMaxAngVel(Asura_Maths::Deg360 * 2.0f)
    , m_fInitialMaxAngleForMinAngVel(Asura_Maths::Deg90)
    , m_fInitialMinAngleForMaxAngVel(Asura_Maths::Deg180)
    , m_fCurrNearFocusDistance(0.0f)
    , m_fCurrFarFocusDistance(0.0f)
    , m_bIsRagdoll(false)
    , m_fTurnAnimAngVelScale(1.0f)
    , m_uActorFlags(0)
    , m_xOldFwdForAimDirReset(Asura_Maths::ZeroAVector3)
    , m_bGotOldFwdForAimDirReset(false)
    , m_usFlagsToIgnore(260)
    , m_uPlayerInfoGuid(ASURA_GUID_UNREGISTERED)
    , m_uLastPlayerInfoGuid(ASURA_GUID_UNREGISTERED)
    , m_uDeadAnimHashID(ASURA_GUID_UNREGISTERED)
    , m_eCoverState(SNIPER2_COVER_NONE)
    , m_bFacingRightBeforeMove(false)
    , m_bFacingLeftBeforeMove(false)
    , m_eMovementSpeed(SNIPER2_MOVESPEED_BEGIN)
    , m_ePreviousMovementSpeed(SNIPER2_MOVESPEED_BEGIN)
    , m_eActorStance(SNIPER2_STAND)
    , m_ePreviousStance(SNIPER2_NUM_STANCES)
    , m_ePreviousFramesStance(SNIPER2_NUM_STANCES)
    , m_eStanceCoverTransitionPending(SNIPER2_NUM_STANCES)
    , m_fStanceChangeDelay(0.0f)
    , m_bStanceValid(true)
    , m_fTimeFalling(0.0f)
    , m_fYPosAtFallStart(LargeFloat)
    , m_uDogTagThiefId(ASURA_GUID_UNREGISTERED)
    , m_fInnerTargetingRadius(0.25f)
    , m_fOuterTargetingRadius(0.75f)
    , m_uTargetTurret(ASURA_GUID_UNREGISTERED)
    , m_uOccupiedTurretGuid(ASURA_GUID_UNREGISTERED)
    , m_uVehicleDismountAnim(0)
    , m_uTrooperDismountStandAnim(0)
    , m_uTrooperDismountWalkAnim(0)
    , m_uTrooperDismountExitBackAnim(0)
    , m_uTrooperDismountExitOverAnim(0)
    , m_uTrooperDismountExitBehindAnim(0)
    , m_uTrooperDismountExitLandAnim(0)
    , m_uWalkToExitMarkerHash(0)
    , m_uDismountExitMarkerHash(0)
    , m_uVehicleGuid(ASURA_GUID_UNREGISTERED)
    , m_bDismountVehicle(false)
    , m_bTrooperDismountVehicleViaBack(false)
    , m_bTrooperDismountVehicleViaSide(false)
    , m_bIsTrooperPassenger(false)
    , m_uTankCommanderIdleAnim(0)
    , m_uTankCommanderEmergeAnim(0)
    , m_uTankCommanderEmergedIdleAnim(0)
    , m_uTankCommanderUnemergeAnim(0)
    , m_bShouldEmerge(false)
    , m_bShouldUnemerge(false)
    , m_bProneTriggerTransitionPending(false)
    , m_uForcedFidgetTemplateOverride(0xFFFFFFFF)
    , m_bDeadBodyHasBeenMoved(false)
    , m_fRagdollTimer(0.0f)
    , m_bDroppedWeapon(false)
    , m_xEmergencyIgnorePhysHandle(-1)
    , m_uPickUpSound(0)
    , m_uPickUpSoundDirect(0)
    , m_fCollectPickupMessageTimeStamp(0.0f)
    , m_xImpactStrengthForRagdoll(Asura_Maths::ZeroVector3)
    , m_xImpactPosForRagdoll(Asura_Maths::ZeroVector3)
    , m_xLastDamageImpulse(Asura_Maths::ZeroVector3)
    , m_bHUDInfo_ShowDogTagTheftMessage(false)
    , m_fDogTagThiefMessageTimer(0.0f)
    , m_uCurrentVocalHandle(-1)
    , m_eCurrentVocalEvent(NUM_VOCAL_EVENTS)
    , m_bVocalsDisabled(false)
    , m_uLowHealthSoundHandle(-1)
    , m_uLowHealthSoundHash(0)
    , m_uDeathStingSoundHash(0)
    , m_eAuralMode(AURAL_MODE_NORMAL)
    , m_fAuralModeTimer(0.0f)
    , m_fAuralModeThreshold(10.0f)
    , m_fPickupDelayTimer(0.0f)
    , m_bIsTired(false)
    , m_fTiredTimer(0.0f)
    , m_fTiredThreshold(0.0f)
    , m_fIncapacitatedTimer(0.0f)
    , m_fIncapacitatedTime(0.0f)
    , m_uResuscitationTarget(ASURA_GUID_UNREGISTERED)
    , m_bIsResuscitating(false)
    , m_bResuscitationComplete(false)
    , m_bIsBeingResuscitated(false)
    , m_fResuscitationTimer(10.0f)
    , m_fResuscitationTime(10.0f)
    , m_bBulletCamActive(false)
    , m_bIsSearchingCorpse(false)
    , m_uCorpseSearchGuid(ASURA_GUID_UNREGISTERED)
    , m_fCorpseSearchTimer(0.0f)
    , m_bIsUsingCrate(false)
    , m_uCrateGuid(ASURA_GUID_UNREGISTERED)
    , m_bIsCarryingBody(false)
    , m_uCarryingBodyGuid(ASURA_GUID_UNREGISTERED)
    , m_uBeingCarriedByGuid(ASURA_GUID_UNREGISTERED)
    , m_eCarryState(SNIPER2_NUM_CARRY_STATES)
    , m_uStealthKillTargetGuid(ASURA_GUID_UNREGISTERED)
    , m_uStealthKillerGuid(ASURA_GUID_UNREGISTERED)
    , m_uFacialAnimFaceHash(0)
    , m_uDetailedLOSSkin(0)
    , m_fPlayerRestartPosAndOriInterpolationScale(1.0f)
    , m_fSpawnTimeStamp(0.0f)
    , m_fLowHealthMixerThreshold(20.0f)
    , m_fLowHealthSoundThreshold(20.0f)
    , m_fFallShoutThreshold(0.55f)
    , m_uCurrentPlayerKnowledgeState(3)
    , m_fAIVisionTimer_P1(0.0f)
    , m_fAIVisionTimer_P2(0.0f)
    , m_uCurrentAlertState(0)
    , m_uCurrentTorsoFlinch(0)
    , m_uCurrentLegsFlinch(0)
    , m_uCurrentArmsFlinch(0)
    , m_xAIVisionTimerInterp_P1(0.0f, -1.0f)
    , m_xAIVisionTimerInterp_P2(0.0f, -1.0f)
    , m_fNoSpeedChangeTimer(0.0f)
    , m_fMaxHealth(100.0f)
    , m_iSoundMaskingShakeHandle(-1)
    , m_iSprintingShakeHandle(-1)
    , m_uCorpseSearcher(ASURA_GUID_UNREGISTERED)
    , m_bSentPlayerDeadMessage(false)
    , m_uCurrentAITarget(ASURA_GUID_UNREGISTERED)
    , m_fDeathTimer(0.0f)
    , m_uGS2AttachID(0)




{
    SetBlueprintTypeHashID(0x0585A9F5);

    m_eGroundType = Sniper2_Actor_PhysicsObjectHandler::GT_ON_FLOOR;

    SetEntityAlwaysMoves(true);

    SetClientControlsSkinAndAnim(true);


    if (s_afFallDamages[0] == 0.0f) {


        IntialiseFallTypesData();
    }


    if (!Asura_Network::IsServer()) {


        m_pxPhysicsObjectHandler = new Sniper2_Actor_PhysicsObjectHandler(GetGuid(), Sniper2_Actor_PhysicsObjectHandler::TYPE_REMOTE_CLIENT, g_xDefaultCollBox, Asura_Physics_Object::COLLISION_PROXY_OBB, m_usFlagsToIgnore);
        m_pxDynamicObject = m_pxPhysicsObjectHandler->GetPhysicsObject();

        if (m_pxDynamicObject != NULL) {

            m_pxDynamicObject->SetGravityScale(2.0f);
            m_pxDynamicObject->SetActorsDontPushMe(true);
            m_pxDynamicObject->SetActorDontPushActors(true);

            m_pxDynamicObject->SetCollisionGroups(2);
            m_pxDynamicObject->SetCollisionGroupsToCollideWith(~8u);
            m_pxDynamicObject->SetInvMass(1.0f / 80.0f);
        }
    }

    for (unsigned int uItr = 0; uItr < NUM_AIMDIRREQ; ++uItr) {

        m_aeAimDirectionUsage[uItr] = AIM_DIRECTION_NOT_USED;
        m_axTargetAimDirection[uItr].Zero();
        for (unsigned int uItr2 = 0; uItr2 < NUM_AIM_LIMITS; ++uItr2) {

            m_afAimDirectionLimitAngle[uItr][uItr2] = Asura_Maths::Deg180;
        }
        m_afAimDirectionAngVel[uItr] = Asura_Maths::Deg360;
    }

    for (unsigned int uItr = 0; uItr < NUM_VOCAL_EVENTS; ++uItr) {

        m_auVocalSoundHashes[uItr] = 0;
    }

    m_fCollectPickupMessageTimeStamp = 0.0f;

    CreateDefaultAttachmentManager();

    m_fSpawnTimeStamp = Asura_Timers::GetServerAbsoluteTime();

    s_xList.AddToList(this, true);
    AddToUpdateableClientList(this);

    m_fAIVisionTimer_P1 = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
    m_fAIVisionTimer_P2 = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
    m_xAIVisionTimerInterp_P1.Reset(m_fAIVisionTimer_P1, -1.0f);
    m_xAIVisionTimerInterp_P2.Reset(m_fAIVisionTimer_P2, -1.0f);
}
// match: 0x01548720
Sniper2_ClientEntity_Actor::~Sniper2_ClientEntity_Actor()
{
    if (m_pxInventorySystem != NULL) {

        delete m_pxInventorySystem;
        m_pxInventorySystem = NULL;
    }

    if (m_pxAnimationHandler != NULL) {

        delete m_pxAnimationHandler;
        m_pxAnimationHandler = NULL;
    }

    if (m_pxActorCamera != NULL) {

        delete m_pxActorCamera;
        m_pxActorCamera = NULL;
    }

    if (m_pxHUDHandler != NULL) {

        delete m_pxHUDHandler;
        m_pxHUDHandler = NULL;
    }

    if (m_pxPhysicsObjectHandler != NULL) {

        delete m_pxPhysicsObjectHandler;
        m_pxPhysicsObjectHandler = NULL;
        m_pxDynamicObject = NULL;
    }

    if (m_pxMoveTestsHandler != NULL) {

        delete m_pxMoveTestsHandler;
        m_pxMoveTestsHandler = NULL;
    }

    if (m_pxHeartRateHandler != NULL) {

        delete m_pxHeartRateHandler;
        m_pxHeartRateHandler = NULL;
    }


    if (m_uCurrentVocalHandle != -1) {

        Asura_Sound_Event_System::Stop(m_uCurrentVocalHandle, -1.0f, true);
    }

    if (m_uLowHealthSoundHandle != -1) {

        Asura_Sound_Event_System::Stop(m_uLowHealthSoundHandle, -1.0f, true);
    }

    if (Sniper2_Game_Core::IsLocalPlayer(GetGuid())) {

        if (Asura_Sound_Mixer_System::IsPresetQueued(0x05B09274)) {

            Asura_Sound_Mixer_System::UnqueuePreset(0x05B09274, -1.0f);
        }
        if (Asura_Sound_Mixer_System::IsPresetQueued(0xFAF8B5A7)) {

            Asura_Sound_Mixer_System::UnqueuePreset(0xFAF8B5A7, -1.0f);
        }
    }

    DestroyMovementSystem();

    s_xList.RemoveFromList(this);
    s_xRagdolledList.RemoveFromListIfPresent(this);
    RemoveFromUpdateableClientList(this);
}
// match: 0x01548EE0
void Sniper2_ClientEntity_Actor::IntialiseFallTypesData()
{

    const unsigned int uNumFallBlueprints = Asura_Blueprint_System::GetNumChildBlueprints(0xC53E9AE1, 0x996C0DCC, true);
    ASURA_ASSERT(uNumFallBlueprints == SNIPER2_NUM_FALL_TYPES, "Number of fall type in blueprints different from number defined in code enum");


    const Asura_Blueprint *pxBlue = NULL;
    for (unsigned int u = 0; u < SNIPER2_NUM_FALL_TYPES; ++u) {

        pxBlue = Asura_Blueprint_System::GetChildBlueprint(0xC53E9AE1, 0x996C0DCC, true, u);
        if (pxBlue != NULL) {

            const int iType = pxBlue->GetParameterAsInt(0x7E73E57E, SNIPER2_NUM_FALL_TYPES);
            if (iType != SNIPER2_NUM_FALL_TYPES) {

                s_afFallThresholds[iType] = pxBlue->GetParameterAsFloat(0xB893D8A7, 0.0f);
                s_afFallDamages[iType] = pxBlue->GetParameterAsFloat(0x946F60B3, 0.0f);
                s_afImpactCamMinOffset[iType] = pxBlue->GetParameterAsFloat(0x9C0717B4, 0.0f);
                s_auFallShakes[iType] = pxBlue->GetParameterAsHash(0x4FF2C142, 0);

            } else {

                ASURA_ASSERTF(false, "Fall blueprint has %d = UNDEFINED as fall type", SNIPER2_NUM_FALL_TYPES);
            }
        }
    }

    pxBlue = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0x996C0DCC);
    if (pxBlue != NULL) {

        s_fADSDropFallingTimeThreshold = pxBlue->GetParameterAsFloat(0xEE5AC79E, 0.2f);
    }
}
// match: 0x01549170
Asura_Entity *Sniper2_ClientEntity_Actor::Create(const Asura_Message *pxMsg)
{
    Sniper2_ClientEntity_Actor *pxActor = new Sniper2_ClientEntity_Actor(SNIPER2_ENTITYCLASS_ACTOR);




















    pxActor->HandleMessage(pxMsg);


    if (pxActor->IsLocalPlayer()) {

        Sniper2_FrontEnd_Multiplayer::ReleaseRespawnMenu(false);
    }

    return pxActor;
}
// match: 0x015492D0
unsigned int Sniper2_ClientEntity_Actor::GetFlinchRegionFromBoneID(int iBoneID)
{
    switch (iBoneID) {

        case Sniper2_Animation_BodyRig::BONEID_BIP01:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_PELVIS:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_SPINE:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_SPINE1:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_SPINE2:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_CLAVICLE:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_CLAVICLE:
        case Sniper2_Animation_BodyRig::BONEID_BONE_MG_STOWED:
        case Sniper2_Animation_BodyRig::BONEID_BONE_RIFLE_STOWED:
        case Sniper2_Animation_BodyRig::BONEID_BONE_PISTOL_STOWED:
        case Sniper2_Animation_BodyRig::BONEID_BONE_GASMASK_CASE:
        case Sniper2_Animation_BodyRig::BONEID_BONE_POUCH_LEFT:
        case Sniper2_Animation_BodyRig::BONEID_BONE_POUCH_RIGHT:
        case Sniper2_Animation_BodyRig::BONEID_BONE_SATCHEL:
        case Sniper2_Animation_BodyRig::BONEID_BONE_SHOVEL:

            return Asura_GetHashID("Torso");

        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_UPPERARM:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FOREARM:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_HAND:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_UPPERARM:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FOREARM:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_HAND:
        case Sniper2_Animation_BodyRig::BONEID_BONE_WEAPON_L:
        case Sniper2_Animation_BodyRig::BONEID_BONE_WEAPON_R:
        case Sniper2_Animation_BodyRig::BONEID_BONE_WRIST_L:
        case Sniper2_Animation_BodyRig::BONEID_BONE_WRIST_L02:
        case Sniper2_Animation_BodyRig::BONEID_BONE_SHOULDER_L:
        case Sniper2_Animation_BodyRig::BONEID_BONE_WRIST_R:
        case Sniper2_Animation_BodyRig::BONEID_BONE_WRIST_R02:
        case Sniper2_Animation_BodyRig::BONEID_BONE_SHOULDER_R:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER0:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER01:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER1:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER11:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER2:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER21:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER3:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER31:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER4:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER41:
        case Sniper2_Animation_BodyRig::BONEID_BONE_WRIST_LTOP:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER0:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER01:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER1:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER11:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER2:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER21:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER3:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER31:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER4:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER41:
        case Sniper2_Animation_BodyRig::BONEID_BONE_WRIST_RTOP:


            return Asura_GetHashID("Arms");

        case Sniper2_Animation_BodyRig::BONEID_BIP01_NECK:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_HEAD:
        case Sniper2_Animation_BodyRig::BONEID_JAW:
        case Sniper2_Animation_BodyRig::BONEID_EYE_LEFT:
        case Sniper2_Animation_BodyRig::BONEID_EYE_RIGHT:
        case Sniper2_Animation_BodyRig::BONEID_UPPEREYELID_LEFT:
        case Sniper2_Animation_BodyRig::BONEID_UPPEREYELID_RIGHT:
        case Sniper2_Animation_BodyRig::BONEID_BROWIN_L:
        case Sniper2_Animation_BodyRig::BONEID_BROWIN_R:
        case Sniper2_Animation_BodyRig::BONEID_CHEEK_LEFT:
        case Sniper2_Animation_BodyRig::BONEID_CHEEK_RIGHT:
        case Sniper2_Animation_BodyRig::BONEID_MOUTH_B:
        case Sniper2_Animation_BodyRig::BONEID_MOUTH_L:
        case Sniper2_Animation_BodyRig::BONEID_MOUTH_R:
        case Sniper2_Animation_BodyRig::BONEID_MOUTH_T:
        case Sniper2_Animation_BodyRig::BONEID_NOSE_L:
        case Sniper2_Animation_BodyRig::BONEID_NOSE_R:


            return Asura_GetHashID("Head");

        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_THIGH:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_CALF:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FOOT:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_THIGH:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_CALF:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FOOT:
        case Sniper2_Animation_BodyRig::BONEID_BONE_LEG_L_DEFORMER:
        case Sniper2_Animation_BodyRig::BONEID_BONE_LEG_R_DEFORMER:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_TOE0:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_TOE0:


            return Asura_GetHashID("Legs");

        default:


            return 0;

    }
}
// match: 0x01549410
unsigned int Sniper2_ClientEntity_Actor::GetEntryWoundFromBoneID(int iBoneID) const
{
    unsigned int uSkin = 0;


    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xF6388455, 0xD163BBC0);
    if (pxBlueprint != NULL) {

        unsigned int uParam;
        switch (iBoneID) {

            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_HAND:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_HAND:
            case Sniper2_Animation_BodyRig::BONEID_BONE_MG_STOWED:
            case Sniper2_Animation_BodyRig::BONEID_BONE_RIFLE_STOWED:
            case Sniper2_Animation_BodyRig::BONEID_BONE_PISTOL_STOWED:
            case Sniper2_Animation_BodyRig::BONEID_BONE_GASMASK_CASE:
            case Sniper2_Animation_BodyRig::BONEID_BONE_POUCH_LEFT:
            case Sniper2_Animation_BodyRig::BONEID_BONE_POUCH_RIGHT:
            case Sniper2_Animation_BodyRig::BONEID_BONE_SATCHEL:
            case Sniper2_Animation_BodyRig::BONEID_BONE_SHOVEL:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER0:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER01:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER1:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER11:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER2:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER21:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER3:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER31:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER4:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER41:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER0:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER01:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER1:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER11:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER2:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER21:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER3:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER31:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER4:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER41:
                uParam = 0x53C86ABA;
                break;

            default:
                uParam = 0x5C760B34;
                break;
        }

        uSkin = pxBlueprint->GetParameterAsHash(uParam, 0);
    }

    return uSkin;
}
// match: 0x01549540
unsigned int Sniper2_ClientEntity_Actor::GetExitWoundFromBoneID(int iBoneID) const
{
    unsigned int uSkin = 0;


    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xF6388455, 0xD163BBC0);
    if (pxBlueprint != NULL) {

        unsigned int uParam;
        switch (iBoneID) {

            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_HAND:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_HAND:
            case Sniper2_Animation_BodyRig::BONEID_BONE_MG_STOWED:
            case Sniper2_Animation_BodyRig::BONEID_BONE_RIFLE_STOWED:
            case Sniper2_Animation_BodyRig::BONEID_BONE_PISTOL_STOWED:
            case Sniper2_Animation_BodyRig::BONEID_BONE_GASMASK_CASE:
            case Sniper2_Animation_BodyRig::BONEID_BONE_POUCH_LEFT:
            case Sniper2_Animation_BodyRig::BONEID_BONE_POUCH_RIGHT:
            case Sniper2_Animation_BodyRig::BONEID_BONE_SATCHEL:
            case Sniper2_Animation_BodyRig::BONEID_BONE_SHOVEL:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER0:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER01:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER1:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER11:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER2:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER21:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER3:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER31:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER4:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER41:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER0:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER01:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER1:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER11:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER2:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER21:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER3:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER31:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER4:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER41:
                uParam = 0x2AE8D68E;
                break;

            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_UPPERARM:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FOREARM:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_UPPERARM:
            case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FOREARM:
            case Sniper2_Animation_BodyRig::BONEID_BONE_WRIST_L:
            case Sniper2_Animation_BodyRig::BONEID_BONE_WRIST_L02:
            case Sniper2_Animation_BodyRig::BONEID_BONE_WRIST_R:
            case Sniper2_Animation_BodyRig::BONEID_BONE_WRIST_R02:
                uParam = 0x27857ECE;
                break;

            default:
                uParam = 0x2A80FCC2;
                break;
        }

        uSkin = pxBlueprint->GetParameterAsHash(uParam, 0);
    }

    return uSkin;
}
// match: 0x01549690
SNIPER2_BODY_PART Sniper2_ClientEntity_Actor::GetBodyPartFromBoneID(int iBoneID)
{
    switch (iBoneID) {

        case Sniper2_Animation_BodyRig::BONEID_BIP01_PELVIS:
        case Sniper2_Animation_BodyRig::BONEID_BONE_PISTOL_STOWED:

            return SNIPER2_BODY_PART_BUTT;

        case Sniper2_Animation_BodyRig::BONEID_BIP01_SPINE1:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_SPINE2:
        case Sniper2_Animation_BodyRig::BONEID_BONE_MG_STOWED:
        case Sniper2_Animation_BodyRig::BONEID_BONE_RIFLE_STOWED:


            return SNIPER2_BODY_PART_CHEST;

        case Sniper2_Animation_BodyRig::BONEID_BIP01_NECK:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_HEAD:
        case Sniper2_Animation_BodyRig::BONEID_JAW:
        case Sniper2_Animation_BodyRig::BONEID_EYE_LEFT:
        case Sniper2_Animation_BodyRig::BONEID_EYE_RIGHT:
        case Sniper2_Animation_BodyRig::BONEID_UPPEREYELID_LEFT:
        case Sniper2_Animation_BodyRig::BONEID_UPPEREYELID_RIGHT:
        case Sniper2_Animation_BodyRig::BONEID_BROWIN_L:
        case Sniper2_Animation_BodyRig::BONEID_BROWIN_R:
        case Sniper2_Animation_BodyRig::BONEID_CHEEK_LEFT:
        case Sniper2_Animation_BodyRig::BONEID_CHEEK_RIGHT:
        case Sniper2_Animation_BodyRig::BONEID_MOUTH_B:
        case Sniper2_Animation_BodyRig::BONEID_MOUTH_L:
        case Sniper2_Animation_BodyRig::BONEID_MOUTH_R:
        case Sniper2_Animation_BodyRig::BONEID_MOUTH_T:
        case Sniper2_Animation_BodyRig::BONEID_NOSE_L:
        case Sniper2_Animation_BodyRig::BONEID_NOSE_R:


            return SNIPER2_BODY_PART_HEAD;

        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_CLAVICLE:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_UPPERARM:
        case Sniper2_Animation_BodyRig::BONEID_BONE_SHOULDER_L:


            return SNIPER2_BODY_PART_LEFT_ARM;

        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FOREARM:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_HAND:
        case Sniper2_Animation_BodyRig::BONEID_BONE_WEAPON_L:
        case Sniper2_Animation_BodyRig::BONEID_BONE_WRIST_L:
        case Sniper2_Animation_BodyRig::BONEID_BONE_WRIST_L02:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER0:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER01:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER1:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER11:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER2:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER21:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER3:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER31:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER4:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FINGER41:
        case Sniper2_Animation_BodyRig::BONEID_BONE_WRIST_LTOP:
        case Sniper2_Animation_BodyRig::BONEID_BONE_WRIST_RTOP:


            return SNIPER2_BODY_PART_LEFT_LOWERARM;

        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_CLAVICLE:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_UPPERARM:
        case Sniper2_Animation_BodyRig::BONEID_BONE_SHOULDER_R:


            return SNIPER2_BODY_PART_RIGHT_ARM;

        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FOREARM:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_HAND:
        case Sniper2_Animation_BodyRig::BONEID_BONE_WEAPON_R:
        case Sniper2_Animation_BodyRig::BONEID_BONE_WRIST_R:
        case Sniper2_Animation_BodyRig::BONEID_BONE_WRIST_R02:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER0:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER01:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER1:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER11:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER2:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER21:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER3:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER31:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER4:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FINGER41:


            return SNIPER2_BODY_PART_RIGHT_LOWERARM;

        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_THIGH:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_CALF:


            return SNIPER2_BODY_PART_LEFT_LEG;

        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_FOOT:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_L_TOE0:


            return SNIPER2_BODY_PART_LEFT_LOWERLEG;

        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_THIGH:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_CALF:


            return SNIPER2_BODY_PART_RIGHT_LEG;

        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_FOOT:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_R_TOE0:


            return SNIPER2_BODY_PART_RIGHT_LOWERLEG;

        case Sniper2_Animation_BodyRig::BONEID_BIP01:
        case Sniper2_Animation_BodyRig::BONEID_BIP01_SPINE:
        case Sniper2_Animation_BodyRig::BONEID_BONE_LEG_L_DEFORMER:
        case Sniper2_Animation_BodyRig::BONEID_BONE_LEG_R_DEFORMER:
        case Sniper2_Animation_BodyRig::BONEID_BONE_GASMASK_CASE:
        case Sniper2_Animation_BodyRig::BONEID_BONE_POUCH_LEFT:
        case Sniper2_Animation_BodyRig::BONEID_BONE_POUCH_RIGHT:
        case Sniper2_Animation_BodyRig::BONEID_BONE_SATCHEL:
        case Sniper2_Animation_BodyRig::BONEID_BONE_SHOVEL:


            return SNIPER2_BODY_PART_ABDOMEN;

        default:


            return SNIPER2_NUM_BODY_PARTS;

    }
}
// match: 0x01549800
// Sniper2_ClientEntity_Actor::GetAnyBoneIDFromBodyPart
int Sniper2_ClientEntity_Actor::GetAnyBoneIDFromBodyPart(SNIPER2_BODY_PART eBodyPart)
{
    switch (eBodyPart) {

        case SNIPER2_BODY_PART_CHEST:
            return Sniper2_Animation_BodyRig::BONEID_BIP01_SPINE2;

        case SNIPER2_BODY_PART_ABDOMEN:
            return Sniper2_Animation_BodyRig::BONEID_BIP01_SPINE;

        case SNIPER2_BODY_PART_HEAD:
            return Sniper2_Animation_BodyRig::BONEID_BIP01_HEAD;

        case SNIPER2_BODY_PART_LEFT_ARM:
            return Sniper2_Animation_BodyRig::BONEID_BIP01_L_UPPERARM;

        case SNIPER2_BODY_PART_LEFT_LOWERARM:
            return Sniper2_Animation_BodyRig::BONEID_BIP01_L_FOREARM;

        case SNIPER2_BODY_PART_RIGHT_ARM:
            return Sniper2_Animation_BodyRig::BONEID_BIP01_R_UPPERARM;

        case SNIPER2_BODY_PART_RIGHT_LOWERARM:
            return Sniper2_Animation_BodyRig::BONEID_BIP01_R_FOREARM;

        case SNIPER2_BODY_PART_LEFT_LEG:
            return Sniper2_Animation_BodyRig::BONEID_BIP01_L_THIGH;

        case SNIPER2_BODY_PART_LEFT_LOWERLEG:
            return Sniper2_Animation_BodyRig::BONEID_BIP01_L_FOOT;

        case SNIPER2_BODY_PART_RIGHT_LEG:
            return Sniper2_Animation_BodyRig::BONEID_BIP01_R_THIGH;

        case SNIPER2_BODY_PART_RIGHT_LOWERLEG:
            return Sniper2_Animation_BodyRig::BONEID_BIP01_R_FOOT;

        default:
            return -1;
    }
}

// match: 0x01549900
// Sniper2_ClientEntity_Actor::CreateConsoleVars
void Sniper2_ClientEntity_Actor::CreateConsoleVars()
{

    Asura_CommandConsole::AddVar(L"Sniper2.Actor.RenderClientPosAndOri", &g_bRenderPosAndOri);




    Asura_CommandConsole::AddVar(L"Sniper2.Actor.RagdollWhenCarried", &dvs_bRagdollWhenCarried);

    Asura_CommandConsole::AddVar(L"Sniper2.Actor.Pickup.RenderPickupBBs", &dvs_bSniper2_RenderPickupBBs);
    Asura_CommandConsole::AddVar(L"Sniper2.Actor.Pickup.PickupSearchBoxWidth", &dvs_fSniper2_PickupSearchBoxWidth, 0.0f, 5.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Actor.Pickup.PickupSearchBoxHeight", &dvs_fSniper2_PickupSearchBoxHeight, 0.0f, 5.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Actor.Pickup.PickupSearchBoxDepth", &dvs_fSniper2_PickupSearchBoxDepth, 0.0f, 5.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Actor.Pickup.PickupSearchBoxOffsetX", &dvs_fSniper2_PickupSearchBoxOffsetX, -5.0f, 5.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Actor.Pickup.PickupSearchBoxOffsetY", &dvs_fSniper2_PickupSearchBoxOffsetY, -5.0f, 5.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Actor.Pickup.PickupSearchCorpseWidth", &dvs_fSniper2_PickupSearchCorpseWidth, 0.0f, 5.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Actor.Pickup.PickupSearchCorpseHeight", &dvs_fSniper2_PickupSearchCorpseHeight, 0.0f, 5.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Actor.Pickup.PickupSearchCorpseDepth", &dvs_fSniper2_PickupSearchCorpseDepth, 0.0f, 5.0f);

    Asura_CommandConsole::AddVar(L"Sniper2.Actor.AdjustWeaponAim", &dvs_bSniper2_AdjustWeaponAim);
    Asura_CommandConsole::AddVar(L"Sniper2.Actor.AdjustWeaponAimLimit", &dvs_fSniper2_AdjustWeaponAimLimit, 1.0f, 180.0f);

    Asura_CommandConsole::AddVar(L"Sniper2.Actor.WeaponDropDelay", &dvs_fSniper2_WeaponDropDelay, 0.0f, 10.0f);

    Asura_CommandConsole::AddVar(L"Sniper2.Actor.DebugPlayerInventory", &dvs_bSniper2_DebugPlayerInventory);

}

class PickupSearchFunctor {
public:
    // match: 0x01577150
    // PickupSearchFunctor::ShouldStop
    bool ShouldStop() const { return false; }

    /* 0x0000 */ float m_fNearestPickupDistance;
    /* 0x0004 */ Sniper2_ClientEntity_Pickup *m_pxNearestPickup;
    /* 0x0010 */ Asura_OBB m_xTestBB;
    /* 0x0060 */ Sniper2_ClientEntity_Actor *m_pxOwner;


    // match: 0x01549B70
    // PickupSearchFunctor::operator()
    void operator()(Asura_ClientEntity_PickupObject &xEnginePickup)
    {
        Sniper2_ClientEntity_Pickup &xPickup = *static_cast<Sniper2_ClientEntity_Pickup *>(&xEnginePickup);




        if (xPickup.GetAnimation() == NULL || xPickup.IsHidden() || xPickup.GetCollected() || xPickup.IsCosmetic()) {

            return;
        }

        const Asura_Bounding_Box &xBB = xPickup.GetAnimation()->GetObjectSpaceAABB();
        Asura_OBB xPickupBB(xBB, Asura_AVector3(xPickup.GetCurrentPosition()), Asura_AMatrix3x3(xPickup.GetCurrentOrientation()));

        if (dvs_bSniper2_RenderPickupBBs) {

            Asura_DebugLineRender::AddOBB(xPickupBB, 0xFFFFFFFF);
        }


        if (!xPickupBB.Intersects(m_xTestBB)) {

            return;
        }

        if (m_pxOwner->Pickup(&xPickup, true)) {

            return;
        }

        const float fDist = (Asura_Vector_3(m_xTestBB.GetCentre()) - xPickup.GetCurrentPosition()).Magnitude();
        if (fDist >= m_fNearestPickupDistance) {

            return;
        }


        if (!xPickup.IsCrate() && m_pxNearestPickup != NULL && m_pxNearestPickup->IsCrate()) {


            return;
        }

        if (xPickup.IsCrate()) {


            Sniper2_InventoryGroup_Weapons *pxWeaponGroup = static_cast<Sniper2_InventoryGroup_Weapons *>(m_pxOwner->GetInventorySystem()->GetGroup(0xD0CDC21C));
            if (pxWeaponGroup == NULL) {

                return;
            }
            Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = pxWeaponGroup->GetWeaponByWeaponType(xPickup.GetWeaponType());
            if (pxWeapon == NULL) {

                return;
            }
            if (!pxWeaponGroup->CanCollectItem(pxWeapon->GetItemBlueprintHash(), true)) {


                Sniper2_Actor_HUDPromptHandler::AddInfoPromptForAmmo(0, pxWeapon->GetItemBlueprintHash(), HP_ID_PICKUP_AMMO_FULL, NULL);

                return;
            }
        }

        m_fNearestPickupDistance = fDist;
        m_pxNearestPickup = &xPickup;
    }
};
// match: 0x0154A4F0
void Sniper2_ClientEntity_Actor::UpdatePickups() {
    if (!IsLocalPlayer() || m_uOccupiedTurretGuid != ASURA_GUID_UNREGISTERED) {

        return;

    } else if (IsLocalPlayer() && IsProneToTriggerTransitionPending() && (IsUsingCrate() || IsSearchingCorpse())) {


        return;
    }

    m_fPickupDelayTimer -= Asura_Timers::GetGameTimeSlice();

    const Sniper2_Actor_InputHandler *pxInputHandler = GetInputHandler();

    if (!IsInCover(false)
        && !IsReloading()
        && !IsCarryingBody()
        && !IsUsingItem(false, SNIPER2_WT_GRENADE)
        && !IsUsingItem(false, SNIPER2_WT_MINE)
        && !IsUsingItem(false, SNIPER2_WT_TRIPMINE)
        && !IsUsingItem(false, SNIPER2_WT_TNT)
        && !IsUsingItem(false, SNIPER2_WT_ROCK)
        && !IsMounted() && !IsMounting() && !IsDismounting()
        && !IsDead()
        && !IsIncapacitated()

        && pxInputHandler != NULL) {

        PickupSearchFunctor xFunctor;
        xFunctor.m_fNearestPickupDistance = LargeFloat;
        xFunctor.m_pxNearestPickup = NULL;
        xFunctor.m_pxOwner = this;



        Asura_Vector_3 xTestPos(dvs_fSniper2_PickupSearchBoxOffsetX, dvs_fSniper2_PickupSearchBoxOffsetY - dvs_fSniper2_PickupSearchBoxHeight / 2.0f, dvs_fSniper2_PickupSearchBoxDepth / 2.0f);
        Asura_Matrix_3x3 xFaceOri;
        if (m_pxActorCamera != NULL) {

            Asura_Euler_3 xFaceEuler;
            xFaceEuler.Zero();
            xFaceEuler.y = m_pxActorCamera->GetCameraEuler().y;
            xFaceEuler.ToMatrix(xFaceOri);

        } else {

            xFaceOri.Identity();
        }
        xTestPos = xTestPos * xFaceOri;
        xFunctor.m_xTestBB.SetCentre(Asura_AVector3(xTestPos + GetCurrentPosition()));
        xFunctor.m_xTestBB.SetOrientation(Asura_AMatrix3x3(xFaceOri));
        xFunctor.m_xTestBB.SetHalfExtents(Asura_AVector3(dvs_fSniper2_PickupSearchBoxWidth / 2.0f, dvs_fSniper2_PickupSearchBoxHeight / 2.0f, dvs_fSniper2_PickupSearchBoxDepth / 2.0f));

        if (dvs_bSniper2_RenderPickupBBs) {

            Asura_DebugLineRender::AddOBB(xFunctor.m_xTestBB, 0xFFFFFFFF);
        }



        Asura_ClientEntity_PickupObject::GetPickupObjectBVH().TestOBB(xFunctor.m_xTestBB, xFunctor);




        if (pxInputHandler->IsScoped() || pxInputHandler->IsAimingDownSights() || pxInputHandler->LookingThroughBins() || pxInputHandler->GetInteractControlConsumed()) {

            return;
        }

        if (!DoesMoveAllowContextMoves()) {

            return;
        }


        Sniper2_ClientEntity_Actor *pxCorpseToSearch = NULL;
        if (!IsSearchingCorpse()) {

            Asura_Hashed_List_It<Sniper2_ClientEntity_Actor> xActorIt(GetRagdolledList(), true);
            while (!xActorIt.Done()) {

                Sniper2_ClientEntity_Actor *pxCurrent = xActorIt.GetCurrent();




                if (pxCurrent != NULL && pxCurrent->IsAIActor() && pxCurrent->GetGuid() != GetGuid() && !pxCurrent->GetCorpseSearched() && pxCurrent->GetCorpseSearcher() == ASURA_GUID_UNREGISTERED) {

                    if (pxCurrent->GetGuid() == GetCarryingBodyGuid()) {


                        pxCorpseToSearch = pxCurrent;

                    } else {

                        Asura_Bounding_Box xBB;
                        xBB.MinX = -dvs_fSniper2_PickupSearchCorpseWidth / 2.0f;
                        xBB.MaxX = dvs_fSniper2_PickupSearchCorpseWidth / 2.0f;
                        xBB.MinY = -dvs_fSniper2_PickupSearchCorpseHeight;
                        xBB.MaxY = 0.0f;
                        xBB.MinZ = -dvs_fSniper2_PickupSearchCorpseDepth / 2.0f;
                        xBB.MaxZ = dvs_fSniper2_PickupSearchCorpseDepth / 2.0f;
                        Asura_OBB xCorpseBB(xBB, Asura_AVector3(pxCurrent->GetCurrentPosition()), Asura_AMatrix3x3(pxCurrent->GetCurrentOrientation()));

                        if (dvs_bSniper2_RenderPickupBBs) {

                            Asura_DebugLineRender::AddOBB(xCorpseBB, 0xFFFFFFFF);
                        }

                        if (xFunctor.m_xTestBB.Intersects(xCorpseBB)) {

                            pxCorpseToSearch = pxCurrent;
                        }
                    }
                }
                xActorIt.Next();
            }
        }
        else {

            const Sniper2_ClientEntity_Actor *pxCorpse = FindEntity(m_uCorpseSearchGuid);
            if (pxCorpse != NULL) {

                if (pxCorpse->GetCorpseSearcher() == ASURA_GUID_UNREGISTERED && !pxCorpse->GetCorpseSearched() && !IsMoveInProgress()) {



                    if (m_pxMoveTestsHandler->CheckSearchCorpse(GetCurrentOrientation().GetColumn2())) {

                        m_pxMoveTestsHandler->RequestMoveStart(false);
                        Asura_Message *pxMsg = Asura_Network::CreateMessage(SNIPER2_MSGID_SEARCHING_CORPSE, 4, 0, NULL);
                        if (pxMsg != NULL) {

                            pxMsg->UseGuaranteedDelivery();

                            Sniper2_Message_SearchingCorpse *pxData = static_cast<Sniper2_Message_SearchingCorpse *>(pxMsg->GetData());
                            pxData->m_uGuid = GetGuid();
                            Send(pxMsg, pxCorpse->GetGuid());
                        }

                    } else {


                        SetIsSearchingCorpse(false);
                        SetSearchingCorpseGuid(ASURA_GUID_UNREGISTERED);
                    }

                } else if (pxCorpse->GetCorpseSearcher() != GetGuid() || pxCorpse->GetCorpseSearched()) {


                    if (m_pxMovementSystem != NULL) {

                        m_pxMovementSystem->AbortCurrentMove(true, false);
                    }
                    SetIsSearchingCorpse(false);
                }
            }
        }

        if (pxCorpseToSearch != NULL) {

            if (GetInputHandler()->GetControlMapValue(Sniper2_Actor_InputHandler::PICKUP) != 0.0f) {

                Asura_Vector_3 xMoveDir(pxCorpseToSearch->GetCurrentPosition());
                xMoveDir -= GetCurrentPosition();
                xMoveDir.Normalise();
                if (m_pxMoveTestsHandler->CheckSearchCorpse(xMoveDir)) {

                    if (!IsProned()) {

                        m_pxMoveTestsHandler->RequestMoveStart(false);
                        Asura_Message *pxMsg = Asura_Network::CreateMessage(SNIPER2_MSGID_SEARCHING_CORPSE, 4, 0, NULL);
                        if (pxMsg != NULL) {

                            pxMsg->UseGuaranteedDelivery();

                            Sniper2_Message_SearchingCorpse *pxData = static_cast<Sniper2_Message_SearchingCorpse *>(pxMsg->GetData());
                            pxData->m_uGuid = GetGuid();
                            Send(pxMsg, pxCorpseToSearch->GetGuid());
                        }

                    } else {

                        SetStance(SNIPER2_CROUCH, false);
                        SetProneToTriggerTransitionPending(true);
                    }
                    SetIsSearchingCorpse(true);
                    SetSearchingCorpseGuid(pxCorpseToSearch->GetGuid());
                }
            }
            else if (Sniper2_Actor_HUDPromptHandler::CanRenderPromptForButtonPress(Sniper2_Actor_InputHandler::PICKUP)) {


                if (Sniper2_Actor_HUDPromptHandler::CanAddCodeControlledTutorialPrompt(HP_ID_SEARCH_BODY)) {

                    Sniper2_Actor_HUDPromptHandler::AddCodeControlledTutorialPrompt(HP_ID_SEARCH_BODY, ASURA_GUID_UNREGISTERED);


                } else {

                    Sniper2_Actor_HUDPromptHandler::AddPrompt(HP_TYPE_ACTION, HP_ID_SEARCH_BODY, NULL, ASURA_GUID_UNREGISTERED);
                }
            }

        }
        else if (xFunctor.m_pxNearestPickup != NULL && xFunctor.m_pxNearestPickup->IsCrate()) {


            Sniper2_InventoryGroup_Weapons *pxWeaponGroup = static_cast<Sniper2_InventoryGroup_Weapons *>(m_pxInventorySystem->GetGroup(0xD0CDC21C));
            if (pxWeaponGroup != NULL) {

                Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = pxWeaponGroup->GetWeaponByWeaponType(xFunctor.m_pxNearestPickup->GetWeaponType());
                if (pxWeapon != NULL) {

                    if (pxWeaponGroup->CanCollectItem(pxWeapon->GetItemBlueprintHash(), true)) {

                        if (GetInputHandler()->GetControlMapValue(Sniper2_Actor_InputHandler::PICKUP) != 0.0f) {

                            Asura_Vector_3 xMoveDir(xFunctor.m_pxNearestPickup->GetCurrentPosition());
                            xMoveDir -= GetCurrentPosition();
                            xMoveDir.Normalise();
                            if (m_pxMoveTestsHandler->CheckUseCrate(xMoveDir)) {

                                if (!IsProned()) {

                                    m_pxMoveTestsHandler->RequestMoveStart(false);

                                } else {

                                    SetStance(SNIPER2_CROUCH, false);
                                    SetProneToTriggerTransitionPending(true);
                                }
                                SetIsUsingCrate(true);
                                SetUsingCrateGuid(xFunctor.m_pxNearestPickup->GetGuid());
                            }

                        } else {

                            Sniper2_Actor_HUDPromptHandler::AddActionPromptForAmmoCrate(pxWeapon->GetItemBlueprintHash(), NULL);
                        }
                    }
                    SetSearchingCorpseGuid(m_uCarryingBodyGuid);
                }
            }

        }
        else if (xFunctor.m_pxNearestPickup != NULL && !xFunctor.m_pxNearestPickup->IsCrate()) {


            Pickup(xFunctor.m_pxNearestPickup, false);
        }
    }
}
// match: 0x0154BBB0
bool Sniper2_ClientEntity_Actor::Pickup(Sniper2_ClientEntity_Pickup *pxPickup, bool bAutoOnly)
{
    bool bHandled = false;
    if (pxPickup != NULL) {

        bool bPickedup = false;
        switch (pxPickup->GetPickupType()) {

            case PICKUP_TYPE_AMMO:
            {
                bHandled = true;
                Sniper2_InventoryGroup_Weapons *pxWeaponGroup = static_cast<Sniper2_InventoryGroup_Weapons *>(m_pxInventorySystem->GetGroup(0xD0CDC21C));
                if (pxWeaponGroup != NULL) {

                    Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = pxWeaponGroup->GetItemByAmmoType(pxPickup->GetAmmoBPHash());
                    if (pxWeapon != NULL) {

                        Sniper2_Actor_HUDHandler::DisplayWeaponsAndAmmo();
                        if (pxWeaponGroup->CanCollectItem(pxWeapon->GetItemBlueprintHash(), false)) {

                            bPickedup = true;

                        } else {

                            Sniper2_Actor_HUDPromptHandler::AddInfoPromptForAmmo(0, pxWeapon->GetItemBlueprintHash(), HP_ID_PICKUP_AMMO_FULL, NULL);
                        }

                    } else {

                        Sniper2_Actor_HUDPromptHandler::AddInfoPromptForIncompatibleAmmo(pxPickup, NULL);
                    }
                }

                break;
            }
            case PICKUP_TYPE_ITEM:
            {
                bHandled = true;
                Sniper2_Inventory_Group *pxItemGroup = m_pxInventorySystem->GetGroup(0x00317B13);
                if (pxItemGroup != NULL) {

                    if (pxItemGroup->CanCollectItem(pxPickup->GetItemBPHash(), false)) {

                        bPickedup = true;
                    }
                }
                break;
            }
            case PICKUP_TYPE_WEAPON:
            {


                Sniper2_InventoryGroup_Weapons *pxWeaponGroup = static_cast<Sniper2_InventoryGroup_Weapons *>(m_pxInventorySystem->GetGroup(0xD0CDC21C));
                if (pxWeaponGroup != NULL) {

                    if (pxWeaponGroup->GetItem(pxPickup->GetWeaponBPHash()) != NULL) {

                        bHandled = true;
                        if (pxWeaponGroup->CanCollectItem(pxPickup->GetWeaponBPHash(), false)) {

                            bPickedup = true;
                        }
                    }
                    else if (bAutoOnly) {

                        Sniper2_ClientEntity_PlayerInfo *pxPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(GetPlayerInfoGuid());

                        if (pxPlayerInfo != NULL && pxPlayerInfo->GetPlayerSlot() == 1) {


                            const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, pxPickup->GetWeaponBPHash());
                            if (pxBlueprint != NULL) {

                                const SNIPER2_WEAPON_TYPE eWeaponType = static_cast<SNIPER2_WEAPON_TYPE>(pxBlueprint->GetParameterAsInt(0x51DDE356, 0));
                                if (eWeaponType == SNIPER2_WT_RIFLE) {


                                    bHandled = true;
                                }
                            }
                        }
                    }
                    else if (!GetInputHandler()->GetInteractControlConsumed()) {



                        if (GetInputHandler()->GetControlMapValue(Sniper2_Actor_InputHandler::PICKUP) != 0.0f && m_fPickupDelayTimer <= 0.0f && DoesMoveAllowContextMoves()) {

                            bPickedup = true;

                        } else {

                            Sniper2_Actor_HUDPromptHandler::AddActionPromptForWeaponPickup(pxPickup->GetWeaponBPHash(), ASURA_GUID_UNREGISTERED);
                        }
                    }
                }
                break;
            }
            case PICKUP_TYPE_CRATE:
            {

                break;
            }
            case PICKUP_TYPE_GOLD:
            {
                bPickedup = true;
                break;
            }
            default:

                ASURA_ASSERT(false, "Pick up type unhandled");

        }
        if (bPickedup) {

            bHandled = true;
            pxPickup->SetCollected(true);

            SendPickupMessage(pxPickup->GetGuid());
            m_fPickupDelayTimer = dbg_fPickupDelayTime;
            return true;
        }
    }
    return bHandled;
}
// match: 0x0154C150
void Sniper2_ClientEntity_Actor::SendPickupMessage(unsigned int uPickup)
{
    Asura_Message *pxMsg = Asura_Network::CreateMessage(SNIPER2_MSGID_PICKUP_ACQUIRED, 4, 0, NULL);

    if (pxMsg != NULL) {

        pxMsg->UseGuaranteedDelivery();

        Sniper2_Message_Actor_PickUpAcquired *pxData = static_cast<Sniper2_Message_Actor_PickUpAcquired *>(pxMsg->GetData());
        pxData->m_uGuid = uPickup;

        Send(pxMsg, GetGuid());
    }
}
// match: 0x0154C220
void Sniper2_ClientEntity_Actor::OnCorpseSearched()
{
    Sniper2_ClientEntity_Actor *pxCorpse = FindEntity(m_uCorpseSearchGuid);
    if (pxCorpse != NULL) {

        pxCorpse->SetCorpseSearched(true);

        SetIsSearchingCorpse(false);

        Asura_Message *pxMsg = Asura_Network::CreateMessage(SNIPER2_MSGID_CORPSE_SEARCHED, 0, 0, NULL);

        if (pxMsg != NULL) {

            pxMsg->UseGuaranteedDelivery();

            Send(pxMsg, m_uCorpseSearchGuid);
        }

        bool bPickedUp = false;

        const unsigned int uLoadoutBPHash = pxCorpse->GetLoadoutBP();
        const Asura_Blueprint *pxLoadout = Asura_Blueprint_System::GetBlueprintByHashID(0x1410F8A8, uLoadoutBPHash);
        Sniper2_Inventory_Group *pxItemGroup = m_pxInventorySystem->GetGroup(0x00317B13);
        Sniper2_InventoryGroup_Weapons *pxWeaponGroup = static_cast<Sniper2_InventoryGroup_Weapons *>(m_pxInventorySystem->GetGroup(0xD0CDC21C));


        if (pxLoadout != NULL && pxItemGroup != NULL && pxWeaponGroup != NULL) {

            Sniper2_InventoryWeapon_RangedWeapon *pxPrimaryWeapon = pxWeaponGroup->GetWeaponPtrBySlot(SNIPER2_WEAPON_SLOT_SNIPERRIFLE);
            if (pxPrimaryWeapon == NULL) {

                pxPrimaryWeapon = pxWeaponGroup->GetWeaponPtrBySlot(SNIPER2_WEAPON_SLOT_OTHER);
            }
            Asura_Collection_Vector<unsigned int> xItemHashes;
            const unsigned int uItems = pxLoadout->EnumerateParamsIntoCollection<unsigned int>(0xD5ABFEBA, 2, xItemHashes) + 1;

            float fTotalWeight = 0.0f;
            float *afWeights = new float[uItems];
            char szExtensionBuffer[4];

            for (unsigned int u = 0; u < uItems; ++u) {

                afWeights[u] = 0.0f;
                Asura_PrintfToBfr(szExtensionBuffer, "%02d", 4, true, u + 1);
                unsigned int uParameterHash = 0;
                if (u + 1 < uItems) {

                    const Asura_Blueprint *pxItemBP = Asura_Blueprint_System::GetBlueprintByHashID(0x2D6282F8, xItemHashes[u]);
                    const SNIPER2_WEAPON_TYPE eWeaponType = static_cast<SNIPER2_WEAPON_TYPE>(Sniper2_Blueprint_Helpers::GetParameterAsInt(pxItemBP, 0x51DDE356, 0));
                    if (eWeaponType != SNIPER2_WT_UNSET) {

                        Sniper2_Inventory_Item *pxItem = pxItemGroup->GetItem(xItemHashes[u]);
                        if (pxItem != NULL) {

                            if (pxItem->GetCurrentQuantity() >= pxItem->GetMaxQuantity()) {

                                continue;
                            }
                        }

                    } else {

                        Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = pxWeaponGroup->GetItemByAmmoType(xItemHashes[u]);

                        if (pxWeapon == NULL || !pxWeaponGroup->CanCollectItem(pxWeapon->GetItemBlueprintHash(), true)) {

                            continue;
                        }
                    }
                    uParameterHash = Asura_ConcatenateHashID(0x5294F150, szExtensionBuffer);

                } else {


                    if (pxPrimaryWeapon == NULL || !pxWeaponGroup->CanCollectItem(pxPrimaryWeapon->GetItemBlueprintHash(), true)) {

                        continue;
                    }
                    uParameterHash = 0x6DD64832;
                }

                afWeights[u] = pxLoadout->GetParameterAsFloat(uParameterHash, 1.0f);
                fTotalWeight += afWeights[u];
            }
            if (fTotalWeight != 0.0f) {

                float fRandom = Asura_Random::GetFloat(0.0f, fTotalWeight - 0.0001f);
                for (unsigned int u = 0; u < uItems; ++u) {


                    if (afWeights[u] != 0.0f && afWeights[u] >= fRandom) {

                        Asura_PrintfToBfr(szExtensionBuffer, "%02d", 4, true, u + 1);
                        unsigned int uMinParameterHash = 0;
                        unsigned int uMaxParameterHash = 0;
                        if (u + 1 < uItems) {

                            uMinParameterHash = Asura_ConcatenateHashID(0xDFD8C084, szExtensionBuffer);
                            uMaxParameterHash = Asura_ConcatenateHashID(0xDFD8A3B2, szExtensionBuffer);

                        } else {

                            uMinParameterHash = 0x7BC1A366;
                            uMaxParameterHash = 0x5F7A7894;
                        }
                        const unsigned int uMin = pxLoadout->GetParameterAsUInt(uMinParameterHash, 1);
                        const unsigned int uMax = pxLoadout->GetParameterAsUInt(uMaxParameterHash, 1);
                        unsigned int uCount = Asura_Random::GetIntU(uMin, uMax);

                        if (u + 1 < uItems) {

                            const Asura_Blueprint *pxItemBP = Asura_Blueprint_System::GetBlueprintByHashID(0x2D6282F8, xItemHashes[u]);
                            const SNIPER2_WEAPON_TYPE eWeaponType = static_cast<SNIPER2_WEAPON_TYPE>(Sniper2_Blueprint_Helpers::GetParameterAsInt(pxItemBP, 0x51DDE356, 0));
                            if (eWeaponType != SNIPER2_WT_UNSET) {

                                pxItemGroup->CollectItem(xItemHashes[u], uCount, true, false);
                                if (uCount > 0) {

                                    Sniper2_Actor_HUDHandler::DisplayWeaponsAndAmmo();
                                    Sniper2_Actor_HUDPromptHandler::AddInfoPromptForItem(uCount, HP_ID_PICKUP_ITEM_1, xItemHashes[u], NULL);

                                    bPickedUp = true;
                                }

                            } else {

                                Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = pxWeaponGroup->GetItemByAmmoType(xItemHashes[u]);
                                pxWeaponGroup->CollectItem(pxWeapon->GetItemBlueprintHash(), uCount, true, true);
                                if (uCount > 0) {

                                    Sniper2_Actor_HUDHandler::DisplayWeaponsAndAmmo();
                                    Sniper2_Actor_HUDPromptHandler::AddInfoPromptForAmmo(uCount, pxWeapon->GetItemBlueprintHash(), HP_ID_PICKUP_AMMO, NULL);

                                    bPickedUp = true;
                                }
                            }

                        } else {

                            pxWeaponGroup->CollectItem(pxPrimaryWeapon->GetItemBlueprintHash(), uCount, true, true);
                            if (uCount > 0) {

                                Sniper2_Actor_HUDHandler::DisplayWeaponsAndAmmo();
                                Sniper2_Actor_HUDPromptHandler::AddInfoPromptForAmmo(uCount, pxPrimaryWeapon->GetItemBlueprintHash(), HP_ID_PICKUP_AMMO, NULL);

                                bPickedUp = true;
                            }
                        }
                        break;

                    } else {

                        fRandom -= afWeights[u];
                    }
                }
            }
            delete[] afWeights;

            if (bPickedUp) {

                if (m_uPickUpSoundDirect != 0) {

                    PlaySoundEvent(m_uPickUpSoundDirect, 1.0f, NULL, NULL);
                }
                SendPickupMessage(GetGuid());

            } else {

                Sniper2_Actor_HUDPromptHandler::AddInfoPromptForFailedCorpseSearch(NULL);
            }
        }
    }
}
// match: 0x0154CCB0
bool Sniper2_ClientEntity_Actor::IsHostileToPlayer(bool bCheckAlive) const
{
    if (IsPlayer()) { return false; }

    const bool bHasWeapon = GetCurrentWeapon() != NULL;
    const bool bIsAlive = bCheckAlive ? !IsDead() : true;
    const bool bIsActive = IsEntityActive();

    const bool bIsHostile = Sniper2_Game_Core::GetPlayerActor() != NULL ? Sniper2_Game_Core::GetPlayerActor()->GetAllegianceBPHashID() != GetAllegianceBPHashID() : true;

    return bHasWeapon && bIsAlive && bIsActive && bIsHostile;
}
// match: 0x0154CEA0
// Sniper2_ClientEntity_Actor::GetBulletImpactCamPreferredInitialDirection
void Sniper2_ClientEntity_Actor::GetBulletImpactCamPreferredInitialDirection(Asura_Vector_3 &xPreferredDir, const Asura_Vector_3 &xImpactPos) const
{
    if (GetIsTruckDriver() || GetIsTruckTrooper4() || GetIsTruckTrooper5() || GetIsTruckTrooper6()) {

        Asura_Vector_3 xImpactPosOverride(GetCurrentPosition());
        xImpactPosOverride -= GetCurrentOrientation().GetColumn0();
        xImpactPosOverride += GetCurrentOrientation().GetColumn2();

        PARENT::GetBulletImpactCamPreferredInitialDirection(xPreferredDir, xImpactPosOverride);

    } else if (GetIsTruckFrontPassenger() || GetIsTruckTrooper1() || GetIsTruckTrooper2() || GetIsTruckTrooper3()) {

        Asura_Vector_3 xImpactPosOverride(GetCurrentPosition());
        xImpactPosOverride += GetCurrentOrientation().GetColumn0();
        xImpactPosOverride += GetCurrentOrientation().GetColumn2();

        PARENT::GetBulletImpactCamPreferredInitialDirection(xPreferredDir, xImpactPosOverride);

    } else {

        PARENT::GetBulletImpactCamPreferredInitialDirection(xPreferredDir, xImpactPos);
    }
}
// match: 0x0154D4A0
void Sniper2_ClientEntity_Actor::UpdateCrateUse()
{
    Sniper2_ClientEntity_Pickup *pxCrate = Sniper2_ClientEntity_Pickup::FindEntity(m_uCrateGuid);
    if (pxCrate == NULL) {

        SetIsUsingCrate(false);
        return;
    }

    bool bAnimFlag = false;

    if (GetAnimation() != NULL) {

        if (GetAnimation()->GetFlagsForAllAnimsLastFrame() & 0x200) {

            bAnimFlag = true;
        }
    }
    if (!bAnimFlag) {


        if (IsMoveInProgress() && (GetMovementSystem()->GetCurrentMove()->GetHash() == Sniper2_Move_UseCrate::GetStaticHash() || IsProneToTriggerTransitionPending())) {


            return;

        } else {


            if (m_pxMoveTestsHandler->CheckUseCrate(GetCurrentOrientation().GetColumn2())) {

                m_pxMoveTestsHandler->RequestMoveStart(false);
                return;

            } else {

                SetIsUsingCrate(false);
                return;
            }
        }
    }

    SetIsUsingCrate(false);

    Sniper2_InventoryGroup_Weapons *pxWeaponGroup = static_cast<Sniper2_InventoryGroup_Weapons *>(m_pxInventorySystem->GetGroup(0xD0CDC21C));
    if (pxWeaponGroup != NULL) {

        Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = pxWeaponGroup->GetWeaponByWeaponType(pxCrate->GetWeaponType());
        if (pxWeapon != NULL) {


            unsigned int uRoundsCollected = 99999;
            pxWeaponGroup->CollectItem(pxWeapon->GetItemBlueprintHash(), uRoundsCollected, true, true);
            if (uRoundsCollected != 0) {

                Sniper2_Actor_HUDHandler::DisplayWeaponsAndAmmo();
                Sniper2_Actor_HUDPromptHandler::AddInfoPromptForAmmo(uRoundsCollected, pxWeapon->GetItemBlueprintHash(), HP_ID_PICKUP_AMMO, NULL);
                if (pxCrate->GetSoundEventDirect() != 0) {

                    PlaySoundEvent(pxCrate->GetSoundEventDirect(), 1.0f, NULL, NULL);
                }
                SendPickupMessage(pxCrate->GetGuid());
            }
        }
    }
}
// match: 0x0154D900
unsigned int Sniper2_ClientEntity_Actor::GetMultikillBulletCamBlueprint(unsigned int uNumKills) const
{
    ASURA_ASSERT(uNumKills > 1, "No point in trying to get a multikill blueprint with one or fewer kills.");

    const Asura_Blueprint *pxBlueprint = GetBlueprint();
    if (pxBlueprint != NULL) {

        if (uNumKills == 2) {

            return pxBlueprint->GetParameterAsHash(0x3713292B, 0);

        } else if (uNumKills == 3) {

            return pxBlueprint->GetParameterAsHash(0x38C801CA, 0);

        } else {


            return pxBlueprint->GetParameterAsHash(0xA8031C76, 0);
        }
    }

    return 0;
}
// match: 0x0154DA20
void Sniper2_ClientEntity_Actor::StartNoChangeToRunTimer()
{
    m_fNoSpeedChangeTimer = dbg_fNoSpeedChangeTimer;
}
// match: 0x0154DA70
void Sniper2_ClientEntity_Actor::SetIsCarryingBody(bool bCarryingBody)
{



    m_bIsCarryingBody = bCarryingBody;

    if (Sniper2_Settings::GetIsServer()) {

        Sniper2_ServerEntity_Actor *pxServer = Sniper2_ServerEntity_Actor::FindEntity(GetGuid());
        if (pxServer != NULL) {

            pxServer->SetCarryingBodyGuid(m_bIsCarryingBody ? m_uCarryingBodyGuid : ASURA_GUID_UNREGISTERED);
        }
    }
}
// match: 0x0154DBA0
void Sniper2_ClientEntity_Actor::SetCarryingBodyGuid(unsigned int uGuid)
{
    m_uCarryingBodyGuid = uGuid;
}
// match: 0x0154DBF0
void Sniper2_ClientEntity_Actor::SetBeingCarriedByGuid(unsigned int uGuid)
{


    m_uBeingCarriedByGuid = uGuid;

    if (Sniper2_Settings::GetIsServer()) {

        Sniper2_ServerEntity_Actor *pxServer = Sniper2_ServerEntity_Actor::FindEntity(GetGuid());
        if (pxServer != NULL) {

            pxServer->SetBeingCarriedByGuid(uGuid);
        }
    }
}
// match: 0x0154DCF0
void Sniper2_ClientEntity_Actor::UpdateFocusDistances()
{
    float fTimeToTargetScale = 0.2f;
    bool bInBinoculars = IsLookingThroughBins() ? true : false;

    const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, bInBinoculars ? 0xA440C355 : 0xA4A1F279);
    if (pxBP != NULL) {

        fTimeToTargetScale = pxBP->GetParameterAsFloat(0x0FF2B6D2, 0.2f);
    }

    const float fDelta = Asura_Timers::GetGameTimeSlice();

    const float fNearDiff = m_xFocusHistory.GetMinFocusValue() - m_fCurrNearFocusDistance;
    const float fFarDiff = m_xFocusHistory.GetMaxFocusValue() - m_fCurrFarFocusDistance;

    m_fCurrNearFocusDistance += (fDelta / fTimeToTargetScale) * fNearDiff;
    m_fCurrFarFocusDistance += (fDelta / fTimeToTargetScale) * fFarDiff;


    if (IsLocalPlayer()) {

        if (GetInputHandler() != NULL) {

            if (!GetInputHandler()->IsScoped() && !bInBinoculars) {


                m_fCurrNearFocusDistance = 0.0f;
                m_fCurrFarFocusDistance = 0.0f;
            }
        }

    }
}
