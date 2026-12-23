#pragma once

#include "AI/Sniper2_Nav_Types.h"
#include "Collections/Deprecated/Asura_List.h"
#include "Core/Asura_Enum_Wrapper.h"
#include "Core/Axon_Brain.h"
#include "Core/Sniper2_CollisionAvoidance_Controller.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Entity/Asura_Entity.h"
#include "Knowledge/Sniper2_Knowledge.h"
class Asura_Any_Type;
class Asura_Blackboard;
struct Asura_Blackboard_Var_Ref;
class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Ent_Prop_Enumerator;
template <typename T> class Asura_Graph;
class Asura_Matrix_3x3;
class Asura_Message;
namespace Asura_Navigation { class TestParams; }
class Asura_String;
class Asura_Vector_2;
class Asura_Vector_3;
class Axon_Behaviour;
class Sniper2_Actor_BrainInterface;
class Sniper2_BehaviourParams_BTD_ModifyTraversal;
class Sniper2_ClientEntity_Actor;
class Sniper2_Knowledge;
class Sniper2_Knowledge_System_Actor;
class Sniper2_ServerEntity_Actor;
class Sniper2_ServerEntity_Squad_Infantry;
class Sniper2_SquadTarget;

// guess: Sniper2_SquadTargetingInfo: out-of-line functions in Axon_Project_Brain.cpp (1)
class Sniper2_SquadTargetingInfo {
public:
    Sniper2_SquadTargetingInfo();
    /* 0x0000 */ Asura_Enum_Wrapper m_xRole;
    /* 0x0008 */ unsigned int m_uTargetGuid;
    /* 0x000C */ Asura_Vector_3 m_xTargetPosition;
};




enum SNIPER2_TOUCH_KNOWLEDGE_TYPE {
    SNIPER2_TOUCH_TYPE_COLLISION = 0,
    SNIPER2_TOUCH_TYPE_DAMAGE = 1,
    SNIPER2_TOUCH_TYPE_NUM_ENTRIES = 2,
};

enum SNIPER2_AI_WEAPON_TYPE {
    SNIPER2_AI_WEAPON_PISTOL = 0,
    SNIPER2_AI_WEAPON_MG = 1,
    SNIPER2_AI_WEAPON_RIFLE = 2,
    SNIPER2_AI_WEAPON_OTHER = 3,
    SNIPER2_AI_WEAPON_NUM_ENTRIES = 4,
};

// guess: the header of these two enums and four hashes: every object that uses them reads this one
const unsigned int s_uSNIPER2_AI_ALERT_STATE_ENUM_HASH = 0xD36B84F3;
const unsigned int s_uSNIPER2_AI_TOUCH_TYPE_ENUM_HASH = 0x828A3CF7;
const unsigned int s_uSNIPER2_AI_WEAPON_TYPE_ENUM_HASH = 0xE03CC082;
const unsigned int s_uSNIPER2_AI_VISION_TYPE_ENUM_HASH = 0xB2256636;









































































































































// vtable: 0x019C7820
class Axon_Project_Brain : public Axon_Brain {
public:
    typedef Axon_Brain PARENT;
public:
    Axon_Project_Brain(Sniper2_Actor_BrainInterface &xOwnerInterface);
    virtual ~Axon_Project_Brain();
    virtual void DoPerFrameUpdate(const float fTimeslice);
    virtual void Shutdown();
    virtual void Initialise();
    virtual void PostLoadInitialise();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void CreateInitialBehaviours();
    virtual bool IsInRangeOfFinalDestination(float fRange); // vtable +0x124
    virtual Asura_Blackboard *GetBlackboard(const unsigned int uBlackboardTemplateHashID) const;
    virtual bool GetBlackboardVar(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, Asura_Any_Type &xAnyType) const;
    virtual bool SetBlackboardVar(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, const Asura_Any_Type &xAnyType);
    virtual bool GetBlackboardVarName(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, Asura_String &xName) const;
    float GetAnimationMovementSpeed(float fApproximation) const;
    virtual void GetVelocity(Asura_Vector_3 &xVelocity) const;
    virtual void SetVelocity(const Asura_Vector_3 &xVelocity, const Axon_Brain::SetParams &xSetParams);
    virtual void GetOrientation(Asura_Matrix_3x3 &xOrientation) const;
    virtual void SetOrientation(const Asura_Matrix_3x3 &xOrientation, const Axon_Brain::SetParams &xSetParams);
    virtual void SetOrientation(const Asura_Vector_3 &xForwardDirection, const Axon_Brain::SetParams &xSetParams);
    virtual void GetLookDirection(Asura_Vector_3 &xDirection) const;
    virtual void SetLookDirection(const Asura_Vector_3 &xDirection, const Axon_Brain::SetParams &xSetParams);
    virtual void SetLookPosition(const Asura_Vector_3 &xPosition, const Axon_Brain::SetParams &xSetParams);
    virtual float GetLookAheadDistance() const;
    void ResetOrientationToActorOrientation();
    void SetMaxAimDirAngularVelocity(float);
    float GetMaxAimDirAngularVelocity() const;
    const Asura_Vector_3 &ResetMovementDirection();
    void ForceMovementDirection(const Asura_Vector_3 &xMovementDirection);
    const Asura_Vector_3 &SetMovementDirection(const Asura_Vector_3 &xDirection);

