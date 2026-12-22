#include "Inventory/Sniper2_Inventory_Item.h"
#include "Animation/Asura_Hierarchy.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Asura_Timers.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Asura_PhysicalObject_AttachmentManager.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Inventory/Items/Sniper2_InventoryItem_Health.h"
#include "Inventory/Items/Sniper2_InventoryItem_Projectile.h"
#include "Inventory/Items/Sniper2_InventoryItem_Trap.h"
#include "Inventory/Items/Sniper2_InventoryItem_TripMine.h"
#include "Inventory/Sniper2_InventoryItem_Messages.h"
#include "Inventory/Sniper2_Inventory_Group.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"








































// match: 0x016A7E10
// Sniper2_Inventory_Item::RequestStateChange
bool Sniper2_Inventory_Item::RequestStateChange(Sniper2_Inventory_Item::State eNewState)
{
    if (IsStateValid(eNewState)) {
        m_eNewState = eNewState;
        m_bHasNewState = true;
        return true;
    } else {




        ASURA_ASSERT(false, "Cannot change state - the specified state is not valid for this inventory-item.");
        return false;
    }
}















// match: 0x016A7F80
// Sniper2_Inventory_Item::OnStateChange
void Sniper2_Inventory_Item::OnStateChange(const unsigned int uOldState, const unsigned int uNewState)
{
    switch (uOldState) {
    case INACTIVE:
        break;
    default:
        break;
    }

    switch (uNewState) {
    case INACTIVE:
        break;
    case IDLING:
        m_uCurrentUsageType = UT_NONE;
        if (m_uPendingUsageType != UT_NONE) {
            RequestUsing(IDLING, m_uPendingUsageType, m_uPendingTransitionType);
        }
        break;
    default:
        break;
    }
}





























// match: 0x016A8040
// Sniper2_Inventory_Item::DoesClientStateMatchServerState
bool Sniper2_Inventory_Item::DoesClientStateMatchServerState(const Sniper2_ClientEntity_PhysicalObject &xClient) const
{
    const Sniper2_Inventory_System &xParentSystem = GetParentSystem();
    if (xParentSystem.IsServerSide()) {
        const unsigned int uItemHash = GetItemBlueprintHash();
        const unsigned int uGroupHash = m_xParentGroup.GetHash();
        const Sniper2_Inventory_System *pxClientSystem = xClient.GetInventorySystem();
        const Sniper2_Inventory_Group *pxClientGroup = (pxClientSystem == NULL) ? NULL : pxClientSystem->GetGroup(uGroupHash);
        const Sniper2_Inventory_Item *pxClientItem = (pxClientGroup == NULL) ? NULL : pxClientGroup->GetItem(uItemHash);
        if (pxClientItem == NULL) {





            ASURA_ASSERT(false, "Cannot find corresponding client-side inventory-item.");
            return false;
        } else {
            State eServerState = GetCurrentState();
            State eClientState = pxClientItem->GetCurrentState();
            return eServerState == eClientState;
        }
    } else {





        ASURA_ASSERT(false, "This function cannot be called from a client-side inventory-item.");
        return false;
    }
}












// match: 0x016A8260
bool Sniper2_Inventory_Item::RequestIdling(Sniper2_Inventory_Item::State eSourceState, const bool bInstant, const unsigned int uTransitionType)
{
    if (!GetCanUseIdling(bInstant, uTransitionType)) { return false; }

    bool bSuccess = false;


    switch (eSourceState)
    {
    case INACTIVE:
        {
            if (bInstant)
            {
                bSuccess = RequestStateChange(IDLING);
            }
            else
            {
                if (IsStateValid(ACTIVATING))
                {
                    bSuccess = RequestStateChange(ACTIVATING);
                }
                else if (IsStateValid(BEGIN_IDLING))
                {
                    bSuccess = RequestStateChange(BEGIN_IDLING);
                }
                else if (IsStateValid(IDLING))
                {
                    bSuccess = RequestStateChange(IDLING);
                }
                else
                {
                    ASURA_ASSERT(false, "State \"IDLING\" is not valid - you cannot begin idling.");
                }
            }
            break;
        }

    case BEGIN_IDLING:
        {
            break;
        }

    case END_IDLING:
        {
            if (bInstant)
            {
                bSuccess = RequestStateChange(IDLING);
            }
            else
            {
                if (IsStateValid(BEGIN_IDLING))
                {
                    bSuccess = RequestStateChange(BEGIN_IDLING);
                }
                else if (IsStateValid(IDLING))
                {
                    bSuccess = RequestStateChange(IDLING);
                }
                else
                {
                    ASURA_ASSERT(false, "State \"IDLING\" is not valid - you cannot begin idling.");
                }
            }
            break;
        }



    case IDLING:
        {
            break;
        }


    case BEGIN_USING:
        {
            if (m_eItemType <= SNIPER2_INVENTORYITEMTYPE_SCOPEDRIFLE && m_uCurrentUsageType == 1u && bInstant)
            {
                if (IsStateValid(IDLING))
                {
                    bSuccess = RequestStateChange(IDLING);
                }
            }
            else
            {
                ASURA_ASSERT(!bInstant, "Cannot transition from \"BEGIN_USING\" state to \"IDLING\" instantly.");

                bool bSkipUsing = false;
                if (GetParentSystem().IsServerSide())
                {

                    bSkipUsing = true;
                }

                if (IsStateValid(USING) && !bSkipUsing)
                {
                    bSuccess = RequestStateChange(USING);
                }
                else if (IsStateValid(END_USING))
                {
                    bSuccess = RequestStateChange(END_USING);
                }
                else if (IsStateValid(BEGIN_IDLING))
                {
                    bSuccess = RequestStateChange(BEGIN_IDLING);
                }
                else if (IsStateValid(IDLING))
                {
                    bSuccess = RequestStateChange(IDLING);
                }
                else
                {
                    ASURA_ASSERT(false, "State \"IDLING\" is not valid - you cannot begin idling.");
                }
            }

            break;
        }


    case USING:
        {
            if (m_eItemType <= SNIPER2_INVENTORYITEMTYPE_SCOPEDRIFLE && m_uCurrentUsageType == 1u && bInstant)
            {
                if (IsStateValid(IDLING))
                {
                    bSuccess = RequestStateChange(IDLING);
                }
            }
            else
            {
                ASURA_ASSERT(!bInstant, "Cannot transition from \"USING\" state to \"IDLING\" instantly.");

                if (IsStateValid(END_USING))
                {
                    bSuccess = RequestStateChange(END_USING);
                }
                else if (IsStateValid(BEGIN_IDLING))
                {
                    bSuccess = RequestStateChange(BEGIN_IDLING);
                }
                else if (IsStateValid(IDLING))
                {
                    bSuccess = RequestStateChange(IDLING);
                }
                else
                {
                    ASURA_ASSERT(false, "State \"IDLING\" is not valid - you cannot begin idling.");
                }
            }

            m_uPreviousUsageType = m_uCurrentUsageType;

            break;
        }


    case END_USING:
    case DEACTIVATING:
        {
            break;
        }

    default:
        {
            ASURA_ASSERT(false, "Unexpected state to commence idle from.");
            break;
        }
    }


    if (bSuccess)
    {
        const Sniper2_Inventory_System &xParentSystem = GetParentSystem();


        if (xParentSystem.IsMaster() && eSourceState != INACTIVE && !m_bForcingDestinationState)
        {
            Asura_Message *pxMessage = Asura_Network::CreateMessage(32836, sizeof(Sniper2_Message_InventoryItem_BeginIdling), 0, NULL);
            if (pxMessage != NULL)
            {
                const unsigned int uOwnerGuid = xParentSystem.GetOwnerGuid();

                Sniper2_Message_InventoryItem_BeginIdling *pxData = static_cast<Sniper2_Message_InventoryItem_BeginIdling *>(pxMessage->GetData());
                if (pxData != NULL)
                {
                    const unsigned int uUsageType = GetCurrentUsageType();
                    const unsigned int uGroupHash = m_xParentGroup.GetHash();

                    pxData->SetGroupHash(uGroupHash);
                    pxData->SetItemHash(m_uBlueprintHash);
                    pxData->SetTransitionType(uTransitionType);
                    pxData->SetUsageType(uUsageType);
                    pxData->SetQuantity(GetMessagedQuantity());
                }

                pxMessage->SetFromGuid(uOwnerGuid);
                pxMessage->SetToGuid(uOwnerGuid);

                Asura_Network::Send(pxMessage, true, true);
            }
        }


        m_eSourceState = eSourceState;
        m_eDestinationState = IDLING;

        m_uCurrentTransitionType = uTransitionType;
        return true;
    }
    else
    {
        return false;
    }
}










