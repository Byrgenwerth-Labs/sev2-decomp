#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// pdbx: 0x16B71, 196 bytes, vtable 0x019D3484
class Sniper2_BehaviourParams_BTC_CanHear : public Axon_BehaviourParams_BTC_Base {
public:
    enum {
        eCURRENT_CHUNK_VERSION = 0,
    };
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Sniper2_BehaviourParams_BTC_CanHear(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x014B5EF0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B5F40
    static const char *GetTypeNameStatic() { return "Can Hear"; }
    /* 0x0044 */ Axon_MetaValue m_xSourceActor;
    /* 0x0064 */ Axon_MetaValue m_xTargetObject;
    /* 0x0084 */ Axon_MetaValue m_xMaxKnowledgeLifeTime;
    /* 0x00A4 */ Axon_MetaValue m_xSoundType;
};
