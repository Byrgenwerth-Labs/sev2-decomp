#include "Inventory/Items/Sniper2_InventoryItem_Projectile.h"

#include "Actor/Sniper2_Actor_AnimationHandler.h"
#include "Actor/Sniper2_Actor_MoveTestsHandler.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_Hierarchy.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Asura_Spline.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_PlayerStats.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Entity/PhysicalObject/Asura_PhysicalObject_AttachmentManager.h"
#include "Entity/PhysicalObject/Actor/Sniper2_Actor_Messages.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_GenericProjectileData.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_Projectile_Messages.h"
#include "Inventory/Sniper2_Inventory_Group.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Physics/Asura_Physics_MovementQuery.h"
#include "ProjectSettings/Asura_PhysicsConfiguration.h"
#include "Rewards/Sniper2_Rewards_System.h"
#include "SpecialFX/PFX/Asura_PFX_Effect.h"
#include "SpecialFX/PFX/Asura_PFX_System.h"
#include "SpecialFX/PFX/Asura_PFX_Trail.h"

// data: 0x01A38B64
static float dbg_fOverLoadTimeout = 3.0f;
// data: 0x01A38B68
static float dbg_fMaxTimerForQuickThrow = 0.1f;

// data: 0x01E67210
float Sniper2_InventoryItem_Projectile::s_fThrowFlagTimer = 0.0f;



























// match: 0x016B5EA0
// Sniper2_InventoryItem_Projectile::Sniper2_InventoryItem_Projectile
Sniper2_InventoryItem_Projectile::Sniper2_InventoryItem_Projectile(Sniper2_Inventory_Group &xParentGroup, const unsigned int uBlueprint)
    : Sniper2_Inventory_Item(SNIPER2_INVENTORYITEMTYPE_PROJECTILE, xParentGroup, uBlueprint),
      m_uProjectileAACAHash(0u),
      m_uProjectileDeltaAACAHash(0u),
      m_uCurrentProjectileGuid(ASURA_GUID_UNREGISTERED),
      m_fTimer(0.0f),
      m_bSentCreateMessage(false),
      m_bSentThrowMessage(false),
      m_bWeaponStowed(false),
      m_pxProjectileArc(NULL),
      m_bDropProjectile(false),
      m_bQuickThrow(false),
      m_uMarkerHash(0u)
{
    SetStateAsValid(Sniper2_Inventory_Item::BEGIN_USING);
    SetStateAsValid(Sniper2_Inventory_Item::USING);
    SetStateAsValid(Sniper2_Inventory_Item::END_USING);
    for (unsigned int u = 0u; u < uMARKERSAMPLES; ++u) {
        m_axMarkerPosHistory[u].Zero();
        m_axMarkerOriHistory[u].Identity();
        m_afMarkerHistoryTimes[u] = 0.0f;
    }
}

// match: 0x016B61B0
// Sniper2_InventoryItem_Projectile::~Sniper2_InventoryItem_Projectile
Sniper2_InventoryItem_Projectile::~Sniper2_InventoryItem_Projectile()
{
    if (m_pxProjectileArc != NULL) {
        delete m_pxProjectileArc;
        m_pxProjectileArc = NULL;
    }
}
// match: 0x016B6290
// Sniper2_InventoryItem_Projectile::HandleMessage
bool Sniper2_InventoryItem_Projectile::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage->GetMsgID() == 32851) {
        Sniper2_ClientEntity_Actor *pxClientActor = GetParentSystem().GetParentClientActor();
        if (pxClientActor != NULL && m_uAttachmentHash != 0u) {
            if (IsItemAttached()) {
                Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = pxClientActor->GetAttachmentManager();
                if (pxAttachmentManager != NULL) {
                    DetachItem(*pxAttachmentManager);
                }
            }
        }
    }
    return Sniper2_Inventory_Item::HandleMessage(pxMessage);
}








// match: 0x016B6390
// Sniper2_InventoryItem_Projectile::GetMovementSpeedLimit
Sniper2_MovementSpeed Sniper2_InventoryItem_Projectile::GetMovementSpeedLimit() const
{
    Sniper2_MovementSpeed eLimit = SNIPER2_MOVESPEED_BEGIN;
    if (IsUsing(false)) {
        const unsigned int uOwnerGuid = GetParentSystem().GetOwnerGuid();
        const Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(uOwnerGuid);
        if (pxClient != NULL && !pxClient->IsProned() && !pxClient->IsInCover(false)) {
            if (GetCurrentState() != Sniper2_Inventory_Item::END_USING || (m_bQuickThrow && pxClient->GetMovementSpeed() > 0)) {
                eLimit = SNIPER2_MOVESPEED_SLOW;
            }
        }
    } else {
        eLimit = SNIPER2_MOVESPEED_FAST;
    }
    return eLimit;
}






// match: 0x016B64C0
// Sniper2_InventoryItem_Projectile::IsAttachIDCritical
bool Sniper2_InventoryItem_Projectile::IsAttachIDCritical(unsigned int uAttachID) const
{
    return uAttachID == GetAttachmentID();
}
// match: 0x016B6520
// Sniper2_InventoryItem_Projectile::GetCriticalInventoryItem
unsigned int Sniper2_InventoryItem_Projectile::GetCriticalInventoryItem() const
{
    return GetItemBlueprintHash();
}
// match: 0x016B6570
// Sniper2_InventoryItem_Projectile::CanUse
bool Sniper2_InventoryItem_Projectile::CanUse() const
{
    const unsigned int uOwnerGuid = GetParentSystem().GetOwnerGuid();
    const Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(uOwnerGuid);
    if (Sniper2_Inventory_Item::CanUse()) {
        if (pxClient != NULL && pxClient->IsLocalPlayer()) {
            return !pxClient->IsInCover(false) || pxClient->IsEmergedFromCover() || pxClient->IsAtEndOfCover() || (pxClient->GetMoveTestsHandler() != NULL && pxClient->GetMoveTestsHandler()->CanEmergeTop(false));
        } else {
            return Sniper2_Inventory_Item::CanUse();
        }
    } else {
        return false;
    }
}




// match: 0x016B6710
// Sniper2_InventoryItem_Projectile::RequestEndUsage
bool Sniper2_InventoryItem_Projectile::RequestEndUsage(const bool bInstant, const unsigned int uTransitionType)
{
    if (uTransitionType == 1u) {
        if (GetCurrentState() == Sniper2_Inventory_Item::BEGIN_USING) {
            if (GetTimeInState() < dbg_fMaxTimerForQuickThrow) {
                m_bQuickThrow = true;
            }
            CreateProjectile();
        }
    }
    return Sniper2_Inventory_Item::RequestEndUsage(bInstant, uTransitionType);
}





// match: 0x016B67B0
// Sniper2_InventoryItem_Projectile::GetCanUseIdling
bool Sniper2_InventoryItem_Projectile::GetCanUseIdling(const bool bInstant, const unsigned int uTransitionType) const
{
    const Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(GetParentSystem().GetOwnerGuid());
    if (pxClient != NULL && !bInstant) {
        return !pxClient->IsEmergingFromCover();
    } else {
        return Sniper2_Inventory_Item::GetCanUseIdling(bInstant, uTransitionType);
    }
}


