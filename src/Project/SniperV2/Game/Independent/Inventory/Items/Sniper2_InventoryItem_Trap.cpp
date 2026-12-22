#include "Inventory/Items/Sniper2_InventoryItem_Trap.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Asura_Timers.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/PhysicalObject/Asura_PhysicalObject_AttachmentManager.h"
#include "Entity/Triggers/Asura_ServerEntity_ActionTrigger.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Shakes/Asura_Shake_System.h"
#include "Actor/Sniper2_Actor_AnimationHandler.h"
#include "Actor/Sniper2_Actor_MoveTestsHandler.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "Core/Sniper2_PlayerStats.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Trap/Sniper2_ServerEntity_Trap.h"
#include "Entity/PhysicalObject/Trap/Sniper2_ServerEntity_TripMine.h"
#include "Entity/PhysicalObject/Trap/Sniper2_Trap_Messages.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Rewards/Sniper2_Rewards_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"















// data: 0x01A38BE8
static float dbg_fOverLoadTimeout = 3.0f;
// data: 0x01A38BEC
static float dbg_fPlacingAnimDefaultTweenIn = 0.3f;
// data: 0x01A38BF0
static float dbg_fPlacingAnimDefaultTweenOut = 0.2f;
// data: 0x01A38BF4
static float dbg_fPlacingAnimBeginUsingTweenIn = 0.3f;
// data: 0x01A38BF8
static float dbg_fPlacingAnimEndUsingTweenOut = 0.2f;










// match: 0x016BD210
Sniper2_InventoryItem_Trap::Sniper2_InventoryItem_Trap(Sniper2_Inventory_Group &xParentGroup, const unsigned int uBlueprintHash) : Sniper2_Inventory_Item(SNIPER2_INVENTORYITEMTYPE_TRAP, xParentGroup, uBlueprintHash), m_fMaxWireWidth(0.0f), m_fPlacingDistance(0.0f), m_xTargetPos(Asura_Maths::ZeroVector3), m_xTargetOri(Asura_Maths::IdentityQuat), m_uCanPlaceTestFrameStamp(0), m_bCanPlaceAtTargetPos(false), m_uUsingStatusFlags(0), m_uPlacingAACAHash(0)
{

    SetStateAsValid(Sniper2_Inventory_Item::USING);
}
// match: 0x016BD500
Sniper2_InventoryItem_Trap::~Sniper2_InventoryItem_Trap()
{
}
// match: 0x016BD560
float Sniper2_InventoryItem_Trap::GetTimeProportionForHUD() const
{
    return 0.0f;
}
// match: 0x016BD5A0
void Sniper2_InventoryItem_Trap::OnStateChange(const unsigned int uOldState, const unsigned int uNewState)
{

    PARENT::OnStateChange(uOldState, uNewState);

    switch (uOldState) {
    case Sniper2_Inventory_Item::USING:


        if (GetParentSystem().IsClientSide()) {

            Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();
            if (pxActor) {

                if (GetCurrentTransitionType() == TT_ABORTPLACEMENT) {



                    if (IsAnimPlaying()) {


                        Sniper2_Actor_AnimationHandler *pxAnimHandler = pxActor ? pxActor->GetAnimationHandler() : NULL;
                        Asura_Animation *pxAnimation = pxAnimHandler ? pxAnimHandler->GetAnimation() : NULL;

                        Asura_AnimationController_Animation *pxAACA = pxAnimation ? pxAnimation->GetControllerAnimationFromHash(m_uPlacingAACAHash) : NULL;

                        if (pxAACA) {

                            pxAACA->SetParametricTargetTime(pxAACA->GetParametricTimer());

                            Asura_AnimationBlend_Tween *pxTween = static_cast<Asura_AnimationBlend_Tween *>(pxAACA->GetBlendToPreviousController());
                            if (pxTween) {

                                pxTween->ChangeTweenDuration(0.1f, 0.3f);
                            }
                        }
                    }
                }



                pxActor->SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_ITEM, Sniper2_ClientEntity_Actor::AIM_DIRECTION_NOT_USED);


                if (m_bWeaponStowed) {

                    pxActor->DrawWeaponFromMarkerPoint(false);
                    m_bWeaponStowed = false;
                }


                if (m_bItemAttached) {

                    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = pxActor->GetAttachmentManager();
                    if (pxAttachmentManager) {

                        DetachItem(*pxAttachmentManager);
                    }

                    if (GetParentSystem().IsMaster() && GetCurrentTransitionType() != TT_ABORTPLACEMENT) {

                        CreateTrap();
                    }

                    m_bItemAttached = false;
                }
            }
        }

        if (GetParentSystem().IsServerSide() && GetCurrentTransitionType() != TT_ABORTPLACEMENT) {

            DecreaseQuantity(1);
        }
        break;
    default:
        break;
    }





    switch (uNewState) {
    case Sniper2_Inventory_Item::USING:


        if (GetParentSystem().IsClientSide()) {

            m_uUsingStatusFlags = 0;


            Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();
            if (pxActor) {


                pxActor->SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_ITEM, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

                pxActor->TeleportWeaponToStorageMarkerPoint(false);

                m_bWeaponStowed = true;
            }

            PlayAnimation(uNewState);

            Sniper2_Actor_AnimationHandler *pxAnimHandler = pxActor ? pxActor->GetAnimationHandler() : NULL;
            Asura_Animation *pxAnimation = pxAnimHandler ? pxAnimHandler->GetAnimation() : NULL;

            Asura_AnimationController_Animation *pxAACA = pxAnimation ? pxAnimation->GetControllerAnimationFromHash(m_uPlacingAACAHash) : NULL;

            if (pxAACA) {

                float fTime;
                if (!pxAACA->GetPositionOfFlagStart(0x1000000, fTime)) {


                    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = pxActor->GetAttachmentManager();
                    if (pxAttachmentManager) {

                        AttachItem(0x843A3731, *pxAttachmentManager);
                        m_bItemAttached = true;
                    }
                }
            }
        }
        break;
    default:
        break;
    }





}
// match: 0x016BDB70
bool Sniper2_InventoryItem_Trap::IsAnimPlaying() const
{
    Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();

    const Sniper2_Actor_AnimationHandler *pxAnimHandler = pxActor ? pxActor->GetAnimationHandler() : NULL;
    const Asura_Animation *pxAnimation = pxAnimHandler ? pxAnimHandler->GetAnimation() : NULL;
    const Asura_AnimationController_Animation *pxAACA = pxAnimation ? pxAnimation->GetControllerAnimationFromHash(m_uPlacingAACAHash) : NULL;
    if (pxAACA && !pxAACA->IsFinished()) {

        return true;
    }

    return false;
}





