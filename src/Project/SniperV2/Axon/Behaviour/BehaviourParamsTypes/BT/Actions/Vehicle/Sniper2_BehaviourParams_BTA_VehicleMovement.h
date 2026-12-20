#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"

class Asura_Chunk_Stream;

// pdbx: 0x16B9C, 36 bytes, vtable 0x019D3358
class Sniper2_BehaviourParams_BTA_VehicleMovement : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Sniper2_BehaviourParams_BTA_VehicleMovement(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x014B52C0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B5310
    static const char *GetTypeNameStatic() { return "Vehicle Movement"; }
    /* 0x0020 */ bool m_bTurnToMGThreat;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