// match: 0x016B6860
// Sniper2_InventoryItem_Projectile::SetProjectileGuid
void Sniper2_InventoryItem_Projectile::SetProjectileGuid(const unsigned int uGuid)
{ m_uCurrentProjectileGuid = uGuid; }

// match: 0x016B68B0
// Sniper2_InventoryItem_Projectile::GetClientProjectile
const Sniper2_InventoryItem_Projectile *Sniper2_InventoryItem_Projectile::GetClientProjectile() const
{
    ASURA_ASSERT(GetParentSystem().IsServerSide(), "trying to get the corresponding client projectile from a non-server projectile");
    const unsigned int uOwnerGuid = GetParentSystem().GetOwnerGuid();
    const Sniper2_ClientEntity_PhysicalObject *pxClient = Sniper2_ClientEntity_PhysicalObject::FindEntity(uOwnerGuid, true);
    if (pxClient != NULL) {
        const Sniper2_Inventory_System *pxInventorySystem = pxClient->GetInventorySystem();
        if (pxInventorySystem != NULL) {
            const unsigned int uGroupHash = m_xParentGroup.GetHash();
            const Sniper2_Inventory_Group *pxWeaponGroup = pxInventorySystem->GetGroup(uGroupHash);
            if (pxWeaponGroup != NULL) {
                const unsigned int uItemHash = GetItemBlueprintHash();
                return static_cast<const Sniper2_InventoryItem_Projectile *>(pxWeaponGroup->GetItem(uItemHash));
            }
        }
    }
    return NULL;
}

// match: 0x016B6A10
// stop: CRC on switch $LN label numbering only (0 bytes differ)
// Sniper2_InventoryItem_Projectile::OnStateChange
void Sniper2_InventoryItem_Projectile::OnStateChange(const unsigned int uOldState, const unsigned int uNewState)
{
    Sniper2_Inventory_Item::OnStateChange(uOldState, uNewState);
    if (uNewState != USING && m_pxProjectileArc != NULL) {
        delete m_pxProjectileArc;
        m_pxProjectileArc = NULL;
    }
    switch (uOldState) {
    case END_USING:
    {
        if (GetParentSystem().IsClientSide()) {
            Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();
            if (pxActor != NULL) {
                pxActor->SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_ITEM, Sniper2_ClientEntity_Actor::AIM_DIRECTION_NOT_USED);
                if (m_bWeaponStowed) {
                    pxActor->DrawWeaponFromMarkerPoint(false);
                }
            }
        }
        break;
    }
    default:
        break;
    }
    switch (uNewState) {
    case BEGIN_USING:
    {
        m_uProjectileAACAHash = 0u;
        m_uProjectileDeltaAACAHash = 0u;
        m_uCurrentProjectileGuid = ASURA_GUID_UNREGISTERED;
        m_fTimer = 0.0f;
        m_bSentCreateMessage = false;
        m_bSentThrowMessage = false;
        m_bWeaponStowed = false;
        m_bQuickThrow = false;
        if (GetParentSystem().IsClientSide()) {
            Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();
            if (pxActor != NULL) {
                pxActor->TeleportWeaponToStorageMarkerPoint(false);
                m_bWeaponStowed = true;
            }
            bool bIsInCover = (pxActor != NULL && pxActor->IsLocalPlayer() && pxActor->IsInCover(false));
            if (!bIsInCover) {
                PlayAnimation(uNewState);
            }
        }
        break;
    }
    case USING:
    {
        const Sniper2_GenericProjectileData *pxGPD = Sniper2_GenericProjectileData::GetDataByHash(GetItemBlueprintHash(), 0x2D6282F8, GetItemBlueprintHash());
        m_fTimer = pxGPD->GetTimer();
        if (GetParentSystem().IsClientSide() && !m_bQuickThrow) {
            if (GetCurrentTransitionType() < 2u) {
                PlayAnimation(uNewState);
            }
        }
        break;
    }
    case END_USING:
    {
        if (GetCurrentTransitionType() < 2u) {
            if (GetParentSystem().IsClientSide() && !m_bDropProjectile) {
                PlayAnimation(uNewState);
            }
            Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();
            if (pxActor != NULL) {
                pxActor->SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_ITEM, Sniper2_ClientEntity_Actor::AIM_DIRECTION_LOCK);
            }
        }
        break;
    }
    case IDLING:
    {
        m_uProjectileAACAHash = 0u;
        m_uProjectileDeltaAACAHash = 0u;
        m_uCurrentProjectileGuid = ASURA_GUID_UNREGISTERED;
        m_fTimer = 0.0f;
        m_bSentCreateMessage = false;
        m_bSentThrowMessage = false;
        Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();
        if (pxActor != NULL && pxActor->IsPlayerThrowingGrenadeFromCover()) {
            pxActor->SetPlayerThrowingGrenadeFromCover(false);
        }
        break;
    }
    default:
        break;
    }
}




































// match: 0x016B7010
// Sniper2_InventoryItem_Projectile::PlayAnimation
void Sniper2_InventoryItem_Projectile::PlayAnimation(const unsigned int uState)
{
    Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();
    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = (pxActor != NULL) ? pxActor->GetAnimationHandler() : NULL;
    if (pxAnimHandler != NULL) {
        const Asura_Blueprint *pxBP = GetBlueprint();
        if (pxBP != NULL) {
            unsigned int uActorAnim = 0u;
            unsigned int uFlags = 13u;
            float fTweenInTime = 0.1f;
            float fTweenOutTime = 0.0f;
            Asura_Value xValue;
            unsigned int uParamHash = 0u;
            switch (uState) {
            case BEGIN_USING:
            {
                uParamHash = 0xA7450D16;
                break;
            }
            case USING:
            {
                uParamHash = 0xA7415390;
                uFlags |= 0x10000;
                break;
            }
            case END_USING:
            {
                if ((m_bQuickThrow && (pxActor->GetMovementSpeed() > 0 || pxActor->IsInCover(false))) || pxActor->IsCrouching() || pxActor->IsEmergingFromCover()) {
                    uParamHash = 0x3A086B2A;
                    if (pxActor->IsInCover(false) && !pxActor->IsEmergedFromCover() && !pxActor->IsEmergingFromCover()) {
                        unsigned int uHash = GetCoverQuickThrowAnimParam();
                        if (uHash != 0u) {
                            uParamHash = uHash;
                        }
                    }
                    if (m_bQuickThrow && pxActor->IsInCover(false)) {
                        uFlags |= 0x80000;
                    }
                } else {
                    uParamHash = 0x418F2235;
                }
                fTweenInTime = 0.1f;
                fTweenOutTime = 0.2f;
                break;
            }
            default:
                break;
            }
            if (pxActor->GetBlueprintValueForCurrentMovementState(pxBP, uParamHash, xValue, true)) {
                uActorAnim = xValue.GetHashIDValue();
                if (uActorAnim != 0u) {
                    unsigned int uActorDeltaAnim = 0u;
                    if (pxActor->GetActionDeltaAnimForCurrentStateFromBP(pxBP, uParamHash, xValue, true)) {
                        uActorDeltaAnim = xValue.GetHashIDValue();
                    }
                    m_uProjectileAACAHash = pxAnimHandler->PlayThrowAnimation(uActorAnim, uActorDeltaAnim, fTweenInTime, fTweenOutTime, m_uProjectileDeltaAACAHash, uFlags);
                }
            }
        }
    }

























    if (m_uProjectileAACAHash == 0u) {
        ASURA_ASSERT(false, "Projectile anim not created");
    }
}
// match: 0x016B7460
// Sniper2_InventoryItem_Projectile::IsAnimPlaying
bool Sniper2_InventoryItem_Projectile::IsAnimPlaying() const
{
    unsigned int uOwnerGuid = GetParentSystem().GetOwnerGuid();
    Sniper2_ClientEntity_PhysicalObject *pxActor = Sniper2_ClientEntity_PhysicalObject::FindEntity(uOwnerGuid, true);
    const Sniper2_Actor_AnimationHandler *pxAnimHandler = (pxActor != NULL) ? static_cast<const Sniper2_Actor_AnimationHandler *>(pxActor->GetAnimationHandler()) : NULL;
    const Asura_Animation *pxAnimation = (pxAnimHandler != NULL) ? pxAnimHandler->GetAnimation() : NULL;
    const Asura_AnimationController_Animation *pxAACA = (pxAnimation != NULL) ? pxAnimation->GetControllerAnimationFromHash(m_uProjectileAACAHash) : NULL;
    if (pxAACA != NULL && !pxAACA->IsFinished()) {
        return true;
    }
    return false;
}

