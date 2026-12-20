#pragma once

#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_BehaviourParams_BTD_Dbg_OutputToActor;
class Axon_Brain;

// guess: Axon_Behaviour_BTD_Dbg_OutputToActor: out-of-line functions in Axon_Behaviour_BTD_Dbg_OutputToActor.cpp (8)
// pdbx: 0x533F, 60 bytes, vtable 0x01A1A540
class Axon_Behaviour_BTD_Dbg_OutputToActor : public Axon_Behaviour_BTD_Base {
public:
    typedef Axon_Behaviour_BTD_Base PARENT;
    typedef Axon_BehaviourParams_BTD_Dbg_OutputToActor PARAMS_TYPE;
    Axon_Behaviour_BTD_Dbg_OutputToActor(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void Deactivate();
protected:
    virtual void Update(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
