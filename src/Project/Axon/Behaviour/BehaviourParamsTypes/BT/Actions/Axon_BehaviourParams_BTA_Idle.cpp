#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Idle.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
























// match: 0x0185C560
Axon_BehaviourParams_BTA_Idle::Axon_BehaviourParams_BTA_Idle(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_IDLE, uBehaviourType)
{
}
// match: 0x0185C720
bool Axon_BehaviourParams_BTA_Idle::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTA_IDLE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x0185C7A0
void Axon_BehaviourParams_BTA_Idle::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_Idle::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
    if (uVersion == 1) { // RULE-EXCEPTION: R17, empty version-1 branch emitted in target
    } else if (uVersion == 0) {
        float fDuration;
        xStream >> fDuration;
    }
}






// match: 0x0185C910
void Axon_BehaviourParams_BTA_Idle::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
