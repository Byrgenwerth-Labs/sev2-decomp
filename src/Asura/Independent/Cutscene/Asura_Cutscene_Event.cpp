





















#include "Cutscene/Asura_Cutscene_Event.h"
#include "Cutscene/Asura_Cutscene.h"
#include "Cutscene/Asura_Cutscene_Actor.h"
#include "Cutscene/Asura_Cutscene_System.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "ChunkSystem/Asura_Chunk_Cutscene.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "Core/Asura_Timers.h"
#include "FSFX/Asura_FSFX_Template.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_Root.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Network/Asura_Network.h"
#include "SpecialFX/Asura_FullscreenSFX_System.h"
#include "Sound/Asura_Dialogue_System.h"
#include "Debugging/Asura_Assert.h"
#include <float.h>


// match: 0x00D3A1E0
Asura_Cutscene_Event::Asura_Cutscene_Event(int iEventType, Asura_Cutscene *pxCutscene)
{
    m_iType = iEventType;
    m_fTriggerTime = 0.0f;
    m_pxTargetActor = NULL;
    m_xTargetActorName = "";
    m_iParentEventIndex = -1;
    m_pxCutscene = pxCutscene;
    m_iAnimationFlag = 1;
    m_pxAnimationFlagActor = NULL;
    m_xAnimationFlagActorName = "";
    m_uEventFlags = 0u;
    m_iEnableID = 0;









}



































































// match: 0x00D3A4D0
// stop: temp layout: $T wrap shifts 30 new-temporary slots (-0x23c vs -0x11c)
Asura_Cutscene_Event *Asura_Cutscene_Event::AllocateEvent(int iEventType, Asura_Cutscene *pxCutscene)
{
    // pdbx: partial lift (31 of 691 instructions unrecognised)
    Asura_Cutscene_Event *pxEvent;
    pxEvent = Asura_Cutscene_Event::Project_AllocateEvent(iEventType, pxCutscene);
    if (pxEvent == NULL) {
        switch (iEventType) {
        case ACET_AnimationChange:
            pxEvent = new Asura_Cutscene_Event_AnimationChange(pxCutscene);
            break;

        case ACET_SecondaryAnimation:
            pxEvent = new Asura_Cutscene_Event_SecondaryAnimation(pxCutscene);
            break;

        case ACET_TimeScale:
            pxEvent = new Asura_Cutscene_Event_TimeScale(pxCutscene);
            break;

        case ACET_FieldOfView:
            pxEvent = new Asura_Cutscene_Event_FieldOfView(pxCutscene);
            break;

        case ACET_Trigger:
            pxEvent = new Asura_Cutscene_Event_Trigger(pxCutscene);
            break;

        case ACET_LoopBack:
            pxEvent = new Asura_Cutscene_Event_LoopBack(pxCutscene);
            break;

        case ACET_ActivateAttachment:
            pxEvent = new Asura_Cutscene_Event_Attachment(ACET_ActivateAttachment, pxCutscene);
            break;

        case ACET_DeactivateAttachment:
            pxEvent = new Asura_Cutscene_Event_Attachment(ACET_DeactivateAttachment, pxCutscene);
            break;

        case ACET_AttachmentControl:
            pxEvent = new Asura_Cutscene_Event_AttachmentControl(pxCutscene);
            break;

        case ACET_Fade:
            pxEvent = new Asura_Cutscene_Event_Fade(pxCutscene);
            break;

        case ACET_ReactivateAttachment:
            pxEvent = new Asura_Cutscene_Event_Attachment(ACET_ReactivateAttachment, pxCutscene);
            break;

        case ACET_TemplateWrapper:
            pxEvent = new Asura_Cutscene_Event_TemplateWrapper(pxCutscene);
            break;

        case ACET_TextureAnimation:
            pxEvent = new Asura_Cutscene_Event_TextureAnimation(pxCutscene);
            break;

        case ACET_Subtitle:
            pxEvent = new Asura_Cutscene_Event_Subtitle(pxCutscene);
            break;

        case ACET_Sound:
            pxEvent = new Asura_Cutscene_Event_Sound(pxCutscene);
            break;

        case ACET_ChangeCamera:
            pxEvent = new Asura_Cutscene_Event_ChangeCamera(pxCutscene);
            break;

        case ACET_ChangeCameraTarget:
            pxEvent = new Asura_Cutscene_Event_ChangeCameraTarget(pxCutscene);
            break;

        case ACET_Hide:
            pxEvent = new Asura_Cutscene_Event_Hide(pxCutscene);
            break;

        case ACET_Unhide:
            pxEvent = new Asura_Cutscene_Event_Unhide(pxCutscene);
            break;

        case ACET_ChangeCameraShake:
            pxEvent = new Asura_Cutscene_Event_ChangeCameraShake(pxCutscene);
            break;

        case ACET_SetAlpha:
            pxEvent = new Asura_Cutscene_Event_SetAlpha(pxCutscene);
            break;

        case ACET_ChangePlayerCameraControl:
            pxEvent = new Asura_Cutscene_Event_ChangePlayerCameraControl(pxCutscene);
            break;

        case ACET_GUIMenu:
            pxEvent = new Asura_Cutscene_Event_GUIMenu(pxCutscene);
            break;

        case ACET_ConsoleVar:
            pxEvent = new Asura_Cutscene_Event_ConsoleVar(pxCutscene);
            break;


        case ACET_HDRSettings:
            pxEvent = new Asura_Cutscene_Event_HDRSettings(pxCutscene);
            break;

        case ACET_FacialAnimation:
            pxEvent = new Asura_Cutscene_Event_FacialAnimation(pxCutscene);
            break;

        case ACET_MixerPreset:
            pxEvent = new Asura_Cutscene_Event_MixerPreset(pxCutscene);
            break;

        case ACET_DialogueEvent:
            pxEvent = new Asura_Cutscene_Event_DialogueEvent(pxCutscene);
            break;

        case ACET_MaterialResponseOverride:
            pxEvent = new Asura_Cutscene_Event_MaterialResponseOverride(pxCutscene);
            break;


        case ACET_SkinElementVisibility:
            pxEvent = new Asura_Cutscene_Event_SkinElementVisibility(pxCutscene);
            break;



        case ACET_FSFX:
            pxEvent = new Asura_Cutscene_Event_FSFX(pxCutscene);
            break;


        default:
            ASURA_ASSERT(0, "Unknown event type");
            break;
        }
    }

    return pxEvent;
}


// match: 0x00D3B500
void Asura_Cutscene_Event::Initialise()
{
    m_bTriggered = false;
    m_bWasFullyTriggered = false;
    m_fNextTriggerTime = m_fTriggerTime;
} // pdbx: the closing brace's line entry is line 290
// match: 0x00D3B560
void Asura_Cutscene_Event::Trigger(Asura_Cutscene *__formal)
{
    if (m_pxAnimationFlagActor != NULL && m_pxCutscene != NULL) {
        m_fNextTriggerTime = m_pxCutscene->Timer + m_fTriggerTime;
    }
    m_bTriggered = true;
} // pdbx: the closing brace's line entry is line 300


// match: 0x00D3B5E0
bool Asura_Cutscene_Event::HasBeenTriggered() const
{
    return m_bTriggered;
} // pdbx: the closing brace's line entry is line 305
// match: 0x00D3B620
void Asura_Cutscene_Event::UpdateAfterTrigger(Asura_Cutscene *__formal)
{
    if (m_pxAnimationFlagActor != NULL && m_pxCutscene != NULL && m_pxCutscene->Timer > m_fNextTriggerTime) {
        m_bTriggered = false;
    }
} // pdbx: the closing brace's line entry is line 317





// match: 0x00D3B6A0
bool Asura_Cutscene_Event::IsTimeToTrigger(float fCurCutsceneTime)
{
    if (m_pxAnimationFlagActor != NULL) {
        int iFlags = m_pxAnimationFlagActor->GetAnimationFlagsForLastFrame();
        if (iFlags & m_iAnimationFlag) {
            return true;
        }
        return false;
    }
    if (!m_bTriggered) {
        if (fCurCutsceneTime >= m_fNextTriggerTime) {
            m_bTriggered = true;
            return true;
        } else {
            return false;
        }
    }

    return false;
}






// match: 0x00D3B770
void Asura_Cutscene_Event::HandleCutsceneLoopBack(float fLoopBackTriggerTime, float fTimeToLoopBackTo)
{







    if (m_fTriggerTime >= fTimeToLoopBackTo) {

        m_bTriggered = false;
        m_fNextTriggerTime = fLoopBackTriggerTime - fTimeToLoopBackTo + m_fNextTriggerTime;
    }
}



// match: 0x00D3B7F0
void Asura_Cutscene_Event::Update(Asura_Cutscene *pxCutscene)
{
    if (HasBeenTriggered()) {
        if (m_bWasFullyTriggered) {
            UpdateAfterTrigger(pxCutscene);
        } else {
            Asura_Cutscene_Event::UpdateAfterTrigger(pxCutscene);
        }
        return;
    }
    if (IsTimeToTrigger(pxCutscene->Timer)) {
        if ((m_bIgnoreWhenAdvancingToTime && pxCutscene->IsAdvancingToTime()) || !IsEnabled()) {
            m_bWasFullyTriggered = false;
            Asura_Cutscene_Event::Trigger(pxCutscene);
        } else {
            m_bWasFullyTriggered = true;
            Trigger(pxCutscene);
        }
    }
} // pdbx: the closing brace's line entry is line 395











