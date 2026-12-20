#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// vtable: 0x019D2A04
class Sniper2_BehaviourParams_BTA_SetAtSniperPoint : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Sniper2_BehaviourParams_BTA_SetAtSniperPoint(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;





























    // match: 0x014B2A10
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B2A60
    static const char *GetTypeNameStatic() { return "Set At Sniper Point"; }

    /* 0x0020 */ Axon_MetaValue m_xSniperPointGuid;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
