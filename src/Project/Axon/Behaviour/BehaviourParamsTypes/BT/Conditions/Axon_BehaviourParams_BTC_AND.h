#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x01A1E704
class Axon_BehaviourParams_BTC_AND : public Axon_BehaviourParams_BTC_Base {
public:
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Axon_BehaviourParams_BTC_AND(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x01862850
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x018628A0
    static const char *GetTypeNameStatic() { return "AND"; }
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
