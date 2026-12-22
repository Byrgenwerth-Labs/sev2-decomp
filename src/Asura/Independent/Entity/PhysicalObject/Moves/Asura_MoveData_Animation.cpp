#include "Entity/PhysicalObject/Moves/Asura_MoveData_Animation.h"
#include "Entity/PhysicalObject/Moves/Asura_Moves.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Animation/Asura_Hierarchy.h"
#include "FacialAnimation/Asura_FacialAnimation_Face.h"
#include "FacialAnimation/Asura_FacialAnimation_System.h"
#include "FacialAnimation/Asura_FacialAnimation_AnimationHandler.h"
#include "FacialAnimation/Asura_FacialAnimation_FaceAnimation.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplate_System.h"
#include "AnimTemplates/Axon_Gamescene_AnimSequenceData.h"





















































// match: 0x00E48B00
Asura_MoveData_Animation::Asura_MoveData_Animation(const unsigned int uAnimHash, const unsigned int uFlags, const unsigned int uPriority, const unsigned int uControllerGroupHash)
    : m_uAnimHash(uAnimHash),
    m_uAnimFlags(uFlags),
    m_uAnimPriority(uPriority),
    m_uControllerGroupHash(uControllerGroupHash),
    m_pxAnimation(NULL),
    m_uControllerAnimationHash(0u),
    m_fTweenInDuration(0.2f),
    m_fTweenOutDuration(0.0f),
    m_fParametricStartTime(0.0f),
    m_fParametricEndTime(1.0f),
    m_fRequestAnimDuration(-1.0f),
    m_uFlags(0u)
{

    m_bWaitForCompletion = true;
}










// match: 0x00E48F40
void Asura_MoveData_Animation::Reset()
{
    Asura_MoveData::Reset();

    if (m_pxAnimation != NULL && !m_bLeaveAnimAtEnd) {

        m_pxAnimation->DestroyController(m_uControllerAnimationHash);
    }

    m_pxAnimation = NULL;
    m_uControllerAnimationHash = 0u;

    ChangeState(Asura_MoveData::WAITING);
}










