#include "Physics/Asura_Physics.h"
#include "Physics/Asura_Physics_Broadphase.h"
#include "Physics/Asura_Physics_CollisionFX_Report.h"
#include "Physics/Asura_Physics_Contact.h"
#include "Physics/Asura_Physics_Environment.h"
#include "Physics/Asura_Physics_EnvironmentCache.h"
#include "Physics/ForceFields/Asura_Physics_ForceField.h"
#include "Physics/Asura_Physics_Island.h"
#include "Physics/Asura_Physics_Object.h"
#include "Physics/Asura_Physics_Pairing.h"
#include "Physics/Asura_Physics_Ragdoll.h"
#include "Physics/Asura_Physics_RestFrame.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "Physics/Asura_Physics_RigidBodyDefinition.h"
#include "Physics/Asura_Physics_Solver.h"
#include "Physics/Asura_Physics_CCD.h"
#include "Physics/Constraints/Asura_Physics_Constraint.h"
#include "Physics/Vehicles/Asura_Physics_Vehicle.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Interface/Asura_CommandConsole.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Timers.h"
#include "Core/Threads/Asura_Task_Queue.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Debugging/Asura_DebugText.h"
#include "Debugging/Asura_Logfile.h"
#include "Rendering/Asura_Primitive_Render.h"

// data: 0x01991CFC
const float fASURA_PHYSICS_GRAVITY = 10.0f;
// data: 0x01991D0C
const float fASURA_PHYSICS_TIMESTEP = 1.0f / 90.0f;

// data: 0x01A2F98C
float Asura_Physics_System::s_fRagdollJointDrag = 0.4f;
// data: 0x01A2F990
float Asura_Physics_System::s_fRagdollJointAlpha = 1.0f;
// data: 0x01A2F994
bool Asura_Physics_System::s_bMultithread = true;
// data: 0x01A2F995
bool Asura_Physics_System::s_bUseNewVehicleMethod = true;

// data: 0x01BCF680
bool Asura_Physics_System::s_bStaticObjectsChanged = false;
// data: 0x01BCF681
bool Asura_Physics_System::s_bFirstUpdateThisFrame = false;
// data: 0x01BCF684
static float g_fActorTimeDelta = 0.0f;
// data: 0x01BCF688
Asura_Physics_Island *Asura_Physics_Island::s_pxFirstIsland = NULL;
// data: 0x01BCF68C
float Asura_Physics_System::s_fPhysicsGravityScalar = 0.0f;
// data: 0x01BCF690
unsigned int Asura_Physics_System::s_uPhysicsUpdateCount = 0;
// data: 0x01BCF694
float Asura_Physics_System::s_fTimeCorrectionScale = 0.0f;
// data: 0x01BCF698
float Asura_Physics_System::s_fPreviousPhysicsTime = 0.0f;
// data: 0x01BCF69C
float Asura_Physics_System::s_fGameTimeScale = 0.0f;
// data: 0x01BCF6A0
float Asura_Physics_System::s_fPhysicsTime = 0.0f;
// data: 0x01BCF6A4
static float g_fTimeLeft = 0.0f;
// data: 0x01BCF6A8
bool Asura_Physics_System::s_bDisplayDebugInfo = false;
// data: 0x01BCF6A9
bool Asura_Physics_System::s_bDisplayDebugEnvCaches = false;
// data: 0x01BCF6AA
bool Asura_Physics_System::s_bDisplayDebugBroadphaseBBs = false;
// data: 0x01BCF6AB
bool Asura_Physics_System::s_bDisplayDebugCollisionFX = false;
// data: 0x01BCF6AC
bool Asura_Physics_System::s_bDisplayDebugCanPlaceAtTests = false;
// data: 0x01BCF6AD
bool Asura_Physics_System::s_bDisplayDebugMovementQueries = false;
// data: 0x01BCF6AE
bool Asura_Physics_System::s_bDisplayDebugVehicleQueries = false;
// data: 0x01BCF6B0
static float g_fGravityStrength = 0.0f;
// data: 0x01BCF6B4
Asura_Task_Queue<Asura_Physics_Island> *g_pxIslandUpdateTask = NULL;
// data: 0x01BCF6B8
Asura_Task_Queue<Asura_Physics_RigidBodyInstance> *g_pxMoveDynamicObjectsTask = NULL;
// data: 0x01BCF6BC
Asura_Task_Queue<Asura_Physics_Island> *g_pxActorMovementTask = NULL;

// data: 0x01BCF6CC
Asura_Physics_MemoryPool Asura_Physics_Island::s_xMemory(128 * 1024);

// data: 0x01BCF6E0
static Asura_AVector3 g_xForceEffectDueToGravity;
// data: 0x01BCF6F0
Asura_AVector3 Asura_Physics_System::s_xGravityDirection;


// match: 0x010CEE70
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Physics_System::Initialise()
{
    s_xGravityDirection = Asura_AVector3(0.0f, 1.0f, 0.0f);

    Asura_Physics_Solver::Initialise();

    Asura_Physics_Broadphase_System::Initialise();
    Asura_Physics_Environment::Initialise();
    Asura_Physics_Contact::Initialise();
    Asura_Physics_RigidBodyInstance::Initialise();
    Asura_Physics_Pairing::Initialise();
    Asura_Physics_RestFrame::Initialise();

    Asura_Physics_Constraint_System::Initialise();


    Asura_Physics_Ragdoll_System::Initialise();


    Asura_Physics_CollisionFX_Report_System::Initialise();




    AddConsoleCommands();


    g_fTimeLeft = 0.0f;
    g_fActorTimeDelta = 1.0f;

    s_fPhysicsGravityScalar = fASURA_PHYSICS_GRAVITY;


    s_fPhysicsTime = fASURA_PHYSICS_TIMESTEP;
    s_fGameTimeScale = 1.0f;
    s_fPreviousPhysicsTime = fASURA_PHYSICS_TIMESTEP;
    s_fTimeCorrectionScale = 1.0f;

    s_uPhysicsUpdateCount = 0;

    s_bStaticObjectsChanged = true;

    g_pxIslandUpdateTask = new Asura_Task_Queue<Asura_Physics_Island>(Asura_Physics_Solver::SolveIsland);
    g_pxMoveDynamicObjectsTask = new Asura_Task_Queue<Asura_Physics_RigidBodyInstance>(MoveDynamicObject);
    g_pxActorMovementTask = new Asura_Task_Queue<Asura_Physics_Island>(MoveActorIsland);
}

// match: 0x010CF160
void Asura_Physics_System::Reset()
{
    Asura_Physics_Environment::Reset();

    Asura_Physics_RigidBodyInstance::Reset();

    Asura_Physics_Pairing::Reset();


    Asura_Physics_Ragdoll_System::Reset();


    Asura_Physics_Contact::Reset();

    Asura_Physics_Vehicle::GetVehicleList().Clear();


    Asura_Physics_Object::Reset();

    Asura_Physics_RestFrame::Reset();

    Asura_Physics_Constraint_System::Reset();


    Asura_Physics_CollisionFX_Report_System::Reset();


    g_fTimeLeft = 0.0f;
    g_fActorTimeDelta = 1.0f;



    s_fPhysicsTime = fASURA_PHYSICS_TIMESTEP;
    s_fPreviousPhysicsTime = fASURA_PHYSICS_TIMESTEP;
    s_fTimeCorrectionScale = 1.0f;

    s_uPhysicsUpdateCount = 0;

    s_bStaticObjectsChanged = true;

    Asura_Physics_Broadphase_System::Reset();

    Asura_Physics_ForceField::ResetAll();

    Asura_Physics_Solver::Reset();
}
// match: 0x010CF320
void Asura_Physics_System::Shutdown()
{
    Asura_Physics_Environment::Shutdown();

    Asura_Physics_RigidBodyInstance::Shutdown();

    Asura_Physics_Pairing::Shutdown();


    Asura_Physics_Ragdoll_System::Shutdown();


    Asura_Physics_Contact::Shutdown();

    Asura_Physics_RestFrame::Shutdown();

    Asura_Physics_Constraint_System::Shutdown();


    Asura_Physics_CollisionFX_Report_System::Shutdown();

    Asura_Physics_ForceField::ResetAll();

    Asura_Physics_Broadphase_System::Shutdown();

    Asura_Physics_Solver::Shutdown();

    delete g_pxIslandUpdateTask;
    g_pxIslandUpdateTask = NULL;

    delete g_pxMoveDynamicObjectsTask;
    g_pxMoveDynamicObjectsTask = NULL;

    delete g_pxActorMovementTask;
    g_pxActorMovementTask = NULL;

}
// match: 0x010CF550
void Asura_Physics_System::Update()
{
    float fDeltaTime = Asura_Timers::GetGameTimeSlice();
    s_fGameTimeScale = Asura_Maths::Min<float>(Asura_Timers::GetGameTimeScale(), 1.0f);
    if (s_fGameTimeScale > 0.0f)
    {
        fDeltaTime /= s_fGameTimeScale;
    }
    if (s_fGameTimeScale < 0.00001f)
    {
        return;
    }
    if (fDeltaTime < 0.00001f)
    {
        return;
    }

    Asura_CPUProfile_Renderer::SetName(25, "Physics Update");
    Asura_CPUProfile_Renderer::StartProfile(25);
    g_fTimeLeft += fDeltaTime;
    s_fPreviousPhysicsTime = s_fPhysicsTime;
    s_fPhysicsTime = fASURA_PHYSICS_TIMESTEP;
    s_fTimeCorrectionScale = 1.0f;
    UpdateThread();
    Asura_CPUProfile_Renderer::StopProfile(25);
}











