#include "Entity/PhysicalObject/Vehicle/Sniper2_ServerEntity_Vehicle.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ClientEntity_Vehicle.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_Vehicle_Messages.h"
#include "Entity/PhysicalObject/Vehicle/Tank/Sniper2_ClientVehicle_Tank.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves_AI.h"
#include "Entity/PhysicalObject/Asura_PhysicalObject_BrainInterface.h"
#include "Entity/Container/Sniper2_ServerEntity_Container.h"
#include "Entity/Damage/Sniper2_EntityDamage_RequestVictim.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_DismountPassengers.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_StopVehicle.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Actor/Sniper2_Actor_PhysicsObjectHandler.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/Sniper2_Knowledge_System_Actor.h"
#include "Knowledge/Sniper2_Knowledge_System_Vehicle.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Vision_Actor.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_Assert.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Physics/Asura_Physics_Object.h"
#include "Physics/Asura_Physics_CollisionReport.h"
#include "Physics/Sniper2_Collision_Descriptor.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Core/Axon_Messages.h"



// data: 0x01A35A74
static float dbg_fOverLoadTimeout = 3.0f;
// data: 0x01A35A78
static float dbg_fGravityScale = 5.0f;

// data: 0x01E64B40
Sniper2_ServerEntity_Vehicle::DismountScheme Sniper2_ServerEntity_Vehicle::s_xSchemeBack[6];
// data: 0x01E64B10
Sniper2_ServerEntity_Vehicle::DismountScheme Sniper2_ServerEntity_Vehicle::s_xSchemeLeft1[6];
// data: 0x01E64AE0
Sniper2_ServerEntity_Vehicle::DismountScheme Sniper2_ServerEntity_Vehicle::s_xSchemeRight1[6];
// data: 0x01E64AB0
Sniper2_ServerEntity_Vehicle::DismountScheme Sniper2_ServerEntity_Vehicle::s_xSchemeLeft2[6];
// data: 0x01E64A80
Sniper2_ServerEntity_Vehicle::DismountScheme Sniper2_ServerEntity_Vehicle::s_xSchemeRight2[6];





// data: 0x01E64B88
Asura_Hashed_List<Sniper2_ServerEntity_Vehicle> Sniper2_ServerEntity_Vehicle::s_xList(2, false);
// data: 0x01E64B9C
static Asura_Collision_Box g_xDefaultCollBox(-4.3f, 4.3f, -4.8f, 0.0f, -4.3f, 4.3f);






















// match: 0x015D8E70
void Sniper2_ServerEntity_Vehicle::InitialisePassengerDismountShcemes()
{


    s_xSchemeBack[0].m_uPassengerIndex = BACK_PASSENGER_06;
    s_xSchemeBack[0].m_uDismountDirection = DISMOUNT_DIRECTION_BACK;
    s_xSchemeBack[1].m_uPassengerIndex = BACK_PASSENGER_03;
    s_xSchemeBack[1].m_uDismountDirection = DISMOUNT_DIRECTION_BACK;
    s_xSchemeBack[2].m_uPassengerIndex = BACK_PASSENGER_05;
    s_xSchemeBack[2].m_uDismountDirection = DISMOUNT_DIRECTION_BACK;
    s_xSchemeBack[3].m_uPassengerIndex = BACK_PASSENGER_02;
    s_xSchemeBack[3].m_uDismountDirection = DISMOUNT_DIRECTION_BACK;
    s_xSchemeBack[4].m_uPassengerIndex = BACK_PASSENGER_04;
    s_xSchemeBack[4].m_uDismountDirection = DISMOUNT_DIRECTION_BACK;
    s_xSchemeBack[5].m_uPassengerIndex = BACK_PASSENGER_01;
    s_xSchemeBack[5].m_uDismountDirection = DISMOUNT_DIRECTION_BACK;



    s_xSchemeLeft1[0].m_uPassengerIndex = BACK_PASSENGER_06;
    s_xSchemeLeft1[0].m_uDismountDirection = DISMOUNT_DIRECTION_BACK;
    s_xSchemeLeft1[1].m_uPassengerIndex = BACK_PASSENGER_03;
    s_xSchemeLeft1[1].m_uDismountDirection = DISMOUNT_DIRECTION_BACK;
    s_xSchemeLeft1[2].m_uPassengerIndex = BACK_PASSENGER_05;
    s_xSchemeLeft1[2].m_uDismountDirection = DISMOUNT_DIRECTION_BACK;
    s_xSchemeLeft1[3].m_uPassengerIndex = BACK_PASSENGER_02;
    s_xSchemeLeft1[3].m_uDismountDirection = DISMOUNT_DIRECTION_LEFT_NEAR;
    s_xSchemeLeft1[4].m_uPassengerIndex = BACK_PASSENGER_04;
    s_xSchemeLeft1[4].m_uDismountDirection = DISMOUNT_DIRECTION_BACK;
    s_xSchemeLeft1[5].m_uPassengerIndex = BACK_PASSENGER_01;
    s_xSchemeLeft1[5].m_uDismountDirection = DISMOUNT_DIRECTION_LEFT_NEAR;



    s_xSchemeRight1[0].m_uPassengerIndex = BACK_PASSENGER_06;
    s_xSchemeRight1[0].m_uDismountDirection = DISMOUNT_DIRECTION_BACK;
    s_xSchemeRight1[1].m_uPassengerIndex = BACK_PASSENGER_03;
    s_xSchemeRight1[1].m_uDismountDirection = DISMOUNT_DIRECTION_BACK;
    s_xSchemeRight1[2].m_uPassengerIndex = BACK_PASSENGER_02;
    s_xSchemeRight1[2].m_uDismountDirection = DISMOUNT_DIRECTION_BACK;
    s_xSchemeRight1[3].m_uPassengerIndex = BACK_PASSENGER_05;
    s_xSchemeRight1[3].m_uDismountDirection = DISMOUNT_DIRECTION_RIGHT_NEAR;
    s_xSchemeRight1[4].m_uPassengerIndex = BACK_PASSENGER_01;
    s_xSchemeRight1[4].m_uDismountDirection = DISMOUNT_DIRECTION_BACK;
    s_xSchemeRight1[5].m_uPassengerIndex = BACK_PASSENGER_04;
    s_xSchemeRight1[5].m_uDismountDirection = DISMOUNT_DIRECTION_RIGHT_NEAR;



    s_xSchemeLeft2[0].m_uPassengerIndex = BACK_PASSENGER_06;
    s_xSchemeLeft2[0].m_uDismountDirection = DISMOUNT_DIRECTION_BACK;
    s_xSchemeLeft2[1].m_uPassengerIndex = BACK_PASSENGER_03;
    s_xSchemeLeft2[1].m_uDismountDirection = DISMOUNT_DIRECTION_BACK;
    s_xSchemeLeft2[2].m_uPassengerIndex = BACK_PASSENGER_05;
    s_xSchemeLeft2[2].m_uDismountDirection = DISMOUNT_DIRECTION_RIGHT_NEAR;
    s_xSchemeLeft2[3].m_uPassengerIndex = BACK_PASSENGER_02;
    s_xSchemeLeft2[3].m_uDismountDirection = DISMOUNT_DIRECTION_LEFT_OPPOSITE;
    s_xSchemeLeft2[4].m_uPassengerIndex = BACK_PASSENGER_04;
    s_xSchemeLeft2[4].m_uDismountDirection = DISMOUNT_DIRECTION_RIGHT_NEAR;
    s_xSchemeLeft2[5].m_uPassengerIndex = BACK_PASSENGER_01;
    s_xSchemeLeft2[5].m_uDismountDirection = DISMOUNT_DIRECTION_LEFT_OPPOSITE;



    s_xSchemeRight2[0].m_uPassengerIndex = BACK_PASSENGER_06;
    s_xSchemeRight2[0].m_uDismountDirection = DISMOUNT_DIRECTION_BACK;
    s_xSchemeRight2[1].m_uPassengerIndex = BACK_PASSENGER_03;
    s_xSchemeRight2[1].m_uDismountDirection = DISMOUNT_DIRECTION_BACK;
    s_xSchemeRight2[2].m_uPassengerIndex = BACK_PASSENGER_02;
    s_xSchemeRight2[2].m_uDismountDirection = DISMOUNT_DIRECTION_RIGHT_NEAR;
    s_xSchemeRight2[3].m_uPassengerIndex = BACK_PASSENGER_05;
    s_xSchemeRight2[3].m_uDismountDirection = DISMOUNT_DIRECTION_RIGHT_OPPOSITE;
    s_xSchemeRight2[4].m_uPassengerIndex = BACK_PASSENGER_01;
    s_xSchemeRight2[4].m_uDismountDirection = DISMOUNT_DIRECTION_RIGHT_NEAR;
    s_xSchemeRight2[5].m_uPassengerIndex = BACK_PASSENGER_04;
    s_xSchemeRight2[5].m_uDismountDirection = DISMOUNT_DIRECTION_RIGHT_OPPOSITE;
}




















