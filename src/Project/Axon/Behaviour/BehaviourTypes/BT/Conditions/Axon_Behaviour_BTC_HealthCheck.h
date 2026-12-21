#pragma once

#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_BehaviourParams;
class Axon_Brain;

// guess: Axon_Behaviour_BTC_HealthCheck: out-of-line functions in Axon_Behaviour_BTC_HealthCheck.cpp (7)
// pdbx: 0x524B, 80 bytes, vtable 0x01A187E0
class Axon_Behaviour_BTC_HealthCheck : public Axon_Behaviour_BTC_Base {
public:
    typedef Axon_Behaviour_BTC_Base PARENT;
    Axon_Behaviour_BTC_HealthCheck(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void HandleParams(const Axon_BehaviourParams *pxParams);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext);
private:
    /* 0x0044 */ int m_iHealthCheckMode;
    /* 0x0048 */ float m_fLimit;
    /* 0x004C */ float m_fHighLimit;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
