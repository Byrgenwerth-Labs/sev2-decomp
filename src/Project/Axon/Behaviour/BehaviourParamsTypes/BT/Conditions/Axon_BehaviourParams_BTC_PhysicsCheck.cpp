#include "Axon_BehaviourParams_BTC_PhysicsCheck.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity.h"
#include "Network/Asura_Guid.h"
#include "Entity/Asura_Entity_Renderable.h"
// data: 0x01A3B30C
const char *s_aszAxonPhysicsCheckTypeStrings[AXON_PHYSCHECK_TYPE_NUM_ENTRIES] = {
    "Owner Collision Proxy",
    "Object Bounding Box",
    "Sphere"
};







































// match: 0x018689C0
Axon_BehaviourParams_BTC_PhysicsCheck::Axon_BehaviourParams_BTC_PhysicsCheck(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_PHYSICS_CHECK, uBehaviourType)
    , m_xPositionFrom(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xPositionTo(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_ePhysicsCheckType(AXON_PHYSCHECK_OWNER)
    , m_xObjectForOBB(Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xSphereRadius(1.0f, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_bCollideWithStaticObjects(false)
    , m_bCollideWithExternalControlObjects(false)
    , m_bCollideWithActorObjects(false)
    , m_bCollideWithEnvironment(true)
    , m_bCollideWithDynamicObjects(false)
    , m_xSecondObjectToIgnore(Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
{

    m_xUpdatePeriod = 0.0f;
}








// match: 0x01868DB0
bool Axon_BehaviourParams_BTC_PhysicsCheck::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTC_PHYSICS_CHECK) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01868E30
void Axon_BehaviourParams_BTC_PhysicsCheck::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);

    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {
        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTC_PhysicsCheck::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read(0u, m_xPositionFrom);
    xReadHelper.Read(0u, m_xPositionTo);

    Asura_ReadFromStream_Enum_Wrapper<AxonPhysicsCheckType> xCheckTypeEnumWrapper(m_ePhysicsCheckType);
    xReadHelper.Read(0u, xCheckTypeEnumWrapper);

    xReadHelper.Read(0u, m_xObjectForOBB);
    xReadHelper.Read(0u, m_xSphereRadius);
    xReadHelper.Read(0u, m_bCollideWithStaticObjects);
    xReadHelper.Read(0u, m_bCollideWithExternalControlObjects);
    xReadHelper.Read(0u, m_bCollideWithActorObjects);
    xReadHelper.Read(0u, m_bCollideWithEnvironment);
    xReadHelper.Read(0u, m_bCollideWithDynamicObjects);
    xReadHelper.Read(1u, m_xSecondObjectToIgnore);
}

// match: 0x018690B0
void Axon_BehaviourParams_BTC_PhysicsCheck::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);

    xStream << m_xPositionFrom;
    xStream << m_xPositionTo;

    Asura_WriteToStream_Enum_Wrapper<AxonPhysicsCheckType> xCheckTypeEnumWrapper(m_ePhysicsCheckType);
    xStream << xCheckTypeEnumWrapper;

    xStream << m_xObjectForOBB;
    xStream << m_xSphereRadius;
    xStream << m_bCollideWithStaticObjects;
    xStream << m_bCollideWithExternalControlObjects;
    xStream << m_bCollideWithActorObjects;
    xStream << m_bCollideWithEnvironment;
    xStream << m_bCollideWithDynamicObjects;
    xStream << m_xSecondObjectToIgnore;
}
