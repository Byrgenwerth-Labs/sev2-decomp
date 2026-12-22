#include "Inventory/Items/Sniper2_InventoryItem_Weapon.h"
#include "Actor/Sniper2_Actor_AnimationHandler.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Sniper2_AnimFlags.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Timers.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Asura_PhysicalObject_AttachmentManager.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Inventory/Sniper2_Inventory_Group.h"
#include "Inventory/Sniper2_Inventory_System.h"

// data: 0x01A02A8C
const unsigned int auLOCATION_BLUEPRINT_PARAMS[Sniper2_InventoryItem_Weapon::NUM_WEAPON_LOCATION_TYPES] = { 0x0E875596u, 0x48E4E122u, 0x4ACBC97Fu };























































// match: 0x016C2B40
// Sniper2_InventoryItem_Weapon::GetClientWeapon
const Sniper2_InventoryItem_Weapon *Sniper2_InventoryItem_Weapon::GetClientWeapon() const
{
    ASURA_ASSERT(GetParentSystem().IsServerSide(), "trying to get the corresponding client weapon from a non-server weapon");
    const unsigned int uOwnerGuid = GetParentSystem().GetOwnerGuid();
    const Sniper2_ClientEntity_PhysicalObject *pxClient = Sniper2_ClientEntity_PhysicalObject::FindEntity(uOwnerGuid, true);
    if (pxClient != NULL) {

        const Sniper2_Inventory_System *pxInventorySystem = pxClient->GetInventorySystem();
        if (pxInventorySystem != NULL) {

            const unsigned int uGroupHash = m_xParentGroup.GetHash();
            const Sniper2_Inventory_Group *pxWeaponGroup = pxInventorySystem->GetGroup(uGroupHash);
            if (pxWeaponGroup != NULL) {

                const unsigned int uItemHash = GetItemBlueprintHash();
                return static_cast<const Sniper2_InventoryItem_Weapon *>(pxWeaponGroup->GetItem(uItemHash));
            }
        }
    }
    return NULL;
}










// match: 0x016C2CA0
// Sniper2_InventoryItem_Weapon::OnStateChange
void Sniper2_InventoryItem_Weapon::OnStateChange(const unsigned int uOldState, const unsigned int uNewState)
{
    Sniper2_Inventory_System &xParentSystem = GetParentSystem();
    Sniper2_ClientEntity_PhysicalObject *pxClient = xParentSystem.GetParentClient();


    Sniper2_Inventory_Item::OnStateChange(uOldState, uNewState);

    if (pxClient != NULL) {



        if (uNewState != INACTIVE && uNewState != ACTIVATING && IsWeaponHolstered() && GetParentSystem().GetCurrentItemID(0xD0CDC21C) == GetItemBlueprintHash()) {

            SetWeaponHolstered(false);
        }



        if (uNewState == INACTIVE && !pxClient->IsDead() && GetParentSystem().GetCurrentItemID(0xD0CDC21C) != GetItemBlueprintHash()) {

            SetWeaponHolstered(true);
        }

        switch (uNewState)
        {
        case ACTIVATING:
        {
            if (!pxClient->BeginWeaponActivation()) {


                RequestIdling(true, TT_NONE);
            }
            break;
        }
        case IDLING:
        {

            State eSourceState = GetSourceState();
            if (eSourceState == INACTIVE) {

                pxClient->EndWeaponActivation();
            }
            break;
        }
        case END_IDLING:
        {

            State eDestinationState = GetDestinationState();

            if (eDestinationState == INACTIVE) {

                unsigned int uDeactivationDeltaAnimHash = 0u;
                unsigned int uDeactivationAnimHash = GetDeactivationActorAnim(&uDeactivationDeltaAnimHash);
                if (!pxClient->BeginWeaponDeactivation(uDeactivationAnimHash, uDeactivationDeltaAnimHash, false)) {

                    RequestInactive(true, TT_NONE);
                }
            }
            break;
        }
        case INACTIVE:
        {


            if (!pxClient->IsPlayer()) {

                pxClient->EndWeaponDeactivation();
            }
            break;
        }
        default:
            break;
        }
    }




}








