#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"
#include "Core/Asura_Any_Expression.h"

class Asura_Chunk_Stream;

// vtable: 0x01A1DDEC
// pdbx: 0x7955, 96 bytes, vtable 0x01A1DDEC
class Axon_BehaviourParams_BTA_SetVariable : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_SetVariable(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;

























    // match: 0x0185FA10
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0185FA60
    static const char *GetTypeNameStatic() { return "Set Variable"; }
    /* 0x0020 */ Axon_MetaValue m_xLHS;
    /* 0x0040 */ Axon_MetaValue m_xRHS;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 3;
};

// vtable: 0x01A1DF28
// pdbx: 0x7969, 36 bytes, vtable 0x01A1DF28
class Axon_BehaviourParams_BTA_ExprSetVariable : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_ExprSetVariable(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;



























    // match: 0x018600F0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x01860140
    static const char *GetTypeNameStatic() { return "Expr. Set Variable"; }
    /* 0x0020 */ Asura_Any_Expression m_xExpression;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
