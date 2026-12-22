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
#include "Animation/Asura_AnimationController_Animation.h"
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
#include "Entity/Sniper2_StaticMessage_Classes.h"
#include "Rendering/Asura_Project_Skin_Elements.h"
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
#include "Multiplayer/Sniper2_Multiplayer_GameMessageSystem.h"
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
#include "Sound/Asura_Dynamic_Music_System.h"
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
static float dbg_fDeathAnimTweenTime = 0.2f; // data: 0x01A34AE0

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
    // stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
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

// match: 0x0154E040
// Sniper2_ClientEntity_Actor::Update
void Sniper2_ClientEntity_Actor::Update()
{
    if (m_xEmergencyIgnorePhysHandle != -1) {

        Asura_Physics_RigidBodyInstance *pxRigidBody = Asura_Physics_RigidBodyInstance::GetInstancePointer(m_xEmergencyIgnorePhysHandle);
        if (m_pxDynamicObject != NULL && m_pxDynamicObject->GetCollisionObject() != NULL && pxRigidBody != NULL) {


            Asura_OBB xMyOBB(m_pxDynamicObject->GetCollisionObject()->GetBoundingBox(), Asura_AVector3(m_xCurrentPosition), Asura_AMatrix3x3(m_xCurrentOrientation));
            Asura_OBB xTargetOBB(pxRigidBody->GetHalfExtents(), pxRigidBody->GetCentreOfMass(), pxRigidBody->GetOrientation());
            if (!xMyOBB.Intersects(xTargetOBB)) {

                SetEmergencyIgnorePhysicsHandle(-1);
            }

        } else {


            SetEmergencyIgnorePhysicsHandle(-1);
        }
    }

    if (m_fNoSpeedChangeTimer != 0.0f) {

        m_fNoSpeedChangeTimer -= Asura_Timers::GetGameTimeSlice();
        if (m_fNoSpeedChangeTimer < 0.0f || IsDead()) {

            m_fNoSpeedChangeTimer = 0.0f;
        }
    }

    if (IsRagdoll()) {

        m_fRagdollTimer += Asura_Timers::GetGameTimeSlice();

        if (!m_bDroppedWeapon && m_fRagdollTimer > dvs_fSniper2_WeaponDropDelay) {

            DetachItemsAndShutdownInventory();
        }
    }



    if (Sniper2_Game_Core::IsLocalPlayer(GetGuid())) {


        if (m_pxPhysicsObjectHandler != NULL) {

            m_eGroundType = m_pxPhysicsObjectHandler->PerformOnGroundCheck();
        }


        if (m_pxHUDHandler != NULL) {

            m_pxHUDHandler->Update();
        }
    }

    UpdateHUDInfo();



    if (m_uPlayerInfoGuid != ASURA_GUID_UNREGISTERED) {

        m_uLastPlayerInfoGuid = m_uPlayerInfoGuid;
    }


    if (m_bDestroyMovementSystem && !IsAIActor()) {

        DestroyMovementSystem();
    }

    if (m_pxInventorySystem != NULL) {

        m_pxInventorySystem->Update();
    }



    if (m_pxMovementSystem != NULL) {

        if (m_pxMoveTestsHandler != NULL) {

            m_pxMoveTestsHandler->UpdateActorData();
            m_bAtWindow = false;
            if (IsAiming() || IsLookingThroughBins() || IsInCover(false)) {

                m_bAtWindow = m_pxMoveTestsHandler->IsAtWindow();
            }

            if ((!IsMoveInProgress() || DoesMoveAllowContextMoves()) && !m_pxMoveTestsHandler->IsMovePending()) {

                if (!IsIncapacitated() && !IsFalling()) {

                    if (!IsInCover(false)) {

                        m_pxMoveTestsHandler->Update();
                    }
                }
            }
            else if (m_pxMoveTestsHandler->IsMovePending()) {

                m_pxMoveTestsHandler->ClearMovePendingInfo();
            }
        }
    }


    UpdateFocusDistances();

    if (IsLocalPlayer() && !m_bPlayerOnGS2) {

        UpdateAimDirection();
    }

    UpdateMovement();

    if (GetParentGuid() == ASURA_GUID_UNREGISTERED) {

        if (m_pxAnimationHandler != NULL) {

            m_pxAnimationHandler->Update();
        }

    } else {

        if (m_pxAnimationHandler != NULL) {

            m_pxAnimationHandler->UpdateFidgetHandler();
        }
    }

    PARENT::Update();

    UpdateSoundPresets();


    HandleAnimFlags();

    if (m_pxHeartRateHandler != NULL) {

        m_pxHeartRateHandler->Update();
    }

















    UpdateVocalEffectState();
    if (Sniper2_Game_Core::IsLocalPlayer(GetGuid())) {

        UpdateAuralMode();
    }


    if (IsDead()) {

        Asura_Ragdoll_Wrapper *pxRagdollWrapper = GetRagdollWrapper();
        if (pxRagdollWrapper != NULL) {

            pxRagdollWrapper->Update(GetAnimation());
        }
    }

    if (m_fStanceChangeDelay > 0.0f) {

        m_fStanceChangeDelay = Asura_Maths::Max<float>(m_fStanceChangeDelay - Asura_Timers::GetGameTimeSlice(), 0.0f);
    }


    if (g_bRenderPosAndOri) {

        Asura_DebugLineRender::AddAxis(GetCurrentPosition(), GetCurrentOrientation(), 0.5f, 1.0f);
    }



























    if (IsPlayer() && m_pxAnimationHandler != NULL) {


        Asura_Animation *pxAnimation = m_pxAnimationHandler->GetAnimation();
        if (pxAnimation != NULL && pxAnimation->GetSkin() != NULL) {


            for (int iBone = 0; iBone < pxAnimation->GetSkin()->NumberOfBones; ++iBone) {

                if (pxAnimation->GetBoneDamageMapValue(iBone) > 0.0f) {

                    pxAnimation->SetBoneDamageMapValue(iBone, 1.0f - GetHealth() / 100.0f);
                }
            }
        }
    }



    if (IsBeingResuscitated()) {

        m_fResuscitationTimer -= Asura_Timers::GetGameTimeSlice();
        m_fResuscitationTimer = Asura_Maths::Max<float>(m_fResuscitationTimer, 0.0f);

    } else if (IsIncapacitated()) {

        m_fIncapacitatedTimer -= Asura_Timers::GetGameTimeSlice();
        m_fIncapacitatedTimer = Asura_Maths::Max<float>(m_fIncapacitatedTimer, 0.0f);
    }



    if (m_bResuscitationComplete && !IsMoveInProgress()) {

        m_bResuscitationComplete = false;
    }

    if (IsNextStateTransitionInstant()) {

        SetNextStateTransitionInstant(false);
    }

    if (IsPlayer()) {

        if (GetHealth() < m_fLowHealthSoundThreshold) {

            if (!Asura_Sound_Event_System::IsPlaying(m_uLowHealthSoundHandle)) {

                PlaySoundEvent(m_uLowHealthSoundHash, 1.0f, &m_uLowHealthSoundHandle, NULL);
            }

        } else {

            if (Asura_Sound_Event_System::IsPlaying(m_uLowHealthSoundHandle)) {

                Asura_Sound_Event_System::Stop(m_uLowHealthSoundHandle, -1.0f, true);
            }
        }
    }

    UpdatePickups();

    if (IsUsingCrate()) {

        UpdateCrateUse();
    }

    if (m_pxAnimationHandler != NULL && m_pxAnimationHandler->IsDeathAnimPlaying() && GetAnimation() != NULL) {

        Asura_Animation *pxAnim = GetAnimation();


        Asura_Bounding_Box xAnimBox;
        xAnimBox.Reset();

        Asura_Bounding_Box xBoneBB;
        Asura_Bounding_Box xBoneCullingBB;
        Asura_Vector_3 xBonePos;
        Asura_Matrix_3x3 xBoneOri;
        for (int i = 1; i < static_cast<int>(pxAnim->GetTweenStore()->GetNumberOfBones()); ++i) {


            xBoneBB.Zero();
            if (pxAnim->GetBoneBB(i) != NULL) {

                xBoneBB = *pxAnim->GetBoneBB(i);
                pxAnim->GetBoneLocation(i, &xBonePos, &xBoneOri, true);


                xBoneCullingBB.FromOBB(xBoneBB, xBoneOri, false);
                xBoneCullingBB.Displace(xBonePos);

                xAnimBox.Set(xBoneCullingBB.GetMax());
                xAnimBox.Set(xBoneCullingBB.GetMin());
            }
        }


        Asura_Vector_3 xCurrentVel;
        GetCurrentVelocity(xCurrentVel);
        xCurrentVel *= Asura_Timers::GetGameTimeSlice();

        int xHandle = GetPhysicsObjectHandle();
        if (xHandle == -1) {

            Sniper2_ServerEntity_Actor *pxServer = Sniper2_ServerEntity_Actor::FindEntity(GetGuid());
            xHandle = pxServer != NULL ? pxServer->GetPhysicsObjectHandle() : -1;
        }

        Asura_Collision_Box xColl(xAnimBox);
        unsigned short usIgnore = GetFlagsToIgnore() | 0x10;
        if (!Asura_Physics_System::CanPlaceObjectAt(xCurrentVel, xColl, usIgnore, xHandle, 0xFFFF, true, true)) {

            MakeRagdoll(m_xImpactStrengthForRagdoll, m_xImpactPosForRagdoll, NULL, NULL);
            m_xImpactPosForRagdoll.Zero();
            m_xImpactStrengthForRagdoll.Zero();

        } else {

            if (m_xImpactStrengthForRagdoll.Magnitude() != 0.0f) {

                float fWeight = Asura_Maths::Max<float>(0.0f, dbg_fDeathAnimTweenTime - m_pxAnimationHandler->GetDeathAnimTimer());
                fWeight = fWeight / dbg_fDeathAnimTweenTime;
                fWeight = 1.0f - fWeight;



                m_xImpactStrengthForRagdoll.Lerp(Asura_Maths::ZeroVector3, fWeight);
            }
        }
    }





    if (IsLocalPlayer() && IsDead() && !m_bSentPlayerDeadMessage && (Sniper2_Settings::IsSinglePlayer() || Sniper2_Settings::IsCoop())) {


        Asura_Message *pxEndLevelMsg = Asura_Network::CreateMessage(SNIPER2_MSGID_END_LEVEL, 16, 0, NULL);
        if (pxEndLevelMsg != NULL) {

            Sniper2_Message_EndLevel *pxEndLevelMsgData = static_cast<Sniper2_Message_EndLevel *>(pxEndLevelMsg->GetData());

            pxEndLevelMsgData->Initialise(NULL);
            pxEndLevelMsgData->SetIsSuccess(false);
            pxEndLevelMsgData->SetEndGameState(SNIPER2_ENDGAME_PLAYER_DIED);

            pxEndLevelMsg->SetToGuid(0);
            pxEndLevelMsg->SetFromGuid(GetGuid());
            pxEndLevelMsg->UseGuaranteedDelivery();
            Asura_Network::Send(pxEndLevelMsg, true, true);
            m_bSentPlayerDeadMessage = true;
        }
    }

    if (IsDead() && IsRagdoll() && !IsLocalPlayer() && m_bDroppedWeapon) {

        if (GetMovementSystem() == NULL || GetMovementSystem()->GetCurrentMove() == NULL) {

            RemoveFromUpdateableClientList(this);
        }
    }



    if (dvs_bSniper2_DebugPlayerInventory && IsLocalPlayer()) {

        unsigned int uRow = 0;

        {
            Asura_DebugText::AddTextBlock(2, uRow + 2, 0xFFFFFFFF, 0, "Client");
            uRow++;

            Asura_DebugText::AddTextBlock(3, uRow + 2, 0xFFFFFFFF, 0, "Ammo");
            uRow++;
            Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int, Sniper2_AmmoType *, Asura_Default_Hash<unsigned int> >, Sniper2_AmmoType *, Asura_CollectionNode_HashTable<unsigned int, Sniper2_AmmoType *> > xIt = m_pxInventorySystem->GetAmmoStore()->GetTree()->BeginIteration();
            while (!xIt.IsDone()) {

                Sniper2_AmmoType *pxAmmotype = xIt.GetData();
                xIt.Next();


                Asura_DebugText::AddTextBlock(4, uRow + 2, 0xFFFFFFFF, 0, "%u of 0x%08x", pxAmmotype->GetAmmoQuantity(), pxAmmotype->GetTypeHash());
                uRow++;
            }
        }
        Sniper2_ServerEntity_Actor *pxServerActor = Sniper2_ServerEntity_Actor::FindEntity(GetGuid());

        if (pxServerActor != NULL) {


            Asura_DebugText::AddTextBlock(2, uRow + 2, 0xFFFFFFFF, 0, "Server");
            uRow++;

            Asura_DebugText::AddTextBlock(3, uRow + 2, 0xFFFFFFFF, 0, "Ammo");
            uRow++;
            Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int, Sniper2_AmmoType *, Asura_Default_Hash<unsigned int> >, Sniper2_AmmoType *, Asura_CollectionNode_HashTable<unsigned int, Sniper2_AmmoType *> > xIt = pxServerActor->GetInventorySystem()->GetAmmoStore()->GetTree()->BeginIteration();
            while (!xIt.IsDone()) {

                Sniper2_AmmoType *pxAmmotype = xIt.GetData();
                xIt.Next();


                Asura_DebugText::AddTextBlock(4, uRow + 2, 0xFFFFFFFF, 0, "%u of 0x%08x", pxAmmotype->GetAmmoQuantity(), pxAmmotype->GetTypeHash());
                uRow++;
            }
        }
    }


    if (m_fDeathTimer > 0.0f) {

        m_fDeathTimer -= Asura_Timers::GetGameTimeSlice();
    }
}

