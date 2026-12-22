#pragma once
#include "Entity/PhysicalObject/Vehicle/Sniper2_ServerEntity_Vehicle.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_Vector_3;
class Sniper2_EntityDamage_RequestVictim;
// vtable: 0x019E9BF0
// vtable: 0x019E9C88
// vtable: 0x019E9D20
class Sniper2_ServerVehicle_Truck : public Sniper2_ServerEntity_Vehicle {
public:
    enum {
        CURRENT_TRUCK_CHUNK_VERSION = 3,
    };
    typedef Sniper2_ServerEntity_Vehicle PARENT;
    static Asura_Entity *Create(unsigned int uGUID);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Update();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void PostLoadInitialise();
    virtual void OnEntityActivate();
    virtual void DriverIsDismounting(bool bIsFastMethod);
    virtual void FrontPassengerIsDismounting(bool bIsFastMethod);
    virtual void TakeDamageExtended(const Sniper2_EntityDamage_RequestVictim &xDamage, const bool bForceFatal, const bool bSendMessageToClient);





















    // match: 0x015EE110
    virtual void SetMovementAngle(float fAngle) { m_fMovementAngle = fAngle; }
    // match: 0x015EE160
    virtual float GetMovementAngle() const { return m_fMovementAngle; }
    // match: 0x015EE1A0
    virtual void SetTargetTurnDirection(Asura_Vector_3 &xTurnDir) { m_xTargetTurnDirection = xTurnDir; }
    // match: 0x015EE200
    virtual const Asura_Vector_3 &GetTargetTurnDirection() const { return m_xTargetTurnDirection; }
    // match: 0x0147BF80
    bool GetShouldDismountPassengersOnThreat() const { return m_bShouldDismountPassengersOnThreat; }
    void SetShouldDismountPassengersOnThreat(bool);
    static Sniper2_ServerVehicle_Truck *FindEntity(unsigned int);
    static const Asura_Hashed_List<Sniper2_ServerVehicle_Truck> *GetList();







    // match: 0x015E1B40
    bool GetDriverHasDismoutned() const { return m_bDriverHasDismounted; }
protected:
    virtual unsigned int GetNumberOfFuelCaps() const;
    virtual unsigned int GetCapHash(unsigned int uIndex) const;
    virtual void RemovePassenger(unsigned int uGuid);
    Sniper2_ServerVehicle_Truck(unsigned short usClassification, unsigned int uGUID);
    virtual ~Sniper2_ServerVehicle_Truck();
    virtual void MakeClientUpdateMessage();
    void AddPassengers();
    virtual void DetachPassengers();
    virtual void AttachPassengers();
    virtual unsigned int GetInitialStateForDestroyedContainer(bool bFuelCapKill, unsigned int uFuelCapIndex);
    /* 0x0130 */ unsigned int m_auPassengerGuids[8];
private:
    /* 0x0150 */ float m_fMovementAngle;
    /* 0x0154 */ Asura_Vector_3 m_xTargetTurnDirection;
    /* 0x0160 */ bool m_bPassengersAdded;
    /* 0x0161 */ bool m_bShouldDismountPassengersOnThreat;
    /* 0x0162 */ bool m_bDismountPassengersRequested;
    /* 0x0163 */ bool m_bDriverHasDismounted;
public:
private:
    static Asura_Hashed_List<Sniper2_ServerVehicle_Truck> s_xList;
};
