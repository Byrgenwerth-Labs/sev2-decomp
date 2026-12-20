#include "Axon_BehaviourParams_BTD_Dbg_OutputToLog.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01A3B374
const char *Axon_BehaviourParams_BTD_Dbg_OutputToLog::s_aszEventStrings[EVENT_NUMEVENTS] = {
    "On Entry",
    "On Exit",
    "On Success",
    "On Failure"
};




























// match: 0x0186CE80
Axon_BehaviourParams_BTD_Dbg_OutputToLog::Axon_BehaviourParams_BTD_Dbg_OutputToLog(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTD_DBG_OUTPUT_TO_LOG, uBehaviourType)
{
}

// match: 0x0186D0C0
bool Axon_BehaviourParams_BTD_Dbg_OutputToLog::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTD_DBG_OUTPUT_TO_LOG) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x0186D140
void Axon_BehaviourParams_BTD_Dbg_OutputToLog::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTD_Dbg_OutputToLog::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 1) {
        unsigned int uNumEvents;
        xStream >> uNumEvents;

        for (unsigned int u = 0; u < uNumEvents; ++u) {
            xStream >> m_axOutputStrings[u];
        }
    } else if (uVersion == 0) {
        xStream >> m_axOutputStrings[EVENT_ONENTRY];
    }
}

// match: 0x0186D300
void Axon_BehaviourParams_BTD_Dbg_OutputToLog::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);

    xStream << static_cast<unsigned int>(EVENT_NUMEVENTS);
    for (unsigned int u = 0; u < EVENT_NUMEVENTS; ++u) {
        xStream << m_axOutputStrings[u];
    }
}
