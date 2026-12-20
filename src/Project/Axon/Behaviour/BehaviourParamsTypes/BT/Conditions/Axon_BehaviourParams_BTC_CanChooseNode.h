#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"
#include "Collections/Asura_Collection_LinkedList.h"

class Asura_Chunk_Stream;
class Axon_ChooseNode_PickItem;
class Axon_ChooseNode_ScoreItem;

// vtable: 0x01A1EA2C
// pdbx: 0x768E, 204 bytes, vtable 0x01A1EA2C
class Axon_BehaviourParams_BTC_CanChooseNode : public Axon_BehaviourParams_BTC_Base {
public:
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Axon_BehaviourParams_BTC_CanChooseNode(const unsigned int uBehaviourType);
    virtual ~Axon_BehaviourParams_BTC_CanChooseNode();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;




























    // match: 0x01863410
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x01863460
    static const char *GetTypeNameStatic() { return "Can Choose Object"; }
    /* 0x0044 */ Axon_MetaValue m_xCollectionMaxRange;
    /* 0x0064 */ Axon_MetaValue m_xCollectionPosition;
    /* 0x0084 */ Axon_ChooseNode_ScoreItem *m_pxObjectTypeScoreItem;
    typedef Asura_Collection_LinkedList<Axon_ChooseNode_ScoreItem *> ScoreItemCollection;
    /* 0x0088 */ Asura_Collection_LinkedList<Axon_ChooseNode_ScoreItem *> m_xScoreItems;
    /* 0x00A8 */ Axon_ChooseNode_PickItem *m_pxPickItem;
    /* 0x00AC */ Axon_MetaValue m_xNode;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 5;
};
