#pragma once

#include "Entity/PhysicalObject/Vehicle/Sniper2_ClientEntity_Vehicle.h"

class Asura_AnimationAttachment_Animation;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_Sound_Event;
class Asura_Vector_3;
class Sniper2_Message_PassengerCar_ClientUpdate;

// pdbx: 0x24886, 708 bytes, vtable 0x019EA5C0
class Sniper2_ClientVehicle_PassengerCar : public Sniper2_ClientEntity_Vehicle {
public:
    enum PASSENGER_CAR_ATTACHMENTS {
        PASSENGER_CAR_ATTACHMENT_WHEEL_FRONT_LEFT = 0,
        PASSENGER_CAR_ATTACHMENT_WHEEL_FRONT_RIGHT = 1,
        PASSENGER_CAR_ATTACHMENT_WHEEL_BACK_LEFT = 2,
        PASSENGER_CAR_ATTACHMENT_WHEEL_BACK_RIGHT = 3,
        PASSENGER_CAR_ATTACHMENT_DOOR_FRONT_LEFT = 4,
        PASSENGER_CAR_ATTACHMENT_DOOR_FRONT_RIGHT = 5,
        PASSENGER_CAR_ATTACHMENT_DOOR_BACK_LEFT = 6,
        PASSENGER_CAR_ATTACHMENT_DOOR_BACK_RIGHT = 7,
        PASSENGER_CAR_ATTACHMENT_WINDSCREEN = 8,
        NUM_PASSENGER_CAR_ATTACHMENTS = 9,
    };
    enum PASSENGER_CAR_SOUNDS {
        PASSENGER_CAR_SOUNDS_ENGINE_IDLE = 0,
        PASSENGER_CAR_SOUNDS_ENGINE_MOVE = 1,
        PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_1 = 2,
        PASSENGER_CAR_SOUNDS_ADDITIONAL_MOVE_2 = 3,
        PASSENGER_CAR_SOUNDS_NUM_SOUNDS = 4,
    };
    static Sniper2_ClientVehicle_PassengerCar *FindEntity(unsigned int uGUID);
    static const Asura_Hashed_List<Sniper2_ClientVehicle_PassengerCar> *GetList();
    virtual bool HandleMessage(const Asura_Message *pxMsg);
    virtual void Update();
    virtual void PostCreateInitialise();
    static Asura_Entity *Create(const Asura_Message *pxMsg);
    void ProcessClientUpdate(const Sniper2_Message_PassengerCar_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri);
    Asura_AnimationAttachment_Animation *GetAnimationAttachment(unsigned int uAttachmentID);
    void SetTargetTurnDirection(Asura_Vector_3 &);
    const Asura_Vector_3 &GetTargetTurnDirection() const;
    void SetVelocity(Asura_Vector_3 &);
    // match: 0x017C9070
    // Sniper2_ClientVehicle_PassengerCar::GetVelocityVector
    const Asura_Vector_3 &GetVelocityVector() const { return m_xVelocity; }
    void SetMovementAngle(float);
    virtual float GetMovementAngle() const;
    // match: 0x017C97B0
    // Sniper2_ClientVehicle_PassengerCar::StopCarSounds
    void StopCarSounds() { m_bStopCarSounds = true; }
    virtual float GetCurrentAIVisionTimer(unsigned int uPlayer) const;
protected:
    void CreateSounds();
    void UpdateCarSounds();
    virtual void StopAllSounds();
public:
protected:
    /* 0x00F0 */ unsigned int m_uAttachmentBPHashIDs[9];
    /* 0x0114 */ unsigned int m_uAttachmentIDHashIDs[9];
    Sniper2_ClientVehicle_PassengerCar(unsigned short usClassification);
    virtual ~Sniper2_ClientVehicle_PassengerCar();
public:
protected:
    /* 0x0138 */ int m_aiSoundEventHandles[4];
    /* 0x0148 */ const Asura_Sound_Event *m_apxSoundEvent[4];
    /* 0x0158 */ unsigned int m_auSoundEventBPParamHashIDs[4];
    /* 0x0168 */ Asura_Vector_3 m_xTargetTurnDirection;
    /* 0x0174 */ Asura_Vector_3 m_xVelocity;
    /* 0x0180 */ float m_fMovementAngle;
    /* 0x0184 */ float m_fMinPitchScale;
    /* 0x0188 */ float m_fMaxPitchScale;
    /* 0x018C */ float m_fTruckMovingPitchScale;
    /* 0x0190 */ float m_fActualPitchScale;
    /* 0x0194 */ bool m_bStopCarSounds;
    /* 0x0195 */ bool m_bSoundsStopped;
public:
    typedef Sniper2_ClientEntity_Vehicle PARENT;
private:
    static Asura_Hashed_List<Sniper2_ClientVehicle_PassengerCar> s_xList;
};

#include "Knowledge/Sniper2_Knowledge.h"

// match: 0x015F6C70
inline float Sniper2_ClientVehicle_PassengerCar::GetMovementAngle() const { return m_fMovementAngle; }
// match: 0x015F6CB0
inline float Sniper2_ClientVehicle_PassengerCar::GetCurrentAIVisionTimer(unsigned int uPlayer) const { return fSNIPER2_KNOWLEDGE_INVALID_TIMER; }