    // match: 0x01470250
    const Asura_Vector_3 &GetMovementDirection() const { return m_xCurrentMovementDirection; }
    const Asura_Vector_3 &GetDesiredMovementDirection() const;
    // match: 0x0146F4E0
    void SetMaxMoveDirAngularVelocity(const float fVelocity) { m_fMaxMoveDirAngularVelocity = fVelocity; }

    float GetMaxMoveDirAngularVelocity() const;
    bool WillOrbitPosition(const Asura_Vector_3 &xPosition) const;
    const Sniper2_BehaviourParams_BTD_ModifyTraversal *GetModifyTraversalParams(const Axon_Behaviour &xThisBehaviour) const;
    Sniper2_Knowledge_System_Actor *GetActorKnowledgeSystem() const;
    void CreateInitialKnowledge(bool bPlayerKnowledge);
    void CreateVisionKnowledgeOfTarget(unsigned int uTargetGuid, const Asura_Vector_3 &xTargetPosition, const Asura_Vector_3 &xTargetFootPosition);
    void CreateHearingKnowledgeOfTarget(unsigned int uTargetGuid, const Asura_Vector_3 &xTargetPosition, unsigned int uSoundType, unsigned int uUniqueSoundID);
    void UpdateKnowledgeOfTarget(const Sniper2_SquadTarget *pxTarget);



    // match: 0x01453BD0
    Sniper2_Actor_BrainInterface &GetInterface() { return m_xActorInterface; }
    // match: 0x01453D40
    const Sniper2_Actor_BrainInterface &GetInterface() const { return m_xActorInterface; }

    Sniper2_ClientEntity_Actor *GetClientActor();
    Sniper2_ServerEntity_Actor &GetActor();
    const Sniper2_ServerEntity_Actor &GetActor() const;
    void SendTurnMessage(float fTurnAngle);
    void RegisterDamage(unsigned int uSourceGuid, float fDamageAmount, unsigned int uDamageType);
    virtual const Asura_Navigation::TestParams &GetTestParams() const;



    // match: 0x01483410
    void SetAISniperShouldMiss(const bool bAISniperShouldMiss) { m_bAISniperShouldMiss = bAISniperShouldMiss; }
    // match: 0x01454920
    bool GetAISniperShouldMiss() const { return m_bAISniperShouldMiss; }
    void GetAISniperShotAimDir(const Asura_Vector_3 &xMuzzlePosition, Asura_Vector_3 &xShotAimDir);
    void GetAISniperNearMissPosition(const Sniper2_ServerEntity_Actor &xTargetActor, const Asura_Vector_3 &xMuzzlePosition, Asura_Vector_3 &xTargetPosition);
    void DecrementNumInitialMisses();
    // match: 0x01489820
    float GetSniperTimeDelayBetweenShots() const { return m_fSniperTimeDelayBetweenShots; }
    // match: 0x01483460
    float GetSniperTimeShootLastSeenTarget() const { return m_fSniperTimeShootLastSeenTarget; }
    // match: 0x014839F0
    float GetCosineProneSniperMaxAngleToTarget() const { return m_fCosineProneSniperMaxAngleToTarget; }
    void GenerateNumShotsBeforeRelocateFromMinMax();
    void DecrementNumShotsBeforeRelocate();
    // match: 0x01484490
    unsigned int GetNumShotsBeforeRelocate() const { return m_uNumShotsBeforeRelocate; }
    bool ShouldSniperDoGlint() const;
    void SniperDoGlint();
    void ForceVelocity(const Asura_Vector_3 &xVelocity);
    // match: 0x0144D0D0
    SNIPER2_AI_ALERT_STATE GetAlertState() const { return m_eAlertState; }
    Sniper2_ServerEntity_Squad_Infantry *GetSquad() const;

