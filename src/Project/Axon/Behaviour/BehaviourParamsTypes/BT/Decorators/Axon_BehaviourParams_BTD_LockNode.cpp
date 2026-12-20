#include "Axon_BehaviourParams_BTD_LockNode.h"
#include "Blackboard/Asura_Blackboard.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Asura_Entity_System.h"































// match: 0x0186D3B0
Axon_BehaviourParams_BTD_LockNode::Axon_BehaviourParams_BTD_LockNode(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTD_LOCK_NODE, uBehaviourType)
    , m_xNode(Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, AsuraEntityClass_CoverpointNode), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
{
}



// match: 0x0186D5D0
bool Axon_BehaviourParams_BTD_LockNode::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTD_LOCK_NODE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x0186D650
void Axon_BehaviourParams_BTD_LockNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION))
    {
        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTD_LockNode::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    Asura_Blackboard_Var_Ref xBlackboardVarNode(0, 0);
    xReadHelper.ReadOld(0, 1, xBlackboardVarNode.m_uBlackboardTemplateHashID);
    xReadHelper.ReadOld(0, 1, xBlackboardVarNode.m_uBlackboardVarHashID);
    m_xNode.ForceMetaType(Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF);
    m_xNode.ForceValue(Asura_Any_Type(xBlackboardVarNode));

    xReadHelper.Read(1, m_xNode);
}
// match: 0x0186D850
void Axon_BehaviourParams_BTD_LockNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_xNode;
}
