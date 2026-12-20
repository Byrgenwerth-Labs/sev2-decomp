#include "FacialAnimation/Asura_FacialAnimation_AnimationHandler_Cutscene.h"
#include "Animation/Asura_Hierarchy.h"
#include "Cutscene/Asura_Cutscene.h"
#include "Cutscene/Asura_Cutscene_Actor.h"

















// match: 0x013D9490
Asura_FacialAnimation_AnimationHandler_Cutscene::Asura_FacialAnimation_AnimationHandler_Cutscene(Asura_Cutscene_Actor_Hierarchy *pxActor, const unsigned int uFaceHash)
    : PARENT(uFaceHash, "FaceAnim", 0, 0), m_pxActor(pxActor), m_fLastCutsceneTime(0.0f), m_fAnimStartTime(0.0f), m_uAnimHash(0)
{
    SetExternalEyeData(0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
}
// match: 0x013D95F0
Asura_FacialAnimation_AnimationHandler_Cutscene::~Asura_FacialAnimation_AnimationHandler_Cutscene()
{
    Asura_Animation *pxAnimation = (m_pxActor != NULL) ? m_pxActor->GetAnimation() : NULL;
    if (pxAnimation != NULL) {
        DestroyAnimationGroup(*pxAnimation);
    }
}
// match: 0x013D96B0
void Asura_FacialAnimation_AnimationHandler_Cutscene::Update(const float fTimeStep)
{
    ASURA_ASSERT(m_pxActor, "");


    float fCutsceneTimer = m_pxActor->GetCutscene()->GetTimer();
    float fCutsceneTimeStep = 0.0f;

    if (fCutsceneTimer > m_fAnimStartTime) {

        if (m_fLastCutsceneTime > m_fAnimStartTime) {

            fCutsceneTimeStep = fCutsceneTimer - m_fLastCutsceneTime;
        } else {
            fCutsceneTimeStep = fCutsceneTimer - m_fAnimStartTime;
        }
    }




    Asura_Animation *pxAnimation = m_pxActor->GetAnimation();
    if (pxAnimation != NULL) {

        UpdateAnimation(fCutsceneTimeStep, *pxAnimation);
    }


    m_fLastCutsceneTime = fCutsceneTimer;
}

// match: 0x013D9880
void Asura_FacialAnimation_AnimationHandler_Cutscene::Cutscene_PlayFacialAnimation(unsigned int uAnimHash, float fStartTime, bool bLooped)
{
    if (m_uAnimHash != 0) {
        StopFaceAnimation(m_uAnimHash);
        m_uAnimHash = 0;
    }

    if (uAnimHash != 0) {
        if (PlayFaceAnimation(uAnimHash, bLooped)) {
            m_uAnimHash = uAnimHash;
            m_fAnimStartTime = fStartTime;
        }
    }
}
