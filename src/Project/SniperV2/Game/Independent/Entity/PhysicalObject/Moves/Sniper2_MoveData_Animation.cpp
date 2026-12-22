#include "Entity/PhysicalObject/Moves/Sniper2_MoveData_Animation.h"
#include "Actor/Sniper2_Actor_AnimationHandler.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/Sniper2_AnimationBlend.h"
#include "Animation/Sniper2_AnimFlags.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Core/Sniper2_Maths.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Asura_Moves.h"
#include "FacialAnimation/Asura_FacialAnimation_AnimationHandler.h"
#include "FacialAnimation/Asura_FacialAnimation_Face.h"
#include "FacialAnimation/Asura_FacialAnimation_FaceAnimation.h"
#include "FacialAnimation/Asura_FacialAnimation_System.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"

// data: 0x01A34F38
static float dbg_fRelaxedAnimMaxTimer = 0.5f;
// data: 0x01A34F3C
static float dbg_fDefaultDirectionBlendTweenTime = 0.2f;
// data: 0x01A34F40
static bool dbg_bSupportRelaxedAnim = true;
// data: 0x01E6461C
static float dbg_fRelaxedAnimMinTimer = 0.0f;

const unsigned int uMOVE_WITH_RELAXED_ANIM_GROUP_HASH = 0xAC1BFD49;





























// match: 0x01597070
Sniper2_MoveData_Animation::Sniper2_MoveData_Animation(Sniper2_ClientEntity_Actor &xOwner, const unsigned int uAnimHash, const unsigned int uFlags, const unsigned int uPriority, const unsigned int uControllerGroupHash)
    : Asura_MoveData_Animation(uAnimHash, uFlags, uPriority, uControllerGroupHash), m_xOwnerActor(xOwner), m_bAlwaysReCalculateFinalMovementOffset(false), m_bPlayInMovementGroup(false), m_uRelaxedAnimController(0u), m_fRelaxedFlagStartParametric(0.0f), m_fRelaxedFlagEndParametric(1.0f) {
}
// match: 0x01597260
void Sniper2_MoveData_Animation::Reset()
{
    m_uRelaxedAnimController = 0u;
    m_fRelaxedFlagStartParametric = 0.0f;
    m_fRelaxedFlagEndParametric = 1.0f;

    Asura_MoveData_Animation::Reset();
}




