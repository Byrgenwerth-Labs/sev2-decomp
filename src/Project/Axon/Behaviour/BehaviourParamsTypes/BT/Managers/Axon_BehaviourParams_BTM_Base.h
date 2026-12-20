#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Axon_BehaviourParams_BT_Base.h"

class Asura_Chunk_Stream;

// guess: Axon_BehaviourParams_BTM_Base: out-of-line functions in Axon_BehaviourParams_BTM_Base.cpp (4)
// pdbx: 0x55AD, 36 bytes, vtable 0x01A21804
class Axon_BehaviourParams_BTM_Base : public Axon_BehaviourParams_BT_Base {
public:
    typedef Axon_BehaviourParams_BT_Base PARENT;
    Axon_BehaviourParams_BTM_Base(const unsigned int uParamsType, const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    /* 0x0020 */ int m_iExecutionPolicy;
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
