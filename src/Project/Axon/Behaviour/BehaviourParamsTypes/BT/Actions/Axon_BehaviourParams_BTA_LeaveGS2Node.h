#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// vtable: 0x01A1D4D8
class Axon_BehaviourParams_BTA_LeaveGS2Node : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_LeaveGS2Node(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    /* 0x0020 */ Axon_MetaValue m_xLinkGuid;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
public:



















    // match: 0x0185CA40
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0185CA90
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
    static const char *GetTypeNameStatic() { return "GS2 Leave Node"; }
};
