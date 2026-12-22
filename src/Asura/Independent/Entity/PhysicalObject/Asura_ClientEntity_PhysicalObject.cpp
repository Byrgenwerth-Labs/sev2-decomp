#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Entity/Container/Asura_ClientEntity_Container.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Animation/Asura_Hierarchy.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Texture_Streaming.h"
#include "Core/Asura_Timers.h"
#include "Core/MetaElements/Asura_MetaTag_Query.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/PhysicalObject/Asura_PhysicalObject_AttachmentManager.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Asura_Moves.h"
#include "Entity/StaticMessages/PFX/Asura_Message_PlayPFXOnEntity.h"
#include "Entity/StaticMessages/PhysicalObject/Asura_Message_PhysicalObject_ChangeAnimation.h"
#include "Entity/StaticMessages/TextureAnimation/Asura_Message_TextureAnimation.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Asura_Network.h"
#include "Sound/Asura_Dialogue_System.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "SpecialFX/Asura_Skybox.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Teleport/Asura_Teleport_Messages.h"
#include "AnimTemplates/Axon_Gamescene_AnimSequenceData.h"

// RULE-EXCEPTION: R4, runtime member offset calculation from the message instance (guess: the macro and its name are ours)
#define ASURA_NETMSG_OFFSET(pxData, xMember) (reinterpret_cast<unsigned int>(&(pxData)->xMember) - reinterpret_cast<unsigned int>(pxData))



































// data: 0x01BA305C
Asura_Hashed_List<Asura_ClientEntity_PhysicalObject> Asura_ClientEntity_PhysicalObject::s_xList(6);






