// match: 0x016BDCC0
void Sniper2_InventoryItem_Trap::PlayAnimation(const unsigned int uState)
{
    Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();
    Sniper2_Actor_AnimationHandler *pxAnimHandler = pxActor ? pxActor->GetAnimationHandler() : NULL;

    if (pxAnimHandler) {

        const Asura_Blueprint *pxItemBP = GetBlueprint();
        if (pxItemBP) {

            unsigned int uActorAnim = 0;

            unsigned int uFlags = 13;
            unsigned int uPriority = 12800;
            float fTweenInTime = dbg_fPlacingAnimDefaultTweenIn;
            float fTweenOutTime = dbg_fPlacingAnimDefaultTweenOut;

            Asura_Value xValue;
            unsigned int uParamHash = 0x3F888632;

            if (pxActor->GetBlueprintValueForCurrentMovementState(pxItemBP, uParamHash, xValue, true)) {

                uActorAnim = xValue.GetHashIDValue();
                if (uActorAnim != 0) {


                    Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_Tween(fTweenInTime, fTweenOutTime, false);
                    m_uPlacingAACAHash = pxAnimHandler->PlayAnimation(uFlags, uPriority, uActorAnim, pxBlend, NULL, 0.0f);
                }
            }
        }
    }
}
// match: 0x016BDF40
bool Sniper2_InventoryItem_Trap::CanUse() const
{
    if (!PARENT::CanUse()) {

        return false;
    }

    Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();

    if (pxActor == NULL) {

        return false;
    }


    bool bCanPlaceTrap = !pxActor->IsInCover(false) && (!pxActor->IsMoveInProgress() || pxActor->DoesMoveAllowWeaponUsage()) && !pxActor->IsProned() && IsIdling(true) && !IsEmpty();
    if (bCanPlaceTrap) {

        return CanPlaceTrap();

    } else {

        return false;
    }
}
// match: 0x016BE0E0
bool Sniper2_InventoryItem_Trap::GetCanUseIdling(const bool bInstant, const unsigned int uTransitionType) const
{

    if (uTransitionType == 1) {

        return false;
    }

    return true;
}
// match: 0x016BE130
void Sniper2_InventoryItem_Trap::CreateTrap()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(32875, sizeof(Sniper2_Message_CreateTrap), 0, NULL);
    if (pxMessage != NULL) {

        Sniper2_Message_CreateTrap *pxData = static_cast<Sniper2_Message_CreateTrap *>(pxMessage->GetData());

        pxData->SetPosition(m_xTargetPos);
        pxData->SetOrientation(m_xTargetOri);
        pxData->SetTrapHash(GetItemBlueprintHash());

        pxMessage->SetToGuid(GetParentSystem().GetOwnerGuid());
        pxMessage->SetFromGuid(GetParentSystem().GetOwnerGuid());
        pxMessage->UseGuaranteedDelivery();
        Asura_Network::Send(pxMessage, true, true);
    }

    if (GetParentSystem().IsPlayer()) {

        Sniper2_Rewards_System::HandleEvent(0x1D110663, GetWeaponType());
        if (GetWeaponType() == SNIPER2_WT_MINE) {

            Asura_ServerEntity_ActionTrigger::TriggerAction(0xFD66961B);
        }
    }

    DecreaseQuantity(1);


    if (m_eTrapType == SNIPER2_LANDMINE) {

        Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_LANDMINESSET, 1);
    }
    if (m_eTrapType == SNIPER2_TNT) {

        Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_TNTPLACED, 1);
    }

    Asura_Shake_System::StartShake(0xAB3ABBE4, GetParentSystem().GetOwnerGuid());
}
// match: 0x016BE420
void Sniper2_InventoryItem_Trap::UpdateClientState()
{
    Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();

    if (GetParentSystem().IsMaster() && GetParentSystem().InfiniteAmmo() && IsEmpty()) {

        SetCurrentQuantity(GetMaxQuantity());
    }


    switch (GetCurrentState()) {



    case Sniper2_Inventory_Item::INACTIVE: {

        break;
    }


    case Sniper2_Inventory_Item::IDLING: {

        break;
    }
    case Sniper2_Inventory_Item::USING: {

        if (pxActor && IsAnimPlaying()) {

            Sniper2_Actor_AnimationHandler *pxAnimHandler = pxActor->GetAnimationHandler();
            Asura_Animation *pxAnimation = pxAnimHandler ? pxAnimHandler->GetAnimation() : NULL;

            Asura_AnimationController_Animation *pxAACA = pxAnimation ? pxAnimation->GetControllerAnimationFromHash(m_uPlacingAACAHash) : NULL;

            if (pxAACA) {


                if (!m_bItemAttached && (pxAACA->GetFlagsForLastFrame() & 0x1000000)) {


                    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = pxActor->GetAttachmentManager();
                    if (pxAttachmentManager) {

                        AttachItem(0x843A3731, *pxAttachmentManager);
                        m_bItemAttached = true;
                    }
                }


                if (m_bItemAttached && (pxAACA->GetFlagsForLastFrame() & 0x8000000)) {


                    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = pxActor->GetAttachmentManager();
                    if (pxAttachmentManager) {

                        DetachItem(*pxAttachmentManager);
                    }

                    if (GetParentSystem().IsMaster()) {

                        CreateTrap();
                    }

                    m_bItemAttached = false;
                }


                if (m_bWeaponStowed && (pxAACA->GetFlagsForLastFrame() & 0x100)) {

                    pxActor->DrawWeaponFromMarkerPoint(false);
                    m_bWeaponStowed = false;
                }
            }

            if (GetParentSystem().IsMaster() && m_eTrapType != SNIPER2_TRIPWIRE) {


                Sniper2_Actor_MoveTestsHandler *pxMoveTest = pxActor->GetMoveTestsHandler();
                float fDepth = 0.0f;


                if (pxMoveTest && !pxMoveTest->CanPlaceTrap(m_xTargetPos, m_xTargetOri, m_eTrapType, m_fMaxWireWidth, fDepth, m_fPlacingDistance)) {


                    RequestIdling(false, TT_ABORTPLACEMENT);
                }
            }

        } else {

            RequestIdling(false, 0);
        }

        break;
    }
    default: {

        ASURA_ASSERT(false, "Unexpected state found when updating client-state of Health.");
        break;
    }
    }
}
// match: 0x016BE960
void Sniper2_InventoryItem_Trap::UpdateServerState()
{

    switch (GetCurrentState()) {

    case Sniper2_Inventory_Item::INACTIVE:
    case Sniper2_Inventory_Item::IDLING: {



        break;
    }
    case Sniper2_Inventory_Item::USING: {


        break;
    }
    default: {

        ASURA_ASSERT(false, "Unexpected state found when updating server-state of Health.");
        break;
    }
    }
}
// match: 0x016BEA40
bool Sniper2_InventoryItem_Trap::CanPlaceTrap() const
{
    Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();
    if (pxActor) {

        unsigned int uFrame = Asura_Timers::GetFrameNumber();
        if (uFrame != m_uCanPlaceTestFrameStamp) {

            Sniper2_Actor_MoveTestsHandler *pxMoveTest = pxActor->GetMoveTestsHandler();
            float fDepth = 0.0f;


            m_bCanPlaceAtTargetPos = pxMoveTest && pxMoveTest->CanPlaceTrap(m_xTargetPos, m_xTargetOri, m_eTrapType, m_fMaxWireWidth, fDepth, m_fPlacingDistance);

            m_uCanPlaceTestFrameStamp = uFrame;
        }
    }

    return m_bCanPlaceAtTargetPos;
}
// match: 0x016BEBC0
bool Sniper2_InventoryItem_Trap::GetCanUseUsageType(const unsigned int uUsageType, const unsigned int uTransitionType) const
{

    const Sniper2_Inventory_System &xParentSystem = GetParentSystem();

    const Sniper2_Inventory_Item *pxCurrentWeapon = xParentSystem.GetCurrentItem(0xD0CDC21C);
    if (pxCurrentWeapon != NULL && !pxCurrentWeapon->IsIdling(true)) {

        return false;
    }

    return PARENT::GetCanUseUsageType(uUsageType, uTransitionType);
}

