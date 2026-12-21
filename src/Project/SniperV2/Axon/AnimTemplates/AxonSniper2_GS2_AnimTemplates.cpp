#include "AnimTemplates/AxonSniper2_GS2_AnimTemplates.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Asura_PhysicalObject_AttachmentManager.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Animation/Sniper2_AnimFlags.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/Sniper2_Messages.h"

























// match: 0x01465F80
Axon_Gamescene_AnimTemplate_System *Axon_Gamescene_AnimTemplate_System::Project_CreateAnimTemplateSystem()
{
    return new Sniper2_Gamescene_AnimTemplate_System;
}





// match: 0x01466240
// Sniper2_GS2_AnimSequenceData_Handler::Sniper2_GS2_AnimSequenceData_Handler
Sniper2_GS2_AnimSequenceData_Handler::Sniper2_GS2_AnimSequenceData_Handler()
    : m_uAttachmentID(0u), m_uExitAnimControllerHash(0u)

{
    SetGamesceneAnimGroupData(0u, 512u);
}
// match: 0x014663A0
bool Sniper2_GS2_AnimSequenceData_Handler::CanBeDestroyed() const
{
    bool bCanBeDestroyed = Axon_GS2_AnimSequenceData_Handler::CanBeDestroyed();

    if (!GetOwnerPhyObj()) return bCanBeDestroyed;

    const Asura_Animation *pxAnimation = GetOwnerPhyObj()->GetAnimation();
    if (pxAnimation == NULL) return bCanBeDestroyed;

    const Asura_AnimationController_Animation *pxExitAnimController = pxAnimation->GetControllerAnimationFromHash(m_uExitAnimControllerHash);

    if (pxExitAnimController == NULL || pxExitAnimController->IsFinished()) {

        return bCanBeDestroyed;

    } else {

        return false;
    }
}
// match: 0x014664E0
void Sniper2_GS2_AnimSequenceData_Handler::DestroyAttachment()
{

    if (m_uAttachmentID != 0u) {

        Asura_PhysicalObject_AttachmentManager *pxAttachManager = GetOwnerPhyObj()->GetAttachmentManager();
        if (pxAttachManager != NULL) {

            pxAttachManager->DestroyAttachment(m_uAttachmentID);
        }
    }
}
// match: 0x014665B0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_GS2_AnimSequenceData_Handler::UpdateFromAnimFlags() {
    Axon_GS2_AnimSequenceData_Handler::UpdateFromAnimFlags();
    Asura_AnimationController_Group *pxGroup;
    if (GetOwnerPhyObj() == NULL || GetOwnerPhyObj()->GetAnimation() == NULL) {

        return;
    }


    pxGroup = GetGamesceneAnimGroup(false);
    const int iFlags = (pxGroup != NULL) ? pxGroup->GetFlagsForLastFrame() : 0;


    if (iFlags & SNIPER2_ANIMFLAG_TRIGGER_ATTACHMENT) {

        if (GetAnimTemplate()) {



            const Asura_Blueprint *pxAttachmentBP = Asura_Blueprint_System::GetBlueprintByHashID(0xD3F3CBB0, GetAnimTemplate()->GetAttachmentBlueprintHash());
            if (pxAttachmentBP != NULL) {



                const unsigned int uAttachmentID = pxAttachmentBP->GetParameterAsHash(0xD1Bu, pxAttachmentBP->GetHashID());


                Asura_PhysicalObject_AttachmentManager *pxAttachManager = GetOwnerPhyObj()->GetAttachmentManager();
                if (pxAttachManager != NULL && !pxAttachManager->DoesAttachmentExist(uAttachmentID)) {

                    m_uAttachmentID = pxAttachManager->AddAttachment(pxAttachmentBP, uAttachmentID, 0u, 0u);


                    const unsigned int uContainerInitialState = pxAttachmentBP->GetParameterAsHash(0xACA6EACE, 0u);
                    if (uContainerInitialState != 0u) {

                        pxAttachManager->ChangeAttachmentState(m_uAttachmentID, uContainerInitialState, 0u);
                    }
                }
            }
        }
    }
    else if (iFlags & SNIPER2_ANIMFLAG_TRIGGER_DETACHMENT) {

        DestroyAttachment();
    }


    if (iFlags & SNIPER2_ANIMFLAG_STOW_WEAPON) {

        Sniper2_ClientEntity_Actor *pxClientActor = Sniper2_ClientEntity_Actor::FindEntity(GetOwnerPhyObj()->GetGuid());
        if (pxClientActor != NULL && !pxClientActor->IsWeaponHolstered()) {

            Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_STOW_WEAPON, 0u, 0, NULL);
            pxMessage->SetToGuid(GetOwnerPhyObj()->GetGuid());
            pxMessage->SetFromGuid(GetOwnerPhyObj()->GetGuid());
            pxMessage->UseGuaranteedDelivery();
            Asura_Network::Send(pxMessage, true, true);
        }
    }
    else if (iFlags & SNIPER2_ANIMFLAG_UNSTOW_WEAPON) {

        DestroyAttachment();

        Sniper2_ClientEntity_Actor *pxClientActor = Sniper2_ClientEntity_Actor::FindEntity(GetOwnerPhyObj()->GetGuid());
        if (pxClientActor != NULL && pxClientActor->IsWeaponHolstered()) {

            Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_UNSTOW_WEAPON, 0u, 0, NULL);
            pxMessage->SetToGuid(GetOwnerPhyObj()->GetGuid());
            pxMessage->SetFromGuid(GetOwnerPhyObj()->GetGuid());
            pxMessage->UseGuaranteedDelivery();
            Asura_Network::Send(pxMessage, true, true);
        }
    }
    else if (iFlags & SNIPER2_ANIMFLAG_STOW_WEAPON_BINK) {

        Sniper2_ClientEntity_Actor *pxClientActor = Sniper2_ClientEntity_Actor::FindEntity(GetOwnerPhyObj()->GetGuid());
        if (pxClientActor != NULL && !pxClientActor->IsWeaponHolstered()) {

            Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_BINK_STOW_WEAPON, 0u, 0, NULL);
            pxMessage->SetToGuid(GetOwnerPhyObj()->GetGuid());
            pxMessage->SetFromGuid(GetOwnerPhyObj()->GetGuid());
            pxMessage->UseGuaranteedDelivery();
            Asura_Network::Send(pxMessage, true, true);
        }
    }
}
// match: 0x01466CA0
bool Sniper2_GS2_AnimSequenceData_Handler::CanPlayExitAnim()
{
    if (!GetOwnerPhyObj() || !GetOwnerPhyObj()->GetAnimation()) {

        return false;
    }


    const int iFlags = GetOwnerPhyObj()->GetAnimation()->GetFlagsForAllAnimsLastFrame();

    return (iFlags & SNIPER2_ANIMFLAG_EXIT_ANIM) ? true : false;
}

