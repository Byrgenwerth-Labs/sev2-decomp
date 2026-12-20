#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x01A1CFF0
class Axon_BehaviourParams_BTA_Dbg_OutputToLog : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_Dbg_OutputToLog(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;


























    // match: 0x0185B6E0
    virtual bool IsDebugOnlyNode() const { return true; }

    // match: 0x0185B720
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0185B770
    static const char *GetTypeNameStatic() { return "Dbg - Output To Log"; }
    /* 0x0020 */ Asura_String m_xString;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
