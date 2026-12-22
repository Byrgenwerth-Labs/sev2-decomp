#pragma once

#include "Animation/Asura_AnimationBlend.h"

class Asura_AnimationController;
class Asura_AnimationController_Group;
// vtable: 0x019D5CD0
class Sniper2_AnimationBlend_TweenInUseGroup : public Asura_AnimationBlend_AnimatedTween {
public:
    Sniper2_AnimationBlend_TweenInUseGroup(const float fTweenInDuration, const bool bSyncToNext, const bool bAnimatedTweenIn, const bool bAnimatedTweenOut, const bool bSecondaryBlend);
    Sniper2_AnimationBlend_TweenInUseGroup(const float fTweenInDuration, const float fTweenOutDuration, const bool bSyncToNext, const bool bAnimatedTweenIn, const bool bAnimatedTweenOut, const bool bSecondaryBlend);
    // match: 0x01757560
    void SetUseAnimatedTweenIn(bool bAnimated) { m_bAnimatedTweenIn = bAnimated; }
    // match: 0x017575B0
    void SetUseAnimatedTweenOut(bool bAnimated) { m_bAnimatedTweenOut = bAnimated; }
    virtual void Update(const float fTimeStep, Asura_AnimationController &xPreviousController);
    virtual Asura_AnimationBlend *Duplicate() const;
    virtual void PrintDebugInfo(unsigned int &uRow, unsigned int &uCol, float &fAlpha, const Asura_AnimationController_Group *pxParentGroup, const char *szFilename) const;
protected:
    virtual bool BeginNewState(Asura_AnimationBlend_Tween::State eNewState, Asura_AnimationController &xPreviousController);
    /* 0x0030 */ bool m_bAnimatedTweenIn;
    /* 0x0031 */ bool m_bAnimatedTweenOut;
    /* 0x0032 */ bool m_bSecondaryBlend;
    /* 0x0033 */ bool m_bSkipOnStateInMessages;
public:
    typedef Asura_AnimationBlend_AnimatedTween PARENT;
};