// match: 0x00D3B970
void Asura_Cutscene_Event::Render(Asura_Cutscene *pxCutscene)
{
    if (HasBeenTriggered()) {
        RenderAfterTrigger(pxCutscene);
    }
} // pdbx: the closing brace's line entry is line 403

// match: 0x00D3B9F0
bool Asura_Cutscene_Event::IsEnabled() const
{
    if (m_bDisabled) {
        return false;
    }
    if (m_iEnableID == 0) {
        return true;
    }
    unsigned int uBit = 1 << (m_iEnableID - 1);
    return (m_pxCutscene->m_uEnabledEvents & uBit) ? true : false;
} // pdbx: the closing brace's line entry is line 413



// match: 0x00D3BA80
Asura_Cutscene_Event_AnimationChange::Asura_Cutscene_Event_AnimationChange(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(0, pxCutscene)
{
    m_iAnimationIndex = -1;
    m_iAnimationFlags = 1;
    m_fTweenDuration = 0.200000003f;
    m_fStartTimer = 0.0f;
    m_fEndTimer = 0.0f;
    m_fAnimDelay = 0.0f;
} // pdbx: the closing brace's line entry is line 430



































// match: 0x00D3BC10
void Asura_Cutscene_Event_AnimationChange::Trigger(Asura_Cutscene *cutscene)
{
    Asura_Cutscene_Event::Trigger(cutscene);
    if (m_pxTargetActor == NULL)
        return;

    if (m_pxTargetActor->IsHierarchyActor()) {
        if (m_iAnimationIndex == -1)
            return;

        Asura_Cutscene_Actor_Hierarchy *actor = static_cast<Asura_Cutscene_Actor_Hierarchy *>(m_pxTargetActor);


        ASURA_ASSERT(cutscene == m_pxCutscene, "");
        const float fTweenTime = (m_iAnimationFlags & 2) ? m_fTweenDuration : 0.0f;
        if (m_iAnimationFlags & 0x80000000) {
            actor->PlayAnimationToPos(m_iAnimationIndex, m_fNextTriggerTime, m_fStartTimer, m_fEndTimer, ConvertAnimationChangeFlags(m_iAnimationFlags), fTweenTime, m_fAnimDelay);
        } else {
            actor->ChangeAnimation(m_iAnimationIndex, m_fNextTriggerTime, ConvertAnimationChangeFlags(m_iAnimationFlags), fTweenTime, m_fAnimDelay);
        }
        actor->SetIgnoreAnimMovement((m_iAnimationFlags & 0x40000000) != 0);
        actor->SetScaleAnimDurationWithSpeed((m_iAnimationFlags & 0x10000000) == 0);
    } else if (m_pxTargetActor->Type == 0) {
        Asura_Cutscene_Actor_Camera *pxCamera = static_cast<Asura_Cutscene_Actor_Camera *>(m_pxTargetActor);
        pxCamera->ChangeAnimation(m_iAnimationIndex, m_fNextTriggerTime, ConvertAnimationChangeFlags(m_iAnimationFlags));
    }
} // pdbx: the closing brace's line entry is line 501










// match: 0x00D3BF00
void Asura_Cutscene_Event_AnimationChange::LoadFiles()
{
    if (m_pxTargetActor == NULL) {
        return;
    }
    if (m_iAnimationIndex != -1) {
        const Asura_String &AnimationName = m_pxCutscene->AnimationNames.GetName(m_iAnimationIndex);
        Asura_String &AnimationFileName = m_pxCutscene->AnimationFileNames.GetName(m_iAnimationIndex);
        m_pxTargetActor->LoadAnimFile(AnimationName, AnimationFileName);
    }
} // pdbx: the closing brace's line entry is line 515

// match: 0x00D3BFD0
void Asura_Cutscene_Event_AnimationChange::PreDestructionCleanup(Asura_Cutscene *cutscene)
{
    Asura_Cutscene_Event::PreDestructionCleanup(cutscene);
    if (m_iAnimationIndex != -1) {


        ASURA_ASSERT(cutscene, "");
        cutscene->AnimationNames.RemoveName(m_iAnimationIndex);
        cutscene->AnimationFileNames.RemoveName(m_iAnimationIndex);
        m_iAnimationIndex = -1;
    }
} // pdbx: the closing brace's line entry is line 528
// match: 0x00D3C0D0
int Asura_Cutscene_Event_AnimationChange::ConvertAnimationChangeFlags(int iFlags)
{
    int iControllerFlags = 1;
    if (iFlags & 1) {
        iControllerFlags |= 0x10000;
    }
    if (iFlags & 4) {
        iControllerFlags |= 0x20000;
    }
    if (iFlags & 0x400) {
        iControllerFlags |= 0x40000;
    }
    if (iFlags & 0x40) {
        iControllerFlags |= 0x300000;
    }
    return iControllerFlags;
} // pdbx: the closing brace's line entry is line 538
// match: 0x00D3C180
Asura_Cutscene_Event_SecondaryAnimation::Asura_Cutscene_Event_SecondaryAnimation(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event_AnimationChange(pxCutscene)
{
    m_iType = 3;
    m_fWeight = 1.0f;
    m_fDuration = 0.0f;
    m_uAnimControllerHash = 0u;
} // pdbx: the closing brace's line entry is line 551








// match: 0x00D3C2F0
void Asura_Cutscene_Event_SecondaryAnimation::Initialise()
{
    Asura_Cutscene_Event::Initialise();
    m_uAnimControllerHash = 0u;
} // pdbx: the closing brace's line entry is line 570

// match: 0x00D3C350
void Asura_Cutscene_Event_SecondaryAnimation::Finish()
{
    Asura_Cutscene_Event::Finish();
    if (m_uAnimControllerHash != 0u) {
        if (m_pxTargetActor == NULL)
            return;



        ASURA_ASSERT(m_pxTargetActor->IsHierarchyActor(), "");
        Asura_Cutscene_Actor_Hierarchy *pxActor = static_cast<Asura_Cutscene_Actor_Hierarchy *>(m_pxTargetActor);
        pxActor->RemoveSecondaryAnimation(m_uAnimControllerHash);
        m_uAnimControllerHash = 0u;
    }
} // pdbx: the closing brace's line entry is line 588


// match: 0x00D3C490
void Asura_Cutscene_Event_SecondaryAnimation::Trigger(Asura_Cutscene *pxCutscene)
{
    Asura_Cutscene_Event::Trigger(pxCutscene);
    if (m_pxTargetActor == NULL) return;
    if (m_iAnimationIndex == -1)
        return;

    ASURA_ASSERT(m_pxTargetActor->IsHierarchyActor(), "");
    Asura_Cutscene_Actor_Hierarchy *pxActor = static_cast<Asura_Cutscene_Actor_Hierarchy *>(m_pxTargetActor);
    int iControllerFlags = ConvertAnimationChangeFlags(m_iAnimationFlags);
    bool bAutoRemove = (m_fDuration == 0.0f && (m_iAnimationFlags & 1) == 0);
    float fTweenIn = (m_iAnimationFlags & 2) ? m_fTweenDuration : 0.0f;
    float fTweenOut = (m_iAnimationFlags & 0x20) ? m_fTweenDuration : 0.0f;
    if (m_iAnimationFlags & 0x80000000) {
        m_uAnimControllerHash = pxActor->PlaySecondaryAnimationToPos(m_iAnimationIndex, m_fNextTriggerTime, m_fStartTimer, m_fEndTimer, iControllerFlags, m_fWeight, fTweenIn, fTweenOut, bAutoRemove, m_fAnimDelay);
    } else {
        m_uAnimControllerHash = pxActor->PlaySecondaryAnimation(m_iAnimationIndex, m_fNextTriggerTime, iControllerFlags, m_fWeight, fTweenIn, fTweenOut, bAutoRemove, m_fAnimDelay);
    }
    if (m_fDuration == 0.0f) {
        m_uAnimControllerHash = 0u;
    }
} // pdbx: the closing brace's line entry is line 621










// match: 0x00D3C7D0
void Asura_Cutscene_Event_SecondaryAnimation::UpdateAfterTrigger(Asura_Cutscene *pxCutscene)
{
    if (m_uAnimControllerHash == 0u) return;
    ASURA_ASSERT(m_fDuration > 0, "");
    if (pxCutscene->Timer >= m_fDuration + m_fNextTriggerTime) {
        if (m_pxTargetActor == NULL)
            return;



        ASURA_ASSERT(m_pxTargetActor->IsHierarchyActor(), "");
        Asura_Cutscene_Actor_Hierarchy *pxActor = static_cast<Asura_Cutscene_Actor_Hierarchy *>(m_pxTargetActor);
        pxActor->StopSecondaryAnimation(m_uAnimControllerHash);
        m_uAnimControllerHash = 0u;
    }
} // pdbx: the closing brace's line entry is line 640





// match: 0x00D3C9A0
Asura_Cutscene_Event_TextureAnimation::Asura_Cutscene_Event_TextureAnimation(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(14, pxCutscene)
{
    m_iSequence = 0;
    m_fSpeed = 1.0f;
    m_uTextureAnimFlags = 0u;
} // pdbx: the closing brace's line entry is line 651













// match: 0x00D3CB00
void Asura_Cutscene_Event_TextureAnimation::Trigger(Asura_Cutscene *pxCutscene)
{
    Asura_Cutscene_Event::Trigger(pxCutscene);
    if (m_pxTargetActor == NULL)
        return;

    ASURA_ASSERT(m_pxTargetActor->IsHierarchyActor(), "");
    Asura_Cutscene_Actor_Hierarchy *pxActor = static_cast<Asura_Cutscene_Actor_Hierarchy *>(m_pxTargetActor);
    pxActor->ChangeTextureAnimation(m_iSequence, m_fSpeed, m_uTextureAnimFlags);
}






// data: 0x01B9A98C
Asura_Callback_Wrapper_1Arg<void,float const > Asura_Cutscene_Event_TimeScale::s_xProjectTimeScaleCallback; // dynamic initializer 0x018BEC20



// match: 0x00D3CC40
Asura_Cutscene_Event_TimeScale::Asura_Cutscene_Event_TimeScale(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(1, pxCutscene)
{
    m_fTimeScale = 1.0f;
    m_fPreCutsceneTimeScale = 1.0f;
}










// match: 0x00D3CD90
void Asura_Cutscene_Event_TimeScale::Initialise()
{
    Asura_Cutscene_Event::Initialise();


    m_fPreCutsceneTimeScale = Asura_Timers::GetGameTimeScale();
}
// match: 0x00D3CDF0
void Asura_Cutscene_Event_TimeScale::Finish()
{
    if (Asura_Cutscene_Event_TimeScale::s_xProjectTimeScaleCallback.IsValid()) {
        Asura_Cutscene_Event_TimeScale::s_xProjectTimeScaleCallback.Execute(-1.0f);

    } else {

        Asura_Timers::SetGameTimeScale(m_fPreCutsceneTimeScale);
    }

    Asura_Cutscene_Event::Finish();
}


// match: 0x00D3CE90
void Asura_Cutscene_Event_TimeScale::Trigger(Asura_Cutscene *cutscene)
{
    Asura_Cutscene_Event::Trigger(cutscene);
    if (Asura_Cutscene_Event_TimeScale::s_xProjectTimeScaleCallback.IsValid()) {
        Asura_Cutscene_Event_TimeScale::s_xProjectTimeScaleCallback.Execute(m_fTimeScale);
        return;
    }
    Asura_Timers::SetGameTimeScale(m_fTimeScale);

}









// match: 0x00D3CF30
Asura_Cutscene_Event_FieldOfView::Asura_Cutscene_Event_FieldOfView(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(2, pxCutscene)
{
    m_fDuration = 0.0f;
    m_fFinalFOV = Asura_Cutscene::Project_GetDefaultInitialFOV();
}












// match: 0x00D3D080
void Asura_Cutscene_Event_FieldOfView::Trigger(Asura_Cutscene *cutscene)
{
    Asura_Cutscene_Event::Trigger(cutscene);

    if (m_xTargetActorName.IsBlank()) {
        m_fInitialFOV = Asura_Camera::GetVerticalFieldOfView();
    } else if (m_pxTargetActor != NULL && m_pxTargetActor->IsCamera()) {
        m_fInitialFOV = static_cast<Asura_Cutscene_Actor_Camera *>(m_pxTargetActor)->GetFOV();
    } else {
        m_fInitialFOV = m_fFinalFOV;
    }
    m_bFinished = false;
    UpdateAfterTrigger(cutscene);
} // pdbx: the closing brace's line entry is line 791











// match: 0x00D3D1D0
void Asura_Cutscene_Event_FieldOfView::UpdateAfterTrigger(Asura_Cutscene *cutscene)
{
    float newFOV;
    if (m_bFinished)
        return;

    if (cutscene->Timer >= m_fDuration + m_fNextTriggerTime) {
        newFOV = m_fFinalFOV;
        m_bFinished = true;
    } else {


        ASURA_ASSERT(m_fDuration, "");
        newFOV = (m_fFinalFOV - m_fInitialFOV) * ((cutscene->Timer - m_fNextTriggerTime) / m_fDuration) + m_fInitialFOV;
    }
    if (m_xTargetActorName.IsBlank()) {
        for (int i = 0; i < m_pxCutscene->NumberOfActors; i++) {
            if (m_pxCutscene->Actors[i]->IsCamera()) {
                static_cast<Asura_Cutscene_Actor_Camera *>(m_pxCutscene->Actors[i])->SetFOV(newFOV);
            }
        }
    } else if (m_pxTargetActor != NULL) {









        ASURA_ASSERT(m_pxTargetActor->IsCamera(), "Target of FOV event must be a camera actor");
        if (m_pxTargetActor->IsCamera()) {
            static_cast<Asura_Cutscene_Actor_Camera *>(m_pxTargetActor)->SetFOV(newFOV);
        }
    }
} // pdbx: the closing brace's line entry is line 831







// match: 0x00D3D510
Asura_Cutscene_Event_Trigger::Asura_Cutscene_Event_Trigger(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(4, pxCutscene)
{



}










// match: 0x00D3D660
void Asura_Cutscene_Event_Trigger::PreDestructionCleanup(Asura_Cutscene *cutscene)
{
    Asura_Cutscene_Event::PreDestructionCleanup(cutscene);
}









// match: 0x00D3D6C0
void Asura_Cutscene_Event_Trigger::Trigger(Asura_Cutscene *pxCutscene)
{
    float fDelay;






    if (Asura_Network::IsServer() && !pxCutscene->m_bSkipMessagesAfterLoad) {

        fDelay = 0.0f;
        if (pxCutscene->m_bAdvancingToTime) {



            fDelay = m_fTriggerTime - pxCutscene->Timer;
        }




        m_xMessageBlock.SendMessages(999u, fDelay);
    }



    Asura_Cutscene_Event::Trigger(pxCutscene);
}





// match: 0x00D3D7A0
Asura_Cutscene_Event_LoopBack::Asura_Cutscene_Event_LoopBack(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(5, pxCutscene)
{
    m_fNumSecondsToLoopBack = 0.0f;
    m_iEventToLoopBackTo = -1;
}

















// match: 0x00D3D8F0
void Asura_Cutscene_Event_LoopBack::Trigger(Asura_Cutscene *pCutscene)
{
    float fTimeToLoopBackTo;
    if (m_iEventToLoopBackTo >= 0) {
        Asura_Cutscene_Event *pEvent = pCutscene->Events[m_iEventToLoopBackTo];
        m_fNumSecondsToLoopBack = m_fTriggerTime - pEvent->m_fTriggerTime;
        if (0.0f > m_fNumSecondsToLoopBack) {
            m_fNumSecondsToLoopBack = 0.0f;
        }
        fTimeToLoopBackTo = pEvent->m_fTriggerTime;
    } else {
        fTimeToLoopBackTo = m_fTriggerTime - m_fNumSecondsToLoopBack;
    }
    float fTriggerTime = m_fTriggerTime;

    float fLoopDuration = m_fTriggerTime - fTimeToLoopBackTo;
    if (fLoopDuration != 0.0f) {

        int iLoops = Asura_Maths::FloatToInt((pCutscene->Timer - m_fTriggerTime) / fLoopDuration);


        fTriggerTime = (float)iLoops * fLoopDuration + fTriggerTime;


        if (pCutscene->Timer >= fTriggerTime + fLoopDuration)
            fTriggerTime = fTriggerTime + fLoopDuration;










        ASURA_ASSERT(m_fTriggerTime+fTriggerTime-fTimeToLoopBackTo > pCutscene->Timer, "Error calculating new trigger time for loop back event");
    }

    for (int i = 0; i < pCutscene->NumberOfEvents; i++) {
        Asura_Cutscene_Event *pEvent = pCutscene->Events[i];
        if (m_pxTargetActor == NULL || pEvent->AffectsActor(m_pxTargetActor)) {
            pEvent->HandleCutsceneLoopBack(fTriggerTime, fTimeToLoopBackTo);
        }
    }
} // pdbx: the closing brace's line entry is line 982












// match: 0x00D3DC60
Asura_Cutscene_Event_Attachment::Asura_Cutscene_Event_Attachment(int iEventType, Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(iEventType, pxCutscene)
{
    m_uAttachmentID = 0u;
}











// match: 0x00D3DDA0
void Asura_Cutscene_Event_Attachment::Trigger(Asura_Cutscene *pxCutscene)
{
    Asura_Cutscene_Event::Trigger(pxCutscene);

    if (m_pxTargetActor == NULL)
        return;

    if (!m_pxTargetActor->IsHierarchyActor())
        return;

    if (m_uAttachmentID == 0u)
        return;

    Asura_Cutscene_Actor_Hierarchy *pxActor = static_cast<Asura_Cutscene_Actor_Hierarchy *>(m_pxTargetActor);
    if (m_iType == ACET_ActivateAttachment) {
        pxActor->ActivateAttachment(m_uAttachmentID, true);
    } else if (m_iType == ACET_ReactivateAttachment) {
        pxActor->ActivateAttachment(m_uAttachmentID, false);
        pxActor->ActivateAttachment(m_uAttachmentID, true);
    } else {



        ASURA_ASSERT(m_iType == ACET_DeactivateAttachment, "");
        pxActor->ActivateAttachment(m_uAttachmentID, false);
    }

}





// match: 0x00D3DF30
Asura_Cutscene_Event_AttachmentControl::Asura_Cutscene_Event_AttachmentControl(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(19, pxCutscene)
{
    m_uNumAttachments = 0u;
    m_pxAttachments = NULL;
}
// match: 0x00D3E020
Asura_Cutscene_Event_AttachmentControl::~Asura_Cutscene_Event_AttachmentControl()
{
    delete[] m_pxAttachments;
} // pdbx: the closing brace's line entry is line 1049

















// match: 0x00D3E0A0
void Asura_Cutscene_Event_AttachmentControl::Trigger(Asura_Cutscene *pxCutscene)
{
    Asura_Cutscene_Event::Trigger(pxCutscene);
    if (m_pxTargetActor == NULL)
        return;

    if (!m_pxTargetActor->IsHierarchyActor())
        return;

    Asura_Cutscene_Actor_Hierarchy *pxActor = static_cast<Asura_Cutscene_Actor_Hierarchy *>(m_pxTargetActor);
    for (unsigned int i = 0u; i < m_uNumAttachments; i++) {
        switch (m_pxAttachments[i].m_uType) {
        case Asura_Cutscene_Event_AttachmentControl_Attachment::ACTIVATE:
            pxActor->ActivateAttachment(m_pxAttachments[i].m_uID, true);
            break;
        case Asura_Cutscene_Event_AttachmentControl_Attachment::DEACTIVATE:
            pxActor->ActivateAttachment(m_pxAttachments[i].m_uID, false);
            break;
        case Asura_Cutscene_Event_AttachmentControl_Attachment::REACTIVATE:
            pxActor->ActivateAttachment(m_pxAttachments[i].m_uID, false);
            pxActor->ActivateAttachment(m_pxAttachments[i].m_uID, true);
            break;
        default:



            ASURA_ASSERT(m_pxAttachments[i].m_uType==Asura_Cutscene_Event_AttachmentControl_Attachment::NONE, "Unexpeceted type");
            break;
        }
    }
} // pdbx: the closing brace's line entry is line 1098



















































































































// match: 0x00D3E2A0
Asura_Cutscene_Event_Fade::Asura_Cutscene_Event_Fade(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(10, pxCutscene)
{
    m_fRed = 0.0f;
    m_fBlue = 0.0f;
    m_fGreen = 0.0f;
    m_fDuration = 1.0f;
    m_uFlags = 3u;
}
// match: 0x00D3E430
void Asura_Cutscene_Event_Fade::Finish()
{
    if (m_uFlags & 2) {
        Asura_FullScreenSFX_System::CancelFade();
    }
} // pdbx: the closing brace's line entry is line 1231


// match: 0x00D3E490
void Asura_Cutscene_Event_Fade::Trigger(Asura_Cutscene *pxCutscene)
{
    Asura_Cutscene_Event::Trigger(pxCutscene);
    int iRed = Asura_Maths::FloatToInt(m_fRed * 255.0f);
    int iGreen = Asura_Maths::FloatToInt(m_fGreen * 255.0f);
    int iBlue = Asura_Maths::FloatToInt(m_fBlue * 255.0f);
    unsigned int uColour = (iRed << 16) | 0xFF000000 | (iGreen << 8) | iBlue;
    Asura_FullScreenSFX_System::FADE eFadeType = (m_uFlags & 1) ? Asura_FullScreenSFX_System::FADE_TO_COLOUR : Asura_FullScreenSFX_System::FADE_FROM_COLOUR;
    float fDuration = m_fDuration;
    if (pxCutscene->m_bAdvancingToTime) {
        fDuration -= (pxCutscene->Timer - m_fTriggerTime);
        if (0.0f > fDuration) {
            fDuration = 0.0f;
        }
    }
    if (pxCutscene->m_bAdvancingToTime && pxCutscene->m_bSkipMessagesAfterLoad && 0.0f >= fDuration) {
        return;
    }

    bool bUseGameTime = true;
    if (m_uFlags & 4) {
        bUseGameTime = false;
    }

    Asura_FullScreenSFX_System::CancelFade();
    Asura_FullScreenSFX_System::BeginFade(eFadeType, fDuration, uColour, Asura_FullScreenSFX_System::EFFECT_FADE_WORLD, bUseGameTime);
}

































// match: 0x00D3E680
Asura_Cutscene_Event_Subtitle::Asura_Cutscene_Event_Subtitle(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(15, pxCutscene)
{
    m_uTextHash = 0u;
    m_fDuration = 0.0f;
}


// match: 0x00D3E7D0
void Asura_Cutscene_Event_Subtitle::Trigger(Asura_Cutscene *pxCutscene)
{
    Asura_Cutscene_Event::Trigger(pxCutscene);
    float fMaxEndTime = pxCutscene->CutsceneEndTime;
    for (int i = 0; i < pxCutscene->NumberOfEvents; i++) {
        if (pxCutscene->Events[i]->GetType() != ACET_Subtitle) {
            continue;
        }
        if (pxCutscene->Events[i]->m_fTriggerTime > m_fTriggerTime) {
            fMaxEndTime = pxCutscene->Events[i]->m_fTriggerTime;
            break;
        }
    }

    float fEndTime = fMaxEndTime;
    if (m_fDuration != 0.0f) {
        fEndTime = Asura_Maths::Min<float>(fMaxEndTime, m_fDuration + m_fTriggerTime);
    }

    pxCutscene->SetSubtitle(m_uTextHash, fEndTime);
}

























// match: 0x00D3EA30
Asura_Cutscene_Event_Sound::Asura_Cutscene_Event_Sound(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(16, pxCutscene)
{




}





























































































// match: 0x00D3EB80
Asura_Cutscene_Event_ChangeCamera::Asura_Cutscene_Event_ChangeCamera(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(17, pxCutscene)
{
}


// match: 0x00D3ECB0
void Asura_Cutscene_Event_ChangeCamera::Trigger(Asura_Cutscene *pxCutscene)
{
    Asura_Cutscene_Event::Trigger(pxCutscene);

    if (m_pxTargetActor != NULL) {
        if (m_pxTargetActor->IsCamera()) {
            m_pxCutscene->SetActiveCamera(static_cast<Asura_Cutscene_Actor_Camera *>(m_pxTargetActor));
        }
    }
} // pdbx: the closing brace's line entry is line 1468








// match: 0x00D3ED60
Asura_Cutscene_Event_ChangeCameraTarget::Asura_Cutscene_Event_ChangeCameraTarget(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(18, pxCutscene)
{
}


// match: 0x00D3EEB0
void Asura_Cutscene_Event_ChangeCameraTarget::Trigger(Asura_Cutscene *pxCutscene)
{
    Asura_Cutscene_Event::Trigger(pxCutscene);

    if (m_pxTargetActor != NULL) {
        if (m_pxTargetActor->IsCamera()) {
            static_cast<Asura_Cutscene_Actor_Camera *>(m_pxTargetActor)->SetCameraTarget(m_xCameraTargetName.GetString());
        }
    }
} // pdbx: the closing brace's line entry is line 1494









// match: 0x00D3EF60
Asura_Cutscene_Event_Hide::Asura_Cutscene_Event_Hide(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(20, pxCutscene)
{
}
// match: 0x00D3F090
void Asura_Cutscene_Event_Hide::Trigger(Asura_Cutscene *)
{

    if (m_pxTargetActor != NULL) {
        ASURA_ASSERT(m_pxTargetActor->IsHierarchyActor(), "Should not be calling hide on a non-hierarchy cutscene actor");
        if (m_pxTargetActor->IsHierarchyActor()) {
            Asura_Cutscene_Actor_Hierarchy *pxActor = static_cast<Asura_Cutscene_Actor_Hierarchy *>(m_pxTargetActor);
            pxActor->SetHidden(true);
        }
    }
} // pdbx: the closing brace's line entry is line 1522

// match: 0x00D3F1B0
Asura_Cutscene_Event_Unhide::Asura_Cutscene_Event_Unhide(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(21, pxCutscene)
{
} // pdbx: the closing brace's line entry is line 1527
// match: 0x00D3F2E0
void Asura_Cutscene_Event_Unhide::Trigger(Asura_Cutscene *)
{

    if (m_pxTargetActor != NULL) {
        ASURA_ASSERT(m_pxTargetActor->IsHierarchyActor(), "Should not be calling unhide on a non-hierarchy cutscene actor");
        if (m_pxTargetActor->IsHierarchyActor()) {
            Asura_Cutscene_Actor_Hierarchy *pxActor = static_cast<Asura_Cutscene_Actor_Hierarchy *>(m_pxTargetActor);
            pxActor->SetHidden(false);
        }
    }
} // pdbx: the closing brace's line entry is line 1540


// match: 0x00D3F400
Asura_Cutscene_Event_ChangeCameraShake::Asura_Cutscene_Event_ChangeCameraShake(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(22, pxCutscene)
{ m_fDuration = 0.0f; }

// match: 0x00D3F560
void Asura_Cutscene_Event_ChangeCameraShake::Trigger(Asura_Cutscene *)
{

    if (m_pxTargetActor != NULL) {
        ASURA_ASSERT(m_pxTargetActor->IsCamera(), "Should not be calling change camera shake on a non-camera cutscene actor");
        if (m_pxTargetActor->IsCamera()) {
            Asura_Cutscene_Actor_Camera *pxActor = static_cast<Asura_Cutscene_Actor_Camera *>(m_pxTargetActor);
            pxActor->ChangeShake(m_xShake, m_fDuration);
        }
    }
} // pdbx: the closing brace's line entry is line 1559
















// match: 0x00D3F6A0
Asura_Cutscene_Event_SetAlpha::Asura_Cutscene_Event_SetAlpha(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(23, pxCutscene), m_xAlpha(8u, 0.0f, 1.0f, 0.0f, 1.0f)
{
    m_fDuration = 0.0f;
} // pdbx: the closing brace's line entry is line 1579
// match: 0x00D3F820
void Asura_Cutscene_Event_SetAlpha::Trigger(Asura_Cutscene *pxCutscene)
{
    Asura_Cutscene_Event::Trigger(pxCutscene);
    if (m_pxTargetActor != NULL && m_fDuration == 0.0f) {
        m_pxTargetActor->SetAlpha(m_xAlpha.GetAverageValue());
    }
} // pdbx: the closing brace's line entry is line 1590


// match: 0x00D3F8E0
void Asura_Cutscene_Event_SetAlpha::UpdateAfterTrigger(Asura_Cutscene *pxCutscene)
{
    Asura_Cutscene_Event::UpdateAfterTrigger(pxCutscene);
    if (m_pxTargetActor != NULL && m_fDuration > 0.0f) {
        const float fTime = pxCutscene->Timer - m_fTriggerTime;
        if (m_fDuration >= fTime) {
            m_pxTargetActor->SetAlpha(m_xAlpha.GetValueAtTime(fTime / m_fDuration));
        }
    }
} // pdbx: the closing brace's line entry is line 1604





















// match: 0x00D3F9E0
Asura_Cutscene_Event_ChangePlayerCameraControl::Asura_Cutscene_Event_ChangePlayerCameraControl(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(24, pxCutscene)
{ m_fPitchLimit = 0.0f; m_fYawLimit = 0.0f; m_fDuration = 0.0f; m_fInitialPitchLimit = 0.0f; m_fInitialYawLimit = 0.0f; }


// match: 0x00D3FB70
void Asura_Cutscene_Event_ChangePlayerCameraControl::Trigger(Asura_Cutscene *pxCutscene)
{
    Asura_Cutscene_Event::Trigger(pxCutscene);
    if (m_pxTargetActor != NULL) {


        ASURA_ASSERT(m_pxTargetActor->IsCamera(), "Should not be calling change player camera control on a non-camera cutscene actor");
        if (m_pxTargetActor->IsCamera()) {
            Asura_Cutscene_Actor_Camera *pxActor = static_cast<Asura_Cutscene_Actor_Camera *>(m_pxTargetActor);
            if (m_fDuration == 0.0f) {
                pxActor->SetPlayerControlPitchLimit(m_fPitchLimit);
                pxActor->SetPlayerControlYawLimit(m_fYawLimit);
                return;
            }
            m_fInitialPitchLimit = pxActor->GetPlayerControlPitchLimit();
            m_fInitialYawLimit = pxActor->GetPlayerControlYawLimit();
        }
    }
} // pdbx: the closing brace's line entry is line 1652




// match: 0x00D3FE20
void Asura_Cutscene_Event_ChangePlayerCameraControl::UpdateAfterTrigger(Asura_Cutscene *pxCutscene)
{
    Asura_Cutscene_Event::UpdateAfterTrigger(pxCutscene);
    if (m_pxTargetActor != NULL) {


        ASURA_ASSERT(m_pxTargetActor->IsCamera(), "Should not be calling change player camera control on a non-camera cutscene actor");
        if (m_pxTargetActor->IsCamera()) {
            Asura_Cutscene_Actor_Camera *pxActor = static_cast<Asura_Cutscene_Actor_Camera *>(m_pxTargetActor);
            const float fTime = pxCutscene->Timer - m_fTriggerTime;
            if (m_fDuration > 0.0f && m_fDuration >= fTime) {
                const float fLerpValue = fTime / m_fDuration;
                pxActor->SetPlayerControlPitchLimit(Asura_Maths::Lerp(m_fInitialPitchLimit, m_fPitchLimit, fLerpValue));
                pxActor->SetPlayerControlYawLimit(Asura_Maths::Lerp(m_fInitialYawLimit, m_fYawLimit, fLerpValue));
            } else {
                pxActor->SetPlayerControlPitchLimit(m_fPitchLimit);
                pxActor->SetPlayerControlYawLimit(m_fYawLimit);
                m_bTriggered = false;
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1679












// match: 0x00D401F0
Asura_Cutscene_Event_GUIMenu::Asura_Cutscene_Event_GUIMenu(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(25, pxCutscene), m_uGUIMenuHash(0u)
{
    m_fDuration = 0.0f;
    m_fLastUpdateTime = 0.0f;
    m_bInitialised = false;
} // pdbx: the closing brace's line entry is line 1692
// match: 0x00D40360
void Asura_Cutscene_Event_GUIMenu::InitPage()
{
    Asura_GUIMenu_System::DispatchMessageA(m_uGUIMenuHash, 0u, 7u, 0u, 0u);
    m_bInitialised = true;
} // pdbx: the closing brace's line entry is line 1698
// match: 0x00D403D0
void Asura_Cutscene_Event_GUIMenu::DeInitPage()
{
    if (m_bInitialised == true) {
        Asura_GUIMenu_System::DispatchMessageA(m_uGUIMenuHash, 0u, 8u, 0u, 0u);
        m_bInitialised = false;
    }
} // pdbx: the closing brace's line entry is line 1708
// match: 0x00D40450
void Asura_Cutscene_Event_GUIMenu::UpdateAfterTrigger(Asura_Cutscene *pxCutscene)
{
    if (m_fTriggerTime + m_fDuration > pxCutscene->Timer) {
        if (m_bInitialised == true) {
            m_fLastUpdateTime = pxCutscene->Timer;
        }
        return;
    }
    if (m_bInitialised == true) {
        DeInitPage();
    }
} // pdbx: the closing brace's line entry is line 1724


// match: 0x00D40500
void Asura_Cutscene_Event_GUIMenu::RenderAfterTrigger(Asura_Cutscene *pxCutscene)
{
} // pdbx: the closing brace's line entry is line 1729

// match: 0x00D40540
void Asura_Cutscene_Event_GUIMenu::Trigger(Asura_Cutscene *pxCutscene)
{
    if (m_fTriggerTime + m_fDuration > pxCutscene->Timer) {
        Asura_GUIMenu_Menu_Page *pxMenu = Asura_GUIMenu_System::GetMenuPageByID(m_uGUIMenuHash);
        if (pxMenu != NULL) {
            m_fLastUpdateTime = m_fTriggerTime;
            InitPage();
        } else {




            ASURA_ASSERT(false, "Hash return no menu");
        }
    }
} // pdbx: the closing brace's line entry is line 1746
// match: 0x00D40650
void Asura_Cutscene_Event_GUIMenu::Finish()
{
    DeInitPage();
    m_bInitialised = false;
} // pdbx: the closing brace's line entry is line 1753















// match: 0x00D406B0
void Asura_Cutscene_Event_GUIMenu::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    int iCurrentChunkVersion;
    xStream >> iCurrentChunkVersion;
    switch (iCurrentChunkVersion) {
    case CURRENT_CHUNK_VERSION:
        {
            Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);
            xStream >> m_uGUIMenuHash;
            xStream >> m_fDuration;
        }
        break;
    default:
        {





            ASURA_ASSERTF(false, "Unknown chunk version (%d) in Asura_Cutscene_Event_GUIMenu", iCurrentChunkVersion);
        }
        break;
    }
} // pdbx: the closing brace's line entry is line 1792

















// match: 0x00D40830
Asura_Cutscene_Event_ConsoleVar::Asura_Cutscene_Event_ConsoleVar(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(26, pxCutscene), m_eValueType(CONSOLE_VAR_INVALID)
{
}
// match: 0x00D40D20
void Asura_Cutscene_Event_ConsoleVar::Initialise()
{
    Asura_Cutscene_Event::Initialise();
    switch (m_xConsoleVar.GetType()) {
    case Asura_CommandConsole_VarRepository::Var::TYPE_BOOLEAN:
        {
            m_eValueType = CONSOLE_VAR_BOOL;
            bool bValue;
            m_xConsoleVar.GetBoolValue(bValue);
            m_xOriginalValue.SetValue(bValue, NULL);
        }
        break;
    case Asura_CommandConsole_VarRepository::Var::TYPE_INT:
        {
            m_eValueType = CONSOLE_VAR_INT;
            int iValue;
            m_xConsoleVar.GetIntValue(iValue);
            m_xOriginalValue.SetValue(iValue, NULL);
        }
        break;
    case Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT:
        {
            m_eValueType = CONSOLE_VAR_FLOAT;
            float fValue;
            m_xConsoleVar.GetFloatValue(fValue);
            m_xOriginalValue.SetValue(fValue, NULL);
        }
        break;
    default:
        {

            ASURA_ASSERT(false, "unsupported variable type");
        }
        break;
    }
} // pdbx: the closing brace's line entry is line 1851
// match: 0x00D40F70
void Asura_Cutscene_Event_ConsoleVar::Finish()
{
    switch (m_eValueType) {
    case CONSOLE_VAR_BOOL:
        {
            m_xConsoleVar.SetBoolValue(m_xOriginalValue.GetBoolValue());
        }
        break;
    case CONSOLE_VAR_INT:
        {
            m_xConsoleVar.SetIntValue(m_xOriginalValue.GetIntValue());
        }
        break;
    case CONSOLE_VAR_FLOAT:
        {
            m_xConsoleVar.SetFloatValue(m_xOriginalValue.GetFloatValue());
        }
        break;
    default:
        {

            ASURA_ASSERT(false, "unsupported variable type");
        }
        break;
    }
} // pdbx: the closing brace's line entry is line 1878
// match: 0x00D410C0
void Asura_Cutscene_Event_ConsoleVar::Trigger(Asura_Cutscene *)
{

    switch (m_eValueType) {
    case CONSOLE_VAR_BOOL:
        {
            bool bValue;
            if (Asura_StringUtil::GetBoolValue(m_xValue.GetString(), &bValue)) {
                m_xConsoleVar.SetBoolValue(bValue);
            } else {



                ASURA_ASSERTF(false, "failed to get bool value from %s", m_xValue.GetString());
            }
        }
        break;
    case CONSOLE_VAR_INT:
        {
            int iValue;
            if (Asura_StringUtil::GetIntValue(m_xValue.GetString(), &iValue, false)) {
                m_xConsoleVar.SetIntValue(iValue);
            } else {



                ASURA_ASSERTF(false, "failed to get int value from %s", m_xValue.GetString());
            }
        }
        break;
    case CONSOLE_VAR_FLOAT:
        {
            float fValue;
            if (Asura_StringUtil::GetFloatValue(m_xValue.GetString(), &fValue)) {
                m_xConsoleVar.SetFloatValue(fValue);
            } else {



                ASURA_ASSERTF(false, "failed to get float value from %s", m_xValue.GetString());
            }
        }
        break;
    default:
        {
            ASURA_ASSERT(false, "unsupported variable type");
        }
        break;
    }
} // pdbx: the closing brace's line entry is line 1929
















// match: 0x00D41480
void Asura_Cutscene_Event_ConsoleVar::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    int iCurrentChunkVersion;
    xStream >> iCurrentChunkVersion;
    switch (iCurrentChunkVersion) {
    case CURRENT_CHUNK_VERSION:
        {
            Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);
            xStream >> m_xValue;
            m_xConsoleVar.ReadFromChunkStream(xStream);
        }
        break;
    default:
        {





            ASURA_ASSERTF(false, "Unknown chunk version (%d) in Asura_Cutscene_Event_ConsoleVar", iCurrentChunkVersion);
        }
        break;
    }
} // pdbx: the closing brace's line entry is line 1970










// data: 0x01B9A983
bool Asura_Cutscene_Event_HDRSettings::s_bHDRSet = false;
// data: 0x01B9A990
Asura_CameraData::HDRSettings Asura_Cutscene_Event_HDRSettings::s_xOriginalHDRSettings; // dynamic initializer 0x018BEC80





// match: 0x00D41600
Asura_Cutscene_Event_HDRSettings::Asura_Cutscene_Event_HDRSettings(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(27, pxCutscene)
    , m_fDuration(0.0f)
{
} // pdbx: the closing brace's line entry is line 1995
// match: 0x00D41750
void Asura_Cutscene_Event_HDRSettings::Finish()
{
    if (Asura_Cutscene_Event_HDRSettings::s_bHDRSet) {
        Asura_Cutscene_Event_HDRSettings::s_bHDRSet = false;
        Asura_Camera::SetHDRSettings(Asura_Cutscene_Event_HDRSettings::s_xOriginalHDRSettings);
    }
}



// match: 0x00D41810
void Asura_Cutscene_Event_HDRSettings::UpdateAfterTrigger(Asura_Cutscene *pxCutscene)
{
    if (Asura_Cutscene_Event_HDRSettings::s_bHDRSet) {
        if (pxCutscene->Timer > m_fTriggerTime + m_fDuration) {

            Asura_Cutscene_Event_HDRSettings::s_bHDRSet = false;

            Asura_Camera::SetHDRSettings(Asura_Cutscene_Event_HDRSettings::s_xOriginalHDRSettings);

        }
    }
} // pdbx: the closing brace's line entry is line 2020

// match: 0x00D418B0
void Asura_Cutscene_Event_HDRSettings::Trigger(Asura_Cutscene *pxCutscene)
{
    if (m_fTriggerTime + m_fDuration > pxCutscene->Timer) {
        if (!Asura_Cutscene_Event_HDRSettings::s_bHDRSet) {

            Asura_Camera::GetHDRSettings(Asura_Cutscene_Event_HDRSettings::s_xOriginalHDRSettings);
            Asura_Cutscene_Event_HDRSettings::s_bHDRSet = true;
        }
        Asura_Camera::SetHDRSettings(m_xHDRSettings);
    }
}

































// match: 0x00D419B0
void Asura_Cutscene_Event_HDRSettings::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    int iCurrentChunkVersion;
    xStream >> iCurrentChunkVersion;
    if (iCurrentChunkVersion > CURRENT_CHUNK_VERSION) {




        ASURA_ASSERTF(false, "Unknown chunk version (%d) in Asura_Cutscene_Event_HDRSettings", iCurrentChunkVersion);
        return;
    }
    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);
    xStream >> m_fDuration;
    xStream >> m_xHDRSettings.m_bDynamicExposure;
    xStream >> m_xHDRSettings.m_fAdaptationRate;
    xStream >> m_xHDRSettings.m_fFixedLuminance;
    xStream >> m_xHDRSettings.m_fKeyValue;
    xStream >> m_xHDRSettings.m_fMaxLuminance;
    xStream >> m_xHDRSettings.m_fMinLuminance;
    xStream >> m_xHDRSettings.m_fWhitePoint;
    if (iCurrentChunkVersion >= 1) {
        xStream >> m_xHDRSettings.m_fBlackPoint;
    }
    if (iCurrentChunkVersion >= 2) {
        xStream >> m_xHDRSettings.m_bBloomEnabled;
        xStream >> m_xHDRSettings.m_fBloomCutoff;
        xStream >> m_xHDRSettings.m_fBloomStrength;
        xStream >> m_xHDRSettings.m_fBloomRadius;
        xStream >> m_xHDRSettings.m_iBloomBlurPasses;
        xStream >> m_xHDRSettings.m_fBloomBlurAlphaBlend;
    }
}






























// match: 0x00D41C30
Asura_Cutscene_Event_FacialAnimation::Asura_Cutscene_Event_FacialAnimation(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(28, pxCutscene)
{
    m_uAnimID = 0u;
    m_uAnimationFlags = 0u;
}


// match: 0x00D41D70
void Asura_Cutscene_Event_FacialAnimation::Trigger(Asura_Cutscene *pxCutscene)
{
    Asura_Cutscene_Event::Trigger(pxCutscene);
    if (m_pxTargetActor != NULL) {
        if (m_pxTargetActor->IsHierarchyActor()) {
            bool bLooped = (m_uAnimationFlags & 1) ? true : false;
            Asura_Cutscene_Actor_Hierarchy *pxActor = static_cast<Asura_Cutscene_Actor_Hierarchy *>(m_pxTargetActor);
            pxActor->PlayFacialAnimation(m_uAnimID, m_fNextTriggerTime, bLooped);
        }
    }
} // pdbx: the closing brace's line entry is line 2151





































// match: 0x00D41E60
Asura_Cutscene_Event_MixerPreset::Asura_Cutscene_Event_MixerPreset(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(29, pxCutscene)
{
    m_uMixerPreset = 0u;
}


// match: 0x00D41FA0
void Asura_Cutscene_Event_MixerPreset::Trigger(Asura_Cutscene *pxCutscene)
{
    Asura_Cutscene_Event::Trigger(pxCutscene);

    pxCutscene->SetMixerPreset(m_uMixerPreset);
}















// match: 0x00D42010
Asura_Cutscene_Event_DialogueEvent::Asura_Cutscene_Event_DialogueEvent(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(30, pxCutscene)
{
    m_uDialogueEvent = 0u;
    m_uSpeaker = 999u;
    m_iPlaybackHandle = -1;
    m_bAllowPlayPastFinish = false;
}
// match: 0x00D42120
Asura_Cutscene_Event_DialogueEvent::~Asura_Cutscene_Event_DialogueEvent()
{
} // pdbx: the closing brace's line entry is line 2231

// match: 0x00D42180
void Asura_Cutscene_Event_DialogueEvent::Finish()
{
    if (m_iPlaybackHandle != -1) {
        Asura_Dialogue_System::Stop(m_iPlaybackHandle);
    }
} // pdbx: the closing brace's line entry is line 2239

// match: 0x00D421F0
void Asura_Cutscene_Event_DialogueEvent::UpdateAfterTrigger(Asura_Cutscene *pxCutscene)
{
    if (m_iPlaybackHandle != -1) {
        if (!Asura_Dialogue_System::IsPlaying(m_iPlaybackHandle)) {
            Asura_Dialogue_System::FinishedWithHandle(m_iPlaybackHandle);
        }
    }
} // pdbx: the closing brace's line entry is line 2250


// match: 0x00D42270
void Asura_Cutscene_Event_DialogueEvent::Trigger(Asura_Cutscene *pxCutscene)
{
    if (m_iPlaybackHandle != -1) {
        Asura_Dialogue_System::Stop(m_iPlaybackHandle);
    }
    if (m_uDialogueEvent != 0u) {
        if (!pxCutscene->IsAdvancingToTime()) {
            const Asura_Dialogue_Event *pxEvent = Asura_Dialogue_System::FindEvent(m_uDialogueEvent);
            if (pxEvent == NULL) {





                ASURA_ASSERTF(false, "Failed to find dialogue event with hash %X", m_uDialogueEvent);
                return;
            }
            Asura_Dialogue_System::PlayEvent(pxEvent, m_uSpeaker, &m_iPlaybackHandle);
            m_bAllowPlayPastFinish = (pxCutscene->m_iCutsceneFlags & 0x40000) != 0;
            if (m_bAllowPlayPastFinish) {
                Asura_Dialogue_System::FinishedWithHandle(m_iPlaybackHandle);
            }
        }
    }
} // pdbx: the closing brace's line entry is line 2277





























// match: 0x00D42400
Asura_Cutscene_Event_MaterialResponseOverride::Asura_Cutscene_Event_MaterialResponseOverride(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(31, pxCutscene)
{
    m_uOverrideHash = 0u;
}


// match: 0x00D42540
void Asura_Cutscene_Event_MaterialResponseOverride::Trigger(Asura_Cutscene *pxCutscene)
{
    Asura_Cutscene_Event::Trigger(pxCutscene);

    if (m_uOverrideHash == 0u) {

        Asura_MaterialResponse_System::ResetCurrentOverrideMap();

        return;
    }
    Asura_MaterialResponse_System::SetCurrentOverrideMap(m_uOverrideHash);

}




















// match: 0x00D425C0
Asura_Cutscene_Event_SkinElementVisibility::Asura_Cutscene_Event_SkinElementVisibility(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(32, pxCutscene)
{
}

// match: 0x00D42730
void Asura_Cutscene_Event_SkinElementVisibility::Trigger(Asura_Cutscene *pxCutscene)
{
    Asura_Cutscene_Event::Trigger(pxCutscene);
    if (m_pxTargetActor == NULL)
        return;

    if (!m_pxTargetActor->IsHierarchyActor())
        return;

    Asura_Cutscene_Actor_Hierarchy *pxActor = static_cast<Asura_Cutscene_Actor_Hierarchy *>(m_pxTargetActor);
    Asura_Animation *pxAnim = pxActor->GetAnimation();
    if (pxAnim == NULL) {
        return;
    }
    for (unsigned int i = 0u; i < m_xElementsToShow.GetSize(); i++) {
        pxAnim->SetSkinElementVisibility(m_xElementsToShow[i], true);
    }
    for (unsigned int i = 0u; i < m_xElementsToHide.GetSize(); i++) {
        pxAnim->SetSkinElementVisibility(m_xElementsToHide[i], false);
    }
} // pdbx: the closing brace's line entry is line 2378


























// match: 0x00D428B0
Asura_Cutscene_Event_FSFX::Asura_Cutscene_Event_FSFX(Asura_Cutscene *pxCutscene)
    : Asura_Cutscene_Event(33, pxCutscene)
{
    m_fDuration = 0.0f;
    m_fIntensity = 1.0f;
    m_bHasSetFSFX = false;
    m_pxTemplate = new Asura_FSFX_Template;
}
// match: 0x00D42A20
Asura_Cutscene_Event_FSFX::~Asura_Cutscene_Event_FSFX()
{
    UnSetFSFX();
    delete m_pxTemplate;
} // pdbx: the closing brace's line entry is line 2416


















// match: 0x00D42B50
void Asura_Cutscene_Event_FSFX::Trigger(Asura_Cutscene *pxCutscene)
{
    Asura_Cutscene_Event::Trigger(pxCutscene);

    Asura_Cutscene_System::SetFSFX(m_pxTemplate, m_fIntensity);
    m_bHasSetFSFX = m_pxTemplate != NULL;
}
// match: 0x00D42C30
void Asura_Cutscene_Event_FSFX::UpdateAfterTrigger(Asura_Cutscene *pxCutscene)
{
    if (m_fDuration != 0.0f && m_bHasSetFSFX) {
        if (pxCutscene->Timer > m_fTriggerTime + m_fDuration) {

            UnSetFSFX();
        }
    }
    Asura_Cutscene_Event::UpdateAfterTrigger(pxCutscene);
}


// match: 0x00D42CE0
void Asura_Cutscene_Event_FSFX::Finish()
{
    UnSetFSFX();
    Asura_Cutscene_Event::Finish();
} // pdbx: the closing brace's line entry is line 2462

// match: 0x00D42D40
void Asura_Cutscene_Event_FSFX::UnSetFSFX()
{
    if (m_bHasSetFSFX) {
        if (Asura_Cutscene_System::GetFSFX() == m_pxTemplate) {
            Asura_Cutscene_System::SetFSFX(NULL, 0.0f);
        }
        m_bHasSetFSFX = false;
    }
} // pdbx: the closing brace's line entry is line 2474

// pdbx: globals the PDB places in Asura_Cutscene_Event.obj (their lines are not recorded):
//   0x0193E30C  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x0193E310  const float LargeFloat;
//   0x0193E314  const float Pi;
//   0x0193E318  const float fSQRT_2;
//   0x01B9A983  bool Asura_Cutscene_Event_HDRSettings::s_bHDRSet;
//   0x01B9A988  const float fONE_OVER_SQRT_2;

// pdbx: functions the PDB places in Asura_Cutscene_Event.obj whose lines are in other files (or that have none):
//   0x00D41960  Asura_Camera::GetHDRSettings  c:\sourcecode\asura_root\asura\independent\camera\asura_camera.h:524
//   0x00D417C0  Asura_Camera::SetHDRSettings  c:\sourcecode\asura_root\asura\independent\camera\asura_camera.h:525
//   0x00D43210  Asura_Callback_Wrapper_1Arg<void,float const >::Asura_Callback_Wrapper_1Arg<void,float const >  c:\sourcecode\asura_root\asura\independent\core\asura_callback.h:762
//   0x00D43260  Asura_Callback_Wrapper_1Arg<void,float const >::~Asura_Callback_Wrapper_1Arg<void,float const >  c:\sourcecode\asura_root\asura\independent\core\asura_callback.h:792
//   0x00D42E00  Asura_Callback_Wrapper_1Arg<void,float const >::IsValid  c:\sourcecode\asura_root\asura\independent\core\asura_callback.h:817
//   0x00D42EA0  Asura_Callback_Wrapper_1Arg<void,float const >::Execute  c:\sourcecode\asura_root\asura\independent\core\asura_callback.h:830
//   0x00D431D0  Asura_Graph<float>::GetNumDiscreteSamples  c:\sourcecode\asura_root\asura\independent\core\asura_graph.h:798
//   0x00D43110  Asura_Graph<float>::GetDiscreteSample  c:\sourcecode\asura_root\asura\independent\core\asura_graph.h:818
//   0x00D42F20  Asura_Graph<float>::GetAverageValue  c:\sourcecode\asura_root\asura\independent\core\asura_graph.h:832
//   0x00D40050  Asura_Maths::Lerp  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:385
//   0x00D3B930  Asura_Cutscene::IsAdvancingToTime  c:\sourcecode\asura_root\asura\independent\cutscene\asura_cutscene.h:117
//   0x00D3D190  Asura_Cutscene_Actor_Camera::GetFOV  c:\sourcecode\asura_root\asura\independent\cutscene\asura_cutscene_actor.h:400
//   0x00D3D4C0  Asura_Cutscene_Actor_Camera::SetFOV  c:\sourcecode\asura_root\asura\independent\cutscene\asura_cutscene_actor.h:401
//   0x00D3FD00  Asura_Cutscene_Actor_Camera::GetPlayerControlYawLimit  c:\sourcecode\asura_root\asura\independent\cutscene\asura_cutscene_actor.h:431
//   0x00D3FD40  Asura_Cutscene_Actor_Camera::GetPlayerControlPitchLimit  c:\sourcecode\asura_root\asura\independent\cutscene\asura_cutscene_actor.h:432
//   0x00D3FD80  Asura_Cutscene_Actor_Camera::SetPlayerControlYawLimit  c:\sourcecode\asura_root\asura\independent\cutscene\asura_cutscene_actor.h:433
//   0x00D3FDD0  Asura_Cutscene_Actor_Camera::SetPlayerControlPitchLimit  c:\sourcecode\asura_root\asura\independent\cutscene\asura_cutscene_actor.h:434
//   0x00D3A460  Asura_Cutscene_Event::~Asura_Cutscene_Event  c:\sourcecode\asura_root\asura\independent\cutscene\asura_cutscene_event.h:87
//   0x00D3A2F0  Asura_Cutscene_Event::PreDestructionCleanup  c:\sourcecode\asura_root\asura\independent\cutscene\asura_cutscene_event.h:104
//   0x00D3A330  Asura_Cutscene_Event::Finish  c:\sourcecode\asura_root\asura\independent\cutscene\asura_cutscene_event.h:107
//   0x00D3A370  Asura_Cutscene_Event::RenderAfterTrigger  c:\sourcecode\asura_root\asura\independent\cutscene\asura_cutscene_event.h:110
//   0x00D3A3B0  Asura_Cutscene_Event::LoadFiles  c:\sourcecode\asura_root\asura\independent\cutscene\asura_cutscene_event.h:111
//   0x00D3DC10  Asura_Cutscene_Event::AffectsActor  c:\sourcecode\asura_root\asura\independent\cutscene\asura_cutscene_event.h:122
//   0x00D3E9F0  Asura_Cutscene_Event::GetType  c:\sourcecode\asura_root\asura\independent\cutscene\asura_cutscene_event.h:123
//   0x00D3B3D0  Asura_Cutscene_Event_TemplateWrapper::Asura_Cutscene_Event_TemplateWrapper  c:\sourcecode\asura_root\asura\independent\cutscene\asura_cutscene_event.h:591
//   0x00D42BE0  Asura_Cutscene_System::SetFSFX  c:\sourcecode\asura_root\asura\independent\cutscene\asura_cutscene_system.h:320
//   0x00D42DC0  Asura_Cutscene_System::GetFSFX  c:\sourcecode\asura_root\asura\independent\cutscene\asura_cutscene_system.h:321
//   0x00D40A20  Asura_GUIMenu_ConsoleItem::~Asura_GUIMenu_ConsoleItem  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_commandconsole.h:59
//   0x00D40B20  Asura_GUIMenu_ConsoleItem::GetName  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_commandconsole.h:61
//   0x00D40A80  Asura_GUIMenu_ConsoleItem::Update  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_commandconsole.h:74
//   0x00D40AC0  Asura_GUIMenu_ConsoleItem::Copy  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_commandconsole.h:75
//   0x00D40B60  Asura_GUIMenu_ConsoleItem::SetName  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_commandconsole.h:76
//   0x00D40BC0  Asura_GUIMenu_ConsoleItem::IsConsoleVar  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_commandconsole.h:77
//   0x00D409C0  Asura_GUIMenu_ConsoleVar::~Asura_GUIMenu_ConsoleVar  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_commandconsole.h:125
//   0x00D40F30  Asura_GUIMenu_ConsoleVar::GetType  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_commandconsole.h:128
//   0x00D40C70  Asura_GUIMenu_ConsoleVar::IsConsoleVar  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_commandconsole.h:137
//   0x00D3E980  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00D3DB90  Asura_Maths::FloatToInt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:274
//   0x00D43090  Asura_Maths::FloatToInt_Chop  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:291
//   0x018BEBD0  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x00D3A3F0  Asura_Cutscene_Event::`scalar deleting destructor'  (no line entries)
//   0x00D3B440  Asura_Cutscene_Event_TemplateWrapper::`scalar deleting destructor'  (no line entries)
//   0x00D3B4B0  Asura_Cutscene_Event_TemplateWrapper::~Asura_Cutscene_Event_TemplateWrapper  (no line entries)
//   0x00D3BB50  Asura_Cutscene_Event_AnimationChange::`scalar deleting destructor'  (no line entries)
//   0x00D3BBC0  Asura_Cutscene_Event_AnimationChange::~Asura_Cutscene_Event_AnimationChange  (no line entries)
//   0x00D3C230  Asura_Cutscene_Event_SecondaryAnimation::`scalar deleting destructor'  (no line entries)
//   0x00D3C2A0  Asura_Cutscene_Event_SecondaryAnimation::~Asura_Cutscene_Event_SecondaryAnimation  (no line entries)
//   0x00D3CA40  Asura_Cutscene_Event_TextureAnimation::`scalar deleting destructor'  (no line entries)
//   0x00D3CAB0  Asura_Cutscene_Event_TextureAnimation::~Asura_Cutscene_Event_TextureAnimation  (no line entries)
//   0x00D3CCD0  Asura_Cutscene_Event_TimeScale::`scalar deleting destructor'  (no line entries)
//   0x00D3CD40  Asura_Cutscene_Event_TimeScale::~Asura_Cutscene_Event_TimeScale  (no line entries)
//   0x00D3CFC0  Asura_Cutscene_Event_FieldOfView::`scalar deleting destructor'  (no line entries)
//   0x00D3D030  Asura_Cutscene_Event_FieldOfView::~Asura_Cutscene_Event_FieldOfView  (no line entries)
//   0x00D3D590  Asura_Cutscene_Event_Trigger::`scalar deleting destructor'  (no line entries)
//   0x00D3D600  Asura_Cutscene_Event_Trigger::~Asura_Cutscene_Event_Trigger  (no line entries)
//   0x00D3D830  Asura_Cutscene_Event_LoopBack::`scalar deleting destructor'  (no line entries)
//   0x00D3D8A0  Asura_Cutscene_Event_LoopBack::~Asura_Cutscene_Event_LoopBack  (no line entries)
//   0x00D3DCE0  Asura_Cutscene_Event_Attachment::`scalar deleting destructor'  (no line entries)
//   0x00D3DD50  Asura_Cutscene_Event_Attachment::~Asura_Cutscene_Event_Attachment  (no line entries)
//   0x00D3DFB0  Asura_Cutscene_Event_AttachmentControl::`scalar deleting destructor'  (no line entries)
//   0x00D3E370  Asura_Cutscene_Event_Fade::`scalar deleting destructor'  (no line entries)
//   0x00D3E3E0  Asura_Cutscene_Event_Fade::~Asura_Cutscene_Event_Fade  (no line entries)
//   0x00D3E710  Asura_Cutscene_Event_Subtitle::`scalar deleting destructor'  (no line entries)
//   0x00D3E780  Asura_Cutscene_Event_Subtitle::~Asura_Cutscene_Event_Subtitle  (no line entries)
//   0x00D3EAB0  Asura_Cutscene_Event_Sound::`scalar deleting destructor'  (no line entries)
//   0x00D3EB20  Asura_Cutscene_Event_Sound::~Asura_Cutscene_Event_Sound  (no line entries)
//   0x00D3EBF0  Asura_Cutscene_Event_ChangeCamera::`scalar deleting destructor'  (no line entries)
//   0x00D3EC60  Asura_Cutscene_Event_ChangeCamera::~Asura_Cutscene_Event_ChangeCamera  (no line entries)
//   0x00D3EDE0  Asura_Cutscene_Event_ChangeCameraTarget::`scalar deleting destructor'  (no line entries)
//   0x00D3EE50  Asura_Cutscene_Event_ChangeCameraTarget::~Asura_Cutscene_Event_ChangeCameraTarget  (no line entries)
//   0x00D3EFD0  Asura_Cutscene_Event_Hide::`scalar deleting destructor'  (no line entries)
//   0x00D3F040  Asura_Cutscene_Event_Hide::~Asura_Cutscene_Event_Hide  (no line entries)
//   0x00D3F220  Asura_Cutscene_Event_Unhide::`scalar deleting destructor'  (no line entries)
//   0x00D3F290  Asura_Cutscene_Event_Unhide::~Asura_Cutscene_Event_Unhide  (no line entries)
//   0x00D3F490  Asura_Cutscene_Event_ChangeCameraShake::`scalar deleting destructor'  (no line entries)
//   0x00D3F500  Asura_Cutscene_Event_ChangeCameraShake::~Asura_Cutscene_Event_ChangeCameraShake  (no line entries)
//   0x00D3F750  Asura_Cutscene_Event_SetAlpha::`scalar deleting destructor'  (no line entries)
//   0x00D3F7C0  Asura_Cutscene_Event_SetAlpha::~Asura_Cutscene_Event_SetAlpha  (no line entries)
//   0x00D3FAB0  Asura_Cutscene_Event_ChangePlayerCameraControl::`scalar deleting destructor'  (no line entries)
//   0x00D3FB20  Asura_Cutscene_Event_ChangePlayerCameraControl::~Asura_Cutscene_Event_ChangePlayerCameraControl  (no line entries)
//   0x00D402A0  Asura_Cutscene_Event_GUIMenu::`scalar deleting destructor'  (no line entries)
//   0x00D40310  Asura_Cutscene_Event_GUIMenu::~Asura_Cutscene_Event_GUIMenu  (no line entries)
//   0x00D408D0  Asura_Cutscene_Event_ConsoleVar::`scalar deleting destructor'  (no line entries)
//   0x00D40940  Asura_Cutscene_Event_ConsoleVar::~Asura_Cutscene_Event_ConsoleVar  (no line entries)
//   0x00D40C00  Asura_GUIMenu_ConsoleItem::`scalar deleting destructor'  (no line entries)
//   0x00D40CB0  Asura_GUIMenu_ConsoleVar::`scalar deleting destructor'  (no line entries)
//   0x00D41690  Asura_Cutscene_Event_HDRSettings::`scalar deleting destructor'  (no line entries)
//   0x00D41700  Asura_Cutscene_Event_HDRSettings::~Asura_Cutscene_Event_HDRSettings  (no line entries)
//   0x00D41CB0  Asura_Cutscene_Event_FacialAnimation::`scalar deleting destructor'  (no line entries)
//   0x00D41D20  Asura_Cutscene_Event_FacialAnimation::~Asura_Cutscene_Event_FacialAnimation  (no line entries)
//   0x00D41EE0  Asura_Cutscene_Event_MixerPreset::`scalar deleting destructor'  (no line entries)
//   0x00D41F50  Asura_Cutscene_Event_MixerPreset::~Asura_Cutscene_Event_MixerPreset  (no line entries)
//   0x00D420B0  Asura_Cutscene_Event_DialogueEvent::`scalar deleting destructor'  (no line entries)
//   0x00D42480  Asura_Cutscene_Event_MaterialResponseOverride::`scalar deleting destructor'  (no line entries)
//   0x00D424F0  Asura_Cutscene_Event_MaterialResponseOverride::~Asura_Cutscene_Event_MaterialResponseOverride  (no line entries)
//   0x00D42650  Asura_Cutscene_Event_SkinElementVisibility::`scalar deleting destructor'  (no line entries)
//   0x00D426C0  Asura_Cutscene_Event_SkinElementVisibility::~Asura_Cutscene_Event_SkinElementVisibility  (no line entries)
//   0x00D429B0  Asura_Cutscene_Event_FSFX::`scalar deleting destructor'  (no line entries)
//   0x00D42AE0  Asura_FSFX_Template::`scalar deleting destructor'  (no line entries)
//   0x018FC280  `dynamic atexit destructor for 'Asura_Cutscene_Event_TimeScale::s_xProjectTimeScaleCallback''  (no line entries)
