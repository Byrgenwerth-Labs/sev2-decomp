#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Debugging/Asura_Assert.h"
#include "Core/Asura_Handle.h"
#include "Core/Asura_Maths.h"
#include "Core/Maths/Asura_Interpolator.h"
#include "Blackboard/Asura_Blackboard_System.h"
#include "Blackboard/Asura_Blackboard.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_Actor_BrainInterface.h"
#include "Entity/Intangible/Squad/Sniper2_ServerEntity_Squad.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Network/Asura_Guid.h"
#include "Knowledge/Sniper2_Knowledge_System_Actor.h"
#include "Entity/Intangible/Squad/Sniper2_ServerEntity_Squad_Infantry.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Core/Sniper2_Settings.h"
#include "Core/Sniper2_Blackboard_Hash_List.h"
#include "Behaviour/Axon_Behaviour.h"
#include "BehaviourTrees/Axon_BehaviourTree_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/Sniper2_Entity_Property.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/StaticMessages/PhysicalObject/Sniper2_Message_SetAlertState.h"
#include "Entity/StaticMessages/PhysicalObject/Sniper2_Message_SetTargetingPriority.h"
#include "Inventory/Sniper2_InventoryItem_Messages.h"
#include "Inventory/Sniper2_Inventory_HashIDs.h"
#include "Core/Sniper2_Enums.h"
#include "Entity/Asura_Entity.h"
#include "Core/Asura_Any_Type.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/SenseTypes/Axon_Sense_Types.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Core/Asura_Timers.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Movement.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "AI/Asura_Nav_Types.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_CreateTacticalRoute.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_ChangeWeapon.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_FireWeapon.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_ReloadWeapon.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Beahviour_BTA_IncrementTacticalRouteIndex.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_SetKnowledgeState.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_ThrowGrenade.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_FindPositionBehindNode.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_SelectEmergePoint.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_GetSquadTargetingData.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_MountTurret.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_DismountTurret.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_PickupIncapacitatedAI.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_DropIncapacitatedAI.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_ResuscitateIncapacitatedAI.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_PlayerPostGS2.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_SetAtSniperPoint.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_LeaveSniperPoint.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_PassiveSniping.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_AlertSniping.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_PlayDialogue.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_Strafe.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_ReactToGrenade.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_SetFidgetOverride.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_ActiveAvoidance.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_StopMove.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Sniper2_Behaviour_BTC_IsAtEmergePoint.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Sniper2_Behaviour_BTC_CanHear.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Sniper2_Behaviour_BTC_CanChoosePosition.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Sniper2_Behaviour_BTD_Attach.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Sniper2_Behaviour_BTD_LockRescue.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Sniper2_Behaviour_BTD_ModifyTraversal.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Sniper2_Behaviour_BTD_SetFidgetOverride.h"
#include "Behaviour/BehaviourTypes/BT/Managers/Sniper2_Behaviour_BTM_Cover.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_LookAt.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_PlayMove.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Sniper2_Behaviour_BTC_HasThreat.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Sniper2_Behaviour_BTC_LOSCheck.h"
#include "Behaviour/BehaviourTypes/Sniper2_Behaviour_GS2Actor.h"
#include "Behaviour/BehaviourTypes/Sniper2_Behaviour_Movement.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "Core/Asura_Scheduler.h"
#include "Core/Axon_System.h"
#include "Core/Axon_Project_System.h"
#include "Core/Asura_Callback.h"
#include "Entity/AnchorPoint/Sniper2_ServerNode_AnchorPoint.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Hearing_Actor.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Vision_Actor.h"
#include "Animation/Asura_Animation_MarkerPointData.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Physics/Asura_Physics_Broadphase.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "Physics/Asura_Physics_Object.h"
#include "Physics/Asura_Physics_EnvironmentCache.h"
#include "Physics/Asura_Physics_Environment.h"
#include "Physics/Asura_Physics_CCD.h"
#include "Core/Asura_LOS.h"
#include "Entity/PhysicalObject/PhysicsObject/Sniper2_ServerEntity_PhysicsObject.h"
#include "Entity/Container/Sniper2_ServerEntity_Container.h"
#include "Entity/Container/Sniper2_ClientEntity_Container.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Inventory/Items/Sniper2_InventoryItem_Projectile.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ServerEntity_Turret.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Sniper2_BehaviourParams_BTD_ModifyTraversal.h"
#include "Entity/PhysicalObject/Actor/Sniper2_Actor_Messages.h"
#include "Network/Asura_Network.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Items/Weapons/Sniper2_RangedWeapon_ClientEffectsHandler.h"
#include "Knowledge/Sniper2_Knowledge_Settings.h"
#include "BehaviourTrees/Sniper2_BehaviourTree_Types.h"
#include "Core/Asura_Enum_Wrapper.h"
#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Reference.h"
#include "Rendering/Asura_Font_System.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Entity/PhysicalObject/Moves/Asura_Moves.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
#include "AI/Asura_AI_Navigation.h"
#include "Camera/Asura_Camera.h"
#include "Core/Axon_HashIDs.h"
// guess: declared in this file: Axon_Project_Brain.obj is the first object that has them, after every header constant
const unsigned int ls_uAlertStateHeadDebugTextID = 0x688B77E6;
const unsigned int ls_uSquadRoleHeadDebugTextID = 0x61AE738B;
const unsigned int ls_uInitiallyAlertedStateHeadDebugTextID = 0xE37B1994;
const unsigned int uSNIPER2_NEARMISS_OBJECT_GUID_ARRAY_SIZE = 6;
const unsigned int uSNIPER2_NEARMISS_POLY_ARRAY_SIZE = 10;
const unsigned int uSNIPER2_BP_PARAM_AI_IGNORES_WAYPOINT_ZONES = 0x41C7978E;
// data: 0x01A315AC
const char *s_szSniper2AIAlertStateDescription = "Sniper2 AI Alert State";
// data: 0x01A315B0
const char *s_szSniper2AIRouteTypeDescription = "Sniper2 AI Route Type";
// data: 0x01A315B4
const char *s_szSniper2AITouchTypeDescription = "Sniper2 AI Touch Type";
// data: 0x01A315B8
const char *s_szSniper2PosMovementOffsetOperationDescription = "Pos Movement Type";
// data: 0x01A315BC
const char *s_szSniper2OriMovementOffsetOperationDescription = "Ori Movement Type";
// data: 0x01A315C0
const char *s_szSniper2MovementStateDescription = "Movement State";
// data: 0x01A315C4
const char *s_szSniper2MovementSpeedDescription = "Movement Speed";
// data: 0x01A315C8
const char *s_szSniper2AIWeaponTypeDescription = "Weapon Type";
// data: 0x01A315CC
const char *s_szSniper2AIDialogueTypeDescription = "AI Dialogue Type";



// data: 0x019C76FC
static const char *const g_aszSpeed[4] = { "Idle", "Slow", "Medium", "Fast" };







// data: 0x01A315D0
const char *s_aszSniper2AIDialogueTypeStrings[22] = { "Heard Footstep", "Heard Rock", "Heard Weapons Fire", "Spotted Enemy", "Grenade", "Explosion", "Spotted Ally Corpse", "Spotted Ally Death", "Choose To Rescue Ally", "Start Rescue Ally", "Start Search For Player", "Become Incapacitated", "Return To Passive State", "Throw Grenade", "Reloading", "Been Shot", "Death", "Aggressive Chatter", "Start Firing", "Become Alert", "Alert Chatter", "Find Player" };
// data: 0x01A31628
const char *s_aszSniper2AIAlertStateStrings[SNIPER2_ALERT_STATE_NUM_ENTRIES] = { "Passive", "Suspicious", "Alert", "Aggressive" };
// data: 0x01A31638
const char *s_aszSniper2RouteTypeStringsStrings[MAX_ROUTE_TYPES] = { "Direct Route", "Flanking Route" };
// data: 0x01A31640
const char *s_aszSniper2AITouchTypeStrings[SNIPER2_TOUCH_TYPE_NUM_ENTRIES] = { "Collision", "Damage" };
// data: 0x01A31648
const char *s_aszSniper2PosMovementOffsetOperationStrings[4] = { "Ignore Movement Offset", "Add Movement Offset", "Subtract Movement Offset", "Stretch Movement Offset" };
// data: 0x01A31658
const char *s_aszSniper2OriMovementOffsetOperationStrings[4] = { "Ignore Movement Offset", "Add Movement Offset", "Subtract Movement Offset", "Stretch Movement Offset" };
// data: 0x01A31668
const char *s_aszSniper2MovementStateStrings[11] = { "NORMAL", "CROUCH", "PRONE", "COVER_MID", "COVER_LEFT", "COVER_RIGHT", "INCAPACITATED", "PATROL", "CARRY_BODY", "BEING_CARRIED", "CROUCH_HIGH" };
// data: 0x01A31694
const char *s_aszSniper2MovementSpeedStrings[4] = { "MOVESPEED IDLE", "MOVESPEED SLOW", "MOVESPEED MEDIUM", "MOVESPEED FAST" };
// data: 0x01A316A4
const char *s_aszSniper2AIWeaponTypeStrings[SNIPER2_AI_WEAPON_NUM_ENTRIES] = { "Pistol", "MG", "Rifle", "Other" };





















































































































// match: 0x014496C0
Sniper2_SquadTargetingInfo::Sniper2_SquadTargetingInfo() : m_xRole(SNIPER2_SQUADROLE_OTHER, s_uSNIPER2_SQUAD_ROLE_ENUM_HASH), m_uTargetGuid(ASURA_GUID_UNREGISTERED), m_xTargetPosition(Asura_Maths::ZeroVector3)
{
}









// data: 0x01E61EC8
static float dbg_fDefaultTurnLimit = Asura_Maths::DegToRad(90.0f);
// data: 0x01A316B4
static float dvs_fAimingEaseTime = 0.2f;
// data: 0x01A316B8
unsigned int Axon_Project_Brain::s_uPosEvalRenderGuid = ASURA_GUID_UNREGISTERED;







// data: 0x01E61ECC
float Axon_Project_Brain::s_fFriendlyFireHorizontalConeAngle = 10.0f * Asura_Maths::DegToRadConstant;
// data: 0x01E61ED0
float Axon_Project_Brain::s_fFriendlyFireVerticalConeAngle = 10.0f * Asura_Maths::DegToRadConstant;


// data: 0x01A316BC
float Axon_Project_Brain::s_fFriendlyFireRange = 16.0f;
// data: 0x01A316C0
float Axon_Project_Brain::s_fFriendlyFireSineHalfHorizontalConeAngle = 0.0871557444f;
// data: 0x01A316C4
float Axon_Project_Brain::s_fFriendlyFireSineHalfVerticalConeAngle = 0.0871557444f;
// data: 0x01A316C8
unsigned int Axon_Project_Brain::s_auAISkillBPsHashIDs[NUM_AI_SKILL_LEVELS] = { 0x6BA8B285, 0x7EB241E6, 0x942A7A53 };
// data: 0x01E61E38
float Axon_Project_Brain::s_afAISkillLevelHitProbabilities[NUM_AI_SKILL_LEVELS];
// data: 0x01E61E90
bool Axon_Project_Brain::s_bFriendlyFireParamsLoaded = false;
// data: 0x01E61E91
bool Axon_Project_Brain::s_bAISkillLevelProbabilityLoaded = false;


// data: 0x01A316D4
static float s_fMinLookAheadDistance = 0.75f;
// data: 0x01A316D8
static float s_fMaxLookAheadDistance = 3.0f;
// data: 0x01A316DC
static float s_fMaxCharSpeed = 9.0f;
// data: 0x01A316E0
static float dbg_fNearMissProneTargetVerticalOffset = 0.8f;
// data: 0x01A316E4
static float dbg_fNearMissProneTargetHorizontalOffset = 0.4f;
// data: 0x01A316E8
static float dbg_fNearMissTargetCircleRadius = 1.0f;
// data: 0x01A316EC
static float dbg_fIdleAimPosDistFromTurret = 25.0f;
// data: 0x01A316F0
static float dbg_fApproachDistBehindTurretMountPos = -1.5f;
// data: 0x01E61EA8
static float dbg_fMaxAngle = 0.0f;
// data: 0x01E61E44
unsigned int uSNIPER2_COVER_LOW_POPOUT_LEFT;
// data: 0x01E61E48
unsigned int uSNIPER2_COVER_LOW_POPIN_LEFT;
// data: 0x01E61E4C
unsigned int uSNIPER2_COVER_LOW_POPOUT_RIGHT;
// data: 0x01E61E50
unsigned int uSNIPER2_COVER_LOW_POPIN_RIGHT;
// data: 0x01E61E54
unsigned int uSNIPER2_COVER_LOW_POPOUT_BEHIND;
// data: 0x01E61E58
unsigned int uSNIPER2_COVER_LOW_POPIN_BEHIND;
// data: 0x01E61E5C
unsigned int uSNIPER2_COVER_HIGH_POPOUT_LEFT;
// data: 0x01E61E60
unsigned int uSNIPER2_COVER_HIGH_POPIN_LEFT;
// data: 0x01E61E64
unsigned int uSNIPER2_COVER_HIGH_POPOUT_RIGHT;
// data: 0x01E61E68
unsigned int uSNIPER2_COVER_HIGH_POPIN_RIGHT;
// data: 0x01E61E6C
float fSNIPER_LOW_COVER_LEFT_MOVE_AMOUNT_SIDE;
// data: 0x01E61E70
float fSNIPER_LOW_COVER_LEFT_MOVE_AMOUNT_BACK;
// data: 0x01E61E74
float fSNIPER_LOW_COVER_RIGHT_MOVE_AMOUNT_SIDE;
// data: 0x01E61E78
float fSNIPER_LOW_COVER_RIGHT_MOVE_AMOUNT_BACK;
// data: 0x01E61E7C
float fSNIPER_LOW_COVER_BEHIND_MOVE_AMOUNT_BACK;
// data: 0x01E61E80
float fSNIPER_HIGH_COVER_LEFT_MOVE_AMOUNT_SIDE;
// data: 0x01E61E84
float fSNIPER_HIGH_COVER_LEFT_MOVE_AMOUNT_BACK;
// data: 0x01E61E88
float fSNIPER_HIGH_COVER_RIGHT_MOVE_AMOUNT_SIDE;
// data: 0x01E61E8C
float fSNIPER_HIGH_COVER_RIGHT_MOVE_AMOUNT_BACK;

























// match: 0x01449740
Axon_Project_Brain::Axon_Project_Brain(Sniper2_Actor_BrainInterface &xOwnerInterface)
    : Axon_Brain(xOwnerInterface), m_iKnowledgeUpdateHandle(ASURA_INVALID_HANDLE), m_pxKnowledgeSystem(NULL), m_pxBlackboard(NULL), m_xActorInterface(xOwnerInterface), m_pxClientOwnerActor(NULL), m_xCurrentAimDirection(0.0f, 0.0f, 1.0f), m_xDesiredAimDirection(0.0f, 0.0f, 1.0f), m_fMaxAimDirAngularVelocity(Pi), m_fAimingEaseTimer(0.0f), m_xCurrentMovementDirection(0.0f, 0.0f, 1.0f), m_xDesiredMovementDirection(0.0f, 0.0f, 1.0f), m_fMaxMoveDirAngularVelocity(Pi * 40.0f), m_bUseAnimMovement(true), m_fTurnLimit(dbg_fDefaultTurnLimit), m_eWeaponState(WEAPON_STATE_IDLE), m_eWeaponMode(WEAPON_MODE_NORMAL), m_eSkillLevel(AI_SKILL_LEVEL_MEDIUM), m_bNextShotHit(true), m_eAlertState(SNIPER2_ALERT_STATE_PASSIVE), m_bInitiallyAlerted(false), m_iCollisionUpdateHandle(ASURA_INVALID_HANDLE), m_xOldFwdForAimDirReset(Asura_Maths::ZeroVector3), m_bGotOldFwdForAimDirReset(false), m_bContentWithRole(true), m_uActorToRescueGuid(ASURA_GUID_UNREGISTERED), m_bRescuingFromLeft(false), m_bResuscitateOnTheSpot(false), m_uTurretToMountGuid(ASURA_GUID_UNREGISTERED), m_bForcedToMountTurret(false), m_bUseTurretBehaviour(false), m_bRequestDismountTurret(false), m_bIsDismountingTurret(false), m_xForcedTarget(ASURA_GUID_UNREGISTERED, 0), m_xDesiredCoverpoint(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_COVERPOINT), m_xCurrentCoverpoint(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_COVERPOINT), m_xReturnToCoverAnim(0u), m_xDesiredSniperPoint(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_SNIPERPOINT), m_xCurrentSniperPoint(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_SNIPERPOINT), m_uCurrentSniperPoint(ASURA_GUID_UNREGISTERED), m_bAISniperShouldMiss(false), m_uNumInitialMisses(3u), m_fInitialMissesMinRange(30.0f), m_fAlwaysMissHitObjectProbability(50.0f), m_fAlwaysMissHitObjectCooldownTime(10.0f), m_fNearMissMaxRange(2.0f), m_fNearMissHitObjectProbability(25.0f), m_fNearMissHitObjectCooldownTime(20.0f), m_fNearMissHitObjectCooldownTimer(0.0f), m_fNearMissHitPolyProbability(50.0f), m_uNumShotsBeforeRelocate(4u), m_uMinShotsBeforeRelocate(3u), m_uMaxShotsBeforeRelocate(5u), m_fHitProbability(50.0f), m_fHitProbabilityRange(250.0f), m_pxAISniperHitProbabilityDistanceGraph(NULL), m_fSniperTimeDelayBetweenShots(3.0f), m_fSniperTimeShootLastSeenTarget(6.0f), m_fCosineProneSniperMaxAngleToTarget(0.9396f), m_fSniperTimeDelayBetweenGlints(15.0f), m_fSniperTimeSinceLastGlint(0.0f), m_fCosinePlayerLookAngleToSeeGlint(0.906f), m_iCurrentAIRequestedPhysicsObjectType(-1), m_fBurstFireMinPause(1.0f), m_fBurstFireMaxPause(2.0f), m_pxBurstFirePauseVSDistanceGraph(NULL), m_fBurstFireMaxDistance(100.0f), m_fBurstFireTurretMinPause(1.0f), m_fBurstFireTurretMaxPause(2.0f), m_pxBurstFireTurretPauseVSDistanceGraph(NULL), m_fBurstFireTurretMaxDistance(100.0f), m_uFidgetTemplateOverride(static_cast<unsigned int>(-1)), m_bReactingToGrenade(false), m_bActivelyAvoiding(false)
{
    m_pxBlackboard = Asura_Blackboard_System::CreateBBInstance(s_uBLACKBOARD_ACTOR_BRAIN_NAME_HASH);
    m_xDesiredCoverpoint.SetForceClassification(true);
    m_xCurrentCoverpoint.SetForceClassification(true);

    m_xDesiredSniperPoint.SetForceClassification(true);
    m_xCurrentSniperPoint.SetForceClassification(true);

    m_xCollisionAvoider.SetBrain(this);
}