// match: 0x016B75C0
// Sniper2_InventoryItem_Projectile::GetAnimFlags
unsigned int Sniper2_InventoryItem_Projectile::GetAnimFlags() const
{
    unsigned int uOwnerGuid = GetParentSystem().GetOwnerGuid();
    Sniper2_ClientEntity_PhysicalObject *pxActor = Sniper2_ClientEntity_PhysicalObject::FindEntity(uOwnerGuid, true);
    const Sniper2_Actor_AnimationHandler *pxAnimHandler = (pxActor != NULL) ? static_cast<const Sniper2_Actor_AnimationHandler *>(pxActor->GetAnimationHandler()) : NULL;
    const Asura_Animation *pxAnimation = (pxAnimHandler != NULL) ? pxAnimHandler->GetAnimation() : NULL;
    const Asura_AnimationController_Animation *pxAACA = (pxAnimation != NULL) ? pxAnimation->GetControllerAnimationFromHash(m_uProjectileAACAHash) : NULL;
    if (pxAACA != NULL) {
        return pxAACA->GetFlagsForLastFrame();
    }
    return 0xFFFFFFFFu;
}


// match: 0x016B7710
// Sniper2_InventoryItem_Projectile::GetMarkerHash
unsigned int Sniper2_InventoryItem_Projectile::GetMarkerHash() const
{
    if (m_uMarkerHash == 0u) {
        const Sniper2_GenericProjectileData *pxGPD = Sniper2_GenericProjectileData::GetDataByHash(GetItemBlueprintHash(), 0x2D6282F8, GetItemBlueprintHash());
        if (pxGPD != NULL) {
            m_uMarkerHash = pxGPD->GetLinkMarkerPoint();
        }
    }
    return m_uMarkerHash;
}

// match: 0x016B77C0
// Sniper2_InventoryItem_Projectile::AttachItem
void Sniper2_InventoryItem_Projectile::AttachItem(unsigned int uBPHash, Asura_PhysicalObject_AttachmentManager &xAttachmentManager)
{
    const Asura_Blueprint *pxAttachBP = Asura_Blueprint_System::GetBlueprintByHashID(uBPHash, m_uAttachmentHash);
    Sniper2_ClientEntity_Actor *pxClientActor = GetParentSystem().GetParentClientActor();
    if (pxAttachBP != NULL && pxClientActor != NULL) {
        unsigned int uNumMarkers = pxAttachBP->GetParameterAsUInt(0x26D1F023, 0u);
        unsigned int uStartIndex = (uNumMarkers != 0u) ? (pxClientActor->GetGuid() % uNumMarkers) : 0u;
        unsigned int uMarkerParam = (uStartIndex != 0u) ? (0xC2635D5Au + uStartIndex) : 0x0E875596u;
        unsigned int uMarker = pxAttachBP->GetParameterAsHash(uMarkerParam, 0u);
        if (uNumMarkers != 0u) {
            Asura_Vector_3 xPos(0.0f, 0.0f, 0.0f);
            for (unsigned int u = 0u; u < uNumMarkers && !pxClientActor->GetMarkerLocationFromHash(uMarker, &xPos, NULL, true, -1, false); ++u) {
                uStartIndex = (uStartIndex + 1) % uNumMarkers;
                uMarkerParam = (uStartIndex != 0u) ? (0xC2635D5Au + uStartIndex) : 0x0E875596u;
                uMarker = pxAttachBP->GetParameterAsHash(uMarkerParam, 0u);
            }
        }
        xAttachmentManager.AddAttachment(pxAttachBP, 0u, uMarker, 0u);
        xAttachmentManager.ChangeAttachmentState(m_uAttachmentHash, Asura_ContainerState::GetOnStateHash(), 0u);
        m_uInitialAttachMarker = xAttachmentManager.GetAttachmentMarkerID(m_uAttachmentHash);
    }
}

