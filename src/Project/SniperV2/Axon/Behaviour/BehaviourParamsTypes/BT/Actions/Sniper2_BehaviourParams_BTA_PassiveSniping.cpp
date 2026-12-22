#include "Sniper2_BehaviourParams_BTA_PassiveSniping.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






















// match: 0x014AFBA0
Sniper2_BehaviourParams_BTA_PassiveSniping::Sniper2_BehaviourParams_BTA_PassiveSniping(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTA_PASSIVESNIPING, uBehaviourType)
{
}
// match: 0x014AFD60
bool Sniper2_BehaviourParams_BTA_PassiveSniping::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_PASSIVESNIPING) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014AFDE0
void Sniper2_BehaviourParams_BTA_PassiveSniping::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_PassiveSniping::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x014AFF10
void Sniper2_BehaviourParams_BTA_PassiveSniping::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