// match: 0x01550510
// RenderSingleBoneData
static void RenderSingleBoneData(const Asura_Animation *pxAnimation, const Asura_Hierarchy_Skin *pxSkin, int iBone, unsigned int uColour)
{
    Asura_Vector_3 xPos;
    Asura_Matrix_3x3 xOri;
    pxAnimation->GetBoneLocation(iBone, &xPos, &xOri, true);

    if (pxSkin->SectionData != NULL && pxSkin->SectionData[iBone].m_pxLOSMesh != NULL) {

        const Asura_CollisionMesh *pxMesh = pxSkin->SectionData[iBone].m_pxLOSMesh;
        unsigned int uNumPolys = pxMesh->GetNumberOfPolys();

        for (unsigned int u = 0; u < uNumPolys; ++u) {

            if (!(pxMesh->GetFlags(u) & 8)) {

                Asura_Vector_3 axVerts[4];
                Asura_Vector_3 axWorldVerts[4];
                unsigned int uNumVerts = pxMesh->GetNumVerticesInPoly(u);
                pxMesh->GetVertices(axVerts, u);

                for (unsigned int v = 0; v < uNumVerts; ++v) {

                    axWorldVerts[v] = axVerts[v] * xOri + xPos;
                }

                for (unsigned int v = 0; v < uNumVerts; ++v) {


                    Asura_DebugLineRender::AddLine(axWorldVerts[v], axWorldVerts[(v + 1) % uNumVerts], uColour);
                }
            }
        }

    } else if (pxSkin->m_pxSectionBoundingBoxData[iBone].m_uValid) {

        const Asura_Bounding_Box &xBB = pxSkin->m_pxSectionBoundingBoxData[iBone].m_xBB;

        Asura_DebugLineRender::AddBoundingBox(xBB, xPos, xOri, uColour);
    }
}
// match: 0x0154FF30
// Sniper2_ClientEntity_Actor::Render
void Sniper2_ClientEntity_Actor::Render()
{

    if (m_pxAnimationHandler != NULL) {

        m_pxAnimationHandler->RenderDebugInfo();
    }



    if (IsLocalPlayer() && (Sniper2_Game_Core::GetPlayer() == NULL || !Sniper2_Game_Core::GetPlayer()->IsBulletCamActive())) {

        const Sniper2_Actor_InputHandler *pxInputHandler = GetInputHandler();


        if (pxInputHandler != NULL && ((pxInputHandler->IsScoped() && Sniper2_FrontEnd_InGame::IsScopeMenuOpen(false)) || (pxInputHandler->LookingThroughBins() && Sniper2_FrontEnd_InGame::IsBinocularsMenuOpen(false)))) {

            return;
        }
    }


    if (Asura_Render::GetCutsceneHasCameraControl()) {

        if (IsPlayer()) { return;

        } else {

            if (IsBeingCarried()) {


                const Sniper2_ClientEntity_Actor *pxCarrier = FindEntity(GetBeingCarriedByGuid());
                if (pxCarrier != NULL && pxCarrier->IsPlayer()) {

                    return;
                }
            }
        }
    }
    Sniper2_Inventory_Item *pxCurrentItem = GetCurrentItem();
    if (pxCurrentItem != NULL && pxCurrentItem->NeedsRenderingWithEntity()) {

        pxCurrentItem->RenderWithEntity();
    }







    Sniper2_Inventory_Item *pxCurrentWeapon = GetCurrentWeapon();
    if (pxCurrentWeapon != NULL && pxCurrentWeapon->NeedsRenderingWithEntity()) {

        pxCurrentWeapon->RenderWithEntity();
    }

    PARENT::Render();


    if (s_bShowSectionBB || s_bShowBodyLOSMesh) {

        const Asura_Animation *pxAnimation = GetAnimation();

        if (pxAnimation != NULL) {

            unsigned int auBBColours[4] = { 0xFFFFFF00, 0xFF00FFFF, 0xFFFF00FF, 0xFF7FFF7F };
            const Asura_Hierarchy_Skin *pxSkin;

            if (s_bShowSectionBB) {

                for (int iSkinIndex = 0; iSkinIndex < 3; ++iSkinIndex) {

                    pxSkin = pxAnimation->GetSkin(iSkinIndex);
                    if (pxSkin != NULL) {

                        for (int i = 0; i < pxSkin->NumberOfBones; ++i) {



                            if (GetBodyPartFromBoneID(i) == s_iBodyPartToShow || s_iBodyPartToShow == SNIPER2_NUM_BODY_PARTS) {

                                RenderSingleBoneData(pxAnimation, pxSkin, i, auBBColours[i & 3]);
                            }
                        }
                    }
                }
            }

            if (s_bShowBodyLOSMesh) {

                pxSkin = Asura_Animation_System::GetSkinByHash(m_uDetailedLOSSkin);
                if (pxSkin != NULL) {

                    for (int i = 0; i < pxSkin->NumberOfBones; ++i) {



                        if (GetBodyPartFromBoneID(i) == s_iBodyPartToShow || s_iBodyPartToShow == SNIPER2_NUM_BODY_PARTS) {

                            RenderSingleBoneData(pxAnimation, pxSkin, i, auBBColours[i & 3]);
                        }
                    }
                }
            }
        }
    }

}
// match: 0x01550860
void Sniper2_ClientEntity_Actor::RenderShadow()
{

    if (Asura_Render::GetCutsceneHasCameraControl()) {

        if (IsPlayer()) { return;

        } else {

            if (IsBeingCarried()) {


                const Sniper2_ClientEntity_Actor *pxCarrier = FindEntity(GetBeingCarriedByGuid());
                if (pxCarrier != NULL && pxCarrier->IsPlayer()) {

                    return;
                }
            }
        }
    }
    PARENT::RenderShadow();
}
// match: 0x01550980
void Sniper2_ClientEntity_Actor::GetRenderAABB(Asura_Bounding_Box &xAABB) const
{
    PARENT::GetRenderAABB(xAABB);

    const Sniper2_Inventory_Item *pxCurrentItem = GetCurrentItem();
    if (pxCurrentItem != NULL && pxCurrentItem->NeedsRenderingWithEntity()) {

        pxCurrentItem->ExpandEntityRenderAABB(xAABB);
    }
}
// match: 0x01550A60
void Sniper2_ClientEntity_Actor::UpdateAnimation()
{
    if (GetParentGuid() == ASURA_GUID_UNREGISTERED) {


        if (!m_bControlledByBulletCam || m_bBulletCamAnimUpdateAllowed) {

            PARENT::UpdateAnimation();

        } else {

            if (GetAnimation() != NULL) {

                GetAnimation()->SetPositionAndOrientation(GetCurrentPosition(), GetCurrentOrientation());
                GetAnimation()->Update(0.0f, false);
            }
        }
    }
}
// match: 0x01550CC0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Sniper2_ClientEntity_Actor::HandleMessage(const Asura_Message *pxMessage) {
    switch (pxMessage->GetMsgID()) {

        case ASURA_MSG_DESTRUCT:
        case ASURA_MSG_DEACTIVATE:
        {
            ForceDismountTurret();

            return PARENT::HandleMessage(pxMessage);
        }

        case ASURA_MSG_CLIENTUPDATE:
        {
            const Sniper2_Message_Actor_ClientUpdate *pxData = static_cast<const Sniper2_Message_Actor_ClientUpdate *>(pxMessage->GetData());



            if (!IsEntityActive()) {

                Asura_Matrix_3x3 xOrientMatrix;
                pxData->m_xOrientation.ToMatrix(xOrientMatrix);
                TeleportTo(pxData->m_xPosition, xOrientMatrix);

                Sniper2_Animation_BodyRig *pxBodyRig = m_pxAnimationHandler != NULL ? m_pxAnimationHandler->GetBodyRig() : NULL;
                if (pxBodyRig != NULL) {

                    Asura_AMatrix3x3 xAOri(xOrientMatrix);
                    pxBodyRig->ResetAimDirection(xAOri.GetColumn2());
                }
            }


            const bool bIsLocalPlayer = IsPlayer() && Sniper2_Game_Core::IsLocalPlayer(GetPlayerInfoGuid()) && !m_bPlayerOnGS2;
            ProcessClientUpdate(pxData, pxMessage->GetSentTime(), !bIsLocalPlayer);
            return true;
        }

        case SNIPER2_MSGID_COMMANDER_EMERGE:
        {
            m_bShouldEmerge = true;

            return true;
        }

        case SNIPER2_MSGID_COMMANDER_UNEMERGE:
        {
            m_bShouldUnemerge = true;

            return true;
        }

        case SNIPER2_MSGID_SET_TANK_COMMANDER_ANIMS:
        {
            const Sniper2_Message_Set_Tank_Commander_Anims *pxData = static_cast<const Sniper2_Message_Set_Tank_Commander_Anims *>(pxMessage->GetData());

            if (pxData != NULL) {

                m_uTankCommanderIdleAnim = pxData->m_uTankCommanderIdleAnim;
                m_uTankCommanderEmergeAnim = pxData->m_uTankCommanderEmergeAnim;
                m_uTankCommanderEmergedIdleAnim = pxData->m_uTankCommanderEmergedIdleAnim;
                m_uTankCommanderUnemergeAnim = pxData->m_uTankCommanderUnemergeAnim;
            }

            return true;
        }

        case SNIPER2_MSGID_TROOPER_DISMOUNT_BACK:
        {
            const Sniper2_Message_Trooper_Dismount_Back *pxData = static_cast<const Sniper2_Message_Trooper_Dismount_Back *>(pxMessage->GetData());

            if (pxData != NULL) {

                m_uTrooperDismountStandAnim = pxData->m_uStandAnim;
                m_uTrooperDismountWalkAnim = pxData->m_uWalkAnim;
                m_uTrooperDismountExitBackAnim = pxData->m_uJumpAnim;
                m_uTrooperDismountExitLandAnim = pxData->m_uLandAnim;
                m_uDismountExitMarkerHash = pxData->m_uExitMarkerHash;
                m_uWalkToExitMarkerHash = pxData->m_uWalkToMarkerHash;
                m_bTrooperDismountVehicleViaBack = true;
            }

            return true;
        }

        case SNIPER2_MSGID_TROOPER_DISMOUNT_SIDE:
        {
            const Sniper2_Message_Trooper_Dismount_Side *pxData = static_cast<const Sniper2_Message_Trooper_Dismount_Side *>(pxMessage->GetData());

            if (pxData != NULL) {

                m_uTrooperDismountExitOverAnim = pxData->m_uJumpAnim;
                m_uTrooperDismountExitLandAnim = pxData->m_uLandAnim;
                m_uDismountExitMarkerHash = pxData->m_uExitMarkerHash;
                m_bTrooperDismountVehicleViaSide = true;
            }

            return true;
        }

        case SNIPER2_MSGID_PASSENGER_DISMOUNT:
        {
            const Sniper2_Message_Passenger_Dismount *pxData = static_cast<const Sniper2_Message_Passenger_Dismount *>(pxMessage->GetData());

            if (pxData != NULL) {

                SetVehicleDismountAnim(pxData->m_uDismountAnim);
                DismountVehicle();
            }

            return true;
        }

        case SNIPER2_MSGID_REQUEST_TURN:
        {
            if (m_pxAnimationHandler != NULL && m_pxAnimationHandler->GetBodyRig() != NULL) {

                const Sniper2_Message_Actor_RequestTurn *const pxData = static_cast<const Sniper2_Message_Actor_RequestTurn *>(pxMessage->GetData());
                if (pxData != NULL) {

                    m_pxAnimationHandler->GetBodyRig()->RequestTurn(pxData->GetTurnAngle());
                }
            }
            return true;
        }

        case SNIPER2_MSGID_ITEM_BEGIN_USING:
        case SNIPER2_MSGID_ITEM_REQUEST_BEGIN_USAGE:
        {





            if (IsAIActor() && m_pxInventorySystem != NULL && m_pxInventorySystem->IsMaster() && GetAnimationHandler() != NULL && GetAnimationHandler()->AreAnyFlinchPlaying()) {

                return true;
            }

            if (m_pxInventorySystem != NULL) {

                m_pxInventorySystem->HandleMessage(pxMessage);
            }

            return true;
        }
        case SNIPER2_MSGID_ITEM_BEGIN_IDLING:
        case SNIPER2_MSGID_ITEM_REQUEST_END_USAGE:
        {
            if (m_pxInventorySystem != NULL) {

                m_pxInventorySystem->HandleMessage(pxMessage);
            }
            return true;
        }

        case SNIPER2_MSGID_STOW_WEAPON:
        {
            HolsterWeaponToMarkerPoint(false);
            return true;
        }

        case SNIPER2_MSGID_BINK_STOW_WEAPON:
        {
            TeleportWeaponToStorageMarkerPoint(false);
            return true;
        }

        case SNIPER2_MSGID_UNSTOW_WEAPON:
        {
            DrawWeaponFromMarkerPoint(false);
            return true;
        }

        case SNIPER2_MSGID_PLAYSOUND_EXTENDED:
        {

            const Sniper2_Message_PlaySoundEvent_Extended *const pxData = static_cast<const Sniper2_Message_PlaySoundEvent_Extended *>(pxMessage->GetData());
            if (pxData != NULL && Sniper2_Game_Core::IsLocalPlayer(GetGuid())) {

                PlaySoundEvent(pxData->m_uSoundEventHash, pxData->m_fVolume, NULL, pxData->m_bUsePosition ? &pxData->m_xPosition : NULL);
            }
            return true;
        }

        case SNIPER2_MSGID_INVENTORY_ITEM_RELOAD:
        case SNIPER2_MSGID_PLAY_GLINT_EFFECT:
        {
            return GetInventorySystem() != NULL ? GetInventorySystem()->HandleMessage(pxMessage) : false;
        }

        case SNIPER2_MSGID_NEAR_MISS_MESSAGE:
        {
            const Sniper2_Message_Near_Miss_Message *const pxData = static_cast<const Sniper2_Message_Near_Miss_Message *>(pxMessage->GetData());
            if (pxData != NULL && Sniper2_Game_Core::IsLocalPlayer(GetGuid())) {

                if (pxData->m_uShooter != ASURA_GUID_UNREGISTERED) {

                    Sniper2_ClientEntity_Actor *pxShooter = FindEntity(pxData->m_uShooter);
                    if (pxShooter != NULL && pxShooter->IsAISniper()) {


                        GetHUDHandler()->RegisterNearMiss(pxShooter->GetCurrentPosition());
                    }
                }


                PlaySoundEvent(pxData->m_uSoundEventHash, pxData->m_fVolume, NULL, pxData->m_bUsePosition ? &pxData->m_xPosition : NULL);
            }
            return true;
        }

        case SNIPER2_MSGID_FORCE_STATE:
        {
            const Sniper2_Message_ForceState *pxData = static_cast<const Sniper2_Message_ForceState *>(pxMessage->GetData());
            if (pxData != NULL) {

                SetNextStateTransitionInstant(pxData->IsInstantTransition());

                if (pxData->IsForcingStance()) {

                    if (pxData->GetStanceToUse() != SNIPER2_NUM_STANCES && pxData->GetStanceToUse() != GetStance(false)) {

                        if (pxData->GetStanceToUse() == SNIPER2_INCAPACITATED) {

                            if (m_pxMoveTestsHandler != NULL) {

                                m_pxMoveTestsHandler->CanLieDown(SNIPER2_INCAPACITATED);
                            }
                        }
                        SetStance(pxData->GetStanceToUse(), pxData->IsInstantTransition());
                    }
                }

                if (pxData->IsForcingWeapon()) {

                    Sniper2_Inventory_Item *pxItem = m_pxInventorySystem != NULL ? m_pxInventorySystem->GetCurrentItem(0xD0CDC21C) : NULL;
                    unsigned int uCurrentItem = pxItem != NULL ? pxItem->GetItemBlueprintHash() : 0;

                    if (pxData->GetWeaponSlotToUse() != SNIPER2_WEAPON_SLOT_NUMSLOTS && GetWeaponInSlot(pxData->GetWeaponSlotToUse()) != uCurrentItem) {

                        Sniper2_Inventory_Group *pxGroup = m_pxInventorySystem != NULL ? m_pxInventorySystem->GetGroup(0xD0CDC21C) : NULL;
                        if (pxGroup != NULL) {

                            pxGroup->SetCurrentItem(GetWeaponInSlot(pxData->GetWeaponSlotToUse()), pxData->IsInstantTransition());
                        }
                    }
                }

                if (pxData->IsForcingAiming()) {

                    if (pxData->GetAimingState() != IsAiming()) {

                        if (IsLocalPlayer() && GetInputHandler() != NULL) {



                            GetInputHandler()->RequestAimType(pxData->GetAimingState() ? Sniper2_Actor_InputHandler::AT_ADS : Sniper2_Actor_InputHandler::AT_NOT_AIMING);

                        } else {

                            SetAiming(pxData->GetAimingState());
                        }
                    }
                }
            }
            return true;
        }

        case SNIPER2_MSGID_PLAYER_INCAPACITATED:
        {

            const Sniper2_Message_Incapacitated *const pxData = static_cast<const Sniper2_Message_Incapacitated *>(pxMessage->GetData());
            if (pxData != NULL) {

                if (pxData->m_bIsIncapacitated) {

                    if (m_pxMoveTestsHandler != NULL) {

                        m_pxMoveTestsHandler->CanLieDown(SNIPER2_INCAPACITATED);
                    }
                    SetStance(SNIPER2_INCAPACITATED, false);

                    if (IsPlayer() && m_pxDynamicObject != NULL) {

                        m_pxDynamicObject->SetCollisionGroups(16);
                    }

                    Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = GetCurrentWeapon();
                    if (pxCurrentWeapon != NULL) {

                        pxCurrentWeapon->RequestEndUsage(false, Sniper2_Inventory_Item::TT_ABORT);
                    }

                    m_fIncapacitatedTimer = pxMessage->GetSentTime() - Asura_Timers::GetServerAbsoluteTime() + m_fIncapacitatedTime;
                }
            }
            return true;
        }

        case SNIPER2_MSGID_RESUSCITATED:
        {
            if (IsPlayer()) {


                if (IsLocalPlayer() && IsIncapacitated() && m_pxMoveTestsHandler != NULL) {

                    if (m_pxMoveTestsHandler->CanDoProneToCrouchOrStand(false)) {

                        SetStance(SNIPER2_CROUCH, false);

                    } else {

                        SetStance(SNIPER2_PRONE, false);
                    }
                }

                if (m_pxDynamicObject != NULL) {

                    m_pxDynamicObject->SetCollisionGroups(2);



                    const Sniper2_ClientEntity_PlayerInfo *pxOtherPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(Sniper2_Game_Core::FindOtherPlayerGuid());
                    if (pxOtherPlayerInfo != NULL) {


                        const Sniper2_ClientEntity_Actor *pxOtherPlayer = FindEntity(pxOtherPlayerInfo->GetPuppetGuid());
                        if (pxOtherPlayer != NULL) {

                            SetEmergencyIgnorePhysicsHandle(pxOtherPlayer->GetPhysicsObjectHandle());
                        }
                    }
                }
            }
            return true;
        }

        case SNIPER2_MSGID_RESUSCITATION_COMPLETE:
        {
            if (IsLocalPlayer()) {

                Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_RESUS_COOP, 1);
            }
            if (IsPlayer()) {




                const Sniper2_ClientEntity_PlayerInfo *pxOtherPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(Sniper2_Game_Core::FindOtherPlayerGuid());
                if (pxOtherPlayerInfo != NULL) {


                    const Sniper2_ClientEntity_Actor *pxOtherPlayer = FindEntity(pxOtherPlayerInfo->GetPuppetGuid());
                    if (pxOtherPlayer != NULL) {

                        SetEmergencyIgnorePhysicsHandle(pxOtherPlayer->GetPhysicsObjectHandle());
                    }
                }
            }
            if (IsResuscitating()) {


                SetResuscitating(false);
                m_bResuscitationComplete = true;

            } else {



                Asura_Msg_Move xMoveData;
                xMoveData.ClearFlags();
                xMoveData.SetMoveID(Sniper2_Move_ResuscitationEnd::GetStaticHash());


                Asura_Message *pxMoveMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_START, 8, 0, &xMoveData);

                HandleMessage(pxMoveMessage);
                Asura_Network::DestroyMessage(pxMoveMessage);
            }

            return true;
        }

        case ASURA_MSG_MOVE_START:
        {


            if (IsRagdoll()) {

                const Sniper2_Msg_MoveStart *pxMsg = static_cast<const Sniper2_Msg_MoveStart *>(pxMessage->GetData());
                if (pxMsg != NULL) {




                    if (pxMsg->GetMoveID() == Sniper2_Move_Grabbed::GetStaticHash() || pxMsg->GetMoveID() == Sniper2_Move_Pickedup::GetStaticHash() || pxMsg->GetMoveID() == Sniper2_Move_Dropped::GetStaticHash()) {

                        return PARENT::HandleMessage(pxMessage);
                    }
                }

                return true;

            } else if (m_bBulletCamDeathAnimPlaying) {

                return true;
            }

            const Asura_Msg_Move *pxMsg = static_cast<const Asura_Msg_Move *>(pxMessage->GetData());

            if (pxMsg != NULL && pxMsg->GetMoveID() == Sniper2_Move_VehiclePassengerIdle::GetStaticHash()) {

                const Sniper2_Msg_MoveStart_VehiclePassengerIdle *pxData = static_cast<const Sniper2_Msg_MoveStart_VehiclePassengerIdle *>(pxMsg);

                if (pxData != NULL) {

                    m_uVehicleGuid = pxData->GetVehicleGuid();
                }
            }
            else if (pxMsg != NULL && pxMsg->GetMoveID() == Sniper2_Move_StealthKilled::GetStaticHash()) {



                if (m_pxGS2SequenceHandler != NULL) {

                    m_pxGS2SequenceHandler->SetDestroyAnimsWhenFinished(false);
                }
            }

            return PARENT::HandleMessage(pxMessage);
        }

        case ASURA_MSG_TRIGGER_REWARD_EVENT:
        {
            if (IsLocalPlayer()) {

                Asura_Network::Forward(pxMessage, 1, ASURA_GUID_UNREGISTERED, false, true);
            }
            return true;
        }

        case SNIPER2_MSGID_PICKUP_ACQUIRED:
        {
            const Sniper2_Message_Actor_PickUpAcquired *pxData = static_cast<const Sniper2_Message_Actor_PickUpAcquired *>(pxMessage->GetData());
            if (pxData != NULL) {

                if (IsLocalPlayer()) {

                    if (pxData->m_uGuid != GetGuid()) {

                        Sniper2_ClientEntity_Pickup *pxPickup = Sniper2_ClientEntity_Pickup::FindEntity(pxData->m_uGuid);

                        if (pxPickup != NULL && pxPickup->GetPickupType() != PICKUP_TYPE_CRATE) {


                            if (pxPickup->GetSoundEventDirect() != 0) {

                                PlaySoundEvent(pxPickup->GetSoundEventDirect(), 1.0f, NULL, NULL);
                            }

                            switch (pxPickup->GetPickupType()) {

                                case PICKUP_TYPE_AMMO:
                                {
                                    Sniper2_InventoryGroup_Weapons *pxWeaponGroup = static_cast<Sniper2_InventoryGroup_Weapons *>(m_pxInventorySystem->GetGroup(0xD0CDC21C));
                                    if (pxWeaponGroup != NULL) {

                                        Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = pxWeaponGroup->GetItemByAmmoType(pxPickup->GetAmmoBPHash());
                                        if (pxWeapon != NULL) {

                                            unsigned int uRoundsCollected = pxPickup->GetQuantity();
                                            pxWeaponGroup->CollectItem(pxWeapon->GetItemBlueprintHash(), uRoundsCollected, true, false);
                                            Sniper2_Actor_HUDHandler::DisplayWeaponsAndAmmo();

                                            Sniper2_Actor_HUDPromptHandler::AddInfoPromptForAmmo(uRoundsCollected, pxWeapon->GetItemBlueprintHash(), HP_ID_PICKUP_AMMO, NULL);
                                        }
                                    }
                                    break;
                                }
                                case PICKUP_TYPE_ITEM:
                                {
                                    Sniper2_Inventory_Group *pxItemGroup = m_pxInventorySystem->GetGroup(0x00317B13);
                                    if (pxItemGroup != NULL) {

                                        unsigned int uNumCollected = pxPickup->GetQuantity();
                                        if (pxItemGroup->CollectItem(pxPickup->GetItemBPHash(), uNumCollected, true, false)) {

                                            Sniper2_Actor_HUDHandler::DisplayWeaponsAndAmmo();

                                            Sniper2_Actor_HUDPromptHandler::AddInfoPromptForItem(uNumCollected, pxPickup->GetItemBPHash(), NULL);
                                        }
                                    }
                                    break;
                                }
                                case PICKUP_TYPE_WEAPON:
                                {
                                    Sniper2_InventoryGroup_Weapons *pxWeaponGroup = static_cast<Sniper2_InventoryGroup_Weapons *>(m_pxInventorySystem->GetGroup(0xD0CDC21C));
                                    if (pxWeaponGroup != NULL) {

                                        unsigned int uRoundsCollected = pxPickup->GetQuantity();
                                        if (pxWeaponGroup->CollectItem(pxPickup->GetWeaponBPHash(), uRoundsCollected, true, false)) {

                                            Sniper2_Actor_HUDHandler::DisplayWeaponsAndAmmo();
                                            Sniper2_Actor_HUDPromptHandler::AddInfoPromptForAmmo(uRoundsCollected, pxPickup->GetWeaponBPHash(), HP_ID_PICKUP_AMMO, NULL);
                                        }
                                    }

                                    break;
                                }
                                case PICKUP_TYPE_GOLD:
                                {
                                    break;
                                }

                                default:
                                {

                                    ASURA_ASSERT(false, "Pick up type unhandled");
                                }
                            }
                        }
                    }


                } else {


                    if (pxData->m_uGuid == GetGuid()) {

                        if (m_uPickUpSound != 0) {

                            PlaySoundEvent(m_uPickUpSound, 1.0f, NULL, NULL);
                        }

                    } else {

                        Sniper2_ClientEntity_Pickup *pxPickup = Sniper2_ClientEntity_Pickup::FindEntity(pxData->m_uGuid);
                        if (pxPickup != NULL) {

                            if (pxPickup->GetSoundEvent() != 0) {

                                PlaySoundEvent(pxPickup->GetSoundEvent(), 1.0f, NULL, NULL);
                            }
                        }
                    }
                }
            }
            return true;
        }

        case SNIPER2_MSGID_SEARCHING_CORPSE:
        {
            const Sniper2_Message_SearchingCorpse *pxData = static_cast<const Sniper2_Message_SearchingCorpse *>(pxMessage->GetData());
            if (pxData != NULL) {

                m_uCorpseSearcher = pxData->m_uGuid;
            }
            return true;
        }

        case SNIPER2_MSGID_IS_INSIDE_EXPLODING_VEHICLE:
        {
            m_bIsInsideExplodingVehicle = true;

            return true;

            break;
        }
        case SNIPER2_MSGID_PLAY_BESPOKE_ANIM:
        {
            const Sniper2_Message_Actor_PlayBespokeAnim *pxData = static_cast<const Sniper2_Message_Actor_PlayBespokeAnim *>(pxMessage->GetData());
            if (pxData != NULL && GetAnimationHandler() != NULL && GetAnimationHandler()->GetFidgetAnimHandler() != NULL) {

                GetAnimationHandler()->GetFidgetAnimHandler()->PlayBespokeFidget(pxData->m_uAnim);
            }

            return true;
        }

        case SNIPER2_MSGID_DISABLECONTROLS:
        case SNIPER2_MSGID_ENABLECONTROLS:
        {

            const Sniper2_Message_DisableControls *pxData = static_cast<const Sniper2_Message_DisableControls *>(pxMessage->GetData());
            if (pxData != NULL && GetInputHandler() != NULL) {

                for (unsigned int u = 0; u < 64; ++u) {

                    if (pxData->GetControlFlagged(u)) {

                        GetInputHandler()->SetControlDisabled(u, pxMessage->GetMsgID() == SNIPER2_MSGID_DISABLECONTROLS);
                    }
                }
            }
            return true;
        }

        case SNIPER2_MSGID_LOCKZOOM:
        {

            const Sniper2_Message_LockZoom *pxData = static_cast<const Sniper2_Message_LockZoom *>(pxMessage->GetData());
            if (pxData != NULL && GetInputHandler() != NULL) {

                if (pxData->GetLockCamera()) {

                    GetInputHandler()->LockCamera(pxData->GetTarget(), pxData->GetCone());

                } else {

                    GetInputHandler()->LockZoom(pxData->GetTarget(), pxData->GetCone());
                }
            }
            return true;
        }

        case SNIPER2_MSGID_UNLOCKZOOM:
        {
            if (GetInputHandler() != NULL) {

                GetInputHandler()->UnlockCamera();
            }
            return true;
        }

        case SNIPER2_MSGID_KILLSCORE:
        {
            Sniper2_ClientEntity_PlayerInfo *pxPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(GetPlayerInfoGuid());
            if (pxPlayerInfo != NULL) {

                pxPlayerInfo->HandleMessage(pxMessage);
            }
            return true;
        }

        case SNIPER2_MSGID_GIVEWEAPON:
        {
            const Sniper2_Message_GiveWeapon *pxData = static_cast<const Sniper2_Message_GiveWeapon *>(pxMessage->GetData());
            if (pxData != NULL) {

                const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, pxData->GetWeapon());
                if (pxBP != NULL) {

                    Sniper2_InventoryGroup_Weapons *pxWeaponGroup = static_cast<Sniper2_InventoryGroup_Weapons *>(m_pxInventorySystem->GetGroup(0xD0CDC21C));
                    if (pxWeaponGroup != NULL) {

                        unsigned int uRoundsCollected = pxBP->GetParameterAsUInt(0x1DFDA195, 1);
                        if (pxData->GetQuantity() >= 0) {

                            uRoundsCollected = pxData->GetQuantity();
                        }
                        pxWeaponGroup->CollectItem(pxData->GetWeapon(), uRoundsCollected, pxData->GetSpawnPickup(), false);
                    }

                } else {

                    pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0x2D6282F8, pxData->GetWeapon());
                    if (pxBP != NULL) {

                        Sniper2_Inventory_Group *pxItemGroup = m_pxInventorySystem->GetGroup(0x00317B13);
                        if (pxItemGroup != NULL) {

                            unsigned int uRoundsCollected = 1;
                            if (pxData->GetQuantity() > 0) {

                                uRoundsCollected = pxData->GetQuantity();
                            }
                            pxItemGroup->CollectItem(pxData->GetWeapon(), uRoundsCollected, true, false);
                        }
                    }
                }
            }
            return true;
        }

        case SNIPER2_MSGID_TELEPORT_FROMSTATICMESSAGE:
        {

            const Asura_Message_Teleport *pxData = static_cast<const Asura_Message_Teleport *>(pxMessage->GetData());

            if (pxData != NULL) {


                if (IsInCover(false)) {

                    SetCoverState(SNIPER2_COVER_NONE);
                }

                ForceDismountTurret();

                if (IsMoveInProgress()) {

                    GetMovementSystem()->AbortCurrentMove(false, false);
                }

                Sniper2_Inventory_Item *pxCurrentItem = GetCurrentItem();
                if (pxCurrentItem != NULL && pxCurrentItem->IsUsing(false)) {

                    pxCurrentItem->RequestEndUsage(false, Sniper2_Inventory_Item::TT_ABORT);
                }

                Sniper2_Inventory_System *pxInventory = GetInventorySystem();
                if (pxInventory != NULL) {

                    Sniper2_Inventory_Group *pxGroup = pxInventory->GetGroup(0xD0CDC21C);
                    if (pxGroup != NULL) {


                        if (pxGroup->IsCurrentItemActive()) {

                            Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = static_cast<Sniper2_InventoryWeapon_RangedWeapon *>(pxGroup->GetCurrentInventoryItem());
                            if (pxCurrentWeapon != NULL && pxCurrentWeapon->IsWeaponHolstered()) {

                                DrawWeaponFromMarkerPoint(true);
                            }
                        }
                    }
                }

                if (IsIncapacitated()) {

                    if (m_pxMoveTestsHandler == NULL || m_pxMoveTestsHandler->CanDoProneToCrouchOrStand(false)) {

                        SetStance(SNIPER2_CROUCH, true);

                    } else {

                        SetStance(SNIPER2_PRONE, true);
                    }

                    if (m_pxDynamicObject != NULL) {

                        m_pxDynamicObject->SetCollisionGroups(2);
                    }
                }

                if (IsLocalPlayer()) {


                    Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
                    if (pxPlayer != NULL) {

                        pxPlayer->OnPuppetTeleportFromStaticMessage();
                    }
                }

                Asura_Vector_3 xPosition;
                Asura_Matrix_3x3 xOrientation;

                pxData->GetPosition(xPosition);
                pxData->GetOrientation(xOrientation);
                TeleportTo(xPosition, xOrientation);


                Sniper2_Animation_BodyRig *pxBodyRig = m_pxAnimationHandler != NULL ? m_pxAnimationHandler->GetBodyRig() : NULL;
                if (pxBodyRig != NULL) {

                    Asura_AMatrix3x3 xAOri(xOrientation);
                    pxBodyRig->ResetAimDirection(xAOri.GetColumn2());
                }

                if (m_pxActorCamera != NULL) {

                    m_pxActorCamera->InitialiseCameraDirection(xOrientation.GetColumn2());
                }
            }

            return true;
        }

        case SNIPER2_MSGID_STOP_DIALOGUE:
        {
            StopDialogue();
            return true;
        }
        default:
        {
            return PARENT::HandleMessage(pxMessage);
        }
    }
}
// match: 0x01553E20
void Sniper2_ClientEntity_Actor::PostCreateInitialise()
{

    if (m_pxAnimationHandler == NULL && GetBlueprintHashID() != 0) {

        CreateAnimationHandler();
    }

    PARENT::PostCreateInitialise();

    if (m_pxInventorySystem != NULL) {

        m_pxInventorySystem->PostLoadInitialise();
    }

    if (IsEntityActive()) {

        InitialiseAnimations();

        if (m_pxAnimationHandler != NULL) {

            if (m_pxAnimationHandler->GetAnimation() != NULL) {

                m_pxAnimationHandler->GetAnimation()->SetPositionAndOrientation(GetCurrentPosition(), GetCurrentOrientation());
                m_pxAnimationHandler->GetAnimation()->Update(GetSkinInstance().GetAnimTimestep(), true);
            }

            if (!GetIsVehiclePassenger()) {

                Asura_Movement_System *pxMovementSystem = GetMovementSystem();
                if (m_uBeingCarriedByGuid != ASURA_GUID_UNREGISTERED && pxMovementSystem != NULL) {

                    SetCarryState(SNIPER2_CARRY_CARRIED);
                    m_pxAnimationHandler->DisableIKSolver();

                    Asura_Message *pxMoveStartMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_START, 8, 0, NULL);
                    if (pxMoveStartMessage != NULL) {

                        Asura_Msg_Move *pxData = static_cast<Asura_Msg_Move *>(pxMoveStartMessage->GetData());
                        pxData->ClearFlags();
                        pxData->SetMoveID(Sniper2_Move_Carried::GetStaticHash());

                        pxMovementSystem->HandleMessage(pxMoveStartMessage);

                        Asura_Network::DestroyMessage(pxMoveStartMessage);
                    }
                }
                else if (m_uCarryingBodyGuid != ASURA_GUID_UNREGISTERED) {

                    SetIsCarryingBody(true);
                    TeleportWeaponToStorageMarkerPoint(false);

                } else if (m_bDeadBody || GetHealth() == 0.0f) {

                    if (m_bDeadBodyHasBeenMoved || (GetHealth() == 0.0f && !m_bDeadBody)) {

                        MakeRagdollForStartDead();

                    } else {

                        m_pxAnimationHandler->DisableIKSolver();
                        Asura_Entity_Client::RemoveFromUpdateableClientList(this);
                        s_xRagdolledList.AddToList(this, true);
                    }
                }
            }
        }
    }

    if (IsLocalPlayer()) {


        int iNum = 1;
        float fSampleRate = 10.0f;
        Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0xA4A1F279);
        if (pxBP != NULL) {

            iNum = pxBP->GetParameterAsInt(0xFB06AAA2, 1);
            fSampleRate = pxBP->GetParameterAsFloat(0x30180F46, 10.0f);
        }





        m_xFocusHistory.Initialise(iNum, 100.0f, fSampleRate);

        if (m_pxActorCamera == NULL) {

            m_pxActorCamera = new Sniper2_Actor_Camera(GetGuid());
        }

        if (GetInputHandler() != NULL) {

            GetInputHandler()->SetIsUsingSpectatorOrKillCam(false);
        }
    }
}
// match: 0x01554A10
// Sniper2_ClientEntity_Actor::PreDestructionShutdown
void Sniper2_ClientEntity_Actor::PreDestructionShutdown()
{

    if (m_pxInventorySystem != NULL) {

        m_pxInventorySystem->Shutdown();
    }

    if (m_pxAnimationHandler != NULL) {

        m_pxAnimationHandler->Shutdown();
    }

    PARENT::PreDestructionShutdown();
}
// match: 0x01554AE0
bool Sniper2_ClientEntity_Actor::LOSTest(const Asura_LOS_InputData *pxInputData, Asura_LOS_OutputData *pxOutputData)
{
    if (pxInputData == NULL || pxOutputData == NULL) {

        ASURA_ASSERTF(0, "Sniper2_ClientEntity_Actor::LOSTest. Null pointer. Guid %u, ParentGuid %u", GetGuid(), GetParentGuid());
        return false;
    }

    if (s_bUseBoundingBoxForTaggingLOSTest) {

        Asura_LOS_InputData xCachedInputData(*pxInputData);
        xCachedInputData.m_bBoundingBoxOnly = true;

        return PARENT::LOSTest(&xCachedInputData, pxOutputData);
    }

    return PARENT::LOSTest(pxInputData, pxOutputData);
}
// match: 0x01554CB0
void Sniper2_ClientEntity_Actor::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime)
{
    PARENT::ReadFromClientCreateStream(xStream, fServerTime);

    bool bIsPlayer = false;
    unsigned int uInfoGuid = ASURA_GUID_UNREGISTERED;
    unsigned char uGroundType = 0;

    Asura_Vector_3 xAimDirection;
    Asura_Vector_3 xMovementDirection;

    Axon_Gamescene_AnimSequenceData xAnimData;
    bool bDeadBody;
    unsigned int uMovementSpeed;
    unsigned int uStance;
    uMovementSpeed = 0;
    uStance = 0;

    xStream >> xAimDirection;
    xStream >> xMovementDirection;

    xStream.Read(sizeof(xAnimData), &xAnimData);

    xStream >> uInfoGuid;
    m_bIsLocalPlayerFromCreateMessage = Sniper2_Game_Core::GetPlayer() != NULL ? uInfoGuid == Sniper2_Game_Core::GetPlayer()->GetGuid() : false;



    xStream >> uGroundType;
    xStream >> bIsPlayer;

    bool bPlayerOnGS2;
    xStream >> bPlayerOnGS2;

    xStream >> bDeadBody;
    xStream >> m_uDeadAnimHashID;

    bool bHighPriorityRagdoll;
    xStream >> bHighPriorityRagdoll;
    m_bHighPriorityRagdoll = bHighPriorityRagdoll;

    bool bAiming;
    xStream >> bAiming;

    xStream >> uMovementSpeed;
    xStream >> uStance;






    for (unsigned int u = 0; u < 3; ++u) {

        xStream >> m_auCharacterSkinHashID[u];
    }

    if (bDeadBody) {

        m_bDeadBody = true;
    }


    m_bPlayerOnGS2 = bPlayerOnGS2;

    if (bIsPlayer) {

        if (!IsPlayer()) {

            MakePlayer(uInfoGuid);
        }

        if (m_pxAnimationHandler == NULL) {

            CreateAnimationHandler();
        }

        if (!Sniper2_Game_Core::IsLocalPlayer(GetGuid()) || m_bPlayerOnGS2) {

            m_eGroundType = uGroundType;
        }

    } else {

        if (!IsAIActor()) {

            MakeAI(ASURA_GUID_UNREGISTERED);
        }


        m_eGroundType = uGroundType;

        if (GetBlueprintHashID() != 0) {

            if (m_pxAnimationHandler == NULL) {

                CreateAnimationHandler();
            }

            HandleAnimSequenceData(xAnimData);
        }
    }


    if (m_pxInventorySystem == NULL) {

        InitialiseInventorySystem();
        InitialiseInstancePositionAndOrientation();


        if (m_pxInventorySystem->IsMaster()) {

            Sniper2_Inventory_Group *pxWeaponGroup = m_pxInventorySystem->GetGroup(0xD0CDC21C);
            if (pxWeaponGroup != NULL) {

                pxWeaponGroup->SetCurrentItemToDefaultItem(true);
            }
        }
    }

    if (m_pxMovementSystem == NULL) {

        InitialiseMovementSystem();
    }

    SetAimDirection(Asura_AVector3(xAimDirection), Asura_Timers::GetFrameTime());
    SetMovementDirection(Asura_AVector3(xMovementDirection), Asura_Timers::GetFrameTime());
    if (m_pxPosAndOriInterpolator != NULL) {

        m_pxPosAndOriInterpolator->GetLastReportedOrientation().ToMatrix(m_xCurrentOrientation);
    }



    if (m_pxDynamicObject != NULL) {


        m_pxDynamicObject->SetIgnore(false);
    }

    if (!Sniper2_Game_Core::IsLocalPlayer(GetGuid())) {

        SetMovementSpeed(static_cast<Sniper2_MovementSpeed>(uMovementSpeed));
        SetAiming(bAiming);
    }

    SetNextStateTransitionInstant(true);
    SetStance(static_cast<Sniper2_ActorStance>(uStance), true);


    Sniper2_Inventory_System *pxSystem = GetInventorySystem();
    ASURA_ASSERT(pxSystem, "We REALLY need to have an inventory system to read into as otherwise the chunk data will be wrong");
    if (pxSystem != NULL) {

        pxSystem->ReadFromClientCreateStream(xStream);
    }


    xStream >> m_uForcedFidgetTemplateOverride;

    Asura_Blueprint *pxBlueprint = GetBlueprint();
    if (pxBlueprint != NULL) {


        unsigned int uActorSoundsHash = pxBlueprint->GetParameterAsHash(0x75C9F779, 0x002E06D1);

        if (IsPlayer() && !IsLocalPlayer()) {

            uActorSoundsHash = pxBlueprint->GetParameterAsHash(0x2751B0FF, 0x002E06D1);
        }

        InitialiseVocalsFromBlueprint(0x75C9F779, uActorSoundsHash);
    }

    const Asura_Blueprint *pxPlayerHealthBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0xB735025C);
    if (pxPlayerHealthBlueprint != NULL) {



        float fThreshold = pxPlayerHealthBlueprint->GetParameterAsFloat(0xEB92699C, 20.0f);
        m_fLowHealthMixerThreshold = GetMaxHealth() * 0.01f * fThreshold;

        fThreshold = pxPlayerHealthBlueprint->GetParameterAsFloat(0xA71D9722, 20.0f);
        m_fLowHealthSoundThreshold = GetMaxHealth() * 0.01f * fThreshold;

        m_uLowHealthSoundHash = pxPlayerHealthBlueprint->GetParameterAsHash(0xE5BBD6B0, 0);
        m_uDeathStingSoundHash = pxPlayerHealthBlueprint->GetParameterAsHash(0xF857B7ED, 0);
    }

    const Asura_Blueprint *pxHeightenedSensesBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0xCF760BF4);
    if (pxHeightenedSensesBlueprint != NULL) {

        SetAuralModeThreshold(pxHeightenedSensesBlueprint->GetParameterAsFloat(0x7E732530, 10.0f));
    }








    Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xVehPassBitfield(m_uVehiclePassengerFlags);
    xStream >> xVehPassBitfield;
    xStream >> m_uVehicleGuid;
    xStream >> m_uFacialAnimFaceHash;

    unsigned int uHatAttachment = 0;
    xStream >> uHatAttachment;
    unsigned int uElementsHash = 0;
    xStream >> uElementsHash;
    if (m_pxAttachmentManager != NULL) {

        const Asura_Blueprint *pxAttachBP = Asura_Blueprint_System::GetBlueprintByHashID(0x843A3731, uHatAttachment);
        if (pxAttachBP != NULL) {

            m_pxAttachmentManager->AddAttachment(pxAttachBP, 0, 0, 0);
        }
        const Asura_Blueprint *pxElementsBP = Asura_Blueprint_System::GetBlueprintByHashID(0xD26329EF, uElementsHash);
        if (pxElementsBP != NULL) {

            Asura_Blueprint *pxElement = NULL;
            Asura_Value xValue;
            for (int i = 0; i < pxElementsBP->GetNumParameters(false); i++) {

                if (GetGuid() % (i + 1) == 0) {

                    pxElementsBP->GetParameterValueByIndex(i, xValue);
                    pxElement = Asura_Blueprint_System::GetBlueprintByHashID(0xD26329EF, xValue.GetHashIDValue());
                    if (pxElement != NULL) {

                        m_pxAttachmentManager->AddAttachment(pxElement, 0, 0, 0);
                    }
                }
            }
        }
    }
    xStream >> m_uCorpseSearcher;

    xStream >> m_bDeadBodyHasBeenMoved;

    xStream >> m_bDroppedWeapon;

    xStream >> m_uCarryingBodyGuid;
    xStream >> m_uBeingCarriedByGuid;
}
static float dbg_fIncapTimerMaxError = 1.0f; // data: 0x01A34AE4
// match: 0x01555CC0
// Sniper2_ClientEntity_Actor::ProcessClientUpdate
void Sniper2_ClientEntity_Actor::ProcessClientUpdate(const Sniper2_Message_Actor_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri)
{


    bool bAllowPosAndOrientationProcessing = bProcessPosAndOri && m_pxPosAndOriInterpolator != NULL && (!m_bControlledByBulletCam || (m_bBulletCamAnimUpdateAllowed && !m_bBulletCamDeathAnimPlaying));





    const Asura_Move *pxCurrentMove = m_pxMovementSystem != NULL ? m_pxMovementSystem->GetCurrentMove() : NULL;
    if (!m_bDeadBody && GetHealth() > 0.0f) {

        if (pxCurrentMove != NULL && pxCurrentMove->GetPositionUsage() == Asura_Move::POSITION_SET_DIRECTLY) {

            bAllowPosAndOrientationProcessing = false;
        }
    }

    if (IsPlayer() && !Sniper2_Settings::GetIsServer()) {

        SetPlayerOnGS2(pxData->GetPlayerOnGS2());
    }

    m_bCorpseSearched = pxData->GetCorpseSearched();
    m_bIsInitiallyAlerted = pxData->GetInitiallyAlerted();

    const bool bUseClientPosOriTimestamp = pxData->IsClientPosAndOriTimeValid();
    const bool bNormalPosOriProcessing = bAllowPosAndOrientationProcessing && !bUseClientPosOriTimestamp;


    PARENT::ProcessClientUpdate(pxData, fServerTime, bNormalPosOriProcessing);


    SetInvisibleByPhysicalFlag(!pxData->GetReady());

    if (bUseClientPosOriTimestamp && bAllowPosAndOrientationProcessing) {



        ASURA_ASSERT(pxData->IsPlayer(), "Only expecting client pos/ori on player-controlled entities");
        ProcessNewPositionAndOrientationData(pxData->m_xPosition, pxData->m_xOrientation, pxData->GetClientPosAndOriTime());
    }

    m_bForceMovementDirection = pxData->ShouldForceMovementDirection();

    m_bIsTankCommander = pxData->GetIsTankCommander();
    m_bIsTruckDriver = pxData->GetIsTruckDriver();
    m_bIsTruckFrontPassenger = pxData->GetIsTruckFrontPassenger();
    m_bIsTruckTrooper1 = pxData->GetIsTruckTrooper1();
    m_bIsTruckTrooper2 = pxData->GetIsTruckTrooper2();
    m_bIsTruckTrooper3 = pxData->GetIsTruckTrooper3();
    m_bIsTruckTrooper4 = pxData->GetIsTruckTrooper4();
    m_bIsTruckTrooper5 = pxData->GetIsTruckTrooper5();
    m_bIsTruckTrooper6 = pxData->GetIsTruckTrooper6();
    m_bIsCarDriver = pxData->GetIsCarDriver();
    m_bIsCarFrontPassenger = pxData->GetIsCarFrontPassenger();
    m_bIsCarBackPassenger1 = pxData->GetIsCarBackPassenger1();
    m_bIsCarBackPassenger2 = pxData->GetIsCarBackPassenger2();

    if (IsAIActor()) {

        m_uCurrentAITarget = pxData->GetCurrentAITargetGuid();
        m_uCurrentAlertState = pxData->GetCurrentAlertState();
        m_bAwareOfPlayer1 = pxData->IsAwareOfPlayer1();
        m_bAwareOfPlayer2 = pxData->IsAwareOfPlayer2();


        float fVisionTimer = pxData->GetPlayerVisionTimer(1000);
        if (fVisionTimer == fMAX_VISION_TIMER) {



            fVisionTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
        }
        m_xAIVisionTimerInterp_P1.Update(fVisionTimer, fServerTime);


        fVisionTimer = pxData->GetPlayerVisionTimer(1001);
        if (fVisionTimer == fMAX_VISION_TIMER) {

            fVisionTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
        }
        m_xAIVisionTimerInterp_P2.Update(fVisionTimer, fServerTime);

    } else {



        m_bSoundMasked = pxData->ShouldMaskSounds();

        if (IsLocalPlayer()) {

            Sniper2_Actor_HUDHandler::EnableNoiseMeterSoundMasking(m_bSoundMasked);
            if (m_bSoundMasked) {

                if (m_iSoundMaskingShakeHandle == -1) {

                    m_iSoundMaskingShakeHandle = Asura_Shake_System::StartShake(0xC7C559DF, ASURA_GUID_UNREGISTERED);
                }

            } else {

                if (m_iSoundMaskingShakeHandle != -1) {

                    Asura_Shake_System::StopShakeByID(m_iSoundMaskingShakeHandle);
                    m_iSoundMaskingShakeHandle = -1;
                }
            }
        }
    }

    if (!m_bDeadBody && GetHealth() > 0.0f) {


        if (pxData->IsPlayer()) {

            if (!IsPlayer()) {

                MakePlayer();
            }

            if (!Sniper2_Game_Core::IsLocalPlayer(GetGuid()) || m_bPlayerOnGS2) {

                m_eGroundType = pxData->GetGroundType();
            }

        } else {

            if (!IsAIActor()) {

                MakeAI(ASURA_GUID_UNREGISTERED);
            }


            m_eGroundType = pxData->GetGroundType();

            SetMovementSpeed(pxData->GetMovementSpeed());


            if (pxData->IsCrouching()) {

                SetStance(SNIPER2_CROUCH, true);

            } else if (pxData->IsProne()) {

                SetStance(SNIPER2_PRONE, true);

            } else if (pxData->IsIncapacitated()) {

                SetStance(SNIPER2_INCAPACITATED, true);

            } else {

                SetStance(SNIPER2_STAND, true);
            }
        }

        HandleAnimSequenceData(pxData->GetAnimSequenceData());
        m_uForcedFidgetTemplateOverride = pxData->GetForcedFidgetOverride();


        if (m_pxInventorySystem == NULL) {

            InitialiseInventorySystem();
            InitialiseInstancePositionAndOrientation();


            if (m_pxInventorySystem->IsMaster()) {

                Sniper2_Inventory_Group *pxWeaponGroup = m_pxInventorySystem->GetGroup(0xD0CDC21C);

                if (pxWeaponGroup != NULL) {

                    pxWeaponGroup->SetCurrentItemToDefaultItem(true);
                }
            }
        }

        bool bIsServerAI = false;

        Sniper2_ServerEntity_Actor *pxServerActor = Sniper2_ServerEntity_Actor::FindEntity(GetGuid());

        if (pxServerActor != NULL) {

            if (!pxServerActor->IsPlayer()) {

                bIsServerAI = true;
            }
        }



        if (!Sniper2_Game_Core::IsLocalPlayer(GetGuid()) || m_bPlayerOnGS2) {

            m_bAtWindow = pxData->IsPlayerAtWindow();
            m_eStanceCoverTransitionPending = pxData->GetStanceCoverTransitionPending();
            SetCoverState(pxData->GetCoverState());

            if (!bIsServerAI && !Sniper2_Game_Core::IsLocalPlayer(GetGuid())) {

                Asura_Vector_3 xAimDirection = pxData->GetAimDirection();
                SetAimDirection(Asura_AVector3(xAimDirection), fServerTime);
            }

            Asura_Vector_3 xMovementDirection = pxData->GetMessageMovementDirection();
            SetMovementDirection(Asura_AVector3(xMovementDirection), fServerTime);

            if (IsPlayer()) {

                Sniper2_MovementSpeed eSpeed = pxData->GetMovementSpeed();
                if (m_bPlayerOnGS2) {

                    Sniper2_MovementSpeed eForceSpeed;
                    if (GetForcedMovementInput(xMovementDirection, eForceSpeed)) {

                        eSpeed = eForceSpeed;
                    }
                }
                SetMovementSpeed(eSpeed);

                if (pxData->IsCrouching()) {

                    SetStance(SNIPER2_CROUCH, false);

                } else if (pxData->IsProne()) {

                    SetStance(SNIPER2_PRONE, false);

                } else if (pxData->IsIncapacitated()) {

                    SetStance(SNIPER2_INCAPACITATED, false);

                } else {

                    SetStance(SNIPER2_STAND, false);
                }

                bool bWasFalling = IsFalling();
                SetFalling(pxData->IsFalling());
                if (IsFalling() && !bWasFalling) {

                    OnBeginFalling();

                } else if (!IsFalling() && bWasFalling) {

                    float fFallDist = GetCurrentPosition().y - m_fYPosAtFallStart;
                    OnBeginLanding(fFallDist);
                }
            }

            SetAiming(pxData->IsAiming());
            SetLookingThroughBins(pxData->IsLookingThroughBins());

            SetIdleForFidget(pxData->IsIdleForFidget());
        }


        if (m_pxDynamicObject != NULL && IsPlayer() && !IsLocalPlayer() && !IsDead()) {

            m_pxDynamicObject->SetIgnore(false);
        }


        if (pxData->IsIncapacitated()) {

            float fEstimatedTimeLeft = pxData->GetIncapacitationEndTime() - Asura_Timers::GetServerAbsoluteTime();
            if (Asura_Maths::Abs(fEstimatedTimeLeft - m_fIncapacitatedTimer) > dbg_fIncapTimerMaxError) {

                m_fIncapacitatedTimer = fEstimatedTimeLeft;
            }
        }
        if (pxData->IsBeingResuscitated()) {

            float fEstimatedTimeLeft = pxData->GetResuscitationEndTime() - Asura_Timers::GetServerAbsoluteTime();
            if (Asura_Maths::Abs(fEstimatedTimeLeft - m_fResuscitationTimer) > dbg_fIncapTimerMaxError) {

                m_fResuscitationTimer = fEstimatedTimeLeft;
            }

            m_bIsBeingResuscitated = pxData->IsBeingResuscitated();

        } else {

            m_fResuscitationTimer = 0.0f;
            m_bIsBeingResuscitated = false;
        }


        if (!IsLocalPlayer()) {

            SetResuscitating(pxData->IsResuscitating());
        }
    }
}
// match: 0x01558090
bool Sniper2_ClientEntity_Actor::IsAwareOfPlayer(unsigned int uPlayerGuid) const
{
    switch (uPlayerGuid) {

        case 1000:
        {
            return m_bAwareOfPlayer1;
        }
        case 1001:
        {
            return m_bAwareOfPlayer2;
        }
        default:
        {

            ASURA_ASSERT(false, "IsAwareOfPlayer: guid provided is not a player guid");
            return false;
        }
    }
}
// match: 0x01558190
void Sniper2_ClientEntity_Actor::MakePlayer(unsigned int uPlayerGuid)
{





    if (uPlayerGuid == m_uPlayerInfoGuid) {

        return;
    }


    const unsigned int uGuid = GetGuid();
    bool bLocalPlayer = Sniper2_Game_Core::IsLocalPlayer(uGuid);

    const Asura_Vector_3 &xPosition = GetCurrentPosition();
    Asura_Matrix_3x3 xOrientation = GetCurrentOrientation();
    if (bLocalPlayer && m_pxPosAndOriInterpolator != NULL) {

        m_pxPosAndOriInterpolator->GetCurrentOrientation(xOrientation);
    }


    m_bIsPlayer = true;
    m_bIsAIActor = false;

    m_uPlayerInfoGuid = uPlayerGuid;


    if (bLocalPlayer) {

        if (m_pxInventorySystem != NULL) {

            m_pxInventorySystem->SetAsMaster();



            Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = GetCurrentWeapon();
            if (pxCurrentWeapon != NULL) {

                pxCurrentWeapon->SetWeaponHolstered(false);
            }
        }

        if (m_bPlayerOnGS2 && Sniper2_Settings::GetIsServer()) {




            if (m_pxPhysicsObjectHandler != NULL) {

                delete m_pxPhysicsObjectHandler;
                m_pxPhysicsObjectHandler = NULL;
                m_pxDynamicObject = NULL;
            }

        } else {


            if (m_pxDynamicObject == NULL) {

                const Sniper2_Collision_Descriptor *pxCollDesc = GetDefaultCollisionDescriptor();
                if (pxCollDesc != NULL) {

                    const Asura_Collision_Object *pxCollObj = pxCollDesc->GetCollisionBox();
                    ASURA_ASSERT(pxCollObj, "No default collision object for actor, physics won't be set up");
                    if (pxCollObj != NULL) {

                        m_usFlagsToIgnore |= 0x800;
                        m_pxPhysicsObjectHandler = new Sniper2_Actor_PhysicsObjectHandler(GetGuid(), Sniper2_Actor_PhysicsObjectHandler::TYPE_PLAYER, *pxCollObj, Sniper2_Actor_PhysicsObjectHandler::GetActorCollisionProxy(GetClassification(), m_bIsPlayer), m_usFlagsToIgnore);
                        m_pxDynamicObject = m_pxPhysicsObjectHandler->GetPhysicsObject();
                        m_pxDynamicObject->SetGravityScale(2.0f);
                        m_pxDynamicObject->SetActorsDontPushMe(true);
                        m_pxDynamicObject->SetActorDontPushActors(true);
                        m_pxDynamicObject->TeleportTo(xPosition);
                        m_pxDynamicObject->SetOrientation(xOrientation, false);
                        m_pxPhysicsObjectHandler->SetOrientationPassedIntoPhysics(xOrientation);
                        m_pxDynamicObject->SetReportEnvironmentCollisions(true);

                        m_pxDynamicObject->SetCollisionGroups(2);
                        m_pxDynamicObject->SetCollisionGroupsToCollideWith(~24u);
                    }
                }

            } else {

                const Sniper2_Collision_Descriptor *pxCollDesc = GetDefaultCollisionDescriptor();
                if (pxCollDesc != NULL) {

                    m_usFlagsToIgnore |= 0x800;
                    const Asura_Collision_Object *pxCollObj = pxCollDesc->GetCollisionBox();
                    ASURA_ASSERT(pxCollObj, "No default collision object for actor, physics won't be set up");
                    if (pxCollObj != NULL) {

                        m_pxPhysicsObjectHandler->Reset(Sniper2_Actor_PhysicsObjectHandler::TYPE_PLAYER, *pxCollObj, Sniper2_Actor_PhysicsObjectHandler::GetActorCollisionProxy(GetClassification(), m_bIsPlayer), m_usFlagsToIgnore);
                    }
                    m_pxDynamicObject->SetFlagsOfPolysToIgnore(m_usFlagsToIgnore);
                    m_pxDynamicObject->SetGravityScale(2.0f);
                    m_pxDynamicObject->SetActorsDontPushMe(true);
                    m_pxDynamicObject->SetActorDontPushActors(true);
                    m_pxDynamicObject->TeleportTo(xPosition);
                    m_pxDynamicObject->SetOrientation(xOrientation, false);
                    m_pxPhysicsObjectHandler->SetOrientationPassedIntoPhysics(xOrientation);
                    m_pxDynamicObject->SetReportEnvironmentCollisions(true);

                    m_pxDynamicObject->SetCollisionGroups(2);
                    m_pxDynamicObject->SetCollisionGroupsToCollideWith(~24u);
                    m_pxDynamicObject->SetInvMass(1.0f / 80.0f);
                }
            }

            if (m_bPlayerOnGS2 && m_pxPhysicsObjectHandler != NULL) {

                m_pxPhysicsObjectHandler->EnableExternalControlPhysics(Sniper2_Actor_PhysicsObjectHandler::ECREQ_GAMESCENE);
            }
        }



        if (m_pxPosAndOriInterpolator != NULL) {

            delete m_pxPosAndOriInterpolator;

            m_pxPosAndOriInterpolator = new Asura_PosAndOriInterpolator;


            m_pxPosAndOriInterpolator->SetOwnerGuid(GetGuid());


            m_pxPosAndOriInterpolator->SetTimeLagType(Asura_Entity_Renderable::TimeLag_LocalPlayer);


            m_pxPosAndOriInterpolator->SetProcessNewDataIncrement(Asura_Physics_System::GetTimeStep() * 4.0f);
            m_pxPosAndOriInterpolator->SetTotalEntries(5);




            m_pxPosAndOriInterpolator->TeleportTo(xPosition, xOrientation);
        }


    } else {

        if (m_pxInventorySystem != NULL) {

            m_pxInventorySystem->SetAsSlave();
        }


        if (m_pxDynamicObject == NULL) {

            const Sniper2_Collision_Descriptor *pxCollDesc = GetDefaultCollisionDescriptor();
            if (pxCollDesc != NULL) {

                const Asura_Collision_Object *pxCollObj = pxCollDesc->GetCollisionBox();
                ASURA_ASSERT(pxCollObj, "No default collision object for actor, physics won't be set up");
                if (pxCollObj != NULL) {

                    m_usFlagsToIgnore |= 0x800;
                    m_pxPhysicsObjectHandler = new Sniper2_Actor_PhysicsObjectHandler(GetGuid(), Sniper2_Actor_PhysicsObjectHandler::TYPE_REMOTE_CLIENT, *pxCollObj, Sniper2_Actor_PhysicsObjectHandler::GetActorCollisionProxy(GetClassification(), m_bIsPlayer), m_usFlagsToIgnore);
                    m_pxDynamicObject = m_pxPhysicsObjectHandler->GetPhysicsObject();
                    m_pxDynamicObject->SetGravityScale(2.0f);
                    m_pxDynamicObject->SetActorsDontPushMe(true);
                    m_pxDynamicObject->SetActorDontPushActors(true);

                    m_pxDynamicObject->SetCollisionGroups(2);
                    m_pxDynamicObject->SetCollisionGroupsToCollideWith(~24u);
                    m_pxDynamicObject->SetInvMass(1.0f / 80.0f);
                }
            }

        } else {

            const Sniper2_Collision_Descriptor *pxCollDesc = GetDefaultCollisionDescriptor();
            if (pxCollDesc != NULL) {

                const Asura_Collision_Object *pxCollObj = pxCollDesc->GetCollisionBox();
                ASURA_ASSERT(pxCollObj, "No default collision object for actor, physics won't be set up");
                if (pxCollObj != NULL) {

                    m_usFlagsToIgnore |= 0x800;
                    m_pxPhysicsObjectHandler->Reset(Sniper2_Actor_PhysicsObjectHandler::TYPE_REMOTE_CLIENT, *pxCollObj, Sniper2_Actor_PhysicsObjectHandler::GetActorCollisionProxy(GetClassification(), m_bIsPlayer), m_usFlagsToIgnore);
                    m_pxDynamicObject->SetFlagsOfPolysToIgnore(m_usFlagsToIgnore);

                    m_pxDynamicObject->SetCollisionGroups(2);
                    m_pxDynamicObject->SetCollisionGroupsToCollideWith(~24u);
                }
            }
        }



        if (m_pxPosAndOriInterpolator != NULL) {

            delete m_pxPosAndOriInterpolator;

            m_pxPosAndOriInterpolator = new Asura_PosAndOriInterpolator;


            m_pxPosAndOriInterpolator->SetOwnerGuid(GetGuid());

            m_pxPosAndOriInterpolator->SetUseCubicSplineInterpolation(true);
            m_pxPosAndOriInterpolator->SetTotalEntries(3);
            m_pxPosAndOriInterpolator->TeleportTo(xPosition, xOrientation);
        }
    }



    InitFromBlueprint();


    if (m_pxDynamicObject != NULL) {

        m_pxDynamicObject->SetPosition(xPosition);
        m_pxDynamicObject->SetOrientation(xOrientation, false);

    } else {



        ASURA_ASSERT(m_bPlayerOnGS2, "Dynamic object not created when trying to make actor into a player.");
    }


    m_bIsPlayer = true;
    m_bIsAIActor = false;

    m_uPlayerInfoGuid = uPlayerGuid;

    if (bLocalPlayer) {

        if (m_pxHUDHandler == NULL) {

            m_pxHUDHandler = new Sniper2_Actor_HUDHandler(*this);
        }

        if (m_pxMoveTestsHandler == NULL) {

            m_pxMoveTestsHandler = new Sniper2_Actor_MoveTestsHandler(this);
        }

        if (m_pxHeartRateHandler == NULL) {

            m_pxHeartRateHandler = new Sniper2_Actor_HeartRateHandler(*this);
        }

        Asura_Audio_System::SetGUIDToIgnoreForOcclusion(GetGuid(), 0);
    }





}
// match: 0x015594A0
void Sniper2_ClientEntity_Actor::MakePlayer()
{
    Asura_Hashed_List_It<Sniper2_ClientEntity_PlayerInfo> xIterator(Sniper2_ClientEntity_PlayerInfo::GetList(), true);
    while (!xIterator.Done()) {

        Sniper2_ClientEntity_PlayerInfo *pxCurrent = xIterator.GetCurrent();
        if (pxCurrent->GetPuppetGuid() == GetGuid()) {

            MakePlayer(pxCurrent->GetGuid());
            return;
        }
        xIterator.Next();
    }
}
// match: 0x015595E0
void Sniper2_ClientEntity_Actor::MakeAI(unsigned int uPlayerInfoGuid)
{




    if (uPlayerInfoGuid != ASURA_GUID_UNREGISTERED) {

        if (uPlayerInfoGuid == m_uPlayerInfoGuid) {

            return;
        }
    }

    m_uPlayerInfoGuid = uPlayerInfoGuid;








    if (m_pxHUDHandler != NULL) {

        delete m_pxHUDHandler;
        m_pxHUDHandler = NULL;
    }

    if (Sniper2_Settings::GetIsServer()) {


        if (m_pxPhysicsObjectHandler != NULL) {

            delete m_pxPhysicsObjectHandler;
            m_pxPhysicsObjectHandler = NULL;
            m_pxDynamicObject = NULL;
        }

    } else {


        if (m_pxDynamicObject == NULL) {

            const Sniper2_Collision_Descriptor *pxCollDesc = GetDefaultCollisionDescriptor();
            if (pxCollDesc != NULL) {

                const Asura_Collision_Object *pxCollObj = pxCollDesc->GetCollisionBox();
                ASURA_ASSERT(pxCollObj, "No default collision object for actor, physics won't be set up");
                if (pxCollObj != NULL) {

                    m_usFlagsToIgnore &= ~0x800;
                    m_pxPhysicsObjectHandler = new Sniper2_Actor_PhysicsObjectHandler(GetGuid(), Sniper2_Actor_PhysicsObjectHandler::TYPE_REMOTE_CLIENT, *pxCollObj, Sniper2_Actor_PhysicsObjectHandler::GetActorCollisionProxy(GetClassification(), false), m_usFlagsToIgnore);
                    m_pxDynamicObject = m_pxPhysicsObjectHandler->GetPhysicsObject();

                    m_pxDynamicObject->SetCollisionGroups(2);
                    m_pxDynamicObject->SetCollisionGroupsToCollideWith(~24u);
                    m_pxDynamicObject->SetInvMass(1.0f / 80.0f);
                }
            }

        } else {

            const Sniper2_Collision_Descriptor *pxCollDesc = GetDefaultCollisionDescriptor();
            if (pxCollDesc != NULL) {

                const Asura_Collision_Object *pxCollObj = pxCollDesc->GetCollisionBox();
                ASURA_ASSERT(pxCollObj, "No default collision object for actor, physics won't be set up");
                if (pxCollObj != NULL) {

                    m_usFlagsToIgnore &= ~0x800;
                    m_pxPhysicsObjectHandler->Reset(Sniper2_Actor_PhysicsObjectHandler::TYPE_REMOTE_CLIENT, *pxCollObj, Sniper2_Actor_PhysicsObjectHandler::GetActorCollisionProxy(GetClassification(), false), m_usFlagsToIgnore);

                    m_pxDynamicObject->SetCollisionGroups(2);
                    m_pxDynamicObject->SetCollisionGroupsToCollideWith(~24u);
                }
            }
        }
    }



    const Asura_Vector_3 &xPosition = GetCurrentPosition();
    const Asura_Matrix_3x3 &xOrientation = GetCurrentOrientation();

    if (m_pxPosAndOriInterpolator != NULL) {

        delete m_pxPosAndOriInterpolator;
    }

    m_pxPosAndOriInterpolator = new Asura_PosAndOriInterpolator;


    m_pxPosAndOriInterpolator->SetOwnerGuid(GetGuid());


    m_pxPosAndOriInterpolator->SetUseCubicSplineInterpolation(true);

    if (!Asura_Network::IsServer()) {

        m_pxPosAndOriInterpolator->SetTotalEntries(3);
    }

    m_pxPosAndOriInterpolator->TeleportTo(xPosition, xOrientation);





    m_bIsPlayer = false;
    m_bIsAIActor = true;




}
// match: 0x01559CD0
void Sniper2_ClientEntity_Actor::DisconnectPlayer()
{




    m_uPlayerInfoGuid = ASURA_GUID_UNREGISTERED;

    if (!IsUpdateable() && IsEntityActive()) {

        Asura_Entity_Client::AddToUpdateableClientList(this);
    }





}


