#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"

class Asura_Chunk_Stream;

// pdbx: 0x16D1D, 32 bytes, vtable 0x019D1AE0
class Sniper2_BehaviourParams_BTA_MountTurret : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Sniper2_BehaviourParams_BTA_MountTurret(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x014AF830
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014AF880
    static const char *GetTypeNameStatic() { return "Mount Turret"; }
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