// match: 0x00E49050
bool Asura_MoveData_Animation::Start(const bool bLoopAtEnd, Asura_Animation &xAnimation)
{
    Asura_AnimationController_Group *pxParentGroup = xAnimation.GetControllerGroupFromHash(m_uControllerGroupHash);




    ASURA_ASSERTF(pxParentGroup || m_uControllerGroupHash == ASURA_HASH_ID_UNSET, "Unable to find parent group with hash 0x%08X for move 0x%08X: \"%s\"", m_uControllerGroupHash, m_pxParentMove ? m_pxParentMove->GetHash() : 0u, m_pxParentMove ? m_pxParentMove->GetName() : "*NO MOVE*");

    Asura_AnimationBlend *pxBlend = NULL;

    if (m_bAnimatedTween) {

        pxBlend = new Asura_AnimationBlend_AnimatedTween(m_fTweenInDuration, m_fTweenOutDuration, false);

    } else if (m_fTweenInDuration > 0.0f) {

        pxBlend = new Asura_AnimationBlend_Tween(m_fTweenInDuration, m_fTweenOutDuration, false);

    } else {

        pxBlend = new Asura_AnimationBlend_TweenOut(m_fTweenOutDuration);
    }

    unsigned int uModifiedFlags = m_uAnimFlags | 1;

    if (!m_bDontCalculateVelocity) {

        uModifiedFlags |= 0x1400000;
    }
    if (!m_bDontCalculateAngularVelocity) {

        uModifiedFlags |= 0x1800000;
    }

    if (bLoopAtEnd) {

        uModifiedFlags |= AACA_FLAG_LOOPED;
    }


    if (m_fTweenOutDuration <= 0.0f && !bLoopAtEnd && !m_bLeaveAnimAtEnd) {

        uModifiedFlags |= 2;

    } else {

        uModifiedFlags |= 8;
    }


    Asura_AnimationController_Animation *pxAnimationController = xAnimation.CreateControllerAnimation(uModifiedFlags, m_uAnimPriority, m_uAnimHash, pxBlend, pxParentGroup);

    if (pxAnimationController == NULL || !pxAnimationController->GetAnimation()) {


        m_uControllerAnimationHash = 0u;
        ASURA_ASSERTF(false, "Failed to create animation for hash-ID %08X.", m_uAnimHash);
        return false;

    } else {


        if (m_fRequestAnimDuration > 0.0f) {

            pxAnimationController->SetDuration(m_fRequestAnimDuration);
            m_fRequestAnimDuration = -1.0f;
        }


        pxAnimationController->SetParametricStartTime(m_fParametricStartTime);
        pxAnimationController->SetParametricEndTime(m_fParametricEndTime);
        pxAnimationController->Play();


        if (m_pxParentMove == NULL) {

            ASURA_ASSERT(false, "\"m_pxParentMove\" has not been set when using animation move-data, something's gone wrong here.");

        } else {

            const Asura_Movement_System &xMovementSystem = m_pxParentMove->GetParentSystem();
            const unsigned int uOwnerGuid = xMovementSystem.GetOwnerGuid();
            Asura_FacialAnimation_AnimationHandler *pxFacialAnimationHandler = Asura_FacialAnimation_System::FindAnimationHandler(uOwnerGuid);


            if (pxFacialAnimationHandler != NULL) {

                Asura_FacialAnimation_FaceAnimation *pxFaceAnimation = Asura_FacialAnimation_System::FindFaceAnimation(m_uAnimHash);

                if (pxFaceAnimation != NULL) {

                    pxFacialAnimationHandler->PlayFaceAnimation(m_uAnimHash, false);
                }
            }
        }



        m_pxAnimation = &xAnimation;
        m_uControllerAnimationHash = pxAnimationController->GetControllerHash();

        ChangeState(Asura_MoveData::STARTING);
        return true;
    }
}










// match: 0x00E497D0
bool Asura_MoveData_Animation::Update(const float fTimeStep)
{
    if (m_pxAnimation == NULL) {

        ASURA_ASSERT(false, "No animation to use when updating move-data.");
        return false;

    } else {

        if (m_bWaitForCompletion) {

            const Asura_AnimationController_Animation *pxAnimationController = m_pxAnimation->GetControllerAnimationFromHash(m_uControllerAnimationHash);

            if (pxAnimationController == NULL) {

                ASURA_ASSERTF(false, "Cannot find the required animation for this move (%s).", GetParentMove() ? GetParentMove()->GetName() : "<UNKNOWN MOVE>");
                return false;

            } else if (pxAnimationController->IsFinished()) {

                return false;

            } else {

                return true;
            }

        } else {


            return false;
        }
    }
}










// match: 0x00E49A30
void Asura_MoveData_Animation::Finish()
{
    ChangeState(Asura_MoveData::FINISHED);
}


// match: 0x00E49A90
void Asura_MoveData_Animation::StopLoopedAnims()
{
    Asura_AnimationController_Animation *pxAnimationController = GetAnimationController();


    if (pxAnimationController != NULL && (pxAnimationController->GetControllerFlags() & AACA_FLAG_LOOPED) != 0) {

        pxAnimationController->Stop();
    }
}