// match: 0x016A8DE0
bool Sniper2_Inventory_Item::RequestNextIdlingState()
{


    State eCurrentState = GetCurrentState();
    switch (eCurrentState) {
    case DEACTIVATING: {
        if (IsStateValid(INACTIVE)) {
            return RequestStateChange(INACTIVE);
        } else if (IsStateValid(ACTIVATING)) {
            return RequestStateChange(ACTIVATING);
        } else if (IsStateValid(BEGIN_IDLING)) {
            return RequestStateChange(BEGIN_IDLING);
        } else if (IsStateValid(IDLING)) {
            return RequestStateChange(IDLING);
        } else {











            ASURA_ASSERT(false, "State \"IDLING\" is not valid - you cannot begin idling.");
            return false;
        } }
    case INACTIVE: {
        if (IsStateValid(ACTIVATING)) {
            return RequestStateChange(ACTIVATING);
        } else if (IsStateValid(BEGIN_IDLING)) {
            return RequestStateChange(BEGIN_IDLING);
        } else if (IsStateValid(IDLING)) {
            return RequestStateChange(IDLING);
        } else {










            ASURA_ASSERT(false, "State \"IDLING\" is not valid - you cannot begin idling.");
            return false;
        } }
    case USING: {
        if (IsStateValid(END_USING)) {
            return RequestStateChange(END_USING);
        } else if (IsStateValid(BEGIN_IDLING)) {
            return RequestStateChange(BEGIN_IDLING);
        } else if (IsStateValid(IDLING)) {
            return RequestStateChange(IDLING);
        } else {










            ASURA_ASSERT(false, "State \"IDLING\" is not valid - you cannot begin idling.");
            return false;
        } }
    case ACTIVATING:
    case END_USING: {
        if (IsStateValid(BEGIN_IDLING)) {
            return RequestStateChange(BEGIN_IDLING);
        } else if (IsStateValid(IDLING)) {
            return RequestStateChange(IDLING);
        } else {








            ASURA_ASSERT(false, "State \"IDLING\" is not valid - you cannot begin idling.");
            return false;
        } }
    case BEGIN_IDLING: {
        if (IsStateValid(IDLING)) {
            return RequestStateChange(IDLING);
        } else {






            ASURA_ASSERT(false, "State \"IDLING\" is not valid - you cannot begin idling.");
            return false;
        } }
    default: {



        ASURA_ASSERT(false, "Unexpected state to commence idling from.");
        return false; }
    }
}













