#pragma once

#include "Core/Asura_HashedList.h"

class Sniper2_ClientEntity_PhysicalObject;

// guess: AWARENESS_STATE: read by 3 modules; narrowest common header (3 readers)
// pdbx: 0x24C09, 4 bytes
enum AWARENESS_STATE {
    AS_INVALID = 0,
    AS_ABOUT_TO_SEE = 1,
    AS_SEEN = 2,
    AS_CANT_SEE = 3,
};























// vtable: 0x01A04DC0
class Sniper2_AwarenessPointer {
public:
    Sniper2_AwarenessPointer();
    Sniper2_AwarenessPointer(unsigned int uActorGuid);

    // match: 0x016EB620
    virtual ~Sniper2_AwarenessPointer() { s_xList.RemoveFromList(this); } // vtable +0x00
    bool operator==(const Sniper2_AwarenessPointer &) const;




    // match: 0x016EC640
    unsigned int GetGuid() const { return m_uActorGuid; }
    // match: 0x016EDFA0
    AWARENESS_STATE GetState() const { return m_eCurrentState; }
    void SetGlobalRoation(float);
    // match: 0x016EE8D0
    bool IsDestroyed() const { return false; }
    void InitialiseFromBlueprint();
    virtual void Update(const Sniper2_ClientEntity_PhysicalObject *pxAttacker); // vtable +0x04
    virtual void Render3D(); // vtable +0x08
    virtual void Render2D() = 0; // vtable +0x0C
    void RequestState(AWARENESS_STATE eState);

    // match: 0x016ECFB0
    static Sniper2_AwarenessPointer *FindEntity(unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); }
    // match: 0x016ED010
    static Asura_Hashed_List<Sniper2_AwarenessPointer> &GetList() { return s_xList; }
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
class Sniper2_AwarenessPointer_Actor : public Sniper2_AwarenessPointer {
public:
    typedef Sniper2_AwarenessPointer PARENT;
    Sniper2_AwarenessPointer_Actor();
    // match: 0x016ED5A0
    Sniper2_AwarenessPointer_Actor(unsigned int uActorGuid) : Sniper2_AwarenessPointer(uActorGuid) { }
    // match: 0x016ED680
    virtual ~Sniper2_AwarenessPointer_Actor() { }
    virtual void Update(const Sniper2_ClientEntity_PhysicalObject *pxAttacker);
    virtual void Render2D();
};

// vtable: 0x01A04FCC
class Sniper2_AwarenessPointer_Vehicle : public Sniper2_AwarenessPointer {
public:
    typedef Sniper2_AwarenessPointer PARENT;
    Sniper2_AwarenessPointer_Vehicle();
    // match: 0x016ED6E0
    Sniper2_AwarenessPointer_Vehicle(unsigned int uActorGuid) : Sniper2_AwarenessPointer(uActorGuid) { }
    // match: 0x016ED7C0
    virtual ~Sniper2_AwarenessPointer_Vehicle() { }
    virtual void Update(const Sniper2_ClientEntity_PhysicalObject *pxAttacker);
    virtual void Render2D();
};






// pdbx: 0x24C5B, 16 bytes
class Sniper2_Actor_AwarenessMeter {
public:
    static Sniper2_Actor_AwarenessMeter &Create(unsigned int uOwner, unsigned int uSize);
    static void AddVariables();
    static void Release();
    static void Update();
    static void Render3D();
    static void Render2D();
    static void AddPointer(unsigned int uAIGuid, AWARENESS_STATE eState, bool bIsVehicle);
    static void RemovePointer(const unsigned int uGuid);
    static unsigned int GetOwner();
    static void UpdateConsoleVars(const float fVisionTimer, const float fFadeInTimer, const float fFadeOutTimer, const float fDistance, const AWARENESS_STATE eState);
    static void SetVisionTimer(float);
    static void SetDistance(float);
    static void SetFadeInTimer(float);
    static void SetFadeOutTimer(float);


    // match: 0x016EBC30
    static float GetDistanceScaleThreshold() { return s_pxAwarenessMeter != NULL ? s_pxAwarenessMeter->m_fDistanceScaleThreshold : 0.0f; }
    static void PlaySoundEventForLostVision();
    static void PlaySoundEventForNewVision();
protected:
    Sniper2_Actor_AwarenessMeter();
    Sniper2_Actor_AwarenessMeter(unsigned int uOwner);
    ~Sniper2_Actor_AwarenessMeter();
    void InitialiseFromBlueprint();
    static bool IsPointerActive(const unsigned int uGuid);
    static bool CanAddPointer(const unsigned int uGuid);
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
