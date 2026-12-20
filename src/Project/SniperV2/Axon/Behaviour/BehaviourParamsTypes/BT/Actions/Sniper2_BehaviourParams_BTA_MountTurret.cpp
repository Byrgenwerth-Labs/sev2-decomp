#include "Sniper2_BehaviourParams_BTA_MountTurret.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

































// match: 0x014AF7C0
Sniper2_BehaviourParams_BTA_MountTurret::Sniper2_BehaviourParams_BTA_MountTurret(const unsigned int uBehaviourType) : PARENT(SNIPER2_BP_TYPE_BTA_MOUNTTURRET, uBehaviourType)
{
}
// match: 0x014AF980
bool Sniper2_BehaviourParams_BTA_MountTurret::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_MOUNTTURRET) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014AFA00
void Sniper2_BehaviourParams_BTA_MountTurret::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_MountTurret::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x014AFB30
void Sniper2_BehaviourParams_BTA_MountTurret::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