// match: 0x010CF730
float Asura_Physics_System::GetTimeLeft()
{
    return g_fTimeLeft;
}
// match: 0x010CF770
float Asura_Physics_System::GetActorTimeDelta()
{
    return g_fActorTimeDelta;
}






























// match: 0x010CF7B0
void Asura_Physics_System::MoveDynamicObject(Asura_Physics_RigidBodyInstance *pxInstance)
{

    pxInstance->SetIsland(NULL);

    if (pxInstance->IsActor()) { return; }

    if (pxInstance->IsMeshDefinitionInvalid()) { return; }

    if (pxInstance->IsIgnore()) { return; }

    pxInstance->m_bHasAwakePartner = 0;

    if (!pxInstance->IsAsleep())
    {

        if (pxInstance->m_bFeelsGravity)
        {
            if (pxInstance->GetUseOwnGravityDirection())
            {
                Asura_AVector3 xLocalGravityForce = pxInstance->GetOwnGravityDirection() * g_fGravityStrength;
                pxInstance->m_xForceEffect += xLocalGravityForce * pxInstance->GetGravityScale();

            } else {

                pxInstance->m_xForceEffect += g_xForceEffectDueToGravity * pxInstance->GetGravityScale();
            }
        }
        pxInstance->MoveBase();

        pxInstance->m_xForceEffect.Zero();
    }
}
// match: 0x010CFCE0
void Asura_Physics_System::MoveActorIsland(Asura_Physics_Island *pxIsland)
{
    Asura_Physics_Island_ObjectNode *pxNode = pxIsland->GetFirstObjectNode();
    for (; pxNode != NULL; pxNode = pxNode->m_pxNextNode) {
        Asura_Physics_RigidBodyInstance *pxActor = pxNode->m_pxData;
        if (pxActor->IsMeshDefinitionInvalid())
        {
            continue;
        }
        if (pxActor->IsIgnore())
        {
            continue;
        }
        pxActor->SetIsland(NULL);
        pxActor->MoveActor();
    }
}
// match: 0x010CFDD0
void Asura_Physics_System::UpdateThread()
{
    Asura_Physics_EnvironmentCache::s_uNumberOfCacheUpdates = 0;

    float fDeltaTime = s_fPhysicsTime;




    while (g_fTimeLeft > s_fPhysicsTime * 7.0f)
    {
        g_fTimeLeft -= s_fPhysicsTime;
    }

    Asura_AVector3 xForceEffectDueToGravity = s_xGravityDirection * (s_fPhysicsGravityScalar * fDeltaTime * fDeltaTime);

    s_bFirstUpdateThisFrame = true;








    if (g_fTimeLeft >= s_fPhysicsTime)
    {

        Asura_Physics_CollisionFX_Report_System::ClearAllReports();

        Asura_Physics_RigidBodyInstance::ResetAllCollisionReports();




        for (Asura_Physics_RigidBodyInstance *pxInstance = Asura_Physics_RigidBodyInstance::GetDynamicList(); pxInstance != NULL; pxInstance = pxInstance->GetNextInstance())
        {
            pxInstance->ClearCollisionReports();
        }
















        Asura_Physics_Broadphase_System::UpdateIfStaticObjectsHaveChanged();

        Asura_Physics_Broadphase_System::ResetExternalControlBroadphase();

        { // PDB block +0xFB..+0x16D, pxInstance
            for (Asura_Physics_RigidBodyInstance *pxInstance = Asura_Physics_RigidBodyInstance::GetExternallyControlledList(); pxInstance != NULL; pxInstance = pxInstance->GetNextInstance())
            {
                pxInstance->ClearObstructionFlags();
                pxInstance->ClearCollisionReports();

                if (pxInstance->IsMeshDefinitionInvalid()) continue;

                if (pxInstance->IsIgnore()) continue;



                if (!pxInstance->m_bIgnoreDynamicObjects)
                {
                    Asura_Physics_Broadphase_System::AddObjectToExternalControlBroadphase(pxInstance, false, true);
                }
            }
        }


        Asura_Physics_RestFrame::UpdateAll();



        Asura_Physics_Island::ResetAllIslands();
        { // PDB block +0x177..+0x364, fGameTimeScale
            const float fGameTimeScale = GetGameTimeScale();

            g_fActorTimeDelta = Asura_Maths::Floor(g_fTimeLeft / s_fPhysicsTime);



            for (Asura_Physics_RigidBodyInstance *pxInstance = Asura_Physics_RigidBodyInstance::GetDynamicList(); pxInstance != NULL; pxInstance = pxInstance->GetNextInstance())
            {
                if (pxInstance->IsActor())
                {
                    if (pxInstance->IsMeshDefinitionInvalid()) continue;

                    if (pxInstance->IsIgnore()) continue;


                    {
                        Asura_Physics_Island *pxIsland = Asura_Physics_Island::Create();
                        pxIsland->Add(pxInstance);
                    }

                    if (pxInstance->m_bFeelsGravity)
                    {


                        pxInstance->m_xJumpVelocity += pxInstance->GetGravityDirection() * (pxInstance->GetGravityScale() * s_fPhysicsGravityScalar * g_fActorTimeDelta * s_fPhysicsTime * fGameTimeScale);
                    }
                    else if (pxInstance->GetActorMoveAsVehicle())
                    {
                        pxInstance->m_xJumpVelocity.Zero();
                    }

                    pxInstance->PreMoveActor();


                    Asura_Bounding_Box xAABB = pxInstance->GetBroadphaseAABB();

                    Asura_Physics_Island *pxIsland = Asura_Physics_Island::GetFirstIsland();


                    pxIsland = pxIsland->GetNext();


                    while (pxIsland != NULL)
                    {
                        Asura_Physics_Island_ObjectNode *pxNode = pxIsland->GetFirstObjectNode();

                        while (pxNode != NULL)
                        {
                            Asura_Physics_RigidBodyInstance *pxOtherActor = pxNode->m_pxData;



                            if (xAABB.Intersects(pxOtherActor->GetBroadphaseAABB()))
                            {
                                pxIsland->MergeIsland(pxInstance->GetIsland());
                                break;
                            }

                            pxNode = pxNode->m_pxNextNode;
                        }

                        pxIsland = pxIsland->GetNext();
                    }

                }

            }
        }


        g_pxActorMovementTask->SetHeadOfQueue(Asura_Physics_Island::GetFirstIsland());
        g_pxActorMovementTask->SubmitTask();


        g_pxActorMovementTask->YieldUntilTaskFinished();
    }

    Asura_Physics_Solver::BeginFrame();

    while (g_fTimeLeft >= s_fPhysicsTime)
    {
        g_fTimeLeft -= s_fPhysicsTime;







        s_uPhysicsUpdateCount++;

        Asura_Physics_Solver::Begin();


        {
            Asura_Hashed_List_It<Asura_Physics_Vehicle> xVehicleIterator(&Asura_Physics_Vehicle::GetVehicleList(), true);

            while (!xVehicleIterator.Done())
            {
                Asura_Physics_Vehicle *pxVehicle = xVehicleIterator.GetCurrent();

                pxVehicle->Update();

                xVehicleIterator.Next();
            }
        }

        Asura_Physics_ForceField::UpdateAll();




        g_fGravityStrength = s_fPhysicsGravityScalar * fDeltaTime * fDeltaTime;
        g_xForceEffectDueToGravity = xForceEffectDueToGravity;

        g_pxMoveDynamicObjectsTask->SetHeadOfQueue(Asura_Physics_RigidBodyInstance::GetDynamicList());
        g_pxMoveDynamicObjectsTask->SubmitTask();




        Asura_Physics_Ragdoll_System::TriggerRagdollUpdate();

        Asura_Physics_Island::ResetAllIslands();

        Asura_Physics_Broadphase_System::ResetDynamicBroadphase();








        g_pxMoveDynamicObjectsTask->YieldUntilTaskFinished();


        Asura_Physics_Constraint_System::Update();




        { // PDB block +0x4A3..+0x6D4, xRagdollItr and pxInstance
            for (Asura_Physics_RigidBodyInstance *pxInstance = Asura_Physics_RigidBodyInstance::GetDynamicList(); pxInstance != NULL; pxInstance = pxInstance->GetNextInstance())
            {
                if (pxInstance->IsIgnore()) continue;


                Asura_Physics_Broadphase_System::AddObjectToStaticBroadphase(pxInstance, true, false);


                if (!pxInstance->m_bIgnoreExternalControlObjects)
                {
                    Asura_Physics_Broadphase_System::AddObjectToExternalControlBroadphase(pxInstance, true, false);
                }



                if (!pxInstance->m_bIgnoreDynamicObjects)
                {
                    Asura_Physics_Broadphase_System::AddObjectToDynamicBroadphase(pxInstance, true, true);
                }


                if (!pxInstance->GetIsland() && !pxInstance->IsAsleep())
                {
                    Asura_Physics_Island *pxIsland = Asura_Physics_Island::Create();
                    pxIsland->Add(pxInstance);
                }
            }



            Asura_Physics_Ragdoll_System::FinishRagdollUpdate();


            Asura_TrackingHandlePool_Iterator<Asura_Physics_Ragdoll> xRagdollItr = Asura_Physics_Ragdoll_System::GetIterator();

            for (xRagdollItr.Begin(); !xRagdollItr.End(); xRagdollItr.Next())
            {
                Asura_Physics_Ragdoll *const pxRagdoll = xRagdollItr.GetCurrentPointer();

                if (pxRagdoll != NULL && !pxRagdoll->IsIgnore())
                {


                    if (!pxRagdoll->GetIgnoreStaticObjects())
                    {
                        Asura_Physics_Broadphase_System::AddObjectToStaticBroadphase(pxRagdoll, true);
                    }


                    if (!pxRagdoll->GetIgnoreExternalControlObjects())
                    {
                        Asura_Physics_Broadphase_System::AddObjectToExternalControlBroadphase(pxRagdoll, true);
                    }


                    if (!pxRagdoll->GetIgnoreDynamicObjects())
                    {
                        Asura_Physics_Broadphase_System::AddObjectToDynamicBroadphase(pxRagdoll, true);
                    }





                    if (!pxRagdoll->GetIsland() && !pxRagdoll->IsAsleep())
                    {
                        Asura_Physics_Island *pxIsland = Asura_Physics_Island::Create();
                        pxIsland->Add(pxRagdoll);
                    }


                    if (pxRagdoll->IsAsleep())
                    {
                        pxRagdoll->CheckForObjectsWakingUs();
                    }


                    pxRagdoll->SetIsInContactWithObject(false);
                }
            }
        }




        Asura_Physics_Broadphase_System::SetDynamicBroadphaseAsValid();







        Asura_Physics_Pairing::RemoveBrokenParings();






        if (IsFirstUpdateThisFrame())
        {

            for (Asura_Physics_RigidBodyInstance *pxInstance = Asura_Physics_RigidBodyInstance::GetDynamicList(); pxInstance != NULL; pxInstance = pxInstance->GetNextInstance())
            {

                if (pxInstance->IsActor()) continue;

                ASURA_ASSERT(pxInstance->GetObjectCollisionReportList() == 0, "Code bug: dynamic object collision report not cleared");
            }


            for (Asura_Physics_RigidBodyInstance *pxInstance = Asura_Physics_RigidBodyInstance::GetStaticList(); pxInstance != NULL; pxInstance = pxInstance->GetNextInstance())
            {
                ASURA_ASSERT(pxInstance->GetObjectCollisionReportList() == 0, "Code bug: static object collision report not cleared");
            }
        }



        Asura_Physics_Broadphase_System::SetDynamicBroadphaseAsInvalid();


        g_pxIslandUpdateTask->SetHeadOfQueue(Asura_Physics_Island::GetFirstIsland());
        g_pxIslandUpdateTask->SubmitTask();


        g_pxIslandUpdateTask->YieldUntilTaskFinished();



        Asura_Physics_Solver::End();



        for (Asura_Physics_RigidBodyInstance *pxInstance = Asura_Physics_RigidBodyInstance::GetDynamicList(); pxInstance != NULL; pxInstance = pxInstance->GetNextInstance())
        {
            if (!pxInstance->IsIgnore() && pxInstance->IsDynamic() && !pxInstance->IsActor())
            {
                pxInstance->CheckSleepStatus();
            }
        }


        s_bFirstUpdateThisFrame = false;
    }

    Asura_Physics_Solver::EndFrame();

    Asura_Physics_Ragdoll_System::UpdateAnimations();














}













































































































