// match: 0x015D9190
Sniper2_ServerEntity_Vehicle::Sniper2_ServerEntity_Vehicle(unsigned short usClassification, unsigned int uGUID)
    : Asura_Entity_Server(usClassification, uGUID), Asura_ServerEntity_PhysicalObject(usClassification, ASURA_GUID_UNREGISTERED), PARENT(usClassification, uGUID), m_eMovementState(0u), m_bIsDestroyed(false), m_bWaypointLinksBlocked(false), m_bReAddActors(false), m_bDismountThreatStatusChecked(false)
    , m_pxCurrentDismountScheme(NULL), m_uCurrentDismountIndex(0u), m_fDismountTimer(0.0f), m_bHasCanvas(false), m_bDismountStarted(false), m_bDismountResume(false), m_uWheelsDestroyedFlags(0u), m_xCollisionAvoidanceOBB(0.0f), m_fBehaviourVelocity(0.0f), m_uDestroyedVehicleContainerGuid(ASURA_GUID_UNREGISTERED)
{
    SetupPhysics();

    for (unsigned int u = 0; u < MAX_PASSENGERS; ++u)
    {
        m_auPassengers[u] = ASURA_GUID_UNREGISTERED;
        m_abPassengersToDismount[u] = false;
        m_abPassengersToldToDismount[u] = false;
    }

    s_xList.AddToList(this, true);
}


// match: 0x015D9820
Sniper2_ServerEntity_Vehicle::~Sniper2_ServerEntity_Vehicle()
{
    s_xList.RemoveFromList(this);
}


// match: 0x015D9950
void Sniper2_ServerEntity_Vehicle::SetupPhysics()
{
    m_pxDynamicObject = Asura_Physics_Object::Create(ASURA_PHYSICS_OBJECT_ACTOR);

    if (m_pxDynamicObject != NULL)
    {
        m_pxDynamicObject->SetCollisionObject(&g_xDefaultCollBox);
        m_pxDynamicObject->SetIgnore(true);
        m_pxDynamicObject->SetAxisConstraint(Asura_Physics_Object::AXIS_CONSTRAINT_NONE);
        m_pxDynamicObject->SetCollisionProxy(Sniper2_Actor_PhysicsObjectHandler::GetActorCollisionProxy(GetClassification(), false));
        m_pxDynamicObject->SetAssociatedEntityGuid(GetGuid());
        m_pxDynamicObject->SetActorsShouldSlideOffMe(true);
        m_pxDynamicObject->SetFlagsOfPolysToIgnore(0x104);
        m_pxDynamicObject->SetGravityScale(dbg_fGravityScale);
        m_pxDynamicObject->SetActorsDontPushMe(true);
        m_pxDynamicObject->SetActorDontPushActors(false);
        m_pxDynamicObject->SetCollisionGroups(2u);
        m_pxDynamicObject->SetCollisionGroupsToCollideWith(0xFFFFFFE7u);
        m_pxDynamicObject->SetInvMass(0.00001f);
        m_pxDynamicObject->SetActorMoveAsVehicle(true);
        m_pxDynamicObject->SetReportObjectCollisions(true);
    }





    else
    {
        ASURA_ASSERTF(false, "Sniper2_ServerEntity_Vehicle::SetupPhysics() - Physics Object Creation Failed.");
    }
}


// match: 0x015D9C60
void Sniper2_ServerEntity_Vehicle::ShutDownPhysics()
{
    m_xPosition = GetPosition();
    m_xOrientation = GetOrientation();

    if (m_pxDynamicObject != NULL)
    {
        Asura_Physics_Object::Destroy(m_pxDynamicObject);
        m_pxDynamicObject = NULL;
    }
}


// match: 0x015D9D90
void Sniper2_ServerEntity_Vehicle::PreDestructionShutdown()
{
    if (m_pxDynamicObject != NULL)
    {
        Asura_Physics_Object::Destroy(m_pxDynamicObject);
        m_pxDynamicObject = NULL;
    }

    for (unsigned int u = 0; u < MAX_PASSENGERS; ++u)
    {
        if (m_auPassengers[u] != ASURA_GUID_UNREGISTERED)
        {
            Sniper2_ServerEntity_Actor *pxPassenger = Sniper2_ServerEntity_Actor::FindEntity(m_auPassengers[u]);

            if (pxPassenger)
            {
                pxPassenger->UnlinkFromParent();
                pxPassenger->SetAsDestroyed();
            }
        }
    }

    Asura_ServerEntity_PhysicalObject::PreDestructionShutdown();
}


// match: 0x015D9F20
void Sniper2_ServerEntity_Vehicle::OnEntityActivate()
{
    Sniper2_ServerEntity_PhysicalObject::OnEntityActivate();

    for (unsigned int uPassengerIndex = 0; uPassengerIndex < MAX_PASSENGERS; ++uPassengerIndex)
    {
        if (m_auPassengers[uPassengerIndex] != ASURA_GUID_UNREGISTERED)
        {
            Sniper2_ServerEntity_Actor *pxPassenger = Sniper2_ServerEntity_Actor::FindEntity(m_auPassengers[uPassengerIndex]);

            if (pxPassenger)
            {
                Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_ACTIVATE, 0u, 0, NULL);
                pxMessage->SetToGuid(pxPassenger->GetGuid());
                pxMessage->SetFromGuid(GetGuid());
                pxPassenger->HandleMessage(pxMessage);
                Asura_Network::DestroyMessage(pxMessage);
                m_bReAddActors = true;
            }
        }
    }
}


// match: 0x015DA0B0
void Sniper2_ServerEntity_Vehicle::OnEntityDeactivate()
{
    for (unsigned int u = 0; u < MAX_PASSENGERS; ++u)
    {
        if (m_auPassengers[u] != ASURA_GUID_UNREGISTERED)
        {
            Sniper2_ServerEntity_Actor *pxPassenger = Sniper2_ServerEntity_Actor::FindEntity(m_auPassengers[u]);

            if (pxPassenger)
            {
                Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_DEACTIVATE, 0u, 0, NULL);
                pxMessage->SetToGuid(pxPassenger->GetGuid());
                pxMessage->SetFromGuid(GetGuid());
                pxPassenger->HandleMessage(pxMessage);
                Asura_Network::DestroyMessage(pxMessage);
                pxPassenger->UnlinkFromParent();
            }
        }
    }

    Sniper2_ServerEntity_PhysicalObject::OnEntityDeactivate();
}


// match: 0x015DA250
void Sniper2_ServerEntity_Vehicle::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    Sniper2_ServerEntity_PhysicalObject::InitialiseFromBlueprint(xBlueprint);

    SetDestructible(xBlueprint.GetParameterAsBool(uSNIPER2_BP_PARAM_DESTRUCTIBLE, false));
    SetMaxHealth(xBlueprint.GetParameterAsFloat(uSNIPER2_BP_PARAM_MAX_HEALTH, 1000.0f));
    SetHealth(GetMaxHealth());
    m_bHasCanvas = xBlueprint.GetParameterAsBool(uSNIPER2_BP_PARAM_HAS_CANVAS, false);
}


// match: 0x015DA390
void Sniper2_ServerEntity_Vehicle::MakeDead()
{

    Sniper2_ServerEntity_PhysicalObject::MakeDead();
}


// match: 0x015DA3F0
void Sniper2_ServerEntity_Vehicle::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion = 0u;

    xStream >> uVersion;

    Sniper2_ServerEntity_PhysicalObject::ReadFromChunkStream(xStream);

    if (uVersion >= 3u)
    {
        xStream >> m_bIsDestroyed;
    }

    if (uVersion >= 4u)
    {
        xStream >> m_bDismountResume;
    }

    if (uVersion >= 5u)
    {
        xStream >> m_uWheelsDestroyedFlags;
    }

    if (uVersion >= 6u)
    {
        xStream >> m_uDestroyedVehicleContainerGuid;
    }

    if (m_pxDynamicObject == NULL && !m_bIsDestroyed)
    {
        SetupPhysics();
    }
    else if (m_bIsDestroyed && m_pxDynamicObject != NULL)
    {
        ShutDownPhysics();
    }

    if (m_pxDynamicObject != NULL)
    {
        const Sniper2_Collision_Descriptor *pxCollDesc = GetDefaultCollisionDescriptor();
        if (pxCollDesc)
        {
            const Asura_Collision_Object *pxCollObj = pxCollDesc->GetCollisionBox();

            ASURA_ASSERT(pxCollObj, "Actor has no default collision object, physics won't be set up");
            if (pxCollObj)
            {
                m_pxDynamicObject->SetCollisionObject(pxCollObj);
            }
        }
    }
}


// match: 0x015DA690
void Sniper2_ServerEntity_Vehicle::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << CURRENT_VEHICLE_CHUNK_VERSION;

    Sniper2_ServerEntity_PhysicalObject::WriteToChunkStream(xStream);

    xStream << m_bIsDestroyed;

    xStream << m_bDismountStarted;

    xStream << m_uWheelsDestroyedFlags;

    xStream << m_uDestroyedVehicleContainerGuid;
}


// match: 0x015DA750
void Sniper2_ServerEntity_Vehicle::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    Sniper2_ServerEntity_PhysicalObject::WriteToClientCreateStream(xStream);

    xStream << m_bIsDestroyed;
    xStream << m_uWheelsDestroyedFlags;
}


// match: 0x015DA7E0
void Sniper2_ServerEntity_Vehicle::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformClients)
{
    Sniper2_ServerEntity_PhysicalObject::TeleportTo(xPosition, xOrientation, bInformClients);

    m_bWaypointLinksBlocked = false;
    BlockLinks(false);
}