// match: 0x00E49B20
bool Asura_MoveData_Animation::CalculateMovementOffset(const float fParametricTimer, Asura_AVector3 *pxPosition, Asura_Quat *pxOrientation) const
{
    const Asura_AnimationController_Animation *pxAnimationController = GetAnimationController();

    if (pxAnimationController == NULL) {




        ASURA_ASSERTF(false, "Cannot find specified animation controller for this move: 0x%08X - \"%s\".", m_pxParentMove ? m_pxParentMove->GetHash() : 0u, m_pxParentMove ? m_pxParentMove->GetName() : "*ERROR NO PARENT MOVE*");
        return false;

    } else {

        const Asura_Hierarchy_Anim *pxHierarchyAnim = GetHierarchyAnim();

        if (pxHierarchyAnim == NULL) {

            ASURA_ASSERT(false, "Cannot find the required animation for this move.");
            return false;

        } else {

            const Asura_Hierarchy_Skin *pxHierachySkin = GetHierarchySkin();

            if (pxHierachySkin == NULL) {

                ASURA_ASSERT(false, "This physical-object doesn't appear to have a skin.");
                return false;

            } else {

                Asura_Vector_3 xPosition;

                if (pxHierarchyAnim->GetMovementOffset(pxHierachySkin, fParametricTimer, &xPosition, pxOrientation, false)) {

                    if (pxPosition != NULL) {

                        *pxPosition = xPosition;
                    }

                    return true;

                } else {

                    return false;
                }
            }
        }
    }
}











// match: 0x00E49F70
bool Asura_MoveData_Animation::CalculateVelocity(const float fParametricTimer, Asura_AVector3 &xVelocity) const
{
    const Asura_AnimationController_Animation *pxAnimationController = GetAnimationController();

    if (pxAnimationController == NULL) {




        ASURA_ASSERTF(false, "Cannot find specified animation controller for this move: 0x%08X - \"%s\".", m_pxParentMove ? m_pxParentMove->GetHash() : 0u, m_pxParentMove ? m_pxParentMove->GetName() : "*ERROR NO PARENT MOVE*");
        return false;

    } else {

        const Asura_Hierarchy_Anim *pxHierarchyAnim = GetHierarchyAnim();

        if (pxHierarchyAnim == NULL) {

            ASURA_ASSERT(false, "Cannot find the required animation for this move.");
            return false;

        } else {

            const Asura_Hierarchy_Skin *pxHierachySkin = GetHierarchySkin();

            if (pxHierachySkin == NULL) {

                ASURA_ASSERT(false, "This physical-object doesn't appear to have a skin.");
                return false;

            } else {

                Asura_Vector_3 xTempVelocity;

                if (pxHierarchyAnim->GetVelocity(pxHierachySkin, fParametricTimer, pxHierarchyAnim->GetDuration(), &xTempVelocity, false, false)) {

                    xVelocity = xTempVelocity;
                    return true;

                } else {

                    return false;
                }
            }
        }
    }
}












// match: 0x00E4A2F0
bool Asura_MoveData_Animation::CalculateAngularVelocity(const float fParametricTimer, Asura_AVector3 &xAxis, float &fAngle) const
{
    const Asura_AnimationController_Animation *pxAnimationController = GetAnimationController();

    if (pxAnimationController == NULL) {




        ASURA_ASSERTF(false, "Cannot find specified animation controller for this move: 0x%08X - \"%s\".", m_pxParentMove ? m_pxParentMove->GetHash() : 0u, m_pxParentMove ? m_pxParentMove->GetName() : "*ERROR NO PARENT MOVE*");
        return false;

    } else {

        const Asura_Hierarchy_Anim *pxHierarchyAnim = GetHierarchyAnim();

        if (pxHierarchyAnim == NULL) {

            ASURA_ASSERT(false, "Cannot find the required animation for this move.");
            return false;

        } else {

            const Asura_Hierarchy_Skin *pxHierachySkin = GetHierarchySkin();

            if (pxHierachySkin == NULL) {

                ASURA_ASSERT(false, "This physical-object doesn't appear to have a skin.");
                return false;

            } else {

                Asura_Vector_3 xTempAxis;

                if (pxHierarchyAnim->GetAngularVelocity(fParametricTimer, pxHierarchyAnim->GetDuration(), &xTempAxis, &fAngle, false, false)) {

                    xAxis = xTempAxis;
                    return true;

                } else {

                    return false;
                }
            }
        }
    }
}










// match: 0x00E4A630
const Asura_AnimationController_Animation *Asura_MoveData_Animation::GetAnimationController() const
{
    if (m_pxAnimation == NULL) {

        return NULL;

    } else {

        return m_pxAnimation->GetControllerAnimationFromHash(m_uControllerAnimationHash);
    }
}










