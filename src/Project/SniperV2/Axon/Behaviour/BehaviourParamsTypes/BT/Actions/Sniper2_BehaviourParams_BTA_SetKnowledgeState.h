#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"
#include "Core/Asura_Any_Type.h"

class Asura_Chunk_Stream;

// pdbx: 0x16C2A, 68 bytes, vtable 0x019D2CC4
class Sniper2_BehaviourParams_BTA_SetKnowledgeState : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Sniper2_BehaviourParams_BTA_SetKnowledgeState(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual const char *GetTypeName() const;
    static const char *GetTypeNameStatic();
    /* 0x0020 */ Axon_MetaValue m_xKnowledgeID;
    /* 0x0040 */ Asura_Any_Type m_xKnowledgeState;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
    static const unsigned int uMIN_CHUNK_VERSION_SUPPORTED;
};
