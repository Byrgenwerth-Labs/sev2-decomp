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
#include "Animation/Asura_AnimationController_Animation.h"
#include "Rendering/Asura_Colour.h"
#include "Core/Asura_Maths.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Message.h"
#include "Rewards/Sniper2_Rewards_System.h"
#include "Entity/Triggers/Asura_ServerEntity_ActionTrigger.h"
#include "Core/Sniper2_PlayerStats.h"
#include "Shakes/Asura_Shake_System.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Core/Sniper2_LOS.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "SpecialFX/Sniper2_CollisionFX_System.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Asura_Timers.h"
#include "Actor/Sniper2_Actor_MoveTestsHandler.h"
#include "Actor/Sniper2_Actor_AnimationHandler.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "Animation/Asura_AnimationBlend.h"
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
void Sniper2_InventoryItem_TripMine::OnStateChange(const unsigned int uOldState, const unsigned int uNewState)
{


    Sniper2_Inventory_Item::OnStateChange(uOldState, uNewState);

    switch (uOldState) {
    case Sniper2_Inventory_Item::END_USING: {


        if (GetParentSystem().IsClientSide()) {

            Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();
            if (pxActor != NULL) {



                pxActor->SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_ITEM, Sniper2_ClientEntity_Actor::AIM_DIRECTION_NOT_USED);


                if (m_bWeaponStowed) {

                    pxActor->DrawWeaponFromMarkerPoint(false);
                    m_bWeaponStowed = false;
                }


                if (m_bSecondItemAttached) {

                    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = pxActor->GetAttachmentManager();
                    if (pxAttachmentManager != NULL) {

                        DetachSecondItem(*pxAttachmentManager);
                    }

                    if (GetParentSystem().IsMaster()) {

                        CreateTripMine();
                    }
                    DestroyTemporaryMine();

                    m_bSecondItemAttached = false;
                }
            }
        }
    }
    break;






    }
    switch (uNewState) {
    case Sniper2_Inventory_Item::BEGIN_USING: {


        if (GetParentSystem().IsClientSide()) {

            m_uUsingStatusFlags = 0;


            Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();
            if (pxActor != NULL) {


                pxActor->SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_ITEM, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

                pxActor->TeleportWeaponToStorageMarkerPoint(false);

                m_bWeaponStowed = true;
            }

            PlayAnimation(uNewState);
        }
        break;
    }
    case Sniper2_Inventory_Item::USING: {


        if (GetCurrentTransitionType() != Sniper2_Inventory_Item::TT_ABORT) {

            if (GetParentSystem().IsClientSide()) {

                Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();
                if (pxActor != NULL) {



                    pxActor->SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_ITEM, Sniper2_ClientEntity_Actor::AIM_DIRECTION_NOT_USED);

                    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = pxActor->GetAttachmentManager();
                    if (pxAttachmentManager != NULL) {


                        if (m_bItemAttached) {

                            DetachItem(*pxAttachmentManager);

                            CreateTemporaryMine();

                            m_bItemAttached = false;
                        }

                        if (m_bSecondItemAttached) {


                            SwapSecondItemHand(0x843A3731, *pxAttachmentManager);
                        }
                    }
                }

                PlayAnimation(uNewState);
            }
        }
        break;
    }
    case Sniper2_Inventory_Item::END_USING: {


        if (GetParentSystem().IsClientSide()) {

            Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();
            if (GetCurrentTransitionType() == Sniper2_Inventory_Item::TT_ABORT) {

                DestroyTemporaryMine();


                if (IsAnimPlaying()) {


                    Sniper2_Actor_AnimationHandler *pxAnimHandler = pxActor ? pxActor->GetAnimationHandler() : NULL;
                    Asura_Animation *pxAnimation = pxAnimHandler ? pxAnimHandler->GetAnimation() : NULL;

                    Asura_AnimationController_Animation *pxAACA = pxAnimation ? pxAnimation->GetControllerAnimationFromHash(m_uPlacingAACAHash) : NULL;

                    if (pxAACA != NULL) {

                        pxAACA->SetParametricTargetTime(pxAACA->GetParametricTimer());

                        Asura_AnimationBlend_Tween *pxTween = static_cast<Asura_AnimationBlend_Tween *>(pxAACA->GetBlendToPreviousController());
                        if (pxTween != NULL) {

                            pxTween->ChangeTweenDuration(0.1f, 0.3f);
                        }
                    }
                }


                if ((m_bItemAttached || m_bSecondItemAttached) && pxActor != NULL) {

                    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = pxActor->GetAttachmentManager();
                    if (pxAttachmentManager != NULL) {

                        if (m_bItemAttached) {

                            DetachItem(*pxAttachmentManager);
                            m_bItemAttached = false;
                        }
                        if (m_bSecondItemAttached) {

                            DetachSecondItem(*pxAttachmentManager);
                            m_bSecondItemAttached = false;
                        }
                    }
                }
            }
            else
            {
                if (pxActor != NULL) {


                    pxActor->SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_ITEM, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);
                }

                PlayAnimation(uNewState);
            }
        }
    }
    break;
    }







}



