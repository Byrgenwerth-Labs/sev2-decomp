#pragma once

#include "Behaviour/Axon_BehaviourParams.h"

class Asura_Chunk_Stream;

// guess: Axon_BehaviourParams_BT_Base: out-of-line functions in Axon_BehaviourParams_BT_Base.cpp (5)
// pdbx: 0x49CB, 32 bytes, vtable 0x01A1C7EC
class Axon_BehaviourParams_BT_Base : public Axon_BehaviourParams {
public:
    typedef Axon_BehaviourParams PARENT;
    Axon_BehaviourParams_BT_Base(const unsigned int uParamsType, const unsigned int uBehaviourType);
    virtual ~Axon_BehaviourParams_BT_Base();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
