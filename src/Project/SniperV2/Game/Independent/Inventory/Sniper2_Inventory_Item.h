#pragma once

#include "Actor/Sniper2_Actor_AnimStateData.h"

class Asura_Blueprint;
class Asura_Bounding_Box;
class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_Message;
class Asura_PhysicalObject_AttachmentManager;
class Sniper2_ClientEntity_PhysicalObject;
class Sniper2_Inventory_Group;
class Sniper2_Inventory_System;

// guess: SNIPER2_WEAPON_TYPE: read by 232 modules; narrowest common header (232 readers)
// pdbx: 0xB008, 4 bytes
enum SNIPER2_WEAPON_TYPE {
    SNIPER2_WT_UNSET = 0,
    SNIPER2_WT_RIFLE = 1,
    SNIPER2_WT_PISTOL = 2,
    SNIPER2_WT_SMG = 3,
    SNIPER2_WT_MG = 4,
    SNIPER2_WT_RPG = 5,
    SNIPER2_WT_TANKGUN = 6,
    SNIPER2_WT_GRENADE = 7,
    SNIPER2_WT_MINE = 8,
    SNIPER2_WT_TRIPMINE = 9,
    SNIPER2_WT_TNT = 10,
    SNIPER2_WT_BINS = 11,
    SNIPER2_WT_ROCK = 12,
    SNIPER2_NUM_WEAPON_TYPES = 13,
};

// guess: Sniper2InventoryItemType: read by 232 modules; narrowest common header (232 readers)
// pdbx: 0xAFE3, 4 bytes
enum Sniper2InventoryItemType {
    SNIPER2_INVENTORYITEMTYPE_WEAPON_RANGED = 0,
    SNIPER2_INVENTORYITEMTYPE_SCOPEDRIFLE = 1,
    SNIPER2_INVENTORYITEMTYPE_PROJECTILE = 2,
    SNIPER2_INVENTORYITEMTYPE_HEALTH = 3,
    SNIPER2_INVENTORYITEMTYPE_TRAP = 4,
    SNIPER2_INVENTORYITEMTYPE_BINOCULARS = 5,
    NUM_SNIPER2_INVENTORYITEMTYPES = 6,
};

// pdbx: 0x2479F, 92 bytes, vtable 0x01A016C8
class Sniper2_Inventory_Item {
public:
    enum ItemUsageType {
        UT_NONE = 0,
        NUM_ITEM_USAGE_TYPES = 1,
    };
    enum ItemTransitionType {
        TT_NONE = 0,
        TT_CONTROLRELEASED = 1,
        TT_ABORT = 2,
        TT_REMOVED = 3,
        NUM_ITEM_TRANSITION_TYPES = 4,
    };
    enum State {
        INACTIVE = 0,
        ACTIVATING = 1,
        BEGIN_IDLING = 2,
        IDLING = 3,
        END_IDLING = 4,
        BEGIN_USING = 5,
        USING = 6,
        END_USING = 7,
        DEACTIVATING = 8,
        MAX_STATES = 9,
    };
    Sniper2_Inventory_Item(Sniper2InventoryItemType eType, Sniper2_Inventory_Group &xParentGroup, const unsigned int uBlueprintHash);
private:
    Sniper2_Inventory_Item();
    Sniper2_Inventory_Item(const Sniper2_Inventory_Item &);
public:
    virtual ~Sniper2_Inventory_Item(); // vtable +0x00
    virtual void PostLoadInitialise(); // vtable +0x04
    virtual void InitialiseFromBlueprint(); // vtable +0x08
    void Shutdown();
    static Sniper2_Inventory_Item *CreateItemFromBlueprint(unsigned int uBPHash, Sniper2_Inventory_Group &xGroup);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x0C
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x10
    virtual void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream); // vtable +0x14
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const; // vtable +0x18
    bool RequestActivation(const bool bInstant, const unsigned int uTransitionType);
    bool RequestBeginUsage(const unsigned int uUsageType, const unsigned int uTransitionType);
    virtual bool RequestEndUsage(const bool bInstant, const unsigned int uTransitionType); // vtable +0x1C
    bool RequestDeactivation(const bool bInstant, const unsigned int uTransitionType);
    virtual bool CanUse() const; // vtable +0x20
    virtual unsigned int GetUsageType() const; // vtable +0x24
    static const wchar_t *GetItemName(const Asura_Blueprint *pxBP);
    virtual const wchar_t *GetItemName() const; // vtable +0x28
    virtual bool HandleMessage(const Asura_Message *pxMessage); // vtable +0x2C
    virtual void Update(); // vtable +0x30
    virtual bool IsSelectable() const; // vtable +0x34
    virtual bool AllowTurning() const; // vtable +0x38
    bool IsActive() const { return IsActive(GetCurrentState()); }
