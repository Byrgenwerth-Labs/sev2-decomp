#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ClientEntity_Vehicle.h"
#include "Knowledge/Sniper2_Knowledge.h"
class Asura_AnimationAttachment_Animation;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_Sound_Event;
class Asura_Vector_3;
class Sniper2_ClientEntity_Actor;
class Sniper2_Message_Truck_ClientUpdate;
// vtable: 0x019E9908
// vtable: 0x019E99C0
// vtable: 0x019E9A30
class Sniper2_ClientVehicle_Truck : public Sniper2_ClientEntity_Vehicle {
public:
    enum TRUCK_ATTACHMENTS {
        TRUCK_ATTACHMENT_BACK = 0,
        TRUCK_ATTACHMENT_CANVAS = 1,
        TRUCK_ATTACHMENT_DOOR_LEFT = 2,
        TRUCK_ATTACHMENT_DOOR_RIGHT = 3,
        TRUCK_ATTACHMENT_SHELL = 4,
        TRUCK_ATTACHMENT_WHEELS_BACK_LEFT = 5,
        TRUCK_ATTACHMENT_WHEELS_BACK_RIGHT = 6,
        TRUCK_ATTACHMENT_WHEELS_FRONT_LEFT = 7,
        TRUCK_ATTACHMENT_WHEELS_FRONT_RIGHT = 8,
        TRUCK_ATTACHMENT_WINDSCREEN = 9,
        TRUCK_ATTACHMENT_FUEL_TANK_LEFT = 10,
        TRUCK_ATTACHMENT_FUEL_CAP_LEFT = 11,
        TRUCK_ATTACHMENT_FUEL_TANK_RIGHT = 12,
        TRUCK_ATTACHMENT_FUEL_CAP_RIGHT = 13,
        NUM_TRUCK_ATTACHMENTS = 14,
    };
    enum TRUCK_SOUNDS {
        TRUCK_SOUNDS_ENGINE_IDLE = 0,
        TRUCK_SOUNDS_ENGINE_MOVE = 1,
        TRUCK_SOUNDS_ADDITIONAL_MOVE_1 = 2,
        TRUCK_SOUNDS_ADDITIONAL_MOVE_2 = 3,
        TRUCK_SOUNDS_NUM_SOUNDS = 4,
    };
    // match: 0x015EF6C0
    static Sniper2_ClientVehicle_Truck *FindEntity(unsigned int uGUID) { return s_xList.FindEntity(uGUID, true); }
    static const Asura_Hashed_List<Sniper2_ClientVehicle_Truck> *GetList();
    virtual bool HandleMessage(const Asura_Message *pxMsg);
    virtual void Update();
    virtual void PostCreateInitialise();
    static Asura_Entity *Create(const Asura_Message *pxMsg);
    Asura_AnimationAttachment_Animation *GetWheelAnimationAttachment(unsigned int uAttachmentID);
    Asura_AnimationAttachment_Animation *GetLeftDoorAnimationAttachment();
    Asura_AnimationAttachment_Animation *GetRightDoorAnimationAttachment();
    // match: 0x015EFD70
    unsigned int GetAttachmentID(unsigned int uAttachType) const { return m_uAttachmentIDHashIDs[uAttachType]; }
    virtual bool IsAttachWeakSpot(const unsigned int uAttachMarker) const;
    virtual unsigned int GetDamagedBodyPartFromMarker(unsigned int uMarker) const;
    void ProcessClientUpdate(const Sniper2_Message_Truck_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri);
    void SetTargetTurnDirection(Asura_Vector_3 &);
    const Asura_Vector_3 &GetTargetTurnDirection() const;
    void SetVelocity(Asura_Vector_3 &);
    // match: 0x017D24C0
    const Asura_Vector_3 &GetVelocityVector() const { return m_xVelocity; }
    void SetMovementAngle(float);
    // match: 0x015EB190
    virtual float GetMovementAngle() const { return m_fMovementAngle; }
    // match: 0x017D2BD0
    void StopTruckSounds() { m_bStopTruckSounds = true; }
    virtual unsigned int GetPassengerFlinchBPHash(Sniper2_ClientEntity_Actor &xActor);
    // match: 0x015EB1D0
    virtual bool GetCanGenerateShake() const { return true; }
    // match: 0x015EB210
    virtual float GetCurrentAIVisionTimer(unsigned int uPlayer) const { return fSNIPER2_KNOWLEDGE_INVALID_TIMER; }
protected:
    void CreateSounds();
    void UpdateTruckSounds();
    static unsigned int GetFuelCapMarkerParam(unsigned int uIndex);
    virtual void StopAllSounds();
    Sniper2_ClientVehicle_Truck(unsigned short usClassification);
    virtual ~Sniper2_ClientVehicle_Truck();
private:
    /* 0x00F0 */ unsigned int m_uAttachmentBPHashIDs[14];
    /* 0x0128 */ unsigned int m_uAttachmentIDHashIDs[14];
public:
private:
    /* 0x0160 */ int m_aiSoundEventHandles[4];
    /* 0x0170 */ const Asura_Sound_Event *m_apxSoundEvent[4];
    /* 0x0180 */ unsigned int m_auSoundEventBPParamHashIDs[4];
    /* 0x0190 */ float m_fMovementAngle;
    /* 0x0194 */ Asura_Vector_3 m_xTargetTurnDirection;
    /* 0x01A0 */ Asura_Vector_3 m_xVelocity;
    /* 0x01AC */ float m_fTruckMovingPitchScale;
    /* 0x01B0 */ float m_fActualPitchScale;
    /* 0x01B4 */ float m_fMinPitchScale;
    /* 0x01B8 */ float m_fMaxPitchScale;
    /* 0x01BC */ bool m_bStopTruckSounds;
    /* 0x01BD */ bool m_bSoundsStopped;
    /* 0x01BE */ bool m_bHasLeftFuelTanks;
    /* 0x01BF */ bool m_bHasRightFuelTanks;
    /* 0x01C0 */ bool m_bDriverHasDismounted;
    static const unsigned int uNUM_FUELCAPS;
public:
    typedef Sniper2_ClientEntity_Vehicle PARENT;
private:
    static Asura_Hashed_List<Sniper2_ClientVehicle_Truck> s_xList;
};
// guess: Sniper2_Message_VehicleDeath: read by 2 modules; narrowest common header (8 readers)
// pdbx: 0x15FEB, 68 bytes
class Sniper2_Message_VehicleDeath : public Sniper2_Msg_MoveStart {
public:
    /* 0x003C */ unsigned int m_uDeathAnimHashID;
    /* 0x0040 */ unsigned int m_uDeathIdleAnimHashID;
};
// guess: Sniper2_Message_VehicleDeathSpecial: read by 2 modules; narrowest common header (8 readers)
// pdbx: 0x15FF7, 64 bytes
class Sniper2_Message_VehicleDeathSpecial : public Sniper2_Msg_MoveStart {
public:
    /* 0x003C */ unsigned int m_uDeathAnimHashID;
};
