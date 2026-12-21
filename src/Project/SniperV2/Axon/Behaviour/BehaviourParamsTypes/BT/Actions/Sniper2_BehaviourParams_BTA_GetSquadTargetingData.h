#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// vtable: 0x019D16FC
// pdbx: 0x16D59, 128 bytes, vtable 0x019D16FC
class Sniper2_BehaviourParams_BTA_GetSquadTargetingData : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Sniper2_BehaviourParams_BTA_GetSquadTargetingData(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
































    // match: 0x014AEBC0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014AEC10
    static const char *GetTypeNameStatic() { return "Get Squad Targeting Data"; }
    /* 0x0020 */ Axon_MetaValue m_xTarget;
    /* 0x0040 */ Axon_MetaValue m_xTargetPosition;
    /* 0x0060 */ Axon_MetaValue m_xRole;
private:
    static const unsigned int uMIN_SUPPORTED_CHUNK_VERSION = 0;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