// match: 0x00E11640
Asura_ClientEntity_PhysicalObject::Asura_ClientEntity_PhysicalObject(unsigned short usClassification)
    : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED), Asura_Entity_Renderable(usClassification), m_pxMovementSystem(NULL), m_pxAttachmentManager(NULL), m_pxGS2SequenceHandler(NULL), m_fHealth(0.0f), m_fLastHealthServerTimestamp(0.0f), m_fLastSkinIDServerTimestamp(0.0f), m_uFlags(0), m_uParentGuid(ASURA_GUID_UNREGISTERED), m_pxParentAttachment(NULL), m_fParentLinkServerTime(0.0f), m_iDialogueHandle(ASURA_INVALID_HANDLE), m_iSoundEventHandle(ASURA_INVALID_HANDLE) {
    s_xList.AddToList(this, true);

    Asura_Entity_Client::AddToUpdateableClientList(this);

    AddToLineOfSightList();
}
// match: 0x00E11840
Asura_ClientEntity_PhysicalObject::~Asura_ClientEntity_PhysicalObject()
{

    delete m_pxMovementSystem;

    delete m_pxAttachmentManager;

    if (m_pxGS2SequenceHandler != NULL)
    {
        delete m_pxGS2SequenceHandler;
    }

    if (m_bSkyboxObject)
    {
        Asura_Skybox::RemoveSkyboxObject(this);
    }


    Asura_Dialogue_System::Stop(m_iDialogueHandle);

    Asura_Sound_Event_System::Stop(m_iSoundEventHandle, -1.0f, true);

    s_xList.RemoveFromList(this);
}
// match: 0x00E11AD0
bool Asura_ClientEntity_PhysicalObject::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage == NULL) { return false; }


    if (m_pxMovementSystem && m_pxMovementSystem->HandleMessage(pxMessage))
    {
        return true;
    }


    if (m_pxAttachmentManager && m_pxAttachmentManager->HandleMessage(pxMessage))
    {
        return true;
    }

    switch (pxMessage->GetMsgID())
    {
    case ASURA_MSG_DESTRUCT:
    {
        SetAsDestroyed();
        return true;
    }


    case ASURA_MSG_CHANGE_ANIMATION:
    {
        const Asura_Message_PhysicalObject_ChangeAnimation *pxData = static_cast<const Asura_Message_PhysicalObject_ChangeAnimation *>(pxMessage->GetData());
        ASURA_ASSERT(pxMessage->GetDataSize() == sizeof(Asura_Message_PhysicalObject_ChangeAnimation), "MH: serious error. data size has changed");

        if (pxData->ShouldUseStartTime())
        {



            int iFlags = pxData->GetFlags();
            float fEndTime;
            if (pxData->ShouldUseEndTime())
            {
                fEndTime = pxData->GetEndTime();
                iFlags &= ~0x10000;
            }
            else
            {
                fEndTime = (pxData->GetFlags() & 0x20000) ? 0.0f : 1.0f;
            }

            m_xSkinInstance.ChangeAnimation(pxData->GetAnimID(), iFlags, pxData->GetTweenDuration(), pxData->GetStartTime(), fEndTime);
        }
        else if (pxData->ShouldUseEndTime())
        {



            if (m_xSkinInstance.GetCurrentHierarchyAnimID() == pxData->GetAnimID())
            {
                m_xSkinInstance.SetAnimEndTime(pxData->GetEndTime());
            }
            else
            {

                float fStart = (pxData->GetFlags() & 0x20000) ? 1.0f : 0.0f;
                m_xSkinInstance.ChangeAnimation(pxData->GetAnimID(), pxData->GetFlags() & ~0x10000, pxData->GetTweenDuration(), fStart, pxData->GetEndTime());
            }
        }
        else
        {
            m_xSkinInstance.ChangeAnimation(pxData->GetAnimID(), pxData->GetFlags(), pxData->GetTweenDuration());
        }

        m_bAnimChanged = true;
        return true;
    }


    case ASURA_MSG_TEXTUREANIMATION:
    {
        const Asura_Message_TextureAnimation *pxData = static_cast<const Asura_Message_TextureAnimation *>(pxMessage->GetData());
        ASURA_ASSERT(pxMessage->GetDataSize() == sizeof(Asura_Message_TextureAnimation), "serious error. data size has changed");

        if (m_xSkinInstance.GetAnimation())
        {
            if (pxData->GetChangeSequence())
            {
                m_xSkinInstance.SetTextureAnimSequence(pxData->GetSequence());
            }
            if (pxData->GetChangeSpeed())
            {
                m_xSkinInstance.SetTextureAnimSpeed(pxData->GetSpeed());
            }
        }

        return true;
    }


    case ASURA_MSG_HIDE:
    {
        SetInvisibleByPhysicalFlag(true);
        return true;
    }

    case ASURA_MSG_UNHIDE:
    {
        SetInvisibleByPhysicalFlag(false);
        return true;
    }

    case ASURA_MSG_HIDEFORCUTSCENE:
    {
        const unsigned char *pucHide = static_cast<const unsigned char *>(pxMessage->GetData());
        SetInvisibleByCutscene(*pucHide != 0);
        return true;
    }


    case ASURA_MSG_LINK_TO_PARENT:
    {
        const Asura_Message_PhysicalObject_LinkToParent *pxData = static_cast<const Asura_Message_PhysicalObject_LinkToParent *>(pxMessage->GetData());
        LinkToParent(pxData->GetParentGuid(), pxData->GetMarkerHash(), pxMessage->GetSentTime(), false);
        return true;
    }


    case ASURA_MSG_LINK_TO_PARENT_WITH_PHYSICS:
    {
        const Asura_Message_PhysicalObject_LinkToParent *pxData = static_cast<const Asura_Message_PhysicalObject_LinkToParent *>(pxMessage->GetData());
        LinkToParent(pxData->GetParentGuid(), pxData->GetMarkerHash(), pxMessage->GetSentTime(), true);
        return true;
    }


    case ASURA_MSG_LINK_TO_PARENT_BONE_RELATIVE:
    {
        const Asura_Message_PhysicalObject_LinkToParentBoneRelative *pxData = static_cast<const Asura_Message_PhysicalObject_LinkToParentBoneRelative *>(pxMessage->GetData());
        LinkToParent(pxData->GetParentGuid(), pxData->GetPosition(), pxData->GetOrientation(), pxData->GetBoneID(), pxMessage->GetSentTime(), uASURA_CONTAINER_UNIQUE_ID_INVALID);
        return true;
    }


    case ASURA_MSG_LINK_TO_PARENT_BONE_RELATIVE_EXTENDED:
    {
        const Asura_Message_PhysicalObject_LinkToParentBoneRelativeExtended *pxData = static_cast<const Asura_Message_PhysicalObject_LinkToParentBoneRelativeExtended *>(pxMessage->GetData());
        LinkToParent(pxData->GetParentGuid(), pxData->GetPosition(), pxData->GetOrientation(), pxData->GetBoneID(), pxMessage->GetSentTime(), pxData->GetUniqueID());
        return true;
    }


    case ASURA_MSG_LINK_TO_PARENT_STICKY:
    {
        const Asura_Message_PhysicalObject_LinkToParentSticky *pxData = static_cast<const Asura_Message_PhysicalObject_LinkToParentSticky *>(pxMessage->GetData());
        LinkToParent(pxData->GetParentGuid(), pxData->GetMarkerHash(), pxData->GetBoneID(), pxData->GetPosition(), pxMessage->GetSentTime());
        return true;
    }

    case ASURA_MSG_UNLINK_FROM_PARENT:
    {
        UnlinkFromParent(pxMessage->GetSentTime());
        return true;
    }

    case ASURA_MSG_AXON_GS2_ANIM_SEQUENCE_DATA:
    {
        const Axon_Gamescene_AnimSequenceData *pxData = static_cast<const Axon_Gamescene_AnimSequenceData *>(pxMessage->GetData());
        if (pxData != NULL)
        {
            HandleAnimSequenceData(*pxData);
        }

        return true;
    }

    case ASURA_MSGID_TELEPORT:
    {
        const Asura_Message_Teleport *pxData = static_cast<const Asura_Message_Teleport *>(pxMessage->GetData());

        if (pxData != NULL)
        {
            Asura_Vector_3 xPosition;
            Asura_Matrix_3x3 xOrientation;

            pxData->GetPosition(xPosition);
            pxData->GetOrientation(xOrientation);
            TeleportTo(xPosition, xOrientation);
        }
        return true;
    }

    case ASURA_MSG_PLAY_PFX_ON_ENTITY:
    {
        const Asura_Message_PlayPFXOnEntity *const pxData = static_cast<const Asura_Message_PlayPFXOnEntity *>(pxMessage->GetData());
        ProcessPlayPFXOnEntity(pxData);
        return true;
    }


    case ASURA_MSG_PLAY_DIALOGUE_EVENT:
    {
        const Asura_Message_PlayDialogueEvent *const pxData = static_cast<const Asura_Message_PlayDialogueEvent *>(pxMessage->GetData());
        PlayDialogue(pxData->GetDialogueHashID(), pxData->GetForcePlay());

        return true;
    }

    case ASURA_MSG_PLAYSOUNDEVENT:
    {
        const Asura_MsgData_PlaySoundEvent *pxData = static_cast<const Asura_MsgData_PlaySoundEvent *>(pxMessage->GetData());
        PlaySoundEvent(pxData->m_uSoundEventHash);
        return true;
    }



    case ASURA_MSG_ATTACHMENT_CREATE:
    case ASURA_MSG_ATTACHMENT_DESTROY:
    case ASURA_MSG_ATTACHMENT_DETACH:
    case ASURA_MSG_ATTACHMENT_HIDE:
    case ASURA_MSG_ATTACHMENT_UNHIDE:
    case ASURA_MSG_ATTACHMENT_CONTAINER_CHANGESTATE:
    {
        ASURA_ASSERT(!m_pxAttachmentManager, "Should have passed message to attachment manager already.");
        if (CreateAttachmentManager() != NULL)
        {
            m_pxAttachmentManager->HandleMessage(pxMessage);
        }

        return true;
    }

    case ASURA_MSG_ATTACH_BONERELATIVE_PFX:
    {
        const Asura_MsgData_Attach_BoneRelative_PFX *pxData = static_cast<const Asura_MsgData_Attach_BoneRelative_PFX *>(pxMessage->GetData());
        if (pxData != NULL)
        {
            AttachBoneRelativePFX(pxData->m_uPFXTemplate, pxData->m_uBoneIndex, pxData->m_xPosition, pxData->m_xDirection);
        }
        return true;
    }

    default:
        return PARENT::HandleMessage(pxMessage);
    }
}
// match: 0x00E12DC0
void Asura_ClientEntity_PhysicalObject::HandleAnimSequenceData(const Axon_Gamescene_AnimSequenceData &xData)
{
    if (xData.IsValid() && m_pxGS2SequenceHandler == NULL)
    {
        m_pxGS2SequenceHandler = CreateAnimSequenceHandler();
        if (m_pxGS2SequenceHandler != NULL)
        {
            m_pxGS2SequenceHandler->SetOwnerPhyObj(this);
            Asura_Animation *pxAnimation = GetAnimation();
            if (pxAnimation != NULL)
            {
                m_pxGS2SequenceHandler->SetParentAnimation(pxAnimation);
            }
        }
    }

    if (m_pxGS2SequenceHandler != NULL)
    {
        Asura_MetaTag_Query xMetaTagContext;
        FetchCurrentMetaTagContext(xMetaTagContext);
        m_pxGS2SequenceHandler->HandleData(xMetaTagContext, xData);
        if (!IsUpdateable())
        {
            Asura_Entity_Client::AddToUpdateableClientList(this);
            m_bUpdatableDueToGS2Anim = true;
        }
    }
}
// match: 0x00E130A0
Axon_GS2_AnimSequenceData_Handler *Asura_ClientEntity_PhysicalObject::CreateAnimSequenceHandler()
{
    return new Axon_GS2_AnimSequenceData_Handler;
}
// match: 0x00E13150
void Asura_ClientEntity_PhysicalObject::DestroyAnimSequenceHandler(Axon_GS2_AnimSequenceData_Handler *pxHandler)
{
    delete pxHandler;
}
// match: 0x00E13200
void Asura_ClientEntity_PhysicalObject::UpdateGamesceneAnims()
{
    if (m_pxGS2SequenceHandler != NULL)
    {
        Asura_MetaTag_Query xMetaTagContext;
        FetchCurrentMetaTagContext(xMetaTagContext);
        m_pxGS2SequenceHandler->UpdateAnimSequence(xMetaTagContext);

        if (m_pxGS2SequenceHandler->CanBeDestroyed())
        {
            DestroyAnimSequenceHandler(m_pxGS2SequenceHandler);
            m_pxGS2SequenceHandler = NULL;

            if (m_bUpdatableDueToGS2Anim)
            {
                m_bUpdatableDueToGS2Anim = false;
                Asura_Entity_Client::RemoveFromUpdateableClientList(this);
            }
        }
    }
}
// match: 0x00E13390
void Asura_ClientEntity_PhysicalObject::UpdateAnimation()
{
    if (GetAnimation() != NULL)
    {
        GetAnimation()->SetPositionAndOrientation(GetCurrentPosition(), GetCurrentOrientation());
        GetAnimation()->Update(-1.0f, true);
    }
}




