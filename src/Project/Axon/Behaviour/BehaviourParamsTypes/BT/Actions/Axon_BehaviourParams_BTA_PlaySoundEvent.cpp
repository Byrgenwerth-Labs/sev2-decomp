#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_PlaySoundEvent.h"

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"

























// match: 0x0185F4F0
Axon_BehaviourParams_BTA_PlaySoundEvent::Axon_BehaviourParams_BTA_PlaySoundEvent(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTA_PLAY_SOUND_EVENT, uBehaviourType)
    , m_xSoundEventHashID(Asura_Hash_ID_Wrapper(0, ASURA_HASH_RT_SOUNDEVENT), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
{
}



// match: 0x0185F710
bool Axon_BehaviourParams_BTA_PlaySoundEvent::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTA_PLAY_SOUND_EVENT) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x0185F790
void Axon_BehaviourParams_BTA_PlaySoundEvent::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_PlaySoundEvent::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0) {
        m_xSoundEventHashID.ReadFromChunkStream(xStream);
        xStream >> m_bWaitForCompletion;
    }
}

// match: 0x0185F8F0
void Axon_BehaviourParams_BTA_PlaySoundEvent::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    m_xSoundEventHashID.WriteToChunkStream(xStream);
    xStream << m_bWaitForCompletion;
}
