#pragma once

#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_BehaviourParams_BTD_Dbg_Breakpoint;
class Axon_Brain;

// guess: Axon_Behaviour_BTD_Dbg_Breakpoint: out-of-line functions in Axon_Behaviour_BTD_Dbg_Breakpoint.cpp (9)
// pdbx: 0x532C, 64 bytes, vtable 0x01A1A3B0
class Axon_Behaviour_BTD_Dbg_Breakpoint : public Axon_Behaviour_BTD_Base {
public:
    typedef Axon_Behaviour_BTD_Base PARENT;
    typedef Axon_BehaviourParams_BTD_Dbg_Breakpoint PARAMS_TYPE;
    Axon_Behaviour_BTD_Dbg_Breakpoint(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void Deactivate();
protected:
    virtual void Update(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:
    void PauseBrain();
    /* 0x003C */ bool m_bCachedIsFinished;
    /* 0x003D */ bool m_bCachedIsInError;
    /* 0x003E */ bool m_bBreakOnExitDueToSuccess;
    /* 0x003F */ bool m_bBreakOnExitDueToFailure;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
