#include "Axon_BehaviourParams_BTA_ChooseNode.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_ChooseNode_PickItems.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_ChooseNode_ScoreItems.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Network/Asura_Guid.h"










































// match: 0x018590B0
Axon_BehaviourParams_BTA_ChooseNode::Axon_BehaviourParams_BTA_ChooseNode(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_CHOOSE_NODE, uBehaviourType)
    , m_xCollectionMaxRange(50.0f, Axon_MetaValue::METATYPE_CONSTANT)
    , m_xCollectionPosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_CONSTANT)
    , m_pxObjectTypeScoreItem(Axon_ChooseNode_ScoreItem::Create(8u))
    , m_pxPickItem(Axon_ChooseNode_PickItem::Create(0u))
    , m_xNode(Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, AsuraEntityClass_Node), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)




{
    ASURA_ASSERT(m_pxObjectTypeScoreItem, "Axon_BehaviourParams_BTA_ChooseNode - we must always have this allocated");
}







// match: 0x01859300
Axon_BehaviourParams_BTA_ChooseNode::~Axon_BehaviourParams_BTA_ChooseNode()
{
    Axon_ChooseNode_ScoreItem::Destroy(m_pxObjectTypeScoreItem);
    for (ScoreItemCollection::Iterator xIter = m_xScoreItems.BeginIteration(); xIter.IsIterating(); xIter.Next()) {
        Axon_ChooseNode_ScoreItem::Destroy(xIter.GetData());
    }
    Axon_ChooseNode_PickItem::Destroy(m_pxPickItem);
}





// match: 0x01859450
bool Axon_BehaviourParams_BTA_ChooseNode::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTA_CHOOSE_NODE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x018594D0
void Axon_BehaviourParams_BTA_ChooseNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);

    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {
        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_ChooseNode::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    } else if (m_pxObjectTypeScoreItem == NULL || m_pxPickItem == NULL) {


        ASURA_ASSERT(false, "Axon_BehaviourParams_BTA_ChooseNode::ReadFromChunkStream - we must always the object and pick item allocated");
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    bool bWroteOk;
    xReadHelper.Read(2u, bWroteOk, true);
    if (!bWroteOk) {

        ASURA_ASSERT(false, "Axon_BehaviourParams_BTA_ChooseNode::ReadFromChunkStream - bad chunk data");
        return;
    }

    m_xCollectionMaxRange.ForceValue(Asura_Any_Type(5000.0f));
    m_xCollectionMaxRange.ForceMetaType(Axon_MetaValue::METATYPE_CONSTANT);
    m_xCollectionPosition.ForceValue(Asura_Maths::ZeroVector3);
    m_xCollectionPosition.ForceMetaType(Axon_MetaValue::METATYPE_CONSTANT);

    xReadHelper.Read(2u, m_xCollectionMaxRange);
    xReadHelper.Read(2u, m_xCollectionPosition);
    xReadHelper.Read(2u, *m_pxObjectTypeScoreItem);

    unsigned int uNumScoreItems;
    xReadHelper.Read(1u, uNumScoreItems, 0u);
    for (unsigned int u = 0u; u < uNumScoreItems; ++u) {
        unsigned int uScoreItemType;
        xReadHelper.Read(1u, uScoreItemType);
        Axon_ChooseNode_ScoreItem *pxScoreItem = Axon_ChooseNode_ScoreItem::Create(uScoreItemType);
        if (pxScoreItem != NULL) {
            xReadHelper.Read(1u, *pxScoreItem);
            m_xScoreItems.PushBack(pxScoreItem);
        } else {







            ASURA_ASSERT(false, "Axon_BehaviourParams_BTA_ChooseNode::ReadFromChunkStream - could not create score item");
            return;
        }
    }

    unsigned int uPickItemType = m_pxPickItem->GetType();
    xReadHelper.Read(5u, uPickItemType);
    if (uPickItemType != m_pxPickItem->GetType()) {
        Axon_ChooseNode_PickItem::Destroy(m_pxPickItem);
        m_pxPickItem = Axon_ChooseNode_PickItem::Create(uPickItemType);
        if (m_pxPickItem == NULL) {


            ASURA_ASSERT(false, "Axon_BehaviourParams_BTA_ChooseNode::ReadFromChunkStream - could not create pick item");
            return;
        }
    }
    xReadHelper.Read(5u, *m_pxPickItem);

    int iNodeType;
    xReadHelper.ReadOld(0u, 1u, iNodeType);
    Asura_Blackboard_Var_Ref xBlackboardVarNode(0u, 0u);
    xReadHelper.ReadOld(0u, 3u, xBlackboardVarNode.m_uBlackboardTemplateHashID);
    xReadHelper.ReadOld(0u, 3u, xBlackboardVarNode.m_uBlackboardVarHashID);
    m_xNode.ForceMetaType(Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF);
    m_xNode.ForceValue(Asura_Any_Type(xBlackboardVarNode));
    xReadHelper.Read(3u, m_xNode);
    xReadHelper.SkipOld(4u, 5u, 1u);
}



// match: 0x01859BD0
void Axon_BehaviourParams_BTA_ChooseNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);

    if (m_pxObjectTypeScoreItem == NULL || m_pxPickItem == NULL) {
        xStream << false;
        return;
    } else {
        xStream << true;
    }

    m_xCollectionMaxRange.WriteToChunkStream(xStream);
    m_xCollectionPosition.WriteToChunkStream(xStream);
    m_pxObjectTypeScoreItem->WriteToChunkStream(xStream);

    xStream << m_xScoreItems.GetSize();
    for (ScoreItemCollection::ConstIterator xIter = m_xScoreItems.BeginIteration(); xIter.IsIterating(); xIter.Next()) {
        xStream << xIter.GetData()->GetType();
        xIter.GetData()->WriteToChunkStream(xStream);
    }

    xStream << m_pxPickItem->GetType();
    m_pxPickItem->WriteToChunkStream(xStream);
    xStream << m_xNode;
}
