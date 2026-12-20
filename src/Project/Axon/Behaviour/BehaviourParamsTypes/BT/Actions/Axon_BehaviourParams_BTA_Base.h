#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Axon_BehaviourParams_BT_Base.h"

class Asura_Chunk_Stream;

// guess: Axon_BehaviourParams_BTA_Base: out-of-line functions in Axon_BehaviourParams_BTA_Base.cpp (4)
// pdbx: 0x78C8, 32 bytes, vtable 0x01A1C8F8
class Axon_BehaviourParams_BTA_Base : public Axon_BehaviourParams_BT_Base {
public:
    typedef Axon_BehaviourParams_BT_Base PARENT;
    Axon_BehaviourParams_BTA_Base(const unsigned int uParamsType, const unsigned int uBehaviourType);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
