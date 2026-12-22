#pragma once

#include "Core/Sniper2_Interpolator.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"

class Asura_Blueprint;
class Asura_Chunk_Memory_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_Vector_3;
class Sniper2_Actor_PhysicsObjectHandler;
class Sniper2_ClientEntity_Actor;
class Sniper2_Collision_Descriptor;
class Sniper2_EntityDamage_ApplyToEntity;
class Sniper2_Message_Vehicle_ClientUpdate;
class Sniper2_Vehicle_AnimationHandler;

// vtable: 0x019E8988
// vtable: 0x019E8A40
// vtable: 0x019E8AB0
class Sniper2_ClientEntity_Vehicle : public Sniper2_ClientEntity_PhysicalObject {
public:
    enum MOVEMENT_MODE {
        MOVEMENT_MODE_IDLE = 0,
        MOVEMENT_MODE_IDLE_TURNING = 1,
        MOVEMENT_MODE_TURNING_AWAY_FROM_ROUTE = 2,
        MOVEMENT_MODE_TURNING_AWAY_TURNING_TO_ROUTE = 3,
        MOVEMENT_MODE_MOVING = 4,
        MOVEMENT_MODE_MAX_MOVEMENT_MODES = 5,
    };














    // match: 0x014C6AE0
    static Sniper2_ClientEntity_Vehicle *FindEntity(unsigned int uGUID) { return s_xList.FindEntity(uGUID, true); }
    // match: 0x014F9950
    static const Asura_Hashed_List<Sniper2_ClientEntity_Vehicle> *GetList() { return &s_xList; }
    virtual bool HandleMessage(const Asura_Message *pxMsg);
    virtual void Update();
    virtual bool InitialiseMovementSystem();
    virtual void Render();
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void PostCreateInitialise();
    virtual void PreDestructionShutdown();
    void ProcessClientUpdate(const Sniper2_Message_Vehicle_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri);
    virtual void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime);
    virtual void RegisterControlledByBulletCam(const Asura_Vector_3 &xPredictedPosition, const Asura_Matrix_3x3 &xPredictedOrientation, const bool bFatalHit, const bool bFirer, const bool bIndirectRegistration);
    virtual void UnregisterControlledByBulletCam();
    // match: 0x015D64D0
    float GetVelocity() const { return m_fVelocity; }
    // match: 0x015E4640
    float GetAngVelocity() const { return m_fAngVelocity; }
    // match: 0x015D7EB0
    unsigned int GetMovementMode() const { return m_eMovementMode; }
    // match: 0x015D6480
    virtual float GetLeftSideVelocity() const { return GetVelocity(); } // vtable +0xB0
    // match: 0x015D6510
    virtual float GetRightSideVelocity() const { return GetVelocity(); } // vtable +0xB4
    // match: 0x015D6560
    virtual float GetMovementAngle() const { return 0.0f; } // vtable +0xB8
    // match: 0x015EB850
    bool IsVehicleDestroyed() const { return m_bIsDestroyed; }
    // match: 0x01740FE0
    unsigned int GetNumberOfPassengers() const { return m_uPassengerCount; }
    // match: 0x015D65A0
    virtual bool SupportsTagging() const { return true; }
    // match: 0x015D65E0
    virtual unsigned int GetPassengerFlinchBPHash(Sniper2_ClientEntity_Actor &xActor) { return 0; } // vtable +0xBC
    // match: 0x015D6620
    virtual bool GetCanGenerateShake() const { return false; } // vtable +0xC0
    // match: 0x015D6660
    virtual unsigned int GetDamagedBodyPartFromMarker(unsigned int uMarker) const { return 0; } // vtable +0xC4
    virtual float GetCurrentAIVisionTimer(unsigned int uPlayer) const;





    // match: 0x015D66A0
    virtual bool IsXRaySupported() const { return true; }
protected:
    Sniper2_ClientEntity_Vehicle(unsigned short usClassification);
    virtual ~Sniper2_ClientEntity_Vehicle();
    virtual void SetupDynamicObject(unsigned int uPhysicalObjectFlags);
    virtual void OnDeath(const Sniper2_EntityDamage_ApplyToEntity &xDamage);
    void AddVehicleAttachment(const Asura_Blueprint *pxBlueprint, unsigned int uAttachID);
    const Sniper2_Collision_Descriptor *GetDefaultCollisionDescriptor();
    void SetupPhysics();
    void SetDestroyed(unsigned int xAttackerGuid, unsigned int uAttackerParentGuid);
    void HandleVehicleDestructionFromMessage(const Asura_Message *pxMsg);






    // match: 0x015D66E0
    virtual void StopAllSounds() { } // vtable +0xC8
    /* 0x007C */ Sniper2_Vehicle_AnimationHandler *m_pxAnimationHandler;
    /* 0x0080 */ bool m_bIsDestroyed;
    /* 0x0084 */ Sniper2_Interpolator<float> m_xAIVisionTimerInterp_P1;
    /* 0x00A4 */ Sniper2_Interpolator<float> m_xAIVisionTimerInterp_P2;
    /* 0x00C4 */ float m_fAIVisionTimer_P1;
    /* 0x00C8 */ float m_fAIVisionTimer_P2;
    /* 0x00CC */ Sniper2_Actor_PhysicsObjectHandler *m_pxPhysicsObjectHandler;
private:
    void UpdateShake();
    /* 0x00D0 */ float m_fVelocity;
    /* 0x00D4 */ float m_fAngVelocity;
    /* 0x00D8 */ unsigned int m_eMovementMode;
    /* 0x00DC */ unsigned int m_uWheelsDestroyedFlags;
    /* 0x00E0 */ unsigned int m_uPassengerCount;
    /* 0x00E4 */ int m_iShakeHandle;
    /* 0x00E8 */ unsigned int m_uShakeBP;
    /* 0x00EC */ unsigned int m_uBulletCamRegistrationCount;
public:
    typedef Sniper2_ClientEntity_PhysicalObject PARENT;
private:
    static Asura_Hashed_List<Sniper2_ClientEntity_Vehicle> s_xList;
};

// guess: Sniper2_Message_Tank_ExplosionDestroy: read by 6 modules; narrowest common header (31 readers)
// pdbx: 0x236B3, 20 bytes
class Sniper2_Message_Tank_ExplosionDestroy {
public:
    /* 0x0000 */ Asura_Vector_3 m_xPointOfImpact;
    /* 0x000C */ unsigned int m_uAttackerGuid;
    /* 0x0010 */ unsigned int m_uAttackerParentGuid;
};

// guess: Sniper2_Message_Tank_FuelTankDestroy: read by 6 modules; narrowest common header (31 readers)
// pdbx: 0x236B1, 12 bytes
class Sniper2_Message_Tank_FuelTankDestroy {
public:
    /* 0x0000 */ unsigned int m_uFuelCapIndex;
    /* 0x0004 */ unsigned int m_uAttackerGuid;
    /* 0x0008 */ unsigned int m_uAttackerParentGuid;
};

// guess: Sniper2_Message_Vehicle_OpenDoor: read by 5 modules; narrowest common header (31 readers)
// pdbx: 0xDE96, 8 bytes
class Sniper2_Message_Vehicle_OpenDoor {
public:
    /* 0x0000 */ unsigned int m_uAnimHashID;
    /* 0x0004 */ bool m_bDoorIsLeft;
    /* 0x0005 */ bool m_bDoorIsBack;
};
