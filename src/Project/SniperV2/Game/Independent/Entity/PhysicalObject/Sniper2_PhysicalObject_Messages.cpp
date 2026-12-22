#include "Entity/PhysicalObject/Sniper2_PhysicalObject_Messages.h"
#include "Animation/Asura_PlatformHierarchy.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Entity/Damage/Sniper2_EntityDamage_RequestVictim.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Timers.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_NetMsg.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
// data: 0x019DE5FC
const float fSNIPER2_ACTOR_HEALTHMIN = 0.0f;
// data: 0x019DE600
const float fSNIPER2_ACTOR_HEALTHMAX = 511.0f;
// data: 0x019DE604
const float fSNIPER2_ACTOR_HEALTHCHANGETHRESHOLD = 1.0f;

// data: 0x01A34870
static float dbg_fSniper2PhysicalObjectPositionChangeThreshold = 0.01f;
// data: 0x01A34874
static float dbg_fSniper2PhysicalObjectOrientationChangeThreshold = 0.01f;

// RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance (guess: the macro and its name are ours)
#define SNIPER2_NETMSG_OFFSET(xDummy, xMember) (reinterpret_cast<unsigned int>(&(xDummy).xMember) - reinterpret_cast<unsigned int>(&(xDummy)))











// match: 0x0153B420
void Sniper2_Message_PhysicalObject_ClientUpdate::FillPhysicalObject(const Sniper2_ServerEntity_PhysicalObject *pxPhysicalObject)
{
    m_bIsDestructible = pxPhysicalObject->IsDestructible();
    m_bHasBrain = pxPhysicalObject->GetBrain() != NULL;
    m_xOrientation.FromMatrix(pxPhysicalObject->GetOrientation());
    m_xPosition = pxPhysicalObject->GetPosition();
    m_fHealth = pxPhysicalObject->GetHealth();
    m_uPhysicalObjectFlags = pxPhysicalObject->GetPhysicalObjectFlags();
    m_uShapeFileID = pxPhysicalObject->GetSkinID(0);
    m_uAnimID = pxPhysicalObject->GetAnimID();
    m_uParentGuid = pxPhysicalObject->GetParentGuid();
    m_uParentMarkerHashID = pxPhysicalObject->GetParentMarkerHashID();
    m_uBlueprintHashID = pxPhysicalObject->GetBlueprintHashID();
}


// match: 0x0153B730
void Sniper2_Message_ActorPhysicalObject_ClientUpdate::FillPhysicalObject(const Sniper2_ServerEntity_PhysicalObject *pxPhysicalObject)
{
    m_bIsDestructible = pxPhysicalObject->IsDestructible();
    m_xOrientation.FromMatrix(pxPhysicalObject->GetOrientation());
    m_xPosition = pxPhysicalObject->GetPosition();
    m_fHealth = pxPhysicalObject->GetHealth();
    m_uPhysicalObjectFlags = pxPhysicalObject->GetPhysicalObjectFlags();
    m_uParentGuid = pxPhysicalObject->GetParentGuid();
    m_uParentMarkerHashID = pxPhysicalObject->GetParentMarkerHashID();
    m_uBlueprintHashID = pxPhysicalObject->GetBlueprintHashID();
}






