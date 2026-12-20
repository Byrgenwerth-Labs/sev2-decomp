#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationController.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Camera/Asura_Camera.h"
#include "Debugging/Asura_Logfile.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Rendering/Asura_Viewport.h"

// data: 0x01A2C33C
static const char *s_aszTweenStateString[4] = {
    "STATE_OUT",
    "STATE_TWEEN_IN",
    "STATE_IN",
    "STATE_TWEEN_OUT",
};










































// match: 0x00BA2CE0
bool Asura_AnimationBlend_Tween::ChangeState(Asura_AnimationBlend_Tween::State eNewState)
{
    m_bHasNewState = true;
    m_eNewState = eNewState;
    return true;
}











// match: 0x00BA2D60
bool Asura_AnimationBlend_Tween::BeginNewState(Asura_AnimationBlend_Tween::State eNewState, Asura_AnimationController &xPreviousController)
{
    switch (eNewState) {
    case STATE_OUT: {
        m_pxNextController->HandleMessage(3, NULL);
        return true;
    }

    case STATE_TWEEN_IN: {
        m_pxNextController->HandleMessage(1, NULL);
        return true;
    }

    case STATE_IN: {
        if (m_bPauseOnStateIn) {
            m_pxNextController->HandleMessage(1, NULL);
        } else if (m_bSyncToNext || m_bPlayOnStateIn) {
            m_pxNextController->HandleMessage(0, NULL);
        }
        if (!m_pxNextController->IsUsingSubsetOfBones()) {
            SendDestroyFromTweenMessage();
        }
        return true;
    }

    case STATE_TWEEN_OUT: {
        return true;
    }

    default: {













        ASURA_ASSERT(false, "Unexpected state for tween.");
        return false;
    }
    }
}



// match: 0x00BA2F80
void Asura_AnimationBlend_Tween::SendDestroyFromTweenMessage()
{
    unsigned int uParentHash = m_pxNextController->GetParentControllerHash();
    Asura_Animation *pxAsuraAnimation = m_pxNextController->GetAsuraAnimation();
    Asura_AnimationController_Group *pxParentGroup = (pxAsuraAnimation != NULL) ? ((uParentHash == 0x3580E2) ? &pxAsuraAnimation->GetRootControllerGroup() : pxAsuraAnimation->GetControllerGroupFromHash(uParentHash)) : NULL;




    ASURA_ASSERT(pxParentGroup, "No Parent Group!?!?!");
    if (pxParentGroup != NULL) {
        pxParentGroup->HandleMessage(4, m_pxNextController);
    }
}









// match: 0x00BA3270
bool Asura_AnimationBlend_AnimatedTween::BeginNewState(Asura_AnimationBlend_Tween::State eNewState, Asura_AnimationController &xPreviousController)
{
    switch (eNewState) {
    case STATE_OUT: {
        m_pxNextController->HandleMessage(3, NULL);
        return true;
    }

    case STATE_TWEEN_IN: {
        m_pxNextController->HandleMessage(0, NULL);
        return true;
    }

    case STATE_IN: {
        if (m_bPauseOnStateIn) {
            m_pxNextController->HandleMessage(1, NULL);
        } else if (m_bSyncToNext || m_bPlayOnStateIn) {
            m_pxNextController->HandleMessage(0, NULL);
        }
        if (!m_pxNextController->IsUsingSubsetOfBones()) {
            SendDestroyFromTweenMessage();
        }
        return true;
    }

    case STATE_TWEEN_OUT: {
        return true;
    }

    default: {












        ASURA_ASSERT(false, "Unexpected state for tween.");
        return false;
    }
    }
}














// match: 0x00BA3490
Asura_AnimationBlend::~Asura_AnimationBlend()
{
    Asura_AnimationController *pxController = m_pxNextController;
    while (pxController != NULL) {
        Asura_AnimationBlend *pxBlend = pxController->DelinkNextBlend();
        delete pxController;
        pxController = NULL;
        if (pxBlend != NULL) {
            pxController = pxBlend->DelinkNextController();
            delete pxBlend;
        }
    }
}












