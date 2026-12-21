#include "Axon_BehaviourParams_BTA_LookAt.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"





































// match: 0x0185CDF0
// Axon_BehaviourParams_BTA_LookAt::Axon_BehaviourParams_BTA_LookAt
Axon_BehaviourParams_BTA_LookAt::Axon_BehaviourParams_BTA_LookAt(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTA_LOOK_AT, uBehaviourType)
    , m_xLookAt(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_uMarkerHashID(0)
    , m_xTolerance(3.0f, Axon_MetaValue::METATYPE_CONSTANT)
    , m_bExitOnAlignment(true)
{
}


// match: 0x0185D030
// Axon_BehaviourParams_BTA_LookAt::IsBaseOrDerivativeOf
bool Axon_BehaviourParams_BTA_LookAt::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTA_LOOK_AT) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x0185D0B0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Axon_BehaviourParams_BTA_LookAt::ReadFromChunkStream
void Axon_BehaviourParams_BTA_LookAt::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_LookAt::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 3) {
        m_xLookAt.ReadFromChunkStream(xStream);
        xStream >> m_uMarkerHashID;
        m_xTolerance.ReadFromChunkStream(xStream);
        xStream >> m_bExitOnAlignment;
    } else if (uVersion == 2) {
        m_xLookAt.ReadFromChunkStream(xStream);
        xStream >> m_uMarkerHashID;
        m_xTolerance.ReadFromChunkStream(xStream);
    } else if (uVersion == 1) {
        m_xLookAt.ReadFromChunkStream(xStream);
        for (unsigned int u = 0; u < 3; ++u) {
            if (m_xLookAt.GetPropertyHashID(u) == 0) {
                m_xLookAt.SetPropertyHashID(u, 0x2A6AF24);
                break;
            }
        }
        xStream >> m_uMarkerHashID;
    } else if (uVersion == 0) {
        unsigned int uLookAtGuid;
        xStream >> uLookAtGuid;
        m_xLookAt.ForceMetaType(Axon_MetaValue::METATYPE_CONSTANT);
        m_xLookAt.ForceValue(Asura_GuidAndUserData(uLookAtGuid, AsuraEntityClass_PhysicalObject));
        xStream >> m_uMarkerHashID;
        xStream.Skip(sizeof(float));
        xStream.Skip(sizeof(bool));
    }
}








// match: 0x0185D4C0
// Axon_BehaviourParams_BTA_LookAt::WriteToChunkStream
void Axon_BehaviourParams_BTA_LookAt::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    m_xLookAt.WriteToChunkStream(xStream);
    xStream << m_uMarkerHashID;
    m_xTolerance.WriteToChunkStream(xStream);
    xStream << m_bExitOnAlignment;
}
