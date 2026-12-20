#pragma once

#include "Behaviour/Axon_Behaviour.h"

class Axon_Behaviour_GS2Actor;
class Axon_Brain;

// pdbx: 0x4A07, 36 bytes, vtable 0x01A12F60
class Axon_Behaviour_GS2Interface : public Axon_Behaviour {
public:
    typedef Axon_Behaviour PARENT;
    Axon_Behaviour_GS2Interface(const unsigned int uBehaviourType, Axon_Brain &xBrain);
    virtual ~Axon_Behaviour_GS2Interface();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    Axon_Behaviour_GS2Actor *GetGSActorBehaviour() const;
    virtual bool ShouldExitGamescene(); // vtable +0x74
    virtual bool HasNextGuidControl(); // vtable +0x78
    virtual unsigned int GetNextGamesceneEntityGuid(); // vtable +0x7C
    virtual float GetRemainingTimeslice(); // vtable +0x80
};