// match: 0x00BA36E0
void Asura_AnimationBlend::Update(const float fTimeStep, Asura_AnimationController &xPreviousController)
{
    if (m_bSyncToNext) {
        Asura_AnimationMessage_SyncTimerTo xSyncTimerTo;
        xSyncTimerTo.m_fTimeStep = fTimeStep;
        xSyncTimerTo.m_uToAnimationHash = xPreviousController.GetControllerHash();
        m_pxNextController->HandleMessage(5, &xSyncTimerTo);
    }

    float fDist = (xPreviousController.GetAsuraAnimation()->GetPosition() - *Asura_Camera::GetPosition()).Magnitude();
    fDist *= Asura_Camera::GetVerticalFieldOfView();
    m_fLODWeight = Asura_Maths::ClampToRange((m_fLODScaledDistanceFar - fDist) * m_fInvLODScaledDistanceRange, 0.0f, 1.0f);
}






// match: 0x00BA3A40
void Asura_AnimationBlend::SetLODRange(float fFOVScaledDistNear, float fFOVScaledDistFar)
{
    m_fLODScaledDistanceFar = fFOVScaledDistFar;
    const float fRange = fFOVScaledDistFar - fFOVScaledDistNear;
    m_fInvLODScaledDistanceRange = (fRange > 0.0f) ? (1.0f / fRange) : LargeFloat;
}












// match: 0x00BA3AF0
void Asura_AnimationBlend::PrintDebugInfo(unsigned int &uRow, unsigned int &uCol, float &fAlpha, const Asura_AnimationController_Group *pxParentGroup, const char *szFilename) const
{
    Asura_Primitive_Render::SetRenderParams(0.0f, 0xA9FE0D4F, false);
    const bool bBlend = !IsAdditiveBlend(pxParentGroup);
    const char *szType = bBlend ? "Blend" : "Add";
    if (szFilename == NULL) {
        if (bBlend) {
            fAlpha = GetWeight();
        }
        Asura_Vector_2 xRenderPos((uCol - 2) * Asura_Primitive_Render::GetDebugFontWidth(), (uRow++) * Asura_Primitive_Render::GetDebugFontHeight());
        xRenderPos.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();
        Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos, 0xFFF3D50D, "> %s, Weight = %1.2f", szType, Asura_Maths::FtoD(GetWeight()));
    } else {
        for (unsigned int uItr = 0; uItr < uCol; ++uItr) {
            __Asura_LogfileOutput(szFilename, " ");
        }
        __Asura_LogfileOutput(szFilename, "> %s, Weight = %1.2f\n", szType, Asura_Maths::FtoD(GetWeight()));
    }
}
















// match: 0x00BA3E20
void Asura_AnimationBlend::SetWeight(const float fWeight)
{
    ASURA_ASSERTF(((fWeight >= 0.0f) && (fWeight <= 1.0001f)), "Bad weight (%f) specified for blend.", Asura_Maths::FtoD(fWeight));
    m_fBlendWeight = fWeight;
}
// match: 0x00BA3F20
Asura_AnimationBlend *Asura_AnimationBlend::Duplicate() const
{
    Asura_AnimationBlend *pxNewBlend = new Asura_AnimationBlend(m_fBlendWeight);
    pxNewBlend->m_fLODWeight = m_fLODWeight;
    pxNewBlend->m_fLODScaledDistanceFar = m_fLODScaledDistanceFar;
    pxNewBlend->m_fInvLODScaledDistanceRange = m_fInvLODScaledDistanceRange;
    pxNewBlend->m_uBlendFlags = m_uBlendFlags;
    return pxNewBlend;
}
// match: 0x00BA40E0
Asura_AnimationController *Asura_AnimationBlend::DelinkNextController()
{
    Asura_AnimationController *pxNAC = m_pxNextController;
    m_pxNextController = NULL;
    return pxNAC;
}
// match: 0x00BA4130
bool Asura_AnimationBlend::IsAdditiveBlend(const Asura_AnimationController_Group *pxParentGroup) const
{
    return (m_pxNextController != NULL && m_pxNextController->AreAllBonesUsingDeltas() &&
            ((m_pxPreviousController == NULL || !m_pxPreviousController->AreAllBonesUsingDeltas()) ||
             (!pxParentGroup->GetDeltasUseBlends() && !GetDeltasUseBlends())));
}








