#include "Sniper2_BehaviourParams_BTA_LeaveSniperPoint.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Animation/Asura_Hierarchy.h"





















// match: 0x014AF3E0
Sniper2_BehaviourParams_BTA_LeaveSniperPoint::Sniper2_BehaviourParams_BTA_LeaveSniperPoint(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTA_LEAVESNIPERPOINT, uBehaviourType)
{
}
// match: 0x014AF5A0
bool Sniper2_BehaviourParams_BTA_LeaveSniperPoint::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_LEAVESNIPERPOINT) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014AF620
void Sniper2_BehaviourParams_BTA_LeaveSniperPoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_LeaveSniperPoint::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x014AF750
void Sniper2_BehaviourParams_BTA_LeaveSniperPoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
