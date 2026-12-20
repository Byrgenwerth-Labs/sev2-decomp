#pragma once

#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_BehaviourParams;
class Axon_BehaviourParams_BTD_Dbg_OutputToLog;
class Axon_Brain;

// guess: Axon_Behaviour_BTD_Dbg_OutputToLog: out-of-line functions in Axon_Behaviour_BTD_Dbg_OutputToLog.cpp (9)
// pdbx: 0x5353, 108 bytes, vtable 0x01A1A6D8
class Axon_Behaviour_BTD_Dbg_OutputToLog : public Axon_Behaviour_BTD_Base {
public:
    typedef Axon_Behaviour_BTD_Base PARENT;
    typedef Axon_BehaviourParams_BTD_Dbg_OutputToLog PARAMS_TYPE;
    Axon_Behaviour_BTD_Dbg_OutputToLog(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void HandleParams(const Axon_BehaviourParams *pxParams);
    virtual bool Activate();
    virtual void Deactivate();
protected:
    virtual void Update(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:
    /* 0x003C */ Asura_String m_axOutputStrings[4];
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
