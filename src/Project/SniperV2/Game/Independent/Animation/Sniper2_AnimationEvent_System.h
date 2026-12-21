#pragma once

class Sniper2_ClientEntity_PhysicalObject;

// pdbx: 0x16011, 1 bytes
class Sniper2_AnimationEvent_System {
public:
    enum ACTORSTATE {
        ACTOR_PRONE = 0,
        ACTOR_CROUCH = 1,
        ACTOR_WALK = 2,
        ACTOR_RUN = 3,
        ACTOR_SPRINT = 4,
        ACTOR_NUM_STATES = 5,
    };
    static void CreateAnimationEventForObject(const unsigned int uEventTypeHash, const Sniper2_ClientEntity_PhysicalObject *const pxObject);
    static void TriggerEventsFromFlags(const Sniper2_ClientEntity_PhysicalObject *const pxObject, const int iAnimationFlags);
    static void DebugRender();
    // match: 0x014DFB50
    // Sniper2_AnimationEvent_System::SetLastEvent
    static void SetLastEvent(const unsigned int uLastEvent) { s_uLastEvent = uLastEvent; }
private:
    static unsigned int GetEventTypeFromFlag(const Sniper2_ClientEntity_PhysicalObject *const pxObject, const unsigned int uAnimationFlag);
    static void TriggerEventFromFlag(const Sniper2_ClientEntity_PhysicalObject *const pxObject, const unsigned int uAnimationFlag);
    static Sniper2_AnimationEvent_System::ACTORSTATE GetActorState(const Sniper2_ClientEntity_PhysicalObject *const pxObject);
    static unsigned int s_axEventTypeHashes[30];
    static unsigned int s_aaxFootEventTypeHashes[2][5];
    static unsigned int s_uLastFlag;
    static unsigned int s_uLastEventType;
    static unsigned int s_uLastEntity;
    static unsigned int s_uLastEvent;
};