// match: 0x00BA42D0
Asura_AnimationBlend_Tween::Asura_AnimationBlend_Tween(const float fTweenInDuration, const bool bSyncToNext)
    : Asura_AnimationBlend(0.0f, bSyncToNext), m_uTweenFlags(0), m_fTimer(0.0f), m_fTweenInDuration(fTweenInDuration), m_fTweenOutDuration(0.0f)
{
    ChangeState(STATE_TWEEN_IN);
}

















// match: 0x00BA4570
Asura_AnimationBlend_Tween::Asura_AnimationBlend_Tween(const float fTweenInDuration, const float fTweenOutDuration, const bool bSyncToNext)
    : Asura_AnimationBlend(0.0f, bSyncToNext), m_uTweenFlags(0), m_fTimer(0.0f), m_fTweenInDuration(fTweenInDuration), m_fTweenOutDuration(fTweenOutDuration)
{
    ChangeState(STATE_TWEEN_IN);
}












// match: 0x00BA4630
void Asura_AnimationBlend_Tween::Update(const float fTimeStep, Asura_AnimationController &xPreviousController)
{
    float fTimeLeft = fTimeStep;
    while (fTimeLeft > 0.0f || m_bHasNewState) {
        float fTimeSpentThisLoop = 0.0f;
        if (m_bHasNewState && BeginNewState(static_cast<State>(m_eNewState), xPreviousController)) {
            m_eState = m_eNewState;
            m_bHasNewState = false;
            m_fTimer = 0.0f;
        }


        Asura_AnimationBlend::Update(fTimeStep, xPreviousController);

        switch (m_eState) {
        case STATE_OUT: {
            fTimeSpentThisLoop = fTimeLeft;
            break;
        }

        case STATE_TWEEN_IN: {
            float fFinalTime = m_fTimer + fTimeLeft;








            ASURA_ASSERT(m_fTimer >= 0.0f, "timer went negative");
            if (m_fTweenInDuration > fFinalTime) {

                ASURA_ASSERT(m_fTweenInDuration > 0.0f, "invalid tween duration");
                if (m_fTweenInDuration > 0.0f) {
                    UpdateWeightFromTween(fFinalTime / m_fTweenInDuration);
                }
                fTimeSpentThisLoop = fTimeLeft;
            } else {
                UpdateWeightFromTween(1.0f);
                fTimeSpentThisLoop = m_fTweenInDuration - m_fTimer;
                ChangeState(STATE_IN);
            }
            break;
        }

        case STATE_IN: {
            const float fTimeUntilFinished = m_pxNextController->GetTimeUntilFinished();
            fTimeSpentThisLoop = fTimeLeft;
            if (fTimeLeft > fTimeUntilFinished) {
                if (m_fTweenOutDuration > 0.0f) {
                    fTimeSpentThisLoop -= (fTimeLeft - fTimeUntilFinished);
                    ChangeState(STATE_TWEEN_OUT);
                }
            }
            break;
        }

        case STATE_TWEEN_OUT: {
            if (m_fTweenOutDuration > 0.0f) {
                if (m_fTweenOutDuration > m_fTimer + fTimeLeft) {
                    UpdateWeightFromTween(1.0f - (m_fTimer + fTimeLeft) / m_fTweenOutDuration);
                    fTimeSpentThisLoop = fTimeLeft;
                } else {
                    UpdateWeightFromTween(0.0f);
                    fTimeSpentThisLoop = m_fTweenOutDuration - m_fTimer;
                    ChangeState(STATE_OUT);
                }
            } else {
                UpdateWeightFromTween(0.0f);
                fTimeSpentThisLoop = fTimeLeft;
                ChangeState(STATE_OUT);
            }
            break;
        }

        default: {
















            ASURA_ASSERT(false, "Unexpected state for tween.");
            break;
        }
        }

        m_fTimer += fTimeSpentThisLoop;
        fTimeLeft -= fTimeSpentThisLoop;
    }
}


