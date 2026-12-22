#pragma once

#include "Collections/Deprecated/Asura_HashTree.h"
#include "Inventory/Sniper2_Inventory_Item.h"
class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_Message;
class Sniper2_Inventory_System;
// vtable: 0x01A00BF0
class Sniper2_Inventory_Group {
public:
    enum GroupType {
        WEAPON = 0,
        ITEM = 1,
        NUM_GROUPS = 2,
    };
    enum State {
        NO_ITEM_ACTIVE = 0,
        DEACTIVATING_CURRENT_ITEM = 1,
        SWAP_PENDING_ITEM_TO_CURRENT_ITEM = 2,
        ACTIVATING_CURRENT_ITEM = 3,
        ITEM_ACTIVE = 4,
        MAX_STATES = 5,
    };
    Sniper2_Inventory_Group(Sniper2_Inventory_System &xParentSystem, unsigned int uHash, Sniper2_Inventory_Group::GroupType eType);
private:
    Sniper2_Inventory_Group(const Sniper2_Inventory_Group &);
public:
    virtual ~Sniper2_Inventory_Group(); // vtable +0x00
    bool AddItem(const unsigned int uHash, Sniper2_Inventory_Item *pxNewItem);
    bool DestroyItemIfExists(const unsigned int uHash);
    void DestroyAllItems();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x04
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x08
    void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream);
    void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    virtual void PostLoadInitialise(); // vtable +0x0C
    virtual void Shutdown(); // vtable +0x10
    virtual bool ChangeToLastUsedItem(); // vtable +0x14
    virtual bool ChangeToNextItem(const bool bAllowWrap, bool bRequestDirectSelectOverride); // vtable +0x18
    virtual bool ChangeToPreviousItem(const bool bAllowWrap, bool bRequestDirectSelectOverride); // vtable +0x1C
    virtual void Activate(); // vtable +0x20
    virtual void Deactivate(); // vtable +0x24
    virtual bool HandleMessage(const Asura_Message *pxMessage); // vtable +0x28
    virtual void Update(); // vtable +0x2C
    unsigned int FindLowestPriorityItem() const;
    unsigned int FindHighestPriorityItem() const;
    unsigned int FindPriorityItem(unsigned int uPriority) const;
    unsigned int FindNextLowestPriorityItem(const unsigned int uHash) const;
    unsigned int FindNextLowestPriorityItem() const;
    unsigned int FindNextHighestPriorityItem(const unsigned int uHash) const;
    unsigned int FindNextHighestPriorityItem() const;
    // match: 0x016B4430
    void SetAllowSelectionOfEmptyItems(const bool bSet) { m_bAllowSelectionOfEmptyItems = bSet; }
    void SetIgnoredByChunkStream(const bool);
    bool IsIgnoredByChunkStream() const;
    // match: 0x016A3FA0
    Sniper2_Inventory_System &GetParentSystem() { return m_xParentSystem; }
    const Sniper2_Inventory_System &GetParentSystem() const { return m_xParentSystem; }
    // match: 0x016A5510
    unsigned int GetHash() const { return m_uHashID; }
    Sniper2_Inventory_Group::GroupType GetGroupType() const;
    // match: 0x016B4490
    void SetGroupType(Sniper2_Inventory_Group::GroupType eType) { m_eGroupType = eType; }
    void SetTweenDuration(const float);
    float GetTweenDuration() const;
    // match: 0x01582A60
    unsigned int GetCurrentItem() const { return m_uCurrentItemHash; }
    bool SetCurrentItem(const unsigned int uHash, const bool bInstant);
    bool CollectItem(const unsigned int uHash, unsigned int &uQuantity, bool bSpawnPickup, bool bFillGun);
    bool CanCollectItem(const unsigned int uHash, bool bFillGun);
    void FakeActivate();
    unsigned int GetPendingItem() const;
    unsigned int GetDefaultItem() const;
    // match: 0x01585660
    void SetDefaultItem(const unsigned int uHash) { m_uDefaultItemHash = uHash; }
    // match: 0x01555C60
    void SetCurrentItemToDefaultItem(const bool bInstant) { SetCurrentItem(m_uDefaultItemHash, bInstant); }
    Sniper2_Inventory_Item *GetCurrentInventoryItem();
    const Sniper2_Inventory_Item *GetCurrentInventoryItem() const;
    // match: 0x0156C430
    Sniper2_Inventory_Item *GetLastUsedInventoryItem() { return GetItem(m_uLastUsedItemHash); }
    const Sniper2_Inventory_Item *GetLastUsedInventoryItem() const;
    const Sniper2_Inventory_Item *GetItemByType(const Sniper2InventoryItemType eWeaponType) const;
    Sniper2_Inventory_Item *GetItemByType(const Sniper2InventoryItemType eWeaponType);
    Sniper2_Inventory_Item *GetItemByAttachmentID(const unsigned int uAttachID);
    Sniper2_Inventory_Item *GetItemByCriticalAttachmentID(const unsigned int uAttachID);
    Sniper2_Inventory_Item *GetItem(const unsigned int uHash) const;
    unsigned int GetNumItems() const;
    unsigned int GetNumSelectableItems() const;
    unsigned int GetNumInactiveItems() const;
    unsigned int GetNextItem(const unsigned int uCurrentHash, const bool bAllowWrap, const bool bAllowUnselectable, const bool bAllowDirectSelectionOverride) const;
    // match: 0x01713AB0
    // Sniper2_Inventory_Group::GetNextItem
    unsigned int GetNextItem(const bool bAllowWrap) const { return GetNextItem(m_uCurrentItemHash, bAllowWrap, false, false); }
    unsigned int GetPreviousItem(const unsigned int uCurrentHash, const bool bAllowWrap, const bool bAllowDirectSelectionOverride) const;
    // match: 0x01713B20
    // Sniper2_Inventory_Group::GetPreviousItem
    unsigned int GetPreviousItem(const bool bAllowWrap) const { return GetPreviousItem(m_uCurrentItemHash, bAllowWrap, false); }
    bool IsAnyItemActive() const;
    bool IsCurrentItemActive() const;
    virtual bool IsItemSelectable(const unsigned int uHash, bool bRequestDirectSelectOverride) const; // vtable +0x30
    Sniper2_Inventory_Item *FindItemByBlueprintHash(unsigned int uBlueprintHash) const;
    // match: 0x015612C0
    bool IsGroupIdle() const { return (m_eCurrentState == NO_ITEM_ACTIVE || m_eCurrentState == ITEM_ACTIVE) && !m_bHasNewState; }
    // match: 0x01561340
    const Asura_TemplateHashTree<Sniper2_Inventory_Item *> &GetItemTree() const { return m_xItemTree; }
