#include "Sniper2_BehaviourParams_BTA_SetKnowledgeState.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Enum_Wrapper.h"
#include "Knowledge/Sniper2_Knowledge.h"












































// match: 0x014B31E0
Sniper2_BehaviourParams_BTA_SetKnowledgeState::Sniper2_BehaviourParams_BTA_SetKnowledgeState(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTA_SETKNOWLEDGESTATE, uBehaviourType)
    , m_xKnowledgeID(Asura_Any_Type(0), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xKnowledgeState(Asura_Enum_Wrapper(Sniper2_Knowledge::STATE_INFO_NOT_SET, 0x022DF815))
{
}




// match: 0x014B3430
bool Sniper2_BehaviourParams_BTA_SetKnowledgeState::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_SETKNOWLEDGESTATE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B34B0
void Sniper2_BehaviourParams_BTA_SetKnowledgeState::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<uMIN_CHUNK_VERSION_SUPPORTED> xReadHelper(xStream);

    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION))
    {
        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_SetKnowledgeState::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read(0, m_xKnowledgeID);
    xReadHelper.Read(0, m_xKnowledgeState);
}
// match: 0x014B3620
void Sniper2_BehaviourParams_BTA_SetKnowledgeState::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_xKnowledgeID;
    xStream << m_xKnowledgeState;
}
