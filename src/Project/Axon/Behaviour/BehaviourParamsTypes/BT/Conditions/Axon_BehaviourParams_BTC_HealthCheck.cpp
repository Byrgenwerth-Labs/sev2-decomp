#include "Axon_BehaviourParams_BTC_HealthCheck.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





























// match: 0x01866680
Axon_BehaviourParams_BTC_HealthCheck::Axon_BehaviourParams_BTC_HealthCheck(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTC_HEALTH_CHECK, uBehaviourType)
    , m_iHealthCheckMode(0)
{
    m_fLimit = 50.0f;
    m_fHighLimit = 100.0f;
}

// match: 0x01866870
bool Axon_BehaviourParams_BTC_HealthCheck::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTC_HEALTH_CHECK) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x018668F0
void Axon_BehaviourParams_BTC_HealthCheck::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTC_HealthCheck::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0) {
        xStream >> m_iHealthCheckMode;
        xStream >> m_fLimit;
        xStream >> m_fHighLimit;
    }
}

// match: 0x01866A60
void Axon_BehaviourParams_BTC_HealthCheck::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_iHealthCheckMode;
    xStream << m_fLimit;
    xStream << m_fHighLimit;
}
