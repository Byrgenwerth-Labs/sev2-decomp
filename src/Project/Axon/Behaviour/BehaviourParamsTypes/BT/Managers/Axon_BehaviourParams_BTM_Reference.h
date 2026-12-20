#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Managers/Axon_BehaviourParams_BTM_Base.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Any_Expression.h"

class Asura_Chunk_Stream;

// pdbx: 0x55C3, 56 bytes, vtable 0x01A21F9C
class Axon_BehaviourParams_BTM_Reference : public Axon_BehaviourParams_BTM_Base {
public:
    struct ExpressionAndTarget {
        ExpressionAndTarget();
        /* 0x0000 */ Asura_Any_Expression m_xExpression;
        /* 0x0004 */ unsigned int m_uTargetBTHash;
    };
    typedef Axon_BehaviourParams_BTM_Base PARENT;
    Axon_BehaviourParams_BTM_Reference(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual const char *GetTypeName() const;
    static const char *GetTypeNameStatic();
    typedef Asura_Collection_Vector<Axon_BehaviourParams_BTM_Reference::ExpressionAndTarget> ReferenceCollection;
    /* 0x0024 */ Asura_Collection_Vector<Axon_BehaviourParams_BTM_Reference::ExpressionAndTarget> m_xReferences;
    /* 0x0034 */ bool m_bUseConditions;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
