#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"

class Asura_Chunk_Stream;

// guess: Axon_BT_HealthCheckMode: its type record directly precedes this class, which has m_iHealthCheckMode
// pdbx: 0x75D1, 4 bytes
enum Axon_BT_HealthCheckMode {
    AXON_BT_HCM_LOWER_THAN = 0,
    AXON_BT_HCM_BETWEEN = 1,
    AXON_BT_HCM_HIGHER_THAN = 2,
    AXON_BT_HCM_END_ENUM = 3,
};

// vtable: 0x01A1F424
class Axon_BehaviourParams_BTC_HealthCheck : public Axon_BehaviourParams_BTC_Base {
public:
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Axon_BehaviourParams_BTC_HealthCheck(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x01866720
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x01866770
    static const char *GetTypeNameStatic() { return "Health Check"; }
    /* 0x0044 */ int m_iHealthCheckMode;
    /* 0x0048 */ float m_fLimit;
    /* 0x004C */ float m_fHighLimit;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
