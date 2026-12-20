#pragma once

#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Base.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_LOSCheck.h"

class Asura_Chunk_Stream;
class Axon_BehaviourParams_BTC_LOSCheck;
class Axon_Brain;

// guess: Sniper2_Behaviour_BTC_LOSCheck: out-of-line functions in Sniper2_Behaviour_BTC_LOSCheck.cpp (6)
// pdbx: 0x24E04, 68 bytes, vtable 0x019CFC98
class Sniper2_Behaviour_BTC_LOSCheck : public Axon_Behaviour_BTC_LOSCheck {
public:
    typedef Axon_Behaviour_BTC_LOSCheck PARENT;
    Sniper2_Behaviour_BTC_LOSCheck(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
protected:
    virtual bool CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext);
    virtual bool GetBoundingBoxOnlyFlag(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext, const Axon_BehaviourParams_BTC_LOSCheck &xLCParams);
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