// match: 0x00BA4BD0
void Asura_AnimationBlend_Tween::PreDestructionShutdown()
{
    if (IsTweeningIn(true) && m_pxPreviousController != NULL) {
        BeginNewState(STATE_IN, *m_pxPreviousController);
    }
}












// match: 0x00BA4C60
void Asura_AnimationBlend_Tween::PrintDebugInfo(unsigned int &uRow, unsigned int &uCol, float &fAlpha, const Asura_AnimationController_Group *pxParentGroup, const char *szFilename) const
{
    Asura_Primitive_Render::SetRenderParams(0.0f, 0xA9FE0D4F, false);
    const bool bBlend = !(m_pxNextController != NULL && m_pxNextController->AreAllBonesUsingDeltas() &&
                          ((m_pxPreviousController == NULL || !m_pxPreviousController->AreAllBonesUsingDeltas()) ||
                           (!pxParentGroup->GetDeltasUseBlends() && !GetDeltasUseBlends())));
    const char *szType = bBlend ? "Blend" : "Add";
    if (szFilename == NULL) {
        if (bBlend) {
            fAlpha = GetWeight();
        }
        Asura_Vector_2 xRenderPos((uCol - 2) * Asura_Primitive_Render::GetDebugFontWidth(), (uRow++) * Asura_Primitive_Render::GetDebugFontHeight());
        xRenderPos.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();
        Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos, 0xFFF3D50D,
            "> Tween %s, Weight = %.2f, State = %s, Timer = %.2f, In = %.2f, Out = %.2f, In Curve = %s, Out Curve = %s",
            szType, Asura_Maths::FtoD(GetWeight()), s_aszTweenStateString[m_eState], m_fTimer, m_fTweenInDuration, m_fTweenOutDuration,
            Asura_Interpolate::s_aszCurveTypeStrings[m_eTweenInCurveType], Asura_Interpolate::s_aszCurveTypeStrings[m_eTweenOutCurveType]);
    } else {
        for (unsigned int uItr = 0; uItr < uCol; ++uItr) {
            __Asura_LogfileOutput(szFilename, " ");
        }
        __Asura_LogfileOutput(szFilename, "> Tween %s, Weight = %1.2f, State = %s\n", szType, Asura_Maths::FtoD(GetWeight()), s_aszTweenStateString[m_eState]);
    }
}











// match: 0x00BA5040
void Asura_AnimationBlend_Tween::ChangeTweenDuration(const float fTweenInDuration, const float fTweenOutDuration)
{
    m_fTweenInDuration = fTweenInDuration;
    m_fTweenOutDuration = fTweenOutDuration;
    switch (m_eState) {
    case STATE_TWEEN_IN:
        m_fTimer = Asura_Interpolate::GetInverseCurveValue(m_fBlendWeight, static_cast<Asura_Interpolate::CURVE_TYPE>(m_eTweenInCurveType)) * m_fTweenInDuration;
        break;
    case STATE_TWEEN_OUT:
        m_fTimer = Asura_Interpolate::GetInverseCurveValue(1.0f - m_fBlendWeight, static_cast<Asura_Interpolate::CURVE_TYPE>(m_eTweenOutCurveType)) * m_fTweenOutDuration;
        break;
    }
}