// match: 0x00E13490
void Asura_ClientEntity_PhysicalObject::ProcessPlayPFXOnEntity(const Asura_Message_PlayPFXOnEntity *pxData)
{
    if (pxData == NULL) { return; }

    const unsigned int uPFXHash = pxData->GetPFXHash();

    const unsigned int uMarkerHash = pxData->GetMarkerHash();
    const unsigned int uFlags = pxData->GetPlayPFXFlags();
    const bool bAttach = (uFlags & uASURA_PLAYPFXONENTITY_FLAG_ATTACH) != 0;

    PlayPFXOnEntity(uPFXHash, uMarkerHash, bAttach);
}
// match: 0x00E13600
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_ClientEntity_PhysicalObject::PlayPFXOnEntity(const unsigned int uPFXHash, const unsigned int uMarkerHash, const bool bAttach) {
    if (!IsEntityActive())
    {
        return;
    }

    Asura_Animation *const pxAnimation = GetAnimation();
    if (pxAnimation == NULL)
    {
        ASURA_ASSERTF(pxAnimation, "Null animation, couldn't play PFX on entity Guid %u. ParentGuid %u", GetGuid(), GetParentGuid());
        return;
    }

    if (uPFXHash == 0)
    {
        ASURA_ASSERTF(0, "PFX is unset, couldn't play PFX on entity Guid %u. ParentGuid %u", GetGuid(), GetParentGuid());
        return;
    }

    const unsigned short usPFXFlags = ASURA_PFX_EFFECT_CAMERA_FLAGS;

    if (bAttach)
    {
        if (uMarkerHash != 0)
        {

            Asura_AnimationAttachment_PFX *const pxPFX = new Asura_AnimationAttachment_PFX(uPFXHash, usPFXFlags, GetGuid());
            if (pxPFX != NULL)
            {



                const bool bOk = pxPFX->LinkAttachment(pxAnimation, uMarkerHash, true);
                ASURA_ASSERTF(bOk, "Failed to attach PFX (0x%08x) to marker (0x%08x) for entity %u. ParentGuid %u", uPFXHash, uMarkerHash, GetGuid(), GetParentGuid());
            }
        }
        else
        {

            Asura_AnimationAttachment_BoneRelativePFX *const pxPFX = new Asura_AnimationAttachment_BoneRelativePFX(uPFXHash, usPFXFlags, GetGuid());
            if (pxPFX != NULL)
            {
                const Asura_Vector_3 &xWorldSpacePos = pxAnimation->GetBoundingSphereCentre();
                const Asura_Vector_3 xObjectSpacePos = GetCurrentOrientation().ApplyTranspose(xWorldSpacePos - GetCurrentPosition());

                const int iBone = 0;

                Asura_Vector_3 xBoneSpacePos;
                Asura_Quat xBoneSpaceOri;
                if (pxAnimation->GetBoneRelativePositionAndOrientation(xObjectSpacePos, Asura_Maths::IdentityQuat, iBone, xBoneSpacePos, xBoneSpaceOri))
                {



                    const bool bOk = pxPFX->LinkAttachment_BoneRelative(pxAnimation, xBoneSpacePos, Asura_Maths::IdentityQuat, iBone, true);
                    ASURA_ASSERTF(bOk, "Failed to attach PFX (0x%08x) to bone for entity %u. ParentGuid %u", uPFXHash, GetGuid(), GetParentGuid());
                }
                else
                {
                    ASURA_ASSERTF(0, "Failed to attach PFX (0x%08x) to bone for entity %u. ParentGuid %u", uPFXHash, GetGuid(), GetParentGuid());
                }
            }
        }
    }
    else if (uMarkerHash != 0)
    {

        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xOri;
        if (pxAnimation->GetMarkerLocationFromHash(uMarkerHash, &xPos, &xOri, true, -1))
        {
            Asura_PFX_Effect::Create(xPos, xOri, uPFXHash, 0, usPFXFlags, GetGuid(), 0);
        }
        else
        {
            ASURA_ASSERTF(0, "Failed to start PFX (0x%08x) at marker (0x%08x) for entity %u. ParentGuid %u", uPFXHash, uMarkerHash, GetGuid(), GetParentGuid());
        }
    }
    else
    {
        Asura_PFX_Effect::Create(pxAnimation->GetBoundingSphereCentre(), GetCurrentOrientation(), uPFXHash, 0, usPFXFlags, GetGuid(), 0);
    }
}
// match: 0x00E13F30
void Asura_ClientEntity_PhysicalObject::AttachBoneRelativePFX(const unsigned int uPFXHash, const unsigned int uBoneIndex, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection)
{
    if (!IsEntityActive())
    {
        return;
    }

    Asura_Animation *const pxAnimation = GetAnimation();
    if (pxAnimation == NULL)
    {
        ASURA_ASSERTF(pxAnimation, "Null animation, couldn't play PFX on entity Guid %u. ParentGuid %u", GetGuid(), GetParentGuid());
        return;
    }

    if (uPFXHash == 0)
    {
        ASURA_ASSERTF(0, "PFX is unset, couldn't play PFX on entity Guid %u. ParentGuid %u", GetGuid(), GetParentGuid());
        return;
    }

    const unsigned short usPFXFlags = ASURA_PFX_EFFECT_CAMERA_FLAGS;

    Asura_AnimationAttachment_BoneRelativePFX *const pxPFX = new Asura_AnimationAttachment_BoneRelativePFX(uPFXHash, usPFXFlags, GetGuid());
    if (pxPFX != NULL)
    {
        const Asura_Matrix_3x3 &xObjectOri = pxAnimation->GetOrientation();
        const Asura_Vector_3 &xObjectPos = pxAnimation->GetPosition();
        Asura_Vector_3 xObjectSpaceDir = xObjectOri.ApplyTranspose(xDirection);
        Asura_Vector_3 xObjectSpacePos = xObjectOri.ApplyTranspose(xPosition - xObjectPos);

        Asura_Quat xObjectSpaceQuat;
        xObjectSpaceQuat.RotationFromAToB(Asura_Vector_3(0.0f, 0.0f, 1.0f), xObjectSpaceDir);

        Asura_Vector_3 xBoneSpacePos;
        Asura_Quat xBoneSpaceQuat;
        if (pxAnimation->GetBoneRelativePositionAndOrientation(xObjectSpacePos, xObjectSpaceQuat, uBoneIndex, xBoneSpacePos, xBoneSpaceQuat))
        {



            const bool bOk = pxPFX->LinkAttachment_BoneRelative(pxAnimation, xBoneSpacePos, xBoneSpaceQuat, uBoneIndex, true);
            ASURA_ASSERTF(bOk, "Failed to attach PFX (0x%08x) to bone for entity %u. ParentGuid %u", uPFXHash, GetGuid(), GetParentGuid());
        }
        else
        {
            ASURA_ASSERTF(0, "Failed to attach PFX (0x%08x) to bone for entity %u. ParentGuid %u", uPFXHash, GetGuid(), GetParentGuid());
        }
    }

}




























