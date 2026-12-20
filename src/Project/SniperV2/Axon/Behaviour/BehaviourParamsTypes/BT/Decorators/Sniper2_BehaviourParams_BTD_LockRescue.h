#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x019D3B80
class Sniper2_BehaviourParams_BTD_LockRescue : public Axon_BehaviourParams_BTD_Base {
public:
    typedef Axon_BehaviourParams_BTD_Base PARENT;
    Sniper2_BehaviourParams_BTD_LockRescue(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
public:

























    // match: 0x014B7850
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B78A0
    static const char *GetTypeNameStatic() { return "Lock Rescue"; }
};
