#pragma once

#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Inventory/Sniper2_Inventory_Group.h"
#include "Inventory/Sniper2_Inventory_Item.h"

class Sniper2_InventoryWeapon_RangedWeapon;
class Sniper2_Inventory_System;

// guess: Sniper2_InventoryGroup_Weapons: out-of-line functions in Sniper2_InventoryGroup_Weapons.cpp (15)
// pdbx: 0x24CD0, 96 bytes, vtable 0x01A01D68
class Sniper2_InventoryGroup_Weapons : public Sniper2_Inventory_Group {
public:
    Sniper2_InventoryGroup_Weapons(Sniper2_Inventory_System &xSystem, unsigned int uWeaponGroupHash);
private:
    Sniper2_InventoryGroup_Weapons();
    Sniper2_InventoryGroup_Weapons(const Sniper2_InventoryGroup_Weapons &);
public:
    virtual void Update();
    void AutoSetDefaultWeapon();
    const Sniper2_InventoryWeapon_RangedWeapon *GetItemOfType(Sniper2InventoryItemType eType) const;
    unsigned int GetWeaponBySlot(SNIPER2_WEAPON_SLOT eSlot) const;
    Sniper2_InventoryWeapon_RangedWeapon *GetWeaponPtrBySlot(SNIPER2_WEAPON_SLOT eSlot) const;
    const Sniper2_InventoryWeapon_RangedWeapon *GetItemByAmmoType(const unsigned int uAmmoType) const;
    Sniper2_InventoryWeapon_RangedWeapon *GetItemByAmmoType(const unsigned int uAmmoType);
    Sniper2_InventoryWeapon_RangedWeapon *GetWeaponByWeaponType(SNIPER2_WEAPON_TYPE eWeaponType);
    bool IsPrimaryWeapon(unsigned int uWeaponHash) const;
    virtual bool IsItemSelectable(const unsigned int uHash, bool bRequestOverrideDirectSelection) const;
protected:
    virtual Sniper2_Inventory_Item *CreateItemFromType(const int iType, const unsigned int uBlueprintHash);
    virtual void OnStateChange(const unsigned int uOldState, const unsigned int uNewState);
    virtual bool GetCanSetNewItem(const bool bInstant) const;
    virtual bool AddNewItem(const unsigned int uHash, unsigned int &uQuantity, bool bSpawnPickup);
public:
    typedef Sniper2_Inventory_Group PARENT;
private:
    /* 0x005C */ bool m_bInstantDeactivationRequested;
    Sniper2_InventoryGroup_Weapons &operator=(const Sniper2_InventoryGroup_Weapons &);
};
