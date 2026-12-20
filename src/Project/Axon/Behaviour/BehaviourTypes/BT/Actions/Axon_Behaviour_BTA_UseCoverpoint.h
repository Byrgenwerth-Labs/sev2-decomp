#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// guess: Axon_Behaviour_BTA_UseCoverpoint: out-of-line functions in Axon_Behaviour_BTA_UseCoverpoint.cpp (10)
// pdbx: 0x5168, 84 bytes, vtable 0x01A16518
class Axon_Behaviour_BTA_UseCoverpoint : public Axon_Behaviour_BTA_Base {
public:
    enum State {
        IN_COVER = 0,
        CHOOSE_EMERGE = 1,
        MOVING_TO_EMERGE = 2,
        IN_EMERGE = 3,
        POPPED_UP = 4,
        MOVING_TO_COVER = 5,
        NUM_STATES = 6,
    };
    typedef Axon_Behaviour_BTA_Base PARENT;
    Axon_Behaviour_BTA_UseCoverpoint(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool Activate();
    virtual void Deactivate();
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual bool InitialiseFromParams(); // vtable +0x74
    virtual void SwitchToState(const unsigned int uNextState); // vtable +0x78
private:
    /* 0x003C */ unsigned int m_uCoverpointGuid;
    /* 0x0040 */ float m_fInCoverDuration;
    /* 0x0044 */ float m_fInEmergeDuration;
public:
private:
    /* 0x0048 */ unsigned int m_uState;
    /* 0x004C */ float m_fStateTimer;
    /* 0x0050 */ unsigned int m_uEmergePointIndex;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
