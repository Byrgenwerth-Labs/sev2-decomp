#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"

class Asura_Chunk_Stream;

// pdbx: 0x75F9, 68 bytes, vtable 0x01A1F2F0
class Axon_BehaviourParams_BTC_HasThreat : public Axon_BehaviourParams_BTC_Base {
public:
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Axon_BehaviourParams_BTC_HasThreat(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x01866310
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x01866360
    static const char *GetTypeNameStatic() { return "Has Threat"; }
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