// match: 0x015972F0
bool Sniper2_MoveData_Animation::Start(const bool bLoopAtEnd, Asura_Animation &xAnimation)
{
    Asura_AnimationController_Group *pxParentGroup = xAnimation.GetControllerGroupFromHash(m_uControllerGroupHash);
    Sniper2_Actor_AnimationHandler *pxAnimHandler = static_cast<Sniper2_Actor_AnimationHandler *>(m_xOwnerActor.GetAnimationHandler());

    float fTweenInDuration = m_fTweenInDuration;
    float fTweenOutDuration = m_fTweenOutDuration;
    unsigned int uPriority = m_uAnimPriority;
    bool bLeaveAnimAtEnd = m_bLeaveAnimAtEnd;

    unsigned int uRelaxedAnimHash = 0u;
    float fRelaxedFlagStartParametric = 0.0f;
    float fRelaxedFlagEndParametric = 1.0f;

    if (dbg_bSupportRelaxedAnim) {

        const Asura_Hierarchy_Anim *pxHierarchyAnim = Asura_Animation_System::GetAnimByHash(m_uAnimHash);
        if (pxHierarchyAnim != NULL) {


            if (pxHierarchyAnim->GetPositionOfFlagStart(SNIPER2_ANIMFLAG_RELAXED, fRelaxedFlagStartParametric) && pxHierarchyAnim->GetPositionOfFlagEnd(SNIPER2_ANIMFLAG_RELAXED, fRelaxedFlagEndParametric)) {

                const Sniper2_Actor_AnimStateData *pxStateData = GetCurrentAnimStateOverride();

                if (pxStateData == NULL || !pxStateData->GetWeaponLoweredAnimHash()) {

                    if (pxAnimHandler != NULL) {

                        pxStateData = pxAnimHandler->GetCurrentAnimStateData();
                    }
                }

                uRelaxedAnimHash = (pxStateData != NULL) ? pxStateData->GetWeaponLoweredAnimHash() : 0u;
            }
        }
    }

    if (m_bPlayInMovementGroup) {





        ASURA_ASSERT(m_bLeaveAnimAtEnd, "Must leave the animation at the end if playing in the movement group.");
        if (pxAnimHandler != NULL) {

            pxAnimHandler->RecreateStatesGroup(m_fTweenInDuration, false, m_bAnimatedTween);

            pxParentGroup = xAnimation.GetControllerGroupFromHash(pxAnimHandler->GetStatesGroupHash());
            pxAnimHandler->SetMoveForcedTweenTime(m_fTweenOutDuration);
            pxAnimHandler->SetMoveForcedSync(false);

            fTweenInDuration = 0.0f;
            fTweenOutDuration = 0.0f;
            uPriority = SNIPER2_AAPC_STATES_GROUP;
            bLeaveAnimAtEnd = true;

            if (pxParentGroup != NULL) {

                const Sniper2_Actor_AnimStateData *pxStateData = GetCurrentAnimStateOverride();

                if (pxStateData == NULL)
                {
                    pxStateData = pxAnimHandler->GetCurrentAnimStateData();
                }


                pxAnimHandler->UpdateWeaponHoldAndLoweredAnims(pxStateData, pxParentGroup, uRelaxedAnimHash != 0u);
            }
        }
    }
    else if (uRelaxedAnimHash != 0u) {





        Sniper2_AnimationBlend_TweenInUseGroup *pxGroupBlend = new Sniper2_AnimationBlend_TweenInUseGroup(fTweenInDuration,
            fTweenOutDuration, false, m_bAnimatedTween, m_bAnimatedTween, false);
        if (pxGroupBlend != NULL && !m_bAnimatedTween) {

            pxGroupBlend->SetPlayOnStateIn(true);
        }


        unsigned int uFlags = 15u;



        Asura_AnimationController_Group *pxGroup = xAnimation.CreateControllerGroup(uMOVE_WITH_RELAXED_ANIM_GROUP_HASH, uFlags, uPriority, pxGroupBlend, pxParentGroup);

        if (pxGroup != NULL) {


            pxGroup->SetName("Move With Relaxed Anim Group");


            pxParentGroup = pxGroup;


            if (pxAnimHandler != NULL) {

                const Sniper2_Actor_AnimStateData *pxStateData = GetCurrentAnimStateOverride();

                if (pxStateData == NULL)
                {
                    pxStateData = pxAnimHandler->GetCurrentAnimStateData();
                }

                pxAnimHandler->UpdateWeaponHoldAndLoweredAnims(pxStateData, pxGroup, true);
            }


            fTweenInDuration = 0.0f;
            fTweenOutDuration = 0.0f;
            uPriority = SNIPER2_AAPC_STATES_GROUP;
            bLeaveAnimAtEnd = true;

        } else {


            uRelaxedAnimHash = 0u;
            delete pxGroupBlend;
        }
    }


    Asura_AnimationBlend_Tween *pxBlend = m_bAnimatedTween ? new Asura_AnimationBlend_AnimatedTween(fTweenInDuration, fTweenOutDuration, false)
        : new Asura_AnimationBlend_Tween(fTweenInDuration, fTweenOutDuration, false);
    if (pxBlend != NULL && !m_bAnimatedTween) {

        pxBlend->SetPlayOnStateIn(true);
    }
    unsigned int uModifiedFlags = m_uAnimFlags | 1;

    if (!m_bDontCalculateVelocity)
    {
        uModifiedFlags |= 0x1400000;
    }
    if (!m_bDontCalculateAngularVelocity)
    {
        uModifiedFlags |= 0x1800000;
    }

    if (bLoopAtEnd)
    {
        uModifiedFlags |= AACA_FLAG_LOOPED;
    }


    if (m_fTweenOutDuration <= 0.0f && !bLoopAtEnd && !bLeaveAnimAtEnd) {

        uModifiedFlags |= 2;

    } else {

        uModifiedFlags |= 8;
    }


    Asura_AnimationController_Animation *pxAnimationController = xAnimation.CreateControllerAnimation(uModifiedFlags, uPriority, m_uAnimHash, pxBlend, pxParentGroup);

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


        if (m_fParametricStartTime > 0.0f)
        {
            pxAnimationController->SetParametricTimer(m_fParametricStartTime, true);
        }
        if (m_bAnimatedTween)
        {
            pxAnimationController->Play();
        }


        if (uRelaxedAnimHash != 0u) {


            const unsigned int uRelaxedFlags = 0x8000D;
            const float fMin = dbg_fRelaxedAnimMinTimer;
            const float fMax = dbg_fRelaxedAnimMaxTimer;
            const float fTimer = (fMax - fMin) * Asura_Random::GetFloat(0.0f, 1.0f) + fMin;
            Asura_AnimationBlend *pxRelaxedBlend = new Asura_AnimationBlend(0.0f);


            Asura_AnimationController_Animation *pxRelaxedController = xAnimation.CreateControllerAnimation(uRelaxedFlags, SNIPER2_AAPC_WEAPON_HOLD_ANIM, uRelaxedAnimHash, pxRelaxedBlend, pxParentGroup);
            if (pxRelaxedController != NULL) {

                pxRelaxedController->SetParametricTimer(fTimer, true);
                pxRelaxedController->SetParametricEndTime(fTimer);
                pxRelaxedController->Play();

                m_uRelaxedAnimController = pxRelaxedController->GetControllerHash();
                m_fRelaxedFlagStartParametric = fRelaxedFlagStartParametric;
                m_fRelaxedFlagEndParametric = fRelaxedFlagEndParametric;
            }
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



        m_pxAnimation = &xAnimation;
        m_uControllerAnimationHash = pxAnimationController->GetControllerHash();

        ChangeState(Asura_MoveData::STARTING);
        return true;
    }
}

