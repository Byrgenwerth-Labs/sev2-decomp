#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"

class Asura_Chunk_Stream;

// pdbx: 0x4CD9, 112 bytes, vtable 0x01A20A40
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
    virtual bool IsDebugOnlyNode() const;
    virtual const char *GetTypeName() const;
    static const char *GetTypeNameStatic();
    /* 0x0020 */ Asura_String m_axOutputStrings[4];
    /* 0x0050 */ float m_afDurations[4];
    /* 0x0060 */ float m_afRanges[4];
    static const char *s_aszEventStrings[4];
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