// match: 0x00BA5160
Asura_AnimationBlend *Asura_AnimationBlend_Tween::Duplicate() const
{
    Asura_AnimationBlend_Tween *pxNewBlend = new Asura_AnimationBlend_Tween(m_fTweenInDuration, m_fTweenOutDuration, m_bSyncToNext);
    pxNewBlend->m_fBlendWeight = m_fBlendWeight;
    pxNewBlend->m_fLODWeight = m_fLODWeight;
    pxNewBlend->m_fInvLODScaledDistanceRange = m_fInvLODScaledDistanceRange;
    pxNewBlend->m_fLODScaledDistanceFar = m_fLODScaledDistanceFar;
    pxNewBlend->m_fTimer = m_fTimer;
    pxNewBlend->m_uBlendFlags = m_uBlendFlags;
    pxNewBlend->m_uTweenFlags = m_uTweenFlags;
    return pxNewBlend;
}
// match: 0x00BA52A0
bool Asura_AnimationBlend_Tween::IsTweeningIn(bool bOrIsAboutTo) const
{
    bool bTweeningIn = (m_eState == STATE_TWEEN_IN);
    if (bOrIsAboutTo) {
        bTweeningIn |= (m_bHasNewState && (m_eNewState == STATE_TWEEN_IN));
    }
    return bTweeningIn;
}

// match: 0x00BA5360
bool Asura_AnimationBlend_Tween::IsTweeningOut(bool bOrIsAboutTo) const
{
    bool bTweeningOut = (m_eState == STATE_TWEEN_OUT);
    if (bOrIsAboutTo) {
        bTweeningOut |= (m_bHasNewState && (m_eNewState == STATE_TWEEN_OUT));
    }
    return bTweeningOut;
}

// match: 0x00BA5420
void Asura_AnimationBlend_Tween::UpdateWeightFromTween(float fTweenParameter)
{
    if (m_eState == STATE_TWEEN_OUT) {
        m_fBlendWeight = 1.0f - Asura_Interpolate::GetCurveValue(1.0f - fTweenParameter, static_cast<Asura_Interpolate::CURVE_TYPE>(m_eTweenOutCurveType));
    } else {
        m_fBlendWeight = Asura_Interpolate::GetCurveValue(fTweenParameter, static_cast<Asura_Interpolate::CURVE_TYPE>(m_eTweenInCurveType));
    }
}












// match: 0x00BA54F0
Asura_AnimationBlend_AnimatedTween::Asura_AnimationBlend_AnimatedTween(const float fTweenInDuration, const bool bSyncToNext)
    : Asura_AnimationBlend_Tween(fTweenInDuration, bSyncToNext)
{
}













// match: 0x00BA5620
Asura_AnimationBlend_AnimatedTween::Asura_AnimationBlend_AnimatedTween(const float fTweenInDuration, const float fTweenOutDuration, const bool bSyncToNext)
    : Asura_AnimationBlend_Tween(fTweenInDuration, fTweenOutDuration, bSyncToNext)
{
}




// match: 0x00BA56A0
void Asura_AnimationBlend_AnimatedTween::Update(const float fTimeStep, Asura_AnimationController &xPreviousController)
{
    float fTimeLeft = fTimeStep;
    while (fTimeLeft > 0.0f || m_bHasNewState) {
        float fTimeSpentThisLoop = 0.0f;
        if (m_bHasNewState && BeginNewState(static_cast<State>(m_eNewState), xPreviousController)) {
            m_eState = m_eNewState;
            m_bHasNewState = false;
            m_fTimer = 0.0f;
        }


        Asura_AnimationBlend::Update(fTimeStep, xPreviousController);

        switch (m_eState) {
        case STATE_OUT: {
            fTimeSpentThisLoop = fTimeLeft;
            break;
        }

        case STATE_TWEEN_IN: {
            float fFinalTime = m_fTimer + fTimeLeft;








            ASURA_ASSERT(m_fTimer >= 0.0f, "timer went negative");
            if (m_fTweenInDuration > fFinalTime) {

                ASURA_ASSERT(m_fTweenInDuration > 0.0f, "invalid tween duration");
                if (m_fTweenInDuration > 0.0f) {
                    UpdateWeightFromTween(fFinalTime / m_fTweenInDuration);
                }
                fTimeSpentThisLoop = fTimeLeft;
            } else {
                UpdateWeightFromTween(1.0f);
                fTimeSpentThisLoop = m_fTweenInDuration - m_fTimer;
                ChangeState(STATE_IN);
            }
            break;
        }

        case STATE_IN: {
            const float fTimeUntilFinished = m_pxNextController->GetTimeUntilFinished();
            if (m_fTweenOutDuration > fTimeUntilFinished) {
                fTimeSpentThisLoop = Asura_Maths::Min(fTimeUntilFinished, fTimeLeft);
                ChangeState(STATE_TWEEN_OUT);
            } else {
                fTimeSpentThisLoop = fTimeLeft;
            }
            break;
        }

        case STATE_TWEEN_OUT: {












            ASURA_ASSERT(m_fTimer <= m_fTweenOutDuration, "invalid timer value");
            if (m_fTweenOutDuration - m_fTimer > fTimeLeft) {

                ASURA_ASSERT(m_fTweenOutDuration > 0.0f, "invalid tween duration");
                if (m_fTweenOutDuration > 0.0f) {
                    UpdateWeightFromTween(1.0f - (m_fTimer + fTimeLeft) / m_fTweenOutDuration);
                    fTimeSpentThisLoop = fTimeLeft;
                }
            } else {
                UpdateWeightFromTween(0.0f);
                fTimeSpentThisLoop = m_fTweenOutDuration - m_fTimer;
                ChangeState(STATE_OUT);
            }
            break;
        }

        default: {




            ASURA_ASSERT(false, "Unexpected state for tween.");
            break;
        }
        }

        m_fTimer += fTimeSpentThisLoop;
        fTimeLeft -= fTimeSpentThisLoop;
    }
}