// match: 0x016BFC00
// Sniper2_InventoryItem_TripMine::PlayAnimation
void Sniper2_InventoryItem_TripMine::PlayAnimation(const unsigned int uState)
{
    Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();
    Sniper2_Actor_AnimationHandler *pxAnimHandler = pxActor ? pxActor->GetAnimationHandler() : NULL;

    if (pxAnimHandler != NULL)
    {
        const Asura_Blueprint *pxItemBP = GetBlueprint();
        if (pxItemBP != NULL)
        {
            unsigned int uActorAnim = 0;

            unsigned int uFlags = 13;
            unsigned int uPriority = 12800;
            float fTweenInTime = dbg_fTripMineAnimDefaultTweenIn;
            float fTweenOutTime = dbg_fTripMineAnimDefaultTweenOut;

            Asura_Value xValue;
            unsigned int uParamHash = 0;

            switch (uState) {
            case Sniper2_Inventory_Item::BEGIN_USING:

                uParamHash = 0x3F888632;
                break;
            case Sniper2_Inventory_Item::USING:
                uParamHash = 0xE5E8C827;
                uFlags = uFlags | 0x10000;
                uPriority = 13056;
                fTweenInTime = dbg_fTripMineAnimHoldTweenIn;
                fTweenOutTime = dbg_fTripMineAnimHoldTweenOut;
                break;
            case Sniper2_Inventory_Item::END_USING:
                uParamHash = 0x87D15D66;
                break;
            default:
                break;
            }

            if (pxActor->GetBlueprintValueForCurrentMovementState(pxItemBP, uParamHash, xValue, true))
            {
                uActorAnim = xValue.GetHashIDValue();
                if (uActorAnim != 0)
                {

                    Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_Tween(fTweenInTime, fTweenOutTime, false);
                    m_uPlacingAACAHash = pxAnimHandler->PlayAnimation(uFlags, uPriority, uActorAnim, pxBlend, NULL, 0.0f);
                }
            }
        }
    }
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
bool Sniper2_InventoryItem_TripMine::CanUse() const
{
    if (IsUsing(true))
    {

        if (CanPlaceTrap())
        {

            Asura_Vector_3 xOffset = m_xTargetPos - m_xMinePosition;
            const float fMagSquared = xOffset.MagnitudeSquared();

            if (fMagSquared >= m_fMinSetDistance * m_fMinSetDistance && m_fMaxSetDistance * m_fMaxSetDistance >= fMagSquared)
            {

                Asura_Vector_3 xWirePos;
                if (m_pxMine == NULL || !m_pxMine->GetMarkerLocationFromHash(0x37B085, &xWirePos, NULL, true, -1))
                {
                    xWirePos = m_xMinePosition;
                }

                Asura_Vector_3 xDirection(xOffset);
                float fDistance = xDirection.Normalise();

                Asura_LOS_InputData xInput(xWirePos, xDirection, GetParentSystem().GetOwnerGuid(), fDistance, true, 2u);

                const Asura_LOS_OutputData *pxOutput = Sniper2_LOS::TestAgainstEverythingBarRagdolls(&xInput);
                if (!pxOutput->m_bHitEnvironment && pxOutput->m_uHitEntity == 0u)
                {
                    return true;
                }
            }
        }

        return false;
    }
    else
    {

        return PARENT::CanUse();
    }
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
void Sniper2_InventoryItem_TripMine::RenderWithEntity()
{
    if (m_pxMine != NULL)
    {
        m_pxMine->Update(-1.0f, true);
        m_pxMine->Render(0u, ~0u);
    }

    if (m_pxGhostSpike != NULL)
    {
        Asura_Matrix_3x3 xTargetOri;
        m_xTargetOri.ToMatrix(xTargetOri);
        m_pxGhostSpike->SetPositionAndOrientation(m_xTargetPos, xTargetOri);
        m_pxGhostSpike->Update(-1.0f, true);
        m_pxGhostSpike->Render(0u, ~0u);
    }

    if (m_pxGhostWire != NULL)
    {
        Asura_Vector_3 xWirePos;
        Asura_Matrix_3x3 xWireOri;
        if (m_pxMine == NULL || !m_pxMine->GetMarkerLocationFromHash(0x37B085, &xWirePos, &xWireOri, true, -1))
        {
            xWirePos = m_xMinePosition;
            m_xMineOrientation.ToMatrix(xWireOri);
        }
        Asura_Vector_3 xOffset;

        if (m_pxGhostSpike == NULL || !m_pxGhostSpike->GetMarkerLocationFromHash(0x37B085, &xOffset, NULL, true, -1))
        {
            xOffset = m_xTargetPos;
        }
        xOffset -= xWirePos;
        if (xOffset.MagnitudeSquared() >= 0.001f)
        {
            xOffset.Normalise();
            Asura_Maths::OrientationFromDirection(xWireOri, xOffset);
        }
        m_pxGhostWire->SetPositionAndOrientation(xWirePos, xWireOri);
        m_pxGhostWire->Update(-1.0f, true);
        m_pxGhostWire->Render(0u, ~0u);
    }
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
void Sniper2_InventoryItem_TripMine::InitialiseFromBlueprint()
{
    PARENT::InitialiseFromBlueprint();

    const Asura_Blueprint *pxBlueprint = GetBlueprint();
    if (pxBlueprint != NULL)
    {
        
        m_uSecondAttachmentHash = pxBlueprint->GetParameterAsHash(0x6ED62732, 0u);

        m_fMinSetDistance = pxBlueprint->GetParameterAsFloat(0xCC9B78CB, 0.0f);
        m_fMaxSetDistance = pxBlueprint->GetParameterAsFloat(0xBF819EDD, 10.0f);
        m_fAutoCancelProportionalRange = pxBlueprint->GetParameterAsFloat(0x9DF60A6A, 1.05f);
        m_fAutoCancelTime = pxBlueprint->GetParameterAsFloat(0x4F8668B2, 2.0f);
    }
    else
    {
        ASURA_ASSERTF(false, "Sniper2_InventoryItem_TripMine::InitialiseFromBlueprint - cannot find blueprint %u to initialise from.", GetItemBlueprintHash());
    }
}
// match: 0x016C0A50
void Sniper2_InventoryItem_TripMine::UpdateClientState()
{
    Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();

    if (GetParentSystem().IsMaster() && GetParentSystem().InfiniteAmmo() && IsEmpty())
    {
        SetCurrentQuantity(GetMaxQuantity());
    }


    if (pxActor != NULL && pxActor->IsIncapacitated() && IsUsing(false))
    {
        RequestIdling(false, 2u);
    }


    switch (GetCurrentState()) {
    case Sniper2_Inventory_Item::INACTIVE: {




        break;
    }
    case Sniper2_Inventory_Item::IDLING: {




        break;
    }
    case Sniper2_Inventory_Item::BEGIN_USING: {

        if (pxActor != NULL && IsAnimPlaying()) {
            Sniper2_Actor_AnimationHandler *pxAnimHandler; Asura_Animation *pxAnimation; Asura_AnimationController_Animation *pxAACA;
            pxAnimHandler = pxActor->GetAnimationHandler();
            pxAnimation = pxAnimHandler ? pxAnimHandler->GetAnimation() : NULL;

            pxAACA = pxAnimation ? pxAnimation->GetControllerAnimationFromHash(m_uPlacingAACAHash) : NULL;

            if (pxAACA != NULL)
            {
                if (pxAACA->GetFlagsForLastFrame() & 0x1000000)
                {

                    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = pxActor->GetAttachmentManager();
                    if (pxAttachmentManager != NULL)
                    {
                        if (!m_bSecondItemAttached)
                        {

                            AttachItem(0x843A3731, *pxAttachmentManager);
                            AttachSecondItem(0x843A3731, *pxAttachmentManager);


                            pxAnimation->SetRespectMaterialOverrides(false, true);
                            m_bItemAttached = true;
                            m_bSecondItemAttached = true;
                        }
                        else
                        {

                            SwapSecondItemHand(GetItemBlueprintHash(), *pxAttachmentManager);
                        }
                    }
                }


                if (m_bItemAttached && (pxAACA->GetFlagsForLastFrame() & 0x8000000))
                {

                    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = pxActor->GetAttachmentManager();
                    if (pxAttachmentManager != NULL)
                    {
                        DetachItem(*pxAttachmentManager);
                    }

                    CreateTemporaryMine();

                    m_bItemAttached = false;
                }
            }

            if (m_bItemAttached && GetParentSystem().IsMaster())
            {

                Sniper2_Actor_MoveTestsHandler *pxMoveTest = pxActor->GetMoveTestsHandler();
                float fDepth = 0.0f;


                if (pxMoveTest != NULL && !pxMoveTest->CanPlaceTrap(m_xTargetPos, m_xTargetOri, m_eTrapType, m_fMaxWireWidth, fDepth, m_fPlacingDistance))
                {

                    RequestIdling(false, 2u);
                }
            }
        }
        else
        {
            RequestNextUsingState();
        }

        break;
    }
    case Sniper2_Inventory_Item::USING: {

        if (GetCurrentTransitionType() == Sniper2_Inventory_Item::TT_ABORT)
        {
            RequestNextIdlingState();
        }
        else
        {
            if (GetParentSystem().IsMaster())
            {
                float fCurrentWireLengthSquared = (m_xTargetPos - m_xMinePosition).MagnitudeSquared();
                float fCurrentLimitSquared = m_fMaxSetDistance * m_fAutoCancelProportionalRange;
                fCurrentLimitSquared = fCurrentLimitSquared * fCurrentLimitSquared;
                if (fCurrentWireLengthSquared > fCurrentLimitSquared)
                {
                    m_fAutoCancelTimer = Asura_Timers::GetGameTimeSlice() + m_fAutoCancelTimer;
                    if (m_fAutoCancelTimer >= m_fAutoCancelTime)
                    {
                        RequestIdling(false, 2u);
                    }
                }
                else
                {
                    m_fAutoCancelTimer = 0.0f;
                }
            }
        }

        break;
    }
    case Sniper2_Inventory_Item::END_USING: {
        if (pxActor != NULL && IsAnimPlaying()) {
            Sniper2_Actor_AnimationHandler *pxAnimHandler; Asura_Animation *pxAnimation; Asura_AnimationController_Animation *pxAACA;
            pxAnimHandler = pxActor->GetAnimationHandler();
            pxAnimation = pxAnimHandler ? pxAnimHandler->GetAnimation() : NULL;

            pxAACA = pxAnimation ? pxAnimation->GetControllerAnimationFromHash(m_uPlacingAACAHash) : NULL;

            if (pxAACA != NULL)
            {

                if (m_bSecondItemAttached && (pxAACA->GetFlagsForLastFrame() & 0x8000000))
                {

                    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = pxActor->GetAttachmentManager();
                    if (pxAttachmentManager != NULL)
                    {
                        DetachSecondItem(*pxAttachmentManager);
                    }

                    if (GetParentSystem().IsMaster())
                    {
                        CreateTripMine();
                    }
                    DestroyTemporaryMine();

                    m_bSecondItemAttached = false;
                }


                if (m_bWeaponStowed && (pxAACA->GetFlagsForLastFrame() & 0x100))
                {
                    pxActor->DrawWeaponFromMarkerPoint(false);
                    m_bWeaponStowed = false;
                }
            }

            if (m_bSecondItemAttached && GetParentSystem().IsMaster())
            {

                Sniper2_Actor_MoveTestsHandler *pxMoveTest = pxActor->GetMoveTestsHandler();
                float fDepth = 0.0f;


                if (pxMoveTest != NULL && !pxMoveTest->CanPlaceTrap(m_xTargetPos, m_xTargetOri, m_eTrapType, m_fMaxWireWidth, fDepth, m_fPlacingDistance))
                {

                    RequestIdling(false, 2u);
                }
            }

        }
        else {
            RequestNextIdlingState();
        }

        break;
    }
    default: {

        ASURA_ASSERT(false, "Unexpected state found when updating client-state of Health.");
        break;
    }
    }
}
// match: 0x016C1400
void Sniper2_InventoryItem_TripMine::UpdateServerState()
{
    switch (GetCurrentState()) {
    case Sniper2_Inventory_Item::INACTIVE:
    case Sniper2_Inventory_Item::IDLING: {
        
        
        
        
        break;
    }
    case Sniper2_Inventory_Item::BEGIN_USING: {
        
        RequestNextUsingState();
        
        break;
    }
    case Sniper2_Inventory_Item::USING: {
        
        
        break;
    }
    case Sniper2_Inventory_Item::END_USING: {
        
        DecreaseQuantity(1);
        RequestNextIdlingState();
        
        break;
    }
    default: {
        
        ASURA_ASSERT(false, "Unexpected state found when updating server-state of Health.");
        break;
    }
    }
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
// Sniper2_InventoryItem_TripMine::CreateTemporaryMine
void Sniper2_InventoryItem_TripMine::CreateTemporaryMine()
{
    if (GetParentSystem().IsMaster())
    {
        Asura_ServerEntity_ActionTrigger::TriggerAction(0x207D2BC8);
        m_xMinePosition = m_xTargetPos;
        m_xMineOrientation = m_xTargetOri;
    }
    else
    {

        const Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();
        if (pxActor != NULL)
        {

            m_xMinePosition = pxActor->GetCurrentPosition();
            m_xMineOrientation.FromMatrix(pxActor->GetCurrentOrientation());

            int iPhysHandle = pxActor->GetPhysicsObjectHandle();

            Asura_Vector_3 xLookDir;
            pxActor->GetLookDirection(xLookDir);
            xLookDir.y = 0.0f;
            if (xLookDir.ApproximatelyEquals(Asura_Maths::ZeroVector3, 0.000001f))
            {

                xLookDir.z = 1.0f;
            }
            else
            {
                xLookDir.Normalise();
                m_xMinePosition += xLookDir * m_fPlacingDistance;
            }

            Asura_Vector_3 xNormal(0.0f, 0.0f, 0.0f);
            Asura_Vector_3 xTestPos(m_xMinePosition);
            xTestPos.y = xTestPos.y - dbg_fRemotePlacementVerticalOffset;


            float fDist = Sniper2_Actor_MoveTestsHandler::DistanceToObject(xTestPos, dbg_fRemotePlacementVerticalOffset * 2.0f, Asura_Vector_3(0.0f, 1.0f, 0.0f), 2, iPhysHandle, 0.0f, false, &xNormal);

            if (dbg_fRemotePlacementVerticalOffset * 2.0f > fDist)
            {
                m_xMinePosition.y = fDist - dbg_fRemotePlacementVerticalOffset + m_xMinePosition.y;
                Asura_Matrix_3x3 xOri;
                Asura_Maths::OrientationFromNormalAndDirection(xOri, xNormal, xLookDir);
                m_xMineOrientation.FromMatrix(xOri);
            }
        }
    }

    const Asura_Blueprint *pxItemBP = GetBlueprint();
    if (pxItemBP != NULL)
    {
        Asura_Matrix_3x3 xOri;
        m_xMineOrientation.ToMatrix(xOri);

        const unsigned int uMineSkin = pxItemBP->GetParameterAsHash(0x35E57D, 0u);
        if (uMineSkin != 0u)
        {
            m_pxMine = new Asura_Animation(uMineSkin);
            m_pxMine->SetPositionAndOrientation(m_xMinePosition, xOri);
        }


        const unsigned int uPlacementCFX = pxItemBP->GetParameterAsHash(0x48FA4770, 0u);
        if (uPlacementCFX != 0u)
        {

            unsigned int uSurfaceHash = 0u;

            Asura_Vector_3 xDirection(xOri.e12, xOri.e22, xOri.e32);
            Asura_Vector_3 xStart = m_xMinePosition - xDirection * (dbg_fPlacementCFXLOSDistance * 0.5f);

            Asura_LOS_InputData xInput(xStart, xDirection, GetParentSystem().GetOwnerGuid(), dbg_fPlacementCFXLOSDistance);
            const Asura_LOS_OutputData *pxOutput = Asura_LOS::TestAgainstEnvironment(&xInput);
            if (pxOutput->m_uMaterialResponseHashID != 0u)
            {

                const Asura_MaterialResponse *pxMaterial = Asura_MaterialResponse_System::GetMaterialByHashID(pxOutput->m_uMaterialResponseHashID, true);
                if (pxMaterial != NULL && pxMaterial->GetSurfaceTypeHash())
                {
                    uSurfaceHash = pxMaterial->GetSurfaceTypeHash();
                }
            }

            if (uSurfaceHash != 0u)
            {
                Asura_Vector_3 xHitPos = xStart + xDirection * pxOutput->m_fDistanceToIntersection;

                Sniper2_CollisionFX_System::RegisterEffectFromLOSTest(xHitPos, xDirection, -xDirection, uPlacementCFX, uSurfaceHash, 999u, -1);
            }
        }


        if (Sniper2_Game_Core::IsLocalPlayer(GetParentSystem().GetOwnerGuid()))
        {
            Sniper2_InventoryItem_TripMine::s_pxCurrentAlbedoModifierMine = this;


            const unsigned int uWireSkin = pxItemBP->GetParameterAsHash(0xC467CB82, 0u);
            if (uWireSkin != 0u)
            {
                m_pxGhostWire = new Asura_Animation(uWireSkin);
                m_pxGhostWire->SetRespectMaterialOverrides(true, true);
                Asura_Vector_3 xWirePos;
                Asura_Matrix_3x3 xWireOri;
                if (!m_pxMine->GetMarkerLocationFromHash(0x37B085, &xWirePos, &xWireOri, true, -1))
                {
                    xWirePos = m_xMinePosition;
                    xWireOri = xOri;
                }
                m_pxGhostWire->SetPositionAndOrientation(xWirePos, xWireOri);
                m_pxWireEndModifier = new Sniper2_TripWire_BoneDataModifier_Inventory(m_pxGhostWire, *this);
            }


            const unsigned int uSpikeSkin = pxItemBP->GetParameterAsHash(0x78D5C653, 0u);
            if (uSpikeSkin != 0u)
            {
                m_xTargetOri.ToMatrix(xOri);
                m_pxGhostSpike = new Asura_Animation(uSpikeSkin);
                m_pxGhostSpike->SetRespectMaterialOverrides(true, true);
                m_pxGhostSpike->SetPositionAndOrientation(m_xTargetPos, xOri);
            }
        }
    }

    Asura_Shake_System::StartShake(0xAB3ABBE4, GetParentSystem().GetOwnerGuid());
}
// match: 0x016C24C0
void Sniper2_InventoryItem_TripMine::DestroyTemporaryMine()
{





    if (s_pxCurrentAlbedoModifierMine == this)
    {
        s_pxCurrentAlbedoModifierMine = NULL;
    }
    delete m_pxGhostSpike;
    m_pxGhostSpike = NULL;
    delete m_pxWireEndModifier;
    m_pxWireEndModifier = NULL;
    delete m_pxGhostWire;
    m_pxGhostWire = NULL;
    delete m_pxMine;
    m_pxMine = NULL;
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
