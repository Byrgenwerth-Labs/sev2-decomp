#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x01A20A40
class Axon_BehaviourParams_BTD_Dbg_OutputToActor : public Axon_BehaviourParams_BTD_Base {
public:
    enum Event {
        EVENT_ONENTRY = 0,
        EVENT_ONEXIT = 1,
        EVENT_ONSUCCESS = 2,
        EVENT_ONFAILURE = 3,
        EVENT_NUMEVENTS = 4,
    };
    typedef Axon_BehaviourParams_BTD_Base PARENT;
    Axon_BehaviourParams_BTD_Dbg_OutputToActor(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x0186C990
    virtual bool IsDebugOnlyNode() const { return true; }
    // match: 0x0186C9D0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0186CA20
    static const char *GetTypeNameStatic() { return "Dbg - Output To Actor"; }
    /* 0x0020 */ Asura_String m_axOutputStrings[4];
    /* 0x0050 */ float m_afDurations[4];
    /* 0x0060 */ float m_afRanges[4];
    static const char *s_aszEventStrings[4];
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
