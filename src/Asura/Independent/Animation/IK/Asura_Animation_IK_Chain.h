#pragma once

#include "Core/Asura_Maths.h"
#include "Physics/Asura_Physics_EnvironmentCache.h"

class Asura_Animation;
class Asura_Hierarchy_Tween;
class Asura_Hierarchy_Bone_RestFrame;
class Asura_Animation_IK_Link;
// vtable: 0x01922658
class Asura_Animation_IK_Chain {
    Asura_Animation_IK_Chain(const Asura_Animation_IK_Chain &);

public:
    Asura_Animation_IK_Chain(const int *piBoneArray, const int *piTwistBoneArray);
    Asura_Animation_IK_Chain(const unsigned int uNumLinks);
    virtual ~Asura_Animation_IK_Chain();

    void Shutdown();
    void SetBonesArrays(const int *piBoneArray, const int *piTwistBoneArray);
    float GetLength() const;
    float GetExtendLimit() const;
    // match: 0x00BDDC40
    // Asura_Animation_IK_Chain::SetExtendLimit
    void SetExtendLimit(float fExtendLimit) { m_fExtendLimit = fExtendLimit; }
    // match: 0x00BDDC90
    // Asura_Animation_IK_Chain::SetDistanceFadeRange
    void SetDistanceFadeRange(float fStartFade, float fEndFade) { m_fDistanceFadeStart = fStartFade; m_fDistanceFadeEnd = fEndFade; }
    // match: 0x00BDDCF0
    // Asura_Animation_IK_Chain::SetDistanceFadeBaseVerticalFieldOfView
    void SetDistanceFadeBaseVerticalFieldOfView(float fFOV) { m_fDistanceFadeBaseFOV = fFOV; }
    float GetDistanceFadeStart() const;
    float GetDistanceFadeEnd() const;
    float GetDistanceFadeBaseVerticalFieldOfView() const;
    void SetDistanceFade(float fFade);
    // match: 0x00BDDD40
    // Asura_Animation_IK_Chain::SetMoveLimit
    void SetMoveLimit(float fMoveLimit) { m_fMoveLimit = fMoveLimit; }
    // match: 0x00BDDD90
    // Asura_Animation_IK_Chain::SetPosSmoothing
    void SetPosSmoothing(bool bSet) { m_bNoPosSmoothing = !bSet; }
    // match: 0x00BDDE00
    // Asura_Animation_IK_Chain::SetOriSmoothing
    void SetOriSmoothing(bool bSet) { m_bNoOriSmoothing = !bSet; }
    // match: 0x00BDDE70
    // Asura_Animation_IK_Chain::SetPosSmoothingSpeed
    void SetPosSmoothingSpeed(float fPosSmoothingSpeed) { m_fPosSmoothingSpeed = fPosSmoothingSpeed; }
    // match: 0x00BDDEC0
    // Asura_Animation_IK_Chain::SetOriSmoothingSpeed
    void SetOriSmoothingSpeed(float fOriSmoothingSpeed) { m_fOriSmoothingSpeed = fOriSmoothingSpeed; }
    virtual bool GetBoneDataFromAnim(const Asura_Animation &xAnim, const Asura_Hierarchy_Tween &xTween);
    virtual bool PushBoneDataToAnim(const Asura_Animation &xAnim, Asura_Hierarchy_Tween &xTween, const float fWeight);
    const Asura_AVector3 &GetBasePosition() const;
    const Asura_AVector3 &GetEndPosition() const;
    float GetGroundOffset() const;
    // match: 0x00BDA1D0
    // Asura_Animation_IK_Chain::GetNextChain
    Asura_Animation_IK_Chain *GetNextChain() const { return m_pxNextChain; }
    // match: 0x00BD1410
    void SetNextChain(Asura_Animation_IK_Chain *pxChain) { m_pxNextChain = pxChain; }
    void SetTargetLerp(float fLerp, bool bImmediate);
    // match: 0x00BDA7D0
    // Asura_Animation_IK_Chain::SetAnimVeto
    void SetAnimVeto(bool bVeto) { m_bAnimVeto = bVeto; }
    // match: 0x00BCE7D0
    void Enable(bool bImmediate) { SetTargetLerp(1.0f, bImmediate); }
    // match: 0x00BCE830
    void Disable(bool bImmediate) { SetTargetLerp(0.0f, bImmediate); }
    // match: 0x00BCF990
    bool IsActive() { return (!m_bAnimVeto && (m_fTargetLerp * m_fDistanceFade > 0.0f)) || (GetCurrentLerp() > 0.0f); }
    // match: 0x00BCFA50
    float GetCurrentLerp() { UpdateLerpTimer(); return m_fLerp * m_fDistanceFade; }
    float GetTargetLerp() const;
    void SetElbowHintDir(const Asura_AVector3 &vDir);
    // match: 0x00BDDF10
    // Asura_Animation_IK_Chain::SetIsRootBoneMover
    void SetIsRootBoneMover(bool bSet) { m_bRootBoneMover = bSet; }
    // match: 0x00BDB2A0
    // Asura_Animation_IK_Chain::IsRootBoneMover
    bool IsRootBoneMover() const { return m_bRootBoneMover; }
    void SetDoJointConstraints(bool bDo);
    // match: 0x00BDF4D0
    // Asura_Animation_IK_Chain::SetDoCollisionConstraints
    void SetDoCollisionConstraints(bool bSet) { m_bDoCollisionConstraints = bSet; }
    void SetEnvCacheFlagsToIgnore(unsigned short usFlags);
    // match: 0x00BD02B0
    void SetNeedsTargetUpdate() { m_uFrameStamp = 0; }
    virtual void SetAxesFromRestPose(Asura_Hierarchy_Bone_RestFrame *pxRestFrame);
    bool GetTarget(Asura_AVector3 *pvPos, Asura_Quat *pqOri, const bool bWorld);
    void SetMinGroundOffset(const float fMin);
    void SetMaxGroundOffset(const float fMax);
    bool Solve();
    bool SolveChildChains();
    void AddChildChain(Asura_Animation_IK_Chain &xChild);
    void RemoveChildChain(Asura_Animation_IK_Chain &xChild);
    // match: 0x00BDD360
    // Asura_Animation_IK_Chain::SetOwnedBySolver
    void SetOwnedBySolver(bool bOwned) { m_bOwnedBySolver = true; }
    // match: 0x00BDA480
    // Asura_Animation_IK_Chain::IsOwnedBySolver
    bool IsOwnedBySolver() const { return m_bOwnedBySolver; }
    void MoveEverything(const Asura_AVector3 &xPosDelta, const Asura_Quat &xRotQuat, const Asura_AVector3 &xRotCentre);
    // match: 0x00BDF530
    // Asura_Animation_IK_Chain::SetBoneCollisionRadius
    void SetBoneCollisionRadius(const float fSet) { m_fBoneCollisionRadius = fSet; }
    int GetFirstLinkBoneID() const;
    static void AddConsoleVars();

protected:
    virtual bool CalculateTarget() = 0;
    virtual bool SolveInitFunction();
    // match: 0x00BCCDD0
    virtual bool SolveLoopFunction() { return false; }
    virtual bool SolveEndFunction();
    virtual bool CollideNodes();
    virtual bool SolveChain();
    bool SatisfyLinearConstraints();
    bool SatisfyAngularConstraints();
    void UpdateLerpTimer();

