#include "Sniper2_BehaviourParams_BTC_IsAtEmergePoint.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_Classification.h"



























// match: 0x014B6370
// Sniper2_BehaviourParams_BTC_IsAtEmergePoint::Sniper2_BehaviourParams_BTC_IsAtEmergePoint
Sniper2_BehaviourParams_BTC_IsAtEmergePoint::Sniper2_BehaviourParams_BTC_IsAtEmergePoint(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTC_IS_AT_EMERGE_POINT, uBehaviourType)
    , m_xCoverpoint(Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, AsuraEntityClass_CoverpointNode), Axon_MetaValue::METATYPE_CONSTANT)
    , m_xPositionToTest(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_CONSTANT)
    , m_xRangeToTest(0.0f, Axon_MetaValue::METATYPE_CONSTANT)
{










}
// match: 0x014B6660
bool Sniper2_BehaviourParams_BTC_IsAtEmergePoint::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTC_IS_AT_EMERGE_POINT) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B66E0
void Sniper2_BehaviourParams_BTC_IsAtEmergePoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(eCURRENT_CHUNK_VERSION))
    {
        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTC_IsAtEmergePoint::ReadFromChunkStream\nUnknown chunck version ( %d ) being read in", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read(0u, m_xCoverpoint);
    xReadHelper.Read(0u, m_xPositionToTest);
    xReadHelper.Read(0u, m_xRangeToTest);
    xReadHelper.Read(0u, m_xPopInAnim);
}
// match: 0x014B6880
void Sniper2_BehaviourParams_BTC_IsAtEmergePoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << static_cast<unsigned int>(eCURRENT_CHUNK_VERSION);

    PARENT::WriteToChunkStream(xStream);

    xStream << m_xCoverpoint;
    xStream << m_xPositionToTest;
    xStream << m_xRangeToTest;
    xStream << m_xPopInAnim;
}
