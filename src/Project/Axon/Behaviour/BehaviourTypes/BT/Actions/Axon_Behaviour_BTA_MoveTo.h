#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// guess: Axon_Behaviour_BTA_MoveTo: out-of-line functions in Axon_Behaviour_BTA_MoveTo.cpp (10)
// pdbx: 0x50F3, 84 bytes, vtable 0x01A154A8
class Axon_Behaviour_BTA_MoveTo : public Axon_Behaviour_BTA_Base {
public:
    enum State {
        INITIAL = 0,
        FINDING_ROUTE = 1,
        TRAVERSING_ROUTE = 2,
    };
    typedef Axon_Behaviour_BTA_Base PARENT;
    Axon_Behaviour_BTA_MoveTo(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool Activate();
    virtual void Deactivate();
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual void FindAndStartRoute(); // vtable +0x74
private:
    void ApplyOffsetToDestination();
public:
private:
    /* 0x003C */ int m_iState;
    /* 0x0040 */ Asura_Vector_3 m_xDestinationPos;
    /* 0x004C */ float m_fDestinationOffsetMin;
    /* 0x0050 */ float m_fDestinationOffsetMax;
    static const unsigned int uCURRENT_CHUNK_VERSION = 6;
};
