#include "Sniper2_BehaviourParams_BTA_DismountTurret.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






























// match: 0x014AD900
Sniper2_BehaviourParams_BTA_DismountTurret::Sniper2_BehaviourParams_BTA_DismountTurret(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTA_DISMOUNTTURRET, uBehaviourType)
{
}

// match: 0x014ADAC0
bool Sniper2_BehaviourParams_BTA_DismountTurret::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_DISMOUNTTURRET) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x014ADB40
void Sniper2_BehaviourParams_BTA_DismountTurret::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_DismountTurret::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x014ADC70
void Sniper2_BehaviourParams_BTA_DismountTurret::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
