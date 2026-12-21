#include "Inventory/Items/Sniper2_InventoryItem_TripMine.h"
#include "Entity/PhysicalObject/Trap/Sniper2_Trap_Messages.h"
#include "Entity/PhysicalObject/Asura_PhysicalObject_AttachmentManager.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Animation_BoneDataModifier.h"
#include "Rendering/Asura_Colour.h"
#include "Core/Asura_Maths.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Message.h"
#include "Rewards/Sniper2_Rewards_System.h"
#include "Entity/Triggers/Asura_ServerEntity_ActionTrigger.h"
#include "Core/Sniper2_PlayerStats.h"
#include "Shakes/Asura_Shake_System.h"
#include "Inventory/Sniper2_Inventory_System.h"

// data: 0x01A38C74
static float dbg_fTripMineAnimDefaultTweenIn = 0.3f;
// data: 0x01A38C78
static float dbg_fTripMineAnimDefaultTweenOut = 0.2f;
// data: 0x01A38C7C
static float dbg_fTripMineAnimHoldTweenIn = 0.1f;
// data: 0x01A38C80
static float dbg_fTripMineAnimHoldTweenOut = 0.2f;
// data: 0x01A38C84
static float dbg_fPlacementCFXLOSDistance = 0.5f;
// data: 0x01A38C88
static float dbg_fRemotePlacementVerticalOffset = 0.25f;

// data: 0x01E67258
Sniper2_InventoryItem_TripMine *Sniper2_InventoryItem_TripMine::s_pxCurrentAlbedoModifierMine = NULL;
































// match: 0x016BF020
Sniper2_InventoryItem_TripMine::Sniper2_InventoryItem_TripMine(Sniper2_Inventory_Group &xParentGroup, const unsigned int uBlueprintHash) : Sniper2_InventoryItem_Trap(xParentGroup, uBlueprintHash), m_xMinePosition(Asura_Maths::ZeroVector3), m_xMineOrientation(Asura_Maths::IdentityQuat), m_pxMine(NULL), m_pxGhostWire(NULL), m_pxWireEndModifier(NULL), m_pxGhostSpike(NULL), m_uSecondAttachmentHash(0u), m_bSecondItemAttached(false), m_fMinSetDistance(0.0f), m_fMaxSetDistance(10.0f), m_fAutoCancelProportionalRange(1.05f), m_fAutoCancelTime(2.0f), m_fAutoCancelTimer(0.0f)
{
    SetStateAsValid(Sniper2_Inventory_Item::BEGIN_USING);
    SetStateAsValid(Sniper2_Inventory_Item::USING);
    SetStateAsValid(Sniper2_Inventory_Item::END_USING);
}
// match: 0x016BF350
Sniper2_InventoryItem_TripMine::~Sniper2_InventoryItem_TripMine()
{
    if (s_pxCurrentAlbedoModifierMine == this) {

        s_pxCurrentAlbedoModifierMine = NULL;
    }
    delete m_pxGhostSpike;
    delete m_pxWireEndModifier;
    delete m_pxGhostWire;
    delete m_pxMine;
}
// match: 0x016BF570
// stop: incomplete: state transition handling (actor attachment, aim direction, temporary mine lifecycle) not yet reconstructed
void Sniper2_InventoryItem_TripMine::OnStateChange(const unsigned int uOldState, const unsigned int uNewState)
{
}





























































































































































































// match: 0x016BFC00
// stop: incomplete: per-state actor animation selection and tweening not yet reconstructed
void Sniper2_InventoryItem_TripMine::PlayAnimation(const unsigned int uState)
{
}

















































// match: 0x016BFF10
float Sniper2_InventoryItem_TripMine::GetTimeProportionForHUD() const
{

    if (IsUsing(true)) {

        if (!CanUse()) {



            return 4.0f;
        }
    }

    return 0.0f;
}
// match: 0x016BFFA0
// stop: incomplete: placement and auto-cancel checks not yet reconstructed
bool Sniper2_InventoryItem_TripMine::CanUse() const
{
    return false;
}




































