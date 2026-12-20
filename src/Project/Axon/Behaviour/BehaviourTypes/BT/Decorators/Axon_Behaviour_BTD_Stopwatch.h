#pragma once

#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Base.h"
#include "Blackboard/Asura_Blackboard_System.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// guess: Axon_Behaviour_BTD_Stopwatch: out-of-line functions in Axon_Behaviour_BTD_Stopwatch.cpp (8)
// pdbx: 0x2460F, 72 bytes, vtable 0x01A1B410
class Axon_Behaviour_BTD_Stopwatch : public Axon_Behaviour_BTD_Base {
public:
    typedef Axon_Behaviour_BTD_Base PARENT;
    Axon_Behaviour_BTD_Stopwatch(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual bool Activate();
    virtual void Deactivate();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual void Update(const float fTimeslice);
private:
    /* 0x003C */ Asura_Blackboard_Var_Ref m_xDestBBVar;
    /* 0x0044 */ float m_fTime;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