// match: 0x016C2FF0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Sniper2_InventoryItem_Weapon::UpdateClientState
void Sniper2_InventoryItem_Weapon::UpdateClientState()
{
    if (!GetParentSystem().IsClientSide()) {

        ASURA_ASSERT(0, "UpdateClientState should only be called on client");
        return;
    }

    const Asura_Animation *pxAnimation = NULL;
    bool bActivateAnimPlaying = false;
    bool bDeactivateAnimPlaying = false;

    if (GetParentSystem().GetParentClient()->GetClassification() != SNIPER2_ENTITYCLASS_TURRET) {

        Sniper2_Actor_AnimationHandler *pxAnimationHandler = GetParentSystem().GetParentClient()->GetAnimationHandler();
        if (pxAnimationHandler != NULL) {

            pxAnimation = pxAnimationHandler->GetAnimation();
            bActivateAnimPlaying = pxAnimationHandler->IsActivateAnimPlaying();
            bDeactivateAnimPlaying = pxAnimationHandler->IsDeactivateAnimPlaying();
        }
    }

    unsigned int uAnimFlags = 0u;

    if (pxAnimation != NULL) {

        uAnimFlags = pxAnimation->GetFlagsForAllAnimsLastFrame();
    }


    switch (GetCurrentState())
    {
    case INACTIVE:
    {
        if (HasPendingStateChange()) {

            RequestNextIdlingState();
        }

        break;
    }
    case ACTIVATING:
    {

        if (uAnimFlags & SNIPER2_ANIMFLAG_TRIGGER_ATTACHMENT) {

            SetWeaponHolstered(false);
        }


        if (GetTimeInState() > 0.0f && ((uAnimFlags & SNIPER2_ANIMFLAG_COMPLETE) != 0 || !bActivateAnimPlaying)) {

            SetWeaponHolstered(false);
            RequestNextIdlingState();
        }

        break;
    }
    case BEGIN_IDLING:
    {

        RequestNextIdlingState();
        break;
    }
    case END_IDLING:
    {

        State eDestinationState = GetDestinationState();

        if (eDestinationState == INACTIVE) {

            RequestNextInactiveState();
        }
        else {

            RequestNextUsingState();
        }

        break;
    }
    case USING:
    {

        if (GetParentSystem().IsMaster() && GetParentSystem().GetParentClient()->IsDead()) {

            RequestIdling(false, TT_DEAD);
        }

        break;
    }
    case DEACTIVATING:
    {

        if (uAnimFlags & SNIPER2_ANIMFLAG_TRIGGER_DETACHMENT) {

            SetWeaponHolstered(true);
        }


        if (GetTimeInState() > 0.0f && (GetParentSystem().GetParentClient()->GetAnimationHandler() == NULL || (uAnimFlags & SNIPER2_ANIMFLAG_COMPLETE) != 0 || !bDeactivateAnimPlaying)) {

            SetWeaponHolstered(true);
            RequestNextInactiveState();
        }

        break;
    }
    default:
        break;
    }



}

// match: 0x016C3440
// Sniper2_InventoryItem_Weapon::SkipClientState
void Sniper2_InventoryItem_Weapon::SkipClientState()
{
    if (!GetParentSystem().IsClientSide()) {

        ASURA_ASSERT(0, "SkipClientState should only be called on client");
        return;
    }


    switch (GetCurrentState())
    {
    case INACTIVE:
    {
        break;
    }
    case ACTIVATING:
    {

        SetWeaponHolstered(false);


        RequestNextIdlingState();

        break;
    }
    case BEGIN_IDLING:
    {


        RequestNextIdlingState();
        break;
    }
    case END_IDLING:
    {

        State eDestinationState = GetDestinationState();


        if (eDestinationState == INACTIVE) {

            RequestNextInactiveState();
        }
        else {

            RequestNextUsingState();
        }
        break;
    }
    case USING:
    {


        if (GetParentSystem().IsMaster() && GetParentSystem().GetParentClient()->IsDead()) {

            RequestIdling(false, TT_DEAD);
        }
        break;
    }
    case DEACTIVATING:
    {

        SetWeaponHolstered(true);


        RequestNextInactiveState();
        break;
    }
    default:
        break;
    }




}
// match: 0x016C3670
void Sniper2_InventoryItem_Weapon::AttachItem(unsigned int uBPHash, Asura_PhysicalObject_AttachmentManager &xAttachmentManager)
{
    Sniper2_Inventory_Item::AttachItem(uBPHash, xAttachmentManager);

    if (m_bIsAlwaysAttached) {

        SetWeaponHolstered(true);
    }
}
// match: 0x016C36F0
void Sniper2_InventoryItem_Weapon::DetachItem(Asura_PhysicalObject_AttachmentManager &xAttachmentManager)
{
    if (m_bIsAlwaysAttached) {

        SetWeaponHolstered(false);
    }

    Sniper2_Inventory_Item::DetachItem(xAttachmentManager);
}





