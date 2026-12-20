#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"

class Asura_Chunk_Stream;

// pdbx: 0x75E5, 80 bytes, vtable 0x01A1F424
class Axon_BehaviourParams_BTC_HealthCheck : public Axon_BehaviourParams_BTC_Base {
public:
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Axon_BehaviourParams_BTC_HealthCheck(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual const char *GetTypeName() const;
    static const char *GetTypeNameStatic();
    /* 0x0044 */ int m_iHealthCheckMode;
    /* 0x0048 */ float m_fLimit;
    /* 0x004C */ float m_fHighLimit;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
