#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// vtable: 0x01A1E494
class Axon_BehaviourParams_BTA_UseGuardZone : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_UseGuardZone(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    /* 0x0020 */ Axon_MetaValue m_xGuardZone;


























    // match: 0x01861D70
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x01861DC0
    static const char *GetTypeNameStatic() { return "Use Guard Zone"; }
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
