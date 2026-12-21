#pragma once

#include "Inventory/Sniper2_Inventory_Item.h"
#include "Inventory/Items/Weapons/Sniper2_RangedWeapon_ClientEffectsHandler.h"
class Asura_Animation;
class Asura_Chunk_Memory_Stream;
class Asura_PhysicalObject_AttachmentManager;
class Sniper2_ClientEntity_Actor;
class Sniper2_Inventory_Group;

// pdbx: 0x247A4, 192 bytes, vtable 0x01A02C48
class Sniper2_InventoryItem_Weapon : public Sniper2_Inventory_Item {
public:
    enum WeaponUsageType {
        UT_RELOAD_ALL = 1,
        NUM_WEAPON_USAGE_TYPES = 2,
    };
    enum WeaponTransitionType {
        TT_DEAD = 4,
        NUM_WEAPON_TRANSITION_TYPES = 5,
    };
    enum WeaponLocationType {
        LT_HOLSTERED = 0,
        LT_RIGHTHAND = 1,
        LT_LEFTHAND = 2,
        NUM_WEAPON_LOCATION_TYPES = 3,
    };
    Sniper2_InventoryItem_Weapon(Sniper2InventoryItemType eType, Sniper2_Inventory_Group &xParentGroup, const unsigned int uBlueprintHash);
private:
    Sniper2_InventoryItem_Weapon();
    Sniper2_InventoryItem_Weapon(const Sniper2_InventoryItem_Weapon &);
public:
    virtual ~Sniper2_InventoryItem_Weapon();
    virtual void PostLoadInitialise();
    virtual void Update();
    virtual void ProcessPlayerInput(const Sniper2_ClientEntity_Actor &) = 0; // vtable +0xC0
    void SetWeaponSlot(const unsigned int uWeaponSlot) { SetPriority(uWeaponSlot); }
    unsigned int GetWeaponSlot() const { return GetPriority(); }
    virtual unsigned int GetAmmoType() const; // vtable +0xC4
    virtual unsigned int GetCurrentAmmoQuantity() const; // vtable +0xC8
    virtual void SetCurrentAmmoQuantity(const unsigned int uQuantity); // vtable +0xCC
    virtual unsigned int IncreaseAmmoQuantity(const unsigned int uQuantity); // vtable +0xD0
    virtual unsigned int DecreaseAmmoQuantity(const unsigned int uQuantity); // vtable +0xD4
    virtual Asura_Animation *GetSkin(); // vtable +0xD8
    virtual void SetMessagedQuantity(const unsigned int uQuantity);
    virtual unsigned int GetMessagedQuantity() const;
    virtual void InitialiseFromBlueprint();
    virtual void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream);
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    virtual void StartUsing(const unsigned int) = 0; // vtable +0xDC
    virtual void StopUsing(const unsigned int, bool) = 0; // vtable +0xE0
    bool HandleZoomChange(float fZoomIO);
    bool HandleZoomChange(bool bIn, bool bOut);
    void ForceCurrentWeaponZoom(float fValue);
    float GetWeaponZoomMax() const { return m_fWeaponZoomMax; }
    float GetWeaponZoomMin() const { return m_fWeaponZoomMin; }
    float GetWeaponZoomSpeedScale() const;
    // match: 0x016FC580
    float GetCurrentWeaponZoom() const { return m_fCurrentZoomLevel; }
    // match: 0x01714FB0
    // Sniper2_InventoryItem_Weapon::ResetCurrenZoomLevel
    void ResetCurrenZoomLevel() { m_fCurrentZoomLevel = m_fDefaultZoomLevel; }
    unsigned int GetNumZoomSteps() const;
    float GetWeaponZoomADS() const { return m_fWeaponZoomADS; }
    unsigned int GetVibrationHash() const;
    virtual float GetPenetrationStrength(); // vtable +0xE4
    virtual float GetUnaffectedRange(); // vtable +0xE8
    virtual float GetDamage(); // vtable +0xEC
    unsigned int GetActivationActorAnim(unsigned int *puDelta) const;
    unsigned int GetDeactivationActorAnim(unsigned int *puDelta) const;
    virtual float GetSpreadParametric() const; // vtable +0xF0
    virtual float GetPrimaryMinSpread() const; // vtable +0xF4
    virtual float GetPrimaryMaxSpread() const; // vtable +0xF8
    virtual float GetSpeedRestriction() const; // vtable +0xFC
    virtual bool ReadyToFire() const; // vtable +0x100
    virtual bool IsSelectable() const;
    virtual bool GetCanUseUsageType(const unsigned int uUsageType, const unsigned int uTransitionType) const;
    bool IsAlwaysAttached() const;
    bool IsOneHanded() const;
    bool IsWeaponHolstered() const;
    void SetWeaponHolstered(const bool bHolstered);
    virtual bool GetIgnoreNearbyObstructions() const; // vtable +0x104
    unsigned int GetWeaponAnimBP() const;
    // match: 0x01569570
    unsigned int GetLocationID(Sniper2_InventoryItem_Weapon::WeaponLocationType eType) const { return m_auLocations[eType]; }
    // match: 0x016B4A30
    bool IsPrimaryWeapon() const { return m_bPrimaryWeapon; }
    // match: 0x016B4B60
    bool DirectSelectionOnly(bool bRequestOverrideDirectSelection) const { if (bRequestOverrideDirectSelection && m_bAllowOverrideDirectSelection) {    return false; }  return m_bDirectSelectionOnly; }
    void SetCurrentZoomStep(unsigned int);
    unsigned int GetNumOfZoomSteps() const;
    float GetFlinchWeightModifier() { return m_fFlinchWeightModifier; }
