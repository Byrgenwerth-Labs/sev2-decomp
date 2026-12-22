#include "Sniper2_ClientProjectile_GenericProjectile.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Core/Asura_HashedList.h"
#include "Entity/PhysicalObject/Actor/Sniper2_Actor_Messages.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_GenericProjectileData.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_Projectile_Messages.h"
#include "Inventory/Sniper2_Inventory_Item.h"
#include "Inventory/Items/Sniper2_InventoryItem_Projectile.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Skin_Instance.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "SpecialFX/PFX/Asura_PFX_Effect.h"
#include "SpecialFX/PFX/Asura_PFX_System.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
// data: 0x01E6478C
Asura_Hashed_List<Sniper2_ClientProjectile_GenericProjectile> Sniper2_ClientProjectile_GenericProjectile::s_xList(6, false);

static const float ASURA_NETWORK_TIME_BETWEEN_ENTITY_UPDATES = 0.1f;















































// match: 0x015BE3C0
Sniper2_ClientProjectile_GenericProjectile::Sniper2_ClientProjectile_GenericProjectile(unsigned short usClassification, const Sniper2_Message_ProjectileClientUpdate *pxData)
    : Asura_Entity(usClassification, 999u)
    , Asura_ClientEntity_PhysicalObject(usClassification)
    , PARENT(usClassification)
    , m_pxAnimation(NULL)
    , m_pxProjectileData(NULL)
    , m_uPFXTrailHandle(0u)
    , m_bPFXAttached(false)
    , m_fScale(1.0f)
    , m_iSoundHandle(-1)
    , m_pxContainerAttachment(NULL)
    , m_pxPFXAttachment(NULL)
    , m_uTargetGuid(999u)
{
    SetBlueprintTypeHashID(pxData->GetBPType());
    SetBlueprintHashID(pxData->GetMyBP());
    m_pxProjectileData = Sniper2_GenericProjectileData::GetDataByHash(pxData->m_uBlueprintHashID, pxData->GetBPType(), pxData->GetMyBP());
    m_fScale = pxData->GetScale();

    unsigned int uSkin = m_pxProjectileData->GetSkin();
    if (uSkin != 0u) {
        Asura_Skin_Instance &xShapeInstance = GetSkinInstance();







        m_pxAnimation = new Asura_Animation(uSkin);
        xShapeInstance.SetAnimationPointer(m_pxAnimation);
        SetClientControlsSkinAndAnim(true);

        unsigned int uRestAnim = m_pxProjectileData->GetRestAnim();
        if (uRestAnim != 0u) {
            unsigned int uFlags = 0x10003;
            unsigned int uPriority = 24576u;

            Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend(1.0f);
            Asura_AnimationController_Animation *pxAACA = m_pxAnimation->CreateControllerAnimation(uFlags, uPriority, uRestAnim, pxBlend, NULL);
            if (pxAACA == NULL) {

                ASURA_ASSERT(false, "Unable to create rest anim");
                delete pxBlend;
            } else {
                pxAACA->Play();
            }
        }
    }

    AttachContainerTrail();
    s_xList.AddToList(this, true);
    Asura_Entity_Client::AddToUpdateableClientList(this);
}















// match: 0x015BEA80
Sniper2_ClientProjectile_GenericProjectile::~Sniper2_ClientProjectile_GenericProjectile()
{
    Asura_Sound_Event_System::Stop(m_iSoundHandle, -1.0f, true);
    DestroyTrails();
    s_xList.RemoveFromList(this);
}















// match: 0x015BEBE0
Asura_Entity *Sniper2_ClientProjectile_GenericProjectile::Create(const Asura_Message *pxMessage)
{
    const Sniper2_Message_ProjectileClientUpdate *pxData = static_cast<const Sniper2_Message_ProjectileClientUpdate *>(pxMessage->GetData());

    Sniper2_ClientProjectile_GenericProjectile *pxClient = new Sniper2_ClientProjectile_GenericProjectile(32779, pxData);
    if (pxClient != NULL) {
        pxClient->HandleMessage(pxMessage);
        pxClient->m_uOwnerGuid = pxData->GetOwnerGuid();
        Sniper2_ClientEntity_Actor *pxClientActor = Sniper2_ClientEntity_Actor::FindEntity(pxData->GetOwnerGuid());
        if (pxClientActor != NULL) {
            Sniper2_Inventory_Item *pxItem = pxClientActor->GetCurrentItem();
            if (pxItem != NULL && pxItem->GetItemType() == SNIPER2_INVENTORYITEMTYPE_PROJECTILE) {
                Sniper2_InventoryItem_Projectile *pxProjectile = static_cast<Sniper2_InventoryItem_Projectile *>(pxItem);
                pxProjectile->SetProjectileGuid(pxClient->GetGuid());
            }
        }
    }
    return pxClient;
}














