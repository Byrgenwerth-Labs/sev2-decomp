#include "Cutscene/Asura_Cutscene_Attachment.h"
#include "Cutscene/Asura_Cutscene.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Texture_Streaming.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/DynamicLight/Asura_ClientEntity_DynamicLight.h"
#include "Entity/ParticleGenerator/Asura_ClientEntity_PFX_Effect.h"
#include "Entity/Triggers/Asura_ClientEntity_SoundController.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "SpecialFX/Asura_Corona_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"




























// match: 0x00D34760
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_Cutscene_Attachment *Asura_Cutscene_Attachment::AllocateAttachment(Asura_Cutscene_Actor_Hierarchy *pxActor, int iType)
{

    {
        Asura_Cutscene_Attachment *pxAttachment = Project_AllocateAttachment(pxActor, iType);
        if (pxAttachment) { return pxAttachment; }
    }

    switch (iType)
    {
        case AsuraCutsceneAttachment_Hierarchy:
            return new Asura_Cutscene_Attachment_Hierarchy(pxActor);

        case AsuraCutsceneAttachment_Actor:
            return new Asura_Cutscene_Attachment_Actor(pxActor);

        case AsuraCutsceneAttachment_Entity:
            return new Asura_Cutscene_Attachment_Entity(pxActor);

        case AsuraCutsceneAttachment_Corona:
            return new Asura_Cutscene_Attachment_Corona(pxActor);

        case AsuraCutsceneAttachment_PFX:
            return new Asura_Cutscene_Attachment_PFX(pxActor);

        case AsuraCutsceneAttachment_SoundEvent:
            return new Asura_Cutscene_Attachment_SoundEvent(pxActor);

        case AsuraCutsceneAttachment_Container:
            return new Asura_Cutscene_Attachment_Container(pxActor);
    }


    ASURA_ASSERT(0, "Unknown attachment type");
    return NULL;
}

// match: 0x00D34B70
Asura_Cutscene_Attachment::Asura_Cutscene_Attachment(Asura_Cutscene_Actor_Hierarchy *pxActor)
{
    m_pxActor = pxActor;
    m_uFlags = 1;
    m_bActive = false;
    m_uID = 0;
    m_pxAnimation = NULL;
    m_xOffsetOrient.Identity();
    m_xOffsetPos.Zero();
}
// match: 0x00D34E50
Asura_Cutscene_Attachment::~Asura_Cutscene_Attachment()
{
}












// match: 0x00D34EC0
bool Asura_Cutscene_Attachment::GetPosition(Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xMat)
{
    Asura_Animation *pxParentAnimation = m_pxActor->GetAnimation();
    if (!pxParentAnimation) return false;
    if (m_xMarkerName.IsBlank()) return false;



    Asura_Matrix_3x3 xMatRel;
    Asura_Vector_3 xPosRel;

    if (!pxParentAnimation->GetMarkerLocationFromHash(m_xMarkerName.GetHash(), &xPosRel, &xMatRel, false, -1)) return false;

    if (m_uFlags & 2)
    {

        Asura_Matrix_3x3 xOffsetMat;
        m_xOffsetOrient.ToMatrix(xOffsetMat);

        xPosRel += m_xOffsetPos * xMatRel;
        xMatRel = xMatRel * xOffsetMat;
    }



    xPos = m_pxActor->Position + xPosRel * m_pxActor->Orientation;
    xMat = m_pxActor->Orientation * xMatRel;

    return true;
}
// match: 0x00D35110
void Asura_Cutscene_Attachment::SetMarkerName(Asura_String &xMarkerName)
{
    m_xMarkerName = xMarkerName;
}
// match: 0x00D35170
void Asura_Cutscene_Attachment::Initialise()
{
    if (m_uFlags & 1)
    {
        Activate(true);
    }
}
// match: 0x00D351D0
void Asura_Cutscene_Attachment::Finish()
{
    Activate(false);
}
// match: 0x00D35230
void Asura_Cutscene_Attachment::Activate(bool bActive)
{
    if (m_bActive != bActive)
    {
        m_bActive = bActive;
        HandleActiveStatusChange();
    }




    if (m_pxActor->GetAnimation() && !m_xMarkerName.IsBlank() && bActive)
    {

        const char *szAttachmentName = m_xName.IsBlank() ? "<unnamed>" : m_xName.GetString();



        ASURA_ASSERTF(m_pxActor->GetAnimation()->HasMarker(m_xMarkerName.GetHash()), "Cutscene attachment '%s' is attached to non-existent marker point '%s' on skin '%s'.", szAttachmentName, m_xMarkerName.GetString(), m_pxActor->GetSkinName());
    }
}
// match: 0x00D35430
bool Asura_Cutscene_Attachment::IsPlayingOnServer()
{
    Asura_Cutscene *pxCutscene = GetCutscene();



    return pxCutscene->PlaysOnServer;
}


















