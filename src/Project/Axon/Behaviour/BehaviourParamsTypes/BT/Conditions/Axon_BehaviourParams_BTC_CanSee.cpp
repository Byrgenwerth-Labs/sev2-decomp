#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_CanSee.h"

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"


































// match: 0x01864A50
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Axon_BehaviourParams_BTC_CanSee::Axon_BehaviourParams_BTC_CanSee(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTC_CAN_SEE, uBehaviourType)
    , m_xSourceActor(Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, AsuraEntityClass_PhysicalObject))
    , m_xTargetObject(Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, AsuraEntityClass_PhysicalObject))
    , m_xMaxKnowledgeLifeTime(1.0f, Axon_MetaValue::METATYPE_CONSTANT)
{





}
// match: 0x01864D30
bool Axon_BehaviourParams_BTC_CanSee::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTC_CAN_SEE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01864DB0
void Axon_BehaviourParams_BTC_CanSee::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0) {

        m_xSourceActor.ReadFromChunkStream(xStream);
        m_xTargetObject.ReadFromChunkStream(xStream);
        m_xMaxKnowledgeLifeTime.ReadFromChunkStream(xStream);
    }
}
// match: 0x01864F20
void Axon_BehaviourParams_BTC_CanSee::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    m_xSourceActor.WriteToChunkStream(xStream);
    m_xTargetObject.WriteToChunkStream(xStream);
    m_xMaxKnowledgeLifeTime.WriteToChunkStream(xStream);
}
