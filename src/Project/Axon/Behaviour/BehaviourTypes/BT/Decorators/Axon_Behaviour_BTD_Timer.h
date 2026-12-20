#pragma once

#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// guess: Axon_Behaviour_BTD_Timer: out-of-line functions in Axon_Behaviour_BTD_Timer.cpp (7)
// pdbx: 0x53F2, 68 bytes, vtable 0x01A1B590
class Axon_Behaviour_BTD_Timer : public Axon_Behaviour_BTD_Base {
public:
    typedef Axon_Behaviour_BTD_Base PARENT;
    Axon_Behaviour_BTD_Timer(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual void Update(const float fTimeslice);
private:
    /* 0x003C */ float m_fTimeLeft;
    /* 0x0040 */ bool m_bWaitingForChildToTerminate;
    static const unsigned int uCURRENT_CHUNK_VERSION = 3;
};
