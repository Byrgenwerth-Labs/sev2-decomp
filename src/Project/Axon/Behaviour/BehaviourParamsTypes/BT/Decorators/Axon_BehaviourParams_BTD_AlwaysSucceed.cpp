#include "Axon_BehaviourParams_BTD_AlwaysSucceed.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"























// match: 0x0186B6A0
Axon_BehaviourParams_BTD_AlwaysSucceed::Axon_BehaviourParams_BTD_AlwaysSucceed(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTD_ALWAYS_SUCCEED, uBehaviourType)
{
}
// match: 0x0186B860
bool Axon_BehaviourParams_BTD_AlwaysSucceed::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTD_ALWAYS_SUCCEED) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x0186B8E0
// stop: CRC relocation CRC 0x72CF63BE vs 0x1F43F363 (data CRC and all bytes/referents match; ucIgnore scope 5 vs 6)
void Axon_BehaviourParams_BTD_AlwaysSucceed::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTD_AlwaysSucceed::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}




// match: 0x0186BA10
void Axon_BehaviourParams_BTD_AlwaysSucceed::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