    // match: 0x0146B6A0
    Sniper2_CollisionAvoider_Actor &GetCollisionAvoider() { return m_xCollisionAvoider; }
    void RequestActiveCollisionAvoidance(const Sniper2_CollisionAvoider::AvoidanceData &xObjectToAvoid);
    // match: 0x01480A90
    void SetActiveAvoidance(bool bActivelyAvoiding) { m_bActivelyAvoiding = bActivelyAvoiding; }
    // match: 0x014678D0
    unsigned int GetCurrentAnimTemplateID() { return m_xCurrentAnimTmplData.m_uAnimTemplateSequenceID; }


























    // match: 0x0148EF30
    bool GetInitiallyAlerted() const { return m_bInitiallyAlerted; }
    virtual Sniper2_Knowledge_System_Actor *CreateKnowledgeSystem(); // vtable +0x128



    // match: 0x0145EF00
    Sniper2_Knowledge_System_Actor *GetKnowledgeSystem() const { return m_pxKnowledgeSystem; }
    unsigned int GetBestTargetGuid() const;
    const Sniper2_Knowledge *GetBestKnowledge() const;
    const Sniper2_Knowledge *GetBestHearingKnowledge() const;
    const Sniper2_Knowledge *GetKnowledgeOfActor(unsigned int uActorGuid) const;
    bool ShouldDiscardOldKnowledge() const;
    virtual bool CanSee(const unsigned int uTargetGuid, const float fMaxKnowledgeAge) const;
    virtual void DoRenderDebugInfo();
    void RenderTacticalRoute();
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual bool SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &xAdditionalData);
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;

















    // match: 0x0147FD60
    TacticalNavData &GetTacticalNavData() { return m_xNavData; }
    // match: 0x014A8EA0
    void SetActorToRescueGuid(const unsigned int uGuid) { m_uActorToRescueGuid = uGuid; }
    // match: 0x0144ACB0
    unsigned int GetActorToRescueGuid() const { return m_uActorToRescueGuid; }


    void TestAndSetRescuePositionAsLeftOrRight();
    Asura_Vector_3 GetRescueApproachPosition() const;
    Asura_Vector_3 GetRescuePosition() const;



    // match: 0x014568D0
    bool IsRescuingFromLeft() const { return m_bRescuingFromLeft; }
    void SetResuscitateOnTheSpotUsingProbability();
    Asura_Vector_3 GetTurretToMountPosition() const;
    Asura_Vector_3 GetTurretToMountApproachPosition() const;
    Asura_Vector_3 GetTurretIdleAimPosition() const;
    void SetTurretToMountGuid(unsigned int uTurretToMountGuid, bool bDesignerForced);



    // match: 0x01456DC0
    unsigned int GetTurretToMountGuid() const { return m_uTurretToMountGuid; }
    void RequestDismountTurret();
    // match: 0x01487130
    void ClearDismountTurretRequest() { m_bRequestDismountTurret = false; }
    // match: 0x01487180
    void SetIsDismountingTurret(const bool bIsDismountingTurret) { m_bIsDismountingTurret = bIsDismountingTurret; }


    void ClearMemberVariablesInRescuedActor();
    // match: 0x01482620
    void SetCurrentSniperPointGuid(const unsigned int uSniperPointGuid) { m_uCurrentSniperPoint = uSniperPointGuid; }
    // match: 0x014823A0
    unsigned int GetCurrentSniperPointGuid() const { return m_uCurrentSniperPoint; }


    void CreateAndActivateInitialBehaviourTree();
    void CreateAndPushNewBehaviourTree(unsigned int uBTHashID);
    // match: 0x01634850
    void ResetToBeingContentWithRole() { m_bContentWithRole = true; }

    float GetBurstFireMinPause() const;
    float GetBurstFireMaxPause() const;
    void GetBurstFireMinAndMaxPause(float &fMinPause, float &fMaxPause, float fDistanceToTaget);
    float GetBurstFireTurretMinPause() const;
    float GetBurstFireTurretMaxPause() const;
    void GetBurstFireTurretMinAndMaxPause(float &fMinPause, float &fMaxPause, float fDistanceToTaget);
    bool HasForcedTarget() const;
    bool IsForcedTargetAnActor() const;




    // match: 0x0158AF50
    unsigned int GetFidgetTemplateOverride() const { return m_uFidgetTemplateOverride; }
    // match: 0x01496100
    void SetFidgetTemplateOverride(unsigned int uFidgetTemplate) { m_uFidgetTemplateOverride = uFidgetTemplate; }
    // match: 0x01491050
    void SetReactingToGrenade(bool bReacting) { m_bReactingToGrenade = bReacting; }
    // match: 0x01488AD0
    bool IsReactingToGrenade() const { return m_bReactingToGrenade; }
    // match: 0x0148A530
    static float GetFriendlyFireRange() { return s_fFriendlyFireRange; }
    // match: 0x0148A570
    static float GetFriendlyFireSineHalfHorizontalConeAngle() { return s_fFriendlyFireSineHalfHorizontalConeAngle; }
    // match: 0x0148A5B0
    static float GetFriendlyFireSineHalfVerticalConeAngle() { return s_fFriendlyFireSineHalfVerticalConeAngle; }
    // match: 0x01544B60
    const Sniper2_SquadTargetingInfo &GetCurrentTargetingInfo() const { return m_xCurrentTargetingInfo; }








    enum AI_SKILL_LEVELS {
        AI_SKILL_LEVEL_LOW = 0,
        AI_SKILL_LEVEL_MEDIUM = 1,
        AI_SKILL_LEVEL_HIGH = 2,
        NUM_AI_SKILL_LEVELS = 3,
    };
    Axon_Project_Brain::AI_SKILL_LEVELS GetAISkillLevel() const;

    enum WEAPON_STATES {
        WEAPON_STATE_IDLE = 0,
        WEAPON_STATE_FIREING = 1,
        WEAPON_STATE_RELOADING = 2,
    };

    enum WEAPON_MODE {
        WEAPON_MODE_NORMAL = 0,
        WEAPON_MODE_SCOPED = 1,
    };
    void SetWeaponModeScoped();
    void SetWeaponModeNormal();
    void SetWeaponState(Axon_Project_Brain::WEAPON_STATES eWeaponState);
    Axon_Project_Brain::WEAPON_STATES GetWeaponState() const;
    Asura_Vector_3 &GetDesiredAimDirection();
    Asura_Vector_3 &GetCurrentAimDirection();
    struct WPInfo { /* 0x0000 */ unsigned int m_uWPID; /* 0x0004 */ unsigned int m_uScore; };
    /* 0x0138 */ Asura_List<Axon_Project_Brain::WPInfo> m_xWPInfoList;
    void RenderPosEvalResults();
    void DestroyList();
    static unsigned int s_uPosEvalRenderGuid;
    Axon_Behaviour *GetBehaviour(unsigned int uBehaviourID);