// match: 0x01559DB0
// Sniper2_ClientEntity_Actor::MakeRagdoll
bool Sniper2_ClientEntity_Actor::MakeRagdoll(const Asura_Vector_3 &xImpactStrength, const Asura_Vector_3 &xImpactPosition, const Asura_Vector_3 *pxRagdollPosOverride, const Asura_Matrix_3x3 *pxRagdollOriOverride)
{
    bool bOK = false;
    if (Sniper2_Settings::IsSinglePlayer() && Sniper2_Game_Core::IsLocalPlayer(GetGuid())) {


        bOK = true;
    }







    if (IsMoveInProgress() && m_eCarryState == SNIPER2_NUM_CARRY_STATES && !IsBeingStealthKilled()) {

        m_pxMovementSystem->AbortCurrentMove(true, true);
    }

    if (m_pxAnimationHandler != NULL && IsInitialised()) {

        Sniper2_Vertebrate_AnimationHandler *pxVertebrateAnimHandler = static_cast<Sniper2_Vertebrate_AnimationHandler *>(m_pxAnimationHandler);
        if (!pxVertebrateAnimHandler->IsRagdoll()) {

            if (GetAnimSequenceHandler() != NULL) {

                Axon_Gamescene_AnimSequenceData xSequenceData;
                xSequenceData.m_uAnimTemplateSequenceID = 0xFFFFFFFF;
                xSequenceData.SetInvalid();
                HandleAnimSequenceData(xSequenceData);
            }


            const Asura_Vector_3 &xPos = pxRagdollPosOverride != NULL ? *pxRagdollPosOverride : GetCurrentPosition();
            const Asura_Matrix_3x3 &xOri = pxRagdollOriOverride != NULL ? *pxRagdollOriOverride : GetCurrentOrientation();
            if (pxVertebrateAnimHandler->MakeRagdoll(xPos, xOri, Asura_Maths::ZeroVector3, Asura_Maths::ZeroVector3)) {


                s_xRagdolledList.AddToList(this, true);
                bOK = true;

                if (m_pxDynamicObject != NULL) {

                    m_pxDynamicObject->SetIgnore(true);
                }

                if (GetRagdollWrapper() != NULL) {

                    Asura_Physics_Ragdoll *pxRagdoll = GetRagdollWrapper()->GetPhysicsRagdollPointer();
                    if (pxRagdoll != NULL) {

                        pxRagdoll->ApplyImpulseToNearestObject(xImpactPosition, xImpactStrength * (1.0f - s_fRagdollInitialImpulseModifier));
                        pxRagdoll->ApplyImpulseToAll(xImpactStrength * s_fRagdollInitialImpulseModifier, false);
                    }
                }

                Asura_Animation *pxAnim = m_pxAnimationHandler->GetAnimation();
                if (pxAnim != NULL && m_eCarryState != SNIPER2_CARRY_DROPPED && !IsBeingStealthKilled()) {

                    Asura_AnimationController_Group &xRootGroup = pxAnim->GetRootControllerGroup();
                    xRootGroup.DestroyAllChildControllers();
                }


                m_bBulletCamDeathAnimPlaying = false;

                if (m_bDroppedWeapon) {

                    DetachItemsAndShutdownInventory();
                }
            }

        } else {

            ASURA_ASSERT(false, "Calling MakeRagdoll on an actor who is already a ragdoll.");
            bOK = true;
        }
    }

    return bOK;
}
// match: 0x0155A3D0
// Sniper2_ClientEntity_Actor::MakeRagdollForStartDead
void Sniper2_ClientEntity_Actor::MakeRagdollForStartDead()
{
    if (m_bDeadBody || GetHealth() == 0.0f) {

        if (m_pxAnimationHandler != NULL && !m_pxAnimationHandler->IsRagdoll()) {

            Asura_Entity_Client::RemoveFromUpdateableClientList(this);
            MakeRagdoll(Asura_Maths::ZeroVector3, Asura_Maths::ZeroVector3, NULL, NULL);
        }
    }
}
// match: 0x0155A530
void Sniper2_ClientEntity_Actor::DestroyRagdollForStartDead()
{
    if (m_bDeadBody || GetHealth() == 0.0f) {

        if (m_pxAnimationHandler != NULL) {

            static_cast<Sniper2_Vertebrate_AnimationHandler *>(m_pxAnimationHandler)->DestroyRagdoll(true);
        }
    }
}
// match: 0x0155A5F0
bool Sniper2_ClientEntity_Actor::IsRagDollAsleep() const
{
    return m_pxAnimationHandler != NULL ? static_cast<const Sniper2_Vertebrate_AnimationHandler *>(m_pxAnimationHandler)->IsRagDollAsleep() : false;
}
// match: 0x0155A670
void Sniper2_ClientEntity_Actor::SetRagDollAsleep() const
{
    if (m_pxAnimationHandler != NULL) { static_cast<const Sniper2_Vertebrate_AnimationHandler *>(m_pxAnimationHandler)->SetRagDollAsleep(); }
}
// match: 0x0155A6D0
void Sniper2_ClientEntity_Actor::WakeUpRagDoll() const
{
    if (m_pxAnimationHandler != NULL) { static_cast<const Sniper2_Vertebrate_AnimationHandler *>(m_pxAnimationHandler)->WakeUpRagDoll(); }
}