// match: 0x016C3760
// Sniper2_InventoryItem_Weapon::UpdateServerState
void Sniper2_InventoryItem_Weapon::UpdateServerState()
{
    if (!GetParentSystem().IsServerSide()) {

        ASURA_ASSERT(0, "UpdateServerState should only be called on client");
        return;
    }
    const Sniper2_ClientEntity_PhysicalObject *pxClient = Sniper2_ClientEntity_PhysicalObject::FindEntity(GetParentSystem().GetOwnerGuid(), true);
    const Sniper2_Actor_AnimationHandler *pxAnimationHandler = NULL;
    if (pxClient != NULL) {

        pxAnimationHandler = pxClient->GetAnimationHandler();
    }
    const Asura_Animation *pxAnimation = NULL;

    if (pxAnimationHandler != NULL) {

        pxAnimation = pxAnimationHandler->GetAnimation();
    }

    unsigned int uAnimFlags = 0u;

    if (pxAnimation != NULL) {

        uAnimFlags = pxAnimation->GetFlagsForAllAnimsLastFrame();
    }


    switch (GetCurrentState())
    {
    case INACTIVE:

        break;
    case ACTIVATING:
    {






        if (GetTimeInState() > 0.0f && (pxAnimationHandler == NULL || (uAnimFlags & SNIPER2_ANIMFLAG_COMPLETE) != 0 || !pxAnimationHandler->IsActivateAnimPlaying())) {

            RequestNextIdlingState();
        }

        break;
    }
    case BEGIN_IDLING:
    {

        const Sniper2_InventoryItem_Weapon *pxCurrentWeapon = GetClientWeapon();

        if (pxCurrentWeapon != NULL && (pxCurrentWeapon->IsIdling(true) || pxCurrentWeapon->GetDestinationState() != IDLING)) {

            RequestNextIdlingState();
        }

        break;
    }
    case IDLING:
    case END_IDLING:

        break;
    case BEGIN_USING:
    {


        const Sniper2_InventoryItem_Weapon *pxCurrentWeapon = GetClientWeapon();

        if (pxCurrentWeapon != NULL && (pxCurrentWeapon->IsUsing(true) || pxCurrentWeapon->GetDestinationState() != USING)) {

            RequestNextUsingState();
        }

        break;
    }
    case END_USING:
    {

        const Sniper2_InventoryItem_Weapon *pxCurrentWeapon = GetClientWeapon();
        if (pxCurrentWeapon == NULL || !pxCurrentWeapon->IsUsing(false)) {

            RequestNextIdlingState();
        }
        break;
    }
    case USING:


        break;
    case DEACTIVATING:
    {





        if (GetTimeInState() > 0.0f && (pxAnimationHandler == NULL || (uAnimFlags & SNIPER2_ANIMFLAG_COMPLETE) != 0 || !pxAnimationHandler->IsDeactivateAnimPlaying())) {

            RequestNextInactiveState();
        }

        break;
    }
    default:
        break;
    }



}

