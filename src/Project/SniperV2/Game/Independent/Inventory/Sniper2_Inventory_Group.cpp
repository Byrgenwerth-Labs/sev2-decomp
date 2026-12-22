#include "Inventory/Sniper2_Inventory_Group.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Timers.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/Sniper2_Messages.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Sniper2_InventoryItem_Messages.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"




















































// match: 0x016A1F40
void Sniper2_Inventory_Group::OnStateChange(const unsigned int uOldState, const unsigned int uNewState)
{
    switch (uNewState) {

    case NO_ITEM_ACTIVE: {

        const bool bWasActive = uOldState == ITEM_ACTIVE;

        if (bWasActive) {

            Sniper2_Inventory_Item *pxCurrentItem = GetItem(m_uCurrentItemHash);

            if (pxCurrentItem != NULL) {

                pxCurrentItem->RequestDeactivation(true, Sniper2_Inventory_Item::TT_NONE);
            }
        }

        m_uLastUsedItemHash = m_uCurrentItemHash;
        m_uCurrentItemHash = m_uPendingItemHash;
        m_uPendingItemHash = 0;
        break;
    }
    case DEACTIVATING_CURRENT_ITEM: {


        Sniper2_Inventory_Item *pxCurrentItem = GetItem(m_uCurrentItemHash);

        if (pxCurrentItem != NULL) {

            pxCurrentItem->RequestDeactivation(false, Sniper2_Inventory_Item::TT_NONE);
        }
        break;
    }
    case SWAP_PENDING_ITEM_TO_CURRENT_ITEM: {


        m_uLastUsedItemHash = m_uCurrentItemHash;
        m_uCurrentItemHash = m_uPendingItemHash;
        m_uPendingItemHash = 0;
        break;
    }
    case ACTIVATING_CURRENT_ITEM: {


        if (m_uCurrentItemHash == 0) {

            m_uCurrentItemHash = m_uPendingItemHash;
            m_uPendingItemHash = 0;
        }

        Sniper2_Inventory_Item *pxCurrentItem = GetItem(m_uCurrentItemHash);

        if (pxCurrentItem != NULL) {

            pxCurrentItem->RequestActivation(false, Sniper2_Inventory_Item::TT_NONE);
        }
        break;
    }
    case ITEM_ACTIVE: {


        const bool bWasInactive = uOldState == NO_ITEM_ACTIVE;

        if (bWasInactive) {

            Sniper2_Inventory_Item *pxCurrentItem = GetItem(m_uCurrentItemHash);

            if (pxCurrentItem != NULL) {

                pxCurrentItem->RequestActivation(true, Sniper2_Inventory_Item::TT_NONE);
            }
        }


        ASURA_ASSERT(m_uPendingItemHash == ASURA_HASH_ID_UNSET, "Item becoming active with a pending item still set, cancelling.");
        m_uPendingItemHash = 0;
        break;
    }
    default: {


        ASURA_ASSERT(false, "Unexpected state to change inventory-group to.");
    }
    }

}








// match: 0x016A2220
bool Sniper2_Inventory_Group::RequestStateChange(Sniper2_Inventory_Group::State eNewState)
{
    m_eNewState = eNewState;
    m_bHasNewState = true;
    return true;
}










// match: 0x016A2280
bool Sniper2_Inventory_Group::IsItemSelectable(const unsigned int uHash, bool bRequestDirectSelectOverride) const
{
    const Sniper2_Inventory_Item *pxItem = GetItem(uHash);

    if (pxItem == NULL) {

        return false;

    } else if (m_bAllowSelectionOfEmptyItems) {

        return true;

    } else {

        return pxItem->IsSelectable();
    }
}


// match: 0x016A2320
Sniper2_Inventory_Item *Sniper2_Inventory_Group::FindItemByBlueprintHash(unsigned int uBlueprintHash) const
{
    Asura_TemplateHashTree_ConstIterator<Sniper2_Inventory_Item *> xIt(m_xItemTree);
    for (; !xIt.Done(); xIt.Next()) {

        Sniper2_Inventory_Item *pxItem = *xIt.GetCurrent();


        unsigned int uItBlueprintHash = pxItem->GetItemBlueprintHash();

        if (uItBlueprintHash == uBlueprintHash) {

            return pxItem;
        }
    }
    return NULL;
}









// match: 0x016A2440
bool Sniper2_Inventory_Group::IsPriorityGreaterThan(const unsigned int uPriority1, const unsigned int uHash1, const unsigned int uPriority2, const unsigned int uHash2)
{
    return uPriority1 > uPriority2 || uPriority1 == uPriority2 && uHash1 > uHash2;
}













// match: 0x016A24B0
bool Sniper2_Inventory_Group::IsPriorityLessThan(const unsigned int uPriority1, const unsigned int uHash1, const unsigned int uPriority2, const unsigned int uHash2)
{
    return uPriority1 < uPriority2 || uPriority1 == uPriority2 && uHash1 < uHash2;
}




























// match: 0x016A2520
Sniper2_Inventory_Group::Sniper2_Inventory_Group(Sniper2_Inventory_System &xParentSystem, unsigned int uHash, Sniper2_Inventory_Group::GroupType eType)
    : m_xParentSystem(xParentSystem), m_uHashID(uHash), m_fTweenDuration(0.0f), m_uLastUsedItemHash(0), m_uCurrentItemHash(0), m_uPendingItemHash(0), m_uDefaultItemHash(0), m_ePreviousState(NO_ITEM_ACTIVE), m_eCurrentState(NO_ITEM_ACTIVE), m_eNewState(NO_ITEM_ACTIVE), m_eGroupType(eType), m_uFlags(0), m_bSentClientCreate(false), m_fTimeInState(0.0f)
{

    xParentSystem.AddGroup(m_uHashID, this);
}










