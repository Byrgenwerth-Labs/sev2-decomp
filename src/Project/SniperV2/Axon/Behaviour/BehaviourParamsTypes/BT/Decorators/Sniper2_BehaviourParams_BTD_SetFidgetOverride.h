#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x019D3E0C
class Sniper2_BehaviourParams_BTD_SetFidgetOverride : public Axon_BehaviourParams_BTD_Base {
public:
    enum Event {
        EVENT_ONENTRY = 0,
        EVENT_ONEXIT = 1,
        EVENT_ONSUCCESS = 2,
        EVENT_ONFAILURE = 3,
        EVENT_NUMEVENTS = 4,
    };
    typedef Axon_BehaviourParams_BTD_Base PARENT;
    Sniper2_BehaviourParams_BTD_SetFidgetOverride(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    static const char *s_aszEventStrings[4];
    /* 0x0020 */ bool m_abRespondToEvent[4];
    /* 0x0024 */ unsigned int m_auFidgetTemplates[4];
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0u;
public:
    // match: 0x014B81F0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B8240
    static const char *GetTypeNameStatic() { return "Set Fidget Override"; }
};