// match: 0x0155A730
// Sniper2_ClientEntity_Actor::UnmakeRagdoll
void Sniper2_ClientEntity_Actor::UnmakeRagdoll(const Asura_AnimationFromPose_RootPosAndOriFunctor *pxRagdollPosAndOriFunctor)
{
    s_xRagdolledList.RemoveFromListIfPresent(this);
    if (IsRagdoll()) {

        Asura_Animation *pxAnim = GetAnimation();
        if (pxAnim != NULL) {

            Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend(1.0f);
            const unsigned int uFlags = 9;
            Asura_Vector_3 xPos = GetCurrentPosition();
            Asura_Quat xQuat(GetCurrentOrientation());
            Asura_AnimationController *pxPostRagdollPose;

            if (pxRagdollPosAndOriFunctor != NULL) {




                pxPostRagdollPose = pxAnim->CreateControllerAnimationFromCurrentPose(0xA7F301D4, uFlags, 0x10000000, pxBlend, &xPos, &xQuat, pxRagdollPosAndOriFunctor, NULL);

            } else {

                Asura_AnimationFromPose_RootPosAndOriFunctor_ActorRagdollToFloor xDefaultPosAndOriFunctor;




                pxPostRagdollPose = pxAnim->CreateControllerAnimationFromCurrentPose(0xA7F301D4, uFlags, 0x10000000, pxBlend, &xPos, &xQuat, &xDefaultPosAndOriFunctor, NULL);
            }

            if (pxPostRagdollPose == NULL) {

                delete pxBlend;
            }

            Asura_AnimationController_Group &xRootGroup = pxAnim->GetRootControllerGroup();
            xRootGroup.Activate();

            if (m_pxAnimationHandler != NULL) {

                static_cast<Sniper2_Vertebrate_AnimationHandler *>(m_pxAnimationHandler)->DestroyRagdoll(false);
            }
            m_bIsRagdoll = false;

            Asura_Matrix_3x3 xOri;
            xQuat.ToMatrix(xOri);
            TeleportTo(xPos, xOri);
        }
    }
}
// match: 0x0155ABE0
bool Sniper2_ClientEntity_Actor::IsRagdoll() const
{







    if (!m_bIsRagdoll) {

        if (m_pxAnimationHandler != NULL) {

            m_bIsRagdoll = m_pxAnimationHandler->IsRagdoll();
        }
    }

    return m_bIsRagdoll;
}
// match: 0x0155AC80
void Sniper2_ClientEntity_Actor::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    PARENT::TeleportTo(xPosition, xOrientation);

    if (m_pxPhysicsObjectHandler != NULL) {

        m_pxPhysicsObjectHandler->ResetUsingWorldSpaceOrientation(xOrientation);
    }


    if (GetInputHandler() != NULL && !IsDead()) {

        GetInputHandler()->Reset();
    }

    if (m_pxAnimationHandler != NULL) {

        static_cast<Sniper2_Vertebrate_AnimationHandler *>(m_pxAnimationHandler)->ResetMovementParametrics();
    }

    m_fYPosAtFallStart = xPosition.y;
    m_fTimeFalling = 0.0f;
    m_bIsFalling = false;

    m_uNextVelocitySmoothSample = 2;
}
// match: 0x0155AEA0
bool Sniper2_ClientEntity_Actor::DoesntUpdateRemotePositionWhenDeadAndIsDead() const
{
    if (Sniper2_Settings::IsMultiPlayer() && IsDead() && IsPlayer() && !IsLocalPlayer()) {

        return true;

    } else {

        return false;
    }
}
// match: 0x0155AF70
void Sniper2_ClientEntity_Actor::GetAimDirection(Asura_AVector3 &xAimDir) const
{
    const Sniper2_Animation_BodyRig *pxBodyRig = m_pxAnimationHandler != NULL ? m_pxAnimationHandler->GetBodyRig() : NULL;
    if (pxBodyRig != NULL) {

        pxBodyRig->GetAimDirection(xAimDir);

    } else {

        xAimDir = m_xAimDirection;
    }
}


