#pragma once

#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Actor/Sniper2_Actor_PhysicsObjectHandler.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Sniper2_Interpolator.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Inventory/Sniper2_Inventory_Item.h"

template <int N> struct ASURA_STATIC_ASSERTION_FAILURE;
class Asura_AMatrix3x3;
class Asura_AVector3;
class Asura_AnimationFromPose_RootPosAndOriFunctor;
class Asura_Bounding_Box;
class Asura_Chunk_Memory_Stream;
class Asura_ClientEntity_PickupObject;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_MetaTag_Query;
class Asura_Move;
class Asura_Physics_Object;
class Asura_Quat;
class Asura_Ragdoll_Wrapper;
class Asura_Value;
class Asura_Vector_3;
class Axon_GS2_AnimSequenceData_Handler;
class Sniper2_Actor_Camera;
class Sniper2_Actor_HUDHandler;
class Sniper2_Actor_HeartRateHandler;
class Sniper2_Actor_InputHandler;
class Sniper2_Actor_MoveTestsHandler;
class Sniper2_ClientEntity_Pickup;
class Sniper2_Collision_Descriptor;
class Sniper2_EntityDamage_ApplyDirectional;
class Sniper2_EntityDamage_ApplyToEntity;
struct Sniper2_Flinch_Blend;
class Sniper2_InventoryWeapon_RangedWeapon;
class Sniper2_Inventory_System;
class Sniper2_Message_Actor_ClientUpdate;
class Sniper2_Vertebrate_AnimationHandler;

// guess: SNIPER2_BODY_PART: read by 212 modules; narrowest common header (212 readers); moved here to break include cycle with Sniper2_Actor_MoveTestsHandler.h
// pdbx: 0xD5F3, 4 bytes
enum SNIPER2_BODY_PART {
    SNIPER2_BODY_PART_RIGHT_LEG = 0,
    SNIPER2_BODY_PART_RIGHT_LOWERLEG = 1,
    SNIPER2_BODY_PART_LEFT_LEG = 2,
    SNIPER2_BODY_PART_LEFT_LOWERLEG = 3,
    SNIPER2_BODY_PART_RIGHT_ARM = 4,
    SNIPER2_BODY_PART_RIGHT_LOWERARM = 5,
    SNIPER2_BODY_PART_LEFT_ARM = 6,
    SNIPER2_BODY_PART_LEFT_LOWERARM = 7,
    SNIPER2_BODY_PART_HEAD = 8,
    SNIPER2_BODY_PART_CHEST = 9,
    SNIPER2_BODY_PART_CROTCH = 10,
    SNIPER2_BODY_PART_BUTT = 11,
    SNIPER2_BODY_PART_ABDOMEN = 12,
    SNIPER2_NUM_BODY_PARTS = 13,
};


















// pdbx: 0xD785, 24 bytes
class Sniper2_Focus_History {
public:
    // match: 0x01547EC0
    Sniper2_Focus_History() : m_pfFocusValues(NULL), m_uCurrIndex(0), m_uMaxIndex(0), m_fUpdateRate(0.1f), m_fLastUpdateTime(0.0f), m_bGetRangeFromReticle(true) {
    }

    // match: 0x01548D90
    ~Sniper2_Focus_History() {
        delete[] m_pfFocusValues;
    }
    // match: 0x01554590

    void Initialise(unsigned int uNumVals, float fInitialValue, float fSamplesPerFrame) {

        delete[] m_pfFocusValues;
        m_pfFocusValues = NULL;

        if (uNumVals == 0) {

            ASURA_ASSERTF(false, "Focus history set to 0, should be at least 1 (setting to 1 now)");
            uNumVals = 1;
        }

        m_uMaxIndex = uNumVals;
        m_pfFocusValues = new float[uNumVals];
        m_uCurrIndex = 0;

        for (unsigned int u = 0; u < m_uMaxIndex; ++u) {

            m_pfFocusValues[u] = fInitialValue;
        }


        if (fSamplesPerFrame < 0.33f) {

            ASURA_ASSERTF(false, "Focus history sample rate in Player.ScopeCamera blueprint is set to %f which is very low. Setting to once every 3 seconds (sample rate of 0.33).", fSamplesPerFrame);
            fSamplesPerFrame = 0.33f;
        }

        m_fUpdateRate = 1.0f / fSamplesPerFrame;
    }
    // match: 0x0154DF00

    float GetMinFocusValue() const {
        float fMin = LargeFloat;
        for (unsigned int u = 0; u < m_uMaxIndex; ++u) {

            if (m_pfFocusValues[u] < fMin) {

                fMin = m_pfFocusValues[u];
            }
        }
        return fMin;
    }
    // match: 0x0154DFA0

    float GetMaxFocusValue() const {
        float fMax = -1.0f;
        for (unsigned int u = 0; u < m_uMaxIndex; ++u) {

            if (m_pfFocusValues[u] > fMax) {

                fMax = m_pfFocusValues[u];
            }
        }
        return fMax;
    }
    // match: 0x016D66B0

    bool HistoryCanBeUpdated() const {

        const float fGameTime = Asura_Timers::GetServerAbsoluteTime();
        const float fDelta = fGameTime - m_fLastUpdateTime;

        if (fDelta < m_fUpdateRate) {

            return false;
        }

        return true;
    }
    // match: 0x016D6730

    void AddValueToFocusHistory(const float fVal) {
        if (m_uMaxIndex != 0) {

            const float fDefaultMinSampleDifference = 0.5f;
            const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0xA4A1F279);
            const float fFocusHistoryDelta = pxBP ? pxBP->GetParameterAsFloat(0xC34F627D, fDefaultMinSampleDifference) : fDefaultMinSampleDifference;




            for (unsigned int u = 0; u < m_uMaxIndex; u++) {

                if (Asura_Maths::ApproximatelyEquals(fVal, m_pfFocusValues[u], fFocusHistoryDelta)) {


                    return;
                }
            }

            m_pfFocusValues[m_uCurrIndex++] = fVal;
            if (m_uCurrIndex >= m_uMaxIndex) {

                m_uCurrIndex = 0;
            }


            m_fLastUpdateTime = Asura_Timers::GetServerAbsoluteTime();
        }
    }
    // match: 0x016D6950

    void ToggleFocusFromReticle() {
        m_bGetRangeFromReticle = !m_bGetRangeFromReticle;
    }
    // match: 0x016D69A0

    bool GetFocusFromReticleThisFrame() const {
        return m_bGetRangeFromReticle;
    }
    void PlayMountedAnimation();