// match: 0x016C02D0
void Sniper2_InventoryItem_TripMine::GetWireEndPosition(Asura_Vector_3 &xPosition) const
{
    xPosition = m_xMinePosition;

    if (m_pxGhostSpike != NULL) {

        if (!m_pxGhostSpike->GetMarkerLocationFromHash(0x37B085, &xPosition, NULL, true, -1)) {

            xPosition = m_pxGhostSpike->GetPosition();
        }
    }
}
// match: 0x016C0390
// stop: incomplete: ghost mine/wire/spike rendering not yet reconstructed
void Sniper2_InventoryItem_TripMine::RenderWithEntity()
{
}







































// match: 0x016C06D0
void Sniper2_InventoryItem_TripMine::ExpandEntityRenderAABB(Asura_Bounding_Box &xAABB) const
{


    if (m_pxMine != NULL) {
        Asura_Bounding_Box xTempBox;

        m_pxMine->GetCoarseBoundingBox(xTempBox);
        xAABB.Set(xTempBox);
    }
}
// match: 0x016C0790
Sniper2_ActorStance Sniper2_InventoryItem_TripMine::GetForcedActorStance() const
{
    if (IsUsing(false)) {


        return SNIPER2_CROUCH;
    }

    return Sniper2_Inventory_Item::GetForcedActorStance();
}
// match: 0x016C0800
Sniper2_MovementSpeed Sniper2_InventoryItem_TripMine::GetMovementSpeedLimit() const
{
    if (IsUsing(true)) {


        return SNIPER2_MOVESPEED_SLOW;

    } else if (IsUsing(false)) {


        return SNIPER2_MOVESPEED_BEGIN;
    }

    return SNIPER2_MOVESPEED_FAST;
}
// match: 0x016C0890
// stop: incomplete: blueprint parameter reads and ghost mesh setup not yet reconstructed
void Sniper2_InventoryItem_TripMine::InitialiseFromBlueprint()
{
}















// match: 0x016C0A50
// stop: incomplete: client-side placement update (auto-cancel timer, wire endpoints) not yet reconstructed
void Sniper2_InventoryItem_TripMine::UpdateClientState()
{
}



































































































































































































// match: 0x016C1400
// stop: incomplete: server-side placement update not yet reconstructed
void Sniper2_InventoryItem_TripMine::UpdateServerState()
{
}


































// match: 0x016C1540
void Sniper2_InventoryItem_TripMine::AttachSecondItem(unsigned int uBPHash, Asura_PhysicalObject_AttachmentManager &xAttachmentManager)
{
    const Asura_Blueprint *pxAttachBP = Asura_Blueprint_System::GetBlueprintByHashID(uBPHash, m_uSecondAttachmentHash);
    if (pxAttachBP != NULL) {

        xAttachmentManager.AddAttachment(pxAttachBP, 0u, 0u, 0u);
        xAttachmentManager.ChangeAttachmentState(m_uSecondAttachmentHash, Asura_ContainerState::GetOnStateHash(), 0u);
    }
}

// match: 0x016C1600
void Sniper2_InventoryItem_TripMine::SwapSecondItemHand(unsigned int uBPHash, Asura_PhysicalObject_AttachmentManager &xAttachmentManager)
{
    const Asura_Blueprint *pxAttachBP = Asura_Blueprint_System::GetBlueprintByHashID(uBPHash, m_uSecondAttachmentHash);
    if (pxAttachBP != NULL) {


        const unsigned int uMarker = pxAttachBP->GetParameterAsHash(0x835F87DA, 0u);
        if (uMarker != 0u) {

            xAttachmentManager.MoveAttachment(m_uSecondAttachmentHash, uMarker, 0u);
        }
    }
}
// match: 0x016C16B0
void Sniper2_InventoryItem_TripMine::DetachSecondItem(Asura_PhysicalObject_AttachmentManager &xAttachmentManager)
{
    xAttachmentManager.DestroyAttachment(m_uSecondAttachmentHash);
}
// match: 0x016C1710
void Sniper2_InventoryItem_TripMine::CreateTripMine()
{

    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_INVENTORY_CREATE_TRAP, sizeof(Sniper2_Message_CreateTripMine), 0, NULL);
    if (pxMessage != NULL) {

        Sniper2_Message_CreateTripMine *pxData = static_cast<Sniper2_Message_CreateTripMine *>(pxMessage->GetData());

        pxData->SetPosition(m_xMinePosition);
        pxData->SetOrientation(m_xMineOrientation);
        pxData->SetTrapHash(GetItemBlueprintHash());
        pxData->SetWireEndPosition(m_xTargetPos);
        pxData->SetWireEndOrientation(m_xTargetOri);

        pxMessage->SetToGuid(GetParentSystem().GetOwnerGuid());
        pxMessage->SetFromGuid(GetParentSystem().GetOwnerGuid());
        pxMessage->UseGuaranteedDelivery();
        Asura_Network::Send(pxMessage, true, true);
    }

    DecreaseQuantity(1u);

    if (GetParentSystem().IsPlayer()) {

        Sniper2_Rewards_System::HandleEvent(0x1D110663, GetWeaponType());
        Asura_ServerEntity_ActionTrigger::TriggerAction(0x5A1291C1);
    }


    Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_TRIPMINESSET, 1u);

    Asura_Shake_System::StartShake(0xAB3ABBE4, GetParentSystem().GetOwnerGuid());
}