// match: 0x015DA880
void Sniper2_ServerEntity_Vehicle::Update()
{
    Sniper2_ServerEntity_PhysicalObject::Update();


    if (!m_bIsDestroyed)
    {

        if (GetBehaviourVelocity() == 0.0f && GetMovementMode() == 0)
        {
            if (!m_bWaypointLinksBlocked)
            {
                m_bWaypointLinksBlocked = true;
                SetBlockWaypointLinksFlag(true);
                InitialiseWaypointLinkBlockCalculations();
                CalculateWaypointLinkBlocks();
                BlockLinks(true);
                ShutdownWaypointLinkBlockCalculations();
            }
        }
        else
        {

            if (m_bWaypointLinksBlocked)
            {
                m_bWaypointLinksBlocked = false;
                BlockLinks(false);
            }
        }
    }

    if (m_bReAddActors)
    {
        Sniper2_ClientEntity_Vehicle *pxClient = Sniper2_ClientEntity_Vehicle::FindEntity(GetGuid());


        if (pxClient)
        {
            for (unsigned int uPassengerIndex = 0; uPassengerIndex < MAX_PASSENGERS; ++uPassengerIndex)
            {
                if (m_auPassengers[uPassengerIndex] != ASURA_GUID_UNREGISTERED)
                {
                    Sniper2_ServerEntity_Actor *pxPassenger = Sniper2_ServerEntity_Actor::FindEntity(m_auPassengers[uPassengerIndex]);

                    if (pxPassenger)
                    {
                        ReAddPassenger(pxPassenger, uPassengerIndex);
                    }
                }
            }

            m_bReAddActors = false;
        }
    }


    if (!IsVehicleDestroyed())
    {
        DismountPassengers();
    }

    if (m_bDismountResume)
    {
        DismountAllPassengers();
    }

    FillCollisionAvoidanceData();

    ProcessCollisions();

    if (m_pxDynamicObject)
    {
        m_pxDynamicObject->SetOrientation(GetOrientation(), false);
        m_pxDynamicObject->SetFeelsGravity(true);
        m_pxDynamicObject->SetPosition(GetPosition());
    }
}


// match: 0x015DAD10
void Sniper2_ServerEntity_Vehicle::ProcessCollisions()
{
    if (GetBrain() == NULL || GetBlueprint() == NULL)
    {
        return;
    }

    if (m_bIsDestroyed)
    {
        return;
    }

    if (m_pxDynamicObject == NULL)
    {
        return;
    }

    const Asura_Collision_Object *pxCollObj = m_pxDynamicObject->GetCollisionObject();

    if (!pxCollObj)
    {
        return;
    }

    const Asura_Physics_ObjectCollisionReport *pxCollisionReports = m_pxDynamicObject->GetObjectCollisionReportList();

    if (pxCollisionReports == NULL)
    {
        return;
    }

    if (GetBehaviourVelocity() < 0.5f)
    {
        return;
    }

    const Asura_Bounding_Box &xBB = pxCollObj->GetBoundingBox();

    Asura_Vector_3 xExtents = xBB.CalculateExtents();

    float fHalfX = xExtents.x * 0.5f;
    float fHalfZ = xExtents.z * 0.5f;

    Asura_Vector_3 xCentre = xBB.CalculateCentre();
    Asura_Vector_3 xCorner(xCentre);
    xCorner.x += fHalfX;
    xCorner.z += fHalfZ;

    Asura_Vector_3 xDirToCorner1 = xCorner - xCentre;
    xDirToCorner1.Normalise();

    Asura_Vector_3 xDirToCorner3(xDirToCorner1);
    xDirToCorner3.z = -xDirToCorner3.z;

    Asura_Vector_3 xFwd = GetOrientation().GetColumn2();
    xFwd.Normalise();

    Asura_Vector_3 xLeft = GetOrientation().GetColumn1();
    xLeft.Normalise();

    xDirToCorner1 = xDirToCorner1 * GetOrientation();
    xDirToCorner3 = xDirToCorner3 * GetOrientation();
    xCentre = xCentre * GetOrientation();
    xCentre += GetPosition();

    float fDotFwdCorner1 = xFwd * xDirToCorner1;
    float fDotFwdCorner3 = xFwd * xDirToCorner3;

    while (pxCollisionReports)
    {
        Sniper2_ServerEntity_Actor *pxEntity = Sniper2_ServerEntity_Actor::FindEntity(pxCollisionReports->GetEntityGuid());


        if (pxEntity && pxEntity->GetParentGuid() != GetGuid())
        {
            Asura_Vector_3 xDirToActor = pxEntity->GetPosition() - GetPosition();
            xDirToActor.Normalise();

            float fDot = xFwd * xDirToActor;

            Asura_Vector_3 xChest;
            pxEntity->GetChestPosition(xChest, false);

            if (fDot >= fDotFwdCorner1)
            {
                Sniper2_EntityDamage_RequestVictim xNewDamage(0u,
                    0u,
                    1000.0f,
                    GetGuid(),
                    0u,
                    Asura_Timers::GetServerAbsoluteTime(),
                    pxEntity->GetGuid(),
                    xChest,
                    xDirToActor,
                    Asura_Vector_3(0.0f, 1.0f, 0.0f),
                    0u, 0u,
                    false, 5.0f,
                    -1, ASURA_GUID_UNREGISTERED,
                    -1, false,
                    -1,
                    false, false, false, false, 0u);

                pxEntity->TakeDamageExtended(xNewDamage, true, true);
            }
            else if (fDot <= fDotFwdCorner1 && fDot >= fDotFwdCorner3)
            {

                float fMaxHealth = pxEntity->GetMaxHealth();
                float fMaxVelocity = GetBlueprint()->GetParameterAsFloat(uSNIPER2_BP_PARAM_MAX_VELOCITY, 15.0f);

                float fVelocity = Asura_Maths::Max<float>(GetBehaviourVelocity(), fMaxVelocity);

                float fPercentageOfMaxHealthToDoAsDamage = fVelocity / fMaxVelocity;
                float fDamage = fMaxHealth * fPercentageOfMaxHealthToDoAsDamage * 0.03f;

                Sniper2_EntityDamage_RequestVictim xNewDamage(0u, 0u,
                    fDamage,
                    GetGuid(),
                    0u,
                    Asura_Timers::GetServerAbsoluteTime(),
                    pxEntity->GetGuid(),
                    xChest,
                    xDirToActor,
                    Asura_Vector_3(0.0f, 1.0f, 0.0f),
                    0u, 0u,
                    false, 5.0f,
                    -1, ASURA_GUID_UNREGISTERED,
                    -1, false,
                    -1,
                    false, false, false, false, 0u);

                pxEntity->TakeDamageExtended(xNewDamage, false, true);
            }
        }

        pxCollisionReports = pxCollisionReports->GetNextReport();
    }
}


// match: 0x015DB940
bool Sniper2_ServerEntity_Vehicle::IsAPassenger(const unsigned int uGuid) const
{
    for (unsigned int uPassengerIndex = 0; uPassengerIndex < MAX_PASSENGERS; ++uPassengerIndex)
    {
        if (m_auPassengers[uPassengerIndex] == uGuid)
        {
            return true;
        }
    }

    return false;
}
// match: 0x015DB9C0
unsigned int Sniper2_ServerEntity_Vehicle::CountPassengers() const
{
    unsigned int uPassengerCount = 0u;
    for (unsigned int uPassengerIndex = 0; uPassengerIndex < MAX_PASSENGERS; ++uPassengerIndex)
    {
        if (m_auPassengers[uPassengerIndex] != ASURA_GUID_UNREGISTERED)
        {
            uPassengerCount += 1;
        }
    }

    return uPassengerCount;
}


// match: 0x015DBA50
void Sniper2_ServerEntity_Vehicle::DismountPassengers()
{





    if (GetClassification() == SNIPER2_ENTITYCLASS_TRUCK)
    {
        DismountDriverAndFrontPassenger();
        DismountOtherPassengers();
    }
    else if (GetClassification() == SNIPER2_ENTITYCLASS_PASSENGERCAR)
    {
        DismountCarPassengers();
    }
}


// match: 0x015DBB10
void Sniper2_ServerEntity_Vehicle::DismountCarPassengers()
{
    for (unsigned int u = 0; u < 4; ++u)
    {
        if (m_abPassengersToDismount[u] == true)
        {
            if (m_auPassengers[u] != ASURA_GUID_UNREGISTERED && !m_abPassengersToldToDismount[u])
            {
                Sniper2_ClientEntity_Actor *pxPassenger = Sniper2_ClientEntity_Actor::FindEntity(m_auPassengers[u]);

                if (pxPassenger && pxPassenger->GetMovementSystem() && !pxPassenger->IsDead())
                {
                    const Asura_Move *pxMove = pxPassenger->GetMovementSystem()->GetCurrentMove();

                    if (pxMove && pxMove->GetHash() != Sniper2_Move_VehiclePassengerDismount::GetStaticHash())
                    {
                        bool bHasKnowledge = false;

                        Sniper2_Brain_Vehicle *pxVehicleBrain = static_cast<Sniper2_Brain_Vehicle *>(GetBrain());

                        if (pxVehicleBrain && pxVehicleBrain->GetBestTruckKnowledge()->GetGuid() != ASURA_GUID_UNREGISTERED)
                        {
                            Sniper2_ServerEntity_Actor *pxServerPassenger = Sniper2_ServerEntity_Actor::FindEntity(m_auPassengers[u]);

                            if (pxServerPassenger)
                            {
                                Axon_Project_Brain *pxPassengerBrain = static_cast<Axon_Project_Brain *>(pxServerPassenger->GetBrain());

                                if (pxPassengerBrain)
                                {
                                    Sniper2_Sense_Vision_Actor *pxVisionSense = pxPassengerBrain->GetActorKnowledgeSystem()->GetActorVisionSense();

                                    if (pxVisionSense)
                                    {
                                        Sniper2_Knowledge *pxKnowledge = pxVehicleBrain->GetBestTruckKnowledge();

                                        pxVisionSense->AddNewKnowledgeToList(pxKnowledge);
                                        bHasKnowledge = true;
                                    }
                                }
                            }
                        }


                        Asura_Blueprint *pxPassengerBP = GetPassengerBP(u);

                        if (pxPassengerBP)
                        {
                            unsigned int uAnimHashID = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_ANIM_DISMOUNT, 0u);
                            unsigned int uMarkerHashID = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_MARKER_POINT_DISMOUNTED, 0u);

                            if (uAnimHashID && uMarkerHashID)
                            {
                                Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_PASSENGER_DISMOUNT, sizeof(Sniper2_Message_Passenger_Dismount), 0, NULL);

                                if (pxMessage)
                                {
                                    Sniper2_Message_Passenger_Dismount *pxMsgData = static_cast<Sniper2_Message_Passenger_Dismount *>(pxMessage->GetData());

                                    if (pxMsgData)
                                    {
                                        pxMsgData->m_uDismountAnim = uAnimHashID;
                                        pxMessage->SetToGuid(pxPassenger->GetGuid());
                                        pxMessage->SetFromGuid(GetGuid());
                                    }
                                    Asura_Network::Send(pxMessage, true, true);
                                }

                                if (u == PASSENGER_DRIVER)
                                {
                                    PassengerIsDismounting(bHasKnowledge, true, false);
                                }
                                else if (u == FRONT_PASSENGER)
                                {
                                    PassengerIsDismounting(bHasKnowledge, false, false);
                                }
                                else if (u == BACK_PASSENGER_01)
                                {
                                    PassengerIsDismounting(bHasKnowledge, true, true);
                                }
                                else if (u == BACK_PASSENGER_02)
                                {
                                    PassengerIsDismounting(bHasKnowledge, false, true);
                                }

                                m_abPassengersToldToDismount[u] = true;
                            }
                        }
                    }
                }
            }
        }
    }
}