// match: 0x016B7A80
// stop: CRC on switch $LN / ucIgnore scope numbering only (0 bytes differ)
// Sniper2_InventoryItem_Projectile::UpdateClientState
void Sniper2_InventoryItem_Projectile::UpdateClientState()
{
    if (GetParentSystem().IsMaster() && GetParentSystem().InfiniteAmmo() && IsEmpty()) {
        SetCurrentQuantity(GetMaxQuantity());
    }
    Sniper2_ClientEntity_Actor *pxClientActor = GetParentSystem().GetParentClientActor();
    if (pxClientActor == NULL) {




        ASURA_ASSERT(0, "Thrown projectiles only work with actors");
        return;
    }
    if (m_uAttachmentHash != 0u) {
        Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = pxClientActor->GetAttachmentManager();
        if (pxAttachmentManager != NULL) {
            if (IsItemAttached()) {
                if (GetCurrentQuantity() == 0) {
                    DetachItem(*pxAttachmentManager);
                }
            } else {
                if (GetCurrentQuantity() > 0) {
                    AttachItem(0x843A3731, *pxAttachmentManager);
                }
            }
        }
    }
    switch (GetCurrentState()) {
    case INACTIVE:
    case IDLING:
        break;
    case BEGIN_USING:
    {
        if (GetParentSystem().IsMaster() && GetCurrentTransitionType() < 2u) {
            if (GetAnimFlags() & 0x1000000) {
                CreateProjectile();
            }
        }
        Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();
        if (pxActor != NULL && pxActor->IsLocalPlayer() && pxActor->IsInCover(false) && !pxActor->IsEmergedFromCover() && !m_bQuickThrow && GetCurrentTransitionType() < 2u) {
            if (GetTimeInState() > dbg_fMaxTimerForQuickThrow) {
                if (GetTimeInState() > 2.0f * dbg_fMaxTimerForQuickThrow) {
                    PlayAnimation(BEGIN_USING);
                }
                pxActor->SetPlayerThrowingGrenadeFromCover(true);
            }
        }
        bool bIsInCover = (pxActor != NULL && pxActor->IsLocalPlayer() && pxActor->IsInCover(false));
        if (!IsAnimPlaying() && (!bIsInCover || GetTimeInState() > 2.0f * dbg_fMaxTimerForQuickThrow || m_bQuickThrow || GetCurrentTransitionType() >= 2u)) {
            RequestNextUsingState();
        } else if (GetTimeInState() > 5.0f) {
























            ASURA_ASSERT(false, "Projectile inventory item timing out, messages probably got handled in the wrong order on the server");
            RequestNextUsingState();
        }
        break;
    }
    case USING:
    {
        if (!GetParentSystem().IsMaster()) {
            break;
        }
        if (GetCurrentTransitionType() >= 2u) {
            if (m_pxProjectileArc != NULL) {
                delete m_pxProjectileArc;
                m_pxProjectileArc = NULL;
            }
            RequestNextIdlingState();
            break;
        }
        if (GetParentSystem().IsMaster() && (GetAnimFlags() & 0x1000000)) {
            CreateProjectile();
        }
        if (!IsAnimPlaying() || pxClientActor->IsDead() || m_fTimer <= 0.0f || m_bDropProjectile) {
            if (m_pxProjectileArc != NULL) {
                delete m_pxProjectileArc;
                m_pxProjectileArc = NULL;
            }
            if (!pxClientActor->IsEmergingFromCover()) {
                RequestIdling(false, 0u);
            }
            if (pxClientActor->IsDead()) {
                m_bDropProjectile = true;
            }
            break;
        }
        const Sniper2_GenericProjectileData *pxGPD = Sniper2_GenericProjectileData::GetDataByHash(GetItemBlueprintHash(), 0x2D6282F8, GetItemBlueprintHash());
        if (m_pxProjectileArc == NULL) {
            if (pxClientActor->IsLocalPlayer() && pxGPD != NULL && !m_bQuickThrow) {

























                m_pxProjectileArc = new Sniper2_Projectile_Arc(pxGPD);
                m_pxProjectileArc->SetFadedOut();
                if (m_pxProjectileArc != NULL) {
                    m_pxProjectileArc->FadeIn();
                }
            }
        }
        if (m_pxProjectileArc != NULL) {
            Asura_Vector_3 xAimDir;
            Asura_Vector_3 xPosition;
            Asura_Matrix_3x3 xOrientation;
            Asura_AVector3 xAVec;
            pxClientActor->GetAimDirection(xAVec);
            xAimDir = xAVec;
            const Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = pxClientActor->GetAnimationHandler();
            const Asura_Blueprint *pxBP = GetBlueprint();
            Asura_Value xValue;
            unsigned int uParamHash = 0x418F2235;
            bool bIsSecondary = false;
            if (pxClientActor->IsCrouching() || pxClientActor->IsEmergedFromCover()) {
                bIsSecondary = true;
                uParamHash = 0x3A086B2A;
            }
            if (pxAnimHandler != NULL && pxBP != NULL && pxClientActor->GetBlueprintValueForCurrentMovementState(pxBP, uParamHash, xValue, true)) {
                unsigned int uActorAnim = xValue.GetHashIDValue();
                pxAnimHandler->PredictMarkerLocationAtAnimFlag(uActorAnim, GetMarkerHash(), 0x8000000, xPosition, xOrientation, bIsSecondary);
            } else {
                pxClientActor->GetMarkerLocationFromHash(GetMarkerHash(), &xPosition, &xOrientation, true, -1, false);
            }
            Asura_Vector_3 xProjectileVel;
            Sniper2_InventoryItem_Projectile::CalculateAdjustedProjectileVelocity(xProjectileVel, xAimDir, pxGPD);
            m_pxProjectileArc->SetLaunchParameters(xPosition, xOrientation, xProjectileVel);
            m_pxProjectileArc->Update();
        }
        break;
    }
    case END_USING:
    {
        if (m_bDropProjectile || GetCurrentTransitionType() >= 2u) {
            const Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = pxClientActor->GetAnimationHandler();
            Asura_Animation *pxAnimation = (pxAnimHandler != NULL) ? const_cast<Asura_Animation *>(pxAnimHandler->GetAnimation()) : NULL;
            Asura_AnimationController_Animation *pxAACA = (pxAnimation != NULL) ? pxAnimation->GetControllerAnimationFromHash(m_uProjectileAACAHash) : NULL;
            if (pxAACA != NULL && !pxAACA->IsFinished()) {
                pxAACA->SetControllerFlags(pxAACA->GetControllerFlags() | 2);
                pxAACA->Stop();
                if (m_uProjectileDeltaAACAHash != 0u) {
                    pxAACA = (pxAnimation != NULL) ? pxAnimation->GetControllerAnimationFromHash(m_uProjectileDeltaAACAHash) : NULL;
                    if (pxAACA != NULL && !pxAACA->IsFinished()) {
                        pxAACA->SetControllerFlags(pxAACA->GetControllerFlags() | 2);
                        pxAACA->Stop();
                    }
                }
            }
        }
        if (GetCurrentTransitionType() >= 2u) {
            CancelProjectile();
        } else {
            if (GetParentSystem().IsMaster()) {
                if ((GetAnimFlags() & 0x8000000) || m_fTimer <= 0.0f || m_bDropProjectile) {
                    ThrowProjectile();
                    if (pxClientActor->IsPlayerThrowingGrenadeFromCover() && !m_bDropProjectile) {
                        pxClientActor->SetPlayerThrowingGrenadeFromCover(false);
                    }
                }
            }
        }
        m_bDropProjectile = false;
        if (m_bWeaponStowed) {
            if ((GetAnimFlags() & 0x100) || GetCurrentTransitionType() >= 2u) {
                pxClientActor->DrawWeaponFromMarkerPoint(false);
                m_bWeaponStowed = false;
            }
        }
        if (!IsAnimPlaying() || pxClientActor->IsDead() || GetCurrentTransitionType() >= 2u) {
            RequestNextIdlingState();
        } else if (GetTimeInState() > 5.0f) {




































            ASURA_ASSERT(false, "Projectile inventory item timing out");
            RequestNextIdlingState();
        }
        break;
    }
    default:


        ASURA_ASSERT(false, "Unexpected state found when updating client-state of projectile.");
        break;
    }
    if (GetCurrentState() == USING || GetCurrentState() == END_USING) {
        if (m_afMarkerHistoryTimes[1] != Asura_Timers::GetLocalScaledTime()) {
            if (GetParentSystem().GetParentClientActor() != NULL) {
                m_axMarkerPosHistory[0] = m_axMarkerPosHistory[1];
                m_axMarkerOriHistory[0] = m_axMarkerOriHistory[1];
                m_afMarkerHistoryTimes[0] = m_afMarkerHistoryTimes[1];
                Asura_Matrix_3x3 xOri;
                if (GetParentSystem().GetParentClientActor()->GetMarkerLocationFromHash(GetMarkerHash(), &m_axMarkerPosHistory[1], &xOri, true, -1, false)) {
                    m_axMarkerOriHistory[1].FromMatrix(xOri);
                }
                m_afMarkerHistoryTimes[1] = Asura_Timers::GetLocalScaledTime();
            }
        }
    }
}













