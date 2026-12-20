#include "Axon_BehaviourParams_BTD_TimerFilter.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"































// match: 0x01870A90
Axon_BehaviourParams_BTD_TimerFilter::Axon_BehaviourParams_BTD_TimerFilter(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTD_TIMER_FILTER, uBehaviourType), m_fFilterDuration(1.0f), m_bOnSuccess(true), m_bOnFailure(false), m_bOnTermination(false)
{
}
// match: 0x01870C80
bool Axon_BehaviourParams_BTD_TimerFilter::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTD_TIMER_FILTER) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01870D00
void Axon_BehaviourParams_BTD_TimerFilter::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTD_TimerFilter::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 2) {
        xStream >> m_fFilterDuration;
        xStream >> m_bOnSuccess;
        xStream >> m_bOnFailure;
        xStream >> m_bOnTermination;
    } else if (uVersion == 1) {
        xStream >> m_fFilterDuration;
        xStream >> m_bOnSuccess;
        xStream >> m_bOnFailure;
    }
}



// match: 0x01870EC0
void Axon_BehaviourParams_BTD_TimerFilter::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_fFilterDuration;
    xStream << m_bOnSuccess;
    xStream << m_bOnFailure;
    xStream << m_bOnTermination;
}
