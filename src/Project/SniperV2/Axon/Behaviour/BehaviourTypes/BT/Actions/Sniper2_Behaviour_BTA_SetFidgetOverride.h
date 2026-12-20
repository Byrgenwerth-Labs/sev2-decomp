#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;
class Axon_Project_Brain;

// guess: Sniper2_Behaviour_BTA_SetFidgetOverride: out-of-line functions in Sniper2_Behaviour_BTA_SetFidgetOverride.cpp (7)
// pdbx: 0x17121, 60 bytes, vtable 0x019CDF58
class Sniper2_Behaviour_BTA_SetFidgetOverride : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_SetFidgetOverride(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
protected:
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:
    Axon_Project_Brain &GetProjectBrain();
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
