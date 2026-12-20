#include "Behaviour/BehaviourParamsTypes/Axon_BehaviourParams_GS2AttractorEnRoute.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






























// match: 0x01857230
Axon_BehaviourParams_GS2AttractorEnRoute::Axon_BehaviourParams_GS2AttractorEnRoute(const Axon_BehaviourParams_GS2AttractorEnRoute &xAttParams)
    : PARENT(xAttParams)
    , m_bUseDestinationOffset(xAttParams.m_bUseDestinationOffset)
{
    m_fDestinationOffset = xAttParams.m_fDestinationOffset;
    m_iNumMovementAttemptsBeforeTeleport = xAttParams.m_iNumMovementAttemptsBeforeTeleport;
}

// match: 0x018574E0
Axon_BehaviourParams_GS2AttractorEnRoute::Axon_BehaviourParams_GS2AttractorEnRoute(const unsigned int uBehaviourType)
    : PARENT(4u, uBehaviourType)
    , m_bUseDestinationOffset(false)
{
    m_fDestinationOffset = 0.0f;
    m_iNumMovementAttemptsBeforeTeleport = 1;
}

// match: 0x01857580
bool Axon_BehaviourParams_GS2AttractorEnRoute::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == 4u) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x01857600
void Axon_BehaviourParams_GS2AttractorEnRoute::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_GS2AttractorEnRoute::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
    if (uVersion == 3) {
        xStream >> m_bUseDestinationOffset;
        xStream >> m_fDestinationOffset;
        xStream >> m_iNumMovementAttemptsBeforeTeleport;
    } else if (uVersion == 2) {
        xStream >> m_bUseDestinationOffset;
        xStream >> m_fDestinationOffset;
    } else if (uVersion == 1) {
        unsigned int uAnimSet;
        xStream >> uAnimSet;
        xStream >> m_bUseDestinationOffset;
        xStream >> m_fDestinationOffset;
    } else if (uVersion == 0) {
        unsigned int uAnimSet;
        xStream >> uAnimSet;
        xStream >> m_fDestinationOffset;
        m_bUseDestinationOffset = m_fDestinationOffset > 0.005f;
    }
}



// match: 0x01857880
void Axon_BehaviourParams_GS2AttractorEnRoute::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_bUseDestinationOffset;
    xStream << m_fDestinationOffset;
    xStream << m_iNumMovementAttemptsBeforeTeleport;
}
