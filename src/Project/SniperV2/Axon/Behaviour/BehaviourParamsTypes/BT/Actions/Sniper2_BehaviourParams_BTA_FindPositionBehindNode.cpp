#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_FindPositionBehindNode.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"


























// match: 0x014AE0C0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Sniper2_BehaviourParams_BTA_FindPositionBehindNode::Sniper2_BehaviourParams_BTA_FindPositionBehindNode(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTA_FINDPOSITIONBEHINDNODE, uBehaviourType), m_xNodeGuid(Asura_Guid_Wrapper(999u), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_xDistance(1.0f, Axon_MetaValue::METATYPE_CONSTANT)
{





}
// match: 0x014AE350
bool Sniper2_BehaviourParams_BTA_FindPositionBehindNode::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_FINDPOSITIONBEHINDNODE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014AE3D0
void Sniper2_BehaviourParams_BTA_FindPositionBehindNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_FindPositionBehindNode::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    m_xNodeGuid.ReadFromChunkStream(xStream);
    m_xDistance.ReadFromChunkStream(xStream);

    xStream >> m_xBlackboardVarPos.m_uBlackboardTemplateHashID;
    xStream >> m_xBlackboardVarPos.m_uBlackboardVarHashID;
}
// match: 0x014AE550
void Sniper2_BehaviourParams_BTA_FindPositionBehindNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    m_xNodeGuid.WriteToChunkStream(xStream);
    m_xDistance.WriteToChunkStream(xStream);

    xStream << m_xBlackboardVarPos.m_uBlackboardTemplateHashID;
    xStream << m_xBlackboardVarPos.m_uBlackboardVarHashID;
}