protected:
    virtual void RegisterCallbacks();
    virtual void UnregisterCallbacks();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void UpdateKnowledge(float fTimeslice); // vtable +0x12C
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual void OnPause();
    virtual bool IsPosAndOriContextHigherPriority(unsigned int uCurrentContext, unsigned int uRequestedContext);
    virtual void PushOwnerPhysicsObjectType(const int iType);
    virtual void PopOwnerPhysicsObjectType();
    virtual unsigned int GetBehaviourSize(const unsigned int uBehaviourType) const;
    virtual Asura_String GetBehaviourName(const unsigned int uBehaviourType) const;
    virtual Axon_Behaviour *CreateBehaviourHere(const unsigned int uBehaviourType, void *pMemory);
    virtual void InitialiseTestParams(const Asura_Blueprint &xBlueprint);

























    // match: 0x014519D0
    void DoKnowledgeUpdate(const float fTimeslice) { UpdateKnowledge(fTimeslice); }
    void DoKnowledgePerFrameUpdate(float fTimeslice);
    void UpdateMovementDirection(float fTimeslice);
    void UpdateAimDirection(float fTimeslice);
    bool UpdateClientActorPointer();
    void UpdateShouldUseTurretBehaviour();
    bool GetCurrentThreatVisible() const;
    bool HasGrenade() const;
    Asura_Vector_3 GetPredictedProjectileImpactPos() const;
    void SetAlertState(SNIPER2_AI_ALERT_STATE eAlertState);
    void AddToSquad();
    void RemoveFromSquad();
    bool UseRescueBehaviour() const;













    // match: 0x0145A400
    bool ShouldResuscitateOnTheSpot() const { return m_bResuscitateOnTheSpot; }
    bool UseTurretBehaviour() const;
    bool ShouldDismountTurret() const;
    bool IsAtSniperPoint() const;
    float GetAISniperHitTargetProbabilityAtDistance(float fDistanceToTarget) const;
    void CullInactiveReferences(Axon_Behaviour *pxBehaviour) const;
    /* 0x0144 */ int m_iKnowledgeUpdateHandle;
    /* 0x0148 */ Sniper2_Knowledge_System_Actor *m_pxKnowledgeSystem;