// match: 0x016A9330
bool Sniper2_Inventory_Item::RequestUsing(Sniper2_Inventory_Item::State eSourceState, const unsigned int uUsageType, const unsigned int uTransitionType)
{
    const Sniper2_Inventory_System &xParentSystem = GetParentSystem();

    if (!GetCanUseUsageType(uUsageType, uTransitionType) && xParentSystem.IsMaster())
    {
        return false;
    }
    else
    {
        bool bSuccess = false;


        switch (eSourceState)
        {
        case INACTIVE:
        case DEACTIVATING:
            {
                if (!m_bHasNewState || m_eNewState != IDLING)
                {
                    RequestActivation(true, 0u);
                }

                m_uPendingUsageType = uUsageType;
                m_uPendingTransitionType = uTransitionType;
                return true;
            }

        case ACTIVATING:
            {
                m_uPendingUsageType = uUsageType;
                m_uPendingTransitionType = uTransitionType;
                return true;
            }

        case BEGIN_IDLING:
        case END_USING:
            {
                m_uPendingUsageType = uUsageType;
                return true;
            }


        case IDLING:
            {
                ASURA_ASSERT((GetCurrentUsageType() == UT_NONE), "Usage-type has not been reset.");


                if (IsStateValid(END_IDLING))
                {
                    bSuccess = RequestStateChange(END_IDLING);
                }
                else if (IsStateValid(BEGIN_USING))
                {
                    bSuccess = RequestStateChange(BEGIN_USING);
                }
                else if (IsStateValid(USING))
                {
                    bSuccess = RequestStateChange(USING);
                }
                else
                {
                    ASURA_ASSERT(false, "State \"USING\" is not valid - you cannot begin usage.");
                }

                m_uCurrentUsageType = uUsageType;
                m_uPendingUsageType = UT_NONE;

                break;
            }






        case USING:
            {
                if (m_uCurrentUsageType != uUsageType)
                {

                    if (IsStateValid(END_USING))
                    {
                        bSuccess = RequestStateChange(END_USING);
                    }
                    else if (IsStateValid(BEGIN_IDLING))
                    {
                        bSuccess = RequestStateChange(BEGIN_IDLING);
                    }
                    else if (IsStateValid(IDLING))
                    {
                        bSuccess = RequestStateChange(IDLING);
                    }
                    else if (IsStateValid(END_IDLING))
                    {
                        bSuccess = RequestStateChange(END_IDLING);
                    }
                    else if (IsStateValid(BEGIN_USING))
                    {
                        bSuccess = RequestStateChange(BEGIN_USING);
                    }
                    else if (IsStateValid(USING))
                    {
                        bSuccess = RequestStateChange(USING);
                    }
                    else
                    {
                        ASURA_ASSERT(false, "State \"USING\" is not valid - you cannot begin usage.");
                    }

                    m_uPendingUsageType = uUsageType;
                }
                else
                {
                    bSuccess = true;
                    m_uPendingUsageType = UT_NONE;
                }
                break;
            }


        case END_IDLING:
        case BEGIN_USING:
            {
                break;
            }

        default:
            {
                ASURA_ASSERT(false, "Unexpected state to commence usage from.");
                return false;
            }
        }


        if (bSuccess)
        {

            if (xParentSystem.IsMaster() && !m_bForcingDestinationState)
            {
                Asura_Message *pxMessage = Asura_Network::CreateMessage(32835, sizeof(Sniper2_Message_InventoryItem_BeginUsing), 0, NULL);
                if (pxMessage != NULL)
                {
                    const unsigned int uOwnerGuid = xParentSystem.GetOwnerGuid();

                    Sniper2_Message_InventoryItem_BeginUsing *pxData = static_cast<Sniper2_Message_InventoryItem_BeginUsing *>(pxMessage->GetData());
                    if (pxData != NULL)
                    {
                        const unsigned int uGroupHash = m_xParentGroup.GetHash();

                        pxData->SetGroupHash(uGroupHash);
                        pxData->SetItemHash(m_uBlueprintHash);
                        pxData->SetTransitionType(uTransitionType);
                        pxData->SetUsageType(uUsageType);
                        pxData->SetQuantity(GetMessagedQuantity());
                    }

                    pxMessage->SetFromGuid(uOwnerGuid);
                    pxMessage->SetToGuid(uOwnerGuid);

                    Asura_Network::Send(pxMessage, true, true);
                }
            }


            m_eSourceState = eSourceState;
            m_eDestinationState = USING;

            m_uCurrentTransitionType = uTransitionType;
            return true;
        }
        else
        {
            return false;
        }
    }
}










// match: 0x016A9D40
bool Sniper2_Inventory_Item::RequestNextUsingState()
{
    State eCurrentState = GetCurrentState();


    ASURA_ASSERT((GetCurrentUsageType() != UT_NONE), "Usage-type has not been set.");
    ASURA_ASSERT((GetDestinationState() == USING), "Destination-state has not been set.");

    switch (eCurrentState) {
    case END_IDLING: {
        if (IsStateValid(BEGIN_USING)) {
            return RequestStateChange(BEGIN_USING);
        } else if (IsStateValid(USING)) {
            return RequestStateChange(USING);
        } else {








            ASURA_ASSERT(false, "State \"USING\" is not valid - you cannot begin usage.");
            return false;
        } }
    case BEGIN_USING: {
        if (IsStateValid(USING)) {
            return RequestStateChange(USING);
        } else {






            ASURA_ASSERT(false, "State \"USING\" is not valid - you cannot begin usage.");
            return false;
        } }
    default: {



        ASURA_ASSERT(false, "Unexpected state to commence usage from.");
        return false; }
    }
}













// match: 0x016AA090
bool Sniper2_Inventory_Item::RequestInactive(Sniper2_Inventory_Item::State eSourceState, const bool bInstant, const unsigned int uTransitionType)
{


    bool bSuccess = false;
    if (bInstant) {
        bSuccess = RequestStateChange(INACTIVE);
    } else {
        switch (eSourceState) {
        case BEGIN_USING: {
            if (IsStateValid(USING)) {
                bSuccess = RequestStateChange(USING);
                break;
            } }
        case USING: {
            if (IsStateValid(END_USING)) {
                bSuccess = RequestStateChange(END_USING);
                break;
            } else if (IsStateValid(BEGIN_IDLING)) {
                bSuccess = RequestStateChange(BEGIN_IDLING);
                break;
            } else if (IsStateValid(IDLING)) {
                bSuccess = RequestStateChange(IDLING);
                break;
            } }
        case IDLING: {
            if (IsStateValid(END_IDLING)) {
                bSuccess = RequestStateChange(END_IDLING);
            } else if (IsStateValid(DEACTIVATING)) {
                bSuccess = RequestStateChange(DEACTIVATING);
            } else if (IsStateValid(INACTIVE)) {
                bSuccess = RequestStateChange(INACTIVE);
            } else {
























                ASURA_ASSERT(false, "State \"INACTIVE\" is not valid - you cannot begin deactivating.");
            }
            break; }
        case ACTIVATING: {
            if (IsStateValid(IDLING)) {
                bSuccess = RequestStateChange(IDLING);
            } else if (IsStateValid(END_IDLING)) {
                bSuccess = RequestStateChange(END_IDLING);
            } else if (IsStateValid(DEACTIVATING)) {
                bSuccess = RequestStateChange(DEACTIVATING);
            } else if (IsStateValid(INACTIVE)) {
                bSuccess = RequestStateChange(INACTIVE);
            } else {












                ASURA_ASSERT(false, "State \"INACTIVE\" is not valid - you cannot begin deactivating.");
            }
            break; }
        case BEGIN_IDLING:
        case END_USING: {
            break; }
        default: {






            ASURA_ASSERTF(false, "Unexpected state to commence deactivation from (state %u, item 0x%08x)", eSourceState, GetItemBlueprintHash());
            break; }
        }
    }

    if (bSuccess) {
        m_eSourceState = eSourceState;
        m_eDestinationState = INACTIVE;
        m_uCurrentTransitionType = uTransitionType;
        return true;
    } else {
        return false;
    }
}
















