#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x01A1CE9C
class Axon_BehaviourParams_BTA_Dbg_OutputToActor : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_Dbg_OutputToActor(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x0185B1D0
    virtual bool IsDebugOnlyNode() const { return true; }
    // match: 0x0185B210
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0185B260
    static const char *GetTypeNameStatic() { return "Dbg - Output To Actor"; }
    /* 0x0020 */ float m_fDuration;
    /* 0x0024 */ float m_fRange;
    /* 0x0028 */ Asura_String m_xString;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 2;
};
