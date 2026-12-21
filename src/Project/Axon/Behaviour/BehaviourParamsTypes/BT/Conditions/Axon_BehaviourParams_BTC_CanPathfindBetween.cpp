#include "Axon_BehaviourParams_BTC_CanPathfindBetween.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"




































// match: 0x01863FF0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Axon_BehaviourParams_BTC_CanPathfindBetween::Axon_BehaviourParams_BTC_CanPathfindBetween(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTC_CAN_PATHFIND_BETWEEN, uBehaviourType)
    , m_xPositionFrom(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xPositionTo(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
{
    m_xUpdatePeriod = 0.0f;
}







// match: 0x01864270
bool Axon_BehaviourParams_BTC_CanPathfindBetween::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTC_CAN_PATHFIND_BETWEEN) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x018642F0
void Axon_BehaviourParams_BTC_CanPathfindBetween::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTC_CanPathfindBetween::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0) {
        m_xPositionFrom.ReadFromChunkStream(xStream);
        m_xPositionTo.ReadFromChunkStream(xStream);
    }
}


// match: 0x01864450
void Axon_BehaviourParams_BTC_CanPathfindBetween::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    m_xPositionFrom.WriteToChunkStream(xStream);
    m_xPositionTo.WriteToChunkStream(xStream);
}
