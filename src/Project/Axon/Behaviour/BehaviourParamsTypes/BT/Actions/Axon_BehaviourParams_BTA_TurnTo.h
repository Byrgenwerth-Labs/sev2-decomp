#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// vtable: 0x01A1E110
class Axon_BehaviourParams_BTA_TurnTo : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_TurnTo(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;


























    // match: 0x01860AB0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x01823820
    static const char *GetTypeNameStatic() { return "Turn To"; }
    /* 0x0020 */ Axon_MetaValue m_xTurnTo;
    /* 0x0040 */ unsigned int m_uMarkerHashID;
    /* 0x0044 */ Axon_MetaValue m_xTolerance;
    /* 0x0064 */ bool m_bExitOnAlignment;
    /* 0x0065 */ bool m_bFlattenToLocalSpace;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 6;
};