private:
    /* 0x014C */ Asura_Blackboard *m_pxBlackboard;
    /* 0x0150 */ Sniper2_Actor_BrainInterface &m_xActorInterface;
    /* 0x0154 */ Sniper2_ClientEntity_Actor *m_pxClientOwnerActor;
    /* 0x0158 */ mutable Asura_Navigation::Sniper2_TestParams m_xTestParams;
    /* 0x019C */ Asura_Vector_3 m_xCurrentAimDirection;
    /* 0x01A8 */ Asura_Vector_3 m_xDesiredAimDirection;
    /* 0x01B4 */ float m_fMaxAimDirAngularVelocity;
    /* 0x01B8 */ float m_fAimingEaseTimer;
    /* 0x01BC */ Asura_Vector_3 m_xCurrentMovementDirection;
    /* 0x01C8 */ Asura_Vector_3 m_xDesiredMovementDirection;
    /* 0x01D4 */ float m_fMaxMoveDirAngularVelocity;
    /* 0x01D8 */ bool m_bUseAnimMovement;
    /* 0x01DC */ float m_fTurnLimit;
    /* 0x01E0 */ Axon_Project_Brain::WEAPON_STATES m_eWeaponState;
    /* 0x01E4 */ Axon_Project_Brain::WEAPON_MODE m_eWeaponMode;
    /* 0x01E8 */ Axon_Project_Brain::AI_SKILL_LEVELS m_eSkillLevel;
    /* 0x01EC */ bool m_bNextShotHit;
    /* 0x01F0 */ SNIPER2_AI_ALERT_STATE m_eAlertState;
    /* 0x01F4 */ bool m_bInitiallyAlerted;
    /* 0x01F5 */ bool m_bCouldAttackObstruction;
    /* 0x01F8 */ Sniper2_CollisionAvoider_Actor m_xCollisionAvoider;
    /* 0x0258 */ int m_iCollisionUpdateHandle;
    /* 0x025C */ TacticalNavData m_xNavData;
    /* 0x0270 */ Asura_Vector_3 m_xOldFwdForAimDirReset;
    /* 0x027C */ bool m_bGotOldFwdForAimDirReset;
    /* 0x027D */ bool m_bContentWithRole;
    /* 0x0280 */ Sniper2_SquadTargetingInfo m_xCurrentTargetingInfo;
    /* 0x0298 */ Sniper2_SquadTargetingInfo m_xDesiredTargetingInfo;
    /* 0x02B0 */ unsigned int m_uActorToRescueGuid;
    /* 0x02B4 */ bool m_bRescuingFromLeft;
    /* 0x02B5 */ bool m_bResuscitateOnTheSpot;
    /* 0x02B8 */ unsigned int m_uTurretToMountGuid;
    /* 0x02BC */ bool m_bForcedToMountTurret;
    /* 0x02BD */ bool m_bUseTurretBehaviour;
    /* 0x02BE */ bool m_bRequestDismountTurret;
    /* 0x02BF */ bool m_bIsDismountingTurret;
    /* 0x02C0 */ Asura_GuidAndUserData m_xForcedTarget;
    /* 0x02C8 */ Asura_GuidAndUserData m_xDesiredCoverpoint;
    /* 0x02D0 */ Asura_GuidAndUserData m_xCurrentCoverpoint;
    /* 0x02D8 */ Asura_Hash_ID_Wrapper m_xReturnToCoverAnim;
    /* 0x02E0 */ Asura_GuidAndUserData m_xDesiredSniperPoint;
    /* 0x02E8 */ Asura_GuidAndUserData m_xCurrentSniperPoint;
    /* 0x02F0 */ unsigned int m_uCurrentSniperPoint;
    /* 0x02F4 */ bool m_bAISniperShouldMiss;
    /* 0x02F8 */ unsigned int m_uNumInitialMisses;
    /* 0x02FC */ float m_fInitialMissesMinRange;
    /* 0x0300 */ float m_fAlwaysMissHitObjectProbability;
    /* 0x0304 */ float m_fAlwaysMissHitObjectCooldownTime;
    /* 0x0308 */ float m_fNearMissMaxRange;
    /* 0x030C */ float m_fNearMissHitObjectProbability;
    /* 0x0310 */ float m_fNearMissHitObjectCooldownTime;
    /* 0x0314 */ float m_fNearMissHitObjectCooldownTimer;
    /* 0x0318 */ float m_fNearMissHitPolyProbability;
    /* 0x031C */ unsigned int m_uNumShotsBeforeRelocate;
    /* 0x0320 */ unsigned int m_uMinShotsBeforeRelocate;
    /* 0x0324 */ unsigned int m_uMaxShotsBeforeRelocate;
    /* 0x0328 */ float m_fHitProbability;
    /* 0x032C */ float m_fHitProbabilityRange;
    /* 0x0330 */ Asura_Graph<float> *m_pxAISniperHitProbabilityDistanceGraph;
    /* 0x0334 */ float m_fSniperTimeDelayBetweenShots;
    /* 0x0338 */ float m_fSniperTimeShootLastSeenTarget;
    /* 0x033C */ float m_fCosineProneSniperMaxAngleToTarget;
    /* 0x0340 */ float m_fSniperTimeDelayBetweenGlints;
    /* 0x0344 */ float m_fSniperTimeSinceLastGlint;
    /* 0x0348 */ float m_fCosinePlayerLookAngleToSeeGlint;
    /* 0x034C */ int m_iCurrentAIRequestedPhysicsObjectType;
    /* 0x0350 */ float m_fBurstFireMinPause;
    /* 0x0354 */ float m_fBurstFireMaxPause;
    /* 0x0358 */ Asura_Graph<Asura_Vector_2> *m_pxBurstFirePauseVSDistanceGraph;
    /* 0x035C */ float m_fBurstFireMaxDistance;
    /* 0x0360 */ float m_fBurstFireTurretMinPause;
    /* 0x0364 */ float m_fBurstFireTurretMaxPause;
    /* 0x0368 */ Asura_Graph<Asura_Vector_2> *m_pxBurstFireTurretPauseVSDistanceGraph;
    /* 0x036C */ float m_fBurstFireTurretMaxDistance;
    /* 0x0370 */ unsigned int m_uFidgetTemplateOverride;
    /* 0x0374 */ bool m_bReactingToGrenade;
    /* 0x0375 */ bool m_bActivelyAvoiding;
    static bool s_bAISkillLevelProbabilityLoaded;
    static float s_afAISkillLevelHitProbabilities[NUM_AI_SKILL_LEVELS];
    static unsigned int s_auAISkillBPsHashIDs[NUM_AI_SKILL_LEVELS];
    static bool s_bFriendlyFireParamsLoaded;
    static float s_fFriendlyFireRange;
    static float s_fFriendlyFireHorizontalConeAngle;
    static float s_fFriendlyFireVerticalConeAngle;
    static float s_fFriendlyFireSineHalfHorizontalConeAngle;
    static float s_fFriendlyFireSineHalfVerticalConeAngle;
    static const unsigned int uCURRENT_CHUNK_VERSION = 11;
};
// addr: 0x01E61E48
extern unsigned int uSNIPER2_COVER_LOW_POPIN_LEFT;
// addr: 0x01E61E50
extern unsigned int uSNIPER2_COVER_LOW_POPIN_RIGHT;
// addr: 0x01E61E58
extern unsigned int uSNIPER2_COVER_LOW_POPIN_BEHIND;
// addr: 0x01E61E60
extern unsigned int uSNIPER2_COVER_HIGH_POPIN_LEFT;
// addr: 0x01E61E68
extern unsigned int uSNIPER2_COVER_HIGH_POPIN_RIGHT;
// addr: 0x01E61E44
extern unsigned int uSNIPER2_COVER_LOW_POPOUT_LEFT;
// addr: 0x01E61E4C
extern unsigned int uSNIPER2_COVER_LOW_POPOUT_RIGHT;
// addr: 0x01E61E54
extern unsigned int uSNIPER2_COVER_LOW_POPOUT_BEHIND;
// addr: 0x01E61E5C
extern unsigned int uSNIPER2_COVER_HIGH_POPOUT_LEFT;
// addr: 0x01E61E64
extern unsigned int uSNIPER2_COVER_HIGH_POPOUT_RIGHT;































