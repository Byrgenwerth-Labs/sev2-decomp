#pragma once

#include "Entity/PhysicalObject/Sniper2_PhysicalObject_Messages.h"
#include "Entity/PhysicalObject/Vehicle/PassengerCar/Sniper2_ServerVehicle_PassengerCar.h"
#include "Entity/PhysicalObject/Vehicle/Truck/Sniper2_ServerVehicle_Truck.h"
#include "Entity/PhysicalObject/Vehicle/ArmouredCar/Sniper2_ServerVehicle_ArmouredCar.h"
#include "Entity/PhysicalObject/Vehicle/Tank/Sniper2_ServerVehicle_Tank.h"
class Asura_NetMsg;
class Asura_Vector_3;
class Sniper2_ServerEntity_Vehicle;
class Sniper2_ServerVehicle_ArmouredCar;
class Sniper2_ServerVehicle_PassengerCar;
class Sniper2_ServerVehicle_Tank;
class Sniper2_ServerVehicle_Truck;
class Sniper2_Message_Vehicle_ClientUpdate : public Sniper2_Message_ActorPhysicalObject_ClientUpdate {
public:
private:
    Sniper2_Message_Vehicle_ClientUpdate(const Sniper2_Message_Vehicle_ClientUpdate &);
public:
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);




















    // match: 0x015DDD40
    Sniper2_Message_Vehicle_ClientUpdate() {}
    // match: 0x015DDDA0
    ~Sniper2_Message_Vehicle_ClientUpdate() {}

    void FillVehicle(const Sniper2_ServerEntity_Vehicle &xVehicle);




    // match: 0x015E1780
    static unsigned char GetNumFields() { return Sniper2_Message_ActorPhysicalObject_ClientUpdate::GetNumFields() + 6; }
    // match: 0x015D7330
    float GetVelocity() const { return m_fVelocity; }
    // match: 0x015D7370
    float GetAngVelocity() const { return m_fAngVelocity; }
    // match: 0x015D73B0
    unsigned int GetMovementMode() const { return m_eMovementMode; }
    // match: 0x015D73F0
    unsigned int GetisVehicleDestroyed() const { return m_uIsVehicleDestroyed; }
    // match: 0x015D7430
    unsigned int GetWheelsDestroyedFlags() const { return m_uWheelsDestroyedFlags; }
    // match: 0x015D7470
    unsigned int GetPassengerCount() const { return m_uPassengerCount; }
private:
    /* 0x0034 */ float m_fVelocity;
    /* 0x0038 */ unsigned int m_eMovementMode;
    /* 0x003C */ float m_fAngVelocity;
    /* 0x0040 */ unsigned int m_uIsVehicleDestroyed;
    /* 0x0044 */ unsigned int m_uWheelsDestroyedFlags;
    /* 0x0048 */ unsigned int m_uPassengerCount;
public:
    typedef Sniper2_Message_ActorPhysicalObject_ClientUpdate PARENT;
private:
    Sniper2_Message_Vehicle_ClientUpdate &operator=(const Sniper2_Message_Vehicle_ClientUpdate &);
};
class Sniper2_Message_Truck_ClientUpdate : public Sniper2_Message_Vehicle_ClientUpdate {
public:
    // match: 0x015E1EC0
    Sniper2_Message_Truck_ClientUpdate() {}
private:
    Sniper2_Message_Truck_ClientUpdate(const Sniper2_Message_Truck_ClientUpdate &);
public:
    void FillTruck(const Sniper2_ServerVehicle_Truck &xTruck);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    // match: 0x015E1CF0
    static unsigned char GetNumFields() { return Sniper2_Message_Vehicle_ClientUpdate::GetNumFields() + 4; }
    void SetMovementAngle(float);

