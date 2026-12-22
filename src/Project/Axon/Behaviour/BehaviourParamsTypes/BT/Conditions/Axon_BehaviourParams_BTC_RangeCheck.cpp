#include "Axon_BehaviourParams_BTC_RangeCheck.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_RangeCheck.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"



































// match: 0x01869F80
Axon_BehaviourParams_BTC_RangeCheck::Axon_BehaviourParams_BTC_RangeCheck(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_RANGE_CHECK, uBehaviourType)
    , m_xPositionOne(Asura_Maths::ZeroVector3)
    , m_iRangeCheckShape(Axon_Behaviour_BTC_RangeCheck::RCS_SPHERE)
    , m_iRangeCheckMode(Axon_Behaviour_BTC_RangeCheck::RCM_LOWER_THAN)
    , m_xLowLimitOne(20.0f)
    , m_xLowLimitTwo(5.0f)
    , m_xHighLimitOne(50.0f)
    , m_xHighLimitTwo(10.0f)
    , m_xPositionTwo(Asura_Maths::ZeroVector3)
{
}








// match: 0x0186A380
bool Axon_BehaviourParams_BTC_RangeCheck::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTC_RANGE_CHECK) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x0186A400
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Axon_BehaviourParams_BTC_RangeCheck::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTC_RangeCheck::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 3) {
        m_xPositionOne.ReadFromChunkStream(xStream);
        xStream >> m_iRangeCheckShape;
        xStream >> m_iRangeCheckMode;
        m_xLowLimitOne.ReadFromChunkStream(xStream);
        m_xLowLimitTwo.ReadFromChunkStream(xStream);
        m_xHighLimitOne.ReadFromChunkStream(xStream);
        m_xHighLimitTwo.ReadFromChunkStream(xStream);
        m_xPositionTwo.ReadFromChunkStream(xStream);
    } else if (uVersion == 2) {
        m_xPositionOne.ReadFromChunkStream(xStream);
        xStream >> m_iRangeCheckMode;
        m_xLowLimitOne.ReadFromChunkStream(xStream);
        m_xHighLimitOne.ReadFromChunkStream(xStream);
        m_xPositionTwo.ReadFromChunkStream(xStream);
    } else if (uVersion == 1) {
        m_xPositionOne.ReadFromChunkStream(xStream);
        xStream >> m_iRangeCheckMode;
        float fLimit;
        xStream >> fLimit;
        m_xLowLimitOne.ForceValue(Asura_Any_Type(fLimit));
        m_xLowLimitOne.ForceMetaType(Axon_MetaValue::METATYPE_CONSTANT);
        float fHighLimit;
        xStream >> fHighLimit;
        m_xHighLimitOne.ForceValue(Asura_Any_Type(fHighLimit));
        m_xHighLimitOne.ForceMetaType(Axon_MetaValue::METATYPE_CONSTANT);
        m_xPositionTwo.ReadFromChunkStream(xStream);
    } else if (uVersion == 0) {
        unsigned int uCheckObjectGuid;
        xStream >> uCheckObjectGuid;
        xStream >> m_iRangeCheckMode;
        float fLimit;
        xStream >> fLimit;
        m_xLowLimitOne.ForceValue(Asura_Any_Type(fLimit));
        m_xLowLimitOne.ForceMetaType(Axon_MetaValue::METATYPE_CONSTANT);
        float fHighLimit;
        xStream >> fHighLimit;
        m_xHighLimitOne.ForceValue(Asura_Any_Type(fHighLimit));
        m_xHighLimitOne.ForceMetaType(Axon_MetaValue::METATYPE_CONSTANT);
        m_xPositionTwo.ForceMetaType(Axon_MetaValue::METATYPE_OWNER);
        m_xPositionTwo.SetPropertyHashID(0, 0x02A6AF24);
    }
}















// match: 0x0186A8E0
void Axon_BehaviourParams_BTC_RangeCheck::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    m_xPositionOne.WriteToChunkStream(xStream);
    xStream << m_iRangeCheckShape;
    xStream << m_iRangeCheckMode;
    m_xLowLimitOne.WriteToChunkStream(xStream);
    m_xLowLimitTwo.WriteToChunkStream(xStream);
    m_xHighLimitOne.WriteToChunkStream(xStream);
    m_xHighLimitTwo.WriteToChunkStream(xStream);
    m_xPositionTwo.WriteToChunkStream(xStream);
}
