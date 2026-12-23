#pragma once

#include "Animation/Asura_AnimationController.h"
#include "Animation/Asura_AnimationBlend.h"
class Asura_Animation;
class Asura_AnimationController_Group;

class Asura_AnimationFromPose_RootPosAndOriFunctor;
class Asura_Bounding_Box;
class Asura_Cached_KeyFrame;
template <typename T> class Asura_Collection_Vector;
class Asura_Hierarchy_Anim;
class Asura_Hierarchy_Bone_RestFrame;
class Asura_Hierarchy_Skin;
class Asura_Hierarchy_Tween;
class Asura_Quat;
class Asura_Vector_3;

#define AACA_FLAG_LOOPED 0x10000 // guess: name from the assert string; value from the target's test

























































// vtable: 0x019209C0
// pdbx: 0x6A6E, 96 bytes
class Asura_AnimationController_Animation : public Asura_AnimationController {

public:
    Asura_AnimationController_Animation(const unsigned int uControllerHash, const unsigned int uInitialFlags, const unsigned int uPriority, const unsigned int uAnimationHash);
private:
    Asura_AnimationController_Animation();
    Asura_AnimationController_Animation(const Asura_AnimationController_Animation &);
public:
    virtual ~Asura_AnimationController_Animation();
    // match: 0x00BAEE20
    bool Play() { return ChangeState(PLAYING); }
    // match: 0x00BAEE80
    bool Pause() { return ChangeState(PAUSED); }
    // match: 0x00BAEEE0
    bool Stop() { return ChangeState(FINISHED); }
    void PlaySoundsForLastFrame() const;
    bool GetPositionOfFlagStart(int iFlag, float &fParametricPosition) const;
    bool GetPositionOfFlagEnd(int iFlag, float &fParametricPosition) const;
    virtual int GetFlagsForLastFrame() const;
    virtual unsigned int TweenBoneData(const Asura_Hierarchy_Skin &xSkin, const unsigned int uFirstBone, const unsigned int uLODLastBone, const unsigned int uRealLastBone, const float fWeight, const bool bDeltasUseBlends, Asura_AnimationController_Group *pxParentGroup);
    virtual unsigned int TweenBoundingBox(Asura_Bounding_Box &xBB);
    virtual unsigned int TweenVelocity(const Asura_Hierarchy_Skin &xSkin, const float fWeight, const bool bDeltasUseBlends, const bool bSlerpVelocity, Asura_AnimationController_Group *pxParentGroup);
    virtual bool HandleMessage(const unsigned int uType, void *pvUserData);
    virtual void UpdateTimers(const float fTimeStep, bool bIgnoreTimerFrameStamp);


















    // match: 0x00BA9E10
    virtual bool AreAllBonesUsingDeltas() const { return m_bIsDeltaAnimation; }
    // match: 0x00BA9E60
    virtual bool IsUsingSubsetOfBones() const { return (m_uControllerFlags & 0x80000) != 0; }
    // match: 0x00BA9EB0
    virtual bool IsFinished() const { return m_eCurrentState == FINISHED; }
    // match: 0x00BA9F00
    virtual bool IsReadyForDestruction() const { return m_bReadyForDestruction; }
    // match: 0x00BA9F50
    virtual float GetTimeUntilFinished() const { return m_fTimeUntilFinished; }
    // match: 0x00B73CA0
    bool IsPlaying() const { return m_eCurrentState == PLAYING; }
    // match: 0x00BAEF40
    bool IsPaused() const { return m_eCurrentState == PAUSED; }
    // match: 0x00BAEF90
    bool IsFinishing() const { return m_eNewState == FINISHED; }
    bool IsTweening() const;
    // match: 0x00BB1570
    bool GetCanPlaySounds() const { return m_bCanPlaySounds; }
    // match: 0x00E4B420
    void SetLooped(const bool bLooped) { if (bLooped) { m_uControllerFlags |= 0x10000; } else { m_uControllerFlags &= ~0x10000; } }
    // match: 0x00BAFB20
    bool IsLooped() const { return (m_uControllerFlags & 0x10000) != 0; }
    // match: 0x017C3000
    void SetMirrored(const bool bMirrored) { if (bMirrored) { m_uControllerFlags |= 0x40000; } else { m_uControllerFlags &= ~0x40000; } }
    // match: 0x00BB0340
    bool IsMirrored() const { return (m_uControllerFlags & 0x40000) != 0; }
    // match: 0x017C3D20
    void SetReversed(const bool bReversed) { if (bReversed) { m_uControllerFlags |= 0x20000; } else { m_uControllerFlags &= ~0x20000; } }
    // match: 0x00BB0510
    bool IsReversed() const { return (m_uControllerFlags & 0x20000) != 0; }
    void SetTimeDelay(const float fTimeDelay);
    void SetDuration(const float fDuration);
    void SetDurationFromSpeed(const Asura_Hierarchy_Skin *pxSkin, const float fSpeed);
    void SetParametricStartTime(const float fTime);
    void SetParametricEndTime(const float fTime);
    void SetParametricTimer(const float fTime, bool bPlayToTime);
    // match: 0x0175D4C0
    void SetCanPlaySounds(const bool bAllowSounds) { m_bCanPlaySounds = bAllowSounds; }
    void SetEmptyAnimationAsDelta();
    void SetParametricTargetTime(const float fTime);
    void ClearParametricTargetTime();
    // match: 0x00BB0560
    float GetDuration() const { return m_fDuration; }
    float GetTimeDelay() const;
    // match: 0x0175DF60
    float GetParametricStartTime() const { return m_fParametricStartTime; }
    // match: 0x0116EBC0
    float GetParametricEndTime() const { return m_fParametricEndTime; }
    // match: 0x00BAEFF0
    float GetParametricTimer() const { return m_fParametricTimer; }
    bool GetMovementOffset(Asura_Vector_3 *pxOutputPos) const;
    bool GetMovementOffset(Asura_Vector_3 *pxOutputPos, Asura_Quat *pxOutputQuat) const;
    bool GetVelocity(Asura_Vector_3 *pxOutputVel) const;
    bool GetAngularVelocity(Asura_Vector_3 *pxOutputAxis, float *pfOutputAngle) const;
    // match: 0x00B73CF0
    unsigned int GetAnimationHash() const { return m_uAnimationHash; }
    // match: 0x00BB2BE0
    const Asura_Hierarchy_Anim *GetAnimation() const { return m_pxAnimation; }
    virtual Asura_AnimationController *Duplicate(Asura_Animation *pxDestAnimation) const;
    bool HasLoopedThisFrame() const;
    void InitialiseBoneReferenceTable(const Asura_Hierarchy_Skin *pxSkin);
    virtual void PrintDebugInfo(unsigned int &uRow, unsigned int &uCol, float &fAlpha, const Asura_AnimationController_Group *pxParentGroup, const char *szFilename) const;

