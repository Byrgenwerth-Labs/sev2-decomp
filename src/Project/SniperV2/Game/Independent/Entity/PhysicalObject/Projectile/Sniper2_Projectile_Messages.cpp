#include "Entity/PhysicalObject/Projectile/Sniper2_Projectile_Messages.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_ServerEntity_Projectile.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_ServerProjectile_GenericProjectile.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Asura_Message.h"

// RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance (guess: the macro and its name are ours)
#define SNIPER2_NETMSG_OFFSET(xDummy, xMember) (reinterpret_cast<unsigned int>(&(xDummy).xMember) - reinterpret_cast<unsigned int>(&(xDummy)))
























// match: 0x015C2E60
void Sniper2_Message_ProjectileClientUpdate::FillProjectile(const Sniper2_ServerEntity_Projectile *pxData)
{
    FillPhysical(pxData);
    m_uOwnerGuid = pxData->GetOwnerGuid();
    m_fScale = pxData->GetDamageMultiplier();
    m_bLaunched = pxData->IsLaunched();

    m_uBPType = pxData->GetBlueprintTypeHashID();
    m_uMyBP = pxData->GetBlueprintHashID();
}

// match: 0x015C3090
void Sniper2_Message_ProjectileClientUpdate::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    ASURA_ASSERT(usMsgID == ASURA_MSG_CLIENTUPDATE, "invalid msg ID");
    ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject(usMsgID, usEntityClassification), "already exists");
    unsigned char ucNumFields;
    ucNumFields = static_cast<unsigned char>(Sniper2_Message_ProjectileClientUpdate::GetNumFields());
    Asura_NetMsg *pxNetMsg;
    pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, 100);
    Sniper2_Message_ProjectileClientUpdate::RegisterFields(pxNetMsg);
    pxNetMsg->EndRegistration();
}
// match: 0x015C3290
void Sniper2_Message_ProjectileClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Sniper2_Message_ProjectileClientUpdate xDummy;
    Asura_Message_PhysicalObject_ClientUpdate::RegisterFields(pxNetMsg);

    pxNetMsg->RegisterField("m_uOwnerGuid", Asura_FieldType_uint, SNIPER2_NETMSG_OFFSET(xDummy, m_uOwnerGuid), 32, 1, Asura_Threshold_AnyChange, 0.0f);
    pxNetMsg->RegisterField("m_fScale", Asura_FieldType_float, SNIPER2_NETMSG_OFFSET(xDummy, m_fScale), 32, 1, Asura_Threshold_AnyChange, 0.0f);
    pxNetMsg->RegisterField("m_bLaunched", Asura_FieldType_char, SNIPER2_NETMSG_OFFSET(xDummy, m_bLaunched), 8, 1, Asura_Threshold_AnyChange, 0.0f);

    pxNetMsg->RegisterField("m_uBPType", Asura_FieldType_uint, SNIPER2_NETMSG_OFFSET(xDummy, m_uBPType), 32, 1, Asura_Threshold_AnyChange, 0.0f);
    pxNetMsg->RegisterField("m_uMyBP", Asura_FieldType_uint, SNIPER2_NETMSG_OFFSET(xDummy, m_uMyBP), 32, 1, Asura_Threshold_AnyChange, 0.0f);
}

// match: 0x015C3460
void Sniper2_Message_GenericProjectileClientUpdate::FillGenericProjectile(const Sniper2_ServerProjectile_GenericProjectile *pxData)
{
    FillProjectile(pxData);
    m_uTargetGuid = pxData->GetTargetGuid();
}

// match: 0x015C3510
void Sniper2_Message_GenericProjectileClientUpdate::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    ASURA_ASSERT(usMsgID == ASURA_MSG_CLIENTUPDATE, "invalid msg ID");
    ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject(usMsgID, usEntityClassification), "already exists");
    unsigned char ucNumFields;
    ucNumFields = static_cast<unsigned char>(Sniper2_Message_GenericProjectileClientUpdate::GetNumFields());
    Asura_NetMsg *pxNetMsg;
    pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, 104);
    Sniper2_Message_GenericProjectileClientUpdate::RegisterFields(pxNetMsg);
    pxNetMsg->EndRegistration();
}
// match: 0x015C3710
void Sniper2_Message_GenericProjectileClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Sniper2_Message_GenericProjectileClientUpdate xDummy;
    Sniper2_Message_ProjectileClientUpdate::RegisterFields(pxNetMsg);

    pxNetMsg->RegisterField("m_uTargetGuid", Asura_FieldType_Guid, SNIPER2_NETMSG_OFFSET(xDummy, m_uTargetGuid), 32, 1, Asura_Threshold_AnyChange, 0.0f);
}
