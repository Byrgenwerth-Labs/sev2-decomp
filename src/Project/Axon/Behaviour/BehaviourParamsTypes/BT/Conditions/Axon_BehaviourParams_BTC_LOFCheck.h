#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// vtable: 0x01A1F560
class Axon_BehaviourParams_BTC_LOFCheck : public Axon_BehaviourParams_BTC_Base {
public:
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Axon_BehaviourParams_BTC_LOFCheck(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x01866C70
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x01866CC0
    static const char *GetTypeNameStatic() { return "Line-Of-Fire Check"; }
    /* 0x0044 */ Axon_MetaValue m_xPositionFrom;
    /* 0x0064 */ Axon_MetaValue m_xPositionTo;
    /* 0x0084 */ Axon_MetaValue m_xUseMinLOFDistance;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
