#pragma once

#include "Behaviour/Axon_Behaviour.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// pdbx: 0x4B7F, 64 bytes, vtable 0x01A14618
class Axon_Behaviour_BTA_Dbg_OutputToActor : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Axon_Behaviour_BTA_Dbg_OutputToActor(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void PostLoadInitialise();
    virtual Axon_Behaviour::CanRunResult CanRun();
    virtual bool Activate();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
    virtual void PerFrameUpdate(const float fTimeslice);
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
    /* 0x003C */ float m_fTimeLeft;
};
