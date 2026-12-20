#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// pdbx: 0x16B33, 100 bytes, vtable 0x019D3888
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
    virtual const char *GetTypeName() const;
    static const char *GetTypeNameStatic();
    /* 0x0044 */ Axon_MetaValue m_xObject;
};