// match: 0x0144A110
Axon_Project_Brain::~Axon_Project_Brain() {
    if (m_pxKnowledgeSystem) {

        delete m_pxKnowledgeSystem;
    }

    if (m_pxBlackboard) {

        delete m_pxBlackboard;
        m_pxBlackboard = NULL;
    }

    if (m_xNavData.m_puRoute) {

        delete [] m_xNavData.m_puRoute;
        m_xNavData.m_puRoute = NULL;
    }
}
// match: 0x0144A320
void Axon_Project_Brain::Initialise()
{
    if (!GetInitialBTHashID()) {

        SetInitialBTHashID(GetActor().GetDefaultBehaviourHash());
    }

    PARENT::Initialise();

    m_pxKnowledgeSystem = CreateKnowledgeSystem();
    if (m_pxKnowledgeSystem) {

        m_pxKnowledgeSystem->Initialise();
    }

    m_xNavData.m_puRoute = NULL;
    m_xNavData.m_uCurrentRouteSegmentIndex = 0u;
    m_xNavData.m_uNearestTacticalNode = ASURA_GUID_UNREGISTERED;
    m_xNavData.m_uDestinationTacticalNode = ASURA_GUID_UNREGISTERED;
    m_xNavData.m_uRouteLength = 0u;
}
// match: 0x0144A4F0
void Axon_Project_Brain::PostLoadInitialise()
{

    if (m_iCurrentAIRequestedPhysicsObjectType != -1 && m_xOwnerPhyObjTypeStack.GetSize() > 0u) {

        SetOwnerPhysicsObjectType(m_iCurrentAIRequestedPhysicsObjectType);
        m_iCurrentAIRequestedPhysicsObjectType = -1;
    }

    PARENT::PostLoadInitialise();
    UpdateClientActorPointer();

    ResetOrientationToActorOrientation();
    ResetMovementDirection();
}
// match: 0x0144A5C0
void Axon_Project_Brain::OnActivate()
{
    PARENT::OnActivate();

    UpdateClientActorPointer();

    GenerateNumShotsBeforeRelocateFromMinMax();

    AddToSquad();

    Asura_Vector_3 xFwd = GetActor().GetOrientation().GetColumn2();
    xFwd.Normalise();

}
// match: 0x0144A780
void Axon_Project_Brain::AddToSquad()
{
    Sniper2_ServerEntity_Squad_Infantry *pxSquad = NULL;


    if (GetActor().GetSquadGuid() != ASURA_GUID_UNREGISTERED) {

        pxSquad = Sniper2_ServerEntity_Squad_Infantry::FindEntity(GetActor().GetSquadGuid(), true);
        ASURA_ASSERTF(pxSquad, "Axon_Project_Brain::AddToSquad(): squad %u not found", GetActor().GetSquadGuid());

    } else {

        pxSquad = Sniper2_ServerEntity_Squad_Infantry::GetDefaultSquad(GetActor().GetAllegianceBPHashID());
        ASURA_ASSERTF(pxSquad, "Axon_Project_Brain::AddToSquad(): default squad for actor allegiance 0x%08X not found", GetActor().GetAllegianceBPHashID());
    }

    if (pxSquad) {

        if (pxSquad->CanBeAddedToThisSquad(GetOwnerGuid())) {

            if (!pxSquad->IsMemberOfSquad(GetOwnerGuid())) {

                pxSquad->AddMember(GetOwnerGuid());
            }

        } else {

            ASURA_ASSERTF(false, "Axon_Project_Brain::AddToSquad(): failed to add actor %u to squad %u", GetOwnerGuid(), pxSquad->GetGuid());
        }
    }
}
// match: 0x0144AAE0
void Axon_Project_Brain::OnDeactivate()
{
    PARENT::OnDeactivate();


    if (GetActorToRescueGuid() != ASURA_GUID_UNREGISTERED) {

        Sniper2_ServerEntity_Actor *pxServerActorToRescue = Sniper2_ServerEntity_Actor::FindEntity(GetActorToRescueGuid());

        if (pxServerActorToRescue) {

            ClearMemberVariablesInRescuedActor();


            pxServerActorToRescue->ZeroIncapacitatedTimer();
        }


        Sniper2_ClientEntity_Actor *pxOurClientActor = Sniper2_ClientEntity_Actor::FindEntity(GetActor().GetGuid());
        if (pxOurClientActor) {

            pxOurClientActor->SetCarryingBodyGuid(ASURA_GUID_UNREGISTERED);
            pxOurClientActor->SetIsCarryingBody(false);
        }
    }

    if (GetActor().IsDead()) {

        RemoveFromSquad();
    }

    if (GetActorKnowledgeSystem()) {

        GetActorKnowledgeSystem()->OnPause();
    }
}
// match: 0x0144AD40
void Axon_Project_Brain::OnPause()
{
    PARENT::OnPause();

    if (GetActorKnowledgeSystem()) {

        GetActorKnowledgeSystem()->OnPause();
    }
}
// match: 0x0144ADB0
void Axon_Project_Brain::RemoveFromSquad()
{
    Sniper2_ServerEntity_Squad_Infantry *pxSquad = GetSquad();

    if (pxSquad) {

        pxSquad->RemoveMember(GetOwnerGuid());

    } else {

        ASURA_ASSERTF(Asura_Entity_System::IsDestroyingAllEntities(), "Axon_Project_Brain :: RemoveToSquad - Could not remove actor to squad");
    }
}
// match: 0x0144AEC0
void Axon_Project_Brain::Shutdown()
{
    if (m_pxKnowledgeSystem) {

        m_pxKnowledgeSystem->Shutdown();
    }


    DestroyList();


    PARENT::Shutdown();

    if (m_xNavData.m_puRoute) {

        delete [] m_xNavData.m_puRoute;
        m_xNavData.m_puRoute = NULL;
    }

    m_xNavData.m_uCurrentRouteSegmentIndex = 0u;
    m_xNavData.m_uNearestTacticalNode = ASURA_GUID_UNREGISTERED;
    m_xNavData.m_uDestinationTacticalNode = ASURA_GUID_UNREGISTERED;
    m_xNavData.m_uRouteLength = 0u;
}
// match: 0x0144AFE0
void Axon_Project_Brain::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    PARENT::InitialiseFromBlueprint(xBlueprint);

    if (m_pxKnowledgeSystem) {

        m_pxKnowledgeSystem->InitialiseFromBlueprint(xBlueprint);
    }

    m_fBurstFireMinPause = xBlueprint.GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_ACTOR_BURSTFIRE_MIN_PAUSE, 1.0f);
    m_fBurstFireMaxPause = xBlueprint.GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_ACTOR_BURSTFIRE_MAX_PAUSE, 2.0f);

    m_fBurstFireTurretMinPause = xBlueprint.GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_ACTOR_BURSTFIRE_TURRET_MIN_PAUSE, 1.0f);
    m_fBurstFireTurretMaxPause = xBlueprint.GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_ACTOR_BURSTFIRE_TURRET_MAX_PAUSE, 2.0f);


    m_fBurstFireMaxDistance = xBlueprint.GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_ACTOR_BURSTFIRE_MAX_DISTANCE, 100.0f);
    if (m_fBurstFireMaxDistance == 0.0f) {

        ASURA_ASSERT(false, "BP Parameter AI.BurstFire.MaxDistance appears to be zero. Please fix");
        m_fBurstFireMaxDistance = 100.0f;
    }

    const unsigned int uPauseVSDistanceGraphID = xBlueprint.GetParameterAsHash(uSNIPER2_BP_PARAM_AI_ACTOR_BURSTFIRE_PAUSE_VS_DISTANCE, 0u);


    m_pxBurstFirePauseVSDistanceGraph = uPauseVSDistanceGraphID ? Asura_Blueprint_System::GetGraph<Asura_Vector_2>(uSNIPER2_BP_TYPE_ACTOR_BLUEPRINT_HASH, uPauseVSDistanceGraphID) : NULL;

    m_fBurstFireTurretMaxDistance = xBlueprint.GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_ACTOR_BURSTFIRE_TURRET_MAX_DISTANCE, 100.0f);
    if (m_fBurstFireTurretMaxDistance == 0.0f) {

        ASURA_ASSERT(false, "BP Parameter AI.BurstFireTurret.MaxDistance appears to be zero. Please fix");
        m_fBurstFireTurretMaxDistance = 100.0f;
    }

    const unsigned int uTurretPauseVSDistanceGraphID = xBlueprint.GetParameterAsHash(uSNIPER2_BP_PARAM_AI_ACTOR_BURSTFIRE_TURRET_PAUSE_VS_DISTANCE, 0u);


    m_pxBurstFireTurretPauseVSDistanceGraph = uTurretPauseVSDistanceGraphID ? Asura_Blueprint_System::GetGraph<Asura_Vector_2>(uSNIPER2_BP_TYPE_ACTOR_BLUEPRINT_HASH, uTurretPauseVSDistanceGraphID) : NULL;



    unsigned int uAISniperSkillLevelHashID = xBlueprint.GetParameterAsHash(uSNIPER2_BP_PARAM_AI_ACTOR_SNIPER_SKILL_LEVEL, 0u);

    if (uAISniperSkillLevelHashID) {

        const Asura_Blueprint *pxAISniperSkillLevelBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(uSNIPER2_BP_TYPE_AI_BLUEPRINT_HASH, uAISniperSkillLevelHashID);

        if (pxAISniperSkillLevelBlueprint) {


            m_uNumInitialMisses = pxAISniperSkillLevelBlueprint->GetParameterAsUInt(uSNIPER2_BP_PARAM_AI_SKILL_NUM_INITIAL_MISSES, 3u);
            m_fInitialMissesMinRange = pxAISniperSkillLevelBlueprint->GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_SKILL_INITIAL_MISSES_MIN_RANGE, 30.0f);


            m_fAlwaysMissHitObjectProbability = pxAISniperSkillLevelBlueprint->GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_SKILL_ALWAYS_MISS_HIT_OBJECT_PROBABILITY, 50.0f);
            m_fAlwaysMissHitObjectCooldownTime = pxAISniperSkillLevelBlueprint->GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_SKILL_ALWAYS_MISS_HIT_OBJECT_COOLDOWN_TIME, 10.0f);


            m_fNearMissMaxRange = pxAISniperSkillLevelBlueprint->GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_SKILL_NEAR_MISS_MAX_RANGE, 2.0f);


            m_fNearMissHitObjectProbability = pxAISniperSkillLevelBlueprint->GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_SKILL_NEAR_MISS_HIT_OBJECT_PROBABILITY, 25.0f);
            m_fNearMissHitObjectCooldownTime = pxAISniperSkillLevelBlueprint->GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_SKILL_NEAR_MISS_HIT_OBJECT_COOLDOWN_TIME, 20.0f);


            m_fNearMissHitPolyProbability = pxAISniperSkillLevelBlueprint->GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_SKILL_NEAR_MISS_HIT_POLY_PROBABILITY, 50.0f);


            m_fHitProbability = pxAISniperSkillLevelBlueprint->GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_SKILL_HIT_PROBABILITY, 0.5f);
            m_fHitProbabilityRange = pxAISniperSkillLevelBlueprint->GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_SKILL_HIT_PROBABILITY_RANGE, 250.0f);

            const unsigned int uHitProbabilityDistanceGraphID = pxAISniperSkillLevelBlueprint->GetParameterAsHash(uSNIPER2_BP_PARAM_AI_SKILL_HIT_PROBABILITY_DISTANCE_GRAPH, 0u);


            m_pxAISniperHitProbabilityDistanceGraph = uHitProbabilityDistanceGraphID ? Asura_Blueprint_System::GetGraph<float>(uSNIPER2_BP_TYPE_AI_BLUEPRINT_HASH, uHitProbabilityDistanceGraphID) : NULL;



            int iSniperNumMissesToAdd = 0;
            float fSniperHitChanceScale = 1.0f;


            const Asura_Blueprint *pxAIDiff = Sniper2_Settings::GetDifficultyBPAI();
            if (pxAIDiff) {

                iSniperNumMissesToAdd = Sniper2_Blueprint_Helpers::GetParameterAsInt(pxAIDiff, uSNIPER2_BLUEPRINT_PARAM_DIFFICULTY_AI_SNIPERNUMMISSESTOADD, 0);
                fSniperHitChanceScale = Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxAIDiff, uSNIPER2_BLUEPRINT_PARAM_DIFFICULTY_AI_SNIPERHITCHANCESCALE, 1.0f);
            }


            m_fHitProbability *= fSniperHitChanceScale;


            int iNumInitialMisses = m_uNumInitialMisses;

            if (iNumInitialMisses + iSniperNumMissesToAdd >= 0) {

                m_uNumInitialMisses = iNumInitialMisses + iSniperNumMissesToAdd;

            } else {

                ASURA_ASSERT(false, "SniperNumMissesToAdd in Game Difficulty BP, when added to Sniper Num Initial Misses results in value less than zero, please FIX");
            }

            m_uMinShotsBeforeRelocate = pxAISniperSkillLevelBlueprint->GetParameterAsUInt(uSNIPER2_BP_PARAM_AI_SKILL_MIN_SHOTS_BEFORE_RELOCATE, 3u);
            m_uMaxShotsBeforeRelocate = pxAISniperSkillLevelBlueprint->GetParameterAsUInt(uSNIPER2_BP_PARAM_AI_SKILL_MAX_SHOTS_BEFORE_RELOCATE, 5u);

            m_fSniperTimeDelayBetweenShots = pxAISniperSkillLevelBlueprint->GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_SKILL_TIME_DELAY_BETWEEN_SHOTS, 4.0f);

            if (m_fSniperTimeDelayBetweenShots < 2.0f) {

                m_fSniperTimeDelayBetweenShots = 2.0f;
                ASURA_ASSERT(false, "Time Delay between shots for snipers should not be below 2 seconds, or else anim problems arise");
            }


            m_fSniperTimeShootLastSeenTarget = pxAISniperSkillLevelBlueprint->GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_SKILL_TIME_SHOOT_LAST_SEEN_TARGET, 6.0f);

            const float fProneSniperMaxAngleToTarget = pxAISniperSkillLevelBlueprint->GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_SKILL_PRONE_SNIPER_MAX_ANGLE_TO_TARGET, 20.0f);
            m_fCosineProneSniperMaxAngleToTarget = Asura_Maths::Cosine(Asura_Maths::DegToRad(fProneSniperMaxAngleToTarget));

            m_fSniperTimeDelayBetweenGlints = pxAISniperSkillLevelBlueprint->GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_SKILL_TIME_DELAY_BETWEEN_GLINTS, 15.0f);


            m_fSniperTimeSinceLastGlint = Asura_Random::GetFloat(m_fSniperTimeDelayBetweenGlints * 0.3f, m_fSniperTimeDelayBetweenGlints);

            const float fPlayerLookAngleToSeeGlint = pxAISniperSkillLevelBlueprint->GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_SKILL_PLAYER_LOOK_ANGLE_TO_SEE_GLINT, 25.0f);
            m_fCosinePlayerLookAngleToSeeGlint = Asura_Maths::Cosine(Asura_Maths::DegToRad(fPlayerLookAngleToSeeGlint));
        }
    }


    if (!s_bFriendlyFireParamsLoaded) {

        const Asura_Blueprint *pxAIFriendlyFireBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(uSNIPER2_BP_TYPE_AI_BLUEPRINT_HASH, uSNIPER2_BP_NAME_AI_FRIENDLY_FIRE_TEST);
        ASURA_ASSERT(pxAIFriendlyFireBlueprint, "Missing FriendlyFireTest Blueprint under AI BP");

        if (pxAIFriendlyFireBlueprint) {

            s_fFriendlyFireRange = pxAIFriendlyFireBlueprint->GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_FF_RANGE, 16.0f);
            s_fFriendlyFireHorizontalConeAngle = Asura_Maths::DegToRad(pxAIFriendlyFireBlueprint->GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_FF_HORIZONTAL_CONE_ANGLE, 10.0f));
            s_fFriendlyFireVerticalConeAngle = Asura_Maths::DegToRad(pxAIFriendlyFireBlueprint->GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_FF_VERICAL_CONE_ANGLE, 10.0f));


            s_fFriendlyFireSineHalfHorizontalConeAngle = Asura_Maths::Sine(s_fFriendlyFireHorizontalConeAngle / 2.0f);
            s_fFriendlyFireSineHalfVerticalConeAngle = Asura_Maths::Sine(s_fFriendlyFireVerticalConeAngle / 2.0f);
        }
    }




    if (!s_bAISkillLevelProbabilityLoaded) {

        for (unsigned int u = 0u; u < NUM_AI_SKILL_LEVELS; ++u) {

            const Asura_Blueprint *pxAISkillBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(uSNIPER2_BP_TYPE_AI_BLUEPRINT_HASH, s_auAISkillBPsHashIDs[u]);
            ASURA_ASSERT(pxAISkillBlueprint, "Missing AI Skill Blueprint");

            if (pxAISkillBlueprint) {

                s_afAISkillLevelHitProbabilities[u] = pxAISkillBlueprint->GetParameterAsFloat(uSNIPER2_BP_PARAM_AI_SKILL_HIT_PROBABILITY, 0.5f);
            }
        }

        s_bAISkillLevelProbabilityLoaded = true;
    }


    if (xBlueprint.GetParameterAsBool(uSNIPER2_BP_PARAM_AI_IGNORES_WAYPOINT_ZONES, false)) {

        m_xTestParams.m_uPathfinderFlags |= ASURA_AI_PATHFINDER_FLAGS_IGNOREZONES;

    } else {

        m_xTestParams.m_uPathfinderFlags &= ~ASURA_AI_PATHFINDER_FLAGS_IGNOREZONES;
    }
















    m_eSkillLevel = AI_SKILL_LEVEL_HIGH;
}
// match: 0x0144BD00
void Axon_Project_Brain::CreateInitialBehaviours()
{


    if (GetInitialBTHashID() == 0x835B3095) {

        SetInitialBTHashID(0x4F4A5C84);
    }

    PARENT::CreateInitialBehaviours();

    if (IsOnGamescene()) {

        m_bShouldSaveBehaviours = true;
    }
}
// match: 0x0144BDD0
void Axon_Project_Brain::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    if (m_bShouldSaveBehaviours) {

        Axon_Behaviour *pxTopBehaviour = m_pxFirstBehaviour;
        while (pxTopBehaviour) {

            CullInactiveReferences(pxTopBehaviour);

            pxTopBehaviour = pxTopBehaviour->GetStackChild();
        }
    }

    PARENT::WriteToChunkStream(xStream);

    if (m_pxBlackboard) {

        xStream << true;
        m_pxBlackboard->WriteToChunkStream(xStream);

    } else {

        xStream << false;
    }

    xStream << static_cast<unsigned int>(m_eSkillLevel);
    xStream << m_bNextShotHit;


    xStream << m_uCurrentSniperPoint;

    xStream << m_uNumInitialMisses;
    xStream << m_uNumShotsBeforeRelocate;

    xStream << m_iCurrentAIRequestedPhysicsObjectType;

    xStream << m_xForcedTarget.m_uGuid;
    xStream << m_xForcedTarget.m_iUserData;

    xStream << m_uFidgetTemplateOverride;

    Asura_WriteToStream_Enum_Wrapper<SNIPER2_AI_ALERT_STATE> xAlertStateWrapper(m_eAlertState);
    xStream << xAlertStateWrapper;

    xStream << m_bInitiallyAlerted;

    xStream << m_bContentWithRole;
    xStream << m_xDesiredTargetingInfo.m_uTargetGuid;
    xStream << m_xDesiredTargetingInfo.m_xRole.m_iValue;
    xStream << m_xDesiredTargetingInfo.m_xRole.m_uTypeHashID;
    xStream << m_xDesiredTargetingInfo.m_xTargetPosition;

    xStream << m_uTurretToMountGuid;
    xStream << m_bForcedToMountTurret;
    xStream << m_bUseTurretBehaviour;

    if (!m_bShouldSaveBehaviours && m_pxFirstBehaviour) {


        xStream << m_pxFirstBehaviour->GetBTHashID();

    } else {

        xStream << 0u;
    }

    if (GetActorKnowledgeSystem()) {

        xStream << true;
        GetActorKnowledgeSystem()->WriteToChunkStream(xStream);

    } else {

        xStream << false;
    }
}

// match: 0x0144C1C0
void Axon_Project_Brain::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    Asura_Chunk_Stream_ReadHelper<1> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Axon_Project_Brain::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    unsigned int uInitialBTHashID = GetInitialBTHashID();
    xReadHelper.ReadOld(1, 3, uInitialBTHashID);
    SetInitialBTHashID(uInitialBTHashID);

    bool bBlackboardStreamed;
    xReadHelper.Read(2, bBlackboardStreamed, false);
    if (bBlackboardStreamed) {




        Asura_Blackboard *pxBlackboard = new Asura_Blackboard;
        if (pxBlackboard) {

            pxBlackboard->ReadFromChunkStream(xStream);

        }


        delete m_pxBlackboard;
        m_pxBlackboard = pxBlackboard;
    }


    float fTimeSinceLastDamaged;
    xReadHelper.ReadOld(4, 7, fTimeSinceLastDamaged);

    unsigned int uSkillLevel = AI_SKILL_LEVEL_LOW;
    xReadHelper.Read(4, uSkillLevel);
    m_eSkillLevel = static_cast<AI_SKILL_LEVELS>(uSkillLevel);

    xReadHelper.Read(5, m_bNextShotHit);

    bool bIsAiming;
    xReadHelper.ReadOld(6, 7, bIsAiming);

    xReadHelper.Read(8, m_uCurrentSniperPoint);
    m_xCurrentSniperPoint.m_uGuid = m_uCurrentSniperPoint;

    xReadHelper.Read(8, m_uNumInitialMisses);
    xReadHelper.Read(8, m_uNumShotsBeforeRelocate);

    xReadHelper.Read(8, m_iCurrentAIRequestedPhysicsObjectType);

    xReadHelper.Read(9, m_xForcedTarget.m_uGuid);
    xReadHelper.Read(9, m_xForcedTarget.m_iUserData);

    xReadHelper.Read(10, m_uFidgetTemplateOverride);

    Asura_ReadFromStream_Enum_Wrapper<SNIPER2_AI_ALERT_STATE> xAlertStateWrapper(m_eAlertState);
    xReadHelper.Read(11, xAlertStateWrapper);

    xReadHelper.Read(11, m_bInitiallyAlerted);

    xReadHelper.Read(11, m_bContentWithRole);
    xReadHelper.Read(11, m_xDesiredTargetingInfo.m_uTargetGuid);
    xReadHelper.Read(11, m_xDesiredTargetingInfo.m_xRole.m_iValue);
    xReadHelper.Read(11, m_xDesiredTargetingInfo.m_xRole.m_uTypeHashID);
    xReadHelper.Read(11, m_xDesiredTargetingInfo.m_xTargetPosition);

    xReadHelper.Read(11, m_uTurretToMountGuid);
    xReadHelper.Read(11, m_bForcedToMountTurret);
    xReadHelper.Read(11, m_bUseTurretBehaviour);

    unsigned int uBTHash;
    xReadHelper.Read(11, uBTHash, 0u);
    if (uBTHash) {

        Axon_BehaviourTree *pxTree = Axon_BehaviourTree_System::GetBT(uBTHash);
        if (pxTree) {




            CreateAndPushBehaviourTree(uBTHash, true);
        }
    }

    bool bKnowledgeDataSaved;
    xReadHelper.Read(11, bKnowledgeDataSaved, false);
    if (bKnowledgeDataSaved) {

        ASURA_ASSERT(GetActorKnowledgeSystem(), "No knowledge system created at restore time; unable to restore data. This might leave the chunk stream in a dodgy state.");
        if (GetActorKnowledgeSystem()) {

            GetActorKnowledgeSystem()->ReadFromChunkStream(xStream);
        }
    }
}
// match: 0x0144C8C0
bool Axon_Project_Brain::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {

        case SNIPER2_MSGID_ITEM_BEGIN_IDLING: {

            const Sniper2_Message_InventoryItem_BeginUsing *pxData = static_cast<const Sniper2_Message_InventoryItem_BeginUsing *>(pxMessage->GetData());
            // guess: the test on the usage type; its comparison left no code
            // RULE-EXCEPTION: R17, a body compiled out: the call at +0x84 has no use of its result left, L1033 to L1048 have no code
            if (pxData && pxData->GetGroupHash() == uSNIPER2_INVENTORY_GROUPHASH_WEAPON && pxData->GetUsageType()) {














            }

            return true;
        }

        case SNIPER2_MSGID_SET_ALERT_STATE: {

            const Sniper2_Message_SetAlertState *pxData = static_cast<const Sniper2_Message_SetAlertState *>(pxMessage->GetData());
            if (pxData && pxData->GetAlertState() != GetAlertState()) {

                Asura_Enum_Wrapper xWrapper(pxData->GetAlertState(), s_uSNIPER2_AI_ALERT_STATE_ENUM_HASH);
                SetProperty(SNIPER2_ENT_PROP_AI_ALERT_STATE, Asura_Any_Type(xWrapper), Asura_Any_Type::s_xEmpty);
                CreateInitialKnowledge(pxData->IsPlayerKnowledge());

            }

            m_bInitiallyAlerted = false;

            return true;
        }

        case SNIPER2_MSGID_SET_TARGETING_PRIORITY: {

            const Sniper2_Message_SetTargetingPriority *pxData = static_cast<const Sniper2_Message_SetTargetingPriority *>(pxMessage->GetData());
            if (pxData) {


                if (pxData->GetTargetingPriority() == Sniper2_Message_SetTargetingPriority::SNIPER2_TARGETING_PRIORITISE) {







                    const unsigned int uSpecificTargetGuid = pxData->GetTargetType() == Sniper2_Message_SetTargetingPriority::SNIPER2_TARGET_TYPE_SPECIFICGUID ? pxData->GetSpecificGuid() : ASURA_GUID_UNREGISTERED;





                    const Asura_Entity_Server *pxSpecificTarget = uSpecificTargetGuid == ASURA_GUID_UNREGISTERED ? NULL : Asura_Entity_Server::FindEntity(uSpecificTargetGuid, true);


                    const bool bSpecificTargetIsASquad = pxSpecificTarget && pxSpecificTarget->GetClassification() == SNIPER2_ENTITYCLASS_SQUAD_INFANTRY;



                    if (bSpecificTargetIsASquad) {

                        Asura_GuidAndUserData xForcedTarget(ASURA_GUID_UNREGISTERED, 0);
                        SetProperty(SNIPER2_ENT_PROP_AI_FORCED_TARGET, Asura_Any_Type(xForcedTarget), Asura_Any_Type::s_xEmpty);

                    } else {

                        unsigned int uClassification = 0;
                        bool bSpecificTargetOK = true;

                        if (pxSpecificTarget) {

                            uClassification = pxSpecificTarget->GetClassification();

                            Asura_Any_Type xAnyType;
                            Asura_Vector_3 xSpecificTargetPos(Asura_Maths::ZeroVector3);

                            if (!pxSpecificTarget->GetProperty(ASURA_ENT_PROP_POSITION, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo(xSpecificTargetPos)) {

                                bSpecificTargetOK = false;
                            }
                        }

                        if (!bSpecificTargetOK) {

                            ASURA_ASSERTF(false, "SetTargetingPriority: Specific Guid %u does not have Positional Data, cant target it!!", uSpecificTargetGuid);

                        } else {

                            Asura_GuidAndUserData xForcedTarget(uSpecificTargetGuid, uClassification);
                            SetProperty(SNIPER2_ENT_PROP_AI_FORCED_TARGET, Asura_Any_Type(xForcedTarget), Asura_Any_Type::s_xEmpty);
                        }
                    }

                } else {

                    if (pxData->GetTargetingPriority() == Sniper2_Message_SetTargetingPriority::SNIPER2_TARGETING_IGNORE) {

                        Asura_GuidAndUserData xForcedTarget(ASURA_GUID_UNREGISTERED, 0);
                        SetProperty(SNIPER2_ENT_PROP_AI_FORCED_TARGET, Asura_Any_Type(xForcedTarget), Asura_Any_Type::s_xEmpty);

                    } else {

                        ASURA_ASSERT(false, "Axon_Project_Brain::HandleMessage - SNIPER2_MSGID_SET_TARGETING_PRIORITY, has a new type of targeting priority been added?");
                    }
                }
            }
            break;
        }
    }




    bool bKnowledgeReturnValue = false;

    if (m_pxKnowledgeSystem) {

        bKnowledgeReturnValue = m_pxKnowledgeSystem->HandleMessage(pxMessage);
    }


    switch (pxMessage->GetMsgID()) {

        case SNIPER2_MSGID_ITEM_BEGIN_USING:
        case SNIPER2_MSGID_ITEM_BEGIN_IDLING:

            return true;
        default: break;
    }

    return PARENT::HandleMessage(pxMessage) || bKnowledgeReturnValue;
}
// match: 0x0144D250
void Axon_Project_Brain::DoPerFrameUpdate(const float fTimeslice)
{
    UpdateClientActorPointer();

    DoKnowledgePerFrameUpdate(fTimeslice);

    PARENT::DoPerFrameUpdate(fTimeslice);

    UpdateAimDirection(fTimeslice);

    if (m_bPaused || !m_bActive) {

        return;
    }

    UpdateMovementDirection(fTimeslice);

    UpdateShouldUseTurretBehaviour();

    if (GetActorToRescueGuid() != ASURA_GUID_UNREGISTERED) {

        Sniper2_ServerEntity_Actor *pxServerActorToRescue = Sniper2_ServerEntity_Actor::FindEntity(GetActorToRescueGuid());

        if (!pxServerActorToRescue || pxServerActorToRescue->IsDead()) {

            ClearMemberVariablesInRescuedActor();


            Sniper2_ClientEntity_Actor *pxOurClientActor = GetClientActor();
            if (pxOurClientActor) {

                pxOurClientActor->SetCarryingBodyGuid(ASURA_GUID_UNREGISTERED);
                pxOurClientActor->SetIsCarryingBody(false);
            }
        }
    }


    if (m_fNearMissHitObjectCooldownTimer > 0.0f) {

        m_fNearMissHitObjectCooldownTimer -= fTimeslice;
    }

    m_fSniperTimeSinceLastGlint -= fTimeslice;





    m_bShouldSaveBehaviours = IsOnGamescene();













}
// match: 0x0144D460
void Axon_Project_Brain::UpdateKnowledge(const float fTimeslice)
{
    if (m_pxKnowledgeSystem) {

        m_pxKnowledgeSystem->Update(fTimeslice);
    }
}
// match: 0x0144D4F0
void Axon_Project_Brain::DoKnowledgePerFrameUpdate(const float fTimeslice)
{
    if (m_pxKnowledgeSystem) {

        m_pxKnowledgeSystem->PerFrameUpdate(fTimeslice);
    }
}
// match: 0x0144D580
void Axon_Project_Brain::CreateAndActivateInitialBehaviourTree()
{
    CreateAndPushBehaviourTree(GetInitialBTHashID(), true);
}
// match: 0x0144D600
bool Axon_Project_Brain::GetCurrentThreatVisible() const
{
    if (GetActorKnowledgeSystem() && GetActorKnowledgeSystem()->GetBestKnowledge()) {

        const Sniper2_Knowledge *pxKnowledge = GetActorKnowledgeSystem()->GetBestKnowledge();

        if (pxKnowledge->m_iSenseID == AXON_SENSE_TYPE_VISION && pxKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_CURRENT) {

            return true;
        }
    }

    return false;
}
// match: 0x0144D6F0
void Axon_Project_Brain::CreateAndPushNewBehaviourTree(const unsigned int uBTHashID)
{
    CreateAndPushBehaviourTree(uBTHashID, true);
}
// match: 0x0144D750
void Axon_Project_Brain::UpdateAimDirection(const float fTimeslice)
{


    Sniper2_ClientEntity_Actor *pxClientActor = GetClientActor();

    if (!pxClientActor) {

        m_xCurrentAimDirection = m_xDesiredAimDirection;
        GetActor().SetAimDirection(m_xDesiredAimDirection);
        return;
    }

    Asura_Vector_3 xAimDir(m_xDesiredAimDirection);

    switch (pxClientActor->GetAimDirectionUsage()) {

        case Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET: {

            Asura_Vector_3 xFwd = pxClientActor->GetCurrentOrientation().GetColumn2();

            Asura_Quat xRot;
            Asura_Vector_3 xAxis;

            if (m_bGotOldFwdForAimDirReset) {

                xRot.RotationFromAToB(m_xOldFwdForAimDirReset, xFwd);
                xAimDir = xRot.RotateVector(xAimDir);
            }

            m_xOldFwdForAimDirReset = xFwd;
            m_bGotOldFwdForAimDirReset = true;

            xRot.RotationFromAToB(xAimDir, xFwd);
            float fAngle = xRot.ToRotation(xAxis);
            float fMaxAngle = pxClientActor->GetAimDirectionAngVel() * Asura_Timers::GetGameTimeSlice();

            fAngle = Asura_Maths::ClampToRange(fAngle, -fMaxAngle, fMaxAngle);
            xRot.FromRotation(fAngle, xAxis);
            xAimDir = xRot.RotateVector(xAimDir);
            xAimDir.Normalise();
            m_xCurrentAimDirection = xAimDir;
            SetLookDirection(xAimDir, s_xStandardSetParams);
            ResetMovementDirection();

            break;
        }
        default: {



            m_bGotOldFwdForAimDirReset = false;
            m_xCurrentAimDirection = m_xDesiredAimDirection;

        }
    }

    GetActor().SetAimDirection(m_xDesiredAimDirection);
    Asura_AVector3 xNewAimDir(m_xDesiredAimDirection);
    pxClientActor->SetAimDirection(xNewAimDir, -1.0f);

}


