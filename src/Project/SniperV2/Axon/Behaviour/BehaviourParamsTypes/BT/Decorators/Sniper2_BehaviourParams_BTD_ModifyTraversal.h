#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// pdbx: 0x23E1D, 128 bytes, vtable 0x019D3CCC
class Sniper2_BehaviourParams_BTD_ModifyTraversal : public Axon_BehaviourParams_BTD_Base {
public:
    typedef Axon_BehaviourParams_BTD_Base PARENT;
    Sniper2_BehaviourParams_BTD_ModifyTraversal(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    // match: 0x014B7D00
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B7D50
    static const char *GetTypeNameStatic() { return "Modify Traversal"; }
    /* 0x0020 */ Axon_MetaValue m_xShouldPlayTurnAnims;
    /* 0x0040 */ Axon_MetaValue m_xShouldSlowDown;
    /* 0x0060 */ Axon_MetaValue m_xShouldOrientToDestination;
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