// match: 0x00E14530
void Asura_ClientEntity_PhysicalObject::ProcessClientUpdate(const Asura_Message_PhysicalObject_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri, ASURA_MSG_ID eMessageID)
{
    ASURA_ASSERT(pxData, "no data");



    const Asura_NetMsg *pxNetMsg = Asura_NetMsg::FindNetMsgObject(static_cast<unsigned short>(eMessageID), GetClassification());




    if (pxNetMsg == NULL || pxNetMsg->GetFieldThresholdType(ASURA_NETMSG_OFFSET(pxData, m_fHealth)) != Asura_Threshold_NeverSent)
    {

        UpdateHealth(pxData->m_fHealth, fServerTime);
    }


    if (pxData->m_uBlueprintHashID != GetBlueprintHashID())
    {

        if (pxNetMsg == NULL || pxNetMsg->GetFieldThresholdType(ASURA_NETMSG_OFFSET(pxData, m_uBlueprintHashID)) != Asura_Threshold_NeverSent)
        {

            SetBlueprintHashID(pxData->m_uBlueprintHashID);
            InitFromBlueprint();
        }
    }


    if (!GetClientControlsSkinAndAnim())
    {
        if (pxData->m_uPhysicalObjectFlags & 0x10)
        { // RULE-EXCEPTION: R17, the target jumps over the else from an empty then-branch

        }
        else
        {

            if (pxNetMsg == NULL || pxNetMsg->GetFieldThresholdType(ASURA_NETMSG_OFFSET(pxData, m_auSkinID)) != Asura_Threshold_NeverSent)
            {

                if (SetSkinAndAnimID(pxData->m_auSkinID[0], pxData->m_uAnimID, pxData->m_iAnimFlags, pxData->m_fAnimTimer, fServerTime))
                {



                    for (int i = 1; i < 3; ++i)
                    {
                        m_xSkinInstance.SetSkinID(pxData->m_auSkinID[i], i);
                    }
                }
            }


            if (pxNetMsg == NULL || pxNetMsg->GetFieldThresholdType(ASURA_NETMSG_OFFSET(pxData, m_fAnimEndTime)) != Asura_Threshold_NeverSent)
            {

                const float fEndTime = GetSkinInstance().GetAnimEndTime();
                if (pxData->m_fAnimEndTime != fEndTime)
                {

                    Asura_Animation *pxAnim = GetSkinInstance().GetAnimation();
                    if (pxAnim != NULL)
                    {
                        float fDiff = pxData->m_fAnimEndTime - fEndTime;


                        if ((GetSkinInstance().GetAnimFlags() & 0x10000) || Asura_Maths::Abs(fDiff - Asura_Maths::FloatToInt_Near(fDiff)) > 0.001f)
                        {
                            GetSkinInstance().SetAnimEndTime(pxData->m_fAnimEndTime);
                        }
                    }
                }
            }

            Asura_Animation *pxAnim = GetSkinInstance().GetAnimation();
            if (pxAnim != NULL)
            {
                pxAnim->SetParentEntity(GetGuid());
            }
        }


        if (pxData->m_uPhysicalObjectFlags & 1)
        {
            GetSkinInstance().AddFlags(ASURA_SKIN_INSTANCE_NO_SHADOW);
        }
        else
        {
            GetSkinInstance().RemoveFlags(ASURA_SKIN_INSTANCE_NO_SHADOW);
        }

        if (pxData->m_uPhysicalObjectFlags & 0x20)
        {
            GetSkinInstance().AddFlags(ASURA_SKIN_INSTANCE_NO_CSM_SHADOW);
        }
        else
        {
            GetSkinInstance().RemoveFlags(ASURA_SKIN_INSTANCE_NO_CSM_SHADOW);
        }


        if (pxData->m_uPhysicalObjectFlags & 0x8000)
        {
            GetSkinInstance().AddFlags(ASURA_SKIN_INSTANCE_LIGHT_FROM_COMPASS);
        }
        else
        {
            GetSkinInstance().RemoveFlags(ASURA_SKIN_INSTANCE_LIGHT_FROM_COMPASS);
        }


        if (pxData->m_uPhysicalObjectFlags & 0x100)
        {
            GetSkinInstance().AddFlags(ASURA_SKIN_INSTANCE_FULLBRIGHT);
        }
        else
        {
            GetSkinInstance().RemoveFlags(ASURA_SKIN_INSTANCE_FULLBRIGHT);
        }

        if (pxData->m_uPhysicalObjectFlags & 0x800)
        {
            GetSkinInstance().AddFlags(ASURA_SKIN_INSTANCE_USE_ANIM_MOVEMENT);
        }
        else
        {
            GetSkinInstance().RemoveFlags(ASURA_SKIN_INSTANCE_USE_ANIM_MOVEMENT);
        }
    }


    bool bSkyboxObject = (pxData->m_uPhysicalObjectFlags & 0x80) ? true : false;
    SetSkyboxObject(bSkyboxObject);



    bool bIgnoreForLOS = GetSkyboxObject() || (pxData->m_uPhysicalObjectFlags & 0x1000);
    SetIgnoreForLOS(bIgnoreForLOS);



    if (pxNetMsg == NULL || pxNetMsg->GetFieldThresholdType(ASURA_NETMSG_OFFSET(pxData, m_xPosition)) != Asura_Threshold_NeverSent)
    {













        if (GetParentGuid() == ASURA_GUID_UNREGISTERED)
        {

            if (pxData->m_uPhysicalObjectFlags & 2)
            {






                if (!GetStaticDoneUpdate() || GetAnimChanged())
                {
                    ProcessNewPositionAndOrientationData(pxData->m_xPosition, pxData->m_xOrientation, fServerTime);
                    Asura_Matrix_3x3 xOri;
                    pxData->m_xOrientation.ToMatrix(xOri);
                    if (GetSkinInstance().GetAnimation())
                    {
                        GetSkinInstance().SetNewPosAndOri(pxData->m_xPosition, xOri);
                    }
                    SetStaticDoneUpdate(true);
                    SetAnimChanged(false);
                }
                else
                {
                    m_bIsEntityCurrentlyMoving = false;
                }
            }
            else
            {
                if (bProcessPosAndOri)
                {
                    ProcessNewPositionAndOrientationData(pxData->m_xPosition, pxData->m_xOrientation, fServerTime);
                }
            }
        }
    }


    SetInvisibleByPhysicalFlag((pxData->m_uPhysicalObjectFlags & 0x40) != 0);



    if (pxNetMsg == NULL || pxNetMsg->GetFieldThresholdType(ASURA_NETMSG_OFFSET(pxData, m_sTextureAnimSpeed)) != Asura_Threshold_NeverSent)
    {

        if (GetSkinInstance().GetAnimation())
        {

            GetSkinInstance().SetTextureAnimSpeed(pxData->m_sTextureAnimSpeed / 100.0f);
            GetSkinInstance().SetTextureAnimSequence(pxData->m_ucTextureAnimSequence);
        }
    }



    if (pxNetMsg == NULL || pxNetMsg->GetFieldThresholdType(ASURA_NETMSG_OFFSET(pxData, m_uParentGuid)) != Asura_Threshold_NeverSent)
    {

        if (fServerTime > GetParentLinkServerTime())
        {
            if (GetParentGuid() != pxData->m_uParentGuid)
            {
                if (pxData->m_uParentGuid == ASURA_GUID_UNREGISTERED)
                {
                    UnlinkFromParent(fServerTime);
                }
                else
                {
                    LinkToParent(pxData->m_uParentGuid, pxData->m_uParentMarkerHashID, fServerTime, (pxData->m_uPhysicalObjectFlags & 0x4000) != 0);
                }
            }
        }
    }
}



// match: 0x00E15220
void Asura_ClientEntity_PhysicalObject::UpdateHealth(float fHealth, float fServerTime)
{
    if (m_fLastHealthServerTimestamp > fServerTime) { return; }
    m_fLastHealthServerTimestamp = fServerTime;

    if (m_fHealth == fHealth) { return; }


    if (m_fHealth > 0.0f && 0.0f >= fHealth)
    {

        MakeDead();
        fHealth = 0.0f;
    }
    else
    {

        HealthChanged(fHealth);
    }

    m_fHealth = fHealth;
}

// match: 0x00E15340
bool Asura_ClientEntity_PhysicalObject::WasRenderedThisFrame() const
{
    if (GetAnimation() != NULL)
    {
        return GetAnimation()->GetLastRenderedFrameStamp() == Asura_Timers::GetFrameNumber();
    }
    else
    {
        return Asura_Entity_Renderable::WasRenderedThisFrame();
    }
}


// match: 0x00E15430
void Asura_ClientEntity_PhysicalObject::InitialiseHealth(float fHealth)
{
    m_fHealth = fHealth;
}
// match: 0x00E15480
void Asura_ClientEntity_PhysicalObject::MakeDead()
{
}