// match: 0x0144DD60
void Axon_Project_Brain::GetOrientation(Asura_Matrix_3x3 &xOrientation) const
{
    Asura_Maths::OrientationFromDirection(xOrientation, m_xCurrentAimDirection);
}









// match: 0x0144DDD0
void Axon_Project_Brain::SetOrientation(const Asura_Matrix_3x3 &xOrientation, const Axon_Brain::SetParams &xSetParams)
{










    PARENT::SetOrientation(xOrientation, xSetParams);
}
// match: 0x0144DE30
void Axon_Project_Brain::SetOrientation(const Asura_Vector_3 &xForwardDirection, const Axon_Brain::SetParams &xSetParams)
{

    if (xSetParams.m_bForce || IsPosAndOriContextHigherPriority(m_uCurrentLookContext, xSetParams.m_uContext)) {

        m_uCurrentLookContext = xSetParams.m_uContext;
        m_xDesiredAimDirection = xForwardDirection;
        if (xSetParams.m_bForce) {

            m_xCurrentAimDirection = m_xDesiredAimDirection;
        }
    }
}

// match: 0x0144DF10
void Axon_Project_Brain::ResetOrientationToActorOrientation()
{
    const Asura_Matrix_3x3 &xOrientation = GetActor().GetOrientation();
    Axon_Brain::SetParams xForceParam(true, 0u);

    SetOrientation(xOrientation, xForceParam);
    m_xDesiredAimDirection = xOrientation.GetColumn2();
    m_xCurrentAimDirection = xOrientation.GetColumn2();
}
// match: 0x0144E0D0
void Axon_Project_Brain::GetLookDirection(Asura_Vector_3 &xDirection) const
{
    m_xOwnerInterface.GetLookDirection(xDirection);
}
// match: 0x0144E140
void Axon_Project_Brain::SetLookDirection(const Asura_Vector_3 &xDirection, const Axon_Brain::SetParams &xSetParams)
{
    if (m_pxClientOwnerActor && m_pxClientOwnerActor->GetMovementSystem() && m_pxClientOwnerActor->GetMovementSystem()->GetCurrentMove()) {



        m_xDesiredAimDirection = xDirection;

        return;
    }

    if (xDirection.ApproximatelyEquals(Asura_Maths::ZeroVector3)) {

        return;
    }

    if (!xSetParams.m_bForce && !IsPosAndOriContextHigherPriority(m_uCurrentLookContext, xSetParams.m_uContext)) {

        return;
    }

    Asura_Vector_3 xNormalisedAimDirection(xDirection);
    xNormalisedAimDirection.Normalise();



















    m_xDesiredAimDirection = xNormalisedAimDirection;
    m_uCurrentLookContext = xSetParams.m_uContext;
}
// match: 0x0144E330
void Axon_Project_Brain::SetLookPosition(const Asura_Vector_3 &xPosition, const Axon_Brain::SetParams &xSetParams)
{

    Asura_Vector_3 xCurrentPosition;
    m_xOwnerInterface.GetPosition(xCurrentPosition, 0u);
    Asura_Vector_3 xVecToTarget = xPosition - xCurrentPosition;
    xVecToTarget.Normalise();
    m_xDesiredAimDirection = xVecToTarget;

}

// match: 0x0144E450
void Axon_Project_Brain::ForceMovementDirection(const Asura_Vector_3 &xMovementDirection)
{
    ASURA_ASSERT(!xMovementDirection.ApproximatelyEquals( Asura_Maths::ZeroVector3 ), "Axon_Project_Brain::SetMovementDirection - movement direction should never be zero");
    ASURA_ASSERT(xMovementDirection == xMovementDirection, "Axon_Project_Brain::ForceMovementDirection - bad vector");
    const Asura_Matrix_3x3 &xOurOrientM = GetActor().GetOrientation();
    Asura_Vector_3 xDesiredLocalVector = xOurOrientM.ApplyTranspose(xMovementDirection);
    xDesiredLocalVector.y = 0.0f;
    xDesiredLocalVector.Normalise();
    m_xCurrentMovementDirection = xDesiredLocalVector * xOurOrientM;
    m_xDesiredMovementDirection = xDesiredLocalVector * xOurOrientM;
    GetActor().SetMovementDirection(m_xCurrentMovementDirection);
}
// match: 0x0144E6D0
const Asura_Vector_3 &Axon_Project_Brain::SetMovementDirection(const Asura_Vector_3 &xDirection)
{
    ASURA_ASSERT(!xDirection.ApproximatelyEquals( Asura_Maths::ZeroVector3 ), "Axon_Project_Brain::SetMovementDirection - movement direction should never be zero");
    ASURA_ASSERT(xDirection == xDirection, "Axon_Project_Brain::SetMovementDirection - bad vector");



    if (Asura_Maths::Abs(1.0f - xDirection.MagnitudeSquared()) > 0.00001f) {

        Asura_Vector_3 xNormalisedDirection(xDirection);
        xNormalisedDirection.Normalise();

        m_xDesiredMovementDirection = xNormalisedDirection;

    } else {

        m_xDesiredMovementDirection = xDirection;
    }

    return m_xCurrentMovementDirection;
}




// match: 0x0144E930
float Axon_Project_Brain::GetLookAheadDistance() const
{
    Asura_Vector_3 xAnimVelocity;

    if (GetAnimVelocity(xAnimVelocity)) {

        const float fSpeed = xAnimVelocity.Magnitude();
        const float fLookAheadDistance = fSpeed / s_fMaxCharSpeed * s_fMaxLookAheadDistance;
        return Asura_Maths::ClampToRange(fLookAheadDistance, s_fMinLookAheadDistance, s_fMaxLookAheadDistance);

    } else {

        return 1.0f;
    }
}


// match: 0x0144EA70
void Axon_Project_Brain::GetVelocity(Asura_Vector_3 &xVelocity) const
{
    if (!m_xOwnerInterface.GetAnimLinearVelocity(xVelocity)) {

        xVelocity = Asura_Maths::ZeroVector3;
    }
}
// match: 0x0144EB00
void Axon_Project_Brain::SetVelocity(const Asura_Vector_3 &xVelocity, const Axon_Brain::SetParams &xSetParams)
{
    if (xSetParams.m_bForce || IsPosAndOriContextHigherPriority(m_uCurrentVelocityContext, xSetParams.m_uContext)) {

        if (xVelocity.ApproximatelyEquals(Asura_Maths::ZeroVector3)) {

            return;
        }

        m_uCurrentVelocityContext = xSetParams.m_uContext;



        Asura_Vector_3 xNormalisedVelocity(xVelocity);
        xNormalisedVelocity.Normalise();
















        if (xSetParams.m_bForce) {

            ForceMovementDirection(xNormalisedVelocity);

        } else {

            SetMovementDirection(xNormalisedVelocity);
        }
    }
}
// match: 0x0144EC60
bool Axon_Project_Brain::WillOrbitPosition(const Asura_Vector_3 &xPosition) const
{
    Asura_Vector_3 xMyPosition;
    GetPosition(xMyPosition, 0u);

    Asura_Vector_3 xMyNormal(0.0f, -1.0f, 0.0f);
    Sniper2_Actor_BrainInterface &xOwnerInterface = static_cast<Sniper2_Actor_BrainInterface &>(m_xOwnerInterface);
    if (xOwnerInterface.GetActor().GetStance() == SNIPER2_PRONE) {

        Asura_Matrix_3x3 xOri;
        xOwnerInterface.GetOrientation(xOri);
        xMyNormal = xOri.GetColumn1();
    }

    const float fMinTurnRadius = GetAnimationMovementSpeed(0.0f) / m_fMaxMoveDirAngularVelocity;
    const float fMinTurnRadiusSq = fMinTurnRadius * fMinTurnRadius;

    Asura_Vector_3 xRTurnCircleCentre = xMyPosition + (m_xCurrentMovementDirection ^ xMyNormal) * fMinTurnRadius;
    Asura_Vector_3 xLTurnCircleCentre = xMyPosition + (xMyNormal ^ m_xCurrentMovementDirection) * fMinTurnRadius;


    return (xPosition - xRTurnCircleCentre).MagnitudeSquared() < fMinTurnRadiusSq || (xPosition - xLTurnCircleCentre).MagnitudeSquared() < fMinTurnRadiusSq;
}
// match: 0x0144F000
float Axon_Project_Brain::GetAnimationMovementSpeed(const float fApproximation) const
{
    Asura_Vector_3 xLinearVelocity;
    if (m_xOwnerInterface.GetAnimLinearVelocity(xLinearVelocity)) {

        return xLinearVelocity.Magnitude();

    } else {

        return fApproximation;
    }
}
// match: 0x0144F0E0
const Asura_Vector_3 &Axon_Project_Brain::ResetMovementDirection()
{
    m_xDesiredMovementDirection = GetActor().GetOrientation().GetColumn2();
    m_xDesiredMovementDirection.Normalise();
    m_xCurrentMovementDirection = m_xDesiredMovementDirection;
    GetActor().SetMovementDirection(m_xCurrentMovementDirection);

    ASURA_ASSERT(!m_xCurrentMovementDirection.ApproximatelyEquals( Asura_Maths::ZeroVector3 ), "Axon_Project_Brain::SetMovementDirection - movement direction should never be zero");

    return m_xCurrentMovementDirection;
}


// match: 0x0144F280
void Axon_Project_Brain::UpdateMovementDirection(const float fTimeslice)
{

































































































    m_xCurrentMovementDirection = m_xDesiredMovementDirection;

    GetActor().SetMovementDirection(m_xDesiredMovementDirection);
}
// match: 0x0144F310
void Axon_Project_Brain::ForceVelocity(const Asura_Vector_3 &xVelocity)
{
    m_xOwnerInterface.SetVelocity(xVelocity, Asura_Maths::ZeroVector3);
}
































// match: 0x0144F390
Axon_Behaviour *Axon_Project_Brain::GetBehaviour(const unsigned int uBehaviourID)
{
    if (!m_pxFirstBehaviour) { return NULL; }

    if (m_pxFirstBehaviour->GetType() == uBehaviourID) { return m_pxFirstBehaviour; }

    Axon_Behaviour *pxBehaviour = Axon_Behaviour::GetChildWithType(m_pxFirstBehaviour, uBehaviourID, true);
    return pxBehaviour;
}
// match: 0x0144F470
bool Axon_Project_Brain::IsInRangeOfFinalDestination(const float fRange)
{
    Axon_Behaviour *pxBehaviour = GetBehaviour(AXON_BEHAVIOUR_TYPE_MOVEMENT);
    if (!pxBehaviour) { return false; }

    Axon_Behaviour_Movement *pxMovementBehaviour = static_cast<Axon_Behaviour_Movement *>(pxBehaviour);

    const Asura_ListElt<Asura_Navigation::PathPoint> *pxCurrentPointElt = pxMovementBehaviour->GetCurrentPathPoint();
    if (pxCurrentPointElt) {

        Asura_Vector_3 xPathPos(Asura_Maths::ZeroVector3);
        bool bAtDestination = false;
        Asura_Navigation::GetNearestPositionOnPath(pxCurrentPointElt, GetActor().GetPosition(), fRange, xPathPos, bAtDestination, false);

        if (bAtDestination) {

            return true;
        }
    }

    return false;
}
































































































































// match: 0x0144F640
bool Axon_Project_Brain::IsPosAndOriContextHigherPriority(unsigned int uCurrentContext, unsigned int uRequestedContext)
{
    if (uRequestedContext == SNIPER2_POSANDORI_CONTEXT_REACTTOGRENADE) {

        return true;
    }

    if (uCurrentContext == SNIPER2_POSANDORI_CONTEXT_CAMP) {


        return uRequestedContext != AXON_POSANDORI_CONTEXT_UNSET && uRequestedContext != AXON_POSANDORI_CONTEXT_MOVEMENT;

    } else {

        if (uRequestedContext == SNIPER2_POSANDORI_CONTEXT_CAMP || uRequestedContext == AXON_POSANDORI_CONTEXT_FOLLOW_ACTOR || uRequestedContext == AXON_POSANDORI_CONTEXT_USE_COVERPOINT) {







            return uCurrentContext == AXON_POSANDORI_CONTEXT_UNSET || uCurrentContext == AXON_POSANDORI_CONTEXT_MOVEMENT || uCurrentContext == SNIPER2_POSANDORI_CONTEXT_CAMP || uCurrentContext == AXON_POSANDORI_CONTEXT_FOLLOW_ACTOR || uCurrentContext == AXON_POSANDORI_CONTEXT_USE_COVERPOINT;

        } else

            return PARENT::IsPosAndOriContextHigherPriority(uCurrentContext, uRequestedContext);
    }
}

// match: 0x0144F760
unsigned int Axon_Project_Brain::GetBehaviourSize(const unsigned int uBehaviourType) const
{
    switch (uBehaviourType) {


        case SNIPER2_BEHAVIOUR_TYPE_BTA_CREATE_TACTICAL_ROUTE: return sizeof(Sniper2_Behaviour_BTA_CreateTacticalRoute);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_CHANGEWEAPON: return sizeof(Sniper2_Behaviour_BTA_ChangeWeapon);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_FIREWEAPON: return sizeof(Sniper2_Behaviour_BTA_FireWeapon);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_RELOADWEAPON: return sizeof(Sniper2_Behaviour_BTA_ReloadWeapon);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_INCREMNT_TACTICAL_ROUTE_INDEX: return sizeof(Sniper2_Behaviour_BTA_IncrementTacticalRouteIndex);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_SETKNOWLEDGESTATE: return sizeof(Sniper2_Behaviour_BTA_SetKnowledgeState);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_THROWGRENADE: return sizeof(Sniper2_Behaviour_BTA_ThrowGrenade);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_FINDPOSITIONBEHINDNODE: return sizeof(Sniper2_Behaviour_BTA_FindPositionBehindNode);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_SELECTEMERGEPOINT: return sizeof(Sniper2_Behaviour_BTA_SelectEmergePoint);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_GETSQUADTARGETINGDATA: return sizeof(Sniper2_Behaviour_BTA_GetSquadTargetingData);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_MOUNTTURRET: return sizeof(Sniper2_Behaviour_BTA_MountTurret);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_DISMOUNTTURRET: return sizeof(Sniper2_Behaviour_BTA_DismountTurret);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_PICKUPINCAPACITATEDAI: return sizeof(Sniper2_Behaviour_BTA_PickupIncapacitatedAI);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_DROPINCAPACITATEDAI: return sizeof(Sniper2_Behaviour_BTA_DropIncapacitatedAI);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_RESUSCITATEINCAPACITATEDAI: return sizeof(Sniper2_Behaviour_BTA_ResuscitateIncapacitatedAI);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_PLAYERPOSTGS2: return sizeof(Sniper2_Behaviour_BTA_PlayerPostGS2);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_SETATSNIPERPOINT: return sizeof(Sniper2_Behaviour_BTA_SetAtSniperPoint);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_LEAVESNIPERPOINT: return sizeof(Sniper2_Behaviour_BTA_LeaveSniperPoint);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_PASSIVESNIPING: return sizeof(Sniper2_Behaviour_BTA_PassiveSniping);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_ALERTSNIPING: return sizeof(Sniper2_Behaviour_BTA_AlertSniping);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_PLAY_DIALOGUE: return sizeof(Sniper2_Behaviour_BTA_PlayDialogue);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_STRAFE: return sizeof(Sniper2_Behaviour_BTA_Strafe);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_REACTTOGRENADE: return sizeof(Sniper2_Behaviour_BTA_ReactToGrenade);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_SETFIDGETOVERRIDE: return sizeof(Sniper2_Behaviour_BTA_SetFidgetOverride);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_ACTIVEAVOIDANCE: return sizeof(Sniper2_Behaviour_BTA_ActiveAvoidance);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_STOPMOVE: return sizeof(Sniper2_Behaviour_BTA_StopMove);


        case SNIPER2_BEHAVIOUR_TYPE_BTC_IS_AT_EMERGE_POINT: return sizeof(Sniper2_Behaviour_BTC_IsAtEmergePoint);
        case SNIPER2_BEHAVIOUR_TYPE_BTC_CAN_HEAR: return sizeof(Sniper2_Behaviour_BTC_CanHear);
        case SNIPER2_BEHAVIOUR_TYPE_BTC_CAN_CHOOSE_POSITION: return sizeof(Sniper2_Behaviour_BTC_CanChoosePosition);


        case SNIPER2_BEHAVIOUR_TYPE_BTD_ATTACH: return sizeof(Sniper2_Behaviour_BTD_Attach);
        case SNIPER2_BEHAVIOUR_TYPE_BTD_LOCK_RESCUE: return sizeof(Sniper2_Behaviour_BTD_LockRescue);
        case SNIPER2_BEHAVIOUR_TYPE_BTD_MODIFYTRAVERSAL: return sizeof(Sniper2_Behaviour_BTD_ModifyTraversal);
        case SNIPER2_BEHAVIOUR_TYPE_BTD_SETFIDGETOVERRIDE: return sizeof(Sniper2_Behaviour_BTD_SetFidgetOverride);


        case SNIPER2_BEHAVIOUR_TYPE_BTM_COVER: return sizeof(Sniper2_Behaviour_BTM_Cover);



        case AXON_BEHAVIOUR_TYPE_BTA_LOOK_AT: return sizeof(Sniper2_Behaviour_BTA_LookAt);
        case AXON_BEHAVIOUR_TYPE_BTA_PLAY_MOVE: return sizeof(Sniper2_Behaviour_BTA_PlayMove);

        case AXON_BEHAVIOUR_TYPE_BTC_HAS_THREAT: return sizeof(Sniper2_Behaviour_BTC_HasThreat);
        case AXON_BEHAVIOUR_TYPE_BTC_LOS_CHECK: return sizeof(Sniper2_Behaviour_BTC_LOSCheck);

        case AXON_BEHAVIOUR_TYPE_GS2_ACTOR: return sizeof(Sniper2_Behaviour_GS2Actor);
        case AXON_BEHAVIOUR_TYPE_MOVEMENT: return sizeof(Sniper2_Behaviour_Movement);

















        default: return PARENT::GetBehaviourSize(uBehaviourType);
    }
}

