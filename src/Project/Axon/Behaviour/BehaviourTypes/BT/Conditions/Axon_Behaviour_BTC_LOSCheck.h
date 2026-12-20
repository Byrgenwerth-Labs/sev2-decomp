#pragma once

#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_BehaviourParams_BTC_LOSCheck;
class Axon_Brain;

// guess: Axon_Behaviour_BTC_LOSCheck: out-of-line functions in Axon_Behaviour_BTC_LOSCheck.cpp (9)
// pdbx: 0x2460B, 68 bytes, vtable 0x01A18CF8
class Axon_Behaviour_BTC_LOSCheck : public Axon_Behaviour_BTC_Base {
public:
    typedef Axon_Behaviour_BTC_Base PARENT;
    Axon_Behaviour_BTC_LOSCheck(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext);
    virtual bool GetBoundingBoxOnlyFlag(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext, const Axon_BehaviourParams_BTC_LOSCheck &xLCParams); // vtable +0x7C
    virtual unsigned int GetFlagsToIgnore(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext, const Axon_BehaviourParams_BTC_LOSCheck &xLCParams); // vtable +0x80
    virtual unsigned int GetFlagsToTestFor(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext, const Axon_BehaviourParams_BTC_LOSCheck &xLCParams); // vtable +0x84
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
