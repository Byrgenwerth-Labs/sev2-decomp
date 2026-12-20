#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// pdbx: 0x7DC6, 128 bytes, vtable 0x01A1D288
class Axon_BehaviourParams_BTA_FollowActor : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_FollowActor(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual const char *GetTypeName() const;
    static const char *GetTypeNameStatic();
    /* 0x0020 */ Axon_MetaValue m_xObjectToFollow;
    /* 0x0040 */ Axon_MetaValue m_xInnerRadius;
    /* 0x0060 */ Axon_MetaValue m_xOuterRadius;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
