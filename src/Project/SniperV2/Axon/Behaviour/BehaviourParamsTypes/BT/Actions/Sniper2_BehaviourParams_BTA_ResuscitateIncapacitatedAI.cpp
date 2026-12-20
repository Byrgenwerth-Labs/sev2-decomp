#include "Sniper2_BehaviourParams_BTA_ResuscitateIncapacitatedAI.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






























// match: 0x014B1AA0
Sniper2_BehaviourParams_BTA_ResuscitateIncapacitatedAI::Sniper2_BehaviourParams_BTA_ResuscitateIncapacitatedAI(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTA_RESUSCITATEINCAPACITATEDAI, uBehaviourType)
{
}

// match: 0x014B1C60
bool Sniper2_BehaviourParams_BTA_ResuscitateIncapacitatedAI::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_RESUSCITATEINCAPACITATEDAI) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x014B1CE0
void Sniper2_BehaviourParams_BTA_ResuscitateIncapacitatedAI::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_ResuscitateIncapacitatedAI::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x014B1E10
void Sniper2_BehaviourParams_BTA_ResuscitateIncapacitatedAI::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