// match: 0x016A2870
Sniper2_Inventory_Group::~Sniper2_Inventory_Group()
{
    Asura_TemplateHashTree_Iterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);

    while (!xIterator.Done()) {

        Sniper2_Inventory_Item **ppxCurrentItem = xIterator.GetCurrent();
        Sniper2_Inventory_Item *pxCurrentItem = ppxCurrentItem == NULL ? NULL : *ppxCurrentItem;

        delete pxCurrentItem;
        xIterator.Next();
    }
}










// match: 0x016A2A90
bool Sniper2_Inventory_Group::AddItem(const unsigned int uHash, Sniper2_Inventory_Item *pxNewItem)
{
    Sniper2_Inventory_Item **ppxItem = m_xItemTree.AddNode(uHash);


    if (ppxItem == NULL) {

        ASURA_ASSERT(false, "Cannot add item to inventory group - its already there.");
        return false;

    } else {

        *ppxItem = pxNewItem;

        return true;
    }
}










// match: 0x016A2B70
bool Sniper2_Inventory_Group::DestroyItemIfExists(const unsigned int uHash)
{
    Sniper2_Inventory_Item **ppxItem = m_xItemTree.GetDataByHash(uHash, true);
    Sniper2_Inventory_Item *pxItem = ppxItem == NULL ? NULL : *ppxItem;


    if (pxItem == NULL) {

        return false;

    } else {

        delete pxItem;
        return m_xItemTree.DeleteNodeByHash(uHash);
    }
}










// match: 0x016A2C90
void Sniper2_Inventory_Group::DestroyAllItems()
{
    Asura_TemplateHashTree_Iterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);

    while (!xIterator.Done()) {

        Sniper2_Inventory_Item **ppxItem = xIterator.GetCurrent();
        Sniper2_Inventory_Item *pxItem = ppxItem == NULL ? NULL : *ppxItem;

        delete pxItem;
        xIterator.Next();
    }
    m_xItemTree.Reset();
}










// match: 0x016A2E00
void Sniper2_Inventory_Group::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion == uCURRENT_CHUNK_VERSION) {


        unsigned int uNumItems;
        xStream >> uNumItems;
        unsigned int uCurrentItemHash;
        xStream >> uCurrentItemHash;

        xStream >> m_uDefaultItemHash;

        int iItemType = NUM_SNIPER2_INVENTORYITEMTYPES;
        unsigned int uBlueprintHash = 0;
        for (unsigned int u = 0; u < uNumItems; ++u) {

            xStream >> iItemType;
            xStream >> uBlueprintHash;


            if (iItemType == SNIPER2_INVENTORYITEMTYPE_SCOPEDRIFLE) {

                iItemType = SNIPER2_INVENTORYITEMTYPE_WEAPON_RANGED;
            }

            Sniper2_Inventory_Item *pxItem = GetItem(uBlueprintHash);
            if (pxItem == NULL) {

                CreateItemFromType(iItemType, uBlueprintHash);
            }

            pxItem = GetItem(uBlueprintHash);
            if (pxItem != NULL) {

                pxItem->ReadFromChunkStream(xStream);

            } else {




                ASURA_ASSERT(false, "Sniper2_Inventory_Item::ReadFromChunkStream - unable to create item");
            }
        }

        SetCurrentItem(uCurrentItemHash, true);
    }
    else {

        ASURA_ASSERTF(false, "Sniper2_Inventory_Group::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }
}










// match: 0x016A3130
void Sniper2_Inventory_Group::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    xStream << GetNumItems();

    unsigned int uItemHash = m_uPendingItemHash ? m_uPendingItemHash : m_uCurrentItemHash;
    xStream << uItemHash;

    xStream << m_uDefaultItemHash;

    Asura_TemplateHashTree_ConstIterator<Sniper2_Inventory_Item *> xIt(m_xItemTree);
    while (!xIt.Done()) {

        Sniper2_Inventory_Item *const *ppxItem = xIt.GetCurrent();
        Sniper2_Inventory_Item *pxItem = ppxItem ? *ppxItem : NULL;
        if (pxItem != NULL) {

            xStream << pxItem->GetItemType();
            xStream << pxItem->GetItemBlueprintHash();
            pxItem->WriteToChunkStream(xStream);
        }

        xIt.Next();
    }
}


