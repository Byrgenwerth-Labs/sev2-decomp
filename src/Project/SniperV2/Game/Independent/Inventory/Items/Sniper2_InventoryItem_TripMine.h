#pragma once

#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Animation/Asura_Animation_BoneDataModifier.h"
#include "Inventory/Items/Sniper2_InventoryItem_Trap.h"

class Asura_Animation;
class Asura_Bounding_Box;
class Asura_PhysicalObject_AttachmentManager;
class Asura_RGBA;
class Asura_Vector_3;
class Sniper2_Inventory_Group;
class Sniper2_TripWire_BoneDataModifier_Inventory;

// pdbx: 0x24BEE, 224 bytes, vtable 0x01A02870
class Sniper2_InventoryItem_TripMine : public Sniper2_InventoryItem_Trap {
public:
    Sniper2_InventoryItem_TripMine(Sniper2_Inventory_Group &xParentGroup, const unsigned int uBlueprintHash);
    virtual ~Sniper2_InventoryItem_TripMine();
    virtual float GetTimeProportionForHUD() const;
    virtual bool CanUse() const;
    void GetWireEndPosition(Asura_Vector_3 &xPosition) const;
    virtual bool NeedsRenderingWithEntity() const;
    virtual void RenderWithEntity();
    virtual void ExpandEntityRenderAABB(Asura_Bounding_Box &xAABB) const;
    virtual Sniper2_ActorStance GetForcedActorStance() const;
    virtual Sniper2_MovementSpeed GetMovementSpeedLimit() const;
    virtual void InitialiseFromBlueprint();
    virtual bool GetReorientateWhenUsing() const;
    static void SetAlbedoModifier(const Asura_Animation *const pxAnim, const unsigned int uContext, Asura_RGBA &xColour);
    // match: 0x01523010
    Asura_Animation *GetTemporaryMine() const { return m_pxMine; }
    virtual bool CanCancelUsing() const;
protected:
    virtual void OnStateChange(const unsigned int uOldState, const unsigned int uNewState);
    virtual void PlayAnimation(const unsigned int uState);
    virtual void UpdateClientState();
    virtual void UpdateServerState();
    void AttachSecondItem(unsigned int uBPHash, Asura_PhysicalObject_AttachmentManager &xAttachmentManager);
    void SwapSecondItemHand(unsigned int uBPHash, Asura_PhysicalObject_AttachmentManager &xAttachmentManager);
    void DetachSecondItem(Asura_PhysicalObject_AttachmentManager &xAttachmentManager);
    /* 0x0098 */ Asura_Vector_3 m_xMinePosition;
    /* 0x00A4 */ Asura_Quat m_xMineOrientation;
    /* 0x00B4 */ Asura_Animation *m_pxMine;
    /* 0x00B8 */ Asura_Animation *m_pxGhostWire;
    /* 0x00BC */ Sniper2_TripWire_BoneDataModifier_Inventory *m_pxWireEndModifier;
    /* 0x00C0 */ Asura_Animation *m_pxGhostSpike;
    /* 0x00C4 */ unsigned int m_uSecondAttachmentHash;
    /* 0x00C8 */ bool m_bSecondItemAttached;
    /* 0x00CC */ float m_fMinSetDistance;
    /* 0x00D0 */ float m_fMaxSetDistance;
    /* 0x00D4 */ float m_fAutoCancelProportionalRange;
    /* 0x00D8 */ float m_fAutoCancelTime;
    /* 0x00DC */ float m_fAutoCancelTimer;
private:
    void CreateTripMine();
    void CreateTemporaryMine();
    void DestroyTemporaryMine();
    static Sniper2_InventoryItem_TripMine *s_pxCurrentAlbedoModifierMine;
public:
    typedef Sniper2_InventoryItem_Trap PARENT;
};

// match: 0x016BF1E0
inline bool Sniper2_InventoryItem_TripMine::NeedsRenderingWithEntity() const { return IsUsing(false); }
// match: 0x016BF240
inline bool Sniper2_InventoryItem_TripMine::GetReorientateWhenUsing() const { return GetCurrentState() != USING; }
// match: 0x016BF2A0
inline bool Sniper2_InventoryItem_TripMine::CanCancelUsing() const { return true; }







































// pdbx: 0x11F6D, 16 bytes, vtable 0x019E83F8

class Sniper2_TripWire_BoneDataModifier : public Asura_Animation_BoneDataModifier {

public:
    Sniper2_TripWire_BoneDataModifier(Asura_Animation *pxWire);
    // match: 0x015D0AA0
    // Sniper2_TripWire_BoneDataModifier::~Sniper2_TripWire_BoneDataModifier
    virtual ~Sniper2_TripWire_BoneDataModifier() { }
    virtual void UpdateBoneData(const int iFirstBone, const int iLastBone);
protected:
    virtual void GetWireEndPosition(Asura_Vector_3 &) const = 0; // vtable +0x10
    typedef Asura_Animation_BoneDataModifier PARENT;
};
// pdbx: 0x11F5D, 20 bytes, vtable 0x01A02A6C

class Sniper2_TripWire_BoneDataModifier_Inventory : public Sniper2_TripWire_BoneDataModifier {

public:
    Sniper2_TripWire_BoneDataModifier_Inventory(Asura_Animation *pxWire, const Sniper2_InventoryItem_TripMine &xOwner);
    // match: 0x016C2A80
    // Sniper2_TripWire_BoneDataModifier_Inventory::~Sniper2_TripWire_BoneDataModifier_Inventory
    virtual ~Sniper2_TripWire_BoneDataModifier_Inventory() { }
protected:
    virtual void GetWireEndPosition(Asura_Vector_3 &xPosition) const;
private:
    /* 0x0010 */ const Sniper2_InventoryItem_TripMine &m_xOwner;
    typedef Sniper2_TripWire_BoneDataModifier PARENT;
};
