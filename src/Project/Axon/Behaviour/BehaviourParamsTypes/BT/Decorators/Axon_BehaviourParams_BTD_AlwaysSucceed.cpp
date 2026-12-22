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
void Axon_BehaviourParams_BTD_AlwaysSucceed::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTD_AlwaysSucceed::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == uCURRENT_CHUNK_VERSION)
    { // RULE-EXCEPTION: R17, compiled-out block of the current version: the $LN labels count it, the lines 51..53 leave its gap and the CRC is exact only with it
    }
}
// match: 0x0186BA10
void Axon_BehaviourParams_BTD_AlwaysSucceed::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