// match: 0x016C19B0
// stop: incomplete: temporary ghost mine creation (anim sequences, wire modifier) not yet reconstructed
void Sniper2_InventoryItem_TripMine::CreateTemporaryMine()
{
}






























































































































// match: 0x016C24C0
// stop: incomplete: temporary ghost mine teardown not yet reconstructed
void Sniper2_InventoryItem_TripMine::DestroyTemporaryMine()
{
}

















// data: 0x01E67270
static Asura_RGBA xALBEDO_MODIFIER_CANPLACE(0.4f, 1.0f, 0.4f, 1.0f);
// data: 0x01E67280
static Asura_RGBA xALBEDO_MODIFIER_CANNOTPLACE(1.0f, 0.4f, 0.4f, 1.0f);
// match: 0x016C2700
void Sniper2_InventoryItem_TripMine::SetAlbedoModifier(const Asura_Animation *const pxAnim, const unsigned int uContext, Asura_RGBA &xColour)
{
    if (pxAnim != NULL && s_pxCurrentAlbedoModifierMine != NULL) {


        if (pxAnim == s_pxCurrentAlbedoModifierMine->m_pxGhostWire || pxAnim == s_pxCurrentAlbedoModifierMine->m_pxGhostSpike) {

            if (s_pxCurrentAlbedoModifierMine->CanUse()) {

                xColour = xALBEDO_MODIFIER_CANPLACE;

            } else {

                xColour = xALBEDO_MODIFIER_CANNOTPLACE;
            }
        }
    }
}

// match: 0x016C27D0
Sniper2_TripWire_BoneDataModifier::Sniper2_TripWire_BoneDataModifier(Asura_Animation *pxWire) : Asura_Animation_BoneDataModifier(pxWire, 4096u, 4096u)
{
}



// match: 0x016C2850
void Sniper2_TripWire_BoneDataModifier::UpdateBoneData(const int iFirstBone, const int iLastBone)
{
    if (m_pxAnimation != NULL) {

        if (iFirstBone <= 2 && iLastBone >= 2) {

            Asura_Vector_3 xTargetPos;
            GetWireEndPosition(xTargetPos);


            xTargetPos -= m_pxAnimation->GetPosition();
            xTargetPos = m_pxAnimation->GetOrientation().ApplyTranspose(xTargetPos);
            m_pxAnimation->GetTweenStore()->GetBoneData(2u).SetPosition(xTargetPos);
        }
    }
}




// match: 0x016C29A0
Sniper2_TripWire_BoneDataModifier_Inventory::Sniper2_TripWire_BoneDataModifier_Inventory(Asura_Animation *pxWire, const Sniper2_InventoryItem_TripMine &xOwner) : Sniper2_TripWire_BoneDataModifier(pxWire), m_xOwner(xOwner)
{
}
// match: 0x016C2AE0
void Sniper2_TripWire_BoneDataModifier_Inventory::GetWireEndPosition(Asura_Vector_3 &xPosition) const
{
    m_xOwner.GetWireEndPosition(xPosition);
}
