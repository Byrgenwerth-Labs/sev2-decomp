#include "Axon_BehaviourParams_BTA_UseCoverpoint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"



































// match: 0x018610B0
// Axon_BehaviourParams_BTA_UseCoverpoint::Axon_BehaviourParams_BTA_UseCoverpoint
Axon_BehaviourParams_BTA_UseCoverpoint::Axon_BehaviourParams_BTA_UseCoverpoint(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTA_USE_COVERPOINT, uBehaviourType)
    , m_xCoverpoint(Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, AsuraEntityClass_CoverpointNode), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xInCoverDuration(5.0f, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xInEmergeDuration(3.0f, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
{
}



// match: 0x01861390
// Axon_BehaviourParams_BTA_UseCoverpoint::IsBaseOrDerivativeOf
bool Axon_BehaviourParams_BTA_UseCoverpoint::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTA_USE_COVERPOINT) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01861410
// Axon_BehaviourParams_BTA_UseCoverpoint::ReadFromChunkStream
void Axon_BehaviourParams_BTA_UseCoverpoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_UseCoverpoint::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0) {
        m_xCoverpoint.ReadFromChunkStream(xStream);
        m_xInCoverDuration.ReadFromChunkStream(xStream);
        m_xInEmergeDuration.ReadFromChunkStream(xStream);
    }
}

// match: 0x01861580
// Axon_BehaviourParams_BTA_UseCoverpoint::WriteToChunkStream
void Axon_BehaviourParams_BTA_UseCoverpoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    m_xCoverpoint.WriteToChunkStream(xStream);
    m_xInCoverDuration.WriteToChunkStream(xStream);
    m_xInEmergeDuration.WriteToChunkStream(xStream);
}
