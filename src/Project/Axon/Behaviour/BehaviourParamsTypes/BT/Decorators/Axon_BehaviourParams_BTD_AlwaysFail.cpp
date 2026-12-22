#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_AlwaysFail.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"























// match: 0x0186B2C0
Axon_BehaviourParams_BTD_AlwaysFail::Axon_BehaviourParams_BTD_AlwaysFail(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTD_ALWAYS_FAIL, uBehaviourType)
{
}
// match: 0x0186B480
bool Axon_BehaviourParams_BTD_AlwaysFail::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTD_ALWAYS_FAIL) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x0186B500
void Axon_BehaviourParams_BTD_AlwaysFail::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTD_AlwaysFail::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == uCURRENT_CHUNK_VERSION)
    { // RULE-EXCEPTION: R17, compiled-out block of the current version: the $LN labels count it, the lines 51..53 leave its gap and the CRC is exact only with it
    }
}
// match: 0x0186B630
void Axon_BehaviourParams_BTD_AlwaysFail::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}