// match: 0x015BEDB0
void Sniper2_ClientProjectile_GenericProjectile::Update()
{
    unsigned int uMarkerHash = m_pxProjectileData->GetTrailMarkerPoint();
    unsigned int uPFXEffectID = 0u;
    unsigned int uPFXHash = m_pxProjectileData->GetTrailPFX();

    if (uPFXHash != 0u) {
        if (m_uPFXTrailHandle == 0u && !IsDestroyed()) {
            if (!m_bPFXAttached) {
                Asura_PFX_Effect_PostCreateFunctor_Scale xScaleFunctor(m_fScale);
                uPFXEffectID = Asura_PFX_Effect::Create(GetCurrentPosition(), GetCurrentOrientation(), uPFXHash, NULL, 143, GetOwnerGuid(), &xScaleFunctor);
                if (uPFXEffectID != 0u) {
                    Asura_Animation *pxAnim = GetAnimation();
                    if (pxAnim != NULL && uMarkerHash != 0u && pxAnim->HasMarker(uMarkerHash)) {











                        Asura_AnimationAttachment_PFX *pxAttachmentAsPFX = new Asura_AnimationAttachment_PFX(uPFXEffectID, true);
                        m_pxPFXAttachment = pxAttachmentAsPFX;
                        if (pxAttachmentAsPFX != NULL) {
                            pxAttachmentAsPFX->SetDeleteWhenFinished(false);
                            m_bPFXAttached = pxAttachmentAsPFX->LinkAttachment(pxAnim, uMarkerHash, false);
                        }
                        m_uPFXTrailHandle = 0u;
                    } else {
                        m_uPFXTrailHandle = uPFXEffectID;
                    }
                }
            }
        } else if (!m_bPFXAttached) {
            Asura_PFX_System::SetEffectPosition(m_uPFXTrailHandle, GetCurrentPosition(), GetCurrentOrientation(), false);
        }
    }

    UpdateProjectileSound();
    Sniper2_ClientEntity_PhysicalObject::Update();
}














// match: 0x015BF420
void Sniper2_ClientProjectile_GenericProjectile::UpdateProjectileSound()
{
    if (m_pxProjectileData->GetSoundEventHash()) {
        if (m_iSoundHandle != -1) {
            if (!Asura_Sound_Event_System::IsPlaying(m_iSoundHandle)) {
                Asura_Sound_Event_System::Stop(m_iSoundHandle, -1.0f, true);
            }
        }
        if (m_iSoundHandle == -1) {
            const Asura_Sound_Event *pxSoundEvent = Asura_Sound_Event_Storage::FindEvent(m_pxProjectileData->GetSoundEventHash());
            Asura_Sound_Event_System::PlayEvent(pxSoundEvent, &m_iSoundHandle, &GetCurrentPosition(), 1.0f, GetGuid(), 1.0f);
        } else {
            Asura_Sound_Event_System::UpdatePosition(m_iSoundHandle, GetCurrentPosition());
        }
    }
}











// match: 0x015BF620
bool Sniper2_ClientProjectile_GenericProjectile::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case 152:
        {
            const Sniper2_Message_GenericProjectileClientUpdate *pxData = static_cast<const Sniper2_Message_GenericProjectileClientUpdate *>(pxMessage->GetData());
            ProcessClientUpdate(pxData, pxMessage->GetSentTime(), true);
            return PARENT::HandleMessage(pxMessage);
        }
    case 2:
        return PARENT::HandleMessage(pxMessage);
    case 32854:
        return true;
    case 32832:
        {
            const Sniper2_Message_ActorLaunchProjectile *pxData = static_cast<const Sniper2_Message_ActorLaunchProjectile *>(pxMessage->GetData());
            if (pxData != NULL) {
                const Asura_Vector_3 &xPosition = pxData->GetPosition();
                const Asura_Vector_3 &xVelocity = pxData->GetVelocity();
                const Asura_Quat &xOrientation = pxData->GetOrientation();
                InitialiseMovingObject(xPosition, xOrientation, xVelocity, pxMessage->GetSentTime() - ASURA_NETWORK_TIME_BETWEEN_ENTITY_UPDATES);
            }
            return true;
        }
    default:
        return PARENT::HandleMessage(pxMessage);
    }
}

















