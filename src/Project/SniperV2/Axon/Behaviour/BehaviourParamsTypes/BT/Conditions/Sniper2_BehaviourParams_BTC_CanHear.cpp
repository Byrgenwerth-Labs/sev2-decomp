#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Sniper2_BehaviourParams_BTC_CanHear.h"

#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Enum_Wrapper.h"


#include "Debugging/Asura_Assert.h"
#include "Entity/Asura_Entity.h"
#include "Knowledge/Sniper2_Knowledge.h"

























// match: 0x014B5D40
Sniper2_BehaviourParams_BTC_CanHear::Sniper2_BehaviourParams_BTC_CanHear(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTC_CAN_HEAR, uBehaviourType)
    , m_xSourceActor(Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, 2), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xTargetObject(Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, 2), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xMaxKnowledgeLifeTime(1.0f, Axon_MetaValue::METATYPE_CONSTANT)
    , m_xSoundType(Asura_Enum_Wrapper(0, 0xE30ED2C5), Axon_MetaValue::METATYPE_CONSTANT)
{
}






// match: 0x014B6080
bool Sniper2_BehaviourParams_BTC_CanHear::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTC_CAN_HEAR) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B6100
void Sniper2_BehaviourParams_BTC_CanHear::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<eCURRENT_CHUNK_VERSION> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(0u)) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTC_CanHear::ReadFromChunkStream\nUnknown chunck version ( %d ) being read in", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read(0u, m_xSourceActor);
    xReadHelper.Read(0u, m_xTargetObject);
    xReadHelper.Read(0u, m_xMaxKnowledgeLifeTime);
    xReadHelper.Read(0u, m_xSoundType);
}
// match: 0x014B62A0
void Sniper2_BehaviourParams_BTC_CanHear::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << static_cast<unsigned int>(eCURRENT_CHUNK_VERSION);

    PARENT::WriteToChunkStream(xStream);

    xStream << m_xSourceActor;
    xStream << m_xTargetObject;
    xStream << m_xMaxKnowledgeLifeTime;
    xStream << m_xSoundType;
}
