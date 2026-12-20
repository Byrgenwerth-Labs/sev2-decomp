#pragma once

#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// guess: Axon_Behaviour_BTC_CanPlayMove: out-of-line functions in Axon_Behaviour_BTC_CanPlayMove.cpp (6)
// pdbx: 0x51D7, 76 bytes, vtable 0x01A17EF8
class Axon_Behaviour_BTC_CanPlayMove : public Axon_Behaviour_BTC_Base {
public:
    typedef Axon_Behaviour_BTC_Base PARENT;
    Axon_Behaviour_BTC_CanPlayMove(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext);
    union {
        /* 0x0044 */ unsigned int m_uCanPlayMoveFlags;
        /* 0x0044:0 */ unsigned int m_bCachedCheckConditionResult : 1;
    };
    /* 0x0048 */ float m_fCachedCheckConditionTimeStamp;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