// match: 0x010D1800
float Asura_Physics_System::GetTimeStep()
{
    return fASURA_PHYSICS_TIMESTEP;
}
// match: 0x010D1840
void Asura_Physics_System::DebuggingRender()
{
    if (!GetDisplayDebugInfo()) return;

    Asura_Physics_Broadphase_System::DebugRender();
















    Asura_Physics_Ragdoll_System::DebugRender();



























    unsigned int uNumInstances = 0;
    unsigned int uNumActiveInstances = 0;
    unsigned int uNumAwakeInstances = 0;
    unsigned int uNumActors = 0;
    unsigned int uNumActiveActors = 0;
    unsigned int uNumAwakeActors = 0;
    for (Asura_Physics_RigidBodyInstance *pxInstance = Asura_Physics_RigidBodyInstance::GetDynamicList(); pxInstance != NULL; pxInstance = pxInstance->GetNextInstance())
    {
        if (pxInstance->IsMeshDefinitionInvalid()) continue;

        pxInstance->DebuggingRender();

        uNumInstances++;
        if (!pxInstance->IsIgnore())
        {
            uNumActiveInstances++;
            if (!pxInstance->IsAsleep())
            {
                uNumAwakeInstances++;
            }
        }

        if (pxInstance->IsActor() && !pxInstance->GetActorMoveAsVehicle())
        {
            uNumActors++;
            if (!pxInstance->IsIgnore())
            {
                uNumActiveActors++;
                if (!pxInstance->IsAsleep())
                {
                    uNumAwakeActors++;
                }
            }
        }
    }


    Asura_Vector_2 xTextPosition(Asura_Primitive_Render::GetDebugFontWidth(), Asura_Primitive_Render::GetDebugFontHeight() * 2.0f);

    Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, 0xFFFF0000, "Dynamic:     %3u/%3u (%3u)", uNumAwakeInstances, uNumActiveInstances, uNumInstances);
    xTextPosition.y += Asura_Primitive_Render::GetDebugFontHeight();
    Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, 0xFFFFFF00, "Actor:       %3u/%3u (%3u)", uNumAwakeActors, uNumActiveActors, uNumActors);
    xTextPosition.y += Asura_Primitive_Render::GetDebugFontHeight();




    uNumInstances = 0;
    uNumActiveInstances = 0;
    uNumAwakeInstances = 0;
    for (Asura_Physics_RigidBodyInstance *pxInstance = Asura_Physics_RigidBodyInstance::GetStaticList(); pxInstance != NULL; pxInstance = pxInstance->GetNextInstance())
    {
        if (pxInstance->IsMeshDefinitionInvalid()) continue;

        pxInstance->DebuggingRender();

        uNumInstances++;
        if (!pxInstance->IsIgnore())
        {
            uNumActiveInstances++;
        }
    }


    Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, 0xFF00FF00, "Static:      %3u/%3u (%3u)", uNumAwakeInstances, uNumActiveInstances, uNumInstances);
    xTextPosition.y += Asura_Primitive_Render::GetDebugFontHeight();



    uNumInstances = 0;
    uNumActiveInstances = 0;
    uNumAwakeInstances = 0;
    for (Asura_Physics_RigidBodyInstance *pxInstance = Asura_Physics_RigidBodyInstance::GetExternallyControlledList(); pxInstance != NULL; pxInstance = pxInstance->GetNextInstance())
    {
        if (pxInstance->IsMeshDefinitionInvalid()) continue;

        pxInstance->DebuggingRender();

        uNumInstances++;
        if (!pxInstance->IsIgnore())
        {
            uNumActiveInstances++;
            if (!pxInstance->IsAsleep())
            {
                uNumAwakeInstances++;
            }
        }
    }


    Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, 0xFF00FFFF, "External:    %3u/%3u (%3u)", uNumAwakeInstances, uNumActiveInstances, uNumInstances);
    xTextPosition.y += Asura_Primitive_Render::GetDebugFontHeight();



    Asura_Hashed_List_It<Asura_Physics_Vehicle> xVehicleIterator(&Asura_Physics_Vehicle::GetVehicleList(), true);
    while (!xVehicleIterator.Done())
    {
        Asura_Physics_Vehicle *pxVehicle = xVehicleIterator.GetCurrent();

        pxVehicle->DebuggingRender();

        xVehicleIterator.Next();
    }




    unsigned int uNumConstraints = 0;
    unsigned int uNumActiveConstraints = 0;
    unsigned int uNumAwakeConstraints = 0;

    Asura_Physics_Constraint_System::CountOneBody(uNumConstraints, uNumActiveConstraints, uNumAwakeConstraints);
    Asura_Physics_Constraint_System::CountTwoBody(uNumConstraints, uNumActiveConstraints, uNumAwakeConstraints);

    Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, 0xFFFFFFFF, "Constraint:  %3u/%3u (%3u)", uNumAwakeConstraints, uNumActiveConstraints, uNumConstraints);
    xTextPosition.y += Asura_Primitive_Render::GetDebugFontHeight();



    Asura_Physics_Constraint_System::DebugRender();


    Asura_Physics_ForceField::DebugRenderAll();

    if (s_bDisplayDebugCollisionFX)
    {
        Asura_Physics_CollisionFX_Report_System::DebugRender();
    }



    Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, 0xFFFF00FF, "Ragdoll:     %3u/%3u", Asura_Physics_Ragdoll_System::GetNumberOfActiveRagdolls(), Asura_Physics_Ragdoll_System::GetNumberOfRagdolls());
    xTextPosition.y += Asura_Primitive_Render::GetDebugFontHeight();

}
// match: 0x010D1EC0
void Asura_Physics_System::SetGravityDirection(const Asura_AVector3 &xDirection)
{
    s_xGravityDirection = xDirection;
    s_xGravityDirection.Normalise();
}
// match: 0x010D2020
const Asura_AVector3 &Asura_Physics_System::GetGravityDirection()
{
    return s_xGravityDirection;
}
// match: 0x010D2060
bool Asura_Physics_System::DoesOBBIntersectStaticObjects(const Asura_OBB &xOBB, int iHandleOfObjectToIgnore)
{
    return Asura_Physics_Broadphase_System::DoesBoundingBoxIntersectObjects(xOBB, iHandleOfObjectToIgnore, true, false);
}
// match: 0x010D20C0
bool Asura_Physics_System::DoesOBBIntersectDynamicObjects(const Asura_OBB &xOBB, int iHandleOfObjectToIgnore)
{
    return Asura_Physics_Broadphase_System::DoesBoundingBoxIntersectObjects(xOBB, iHandleOfObjectToIgnore, false, true);
}



