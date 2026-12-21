#include "Behaviour/BehaviourParamsTypes/BT/Managers/Sniper2_BehaviourParams_BTM_Cover.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Guid.h"
#include "Entity/Asura_Entity_Classification.h"












































// match: 0x014B8990
// Sniper2_BehaviourParams_BTM_Cover::Sniper2_BehaviourParams_BTM_Cover
Sniper2_BehaviourParams_BTM_Cover::Sniper2_BehaviourParams_BTM_Cover(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTM_COVER, uBehaviourType), m_uEnterCoverBTHash(0u), m_uExitCoverBTHash(0u), m_uInCoverBTHash(0u), m_uEmergeFromBTHash(0u), m_uReturnToBTHash(0u), m_uEmergedBTHash(0u), m_xCoverpointToUse(Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, AsuraEntityClass_CoverpointNode), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
{



}
// match: 0x014B8C50
bool Sniper2_BehaviourParams_BTM_Cover::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTM_COVER) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B8CD0
void Sniper2_BehaviourParams_BTM_Cover::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTM_Cover::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read(0u, m_uEnterCoverBTHash);
    xReadHelper.Read(0u, m_uExitCoverBTHash);
    xReadHelper.Read(0u, m_uInCoverBTHash);
    xReadHelper.Read(0u, m_uEmergeFromBTHash);
    xReadHelper.Read(0u, m_uReturnToBTHash);
    xReadHelper.Read(0u, m_uEmergedBTHash);

    xReadHelper.Read(0u, m_xCoverpointToUse);
}
// match: 0x014B8EB0
void Sniper2_BehaviourParams_BTM_Cover::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_uEnterCoverBTHash;
    xStream << m_uExitCoverBTHash;
    xStream << m_uInCoverBTHash;
    xStream << m_uEmergeFromBTHash;
    xStream << m_uReturnToBTHash;
    xStream << m_uEmergedBTHash;

    xStream << m_xCoverpointToUse;
}