// match: 0x016AA500
bool Sniper2_Inventory_Item::RequestNextInactiveState()
{


    State eCurrentState = GetCurrentState();
    switch (eCurrentState) {
    case END_IDLING:
    case END_USING: {
        if (IsStateValid(DEACTIVATING)) {
            return RequestStateChange(DEACTIVATING);
        } else if (IsStateValid(INACTIVE)) {
            return RequestStateChange(INACTIVE);
        } else {







            ASURA_ASSERT(false, "State \"INACTIVE\" is not valid - you cannot begin deactivating.");
            return false;
        } }
    case DEACTIVATING: {
        if (IsStateValid(INACTIVE)) {
            return RequestStateChange(INACTIVE);
        } else {






            ASURA_ASSERT(false, "State \"INACTIVE\" is not valid - you cannot begin deactivating.");
            return false;
        } }
    default: {



        ASURA_ASSERTF(false, "Unexpected state to progress deactivation from (state %u, item 0x%08x)", eCurrentState, GetItemBlueprintHash());
        return false; }
    }
}


// match: 0x016AA770
// Sniper2_Inventory_Item::ForceDestinationState
void Sniper2_Inventory_Item::ForceDestinationState()
{


    m_bForcingDestinationState = true;
    do {
        if (m_bHasNewState) {
            do {
                m_bHasNewState = false;
                m_fTimeInState = 0.0f;
                OnStateChange(m_eCurrentState, m_eNewState);
                if (!m_bHasNewState) {
                    m_ePreviousState = m_eCurrentState;
                    m_eCurrentState = m_eNewState;
                }
            } while (m_bHasNewState);
        }

        if (GetParentSystem().IsServerSide()) {
            SkipServerState();
        } else if (GetParentSystem().IsClientSide()) {
            SkipClientState();
        } else {














            ASURA_ASSERT(false, "Cannot find either client or server for this inventory-item.");
        }
    } while (m_bHasNewState);
    m_bForcingDestinationState = false;
}











// match: 0x016AAA30
// Sniper2_Inventory_Item::Sniper2_Inventory_Item
Sniper2_Inventory_Item::Sniper2_Inventory_Item(Sniper2InventoryItemType eType, Sniper2_Inventory_Group &xParentGroup, const unsigned int uBlueprintHash)
    : m_xParentGroup(xParentGroup)
    , m_uBlueprintHash(uBlueprintHash)
    , m_uEntityGuid(999u)
    , m_uPriority(0u)
    , m_uCommonItemHash(0u)
    , m_uAttachmentHash(0u)
    , m_uInitialAttachMarker(0u)
    , m_uHUDImage_Hash(0u)
    , m_eWeaponType(SNIPER2_WT_UNSET)
    , m_wszName(NULL)
    , m_uSubTypeBlueprintHash(0u)
    , m_uCurrentQuantity(1u)
    , m_uMaxQuantity(1u)
    , m_bUnlimited(false)
    , m_eItemType(eType)
    , m_fLastMessageTimestamp(0.0f)
    , m_fLastAttachmentMessageTimestamp(0.0f)
    , m_uValidStateBits(0u)
    , m_fTimeInState(0.0f)
    , m_uGeneralFlags(0u)
    , m_uStateFlags(0u)
    , m_uUsageFlags(0u)
{
    SetStateAsValid(INACTIVE);
    SetStateAsValid(IDLING);
    if (uBlueprintHash != 0u) {
        if (xParentGroup.AddItem(uBlueprintHash, this)) {
            m_uBlueprintHash = uBlueprintHash;
        }
    }
}











// match: 0x016AB2C0
// Sniper2_Inventory_Item::~Sniper2_Inventory_Item
Sniper2_Inventory_Item::~Sniper2_Inventory_Item()
{
}
// match: 0x016AB300
// Sniper2_Inventory_Item::Shutdown
void Sniper2_Inventory_Item::Shutdown()
{
    Sniper2_ClientEntity_PhysicalObject *pxClient = GetParentSystem().GetParentClient();
    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = (pxClient != NULL) ? pxClient->GetAttachmentManager() : NULL;
    if (pxAttachmentManager != NULL) {
        DetachItem(*pxAttachmentManager);
    }
}
// match: 0x016AB410
// Sniper2_Inventory_Item::InitialiseFromBlueprint
void Sniper2_Inventory_Item::InitialiseFromBlueprint()
{
    const Asura_Blueprint *pxBlueprint = GetBlueprint();
    if (pxBlueprint != NULL) {
        m_uAttachmentHash = pxBlueprint->GetParameterAsHash(0x8AF75923, 0u);
        m_uMaxQuantity = Asura_Maths::FloatToInt(pxBlueprint->GetParameterAsFloat(0x28B065EF, 1.0f));
        m_uCurrentQuantity = Asura_Maths::FloatToInt(pxBlueprint->GetParameterAsFloat(0x1A7037CF, 1.0f));
        m_eWeaponType = static_cast<SNIPER2_WEAPON_TYPE>(pxBlueprint->GetParameterAsInt(0x51DDE356, 0));
        m_uHUDImage_Hash = pxBlueprint->GetParameterAsHash(0x8B16AD2F, 0u);
        m_uPriority = pxBlueprint->GetParameterAsUInt(0xBA8879A4, 0u);
    } else {




        ASURA_ASSERTF(false, "Sniper2_Inventory_Item::InitialiseFromBlueprint - could not find blueprint %u to initialise from.", GetItemBlueprintHash());
    }
}



