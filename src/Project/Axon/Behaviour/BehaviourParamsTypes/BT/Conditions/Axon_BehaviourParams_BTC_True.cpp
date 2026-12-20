#include "Axon_BehaviourParams_BTC_True.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"




















// match: 0x0186A9F0
Axon_BehaviourParams_BTC_True::Axon_BehaviourParams_BTC_True(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTC_TRUE, uBehaviourType)
{
}

// match: 0x0186ABB0
bool Axon_BehaviourParams_BTC_True::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTC_TRUE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x0186AC30
void Axon_BehaviourParams_BTC_True::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTC_True::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}


// match: 0x0186AD60
void Axon_BehaviourParams_BTC_True::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