protected:
    /* 0x005C */ bool m_bIsAlwaysAttached;
    /* 0x0060 */ float m_fWeaponZoomMax;
    /* 0x0064 */ float m_fWeaponZoomMin;
    /* 0x0068 */ float m_fWeaponZoomADS;
    /* 0x006C */ float m_fWeaponZoomSpeedScale;
    /* 0x0070 */ float m_fCurrentZoomLevel;
    /* 0x0074 */ float m_fDefaultZoomLevel;
    /* 0x0078 */ unsigned int m_uNumZoomSteps;
    /* 0x007C */ unsigned int m_uCurZoomStep;
    /* 0x0080 */ float m_fPenetrationStrength;
    /* 0x0084 */ float m_fAIWhizzByRadius;
    /* 0x0088 */ float m_fWhizzByRadius;
    /* 0x008C */ float m_fDamageAtMaxRange;
    /* 0x0090 */ float m_fUnaffectedRange;
    /* 0x0094 */ float m_fDamage;
    /* 0x0098 */ float m_fFlinchWeightModifier;
    /* 0x009C */ unsigned int m_uWeaponAnimBP;
    /* 0x00A0 */ unsigned int m_auLocations[3];
    /* 0x00AC */ bool m_bPrimaryWeapon;
    /* 0x00AD */ bool m_bDirectSelectionOnly;
    /* 0x00AE */ bool m_bAllowOverrideDirectSelection;
    /* 0x00B0 */ unsigned int m_uVibrationHash;
    /* 0x00B4 */ float m_fMaxAutoTargetRange;
    /* 0x00B8 */ float m_fMinAutoTargetDP;
    const Sniper2_InventoryItem_Weapon *GetClientWeapon() const;
    virtual void OnStateChange(const unsigned int uOldState, const unsigned int uNewState);
    virtual void UpdateClientState();
    virtual void UpdateServerState();
    virtual void SkipClientState();
    virtual void SkipServerState();
    virtual void AttachItem(unsigned int uBPHash, Asura_PhysicalObject_AttachmentManager &xAttachmentManager);
    virtual void DetachItem(Asura_PhysicalObject_AttachmentManager &xAttachmentManager);
public:
    typedef Sniper2_Inventory_Item PARENT;
private:
    union {
        /* 0x00BC */ unsigned int m_uFlags;
        /* 0x00BC:0 */ unsigned int m_bIsOneHanded : 1;
    };
    Sniper2_InventoryItem_Weapon &operator=(const Sniper2_InventoryItem_Weapon &);
};
