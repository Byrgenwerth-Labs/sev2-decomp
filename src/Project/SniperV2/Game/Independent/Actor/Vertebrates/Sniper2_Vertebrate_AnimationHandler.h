#pragma once

#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Actor/Sniper2_Actor_AnimationHandler.h"
#include "Animation/IK/Asura_Animation_IK_Solver.h"
#include "Core/Maths/Asura_Interpolator.h"

class Asura_Animation;
class Asura_AnimationBlend;
class Asura_AnimationController;
class Asura_AnimationController_Animation;
class Asura_AnimationController_Group;
class Asura_BitPacker;
class Asura_BitUnpacker;
class Asura_Blueprint;
class Asura_Entity_Renderable;
class Asura_FacialAnimation_AnimationHandler;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_Matrix_3x3;
class Asura_Physics_Ragdoll_Description;
class Asura_Ragdoll_Wrapper;
class Asura_Vector_3;
class Sniper2_AnimState_Blend;
class Sniper2_ClientEntity_Actor;

// pdbx: 0xAE6A, 16 bytes
struct Sniper2_Flinch_Blend {
    /* 0x0000 */ unsigned int m_uPrimaryDirFlinch;
    /* 0x0004 */ unsigned int m_uSecondaryDirFlinch;
    /* 0x0008 */ float m_fPrimaryDirWeight;
    /* 0x000C */ float m_fSecondaryDirWeight;
    void Clear();
};