// match: 0x0144FCB0
Asura_String Axon_Project_Brain::GetBehaviourName(const unsigned int uBehaviourType) const
{
    switch (uBehaviourType) {


        case SNIPER2_BEHAVIOUR_TYPE_BTA_CREATE_TACTICAL_ROUTE: return Asura_String("Sniper2_Behaviour_BTA_CreateTacticalRoute");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_CHANGEWEAPON: return Asura_String("Sniper2_Behaviour_BTA_ChangeWeapon");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_FIREWEAPON: return Asura_String("Sniper2_Behaviour_BTA_FireWeapon");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_RELOADWEAPON: return Asura_String("Sniper2_Behaviour_BTA_ReloadWeapon");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_INCREMNT_TACTICAL_ROUTE_INDEX: return Asura_String("Sniper2_Behaviour_BTA_IncrementTacticalRouteIndex");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_SETKNOWLEDGESTATE: return Asura_String("Sniper2_Behaviour_BTA_SetKnowledgeState");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_THROWGRENADE: return Asura_String("Sniper2_Behaviour_BTA_ThrowGrenade");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_FINDPOSITIONBEHINDNODE: return Asura_String("Sniper2_Behaviour_BTA_FindPositionBehindNode");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_SELECTEMERGEPOINT: return Asura_String("Sniper2_Behaviour_BTA_SelectEmergePoint");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_GETSQUADTARGETINGDATA: return Asura_String("Sniper2_Behaviour_BTA_GetSquadTargetingData");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_MOUNTTURRET: return Asura_String("Sniper2_Behaviour_BTA_MountTurret");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_DISMOUNTTURRET: return Asura_String("Sniper2_Behaviour_BTA_DismountTurret");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_PICKUPINCAPACITATEDAI: return Asura_String("Sniper2_Behaviour_BTA_PickupIncapacitatedAI");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_DROPINCAPACITATEDAI: return Asura_String("Sniper2_Behaviour_BTA_DropIncapacitatedAI");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_RESUSCITATEINCAPACITATEDAI: return Asura_String("Sniper2_Behaviour_BTA_ResuscitateIncapacitatedAI");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_PLAYERPOSTGS2: return Asura_String("Sniper2_Behaviour_BTA_PlayerPostGS2");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_SETATSNIPERPOINT: return Asura_String("Sniper2_Behaviour_BTA_SetAtSniperPoint");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_LEAVESNIPERPOINT: return Asura_String("Sniper2_Behaviour_BTA_LeaveSniperPoint");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_PASSIVESNIPING: return Asura_String("Sniper2_Behaviour_BTA_PassiveSniping");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_ALERTSNIPING: return Asura_String("Sniper2_Behaviour_BTA_AlertSniping");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_PLAY_DIALOGUE: return Asura_String("Sniper2_Behaviour_BTA_PlayDialogue");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_STRAFE: return Asura_String("Sniper2_Behaviour_BTA_Strafe");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_REACTTOGRENADE: return Asura_String("Sniper2_Behaviour_BTA_ReactToGrenade");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_SETFIDGETOVERRIDE: return Asura_String("Sniper2_Behaviour_BTA_SetFidgetOverride");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_ACTIVEAVOIDANCE: return Asura_String("Sniper2_Behaviour_BTA_ActiveAvoidance");
        case SNIPER2_BEHAVIOUR_TYPE_BTA_STOPMOVE: return Asura_String("Sniper2_Behaviour_BTA_StopMove");


        case SNIPER2_BEHAVIOUR_TYPE_BTC_IS_AT_EMERGE_POINT: return Asura_String("Sniper2_Behaviour_BTC_IsAtEmergePoint");
        case SNIPER2_BEHAVIOUR_TYPE_BTC_CAN_HEAR: return Asura_String("Sniper2_Behaviour_BTC_CanHear");
        case SNIPER2_BEHAVIOUR_TYPE_BTC_CAN_CHOOSE_POSITION: return Asura_String("Sniper2_Behaviour_BTC_CanChoosePosition");


        case SNIPER2_BEHAVIOUR_TYPE_BTD_ATTACH: return Asura_String("Sniper2_Behaviour_BTD_Attach");
        case SNIPER2_BEHAVIOUR_TYPE_BTD_LOCK_RESCUE: return Asura_String("Sniper2_Behaviour_BTD_LockRescue");
        case SNIPER2_BEHAVIOUR_TYPE_BTD_MODIFYTRAVERSAL: return Asura_String("Sniper2_Behaviour_BTD_ModifyTraversal");
        case SNIPER2_BEHAVIOUR_TYPE_BTD_SETFIDGETOVERRIDE: return Asura_String("Sniper2_Behaviour_BTD_SetFidgetOverride");


        case SNIPER2_BEHAVIOUR_TYPE_BTM_COVER: return Asura_String("Sniper2_Behaviour_BTM_Cover");



        case AXON_BEHAVIOUR_TYPE_BTA_LOOK_AT: return Asura_String("Sniper2_Behaviour_BTA_LookAt");
        case AXON_BEHAVIOUR_TYPE_BTA_PLAY_MOVE: return Asura_String("Sniper2_Behaviour_BTA_PlayMove");

        case AXON_BEHAVIOUR_TYPE_BTC_HAS_THREAT: return Asura_String("Sniper2_Behaviour_BTC_HasThreat");
        case AXON_BEHAVIOUR_TYPE_BTC_LOS_CHECK: return Asura_String("Sniper2_Behaviour_BTC_LOSCheck");

        case AXON_BEHAVIOUR_TYPE_GS2_ACTOR: return Asura_String("Sniper2_Behaviour_GS2Actor");
        case AXON_BEHAVIOUR_TYPE_MOVEMENT: return Asura_String("Sniper2_Behaviour_Movement");

















        default: return PARENT::GetBehaviourName(uBehaviourType);
    }
}

#include "Core/Asura_MemoryManagement_DebugOff.h"

