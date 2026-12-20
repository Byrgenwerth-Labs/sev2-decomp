#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Sniper2_BehaviourParams_BTC_LOSCheck.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Mesh/Sniper2_PolygonFlags.h"


































// match: 0x014B6950
Sniper2_BehaviourParams_BTC_LOSCheck::Sniper2_BehaviourParams_BTC_LOSCheck(const unsigned int uBehaviourType)
    : PARENT(uBehaviourType)
    , m_bUseIgnoreForAIVisionLOSFlag(false)
{
}
// match: 0x014B6BB0
bool Sniper2_BehaviourParams_BTC_LOSCheck::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTC_LOS_CHECK) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B6C30
void Sniper2_BehaviourParams_BTC_LOSCheck::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{

    if (xStream.PeekUInt() < 1000u)
    {
        PARENT::ReadFromChunkStream(xStream);
        return;
    }

    Asura_Chunk_Stream_ReadHelper<1000> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION))
    {
        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTC_LOSCheck::ReadFromChunkStream - Unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read(1000, m_bUseIgnoreForAIVisionLOSFlag);

    if (m_bUseIgnoreForAIVisionLOSFlag)
    {
        m_uFlagsToIgnore |= 0x8000;
    }
}
// match: 0x014B6DF0
void Sniper2_BehaviourParams_BTC_LOSCheck::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_bUseIgnoreForAIVisionLOSFlag;
}
