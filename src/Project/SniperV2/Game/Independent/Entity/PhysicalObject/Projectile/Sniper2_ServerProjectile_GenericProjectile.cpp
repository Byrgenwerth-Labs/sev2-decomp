#include "Sniper2_ServerProjectile_GenericProjectile.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/Damage/Sniper2_EntityDamage_Apply.h"
#include "Entity/Damage/Sniper2_EntityDamage_Message_ApplyToEnvironment.h"
#include "Entity/Damage/Sniper2_EntityDamage_RequestVictim.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Pickup/Sniper2_ServerEntity_Pickup.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_GenericProjectileData.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_Projectile_Messages.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Inventory/Items/Sniper2_InventoryItem_Projectile.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Sniper2_Inventory_Group.h"
#include "Inventory/Sniper2_Inventory_HashIDs.h"
#include "Inventory/Sniper2_Inventory_Item.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Network/Sniper2_MessageBuffer.h"
#include "Physics/Asura_Physics.h"
#include "Physics/Asura_Physics_CollisionReport.h"
#include "Physics/Asura_Physics_Object.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "SpecialFX/Sniper2_CollisionFX_System.h"

static const unsigned int g_uChunkVersion = 2;








































// data: 0x01E6487C
Asura_Hashed_List<Sniper2_ServerProjectile_GenericProjectile> Sniper2_ServerProjectile_GenericProjectile::s_xList(6, false);




// match: 0x015C4EC0
Sniper2_ServerProjectile_GenericProjectile::Sniper2_ServerProjectile_GenericProjectile(unsigned short usClassification, const unsigned int uGuid, const Sniper2_Message_CreateGenericProjectile *pxData, const unsigned int uFirerGuid)
    : Asura_Entity_Server(usClassification, uGuid)
    , Asura_ServerEntity_PhysicalObject(usClassification, ASURA_GUID_UNREGISTERED)
    , PARENT(usClassification, uGuid, uFirerGuid)
    , m_pxProjectileData(NULL)
    , m_uTargetGuid(ASURA_GUID_UNREGISTERED)
    , m_fTargetSeekingAngle(0.0f)
    , m_fTargetTurningPerSecond(0.0f)
    , m_fTargetBlindDistanceSq(400.0f)
    , m_fSelfDamageScale(1.0f)
    , m_bOrientToVelocity(true)
    , m_bReverseProjectile(false)
    , m_uPhysicsCounter(0)
    , m_bImpacted(false)
    , m_bIsDisarmed(false)
    , m_xLastCollisionNormal(0.0f, -1.0f, 0.0f)
    , m_fAge(0.0f)
{
    ASURA_ASSERT(pxData != NULL, "No Data");
    if (pxData != NULL)
    {


        SetBlueprintHashID(0);




        SetBlueprintTypeHashID(0);
    }


    Sniper2_ServerEntity_Actor *pxServerActor = Sniper2_ServerEntity_Actor::FindEntity(m_uOwnerGuid);
    if (pxServerActor != NULL)
    {
        if (pxServerActor->GetInventorySystem())
        {
            Sniper2_InventoryItem_Projectile *pxItem = static_cast<Sniper2_InventoryItem_Projectile *>(pxServerActor->GetInventorySystem()->GetItemByType(uSNIPER2_INVENTORY_GROUPHASH_ITEM, SNIPER2_INVENTORYITEMTYPE_PROJECTILE));
            if (pxItem != NULL)
            {
                pxItem->SetProjectileGuid(uGuid);
            }
        }


        SetAllegianceBPHashID(pxServerActor->GetAllegianceBPHashID());
    }


    s_xList.AddToList(this, true);
}
// match: 0x015C52D0
Sniper2_ServerProjectile_GenericProjectile::~Sniper2_ServerProjectile_GenericProjectile()
{
    s_xList.RemoveFromList(this);
}
// match: 0x015C53F0
Sniper2_ServerProjectile_GenericProjectile *Sniper2_ServerProjectile_GenericProjectile::Create(const Asura_Message *pxMsg)
{
    if (pxMsg != NULL)
    {
        return Create(static_cast<const Sniper2_Message_CreateGenericProjectile *>(pxMsg->GetData()), pxMsg->GetFromGuid());
    }
    else
    {
        return NULL;
    }
}
// match: 0x015C5460
void Sniper2_ServerProjectile_GenericProjectile::OnApplyDamage(const Sniper2_EntityDamage_ApplyToEntity &xDamage)
{
    Sniper2_ServerEntity_Projectile::OnApplyDamage(xDamage);
}