// match: 0x010D2120
void Asura_Physics_System::DebugRenderCanPlaceAtTest(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_Collision_Object &xObject, bool bSuccess, const Asura_Physics_EnvironmentCache_Face *pxFace)
{
    if (s_bDisplayDebugCanPlaceAtTests)
    {
        if (!Asura_Primitive_Render::IsActive())
        {
            __Asura_OutputToDebugger("Asura_Physics_System::DebugRenderCanPlaceAtTest: Primitive rendering is not enabled.\n");
        }
        const unsigned int uColour = bSuccess ? 0xFF00FF00 : 0xFFFF0000;
        Asura_Primitive_Render::SetRenderParams(2.0f, 0xB7015590, true);
        Asura_Primitive_Render::DrawBoundingBoxWorld(xObject.GetBoundingBox(), xPosition, xOrientation, uColour);
        if (pxFace != NULL)
        {
            Asura_Primitive_Render::DrawLineWorld(Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 0), Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 1), uColour);
            Asura_Primitive_Render::DrawLineWorld(Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 1), Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 2), uColour);
            Asura_Primitive_Render::DrawLineWorld(Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 2), Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 0), uColour);
        }
        Asura_Primitive_Render::UseDefaultRenderParams();
    }
}









// match: 0x010D25B0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Physics_System::CanPlaceObjectAt(const Asura_Vector_3 &xPosition, const Asura_Collision_Object &xObject, const unsigned short usFlagsOfPolysToIgnore, const int iHandleOfObjectToIgnore, const unsigned short usFlagsOfPolysToTestFor, bool bConsiderStaticObjects, bool bConsiderDynamicObjects)
{
    if (bConsiderDynamicObjects || bConsiderStaticObjects)
    {
        Asura_OBB xOBB(xObject.GetBoundingBox(), Asura_AVector3(xPosition));
        if (bConsiderDynamicObjects)
        {
            if (DoesOBBIntersectDynamicObjects(xOBB, iHandleOfObjectToIgnore))
            {
                DebugRenderCanPlaceAtTest(xPosition, Asura_Maths::IdentityMatrix3x3, xObject, false, NULL);
                return false;
            }
        }
        if (bConsiderStaticObjects)
        {
            if (DoesOBBIntersectStaticObjects(xOBB, iHandleOfObjectToIgnore))
            {
                DebugRenderCanPlaceAtTest(xPosition, Asura_Maths::IdentityMatrix3x3, xObject, false, NULL);
                return false;
            }
        }
    }

    Asura_Physics_EnvironmentCache xCache;
    Asura_Bounding_Box xBB = xObject.GetBoundingBox();
    xBB.Displace(xPosition);
    xCache.SetFlagsOfPolysToIgnore(usFlagsOfPolysToIgnore);
    xCache.SetFacesOnly(true);
    xCache.Update(xBB, 0.0f);

    if (usFlagsOfPolysToTestFor != 0xFFFF)
    {
        for (const Asura_Physics_EnvironmentCache_Face *pxFace = xCache.GetFaceList(); pxFace != NULL; pxFace = pxFace->m_pxNext)
        {
            if ((Asura_Physics_Environment::GetFaceFlags(pxFace->m_uFaceID) & usFlagsOfPolysToTestFor) == 0)
            {
                continue;
            }
            if (Asura_Physics_Environment::DoesFaceIntersectAABB(pxFace->m_uFaceID, xBB))
            {
                DebugRenderCanPlaceAtTest(xPosition, Asura_Maths::IdentityMatrix3x3, xObject, false, pxFace);
                return false;
            }
        }
    }
    else
    {
        for (const Asura_Physics_EnvironmentCache_Face *pxFace = xCache.GetFaceList(); pxFace != NULL; pxFace = pxFace->m_pxNext)
        {
            if (Asura_Physics_Environment::DoesFaceIntersectAABB(pxFace->m_uFaceID, xBB))
            {
                DebugRenderCanPlaceAtTest(xPosition, Asura_Maths::IdentityMatrix3x3, xObject, false, pxFace);
                return false;
            }
        }
    }

    DebugRenderCanPlaceAtTest(xPosition, Asura_Maths::IdentityMatrix3x3, xObject, true, NULL);
    return true;
}













