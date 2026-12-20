#include "Inventory/Groups/Sniper2_InventoryGroup_Weapons.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/Triggers/Asura_ServerEntity_ActionTrigger.h"
#include "Inventory/Sniper2_AmmoStore.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Sniper2_Inventory_System.h"












































// match: 0x016B37E0
// Sniper2_InventoryGroup_Weapons::CreateItemFromType
Sniper2_Inventory_Item *Sniper2_InventoryGroup_Weapons::CreateItemFromType(const int iType, const unsigned int uBlueprintHash)
{
    switch (iType) {
    case SNIPER2_INVENTORYITEMTYPE_WEAPON_RANGED:
    case SNIPER2_INVENTORYITEMTYPE_BINOCULARS:
        return Sniper2_InventoryWeapon_RangedWeapon::CreateWeaponFromBlueprint(uBlueprintHash, *this);
    default:
        break;
    }

    return Sniper2_Inventory_Group::CreateItemFromType(iType, uBlueprintHash);
}




// match: 0x016B3880
// stop: relocation CRC 0x4C0581E5 vs 0x8C6D9A5B (data CRC and all instructions/referents identical; $LN label numbering)
// Sniper2_InventoryGroup_Weapons::AddNewItem
bool Sniper2_InventoryGroup_Weapons::AddNewItem(const unsigned int uHash, unsigned int &uQuantity, bool bSpawnPickup)
{
    Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = static_cast<Sniper2_InventoryWeapon_RangedWeapon *>(FindItemByBlueprintHash(uHash));
    bool bSwappingSame = true;
    if (pxWeapon == NULL) {
        pxWeapon = Sniper2_InventoryWeapon_RangedWeapon::CreateWeaponFromBlueprint(uHash, *this);
        bSwappingSame = false;
    }

    if (pxWeapon != NULL) {
        Sniper2_InventoryWeapon_RangedWeapon *pxOutgoingWeapon = NULL;
        if (bSwappingSame) {
            pxOutgoingWeapon = pxWeapon;
        } else {
            Asura_TemplateHashTree_Iterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);
            while (!xIterator.Done()) {
                Sniper2_Inventory_Item **ppxCurrentItem = xIterator.GetCurrent();
                if (ppxCurrentItem != NULL) {
                    Sniper2_Inventory_Item *pxCurrentItem = *ppxCurrentItem;
                    if (pxCurrentItem != NULL) {
                        if (pxCurrentItem->GetItemBlueprintHash() != uHash) {
                            const unsigned int uCurrentPriority = pxCurrentItem->GetPriority();
                            if (uCurrentPriority == pxWeapon->GetPriority()) {
                                pxOutgoingWeapon = static_cast<Sniper2_InventoryWeapon_RangedWeapon *>(pxCurrentItem);
                                break;
                            }
                        }
                    }
                }
                xIterator.Next();
            }
        }

        if (pxOutgoingWeapon != NULL) {
            bool bDropAmmo = true;
            if (pxOutgoingWeapon->GetAmmoType() == pxWeapon->GetAmmoType()) {
                bDropAmmo = false;
            }

            if (GetParentSystem().IsServerSide() && bSpawnPickup) {
                Sniper2_ServerEntity_Actor *pxActor = GetParentSystem().GetParentServerActor();
                if (pxActor != NULL) {
                    Sniper2_InventoryItem_Weapon::WeaponLocationType eDropFrom = Sniper2_InventoryItem_Weapon::LT_RIGHTHAND;
                    if (pxOutgoingWeapon->GetItemBlueprintHash() != m_uCurrentItemHash) {
                        eDropFrom = Sniper2_InventoryItem_Weapon::LT_HOLSTERED;
                    }
                    pxActor->DropWeaponPickup(pxOutgoingWeapon->GetItemBlueprintHash(), bDropAmmo, eDropFrom);
                }
            }

            if (bDropAmmo) {
                Sniper2_AmmoType *pxAmmo = pxOutgoingWeapon->GetAmmoTypePtr();
                if (pxAmmo != NULL) {
                    pxAmmo->SetAmmoQuantity(0u);
                }
            }

            if (pxOutgoingWeapon->GetItemBlueprintHash() == m_uCurrentItemHash) {
                m_uCurrentItemHash = 0u;
            }

            if (pxOutgoingWeapon != pxWeapon) {
                pxOutgoingWeapon->Shutdown();
                DestroyItemIfExists(pxOutgoingWeapon->GetItemBlueprintHash());
            }
        }

        unsigned int uCollectedAmmo = 0u;
        if (uQuantity < pxWeapon->GetMagazineSize()) {
            pxWeapon->SetCurrentAmmoQuantity(uQuantity);
            uCollectedAmmo = uQuantity;
        } else {
            pxWeapon->SetCurrentAmmoQuantity(pxWeapon->GetMagazineSize());
            uCollectedAmmo = pxWeapon->GetMagazineSize();
            Sniper2_AmmoStore *pxAmmoStore = GetParentSystem().GetAmmoStore();
            if (pxAmmoStore != NULL) {
                unsigned int uAmmoBefore = 0u;
                Sniper2_AmmoType *pxAmmo = pxWeapon->GetAmmoTypePtr();
                if (pxAmmo != NULL) {
                    uAmmoBefore = pxAmmo->GetAmmoQuantity();
                }
                pxAmmoStore->AddAmmoQuantity(uQuantity - pxWeapon->GetMagazineSize(), pxWeapon->GetAmmoType());
                pxAmmo = pxWeapon->GetAmmoTypePtr();
                if (pxAmmo != NULL) {
                    uCollectedAmmo += pxAmmo->GetAmmoQuantity() - uAmmoBefore;
                }
            }
        }
        uQuantity = uCollectedAmmo;

        if (!bSwappingSame) {
            pxWeapon->PostLoadInitialise();
        }

        SetCurrentItem_Internal(uHash, false, false, bSwappingSame);

        return true;
    }

    return false;
}
































