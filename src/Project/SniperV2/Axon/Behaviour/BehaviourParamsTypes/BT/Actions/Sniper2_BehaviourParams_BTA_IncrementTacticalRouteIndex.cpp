#include "Sniper2_BehaviourParams_BTA_IncrementTacticalRouteIndex.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
// match: 0x014AF000
Sniper2_BehaviourParams_BTA_IncrementTacticalRouteIndex::Sniper2_BehaviourParams_BTA_IncrementTacticalRouteIndex(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_INCREMNT_TACTICAL_ROUTE_INDEX, uBehaviourType)
{
}

// match: 0x014AF1C0
bool Sniper2_BehaviourParams_BTA_IncrementTacticalRouteIndex::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BEHAVIOUR_TYPE_BTA_INCREMNT_TACTICAL_ROUTE_INDEX) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014AF240
void Sniper2_BehaviourParams_BTA_IncrementTacticalRouteIndex::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_CreateTacticalRoute::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}


// match: 0x014AF370
void Sniper2_BehaviourParams_BTA_IncrementTacticalRouteIndex::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
