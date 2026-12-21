#pragma once

#include "Core/Asura_HashedList.h"

template <typename T> class Asura_Hashed_List;
class Sniper2_ClientEntity_PhysicalObject;

// guess: AWARENESS_STATE: read by 3 modules; narrowest common header (3 readers)
// pdbx: 0x24C09, 4 bytes
enum AWARENESS_STATE {
    AS_INVALID = 0,
    AS_ABOUT_TO_SEE = 1,
    AS_SEEN = 2,
    AS_CANT_SEE = 3,
}; 
















// pdbx: 3 complete definitions; of the class's 6 functions here and 14 in all, each declares:
//   0x121D8  20 bytes  2 here, 6 in all
//   0x23879  20 bytes  2 here, 6 in all
//   0x24C15  40 bytes  6 here, 13 in all  (written)
// vtable: 0x01A04DC0
// 0x24C15: 40 bytes, unique name VSniper2_AwarenessPointer@@, property 0x0226
class Sniper2_AwarenessPointer {
    /* 0x0000 */ // vfptr (<vtshape 4> *)
public:
    Sniper2_AwarenessPointer();
    Sniper2_AwarenessPointer(unsigned int);
    // match: 0x016EB620
    // Sniper2_AwarenessPointer::~Sniper2_AwarenessPointer
    virtual ~Sniper2_AwarenessPointer() { s_xList.RemoveFromList(this); }  // vtable +0x00
    bool operator==(const Sniper2_AwarenessPointer &) const;



    // match: 0x016EC640
    // Sniper2_AwarenessPointer::GetGuid
    unsigned int GetGuid() const { return m_uActorGuid; }
    // match: 0x016EDFA0
    // Sniper2_AwarenessPointer::GetState
    AWARENESS_STATE GetState() const { return m_eCurrentState; }  // pdbx: line 53
    void SetGlobalRoation(float);
    // match: 0x016EE8D0
    // Sniper2_AwarenessPointer::IsDestroyed
    bool IsDestroyed() const { return false; }  // pdbx: line 55
    void InitialiseFromBlueprint();
    virtual void Update(const Sniper2_ClientEntity_PhysicalObject *); // vtable +0x04
    virtual void Render3D(); // vtable +0x08
    virtual void Render2D() = 0; // vtable +0x0C
    void RequestState(AWARENESS_STATE);
    // match: 0x016ECFB0
    // Sniper2_AwarenessPointer::FindEntity
    static Sniper2_AwarenessPointer *FindEntity(unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); }  // pdbx: line 65
    // match: 0x016ED010
    // Sniper2_AwarenessPointer::GetList
    static Asura_Hashed_List<Sniper2_AwarenessPointer> &GetList() { return s_xList; }  // pdbx: line 66
protected:
    void OnStateChange();
    /* 0x0004 */ float m_fGlobalRotation;
    /* 0x0008 */ float m_fFadeInTimer;
    /* 0x000C */ float m_fFadeOutTimer;
    /* 0x0010 */ float m_fVisionTimer;
    /* 0x0014 */ float m_fDistance;
    /* 0x0018 */ unsigned int m_uActorGuid;
    /* 0x001C */ AWARENESS_STATE m_eCurrentState;
    /* 0x0020 */ AWARENESS_STATE m_eRequestedState;
    /* 0x0024 */ unsigned int m_uColour;
