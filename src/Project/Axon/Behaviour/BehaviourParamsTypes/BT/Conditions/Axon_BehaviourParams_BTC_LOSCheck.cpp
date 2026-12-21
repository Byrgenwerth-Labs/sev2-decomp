#include "Axon_BehaviourParams_BTC_LOSCheck.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Guid.h"

// data: 0x01A3B2EC
static const char *s_aszTestAgainstStrings[Axon_BehaviourParams_BTC_LOSCheck::NUM_TEST_AGAINST_TYPES] = {
    "Test Against Environment",
    "Test Against Entities",
    "Test Against Everything"
};





































// match: 0x01867590
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Axon_BehaviourParams_BTC_LOSCheck::Axon_BehaviourParams_BTC_LOSCheck
Axon_BehaviourParams_BTC_LOSCheck::Axon_BehaviourParams_BTC_LOSCheck(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTC_LOS_CHECK, uBehaviourType)
    , m_xSourcePosition(Asura_Maths::ZeroVector3)
    , m_uSourceHashID(0u)
    , m_xTargetPosition(Asura_Maths::ZeroVector3)
    , m_uTargetHashID(0u)
    , m_xTargetObject(Asura_GuidAndUserData(999u))
    , m_fMaxRange(100.0f)
    , m_xObjectToIgnore(Asura_GuidAndUserData(999u))
{
    m_uFlagsToIgnore = 10u;
    m_uFlagsToTestFor = 0xFFFFFFFF;
    m_bBoundingBoxOnly = true;
    m_uTestAgainstType = 0u;
    m_xUpdatePeriod = 0.0f;
}

// match: 0x01867820
// Axon_BehaviourParams_BTC_LOSCheck::IsBaseOrDerivativeOf
bool Axon_BehaviourParams_BTC_LOSCheck::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTC_LOS_CHECK) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x018678A0
// Axon_BehaviourParams_BTC_LOSCheck::ReadFromChunkStream
void Axon_BehaviourParams_BTC_LOSCheck::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
    m_xSourcePosition.ReadFromChunkStream(xStream);
    xReadHelper.Read(2u, m_uSourceHashID);
    m_xTargetPosition.ReadFromChunkStream(xStream);
    xReadHelper.Read(2u, m_uTargetHashID);
    if (xReadHelper.GetVersion() >= 3u) {
        m_xTargetObject.ReadFromChunkStream(xStream);
    }
    xReadHelper.Read(1u, m_fMaxRange);
    if (xReadHelper.GetVersion() >= 3u) {
        m_xObjectToIgnore.ReadFromChunkStream(xStream);
    }
    xReadHelper.Read(1u, m_uFlagsToIgnore);
    xReadHelper.Read(1u, m_uFlagsToTestFor);
    xReadHelper.Read(1u, m_bBoundingBoxOnly);
    xReadHelper.Read(1u, m_uTestAgainstType);
}

// match: 0x01867B00
// Axon_BehaviourParams_BTC_LOSCheck::WriteToChunkStream
void Axon_BehaviourParams_BTC_LOSCheck::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    m_xSourcePosition.WriteToChunkStream(xStream);
    xStream << m_uSourceHashID;
    m_xTargetPosition.WriteToChunkStream(xStream);
    xStream << m_uTargetHashID;
    m_xTargetObject.WriteToChunkStream(xStream);
    xStream << m_fMaxRange;
    m_xObjectToIgnore.WriteToChunkStream(xStream);
    xStream << m_uFlagsToIgnore;
    xStream << m_uFlagsToTestFor;
    xStream << m_bBoundingBoxOnly;
    xStream << m_uTestAgainstType;
}
