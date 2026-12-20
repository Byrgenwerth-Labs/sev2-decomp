#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// pdbx: 0x792C, 100 bytes, vtable 0x01A1DFD8
class Axon_BehaviourParams_BTA_TeleportTo : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_TeleportTo(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x01860590
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x018605E0
    static const char *GetTypeNameStatic() { return "Teleport To"; }
    /* 0x0020 */ Axon_MetaValue m_xTeleportToPosition;
    /* 0x0040 */ Axon_MetaValue m_xTeleportToOrientation;
    /* 0x0060 */ bool m_bUseOrientation;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 6;
};