// match: 0x015BF7E0
bool Sniper2_ClientProjectile_GenericProjectile::LinkToParent(const unsigned int uParentGuid, const unsigned int uMarkerHash, float fServerTime, const bool bWithPhysics)
{
    bool bResult = Asura_ClientEntity_PhysicalObject::LinkToParent(uParentGuid, uMarkerHash, fServerTime, bWithPhysics);
    if (bResult) {
        Asura_AnimationAttachment *pxParentAttachment = GetParentAttachment();
        if (pxParentAttachment != NULL) {
            Asura_Vector_3 xPositionOffset(0.0f, 0.0f, 0.0f);
            Asura_Quat xOrientationOffset = Asura_Maths::IdentityQuat;
            pxParentAttachment->SetMarkerPointOffset(xPositionOffset, xOrientationOffset);
        }
    }
    return bResult;
}





// match: 0x015BF970
bool Sniper2_ClientProjectile_GenericProjectile::LinkToParent(const unsigned int uParentGuid, const Asura_Vector_3 &xBoneRelativePos, const Asura_Quat &xBoneRelativeOri, const unsigned int uBoneID, float fServerTime, unsigned int uUniqueID)
{
    return Asura_ClientEntity_PhysicalObject::LinkToParent(uParentGuid, xBoneRelativePos, xBoneRelativeOri, uBoneID, fServerTime, uUniqueID);
}

// match: 0x015BFA00
bool Sniper2_ClientProjectile_GenericProjectile::LinkToParent(const unsigned int uParentGuid, const unsigned int uMarkerHash, const unsigned int uBoneID, const Asura_Vector_3 &xPosition, float fServerTime)
{
    return Asura_ClientEntity_PhysicalObject::LinkToParent(uParentGuid, uMarkerHash, uBoneID, xPosition, fServerTime);
}

// match: 0x015BFA90
bool Sniper2_ClientProjectile_GenericProjectile::UnlinkFromParent(float fServerTime)
{
    return Asura_ClientEntity_PhysicalObject::UnlinkFromParent(fServerTime);
}
// match: 0x015BFB10
void Sniper2_ClientProjectile_GenericProjectile::ProcessClientUpdate(const Sniper2_Message_GenericProjectileClientUpdate *pxData, const float fServerTime, const bool bProcessPosAndOri)
{
    m_uTargetGuid = pxData->GetTargetGuid();
}

// match: 0x015BFBB0
void Sniper2_ClientProjectile_GenericProjectile::AttachContainerTrail()
{
    if (m_pxAnimation != NULL && m_pxProjectileData != NULL) {
        unsigned int uContainerHash = m_pxProjectileData->GetContainerTrailHash();
        if (uContainerHash != 0u) {
            const unsigned int uMarkerHash = m_pxProjectileData->GetTrailMarkerPoint();
            if (uMarkerHash != 0u) {





                m_pxContainerAttachment = new Asura_AnimationAttachment_ClientContainerInstance(uContainerHash, Asura_Container_InputState::On(), 999u);
                if (m_pxContainerAttachment != NULL) {
                    m_pxContainerAttachment->LinkAttachment(m_pxAnimation, uMarkerHash, false);
                }
            }
        }
    }
}

// match: 0x015BFD80
void Sniper2_ClientProjectile_GenericProjectile::DestroyTrails()
{
    if (m_pxContainerAttachment != NULL) {
        if (m_pxContainerAttachment->IsLinked()) {
            m_pxContainerAttachment->UnlinkAttachment(false);
        }
        delete m_pxContainerAttachment;
        m_pxContainerAttachment = NULL;
    }

    if (m_pxPFXAttachment != NULL) {
        if (m_pxPFXAttachment->IsLinked()) {
            m_pxPFXAttachment->UnlinkAttachment(false);
        }
        delete m_pxPFXAttachment;
        m_pxPFXAttachment = NULL;
    }

    if (m_uPFXTrailHandle != 0u) {
        Asura_PFX_System::StopEffect(m_uPFXTrailHandle, false);
        m_uPFXTrailHandle = 0u;
    }
}
