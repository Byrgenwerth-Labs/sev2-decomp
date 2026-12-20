#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"
#include "Blackboard/Asura_Blackboard_System.h"

class Asura_Chunk_Stream;

// pdbx: 0x2461A, 44 bytes, vtable 0x01A21480
class Axon_BehaviourParams_BTD_Stopwatch : public Axon_BehaviourParams_BTD_Base {
public:
    typedef Axon_BehaviourParams_BTD_Base PARENT;
    Axon_BehaviourParams_BTD_Stopwatch(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    // match: 0x01870060
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x018700B0
    static const char *GetTypeNameStatic() { return "Stopwatch"; }
    /* 0x0020 */ Asura_Blackboard_Var_Ref m_xBlackboardVarRef;
    /* 0x0028 */ bool m_bResetTimeOnEntry;
    /* 0x0029 */ bool m_bResetTimeOnExit;
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 2;
};