    // match: 0x015EBDF0
    float GetMovementAngle() const { return m_fMovementAngle; }
    void SetTargetTurnDirection(Asura_Vector_3 &);
    // match: 0x015EBE30
    const Asura_Vector_3 &GetTargetTurnDirection() const { return m_xTargetTurnDirection; }
    void SetVelocity(Asura_Vector_3 &);
    // match: 0x015EBE70
    const Asura_Vector_3 &GetVelocity() const { return m_xVelocity; }
    // match: 0x015EBEB0
    unsigned int GetDriverHasDismounted() const { return m_uDriverHasDismounted; }
private:
    /* 0x004C */ float m_fMovementAngle;
    /* 0x0050 */ Asura_Vector_3 m_xTargetTurnDirection;
    /* 0x005C */ Asura_Vector_3 m_xVelocity;
    /* 0x0068 */ unsigned int m_uDriverHasDismounted;
public:
    typedef Sniper2_Message_Vehicle_ClientUpdate PARENT;
private:
    Sniper2_Message_Truck_ClientUpdate &operator=(const Sniper2_Message_Truck_ClientUpdate &);
};


class Sniper2_Message_PassengerCar_ClientUpdate : public Sniper2_Message_Vehicle_ClientUpdate {
public:


    // match: 0x015E2380
    Sniper2_Message_PassengerCar_ClientUpdate() {}
private:
    Sniper2_Message_PassengerCar_ClientUpdate(const Sniper2_Message_PassengerCar_ClientUpdate &);
public:
    void FillPassengerCar(const Sniper2_ServerVehicle_PassengerCar &xCar);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    // match: 0x015E21E0
    static unsigned char GetNumFields() { return Sniper2_Message_Vehicle_ClientUpdate::GetNumFields() + 3; }
    void SetMovementAngle(float);

    // match: 0x015F8270
    float GetMovementAngle() const { return m_fMovementAngle; }
    void SetTargetTurnDirection(Asura_Vector_3 &);
    // match: 0x015F82B0
    const Asura_Vector_3 &GetTargetTurnDirection() const { return m_xTargetTurnDirection; }
    void SetVelocity(Asura_Vector_3 &);
    // match: 0x015F82F0
    const Asura_Vector_3 &GetVelocity() const { return m_xVelocity; }
private:
    /* 0x004C */ float m_fMovementAngle;
    /* 0x0050 */ Asura_Vector_3 m_xTargetTurnDirection;
    /* 0x005C */ Asura_Vector_3 m_xVelocity;
public:
    typedef Sniper2_Message_Vehicle_ClientUpdate PARENT;
private:
    Sniper2_Message_PassengerCar_ClientUpdate &operator=(const Sniper2_Message_PassengerCar_ClientUpdate &);
};


class Sniper2_Message_ArmouredCar_ClientUpdate : public Sniper2_Message_Vehicle_ClientUpdate {
public:


    // match: 0x015E3080
    Sniper2_Message_ArmouredCar_ClientUpdate() {}
private:
    Sniper2_Message_ArmouredCar_ClientUpdate(const Sniper2_Message_ArmouredCar_ClientUpdate &);
public:
    void FillArmouredCar(const Sniper2_ServerVehicle_ArmouredCar &xCar);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    // match: 0x015E2D40
    static unsigned char GetNumFields() { return Sniper2_Message_Vehicle_ClientUpdate::GetNumFields() + 9; }
    void SetMovementAngle(float);