// match: 0x010D2AD0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Physics_System::CanPlaceObjectAt(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_Collision_Object &xObject, const unsigned short usFlagsOfPolysToIgnore, const int iHandleOfObjectToIgnore, const unsigned short usFlagsOfPolysToTestFor, bool bConsiderStaticObjects, bool bConsiderDynamicObjects)
{
    if (bConsiderDynamicObjects || bConsiderStaticObjects)
    {
        Asura_AMatrix3x3 xOrient;
        xOrient.FromMat3(xOrientation);
        Asura_OBB xOBB(xObject.GetBoundingBox(), Asura_AVector3(xPosition), xOrient);
        if (bConsiderDynamicObjects)
        {
            if (DoesOBBIntersectDynamicObjects(xOBB, iHandleOfObjectToIgnore))
            {
                DebugRenderCanPlaceAtTest(xPosition, xOrientation, xObject, false, NULL);
                return false;
            }
        }
        if (bConsiderStaticObjects)
        {
            if (DoesOBBIntersectStaticObjects(xOBB, iHandleOfObjectToIgnore))
            {
                DebugRenderCanPlaceAtTest(xPosition, xOrientation, xObject, false, NULL);
                return false;
            }
        }
    }

    Asura_Physics_EnvironmentCache xCache;
    Asura_Vector_3 xMin(LargeFloat, LargeFloat, LargeFloat);
    Asura_Vector_3 xMax(-LargeFloat, -LargeFloat, -LargeFloat);
    Asura_Bounding_Box xBB;
    xBB.FromOBB(xObject.GetBoundingBox(), xOrientation, false);
    xBB.Displace(xPosition);
    xCache.SetFlagsOfPolysToIgnore(usFlagsOfPolysToIgnore);
    xCache.SetFacesOnly(true);
    xCache.Update(xBB, 0.0f);

    if (usFlagsOfPolysToTestFor != 0xFFFF)
    {
        for (const Asura_Physics_EnvironmentCache_Face *pxFace = xCache.GetFaceList(); pxFace != NULL; pxFace = pxFace->m_pxNext)
        {
            if ((Asura_Physics_Environment::GetFaceFlags(pxFace->m_uFaceID) & usFlagsOfPolysToTestFor) == 0)
            {
                continue;
            }
            if (Asura_Physics_Environment::DoesFaceIntersectOBB(pxFace->m_uFaceID, xObject, xPosition, xOrientation))
            {
                DebugRenderCanPlaceAtTest(xPosition, xOrientation, xObject, false, pxFace);
                return false;
            }
        }
    }
    else
    {
        for (const Asura_Physics_EnvironmentCache_Face *pxFace = xCache.GetFaceList(); pxFace != NULL; pxFace = pxFace->m_pxNext)
        {
            if (Asura_Physics_Environment::DoesFaceIntersectOBB(pxFace->m_uFaceID, xObject, xPosition, xOrientation))
            {
                DebugRenderCanPlaceAtTest(xPosition, xOrientation, xObject, false, pxFace);
                return false;
            }
        }
    }

    DebugRenderCanPlaceAtTest(xPosition, xOrientation, xObject, true, NULL);
    return true;
}













// match: 0x010D2FB0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Physics_System::CanPlaceSphereStackAt(const Asura_Bounding_Box &xBB, const Asura_Vector_3 &xPosition, unsigned short usFlagsOfPolysToIgnore, float fAllowedPenetration)
{

    Asura_OBB xOBB(xBB, Asura_AVector3(xPosition));


    bool bMultipleSpheres = true;
    if ((xBB.GetMax() + xBB.GetMin()).MagnitudeSquared() == 0.0f) { bMultipleSpheres = false; }

    Asura_Physics_SphereGroup xSphereStack(xOBB, bMultipleSpheres);

    const float fSphereRadius = xSphereStack.GetSphereRadius();
    const float fSphereRadiusSquared = fSphereRadius * fSphereRadius;

    const bool bIsSphereStack = xSphereStack.GetNumberOfSpheres() > 1;

    Asura_AVector3 xPrimaryAxis;
    xPrimaryAxis.Zero();
    float fPrimaryAxisLength = 0.0f;

    if (bIsSphereStack)
    {
        float fX = xOBB.GetHalfExtentX();
        float fY = xOBB.GetHalfExtentY();
        float fZ = xOBB.GetHalfExtentZ();

        if (fX > fY)
        {
            if (fX > fZ)
            {

                xPrimaryAxis.SetX(1.0f);
                fPrimaryAxisLength = fX;
            }
            else
            {
                xPrimaryAxis.SetZ(1.0f);
                fPrimaryAxisLength = fZ;
            }
        } else {
            if (fY > fZ)
            {

                xPrimaryAxis.SetY(1.0f);
                fPrimaryAxisLength = fY;
            }
            else
            {
                xPrimaryAxis.SetZ(1.0f);
                fPrimaryAxisLength = fZ;
            }
        }
    }

    Asura_Bounding_Box xDisplacedBox;
    xOBB.CalculateEnclosingAABB(xDisplacedBox);

    Asura_Physics_EnvironmentCache xEnvironmentCache;
    xEnvironmentCache.SetFlagsOfPolysToIgnore(usFlagsOfPolysToIgnore);
    xEnvironmentCache.Update(xDisplacedBox, 0.1f);

    Asura_AVector3 xCentreOfMass = xOBB.GetCentre();


    for (Asura_Physics_EnvironmentCache_Face *pxFace = xEnvironmentCache.GetFaceList(); pxFace != NULL; pxFace = pxFace->m_pxNext)
    {
        const Asura_AVector3 &xPV0 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 0);
        const Asura_AVector3 &xPV1 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 1);
        const Asura_AVector3 &xPV2 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 2);

        Asura_AVector3 xNormal = (xPV1 - xPV0) ^ (xPV2 - xPV0);
        xNormal.Normalise();


        for (unsigned int v = 0; v < xSphereStack.GetNumberOfSpheres(); v++)
        {
            bool bFacingTowards;
            float fHitDistance;

            if (RayIntersectsTri(xSphereStack.GetSphereCentres()[v], -xNormal, xPV0, xPV1, xPV2, bFacingTowards, fHitDistance))
            {


                const float fPenetration = fSphereRadius - Asura_Maths::Abs(fHitDistance);
                if (fPenetration > fAllowedPenetration)
                {
                    DebugRenderCanPlaceAtTest(xPosition, Asura_Maths::IdentityMatrix3x3, Asura_Collision_Box(xBB), false, pxFace);
                    return false;
                }
            }
        }


        if (bIsSphereStack)
        {
            bool bFacingTowards;
            float fHitDistance;

            if (RayIntersectsTri(xCentreOfMass, xPrimaryAxis, xPV0, xPV1, xPV2, bFacingTowards, fHitDistance))
            {


                const float fPenetration = fPrimaryAxisLength - Asura_Maths::Abs(fHitDistance);
                if (fPenetration > fAllowedPenetration)
                {
                    DebugRenderCanPlaceAtTest(xPosition, Asura_Maths::IdentityMatrix3x3, Asura_Collision_Box(xBB), false, pxFace);
                    return false;
                }
            }
        }
    }

    for (Asura_Physics_EnvironmentCache_Edge *pxEdge = xEnvironmentCache.GetEdgeList(); pxEdge != NULL; pxEdge = pxEdge->m_pxNext)
    {
        const Asura_AVector3 &xEdgeV0 = Asura_Physics_Environment::GetVertex(pxEdge->m_uEdgeVertex0ID);
        const Asura_AVector3 &xEdgeV1 = Asura_Physics_Environment::GetVertex(pxEdge->m_uEdgeVertex1ID);


        for (unsigned int v = 0; v < xSphereStack.GetNumberOfSpheres(); v++)
        {
            Asura_AVector3 xPointOnEdge;
            Asura_AVector3 xSphereCentre = xSphereStack.GetSphereCentres()[v];

            Asura_Maths::GetNearestPointOnLineSegment<Asura_AVector3>(xEdgeV0, xEdgeV1, xSphereCentre, xPointOnEdge);

            Asura_AVector3 xDisplacement = xSphereCentre - xPointOnEdge;

            float fDistanceSquared = xDisplacement.MagnitudeSquared();

            if (fDistanceSquared > 0.0f && fDistanceSquared < fSphereRadiusSquared)
            {
                const float fDistance = xDisplacement.NormaliseReturningMagnitude();

                const float fPenetration = fSphereRadius - fDistance;

                if (fPenetration > fAllowedPenetration)
                {
                    DebugRenderCanPlaceAtTest(xPosition, Asura_Maths::IdentityMatrix3x3, Asura_Collision_Box(xBB), false, NULL);
                    return false;
                }
            }
        }
    }

    DebugRenderCanPlaceAtTest(xPosition, Asura_Maths::IdentityMatrix3x3, Asura_Collision_Box(xBB), true, NULL);
    return true;
}

