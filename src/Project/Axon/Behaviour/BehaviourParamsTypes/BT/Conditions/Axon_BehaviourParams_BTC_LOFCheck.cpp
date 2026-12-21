#include "Axon_BehaviourParams_BTC_LOFCheck.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"











































// match: 0x01866B10
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Axon_BehaviourParams_BTC_LOFCheck::Axon_BehaviourParams_BTC_LOFCheck(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTC_LOF_CHECK, uBehaviourType)
    , m_xPositionFrom(Asura_Maths::ZeroVector3)
    , m_xPositionTo(Asura_Maths::ZeroVector3)
    , m_xUseMinLOFDistance(false)
{
    m_xUpdatePeriod = 0.0f;
}

// match: 0x01866DF0
bool Axon_BehaviourParams_BTC_LOFCheck::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTC_LOF_CHECK) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x01866E70
void Axon_BehaviourParams_BTC_LOFCheck::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTC_LOFCheck::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
    xReadHelper.Read(0, m_xPositionFrom);
    xReadHelper.Read(0, m_xPositionTo);
    xReadHelper.Read(0, m_xUseMinLOFDistance);
}

// match: 0x01867000
void Axon_BehaviourParams_BTC_LOFCheck::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_xPositionFrom;
    xStream << m_xPositionTo;
    xStream << m_xUseMinLOFDistance;
}
