#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// pdbx: 0x24E01, 160 bytes, vtable 0x019D2E50
class Sniper2_BehaviourParams_BTA_Strafe : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Sniper2_BehaviourParams_BTA_Strafe(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x014B3CF0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B3D40
    static const char *GetTypeNameStatic() { return "Strafe"; }
    /* 0x0020 */ Axon_MetaValue m_xTargetPosition;
    /* 0x0040 */ Axon_MetaValue m_xMovementDistance;
    /* 0x0060 */ Axon_MetaValue m_xQueryDistance;
    /* 0x0080 */ Axon_MetaValue m_xPreferBackwards;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 2;
};