// match: 0x016A3360
void Sniper2_Inventory_Group::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    m_bSentClientCreate = true;

    xStream << GetNumItems();

    unsigned int uItemHash = m_uPendingItemHash ? m_uPendingItemHash : m_uCurrentItemHash;
    xStream << uItemHash;

    xStream << m_uDefaultItemHash;

    Asura_TemplateHashTree_ConstIterator<Sniper2_Inventory_Item *> xIt(m_xItemTree);

    while (!xIt.Done()) {

        Sniper2_Inventory_Item *const *ppxItem = xIt.GetCurrent();
        Sniper2_Inventory_Item *pxItem = ppxItem ? *ppxItem : NULL;
        if (pxItem != NULL) {

            xStream << pxItem->GetItemType();
            xStream << pxItem->GetItemBlueprintHash();
            pxItem->WriteToClientCreateStream(xStream);
        }

        xIt.Next();
    }
}
// match: 0x016A3530
void Sniper2_Inventory_Group::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream)
{

    unsigned int uNumItems;
    xStream >> uNumItems;
    unsigned int uCurrentItemHash = 0;

    xStream >> uCurrentItemHash;
    xStream >> m_uDefaultItemHash;

    int iItemType = NUM_SNIPER2_INVENTORYITEMTYPES;
    unsigned int uBlueprintHash = 0;
    for (unsigned int u = 0; u < uNumItems; ++u) {

        xStream >> iItemType;
        xStream >> uBlueprintHash;

        Sniper2_Inventory_Item *pxItem = GetItem(uBlueprintHash);
        if (pxItem == NULL) {

            CreateItemFromType(iItemType, uBlueprintHash);
        }

        pxItem = GetItem(uBlueprintHash);
        if (pxItem != NULL) {

            pxItem->ReadFromClientCreateStream(xStream);

        } else {




            ASURA_ASSERT(false, "Sniper2_Inventory_Item::ReadFromClientCreateStream - unable to create item");
        }
    }

    SetCurrentItem_Internal(uCurrentItemHash, true, true, false);
}
// match: 0x016A37A0
void Sniper2_Inventory_Group::PostLoadInitialise()
{
    Asura_TemplateHashTree_Iterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);
    while (!xIterator.Done()) {

        Sniper2_Inventory_Item **ppxItem = xIterator.GetCurrent();
        Sniper2_Inventory_Item *pxItem = ppxItem == NULL ? NULL : *ppxItem;
        if (pxItem != NULL) {

            pxItem->PostLoadInitialise();
        }
        xIterator.Next();
    }
}







// match: 0x016A38C0
void Sniper2_Inventory_Group::Activate()
{
    Sniper2_Inventory_Item *pxCurrentItem = GetCurrentInventoryItem();

    if (pxCurrentItem != NULL) {

        pxCurrentItem->RequestActivation(true, Sniper2_Inventory_Item::TT_NONE);
    }
}










// match: 0x016A3930
void Sniper2_Inventory_Group::Deactivate()
{
    Sniper2_Inventory_Item *pxCurrentItem = GetCurrentInventoryItem();

    if (pxCurrentItem != NULL) {

        pxCurrentItem->RequestDeactivation(true, Sniper2_Inventory_Item::TT_NONE);
    }
}


// match: 0x016A39A0
void Sniper2_Inventory_Group::Shutdown()
{
    Sniper2_Inventory_Item *pxCurrentItem = GetCurrentInventoryItem();

    if (pxCurrentItem != NULL) {

        pxCurrentItem->Shutdown();
    }
}






// match: 0x016A3A10
bool Sniper2_Inventory_Group::HandleMessage(const Asura_Message *pxMessage)
{
    bool bMessageHandled = false;


    switch (pxMessage->GetMsgID()) {

    case SNIPER2_MSGID_INVENTORY_CHANGE_ITEM:
    case SNIPER2_MSGID_INVENTORY_CHANGE_ITEM_INSTANT:

        if (GetParentSystem().IsSlave()) {

            const Sniper2_Message_InventoryItem *pxData = static_cast<const Sniper2_Message_InventoryItem *>(pxMessage->GetData());

            SetCurrentItem_Internal(pxData->GetItemHash(), pxMessage->GetMsgID() == SNIPER2_MSGID_INVENTORY_CHANGE_ITEM_INSTANT, true, false);
        }
        return true;

    case SNIPER2_MSGID_INVENTORY_REQUEST_ITEM:
    case SNIPER2_MSGID_INVENTORY_REQUEST_ITEM_INSTANT:

        if (GetParentSystem().IsMaster()) {

            const Sniper2_Message_InventoryItem *pxData = static_cast<const Sniper2_Message_InventoryItem *>(pxMessage->GetData());

            SetCurrentItem(pxData->GetItemHash(), pxMessage->GetMsgID() == SNIPER2_MSGID_INVENTORY_REQUEST_ITEM_INSTANT);
        }
        return true;

    case SNIPER2_MSGID_INVENTORY_COLLECT_ITEM:

        if (GetParentSystem().IsSlave()) {

            const Sniper2_Message_InventoryItem_Collect *pxData = static_cast<const Sniper2_Message_InventoryItem_Collect *>(pxMessage->GetData());

            unsigned int uQuantityCollected = pxData->GetQuantity();
            CollectItem_Internal(pxData->GetItemHash(), uQuantityCollected, pxData->GetSpawnPickup(), pxData->GetFillGun());
        }
        return true;

    default:
        break;
    }



    Asura_TemplateHashTree_Iterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);

    while (!xIterator.Done()) {

        const unsigned int uCurrentHash = xIterator.GetCurrentHash();
        Sniper2_Inventory_Item **ppxCurrentItem = xIterator.GetCurrent();
        Sniper2_Inventory_Item *pxCurrentItem = ppxCurrentItem == NULL ? NULL : *ppxCurrentItem;

        if (pxCurrentItem != NULL) {

            const unsigned int uMessageID = pxMessage->GetMsgID();

            switch (uMessageID) {

            case SNIPER2_MSGID_ITEM_BEGIN_USING:
            case SNIPER2_MSGID_ITEM_BEGIN_IDLING:
            case SNIPER2_MSGID_ITEM_REQUEST_BEGIN_USAGE:
            case SNIPER2_MSGID_ITEM_REQUEST_END_USAGE:
            case SNIPER2_MSGID_INVENTORY_ITEM_RELOAD:
            case SNIPER2_MSGID_INVENTORY_REMOVE_ITEM: {

                const Sniper2_Message_InventoryItem *pxData = static_cast<const Sniper2_Message_InventoryItem *>(pxMessage->GetData());

                if (pxData->GetItemHash() == uCurrentHash) {

                    bMessageHandled |= pxCurrentItem->HandleMessage(pxMessage);
                }

                break;
            }
            case SNIPER2_MSGID_ATTACH_WEAPON:
            case SNIPER2_MSGID_DETACH_WEAPON:
            case SNIPER2_MSGID_PLAY_GLINT_EFFECT:


                bMessageHandled |= pxCurrentItem->HandleMessage(pxMessage);
                break;

            default:


                bMessageHandled |= pxCurrentItem->HandleMessage(pxMessage);
            }
        }



        xIterator.Next();
    }

    return bMessageHandled;
}