// match: 0x00E4A6A0
Asura_AnimationController_Animation *Asura_MoveData_Animation::GetAnimationController()
{
    if (m_pxAnimation == NULL) {

        return NULL;

    } else {

        return m_pxAnimation->GetControllerAnimationFromHash(m_uControllerAnimationHash);
    }
}










// match: 0x00E4A710
float Asura_MoveData_Animation::GetAnimationDuration() const
{
    const Asura_Hierarchy_Anim *pxHierarchyAnim = GetHierarchyAnim();

    if (pxHierarchyAnim == NULL) {

        return 0.0f;

    } else {

        return pxHierarchyAnim->GetDuration();
    }
}










// match: 0x00E4A790
const Asura_Hierarchy_Anim *Asura_MoveData_Animation::GetHierarchyAnim() const
{
    return Asura_Animation_System::GetAnimByHash(m_uAnimHash);
}










// match: 0x00E4A7F0
const Asura_Hierarchy_Skin *Asura_MoveData_Animation::GetHierarchySkin() const
{
    if (m_pxAnimation == NULL) {

        return NULL;

    } else {

        return m_pxAnimation->GetSkin(0u);
    }
}










// match: 0x00E4A860
bool Asura_MoveData_Animation::IsLooped() const
{
    return (m_uAnimFlags & AACA_FLAG_LOOPED) != 0;
}



// match: 0x00E4A8B0
void Asura_MoveData_Animation::UpdateTweenData()
{
    Asura_AnimationController_Animation *pxController = GetAnimationController();
    if (pxController == NULL) { return; }

    Asura_AnimationBlend *pxBlend = pxController->GetBlendToPreviousController();
    if (pxBlend == NULL) { return; }
    if (!pxBlend->IsTween()) { return; }

    Asura_AnimationBlend_Tween *pxTween = static_cast<Asura_AnimationBlend_Tween *>(pxBlend);

    pxTween->ChangeTweenDuration(m_fTweenInDuration, m_fTweenOutDuration);
}







// match: 0x00E4A990
float Asura_MoveData_Animation::GetParametricTimer() const
{
    const Asura_AnimationController_Animation *pxAnimationController = GetAnimationController();
    if (pxAnimationController != NULL) {

        const float fParametricTimer = pxAnimationController->GetParametricTimer();
        return fParametricTimer;

    } else {

        return 0.0f;
    }
}










