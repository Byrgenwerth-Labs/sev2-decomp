#include "Axon_BehaviourParams_BTA_FollowActor.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01A1D27C
static const float fDEFAULT_INNER_RADIUS = 2.5f;
// data: 0x01A1D280
static const float fDEFAULT_OUTER_RADIUS = 7.5f;








































// match: 0x0185BEF0
// Axon_BehaviourParams_BTA_FollowActor::Axon_BehaviourParams_BTA_FollowActor
Axon_BehaviourParams_BTA_FollowActor::Axon_BehaviourParams_BTA_FollowActor(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTA_FOLLOW_ACTOR, uBehaviourType)
    , m_xObjectToFollow(Asura_GuidAndUserData(999u, 2))
    , m_xInnerRadius(fDEFAULT_INNER_RADIUS)
    , m_xOuterRadius(fDEFAULT_OUTER_RADIUS)
{
}

// match: 0x0185C1A0
// Axon_BehaviourParams_BTA_FollowActor::IsBaseOrDerivativeOf
bool Axon_BehaviourParams_BTA_FollowActor::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTA_FOLLOW_ACTOR) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x0185C220
// Axon_BehaviourParams_BTA_FollowActor::ReadFromChunkStream
void Axon_BehaviourParams_BTA_FollowActor::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_FollowActor::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 1u) {
        m_xObjectToFollow.ReadFromChunkStream(xStream);
        m_xInnerRadius.ReadFromChunkStream(xStream);
        m_xOuterRadius.ReadFromChunkStream(xStream);
    } else if (uVersion == 0u) {
        unsigned int uGuidToFollow;
        xStream >> uGuidToFollow;
        m_xObjectToFollow.ForceValue(Asura_GuidAndUserData(uGuidToFollow, 2));

        float fRadius;
        xStream >> fRadius;
        m_xInnerRadius.ForceValue(fRadius);

        xStream >> fRadius;
        m_xOuterRadius.ForceValue(fRadius);
    }
}

// match: 0x0185C4C0
// Axon_BehaviourParams_BTA_FollowActor::WriteToChunkStream
void Axon_BehaviourParams_BTA_FollowActor::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    m_xObjectToFollow.WriteToChunkStream(xStream);
    m_xInnerRadius.WriteToChunkStream(xStream);
    m_xOuterRadius.WriteToChunkStream(xStream);
}
