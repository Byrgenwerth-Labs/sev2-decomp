#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x019D1980
class Sniper2_BehaviourParams_BTA_LeaveSniperPoint : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Sniper2_BehaviourParams_BTA_LeaveSniperPoint(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;






























// match: 0x014AF450
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
// match: 0x014AF4A0
    static const char *GetTypeNameStatic() { return "Leave Sniper Point"; }
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
