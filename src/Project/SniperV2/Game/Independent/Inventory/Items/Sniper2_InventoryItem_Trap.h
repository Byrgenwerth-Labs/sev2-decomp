#pragma once

#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Inventory/Sniper2_Inventory_Item.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Sniper2_Interpolator.h"
class Sniper2_Inventory_Group;
class Sniper2_Message_CreateTrap;
class Sniper2_ServerEntity_Trap;
// vtable: 0x01A02668
class Sniper2_InventoryItem_Trap : public Sniper2_Inventory_Item {
public:
    enum TrapUsageTypes {
        UT_PLANT = 1,
        NUM_TRAP_USAGE_TYPES = 2,
    };
    enum TrapType {
        SNIPER2_LANDMINE = 0,
        SNIPER2_TRIPWIRE = 1,
        SNIPER2_TNT = 2,
        NUM_TRAP_TYPES = 3,
    };
    enum TrapTransitionType {
        TT_ABORTPLACEMENT = 2,
        TT_NUM_TRAP_TRANSITION_TYPES = 3,
    };
    Sniper2_InventoryItem_Trap(Sniper2_Inventory_Group &xParentGroup, const unsigned int uBlueprintHash);
private:
    Sniper2_InventoryItem_Trap();
    Sniper2_InventoryItem_Trap(const Sniper2_InventoryItem_Trap &);
public:
    virtual ~Sniper2_InventoryItem_Trap();
    virtual float GetTimeProportionForHUD() const; // vtable +0xC0
    virtual bool CanUse() const;
    virtual bool GetCanUseIdling(const bool bInstant, const unsigned int uTransitionType) const;
    virtual bool GetCanUseUsageType(const unsigned int uUsageType, const unsigned int uTransitionType) const;
    virtual void InitialiseFromBlueprint();
    static Sniper2_ServerEntity_Trap *CreateTrapFromMessage(const Sniper2_Message_CreateTrap *pxData, unsigned int uOwnerGuid);


















    // match: 0x016BD340
    virtual unsigned int GetUsageType() const { return UT_PLANT; }

    // match: 0x016BD380
    virtual Sniper2_MovementSpeed GetMovementSpeedLimit() const
    {

        return IsUsing(false) ? SNIPER2_MOVESPEED_IDLE : SNIPER2_MOVESPEED_FAST; }


    // match: 0x016BD3F0
    virtual bool GetReorientateWhenUsing() const { return true; }
    // match: 0x016BD430
    virtual bool AllowTurning() const { return !IsUsing(true); }
protected:
    virtual void OnStateChange(const unsigned int uOldState, const unsigned int uNewState);
    virtual bool IsAnimPlaying() const; // vtable +0xC4
    virtual void PlayAnimation(const unsigned int uState); // vtable +0xC8
    virtual void UpdateClientState();
    virtual void UpdateServerState();
    bool CanPlaceTrap() const;
    /* 0x005C */ float m_fPlacingTime;
    /* 0x0060 */ float m_fMaxWireWidth;
    /* 0x0064 */ float m_fPlacingDistance;
    /* 0x0068 */ Sniper2_InventoryItem_Trap::TrapType m_eTrapType;
    /* 0x006C */ mutable Asura_Vector_3 m_xTargetPos;
    /* 0x0078 */ mutable Asura_Quat m_xTargetOri;
    /* 0x0088 */ mutable unsigned int m_uCanPlaceTestFrameStamp;
    /* 0x008C */ mutable bool m_bCanPlaceAtTargetPos;
    union {
        /* 0x0090 */ unsigned int m_uUsingStatusFlags;
        struct {
            /* 0x0090:0 */ unsigned int m_bItemAttached : 1;
            /* 0x0090:1 */ unsigned int m_bWeaponStowed : 1;
        };
    };
    /* 0x0094 */ unsigned int m_uPlacingAACAHash;
private:
    void CreateTrap();
public:
    typedef Sniper2_Inventory_Item PARENT;
private:
    Sniper2_InventoryItem_Trap &operator=(const Sniper2_InventoryItem_Trap &);
};
