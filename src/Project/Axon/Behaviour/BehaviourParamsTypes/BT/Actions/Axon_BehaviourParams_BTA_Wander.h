#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// pdbx: 0x78B7, 76 bytes, vtable 0x01A1E5E4
class Axon_BehaviourParams_BTA_Wander : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_Wander(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x01862290
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x018622E0
    static const char *GetTypeNameStatic() { return "Wander"; }
    /* 0x0020 */ Axon_MetaValue m_xBasePosition;
    /* 0x0040 */ float m_fRadius;
    /* 0x0044 */ float m_fMinWaitTime;
    /* 0x0048 */ float m_fMaxWaitTime;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 3;
};
