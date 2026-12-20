#pragma once

#include "Core/Maths/Asura_Interpolator.h"

class Asura_AnimationController;
class Asura_AnimationController_Group;

// pdbx: 0x61E8, 32 bytes, vtable 0x0191FF68
class Asura_AnimationBlend {
public:
    Asura_AnimationBlend(const float fWeight, const bool bSyncToNext);
    Asura_AnimationBlend(const float fWeight);
private:
    Asura_AnimationBlend(const Asura_AnimationBlend &);
public:
    virtual ~Asura_AnimationBlend(); // vtable +0x00
    virtual void Update(const float fTimeStep, Asura_AnimationController &xPreviousController); // vtable +0x04
    virtual void PreDestructionShutdown(); // vtable +0x08
    virtual bool IsTween() const; // vtable +0x0C
    // match: 0x00BA7880
    void SetNextController(Asura_AnimationController *pxNextController) { m_pxNextController = pxNextController; }
    // match: 0x00BA78D0
    Asura_AnimationController *GetNextController() const { return m_pxNextController; }
    // match: 0x00BA7910
    void SetPreviousController(Asura_AnimationController *pxPreviousController) { m_pxPreviousController = pxPreviousController; }
    // match: 0x00BA7960
    Asura_AnimationController *GetPreviousController() const { return m_pxPreviousController; }
    void SetWeight(const float fWeight);
    float GetBlendWeight() const;
    float GetWeight() const;
    void SetDeltasUseBlends(const bool bSet);
    bool GetDeltasUseBlends() const;
    void SetSlerpVelocity(const bool bSet);
    // match: 0x00BB6490
    bool GetSlerpVelocity() const { return static_cast<bool>(m_bSlerpVelocity); }
    bool GetSyncToNext() const;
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

// pdbx: 0x69FC, 48 bytes, vtable 0x01920030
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
    void SetPlayOnStateIn(bool bSet);
    // match: 0x014DEBD0
    float GetTweenInDuration() const { return m_fTweenInDuration; }
    // match: 0x014DEC10
    float GetTweenOutDuration() const { return m_fTweenOutDuration; }
    bool GetPlayOnStateIn() const;
    bool IsTweeningIn(bool bOrIsAboutTo) const;
    bool IsTweeningOut(bool bOrIsAboutTo) const;
    Asura_Interpolate::CURVE_TYPE GetTweenInCurveType() const;
    void SetTweenInCurveType(Asura_Interpolate::CURVE_TYPE eType);
    Asura_Interpolate::CURVE_TYPE GetTweenOutCurveType() const;
    void SetTweenOutCurveType(Asura_Interpolate::CURVE_TYPE eType);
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
    virtual bool IsTween() const;
    bool ChangeState(Asura_AnimationBlend_Tween::State eNewState);
    virtual bool BeginNewState(Asura_AnimationBlend_Tween::State eNewState, Asura_AnimationController &xPreviousController); // vtable +0x1C
    void SendDestroyFromTweenMessage();
private:
    Asura_AnimationBlend_Tween &operator=(const Asura_AnimationBlend_Tween &);
};

// pdbx: 0x6A11, 52 bytes, vtable 0x01920348
class Asura_AnimationBlend_TweenOut : public Asura_AnimationBlend {
public:
    Asura_AnimationBlend_TweenOut(const float fDuration);
private:
    Asura_AnimationBlend_TweenOut();
    Asura_AnimationBlend_TweenOut(const Asura_AnimationBlend_TweenOut &);
public:
    virtual void Update(const float fTimeStep, Asura_AnimationController &xPreviousController);
    void SetTweenOutImmediately();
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

// guess: Asura_AnimationBlend_AnimatedTween: out-of-line functions in Asura_AnimationBlend.cpp (6)
// pdbx: 0x6A3E, 48 bytes, vtable 0x01920170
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

// pdbx: 0x6A2D, 52 bytes, vtable 0x01920364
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
    void StartTweenOut();
protected:
    virtual void UpdateWeightFromTween(float fTweenParameter);
    virtual bool BeginNewState(Asura_AnimationBlend_Tween::State eNewState, Asura_AnimationController &xPreviousController);
private:
    Asura_AnimationBlend_Secondary &operator=(const Asura_AnimationBlend_AnimatedTween &);
    /* 0x0030 */ float m_fSecondaryWeight;
};
