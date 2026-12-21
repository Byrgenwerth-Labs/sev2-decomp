#pragma once

#include "Entity/PhysicalObject/Vehicle/Sniper2_ClientEntity_Vehicle.h"
#include "Core/Sniper2_CollisionAvoidance_Controller.h"
class Asura_AnimationAttachment_Animation;
class Asura_Chunk_Memory_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_Sound_Event;
class Asura_Vector_3;
class Sniper2_Inventory_System;
class Sniper2_Message_ArmouredCar_ClientUpdate;

// vtable: 0x019E9EC0
// vtable: 0x019E9F78
// vtable: 0x019E9FE8
class Sniper2_ClientVehicle_ArmouredCar : public Sniper2_ClientEntity_Vehicle {
public:
    enum ARMOURED_CAR_ATTACHMENTS {
        ARMOURED_CAR_ATTACHMENT_WHEEL_FRONT_LEFT = 0,
        ARMOURED_CAR_ATTACHMENT_WHEEL_FRONT_RIGHT = 1,
        ARMOURED_CAR_ATTACHMENT_WHEEL_BACK_LEFT = 2,
        ARMOURED_CAR_ATTACHMENT_WHEEL_BACK_RIGHT = 3,
        ARMOURED_CAR_ATTACHMENT_FUEL_TANKS_FRONT = 4,
        ARMOURED_CAR_ATTACHMENT_FUELCAP_FRONT_1 = 5,
        ARMOURED_CAR_ATTACHMENT_FUELCAP_FRONT_2 = 6,
        ARMOURED_CAR_ATTACHMENT_FUELCAP_FRONT_3 = 7,
        ARMOURED_CAR_ATTACHMENT_FUELCAP_FRONT_4 = 8,
        ARMOURED_CAR_ATTACHMENT_FUEL_TANKS_LEFT = 9,
        ARMOURED_CAR_ATTACHMENT_FUELCAP_BACK_LEFT = 10,
        ARMOURED_CAR_ATTACHMENT_FUEL_TANKS_RIGHT = 11,
        ARMOURED_CAR_ATTACHMENT_FUELCAP_BACK_RIGHT = 12,
        NUM_ARMOURED_CAR_ATTACHMENTS = 13,
    };
    enum ARMOURED_CAR_SOUNDS {
        ARMOURED_CAR_SOUNDS_ENGINE_IDLE = 0,
        ARMOURED_CAR_SOUNDS_ENGINE_MOVE = 1,
        ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_1 = 2,
        ARMOURED_CAR_SOUNDS_ADDITIONAL_MOVE_2 = 3,
        ARMOURED_CAR_SOUNDS_TURRET_MOVE = 4,
        ARMOURED_CAR_SOUNDS_TURRET_ELEVATE = 5,
        ARMOURED_CAR_SOUNDS_NUM_SOUNDS = 6,
    };