// match: 0x016C3A90
// Sniper2_InventoryItem_Weapon::SkipServerState
void Sniper2_InventoryItem_Weapon::SkipServerState()
{

    switch (GetCurrentState())
    {
    case INACTIVE:

        break;
    case ACTIVATING:
    {



        RequestNextIdlingState();

        break;
    }
    case BEGIN_IDLING:
    {

        const Sniper2_InventoryItem_Weapon *pxCurrentWeapon = GetClientWeapon();

        if (pxCurrentWeapon != NULL && (pxCurrentWeapon->IsIdling(true) || pxCurrentWeapon->GetDestinationState() != IDLING)) {

            RequestNextIdlingState();
        }

        break;
    }
    case IDLING:
    case END_IDLING:

        break;
    case BEGIN_USING:
    {


        const Sniper2_InventoryItem_Weapon *pxCurrentWeapon = GetClientWeapon();

        if (pxCurrentWeapon != NULL && (pxCurrentWeapon->IsUsing(true) || pxCurrentWeapon->GetDestinationState() != USING)) {

            RequestNextUsingState();
        }
        break;
    }
    case END_USING:
    {

        const Sniper2_InventoryItem_Weapon *pxCurrentWeapon = GetClientWeapon();
        if (pxCurrentWeapon != NULL && pxCurrentWeapon->GetDestinationState() != BEGIN_IDLING) {

            RequestNextIdlingState();
        }
        break;
    }
    case USING:
    {


        RequestIdling(false, TT_NONE);

        break;
    }
    case DEACTIVATING:
    {


        RequestNextInactiveState();
        break;
    }
    default:
        break;
    }




}
// match: 0x016C3C40
// Sniper2_InventoryItem_Weapon::GetCanUseUsageType
bool Sniper2_InventoryItem_Weapon::GetCanUseUsageType(const unsigned int uUsageType, const unsigned int uTransitionType) const
{



    if (IsUsing(false) && uUsageType != UT_RELOAD_ALL) {

        return false;
    }
    else {

        const Sniper2_ClientEntity_Actor *pxClient = NULL;
        if (GetParentSystem().IsClientSide()) {

            pxClient = GetParentSystem().GetParentClientActor();
        }
        else {

            if (GetParentSystem().GetParentServer()) {

                pxClient = Sniper2_ClientEntity_Actor::FindEntity(GetParentSystem().GetOwnerGuid());
            }
        }

        if (pxClient != NULL) {

            return !pxClient->IsMoveInProgress() || pxClient->DoesMoveAllowWeaponUsage();
        }
    }

    return Sniper2_Inventory_Item::GetCanUseUsageType(uUsageType, uTransitionType);
}
// match: 0x016C3DC0
bool Sniper2_InventoryItem_Weapon::IsWeaponHolstered() const
{
    return GetParentSystem().IsClientSide() && GetItemCurrentLocation() == m_auLocations[LT_HOLSTERED];
}
// match: 0x016C3E60
void Sniper2_InventoryItem_Weapon::SetWeaponHolstered(const bool bHolstered)
{
    if (GetParentSystem().IsServerSide()) {

        return;
    }

    Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();
    if (!m_bIsAlwaysAttached) {

        Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = (pxActor != NULL) ? pxActor->GetAttachmentManager() : NULL;
        if (pxAttachmentManager != NULL) {

            if (bHolstered) {

                pxAttachmentManager->HideAttachment(m_uAttachmentHash);
            }
            else {

                pxAttachmentManager->UnhideAttachment(m_uAttachmentHash);
            }
        }
    }
    else if (!bHolstered) {

        if (pxActor != NULL && pxActor->IsLeftHanded()) {

            ChangeItemLocation(m_auLocations[LT_LEFTHAND]);
        }
        else {

            ChangeItemLocation(m_auLocations[LT_RIGHTHAND]);
        }
    }
    else {

        ChangeItemLocation(m_auLocations[LT_HOLSTERED]);
    }
}








