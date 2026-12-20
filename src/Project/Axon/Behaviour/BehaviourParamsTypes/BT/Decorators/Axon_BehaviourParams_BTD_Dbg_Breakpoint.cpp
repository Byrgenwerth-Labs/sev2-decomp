#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Dbg_Breakpoint.h"

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"

// data: 0x01A3B344
const char *Axon_BehaviourParams_BTD_Dbg_Breakpoint::s_aszEventStrings[EVENT_NUMEVENTS] = {
    "On Entry",
    "On Exit",
    "On Success",
    "On Failure"
};



























// match: 0x0186C340
Axon_BehaviourParams_BTD_Dbg_Breakpoint::Axon_BehaviourParams_BTD_Dbg_Breakpoint(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTD_DBG_BREAKPOINT, uBehaviourType)
{
    for (unsigned int u = 0; u < EVENT_NUMEVENTS; ++u) {
        m_abShouldBreak[u] = false;
    }
}

// match: 0x0186C570
bool Axon_BehaviourParams_BTD_Dbg_Breakpoint::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTD_DBG_BREAKPOINT) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x0186C5F0
void Axon_BehaviourParams_BTD_Dbg_Breakpoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTD_Dbg_Breakpoint::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 1) {
        unsigned int uNumEvents;
        xStream >> uNumEvents;
        Asura_ReadFromStream_Array_Wrapper<bool> xShouldBreakArray(uNumEvents, m_abShouldBreak);
        xStream >> xShouldBreakArray;
    } else if (uVersion == 0) {
        unsigned int uNumEvents;
        xStream >> uNumEvents;
    }
}




// match: 0x0186C7D0
void Axon_BehaviourParams_BTD_Dbg_Breakpoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << static_cast<unsigned int>(EVENT_NUMEVENTS);
    Asura_WriteToStream_Array_Wrapper<bool> xShouldBreakArray(EVENT_NUMEVENTS, m_abShouldBreak);
    xStream << xShouldBreakArray;
}
