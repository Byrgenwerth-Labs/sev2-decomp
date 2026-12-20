#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Axon_BehaviourParams_BT_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// guess: Axon_BehaviourParams_BTC_Base: out-of-line functions in Axon_BehaviourParams_BTC_Base.cpp (4)
// pdbx: 0x74A0, 68 bytes, vtable 0x01A1E81C
class Axon_BehaviourParams_BTC_Base : public Axon_BehaviourParams_BT_Base {
public:
    typedef Axon_BehaviourParams_BT_Base PARENT;
    Axon_BehaviourParams_BTC_Base(const unsigned int uParamsType, const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    /* 0x0020 */ bool m_bInMonitorMode;
    /* 0x0024 */ Axon_MetaValue m_xUpdatePeriod;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 2;
};