// match: 0x01450450
Axon_Behaviour *Axon_Project_Brain::CreateBehaviourHere(const unsigned int uBehaviourType, void *pMemory) {
    switch (uBehaviourType) {


        case SNIPER2_BEHAVIOUR_TYPE_BTA_CREATE_TACTICAL_ROUTE: return new (pMemory) Sniper2_Behaviour_BTA_CreateTacticalRoute(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_CHANGEWEAPON: return new (pMemory) Sniper2_Behaviour_BTA_ChangeWeapon(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_FIREWEAPON: return new (pMemory) Sniper2_Behaviour_BTA_FireWeapon(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_RELOADWEAPON: return new (pMemory) Sniper2_Behaviour_BTA_ReloadWeapon(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_INCREMNT_TACTICAL_ROUTE_INDEX: return new (pMemory) Sniper2_Behaviour_BTA_IncrementTacticalRouteIndex(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_SETKNOWLEDGESTATE: return new (pMemory) Sniper2_Behaviour_BTA_SetKnowledgeState(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_THROWGRENADE: return new (pMemory) Sniper2_Behaviour_BTA_ThrowGrenade(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_FINDPOSITIONBEHINDNODE: return new (pMemory) Sniper2_Behaviour_BTA_FindPositionBehindNode(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_SELECTEMERGEPOINT: return new (pMemory) Sniper2_Behaviour_BTA_SelectEmergePoint(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_GETSQUADTARGETINGDATA: return new (pMemory) Sniper2_Behaviour_BTA_GetSquadTargetingData(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_MOUNTTURRET: return new (pMemory) Sniper2_Behaviour_BTA_MountTurret(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_DISMOUNTTURRET: return new (pMemory) Sniper2_Behaviour_BTA_DismountTurret(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_PICKUPINCAPACITATEDAI: return new (pMemory) Sniper2_Behaviour_BTA_PickupIncapacitatedAI(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_DROPINCAPACITATEDAI: return new (pMemory) Sniper2_Behaviour_BTA_DropIncapacitatedAI(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_RESUSCITATEINCAPACITATEDAI: return new (pMemory) Sniper2_Behaviour_BTA_ResuscitateIncapacitatedAI(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_PLAYERPOSTGS2: return new (pMemory) Sniper2_Behaviour_BTA_PlayerPostGS2(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_SETATSNIPERPOINT: return new (pMemory) Sniper2_Behaviour_BTA_SetAtSniperPoint(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_LEAVESNIPERPOINT: return new (pMemory) Sniper2_Behaviour_BTA_LeaveSniperPoint(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_PASSIVESNIPING: return new (pMemory) Sniper2_Behaviour_BTA_PassiveSniping(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_ALERTSNIPING: return new (pMemory) Sniper2_Behaviour_BTA_AlertSniping(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_PLAY_DIALOGUE: return new (pMemory) Sniper2_Behaviour_BTA_PlayDialogue(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_STRAFE: return new (pMemory) Sniper2_Behaviour_BTA_Strafe(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_REACTTOGRENADE: return new (pMemory) Sniper2_Behaviour_BTA_ReactToGrenade(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_SETFIDGETOVERRIDE: return new (pMemory) Sniper2_Behaviour_BTA_SetFidgetOverride(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_ACTIVEAVOIDANCE: return new (pMemory) Sniper2_Behaviour_BTA_ActiveAvoidance(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTA_STOPMOVE: return new (pMemory) Sniper2_Behaviour_BTA_StopMove(*this);


        case SNIPER2_BEHAVIOUR_TYPE_BTC_IS_AT_EMERGE_POINT: return new (pMemory) Sniper2_Behaviour_BTC_IsAtEmergePoint(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTC_CAN_HEAR: return new (pMemory) Sniper2_Behaviour_BTC_CanHear(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTC_CAN_CHOOSE_POSITION: return new (pMemory) Sniper2_Behaviour_BTC_CanChoosePosition(*this);


        case SNIPER2_BEHAVIOUR_TYPE_BTD_ATTACH: return new (pMemory) Sniper2_Behaviour_BTD_Attach(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTD_LOCK_RESCUE: return new (pMemory) Sniper2_Behaviour_BTD_LockRescue(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTD_MODIFYTRAVERSAL: return new (pMemory) Sniper2_Behaviour_BTD_ModifyTraversal(*this);
        case SNIPER2_BEHAVIOUR_TYPE_BTD_SETFIDGETOVERRIDE: return new (pMemory) Sniper2_Behaviour_BTD_SetFidgetOverride(*this);


        case SNIPER2_BEHAVIOUR_TYPE_BTM_COVER: return new (pMemory) Sniper2_Behaviour_BTM_Cover(*this);



        case AXON_BEHAVIOUR_TYPE_BTA_LOOK_AT: return new (pMemory) Sniper2_Behaviour_BTA_LookAt(*this);
        case AXON_BEHAVIOUR_TYPE_BTA_PLAY_MOVE: return new (pMemory) Sniper2_Behaviour_BTA_PlayMove(*this);

        case AXON_BEHAVIOUR_TYPE_BTC_HAS_THREAT: return new (pMemory) Sniper2_Behaviour_BTC_HasThreat(*this);
        case AXON_BEHAVIOUR_TYPE_BTC_LOS_CHECK: return new (pMemory) Sniper2_Behaviour_BTC_LOSCheck(*this);

        case AXON_BEHAVIOUR_TYPE_GS2_ACTOR: return new (pMemory) Sniper2_Behaviour_GS2Actor(*this);
        case AXON_BEHAVIOUR_TYPE_MOVEMENT: return new (pMemory) Sniper2_Behaviour_Movement(*this);


















        default: return PARENT::CreateBehaviourHere(uBehaviourType, pMemory);
    }
}
#include "Core/Asura_MemoryManagement_DebugOn.h"
// match: 0x01451630
void Axon_Project_Brain::InitialiseTestParams(const Asura_Blueprint &xBlueprint)
{
    m_xTestParams.m_uPathfinderFlags = ASURA_AI_PATHFINDER_FLAGS_NOBLOCKED | ASURA_AI_PATHFINDER_FLAGS_NOFALL;
    m_xTestParams.m_bAllowLinearSearch = false;
    m_xTestParams.m_bRejectIsolatedWPs = true;
}
// match: 0x01451690
const Asura_Navigation::TestParams &Axon_Project_Brain::GetTestParams() const
{
    m_xTestParams.m_pxActor = Sniper2_ServerEntity_Actor::FindEntity(GetOwnerGuid());

    if (m_xTestParams.m_pxActor) {

        if (m_xTestParams.m_pxActor->GetCurrentAnchor() != ASURA_GUID_UNREGISTERED) {

            Sniper2_ServerEntity_AnchorPoint *pxAnchor = Sniper2_ServerEntity_AnchorPoint::FindEntity(m_xTestParams.m_pxActor->GetCurrentAnchor());

            if (pxAnchor) {

                m_xTestParams.m_pxActorAnchor = pxAnchor;

            } else {

                m_xTestParams.m_pxActorAnchor = NULL;
            }

        } else {

            m_xTestParams.m_pxActorAnchor = NULL;
        }

    } else {

        m_xTestParams.m_pxActorAnchor = NULL;
    }

    return m_xTestParams;
}
// match: 0x01451840
void Axon_Project_Brain::RegisterCallbacks()
{
    PARENT::RegisterCallbacks();
    if (m_iKnowledgeUpdateHandle == ASURA_INVALID_HANDLE) {

        Asura_Scheduler &xKnowledgeUpdateScheduler = Axon_System::GetKnowledgeUpdateScheduler();
        Asura_Callback_MemberFunction_1Arg<void, float, Axon_Project_Brain> xKnowledgeCallback(this, &Axon_Project_Brain::DoKnowledgeUpdate);
        m_iKnowledgeUpdateHandle = xKnowledgeUpdateScheduler.RegisterCallback(0.3f, &xKnowledgeCallback);
    }

    if (m_iCollisionUpdateHandle == ASURA_INVALID_HANDLE) {

        Asura_Scheduler &xCollisionUpdateScheduler = Axon_Project_System::GetCollisionUpdateScheduler();
        Asura_Callback_MemberFunction_1Arg<void, float, Sniper2_CollisionAvoider_Actor> xCollisionCallback(&m_xCollisionAvoider, &Sniper2_CollisionAvoider_Actor::Update);
        m_iCollisionUpdateHandle = xCollisionUpdateScheduler.RegisterCallback(0.5f, &xCollisionCallback);
    }
}
// match: 0x01451B20
void Axon_Project_Brain::UnregisterCallbacks()
{
    if (m_iKnowledgeUpdateHandle != ASURA_INVALID_HANDLE) {

        Axon_System::GetKnowledgeUpdateScheduler().UnregisterCallback(m_iKnowledgeUpdateHandle);
        m_iKnowledgeUpdateHandle = ASURA_INVALID_HANDLE;
    }

    if (m_iCollisionUpdateHandle != ASURA_INVALID_HANDLE) {

        Axon_Project_System::GetCollisionUpdateScheduler().UnregisterCallback(m_iCollisionUpdateHandle);
        m_iCollisionUpdateHandle = ASURA_INVALID_HANDLE;
    }

    PARENT::UnregisterCallbacks();
}
// match: 0x01451BF0
Asura_Blackboard *Axon_Project_Brain::GetBlackboard(const unsigned int uBlackboardTemplateHashID) const
{
    if (m_pxBlackboard && m_pxBlackboard->GetTemplateHashID() == uBlackboardTemplateHashID) {

        return m_pxBlackboard;

    } else {


        return NULL;
    }
}
// match: 0x01451C70
bool Axon_Project_Brain::GetBlackboardVar(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, Asura_Any_Type &xAnyType) const
{
    if (m_pxBlackboard && m_pxBlackboard->GetTemplateHashID() == xBlackboardVarRef.m_uBlackboardTemplateHashID) {

        return m_pxBlackboard->GetVariable(xBlackboardVarRef.m_uBlackboardVarHashID, xAnyType);

    } else {


        return false;
    }
}
// match: 0x01451D10
bool Axon_Project_Brain::SetBlackboardVar(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, const Asura_Any_Type &xAnyType)
{
    if (m_pxBlackboard && m_pxBlackboard->GetTemplateHashID() == xBlackboardVarRef.m_uBlackboardTemplateHashID) {

        return m_pxBlackboard->SetVariable(xBlackboardVarRef.m_uBlackboardVarHashID, xAnyType);

    } else {


        return false;
    }
}
// match: 0x01451DB0
bool Axon_Project_Brain::GetBlackboardVarName(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, Asura_String &xName) const
{
    if (m_pxBlackboard && m_pxBlackboard->GetTemplateHashID() == xBlackboardVarRef.m_uBlackboardTemplateHashID) {

        const Asura_String *pxName = m_pxBlackboard->GetVariableName(xBlackboardVarRef.m_uBlackboardVarHashID);
        if (pxName) {

            xName = *pxName;
            return true;
        }
    }


    return false;
}
// match: 0x01451E60
Sniper2_Knowledge_System_Actor *Axon_Project_Brain::CreateKnowledgeSystem()
{
    return new Sniper2_Knowledge_System_Actor(*this);
}

// match: 0x01451F10
Sniper2_Knowledge_System_Actor *Axon_Project_Brain::GetActorKnowledgeSystem() const
{
    return m_pxKnowledgeSystem;
}
// match: 0x01451F50
void Axon_Project_Brain::CreateInitialKnowledge(bool bPlayerKnowledge)
{
    if (!GetActorKnowledgeSystem()) { return; }


    m_bInitiallyAlerted = false;

    if (GetAlertState() == SNIPER2_ALERT_STATE_PASSIVE) { return; }


    Sniper2_ServerEntity_Actor *pxNearestEnemy = NULL;
    float fDistance = LargeFloat;
    Asura_Vector_3 xOwnerPosition;
    m_xOwnerInterface.GetPosition(xOwnerPosition, 0u);
    for (Asura_Hashed_List_It<Sniper2_ServerEntity_Actor> xIt(Sniper2_ServerEntity_Actor::GetList(), true); !xIt.Done(); xIt.Next()) {

        Sniper2_ServerEntity_Actor *pxCurrent = xIt.GetCurrent();



        if (pxCurrent && pxCurrent->IsEntityActive() && pxCurrent->GetAllegianceBPHashID() != GetActor().GetAllegianceBPHashID() && !pxCurrent->IsDead()) {


            if ((bPlayerKnowledge && pxCurrent->IsPlayer()) || (!bPlayerKnowledge && pxCurrent->IsAIActor())) {

                float fNewDistance = (xOwnerPosition - pxCurrent->GetPosition()).MagnitudeSquared();
                if (fNewDistance < fDistance) {

                    pxNearestEnemy = pxCurrent;
                    fDistance = fNewDistance;
                }
            }
        }
    }

    if (!pxNearestEnemy) { return; }
    Asura_Vector_3 xDirection = pxNearestEnemy->GetPosition() - xOwnerPosition;

    switch (GetAlertState()) {

        case SNIPER2_ALERT_STATE_SUSPICIOUS: {


            Sniper2_Sense_Hearing_Actor *pxHearing = GetActorKnowledgeSystem()->GetActorHearingSense();
            if (pxHearing) {


                Sniper2_Knowledge *pxExistingKnowledge = pxHearing->FindExistingKnowledge(pxNearestEnemy->GetGuid(), SNIPER2_SOUND_TYPE_LOUD_FOOTSTEP, 0u);
                if (pxExistingKnowledge) {

                    pxExistingKnowledge->m_uTypeInformation = SNIPER2_SOUND_TYPE_LOUD_FOOTSTEP;
                    pxExistingKnowledge->m_fAge = 0.0f;
                    pxExistingKnowledge->m_fAgeSinceCurrent = 0.0f;
                    pxExistingKnowledge->m_fAgeForOwnKnowledge = 0.0f;
                    pxExistingKnowledge->m_xPosition = pxHearing->GetPositionOffsetForSoundType(pxNearestEnemy->GetPosition(), SNIPER2_SOUND_TYPE_LOUD_FOOTSTEP);
                    pxExistingKnowledge->m_xFootPosition = pxNearestEnemy->GetPosition();
                    pxExistingKnowledge->m_fDistance = xDirection.Normalise();
                    pxExistingKnowledge->m_xDirection = xDirection;
                    pxExistingKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
                    pxExistingKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_CURRENT;
                    pxExistingKnowledge->m_fThreatValue = 0.0f;
                    pxExistingKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(pxNearestEnemy->GetGuid());

                } else {

                    Sniper2_Knowledge *pxKnowledge = GetActorKnowledgeSystem()->CreateKnowledge();
                    if (pxKnowledge) {

                        pxKnowledge->m_uKnowledgeID = GetActorKnowledgeSystem()->GetNewKnowledgeID();
                        pxKnowledge->m_uSourceGuid = pxNearestEnemy->GetGuid();
                        pxKnowledge->m_uSourceClassification = pxNearestEnemy->GetClassification();
                        pxKnowledge->m_iSenseID = AXON_SENSE_TYPE_HEARING;
                        pxKnowledge->m_uTypeInformation = SNIPER2_SOUND_TYPE_LOUD_FOOTSTEP;
                        pxKnowledge->m_fAge = 0.0f;
                        pxKnowledge->m_fAgeSinceCurrent = 0.0f;
                        pxKnowledge->m_fAgeForOwnKnowledge = 0.0f;
                        pxKnowledge->m_xPosition = pxHearing->GetPositionOffsetForSoundType(pxNearestEnemy->GetPosition(), SNIPER2_SOUND_TYPE_LOUD_FOOTSTEP);
                        pxKnowledge->m_xFootPosition = pxNearestEnemy->GetPosition();
                        pxKnowledge->m_fDistance = xDirection.Normalise();
                        pxKnowledge->m_xDirection = xDirection;
                        pxKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
                        pxKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_CURRENT;
                        pxKnowledge->m_fThreatValue = 0.0f;
                        pxKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(pxNearestEnemy->GetGuid());

                        ASURA_ASSERT(pxHearing->GetList(), "Why does this return a pointer?!");
                        pxHearing->GetList()->AddToList(pxKnowledge, true);
                    }
                }
            }
            break;
        }

        case SNIPER2_ALERT_STATE_ALERT: {


            Sniper2_Sense_Hearing_Actor *pxHearing = GetActorKnowledgeSystem()->GetActorHearingSense();
            if (pxHearing) {


                Sniper2_Knowledge *pxExistingKnowledge = pxHearing->FindExistingKnowledge(pxNearestEnemy->GetGuid(), AXON_SOUND_TYPE_GUNFIRE, 0u);
                if (pxExistingKnowledge) {

                    pxExistingKnowledge->m_uTypeInformation = AXON_SOUND_TYPE_GUNFIRE;
                    pxExistingKnowledge->m_fAge = 0.0f;
                    pxExistingKnowledge->m_fAgeSinceCurrent = 0.0f;
                    pxExistingKnowledge->m_fAgeForOwnKnowledge = 0.0f;
                    pxExistingKnowledge->m_xPosition = pxHearing->GetPositionOffsetForSoundType(pxNearestEnemy->GetPosition(), AXON_SOUND_TYPE_GUNFIRE);
                    pxExistingKnowledge->m_xFootPosition = pxNearestEnemy->GetPosition();
                    pxExistingKnowledge->m_fDistance = xDirection.Normalise();
                    pxExistingKnowledge->m_xDirection = xDirection;
                    pxExistingKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
                    pxExistingKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_CURRENT;
                    pxExistingKnowledge->m_fThreatValue = 0.0f;
                    pxExistingKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(pxNearestEnemy->GetGuid());


                    Sniper2_ServerEntity_Squad_Infantry *pxSquad = GetSquad();
                    if (pxSquad) {

                        pxSquad->AddTargetKnowledge(pxExistingKnowledge, GetOwnerGuid());
                    }

                } else {

                    Sniper2_Knowledge *pxKnowledge = GetActorKnowledgeSystem()->CreateKnowledge();
                    if (pxKnowledge) {

                        pxKnowledge->m_uKnowledgeID = GetActorKnowledgeSystem()->GetNewKnowledgeID();
                        pxKnowledge->m_uSourceGuid = pxNearestEnemy->GetGuid();
                        pxKnowledge->m_uSourceClassification = pxNearestEnemy->GetClassification();
                        pxKnowledge->m_iSenseID = AXON_SENSE_TYPE_HEARING;
                        pxKnowledge->m_uTypeInformation = AXON_SOUND_TYPE_GUNFIRE;
                        pxKnowledge->m_fAge = 0.0f;
                        pxKnowledge->m_fAgeSinceCurrent = 0.0f;
                        pxKnowledge->m_fAgeForOwnKnowledge = 0.0f;
                        pxKnowledge->m_xPosition = pxHearing->GetPositionOffsetForSoundType(pxNearestEnemy->GetPosition(), AXON_SOUND_TYPE_GUNFIRE);
                        pxKnowledge->m_xFootPosition = pxNearestEnemy->GetPosition();
                        pxKnowledge->m_fDistance = xDirection.Normalise();
                        pxKnowledge->m_xDirection = xDirection;
                        pxKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
                        pxKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_CURRENT;
                        pxKnowledge->m_fThreatValue = 0.0f;
                        pxKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(pxNearestEnemy->GetGuid());

                        ASURA_ASSERT(pxHearing->GetList(), "Why does this return a pointer?!");
                        pxHearing->GetList()->AddToList(pxKnowledge, true);


                        Sniper2_ServerEntity_Squad_Infantry *pxSquad = GetSquad();
                        if (pxSquad) {

                            pxSquad->AddTargetKnowledge(pxKnowledge, GetOwnerGuid());
                        }
                    }
                }
            }
            break;
        }

        case SNIPER2_ALERT_STATE_AGGRESSIVE: {


            Sniper2_Sense_Vision_Actor *pxVision = GetActorKnowledgeSystem()->GetActorVisionSense();
            if (pxVision) {

                Sniper2_Knowledge *pxExistingKnowledge = pxVision->GetVisionKnowledgeOfActor(pxNearestEnemy->GetGuid());
                if (pxExistingKnowledge) {

                    pxExistingKnowledge->m_fAge = 0.0f;
                    pxExistingKnowledge->m_fAgeSinceCurrent = 0.0f;
                    pxExistingKnowledge->m_fAgeForOwnKnowledge = 0.0f;
                    pxExistingKnowledge->m_xFootPosition = pxNearestEnemy->GetPosition();
                    pxExistingKnowledge->m_xPosition = pxExistingKnowledge->m_xFootPosition;
                    pxExistingKnowledge->m_xPosition.y -= 1.2f;
                    pxExistingKnowledge->m_fDistance = xDirection.Normalise();
                    pxExistingKnowledge->m_xDirection = xDirection;
                    pxExistingKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
                    pxExistingKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_HISTORICAL;
                    pxExistingKnowledge->m_fThreatValue = 0.0f;
                    pxExistingKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(pxNearestEnemy->GetGuid());


                    Sniper2_ServerEntity_Squad_Infantry *pxSquad = GetSquad();
                    if (pxSquad) {

                        pxSquad->AddTargetKnowledge(pxExistingKnowledge, GetOwnerGuid());
                    }

                } else {

                    Sniper2_Knowledge *pxKnowledge = GetActorKnowledgeSystem()->CreateKnowledge();
                    if (pxKnowledge) {

                        pxKnowledge->m_uKnowledgeID = GetActorKnowledgeSystem()->GetNewKnowledgeID();
                        pxKnowledge->m_uSourceGuid = pxNearestEnemy->GetGuid();
                        pxKnowledge->m_uSourceClassification = pxNearestEnemy->GetClassification();
                        pxKnowledge->m_iSenseID = AXON_SENSE_TYPE_VISION;
                        pxKnowledge->m_uTypeInformation = Sniper2_Sense_Vision::TYPE_INFO_ENEMY;
                        pxKnowledge->m_fAge = 0.0f;
                        pxKnowledge->m_fAgeSinceCurrent = 0.0f;
                        pxKnowledge->m_fAgeForOwnKnowledge = 0.0f;
                        pxKnowledge->m_xFootPosition = pxNearestEnemy->GetPosition();
                        pxKnowledge->m_xPosition = pxKnowledge->m_xFootPosition;
                        pxKnowledge->m_xPosition.y -= 1.2f;
                        pxKnowledge->m_fDistance = xDirection.Normalise();
                        pxKnowledge->m_xDirection = xDirection;
                        pxKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
                        pxKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_HISTORICAL;
                        pxKnowledge->m_fThreatValue = 0.0f;
                        pxKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(pxNearestEnemy->GetGuid());

                        ASURA_ASSERT(pxVision->GetList(), "Why does this return a pointer?!");
                        pxVision->GetList()->AddToList(pxKnowledge, true);

                        Sniper2_ServerEntity_Squad_Infantry *pxSquad = GetSquad();
                        if (pxSquad) {

                            pxSquad->AddTargetKnowledge(pxKnowledge, GetOwnerGuid());
                        }
                    }
                }
            }
        }
        default: break;
    }







    if (GetActorKnowledgeSystem()) {


        GetActorKnowledgeSystem()->Update(0.0f);
    }
}
// match: 0x01453400
void Axon_Project_Brain::CreateVisionKnowledgeOfTarget(unsigned int uTargetGuid, const Asura_Vector_3 &xTargetPosition, const Asura_Vector_3 &xTargetFootPosition)
{
    Asura_Vector_3 xOwnerPosition;
    GetPosition(xOwnerPosition, uASURA_HASHID_MARKER_EYES);
    Asura_Vector_3 xDirection = xTargetPosition - xOwnerPosition;

    Sniper2_Sense_Vision_Actor *pxVision = GetActorKnowledgeSystem()->GetActorVisionSense();
    if (pxVision) {

        Sniper2_Knowledge *pxExistingKnowledge = pxVision->GetVisionKnowledgeOfActor(uTargetGuid);
        if (pxExistingKnowledge) {

            pxExistingKnowledge->m_uTypeInformation = Sniper2_Sense_Vision::TYPE_INFO_ENEMY;
            pxExistingKnowledge->m_fAge = 0.0f;

            pxExistingKnowledge->m_xPosition = xTargetPosition;
            pxExistingKnowledge->m_xFootPosition = xTargetFootPosition;
            pxExistingKnowledge->m_fDistance = xDirection.Normalise();
            pxExistingKnowledge->m_xDirection = xDirection;
            pxExistingKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
            pxExistingKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_HISTORICAL;
            pxExistingKnowledge->m_fThreatValue = 0.0f;
            pxExistingKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(uTargetGuid);
            pxExistingKnowledge->m_uPropagatedFrom = GetActor().GetSquadGuid();

        } else {

            Sniper2_Knowledge *pxKnowledge = GetActorKnowledgeSystem()->CreateKnowledge();
            if (pxKnowledge) {

                pxKnowledge->m_uKnowledgeID = GetActorKnowledgeSystem()->GetNewKnowledgeID();
                pxKnowledge->m_uSourceGuid = uTargetGuid;
                pxKnowledge->m_uSourceClassification = SNIPER2_ENTITYCLASS_ACTOR;
                pxKnowledge->m_iSenseID = AXON_SENSE_TYPE_VISION;
                pxKnowledge->m_uTypeInformation = Sniper2_Sense_Vision::TYPE_INFO_ENEMY;
                pxKnowledge->m_fAge = 0.0f;

                pxKnowledge->m_fAgeForOwnKnowledge = LargeFloat;
                pxKnowledge->m_xPosition = xTargetPosition;
                pxKnowledge->m_xFootPosition = xTargetFootPosition;
                pxKnowledge->m_fDistance = xDirection.Normalise();
                pxKnowledge->m_xDirection = xDirection;
                pxKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
                pxKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_HISTORICAL;
                pxKnowledge->m_fThreatValue = 0.0f;
                pxKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(uTargetGuid);
                pxKnowledge->m_uPropagatedFrom = GetActor().GetSquadGuid();

                ASURA_ASSERT(pxVision->GetList(), "Why does this return a pointer?!");
                pxVision->GetList()->AddToList(pxKnowledge, true);
            }
        }
    }

}
// match: 0x014537F0
void Axon_Project_Brain::CreateHearingKnowledgeOfTarget(unsigned int uTargetGuid, const Asura_Vector_3 &xTargetPosition, unsigned int uSoundType, unsigned int uUniqueSoundID)
{
    Asura_Vector_3 xOwnerPosition;
    GetPosition(xOwnerPosition, uASURA_HASHID_MARKER_EYES);
    Asura_Vector_3 xDirection = xTargetPosition - xOwnerPosition;

    Sniper2_Knowledge *pxKnowledge = GetActorKnowledgeSystem()->CreateKnowledge();
    Sniper2_Sense_Hearing_Actor *pxHearing = GetActorKnowledgeSystem()->GetActorHearingSense();
    if (pxHearing) {

        if (pxKnowledge) {

            pxKnowledge->m_uKnowledgeID = GetActorKnowledgeSystem()->GetNewKnowledgeID();
            pxKnowledge->m_uSourceGuid = uTargetGuid;
            pxKnowledge->m_uSourceClassification = SNIPER2_ENTITYCLASS_ACTOR;
            pxKnowledge->m_iSenseID = AXON_SENSE_TYPE_HEARING;
            pxKnowledge->m_uTypeInformation = uSoundType;
            pxKnowledge->m_fAge = 0.0f;

            pxKnowledge->m_fAgeForOwnKnowledge = LargeFloat;
            pxKnowledge->m_xPosition = pxHearing->GetPositionOffsetForSoundType(xTargetPosition, uSoundType);
            pxKnowledge->m_xFootPosition = xTargetPosition;
            pxKnowledge->m_fDistance = xDirection.Normalise();
            pxKnowledge->m_xDirection = xDirection;
            pxKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
            pxKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_HISTORICAL;
            pxKnowledge->m_fThreatValue = 0.0f;
            pxKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(uTargetGuid);
            pxKnowledge->m_uPropagatedFrom = GetActor().GetSquadGuid();
            pxKnowledge->m_uSourceUniqueID = uUniqueSoundID;

            ASURA_ASSERT(pxHearing->GetList(), "Why does this return a pointer?!");
            pxHearing->GetList()->AddToList(pxKnowledge, true);
        }
    }
}
// match: 0x01453AF0
void Axon_Project_Brain::UpdateKnowledgeOfTarget(const Sniper2_SquadTarget *pxTarget)
{
    if (GetActorKnowledgeSystem() && pxTarget) {

        GetActorKnowledgeSystem()->UpdateKnowledgeFromSquad(pxTarget);
    }
}
// match: 0x01453B70
Sniper2_ClientEntity_Actor *Axon_Project_Brain::GetClientActor()
{
    return GetInterface().GetClientActor();
}
// match: 0x01453C80
Sniper2_ServerEntity_Actor &Axon_Project_Brain::GetActor()
{
    return GetInterface().GetActor();
}
// match: 0x01453CE0
const Sniper2_ServerEntity_Actor &Axon_Project_Brain::GetActor() const
{
    return GetInterface().GetActor();
}
// match: 0x01453DC0
unsigned int Axon_Project_Brain::GetBestTargetGuid() const
{
    if (m_pxKnowledgeSystem) {

        if (m_pxKnowledgeSystem->GetBestKnowledge()) {

            return m_pxKnowledgeSystem->GetBestKnowledge()->GetGuid();
        }
    }

    return ASURA_GUID_UNREGISTERED;
}
// match: 0x01453ED0
const Sniper2_Knowledge *Axon_Project_Brain::GetBestKnowledge() const
{
    if (m_pxKnowledgeSystem) {

        return m_pxKnowledgeSystem->GetBestKnowledge();
    }

    return NULL;
}
// match: 0x01453F60
const Sniper2_Knowledge *Axon_Project_Brain::GetBestHearingKnowledge() const
{
    if (m_pxKnowledgeSystem) {


        return m_pxKnowledgeSystem->GetBestHearingKnowledge();
    }

    return NULL;
}
// match: 0x01454010
const Sniper2_Knowledge *Axon_Project_Brain::GetKnowledgeOfActor(const unsigned int uActorGuid) const
{
    if (m_pxKnowledgeSystem) {


        return m_pxKnowledgeSystem->GetKnowledgeOfActor(uActorGuid);
    }

    return NULL;
}
// match: 0x01454090
bool Axon_Project_Brain::ShouldDiscardOldKnowledge() const
{
    const bool bShouldDiscardOldKnowledge = GetSquad() && GetSquad()->ShouldMemberDiscardKnowledge();

    return bShouldDiscardOldKnowledge;
}
// match: 0x01454130
bool Axon_Project_Brain::CanSee(const unsigned int uTargetGuid, const float fMaxKnowledgeAge) const
{
    unsigned int uActualTargetGuid = uTargetGuid;

    if (uTargetGuid < ASURA_GUID_TOOLSCREATEDENTITY_START) {

        Sniper2_ServerEntity_PlayerInfo *pxPlayer = Sniper2_ServerEntity_PlayerInfo::FindEntity(uTargetGuid);
        if (pxPlayer) {

            uActualTargetGuid = pxPlayer->GetPuppetGuid();
        }
    }










    const Sniper2_Knowledge *pxKnowledge = m_pxKnowledgeSystem && m_pxKnowledgeSystem->GetActorVisionSense() ? m_pxKnowledgeSystem->GetActorVisionSense()->GetVisionKnowledgeOfActor(uActualTargetGuid) : NULL;

    if (pxKnowledge && pxKnowledge->m_iSenseID == AXON_SENSE_TYPE_VISION) {

        if (pxKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_CURRENT) {

            return true;
        }
        else if (pxKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_HISTORICAL) {

            if (pxKnowledge->m_uPropagatedFrom == ASURA_GUID_UNREGISTERED) {

                if (pxKnowledge->m_fAge <= fMaxKnowledgeAge) {

                    return true;
                }

            } else {

                if (pxKnowledge->m_fAgeForOwnKnowledge <= fMaxKnowledgeAge) {

                    return true;
                }
            }
        }
    }

    return PARENT::CanSee(uTargetGuid, fMaxKnowledgeAge);
}
// match: 0x01454370
bool Axon_Project_Brain::UpdateClientActorPointer()
{

    m_pxClientOwnerActor = Sniper2_ClientEntity_Actor::FindEntity(GetOwnerGuid());
    return m_pxClientOwnerActor != NULL;
}
// match: 0x014543F0
void Axon_Project_Brain::SetWeaponModeScoped()
{
    m_eWeaponMode = WEAPON_MODE_SCOPED;












}
// match: 0x01454440
void Axon_Project_Brain::SetWeaponModeNormal()
{
    m_eWeaponMode = WEAPON_MODE_NORMAL;












}
// match: 0x01454490
void Axon_Project_Brain::SetWeaponState(Axon_Project_Brain::WEAPON_STATES eWeaponState)
{
    m_eWeaponState = eWeaponState;
}
// match: 0x014544E0
void Axon_Project_Brain::GetAISniperShotAimDir(const Asura_Vector_3 &xMuzzlePosition, Asura_Vector_3 &xShotAimDir)
{
    const unsigned int uTargetGuid = GetBestTargetGuid();
    const Sniper2_ServerEntity_Actor *pxActorTarget = Sniper2_ServerEntity_Actor::FindEntity(uTargetGuid);

    bool bTargetPosFoundOk = false;
    Asura_Vector_3 xTargetPosition;


    if (!pxActorTarget) {

        const Asura_Entity_Server *pxServerTarget = Asura_Entity_Server::FindEntity(uTargetGuid, true);


        if (pxServerTarget) {

            Asura_Any_Type xAnyType;
            if (pxServerTarget->GetProperty(ASURA_ENT_PROP_POSITION, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo(xTargetPosition)) {

                bTargetPosFoundOk = true;
            }
        }

    } else {

        Asura_Vector_3 xMuzzleToTargetVec = pxActorTarget->GetPosition() - xMuzzlePosition;
        const float fDistToTarget = xMuzzleToTargetVec.Magnitude();
        bool bHitTarget = true;


        if ((fDistToTarget > m_fInitialMissesMinRange && m_uNumInitialMisses > 0u) || GetAISniperShouldMiss()) {

            bHitTarget = false;

        } else {

            m_uNumInitialMisses = 0u;

            const float fHitProbability = Asura_Maths::ClampToRange(GetAISniperHitTargetProbabilityAtDistance(fDistToTarget) * m_fHitProbability, 0.0f, 100.0f);

            bHitTarget = Asura_Random::GetFloat(0.0f, 100.0f) < fHitProbability;
        }



        pxActorTarget->GetEyesPosition(xTargetPosition, false);

        if (!bHitTarget) {



            GetAISniperNearMissPosition(*pxActorTarget, xMuzzlePosition, xTargetPosition);
        }

        bTargetPosFoundOk = true;

    }

    if (bTargetPosFoundOk) {

        Asura_Vector_3 xOurEyePosition;
        GetPosition(xOurEyePosition, uASURA_HASHID_MARKER_EYES);

        xShotAimDir = xTargetPosition - xOurEyePosition;
        xShotAimDir.Normalise();

    } else {

        xShotAimDir = GetActor().GetAimDirection();
    }
}












// match: 0x01454960
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Axon_Project_Brain::GetAISniperNearMissPosition(const Sniper2_ServerEntity_Actor &xTargetActor, const Asura_Vector_3 &xMuzzlePosition, Asura_Vector_3 &xTargetPosition)
{
    bool bFoundObjectOrPolyToTarget = false;

    const float fProbability = Asura_Random::GetFloat(0.0f, 100.0f);
    const float fNearMissMaxRangeSq = m_fNearMissMaxRange * m_fNearMissMaxRange;

    Asura_Bounding_Box xTestBB;

    xTestBB.SetToPoint(xTargetPosition);
    xTestBB.Grow(m_fNearMissMaxRange);

    const float fNearMissHitObjectProbability = GetAISniperShouldMiss() ? m_fAlwaysMissHitObjectProbability : m_fNearMissHitObjectProbability;


    if (fProbability < fNearMissHitObjectProbability && m_fNearMissHitObjectCooldownTimer <= 0.0f) {

        struct NearMissObjectArrayType {
            unsigned int m_uObjectGuid;
            Asura_Vector_3 m_xObjectCentreOfMass;
        };


        NearMissObjectArrayType axValidNearMissObjectGuidAndPos[uSNIPER2_NEARMISS_OBJECT_GUID_ARRAY_SIZE];
        unsigned int uNumValidNearMissObjectGuids = 0;

        Asura_Physics_Broadphase_Query xQuery;
        xQuery.MakeQuery(xTestBB, true, false, false, true);

        for (const Asura_Physics_Broadphase_Entry *pxEntry = xQuery.GetFirstEntry(); pxEntry; pxEntry = pxEntry->GetNextEntry()) {

            Asura_Physics_RigidBodyInstance *pxBodyInstance = pxEntry->GetInstance();
            if (!pxBodyInstance) {

                continue;
            }

            const unsigned int uBodyInstanceGuid = pxBodyInstance->GetAssociatedEntityGuid();
            if (uBodyInstanceGuid == ASURA_GUID_UNREGISTERED) {

                continue;
            }

            Asura_Entity_Server *pxEntity = Asura_Entity_Server::FindEntity(uBodyInstanceGuid, true);
            if (!pxEntity || !pxEntity->IsEntityActive() || pxEntity->IsDestroyed()) {


                continue;
            }

            bool bNearMissObject = false;
            Asura_Vector_3 xCentreOfMass;

            const Sniper2_ServerEntity_PhysicsObject *pxPhysicsObject = Sniper2_ServerEntity_PhysicsObject::FindEntity(uBodyInstanceGuid);
            if (pxPhysicsObject) {

                if (pxPhysicsObject->IsUsedForNearMiss()) {

                    if (pxPhysicsObject->IsStatic() && !pxPhysicsObject->IsDamageable()) {

                        ASURA_ASSERTF(false, "Physics Object %u flagged as Use For Near Miss, but static and not damageable", pxPhysicsObject->GetGuid());
                        continue;
                    }

                    bNearMissObject = true;
                    xCentreOfMass = pxPhysicsObject->GetCentreOfMass();
                }

            } else {

                const Sniper2_ServerEntity_Container *pxServerContainer = Sniper2_ServerEntity_Container::FindEntity(uBodyInstanceGuid);
                if (pxServerContainer && pxServerContainer->IsUsedForNearMiss()) {

                    Sniper2_ClientEntity_Container *const pxClientContainer = Sniper2_ClientEntity_Container::FindEntity(uBodyInstanceGuid);
                    if (pxClientContainer) {

                        const unsigned int uContainerUID = pxClientContainer->FindUniqueIDFromRigidBodyHandle(pxBodyInstance->GetHandle());

                        if (uContainerUID == uASURA_CONTAINER_UNIQUE_ID_INVALID) {


                            continue;
                        }

                        const Asura_Physics_Object *pxContainerPhysicsObject = pxClientContainer->GetPhysicsObject(uContainerUID);
                        if (pxContainerPhysicsObject) {

                            bNearMissObject = true;
                            xCentreOfMass = pxContainerPhysicsObject->GetCentreOfMass();
                        }
                    }
                }
            }

            if (bNearMissObject) {

                const Asura_Vector_3 xTargetToNearMissObjectVec = xCentreOfMass - xTargetPosition;


                if (xTargetToNearMissObjectVec.MagnitudeSquared() < fNearMissMaxRangeSq) {


                    if (uNumValidNearMissObjectGuids < uSNIPER2_NEARMISS_OBJECT_GUID_ARRAY_SIZE) {

                        axValidNearMissObjectGuidAndPos[uNumValidNearMissObjectGuids].m_uObjectGuid = uBodyInstanceGuid;
                        axValidNearMissObjectGuidAndPos[uNumValidNearMissObjectGuids].m_xObjectCentreOfMass = xCentreOfMass;

                        uNumValidNearMissObjectGuids++;
                    }


                    if (uNumValidNearMissObjectGuids >= uSNIPER2_NEARMISS_OBJECT_GUID_ARRAY_SIZE) {

                        break;
                    }
                }
            }
        }


        if (uNumValidNearMissObjectGuids > 0) {

            unsigned int uObjectGuidToLOSTest = ASURA_GUID_UNREGISTERED;
            Asura_Vector_3 xObjectsCentreOfMass;

            const unsigned int uRandomObjectArrayNdx = Asura_Random::GetIntU(0u, uNumValidNearMissObjectGuids - 1);

            uObjectGuidToLOSTest = axValidNearMissObjectGuidAndPos[uRandomObjectArrayNdx].m_uObjectGuid;
            xObjectsCentreOfMass = axValidNearMissObjectGuidAndPos[uRandomObjectArrayNdx].m_xObjectCentreOfMass;

            Asura_Vector_3 xMuzzleToObjectsCentreOfMassVec = xObjectsCentreOfMass - xMuzzlePosition;
            const float fDistToObjectsCentreOfMass = xMuzzleToObjectsCentreOfMassVec.Normalise();


            Asura_LOS_InputData xInputData(xMuzzlePosition, xMuzzleToObjectsCentreOfMassVec, GetOwnerGuid(), fDistToObjectsCentreOfMass, true);

            const Asura_LOS_OutputData *pxOutputData = Asura_LOS::TestAgainstEverything(&xInputData);

            if (pxOutputData->m_uHitEntity == uObjectGuidToLOSTest) {


                xTargetPosition = xObjectsCentreOfMass;

                m_fNearMissHitObjectCooldownTimer = GetAISniperShouldMiss() ? m_fAlwaysMissHitObjectCooldownTime : m_fNearMissHitObjectCooldownTime;

                bFoundObjectOrPolyToTarget = true;
            }
        }
    }
    else if (fProbability < m_fNearMissHitPolyProbability) {


        Asura_Physics_EnvironmentCache xCache;


        xCache.SetFlagsOfPolysToIgnore(2);


        xCache.SetFacesOnly(true);

        xCache.Update(xTestBB, 0.0f);

        const Asura_Physics_EnvironmentCache_Face *pxFace = xCache.GetFaceList();

        Asura_AVector3 xMuzzlePosAVector(xMuzzlePosition);
        xMuzzlePosAVector.Normalise();

        Asura_Vector_3 axValidNearMissPolyPosition[uSNIPER2_NEARMISS_POLY_ARRAY_SIZE];
        unsigned int uNumValidNearPolyPositions = 0;

        while (pxFace) {

            const unsigned short uFaceFlags = static_cast<unsigned short>(Asura_Physics_Environment::GetFaceFlags(pxFace->m_uFaceID));


            if (uFaceFlags & 0x1000) {

                const Asura_Physics_Tri xTri(pxFace->m_uFaceID);

                Asura_AVector3 xClosestPointOnTri;

                Asura_Maths::FindClosestPointOnTriangle(Asura_AVector3(xTargetPosition), xTri.GetVertexArray()[0], xTri.GetVertexArray()[1], xTri.GetVertexArray()[2], xClosestPointOnTri);
                const Asura_AVector3 xTargetToClosestPointOnTriVec = xClosestPointOnTri - Asura_AVector3(xTargetPosition);


                if (xTargetToClosestPointOnTriVec.MagnitudeSquared() < fNearMissMaxRangeSq) {


                    Asura_AVector3 xTriNormalAVector;
                    xTri.GetNormal(xTriNormalAVector);

                    const float fDot = xMuzzlePosAVector * xTriNormalAVector;


                    if (fDot > 0.0f) {

                        if (uNumValidNearPolyPositions < uSNIPER2_NEARMISS_POLY_ARRAY_SIZE) {

                            axValidNearMissPolyPosition[uNumValidNearPolyPositions] = xClosestPointOnTri;
                            uNumValidNearPolyPositions++;
                        }


                        if (uNumValidNearPolyPositions >= uSNIPER2_NEARMISS_POLY_ARRAY_SIZE) {

                            break;
                        }

                    }
                }
            }
            pxFace = pxFace->m_pxNext;
        }


        if (uNumValidNearPolyPositions > 0) {

            Asura_Vector_3 xNearMissPolyPos;

            const unsigned int uRandomPolyPosArrayNdx = Asura_Random::GetIntU(0u, uNumValidNearPolyPositions - 1);

            xNearMissPolyPos = axValidNearMissPolyPosition[uRandomPolyPosArrayNdx];


            Asura_Vector_3 xMuzzleToPointOnPolyVec = xNearMissPolyPos - xMuzzlePosition;
            const float fDistToPointOnPoly = xMuzzleToPointOnPolyVec.Normalise();


            Asura_LOS_InputData xInputData(xMuzzlePosition, xMuzzleToPointOnPolyVec, GetOwnerGuid(), fDistToPointOnPoly + 0.1f, true);

            const Asura_LOS_OutputData *pxOutputData = Asura_LOS::TestAgainstEverything(&xInputData);


            if (pxOutputData->m_bHitEnvironment && pxOutputData->m_uHitEntity == Asura_LOS::uNO_ENTITY) {


                if (Asura_Maths::ApproximatelyEquals(pxOutputData->m_fDistanceToIntersection, fDistToPointOnPoly, 0.1f)) {


                    xTargetPosition = xNearMissPolyPos;

                    bFoundObjectOrPolyToTarget = true;
                }
            }
        }
    }



    if (!bFoundObjectOrPolyToTarget) {


        if (xTargetActor.GetStance() == SNIPER2_PRONE) {

            xTargetPosition.y -= dbg_fNearMissProneTargetVerticalOffset;
            xTargetPosition.x += Asura_Random::GetFloat(-dbg_fNearMissProneTargetHorizontalOffset, dbg_fNearMissProneTargetHorizontalOffset);
            xTargetPosition.z += Asura_Random::GetFloat(-dbg_fNearMissProneTargetHorizontalOffset, dbg_fNearMissProneTargetHorizontalOffset);

        } else {

            Asura_Vector_3 xTargetChestPos;
            xTargetActor.GetChestPosition(xTargetChestPos, false);

            const float fRandomAngle = Asura_Random::GetFloat(Asura_Maths::Deg180, Asura_Maths::Deg360);
            Asura_Vector_3 xRandomPosOnCircle(Asura_Maths::Cosine(fRandomAngle), Asura_Maths::Sine(fRandomAngle), 0.0f);
            xRandomPosOnCircle *= dbg_fNearMissTargetCircleRadius;

            Asura_Vector_3 xMuzzleToTargetChestPos = xTargetChestPos - xMuzzlePosition;
            xMuzzleToTargetChestPos.Normalise();

            Asura_Matrix_3x3 xRotationMat;
            Asura_Maths::OrientationFromDirection(xRotationMat, xMuzzleToTargetChestPos);

            Asura_Quat xRotation;
            xRotation.FromMatrix(xRotationMat);
            xRandomPosOnCircle = xRotation.RotateVector(xRandomPosOnCircle);

            xTargetPosition = xTargetChestPos + xRandomPosOnCircle;
        }
    }
}

// match: 0x01455E60
float Axon_Project_Brain::GetAISniperHitTargetProbabilityAtDistance(const float fDistanceToTarget) const {
    if (m_pxAISniperHitProbabilityDistanceGraph) {

        return m_pxAISniperHitProbabilityDistanceGraph->GetValueAtTime(Asura_Maths::ClampToRange(fDistanceToTarget / m_fHitProbabilityRange, 0.0f, 1.0f));
    }

    return 1.0f;
}
// match: 0x01455F40
void Axon_Project_Brain::DecrementNumInitialMisses()
{
    if (m_uNumInitialMisses > 0u) {

        m_uNumInitialMisses--;
    }
}
// match: 0x01455FA0
void Axon_Project_Brain::GenerateNumShotsBeforeRelocateFromMinMax()
{
    m_uNumShotsBeforeRelocate = Asura_Random::GetIntU(m_uMinShotsBeforeRelocate, m_uMaxShotsBeforeRelocate);
}
// match: 0x01456020
void Axon_Project_Brain::DecrementNumShotsBeforeRelocate()
{
    if (m_uNumShotsBeforeRelocate > 0u) {

        m_uNumShotsBeforeRelocate--;
    }
}
// match: 0x01456080
Asura_Vector_3 Axon_Project_Brain::GetPredictedProjectileImpactPos() const
{
    const Sniper2_Inventory_System *pxInventorySystem = GetActor().GetInventorySystem();

    if (pxInventorySystem) {

        const Sniper2_InventoryItem_Projectile *pxGrenade = static_cast<const Sniper2_InventoryItem_Projectile *>(pxInventorySystem->GetItemByType(uSNIPER2_INVENTORY_GROUPHASH_ITEM, SNIPER2_INVENTORYITEMTYPE_PROJECTILE));

        if (pxGrenade) {

            if (pxGrenade->GetCurrentQuantity() > 0u) {

                return pxGrenade->GetPredictedProjectileImpactPos();
            }
        }
    }

    return Asura_Maths::ZeroVector3;
}
// match: 0x01456170
void Axon_Project_Brain::SetAlertState(SNIPER2_AI_ALERT_STATE eAlertState)
{









    if ((m_eAlertState == SNIPER2_ALERT_STATE_PASSIVE || m_eAlertState == SNIPER2_ALERT_STATE_SUSPICIOUS) && (eAlertState == SNIPER2_ALERT_STATE_ALERT || eAlertState == SNIPER2_ALERT_STATE_AGGRESSIVE)) {



        if (!m_bForcedToMountTurret) {

            m_bInitiallyAlerted = true;
        }
    }
    else if (eAlertState == SNIPER2_ALERT_STATE_PASSIVE || eAlertState == SNIPER2_ALERT_STATE_SUSPICIOUS) {

        m_bInitiallyAlerted = false;
    }

    if (m_eAlertState != eAlertState && eAlertState == SNIPER2_ALERT_STATE_PASSIVE) {

        GetActor().PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_RETURN_TO_PASSIVE);
    }

    m_eAlertState = eAlertState;
}

// match: 0x01456260
bool Axon_Project_Brain::HasGrenade() const
{
    const Sniper2_Inventory_System *pxInventorySystem = GetActor().GetInventorySystem();

    if (pxInventorySystem) {

        const Sniper2_InventoryItem_Projectile *pxGrenade = static_cast<const Sniper2_InventoryItem_Projectile *>(pxInventorySystem->GetItemByType(uSNIPER2_INVENTORY_GROUPHASH_ITEM, SNIPER2_INVENTORYITEMTYPE_PROJECTILE));

        if (pxGrenade) {

            return pxGrenade->GetCurrentQuantity() > 0u;
        }
    }

    return false;
}

// match: 0x01456330
void Axon_Project_Brain::TestAndSetRescuePositionAsLeftOrRight() {
    if (GetActorToRescueGuid() == ASURA_GUID_UNREGISTERED) {

        ASURA_ASSERT(false, "Axon_Project_Brain::TestAndSetRescuePositionAsLeftOrRight(): No actor to rescue has been setup");
        return;
    }

    Sniper2_ServerEntity_Actor *pxActorToRescue = Sniper2_ServerEntity_Actor::FindEntity(GetActorToRescueGuid());
    if (!pxActorToRescue) {

        ASURA_ASSERT(false, "Axon_Project_Brain::TestSetRescuePositionAsLeftOrRight(): Actor to rescue cannot be found in Actors list");
        return;
    }

    float fDistToRescueLeftPos = LargeFloat;
    float fDistToRescueRightPos = LargeFloat;

    if (pxActorToRescue->CanBeRescuedFromLeft()) {

        fDistToRescueLeftPos = (pxActorToRescue->GetRescuePositionFromLeft() - GetActor().GetPosition()).MagnitudeSquared();
    }

    if (pxActorToRescue->CanBeRescuedFromRight()) {

        fDistToRescueRightPos = (pxActorToRescue->GetRescuePositionFromRight() - GetActor().GetPosition()).MagnitudeSquared();
    }


    m_bRescuingFromLeft = fDistToRescueLeftPos < fDistToRescueRightPos;
}
// match: 0x014566B0
void Axon_Project_Brain::SetResuscitateOnTheSpotUsingProbability()
{
    m_bResuscitateOnTheSpot = Asura_Random::GetFloat(0.0f, 100.0f) < GetActor().GetAIIncapacitatedResusOnTheSpotProbability();
}
// match: 0x014567B0
Asura_Vector_3 Axon_Project_Brain::GetRescueApproachPosition() const
{
    if (GetActorToRescueGuid() == ASURA_GUID_UNREGISTERED) {

        return Asura_Maths::ZeroVector3;
    }

    Sniper2_ServerEntity_Actor *pxActorToRescue = Sniper2_ServerEntity_Actor::FindEntity(GetActorToRescueGuid());

    if (!pxActorToRescue) {

        return Asura_Maths::ZeroVector3;
    }

    return IsRescuingFromLeft() ? pxActorToRescue->GetRescueApproachPositionFromLeft() : pxActorToRescue->GetRescueApproachPositionFromRight();
}
// match: 0x01456910
Asura_Vector_3 Axon_Project_Brain::GetRescuePosition() const
{
    if (GetActorToRescueGuid() == ASURA_GUID_UNREGISTERED) {

        return Asura_Maths::ZeroVector3;
    }

    Sniper2_ServerEntity_Actor *pxActorToRescue = Sniper2_ServerEntity_Actor::FindEntity(GetActorToRescueGuid());

    if (!pxActorToRescue) {

        return Asura_Maths::ZeroVector3;
    }

    return IsRescuingFromLeft() ? pxActorToRescue->GetRescuePositionFromLeft() : pxActorToRescue->GetRescuePositionFromRight();
}
// match: 0x01456A30
bool Axon_Project_Brain::UseRescueBehaviour() const
{
    return GetActorToRescueGuid() != ASURA_GUID_UNREGISTERED;
}
// match: 0x01456A90
void Axon_Project_Brain::ClearMemberVariablesInRescuedActor()
{


    const unsigned int uActorToRescueGuid = GetActorToRescueGuid();

    if (uActorToRescueGuid != ASURA_GUID_UNREGISTERED) {

        Sniper2_ServerEntity_Actor *pxServerActorToRescue = Sniper2_ServerEntity_Actor::FindEntity(uActorToRescueGuid);
        if (pxServerActorToRescue) {

            pxServerActorToRescue->SetIsBeingRescued(false);
        }

        Sniper2_ClientEntity_Actor *pxClientActorToRescue = Sniper2_ClientEntity_Actor::FindEntity(uActorToRescueGuid);
        if (pxClientActorToRescue) {

            pxClientActorToRescue->SetBeingCarriedByGuid(ASURA_GUID_UNREGISTERED);
            pxClientActorToRescue->SetCarryState(SNIPER2_NUM_CARRY_STATES);
        }
    }
}
// match: 0x01456BC0
void Axon_Project_Brain::UpdateShouldUseTurretBehaviour()
{
    if (GetTurretToMountGuid() == ASURA_GUID_UNREGISTERED) {

        m_bUseTurretBehaviour = false;
        return;
    }

    Sniper2_ServerEntity_Turret *pxTurret = Sniper2_ServerEntity_Turret::FindEntity(GetTurretToMountGuid());
    if (pxTurret) {

        bool bMounting = false;
        bool bTurretOccupied = pxTurret->GetOccupierGuid() != ASURA_GUID_UNREGISTERED;
        bool bMounted = bTurretOccupied && GetActor().GetOccupiedTurretGuid() == GetTurretToMountGuid();


        if (GetActor().GetOccupiedTurretGuid() != GetTurretToMountGuid()) {

            if (bTurretOccupied) {

                if (pxTurret->GetOccupierGuid() != GetOwnerGuid()) {

                    SetTurretToMountGuid(ASURA_GUID_UNREGISTERED, false);
                    m_bUseTurretBehaviour = false;
                    return;
                }
                else {


                    bMounting = true;
                }
            }
        }


        m_bUseTurretBehaviour = !bTurretOccupied || bMounting || bMounted || ShouldDismountTurret();

    } else {

        SetTurretToMountGuid(ASURA_GUID_UNREGISTERED, false);
        m_bUseTurretBehaviour = false;
    }
}
// match: 0x01456E40
void Axon_Project_Brain::SetTurretToMountGuid(const unsigned int uTurretToMountGuid, const bool bDesignerForced)
{
    m_uTurretToMountGuid = uTurretToMountGuid;
    m_bForcedToMountTurret = bDesignerForced;

    m_bRequestDismountTurret = false;
    m_bIsDismountingTurret = false;
}
// match: 0x01456EB0
void Axon_Project_Brain::RequestDismountTurret()
{
    if (GetTurretToMountGuid() == ASURA_GUID_UNREGISTERED) {

        return;
    }


    if (GetActor().GetOccupiedTurretGuid() != GetTurretToMountGuid()) {

        Sniper2_ServerEntity_Turret *pxTurret = Sniper2_ServerEntity_Turret::FindEntity(GetTurretToMountGuid());
        if (pxTurret && pxTurret->GetOccupierGuid() == GetOwnerGuid()) {


            m_bRequestDismountTurret = true;

        } else {

            SetTurretToMountGuid(ASURA_GUID_UNREGISTERED, false);
        }

    } else {

        m_bRequestDismountTurret = true;
    }
}
// match: 0x01456FA0
Asura_Vector_3 Axon_Project_Brain::GetTurretToMountPosition() const
{
    Asura_Vector_3 xTurretToMountPosition(Asura_Maths::ZeroVector3);

    Sniper2_ServerEntity_Turret *pxTurret = Sniper2_ServerEntity_Turret::FindEntity(GetTurretToMountGuid());
    if (pxTurret) {

        pxTurret->GetMountPosition(xTurretToMountPosition);
    }

    return xTurretToMountPosition;
}


// match: 0x01457090
Asura_Vector_3 Axon_Project_Brain::GetTurretIdleAimPosition() const
{
    Asura_Vector_3 xTurretPos;
    Asura_Vector_3 xTurretIdleAimDir;

    const Sniper2_ServerEntity_Turret *pxTurret = Sniper2_ServerEntity_Turret::FindEntity(GetTurretToMountGuid());
    if (pxTurret) {

        xTurretPos = pxTurret->GetPosition();
        xTurretPos.y -= 1.2f;


        const float fHorizAngleLimit = Asura_Maths::ClampToRange(pxTurret->GetHorizAngleLimit() * 0.5f, 0.0f, Asura_Maths::Deg90 * 0.5f);
        const float fRandAngleInHorizFiringCone = Asura_Random::GetFloat(-fHorizAngleLimit, fHorizAngleLimit);


        Asura_Vector_3 xRandomHorizDir(Asura_Maths::Sine(fRandAngleInHorizFiringCone), 0.0f, 1.0f);
        xRandomHorizDir *= dbg_fIdleAimPosDistFromTurret;

        Asura_Matrix_3x3 xRotationMat;
        Asura_Maths::OrientationFromDirection(xRotationMat, pxTurret->GetOrientation().GetColumn2());

        Asura_Quat xRotation;
        xRotation.FromMatrix(xRotationMat);


        xTurretIdleAimDir = xRotation.RotateVector(xRandomHorizDir);

    } else {


        GetPosition(xTurretPos, uASURA_HASHID_MARKER_TARGET_1);
        GetLookDirection(xTurretIdleAimDir);

        xTurretIdleAimDir *= dbg_fIdleAimPosDistFromTurret;
    }

    return xTurretPos + xTurretIdleAimDir;
}



// match: 0x01457490
Asura_Vector_3 Axon_Project_Brain::GetTurretToMountApproachPosition() const
{
    Asura_Vector_3 xTurretToMountApproachPosition(Asura_Maths::ZeroVector3);

    Sniper2_ServerEntity_Turret *pxTurret = Sniper2_ServerEntity_Turret::FindEntity(GetTurretToMountGuid());
    if (pxTurret) {

        Asura_Vector_3 xTurretDirection = pxTurret->GetOrientation().GetColumn2();
        const Asura_Vector_3 &xTurretPos = pxTurret->GetPosition();

        xTurretToMountApproachPosition = xTurretPos + xTurretDirection * dbg_fApproachDistBehindTurretMountPos;
    }

    return xTurretToMountApproachPosition;
}
// match: 0x01457660
bool Axon_Project_Brain::UseTurretBehaviour() const
{
    return m_bUseTurretBehaviour;
}
// match: 0x014576A0
bool Axon_Project_Brain::ShouldDismountTurret() const
{
    return m_bRequestDismountTurret || m_bIsDismountingTurret;
}
// match: 0x01457720
bool Axon_Project_Brain::IsAtSniperPoint() const
{

    if (m_uCurrentSniperPoint == ASURA_GUID_UNREGISTERED) { return false; }

    return m_xCurrentSniperPoint.m_uGuid != ASURA_GUID_UNREGISTERED;
}
// match: 0x01457790
Sniper2_ServerEntity_Squad_Infantry *Axon_Project_Brain::GetSquad() const
{
    return GetInterface().GetSquad();
}
// match: 0x014577F0
void Axon_Project_Brain::RequestActiveCollisionAvoidance(const Sniper2_CollisionAvoider::AvoidanceData &xObjectToAvoid)
{
    m_xCollisionAvoider.RequestActiveAvoidance(xObjectToAvoid);
}
// match: 0x01457850
void Axon_Project_Brain::SendTurnMessage(const float fTurnAngle)
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_REQUEST_TURN, sizeof(Sniper2_Message_Actor_RequestTurn), GetActor().GetClassification(), NULL);
    if (pxMessage) {

        Sniper2_Message_Actor_RequestTurn *pxData = static_cast<Sniper2_Message_Actor_RequestTurn *>(pxMessage->GetData());
        pxData->SetTurnAngle(fTurnAngle);
        pxMessage->SetToGuid(ASURA_GUID_MY_CLIENT_ENTITIES);
        pxMessage->SetFromGuid(GetActor().GetGuid());
        Asura_Network::Send(pxMessage, true, true);
    }
}
// match: 0x014579C0
void Axon_Project_Brain::RegisterDamage(unsigned int uSourceGuid, float fDamageAmount, unsigned int uDamageType)
{

    if (uSourceGuid != ASURA_GUID_UNREGISTERED && GetActorKnowledgeSystem()) {

        Sniper2_ServerEntity_PhysicalObject *pxSource = Sniper2_ServerEntity_PhysicalObject::FindEntity(uSourceGuid);



        if (pxSource && pxSource->GetClassification() == SNIPER2_ENTITYCLASS_TURRET) {

            Sniper2_ServerEntity_Turret *pxTurret = static_cast<Sniper2_ServerEntity_Turret *>(pxSource);
            pxSource = Sniper2_ServerEntity_PhysicalObject::FindEntity(pxTurret->GetOccupierGuid());
        }

        if (pxSource) {

            Asura_Vector_3 xOurPosition;
            m_xOwnerInterface.GetPosition(xOurPosition, 0u);
            Asura_Vector_3 xSourcePosition(pxSource->GetPosition());

            Asura_Vector_3 xDirection = xSourcePosition - xOurPosition;
            float fDistance = xDirection.Normalise();

            GetActorKnowledgeSystem()->AddTouchData(uSourceGuid, pxSource->GetClassification(), fDamageAmount, xSourcePosition, xDirection, uDamageType, fDistance);
        }
    }
}
// match: 0x01457C10
void Axon_Project_Brain::PushOwnerPhysicsObjectType(const int iType)
{
    PARENT::PushOwnerPhysicsObjectType(iType);


    m_iCurrentAIRequestedPhysicsObjectType = iType;
}
// match: 0x01457C80
void Axon_Project_Brain::PopOwnerPhysicsObjectType()
{

    const int *piBack = m_xOwnerPhyObjTypeStack.GetBack();
    if (piBack) {

        m_iCurrentAIRequestedPhysicsObjectType = *piBack;

    } else {

        m_iCurrentAIRequestedPhysicsObjectType = -1;
    }

    PARENT::PopOwnerPhysicsObjectType();
}
// match: 0x01457D10
bool Axon_Project_Brain::HasForcedTarget() const
{
    return m_xForcedTarget.m_uGuid != ASURA_GUID_UNREGISTERED;
}
// match: 0x01457D60
bool Axon_Project_Brain::IsForcedTargetAnActor() const
{
    if (m_xForcedTarget.m_uGuid != ASURA_GUID_UNREGISTERED) {

        const Sniper2_ServerEntity_Actor *pxActorTarget = Sniper2_ServerEntity_Actor::FindEntity(m_xForcedTarget.m_uGuid);

        return pxActorTarget != NULL;
    }

    return false;
}
// match: 0x01457DF0
void Axon_Project_Brain::GetBurstFireMinAndMaxPause(float &fMinPause, float &fMaxPause, const float fDistanceToTaget)
{
    Asura_Vector_2 xMinMaxBurstPause;
    if (m_pxBurstFirePauseVSDistanceGraph) {

        xMinMaxBurstPause = m_pxBurstFirePauseVSDistanceGraph->GetValueAtTime(Asura_Maths::ClampToRange(fDistanceToTaget / m_fBurstFireMaxDistance, 0.0f, 1.0f));

        fMinPause = xMinMaxBurstPause.x;
        fMaxPause = xMinMaxBurstPause.y;

    } else {

        fMinPause = m_fBurstFireMinPause;
        fMaxPause = m_fBurstFireMaxPause;
    }
}
// match: 0x01457F80
void Axon_Project_Brain::GetBurstFireTurretMinAndMaxPause(float &fMinPause, float &fMaxPause, const float fDistanceToTaget)
{
    Asura_Vector_2 xMinMaxBurstPause;
    if (m_pxBurstFireTurretPauseVSDistanceGraph) {

        xMinMaxBurstPause = m_pxBurstFireTurretPauseVSDistanceGraph->GetValueAtTime(Asura_Maths::ClampToRange(fDistanceToTaget / m_fBurstFireTurretMaxDistance, 0.0f, 1.0f));

        fMinPause = xMinMaxBurstPause.x;
        fMaxPause = xMinMaxBurstPause.y;

    } else {

        fMinPause = m_fBurstFireTurretMinPause;
        fMaxPause = m_fBurstFireTurretMaxPause;
    }
}

// match: 0x01458110
const Sniper2_BehaviourParams_BTD_ModifyTraversal *Axon_Project_Brain::GetModifyTraversalParams(const Axon_Behaviour &xThisBehaviour) const
{
    const Axon_Behaviour *pxParent = xThisBehaviour.GetParent();
    while (pxParent && !pxParent->IsBaseOrDerivativeOf(SNIPER2_BEHAVIOUR_TYPE_BTD_MODIFYTRAVERSAL)) {

        pxParent = pxParent->GetParent();
    }

    if (pxParent) {


        const Sniper2_Behaviour_BTD_ModifyTraversal &xMTBehaviour = static_cast<const Sniper2_Behaviour_BTD_ModifyTraversal &>(*pxParent);
        return &static_cast<const Sniper2_BehaviourParams_BTD_ModifyTraversal &>(xMTBehaviour.GetParams());
    }

    return NULL;
}
// match: 0x01458220
bool Axon_Project_Brain::ShouldSniperDoGlint() const
{
    if (m_fSniperTimeSinceLastGlint > 0.0f || !Sniper2_Settings::IsGlintEnabled()) {

        return false;
    }


    for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true); !xIt.Done(); xIt.Next()) {

        const Sniper2_ServerEntity_PlayerInfo *pxCurrentPlayer = xIt.GetCurrent();

        if (pxCurrentPlayer) {

            const Sniper2_ServerEntity_Actor *pxCPActor = pxCurrentPlayer->GetPuppet();

            if (pxCPActor) {


                Asura_Vector_3 xPlayerToSniperVec = GetActor().GetPosition() - pxCPActor->GetPosition();
                xPlayerToSniperVec.Normalise();

                Asura_Vector_3 xPlayerFwd = pxCPActor->GetOrientation().GetColumn2();
                xPlayerFwd.Normalise();

                const float fDot = xPlayerToSniperVec * xPlayerFwd;

                if (fDot < m_fCosinePlayerLookAngleToSeeGlint) {


                    return false;
                }


                Asura_Vector_3 xSniperToPlayerVec = pxCPActor->GetPosition() - GetActor().GetPosition();
                Asura_Vector_3 xSniperAimDir(GetActor().GetAimDirection());
                xSniperToPlayerVec.Normalise();
                xSniperAimDir.Normalise();

                const float fAngleToPlayer = Asura_Maths::Abs(Asura_Maths::ArcCosine(xSniperToPlayerVec * xSniperAimDir));
                const float fGlintOuterRadiusRad = Asura_Maths::DegToRad(Sniper2_RangedWeapon_ClientEffectsHandler::GetGlintConeOuterRadius());


                if (fAngleToPlayer > fGlintOuterRadiusRad) {

                    return false;
                }
            }
        }
    }


    return true;
}
// match: 0x01458880
void Axon_Project_Brain::SniperDoGlint()
{
    Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = GetActor().GetCurrentWeapon();


    if (Sniper2_Settings::IsGlintEnabled() && GetActor().IsAISniper()) {

        if (pxCurrentWeapon && pxCurrentWeapon->GetWeaponType() == SNIPER2_WT_RIFLE) {

            pxCurrentWeapon->PlayGlintEffect();

            m_fSniperTimeSinceLastGlint = m_fSniperTimeDelayBetweenGlints;
        }
    }
}

// match: 0x014589E0
bool Axon_Project_Brain::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const {
    switch (uProperty) {
    case SNIPER2_ENT_PROP_AI_CURRENT_THREAT:
    {

        if (GetActorKnowledgeSystem() && GetActorKnowledgeSystem()->GetBestKnowledge()) {

            xValue = Asura_GuidAndUserData(GetActorKnowledgeSystem()->GetBestKnowledge()->GetGuid(), SNIPER2_ENTITYCLASS_ACTOR);

        } else {

            xValue = Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_ACTOR);
        }
        return true;
    }
    case SNIPER2_ENT_PROP_AI_CURRENT_TACTICAL_NODE:
    {

        if (m_xNavData.m_uRouteLength > 0) {

            unsigned int uCurrentRouteSeg = m_xNavData.m_uCurrentRouteSegmentIndex;

            xValue = Asura_GuidAndUserData(m_xNavData.m_puRoute[uCurrentRouteSeg], SNIPER2_ENTITYCLASS_TACTICALNODE);

        } else {

            xValue = Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_TACTICALNODE);
        }

        return true;
    }

    case SNIPER2_ENT_PROP_AI_ALERT_STATE:
    {
        Asura_Enum_Wrapper xEnumWrapper;
        xEnumWrapper.m_iValue = GetAlertState();
        xEnumWrapper.m_uTypeHashID = s_uSNIPER2_AI_ALERT_STATE_ENUM_HASH;
        xValue = xEnumWrapper;
        return true;
    }

    case uAXON_PROP_CTK_POSITION:
    {
        xValue = Asura_Maths::ZeroVector3;

        const Sniper2_Knowledge *pxBestThreat = GetBestKnowledge();
        if (pxBestThreat) {

            xValue = pxBestThreat->m_xPosition;
        }
        return true;
    }

    case uAXON_PROP_CTK_SENSE_TYPE:
    {
        Asura_Enum_Wrapper xEnumWrapper(AXON_SENSE_TYPE_INVALID, uAXON_SENSE_TYPE_ENUM_HASH);

        const Sniper2_Knowledge *pxBestThreat = GetBestKnowledge();
        if (pxBestThreat) {

            xEnumWrapper.m_iValue = pxBestThreat->m_iSenseID;
        }

        xValue = xEnumWrapper;

        return true;
    }

    case SNIPER2_ENT_PROP_AI_CTK_SOUND_TYPE:
    {
        Asura_Enum_Wrapper xEnumWrapper(0, s_uSNIPER2_AI_SOUND_TYPE_ENUM_HASH);

        const Sniper2_Knowledge *pxBestThreat = GetBestKnowledge();
        if (pxBestThreat && pxBestThreat->m_iSenseID == AXON_SENSE_TYPE_HEARING) {

            xEnumWrapper.m_iValue = pxBestThreat->m_uTypeInformation;
        }

        xValue = xEnumWrapper;

        return true;
    }

    case SNIPER2_ENT_PROP_AI_CTK_VISION_TYPE:
    {
        Asura_Enum_Wrapper xEnumWrapper(0, s_uSNIPER2_AI_VISION_TYPE_ENUM_HASH);

        const Sniper2_Knowledge *pxBestThreat = GetBestKnowledge();
        if (pxBestThreat && pxBestThreat->m_iSenseID == AXON_SENSE_TYPE_VISION) {

            xEnumWrapper.m_iValue = pxBestThreat->m_uTypeInformation;
        }

        xValue = xEnumWrapper;

        return true;
    }

    case SNIPER2_ENT_PROP_AI_CTK_TOUCH_TYPE:
    {
        Asura_Enum_Wrapper xEnumWrapper(SNIPER2_TOUCH_TYPE_COLLISION, s_uSNIPER2_AI_TOUCH_TYPE_ENUM_HASH);

        const Sniper2_Knowledge *pxBestThreat = GetBestKnowledge();
        if (pxBestThreat && pxBestThreat->m_iSenseID == AXON_SENSE_TYPE_TOUCH) {

            xEnumWrapper.m_iValue = pxBestThreat->m_uTypeInformation ? SNIPER2_TOUCH_TYPE_DAMAGE : SNIPER2_TOUCH_TYPE_COLLISION;
        }

        xValue = xEnumWrapper;
        return true;
    }

    case SNIPER2_ENT_PROP_AI_KNOWLEDGE_STATE:
    {
        Asura_Enum_Wrapper xState(Sniper2_Knowledge::STATE_INFO_NOT_SET, s_uSNIPER2_AI_KNOWLEDGE_STATE_ENUM_HASH);
        int iKnowledgeID = 0;
        if (xAdditionalData.CopyTo(iKnowledgeID)) {

            const Sniper2_Knowledge *pxKnowledge = GetActorKnowledgeSystem()->GetKnowledgeByID(iKnowledgeID);
            if (pxKnowledge) {

                xState.m_iValue = pxKnowledge->m_uStateInformation;
            }
        }

        xValue = xState;
        return true;
    }

    case SNIPER2_ENT_PROP_AI_CTK_ID:
    {
        xValue = 0;

        const Sniper2_Knowledge *pxBestThreat = GetBestKnowledge();
        if (pxBestThreat) {

            xValue = static_cast<int>(pxBestThreat->m_uKnowledgeID);
        }

        return true;
    }

    case SNIPER2_ENT_PROP_AI_KNOWLEDGE_HEARD_RICOCHET:
    {
        if (GetActorKnowledgeSystem() && GetActorKnowledgeSystem()->GetActorHearingSense()) {

            const Sniper2_Knowledge *pxRicochet = GetActorKnowledgeSystem()->GetActorHearingSense()->GetMostRecentRicochet();
            if (pxRicochet) {

                xValue = true;

            } else {

                xValue = false;
            }

        } else {

            xValue = false;
        }

        return true;
    }

    case SNIPER2_ENT_PROP_AI_KNOWLEDGE_RICOCHET_AGE:
    {
        if (GetActorKnowledgeSystem() && GetActorKnowledgeSystem()->GetActorHearingSense()) {

            const Sniper2_Knowledge *pxRicochet = GetActorKnowledgeSystem()->GetActorHearingSense()->GetMostRecentRicochet();
            if (pxRicochet) {

                xValue = pxRicochet->m_fAge;

            } else {

                xValue = 0.0f;
            }

        } else {

            xValue = 0.0f;
        }

        return true;
    }

    case SNIPER2_ENT_PROP_AI_KNOWLEDGE_RICOCHET_POSITION:
    {
        if (GetActorKnowledgeSystem() && GetActorKnowledgeSystem()->GetActorHearingSense()) {

            const Sniper2_Knowledge *pxRicochet = GetActorKnowledgeSystem()->GetActorHearingSense()->GetMostRecentRicochet();
            if (pxRicochet) {

                xValue = pxRicochet->m_xPosition;

            } else {

                xValue = Asura_Vector_3(LargeFloat, LargeFloat, LargeFloat);
            }

        } else {

            xValue = Asura_Vector_3(LargeFloat, LargeFloat, LargeFloat);
        }

        return true;
    }

    case SNIPER2_ENT_PROP_AI_CTKPOS_IN_ANCHOR:
    {
        xValue = true;

        const Sniper2_Knowledge *pxBestThreat = GetBestKnowledge();
        Sniper2_ServerEntity_AnchorPoint *pxAnchor = Sniper2_ServerEntity_AnchorPoint::FindEntity(GetInterface().GetActor().GetCurrentAnchor());
        if (pxBestThreat && pxAnchor) {

            xValue = pxAnchor->Contains(pxBestThreat->m_xPosition);
        }

        return true;
    }

    case SNIPER2_ENT_PROP_AI_LAST_INTERESTING_SOUND_POS:
    {
        xValue = Asura_Maths::ZeroVector3;
        if (GetActorKnowledgeSystem() && GetActorKnowledgeSystem()->GetActorHearingSense()) {

            const Sniper2_Knowledge *pxLastSound = GetActorKnowledgeSystem()->GetActorHearingSense()->GetLastInterestingSound();
            if (pxLastSound) {

                xValue = pxLastSound->m_xPosition;
            }
        }

        return true;
    }

    case SNIPER2_ENT_PROP_AI_HAS_GRENADE:
    {
        xValue = HasGrenade();
        return true;
    }

    case SNIPER2_ENT_PROP_AI_GRENADE_IMPACT_POS:
    {
        xValue = GetPredictedProjectileImpactPos();
        return true;
    }

    case SNIPER2_ENT_PROP_AI_REACTING_TO_GRENADE:
    {
        xValue = m_bReactingToGrenade;
        return true;
    }

    case SNIPER2_ENT_PROP_AI_CURRENT_ROLE:
    {
        xValue = m_xCurrentTargetingInfo.m_xRole;
        return true;
    }

    case SNIPER2_ENT_PROP_AI_CURRENT_SQUAD_TARGET:
    {
        xValue = Asura_Guid_Wrapper(m_xCurrentTargetingInfo.m_uTargetGuid);
        return true;
    }

    case SNIPER2_ENT_PROP_AI_CURRENT_SQUAD_TARGET_POS:
    {
        xValue = m_xCurrentTargetingInfo.m_xTargetPosition;
        return true;
    }

    case SNIPER2_ENT_PROP_AI_DESIRED_ROLE:
    {

        if (m_xForcedTarget.m_uGuid != ASURA_GUID_UNREGISTERED) {

            xValue = Asura_Enum_Wrapper(SNIPER2_SQUADROLE_ATTACKER, s_uSNIPER2_SQUAD_ROLE_ENUM_HASH);

        } else {

            xValue = m_xDesiredTargetingInfo.m_xRole;
        }
        return true;
    }

    case SNIPER2_ENT_PROP_AI_DESIRED_SQUAD_TARGET:
    {

        if (m_xForcedTarget.m_uGuid != ASURA_GUID_UNREGISTERED) {

            xValue = Asura_Guid_Wrapper(m_xForcedTarget.m_uGuid);

        } else {

            xValue = Asura_Guid_Wrapper(m_xDesiredTargetingInfo.m_uTargetGuid);
        }
        return true;
    }

    case SNIPER2_ENT_PROP_AI_DESIRED_SQUAD_TARGET_POS:
    {
        xValue = m_xDesiredTargetingInfo.m_xTargetPosition;
        return true;
    }

    case SNIPER2_ENT_PROP_AI_GET_RESCUE_POSITION:
    {
        xValue = GetRescuePosition();
        return true;
    }

    case SNIPER2_ENT_PROP_AI_GET_RESCUE_APPROACH_POSITION:
    {
        xValue = GetRescueApproachPosition();
        return true;
    }

    case SNIPER2_ENT_PROP_AI_USE_RESCUE_BEHAVIOUR:
    {
        xValue = UseRescueBehaviour();
        return true;
    }

    case SNIPER2_ENT_PROP_AI_RESUSCITATE_ON_THE_SPOT:
    {
        xValue = ShouldResuscitateOnTheSpot();
        return true;
    }

    case SNIPER2_ENT_PROP_AI_TURRET_TO_MOUNT_POS:
    {
        xValue = GetTurretToMountPosition();
        return true;
    }

    case SNIPER2_ENT_PROP_AI_TURRET_TO_MOUNT_APPROACH_POS:
    {
        xValue = GetTurretToMountApproachPosition();
        return true;
    }

    case SNIPER2_ENT_PROP_AI_SHOULD_DISMOUNT_TURRET:
    {
        xValue = ShouldDismountTurret();
        return true;
    }

    case SNIPER2_ENT_PROP_AI_USE_TURRET_BEHAVIOUR:
    {
        xValue = UseTurretBehaviour();
        return true;
    }

    case SNIPER2_ENT_PROP_AI_FORCED_TO_MOUNT_TURRET:
    {
        xValue = m_bForcedToMountTurret;
        return true;
    }

    case SNIPER2_ENT_PROP_AI_TURRET_TO_USE:
    {
        xValue = Asura_GuidAndUserData(GetTurretToMountGuid(), SNIPER2_ENTITYCLASS_TURRET);
        return true;
    }

    case SNIPER2_ENT_PROP_AI_TURRET_IDLE_AIM_POS:
    {
        xValue = GetTurretIdleAimPosition();
        return true;
    }

    case SNIPER2_ENT_PROP_AI_DESIRED_COVERPOINT:
    {
        xValue = m_xDesiredCoverpoint;
        return true;
    }

    case SNIPER2_ENT_PROP_AI_CURRENT_COVERPOINT:
    {
        xValue = m_xCurrentCoverpoint;
        return true;
    }

    case SNIPER2_ENT_PROP_AI_RETURN_TO_COVER_ANIM:
    {
        xValue = m_xReturnToCoverAnim;
        return true;
    }

    case SNIPER2_ENT_PROP_AI_DESIRED_SNIPERPOINT:
    {
        xValue = m_xDesiredSniperPoint;
        return true;
    }

    case SNIPER2_ENT_PROP_AI_CURRENT_SNIPERPOINT:
    {
        xValue = m_xCurrentSniperPoint;
        return true;
    }

    case SNIPER2_ENT_PROP_AI_IS_AT_SNIPERPOINT:
    {
        xValue = IsAtSniperPoint();
        return true;
    }

    case SNIPER2_ENT_PROP_AI_IS_INITIALLY_ALERTED:
    {
        xValue = m_bInitiallyAlerted;
        return true;
    }

    case SNIPER2_ENT_PROP_AI_NUM_RECENT_SHOTS_HEARD:
    {

        if (GetActorKnowledgeSystem() && GetActorKnowledgeSystem()->GetActorHearingSense()) {

            float fTime;
            if (!xAdditionalData.CopyTo(fTime)) {

                fTime = GetActorKnowledgeSystem()->GetSettings().GetTimeToTestForRecentShots();
            }



            xValue = static_cast<int>(GetActorKnowledgeSystem()->GetActorHearingSense()->GetNumberOfSoundsInTime(fTime, SNIPER2_SOUND_TYPE_SNIPER_FIRE));

        } else {

            xValue = 0;
        }
        return true;
    }

    case SNIPER2_ENT_PROP_AI_CONTENT_WITH_ROLE:
    {
        xValue = m_bContentWithRole;
        return true;
    }

    case SNIPER2_ENT_PROP_AI_IS_INDOORS:
    {
        xValue = GetActor().GetIsIndoors();
        return true;
    }

    case SNIPER2_ENT_PROP_AI_CHANCE_TO_EXIT_INITIALALERT:
    {
        if (GetActorKnowledgeSystem()) {

            int iNumShots = 0;
            if (GetActorKnowledgeSystem() && GetActorKnowledgeSystem()->GetActorHearingSense()) {

                float fTime = GetActorKnowledgeSystem()->GetSettings().GetTimeToTestForRecentShots();
                iNumShots = GetActorKnowledgeSystem()->GetActorHearingSense()->GetNumberOfSoundsInTime(fTime, SNIPER2_SOUND_TYPE_SNIPER_FIRE);
            }

            xValue = GetActorKnowledgeSystem()->GetSettings().GetProbabilityOfInitiallyAlertedExit(iNumShots);

        } else {

            xValue = 1.0f;
        }

        return true;
    }

    case SNIPER2_ENT_PROP_AI_MAX_NUM_INITIALALERT_SHOTS:
    {
        if (GetActorKnowledgeSystem()) {

            xValue = GetActorKnowledgeSystem()->GetSettings().GetInitiallyAlertedMaxNumShots();

        } else {

            xValue = 0;
        }

        return true;
    }

    case SNIPER2_ENT_PROP_AI_INITIALALERT_EXIT_DISTANCE:
    {
        if (GetActorKnowledgeSystem()) {

            xValue = GetActorKnowledgeSystem()->GetSettings().GetDistanceForInitiallyAlertedCloseShotRange();

        } else {

            xValue = 20.0f;
        }

        return true;
    }

    case SNIPER2_ENT_PROP_AI_WEAPON_TYPE:
    {
        if (GetActor().GetCurrentWeapon()) {

            switch (GetActor().GetCurrentWeapon()->GetWeaponType()) {

            case SNIPER2_WT_RIFLE:

                xValue = Asura_Enum_Wrapper(SNIPER2_AI_WEAPON_RIFLE, s_uSNIPER2_AI_WEAPON_TYPE_ENUM_HASH);
                break;


            case SNIPER2_WT_PISTOL:

                xValue = Asura_Enum_Wrapper(SNIPER2_AI_WEAPON_PISTOL, s_uSNIPER2_AI_WEAPON_TYPE_ENUM_HASH);
                break;


            case SNIPER2_WT_SMG:
            case SNIPER2_WT_MG:

                xValue = Asura_Enum_Wrapper(SNIPER2_AI_WEAPON_MG, s_uSNIPER2_AI_WEAPON_TYPE_ENUM_HASH);
                break;


            default:

                xValue = Asura_Enum_Wrapper(SNIPER2_AI_WEAPON_OTHER, s_uSNIPER2_AI_WEAPON_TYPE_ENUM_HASH);
            }



        } else {

            xValue = Asura_Enum_Wrapper(SNIPER2_AI_WEAPON_OTHER, s_uSNIPER2_AI_WEAPON_TYPE_ENUM_HASH);
        }

        return true;
    }

    case SNIPER2_ENT_PROP_AI_FORCED_TARGET:
    {
        xValue = m_xForcedTarget;
        return true;
    }

    case SNIPER2_ENT_PROP_SQUAD_SEARCHED_NODE:
    {
        xValue = Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, AsuraEntityClass_Node);
        return true;
    }

    case SNIPER2_ENT_PROP_AI_ACTIVELY_AVOIDING:
    {
        xValue = m_bActivelyAvoiding;
        return true;
    }

    case SNIPER2_ENT_PROP_AI_IS_PLAYING_FLINCH:
    {
        xValue = m_xActorInterface.IsFlinching();
        return true;
    }

    case SNIPER2_ENT_PROP_AI_PATH_LENGTH_REMAINING:
    {
        xValue = 0.0f;
        const Axon_Behaviour *pxBehaviour = GetFirstBehaviour() ? GetFirstBehaviour()->GetChildWithType(GetFirstBehaviour(), AXON_BEHAVIOUR_TYPE_MOVEMENT, true) : NULL;
        if (pxBehaviour) {

            const Axon_Behaviour_Movement *pxMovementBehaviour = static_cast<const Axon_Behaviour_Movement *>(pxBehaviour);
            xValue = pxMovementBehaviour->GetPathRemainingLength();
        }
        return true;
    }

    default:

        return PARENT::GetProperty(uProperty, xValue, xAdditionalData);
    }
}
// match: 0x0145A4D0
bool Axon_Project_Brain::SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &xAdditionalData)
{
    switch (uProperty) {
    case SNIPER2_ENT_PROP_AI_ALERT_STATE:
    {

        Asura_Enum_Wrapper xEnumWrapper;
        if (xValueToSet.CopyTo(xEnumWrapper)) {

            SetAlertState(static_cast<SNIPER2_AI_ALERT_STATE>(xEnumWrapper.m_iValue));
            return true;

        } else {

            return false;
        }
    }

    case SNIPER2_ENT_PROP_AI_KNOWLEDGE_STATE:
    {
        Asura_Enum_Wrapper xStateToSet(Sniper2_Knowledge::STATE_INFO_NOT_SET, s_uSNIPER2_AI_KNOWLEDGE_STATE_ENUM_HASH);
        int iKnowledgeID = 0;
        if (xValueToSet.CopyTo(xStateToSet) && xAdditionalData.CopyTo(iKnowledgeID)) {

            Sniper2_Knowledge *pxKnowledge = GetActorKnowledgeSystem()->GetKnowledgeByID(iKnowledgeID);
            if (pxKnowledge) {

                pxKnowledge->m_uStateInformation = xStateToSet.m_iValue;
                if (pxKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_DONT_CARE) {

                    Sniper2_ServerEntity_Squad *pxSquad = Sniper2_ServerEntity_Squad::FindEntity(GetActor().GetSquadGuid());
                    if (pxSquad) {

                        pxSquad->SetTargetToIgnore(pxKnowledge);
                    }
                }
                return true;
            }
        }

        return false;
    }

    case SNIPER2_ENT_PROP_AI_CURRENT_ROLE:
    {
        Asura_Enum_Wrapper xRoleToSet(SNIPER2_SQUADROLE_OTHER, s_uSNIPER2_SQUAD_ROLE_ENUM_HASH);
        if (xValueToSet.CopyTo(xRoleToSet) && xRoleToSet.GetTypeHashID() == s_uSNIPER2_SQUAD_ROLE_ENUM_HASH) {



            if (m_xCurrentTargetingInfo.m_xRole != xRoleToSet) { m_bContentWithRole = true; }
            m_xCurrentTargetingInfo.m_xRole = xRoleToSet;
            return true;
        }
        return false;
    }

    case SNIPER2_ENT_PROP_AI_CURRENT_SQUAD_TARGET:
    {
        Asura_Guid_Wrapper xGuidToSet(ASURA_GUID_UNREGISTERED);
        if (xValueToSet.CopyTo(xGuidToSet)) {

            m_xCurrentTargetingInfo.m_uTargetGuid = xGuidToSet.m_uGuid;
            return true;
        }
        return false;
    }

    case SNIPER2_ENT_PROP_AI_CURRENT_SQUAD_TARGET_POS:
    {
        Asura_Vector_3 xPosition(Asura_Maths::ZeroVector3);
        if (xValueToSet.CopyTo(xPosition)) {

            m_xCurrentTargetingInfo.m_xTargetPosition = xPosition;
            return true;
        }
        return false;
    }

    case SNIPER2_ENT_PROP_AI_DESIRED_ROLE:
    {
        Asura_Enum_Wrapper xRoleToSet(SNIPER2_SQUADROLE_OTHER, s_uSNIPER2_SQUAD_ROLE_ENUM_HASH);
        if (xValueToSet.CopyTo(xRoleToSet) && xRoleToSet.GetTypeHashID() == s_uSNIPER2_SQUAD_ROLE_ENUM_HASH) {









            m_xDesiredTargetingInfo.m_xRole = xRoleToSet;
            return true;
        }
        return false;
    }

    case SNIPER2_ENT_PROP_AI_DESIRED_SQUAD_TARGET:
    {
        Asura_Guid_Wrapper xGuidToSet(ASURA_GUID_UNREGISTERED);
        if (xValueToSet.CopyTo(xGuidToSet)) {

            m_xDesiredTargetingInfo.m_uTargetGuid = xGuidToSet.m_uGuid;
            return true;
        }
        return false;
    }

    case SNIPER2_ENT_PROP_AI_DESIRED_SQUAD_TARGET_POS:
    {
        Asura_Vector_3 xPosition(Asura_Maths::ZeroVector3);
        if (xValueToSet.CopyTo(xPosition)) {

            m_xDesiredTargetingInfo.m_xTargetPosition = xPosition;
            return true;
        }
        return false;
    }

    case SNIPER2_ENT_PROP_AI_DESIRED_COVERPOINT:
    {
        Asura_GuidAndUserData xCoverpoint(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_COVERPOINT);
        if (xValueToSet.CopyTo(xCoverpoint)) {

            m_xDesiredCoverpoint = xCoverpoint;
            return true;
        }
        return false;
    }

    case SNIPER2_ENT_PROP_AI_CURRENT_COVERPOINT:
    {
        Asura_GuidAndUserData xCoverpoint(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_COVERPOINT);
        if (xValueToSet.CopyTo(xCoverpoint)) {

            m_xCurrentCoverpoint = xCoverpoint;
            return true;
        }
        return false;
    }

    case SNIPER2_ENT_PROP_AI_RETURN_TO_COVER_ANIM:
    {
        Asura_Hash_ID_Wrapper xAnim(0u);
        if (xValueToSet.CopyTo(xAnim)) {

            m_xReturnToCoverAnim = xAnim;
            return true;
        }
        return false;
    }

    case SNIPER2_ENT_PROP_AI_DESIRED_SNIPERPOINT:
    {
        Asura_GuidAndUserData xSniperPoint(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_SNIPERPOINT);
        if (xValueToSet.CopyTo(xSniperPoint)) {

            m_xDesiredSniperPoint = xSniperPoint;
            return true;
        }
        return false;
    }

    case SNIPER2_ENT_PROP_AI_CURRENT_SNIPERPOINT:
    {
        Asura_GuidAndUserData xSniperPoint(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_SNIPERPOINT);
        if (xValueToSet.CopyTo(xSniperPoint)) {

            m_xCurrentSniperPoint = xSniperPoint;
            return true;
        }
        return false;
    }

    case SNIPER2_ENT_PROP_AI_IS_INITIALLY_ALERTED:
    {

        bool bAlreadyPropagated = false;
        xAdditionalData.CopyTo(bAlreadyPropagated);

        bool bInitiallyAlerted = m_bInitiallyAlerted;
        if (xValueToSet.CopyTo(bInitiallyAlerted)) {

            bool bPreviousSetting = m_bInitiallyAlerted;

            m_bInitiallyAlerted = bInitiallyAlerted;



            if (!bInitiallyAlerted && bPreviousSetting == true && !bAlreadyPropagated && GetSquad()) {

                GetSquad()->KickMembersOutOfInitiallyAlertState();
            }

            return true;
        }
        return false;
    }

    case SNIPER2_ENT_PROP_AI_CONTENT_WITH_ROLE:
    {
        bool bContentWithRole = m_bContentWithRole;
        if (xValueToSet.CopyTo(bContentWithRole)) {

            m_bContentWithRole = bContentWithRole;
            return true;
        }
        return false;
    }

    case SNIPER2_ENT_PROP_AI_TURRET_TO_USE:
    {
        Asura_GuidAndUserData uTurretToUse(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_TURRET);
        if (xValueToSet.CopyTo(uTurretToUse)) {

            SetTurretToMountGuid(uTurretToUse.m_uGuid, false);
            return true;
        }
        return false;
    }

    case SNIPER2_ENT_PROP_AI_FORCED_TARGET:
    {
        Asura_GuidAndUserData xForcedTarget(ASURA_GUID_UNREGISTERED, 0);
        if (xValueToSet.CopyTo(xForcedTarget)) {

            m_xForcedTarget = xForcedTarget;
            return true;
        }
        return false;
    }

    case SNIPER2_ENT_PROP_SQUAD_SEARCHED_NODE:
    {
        Asura_GuidAndUserData uSearchedNode(ASURA_GUID_UNREGISTERED, AsuraEntityClass_Node);
        if (xValueToSet.CopyTo(uSearchedNode)) {

            if (GetSquad()) {

                GetSquad()->AddNodeToSearchedList(uSearchedNode.m_uGuid);
                return true;
            }
        }
        return false;
    }

    default:

        return PARENT::SetProperty(uProperty, xValueToSet, xAdditionalData);
    }

}
// match: 0x0145B2C0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Axon_Project_Brain::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    PARENT::EnumerateProperties(xEnumerator);



    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_CURRENT_THREAT, Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_ACTOR), Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Current Threat", "The AI's current threat.");

    xEnumerator.Enumerate(uAXON_PROP_CTK_POSITION, Asura_Maths::ZeroVector3, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "CTK Position", "Current Threat Knowledge Position.");

    xEnumerator.Enumerate(uAXON_PROP_CTK_SENSE_TYPE, Asura_Enum_Wrapper(AXON_SENSE_TYPE_INVALID, uAXON_SENSE_TYPE_ENUM_HASH), Asura_Ent_Prop::VIS_BT, Asura_Ent_Prop::CAN_READ, "CTK Sense Type", "Current Threat Sense Type.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_CTK_ID, 0, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "CTK ID", "The unique ID of the current threat knowledge.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_CTK_SOUND_TYPE, Asura_Enum_Wrapper(0, s_uSNIPER2_AI_SOUND_TYPE_ENUM_HASH), Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "CTK Sound Type", "Current Threat Sound Type (hearing knowledge only).");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_CTK_VISION_TYPE, Asura_Enum_Wrapper(0, s_uSNIPER2_AI_VISION_TYPE_ENUM_HASH), Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "CTK Vision Type", "Current Threat Vision Type (sight knowledge only).");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_CTK_TOUCH_TYPE, Asura_Enum_Wrapper(0, s_uSNIPER2_AI_TOUCH_TYPE_ENUM_HASH), Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "CTK Touch Type", "Current Threat Touch Type (touch knowledge only).");









    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_KNOWLEDGE_STATE, Asura_Enum_Wrapper(Sniper2_Knowledge::STATE_INFO_NOT_SET, s_uSNIPER2_AI_KNOWLEDGE_STATE_ENUM_HASH), 0, Asura_Ent_Prop::VIS_BT, Asura_Ent_Prop::CAN_READ | Asura_Ent_Prop::CAN_WRITE, "Knowledge State", "The state of the knowledge about the specified object", "Knowledge ID", "The unique ID of the knowledge.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_KNOWLEDGE_HEARD_RICOCHET, false, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Has Heard Ricochet", "Whether the AI has any ricochet knowledge.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_KNOWLEDGE_RICOCHET_AGE, 0.0f, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Last Ricochet Age", "How long ago the ricochet was heard by the AI.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_KNOWLEDGE_RICOCHET_POSITION, Asura_Vector_3(LargeFloat, LargeFloat, LargeFloat), Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Last Ricochet Position", "The position at which they last heard a ricochet.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_CTKPOS_IN_ANCHOR, true, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "CTK In Anchor", "Whether the current threat knowledge position is in the current anchor volume.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_LAST_INTERESTING_SOUND_POS, Asura_Maths::ZeroVector3, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Last Interesting Sound Position", "The position of the last sound heard that might be of interest.");




    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_HAS_GRENADE, false, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Has Grenade", "Has this AI a grenade to throw?");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_GRENADE_IMPACT_POS, Asura_Maths::ZeroVector3, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Predicted Grenade Impact Pos", "Predicted Impact Pos for a Grenade thrown by this AI");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_REACTING_TO_GRENADE, false, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Reacting To Grenade", "Is this AI currently responding to a nearby grenade impact?");



    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_GET_RESCUE_POSITION, Asura_Maths::ZeroVector3, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Rescue Position", "Position from which an Incapacitated AI can be rescued");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_GET_RESCUE_APPROACH_POSITION, Asura_Maths::ZeroVector3, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Rescue Approach Position", "Position slightly back from Rescue Position");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_USE_RESCUE_BEHAVIOUR, false, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Use Rescue Behaviour", "Use Rescue Behaviour");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_RESUSCITATE_ON_THE_SPOT, false, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Should Resuscitate on the spot", "Should Resuscitate on the spot");



    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_TURRET_TO_MOUNT_POS, Asura_Maths::ZeroVector3, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Turret To Mount Pos", "Mount Position of Turret we have been asked to mount");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_TURRET_TO_MOUNT_APPROACH_POS, Asura_Maths::ZeroVector3, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Turret To Mount Approach Pos", "Mount Approach Position of Turret we have been asked to mount");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_SHOULD_DISMOUNT_TURRET, false, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Should Dismount Turret", "Should Dismount Turret");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_USE_TURRET_BEHAVIOUR, false, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Use Turret Behaviour", "Use Turret Behaviour");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_FORCED_TO_MOUNT_TURRET, false, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Is Forced Turret Use", "Turret use requested by message.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_TURRET_TO_USE, Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_TURRET), Asura_Ent_Prop::VIS_BT, Asura_Ent_Prop::CAN_READ | Asura_Ent_Prop::CAN_WRITE, "Requested Turret To Use", "The turret the AI has been requested to use (by squad or message).");


    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_TURRET_TO_USE, Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_TURRET), Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Requested Turret To Use", "The turret the AI has been requested to use (by squad or message).");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_TURRET_IDLE_AIM_POS, Asura_Maths::ZeroVector3, Asura_Ent_Prop::VIS_BT, Asura_Ent_Prop::CAN_READ, "Turret Idle Aim Pos", "A random generated aim position vector in the turrets field of fire");



    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_CURRENT_TACTICAL_NODE, Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_TACTICALNODE), Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Current Tactical Node", "The AI's current Tactical Node.");



    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_CURRENT_ROLE, Asura_Enum_Wrapper(SNIPER2_SQUADROLE_OTHER, s_uSNIPER2_SQUAD_ROLE_ENUM_HASH), Asura_Ent_Prop::VIS_BT, Asura_Ent_Prop::CAN_READ | Asura_Ent_Prop::CAN_WRITE, "Current Role", "The role in the squad the AI is currently performing.");


    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_CURRENT_ROLE, Asura_Enum_Wrapper(SNIPER2_SQUADROLE_OTHER, s_uSNIPER2_SQUAD_ROLE_ENUM_HASH), Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Current Role", "The role in the squad the AI is currently performing.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_CURRENT_SQUAD_TARGET, Asura_Guid_Wrapper(ASURA_GUID_UNREGISTERED), Asura_Ent_Prop::VIS_BT, Asura_Ent_Prop::CAN_READ | Asura_Ent_Prop::CAN_WRITE, "Current Target", "The current target assigned by the squad.");


    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_CURRENT_SQUAD_TARGET, Asura_Guid_Wrapper(ASURA_GUID_UNREGISTERED), Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Current Target", "The current target assigned by the squad.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_CURRENT_SQUAD_TARGET_POS, Asura_Maths::ZeroVector3, Asura_Ent_Prop::VIS_BT, Asura_Ent_Prop::CAN_READ | Asura_Ent_Prop::CAN_WRITE, "Current Target Position", "The position of the current target assigned by the squad.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_DESIRED_ROLE, Asura_Enum_Wrapper(SNIPER2_SQUADROLE_OTHER, s_uSNIPER2_SQUAD_ROLE_ENUM_HASH), Asura_Ent_Prop::VIS_BT, Asura_Ent_Prop::CAN_READ | Asura_Ent_Prop::CAN_WRITE, "Desired Role", "The role the squad would like the AI to perform.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_DESIRED_SQUAD_TARGET, Asura_Guid_Wrapper(ASURA_GUID_UNREGISTERED), Asura_Ent_Prop::VIS_BT, Asura_Ent_Prop::CAN_READ | Asura_Ent_Prop::CAN_WRITE, "Desired Target", "The target the squad would like the AI to use.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_DESIRED_SQUAD_TARGET_POS, Asura_Maths::ZeroVector3, Asura_Ent_Prop::VIS_BT, Asura_Ent_Prop::CAN_READ | Asura_Ent_Prop::CAN_WRITE, "Desired Target Position", "The position of the newly desired target.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_FORCED_TARGET, Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, 0), Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ | Asura_Ent_Prop::CAN_WRITE, "Forced Target", "A forced or specific target set by message usually");



    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_DESIRED_COVERPOINT, Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_COVERPOINT), Asura_Ent_Prop::VIS_BT, Asura_Ent_Prop::CAN_READ | Asura_Ent_Prop::CAN_WRITE, "Desired Coverpoint", "The coverpoint we would like to be using.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_CURRENT_COVERPOINT, Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_COVERPOINT), Asura_Ent_Prop::VIS_BT, Asura_Ent_Prop::CAN_READ | Asura_Ent_Prop::CAN_WRITE, "Current Coverpoint", "The coverpoint we are currently using.");


    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_CURRENT_COVERPOINT, Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_COVERPOINT), Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Current Coverpoint", "The coverpoint we are currently using.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_RETURN_TO_COVER_ANIM, Asura_Hash_ID_Wrapper(0u), Asura_Ent_Prop::VIS_BT, Asura_Ent_Prop::CAN_READ | Asura_Ent_Prop::CAN_WRITE, "Return To Cover Anim", "The animation used to return to cover.");



    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_DESIRED_SNIPERPOINT, Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_SNIPERPOINT), Asura_Ent_Prop::VIS_BT, Asura_Ent_Prop::CAN_READ | Asura_Ent_Prop::CAN_WRITE, "Desired Sniper Point", "The Sniper Point we would like to be using.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_CURRENT_SNIPERPOINT, Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_SNIPERPOINT), Asura_Ent_Prop::VIS_BT, Asura_Ent_Prop::CAN_READ | Asura_Ent_Prop::CAN_WRITE, "Current Sniper Point", "The Sniper Point we are currently using.");


    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_CURRENT_SNIPERPOINT, Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_SNIPERPOINT), Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Current Sniper Point", "The Sniper Point we are currently using.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_IS_AT_SNIPERPOINT, false, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Is at Sniper Point", "Is at Sniper Point");



    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_ALERT_STATE, Asura_Enum_Wrapper(SNIPER2_ALERT_STATE_PASSIVE, s_uSNIPER2_AI_ALERT_STATE_ENUM_HASH), Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ | Asura_Ent_Prop::CAN_WRITE, "Alert State", "The AI's current state of alertness.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_IS_INITIALLY_ALERTED, false, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ | Asura_Ent_Prop::CAN_WRITE, "Is Initially Alerted", "Whether the AI has just been increased to alert or aggressive state.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_NUM_RECENT_SHOTS_HEARD, 0, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Num Recent Shots Heard", "The number of sniper rifle shots this AI has heard in the recent past ('recent' being a blueprinted value)");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_CONTENT_WITH_ROLE, true, Asura_Ent_Prop::VIS_BT, Asura_Ent_Prop::CAN_READ | Asura_Ent_Prop::CAN_WRITE, "Is Content With Role", "Whether the AI is happy to continue performing the currently assigned role or would like the squad to change it.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_CHANCE_TO_EXIT_INITIALALERT, 1.0f, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "InitialAlert Exit Probability", "Probability of exiting initially alert based on current number of recent shots heard.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_MAX_NUM_INITIALALERT_SHOTS, 0, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Max InitialAlert Shots", "The maximum number of shots that can be heard while still in the Initially Alerted state.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_INITIALALERT_EXIT_DISTANCE, 20.0f, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Close Shot Distance", "Distance within which sniper rifle shots automatically end the Initially Alerted state.");



    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_IS_INDOORS, false, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Is Indoors", "Is Indoors");



    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_WEAPON_TYPE, Asura_Enum_Wrapper(SNIPER2_AI_WEAPON_OTHER, s_uSNIPER2_AI_WEAPON_TYPE_ENUM_HASH), Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Weapon Type", "The AI's current weapon.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_ACTIVELY_AVOIDING, false, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Actively Avoiding", "Whether the AI is actively avoiding an object.");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_PATH_LENGTH_REMAINING, 0.0f, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Path Length Remaining", "Length of path to destination if moving (0 otherwise).");

    xEnumerator.Enumerate(SNIPER2_ENT_PROP_AI_IS_PLAYING_FLINCH, false, Asura_Ent_Prop::VIS_BT | Asura_Ent_Prop::VIS_STATIC_MESSAGES, Asura_Ent_Prop::CAN_READ, "Is Playing Flinch", "Whether a flinch animation is currently being played.");



    xEnumerator.Enumerate(SNIPER2_ENT_PROP_SQUAD_SEARCHED_NODE, Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, AsuraEntityClass_Node), Asura_Ent_Prop::VIS_BT, Asura_Ent_Prop::CAN_READ | Asura_Ent_Prop::CAN_WRITE, "Add Node To Searched List", "Add Node To Searched List used by Squad");

}



