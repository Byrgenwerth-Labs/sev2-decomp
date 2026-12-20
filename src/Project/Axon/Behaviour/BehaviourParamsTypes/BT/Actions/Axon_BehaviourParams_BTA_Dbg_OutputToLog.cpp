#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Dbg_OutputToLog.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"


























// match: 0x0185B660
Axon_BehaviourParams_BTA_Dbg_OutputToLog::Axon_BehaviourParams_BTA_Dbg_OutputToLog(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_DBG_OUTPUT_TO_LOG, uBehaviourType)
{
}
// match: 0x0185B880
bool Axon_BehaviourParams_BTA_Dbg_OutputToLog::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTA_DBG_OUTPUT_TO_LOG) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x0185B900
void Axon_BehaviourParams_BTA_Dbg_OutputToLog::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_Dbg_OutputToLog::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
    if (uVersion == 0) {
        xStream >> m_xString;
    }
}


// match: 0x0185BA50
void Axon_BehaviourParams_BTA_Dbg_OutputToLog::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_xString;
}
