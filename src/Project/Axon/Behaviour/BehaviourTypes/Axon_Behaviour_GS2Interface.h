#pragma once

#include "Behaviour/Axon_Behaviour.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Network/Asura_Guid.h"

class Axon_Behaviour_GS2Actor;
class Axon_Brain;

// vtable: 0x01A12F60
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



















// match: 0x018040E0
inline Axon_Behaviour_GS2Interface::Axon_Behaviour_GS2Interface(const unsigned int uBehaviourType, Axon_Brain &xBrain) : Axon_Behaviour(uBehaviourType, xBrain) { }
// match: 0x01804340
inline Axon_Behaviour_GS2Interface::~Axon_Behaviour_GS2Interface() { }
// match: 0x01804150
inline bool Axon_Behaviour_GS2Interface::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_GS2_INTERFACE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x018041D0
inline bool Axon_Behaviour_GS2Interface::ShouldExitGamescene() { return false; }

// match: 0x01804210
inline bool Axon_Behaviour_GS2Interface::HasNextGuidControl() { return false; }
// match: 0x01804250
inline unsigned int Axon_Behaviour_GS2Interface::GetNextGamesceneEntityGuid() { return ASURA_GUID_UNREGISTERED; }

// match: 0x01804290
inline float Axon_Behaviour_GS2Interface::GetRemainingTimeslice() { return 0.0f; }
