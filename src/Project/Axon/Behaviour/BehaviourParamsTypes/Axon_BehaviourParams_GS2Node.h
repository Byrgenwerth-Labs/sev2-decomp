#pragma once

#include "Behaviour/Axon_BehaviourParams.h"

class Asura_Chunk_Stream;
class Asura_Message;






























// vtable: 0x01A1C5C4
// pdbx: 0x7FDB, 52 bytes, vtable 0x01A1C5C4
class Axon_BehaviourParams_GS2Node : public Axon_BehaviourParams {
public:
    typedef Axon_BehaviourParams PARENT;
    Axon_BehaviourParams_GS2Node(const Axon_BehaviourParams_GS2Node &xNodeParams);
    Axon_BehaviourParams_GS2Node(const unsigned int uBehaviourType);
    Axon_BehaviourParams_GS2Node(const unsigned int uParamsType, const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;

    // match: 0x018579D0
    // Axon_BehaviourParams_GS2Node::GetTypeName
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x01857A20
    // Axon_BehaviourParams_GS2Node::GetTypeNameStatic
    static const char *GetTypeNameStatic() { return "GS2 Node"; }
    /* 0x0020 */ bool m_bStopHere;
    /* 0x0024 */ unsigned int m_uAnimSet;
    /* 0x0028 */ int m_iExitCondition;
    /* 0x002C */ float m_fMinExitWaitTime;
    /* 0x0030 */ float m_fMaxExitWaitTime;
    static const char *s_pszExitConditionStrings[4];
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool HandleMessage(const Asura_Message *pxMessage);
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