// match: 0x00D354D0
void Asura_Cutscene_Attachment::SetTexturePriority()
{

    if (m_pxAnimation)
    {
        Asura_Texture_Streaming_System::SetTexturePriority(m_pxAnimation, 1.0f);
    }

}






// match: 0x00D35540
Asura_Cutscene_Attachment_Hierarchy::Asura_Cutscene_Attachment_Hierarchy(Asura_Cutscene_Actor_Hierarchy *pxActor) : Asura_Cutscene_Attachment(pxActor)
{
    for (int i = 0; i < 3; ++i)
    {
        m_aiSkinID[i] = -1;
    }
    m_iAnimID = -1;
    m_pxAnimAttachment = NULL;
}
// match: 0x00D356A0
Asura_Cutscene_Attachment_Hierarchy::~Asura_Cutscene_Attachment_Hierarchy()
{
    ASURA_ASSERT(!m_pxAnimation, "Should already have been deallocated");
    ASURA_ASSERT(m_pxAnimAttachment == 0, "Expecting animation attachment to be deleted by now");

}
// match: 0x00D357C0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Cutscene_Attachment_Hierarchy::Initialise() {

    if (!IsPlayingOnServer())
    {
        if (m_aiSkinID[0] != -1)
        {
            Asura_String &xSkinName = GetCutscene()->SkinNames.GetName(m_aiSkinID[0]);
            if (xSkinName.GetLength())
            {

                if (!m_pxAnimation)
                {
                    m_pxAnimation = new Asura_Animation(xSkinName.GetHash());
                    ASURA_ASSERT(m_pxAnimation, "");
                }
                else
                {
                    m_pxAnimation->SetSkin(xSkinName.GetHash(), 0);
                }


                for (int i = 1; i < 3; ++i)
                {
                    if (m_aiSkinID[i] == -1) continue;
                    Asura_String &xOtherSkinName = GetCutscene()->SkinNames.GetName(m_aiSkinID[i]);
                    if (xOtherSkinName.IsBlank()) continue;

                    m_pxAnimation->SetSkin(xOtherSkinName.GetHash(), i);
                }


                if (m_iAnimID != -1)
                {
                    Asura_String &xAnimationName = GetCutscene()->AnimationNames.GetName(m_iAnimID);
                    if (xAnimationName.GetLength())
                    {
                        Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_Tween(0.0f, false);
                        if (pxBlend) { pxBlend->SetWeight(1.0f); }
                        const unsigned int uAnimationFlags = 0x10009;
                        Asura_AnimationController_Animation *pxController = m_pxAnimation->CreateControllerAnimation(uAnimationFlags, 0, xAnimationName.GetHash(), pxBlend, NULL);
                        if (pxController) { pxController->Play(); }
                    }
                }
            }
        }
    }


    Asura_Cutscene_Attachment::Initialise();

}
// match: 0x00D35B20
void Asura_Cutscene_Attachment_Hierarchy::Finish()
{
    Asura_Cutscene_Attachment::Finish();

    delete m_pxAnimation;
    m_pxAnimation = NULL;

}
// match: 0x00D35BE0
void Asura_Cutscene_Attachment_Hierarchy::HandleActiveStatusChange()
{
    if (m_xMarkerName.IsBlank()) return;

    if (IsPlayingOnServer())
    {
        ASURA_ASSERT(false, "server cutscenes not supported");

    } else

    {
        Asura_Animation *pxParentAnimation = m_pxActor->GetAnimation();
        if (!pxParentAnimation) return;
        if (!m_pxAnimation) return;

        if (m_bActive)
        {
            if (!m_xMarkerName.IsBlank())
            {
                ASURA_ASSERT(!m_pxAnimAttachment, "Attachment shouldn't already exist");
                m_pxAnimAttachment = new Asura_AnimationAttachment_Animation(m_pxAnimation, false);
                if (m_uFlags & 2)
                {
                    m_pxAnimAttachment->SetMarkerPointOffset(m_xOffsetPos, m_xOffsetOrient);
                }
                m_pxAnimAttachment->LinkAttachment(pxParentAnimation, m_xMarkerName.GetString(), false);
            }

        }

        else if (m_pxAnimAttachment)
        {
            if (m_pxAnimAttachment->IsLinked())
            {
                m_pxAnimAttachment->UnlinkAttachment();
            }
            delete m_pxAnimAttachment;
            m_pxAnimAttachment = NULL;
        }

    }
}






















