// match: 0x016AB650
Sniper2_Inventory_Item *Sniper2_Inventory_Item::CreateItemFromBlueprint(unsigned int uBPHash, Sniper2_Inventory_Group &xGroup)
{


    Sniper2_Inventory_Item *pxItem = NULL;
    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x2D6282F8, uBPHash);
    if (pxBlueprint != NULL) {
        SNIPER2_WEAPON_TYPE eWeaponType = static_cast<SNIPER2_WEAPON_TYPE>(pxBlueprint->GetParameterAsInt(0x51DDE356, 0));
        switch (eWeaponType) {
        case SNIPER2_WT_UNSET: {



            pxItem = new Sniper2_InventoryItem_Health(xGroup, uBPHash);
            break; }
        case SNIPER2_WT_RPG:
        case SNIPER2_WT_GRENADE:
        case SNIPER2_WT_ROCK: {


            pxItem = new Sniper2_InventoryItem_Projectile(xGroup, uBPHash);
            break; }
        case SNIPER2_WT_TRIPMINE: {


            pxItem = new Sniper2_InventoryItem_TripMine(xGroup, uBPHash);
            break; }
        case SNIPER2_WT_MINE:
        case SNIPER2_WT_TNT: {


            pxItem = new Sniper2_InventoryItem_Trap(xGroup, uBPHash);
            break; }
        default: {


            ASURA_ASSERT(0, "item has unexpected weapon type");
            break; }
        }
    }

    if (pxItem != NULL) {
        pxItem->InitialiseFromBlueprint();
    }
    return pxItem;
}








// match: 0x016AB990
// Sniper2_Inventory_Item::ReadFromChunkStream
void Sniper2_Inventory_Item::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{


    unsigned int uVersion;
    unsigned int uGarbage;
    xStream >> uVersion;
    if (uVersion == 6u) {
        xStream >> m_uSubTypeBlueprintHash;
        xStream >> m_uCurrentQuantity;
        xStream >> m_uMaxQuantity;
        xStream >> m_bUnlimited;
    } else if (uVersion == 5u) {
        xStream >> m_uSubTypeBlueprintHash;
        xStream >> m_uCurrentQuantity;
        xStream >> m_uMaxQuantity;
    } else if (uVersion == 4u) {
        float fTemp;
        xStream >> m_uSubTypeBlueprintHash;
        xStream >> fTemp;
        m_uCurrentQuantity = Asura_Maths::FloatToInt(fTemp);
        xStream >> fTemp;
        m_uMaxQuantity = Asura_Maths::FloatToInt(fTemp);
    } else if (uVersion == 3u) {
        float fTemp;
        xStream >> m_uSubTypeBlueprintHash;
        xStream >> uGarbage;
        xStream >> fTemp;
        m_uCurrentQuantity = Asura_Maths::FloatToInt(fTemp);
        xStream >> fTemp;
        m_uMaxQuantity = Asura_Maths::FloatToInt(fTemp);
    } else {









        ASURA_ASSERTF(false, "Sniper2_Inventory_Item::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }
}









// match: 0x016ABC80
// Sniper2_Inventory_Item::WriteToChunkStream
void Sniper2_Inventory_Item::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 6u;
    xStream << m_uSubTypeBlueprintHash;
    xStream << m_uCurrentQuantity;
    xStream << m_uMaxQuantity;
    xStream << m_bUnlimited;
}

// match: 0x016ABD20
// Sniper2_Inventory_Item::ReadFromClientCreateStream
void Sniper2_Inventory_Item::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream)
{
    unsigned int uUsageType;
    xStream >> uUsageType;
    xStream >> m_uSubTypeBlueprintHash;
    xStream >> m_uCurrentQuantity;
    xStream >> m_uMaxQuantity;
    xStream >> m_bUnlimited;

    if (uUsageType != 0u) {
        RequestUsing(INACTIVE, uUsageType, 0u);
    }
}
// match: 0x016ABE20
// Sniper2_Inventory_Item::WriteToClientCreateStream
void Sniper2_Inventory_Item::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    xStream << GetCurrentUsageType();
    xStream << m_uSubTypeBlueprintHash;
    xStream << m_uCurrentQuantity;
    xStream << m_uMaxQuantity;
    xStream << m_bUnlimited;
}





// match: 0x016ABED0
// Sniper2_Inventory_Item::RequestBeginUsage
bool Sniper2_Inventory_Item::RequestBeginUsage(const unsigned int uUsageType, const unsigned int uTransitionType)
{


    const Sniper2_Inventory_System &xParentSystem = m_xParentGroup.GetParentSystem();
    if (xParentSystem.IsMaster()) {
        return RequestUsing(uUsageType, uTransitionType);
    } else if (xParentSystem.IsServerSide()) {
        if (!m_bForcingDestinationState) {
            Asura_Message *pxMessage = Asura_Network::CreateMessage(32837, sizeof(Sniper2_Message_InventoryItem_RequestBeginUsage), 0, NULL);
            if (pxMessage != NULL) {
                const unsigned int uOwnerGuid = xParentSystem.GetOwnerGuid();
                Sniper2_Message_InventoryItem_RequestBeginUsage *pxData = static_cast<Sniper2_Message_InventoryItem_RequestBeginUsage *>(pxMessage->GetData());
                if (pxData != NULL) {
                    const unsigned int uGroupHash = m_xParentGroup.GetHash();
                    pxData->SetGroupHash(uGroupHash);
                    pxData->SetItemHash(m_uBlueprintHash);
                    pxData->SetUsageType(uUsageType);
                    pxData->SetTransitionType(uTransitionType);
                }
                pxMessage->SetFromGuid(uOwnerGuid);
                pxMessage->SetToGuid(2u);
                Asura_Network::Send(pxMessage, true, true);
            }
        }
        return true;
    } else {















        ASURA_ASSERT(false, "Cannot request begin-usage of an inventory-item from a client-side slave.");
        return false;
    }
}