static float dbg_fPosAndOriInterpolationRestartRate = 0.5f / (Asura_Physics_System::GetTimeStep() * 6.0f); // data: 0x01E64378
// match: 0x0155B020
void Sniper2_ClientEntity_Actor::UpdateInterpolator()
{


    bool bMovePosDirect = IsMoveInProgress() && GetMovementSystem()->GetCurrentMove()->GetPositionUsage() == Asura_Move::POSITION_SET_DIRECTLY;

    if (m_pxPosAndOriInterpolator != NULL && m_pxPhysicsObjectHandler != NULL && !m_bPlayerOnGS2) {

        if (!bMovePosDirect) {


            const float fNewDataIncrement = m_fPlayerRestartPosAndOriInterpolationScale * 6.0f * Asura_Physics_System::GetTimeStep();
            m_pxPosAndOriInterpolator->SetProcessNewDataIncrement(fNewDataIncrement);
        }

        m_pxPhysicsObjectHandler->UpdateInterpolator(*m_pxPosAndOriInterpolator, m_fPlayerRestartPosAndOriInterpolationScale == 0.0f);
    }

    if (bMovePosDirect) {

        m_fPlayerRestartPosAndOriInterpolationScale = 0.0f;

    } else if (m_fPlayerRestartPosAndOriInterpolationScale < 1.0f) {

        m_fPlayerRestartPosAndOriInterpolationScale += Asura_Timers::GetGameTimeSlice() * dbg_fPosAndOriInterpolationRestartRate;
        m_fPlayerRestartPosAndOriInterpolationScale = Asura_Maths::Min<float>(1.0f, m_fPlayerRestartPosAndOriInterpolationScale);
    }

}
// match: 0x0155B300
void Sniper2_ClientEntity_Actor::SetAimDirection(const Asura_AVector3 &xAimDir, const float fServerTime)
{
    Sniper2_Animation_BodyRig *pxBodyRig = m_pxAnimationHandler != NULL ? m_pxAnimationHandler->GetBodyRig() : NULL;
    if (pxBodyRig != NULL) {

        pxBodyRig->SetAimDirection(xAimDir, fServerTime);

    } else {

        m_xAimDirection = xAimDir;
    }
}
// match: 0x0155B3C0
void Sniper2_ClientEntity_Actor::GetLookDirection(Asura_Vector_3 &xDir) const
{
    if (m_pxActorCamera != NULL) {

        xDir = m_pxActorCamera->GetCameraDirection();

    } else {

        Asura_AVector3 xAimDir;
        GetAimDirection(xAimDir);
        xDir = Asura_Vector_3(xAimDir);
    }
}
// match: 0x0155B500
void Sniper2_ClientEntity_Actor::SetLookDirection(const Asura_Vector_3 &xDir, const float fServerTime)
{
    if (m_pxActorCamera != NULL) {

        m_pxActorCamera->SetCameraDirection(xDir);

    } else {

        Asura_AVector3 xAimDir(xDir);
        SetAimDirection(xAimDir, fServerTime);
    }
}
// match: 0x0155B5F0
void Sniper2_ClientEntity_Actor::SetRagdollWakeOnContact(bool bWake)
{
    const Asura_Ragdoll_Wrapper *pxRagdollWrapper = GetRagdollWrapper();
    if (pxRagdollWrapper != NULL) {

        pxRagdollWrapper->GetPhysicsRagdollPointer()->SetWakeOnContact(bWake);
    }
}


// match: 0x0155B6D0
// Sniper2_ClientEntity_Actor::RegisterControlledByBulletCam
void Sniper2_ClientEntity_Actor::RegisterControlledByBulletCam(const Asura_Vector_3 &xPredictedPosition, const Asura_Matrix_3x3 &xPredictedOrientation, const bool bFatalHit, const bool bFirer, const bool bIndirectRegistration)
{

    PARENT::RegisterControlledByBulletCam(xPredictedPosition, xPredictedOrientation, bFatalHit, bFirer, bIndirectRegistration);

    m_bBulletCamAnimUpdateAllowed = false;
    m_bBulletCamAllowNormalDeathAnim = false;

    if (!bFirer) {


        if (bFatalHit && IsMoveInProgress()) {

            if (m_pxGS2SequenceHandler != NULL) {


                m_pxGS2SequenceHandler->SetDestroyAnimsWhenFinished(false);
            }
            GetMovementSystem()->AbortCurrentMove(true, false);
        }


        if (GetParentGuid() != ASURA_GUID_UNREGISTERED && GetParentAttachment() != NULL) {


            Sniper2_ClientEntity_Vehicle *pxParentVehicle = Sniper2_ClientEntity_Vehicle::FindEntity(GetParentGuid());
            if (pxParentVehicle != NULL) {

                Asura_Vector_3 xVehiclePos = pxParentVehicle->GetCurrentPosition();
                Asura_Matrix_3x3 xVehicleOri = pxParentVehicle->GetCurrentOrientation();


                const Asura_AnimationAttachment *pxAttachment = GetParentAttachment();
                const Asura_Animation *pxParentAnim = pxAttachment->GetParentAnimation();
                if (pxParentAnim != NULL) {


                    const Asura_Hierarchy_Skin *pxSkin = pxParentAnim->GetSkin(pxAttachment->GetMarkerPointSkinIndex());


                    unsigned int uMarkerHash = pxSkin != NULL ? pxSkin->GetMarkerPointHashID(pxAttachment->GetMarkerPointIndex()) : 0;
                    if (uMarkerHash != 0) {

                        Asura_Vector_3 xRelativePos;
                        Asura_Matrix_3x3 xRelativeOri;

                        if (pxParentVehicle->GetMarkerLocationFromHash(uMarkerHash, &xRelativePos, &xRelativeOri, false, -1, true)) {

                            xVehicleOri = xRelativeOri;
                            xVehicleOri.Transpose();
                            xVehicleOri = xPredictedOrientation * xVehicleOri;

                            xVehiclePos = xPredictedPosition - xRelativePos * xVehicleOri;
                        }
                    }
                }


                pxParentVehicle->RegisterControlledByBulletCam(xVehiclePos, xVehicleOri, false, false, true);
            }
        }

        Asura_AVector3 xAimBackup;
        GetAimDirection(xAimBackup);
        TeleportTo(xPredictedPosition, xPredictedOrientation);
        Sniper2_Animation_BodyRig *pxBodyRig = m_pxAnimationHandler != NULL ? m_pxAnimationHandler->GetBodyRig() : NULL;
        if (pxBodyRig != NULL) {

            pxBodyRig->ResetAimDirection(xAimBackup);
        }


        Asura_Animation *pxAnimation = GetAnimation();
        if (pxAnimation != NULL && pxAnimation->GetRootControllerGroup().GetFrameNumberStamp() != Asura_Timers::GetFrameNumber()) {

            pxAnimation->Update(0.0f, true);
        }
    }
}
// match: 0x0155BD80
void Sniper2_ClientEntity_Actor::UnregisterControlledByBulletCam()
{
    PARENT::UnregisterControlledByBulletCam();

    m_bBulletCamAnimUpdateAllowed = false;
    m_bBulletCamAllowNormalDeathAnim = false;

    m_bSuppressDamageEffectMessages = false;

    if (GetParentGuid() != ASURA_GUID_UNREGISTERED) {



        Sniper2_ClientEntity_Vehicle *pxParentVehicle = Sniper2_ClientEntity_Vehicle::FindEntity(GetParentGuid());
        if (pxParentVehicle != NULL) {

            pxParentVehicle->UnregisterControlledByBulletCam();
        }
    }

    if (m_bBulletCamDeathAnimPlaying && !IsRagdoll() && !IsDeathAnimPlaying()) {

        static_cast<Sniper2_Vertebrate_AnimationHandler *>(m_pxAnimationHandler)->AddHandsPose(GetDeathHandPose(false), GetDeathHandPose(true), true);
        MakeRagdoll(m_xImpactStrengthForRagdoll, m_xImpactPosForRagdoll, NULL, NULL);
        m_xImpactStrengthForRagdoll.Zero();
        m_xImpactPosForRagdoll.Zero();
    }

    if (m_uGS2AttachID != 0) {

        GetAttachmentManager()->DestroyAttachment(m_uGS2AttachID);
    }
}
// match: 0x0155BFC0
bool Sniper2_ClientEntity_Actor::UnlinkFromParent(float fServerTime)
{


    unsigned int uParentGuid = GetParentGuid();

    bool bSuccess = Asura_ClientEntity_PhysicalObject::UnlinkFromParent(fServerTime);
    if (bSuccess && m_bControlledByBulletCam) {

        Sniper2_ClientEntity_Vehicle *pxParentVehicle = Sniper2_ClientEntity_Vehicle::FindEntity(uParentGuid);
        if (pxParentVehicle != NULL) {

            pxParentVehicle->UnregisterControlledByBulletCam();
        }
    }

    return bSuccess;
}
// match: 0x0155C0C0
void Sniper2_ClientEntity_Actor::ApplyBoneDamage(const int iBoneID, const unsigned int uAttackerGuid)
{

    if (m_pxAnimationHandler != NULL) {

        Asura_Animation *pxAnimation = m_pxAnimationHandler->GetAnimation();


        if (pxAnimation != NULL && iBoneID != -1) {

            m_pxAnimationHandler->SetDamaged(true);


            if (false) { // RULE-EXCEPTION: R17, target emits xor eax,eax and je around this block


                Sniper2_ClientProjectile_GenericProjectile *pxProjectile = Sniper2_ClientProjectile_GenericProjectile::FindEntity(uAttackerGuid);
                if (pxProjectile != NULL) {


                    Asura_Vector_3 xProjectilePos = pxProjectile->GetCurrentPosition();
                    const Sniper2_GenericProjectileData *pxData = pxProjectile->GetProjectileData();
                    float fRadius = pxData->GetRadialFarRange();


                    Asura_Matrix_3x3 xPlayerOri = GetCurrentOrientation();
                    xPlayerOri.Transpose();

                    Asura_Vector_3 xProjectilePosFromActor = xProjectilePos - GetCurrentPosition();
                    Asura_Vector_3 xProjectilePosActorBodySpace = xProjectilePosFromActor * xPlayerOri;

                    for (int i = 0; i < pxAnimation->GetSkin(0)->NumberOfBones; ++i) {


                        const Asura_Bounding_Box *pxBB = pxAnimation->GetBoneBB(i);
                        if (pxBB != NULL && pxBB->IntersectsSphere(xProjectilePosActorBodySpace, fRadius)) {

                            pxAnimation->SetBoneDamageMapValue(i, 1.0f);
                        }
                    }
                }

            } else {

                pxAnimation->SetBoneDamageMapValue(iBoneID, 100.0f);
            }
        }
    }

}
// match: 0x0155C560
// Sniper2_ClientEntity_Actor::AcquirePhysicsHandler
void Sniper2_ClientEntity_Actor::AcquirePhysicsHandler(Sniper2_Actor_PhysicsObjectHandler *&pxPhysicsHandler, Asura_Physics_Object *&pxPhysicsObject)
{
    pxPhysicsHandler = m_pxPhysicsObjectHandler;
    pxPhysicsObject = m_pxDynamicObject;

    m_pxPhysicsObjectHandler = NULL;
    m_pxDynamicObject = NULL;

    SetPlayerOnGS2(true);
}
// match: 0x0155C5F0
// Sniper2_ClientEntity_Actor::ReturnPhysicsHandler
void Sniper2_ClientEntity_Actor::ReturnPhysicsHandler(Sniper2_Actor_PhysicsObjectHandler *&pxPhysicsHandler, Asura_Physics_Object *&pxPhysicsObject)
{
    SetPlayerOnGS2(false);

    m_pxPhysicsObjectHandler = pxPhysicsHandler;
    m_pxDynamicObject = pxPhysicsObject;

    pxPhysicsHandler = NULL;
    pxPhysicsObject = NULL;
}
// match: 0x0155C680
void Sniper2_ClientEntity_Actor::SetEmergencyIgnorePhysicsHandle(int xHandle)
{
    if (m_pxDynamicObject != NULL) {

        m_pxDynamicObject->SetHandleToIgnore(xHandle);
    }
    m_xEmergencyIgnorePhysHandle = xHandle;
}

