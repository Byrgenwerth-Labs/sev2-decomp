#include "Axon_BehaviourParams_BTC_False.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"























// match: 0x01865EC0
Axon_BehaviourParams_BTC_False::Axon_BehaviourParams_BTC_False(const unsigned int uBehaviourType) : PARENT(AXON_BP_TYPE_BTC_FALSE, uBehaviourType)
{
}
// match: 0x01866080
bool Axon_BehaviourParams_BTC_False::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTC_FALSE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01866100
void Axon_BehaviourParams_BTC_False::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTC_False::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x01866230
void Axon_BehaviourParams_BTC_False::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