private:
    /* 0x0000 */ float *m_pfFocusValues;
    /* 0x0004 */ unsigned int m_uCurrIndex;
    /* 0x0008 */ unsigned int m_uMaxIndex;
    /* 0x000C */ float m_fUpdateRate;
    /* 0x0010 */ float m_fLastUpdateTime;
    /* 0x0014 */ bool m_bGetRangeFromReticle;
};
// guess: Sniper2_CarryState: read by 212 modules; narrowest common header (212 readers)
// pdbx: 0xD0AC, 4 bytes
enum Sniper2_CarryState {
    SNIPER2_CARRY_GRABBED = 0,
    SNIPER2_CARRY_PICKEDUP = 1,
    SNIPER2_CARRY_CARRIED = 2,
    SNIPER2_CARRY_DROPPED = 3,
    SNIPER2_NUM_CARRY_STATES = 4,
};
// guess: Sniper2_CoverState: read by 212 modules; narrowest common header (212 readers)
// pdbx: 0xD0A6, 4 bytes
enum Sniper2_CoverState {
    SNIPER2_COVER_NONE = 0,
    SNIPER2_COVER_END_RIGHT = 1,
    SNIPER2_COVER_END_LEFT = 2,
    SNIPER2_COVER_EMERGING = 3,
    SNIPER2_COVER_EMERGED_TOP = 4,
    SNIPER2_COVER_EMERGED_LEFT = 5,
    SNIPER2_COVER_EMERGED_RIGHT = 6,
    SNIPER2_COVER_BEGIN_EXIT = 7,
    SNIPER2_COVER_END_EXIT = 8,
    SNIPER2_COVER_BEGIN_ENTER = 9,
    SNIPER2_COVER_END_ENTER = 10,
    SNIPER2_COVER_FACE_MIDDLE = 11,
    SNIPER2_COVER_FACE_LEFT = 12,
    SNIPER2_COVER_FACE_RIGHT = 13,
    SNIPER2_NUM_COVER_STATES = 14,
};
// guess: Sniper2_Fall_Type: read by 212 modules; narrowest common header (212 readers); moved here to break include cycle with Sniper2_Actor_MoveTestsHandler.h
// pdbx: 0xD0AA, 4 bytes
enum Sniper2_Fall_Type {
    SNIPER2_NODAMAGE_FALL = 0,
    SNIPER2_SMALL_FALL = 1,
    SNIPER2_MODERATE_FALL = 2,
    SNIPER2_BIG_FALL = 3,
    SNIPER2_DEADLY_FALL = 4,
    SNIPER2_NUM_FALL_TYPES = 5,
};
// vtable: 0x019DF0B0
// vtable: 0x019DF168
// vtable: 0x019DF1D8
class Sniper2_ClientEntity_Actor : public Sniper2_ClientEntity_PhysicalObject {
public:
    enum AimDirectionRequester {
        AIMDIRREQ_MOVE = 0,
        AIMDIRREQ_ITEM = 1,
        AIMDIRREQ_MOVEMENTSTATE = 2,
        NUM_AIMDIRREQ = 3,
    };
    enum AimDirectionUsage {
        AIM_DIRECTION_NOT_USED = 0,
        AIM_DIRECTION_RESET = 1,
        AIM_DIRECTION_SET_DIRECTLY = 2,
        AIM_DIRECTION_LOCK = 3,
        AIM_DIRECTION_LIMIT = 4,
        NUM_AIM_DIRECTION_USAGES = 5,
    };
    enum AimLimitDirection {
        AIM_DIRECTION_LEFT = 0,
        AIM_DIRECTION_RIGHT = 1,
        AIM_DIRECTION_UP = 2,
        AIM_DIRECTION_DOWN = 3,
        AIM_DIRECTION_ALL = 4,
        NUM_AIM_LIMITS = 5,
    };
    enum {
        ACTOR_RAGDOLL_PRIORITY = 10,
        START_DEAD_ACTOR_RAGDOLL_PRIORITY = 1000,
        RAGDOLL_PRIORITY_HIGH = 10000,
    };
    enum Sniper2_VocalEvent {
        VOCAL_DEATH_HEADSHOT = 0,
        VOCAL_EXPLOSIVE_DEATH = 1,
        VOCAL_DEATH = 2,
        VOCAL_DEATH_INCAPACITATED = 3,
        VOCAL_PAIN = 4,
        VOCAL_LAND = 5,
        VOCAL_FALL_SCREAM = 6,
        VOCAL_JUMP = 7,
        VOCAL_EXIT_SCOPE = 8,
        VOCAL_ENTER_SCOPE = 9,
        VOCAL_EXIT_HOLD_BREATH = 10,
        VOCAL_ENTER_HOLD_BREATH = 11,
        VOCAL_ENTER_SPRINT = 12,
        VOCAL_EXIT_SPRINT = 13,
        VOCAL_LISTEN_MODE_ON = 14,
        VOCAL_LISTEN_MODE_OFF = 15,
        VOCAL_RECOIL_GRUNT_HEAVY = 16,
        VOCAL_RECOIL_GRUNT_LIGHT = 17,
        NUM_VOCAL_EVENTS = 18,
        VOCAL_LOCAL_EVENT = 8,
    };
    enum Sniper2_AuralMode {
        AURAL_MODE_NORMAL = 0,
        AURAL_MODE_LISTENING = 1,
    };
    enum FootIndex {
        FOOT_REAR_LEFT = 0,
        FOOT_REAR_RIGHT = 1,
        FOOT_FRONT_LEFT = 2,
        FOOT_FRONT_RIGHT = 3,
        MAX_NUM_FEET = 4,
    };
    // match: 0x014F9910
    static const Asura_Hashed_List<Sniper2_ClientEntity_Actor> *GetList() { return &s_xList; }
    static ASURA_STATIC_ASSERTION_FAILURE<1> ASURA_STATIC_ASSERT_FAILED_14;
    static Asura_Entity *Create(const Asura_Message *pxMsg);
    static SNIPER2_BODY_PART GetBodyPartFromBoneID(int iBoneID);
    static int GetAnyBoneIDFromBodyPart(SNIPER2_BODY_PART eBodyPart);
    static unsigned int GetFlinchRegionFromBoneID(int iBoneID);
    virtual unsigned int GetEntryWoundFromBoneID(int iBoneID) const;
    virtual unsigned int GetExitWoundFromBoneID(int iBoneID) const;
    virtual void Update();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void PostCreateInitialise();
    virtual void PreDestructionShutdown();
    virtual bool LOSTest(const Asura_LOS_InputData *pxInputData, Asura_LOS_OutputData *pxOutputData);
    virtual void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime);
    virtual void MakePlayer(unsigned int uPlayerGuid); // vtable +0xB0
    void MakePlayer();
    virtual void MakeAI(unsigned int uPlayerInfoGuid); // vtable +0xB4
    virtual void DisconnectPlayer(); // vtable +0xB8
    virtual unsigned int GetPlayerInfoGuid() const { return m_uPlayerInfoGuid; } // match: 0x01547F50
    virtual unsigned int GetLastPlayerInfoGuid() const { return m_uLastPlayerInfoGuid; } // match: 0x01547F90 // vtable +0xBC // match: 0x01547F90
    virtual Sniper2_MovementSpeed GetMovementSpeed() const { return m_eMovementSpeed; } // match: 0x01547FD0 // vtable +0xC0 // match: 0x01547FD0
    void SetMovementSpeed(Sniper2_MovementSpeed eMovementSpeed);
    virtual float GetAnimDurationModifier() const; // vtable +0xC4
    bool CanPlayHoldAnim();
    virtual bool GetCanPlayDialogue() const;
    virtual void SetStance(Sniper2_ActorStance eStance, bool bDontPlayAnim); // vtable +0xC8
    Sniper2_ActorStance GetStance(bool bCheckValid) const;
    // match: 0x0174FDC0
    void SetStanceChangeDelay(float fDelay) { m_fStanceChangeDelay = fDelay; }
    virtual bool WasCrouching() const { return m_ePreviousStance == SNIPER2_CROUCH; } // match: 0x01548010 // vtable +0xCC // match: 0x01548010
    virtual bool WasProne() const { return m_ePreviousStance == SNIPER2_PRONE; } // match: 0x01548060 // vtable +0xD0 // match: 0x01548060
    virtual bool WasStandUp() const { return m_ePreviousStance == SNIPER2_STAND; } // match: 0x015480B0 // vtable +0xD4 // match: 0x015480B0
    virtual bool WasIncapacitated() const { return m_ePreviousStance == SNIPER2_INCAPACITATED; } // match: 0x01548100 // vtable +0xD8 // match: 0x01548100
    virtual bool IsCrouching() const { return m_eActorStance == SNIPER2_CROUCH; } // match: 0x01548150 // vtable +0xDC // match: 0x01548150
    virtual bool IsProned() const { return m_eActorStance == SNIPER2_PRONE; } // match: 0x015481A0 // vtable +0xE0 // match: 0x015481A0
    virtual bool IsStandUp() const { return m_eActorStance == SNIPER2_STAND; } // match: 0x015481F0 // vtable +0xE4 // match: 0x015481F0
    virtual bool IsIncapacitated() const { return m_eActorStance == SNIPER2_INCAPACITATED; } // match: 0x01548240 // vtable +0xE8 // match: 0x01548240
    bool CanChangeProneState();
    bool CanChangeCrouchState();
    // match: 0x015A5DF0
    bool IsStanceValidForAnimState() { return m_bStanceValid; }
    void SetStanceValidForAnimState(bool bSet) { m_bStanceValid = bSet; } // match: 0x01565680
    void SetAiming(const bool bSet) { m_bIsAiming = bSet; } // match: 0x015535B0
    void SetFalling(const bool bSet) { m_bIsFalling = bSet; } // match: 0x015571B0
    void SetLookingThroughBins(const bool bSet) { m_bIsUsingBinoculars = bSet; } // match: 0x01557210
    void SetIsCarryingBody(bool bCarryingBody);
    virtual bool IsAiming() const { return m_bIsAiming; } // match: 0x01548290 // vtable +0xEC // match: 0x01548290
    bool IsAimingOverLedge() const;
    // match: 0x01546860
    bool IsAtWindow() const { return m_bAtWindow; }
    virtual bool IsFalling() const { return m_bIsFalling; } // match: 0x015482E0 // vtable +0xF0 // match: 0x015482E0
    virtual bool IsLookingThroughBins() const { return m_bIsUsingBinoculars; } // match: 0x01548330 // vtable +0xF4 // match: 0x01548330
    bool IsNextStateTransitionInstant() const { return m_bMakeNextStateTransitionInstant; } // match: 0x0154FD20
    void SetNextStateTransitionInstant(bool bInstant) { m_bMakeNextStateTransitionInstant = bInstant; } // match: 0x0154FD70
    void SetIsFallingToDeath(bool bToDeath) { m_bIsFallingToDeath = bToDeath; } // match: 0x01560190
    bool IsVaulting() const;
    bool IsMantling() const;
    bool IsClimbing() const;
    bool IsPlayingFallMove() const;
    bool IsMounting() const;
    bool IsDismounting() const;
    // match: 0x014DA6A0
    bool IsInCover(bool bIgnoreMoveOverride) const { return GetCoverState(bIgnoreMoveOverride) != SNIPER2_COVER_NONE; }
    bool IsEmergingFromCover() const;
    bool IsEnteringCover() const;
    bool IsExitingCover() const;
    bool IsReturningToCover() const;
    bool IsTurningInCover() const;
    bool IsTurningOnTurret() const;
    bool IsStanceTransitioning() const;
    bool IsFallingToDeath() const { return m_bIsFallingToDeath; } // match: 0x0156B4F0
    bool IsCarryingBody() const;
    // match: 0x01550480
    bool IsBeingCarried() const { return m_eCarryState == SNIPER2_CARRY_CARRIED; }
    bool IsBeingStealthKilled() const;
    bool IsStealthKillingVictim() const;
    bool IsReloading() const;
    bool IsUsingItem(bool bFullyUsing, SNIPER2_WEAPON_TYPE eItemType) const;
    // match: 0x017123D0
    bool IsChangeToRunAllowed() const { return m_fNoSpeedChangeTimer == 0.0f; }
    virtual void StartNoChangeToRunTimer(); // vtable +0xF8
    void SetCarryingBodyGuid(unsigned int uGuid);
    void SetBeingCarriedByGuid(unsigned int uGuid);
    // match: 0x01720A40
    unsigned int GetStealthKillTargetGuid() const { return m_uStealthKillTargetGuid; }
    // match: 0x015A5300
    void SetStealthKillTargetGuid(unsigned int uGuid) { m_uStealthKillTargetGuid = uGuid; }
    // match: 0x01562640
    unsigned int GetStealthKillerGuid() const { return m_uStealthKillerGuid; }
    // match: 0x015A57C0
    void SetStealthKillerGuid(unsigned int uGuid) { m_uStealthKillerGuid = uGuid; }
    void SetCarryState(Sniper2_CarryState eState);
    // match: 0x01751A00
    Sniper2_CarryState GetCarryState() { return m_eCarryState; }
    // match: 0x014CFA50
    unsigned int GetCarryingBodyGuid() const { return m_uCarryingBodyGuid; }
    // match: 0x015504D0
    unsigned int GetBeingCarriedByGuid() const { return m_uBeingCarriedByGuid; }
    virtual void OnBeginFalling(); // vtable +0xFC
    // match: 0x016737F0
    float GetCurrentNearFocusDistance() const { return m_fCurrNearFocusDistance; }
    // match: 0x01673830
    float GetCurrentFarFocusDistance() const { return m_fCurrFarFocusDistance; }
    void UpdateFocusDistances();
    Sniper2_Fall_Type GetFallType() const;
    // match: 0x01714EF0
    bool DoesFallAllowADSChange() { return m_fTimeFalling < s_fADSDropFallingTimeThreshold; }
    void SetCoverState(Sniper2_CoverState eState);
    // match: 0x015A0CD0
    bool IsBeginningExitCover() const { return GetCoverState(false) == SNIPER2_COVER_BEGIN_EXIT; }
    // match: 0x0175C6E0
    bool IsFinishingExitCover() const { return GetCoverState(false) == SNIPER2_COVER_END_EXIT; }
    // match: 0x01725AC0
    bool IsBeginningEnterCover() const { return GetCoverState(false) == SNIPER2_COVER_BEGIN_ENTER; }
    // match: 0x014DA700
    bool IsEmergedFromCover() const { return GetCoverState(false) == SNIPER2_COVER_EMERGED_TOP || GetCoverState(false) == SNIPER2_COVER_EMERGED_LEFT || GetCoverState(false) == SNIPER2_COVER_EMERGED_RIGHT; }
    // match: 0x0155D380
    bool IsEmergedTop() const { return GetCoverState(false) == SNIPER2_COVER_EMERGED_TOP; }
    // match: 0x015B88A0
    bool IsEmergedRight() const { return GetCoverState(false) == SNIPER2_COVER_EMERGED_RIGHT; }
    // match: 0x015BB270
    bool IsAtEndOfCover() const { return GetCoverState(false) == SNIPER2_COVER_END_RIGHT || GetCoverState(false) == SNIPER2_COVER_END_LEFT; }
    // match: 0x015B9E10
    bool IsFacingRightInCover() const { return GetCoverState(false) == SNIPER2_COVER_FACE_RIGHT || GetCoverState(false) == SNIPER2_COVER_END_RIGHT; }
    // match: 0x015BAA90
    bool IsFacingLeftInCover() const { return GetCoverState(false) == SNIPER2_COVER_FACE_LEFT || GetCoverState(false) == SNIPER2_COVER_END_LEFT; }
    bool WasCoverFacingRightBeforeMove() const;
    bool WasCoverFacingLeftBeforeMove() const;
    // match: 0x015468B0
    Sniper2_ActorStance GetStanceCoverTransitionPending() const { return m_eStanceCoverTransitionPending; }
    // match: 0x015A9B50
    void SetStanceCoverTransitionPending(Sniper2_ActorStance eStance) { m_eStanceCoverTransitionPending = eStance; }
    // match: 0x0151F750
    bool IsProneToTriggerTransitionPending() const { return m_bProneTriggerTransitionPending; }
    // match: 0x0151FF40
    void SetProneToTriggerTransitionPending(bool bSet) { m_bProneTriggerTransitionPending = bSet; }
    bool IsLeftHanded() const;
    bool IsRightFootForward() const;
    bool IsAwareOfPlayer(unsigned int uPlayerGuid) const;
    bool HasHearingSenseOfPlayer(unsigned int) const;
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void GetAimDirection(Asura_AVector3 &xAimDir) const;
    virtual void SetAimDirection(const Asura_AVector3 &xAimDir, const float fServerTime); // vtable +0x100
    void GetLookDirection(Asura_Vector_3 &xDir) const;
    void SetLookDirection(const Asura_Vector_3 &xDir, const float fServerTime);
    void UpdateInterpolator();
    void UpdateSoundPresets();
    virtual const Asura_Vector_3 &GetCurrentPosition() const;
    virtual const Asura_Matrix_3x3 &GetCurrentOrientation() const;
    // match: 0x014DA7A0
    Sniper2_Actor_PhysicsObjectHandler::GROUNDTYPE GetGroundType() const { return static_cast<Sniper2_Actor_PhysicsObjectHandler::GROUNDTYPE>(m_eGroundType); }
    Sniper2_Actor_PhysicsObjectHandler *GetControllingPhysicsObjectHandler();
    // match: 0x016FC530
    const Sniper2_Actor_PhysicsObjectHandler *GetControllingPhysicsObjectHandler() const { return GetControllingPhysicsObjectHandlerHelper(); }
    // match: 0x0159D900
    Sniper2_Actor_PhysicsObjectHandler *GetPhysicsObjectHandler() { return m_pxPhysicsObjectHandler; }
    // match: 0x0176D5A0
    const Sniper2_Actor_PhysicsObjectHandler *GetPhysicsObjectHandler() const { return m_pxPhysicsObjectHandler; }
    // match: 0x01548380
    virtual Sniper2_Vertebrate_AnimationHandler *GetAnimationHandler() { return m_pxAnimationHandler; }
    // match: 0x015483C0
    virtual const Sniper2_Vertebrate_AnimationHandler *GetAnimationHandler() const { return m_pxAnimationHandler; }
    // match: 0x01548400
    virtual Sniper2_Actor_Camera *GetActorCamera() { return m_pxActorCamera; } // vtable +0x108 // match: 0x01548400
    // match: 0x01548440
    virtual const Sniper2_Actor_Camera *GetActorCamera() const { return m_pxActorCamera; } // vtable +0x104 // match: 0x01548440
    // match: 0x01553610
    Sniper2_Actor_HUDHandler *GetHUDHandler() { return m_pxHUDHandler; }
    const Sniper2_Actor_HUDHandler *GetHUDHandler() const;
    Sniper2_Actor_InputHandler *GetInputHandler();
    const Sniper2_Actor_InputHandler *GetInputHandler() const;
    // match: 0x01548480
    virtual Sniper2_Inventory_System *GetInventorySystem() const { return m_pxInventorySystem; }
    // match: 0x016D4530
    Sniper2_Actor_HeartRateHandler *GetHeartRateHandler() { return m_pxHeartRateHandler; }
    // match: 0x016F53B0
    const Sniper2_Actor_HeartRateHandler *GetHeartRateHandler() const { return m_pxHeartRateHandler; }
    // match: 0x016B66D0
    Sniper2_Actor_MoveTestsHandler *GetMoveTestsHandler() const { return m_pxMoveTestsHandler; }
    // match: 0x015779C0
    virtual bool CanCurrentlyUseMoves() const { return m_pxMovementSystem != NULL; }
    virtual bool IsMoveInProgress() const; // vtable +0x10C
    virtual bool DoesMoveAllowWeaponUsage() const; // vtable +0x110
    bool DoesMoveAllowStanceChange() const;
    bool DoesMoveAllowContextMoves() const;
    float GetSpeedFromAnimation();
    void GetVelocityFromAnimation(Asura_Vector_3 &xAnimVelocity) const;
    void GetAngularVelocityFromAnimation(Asura_Vector_3 &xAxis, float &fAngularSpeed) const;
    // match: 0x015484C0
    virtual bool IsPlayer() const { return m_bIsPlayer; }
    // match: 0x01548510
    virtual bool IsLocalPlayer() const { return m_bIsLocalPlayerFromCreateMessage; }
    bool IsLocalActor();
    // match: 0x01548560
    virtual bool IsAIActor() const { return m_bIsAIActor; }
    virtual bool ChangeToNewWeapon(const bool bInstant, unsigned int uExtendAnimHash, unsigned int uExtendDeltaAnimHash);
    virtual bool EndWeaponActivation();
    virtual bool BeginWeaponDeactivation(unsigned int uDeactivationAnim, unsigned int uDeactivationDeltaAnim, const bool bCalculateMovement);
    virtual bool EndWeaponDeactivation();
    virtual void TeleportWeaponToStorageMarkerPoint(bool bAsWeaponSwap); // vtable +0x114
    virtual void HolsterWeaponToMarkerPoint(bool bInstant); // vtable +0x118
    virtual void DrawWeaponFromMarkerPoint(bool bInstant); // vtable +0x11C
    virtual bool IsWeaponHolstered(); // vtable +0x120
    unsigned int GetMaxWeapons() const;
    bool IsSwappingWeapon() const;
    unsigned int GetWeaponInSlot(SNIPER2_WEAPON_SLOT eSlot) const;
    unsigned int GetInventoryItemByType(Sniper2InventoryItemType eType) const;
    unsigned int GetMovesBPHashID() const;
    void DestroyElement(const unsigned int uElement);
    Sniper2_ClientEntity_Actor::AimDirectionUsage GetAimDirectionUsage() const;
    Asura_AVector3 GetTargetAimDirection() const;
    float GetAimDirectionLimitAngle(Sniper2_ClientEntity_Actor::AimLimitDirection eLimit) const;
    float GetAimDirectionAngVel() const;
    void SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AimDirectionRequester eReq, Sniper2_ClientEntity_Actor::AimDirectionUsage eSet);
    void SetTargetAimDirection(Sniper2_ClientEntity_Actor::AimDirectionRequester eReq, const Asura_AVector3 &xDirection);
    void SetAimDirectionLimitAngle(Sniper2_ClientEntity_Actor::AimDirectionRequester eReq, Sniper2_ClientEntity_Actor::AimLimitDirection eLimit, float fAngle);
    void SetAimDirectionAngVel(Sniper2_ClientEntity_Actor::AimDirectionRequester eReq, float fAngVel);
    void GetMovementDirection(Asura_AVector3 &xMoveDir) const;
    void SetMovementDirection(const Asura_AVector3 &xMoveDir, const float fServerTime);
    void GetMovementDirectionInterpolationData(float &fMinAngVel, float &fMaxAngVel, float &fMaxAngleForMinAngVel, float &fMinAngleForMaxAngVel) const;
    void SetMovementDirectionInterpolationData(const float fMinAngVel, const float fMaxAngVel, const float fMaxAngleForMinAngVel, const float fMinAngleForMaxAngVel);
    void ResetMovementDirectionInterpolationData();
    virtual bool DoesntUpdateRemotePositionWhenDeadAndIsDead() const;
    void GetEyesPosition(Asura_Vector_3 &xPosition, const bool bUseCachedData) const;
    static void GetApproximateEyesPosition(const Sniper2_ClientEntity_Actor *pxClientActor, const Asura_Matrix_3x3 &xOrientation, Asura_Vector_3 &xPosition);
    void GetChestPosition(Asura_Vector_3 &xPosition, const bool bUseCachedData) const;
    static void GetApproximateChestPosition(const Sniper2_ClientEntity_Actor *pxClientActor, const Asura_Matrix_3x3 &xOrientation, Asura_Vector_3 &xPosition);
    bool IsIdleForAutoCenter() const;
    // match: 0x01557280
    void SetIdleForFidget(bool bSet) { m_bIsIdleForFidget = bSet; }
    // match: 0x015468F0
    bool IsIdleForFidget() const { return m_bIsIdleForFidget; }
    // match: 0x016F0490
    unsigned int GetForcedFidgetOverride() const { return m_uForcedFidgetTemplateOverride; }
    virtual Sniper2_InventoryWeapon_RangedWeapon *GetCurrentWeapon() const;
    Sniper2_InventoryWeapon_RangedWeapon *GetCurrentWeaponNoBinos() const;
    Sniper2_Inventory_Item *GetCurrentItem();
    const Sniper2_Inventory_Item *GetCurrentItem() const;
    // match: 0x0154FDE0
    unsigned short GetFlagsToIgnore() const { return m_usFlagsToIgnore; }
    // match: 0x0174AE60
    void FlagMovementSystemForDestruction() { m_bDestroyMovementSystem = true; }
    virtual const Sniper2_Actor_AnimStateData *GetCurrentAnimStateData() const; // vtable +0x124
    // match: 0x015485B0
    virtual const Sniper2_Actor_AnimStateData *GetIdleAnimStateData() const { return NULL; } // vtable +0x128 // match: 0x015485B0
    void PlayAnimState();
    void PauseAnimState();
    void PlayFlinch(const Sniper2_EntityDamage_ApplyToEntity &xDamage, bool bIsDeathReplacement);
    void PlayDeathAnim(const Sniper2_EntityDamage_ApplyToEntity &xDamage);
    bool HandleOnDeathImpact(const Sniper2_EntityDamage_ApplyToEntity &xDamage);
    bool IsDeathAnimPlaying() const;
    const Asura_Blueprint *GetDeathOrFlinchBlueprint(bool bIsDeath);
    unsigned int GetDeathHandPose(bool bLeftHand);
    unsigned int GetDeathOrFlinchFacialAnim(bool bIsDeathAnim);
    unsigned int GetDeathOrFlinchAnim(int iBone, const Asura_Vector_3 &xDir, bool bIsDeathAnim, bool bIsFall, bool bIsBlast, bool bLegsDoRandomPick);
    unsigned int GetDeathOrFlinchAnimForMovement(int iBone, const Asura_Vector_3 &xDir, bool bIsDeathAnim, bool bIsFall, bool bIsBlast, bool bLegsDoRandomPick);
    void GetFlinchBlend(int iBone, const Asura_Vector_3 &xDir, Sniper2_Flinch_Blend &xBlend);
    void OnPickup(Sniper2_ClientEntity_Pickup *);
    // match: 0x0156B740
    void SetOccupiedTurretGuid(unsigned int uGuid) { m_uOccupiedTurretGuid = uGuid; }
    // match: 0x014DA7F0
    unsigned int GetOccupiedTurretGuid() const { return m_uOccupiedTurretGuid; }
    // match: 0x0156B790
    unsigned int GetTargetTurretGuid() const { return m_uTargetTurret; }
    // match: 0x0156B7D0
    void SetTargetTurretGuid(unsigned int uGuid) { m_uTargetTurret = uGuid; }
    // match: 0x014D96F0
    bool IsMounted() const { return m_uOccupiedTurretGuid != ASURA_GUID_UNREGISTERED; }
    void ForceDismountTurret();
    // match: 0x015485F0
    virtual bool IsADeadBody() const { return m_bDeadBody; }
    virtual bool IsRagdoll() const; // vtable +0x12C
    virtual bool MakeRagdoll(const Asura_Vector_3 &xImpactStrength, const Asura_Vector_3 &xImpactPosition, const Asura_Vector_3 *pxRagdollPosOverride, const Asura_Matrix_3x3 *pxRagdollOriOverride);
    virtual bool IsRagDollAsleep() const;
    virtual void SetRagDollAsleep() const; // vtable +0x130
    virtual void WakeUpRagDoll() const; // vtable +0x134
    void UnmakeRagdoll(const Asura_AnimationFromPose_RootPosAndOriFunctor *pxRagdollPosAndOriFunctor);
    // match: 0x015828C0
    bool HasDroppedWeapon() const { return m_bDroppedWeapon; }
    // match: 0x014DA830
    bool IsReorienting() const { return m_pxPhysicsObjectHandler ? m_pxPhysicsObjectHandler->IsReorienting() : false; }
    // match: 0x014DC860
    void SetTurnAnimAngularVelocityMultiplier(const float fScale) { m_fTurnAnimAngVelScale = fScale; }
    Asura_Vector_3 GetDownVector() const;
    Asura_Vector_3 GetForwardVector() const;
    // match: 0x01588390
    float GetTurnAnimAngVelScale() const { return m_fTurnAnimAngVelScale; }
    static void CreateConsoleVars();
    Asura_Vector_3 GetLastDamageImpulse() const;
    void GetCameraPosAndOri(Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri) const;
    float GetCameraFOV() const;
    // match: 0x0144AC50
    static Sniper2_ClientEntity_Actor *FindEntity(unsigned int uGUID) { return s_xList.FindEntity(uGUID, true); }
    static const Asura_Hashed_List<Sniper2_ClientEntity_Actor> *GetRagdolledList();
    unsigned int GetDogTagThiefId() const;
    bool GetHUDInfoShowDogTagTheftMessage() const;
    void UpdateHUDInfo();
    void InitialiseVocalsFromBlueprint(unsigned int uActorSoundsType, unsigned int uActorSoundsBPHash);
    void TriggerVocalEvent(Sniper2_ClientEntity_Actor::Sniper2_VocalEvent eVocalEvent);
    // match: 0x0155F9C0
    Sniper2_ClientEntity_Actor::Sniper2_VocalEvent GetCurrentVocalisationEvent() { return m_eCurrentVocalEvent; }
    bool IsPlayingVocalisation();
    // match: 0x0156DB70
    Sniper2_ClientEntity_Actor::Sniper2_AuralMode GetAuralMode() { return m_eAuralMode; }
    void SetAuralMode(Sniper2_ClientEntity_Actor::Sniper2_AuralMode eAuralMode);
    void UpdateAuralMode();
    // match: 0x01555BD0
    void SetAuralModeThreshold(float fAuralModeThreshold) { m_fAuralModeThreshold = fAuralModeThreshold; }
    // match: 0x016FFBD0
    float GetIncapacitatedTimer() const { return m_fIncapacitatedTimer; }
    // match: 0x016FFC10
    float GetResuscitationTimer() const { return m_fResuscitationTimer; }
    // match: 0x016FFC50
    float GetResuscitationTime() const { return m_fResuscitationTime; }
    // match: 0x0154FE30
    bool IsBeingResuscitated() const { return m_bIsBeingResuscitated; }
    void SetIsBeingResuscitated(bool);
    // match: 0x01553650
    bool IsResuscitating() const { return m_bIsResuscitating; }
    void SetResuscitating(bool bResuscitating);
    unsigned int GetResuscitationTarget();
    // match: 0x0170DE60
    void SetResuscitationTarget(unsigned int uGuid) { m_uResuscitationTarget = uGuid; }
    // match: 0x015A6390
    bool IsResuscitationComplete() const { return m_bResuscitationComplete; }
    // match: 0x015A6D10
    void ClearResuscitationCompleteFlag() { m_bResuscitationComplete = false; }
    // match: 0x0154B780
    bool IsSearchingCorpse() const { return m_bIsSearchingCorpse; }
    // match: 0x0154B7C0
    void SetIsSearchingCorpse(bool bSearching) { m_bIsSearchingCorpse = bSearching; }
    // match: 0x0154B810
    void SetSearchingCorpseGuid(unsigned int uCorpseGuid) { m_uCorpseSearchGuid = uCorpseGuid; }
    // match: 0x0154B860
    bool IsUsingCrate() const { return m_bIsUsingCrate; }
    // match: 0x0154B8A0
    void SetIsUsingCrate(bool bUsing) { m_bIsUsingCrate = bUsing; }
    // match: 0x0154B8F0
    void SetUsingCrateGuid(unsigned int uCrateGuid) { m_uCrateGuid = uCrateGuid; }
    // match: 0x01644950
    unsigned int GetSkinHashIDByIndex(unsigned int uIndex) const { return m_auCharacterSkinHashID[uIndex]; }
    void SetSkinHashIDByIndex(unsigned int, unsigned int);
    // match: 0x0175BFA0
    unsigned int GetFaceHash() const { return m_uFacialAnimFaceHash; }
    void SetBulletCamActive(const bool);
    // match: 0x01713080
    float GetSpawnTimeStamp() { return m_fSpawnTimeStamp; }
    // match: 0x015BC440
    static float GetImpactCameraOffset(Sniper2_Fall_Type eType) { return s_afImpactCamMinOffset[eType]; }
    static bool s_bShowSectionBB;
    static int s_iBodyPartToShow;
    static bool s_bShowBodyLOSMesh;
    static float s_fExistingRagdollHitModifier;
    static float s_fRagdollInitialImpulseModifier;
    virtual unsigned int GetSurfaceTypeHash() const;
    static bool TestRayAgainstTargetingSpheres(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, const float fMaxRange, const unsigned int uGuidToIgnore, unsigned int *const puFirstHitGuid, float *const pfFirstHitDistance, float *const pfHitRadiusParametric);
    float GetInnerTargetingRadius() const;
    float GetOuterTargetingRadius() const;
    // match: 0x016D69E0
    Sniper2_Focus_History &GetFocusHistory() { return m_xFocusHistory; }
    const Sniper2_Focus_History &GetFocusHistory() const;
    bool GetForcedMovementInput(Asura_Vector_3 &xDirection, Sniper2_MovementSpeed &eSpeed) const;
    const Sniper2_Actor_AnimStateData *GetCurrentAnimStateOverride() const;
    unsigned int GetCurrentAIStateInfo() const;
    virtual float GetCurrentAIVisionTimer(unsigned int uPlayer) const;
    // match: 0x01548640
    virtual unsigned int GetCurrentAlertState() const { return m_uCurrentAlertState; }
    // match: 0x01546940
    Sniper2_CoverState GetActorCoverState() const { return m_eCoverState; }
    Sniper2_CoverState GetCoverState(bool bIgnoreMoveOverride) const;
    virtual void FetchCurrentMetaTagContext(Asura_MetaTag_Query &xQuery) const;
    // match: 0x0156E370
    bool IsInitiallyAlerted() const { return m_bIsInitiallyAlerted; }
    void ChangeWeaponLoweredTimer();
    virtual bool GetBlueprintValueForCurrentMovementState(const Asura_Blueprint *pxBlueprint, const unsigned int uParameterHash, Asura_Value &xValue, bool bCoverAsOneState) const; // vtable +0x138
    virtual bool GetBlueprintValueForCurrentMovementStateAndSpeed(const Asura_Blueprint *pxBlueprint, const unsigned int uParameterHash, Asura_Value &xValue, bool bCoverAsOneState) const; // vtable +0x13C
    bool GetActionDeltaAnimForCurrentStateFromBP(const Asura_Blueprint *pxBlueprint, const unsigned int uParameterHash, Asura_Value &xValue, bool bCoverAsOneState) const;
    // match: 0x0154CC00
    unsigned int GetLoadoutBP() const { return m_uLoadoutBP; }
    // match: 0x01555C20
    float GetMaxHealth() const { return m_fMaxHealth; }
    void SetRagdollWakeOnContact(bool bWake);
    virtual void RegisterControlledByBulletCam(const Asura_Vector_3 &xPredictedPosition, const Asura_Matrix_3x3 &xPredictedOrientation, const bool bFatalHit, const bool bFirer, const bool bIndirectRegistration);
    virtual void UnregisterControlledByBulletCam();
    virtual bool UnlinkFromParent(float fServerTime);
    // match: 0x01776010
    void SetSuppressDamageEffectMessages(bool bSuppress) { m_bSuppressDamageEffectMessages = bSuppress ? 1 : 0; }
    void ActivateBulletCamAnimUpdates();
    // match: 0x01775670
    void AllowNormalDeathAnimInBulletCam() { m_bBulletCamAllowNormalDeathAnim = true; }
    void PlayDeathAnimFromBulletCam(const Sniper2_EntityDamage_ApplyToEntity &xDamage);
    // match: 0x01588120
    bool IsBulletCamAnimUpdateAllowed() const { return m_bBulletCamAnimUpdateAllowed; }
    void ApplyBoneDamage(const int iBoneID, const unsigned int uAttackerGuid);
    void AcquirePhysicsHandler(Sniper2_Actor_PhysicsObjectHandler *&pxPhysicsHandler, Asura_Physics_Object *&pxPhysicsObject);
    void ReturnPhysicsHandler(Sniper2_Actor_PhysicsObjectHandler *&pxPhysicsHandler, Asura_Physics_Object *&pxPhysicsObject); void SetEmergencyIgnorePhysicsHandle(int xHandle);
    // match: 0x014F6CF0
    bool IsPlayerOnGS2() const { return m_uActorFlags >> 18 & 1; }
    // match: 0x016B6F50
    bool IsPlayerThrowingGrenadeFromCover() const { return m_uActorFlags >> 19 & 1; }
    // match: 0x016B6FA0
    void SetPlayerThrowingGrenadeFromCover(bool bThrow) { m_bPlayerCoverGrenadeThrow = bThrow; }
    // match: 0x01553690
    void SetVehicleDismountAnim(unsigned int uAnimHash) { m_uVehicleDismountAnim = uAnimHash; }
    // match: 0x015AFCC0
    unsigned int GetVehicleDismountAnim() const { return m_uVehicleDismountAnim; }
    // match: 0x015B0620
    unsigned int GetTrooperDismountStandAnim() const { return m_uTrooperDismountStandAnim; }
    // match: 0x015B1CF0
    unsigned int GetTrooperDismountWalkAnim() const { return m_uTrooperDismountWalkAnim; }
    // match: 0x015B2470
    unsigned int GetTrooperDismountExitBackAnim() const { return m_uTrooperDismountExitBackAnim; }
    // match: 0x015B2C40
    unsigned int GetTrooperDismountExitOverAnim() const { return m_uTrooperDismountExitOverAnim; }
    unsigned int GetTrooperDismountExitBehindAnim() const;
    // match: 0x015B0B30
    unsigned int GetTrooperDismountExitLandAnim() const { return m_uTrooperDismountExitLandAnim; }
    // match: 0x01569CA0
    unsigned int GetVehicleGuid() const { return m_uVehicleGuid; }
    // match: 0x015536E0
    void DismountVehicle() { m_bDismountVehicle = true; }
    // match: 0x015AF9D0
    bool ShouldDismountVehicle() const { return m_bDismountVehicle; }
    // match: 0x015B0380
    bool ShouldTrooperDismountVehicleBack() const { return m_bTrooperDismountVehicleViaBack; }
    // match: 0x015B2800
    bool ShouldTrooperDismountVehicleSide() const { return m_bTrooperDismountVehicleViaSide; }
    void SetIsTrooperPassenger(bool);
    bool GetIsTrooperPassenger() const;
    // match: 0x015B1D30
    unsigned int GetWalkToExitMarkerHash() const { return m_uWalkToExitMarkerHash; }
    // match: 0x015B0B70
    unsigned int GetDismountExitMarkerHash() const { return m_uDismountExitMarkerHash; }
    // match: 0x015B2FE0
    unsigned int GetTankCommanderIdleAnim() const { return m_uTankCommanderIdleAnim; }
    // match: 0x015B34A0
    unsigned int GetTankCommanderEmergeAnim() const { return m_uTankCommanderEmergeAnim; }
    // match: 0x015B39D0
    unsigned int GetTankCommanderEmergedIdleAnim() const { return m_uTankCommanderEmergedIdleAnim; }
    // match: 0x015B3E90
    unsigned int GetTankCommanderUnemergeAnim() const { return m_uTankCommanderUnemergeAnim; }
    // match: 0x015B3320
    bool ShouldEmerge() const { return m_bShouldEmerge; }
    // match: 0x015B3D10
    bool ShouldUnemerge() const { return m_bShouldUnemerge; }
    // match: 0x015B34E0
    void SetShouldEmerge(bool bVal) { m_bShouldEmerge = bVal; }
    // match: 0x015B3ED0
    void SetShouldUnemerge(bool bVal) { m_bShouldUnemerge = bVal; }
    // match: 0x016D4570
    bool GetSoundMasked() const { return m_bSoundMasked; }
    // match: 0x0154B940
    bool GetCorpseSearched() const { return m_bCorpseSearched; }
    // match: 0x0154CC40
    void SetCorpseSearched(bool bSet) { m_bCorpseSearched = bSet; }
    // match: 0x0174AEC0
    bool GetHighPriorityRagdoll() const { return static_cast<bool>(m_bHighPriorityRagdoll); }
    bool Pickup(Sniper2_ClientEntity_Pickup *pxPickup, bool bAutoOnly);
    // match: 0x01553730
    bool IsAISniper() const { return m_bIsAISniper; }
    // match: 0x01734170
    unsigned int GetCurrentAITargetGuid() const { return m_uCurrentAITarget; }
    // match: 0x01572ED0
    bool GetIsTankCommander() const { return m_bIsTankCommander; }
    // match: 0x0154D220
    bool GetIsTruckDriver() const { return m_bIsTruckDriver; }
    // match: 0x0154D270
    bool GetIsTruckFrontPassenger() const { return m_bIsTruckFrontPassenger; }
    // match: 0x0154D2C0
    bool GetIsTruckTrooper1() const { return m_bIsTruckTrooper1; }
    // match: 0x0154D310
    bool GetIsTruckTrooper2() const { return m_bIsTruckTrooper2; }
    // match: 0x0154D360
    bool GetIsTruckTrooper3() const { return m_bIsTruckTrooper3; }
    // match: 0x0154D3B0
    bool GetIsTruckTrooper4() const { return m_bIsTruckTrooper4; }
    // match: 0x0154D400
    bool GetIsTruckTrooper5() const { return m_bIsTruckTrooper5; }
    // match: 0x0154D450
    bool GetIsTruckTrooper6() const { return m_bIsTruckTrooper6; }
    // match: 0x01572F20
    bool GetIsCarDriver() const { return m_bIsCarDriver; }
    // match: 0x01572F70
    bool GetIsCarFrontPassenger() const { return m_bIsCarFrontPassenger; }
    // match: 0x01572FC0
    bool GetIsCarBackPassenger1() const { return m_bIsCarBackPassenger1; }
    // match: 0x01573010
    bool GetIsCarBackPassenger2() const { return m_bIsCarBackPassenger2; }
    // match: 0x015547E0
    bool GetIsVehiclePassenger() const { return m_bIsTankCommander || m_bIsTruckDriver || m_bIsTruckFrontPassenger || m_bIsTruckTrooper1 || m_bIsTruckTrooper1 || m_bIsTruckTrooper2 || m_bIsTruckTrooper3 || m_bIsTruckTrooper4 || m_bIsTruckTrooper5 || m_bIsTruckTrooper6 || m_bIsCarDriver || m_bIsCarFrontPassenger || m_bIsCarBackPassenger1 || m_bIsCarBackPassenger2; }
    bool IsInsideExplodingVehicle();
    // match: 0x01548680
    virtual bool SupportsTagging() const { return IsAIActor(); }
    unsigned int GetMultikillBulletCamBlueprint(unsigned int uNumKills) const;
    void OnCorpseSearched();
    // match: 0x015486E0
    virtual bool IsXRaySupported() const { return true; }
    virtual bool IsHostileToPlayer(bool bCheckAlive) const;
    virtual void GetBulletImpactCamPreferredInitialDirection(Asura_Vector_3 &xPreferredDir, const Asura_Vector_3 &xImpactPos) const;
    Asura_Ragdoll_Wrapper *GetRagdollWrapper() const;
    // match: 0x01744F70
    static void SetUseBoundingBoxForTaggingLOS() { s_bUseBoundingBoxForTaggingLOSTest = true; }
    // match: 0x01744FB0
    static void UnsetUseBoundingBoxForTaggingLOS() { s_bUseBoundingBoxForTaggingLOSTest = false; }