// addr: 0x01A315AC
extern const char *s_szSniper2AIAlertStateDescription;
// addr: 0x01A315B0
extern const char *s_szSniper2AIRouteTypeDescription;
// addr: 0x01A315B4
extern const char *s_szSniper2AITouchTypeDescription;
// addr: 0x01A315B8
extern const char *s_szSniper2PosMovementOffsetOperationDescription;
// addr: 0x01A315BC
extern const char *s_szSniper2OriMovementOffsetOperationDescription;
// addr: 0x01A315C0
extern const char *s_szSniper2MovementStateDescription;
// addr: 0x01A315C4
extern const char *s_szSniper2MovementSpeedDescription;
// addr: 0x01A315C8
extern const char *s_szSniper2AIWeaponTypeDescription;
// addr: 0x01A315CC
extern const char *s_szSniper2AIDialogueTypeDescription;
// addr: 0x01A315D0
extern const char *s_aszSniper2AIDialogueTypeStrings[22];
// addr: 0x01A31628
extern const char *s_aszSniper2AIAlertStateStrings[SNIPER2_ALERT_STATE_NUM_ENTRIES];
// addr: 0x01A31638
extern const char *s_aszSniper2RouteTypeStringsStrings[MAX_ROUTE_TYPES];
// addr: 0x01A31640
extern const char *s_aszSniper2AITouchTypeStrings[SNIPER2_TOUCH_TYPE_NUM_ENTRIES];
// addr: 0x01A31648
extern const char *s_aszSniper2PosMovementOffsetOperationStrings[4];
// addr: 0x01A31658
extern const char *s_aszSniper2OriMovementOffsetOperationStrings[4];
// addr: 0x01A31668
extern const char *s_aszSniper2MovementStateStrings[11];
// addr: 0x01A31694
extern const char *s_aszSniper2MovementSpeedStrings[4];
// addr: 0x01A316A4
extern const char *s_aszSniper2AIWeaponTypeStrings[SNIPER2_AI_WEAPON_NUM_ENTRIES];