// match: 0x016A4030
void Sniper2_Inventory_Group::Update()
{

    if (m_bHasNewState) {

        do {

            m_bHasNewState = false;
            m_fTimeInState = 0.0f;

            OnStateChange(m_eCurrentState, m_eNewState);

            if (!m_bHasNewState) {

                m_eCurrentState = m_eNewState;
            }

        } while (m_bHasNewState);

    } else {

        m_fTimeInState += Asura_Timers::GetGameTimeSlice();
    }


    switch (m_eCurrentState) {

    case NO_ITEM_ACTIVE: {

        Sniper2_Inventory_Item *pxCurrentItem = GetItem(m_uCurrentItemHash);

        if (pxCurrentItem != NULL) {

            RequestStateChange(ACTIVATING_CURRENT_ITEM);
        }
        break;
    }
    case DEACTIVATING_CURRENT_ITEM: {


        Sniper2_Inventory_Item *pxCurrentItem = GetItem(m_uCurrentItemHash);

        if (pxCurrentItem == NULL) {

            ASURA_ASSERT(false, "Current-item is NULL, we should be able to deactivate it.");
            RequestStateChange(SWAP_PENDING_ITEM_TO_CURRENT_ITEM);

        } else if (pxCurrentItem->IsDeactivating()) { // RULE-EXCEPTION: R17, the target compiles an empty block: je then jmp over the else-if



        } else if (pxCurrentItem->IsInactive()) {

            Sniper2_Inventory_Item *pxPendingItem = GetItem(m_uPendingItemHash);

            if (pxPendingItem != NULL) {

                RequestStateChange(SWAP_PENDING_ITEM_TO_CURRENT_ITEM);

            } else {

                RequestStateChange(NO_ITEM_ACTIVE);
            }

        } else {

            Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();
            if (pxCurrentItem->GetItemType() > SNIPER2_INVENTORYITEMTYPE_SCOPEDRIFLE || (pxActor != NULL && pxActor->IsAIActor() || pxActor == NULL)) {


                pxCurrentItem->RequestDeactivation(false, Sniper2_Inventory_Item::TT_NONE);
            }
        }
        break;
    }
    case SWAP_PENDING_ITEM_TO_CURRENT_ITEM: {



        if (m_fTimeInState >= m_fTweenDuration) {

            RequestStateChange(ACTIVATING_CURRENT_ITEM);
        }
        break;
    }
    case ACTIVATING_CURRENT_ITEM: {


        Sniper2_Inventory_Item *pxCurrentItem = GetItem(m_uCurrentItemHash);

        if (pxCurrentItem == NULL) {

            ASURA_ASSERT(false, "Current-item is NULL, we should not be able to deactivate it.");
            RequestStateChange(NO_ITEM_ACTIVE);

        } else if (pxCurrentItem->IsActivating()) { // RULE-EXCEPTION: R17, the target compiles an empty block: je then jmp over the else



        } else {

            RequestStateChange(ITEM_ACTIVE);
        }
        break;
    }
    case ITEM_ACTIVE: {


        Sniper2_Inventory_Item *pxCurrentItem = GetItem(m_uCurrentItemHash);

        if (pxCurrentItem == NULL) {

            RequestStateChange(NO_ITEM_ACTIVE);
        }
        break;
    }
    default: {


        ASURA_ASSERT(false, "Unexpected state when updating inventory-group.");
    }
    }




    Asura_TemplateHashTree_Iterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);
    while (!xIterator.Done()) {

        Sniper2_Inventory_Item **ppxCurrentItem = xIterator.GetCurrent();
        Sniper2_Inventory_Item *pxCurrentItem = ppxCurrentItem == NULL ? NULL : *ppxCurrentItem;

        if (pxCurrentItem != NULL) {

            pxCurrentItem->Update();
        }

        xIterator.Next();
    }


    if (!m_bAllowSelectionOfEmptyItems) {

        const Sniper2_Inventory_Item *pxCurrentItem = GetItem(m_uCurrentItemHash);




        if (pxCurrentItem != NULL && pxCurrentItem->GetChangeOnZeroQuantity() && pxCurrentItem->IsEmpty()) {

            const Sniper2_Inventory_Item *pxLastItem = GetItem(m_uLastUsedItemHash);


            if (pxLastItem != NULL && !pxLastItem->IsEmpty()) {


                SetCurrentItem(m_uLastUsedItemHash, false);

            } else {


                SetCurrentItem(0, false);
            }
        }
    }
}










