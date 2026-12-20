#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// pdbx: 0x74DD, 268 bytes, vtable 0x01A2009C
class Axon_BehaviourParams_BTC_RangeCheck : public Axon_BehaviourParams_BTC_Base {
public:
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Axon_BehaviourParams_BTC_RangeCheck(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual const char *GetTypeName() const;
    static const char *GetTypeNameStatic();
    /* 0x0044 */ Axon_MetaValue m_xPositionOne;
    /* 0x0064 */ int m_iRangeCheckShape;
    /* 0x0068 */ int m_iRangeCheckMode;
    /* 0x006C */ Axon_MetaValue m_xLowLimitOne;
    /* 0x008C */ Axon_MetaValue m_xLowLimitTwo;
    /* 0x00AC */ Axon_MetaValue m_xHighLimitOne;
    /* 0x00CC */ Axon_MetaValue m_xHighLimitTwo;
    /* 0x00EC */ Axon_MetaValue m_xPositionTwo;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
