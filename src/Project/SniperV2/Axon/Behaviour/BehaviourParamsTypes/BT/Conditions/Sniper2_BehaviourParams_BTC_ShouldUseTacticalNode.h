#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// vtable: 0x019D3888
class Sniper2_BehaviourParams_BTC_ShouldUseTacticalNode : public Axon_BehaviourParams_BTC_Base {
public:
    enum {
        eCURRENT_CHUNK_VERSION = 1,
    };
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Sniper2_BehaviourParams_BTC_ShouldUseTacticalNode(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x014B6EF0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B6F40
    static const char *GetTypeNameStatic() { return "Should Use Tactical Node"; }
    /* 0x0044 */ Axon_MetaValue m_xObject;
};