// match: 0x01466D90
void Sniper2_GS2_AnimSequenceData_Handler::PlayExitAnim(const Asura_MetaTag_Query &xMetaTagContext, const Axon_Gamescene_AnimTemplate_Entry &xExitEntry)
{
    if (GetAnimTemplate() == NULL || GetOwnerPhyObj() == NULL) return;



    const unsigned int uAnimHash = xExitEntry.CalcAnimHashIDToPlay(xMetaTagContext, (GetOwnerPhyObj() != NULL) ? GetOwnerPhyObj()->GetGuid() : ASURA_GUID_UNREGISTERED);

    if (uAnimHash == 0u) return;


    Sniper2_ClientEntity_Actor *pxClientActor = Sniper2_ClientEntity_Actor::FindEntity(GetOwnerPhyObj()->GetGuid());
    if (pxClientActor != NULL && (pxClientActor->IsBeingStealthKilled() || pxClientActor->IsDead())) return;

    Asura_Animation *pxAnimation = GetOwnerPhyObj()->GetAnimation();
    if (pxAnimation == NULL) return;

    Asura_AnimationController_Group *pxGamesceneGroup = GetGamesceneAnimGroup(true);

    if (pxGamesceneGroup != NULL) {
        Asura_AnimationBlend *pxAnimBlend;
        Asura_AnimationController_Animation *pxExitAnimController;



        if (xExitEntry.GetTweenType() == Axon_Gamescene_AnimTemplate_Entry::TT_ANIMATED)

            pxAnimBlend = new Asura_AnimationBlend_AnimatedTween(xExitEntry.GetTweenInTime(), 0.0f, false);

        else if (xExitEntry.GetTweenType() == Axon_Gamescene_AnimTemplate_Entry::TT_STANDARD) {

            pxAnimBlend = new Asura_AnimationBlend_Tween(xExitEntry.GetTweenInTime(), 0.0f, false);

            if (pxAnimBlend != NULL) {

                static_cast<Asura_AnimationBlend_Tween *>(pxAnimBlend)->SetPlayOnStateIn(true);
            }
        }
        else if (xExitEntry.GetTweenType() == Axon_Gamescene_AnimTemplate_Entry::TT_SECONDARY) {

            pxAnimBlend = new Asura_AnimationBlend_Secondary(
                Asura_Random::GetFloat(
                    xExitEntry.GetMinBlendWeight(),
                    xExitEntry.GetMaxBlendWeight()),
                xExitEntry.GetTweenInTime(),
                0.0f);

        } else {


            pxAnimBlend = new Asura_AnimationBlend_Tween(0.0f, false);
            if (pxAnimBlend != NULL) {

                static_cast<Asura_AnimationBlend_Tween *>(pxAnimBlend)->SetPlayOnStateIn(true);
            }
        }






        pxExitAnimController = pxAnimation->CreateControllerAnimation(0x80007, GetMainAnimPriority(), uAnimHash, pxAnimBlend, pxGamesceneGroup);

        if (pxExitAnimController != NULL) {

            m_uExitAnimControllerHash = pxExitAnimController->GetControllerHash();
        }
    }
}