protected:
    /* 0x0004 */ Sniper2_Inventory_System &m_xParentSystem;
    /* 0x0008 */ unsigned int m_uHashID;
    /* 0x000C */ float m_fTweenDuration;
    /* 0x0010 */ unsigned int m_uLastUsedItemHash;
    /* 0x0014 */ unsigned int m_uCurrentItemHash;
    /* 0x0018 */ unsigned int m_uPendingItemHash;
    /* 0x001C */ unsigned int m_uDefaultItemHash;
    /* 0x0020 */ Asura_TemplateHashTree<Sniper2_Inventory_Item *> m_xItemTree;
    bool SetCurrentItem_Internal(const unsigned int uHash, const bool bInstant, const bool bSendMessage, const bool bForceReactivate);
    bool RequestStateChange(const Sniper2_Inventory_Group::State eNewState);
    bool CollectItem_Internal(const unsigned int uHash, unsigned int &uQuantity, bool bSpawnPickup, bool bFillGun);
    virtual bool AddNewItem(const unsigned int uHash, unsigned int &uQuantity, bool bSpawnPickup); // vtable +0x34
    virtual void OnStateChange(const unsigned int uOldState, const unsigned int uNewState); // vtable +0x38
    virtual Sniper2_Inventory_Item *CreateItemFromType(const int iType, const unsigned int uBlueprintHash); // vtable +0x3C
    static bool IsPriorityGreaterThan(const unsigned int uPriority1, const unsigned int uHash1, const unsigned int uPriority2, const unsigned int uHash2);
    static bool IsPriorityLessThan(const unsigned int uPriority1, const unsigned int uHash1, const unsigned int uPriority2, const unsigned int uHash2);
    Sniper2_Inventory_Group::State GetCurrentState() const;
    virtual bool GetCanSetNewItem(const bool bInstant) const; // vtable +0x40
