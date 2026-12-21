#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Managers/Axon_BehaviourParams_BTM_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// vtable: 0x019D3EDC
class Sniper2_BehaviourParams_BTM_Cover : public Axon_BehaviourParams_BTM_Base {
public:
    typedef Axon_BehaviourParams_BTM_Base PARENT;
    Sniper2_BehaviourParams_BTM_Cover(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;


























    // match: 0x014B8AA0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B8AF0
    static const char *GetTypeNameStatic() { return "Cover"; }
    /* 0x0024 */ unsigned int m_uEnterCoverBTHash;
    /* 0x0028 */ unsigned int m_uExitCoverBTHash;
    /* 0x002C */ unsigned int m_uInCoverBTHash;
    /* 0x0030 */ unsigned int m_uEmergeFromBTHash;
    /* 0x0034 */ unsigned int m_uReturnToBTHash;
    /* 0x0038 */ unsigned int m_uEmergedBTHash;
    /* 0x003C */ Axon_MetaValue m_xCoverpointToUse;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