// match: 0x016B3DF0
// Sniper2_InventoryGroup_Weapons::OnStateChange
void Sniper2_InventoryGroup_Weapons::OnStateChange(const unsigned int uOldState, const unsigned int uNewState)
{
    if (uNewState != DEACTIVATING_CURRENT_ITEM) {
        Sniper2_Inventory_Group::OnStateChange(uOldState, uNewState);
    }

    Sniper2_ClientEntity_PhysicalObject *pxClient = GetParentSystem().GetParentClient();
    const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = static_cast<const Sniper2_InventoryWeapon_RangedWeapon *>(GetCurrentInventoryItem());

    switch (uNewState) {
    case ACTIVATING_CURRENT_ITEM: {
        if (pxWeapon != NULL && pxClient != NULL) {
            unsigned int uActivationDeltaAnimHash = 0u;
            unsigned int uActivationAnimHash = pxWeapon->GetActivationActorAnim(&uActivationDeltaAnimHash);
            pxClient->ChangeToNewWeapon(false, uActivationAnimHash, uActivationDeltaAnimHash);
        }
        break;
    }
    case DEACTIVATING_CURRENT_ITEM: {
        if (pxClient != NULL && pxClient->IsPlayer()) {
            Sniper2_ClientEntity_Actor *pxActor = static_cast<Sniper2_ClientEntity_Actor *>(pxClient);
            if (pxActor != NULL) {
                pxActor->TeleportWeaponToStorageMarkerPoint(true);
            }
        } else {
            Sniper2_Inventory_Group::OnStateChange(uOldState, uNewState);
        }
        break;
    }
    default:
        break;
    }
}






























// match: 0x016B3FC0
// Sniper2_InventoryGroup_Weapons::Update
void Sniper2_InventoryGroup_Weapons::Update()
{
    Sniper2_Inventory_Group::Update();

    if (GetParentSystem().IsServerSide()) {
        if (GetParentSystem().IsPlayer()) {
            if (GetCurrentInventoryItem()) {
                if (GetCurrentInventoryItem()->GetWeaponType() == SNIPER2_WT_BINS) {
                    Asura_ServerEntity_ActionTrigger::TriggerAction(0x9DDECD73);
                }
            }
        }
    }
}