// match: 0x016B8E10
// Sniper2_InventoryItem_Projectile::UpdateServerState
void Sniper2_InventoryItem_Projectile::UpdateServerState()
{
    switch (GetCurrentState()) {
    case INACTIVE:
    case IDLING: {
        break; }
    case BEGIN_USING:
    {
        const Sniper2_InventoryItem_Projectile *pxCurrentProjectile = GetClientProjectile();
        if (pxCurrentProjectile == NULL || pxCurrentProjectile->IsUsing(true) || pxCurrentProjectile->GetDestinationState() != USING) {
            RequestNextUsingState();
        } else if (GetTimeInState() > 5.0f) {






            ASURA_ASSERT(false, "Projectile inventory item timing out, messages probably got handled in the wrong order on the server");
            RequestNextUsingState();
        }
        break;
    }
    case USING: {
        break; }
    case END_USING:
    {
        const Sniper2_InventoryItem_Projectile *pxCurrentProjectile = GetClientProjectile();
        if (pxCurrentProjectile == NULL || !pxCurrentProjectile->IsUsing(false)) {
            RequestNextIdlingState();
        } else if (GetTimeInState() > 5.0f) {








            ASURA_ASSERT(false, "Projectile inventory item timing out, messages probably got handled in the wrong order on the server");
            RequestNextIdlingState();
        }
        break;
    }
    default: {


        ASURA_ASSERT(false, "Unexpected state found when updating master-state of weapon.");
        break; }
    }
}
// match: 0x016B90B0
// Sniper2_InventoryItem_Projectile::GetCoverQuickThrowAnimParam
unsigned int Sniper2_InventoryItem_Projectile::GetCoverQuickThrowAnimParam() const
{
    Sniper2_ClientEntity_Actor *pxClient = GetParentSystem().GetParentClientActor();
    const Sniper2_GenericProjectileData *pxGPD = Sniper2_GenericProjectileData::GetDataByHash(GetItemBlueprintHash(), 0x2D6282F8, GetItemBlueprintHash());
    if (pxClient == NULL || pxGPD == NULL) {
        return 0u;
    }
    Asura_Vector_3 xAimDir;
    pxClient->GetLookDirection(xAimDir);
    xAimDir.y = 0.0f;
    xAimDir.Normalise();
    Asura_Matrix_3x3 xOri;
    Asura_Maths::OrientationFromDirection(xOri, -pxClient->GetCurrentOrientation().GetColumn2());
    xAimDir = xOri.ApplyTranspose(xAimDir);
    Asura_Maths::OrientationFromDirection(xOri, xAimDir);
    Asura_Euler_3 xEuler(xOri);
    if (!pxClient->IsAtEndOfCover()) {
        if (xEuler.y > pxGPD->GetCoverTopAngleLimit() || xEuler.y < -pxGPD->GetCoverTopAngleLimit()) {
            if (xEuler.y < -pxGPD->GetCoverLeftThrowAngleLimitLeft() && xEuler.y > pxGPD->GetCoverTopAngleLimit()) {
                return 0x6FF2D831;
            } else if (xEuler.y > pxGPD->GetCoverLeftThrowAngleLimitLeft() && xEuler.y < -pxGPD->GetCoverTopAngleLimit()) {
                return 0x6FF2D82B;
            }
        } else {
            return 0x47D3C158;
        }
    } else if (pxClient->IsFacingRightInCover()) {
        if (xEuler.y > -pxGPD->GetCoverLeftThrowAngleLimitLeft() || xEuler.y < -pxGPD->GetCoverLeftThrowAngleLimitRight()) {
            if (xEuler.y > -pxGPD->GetCoverTopAngleLimit() && xEuler.y < -pxGPD->GetCoverLeftThrowAngleLimitRight()) {
                return 0x47D3C158;
            } else if (xEuler.y > pxGPD->GetCoverLeftThrowAngleLimitLeft() && xEuler.y < -pxGPD->GetCoverTopAngleLimit()) {
                return 0x6FF2D82B;
            }
        } else {
            return 0x6FF2D831;
        }
    } else {
        if (xEuler.y < pxGPD->GetCoverLeftThrowAngleLimitLeft() || xEuler.y > pxGPD->GetCoverLeftThrowAngleLimitRight()) {
            if (xEuler.y < pxGPD->GetCoverTopAngleLimit() && xEuler.y > pxGPD->GetCoverLeftThrowAngleLimitRight()) {
                return 0x47D3C158;
            } else if (xEuler.y < -pxGPD->GetCoverLeftThrowAngleLimitLeft() && xEuler.y > pxGPD->GetCoverTopAngleLimit()) {
                return 0x6FF2D831;
            }
        } else {
            return 0x6FF2D82B;
        }
    }
    return 0u;
}




























// match: 0x016B96F0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Sniper2_InventoryItem_Projectile::CalculateAdjustedProjectileVelocity
void Sniper2_InventoryItem_Projectile::CalculateAdjustedProjectileVelocity(Asura_Vector_3 &xOutputVel, const Asura_Vector_3 &xAimDirection, const Sniper2_GenericProjectileData *pxGPD)
{
    if (pxGPD == NULL) {
        xOutputVel.Zero();
        return;
    }
    Asura_Matrix_3x3 xAimOri;
    Asura_Maths::OrientationFromDirection(xAimOri, xAimDirection);
    Asura_Euler_3 xAimEuler;
    xAimEuler.FromMatrix(xAimOri);
    xAimEuler.x = Asura_Maths::ClampToRange<float>(xAimEuler.x + pxGPD->GetPitchAdjustment(), pxGPD->GetMinPitch(), pxGPD->GetMaxPitch());
    xAimEuler.ToMatrix(xAimOri);
    xOutputVel = xAimOri.GetColumn2() * pxGPD->GetMuzzleVelocity();
}










// match: 0x016B9AA0
// Sniper2_InventoryItem_Projectile::CreateProjectile
void Sniper2_InventoryItem_Projectile::CreateProjectile()
{
    if (m_bSentCreateMessage) {
        return;
    }
    Asura_Message *pxMessage = Asura_Network::CreateMessage(32831, 60u, 0, NULL);
    if (pxMessage != NULL) {
        Sniper2_Message_CreateGenericProjectile *pxData = static_cast<Sniper2_Message_CreateGenericProjectile *>(pxMessage->GetData());
        pxData->SetPosition(Asura_Maths::ZeroVector3);
        pxData->SetOrientation(Asura_Maths::IdentityQuat);
        pxData->SetProjectileHash(GetItemBlueprintHash());
        pxData->SetDamageScale(1.0f);
        pxData->SetLaunch(false);
        pxData->SetExplodeImmediately(false);
        pxMessage->SetToGuid(GetParentSystem().GetOwnerGuid());
        pxMessage->SetFromGuid(GetParentSystem().GetOwnerGuid());
        Asura_Network::Send(pxMessage, true, true);
        m_bSentCreateMessage = true;
        DecreaseQuantity(1u);
    }
}








