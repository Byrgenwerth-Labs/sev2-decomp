#pragma once

#include "Core/Maths/Asura_Interpolator.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_Animation_BoundsData.h"
class Asura_AnimationController;
class Asura_AnimationController_Group;

































// vtable: 0x0191FF68
class Asura_AnimationBlend {
private:
    Asura_AnimationBlend(const Asura_AnimationBlend &);
public:
    // match: 0x00BA4390
    Asura_AnimationBlend(const float fWeight, const bool bSyncToNext) : m_pxNextController(NULL), m_pxPreviousController(NULL), m_fBlendWeight(fWeight), m_fLODWeight(1.0f), m_fLODScaledDistanceFar(LargeFloat), m_fInvLODScaledDistanceRange(LargeFloat), m_uBlendFlags(0) { m_bSyncToNext = bSyncToNext; }
    // match: 0x00BA4020
    Asura_AnimationBlend(const float fWeight) : m_pxNextController(NULL), m_pxPreviousController(NULL), m_fBlendWeight(fWeight), m_fLODWeight(1.0f), m_fLODScaledDistanceFar(LargeFloat), m_fInvLODScaledDistanceRange(LargeFloat), m_uBlendFlags(0) {}
    virtual ~Asura_AnimationBlend(); // vtable +0x00
    virtual void Update(const float fTimeStep, Asura_AnimationController &xPreviousController); // vtable +0x04
    // match: 0x00BA35F0
    virtual void PreDestructionShutdown() {} // vtable +0x08
    // match: 0x00BA3630
    virtual bool IsTween() const { return false; } // vtable +0x0C
    // match: 0x00BA7880
    void SetNextController(Asura_AnimationController *pxNextController) { m_pxNextController = pxNextController; }
    // match: 0x00BA78D0
    Asura_AnimationController *GetNextController() const { return m_pxNextController; }
    // match: 0x00BA7910
    void SetPreviousController(Asura_AnimationController *pxPreviousController) { m_pxPreviousController = pxPreviousController; }
    // match: 0x00BA7960
    Asura_AnimationController *GetPreviousController() const { return m_pxPreviousController; }
    void SetWeight(const float fWeight);
    // match: 0x014D8D40
    float GetBlendWeight() const { return m_fBlendWeight; }
    // match: 0x00BA3D90
    float GetWeight() const { return m_fBlendWeight * m_fLODWeight; }
    // match: 0x014D8D80
    void SetDeltasUseBlends(const bool bSet) { m_bDeltasUseBlends = bSet; }
    // match: 0x00BA4230
    bool GetDeltasUseBlends() const { return m_bDeltasUseBlends; }
    // match: 0x0159BB10
    void SetSlerpVelocity(const bool bSet) { m_bSlerpVelocity = bSet; }
    // match: 0x00BB6490
    bool GetSlerpVelocity() const { return static_cast<bool>(m_bSlerpVelocity); }
    // match: 0x0175F1A0
    bool GetSyncToNext() const { return static_cast<bool>(m_bSyncToNext); }
    void SetLODRange(float fFOVScaledDistNear, float fFOVScaledDistFar);
    virtual Asura_AnimationBlend *Duplicate() const; // vtable +0x10
    virtual void PrintDebugInfo(unsigned int &uRow, unsigned int &uCol, float &fAlpha, const Asura_AnimationController_Group *pxParentGroup, const char *szFilename) const; // vtable +0x14
    bool IsAdditiveBlend(const Asura_AnimationController_Group *pxParentGroup) const;
    Asura_AnimationController *DelinkNextController();
protected:
    /* 0x0004 */ Asura_AnimationController *m_pxNextController;
    /* 0x0008 */ Asura_AnimationController *m_pxPreviousController;
    /* 0x000C */ float m_fBlendWeight;
    /* 0x0010 */ float m_fLODWeight;
    /* 0x0014 */ float m_fLODScaledDistanceFar;
    /* 0x0018 */ float m_fInvLODScaledDistanceRange;
    union {
        /* 0x001C */ unsigned int m_uBlendFlags;
        struct {
            /* 0x001C:0 */ unsigned int m_bSyncToNext : 1;
            /* 0x001C:1 */ unsigned int m_bDeltasUseBlends : 1;
            /* 0x001C:2 */ unsigned int m_bSlerpVelocity : 1;
        };
    };
private:
    Asura_AnimationBlend &operator=(const Asura_AnimationBlend &);
};