protected:
    Sniper2_ClientEntity_Actor(unsigned short usClassification);
    virtual ~Sniper2_ClientEntity_Actor();
    const Sniper2_Collision_Descriptor *GetDefaultCollisionDescriptor();
    virtual void OnEntityActivate();
    virtual void OnEntityDeactivate();
    // match: 0x01577A70
    virtual bool HandlesOwnLOSWhenAttached() const { return true; }
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual Axon_GS2_AnimSequenceData_Handler *CreateAnimSequenceHandler();
    void DeteatchGS2Attachment();
    unsigned int GetGS2Attachment();
    virtual void OnApplyDamage(const Sniper2_EntityDamage_ApplyToEntity &xDamage, const bool bJustDied);
    virtual void MakeDead();
    virtual void OnDeath(const Sniper2_EntityDamage_ApplyToEntity &xDamage);
    bool ProcessVehiclePassengerDeath(const Sniper2_EntityDamage_ApplyToEntity &xDamage);
    bool ProcessVehiclePassengerFlinch(const Sniper2_EntityDamage_ApplyToEntity &xDamage);
    void HandlePlayerKillStats(const Sniper2_EntityDamage_ApplyToEntity &xDamage);
    void HandleHeadImpact();
    void TriggerHeadExplode();
    void InitialiseInventorySystem();
    virtual bool InitialiseMovementSystem();
    virtual void CreateAnimationHandler(); // vtable +0x140
    virtual void Render();
    virtual void RenderShadow();
    virtual void GetRenderAABB(Asura_Bounding_Box &xAABB) const;
    virtual void UpdateAnimation();
    virtual void UpdateMovement(); // vtable +0x144
    virtual void UpdateAimDirection(); // vtable +0x148
    virtual Asura_Quat UpdateOrientation(); // vtable +0x14C
    virtual void GetDesiredForwardMovementDirection(Asura_AVector3 &xDirection) const; // vtable +0x150
    virtual void OnBeginLanding(const float fFallDistance); // vtable +0x154
    virtual void UpdateFalling(const Asura_Move *pxCurrentMove); // vtable +0x158
    virtual void OnEndFalling(); // vtable +0x15C
    virtual void ProcessClientUpdate(const Sniper2_Message_Actor_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri); // vtable +0x160
    virtual void HandleEndFalling(const float fFallDistance); // vtable +0x164
    void MakeRagdollForStartDead();
    void DestroyRagdollForStartDead();
    virtual void InitialiseAnimations(); // vtable +0x168
    virtual void HandleAnimFlags(); // vtable +0x16C
    void RequestVocalEffectChange(Sniper2_ClientEntity_Actor::Sniper2_VocalEvent eVocalEvent);
    void UpdateVocalEffectState();
    void UpdatePickups();
    void SendPickupMessage(unsigned int uPickup);
    void UpdateCrateUse();
    virtual bool ShouldCreateDamageEffect(const Sniper2_EntityDamage_ApplyDirectional &xDamage) const;
    virtual unsigned int SetDetailedLOSSkin();
    virtual void UnsetDetailedLOSSkin();
    void ForceDropBody();
    /* 0x007C */ Sniper2_Vertebrate_AnimationHandler *m_pxAnimationHandler;
    /* 0x0080 */ Sniper2_Actor_Camera *m_pxActorCamera;
    /* 0x0084 */ Sniper2_Actor_HUDHandler *m_pxHUDHandler;
    /* 0x0088 */ Sniper2_Inventory_System *m_pxInventorySystem;
    /* 0x008C */ Sniper2_Actor_PhysicsObjectHandler *m_pxPhysicsObjectHandler;
    /* 0x0090 */ Sniper2_Actor_MoveTestsHandler *m_pxMoveTestsHandler;
    /* 0x0094 */ Sniper2_Actor_HeartRateHandler *m_pxHeartRateHandler;
    /* 0x0098 */ Sniper2_Direction_Interpolator *m_pxMoveDirInterpolator;
    /* 0x009C */ unsigned int m_uLoadoutBP;
    /* 0x00A0 */ Asura_Vector_3 m_xAimDirection;
    /* 0x00AC */ Asura_Vector_3 m_xMovementDirection;
    /* 0x00B8 */ float m_fMovementDirectionMinAngVel;
    /* 0x00BC */ float m_fMovementDirectionMaxAngVel;
    /* 0x00C0 */ float m_fMovementDirectionMaxAngleForMinAngVel;
    /* 0x00C4 */ float m_fMovementDirectionMinAngleForMaxAngVel;
    /* 0x00C8 */ float m_fInitialMinAngVel;
    /* 0x00CC */ float m_fInitialMaxAngVel;
    /* 0x00D0 */ float m_fInitialMaxAngleForMinAngVel;
    /* 0x00D4 */ float m_fInitialMinAngleForMaxAngVel;
    /* 0x00D8 */ Sniper2_Focus_History m_xFocusHistory;
    /* 0x00F0 */ float m_fCurrNearFocusDistance;
    /* 0x00F4 */ float m_fCurrFarFocusDistance;
    /* 0x00F8 */ Asura_Vector_3 m_xFirstImpact;
    /* 0x0104 */ mutable bool m_bIsRagdoll; // mutable: the const IsRagdoll writes it
    /* 0x0108 */ float m_fTurnAnimAngVelScale;
    union {
        /* 0x010C */ unsigned int m_uActorFlags;
        struct {
            /* 0x010C:0 */ unsigned int m_eGroundType : 2;
            /* 0x010C:2 */ unsigned int m_bIsPlayer : 1;
            /* 0x010C:3 */ unsigned int m_bIsLocalPlayerFromCreateMessage : 1;
            /* 0x010C:4 */ unsigned int m_bIsAIActor : 1;
            /* 0x010C:5 */ unsigned int m_bIsAiming : 1;
            /* 0x010C:6 */ unsigned int m_bIsFalling : 1;
            /* 0x010C:7 */ unsigned int m_bIsUsingBinoculars : 1;
            /* 0x010C:8 */ unsigned int m_bDeadBody : 1;
            /* 0x010C:9 */ unsigned int m_bDestroyMovementSystem : 1;
            /* 0x010C:10 */ unsigned int m_bIsIdleForFidget : 1;
            /* 0x010C:11 */ unsigned int m_bIsFallingToDeath : 1;
            /* 0x010C:12 */ unsigned int m_bRightFootForward : 1;
            /* 0x010C:13 */ unsigned int m_bForceMovementDirection : 1;
            /* 0x010C:14 */ unsigned int m_bMakeNextStateTransitionInstant : 1;
            /* 0x010C:15 */ unsigned int m_bBulletCamAnimUpdateAllowed : 1;
            /* 0x010C:16 */ unsigned int m_bBulletCamAllowNormalDeathAnim : 1;
            /* 0x010C:17 */ unsigned int m_bBulletCamDeathAnimPlaying : 1;
            /* 0x010C:18 */ unsigned int m_bPlayerOnGS2 : 1;
            /* 0x010C:19 */ unsigned int m_bPlayerCoverGrenadeThrow : 1;
            /* 0x010C:20 */ unsigned int m_bAwareOfPlayer1 : 1;
            /* 0x010C:21 */ unsigned int m_bAwareOfPlayer2 : 1;
            /* 0x010C:22 */ unsigned int m_bAtWindow : 1;
            /* 0x010C:23 */ unsigned int m_bCorpseSearched : 1;
            /* 0x010C:24 */ unsigned int m_bSoundMasked : 1;
            /* 0x010C:25 */ unsigned int m_bIsAISniper : 1;
            /* 0x010C:26 */ unsigned int m_bHighPriorityRagdoll : 1;
            /* 0x010C:27 */ unsigned int m_bIsInitiallyAlerted : 1;
            /* 0x010C:28 */ unsigned int m_bIsInsideExplodingVehicle : 1;
            /* 0x010C:29 */ unsigned int m_bSuppressDamageEffectMessages : 1;
        };
    };
    union {
        /* 0x0110 */ unsigned int m_uVehiclePassengerFlags;
        struct {
            /* 0x0110:0 */ unsigned int m_bIsTankCommander : 1;
            /* 0x0110:1 */ unsigned int m_bIsTruckDriver : 1;
            /* 0x0110:2 */ unsigned int m_bIsTruckFrontPassenger : 1;
            /* 0x0110:3 */ unsigned int m_bIsTruckTrooper1 : 1;
            /* 0x0110:4 */ unsigned int m_bIsTruckTrooper2 : 1;
            /* 0x0110:5 */ unsigned int m_bIsTruckTrooper3 : 1;
            /* 0x0110:6 */ unsigned int m_bIsTruckTrooper4 : 1;
            /* 0x0110:7 */ unsigned int m_bIsTruckTrooper5 : 1;
            /* 0x0110:8 */ unsigned int m_bIsTruckTrooper6 : 1;
            /* 0x0110:9 */ unsigned int m_bIsCarDriver : 1;
            /* 0x0110:10 */ unsigned int m_bIsCarFrontPassenger : 1;
            /* 0x0110:11 */ unsigned int m_bIsCarBackPassenger1 : 1;
            /* 0x0110:12 */ unsigned int m_bIsCarBackPassenger2 : 1;
        };
    };
    /* 0x0114 */ Sniper2_ClientEntity_Actor::AimDirectionUsage m_aeAimDirectionUsage[3];
    /* 0x0120 */ Asura_AVector3 m_axTargetAimDirection[3];
    /* 0x0150 */ float m_afAimDirectionLimitAngle[3][4];
    /* 0x0180 */ float m_afAimDirectionAngVel[3];
    /* 0x0190 */ Asura_AVector3 m_xOldFwdForAimDirReset;
    /* 0x01A0 */ bool m_bGotOldFwdForAimDirReset;
    /* 0x01A2 */ unsigned short m_usFlagsToIgnore;
    /* 0x01A4 */ unsigned int m_uPlayerInfoGuid;
    /* 0x01A8 */ unsigned int m_uLastPlayerInfoGuid;
    /* 0x01AC */ unsigned int m_uDeadAnimHashID;
    /* 0x01B0 */ Sniper2_CoverState m_eCoverState;
    /* 0x01B4 */ bool m_bFacingRightBeforeMove;
    /* 0x01B5 */ bool m_bFacingLeftBeforeMove;
    /* 0x01B8 */ Sniper2_MovementSpeed m_eMovementSpeed;
    /* 0x01BC */ Sniper2_MovementSpeed m_ePreviousMovementSpeed;
    /* 0x01C0 */ Sniper2_ActorStance m_eActorStance;
    /* 0x01C4 */ Sniper2_ActorStance m_ePreviousStance;
    /* 0x01C8 */ Sniper2_ActorStance m_ePreviousFramesStance;
    /* 0x01CC */ Sniper2_ActorStance m_eStanceCoverTransitionPending;
    /* 0x01D0 */ float m_fStanceChangeDelay;
    /* 0x01D4 */ bool m_bStanceValid;
    /* 0x01D8 */ float m_fTimeFalling;
    /* 0x01DC */ float m_fYPosAtFallStart;
    /* 0x01E0 */ unsigned int m_uDogTagThiefId;
    /* 0x01E4 */ float m_fInnerTargetingRadius;
    /* 0x01E8 */ float m_fOuterTargetingRadius;
    /* 0x01EC */ unsigned int m_uTargetTurret;
    /* 0x01F0 */ unsigned int m_uOccupiedTurretGuid;
    /* 0x01F4 */ unsigned int m_uVehicleDismountAnim;
    /* 0x01F8 */ unsigned int m_uTrooperDismountStandAnim;
    /* 0x01FC */ unsigned int m_uTrooperDismountWalkAnim;
    /* 0x0200 */ unsigned int m_uTrooperDismountExitBackAnim;
    /* 0x0204 */ unsigned int m_uTrooperDismountExitOverAnim;
    /* 0x0208 */ unsigned int m_uTrooperDismountExitBehindAnim;
    /* 0x020C */ unsigned int m_uTrooperDismountExitLandAnim;
    /* 0x0210 */ unsigned int m_uWalkToExitMarkerHash;
    /* 0x0214 */ unsigned int m_uDismountExitMarkerHash;
    /* 0x0218 */ unsigned int m_uVehicleGuid;
    /* 0x021C */ bool m_bDismountVehicle;
    /* 0x021D */ bool m_bTrooperDismountVehicleViaBack;
    /* 0x021E */ bool m_bTrooperDismountVehicleViaSide;
    /* 0x021F */ bool m_bIsTrooperPassenger;
    /* 0x0220 */ unsigned int m_uTankCommanderIdleAnim;
    /* 0x0224 */ unsigned int m_uTankCommanderEmergeAnim;
    /* 0x0228 */ unsigned int m_uTankCommanderEmergedIdleAnim;
    /* 0x022C */ unsigned int m_uTankCommanderUnemergeAnim;
    /* 0x0230 */ bool m_bShouldEmerge;
    /* 0x0231 */ bool m_bShouldUnemerge;
    /* 0x0232 */ bool m_bProneTriggerTransitionPending;
    /* 0x0234 */ unsigned int m_uForcedFidgetTemplateOverride;
    /* 0x0238 */ bool m_bDeadBodyHasBeenMoved;
    /* 0x023C */ float m_fRagdollTimer;
    /* 0x0240 */ bool m_bDroppedWeapon;
    /* 0x0244 */ int m_xEmergencyIgnorePhysHandle;
    /* 0x0248 */ unsigned int m_uPickUpSound;
    /* 0x024C */ unsigned int m_uPickUpSoundDirect;
    static bool s_bUseBoundingBoxForTaggingLOSTest;