// match: 0x015DBF80
void Sniper2_ServerEntity_Vehicle::DismountOtherPassengers()
{

    bool bPassengerWantsToGetOff = false;

    for (unsigned int u = BACK_PASSENGER_01; u < MAX_PASSENGERS; ++u)
    {
        if (m_abPassengersToDismount[u] == true)
        {
            bPassengerWantsToGetOff = true;
        }
    }

    if (!bPassengerWantsToGetOff)
    {
        return;
    }


















    if (!m_bDismountThreatStatusChecked)
    {
        bool bHasThreat = false;
        bool bThreatIsToTheLeft = true;

        Sniper2_Brain_Vehicle *pxBrain = static_cast<Sniper2_Brain_Vehicle *>(GetBrain());

        if (pxBrain)
        {
            if (GetClassification() == SNIPER2_ENTITYCLASS_TRUCK)
            {
                if (pxBrain->GetBestTruckKnowledge()->GetGuid() != ASURA_GUID_UNREGISTERED)
                {
                    bHasThreat = true;

                    Asura_Matrix_3x3 xOri(GetOrientation());
                    Asura_Vector_3 xOurLeft = xOri.GetColumn0();
                    Asura_Vector_3 xThreatPos(pxBrain->GetBestTruckKnowledge()->m_xPosition);
                    Asura_Vector_3 xDirToAimPoint = xThreatPos - GetPosition();
                    float fDistOrigToPlane = 0.0f;
                    float fDistToPlane = 0.0f;

                    xDirToAimPoint.Normalise();
                    fDistOrigToPlane = xOurLeft * GetPosition();
                    fDistToPlane = fDistOrigToPlane - (xOurLeft * xThreatPos);


                    if (fDistToPlane <= 0.0f)
                    {
                        bThreatIsToTheLeft = false;
                    }
                    else
                    {
                        bThreatIsToTheLeft = true;
                    }
                }
            }
        }

        if (bHasThreat && bThreatIsToTheLeft && !m_bHasCanvas)
        {
            if (Asura_Random::GetFloat(0.0f, 1.0f) > 0.5f)
            {

                m_pxCurrentDismountScheme = s_xSchemeLeft1;
            }
            else
            {
                m_pxCurrentDismountScheme = s_xSchemeLeft2;
            }
        }
        else if (bHasThreat && !bThreatIsToTheLeft && !m_bHasCanvas)
        {
            if (Asura_Random::GetFloat(0.0f, 1.0f) > 0.5f)
            {

                m_pxCurrentDismountScheme = s_xSchemeRight1;
            }
            else
            {
                m_pxCurrentDismountScheme = s_xSchemeRight2;
            }
        }

        else
        {

            m_pxCurrentDismountScheme = s_xSchemeBack;
        }

        m_bDismountThreatStatusChecked = true;
    }
    else
    {
        DismountOtherPassenger();
    }
}


// match: 0x015DC3F0
void Sniper2_ServerEntity_Vehicle::DismountOtherPassenger()
{
    unsigned int uPassengerToDismount = m_pxCurrentDismountScheme[m_uCurrentDismountIndex].m_uPassengerIndex;
    bool bIndexIncremented = false;

    if (m_auPassengers[uPassengerToDismount] == ASURA_GUID_UNREGISTERED)
    {
        m_uCurrentDismountIndex += 1;

        if (m_uCurrentDismountIndex > 5)
        {
            m_uCurrentDismountIndex = 5;
        }

        if (m_uCurrentDismountIndex < 6)
        {
            uPassengerToDismount = m_pxCurrentDismountScheme[m_uCurrentDismountIndex].m_uPassengerIndex;
            bIndexIncremented = true;
        }
    }

    if (m_fDismountTimer != 0.0f)
    {
        if (m_fDismountTimer < 0.0f)
        {
            if (!bIndexIncremented)
            {
                m_uCurrentDismountIndex += 1;
            }

            if (m_uCurrentDismountIndex > 5)
            {
                m_uCurrentDismountIndex = 5;
                m_fDismountTimer = Asura_Random::GetFloat(0.2f, 0.5f) + 0.8f;
            }

            if (m_uCurrentDismountIndex < 6)
            {
                uPassengerToDismount = m_pxCurrentDismountScheme[m_uCurrentDismountIndex].m_uPassengerIndex;
            }
        }

        m_fDismountTimer -= Asura_Timers::GetGameTimeSlice() * Asura_Timers::GetGameTimeScale();
    }

    if (m_fDismountTimer <= 0.0f)
    {
        if (m_abPassengersToDismount[uPassengerToDismount] == true)
        {
            if (m_auPassengers[uPassengerToDismount] != ASURA_GUID_UNREGISTERED && !m_abPassengersToldToDismount[uPassengerToDismount])
            {

                Sniper2_ServerEntity_Actor *pxServerPassenger = Sniper2_ServerEntity_Actor::FindEntity(m_auPassengers[uPassengerToDismount]);

                if (pxServerPassenger && !pxServerPassenger->IsDead())
                {
                    RemovePassenger(pxServerPassenger->GetGuid());
                    pxServerPassenger->ClearVehiclePassengerFlag();
                    pxServerPassenger->UnlinkFromParent();
                    pxServerPassenger->SetPhysicsObjectHandleToIgnore(GetPhysicsObjectHandle());

                    Sniper2_ClientEntity_Actor *pxPassenger = Sniper2_ClientEntity_Actor::FindEntity(m_auPassengers[uPassengerToDismount]);

                    if (pxPassenger && pxPassenger->GetMovementSystem())
                    {
                        const Asura_Move *pxMove = pxPassenger->GetMovementSystem()->GetCurrentMove();

                        if (pxMove && pxMove->GetHash() != Sniper2_Move_VehiclePassengerDismount::GetStaticHash())
                        {
                            bool bHasKnowledge = false;

                            Sniper2_Brain_Vehicle *pxVehicleBrain = static_cast<Sniper2_Brain_Vehicle *>(GetBrain());

                            if (pxVehicleBrain && pxVehicleBrain->GetBestTruckKnowledge()->GetGuid() != ASURA_GUID_UNREGISTERED)
                            {
                                Axon_Project_Brain *pxPassengerBrain = static_cast<Axon_Project_Brain *>(pxServerPassenger->GetBrain());

                                if (pxPassengerBrain)
                                {
                                    Sniper2_Sense_Vision_Actor *pxVisionSense = pxPassengerBrain->GetActorKnowledgeSystem()->GetActorVisionSense();

                                    if (pxVisionSense)
                                    {
                                        Sniper2_Knowledge *pxKnowledge = pxVehicleBrain->GetBestTruckKnowledge();

                                        pxVisionSense->AddNewKnowledgeToList(pxKnowledge);
                                        bHasKnowledge = true;
                                    }
                                }
                            }

                            Asura_Blueprint *pxPassengerBP = GetPassengerBP(uPassengerToDismount);

                            if (pxPassengerBP)
                            {
                                switch (m_pxCurrentDismountScheme[m_uCurrentDismountIndex].m_uDismountDirection)
                                {
                                case DISMOUNT_DIRECTION_BACK:
                                {
                                    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_TROOPER_DISMOUNT_BACK, sizeof(Sniper2_Message_Trooper_Dismount_Back), 0, NULL);

                                    if (pxMessage)
                                    {
                                        Sniper2_Message_Trooper_Dismount_Back *pxMsgData = static_cast<Sniper2_Message_Trooper_Dismount_Back *>(pxMessage->GetData());

                                        unsigned int uRandomLanding = Asura_Random::GetIntU(0, 6);
                                        unsigned int uRandomJump = Asura_Random::GetIntU(0, 1);

                                        pxMsgData->m_uStandAnim = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_TROOPER_ANIM_STAND, 0u);
                                        pxMsgData->m_uWalkAnim = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_TROOPER_ANIM_WALK, 0u);
                                        pxMsgData->m_uJumpAnim = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_TROOPER_ANIM_EXIT_BACK_1 + uRandomJump, 0u);
                                        pxMsgData->m_uLandAnim = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_TROOPER_ANIM_EXIT_LAND_1 + uRandomLanding, 0u);
                                        pxMsgData->m_uWalkToMarkerHash = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_MARKER_POINT_DISMOUNT_BACK_WALKTO, 0u);
                                        pxMsgData->m_uExitMarkerHash = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_MARKER_POINT_DISMOUNT_BACK, 0u);

                                        pxMessage->SetToGuid(pxPassenger->GetGuid());
                                        pxMessage->SetFromGuid(GetGuid());

                                        Asura_Network::Send(pxMessage, true, true);
                                    }
                                }
                                    break;

                                case DISMOUNT_DIRECTION_LEFT_NEAR:
                                case DISMOUNT_DIRECTION_RIGHT_NEAR:
                                {
                                    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_TROOPER_DISMOUNT_SIDE, sizeof(Sniper2_Message_Trooper_Dismount_Side), 0, NULL);

                                    if (pxMessage)
                                    {
                                        Sniper2_Message_Trooper_Dismount_Side *pxMsgData = static_cast<Sniper2_Message_Trooper_Dismount_Side *>(pxMessage->GetData());

                                        unsigned int uRandomLanding = Asura_Random::GetIntU(0, 6);
                                        unsigned int uRandomJump = Asura_Random::GetIntU(0, 2);

                                        pxMsgData->m_uJumpAnim = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_TROOPER_ANIM_EXIT_OVER_BEHIND_1 + uRandomJump, 0u);
                                        pxMsgData->m_uLandAnim = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_TROOPER_ANIM_EXIT_LAND_1 + uRandomLanding, 0u);
                                        pxMsgData->m_uExitMarkerHash = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_MARKER_POINT_DISMOUNTED, 0u);

                                        pxMessage->SetToGuid(pxPassenger->GetGuid());
                                        pxMessage->SetFromGuid(GetGuid());

                                        Asura_Network::Send(pxMessage, true, true);
                                    }
                                }
                                    break;

                                case DISMOUNT_DIRECTION_LEFT_OPPOSITE:
                                case DISMOUNT_DIRECTION_RIGHT_OPPOSITE:
                                {
                                    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_TROOPER_DISMOUNT_SIDE, sizeof(Sniper2_Message_Trooper_Dismount_Side), 0, NULL);

                                    if (pxMessage)
                                    {
                                        Sniper2_Message_Trooper_Dismount_Side *pxMsgData = static_cast<Sniper2_Message_Trooper_Dismount_Side *>(pxMessage->GetData());

                                        unsigned int uRandomLanding = Asura_Random::GetIntU(0, 6);
                                        unsigned int uRandomJump = Asura_Random::GetIntU(0, 1);


                                        pxMsgData->m_uJumpAnim = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_TROOPER_ANIM_EXIT_OVER_AHEAD_1 + uRandomJump, 0u);
                                        pxMsgData->m_uLandAnim = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_TROOPER_ANIM_EXIT_LAND_1 + uRandomLanding, 0u);
                                        pxMsgData->m_uExitMarkerHash = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_MARKER_POINT_DISMOUNTED_OPPOSITE, 0u);

                                        pxMessage->SetToGuid(pxPassenger->GetGuid());
                                        pxMessage->SetFromGuid(GetGuid());

                                        Asura_Network::Send(pxMessage, true, true);
                                    }
                                }
                                }




                                m_abPassengersToldToDismount[uPassengerToDismount] = true;

                                if (m_uCurrentDismountIndex < 5)
                                {
                                    const DismountDirection eDirection = m_pxCurrentDismountScheme[m_uCurrentDismountIndex + 1].m_uDismountDirection;

                                    if (eDirection == DISMOUNT_DIRECTION_LEFT_NEAR || eDirection == DISMOUNT_DIRECTION_RIGHT_NEAR)
                                    {
                                        m_fDismountTimer = Asura_Random::GetFloat(1.0f, 1.4f);
                                        return;
                                    }
                                }

                                m_fDismountTimer = Asura_Random::GetFloat(0.6f, 1.5f);
                            }
                        }
                    }
                }
            }
        }
    }
}


