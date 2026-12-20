#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x019D30B8
class Sniper2_BehaviourParams_BTA_CarTurret : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Sniper2_BehaviourParams_BTA_CarTurret(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x014B4660
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B46B0
    static const char *GetTypeNameStatic() { return "Car Turret"; }
    /* 0x0020 */ bool m_bOnlyFireOnMessage;
    /* 0x0021 */ bool m_bAimContinuously;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