// match: 0x00D35F30
void Asura_Cutscene_Attachment_Hierarchy::PreDestructionCleanup()
{

    Asura_Cutscene *pxCutscene = GetCutscene();
    ASURA_ASSERT(pxCutscene, "");


    if (m_iAnimID != -1)
    {
        pxCutscene->AnimationNames.RemoveName(m_iAnimID);
        pxCutscene->AnimationFileNames.RemoveName(m_iAnimID);
        m_iAnimID = -1;
    }
    for (int i = 0; i < 3; ++i)
    {
        if (m_aiSkinID[i] != -1)
        {
            pxCutscene->SkinNames.RemoveName(m_aiSkinID[i]);
            pxCutscene->SkinFileNames.RemoveName(m_aiSkinID[i]);
            m_aiSkinID[i] = -1;
        }
    }

    Asura_Cutscene_Attachment::PreDestructionCleanup();
}
































// match: 0x00D360B0
Asura_Cutscene_Attachment_Actor::Asura_Cutscene_Attachment_Actor(Asura_Cutscene_Actor_Hierarchy *pxActor) : Asura_Cutscene_Attachment(pxActor)
{
    m_pxAttachedActor = NULL;
}










// match: 0x00D36240
void Asura_Cutscene_Attachment_Actor::Initialise()
{

    m_pxAttachedActor = NULL;

    Asura_Cutscene *pxCutscene = GetCutscene();

    for (int i = 0; i < pxCutscene->NumberOfActors; ++i)
    {

        if (m_xAttachedActorName == pxCutscene->Actors[i]->ActorName)
        {
            m_pxAttachedActor = pxCutscene->Actors[i];
            break;
        }

    }


    Asura_Cutscene_Attachment::Initialise();
}
// match: 0x00D36320
void Asura_Cutscene_Attachment_Actor::HandleActiveStatusChange()
{
    if (!m_pxAttachedActor) return;

    if (IsPlayingOnServer())
    {
        ASURA_ASSERT(false, "server cutscenes not supported");

    } else {

        if (m_bActive && m_pxAttachedActor->m_bAttached)
        {
            ASURA_ASSERT(0, "Actor is being used by 2 attachments at once");
            m_bActive = false;
        }
        m_pxAttachedActor->m_bAttached = m_bActive;
    }
}
// match: 0x00D36490
void Asura_Cutscene_Attachment_Actor::Update(float fFrameTime)
{
    if (!m_bActive) return;

    if (m_pxAttachedActor)
    {

        Asura_Matrix_3x3 xMat;
        Asura_Vector_3 xPos;

        if (GetPosition(xPos, xMat))
        {
            m_pxAttachedActor->Position = xPos;
            m_pxAttachedActor->Orientation = xMat;
        }
    }
}
// match: 0x00D365A0
void Asura_Cutscene_Attachment_Actor::Render()
{
    if (!m_bActive) return;

    if (m_pxAttachedActor)
    {



        m_pxAttachedActor->m_bAttached = false;
        m_pxAttachedActor->Render();
        m_pxAttachedActor->m_bAttached = true;
    }

}
// match: 0x00D36640
void Asura_Cutscene_Attachment_Actor::RenderShadow()
{
    if (!m_bActive || !m_pxAttachedActor) return;

    m_pxAttachedActor->m_bAttached = false;
    m_pxAttachedActor->RenderShadow();
    m_pxAttachedActor->m_bAttached = true;
}
// match: 0x00D366E0
void Asura_Cutscene_Attachment_Actor::SetTexturePriority()
{
    if (!m_bActive || !m_pxAttachedActor) return;

    m_pxAttachedActor->m_bAttached = false;
    m_pxAttachedActor->SetTexturePriority();
    m_pxAttachedActor->m_bAttached = true;
}




