// match: 0x016AC2C0
// Sniper2_Inventory_Item::RequestEndUsage
bool Sniper2_Inventory_Item::RequestEndUsage(const bool bInstant, const unsigned int uTransitionType)
{


    const Sniper2_Inventory_System &xParentSystem = m_xParentGroup.GetParentSystem();
    if (xParentSystem.IsMaster()) {
        return RequestIdling(bInstant, uTransitionType);
    } else if (xParentSystem.IsServerSide()) {
        if (!m_bForcingDestinationState) {
            Asura_Message *pxMessage = Asura_Network::CreateMessage(32838, sizeof(Sniper2_Message_InventoryItem_RequestEndUsage), 0, NULL);
            if (pxMessage != NULL) {
                const unsigned int uOwnerGuid = xParentSystem.GetOwnerGuid();
                Sniper2_Message_InventoryItem_RequestEndUsage *pxData = static_cast<Sniper2_Message_InventoryItem_RequestEndUsage *>(pxMessage->GetData());
                if (pxData != NULL) {
                    const unsigned int uGroupHash = m_xParentGroup.GetHash();
                    pxData->SetGroupHash(uGroupHash);
                    pxData->SetItemHash(m_uBlueprintHash);
                    pxData->SetTransitionType(uTransitionType);
                    pxData->SetInstant(bInstant);
                }
                pxMessage->SetFromGuid(uOwnerGuid);
                pxMessage->SetToGuid(2u);
                Asura_Network::Send(pxMessage, true, true);
            }
        }
        return true;
    } else {















        ASURA_ASSERT(false, "Cannot request end-usage of an inventory-item from a client-side slave.");
        return false;
    }
}







// match: 0x016AC680
bool Sniper2_Inventory_Item::RequestActivation(const bool bInstant, const unsigned int uTransitionType)
{


    switch (m_eCurrentState) {
    case INACTIVE:
    case DEACTIVATING: {
        return RequestIdling(bInstant, uTransitionType); }
    case ACTIVATING:
    case BEGIN_IDLING:
    case IDLING:
    case END_IDLING:
    case BEGIN_USING:
    case USING:
    case END_USING: {
        if (m_eDestinationState == INACTIVE) {
            if (GetCanUseIdling(bInstant, uTransitionType)) {
                m_eDestinationState = IDLING;
            }
            return true;
        } else {
            return true;
        } }
    default: {











        ASURA_ASSERT(false, "Unexpected state found during activation.");
        return false; }
    }
}












// match: 0x016AC810
bool Sniper2_Inventory_Item::RequestDeactivation(const bool bInstant, const unsigned int uTransitionType)
{


    switch (m_eCurrentState) {
    case INACTIVE: {
        if (m_bHasNewState) {
            m_bHasNewState = false;
            m_eNewState = m_eCurrentState;
        }
        if (m_xParentGroup.GetCurrentItem() == GetItemBlueprintHash() &&
            !m_xParentGroup.IsAnyItemActive()) {
            m_xParentGroup.FakeActivate();
        }

        return true; }
    case DEACTIVATING: {
        if (m_bHasNewState) {




            ASURA_ASSERT(false, "Inventory-item deactivation is requested on the same frame as activation");
            return false;
        } else {
            return true;
        } }
    case ACTIVATING:
    case BEGIN_IDLING:
    case IDLING:
    case END_IDLING:
    case BEGIN_USING:
    case USING:
    case END_USING: {
        return RequestInactive(bInstant, uTransitionType); }
    default: {








        ASURA_ASSERT(false, "Unexpected state found during deactivation.");
        return false; }
    }
}










// match: 0x016ACB20
// Sniper2_Inventory_Item::HandleMessage
bool Sniper2_Inventory_Item::HandleMessage(const Asura_Message *pxMessage)
{
    const Sniper2_Inventory_System &xParentSystem = GetParentSystem();
    const unsigned int uMessageID = pxMessage->GetMsgID();
    switch (uMessageID) {
    case 32836:
        if (m_fLastMessageTimestamp > pxMessage->GetSentTime()) {
            return true;
        }
        if (xParentSystem.IsSlave()) {
            const Sniper2_Message_InventoryItem_BeginIdling *pxData = static_cast<const Sniper2_Message_InventoryItem_BeginIdling *>(pxMessage->GetData());
            if (pxData != NULL) {
                const unsigned int uTransitionType = pxData->GetTransitionType();
                RequestIdling(false, uTransitionType);
                SetMessagedQuantity(pxData->GetQuantity());
            }
            m_fLastMessageTimestamp = pxMessage->GetSentTime();
        }
        if (xParentSystem.IsServerSide()) {
            const unsigned int uOwnerGuid = xParentSystem.GetOwnerGuid();
            Asura_Network::Forward(pxMessage, 2u, uOwnerGuid, false, false);
        }
        return true;
    case 32835:
        if (m_fLastMessageTimestamp > pxMessage->GetSentTime()) {
            return true;
        }
        if (xParentSystem.IsSlave()) {
            const Sniper2_Message_InventoryItem_BeginUsing *pxData = static_cast<const Sniper2_Message_InventoryItem_BeginUsing *>(pxMessage->GetData());
            if (pxData != NULL) {
                const unsigned int uTransitionType = pxData->GetTransitionType();
                const unsigned int uUsageType = pxData->GetUsageType();
                RequestUsing(uUsageType, uTransitionType);
                SetMessagedQuantity(pxData->GetQuantity());
            }
            m_fLastMessageTimestamp = pxMessage->GetSentTime();
        }
        if (xParentSystem.IsServerSide()) {
            const unsigned int uOwnerGuid = xParentSystem.GetOwnerGuid();
            Asura_Network::Forward(pxMessage, 2u, uOwnerGuid, false, false);
        }
        return true;
    case 32837:
        if (m_fLastMessageTimestamp > pxMessage->GetSentTime()) {
            return true;
        }
        if (xParentSystem.IsMaster()) {
            const Sniper2_Message_InventoryItem_RequestBeginUsage *pxData = static_cast<const Sniper2_Message_InventoryItem_RequestBeginUsage *>(pxMessage->GetData());
            if (pxData != NULL) {
                const unsigned int uUsageType = pxData->GetUsageType();
                const unsigned int uTransitionType = pxData->GetTransitionType();
                RequestBeginUsage(uUsageType, uTransitionType);
            }
            m_fLastMessageTimestamp = pxMessage->GetSentTime();
        }
        return true;
    case 32838:
        if (m_fLastMessageTimestamp > pxMessage->GetSentTime()) {
            return true;
        }
        if (xParentSystem.IsMaster()) {
            const Sniper2_Message_InventoryItem_RequestEndUsage *pxData = static_cast<const Sniper2_Message_InventoryItem_RequestEndUsage *>(pxMessage->GetData());
            if (pxData != NULL) {
                const unsigned int uTransitionType = pxData->GetTransitionType();
                RequestEndUsage(pxData->IsInstant(), uTransitionType);
            }
            m_fLastMessageTimestamp = pxMessage->GetSentTime();
        }
        return true;
    case 32851:
        SetUnlimited(false);
        SetCurrentQuantity(0u);
        return true;
    case 32844:
        return true;
    case 32845:
        return true;
    default:
        return false;
    }
}

















































































































