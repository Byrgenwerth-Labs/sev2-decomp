#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_DropIncapacitatedAI.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






























// match: 0x014ADCE0
Sniper2_BehaviourParams_BTA_DropIncapacitatedAI::Sniper2_BehaviourParams_BTA_DropIncapacitatedAI(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_DROPINCAPACITATEDAI, uBehaviourType)
{
}

// match: 0x014ADEA0
bool Sniper2_BehaviourParams_BTA_DropIncapacitatedAI::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BEHAVIOUR_TYPE_BTA_DROPINCAPACITATEDAI) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x014ADF20
void Sniper2_BehaviourParams_BTA_DropIncapacitatedAI::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_DropIncapacitatedAI::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}


// match: 0x014AE050
void Sniper2_BehaviourParams_BTA_DropIncapacitatedAI::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
