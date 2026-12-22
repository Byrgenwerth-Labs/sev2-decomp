#include "Sniper2_BehaviourParams_BTA_GetSquadTargetingData.h"
#include "Animation/Asura_Hierarchy.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Knowledge/Sniper2_Knowledge.h"





















// match: 0x014AEB20
// Sniper2_BehaviourParams_BTA_GetSquadTargetingData::Sniper2_BehaviourParams_BTA_GetSquadTargetingData
Sniper2_BehaviourParams_BTA_GetSquadTargetingData::Sniper2_BehaviourParams_BTA_GetSquadTargetingData(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTA_GETSQUADTARGETINGDATA, uBehaviourType)
{
















}
// match: 0x014AED40
bool Sniper2_BehaviourParams_BTA_GetSquadTargetingData::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_GETSQUADTARGETINGDATA) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014AEDC0
void Sniper2_BehaviourParams_BTA_GetSquadTargetingData::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<uMIN_SUPPORTED_CHUNK_VERSION> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_GetSquadTargetingData::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read(0u, m_xTarget);
    xReadHelper.Read(0u, m_xTargetPosition);
    xReadHelper.Read(0u, m_xRole);
}
// match: 0x014AEF50
void Sniper2_BehaviourParams_BTA_GetSquadTargetingData::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_xTarget;
    xStream << m_xTargetPosition;
    xStream << m_xRole;
}