private:
    /* 0x0040 */ Sniper2_Inventory_Group::State m_ePreviousState;
    /* 0x0044 */ Sniper2_Inventory_Group::State m_eCurrentState;
    /* 0x0048 */ Sniper2_Inventory_Group::State m_eNewState;
    /* 0x004C */ Sniper2_Inventory_Group::GroupType m_eGroupType;
    union {
        /* 0x0050 */ unsigned int m_uFlags;
        struct {
            /* 0x0050:0 */ unsigned int m_bHasNewState : 1;
            /* 0x0050:1 */ unsigned int m_bAllowSelectionOfEmptyItems : 1;
            /* 0x0050:2 */ unsigned int m_bIgnoredByChunkStream : 1;
        };
    };
    /* 0x0054 */ mutable bool m_bSentClientCreate; // guess: written by the const WriteToClientCreateStream
    /* 0x0058 */ float m_fTimeInState;
    Sniper2_Inventory_Group &operator=(const Sniper2_Inventory_Group &);
    static const unsigned int uCURRENT_CHUNK_VERSION = 8;
};
// match: 0x014857B0
inline Sniper2_Inventory_Item *Sniper2_Inventory_Group::GetCurrentInventoryItem() { return GetItem(m_uCurrentItemHash); }
// match: 0x016B0FF0
inline const Sniper2_Inventory_Item *Sniper2_Inventory_Group::GetCurrentInventoryItem() const { return GetItem(m_uCurrentItemHash); }
// match: 0x016AF920
inline bool Sniper2_Inventory_Group::IsIgnoredByChunkStream() const { return m_bIgnoredByChunkStream; }
// match: 0x016AF970
inline Sniper2_Inventory_Group::GroupType Sniper2_Inventory_Group::GetGroupType() const { return m_eGroupType; }
// match: 0x016B0E90
inline unsigned int Sniper2_Inventory_Group::GetPendingItem() const { return m_uPendingItemHash; }

// match: 0x016A3300
inline unsigned int Sniper2_Inventory_Group::GetNumItems() const { return m_xItemTree.GetNumberOfNodes(); }





// match: 0x01485810
inline Sniper2_Inventory_Item *Sniper2_Inventory_Group::GetItem(const unsigned int uHash) const { Sniper2_Inventory_Item **ppxItem = m_xItemTree.GetDataByHash(uHash, true); return (ppxItem == NULL) ? NULL : *ppxItem; }




// match: 0x016ACAC0
inline bool Sniper2_Inventory_Group::IsAnyItemActive() const { return GetCurrentState() != 0; }
// match: 0x014858A0
inline bool Sniper2_Inventory_Group::IsCurrentItemActive() const { return GetCurrentState() == ITEM_ACTIVE; }


// match: 0x016A2660
inline bool Sniper2_Inventory_Group::ChangeToLastUsedItem() { return SetCurrentItem(m_uLastUsedItemHash, false); }
// match: 0x016A26C0
inline bool Sniper2_Inventory_Group::ChangeToNextItem(const bool bAllowWrap, bool bRequestDirectSelectOverride) { return SetCurrentItem(GetNextItem(m_uCurrentItemHash, bAllowWrap, false, bRequestDirectSelectOverride), false); }
// match: 0x016A2740
inline bool Sniper2_Inventory_Group::ChangeToPreviousItem(const bool bAllowWrap, bool bRequestDirectSelectOverride) { return SetCurrentItem(GetPreviousItem(m_uCurrentItemHash, bAllowWrap, bRequestDirectSelectOverride), false); }




































// match: 0x016A27C0
inline bool Sniper2_Inventory_Group::GetCanSetNewItem(const bool bInstant) const { return true; }

// match: 0x01485900
inline Sniper2_Inventory_Group::State Sniper2_Inventory_Group::GetCurrentState() const { return m_eCurrentState; }