// match: 0x0153B910
void Sniper2_Message_PhysicalObject_ClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Sniper2_Message_PhysicalObject_ClientUpdate xDummy;
    pxNetMsg->RegisterBitfieldFieldBits("m_uSniper2PhysicalObjectFlags", Asura_FieldType_uint_Bitfield, SNIPER2_NETMSG_OFFSET(xDummy, m_uSniper2PhysicalObjectFlags), 32, 3, 0, Asura_Threshold_AnyChange, NULL);
    pxNetMsg->RegisterField("m_xOrientation", Asura_FieldType_CompressedQuat, SNIPER2_NETMSG_OFFSET(xDummy, m_xOrientation), 128, 1, Asura_Threshold_Magnitude, dbg_fSniper2PhysicalObjectPositionChangeThreshold);
    pxNetMsg->RegisterField("m_xPosition", Asura_FieldType_CompressedPosition, SNIPER2_NETMSG_OFFSET(xDummy, m_xPosition), 96, 1, Asura_Threshold_Magnitude, dbg_fSniper2PhysicalObjectOrientationChangeThreshold);
    pxNetMsg->RegisterFloatFieldBits("m_fHealth", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_fHealth), 32, Asura_Message_PhysicalObject_ClientUpdate::s_uHealthBits, Asura_Message_PhysicalObject_ClientUpdate::s_fHealthMin, Asura_Message_PhysicalObject_ClientUpdate::s_fHealthMax, 1, Asura_Threshold_Magnitude, Asura_Message_PhysicalObject_ClientUpdate::s_fHealthChangeThreshold);
    pxNetMsg->RegisterField("m_uShapeFileID", Asura_FieldType_uint, SNIPER2_NETMSG_OFFSET(xDummy, m_uShapeFileID), 32, 1, Asura_Threshold_AnyChange, 0.0f);
    pxNetMsg->RegisterField("m_uAnimID", Asura_FieldType_uint, SNIPER2_NETMSG_OFFSET(xDummy, m_uAnimID), 32, 1, Asura_Threshold_AnyChange, 0.0f);
    pxNetMsg->RegisterIntFieldBits("m_uPhysicalObjectFlags", Asura_FieldType_uint_bits, SNIPER2_NETMSG_OFFSET(xDummy, m_uPhysicalObjectFlags), 32, 15, 1, Asura_Threshold_AnyChange);
    pxNetMsg->RegisterField("m_uParentGuid", Asura_FieldType_Guid, SNIPER2_NETMSG_OFFSET(xDummy, m_uParentGuid), 32, 1, Asura_Threshold_AnyChange, 0.0f);
    pxNetMsg->RegisterField("m_uParentMarkerHashID", Asura_FieldType_uint, SNIPER2_NETMSG_OFFSET(xDummy, m_uParentMarkerHashID), 32, 1, Asura_Threshold_AnyChange, 0.0f);
    pxNetMsg->RegisterField("m_uBlueprintHashID", Asura_FieldType_uint, SNIPER2_NETMSG_OFFSET(xDummy, m_uBlueprintHashID), 32, 1, Asura_Threshold_AnyChange, 0.0f);
}





















// match: 0x0153BBF0
void Sniper2_Message_ActorPhysicalObject_ClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Sniper2_Message_ActorPhysicalObject_ClientUpdate xDummy;
    pxNetMsg->RegisterBitfieldFieldBits("m_uSniper2PhysicalObjectFlags", Asura_FieldType_uint_Bitfield, SNIPER2_NETMSG_OFFSET(xDummy, m_uSniper2PhysicalObjectFlags), 32, 2, 0, Asura_Threshold_AnyChange, NULL);
    pxNetMsg->RegisterField("m_xOrientation", Asura_FieldType_CompressedQuat, SNIPER2_NETMSG_OFFSET(xDummy, m_xOrientation), 128, 1, Asura_Threshold_Magnitude, dbg_fSniper2PhysicalObjectPositionChangeThreshold);
    pxNetMsg->RegisterField("m_xPosition", Asura_FieldType_CompressedPosition, SNIPER2_NETMSG_OFFSET(xDummy, m_xPosition), 96, 1, Asura_Threshold_Magnitude, dbg_fSniper2PhysicalObjectOrientationChangeThreshold);
    pxNetMsg->RegisterFloatFieldBits("m_fHealth", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_fHealth), 32, 9, fSNIPER2_ACTOR_HEALTHMIN, fSNIPER2_ACTOR_HEALTHMAX, 1, Asura_Threshold_Magnitude, fSNIPER2_ACTOR_HEALTHCHANGETHRESHOLD);
    pxNetMsg->RegisterIntFieldBits("m_uPhysicalObjectFlags", Asura_FieldType_uint_bits, SNIPER2_NETMSG_OFFSET(xDummy, m_uPhysicalObjectFlags), 32, 15, 1, Asura_Threshold_AnyChange);
    pxNetMsg->RegisterField("m_uParentGuid", Asura_FieldType_Guid, SNIPER2_NETMSG_OFFSET(xDummy, m_uParentGuid), 32, 1, Asura_Threshold_AnyChange, 0.0f);
    pxNetMsg->RegisterField("m_uParentMarkerHashID", Asura_FieldType_uint, SNIPER2_NETMSG_OFFSET(xDummy, m_uParentMarkerHashID), 32, 1, Asura_Threshold_AnyChange, 0.0f);
    pxNetMsg->RegisterField("m_uBlueprintHashID", Asura_FieldType_uint, SNIPER2_NETMSG_OFFSET(xDummy, m_uBlueprintHashID), 32, 1, Asura_Threshold_AnyChange, 0.0f);
}





