// match: 0x01598080
bool Sniper2_MoveData_Animation::Update(const float fTimeStep)
{
    bool bUpdating = Asura_MoveData_Animation::Update(fTimeStep);

    if (bUpdating && m_bPlayInMovementGroup && m_bAnimatedTween) {



        const Asura_AnimationController_Animation *pxAnimController = GetAnimationController();
        if (pxAnimController != NULL) {

            bUpdating = pxAnimController->GetTimeUntilFinished() - m_fTweenOutDuration > 0.0f;
        }
    }

    if (m_uRelaxedAnimController != 0u) {




        Asura_AnimationController_Animation *pxRelaxedController = (m_pxAnimation != NULL) ? m_pxAnimation->GetControllerAnimationFromHash(m_uRelaxedAnimController) : NULL;

        if (pxRelaxedController != NULL) {

            Asura_AnimationBlend *pxRelaxedBlend = pxRelaxedController->GetBlendToPreviousController();
            if (pxRelaxedBlend != NULL) {

                const Asura_AnimationController_Animation *pxAnimController = GetAnimationController();
                if (pxAnimController != NULL) {

                    const float fParametricTimer = pxAnimController->GetParametricTimer();
                    float fWeight = 1.0f;
                    if (fParametricTimer < m_fRelaxedFlagStartParametric) {

                        fWeight = fParametricTimer / m_fRelaxedFlagStartParametric;

                    } else if (fParametricTimer > m_fRelaxedFlagEndParametric) {

                        fWeight = (1.0f - fParametricTimer) / (1.0f - m_fRelaxedFlagEndParametric);
                    }

                    pxRelaxedBlend->SetWeight(fWeight);
                }
            }
        }
    }

    return bUpdating;
}
// match: 0x015982D0
void Sniper2_MoveData_Animation::StopLoopedAnims()
{
    Asura_AnimationController_Animation *pxAnimationController = GetAnimationController();


    if (pxAnimationController != NULL && (pxAnimationController->GetControllerFlags() & AACA_FLAG_LOOPED) != 0) {

        Asura_AnimationBlend *pxBlend = pxAnimationController->GetBlendToPreviousController();
        if (pxBlend == NULL) { return; }
        if (!pxBlend->IsTween()) { return; }

        Asura_AnimationBlend_Tween *pxTween = static_cast<Asura_AnimationBlend_Tween *>(pxBlend);

        const float fTweenOutDuration = pxTween->GetTweenOutDuration();
        if (fTweenOutDuration <= 0.0f) {

            pxAnimationController->Stop();

        } else {

            const float fParametricTime = pxAnimationController->GetParametricTimer();
            const float fAnimDuration = pxAnimationController->GetDuration();
            const float fActualTime = fParametricTime * fAnimDuration;


            const float fTargetParametric = (fActualTime + (m_bAnimatedTween ? fTweenOutDuration : 0.0f)) / fAnimDuration;
            pxAnimationController->SetParametricTargetTime(fTargetParametric);
        }
    }
}


// match: 0x01598470
void Sniper2_MoveData_Animation::SetHoldStateOverride(Sniper2_MovementSpeed eSpeed, Sniper2_AimingState eAimingState, Sniper2_MovementState eMovementState, unsigned int uRegion, unsigned int uAnimIndex)
{
    m_xHoldStateOverrideData.m_eMovementSpeed = eSpeed;
    m_xHoldStateOverrideData.m_eAimingState = eAimingState;
    m_xHoldStateOverrideData.m_eMovementState = eMovementState;
    m_xHoldStateOverrideData.m_uRegion = uRegion;
    m_xHoldStateOverrideData.m_uAnimIndex = uAnimIndex;

    m_xHoldStateOverrideData.m_bUseOverride = true;
}

// match: 0x015984F0
const Sniper2_Actor_AnimStateData *Sniper2_MoveData_Animation::GetCurrentAnimStateOverride() const
{

    if (m_xHoldStateOverrideData.m_bUseOverride) {

        const Sniper2_Actor_AnimationHandler *pxAnimHandler = static_cast<const Sniper2_Actor_AnimationHandler *>(m_xOwnerActor.GetAnimationHandler());
        const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = m_xOwnerActor.GetCurrentWeapon();



        if (pxAnimHandler != NULL && pxWeapon != NULL) {

            return pxAnimHandler->GetAnimStateData(pxWeapon->GetItemBlueprintHash(),
                m_xHoldStateOverrideData.m_eAimingState,
                m_xHoldStateOverrideData.m_eMovementState,
                m_xHoldStateOverrideData.m_eMovementSpeed,
                m_xHoldStateOverrideData.m_uRegion,
                m_xHoldStateOverrideData.m_uAnimIndex);
        }
    }

    return NULL;
}
// match: 0x01598600
void Sniper2_MoveData_Animation::UpdateTweenData()
{



    if (m_uRelaxedAnimController != 0u && !m_bPlayInMovementGroup) {

        Asura_AnimationController_Animation *pxAACA = GetAnimationController();
        if (pxAACA == NULL) { return; }


        Asura_AnimationController_Group *pxParentGroup = (m_pxAnimation != NULL) ? m_pxAnimation->GetControllerGroupFromHash(pxAACA->GetParentControllerHash()) : NULL;
        if (pxParentGroup == NULL) { return; }

        Asura_AnimationBlend *pxBlend = pxParentGroup->GetBlendToPreviousController();
        if (pxBlend == NULL) { return; }
        if (!pxBlend->IsTween()) { return; }

        Asura_AnimationBlend_Tween *pxTween = static_cast<Asura_AnimationBlend_Tween *>(pxBlend);

        pxTween->ChangeTweenDuration(m_fTweenInDuration, m_fTweenOutDuration);

    } else {

        Asura_MoveData_Animation::UpdateTweenData();
    }
}
