// match: 0x016C4020
// Sniper2_InventoryItem_Weapon::Sniper2_InventoryItem_Weapon
Sniper2_InventoryItem_Weapon::Sniper2_InventoryItem_Weapon(Sniper2InventoryItemType eType, Sniper2_Inventory_Group &xParentGroup, const unsigned int uBlueprintHash)
    : Sniper2_Inventory_Item(eType, xParentGroup, uBlueprintHash),
      m_bIsAlwaysAttached(true),
      m_fWeaponZoomMax(10.0f),
      m_fWeaponZoomMin(60.0f),
      m_fWeaponZoomADS(60.0f),
      m_fWeaponZoomSpeedScale(0.04f),
      m_fCurrentZoomLevel(0.0f),
      m_fDefaultZoomLevel(0.0f),
      m_uNumZoomSteps(10u),
      m_uCurZoomStep(0u),
      m_fPenetrationStrength(0.0f),
      m_fAIWhizzByRadius(3.0f),
      m_fWhizzByRadius(3.0f),
      m_fDamageAtMaxRange(100.0f),
      m_fUnaffectedRange(0.0f),
      m_fDamage(50.0f),
      m_fFlinchWeightModifier(1.0f),
      m_bPrimaryWeapon(true),
      m_bDirectSelectionOnly(false),
      m_bAllowOverrideDirectSelection(false),
      m_uVibrationHash(0u),
      m_fMaxAutoTargetRange(5.0f),
      m_fMinAutoTargetDP(0.7f),
      m_uFlags(0u)
{
    Sniper2_Inventory_System &xParentSystem = GetParentSystem();


    if (xParentSystem.IsClientSide()) {

        SetStateAsValid(ACTIVATING);
        SetStateAsValid(BEGIN_IDLING);
        SetStateAsValid(END_IDLING);
        SetStateAsValid(DEACTIVATING);
    }
    else {

        SetStateAsValid(ACTIVATING);
        SetStateAsValid(BEGIN_IDLING);
        SetStateAsValid(BEGIN_USING);
        SetStateAsValid(DEACTIVATING);
    }
    SetStateAsValid(USING);

    SetBlueprintHash(uBlueprintHash);



    m_auLocations[LT_HOLSTERED] = 0x6BC80E3;
    m_auLocations[LT_RIGHTHAND] = 0xA282148B;
    m_auLocations[LT_LEFTHAND] = 0x667604F6;
}