// match: 0x016A4780
unsigned int Sniper2_Inventory_Group::FindHighestPriorityItem() const
{
    Asura_TemplateHashTree_ConstIterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);

    unsigned int uBestMatchHash = 0;
    unsigned int uBestMatchPriority = 0;

    while (!xIterator.Done()) {

        const unsigned int uCurrentHash = xIterator.GetCurrentHash();
        const Sniper2_Inventory_Item *const *ppxCurrentItem = xIterator.GetCurrent();
        const Sniper2_Inventory_Item *pxCurrentItem = ppxCurrentItem == NULL ? NULL : *ppxCurrentItem;

        if (pxCurrentItem != NULL) {

            const unsigned int uCurrentPriority = pxCurrentItem->GetPriority();



            if (uBestMatchHash == 0 || IsPriorityGreaterThan(uCurrentPriority, uCurrentHash, uBestMatchPriority, uBestMatchHash)) {


                uBestMatchHash = uCurrentHash;
                uBestMatchPriority = uCurrentPriority;
            }
        }

        xIterator.Next();
    }

    return uBestMatchHash;
}










// match: 0x016A4910
unsigned int Sniper2_Inventory_Group::FindLowestPriorityItem() const
{
    Asura_TemplateHashTree_ConstIterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);

    unsigned int uBestMatchHash = 0;
    unsigned int uBestMatchPriority = 0;

    while (!xIterator.Done()) {

        const unsigned int uCurrentHash = xIterator.GetCurrentHash();
        const Sniper2_Inventory_Item *const *ppxCurrentItem = xIterator.GetCurrent();
        const Sniper2_Inventory_Item *pxCurrentItem = ppxCurrentItem == NULL ? NULL : *ppxCurrentItem;

        if (pxCurrentItem != NULL) {

            const unsigned int uCurrentPriority = pxCurrentItem->GetPriority();



            if (uBestMatchHash == 0 || IsPriorityLessThan(uCurrentPriority, uCurrentHash, uBestMatchPriority, uBestMatchHash)) {


                uBestMatchHash = uCurrentHash;
                uBestMatchPriority = uCurrentPriority;
            }
        }

        xIterator.Next();
    }

    return uBestMatchHash;
}



// match: 0x016A4AA0
unsigned int Sniper2_Inventory_Group::FindPriorityItem(unsigned int uPriority) const
{
    Asura_TemplateHashTree_ConstIterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);

    while (!xIterator.Done()) {

        const unsigned int uCurrentHash = xIterator.GetCurrentHash();
        const Sniper2_Inventory_Item *const *ppxCurrentItem = xIterator.GetCurrent();
        if (ppxCurrentItem != NULL) {

            const Sniper2_Inventory_Item *pxCurrentItem = *ppxCurrentItem;

            if (pxCurrentItem != NULL) {

                const unsigned int uCurrentPriority = pxCurrentItem->GetPriority();

                if (uCurrentPriority == uPriority) {

                    return uCurrentHash;
                }
            }
        }

        xIterator.Next();
    }

    return 0;
}






// match: 0x016A4BE0
unsigned int Sniper2_Inventory_Group::FindNextHighestPriorityItem(const unsigned int uHash) const
{
    const Sniper2_Inventory_Item *pxInitialItem = GetItem(uHash);

    if (pxInitialItem == NULL) {

        ASURA_ASSERT(false, "Cannot find specified item.");
        return 0;

    } else {

        Asura_TemplateHashTree_ConstIterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);

        const unsigned int uPriority = pxInitialItem->GetPriority();
        unsigned int uBestMatchHash = 0;
        unsigned int uBestMatchPriority = 0;

        while (!xIterator.Done()) {

            const unsigned int uCurrentHash = xIterator.GetCurrentHash();
            const Sniper2_Inventory_Item *const *ppxCurrentItem = xIterator.GetCurrent();
            const Sniper2_Inventory_Item *pxCurrentItem = ppxCurrentItem == NULL ? NULL : *ppxCurrentItem;

            if (pxCurrentItem != NULL) {

                const unsigned int uCurrentPriority = pxCurrentItem->GetPriority();



                if (IsPriorityGreaterThan(uCurrentPriority, uCurrentHash, uPriority, uHash) && (uBestMatchHash == 0 || IsPriorityLessThan(uCurrentPriority, uCurrentHash, uBestMatchPriority, uBestMatchHash))) {


                    uBestMatchHash = uCurrentHash;
                    uBestMatchPriority = uCurrentPriority;
                }
            }

            xIterator.Next();
        }

        return uBestMatchHash;
    }
}