// match: 0x016B9E10
// Sniper2_InventoryItem_Projectile::ThrowProjectile
void Sniper2_InventoryItem_Projectile::ThrowProjectile()
{
    if (m_bSentThrowMessage) {
        return;
    }
    Sniper2_ClientEntity_Actor *pxClient = GetParentSystem().GetParentClientActor();
    if (pxClient == NULL) {
        return;
    }
    Asura_Message *pxMessage = Asura_Network::CreateMessage(32832, 56u, 0, NULL);
    const unsigned int uProjectileGuid = m_uCurrentProjectileGuid;






    ASURA_ASSERT(uProjectileGuid != ASURA_GUID_UNREGISTERED, "No projectile to throw");
    if (pxMessage != NULL) {
        Sniper2_Message_ActorLaunchProjectile *pxData = static_cast<Sniper2_Message_ActorLaunchProjectile *>(pxMessage->GetData());
        const Sniper2_GenericProjectileData *pxGPD = Sniper2_GenericProjectileData::GetDataByHash(GetItemBlueprintHash(), 0x2D6282F8, GetItemBlueprintHash());
        Asura_Vector_3 xAimDir;
        if (pxClient->IsInCover(false) && m_bQuickThrow) {
            pxClient->GetLookDirection(xAimDir);
        } else {
            Asura_AVector3 xAVec;
            pxClient->GetAimDirection(xAVec);
            xAimDir = xAVec;
        }
        Asura_Vector_3 xProjectileVel(Asura_Maths::ZeroVector3);
        if (m_bDropProjectile) {
            xProjectileVel = xAimDir;
        } else {
            Sniper2_InventoryItem_Projectile::CalculateAdjustedProjectileVelocity(xProjectileVel, xAimDir, pxGPD);
        }
        Asura_Vector_3 xPosition;
        Asura_Matrix_3x3 xOrientation;
        pxClient->GetMarkerLocationFromHash(GetMarkerHash(), &xPosition, &xOrientation, true, -1, false);
        float fCurrentTime = Asura_Timers::GetLocalScaledTime();
        if (fCurrentTime - m_afMarkerHistoryTimes[1] < 1.0f) {
            Sniper2_InventoryItem_Projectile::s_fThrowFlagTimer = 0.0f;
            if (pxClient->GetAnimation() != NULL) {
                pxClient->GetAnimation()->TraverseControllerAnimations(GetThrowFlagTimer, NULL);
            }
            float fParametric = (Sniper2_InventoryItem_Projectile::s_fThrowFlagTimer - m_afMarkerHistoryTimes[1]) / (fCurrentTime - m_afMarkerHistoryTimes[1]);
            fParametric = Asura_Maths::ClampToRange<float>(fParametric, 0.0f, 1.0f);
            Asura_Quat xCurrent;
            xCurrent.FromMatrix(xOrientation);
            Asura_Quat xThrowOri;
            xThrowOri.Slerp(m_axMarkerOriHistory[1], xCurrent, fParametric);
            xThrowOri.ToMatrix(xOrientation);
            if (fCurrentTime - m_afMarkerHistoryTimes[0] < 1.0f) {
                Asura_HermiteSpline xSpline;
                Asura_Vector_3 xVelocity = xPosition - m_axMarkerPosHistory[1];
                Asura_Vector_3 xPrevVelocity = xPosition - m_axMarkerPosHistory[0];
                xPrevVelocity *= (fCurrentTime - m_afMarkerHistoryTimes[1]) / (fCurrentTime - m_afMarkerHistoryTimes[0]);
                xSpline.Recalculate(m_axMarkerPosHistory[1], xPosition, xPrevVelocity, xVelocity);
                xSpline.GetPosition(fParametric, xPosition);
            } else {
                xPosition -= m_axMarkerPosHistory[1];
                xPosition *= fParametric;
                xPosition += m_axMarkerPosHistory[1];
            }
            float fElapsedTime = Asura_Maths::Max<float>(0.0f, fCurrentTime - Sniper2_InventoryItem_Projectile::s_fThrowFlagTimer);
            xPosition += xProjectileVel * fElapsedTime;
        }
        pxData->SetClassification(32779);
        pxData->SetGuid(uProjectileGuid);
        pxData->SetPosition(xPosition);
        pxData->SetOrientation(Asura_Quat(xOrientation));
        pxData->SetVelocity(xProjectileVel);
        pxData->SetTimer(m_fTimer);
        pxData->SetDamageMultiplier(1.0f);
        pxMessage->SetToGuid(GetParentSystem().GetOwnerGuid());
        pxMessage->SetFromGuid(GetParentSystem().GetOwnerGuid());
        Asura_Network::Send(pxMessage, true, true);
        m_uCurrentProjectileGuid = ASURA_GUID_UNREGISTERED;
        m_fTimer = 0.0f;
        m_bSentThrowMessage = true;
        if (GetParentSystem().IsPlayer()) {
            Sniper2_Rewards_System::HandleEvent(0x1D110663, GetWeaponType());
            Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_GRENADESTHROWN, 1u);
        }
    }
}


































// match: 0x016BAA90
// Sniper2_InventoryItem_Projectile::CancelProjectile
void Sniper2_InventoryItem_Projectile::CancelProjectile()
{
    if (!m_bSentCreateMessage || m_bSentThrowMessage) {
        return;
    }
    Asura_Message *pxMessage = Asura_Network::CreateMessage(2, 0u, 0, NULL);
    if (pxMessage != NULL) {
        pxMessage->SetToGuid(m_uCurrentProjectileGuid);
        pxMessage->SetFromGuid(GetParentSystem().GetOwnerGuid());
        Asura_Network::Send(pxMessage, true, true);
    }
    m_uCurrentProjectileGuid = ASURA_GUID_UNREGISTERED;
    m_fTimer = 0.0f;
    m_bSentCreateMessage = false;
    if (GetCurrentTransitionType() == 2u) {
        IncreaseQuantity(1u);
    }
}








// match: 0x016BABC0
// Sniper2_InventoryItem_Projectile::GetThrowFlagTimer
bool Sniper2_InventoryItem_Projectile::GetThrowFlagTimer(unsigned int, Asura_AnimationController_Animation *pxAnimController, void *)
{
    if (pxAnimController != NULL) {
        float fParamTime;
        if (pxAnimController->GetPositionOfFlagStart(0x8000000, fParamTime)) {
            float fCurrentPos = pxAnimController->GetParametricTimer();
            float fDuration = pxAnimController->GetDuration();
            Sniper2_InventoryItem_Projectile::s_fThrowFlagTimer = Asura_Timers::GetLocalScaledTime() - (fCurrentPos - fParamTime) * fDuration;
            return false;
        }
    }
    return true;
}


