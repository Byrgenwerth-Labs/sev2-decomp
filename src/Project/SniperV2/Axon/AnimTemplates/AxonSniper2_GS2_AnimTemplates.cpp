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
// stop: incomplete: lifted draft (attachment blueprint and client-actor network branches missing)
void Sniper2_GS2_AnimSequenceData_Handler::UpdateFromAnimFlags()
{
    if (GetOwnerPhyObj() == NULL) return;
    if (GetOwnerPhyObj()->GetAnimation() == NULL) return;
    DestroyAttachment();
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
// stop: incomplete: lifted draft (tween-type blend constructors and client-actor branches missing)
void Sniper2_GS2_AnimSequenceData_Handler::PlayExitAnim(const Asura_MetaTag_Query &xMetaTagContext, const Axon_Gamescene_AnimTemplate_Entry &xExitEntry)
{
    if (GetAnimTemplate() == NULL) return;
    if (!GetOwnerPhyObj()) return;
    const unsigned int uAnimHash = xExitEntry.CalcAnimHashIDToPlay(xMetaTagContext, 999u);
    if (uAnimHash == 0u) return;
    Asura_Animation *pxAnimation = GetOwnerPhyObj()->GetAnimation();
    if (pxAnimation == NULL) return;
    Asura_AnimationController_Group *pxGamesceneGroup = GetGamesceneAnimGroup(true);
    if (pxGamesceneGroup != NULL) {
        Asura_AnimationBlend_Tween *pxAnimBlend = new Asura_AnimationBlend_Tween(0.0f, false);
        if (pxAnimBlend != NULL) {
            pxAnimBlend->SetPlayOnStateIn(true);
        }
        Asura_AnimationController_Animation *pxExitAnimController = pxAnimation->CreateControllerAnimation(0x80007, GetMainAnimPriority(), uAnimHash, pxAnimBlend, pxGamesceneGroup);
        if (pxExitAnimController != NULL) {
            m_uExitAnimControllerHash = pxExitAnimController->GetControllerHash();
        }
    }
}
