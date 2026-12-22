#include "Sniper2_BehaviourParams_BTA_AlertSniping.h"
#include "Animation/Asura_Hierarchy.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Knowledge/Sniper2_Knowledge.h"




















// match: 0x014AC8C0
Sniper2_BehaviourParams_BTA_AlertSniping::Sniper2_BehaviourParams_BTA_AlertSniping(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTA_ALERTSNIPING, uBehaviourType)
{
}
// match: 0x014ACA80
bool Sniper2_BehaviourParams_BTA_AlertSniping::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_ALERTSNIPING) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014ACB00
void Sniper2_BehaviourParams_BTA_AlertSniping::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_AlertSniping::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x014ACC30
void Sniper2_BehaviourParams_BTA_AlertSniping::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
