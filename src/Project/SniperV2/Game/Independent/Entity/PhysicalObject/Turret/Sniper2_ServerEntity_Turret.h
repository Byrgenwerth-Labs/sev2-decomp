#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
class Asura_Blueprint;
class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_Entity;
class Asura_Message;
class Asura_Vector_3;
class Sniper2_InventoryWeapon_RangedWeapon;
class Sniper2_Inventory_System;
class Sniper2_ServerEntity_Actor;
// vtable: 0x019EAE70
// vtable: 0x019EAF08
// vtable: 0x019EAFA0
class Sniper2_ServerEntity_Turret : public Sniper2_ServerEntity_PhysicalObject {
public:
    enum {
        CURRENT_CHUNK_VERSION = 1,
    };
    Sniper2_ServerEntity_Turret(unsigned int uGUID);
    virtual ~Sniper2_ServerEntity_Turret();
    static Sniper2_ServerEntity_Turret *FindEntity(unsigned int uGuid);
    // match: 0x015FEA20
    static const Asura_Hashed_List<Sniper2_ServerEntity_Turret> *GetList() { return &s_xList; }
    static Asura_Entity *Create(unsigned int uGUID);
    static unsigned int GetTurretInUseRange(const Sniper2_ServerEntity_Actor *pxActor);
    void GetMountPosition(Asura_Vector_3 &xPosition);
    void UpdateIgnorePhysics();
    // match: 0x015FEF70
    void SetOccupierGuid(unsigned int uOccupier) { m_uOccupier = uOccupier; }
    unsigned int GetOccupierGuid() const;
    // match: 0x015FDB70
    virtual Sniper2_Inventory_System *GetInventorySystem() const { return m_pxInventorySystem; }
    virtual Sniper2_InventoryWeapon_RangedWeapon *GetCurrentWeapon() const;
    bool IsPositionInFieldOfFire(const Asura_Vector_3 &xPosition) const;
    virtual void Update();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void PostLoadInitialise();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    void SetupInventory();
    float GetHorizAngleLimit() const;
    float GetVertAngleLimit() const;
    // match: 0x015FEFC0
    float GetDelayForRemanning() const { return m_fDelayForRemanning; }
    // match: 0x01640230
    float GetTimeForNextOccupancy() const { return m_fTimeForNextOccupancy; }
protected:
    virtual void OnEntityDeactivateMessage();
    void ForceDismount();
private:
    static Asura_Hashed_List<Sniper2_ServerEntity_Turret> s_xList;
public:
    typedef Sniper2_ServerEntity_PhysicalObject PARENT;
private:
    /* 0x007C */ Sniper2_Inventory_System *m_pxInventorySystem;
    /* 0x0080 */ unsigned int m_uWeaponBP;
    /* 0x0084 */ float m_fHorizLimit;
    /* 0x0088 */ float m_fVertLimit;
    /* 0x008C */ Asura_Vector_3 m_xSeatPosition;
    /* 0x0098 */ unsigned int m_uOccupier;
    /* 0x009C */ float m_fDelayForRemanning;
    /* 0x00A0 */ float m_fTimeForNextOccupancy;
public:
};

// match: 0x0143D1A0
inline Sniper2_ServerEntity_Turret *Sniper2_ServerEntity_Turret::FindEntity(unsigned int uGuid) { return Sniper2_ServerEntity_Turret::s_xList.FindEntity(uGuid, true); }

// match: 0x0143D200
inline unsigned int Sniper2_ServerEntity_Turret::GetOccupierGuid() const { return m_uOccupier; }