protected:
    bool IsActive(Sniper2_Inventory_Item::State eState) const { return eState != INACTIVE; }
public:
    bool IsInactive() const { return IsInactive(GetCurrentState()); }
protected:
    bool IsInactive(Sniper2_Inventory_Item::State eState) const { return eState == INACTIVE; }
public:
    bool IsActivating() const { return IsActivating(GetCurrentState()); }
protected:
    bool IsActivating(Sniper2_Inventory_Item::State eState) const { return eState == ACTIVATING; }
public:
    bool IsIdling(const bool bFullyIdling) const { return IsIdling(GetCurrentState(), bFullyIdling); }
protected:
    bool IsIdling(Sniper2_Inventory_Item::State eState, const bool bFullyIdling) const;
public:
    bool IsUsing(const bool bFullyUsing) const { return IsUsing(GetCurrentState(), bFullyUsing); }
protected:
    bool IsUsing(Sniper2_Inventory_Item::State eState, const bool bFullyUsing) const;
public:
    bool IsDeactivating() const { return IsDeactivating(GetCurrentState()); }
protected:
    bool IsDeactivating(Sniper2_Inventory_Item::State eState) const { return eState == DEACTIVATING; }
public:
    unsigned int GetPickupBlueprintHash() const;
    Sniper2_Inventory_System &GetParentSystem() const;
    Sniper2_Inventory_Group &GetParentGroup() const { return m_xParentGroup; }
    Sniper2InventoryItemType GetItemType() const { return m_eItemType; }
    virtual const Asura_Blueprint *GetBlueprint() const; // vtable +0x3C
    unsigned int GetItemBlueprintHash() const { return m_uBlueprintHash; }
    void SetBlueprintHash(const unsigned int uHash) { m_uBlueprintHash = uHash; }
    unsigned int GetCurrentUsageType() const { return m_uUsageFlags & 15; }
    unsigned int GetCurrentTransitionType() const { return m_uUsageFlags >> 4 & 15; }
    void SetEntityGuid(const unsigned int);
    unsigned int GetEntityGuid() const { return m_uEntityGuid; }
    void SetPriority(const unsigned int uPriority) { m_uPriority = uPriority; }
    unsigned int GetPriority() const { return m_uPriority; }
    SNIPER2_WEAPON_TYPE GetWeaponType() const { return m_eWeaponType; }
    unsigned int GetCommonItemHash() const;
    void SetChangeOnZeroQuantity(const bool);
    bool GetChangeOnZeroQuantity() const { return (m_uGeneralFlags & 1) != 0; }
    bool HasPendingStateChange() const { return (m_uStateFlags >> 17 & 15) != (m_uStateFlags >> 4 & 15); }
    bool IsHidden() const;
    void SetHidden(bool);
    unsigned int GetAttachmentID() const { return m_uAttachmentHash; }
    virtual void ChangeItemLocation(const unsigned int uNewMarkerPointID); // vtable +0x40
    unsigned int GetItemCurrentLocation() const;
    unsigned int GetItemImageHash() const { return m_uHUDImage_Hash; }
    virtual bool GetCanUseIdling(const bool bInstant, const unsigned int uTransitionType) const; // vtable +0x44
    virtual bool GetCanUseUsageType(const unsigned int uUsageType, const unsigned int uTransitionType) const; // vtable +0x48
    virtual bool IsAttachIDCritical(unsigned int uAttachID) const; // vtable +0x4C
    virtual unsigned int GetCriticalInventoryItem() const; // vtable +0x50
    virtual unsigned int DecreaseQuantity(const unsigned int uQuantity); // vtable +0x54
    virtual unsigned int IncreaseQuantity(const unsigned int uQuantity); // vtable +0x58
    virtual unsigned int IncreaseQuantityFromPickup(const unsigned int uQuantity, const bool bFillGun); // vtable +0x5C
    virtual bool CanIncreaseFromPickup(const bool bFillGun); // vtable +0x60
    virtual void SetCurrentQuantity(const unsigned int uQuantity); // vtable +0x64
    virtual unsigned int GetCurrentQuantity() const; // vtable +0x68
    virtual void SetMessagedQuantity(const unsigned int uQuantity); // vtable +0x6C
    virtual unsigned int GetMessagedQuantity() const; // vtable +0x70
    virtual void SetMaxQuantity(const unsigned int uQuantity); // vtable +0x74
    virtual unsigned int GetMaxQuantity() const; // vtable +0x78
    void SetUnlimited(bool bUnlimited) { m_bUnlimited = bUnlimited; }
    virtual bool IsEmpty() const; // vtable +0x7C
    virtual bool IsFull() const; // vtable +0x80
    virtual bool NeedsRenderingWithEntity() const; // vtable +0x84
    virtual void RenderWithEntity(); // vtable +0x88
    virtual void ExpandEntityRenderAABB(Asura_Bounding_Box &xAABB) const; // vtable +0x8C
    virtual Sniper2_ActorStance GetForcedActorStance() const; // vtable +0x90
    virtual Sniper2_MovementSpeed GetMovementSpeedLimit() const; // vtable +0x94
    virtual bool GetReorientateWhenUsing() const; // vtable +0x98
    virtual bool CanCancelUsing() const; // vtable +0x9C
