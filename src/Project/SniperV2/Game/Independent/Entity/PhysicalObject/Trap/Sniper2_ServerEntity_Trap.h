#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Inventory/Items/Sniper2_InventoryItem_Trap.h"
class Asura_Blueprint;
class Asura_Bounding_Box;
class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_Message;
class Asura_OBB;
class Sniper2_EntityDamage_ApplyToEntity;
class Sniper2_Message_CreateTrap;
// vtable: 0x019E8428
// vtable: 0x019E84C0
// vtable: 0x019E8558
class Sniper2_ServerEntity_Trap : public Sniper2_ServerEntity_PhysicalObject {
public:
    Sniper2_ServerEntity_Trap(unsigned short usClassification, unsigned int uGuid, unsigned int uOwnerGuid);
    virtual ~Sniper2_ServerEntity_Trap();
    void Explode();











    // match: 0x015D3250
    float GetCreationTimeStamp() const { return m_fCreationTimestamp; }
    unsigned int GetPlayerWhoDestroyedThisTrap();
    virtual void SetThisAndClientsAsDestroyed(); // vtable +0x58
    virtual void Update();
    virtual void OnApplyDamage(const Sniper2_EntityDamage_ApplyToEntity &xDamage);
    virtual bool LOSTest(const Asura_LOS_InputData *pxInputData, Asura_LOS_OutputData *pxOutputData) const;
    bool VolumeOverlapsTrigger(const Asura_Bounding_Box &xBox) const;
    void SetBlueprintHashes(unsigned int uBPType, unsigned int uBP);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    virtual void HandleCreateMessage(const Sniper2_Message_CreateTrap &xData); // vtable +0x5C
    static Sniper2_ServerEntity_Trap *Create(const Asura_Message *pxMsg);
    static Sniper2_ServerEntity_Trap *Create(const Sniper2_Message_CreateTrap *pxData, const unsigned int uOwnerGuid);
    static Asura_Entity *CreateForChunkRead(unsigned int uGuid);








    // match: 0x0160BC10
    static const Asura_Hashed_List<Sniper2_ServerEntity_Trap> *GetList() { return &s_xList; }
    static Sniper2_ServerEntity_Trap *FindEntity(unsigned int);
protected:
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    unsigned int GetTriggeringGuid() const;
    virtual void GetTriggerOBB(Asura_OBB &xOBB) const; // vtable +0x60
    /* 0x007C */ unsigned int m_uPFXExplosion;
    /* 0x0080 */ unsigned int m_uRadialDamageTypeHash;
    /* 0x0084 */ Asura_Bounding_Box m_xBoomBox;
    /* 0x009C */ bool m_bCanBeShot;
    /* 0x009D */ bool m_bContact;
    /* 0x009E */ bool m_bExploded;
    /* 0x00A0 */ float m_fNearRange;
    /* 0x00A4 */ float m_fFarRange;
    /* 0x00A8 */ float m_fDamageNear;
    /* 0x00AC */ float m_fCreationTimestamp;
    /* 0x00B0 */ float m_fTimeBeforeActive;
    /* 0x00B4 */ unsigned int m_uDestroyedByPlayer;
    /* 0x00B8 */ unsigned int m_uAttacker;
    /* 0x00BC */ unsigned int m_uDamageTicket;
    /* 0x00C0 */ Sniper2_InventoryItem_Trap::TrapType m_eTrapType;
public:
    typedef Sniper2_ServerEntity_PhysicalObject PARENT;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
    static Asura_Hashed_List<Sniper2_ServerEntity_Trap> s_xList;
};
