#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x01A201D4
class Axon_BehaviourParams_BTC_True : public Axon_BehaviourParams_BTC_Base {
public:
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Axon_BehaviourParams_BTC_True(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x0186AA60
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0186AAB0
    static const char *GetTypeNameStatic() { return "True"; }
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