protected:
    /* 0x0004 */ Sniper2_Inventory_Group &m_xParentGroup;
    /* 0x0008 */ unsigned int m_uBlueprintHash;
    /* 0x000C */ unsigned int m_uEntityGuid;
    /* 0x0010 */ unsigned int m_uPriority;
    /* 0x0014 */ unsigned int m_uCommonItemHash;
    /* 0x0018 */ unsigned int m_uAttachmentHash;
    /* 0x001C */ unsigned int m_uInitialAttachMarker;
    /* 0x0020 */ unsigned int m_uHUDImage_Hash;
    /* 0x0024 */ SNIPER2_WEAPON_TYPE m_eWeaponType;
    /* 0x0028 */ const wchar_t *m_wszName;
    /* 0x002C */ unsigned int m_uSubTypeBlueprintHash;
    /* 0x0030 */ unsigned int m_uCurrentQuantity;
    /* 0x0034 */ unsigned int m_uMaxQuantity;
    /* 0x0038 */ bool m_bUnlimited;
    /* 0x003C */ Sniper2InventoryItemType m_eItemType;
    /* 0x0040 */ float m_fLastMessageTimestamp;
    /* 0x0044 */ float m_fLastAttachmentMessageTimestamp;
    bool DoesClientStateMatchServerState(const Sniper2_ClientEntity_PhysicalObject &xClient) const;
    bool RequestIdling(Sniper2_Inventory_Item::State eSourceState, const bool bInstant, const unsigned int uTransitionType);
    bool RequestIdling(const bool bInstant, const unsigned int uTransitionType) { return RequestIdling(GetCurrentState(), bInstant, uTransitionType); }
    bool RequestUsing(Sniper2_Inventory_Item::State eSourceState, const unsigned int uUsageType, const unsigned int uTransitionType);
    virtual bool RequestUsing(const unsigned int uUsageType, const unsigned int uTransitionType); // vtable +0xA0
    bool RequestInactive(Sniper2_Inventory_Item::State eSourceState, const bool bInstant, const unsigned int uTransitionType);
    bool RequestInactive(const bool bInstant, const unsigned int uTransitionType) { return RequestInactive(GetCurrentState(), bInstant, uTransitionType); }
    bool RequestNextIdlingState();
    bool RequestNextUsingState();
    bool RequestNextInactiveState();
    void ForceDestinationState();
    virtual void OnStateChange(const unsigned int uOldState, const unsigned int uNewState); // vtable +0xA4
    virtual void UpdateClientState() = 0; // vtable +0xA8
    virtual void UpdateServerState() = 0; // vtable +0xAC
    virtual void SkipClientState(); // vtable +0xB0
    virtual void SkipServerState(); // vtable +0xB4
    virtual void AttachItem(unsigned int uBPHash, Asura_PhysicalObject_AttachmentManager &xAttachmentManager); // vtable +0xB8
    virtual void DetachItem(Asura_PhysicalObject_AttachmentManager &xAttachmentManager); // vtable +0xBC
    bool IsItemAttached() const;
    float GetTimeInState() const { return m_fTimeInState; }
    Sniper2_Inventory_Item::State GetCurrentState() const { return static_cast<Sniper2_Inventory_Item::State>((m_uStateFlags >> 4) & 15); }
    Sniper2_Inventory_Item::State GetPreviousState() const;
    Sniper2_Inventory_Item::State GetSourceState() const { return static_cast<Sniper2_Inventory_Item::State>((m_uStateFlags >> 13) & 15); }
    Sniper2_Inventory_Item::State GetDestinationState() const { return static_cast<Sniper2_Inventory_Item::State>((m_uStateFlags >> 17) & 15); }
    void SetStateAsValid(Sniper2_Inventory_Item::State eState) { m_uValidStateBits = 1 << eState | m_uValidStateBits; }
    bool IsStateValid(Sniper2_Inventory_Item::State eState) const { return (1 << eState & m_uValidStateBits) != 0; }
    void SetCurrentUsageType(unsigned int);
