#include "Core/Sniper2_CollisionAvoidance_Controller.h"
#include "Core/Asura_Maths.h"
#include "Core/Axon_Brain.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Core/BrainTypes/Sniper2_Brain_Vehicle.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ClientEntity_Vehicle.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ServerEntity_Vehicle.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Physics/Asura_Physics_Broadphase.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
























































































































































































































































































































































































































































































































































// match: 0x0143F340
Sniper2_CollisionAvoider::Sniper2_CollisionAvoider()
    : m_xAABB(), m_xPassiveAvoidance(NULL), m_xActiveAvoidance(NULL)
{
}
// match: 0x0143F580
void Sniper2_CollisionAvoider::Update(const float fTimeslice)
{
    m_xPassiveAvoidance.Clear();

    UpdateBoundingBox();
    Asura_Physics_Broadphase_Query xQuery;

    xQuery.MakeQuery(m_xAABB, true, true, true, true);

    const Asura_Physics_Broadphase_Entry *pxCurrentEntry = xQuery.GetFirstEntry();
    while (pxCurrentEntry != NULL)
    {
        if (pxCurrentEntry->GetInstance())
        {
            if ((GetCollisionGroupsToCollideWith() & pxCurrentEntry->GetInstance()->GetCollisionGroups()) != 0u
                && !pxCurrentEntry->GetInstance()->GetIgnoreDynamicObjects()
                && !ShouldIgnoreHandle(pxCurrentEntry->GetInstance()->GetHandle()))
            {
                Sniper2_CollisionAvoider::AvoidanceData xData;
                xData.m_uEntity = pxCurrentEntry->GetInstance()->GetAssociatedEntityGuid();
                Asura_AVector3 xALinVel, xAAngVel;
                pxCurrentEntry->GetInstance()->GetVelocitiesOfBody(xALinVel, xAAngVel);
                xData.m_xVelocity = xALinVel;
                xData.m_xAABB = pxCurrentEntry->GetInstance()->GetBroadphaseAABB();
                xData.m_xOBB = Asura_OBB(pxCurrentEntry->GetInstance()->GetHalfExtents(), pxCurrentEntry->GetInstance()->GetCentreOfMass(), pxCurrentEntry->GetInstance()->GetOrientation());
                xData.m_bActor = pxCurrentEntry->GetInstance()->IsActor();
                xData.m_bMoveAsVehicle = pxCurrentEntry->GetInstance()->GetActorMoveAsVehicle();
                xData.m_bSphereStack = pxCurrentEntry->GetInstance()->GetCollisionProxy() == Asura_Physics_RigidBodyInstance::COLLISION_PROXY_SPHERESTACK;



                if (!xData.m_xVelocity.ApproximatelyEquals(Asura_Maths::ZeroVector3, 0.000001f))
                {
                    Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(xData.m_uEntity);
                    if (pxActor != NULL)
                    {
                        xData.m_xOBB = pxActor->GetCollisionAvoidanceOBB();
                        xData.m_xOBB.CalculateEnclosingAABB(xData.m_xAABB);
                    }
                }

                m_xPassiveAvoidance.PushBack(xData);
            }
        }

        pxCurrentEntry = pxCurrentEntry->GetNextEntry();
    }

    if (!m_xActiveAvoidance.IsEmpty())
    {
        Asura_Iterator_List<Asura_Collection_LinkedList<Sniper2_CollisionAvoider::AvoidanceData>,Sniper2_CollisionAvoider::AvoidanceData,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_CollisionAvoider::AvoidanceData> > xIt = m_xActiveAvoidance.BeginIteration();
        while (xIt.IsIterating())
        {



            Sniper2_ServerEntity_Vehicle *pxVehicleToAvoid = Sniper2_ServerEntity_Vehicle::FindEntity(xIt.GetData().m_uEntity);
            if (pxVehicleToAvoid != NULL)
            {
                xIt.GetData().m_xOBB = pxVehicleToAvoid->GetCollisionAvoidanceOBB();
            }
            xIt.Next();
        }
    }
}
// match: 0x0143FD40
void Sniper2_CollisionAvoider::RequestActiveAvoidance(const Sniper2_CollisionAvoider::AvoidanceData &xData)
{
    Asura_Iterator_List<Asura_Collection_LinkedList<Sniper2_CollisionAvoider::AvoidanceData>,Sniper2_CollisionAvoider::AvoidanceData,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_CollisionAvoider::AvoidanceData> > xIt = m_xActiveAvoidance.BeginIteration();
    while (!xIt.IsDone())
    {
        if (xIt.GetData().m_uEntity == xData.m_uEntity)
        {
            xIt.GetData().m_xAABB = xData.m_xAABB;
            xIt.GetData().m_xOBB = xData.m_xOBB;
            xIt.GetData().m_xVelocity = xData.m_xVelocity;
            return;
        }
        xIt.Next();
    }

    m_xActiveAvoidance.PushBack(xData);
}
// match: 0x0143FEA0
void Sniper2_CollisionAvoider::AvoidanceComplete(unsigned int uEntityAvoided)
{
    Asura_Iterator_List<Asura_Collection_LinkedList<Sniper2_CollisionAvoider::AvoidanceData>,Sniper2_CollisionAvoider::AvoidanceData,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_CollisionAvoider::AvoidanceData> > xIt = m_xActiveAvoidance.BeginIteration();
    while (!xIt.IsDone())
    {
        if (xIt.GetData().m_uEntity == uEntityAvoided)
        {
            m_xActiveAvoidance.Erase(xIt);
            return;
        }
    }
}

