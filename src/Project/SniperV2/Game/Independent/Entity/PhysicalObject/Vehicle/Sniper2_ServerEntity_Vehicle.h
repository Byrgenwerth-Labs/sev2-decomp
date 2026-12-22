#pragma once

#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Core/BrainTypes/Sniper2_Brain_Vehicle.h"

class Asura_Blueprint;
class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_OBB;
class Asura_Vector_3;
class Axon_Brain;
class Sniper2_Collision_Descriptor;
class Sniper2_EntityDamage_RequestVictim;
class Sniper2_ServerEntity_Actor;
// vtable: 0x019E8CD0
// vtable: 0x019E8D68
// vtable: 0x019E8E00
class Sniper2_ServerEntity_Vehicle : public Sniper2_ServerEntity_PhysicalObject {
public:
    enum {
        PASSENGER_DRIVER = 0,
        FRONT_PASSENGER = 1,
        BACK_PASSENGER_01 = 2,
        BACK_PASSENGER_02 = 3,
        BACK_PASSENGER_03 = 4,
        BACK_PASSENGER_04 = 5,
        BACK_PASSENGER_05 = 6,
        BACK_PASSENGER_06 = 7,
        MAX_PASSENGERS = 8,
    };
    enum DismountDirection {
        DISMOUNT_DIRECTION_BACK = 0,
        DISMOUNT_DIRECTION_LEFT_NEAR = 1,
        DISMOUNT_DIRECTION_LEFT_OPPOSITE = 2,
        DISMOUNT_DIRECTION_RIGHT_NEAR = 3,
        DISMOUNT_DIRECTION_RIGHT_OPPOSITE = 4,
    };
    enum {
        CURRENT_VEHICLE_CHUNK_VERSION = 6,
    };
    struct DismountScheme {
        /* 0x0000 */ unsigned int m_uPassengerIndex;
        /* 0x0004 */ Sniper2_ServerEntity_Vehicle::DismountDirection m_uDismountDirection;
    };
    // match: 0x0143FBC0
    static Sniper2_ServerEntity_Vehicle *FindEntity(unsigned int uGUID) { return s_xList.FindEntity(uGUID, true); }
    static const Asura_Hashed_List<Sniper2_ServerEntity_Vehicle> *GetList() { return &s_xList; } // match: 0x014D5350
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Update();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    virtual Axon_Brain *CreateBrain();
    virtual void PostLoadInitialise();
    virtual void PreDestructionShutdown();
    virtual void OnEntityActivate();
    virtual void OnEntityDeactivate();
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void TakeDamageExtended(const Sniper2_EntityDamage_RequestVictim &xDamage, const bool bForceFatal, const bool bSendMessageToClient);
    virtual void MakeDead();
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformClients);
    virtual void CreateAndAddPassenger(unsigned int uPassengerGuid, unsigned int uPassengerBPHashID, unsigned int uPassengerIndex); // vtable +0x58
    virtual void ReAddPassenger(Sniper2_ServerEntity_Actor *pxPassenger, unsigned int uPassengerIndex); // vtable +0x5C
    void GetSurfaceNormalOurPosition(Asura_Vector_3 &xSurfaceNormal);

    // match: 0x015D94E0
    virtual void SetMovementAngle(float fAngle) {} // vtable +0x60
    // match: 0x015D9520
    virtual float GetMovementAngle() const { return 0.0f; } // vtable +0x64
    // match: 0x015D9560
    virtual void SetTargetTurnDirection(Asura_Vector_3 &xTurnDir) {} // vtable +0x68
    // match: 0x015D95A0
    virtual const Asura_Vector_3 &GetTargetTurnDirection() const { return Asura_Maths::ZeroVector3; } // vtable +0x6C
    // match: 0x015E03A0
    Sniper2_Brain_Vehicle *GetVehicleBrain() const { return static_cast<Sniper2_Brain_Vehicle *>(GetBrain()); }

    // match: 0x0143FC20
    const Asura_OBB &GetCollisionAvoidanceOBB() const { return m_xCollisionAvoidanceOBB; }





    // match: 0x01476D00
    void SetMovementMode(unsigned int uMoveMode) { m_eMovementState = uMoveMode; }
    // match: 0x01440BD0
    unsigned int GetMovementMode() const { return m_eMovementState; }
    void PassengerHasDismounted(unsigned int uPassengerGuid);
    // match: 0x015D95E0
    virtual void DriverIsDismounting(bool bIsFastMethod) {} // vtable +0x70
    // match: 0x015D9620
    virtual void FrontPassengerIsDismounting(bool bIsFastMethod) {} // vtable +0x74
    // match: 0x015D9660
    virtual void PassengerIsDismounting(bool bIsFastMethod, bool bIsLeft, bool bIsBack) {} // vtable +0x78
    // match: 0x01584540
    bool IsVehicleDestroyed() const { return m_bIsDestroyed; }
    void DismountAllPassengers();
    unsigned int GetPassengerGuid(unsigned int uIndex) const { return m_auPassengers[uIndex]; } // match: 0x014D65A0
    void SetPassengerGuid(unsigned int, unsigned int);
    virtual bool IsAPassenger(const unsigned int uGuid) const; // vtable +0x7C
    virtual unsigned int CountPassengers() const; // vtable +0x80














    // match: 0x015E15D0
    unsigned int GetWheelsDestroyedFlags() const { return m_uWheelsDestroyedFlags; }
    static unsigned int GetWheelAttachHash(unsigned int uIndex);
    static void InitialisePassengerDismountShcemes();

    // match: 0x01476D50
    void SetBehaviourVelocity(float fVelocity) { m_fBehaviourVelocity = fVelocity; }
    // match: 0x015DACD0
    float GetBehaviourVelocity() const { return m_fBehaviourVelocity; }
