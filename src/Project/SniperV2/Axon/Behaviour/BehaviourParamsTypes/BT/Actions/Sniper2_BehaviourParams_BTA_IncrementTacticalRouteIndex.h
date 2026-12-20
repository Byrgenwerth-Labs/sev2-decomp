#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x019D186C
class Sniper2_BehaviourParams_BTA_IncrementTacticalRouteIndex : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Sniper2_BehaviourParams_BTA_IncrementTacticalRouteIndex(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x014AF070
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014AF0C0
    static const char *GetTypeNameStatic() { return "Increment Tactical Route Index"; }
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 6;
};