// match: 0x0153BE70
void Sniper2_Message_PhysicalObject_SetHealth::Initialise(Asura_StaticMessage *pxMessage)
{
    m_fValue = 0.0f;
    m_eSetHealthMethod = SET_HEALTH_DIRECTLY;
    m_uDamageType = 0;
    m_uDamageFromGuid = ASURA_GUID_UNREGISTERED;
}


// match: 0x0153BEE0
void Sniper2_Message_PhysicalObject_SetHealth::ApplyToEntity(Sniper2_ServerEntity_PhysicalObject &xObject) const
{
    float fCurrentHealth = 0.0f;
    const float fNewHealth = CalculateNewHealth(xObject, fCurrentHealth);
    const float fDamageRequired = fCurrentHealth - fNewHealth;

    int iBone = -1;
    if (xObject.GetClassification() == SNIPER2_ENTITYCLASS_ACTOR) {
        iBone = 4;
    }

    Sniper2_EntityDamage_RequestVictim xDamage(
        GetDamageType(), 0, fDamageRequired, GetDamageSource(), 0, Asura_Timers::GetServerAbsoluteTime(),
        xObject.GetGuid(), xObject.GetCentreOfMass(), Asura_Vector_3(0.0f, 0.0f, 1.0f), Asura_Vector_3(0.0f, 0.0f, -1.0f),
        0, 0, false, 0.0f, iBone, ASURA_GUID_UNREGISTERED, -1, false, -1, false, false, false, false, 0);

    xObject.TakeDamageExtended(xDamage, false, true);
}













// match: 0x0153C200
float Sniper2_Message_PhysicalObject_SetHealth::CalculateNewHealth(Sniper2_ServerEntity_PhysicalObject &xObject, float &fCurrentHealth) const
{
    float fMaxHealth = xObject.GetMaxHealth();
    fCurrentHealth = xObject.GetHealth();
    float fNewHealth = fCurrentHealth;

    switch (GetSetMethod()) {
    case SET_HEALTH_DIRECTLY:
        { fNewHealth = GetValue(); }
        break;
    case SET_HEALTH_PERCENTAGE:
        { fNewHealth = GetValue() * fMaxHealth; }
        break;
    case SET_HEALTH_OFFSET:
        { fNewHealth = GetValue() + fCurrentHealth; }
        break;
    default:
        {















            ASURA_ASSERT(false, "Unhandled set method.");
        }
        break;
    }

    return fNewHealth;
}

// match: 0x0153C410
void Sniper2_Message_PhysicalObject_SetHealth::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    xReadHelper.SetAndCheckVersion(uVersion, CURRENT_VERSION, 0xFFFFFFFFu);

    xReadHelper.Read(0, m_fValue);
    Asura_ReadFromStream_Enum_Wrapper<SET_HEALTH_METHOD> xWrapper(m_eSetHealthMethod);
    xReadHelper.Read(0, xWrapper);
    xReadHelper.Read(0, m_uDamageType);
    xReadHelper.Read(0, m_uDamageFromGuid);
}