// vtable: 0x01920030
class Asura_AnimationBlend_Tween : public Asura_AnimationBlend {
public:
    enum State {
        STATE_OUT = 0,
        STATE_TWEEN_IN = 1,
        STATE_IN = 2,
        STATE_TWEEN_OUT = 3,
        MAX_STATES = 4,
    };
    Asura_AnimationBlend_Tween(const float fTweenInDuration, const bool bSyncToNext);
    Asura_AnimationBlend_Tween(const float fTweenInDuration, const float fTweenOutDuration, const bool bSyncToNext);
private:
    Asura_AnimationBlend_Tween();
    Asura_AnimationBlend_Tween(const Asura_AnimationBlend_Tween &);
public:
    virtual void Update(const float fTimeStep, Asura_AnimationController &xPreviousController);
    virtual void PreDestructionShutdown();
    virtual Asura_AnimationBlend *Duplicate() const;
    virtual void PrintDebugInfo(unsigned int &uRow, unsigned int &uCol, float &fAlpha, const Asura_AnimationController_Group *pxParentGroup, const char *szFilename) const;
    void ChangeTweenDuration(const float fTweenInDuration, const float fTweenOutDuration);
    void SetPauseOnStateIn(bool);


    // match: 0x00E4C140
    void SetPlayOnStateIn(bool bSet) { m_bPlayOnStateIn = bSet; }
    // match: 0x014DEBD0
    float GetTweenInDuration() const { return m_fTweenInDuration; }
    // match: 0x014DEC10
    float GetTweenOutDuration() const { return m_fTweenOutDuration; }
    bool GetPlayOnStateIn() const;
    bool IsTweeningIn(bool bOrIsAboutTo) const;
    bool IsTweeningOut(bool bOrIsAboutTo) const;
    Asura_Interpolate::CURVE_TYPE GetTweenInCurveType() const;
    // match: 0x00E4C1A0
    void SetTweenInCurveType(Asura_Interpolate::CURVE_TYPE eType) { m_eTweenInCurveType = eType; }
    Asura_Interpolate::CURVE_TYPE GetTweenOutCurveType() const;
    // match: 0x00E4C200
    void SetTweenOutCurveType(Asura_Interpolate::CURVE_TYPE eType) { m_eTweenOutCurveType = eType; }






















protected:
    union {
        /* 0x0020 */ unsigned int m_uTweenFlags;
        struct {
            /* 0x0020:0 */ unsigned int m_eState : 8;
            /* 0x0020:8 */ unsigned int m_eNewState : 8;
            /* 0x0020:16 */ unsigned int m_eTweenInCurveType : 2;
            /* 0x0020:18 */ unsigned int m_eTweenOutCurveType : 2;
            /* 0x0020:20 */ unsigned int m_bHasNewState : 1;
            /* 0x0020:21 */ unsigned int m_bPauseOnStateIn : 1;
            /* 0x0020:22 */ unsigned int m_bPlayOnStateIn : 1;
        };
    };
    /* 0x0024 */ float m_fTimer;
    /* 0x0028 */ float m_fTweenInDuration;
    /* 0x002C */ float m_fTweenOutDuration;
    virtual void UpdateWeightFromTween(float fTweenParameter); // vtable +0x18
    // match: 0x00BA4470
    virtual bool IsTween() const { return true; }
    bool ChangeState(Asura_AnimationBlend_Tween::State eNewState);
    virtual bool BeginNewState(Asura_AnimationBlend_Tween::State eNewState, Asura_AnimationController &xPreviousController); // vtable +0x1C
    void SendDestroyFromTweenMessage();
private:
    Asura_AnimationBlend_Tween &operator=(const Asura_AnimationBlend_Tween &);
};








































