// match: 0x015DCE40
void Sniper2_ServerEntity_Vehicle::DismountDriverAndFrontPassenger()
{
    for (unsigned int u = 0; u < BACK_PASSENGER_01; ++u)
    {
        if (m_abPassengersToDismount[u] == true)
        {
            if (m_auPassengers[u] != ASURA_GUID_UNREGISTERED && !m_abPassengersToldToDismount[u])
            {
                Sniper2_ClientEntity_Actor *pxPassenger = Sniper2_ClientEntity_Actor::FindEntity(m_auPassengers[u]);

                if (pxPassenger && pxPassenger->GetMovementSystem() && !pxPassenger->IsDead())
                {
                    const Asura_Move *pxMove = pxPassenger->GetMovementSystem()->GetCurrentMove();

                    if (pxMove && pxMove->GetHash() != Sniper2_Move_VehiclePassengerDismount::GetStaticHash())
                    {
                        bool bHasKnowledge = false;

                        Sniper2_Brain_Vehicle *pxVehicleBrain = static_cast<Sniper2_Brain_Vehicle *>(GetBrain());

                        if (pxVehicleBrain && pxVehicleBrain->GetBestTruckKnowledge()->GetGuid() != ASURA_GUID_UNREGISTERED)
                        {
                            Sniper2_ServerEntity_Actor *pxServerPassenger = Sniper2_ServerEntity_Actor::FindEntity(m_auPassengers[u]);

                            if (pxServerPassenger)
                            {
                                Axon_Project_Brain *pxPassengerBrain = static_cast<Axon_Project_Brain *>(pxServerPassenger->GetBrain());

                                if (pxPassengerBrain)
                                {
                                    Sniper2_Sense_Vision_Actor *pxVisionSense = pxPassengerBrain->GetActorKnowledgeSystem()->GetActorVisionSense();

                                    if (pxVisionSense)
                                    {
                                        Sniper2_Knowledge *pxKnowledge = pxVehicleBrain->GetBestTruckKnowledge();

                                        pxVisionSense->AddNewKnowledgeToList(pxKnowledge);
                                        bHasKnowledge = true;
                                    }
                                }
                            }
                        }


                        Asura_Blueprint *pxPassengerBP = GetPassengerBP(u);

                        if (pxPassengerBP)
                        {
                            unsigned int uAnimHashID = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_ANIM_DISMOUNT, 0u);
                            unsigned int uFastAnimHashID = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_FAST_ANIM_DISMOUNT, 0u);
                            unsigned int uMarkerHashID = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_MARKER_POINT_DISMOUNTED, 0u);

                            if (uAnimHashID && uMarkerHashID && uFastAnimHashID)
                            {
                                Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_PASSENGER_DISMOUNT, sizeof(Sniper2_Message_Passenger_Dismount), 0, NULL);

                                if (pxMessage)
                                {
                                    Sniper2_Message_Passenger_Dismount *pxMsgData = static_cast<Sniper2_Message_Passenger_Dismount *>(pxMessage->GetData());

                                    if (pxMsgData)
                                    {
                                        if (bHasKnowledge)
                                        {
                                            pxMsgData->m_uDismountAnim = uFastAnimHashID;
                                        }
                                        else
                                        {
                                            pxMsgData->m_uDismountAnim = uAnimHashID;
                                        }

                                        pxMessage->SetToGuid(pxPassenger->GetGuid());
                                        pxMessage->SetFromGuid(GetGuid());
                                    }
                                    Asura_Network::Send(pxMessage, true, true);
                                }

                                if (u == PASSENGER_DRIVER)
                                {
                                    DriverIsDismounting(bHasKnowledge);
                                }
                                else
                                {
                                    FrontPassengerIsDismounting(bHasKnowledge);
                                }

                                m_abPassengersToldToDismount[u] = true;
                            }
                        }
                    }
                }
            }
        }
    }
}


// match: 0x015DD290
Asura_Blueprint *Sniper2_ServerEntity_Vehicle::GetPassengerBP(unsigned int uPassengerIndex)
{
    Asura_Blueprint *pxVehicleBP = GetBlueprint();

    if (pxVehicleBP)
    {
        unsigned int uPassengersLoadoutBP = pxVehicleBP->GetParameterAsHash(uSNIPER2_BP_PARAM_VEHICLE_PASSENGERS_BP, 0u);

        if (uPassengersLoadoutBP)
        {
            Asura_Blueprint *pxPassengerLoadoutBP = Asura_Blueprint_System::GetBlueprintByHashID(uSNIPER2_BP_TYPE_VEHICLE, uPassengersLoadoutBP);

            if (pxPassengerLoadoutBP)
            {
                unsigned int uPassengerBPHash = pxPassengerLoadoutBP->GetParameterAsHash(uSNIPER2_BP_PARAM_PASSENGERS_01 + uPassengerIndex, 0u);

                if (uPassengerBPHash)
                {
                    Asura_Blueprint *pxPassengerBP = Asura_Blueprint_System::GetBlueprintByHashID(uSNIPER2_BP_TYPE_VEHICLE, uPassengerBPHash);

                    return pxPassengerBP;
                }
            }
        }
    }

    return NULL;
}


// match: 0x015DD380
void Sniper2_ServerEntity_Vehicle::UpdateMovement()
{


}


