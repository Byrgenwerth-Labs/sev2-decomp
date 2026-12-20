#include "Sniper2_BehaviourParams_BTC_ShouldUseTacticalNode.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"



















// match: 0x014B6E70
Sniper2_BehaviourParams_BTC_ShouldUseTacticalNode::Sniper2_BehaviourParams_BTC_ShouldUseTacticalNode(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTC_SHOULD_USE_TACTICAL_NODE, uBehaviourType)
{
}



// match: 0x014B7050
bool Sniper2_BehaviourParams_BTC_ShouldUseTacticalNode::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTC_SHOULD_USE_TACTICAL_NODE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}


// match: 0x014B70D0
void Sniper2_BehaviourParams_BTC_ShouldUseTacticalNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    ASURA_ASSERTF(uVersion <= eCURRENT_CHUNK_VERSION, "Sniper2_BehaviourParams_BTC_HasEncounteredEnemy::ReadFromChunkStream\nUnknown chunck version ( %d ) being read in", uVersion);

    PARENT::ReadFromChunkStream(xStream);
    m_xObject.ReadFromChunkStream(xStream);
}




// match: 0x014B7200
void Sniper2_BehaviourParams_BTC_ShouldUseTacticalNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << static_cast<unsigned int>(eCURRENT_CHUNK_VERSION);
    PARENT::WriteToChunkStream(xStream);
    m_xObject.WriteToChunkStream(xStream);
}
