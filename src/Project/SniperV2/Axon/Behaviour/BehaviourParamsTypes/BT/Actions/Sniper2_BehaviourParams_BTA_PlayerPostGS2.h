#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x019D2060
class Sniper2_BehaviourParams_BTA_PlayerPostGS2 : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Sniper2_BehaviourParams_BTA_PlayerPostGS2(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x014B0840
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B0890
    static const char *GetTypeNameStatic() { return "Player Post GS2"; }
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