// match: 0x00D36780
Asura_Cutscene_Attachment_Entity::Asura_Cutscene_Attachment_Entity(Asura_Cutscene_Actor_Hierarchy *pxActor)
    : Asura_Cutscene_Attachment(pxActor), m_xLastEntityPositionSet(0.0f, 0.0f, 0.0f), m_uEntityGUID(ASURA_GUID_UNREGISTERED), m_usEntityClassification(0), m_bHasUpdated(false), m_bEntityTypeAsserted(false)
{
}













// match: 0x00D36940
void Asura_Cutscene_Attachment_Entity::HandleActiveStatusChange()
{
    if (m_uEntityGUID == ASURA_GUID_UNREGISTERED) { return; }

    if (IsPlayingOnServer())
    {
        ASURA_ASSERT(false, "server cutscenes not supported");

    } else

    {

        bool bIgnoreModuleLinking = (GetCutscene()->m_iCutsceneFlags & 0x10) ? true : false;
        ActivateEntity(m_uEntityGUID, m_usEntityClassification, m_bActive, bIgnoreModuleLinking);

        if (m_bActive)
        {

            m_bHasUpdated = false;
            UpdatePosition();
        }
    }
}
// match: 0x00D36A80
void Asura_Cutscene_Attachment_Entity::Initialise()
{

    Asura_Entity_Client *pxEntity = Asura_Entity_Client::FindEntity(m_uEntityGUID, true);
    if (!pxEntity)
    {
        m_usEntityClassification = 0;
        return;
    }

    m_usEntityClassification = pxEntity->GetClassification();

    Asura_Cutscene_Attachment::Initialise();
}
// match: 0x00D36B20
void Asura_Cutscene_Attachment_Entity::Finish()
{
    Asura_Cutscene_Attachment::Finish();
}

// match: 0x00D36B70
void Asura_Cutscene_Attachment_Entity::Render()
{
    UpdatePosition();
}
// match: 0x00D36BC0
void Asura_Cutscene_Attachment_Entity::UpdatePosition()
{
    if (!m_bActive || m_uEntityGUID == ASURA_GUID_UNREGISTERED) { return; }


    Asura_Matrix_3x3 xOri;
    Asura_Vector_3 xPos;

    if (GetPosition(xPos, xOri))
    {

        if (!m_bHasUpdated || !xPos.ApproximatelyEquals(m_xLastEntityPositionSet, 0.000001f))
        {
            bool bEntityTypeOkay = MoveEntity(m_uEntityGUID, m_usEntityClassification, xPos, xOri, !m_bHasUpdated);
            if (!bEntityTypeOkay)
            {

                if (!m_bEntityTypeAsserted)
                {
                    ASURA_ASSERTF(false, "Unexpected entity type for attachment.\nCutscene %s.\nAttachment %s", GetCutscene()->CutsceneName.GetString(), m_xName.GetString());
                    m_bEntityTypeAsserted = true;
                }
            }


            m_xLastEntityPositionSet = xPos;
            m_bHasUpdated = true;
        }
    }
}
// match: 0x00D36E10
void Asura_Cutscene_Attachment_Entity::ActivateEntity(unsigned int uGUID, unsigned short usClassification, bool bActivate, bool bIgnoreModuleLinking)
{
    switch (usClassification)
    {

        case AsuraEntityClass_SoundController:
        {
            Asura_ClientEntity_SoundController *pxController = Asura_ClientEntity_SoundController::FindEntity(uGUID);
            if (pxController)
            {
                if (bActivate)
                { pxController->Trigger(); }
                else
                { pxController->Activate(false); }
            }
            break;
        }

        case AsuraEntityClass_PFX_Effect:
        {
            Asura_ClientEntity_PFX_Effect *pxPFXEffect = Asura_ClientEntity_PFX_Effect::FindEntity(uGUID);
            if (pxPFXEffect)
            {
                pxPFXEffect->Activate(bActivate);
            }
            break;
        }

















        case AsuraEntityClass_DynamicLight:
        {
            const unsigned short usMsgID = static_cast<unsigned short>(bActivate ? ASURA_MSG_ACTIVATE : ASURA_MSG_DEACTIVATE);
            Asura_Message *pxMessage = Asura_Network::CreateMessage(usMsgID, 0, 0, NULL);
            if (pxMessage)
            {
                pxMessage->SetEntityClassification(AsuraEntityClass_DynamicLight);
                pxMessage->SetToGuid(uGUID);
                pxMessage->SetFromGuid(Asura_Network::GetClientID());

                Asura_Network::Send(pxMessage, true, true);
            }
        }
    }





}




