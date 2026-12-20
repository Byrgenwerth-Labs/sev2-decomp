#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Sniper2_BehaviourParams_BTD_Attach.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"











































// match: 0x014B7280
// Sniper2_BehaviourParams_BTD_Attach::Sniper2_BehaviourParams_BTD_Attach
Sniper2_BehaviourParams_BTD_Attach::Sniper2_BehaviourParams_BTD_Attach(const unsigned int uBehaviourType)
    : Axon_BehaviourParams_BTD_Base(3001u, uBehaviourType), m_xObject(Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, AsuraEntityClass_PhysicalObject), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_xMarker(Asura_Hash_ID_Wrapper(0u, ASURA_HASH_RT_MARKERPOINT), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
{




}
// match: 0x014B7550
bool Sniper2_BehaviourParams_BTD_Attach::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == 3001u) ? true : Axon_BehaviourParams_BTD_Base::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B75D0
void Sniper2_BehaviourParams_BTD_Attach::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION, 0xFFFFFFFFu)) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTD_Attach::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    Axon_BehaviourParams_BTD_Base::ReadFromChunkStream(xStream);

    xReadHelper.Read<Axon_MetaValue>(0u, m_xObject);
    xReadHelper.Read<Axon_MetaValue>(0u, m_xMarker);
}
// match: 0x014B7740
void Sniper2_BehaviourParams_BTD_Attach::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_BehaviourParams_BTD_Base::WriteToChunkStream(xStream);

    operator<<(xStream, m_xObject);
    operator<<(xStream, m_xMarker);
}
