#include "Axon_BehaviourParams_BTA_Dbg_OutputToActor.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





























// match: 0x0185B130
Axon_BehaviourParams_BTA_Dbg_OutputToActor::Axon_BehaviourParams_BTA_Dbg_OutputToActor(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_DBG_OUTPUT_TO_ACTOR, uBehaviourType), m_fDuration(0.0f), m_fRange(100.0f)
{
}
// match: 0x0185B370
bool Axon_BehaviourParams_BTA_Dbg_OutputToActor::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTA_DBG_OUTPUT_TO_ACTOR) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x0185B3F0
void Axon_BehaviourParams_BTA_Dbg_OutputToActor::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_Dbg_OutputToActor::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 2) {
        xStream >> m_fDuration;
        xStream >> m_fRange;
        xStream >> m_xString;
    } else if (uVersion == 1) {
        xStream >> m_fRange;
        xStream >> m_xString;
    } else if (uVersion == 0) {
        xStream >> m_xString;
    }
}





// match: 0x0185B5B0
void Axon_BehaviourParams_BTA_Dbg_OutputToActor::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_fDuration;
    xStream << m_fRange;
    xStream << m_xString;
}
