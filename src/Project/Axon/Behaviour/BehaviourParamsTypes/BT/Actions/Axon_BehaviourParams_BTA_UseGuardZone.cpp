#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_UseGuardZone.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Network/Asura_Guid.h"



































// match: 0x01861CB0
Axon_BehaviourParams_BTA_UseGuardZone::Axon_BehaviourParams_BTA_UseGuardZone(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_USE_GUARD_ZONE, uBehaviourType)
    , m_xGuardZone(Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, AsuraEntityClass_GuardZone), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
{
}



// match: 0x01861ED0
bool Axon_BehaviourParams_BTA_UseGuardZone::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTA_USE_GUARD_ZONE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01861F50
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Axon_BehaviourParams_BTA_UseGuardZone::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_UseGuardZone::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 1) {
        m_xGuardZone.ReadFromChunkStream(xStream);
    } else if (uVersion == 0) {
        unsigned int uGuardZoneGuid;
        xStream >> uGuardZoneGuid;
        m_xGuardZone.ForceMetaType(Axon_MetaValue::METATYPE_CONSTANT);
        m_xGuardZone.ForceValue(Asura_GuidAndUserData(uGuardZoneGuid, AsuraEntityClass_GuardZone));
    }
}




// match: 0x01862130
void Axon_BehaviourParams_BTA_UseGuardZone::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    m_xGuardZone.WriteToChunkStream(xStream);
}
