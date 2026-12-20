#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x019D2B64
// pdbx: 0x16C3F, 36 bytes
class Sniper2_BehaviourParams_BTA_SetFidgetOverride : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Sniper2_BehaviourParams_BTA_SetFidgetOverride(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;














    // match: 0x014B2E30
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B2E80
    static const char *GetTypeNameStatic() { return "Set Fidget Override"; }
    /* 0x0020 */ unsigned int m_uFidgetAnimTemplate;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