// match: 0x00D37170
bool Asura_Cutscene_Attachment_Entity::MoveEntity(unsigned int uGUID, unsigned short usClassification, const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOri, bool bFirstUpdate)
{
    switch (usClassification)
    {
        case AsuraEntityClass_SoundController:
        {
            Asura_ClientEntity_SoundController *pxController = Asura_ClientEntity_SoundController::FindEntity(uGUID);
            pxController->SetPosition(xPos);
            break;
        }

        case AsuraEntityClass_PFX_Effect:
        {
            Asura_ClientEntity_PFX_Effect *pxPFXEffect = Asura_ClientEntity_PFX_Effect::FindEntity(uGUID);
            if (pxPFXEffect)
            {
                pxPFXEffect->SetPositionAndOrientation(xPos, xOri, bFirstUpdate);
            }
            break;
        }

        case AsuraEntityClass_DynamicLight:
        {
            Asura_ClientEntity_DynamicLight *pxLight = Asura_ClientEntity_DynamicLight::FindEntity(uGUID);
            if (pxLight)
            {
                pxLight->SetPositionAndOrientation(xPos, xOri);
            }
            break;
        }

        default:
            return false;
    }

    return true;
}













// match: 0x00D372E0
Asura_Cutscene_Attachment_Corona::Asura_Cutscene_Attachment_Corona(Asura_Cutscene_Actor_Hierarchy *pxActor) : Asura_Cutscene_Attachment(pxActor)
{
    m_fRed = 0.5f;
    m_fGreen = 0.5f;
    m_fBlue = 0.5f;
    m_fSize = 0.25f;
    m_uCoronaFlags = 1;
    m_iTextureID = -1;
    m_iTextureIDForSave = -1;

    m_pxAnimationAttachment = NULL;
}



































// match: 0x00D374D0
void Asura_Cutscene_Attachment_Corona::HandleActiveStatusChange()
{
    if (m_bActive)
    {
        Asura_Animation *pxParentAnimation = m_pxActor->GetAnimation();
        if (!pxParentAnimation) return;
        if (m_iTextureID == -1) return;


        int iHandle = Asura_Corona_System::CreateCorona();
        if (iHandle == -1) return;

        Asura_Corona_System::SetRadius(iHandle, m_fSize);
        Asura_Corona_System::SetTextureIndex(iHandle, m_iTextureID);
        Asura_Corona_System::SetColour(iHandle, m_fRed, m_fGreen, m_fBlue);
        Asura_Corona_System::SetFlag_UseDirectionEffect(iHandle, m_uCoronaFlags & 1);
        Asura_Corona_System::SetFlag_DontFadeWithDistance(iHandle, true);


        m_pxAnimationAttachment = new Asura_AnimationAttachment_Corona(iHandle, true);
        if (m_uFlags & 2)
        {
            m_pxAnimationAttachment->SetMarkerPointOffset(m_xOffsetPos, m_xOffsetOrient);
        }



        m_pxAnimationAttachment->LinkAttachment(pxParentAnimation, m_xMarkerName.GetString(), false);

    }
    else if (m_pxAnimationAttachment)
    {
        m_pxAnimationAttachment->UnlinkAttachment();
        Asura_Corona_System::DestroyCorona(m_pxAnimationAttachment->GetCoronaHandle());
        delete m_pxAnimationAttachment;
        m_pxAnimationAttachment = NULL;
    }
}






