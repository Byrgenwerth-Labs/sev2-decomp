#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// pdbx: 0x57B6, 64 bytes, vtable 0x01A21360
class Axon_BehaviourParams_BTD_Speed : public Axon_BehaviourParams_BTD_Base {
public:
    typedef Axon_BehaviourParams_BTD_Base PARENT;
    Axon_BehaviourParams_BTD_Speed(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    // match: 0x0186FB70
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0186FBC0
    static const char *GetTypeNameStatic() { return "Movement Speed"; }
    /* 0x0020 */ Axon_MetaValue m_xSpeed;
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