// pdbx: 0x24790, 488 bytes, vtable 0x01A09D98
class Sniper2_Vertebrate_AnimationHandler : public Sniper2_Actor_AnimationHandler {
public:
    class Sniper2_IK_LOSFunctor {
    public:
        Sniper2_IK_LOSFunctor();
        void SetExclusionLists(unsigned int, const unsigned short *, unsigned int, const unsigned int *);
        void SetOutputData(Asura_LOS_OutputData &xLOSOut);
        bool ShouldIgnore(unsigned int uGuid, const Asura_Entity_Renderable &xEntity) const;
        bool TestRay(Asura_Entity_Renderable &xEntity, const Asura_LOS_InputData &xInputData);
        float GetInitialMaxDistance();
        float GetMaxDistance();
        bool ShouldStop();
    private:
        /* 0x0000 */ Asura_LOS_OutputData *m_pxOutData;
        /* 0x0004 */ unsigned int m_uNumClassificationExceptions;
        /* 0x0008 */ const unsigned short *m_ausClassification;
        /* 0x000C */ unsigned int m_uNumGuidExceptions;
        /* 0x0010 */ const unsigned int *m_auGuid;
    };
    Sniper2_Vertebrate_AnimationHandler(Sniper2_ClientEntity_Actor &xOwner);
private:
    Sniper2_Vertebrate_AnimationHandler();
    Sniper2_Vertebrate_AnimationHandler(const Sniper2_Vertebrate_AnimationHandler &);
public:
    virtual ~Sniper2_Vertebrate_AnimationHandler();
    virtual void Initialise();
    virtual void Shutdown();
    virtual void UpdateSkin();
    virtual void Update();
    virtual void Render() const;
    virtual void RenderDebugInfo();
protected:
    virtual void RenderDebugInfo(Asura_Vector_3 &xOutputPos);
public:
    virtual float GetDefaultDirectionBlendTweenTime(); // vtable +0x5C
    bool MakeRagdoll(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xImpactStrength, const Asura_Vector_3 &xImpactPosition);
    bool DestroyRagdoll(bool bDestroyEntity);
    int GetRagdollHandle() const;
    virtual bool IsRagdoll() const;
    virtual bool IsRagdollFadingOut() const; // vtable +0x60
    virtual float GetRagdollStartFadingOutTime() const; // vtable +0x64
    virtual void EnableIKSolver();
    virtual void DisableIKSolver();
    virtual void PauseCurrentAnimState();
    virtual void PlayCurrentAnimState();
    virtual void ResetMovementParametrics(); // vtable +0x68
    virtual bool IsCurrentAnimStateFinished() const;
    virtual void SetCurrentAnimStateLooped(const bool bSet);
    void AddHandsPose(unsigned int uRightHandPoseAnimHash, unsigned int uLeftHandPoseAnimHash, bool bInstant);
    void PlayFlinchAnimation(int iBoneHit, float fBaseWeight, const Asura_Vector_3 &xImpactDirection, bool bForceTorso, bool bDeathReplacement, bool bPlayLegFlinches);
    void PlayVehiclePassengerFlinch(unsigned int uTorsoFlinchAnimHash, unsigned int uHeadFlinchAnimHashID);
    void StopLegsFlinch();
    void StopArmsFlinch();
    void StopTorsoFlinch();
    void StopAllFlinches(bool bInstant);
    bool AreAnyFlinchPlaying() const;
    virtual bool OnWeaponTweening(unsigned int uAnimHash, unsigned int uDeltaAnimHash, bool bInstant, float fStartTimer); // vtable +0x6C
    virtual bool OnWeaponRetracting(unsigned int uAnimHash, unsigned int uDeltaAnimHash, bool bCalculateMovement); // vtable +0x70
    virtual bool OnWeaponExtending(unsigned int uAnimHash, unsigned int uDeltaAnimHash, bool bCalculateMovement); // vtable +0x74
    unsigned int PlayWeaponAnimation(unsigned int uAnimHash, unsigned int uDeltaAnimHash, float fTweenInTime, float fTweenOutTime, bool bUseFiringGroup, bool bUseNewGroup, bool bAnimatedTweenIn, bool bAnimatedTweenOut, unsigned int &uDeltaAnimControllerHash, unsigned int uFlags, float fStartTimer);
    unsigned int PlayThrowAnimation(unsigned int uAnimHash, unsigned int uDeltaAnimHash, float fTweenInTime, float fTweenOutTime, unsigned int &uDeltaAnimControllerHash, unsigned int uFlags);
    void StopWeaponAnimation(unsigned int uAnimControllerHash, bool bInstant);
    bool IsWeaponAnimationPlaying(unsigned int uAnimControllerHash) const;
    void FinishCurrentWeaponAction();
    virtual unsigned int GetFootStepFlags() const;
    virtual const Sniper2_Actor_AnimStateData *GetCurrentAnimStateData() const;
    virtual const Sniper2_Actor_AnimStateData *GetAnimStateData(const unsigned int uWeaponHash, unsigned int uAimingState, unsigned int uMoveState, unsigned int uMoveSpeed, unsigned int uRegionIndex, unsigned int uAnimIndex) const;
    void PredictMarkerLocationAtAnimFlag(unsigned int uMainAnim, unsigned int uMarkerHash, unsigned int uFlag, Asura_Vector_3 &xPosition, Asura_Matrix_3x3 &xOrientation, bool bUseRealBlend) const;
    void PredictMarkerLocationAtParametricTime(unsigned int uMainAnim, unsigned int uMarkerHash, float fTime, Asura_Vector_3 &xPosition, Asura_Matrix_3x3 &xOrientation, bool bUseRealBlend) const;
    void SetRagDollAsleep() const;
    bool IsRagDollAsleep() const;
    void WakeUpRagDoll() const;
    virtual Asura_AnimationController_Group *GetIdleGroup();
    void EnableFacialAnimation();
    void DisableFacialAnimation();
    virtual void UpdateWeaponHoldAndLoweredAnims(const Sniper2_Actor_AnimStateData *pxStateData, Asura_AnimationController_Group *pxDestGroup, bool bHoldAnimOnly);
    void ChangeWeaponLoweredTimer();
    // match: 0x016F0180
    void ResetRestTweenTimer() { m_fFidgetRestFakeTweenTimer = 0.0f; }
    Sniper2_MovementState GetCurrentMovementState() const;
    Sniper2_MovementState GetNewMovementState() const;
    Sniper2_AimingState GetCurrentAimingState() const { return m_eAimingState; }
    static void AddConsoleVariables();
    void RequestIKSolverReinitialisation();
    void ShiftRootBoneInIKSolver(float fRootBoneShift);
    void DisableIKRootBoneShifting();
    void GetCurrentStateDescription(char *szStateDesc);
    float GetFidgetFakeTweenTimer() const;
    Sniper2_MovementSpeed GetCurrentSpeedGroupSlow() const;
    Sniper2_MovementSpeed GetCurrentSpeedGroupFast() const;
    float GetCurrentBlendSpeed() const;
    void GetCurrentAnimBlendRegions(unsigned int *puRegionArray) const;
    void GetCurrentACWAnimIndices(unsigned int *puIndexArray) const;
    void SetCurrentMovementState(Sniper2_MovementState eState);
    void SetCurrentAimingState(Sniper2_AimingState eState);
    void SetCurrentSpeedGroupSlow(Sniper2_MovementSpeed eSpeed);
    void SetCurrentSpeedGroupFast(Sniper2_MovementSpeed eSpeed);
    void SetCurrentBlendSpeed(float fSpeed);
    void SetCurrentAnimBlendRegions(const unsigned int *puRegionArray);
    void SetCurrentACWAnimIndices(const unsigned int *puIndexArray);
    void RegisterRecreatedState();
protected:
    virtual void UpdateAnimState(); // vtable +0x78
    virtual void UpdateMovementParametrics(); // vtable +0x7C
    virtual void UpdateAnimStateData(const Sniper2_Actor_AnimStateData *pxAnimDataSlow, const Sniper2_Actor_AnimStateData *pxAnimDataFast, const bool bLoop, const float fBlendSpeed, const float fOSMoveDirAngle, const float fTweenTime, const bool bSynch);
    void UpdateAimAndTurnAnims();
    void UpdateWeaponAnims(Sniper2_MovementState ePreviousState);
    void UpdateFacialExpression();
    void UpdateIKChainsStatus(bool bJustCreated);
    void StopFlinchesInGroup(unsigned int uGroupHash, bool bInstant);
    unsigned int RecreateFlinchGroup(unsigned int uGroupHash, const char *szGroupName, Asura_AnimationController_Group *&pxGroup, unsigned int uPriority);
    bool CreateRagdoll(const Asura_Physics_Ragdoll_Description &xDescription, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xImpactStrength, const Asura_Vector_3 &xImpactPosition);
    bool DestroyRagdollKeepRendering();
    virtual void UpdateRagdollFading(Asura_Ragdoll_Wrapper *pxRagdollWrapper); // vtable +0x80
    virtual int GetRagdollPriority() const; // vtable +0x84
    void StartRagdollFadingIfAppropriate(Asura_Ragdoll_Wrapper *pxRagdollWrapper);
    /* 0x0070 */ Sniper2_ClientEntity_Actor &m_xOwnerVertebrate;
    /* 0x0074 */ int m_iRagdollHandle;
    /* 0x0078 */ float m_fMoveAngle;
    /* 0x007C */ float m_fSpeedParametric;
    /* 0x0080 */ const Sniper2_Actor_AnimStateData *m_pxCurrentSlowAnimData;
    /* 0x0084 */ const Sniper2_Actor_AnimStateData *m_pxCurrentFastAnimData;
    /* 0x0088 */ unsigned int m_auSpeedAACGHash[2];
    /* 0x0090 */ unsigned int m_aauAACAHash[2][2];
    /* 0x00A0 */ float m_aauAnimDurationModifier[2][2];
    /* 0x00B0 */ unsigned int m_uFootstepsAACAHash;
    /* 0x00B4 */ unsigned int m_auBankLeftAACAHash[2];
    /* 0x00BC */ unsigned int m_auBankRightAACAHash[2];
    /* 0x00C4 */ float m_fCurrentBlendSpeed;
    /* 0x00C8 */ float m_afCurrentBlendDir[2];
    /* 0x00D0 */ unsigned int m_auCurrentAnimBlendRegion[2];
    /* 0x00D8 */ unsigned int m_auCurrentACWAnimIndex[2];
    /* 0x00E0 */ unsigned int m_auLastAnimBlendRegion[2];
    /* 0x00E8 */ unsigned int m_auWeaponAACAHash[2];
    /* 0x00F0 */ float m_fWeaponLoweredTimerProportion;
    /* 0x00F4 */ float m_fWorldspaceMoveAngle;
    /* 0x00F8 */ float m_fBankLeftTimer;
    /* 0x00FC */ float m_fBankRightTimer;
    /* 0x0100 */ Asura_Animation_IK_Solver m_xIKSolver;
    /* 0x0148 */ unsigned int m_auSkinHashes[2];
    /* 0x0150 */ Asura_FacialAnimation_AnimationHandler *m_pxFacialAnimationHandler;
public:
    typedef Sniper2_Actor_AnimationHandler PARENT;
private:
    void UpdateAnimBlends(bool bLoop, float fOSMoveDirAngle, bool bNewStateSync);
    void TweenToNewDirectionalAnimGroup(const Sniper2_Actor_AnimStateData *pxAnimDataACW, const Sniper2_Actor_AnimStateData *pxAnimDataCW, unsigned int uSpeedItr, float fDirBlendWeight, bool bLoop, float fTweenTime);
    void UpdateBankAnims();
    void InitialiseIKSolver();
    void ShutdownIKSolver();
    void SetIKSolverDefault();
    void SetIKSolverProned();
    Sniper2_AimingState GetNewAimingState() const;
    bool StartTransitionMove(const Asura_Blueprint *pxMovesBP, const Sniper2_Actor_AnimStateData *pxTestData, float fTargetAngle, Sniper2_MovementSpeed eTargetSpeed, bool bIsCurrentState);
    void UpdateCanPlaySoundsFlags();
    /* 0x0154 */ float m_fLastFadeParametric;
    /* 0x0158 */ float m_fBoneDataUpdateTweenTimer;
    /* 0x015C */ float m_fDefaultDirectionBlendTweenTime;
    /* 0x0160 */ Sniper2_MovementSpeed m_eCurrentSpeedGroupSlow;
    /* 0x0164 */ Sniper2_MovementSpeed m_eCurrentSpeedGroupFast;
    /* 0x0168 */ Asura_Interpolator_RotateVector<Asura_Vector_3> m_xSmoothedMoveDirection;
    /* 0x01AC */ unsigned int m_uCurrentWeapon;
    /* 0x01B0 */ Sniper2_MovementState m_eMovementState;
    /* 0x01B4 */ Sniper2_AimingState m_eAimingState;
    /* 0x01B8 */ bool m_bIKSolverInitRequested;
    Sniper2_Vertebrate_AnimationHandler &operator=(const Sniper2_Vertebrate_AnimationHandler &);
    /* 0x01B9 */ bool m_bSentPlayerDeadMessage;
    /* 0x01BC */ unsigned int m_uNumHits;
    /* 0x01C0 */ float m_fSpeedRestrictionTimer;
    /* 0x01C4 */ float m_fRestrictionDuration;
    /* 0x01C8 */ float m_fFacialExpressionTimer;
    /* 0x01CC */ unsigned int m_uFacialFlinchACHash;
    /* 0x01D0 */ unsigned int m_uFacialAnimControllerHash;
    /* 0x01D4 */ unsigned int m_uFacialAnimGroupHash;
    /* 0x01D8 */ unsigned int m_uLastAlertState;
    /* 0x01DC */ unsigned int m_uRestAnimControllerHash;
    /* 0x01E0 */ float m_fFidgetRestFakeTweenTimer;
    /* 0x01E4 */ bool m_bHasRecreatedState;
};