// match: 0x016C4880
// Sniper2_InventoryItem_Weapon::~Sniper2_InventoryItem_Weapon
Sniper2_InventoryItem_Weapon::~Sniper2_InventoryItem_Weapon()
{
}
// match: 0x016C48E0
void Sniper2_InventoryItem_Weapon::PostLoadInitialise()
{
    Sniper2_Inventory_Item::PostLoadInitialise();

    Sniper2_ClientEntity_PhysicalObject *pxClient = GetParentSystem().GetParentClient();
    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = (pxClient != NULL) ? pxClient->GetAttachmentManager() : NULL;
    if (pxAttachmentManager != NULL) {





        unsigned int uBPTypeHash = 0x843A3731;
        AttachItem(uBPTypeHash, *pxAttachmentManager);


        if (!m_bIsAlwaysAttached) {

            ChangeItemLocation(m_auLocations[LT_RIGHTHAND]);
            pxAttachmentManager->HideAttachment(m_uAttachmentHash);
        }
    }
}
// match: 0x016C4A10
// Sniper2_InventoryItem_Weapon::InitialiseFromBlueprint
void Sniper2_InventoryItem_Weapon::InitialiseFromBlueprint()
{
    Sniper2_Inventory_Item::InitialiseFromBlueprint();

    const Asura_Blueprint *pxBlueprint = GetBlueprint();
    if (pxBlueprint != NULL) {

        m_fWeaponZoomMax = pxBlueprint->GetParameterAsFloat(0x34A390C9, 0.0f);
        m_fWeaponZoomMin = pxBlueprint->GetParameterAsFloat(0x34A391B7, 0.0f);
        m_fWeaponZoomADS = pxBlueprint->GetParameterAsFloat(0x34A36415, m_fWeaponZoomMin);
        m_fDefaultZoomLevel = pxBlueprint->GetParameterAsFloat(0x16A009E4, 0.0f);
        m_bIsAlwaysAttached = pxBlueprint->GetParameterAsBool(0x46814C5D, false);
        m_bIsOneHanded = pxBlueprint->GetParameterAsBool(0x5110594A, false);
        m_fPenetrationStrength = pxBlueprint->GetParameterAsFloat(0xFB40045, 0.0f);
        m_fAIWhizzByRadius = pxBlueprint->GetParameterAsFloat(0x8A470DB2, 0.0f);
        m_fWhizzByRadius = pxBlueprint->GetParameterAsFloat(0x951AD31A, 0.0f);
        m_fDamageAtMaxRange = pxBlueprint->GetParameterAsFloat(0xD1F5CD3B, 0.0f);
        m_fUnaffectedRange = pxBlueprint->GetParameterAsFloat(0x64230989, 30.0f);
        m_fDamage = pxBlueprint->GetParameterAsFloat(0xB02E8B6F, 50.0f);
        m_uWeaponAnimBP = pxBlueprint->GetParameterAsHash(0xB7A5438F, 0u);




        unsigned int uSlot;
        switch (GetWeaponType())
        {
        case SNIPER2_WT_RIFLE:
        {
            uSlot = 0u;
            break;
        }
        case SNIPER2_WT_PISTOL:
        {
            uSlot = 1u;
            break;
        }
        case SNIPER2_WT_BINS:
        {
            uSlot = 3u;
            break;
        }
        default:
        {
            uSlot = 2u;

        }
        }
        SetWeaponSlot(uSlot);
        m_uVibrationHash = pxBlueprint->GetParameterAsHash(0xFB1EF292, 0u);
        m_bPrimaryWeapon = pxBlueprint->GetParameterAsBool(0x1D54C69E, true);
        m_bDirectSelectionOnly = pxBlueprint->GetParameterAsBool(0x36EFB1EF, true);
        m_bAllowOverrideDirectSelection = pxBlueprint->GetParameterAsBool(0x9E1658F0, false);
        m_fFlinchWeightModifier = pxBlueprint->GetParameterAsFloat(0x838F0F5F, 1.0f);


        const Asura_Blueprint *pxAttachBP = Asura_Blueprint_System::GetBlueprintByHashID(0x843A3731, m_uAttachmentHash);
        if (pxAttachBP != NULL) {

            for (int i = 0; i < NUM_WEAPON_LOCATION_TYPES; ++i) {

                Asura_Value xValue;
                if (pxAttachBP->GetParameterValueByHashID(auLOCATION_BLUEPRINT_PARAMS[i], xValue)) {

                    m_auLocations[i] = xValue.GetHashIDValue();
                }
            }
        }

        m_fMaxAutoTargetRange = pxBlueprint->GetParameterAsFloat(0x48F873B8, m_fMaxAutoTargetRange);



        m_fMinAutoTargetDP = Asura_Maths::Sine(Asura_Maths::DegToRad(pxBlueprint->GetParameterAsFloat(0x480EB34E, Asura_Maths::RadToDeg(Asura_Maths::ArcSine(m_fMinAutoTargetDP)))));

    } else {

        ASURA_ASSERTF(false, "Sniper2_InventoryItem_Weapon::InitialiseFromBlueprint - cannot find blueprint %u to initialise from.", GetItemBlueprintHash());
    }
}





// match: 0x016C5140
// Sniper2_InventoryItem_Weapon::Update
void Sniper2_InventoryItem_Weapon::Update()
{
    Sniper2_Inventory_Item::Update();

}

