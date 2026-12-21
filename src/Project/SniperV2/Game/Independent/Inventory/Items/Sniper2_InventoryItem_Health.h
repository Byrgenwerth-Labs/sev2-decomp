#pragma once

#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Inventory/Sniper2_Inventory_Item.h"

class Asura_Animation;
class Sniper2_Inventory_Group;

// pdbx: 0x24C66, 116 bytes, vtable 0x01A01ED0
class Sniper2_InventoryItem_Health : public Sniper2_Inventory_Item {
public:
    enum HealthUsageTypes {
        UT_HEALTH = 1,
        NUM_HEALTH_USAGE_TYPES = 2,
    };
    Sniper2_InventoryItem_Health(Sniper2_Inventory_Group &xParentGroup, const unsigned int uBlueprintHash);
private:
    Sniper2_InventoryItem_Health();
    Sniper2_InventoryItem_Health(const Sniper2_InventoryItem_Health &);
public:
    virtual ~Sniper2_InventoryItem_Health();
    virtual void PostLoadInitialise();
    virtual void InitialiseFromBlueprint();
    virtual Asura_Animation *CreateAnimation(); // vtable +0xC0
    virtual void DestroyAnimation(); // vtable +0xC4
    virtual Asura_Animation *GetAnimation(bool bCreateIfNecessary); // vtable +0xCC
    virtual const Asura_Animation *GetAnimation() const; // vtable +0xC8
    // match: 0x016B4D40
    virtual unsigned int GetUsageType() const { return UT_HEALTH; }
    virtual bool CanUse() const;
    virtual bool GetCanUseUsageType(const unsigned int uUsageType, const unsigned int uTransitionType) const;
protected:
    virtual void OnStateChange(const unsigned int uOldState, const unsigned int uNewState);
    void SendRegenHealthMessage();
    virtual void UpdateClientState();
    virtual void UpdateServerState();
    /* 0x005C */ Asura_Animation *m_pxAnimation;
    /* 0x0060 */ unsigned int m_uSkinHash;
    /* 0x0064 */ unsigned int m_uActorAACAHash;
public:
    typedef Sniper2_Inventory_Item PARENT;
private:
    /* 0x0068 */ SNIPER2_HEALTH_ITEM_TYPE m_eHealthType;
    /* 0x006C */ float m_fHealthRestoreAmount;
    /* 0x0070 */ float m_fTimeToRestoreHealth;
    void GetStaticDataFromBlueprint();
    Sniper2_InventoryItem_Health &operator=(const Sniper2_InventoryItem_Health &);
};

// guess: Sniper2_Message_Actor_PickUpAcquired: read by 2 modules; narrowest common header (5 readers)
// pdbx: 0x16162, 4 bytes
struct Sniper2_Message_Actor_PickUpAcquired {
    /* 0x0000 */ unsigned int m_uGuid;
};

// guess: Sniper2_Message_RestoreHealth: read by 2 modules; narrowest common header (5 readers)
// pdbx: 0x13315, 12 bytes
struct Sniper2_Message_RestoreHealth {
    /* 0x0000 */ SNIPER2_HEALTH_ITEM_TYPE m_eHealthType;
    /* 0x0004 */ float m_fHealth;
    /* 0x0008 */ float m_fHealthRestoreTime;
};

// guess: Sniper2_Message_SearchingCorpse: read by 2 modules; narrowest common header (5 readers)
// pdbx: 0x16163, 4 bytes
struct Sniper2_Message_SearchingCorpse {
    /* 0x0000 */ unsigned int m_uGuid;
};