// match: 0x00E154C0
void Asura_ClientEntity_PhysicalObject::PlayDialogue(const unsigned int uDialogueHash, bool bForcePlay)
{
    if (uDialogueHash == 0) { return; }

    const Asura_Dialogue_Event *pxDialogue = Asura_Dialogue_System::FindEvent(uDialogueHash);
    ASURA_ASSERTF(pxDialogue, "PlayDialogue() - unable to get dialogue from system for DialogueHash:0x%x", uDialogueHash);
    if (pxDialogue == NULL) { return; }

    if (m_iDialogueHandle != ASURA_INVALID_HANDLE)
    {
        if (!Asura_Dialogue_System::IsPlaying(m_iDialogueHandle))
        {
            Asura_Dialogue_System::FinishedWithHandle(m_iDialogueHandle);
        }
    }

    if (m_iDialogueHandle == ASURA_INVALID_HANDLE)
    {
        if (!Asura_Dialogue_System::IsGuidCurrentlyPlayingDialogue(GetGuid()))
        {
            Asura_Dialogue_System::PlayEvent(pxDialogue, GetGuid(), &m_iDialogueHandle);
            return;
        }
    }

    if (bForcePlay)
    {
        Asura_Dialogue_System::StopByGuid(GetGuid());
        Asura_Dialogue_System::FinishedWithHandle(m_iDialogueHandle);
        Asura_Dialogue_System::PlayEvent(pxDialogue, GetGuid(), &m_iDialogueHandle);
    }
}
// match: 0x00E156F0
void Asura_ClientEntity_PhysicalObject::StopDialogue()
{
    Asura_Dialogue_System::StopByGuid(GetGuid());
    Asura_Dialogue_System::FinishedWithHandle(m_iDialogueHandle);
}
// match: 0x00E15770
void Asura_ClientEntity_PhysicalObject::UpdateDialogue()
{
    if (m_iDialogueHandle != ASURA_INVALID_HANDLE)
    {
        if (Asura_Dialogue_System::IsPlaying(m_iDialogueHandle))
        {
            Asura_Dialogue_System::UpdatePosition(m_iDialogueHandle, GetCurrentPosition());
        }
        else
        {
            Asura_Dialogue_System::FinishedWithHandle(m_iDialogueHandle);
        }
    }
}
// match: 0x00E15830
bool Asura_ClientEntity_PhysicalObject::IsPlayingDialogue(const unsigned int uDialogueHash) const
{
    if (m_iDialogueHandle != ASURA_INVALID_HANDLE)
    {
        if (!Asura_Dialogue_System::IsPlaying(m_iDialogueHandle))
        {
            return false;
        }

        if (uDialogueHash != 0)
        {
            return Asura_Dialogue_System::GetDialogueEventHashID(m_iDialogueHandle) == uDialogueHash;
        }

        return true;
    }

    return Asura_Dialogue_System::IsGuidCurrentlyPlayingDialogue(GetGuid());
}

// match: 0x00E15910
void Asura_ClientEntity_PhysicalObject::PlaySoundEvent(const unsigned int uSoundEventHash)
{
    if (uSoundEventHash == 0) { return; }

    const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(uSoundEventHash);
    if (pxEvent == NULL) { return; }

    if (m_iSoundEventHandle != ASURA_INVALID_HANDLE)
    {
        if (Asura_Sound_Event_System::IsLooping(m_iSoundEventHandle))
        {
            Asura_Sound_Event_System::Stop(m_iSoundEventHandle, -1.0f, true);
        }
        else
        {
            Asura_Sound_Event_System::FinishedWithHandle(m_iSoundEventHandle);
        }
    }

    Asura_Sound_Event_System::PlayEvent(pxEvent, &m_iSoundEventHandle, &GetCurrentPosition(), 1.0f, GetGuid(), 1.0f);
}
// match: 0x00E15A60
bool Asura_ClientEntity_PhysicalObject::IsPlayingSoundEvent(const unsigned int uSoundEventHash) const
{
    if (m_iSoundEventHandle != ASURA_INVALID_HANDLE)
    {
        if (!Asura_Sound_Event_System::IsPlaying(m_iSoundEventHandle))
        {
            return false;
        }

        if (uSoundEventHash != 0)
        {
            return Asura_Sound_Event_System::GetSoundEventHashID(m_iSoundEventHandle) == uSoundEventHash;
        }

        return true;
    }

    return false;
}
// match: 0x00E15B10
void Asura_ClientEntity_PhysicalObject::UpdateSoundEvent()
{
    if (m_iSoundEventHandle != ASURA_INVALID_HANDLE)
    {
        if (Asura_Sound_Event_System::IsPlaying(m_iSoundEventHandle))
        {
            Asura_Sound_Event_System::UpdatePosition(m_iSoundEventHandle, GetCurrentPosition());
        }
        else
        {
            Asura_Sound_Event_System::FinishedWithHandle(m_iSoundEventHandle);
        }
    }
}
// match: 0x00E15BD0
void Asura_ClientEntity_PhysicalObject::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    PARENT::TeleportTo(xPosition, xOrientation);
    if (!m_bIsEntityCurrentlyMoving)
    {
        SetEntityCurrentlyMoving(true);
    }




    Asura_Animation *pxAnim = GetAnimation();
    if (pxAnim != NULL)
    {
        pxAnim->SetPositionAndOrientation(xPosition, xOrientation);
        Asura_AnimationAttachment *pxAttach = pxAnim->GetFirstAttachment();
        while (pxAttach != NULL)
        {
            pxAttach->OnParentTeleport();
            pxAttach = pxAttach->GetNextAttachment();
        }
    }
}
// match: 0x00E15CE0
void Asura_ClientEntity_PhysicalObject::SetEntityCurrentlyMoving(bool bMoving)
{
    ASURA_ASSERT(bMoving != m_bIsEntityCurrentlyMoving, "Unnecessary call to Asura_Entity_Renderable::SetEntityCurrentlyMoving");
    if (m_bIsEntityCurrentlyMoving)
    {



        Asura_Matrix_3x3 xOri;
        GetLastReportedOrientationMatrix(xOri);
        m_xSkinInstance.SetNewPosAndOri(GetLastReportedPosition(), xOri);
    }

    m_bIsEntityCurrentlyMoving = bMoving;
}



// match: 0x00E15E40
void Asura_ClientEntity_PhysicalObject::Render()
{
    if (m_bSkyboxObject) { return; }



    if (m_uParentGuid == ASURA_GUID_UNREGISTERED)
    {

        const Asura_Vector_3 &xPos = GetCurrentPosition();
        const Asura_Matrix_3x3 &xOri = GetCurrentOrientation();

        if (m_bIsEntityCurrentlyMoving)
        {

            m_xSkinInstance.SetNewPosAndOri(xPos, xOri);
        }






        if (!IsInvisible())
        {
            m_xSkinInstance.Render(0xFFFFFFFF);
        }
    }
    else
    {
        const Asura_Animation *pxAnimation = m_xSkinInstance.GetAnimation();
        const Asura_Vector_3 &xPosition = pxAnimation->GetPosition();
        Asura_Matrix_3x3 xOrientation;

        pxAnimation->GetOrientQuat().ToMatrix(xOrientation);
        TeleportTo(xPosition, xOrientation);
    }


    if (m_pxMovementSystem != NULL)
    {
        m_pxMovementSystem->Render();
    }
}

// match: 0x00E16020
void Asura_ClientEntity_PhysicalObject::SetTexturePriority()
{

    Asura_Animation *pxAnimation = m_xSkinInstance.GetAnimation();
    if (pxAnimation != NULL)
    {
        Asura_Texture_Streaming_System::SetTexturePriority(pxAnimation, 1.0f);


        Asura_AnimationAttachment *pxAttachment = pxAnimation->GetFirstAttachment();
        while (pxAttachment != NULL)
        {
            Asura_Animation *pxAttachedAnimation = pxAttachment->GetAttachedAnimation();

            if (pxAttachedAnimation != NULL)
            {
                Asura_Texture_Streaming_System::SetTexturePriority(pxAttachedAnimation, 1.0f);
            }

            pxAttachment = pxAttachment->GetNextAttachment();
        }
    }
}


// match: 0x00E16100
void Asura_ClientEntity_PhysicalObject::RenderInSkybox(const Asura_Vector_3 &xOffset, float fRed, float fGreen, float fBlue, bool bUpdateTimer)
{
    if (!IsInvisible())
    {

        m_xSkinInstance.AddFlags(ASURA_SKIN_INSTANCE_AMBIENT_ONLY | ASURA_SKIN_INSTANCE_NO_SHADOW | ASURA_SKIN_INSTANCE_NO_CSM_SHADOW);
        m_xSkinInstance.SetAmbientRGB(static_cast<unsigned char>(Asura_Maths::FloatToInt(fRed / 2.0f)), static_cast<unsigned char>(Asura_Maths::FloatToInt(fGreen / 2.0f)), static_cast<unsigned char>(Asura_Maths::FloatToInt(fBlue / 2.0f)), 0xff);

        m_xSkinInstance.SetNewPosAndOri(GetCurrentPosition() + xOffset, GetCurrentOrientation());
        if (bUpdateTimer)
        {
            if (GetAnimation()) { GetAnimation()->Update(-1.0f, true); }
        }

        const unsigned int uCamVisFlags = Asura_Camera::GetCameraIndexBitFlag();
        m_xSkinInstance.Render(uCamVisFlags);
    }
}
// match: 0x00E16410
void Asura_ClientEntity_PhysicalObject::RenderShadow()
{


    if (m_uParentGuid == ASURA_GUID_UNREGISTERED)
    {
        if (!IsInvisible())
        {

            m_xSkinInstance.RenderShadow(0);
        }
    }
}