    enum State {
        INVALID = 0,
        PAUSED = 1,
        PLAYING = 2,
        FINISHED = 3,
        MAX_STATES = 4,
    };
protected:
    /* 0x0024 */ unsigned int m_uAnimationHash;
    /* 0x0028 */ const Asura_Hierarchy_Anim *m_pxAnimation;
    /* 0x002C */ float m_fDuration;
    /* 0x0030 */ float m_fOneOverDuration;
    /* 0x0034 */ float m_fTimeDelay;
    /* 0x0038 */ float m_fParametricStartTime;
    /* 0x003C */ float m_fParametricEndTime;
    /* 0x0040 */ float m_fParametricTimer;
    /* 0x0044 */ float m_fParametricTargetTime;
    /* 0x0048 */ float m_fAnimPlayed;
    /* 0x004C */ float m_fOldAnimPlayed;
    /* 0x0050 */ float m_fTimeUntilFinished;
    /* 0x0054 */ Asura_Cached_KeyFrame *m_pxCachedKeyFrames;
    /* 0x0058 */ const Asura_Collection_Vector<int> *m_pxBoneReferenceTable;
    bool InitialiseAnimation();
    void UpdateAnimPlayed(bool bUpdateOldAnimPlayed);
    bool ChangeState(const Asura_AnimationController_Animation::State eState);
    bool CalculateBoundingBox(const Asura_Hierarchy_Skin &xSkin, const Asura_Hierarchy_Tween &xTweenStore, Asura_Bounding_Box &xBB) const;
    bool CalculateBoneRelativeData(const Asura_Hierarchy_Skin &xSkin, const unsigned int uBone, Asura_Hierarchy_Bone_RestFrame &xOutput) const;
    float GetAdjustedAnimPlayed() const;
    static bool IntervalIntersects(const float fStart1, const float fEnd1, const float fStart2, const float fEnd2);
private:
    union {
        /* 0x005C */ unsigned int m_uControllerAnimationFlags;
        struct {
            /* 0x005C:0 */ unsigned int m_eCurrentState : 8;
            /* 0x005C:8 */ unsigned int m_eNewState : 8;
            /* 0x005C:16 */ unsigned int m_bUseParametricTargetTime : 1;
            /* 0x005C:17 */ unsigned int m_bIsDeltaAnimation : 1;
            /* 0x005C:18 */ unsigned int m_bWillBeReadyForDestruction : 1;
            /* 0x005C:19 */ unsigned int m_bReadyForDestruction : 1;
            /* 0x005C:20 */ unsigned int m_bCanPlaySounds : 1;
        };
    };
    Asura_AnimationController_Animation &operator=(const Asura_AnimationController_Animation &);
};

// guess: Asura_AnimationController_RuntimeGeneratedAnimation: its out-of-line functions are in asura_animationcontroller_animation.cpp (3)
// vtable: 0x019210F0
// pdbx: 0x6B7D, 100 bytes
class Asura_AnimationController_RuntimeGeneratedAnimation : public Asura_AnimationController_Animation {

public:
    Asura_AnimationController_RuntimeGeneratedAnimation(const unsigned int uControllerHash, const unsigned int uInitialFlags, const unsigned int uPriority);
    virtual ~Asura_AnimationController_RuntimeGeneratedAnimation();
    bool GenerateAnimationFromTweenStore(const Asura_Hierarchy_Tween &xTweenStore, const Asura_Animation &xParentAnim, Asura_Vector_3 &xCompassPosition, Asura_Quat &xCompassOrientation, const Asura_AnimationFromPose_RootPosAndOriFunctor *pxPosAndOriFunctor, const char *szNewAnimName);
private:
    /* 0x0060 */ Asura_Hierarchy_Anim *m_pxInternalAnimation;
    typedef Asura_AnimationController_Animation PARENT;
};