// match: 0x0143FF70
Sniper2_CollisionAvoider_Actor::Sniper2_CollisionAvoider_Actor()
    : m_pxBrain(NULL)
{
}
// match: 0x014400B0
void Sniper2_CollisionAvoider_Actor::Update(const float fTimeslice)
{
    if (m_pxBrain == NULL) return;

    Axon_PhysicsObjectData xData;
    m_pxBrain->GetPhysicsObjectData(xData);

    Sniper2_CollisionAvoider::Update(fTimeslice);





















}

// match: 0x014401E0
void Sniper2_CollisionAvoider_Actor::UpdateBoundingBox()
{
    m_xAABB.Zero();

    if (m_pxBrain == NULL) return;

    Asura_Vector_3 xPosition(Asura_Maths::ZeroVector3);
    m_pxBrain->GetPosition(xPosition, 0u);

    m_xAABB.Displace(xPosition);
    m_xAABB.Grow(8.0f);
}
// match: 0x014402F0
unsigned int Sniper2_CollisionAvoider_Actor::GetCollisionGroupsToCollideWith()
{
    unsigned int uGroups = Sniper2_CollisionAvoider::GetCollisionGroupsToCollideWith();
    if (m_pxBrain != NULL && m_pxBrain->GetActor().GetPhysicsObject())
    {
        uGroups = m_pxBrain->GetActor().GetPhysicsObject()->GetCollisionGroupsToCollideWith();
    }

    return uGroups;
}
// match: 0x014403E0
bool Sniper2_CollisionAvoider_Actor::ShouldIgnoreHandle(int iHandleToIgnore)
{
    if (m_pxBrain != NULL && m_pxBrain->GetActor().GetPhysicsObject())
    {
        if (m_pxBrain->GetActor().GetPhysicsObject()->GetHandleToIgnore() == iHandleToIgnore)
        {
            return true;
        }
    }

    return false;
}

// match: 0x01440480
Sniper2_CollisionAvoider_Vehicle::Sniper2_CollisionAvoider_Vehicle()
    : m_pxBrain(NULL)
{
}
// match: 0x014405C0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_CollisionAvoider_Vehicle::Update(const float fTimeslice) {
    if (m_pxBrain == NULL) return;


    if (m_pxBrain->GetOwnerVehicle()
        && m_pxBrain->GetOwnerVehicle()->GetMovementMode() == Sniper2_ClientEntity_Vehicle::MOVEMENT_MODE_MOVING
        && m_pxBrain->GetOwnerVehicle()->GetPhysicsObject())
    {
        Sniper2_CollisionAvoider::Update(fTimeslice);

        Asura_OBB xOBB(m_pxBrain->GetOwnerVehicle()->GetCollisionAvoidanceOBB());
        Asura_Bounding_Box xEnclosingAABB;

        xOBB.CalculateEnclosingAABB(xEnclosingAABB);



        Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_CollisionAvoider::AvoidanceData>,Sniper2_CollisionAvoider::AvoidanceData,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_CollisionAvoider::AvoidanceData> > xIt(m_xPassiveAvoidance.BeginIteration());
        while (xIt.IsIterating())
        {
            if (xEnclosingAABB.Intersects(xIt.GetData().m_xAABB) && xOBB.Intersects(Asura_OBB(xIt.GetData().m_xAABB)))
            {

                Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(xIt.GetData().m_uEntity);
                if (pxActor != NULL && pxActor->IsAIActor() && pxActor->GetProjectBrain())
                {
                    Sniper2_CollisionAvoider::AvoidanceData xOwnData;
                    xOwnData.m_uEntity = m_pxBrain->GetOwnerGuid();
                    Asura_Vector_3 xOwnVelocity;
                    m_pxBrain->GetVelocity(xOwnVelocity);
                    xOwnData.m_xVelocity = xOwnVelocity;
                    xOwnData.m_xAABB = xEnclosingAABB;
                    xOwnData.m_xOBB = xOBB;
                    xOwnData.m_bActor = false;
                    xOwnData.m_bMoveAsVehicle = true;
                    xOwnData.m_bSphereStack = false;

                    pxActor->GetProjectBrain()->RequestActiveCollisionAvoidance(xOwnData);
                }
            }
            xIt.Next();
        }
    }
}
// match: 0x01440C10
void Sniper2_CollisionAvoider_Vehicle::UpdateBoundingBox()
{
    m_xAABB.Zero();

    if (m_pxBrain == NULL) return;

    m_pxBrain->GetBoundingBox(m_xAABB);
    m_xAABB.Grow(20.0f);

    Asura_Vector_3 xPosition(Asura_Maths::ZeroVector3);
    m_pxBrain->GetPosition(xPosition, 0u);

    m_xAABB.Displace(xPosition);
}
// match: 0x01440D50
unsigned int Sniper2_CollisionAvoider_Vehicle::GetCollisionGroupsToCollideWith()
{
    unsigned int uGroups = Sniper2_CollisionAvoider::GetCollisionGroupsToCollideWith();
    if (m_pxBrain != NULL && m_pxBrain->GetOwnerVehicle() && m_pxBrain->GetOwnerVehicle()->GetPhysicsObject())
    {
        uGroups = m_pxBrain->GetOwnerVehicle()->GetPhysicsObject()->GetCollisionGroupsToCollideWith();
    }

    return uGroups;
}
// match: 0x01440E10
bool Sniper2_CollisionAvoider_Vehicle::ShouldIgnoreHandle(int iHandleToIgnore)
{
    if (m_pxBrain != NULL && m_pxBrain->GetOwnerVehicle() && m_pxBrain->GetOwnerVehicle()->GetPhysicsObject())
    {
        if (m_pxBrain->GetOwnerVehicle()->GetPhysicsObject()->GetHandleToIgnore() == iHandleToIgnore)
        {
            return true;
        }
    }

    return false;
}