// match: 0x016BACA0
// Sniper2_InventoryItem_Projectile::GetPredictedProjectileImpactPos
Asura_Vector_3 Sniper2_InventoryItem_Projectile::GetPredictedProjectileImpactPos() const
{
    Sniper2_ClientEntity_Actor *pxClient = GetParentSystem().GetParentClientActor();
    if (pxClient == NULL) {
        pxClient = Sniper2_ClientEntity_Actor::FindEntity(GetParentSystem().GetOwnerGuid());
    }
    if (pxClient == NULL) {
        return Asura_Maths::ZeroVector3;
    }
    const Sniper2_GenericProjectileData *pxGPD = Sniper2_GenericProjectileData::GetDataByHash(GetItemBlueprintHash(), 0x2D6282F8, GetItemBlueprintHash());
    if (pxGPD == NULL) {
        return Asura_Maths::ZeroVector3;
    }
    Asura_Vector_3 xAimDir;
    Asura_Vector_3 xPosition;
    Asura_Matrix_3x3 xOrientation;
    Asura_AVector3 xAVec;
    pxClient->GetAimDirection(xAVec);
    xAimDir = xAVec;
    const Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = pxClient->GetAnimationHandler();
    const Asura_Blueprint *pxBP = GetBlueprint();
    Asura_Value xValue;
    unsigned int uParamHash = 0x418F2235;
    bool bIsSecondary = false;
    if (pxClient->IsCrouching() || pxClient->IsEmergedFromCover()) {
        bIsSecondary = true;
        uParamHash = 0x3A086B2A;
    }
    if (pxAnimHandler != NULL && pxBP != NULL && pxClient->GetBlueprintValueForCurrentMovementState(pxBP, uParamHash, xValue, true)) {
        unsigned int uActorAnim = xValue.GetHashIDValue();
        pxAnimHandler->PredictMarkerLocationAtAnimFlag(uActorAnim, GetMarkerHash(), 0x8000000, xPosition, xOrientation, bIsSecondary);
    } else {
        pxClient->GetMarkerLocationFromHash(GetMarkerHash(), &xPosition, &xOrientation, true, -1, false);
    }
    Asura_Vector_3 xProjectileVel;
    Sniper2_InventoryItem_Projectile::CalculateAdjustedProjectileVelocity(xProjectileVel, xAimDir, pxGPD);
    float fStep = 0.25f;
    float fTime = 0.0f;
    Asura_OBB xSphere(0.1f);
    Asura_Physics_MovementQuery::ASURA_PMQ_COLLISION_PROXY eProxy = Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE;
    if (pxGPD != NULL) {
        Asura_Hierarchy_Skin *pxSkin = Asura_Animation_System::GetSkinByHash(pxGPD->GetSkin());
        if (pxSkin != NULL) {
            xSphere = Asura_OBB(pxSkin->GetCollisionBB());
        }
        if (!pxGPD->GetCollisionProxy()) {
            eProxy = Asura_Physics_MovementQuery::ASURA_PMQCP_OBB;
        }
    }
    const unsigned short usFlagsToIgnore = 516;
    const float fGravity = pxGPD->GetGravityScale() * fASURA_PHYSICS_GRAVITY;
    for (; fTime < 3.0f; fTime += fStep) {
        Asura_Vector_3 xSectionStart = GetArcPosAtTime(xPosition, xProjectileVel, fTime, fGravity);
        Asura_Vector_3 xSectionEnd = GetArcPosAtTime(xPosition, xProjectileVel, fTime + fStep, fGravity);
        Asura_AVector3 xASectionStart(xSectionStart);
        Asura_AVector3 xASectionEnd(xSectionEnd);
        Asura_AVector3 xASectionDisplacment = xASectionEnd - xASectionStart;
        Asura_Physics_MovementQuery xInput(xASectionStart, xASectionDisplacment, xSphere, eProxy, usFlagsToIgnore, true, false, false, false, true, false, 0xFFFFFFFFu, 0xFFFFFFFFu);
        Asura_Physics_MovementQuery_Results xOutput(xInput);
        if (xOutput.GetLastCollisionNormal().Magnitude() > 0.0001f) {
            Asura_AVector3 xAProjectileEndPoint = xASectionStart + xOutput.GetAllowedDisplacement();
            Asura_Vector_3 xPredictedProjectileImpactPos(xAProjectileEndPoint);
            return xPredictedProjectileImpactPos;
        }
    }
    return Asura_Maths::ZeroVector3;
}










































// match: 0x016BB800
// Sniper2_InventoryItem_Projectile::GetArcPosAtTime
Asura_Vector_3 Sniper2_InventoryItem_Projectile::GetArcPosAtTime(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xStartVel, const float fTime, const float fGravity) const
{
    return xStart + xStartVel * fTime + Asura_Vector_3(0.0f, fGravity, 0.0f) * fTime * fTime * 0.5f;
}



// match: 0x016BB910
// Sniper2_Projectile_Arc::Sniper2_Projectile_Arc
Sniper2_Projectile_Arc::Sniper2_Projectile_Arc(const Sniper2_GenericProjectileData *pxProjectileData)
    : m_pxProjectileData(pxProjectileData),
      m_uPFXHandle(0u),
      m_xPosition(Asura_Maths::ZeroVector3),
      m_xOrientation(Asura_Maths::IdentityMatrix3x3),
      m_xVelocity(Asura_Maths::ZeroVector3),
      m_pxSpline(NULL),
      m_axPositions(NULL),
      m_uNumPositions(0u),
      m_uMaxPositions(21u),
      m_eFadeState(SNIPER2_PROJECTILE_ARC_ON),
      m_fAlpha(1.0f),
      m_fFadeTime(1.0f)
{
}
// match: 0x016BBA90
// Sniper2_Projectile_Arc::~Sniper2_Projectile_Arc
Sniper2_Projectile_Arc::~Sniper2_Projectile_Arc()
{
    if (m_uPFXHandle != 0u) {
        Asura_PFX_System::StopEffect(m_uPFXHandle, true);
        m_uPFXHandle = 0u;
    }
    if (m_pxSpline != NULL) {
        delete m_pxSpline;
        m_pxSpline = NULL;
    }
    if (m_axPositions != NULL) {
        delete[] m_axPositions;
        m_axPositions = NULL;
    }
}