// pdbx: 0x235C6, 24 bytes, vtable 0x01A0B694
class Sniper2_AnimState_Controller {
public:
    virtual ~Sniper2_AnimState_Controller(); // vtable +0x00
    virtual bool Pack(Asura_BitPacker &xBitPacker) const; // vtable +0x04
    virtual void Unpack(Asura_BitUnpacker &xBitUnpacker); // vtable +0x08
    virtual bool IsGroup() const = 0; // vtable +0x0C
    void SetBlendToPreviousController(Sniper2_AnimState_Blend *pxBlend);
    void SetBlendToNextController(Sniper2_AnimState_Blend *pxBlend);
    const Sniper2_AnimState_Blend *GetBlendToPreviousController() const;
    const Sniper2_AnimState_Blend *GetBlendToNextController() const;
protected:
    Sniper2_AnimState_Controller();
    void StoreController(const Asura_AnimationController *pxController);
    unsigned int GetControllerFlags() const;
    virtual unsigned int GetSubclassFlagBits() const = 0; // vtable +0x10
    /* 0x0004 */ unsigned int m_uPriority;
    /* 0x0008 */ Sniper2_AnimState_Blend *m_pxBlendToPreviousController;
    /* 0x000C */ Sniper2_AnimState_Blend *m_pxBlendToNextController;
private:
    /* 0x0010 */ unsigned int m_uBaseFlags;
    /* 0x0014 */ unsigned int m_uSubclassFlags;
};

