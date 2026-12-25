#include "Axon_BehaviourParams_BTM_Continuous.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Base.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_LogFile.h"

// data: 0x01A2191C
static const float fDEFAULT_UPDATE_PERIOD = 0.25f;





























// match: 0x018712C0
Axon_BehaviourParams_BTM_Continuous::Axon_BehaviourParams_BTM_Continuous(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTM_CONTINUOUS, uBehaviourType)
{
    m_fUpdatePeriod = fDEFAULT_UPDATE_PERIOD;
    m_iExecutionPolicy = Axon_Behaviour_BTM_Base::EXECUTE_CONTINUOUSLY;
}
// match: 0x018714A0
bool Axon_BehaviourParams_BTM_Continuous::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTM_CONTINUOUS) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01871520
void Axon_BehaviourParams_BTM_Continuous::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTM_Continuous::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (m_iExecutionPolicy != Axon_Behaviour_BTM_Base::EXECUTE_CONTINUOUSLY) {
        m_iExecutionPolicy = Axon_Behaviour_BTM_Base::EXECUTE_CONTINUOUSLY;
        ASURA_OUTPUT_TO_DEBUGGER("Changed Continuous manager '%s' to use EXECUTE_CONTINUOUSLY execution scheme.\n", GetName());
    }

    if (uVersion == 0) {
        xStream >> m_fUpdatePeriod;
    }
}



// match: 0x018716A0
void Axon_BehaviourParams_BTM_Continuous::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_fUpdatePeriod;
}