// match: 0x00D37A80
Asura_Cutscene_Attachment_PFX::Asura_Cutscene_Attachment_PFX(Asura_Cutscene_Actor_Hierarchy *pxActor) : Asura_Cutscene_Attachment(pxActor)
{
    m_uEffectTemplateHash = 0;
    m_uEffectID = ASURA_PFX_INVALID_EFFECT_ID;
    m_bHasUpdatedPosition = false;
}



















// match: 0x00D37C10
void Asura_Cutscene_Attachment_PFX::Finish()
{

    if (m_uEffectID != ASURA_PFX_INVALID_EFFECT_ID)
    {
        Asura_PFX_System::StopEffect(m_uEffectID, true);
        m_uEffectID = ASURA_PFX_INVALID_EFFECT_ID;
    }

    Asura_Cutscene_Attachment::Finish();
}
// match: 0x00D37C90
void Asura_Cutscene_Attachment_PFX::HandleActiveStatusChange()
{
    if (m_bActive)
    {

        if (m_uEffectID != ASURA_PFX_INVALID_EFFECT_ID)
        {
            Asura_PFX_System::StopEffect(m_uEffectID, true);
            m_uEffectID = ASURA_PFX_INVALID_EFFECT_ID;
        }

        if (m_uEffectTemplateHash)
        {



            m_uEffectID = Asura_PFX_Effect::Create(Asura_Maths::ZeroVector3, Asura_Maths::IdentityMatrix3x3, m_uEffectTemplateHash, NULL, 0xf, ASURA_GUID_UNREGISTERED, NULL);


            m_bHasUpdatedPosition = false;
            UpdatePosition();
        }
    }
    else if (m_uEffectID != ASURA_PFX_INVALID_EFFECT_ID)
    {
        Asura_PFX_System::StopEffect(m_uEffectID, false);
    }
}
// match: 0x00D37D90
void Asura_Cutscene_Attachment_PFX::Update(float fTime)
{
    Asura_Cutscene_Attachment::Update(fTime);

    UpdatePosition();
}
// match: 0x00D37E00
void Asura_Cutscene_Attachment_PFX::UpdatePosition()
{
    if (!m_bActive) return;

    if (m_uEffectID != ASURA_PFX_INVALID_EFFECT_ID)
    {
        Asura_Matrix_3x3 xMat;
        Asura_Vector_3 xPos;

        if (GetPosition(xPos, xMat))
        {
            Asura_PFX_System::SetEffectPosition(m_uEffectID, xPos, xMat, !m_bHasUpdatedPosition);
            m_bHasUpdatedPosition = true;
        }
    }
}






// match: 0x00D37F20
Asura_Cutscene_Attachment_SoundEvent::Asura_Cutscene_Attachment_SoundEvent(Asura_Cutscene_Actor_Hierarchy *pxActor) : Asura_Cutscene_Attachment(pxActor)
{
    m_uSoundEvent = 0;
    m_fTriggerRadius = 0.0f;
    m_uSoundFlags = 0;
    m_iSoundHandle = ASURA_INVALID_HANDLE;
    m_bHasTriggered = false;
}





















