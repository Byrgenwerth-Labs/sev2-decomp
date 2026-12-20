#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"
#include "Core/Asura_Any_Expression.h"

class Asura_Chunk_Stream;

// pdbx: 0x7621, 136 bytes, vtable 0x01A1EFF8
class Axon_BehaviourParams_BTC_Condition : public Axon_BehaviourParams_BTC_Base {
public:
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Axon_BehaviourParams_BTC_Condition(const unsigned int uBehaviourType);
    virtual ~Axon_BehaviourParams_BTC_Condition();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual const char *GetTypeName() const;
    static const char *GetTypeNameStatic();
    /* 0x0044 */ Axon_MetaValue m_xLHS;
    /* 0x0064 */ int m_iCompareType;
    /* 0x0068 */ Axon_MetaValue m_xRHS;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x7635, 72 bytes, vtable 0x01A1F11C
class Axon_BehaviourParams_BTC_ExprCondition : public Axon_BehaviourParams_BTC_Base {
public:
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Axon_BehaviourParams_BTC_ExprCondition(const unsigned int uBehaviourType);
    virtual ~Axon_BehaviourParams_BTC_ExprCondition();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual const char *GetTypeName() const;
    static const char *GetTypeNameStatic();
    /* 0x0044 */ Asura_Any_Expression m_xExpression;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
