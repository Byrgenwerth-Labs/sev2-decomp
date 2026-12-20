#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// pdbx: 0x16B5C, 196 bytes, vtable 0x019D35D8
class Sniper2_BehaviourParams_BTC_IsAtEmergePoint : public Axon_BehaviourParams_BTC_Base {
public:
    enum {
        eCURRENT_CHUNK_VERSION = 0,
    };
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Sniper2_BehaviourParams_BTC_IsAtEmergePoint(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;








    // match: 0x014B64D0
    // Sniper2_BehaviourParams_BTC_IsAtEmergePoint::GetTypeName
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B6520
    // Sniper2_BehaviourParams_BTC_IsAtEmergePoint::GetTypeNameStatic
    static const char *GetTypeNameStatic() { return "Is At Emerge Point"; }
    /* 0x0044 */ Axon_MetaValue m_xCoverpoint;
    /* 0x0064 */ Axon_MetaValue m_xPositionToTest;
    /* 0x0084 */ Axon_MetaValue m_xRangeToTest;
    /* 0x00A4 */ Axon_MetaValue m_xPopInAnim;
};