// match: 0x010D3C10
bool Asura_Physics_System::RayIntersectsTri(const Asura_AVector3 &alpha, const Asura_AVector3 &beta, const Asura_AVector3 &v0, const Asura_AVector3 &v1, const Asura_AVector3 &v2, bool &facingToward, float &distance)
{
    const float epsilon = 0.00001f;
    Asura_AVector3 e1 = v1 - v0;
    Asura_AVector3 e2 = v2 - v0;

    Asura_AVector3 p = beta ^ e2;

    float a = e1 * p;

    if (a > -epsilon && a < epsilon) { return false; }


    a = 1.0f / a;

    Asura_AVector3 s = alpha - v0;
    float u = (s * p) * a;

    if (u < 0.0f || u > 1.0f) { return false; }

    Asura_AVector3 q = s ^ e1;
    float v = (beta * q) * a;

    if (v < 0.0f || u + v > 1.0f) { return false; }

    float lambda = (e2 * q) * a;

    if (a < 0.0f) { facingToward = false; }
    else { facingToward = true; }

    distance = lambda;
    return true;
}

// match: 0x010D3EB0
bool Asura_Physics_System::SmallestVectorBetweenTwoLines(const Asura_AVector3 &a1, const Asura_AVector3 &a2, const Asura_AVector3 &b1, const Asura_AVector3 &b2, float &out_along_a, float &out_along_b)
{
    const Asura_AVector3 &B0 = a1;
    const Asura_AVector3 &B1 = b1;

    Asura_AVector3 M0 = a2 - a1;
    Asura_AVector3 M1 = b2 - b1;

    float a = M0 * M0;
    float b = (-M0) * M1;
    float c = M1 * M1;
    float d = M0 * (B0 - B1);
    float e = (-M1) * (B0 - B1);





    float det = (a * c) - (b * b);

    if (det <= 0.00001f)
    {
        return false;
    }

    float over_det = 1.0f / det;

    out_along_a = ((b * e) - (c * d)) * over_det;
    out_along_b = ((b * d) - (a * e)) * over_det;

    if (out_along_a <= 0.0f || out_along_a >= 1.0f)
    {
        return false;
    }
    if (out_along_b <= 0.0f || out_along_b >= 1.0f)
    {
        return false;
    }


    return true;
}


// match: 0x010D4150
Asura_AVector3 Asura_Physics_System::ClampToEdge(const Asura_AVector3 &xEdgePoint, const Asura_AVector3 &xEdgeV0, const Asura_AVector3 &xEdgeV1)
{
    Asura_AVector3 xSide = xEdgeV1 - xEdgeV0;
    const float fSideLengthSquared = xSide.MagnitudeSquared();

    if (fSideLengthSquared < 0.000001f)
    {

        return xEdgeV0;
    }

    float fLambda = ((xEdgePoint - xEdgeV0) * xSide) / fSideLengthSquared;
    fLambda = Asura_Maths::ClampToRange<float>(fLambda, 0.0f, 1.0f);

    Asura_AVector3 xPoint = (xEdgeV0 * (1.0f - fLambda)) + (xEdgeV1 * fLambda);
    return xPoint;
}







