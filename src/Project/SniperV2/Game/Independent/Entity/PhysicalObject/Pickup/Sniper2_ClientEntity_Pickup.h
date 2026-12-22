#pragma once
#include "Entity/Container/Asura_ContainerWrapper.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PickupObject.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Inventory/Sniper2_Inventory_Item.h"
class Asura_Chunk_Memory_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Sniper2_Message_Pickup_ClientUpdate;
// vtable: 0x019E77A8
// vtable: 0x019E7860
// pdbx: 0x24BF9, 512 bytes
#pragma warning(push)
#pragma warning(disable : 4250)
class Sniper2_ClientEntity_Pickup : public Sniper2_ClientEntity_PhysicalObject, public Asura_ClientEntity_PickupObject {
public:
    static Asura_Entity *Create(const Asura_Message *pxMsg);
    // match: 0x0154D860
    static Sniper2_ClientEntity_Pickup *FindEntity(unsigned int uGUID) { return s_xList.FindEntity(uGUID, true); }
    static const Asura_Hashed_List<Sniper2_ClientEntity_Pickup> *GetList() { return &s_xList; } // match: 0x016FAB20
    virtual bool HandleMessage(const Asura_Message *pxMsg);
    virtual void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime);
    // match: 0x0154C040
    unsigned int GetAmmoBPHash() const { return m_uAmmoBlueprintHash; }
    // match: 0x0154C080
    unsigned int GetItemBPHash() const { return m_uItemBlueprintHash; }
    // match: 0x0154C0C0
    unsigned int GetWeaponBPHash() const { return m_uWeaponBlueprintHash; }
    // match: 0x0154A470
    SNIPER2_PICKUP_TYPE GetPickupType() const { return m_ePickupType; }
    // match: 0x0154A390
    SNIPER2_WEAPON_TYPE GetWeaponType() const { return m_eWeaponType; }
    SNIPER2_PICKUP_ITEM_TYPE GetItemType() const;
    // match: 0x01553D60
    unsigned int GetQuantity() const { return m_uQuantity; }
    int GetGoldIndex() const;
    // match: 0x0154A3D0
    bool GetCollected() const { return m_bCollected; }
    // match: 0x0154C100
    void SetCollected(bool bCollected) { m_bCollected = bCollected; }
    // match: 0x0154A410
    bool IsCrate() const { return GetPickupType() == PICKUP_TYPE_CRATE; }
    bool WasDropped() const { return m_bDropped; } // match: 0x016FAB60
    // match: 0x0154A4B0
    bool IsCosmetic() const { return m_bCosmetic; }
    // match: 0x01553DA0
    unsigned int GetSoundEvent() const { return m_uPickUpSound; }
    // match: 0x0154D8C0
    unsigned int GetSoundEventDirect() const { return m_uPickUpSoundDirect; }
    // match: 0x015CAA10
    virtual void Update() { Asura_ClientEntity_PickupObject::Update(); Sniper2_ClientEntity_PhysicalObject::Update(); }
    // match: 0x0170A0A0
    unsigned int GetInfoPromptTextPage() const { return m_uInfoPromptTextPage; }
    // match: 0x0170A0E0
    unsigned int GetInfoPromptTextID() const { return m_uInfoPromptTextID; }
protected:
    Sniper2_ClientEntity_Pickup(unsigned short usClassification);
    virtual ~Sniper2_ClientEntity_Pickup();
    virtual void PostCreateInitialise();
    void ProcessClientUpdate(const Sniper2_Message_Pickup_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri);
    virtual bool ShouldUseAttachment(unsigned int uIndex) const;
public:
    typedef Sniper2_ClientEntity_PhysicalObject PARENT;
    typedef Asura_ClientEntity_PickupObject PARENT_ASURA;
private:
    /* 0x00A0 */ unsigned int m_uAmmoBlueprintHash;
    /* 0x00A4 */ unsigned int m_uItemBlueprintHash;
    /* 0x00A8 */ unsigned int m_uWeaponBlueprintHash;
    /* 0x00AC */ SNIPER2_PICKUP_TYPE m_ePickupType;
    /* 0x00B0 */ SNIPER2_WEAPON_TYPE m_eWeaponType;
    /* 0x00B4 */ SNIPER2_PICKUP_ITEM_TYPE m_eItemType;
    /* 0x00B8 */ unsigned int m_uQuantity;
    /* 0x00BC */ int m_iGoldIndex;
    /* 0x00C0 */ bool m_bCollected;
    /* 0x00C1 */ bool m_bDropped;
    /* 0x00C2 */ bool m_bCosmetic;
    /* 0x00C4 */ unsigned int m_uPickUpSound;
    /* 0x00C8 */ unsigned int m_uPickUpSoundDirect;
    /* 0x00CC */ unsigned int m_uInfoPromptTextPage;
    /* 0x00D0 */ unsigned int m_uInfoPromptTextID;
    static Asura_Hashed_List<Sniper2_ClientEntity_Pickup> s_xList;
};
#pragma warning(pop)
