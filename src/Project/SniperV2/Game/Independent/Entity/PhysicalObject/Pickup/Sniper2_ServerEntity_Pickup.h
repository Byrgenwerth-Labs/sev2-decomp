#pragma once
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Container/Asura_ContainerWrapper.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PickupObject.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Inventory/Sniper2_Inventory_Item.h"

class Asura_Blueprint;
class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_Vector_3;
// vtable: 0x019E7BB0
// vtable: 0x019E7C48
// vtable: 0x019E7CDC
// vtable: 0x019E7CF8
// pdbx: 0x24D8E, 480 bytes
#pragma warning(push)
#pragma warning(disable : 4250)
class Sniper2_ServerEntity_Pickup : public Sniper2_ServerEntity_PhysicalObject, public Asura_ServerEntity_PickupObject {
public:
    Sniper2_ServerEntity_Pickup(unsigned short usClassification, unsigned int uGUID);
    virtual ~Sniper2_ServerEntity_Pickup();




    // match: 0x0150EE40
    static Asura_Entity *Create(unsigned int uGUID) { return new Sniper2_ServerEntity_Pickup(AsuraEntityClass_PickupObject, uGUID); }
    static Sniper2_ServerEntity_Pickup *Create(unsigned int uGUID, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xImpulse, const Asura_Vector_3 &xAngularImpulse, unsigned int uPickupBPHash, int iQuantity, bool bCosmetic, bool bPhysics);






    // match: 0x0157E6F0
    static Sniper2_ServerEntity_Pickup *FindEntity(unsigned int uGUID) { return s_xList.FindEntity(uGUID, true); }
    static const Asura_Hashed_List<Sniper2_ServerEntity_Pickup> *GetList();
    virtual bool HandleMessage(const Asura_Message *pxMsg);
    virtual void Update();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;



    // match: 0x015CD680
    virtual bool CanBeSavedToChunk() const { return !m_bCosmetic; }
    virtual void PostLoadInitialise();
    unsigned int GetAmmoBPHash();
    unsigned int GetItemBPHash();
    unsigned int GetWeaponBPHash();


    // match: 0x0157E750
    SNIPER2_PICKUP_TYPE GetPickupType() { return m_ePickupType; }
    SNIPER2_WEAPON_TYPE GetWeaponType();
    SNIPER2_PICKUP_ITEM_TYPE GetItemType();
    unsigned int GetQuantity();
    // match: 0x015CBB00
    void SetQuantity(unsigned int uQuantity) { m_uQuantity = uQuantity; }
    // match: 0x0157E790
    int GetGoldIndex() { return m_iGoldIndex; }
    bool WasDropped() const;
protected:
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void MakeClientUpdateMessage();
    static void DestroyLowestPriorityPickup();
public:
    typedef Sniper2_ServerEntity_PhysicalObject PARENT;
    typedef Asura_ServerEntity_PickupObject PARENT_ASURA;
private:
    /* 0x0110 */ unsigned int m_uAmmoBlueprintHash;
    /* 0x0114 */ unsigned int m_uItemBlueprintHash;
    /* 0x0118 */ unsigned int m_uWeaponBlueprintHash;
    /* 0x011C */ SNIPER2_PICKUP_TYPE m_ePickupType;
    /* 0x0120 */ SNIPER2_WEAPON_TYPE m_eWeaponType;
    /* 0x0124 */ SNIPER2_PICKUP_ITEM_TYPE m_eItemType;
    /* 0x0128 */ unsigned int m_uQuantity;
    /* 0x012C */ int m_iGoldIndex;
    /* 0x0130 */ unsigned int m_uPickUpSound;
    /* 0x0134 */ unsigned int m_uPickUpSoundDirect;
    /* 0x0138 */ unsigned int m_uInfoPromptTextPage;
    /* 0x013C */ unsigned int m_uInfoPromptTextID;
    /* 0x0140 */ float m_fCreateTime;
    /* 0x0144 */ bool m_bCosmetic;
    /* 0x0145 */ bool m_bDropped;
    static const unsigned int uCURRENT_CHUNK_VERSION = 3;
    static const unsigned int uMIN_SUPPORTED_CHUNK_VERSION = 0;
    static Asura_Hashed_List<Sniper2_ServerEntity_Pickup> s_xList;
    static Asura_Hashed_List<Sniper2_ServerEntity_Pickup> s_xDroppedList;
};
#pragma warning(pop)