// match: 0x00E16490
bool Asura_ClientEntity_PhysicalObject::HasShadow()
{

    if (m_uParentGuid == ASURA_GUID_UNREGISTERED)
    {

        if (!IsInvisible())
        {


            if ((m_xSkinInstance.GetFlags() & (ASURA_SKIN_INSTANCE_NO_SHADOW | ASURA_SKIN_INSTANCE_NO_CSM_SHADOW)) != (ASURA_SKIN_INSTANCE_NO_SHADOW | ASURA_SKIN_INSTANCE_NO_CSM_SHADOW))
            {
                return true;
            }
        }
    }

    return false;
}




// match: 0x00E16560
bool Asura_ClientEntity_PhysicalObject::LOSTest(const Asura_LOS_InputData *pxInputData, Asura_LOS_OutputData *pxOutputData)
{
    if (IsInvisible()) return false;
    if (GetIgnoreForLOS()) { return false; }

    if (pxInputData == NULL || pxOutputData == NULL)
    {
        ASURA_ASSERTF(0, "Asura_ClientEntity_PhysicalObject::LOSTest. Null pointer. Guid %u, ParentGuid %u", GetGuid(), GetParentGuid());
        return false;
    }

    if (pxInputData->m_uEntityToIgnore == GetGuid()) { return false; }


    const Asura_Vector_3 &xPos = GetCurrentPosition();
    const Asura_Matrix_3x3 &xOri = GetCurrentOrientation();

    if (m_xSkinInstance.LOSTest(xPos, xOri, pxInputData, pxOutputData))
    {

        pxOutputData->m_uHitEntity = GetGuid();
        return true;
    }

    return false;
}
// match: 0x00E167B0
bool Asura_ClientEntity_PhysicalObject::SetSkinAndAnimID(unsigned int uSkinID, unsigned int uAnimID, int iAnimFlags, float fAnimTimer, float fServerTime)
{
    if (m_fLastSkinIDServerTimestamp > fServerTime) { return false; }
    m_fLastSkinIDServerTimestamp = fServerTime;
    m_xSkinInstance.SetSkinAndAnimID(uSkinID, uAnimID, iAnimFlags, fAnimTimer);
    return true;
}










// match: 0x00E16850
void Asura_ClientEntity_PhysicalObject::SetAmbientColour(unsigned int uARGB, bool bForceAmbient)
{
    m_xSkinInstance.SetAmbientARGB(uARGB);
    if (bForceAmbient)
    {
        m_xSkinInstance.AddFlags(ASURA_SKIN_INSTANCE_AMBIENT_ONLY);
    }
    else
    {
        m_xSkinInstance.RemoveFlags(ASURA_SKIN_INSTANCE_AMBIENT_ONLY);
    }
}

// match: 0x00E16940
void Asura_ClientEntity_PhysicalObject::InitialiseInstancePositionAndOrientation()
{
    m_xSkinInstance.SetNewPosAndOri(GetCurrentPosition(), GetCurrentOrientation());
}


// match: 0x00E169D0
void Asura_ClientEntity_PhysicalObject::HideForCutscene(bool bHide)
{

    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_HIDEFORCUTSCENE, sizeof(unsigned char), 0, 0);
    if (pxMessage != NULL)
    {
        unsigned char *pucHide = static_cast<unsigned char *>(pxMessage->GetData());
        *pucHide = bHide ? 1 : 0;
        pxMessage->To = GetGuid();
        pxMessage->From = GetGuid();
        Asura_Network::Send(pxMessage, true, true);
    }


    SetInvisibleByCutscene(bHide);
}










// match: 0x00E16AD0
bool Asura_ClientEntity_PhysicalObject::LinkToParent(const unsigned int uParentGuid, const unsigned int uMarkerHash, float fServerTime, const bool bWithPhysics)
{
    if (m_fParentLinkServerTime > fServerTime)
    {

        return true;
    }

    if (m_uParentGuid == ASURA_GUID_UNREGISTERED)
    {
        Asura_Animation *pxAnimation = m_xSkinInstance.GetAnimation();

        if (pxAnimation == NULL)
        {
            ASURA_ASSERTF(false, "Child entity doesn't have an animation to link to. Guid %u. ParentGuid %u", GetGuid(), uParentGuid);
            return false;
        }
        else
        {
            Asura_ClientEntity_PhysicalObject *pxParentClient = FindEntity(uParentGuid);

            if (pxParentClient == NULL)
            {
                Asura_ClientEntity_Container *pxParentClientContainer = Asura_ClientEntity_Container::FindEntity(uParentGuid);
                if (pxParentClientContainer != NULL)
                {
                    m_pxParentAttachment = pxParentClientContainer->LinkAnimation(pxAnimation, uMarkerHash);
                    if (m_pxParentAttachment != NULL)
                    {
                        if (HandlesOwnLOSWhenAttached())
                        {
                            m_pxParentAttachment->SetCanBeTestedForLOS(false);
                        }
                        else
                        {
                            RemoveFromLineOfSightList();
                        }
                        m_uParentGuid = uParentGuid;
                        m_fParentLinkServerTime = fServerTime;

                        m_bAttachedWithPhysics = bWithPhysics;
                        if (m_bAttachedWithPhysics && Asura_Network::IsServer())
                        {
                            Asura_ServerEntity_PhysicalObject *pxServer = Asura_ServerEntity_PhysicalObject::FindEntity(GetGuid());
                            if (pxServer != NULL)
                            {
                                pxServer->SetPhysicsObjectHandleToIgnore(pxParentClientContainer->GetPhysicsObjectHandleByMarker(uMarkerHash));
                            }
                        }
                        UpdateVisibilityWhileAttached();
                        return true;
                    }
                    ASURA_ASSERTF(false, "Failed to link to our parent entity. Guid %u, ParentGuid: %u", GetGuid(), uParentGuid);
                }


                return false;
            }
            else
            {
                Asura_Skin_Instance &xParentShapeInstance = pxParentClient->GetSkinInstance();
                Asura_Animation *pxParentAnimation = xParentShapeInstance.GetAnimation();

                if (pxParentAnimation == NULL)
                {
                    return false;
                }
                else
                {
                    m_pxParentAttachment = new Asura_AnimationAttachment_Animation(pxAnimation, false);

                    if (HandlesOwnLOSWhenAttached())
                    {
                        m_pxParentAttachment->SetCanBeTestedForLOS(false);
                    }
                    else
                    {
                        RemoveFromLineOfSightList();
                    }

                    if (m_pxParentAttachment->LinkAttachment(pxParentAnimation, uMarkerHash, false))
                    {
                        m_uParentGuid = uParentGuid;
                        m_fParentLinkServerTime = fServerTime;

                        m_bAttachedWithPhysics = bWithPhysics;
                        UpdateVisibilityWhileAttached();
                        return true;
                    }
                    else
                    {
                        ASURA_ASSERTF(false, "Failed to link to our parent entity. Guid %u, ParentGuid: %u", GetGuid(), uParentGuid);
                        delete m_pxParentAttachment;
                        m_pxParentAttachment = NULL;
                        return false;
                    }
                }
            }
        }
    }
    else
    {
        ASURA_ASSERTF(m_uParentGuid == uParentGuid, "We already have a parent - cannot link to a second one. Guid %u, ParentGuid: %u", GetGuid(), uParentGuid);
        return false;
    }
}















