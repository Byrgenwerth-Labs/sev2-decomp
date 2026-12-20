#include "Axon_BehaviourParams_BTA_Dbg_Breakpoint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"























// match: 0x0185AD10
Axon_BehaviourParams_BTA_Dbg_Breakpoint::Axon_BehaviourParams_BTA_Dbg_Breakpoint(const unsigned int uBehaviourType) : PARENT(AXON_BP_TYPE_BTA_DBG_BREAKPOINT, uBehaviourType)
{
}
// match: 0x0185AF10
bool Axon_BehaviourParams_BTA_Dbg_Breakpoint::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTA_DBG_BREAKPOINT) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x0185AF90
void Axon_BehaviourParams_BTA_Dbg_Breakpoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_Dbg_Breakpoint::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x0185B0C0
void Axon_BehaviourParams_BTA_Dbg_Breakpoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
