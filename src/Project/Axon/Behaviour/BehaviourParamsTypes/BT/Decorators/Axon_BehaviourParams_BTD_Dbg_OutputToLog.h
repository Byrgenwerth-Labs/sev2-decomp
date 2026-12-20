#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"

class Asura_Chunk_Stream;

// pdbx: 0x4CEE, 80 bytes, vtable 0x01A20B7C
class Axon_BehaviourParams_BTD_Dbg_OutputToLog : public Axon_BehaviourParams_BTD_Base {
public:
    enum Event {
        EVENT_ONENTRY = 0,
        EVENT_ONEXIT = 1,
        EVENT_ONSUCCESS = 2,
        EVENT_ONFAILURE = 3,
        EVENT_NUMEVENTS = 4,
    };
    typedef Axon_BehaviourParams_BTD_Base PARENT;
    Axon_BehaviourParams_BTD_Dbg_OutputToLog(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
























    // match: 0x0186CF10
    virtual bool IsDebugOnlyNode() const { return true; }

    // match: 0x0186CF50
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0186CFA0
    static const char *GetTypeNameStatic() { return "Dbg - Output To Log"; }
    /* 0x0020 */ Asura_String m_axOutputStrings[4];
    static const char *s_aszEventStrings[4];
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
