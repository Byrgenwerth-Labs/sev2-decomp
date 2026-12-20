#pragma once

#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Actor.h"

class Asura_Message;
class Axon_Project_Brain;

// guess: Sniper2_Behaviour_GS2Actor: out-of-line functions in Sniper2_Behaviour_GS2Actor.cpp (2)
// pdbx: 0x174FE, 100 bytes, vtable 0x019CA290
class Sniper2_Behaviour_GS2Actor : public Axon_Behaviour_GS2Actor {
public:
    typedef Axon_Behaviour_GS2Actor PARENT;
    Sniper2_Behaviour_GS2Actor(Axon_Project_Brain &xBrain);
protected:
    virtual bool HandleMessage(const Asura_Message *pxMessage);
};