// match: 0x00E17270
bool Asura_ClientEntity_PhysicalObject::LinkToParent(const unsigned int uParentGuid, const Asura_Vector_3 &xBoneRelativePos, const Asura_Quat &xBoneRelativeOri, const unsigned int uBoneID, float fServerTime, unsigned int uUniqueID)
{
    if (m_fParentLinkServerTime > fServerTime)
    {

        return true;
    }

    if (m_uParentGuid != ASURA_GUID_UNREGISTERED)
    {
        ASURA_ASSERTF(m_uParentGuid == uParentGuid, "We already have a parent - cannot link to a second one. Guid %u, Previous ParentGuid %u, New ParentGuid %u", GetGuid(), GetParentGuid(), uParentGuid);
        return false;
    }


    Asura_ClientEntity_Container *const pxParentClientContainer = Asura_ClientEntity_Container::FindEntity(uParentGuid);
    if (pxParentClientContainer != NULL)
    {
        Asura_Animation *pxAnimation = m_xSkinInstance.GetAnimation();
        if (pxParentClientContainer->LinkAnimation_BoneRelativeObjectSpace(pxAnimation, xBoneRelativePos, xBoneRelativeOri, uBoneID, uUniqueID, false))
        {
            m_uParentGuid = uParentGuid;
            m_fParentLinkServerTime = fServerTime;
            return true;
        }
        ASURA_ASSERTF(false, "Failed to link to our parent entity. Guid %u, ParentGuid %u", GetGuid(), uParentGuid);
        return false;
    }


    Asura_ClientEntity_PhysicalObject *pxParentClient = FindEntity(uParentGuid);

    if (pxParentClient == NULL)
    {
        ASURA_ASSERTF(false, "Failed to find entity to link to. Guid %u, ParentGuid %u", GetGuid(), uParentGuid);
        return false;
    }
    else
    {
        Asura_Skin_Instance &xParentShapeInstance = pxParentClient->GetSkinInstance();
        Asura_Animation *pxParentAnimation = xParentShapeInstance.GetAnimation();

        if (pxParentAnimation == NULL)
        {
            ASURA_ASSERTF(false, "Parent entity doesn't have an animation to link to. Guid %u, ParentGuid %u", GetGuid(), uParentGuid);
            return false;
        }
        else
        {
            Asura_Animation *pxAnimation = m_xSkinInstance.GetAnimation();

            if (pxAnimation == NULL)
            {
                ASURA_ASSERTF(false, "Child entity doesn't have an animation to link to. Guid %u, ParentGuid %u", GetGuid(), uParentGuid);
                return false;
            }
            else if (pxParentAnimation->LinkAnimation_BoneRelativeObjectSpace(pxAnimation, xBoneRelativePos, xBoneRelativeOri, uBoneID, false, 0))
            {
                m_uParentGuid = uParentGuid;
                m_fParentLinkServerTime = fServerTime;
                return true;
            }
            else
            {
                ASURA_ASSERTF(false, "Failed to link to our parent entity. Guid %u, ParentGuid %u", GetGuid(), uParentGuid);
                return false;
            }
        }
    }
}















// match: 0x00E17830
bool Asura_ClientEntity_PhysicalObject::LinkToParent(const unsigned int uParentGuid, const unsigned int uMarkerHash, const unsigned int uBoneID, const Asura_Vector_3 &xPosition, float fServerTime)
{
    if (m_fParentLinkServerTime > fServerTime)
    {

        return true;
    }

    if (m_uParentGuid == ASURA_GUID_UNREGISTERED)
    {
        Asura_ClientEntity_PhysicalObject *pxParentClient = FindEntity(uParentGuid);

        if (pxParentClient == NULL)
        {
            ASURA_ASSERTF(false, "Failed to find entity to link to. Guid %u, ParentGuid %u", GetGuid(), uParentGuid);
            return false;
        }
        else
        {
            Asura_Skin_Instance &xParentShapeInstance = pxParentClient->GetSkinInstance();
            Asura_Animation *pxParentAnimation = xParentShapeInstance.GetAnimation();

            if (pxParentAnimation == NULL)
            {
                ASURA_ASSERTF(false, "Parent entity doesn't have an animation to link to. Guid %u, ParentGuid %u", GetGuid(), uParentGuid);
                return false;
            }
            else
            {
                Asura_Animation *pxAnimation = m_xSkinInstance.GetAnimation();

                if (pxAnimation == NULL)
                {
                    ASURA_ASSERTF(false, "Child entity doesn't have an animation to link to. Guid %u, ParentGuid %u", GetGuid(), uParentGuid);
                    return false;
                }
                else
                {
                    m_pxParentAttachment = new Asura_AnimationAttachment_Sticky(pxAnimation, false, uBoneID, xPosition);

                    if (m_pxParentAttachment->LinkAttachment(pxParentAnimation, uMarkerHash, false))
                    {
                        m_uParentGuid = uParentGuid;
                        m_fParentLinkServerTime = fServerTime;
                        UpdateVisibilityWhileAttached();
                        return true;
                    }
                    else
                    {
                        ASURA_ASSERTF(false, "Failed to link to our parent entity. Guid %u, ParentGuid %u", GetGuid(), uParentGuid);
                        delete m_pxParentAttachment;
                        m_pxParentAttachment = NULL;
                        return false;
                    }
                }
            }
        }
    }
    else
    {
        ASURA_ASSERTF(m_uParentGuid == uParentGuid, "We already have a parent - cannot link to a second one. Guid %u, PreviousParentGuid %u, NewParentGuid %u", GetGuid(), GetParentGuid(), uParentGuid);
        return false;
    }
}








// match: 0x00E17DD0
void Asura_ClientEntity_PhysicalObject::FinishUnlinkingFromParent(float fServerTime)
{
    const Asura_Animation *const pxAnimation = m_xSkinInstance.GetAnimation();
    if (pxAnimation != NULL)
    {
        const Asura_Vector_3 &xPosition = pxAnimation->GetPosition();
        Asura_Matrix_3x3 xOrientation;
        pxAnimation->GetOrientQuat().ToMatrix(xOrientation);


        TeleportTo(xPosition, xOrientation);
        m_xSkinInstance.SetNewPosAndOri(xPosition, xOrientation);
    }


    if (m_pxParentAttachment != NULL)
    {
        delete m_pxParentAttachment;
        m_pxParentAttachment = NULL;
    }


    m_uParentGuid = ASURA_GUID_UNREGISTERED;
    m_fParentLinkServerTime = fServerTime;
    m_bAttachedWithPhysics = false;
}






// match: 0x00E17FB0
bool Asura_ClientEntity_PhysicalObject::UnlinkFromParent(float fServerTime)
{
    if (m_fParentLinkServerTime > fServerTime)
    {

        return true;
    }

    if (m_uParentGuid == ASURA_GUID_UNREGISTERED)
    {
        ASURA_ASSERTF(false, "We don't have a parent to unlink from. GetGuid %u", GetGuid());
        return false;
    }

    Asura_Animation *pxAnimation = m_xSkinInstance.GetAnimation();
    ASURA_ASSERTF(pxAnimation, "Child entity doesn't have an animation to be unlinked. Guid %u, ParentGuid %u", GetGuid(), GetParentGuid());
    if (pxAnimation == NULL)
    {
        return false;
    }

    Asura_ClientEntity_PhysicalObject *pxParentClient = FindEntityIncludingDestroyed(m_uParentGuid);
    if (pxParentClient != NULL)
    {
        Asura_Skin_Instance &xParentShapeInstance = pxParentClient->GetSkinInstance();
        Asura_Animation *pxParentAnimation = xParentShapeInstance.GetAnimation();

        if (pxParentAnimation == NULL)
        {
            ASURA_ASSERTF(false, "Parent entity doesn't have an animation to unlink from. Guid %u, ParentGuid %u", GetGuid(), GetParentGuid());
            return false;
        }

        if (pxParentAnimation->UnlinkAnimation(pxAnimation))
        {
            FinishUnlinkingFromParent(fServerTime);
            return true;
        }
        else
        {
            ASURA_ASSERTF(false, "Failed to unlink from our parent entity. Guid %u, ParentGuid %u", GetGuid(), GetParentGuid());
            return false;
        }
    }


    Asura_ClientEntity_Container *pxParentContainer = Asura_ClientEntity_Container::FindEntityIncludingDestroyed(m_uParentGuid);
    if (pxParentContainer != NULL)
    {
        const bool bOk = pxParentContainer->UnlinkAnimation(pxAnimation);
        ASURA_ASSERTF(bOk, "Failed to unlink from our parent entity. Guid %u, ParentGuid %u", GetGuid(), GetParentGuid());
        if (bOk)
        {
            FinishUnlinkingFromParent(fServerTime);
        }
        return bOk;
    }



    m_uParentGuid = ASURA_GUID_UNREGISTERED;
    m_fParentLinkServerTime = fServerTime;



    return false;
}