// match: 0x00E4AA20
Asura_MoveData_GS2AnimationTemplate::Asura_MoveData_GS2AnimationTemplate(Asura_ClientEntity_PhysicalObject &xOwner, const unsigned int uAnimTemplateUniqueID, const unsigned int uPriority, const unsigned int uControllerGroupHash)

    : Asura_MoveData_Animation(0u, 0u, uPriority, uControllerGroupHash),
    m_xOwner(xOwner),
    m_pxAnimTemplate(Axon_Gamescene_AnimTemplate_System::GetAnimTemplateByID(uAnimTemplateUniqueID)),
    m_xMetaTagContext(),
    m_pxCurrentEntry(NULL),
    m_fTemplateDuration(0.0f),
    m_fTemplateTime(0.0f)
{


    ASURA_ASSERTF(m_pxAnimTemplate, "Asura_MoveData_GS2AnimationTemplate - could not find template with ID %u", uAnimTemplateUniqueID);

    if (m_pxAnimTemplate != NULL) {

        m_xOwner.FetchCurrentMetaTagContext(m_xMetaTagContext);
        m_fTemplateDuration = m_pxAnimTemplate->GetDuration(m_xMetaTagContext);
    }
}
// match: 0x00E4AD50
void Asura_MoveData_GS2AnimationTemplate::Reset()
{
    Asura_MoveData_Animation::Reset();

    m_fTemplateTime = 0.0f;
}
// match: 0x00E4ADC0
bool Asura_MoveData_GS2AnimationTemplate::Start(const bool bLoopAtEnd, Asura_Animation &xAnimation)
{
    m_pxAnimation = &xAnimation;
    float fTimeRemainder;
    if (m_pxAnimTemplate == NULL) {

        return false;
    }



    m_pxCurrentEntry = m_pxAnimTemplate->GetCurrentEntry(m_fTemplateTime, m_xMetaTagContext, fTimeRemainder);
    if (m_pxCurrentEntry == NULL) {

        return false;
    }

    if (PlayAnimForEntry(*m_pxCurrentEntry, fTimeRemainder, xAnimation)) {

        ChangeState(Asura_MoveData::STARTING);
        return true;

    } else {

        return false;
    }
}
// match: 0x00E4AF00
bool Asura_MoveData_GS2AnimationTemplate::Update(const float fTimeStep)
{
    if (m_pxAnimation == NULL) {

        ASURA_ASSERT(false, "No animation to use when updating move-data.");
        return false;
    }

    m_fTemplateTime += fTimeStep;
    float fTimeRemainder;

    const Axon_Gamescene_AnimTemplate_Entry *pxCurrentEntry = m_pxAnimTemplate->GetCurrentEntry(m_fTemplateTime, m_xMetaTagContext, fTimeRemainder);
    if (pxCurrentEntry != NULL && pxCurrentEntry != m_pxCurrentEntry) {


        m_pxCurrentEntry = pxCurrentEntry;

        if (!PlayAnimForEntry(*m_pxCurrentEntry, fTimeRemainder, *m_pxAnimation)) {

            return false;
        }
    }

    if (m_bWaitForCompletion) {


        const Asura_AnimationController_Animation *pxAnimationController = m_pxAnimation->GetControllerAnimationFromHash(m_uControllerAnimationHash);
        if (pxAnimationController == NULL) {

            ASURA_ASSERT(false, "Cannot find the required animation for this move.");
            return false;

        } else if (pxAnimationController->IsFinished()) {

            return false;

        } else {

            return true;
        }

    } else {


        return false;
    }
}
// match: 0x00E4B190
void Asura_MoveData_GS2AnimationTemplate::StopLoopedAnims()
{
    bool bDestroyAnims = true;
    const Axon_GS2_AnimSequenceData_Handler *pxGS2AnimHandler = m_xOwner.GetAnimSequenceHandler();

    if (pxGS2AnimHandler != NULL && !pxGS2AnimHandler->ShouldDestroyAnimsWhenFinished()) {

        bDestroyAnims = false;
    }

    if (pxGS2AnimHandler != NULL && pxGS2AnimHandler->IsNewAnimRequired()) {

        bDestroyAnims = false;
    }

    if (bDestroyAnims) {



        Asura_AnimationController_Animation *pxAnimationController = GetAnimationController();
        if (pxAnimationController != NULL) {

            const float fTweenOutTime = (m_pxCurrentEntry != NULL) ? m_pxCurrentEntry->GetTweenOutTime() : 0.0f;

            Asura_AnimationBlend *pxPreviousBlend = pxAnimationController->GetBlendToPreviousController();
            if (fTweenOutTime > 0.0f && pxPreviousBlend != NULL) {

                Asura_AnimationBlend_TweenOut *pxTweenOut = new Asura_AnimationBlend_TweenOut(fTweenOutTime);
                pxTweenOut->SetWeight(pxPreviousBlend->GetWeight());
                pxTweenOut->SetTweenOutImmediately();
                pxAnimationController->ReplaceBlendToPreviousController(pxTweenOut);
                pxAnimationController->SetControllerFlags((pxAnimationController->GetControllerFlags() | 8) & ~(AACA_FLAG_LOOPED | 2));

            } else {

                pxAnimationController->SetLooped(false);
                pxAnimationController->SetControllerFlags(pxAnimationController->GetControllerFlags() | 2);
                pxAnimationController->Stop();
            }
        }
    }
}


