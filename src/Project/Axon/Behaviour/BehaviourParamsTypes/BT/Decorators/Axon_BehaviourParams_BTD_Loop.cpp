#include "Axon_BehaviourParams_BTD_Loop.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01A20DDC
static const float fDEFAULT_DURATION = -1.0f;





























// match: 0x0186D8D0
Axon_BehaviourParams_BTD_Loop::Axon_BehaviourParams_BTD_Loop(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTD_LOOP, uBehaviourType)
    , m_iLoopMode(0)
    , m_iExitMode(2)
    , m_iNumLoops(-1)
{
    m_fDuration = fDEFAULT_DURATION;
}

// match: 0x0186DAD0
bool Axon_BehaviourParams_BTD_Loop::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTD_LOOP) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x0186DB50
void Axon_BehaviourParams_BTD_Loop::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTD_Loop::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0) {
        xStream >> m_iLoopMode;
        xStream >> m_iExitMode;
        xStream >> m_iNumLoops;
        xStream >> m_fDuration;
    }
}

// match: 0x0186DCD0
void Axon_BehaviourParams_BTD_Loop::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_iLoopMode;
    xStream << m_iExitMode;
    xStream << m_iNumLoops;
    xStream << m_fDuration;
}
