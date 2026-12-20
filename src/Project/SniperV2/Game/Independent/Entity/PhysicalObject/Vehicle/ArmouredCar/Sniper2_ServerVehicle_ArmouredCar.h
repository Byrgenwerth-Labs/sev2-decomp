#pragma once

#include "Entity/PhysicalObject/Vehicle/Sniper2_ServerEntity_Vehicle.h"

class Asura_Blueprint;
class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_Vector_3;
class Sniper2_EntityDamage_RequestVictim;
class Sniper2_InventoryWeapon_RangedWeapon;
class Sniper2_Inventory_System;

// pdbx: 0x24836, 528 bytes, vtable 0x019EA2E8
class Sniper2_ServerVehicle_ArmouredCar : public Sniper2_ServerEntity_Vehicle {
public:
    enum {
        CURRENT_TRUCK_CHUNK_VERSION = 1,
    };
    typedef Sniper2_ServerEntity_Vehicle PARENT;
    static Asura_Entity *Create(unsigned int uGUID);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Update();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void PostLoadInitialise();
    virtual void OnEntityActivate();
    virtual void OnEntityDeactivate();
    virtual void PreDestructionShutdown();
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void TakeDamageExtended(const Sniper2_EntityDamage_RequestVictim &xDamage, const bool bForceFatal, const bool bSendMessageToClient);
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    virtual void SetMovementAngle(float fAngle);
    virtual float GetMovementAngle() const;
    virtual void SetTargetTurnDirection(Asura_Vector_3 &xTurnDir);
    virtual const Asura_Vector_3 &GetTargetTurnDirection() const;
    static Sniper2_ServerVehicle_ArmouredCar *FindEntity(unsigned int);
    static const Asura_Hashed_List<Sniper2_ServerVehicle_ArmouredCar> *GetList();
    void GetTurretPivotPosition(Asura_Vector_3 &xPosition) const;
    Sniper2_InventoryWeapon_RangedWeapon *GetSecondaryGun();
    Sniper2_InventoryWeapon_RangedWeapon *GetMainGun();
    const Asura_Vector_3 &GetTurretAimDirection() const;
    void SetTurretAimDirection(Asura_Vector_3 &xAimDir);
    float GetTimeToPlayTurretAnimUntil() const;
    bool GetTurretAnimDirectionIsLeft() const;
    void SetTimeToPlayTurretAnimUntil(float fTime);
    void SetTurretAnimDirectionIsLeft(bool bDirIsLeft);
    virtual const Asura_Vector_3 &GetAimDirection() const;
    void SetAimDirection(Asura_Vector_3 &xAimDir);
    virtual Sniper2_Inventory_System *GetInventorySystem() const;
    virtual bool IsHostileToPlayer(bool bCheckAlive) const;
    virtual unsigned int CountPassengers() const;
protected:
    Sniper2_ServerVehicle_ArmouredCar(unsigned short usClassification, unsigned int uGUID);
    virtual ~Sniper2_ServerVehicle_ArmouredCar();
    virtual void MakeClientUpdateMessage();
    void SetupInventory();
    void InitialiseInventoryFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual unsigned int GetNumberOfFuelCaps() const;
    virtual unsigned int GetCapHash(unsigned int uIndex) const;
    virtual unsigned int GetInitialStateForDestroyedContainer(bool bFuelCapKill, unsigned int uFuelCapIndex);
private:
    /* 0x0130 */ Sniper2_Inventory_System *m_pxInventorySystem;
    /* 0x0134 */ unsigned int m_uMainGunWeaponBP;
    /* 0x0138 */ unsigned int m_uSecondaryGunWeaponBP;
    /* 0x013C */ float m_fMovementAngle;
    /* 0x0140 */ Asura_Vector_3 m_xTargetTurnDirection;
    /* 0x014C */ Asura_Vector_3 m_xTurretAimDir;
    /* 0x0158 */ Asura_Vector_3 m_xAimDirection;
    /* 0x0164 */ float m_fTimeToPlayTurretAnimUntil;
    /* 0x0168 */ bool m_bTurretAnimDirectionIsLeft;
public:
private:
    static Asura_Hashed_List<Sniper2_ServerVehicle_ArmouredCar> s_xList;
};