// match: 0x00D380D0
void Asura_Cutscene_Attachment_SoundEvent::Finish()
{

    if (m_iSoundHandle != ASURA_INVALID_HANDLE)
    {
        Asura_Sound_Event_System::Stop(m_iSoundHandle, -1.0f, true);
        m_iSoundHandle = ASURA_INVALID_HANDLE;
    }
    m_bHasTriggered = false;

    Asura_Cutscene_Attachment::Finish();
}
// match: 0x00D38170
void Asura_Cutscene_Attachment_SoundEvent::HandleActiveStatusChange()
{
    if (m_bActive)
    {
        if (m_uSoundEvent)
        {


            m_bHasTriggered = false;
        }

    } else {

        if (m_iSoundHandle != ASURA_INVALID_HANDLE)
        {
            Asura_Sound_Event_System::Stop(m_iSoundHandle, -1.0f, true);
            m_iSoundHandle = ASURA_INVALID_HANDLE;
        }
        m_bHasTriggered = false;
    }
}
// match: 0x00D38220
void Asura_Cutscene_Attachment_SoundEvent::Update(float fTime)
{
    Asura_Cutscene_Attachment::Update(fTime);

    UpdatePosition();
}
// match: 0x00D38290
void Asura_Cutscene_Attachment_SoundEvent::UpdatePosition()
{
    if (!m_bActive) return;


    Asura_Matrix_3x3 xMat;
    Asura_Vector_3 xAttachmentPos;
    if (!GetPosition(xAttachmentPos, xMat)) return;


    Asura_Vector_3 xSoundPos((m_uSoundFlags & 4) ? *Asura_Camera::GetPosition() : xAttachmentPos);


    bool bInTriggerRadius = true;
    if (m_uSoundFlags & 1)
    {
        if ((xAttachmentPos - *Asura_Camera::GetPosition()).Magnitude() > m_fTriggerRadius)
        {
            bInTriggerRadius = false;
        }
    }

    if (m_iSoundHandle == ASURA_INVALID_HANDLE && m_uSoundEvent && !m_bHasTriggered)
    {
        if (bInTriggerRadius)
        {

            const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(m_uSoundEvent);
            if (pxEvent)
            {
                Asura_Sound_Event_System::PlayEvent(pxEvent, &m_iSoundHandle, &xSoundPos, 1.0f, ASURA_GUID_UNREGISTERED, 1.0f);
            }
            m_bHasTriggered = true;
        }
    }
    else if (m_iSoundHandle != ASURA_INVALID_HANDLE)
    {
        if (Asura_Sound_Event_System::IsPlaying(m_iSoundHandle))
        {
            Asura_Sound_Event_System::UpdatePosition(m_iSoundHandle, xSoundPos);

        } else {

            Asura_Sound_Event_System::Stop(m_iSoundHandle, -1.0f, true);
            m_iSoundHandle = ASURA_INVALID_HANDLE;
        }
    }

    if (m_bHasTriggered && (m_uSoundFlags & 2))
    {



        if (!bInTriggerRadius && m_iSoundHandle == ASURA_INVALID_HANDLE)
        {
            m_bHasTriggered = false;
        }
    }
}







// match: 0x00D38600
Asura_Cutscene_Attachment_Container::Asura_Cutscene_Attachment_Container(Asura_Cutscene_Actor_Hierarchy *pxActor) : Asura_Cutscene_Attachment(pxActor)
{
    m_uContainer = 0;
    m_pxContainerAttachment = NULL;
}
// match: 0x00D387C0
Asura_Cutscene_Attachment_Container::~Asura_Cutscene_Attachment_Container()
{
    ASURA_ASSERT(m_pxContainerAttachment == 0, "Expecting container attachment to be deleted by now");
    delete m_pxContainerAttachment;
}





















// match: 0x00D388F0
void Asura_Cutscene_Attachment_Container::Initialise()
{
















    Asura_Cutscene_Attachment::Initialise();
}
// match: 0x00D38940
void Asura_Cutscene_Attachment_Container::Finish()
{
    Asura_Cutscene_Attachment::Finish();

}

// match: 0x00D38990
void Asura_Cutscene_Attachment_Container::HandleActiveStatusChange()
{
    if (IsPlayingOnServer())
    {
        ASURA_ASSERT(0, "Container attachments not implemented for server cutscenes");

    } else {

        Asura_Animation *pxParentAnimation = m_pxActor->GetAnimation();
        if (!pxParentAnimation) return;

        if (m_bActive)
        {
            if (!m_xMarkerName.IsBlank())
            {
                ASURA_ASSERT(!m_pxContainerAttachment, "Attachment shouldn't already exist");
                m_pxContainerAttachment = new Asura_AnimationAttachment_ClientContainerInstance(m_uContainer, m_xInputState, ASURA_GUID_UNREGISTERED);
                if (m_uFlags & 2)
                {
                    m_pxContainerAttachment->SetMarkerPointOffset(m_xOffsetPos, m_xOffsetOrient);
                }
                m_pxContainerAttachment->LinkAttachment(pxParentAnimation, m_xMarkerName.GetString(), false);
            }

        }

        else if (m_pxContainerAttachment)
        {
            if (m_pxContainerAttachment->IsLinked())
            {
                m_pxContainerAttachment->UnlinkAttachment();
            }
            delete m_pxContainerAttachment;
            m_pxContainerAttachment = NULL;
        }
    }

}
