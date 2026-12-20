#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x019D327C
class Sniper2_BehaviourParams_BTA_TankTurret : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Sniper2_BehaviourParams_BTA_TankTurret(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;





























    // match: 0x014B4E80
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B4ED0
    static const char *GetTypeNameStatic() { return "Tank Turret"; }
    /* 0x0020 */ bool m_bOnlyFireOnMessage;
    /* 0x0021 */ bool m_bAimContinuously;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
