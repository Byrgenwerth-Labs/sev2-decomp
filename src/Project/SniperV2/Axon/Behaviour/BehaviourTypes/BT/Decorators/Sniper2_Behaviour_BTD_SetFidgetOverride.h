#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Sniper2_BehaviourParams_BTD_SetFidgetOverride.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;
class Axon_Project_Brain;

// guess: Sniper2_Behaviour_BTD_SetFidgetOverride: out-of-line functions in Sniper2_Behaviour_BTD_SetFidgetOverride.cpp (10)
// pdbx: 0x16F24, 60 bytes, vtable 0x019D0600
class Sniper2_Behaviour_BTD_SetFidgetOverride : public Axon_Behaviour_BTD_Base {
public:
    typedef Axon_Behaviour_BTD_Base PARENT;
    Sniper2_Behaviour_BTD_SetFidgetOverride(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void Deactivate();
protected:
    virtual void Update(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
    void TriggerEvent(Sniper2_BehaviourParams_BTD_SetFidgetOverride::Event eEvent);
private:
    Axon_Project_Brain &GetProjectBrain();
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
