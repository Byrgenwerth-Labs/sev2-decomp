#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// vtable: 0x019D0FF4
class Sniper2_BehaviourParams_BTA_CreateTacticalRoute : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Sniper2_BehaviourParams_BTA_CreateTacticalRoute(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
































    // match: 0x014AD510
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014AD560
    static const char *GetTypeNameStatic() { return "Create Tactical Route"; }
    /* 0x0020 */ Axon_MetaValue m_xStartPosition;
    /* 0x0040 */ Axon_MetaValue m_xDestinationPosition;
    /* 0x0060 */ int m_eRouteType;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 6;
};
