#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"
#include "Core/Asura_Any_Expression.h"

class Asura_Chunk_Stream;

// pdbx: 0x4D86, 288 bytes, vtable 0x01A21198
class Axon_BehaviourParams_BTD_SetVariable : public Axon_BehaviourParams_BTD_Base {
public:
    enum Event {
        EVENT_ONENTRY = 0,
        EVENT_ONEXIT = 1,
        EVENT_ONSUCCESS = 2,
        EVENT_ONFAILURE = 3,
        EVENT_NUMEVENTS = 4,
    };
    struct EventParams {
        /* 0x0000 */ Axon_MetaValue m_xLHS;
        /* 0x0020 */ Axon_MetaValue m_xRHS;
    };
    typedef Axon_BehaviourParams_BTD_Base PARENT;
    Axon_BehaviourParams_BTD_SetVariable(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    // match: 0x0186EEA0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0186EEF0
    static const char *GetTypeNameStatic() { return "Set Variable"; }
    /* 0x0020 */ Axon_BehaviourParams_BTD_SetVariable::EventParams m_axEventParams[4];
    static const char *s_aszEventStrings[4];
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};

// pdbx: 0x4DA9, 64 bytes, vtable 0x01A212CC
class Axon_BehaviourParams_BTD_ExprSetVariable : public Axon_BehaviourParams_BTD_Base {
public:
    enum Event {
        EVENT_ONENTRY = 0,
        EVENT_ONEXIT = 1,
        EVENT_ONSUCCESS = 2,
        EVENT_ONFAILURE = 3,
        EVENT_NUMEVENTS = 4,
    };
    struct EventParams {
        /* 0x0000 */ bool m_bInUse;
        /* 0x0004 */ Asura_Any_Expression m_xExpression;
    };
    typedef Axon_BehaviourParams_BTD_Base PARENT;
    Axon_BehaviourParams_BTD_ExprSetVariable(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    // match: 0x0186F590
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0186F5E0
    static const char *GetTypeNameStatic() { return "Expr. Set Variable"; }
    /* 0x0020 */ Axon_BehaviourParams_BTD_ExprSetVariable::EventParams m_axEventParams[4];
    static const char *s_aszEventStrings[4];
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