// match: 0x015DD3C0
bool Sniper2_ServerEntity_Vehicle::HandleMessage(const Asura_Message *pxMessage)
{
    if (m_bIsDestroyed && m_uDestroyedVehicleContainerGuid != ASURA_GUID_UNREGISTERED)
    {
        Asura_Network::Forward(pxMessage, m_uDestroyedVehicleContainerGuid, GetGuid(), true, true);
    }

    switch (pxMessage->GetMsgID())
    {
    case ASURA_MSG_MOVE_START:
    case ASURA_MSG_MOVE_ABORT:
    {
        Asura_Network::Forward(pxMessage, 2u, GetGuid(), true, true);
        return true;
        break;
    }
    case SNIPER2_MSGID_SET_TARGETING_PRIORITY:
    case SNIPER2_MSGID_START_VEHICLE:
    case SNIPER2_MSGID_STOP_VEHICLE:
    case SNIPER2_MSGID_SHOOTATTARGET:
    case SNIPER2_MSGID_FIRE_TANK_GUN:
    case SNIPER2_MSGID_STOP_AT_NODE:
    case SNIPER2_MSGID_SET_VEHICLE_MAX_SPEED:
    case SNIPER2_MSGID_VEHICLE_FORCE_LINK_TO_TAKE:
    case SNIPER2_MSGID_VEHICLE_CAN_STOP:
    case SNIPER2_MSGID_VEHICLE_CANT_STOP:
    {
        if (GetBrain())
        {
            GetBrain()->DoHandleMessage(pxMessage);
        }
        return true;

        break;
    }
    case SNIPER2_MSGID_DISMOUNT_PASSENGERS:
    {
        if (!m_bDismountStarted)
        {
            const Sniper2_Message_DismountPassengers *pxMsgData = static_cast<const Sniper2_Message_DismountPassengers *>(pxMessage->GetData());

            if (pxMsgData)
            {
                bool bPassengersToDismount[MAX_PASSENGERS];

                bool bShouldDismount = pxMsgData->GetDismountAllPassengers();



                for (unsigned int u = 0; u < MAX_PASSENGERS; ++u)
                {
                    bPassengersToDismount[u] = bShouldDismount;
                }

                if (!bShouldDismount)
                {
                    for (unsigned int u = 0; u < MAX_PASSENGERS; ++u)
                    {
                        if (pxMsgData->GetDismountPassengerX(u + 1))
                        {
                            bPassengersToDismount[u] = true;
                        }
                    }
                }

                m_bDismountStarted = true;
                SetPassengersToDismount(bPassengersToDismount);
            }
        }

        return true;
        break;
    }

    default:
        return Sniper2_ServerEntity_PhysicalObject::HandleMessage(pxMessage);
    }

}


// match: 0x015DD820
void Sniper2_ServerEntity_Vehicle::SetPassengersToDismount(bool *bPassengersTodismount)
{
    Asura_Blueprint *pxVehicleBlueprint = GetBlueprint();

    if (pxVehicleBlueprint == NULL)
    {
        return;
    }

    unsigned int uPassengersBPHash = pxVehicleBlueprint->GetParameterAsHash(uSNIPER2_BP_PARAM_VEHICLE_PASSENGERS_BP, 0u);

    if (uPassengersBPHash == 0)
    {
        return;
    }

    Asura_Blueprint *pxVehiclePassengersBP = Asura_Blueprint_System::GetBlueprintByHashID(uSNIPER2_BP_TYPE_VEHICLE, uPassengersBPHash);

    if (pxVehiclePassengersBP == NULL)
    {
        return;
    }

    for (unsigned int u = 0; u < MAX_PASSENGERS; ++u)
    {
        if (bPassengersTodismount[u] && m_auPassengers[u] != ASURA_GUID_UNREGISTERED)
        {
            if (!m_abPassengersToDismount[u])
            {
                unsigned int uGuidToDismount = m_auPassengers[u];

                Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(uGuidToDismount);

                if (pxActor && pxActor->GetHealth() > 0.0f)
                {
                    Asura_Blueprint *pxPassengerBP = GetPassengerBP(u);

                    if (pxPassengerBP)
                    {
                        unsigned int uDismountMarkerPointHash = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_MARKER_POINT_DISMOUNTED, 0u);

                        if (uDismountMarkerPointHash)
                        {
                            Asura_Vector_3 xDismountPosition;
                            Asura_Matrix_3x3 xDismountOrientation;

                            if (GetWorldSpaceMarkerPoint(uDismountMarkerPointHash, &xDismountPosition, &xDismountOrientation))
                            {

                                if (GetClassification() == SNIPER2_ENTITYCLASS_TRUCK)
                                {
                                    if (u == PASSENGER_DRIVER || u == FRONT_PASSENGER)
                                    {
                                        RemovePassenger(uGuidToDismount);
                                        pxActor->ClearVehiclePassengerFlag();
                                        pxActor->UnlinkFromParent();
                                        pxActor->SetPhysicsObjectHandleToIgnore(GetPhysicsObjectHandle());
                                    }
                                }
                                else
                                {
                                    RemovePassenger(uGuidToDismount);
                                    pxActor->ClearVehiclePassengerFlag();
                                    pxActor->UnlinkFromParent();
                                    pxActor->SetPhysicsObjectHandleToIgnore(GetPhysicsObjectHandle());
                                }

                                m_abPassengersToDismount[u] = true;
                            }
                        }
                    }
                }
            }
        }
    }
}


// match: 0x015DDC10
void Sniper2_ServerEntity_Vehicle::MakeClientUpdateMessage()
{
    Sniper2_Message_Vehicle_ClientUpdate xData;
    Asura_Message *pxMsg = Asura_Network::CreateMessage(ASURA_MSG_CLIENTUPDATE, sizeof(Sniper2_Message_Vehicle_ClientUpdate), GetClassification(), &xData);
    if (pxMsg == NULL)
    {
        return;
    }

    xData.FillVehicle(*this);

    Send(pxMsg, 2u);
}

// match: 0x015DDDE0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Axon_Brain *Sniper2_ServerEntity_Vehicle::CreateBrain()
{
    SetBrainInterface(new Asura_PhysicalObject_BrainInterface(*this));
    if (GetBrainInterface())
    {
        return new Sniper2_Brain_Vehicle(*GetBrainInterface());
    }

    return NULL;
}


// match: 0x015DDFA0
void Sniper2_ServerEntity_Vehicle::PostLoadInitialise()
{
    Asura_ServerEntity_PhysicalObject::PostLoadInitialise();

    if (m_bIsDestroyed)
    {
        SetBrainActive(false);
    }
}


// match: 0x015DE040
const Sniper2_Collision_Descriptor *Sniper2_ServerEntity_Vehicle::GetDefaultCollisionDescriptor()
{
    Asura_Blueprint *pxBlueprint = GetBlueprint();

    if (!pxBlueprint)
    {
        return NULL;
    }

    unsigned int uCollisionBPHash = pxBlueprint->GetParameterAsHash(uSNIPER2_BLUEPRINT_PARAM_COLLISION_BLUEPRINT, 0u);

    const Sniper2_Collision_Descriptor *pxCollDesc = Sniper2_Collision_Descriptor::GetDataByHash(uCollisionBPHash);
    return pxCollDesc;
}


// match: 0x015DE0E0
void Sniper2_ServerEntity_Vehicle::GetSurfaceNormalOurPosition(Asura_Vector_3 &xSurfaceNormal)
{





    Asura_LOS_InputData xInputData(GetPosition() + Asura_Vector_3(0.0f, -0.5f, 0.0f), Asura_Vector_3(0.0f, 1.0f, 0.0f), 0, 1.0f, false, 4);

    const Asura_LOS_OutputData *pxOutputData = Asura_LOS::TestAgainstEnvironment(&xInputData);
    xSurfaceNormal = pxOutputData->m_xNormal;
}


// match: 0x015DE250
void Sniper2_ServerEntity_Vehicle::FillCollisionAvoidanceData()
{

    Asura_AVector3 xPosition;
    Asura_Vector_3 xPos(GetPosition());


    Asura_AMatrix3x3 xOrientation;
    Asura_Matrix_3x3 xOri(GetOrientation());
    xOrientation.FromMat3(xOri);


    Asura_Bounding_Box xBB;
    const Asura_Bounding_Box *pxBB = GetBB();
    if (pxBB) { xBB = *pxBB; }

    xBB.Scale(Asura_Vector_3(1.3f, 1.3f, 1.0f));


    float fDistanceToExtendBB = 0.0f;
    if (GetMovementMode() == 4)
    {
        fDistanceToExtendBB = 20.0f;
    }


    const float fOrigBBLength = Asura_Maths::Abs(xBB.MaxZ - xBB.MinZ);

    Asura_Vector_3 xDirectionFromOrientation(xOri.e13, xOri.e23, xOri.e33);
    Asura_Vector_3 xCollisionStartPosition = xPos + (xDirectionFromOrientation * (-fOrigBBLength * 0.5f));
    Asura_Vector_3 xCollisionEndPosition = xPos + (xDirectionFromOrientation * ((fOrigBBLength * 0.5f) + fDistanceToExtendBB));
    Asura_Vector_3 xStartPosToEndPos = xCollisionEndPosition - xCollisionStartPosition;
    float fStartPosToEndPosDist = xStartPosToEndPos.Magnitude();


    Asura_Matrix_3x3 xOriMat;

    Asura_Bounding_Box xNewBB; xNewBB.Reset();
    xNewBB.MinX = xBB.MinX;
    xNewBB.MaxX = xBB.MaxX;
    xNewBB.MinY = xBB.MinY;
    xNewBB.MaxY = xBB.MaxY;
    xNewBB.MinZ = -(fStartPosToEndPosDist * 0.5f);
    xNewBB.MaxZ = fStartPosToEndPosDist * 0.5f;


    Asura_OBB xOBB(xNewBB, xOrientation);


    Asura_Vector_3 xCenterPosVec = xCollisionStartPosition + (xStartPosToEndPos * 0.5f);
    Asura_AVector3 xCenterPosAVec(xCenterPosVec);
    xOBB.SetCentre(xCenterPosAVec);

    m_xCollisionAvoidanceOBB = xOBB;
}



