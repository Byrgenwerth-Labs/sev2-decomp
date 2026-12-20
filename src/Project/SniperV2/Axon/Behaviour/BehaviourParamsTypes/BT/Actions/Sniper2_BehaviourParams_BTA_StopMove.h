#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"

class Asura_Chunk_Stream;

// pdbx: 0x16C16, 36 bytes, vtable 0x019D2E20
class Sniper2_BehaviourParams_BTA_StopMove : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Sniper2_BehaviourParams_BTA_StopMove(const unsigned int uBehaviourType);
    virtual ~Sniper2_BehaviourParams_BTA_StopMove();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x014B37D0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B3820
    static const char *GetTypeNameStatic() { return "Stop Move"; }
    /* 0x0020 */ unsigned int m_uMoveID;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
