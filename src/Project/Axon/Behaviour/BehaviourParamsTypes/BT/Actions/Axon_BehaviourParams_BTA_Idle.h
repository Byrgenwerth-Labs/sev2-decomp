#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x01A1D3C4
class Axon_BehaviourParams_BTA_Idle : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_Idle(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;


























    // match: 0x0185C5D0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0185C620
    static const char *GetTypeNameStatic() { return "Idle"; }
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
