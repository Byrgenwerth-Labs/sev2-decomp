#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_PickupIncapacitatedAI.h"

#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"






























// match: 0x014AFF80
Sniper2_BehaviourParams_BTA_PickupIncapacitatedAI::Sniper2_BehaviourParams_BTA_PickupIncapacitatedAI(const unsigned int uBehaviourType) : PARENT(SNIPER2_BP_TYPE_BTA_PICKUPINCAPACITATEDAI, uBehaviourType)
{
}

// match: 0x014B0140
bool Sniper2_BehaviourParams_BTA_PickupIncapacitatedAI::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_PICKUPINCAPACITATEDAI) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B01C0
void Sniper2_BehaviourParams_BTA_PickupIncapacitatedAI::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_PickupIncapacitatedAI::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x014B02F0
void Sniper2_BehaviourParams_BTA_PickupIncapacitatedAI::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