// match: 0x010D43D0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Physics_System::SweptSphereIntersectsTri(const Asura_AVector3 &xOrigin, const Asura_AVector3 &xDirection, const float fRadius, const Asura_AVector3 &xV0, const Asura_AVector3 &xV1, const Asura_AVector3 &xV2, const Asura_AVector3 &xNormal, const Asura_Physics_EnvironmentCache *const pxEnvCache, const float fMaxAllowedDistance, bool &bFacingToward, float &fDistanceToIntersection, bool &bHitEdge, Asura_AVector3 &xContactNormal)
{
    const float fEpsilon = 0.00001f;

    bool bSuccess = false;

    bHitEdge = false;
    bFacingToward = false;
    xContactNormal = xNormal;


    const float fDenominator = xNormal * xDirection;

    if (fDenominator < -fEpsilon)
    {
        bFacingToward = true;

        Asura_AVector3 xRelativeOrigin = xOrigin - xV0;


        Asura_AVector3 xIntersection = ((xRelativeOrigin - (xNormal * fRadius)) - (xDirection * (((xNormal * xRelativeOrigin) - fRadius) / fDenominator))) + xV0;


        fDistanceToIntersection = (xIntersection - (xOrigin - (xNormal * fRadius))) * xDirection;


        Asura_AVector3 xEdge1DeNormal = (xV1 - xV0) ^ xNormal;
        Asura_AVector3 xEdge2DeNormal = (xV2 - xV1) ^ xNormal;
        Asura_AVector3 xEdge3DeNormal = (xV0 - xV2) ^ xNormal;

        const float fEdge1Separation = xEdge1DeNormal * (xIntersection - xV0);
        const float fEdge2Separation = xEdge2DeNormal * (xIntersection - xV1);
        const float fEdge3Separation = xEdge3DeNormal * (xIntersection - xV2);



        bool bHitWithinEdge1 = fEdge1Separation < fEpsilon;
        bool bHitWithinEdge2 = fEdge2Separation < fEpsilon;
        bool bHitWithinEdge3 = fEdge3Separation < fEpsilon;

        if (bHitWithinEdge1 && bHitWithinEdge2 && bHitWithinEdge3)
        {
            bSuccess = true;

        } else {






            unsigned int uEdgePassCount = 0;

            uEdgePassCount += bHitWithinEdge1 ? 1 : 0;
            uEdgePassCount += bHitWithinEdge2 ? 1 : 0;
            uEdgePassCount += bHitWithinEdge3 ? 1 : 0;



            Asura_AVector3 xEdgeRayOrigin = Asura_Maths::ZeroAVector3;

            if (uEdgePassCount > 1)
            {
                Asura_AVector3 xLineStart;
                Asura_AVector3 xLineEnd;


                if (!bHitWithinEdge1)
                {
                    xEdgeRayOrigin = xIntersection - ((xEdge1DeNormal * fEdge1Separation) / xEdge1DeNormal.MagnitudeSquared());
                    xEdgeRayOrigin = ClampToEdge(xEdgeRayOrigin, xV0, xV1);
                    xLineStart = xV0;
                    xLineEnd = xV1;
                }
                else if (!bHitWithinEdge2)
                {
                    xEdgeRayOrigin = xIntersection - ((xEdge2DeNormal * fEdge2Separation) / xEdge2DeNormal.MagnitudeSquared());
                    xEdgeRayOrigin = ClampToEdge(xEdgeRayOrigin, xV1, xV2);
                    xLineStart = xV1;
                    xLineEnd = xV2;
                }
                else
                {
                    xEdgeRayOrigin = xIntersection - ((xEdge3DeNormal * fEdge3Separation) / xEdge3DeNormal.MagnitudeSquared());
                    xEdgeRayOrigin = ClampToEdge(xEdgeRayOrigin, xV2, xV0);
                    xLineStart = xV2;
                    xLineEnd = xV0;
                }

                bSuccess = Asura_Maths::RayIntersectsSphere(Asura_Vector_3(xEdgeRayOrigin), Asura_Vector_3(-xDirection), Asura_Vector_3(xOrigin), fRadius + fEpsilon, &fDistanceToIntersection);



                if (!bSuccess)
                {
                    float fAllowedSphereMovement = 1.0f;


                    bSuccess = SweptSphereVsLineSegment(fRadius, xOrigin, xDirection * fMaxAllowedDistance, xLineStart, xLineEnd, xEdgeRayOrigin, fAllowedSphereMovement);
                    if (bSuccess)
                    {
                        fDistanceToIntersection = fAllowedSphereMovement * fMaxAllowedDistance;
                    }
                }

            } else {


                if (bHitWithinEdge1)
                {
                    xEdgeRayOrigin = xV2;
                }
                else if (bHitWithinEdge2)
                {
                    xEdgeRayOrigin = xV0;

                } else {

                    xEdgeRayOrigin = xV1;
                }


                bSuccess = Asura_Maths::RayIntersectsSphere(Asura_Vector_3(xEdgeRayOrigin), Asura_Vector_3(-xDirection), Asura_Vector_3(xOrigin), fRadius + fEpsilon, &fDistanceToIntersection);
            }

            bHitEdge = bSuccess;


            if (bSuccess && pxEnvCache)
            {
                bool bFound = false;

                if (uEdgePassCount > 1)
                {




                    for (const Asura_Physics_EnvironmentCache_Edge *pxEdge = pxEnvCache->GetEdgeList(); pxEdge != NULL; pxEdge = pxEdge->m_pxNext)
                    {
                        const Asura_AVector3 &xEdgeV0 = Asura_Physics_Environment::GetVertex(pxEdge->m_uEdgeVertex0ID);
                        const Asura_AVector3 &xEdgeV1 = Asura_Physics_Environment::GetVertex(pxEdge->m_uEdgeVertex1ID);

                        if (!bHitWithinEdge1)
                        {


                            if ((xEdgeV0.ApproximatelyEquals(xV0) && xEdgeV1.ApproximatelyEquals(xV1)) || (xEdgeV0.ApproximatelyEquals(xV1) && xEdgeV1.ApproximatelyEquals(xV0)))
                            {
                                bFound = true;
                                break;
                            }
                        }
                        else if (!bHitWithinEdge2)
                        {


                            if ((xEdgeV0.ApproximatelyEquals(xV1) && xEdgeV1.ApproximatelyEquals(xV2)) || (xEdgeV0.ApproximatelyEquals(xV2) && xEdgeV1.ApproximatelyEquals(xV1)))
                            {
                                bFound = true;
                                break;
                            }
                        }
                        else if (!bHitWithinEdge3)
                        {


                            if ((xEdgeV0.ApproximatelyEquals(xV2) && xEdgeV1.ApproximatelyEquals(xV0)) || (xEdgeV0.ApproximatelyEquals(xV0) && xEdgeV1.ApproximatelyEquals(xV2)))
                            {
                                bFound = true;
                                break;
                            }

                        }

                    }
                } else {


                    for (const Asura_Physics_EnvironmentCache_Vertex *pxVertex = pxEnvCache->GetVertexList(); pxVertex != NULL; pxVertex = pxVertex->m_pxNext)
                    {
                        const Asura_AVector3 &xVertex = Asura_Physics_Environment::GetVertex(pxVertex->m_uVertexID);
                        if (xVertex.ApproximatelyEquals(xEdgeRayOrigin))
                        {
                            bFound = true;
                            break;
                        }
                    }
                }

                if (bFound)
                {

                    xContactNormal = (xOrigin + (xDirection * fDistanceToIntersection)) - Asura_AVector3(xEdgeRayOrigin);
                    xContactNormal.Normalise();
                }
            }
        }
    }

    return bSuccess;
}
// match: 0x010D5370
bool Asura_Physics_System::SweptSphereVsEdge(const float fSphereRadius, const Asura_AVector3 &xSphereStart, const Asura_AVector3 &xSphereDir, const Asura_AVector3 &xLineStart, const Asura_AVector3 &xLineEnd, Asura_AVector3 &xCollisionPoint, float &fAllowedSphereMovement)
{
    bool bHitSomething = false;

    fAllowedSphereMovement = 1.0f;


    if (SweptSphereVsLineSegment(fSphereRadius, xSphereStart, xSphereDir, xLineStart, xLineEnd, xCollisionPoint, fAllowedSphereMovement))
    {
        bHitSomething = true;
    }



    if (SweptSphereVsPoint(fSphereRadius, xSphereStart, xSphereDir, xLineStart, xCollisionPoint, fAllowedSphereMovement))
    {
        bHitSomething = true;
    }

    if (SweptSphereVsPoint(fSphereRadius, xSphereStart, xSphereDir, xLineEnd, xCollisionPoint, fAllowedSphereMovement))
    {
        bHitSomething = true;
    }


    return bHitSomething;
}
// match: 0x010D5480
bool Asura_Physics_System::SweptSphereVsPoint(const float fSphereRadius, const Asura_AVector3 &xSphereStart, const Asura_AVector3 &xSphereDir, const Asura_AVector3 &xPoint, Asura_AVector3 &xCollisionPoint, float &fAllowedSphereMovement)
{
    Asura_AVector3 xAlpha = xSphereStart - xPoint;



    const float fA = xSphereDir * xSphereDir;
    const float fB = 2.0f * (xAlpha * xSphereDir);
    const float fC = (xAlpha * xAlpha) - (fSphereRadius * fSphereRadius);

    if (Asura_Maths::Abs(fA) < 0.000001f) return false;

    float fDeterminant = (fB * fB) - (4.0f * fA * fC);

    if (fDeterminant < 0.0f) return false;

    float fSqrtDeterminant = Asura_Maths::Sqrt(fDeterminant);

    float fDenom = 1.0f / (fA * 2.0f);



    float fLambda = (-fB - fSqrtDeterminant) * fDenom;

    if (fLambda >= 0.0f && fLambda <= fAllowedSphereMovement)
    {
        fAllowedSphereMovement = fLambda;
        xCollisionPoint = xPoint;
        return true;
    }

    return false;

}