static float dbg_fConstrainedMovementMaxCorrectionSpeed = 0.3f; // data: 0x01A34AE8
static float dbg_fConstrainedMovementMaxCorrectionSpeedSquared = dbg_fConstrainedMovementMaxCorrectionSpeed * dbg_fConstrainedMovementMaxCorrectionSpeed; // data: 0x01E6437C
static float dbg_fGravitySlideCompensation = -0.125f; // data: 0x01A34AEC
// match: 0x0155C700
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_ClientEntity_Actor::UpdateMovement() {

    if (GetParentGuid() != ASURA_GUID_UNREGISTERED) {

        return;
    }


    if (IsRagdoll()) {

        return;
    }


    if (IsLocalPlayer() && !m_bPlayerOnGS2) {

        ASURA_ASSERT(m_pxPhysicsObjectHandler, "Local player needs a physics object handler.");
        if (m_pxPhysicsObjectHandler == NULL) { return; }

        const float fTimeStep = Asura_Timers::GetGameTimeSlice();

        const Asura_Move *pxCurrentMove = m_pxMovementSystem != NULL ? m_pxMovementSystem->GetCurrentMove() : NULL;

        Asura_Vector_3 xVelocity_3 = Asura_Maths::ZeroVector3;


        const bool bWasFalling = IsFalling();
        UpdateFalling(pxCurrentMove);
        const bool bIsFalling = IsFalling();
        if (bIsFalling && !bWasFalling) {


            OnBeginFalling();

        } else if (bWasFalling && !bIsFalling) {


            OnEndFalling();
        }


        if (pxCurrentMove == NULL || pxCurrentMove->GetPositionUsage() == Asura_Move::POSITION_NOT_USED) {

            Asura_Quat xWSCharacterOrient(GetCurrentOrientation());
            if (pxCurrentMove != NULL && pxCurrentMove->GetOrientationUsage() == Asura_Move::ORIENTATION_SET_DIRECTLY) {

                m_pxMovementSystem->GetCurrentMoveOrientation(xWSCharacterOrient);

            } else if ((!IsInCover(false) || IsEmergedFromCover()) && !IsIncapacitated() && !IsMounted()) {

                xWSCharacterOrient = UpdateOrientation();
            }

            Asura_Quat xLSCharacterOrient;
            Asura_AVector3 xWSCharacterVelocity;


            GetVelocityFromAnimation(xVelocity_3);

            if ((pxCurrentMove != NULL && pxCurrentMove->GetHash() == Sniper2_Move_MovementStateTransition::GetStaticHash()) || (pxCurrentMove == NULL && IsEmergedTop())) {

                float fSpeed = xVelocity_3.Magnitude();
                Sniper2_MovementSpeed eJunk = SNIPER2_MOVESPEED_IDLE;
                GetForcedMovementInput(xVelocity_3, eJunk);
                xVelocity_3 *= fSpeed;
                xWSCharacterVelocity = Asura_AVector3(xVelocity_3);

            } else {

                Asura_AVector3 xOSVelocity(xVelocity_3);
                xWSCharacterVelocity = xWSCharacterOrient.RotateVector(xOSVelocity);
            }


            if (IsInCover(false) && !IsEmergedTop() && xWSCharacterVelocity.Magnitude() != 0.0f && GetMovementSpeed() > SNIPER2_MOVESPEED_IDLE) {

                xWSCharacterVelocity += Asura_AVector3(GetCurrentOrientation().GetColumn2() * dbg_fGravitySlideCompensation);
            }

            m_pxPhysicsObjectHandler->CalculateMovementUsingOrientationAndLinVelocity(fTimeStep, xWSCharacterOrient, xWSCharacterVelocity, true);

        } else {

            const bool bGravityUsed = !pxCurrentMove->IsGravityIgnored();

            Asura_Quat xWSCharacterOrient;


            if (pxCurrentMove->GetOrientationUsage() == Asura_Move::ORIENTATION_SET_DIRECTLY) {

                m_pxMovementSystem->GetCurrentMoveOrientation(xWSCharacterOrient);

            } else {

                xWSCharacterOrient.FromMatrix(GetCurrentOrientation());
            }


            if (pxCurrentMove->GetPositionUsage() == Asura_Move::POSITION_SET_FROM_VELOCITY) {

                Asura_AVector3 xAVelocity;
                m_pxMovementSystem->GetCurrentMoveVelocity(xAVelocity);
                m_pxPhysicsObjectHandler->CalculateMovementUsingOrientationAndLinVelocity(fTimeStep, xWSCharacterOrient, xAVelocity, bGravityUsed);

            } else {

                Asura_AVector3 xPosition;
                m_pxMovementSystem->GetCurrentMovePosition(xPosition);
                m_pxPhysicsObjectHandler->CalculateMovementUsingOrientationAndPosition(fTimeStep, xWSCharacterOrient, xPosition, bGravityUsed);
            }
        }
    }

    else if (m_pxPosAndOriInterpolator != NULL) {



        const Asura_Move *pxCurrentMove = m_pxMovementSystem != NULL ? m_pxMovementSystem->GetCurrentMove() : NULL;
        Asura_Move::PositionUsage ePosUsage = pxCurrentMove != NULL ? pxCurrentMove->GetPositionUsage() : Asura_Move::POSITION_NOT_USED;
        Asura_Move::OrientationUsage eOriUsage = pxCurrentMove != NULL ? pxCurrentMove->GetOrientationUsage() : Asura_Move::ORIENTATION_NOT_USED;


        if (ePosUsage == Asura_Move::POSITION_SET_DIRECTLY) {

            Asura_Matrix_3x3 xMoveOrientationMatrix;
            if (eOriUsage == Asura_Move::ORIENTATION_SET_DIRECTLY) {

                Asura_Quat xMoveOrientation;
                m_pxMovementSystem->GetCurrentMoveOrientation(xMoveOrientation);
                xMoveOrientation.ToMatrix(xMoveOrientationMatrix);

            } else {


                xMoveOrientationMatrix = GetCurrentOrientation();
            }

            Asura_Vector_3 xMovePosition;

            m_pxMovementSystem->GetCurrentMovePosition(xMovePosition);


            m_pxPosAndOriInterpolator->TeleportTo(xMovePosition, xMoveOrientationMatrix);
        }

        if (m_pxPhysicsObjectHandler != NULL) {


            m_pxPhysicsObjectHandler->UpdateFromInterpolator(*m_pxPosAndOriInterpolator);
        }
    }


    if (IsLocalPlayer()) {

        if (GetMovementSpeed() == SNIPER2_MOVESPEED_FAST) {

            if (m_iSprintingShakeHandle == -1) {

                m_iSprintingShakeHandle = Asura_Shake_System::StartShake(0x9C71138F, GetGuid());
            }

        } else {

            if (m_iSprintingShakeHandle != -1) {

                Asura_Shake_System::StopShakeByID(m_iSprintingShakeHandle);
                m_iSprintingShakeHandle = -1;
            }
        }
    }
}
// match: 0x0155D470
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_ClientEntity_Actor::UpdateAimDirection() {
    Asura_AVector3 xAimDir;
    Asura_Euler_3 xFlatEuler(0.0f, GetCurrentOrientation().Heading(), 0.0f);

    if (IsMounted()) {

        Sniper2_ClientEntity_Turret *pxTurret = Sniper2_ClientEntity_Turret::FindEntity(GetOccupiedTurretGuid());
        if (pxTurret != NULL) {

            xFlatEuler = Asura_Euler_3(0.0f, pxTurret->GetCurrentOrientation().Heading(), 0.0f);
        }
    }
    Asura_Matrix_3x3 xUAClientOri;
    xFlatEuler.ToMatrix(xUAClientOri);
    Asura_AMatrix3x3 xClientOri(xUAClientOri);
    GetAimDirection(xAimDir);

    switch (GetAimDirectionUsage()) {

        case AIM_DIRECTION_RESET:
        {
            Asura_Quat xRot;
            Asura_AVector3 xAxis;
            Asura_AVector3 xFwd = xClientOri.GetColumn2();

            if (m_bGotOldFwdForAimDirReset) {

                xRot.RotationFromAToB(m_xOldFwdForAimDirReset, xFwd);
                xAimDir = xRot.RotateVector(xAimDir);
            }
            m_xOldFwdForAimDirReset = xFwd;
            m_bGotOldFwdForAimDirReset = true;

            xRot.RotationFromAToB(xAimDir, xFwd);
            float fAngle = xRot.ToRotation(xAxis);
            float fMaxAngle = GetAimDirectionAngVel() * Asura_Timers::GetGameTimeSlice();

            fAngle = Asura_Maths::ClampToRange<float>(fAngle, -fMaxAngle, fMaxAngle);
            xRot.FromRotation(fAngle, xAxis);
            xAimDir = xRot.RotateVector(xAimDir);
            xAimDir.Normalise();
            SetAimDirection(xAimDir, -1.0f);

            break;
        }
        case AIM_DIRECTION_SET_DIRECTLY:
        {
            m_bGotOldFwdForAimDirReset = false;
            Asura_AVector3 xDesiredLocalVector = xClientOri.ApplyTranspose(GetTargetAimDirection());
            xDesiredLocalVector.Normalise();
            Asura_AVector3 xCurrentLocalVector = xClientOri.ApplyTranspose(xAimDir);
            xCurrentLocalVector.Normalise();

            const float fDesPhi = Asura_Maths::ArcTangent(xDesiredLocalVector.GetX(), xDesiredLocalVector.GetZ());
            const float fDesTheta = Asura_Maths::ArcSine(Asura_Maths::ClampToRange<float>(-xDesiredLocalVector.GetY(), -1.0f, 1.0f));
            float fCurPhi = Asura_Maths::ArcTangent(xCurrentLocalVector.GetX(), xCurrentLocalVector.GetZ());
            float fCurTheta = Asura_Maths::ArcSine(Asura_Maths::ClampToRange<float>(-xCurrentLocalVector.GetY(), -1.0f, 1.0f));

            const float fMaxAngle = GetAimDirectionAngVel() * Asura_Timers::GetGameTimeSlice();

            const float fDeltaTheta = Asura_Maths::ClampToRange<float>(fDesTheta - fCurTheta, -fMaxAngle, fMaxAngle);
            fCurTheta += fDeltaTheta;

            const float fDeltaPhi = Asura_Maths::ClampToRange<float>(Asura_Maths::RadiansToZeroCentredRange(fDesPhi - fCurPhi), -fMaxAngle, fMaxAngle);
            fCurPhi += fDeltaPhi;

            ASURA_ASSERT(fCurTheta == fCurTheta, "Bad Theta");
            ASURA_ASSERT(fCurPhi == fCurPhi, "Bad Phi");

            if (fCurPhi == fCurPhi && fCurTheta == fCurTheta) {

                float fAimX, fNegAimY, fAimZ, fCosTheta;
                Asura_Maths::SinCos(fCurPhi, fAimX, fAimZ);
                Asura_Maths::SinCos(fCurTheta, fNegAimY, fCosTheta);
                xCurrentLocalVector = Asura_Vector_3(fCosTheta * fAimX, -fNegAimY, fCosTheta * fAimZ);


                xAimDir = xCurrentLocalVector * xClientOri;
            }

            xAimDir.Normalise();
            SetAimDirection(xAimDir, -1.0f);
        }
        case AIM_DIRECTION_LIMIT:
        {


            m_bGotOldFwdForAimDirReset = false;


            UpdateAimDirFromCamera(xAimDir, xClientOri);

            Asura_AVector3 xNewAimDir = xClientOri.ApplyTranspose(xAimDir);
            Asura_AVector3 xCentralDir = GetTargetAimDirection();
            xCentralDir = xClientOri.ApplyTranspose(xCentralDir);
            Asura_Quat xRot;
            xRot.RotationFromAToB(xCentralDir, xNewAimDir);
            Asura_Euler_3 xEulerRot;
            xRot.ToEuler(xEulerRot);

            xEulerRot.x = Asura_Maths::ClampToRange<float>(xEulerRot.x, -GetAimDirectionLimitAngle(AIM_DIRECTION_DOWN), GetAimDirectionLimitAngle(AIM_DIRECTION_UP));

            xEulerRot.y = Asura_Maths::ClampToRange<float>(xEulerRot.y, -GetAimDirectionLimitAngle(AIM_DIRECTION_LEFT), GetAimDirectionLimitAngle(AIM_DIRECTION_RIGHT));


            xRot.FromEuler(xEulerRot);
            xNewAimDir = xRot.RotateVector(xCentralDir);
            xNewAimDir = xNewAimDir * xClientOri;
            xNewAimDir.Normalise();

            SetAimDirection(xNewAimDir, -1.0f);

            break;
        }
        case AIM_DIRECTION_NOT_USED:
        {
            m_bGotOldFwdForAimDirReset = false;


            UpdateAimDirFromCamera(xAimDir, xClientOri);

            SetAimDirection(xAimDir, -1.0f);

            break;
        }
        case AIM_DIRECTION_LOCK:
        default:
        {
            m_bGotOldFwdForAimDirReset = false;
            break;
        }
    }
}
// match: 0x0155E550
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_Quat Sniper2_ClientEntity_Actor::UpdateOrientation() {
    if (m_pxPhysicsObjectHandler == NULL || m_pxPhysicsObjectHandler->GetPhysicsObject() == NULL) {

        ASURA_ASSERT(false, "NULL Pointers, returning Identity.");
        return Asura_Maths::IdentityQuat;
    }

    Asura_AMatrix3x3 xOri(m_pxPhysicsObjectHandler->GetPhysicsObject()->GetOrientation());


    float fDeltaAngle;
    Asura_Vector_3 xAxis;
    GetAngularVelocityFromAnimation(xAxis, fDeltaAngle);

    if (m_pxAnimationHandler != NULL && m_pxAnimationHandler->GetBodyRig() != NULL && m_pxAnimationHandler->GetBodyRig()->IsTurning()) {

        fDeltaAngle *= m_fTurnAnimAngVelScale;
    }


    fDeltaAngle *= Asura_Timers::GetGameTimeSlice();

    if (Asura_Maths::Abs(fDeltaAngle) > 0.0f) {

        Asura_Quat xRot;
        xRot.FromRotation(fDeltaAngle, xAxis);
        Asura_AMatrix3x3 xRotMat;
        xRot.ToMatrix(xRotMat);
        xOri = xRotMat * xOri;
    }


    bool bForceOriTowardsLook = GetMovementSpeed() != SNIPER2_MOVESPEED_IDLE || (IsStanceTransitioning() && IsProned());
    if (!bForceOriTowardsLook) {

        const Sniper2_Inventory_Item *pxCurrentItem = GetCurrentItem();
        if (pxCurrentItem != NULL && pxCurrentItem->IsUsing(false)) {

            bForceOriTowardsLook = pxCurrentItem->GetReorientateWhenUsing();
        }
    }

    if (bForceOriTowardsLook) {

        Asura_Euler_3 xFlatEuler(0.0f, Asura_Maths::ArcTangent(xOri.GetElement(0, 2), xOri.GetElement(2, 2)), 0.0f);
        Asura_Matrix_3x3 xUAFlatOri;
        xFlatEuler.ToMatrix(xUAFlatOri);
        Asura_AMatrix3x3 xFlatOri(xUAFlatOri);

        Asura_AVector3 xForwardsWS;
        GetDesiredForwardMovementDirection(xForwardsWS);
        Asura_AVector3 xForwardsOS = xFlatOri.ApplyTranspose(xForwardsWS);
        float fAimAngOS = Asura_Maths::ArcTangent(xForwardsOS.GetX(), xForwardsOS.GetZ());

        fAimAngOS /= Asura_Maths::Max<float>(0.001f, Asura_Timers::GetGameTimeSlice());
        fAimAngOS = Asura_Maths::ClampToRange<float>(fAimAngOS, -dbg_fMaxMovingOrientationAngVel, dbg_fMaxMovingOrientationAngVel);
        fAimAngOS *= Asura_Timers::GetGameTimeSlice();

        Asura_AMatrix3x3 xRotMat;
        Asura_Quat xRot;
        xRot.FromRotation(fAimAngOS, Asura_AVector3(0.0f, 1.0f, 0.0f));
        xRot.ToMatrix(xRotMat);

        xOri = xRotMat * xOri;
    }

    xOri.Orthogonalise();


    const Sniper2_Actor_AnimationHandler *pxAnimHandler = GetAnimationHandler();
    const Sniper2_Animation_BodyRig *pxBodyRig = pxAnimHandler != NULL ? m_pxAnimationHandler->GetBodyRig() : NULL;

    if (pxBodyRig != NULL) {

        Asura_Euler_3 xFlatEuler(0.0f, Asura_Maths::ArcTangent(xOri.GetElement(0, 2), xOri.GetElement(2, 2)), 0.0f);
        Asura_Matrix_3x3 xUAFlatOri;
        xFlatEuler.ToMatrix(xUAFlatOri);
        Asura_AMatrix3x3 xFlatOri(xUAFlatOri);

        Asura_AVector3 xOSAim;
        GetAimDirection(xOSAim);
        xOSAim = xFlatOri.ApplyTranspose(xOSAim);
        float fOSAimPhi = Asura_Maths::ArcTangent(xOSAim.GetX(), xOSAim.GetZ());
        float fAbsPhi = Asura_Maths::Abs(fOSAimPhi);

        const float fMaxAimRightLeft = Asura_Maths::Min<float>(pxBodyRig->GetMaxAimRightLeft(), dbg_fMaxAimRightLeftLimit);
        if (fAbsPhi > fMaxAimRightLeft) {


            float fSin, fCos;
            const float fPhi = Asura_Maths::Sign(fOSAimPhi) * (fAbsPhi - fMaxAimRightLeft);
            Asura_Maths::SinCos(fPhi, fSin, fCos);
            Asura_AMatrix3x3 xRot(fCos, 0.0f, fSin, 0.0f, 1.0f, 0.0f, -fSin, 0.0f, fCos);
            xOri = xRot * xOri;
        }
    }

    Asura_Quat xRet;
    xRet.FromMatrix(xOri);
    return xRet;
}
// match: 0x0155F1B0
void Sniper2_ClientEntity_Actor::GetDesiredForwardMovementDirection(Asura_AVector3 &xDirection) const
{

    Asura_Vector_3 xLook;
    GetLookDirection(xLook);
    xDirection.SetX(xLook.x);
    xDirection.SetY(0.0f);
    xDirection.SetZ(xLook.z);
    xDirection.Normalise();
}
// match: 0x0155F290
// Sniper2_ClientEntity_Actor::OnBeginFalling
void Sniper2_ClientEntity_Actor::OnBeginFalling()
{
    if (IsLocalPlayer() && !m_bPlayerOnGS2) {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_START, 8, 0, NULL);
        if (pxMessage != NULL) {

            Asura_Msg_Move *pxData = static_cast<Asura_Msg_Move *>(pxMessage->GetData());
            pxData->ClearFlags();
            pxData->SetMoveID(Sniper2_Move_Fall::GetStaticHash());
            pxMessage->SetToGuid(GetGuid());
            pxMessage->SetFromGuid(GetGuid());

            HandleMessage(pxMessage);

            pxData->SetIgnoredByOwner(true);
            Asura_Network::Send(pxMessage, true, true);
        }
    }

}

