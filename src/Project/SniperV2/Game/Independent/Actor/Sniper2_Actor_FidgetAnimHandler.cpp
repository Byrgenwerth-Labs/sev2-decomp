#include "Actor/Sniper2_Actor_FidgetAnimHandler.h"
#include "Actor/Sniper2_Actor_AnimationHandler.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Sniper2_Animation_BodyRig.h"
#include "AnimTemplates/Axon_Gamescene_AnimSequenceData.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplate_System.h"
#include "Core/Asura_Timers.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"
#include "Interface/Asura_CommandConsole.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Sniper2_Inventory_Item.h"






























// data: 0x01A391F0
static float dbg_fIdleTimeBeforeFidget = 3.0f;
// data: 0x01A391F4
static float dbg_fAIIdleTimeBeforeFidget = 0.5f;
// data: 0x01A391FC
static float dbg_fQuickTweenOuOnDeath = 0.1f;

// data: 0x01E67B64
float Sniper2_Actor_FidgetAnimHandler::s_fRestMinOverride = 0.0f;
// data: 0x01A391F8
float Sniper2_Actor_FidgetAnimHandler::s_fRestMaxOverride = 0.5f;










// match: 0x016EF380
Sniper2_Actor_FidgetAnimHandler::Sniper2_Actor_FidgetAnimHandler(Sniper2_ClientEntity_Actor &xOwner)
    : m_xOwner(xOwner), m_pxAnimSequenceHandler(NULL), m_uLastFrameFidgetAnimTemplate(0xFFFFFFFF)
{
    m_fFidgetTimer = 0.0f;
    m_fIdleTimer = 0.0f;
}

// match: 0x016EF4B0
Sniper2_Actor_FidgetAnimHandler::~Sniper2_Actor_FidgetAnimHandler()
{
    DestroyAnimSequenceHandler();
}