// match: 0x00BA5D20
void Asura_AnimationBlend_AnimatedTween::PrintDebugInfo(unsigned int &uRow, unsigned int &uCol, float &fAlpha, const Asura_AnimationController_Group *pxParentGroup, const char *szFilename) const
{
    Asura_Primitive_Render::SetRenderParams(0.0f, 0xA9FE0D4F, false);
    const bool bBlend = !(m_pxNextController != NULL && m_pxNextController->AreAllBonesUsingDeltas() &&
                          ((m_pxPreviousController == NULL || !m_pxPreviousController->AreAllBonesUsingDeltas()) ||
                           (!pxParentGroup->GetDeltasUseBlends() && !GetDeltasUseBlends())));
    const char *szType = bBlend ? "Blend" : "Add";
    if (szFilename == NULL) {
        if (bBlend) {
            fAlpha = GetWeight();
        }
        Asura_Vector_2 xRenderPos((uCol - 2) * Asura_Primitive_Render::GetDebugFontWidth(), (uRow++) * Asura_Primitive_Render::GetDebugFontHeight());
        xRenderPos.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();
        Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos, 0xFFF3D50D,
            "> Animated Tween %s, Weight = %1.2f, State = %s, Timer = %.2f, In = %.2f, Out = %.2f, In Curve = %s, Out Curve = %s",
            szType, Asura_Maths::FtoD(GetWeight()), s_aszTweenStateString[m_eState], m_fTimer, m_fTweenInDuration, m_fTweenOutDuration,
            Asura_Interpolate::s_aszCurveTypeStrings[m_eTweenInCurveType], Asura_Interpolate::s_aszCurveTypeStrings[m_eTweenOutCurveType]);
    } else {
        for (unsigned int uItr = 0; uItr < uCol; ++uItr) {
            __Asura_LogfileOutput(szFilename, " ");
        }
        __Asura_LogfileOutput(szFilename, "> Animated Tween %s, Weight = %1.2f, State = %s\n", szType, Asura_Maths::FtoD(GetWeight()), s_aszTweenStateString[m_eState]);
    }
}











// match: 0x00BA6100
Asura_AnimationBlend *Asura_AnimationBlend_AnimatedTween::Duplicate() const
{
    Asura_AnimationBlend_AnimatedTween *pxNewBlend = new Asura_AnimationBlend_AnimatedTween(m_fTweenInDuration, m_fTweenOutDuration, m_bSyncToNext);
    pxNewBlend->m_fBlendWeight = m_fBlendWeight;
    pxNewBlend->m_fLODWeight = m_fLODWeight;
    pxNewBlend->m_fLODScaledDistanceFar = m_fLODScaledDistanceFar;
    pxNewBlend->m_fInvLODScaledDistanceRange = m_fInvLODScaledDistanceRange;
    pxNewBlend->m_fTimer = m_fTimer;
    pxNewBlend->m_uBlendFlags = m_uBlendFlags;
    pxNewBlend->m_uTweenFlags = m_uTweenFlags;
    return pxNewBlend;
}







