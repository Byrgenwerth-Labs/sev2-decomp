#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_ProvidesCoverFrom.h"

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/Asura_Entity.h"




































// match: 0x01869A40
Axon_BehaviourParams_BTC_ProvidesCoverFrom::Axon_BehaviourParams_BTC_ProvidesCoverFrom(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTC_PROVIDES_COVER_FROM, uBehaviourType)
    , m_xCoverpointObject(Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, 56), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xTargetPosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_bMustSeePositionFromEmerge(false)
{
    m_xUpdatePeriod = 0.0f;
}




// match: 0x01869CE0
bool Axon_BehaviourParams_BTC_ProvidesCoverFrom::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTC_PROVIDES_COVER_FROM) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01869D60
void Axon_BehaviourParams_BTC_ProvidesCoverFrom::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTC_ProvidesCoverFrom::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion <= uCURRENT_CHUNK_VERSION) {
        m_xCoverpointObject.ReadFromChunkStream(xStream);
        m_xTargetPosition.ReadFromChunkStream(xStream);
    }

    if (uVersion == 1u) {
        xStream >> m_bMustSeePositionFromEmerge;
    }
}

// match: 0x01869EE0
void Axon_BehaviourParams_BTC_ProvidesCoverFrom::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    m_xCoverpointObject.WriteToChunkStream(xStream);
    m_xTargetPosition.WriteToChunkStream(xStream);
    xStream << m_bMustSeePositionFromEmerge;
}