// match: 0x016B4080
// Sniper2_InventoryGroup_Weapons::AutoSetDefaultWeapon
void Sniper2_InventoryGroup_Weapons::AutoSetDefaultWeapon()
{
    unsigned int uWeapon = GetWeaponBySlot(SNIPER2_WEAPON_SLOT_SNIPERRIFLE);
    if (uWeapon == 0u) {
        uWeapon = GetWeaponBySlot(SNIPER2_WEAPON_SLOT_OTHER);
    }
    if (uWeapon == 0u) {
        uWeapon = GetWeaponBySlot(SNIPER2_WEAPON_SLOT_PISTOL);
    }
    if (uWeapon != 0u) {
        SetDefaultItem(uWeapon);
    }
}

// match: 0x016B4120
// stop: relocation CRC 0xE453A947 vs 0x48689515 (data CRC and all instructions/referents identical; $LN label numbering)
// Sniper2_InventoryGroup_Weapons::GetItemOfType
const Sniper2_InventoryWeapon_RangedWeapon *Sniper2_InventoryGroup_Weapons::GetItemOfType(Sniper2InventoryItemType eType) const
{
    Asura_TemplateHashTree_ConstIterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);
    while (!xIterator.Done()) {
        const Sniper2_Inventory_Item *const *ppxCurrentItem = xIterator.GetCurrent();
        const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = (ppxCurrentItem != NULL) ? static_cast<const Sniper2_InventoryWeapon_RangedWeapon *>(*ppxCurrentItem) : NULL;
        if (pxCurrentWeapon != NULL) {
            if (pxCurrentWeapon->GetItemType() == eType) {
                return pxCurrentWeapon;
            }
        }
        xIterator.Next();
    }
    return NULL;
}

// match: 0x016B4270
// Sniper2_InventoryGroup_Weapons::GetWeaponBySlot
unsigned int Sniper2_InventoryGroup_Weapons::GetWeaponBySlot(SNIPER2_WEAPON_SLOT eSlot) const
{
    return FindPriorityItem(eSlot);
}

// match: 0x016B42D0
// Sniper2_InventoryGroup_Weapons::GetWeaponPtrBySlot
Sniper2_InventoryWeapon_RangedWeapon *Sniper2_InventoryGroup_Weapons::GetWeaponPtrBySlot(SNIPER2_WEAPON_SLOT eSlot) const
{
    unsigned int uWeaponHash = FindPriorityItem(eSlot);
    return static_cast<Sniper2_InventoryWeapon_RangedWeapon *>(GetItem(uWeaponHash));
}

// match: 0x016B4340
// Sniper2_InventoryGroup_Weapons::GetCanSetNewItem
bool Sniper2_InventoryGroup_Weapons::GetCanSetNewItem(const bool bInstant) const
{
    return Sniper2_Inventory_Group::GetCanSetNewItem(bInstant);
}

// match: 0x016B43A0
// Sniper2_InventoryGroup_Weapons::Sniper2_InventoryGroup_Weapons
Sniper2_InventoryGroup_Weapons::Sniper2_InventoryGroup_Weapons(Sniper2_Inventory_System &xSystem, unsigned int uWeaponGroupHash)
    : Sniper2_Inventory_Group(xSystem, uWeaponGroupHash, Sniper2_Inventory_Group::WEAPON)
{
    SetAllowSelectionOfEmptyItems(true);
    SetGroupType(Sniper2_Inventory_Group::WEAPON);
}

