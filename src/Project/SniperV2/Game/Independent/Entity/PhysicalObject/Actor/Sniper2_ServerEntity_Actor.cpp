#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Actor/Sniper2_Actor_GhostImageHandler.h"
#include "Actor/Sniper2_Actor_HUDHandler.h"
#include "Actor/Sniper2_Actor_InputHandler.h"
#include "Actor/Sniper2_Actor_TaggingSystem.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "AI/Sniper2_Navigation.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Animation/Asura_Animation_BlendError_LogEntry.h"
#include "Animation/Sniper2_Animation_BodyRig.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Wander.h"
#include "Blackboard/Asura_Blackboard.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint.h"
#include "Camera/Sniper2_Tracking_Camera_Path.h"
#include "Cheat/Sniper2_Cheat_System.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Collections/Asura_Collection_Map.h"
#include "Core/Asura_AABB_Tree.h"
#include "Core/Asura_KDTree.h"
#include "Core/Asura_MaterialFlags.h"
#include "Core/Asura_OrientedVolume.h"
#include "Core/Asura_Scheduler.h"
#include "Core/Axon_Messages.h"
#include "Core/BrainTypes/Sniper2_Brain_Vehicle.h"
#include "Core/MetaElements/Asura_MetaTag_ReferenceList.h"
#include "Core/Sniper2_Game.h"
#include "Core/Sniper2_Game_Core.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Debugging/Asura_Platform_CPUProfile.h"
#include "Entity/AnchorPoint/Sniper2_ServerNode_AnchorPoint.h"
#include "Entity/ASURA_ENTITY_EVENT.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "Entity/Container/Asura_Container_UID.h"
#include "Entity/Damage/Sniper2_EntityDamage_Apply.h"
#include "Entity/Damage/Sniper2_EntityDamage_Messages.h"
#include "Entity/Damage/Sniper2_EntityDamage_RequestVictim.h"
#include "Entity/GhostImage/Sniper2_ServerEntity_GhostImage.h"
#include "Entity/Intangible/Squad/Sniper2_ServerEntity_Squad_Infantry.h"
#include "Entity/Locations/Sniper2_ClientEntity_ViewPoint.h"
#include "Entity/Locations/Sniper2_ServerEntity_SoundMasker.h"
#include "Entity/Locations/SpawnController/Sniper2_ServerNode_SpawnController.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
#include "Entity/MarkupVolume/Sniper2_ServerEntity_MarkupVolume.h"
#include "Entity/PhysicalObject/Actor/Sniper2_Actor_BrainInterface.h"
#include "Entity/PhysicalObject/Actor/Sniper2_Actor_Messages.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Actor_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves_AI.h"
#include "Entity/PhysicalObject/Pickup/Sniper2_Pickup_Messages.h"
#include "Entity/PhysicalObject/Pickup/Sniper2_ServerEntity_Pickup.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_Projectile_Messages.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_ServerProjectile_GenericProjectile.h"
#include "Entity/PhysicalObject/Trap/Sniper2_ServerEntity_Trap.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ClientEntity_Turret.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ServerEntity_Turret.h"
#include "Entity/PhysicalObject/Vehicle/Tank/Sniper2_ServerVehicle_Tank.h"
#include "Entity/PlayerInfo/Sniper2_ClientEntity_PlayerInfo.h"
#include "Entity/PlayerInfo/Sniper2_PlayerInfo_Stats.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Entity/Ragdoll/Asura_Ragdoll_Wrapper.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Entity/SNIPER2_ENTITY_EVENT.h"
#include "Entity/Sniper2_Entity_Property.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/Sniper2_StaticMessage_Classes.h"
#include "Entity/Spawners/Asura_ClientEntity_StartPoint.h"
#include "Entity/StaticMessages/PhysicalObject/Actor/Sniper2_Message_AddAnchor.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_StopVehicle.h"
#include "Entity/StaticMessages/Rewards/Asura_Message_TriggerRewardEvent.h"
#include "Entity/Triggers/Sniper2_ServerEntity_VolumeTrigger.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Input/Asura_ControlMapping_Axis.h"
#include "Input/Asura_ControlMapping_Combination.h"
#include "Input/Asura_ControlMapping_CursorSwipe.h"
#include "Inventory/Groups/Sniper2_InventoryGroup_Weapons.h"
#include "Inventory/Items/Sniper2_InventoryItem_Health.h"
#include "Inventory/Items/Sniper2_InventoryItem_Projectile.h"
#include "Inventory/Sniper2_AmmoStore.h"
#include "Inventory/Sniper2_InventoryItem_Messages.h"
#include "Inventory/Sniper2_Inventory_HashIDs.h"
#include "Inventory/Sniper2_Inventory_ItemTypes.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Knowledge/KnowledgeSystemTypes/Axon_Knowledge_System_Standard.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Hearing_Actor.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Vision_Actor.h"
#include "Knowledge/Sniper2_Knowledge_System_Actor.h"
#include "Knowledge/Sniper2_Knowledge_System_Vehicle.h"
#include "Mesh/Asura_Mesh.h"
#include "Mesh/Asura_Mesh_PolygonFlags.h"
#include "mesh/Sniper2_PolygonFlags.h"
#include "Multiplayer/Sniper2_Multiplayer_GameRules.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_ReliableSocket.h"
#include "Network/Online/Asura_Lobby.h"
#include "Network/Asura_NetSocket.h"
#include "Network/Sniper2_Player.h"
#include "Network/Sniper2_Server.h"
#include "Physics/Asura_Physics.h"
#include "Physics/Asura_Physics_CollisionReport.h"
#include "Physics/Asura_Physics_Contact.h"
#include "Physics/Asura_Physics_Ragdoll.h"
#include "Physics/Sniper2_Collision_Descriptor.h"
#include "ProjectSettings/Asura_PhysicsConfiguration.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Render.h"
#include "Rewards/Sniper2_Rewards_System.h"
#include "sound/Sniper2_Sound_HashID_Constants.h"
#include "SpecialFX/Sniper2_SkinEffect.h"
#include "Volume/Asura_Volume.h"

// data: 0x019E0808
static const unsigned int s_auDialogueHashIDs[47] = {
    0xDAD6EEA3, 0x74F0B3D1, 0xB4B82B93, 0x9409DE4E, 0x6A416A7C, 0x3E6F133E, 0xF9726C92, 0x742F9E40,
    0xD9F9E72E, 0x31E1DCC1, 0xDB00BD53, 0x79A72EF9, 0x9956650B, 0x6FD82BDD, 0x244F9C09, 0x67056157,
    0xF46E2105, 0x9E131247, 0x67054626, 0xF46E05D4, 0xD20F1CC2, 0xA125F436, 0xC0D52A48, 0x9756F11A,
    0xF8426518, 0x816A2BC6, 0x6927231F, 0x45F018A6, 0x576B2805, 0xC0CAB0CB, 0x7B479558, 0x43B90B9A,
    0xB1F8D913, 0x86ED3EFD, 0x8AF040EE, 0x5CD0DC77, 0x367DEDA8, 0xF52186A5, 0xAE67E885, 0xB1A984CB,
    0xF192C165, 0xBBC3DC07, 0xAB2D812A, 0xD8327146, 0x0D2661E6, 0xA8503C9D, 0xE4522842
};













// data: 0x01E64400
static Asura_Collision_Box g_xDefaultCollBox(-0.3f, 0.3f, 0.0f, -1.8f, -0.3f, 0.3f);
// data: 0x01A34C40
static float dbg_fClientPosLookaheadConstant = 0.1f;
// data: 0x01A34C44
static float dbg_fClientPosLookaheadLatencyScale = 1.0f;
// data: 0x01A34C48
static float dvs_fPickupKick = 1.0f;
// data: 0x01A34C4C
static float dvs_fSniper2_PickupSpin = 2.0f;
// data: 0x01A34C50
static float dvs_fMovementNoiseTime = 0.5f;
// data: 0x01A34C54
bool Sniper2_ServerEntity_Actor::s_bDoGhostImage = true;
// data: 0x01A34C58
static float dbg_fMaxResusTimestampDifference = 1.0f;
// data: 0x01A34C5C
static float dbg_fPostResuscitationDelayTime = 1.0f;
// data: 0x01A34C60
static float dbg_fDistToRescueApproachPos = 1.5f;





// data: 0x01E6442C
static float dbg_fMaxMovingOrientationAngVel = Asura_Maths::DegToRad(360.0f);
static float dbg_fMaxAimRightLeftLimit = Pi; // data: 0x01E64430

// data: 0x019E07F8
static const float fSNIPER2_ANGULARVELOCITY_STEERINGVECTOR_NONRESOLVING = 3.0f;
// data: 0x019E07FC
static const float fSNIPER2_ANGULARVELOCITY_STEERINGVECTOR_RESOLVING = 0.5f;
// data: 0x019E0800
static const float fSNIPER2_ANGULARVELOCITY_STEERINGVECTOR_NEW_RESOLVE = 1.5f;



// data: 0x01E64434
Asura_Hashed_List<Sniper2_ServerEntity_Actor> Sniper2_ServerEntity_Actor::s_xList(4, NULL);
// data: 0x01E64448
Asura_DynamicBVH<Sniper2_ServerEntity_Actor> Sniper2_ServerEntity_Actor::s_xBVH;
Asura_ResizingMempool Sniper2_ServerEntity_Actor::s_xBVHResultsMempool(32, 12, __FILE__, __LINE__); // data: 0x01E64468
// data: 0x01E643DA
bool Sniper2_ServerEntity_Actor::s_bBVHRefreshRequired = false;

// data: 0x01A34C64
static float dbg_fBBCollisionDuration = 3.0f;
// data: 0x01A34C68
static float dbg_fBBCollisionRadiusDurationCheckMultiplier = 3.0f;
// data: 0x01A34C6C
static float dbg_fBBCollisionExtension = 3.0f;

// data: 0x01A34C70
static Asura_Bounding_Box dbg_xBodyPlacementTestBB = { -0.3f, 0.3f, -0.3f, 0.0f, -0.6f, 0.6f };
// data: 0x01A34C88
static float dbg_fBodyPlacementVerticalOffset = 0.1f;

// data: 0x01E643D9
static bool dvs_bRenderPosAndOri = false;













































class ServerActorBVH_Iterator {
public:

    // match: 0x0158C070
    // ServerActorBVH_Iterator::ServerActorBVH_Iterator
    ServerActorBVH_Iterator(const Asura_Hashed_List<Sniper2_ServerEntity_Actor> *pxStart) : m_xCurrent(pxStart, true) { }
    // match: 0x01590000
    void Next() { m_xCurrent.Next(); }
    Sniper2_ServerEntity_Actor *GetCurrent() { return m_xCurrent.GetCurrent(); } // match: 0x01590050
    void Restart() { m_xCurrent.Restart(); } // match: 0x015900A0
    bool Done() { return m_xCurrent.Done(); } // match: 0x015900F0
private:
    /* 0x0000 */ Asura_Hashed_List_It<Sniper2_ServerEntity_Actor> m_xCurrent;
};
class ServerActorBVH_BBRetrievalWrapper {
public:
    // match: 0x01590140
    // ServerActorBVH_BBRetrievalWrapper::GetAABB


    static void GetAABB(Sniper2_ServerEntity_Actor &xEntity, Asura_Bounding_Box &xAABB)
    {
        xEntity.GetCollisionAvoidanceEnclosingAABB(xAABB);
    }
};

