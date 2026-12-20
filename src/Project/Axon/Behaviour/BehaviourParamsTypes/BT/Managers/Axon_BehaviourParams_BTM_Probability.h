#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Managers/Axon_BehaviourParams_BTM_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"
#include "Collections/Asura_Collection_HashTable.h"

class Asura_Chunk_Stream;

// vtable: 0x01A21E08
class Axon_BehaviourParams_BTM_Probability : public Axon_BehaviourParams_BTM_Base {
public:
    typedef Axon_BehaviourParams_BTM_Base PARENT;
    Axon_BehaviourParams_BTM_Probability(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    // match: 0x018720D0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x01872120
    static const char *GetTypeNameStatic() { return "Probability"; }
    typedef Asura_Collection_HashTable<unsigned int, Axon_MetaValue, Asura_Default_Hash<unsigned int> > ChildWeightCollection;
    /* 0x0024 */ ChildWeightCollection m_xChildWeights;
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