// match: 0x015DE9A0
void Sniper2_ServerEntity_Vehicle::PassengerHasDismounted(unsigned int uPassengerGuid)
{
    for (unsigned int u = 0; u < MAX_PASSENGERS; ++u)
    {
        if (m_auPassengers[u] == uPassengerGuid)
        {
            m_auPassengers[u] = ASURA_GUID_UNREGISTERED;
            m_abPassengersToDismount[u] = false;
            m_abPassengersToldToDismount[u] = false;
            RemovePassenger(uPassengerGuid);
            break;
        }
    }
}


// match: 0x015DEA80
void Sniper2_ServerEntity_Vehicle::CreateAndAddPassenger(unsigned int uPassengerGuid, unsigned int uPassengerBPHashID, unsigned int uPassengerIndex)
{
    Asura_Blueprint *pxPassengerBP = Asura_Blueprint_System::GetBlueprintByHashID(uSNIPER2_BP_TYPE_VEHICLE, uPassengerBPHashID);

    if (!pxPassengerBP)
    {
        return;
    }

    Sniper2_ServerEntity_Actor *pxPassenger = Sniper2_ServerEntity_Actor::FindEntity(uPassengerGuid);

    if (!pxPassenger)
    {
        ASURA_ASSERTF(false, "CreateAndAddPassenger() - Failed to find Passenger Actor.");
        return;
    }

    unsigned int uMountedMarkerPointHash = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_MARKER_POINT_MOUNTED, 0u);

    pxPassenger->LinkToParent(GetGuid(), uMountedMarkerPointHash, true);
    pxPassenger->TeleportTo(GetPosition(), GetOrientation(), true);

    Asura_Vector_3 xMarkerPos;
    Asura_Matrix_3x3 xMarkerOri;

    if (!GetWorldSpaceMarkerPoint(uMountedMarkerPointHash, &xMarkerPos, &xMarkerOri))
    {
        return;
    }

    m_auPassengers[uPassengerIndex] = pxPassenger->GetGuid();
    pxPassenger->SetVehicleGuid(GetGuid());


    if (pxPassenger->GetHealth() == 0.0f)
    {
        unsigned int uDeathIdleAnimHashID = 0u;


        if (pxPassenger->GetIsTruckTrooper1() || pxPassenger->GetIsTruckTrooper2() || pxPassenger->GetIsTruckTrooper3() || pxPassenger->GetIsTruckTrooper4() || pxPassenger->GetIsTruckTrooper5() || pxPassenger->GetIsTruckTrooper6())
        {
            unsigned int uOffset = Asura_Random::GetIntU(0, 3);
            unsigned int uDeathIdleAnimParamHashID = uSNIPER2_BP_PARAM_PASSENGER_DEATH_ANIM_IDLE_1 + uOffset;
            uDeathIdleAnimHashID = pxPassengerBP->GetParameterAsHash(uDeathIdleAnimParamHashID, 0u);
        }
        else
        {
            uDeathIdleAnimHashID = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_PASSENGER_DEATH_ANIM_IDLE, 0u);
        }

        if (uDeathIdleAnimHashID)
        {
            Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_START, sizeof(Sniper2_Message_VehicleDeathIdleFromCheckpoint), 0, NULL);

            if (pxMessage)
            {
                Sniper2_Message_VehicleDeathIdleFromCheckpoint *pxData = static_cast<Sniper2_Message_VehicleDeathIdleFromCheckpoint *>(pxMessage->GetData());

                if (pxData)
                {
                    pxData->m_uDeathIdleAnimHashID = uDeathIdleAnimHashID;
                    pxData->ClearFlags();
                    pxData->SetMoveID(Sniper2_Move_VehicleDeathIdleFromCheckPoint::GetStaticHash());
                    pxMessage->SetToGuid(2u);
                    pxMessage->SetFromGuid(pxPassenger->GetGuid());
                    Asura_Network::Send(pxMessage, true, true);
                }
            }
        }

        if (pxPassenger->GetIsTruckDriver() || pxPassenger->GetIsCarDriver())
        {
            Asura_Message *pxStopMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_STOP_VEHICLE, sizeof(Sniper2_Message_StopVehicle), 0, NULL);

            Sniper2_Message_StopVehicle *pxData = static_cast<Sniper2_Message_StopVehicle *>(pxStopMessage->GetData());

            if (pxData)
            {
                pxData->SetWasSentFromCode(true);
            }

            pxStopMessage->SetToGuid(GetParentGuid());
            pxStopMessage->SetFromGuid(GetGuid());
            Asura_Network::Send(pxStopMessage, true, true);
        }
    }

    else
    {
        unsigned int uIdleAnimHashID = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_ANIM_MOUNTED, 0u);

        if (uIdleAnimHashID)
        {


            Asura_Message *pxPauseMessage = Asura_Network::CreateMessage(ASURA_MSG_AXON_SET_PAUSED, sizeof(Axon_Msg_Set_Paused), 0, NULL);

            if (pxPauseMessage)
            {
                Axon_Msg_Set_Paused *pxData = static_cast<Axon_Msg_Set_Paused *>(pxPauseMessage->GetData());

                if (pxData)
                {
                    pxData->m_bPause = true;
                    pxPauseMessage->SetToGuid(pxPassenger->GetGuid());
                    pxPauseMessage->SetFromGuid(GetGuid());
                    pxPassenger->HandleMessage(pxPauseMessage);
                }

                Asura_Network::DestroyMessage(pxPauseMessage);
            }

            Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_START, sizeof(Sniper2_Msg_MoveStart_VehiclePassengerIdle), 0, NULL);

            if (pxMessage)
            {
                Sniper2_Msg_MoveStart_VehiclePassengerIdle *pxData = static_cast<Sniper2_Msg_MoveStart_VehiclePassengerIdle *>(pxMessage->GetData());

                if (pxData)
                {
                    pxData->ClearFlags();
                    pxData->SetAnimHash(uIdleAnimHashID);

                    if (GetClassification() == SNIPER2_ENTITYCLASS_TRUCK && uPassengerIndex > FRONT_PASSENGER)
                    {
                        pxData->SetIsTrooperPassenger(true);
                    }
                    else
                    {
                        pxData->SetIsTrooperPassenger(false);
                    }
                    pxData->SetVehicleGuid(GetGuid());
                    pxData->SetMoveID(Sniper2_Move_VehiclePassengerIdle::GetStaticHash());
                    pxMessage->SetToGuid(pxPassenger->GetGuid());
                    pxMessage->SetFromGuid(GetGuid());
                    Asura_Network::Send(pxMessage, true, true);
                }
            }
        }
    }
}


// match: 0x015DF460
void Sniper2_ServerEntity_Vehicle::ReAddPassenger(Sniper2_ServerEntity_Actor *pxPassenger, unsigned int uPassengerIndex)
{
    if (!pxPassenger)
    {
        return;
    }

    Asura_Blueprint *pxBlueprint = GetBlueprint();

    if (pxBlueprint == NULL)
    {
        return;
    }

    unsigned int uPassengersBPHashID = pxBlueprint->GetParameterAsHash(uSNIPER2_BP_PARAM_VEHICLE_PASSENGERS_BP, 0u);

    Asura_Blueprint *pxPassengersBP = Asura_Blueprint_System::GetBlueprintByHashID(uSNIPER2_BP_TYPE_VEHICLE, uPassengersBPHashID);

    if (pxPassengersBP == NULL)
    {
        return;
    }

    unsigned int uPassengerBPHashID = pxPassengersBP->GetParameterAsHash(uSNIPER2_BP_PARAM_PASSENGERS_01 + uPassengerIndex, 0u);

    if (uPassengerBPHashID == 0)
    {
        return;
    }

    Asura_Blueprint *pxPassengerBP = Asura_Blueprint_System::GetBlueprintByHashID(uSNIPER2_BP_TYPE_VEHICLE, uPassengerBPHashID);

    if (pxPassengerBP == NULL)
    {
        return;
    }

    unsigned int uMountedMarkerPointHash = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_MARKER_POINT_MOUNTED, 0u);

    pxPassenger->LinkToParent(GetGuid(), uMountedMarkerPointHash, true);
    pxPassenger->TeleportTo(GetPosition(), GetOrientation(), true);

    unsigned int uIdleAnimHashID = pxPassengerBP->GetParameterAsHash(uSNIPER2_BP_PARAM_ANIM_MOUNTED, 0u);

    if (uIdleAnimHashID)
    {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_START, sizeof(Sniper2_Msg_MoveStart_VehiclePassengerIdle), 0, NULL);

        if (pxMessage)
        {
            Sniper2_Msg_MoveStart_VehiclePassengerIdle *pxData = static_cast<Sniper2_Msg_MoveStart_VehiclePassengerIdle *>(pxMessage->GetData());

            if (pxData)
            {
                pxData->SetVehicleGuid(GetGuid());
                pxData->ClearFlags();
                pxData->SetAnimHash(uIdleAnimHashID);

                if (GetClassification() == SNIPER2_ENTITYCLASS_TRUCK && uPassengerIndex > PASSENGER_DRIVER)
                {
                    pxData->SetIsTrooperPassenger(true);
                }
                else
                {
                    pxData->SetIsTrooperPassenger(false);
                }

                pxData->SetMoveID(Sniper2_Move_VehiclePassengerIdle::GetStaticHash());
                pxMessage->SetToGuid(pxPassenger->GetGuid());
                pxMessage->SetFromGuid(pxPassenger->GetGuid());
                Asura_Network::Send(pxMessage, true, true);
            }
        }
    }
}


