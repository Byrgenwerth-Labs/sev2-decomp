#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"
#include "Collections/Asura_Collection_LinkedList.h"

class Asura_Chunk_Stream;
class Axon_ChooseNode_PickItem;
class Axon_ChooseNode_ScoreItem;

// pdbx: 0x7E2D, 168 bytes, vtable 0x01A1CB18
class Axon_BehaviourParams_BTA_ChooseNode : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_ChooseNode(const unsigned int uBehaviourType);
    virtual ~Axon_BehaviourParams_BTA_ChooseNode();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x014AD130
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014AD180
    static const char *GetTypeNameStatic() { return "Choose Object"; }
    /* 0x0020 */ Axon_MetaValue m_xCollectionMaxRange;
    /* 0x0040 */ Axon_MetaValue m_xCollectionPosition;
    /* 0x0060 */ Axon_ChooseNode_ScoreItem *m_pxObjectTypeScoreItem;
    typedef Asura_Collection_LinkedList<Axon_ChooseNode_ScoreItem *> ScoreItemCollection;
    /* 0x0064 */ Asura_Collection_LinkedList<Axon_ChooseNode_ScoreItem *> m_xScoreItems;
    /* 0x0084 */ Axon_ChooseNode_PickItem *m_pxPickItem;
    /* 0x0088 */ Axon_MetaValue m_xNode;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 5;
};
