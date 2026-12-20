#include "Animation\Sniper2_AnimationBlend.h"
#include "Animation\Asura_Animation.h"
#include "Animation\Asura_Animation_System.h"
#include "Animation\Asura_AnimationController.h"
#include "Animation\Asura_AnimationController_Group.h"
#include "Animation\Asura_Hierarchy.h"
#include "Debugging\Asura_Logfile.h"
#include "Rendering\Asura_Primitive_Render.h"
#include "Rendering\Asura_Viewport.h"

// data: 0x01A3380C
static const char *g_aszTweenStateString[Asura_AnimationBlend_Tween::MAX_STATES] = {
    "STATE_OUT",
    "STATE_TWEEN_IN",
    "STATE_IN",
    "STATE_TWEEN_OUT",
};






























// match: 0x014DE560
Sniper2_AnimationBlend_TweenInUseGroup::Sniper2_AnimationBlend_TweenInUseGroup(const float fTweenInDuration, const bool bSyncToNext, const bool bAnimatedTweenIn, const bool bAnimatedTweenOut, const bool bSecondaryBlend)
    : Asura_AnimationBlend_AnimatedTween(fTweenInDuration, bSyncToNext)
    , m_bAnimatedTweenIn(bAnimatedTweenIn)
    , m_bAnimatedTweenOut(bAnimatedTweenOut)
    , m_bSecondaryBlend(bSecondaryBlend)
    , m_bSkipOnStateInMessages(false)
{
}

// match: 0x014DE6C0
Sniper2_AnimationBlend_TweenInUseGroup::Sniper2_AnimationBlend_TweenInUseGroup(const float fTweenInDuration, const float fTweenOutDuration, const bool bSyncToNext, const bool bAnimatedTweenIn, const bool bAnimatedTweenOut, const bool bSecondaryBlend)
    : Asura_AnimationBlend_AnimatedTween(fTweenInDuration, fTweenOutDuration, bSyncToNext)
    , m_bAnimatedTweenIn(bAnimatedTweenIn)
    , m_bAnimatedTweenOut(bAnimatedTweenOut)
    , m_bSecondaryBlend(bSecondaryBlend)
    , m_bSkipOnStateInMessages(false)
{
}

// match: 0x014DE770
void Sniper2_AnimationBlend_TweenInUseGroup::Update(const float fTimeStep, Asura_AnimationController &xPreviousController)
{
    const Asura_Animation *pxParentAnim = m_pxNextController ? m_pxNextController->GetAsuraAnimation() : NULL;
    const Asura_AnimationController_Group *pxNextControllerGroup = pxParentAnim ? pxParentAnim->GetControllerGroupFromHash(m_pxNextController->GetControllerHash()) : NULL;

    if (pxNextControllerGroup != NULL) {
        bool bShouldBeTweenedIn = false;
        bool bInstantTweenOut = (pxNextControllerGroup->GetNumChildControllers() == 0);
        if (!bInstantTweenOut) {
            const Asura_AnimationController *pxCurrentChild = pxNextControllerGroup->GetFirstChildController();
            while (!bShouldBeTweenedIn && pxCurrentChild != NULL) {
                bShouldBeTweenedIn = !pxCurrentChild->IsFinished() && (!m_bAnimatedTweenOut || pxCurrentChild->GetTimeUntilFinished() >= GetTweenOutDuration());
                pxCurrentChild = pxCurrentChild->GetBlendToNextController() ? pxCurrentChild->GetBlendToNextController()->GetNextController() : NULL;
            }
        }

        if (bShouldBeTweenedIn) {
            if (m_eState == STATE_OUT || m_eState == STATE_TWEEN_OUT) {
                m_bSkipOnStateInMessages = (m_eState == STATE_TWEEN_OUT);
                ChangeState(STATE_TWEEN_IN);
                if (BeginNewState(static_cast<State>(m_eNewState), xPreviousController)) {
                    m_eState = m_eNewState;
                    m_bHasNewState = false;
                    m_fTimer = GetTweenInDuration() * m_fBlendWeight;
                }
            }
        } else {
            if (m_eState == STATE_IN || m_eState == STATE_TWEEN_IN) {
                if (bInstantTweenOut) {
                    ChangeState(STATE_OUT);
                    UpdateWeightFromTween(0.0f);
                } else {
                    ChangeState(STATE_TWEEN_OUT);
                    if (BeginNewState(static_cast<State>(m_eNewState), xPreviousController)) {
                        m_eState = m_eNewState;
                        m_bHasNewState = false;
                        m_fTimer = (1.0f - m_fBlendWeight) * GetTweenOutDuration();
                    }
                }
            }
        }
    }

    PARENT::Update(fTimeStep, xPreviousController);
}

