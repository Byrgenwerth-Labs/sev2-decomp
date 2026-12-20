#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"

class Asura_Chunk_Stream;

// pdbx: 0x78A2, 68 bytes, vtable 0x01A1E704
class Axon_BehaviourParams_BTC_AND : public Axon_BehaviourParams_BTC_Base {
public:
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Axon_BehaviourParams_BTC_AND(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual const char *GetTypeName() const;
    static const char *GetTypeNameStatic();
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
