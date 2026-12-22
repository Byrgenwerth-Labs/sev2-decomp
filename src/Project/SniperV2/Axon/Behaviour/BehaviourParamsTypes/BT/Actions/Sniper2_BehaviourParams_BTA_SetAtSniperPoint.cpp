#include "Sniper2_BehaviourParams_BTA_SetAtSniperPoint.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Guid.h"




















// match: 0x014B2950
Sniper2_BehaviourParams_BTA_SetAtSniperPoint::Sniper2_BehaviourParams_BTA_SetAtSniperPoint(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTA_SETATSNIPERPOINT, uBehaviourType)
    , m_xSniperPointGuid(Asura_Guid_Wrapper(ASURA_GUID_UNREGISTERED), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
{
}



// match: 0x014B2B70
bool Sniper2_BehaviourParams_BTA_SetAtSniperPoint::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_SETATSNIPERPOINT) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B2BF0
void Sniper2_BehaviourParams_BTA_SetAtSniperPoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_SetAtSniperPoint::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    m_xSniperPointGuid.ReadFromChunkStream(xStream);
}
// match: 0x014B2D30
void Sniper2_BehaviourParams_BTA_SetAtSniperPoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    m_xSniperPointGuid.WriteToChunkStream(xStream);
}