// pdbx: 0x235C9, 48 bytes, vtable 0x01A0B6AC
class Sniper2_AnimState_ControllerAnimation : public Sniper2_AnimState_Controller {
public:
    Sniper2_AnimState_ControllerAnimation();
    virtual ~Sniper2_AnimState_ControllerAnimation();
    void StoreAnimation(const Asura_AnimationController_Animation *pxControllerAnim);
    void CreateAnimation(Asura_Animation *pxParentAnim, Asura_AnimationBlend *pxBlendToPrevious, Asura_AnimationController_Group *pxParentGroup) const;
    virtual bool Pack(Asura_BitPacker &xBitPacker) const;
    virtual void Unpack(Asura_BitUnpacker &xBitUnpacker);
    virtual bool IsGroup() const;
protected:
    virtual unsigned int GetSubclassFlagBits() const;
    /* 0x0018 */ unsigned int m_uAnimHash;
    /* 0x001C */ float m_fDuration;
    /* 0x0020 */ float m_fParametricStartTime;
    /* 0x0024 */ float m_fParametricEndTime;
    /* 0x0028 */ float m_fParametricTimer;
    /* 0x002C */ bool m_bPlaying;
    /* 0x002D */ bool m_bPaused;
    /* 0x002E */ bool m_bFinished;
public:
    typedef Sniper2_AnimState_Controller PARENT;
};