// match: 0x01577F20
// Sniper2_ServerEntity_Actor::AddConsoleCmdsAndVars
void Sniper2_ServerEntity_Actor::AddConsoleCmdsAndVars()
{


    Asura_CommandConsole::AddVar(L"Sniper2.Actor.RenderServerPosAndOri", &dvs_bRenderPosAndOri);
    Asura_CommandConsole::AddVar(L"Sniper2.Do Ghost Image", &s_bDoGhostImage);

    Asura_CommandConsole::AddVar(L"Sniper2.Actor.PickupKick", &dvs_fPickupKick, -50.0f, 50.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Actor.PickupSpin", &dvs_fSniper2_PickupSpin, -50.0f, 50.0f);
    Asura_CommandConsole::AddVar(L"AI.Actor.Foostep.Soundtimer", &dvs_fMovementNoiseTime, 0.1f, 2.0f);

}
// match: 0x01578020
Asura_Entity *Sniper2_ServerEntity_Actor::Create(unsigned int uGUID)
{
    Sniper2_ServerEntity_Actor *pxActor = new Sniper2_ServerEntity_Actor(SNIPER2_ENTITYCLASS_ACTOR, uGUID);



    pxActor->CreateAndInitialiseBrain();

    return pxActor;
}
// match: 0x01578150
Asura_Entity *Sniper2_ServerEntity_Actor::Create(unsigned int uGUID, unsigned int uBlueprintHashID, unsigned int uBTBehaviourID)
{
    Sniper2_ServerEntity_Actor *pxActor = new Sniper2_ServerEntity_Actor(SNIPER2_ENTITYCLASS_ACTOR, uGUID);

    if (pxActor != NULL) {

        pxActor->SetBlueprintHashID(uBlueprintHashID);
        pxActor->SetDefaultBehaviourHash(uBTBehaviourID);
        pxActor->CreateAndInitialiseBrain();
    }

    return pxActor;
}







// match: 0x01578300
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Sniper2_ServerEntity_Actor::Sniper2_ServerEntity_Actor
Sniper2_ServerEntity_Actor::Sniper2_ServerEntity_Actor(unsigned short usClassification, unsigned int uGUID)
    : Asura_Entity_Server(usClassification, uGUID)

    , Asura_ServerEntity_PhysicalObject(usClassification, ASURA_GUID_UNREGISTERED)
    , PARENT(usClassification, uGUID)
    , m_pxPhysicsObjectHandler(NULL)
    , m_pxInventorySystem(NULL)
    , m_pxGhostImageHandler(NULL)
    , m_fObjectSpaceAngVelocityAngle(0.0f)
    , m_xObjectSpaceAngVelocityAxis(0.0f, 1.0f, 0.0f)
    , m_usFlagsToIgnore(260)
    , m_fClientPosAndOriTime(0.0f)
    , m_bSentPlayerInitialiseMessage(false)
    , m_eMovementSpeed(SNIPER2_MOVESPEED_BEGIN)
    , m_eActorStance(SNIPER2_STAND)
    , m_eCoverState(SNIPER2_COVER_NONE)
    , m_uSquadGuid(ASURA_GUID_UNREGISTERED)
    , m_uCarryingBodyGuid(ASURA_GUID_UNREGISTERED)
    , m_uBeingCarriedByGuid(ASURA_GUID_UNREGISTERED)
    , m_xAimDirection(0.0f, 0.0f, 1.0f)
    , m_xMovementDirection(0.0f, 0.0f, 1.0f)
    , m_xDeadPos(0.0f, 0.0f, 0.0f)
    , m_xDeadOri(Asura_Maths::IdentityMatrix3x3)
    , m_xGhostImageLastSeenOri(Asura_Maths::IdentityMatrix3x3)
    , m_uPlayerInfoGuid(ASURA_GUID_UNREGISTERED)
    , m_uChunkingFlags(0)
    , m_uNonChunkingFlags(0)
    , m_uVehiclePassengerFlags(0)
    , m_fMovementNoiseUpdateTimer(0.0f)
    , m_fMovementNoiseCooldownTimer(0.0f)
    , m_fAIAnimTweenTime(0.0f)
    , m_uDeadAnimHashID(0xC54190CB)
    , m_uFacialAnimFaceHash(0)
    , m_bInventoryFullAmmoInfo(false)
    , m_bInventoryFullHealthInfo(false)
    , m_bRestoreHealth(false)
    , m_bInitHealthRestore(false)
    , m_eHealthType(SNIPER2_HEALTH_RESTORE)
    , m_fHealthRestoreAmount(0.0f)
    , m_fHealthRestoreTime(0.0f)
    , m_fHealthTimer(0.0f)
    , m_fHealthAtRestore(0.0f)
    , m_fPreviousHealth(100.0f)
    , m_fTimeSinceLastDamage(0.0f)
    , m_fLastDamageTimeThreshold(5.0f)
    , m_fHealthRegenRate(1.0f)
    , m_fInvulnerabilityTimer(0.0f)
    , m_fPostBulletCamInvulnerabilityTime(1.0f)
    , m_fAIBecomeIncapacitatedProbability(0.0f)
    , m_fAIIncapacitatedTime(15.0f)
    , m_fMinDelayBeforeNewAIIncapacitated(0.0f)
    , m_fAIIncapacitatedResusOnTheSpotProbability(0.0f)
    , m_fIncapacitatedTimer(20.0f)
    , m_fIncapacitatedTime(20.0f)
    , m_uResuscitationTarget(ASURA_GUID_UNREGISTERED)
    , m_uResuscitationSource(ASURA_GUID_UNREGISTERED)
    , m_fResuscitationTimer(0.0f)
    , m_fPostResuscitationDelay(0.0f)
    , m_fAIResuscitationTime(0.0f)
    , m_fPlayerResuscitationTime(0.0f)
    , m_fPlayerResuscitatedInvulnerabilityTime(1.0f)
    , m_uPlayerInitialGS2Node(ASURA_GUID_UNREGISTERED)
    , m_uDefaultBehaviourID(0)
    , m_bIsAISniper(false)
    , m_fAINearMissTime(4.0f)
    , m_fAINearMissTimer(0.0f)
    , m_fAINearMissInitialDelayBeforeCrouch(0.5f)
    , m_fAINearMissInitialDelayBeforeCrouchTimer(0.0f)
    , m_fAINearMissRemainCrouchedTime(7.5f)
    , m_fAINearMissRemainCrouchedTimer(0.0f)
    , m_bAINearMissReturnToPreviousStance(false)
    , m_fForceStateTime(-1.0f)
    , m_fRespawnTimer(0.0f)
    , m_uLoudestSound(0)
    , m_fAllowedNoiseRange(1.0f)
    , m_bAllowAllSounds(true)
    , m_uAnchorPointGuid(ASURA_GUID_UNREGISTERED)
    , m_xCollisionEndPosition(Asura_Maths::ZeroVector3)
    , m_xCollisionStartPosition(Asura_Maths::ZeroVector3)
    , m_xCollisionOBB(0.0f)
    , m_fCollisionCheckSphereRadiusSQ(0.0f)
    , m_uOccupiedTurret(ASURA_GUID_UNREGISTERED)
    , m_uVehicleGuid(ASURA_GUID_UNREGISTERED)
    , m_bIsTrooperPassenger(false)
    , m_uCurrentMarkupVolumeGuid(ASURA_GUID_UNREGISTERED)
    , m_uDialogBlueprintHashID(0)
    , m_uSpawnControllerGuid(ASURA_GUID_UNREGISTERED)
    , m_eLastDialogueType(DIALOGUE_TYPE_MAX_TYPES)
    , m_fPlayerLightValue(0.0f)
    , m_fPlayerLightHeadValue(0.0f)
    , m_fPlayerLightChestValue(0.0f)
    , m_fPlayerLightThighValue(0.0f)
    , m_uHatAttachmentHash(0)
    , m_uElementsBPHash(0)
    , m_uCorpseSearcher(ASURA_GUID_UNREGISTERED)
    , m_bUpdatingDeadPosition(false)
    , m_bSkipUpdatingCheck(false)
    , m_bDeadBodyHasBeenMoved(false)
    , m_bGS2CalledKill(false)
    , m_bHasPlayedDeathDialogue(false)
{
    m_eGroundType = Sniper2_Actor_PhysicsObjectHandler::GT_ON_FLOOR;
    m_bShouldBeRescued = true;


    SetDestructible(true);
    SetMaxHealth(100.0f);
    SetHealth(100.0f);



    m_pxPhysicsObjectHandler = new Sniper2_Actor_PhysicsObjectHandler(GetGuid(), Sniper2_Actor_PhysicsObjectHandler::TYPE_FREE_AI, g_xDefaultCollBox, Sniper2_Actor_PhysicsObjectHandler::GetActorCollisionProxy(GetClassification(), false), m_usFlagsToIgnore);
    m_pxDynamicObject = m_pxPhysicsObjectHandler->GetPhysicsObject();

    if (m_pxDynamicObject != NULL) {

        m_pxDynamicObject->SetGravityScale(2.0f);
        m_pxDynamicObject->SetActorsDontPushMe(true);
        m_pxDynamicObject->SetActorDontPushActors(true);

        m_pxDynamicObject->SetCollisionGroups(2);
        m_pxDynamicObject->SetCollisionGroupsToCollideWith(~8u);
        m_pxDynamicObject->SetInvMass(1.0f / 80.0f);
        m_pxDynamicObject->SetReportEnvironmentCollisions(true);
    }

    if (m_pxPhysicsObjectHandler != NULL) {

        const Sniper2_Collision_Descriptor *pxCollDesc = GetDefaultCollisionDescriptor();
        if (pxCollDesc != NULL) {

            const Asura_Collision_Object *pxCollObj = pxCollDesc->GetCollisionBox();
            ASURA_ASSERT(pxCollObj, "Actor has no default collision object, physics won't be set up");
            if (pxCollObj != NULL) {







                m_pxPhysicsObjectHandler->Reset(Sniper2_Actor_PhysicsObjectHandler::TYPE_FREE_AI, *pxCollObj, Sniper2_Actor_PhysicsObjectHandler::GetActorCollisionProxy(GetClassification(), false), m_usFlagsToIgnore);
            }
        }
    }



    m_pxInventorySystem = new Sniper2_Inventory_System(*this);

    SetBlueprintTypeHashID(0x0585A9F5);

    m_bReady = true;

    m_fRespawnTimer = static_cast<float>(Sniper2_Multiplayer_GameRules::GetRespawnTimeSecs());

    for (unsigned int u = 0; u < 3; ++u) {

        m_auCharacterSkinHashID[u] = 0;
    }

    s_bBVHRefreshRequired = true;
    s_xList.AddToList(this, true);
}
// match: 0x01579410
Sniper2_ServerEntity_Actor::~Sniper2_ServerEntity_Actor()
{
    if (m_uAnchorPointGuid != ASURA_GUID_UNREGISTERED) {

        Sniper2_ServerEntity_AnchorPoint *pxAnchorPoint = Sniper2_ServerEntity_AnchorPoint::FindEntity(m_uAnchorPointGuid);

        if (pxAnchorPoint != NULL) {

            pxAnchorPoint->ClearActor(GetGuid());
        }
    }

    s_bBVHRefreshRequired = true;
    s_xList.RemoveFromList(this);
}
// match: 0x01579630
void Sniper2_ServerEntity_Actor::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<3> xReadHelper(xStream);

    if (!xReadHelper.ReadAndCheckVersion(26u)) {

        return;
    }


    const bool bUseCorrectParentOrdering = xReadHelper.GetVersion() <= 5 || xReadHelper.GetVersion() >= 11;
    if (bUseCorrectParentOrdering) {

        PARENT::ReadFromChunkStream(xStream);
    }

    unsigned int uPlayerGuid = 1000;
    unsigned int uExtCtrlRequests = 0;
    int iStance = SNIPER2_CROUCH;
    {


        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBitfield(m_uChunkingFlags);
        xReadHelper.Read(3, xBitfield);

        unsigned int uJunk;
        xReadHelper.ReadOld(4, 14, uJunk);
        xReadHelper.Read(5, uPlayerGuid);
        xReadHelper.Read(5, uExtCtrlRequests);

        xReadHelper.Read(7, m_xDeadPos);
        xReadHelper.Read(7, m_xDeadOri);

        xReadHelper.Read(8, m_uDeadAnimHashID);

        bool bHasInventoryChunk = false;
        xReadHelper.ReadOld(9, 10, bHasInventoryChunk);
        if (bHasInventoryChunk || xReadHelper.GetVersion() >= 17) {

            m_pxInventorySystem->ReadFromChunkStream(xStream);
        }

        xReadHelper.SkipOld(11, 15, 4);
        xReadHelper.SkipOld(11, 15, 4);

        xReadHelper.SkipOld(11, 15, 16);
        xReadHelper.SkipOld(11, 15, 20);
        xReadHelper.SkipOld(11, 15, 12);
        xReadHelper.SkipOld(11, 15, 32);
        int iSkinCount = 0;
        if (xReadHelper.GetVersion() <= 12) {

            iSkinCount = 5;

        } else if (xReadHelper.GetVersion() <= 20) {

            iSkinCount = 6;
        }

        if (iSkinCount > 0) {

            unsigned int *auCharacterSkinHashID = new unsigned int[iSkinCount];
            xReadHelper.ReadArray(11, iSkinCount, auCharacterSkinHashID);
            delete[] auCharacterSkinHashID;
        }

        xReadHelper.SkipOld(11, 15, 12);

        xReadHelper.Read(12, m_uSquadGuid);

        xReadHelper.Read(14, m_uPlayerInitialGS2Node);

        if (xReadHelper.GetVersion() >= 16) {

            m_xActorLoadout.ReadFromChunkStream(xStream);
        }

        if (xReadHelper.GetVersion() >= 17) {

            xStream >> iStance;
        }

        xReadHelper.Read(18, m_uVehicleGuid);
        xReadHelper.Read(19, m_uSpawnControllerGuid);


        bool bDummyFlag = false;
        xReadHelper.ReadOld(20, 23, bDummyFlag);

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xVehPassBitfield(m_uVehiclePassengerFlags);
        xReadHelper.Read(22, xVehPassBitfield);

        xReadHelper.Read(24, m_bDeadBodyHasBeenMoved);

        xReadHelper.Read(25, m_bHasPlayedDeathDialogue);

        xReadHelper.Read(26, m_uCarryingBodyGuid);
        xReadHelper.Read(26, m_uBeingCarriedByGuid);
    }


    if (!bUseCorrectParentOrdering) {

        PARENT::ReadFromChunkStream(xStream);
    }

    Sniper2_Actor_PhysicsObjectHandler::TYPE uPhyObjHandlerType = Sniper2_Actor_PhysicsObjectHandler::TYPE_COUNT;
    if (IsPlayer()) {

        MakePlayer(uPlayerGuid);
        uPhyObjHandlerType = Sniper2_Actor_PhysicsObjectHandler::TYPE_PLAYER;


        SetHealth(GetMaxHealth());

    } else {
        MakeAI(ASURA_GUID_UNREGISTERED);
        uPhyObjHandlerType = Sniper2_Actor_PhysicsObjectHandler::TYPE_FREE_AI;
    }



    if (m_pxPhysicsObjectHandler != NULL && uPhyObjHandlerType != Sniper2_Actor_PhysicsObjectHandler::TYPE_COUNT) {

        const Sniper2_Collision_Descriptor *pxCollDesc = GetDefaultCollisionDescriptor();
        if (pxCollDesc != NULL) {

            const Asura_Collision_Object *pxCollObj = pxCollDesc->GetCollisionBox();
            ASURA_ASSERT(pxCollObj, "Actor has no default collision object, physics won't be set up");
            if (pxCollObj != NULL) {






                m_pxPhysicsObjectHandler->Reset(uPhyObjHandlerType, *pxCollObj, Sniper2_Actor_PhysicsObjectHandler::GetActorCollisionProxy(GetClassification(), m_bIsPlayer), m_usFlagsToIgnore);
            }
        }

        m_pxPhysicsObjectHandler->SetExtCtrlRequests(uExtCtrlRequests);
    }

    SetStance(static_cast<Sniper2_ActorStance>(iStance), NULL, false);
}
// match: 0x01579E70
void Sniper2_ServerEntity_Actor::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 26u;

    PARENT::WriteToChunkStream(xStream);

    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xBitfield(m_uChunkingFlags);
    xBitfield.Add(m_eGroundType, 4);
    xBitfield.Add(m_bIsPlayer, 1);
    xBitfield.Add(m_bDeadBody, 1);
    xBitfield.Add(m_bCanBeRescuedFromLeft, 1);
    xBitfield.Add(m_bCanBeRescuedFromRight, 1);
    xBitfield.Add(m_bIsBeingRescued, 1);
    xBitfield.Add(m_bPlayerOnGS2, 1);
    xBitfield.Add(m_bPlayerGS2Finished, 1);
    xBitfield.Add(m_bCorpseSearched, 1);
    xBitfield.Add(m_bHighPriorityRagdoll, 1);
    xBitfield.Add(m_bShouldBeRescued, 1);
    xBitfield.Add(m_bOnDeathMessagesSent, 1);
    xBitfield.Add(m_bDroppedWeapon, 1);
    xStream << xBitfield;

    xStream << m_uPlayerInfoGuid;
    xStream << (m_pxPhysicsObjectHandler != NULL ? m_pxPhysicsObjectHandler->GetExtCtrlRequests() & ~(1 << Sniper2_Actor_PhysicsObjectHandler::ECREQ_MOVE) : 0);

    xStream << m_xDeadPos;
    xStream << m_xDeadOri;

    xStream << m_uDeadAnimHashID;

    m_pxInventorySystem->WriteToChunkStream(xStream);

    xStream << m_uSquadGuid;




    xStream << m_uPlayerInitialGS2Node;

    m_xActorLoadout.WriteToChunkStream(xStream);

    xStream << m_eActorStance;
    xStream << m_uVehicleGuid;
    xStream << m_uSpawnControllerGuid;

    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xVehPassBitfield(m_uVehiclePassengerFlags);
    xVehPassBitfield.Add(m_bIsTankCommander, 1);
    xVehPassBitfield.Add(m_bIsTruckDriver, 1);
    xVehPassBitfield.Add(m_bIsTruckFrontPassenger, 1);
    xVehPassBitfield.Add(m_bIsTruckTrooper1, 1);
    xVehPassBitfield.Add(m_bIsTruckTrooper2, 1);
    xVehPassBitfield.Add(m_bIsTruckTrooper3, 1);
    xVehPassBitfield.Add(m_bIsTruckTrooper4, 1);
    xVehPassBitfield.Add(m_bIsTruckTrooper5, 1);
    xVehPassBitfield.Add(m_bIsTruckTrooper6, 1);
    xVehPassBitfield.Add(m_bIsCarDriver, 1);
    xVehPassBitfield.Add(m_bIsCarFrontPassenger, 1);
    xVehPassBitfield.Add(m_bIsCarBackPassenger1, 1);
    xVehPassBitfield.Add(m_bIsCarBackPassenger2, 1);
    xStream << xVehPassBitfield;

    xStream << m_bDeadBodyHasBeenMoved;

    xStream << m_bHasPlayedDeathDialogue;

    xStream << m_uCarryingBodyGuid;
    xStream << m_uBeingCarriedByGuid;
}
// match: 0x0157A4A0
void Sniper2_ServerEntity_Actor::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    const Sniper2_Inventory_System *pxInventorySystem = GetInventorySystem();

    PARENT::WriteToClientCreateStream(xStream);

    xStream << GetAimDirection();
    xStream << GetMovementDirection();

    const Axon_Gamescene_AnimSequenceData &xAnimSD = GetAnimSequenceData();
    xStream.Write(sizeof(xAnimSD), &xAnimSD);

    xStream << GetPlayerInfoGuid();
    xStream << static_cast<unsigned char>(GetGroundType());
    xStream << IsPlayer();
    xStream << IsPlayerOnGS2();
    xStream << IsADeadBody();
    xStream << m_uDeadAnimHashID;
    xStream << static_cast<bool>(m_bHighPriorityRagdoll);

    xStream << static_cast<bool>(m_bAiming);

    xStream << static_cast<unsigned int>(GetMovementSpeed());
    xStream << static_cast<unsigned int>(GetStance());

    for (unsigned int u = 0; u < 3; ++u) {

        xStream << m_auCharacterSkinHashID[u];
    }

    if (pxInventorySystem != NULL) {

        pxInventorySystem->WriteToClientCreateStream(xStream);
    }

    xStream << GetForcedFidgetOverride();

    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xVehPassBitfield(m_uVehiclePassengerFlags);
    xVehPassBitfield.Add(m_bIsTankCommander, 1);
    xVehPassBitfield.Add(m_bIsTruckDriver, 1);
    xVehPassBitfield.Add(m_bIsTruckFrontPassenger, 1);
    xVehPassBitfield.Add(m_bIsTruckTrooper1, 1);
    xVehPassBitfield.Add(m_bIsTruckTrooper2, 1);
    xVehPassBitfield.Add(m_bIsTruckTrooper3, 1);
    xVehPassBitfield.Add(m_bIsTruckTrooper4, 1);
    xVehPassBitfield.Add(m_bIsTruckTrooper5, 1);
    xVehPassBitfield.Add(m_bIsTruckTrooper6, 1);
    xVehPassBitfield.Add(m_bIsCarDriver, 1);
    xVehPassBitfield.Add(m_bIsCarFrontPassenger, 1);
    xVehPassBitfield.Add(m_bIsCarBackPassenger1, 1);
    xVehPassBitfield.Add(m_bIsCarBackPassenger2, 1);
    xStream << xVehPassBitfield;
    xStream << m_uVehicleGuid;
    xStream << m_uFacialAnimFaceHash;
    xStream << m_uHatAttachmentHash;
    xStream << m_uElementsBPHash;
    xStream << m_uCorpseSearcher;

    xStream << m_bDeadBodyHasBeenMoved;
    bool bDroppedWeapon = m_bDroppedWeapon;
    xStream << bDroppedWeapon;

    xStream << m_uCarryingBodyGuid;
    xStream << m_uBeingCarriedByGuid;
}
// match: 0x0157A9F0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Axon_Brain *Sniper2_ServerEntity_Actor::CreateBrain() {
    Sniper2_Actor_BrainInterface *pxInterface = new Sniper2_Actor_BrainInterface(*this);
    SetBrainInterface(pxInterface);
    if (GetBrainInterface() != NULL) {

        return new Axon_Project_Brain(*pxInterface);
    }
    return NULL;
}
// match: 0x0157AB60
Axon_Project_Brain *Sniper2_ServerEntity_Actor::GetProjectBrain() const
{
    return static_cast<Axon_Project_Brain *>(GetBrain());
}
// match: 0x0157ABC0
void Sniper2_ServerEntity_Actor::OnEntityActivate()
{
    PARENT::OnEntityActivate();

    if (m_pxInventorySystem != NULL) {

        m_pxInventorySystem->Activate();
    }
    if ((m_bDeadBody || GetHealth() == 0.0f) && m_uBeingCarriedByGuid == ASURA_GUID_UNREGISTERED) {


        if (CanPlaceDeadActorAt()) {

            TeleportTo(m_xDeadPos, m_xDeadOri, true);
            StopUpdating();

        } else {




            m_bDeadBodyFailedPlacement = true;

            StartUpdating();
        }
    }
}
// match: 0x0157AD90
void Sniper2_ServerEntity_Actor::OnEntityDeactivate()
{
    if (m_pxInventorySystem != NULL) {

        m_pxInventorySystem->Deactivate();


        m_pxInventorySystem->Update();
    }

    PARENT::OnEntityDeactivate();
}
// match: 0x0157AE20
void Sniper2_ServerEntity_Actor::OnEntityDeactivateMessage()
{
    if (IsMounted()) {

        if (GetProjectBrain() != NULL) {

            GetProjectBrain()->RequestDismountTurret();
        }
    }

    PARENT::OnEntityDeactivateMessage();
}
// match: 0x0157AEE0
void Sniper2_ServerEntity_Actor::MakeClientUpdateMessage()
{
    Sniper2_Message_Actor_ClientUpdate xData;
    Asura_Message *pxMsg = Asura_Network::CreateMessage(ASURA_MSG_CLIENTUPDATE, sizeof(xData), GetClassification(), &xData);
    if (pxMsg == NULL) {

        return;
    }

    xData.FillActor(*this);

    Send(pxMsg, 2);

    m_bSentClientUpdateMessage = true;

    SetShouldForceMovementDirection(false);
}
// match: 0x0157B0B0
// Sniper2_ServerEntity_Actor::InitialiseFromBlueprint
void Sniper2_ServerEntity_Actor::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    PARENT::InitialiseFromBlueprint(xBlueprint);

    m_fPostBulletCamInvulnerabilityTime = xBlueprint.GetParameterAsFloat(0x98BEF1D6, 1.0f);

    m_fIncapacitatedTime = xBlueprint.GetParameterAsFloat(0x972806B9, 20.0f);
    m_fAIBecomeIncapacitatedProbability = xBlueprint.GetParameterAsFloat(0xCA24F0ED, 100.0f);
    m_fAIIncapacitatedTime = xBlueprint.GetParameterAsFloat(0x05F6D915, 15.0f);
    m_fMinDelayBeforeNewAIIncapacitated = xBlueprint.GetParameterAsFloat(0xB800FC3B, 30.0f);
    m_fAIIncapacitatedResusOnTheSpotProbability = xBlueprint.GetParameterAsFloat(0x16CE3877, 40.0f);
    m_fAIResuscitationTime = xBlueprint.GetParameterAsFloat(0xE639B647, 8.0f);
    m_fPlayerResuscitationTime = xBlueprint.GetParameterAsFloat(0x19D5C472, 10.0f);
    m_fPlayerResuscitatedInvulnerabilityTime = xBlueprint.GetParameterAsFloat(0x3B6B2AA2, 2.0f);

    SetMaxHealth(xBlueprint.GetParameterAsFloat(0x4DB5A07C, 100.0f));
    SetHealth(GetMaxHealth());
    m_fPreviousHealth = GetHealth();

    if (m_uDeadAnimHashID == 0) {

        m_uDeadAnimHashID = xBlueprint.GetParameterAsHash(0x85595743, 0);
    }

    m_bIsAISniper = xBlueprint.GetParameterAsBool(0xA61A6641, false);

    m_fAINearMissTime = xBlueprint.GetParameterAsFloat(0xE8C42A11, 4.0f);
    m_fAINearMissInitialDelayBeforeCrouch = xBlueprint.GetParameterAsFloat(0xC5958D7C, 0.5f);
    m_fAINearMissRemainCrouchedTime = xBlueprint.GetParameterAsFloat(0x78270AD6, 7.5f);

    const Asura_Blueprint *pxPlayerHealthBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0xB735025C);
    if (pxPlayerHealthBlueprint != NULL) {

        m_fLastDamageTimeThreshold = pxPlayerHealthBlueprint->GetParameterAsFloat(0xBB5D2BFB, 5.0f);
        m_fHealthRegenRate = pxPlayerHealthBlueprint->GetParameterAsFloat(0x46384C09, 1.0f);
    }
    m_bIsDropCosmeticWeapon = xBlueprint.GetParameterAsBool(0xE1CF125A, false);

    InitialiseInventoryFromBlueprint(xBlueprint);
}
// match: 0x0157B500
// Sniper2_ServerEntity_Actor::PostLoadInitialise
void Sniper2_ServerEntity_Actor::PostLoadInitialise()
{
    if (GetBlueprint() != NULL) {

        InitialiseSkinsFromBlueprint(*GetBlueprint());
    }

    SetupInventory();

    if (m_uBeingCarriedByGuid != ASURA_GUID_UNREGISTERED) {


        const Sniper2_ServerEntity_Actor *pxCarrier = Sniper2_ServerEntity_Actor::FindEntity(m_uBeingCarriedByGuid);
        if (pxCarrier == NULL || !pxCarrier->IsPlayer()) {



            if (GetHealth() > 0.0f) {


                TakeDamage(GetHealth());
            }
            m_xDeadPos = pxCarrier->GetPosition();
            m_xDeadOri = pxCarrier->GetOrientation();
            m_uBeingCarriedByGuid = ASURA_GUID_UNREGISTERED;

        } else {
            m_bSkipUpdatingCheck = true;





            ShutdownAndDestroyBrain();


            if (m_pxPhysicsObjectHandler != NULL) {

                delete m_pxPhysicsObjectHandler;
                m_pxPhysicsObjectHandler = NULL;
                m_pxDynamicObject = NULL;
            }
        }
    }



    if (m_uCarryingBodyGuid != ASURA_GUID_UNREGISTERED && !IsPlayer()) {

        m_uCarryingBodyGuid = ASURA_GUID_UNREGISTERED;
    }

    if (!GetIsVehiclePassenger() && m_uBeingCarriedByGuid == ASURA_GUID_UNREGISTERED) {

        if (IsADeadBody() || GetHealth() == 0.0f) {


            SetHealth(0.0f);





            ShutdownAndDestroyBrain();


            if (m_pxDynamicObject != NULL) {

                m_pxDynamicObject->SetIgnore(true);
            }


            if (CanPlaceDeadActorAt()) {

                TeleportTo(m_xDeadPos, m_xDeadOri, true);

                if (m_pxPhysicsObjectHandler != NULL) {

                    delete m_pxPhysicsObjectHandler;
                    m_pxPhysicsObjectHandler = NULL;
                    m_pxDynamicObject = NULL;
                }

            } else {

                SetThisAndClientsAsDestroyed();
            }
        }
    }

    PARENT::PostLoadInitialise();

    SetAimDirection(Asura_Vector_3(GetOrientation().e13, GetOrientation().e23, GetOrientation().e33));


    if (m_pxInventorySystem != NULL) {

        m_pxInventorySystem->PostLoadInitialise();

        Sniper2_Inventory_Group *pxWeaponGroup = m_pxInventorySystem->GetGroup(0xD0CDC21C);
        if (pxWeaponGroup != NULL) {

            pxWeaponGroup->SetCurrentItemToDefaultItem(true);
        }
    }

    SetupDialogueBlueprintHashID();
}
// match: 0x0157BD70
void Sniper2_ServerEntity_Actor::SetupDialogueBlueprintHashID()
{
    Asura_Blueprint *pxBlueprint = GetBlueprint();

    if (pxBlueprint != NULL) {

        unsigned int uDialogBlueprintHashID = pxBlueprint->GetParameterAsHash(0xAD80D026, 0);

        if (uDialogBlueprintHashID != 0) {

            Asura_Blueprint *pxRandomTypesDialogueBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xF20FD9D8, uDialogBlueprintHashID);

            if (pxRandomTypesDialogueBlueprint != NULL) {

                unsigned int uDialogParamHashToUse = 0;

                unsigned int uNumParams = pxRandomTypesDialogueBlueprint->GetNumParameters(0);

                if (uNumParams > 0) {

                    char szBuffer[17];

                    Asura_PrintfToBfr(szBuffer, "DialogueBP%d", 12, true, GetGuid() % uNumParams);

                    uDialogParamHashToUse = Asura_GetHashID(szBuffer);
                }

                if (uDialogParamHashToUse != 0) {

                    m_uDialogBlueprintHashID = pxRandomTypesDialogueBlueprint->GetParameterAsHash(uDialogParamHashToUse, m_uDialogBlueprintHashID);
                }
            }
        }
    }
}