// match: 0x015C54C0
Sniper2_ServerProjectile_GenericProjectile *Sniper2_ServerProjectile_GenericProjectile::Create(const Sniper2_Message_CreateGenericProjectile *pxData, const unsigned int uFirerGuid)
{

    Sniper2_ServerProjectile_GenericProjectile *pxServer = new Sniper2_ServerProjectile_GenericProjectile(SNIPER2_ENTITYCLASS_GENERICPROJECTILE,
        Asura_Entity_System::GetCreatedByGameGuid(), pxData,
        uFirerGuid);

    pxServer->SetBlueprintHashes(uSNIPER2_BP_TYPE_DLC_INVENTORY, pxData->GetProjectileHash());

    pxServer->InitFromBlueprint();

    unsigned int uBPType = pxServer->GetBlueprintTypeHashID();
    unsigned int uBP = pxServer->GetBlueprintHashID();

    const Sniper2_GenericProjectileData *pxProjectileData = Sniper2_GenericProjectileData::GetDataByHash(pxServer->GetBlueprintHashID(), uBPType, uBP);
    if (pxData != NULL && pxProjectileData != NULL)
    {

        if (pxServer->m_pxDynamicObject != NULL && pxProjectileData->GetUseRenderMeshForCollisions())
        {
            pxServer->m_pxDynamicObject->SetFlagsOfPolysToIgnore(0x202);
        }
        if (pxData->GetLaunch())
        {
            Asura_Vector_3 xLaunchPos(pxData->GetPosition());
            Asura_Matrix_3x3 xOrientation;
            pxData->GetOrientation().ToMatrix(xOrientation);

            const float fMuzzleVel = pxProjectileData->GetMuzzleVelocity();
            Asura_Vector_3 xVelocity(0.0f, 0.0f, fMuzzleVel);
            xVelocity = xVelocity * xOrientation;


            if (pxServer->m_bReverseProjectile)
            {
                Asura_Vector_3 xFacing(0.0f, 0.0f, -1.0f);
                xFacing = xFacing * xOrientation;
                Asura_Maths::OrientationFromDirection(xOrientation, xFacing);
            }

            float fTimer = 0.0f;
            if (!pxData->GetExplodeImmediately())
            {
                fTimer = pxProjectileData->GetTimer();
            }

            pxServer->Launch(xLaunchPos, xOrientation, xVelocity, pxServer->m_uOwnerGuid, pxData->GetDamageScale(), fTimer);
        }
        else
        {
            pxServer->LinkToParent(pxServer->m_uOwnerGuid, pxProjectileData->GetLinkMarkerPoint(), false);
        }
    }

    return pxServer;
}





// match: 0x015C5BA0
// stop: relocation CRC only: xForcePos's guard is $S1 here, $S4 in the target; the units whose first guard is $S4 all read asura_camera.h, and no function the PDB records there has a guarded static
void Sniper2_ServerProjectile_GenericProjectile::Launch(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xVelocity, const unsigned int uGuidToIgnore, float fDamageMultiplier, float fTimer)
{
    Sniper2_ServerEntity_Projectile::Launch(xPosition, xOrientation, xVelocity, uGuidToIgnore, fDamageMultiplier, fTimer);

    if (!m_bOrientToVelocity && m_pxDynamicObject->GetRigidBodyInstance())
    {
        static Asura_AVector3 xForcePos(0.0f, -0.01f, 0.0f);
        Asura_Vector_3 xAngVelocity(((xForcePos ^ Asura_AVector3(xVelocity)) * m_pxDynamicObject->GetRigidBodyInstance()->GetInvInertiaTensorDiagonal()) / m_pxDynamicObject->GetInvMass(true));

        m_pxDynamicObject->SetAngVelocity(xAngVelocity);
    }

    m_uPhysicsCounter = Asura_Physics_System::GetPhysicsUpdateCount();
}