// match: 0x010D5680
bool Asura_Physics_System::SweptSphereVsLineSegment(const float fSphereRadius, const Asura_AVector3 &xSphereStart, const Asura_AVector3 &xSphereDir, const Asura_AVector3 &xLineStart, const Asura_AVector3 &xLineEnd, Asura_AVector3 &xCollisionPoint, float &fAllowedSphereMovement)
{
    Asura_AVector3 xAlpha = xSphereStart - xLineStart;
    Asura_AVector3 xLineDir = xLineEnd - xLineStart;



    const float fLineDirSqd = xLineDir * xLineDir;
    const float fLineDirDotSphereDir = xSphereDir * xLineDir;
    const float fAlphaDotLineDir = xAlpha * xLineDir;

    const float fRadiusSquared = fSphereRadius * fSphereRadius;

    float fA = ((xSphereDir * xSphereDir) * fLineDirSqd) - (fLineDirDotSphereDir * fLineDirDotSphereDir);
    float fB = 2.0f * (((xAlpha * xSphereDir) * fLineDirSqd) - (fAlphaDotLineDir * fLineDirDotSphereDir));
    float fC = (((xAlpha * xAlpha) - fRadiusSquared) * fLineDirSqd) - (fAlphaDotLineDir * fAlphaDotLineDir);

    if (Asura_Maths::Abs(fA) < 0.000001f) return false;

    float fDeterminant = (fB * fB) - (4.0f * fA * fC);
    if (fDeterminant < 0.0f) return false;

    float fDenom = 1.0f / (fA * 2.0f);

    float fSqrtDet = Asura_Maths::Sqrt(fDeterminant);


    float fLambda = (-fB - fSqrtDet) * fDenom;








    if (fLambda >= 0.0f && fLambda <= 1.0f)
    {
        float fMu = ((xAlpha + (xSphereDir * fLambda)) * xLineDir) / fLineDirSqd;

        if (fMu >= 0.0f && fMu <= 1.0f)
        {

            xCollisionPoint = xLineStart + (xLineDir * fMu);



            if (fLambda == 0.0f)
            {
                Asura_AVector3 xCollisionToCentre = xSphereStart - xCollisionPoint;

                if ((xCollisionToCentre * xSphereDir) > 0.0f)
                {
                    return false;
                }
            }

            fAllowedSphereMovement = fLambda;

            return true;
        }
    }


    fLambda = (-fB + fSqrtDet) * fDenom;

    if (fLambda >= 0.0f && fLambda <= 1.0f)
    {
        float fMu = ((xAlpha + (xSphereDir * fLambda)) * xLineDir) / fLineDirSqd;

        if (fMu >= 0.0f && fMu <= 1.0f)
        {

            xCollisionPoint = xLineStart + (xLineDir * fMu);



            if (fLambda == 0.0f)
            {
                Asura_AVector3 xCollisionToCentre = xSphereStart - xCollisionPoint;

                if ((xCollisionToCentre * xSphereDir) > 0.0f)
                {
                    return false;
                }
            }

            fAllowedSphereMovement = fLambda;

            return true;
        }
    }


    return false;
}
// match: 0x010D5C50
float Asura_Physics_System::SquaredDistanceBetweenLineSegments(const Asura_AVector3 &xSeg0Start, const Asura_AVector3 &xSeg0End, const Asura_AVector3 &xSeg1Start, const Asura_AVector3 &xSeg1End)
{



    Asura_AVector3 xDir0 = xSeg0End - xSeg0Start;
    Asura_AVector3 xDir1 = xSeg1End - xSeg1Start;
    Asura_AVector3 xDisp = xSeg0Start - xSeg1Start;

    const float fA = xDir0 * xDir0;
    const float fB = xDir0 * xDir1;
    const float fC = xDir1 * xDir1;
    const float fD = xDir0 * xDisp;
    const float fE = xDir1 * xDisp;

    const float fDet = (fA * fC) - (fB * fB);

    float fSNum;
    float fTNum;
    float fSDenom = fDet;
    float fTDenom = fDet;

    if (fDet < 0.00001f)
    {
        fSNum = 0.0f;
        fSDenom = fA;

        fTNum = fE;
        fTDenom = fC;

    } else {

        fSNum = (fB * fE) - (fC * fD);
        fTNum = (fA * fE) - (fB * fD);
    }


    if (fSNum < 0.0f)
    {
        fSNum = 0.0f;
        fTNum = fE;
        fTDenom = fC;
    }
    else if (fSNum > fSDenom)
    {
        fSNum = fSDenom;
        fTNum = fE + fB;
        fTDenom = fC;
    }


    if (fTNum < 0.0f)
    {
        fTNum = 0.0f;
        float fNewSNum = -fD;

        if (fNewSNum < 0.0f)
        {
            fSNum = 0.0f;
        }
        else if (fNewSNum > fA)
        {
            fSNum = fSDenom;

        } else {

            fSNum = fNewSNum;
            fSDenom = fA;
        }
    }
    else if (fTNum > fTDenom)
    {
        fTNum = fTDenom;

        float fNewSNum = -fD + fB;

        if (fNewSNum < 0.0f)
        {
            fSNum = 0.0f;
        }
        else if (fNewSNum > fA)
        {
            fSNum = fSDenom;

        } else {

            fSNum = fNewSNum;
            fSDenom = fA;
        }
    }

    const float fS = fSNum / fSDenom;
    const float fT = fTNum / fTDenom;

    Asura_AVector3 xV = (xDisp + (xDir0 * fS)) - (xDir1 * fT);

    return xV.MagnitudeSquared();
}
// match: 0x010D61C0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Physics_System::MoveParticle(Asura_Vector_3 &xPosition, Asura_Vector_3 &xVelocity, float fElasticity, unsigned short usFlagsOfPolysToIgnore)
{
    bool bCollisionOccurred = false;


    Asura_Vector_3 xDisplacement = xVelocity * Asura_Timers::GetGameTimeSlice();

    Asura_Bounding_Box xBB;

    {
        Asura_Vector_3 xEnd = xPosition + xDisplacement;

        xBB.Reset();
        xBB.Set(xPosition);
        xBB.Set(xEnd);
    }

    Asura_Physics_EnvironmentCache xCache;
    xCache.SetFacesOnly(true);
    xCache.SetFlagsOfPolysToIgnore(usFlagsOfPolysToIgnore);
    xCache.Update(xBB, 0.0f);

    for (unsigned int uMoves = 0; uMoves < 2; uMoves++)
    {
        float fLeastDistance = 1.0f;

        Asura_Vector_3 xFaceNormal(0.0f, 0.0f, 1.0f);

        for (const Asura_Physics_EnvironmentCache_Face *pxFace = xCache.GetFaceList(); pxFace != NULL; pxFace = pxFace->m_pxNext)
        {
            const Asura_AVector3 &xV0 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 0);
            const Asura_AVector3 &xV1 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 1);
            const Asura_AVector3 &xV2 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 2);

            bool bFacingTowards;
            float fLambda;


            if (RayIntersectsTri(Asura_AVector3(xPosition), Asura_AVector3(xDisplacement), xV0, xV1, xV2, bFacingTowards, fLambda))
            {
                if (fLambda >= 0.0f && fLambda < fLeastDistance && bFacingTowards)
                {
                    fLeastDistance = fLambda;
                    xFaceNormal = (xV1 - xV0) ^ (xV2 - xV0);
                }
            }


        }

        if (fLeastDistance < 1.0f)
        {

            {
                xFaceNormal.Normalise();

                float fMagOfPerpImp = (xFaceNormal * xVelocity) * (1.0f + fElasticity);
                xVelocity -= xFaceNormal * fMagOfPerpImp;

                float fL = (xFaceNormal * xDisplacement) * (1.0f + fElasticity);
                xDisplacement -= xFaceNormal * fL;
            }

            fLeastDistance -= 0.01f;
            bCollisionOccurred = true;
        }

        if (fLeastDistance > 0.0f) { xPosition += xDisplacement * fLeastDistance; }

        if (fLeastDistance > 0.9f) { return bCollisionOccurred; }



        {
            Asura_Vector_3 xEnd = xPosition + xDisplacement;

            xBB.Reset();
            xBB.Set(xPosition);
            xBB.Set(xEnd);

            xCache.Update(xBB, 0.0f);
        }

    }

    return bCollisionOccurred;
}


// match: 0x010D69D0
static bool ConsoleCmd_Physics_WakeAllObjects(bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf(L"Physics.WakeAllObjects");
        Asura_CommandConsole::Printf(L"    Wakes all existing physics objects.");
    }
    else
    {
        for (Asura_Physics_RigidBodyInstance *pxInstance = Asura_Physics_RigidBodyInstance::GetDynamicList(); pxInstance != NULL; pxInstance = pxInstance->GetNextInstance())
        {
            pxInstance->WakeUp();
        }
    }

    return true;
}


// match: 0x010D67B0
void Asura_Physics_System::AddConsoleCommands()
{

    Asura_CommandConsole::AddCmd(L"Physics.WakeAllObjects", ConsoleCmd_Physics_WakeAllObjects);

    Asura_CommandConsole::AddVar(L"Physics.NewVehicleMethod", &s_bUseNewVehicleMethod);

    Asura_CommandConsole::AddVar(L"Physics.Render", &s_bDisplayDebugInfo);
    Asura_CommandConsole::AddVar(L"Physics.RenderEnvCaches", &s_bDisplayDebugEnvCaches);
    Asura_CommandConsole::AddVar(L"Physics.RenderBroadphaseBBs", &s_bDisplayDebugBroadphaseBBs);

    Asura_CommandConsole::AddVar(L"Physics.RenderCollisionFX", &s_bDisplayDebugCollisionFX);

    Asura_CommandConsole::AddVar(L"Physics.RenderCanPlaceAtTests", &s_bDisplayDebugCanPlaceAtTests);
    Asura_CommandConsole::AddVar(L"Physics.RenderMovementQueries", &s_bDisplayDebugMovementQueries);
    Asura_CommandConsole::AddVar(L"Physics.RenderVehicleQueries", &s_bDisplayDebugVehicleQueries);

    Asura_CommandConsole::AddVar(L"Physics.Solver.AngPositionCoeff", &Asura_Physics_Solver_ConeTwistConstraint::s_fAngularPositionCoefficient, -3.0f, 3.0f);
    Asura_CommandConsole::AddVar(L"Physics.Solver.AngVelocityCoeff", &Asura_Physics_Solver_ConeTwistConstraint::s_fAngularVelocityCoefficient, -3.0f, 3.0f);
    Asura_CommandConsole::AddVar(L"Physics.Solver.LinPositionCoeff", &Asura_Physics_Solver_ConeTwistConstraint::s_fLinearPositionCoefficient, -3.0f, 3.0f);
    Asura_CommandConsole::AddVar(L"Physics.Solver.LinVelocityCoeff", &Asura_Physics_Solver_ConeTwistConstraint::s_fLinearVelocityCoefficient, -3.0f, 3.0f);

    Asura_CommandConsole::AddVar(L"Physics.Solver.RagdollJointDrag", &s_fRagdollJointDrag, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Physics.Solver.RagdollJointAlpha", &s_fRagdollJointAlpha, 0.0f, 100.0f);


    Asura_Physics_Broadphase_System::AddConsoleCmdsAndVars();


}