// match: 0x0157BF20
// Sniper2_ServerEntity_Actor::PreDestructionShutdown
void Sniper2_ServerEntity_Actor::PreDestructionShutdown() {
    if (m_pxPhysicsObjectHandler != NULL) {

        delete m_pxPhysicsObjectHandler;
        m_pxPhysicsObjectHandler = NULL;
        m_pxDynamicObject = NULL;
    }

    if (m_pxInventorySystem != NULL) {

        delete m_pxInventorySystem;
        m_pxInventorySystem = NULL;
    }

    if (m_pxGhostImageHandler != NULL) {

        delete m_pxGhostImageHandler;
        m_pxGhostImageHandler = NULL;
    }

    PARENT::PreDestructionShutdown();
}
// match: 0x0157C190
void Sniper2_ServerEntity_Actor::ProcessDismountFinished()
{
    Asura_Message *pxPauseMessage = Asura_Network::CreateMessage(ASURA_MSG_AXON_SET_PAUSED, sizeof(Axon_Msg_Set_Paused), 0, NULL);

    if (pxPauseMessage != NULL) {

        Axon_Msg_Set_Paused *pxData = static_cast<Axon_Msg_Set_Paused *>(pxPauseMessage->GetData());

        if (pxData != NULL) {

            pxData->m_bPause = false;
            pxPauseMessage->SetToGuid(GetGuid());
            pxPauseMessage->SetFromGuid(GetGuid());
            HandleMessage(pxPauseMessage);
        }

        Asura_Network::DestroyMessage(pxPauseMessage);

        Sniper2_ServerEntity_Vehicle *pxVehicle = Sniper2_ServerEntity_Vehicle::FindEntity(m_uVehicleGuid);

        if (pxVehicle != NULL) {

            pxVehicle->PassengerHasDismounted(GetGuid());
            ClearVehiclePassengerFlag();
            SetPhysicsObjectHandleToIgnore(-1);

            if (GetProjectBrain() != NULL && GetProjectBrain()->GetActorKnowledgeSystem() != NULL) {

                GetProjectBrain()->GetActorKnowledgeSystem()->Update(Asura_Timers::GetGameTimeSlice());
            }
        }
    }

    SendMessagesForEvent(SNIPER2_ENTITY_EVENT_PASSENGER_HAS_DISMOUNTED);
}
// match: 0x0157C3C0
// stop: relocation CRC 0xA7BBED37 vs 0x8BF0DFBF (data CRC and all instructions/referents identical; ucIgnore scope numbering)
bool Sniper2_ServerEntity_Actor::HandleMessage(const Asura_Message *pxMessage) {
    switch (pxMessage->GetMsgID()) {

        case SNIPER2_MSGID_ADD_ANCHOR:
        {
            const Sniper2_Message_AddAnchor *pxMsgData = static_cast<const Sniper2_Message_AddAnchor *>(pxMessage->GetData());

            if (pxMsgData != NULL) {

                unsigned int uAnchorGuid = pxMsgData->GetAnchorGuid();

                if (uAnchorGuid != ASURA_GUID_UNREGISTERED) {

                    Sniper2_ServerEntity_AnchorPoint *pxAnchor = Sniper2_ServerEntity_AnchorPoint::FindEntity(uAnchorGuid);

                    if (pxAnchor != NULL) {

                        pxAnchor->AddActor(GetGuid());
                        AddAnchorPoint(pxAnchor->GetGuid());
                    }
                }
            }

            return true;
            break;
        }
        case SNIPER2_MSGID_CLEAR_ANCHOR:
        {
            if (GetCurrentAnchor() != ASURA_GUID_UNREGISTERED) {

                Sniper2_ServerEntity_AnchorPoint *pxAnchor = Sniper2_ServerEntity_AnchorPoint::FindEntity(GetCurrentAnchor());

                if (pxAnchor != NULL) {

                    pxAnchor->ClearActor(GetGuid());
                    ClearAllAnchorPoints();
                }
            }

            return true;
            break;
        }










        case ASURA_MSG_MOVE_START:
        case ASURA_MSG_MOVE_ABORT:
        {
            Asura_Network::Forward(pxMessage, 2, GetGuid(), true, true);
            return true;
        }
        case ASURA_MSG_MOVECHAINCOMPLETE:
        {

            const Asura_Msg_MoveChainComplete *pxMsgData = static_cast<const Asura_Msg_MoveChainComplete *>(pxMessage->GetData());

            if (pxMsgData != NULL) {



                if (pxMsgData->GetFinalMoveID() == Sniper2_Move_VehiclePassengerDismount::GetStaticHash() || pxMsgData->GetFinalMoveID() == Sniper2_Move_VehiclePassengerDismountLand::GetStaticHash() || pxMsgData->GetFinalMoveID() == Sniper2_Move_VehiclePassengerDismountLandSide::GetStaticHash()) {

                    ProcessDismountFinished();
                }


                if (pxMsgData->GetFinalMoveID() == Sniper2_Move_Dropped::GetStaticHash() && !IsBeingRescued()) {

                    SetSkipUpdatingCheck(false);
                    m_bUpdatingDeadPosition = true;
                }
            }

            return true;
        }


        case ASURA_MSG_MOVE_FINISHED:
        {

            return true;
        }
        case ASURA_MSG_CLIENT_REQUESTCREATEMSG:
        {

            MakeCreateMessage(pxMessage->GetFromGuid(), false);
            return true;
        }


        case ASURA_MSG_AXON_GS2_USE_NODE:
        case ASURA_MSG_AXON_GS2_ATTRACTOR_PULSE:
        {
            if (!IsPlayer()) {

                if (GetBrain() != NULL) {

                    GetBrain()->DoHandleMessage(pxMessage);
                }
            }
            return true;
        }
        case ASURA_MSG_AXON_CREATE_GOAL:
        case ASURA_MSG_AXON_SET_PAUSED:
        case ASURA_MSG_AXON_GS2_PATHFIND_TO_NODE:
        case ASURA_MSG_AXON_GS2_DONT_STOP_AT_NODE:
        case ASURA_MSG_AXON_GS2_SET_NODE_PARAMS:
        case ASURA_MSG_AXON_GS2_TAKE_LINK:
        case ASURA_MSG_AXON_GS2_LEAVE_NODE:
        case ASURA_MSG_AXON_GS2_EXIT_GAMESCENE:
        case ASURA_MSG_AXON_GS2_SET_LINK_WEIGHT:
        case ASURA_MSG_AXON_GS2_ANIM_CHANGE:
        case ASURA_MSG_AXON_GS2_ATTRACTOR_CANCEL:
        case SNIPER2_MSGID_ADD_KNOWLEDGE:
        case SNIPER2_MSGID_REMOVE_KNOWLEDGE:
        case SNIPER2_MSGID_SET_TARGETING_PRIORITY:
        case SNIPER2_MSGID_SET_ALERT_STATE:
        {
            if (GetBrain() != NULL) {

                GetBrain()->DoHandleMessage(pxMessage);
            }
            return true;
        }
        case ASURA_MSG_AXON_GS2_ANIM_SEQUENCE_DATA:
        {

            const Axon_Gamescene_AnimSequenceData *pxData = static_cast<const Axon_Gamescene_AnimSequenceData *>(pxMessage->GetData());

            m_xAnimSequenceData = *pxData;

            if (m_bSentClientUpdateMessage && !IsDead()) {


                Asura_Network::Forward(pxMessage, 2, GetGuid(), false, true);
            }

            return true;
        }

        case SNIPER2_MSGID_PLAYERCOMMANDS_COMPRESSED:
        {

            const unsigned char *pucData = static_cast<const unsigned char *>(pxMessage->GetData());
            unsigned int uLen = pxMessage->GetDataSize();


            if (pucData != NULL && uLen != 0) {

                Asura_BitUnpacker xUnpacker(pucData, uLen);
                Sniper2_Message_ActorPlayerCommands xActorPlayerCommands(xUnpacker);

                ProcessActorPlayerCommands(&xActorPlayerCommands, pxMessage->GetSentTime());
            }

            return true;
        }
        case SNIPER2_MSGID_PLAYERCOMMANDS:
        {

            const Sniper2_Message_ActorPlayerCommands *pxData = static_cast<const Sniper2_Message_ActorPlayerCommands *>(pxMessage->GetData());

            if (pxData != NULL) {

                ProcessActorPlayerCommands(pxData, pxMessage->GetSentTime());
            }

            return true;
        }
        case SNIPER2_MSGID_PHYSICS_REORIENTATION_RESET:
        {

            return true;
        }
        case SNIPER2_MSGID_ITEM_BEGIN_USING:
        case SNIPER2_MSGID_ITEM_BEGIN_IDLING:
        {
            if (m_pxInventorySystem != NULL) {

                m_pxInventorySystem->HandleMessage(pxMessage);
            }

            if (GetBrain() != NULL) {

                GetBrain()->DoHandleMessage(pxMessage);
            }

            return true;
        }
        case SNIPER2_MSGID_CREATE_GENERICPROJECTILE:
        {

            CreateProjectileFromMessage(pxMessage);
            return true;
        }
        case SNIPER2_MSGID_INVENTORY_CREATE_TRAP:
        {

            CreateTrapFromMessage(pxMessage);
            return true;
        }
        case SNIPER2_MSGID_LAUNCH_PROJECTILE:
        {

            const Sniper2_Message_ActorLaunchProjectile *pxData = static_cast<const Sniper2_Message_ActorLaunchProjectile *>(pxMessage->GetData());
            if (pxData != NULL) {

                const unsigned int uProjectileGuid = pxData->GetGuid();
                Sniper2_ServerEntity_Projectile *pxProjectileServer = Sniper2_ServerEntity_Projectile::FindEntity(uProjectileGuid);

                if (pxProjectileServer != NULL) {

                    const Asura_Vector_3 &xPosition = pxData->GetPosition();
                    const Asura_Vector_3 &xVelocity = pxData->GetVelocity();
                    Asura_Matrix_3x3 xOrientation;
                    pxData->GetOrientation().ToMatrix(xOrientation);
                    float fDamageMultiplier = pxData->GetDamageMultiplier();
                    float fTimer = pxData->GetTimer();
                    const unsigned int uGuidToIgnore = IsDead() ? ASURA_GUID_UNREGISTERED : GetGuid();

                    pxProjectileServer->Launch(xPosition, xOrientation, xVelocity, uGuidToIgnore, fDamageMultiplier, fTimer);
                }

                Asura_Network::Forward(pxMessage, 2, uProjectileGuid, false, true);
            }
            return true;
        }
        case SNIPER2_MSGID_INVENTORY_RESTORE_HEALTH:
        {

            const Sniper2_Message_RestoreHealth *pxData = static_cast<const Sniper2_Message_RestoreHealth *>(pxMessage->GetData());
            if (!IsDead()) {

                m_eHealthType = pxData->m_eHealthType;
                m_fHealthRestoreAmount = pxData->m_fHealth;
                m_fHealthRestoreTime = pxData->m_fHealthRestoreTime;
                m_fHealthAtRestore = GetHealth();

                m_bRestoreHealth = true;
                m_bInitHealthRestore = true;
            }
            return true;
        }

        case SNIPER2_MSGID_RESUSCITATION_START:
        {

            const Sniper2_Message_Resuscitation_Start *pxData = static_cast<const Sniper2_Message_Resuscitation_Start *>(pxMessage->GetData());


            Sniper2_ServerEntity_Actor *pxTarget = Sniper2_ServerEntity_Actor::FindEntity(pxData->m_uResuscitationTarget);
            if (pxTarget != NULL && pxTarget->IsIncapacitated()) {

                m_uResuscitationTarget = pxData->m_uResuscitationTarget;

                pxTarget->InitialiseResuscitation(GetGuid(), IsAIActor(), pxMessage->GetSentTime());
            }
            return true;
        }

        case SNIPER2_MSGID_RESUSCITATION_ABORT:
        {

            Sniper2_ServerEntity_Actor *pxTarget = Sniper2_ServerEntity_Actor::FindEntity(m_uResuscitationTarget);
            if (pxTarget != NULL) {

                pxTarget->CancelResuscitation();
            }
            m_uResuscitationTarget = ASURA_GUID_UNREGISTERED;
            return true;
        }

        case SNIPER2_MSGID_RESUSCITATION_COMPLETE:
        {
            m_uResuscitationTarget = ASURA_GUID_UNREGISTERED;



            Asura_Network::Forward(pxMessage, 2, GetGuid(), true, true);
            return true;
        }

        case SNIPER2_MSGID_PLAYER_INCAPACITATED:
        {
            Asura_Network::Forward(pxMessage, 2, GetGuid(), false, true);
            return true;
        }

        case SNIPER2_MSGID_NEAR_MISS_MESSAGE:
        {

            if (IsAIActor()) {

                bool bRegisterNearMiss = true;

                const Sniper2_Message_Near_Miss_Message *const pxData = static_cast<const Sniper2_Message_Near_Miss_Message *>(pxMessage->GetData());
                if (pxData != NULL) {

                    const Sniper2_ServerEntity_Actor *pxShooter = Sniper2_ServerEntity_Actor::FindEntity(pxData->m_uShooter);


                    if (pxShooter != NULL && pxShooter->IsPlayer()) {

                        bRegisterNearMiss = pxShooter->ShouldAllowSounds();
                        if (bRegisterNearMiss) {








                            Axon_Project_System::RegisterSound(pxShooter->GetGuid(), &pxData->m_xPosition, AXON_SOUND_TYPE_RICOCHET, 5.0f);
                        }
                    }

                    if (bRegisterNearMiss) {

                        SetNearMissAIToCrouch();
                    }
                }

            } else {


                Asura_Network::Forward(pxMessage, 2, GetGuid(), false, true);
            }
            return true;
        }
        case SNIPER2_MSGID_PLAYSOUND_EXTENDED:
        {
            Asura_Network::Forward(pxMessage, 2, GetGuid(), false, true);
            return true;
        }
        case SNIPER2_MSGID_INVENTORY_ITEM_RELOAD:
        {

            if (GetInventorySystem() != NULL) { GetInventorySystem()->HandleMessage(pxMessage); }
            Asura_Network::Forward(pxMessage, 2, GetGuid(), false, true);
            return true;
        }
        case SNIPER2_MSGID_FORCE_STATE:
        {

            const Sniper2_Message_ForceState *pxData = static_cast<const Sniper2_Message_ForceState *>(pxMessage->GetData());
            if (pxData != NULL) {

                m_fForceStateTime = Asura_Timers::GetServerAbsoluteTime();
                if (pxData->IsForcingStance()) {

                    if (pxData->GetStanceToUse() != SNIPER2_NUM_STANCES && pxData->GetStanceToUse() != GetStance()) {

                        SetStance(pxData->GetStanceToUse(), NULL, false);
                    }
                }

                if (pxData->IsForcingAiming()) {

                    if (pxData->GetAimingState() != IsAiming()) {

                        SetAiming(pxData->GetAimingState());
                    }
                }

















                Asura_Network::Forward(pxMessage, 2, GetGuid(), true, true);
            }
            return true;
        }
        case SNIPER2_MSGID_SQUAD_OR_AI_USE_TURRET:
        {


            const Sniper2_Message_SquadOrAI_Use_Turret *pxData = static_cast<const Sniper2_Message_SquadOrAI_Use_Turret *>(pxMessage->GetData());

            if (pxData != NULL) {

                Sniper2_ServerEntity_Turret *pxTurret = Sniper2_ServerEntity_Turret::FindEntity(pxData->m_uTurretToUseGuid);
                if (pxTurret != NULL && pxTurret->IsEntityActive()) {

                    if (GetProjectBrain() != NULL) {

                        GetProjectBrain()->SetTurretToMountGuid(pxTurret->GetGuid(), true);
                    }

                } else {



                    ASURA_ASSERTF(false, "Sniper2_ServerEntity_Actor::HandleMessage,\nSNIPER2_MSGID_SQUAD_OR_AI_USE_TURRET - \n Turret Guid is either not set, or turret entity is Inactive\n check you tools setups. Turret Guid %d", pxData->m_uTurretToUseGuid);
                }
            }
            return true;
        }
        case SNIPER2_MSGID_SQUAD_OR_AI_LEAVE_TURRET:
        {


            const Sniper2_Message_SquadOrAI_Leave_Turret *pxData = static_cast<const Sniper2_Message_SquadOrAI_Leave_Turret *>(pxMessage->GetData());

            if (pxData != NULL) {

                if (GetProjectBrain() != NULL) {

                    GetProjectBrain()->RequestDismountTurret();
                }
            }
            return true;
        }
        case SNIPER2_MSGID_STOW_WEAPON:
        case SNIPER2_MSGID_UNSTOW_WEAPON:
        case SNIPER2_MSGID_BINK_STOW_WEAPON:
        {


            Asura_Network::Forward(pxMessage, 2, GetGuid(), false, true);
            return true;
        }
        case ASURA_MSG_TRIGGER_REWARD_EVENT:
        case SNIPER2_MSGID_KILLSCORE:
        {

            Asura_Network::Forward(pxMessage, 2, GetGuid(), false, true);
            return true;
        }
        case SNIPER2_MSGID_CONVERT_PLAYER_TO_AI:
        {

            ASURA_ASSERT(IsPlayer(), "ConvertPlayerToAI message sent to an AI, ignoring message.");

            if (IsPlayer() && GetBrain() == NULL) {

                CreateAndInitialiseBrain();



                Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(GetGuid());
                if (pxClient != NULL) {


                    ASURA_ASSERT(!m_pxPhysicsObjectHandler && !m_pxDynamicObject, "Server player shouldn't have physics pointers unless it's already using gamescene.");
                    pxClient->AcquirePhysicsHandler(m_pxPhysicsObjectHandler, m_pxDynamicObject);
                }


                const Sniper2_Message_ConvertPlayerToAI *pxData = static_cast<const Sniper2_Message_ConvertPlayerToAI *>(pxMessage->GetData());

                if (pxData != NULL && GetBrain() != NULL) {

                    m_uPlayerInitialGS2Node = pxData->GetGS2NodeGuid();
                    GetBrain()->SetInitialBTHashID(0x2AE83800);
                    Asura_Message *pxActivateMessage = Asura_Network::CreateMessage(ASURA_MSG_ACTIVATE, 0, 0, NULL);
                    GetBrain()->DoHandleMessage(pxActivateMessage);
                    Asura_Network::DestroyMessage(pxActivateMessage);
                    GetBrain()->PostLoadInitialise();
                }

                m_bPlayerOnGS2 = true;
                m_bPlayerGS2Finished = false;
            }

            return true;
        }
        case SNIPER2_MSGID_CONVERT_AI_TO_PLAYER:
        {


            ASURA_ASSERT(IsPlayer(), "ConvertAIToPlayer message sent to an AI (that wasn't previously a player), ignoring message.");

            if (IsPlayer() && GetBrain() != NULL) {



                Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(GetGuid());
                if (pxClient != NULL) {

                    ShutdownAndDestroyBrain();




                    ASURA_ASSERT(m_pxPhysicsObjectHandler && m_pxDynamicObject, "Server player should still have both physics pointers at the end of gamescene.");
                    pxClient->ReturnPhysicsHandler(m_pxPhysicsObjectHandler, m_pxDynamicObject);

                    m_bPlayerOnGS2 = false;

                } else {

                    m_bPlayerGS2Finished = true;
                }
            }

            return true;
        }
        case SNIPER2_MSGID_PICKUP_ACQUIRED:
        {

            const Sniper2_Message_Actor_PickUpAcquired *pxData = static_cast<const Sniper2_Message_Actor_PickUpAcquired *>(pxMessage->GetData());
            if (pxData != NULL) {

                if (pxData->m_uGuid == GetGuid()) {

                    Asura_Network::Forward(pxMessage, 2, GetGuid(), false, true);
                }
                Sniper2_ServerEntity_Pickup *pxPickup = Sniper2_ServerEntity_Pickup::FindEntity(pxData->m_uGuid);
                if (pxPickup != NULL) {

                    if (pxPickup->GetPickupType() == PICKUP_TYPE_CRATE) {

                        Asura_Network::Forward(pxMessage, 2, GetGuid(), false, true);

                    } else if (!pxPickup->IsHidden()) {

                        if (pxPickup->GetPickupType() == PICKUP_TYPE_GOLD) {

                            Asura_Message *pxRewardMessage = Asura_Network::CreateMessage(ASURA_MSG_TRIGGER_REWARD_EVENT, sizeof(Asura_Message_TriggerRewardEvent), 0, NULL);
                            if (pxRewardMessage != NULL) {

                                Asura_Message_TriggerRewardEvent *pxRewardData = static_cast<Asura_Message_TriggerRewardEvent *>(pxRewardMessage->GetData());
                                pxRewardData->SetEventHash(0xFA2DB6E9);
                                pxRewardData->SetEventData(pxPickup->GetGoldIndex());
                                pxRewardMessage->UseGuaranteedDelivery();
                                Send(pxRewardMessage, 0);
                            }
                        }
                        pxPickup->Pickup();
                        Asura_Network::Forward(pxMessage, 2, GetGuid(), false, true);
                    }
                }
            }
            return true;
        }
        case SNIPER2_MSGID_SEARCHING_CORPSE:
        {

            const Sniper2_Message_SearchingCorpse *pxData = static_cast<const Sniper2_Message_SearchingCorpse *>(pxMessage->GetData());
            if (pxData != NULL) {

                if (m_uCorpseSearcher == ASURA_GUID_UNREGISTERED) {

                    m_uCorpseSearcher = pxData->m_uGuid;
                    Asura_Network::Forward(pxMessage, 2, GetGuid(), true, true);
                }
            }
            return true;
        }
        case SNIPER2_MSGID_CORPSE_SEARCHED:
        {

            m_bCorpseSearched = true;
            SendMessagesForEvent(SNIPER2_ENTITY_EVENT_ONSEARCHED);
            return true;
        }
        case SNIPER2_MSGID_COMMANDER_EMERGE:
        case SNIPER2_MSGID_COMMANDER_UNEMERGE:
        case SNIPER2_MSGID_PASSENGER_DISMOUNT:
        case SNIPER2_MSGID_TROOPER_DISMOUNT_BACK:
        case SNIPER2_MSGID_TROOPER_DISMOUNT_SIDE:
        case SNIPER2_MSGID_SET_TANK_COMMANDER_ANIMS:
        {

            Asura_Network::Forward(pxMessage, 2, GetGuid(), false, true);
            return true;
        }
        case ASURA_MSG_DEACTIVATE:
        case ASURA_MSG_FREEZE:
        case ASURA_MSG_UNFREEZE:
        {
            if (IsPlayer()) {

                return true;
            }
            if (m_uBeingCarriedByGuid != ASURA_GUID_UNREGISTERED) {



                const Sniper2_ServerEntity_Actor *pxCarrier = Sniper2_ServerEntity_Actor::FindEntity(m_uBeingCarriedByGuid);
                if (pxCarrier != NULL && pxCarrier->IsPlayer()) {

                    return true;
                }
            }
            break;
        }


        case SNIPER2_MSGID_GRAB_BODY:
        {



            const Sniper2_Msg_MoveStart *pxData = static_cast<const Sniper2_Msg_MoveStart *>(pxMessage->GetData());
            if (pxData != NULL) {


                const Sniper2_ServerEntity_Actor *pxCarriedActor = Sniper2_ServerEntity_Actor::FindEntity(pxData->GetTargetGuidForMove());
                if (pxCarriedActor != NULL) {

                    const unsigned int uCarriedByGuid = pxCarriedActor->GetBeingCarriedByGuid();
                    if (uCarriedByGuid == ASURA_GUID_UNREGISTERED || uCarriedByGuid == GetGuid()) {


                        Sniper2_Msg_MoveStart xCopyData;
                        Asura_Mem::Copy(&xCopyData, pxData, sizeof(xCopyData));
                        xCopyData.SetIgnoredByOwner(true);


                        Asura_Message *pxMoveMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_START, sizeof(xCopyData), 0, &xCopyData);
                        if (pxMoveMessage != NULL) {

                            pxMoveMessage->SetFromGuid(GetGuid());

                            pxMoveMessage->SetToGuid(GetGuid());
                            pxMoveMessage->UseGuaranteedDelivery();

                            Asura_Network::Send(pxMoveMessage, true, true);
                        }
                    }
                }
            }


            return true;
        }
        case SNIPER2_MSGID_REMOTELOCAL_BULLETCAM:
        {


            const Sniper2_Msg_RemoteLocalBulletCam *pxData = static_cast<const Sniper2_Msg_RemoteLocalBulletCam *>(pxMessage->GetData());
            if (pxData != NULL) {


                m_fInvulnerabilityTimer = pxData->m_fDuration + m_fPostBulletCamInvulnerabilityTime;
            }

            return true;
        }
    }



    return PARENT::HandleMessage(pxMessage);
}
// match: 0x0157E9F0
bool Sniper2_ServerEntity_Actor::ShouldPlayDeathDialogue(const Sniper2_EntityDamage_RequestVictim &xDamage)
{
    if (m_bHasPlayedDeathDialogue) {

        return false;

    } else if (xDamage.GetIsSilent()) {

        StopDialogue();
        m_bHasPlayedDeathDialogue = true;
        return false;

    } else if (xDamage.GetBulletCamDeath()) {

        StopDialogue();
        m_bHasPlayedDeathDialogue = true;
        return false;

    } else if (xDamage.GetHeadshot()) {

        StopDialogue();
        m_bHasPlayedDeathDialogue = true;
        return false;

    } else if (IsIncapacitated()) {

        StopDialogue();
        m_bHasPlayedDeathDialogue = true;
        return false;
    }

    Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x9643CB29, xDamage.GetDamageType());

    if (pxBlueprint != NULL) {

        if (pxBlueprint->GetParameterAsBool(0xE2AF55FB, false)) {

            StopDialogue();
            m_bHasPlayedDeathDialogue = true;
            return false;
        }
    }

    return true;
}
// match: 0x0157EB80
void Sniper2_ServerEntity_Actor::StopDialogue()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_STOP_DIALOGUE, 0, 0, NULL);
    pxMessage->SetToGuid(2);
    pxMessage->SetFromGuid(GetGuid());
    Asura_Network::Send(pxMessage, true, true);
}
// match: 0x0157EC30
void Sniper2_ServerEntity_Actor::PostSpawnInitialise(const unsigned int uSpawnController, const unsigned int uSpawnPoint)
{
    PARENT::PostSpawnInitialise(uSpawnController, uSpawnPoint);

    m_uSpawnControllerGuid = uSpawnController;
}
// match: 0x0157ECA0
void Sniper2_ServerEntity_Actor::TakeDamageExtended(const Sniper2_EntityDamage_RequestVictim &xDamage, const bool bForceFatal, const bool bSendMessageToClient)
{

    unsigned int uSquadGuid = GetSquadGuid();

    bool bSeenAttacker = false;
    if (GetProjectBrain() != NULL && !IsDead()) {

        Sniper2_Knowledge_System_Actor *pxKnowledge = GetProjectBrain()->GetActorKnowledgeSystem();
        if (pxKnowledge != NULL) {

            Sniper2_Sense_Vision_Actor *pxVision = pxKnowledge->GetActorVisionSense();

            if (pxVision != NULL && pxVision->DoesHaveMoreRecentKnowledgeOf(xDamage.GetParentGuid(), LargeFloat)) {

                bSeenAttacker = true;
            }
        }
    }


    bool bIsExplosive = false;
    Asura_Blueprint *pxDamageBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x9643CB29, xDamage.GetDamageType());
    if (pxDamageBlueprint != NULL) {

        bIsExplosive = pxDamageBlueprint->GetParameterAsBool(0xE2AF55FB, false);
    }

    if (GetIsTankCommander() && GetParentGuid() != ASURA_GUID_UNREGISTERED) {

        if (!ShouldTankCommanderTakeDamage(xDamage, bIsExplosive)) {

            return;
        }

    } else if (GetIsVehiclePassenger() && bIsExplosive) {

        return;
    }















    if (m_bGS2CalledKill) {

        PARENT::TakeDamageExtended(xDamage, true, bSendMessageToClient);
        m_bGS2CalledKill = false;

    } else {
        PARENT::TakeDamageExtended(xDamage, bForceFatal, bSendMessageToClient);
    }

    if (xDamage.GetHeadshot()) {

        SendMessagesForEvent(SNIPER2_ENTITY_EVENT_ONHEADSHOT);

        if (m_uSpawnControllerGuid != ASURA_GUID_UNREGISTERED) {

            Sniper2_ServerNode_SpawnController *pxSpawnController = Sniper2_ServerNode_SpawnController::FindEntity(m_uSpawnControllerGuid);

            if (pxSpawnController != NULL) {

                pxSpawnController->SendMessagesForEvent(SNIPER2_ENTITY_EVENT_ONHEADSHOT);
            }
        }
    }



    if (bSeenAttacker && IsDead()) {

        const Asura_Blueprint *pxWeaponBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, xDamage.GetWeaponBPHash());
        if (pxWeaponBP == NULL) {

            pxWeaponBP = Asura_Blueprint_System::GetBlueprintByHashID(0x2D6282F8, xDamage.GetWeaponBPHash());
        }
        if (pxWeaponBP != NULL) {

            SNIPER2_WEAPON_TYPE eWeaponType = static_cast<SNIPER2_WEAPON_TYPE>(pxWeaponBP->GetParameterAsInt(0x51DDE356, SNIPER2_WT_UNSET));
            if (eWeaponType == SNIPER2_WT_TRIPMINE) {

                Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_TRIGGER_REWARD_EVENT, sizeof(Asura_Message_TriggerRewardEvent), 0, NULL);
                if (pxMessage != NULL) {

                    Asura_Message_TriggerRewardEvent *pxData = static_cast<Asura_Message_TriggerRewardEvent *>(pxMessage->GetData());
                    pxData->SetEventHash(0x22796758);
                    pxMessage->UseGuaranteedDelivery();
                    Send(pxMessage, xDamage.GetParentGuid());
                }
            }
        }
    }

    bool bIsBulletDamage = false;
    Asura_Blueprint *pxDamageTypeBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9643CB29, xDamage.GetDamageType());
    if (pxDamageTypeBP != NULL) {

        bIsBulletDamage = pxDamageTypeBP->GetParameterAsBool(0x078D451B, false);
    }

    if (GetHealth() > 0.0f) {

        PlayDialogue(DIALOGUE_TYPE_OTHER_PAIN);


        if (IsAIActor() && GetMovementSpeed() == SNIPER2_MOVESPEED_MEDIUM && GetStance() == SNIPER2_STAND) {

            const Sniper2_ServerEntity_Actor *pxAttacker = Sniper2_ServerEntity_Actor::FindEntity(xDamage.m_uAttackerGuid);

            if (pxAttacker != NULL && pxAttacker->IsPlayer()) {


                if (bIsBulletDamage) {

                    SetNearMissAIToCrouch();
                }
            }
        }

    } else {

        if (ShouldPlayDeathDialogue(xDamage)) {

            PlayDialogue(DIALOGUE_TYPE_OTHER_DEATH);
        }

        if (!bIsBulletDamage) {


            m_bUpdatingDeadPosition = true;
            StartUpdating();
        }

        if (xDamage.GetIsSilent()) {

            return;
        }

        if (uSquadGuid != ASURA_GUID_UNREGISTERED) {

            Sniper2_ServerEntity_Squad *pxSquad = Sniper2_ServerEntity_Squad::FindEntity(uSquadGuid);

            if (pxSquad != NULL) {

                float fBestDistanceSq = LargeFloat;
                unsigned int uBestGuid = ASURA_GUID_UNREGISTERED;

                Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xIt = pxSquad->GetMemberCollection().BeginIteration();
                while (xIt.IsIterating()) {

                    const Sniper2_SquadMember *pxMember = xIt.GetData();
                    if (pxMember != NULL) {

                        float fDistanceSq = (pxMember->GetPosition() - GetPosition()).MagnitudeSquared();

                        if (fDistanceSq < fBestDistanceSq) {

                            fBestDistanceSq = fDistanceSq;
                            uBestGuid = pxMember->GetGuid();
                        }
                    }
                    xIt.Next();
                }

                if (uBestGuid != ASURA_GUID_UNREGISTERED) {

                    if (fBestDistanceSq < 225.0f) {

                        Sniper2_ServerEntity_Actor *pxSeeingActor = Sniper2_ServerEntity_Actor::FindEntity(uBestGuid);

                        if (pxSeeingActor != NULL) {

                            pxSeeingActor->PlayDialogue(DIALOGUE_TYPE_OTHER_SPOT_ALLY_DEATH);
                        }
                    }
                }
            }
        }
    }
}

