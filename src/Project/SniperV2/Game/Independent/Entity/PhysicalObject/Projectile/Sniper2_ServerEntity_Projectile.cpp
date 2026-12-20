#include "Sniper2_ServerEntity_Projectile.h"
#include "Core/Asura_Handle.h"
#include "Core/Asura_Timers.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_Projectile_Messages.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Physics/Asura_Physics_Object.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Core/Asura_Graph.h"
#include "Animation/Asura_Hierarchy.h"

// data: 0x01A355D0
static float dbg_fAfterHitTimerReset = 1.0f;






























// data: 0x01E64824
Asura_Hashed_List<Sniper2_ServerEntity_Projectile> Sniper2_ServerEntity_Projectile::s_xList(6, false);













// match: 0x015C3830
Sniper2_ServerEntity_Projectile::Sniper2_ServerEntity_Projectile(unsigned short usClassification, const unsigned int uGuid, const unsigned int uOwnerGuid)
    : Asura_Entity_Server(usClassification, uGuid)
    , Asura_ServerEntity_PhysicalObject(usClassification, ASURA_GUID_UNREGISTERED)
    , PARENT(usClassification, ASURA_GUID_UNREGISTERED)
    , m_fDamageMultiplier(1.0f)
    , m_bIsLaunched(false)
    , m_uLastHitGuid(0)
    , m_fTimeSinceLastHit(0.0f)
    , m_fTimer(1.0f)
{
    SetOwnerGuid(uOwnerGuid);

    m_pxDynamicObject = Asura_Physics_Object::Create(ASURA_PHYSICS_OBJECT_DYNAMIC);
    m_pxDynamicObject->SetIgnore(true);
    m_pxDynamicObject->SetAssociatedEntityGuid(GetGuid());

    if (m_uOwnerGuid != ASURA_GUID_UNREGISTERED)
    {
        const Sniper2_ServerEntity_PhysicalObject *pxServer = Sniper2_ServerEntity_PhysicalObject::FindEntity(m_uOwnerGuid);
        if (pxServer == NULL)
        {
            const Sniper2_ClientEntity_PhysicalObject *pxClient = Sniper2_ClientEntity_PhysicalObject::FindEntity(m_uOwnerGuid, true);
            if (pxClient == NULL)
            {



                ASURA_ASSERT(false, "Cannot find owner-entity when creating projectile.");
            } else {
                const int iHandle = pxClient->GetPhysicsObjectHandle();
                m_pxDynamicObject->SetHandleToIgnore(iHandle);
            }
        } else {
            const int iHandle = pxServer->GetPhysicsObjectHandle();
            m_pxDynamicObject->SetHandleToIgnore(iHandle);
        }
    }
    m_pxDynamicObject->SetCollisionGroups(4);
    m_pxDynamicObject->SetCollisionGroupsToCollideWith(0xFFFFFFFF);
    m_pxDynamicObject->SetFlagsOfPolysToIgnore(0x204);
    m_pxDynamicObject->SetReportEnvironmentCollisionFX(true);
    s_xList.AddToList(this, true);
}











// match: 0x015C3D40
Sniper2_ServerEntity_Projectile::~Sniper2_ServerEntity_Projectile()
{
    Asura_Physics_Object::Destroy(m_pxDynamicObject);
    m_pxDynamicObject = NULL;
    s_xList.RemoveFromList(this);
}





// match: 0x015C3EB0
void Sniper2_ServerEntity_Projectile::Update()
{
    PARENT::Update();

    m_fTimeSinceLastHit += Asura_Timers::GetGameTimeSlice();
    if (m_fTimeSinceLastHit > dbg_fAfterHitTimerReset)
    {
        m_uLastHitGuid = 0;
    }
}

















// match: 0x015C3F40
void Sniper2_ServerEntity_Projectile::Launch(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xVelocity, const unsigned int uGuidToIgnore, float fDamageMultiplier, float fTimer)
{
    m_bIsLaunched = true;

    const Sniper2_ServerEntity_PhysicalObject *pxServerToIgnore = Sniper2_ServerEntity_PhysicalObject::FindEntity(uGuidToIgnore);
    int iPhysicsHandleToIgnore = ASURA_INVALID_HANDLE;
    if (pxServerToIgnore != NULL && pxServerToIgnore->HasPhysicsObject())
    {
        iPhysicsHandleToIgnore = pxServerToIgnore->GetPhysicsObjectHandle();
    }
    else
    {
        const Sniper2_ClientEntity_PhysicalObject *pxClientToIgnore = Sniper2_ClientEntity_PhysicalObject::FindEntity(uGuidToIgnore, true);
        if (pxClientToIgnore != NULL)
        {
            iPhysicsHandleToIgnore = pxClientToIgnore->GetPhysicsObjectHandle();
        }
    }


    ASURA_ASSERT(uGuidToIgnore == ASURA_GUID_UNREGISTERED || iPhysicsHandleToIgnore != ASURA_INVALID_HANDLE, "Projectiles GUID to ignore is set but has no physics object at time of launch!");

    const unsigned int uParentGuid = GetParentGuid();
    if (uParentGuid != ASURA_GUID_UNREGISTERED)
    {
        UnlinkFromParent();
    }

    if (m_pxDynamicObject == NULL)
    {


        ASURA_ASSERT(m_pxDynamicObject, "Projectile being launched has a NULL dynamic object.");
        SetThisAndClientsAsDestroyed();
        return;
    }

    m_pxDynamicObject->SetPosition(xPosition);
    m_pxDynamicObject->SetOrientation(xOrientation, false);
    m_pxDynamicObject->ZeroAngularMomentum();
    m_pxDynamicObject->ZeroMomentum();
    m_pxDynamicObject->SetLinVelocity(xVelocity);
    m_pxDynamicObject->SetHandleToIgnore(iPhysicsHandleToIgnore);
    m_pxDynamicObject->SetFlagsOfPolysToIgnore(m_pxDynamicObject->GetFlagsOfPolysToIgnore() | 0x200);

    SetEntityActive(true);

    m_fDamageMultiplier = fDamageMultiplier;
    m_fTimer = fTimer;

    OnLaunch();
    MakeClientUpdateMessage();
}








// match: 0x015C4370
void Sniper2_ServerEntity_Projectile::MakeClientUpdateMessage()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_CLIENTUPDATE, sizeof(Sniper2_Message_ProjectileClientUpdate), GetClassification(), NULL);
    if (pxMessage != NULL)
    {
        Sniper2_Message_ProjectileClientUpdate *pxData = static_cast<Sniper2_Message_ProjectileClientUpdate *>(pxMessage->GetData());
        pxData->FillProjectile(this);
        Send(pxMessage, 2);
    }
}