private:
    static void IntialiseFallTypesData();
    void DestroyMovementSystem();
    void UpdateAimDirFromCamera(Asura_AVector3 &xAimDir, const Asura_AMatrix3x3 &xClientOri);
    void DetachItemsAndShutdownInventory();
    void SetPlayerOnGS2(bool bOnGS2);
    Sniper2_Actor_PhysicsObjectHandler *GetControllingPhysicsObjectHandlerHelper() const;
    // match: 0x0154B990
    unsigned int GetCorpseSearcher() const { return m_uCorpseSearcher; }
public:
    typedef Sniper2_ClientEntity_PhysicalObject PARENT;
private:
    /* 0x0250 */ float m_fCollectPickupMessageTimeStamp;
    /* 0x0254 */ Asura_Vector_3 m_xImpactStrengthForRagdoll;
    /* 0x0260 */ Asura_Vector_3 m_xImpactPosForRagdoll;
    /* 0x026C */ Asura_Vector_3 m_xLastDamageImpulse;
    /* 0x0278 */ bool m_bHUDInfo_ShowDogTagTheftMessage;
    /* 0x027C */ float m_fDogTagThiefMessageTimer;
    /* 0x0280 */ int m_uCurrentVocalHandle;
    /* 0x0284 */ Sniper2_ClientEntity_Actor::Sniper2_VocalEvent m_eCurrentVocalEvent;
    /* 0x0288 */ unsigned int m_auVocalSoundHashes[18];
    /* 0x02D0 */ bool m_bVocalsDisabled;
    /* 0x02D4 */ int m_uLowHealthSoundHandle;
    /* 0x02D8 */ unsigned int m_uLowHealthSoundHash;
    /* 0x02DC */ unsigned int m_uDeathStingSoundHash;
    /* 0x02E0 */ Sniper2_ClientEntity_Actor::Sniper2_AuralMode m_eAuralMode;
    /* 0x02E4 */ float m_fAuralModeTimer;
    /* 0x02E8 */ float m_fAuralModeThreshold;
    /* 0x02EC */ float m_fPickupDelayTimer;
    /* 0x02F0 */ bool m_bIsTired;
    /* 0x02F4 */ float m_fTiredTimer;
    /* 0x02F8 */ float m_fTiredThreshold;
    /* 0x02FC */ float m_fIncapacitatedTimer;
    /* 0x0300 */ float m_fIncapacitatedTime;
    /* 0x0304 */ unsigned int m_uResuscitationTarget;
    /* 0x0308 */ bool m_bIsResuscitating;
    /* 0x0309 */ bool m_bResuscitationComplete;
    /* 0x030A */ bool m_bIsBeingResuscitated;
    /* 0x030C */ float m_fResuscitationTimer;
    /* 0x0310 */ float m_fResuscitationTime;
    /* 0x0314 */ bool m_bBulletCamActive;
    /* 0x0315 */ bool m_bIsSearchingCorpse;
    /* 0x0318 */ unsigned int m_uCorpseSearchGuid;
    /* 0x031C */ float m_fCorpseSearchTimer;
    /* 0x0320 */ bool m_bIsUsingCrate;
    /* 0x0324 */ unsigned int m_uCrateGuid;
    /* 0x0328 */ bool m_bIsCarryingBody;
    /* 0x032C */ unsigned int m_uCarryingBodyGuid;
    /* 0x0330 */ unsigned int m_uBeingCarriedByGuid;
    /* 0x0334 */ Sniper2_CarryState m_eCarryState;
    /* 0x0338 */ unsigned int m_uStealthKillTargetGuid;
    /* 0x033C */ unsigned int m_uStealthKillerGuid;
    /* 0x0340 */ unsigned int m_auCharacterSkinHashID[3];
    /* 0x034C */ unsigned int m_uFacialAnimFaceHash;
    /* 0x0350 */ unsigned int m_uDetailedLOSSkin;
    /* 0x0354 */ float m_fPlayerRestartPosAndOriInterpolationScale;
    /* 0x0358 */ float m_fSpawnTimeStamp;
    /* 0x035C */ float m_fLowHealthMixerThreshold;
    /* 0x0360 */ float m_fLowHealthSoundThreshold;
    /* 0x0364 */ float m_fFallShoutThreshold;
    /* 0x0368 */ unsigned int m_uCurrentPlayerKnowledgeState;
    /* 0x036C */ float m_fAIVisionTimer_P1;
    /* 0x0370 */ float m_fAIVisionTimer_P2;
    /* 0x0374 */ unsigned int m_uCurrentAlertState;
    /* 0x0378 */ unsigned int m_uCurrentTorsoFlinch;
    /* 0x037C */ unsigned int m_uCurrentLegsFlinch;
    /* 0x0380 */ unsigned int m_uCurrentArmsFlinch;
    /* 0x0384 */ Sniper2_Interpolator<float> m_xAIVisionTimerInterp_P1;
    /* 0x03A4 */ Sniper2_Interpolator<float> m_xAIVisionTimerInterp_P2;
    /* 0x03C4 */ float m_fNoSpeedChangeTimer;
    /* 0x03C8 */ float m_fMaxHealth;
    /* 0x03CC */ int m_iSoundMaskingShakeHandle;
    /* 0x03D0 */ int m_iSprintingShakeHandle;
    /* 0x03D4 */ unsigned int m_uCorpseSearcher;
    /* 0x03D8 */ bool m_bSentPlayerDeadMessage;
    /* 0x03DC */ unsigned int m_uCurrentAITarget;
    /* 0x03E0 */ float m_fDeathTimer;
    /* 0x03E4 */ unsigned int m_uGS2AttachID;
    static float s_afFallDamages[5];
    static float s_afFallThresholds[5];
    static float s_fADSDropFallingTimeThreshold;
    static float s_afImpactCamMinOffset[5];
    static unsigned int s_auFallShakes[5];
    static Asura_Hashed_List<Sniper2_ClientEntity_Actor> s_xList;
    static Asura_Hashed_List<Sniper2_ClientEntity_Actor> s_xRagdolledList;
    friend class Sniper2_ClientEntity_PlayerInfo;
};