// match: 0x016C5190
// Sniper2_InventoryItem_Weapon::WriteToClientCreateStream
void Sniper2_InventoryItem_Weapon::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    Sniper2_Inventory_Item::WriteToClientCreateStream(xStream);
}
// match: 0x016C51F0
void Sniper2_InventoryItem_Weapon::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream)
{
    Sniper2_Inventory_Item::ReadFromClientCreateStream(xStream);
}
// match: 0x016C5250
bool Sniper2_InventoryItem_Weapon::HandleZoomChange(float fZoomIO)
{
    if (m_uNumZoomSteps <= 1u)
    {
        m_fCurrentZoomLevel = 1.0f;
        return false;
    }

    float fOldZoom = m_fCurrentZoomLevel;
    m_fCurrentZoomLevel = Asura_Maths::ClampToRange<float>(Asura_Timers::GetGameTimeSlice() * fZoomIO + m_fCurrentZoomLevel, 0.0f, 1.0f);
    return fOldZoom != m_fCurrentZoomLevel;
}
// match: 0x016C5460
bool Sniper2_InventoryItem_Weapon::HandleZoomChange(bool bIn, bool bOut)
{
    if (m_uNumZoomSteps <= 1u)
    {
        m_fCurrentZoomLevel = 1.0f;
        return false;
    }

    if (bIn) {

        if (m_fDefaultZoomLevel > m_fCurrentZoomLevel) {

            m_fCurrentZoomLevel = m_fDefaultZoomLevel;
            return true;
        }
        if (1.0f > m_fCurrentZoomLevel) {

            m_fCurrentZoomLevel = 1.0f;
            return true;
        }
    }

    if (bOut) {

        if (m_fCurrentZoomLevel > m_fDefaultZoomLevel) {

            m_fCurrentZoomLevel = m_fDefaultZoomLevel;
            return true;
        }
        if (m_fCurrentZoomLevel > 0.0f) {

            m_fCurrentZoomLevel = 0.0f;
            return true;
        }
    }
    return false;
}
// match: 0x016C5590
// Sniper2_InventoryItem_Weapon::ForceCurrentWeaponZoom
void Sniper2_InventoryItem_Weapon::ForceCurrentWeaponZoom(float fValue)
{
    m_fCurrentZoomLevel = fValue;
}
// match: 0x016C55E0
// Sniper2_InventoryItem_Weapon::GetActivationActorAnim
unsigned int Sniper2_InventoryItem_Weapon::GetActivationActorAnim(unsigned int *puDelta) const
{
    const Sniper2_ClientEntity_Actor *pxClient = GetParentSystem().GetParentClientActor();
    const Asura_Blueprint *pxBlueprint = GetBlueprint();
    if (pxClient != NULL && pxBlueprint != NULL) {


        const unsigned int uAnimBPHash = pxBlueprint->GetParameterAsHash(0xB039C7AD, 0u);
        const Asura_Blueprint *pxAnimBP = Asura_Blueprint_System::GetBlueprintByHashID(0x63AC2282, uAnimBPHash);

        Asura_Value xValue;
        if (puDelta != NULL && pxClient->GetActionDeltaAnimForCurrentStateFromBP(pxAnimBP, 0xA9B597A9, xValue, true)) {

            *puDelta = xValue.GetHashIDValue();
        }

        if (pxClient->GetBlueprintValueForCurrentMovementState(pxAnimBP, 0xA9B597A9, xValue, true)) {

            return xValue.GetHashIDValue();
        }
    }

    return 0u;
}
// match: 0x016C57A0
unsigned int Sniper2_InventoryItem_Weapon::GetDeactivationActorAnim(unsigned int *puDelta) const
{
    const Sniper2_ClientEntity_Actor *pxClient = GetParentSystem().GetParentClientActor();
    const Asura_Blueprint *pxBlueprint = GetBlueprint();
    if (pxClient != NULL && pxBlueprint != NULL) {


        const unsigned int uAnimBPHash = pxBlueprint->GetParameterAsHash(0xB039C7AD, 0u);
        const Asura_Blueprint *pxAnimBP = Asura_Blueprint_System::GetBlueprintByHashID(0x63AC2282, uAnimBPHash);

        Asura_Value xValue;
        if (puDelta != NULL && pxClient->GetActionDeltaAnimForCurrentStateFromBP(pxAnimBP, 0x8CFD754A, xValue, true)) {

            *puDelta = xValue.GetHashIDValue();
        }

        if (pxClient->GetBlueprintValueForCurrentMovementState(pxAnimBP, 0x8CFD754A, xValue, true)) {

            return xValue.GetHashIDValue();
        }
    }

    return 0u;
}
// match: 0x016C5960
bool Sniper2_InventoryItem_Weapon::IsSelectable() const
{
    return true;






}
