#pragma once

#include "Animation/Asura_AnimationController.h"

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

// pdbx: 0x6A6E, 96 bytes, vtable 0x019209C0
class Asura_AnimationController_Animation : public Asura_AnimationController {
public:
    enum State {
        INVALID = 0,
        PAUSED = 1,
        PLAYING = 2,
        FINISHED = 3,
        MAX_STATES = 4,
    };
    Asura_AnimationController_Animation(const unsigned int uControllerHash, const unsigned int uInitialFlags, const unsigned int uPriority, const unsigned int uAnimationHash);
private:
    Asura_AnimationController_Animation();
    Asura_AnimationController_Animation(const Asura_AnimationController_Animation &);
public:
    virtual ~Asura_AnimationController_Animation();
    bool Play();
    bool Pause();
    bool Stop();
    void PlaySoundsForLastFrame() const;
    bool GetPositionOfFlagStart(int iFlag, float &fParametricPosition) const;
    bool GetPositionOfFlagEnd(int iFlag, float &fParametricPosition) const;
    virtual int GetFlagsForLastFrame() const;
    virtual unsigned int TweenBoneData(const Asura_Hierarchy_Skin &xSkin, const unsigned int uFirstBone, const unsigned int uLODLastBone, const unsigned int uRealLastBone, const float fWeight, const bool bDeltasUseBlends, Asura_AnimationController_Group *pxParentGroup);
    virtual unsigned int TweenBoundingBox(Asura_Bounding_Box &xBB);
    virtual unsigned int TweenVelocity(const Asura_Hierarchy_Skin &xSkin, const float fWeight, const bool bDeltasUseBlends, const bool bSlerpVelocity, Asura_AnimationController_Group *pxParentGroup);
    virtual bool HandleMessage(const unsigned int uType, void *pvUserData);
    virtual void UpdateTimers(const float fTimeStep, bool bIgnoreTimerFrameStamp);
    virtual bool AreAllBonesUsingDeltas() const;
    virtual bool IsUsingSubsetOfBones() const;
    virtual bool IsFinished() const;
    virtual bool IsReadyForDestruction() const;
    virtual float GetTimeUntilFinished() const;
    bool IsPlaying() const;
    bool IsPaused() const;
    bool IsFinishing() const;
    bool IsTweening() const;
    bool GetCanPlaySounds() const;
    void SetLooped(const bool bLooped);
    bool IsLooped() const;
    void SetMirrored(const bool bMirrored);
    bool IsMirrored() const;
    void SetReversed(const bool bReversed);
    bool IsReversed() const;
    void SetTimeDelay(const float fTimeDelay);
    void SetDuration(const float fDuration);
    void SetDurationFromSpeed(const Asura_Hierarchy_Skin *pxSkin, const float fSpeed);
    void SetParametricStartTime(const float fTime);
    void SetParametricEndTime(const float fTime);
    void SetParametricTimer(const float fTime, bool bPlayToTime);
    void SetCanPlaySounds(const bool bAllowSounds);
    void SetEmptyAnimationAsDelta();
    void SetParametricTargetTime(const float fTime);
    void ClearParametricTargetTime();
    float GetDuration() const;
    float GetTimeDelay() const;
    float GetParametricStartTime() const;
    // match: 0x0116EBC0
    float GetParametricEndTime() const { return m_fParametricEndTime; }
    float GetParametricTimer() const;
    bool GetMovementOffset(Asura_Vector_3 *pxOutputPos) const;
    bool GetMovementOffset(Asura_Vector_3 *pxOutputPos, Asura_Quat *pxOutputQuat) const;
    bool GetVelocity(Asura_Vector_3 *pxOutputVel) const;
    bool GetAngularVelocity(Asura_Vector_3 *pxOutputAxis, float *pfOutputAngle) const;
    unsigned int GetAnimationHash() const;
    const Asura_Hierarchy_Anim *GetAnimation() const;
    virtual Asura_AnimationController *Duplicate(Asura_Animation *pxDestAnimation) const;
    bool HasLoopedThisFrame() const;
    void InitialiseBoneReferenceTable(const Asura_Hierarchy_Skin *pxSkin);
    virtual void PrintDebugInfo(unsigned int &uRow, unsigned int &uCol, float &fAlpha, const Asura_AnimationController_Group *pxParentGroup, const char *szFilename) const;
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
    bool ChangeState(Asura_AnimationController_Animation::State eState);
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

// guess: Asura_AnimationController_RuntimeGeneratedAnimation: out-of-line functions in Asura_AnimationController_Animation.cpp (3)
// pdbx: 0x6B7D, 100 bytes, vtable 0x019210F0
class Asura_AnimationController_RuntimeGeneratedAnimation : public Asura_AnimationController_Animation {
public:
    Asura_AnimationController_RuntimeGeneratedAnimation(const unsigned int uControllerHash, const unsigned int uInitialFlags, const unsigned int uPriority);
    virtual ~Asura_AnimationController_RuntimeGeneratedAnimation();
    bool GenerateAnimationFromTweenStore(const Asura_Hierarchy_Tween &xTweenStore, const Asura_Animation &xParentAnim, Asura_Vector_3 &xCompassPosition, Asura_Quat &xCompassOrientation, const Asura_AnimationFromPose_RootPosAndOriFunctor *pxPosAndOriFunctor, const char *szNewAnimName);
private:
    /* 0x0060 */ Asura_Hierarchy_Anim *m_pxInternalAnimation;
public:
    typedef Asura_AnimationController_Animation PARENT;
};