// match: 0x015DF7E0
void Sniper2_ServerEntity_Vehicle::DismountAllPassengers()
{

    bool bPassengersToDismount[MAX_PASSENGERS];
    for (unsigned int u = 0; u < MAX_PASSENGERS; ++u)
    {
        bPassengersToDismount[u] = true;
    }

    SetPassengersToDismount(bPassengersToDismount);
}


// match: 0x015DF8D0
void Sniper2_ServerEntity_Vehicle::TakeDamageExtended(const Sniper2_EntityDamage_RequestVictim &xDamage, const bool bForceFatal, const bool bSendMessageToClient)
{
    if (m_bIsDestroyed)
    {
        return;
    }

    Sniper2_ServerEntity_PhysicalObject *pxAttacker = Sniper2_ServerEntity_PhysicalObject::FindEntity(xDamage.m_uAttackerGuid);


    if (pxAttacker && pxAttacker->GetAllegianceBPHashID() == GetAllegianceBPHashID())
    {
        return;
    }





































































    if (xDamage.GetInitialDamage() < GetHealth() && !bForceFatal)
    {
        Sniper2_ServerEntity_PhysicalObject::TakeDamageExtended(xDamage, false, bSendMessageToClient);

        if (pxAttacker)
        {
            Sniper2_Knowledge *pxKnowledge = GetVehicleBrain()->GetKnowledgeSystem()->CreateKnowledge();

            pxKnowledge->m_uSourceGuid = pxAttacker->GetGuid();
            pxKnowledge->m_uSourceClassification = pxAttacker->GetClassification();
            pxKnowledge->m_iSenseID = 0;
            pxKnowledge->m_uTypeInformation = 1u;
            pxKnowledge->m_fAge = 0.0f;
            pxKnowledge->m_fThreatValue = 0.0f;
            pxKnowledge->m_xPosition = pxAttacker->GetPosition();
            pxKnowledge->m_xFootPosition = pxAttacker->GetPosition();
            pxKnowledge->m_xDirection = pxKnowledge->m_xPosition - GetPosition();
            pxKnowledge->m_fDistance = pxKnowledge->m_xDirection.Normalise();
            pxKnowledge->m_fTimer = 0.0f;

            GetVehicleBrain()->GetKnowledgeSystem()->AddNewKnowledge(pxKnowledge);
            GetVehicleBrain()->GetKnowledgeSystem()->DestroyKnowledge(pxKnowledge);
        }
        return;
    }
    else
    {
        unsigned int uAttachHash = xDamage.GetAttachmentID();


        bool bFuelCapKill = false;
        unsigned int uFuelCapIndex = 0u;

        if (xDamage.GetAttachmentID())
        {
            for (unsigned int u = 0; u < GetNumberOfFuelCaps(); ++u)
            {
                if (uAttachHash == GetCapHash(u))
                {
                    bFuelCapKill = true;
                    uFuelCapIndex = u;
                }
            }
        }

        m_bIsDestroyed = true;

        KillPassengers(xDamage);

        DetachPassengers();

        Asura_Message *pxMessage = NULL;
        if (bFuelCapKill)
        {
            pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_DESTROY_VEHICLE_VIA_FUELCAP, sizeof(Sniper2_Message_Tank_FuelTankDestroy), 0, NULL);

            if (pxMessage)
            {
                Sniper2_Message_Tank_FuelTankDestroy *pxData = static_cast<Sniper2_Message_Tank_FuelTankDestroy *>(pxMessage->GetData());

                if (pxData)
                {
                    pxData->m_uFuelCapIndex = uFuelCapIndex;
                    pxData->m_uAttackerGuid = xDamage.GetAttackerGuid();
                    pxData->m_uAttackerParentGuid = xDamage.GetParentGuid();
                }
            }
        }
        else
        {
            pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_DESTROY_VEHICLE_VIA_EXPLOSIVE, sizeof(Sniper2_Message_Tank_ExplosionDestroy), 0, NULL);

            if (pxMessage)
            {
                Sniper2_Message_Tank_ExplosionDestroy *pxData = static_cast<Sniper2_Message_Tank_ExplosionDestroy *>(pxMessage->GetData());

                if (pxData)
                {
                    Asura_Vector_3 xPointOfImpact;
                    xDamage.GetPointOfImpact(xPointOfImpact);
                    pxData->m_xPointOfImpact = xPointOfImpact;
                    pxData->m_uAttackerGuid = xDamage.GetAttackerGuid();
                    pxData->m_uAttackerParentGuid = xDamage.GetParentGuid();
                }
            }
        }

        if (pxMessage)
        {
            pxMessage->SetToGuid(2u);
            pxMessage->SetFromGuid(GetGuid());

            Asura_Network::Send(pxMessage, true, true);
        }


        if (GetBrain())
        {
            SetBrainActive(false);
        }

        SetLinVelocity(Asura_Maths::ZeroVector3);
        SetAngVelocity(Asura_Maths::ZeroVector3);

        SendMessagesForEvent(3);
        SendMessagesForEvent(15);

        unsigned int uContainerHash = GetBlueprint()->GetParameterAsHash(uSNIPER2_BP_PARAM_DESTROYED_CONTAINER, 0u);

        if (!uContainerHash)
        {
            return;
        }

        BlockLinks(false);
        if (m_pxLinksToBlock)
        {
            delete[] m_pxLinksToBlock;
            m_pxLinksToBlock = NULL;
            m_uNumLinksToBlock = 0u;
        }

        ShutDownPhysics();

        unsigned int uInitialState = GetInitialStateForDestroyedContainer(bFuelCapKill, uFuelCapIndex);

        Asura_Container_InputState xInputState;
        xInputState = Asura_Container_InputState::On();

        if (uInitialState == 0)
        {
            ASURA_ASSERTF(false, "Destroyed Vehicle Issue - No Initial Container State set in the blueprints. Have you ensured your blueprints are correct mr designer?");
        }
        else
        {
            xInputState.SetStateHash(0, uInitialState);
        }

        Asura_Vector_3 xContPos(GetPosition());
        Asura_Matrix_3x3 xContOri(GetOrientation());
        Asura_Quat xContQOri;
        xContQOri.FromMatrix(xContOri);

        Sniper2_ServerEntity_Container *pxContainer = static_cast<Sniper2_ServerEntity_Container *>(Asura_ServerEntity_Container::Create(uContainerHash, xInputState, xContPos, xContQOri));

        if (pxContainer)
        {

            pxContainer->SetLastDamage(xDamage);
            m_uDestroyedVehicleContainerGuid = pxContainer->GetGuid();
            AttachPassengers();
        }

        ScoreKill(xDamage);

        SetNeverUpdateClient();
        SetNeverUpdates(true);
    }
}


// match: 0x015E0400
unsigned int Sniper2_ServerEntity_Vehicle::GetInitialStateForDestroyedContainer(bool bFuelCapKill, unsigned int uFuelCapIndex)
{
    return 0u;
}


// match: 0x015E0440
unsigned int Sniper2_ServerEntity_Vehicle::GetWheelAttachHash(unsigned int uIndex)
{
    switch (uIndex)
    {
    case 0:
    {
        return uSNIPER2_BP_PARAM_VEHICLE_ATTACHMENT_WHEEL_BACK_LEFT;
    }
    case 1:
    {
        return uSNIPER2_BP_PARAM_VEHICLE_ATTACHMENT_WHEEL_BACK_RIGHT;
    }
    case 2:
    {
        return uSNIPER2_BP_PARAM_VEHICLE_ATTACHMENT_WHEEL_FRONT_LEFT;
    }
    case 3:
    {
        return uSNIPER2_BP_PARAM_VEHICLE_ATTACHMENT_WHEEL_FRONT_RIGHT;
    }
    default:
    {
        ASURA_ASSERT(0, "unexpected wheel index");
    }
    }

    return 0;
}



// match: 0x015E0540
void Sniper2_ServerEntity_Vehicle::KillPassengers(const Sniper2_EntityDamage_RequestVictim &xDamage)
{
    for (unsigned int u = 0; u < MAX_PASSENGERS; ++u)
    {
        if (m_auPassengers[u] != ASURA_GUID_UNREGISTERED)
        {
            Sniper2_ServerEntity_Actor *pxPassenger = Sniper2_ServerEntity_Actor::FindEntity(m_auPassengers[u]);

            if (pxPassenger)
            {
                pxPassenger->m_bIsDestructible = true;

                Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_IS_INSIDE_EXPLODING_VEHICLE, 0u, 0, NULL);

                if (pxMessage != NULL)
                {
                    pxMessage->SetFromGuid(pxPassenger->GetGuid());
                    pxMessage->SetToGuid(2u);
                    Asura_Network::Send(pxMessage, true, true);
                }
                Sniper2_EntityDamage_RequestVictim xNewDamage(0u, 0u,
                    1000.0f,
                    xDamage.GetAttackerGuid(),
                    0u,
                    Asura_Timers::GetServerAbsoluteTime(),
                    pxPassenger->GetGuid(),
                    Asura_Maths::ZeroVector3,
                    Asura_Vector_3(0.0f, 0.0f, 1.0f),
                    Asura_Vector_3(0.0f, -1.0f, 0.0f),
                    0u, 0u,
                    false, 0.0f,
                    -1, ASURA_GUID_UNREGISTERED,
                    -1, false,
                    -1,
                    false, false, false, false, 0u);

                pxPassenger->TakeDamageExtended(xNewDamage, true, true);
            }
        }
    }
}