// match: 0x016BBBD0
// Sniper2_Projectile_Arc::Update
void Sniper2_Projectile_Arc::Update()
{
    UpdateArc();
    switch (m_eFadeState) {
    case SNIPER2_PROJECTILE_ARC_FADE_IN:
        m_fAlpha += Asura_Timers::GetGameTimeSlice() / m_fFadeTime;
        break;
    case SNIPER2_PROJECTILE_ARC_FADE_OUT:
        m_fAlpha -= Asura_Timers::GetGameTimeSlice() / m_fFadeTime;
        break;
    case SNIPER2_PROJECTILE_ARC_OFF:
        m_fAlpha = 0.0f;
        break;
    default:
        break;
    }
    m_fAlpha = Asura_Maths::ClampToRange<float>(m_fAlpha, 0.0f, 1.0f);
    unsigned int uPFXHash = 0u;
    if (m_pxProjectileData != NULL) {
        uPFXHash = m_pxProjectileData->GetPreviewArcPFX();
    }
    if (uPFXHash == 0u) {
        return;
    }
    if (m_axPositions == NULL || m_uNumPositions <= 2u) {
        if (m_uPFXHandle != 0u) {
            Asura_PFX_System::StopEffect(m_uPFXHandle, true);
            m_uPFXHandle = 0u;
        }
    } else {
        if (m_uPFXHandle == 0u) {
            m_uPFXHandle = Asura_PFX_Effect::Create(m_xPosition, m_xOrientation, uPFXHash, NULL, 1039, ASURA_GUID_UNREGISTERED, NULL);
        } else {
            Asura_PFX_System::SetEffectPosition(m_uPFXHandle, m_xPosition, m_xOrientation, false);
        }
    }
    Asura_PFX_Effect *pxEffect = Asura_PFX_System::GetEffectFromMainUpdate(m_uPFXHandle);
    if (pxEffect != NULL) {
        pxEffect->SetTrailPath(m_axPositions, m_uNumPositions, NULL);
        Asura_PFX_Source *pxSource = pxEffect->GetSource(0u);
        Asura_PFX_Trail_Source *pxTrailSource = static_cast<Asura_PFX_Trail_Source *>(pxSource);
        if (pxSource != NULL) {
            pxTrailSource->SetAlpha(m_fAlpha);
        }
    }
}



























// match: 0x016BBEA0
// stop: temp layout: $T wrap (14 slots, frame +0x10)
// Sniper2_Projectile_Arc::UpdateArc
void Sniper2_Projectile_Arc::UpdateArc()
{
    Asura_Vector_3 xStart(m_xPosition);
    Asura_Vector_3 xPowerVector(m_xVelocity);
    if (m_pxSpline != NULL) {
        delete m_pxSpline;
        m_pxSpline = NULL;
    }



    m_pxSpline = new Asura_Spline<Asura_Vector_3>(m_uMaxPositions);
    float fEndTime = 5.0f;
    unsigned int uMaxContacts = 1u;
    float fStep = 0.25f;
    float fTime = 0.0f;
    unsigned int uContacts = 0u;
    for (; fTime < fEndTime && uContacts < uMaxContacts; fTime += fStep) {
        Asura_Vector_3 xSectionStart = GetArcPosAtTime(xStart, xPowerVector, fTime);
        Asura_Vector_3 xSectionEnd = GetArcPosAtTime(xStart, xPowerVector, fTime + fStep);
        Asura_Vector_3 xDrawnSectionStart(xSectionStart);
        Asura_Vector_3 xDrawnSectionEnd(xSectionEnd);
        Asura_OBB xSphere(0.1f);
        Asura_Physics_MovementQuery::ASURA_PMQ_COLLISION_PROXY eProxy = Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE;
        if (m_pxProjectileData != NULL) {
            Asura_Hierarchy_Skin *pxSkin = Asura_Animation_System::GetSkinByHash(m_pxProjectileData->GetSkin());
            if (pxSkin != NULL) {
                xSphere = Asura_OBB(pxSkin->GetCollisionBB());
            }
            if (!m_pxProjectileData->GetCollisionProxy()) {
                eProxy = Asura_Physics_MovementQuery::ASURA_PMQCP_OBB;
            }
        }
        Asura_AVector3 xASectionStart(xSectionStart.x, xSectionStart.y, xSectionStart.z);
        Asura_AVector3 xASectionEnd(xSectionEnd.x, xSectionEnd.y, xSectionEnd.z);
        Asura_AVector3 xASectionDisplacment = xASectionEnd - xASectionStart;
        unsigned short usFlagsToIgnore = 516;
        Asura_Physics_MovementQuery xInput(xASectionStart, xASectionDisplacment, xSphere, eProxy, usFlagsToIgnore, true, false, false, false, true, false, 0xFFFFFFFFu, 0xFFFFFFFFu);
        Asura_Physics_MovementQuery_Results xOutput(xInput);
        if (xOutput.GetLastCollisionNormal().Magnitude() > 0.0001f) {
            Asura_Vector_3 xColEnd(xSectionEnd);
            const float fDist = (xColEnd - xStart).Magnitude();
            Asura_Vector_3 xNormal(xOutput.GetLastCollisionNormal());
            float fSpeed = (xSectionEnd - xSectionStart).Magnitude() / fStep;



































            ASURA_ASSERT(fSpeed > 0.f, "SJL - zero sized section is not expected.");
            float fElasticity = 0.0f;
            if (m_pxProjectileData != NULL && fDist > 0.0f) {
                fElasticity = m_pxProjectileData->GetElasticity();
            }
            Asura_Vector_3 xIncident = xSectionEnd - xSectionStart;
            xIncident.Normalise();
            xIncident *= fSpeed;
            Asura_Vector_3 xReflection = xIncident - xNormal * (xIncident * xNormal) * (1.0f + fElasticity);
            xStart = xColEnd;
            xPowerVector = xReflection;
            fEndTime -= fTime;
            fTime = -fStep;
            ++uContacts;
            xDrawnSectionEnd = xColEnd;
        }
        unsigned int uNumPoints = m_pxSpline->GetNumberOfPoints();
        if (uNumPoints == 0u) {
            Asura_Vector_3 axVectors[2] = { xDrawnSectionStart, xDrawnSectionEnd };
            m_pxSpline->SetPointPositions(2u, axVectors);
        } else if (uNumPoints + 2 <= m_uMaxPositions) {
            m_pxSpline->AddPoint(uNumPoints - 2, xDrawnSectionEnd);
        }
    }
    if (m_axPositions != NULL) {
        delete[] m_axPositions;
        m_axPositions = NULL;
    }

































    m_axPositions = new Asura_Vector_3[m_uMaxPositions];
    float fSplineLength = m_pxSpline->GetTotalLength();
    float fSegmentLength = fSplineLength / m_uMaxPositions;
    for (unsigned int uIndex = 0u; uIndex < m_uMaxPositions; ++uIndex) {
        m_pxSpline->GetPositionFromDistance(fSegmentLength * uIndex, m_axPositions[uIndex]);
    }
    m_uNumPositions = m_uMaxPositions;
}





// match: 0x016BCA00
// Sniper2_Projectile_Arc::SetLaunchParameters
void Sniper2_Projectile_Arc::SetLaunchParameters(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xVelocity)
{
    m_xPosition = xPosition;
    m_xOrientation = xOrientation;
    m_xVelocity = xVelocity;
}
// match: 0x016BCA80
// Sniper2_Projectile_Arc::GetArcPosAtTime
Asura_Vector_3 Sniper2_Projectile_Arc::GetArcPosAtTime(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xStartVel, float t)
{
    float fGravity = fASURA_PHYSICS_GRAVITY;
    if (m_pxProjectileData != NULL) {
        fGravity = m_pxProjectileData->GetGravityScale() * fGravity;
    }
    return xStart + xStartVel * t + Asura_Vector_3(0.0f, fGravity, 0.0f) * t * t * 0.5f;
}
