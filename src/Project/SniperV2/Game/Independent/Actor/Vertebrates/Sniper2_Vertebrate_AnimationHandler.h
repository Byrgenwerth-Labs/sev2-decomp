#pragma once

#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Actor/Sniper2_Actor_AnimationHandler.h"
#include "Animation/IK/Asura_Animation_IK_Solver.h"
#include "Core/Asura_LOS.h"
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























































struct Sniper2_Flinch_Blend {
    /* 0x0000 */ unsigned int m_uPrimaryDirFlinch;
    /* 0x0004 */ unsigned int m_uSecondaryDirFlinch;
    /* 0x0008 */ float m_fPrimaryDirWeight;
    /* 0x000C */ float m_fSecondaryDirWeight;
    // 0x01755D40: emitted only by callers not yet written
    // Sniper2_Flinch_Blend::Clear
    void Clear()
    {
        m_fPrimaryDirWeight = 0.0f;
        m_fSecondaryDirWeight = 0.0f;
        m_uPrimaryDirFlinch = 0u;
        m_uSecondaryDirFlinch = 0u;
    }
};






// vtable: 0x01A09D98

class Sniper2_Vertebrate_AnimationHandler : public Sniper2_Actor_AnimationHandler {

public:
    Sniper2_Vertebrate_AnimationHandler(Sniper2_ClientEntity_Actor &);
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
    // match: 0x0174B530
    // Sniper2_Vertebrate_AnimationHandler::RenderDebugInfo
    virtual void RenderDebugInfo() { Sniper2_Actor_AnimationHandler::RenderDebugInfo(); }
protected:
    virtual void RenderDebugInfo(Asura_Vector_3 &);
public:
    // match: 0x0174B580
    // Sniper2_Vertebrate_AnimationHandler::GetDefaultDirectionBlendTweenTime
    virtual float GetDefaultDirectionBlendTweenTime() { return m_fDefaultDirectionBlendTweenTime; }  // vtable +0x5C, pdbx: line 123
    bool MakeRagdoll(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const Asura_Vector_3 &, const Asura_Vector_3 &);
    bool DestroyRagdoll(bool);
    // match: 0x01564DA0
    // Sniper2_Vertebrate_AnimationHandler::GetRagdollHandle
    int GetRagdollHandle() const { return m_iRagdollHandle; }
    virtual bool IsRagdoll() const;
    virtual bool IsRagdollFadingOut() const; // vtable +0x60
    // match: 0x0174B5C0
    // Sniper2_Vertebrate_AnimationHandler::GetRagdollStartFadingOutTime
    virtual float GetRagdollStartFadingOutTime() const { return 3.0f; }  // vtable +0x64, pdbx: line 131
    virtual void EnableIKSolver();
    virtual void DisableIKSolver();
    virtual void PauseCurrentAnimState();
    virtual void PlayCurrentAnimState();
    virtual void ResetMovementParametrics(); // vtable +0x68
    virtual bool IsCurrentAnimStateFinished() const;
    virtual void SetCurrentAnimStateLooped(const bool);
    void AddHandsPose(unsigned int, unsigned int, bool);
    void PlayFlinchAnimation(int, float, const Asura_Vector_3 &, bool, bool, bool);
    void PlayVehiclePassengerFlinch(unsigned int, unsigned int);
    // match: 0x0156EB40
    // Sniper2_Vertebrate_AnimationHandler::StopLegsFlinch
    void StopLegsFlinch() { StopFlinchesInGroup(m_uRootLegsFlinchGroupHash, false); }
    void StopArmsFlinch();
    void StopTorsoFlinch();
    void StopAllFlinches(bool);
    bool AreAnyFlinchPlaying() const;
    virtual bool OnWeaponTweening(const unsigned int, const unsigned int, const bool, float); // vtable +0x6C
    virtual bool OnWeaponRetracting(const unsigned int, const unsigned int, const bool); // vtable +0x70
    virtual bool OnWeaponExtending(const unsigned int, const unsigned int, const bool); // vtable +0x74
    unsigned int PlayWeaponAnimation(const unsigned int, const unsigned int, const float, const float, bool, bool, bool, bool, unsigned int &, unsigned int, float);
    unsigned int PlayThrowAnimation(const unsigned int, const unsigned int, const float, const float, unsigned int &, unsigned int);
    void StopWeaponAnimation(const unsigned int, const bool);
    bool IsWeaponAnimationPlaying(const unsigned int) const;
    void FinishCurrentWeaponAction();
    virtual unsigned int GetFootStepFlags() const;
    virtual const Sniper2_Actor_AnimStateData *GetCurrentAnimStateData() const;
    virtual const Sniper2_Actor_AnimStateData *GetAnimStateData(const unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
    void PredictMarkerLocationAtAnimFlag(const unsigned int, const unsigned int, const unsigned int, Asura_Vector_3 &, Asura_Matrix_3x3 &, const bool) const;
    void PredictMarkerLocationAtParametricTime(const unsigned int, const unsigned int, const float, Asura_Vector_3 &, Asura_Matrix_3x3 &, const bool) const;
    void SetRagDollAsleep() const;
    bool IsRagDollAsleep() const;
    void WakeUpRagDoll() const;
    virtual Asura_AnimationController_Group *GetIdleGroup();
    void EnableFacialAnimation();
    void DisableFacialAnimation();
    virtual void UpdateWeaponHoldAndLoweredAnims(const Sniper2_Actor_AnimStateData *, Asura_AnimationController_Group *, bool);
    void ChangeWeaponLoweredTimer();


















    // match: 0x016F0180
    // Sniper2_Vertebrate_AnimationHandler::ResetRestTweenTimer
    void ResetRestTweenTimer() { m_fFidgetRestFakeTweenTimer = 0.0f; }
    // match: 0x0156E510
    // Sniper2_Vertebrate_AnimationHandler::GetCurrentMovementState
    Sniper2_MovementState GetCurrentMovementState() const { return m_eMovementState; }
    Sniper2_MovementState GetNewMovementState() const;
    // match: 0x015B4A50
    // Sniper2_Vertebrate_AnimationHandler::GetCurrentAimingState
    Sniper2_AimingState GetCurrentAimingState() const { return m_eAimingState; }
    static void AddConsoleVariables();
    void RequestIKSolverReinitialisation();
    // match: 0x015A5810
    // Sniper2_Vertebrate_AnimationHandler::ShiftRootBoneInIKSolver
    void ShiftRootBoneInIKSolver(float fRootBoneShift) { m_xIKSolver.EnableRootBoneShift(fRootBoneShift); }
    // match: 0x015A5350
    // Sniper2_Vertebrate_AnimationHandler::DisableIKRootBoneShifting
    void DisableIKRootBoneShifting() { m_xIKSolver.DisableRootBoneShift(); }
    void GetCurrentStateDescription(char *);
    // match: 0x014DBA80
    // Sniper2_Vertebrate_AnimationHandler::GetFidgetFakeTweenTimer
    float GetFidgetFakeTweenTimer() const { return m_fFidgetRestFakeTweenTimer; }
    // match: 0x0175F780
    // Sniper2_Vertebrate_AnimationHandler::GetCurrentSpeedGroupSlow
    Sniper2_MovementSpeed GetCurrentSpeedGroupSlow() const { return m_eCurrentSpeedGroupSlow; }
    // match: 0x0175F7C0
    // Sniper2_Vertebrate_AnimationHandler::GetCurrentSpeedGroupFast
    Sniper2_MovementSpeed GetCurrentSpeedGroupFast() const { return m_eCurrentSpeedGroupFast; }
    // match: 0x0175F800
    // Sniper2_Vertebrate_AnimationHandler::GetCurrentBlendSpeed
    float GetCurrentBlendSpeed() const { return m_fCurrentBlendSpeed; }
    // match: 0x0175F840
    // Sniper2_Vertebrate_AnimationHandler::GetCurrentAnimBlendRegions
    void GetCurrentAnimBlendRegions(unsigned int *puRegionArray) const
    {
        puRegionArray[0] = m_auCurrentAnimBlendRegion[0];
        puRegionArray[1] = m_auCurrentAnimBlendRegion[1];
    } // pdbx: the closing brace's line entry is line 217
    // match: 0x0175F8A0
    // Sniper2_Vertebrate_AnimationHandler::GetCurrentACWAnimIndices
    void GetCurrentACWAnimIndices(unsigned int *puIndexArray) const
    {
        puIndexArray[0] = m_auCurrentACWAnimIndex[0];
        puIndexArray[1] = m_auCurrentACWAnimIndex[1];
    } // pdbx: the closing brace's line entry is line 222
    // match: 0x0175FA40
    // Sniper2_Vertebrate_AnimationHandler::SetCurrentMovementState
    void SetCurrentMovementState(Sniper2_MovementState eState) { m_eMovementState = eState; }
    // match: 0x0175FA90
    // Sniper2_Vertebrate_AnimationHandler::SetCurrentAimingState
    void SetCurrentAimingState(Sniper2_AimingState eState) { m_eAimingState = eState; }
    // match: 0x0175FAE0
    // Sniper2_Vertebrate_AnimationHandler::SetCurrentSpeedGroupSlow
    void SetCurrentSpeedGroupSlow(Sniper2_MovementSpeed eSpeed) { m_eCurrentSpeedGroupSlow = eSpeed; }
    // match: 0x0175FB30
    // Sniper2_Vertebrate_AnimationHandler::SetCurrentSpeedGroupFast
    void SetCurrentSpeedGroupFast(Sniper2_MovementSpeed eSpeed) { m_eCurrentSpeedGroupFast = eSpeed; }
    // match: 0x0175FB80
    // Sniper2_Vertebrate_AnimationHandler::SetCurrentBlendSpeed
    void SetCurrentBlendSpeed(float fSpeed) { m_fCurrentBlendSpeed = fSpeed; }
    // match: 0x0175FBD0
    // Sniper2_Vertebrate_AnimationHandler::SetCurrentAnimBlendRegions
    void SetCurrentAnimBlendRegions(const unsigned int *puRegionArray)
    {
        m_auCurrentAnimBlendRegion[0] = puRegionArray[0];
        m_auCurrentAnimBlendRegion[1] = puRegionArray[1];
    } // pdbx: the closing brace's line entry is line 234
    // match: 0x0175FC30
    // Sniper2_Vertebrate_AnimationHandler::SetCurrentACWAnimIndices
    void SetCurrentACWAnimIndices(const unsigned int *puIndexArray)
    {
        m_auCurrentACWAnimIndex[0] = puIndexArray[0];
        m_auCurrentACWAnimIndex[1] = puIndexArray[1];
    } // pdbx: the closing brace's line entry is line 239
    // match: 0x0175FC90
    // Sniper2_Vertebrate_AnimationHandler::RegisterRecreatedState
    void RegisterRecreatedState() { m_bHasRecreatedState = true; }
    // 0xAED0: 20 bytes, unique name VSniper2_IK_LOSFunctor@Sniper2_Vertebrate_AnimationHandler@@, property 0x020A
    class Sniper2_IK_LOSFunctor {
    public:
        // 0x0175B810: emitted only by callers not yet written
        // Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor::Sniper2_IK_LOSFunctor
        Sniper2_IK_LOSFunctor() : m_pxOutData(NULL), m_uNumClassificationExceptions(0u), m_ausClassification(NULL), m_uNumGuidExceptions(0u), m_auGuid(NULL) { }
        void SetExclusionLists(const unsigned int, const unsigned short *, const unsigned int, const unsigned int *);
        // 0x01760540: emitted only by callers not yet written
        // Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor::SetOutputData
        void SetOutputData(Asura_LOS_OutputData &xLOSOut) { m_pxOutData = &xLOSOut; }
        bool ShouldIgnore(const unsigned int, const Asura_Entity_Renderable &) const;
        bool TestRay(Asura_Entity_Renderable &, const Asura_LOS_InputData &);
        // 0x01760DE0: emitted only by callers not yet written
        // Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor::GetInitialMaxDistance
        float GetInitialMaxDistance() { return m_pxOutData ? m_pxOutData->m_fDistanceToIntersection : LargeFloat; }
        // 0x01760E60: emitted only by callers not yet written
        // Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor::GetMaxDistance
        float GetMaxDistance() { return m_pxOutData ? m_pxOutData->m_fDistanceToIntersection : LargeFloat; }
        // 0x01760EE0: emitted only by callers not yet written
        // Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor::ShouldStop
        bool ShouldStop() { return false; }
    private:
        /* 0x0000 */ Asura_LOS_OutputData *m_pxOutData;
        /* 0x0004 */ unsigned int m_uNumClassificationExceptions;
        /* 0x0008 */ const unsigned short *m_ausClassification;
        /* 0x000C */ unsigned int m_uNumGuidExceptions;
        /* 0x0010 */ const unsigned int *m_auGuid;
    };
protected:
    virtual void UpdateAnimState(); // vtable +0x78
    virtual void UpdateMovementParametrics(); // vtable +0x7C
    virtual void UpdateAnimStateData(const Sniper2_Actor_AnimStateData *, const Sniper2_Actor_AnimStateData *, const bool, const float, const float, const float, const bool);
    void UpdateAimAndTurnAnims();
    void UpdateWeaponAnims(Sniper2_MovementState);
    void UpdateFacialExpression();
    void UpdateIKChainsStatus(bool);
    void StopFlinchesInGroup(unsigned int, bool);
    unsigned int RecreateFlinchGroup(unsigned int, const char *, Asura_AnimationController_Group *&, unsigned int);
    bool CreateRagdoll(const Asura_Physics_Ragdoll_Description &, const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const Asura_Vector_3 &, const Asura_Vector_3 &);
    bool DestroyRagdollKeepRendering();
    virtual void UpdateRagdollFading(Asura_Ragdoll_Wrapper *); // vtable +0x80
    // match: 0x0174B600
    // Sniper2_Vertebrate_AnimationHandler::GetRagdollPriority
    virtual int GetRagdollPriority() const { return 10; }  // vtable +0x84, pdbx: line 284
    void StartRagdollFadingIfAppropriate(Asura_Ragdoll_Wrapper *);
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
    typedef Sniper2_Actor_AnimationHandler PARENT;
private:
    void UpdateAnimBlends(const bool, const float, const bool);
    void TweenToNewDirectionalAnimGroup(const Sniper2_Actor_AnimStateData *, const Sniper2_Actor_AnimStateData *, const unsigned int, const float, const bool, const float);
    void UpdateBankAnims();
    void InitialiseIKSolver();
    void ShutdownIKSolver();
    void SetIKSolverDefault();
    void SetIKSolverProned();
    Sniper2_AimingState GetNewAimingState() const;
    bool StartTransitionMove(const Asura_Blueprint *, const Sniper2_Actor_AnimStateData *, float, Sniper2_MovementSpeed, bool);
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























// vtable: 0x01A0B694

class Sniper2_AnimState_Controller {

public:
    virtual ~Sniper2_AnimState_Controller(); // vtable +0x00
    virtual bool Pack(Asura_BitPacker &) const; // vtable +0x04
    virtual void Unpack(Asura_BitUnpacker &); // vtable +0x08
    virtual bool IsGroup() const = 0; // vtable +0x0C
    // match: 0x0175E950
    // Sniper2_AnimState_Controller::SetBlendToPreviousController
    void SetBlendToPreviousController(Sniper2_AnimState_Blend *pxBlend) { m_pxBlendToPreviousController = pxBlend; }
    // match: 0x0175E9A0
    // Sniper2_AnimState_Controller::SetBlendToNextController
    void SetBlendToNextController(Sniper2_AnimState_Blend *pxBlend) { m_pxBlendToNextController = pxBlend; }
    // match: 0x0175EB80
    // Sniper2_AnimState_Controller::GetBlendToPreviousController
    const Sniper2_AnimState_Blend *GetBlendToPreviousController() const { return m_pxBlendToPreviousController; }
    // match: 0x0175EBC0
    // Sniper2_AnimState_Controller::GetBlendToNextController
    const Sniper2_AnimState_Blend *GetBlendToNextController() const { return m_pxBlendToNextController; }
protected:
    Sniper2_AnimState_Controller();
    void StoreController(const Asura_AnimationController *);
    unsigned int GetControllerFlags() const;
    virtual unsigned int GetSubclassFlagBits() const = 0; // vtable +0x10
    /* 0x0004 */ unsigned int m_uPriority;
    /* 0x0008 */ Sniper2_AnimState_Blend *m_pxBlendToPreviousController;
    /* 0x000C */ Sniper2_AnimState_Blend *m_pxBlendToNextController;
private:
    /* 0x0010 */ unsigned int m_uBaseFlags;
    /* 0x0014 */ unsigned int m_uSubclassFlags;
};



// vtable: 0x01A0B6AC

class Sniper2_AnimState_ControllerAnimation : public Sniper2_AnimState_Controller {

public:
    Sniper2_AnimState_ControllerAnimation();
    // match: 0x0175DE00
    // Sniper2_AnimState_ControllerAnimation::~Sniper2_AnimState_ControllerAnimation
    virtual ~Sniper2_AnimState_ControllerAnimation() { }
    void StoreAnimation(const Asura_AnimationController_Animation *);
    void CreateAnimation(Asura_Animation *, Asura_AnimationBlend *, Asura_AnimationController_Group *) const;
    virtual bool Pack(Asura_BitPacker &) const;
    virtual void Unpack(Asura_BitUnpacker &);
    // match: 0x0175DD10
    // Sniper2_AnimState_ControllerAnimation::IsGroup
    virtual bool IsGroup() const { return false; }
protected:
    // match: 0x0175DD50
    // Sniper2_AnimState_ControllerAnimation::GetSubclassFlagBits
    virtual unsigned int GetSubclassFlagBits() const { return 13u; }
    /* 0x0018 */ unsigned int m_uAnimHash;
    /* 0x001C */ float m_fDuration;
    /* 0x0020 */ float m_fParametricStartTime;
    /* 0x0024 */ float m_fParametricEndTime;
    /* 0x0028 */ float m_fParametricTimer;
    /* 0x002C */ bool m_bPlaying;
    /* 0x002D */ bool m_bPaused;
    /* 0x002E */ bool m_bFinished;
    typedef Sniper2_AnimState_Controller PARENT;
};




// vtable: 0x01A0B6C4

class Sniper2_AnimState_ControllerGroup : public Sniper2_AnimState_Controller {

public:
    Sniper2_AnimState_ControllerGroup();
    virtual ~Sniper2_AnimState_ControllerGroup();
    void StoreGroup(const Asura_AnimationController_Group *, const Asura_Animation *);
    void CreateGroup(Asura_Animation *, Asura_AnimationBlend *, Asura_AnimationController_Group *, Asura_AnimationController_Group *) const;
    virtual bool Pack(Asura_BitPacker &) const;
    virtual void Unpack(Asura_BitUnpacker &);
    // match: 0x0175E490
    // Sniper2_AnimState_ControllerGroup::IsGroup
    virtual bool IsGroup() const { return true; }
protected:
    // match: 0x0175E4D0
    // Sniper2_AnimState_ControllerGroup::GetSubclassFlagBits
    virtual unsigned int GetSubclassFlagBits() const { return 3u; }
    /* 0x0018 */ unsigned int m_uNumChildControllers;
    /* 0x001C */ Sniper2_AnimState_Controller *m_pxFirstChildController;
    typedef Sniper2_AnimState_Controller PARENT;
};


class Sniper2_AnimState_Blend {
public:
    Sniper2_AnimState_Blend();
    // match: 0x0175D970
    // Sniper2_AnimState_Blend::~Sniper2_AnimState_Blend
    ~Sniper2_AnimState_Blend() { }
    void StoreBlend(const Asura_AnimationBlend *);
    Asura_AnimationBlend *CreateBlend() const;
    void Pack(Asura_BitPacker &) const;
    void Unpack(Asura_BitUnpacker &);
protected:
    /* 0x0000 */ float m_fWeight;
    /* 0x0004 */ bool m_bSyncToNext;
    /* 0x0005 */ bool m_bDeltasUseBlends;
    /* 0x0006 */ bool m_bSlerpVelocity;
    /* 0x0008 */ Sniper2_AnimState_Controller *m_pxPreviousController;
    /* 0x000C */ Sniper2_AnimState_Controller *m_pxNextController;
    friend class Sniper2_AnimState_Controller;
    friend class Sniper2_AnimState_ControllerGroup;
};






class Sniper2_Vertebrate_AnimationStatus {
public:
    Sniper2_Vertebrate_AnimationStatus();
    ~Sniper2_Vertebrate_AnimationStatus();
    void StoreStatus(const Sniper2_Vertebrate_AnimationHandler *);
    void RecreateStatus(Sniper2_Vertebrate_AnimationHandler *) const;
    bool Pack(Asura_BitPacker &) const;
    void Unpack(Asura_BitUnpacker &);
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




// (overloads in declaration order), each on its line where the lines before it allow, else with
// its line in a comment; the PDB does not tell a body written in the class from an inline
// definition after it. Member templates, free functions and the functions of classes without a
// complete type are written at their lines, qualified. A template's definition is written as one
// of its instances.