// match: 0x015C5EC0
void Sniper2_ServerProjectile_GenericProjectile::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{



    unsigned int uVersion; xStream >> uVersion;
    ASURA_ASSERT((uVersion <= g_uChunkVersion), "Unsupported chunk version");


    if (uVersion < 2)
    {

        bool bEmbedded; xStream >> bEmbedded;
    }


    Sniper2_ServerEntity_Projectile::ReadFromChunkStream(xStream);
}
// match: 0x015C6000
void Sniper2_ServerProjectile_GenericProjectile::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    xStream << g_uChunkVersion;


    Sniper2_ServerEntity_Projectile::WriteToChunkStream(xStream);
}
// match: 0x015C6070
void Sniper2_ServerProjectile_GenericProjectile::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    Sniper2_ServerEntity_Projectile::InitialiseFromBlueprint(xBlueprint);

    unsigned int uBPType = GetBlueprintTypeHashID();
    unsigned int uBP = GetBlueprintHashID();

    m_pxProjectileData = Sniper2_GenericProjectileData::GetDataByHash(uBP, uBPType, uBP);

    ASURA_ASSERT(m_pxProjectileData != NULL, "No projectile data!");
    if (m_pxProjectileData != NULL)
    {

        SetDestructible(true);

        ASURA_ASSERTF(m_pxProjectileData->GetSkin(), "Projectile %u has no skin", uBP);

        SetSkinID(m_pxProjectileData->GetSkin(), false);

        if (m_pxDynamicObject != NULL)
        {
            m_pxDynamicObject->SetCollisionProxy(m_pxProjectileData->GetCollisionProxy());
            m_pxDynamicObject->SetAxisConstraint(Asura_Physics_Object::AXIS_CONSTRAINT_NONE);
            m_pxDynamicObject->SetFeelsGravity(true);
            m_pxDynamicObject->SetInvMass(1.0f / m_pxProjectileData->GetMass());
            m_pxDynamicObject->SetGravityScale(m_pxProjectileData->GetGravityScale());
            m_pxDynamicObject->SetElasticity(m_pxProjectileData->GetElasticity());
            m_pxDynamicObject->SetFriction(m_pxProjectileData->GetFriction());
            m_pxDynamicObject->SetReportEnvironmentCollisions(true);
            m_pxDynamicObject->SetReportObjectCollisions(true);

            if (m_pxProjectileData->GetImpactType() == Sniper2_GenericProjectileData::IMPACT_NONE)
            {
                m_pxDynamicObject->SetIgnoreExternalControlObjects(false);
            }
        }
    }

    Asura_Value xValue;
    if (xBlueprint.GetParameterValueByHashID(0x652BB93E, xValue))
    {
        m_fTargetSeekingAngle = xValue.GetFloatValue();



        m_fTargetSeekingAngle = Asura_Maths::DegToRad(m_fTargetSeekingAngle * 0.5f);
    }

    if (xBlueprint.GetParameterValueByHashID(0xFB30FD98, xValue))
    {
        m_fTargetTurningPerSecond = xValue.GetFloatValue();
        m_fTargetTurningPerSecond = Asura_Maths::DegToRad(m_fTargetTurningPerSecond);
    }

    if (xBlueprint.GetParameterValueByHashID(0xBE6930AD, xValue))
    {
        m_fTargetBlindDistanceSq = xValue.GetFloatValue();


        m_fTargetBlindDistanceSq *= m_fTargetBlindDistanceSq;
    }

    if (xBlueprint.GetParameterValueByHashID(0xADD2DFF0, xValue))
    {
        m_fSelfDamageScale = xValue.GetFloatValue();
    }

    m_bOrientToVelocity = xBlueprint.GetParameterAsBool(uSNIPER2_BLUEPRINT_PARAM_PROJ_ORIENTTOVELOCITY, true);

    m_bReverseProjectile = xBlueprint.GetParameterAsBool(uSNIPER2_BLUEPRINT_PARAM_PROJ_REVERSEPROJECTILE, false);
}
// match: 0x015C68A0
void Sniper2_ServerProjectile_GenericProjectile::Update()
{

    Sniper2_ServerEntity_Projectile::Update();

    if (m_pxProjectileData == NULL)
    {
        return;
    }

    m_fAge += Asura_Timers::GetGameTimeSlice();


    SetTimer(Asura_Maths::Max<float>(GetTimer() - Asura_Timers::GetGameTimeSlice(), 0.0f));

    if (m_bOrientToVelocity && !IsDisarmed())
    {
        Asura_Vector_3 xVelocity(GetVelocity());
        if (xVelocity.MagnitudeSquared() > 0.1f)
        {
            if (m_bReverseProjectile)
            {
                xVelocity *= -1.0f;
            }
            m_pxDynamicObject->SetOrientationFromDir(xVelocity);
        }
    }


    if (GetParentGuid() == ASURA_GUID_UNREGISTERED && m_pxDynamicObject != NULL && !m_pxDynamicObject->IsAsleep())
    {
        const Asura_Physics_EnvironmentCollisionReport *pxEnvCollision = m_pxDynamicObject->GetEnvironmentCollisionReportList();
        while (pxEnvCollision != NULL)
        {
            OnImpact(Asura_Vector_3(pxEnvCollision->GetFaceNormal()));
            pxEnvCollision = pxEnvCollision->GetNextReport();
        }

        const Asura_Physics_ObjectCollisionReport *pxObjCollision = m_pxDynamicObject->GetObjectCollisionReportList();
        while (pxObjCollision != NULL)
        {
            OnObjImpact(pxObjCollision->GetEntityGuid(), pxObjCollision->GetPhysicsHandle());
            pxObjCollision = pxObjCollision->GetNextReport();
        }
    }

    if (IsDisarmed())
    {

        if (m_pxDynamicObject == NULL || m_pxDynamicObject->IsAsleep())
        {
            SetThisAndClientsAsDestroyed();
            if (m_pxProjectileData->GetPickupHash())
            {

                Sniper2_ServerEntity_Pickup::Create(Asura_Entity_System::GetCreatedByGameGuid(), GetPosition(), GetOrientation(), Asura_Maths::ZeroVector3, Asura_Maths::ZeroVector3, m_pxProjectileData->GetPickupHash(), 1, false, false);
            }
        }

    }

    else if (GetHealth() <= 0.0f || (IsLaunched() && GetTimer() <= 0.0f))
    {
        Explode();
    }


    if (Asura_Physics_System::GetPhysicsUpdateCount() > m_uPhysicsCounter)
    {
        m_uPhysicsCounter = Asura_Physics_System::GetPhysicsUpdateCount();
    }
}
// match: 0x015C70C0
void Sniper2_ServerProjectile_GenericProjectile::OnImpact(const Asura_Vector_3 &xImpactNormal)
{
    if (m_pxProjectileData == NULL)
    {
        return;
    }
    static float fFric = 0.9f;
    m_xLastCollisionNormal = xImpactNormal;


    switch (m_pxProjectileData->GetImpactType())
    {
    case Sniper2_GenericProjectileData::IMPACT_EXPLODE:
    {
        if (m_fAge > m_pxProjectileData->GetSafety() && !IsDisarmed())
        {
            Explode();
        }
        else
        {
            SetDisarmed(true);
        }

        break;
    }

    case Sniper2_GenericProjectileData::IMPACT_NONE:
    {
        break;
    }
    default:
    {
        ASURA_ASSERT(false, "Unhandled case");
    }
    }

    if (m_pxProjectileData != NULL && m_pxDynamicObject != NULL)
    {
        Asura_Vector_3 xLinVel;
        Asura_Vector_3 xAngVel;
        m_pxDynamicObject->GetVelocities(xLinVel, xAngVel);
        if (xLinVel.Magnitude() > m_pxProjectileData->GetMaxBounceVelocity())
        {
            xLinVel.Normalise();
            xLinVel *= m_pxProjectileData->GetMaxBounceVelocity();
            m_pxDynamicObject->SetVelocities(xLinVel, xAngVel);
        }
    }
}
// match: 0x015C7490
void Sniper2_ServerProjectile_GenericProjectile::OnObjImpact(unsigned int uImpacted, int iPhysicsHandle)
{
    if (m_pxProjectileData == NULL)
    {
        return;
    }

    if (uImpacted != ASURA_GUID_UNREGISTERED)
    {
        const Asura_Physics_RigidBodyInstance *pxRigidBody = Asura_Physics_RigidBodyInstance::GetInstancePointer(iPhysicsHandle);
        if (pxRigidBody != NULL)
        {
            Asura_Vector_3 xVictimPos(pxRigidBody->GetCentreOfMass());

            Asura_Vector_3 xDirection = xVictimPos - GetPosition();
            xDirection.Normalise();

            if (GetImpactDamageType())
            {
                const float fMaxImpulseStrength = m_pxProjectileData->GetImpactImpulseAtNearRange() * m_fDamageMultiplier;
                float fDamage = m_pxProjectileData->GetImpactDamageAtNearRange() * m_fDamageMultiplier;



                if (m_fAge <= m_pxProjectileData->GetSafety() || IsDisarmed())
                {
                    fDamage = 0.0f;
                }


                unsigned int uSurface = Sniper2_CollisionFX_System::GetSurfaceTypeHashFromEntity(uImpacted);


                float fTimeStamp = Asura_Timers::GetServerAbsoluteTime();
                int iBoneID = -1;
                Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(uImpacted);
                if (pxActor != NULL)
                {
                    iBoneID = 4;
                }


                Sniper2_EntityDamage_RequestVictim xDamage(m_pxProjectileData->GetImpactDamageType(),
                    GetBlueprintHashID(),
                    fDamage,
                    GetGuid(),
                    0,
                    fTimeStamp,
                    uImpacted,
                    GetPosition(),
                    xDirection,
                    -xDirection,
                    uSurface,
                    GetCFXHash(),
                    false, fMaxImpulseStrength, iBoneID, m_uOwnerGuid,
                    -1, false, -1,
                    false, false, false, false, 0);
                xDamage.Apply();
            }
            OnImpact(-xDirection);
        }
    }
}
// match: 0x015C7960
void Sniper2_ServerProjectile_GenericProjectile::Explode()
{
    if (m_pxProjectileData == NULL)
    {
        return;
    }
    if (GetParentGuid() != ASURA_GUID_UNREGISTERED)
    {
        const Sniper2_ServerEntity_Actor *pxOwner = Sniper2_ServerEntity_Actor::FindEntity(GetParentGuid());

        if (pxOwner != NULL && pxOwner->GetInventorySystem())
        {
            Sniper2_Inventory_Group *pxItemGroup = pxOwner->GetInventorySystem()->GetGroup(uSNIPER2_INVENTORY_GROUPHASH_ITEM);
            if (pxItemGroup != NULL)
            {
                Sniper2_Inventory_Item *pxCurrentItem = pxItemGroup->GetCurrentInventoryItem();
                if (pxCurrentItem != NULL)
                {
                    pxCurrentItem->RequestEndUsage(false, 3u);
                }
            }
        }
    }
    if (!IsDisarmed())
    {
        float fTimeStamp = Asura_Timers::GetServerAbsoluteTime();

        ASURA_ASSERTF(m_fDamageMultiplier <= 1.0f, "Sniper2_ServerProjectile_GenericProjectile::Explode - suspiciously high damage multiplier may create quite a force. 0x%x", GetBlueprintHashID());
        const float fMaxAmount = m_pxProjectileData->GetRadialDamageAtNearRange() * m_fDamageMultiplier;
        const float fMaxImpulseStrength = m_pxProjectileData->GetRadialImpulseAtNearRange() * m_fDamageMultiplier;
        const float fRadiusFor100PercentDamage = m_pxProjectileData->GetRadialNearRange();
        const float fRadiusFor0PercentDamage = m_pxProjectileData->GetRadialFarRange();

        unsigned int uDamageTicket = 0;
        if (Sniper2_ServerEntity_PlayerInfo::IsPlayer(m_uOwnerGuid))
        {
            uDamageTicket = Sniper2_MessageBuffer::TakeShotTicket();
        }


        Sniper2_EntityDamage_RequestRadial xDamage(GetPosition(),
            GetRadialDamageType(),
            GetBlueprintHashID(),
            GetGuid(),
            0,
            fTimeStamp,
            fMaxAmount,
            fMaxImpulseStrength,
            GetGuid(),
            fRadiusFor100PercentDamage,
            fRadiusFor0PercentDamage,
            true,
            0,
            m_uOwnerGuid,
            false,
            uDamageTicket);
        xDamage.Apply();

        if (m_pxProjectileData->GetExplosionFX())
        {
            Asura_Vector_3 xDirection(0.0f, -1.0f, 0.0f);
            Sniper2_EntityDamage_ApplyToEnvironment xEnvDamage(m_pxProjectileData->GetRadialDamageType(),
                m_pxProjectileData->GetProjectileHash(),
                100.0f,
                GetGuid(),
                Asura_Timers::GetServerAbsoluteTime(),
                GetPosition(),
                xDirection,
                m_xLastCollisionNormal,
                0,
                0,
                m_pxProjectileData->GetExplosionFX(),
                m_uOwnerGuid,
                m_pxProjectileData->GetCameraShakeHash());

            Sniper2_Message_EntityDamage_ApplyToEnvironment::Send(xEnvDamage, m_uOwnerGuid, 8u, 0.0f, 0u);
        }
    }

    SetThisAndClientsAsDestroyed();
}
// match: 0x015C8570
void Sniper2_ServerProjectile_GenericProjectile::SetDisarmed(bool bDisarmed)
{
    m_bIsDisarmed = bDisarmed;
    if (m_pxDynamicObject != NULL)
    {
        m_pxDynamicObject->SetOnlyCollideWithEnvironmentAndStaticObjects(true);
        m_pxDynamicObject->SetGravityScale(1.0f);
    }
}
// match: 0x015C8620
void Sniper2_ServerProjectile_GenericProjectile::MakeClientUpdateMessage()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_CLIENTUPDATE, sizeof(Sniper2_Message_GenericProjectileClientUpdate), GetClassification(), NULL);

    if (pxMessage != NULL)
    {

        Sniper2_Message_GenericProjectileClientUpdate *pxData = static_cast<Sniper2_Message_GenericProjectileClientUpdate *>(pxMessage->GetData());
        pxData->FillGenericProjectile(this);


        Send(pxMessage, 2);
    }
}
// match: 0x015C8700
unsigned int Sniper2_ServerProjectile_GenericProjectile::GetImpactDamageType() const
{
    return m_pxProjectileData->GetImpactDamageType();
}
// match: 0x015C8760
unsigned int Sniper2_ServerProjectile_GenericProjectile::GetRadialDamageType() const
{
    return m_pxProjectileData->GetRadialDamageType();
}
// match: 0x015C87C0
bool Sniper2_ServerProjectile_GenericProjectile::IsAvoidedByAI() const
{
    return m_pxProjectileData != NULL && m_pxProjectileData->GetAvoidedByAI();
}
// match: 0x015C88B0
bool Sniper2_ServerProjectile_GenericProjectile::IsForwardPredictedByAI() const
{
    return m_pxProjectileData != NULL && m_pxProjectileData->GetForwardPredictedByAI();
}
// match: 0x015C89A0
void Sniper2_ServerProjectile_GenericProjectile::SetBlueprintHashes(unsigned int uBPType, unsigned int uBP)
{
    SetBlueprintTypeHashID(uBPType);
    SetBlueprintHashID(uBP);
}
