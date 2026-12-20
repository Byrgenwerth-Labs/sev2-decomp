#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Managers/Axon_BehaviourParams_BTM_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x01A220C8
class Axon_BehaviourParams_BTM_Sentinel : public Axon_BehaviourParams_BTM_Base {
public:
    typedef Axon_BehaviourParams_BTM_Base PARENT;
    Axon_BehaviourParams_BTM_Sentinel(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;



























    // match: 0x01874CB0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x01874D00
    static const char *GetTypeNameStatic() { return "Sentinel"; }
    /* 0x0024 */ unsigned int m_auChildUniqueID[3];
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
