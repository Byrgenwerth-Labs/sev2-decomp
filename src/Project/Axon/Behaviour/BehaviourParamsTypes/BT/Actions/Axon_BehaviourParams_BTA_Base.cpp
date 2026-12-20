#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"






























// match: 0x01858DB0
Axon_BehaviourParams_BTA_Base::Axon_BehaviourParams_BTA_Base(const unsigned int uParamsType, const unsigned int uBehaviourType) : PARENT(uParamsType, uBehaviourType)
{
}
// match: 0x01858E90
void Axon_BehaviourParams_BTA_Base::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_Base::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    } else {
        PARENT::ReadFromChunkStream(xStream);
    }
}



// match: 0x01858FC0
// Axon_BehaviourParams_BTA_Base::WriteToChunkStream
void Axon_BehaviourParams_BTA_Base::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x01859030
// Axon_BehaviourParams_BTA_Base::IsBaseOrDerivativeOf
bool Axon_BehaviourParams_BTA_Base::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTA_BASE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
