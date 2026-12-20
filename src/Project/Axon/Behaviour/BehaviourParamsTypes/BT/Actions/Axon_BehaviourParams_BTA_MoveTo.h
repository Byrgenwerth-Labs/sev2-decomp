#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// pdbx: 0x7D62, 160 bytes, vtable 0x01A1D86C
class Axon_BehaviourParams_BTA_MoveTo : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_MoveTo(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x0185DC00
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0185DC50
    static const char *GetTypeNameStatic() { return "Move To"; }
    /* 0x0020 */ Axon_MetaValue m_xDestination;
    /* 0x0040 */ Axon_MetaValue m_xDestinationOffsetMin;
    /* 0x0060 */ Axon_MetaValue m_xDestinationOffsetMax;
    /* 0x0080 */ Axon_MetaValue m_xArrivalRange;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 4;
};