    Asura_Physics_EnvironmentCache m_xEnvironmentCache;
    Asura_AVector3 m_xElbowHintDir;
    Asura_AVector3 m_xTargetPosition;
    Asura_AVector3 m_xAnimPosition;
    Asura_Quat m_xTargetOrientationDelta;
    Asura_Quat m_xChainOri;
    Asura_Quat m_xAnimOrientation;
    Asura_Quat m_xAnimInvOrientation;
    unsigned int m_uFrameStamp;
    unsigned int m_uLerpFrameStamp;
    unsigned int m_uNumLinks;
    int m_iAnimFlagsForLastFrame;
    union {
        unsigned int m_uIKChainFlags;
        struct {
            unsigned int m_bRootBoneMover : 1;
            unsigned int m_bDoJointConstraints : 1;
            unsigned int m_bDoCollisionConstraints : 1;
            unsigned int m_bAnimVeto : 1;
            unsigned int m_bTargetOK : 1;
            unsigned int m_bNoPosSmoothing : 1;
            unsigned int m_bNoOriSmoothing : 1;
            unsigned int m_bOwnedBySolver : 1;
        };
    };
    float m_fLength;
    float m_fLerp;
    float m_fTargetLerp;
    float m_fDistanceFade;
    float m_fDistanceFadeStart;
    float m_fDistanceFadeEnd;
    float m_fDistanceFadeBaseFOV;
    float m_fGroundOffset;
    float m_fMinGroundOffset;
    float m_fMaxGroundOffset;
    float m_fExtendLimit;
    float m_fMoveLimit;
    float m_fPosSmoothingSpeed;
    float m_fOriSmoothingSpeed;
    float m_fBoneCollisionRadius;
    Asura_Animation_IK_Link *m_pxFirstLink;
    Asura_Animation_IK_Link *m_pxLastLink;
    Asura_Animation_IK_Chain *m_pxNextChain;
    Asura_Animation_IK_Chain *m_pxFirstChildChain;

private:
    Asura_Animation_IK_Chain &operator=(const Asura_Animation_IK_Chain &);
};