// match: 0x016A4E30
unsigned int Sniper2_Inventory_Group::FindNextLowestPriorityItem(const unsigned int uHash) const
{
    const Sniper2_Inventory_Item *pxInitialItem = GetItem(uHash);

    if (pxInitialItem == NULL) {

        ASURA_ASSERT(false, "Cannot find specified item.");
        return 0;

    } else {

        Asura_TemplateHashTree_ConstIterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);

        const unsigned int uPriority = pxInitialItem->GetPriority();
        unsigned int uBestMatchHash = 0;
        unsigned int uBestMatchPriority = 0;

        while (!xIterator.Done()) {

            const unsigned int uCurrentHash = xIterator.GetCurrentHash();
            const Sniper2_Inventory_Item *const *ppxCurrentItem = xIterator.GetCurrent();
            const Sniper2_Inventory_Item *pxCurrentItem = ppxCurrentItem == NULL ? NULL : *ppxCurrentItem;

            if (pxCurrentItem != NULL) {

                const unsigned int uCurrentPriority = pxCurrentItem->GetPriority();



                if (IsPriorityLessThan(uCurrentPriority, uCurrentHash, uPriority, uHash) && (uBestMatchHash == 0 || !IsPriorityLessThan(uCurrentPriority, uCurrentHash, uBestMatchPriority, uBestMatchHash))) {


                    uBestMatchHash = uCurrentHash;
                    uBestMatchPriority = uCurrentPriority;
                }
            }

            xIterator.Next();
        }

        return uBestMatchHash;
    }
}
// match: 0x016A5080
bool Sniper2_Inventory_Group::CanCollectItem(const unsigned int uHash, bool bFillGun)
{
    if (GetParentSystem().IsSlave()) {

        ASURA_ASSERT(0, "collect items only supported on master inventory at present");
        return false;
    }
    Sniper2_Inventory_Item *pxItem = FindItemByBlueprintHash(uHash);
    if (pxItem != NULL) {

        return pxItem->CanIncreaseFromPickup(bFillGun);
    }
    return true;
}
// match: 0x016A5190
bool Sniper2_Inventory_Group::CollectItem(const unsigned int uHash, unsigned int &uQuantity, bool bSpawnPickup, bool bFillGun)
{
    if (GetParentSystem().IsSlave()) {

        ASURA_ASSERT(0, "collect items only supported on master inventory at present");
        return false;
    }
    if (!CollectItem_Internal(uHash, uQuantity, bSpawnPickup, bFillGun)) {

        return false;
    }

    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_INVENTORY_COLLECT_ITEM, sizeof(Sniper2_Message_InventoryItem_Collect), 0, NULL);
    if (pxMessage != NULL) {

        Sniper2_Message_InventoryItem_Collect *pxData = static_cast<Sniper2_Message_InventoryItem_Collect *>(pxMessage->GetData());
        if (pxData != NULL) {

            pxData->SetGroupHash(GetHash());
            pxData->SetItemHash(uHash);
            pxData->SetQuantity(uQuantity);
            pxData->SetSpawnPickup(bSpawnPickup);
            pxData->SetFillGun(bFillGun);
        }

        pxMessage->SetToGuid(GetParentSystem().GetOwnerGuid());
        pxMessage->SetFromGuid(GetParentSystem().GetOwnerGuid());
        pxMessage->UseGuaranteedDelivery();

        Asura_Network::Send(pxMessage, true, true);
    }
    return true;
}
// match: 0x016A5590
bool Sniper2_Inventory_Group::CollectItem_Internal(const unsigned int uHash, unsigned int &uQuantity, bool bSpawnPickup, bool bFillGun)
{
    Sniper2_Inventory_Item *pxItem = FindItemByBlueprintHash(uHash);
    if (pxItem != NULL) {


        uQuantity = pxItem->IncreaseQuantityFromPickup(uQuantity, bFillGun);
        return uQuantity > 0;
    }

    return AddNewItem(uHash, uQuantity, bSpawnPickup);
}
// match: 0x016A5660
bool Sniper2_Inventory_Group::AddNewItem(const unsigned int uHash, unsigned int &uQuantity, bool bSpawnPickup)
{
    Sniper2_Inventory_Item *pxItem = Sniper2_Inventory_Item::CreateItemFromBlueprint(uHash, *this);
    if (pxItem != NULL) {

        pxItem->SetCurrentQuantity(uQuantity);
        uQuantity = pxItem->GetCurrentQuantity();
        return true;
    }
    return false;
}
// match: 0x016A5720
void Sniper2_Inventory_Group::FakeActivate()
{

    if (m_eCurrentState == NO_ITEM_ACTIVE && m_eNewState == ITEM_ACTIVE) {

        m_eCurrentState = ITEM_ACTIVE;
        m_bHasNewState = false;
    }
}

// match: 0x016A5790
bool Sniper2_Inventory_Group::SetCurrentItem(const unsigned int uHash, const bool bInstant)
{
    if (GetParentSystem().IsMaster()) {

        return SetCurrentItem_Internal(uHash, bInstant, true, false);
    }


    if (GetParentSystem().IsServerSide() && !m_bSentClientCreate) {


        return SetCurrentItem_Internal(uHash, true, true, false);
    }


    unsigned short uMessageID = SNIPER2_MSGID_INVENTORY_REQUEST_ITEM;
    if (bInstant) {

        uMessageID = SNIPER2_MSGID_INVENTORY_REQUEST_ITEM_INSTANT;
    }
    Asura_Message *pxMessage = Asura_Network::CreateMessage(uMessageID, sizeof(Sniper2_Message_InventoryItem), 0, NULL);
    if (pxMessage != NULL) {

        Sniper2_Message_InventoryItem *pxData = static_cast<Sniper2_Message_InventoryItem *>(pxMessage->GetData());
        if (pxData != NULL) {

            pxData->SetGroupHash(GetHash());
            pxData->SetItemHash(uHash);
        }

        pxMessage->SetToGuid(GetParentSystem().GetOwnerGuid());
        pxMessage->SetFromGuid(GetParentSystem().GetOwnerGuid());
        pxMessage->UseGuaranteedDelivery();

        Asura_Network::Send(pxMessage, true, true);
    }
    return true;
}