// match: 0x016B45A0
// stop: relocation CRC 0xB786D742 vs 0xA1BDD74D (data CRC and all instructions/referents identical; $LN label numbering)
// Sniper2_InventoryGroup_Weapons::GetItemByAmmoType
const Sniper2_InventoryWeapon_RangedWeapon *Sniper2_InventoryGroup_Weapons::GetItemByAmmoType(const unsigned int uAmmoType) const
{
    Asura_TemplateHashTree_ConstIterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);
    while (!xIterator.Done()) {
        Sniper2_Inventory_Item *const *ppxCurrentItem = xIterator.GetCurrent();
        if (ppxCurrentItem != NULL) {
            const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = static_cast<const Sniper2_InventoryWeapon_RangedWeapon *>(*ppxCurrentItem);
            if (pxCurrentWeapon != NULL) {
                if (pxCurrentWeapon->GetAmmoType() == uAmmoType) {
                    return pxCurrentWeapon;
                }
            }
        }
        xIterator.Next();
    }
    return NULL;
}
// match: 0x016B46E0
// stop: relocation CRC 0xCFD3AA43 vs 0xB2063507 (data CRC and all instructions/referents identical; $LN label numbering)
// Sniper2_InventoryGroup_Weapons::GetItemByAmmoType
Sniper2_InventoryWeapon_RangedWeapon *Sniper2_InventoryGroup_Weapons::GetItemByAmmoType(const unsigned int uAmmoType)
{
    Asura_TemplateHashTree_Iterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);
    while (!xIterator.Done()) {
        Sniper2_Inventory_Item **ppxCurrentItem = xIterator.GetCurrent();
        if (ppxCurrentItem != NULL) {
            Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = static_cast<Sniper2_InventoryWeapon_RangedWeapon *>(*ppxCurrentItem);
            if (pxCurrentWeapon != NULL) {
                if (pxCurrentWeapon->GetAmmoType() == uAmmoType) {
                    return pxCurrentWeapon;
                }
            }
        }
        xIterator.Next();
    }
    return NULL;
}
// match: 0x016B4820
// stop: relocation CRC 0x7675F429 vs 0x5C9D8429 (data CRC and all instructions/referents identical; $LN label numbering)
// Sniper2_InventoryGroup_Weapons::GetWeaponByWeaponType
Sniper2_InventoryWeapon_RangedWeapon *Sniper2_InventoryGroup_Weapons::GetWeaponByWeaponType(SNIPER2_WEAPON_TYPE eWeaponType)
{
    Asura_TemplateHashTree_Iterator<Sniper2_Inventory_Item *> xIterator(m_xItemTree);
    while (!xIterator.Done()) {
        Sniper2_Inventory_Item **ppxCurrentItem = xIterator.GetCurrent();
        if (ppxCurrentItem != NULL) {
            Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = static_cast<Sniper2_InventoryWeapon_RangedWeapon *>(*ppxCurrentItem);
            if (pxCurrentWeapon != NULL) {
                if (pxCurrentWeapon->GetWeaponType() == eWeaponType) {
                    return pxCurrentWeapon;
                }
            }
        }
        xIterator.Next();
    }
    return NULL;
}
// match: 0x016B4950
// Sniper2_InventoryGroup_Weapons::IsPrimaryWeapon
bool Sniper2_InventoryGroup_Weapons::IsPrimaryWeapon(unsigned int uWeaponHash) const
{
    bool bIsPrimary = false;
    const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = static_cast<const Sniper2_InventoryWeapon_RangedWeapon *>(GetItem(uWeaponHash));


    ASURA_ASSERT(pxWeapon, "Invalid Weapon pointer in Sniper2_InventoryGroup_Weapons::IsPrimaryWeapon()");
    if (pxWeapon != NULL) {
        bIsPrimary = pxWeapon->IsPrimaryWeapon();
    }
    return bIsPrimary;
}

// match: 0x016B4A70
// Sniper2_InventoryGroup_Weapons::IsItemSelectable
bool Sniper2_InventoryGroup_Weapons::IsItemSelectable(const unsigned int uHash, bool bRequestOverrideDirectSelection) const
{
    const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = static_cast<const Sniper2_InventoryWeapon_RangedWeapon *>(GetItem(uHash));

    ASURA_ASSERT(pxWeapon, "Invalid Weapon pointer in Sniper2_InventoryGroup_Weapons::IsPrimaryWeapon()");
    if (pxWeapon != NULL) {
        if (!pxWeapon->DirectSelectionOnly(bRequestOverrideDirectSelection)) {
            return Sniper2_Inventory_Group::IsItemSelectable(uHash, false);
        }
    }
    return false;
}