// pdbx: 0x235CC, 32 bytes, vtable 0x01A0B6C4
class Sniper2_AnimState_ControllerGroup : public Sniper2_AnimState_Controller {
public:
    Sniper2_AnimState_ControllerGroup();
    virtual ~Sniper2_AnimState_ControllerGroup();
    void StoreGroup(const Asura_AnimationController_Group *pxControllerGroup, const Asura_Animation *pxParentAnim);
    void CreateGroup(Asura_Animation *pxParentAnim, Asura_AnimationBlend *pxBlendToPrevious, Asura_AnimationController_Group *pxParentGroup, Asura_AnimationController_Group *pxExistingGroup) const;
    virtual bool Pack(Asura_BitPacker &xBitPacker) const;
    virtual void Unpack(Asura_BitUnpacker &xBitUnpacker);
    virtual bool IsGroup() const;
protected:
    virtual unsigned int GetSubclassFlagBits() const;
    /* 0x0018 */ unsigned int m_uNumChildControllers;
    /* 0x001C */ Sniper2_AnimState_Controller *m_pxFirstChildController;
public:
    typedef Sniper2_AnimState_Controller PARENT;
};

// pdbx: 0xAF13, 16 bytes
class Sniper2_AnimState_Blend {
public:
    Sniper2_AnimState_Blend();
    ~Sniper2_AnimState_Blend();
    void StoreBlend(const Asura_AnimationBlend *pxBlend);
    Asura_AnimationBlend *CreateBlend() const;
    void Pack(Asura_BitPacker &xBitPacker) const;
    void Unpack(Asura_BitUnpacker &xBitUnpacker);
protected:
    /* 0x0000 */ float m_fWeight;
    /* 0x0004 */ bool m_bSyncToNext;
    /* 0x0005 */ bool m_bDeltasUseBlends;
    /* 0x0006 */ bool m_bSlerpVelocity;
    /* 0x0008 */ Sniper2_AnimState_Controller *m_pxPreviousController;
    /* 0x000C */ Sniper2_AnimState_Controller *m_pxNextController;
};

// guess: Sniper2_Vertebrate_AnimationStatus: out-of-line functions in Sniper2_Vertebrate_AnimationHandler.cpp (6)
// pdbx: 0x235DD, 40 bytes
class Sniper2_Vertebrate_AnimationStatus {
public:
    Sniper2_Vertebrate_AnimationStatus();
    ~Sniper2_Vertebrate_AnimationStatus();
    void StoreStatus(const Sniper2_Vertebrate_AnimationHandler *pxHandler);
    void RecreateStatus(Sniper2_Vertebrate_AnimationHandler *pxHandler) const;
    bool Pack(Asura_BitPacker &xBitPacker) const;
    void Unpack(Asura_BitUnpacker &xBitUnpacker);
protected:
    /* 0x0000 */ Sniper2_AnimState_ControllerGroup *m_pxRootControllerStatus;
    /* 0x0004 */ Sniper2_MovementState m_eMovementState;
    /* 0x0008 */ Sniper2_AimingState m_eAimingState;
    /* 0x000C */ Sniper2_MovementSpeed m_eCurrentSpeedGroupSlow;
    /* 0x0010 */ Sniper2_MovementSpeed m_eCurrentSpeedGroupFast;
    /* 0x0014 */ float m_fCurrentBlendSpeed;
    /* 0x0018 */ unsigned int m_auCurrentAnimBlendRegion[2];
    /* 0x0020 */ unsigned int m_auCurrentACWAnimIndex[2];
};