// match: 0x00E18540
void Asura_ClientEntity_PhysicalObject::UpdateVisibilityWhileAttached()
{
    if (m_pxParentAttachment == NULL) { return; }




    unsigned int uFlags = m_pxParentAttachment->GetRenderFlagsToAdd();
    if (IsInvisible()) { uFlags |= ASURA_HIERARCHY_RENDER_DONTRENDER; }
    else { uFlags &= ~ASURA_HIERARCHY_RENDER_DONTRENDER; }

    m_pxParentAttachment->SetRenderFlagsToAdd(uFlags);
}
// match: 0x00E18690
void Asura_ClientEntity_PhysicalObject::OnVisibilityChanged()
{
    if (m_pxParentAttachment != NULL)
    {
        UpdateVisibilityWhileAttached();
    }

    if (GetSkinInstance().GetAnimation())
    {
        Asura_AnimationAttachment *pxAttachment = GetSkinInstance().GetAnimation()->GetFirstAttachment();
        while (pxAttachment != NULL)
        {
            pxAttachment->OnParentVisibilityChanged(IsInvisible());
            pxAttachment = pxAttachment->GetNextAttachment();
        }
    }
}

// match: 0x00E18770
void Asura_ClientEntity_PhysicalObject::GetLineOfSightAABB(Asura_Bounding_Box &xAABB) const
{
    Asura_Animation *pxAnim = m_xSkinInstance.GetAnimation();

    if (pxAnim != NULL)
    {
        if (m_uParentGuid == ASURA_GUID_UNREGISTERED)
        {

            pxAnim->SetPositionAndOrientation(GetCurrentPosition(), GetCurrentOrientation());
        }
        pxAnim->GetCoarseBoundingBox(xAABB);
    }
    else
    {
        xAABB = m_xSkinInstance.GetBB();
    }
}
// match: 0x00E188C0
void Asura_ClientEntity_PhysicalObject::PreDestructionShutdown()
{


    if (m_pxMovementSystem != NULL)
    {
        m_pxMovementSystem->Reset();
    }


    if (m_uParentGuid != ASURA_GUID_UNREGISTERED)
    {
        bool bFoundParent = FindEntityIncludingDestroyed(m_uParentGuid) != NULL;


        if (!bFoundParent)
        {
            bFoundParent = Asura_ClientEntity_Container::FindEntityIncludingDestroyed(m_uParentGuid) != NULL;
        }



        if (bFoundParent)
        {
            UnlinkFromParent(LargeFloat);
        }
    }


    if (m_pxParentAttachment != NULL)
    {
        delete m_pxParentAttachment;
        m_pxParentAttachment = NULL;
    }

    PARENT::PreDestructionShutdown();
}

// match: 0x00E18A80
const Asura_Vector_3 &Asura_ClientEntity_PhysicalObject::GetCurrentPosition() const
{
    if (GetParentGuid() != ASURA_GUID_UNREGISTERED)
    {
        if (GetAnimation())
        {
            m_xCurrentPosition = GetAnimation()->GetPosition();
            return m_xCurrentPosition;
        }
    }
    if (CanCurrentlyUseMoves() && m_pxMovementSystem->IsMoveInProgress())
    {
        const Asura_Move *pxCurrentMove = m_pxMovementSystem->GetCurrentMove();

        if (pxCurrentMove->GetPositionUsage() == Asura_Move::POSITION_SET_DIRECTLY)
        {
            m_pxMovementSystem->GetCurrentMovePosition(m_xCurrentPosition);
            return m_xCurrentPosition;
        }
    }


    return Asura_Entity_Renderable::GetCurrentPosition();
}
// match: 0x00E18D00
const Asura_Matrix_3x3 &Asura_ClientEntity_PhysicalObject::GetCurrentOrientation() const
{
    if (GetParentGuid() != ASURA_GUID_UNREGISTERED)
    {
        if (GetAnimation())
        {
            m_xCurrentOrientation = GetAnimation()->GetOrientation();
            return m_xCurrentOrientation;
        }
    }

    if (CanCurrentlyUseMoves() && m_pxMovementSystem->IsMoveInProgress())
    {
        const Asura_Move *pxCurrentMove = m_pxMovementSystem->GetCurrentMove();

        if (pxCurrentMove->GetOrientationUsage() == Asura_Move::ORIENTATION_SET_DIRECTLY)
        {
            m_pxMovementSystem->GetCurrentMoveOrientation(m_xCurrentOrientation);
            return m_xCurrentOrientation;
        }
    }

    return Asura_Entity_Renderable::GetCurrentOrientation();
}
// match: 0x00E18EF0
void Asura_ClientEntity_PhysicalObject::GetCurrentVelocity(Asura_Vector_3 &xVelocity) const
{
    if (CanCurrentlyUseMoves() && m_pxMovementSystem->IsMoveInProgress())
    {
        const Asura_Move *pxCurrentMove = m_pxMovementSystem->GetCurrentMove();

        if (pxCurrentMove->GetPositionUsage() == Asura_Move::POSITION_SET_DIRECTLY)
        {
            m_pxMovementSystem->GetCurrentMoveVelocity(xVelocity);
            return;
        }
    }

    Asura_Entity_Renderable::GetCurrentVelocity(xVelocity);
}

// match: 0x00E19020
void Asura_ClientEntity_PhysicalObject::Update()
{

    if (m_pxMovementSystem != NULL)
    {
        m_pxMovementSystem->Update();
    }


    if (m_pxAttachmentManager != NULL)
    {
        m_pxAttachmentManager->Update();
    }

    UpdateGamesceneAnims();

    UpdateAnimation();


    UpdateDialogue();

    UpdateSoundEvent();

    PARENT::Update();


    if (Asura_Entity_System::ShouldRenderClientPosOri())
    {
        Asura_DebugLineRender::AddAxis(GetCurrentPosition(), GetCurrentOrientation(), 0.5f, 1.0f);
    }
}




// match: 0x00E19270
void Asura_ClientEntity_PhysicalObject::OnEntityActivate()
{
    PARENT::OnEntityActivate();

    AddToLineOfSightList();
}
// match: 0x00E192E0
void Asura_ClientEntity_PhysicalObject::SetSkyboxObject(bool bSet)
{
    if (bSet != GetSkyboxObject())
    {
        m_bSkyboxObject = bSet;

        if (m_bSkyboxObject)
        {
            Asura_Skybox::AddSkyboxObject(this);
        }
        else
        {
            Asura_Skybox::RemoveSkyboxObject(this);
        }
    }
}






// match: 0x00E193A0
void Asura_ClientEntity_PhysicalObject::SetIgnoreForLOS(bool bSet)
{
    if (bSet)
    {
        RemoveFromLineOfSightList();
    }
    else
    {
        AddToLineOfSightList();
    }
}




// match: 0x00E19410
Asura_PhysicalObject_AttachmentManager *Asura_ClientEntity_PhysicalObject::CreateDefaultAttachmentManager()
{
    if (m_pxAttachmentManager == NULL)
    {
        m_pxAttachmentManager = new Asura_PhysicalObject_AttachmentManager(*this);
    }
    return m_pxAttachmentManager;
}