private:
    static Asura_Hashed_List<Sniper2_AwarenessPointer> s_xList;
};
// vtable: 0x01A04FB8
// 0x24C3F: 40 bytes, unique name VSniper2_AwarenessPointer_Actor@@, property 0x0236
class Sniper2_AwarenessPointer_Actor : public Sniper2_AwarenessPointer {
    // base Sniper2_AwarenessPointer at 0
    typedef Sniper2_AwarenessPointer PARENT; // 0x121C1
public:
    Sniper2_AwarenessPointer_Actor();
    // match: 0x016ED5A0
    // Sniper2_AwarenessPointer_Actor::Sniper2_AwarenessPointer_Actor
    Sniper2_AwarenessPointer_Actor(unsigned int uActorGuid) : Sniper2_AwarenessPointer(uActorGuid) { }  // pdbx: line 92
    // match: 0x016ED680
    // Sniper2_AwarenessPointer_Actor::~Sniper2_AwarenessPointer_Actor
    virtual ~Sniper2_AwarenessPointer_Actor() { }  // pdbx: line 93
    virtual void Update(const Sniper2_ClientEntity_PhysicalObject *);
    virtual void Render2D();
};
// vtable: 0x01A04FCC
// 0x24C4F: 40 bytes, unique name VSniper2_AwarenessPointer_Vehicle@@, property 0x0236
class Sniper2_AwarenessPointer_Vehicle : public Sniper2_AwarenessPointer {
    // base Sniper2_AwarenessPointer at 0
    typedef Sniper2_AwarenessPointer PARENT; // 0x121C1
public:
    Sniper2_AwarenessPointer_Vehicle();
    // match: 0x016ED6E0
    // Sniper2_AwarenessPointer_Vehicle::Sniper2_AwarenessPointer_Vehicle
    Sniper2_AwarenessPointer_Vehicle(unsigned int uActorGuid) : Sniper2_AwarenessPointer(uActorGuid) { }  // pdbx: line 105
    // match: 0x016ED7C0
    // Sniper2_AwarenessPointer_Vehicle::~Sniper2_AwarenessPointer_Vehicle
    virtual ~Sniper2_AwarenessPointer_Vehicle() { }  // pdbx: line 106
    virtual void Update(const Sniper2_ClientEntity_PhysicalObject *);
    virtual void Render2D();
};
// pdbx: 2 complete definitions; of the class's 1 functions here and 19 in all, each declares:
//   0x121F3  20 bytes  0 here, 9 in all
//   0x24C5B  16 bytes  1 here, 18 in all  (written)
// 0x24C5B: 16 bytes, unique name VSniper2_Actor_AwarenessMeter@@, property 0x0202
class Sniper2_Actor_AwarenessMeter {
public:
    static Sniper2_Actor_AwarenessMeter &Create(unsigned int, unsigned int);
    static void AddVariables();
    static void Release();
    static void Update();
    static void Render3D();
    static void Render2D();
    static void AddPointer(unsigned int, AWARENESS_STATE, bool);
    static void RemovePointer(const unsigned int);
    static unsigned int GetOwner();
    static void UpdateConsoleVars(const float, const float, const float, const float, const AWARENESS_STATE);
    static void SetVisionTimer(float);
    static void SetDistance(float);
    static void SetFadeInTimer(float);
    static void SetFadeOutTimer(float);
    // match: 0x016EBC30
    // Sniper2_Actor_AwarenessMeter::GetDistanceScaleThreshold
    static float GetDistanceScaleThreshold() { return s_pxAwarenessMeter != NULL ? s_pxAwarenessMeter->m_fDistanceScaleThreshold : 0.0f; }  // pdbx: line 137
    static void PlaySoundEventForLostVision();
    static void PlaySoundEventForNewVision();
protected:
    Sniper2_Actor_AwarenessMeter();
    Sniper2_Actor_AwarenessMeter(unsigned int);
    ~Sniper2_Actor_AwarenessMeter();
    void InitialiseFromBlueprint();
    static bool IsPointerActive(const unsigned int);
    static bool CanAddPointer(const unsigned int);
private:
    static Sniper2_Actor_AwarenessMeter *s_pxAwarenessMeter;
    /* 0x0000 */ unsigned int m_uOwnerGuid;
    /* 0x0004 */ unsigned int m_uSoundType_NewVision;
    /* 0x0008 */ unsigned int m_uSoundType_LostVision;
    /* 0x000C */ float m_fDistanceScaleThreshold;
    static float s_fVisionTimer;
    static float s_fDistance;
    static float s_fFadeInTimer;
    static float s_fFadeOutTimer;
};