// match: 0x016A5990
bool Sniper2_Inventory_Group::SetCurrentItem_Internal(const unsigned int uHash, const bool bInstant, const bool bSendMessage, const bool bForceReactivate)
{

    if (uHash == m_uPendingItemHash || m_uPendingItemHash == 0 && m_uCurrentItemHash == uHash) {

        return true;

    } else if (m_uPendingItemHash != 0) {

        return false;

    } else if (m_eCurrentState != NO_ITEM_ACTIVE && m_eCurrentState != ITEM_ACTIVE) {

        return true;

    } else {

        if (GetCanSetNewItem(bInstant)) {

            Sniper2_Inventory_Item *pxCurrentItem = GetItem(m_uCurrentItemHash);
            Sniper2_Inventory_Item *pxNewItem = GetItem(uHash);

            if (bInstant) {

                if (pxCurrentItem != NULL && !pxCurrentItem->RequestDeactivation(true, Sniper2_Inventory_Item::TT_NONE)) {

                    ASURA_ASSERT(false, "Failed to deactivate current item");
                    return false;

                } else if (pxNewItem == NULL) {

                    return false;

                } else if (pxNewItem->RequestActivation(true, Sniper2_Inventory_Item::TT_NONE)) {

                    m_uLastUsedItemHash = m_uCurrentItemHash;
                    m_uPendingItemHash = 0;
                    m_uCurrentItemHash = uHash;

                    RequestStateChange(ITEM_ACTIVE);

                    if (bSendMessage && GetParentSystem().IsMaster()) {

                        Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_INVENTORY_CHANGE_ITEM_INSTANT, sizeof(Sniper2_Message_InventoryItem), 0, NULL);
                        if (pxMessage != NULL) {

                            Sniper2_Message_InventoryItem *pxData = static_cast<Sniper2_Message_InventoryItem *>(pxMessage->GetData());
                            if (pxData != NULL) {

                                pxData->SetGroupHash(GetHash());
                                pxData->SetItemHash(uHash);
                            }

                            pxMessage->SetToGuid(GetParentSystem().GetOwnerGuid());
                            pxMessage->SetFromGuid(GetParentSystem().GetOwnerGuid());
                            pxMessage->UseGuaranteedDelivery();

                            Asura_Network::Send(pxMessage, true, true);
                        }
                    }
                    return true;

                } else {

                    ASURA_ASSERT(false, "Failed to activate new item.");
                    return false;
                }

            } else {

                m_uPendingItemHash = uHash;

                if (pxCurrentItem == NULL || pxCurrentItem != NULL && pxCurrentItem->IsInactive()) {

                    if (pxNewItem == NULL) {

                        ASURA_ASSERT((uHash == ASURA_HASH_ID_UNSET), "Cannot find specified item to set as current.");

                    } else {

                        if (bForceReactivate && pxNewItem->IsActive()) {

                            m_uCurrentItemHash = uHash;
                            RequestStateChange(DEACTIVATING_CURRENT_ITEM);

                        } else {

                            RequestStateChange(ACTIVATING_CURRENT_ITEM);
                        }
                    }

                } else {

                    RequestStateChange(DEACTIVATING_CURRENT_ITEM);
                }

                if (bSendMessage && GetParentSystem().IsMaster()) {

                    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_INVENTORY_CHANGE_ITEM, sizeof(Sniper2_Message_InventoryItem), 0, NULL);
                    if (pxMessage != NULL) {

                        Sniper2_Message_InventoryItem *pxData = static_cast<Sniper2_Message_InventoryItem *>(pxMessage->GetData());
                        if (pxData != NULL) {

                            pxData->SetGroupHash(GetHash());
                            pxData->SetItemHash(uHash);
                        }

                        pxMessage->SetToGuid(GetParentSystem().GetOwnerGuid());
                        pxMessage->SetFromGuid(GetParentSystem().GetOwnerGuid());
                        pxMessage->UseGuaranteedDelivery();

                        Asura_Network::Send(pxMessage, true, true);
                    }
                }
                return true;
            }

        } else {

            return false;
        }
    }
}









// match: 0x016A5FA0
unsigned int Sniper2_Inventory_Group::GetNumSelectableItems() const
{
    Asura_TemplateHashTree_ConstIterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);

    unsigned int uCount = 0;

    while (!xIterator.Done()) {

        const Sniper2_Inventory_Item *const *ppxCurrentItem = xIterator.GetCurrent();
        const Sniper2_Inventory_Item *pxCurrentItem = ppxCurrentItem == NULL ? NULL : *ppxCurrentItem;

        if (pxCurrentItem != NULL && pxCurrentItem->IsSelectable()) {

            ++uCount;
        }

        xIterator.Next();
    }
    return uCount;
}










// match: 0x016A60F0
unsigned int Sniper2_Inventory_Group::GetNumInactiveItems() const
{
    Asura_TemplateHashTree_ConstIterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);

    unsigned int uCount = 0;

    while (!xIterator.Done()) {

        const Sniper2_Inventory_Item *const *ppxCurrentItem = xIterator.GetCurrent();
        const Sniper2_Inventory_Item *pxCurrentItem = ppxCurrentItem == NULL ? NULL : *ppxCurrentItem;

        if (pxCurrentItem != NULL && pxCurrentItem->IsInactive()) {

            ++uCount;
        }

        xIterator.Next();
    }
    return uCount;
}