static float dbg_fPreFallTimeLimit = 0.2f; // data: 0x01A34AF0
static float dbg_fMinFallSpeed = 0.0f; static float dbg_fMinFallSpeedProne = 0.1f; // data: 0x01E642E8, 0x01A34AF4
// match: 0x0155F460
// Sniper2_ClientEntity_Actor::UpdateFalling
void Sniper2_ClientEntity_Actor::UpdateFalling(const Asura_Move *pxCurrentMove)
{
    Sniper2_Actor_PhysicsObjectHandler::GROUNDTYPE eGround = GetGroundType();
    if (eGround != Sniper2_Actor_PhysicsObjectHandler::GT_OFF_GROUND) {

        m_fTimeFalling = 0.0f;
        m_bIsFalling = false;

    } else {


        Asura_Vector_3 xVelocity;
        GetCurrentVelocity(xVelocity);
        float fSpeedInGravityDir;
        bool bVaultAndCanFall = IsVaulting() && pxCurrentMove != NULL && !pxCurrentMove->IsGravityIgnored();
        if (bVaultAndCanFall) {



            Asura_Vector_3 xGravityDirection(m_pxDynamicObject->GetGravityDirection());
            fSpeedInGravityDir = xGravityDirection.y * Asura_Timers::GetGameTimeSlice();
            m_fTimeFalling = dbg_fPreFallTimeLimit;

        } else if (pxCurrentMove != NULL && (pxCurrentMove->IsGravityIgnored() || pxCurrentMove->GetPositionUsage() == Asura_Move::POSITION_SET_DIRECTLY)) {

            fSpeedInGravityDir = 0.0f;

        } else if (m_pxDynamicObject != NULL) {

            Asura_Vector_3 xGravityDirection(m_pxDynamicObject->GetGravityDirection());
            fSpeedInGravityDir = xVelocity * xGravityDirection;

        } else {

            fSpeedInGravityDir = xVelocity.y;
        }

        float fMinFallSpeed = IsProned() ? dbg_fMinFallSpeedProne : dbg_fMinFallSpeed;
        if (fSpeedInGravityDir <= fMinFallSpeed) {

            m_fTimeFalling = 0.0f;
            m_bIsFalling = false;

        } else {

            if (m_fTimeFalling == 0.0f || bVaultAndCanFall) {

                m_fYPosAtFallStart = GetCurrentPosition().y;
            }
            m_fTimeFalling += Asura_Timers::GetGameTimeSlice();
            m_bIsFalling = m_fTimeFalling > dbg_fPreFallTimeLimit;
            if (m_fTimeFalling > m_fFallShoutThreshold && GetCurrentVocalisationEvent() != VOCAL_FALL_SCREAM) {

                TriggerVocalEvent(VOCAL_FALL_SCREAM);
            }
        }
    }

    if (IsFalling() && Sniper2_Game_Core::IsLocalPlayer(GetPlayerInfoGuid()) && !m_bPlayerOnGS2) {

        const float fFallDistance = GetCurrentPosition().y - m_fYPosAtFallStart;
        if (fFallDistance > dbg_fOutOfWorldFallThreshold) {

            HandleEndFalling(fFallDistance);
        }
    }
}
// match: 0x0155FA00
Sniper2_Fall_Type Sniper2_ClientEntity_Actor::GetFallType() const
{
    Sniper2_Fall_Type eType = SNIPER2_NODAMAGE_FALL;
    float fFallDistance = GetCurrentPosition().y - m_fYPosAtFallStart;
    for (int i = 0; i < SNIPER2_NUM_FALL_TYPES; ++i) {

        if (fFallDistance > s_afFallThresholds[i]) {

            eType = static_cast<Sniper2_Fall_Type>(i);
        }
    }

    return eType;
}
static float dbg_fActualFloorPosProbe = 1.0f; // data: 0x01A34AF8
// match: 0x0155FAF0
void Sniper2_ClientEntity_Actor::OnEndFalling()
{
    float fFallDistance = GetCurrentPosition().y;
    if (IsLocalPlayer() && GetCurrentPosition().y - m_fYPosAtFallStart < s_afFallThresholds[SNIPER2_DEADLY_FALL]) {



        float fFloorHeight = Sniper2_Actor_MoveTestsHandler::DistanceToObject(m_xCurrentPosition, dbg_fActualFloorPosProbe, Asura_Vector_3(0.0f, 1.0f, 0.0f), 0, GetPhysicsObjectHandle(), 0.0f, false, NULL);
        if (fFloorHeight < dbg_fActualFloorPosProbe) {

            fFallDistance += fFloorHeight;
        }
    }
    fFallDistance -= m_fYPosAtFallStart;
    HandleEndFalling(fFallDistance);
}
// match: 0x0155FCF0
void Sniper2_ClientEntity_Actor::HandleEndFalling(const float fFallDistance)
{
    OnBeginLanding(fFallDistance);
}
// match: 0x0155FD60
void Sniper2_ClientEntity_Actor::OnBeginLanding(const float fFallDistance)
{
    float fDamage = 0.0f;

    unsigned int uFallShake = 0;
    for (int i = 0; i < SNIPER2_NUM_FALL_TYPES; ++i) {

        if (fFallDistance > s_afFallThresholds[i]) {

            fDamage = GetMaxHealth() * s_afFallDamages[i] / 100.0f;
            uFallShake = s_auFallShakes[i];
        }
    }




    if (GetHealth() <= fDamage && (!IsPlayer() || !Sniper2_Cheat_System::IsCheatActive(uSNIPER2_CHEAT_PLAYER_DAMAGE_IMMUNITY)) && (!IsAIActor() || !Sniper2_Cheat_System::IsCheatActive(uSNIPER2_CHEAT_AI_DAMAGE_IMMUNITY)) && !IsDead()) {

        SetIsFallingToDeath(true);

        PlaySoundEvent(0x1D97E319, 1.0f, NULL, NULL);
    }


    if (IsLocalPlayer() && fDamage > 0.0f) {

        float fTimeStamp = Asura_Timers::GetServerAbsoluteTime();













        Sniper2_EntityDamage_RequestVictim xDamage(0, 0, fDamage, GetGuid(), 0, fTimeStamp, GetGuid(), GetCurrentPosition(), Asura_Vector_3(0.0f, 1.0f, 0.0f), Asura_Vector_3(0.0f, -1.0f, 0.0f), 0, GetCFXHash(), false, 1.0f, -1, ASURA_GUID_UNREGISTERED, -1, false, -1, false, false, false, false, 0);

        Sniper2_Message_EntityDamage_RequestVictim::Send(xDamage, GetGuid(), GetGuid(), 0.0f, true, 0);


        if (uFallShake != 0) {

            Asura_Shake_System::StartShake(uFallShake, GetGuid());
        }
    }
}
// match: 0x01560200
float Sniper2_ClientEntity_Actor::GetSpeedFromAnimation()
{
    Sniper2_Actor_AnimationHandler *pxAnimationHandler = GetAnimationHandler();
    Asura_Animation *pxAnimation = pxAnimationHandler != NULL ? pxAnimationHandler->GetAnimation() : NULL;

    if (pxAnimation != NULL) {

        Asura_Vector_3 xVelocity;


        if (pxAnimation->GetVelocity(&xVelocity)) {

            float fSpeed = xVelocity.Magnitude();
            return fSpeed;

        } else {

            return 0.0f;
        }
    }


    return 0.0f;
}
// match: 0x01560320
void Sniper2_ClientEntity_Actor::GetVelocityFromAnimation(Asura_Vector_3 &xAnimVelocity) const
{


    if (IsInvisible()) {

        if (IsPlayer()) {

            xAnimVelocity.Zero();
            return;
        }

        ASURA_ASSERT(0, "Accessing invisible actor's anim velocity - result won't be accurate!");
    }

    if (m_bBulletCamActive) {


        xAnimVelocity.Zero();
        return;
    }

    const Sniper2_Actor_AnimationHandler *pxAnimationHandler = GetAnimationHandler();
    const Asura_Animation *pxAnimation = pxAnimationHandler != NULL ? pxAnimationHandler->GetAnimation() : NULL;

    if (pxAnimation != NULL && pxAnimation->GetVelocity(&xAnimVelocity)) {

        Asura_Quat xOriOffset;
        if (pxAnimation->GetMovementOffset(NULL, &xOriOffset)) {

            xOriOffset.Invert();
            xAnimVelocity = xOriOffset.RotateVector(xAnimVelocity);
        }
        return;
    }

    xAnimVelocity.Zero();
}
// match: 0x01560550
void Sniper2_ClientEntity_Actor::GetAngularVelocityFromAnimation(Asura_Vector_3 &xAxis, float &fAngularSpeed) const
{
    const Sniper2_Actor_AnimationHandler *pxAnimationHandler = GetAnimationHandler();
    const Asura_Animation *pxAnimation = pxAnimationHandler != NULL ? pxAnimationHandler->GetAnimation() : NULL;

    if (pxAnimation != NULL && pxAnimation->GetAngularVelocity(&xAxis, &fAngularSpeed)) {

        return;
    }

    xAxis.Zero();
    fAngularSpeed = 0.0f;
}
// match: 0x01560630
bool Sniper2_ClientEntity_Actor::IsLocalActor()
{
    if (IsAIActor()) {

        return Asura_Network::IsServer();

    } else {

        return IsLocalPlayer();
    }
}
// match: 0x015606C0
void Sniper2_ClientEntity_Actor::InitialiseInventorySystem()
{

    if (m_pxInventorySystem == NULL) {

        m_pxInventorySystem = new Sniper2_Inventory_System(*this);

        if (m_pxInventorySystem == NULL) {

            ASURA_ASSERT(false, "Failed to create inventory-system for this client-side actor.");
            return;

        } else {

            const unsigned int uGuid = GetGuid();
            const bool bLocalPlayer = Sniper2_Game_Core::IsLocalPlayer(uGuid);

            if (bLocalPlayer) {

                m_pxInventorySystem->SetAsMaster();
            }
        }




        const Asura_Blueprint *pxLoadoutBP = NULL;

        if (m_uLoadoutBP != 0) {

            pxLoadoutBP = Asura_Blueprint_System::GetBlueprintByHashID(0x1410F8A8, m_uLoadoutBP);
        }
        if (pxLoadoutBP != NULL && m_pxAttachmentManager != NULL) {

            Asura_Collection_Vector<unsigned int> xAttachHashes;
            unsigned int uAttaches = pxLoadoutBP->EnumerateParamsIntoCollection<unsigned int>(0xAC1EEE45, 2, xAttachHashes);
            if (uAttaches != 0) {

                Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xIterAttaches = xAttachHashes.BeginIteration();

                while (!xIterAttaches.IsDone()) {

                    unsigned int uAttachHash = xIterAttaches.GetData();


                    const Asura_Blueprint *pxAttachBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, uAttachHash);
                    if (pxAttachBP != NULL) {

                        m_pxAttachmentManager->AddAttachment(pxAttachBP, 0, 0, 0);
                    }
                    xIterAttaches.Next();
                }
            }
        }

    } else {

        ASURA_ASSERT(false, "Inventory-system already exists for this client-side actor.");
    }

}
// match: 0x01560A60
unsigned int Sniper2_ClientEntity_Actor::GetWeaponInSlot(SNIPER2_WEAPON_SLOT eSlot) const
{
    if (m_pxInventorySystem != NULL) {

        Sniper2_InventoryGroup_Weapons *pxGroup = static_cast<Sniper2_InventoryGroup_Weapons *>(m_pxInventorySystem->GetGroup(0xD0CDC21C));
        if (pxGroup != NULL) {

            return pxGroup->GetWeaponBySlot(eSlot);
        }
    }
    return 0;
}
// match: 0x01560AF0
unsigned int Sniper2_ClientEntity_Actor::GetInventoryItemByType(Sniper2InventoryItemType eType) const
{
    if (m_pxInventorySystem != NULL) {

        const Sniper2_Inventory_Group *pxGroup = m_pxInventorySystem->GetGroup(0x00317B13);
        if (pxGroup != NULL) {

            const Sniper2_Inventory_Item *pxItem = pxGroup->GetItemByType(eType);
            if (pxItem != NULL) {

                return pxItem->GetItemBlueprintHash();
            }
        }
    }
    return 0;
}
// match: 0x01560BA0
// Sniper2_ClientEntity_Actor::ChangeToNewWeapon
bool Sniper2_ClientEntity_Actor::ChangeToNewWeapon(const bool bInstant, unsigned int uExtendAnimHash, unsigned int uExtendDeltaAnimHash)
{
    if (GetAnimSequenceHandler() != NULL) {

        return m_pxAnimationHandler != NULL ? static_cast<Sniper2_Vertebrate_AnimationHandler *>(m_pxAnimationHandler)->OnWeaponExtending(uExtendAnimHash, uExtendDeltaAnimHash, bInstant) : false;

    } else {

        return m_pxAnimationHandler != NULL ? static_cast<Sniper2_Vertebrate_AnimationHandler *>(m_pxAnimationHandler)->OnWeaponTweening(uExtendAnimHash, uExtendDeltaAnimHash, bInstant, 0.0f) : false;
    }
}
// match: 0x01560CD0
bool Sniper2_ClientEntity_Actor::EndWeaponActivation()
{
    return true;
}
// match: 0x01560D10
bool Sniper2_ClientEntity_Actor::BeginWeaponDeactivation(unsigned int uDeactivationAnim, unsigned int uDeactivationDeltaAnim, const bool bCalculateMovement)
{
    if (IsPlayer()) {

        return true;

    } else {

        return m_pxAnimationHandler != NULL ? static_cast<Sniper2_Vertebrate_AnimationHandler *>(m_pxAnimationHandler)->OnWeaponRetracting(uDeactivationAnim, uDeactivationDeltaAnim, bCalculateMovement) : false;
    }
}
// match: 0x01560DE0
bool Sniper2_ClientEntity_Actor::EndWeaponDeactivation()
{
    return true;
}
// match: 0x01560E20
void Sniper2_ClientEntity_Actor::TeleportWeaponToStorageMarkerPoint(bool)
{
    Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = GetCurrentWeapon();
    if (pxCurrentWeapon != NULL) {

        pxCurrentWeapon->SetWeaponHolstered(true);
        pxCurrentWeapon->RequestDeactivation(true, 0);
    }
}
// match: 0x01560EB0
void Sniper2_ClientEntity_Actor::HolsterWeaponToMarkerPoint(bool bInstant)
{
    Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = GetCurrentWeapon();
    if (pxCurrentWeapon != NULL) {

        pxCurrentWeapon->RequestDeactivation(bInstant, 0);

        if (bInstant) {

            pxCurrentWeapon->SetWeaponHolstered(true);
        }
    }






}
// match: 0x01560F50
// Sniper2_ClientEntity_Actor::DrawWeaponFromMarkerPoint
void Sniper2_ClientEntity_Actor::DrawWeaponFromMarkerPoint(bool bInstant)
{
    Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = GetCurrentWeapon();
    if (pxCurrentWeapon != NULL) {

        pxCurrentWeapon->RequestActivation(bInstant, 0);

        if (bInstant) {

            pxCurrentWeapon->SetWeaponHolstered(false);

        } else {

            unsigned int uActivationDeltaAnimHash = 0;
            unsigned int uActivationAnimHash = pxCurrentWeapon->GetActivationActorAnim(&uActivationDeltaAnimHash);
            ChangeToNewWeapon(false, uActivationAnimHash, uActivationDeltaAnimHash);
        }
    }
}
// match: 0x01561080
bool Sniper2_ClientEntity_Actor::IsWeaponHolstered()
{
    const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = GetCurrentWeapon();

    if (pxCurrentWeapon != NULL) {

        return pxCurrentWeapon->IsWeaponHolstered();
    }

    return false;
}
// match: 0x01561100
bool Sniper2_ClientEntity_Actor::IsSwappingWeapon() const
{

    const Sniper2_Inventory_Group *pxWeaponGroup = m_pxInventorySystem != NULL ? m_pxInventorySystem->GetGroup(0xD0CDC21C) : NULL;
    if (pxWeaponGroup != NULL) {

        if (!pxWeaponGroup->IsGroupIdle()) {

            return true;
        }


        Asura_TemplateHashTree_ConstIterator<Sniper2_Inventory_Item *> xIterator(pxWeaponGroup->GetItemTree());
        while (!xIterator.Done()) {

            Sniper2_Inventory_Item *const *ppxCurrentItem = xIterator.GetCurrent();
            const Sniper2_Inventory_Item *pxCurrentItem = ppxCurrentItem == NULL ? NULL : *ppxCurrentItem;

            if (pxCurrentItem != NULL && (pxCurrentItem->IsActivating() || pxCurrentItem->IsDeactivating())) {

                return true;
            }

            xIterator.Next();
        }
    }

    return false;
}
// match: 0x015613D0
void Sniper2_ClientEntity_Actor::GetMovementDirection(Asura_AVector3 &xMoveDir) const
{
    if (m_pxMoveDirInterpolator != NULL) {

        m_pxMoveDirInterpolator->GetCurrent(xMoveDir);

    } else {

        xMoveDir = m_xMovementDirection;
    }
}
// match: 0x01561460
void Sniper2_ClientEntity_Actor::SetMovementDirection(const Asura_AVector3 &xMoveDir, const float fServerTime)
{
    if (m_pxMoveDirInterpolator != NULL) {

        m_pxMoveDirInterpolator->Update(xMoveDir, fServerTime);

    } else {

        m_xMovementDirection = xMoveDir;
    }
}
// match: 0x015614F0
// Sniper2_ClientEntity_Actor::GetMovementDirectionInterpolationData
void Sniper2_ClientEntity_Actor::GetMovementDirectionInterpolationData(float &fMinAngVel, float &fMaxAngVel, float &fMaxAngleForMinAngVel, float &fMinAngleForMaxAngVel) const
{
    fMinAngVel = m_fMovementDirectionMinAngVel;
    fMaxAngVel = m_fMovementDirectionMaxAngVel;
    fMaxAngleForMinAngVel = m_fMovementDirectionMaxAngleForMinAngVel;
    fMinAngleForMaxAngVel = m_fMovementDirectionMinAngleForMaxAngVel;
}
// match: 0x01561570
// Sniper2_ClientEntity_Actor::SetMovementDirectionInterpolationData
void Sniper2_ClientEntity_Actor::SetMovementDirectionInterpolationData(const float fMinAngVel, const float fMaxAngVel, const float fMaxAngleForMinAngVel, const float fMinAngleForMaxAngVel)
{
    m_fMovementDirectionMinAngVel = fMinAngVel;
    m_fMovementDirectionMaxAngVel = fMaxAngVel;
    m_fMovementDirectionMaxAngleForMinAngVel = fMaxAngleForMinAngVel;
    m_fMovementDirectionMinAngleForMaxAngVel = fMinAngleForMaxAngVel;
}
// match: 0x01561600
void Sniper2_ClientEntity_Actor::ResetMovementDirectionInterpolationData()
{
    m_fMovementDirectionMinAngVel = m_fInitialMinAngVel;
    m_fMovementDirectionMaxAngVel = m_fInitialMaxAngVel;
    m_fMovementDirectionMaxAngleForMinAngVel = m_fInitialMaxAngleForMinAngVel;
    m_fMovementDirectionMinAngleForMaxAngVel = m_fInitialMinAngleForMaxAngVel;
}
// match: 0x01561690
void Sniper2_ClientEntity_Actor::OnEntityActivate()
{
    Asura_ClientEntity_PhysicalObject::OnEntityActivate();

    Sniper2_Inventory_Item *pxCurrentWeapon = m_pxInventorySystem != NULL ? m_pxInventorySystem->GetCurrentItem(0xD0CDC21C) : NULL;
    if (pxCurrentWeapon != NULL) {

        pxCurrentWeapon->RequestActivation(true, 0);
    }
}
// match: 0x01561760
void Sniper2_ClientEntity_Actor::OnEntityDeactivate()
{
    Sniper2_Inventory_Item *pxCurrentWeapon = m_pxInventorySystem != NULL ? m_pxInventorySystem->GetCurrentItem(0xD0CDC21C) : NULL;
    if (pxCurrentWeapon != NULL) {

        pxCurrentWeapon->RequestDeactivation(true, 0);
    }

    Asura_ClientEntity_PhysicalObject::OnEntityDeactivate();
}
// match: 0x01561830
void Sniper2_ClientEntity_Actor::OnApplyDamage(const Sniper2_EntityDamage_ApplyToEntity &xDamage, const bool bJustDied)
{
    bool bDontFlinch = false;

    if (GetAnimSequenceHandler() != NULL) {

        Axon_GS2_AnimSequenceData_Handler *pxGS2SeqHandler = GetAnimSequenceHandler();

        if (pxGS2SeqHandler->IsPlayingAnimSequence()) {

            const Axon_Gamescene_AnimTemplate *pxAnimTemplate = pxGS2SeqHandler->GetAnimTemplate();

            if (pxAnimTemplate != NULL) {


                if (pxAnimTemplate->GetFirstEntry() != NULL || pxAnimTemplate->GetExitEntry() != NULL) {

                    bDontFlinch = true;
                }
            }
        }
    }



    bool bIsBulletDamage = false;
    Asura_Blueprint *pxDamageTypeBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9643CB29, xDamage.GetDamageType());
    if (pxDamageTypeBP != NULL) {

        bIsBulletDamage = pxDamageTypeBP->GetParameterAsBool(0x078D451B, false);
    }

    if (IsLocalPlayer()) {

        if (bIsBulletDamage) {

            Sniper2_Rewards_System::HandleEvent(0x906B0112, 0);
        }
        if (xDamage.GetDamageType() != 0) {

            Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x9643CB29, xDamage.GetDamageType());
            if (pxBlueprint != NULL) {

                unsigned int uShakeBPHash = pxBlueprint->GetParameterAsHash(0x06854F06, 0);
                if (uShakeBPHash != 0) {


                    Asura_Shake_System::StartShake(uShakeBPHash, GetGuid());
                }
            }
        }



        if (Sniper2_Settings::IsMultiPlayer()) {

            if (Asura_GUIMenu_System::IsMenuPageHashActive(Sniper2_FrontEnd_InGame::GetMenuPageHash(GUIMENU_ID_MAP))) {


                Sniper2_FrontEnd_InGame::ReleaseMapAndObjectivesScreen(true);
            }
        }
    }

    if (!bIsBulletDamage && IsADeadBody() && !IsRagdoll()) {

        MakeRagdoll(Asura_Maths::ZeroVector3, Asura_Maths::ZeroVector3, NULL, NULL);
    }

    Sniper2_ClientEntity_PhysicalObject::OnApplyDamage(xDamage, bJustDied);


    const bool bUnderBulletCamControl = m_bControlledByBulletCam && (Sniper2_Game_Core::GetPlayer() != NULL ? Sniper2_Game_Core::GetPlayer()->IsBulletCamActive() : false);

    Asura_Vector_3 xImpactDirection;
    xDamage.GetDirection(xImpactDirection);

    if (IsDead()) {

        if (GetParentGuid() != ASURA_GUID_UNREGISTERED) { // RULE-EXCEPTION: R17, target has je then a lone jmp past the else (+0x2B6): an empty then-branch



        } else if (GetRagdollWrapper() != NULL) {

            if (!bIsBulletDamage) {

                Asura_Physics_Ragdoll *pxRagdoll = GetRagdollWrapper()->GetPhysicsRagdollPointer();
                if (pxRagdoll != NULL) {

                    Asura_Vector_3 xPos;
                    xDamage.GetPointOfImpact(xPos);
                    pxRagdoll->ApplyImpulseToNearestObject(xPos, xImpactDirection * xDamage.GetImpulseStrength() * s_fExistingRagdollHitModifier);
                }
            }
        }
    }

    m_xLastDamageImpulse = xImpactDirection;
    m_xLastDamageImpulse *= xDamage.GetImpulseStrength();



    if (IsAIActor()) {

        Sniper2_Inventory_Item *pxItem = GetCurrentItem();
        if (pxItem != NULL && pxItem->GetItemType() == SNIPER2_INVENTORYITEMTYPE_PROJECTILE) {

            Sniper2_InventoryItem_Projectile *pxProj = static_cast<Sniper2_InventoryItem_Projectile *>(pxItem);
            if (pxProj != NULL && pxProj->IsUsing(false) && !pxProj->SentThrowMessage()) {

                pxProj->DropProjectile();
            }
        }
    }

    bool bProcessNormally = true;

    if (GetParentGuid() != ASURA_GUID_UNREGISTERED) {

        bProcessNormally = !ProcessVehiclePassengerFlinch(xDamage);
    }

    if (bProcessNormally && !bDontFlinch) {



        if (!bJustDied && m_pxAnimationHandler != NULL && (!IsMoveInProgress() || (IsAIActor() && !IsIncapacitated()))) {

            if (!m_pxAnimationHandler->IsRagdoll() && !bUnderBulletCamControl && m_eCarryState == SNIPER2_NUM_CARRY_STATES) {

                PlayFlinch(xDamage, false);
            }
        }
    }






    if (xDamage.GetInitialDamage() > 0.0f && !IsRagdoll() && (xDamage.GetDamageType() != 0 || xDamage.GetAttackerGuid() != GetGuid()) && GetStealthKillerGuid() == ASURA_GUID_UNREGISTERED) {



        const Asura_Blueprint *pxBloodSplatBP = Asura_Blueprint_System::GetBlueprintByHashID(0xBCA00068, 0xBCA00068);
        if (pxBloodSplatBP != NULL) {


            const unsigned int uDecalSetHash = pxBloodSplatBP->GetParameterAsHash(0x05B097AD, 0);
            const Asura_DecalManager_DecalSet *const pxDecalSet = Asura_Decal_Manager::GetDecalSet(uDecalSetHash);



            if (pxDecalSet != NULL) {

                if (pxDecalSet->GetNumDecals() != 0) {

                    Asura_Vector_3 xPos;
                    xDamage.GetPointOfImpact(xPos);

                    Asura_Vector_3 xBaseDir;
                    xDamage.GetDirection(xBaseDir);

                    if (!xBaseDir.ApproximatelyEquals(Asura_Maths::ZeroVector3, 0.000001f)) {


                        float fTestDist = pxBloodSplatBP->GetParameterAsFloat(0x37EB1E87, 3.0f);

                        float fAdjustmentAngle = Asura_Maths::DegToRad(pxBloodSplatBP->GetParameterAsFloat(0x44A340B9, 0.0f));

                        Asura_Matrix_3x3 xBaseDirOri;
                        Asura_Maths::OrientationFromDirection(xBaseDirOri, xBaseDir);
                        float fSin, fCos;
                        Asura_Maths::SinCos(fAdjustmentAngle, fSin, fCos);

                        Asura_Vector_3 xDir(0.0f, fSin, fCos);
                        xDir = xDir * xBaseDirOri;


                        Asura_LOS_InputData xInput(xPos, xDir, GetGuid(), fTestDist);
                        const Asura_LOS_OutputData *pxOutput = Asura_LOS::TestAgainstEverything(&xInput);
                        if (pxOutput->m_bHitEnvironment || pxOutput->m_uHitEntity != 0) {

                            Asura_Vector_3 xHit = xPos + xDir * pxOutput->m_fDistanceToIntersection;
                            const int iMaxDecalIndex = pxDecalSet->GetNumDecals() - 1;
                            const int iDecalIndex = Asura_Random::GetInt(0, iMaxDecalIndex);
                            Asura_DecalSet_Properties xProperties(uDecalSetHash, iDecalIndex, 1.0f, 0.0f, 0);

                            if (pxOutput->m_bHitEnvironment) {

                                Asura_Decal_CreationParams xParams(xHit, pxOutput->m_xNormal, xProperties);
                                Asura_Decal_System::AddDecal(xParams, true);
                            } else { // RULE-EXCEPTION: R17, an empty else (the ucIgnore scopes and the $LN labels count one here)
                            }
                        }
                    }














                } else {

                    ASURA_ASSERTF(pxDecalSet->GetNumDecals(), "No Decals in Set %s", pxDecalSet->GetName());
                }

            } else {

                ASURA_ASSERT(pxDecalSet, "Null DecalSet pointer");
            }
        }
    }



    if (!IsDead() && !bUnderBulletCamControl) {

        if (IsLocalPlayer() && GetHUDHandler() != NULL) {

            GetHUDHandler()->RegisterHit(xDamage.GetAttackerGuid());
        }

        if (IsPlayer()) {

            TriggerVocalEvent(VOCAL_PAIN);
        }
    }





    if (!bUnderBulletCamControl) {

        ApplyBoneDamage(xDamage.GetBoneID(), xDamage.GetAttackerGuid());
    }
}
// match: 0x01562810
void Sniper2_ClientEntity_Actor::HandleHeadImpact()
{
    Asura_Animation *pxAnimation = GetAnimation();
    if (pxAnimation != NULL) {

        unsigned int uDamaged = Asura_Project_Skin_Elements::GetDestroyedElementFromBodyPart(SNIPER2_BODY_PART_HEAD);
        unsigned int uUnDamaged = Asura_Project_Skin_Elements::GetStandardElementFromBodyPart(SNIPER2_BODY_PART_HEAD);


        if (uDamaged != 0x8B && uUnDamaged != 0x8B) {

            pxAnimation->SetSkinElementVisibility(uUnDamaged, false);
            pxAnimation->SetSkinElementVisibility(uDamaged, true);
        }

        TriggerHeadExplode();
    }
}
// match: 0x01562900
void Sniper2_ClientEntity_Actor::TriggerHeadExplode()
{










}
// match: 0x01562940
bool Sniper2_ClientEntity_Actor::HandleOnDeathImpact(const Sniper2_EntityDamage_ApplyToEntity &xDamage)
{
    if (xDamage.GetHeadshot()) {

        HandleHeadImpact();
        return true;
    }
    return false;
}
// match: 0x015629F0
bool Sniper2_ClientEntity_Actor::IsDeathAnimPlaying() const
{

    if (!IsRagdoll()) {

        if (m_pxAnimationHandler != NULL && m_pxAnimationHandler->IsDeathAnimPlaying()) {

            return true;
        }

        if (m_pxMovementSystem != NULL && m_pxMovementSystem->IsMoveInProgress()) {

            const unsigned int uCurrentMoveHash = m_pxMovementSystem->GetCurrentMove()->GetHash();



            if (uCurrentMoveHash == Sniper2_Move_VehicleDeath::GetStaticHash() || uCurrentMoveHash == Sniper2_Move_VehicleDeathIdle::GetStaticHash() || uCurrentMoveHash == Sniper2_Move_VehicleDeathIdleFromCheckPoint::GetStaticHash() || uCurrentMoveHash == Sniper2_Move_VehicleDeathSpecial::GetStaticHash()) {

                return true;
            }
        }
    }

    return false;
}
// match: 0x01562C30
void Sniper2_ClientEntity_Actor::HandlePlayerKillStats(const Sniper2_EntityDamage_ApplyToEntity &xDamage)
{
    Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_KILLS, 1);

    if (xDamage.GetDamageType() == 0xD2C22890) {

        Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_STEALTHMELEEKILLS, 1);
    }


    bool bExplosiveDamage = false;
    Asura_Blueprint *pxDamageBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9643CB29, xDamage.GetDamageType());
    if (pxDamageBP != NULL) {

        bExplosiveDamage = pxDamageBP->GetParameterAsBool(0xE2AF55FB, false);
    }
    if (bExplosiveDamage) {

        Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_EXPLOSIVEKILLS, 1);
    }

    const Asura_Blueprint *pxWeaponBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, xDamage.GetWeaponBPHash());
    if (pxWeaponBP == NULL) {

        pxWeaponBP = Asura_Blueprint_System::GetBlueprintByHashID(0x2D6282F8, xDamage.GetWeaponBPHash());
    }
    if (pxWeaponBP == NULL) {

        return;
    }
    SNIPER2_WEAPON_TYPE eWeaponType = static_cast<SNIPER2_WEAPON_TYPE>(pxWeaponBP->GetParameterAsInt(0x51DDE356, SNIPER2_WT_UNSET));
    if (eWeaponType == SNIPER2_WT_PISTOL) {

        Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_PISTOLKILLS, 1);
        if (xDamage.GetIsSilent()) {

            Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_SILENTPISTOLKILLS, 1);
        }
    }
    if (eWeaponType == SNIPER2_WT_SMG) {

        Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_SMGKILLS, 1);
    }
    if (eWeaponType == SNIPER2_WT_MG) {

        Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_TURRETKILLS, 1);
    }
    if (eWeaponType == SNIPER2_WT_GRENADE) {

        Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_GRENADEKILLS, 1);
    }
    if (eWeaponType == SNIPER2_WT_MINE) {

        Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_LANDMINEKILLS, 1);
    }
    if (eWeaponType == SNIPER2_WT_TRIPMINE) {

        Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_TRIPMINEKILLS, 1);
    }
    if (eWeaponType == SNIPER2_WT_TNT) {

        Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_TNTKILLS, 1);
    }
    if (eWeaponType == SNIPER2_WT_RIFLE) {

        Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_RIFLEKILLS, 1);

        if (xDamage.GetScoped()) {

            Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_SNIPEKILLS, 1);
            if (xDamage.GetHeadshot()) {

                Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_SNIPEKILLS_HEAD, 1);
            }

            const Sniper2_ClientEntity_Actor *pxPlayer = Sniper2_ClientEntity_Actor::FindEntity(xDamage.GetAttackerGuid());
            if (pxPlayer != NULL) {

                Asura_Vector_3 xDisplacement(GetCurrentPosition());
                xDisplacement -= pxPlayer->GetCurrentPosition();
                float fDistance = xDisplacement.Magnitude();
                Sniper2_PlayerStats_System::UpdateStatIfGreater(SNIPER2_SC_SNIPEBESTRANGE, fDistance);


                Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SC_SNIPETOTALRANGE, fDistance);
            }
        }
    }
}
// match: 0x01563040
void Sniper2_ClientEntity_Actor::OnDeath(const Sniper2_EntityDamage_ApplyToEntity &xDamage)
{

    if (Sniper2_Game_Core::IsLocalPlayer(xDamage.GetAttackerGuid()) || Sniper2_Game_Core::IsLocalPlayer(xDamage.GetParentGuid())) {

        HandlePlayerKillStats(xDamage);
    }


    if (Sniper2_Game_Core::GetPlayerActor() != NULL && Sniper2_Game_Core::GetPlayerActor()->GetAllegianceBPHashID() == GetAllegianceBPHashID()) {

        Sniper2_Rewards_System::HandleEvent(0x022C9730, 0);
    }











    if (IsHostileToPlayer(false) && Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_KILL_TALLY) {

        Sniper2_Multiplayer_Game::SetRemainingEnemies(Sniper2_Multiplayer_Game::GetRemainingHostileAI() - 1);
    }

    if (IsLocalPlayer() && m_uDeathStingSoundHash != 0) {

        Asura_Dynamic_Music_System::ActivateTrigger(m_uDeathStingSoundHash, NULL);
    }

    if (m_pxGS2SequenceHandler != NULL) {

        if (!Sniper2_Game_Core::GetPlayer()->IsBulletCamActive()) {

            DeteatchGS2Attachment();

        } else {

            m_uGS2AttachID = GetGS2Attachment();
        }



        m_pxGS2SequenceHandler->SetDestroyAnimsWhenFinished(false);
    }


    if (IsBeingCarried()) {

        Sniper2_ClientEntity_Actor *pxCarrier = Sniper2_ClientEntity_Actor::FindEntity(m_uBeingCarriedByGuid);
        if (pxCarrier != NULL) {

            pxCarrier->SetCarryingBodyGuid(ASURA_GUID_UNREGISTERED);
            pxCarrier->SetIsCarryingBody(false);

        } else {

            ASURA_ASSERT(false, "Got killed while being carried but could not get carrier client actor!");
        }

        m_uBeingCarriedByGuid = ASURA_GUID_UNREGISTERED;
        SetCarryState(SNIPER2_NUM_CARRY_STATES);

    } else {

        ForceDropBody();
    }


    bool bPlayDeathAnimNow = (!m_bControlledByBulletCam || m_bBulletCamAllowNormalDeathAnim) && !m_bBulletCamDeathAnimPlaying && !IsBeingStealthKilled() && xDamage.GetDamageType() != 0xD2C22890;

    if (IsLocalPlayer() && Sniper2_Settings::UseKillCamera()) {

        Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
        if (pxPlayer != NULL && m_pxActorCamera != NULL) {

            pxPlayer->SetDeathCamera(m_pxActorCamera, xDamage, Sniper2_Spectator_Camera::LOOK_AT_CORPSE);
            if (GetInputHandler() != NULL) {

                GetInputHandler()->SetIsUsingSpectatorOrKillCam(true);
            }
        }
    }

    ForceDismountTurret();

    bool bHeadShot = false;

    if (bPlayDeathAnimNow) {

        bHeadShot = HandleOnDeathImpact(xDamage);
    }

    if (Sniper2_Settings::IsMultiPlayer() && !Sniper2_Settings::IsCoop()) {



        unsigned int uExecutorGuid = xDamage.GetAttackerGuid();
        unsigned int uVictimGuid = GetGuid();

        Sniper2_Multiplayer_GameMessageSystem::OnActorGetsKilled(uExecutorGuid, uVictimGuid, 0, false);


        if (IsLocalPlayer()) {


            Sniper2_FrontEnd_Multiplayer::RequestRespawnMenu();
        }
    }

    bool bBlownAway = false;

    Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x9643CB29, xDamage.GetDamageType());

    if (pxBlueprint != NULL) {

        bBlownAway = pxBlueprint->GetParameterAsBool(0xE2AF55FB, false);
    }


    Sniper2_ClientEntity_Actor *pxSource = Sniper2_ClientEntity_Actor::FindEntity(xDamage.GetAttackerGuid());
    if (pxSource == NULL) {

        Sniper2_ClientProjectile_GenericProjectile *pxProjSource = Sniper2_ClientProjectile_GenericProjectile::FindEntity(xDamage.GetAttackerGuid());
        if (pxProjSource != NULL) {


            pxSource = Sniper2_ClientEntity_Actor::FindEntity(pxProjSource->GetOwnerGuid());

        } else {

            Sniper2_ClientEntity_Trap *pxTrap = Sniper2_ClientEntity_Trap::FindEntity(xDamage.GetAttackerGuid());
            if (pxTrap != NULL) {

                Sniper2_ClientEntity_PlayerInfo *pxInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(pxTrap->GetOwnerGuid());
                if (pxInfo != NULL) {


                    pxSource = Sniper2_ClientEntity_Actor::FindEntity(pxInfo->GetPuppetGuid());
                }
            }
        }
    }

    if (bBlownAway) {

        if (IsPlayer()) {

            TriggerVocalEvent(VOCAL_EXPLOSIVE_DEATH);
        }


        if (m_pxAnimationHandler != NULL) {

            const int iBoneID = xDamage.GetBoneID();
            Asura_Animation *pxAnimation = m_pxAnimationHandler->GetAnimation();


            if (pxAnimation != NULL && iBoneID != -1) {

                m_pxAnimationHandler->SetDamaged(true);


                for (int i = 0; i < pxAnimation->GetSkin(0)->NumberOfBones; ++i) {

                    pxAnimation->SetBoneDamageMapValue(i, 1.0f);
                }
            }
        }

    }
    else if (xDamage.GetIsSilent() || bHeadShot) {

        if (IsPlayer()) {

            TriggerVocalEvent(VOCAL_DEATH_HEADSHOT);
        }

    } else {

        if (IsPlayer()) {

            if (IsIncapacitated()) {

                TriggerVocalEvent(VOCAL_DEATH_INCAPACITATED);

            } else {

                TriggerVocalEvent(VOCAL_DEATH);
            }
        }
    }

    Asura_Vector_3 xImpactDirection;
    Asura_Vector_3 xImpactPosition;

    xDamage.GetDirection(xImpactDirection);
    xDamage.GetPointOfImpact(xImpactPosition);

    if (bBlownAway) {


        if (xImpactDirection.y > 0.0f) {

            xImpactDirection.y = -xImpactDirection.y;
        }
    }

    float fImpulseModifier = 1.0f;
    if (GetCurrentAnimStateData() != NULL) {

        Asura_Blueprint *pxHitReaction = Asura_Blueprint_System::GetBlueprintByHashID(0xAA552ABC, GetCurrentAnimStateData()->GetHitReactionBPHash());
        if (pxHitReaction != NULL) {

            fImpulseModifier = pxHitReaction->GetParameterAsFloat(0xCBB9E2CC, 1.0f);
        }
    }

    xDamage.GetPointOfImpact(xImpactPosition);
    m_xImpactStrengthForRagdoll = xImpactDirection * (xDamage.GetImpulseStrength() * fImpulseModifier);
    m_xImpactPosForRagdoll = xImpactPosition;


    if (m_pxAnimationHandler != NULL && bPlayDeathAnimNow) {

        PlayDeathAnim(xDamage);
    }

    Sniper2_ClientEntity_PhysicalObject::OnDeath(xDamage);





    if (m_uLowHealthSoundHandle != -1) {

        Asura_Sound_Event_System::Stop(m_uLowHealthSoundHandle, -1.0f, true);
    }

    m_fDeathTimer = 2.0f;
}
