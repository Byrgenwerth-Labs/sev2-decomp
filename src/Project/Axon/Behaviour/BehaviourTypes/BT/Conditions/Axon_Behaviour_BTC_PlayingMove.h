#pragma once

#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// guess: Axon_Behaviour_BTC_PlayingMove: out-of-line functions in Axon_Behaviour_BTC_PlayingMove.cpp (6)
// pdbx: 0x52B9, 68 bytes, vtable 0x01A194F8
class Axon_Behaviour_BTC_PlayingMove : public Axon_Behaviour_BTC_Base {
public:
    typedef Axon_Behaviour_BTC_Base PARENT;
    Axon_Behaviour_BTC_PlayingMove(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext);
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
