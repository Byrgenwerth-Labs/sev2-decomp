#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_HasThreat.h"

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"























// match: 0x018662A0
Axon_BehaviourParams_BTC_HasThreat::Axon_BehaviourParams_BTC_HasThreat(const unsigned int uBehaviourType) : PARENT(AXON_BP_TYPE_BTC_HAS_THREAT, uBehaviourType)
{
}
// match: 0x01866460
bool Axon_BehaviourParams_BTC_HasThreat::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTC_HAS_THREAT) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x018664E0
void Axon_BehaviourParams_BTC_HasThreat::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTC_HasThreat::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == uCURRENT_CHUNK_VERSION)
    { // RULE-EXCEPTION: R17, compiled-out block of the current version: the $LN labels count it, the lines 51..53 leave its gap and the CRC is exact only with it
    }
}
// match: 0x01866610
void Axon_BehaviourParams_BTC_HasThreat::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