    // match: 0x015F5570
    static Sniper2_ClientVehicle_ArmouredCar *FindEntity(unsigned int uGUID) { return s_xList.FindEntity(uGUID); }
    static const Asura_Hashed_List<Sniper2_ClientVehicle_ArmouredCar> *GetList();
    virtual bool HandleMessage(const Asura_Message *pxMsg);
    virtual void Update();
    virtual void PostCreateInitialise();
    virtual void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime);
    static Asura_Entity *Create(const Asura_Message *pxMsg);
    void ProcessClientUpdate(const Sniper2_Message_ArmouredCar_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri);
    Asura_AnimationAttachment_Animation *GetAnimationAttachment(unsigned int uAttachmentID);
    void SetTargetTurnDirection(Asura_Vector_3 &);
    const Asura_Vector_3 &GetTargetTurnDirection() const;
    void SetVelocity(Asura_Vector_3 &);





    // match: 0x017C4700
    const Asura_Vector_3 &GetVelocityVector() const { return m_xVelocity; }
    void SetMovementAngle(float);
    // match: 0x015F0F80
    virtual float GetMovementAngle() const { return m_fMovementAngle; }
    // match: 0x015F3060
    float GetTimeToPlayTurretAnimUntil() const { return m_fTimeToPlayTurretAnimUntil; }
    // match: 0x017C3070
    bool GetTurretAnimDirectionIsLeft() const { return m_bTurretAnimDirectionIsLeft; }
    // match: 0x017C3880
    const Asura_Vector_3 &GetTurretAimDirection() const { return m_xTurretAimDir; }
    void SetTurretAimDirection(Asura_Vector_3 &);
    void InitialiseInventorySystem();
    // match: 0x015F0FC0
    virtual Sniper2_Inventory_System *GetInventorySystem() const { return m_pxInventorySystem; }
    virtual bool IsAttachWeakSpot(const unsigned int uAttachMarker) const;
    virtual unsigned int GetDamagedBodyPartFromMarker(unsigned int uMarker) const;
    static unsigned int GetFuelCapMarkerParam(unsigned int uIndex);


    // match: 0x015F55D0
    unsigned int GetAttachmentID(unsigned int uAttachType) const { return m_uAttachmentIDHashIDs[uAttachType]; }
    // match: 0x015F1000
    virtual bool IsHostileToPlayer(bool bCheckAlive) const { return true; }
    // match: 0x015F1040
    virtual bool IsAIActor() const { return true; }
    // match: 0x015F1080
    virtual unsigned int GetCurrentAlertState() const { return SNIPER2_ALERT_STATE_AGGRESSIVE; }
protected:
    void CreateSounds();
    void UpdateCarSounds();
    void UpdateTurretSounds();
    virtual void StopAllSounds();
public:
protected:
    /* 0x00F0 */ int m_aiSoundEventHandles[6];
    /* 0x0108 */ const Asura_Sound_Event *m_apxSoundEvent[6];
    /* 0x0120 */ unsigned int m_auSoundEventBPParamHashIDs[6];
    /* 0x0138 */ unsigned int m_uAttachmentBPHashIDs[13];
    /* 0x016C */ unsigned int m_uAttachmentIDHashIDs[13];
    Sniper2_ClientVehicle_ArmouredCar(unsigned short usClassification);
    virtual ~Sniper2_ClientVehicle_ArmouredCar();
    /* 0x01A0 */ Asura_Vector_3 m_xTargetTurnDirection;
    /* 0x01AC */ Asura_Vector_3 m_xVelocity;
    /* 0x01B8 */ float m_fMovementAngle;
    /* 0x01BC */ float m_fTimeToPlayTurretAnimUntil;
    /* 0x01C0 */ bool m_bTurretAnimDirectionIsLeft;
    /* 0x01C4 */ Asura_Vector_3 m_xTurretAimDir;
    /* 0x01D0 */ Sniper2_Inventory_System *m_pxInventorySystem;
    /* 0x01D4 */ unsigned int m_eKnowledgeState;
    /* 0x01D8 */ float m_fMinPitchScale;
    /* 0x01DC */ float m_fMaxPitchScale;
    /* 0x01E0 */ float m_fActualPitchScale;
    /* 0x01E4 */ float m_fTruckMovingPitchScale;
    /* 0x01E8 */ bool m_bStopCarSounds;
    /* 0x01EC */ Asura_Vector_3 m_xLastTurretAimDir;
    /* 0x01F8 */ bool m_bHasFrontFuelTanks;
    /* 0x01F9 */ bool m_bHasLeftFuelTanks;
    /* 0x01FA */ bool m_bHasRightFuelTanks;
private:
    static const unsigned int uNUM_FUELCAPS = 6;
    static unsigned int s_auFuelCapMarker[uNUM_FUELCAPS];
    static unsigned int s_auFuelCapDamagedBodyParts[uNUM_FUELCAPS];
public:
    typedef Sniper2_ClientEntity_Vehicle PARENT;
private:
    static Asura_Hashed_List<Sniper2_ClientVehicle_ArmouredCar> s_xList;
};