// match: 0x00E4B5D0
bool Asura_MoveData_GS2AnimationTemplate::CalculateMovementOffset(const float fParametricTimer, Asura_AVector3 *pxPosition, Asura_Quat *pxOrientation) const
{
    if (m_pxAnimTemplate != NULL) {

        const float fTemplateTime = fParametricTimer * m_fTemplateDuration;
        Asura_Vector_3 xPosition;
        Asura_Quat xOrientQ;
        if (m_pxAnimTemplate->GetMovementOffset(fTemplateTime, m_xMetaTagContext, xPosition, xOrientQ)) {

            if (pxPosition != NULL) {

                *pxPosition = xPosition;
            }
            if (pxOrientation != NULL) {

                *pxOrientation = xOrientQ;
            }
            return true;
        }
    }

    return false;
}

// match: 0x00E4B730
bool Asura_MoveData_GS2AnimationTemplate::CalculateVelocity(const float fParametricTimer, Asura_AVector3 &xVelocity) const
{
    if (m_pxAnimTemplate != NULL) {

        const float fTemplateTime = fParametricTimer * m_fTemplateDuration;
        Asura_Vector_3 xVelocityNA;
        if (m_pxAnimTemplate->GetMovementVelocity(fTemplateTime, m_xMetaTagContext, xVelocityNA)) {

            xVelocity = xVelocityNA;
            return true;
        }
    }

    return false;
}


// match: 0x00E4B830
bool Asura_MoveData_GS2AnimationTemplate::CalculateAngularVelocity(const float fParametricTimer, Asura_AVector3 &xAxis, float &fAngle) const
{
    if (m_pxAnimTemplate != NULL) {

        const float fTemplateTime = fParametricTimer * m_fTemplateDuration;
        Asura_Vector_3 xAxisNA;
        if (m_pxAnimTemplate->GetAngularVelocity(fTemplateTime, m_xMetaTagContext, xAxisNA, fAngle)) {

            xAxis = xAxisNA;
            return true;
        }
    }

    return false;
}
// match: 0x00E4B930
float Asura_MoveData_GS2AnimationTemplate::GetAnimationDuration() const
{
    return m_fTemplateDuration;
}
// match: 0x00E4B970
float Asura_MoveData_GS2AnimationTemplate::GetParametricTimer() const
{
    if (m_fTemplateDuration > 0.0f) {

        return m_fTemplateTime / m_fTemplateDuration;

    } else {

        return 0.0f;
    }
}

