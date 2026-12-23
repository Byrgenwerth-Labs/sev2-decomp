#pragma once

#include "Core/Asura_HashedList.h"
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
// vtable: 0x019E9630
// vtable: 0x019E96C8
// vtable: 0x019E9760
class Sniper2_ServerVehicle_Tank : public Sniper2_ServerEntity_Vehicle {
public:
    enum {
        CURRENT_TANK_CHUNK_VERSION = 5,
    };
    static Asura_Entity *Create(unsigned int uGUID);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Update();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    virtual void PostLoadInitialise();
    virtual void PreDestructionShutdown();
    virtual void OnEntityActivate();
    virtual void OnEntityDeactivate();
    virtual void SetupInventory(); // vtable +0xB0
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void InitialiseInventoryFromBlueprint(const Asura_Blueprint &xBlueprint); // vtable +0xB4
    virtual void TakeDamageExtended(const Sniper2_EntityDamage_RequestVictim &xDamage, const bool bForceFatal, const bool bSendMessageToClient);
    Sniper2_InventoryWeapon_RangedWeapon *GetMainGun();
    Sniper2_InventoryWeapon_RangedWeapon *GetSecondaryGun();














    // match: 0x015E7C30
    virtual Sniper2_Inventory_System *GetInventorySystem() const { return m_pxInventorySystem; }
    // match: 0x015E7C70
    virtual const Asura_Vector_3 &GetAimDirection() const { return m_xAimDirection; }
    // match: 0x014A3180
    void SetAimDirection(Asura_Vector_3 &xAimDir) { m_xAimDirection = xAimDir; }
    // match: 0x015E3250
    const Asura_Vector_3 &GetMGAimDirection() const { return m_xMGAimDir; }
    // match: 0x014A1750
    void SetMGAimDirection(Asura_Vector_3 &xAimDir) { m_xMGAimDir = xAimDir; }
    // match: 0x015E3290
    const Asura_Vector_3 &GetTurretAimDirection() const { return m_xTurretAimDir; }
    // match: 0x014A2C50
    void SetTurretAimDirection(Asura_Vector_3 &xAimDir) { m_xTurretAimDir = xAimDir; }
    // match: 0x01473620
    static Sniper2_ServerVehicle_Tank *FindEntity(unsigned int uGUID) { return s_xList.FindEntity(uGUID); }







    static const Asura_Hashed_List<Sniper2_ServerVehicle_Tank> *GetList();
    // match: 0x015E32D0
    float GetTimeToPlayTurretAnimUntil() const { return m_fTimeToPlayTurretAnimUntil; }
    // match: 0x015E3310
    bool GetTurretAnimDirectionIsLeft() const { return m_bTurretAnimDirectionIsLeft; }
    // match: 0x014A40C0
    void SetTimeToPlayTurretAnimUntil(float fTime) { m_fTimeToPlayTurretAnimUntil = fTime; }
    // match: 0x014A4110
    void SetTurretAnimDirectionIsLeft(bool bDirIsLeft) { m_bTurretAnimDirectionIsLeft = bDirIsLeft; }
    void GetTurretPivotPosition(Asura_Vector_3 &xPosition) const;
    // match: 0x01479390
    bool GetStopForThreat() const { return m_bStopForThreat; }
    // match: 0x014D65F0
    unsigned int GetCommanderGuid() const { return m_uCommanderGuid; }
    virtual bool IsAPassenger(const unsigned int uGuid) const;
    virtual unsigned int CountPassengers() const;

    // match: 0x01479670
    bool GetIsDriverKilled() const { return m_bDriverKilled; }
    // match: 0x015E7CB0
    virtual bool IsHostileToPlayer(bool bCheckAlive) const { return true; }
    void CommanderIsEmerged() { m_bCommanderIsEmerged = true; } // match: 0x015B3610
    void CommanderIsUnemerged() { m_bCommanderIsEmerged = false; } // match: 0x015B4000
    // match: 0x0157F7D0
    bool GetIsCommanderEmerged() const { return m_bCommanderIsEmerged; }
protected:
    Sniper2_ServerVehicle_Tank(unsigned short usClassification, unsigned int uGUID);
    virtual ~Sniper2_ServerVehicle_Tank();
    virtual void MakeClientUpdateMessage();
    virtual void KillPassengers(const Sniper2_EntityDamage_RequestVictim &xDamage);
    void AddCommander();
    void CreateAndAddCommander();
    virtual unsigned int GetNumberOfFuelCaps() const;
    virtual unsigned int GetCapHash(unsigned int uIndex) const;




    // match: 0x015E7CF0
    virtual unsigned int GetNumberOfWheels() const { return 0u; }
    virtual unsigned int GetInitialStateForDestroyedContainer(bool bFuelCapKill, unsigned int uFuelCapIndex);
    /* 0x0130 */ float m_fTimeToPlayTurretAnimUntil;
    /* 0x0134 */ bool m_bTurretAnimDirectionIsLeft;
    /* 0x0138 */ Sniper2_Inventory_System *m_pxInventorySystem;
    /* 0x013C */ unsigned int m_uMainGunWeaponBP;
    /* 0x0140 */ unsigned int m_uSecondaryGunWeaponBP;
    /* 0x0144 */ Asura_Vector_3 m_xAimDirection;
    /* 0x0150 */ bool m_bStopForThreat;
    /* 0x0154 */ unsigned int m_uCommanderGuid;
    /* 0x0158 */ bool m_bCommanderAdded;
    /* 0x015C */ Asura_Vector_3 m_xMGAimDir;
    /* 0x0168 */ Asura_Vector_3 m_xTurretAimDir;
    /* 0x0174 */ bool m_bDriverKilled;
    /* 0x0175 */ bool m_bCommanderIsEmerged;
public:
    typedef Sniper2_ServerEntity_Vehicle PARENT;
private:
    static Asura_Hashed_List<Sniper2_ServerVehicle_Tank> s_xList;
};