// match: 0x0157F530
// Sniper2_ServerEntity_Actor::ShouldTankCommanderTakeDamage
bool Sniper2_ServerEntity_Actor::ShouldTankCommanderTakeDamage(const Sniper2_EntityDamage_RequestVictim &xDamage, bool bIsExplosive)
{
    Sniper2_ServerVehicle_Tank *pxTank = Sniper2_ServerVehicle_Tank::FindEntity(GetParentGuid());

    if (pxTank != NULL) {

        if (bIsExplosive && xDamage.GetDamageType() != 0xEE9A8F4C) {

            Asura_Vector_3 xPoI;
            xDamage.GetPointOfImpact(xPoI);
            Asura_Vector_3 xDirectionToPoI = xPoI - GetPosition();
            xDirectionToPoI.Normalise();
            Asura_Vector_3 xNormal(0.0f, 1.0f, 0.0f);
            float fDot = xPoI * xNormal;

            if (fDot < 0.0f) {

                return false;
            }
        }

        if (!pxTank->GetIsCommanderEmerged() && bIsExplosive) {

            return false;
        }
    }

    return true;
}
// match: 0x0157F810
bool Sniper2_ServerEntity_Actor::ShouldTakeDamage(const Sniper2_EntityDamage_RequestVictim &xDamage)
{
    unsigned int uAttackerGuid = xDamage.GetAttackerGuid();
    if (xDamage.GetParentGuid() != ASURA_GUID_UNREGISTERED) {

        uAttackerGuid = xDamage.GetParentGuid();
    }



    if (!Sniper2_Settings::GetFriendlyFire() && (Sniper2_Settings::IsTeamGameType(SNIPER2_GAMETYPE_SOLO) || Sniper2_Settings::IsCoop()) && uAttackerGuid != GetGuid()) {

        Sniper2_ServerEntity_PlayerInfo *pxOurInfo = Sniper2_ServerEntity_PlayerInfo::FindEntity(GetPlayerInfoGuid());
        if (pxOurInfo != NULL) {

            Sniper2_ServerEntity_PlayerInfo *pxAttackerInfo = NULL;

            Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(uAttackerGuid);
            if (pxActor != NULL) {

                pxAttackerInfo = Sniper2_ServerEntity_PlayerInfo::FindEntity(pxActor->GetPlayerInfoGuid());

                if (pxAttackerInfo != NULL) {

                    if (pxAttackerInfo->GetMultiplayerTeam() == pxOurInfo->GetMultiplayerTeam()) {

                        return false;
                    }
                }
            }
        }
    }




    if (IsAIActor() && xDamage.GetAttackerGuid() != GetGuid()) {

        Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(xDamage.GetAttackerGuid());


        if (pxActor != NULL && pxActor->IsAIActor() && GetAllegianceBPHashID() == pxActor->GetAllegianceBPHashID()) {

            return false;
        }

        if (pxActor == NULL) {

            Sniper2_ServerEntity_Vehicle *pxVehicle = Sniper2_ServerEntity_Vehicle::FindEntity(xDamage.GetAttackerGuid());
            if (pxVehicle != NULL) {

                if (GetAllegianceBPHashID() == pxVehicle->GetAllegianceBPHashID()) {

                    return false;
                }
            }
        }
    }

    return PARENT::ShouldTakeDamage(xDamage);
}



// match: 0x0157FAD0
// Sniper2_ServerEntity_Actor::RegisterDamageAsKnowledge
void Sniper2_ServerEntity_Actor::RegisterDamageAsKnowledge(unsigned int uSourceGuid, float fDamageAmount, unsigned int uDamageType)
{
    if (GetProjectBrain() != NULL && GetProjectBrain()->IsActive()) {

        GetProjectBrain()->RegisterDamage(uSourceGuid, fDamageAmount, uDamageType);
    }
}
// match: 0x0157FB70
bool Sniper2_ServerEntity_Actor::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    return usClassification == SNIPER2_ENTITYCLASS_ACTOR ? true : PARENT::IsBaseOrDerivativeOf(usClassification);
}

// match: 0x0157FC10
// Sniper2_ServerEntity_Actor::GetProperty
bool Sniper2_ServerEntity_Actor::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const {
    switch (uProperty) {

        case 0x811D042A:
        {
            xValue = IsPlayer();
            return true;
            break;
        }
        case 0x119E3493:
        {
            Asura_Vector_3 xChestPos(Asura_Maths::ZeroVector3);

            GetChestPosition(xChestPos, true);

            xValue = xChestPos;

            return true;
            break;
        }
        case 0x48F62EFA:
        {
            Asura_Vector_3 xEyesPos(Asura_Maths::ZeroVector3);

            GetEyesPosition(xEyesPos, true);

            xValue = xEyesPos;

            return true;
            break;
        }
        case 0xC2631EDB:
        {
            Asura_Vector_3 xMuzPos(Asura_Maths::ZeroVector3);


            GetMarkerLocationFromHash(0x0001A7D2, &xMuzPos, NULL, true, -1, true);
            xValue = xMuzPos;

            return true;
            break;
        }
        case 0xF59BE7A6:
        {
            Asura_Enum_Wrapper xEnumWrapper;
            xEnumWrapper.m_iValue = GetStance();
            xEnumWrapper.m_uTypeHashID = 0x3E341F83;
            xValue = xEnumWrapper;

            return true;
            break;
        }
        case 0x313E17A8:
        {
            Asura_GuidAndUserData xGuid(m_uPlayerInitialGS2Node, AsuraEntityClass_GS2Node);
            xValue = xGuid;

            return true;
        }
        case 0xF0226B0D:
        {

            Asura_GuidAndUserData xGuid(GetOccupiedTurretGuid(), SNIPER2_ENTITYCLASS_TURRET);
            xValue = xGuid;
            return true;
        }
        case 0xBD989904:
        {

            Asura_GuidAndUserData xGuid(GetSquadGuid(), SNIPER2_ENTITYCLASS_SQUAD_INFANTRY);
            xValue = xGuid;
            return true;
        }
        case 0xBFF55F7C:
        {

            Asura_GuidAndUserData xGuid(GetCurrentAnchor(), SNIPER2_ENTITYCLASS_ANCHORPOINT);
            xValue = xGuid;
            return true;
        }
        case 0x57692A30:
        {

            xValue = GetIsInAnchor();
            return true;
        }
        case 0x17A2FCFC:
        {

            xValue = IsAiming();
            return true;
        }
        case 0xEA2890DC:
        {

            if (IsPlayer()) {

                Sniper2_CoverState eState = GetCoverState();





                xValue = eState != SNIPER2_COVER_NONE && eState != SNIPER2_COVER_EMERGED_TOP && eState != SNIPER2_COVER_EMERGED_LEFT && eState != SNIPER2_COVER_EMERGED_RIGHT && eState != SNIPER2_COVER_END_EXIT && eState != SNIPER2_COVER_BEGIN_ENTER;

            } else {
                xValue = false;
                if (GetProjectBrain() != NULL) {


                    unsigned int uCurrentCoverpoint;
                    Asura_Any_Type xCoverAny;

                    if (GetProjectBrain()->GetProperty(0x294716CA, xCoverAny, Asura_Any_Type::s_xEmpty) && xCoverAny.CopyTo(uCurrentCoverpoint) && uCurrentCoverpoint != ASURA_GUID_UNREGISTERED) {

                        Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(GetGuid());
                        if (pxClient != NULL && pxClient->GetMovementSystem() != NULL && pxClient->GetMovementSystem()->GetCurrentMove() != NULL) {

                            const unsigned int uHash = pxClient->GetMovementSystem()->GetCurrentMove()->GetHash();

                            xValue = uHash == Sniper2_Move_AICover_InHigh::GetStaticHash() || uHash == Sniper2_Move_AICover_In::GetStaticHash();
                        }
                    }
                }
            }

            return true;
        }
        default:
        {

            if (PARENT::GetProperty(uProperty, xValue, xAdditionalData)) {

                return true;

            } else {



                if (GetSquadGuid() != ASURA_GUID_UNREGISTERED) {

                    Sniper2_ServerEntity_Squad *pxSquad = Sniper2_ServerEntity_Squad::FindEntity(GetSquadGuid());
                    if (pxSquad != NULL) {

                        if (pxSquad->GetProperty(uProperty, xValue, Asura_Guid_Wrapper(GetGuid()))) {

                            return true;
                        }
                    }
                }
            }

            return false;
        }
    }
}
// match: 0x01580610
bool Sniper2_ServerEntity_Actor::SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &xAdditionalData)
{
    switch (uProperty) {

        case 0xF59BE7A6:
        {


            if (GetStance() == SNIPER2_INCAPACITATED) { return true; }

            Asura_Enum_Wrapper xEnumWrapper;
            if (xValueToSet.CopyTo(xEnumWrapper)) {

                SetStance(static_cast<Sniper2_ActorStance>(xEnumWrapper.m_iValue), NULL, false);
                return true;

            } else {

                return false;
            }
        }
        case 0x17A2FCFC:
        {

            bool bAiming;
            if (xValueToSet.CopyTo(bAiming)) {

                SetAiming(bAiming);
                return true;
            }
            return false;
        }
        default:
        {

            return PARENT::SetProperty(uProperty, xValueToSet, xAdditionalData);
        }
    }
}

// match: 0x015807C0
// Sniper2_ServerEntity_Actor::EnumerateProperties
void Sniper2_ServerEntity_Actor::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    PARENT::EnumerateProperties(xEnumerator);

    Asura_Vector_3 xChestPos(Asura_Maths::ZeroVector3);
    GetChestPosition(xChestPos, true);

    Asura_Vector_3 xEyesPos(Asura_Maths::ZeroVector3);
    GetEyesPosition(xEyesPos, true);

    Asura_Vector_3 xMuzPos(Asura_Maths::ZeroVector3);
    GetMarkerLocationFromHash(0x0001A7D2, &xMuzPos, NULL, true, -1, false);





    xEnumerator.Enumerate(0x119E3493, xChestPos, 3, 1, "Chest Position", "The chest position of the owner actor.");



    xEnumerator.Enumerate(0x48F62EFA, xEyesPos, 3, 1, "Eyes Position", "The eyes position of the owner actor.");



    xEnumerator.Enumerate(0xC2631EDB, xMuzPos, 3, 1, "Muzzle Position", "The owner's weapon's muzzle position.");


    xEnumerator.Enumerate(0xF59BE7A6, Asura_Enum_Wrapper(0, 0x3E341F83), 3, 3, "Actor Stance", "The Actors current stance.");


    xEnumerator.Enumerate(0x17A2FCFC, false, 3, 3, "Is Aiming", "Whether the actor is aiming-down-sights or firing-from-hip.");


    xEnumerator.Enumerate(0xEA2890DC, false, 3, 1, "Is In Cover", "Whether the actor is currently in cover.");

    Asura_GuidAndUserData xGuid(m_uPlayerInitialGS2Node, AsuraEntityClass_GS2Node);


    xEnumerator.Enumerate(0x313E17A8, xGuid, 3, 1, "Player GS2 Node", "Initial GS2 node to use when a player is temporarily converted to an AI.");


    xEnumerator.Enumerate(0xF0226B0D, Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_TURRET), 3, 1, "Mounted Turret", "The turret this actor is mounted on.\n");


    xEnumerator.Enumerate(0xBD989904, Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_SQUAD_INFANTRY), 3, 1, "Squad", "The squad this actor is a member of.\n");



    xEnumerator.Enumerate(0xBFF55F7C, Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_ANCHORPOINT), 3, 1, "Anchor Point", "The anchor point this actor is currently assigned to.\n");

    xEnumerator.Enumerate(0x57692A30, false, 3, 1, "Is In Anchor", "Whether the actor is currently inside his assigned anchor point.\n");
}
// match: 0x015810F0
// Sniper2_ServerEntity_Actor::IsRagdoll
bool Sniper2_ServerEntity_Actor::IsRagdoll() const
{
    const Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(GetGuid());
    if (pxClient != NULL) {

        return pxClient->IsRagdoll();
    }

    return false;
}

// match: 0x01581190
void Sniper2_ServerEntity_Actor::Update() {
    if (m_bDeadBodyFailedPlacement) {

        SetThisAndClientsAsDestroyed();
        return;
    }


    if (m_bPlayerOnGS2 && m_bPlayerGS2Finished) {


        m_bPlayerGS2Finished = false;
        Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_CONVERT_AI_TO_PLAYER, 0, 0, NULL);
        Send(pxMessage, GetGuid());
    }

    const Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(GetGuid());




    if (pxClient != NULL && pxClient->GetOccupiedTurretGuid() != GetOccupiedTurretGuid()) {

        if (!pxClient->IsMounting() && !pxClient->IsDismounting()) {

            SetOccupiedTurretGuid(pxClient->GetOccupiedTurretGuid());
        }
    }

    if (IsAIActor()) {




        bool bIsIdle = !IsMounted();
        SetIdleForFidget(bIsIdle);


        if (pxClient != NULL && pxClient->GetStealthKillerGuid() != ASURA_GUID_UNREGISTERED && !IsDead()) {













            Sniper2_EntityDamage_RequestVictim xDamage(0xD2C22890, 0, GetMaxHealth(), pxClient->GetStealthKillerGuid(), 0, Asura_Timers::GetServerAbsoluteTime(), GetGuid(), Asura_Maths::ZeroVector3, Asura_Vector_3(0.0f, 0.0f, 1.0f), Asura_Vector_3(0.0f, -1.0f, 0.0f), 0, 0, true, 0.0f, -1, ASURA_GUID_UNREGISTERED, -1, false, -1, false, false, false, false, 0);

            TakeDamageExtended(xDamage, false, true);
        }
    }

    if (IsDead()) {

        if (IsMounted()) {

            SetOccupiedTurretGuid(ASURA_GUID_UNREGISTERED);
        }

        if (pxClient != NULL) {


            const Sniper2_Actor_AnimationHandler *pxAnimHandler = pxClient->GetAnimationHandler();
            if (pxAnimHandler == NULL || pxClient->IsRagdoll()) {

                if (m_pxPhysicsObjectHandler != NULL) {

                    delete m_pxPhysicsObjectHandler;
                    m_pxPhysicsObjectHandler = NULL;
                    m_pxDynamicObject = NULL;
                }

                TeleportTo(pxClient->GetCurrentPosition(), pxClient->GetCurrentOrientation(), false);
            }


            if (!m_bDroppedWeapon && pxClient->HasDroppedWeapon()) {

                m_bDroppedWeapon = true;
                Sniper2_InventoryGroup_Weapons *pxWeaponGroup = static_cast<Sniper2_InventoryGroup_Weapons *>(m_pxInventorySystem->GetGroup(0xD0CDC21C));
                if (pxWeaponGroup != NULL) {


                    unsigned int uCurrentWeaponHash = pxWeaponGroup->GetCurrentItem();
                    Sniper2_InventoryItem_Weapon::WeaponLocationType eDropFrom = Sniper2_InventoryItem_Weapon::LT_RIGHTHAND;
                    if (IsIncapacitated()) {

                        eDropFrom = Sniper2_InventoryItem_Weapon::LT_HOLSTERED;
                    }

                    DropWeaponPickup(uCurrentWeaponHash, false, eDropFrom);
                }
            }
        }
    }

    UpdateLoudestSound();
    UpdateMovement();
    UpdateMovementSoundsForAI();

    if (m_pxGhostImageHandler == NULL && IsPlayer()) {

        if (pxClient != NULL && pxClient->GetAnimation() != NULL) {

            m_pxGhostImageHandler = new Sniper2_Actor_GhostImageHandler(GetGuid());
        }
    } else if (m_pxGhostImageHandler != NULL) {

        m_pxGhostImageHandler->Update();
    }

    if (m_pxInventorySystem != NULL) {

        m_pxInventorySystem->Update();
    }

    PARENT::Update();



    if (IsAIActor() && Sniper2_Settings::IsMultiPlayer()) {

        if ((pxClient == NULL || pxClient->IsRagdoll() || !pxClient->IsEntityActive())
            && !Sniper2_Settings::GetIsGameEnding()) {

            bool bAllowToRespawn = false;
            Sniper2_ClientEntity_PlayerInfo *pxPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(GetPlayerInfoGuid());

            if (pxPlayerInfo != NULL) {

                bAllowToRespawn = pxPlayerInfo->GetAllowToRespawn();
            }

            if (Sniper2_Settings::IsMultiPlayer() && bAllowToRespawn) {


                if (m_fRespawnTimer > 0.0f) {

                    bAllowToRespawn = false;
                    m_fRespawnTimer = Asura_Maths::Max(m_fRespawnTimer - Asura_Timers::GetGameTimeSlice(), 0.0f);
                }
            }


            if (bAllowToRespawn) {

                SendActorCreateMessage(true);
                m_fRespawnTimer = 1.0f;
            }
        }
    }


    if (m_bRestoreHealth) {

        RestoreHealth();
    }


    if (IsPlayer() && !IsDead() && !IsIncapacitated()) {

        RegenHealth();
    }

    if (m_fInvulnerabilityTimer > 0.0f) {

        m_fInvulnerabilityTimer -= Asura_Timers::GetGameTimeSlice();
        m_fInvulnerabilityTimer = Asura_Maths::Max(m_fInvulnerabilityTimer, 0.0f);
    }

    if (IsIncapacitated() && !IsDead() && !IsBeingResuscitated() && !IsBeingRescued()) {


        m_fIncapacitatedTimer -= Asura_Timers::GetGameTimeSlice();
        if (m_fIncapacitatedTimer < 0.0f) {















            Sniper2_EntityDamage_RequestVictim xDamage(0, 0, 1000.0f, m_uLastAttacker, 0, Asura_Timers::GetServerAbsoluteTime(), m_uLastAttacker, Asura_Maths::ZeroVector3, Asura_Vector_3(0.0f, 0.0f, 1.0f), Asura_Vector_3(0.0f, 1.0f, 0.0f), 0, 0, false, 0.0f, -1, ASURA_GUID_UNREGISTERED, -1, false, -1, false, false, false, false, 0);

            TakeDamageExtended(xDamage, false, true);
            m_fIncapacitatedTimer = 0.0f;
        }
    }

    UpdateAINearMiss();

    UpdateResuscitation();

    FillCollisionAvoidanceData();


    if (dvs_bRenderPosAndOri) {

        Asura_DebugLineRender::AddAxis(GetPosition(), GetOrientation(), 0.7f, 0.6f);
    }


    if (GetCurrentAnchor() != ASURA_GUID_UNREGISTERED) {

        Sniper2_ServerEntity_AnchorPoint *pxAnchor = Sniper2_ServerEntity_AnchorPoint::FindEntity(GetCurrentAnchor());

        if (pxAnchor != NULL) {

            m_bIsInAnchor = pxAnchor->Contains(GetPosition());
        }
    }

    UpdateCurrentMarkupVolume();

    if (m_bUpdatingDeadPosition) {

        m_xDeadPos = GetPosition();
        m_xDeadOri = GetOrientation();

        m_bDeadBodyHasBeenMoved = true;

        if (pxClient != NULL) {

            if (pxClient->IsRagdoll()) {

                m_bUpdatingDeadPosition = !pxClient->IsRagDollAsleep();




                const Asura_Physics_Ragdoll *pxRagdoll = pxClient->GetRagdollWrapper()->GetPhysicsRagdollPointer();
                Asura_Vector_3 xRenderPos;
                pxRagdoll->GetRenderingPosition(xRenderPos);
                Asura_Vector_3 xChestPos;
                GetChestPosition(xChestPos, true);
                Asura_Vector_3 xForward = xRenderPos - xChestPos;
                if (xForward.ApproximatelyEquals(Asura_Maths::ZeroVector3, 0.000001f)) { // RULE-EXCEPTION: R17, the target jumps over an empty branch here (its code was compiled out)




                } else {
                    xForward.Normalise();
                    Asura_Vector_3 xDown(0.0f, 1.0f, 0.0f);
                    Asura_Vector_3 xRight = xDown ^ xForward;
                    if (xRight.ApproximatelyEquals(Asura_Maths::ZeroVector3, 0.000001f)) {



                        Asura_Vector_3 xCol1 = m_xDeadOri.GetColumn1();
                        m_xDeadOri.SetColumn1(-m_xDeadOri.GetColumn2());
                        m_xDeadOri.SetColumn2(xCol1);

                    } else {
                        xRight.Normalise();
                        xDown = xForward ^ xRight;
                        m_xDeadOri.SetColumn0(xRight);
                        m_xDeadOri.SetColumn1(xDown);
                        m_xDeadOri.SetColumn2(xForward);
                    }
                }

            } else {


                const Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = pxClient->GetAnimationHandler();

                m_bUpdatingDeadPosition = pxAnimHandler != NULL && (pxAnimHandler->AreAnyFlinchPlaying() || static_cast<const Sniper2_Actor_AnimationHandler *>(pxAnimHandler)->IsDeathAnimPlaying());
            }

        } else {

            m_bUpdatingDeadPosition = false;
        }
    }


    if (m_pxDynamicObject == NULL && !m_bSkipUpdatingCheck && !m_bUpdatingDeadPosition && (m_bDeadBody || (GetHealth() == 0.0f && m_bDroppedWeapon))) {

        StopUpdating();
    }
}