// match: 0x0145DD80
void Axon_Project_Brain::CullInactiveReferences(Axon_Behaviour *pxBehaviour) const
{
    if (pxBehaviour->IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTM_REFERENCE) && !pxBehaviour->HasActivateBeenCalled()) {

        Axon_Behaviour_BTM_Reference *pxRefBehaviour = static_cast<Axon_Behaviour_BTM_Reference *>(pxBehaviour);
        if (pxRefBehaviour) {

            pxRefBehaviour->DestroyReferencedTree();
        }
    }

    Axon_Behaviour *pxChild = pxBehaviour->GetChild();
    while (pxChild) {

        CullInactiveReferences(pxChild);
        pxChild = pxChild->GetSibling();
    }
}




































// match: 0x0145DF20
void Axon_Project_Brain::DoRenderDebugInfo()
{
    PARENT::DoRenderDebugInfo();







    if (GetActorKnowledgeSystem()) {

        GetActorKnowledgeSystem()->RenderDebugInfo();

        if (Axon_Project_System::ShouldRenderActorKnowledge(GetOwnerGuid())) {

            GetActorKnowledgeSystem()->RenderKnowledge();
        }
    }


    if (Axon_System::GetOutputLevel() < 1) {


        RenderPosEvalResults();
    }


    if (Axon_System::GetOutputLevel() < 1) {

        RenderTacticalRoute();
    }



    if (!Axon_Project_System::GetRenderAnimation()) {

        Asura_String xAlertState(s_aszSniper2AIAlertStateStrings[GetAlertState()]);
        AddHeadDebugText(xAlertState, 1.0f, 900.0f, 0xFFFFFFFFu, ls_uAlertStateHeadDebugTextID);
        Asura_String xCurrentRole;
        m_xCurrentTargetingInfo.m_xRole.GetValueString(xCurrentRole);
        AddHeadDebugText(xCurrentRole, 1.0f, 900.0f, 0xFFFFFFFFu, ls_uSquadRoleHeadDebugTextID);

        if (m_bInitiallyAlerted) {

            Asura_String xInitiallyAlert("Initial Alert (");
            Asura_Any_Type xAny;
            int iNumShots = 0;
            if (GetProperty(SNIPER2_ENT_PROP_AI_NUM_RECENT_SHOTS_HEARD, xAny, Asura_Any_Type::s_xEmpty)) {

                xAny.CopyTo(iNumShots);
            }
            xInitiallyAlert += iNumShots;
            if (iNumShots == 1) {

                xInitiallyAlert += " shot)";

            } else {

                xInitiallyAlert += " shots)";
            }

            AddHeadDebugText(xInitiallyAlert, 1.0f, 900.0f, 0xFFFFFFFFu, ls_uInitiallyAlertedStateHeadDebugTextID);
        }
    }

    if (Axon_Project_System::GetRenderAnimation() && GetClientActor()) {

        Asura_String xMovespeed(g_aszSpeed[GetClientActor()->GetMovementSpeed()]);
        AddHeadDebugText(xMovespeed, 1.0f, 900.0f, 0xFFFFFFFFu, ls_uAlertStateHeadDebugTextID);
        if (GetClientActor()->GetMovementSystem() && GetClientActor()->GetMovementSystem()->GetCurrentMove()) {

            Asura_String xCurrentMove(GetClientActor()->GetMovementSystem()->GetCurrentMove()->GetName());
            AddHeadDebugText(xCurrentMove, 1.0f, 900.0f, 0xFFFFFFFFu, ls_uSquadRoleHeadDebugTextID);
        }



        Asura_Vector_3 xVelocity;
        GetVelocity(xVelocity);
        float fVelocity = xVelocity.Normalise();

        Asura_String xStringVelocity("Vel: ");
        xStringVelocity += fVelocity;

        Asura_Vector_3 xAnimVelocity;
        GetAnimVelocity(xAnimVelocity);

        fVelocity = xAnimVelocity.Normalise();
        xStringVelocity += " AVel: ";
        xStringVelocity += fVelocity;


        AddHeadDebugText(xStringVelocity, 1.0f, 900.0f, 0xFFFFFFFFu, ls_uInitiallyAlertedStateHeadDebugTextID);
    }





    if (Axon_System::GetOutputLevel() == 1) {

        RenderHeadDebugText();

        if (m_bDebugTextPosOnScreen) {


            Asura_Font_System::Print(m_xDebugTextPos.x, m_xDebugTextPos.y, 0.5f, 0xFFFFFFFFu, ASURA_TEXTFORMAT_LEFTJUSTIFIED | ASURA_TEXTFORMAT_FORMATSTRING, "Guid: %u", GetOwnerGuid());
            m_xDebugTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        }
    }

    Asura_Vector_3 xHead;
    GetInterface().GetMarkerLocationFromHash(uASURA_HASHID_MARKER_EYES, &xHead, NULL, true, -1);

    Asura_DebugLineRender::AddArrow(xHead, xHead + m_xDesiredAimDirection * 3.0f, 0xFFFF00FF, 0.125f, 0.0f);


    Sniper2_ClientEntity_Actor *pxClientActor = GetClientActor();

    if (pxClientActor) {

        Asura_Vector_3 xClientHead(xHead);

        Asura_AVector3 xClientAimDir;
        pxClientActor->GetAimDirection(xClientAimDir);
        Asura_Vector_3 xClientAimDir2;

        xClientAimDir2.x = xClientAimDir.GetX();
        xClientAimDir2.y = xClientAimDir.GetY();
        xClientAimDir2.z = xClientAimDir.GetZ();

        Asura_DebugLineRender::AddArrow(xClientHead, xClientHead + xClientAimDir2 * 4.0f, 0xFF00FFFF, 0.125f, 0.0f);
    }

}
// match: 0x0145EA20
void Axon_Project_Brain::RenderTacticalRoute()
{
    Asura_Vector_3 xStartPos(GetActor().GetPosition());

    if (GetKnowledgeSystem() && GetKnowledgeSystem()->GetBestKnowledge()) {

        if (GetKnowledgeSystem()->GetBestKnowledge()->GetGuid() != ASURA_GUID_UNREGISTERED) {

            Asura_Vector_3 xEndPos(GetKnowledgeSystem()->GetBestKnowledge()->m_xPosition);

            switch (m_xNavData.m_uRouteLength) {

            case 0:

                Asura_DebugLineRender::AddLine(xStartPos, xEndPos, 0xFFFFFF00);

                break;

            case 1:
            {
                Sniper2_ServerEntity_TacticalNode *pxTacNode = Sniper2_ServerEntity_TacticalNode::FindEntity(m_xNavData.m_puRoute[0]);

                if (pxTacNode) {

                    Asura_Vector_3 xTacNodePos(pxTacNode->GetPosition());

                    Asura_DebugLineRender::AddLine(xStartPos, xTacNodePos, 0xFFFFFF00);
                    Asura_DebugLineRender::AddLine(xEndPos, xTacNodePos, 0xFFFFFF00);
                }
            }
                break;

            default:

                for (unsigned int u = m_xNavData.m_uCurrentRouteSegmentIndex; u < m_xNavData.m_uRouteLength; ++u) {

                    Sniper2_ServerEntity_TacticalNode *pxStartNode = Sniper2_ServerEntity_TacticalNode::FindEntity(m_xNavData.m_puRoute[u]);
                    Sniper2_ServerEntity_TacticalNode *pxEndNode = Sniper2_ServerEntity_TacticalNode::FindEntity(m_xNavData.m_puRoute[u + 1]);

                    if (u == m_xNavData.m_uCurrentRouteSegmentIndex) {

                        if (pxStartNode) {

                            Asura_Vector_3 xTacNodePos(pxStartNode->GetPosition());

                            Asura_DebugLineRender::AddLine(xStartPos, xTacNodePos, 0xFFFFFF00);
                        }
                    }
                    else if (u == m_xNavData.m_uRouteLength - 1) {

                        if (pxStartNode) {

                            Asura_Vector_3 xTacNodePos(pxStartNode->GetPosition());

                            Asura_DebugLineRender::AddLine(xEndPos, xTacNodePos, 0xFFFFFF00);
                        }
                    }

                    if (u < m_xNavData.m_uRouteLength - 1) {

                        if (pxStartNode && pxEndNode) {

                            Asura_Vector_3 xStartNodePos(pxStartNode->GetPosition());
                            Asura_Vector_3 xEndNodePos(pxEndNode->GetPosition());

                            Asura_DebugLineRender::AddLine(xStartNodePos, xEndNodePos, 0xFF00FF00);
                        }
                    }
                }
                break;
            }
        }
    }
}