// match: 0x016BEC60
void Sniper2_InventoryItem_Trap::InitialiseFromBlueprint()
{
    PARENT::InitialiseFromBlueprint();

    const Asura_Blueprint *pxBlueprint = GetBlueprint();
    if (pxBlueprint != NULL) {

        m_fPlacingTime = pxBlueprint->GetParameterAsFloat(0x11180D1, 4.0f);
        m_eTrapType = static_cast<TrapType>(pxBlueprint->GetParameterAsInt(0x8060C0E6, 0));
        m_fMaxWireWidth = pxBlueprint->GetParameterAsFloat(0x3F5B2EE7, 2.0f);
        m_fPlacingDistance = pxBlueprint->GetParameterAsFloat(0xF9FF2197, 0.5f);
        m_uAttachmentHash = pxBlueprint->GetParameterAsHash(0x8AF75923, 0);

    } else {

        ASURA_ASSERTF(false, "Sniper2_InventoryItem_Trap::InitialiseFromBlueprint - cannot find blueprint %u to initialise from.", GetItemBlueprintHash());
    }
}


// match: 0x016BEE10
Sniper2_ServerEntity_Trap *Sniper2_InventoryItem_Trap::CreateTrapFromMessage(const Sniper2_Message_CreateTrap *pxData, unsigned int uOwnerGuid)
{
    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x2D6282F8, pxData->GetTrapHash());
    if (pxBlueprint != NULL) {




        TrapType eType = static_cast<TrapType>(pxBlueprint->GetParameterAsInt(0x8060C0E6, 0));
        Sniper2_ServerEntity_Trap *pxServer;

        if (eType == SNIPER2_TRIPWIRE) {

            pxServer = new Sniper2_ServerEntity_TripMine(
                Asura_Entity_System::GetCreatedByGameGuid(), uOwnerGuid, 32789);

        } else {

            pxServer = new Sniper2_ServerEntity_Trap(
                32781, Asura_Entity_System::GetCreatedByGameGuid(),
                uOwnerGuid);
        }

        pxServer->SetBlueprintHashes(0x2D6282F8, pxData->GetTrapHash());
        pxServer->HandleCreateMessage(*pxData);
        return pxServer;
    }

    return NULL;
}