// match: 0x01598760
Sniper2_MoveData_BlendedAnimation::Sniper2_MoveData_BlendedAnimation(Sniper2_ClientEntity_Actor &xOwner, const Asura_Blueprint &xAnimBlendTemplateBlueprint, const unsigned int uFlags, const unsigned int uPriority, const unsigned int uControllerGroupHash)
    : Sniper2_MoveData_Animation(xOwner, 0u, uFlags, uPriority, uControllerGroupHash), m_uNumBlendRegions(0u), m_fBlendAngle(0.0f), m_uCurrentAnimBlendRegion(0xFFFFFFFF), m_uCurrentACWAnimIndex(0xFFFFFFFF), m_uLastAnimBlendRegion(0xFFFFFFFF)
{
    m_bAlwaysReCalculateFinalMovementOffset = true;

    for (unsigned int uItr = 0u; uItr < SNIPER2_MOVEDATA_MAX_BLEND_REGIONS; uItr++) {

        m_auNumAnims[uItr] = 0u;
        m_afTweenAngleACW[uItr] = 0.0f;
        m_afTweenAngleCW[uItr] = 0.0f;
        for (unsigned int uAnimItr = 0u; uAnimItr < SNIPER2_MOVEDATA_MAX_ANIMS_PER_REGION; uAnimItr++) {

            m_aauTweenOnAnimFlags[uItr][uAnimItr] = 0u;
            m_aauAnimHash[uItr][uAnimItr] = 0u;
            m_aafAngle[uItr][uAnimItr] = 0.0f;
        }
    }

    m_auMoveAnimAACAHash[0] = 0u;
    m_auMoveAnimAACAHash[1] = 0u;

    InitialiseFromBlueprint(xAnimBlendTemplateBlueprint);
}
// match: 0x01598B90
void Sniper2_MoveData_BlendedAnimation::Reset()
{
    if (m_pxAnimation != NULL && !m_bLeaveAnimAtEnd) {

        m_pxAnimation->DestroyController(m_auMoveAnimAACAHash[0]);
        m_pxAnimation->DestroyController(m_auMoveAnimAACAHash[1]);
    }

    m_pxAnimation = NULL;
    m_auMoveAnimAACAHash[0] = 0u;
    m_auMoveAnimAACAHash[1] = 0u;

    ChangeState(Asura_MoveData::WAITING);
}
// match: 0x01598C60
bool Sniper2_MoveData_BlendedAnimation::Start(const bool bLoopAtEnd, Asura_Animation &xAnimation)
{
    m_bLoopAtEnd = bLoopAtEnd;
    m_pxAnimation = &xAnimation;

    ASURA_ASSERT(m_fTweenOutDuration <= 0.0f || m_bAnimatedTween || !m_bLeaveAnimAtEnd, "Blended moves with non-animated tween-outs and leave anim at end don't work, they leave the second blended anim hanging around!");

    UpdateBlends();


    xAnimation.Update(-1.0f, true);

    ChangeState(Asura_MoveData::STARTING);
    return true;
}
// match: 0x01598D80
bool Sniper2_MoveData_BlendedAnimation::Update(const float fTimeStep)
{
    if (m_pxAnimation == NULL) {

        ASURA_ASSERT(false, "No animation to use when updating move-data.");
        return false;

    } else {

        UpdateBlends();


        m_pxAnimation->Update(fTimeStep, true);

        if (m_bWaitForCompletion) {

            const Asura_AnimationController_Animation *pxAnimationController = m_pxAnimation->GetControllerAnimationFromHash(m_auMoveAnimAACAHash[0]);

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
}
// match: 0x01598F40
void Sniper2_MoveData_BlendedAnimation::StopLoopedAnims()
{
    if (m_pxAnimation != NULL) {

        for (unsigned int uItr = 0u; uItr < 2u; uItr++) {

            Asura_AnimationController_Animation *pxAnimationController = m_pxAnimation->GetControllerAnimationFromHash(m_auMoveAnimAACAHash[uItr]);


            if (pxAnimationController != NULL && (pxAnimationController->GetControllerFlags() & AACA_FLAG_LOOPED) != 0) {

                Asura_AnimationBlend *pxBlend = pxAnimationController->GetBlendToPreviousController();
                if (pxBlend == NULL) { return; }
                if (!pxBlend->IsTween()) { return; }

                Asura_AnimationBlend_Tween *pxTween = static_cast<Asura_AnimationBlend_Tween *>(pxBlend);

                const float fTweenOutDuration = pxTween->GetTweenOutDuration();
                if (fTweenOutDuration <= 0.0f) {

                    pxAnimationController->Stop();

                } else {

                    const float fParametricTime = pxAnimationController->GetParametricTimer();
                    const float fAnimDuration = pxAnimationController->GetDuration();
                    const float fActualTime = fParametricTime * fAnimDuration;


                    const float fTargetParametric = (fActualTime + m_bAnimatedTween ? fTweenOutDuration : 0.0f) / fAnimDuration;
                    pxAnimationController->SetParametricTargetTime(fTargetParametric);
                }
            }
        }
    }
}






// match: 0x01599140
bool Sniper2_MoveData_BlendedAnimation::CalculateMovementOffset(const float fParametricTimer, Asura_AVector3 *pxPosition, Asura_Quat *pxOrientation) const
{
    const Asura_Hierarchy_Skin *pxHierachySkin = GetHierarchySkin();
    if (m_pxAnimation == NULL || pxHierachySkin == NULL) {

        ASURA_ASSERT(false, "invalid Skin/Anim in the move.");
        return false;
    }
    Asura_Vector_3 axPos[2];
    Asura_Quat axOri[2];
    for (unsigned int uItr = 0u; uItr < 2u; uItr++) {

        const Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_auMoveAnimAACAHash[uItr]);
        const Asura_Hierarchy_Anim *pxHierarchyAnim = (pxAACA == NULL) ? NULL : pxAACA->GetAnimation();
        if (pxHierarchyAnim == NULL) {

            ASURA_ASSERT(false, "Cannot find the required animation for this move.");
            return false;
        }

        if (!pxHierarchyAnim->GetMovementOffset(pxHierachySkin, fParametricTimer, &axPos[uItr], &axOri[uItr], false)) {

            return false;
        }
    }

    if (pxPosition != NULL) {

        axPos[0].Lerp(axPos[1], m_fCurrentBlendDir);
        *pxPosition = axPos[0];
    }
    if (pxOrientation != NULL) {

        pxOrientation->Slerp(axOri[0], axOri[1], m_fCurrentBlendDir);
    }
    return true;
}

// match: 0x015996A0
bool Sniper2_MoveData_BlendedAnimation::CalculateVelocity(const float fParametricTimer, Asura_AVector3 &xVelocity) const
{
    const Asura_Hierarchy_Skin *pxHierachySkin = GetHierarchySkin();
    if (m_pxAnimation == NULL || pxHierachySkin == NULL) {

        ASURA_ASSERT(false, "invalid Skin/Anim in the move.");
        return false;
    }
    Asura_Vector_3 axVel[2];
    for (unsigned int uItr = 0u; uItr < 2u; uItr++) {

        const Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_auMoveAnimAACAHash[uItr]);
        const Asura_Hierarchy_Anim *pxHierarchyAnim = (pxAACA == NULL) ? NULL : pxAACA->GetAnimation();
        if (pxHierarchyAnim == NULL) {

            ASURA_ASSERT(false, "Cannot find the required animation for this move.");
            return false;
        }

        if (!pxHierarchyAnim->GetVelocity(pxHierachySkin, fParametricTimer, GetAnimationDuration(), &axVel[uItr], false, false)) {

            return false;
        }
    }

    const Asura_AnimationController_Animation *pxFirstAACA = m_pxAnimation->GetControllerAnimationFromHash(m_auMoveAnimAACAHash[0]);
    const Asura_AnimationBlend *pxDirBlend = (pxFirstAACA != NULL) ? pxFirstAACA->GetBlendToNextController() : NULL;
    if (pxDirBlend != NULL && pxDirBlend->GetSlerpVelocity()) {


        Asura_AVector3 xNormFrom(axVel[0]);
        Asura_AVector3 xNormTo(axVel[1]);
        const float fFromMag = xNormFrom.NormaliseReturningMagnitude();
        float fToMag = xNormTo.NormaliseReturningMagnitude();
        fToMag = Asura_Maths::Lerp(fFromMag, fToMag, m_fCurrentBlendDir);
        Asura_Quat xRot;
        Asura_AVector3 xAxis;
        xRot.RotationFromAToB(xNormFrom, xNormTo);
        float fAngle = xRot.ToRotation(xAxis);
        fAngle *= m_fCurrentBlendDir;
        xRot.FromRotation(fAngle, xAxis);
        xVelocity = xRot.RotateVector(xNormFrom);
        xVelocity *= fToMag;

    } else {

        axVel[0].Lerp(axVel[1], m_fCurrentBlendDir);
        xVelocity = axVel[0];
    }

    return true;
}


