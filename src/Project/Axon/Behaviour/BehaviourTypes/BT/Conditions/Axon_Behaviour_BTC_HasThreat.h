#pragma once

#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Base.h"

class Asura_Chunk_Stream;
class Axon_Brain;
class Asura_Vector_2;

// pdbx: vtable 0x01A18630 (stopped for EXTRA .rtc$IMZ/.rtc$TMZ)
class Axon_Behaviour_BTC_HasThreat : public Axon_Behaviour_BTC_Base {
    typedef Axon_Behaviour_BTC_Base PARENT;
public:
    Axon_Behaviour_BTC_HasThreat(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext);
private:
    static bool ConsoleCmd_SetHasThreat(bool bHasThreat, bool bInterrogate, bool bHelp);
    static bool s_bHasThreat;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
