#include "Axon_BehaviourParams_BTD_Dbg_OutputToActor.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01A3B35C
const char *Axon_BehaviourParams_BTD_Dbg_OutputToActor::s_aszEventStrings[EVENT_NUMEVENTS] = {
    "On Entry",
    "On Exit",
    "On Success",
    "On Failure"
};





























// match: 0x0186C8B0
Axon_BehaviourParams_BTD_Dbg_OutputToActor::Axon_BehaviourParams_BTD_Dbg_OutputToActor(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTD_DBG_OUTPUT_TO_ACTOR, uBehaviourType)
{
    for (unsigned int u = 0; u < EVENT_NUMEVENTS; ++u) {
        m_afDurations[u] = 0.0f;
        m_afRanges[u] = 100.0f;
    }
}

// match: 0x0186CB40
bool Axon_BehaviourParams_BTD_Dbg_OutputToActor::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTD_DBG_OUTPUT_TO_ACTOR) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x0186CBC0
void Axon_BehaviourParams_BTD_Dbg_OutputToActor::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTD_Dbg_OutputToActor::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0) {
        unsigned int uNumEvents;
        xStream >> uNumEvents;

        for (unsigned int u = 0; u < uNumEvents; ++u) {
            xStream >> m_axOutputStrings[u];
            xStream >> m_afDurations[u];
            xStream >> m_afRanges[u];
        }
    }
}

// match: 0x0186CD90
void Axon_BehaviourParams_BTD_Dbg_OutputToActor::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << static_cast<unsigned int>(EVENT_NUMEVENTS);

    for (unsigned int u = 0; u < EVENT_NUMEVENTS; ++u) {
        xStream << m_axOutputStrings[u];
        xStream << m_afDurations[u];
        xStream << m_afRanges[u];
    }
}