// match: 0x016EF510
void Sniper2_Actor_FidgetAnimHandler::AddConsoleVariables()
{
    Asura_CommandConsole::AddVar(L"Animation.Fidget.RestMinTimerOverride", &s_fRestMinOverride, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Animation.Fidget.RestMaxTimerOverride", &s_fRestMaxOverride, 0.0f, 1.0f);
}

// match: 0x016EF5A0
bool Sniper2_Actor_FidgetAnimHandler::IsPlayingFidget() const
{
    const float fIdleTimeBeforeFidget = m_xOwner.IsAIActor() ? dbg_fAIIdleTimeBeforeFidget : dbg_fIdleTimeBeforeFidget;
    return (m_fIdleTimer >= fIdleTimeBeforeFidget) && (m_pxAnimSequenceHandler != NULL) && m_pxAnimSequenceHandler->IsPlayingAnimSequence();
}
// match: 0x016EF6B0
// stop: CRC relocation CRC only (data CRC exact, 0 of 543 lines differ; RTC $LN label numbering)
void Sniper2_Actor_FidgetAnimHandler::Update()
{
    if (m_xOwner.IsDead() || m_xOwner.IsCarryingBody()) {
        if (m_xOwner.IsDead() && m_pxAnimSequenceHandler != NULL) {
            m_pxAnimSequenceHandler->RequestDestroyFidgets(dbg_fQuickTweenOuOnDeath);
        }
        return;
    }

    unsigned int uFidgetAnimTemplateID = GetFidgetAnimTemplateID();

    bool bIsIdle = m_xOwner.IsIdleForFidget();
    if (m_xOwner.GetAnimSequenceHandler() != NULL) {
        bIsIdle &= !m_xOwner.GetAnimSequenceHandler()->IsPlayingAnimSequence();
    }
    bIsIdle &= !m_xOwner.IsInCover(false);
    bIsIdle &= !m_xOwner.IsAiming();

    Asura_Movement_System *pxMovementSystem = m_xOwner.GetMovementSystem();
    if (pxMovementSystem != NULL && pxMovementSystem->IsMoveInProgress()) {
        const Sniper2_Move *pxMoveInProgress = static_cast<const Sniper2_Move *>(pxMovementSystem->GetCurrentMove());
        if (pxMoveInProgress != NULL) {
            bIsIdle &= pxMoveInProgress->AreFidgetsAllowed();
        }
    }

    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = m_xOwner.GetAnimationHandler();
    if (pxAnimHandler != NULL) {
        bIsIdle &= !pxAnimHandler->AreAnyFlinchPlaying();
    }

    Sniper2_Animation_BodyRig *pxBodyRig = (pxAnimHandler != NULL) ? static_cast<Sniper2_Actor_AnimationHandler *>(pxAnimHandler)->GetBodyRig() : NULL;
    if (pxBodyRig != NULL) {
        bIsIdle &= !pxBodyRig->IsTurning();
    }

    const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = m_xOwner.GetCurrentWeapon();
    if (pxCurrentWeapon != NULL) {
        if (!m_xOwner.GetIsTankCommander()) {
            bIsIdle &= pxCurrentWeapon->IsIdling(true);
        }
    }

    const Sniper2_Inventory_Item *pxCurrentItem = m_xOwner.GetCurrentItem();
    if (pxCurrentItem != NULL) {
        bIsIdle &= pxCurrentItem->IsIdling(true);
    }

    Asura_MetaTag_Query xMetaTagContext;
    m_xOwner.FetchCurrentMetaTagContext(xMetaTagContext);

    Asura_Iterator_RandomAccess<Asura_MetaTag_Query> xCurrentIt = xMetaTagContext.GetBegin();
    Asura_Iterator_RandomAccess<Asura_MetaTag_Query> xLastIt = m_xLastContext.GetBegin();
    while (xLastIt.IsValid() && xCurrentIt.IsValid() && (xLastIt.GetData() == xCurrentIt.GetData())) {
        xLastIt.Next();
        xCurrentIt.Next();
    }
    if (xLastIt.IsValid() || xCurrentIt.IsValid()) {
        bIsIdle = false;
        m_xLastContext.Clear();
        m_xOwner.FetchCurrentMetaTagContext(m_xLastContext);
    }

    if (bIsIdle) {
        m_fIdleTimer += Asura_Timers::GetGameTimeSlice();
    } else {
        m_fIdleTimer = 0.0f;
    }

    const float fIdleTimeBeforeFidget = m_xOwner.IsAIActor() ? dbg_fAIIdleTimeBeforeFidget : dbg_fIdleTimeBeforeFidget;
    if (!bIsIdle || m_fIdleTimer < fIdleTimeBeforeFidget) {
        uFidgetAnimTemplateID = 0xFFFFFFFF;
    }

    if (m_pxAnimSequenceHandler == NULL && uFidgetAnimTemplateID != 0xFFFFFFFF) {
        CreateAnimSequenceHandler();
        if (m_xOwner.IsPlayer()) {
            if (m_xOwner.GetAnimationHandler() != NULL) {
                m_xOwner.GetAnimationHandler()->ChangeWeaponLoweredTimer();
                m_xOwner.GetAnimationHandler()->ResetRestTweenTimer();
            }
        }
    }

    if (m_pxAnimSequenceHandler != NULL) {
        if (m_uLastFrameFidgetAnimTemplate != uFidgetAnimTemplateID) {
            m_uLastFrameFidgetAnimTemplate = uFidgetAnimTemplateID;
            m_fFidgetTimer = Axon_Gamescene_AnimTemplate_System::GetTimeForAnimSequence();
        }

        Axon_Gamescene_AnimSequenceData xData;
        xData.m_uAnimTemplateSequenceID = uFidgetAnimTemplateID;
        xData.m_fStartTimer = m_fFidgetTimer;
        xData.m_uFlags = 0u;
        xData.m_xPosition = Asura_Maths::ZeroVector3;
        xData.m_xOrientQ = Asura_Maths::IdentityQuat;

        m_pxAnimSequenceHandler->HandleData(xMetaTagContext, xData);
        m_pxAnimSequenceHandler->UpdateAnimSequence(xMetaTagContext);

        if (!m_pxAnimSequenceHandler->IsPlayingAnimSequence()) {
            DestroyAnimSequenceHandler();
            if (m_xOwner.IsPlayer()) {
                if (m_xOwner.GetAnimationHandler() != NULL) {
                    m_xOwner.GetAnimationHandler()->ResetRestTweenTimer();
                }
            }
        }
    }
}








// match: 0x016F0220
void Sniper2_Actor_FidgetAnimHandler::PlayBespokeFidget(unsigned int uAnim)
{
    if (m_xOwner.GetAnimation() != NULL) {
        unsigned int uAnimFlags = 0x1C00007;







        Asura_AnimationBlend_AnimatedTween *pxBlend = new Asura_AnimationBlend_AnimatedTween(0.2f, 0.2f, false);
        m_xOwner.GetAnimation()->CreateControllerAnimation(uAnimFlags, 0x3400, uAnim, pxBlend, 0);
    }
}

// match: 0x016F03D0
unsigned int Sniper2_Actor_FidgetAnimHandler::GetFidgetAnimTemplateID()
{
    unsigned int uForcedTemplate = m_xOwner.GetForcedFidgetOverride();
    if (uForcedTemplate != 0xFFFFFFFF) {
        return uForcedTemplate;
    }

    const Sniper2_Actor_AnimStateData *pxStateData = m_xOwner.GetCurrentAnimStateData();
    if (pxStateData != NULL) {
        return pxStateData->GetFidgetAnimTemplateID();
    }

    return 0xFFFFFFFF;
}

// match: 0x016F04D0
void Sniper2_Actor_FidgetAnimHandler::CreateAnimSequenceHandler()
{
    if (m_pxAnimSequenceHandler != NULL) return;

    m_pxAnimSequenceHandler = new Axon_GS2_AnimSequenceData_Handler();
    m_pxAnimSequenceHandler->SetParentAnimation(m_xOwner.GetAnimation());
    m_pxAnimSequenceHandler->SetGamesceneAnimGroupData(0u, 0x3400);
    m_pxAnimSequenceHandler->SetUseDestructiveTweeningIn(true);
    m_pxAnimSequenceHandler->SetDestroyAnimsWhenFinished(true);
    m_pxAnimSequenceHandler->SetAllowAnimDestructionFromTweenOverGroup(true);
    m_pxAnimSequenceHandler->SetDestroyGroupWhenEmpty(false);
    m_pxAnimSequenceHandler->SetFidgetsHaveSamePriority(true);
    m_pxAnimSequenceHandler->SetShouldPlayInParentGroup(true);
    m_pxAnimSequenceHandler->SetMainAnimPriority(0x3400);
    m_pxAnimSequenceHandler->SetFidgetAnimPriority(0x3400);
}

// match: 0x016F0880
void Sniper2_Actor_FidgetAnimHandler::DestroyAnimSequenceHandler()
{
    if (m_pxAnimSequenceHandler == NULL) {
        return;
    }

    delete m_pxAnimSequenceHandler;
    m_pxAnimSequenceHandler = NULL;
}