private:
    /* 0x0048 */ unsigned int m_uValidStateBits;
    /* 0x004C */ float m_fTimeInState;
    union {
        /* 0x0050 */ unsigned int m_uGeneralFlags;
        struct {
            /* 0x0050:0 */ unsigned int m_bChangeOnZeroQuantity : 1;
            /* 0x0050:1 */ unsigned int m_bHidden : 1;
        };
    };
    union {
        /* 0x0054 */ unsigned int m_uStateFlags;
        struct {
            /* 0x0054:0 */ unsigned int m_ePreviousState : 4;
            /* 0x0054:4 */ unsigned int m_eCurrentState : 4;
            /* 0x0054:8 */ unsigned int m_eNewState : 4;
            /* 0x0054:12 */ unsigned int m_bHasNewState : 1;
            /* 0x0054:13 */ unsigned int m_eSourceState : 4;
            /* 0x0054:17 */ unsigned int m_eDestinationState : 4;
            /* 0x0054:21 */ unsigned int m_bForcingDestinationState : 1;
        };
    };
    union {
        /* 0x0058 */ unsigned int m_uUsageFlags;
        struct {
            /* 0x0058:0 */ unsigned int m_uCurrentUsageType : 4;
            /* 0x0058:4 */ unsigned int m_uCurrentTransitionType : 4;
            /* 0x0058:8 */ unsigned int m_uPendingUsageType : 4;
            /* 0x0058:12 */ unsigned int m_uPendingTransitionType : 4;
            /* 0x0058:16 */ unsigned int m_uPreviousUsageType : 4;
        };
    };
    Sniper2_Inventory_Item &operator=(const Sniper2_Inventory_Item &);
    bool RequestStateChange(Sniper2_Inventory_Item::State eNewState);
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