    // match: 0x015F29E0
    float GetMovementAngle() const { return m_fMovementAngle; }
    void SetTargetTurnDirection(Asura_Vector_3 &);
    // match: 0x015F2A20
    const Asura_Vector_3 &GetTargetTurnDirection() const { return m_xTargetTurnDirection; }
    void SetVelocity(Asura_Vector_3 &);
    // match: 0x015F2A60
    const Asura_Vector_3 &GetVelocity() const { return m_xVelocity; }
    // match: 0x015F2AA0
    float GetTimeToPlayTurretAnimUntil() const { return m_fTimeToPlayTurretAnimUntil; }
    // match: 0x015F2AE0
    unsigned int GetTurretAnimIsToTheLeft() const { return m_uTurretAnimDirectionIsLeft; }
    // match: 0x015F2B20
    unsigned int GetKnowledgeState() const { return m_eKnowledgeState; }
    void SetTurretAimDirection(Asura_Vector_3 &);
    // match: 0x015F2B60
    const Asura_Vector_3 &GetTurretAimDirection() const { return m_xTurretAimDir; }
    void SetPlayerVisionTimer(const Sniper2_ServerEntity_Vehicle &xVehicle);
    void SetPlayerVisionTimer(float fTimer, unsigned int uPlayer);
    float GetPlayerVisionTimer(unsigned int uPlayer) const;
private:
    /* 0x004C */ float m_fMovementAngle;
    /* 0x0050 */ Asura_Vector_3 m_xTargetTurnDirection;
    /* 0x005C */ Asura_Vector_3 m_xVelocity;
    /* 0x0068 */ float m_fTimeToPlayTurretAnimUntil;
    /* 0x006C */ unsigned int m_uTurretAnimDirectionIsLeft;
    /* 0x0070 */ Asura_Vector_3 m_xTurretAimDir;
    /* 0x007C */ float m_fVisionTimer_Player1;
    /* 0x0080 */ float m_fVisionTimer_Player2;
    /* 0x0084 */ unsigned int m_eKnowledgeState;
public:
    typedef Sniper2_Message_Vehicle_ClientUpdate PARENT;
private:
    Sniper2_Message_ArmouredCar_ClientUpdate &operator=(const Sniper2_Message_ArmouredCar_ClientUpdate &);
};


class Sniper2_Message_Tank_ClientUpdate : public Sniper2_Message_Vehicle_ClientUpdate {
public:







    // match: 0x015E3C50
    Sniper2_Message_Tank_ClientUpdate() {}
private:
    Sniper2_Message_Tank_ClientUpdate(const Sniper2_Message_Tank_ClientUpdate &);
public:
    void FillTank(const Sniper2_ServerVehicle_Tank &xTank);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    // match: 0x015E3990
    static unsigned char GetNumFields() { return Sniper2_Message_Vehicle_ClientUpdate::GetNumFields() + 8; }
    // match: 0x015E6850
    float GetTimeToPlayTurretAnimUntil() const { return m_fTimeToPlayTurretAnimUntil; }
    // match: 0x015E6890
    unsigned int GetTurretAnimIsToTheLeft() const { return m_uTurretAnimDirectionIsLeft; }
    // match: 0x015E68D0
    unsigned int GetKnowledgeState() const { return m_eKnowledgeState; }
    void SetMGAimDirection(Asura_Vector_3 &);
    // match: 0x015E6910
    const Asura_Vector_3 &GetMGAimDirection() const { return m_xMGAimDir; }
    void SetTurretAimDirection(Asura_Vector_3 &);
    // match: 0x015E6950
    const Asura_Vector_3 &GetTurretAimDirection() const { return m_xTurretAimDir; }
    // match: 0x015E6990
    bool GetIsDriverKilled() const { return m_uDriverKilled != 0; }
    void SetPlayerVisionTimer(const Sniper2_ServerEntity_Vehicle &xVehicle);
    void SetPlayerVisionTimer(float fTimer, unsigned int uPlayer);
    float GetPlayerVisionTimer(unsigned int uPlayer) const;
private:
    /* 0x004C */ float m_fTimeToPlayTurretAnimUntil;
    /* 0x0050 */ unsigned int m_uTurretAnimDirectionIsLeft;
    /* 0x0054 */ Asura_Vector_3 m_xMGAimDir;
    /* 0x0060 */ Asura_Vector_3 m_xTurretAimDir;
    /* 0x006C */ unsigned int m_uDriverKilled;
    /* 0x0070 */ float m_fVisionTimer_Player1;
    /* 0x0074 */ float m_fVisionTimer_Player2;
    /* 0x0078 */ unsigned int m_eKnowledgeState;
public:
    typedef Sniper2_Message_Vehicle_ClientUpdate PARENT;
private:
    Sniper2_Message_Tank_ClientUpdate &operator=(const Sniper2_Message_Tank_ClientUpdate &);
};
