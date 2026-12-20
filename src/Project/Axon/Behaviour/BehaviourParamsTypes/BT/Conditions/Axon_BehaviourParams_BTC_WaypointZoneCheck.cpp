#include "Axon_BehaviourParams_BTC_WaypointZoneCheck.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"








































// match: 0x0186ADD0
Axon_BehaviourParams_BTC_WaypointZoneCheck::Axon_BehaviourParams_BTC_WaypointZoneCheck(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTC_WAYPOINT_ZONE_CHECK, uBehaviourType)
    , m_xPositionFrom(Asura_Maths::ZeroVector3)
    , m_xPositionTo(Asura_Maths::ZeroVector3)
{
}

// match: 0x0186B030
bool Axon_BehaviourParams_BTC_WaypointZoneCheck::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTC_WAYPOINT_ZONE_CHECK) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x0186B0B0
void Axon_BehaviourParams_BTC_WaypointZoneCheck::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTC_WaypointZoneCheck::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
    xReadHelper.Read(0, m_xPositionFrom);
    xReadHelper.Read(0, m_xPositionTo);
}

// match: 0x0186B220
void Axon_BehaviourParams_BTC_WaypointZoneCheck::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_xPositionFrom;
    xStream << m_xPositionTo;
}