// vtable: 0x01920348
class Asura_AnimationBlend_TweenOut : public Asura_AnimationBlend {
private:
    Asura_AnimationBlend_TweenOut();
    Asura_AnimationBlend_TweenOut(const Asura_AnimationBlend_TweenOut &);
public:
    // match: 0x00BA6860
    Asura_AnimationBlend_TweenOut(const float fDuration)
        : Asura_AnimationBlend(1.0f), m_fTimer(0.0f), m_fDuration(fDuration), m_fInitialWeight(-1.0f), m_bTweenOutImmediate(false), m_eCurveType(Asura_Interpolate::CURVE_NONE)
    {
    }

    virtual void Update(const float fTimeStep, Asura_AnimationController &xPreviousController);


    // match: 0x00E4B3E0
    void SetTweenOutImmediately() { m_bTweenOutImmediate = true; }
    virtual Asura_AnimationBlend *Duplicate() const;
    virtual void PrintDebugInfo(unsigned int &uRow, unsigned int &uCol, float &fAlpha, const Asura_AnimationController_Group *pxParentGroup, const char *szFilename) const;
    Asura_Interpolate::CURVE_TYPE GetCurveType() const;
    void SetCurveType(Asura_Interpolate::CURVE_TYPE);
protected:
    /* 0x0020 */ float m_fTimer;
    /* 0x0024 */ float m_fDuration;
    /* 0x0028 */ float m_fInitialWeight;
    /* 0x002C */ bool m_bTweenOutImmediate;
    /* 0x0030 */ Asura_Interpolate::CURVE_TYPE m_eCurveType;
private:
    Asura_AnimationBlend_TweenOut &operator=(const Asura_AnimationBlend_TweenOut &);
};









// vtable: 0x01920170
class Asura_AnimationBlend_AnimatedTween : public Asura_AnimationBlend_Tween {
public:
    Asura_AnimationBlend_AnimatedTween(const float fTweenInDuration, const bool bSyncToNext);
    Asura_AnimationBlend_AnimatedTween(const float fTweenInDuration, const float fTweenOutDuration, const bool bSyncToNext);
private:
    Asura_AnimationBlend_AnimatedTween();
    Asura_AnimationBlend_AnimatedTween(const Asura_AnimationBlend_AnimatedTween &);
public:
    virtual void Update(const float fTimeStep, Asura_AnimationController &xPreviousController);
    virtual Asura_AnimationBlend *Duplicate() const;
    virtual void PrintDebugInfo(unsigned int &uRow, unsigned int &uCol, float &fAlpha, const Asura_AnimationController_Group *pxParentGroup, const char *szFilename) const;
protected:
    virtual bool BeginNewState(Asura_AnimationBlend_Tween::State eNewState, Asura_AnimationController &xPreviousController);
private:
    Asura_AnimationBlend_AnimatedTween &operator=(const Asura_AnimationBlend_AnimatedTween &);
};








// vtable: 0x01920364
class Asura_AnimationBlend_Secondary : public Asura_AnimationBlend_AnimatedTween {
public:
    typedef Asura_AnimationBlend_AnimatedTween PARENT;
    Asura_AnimationBlend_Secondary(const float fWeight, const float fTweenInDuration, const float fTweenOutDuration);
private:
    Asura_AnimationBlend_Secondary();
    Asura_AnimationBlend_Secondary(const Asura_AnimationBlend_AnimatedTween &);
public:
    virtual Asura_AnimationBlend *Duplicate() const;
    virtual void PrintDebugInfo(unsigned int &uRow, unsigned int &uCol, float &fAlpha, const Asura_AnimationController_Group *pxParentGroup, const char *szFilename) const;



    // match: 0x00D31FF0
    void StartTweenOut() { ChangeState(STATE_TWEEN_OUT); }
protected:
    virtual void UpdateWeightFromTween(float fTweenParameter);
    virtual bool BeginNewState(Asura_AnimationBlend_Tween::State eNewState, Asura_AnimationController &xPreviousController);
private:
    Asura_AnimationBlend_Secondary &operator=(const Asura_AnimationBlend_AnimatedTween &);
    /* 0x0030 */ float m_fSecondaryWeight;
};