// match: 0x01582AA0
// Sniper2_ServerEntity_Actor::UpdateLoudestSound
void Sniper2_ServerEntity_Actor::UpdateLoudestSound()
{
    if (m_bIsPlayer) {



        Asura_ConstIterator_List<Asura_Collection_LinkedList<Axon_Project_Sound_Registry::ProjectSoundEntry *>, Axon_Project_Sound_Registry::ProjectSoundEntry *, Asura_CollectionNode_DoublyLinkedList_Base<Axon_Project_Sound_Registry::ProjectSoundEntry *> > xSoundEntryIter = Axon_Project_System::GetProjectSoundRegistry()->GetEntries().BeginIteration();

        float fCurrentVolume = 0.0f;
        m_uLoudestSound = AXON_SOUND_TYPE_NO_TYPE;

        while (xSoundEntryIter.IsIterating()) {

            const Axon_Project_Sound_Registry::ProjectSoundEntry *pxEntry = xSoundEntryIter.GetData();
            xSoundEntryIter.Next();


            if (pxEntry->m_uSourceGuid != GetGuid()) {

                continue;
            }

            if (pxEntry->m_fRange >= fCurrentVolume) {





                if (pxEntry->m_uSoundType == SNIPER2_SOUND_TYPE_LOUD_FOOTSTEP || pxEntry->m_uSoundType == SNIPER2_SOUND_TYPE_SNIPER_FIRE || pxEntry->m_uSoundType == AXON_SOUND_TYPE_GUNFIRE || pxEntry->m_uSoundType == AXON_SOUND_TYPE_FOOTSTEP) {

                    fCurrentVolume = pxEntry->m_fRange;
                    m_uLoudestSound = pxEntry->m_uSoundType;
                }
            }
        }
    }
}
// match: 0x01582C50
void Sniper2_ServerEntity_Actor::AllowAllSounds(bool bAllow)
{

    Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true);
    while (!xIt.Done()) {

        const Sniper2_ServerEntity_PlayerInfo *pxPlayer = xIt.GetCurrent();
        xIt.Next();

        Sniper2_ServerEntity_Actor *pxPlayerEntity = pxPlayer->GetPuppet();
        if (pxPlayerEntity != NULL) {

            pxPlayerEntity->m_bAllowAllSounds = bAllow;
        }
    }
}
// match: 0x01582D40
void Sniper2_ServerEntity_Actor::UpdateMovementSoundsForAI()
{
    float fVelocity = GetVelocity().MagnitudeSquared();

    if (fVelocity > 1.0f) {

        m_fMovementNoiseUpdateTimer -= Asura_Timers::GetGameTimeSlice();

        if (m_fMovementNoiseUpdateTimer <= 0.0f) {

            m_fMovementNoiseUpdateTimer += 0.1f;
            RegisterMovementSoundsForAI();
        }

        m_fMovementNoiseCooldownTimer = dvs_fMovementNoiseTime;

    } else if (m_fMovementNoiseCooldownTimer > 0.0f) {

        m_fMovementNoiseCooldownTimer -= Asura_Timers::GetGameTimeSlice();

    } else {

        m_fMovementNoiseUpdateTimer = dvs_fMovementNoiseTime;
    }
}
// match: 0x01582ED0
void Sniper2_ServerEntity_Actor::RegisterMovementSoundsForAI()
{
    float fFootstepRange = 0.0f;
    bool bRegister = false;
    unsigned int uSoundType = AXON_SOUND_TYPE_FOOTSTEP;

    if (GetMovementSpeed() == SNIPER2_MOVESPEED_MEDIUM) {

        fFootstepRange = Axon_Project_System::GetFootstepSoundRangeMed();
        bRegister = true;

    } else if (GetMovementSpeed() == SNIPER2_MOVESPEED_FAST) {

        fFootstepRange = Axon_Project_System::GetFootstepSoundRangeHigh();
        uSoundType = SNIPER2_SOUND_TYPE_LOUD_FOOTSTEP;
        bRegister = true;
    }

    if (IsCrouching() || IsProned() || (IsPlayer() && Sniper2_Cheat_System::IsCheatActive(0x16635532))) {

        bRegister = false;
    }

    if (bRegister) {

        Asura_Vector_3 xPosition(GetPosition());






        Axon_Project_System::RegisterSound(GetGuid(), &xPosition, uSoundType, fFootstepRange);
    }
}
// match: 0x01583130
bool Sniper2_ServerEntity_Actor::GetExplosionHitPosition(Asura_Vector_3 &xLocation, float &fBSRadius) const
{
    if (PARENT::GetExplosionHitPosition(xLocation, fBSRadius)) {

        GetChestPosition(xLocation, false);
        return true;
    }
    return false;
}
// match: 0x015831B0
void Sniper2_ServerEntity_Actor::PlayDialogue(Sniper2_ServerEntity_Actor::DialogueType eDialogueType)
{

    if (Asura_Render::GetCutsceneHasCameraControl()) {

        return;
    }

    if (Sniper2_Game_Core::IsBulletCamActive()) {

        return;
    }

    if (IsPlayer()) {

        return;
    }

    if (IsAISniper() && eDialogueType != DIALOGUE_TYPE_OTHER_PAIN && eDialogueType != DIALOGUE_TYPE_OTHER_DEATH) {

        return;
    }

    if (IsDead() && eDialogueType != DIALOGUE_TYPE_OTHER_DEATH) {

        return;
    }

    if (eDialogueType >= DIALOGUE_TYPE_MAX_TYPES) {

        ASURA_ASSERTF(false, " Sniper2_ServerEntity_Actor::PlayDialogue - Dialogue type out of range ");
    }

    Asura_Blueprint *pxDialogueBP = Asura_Blueprint_System::GetBlueprintByHashID(0xF20FD9D8, m_uDialogBlueprintHashID);

    if (pxDialogueBP != NULL) {

        unsigned int uDialogueEventHashID = pxDialogueBP->GetParameterAsHash(s_auDialogueHashIDs[eDialogueType], 0);

        if (uDialogueEventHashID != 0) {

            if (eDialogueType == DIALOGUE_TYPE_OTHER_DEATH) {

                m_bHasPlayedDeathDialogue = true;
            }

            bool bForcePlay = false;

            if (eDialogueType == DIALOGUE_TYPE_OTHER_PAIN || eDialogueType == DIALOGUE_TYPE_OTHER_DEATH) {

                bForcePlay = true;
            }

            PARENT::PlayDialogue(uDialogueEventHashID, bForcePlay);
        }
    }

    m_eLastDialogueType = eDialogueType;
}
// match: 0x015833E0
bool Sniper2_ServerEntity_Actor::IsHostileToPlayer(bool bCheckAlive) const
{
    if (IsPlayer()) { return false; }

    const bool bHasWeapon = GetCurrentWeapon() != NULL;

    const bool bIsActive = IsEntityActive();

    const bool bIsHostile = Sniper2_Game_Core::GetPlayerActor() != NULL ? Sniper2_Game_Core::GetPlayerActor()->GetAllegianceBPHashID() != GetAllegianceBPHashID() : true;

    return bHasWeapon && bIsActive && bIsHostile;
}
// match: 0x01583530
void Sniper2_ServerEntity_Actor::MakePlayer(unsigned int uPlayerGuid)
{
    if (uPlayerGuid == m_uPlayerInfoGuid) {

        return;
    }

    if (GetBrain() != NULL && !m_bPlayerOnGS2) {

        ShutdownAndDestroyBrain();
    }

    if (m_pxInventorySystem != NULL) {

        m_pxInventorySystem->SetAsSlave();
    }

    if (m_bPlayerOnGS2) {


        if (m_pxDynamicObject == NULL) {

            const Sniper2_Collision_Descriptor *pxCollDesc = GetDefaultCollisionDescriptor();
            if (pxCollDesc != NULL) {

                const Asura_Collision_Object *pxCollObj = pxCollDesc->GetCollisionBox();
                ASURA_ASSERT(pxCollObj, "No default collision object for actor, physics won't be set up");
                if (pxCollObj != NULL) {

                    m_usFlagsToIgnore |= 0x0800;
                    m_pxPhysicsObjectHandler = new Sniper2_Actor_PhysicsObjectHandler(GetGuid(),
                        Sniper2_Actor_PhysicsObjectHandler::TYPE_PLAYER,
                        *pxCollObj,
                        Sniper2_Actor_PhysicsObjectHandler::GetActorCollisionProxy(GetClassification(), m_bIsPlayer), m_usFlagsToIgnore);
                    m_pxDynamicObject = m_pxPhysicsObjectHandler->GetPhysicsObject();
                    m_pxDynamicObject->SetGravityScale(2.0f);
                    m_pxDynamicObject->SetActorsDontPushMe(true);
                    m_pxDynamicObject->SetActorDontPushActors(true);
                    m_pxDynamicObject->TeleportTo(GetPosition());
                    m_pxDynamicObject->SetOrientation(GetOrientation(), false);
                    m_pxPhysicsObjectHandler->SetOrientationPassedIntoPhysics(GetOrientation());

                    m_pxDynamicObject->SetCollisionGroups(2);
                    m_pxDynamicObject->SetCollisionGroupsToCollideWith(~24u);
                }
            }
        }

    } else {


        if (m_pxPhysicsObjectHandler != NULL) {

            delete m_pxPhysicsObjectHandler;
            m_pxPhysicsObjectHandler = NULL;
            m_pxDynamicObject = NULL;
        }
    }

    SetEntityActive(true);

    m_bIsPlayer = true;

    m_uPlayerInfoGuid = uPlayerGuid;



    if (!m_bSentPlayerInitialiseMessage) {

        SendPlayerInitialiseMessage();
    }
}
// match: 0x01583AA0
void Sniper2_ServerEntity_Actor::MakeAI(unsigned int uPlayerInfoGuid)
{
    m_bIsPlayer = false;

    if (uPlayerInfoGuid != ASURA_GUID_UNREGISTERED) {

        if (uPlayerInfoGuid == m_uPlayerInfoGuid) {

            return;
        }
    }

    m_uPlayerInfoGuid = uPlayerInfoGuid;








    if (m_pxPhysicsObjectHandler == NULL) {

        const Sniper2_Collision_Descriptor *pxCollDesc = GetDefaultCollisionDescriptor();
        if (pxCollDesc != NULL) {

            const Asura_Collision_Object *pxCollObj = pxCollDesc->GetCollisionBox();
            ASURA_ASSERT(pxCollObj, "No default collision object for actor, physics won't be set up");
            if (pxCollObj != NULL) {

                m_usFlagsToIgnore &= ~0x0800;
                m_pxPhysicsObjectHandler = new Sniper2_Actor_PhysicsObjectHandler(GetGuid(), Sniper2_Actor_PhysicsObjectHandler::TYPE_FREE_AI, *pxCollObj, Sniper2_Actor_PhysicsObjectHandler::GetActorCollisionProxy(GetClassification(), false), m_usFlagsToIgnore);
                m_pxDynamicObject = m_pxPhysicsObjectHandler->GetPhysicsObject();
                m_pxDynamicObject->SetGravityScale(2.0f);
                m_pxDynamicObject->SetActorsDontPushMe(true);
                m_pxDynamicObject->SetActorDontPushActors(true);
                m_pxDynamicObject->SetPolyFlagsToReturnForActorCollision(0x0080);
                m_pxDynamicObject->SetInvMass(1.0f / 80.0f);
                m_pxDynamicObject->SetReportEnvironmentCollisions(true);
            }
        }

    } else {

        const Sniper2_Collision_Descriptor *pxCollDesc = GetDefaultCollisionDescriptor();
        if (pxCollDesc != NULL) {

            const Asura_Collision_Object *pxCollObj = pxCollDesc->GetCollisionBox();
            ASURA_ASSERT(pxCollObj, "Actor has no default collision object, physics won't be set up");
            if (pxCollObj != NULL) {

                m_usFlagsToIgnore &= ~0x0800;
                m_pxPhysicsObjectHandler->Reset(Sniper2_Actor_PhysicsObjectHandler::TYPE_FREE_AI, *pxCollObj, Sniper2_Actor_PhysicsObjectHandler::GetActorCollisionProxy(GetClassification(), false), m_usFlagsToIgnore);
            }
        }
    }

    if (m_pxInventorySystem != NULL) {

        m_pxInventorySystem->SetAsSlave();
    }
}
// match: 0x01583ED0
void Sniper2_ServerEntity_Actor::DisconnectPlayer()
{
    m_uPlayerInfoGuid = ASURA_GUID_UNREGISTERED;
}
// match: 0x01583F20
bool Sniper2_ServerEntity_Actor::IsControlledByAnyPlayer() const
{
    if (m_uPlayerInfoGuid == ASURA_GUID_UNREGISTERED) { return false; }

    const Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = Sniper2_ServerEntity_PlayerInfo::FindEntity(m_uPlayerInfoGuid);
    if (pxPlayerInfo != NULL && pxPlayerInfo->GetPuppetGuid() == GetGuid()) {

        return true;

    } else {

        return false;
    }
}
// match: 0x01583FE0
void Sniper2_ServerEntity_Actor::BeforeDeath(unsigned int uAttackerID)
{
    Sniper2_Inventory_Item *pxItem = GetInventorySystem() != NULL ? GetInventorySystem()->GetCurrentItem(0xD0CDC21C) : NULL;
    if (pxItem != NULL) {

        pxItem->RequestDeactivation(true, 0);
    }

    Sniper2_ServerEntity_Actor *pxAttackerActor = Sniper2_ServerEntity_Actor::FindEntity(uAttackerID);

    if (pxAttackerActor != NULL && pxAttackerActor->IsPlayer()) {

        if (GetProjectBrain() != NULL) {

            if (GetProjectBrain()->GetActorToRescueGuid() != ASURA_GUID_UNREGISTERED) {

                Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_TRIGGER_REWARD_EVENT, sizeof(Asura_Message_TriggerRewardEvent), 0, NULL);
                if (pxMessage != NULL) {

                    Asura_Message_TriggerRewardEvent *pxData = static_cast<Asura_Message_TriggerRewardEvent *>(pxMessage->GetData());
                    pxData->SetEventHash(0x0EF70C21);
                    pxMessage->UseGuaranteedDelivery();
                    Send(pxMessage, uAttackerID);
                }
            }
            if (GetProjectBrain()->GetAlertState() == SNIPER2_ALERT_STATE_PASSIVE) {

                Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_TRIGGER_REWARD_EVENT, sizeof(Asura_Message_TriggerRewardEvent), 0, NULL);
                if (pxMessage != NULL) {

                    Asura_Message_TriggerRewardEvent *pxData = static_cast<Asura_Message_TriggerRewardEvent *>(pxMessage->GetData());
                    pxData->SetEventHash(0x4BD0487B);
                    pxMessage->UseGuaranteedDelivery();
                    Send(pxMessage, uAttackerID);
                }
            }
        }
    }

    PARENT::BeforeDeath(uAttackerID);
}
// match: 0x01584230
void Sniper2_ServerEntity_Actor::MakeDead()
{
    if (GetIsTruckDriver() || GetIsCarDriver()) {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_STOP_VEHICLE, sizeof(Sniper2_Message_StopVehicle), 0, NULL);

        Sniper2_Message_StopVehicle *pxData = static_cast<Sniper2_Message_StopVehicle *>(pxMessage->GetData());

        if (pxData != NULL) {

            pxData->SetWasSentFromCode(true);
        }

        pxMessage->SetToGuid(GetVehicleGuid());
        pxMessage->SetFromGuid(GetGuid());
        Asura_Network::Send(pxMessage, true, true);

        Sniper2_ServerEntity_Vehicle *pxVehicle = Sniper2_ServerEntity_Vehicle::FindEntity(GetVehicleGuid());

        if (pxVehicle != NULL && !pxVehicle->IsVehicleDestroyed()) {

            pxVehicle->DismountAllPassengers();
        }
    }


    if (GetBrain() != NULL) {

        SetBrainActive(false);
    }


    if (m_bRestoreHealth) {

        m_bRestoreHealth = false;
        m_fHealthRestoreAmount = 0.0f;
        m_fHealthTimer = 0.0f;
    }

    m_xDeadPos = GetPosition();
    m_xDeadOri = GetOrientation();
    m_bUpdatingDeadPosition = true;

    PARENT::MakeDead();
}
// match: 0x015845D0
void Sniper2_ServerEntity_Actor::SetOrientation(const Asura_Matrix_3x3 &xOrientation)
{

    PARENT::SetOrientation(xOrientation);

    if (m_pxPhysicsObjectHandler != NULL) {

        m_pxPhysicsObjectHandler->ResetUsingWorldSpaceOrientation(xOrientation);
    }
}

