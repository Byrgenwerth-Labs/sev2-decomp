#pragma once

#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Physics/Asura_Physics_Object.h"
#include "Core/Asura_HashedList.h" // guess: the body of FindEntity needs the complete list
class Asura_Chunk_Memory_Stream;
class Asura_Entity;

class Asura_Matrix_3x3;
class Asura_Message;
class Asura_Vector_3;
class Sniper2_InventoryWeapon_RangedWeapon;
class Sniper2_Inventory_System;
class Sniper2_Turret_AnimationHandler;














// vtable: 0x019EAA80
// vtable: 0x019EAB38
// vtable: 0x019EABA8
class Sniper2_ClientEntity_Turret : public Sniper2_ClientEntity_PhysicalObject {
public:
    static Asura_Entity *Create(const Asura_Message *pxMsg);
    virtual Sniper2_InventoryWeapon_RangedWeapon *GetCurrentWeapon() const;
    // match: 0x014DA920
    static Sniper2_ClientEntity_Turret *FindEntity(unsigned int uGUID) { return s_xList.FindEntity(uGUID, true); }
    static const Asura_Hashed_List<Sniper2_ClientEntity_Turret> *GetList() { return &s_xList; } // match: 0x0172F8E0
    void GetMountPosition(Asura_Vector_3 &xPos);
    void GetMountOrientation(Asura_Matrix_3x3 &xOri);
    float GetMaxHorizontalAngle() { return m_fHorizLimit; } // match: 0x015A8550
    float GetMaxVerticalAngle() { return m_fVertLimit; } // match: 0x015A8590
    // match: 0x0174A3C0
    const Asura_Matrix_3x3 *GetStandardOrientation() { return &m_xStandardOri; }
    void SetOccupierGuid(unsigned int uOccupier);
    // match: 0x015FCD20
    unsigned int GetOccupierGuid() const { return m_uOccupier; }
    // match: 0x016CBC50
    bool IsOccupied() const { return m_uOccupier != 999u; }
    bool IsDirectionInFieldOfFire(const Asura_Vector_3 &xDirection) const;
    virtual bool IsLocalPlayer() const;
    // match: 0x015FBA40
    virtual Sniper2_Inventory_System *GetInventorySystem() const { return m_pxInventorySystem; }
    // match: 0x015A8060
    Sniper2_Turret_AnimationHandler *GetTurretAnimationHandler() { return m_pxTurretAnimationHandler; }
    const Sniper2_Turret_AnimationHandler *GetTurretAnimationHandler() const;
    virtual void Update();
    // match: 0x015FBA80
    virtual int GetPhysicsObjectHandle() const { return (m_pxDynamicObject != NULL) ? m_pxDynamicObject->GetHandle() : m_xPhysObjHandle; }
    // match: 0x014DA980
    unsigned int GetActorSettleAnim(bool bLeft) const { return bLeft ? m_uActorSettleLeft : m_uActorSettleRight; }
    unsigned int GetActorMountAnim() const { return m_uActorMount; } // match: 0x015A80A0
    unsigned int GetActorDismountAnim() const { return m_uActorDismount; } // match: 0x015A8E10
protected:
    Sniper2_ClientEntity_Turret();
    virtual ~Sniper2_ClientEntity_Turret();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void CreateAnimationHandler(); // vtable +0xB0
    virtual void PostCreateInitialise();
    virtual void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime);
    void InitialiseInventorySystem();
    void ForceDismountTurret();
public:
    typedef Sniper2_ClientEntity_PhysicalObject PARENT;
protected:
    static Asura_Hashed_List<Sniper2_ClientEntity_Turret> s_xList;
    /* 0x007C */ Sniper2_Turret_AnimationHandler *m_pxTurretAnimationHandler;
    /* 0x0080 */ Sniper2_Inventory_System *m_pxInventorySystem;
    /* 0x0084 */ Asura_Matrix_3x3 m_xStandardOri;
    /* 0x00A8 */ float m_fHorizLimit;
    /* 0x00AC */ float m_fVertLimit;
    /* 0x00B0 */ Asura_Vector_3 m_xSeatPosition;
    /* 0x00BC */ unsigned int m_uOccupier;
    /* 0x00C0 */ bool m_bOccupierLocalPlayer;
    /* 0x00C4 */ int m_xPhysObjHandle;
    /* 0x00C8 */ unsigned int m_uActorSettleLeft;
    /* 0x00CC */ unsigned int m_uActorSettleRight;
    /* 0x00D0 */ unsigned int m_uActorMount;
    /* 0x00D4 */ unsigned int m_uActorDismount;
};
