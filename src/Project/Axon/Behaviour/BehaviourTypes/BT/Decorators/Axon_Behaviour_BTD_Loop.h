#pragma once

#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_BehaviourParams;
class Axon_Brain;

// pdbx: 0x4D02, 88 bytes, vtable 0x01A1AA98
class Axon_Behaviour_BTD_Loop : public Axon_Behaviour_BTD_Base {
public:
    typedef Axon_Behaviour_BTD_Base PARENT;
    Axon_Behaviour_BTD_Loop(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void HandleParams(const Axon_BehaviourParams *pxParams);
    virtual bool Activate();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual void Update(const float fTimeslice);
    // match: 0x01846680
    virtual void RequestTerminate() { m_bWaitingForChildToTerminate = true; }
private:
    /* 0x003C */ int m_iLoopMode;
    /* 0x0040 */ int m_iExitMode;
    /* 0x0044 */ int m_iNumLoops;
    /* 0x0048 */ float m_fDuration;
    /* 0x004C */ bool m_bWaitingForChildToTerminate;
    /* 0x004D */ bool m_bChildHasEverFinishedInError;
    /* 0x0050 */ int m_iExecutionCount;
    /* 0x0054 */ float m_fTimer;
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
