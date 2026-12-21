#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Sniper2_BehaviourParams_BTD_Attach.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"










































// match: 0x014B7280
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Sniper2_BehaviourParams_BTD_Attach::Sniper2_BehaviourParams_BTD_Attach(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTD_ATTACH, uBehaviourType), m_xObject(Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, AsuraEntityClass_PhysicalObject), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_xMarker(Asura_Hash_ID_Wrapper(0u, ASURA_HASH_RT_MARKERPOINT), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
{




}
// match: 0x014B7550
bool Sniper2_BehaviourParams_BTD_Attach::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTD_ATTACH) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B75D0
void Sniper2_BehaviourParams_BTD_Attach::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTD_Attach::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read(0, m_xObject);
    xReadHelper.Read(0, m_xMarker);
}
// match: 0x014B7740
void Sniper2_BehaviourParams_BTD_Attach::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_xObject;
    xStream << m_xMarker;
}