// match: 0x01599FE0
bool Sniper2_MoveData_BlendedAnimation::CalculateAngularVelocity(const float fParametricTimer, Asura_AVector3 &xAxis, float &fAngle) const
{
    const Asura_Hierarchy_Skin *pxHierachySkin = GetHierarchySkin();
    if (m_pxAnimation == NULL || pxHierachySkin == NULL) {

        ASURA_ASSERT(false, "invalid Skin/Anim in the move.");
        return false;
    }
    Asura_Vector_3 axAxis[2];
    float afAngSpeed[2];
    for (unsigned int uItr = 0u; uItr < 2u; uItr++) {

        const Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_auMoveAnimAACAHash[uItr]);
        const Asura_Hierarchy_Anim *pxHierarchyAnim = (pxAACA != NULL) ? pxAACA->GetAnimation() : NULL;
        if (pxHierarchyAnim == NULL) {

            ASURA_ASSERT(false, "Cannot find the required animation for this move.");
            return false;
        }

        if (!pxHierarchyAnim->GetAngularVelocity(fParametricTimer, GetAnimationDuration(), &axAxis[uItr], &afAngSpeed[uItr], false, false)) {

            return false;
        }
        axAxis[uItr] *= afAngSpeed[uItr];
    }

    xAxis.Lerp(Asura_AVector3(axAxis[0]), Asura_AVector3(axAxis[1]), m_fCurrentBlendDir);
    fAngle = xAxis.NormaliseReturningMagnitude();
    return true;
}
// match: 0x0159A2F0
const Asura_AnimationController_Animation *Sniper2_MoveData_BlendedAnimation::GetAnimationController() const
{
    if (m_pxAnimation == NULL) {

        return NULL;

    } else {

        return m_pxAnimation->GetControllerAnimationFromHash(m_auMoveAnimAACAHash[0]);
    }
}
// match: 0x0159A370
Asura_AnimationController_Animation *Sniper2_MoveData_BlendedAnimation::GetAnimationController()
{
    if (m_pxAnimation == NULL) {

        return NULL;

    } else {

        return m_pxAnimation->GetControllerAnimationFromHash(m_auMoveAnimAACAHash[0]);
    }
}
// match: 0x0159A3F0
const Asura_Hierarchy_Anim *Sniper2_MoveData_BlendedAnimation::GetHierarchyAnim() const
{
    if (HasValidAnimation()) {

        return Asura_Animation_System::GetAnimByHash(m_aauAnimHash[0][0]);

    } else {

        return NULL;
    }
}
// match: 0x0159A480
void Sniper2_MoveData_BlendedAnimation::InitialiseFromBlueprint(const Asura_Blueprint &xAnimBlendTemplateBlueprint)
{
    Sniper2_Blueprint_ParameterEnumerator_MoveData_BlendedAnimation_Region xRegionEnumerator(xAnimBlendTemplateBlueprint, m_afTweenAngleACW, m_afTweenAngleCW);
    m_uNumBlendRegions = xAnimBlendTemplateBlueprint.EnumerateParameters("Region.", 2u, xRegionEnumerator);
    ASURA_ASSERT(m_uNumBlendRegions < SNIPER2_MOVEDATA_MAX_BLEND_REGIONS, "Too many blend regions in state blueprint");
    if (m_uNumBlendRegions >= SNIPER2_MOVEDATA_MAX_BLEND_REGIONS) {

        m_uNumBlendRegions = SNIPER2_MOVEDATA_MAX_BLEND_REGIONS;
    }
    for (unsigned int uRegionItr = 0u; uRegionItr < m_uNumBlendRegions; uRegionItr++) {

        Sniper2_Blueprint_ParameterEnumerator_MoveData_BlendedAnimation_Anim xAnimEnumerator(xAnimBlendTemplateBlueprint, uRegionItr, m_aauTweenOnAnimFlags[0], m_aauAnimHash[0], m_aafAngle[0]);
        m_auNumAnims[uRegionItr] = xAnimBlendTemplateBlueprint.EnumerateParameters(".Anim.", 2u, xAnimEnumerator);
    }
}
// match: 0x0159AAB0
void Sniper2_MoveData_BlendedAnimation::UpdateBlends()
{
    if (m_uNumBlendRegions > 0u) {

        unsigned int uNumInRegions = 0u;
        int iCurrentRegionIndex = -1;
        int iLastRegionIndex = -1;
        int aiInRegion[2];
        int aiInRegionACWAnimIndex[2];
        float afInRegionParametric[2];
        bool bInTweenRegion[2];

        for (unsigned int uRegionIndexItr = 0u; uRegionIndexItr < 2u; uRegionIndexItr++) {

            aiInRegion[uRegionIndexItr] = -1;
            aiInRegionACWAnimIndex[uRegionIndexItr] = -1;
            afInRegionParametric[uRegionIndexItr] = 0.0f;
            bInTweenRegion[uRegionIndexItr] = false;
        }

        for (unsigned int uRegionItr = 0u; uRegionItr < m_uNumBlendRegions && uNumInRegions < 2u; uRegionItr++) {

            if (m_auNumAnims[uRegionItr] > 1u && Sniper2_Maths::IsAngleInRange(m_fBlendAngle, m_aafAngle[uRegionItr][0], m_aafAngle[uRegionItr][m_auNumAnims[uRegionItr] - 1], NULL)) {

                bInTweenRegion[uNumInRegions] = Sniper2_Maths::IsAngleInRange(m_fBlendAngle, m_afTweenAngleACW[uRegionItr], m_afTweenAngleCW[uRegionItr], NULL);
                if (m_uCurrentAnimBlendRegion == uRegionItr)
                {
                    iCurrentRegionIndex = uNumInRegions;
                }
                if (m_uLastAnimBlendRegion == uRegionItr)
                {
                    iLastRegionIndex = uNumInRegions;
                }
                aiInRegion[uNumInRegions] = uRegionItr;
                for (unsigned int uAnimItr = 1u; uAnimItr < m_auNumAnims[uRegionItr]; uAnimItr++) {

                    float fParametric;
                    if (Sniper2_Maths::IsAngleInRange(m_fBlendAngle, m_aafAngle[uRegionItr][uAnimItr - 1], m_aafAngle[uRegionItr][uAnimItr], &fParametric)) {

                        aiInRegionACWAnimIndex[uNumInRegions] = uAnimItr - 1;
                        afInRegionParametric[uNumInRegions] = fParametric;
                    }
                }
                uNumInRegions++;
            }
        }

        ASURA_ASSERT(!( bInTweenRegion[ 0 ] && bInTweenRegion[ 1 ] ), "Can't be in two tween regions at one, error in movement template blueprint");
        ASURA_ASSERTF(uNumInRegions == 1 || uNumInRegions == 2, "Blended Anim Movement Blueprint not set up correctly we have %d valid regions at angle %.0f", uNumInRegions, Asura_Maths::RadToDeg(m_fBlendAngle));
        bool bTweenFlagPresent = true;
        unsigned int uNextRegionIndex = 0u;
        bool bTweenNow = false;
        float fTweenTime = dbg_fDefaultDirectionBlendTweenTime;
        if (iCurrentRegionIndex < 0) {

            if (m_uCurrentAnimBlendRegion == 0xFFFFFFFF) {

                fTweenTime = m_fTweenInDuration;
            }
            bTweenNow = true;
            if (uNumInRegions == 2u && (iLastRegionIndex == 0 || bInTweenRegion[1])) {

                uNextRegionIndex = 1u;
            }
        }
        else if (uNumInRegions == 2u && bInTweenRegion[1 - iCurrentRegionIndex] && bTweenFlagPresent) {

            bTweenNow = true;
            uNextRegionIndex = 1 - iCurrentRegionIndex;

        } else if (m_uCurrentACWAnimIndex != static_cast<unsigned int>(aiInRegionACWAnimIndex[iCurrentRegionIndex])) {

            bTweenNow = true;
            uNextRegionIndex = iCurrentRegionIndex;
            fTweenTime = 0.0f;
        }

        if (bTweenNow) {

            const unsigned int uAnimACW = m_aauAnimHash[aiInRegion[uNextRegionIndex]][Asura_Maths::Max(aiInRegionACWAnimIndex[uNextRegionIndex], 0)];
            const unsigned int uAnimCW = m_aauAnimHash[aiInRegion[uNextRegionIndex]][aiInRegionACWAnimIndex[uNextRegionIndex] + 1];

            m_fCurrentBlendDir = afInRegionParametric[uNextRegionIndex];
            m_uLastAnimBlendRegion = m_uCurrentAnimBlendRegion;
            m_uCurrentAnimBlendRegion = aiInRegion[uNextRegionIndex];
            m_uCurrentACWAnimIndex = aiInRegionACWAnimIndex[uNextRegionIndex];
            TweenToNewDirectionalAnimGroup(uAnimACW, uAnimCW, fTweenTime);

        } else {

            Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_auMoveAnimAACAHash[0]);
            if (pxAACA != NULL) {

                Asura_AnimationBlend *pxPrevBlend = pxAACA->GetBlendToPreviousController();
                Asura_AnimationBlend *pxDirBlend = pxAACA->GetBlendToNextController();
                if (pxPrevBlend != NULL && pxDirBlend != NULL) {

                    m_fCurrentBlendDir = afInRegionParametric[iCurrentRegionIndex];
                    pxDirBlend->SetWeight(pxPrevBlend->GetBlendWeight() * m_fCurrentBlendDir);
                }
            }
        }
    }



    const Asura_AnimationController_Animation *pxACWAACA = m_pxAnimation->GetControllerAnimationFromHash(m_auMoveAnimAACAHash[0]);
    const Asura_Hierarchy_Anim *pxACWAnim = (pxACWAACA != NULL) ? pxACWAACA->GetAnimation() : NULL;
    float fACWDuration = (pxACWAnim != NULL) ? pxACWAnim->GetDuration() : -1.0f;

    const Asura_AnimationController_Animation *pxCWAACA = m_pxAnimation->GetControllerAnimationFromHash(m_auMoveAnimAACAHash[1]);
    const Asura_Hierarchy_Anim *pxCWAnim = (pxCWAACA != NULL) ? pxCWAACA->GetAnimation() : NULL;
    float fCWDuration = (pxCWAnim != NULL) ? pxCWAnim->GetDuration() : -1.0f;

    float fDuration = (fACWDuration < 0.0f) ? fCWDuration : (fCWDuration < 0.0f) ? fACWDuration : Asura_Maths::Lerp(fACWDuration, fCWDuration, m_fCurrentBlendDir);

    for (unsigned int uDirItr = 0u; uDirItr < 2u; uDirItr++) {

        Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_auMoveAnimAACAHash[uDirItr]);
        if (pxAACA != NULL) {

            ASURA_ASSERT(fDuration >= 0.0f, "Couldn't get a good duration");
            if (fDuration >= 0.0f) {

                pxAACA->SetDuration(fDuration);
            }
        }
    }
}
// match: 0x0159B5E0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_MoveData_BlendedAnimation::TweenToNewDirectionalAnimGroup(const unsigned int uAnimACW, const unsigned int uAnimCW, const float fTweenTime) {
    unsigned int uModifiedFlags = m_uAnimFlags | 1 | 4;

    if (!m_bDontCalculateVelocity)
    {
        uModifiedFlags |= 0x1400000;
    }
    if (!m_bDontCalculateAngularVelocity)
    {
        uModifiedFlags |= 0x1800000;
    }

    if (m_bLoopAtEnd) {

        uModifiedFlags |= AACA_FLAG_LOOPED;

    } else {

        ASURA_ASSERT((uModifiedFlags & AACA_FLAG_LOOPED)==0, "Loop anim flag set, m_bLoopAtEnd not set. Will cause move to end leaving animation playing!");
        uModifiedFlags &= ~AACA_FLAG_LOOPED;
    }


    if (m_fTweenOutDuration <= 0.0f && !m_bLoopAtEnd && !m_bLeaveAnimAtEnd) {

        uModifiedFlags |= 2;

    } else {

        uModifiedFlags |= 8;
    }

    float fParametric = 0.0f;
    Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_auMoveAnimAACAHash[0]);
    if (pxAACA != NULL) {

        fParametric = pxAACA->GetParametricTimer();
    }

    for (unsigned int uDirItr = 0u; uDirItr < 2u; uDirItr++) {

        m_auMoveAnimAACAHash[uDirItr] = 0u;
    }

    Asura_AnimationController_Group *pxParentAACG = m_pxAnimation->GetControllerGroupFromHash(m_uControllerGroupHash);
    for (unsigned int uDirItr = 0u; uDirItr < 2u; uDirItr++) {

        Asura_AnimationBlend *pxBlend;
        if (uDirItr == 0u) {

            pxBlend = m_bAnimatedTween ? new Asura_AnimationBlend_AnimatedTween(fTweenTime, m_fTweenOutDuration, false)
                : new Asura_AnimationBlend_Tween(fTweenTime, m_fTweenOutDuration, false);

        } else {

            pxBlend = new Asura_AnimationBlend((fTweenTime > 0.0f) ? 0.0f : m_fCurrentBlendDir);
            pxBlend->SetSlerpVelocity(true);
        }

        unsigned int uAnimHash = (uDirItr == 0u) ? uAnimACW : uAnimCW;
        Asura_AnimationController_Animation *pxNewAACA = m_pxAnimation->CreateControllerAnimation(uModifiedFlags, m_uAnimPriority, uAnimHash, pxBlend, pxParentAACG);
        if (pxNewAACA != NULL) {

            if (pxNewAACA->GetAnimation()) {

                m_auMoveAnimAACAHash[uDirItr] = pxNewAACA->GetControllerHash();
                pxNewAACA->SetParametricTimer(fParametric, false);
                pxNewAACA->SetParametricStartTime(m_fParametricStartTime);
                pxNewAACA->SetParametricEndTime(m_fParametricEndTime);
                pxNewAACA->Play();

            } else {

                m_auMoveAnimAACAHash[uDirItr] = 0u;
            }

        } else {

            m_auMoveAnimAACAHash[uDirItr] = 0u;
        }
    }
}
// match: 0x0159BB70
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Sniper2_Blueprint_ParameterEnumerator_MoveData_BlendedAnimation_Region::Enumerate(const unsigned int uIndex, const char *const szName, const Asura_Value &xValue) {
    bool bOK = (uIndex < SNIPER2_MOVEDATA_MAX_BLEND_REGIONS);
    ASURA_ASSERT(uIndex < SNIPER2_MOVEDATA_MAX_BLEND_REGIONS, "Too many blend regions in state blueprint");
    if (bOK) {

        char szRegionNumBuffer[3];
        Asura_PrintfToBfr(szRegionNumBuffer, "%02d", 3u, true, uIndex + 1);
        Asura_String xRegionString = Asura_String("Region.") + szRegionNumBuffer;
        Asura_Value xNewValue;
        if (m_xBP.GetParameterValueByHashID((xRegionString + ".TweenAngle.ACW").GetHash(), xNewValue)) {

            m_pfTweenAngleACW[uIndex] = Asura_Maths::RadiansToZeroMinimumRange(Asura_Maths::DegToRad(xNewValue.GetFloatValue()));
        }
        if (m_xBP.GetParameterValueByHashID((xRegionString + ".TweenAngle.CW").GetHash(), xNewValue)) {

            m_pfTweenAngleCW[uIndex] = Asura_Maths::RadiansToZeroMinimumRange(Asura_Maths::DegToRad(xNewValue.GetFloatValue()));
        }
    }
    return bOK;
}
// match: 0x0159C030
bool Sniper2_Blueprint_ParameterEnumerator_MoveData_BlendedAnimation_Anim::Enumerate(const unsigned int uIndex, const char *const szName, const Asura_Value &xValue)
{
    bool bOK = (uIndex < SNIPER2_MOVEDATA_MAX_ANIMS_PER_REGION);
    ASURA_ASSERT(uIndex < SNIPER2_MOVEDATA_MAX_ANIMS_PER_REGION, "Too many angles in blend region");
    if (bOK) {

        char szRegionNumBuffer[3];
        Asura_PrintfToBfr(szRegionNumBuffer, "%02d", 3u, true, m_uRegionIndex + 1);
        char szAnimNumBuffer[3];
        Asura_PrintfToBfr(szAnimNumBuffer, "%02d", 3u, true, uIndex + 1);
        Asura_String xRegionString = Asura_String("Region.") + szRegionNumBuffer;
        Asura_Value xNewValue;
        if (m_xBP.GetParameterValueByHashID((xRegionString + ".Anim." + szAnimNumBuffer).GetHash(), xNewValue)) {

            m_puAnimHash[m_uRegionIndex * SNIPER2_MOVEDATA_MAX_ANIMS_PER_REGION + uIndex] = xNewValue.GetHashIDValue();
        }
        if (m_xBP.GetParameterValueByHashID((xRegionString + ".Angle." + szAnimNumBuffer).GetHash(), xNewValue)) {

            m_pfAngle[m_uRegionIndex * SNIPER2_MOVEDATA_MAX_ANIMS_PER_REGION + uIndex] = Asura_Maths::RadiansToZeroMinimumRange(Asura_Maths::DegToRad(xNewValue.GetFloatValue()));
        }
    }

    return bOK;
}
// match: 0x0159C460
const char *Sniper2_Blueprint_ParameterEnumerator_MoveData_BlendedAnimation_Anim::GetParameterFormat() const
{
    Asura_PrintfToBfr(m_szParameterFormat, "Region.%02d%%s%%0*d", 20u, true, m_uRegionIndex + 1);
    return m_szParameterFormat;
}