// match: 0x01584660
// Sniper2_ServerEntity_Actor::TeleportTo
void Sniper2_ServerEntity_Actor::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformClients)
{

    PARENT::TeleportTo(xPosition, xOrientation, bInformClients);

    if (m_pxPhysicsObjectHandler != NULL) {

        m_pxPhysicsObjectHandler->ResetUsingWorldSpaceOrientation(xOrientation);
    }

    if (GetBrain() != NULL) {





        GetProjectBrain()->ResetMovementDirection();
        GetProjectBrain()->ResetOrientationToActorOrientation();
    }
}
// match: 0x01584750
void Sniper2_ServerEntity_Actor::GetEyesPosition(Asura_Vector_3 &xPosition, const bool bUseCachedData) const
{
    const Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(GetGuid());

    if (pxClient != NULL) {

        pxClient->GetEyesPosition(xPosition, bUseCachedData);

    } else {

        xPosition = GetPosition();

        Sniper2_ClientEntity_Actor::GetApproximateEyesPosition(NULL, GetOrientation(), xPosition);
    }
}
// match: 0x01584870
void Sniper2_ServerEntity_Actor::GetChestPosition(Asura_Vector_3 &xPosition, const bool bUseCachedData) const
{
    const Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(GetGuid());

    if (pxClient != NULL) {

        pxClient->GetChestPosition(xPosition, bUseCachedData);

    } else {

        xPosition = GetPosition();

        Sniper2_ClientEntity_Actor::GetApproximateChestPosition(NULL, GetOrientation(), xPosition);
    }
}
// match: 0x01584990
void Sniper2_ServerEntity_Actor::InitialiseInventoryFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    m_xActorLoadout.SetLoadoutBP(xBlueprint.GetParameterAsHash(0x1410F8A8, 0));
}
// match: 0x01584A50
// Sniper2_ServerEntity_Actor::SetupInventory
void Sniper2_ServerEntity_Actor::SetupInventory()
{
    if (Sniper2_Game::IsRestartFromCheckpoint()) return; // RULE-EXCEPTION: R17, the original opens no scope here (the ucIgnore scope number)

    if (m_pxInventorySystem == NULL) {

        ASURA_ASSERT(false, "Failed to create inventory-system for this server-side actor.");
        return;
    }

    m_pxInventorySystem->Reset();

    const Asura_Blueprint *pxLoadoutBP = NULL;

    if (m_xActorLoadout.GetLoadoutBP() != 0) {

        pxLoadoutBP = Asura_Blueprint_System::GetBlueprintByHashID(0x1410F8A8, m_xActorLoadout.GetLoadoutBP());
    }


    Sniper2_AmmoStore *pxAmmoStore = m_pxInventorySystem->GetAmmoStore();
    ASURA_ASSERT(pxAmmoStore, "Can't find Ammo Store");
    if (pxAmmoStore != NULL) {

        pxAmmoStore->ClearAllAmmoTypes();
    }




    Sniper2_InventoryGroup_Weapons *pxWeaponGroup = new Sniper2_InventoryGroup_Weapons(*m_pxInventorySystem, 0xD0CDC21C);
    if (pxWeaponGroup != NULL) {

        for (unsigned int u = 0; u < 4; ++u) {

            if (pxLoadoutBP != NULL) {

                unsigned int uWeaponHash = 0;



                if (m_xActorLoadout.GetOverridesSet()) {

                    if (u == 0) {

                        uWeaponHash = m_xActorLoadout.GetRifleOverrideBP();
                    }
                    if (u == 1) {

                        uWeaponHash = m_xActorLoadout.GetPistolOverrideBP();
                    }
                    if (u == 2) {

                        uWeaponHash = m_xActorLoadout.GetSMGOverrideBP();
                    }
                    if (u == 3) {

                        uWeaponHash = m_xActorLoadout.GetBinoculars();
                    }

                } else {

                    uWeaponHash = pxLoadoutBP->GetParameterAsHash(auSNIPER2_BLUEPRINT_PARAM_LOADOUT_WEAPON[u], 0);
                }


                if (uWeaponHash != 0) {

                    const Asura_Blueprint *pxWeaponDiff = Sniper2_Settings::GetDifficultyBPWeapon();
                    int iAmmoCount = pxLoadoutBP->GetParameterAsInt(auSNIPER2_BLUEPRINT_PARAM_LOADOUT_AMMO[u], -1);
                    if (u == 0) {

                        int iMaxAmmo = Sniper2_Blueprint_Helpers::GetParameterAsInt(pxWeaponDiff, 0xC9FDCC36, iAmmoCount);
                        if (iMaxAmmo < iAmmoCount) {

                            iAmmoCount = iMaxAmmo;
                        }
                    }
                    if (u == 2) {

                        const Asura_Blueprint *pxWeaponBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, uWeaponHash);
                        if (pxWeaponBP != NULL) {

                            int iMagSize = pxWeaponBP->GetParameterAsInt(0x1DFDA195, 10);
                            int iMaxMags = Sniper2_Blueprint_Helpers::GetParameterAsInt(pxWeaponDiff, 0x658C6EED, 1);
                            if (iMagSize * iMaxMags < iAmmoCount) {

                                iAmmoCount = iMagSize * iMaxMags;
                            }
                        }
                    }
                    AddWeapon(uWeaponHash, iAmmoCount);
                }
            }
        }

        pxWeaponGroup->AutoSetDefaultWeapon();
        pxWeaponGroup->SetCurrentItemToDefaultItem(true);
    }

    Sniper2_Inventory_Group *pxItemGroup = new Sniper2_Inventory_Group(*m_pxInventorySystem, 0x00317B13, Sniper2_Inventory_Group::ITEM);
    if (pxItemGroup != NULL) {


        if (m_xActorLoadout.GetOverridesSet()) {


            if (m_xActorLoadout.GetRocks() != 0) {

                unsigned int uItemHash = m_xActorLoadout.GetRocks();

                AddItem(uItemHash, -1);
            }

            for (unsigned int u = 0; u < m_xActorLoadout.GetNumberOfItems(); ++u) {

                unsigned int uItemHash = m_xActorLoadout.GetItemOverride(u);
                unsigned int uItemCount = m_xActorLoadout.GetItemCountOverride(u);

                AddItem(uItemHash, uItemCount);
            }


        } else if (pxLoadoutBP != NULL) {


            unsigned int uRockBP = pxLoadoutBP->GetParameterAsHash(0xE1232EE3, 0);
            if (uRockBP != 0) {

                AddItem(uRockBP, -1);
            }

            Asura_Collection_Vector<unsigned int> xItemHashes;
            unsigned int uItems = pxLoadoutBP->EnumerateParamsIntoCollection<unsigned int>(0x00317B13, 2, xItemHashes);
            if (uItems != 0) {

                Asura_Collection_Vector<int> xItemCounts;
                unsigned int uItemCounts = pxLoadoutBP->EnumerateParamsIntoCollection<int>(0x8096C9DC, 2, xItemCounts);
                if (uItemCounts == uItems) {

                    Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xIterItems = xItemHashes.BeginIteration();
                    Asura_Iterator_RandomAccess<Asura_Collection_Vector<int> > xIterCounts = xItemCounts.BeginIteration();

                    while (!xIterItems.IsDone() && !xIterCounts.IsDone()) {

                        unsigned int uItemHash = xIterItems.GetData();
                        int iItemCount = xIterCounts.GetData();

                        if (iItemCount != 0) {

                            AddItem(uItemHash, iItemCount);
                        }
                        xIterItems.Next();
                        xIterCounts.Next();
                    }

                } else {

                    ASURA_ASSERT(0, "items and item counts don't match up in loadout");
                }
            }
        }

        unsigned int uDefaultItem = pxItemGroup->FindLowestPriorityItem();
        if (uDefaultItem != 0) {

            pxItemGroup->SetDefaultItem(uDefaultItem);
            pxItemGroup->SetCurrentItemToDefaultItem(true);
        }
    }
}
// match: 0x015856B0
void Sniper2_ServerEntity_Actor::AddWeapon(unsigned int uWeaponHash, int iAmmoCount)
{
    Sniper2_InventoryGroup_Weapons *pxWeaponGroup = static_cast<Sniper2_InventoryGroup_Weapons *>(m_pxInventorySystem->GetGroup(0xD0CDC21C));
    if (pxWeaponGroup != NULL) {

        Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = Sniper2_InventoryWeapon_RangedWeapon::CreateWeaponFromBlueprint(uWeaponHash, *pxWeaponGroup);

        if (pxWeapon != NULL) {

            Sniper2_AmmoStore *pxAmmoStore = m_pxInventorySystem->GetAmmoStore();
            if (pxAmmoStore != NULL) {

                if (iAmmoCount < 0) {

                    pxAmmoStore->AddUnlimitedAmmo(pxWeapon->GetAmmoType());

                } else {

                    pxAmmoStore->AddAmmoQuantity(iAmmoCount, pxWeapon->GetAmmoType());
                }
            }
        }
    }
}
// match: 0x015857C0
void Sniper2_ServerEntity_Actor::AddItem(unsigned int uItemHash, int iItemCount)
{
    Sniper2_Inventory_Group *pxItemGroup = m_pxInventorySystem->GetGroup(0x00317B13);
    if (pxItemGroup != NULL) {

        Sniper2_Inventory_Item *pxItem = Sniper2_Inventory_Item::CreateItemFromBlueprint(uItemHash, *pxItemGroup);
        if (pxItem != NULL) {

            if (iItemCount < 0) {

                pxItem->SetUnlimited(true);

            } else {

                pxItem->SetCurrentQuantity(iItemCount);
            }
        }
    }
}
// match: 0x015858D0
unsigned int Sniper2_ServerEntity_Actor::GetWeaponInSlot(SNIPER2_WEAPON_SLOT eSlot) const
{
    if (m_pxInventorySystem != NULL) {

        Sniper2_InventoryGroup_Weapons *pxGroup = static_cast<Sniper2_InventoryGroup_Weapons *>(m_pxInventorySystem->GetGroup(0xD0CDC21C));
        if (pxGroup != NULL) {

            return pxGroup->GetWeaponBySlot(eSlot);
        }
    }
    return 0;
}
// match: 0x01585960
unsigned int Sniper2_ServerEntity_Actor::GetInventoryItemByType(Sniper2InventoryItemType eType) const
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
















// match: 0x01585A10
// Sniper2_ServerEntity_Actor::InitialiseSkinsFromBlueprint
void Sniper2_ServerEntity_Actor::InitialiseSkinsFromBlueprint(const Asura_Blueprint &xBlueprint)
{


    SetSkinHashIDByIndex(xBlueprint.GetParameterAsHash(0x76B57373, 0), SNIPER_SKIN_SLOT_BODY);
    SetSkinHashIDByIndex(xBlueprint.GetParameterAsHash(0x4CB25225, 0), SNIPER_SKIN_SLOT_TEMPORARY);

    unsigned int uBodyBPHash = xBlueprint.GetParameterAsHash(0x76B57373, 0);
    Asura_Blueprint *pxBodyBP = Asura_Blueprint_System::GetBlueprintByHashID(0xD26329EF, uBodyBPHash);
    unsigned int uHeadBPHash = 0;
    unsigned int uHatBPHash = 0;
    char szBuffer[17];

    if (pxBodyBP != NULL) {


        int iNumBodies = Asura_Maths::Max(1, pxBodyBP->GetNumParameters(true) / 3);
        if (pxBodyBP->GetParameterByHashID(Asura_GetHashID("Elements0"), false) != NULL) {

            iNumBodies = Asura_Maths::Max(1, pxBodyBP->GetNumParameters(true) / 4);
            Asura_PrintfToBfr(szBuffer, "Elements%d", 7, true, GetSquadGuid() % iNumBodies);
            m_uElementsBPHash = pxBodyBP->GetParameterAsHash(Asura_GetHashID(szBuffer), 0);
        }

        unsigned int uIndex = ASURA_GUID_UNREGISTERED;
        if (IsPlayer()) {

            uIndex = GetGuid() % iNumBodies;

        } else {

            uIndex = GetSquadGuid() % iNumBodies;
        }

        Asura_PrintfToBfr(szBuffer, "Skin%d", 7, true, uIndex);
        SetSkinHashIDByIndex(pxBodyBP->GetParameterAsHash(Asura_GetHashID(szBuffer), 0), SNIPER_SKIN_SLOT_BODY);
        Asura_PrintfToBfr(szBuffer, "HeadSet%d", 10, true, uIndex);
        uHeadBPHash = pxBodyBP->GetParameterAsHash(Asura_GetHashID(szBuffer), 0);
        Asura_PrintfToBfr(szBuffer, "HatSet%d", 9, true, uIndex);
        uHatBPHash = pxBodyBP->GetParameterAsHash(Asura_GetHashID(szBuffer), 0);
    }

    Asura_Blueprint *pxHeadsBP = Asura_Blueprint_System::GetBlueprintByHashID(0xD26329EF, uHeadBPHash);
    if (pxHeadsBP != NULL) {

        int iNumHeads = Asura_Maths::Max(1, pxHeadsBP->GetNumParameters(true) / 2);

        Asura_PrintfToBfr(szBuffer, "Skin%d", 7, true, GetGuid() % iNumHeads);
        SetSkinHashIDByIndex(pxHeadsBP->GetParameterAsHash(Asura_GetHashID(szBuffer), 0), SNIPER_SKIN_SLOT_HEAD);

        Asura_PrintfToBfr(szBuffer, "Face%d", 7, true, GetGuid() % iNumHeads);
        m_uFacialAnimFaceHash = pxHeadsBP->GetParameterAsHash(Asura_GetHashID(szBuffer), 0);

    } else {

        m_uFacialAnimFaceHash = xBlueprint.GetParameterAsHash(0x8329F6FF, 0);
    }

    Asura_Blueprint *pxHatsBP = Asura_Blueprint_System::GetBlueprintByHashID(0xD26329EF, uHatBPHash);
    if (pxHatsBP != NULL) {

        int iNumHats = Asura_Maths::Max(1, pxHatsBP->GetNumParameters(true));

        Asura_PrintfToBfr(szBuffer, "HeadAttachment%d", 17, true, GetGuid() % iNumHats);
        m_uHatAttachmentHash = pxHatsBP->GetParameterAsHash(Asura_GetHashID(szBuffer), 0);
    }

    ASURA_ASSERT(GetSkinHashIDByIndex(SNIPER_SKIN_SLOT_BODY) != ASURA_HASH_ID_UNSET, "Server Actor: There is no body skin set, things are bound to go wrong!!");
}
// match: 0x015860C0
// Sniper2_ServerEntity_Actor::ProcessActorPlayerCommands
void Sniper2_ServerEntity_Actor::ProcessActorPlayerCommands(const Sniper2_Message_ActorPlayerCommands *pxData, float fMessageSentTime)
{

    if (!Sniper2_Game::IsInGame()) {

        return;
    }

    if (m_bPlayerOnGS2) {


        return;
    }

    SetAimDirection(pxData->GetAimDirection());

    SetLinVelocity(pxData->GetVelocity());
    SetPosition(pxData->GetPosition());
    Asura_Matrix_3x3 xOrientation;
    pxData->GetOrientation().ToMatrix(xOrientation);
    SetOrientation(xOrientation);

    SetMovementSpeed(pxData->GetMovementSpeed());

    if (fMessageSentTime > m_fForceStateTime) {

        if (pxData->IsCrouching()) {

            SetStance(SNIPER2_CROUCH, NULL, false);

        } else if (pxData->IsProne()) {

            SetStance(SNIPER2_PRONE, NULL, false);

        } else if (pxData->IsIncapacitated()) {

            SetStance(SNIPER2_INCAPACITATED, NULL, false);

        } else {

            SetStance(SNIPER2_STAND, NULL, false);
        }
    }

    SetCoverState(pxData->GetCoverState());



    m_bClientPosAndOriTimeValid = true;






    m_fClientPosAndOriTime = fMessageSentTime;
    if (!Sniper2_Game_Core::IsLocalPlayer(GetGuid())) {

        m_fClientPosAndOriTime += (dbg_fClientPosLookaheadLatencyScale * 0.001f) * Asura_Network::GetLatencyForPlayer(GetPlayerInfoGuid()) + dbg_fClientPosLookaheadConstant;
    }

    if (fMessageSentTime > m_fForceStateTime) {

        SetAiming(pxData->IsAiming());
    }

    SetFalling(pxData->IsFalling());
    SetLookingThroughBins(pxData->IsUsingBinoculars());

    SetIdleForFidget(pxData->IsIdleForFidget());
    m_bIsPlayerAtWindow = pxData->IsAtWindow();
    m_eStanceCoverTransition = pxData->GetStanceCoverTransitionPending();
}
// match: 0x015869F0
void Sniper2_ServerEntity_Actor::RegenHealth()
{
    float fCurrentHealth = GetHealth();

    if (m_fPreviousHealth > fCurrentHealth) {


        m_fTimeSinceLastDamage = 0.0f;

    } else {

        float fTimer = Asura_Timers::GetGameTimeSlice();
        m_fTimeSinceLastDamage += fTimer;

        if (m_fTimeSinceLastDamage >= m_fLastDamageTimeThreshold) {

            fCurrentHealth += m_fHealthRegenRate * fTimer;

            if (fCurrentHealth > GetMaxHealth()) {
                fCurrentHealth = GetMaxHealth();
            }
            SetHealth(fCurrentHealth);
        }
    }

    m_fPreviousHealth = fCurrentHealth;
}
// match: 0x01586B90
void Sniper2_ServerEntity_Actor::RestoreHealth()
{

    if (IsDead()) {

        return;
    }

    float fNewHealth = 0.0f;
    float fOldHealth = GetHealth();

    float fTimer = Asura_Timers::GetGameTimeSlice();
    m_fHealthTimer += fTimer;

    float fHealthToChangePerSecond;
    float fHealthChangeThisUpdate;

    if (m_fHealthRestoreTime > 0.0f) {

        fHealthToChangePerSecond = m_fHealthRestoreAmount / m_fHealthRestoreTime;
        fHealthChangeThisUpdate = fHealthToChangePerSecond * fTimer;

    } else {

        fHealthChangeThisUpdate = m_fHealthRestoreAmount;
    }

    if (m_eHealthType == SNIPER2_HEALTH_RESTORE) {

        fNewHealth = fHealthChangeThisUpdate + fOldHealth;
        if (fNewHealth > GetMaxHealth()) {

            fNewHealth = GetMaxHealth();
            m_bRestoreHealth = false;
            m_fHealthTimer = 0.0f;
        }

    } else {

        if (m_bInitHealthRestore) {

            fNewHealth = fOldHealth + m_fHealthRestoreAmount;
            if (fNewHealth > GetMaxHealth()) {

                fNewHealth = GetMaxHealth();
            }

            m_bInitHealthRestore = false;

        } else {

            fNewHealth = fOldHealth - fHealthChangeThisUpdate;
            if (fNewHealth < m_fHealthAtRestore) {

                m_bRestoreHealth = false;
            }
        }
    }

    SetHealth(fNewHealth);

    if (m_fHealthTimer >= m_fHealthRestoreTime) {

        m_bRestoreHealth = false;
        m_fHealthTimer = 0.0f;
    }
}
// match: 0x01586E80
bool Sniper2_ServerEntity_Actor::IsImmuneToRegularDamage() const
{

    if (!IsPlayer()) { return false; }


    if (m_fInvulnerabilityTimer > 0.0f) {

        return true;
    }


    if (IsIncapacitated() && GetIncapacitatedTimer() > 0.0f) {

        return true;
    }


    if (Sniper2_Game_Core::IsBulletCamActive()) {

        if (Sniper2_Game_Core::IsSharedBulletCamActive()) {

            return true;

        }
        else if (Sniper2_Game_Core::GetPlayer() != NULL && Sniper2_Game_Core::GetPlayer()->GetPuppetGuid() == GetGuid()) {

            return true;
        }
    }

    return false;
}
// match: 0x01586FB0
void Sniper2_ServerEntity_Actor::SetIncapacitatedTimer()
{
    if (IsAIActor()) {

        m_fIncapacitatedTimer = m_fAIIncapacitatedTime;

    } else {

        m_fIncapacitatedTimer = m_fIncapacitatedTime;
    }
}
// match: 0x01587050
void Sniper2_ServerEntity_Actor::SetToIncapacitatedCollisionGroup()
{
    if (IsPlayer() && m_pxDynamicObject != NULL) {

        m_pxDynamicObject->SetCollisionGroups(16);
    }
}
// match: 0x015870F0
void Sniper2_ServerEntity_Actor::RestoreFromIncapacitatedCollisionGroup()
{
    if (IsPlayer() && m_pxDynamicObject != NULL) {

        m_pxDynamicObject->SetCollisionGroups(2);
    }
}


// match: 0x01587190
// Sniper2_ServerEntity_Actor::InitialiseResuscitation
void Sniper2_ServerEntity_Actor::InitialiseResuscitation(unsigned int uRescuer, bool bAIRescuer, float fRequestTimestamp)
{
    m_uResuscitationSource = uRescuer;
    m_fResuscitationTimer = bAIRescuer ? m_fAIResuscitationTime : m_fPlayerResuscitationTime;
    if (fRequestTimestamp > 0.0f) {

        float fTimeDiff = Asura_Timers::GetServerAbsoluteTime() - fRequestTimestamp;
        fTimeDiff = Asura_Maths::ClampToRange(fTimeDiff, 0.0f, dbg_fMaxResusTimestampDifference);
        m_fResuscitationTimer -= fTimeDiff;
    }
}
// match: 0x01587360
void Sniper2_ServerEntity_Actor::CancelResuscitation()
{

    m_uResuscitationSource = ASURA_GUID_UNREGISTERED;
}