// match: 0x00E4B9E0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_MoveData_GS2AnimationTemplate::PlayAnimForEntry(const Axon_Gamescene_AnimTemplate_Entry &xEntry, const float fTimeRemainder, Asura_Animation &xAnimation)
{


    Asura_AnimationBlend_Tween *pxBlend = NULL;
    float fTweenInTime = xEntry.GetTweenInTime();
    if (xEntry.GetTweenType() == Axon_Gamescene_AnimTemplate_Entry::TT_ANIMATED) {

        pxBlend = new Asura_AnimationBlend_AnimatedTween(fTweenInTime, 0.0f, false);

    } else if (xEntry.GetTweenType() == Axon_Gamescene_AnimTemplate_Entry::TT_STANDARD) {

        pxBlend = new Asura_AnimationBlend_Tween(fTweenInTime, 0.0f, false);
        if (pxBlend != NULL) {

            pxBlend->SetPlayOnStateIn(true);
        }
    }
    else if (xEntry.GetTweenType() == Axon_Gamescene_AnimTemplate_Entry::TT_SECONDARY) {

        pxBlend = new Asura_AnimationBlend_Secondary(
            Asura_Random::GetFloat(xEntry.GetMinBlendWeight(), xEntry.GetMaxBlendWeight()),
            fTweenInTime,
            0.0f);

    } else {


        fTweenInTime = 0.0f;
        pxBlend = new Asura_AnimationBlend_Tween(fTweenInTime, false);
        if (pxBlend != NULL) {

            pxBlend->SetPlayOnStateIn(true);
        }
    }
    if (pxBlend != NULL && fTweenInTime == 0.0f) {


        pxBlend->SetWeight(1.0f);
    }

    pxBlend->SetTweenInCurveType(xEntry.GetTweenInCurve());
    pxBlend->SetTweenOutCurveType(xEntry.GetTweenOutCurve());

    Axon_GS2_AnimSequenceData_Handler *pxGS2AnimHandler = m_xOwner.GetAnimSequenceHandler();


    unsigned int uAnimFlags = 13u;
    if (xEntry.ShouldLoop()) {

        uAnimFlags |= AACA_FLAG_LOOPED;
    }
    if (xEntry.ShouldPlayBackwards()) {

        uAnimFlags |= 0x20000;
    }
    if (xEntry.ShouldPlayMirrored()) {

        uAnimFlags |= 0x40000;
    }
    if (!m_bDontCalculateVelocity) {



        uAnimFlags |= 0xB400000;
    }
    if (!m_bDontCalculateAngularVelocity) {



        uAnimFlags |= 0xD800000;
    }





    Asura_AnimationController_Group *pxParentGroup = (pxGS2AnimHandler != NULL) ? pxGS2AnimHandler->GetGamesceneAnimGroup(true) : NULL;
    m_uAnimHash = xEntry.CalcAnimHashIDToPlay(m_xMetaTagContext, m_xOwner.GetGuid());

    Asura_AnimationController_Animation *pxAACA = xAnimation.CreateControllerAnimation(uAnimFlags, m_uAnimPriority, m_uAnimHash, pxBlend, pxParentGroup);
    if (pxAACA != NULL) {


        const Asura_Hierarchy_Anim *pxHierarchyAnim = pxAACA->GetAnimation();
        if (pxHierarchyAnim != NULL) {

            const float fAnimDuration = pxHierarchyAnim->GetDuration();
            if (fAnimDuration > 0.0f) {

                float fParametricStartTime = fTimeRemainder / fAnimDuration;



                while (fParametricStartTime > 1.0f) { fParametricStartTime -= 1.0f; }
                pxAACA->SetParametricTimer(fParametricStartTime, true);
            }
            m_uControllerAnimationHash = pxAACA->GetControllerHash();

        } else {

            xAnimation.DestroyController(pxAACA->GetControllerHash());
            m_uControllerAnimationHash = 0u;
            return false;
        }


        if (m_pxParentMove == NULL) {

            ASURA_ASSERT(false, "\"m_pxParentMove\" has not been set when using animation move-data, something's gone wrong here.");

        } else {

            const Asura_Movement_System &xMovementSystem = m_pxParentMove->GetParentSystem();
            const unsigned int uOwnerGuid = xMovementSystem.GetOwnerGuid();
            Asura_FacialAnimation_AnimationHandler *pxFacialAnimationHandler = Asura_FacialAnimation_System::FindAnimationHandler(uOwnerGuid);


            if (pxFacialAnimationHandler != NULL) {

                Asura_FacialAnimation_FaceAnimation *pxFaceAnimation = Asura_FacialAnimation_System::FindFaceAnimation(m_uAnimHash);

                if (pxFaceAnimation != NULL) {

                    pxFacialAnimationHandler->PlayFaceAnimation(m_uAnimHash, false);
                }
            }
        }




        Asura_AnimationBlend *pxBlendToPrevious = pxAACA->GetBlendToPreviousController();
        if (pxBlendToPrevious != NULL) {

            Asura_AnimationController *pxPreviousAAC = pxBlendToPrevious->GetPreviousController();
            if (pxPreviousAAC != NULL) {





                pxPreviousAAC->SetControllerFlags(pxPreviousAAC->GetControllerFlags() & 0xFE3FFFFF);
            }
        }

        return true;

    } else {


        m_uControllerAnimationHash = 0u;
        ASURA_ASSERTF(false, "Failed to create animation for hash-ID %08X.", m_uAnimHash);
        return false;
    }
}