// match: 0x014DECF0
void Sniper2_AnimationBlend_TweenInUseGroup::PrintDebugInfo(unsigned int &uRow, unsigned int &uCol, float &fAlpha, const Asura_AnimationController_Group *pxParentGroup, const char *szFilename) const
{
    Asura_Primitive_Render::SetRenderParams(0.0f, 0xA9FE0D4F, false);
    const bool bBlend = !(m_pxNextController && m_pxNextController->AreAllBonesUsingDeltas() &&
                          (!m_pxPreviousController || !m_pxPreviousController->AreAllBonesUsingDeltas() ||
                           (!pxParentGroup->GetDeltasUseBlends() && !GetDeltasUseBlends())));
    const char *szType = bBlend ? "Blend" : "Add";
    if (szFilename == NULL) {
        if (bBlend) {
            fAlpha = GetWeight();
        }
        Asura_Vector_2 xRenderPos((uCol - 2) * Asura_Primitive_Render::GetDebugFontWidth(),
                                  (uRow++) * Asura_Primitive_Render::GetDebugFontHeight());
        xRenderPos.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();
        Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos, 0xFFF3D50D,
            "> In Use Group Tween %s, Weight = %1.2f, State = %s",
            szType, Asura_Maths::FtoD(GetWeight()), g_aszTweenStateString[m_eState]);
    } else {
        for (unsigned int uItr = 0; uItr < uCol; uItr++) {
            __Asura_LogfileOutput(szFilename, " ");
        }
        __Asura_LogfileOutput(szFilename,
            "> In Use Group Tween %s, Weight = %1.2f, State = %s\n",
            szType, Asura_Maths::FtoD(GetWeight()), g_aszTweenStateString[m_eState]);
    }
}













































// match: 0x014DF0A0
Asura_AnimationBlend *Sniper2_AnimationBlend_TweenInUseGroup::Duplicate() const
{
    Sniper2_AnimationBlend_TweenInUseGroup *pxNewBlend =
        new Sniper2_AnimationBlend_TweenInUseGroup(m_fTweenInDuration, m_fTweenOutDuration, m_bSyncToNext, true, false, false);
    pxNewBlend->m_fBlendWeight = m_fBlendWeight;
    pxNewBlend->m_fLODWeight = m_fLODWeight;
    pxNewBlend->m_fLODScaledDistanceFar = m_fLODScaledDistanceFar;
    pxNewBlend->m_fInvLODScaledDistanceRange = m_fInvLODScaledDistanceRange;
    pxNewBlend->m_fTimer = m_fTimer;
    pxNewBlend->m_uBlendFlags = m_uBlendFlags;
    pxNewBlend->m_uTweenFlags = m_uTweenFlags;
    pxNewBlend->m_bAnimatedTweenIn = m_bAnimatedTweenIn;
    pxNewBlend->m_bAnimatedTweenOut = m_bAnimatedTweenOut;
    pxNewBlend->m_bSecondaryBlend = m_bSecondaryBlend;
    return pxNewBlend;
}

// match: 0x014DF210
bool Sniper2_AnimationBlend_TweenInUseGroup::BeginNewState(Asura_AnimationBlend_Tween::State eNewState, Asura_AnimationController &xPreviousController)
{
    switch (eNewState) {
    case STATE_TWEEN_IN:
        if (m_bAnimatedTweenIn) {
            m_pxNextController->HandleMessage(0u, NULL);
        }
        return true;
    case STATE_IN:
        if (!m_bSkipOnStateInMessages) {
            if (m_bPauseOnStateIn) {
                m_pxNextController->HandleMessage(1u, NULL);
            } else if (m_bSyncToNext || m_bPlayOnStateIn) {
                m_pxNextController->HandleMessage(0u, NULL);
            }
        }
        if (!m_bSecondaryBlend && !m_pxNextController->IsUsingSubsetOfBones()) {
            xPreviousController.HandleMessage(4u, NULL);
        }
        return true;
    case STATE_OUT: {
        unsigned int uFlagsBackup = m_pxNextController->GetControllerFlags();
        m_pxNextController->SetControllerFlags(uFlagsBackup & ~0x10000u);
        m_pxNextController->HandleMessage(3u, NULL);
        m_pxNextController->SetControllerFlags(uFlagsBackup);
        return true;
    }
    default:
        return PARENT::BeginNewState(eNewState, xPreviousController);
    }
}