// match: 0x016AD220
// Sniper2_Inventory_Item::Update
void Sniper2_Inventory_Item::Update()
{


    do {
        if (m_bHasNewState) {
            do {
                m_bHasNewState = false;
                m_fTimeInState = 0.0f;
                OnStateChange(m_eCurrentState, m_eNewState);
                if (!m_bHasNewState) {
                    m_ePreviousState = m_eCurrentState;
                    m_eCurrentState = m_eNewState;
                }
            } while (m_bHasNewState);
        } else {
            m_fTimeInState += Asura_Timers::GetGameTimeSlice();
        }

        if (GetParentSystem().IsServerSide()) {
            UpdateServerState();
        } else if (GetParentSystem().IsClientSide()) {
            UpdateClientState();
        } else {















            ASURA_ASSERT(false, "Cannot find either client or server for this inventory-item.");
        }
    } while (m_bHasNewState);
}








// match: 0x016AD470
// Sniper2_Inventory_Item::GetParentSystem
Sniper2_Inventory_System &Sniper2_Inventory_Item::GetParentSystem() const
{
    return m_xParentGroup.GetParentSystem();
}









// match: 0x016AD4D0
// Sniper2_Inventory_Item::IsSelectable
bool Sniper2_Inventory_Item::IsSelectable() const
{
    return !IsEmpty();
}

// match: 0x016AD540
// Sniper2_Inventory_Item::GetCanUseUsageType
bool Sniper2_Inventory_Item::GetCanUseUsageType(const unsigned int uUsageType, const unsigned int uTransitionType) const
{
    if (IsUsing(false)) {
        return false;
    }

    const Sniper2_ClientEntity_Actor *pxClient = GetParentSystem().GetParentClientActor();
    if (pxClient != NULL) {
        const Asura_Movement_System *pxMovementSystem = pxClient->GetMovementSystem();
        return (pxMovementSystem == NULL || !pxMovementSystem->IsMoveInProgress() || pxClient->DoesMoveAllowWeaponUsage());
    }
    return true;
}







// match: 0x016AD650
// Sniper2_Inventory_Item::GetBlueprint
const Asura_Blueprint *Sniper2_Inventory_Item::GetBlueprint() const
{
    return Asura_Blueprint_System::GetBlueprintByHashID(0x2D6282F8, GetItemBlueprintHash());
}
// match: 0x016AD6B0
// Sniper2_Inventory_Item::GetItemName
const wchar_t *Sniper2_Inventory_Item::GetItemName() const
{
    if (m_wszName != NULL) {
        return m_wszName;
    }
    const_cast<Sniper2_Inventory_Item *>(this)->m_wszName = Sniper2_Inventory_Item::GetItemName(GetBlueprint());
    if (m_wszName != NULL) {
        return m_wszName;
    }
    const_cast<Sniper2_Inventory_Item *>(this)->m_wszName = L"????";
    return m_wszName;
}



// match: 0x016AD770
// Sniper2_Inventory_Item::GetItemName
const wchar_t *Sniper2_Inventory_Item::GetItemName(const Asura_Blueprint *pxBP)
{
    if (pxBP != NULL) {
        unsigned int uNameHash = pxBP->GetParameterAsHash(0x7D3E1FD, 0u);
        for (Asura_ResourceSet_ConstIterator<Asura_HashedLocalisedText_Page, unsigned int, 4> xIterator(Asura_HashedLocalisedText::GetPageContainer()); !xIterator.Done(); xIterator.Next()) {
            const Asura_HashedLocalisedText_Page *pxPage = xIterator.GetCurrent();
            if (pxPage != NULL) {
                if (pxPage->IsValidString(uNameHash)) {
                    return pxPage->GetString(uNameHash);
                }
            }
        }
    }
    return NULL;
}





// match: 0x016AD880
// Sniper2_Inventory_Item::GetPickupBlueprintHash
unsigned int Sniper2_Inventory_Item::GetPickupBlueprintHash() const
{
    Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xFE9347E4, m_uBlueprintHash);
    if (pxBlueprint != NULL) {
        Asura_Value xValue;
        if (pxBlueprint->GetParameterValueByHashID(0xC5150A7C, xValue)) {
            return xValue.GetHashIDValue();
        } else {
            return 0u;
        }
    } else {







        ASURA_ASSERT(false, "Inventory item has no blueprint hash!");
        return 0u;
    }
}
// match: 0x016ADA00
// Sniper2_Inventory_Item::AttachItem
void Sniper2_Inventory_Item::AttachItem(unsigned int uBPHash, Asura_PhysicalObject_AttachmentManager &xAttachmentManager)
{
    const Asura_Blueprint *pxAttachBP = Asura_Blueprint_System::GetBlueprintByHashID(uBPHash, m_uAttachmentHash);
    if (pxAttachBP != NULL) {
        xAttachmentManager.AddAttachment(pxAttachBP, 0u, 0u, 0u);
        xAttachmentManager.ChangeAttachmentState(m_uAttachmentHash, Asura_ContainerState::GetOnStateHash(), 0u);
        m_uInitialAttachMarker = xAttachmentManager.GetAttachmentMarkerID(m_uAttachmentHash);
    }
}
// match: 0x016ADAD0
// Sniper2_Inventory_Item::ChangeItemLocation
void Sniper2_Inventory_Item::ChangeItemLocation(const unsigned int uNewMarkerPointID)
{
    Sniper2_Inventory_System &xParentSystem = GetParentSystem();
    Sniper2_ClientEntity_PhysicalObject *pxClient = xParentSystem.GetParentClient();
    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = (pxClient != NULL) ? pxClient->GetAttachmentManager() : NULL;
    if (pxAttachmentManager != NULL) {
        if (IsItemAttached()) {
            pxAttachmentManager->MoveAttachment(m_uAttachmentHash, uNewMarkerPointID, 0u);
        }
    }
}
// match: 0x016ADBB0
// Sniper2_Inventory_Item::GetItemCurrentLocation
unsigned int Sniper2_Inventory_Item::GetItemCurrentLocation() const
{
    const Sniper2_Inventory_System &xParentSystem = GetParentSystem();
    Sniper2_ClientEntity_PhysicalObject *pxClient = xParentSystem.GetParentClient();
    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = (pxClient != NULL) ? pxClient->GetAttachmentManager() : NULL;
    if (pxAttachmentManager != NULL) {
        if (IsItemAttached()) {
            return pxAttachmentManager->GetAttachmentMarkerID(m_uAttachmentHash);
        } else {
            return 0u;
        }
    } else {
        return 0u;
    }
}





