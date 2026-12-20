#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Managers/Axon_BehaviourParams_BTM_Base.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Any_Expression.h"

class Asura_Chunk_Stream;

// vtable: 0x01A21F9C
class Axon_BehaviourParams_BTM_Reference : public Axon_BehaviourParams_BTM_Base {
public:
    typedef Axon_BehaviourParams_BTM_Base PARENT;
    Axon_BehaviourParams_BTM_Reference(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
public:






















    // match: 0x01873BB0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x01873C00
    static const char *GetTypeNameStatic() { return "Reference"; }

    struct ExpressionAndTarget {
        // match: 0x01873C40
        ExpressionAndTarget() : m_uTargetBTHash(0) {}
        /* 0x0000 */ Asura_Any_Expression m_xExpression;
        /* 0x0004 */ unsigned int m_uTargetBTHash;
    };

    typedef Asura_Collection_Vector<ExpressionAndTarget> ReferenceCollection;
    /* 0x0024 */ ReferenceCollection m_xReferences;
    /* 0x0034 */ bool m_bUseConditions;
};
