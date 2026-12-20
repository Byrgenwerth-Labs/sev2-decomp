#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Axon_BehaviourParams_BT_Base.h"

class Asura_Chunk_Stream;

// guess: Axon_BehaviourParams_BTD_Base: out-of-line functions in Axon_BehaviourParams_BTD_Base.cpp (4)
// pdbx: 0x49BA, 32 bytes, vtable 0x01A206C0
class Axon_BehaviourParams_BTD_Base : public Axon_BehaviourParams_BT_Base {
public:
    typedef Axon_BehaviourParams_BT_Base PARENT;
    Axon_BehaviourParams_BTD_Base(const unsigned int uParamsType, const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