// match: 0x016A6230
unsigned int Sniper2_Inventory_Group::GetNextItem(const unsigned int uCurrentHash, const bool bAllowWrap, const bool bAllowUnselectable, bool bAllowDirectSelectionOverride) const
{
    unsigned int uHash = uCurrentHash;
    unsigned int uNextHash = FindNextHighestPriorityItem(uHash);


    while (uNextHash != 0) {


        if (bAllowUnselectable || IsItemSelectable(uNextHash, bAllowDirectSelectionOverride)) {

            return uNextHash;

        } else {

            uHash = uNextHash;
            uNextHash = FindNextHighestPriorityItem(uHash);
        }
    }


    if (bAllowWrap) {


        uNextHash = FindLowestPriorityItem();

        while (uNextHash != uCurrentHash) {


            if (bAllowUnselectable || IsItemSelectable(uNextHash, bAllowDirectSelectionOverride)) {

                return uNextHash;

            } else {

                uHash = uNextHash;
                uNextHash = FindNextHighestPriorityItem(uHash);
            }
        }
    }


    return 0;
}












// match: 0x016A6380
unsigned int Sniper2_Inventory_Group::GetPreviousItem(const unsigned int uCurrentHash, const bool bAllowWrap, bool bAllowDirectSelectionOverride) const
{
    unsigned int uHash = uCurrentHash;
    unsigned int uNextHash = FindNextLowestPriorityItem(uHash);


    while (uNextHash != 0) {


        if (IsItemSelectable(uNextHash, bAllowDirectSelectionOverride)) {

            return uNextHash;

        } else {

            uHash = uNextHash;
            uNextHash = FindNextLowestPriorityItem(uHash);
        }
    }


    if (bAllowWrap) {


        uNextHash = FindHighestPriorityItem();

        while (uNextHash != uCurrentHash) {


            if (IsItemSelectable(uNextHash, bAllowDirectSelectionOverride)) {

                return uNextHash;

            } else {

                uHash = uNextHash;
                uNextHash = FindNextLowestPriorityItem(uHash);
            }
        }
    }


    return 0;
}








// match: 0x016A64C0
Sniper2_Inventory_Item *Sniper2_Inventory_Group::CreateItemFromType(const int iType, const unsigned int uBlueprintHash)
{
    switch (iType) {

    case SNIPER2_INVENTORYITEMTYPE_PROJECTILE:
    case SNIPER2_INVENTORYITEMTYPE_HEALTH:
    case SNIPER2_INVENTORYITEMTYPE_TRAP: {

        return Sniper2_Inventory_Item::CreateItemFromBlueprint(uBlueprintHash, *this);
    }
    default: {

        ASURA_ASSERTF(false, "Sniper2_Inventory_Group::CreateItemFromType - unable to create item of type %d", iType);
        return NULL;
    }
    }
}
// match: 0x016A65D0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
const Sniper2_Inventory_Item *Sniper2_Inventory_Group::GetItemByType(Sniper2InventoryItemType eWeaponType) const {
    Asura_TemplateHashTree_ConstIterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);

    while (!xIterator.Done()) {

        const Sniper2_Inventory_Item *const *ppxCurrentItem = xIterator.GetCurrent();
        const Sniper2_Inventory_Item *pxCurrentItem = ppxCurrentItem == NULL ? NULL : *ppxCurrentItem;


        if (pxCurrentItem != NULL && pxCurrentItem->GetItemType() == eWeaponType) {

            return pxCurrentItem;
        }
        xIterator.Next();
    }
    return NULL;
}
// match: 0x016A6720
Sniper2_Inventory_Item *Sniper2_Inventory_Group::GetItemByType(Sniper2InventoryItemType eWeaponType)
{
    Asura_TemplateHashTree_Iterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);

    while (!xIterator.Done()) {

        Sniper2_Inventory_Item **ppxCurrentItem = xIterator.GetCurrent();
        Sniper2_Inventory_Item *pxCurrentItem = ppxCurrentItem == NULL ? NULL : *ppxCurrentItem;


        if (pxCurrentItem != NULL && pxCurrentItem->GetItemType() == eWeaponType) {

            return pxCurrentItem;
        }
        xIterator.Next();
    }
    return NULL;
}
// match: 0x016A6870
Sniper2_Inventory_Item *Sniper2_Inventory_Group::GetItemByAttachmentID(const unsigned int uAttachID)
{
    Asura_TemplateHashTree_Iterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);

    while (!xIterator.Done()) {

        Sniper2_Inventory_Item **ppxCurrentItem = xIterator.GetCurrent();
        Sniper2_Inventory_Item *pxCurrentItem = ppxCurrentItem == NULL ? NULL : *ppxCurrentItem;


        if (pxCurrentItem != NULL && pxCurrentItem->GetAttachmentID() == uAttachID) {

            return pxCurrentItem;
        }
        xIterator.Next();
    }
    return NULL;
}
// match: 0x016A69C0
Sniper2_Inventory_Item *Sniper2_Inventory_Group::GetItemByCriticalAttachmentID(const unsigned int uAttachID)
{
    Asura_TemplateHashTree_Iterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);

    while (!xIterator.Done()) {

        Sniper2_Inventory_Item **ppxCurrentItem = xIterator.GetCurrent();
        Sniper2_Inventory_Item *pxCurrentItem = ppxCurrentItem == NULL ? NULL : *ppxCurrentItem;


        if (pxCurrentItem != NULL && pxCurrentItem->IsAttachIDCritical(uAttachID)) {

            return pxCurrentItem;
        }
        xIterator.Next();
    }
    return NULL;
}