// match: 0x0145EF40
void Axon_Project_Brain::RenderPosEvalResults()
{
    if (s_uPosEvalRenderGuid != GetOwnerGuid()) {

        return;
    }

    unsigned int uBestWp = 0xFFFF;
    unsigned int uBestScore = 0;

    {
        Asura_List_ConstIt<Axon_Project_Brain::WPInfo> xIt(&m_xWPInfoList);
        while (!xIt.Done()) {

            const Axon_Project_Brain::WPInfo *pxWPInfo = xIt.GetCurrent();

            if (pxWPInfo->m_uScore > uBestScore) {

                uBestScore = pxWPInfo->m_uScore;
                uBestWp = pxWPInfo->m_uWPID;
            }

            xIt.Next();
        }
    }

    {
        Asura_List_ConstIt<Axon_Project_Brain::WPInfo> xIt(&m_xWPInfoList);
        while (!xIt.Done()) {

            const Axon_Project_Brain::WPInfo *pxWPInfo = xIt.GetCurrent();

            if (pxWPInfo->m_uWPID == uBestWp) {

                xIt.Next(); continue;
            }

            Asura_AI_NavVertex *pxWp = Asura_AI_Navigation_System::GetWaypoint(pxWPInfo->m_uWPID);

            if (!pxWp) {

                xIt.Next(); continue;
            }

            Asura_Vector_3 xOutputPos(pxWp->GetPosition());

            if (!Asura_Camera::ProjectWorldCoordsToScreenSpace(xOutputPos, true) || xOutputPos.z <= 0.0f) {

                xIt.Next(); continue;
            }

            unsigned int uColour = 0xFFFF0000;
            Asura_Font_System::Print(xOutputPos.x, xOutputPos.y, 1.0f, uColour, ASURA_TEXTFORMAT_CENTREJUSTIFIED | ASURA_TEXTFORMAT_FORMATSTRING, "WP - %d : S - %d", pxWPInfo->m_uWPID, pxWPInfo->m_uScore);
            xIt.Next();
        }
        {

            Asura_AI_NavVertex *pxWp = Asura_AI_Navigation_System::GetWaypoint(uBestWp);
            if (pxWp) {

                Asura_Vector_3 xOutputPos(pxWp->GetPosition());
                if (Asura_Camera::ProjectWorldCoordsToScreenSpace(xOutputPos, true) || xOutputPos.z <= 0.0f) {

                    Asura_Font_System::Print(xOutputPos.x, xOutputPos.y, 1.0f, 0xFF0000FF, ASURA_TEXTFORMAT_CENTREJUSTIFIED | ASURA_TEXTFORMAT_FORMATSTRING, "WP - %d : S - %d", uBestWp, uBestScore);
                }
            }
        }

    }
}
// match: 0x0145F290
void Axon_Project_Brain::DestroyList()
{
    while (m_xWPInfoList.GetNumEntries() > 0) {

        delete m_xWPInfoList.PopHeadObject();
    }
}