// match: 0x00BA6240
void Asura_AnimationBlend_TweenOut::Update(const float fTimeStep, Asura_AnimationController &xPreviousController)
{
    if (m_pxNextController->IsFinished() || m_bTweenOutImmediate) {
        if (0.0f > m_fInitialWeight) {
            m_fInitialWeight = m_fBlendWeight;
        }
        m_fTimer += fTimeStep;
        if (m_fDuration > m_fTimer) {
            m_fBlendWeight = (1.0f - Asura_Interpolate::GetCurveValue(m_fTimer / m_fDuration, m_eCurveType)) * m_fInitialWeight;
        } else {
            m_pxNextController->HandleMessage(3, NULL);
            m_fBlendWeight = 0.0f;
        }
    }
}
























// match: 0x00BA63A0
void Asura_AnimationBlend_TweenOut::PrintDebugInfo(unsigned int &uRow, unsigned int &uCol, float &fAlpha, const Asura_AnimationController_Group *pxParentGroup, const char *szFilename) const
{
    Asura_Primitive_Render::SetRenderParams(0.0f, 0xA9FE0D4F, false);
    const bool bBlend = !(m_pxNextController != NULL && m_pxNextController->AreAllBonesUsingDeltas() &&
                          ((m_pxPreviousController == NULL || !m_pxPreviousController->AreAllBonesUsingDeltas()) ||
                           (!pxParentGroup->GetDeltasUseBlends() && !GetDeltasUseBlends())));
    const char *szType = bBlend ? "Blend" : "Add";
    if (szFilename == NULL) {
        if (bBlend) {
            fAlpha = GetWeight();
        }
        Asura_Vector_2 xRenderPos((uCol - 2) * Asura_Primitive_Render::GetDebugFontWidth(), (uRow++) * Asura_Primitive_Render::GetDebugFontHeight());
        xRenderPos.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();
        Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos, 0xFFF3D50D,
            "> Tween Out %s, Weight = %1.2f, Timer = %.2f, Out = %.2f, Out Curve = %s",
            szType, Asura_Maths::FtoD(GetWeight()), m_fTimer, m_fDuration, Asura_Interpolate::s_aszCurveTypeStrings[m_eCurveType]);
    } else {
        for (unsigned int uItr = 0; uItr < uCol; ++uItr) {
            __Asura_LogfileOutput(szFilename, " ");
        }
        __Asura_LogfileOutput(szFilename, "> Tween Out %s, Weight = %1.2f\n", szType, Asura_Maths::FtoD(GetWeight()));
    }
}












// match: 0x00BA6710
Asura_AnimationBlend *Asura_AnimationBlend_TweenOut::Duplicate() const
{
    Asura_AnimationBlend_TweenOut *pxNewBlend = new Asura_AnimationBlend_TweenOut(m_fDuration);
    pxNewBlend->m_fBlendWeight = m_fBlendWeight;
    pxNewBlend->m_fLODWeight = m_fLODWeight;
    pxNewBlend->m_fLODScaledDistanceFar = m_fLODScaledDistanceFar;
    pxNewBlend->m_fInvLODScaledDistanceRange = m_fInvLODScaledDistanceRange;
    pxNewBlend->m_fTimer = m_fTimer;
    pxNewBlend->m_fInitialWeight = m_fInitialWeight;
    pxNewBlend->m_bSyncToNext = m_bSyncToNext;
    pxNewBlend->m_eCurveType = m_eCurveType;
    return pxNewBlend;
}












// match: 0x00BA69E0
Asura_AnimationBlend_Secondary::Asura_AnimationBlend_Secondary(const float fWeight, const float fTweenInDuration, const float fTweenOutDuration)
    : PARENT(fTweenInDuration, fTweenOutDuration, false), m_fSecondaryWeight(fWeight)
{
}










