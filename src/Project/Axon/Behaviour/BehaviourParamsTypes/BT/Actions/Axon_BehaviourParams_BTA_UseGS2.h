#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// vtable: 0x01A1E36C
class Axon_BehaviourParams_BTA_UseGS2 : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_UseGS2(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;























    // match: 0x018616F0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x01861740
    static const char *GetTypeNameStatic() { return "Use GS2"; }
    /* 0x0020 */ Axon_MetaValue m_xGS2Node;
    /* 0x0040 */ bool m_bCreateInline;
    /* 0x0041 */ bool m_bTeleportToNode;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 5;
};
