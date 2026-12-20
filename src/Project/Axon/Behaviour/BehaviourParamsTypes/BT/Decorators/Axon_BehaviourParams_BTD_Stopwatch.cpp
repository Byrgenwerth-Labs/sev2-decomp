#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Stopwatch.h"

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"



































// match: 0x0186FFD0
Axon_BehaviourParams_BTD_Stopwatch::Axon_BehaviourParams_BTD_Stopwatch(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTD_STOPWATCH, uBehaviourType)
    , m_bResetTimeOnEntry(true)
    , m_bResetTimeOnExit(false)
{
}
// match: 0x018701B0
bool Axon_BehaviourParams_BTD_Stopwatch::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTD_STOPWATCH) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01870230
void Axon_BehaviourParams_BTD_Stopwatch::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTD_Stopwatch::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 2) {
        xStream >> m_xBlackboardVarRef.m_uBlackboardTemplateHashID;
        xStream >> m_xBlackboardVarRef.m_uBlackboardVarHashID;
        xStream >> m_bResetTimeOnEntry;
        xStream >> m_bResetTimeOnExit;
    } else if (uVersion == 1) {
        xStream >> m_xBlackboardVarRef.m_uBlackboardTemplateHashID;
        xStream >> m_xBlackboardVarRef.m_uBlackboardVarHashID;
        xStream >> m_bResetTimeOnEntry;
    } else if (uVersion == 0) {
        xStream >> m_xBlackboardVarRef.m_uBlackboardTemplateHashID;
        xStream >> m_xBlackboardVarRef.m_uBlackboardVarHashID;
    }
}





// match: 0x01870420
void Axon_BehaviourParams_BTD_Stopwatch::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_xBlackboardVarRef.m_uBlackboardTemplateHashID;
    xStream << m_xBlackboardVarRef.m_uBlackboardVarHashID;
    xStream << m_bResetTimeOnEntry;
    xStream << m_bResetTimeOnExit;
}