protected:
    Sniper2_ServerEntity_Vehicle(unsigned short usClassification, unsigned int uGUID);
    virtual ~Sniper2_ServerEntity_Vehicle();
    virtual void MakeClientUpdateMessage();
    // match: 0x015D96A0
    virtual void RemovePassenger(unsigned int uGuid) {} // vtable +0x84
    void SetPassengersToDismount(bool *bPassengersTodismount);
    void DismountPassengers();
    void DismountDriverAndFrontPassenger();
    void DismountOtherPassengers();
    void DismountCarPassengers();
    void DismountOtherPassenger();
    Asura_Blueprint *GetPassengerBP(unsigned int uPassengerIndex);
    virtual const Sniper2_Collision_Descriptor *GetDefaultCollisionDescriptor(); // vtable +0x88
    void UpdateMovement();
    void SetupPhysics();
    void ShutDownPhysics();
    virtual void KillPassengers(const Sniper2_EntityDamage_RequestVictim &xDamage); // vtable +0x8C
    /* 0x007C */ unsigned int m_eMovementState;
    /* 0x0080 */ bool m_bIsDestroyed;
    bool GetDismountHasStarted() const;





    // match: 0x015D96E0
    virtual unsigned int GetNumberOfWheels() const { return 4u; } // vtable +0x90
    // match: 0x015EF670
    void SetDismountHasStarted(bool bVal) { m_bDismountStarted = bVal; }
    // match: 0x015D9720
    virtual void DetachPassengers() {} // vtable +0x94
    // match: 0x015D9760
    virtual void AttachPassengers() {} // vtable +0x98
    // match: 0x015D97A0
    virtual unsigned int GetNumberOfFuelCaps() const { return 0u; } // vtable +0x9C
    // match: 0x015D97E0
    virtual unsigned int GetCapHash(unsigned int uIndex) const { return 0u; } // vtable +0xA0
    virtual void FillCollisionAvoidanceData(); // vtable +0xA4
    virtual void ProcessCollisions(); // vtable +0xA8
    virtual unsigned int GetInitialStateForDestroyedContainer(bool bFuelCapKill, unsigned int uFuelCapIndex); // vtable +0xAC

    // match: 0x015EEA70
    unsigned int GetDestroyedVehicleContainerGuid() { return m_uDestroyedVehicleContainerGuid; }
public:
    typedef Sniper2_ServerEntity_PhysicalObject PARENT;
    typedef Asura_ServerEntity_PhysicalObject PARENT_ASURA;
private:
    /* 0x0084 */ unsigned int m_auPassengers[MAX_PASSENGERS];
    /* 0x00A4 */ bool m_abPassengersToDismount[MAX_PASSENGERS];
    /* 0x00AC */ bool m_abPassengersToldToDismount[MAX_PASSENGERS];
    /* 0x00B4 */ bool m_bWaypointLinksBlocked;
    /* 0x00B5 */ bool m_bReAddActors;
    /* 0x00B6 */ bool m_bDismountThreatStatusChecked;
    /* 0x00B8 */ Sniper2_ServerEntity_Vehicle::DismountScheme *m_pxCurrentDismountScheme;
    /* 0x00BC */ unsigned int m_uCurrentDismountIndex;
    /* 0x00C0 */ float m_fDismountTimer;
    /* 0x00C4 */ bool m_bHasCanvas;
    /* 0x00C5 */ bool m_bDismountStarted;
    /* 0x00C6 */ bool m_bDismountResume;
    /* 0x00C8 */ unsigned int m_uWheelsDestroyedFlags;
    /* 0x00D0 */ Asura_OBB m_xCollisionAvoidanceOBB;
    /* 0x0120 */ float m_fBehaviourVelocity;
    /* 0x0124 */ unsigned int m_uDestroyedVehicleContainerGuid;
    static Asura_Hashed_List<Sniper2_ServerEntity_Vehicle> s_xList;
    static Sniper2_ServerEntity_Vehicle::DismountScheme s_xSchemeBack[6];
    static Sniper2_ServerEntity_Vehicle::DismountScheme s_xSchemeLeft1[6];
    static Sniper2_ServerEntity_Vehicle::DismountScheme s_xSchemeRight1[6];
    static Sniper2_ServerEntity_Vehicle::DismountScheme s_xSchemeLeft2[6];
    static Sniper2_ServerEntity_Vehicle::DismountScheme s_xSchemeRight2[6];
};
