#include "Behaviour/BehaviourParamsTypes/BT/Managers/Axon_BehaviourParams_BTM_Parallel.h"

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"






























// match: 0x01871720
Axon_BehaviourParams_BTM_Parallel::Axon_BehaviourParams_BTM_Parallel(const unsigned int uBehaviourType) : PARENT(AXON_BP_TYPE_BTM_PARALLEL, uBehaviourType)
{

    m_iExecutionPolicy = 0;
}
// match: 0x018718F0
bool Axon_BehaviourParams_BTM_Parallel::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTM_PARALLEL) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01871970
void Axon_BehaviourParams_BTM_Parallel::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTM_Parallel::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == uCURRENT_CHUNK_VERSION)
    { // RULE-EXCEPTION: R17, compiled-out block of the current version: the $LN labels count it, the lines 60..62 leave its gap and the CRC is exact only with it
    }
}
// match: 0x01871AA0
void Axon_BehaviourParams_BTM_Parallel::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