// match: 0x00BA6B30
void Asura_AnimationBlend_Secondary::PrintDebugInfo(unsigned int &uRow, unsigned int &uCol, float &fAlpha, const Asura_AnimationController_Group *pxParentGroup, const char *szFilename) const
{
    Asura_Primitive_Render::SetRenderParams(0.0f, 0xA9FE0D4F, false);
    const bool bBlend = !(m_pxNextController != NULL && m_pxNextController->AreAllBonesUsingDeltas() &&
                          ((m_pxPreviousController == NULL || !m_pxPreviousController->AreAllBonesUsingDeltas()) ||
                           (!pxParentGroup->GetDeltasUseBlends() && !GetDeltasUseBlends())));
    const char *szType = bBlend ? "Blend" : "Add";
    if (szFilename == NULL) {
        if (bBlend) {
            fAlpha = GetWeight();
        }
        Asura_Vector_2 xRenderPos((uCol - 2) * Asura_Primitive_Render::GetDebugFontWidth(), (uRow++) * Asura_Primitive_Render::GetDebugFontHeight());
        xRenderPos.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();
        Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos, 0xFFF3D50D,
            "> Secondary Tween %s, Weight = %1.2f, State = %s, Timer = %.2f, In = %.2f, Out = %.2f, In Curve = %s, Out Curve = %s",
            szType, Asura_Maths::FtoD(GetWeight()), s_aszTweenStateString[m_eState], m_fTimer, m_fTweenInDuration, m_fTweenOutDuration,
            Asura_Interpolate::s_aszCurveTypeStrings[m_eTweenInCurveType], Asura_Interpolate::s_aszCurveTypeStrings[m_eTweenOutCurveType]);
    } else {
        for (unsigned int uItr = 0; uItr < uCol; ++uItr) {
            __Asura_LogfileOutput(szFilename, " ");
        }
        __Asura_LogfileOutput(szFilename, "> Secondary Tween %s, Weight = %1.2f, State = %s\n", szType, Asura_Maths::FtoD(GetWeight()), s_aszTweenStateString[m_eState]);
    }
}











// match: 0x00BA6F10
Asura_AnimationBlend *Asura_AnimationBlend_Secondary::Duplicate() const
{
    Asura_AnimationBlend_Secondary *pxNewBlend = new Asura_AnimationBlend_Secondary(m_fSecondaryWeight, m_fTweenInDuration, m_fTweenOutDuration);
    pxNewBlend->m_fBlendWeight = m_fBlendWeight;
    pxNewBlend->m_fLODWeight = m_fLODWeight;
    pxNewBlend->m_fLODScaledDistanceFar = m_fLODScaledDistanceFar;
    pxNewBlend->m_fInvLODScaledDistanceRange = m_fInvLODScaledDistanceRange;
    pxNewBlend->m_fTimer = m_fTimer;
    pxNewBlend->m_uBlendFlags = m_uBlendFlags;
    pxNewBlend->m_uTweenFlags = m_uTweenFlags;
    return pxNewBlend;
}








// match: 0x00BA7050
bool Asura_AnimationBlend_Secondary::BeginNewState(Asura_AnimationBlend_Tween::State eNewState, Asura_AnimationController &xPreviousController)
{
    switch (eNewState) {
    case STATE_OUT: {
        m_pxNextController->HandleMessage(3, NULL);
        return true;
    }

    case STATE_TWEEN_IN: {
        m_pxNextController->HandleMessage(0, NULL);
        return true;
    }

    case STATE_IN: {
        return true;
    }

    case STATE_TWEEN_OUT: {
        return true;
    }

    default: {









        ASURA_ASSERT(false, "Unexpected state for tween.");
        return false;
    }
    }
}
// match: 0x00BA71A0
void Asura_AnimationBlend_Secondary::UpdateWeightFromTween(float fTweenParameter)
{
    Asura_AnimationBlend_Tween::UpdateWeightFromTween(fTweenParameter);
    m_fBlendWeight *= m_fSecondaryWeight;
}