// match: 0x016ADC90
// Sniper2_Inventory_Item::DetachItem
void Sniper2_Inventory_Item::DetachItem(Asura_PhysicalObject_AttachmentManager &xAttachmentManager)
{
    xAttachmentManager.DestroyAttachment(m_uAttachmentHash);
    m_uInitialAttachMarker = 0u;
}
// match: 0x016ADD00
// Sniper2_Inventory_Item::IsItemAttached
bool Sniper2_Inventory_Item::IsItemAttached() const
{
    const Sniper2_Inventory_System &xParentSystem = GetParentSystem();
    Sniper2_ClientEntity_PhysicalObject *pxClient = xParentSystem.GetParentClient();
    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = (pxClient != NULL) ? pxClient->GetAttachmentManager() : NULL;
    if (pxAttachmentManager != NULL) {
        if (pxAttachmentManager->DoesAttachmentExist(m_uAttachmentHash)) {
            return true;
        }
    }
    return false;
}

// match: 0x016ADDD0
// Sniper2_Inventory_Item::IsIdling
bool Sniper2_Inventory_Item::IsIdling(Sniper2_Inventory_Item::State eState, const bool bFullyIdling) const
{
    if (bFullyIdling) {
        if (eState == IDLING && m_eDestinationState == IDLING) {
            return true;
        }
    } else {
        if (eState == BEGIN_IDLING || eState == IDLING || eState == END_IDLING || m_eDestinationState == IDLING) {
            return true;
        }
        if (m_eSourceState == IDLING && m_eCurrentState != USING && m_eCurrentState != INACTIVE) {
            return true;
        }
    }
    return false;
}





// match: 0x016ADEB0
// Sniper2_Inventory_Item::IsUsing
bool Sniper2_Inventory_Item::IsUsing(Sniper2_Inventory_Item::State eState, const bool bFullyUsing) const
{
    if (bFullyUsing) {
        if (eState == USING && m_eDestinationState == USING) {
            return true;
        }
    } else {
        if (eState == BEGIN_USING || eState == USING || eState == END_USING || m_eDestinationState == USING) {
            return true;
        }
        if (m_eSourceState == USING && m_eCurrentState != IDLING && m_eCurrentState != INACTIVE) {
            return true;
        }
    }
    return false;
}












// match: 0x016ADF90
// Sniper2_Inventory_Item::DecreaseQuantity
unsigned int Sniper2_Inventory_Item::DecreaseQuantity(const unsigned int uQuantity)
{
    if (GetCurrentQuantity() > uQuantity) {
        SetCurrentQuantity(GetCurrentQuantity() - uQuantity);
    } else {
        SetCurrentQuantity(0u);
    }
    return GetCurrentQuantity();
}














// match: 0x016AE080
// Sniper2_Inventory_Item::IncreaseQuantity
unsigned int Sniper2_Inventory_Item::IncreaseQuantity(const unsigned int uQuantity)
{
    SetCurrentQuantity(Asura_Maths::Min<unsigned int>(GetCurrentQuantity() + uQuantity, m_uMaxQuantity));
    return GetCurrentQuantity();
}


// match: 0x016AE150
// Sniper2_Inventory_Item::IncreaseQuantityFromPickup
unsigned int Sniper2_Inventory_Item::IncreaseQuantityFromPickup(const unsigned int uQuantity, const bool bFillGun)
{
    unsigned int uOldQuantity = GetCurrentQuantity();
    SetCurrentQuantity(Asura_Maths::Min<unsigned int>(uOldQuantity + uQuantity, m_uMaxQuantity));
    return GetCurrentQuantity() - uOldQuantity;
}

// match: 0x016AE220
// Sniper2_Inventory_Item::CanIncreaseFromPickup
bool Sniper2_Inventory_Item::CanIncreaseFromPickup(const bool bFillGun)
{
    return !IsFull();
}
// match: 0x016AE2A0
// Sniper2_Inventory_Item::GetCurrentQuantity
unsigned int Sniper2_Inventory_Item::GetCurrentQuantity() const
{
    if (m_bUnlimited) {
        return m_uMaxQuantity;
    }
    return m_uCurrentQuantity;
}
// match: 0x016AE300
// Sniper2_Inventory_Item::SetCurrentQuantity
void Sniper2_Inventory_Item::SetCurrentQuantity(const unsigned int uQuantity)
{
    if (!m_bUnlimited) {
        m_uCurrentQuantity = uQuantity;
    }
}
// match: 0x016AE350
// Sniper2_Inventory_Item::IsEmpty
bool Sniper2_Inventory_Item::IsEmpty() const
{
    return GetCurrentQuantity() <= 0u;
}
// match: 0x016AE3C0
// Sniper2_Inventory_Item::IsFull
bool Sniper2_Inventory_Item::IsFull() const
{
    return GetCurrentQuantity() >= m_uMaxQuantity;
}
