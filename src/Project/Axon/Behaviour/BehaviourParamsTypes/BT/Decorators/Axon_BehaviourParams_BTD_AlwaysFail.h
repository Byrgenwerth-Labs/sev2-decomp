#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x01A20444
class Axon_BehaviourParams_BTD_AlwaysFail : public Axon_BehaviourParams_BTD_Base {
public:
    typedef Axon_BehaviourParams_BTD_Base PARENT;
    Axon_BehaviourParams_BTD_AlwaysFail(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
























    // match: 0x0186B330
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0186B380
    static const char *GetTypeNameStatic() { return "Always Fail"; }
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
