#pragma once

#include "Entity/PhysicalObject/Vehicle/Sniper2_ServerEntity_Vehicle.h"

class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_Vector_3;
class Sniper2_EntityDamage_RequestVictim;
// vtable: 0x019EA798
// vtable: 0x019EA830
// vtable: 0x019EA8C8
class Sniper2_ServerVehicle_PassengerCar : public Sniper2_ServerEntity_Vehicle {
public:
    enum {
        MAX_PASSENGERS = 4,
    };
    enum {
        CURRENT_TRUCK_CHUNK_VERSION = 2,
    };
    typedef Sniper2_ServerEntity_Vehicle PARENT;
    static Asura_Entity *Create(unsigned int uGUID);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Update();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void PostLoadInitialise();
    virtual void OnEntityActivate();
    virtual void TakeDamageExtended(const Sniper2_EntityDamage_RequestVictim &xDamage, const bool bForceFatal, const bool bSendMessageToClient);



















    // match: 0x015F9340
    virtual void SetMovementAngle(float fAngle) { m_fMovementAngle = fAngle; }
    // match: 0x015F9390
    virtual float GetMovementAngle() const { return m_fMovementAngle; }
    // match: 0x015F93D0
    virtual void SetTargetTurnDirection(Asura_Vector_3 &xTurnDir) { m_xTargetTurnDirection = xTurnDir; }
    // match: 0x015F9430
    virtual const Asura_Vector_3 &GetTargetTurnDirection() const { return m_xTargetTurnDirection; }
    static Sniper2_ServerVehicle_PassengerCar *FindEntity(unsigned int);
    static const Asura_Hashed_List<Sniper2_ServerVehicle_PassengerCar> *GetList();
protected:
    virtual void RemovePassenger(unsigned int uGuid);
    virtual void DetachPassengers();
    virtual void AttachPassengers();
    virtual void PassengerIsDismounting(bool bIsFastMethod, bool bIsLeft, bool bIsBack);
    Sniper2_ServerVehicle_PassengerCar(unsigned short usClassification, unsigned int uGUID);
    virtual ~Sniper2_ServerVehicle_PassengerCar();
    virtual void MakeClientUpdateMessage();
    void AddPassengers();
    virtual unsigned int GetInitialStateForDestroyedContainer(bool bFuelCapKill, unsigned int uFuelCapIndex);
public:
private:
    /* 0x0130 */ unsigned int m_auPassengerGuids[4];
    /* 0x0140 */ bool m_bPassengersAdded;
    /* 0x0144 */ float m_fMovementAngle;
    /* 0x0148 */ Asura_Vector_3 m_xTargetTurnDirection;
public:
private:
    static Asura_Hashed_List<Sniper2_ServerVehicle_PassengerCar> s_xList;
};