// match: 0x015873B0
// Sniper2_ServerEntity_Actor::UpdateResuscitation
void Sniper2_ServerEntity_Actor::UpdateResuscitation()
{
    if (IsBeingResuscitated()) {

        if (m_fResuscitationTimer > 0.0f) {

            m_fResuscitationTimer -= Asura_Timers::GetGameTimeSlice();
            if (m_fResuscitationTimer <= 0.0f) {


                Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_RESUSCITATION_COMPLETE, 0, 0, NULL);
                if (pxMessage != NULL) {

                    pxMessage->UseGuaranteedDelivery();
                    Send(pxMessage, m_uResuscitationSource);
                }
                m_uResuscitationSource = ASURA_GUID_UNREGISTERED;


                m_fPostResuscitationDelay = dbg_fPostResuscitationDelayTime;
            }
        }
        else if (m_fPostResuscitationDelay > 0.0f) {

            m_fPostResuscitationDelay -= Asura_Timers::GetGameTimeSlice();
            if (m_fPostResuscitationDelay <= 0.0f) {


                SetHealth(GetMaxHealth());

                SetStance(SNIPER2_CROUCH, NULL, false);
                m_fForceStateTime = Asura_Timers::GetServerAbsoluteTime();
                if (IsPlayer()) {

                    RestoreFromIncapacitatedCollisionGroup();

                    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_RESUSCITATED, 0, 0, NULL);
                    if (pxMessage != NULL) {

                        pxMessage->UseGuaranteedDelivery();
                        Send(pxMessage, 2);
                    }

                    m_fInvulnerabilityTimer = m_fPlayerResuscitatedInvulnerabilityTime;

                } else {

                    SetIsBeingRescued(false);
                }
            }
        }
    }
}
// match: 0x01587640
void Sniper2_ServerEntity_Actor::SetNearMissAIToCrouch()
{
    m_fAINearMissTimer = m_fAINearMissTime;
    m_fAINearMissInitialDelayBeforeCrouchTimer = m_fAINearMissInitialDelayBeforeCrouch;
}
// match: 0x015876B0
void Sniper2_ServerEntity_Actor::UpdateAINearMiss()
{
    if (IsAIActor()) {

        const bool bShouldCrouch = GetMovementSpeed() != SNIPER2_MOVESPEED_BEGIN && GetStance() == SNIPER2_STAND;
        if (bShouldCrouch && m_fAINearMissTimer > 0.0f) {

            m_fAINearMissInitialDelayBeforeCrouchTimer -= Asura_Timers::GetGameTimeSlice();
            if (m_fAINearMissInitialDelayBeforeCrouchTimer < 0.0f) {


                SetStance(SNIPER2_CROUCH, NULL, false);

                m_bAINearMissReturnToPreviousStance = true;
                m_fAINearMissRemainCrouchedTimer = m_fAINearMissRemainCrouchedTime;
            }
        }

        m_fAINearMissTimer -= Asura_Timers::GetGameTimeSlice();

        m_fAINearMissRemainCrouchedTimer -= Asura_Timers::GetGameTimeSlice();
        if (m_bAINearMissReturnToPreviousStance && m_fAINearMissRemainCrouchedTimer < 0.0f) {

            SetStance(SNIPER2_STAND, NULL, false);
        }
    }
}
// match: 0x01587860
void Sniper2_ServerEntity_Actor::DropWeaponPickup(unsigned int uWeaponHash, bool bDropAmmo, Sniper2_InventoryItem_Weapon::WeaponLocationType eDropFrom)
{
    Sniper2_InventoryGroup_Weapons *pxWeaponGroup = static_cast<Sniper2_InventoryGroup_Weapons *>(m_pxInventorySystem->GetGroup(0xD0CDC21C));
    if (pxWeaponGroup != NULL) {

        unsigned int uWeaponBPHash;


        Sniper2_InventoryWeapon_RangedWeapon *pxWeaponItem = static_cast<Sniper2_InventoryWeapon_RangedWeapon *>(pxWeaponGroup->GetItem(uWeaponHash));
        if (pxWeaponItem != NULL) {




            const unsigned int uMarkerHash = pxWeaponItem->GetLocationID(eDropFrom);
            Asura_Vector_3 xPos;
            Asura_Matrix_3x3 xOri;
            if (!GetMarkerLocationFromHash(uMarkerHash, &xPos, &xOri, true, -1, true)) {

                xOri = GetOrientation();
                xPos = GetPosition();
                xPos.y -= 1.0f;
            }

            Asura_Vector_3 xOffset = xPos - GetPosition();
            xOffset.y = 0.0f;
            xOffset.Normalise();
            Asura_Vector_3 xImpulse = xOffset * dvs_fPickupKick;
            if (IsDead() && pxWeaponItem->GetWeaponType() != SNIPER2_WT_RPG) {

                const Asura_ClientEntity_PhysicalObject *const pxClientPhyObj = Asura_ClientEntity_PhysicalObject::FindEntity(GetGuid());
                if (pxClientPhyObj != NULL) {

                    if (pxClientPhyObj->GetAnimation() != NULL) {

                        pxClientPhyObj->GetAnimation()->GetMarkerVelocityFromHash(uMarkerHash, xImpulse, true, -1);
                    }
                }
            }

            Asura_Vector_3 xAngularImpulse(Asura_Maths::ZeroVector3);
            if (eDropFrom == Sniper2_InventoryItem_Weapon::LT_HOLSTERED) {


                xAngularImpulse.x = -xOffset.z * dvs_fSniper2_PickupSpin;
                xAngularImpulse.z = xOffset.x * dvs_fSniper2_PickupSpin;

            } else {


                xAngularImpulse = xOri.GetColumn2() * dvs_fSniper2_PickupSpin;
                if (Asura_Random::GetIntU(0, 1) != 0) {

                    xAngularImpulse *= -1.0f;
                }
            }


            uWeaponBPHash = pxWeaponItem->GetPickupWeaponBlueprintHash();


            int iRounds = -1;
            if (IsPlayer()) {

                iRounds = pxWeaponItem->GetCurrentAmmoQuantity();
                if (bDropAmmo) {

                    Sniper2_AmmoType *pxAmmo = pxWeaponItem->GetAmmoTypePtr();
                    if (pxAmmo != NULL) {

                        iRounds += pxAmmo->GetAmmoQuantity();
                    }
                }
            }

            Sniper2_ServerEntity_Pickup::Create(Asura_Entity_System::GetCreatedByGameGuid(), xPos, xOri, xImpulse, xAngularImpulse, uWeaponBPHash, iRounds, m_bIsDropCosmeticWeapon, true);
        }
    }
}
// match: 0x01587E10
bool Sniper2_ServerEntity_Actor::GetClientAnimVelocityOS(const Sniper2_ClientEntity_Actor &xClient, Asura_AVector3 &xAnimVelocity) const
{
    if (xClient.IsControlledByBulletCam() && !xClient.IsBulletCamAnimUpdateAllowed()) {

        xAnimVelocity.Zero();
        return true;
    }

    const Sniper2_Actor_AnimationHandler *pxAnimHandler = static_cast<const Sniper2_Actor_AnimationHandler *>(xClient.GetAnimationHandler());
    if (pxAnimHandler == NULL) {

        return false;
    }

    Asura_Animation *pxAnim = pxAnimHandler->GetAnimation();
    if (pxAnim == NULL) {

        return false;
    }

    Asura_Vector_3 xVAnimVelocity;
    const bool bHasLinearVelocity = pxAnim->GetVelocity(&xVAnimVelocity);
    if (bHasLinearVelocity) {

        Asura_Quat xRotation;
        if (pxAnim->GetMovementOffset(NULL, &xRotation)) {

            xRotation.Invert();
            xVAnimVelocity = xRotation.RotateVector(xVAnimVelocity);
        }
        xAnimVelocity = xVAnimVelocity;

    } else {

        xAnimVelocity.Zero();
    }

    return true;
}
// match: 0x01588170
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Sniper2_ServerEntity_Actor::GetClientAnimAngularVelocityOS(const Sniper2_ClientEntity_Actor &xClient, float &fAngleOut, Asura_AVector3 &xAngVelyAxisOut) const {
    const Sniper2_Actor_AnimationHandler *pxAnimHandler = static_cast<const Sniper2_Actor_AnimationHandler *>(xClient.GetAnimationHandler());
    if (pxAnimHandler == NULL) {

        return false;
    }

    Asura_Animation *pxAnim = pxAnimHandler->GetAnimation();
    if (pxAnim == NULL) {

        return false;
    }

    Asura_Vector_3 xAngVelocityAxis;
    const bool bHasAngVelocity = pxAnim->GetAngularVelocity(&xAngVelocityAxis, &fAngleOut);

    if (pxAnimHandler != NULL && pxAnimHandler->GetBodyRig() != NULL && pxAnimHandler->GetBodyRig()->IsTurning()) {

        fAngleOut *= xClient.GetTurnAnimAngVelScale();
    }

    if (bHasAngVelocity) {

        Asura_Quat xRotation;
        if (pxAnim->GetMovementOffset(NULL, &xRotation)) {

            xRotation.Invert();
            xAngVelocityAxis = xRotation.RotateVector(xAngVelocityAxis);
        }
        xAngVelyAxisOut = xAngVelocityAxis;

    } else {

        xAngVelyAxisOut = Asura_AVector3(0.0f, 1.0f, 0.0f);
        fAngleOut = 0.0f;
    }

    return true;
}
// match: 0x01588410
const Sniper2_Collision_Descriptor *Sniper2_ServerEntity_Actor::GetDefaultCollisionDescriptor()
{




















    if (IsPlayer()) {

        const Sniper2_Collision_Descriptor *pxCollDesc = Sniper2_Collision_Descriptor::GetDataByHash(0xD1FC336F);
        return pxCollDesc;

    } else {

        const Sniper2_Collision_Descriptor *pxCollDesc = Sniper2_Collision_Descriptor::GetDataByHash(0x33E5E679);
        return pxCollDesc;
    }
}
// match: 0x015884B0
Sniper2_InventoryWeapon_RangedWeapon *Sniper2_ServerEntity_Actor::GetCurrentWeapon() const
{
    if (IsMounted()) {

        Sniper2_ServerEntity_Turret *pxTurret = Sniper2_ServerEntity_Turret::FindEntity(GetOccupiedTurretGuid());
        if (pxTurret != NULL) {

            return pxTurret->GetCurrentWeapon();
        }

    } else {

        Sniper2_Inventory_System *pxInventory = GetInventorySystem();
        if (pxInventory != NULL) {

            Sniper2_Inventory_Group *pxGroup = pxInventory->GetGroup(0xD0CDC21C);
            if (pxGroup != NULL) {

                return static_cast<Sniper2_InventoryWeapon_RangedWeapon *>(pxGroup->GetCurrentInventoryItem());
            }
        }
    }

    return NULL;
}
// match: 0x015885A0
void Sniper2_ServerEntity_Actor::SetAimDirection(const Asura_Vector_3 &xAimDir)
{

    m_xAimDirection.SetX(Asura_Maths::Max(xAimDir.x, -1.0f));
    m_xAimDirection.SetY(Asura_Maths::Max(xAimDir.y, -1.0f));
    m_xAimDirection.SetZ(Asura_Maths::Max(xAimDir.z, -1.0f));

    m_xAimDirection.SetX(Asura_Maths::Min(m_xAimDirection.x, 1.0f));
    m_xAimDirection.SetY(Asura_Maths::Min(m_xAimDirection.y, 1.0f));
    m_xAimDirection.SetZ(Asura_Maths::Min(m_xAimDirection.z, 1.0f));
}
// match: 0x01588790
void Sniper2_ServerEntity_Actor::SetMovementDirection(const Asura_Vector_3 &xMovementDirection)
{

    if (xMovementDirection == Asura_Maths::ZeroVector3) {

        return;
    }


    if (Asura_Maths::Abs(1.0f - xMovementDirection.MagnitudeSquared()) > 0.00001f) {

        Asura_Vector_3 xNormalisedDirection(xMovementDirection);
        xNormalisedDirection.Normalise();

        SetMovementDirection(xNormalisedDirection);

    } else {

        m_xMovementDirection = xMovementDirection;
    }
}
// match: 0x015888B0
void Sniper2_ServerEntity_Actor::ForceMovementDirection(const Asura_Vector_3 &xMovementDirection)
{
    SetMovementDirection(xMovementDirection);

    m_bForceMovementDirection = true;
}
// match: 0x01588930
// stop: relocation CRC 0x7F536973 vs 0xAA2214B4 (data CRC and all instructions/referents identical; ucIgnore scope numbering)
void Sniper2_ServerEntity_Actor::UpdateMovement() {
    if (GetParentGuid() != ASURA_GUID_UNREGISTERED) {


        const Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(GetGuid());
        if (pxClient != NULL) {

            const Asura_AnimationAttachment *pxClientAnim = pxClient->GetParentAttachment();
            if (pxClientAnim != NULL) {

                Asura_Vector_3 xPos;
                Asura_Matrix_3x3 xOri;
                if (pxClientAnim->GetWorldRelativePosition(&xPos, &xOri)) {

                    SetPosition(xPos);
                    SetOrientation(xOri);
                }
            }
        }
    } else {


        if (m_pxPhysicsObjectHandler != NULL) {

            m_eGroundType = m_pxPhysicsObjectHandler->PerformOnGroundCheck();

            const Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(GetGuid());
            const Asura_Movement_System *pxMovementSystem = pxClient != NULL ? pxClient->GetMovementSystem() : NULL;
            const Asura_Move *pxCurrentMove = pxMovementSystem != NULL ? pxMovementSystem->GetCurrentMove() : NULL;
            const float fTimeStep = Asura_Timers::GetGameTimeSlice();

            if (pxCurrentMove == NULL) {










                Asura_AVector3 xAnimVelocityOS;
                if (pxClient != NULL && GetClientAnimVelocityOS(*pxClient, xAnimVelocityOS)) {

                    if (GetMovementSpeed() != SNIPER2_MOVESPEED_BEGIN) {

                        Asura_AVector3 xAimDirWS(GetAimDirection());
                        Asura_AVector3 xAimDirOS = Asura_AMatrix3x3(GetOrientation()).ApplyTranspose(xAimDirWS);
                        float fAimAngOS = Asura_Maths::ArcTangent(xAimDirOS.GetX(), xAimDirOS.GetZ());
                        fAimAngOS /= Asura_Maths::Max(0.001f, Asura_Timers::GetGameTimeSlice());

                        m_xObjectSpaceAngVelocityAxis = Asura_AVector3(0.0f, 1.0f, 0.0f);
                        m_fObjectSpaceAngVelocityAngle = Asura_Maths::ClampToRange(fAimAngOS, -dbg_fMaxMovingOrientationAngVel, dbg_fMaxMovingOrientationAngVel);

                    } else {

                        if (!GetClientAnimAngularVelocityOS(*pxClient, m_fObjectSpaceAngVelocityAngle, m_xObjectSpaceAngVelocityAxis)) {

                            m_fObjectSpaceAngVelocityAngle = 0.0f;
                            m_xObjectSpaceAngVelocityAxis = Asura_AVector3(0.0f, 1.0f, 0.0f);
                        }
                    }






                    m_pxPhysicsObjectHandler->CalculateMovementUsingAngAndLinVelocity(fTimeStep, m_xObjectSpaceAngVelocityAxis, m_fObjectSpaceAngVelocityAngle, xAnimVelocityOS, true, true);
                    m_fObjectSpaceAngVelocityAngle = 0.0f;
                }


            } else {

                bool bUseGravity = !pxCurrentMove->IsGravityIgnored();
                switch (pxCurrentMove->GetPositionUsage()) {
                    case Asura_Move::POSITION_NOT_USED:
                    {

                        Asura_AVector3 xAnimVelocityOS;
                        if (pxClient != NULL && GetClientAnimVelocityOS(*pxClient, xAnimVelocityOS)) {

                            if (pxCurrentMove->GetOrientationUsage() == Asura_Move::ORIENTATION_NOT_USED) {

                                if (!GetClientAnimAngularVelocityOS(*pxClient, m_fObjectSpaceAngVelocityAngle, m_xObjectSpaceAngVelocityAxis)) {

                                    m_fObjectSpaceAngVelocityAngle = 0.0f;
                                    m_xObjectSpaceAngVelocityAxis = Asura_AVector3(0.0f, 1.0f, 0.0f);
                                }






                                m_pxPhysicsObjectHandler->CalculateMovementUsingAngAndLinVelocity(fTimeStep, m_xObjectSpaceAngVelocityAxis, m_fObjectSpaceAngVelocityAngle, xAnimVelocityOS, bUseGravity, true);
                                m_fObjectSpaceAngVelocityAngle = 0.0f;

                            } else {

                                Asura_Quat xOrientationWS;
                                Asura_AVector3 xAnimVelocityWS;
                                pxMovementSystem->GetCurrentMoveOrientation(xOrientationWS);
                                xAnimVelocityWS = xOrientationWS.RotateVector(xAnimVelocityOS);



                                m_pxPhysicsObjectHandler->CalculateMovementUsingOrientationAndLinVelocity(fTimeStep, xOrientationWS, xAnimVelocityWS, bUseGravity);
                                m_fObjectSpaceAngVelocityAngle = 0.0f;
                            }
                        }
                        break;
                    }
                    case Asura_Move::POSITION_SET_DIRECTLY:
                    {

                        Asura_AVector3 xPositionWS;

                        pxMovementSystem->GetCurrentMovePosition(xPositionWS);
                        if (pxCurrentMove->GetOrientationUsage() == Asura_Move::ORIENTATION_NOT_USED) {

                            Asura_Quat xOriWS;
                            xOriWS.FromMatrix(GetOrientation());
                            if (!GetClientAnimAngularVelocityOS(*pxClient, m_fObjectSpaceAngVelocityAngle, m_xObjectSpaceAngVelocityAxis)) {

                                m_fObjectSpaceAngVelocityAngle = 0.0f;
                                m_xObjectSpaceAngVelocityAxis = Asura_AVector3(0.0f, 1.0f, 0.0f);

                            } else {

                                Asura_Quat xRotationOS;

                                xRotationOS.FromRotation(Asura_Timers::GetGameTimeSlice() * m_fObjectSpaceAngVelocityAngle, m_xObjectSpaceAngVelocityAxis);
                                xOriWS = xOriWS * xRotationOS;
                            }




                            m_pxPhysicsObjectHandler->CalculateMovementUsingOrientationAndPosition(fTimeStep, xOriWS, xPositionWS, bUseGravity);

                        } else {

                            Asura_Quat xOrientationWS;
                            pxMovementSystem->GetCurrentMoveOrientation(xOrientationWS);



                            m_pxPhysicsObjectHandler->CalculateMovementUsingOrientationAndPosition(fTimeStep, xOrientationWS, xPositionWS, bUseGravity);
                        }
                        break;
                    }
                    case Asura_Move::POSITION_SET_FROM_VELOCITY:
                    {

                        Asura_AVector3 xVelocityWS;
                        pxMovementSystem->GetCurrentMoveVelocity(xVelocityWS);
                        if (pxCurrentMove->GetOrientationUsage() == Asura_Move::ORIENTATION_NOT_USED) {

                            Asura_AVector3 xVelocityOS = Asura_AMatrix3x3(GetOrientation()).ApplyTranspose(xVelocityWS);
                            if (!GetClientAnimAngularVelocityOS(*pxClient, m_fObjectSpaceAngVelocityAngle, m_xObjectSpaceAngVelocityAxis)) {

                                m_fObjectSpaceAngVelocityAngle = 0.0f;
                                m_xObjectSpaceAngVelocityAxis = Asura_AVector3(0.0f, 1.0f, 0.0f);
                            }






                            m_pxPhysicsObjectHandler->CalculateMovementUsingAngAndLinVelocity(fTimeStep, m_xObjectSpaceAngVelocityAxis, m_fObjectSpaceAngVelocityAngle, xVelocityOS, bUseGravity, true);
                            m_fObjectSpaceAngVelocityAngle = 0.0f;

                        } else {

                            Asura_Quat xOrientationWS;
                            pxMovementSystem->GetCurrentMoveOrientation(xOrientationWS);




                            m_pxPhysicsObjectHandler->CalculateMovementUsingOrientationAndLinVelocity(fTimeStep, xOrientationWS, xVelocityWS, bUseGravity);
                        }
                        break;
                    }
                    default:
                    {

                        ASURA_ASSERT(false, "Unexpected position update-method.");
                        break;
                    }
                }
            }
        }
    }





















}
// match: 0x01589A40
void Sniper2_ServerEntity_Actor::SendActorCreateMessage(bool bRespawn)
{

    Sniper2_Message_CreatePlayerActor xData;

    xData.m_bRespawn = bRespawn;

    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_CREATEPLAYERACTOR, sizeof(xData), GetClassification(), &xData);

    pxMessage->SetToGuid(0);
    pxMessage->SetFromGuid(GetPlayerInfoGuid());

    Asura_Network::Send(pxMessage, true, true);
}
// match: 0x01589B40
void Sniper2_ServerEntity_Actor::SendPlayerInitialiseMessage()
{
    ASURA_ASSERT(m_uPlayerInfoGuid != ASURA_GUID_UNREGISTERED, "Atempting to send player initilaise message without setting player guid.");
    if (!m_bSentPlayerInitialiseMessage && m_uPlayerInfoGuid != ASURA_GUID_UNREGISTERED) {

        Asura_Message *pxMsg = Asura_Network::CreateMessage(SNIPER2_MSGID_PLAYERINITIALISE, 0, 0, NULL);

        pxMsg->SetToGuid(3);
        pxMsg->SetFromGuid(m_uPlayerInfoGuid);
        pxMsg->UseGuaranteedDelivery();

        Asura_Network::Send(pxMsg, true, true);

        m_bSentPlayerInitialiseMessage = true;
    }
}
// match: 0x01589C80
void Sniper2_ServerEntity_Actor::SendOnDeathMessages()
{
    if (!m_bOnDeathMessagesSent) {

        PARENT::SendOnDeathMessages();
        m_bOnDeathMessagesSent = true;
    }
}
// match: 0x01589D20
void Sniper2_ServerEntity_Actor::CreateProjectileFromMessage(const Asura_Message *pxMessage)
{
    Sniper2_ServerProjectile_GenericProjectile::Create(pxMessage);
}
// match: 0x01589D70
void Sniper2_ServerEntity_Actor::CreateTrapFromMessage(const Asura_Message *pxMessage)
{
    Sniper2_ServerEntity_Trap::Create(pxMessage);
}
// match: 0x01589DC0
void Sniper2_ServerEntity_Actor::SetStance(Sniper2_ActorStance eStance, Asura_Vector_3 *pxPos, bool bDontPlayAnim)
{

    m_bAINearMissReturnToPreviousStance = false;

    if (m_eActorStance != eStance) {

        const Sniper2_Collision_Descriptor *pxDesc = NULL;
        Asura_Physics_Object::COLLISION_PROXY eProxy = Asura_Physics_Object::COLLISION_PROXY_SPHERESTACK;
        Sniper2_Actor_MoveTestsHandler::SNIPER2_ACTOR_MOVE eMove = Sniper2_Actor_MoveTestsHandler::SNIPER2_NONE;

        switch (eStance) {

            case SNIPER2_CROUCH:
            {
                if (IsAIActor()) {

                    eMove = Sniper2_Actor_MoveTestsHandler::SNIPER2_TO_CROUCH;
                    pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(0x6908B903);

                } else {

                    pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(0x49FB7D25);
                }
                break;
            }

            case SNIPER2_PRONE:
            {
                if (IsAIActor()) {

                    eMove = Sniper2_Actor_MoveTestsHandler::SNIPER2_TO_PRONE;
                }
                pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(0xF159DCE1);
                eProxy = Asura_Physics_Object::COLLISION_PROXY_OBB;
                break;
            }

            case SNIPER2_STAND:
            {
                if (IsAIActor()) {

                    eMove = Sniper2_Actor_MoveTestsHandler::SNIPER2_TO_STAND;
                    pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(0x33E5E679);

                } else {

                    pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(0xD1FC336F);
                }
                break;
            }


            case SNIPER2_INCAPACITATED:
            {
                pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(0xF159DCE1);
                eProxy = Asura_Physics_Object::COLLISION_PROXY_OBB;


                if (IsAIActor()) {

                    eMove = Sniper2_Actor_MoveTestsHandler::SNIPER2_TO_INCAPACITATED;

                    m_bCanBeRescuedFromLeft = CheckCanBeRescued(Sniper2_Actor_MoveTestsHandler::GetIncapacitatedPickupLeftOffsetVec());
                    m_bCanBeRescuedFromRight = CheckCanBeRescued(Sniper2_Actor_MoveTestsHandler::GetIncapacitatedPickupRightOffsetVec());
                }
                break;
            }

            default:
            {
                ASURA_ASSERT(false, "Invalid stance to change to");
                return;
            }
        }

        if (IsAIActor()) {

            Sniper2_ClientEntity_Actor *pxMyClient = Sniper2_ClientEntity_Actor::FindEntity(GetGuid());
            if (pxMyClient != NULL) {

                pxMyClient->SetStance(eStance, true);
            }

            if (!bDontPlayAnim) {

                ASURA_ASSERT(!( IsMounted() && eStance != SNIPER2_INCAPACITATED ), "AI Should not play stance change anim if mounted, unless incapacitated");
                Sniper2_Actor_MoveTestsHandler::AIMoveRequest(eMove, pxMyClient, ASURA_GUID_UNREGISTERED, pxPos, true);
            }
        }

        if (m_pxPhysicsObjectHandler != NULL) {

            m_pxPhysicsObjectHandler->SetSettingsForStance(eStance);
            if (pxDesc != NULL) {


                if (IsAIActor()) {

                    eProxy = Asura_Physics_Object::COLLISION_PROXY_OBB;
                }

                m_pxPhysicsObjectHandler->ChangeCollisionObject(*pxDesc->GetCollisionBox(), eProxy);
            }
        }

        m_eActorStance = eStance;
    }
}