// addr: 0x01E61E6C
extern float fSNIPER_LOW_COVER_LEFT_MOVE_AMOUNT_SIDE;
// addr: 0x01E61E70
extern float fSNIPER_LOW_COVER_LEFT_MOVE_AMOUNT_BACK;
// addr: 0x01E61E74
extern float fSNIPER_LOW_COVER_RIGHT_MOVE_AMOUNT_SIDE;
// addr: 0x01E61E78
extern float fSNIPER_LOW_COVER_RIGHT_MOVE_AMOUNT_BACK;
// addr: 0x01E61E7C
extern float fSNIPER_LOW_COVER_BEHIND_MOVE_AMOUNT_BACK;
// addr: 0x01E61E80
extern float fSNIPER_HIGH_COVER_LEFT_MOVE_AMOUNT_SIDE;
// addr: 0x01E61E84
extern float fSNIPER_HIGH_COVER_LEFT_MOVE_AMOUNT_BACK;
// addr: 0x01E61E88
extern float fSNIPER_HIGH_COVER_RIGHT_MOVE_AMOUNT_SIDE;
// addr: 0x01E61E8C
extern float fSNIPER_HIGH_COVER_RIGHT_MOVE_AMOUNT_BACK;

enum Sniper2_PosAndOri_Context_IDs {
    SNIPER2_POSANDORI_CONTEXT_CAMP = AXON_POSANDORI_CONTEXT_FIRST_PROJECT_SPECIFIC,
    SNIPER2_POSANDORI_STOP_AND_SHOOT = 1001,
    SNIPER2_POSANDORI_CONTEXT_REACTTOGRENADE = 1002,
};
