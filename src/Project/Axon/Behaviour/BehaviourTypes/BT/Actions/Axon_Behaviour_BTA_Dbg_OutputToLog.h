#pragma once

#include "Behaviour/Axon_Behaviour.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_BehaviourParams;
class Axon_Brain;

// vtable: 0x01A147B0
class Axon_Behaviour_BTA_Dbg_OutputToLog : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Axon_Behaviour_BTA_Dbg_OutputToLog(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void HandleParams(const Axon_BehaviourParams *pxParams);
    // match: 0x018160B0
    virtual Axon_Behaviour::CanRunResult CanRun() { return KEEP_EVALUATING; }
    virtual bool Activate();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:
    /* 0x003C */ Asura_String m_xString;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