// match: 0x0158A290
// Sniper2_ServerEntity_Actor::CheckCanBeRescued
bool Sniper2_ServerEntity_Actor::CheckCanBeRescued(const Asura_Vector_3 xRescueOffsetPos) const
{
    bool bCanBeRescued = true;

    Asura_Vector_3 xRescuePos = GetPosition() + xRescueOffsetPos * GetOrientation();

    Asura_Vector_3 xActorToRescuePos;
    xActorToRescuePos = xRescuePos - GetPosition();
    const float fDistToRescuePos = xActorToRescuePos.Normalise();


    Asura_LOS_InputData xInputData(GetPosition(), xActorToRescuePos, GetGuid(), fDistToRescuePos + dbg_fDistToRescueApproachPos, true);
    const Asura_LOS_OutputData *pxOutputData = Asura_LOS::TestAgainstEverything(&xInputData);


    if (pxOutputData->m_bHitEnvironment || pxOutputData->m_uHitEntity != 0) {

        bCanBeRescued = false;
    }


    if (bCanBeRescued) {

        Asura_Vector_3 xDownVec(0.0f, 1.0f, 0.0f);
        xRescuePos.y -= 0.1f;

        Asura_LOS_InputData xRescuePosDownTestInputData(xRescuePos, xDownVec, 0, 1.0f);
        const Asura_LOS_OutputData *pxRescuePosDownTestOutputData = Asura_LOS::TestAgainstEnvironment(&xRescuePosDownTestInputData);

        if (!pxRescuePosDownTestOutputData->m_bHitEnvironment || pxRescuePosDownTestOutputData->m_fDistanceToIntersection > 0.15f) {

            bCanBeRescued = false;
        }
    }


    if (bCanBeRescued) {

        Asura_Vector_3 xDownVec(0.0f, 1.0f, 0.0f);


        xRescuePos.y += 0.1f;

        xRescuePos += xActorToRescuePos * dbg_fDistToRescueApproachPos;
        xRescuePos.y -= 0.1f;

        Asura_LOS_InputData xRescueApproachPosDownTestInputData(xRescuePos, xDownVec, 0, 1.0f);
        const Asura_LOS_OutputData *pxRescueApproachPosDownTestOutputData = Asura_LOS::TestAgainstEnvironment(&xRescueApproachPosDownTestInputData);

        if (!pxRescueApproachPosDownTestOutputData->m_bHitEnvironment || pxRescueApproachPosDownTestOutputData->m_fDistanceToIntersection > 0.15f) {

            bCanBeRescued = false;
        }
    }

    return bCanBeRescued;
}
// match: 0x0158A780
const Asura_Vector_3 Sniper2_ServerEntity_Actor::GetRescuePositionFromLeft() const
{
    if (m_bCanBeRescuedFromLeft) {

        Asura_Vector_3 xRescueLeftPos = GetPosition() + Sniper2_Actor_MoveTestsHandler::GetIncapacitatedPickupLeftOffsetVec() * GetOrientation();

        return xRescueLeftPos;
    }

    return Asura_Maths::ZeroVector3;
}
// match: 0x0158A900
const Asura_Vector_3 Sniper2_ServerEntity_Actor::GetRescuePositionFromRight() const
{
    if (m_bCanBeRescuedFromRight) {

        Asura_Vector_3 xRescueRightPos = GetPosition() + Sniper2_Actor_MoveTestsHandler::GetIncapacitatedPickupRightOffsetVec() * GetOrientation();

        return xRescueRightPos;
    }

    return Asura_Maths::ZeroVector3;
}
// match: 0x0158AA80
const Asura_Vector_3 Sniper2_ServerEntity_Actor::GetRescueApproachPositionFromLeft() const
{
    if (m_bCanBeRescuedFromLeft) {

        Asura_Vector_3 xRescueLeftPos = GetPosition() + Sniper2_Actor_MoveTestsHandler::GetIncapacitatedPickupLeftOffsetVec() * GetOrientation();

        Asura_Vector_3 xActorToRescueLeftPos = xRescueLeftPos - GetPosition();
        xActorToRescueLeftPos.Normalise();

        return xRescueLeftPos + xActorToRescueLeftPos * dbg_fDistToRescueApproachPos;
    }

    return Asura_Maths::ZeroVector3;
}
// match: 0x0158ACA0
const Asura_Vector_3 Sniper2_ServerEntity_Actor::GetRescueApproachPositionFromRight() const
{
    if (m_bCanBeRescuedFromRight) {

        Asura_Vector_3 xRescueRightPos = GetPosition() + Sniper2_Actor_MoveTestsHandler::GetIncapacitatedPickupRightOffsetVec() * GetOrientation();

        Asura_Vector_3 xActorToRescueRightPos = xRescueRightPos - GetPosition();
        xActorToRescueRightPos.Normalise();

        return xRescueRightPos + xActorToRescueRightPos * dbg_fDistToRescueApproachPos;
    }

    return Asura_Maths::ZeroVector3;
}
// match: 0x0158AEC0
unsigned int Sniper2_ServerEntity_Actor::GetForcedFidgetOverride() const
{
    if (GetProjectBrain() != NULL && GetProjectBrain()->IsActive()) {

        return GetProjectBrain()->GetFidgetTemplateOverride();
    }

    return ~0u;
}
// match: 0x0158AF90
// Sniper2_ServerEntity_Actor::IsCausingADisturbance
bool Sniper2_ServerEntity_Actor::IsCausingADisturbance() const
{



    if ((IsStandUp() && GetMovementSpeed() >= SNIPER2_MOVESPEED_MEDIUM) || IsFalling()) {

        return true;
    }
    return false;
}
// match: 0x0158B070
void Sniper2_ServerEntity_Actor::StartUpdating()
{
    SetNeverUpdates(false);
    SetAlwaysUpdateClient(true);

}
// match: 0x0158B0F0
void Sniper2_ServerEntity_Actor::StopUpdating()
{
    SetNeverUpdates(true);
    SetNeverUpdateClient();




}
// match: 0x0158B170
bool Sniper2_ServerEntity_Actor::IsElite() const
{
    if (GetBlueprint() != NULL) {

        return GetBlueprint()->GetParameterAsBool(0x7C6D93A9, false);
    }
    return false;
}
// match: 0x0158B210
bool Sniper2_ServerEntity_Actor::IsPreferredCloser() const
{
    if (GetBlueprint() != NULL) {

        return GetBlueprint()->GetParameterAsBool(0x0AA86375, false);
    }
    return false;
}
// match: 0x0158B2B0
// Sniper2_ServerEntity_Actor::GetSurfaceTypeHash
unsigned int Sniper2_ServerEntity_Actor::GetSurfaceTypeHash() const
{
    unsigned int uSurfaceHash = 0;

    const Asura_Blueprint *pxBlueprint = GetBlueprint();
    if (pxBlueprint != NULL) {

        uSurfaceHash = pxBlueprint->GetParameterAsHash(0xAC705D67, 0);
        if (uSurfaceHash == 0) {

            uSurfaceHash = PARENT::GetSurfaceTypeHash();
        }
    }
    return uSurfaceHash;
}
// match: 0x0158B360
void Sniper2_ServerEntity_Actor::ClearAllAnchorPoints()
{
    m_uAnchorPointGuid = ASURA_GUID_UNREGISTERED;
}
// match: 0x0158B3B0
void Sniper2_ServerEntity_Actor::AddAnchorPoint(unsigned int uGuid)
{
    m_uAnchorPointGuid = uGuid;
}
// match: 0x0158B400
void Sniper2_ServerEntity_Actor::RemoveAnchorPoint(unsigned int uGuid)
{
    if (m_uAnchorPointGuid == uGuid) {

        m_uAnchorPointGuid = ASURA_GUID_UNREGISTERED;
    }
}



// match: 0x0158B460
// Sniper2_ServerEntity_Actor::FillCollisionAvoidanceData
void Sniper2_ServerEntity_Actor::FillCollisionAvoidanceData()
{
    Asura_Bounding_Box xOurBB;
    Asura_Vector_3 xActorCenterPos;
    Asura_Vector_3 xVelocityNormalised;

    if (GetCollisionObject() == NULL) {


        if (!IsControlledByAnyPlayer()) { return; }


        const Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(GetGuid());

        if (pxClient == NULL || pxClient->GetPhysicsObject() == NULL || pxClient->GetPhysicsObject()->GetCollisionObject() == NULL) { return; }

        xOurBB = pxClient->GetPhysicsObject()->GetCollisionObject()->GetBoundingBox();

        if (pxClient->GetPhysicsObject()->GetRigidBodyInstance() == NULL) { return; }

        xActorCenterPos = pxClient->GetPhysicsObject()->GetRigidBodyInstance()->GetCentreOfMass();
        xVelocityNormalised = pxClient->GetPhysicsObject()->GetLinVelocity();

    } else {

        xOurBB = GetCollisionObject()->GetBoundingBox();

        xActorCenterPos = GetCentreOfMass();
        xVelocityNormalised = GetVelocity();
    }


    const float fSpeed = xVelocityNormalised.Normalise();

    xOurBB.Scale(Asura_Vector_3(1.2f, 1.2f, 1.0f));
    const float fOrigBBLength = Asura_Maths::Abs(xOurBB.MaxZ - xOurBB.MinZ);


    Asura_Vector_3 xStartPosToEndPos(Asura_Maths::ZeroVector3);
    float fStartPosToEndPosDist = 0.0f;
    if (fSpeed > 0.0f) {


        m_xCollisionStartPosition = xActorCenterPos + xVelocityNormalised * (-fOrigBBLength * 0.5f);



        m_xCollisionEndPosition = m_xCollisionStartPosition + xVelocityNormalised * (fOrigBBLength + dbg_fBBCollisionExtension);






        xStartPosToEndPos = m_xCollisionEndPosition - m_xCollisionStartPosition;
        fStartPosToEndPosDist = xStartPosToEndPos.Magnitude();


        m_fCollisionCheckSphereRadiusSQ = (fStartPosToEndPosDist * dbg_fBBCollisionRadiusDurationCheckMultiplier) * (fStartPosToEndPosDist * dbg_fBBCollisionRadiusDurationCheckMultiplier);

    } else {

        Asura_Matrix_3x3 xOriMat = GetOrientation();
        Asura_Vector_3 xDirectionFromOrientation(xOriMat.e13, xOriMat.e23, xOriMat.e33);
        m_xCollisionStartPosition = xActorCenterPos + xDirectionFromOrientation * (-fOrigBBLength * 0.5f);
        m_xCollisionEndPosition = xActorCenterPos + xDirectionFromOrientation * (fOrigBBLength * 0.5f);
        xStartPosToEndPos = m_xCollisionEndPosition - m_xCollisionStartPosition;
        fStartPosToEndPosDist = xStartPosToEndPos.Magnitude();


        m_fCollisionCheckSphereRadiusSQ = 0.0f;
    }


    Asura_Matrix_3x3 xOriMat;
    Asura_Bounding_Box xBB;
    xBB.Reset();
    xBB.MinX = xOurBB.MinX;
    xBB.MaxX = xOurBB.MaxX;
    xBB.MinY = xOurBB.MinY;
    xBB.MaxY = xOurBB.MaxY;
    if (fSpeed == 0.0f) {

        xBB.MinZ = xOurBB.MinZ;
        xBB.MaxZ = xOurBB.MaxZ;
        xOriMat = GetOrientation();

    } else {

        xBB.MinZ = -(fStartPosToEndPosDist * 0.5f);
        xBB.MaxZ = fStartPosToEndPosDist * 0.5f;
        Asura_Maths::OrientationFromDirection(xOriMat, xVelocityNormalised);
    }


    Asura_AMatrix3x3 xOriAMat;
    xOriAMat.FromMat3(xOriMat);
    Asura_OBB xOBB(xBB, xOriAMat);


    Asura_Vector_3 xCenterPosVec = m_xCollisionStartPosition + xStartPosToEndPos * 0.5f;
    Asura_AVector3 xCenterPosAVec(xCenterPosVec);
    xOBB.SetCentre(xCenterPosAVec);
    m_xCollisionOBB = xOBB;










}
// match: 0x0158BE60
bool Sniper2_ServerEntity_Actor::GetCollisionAvoidanceEnclosingAABB(Asura_Bounding_Box &xAABB) const
{
    GetCollisionAvoidanceOBB().CalculateEnclosingAABB(xAABB);
    return true;
}
// match: 0x0158BED0
float Sniper2_ServerEntity_Actor::GetAngularVelocityMovement() const
{

    return fSNIPER2_ANGULARVELOCITY_STEERINGVECTOR_NONRESOLVING;
}
// match: 0x0158BF10
float Sniper2_ServerEntity_Actor::GetAngularVelocityMovementNewResolve() const
{

    return fSNIPER2_ANGULARVELOCITY_STEERINGVECTOR_NEW_RESOLVE;
}
// match: 0x0158BF50
float Sniper2_ServerEntity_Actor::GetAngularVelocityMovementResolvingCollision() const
{

    return fSNIPER2_ANGULARVELOCITY_STEERINGVECTOR_RESOLVING;
}
// match: 0x0158BF90
const Asura_DynamicBVH<Sniper2_ServerEntity_Actor> &Sniper2_ServerEntity_Actor::GetBVH()
{



    if (s_bBVHRefreshRequired) {

        s_xBVH.Reset();
        s_bBVHRefreshRequired = false;
    }


    ServerActorBVH_Iterator xIt(GetList());
    s_xBVH.CreateOrRefit<ServerActorBVH_BBRetrievalWrapper>(xIt);

    return s_xBVH;
}
// match: 0x0158C120
// Sniper2_ServerEntity_Actor::AllocateBVHResultsNode
void *Sniper2_ServerEntity_Actor::AllocateBVHResultsNode()
{
    return s_xBVHResultsMempool.Allocate();
}
// match: 0x0158C170
// Sniper2_ServerEntity_Actor::DeallocateBVHResultsNode
void Sniper2_ServerEntity_Actor::DeallocateBVHResultsNode(void *pxPtr)
{
    s_xBVHResultsMempool.Deallocate(pxPtr);
}
// match: 0x0158C1C0
// Sniper2_ServerEntity_Actor::ResetBVH
void Sniper2_ServerEntity_Actor::ResetBVH()
{
    s_xBVH.Reset();
    s_xBVHResultsMempool.ForceReset();
}
// match: 0x0158C220
void Sniper2_ServerEntity_Actor::UpdateCurrentMarkupVolume()
{
    Sniper2_ServerEntity_MarkupVolume *pxMarkerVolume = Sniper2_ServerEntity_MarkupVolume::GetVolumeThatContainsPosition(GetPosition(), m_uCurrentMarkupVolumeGuid);

    if (pxMarkerVolume != NULL) {

        m_uCurrentMarkupVolumeGuid = pxMarkerVolume->GetGuid();

        if (pxMarkerVolume->GetIsIndoors()) {

            m_bIsIndoors = true;

        } else {

            m_bIsIndoors = false;
        }

    } else {

        m_bIsIndoors = false;
    }
}
// match: 0x0158C390
void Sniper2_ServerEntity_Actor::UpdatePlayerLightValue()
{





    Asura_Vector_3 xPosForLightTest;

    const unsigned int uFrameNumber = Asura_Timers::GetFrameNumber();

    switch (uFrameNumber % 3) {

        case 0:
        {
            GetEyesPosition(xPosForLightTest, true);
            break;
        }
        case 1:
        {
            GetChestPosition(xPosForLightTest, true);
            break;
        }
        default:
        {

            Asura_Vector_3 xChestPos;
            GetChestPosition(xChestPos, true);

            Asura_Vector_3 xChestToFeetVec = GetPosition() - xChestPos;
            const float fDistBetweenChestAndFeet = xChestToFeetVec.Normalise();


            xPosForLightTest = xChestPos + xChestToFeetVec * (fDistBetweenChestAndFeet * 0.5f);
        }
    }

    Asura_Lighting_Solution xLightingSolution;

    xLightingSolution.SetPosition(xPosForLightTest);

    Asura_SphericalHarmonics_Order2_RGB xSH;

    xLightingSolution.RecalculateLighting(xSH, true, true);

    Asura_RGBA xLightingValues;




    xLightingValues.m_fR = Asura_Maths::Abs(xSH.m_afRedCoefficients[0]) + Asura_Maths::Abs(xSH.m_afRedCoefficients[1]) + Asura_Maths::Abs(xSH.m_afRedCoefficients[2]) + Asura_Maths::Abs(xSH.m_afRedCoefficients[3]);



    xLightingValues.m_fG = Asura_Maths::Abs(xSH.m_afGreenCoefficients[0]) + Asura_Maths::Abs(xSH.m_afGreenCoefficients[1]) + Asura_Maths::Abs(xSH.m_afGreenCoefficients[2]) + Asura_Maths::Abs(xSH.m_afGreenCoefficients[3]);



    xLightingValues.m_fB = Asura_Maths::Abs(xSH.m_afBlueCoefficients[0]) + Asura_Maths::Abs(xSH.m_afBlueCoefficients[1]) + Asura_Maths::Abs(xSH.m_afBlueCoefficients[2]) + Asura_Maths::Abs(xSH.m_afBlueCoefficients[3]);
    xLightingValues.m_fA = 1.0f;









    xLightingValues.m_fR *= 2.0f;
    xLightingValues.m_fG *= 2.0f;
    xLightingValues.m_fB *= 2.0f;

    const float fLuminance = xLightingValues.GetLuminance();

    switch (uFrameNumber % 3) {

        case 0:
        {
            m_fPlayerLightHeadValue = fLuminance;
            break;
        }
        case 1:
        {
            m_fPlayerLightChestValue = fLuminance;
            break;
        }

        default:
        {
            m_fPlayerLightThighValue = fLuminance;
        }
    }


    m_fPlayerLightValue = (m_fPlayerLightHeadValue + m_fPlayerLightChestValue + m_fPlayerLightThighValue) / 3.0f;
}


















// match: 0x0158C920
// Sniper2_ServerEntity_Actor::TeleportByStaticMessage
void Sniper2_ServerEntity_Actor::TeleportByStaticMessage(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation)
{


    SetHealth(GetMaxHealth());

    if (IsIncapacitated()) {


        SetStance(SNIPER2_CROUCH, NULL, false);
        m_fForceStateTime = Asura_Timers::GetServerAbsoluteTime();
        if (IsPlayer()) {

            RestoreFromIncapacitatedCollisionGroup();

        } else {

            SetIsBeingRescued(false);
        }
    }

    PARENT::TeleportByStaticMessage(xPosition, xOrientation);
}








// data: 0x01E644A0
static ValueAndName s_xActorStanceTypes[4] = {
    { SNIPER2_CROUCH, "Crouching" },
    { SNIPER2_PRONE, "Prone" },
    { SNIPER2_STAND, "Standing" },
    { SNIPER2_INCAPACITATED, "Incapacitated" }
};
// match: 0x0158CA30
// stop: CRC: static-local guard $S1 vs $S4 (3 earlier header statics; bytes identical)
const Asura_String &Sniper2_ServerEntity_Actor::GetStanceTypeString(unsigned int uType) {
    static Asura_String ls_xUnknown("Unknown");

    for (unsigned int u = 0; u <= 9; ++u) {

        if (s_xActorStanceTypes[u].m_uValue == uType) {

            return s_xActorStanceTypes[u].m_xName;
        }
    }

    return ls_xUnknown;
}








// match: 0x0158CB00
// Sniper2_ActorLoadout::Sniper2_ActorLoadout
Sniper2_ActorLoadout::Sniper2_ActorLoadout()
    : m_uItemCount(0), m_bOverridesSet(false), m_uLoadoutBP(0), m_uRifleOverrideBP(0), m_uPistolOverrideBP(0), m_uSMGOverrideBP(0), m_uBinocularsBP(0), m_uRocksBP(0)
{
}
// match: 0x0158CBD0
void Sniper2_ActorLoadout::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    xStream << m_uLoadoutBP;

    xStream << m_uRifleOverrideBP;
    xStream << m_uPistolOverrideBP;
    xStream << m_uSMGOverrideBP;
    xStream << m_uBinocularsBP;
    xStream << m_uRocksBP;

    xStream << m_uItemCount;
    xStream << m_bOverridesSet;

    for (unsigned int u = 0; u < m_uItemCount; ++u) {

        xStream << m_xItemOverrides[u];
        xStream << m_xItemCountOverrides[u];
    }
}
// match: 0x0158CD20
void Sniper2_ActorLoadout::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);

    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        return;
    }

    xReadHelper.Read(0, m_uLoadoutBP);

    xReadHelper.Read(0, m_uRifleOverrideBP);
    xReadHelper.Read(2, m_uPistolOverrideBP, 0u);
    xReadHelper.Read(0, m_uSMGOverrideBP);
    xReadHelper.Read(3, m_uBinocularsBP, 0u);
    xReadHelper.Read(4, m_uRocksBP, 0u);

    unsigned int uItemCount = 0;
    xReadHelper.Read(1, uItemCount);
    SetNumberOfItems(uItemCount);

    xReadHelper.Read(1, m_bOverridesSet);

    bool bBinocsOverride;
    xReadHelper.ReadOld(2, 3, bBinocsOverride);

    for (unsigned int u = 0; u < m_uItemCount; ++u) {

        unsigned int uItemHash = 0;
        unsigned int uItemAmount = 0;

        xReadHelper.Read(1, uItemHash, 0u);
        m_xItemOverrides.PushBack(uItemHash);
        xReadHelper.Read(1, uItemAmount);
        m_xItemCountOverrides.PushBack(uItemAmount);
    }
}


// match: 0x0158D030
// Sniper2_ServerEntity_Actor::CanPlaceDeadActorAt
bool Sniper2_ServerEntity_Actor::CanPlaceDeadActorAt()
{
    if (GetHighPriorityRagdoll()) {

        return true;
    }

    Asura_Vector_3 xDeadBodyPos(m_xDeadPos);
    Asura_Matrix_3x3 xDeadBodyOri(m_xDeadOri);

    Asura_Collision_Box xTempColObj(dbg_xBodyPlacementTestBB);

    xDeadBodyPos.y -= dbg_fBodyPlacementVerticalOffset;


    if (Asura_Physics_System::CanPlaceObjectAt(xDeadBodyPos, xDeadBodyOri, xTempColObj, 4, GetPhysicsObjectHandle(), 0xFFFF, true, false)) {

        return true;
    }

    return false;
}
// match: 0x0158D230
// Sniper2_ServerEntity_Actor::GetIsVehiclePassenger
bool Sniper2_ServerEntity_Actor::GetIsVehiclePassenger()
{


    if (m_bIsTankCommander || m_bIsTruckDriver || m_bIsTruckFrontPassenger || m_bIsTruckTrooper1 || m_bIsTruckTrooper2 || m_bIsTruckTrooper3 || m_bIsTruckTrooper4 || m_bIsTruckTrooper5 || m_bIsTruckTrooper6 || m_bIsCarDriver || m_bIsCarFrontPassenger || m_bIsCarBackPassenger1 || m_bIsCarBackPassenger2) {

        return true;
    }

    return false;
}
// match: 0x0158D3A0
void Sniper2_ServerEntity_Actor::ClearVehiclePassengerFlag()
{
    m_bIsTankCommander = false;
    m_bIsTruckDriver = false;
    m_bIsTruckFrontPassenger = false;
    m_bIsTruckTrooper1 = false;
    m_bIsTruckTrooper2 = false;
    m_bIsTruckTrooper3 = false;
    m_bIsTruckTrooper4 = false;
    m_bIsTruckTrooper5 = false;
    m_bIsTruckTrooper6 = false;
    m_bIsCarDriver = false;
    m_bIsCarFrontPassenger = false;
    m_bIsCarBackPassenger1 = false;
    m_bIsCarBackPassenger2 = false;
}
