#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"

class Asura_Chunk_Stream;

// pdbx: 0x7E19, 32 bytes, vtable 0x01A1CD5C
class Axon_BehaviourParams_BTA_Dbg_Breakpoint : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_Dbg_Breakpoint(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x0185AD80
    virtual bool IsDebugOnlyNode() const { return true; }
    // match: 0x0185ADC0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0185AE10
    static const char *GetTypeNameStatic() { return "Dbg - Breakpoint"; }
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
