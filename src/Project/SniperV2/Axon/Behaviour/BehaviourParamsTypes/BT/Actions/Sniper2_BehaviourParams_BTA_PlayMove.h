#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_PlayMove.h"

class Asura_Chunk_Stream;
class Sniper2_MoveMsgRuntimeData;

// vtable: 0x019D21C0
// pdbx: 0x16CB8, 48 bytes
class Sniper2_BehaviourParams_BTA_PlayMove : public Axon_BehaviourParams_BTA_PlayMove {
public:
    typedef Axon_BehaviourParams_BTA_PlayMove PARENT;
    Sniper2_BehaviourParams_BTA_PlayMove(const unsigned int uBehaviourType);
    virtual ~Sniper2_BehaviourParams_BTA_PlayMove();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;


























    // match: 0x014B0C40
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B0C90
    static const char *GetTypeNameStatic() { return "Play Move"; }
    /* 0x002C */ Sniper2_MoveMsgRuntimeData *m_pxRuntimeData;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
