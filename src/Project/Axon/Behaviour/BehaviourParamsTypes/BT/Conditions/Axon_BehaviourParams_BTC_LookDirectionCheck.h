#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// pdbx: 0x75A5, 132 bytes, vtable 0x01A1F69C
class Axon_BehaviourParams_BTC_LookDirectionCheck : public Axon_BehaviourParams_BTC_Base {
public:
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Axon_BehaviourParams_BTC_LookDirectionCheck(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x018671B0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x01867200
    static const char *GetTypeNameStatic() { return "Look Direction Check"; }
    /* 0x0044 */ Axon_MetaValue m_xPosition;
    /* 0x0064 */ Axon_MetaValue m_xTolerance;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
