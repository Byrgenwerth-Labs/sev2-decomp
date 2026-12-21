#include "Physics/Asura_Physics_Ragdoll.h"
#include "Physics/Asura_Physics_Ragdoll_Description.h"
#include "Physics/Asura_Physics.h"
#include "Physics/Asura_Physics_Solver.h"
#include "Physics/Asura_Physics_Island.h"
#include "Physics/Asura_Physics_RestFrame.h"
#include "Physics/Asura_Physics_CCD.h"
#include "Physics/Asura_Physics_ContactCluster.h"
#include "Physics/Asura_Physics_CollisionFX_Report.h"
#include "Physics/Constraints/Asura_Physics_Constraint_List.h"
#include "Core/Asura_StaticBVH.h"
#include "Core/Asura_MempoolFactory_Template.h"
#include "Core/Threads/Asura_Task_Queue.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "Mesh/Asura_CollisionMesh.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Interface/Asura_CommandConsole.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Animation/Asura_AnimationController_Group.h"
const float fTOTAL_TIME_IN_CONTACT_BEFORE_SLEEPING = 10.0f;
const float fTOTAL_TIME_MOTIONLESS_BEFORE_SLEEPING = 0.5f;
static float dvs_fRagdollAnimationInheritance = 0.2f;
static bool dbg_bInheritBoneVelocities = true;
static float dbg_fDefaultCollisionObjectDrag = 0.998f;

static unsigned int g_uDebugRenderCategory;
static Asura_Task_Queue<Asura_Physics_RagdollList> *g_pxRagdollUpdateTask;
static Asura_Physics_RagdollList *g_pxRagdollUpdateList;

























// data: 0x01BD1780
Asura_MempoolFactory_Template<Asura_Physics_Ragdoll> Asura_Physics_Ragdoll_System::s_xFactory(16); // dynamic initializer 0x018C7E20
// data: 0x01BD1788
Asura_TemplateHashTree<Asura_Physics_Ragdoll_Description> Asura_Physics_Ragdoll_System::s_xRagdollDescriptionTree; // dynamic initializer 0x018C7E80













// match: 0x0110C0B0
// Asura_Physics_RagdollList::Asura_Physics_RagdollList
Asura_Physics_RagdollList::Asura_Physics_RagdollList(Asura_Physics_Ragdoll *pxRagdoll, Asura_Physics_RagdollList *pxList)
{

    m_pxRagdoll = pxRagdoll;
    m_pxNext = pxList;
}
// pdbx: overlap: the first line entry of Asura_Physics_RagdollList::~Asura_Physics_RagdollList is line 83, but line 80 is the first free one
// match: 0x0110C230
// Asura_Physics_RagdollList::~Asura_Physics_RagdollList
Asura_Physics_RagdollList::~Asura_Physics_RagdollList()
{
    if (m_pxNext != NULL) {
        return;
    }
} // pdbx: the closing brace's line entry is line 85
// pdbx: overlap: the first line entry of Asura_Physics_RagdollList::GetNext is line 88, but line 89 is the first free one
// match: 0x01115D40
// Asura_Physics_RagdollList::GetNext
Asura_Physics_RagdollList *Asura_Physics_RagdollList::GetNext() const
{ return m_pxNext; }
// pdbx: overlap: the first line entry of Asura_Physics_RagdollList::GetRagdoll is line 90, but line 94 is the first free one
// match: 0x0110BE90
// Asura_Physics_RagdollList::GetRagdoll
Asura_Physics_Ragdoll *Asura_Physics_RagdollList::GetRagdoll() const
{ return m_pxRagdoll; }


// match: 0x0110B880
// Asura_Physics_Ragdoll_CFX_Reporter::CreateReports
void Asura_Physics_Ragdoll_CFX_Reporter::CreateReports(unsigned int uEntityGuid) const
{
    if (m_fVelocityDotNormal > 0.0f)
    {

        Asura_AVector3 xRelVelocity = m_xUnscaledVelocity / Asura_Physics_Ragdoll_System::GetTimeSlice();
        if (m_uHitEntity)
        {
            Asura_Physics_CollisionFX_Report_System::AddReport(m_xPosition, xRelVelocity, uEntityGuid, -1, m_uHitEntity, m_iHitEntityPhysicsHandle, m_xNormal);
        }
        else
        {
            Asura_Physics_CollisionFX_Report_System::AddReport(m_xPosition, xRelVelocity, m_xNormal, uEntityGuid, m_iHitEntityPhysicsHandle, m_uEnvironmentFaceID);
        }
    }
}


// match: 0x0110B9C0
// Asura_Physics_Ragdoll_System::Initialise
void Asura_Physics_Ragdoll_System::Initialise()
{






    Asura_CommandConsole::AddVar(L"Physics.RagdollAnimationInheritance", &dvs_fRagdollAnimationInheritance, 0.0f, 10.0f);


    g_uDebugRenderCategory = Asura_Primitive_Render::RegisterCategory("Physics:Ragdoll", true);


    g_pxRagdollUpdateTask = new Asura_Task_Queue<Asura_Physics_RagdollList>(Asura_Physics_Ragdoll_System::UpdateRagdollThread);
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_System::Reset is line 142, but line 139 is the first free one
// match: 0x0110BAB0
// Asura_Physics_Ragdoll_System::Reset
void Asura_Physics_Ragdoll_System::Reset()
{
    Asura_Physics_Ragdoll_System::s_xFactory.Reset();



}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_System::Shutdown is line 152, but line 149 is the first free one
// match: 0x0110BB00
// Asura_Physics_Ragdoll_System::Shutdown
void Asura_Physics_Ragdoll_System::Shutdown()
{
    Asura_Physics_Ragdoll_System::s_xFactory.Reset();
    Asura_Physics_Ragdoll_System::s_xRagdollDescriptionTree.Reset();
    if (g_pxRagdollUpdateTask != NULL) {
    } else {
    }
    g_pxRagdollUpdateTask = NULL;
} // pdbx: the closing brace's line entry is line 157
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_System::GetTimeSlice is line 160, but line 161 is the first free one
// match: 0x0110BBD0
// Asura_Physics_Ragdoll_System::GetTimeSlice
float Asura_Physics_Ragdoll_System::GetTimeSlice()
{
    return Asura_Physics_System::GetTimeSlice();
} // pdbx: the closing brace's line entry is line 162
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_System::UpdateRagdollThread is line 165, but line 168 is the first free one
// match: 0x0110BC20
// Asura_Physics_Ragdoll_System::UpdateRagdollThread
void Asura_Physics_Ragdoll_System::UpdateRagdollThread(Asura_Physics_RagdollList *pxEntry)
{
    Asura_Physics_Ragdoll *pxRagdoll;
    pxRagdoll = pxEntry->GetRagdoll();
    pxRagdoll->ResetCFX();

    pxRagdoll->MoveWithRestFrame();



    pxRagdoll->CheckSleepiness();

    pxRagdoll->Update();



    pxRagdoll->ReportCFX();


    pxRagdoll->UpdateBroadphaseAABB();
}


// match: 0x0110BED0
// Asura_Physics_Ragdoll_System::TriggerRagdollUpdate
void Asura_Physics_Ragdoll_System::TriggerRagdollUpdate()
{
    Asura_Physics_Ragdoll *pxRagdoll;
    Asura_TrackingHandlePool_Iterator<Asura_Physics_Ragdoll> xIterator = Asura_Physics_Ragdoll_System::s_xFactory.GetPool()->GetIterator();
    ASURA_ASSERT(g_pxRagdollUpdateList == NULL, "Code bug: list should be empty at this point");
    g_pxRagdollUpdateList = NULL;


    xIterator.Begin();
    for (; !xIterator.End(); xIterator.Next()) {
        pxRagdoll = xIterator.GetCurrentPointer();
        g_pxRagdollUpdateList = new Asura_Physics_RagdollList(pxRagdoll, g_pxRagdollUpdateList);
    }


    if (g_pxRagdollUpdateList != NULL) {

        g_pxRagdollUpdateTask->SetHeadOfQueue(g_pxRagdollUpdateList);
        g_pxRagdollUpdateTask->SubmitTask();


    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_System::FinishRagdollUpdate is line 222, but line 219 is the first free one
// match: 0x0110C100
// Asura_Physics_Ragdoll_System::FinishRagdollUpdate
void Asura_Physics_Ragdoll_System::FinishRagdollUpdate()
{
    if (g_pxRagdollUpdateList != NULL) {
        g_pxRagdollUpdateTask->YieldUntilTaskFinished();


        if (g_pxRagdollUpdateList != NULL) {
        } else {
        }
        g_pxRagdollUpdateList = NULL;
    }
} // pdbx: the closing brace's line entry is line 232
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_System::UpdateAnimations is line 235, but line 234 is the first free one
// match: 0x0110C2D0
// Asura_Physics_Ragdoll_System::UpdateAnimations
void Asura_Physics_Ragdoll_System::UpdateAnimations()
{
    Asura_Physics_Ragdoll *pxRagdoll;
    Asura_TrackingHandlePool_Iterator<Asura_Physics_Ragdoll> xIterator = Asura_Physics_Ragdoll_System::s_xFactory.GetPool()->GetIterator();
    xIterator.Begin();
    for (; !xIterator.End(); xIterator.Next()) {
        pxRagdoll = xIterator.GetCurrentPointer();


        pxRagdoll->UpdateAnimation();
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_System::DebugRender is line 252, but line 249 is the first free one
// match: 0x0110C3B0
// Asura_Physics_Ragdoll_System::DebugRender
void Asura_Physics_Ragdoll_System::DebugRender()
{
    Asura_Physics_Ragdoll *pxRagdoll;
    Asura_Primitive_Render::SetRenderParams(0.0f, g_uDebugRenderCategory, true);
    Asura_TrackingHandlePool_Iterator<Asura_Physics_Ragdoll> xIterator = Asura_Physics_Ragdoll_System::s_xFactory.GetPool()->GetIterator();

    xIterator.Begin();
    for (; !xIterator.End(); xIterator.Next()) {
        pxRagdoll = xIterator.GetCurrentPointer();
        pxRagdoll->DebugRender();
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_System::GetRagdollDescription is line 267, but line 264 is the first free one
// match: 0x0110C4B0
// Asura_Physics_Ragdoll_System::GetRagdollDescription
Asura_Physics_Ragdoll_Description *Asura_Physics_Ragdoll_System::GetRagdollDescription(const Asura_String &xName)
{
    return Asura_Physics_Ragdoll_System::s_xRagdollDescriptionTree.GetDataByHash(xName.GetHash(), true);
} // pdbx: the closing brace's line entry is line 269
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_System::GetRagdollDescription is line 272, but line 271 is the first free one
// match: 0x0110C510
// Asura_Physics_Ragdoll_System::GetRagdollDescription
const Asura_Physics_Ragdoll_Description *Asura_Physics_Ragdoll_System::GetRagdollDescription(const unsigned int uHashID)
{
    return Asura_Physics_Ragdoll_System::s_xRagdollDescriptionTree.GetDataByHash(uHashID, true);
} // pdbx: the closing brace's line entry is line 274
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_System::CreateNewRagdollDescription is line 278, but line 278 is the first free one
// match: 0x0110C570
// Asura_Physics_Ragdoll_System::CreateNewRagdollDescription
Asura_Physics_Ragdoll_Description *Asura_Physics_Ragdoll_System::CreateNewRagdollDescription(const Asura_String &xName)
{
    Asura_Physics_Ragdoll_Description *pxRagdollDescription;
    pxRagdollDescription = Asura_Physics_Ragdoll_System::s_xRagdollDescriptionTree.GetDataByHash(xName.GetHash(), true);
    if (pxRagdollDescription != NULL) {
        return NULL;
    }
    pxRagdollDescription = Asura_Physics_Ragdoll_System::s_xRagdollDescriptionTree.AddNode(xName.GetHash());
    if (pxRagdollDescription != NULL) {
        pxRagdollDescription->SetName(xName);
    }
    return pxRagdollDescription;
} // pdbx: the closing brace's line entry is line 288
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_System::CreateRagdoll is line 293, but line 294 is the first free one
// match: 0x0110C670
// Asura_Physics_Ragdoll_System::CreateRagdoll
int Asura_Physics_Ragdoll_System::CreateRagdoll(const Asura_Physics_Ragdoll_Description &xRagdollDesc, Asura_Animation *pxAnim, const Asura_Vector_3 &xAnimPos, const Asura_Matrix_3x3 &xAnimOri, float fTweenDuration)
{
    if (!pxAnim)
    {
        ASURA_ASSERT(false, "Invalid pxAnim pointer");
        return -1;
    }
    if (!pxAnim->GetSkin())
    {
        ASURA_ASSERT(false, "Invalid skin pointer");
        return -1;
    }
    if (xRagdollDesc.GetNumberOfHierarchyNodes() != static_cast<unsigned int>(pxAnim->GetSkin()->NumberOfBones))
    {
        return -1;
    }
    int iHandle = s_xFactory.CreateInstance();
    if (iHandle == -1)
    {
        return iHandle;
    }
    Asura_Physics_Ragdoll *pxRagdoll = s_xFactory.GetInstancePointer(iHandle);
    pxRagdoll->Initialise(pxAnim, &xRagdollDesc, xAnimPos, xAnimOri, fTweenDuration);
    return iHandle;
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_System::DestroyRagdoll is line 328, but line 325 is the first free one
// match: 0x0110C860
// Asura_Physics_Ragdoll_System::DestroyRagdoll
void Asura_Physics_Ragdoll_System::DestroyRagdoll(const int iHandle)
{
    Asura_Physics_Ragdoll *pxRagdoll = s_xFactory.GetInstancePointer(iHandle);
    if (pxRagdoll == NULL)
    {
        ASURA_ASSERTF(false, "Ragdoll not found for given handle: %i", iHandle);
        return;
    }
    pxRagdoll->Shutdown();
    s_xFactory.DestroyInstance(iHandle);
}

































// match: 0x0110C960
// Asura_Physics_Ragdoll_System::GetNumberOfActiveRagdolls
unsigned int Asura_Physics_Ragdoll_System::GetNumberOfActiveRagdolls()
{
    unsigned int uNumberActive;
    Asura_Physics_Ragdoll *pxRagdoll;
    uNumberActive = 0u;
    Asura_TrackingHandlePool_Iterator<Asura_Physics_Ragdoll> xIterator = Asura_Physics_Ragdoll_System::s_xFactory.GetPool()->GetIterator();



    xIterator.Begin();
    for (; !xIterator.End(); xIterator.Next()) {
        pxRagdoll = xIterator.GetCurrentPointer();

        if (!pxRagdoll->IsAsleep()) {
            uNumberActive = uNumberActive + 1;
        }
    }
    return uNumberActive;
} // pdbx: the closing brace's line entry is line 403
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_System::GetNumberOfRagdolls is line 406, but line 404 is the first free one
// match: 0x0110CA60
// Asura_Physics_Ragdoll_System::GetNumberOfRagdolls
unsigned int Asura_Physics_Ragdoll_System::GetNumberOfRagdolls()
{
    unsigned int uNumber;
    uNumber = 0u;
    Asura_TrackingHandlePool_Iterator<Asura_Physics_Ragdoll> xIterator = Asura_Physics_Ragdoll_System::s_xFactory.GetPool()->GetIterator();
    xIterator.Begin();
    for (; !xIterator.End(); xIterator.Next()) {
        uNumber = uNumber + 1;
    }
    return uNumber;
} // pdbx: the closing brace's line entry is line 415
// match: 0x0110CB40
// Asura_Physics_Ragdoll::GetWorldSpaceBones
void Asura_Physics_Ragdoll::GetWorldSpaceBones(const Asura_Vector_3 &xBaseOffset, const Asura_Vector_3 &xAnimPos, const Asura_Matrix_3x3 &xAnimOri, Asura_Vector_3 *pxPositions, Asura_Matrix_3x3 *pxOrientations) const
{
    const Asura_Hierarchy_Tween *pxTweenStorage = m_pxAnim->GetTweenStore();
    if (!pxTweenStorage || !pxTweenStorage->HasBoneData())
    {
        return;
    }
    const unsigned int uNumberOfNodes = m_pxRagdollDesc->GetNumberOfHierarchyNodes();
    for (unsigned int i = 0; i < uNumberOfNodes; ++i)
    {
        Asura_Matrix_3x3 xBoneOri;
        Asura_Vector_3 xBonePos;
        pxTweenStorage->GetBoneData(i).GetOrientation(xBoneOri);
        pxTweenStorage->GetBoneData(i).GetPosition(xBonePos);
        if (pxTweenStorage->IsPositionDataInWorldspace())
        {
            pxPositions[i] = xBonePos;
            pxOrientations[i] = xBoneOri;
        }
        else
        {
            if (i)
            {
                const int iParentIndex = m_pxAnim->GetSkin()->ParentBone[i];
                ASURA_ASSERT(iParentIndex>=0 && iParentIndex<static_cast<int>(i), "Error in hierarchy - bone has parent out of expected index range");
                pxPositions[i] = xBonePos * pxOrientations[iParentIndex] + pxPositions[iParentIndex];
                pxOrientations[i] = pxOrientations[iParentIndex] * xBoneOri;
            }
            else
            {
                pxPositions[i] = (xBonePos + xBaseOffset) * xAnimOri + xAnimPos;
                pxOrientations[i] = xAnimOri * xBoneOri;
            }
        }
    }
}
// match: 0x0110CE70
// Asura_Physics_Ragdoll::Initialise
void Asura_Physics_Ragdoll::Initialise(Asura_Animation *pxAnim, const Asura_Physics_Ragdoll_Description *pxDesc, const Asura_Vector_3 &xAnimPos, const Asura_Matrix_3x3 &xAnimOri, float fTweenDuration)
{
    m_pxAnim = pxAnim;
    m_pxRagdollDesc = pxDesc;
    m_xConstraintList.Clear();
    m_pxRestFrame = NULL;
    SetIsland(NULL);
    m_bReportEnvironmentCollisionFX = false;
    m_bReportObjectCollisionFX = false;
    m_bIgnoreStaticObjects = false;
    m_bIgnoreExternalControlObjects = false;
    m_bIgnoreDynamicObjects = true;
    m_bIgnoreRagdolls = true;
    m_bIgnoreActorObjects = true;
    m_bIgnoreEnvironment = false;
    m_bWakeOnContact = true;
    m_bHasUpdatedAnimOnceWhileAsleep = false;
    m_bIsInContactWithObject = false;
    m_iHandleToIgnore = -1;
    m_uCollisionGroupsBelongedTo = 0xFFFFFFFF;
    m_uCollisionGroupsToCollideWith = 0xFFFFFFFF;
    m_fTweenDuration = fTweenDuration;
    m_fTweenTime = 0.0f;
    m_fTimeSinceCreation = 0.0f;
    m_uEntityGuid = 999;
    m_usFlagsOfPolysToIgnore = 4;
    m_usNearbyObjectCountWhenAsleep = 0;
    const unsigned int uNumberOfNodes = m_pxRagdollDesc->GetNumberOfHierarchyNodes();
    m_pxNodeOrientations = new Asura_Matrix_3x3[uNumberOfNodes];
    m_pxNodePositions = new Asura_Vector_3[uNumberOfNodes];
    const Asura_Hierarchy_Tween *pxTweenStorage = pxAnim->GetTweenStore();
    if (pxTweenStorage && !pxTweenStorage->IsPositionDataValid())
    {
        pxAnim->SetPositionAndOrientation(xAnimPos, xAnimOri);
    }
    pxAnim->UpdateTimers(0.0f, true);
    pxAnim->m_xControllerData.UpdateBones(pxAnim, Asura_Animation_ControllerData::ASURA_ANIMATION_USE_NO_LOD);
    pxAnim->m_xControllerData.UpdateVelocities(pxAnim);
    GetWorldSpaceBones(Asura_Maths::ZeroVector3, xAnimPos, xAnimOri, m_pxNodePositions, m_pxNodeOrientations);
    Asura_Vector_3 *pxUpdatedBonePos = new Asura_Vector_3[uNumberOfNodes];
    Asura_Matrix_3x3 *pxUpdateNodeOris = new Asura_Matrix_3x3[uNumberOfNodes];
    const float fTimeStep = Asura_Physics_System::GetTimeStep();
    if (dbg_bInheritBoneVelocities)
    {
        pxAnim->SetPositionAndOrientation(xAnimPos, xAnimOri);
        pxAnim->Update(fTimeStep, false);
        pxAnim->m_xControllerData.UpdateBones(pxAnim, Asura_Animation_ControllerData::ASURA_ANIMATION_USE_NO_LOD);
        pxAnim->m_xControllerData.UpdateVelocities(pxAnim);
        Asura_Vector_3 xBaseOffset;
        Asura_ClientEntity_PhysicalObject *pxEntity = Asura_ClientEntity_PhysicalObject::FindEntity(pxAnim->GetParentEntityGUID());
        if (pxEntity)
        {
            pxEntity->GetCurrentVelocity(xBaseOffset);
            xBaseOffset = pxEntity->GetCurrentOrientation().ApplyTranspose(xBaseOffset);
        }
        else if (!pxAnim->GetVelocity(&xBaseOffset))
        {
            xBaseOffset.Zero();
        }
        GetWorldSpaceBones(xBaseOffset * fTimeStep, xAnimPos, xAnimOri, pxUpdatedBonePos, pxUpdateNodeOris);
    }
    else
    {
        for (unsigned int i = 0; i < uNumberOfNodes; ++i)
        {
            pxUpdatedBonePos[i] = m_pxNodePositions[i];
            pxUpdateNodeOris[i] = m_pxNodeOrientations[i];
        }
    }
    Asura_AnimationController_Group &xRootGroup = m_pxAnim->GetRootControllerGroup();
    xRootGroup.Deactivate();
    unsigned int uNumberOfCollisionObjects = m_pxRagdollDesc->GetNumberOfCollisionObjects();
    m_pxCollisionObjects = new Asura_Physics_Ragdoll_CollisionObject[uNumberOfCollisionObjects];
    for (unsigned int u = 0; u < uNumberOfCollisionObjects; ++u)
    {
        const Asura_Physics_Ragdoll_Desc_CollisionObject &xDesc = m_pxRagdollDesc->GetCollisionObject(u);
        Asura_Physics_Ragdoll_CollisionObject &xInstance = m_pxCollisionObjects[u];
        xInstance.m_pxDesc = &xDesc;
        const unsigned int uNode = xDesc.GetHierarchyNode();
        ASURA_ASSERT(uNode!=Asura_Physics_Ragdoll_Description::uINVALID_INDEX, "Danger: Invalid index");
        Asura_AMatrix3x3 xMatrix = xDesc.GetRelativeOrientation();
        Asura_AMatrix3x3 xCurrentOri = xMatrix * Asura_AMatrix3x3(m_pxNodeOrientations[uNode]);
        Asura_AMatrix3x3 xUpdatedOri = xMatrix * Asura_AMatrix3x3(pxUpdateNodeOris[uNode]);
        Asura_AVector3 xCurrentPos = Asura_AVector3(m_pxNodePositions[uNode]) + xDesc.GetRelativePosition() * xCurrentOri;
        Asura_AVector3 xUpdatedPos = Asura_AVector3(pxUpdatedBonePos[uNode]) + xDesc.GetRelativePosition() * xUpdatedOri;
        xInstance.ZeroMomentum();
        xInstance.m_xBodyState.m_xLinearVelocity = (xUpdatedPos - xCurrentPos) * dvs_fRagdollAnimationInheritance;
        xInstance.m_xBodyState.m_xOrientation = xCurrentOri;
        xInstance.m_xBodyState.m_xCentreOfMass = xCurrentPos;
        xInstance.m_fDrag = 1.0f - xDesc.GetDrag();
        xInstance.m_fLastGameTimeScale = 1.0f;
        xInstance.m_fGameTimeScaledDrag = xInstance.m_fDrag;
        xInstance.CalculateWorldInvInertiaTensor();
    }
    if (pxTweenStorage && pxTweenStorage->HasBoneData())
    {
        for (unsigned int i = 0; i < uNumberOfNodes; ++i)
        {
            if (m_pxRagdollDesc->GetHierarchyNode(i).GetCollisionObject() == Asura_Physics_Ragdoll_Description::uLOCK_RELATIVE_TO_PARENT)
            {
                pxTweenStorage->GetBoneData(i).GetOrientation(m_pxNodeOrientations[i]);
                pxTweenStorage->GetBoneData(i).GetPosition(m_pxNodePositions[i]);
            }
        }
    }
    delete[] pxUpdatedBonePos;
    delete[] pxUpdateNodeOris;
    if (m_fTweenDuration > 0.0f)
    {
        m_pxInitialNodeOrientations = new Asura_Matrix_3x3[uNumberOfNodes];
        m_pxInitialNodePositions = new Asura_Vector_3[uNumberOfNodes];
        Asura_Mem::Copy(m_pxInitialNodeOrientations, m_pxNodeOrientations, uNumberOfNodes * sizeof(Asura_Matrix_3x3));
        Asura_Mem::Copy(m_pxInitialNodePositions, m_pxNodePositions, uNumberOfNodes * sizeof(Asura_Vector_3));
    }
    else
    {
        m_pxInitialNodeOrientations = NULL;
        m_pxInitialNodePositions = NULL;
    }
    WakeUp();
    UpdateAnimation();
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::Shutdown is line 664, but line 661 is the first free one
// match: 0x0110E2F0
// Asura_Physics_Ragdoll::Shutdown
void Asura_Physics_Ragdoll::Shutdown()
{
    UnlinkFromRestFrame();

    m_xConstraintList.Clear();

    delete[] m_pxNodeOrientations;
    delete[] m_pxNodePositions;
    delete[] m_pxInitialNodeOrientations;
    delete[] m_pxInitialNodePositions;
    delete[] m_pxCollisionObjects;
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::CheckSleepiness is line 678, but line 677 is the first free one
// match: 0x0110E430
// Asura_Physics_Ragdoll::CheckSleepiness
void Asura_Physics_Ragdoll::CheckSleepiness()
{
    if (IsAsleep())
    {
        return;
    }
    if (m_fTimeInContact > fTOTAL_TIME_IN_CONTACT_BEFORE_SLEEPING)
    {
        Sleep();
        return;
    }
    float fMaxDisplacementSqd = 0.0f;
    const float fGameTimeScale = Asura_Physics_System::GetGameTimeScale();
    const float fSleepThreshold = 4.00000044e-06f * fGameTimeScale * fGameTimeScale;
    unsigned int uNumberOfCollisionObjects = m_pxRagdollDesc->GetNumberOfCollisionObjects();
    for (unsigned int u = 0; u < uNumberOfCollisionObjects; ++u)
    {
        Asura_Physics_Ragdoll_CollisionObject &xInstance = m_pxCollisionObjects[u];
        Asura_AVector3 xDisplacement = xInstance.GetPosition() - xInstance.GetPreviousPosition();
        fMaxDisplacementSqd = Asura_Maths::Max(fMaxDisplacementSqd, xDisplacement.MagnitudeSquared());
    }
    if (fMaxDisplacementSqd < fSleepThreshold)
    {
        m_fTimeMotionless += Asura_Physics_Ragdoll_System::GetTimeSlice() * fGameTimeScale;
        if (m_fTimeMotionless > fTOTAL_TIME_MOTIONLESS_BEFORE_SLEEPING)
        {
            Sleep();
        }
    }
    else
    {
        m_fTimeMotionless = 0.0f;
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::Sleep is line 734, but line 731 is the first free one
// match: 0x0110E7D0
// Asura_Physics_Ragdoll::Sleep
void Asura_Physics_Ragdoll::Sleep()
{
    m_bAsleep = true;
    ZeroMomentum();
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::ZeroMomentum is line 748, but line 745 is the first free one
// match: 0x0110E840
// Asura_Physics_Ragdoll::ZeroMomentum
void Asura_Physics_Ragdoll::ZeroMomentum()
{
    unsigned int uNumberOfCollisionObjects = m_pxRagdollDesc->GetNumberOfCollisionObjects();
    for (unsigned int u = 0; u < uNumberOfCollisionObjects; ++u)
    {
        Asura_Physics_Ragdoll_CollisionObject &xInstance = m_pxCollisionObjects[u];
        xInstance.ZeroMomentum();
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::LinkToRestFrame is line 758, but line 760 is the first free one
// match: 0x0110E8E0
// Asura_Physics_Ragdoll::LinkToRestFrame
void Asura_Physics_Ragdoll::LinkToRestFrame(Asura_Physics_RestFrame *pxRestFrame)
{
    if (m_pxRestFrame == pxRestFrame) {
        return;
    }
    UnlinkFromRestFrame();
    pxRestFrame->Link();
    m_pxRestFrame = pxRestFrame;
} // pdbx: the closing brace's line entry is line 765
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::UnlinkFromRestFrame is line 768, but line 772 is the first free one
// match: 0x0110E960
// Asura_Physics_Ragdoll::UnlinkFromRestFrame
void Asura_Physics_Ragdoll::UnlinkFromRestFrame()
{
    if (m_pxRestFrame != NULL) {
        m_pxRestFrame->Unlink();
        m_pxRestFrame = NULL;
    }
} // pdbx: the closing brace's line entry is line 774
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::MoveWithRestFrame is line 777, but line 782 is the first free one
// match: 0x0110E9E0
// Asura_Physics_Ragdoll::MoveWithRestFrame
void Asura_Physics_Ragdoll::MoveWithRestFrame()
{
    if (!m_pxRestFrame)
    {
        return;
    }
    if (Asura_Physics_System::IsFirstUpdateThisFrame())
    {
        unsigned int uNumberOfCollisionObjects = m_pxRagdollDesc->GetNumberOfCollisionObjects();
        for (unsigned int u = 0; u < uNumberOfCollisionObjects; ++u)
        {
            Asura_Physics_Ragdoll_CollisionObject &xInstance = m_pxCollisionObjects[u];
            m_pxRestFrame->TransformPosition(xInstance.m_xBodyState.m_xCentreOfMass);
            m_pxRestFrame->TransformPosition(xInstance.m_xBodyState.m_xPreviousCentreOfMass);
            m_pxRestFrame->TransformOrientation(xInstance.m_xBodyState.m_xOrientation);
        }
    }
    if (!IsAsleep())
    {
        UnlinkFromRestFrame();
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::ShouldIgnoreObject is line 805, but line 807 is the first free one
// match: 0x0110EB10
// Asura_Physics_Ragdoll::ShouldIgnoreObject
bool Asura_Physics_Ragdoll::ShouldIgnoreObject(const Asura_Physics_Ragdoll_CollisionObject *const pxObject, const Asura_Physics_Ragdoll *const pxParentRagdoll) const
{
    bool bResult;
    ASURA_ASSERT(pxObject, "Invalid NULL ragdoll collision object pointer");
    ASURA_ASSERT(pxParentRagdoll, "Invalid NULL ragdoll pointer");
    if (pxObject != NULL) {
        if (pxObject->GetIgnoreObjects()) {
            return true;
        }
    }
    bResult = false;
    if (pxObject != NULL && pxParentRagdoll != NULL) {
        bResult = pxParentRagdoll == this;
    }
    return bResult;
} // pdbx: the closing brace's line entry is line 822
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::Update is line 825, but line 826 is the first free one
// match: 0x0110ECB0
// Asura_Physics_Ragdoll::Update
void Asura_Physics_Ragdoll::Update()
{
    m_fTimeSinceCreation += Asura_Physics_Ragdoll_System::GetTimeSlice();
    m_fTweenTime += Asura_Physics_System::GetGameTimeScale() * Asura_Physics_Ragdoll_System::GetTimeSlice();
    SetIsland(NULL);
    ClearCollisionList();
    bool bAllowUpdate = !IsAsleep();
    if (bAllowUpdate)
    {
        bool bInContact = GetIsInContactWithObject();
        const unsigned int uNumberOfCollisionObjects = m_pxRagdollDesc->GetNumberOfCollisionObjects();
        for (unsigned int u = 0; u < uNumberOfCollisionObjects; ++u)
        {
            Asura_Physics_Ragdoll_CollisionObject &xInstance = m_pxCollisionObjects[u];
            xInstance.m_xContactClusterList.Reset();
            xInstance.Integrate();
            xInstance.FindEnvironmentContacts(this);
            xInstance.ApplyPendingImpulse();
            bInContact |= (xInstance.m_xContactClusterList.GetFirstCluster() != NULL);
        }
        if (bInContact)
        {
            m_fTimeInContact += Asura_Physics_Ragdoll_System::GetTimeSlice();
        }
        else
        {
            m_fTimeInContact = 0.0f;
        }
        const unsigned int uNumberOfJoints = m_pxRagdollDesc->GetNumberOfJoints();
        for (unsigned int u = 0; u < uNumberOfJoints; ++u)
        {
            const Asura_Physics_Ragdoll_Desc_Joint &xJoint = m_pxRagdollDesc->GetJoint(u);
            if (xJoint.GetObjectA() != Asura_Physics_Ragdoll_Description::uINVALID_INDEX && xJoint.GetObjectB() != Asura_Physics_Ragdoll_Description::uINVALID_INDEX)
            {
                Asura_Physics_Ragdoll_CollisionObject &xObjectA = m_pxCollisionObjects[xJoint.GetObjectA()];
                Asura_Physics_Ragdoll_CollisionObject &xObjectB = m_pxCollisionObjects[xJoint.GetObjectB()];
                Asura_AVector3 xRelativeAngularVelocity = xObjectB.GetAngularVelocity() - xObjectA.GetAngularVelocity();
                xObjectA.m_xBodyState.m_xAngularVelocity += xRelativeAngularVelocity * Asura_Physics_System::s_fRagdollJointDrag;
                xObjectB.m_xBodyState.m_xAngularVelocity -= xRelativeAngularVelocity * Asura_Physics_System::s_fRagdollJointDrag;
            }
        }
    }
}
// match: 0x0110F370
// Asura_Physics_Ragdoll::CheckForObjectsWakingUs
void Asura_Physics_Ragdoll::CheckForObjectsWakingUs()
{
    // pdbx: partial lift (4 of 59 instructions unrecognised)
    unsigned int uNearbyObjectCount;
    const Asura_Physics_Broadphase_Entry *pxEntry;
    if (IsAsleep() && IsAsleep()) {
        // unrec +0x004C: je 0x110f3ea
        // unrec +0x005A: je 0x110f3ea
        // unrec +0x0068: je 0x110f3ea
        // unrec +0x0076: je 0x110f3ea
    }
    return;
    uNearbyObjectCount = 1u;
    pxEntry = GetCollisionList();
    for (; pxEntry != NULL; pxEntry = pxEntry->GetNextEntry()) {
        uNearbyObjectCount = uNearbyObjectCount + 1;
    }


    if (m_usNearbyObjectCountWhenAsleep && m_usNearbyObjectCountWhenAsleep != uNearbyObjectCount) {


        WakeUp();

        return;
    }
    m_usNearbyObjectCountWhenAsleep = static_cast<unsigned short>(uNearbyObjectCount);

}

































































// match: 0x0110F500
// Asura_Physics_Ragdoll::UpdateAnimation
void Asura_Physics_Ragdoll::UpdateAnimation()
{
    if (IsAsleep())
    {
        if (m_pxRestFrame && m_pxRestFrame->IsMoving())
        {
            m_bHasUpdatedAnimOnceWhileAsleep = false;
        }
        if (m_bHasUpdatedAnimOnceWhileAsleep)
        {
            return;
        }
    }
    Asura_Vector_3 xRenderPos;
    GetRenderingPosition(xRenderPos);
    Asura_Matrix_3x3 xRenderOri;
    GetRenderingOrientation(xRenderOri);
    m_pxAnim->SetPositionAndOrientation(xRenderPos, xRenderOri);
    float fTweenProportion = 0.0f;
    if (m_pxInitialNodeOrientations && m_pxInitialNodePositions)
    {
        if (m_fTweenTime >= m_fTweenDuration)
        {
            delete[] m_pxInitialNodeOrientations;
            m_pxInitialNodeOrientations = NULL;
            delete[] m_pxInitialNodePositions;
            m_pxInitialNodePositions = NULL;
        }
        else
        {
            fTweenProportion = m_fTweenTime / m_fTweenDuration;
        }
    }
    Asura_Hierarchy_Tween *pxTween = m_pxAnim->GetTweenStore();
    if (pxTween)
    {
        for (unsigned int u = 0; u < pxTween->GetNumberOfBones(); ++u)
        {
            const Asura_Physics_Ragdoll_Desc_HierarchyNode &xNode = m_pxRagdollDesc->GetHierarchyNode(u);
            unsigned int uCollisionObject = xNode.GetCollisionObject();
            if (uCollisionObject == Asura_Physics_Ragdoll_Description::uLOCK_RELATIVE_TO_PARENT)
            {
                int iParentIndex = m_pxAnim->GetSkin()->ParentBone[u];
                ASURA_ASSERT(iParentIndex>=0 && iParentIndex<static_cast<int>(u), "Error in hierarchy - bone has parent out of expected index range");
                const Asura_Hierarchy_TweenStore_BoneData &xParentBoneData = pxTween->GetBoneData(iParentIndex);
                Asura_Vector_3 xParentPos;
                Asura_Matrix_3x3 xParentOri;
                xParentBoneData.GetPosition(xParentPos);
                xParentBoneData.GetOrientation(xParentOri);
                Asura_Vector_3 xBonePos = m_pxNodePositions[u] * xParentOri + xParentPos;
                Asura_Matrix_3x3 xBoneOri = xParentOri * m_pxNodeOrientations[u];
                Asura_Hierarchy_TweenStore_BoneData &xBoneData = pxTween->GetBoneData(u);
                xBoneData.SetOrientation(xBoneOri);
                xBoneData.SetPosition(xBonePos);
                pxTween->SetBoneDataValid(u, pxTween->IsBoneDataDelta(u));
            }
            else if (uCollisionObject != Asura_Physics_Ragdoll_Description::uINVALID_INDEX)
            {
                const Asura_Physics_Ragdoll_CollisionObject &xObject = m_pxCollisionObjects[uCollisionObject];
                Asura_AMatrix3x3 xMatrix = xNode.GetRelativeOrientation() * xObject.GetOrientation();
                xMatrix.ToMat3(m_pxNodeOrientations[u]);
                m_pxNodePositions[u] = xObject.GetPosition() + xNode.GetRelativePosition() * xMatrix;
                Asura_Hierarchy_TweenStore_BoneData &xBoneData = pxTween->GetBoneData(u);
                if (m_pxInitialNodeOrientations && m_pxInitialNodePositions)
                {
                    Asura_Quat xBlendedOri(m_pxInitialNodeOrientations[u]);
                    Asura_Quat xRagdollOri(m_pxNodeOrientations[u]);
                    xBlendedOri.Slerp(xRagdollOri, fTweenProportion);
                    xBoneData.SetOrientation(xBlendedOri);
                    Asura_Vector_3 xBlendedPos(m_pxInitialNodePositions[u]);
                    xBlendedPos.Lerp(m_pxNodePositions[u], fTweenProportion);
                    xBoneData.SetPosition(xBlendedPos);
                }
                else
                {
                    xBoneData.SetOrientation(m_pxNodeOrientations[u]);
                    xBoneData.SetPosition(m_pxNodePositions[u]);
                }
                pxTween->SetBoneDataValid(u, pxTween->IsBoneDataDelta(u));
            }
        }
        pxTween->SetPositionDataValid(true);
        pxTween->SetPositionDataInWorldspace(true);
        m_pxAnim->IncrementNumTimerUpdates();
        m_pxAnim->m_xControllerData.m_uBonesUpdateStamp = m_pxAnim->m_xControllerData.GetTimerUpdateStamp();
        m_pxAnim->m_xControllerData.m_uBoneZeroUpdateStamp = m_pxAnim->m_xControllerData.GetTimerUpdateStamp();
        UpdateBoundingBox();
        m_pxAnim->m_xBoundsData.m_xObjectSpaceBB = m_xBoundingBox;
        m_pxAnim->m_xBoundsData.m_xObjectSpaceBB.Displace(-xRenderPos);
        Asura_Matrix_3x3 xInvRenderOri(xRenderOri);
        xInvRenderOri.Transpose();
        m_pxAnim->m_xBoundsData.m_xObjectSpaceBB.FromOBB(m_pxAnim->m_xBoundsData.m_xObjectSpaceBB, xInvRenderOri, false);
        m_pxAnim->m_xBoundsData.m_uBoundingBoxUpdateStamp = m_pxAnim->m_xControllerData.GetTimerUpdateStamp();
    }
    if (IsAsleep())
    {
        m_bHasUpdatedAnimOnceWhileAsleep = true;
    }
}
// match: 0x011101A0
// Asura_Physics_Ragdoll::UpdateBoundingBox
void Asura_Physics_Ragdoll::UpdateBoundingBox()
{
    const Asura_Hierarchy_Tween *pxTween = m_pxAnim->GetTweenStore();
    if (!pxTween)
    {
        m_xBoundingBox.Zero();
        return;
    }
    m_xBoundingBox.Reset();
    for (unsigned int u = 0; u < pxTween->GetNumberOfBones(); ++u)
    {
        const Asura_Physics_Ragdoll_Desc_HierarchyNode &xNode = m_pxRagdollDesc->GetHierarchyNode(u);
        const unsigned int uCollisionObject = xNode.GetCollisionObject();
        if (uCollisionObject != Asura_Physics_Ragdoll_Description::uINVALID_INDEX)
        {
            const Asura_Hierarchy_TweenStore_BoneData &xBoneData = pxTween->GetBoneData(u);
            Asura_Vector_3 xPos;
            xBoneData.GetPosition(xPos);
            m_xBoundingBox.Set(xPos);
        }
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::UpdateBroadphaseAABB is line 1163, but line 1160 is the first free one
// match: 0x011102F0
// Asura_Physics_Ragdoll::UpdateBroadphaseAABB
void Asura_Physics_Ragdoll::UpdateBroadphaseAABB()
{
    m_xBroadphaseAABB.Reset();
    for (unsigned int u = 0; u < GetNumberOfObjects(); ++u)
    {
        m_xBroadphaseAABB.Set(m_pxCollisionObjects[u].m_xBroadphaseAABB);
    }
    m_xBoundingBox = m_xBroadphaseAABB;
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::SetFlagsOfPolysToIgnore is line 1180, but line 1177 is the first free one
// match: 0x011103D0
// Asura_Physics_Ragdoll::SetFlagsOfPolysToIgnore
void Asura_Physics_Ragdoll::SetFlagsOfPolysToIgnore(const unsigned short usFlags)
{
    m_usFlagsOfPolysToIgnore = usFlags;
    const unsigned int uNumberOfCollisionObjects = m_pxRagdollDesc->GetNumberOfCollisionObjects();
    for (unsigned int u = 0; u < uNumberOfCollisionObjects; ++u)
    {
        Asura_Physics_Ragdoll_CollisionObject &xInstance = m_pxCollisionObjects[u];
        xInstance.m_xEnvironmentCache.SetFlagsOfPolysToIgnore(usFlags);
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::DebugRender is line 1196, but line 1193 is the first free one
// match: 0x01110490
// Asura_Physics_Ragdoll::DebugRender
void Asura_Physics_Ragdoll::DebugRender()
{
    unsigned int uNumberOfCollisionObjects = m_pxRagdollDesc->GetNumberOfCollisionObjects();
    unsigned int uColour = 0xFFFF0000;
    if (IsAsleep())
    {
        uColour = 0xFFFF00FF;
    }
    Asura_Primitive_Render::DrawBoundingBoxWorld(GetBroadphaseAABB(), Asura_Maths::ZeroVector3, Asura_Maths::IdentityMatrix3x3, uColour);
    for (unsigned int u = 0; u < uNumberOfCollisionObjects; ++u)
    {
        const Asura_Physics_Ragdoll_Desc_CollisionObject &xDesc = m_pxRagdollDesc->GetCollisionObject(u);
        const Asura_Physics_Ragdoll_CollisionObject &xInstance = m_pxCollisionObjects[u];
        Asura_AVector3 xExtents = xDesc.GetCollisionExtents();
        if (xInstance.GetIgnoreObjects())
        {
            uColour = 0xFF00007F;
        }
        else if (IsAsleep())
        {
            uColour = 0xFFFF00FF;
        }
        else
        {
            uColour = 0xFFFF0000;
        }
        if (xDesc.GetCollisionProxyType() == Asura_Physics_Ragdoll_Desc_CollisionObject::COLLISION_SPHERE)
        {
            Asura_Primitive_Render::DrawSphereWorld(Asura_Vector_3(xInstance.GetPosition()), xExtents.GetX(), uColour, 8, 8);
        }
        else
        {
            Asura_Primitive_Render::DrawCapsuleWorld(xInstance.GetPosition(), xInstance.GetOrientation(), xExtents, uColour);
        }
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::FindNearestObject is line 1249, but line 1246 is the first free one
// match: 0x011108B0
// Asura_Physics_Ragdoll::FindNearestObject
unsigned int Asura_Physics_Ragdoll::FindNearestObject(const Asura_AVector3 &xPosition) const
{
    unsigned int uNearestObject = 0;
    unsigned int uNumberOfCollisionObjects = m_pxRagdollDesc->GetNumberOfCollisionObjects();
    float fNearestObjectDistSq = LargeFloat;
    for (unsigned int u = 0; u < uNumberOfCollisionObjects; ++u)
    {
        const Asura_Physics_Ragdoll_CollisionObject &xInstance = m_pxCollisionObjects[u];
        Asura_AVector3 xDisp = xPosition - xInstance.GetPosition();
        float fMagSq = xDisp.MagnitudeSquared();
        if (fMagSq < fNearestObjectDistSq)
        {
            uNearestObject = u;
            fNearestObjectDistSq = fMagSq;
        }
    }
    return uNearestObject;
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::ApplyImpulseToAll is line 1277, but line 1274 is the first free one
// match: 0x01110A00
// Asura_Physics_Ragdoll::ApplyImpulseToAll
void Asura_Physics_Ragdoll::ApplyImpulseToAll(const Asura_AVector3 &xImpulse, const bool bIgnoreMass)
{
    WakeUp();
    Asura_AVector3 xScaledImpulse = xImpulse * Asura_Physics_Ragdoll_System::GetTimeSlice();
    unsigned int uNumberOfCollisionObjects = m_pxRagdollDesc->GetNumberOfCollisionObjects();
    for (unsigned int u = 0; u < uNumberOfCollisionObjects; ++u)
    {
        Asura_Physics_Ragdoll_CollisionObject &xInstance = m_pxCollisionObjects[u];
        xInstance.ApplyImpulse(xScaledImpulse, bIgnoreMass);
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::ApplyImpulseToNearbyNodes is line 1294, but line 1295 is the first free one
// match: 0x01110C80
// Asura_Physics_Ragdoll::ApplyImpulseToNearbyNodes
void Asura_Physics_Ragdoll::ApplyImpulseToNearbyNodes(const Asura_AVector3 &xPosition, const Asura_AVector3 &xImpulse)
{
    WakeUp();
    Asura_AVector3 xScaledImpulse = xImpulse * Asura_Physics_Ragdoll_System::GetTimeSlice();
    unsigned int uNumberOfCollisionObjects = m_pxRagdollDesc->GetNumberOfCollisionObjects();
    for (unsigned int u = 0; u < uNumberOfCollisionObjects; ++u)
    {
        Asura_Physics_Ragdoll_CollisionObject &xInstance = m_pxCollisionObjects[u];
        const Asura_Physics_Ragdoll_Desc_CollisionObject &xDesc = m_pxRagdollDesc->GetCollisionObject(u);
        Asura_AVector3 xDisp = xPosition - xInstance.GetPosition();
        if (xDisp.MagnitudeSquared() < xDesc.GetCollisionExtents().MagnitudeSquared())
        {
            xInstance.ApplyImpulseAtRelativePosition(xDisp, xScaledImpulse);
        }
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::ApplyImpulseToNearestObject is line 1316, but line 1323 is the first free one
// match: 0x01110EE0
// Asura_Physics_Ragdoll::ApplyImpulseToNearestObject
void Asura_Physics_Ragdoll::ApplyImpulseToNearestObject(const Asura_AVector3 &xPosition, const Asura_AVector3 &xImpulse)
{
    WakeUp();
    const unsigned int uNumberOfCollisionObjects = m_pxRagdollDesc->GetNumberOfCollisionObjects();
    if (uNumberOfCollisionObjects == 0)
    {
        return;
    }
    else
    {
        Asura_AVector3 xScaledImpulse = xImpulse * Asura_Physics_Ragdoll_System::GetTimeSlice();
        const unsigned int uNearestObject = FindNearestObject(xPosition);
        m_pxCollisionObjects[uNearestObject].ApplyImpulseAtRelativePosition(xPosition - m_pxCollisionObjects[uNearestObject].GetPosition(), xScaledImpulse);
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::GetBoundingBox is line 1332, but line 1342 is the first free one
// match: 0x01111010
// Asura_Physics_Ragdoll::GetBoundingBox
const Asura_Bounding_Box &Asura_Physics_Ragdoll::GetBoundingBox() const
{
    return m_xBoundingBox;
} // pdbx: the closing brace's line entry is line 1334
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::GetBroadphaseAABB is line 1337, but line 1349 is the first free one
// match: 0x01111050
// Asura_Physics_Ragdoll::GetBroadphaseAABB
const Asura_Bounding_Box &Asura_Physics_Ragdoll::GetBroadphaseAABB() const
{
    return m_xBroadphaseAABB;
} // pdbx: the closing brace's line entry is line 1339
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::GetRenderingPosition is line 1342, but line 1356 is the first free one
// match: 0x01111090
// Asura_Physics_Ragdoll::GetRenderingPosition
void Asura_Physics_Ragdoll::GetRenderingPosition(Asura_Vector_3 &xPosition) const
{
    xPosition = *m_pxNodePositions;
} // pdbx: the closing brace's line entry is line 1345
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::GetRenderingOrientation is line 1348, but line 1363 is the first free one
// match: 0x011110F0
// Asura_Physics_Ragdoll::GetRenderingOrientation
void Asura_Physics_Ragdoll::GetRenderingOrientation(Asura_Matrix_3x3 &xOrientation) const
{
    xOrientation = *m_pxNodeOrientations;
} // pdbx: the closing brace's line entry is line 1351
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::SetupConeTwist is line 1354, but line 1370 is the first free one
// match: 0x01111150
// Asura_Physics_Ragdoll::SetupConeTwist
void Asura_Physics_Ragdoll::SetupConeTwist(Asura_Physics_Solver_ConeTwistConstraint &xConstraint, const Asura_Physics_Ragdoll_Desc_Joint &xJoint, Asura_Physics_Solver_Body *pxBodies)
{
    if (xJoint.GetObjectA() != Asura_Physics_Ragdoll_Description::uINVALID_INDEX && xJoint.GetObjectB() != Asura_Physics_Ragdoll_Description::uINVALID_INDEX)
    {
        Asura_Physics_Ragdoll_CollisionObject &xObjectA = m_pxCollisionObjects[xJoint.GetObjectA()];
        Asura_Physics_Ragdoll_CollisionObject &xObjectB = m_pxCollisionObjects[xJoint.GetObjectB()];
        Asura_Physics_Solver_Body *const pxBodyA = &pxBodies[xJoint.GetObjectA()];
        Asura_Physics_Solver_Body *const pxBodyB = &pxBodies[xJoint.GetObjectB()];
        Asura_Physics_SetupConeTwistConstraint(xConstraint, xJoint, xObjectA, pxBodyA, xObjectB, pxBodyB);
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::AddConstraint is line 1370, but line 1389 is the first free one
// match: 0x01111250
// Asura_Physics_Ragdoll::AddConstraint
Asura_Physics_Constraint_ListNode<Asura_Physics_Ragdoll_Constraint> *Asura_Physics_Ragdoll::AddConstraint(const Asura_Physics_Ragdoll_Constraint &xConstraint)
{
    return m_xConstraintList.PushFront(xConstraint);
} // pdbx: the closing brace's line entry is line 1372
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::RemoveConstraint is line 1375, but line 1396 is the first free one
// match: 0x011112B0
// Asura_Physics_Ragdoll::RemoveConstraint
void Asura_Physics_Ragdoll::RemoveConstraint(Asura_Physics_Constraint_ListNode<Asura_Physics_Ragdoll_Constraint> *const pxConstraintNode)
{
    m_xConstraintList.Erase(pxConstraintNode);
} // pdbx: the closing brace's line entry is line 1377
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::ClearConstraints is line 1380, but line 1403 is the first free one
// match: 0x01111310
// Asura_Physics_Ragdoll::ClearConstraints
void Asura_Physics_Ragdoll::ClearConstraints()
{
    m_xConstraintList.Clear();
} // pdbx: the closing brace's line entry is line 1382
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::SetupConstraint is line 1385, but line 1410 is the first free one
// match: 0x01111370
// Asura_Physics_Ragdoll::SetupConstraint
void Asura_Physics_Ragdoll::SetupConstraint(Asura_Physics_Solver_SingleBodyConstraint &xSolverConstraint, Asura_Physics_Ragdoll_Constraint &xPhysicsConstraint, Asura_Physics_Solver_Body *pxBody)
{
    if (pxBody)
    {
        xPhysicsConstraint.SetupConeTwist(xSolverConstraint, pxBody);
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::SetIsland is line 1393, but line 1419 is the first free one
// match: 0x011113E0
// Asura_Physics_Ragdoll::SetIsland
void Asura_Physics_Ragdoll::SetIsland(Asura_Physics_Island *const pxIsland)
{
    ASURA_ASSERT(!pxIsland || Asura_Physics_Island::GetFirstIsland(), "There should be at least one island in this list at this point");
    m_pxIsland = pxIsland;
} // pdbx: the closing brace's line entry is line 1397
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::CreateIsland is line 1400, but line 1427 is the first free one
// match: 0x011114A0
// Asura_Physics_Ragdoll::CreateIsland
void Asura_Physics_Ragdoll::CreateIsland()
{
    ASURA_ASSERT(m_pxIsland == NULL, "Island pointer should be NULL at this point");
    Asura_Physics_Island *const pxIsland = Asura_Physics_Island::Create();
    pxIsland->Add(this);
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::SetDrag is line 1410, but line 1437 is the first free one
// match: 0x01111560
// Asura_Physics_Ragdoll::SetDrag
void Asura_Physics_Ragdoll::SetDrag(float fDrag)
{
    unsigned int uNumObjects = m_pxRagdollDesc->GetNumberOfCollisionObjects();
    for (unsigned int u = 0; u < uNumObjects; ++u)
    {
        SetDrag(fDrag, u);
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::SetDrag is line 1419, but line 1450 is the first free one
// match: 0x01111600
// Asura_Physics_Ragdoll::SetDrag
void Asura_Physics_Ragdoll::SetDrag(float fDrag, unsigned int uIndex)
{
    unsigned int uNumObjects = m_pxRagdollDesc->GetNumberOfCollisionObjects();
    if (uIndex < uNumObjects)
    {
        m_pxCollisionObjects[uIndex].SetDrag(fDrag);
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::GetDrag is line 1429, but line 1461 is the first free one
// match: 0x01111690
// Asura_Physics_Ragdoll::GetDrag
float Asura_Physics_Ragdoll::GetDrag(unsigned int uIndex) const
{
    unsigned int uNumObjects = m_pxRagdollDesc->GetNumberOfCollisionObjects();
    if (uIndex < uNumObjects)
    {
        return m_pxCollisionObjects[uIndex].GetDrag();
    }
    return dbg_fDefaultCollisionObjectDrag;
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::GetCollisionObject is line 1441, but line 1473 is the first free one
// match: 0x01111760
// Asura_Physics_Ragdoll::GetCollisionObject
const Asura_Physics_Ragdoll_CollisionObject &Asura_Physics_Ragdoll::GetCollisionObject(const unsigned int uIndex) const
{
    return m_pxCollisionObjects[uIndex];
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::GetCollisionObject is line 1446, but line 1480 is the first free one
// match: 0x011117B0
// Asura_Physics_Ragdoll::GetCollisionObject
Asura_Physics_Ragdoll_CollisionObject &Asura_Physics_Ragdoll::GetCollisionObject(const unsigned int uIndex)
{
    return m_pxCollisionObjects[uIndex];
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::GetObjectPosition is line 1451, but line 1487 is the first free one
// match: 0x01111800
// Asura_Physics_Ragdoll::GetObjectPosition
const Asura_AVector3 &Asura_Physics_Ragdoll::GetObjectPosition(const unsigned int uIndex) const
{
    unsigned int uNumObjects = m_pxRagdollDesc->GetNumberOfCollisionObjects();
    ASURA_ASSERT(uIndex < uNumObjects, "Ragdoll Collision Object index out of range");
    if (uIndex < uNumObjects)
    {
        return m_pxCollisionObjects[uIndex].GetPosition();
    }
    return Asura_Maths::ZeroAVector3;
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::GetObjectOrientation is line 1465, but line 1500 is the first free one
// match: 0x011118F0
// Asura_Physics_Ragdoll::GetObjectOrientation
const Asura_AMatrix3x3 &Asura_Physics_Ragdoll::GetObjectOrientation(const unsigned int uIndex) const
{
    unsigned int uNumObjects = m_pxRagdollDesc->GetNumberOfCollisionObjects();
    ASURA_ASSERT(uIndex < uNumObjects, "Ragdoll Collision Object index out of range");
    if (uIndex < uNumObjects)
    {
        return m_pxCollisionObjects[uIndex].GetOrientation();
    }
    return Asura_Maths::IdentityAMatrix3x3;
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll::GetNumberOfObjects is line 1479, but line 1513 is the first free one
// match: 0x011119E0
// Asura_Physics_Ragdoll::GetNumberOfObjects
unsigned int Asura_Physics_Ragdoll::GetNumberOfObjects() const
{
    return m_pxRagdollDesc->GetNumberOfCollisionObjects();
} // pdbx: the closing brace's line entry is line 1481
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_CollisionObject::Asura_Physics_Ragdoll_CollisionObject is line 1493, but line 1520 is the first free one
// match: 0x01111A40
// Asura_Physics_Ragdoll_CollisionObject::Asura_Physics_Ragdoll_CollisionObject
Asura_Physics_Ragdoll_CollisionObject::Asura_Physics_Ragdoll_CollisionObject()
    : m_xPendingLinearImpulse(Asura_Maths::ZeroAVector3), m_xPendingAngularImpulse(Asura_Maths::ZeroAVector3), m_uAllBitFlags(0)
{
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_CollisionObject::Integrate is line 1497, but line 1527 is the first free one
// match: 0x01111C20
// Asura_Physics_Ragdoll_CollisionObject::Integrate
void Asura_Physics_Ragdoll_CollisionObject::Integrate()
{
    Asura_AVector3 xGravity = Asura_Physics_System::GetGravityDirection() * Asura_Physics_System::GetGravityScalar() * Asura_Physics_Ragdoll_System::GetTimeSlice() * Asura_Physics_Ragdoll_System::GetTimeSlice();
    UpdateGameTimeScaledDrag();
    const float fGameTimeScale = Asura_Physics_System::GetGameTimeScale();
    const float fDrag = m_fGameTimeScaledDrag;
    xGravity *= fGameTimeScale;
    m_xBodyState.m_xLinearVelocity = m_xBodyState.m_xLinearVelocity * fDrag + xGravity;
    m_xBodyState.m_xAngularVelocity *= fDrag;
    const float fSpeed = m_xBodyState.m_xLinearVelocity.Magnitude();
    if (fSpeed > 5.0f)
    {
        m_xBodyState.m_xLinearVelocity.Normalise();
        m_xBodyState.m_xLinearVelocity *= 5.0f;
    }
    const float fAngSpeed = m_xBodyState.m_xAngularVelocity.Magnitude();
    if (fAngSpeed > 8.0f)
    {
        m_xBodyState.m_xAngularVelocity.Zero();
    }
    m_xBodyState.m_xPreviousCentreOfMass = m_xBodyState.m_xCentreOfMass;
    m_xBodyState.m_xCentreOfMass += m_xBodyState.m_xLinearVelocity * fGameTimeScale;
    Asura_AMatrix3x3 xDelta;
    xDelta.Tilde(m_xBodyState.m_xAngularVelocity * fGameTimeScale);
    xDelta = xDelta * m_xBodyState.m_xOrientation;
    m_xBodyState.m_xOrientation.Add(xDelta);
    m_xBodyState.m_xOrientation.Orthogonalise();
    CalculateWorldInvInertiaTensor();
    {
        Asura_AVector3 xExtents = m_pxDesc->GetCollisionExtents();
        float fWorldSpaceExtentX = Asura_Maths::Abs(xExtents.GetX() * m_xBodyState.m_xOrientation.GetColumn0().GetX()) + Asura_Maths::Abs(xExtents.GetY() * m_xBodyState.m_xOrientation.GetColumn1().GetX()) + Asura_Maths::Abs(xExtents.GetZ() * m_xBodyState.m_xOrientation.GetColumn2().GetX());
        float fWorldSpaceExtentY = Asura_Maths::Abs(xExtents.GetX() * m_xBodyState.m_xOrientation.GetColumn0().GetY()) + Asura_Maths::Abs(xExtents.GetY() * m_xBodyState.m_xOrientation.GetColumn1().GetY()) + Asura_Maths::Abs(xExtents.GetZ() * m_xBodyState.m_xOrientation.GetColumn2().GetY());
        float fWorldSpaceExtentZ = Asura_Maths::Abs(xExtents.GetX() * m_xBodyState.m_xOrientation.GetColumn0().GetZ()) + Asura_Maths::Abs(xExtents.GetY() * m_xBodyState.m_xOrientation.GetColumn1().GetZ()) + Asura_Maths::Abs(xExtents.GetZ() * m_xBodyState.m_xOrientation.GetColumn2().GetZ());
        m_xBroadphaseAABB.MinX = Asura_Maths::Min(m_xBodyState.m_xCentreOfMass.GetX(), m_xBodyState.m_xPreviousCentreOfMass.GetX()) - fWorldSpaceExtentX;
        m_xBroadphaseAABB.MaxX = Asura_Maths::Max(m_xBodyState.m_xCentreOfMass.GetX(), m_xBodyState.m_xPreviousCentreOfMass.GetX()) + fWorldSpaceExtentX;
        m_xBroadphaseAABB.MinY = Asura_Maths::Min(m_xBodyState.m_xCentreOfMass.GetY(), m_xBodyState.m_xPreviousCentreOfMass.GetY()) - fWorldSpaceExtentY;
        m_xBroadphaseAABB.MaxY = Asura_Maths::Max(m_xBodyState.m_xCentreOfMass.GetY(), m_xBodyState.m_xPreviousCentreOfMass.GetY()) + fWorldSpaceExtentY;
        m_xBroadphaseAABB.MinZ = Asura_Maths::Min(m_xBodyState.m_xCentreOfMass.GetZ(), m_xBodyState.m_xPreviousCentreOfMass.GetZ()) - fWorldSpaceExtentZ;
        m_xBroadphaseAABB.MaxZ = Asura_Maths::Max(m_xBodyState.m_xCentreOfMass.GetZ(), m_xBodyState.m_xPreviousCentreOfMass.GetZ()) + fWorldSpaceExtentZ;
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_CollisionObject::ZeroMomentum is line 1587, but line 1666 is the first free one
// match: 0x01112890
// Asura_Physics_Ragdoll_CollisionObject::ZeroMomentum
void Asura_Physics_Ragdoll_CollisionObject::ZeroMomentum()
{
    m_xBodyState.m_xLinearVelocity.Zero();
    m_xBodyState.m_xAngularVelocity.Zero();
} // pdbx: the closing brace's line entry is line 1590
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_CollisionObject::CalculateWorldInvInertiaTensor is line 1593, but line 1674 is the first free one
// match: 0x01112900
// Asura_Physics_Ragdoll_CollisionObject::CalculateWorldInvInertiaTensor
void Asura_Physics_Ragdoll_CollisionObject::CalculateWorldInvInertiaTensor()
{
    const Asura_AVector3 &xInvInertiaTensorDiagonal = m_pxDesc->GetInvInertiaTensor();
    Asura_AMatrix3x3 xM(xInvInertiaTensorDiagonal.GetX(), 0.0f, 0.0f, 0.0f, xInvInertiaTensorDiagonal.GetY(), 0.0f, 0.0f, 0.0f, xInvInertiaTensorDiagonal.GetZ());
    Asura_AMatrix3x3 xTranspose = GetOrientation();
    xTranspose.Transpose();
    m_xBodyState.m_xWorldInvInertiaTensor = xTranspose * xM * GetOrientation();
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_CollisionObject::UpdateGameTimeScaledDrag is line 1608, but line 1695 is the first free one
// match: 0x01112AD0
// Asura_Physics_Ragdoll_CollisionObject::UpdateGameTimeScaledDrag
void Asura_Physics_Ragdoll_CollisionObject::UpdateGameTimeScaledDrag()
{
    static const float fEpsilon = 1.0e-5f;
    const float fGameTimeScale = Asura_Physics_System::GetGameTimeScale();
    if (Asura_Maths::Abs(fGameTimeScale - m_fLastGameTimeScale) > fEpsilon)
    {
        SetGameTimeScaledDrag(GetDrag(), fGameTimeScale);
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_CollisionObject::GetSupportPoint is line 1621, but line 1712 is the first free one
// match: 0x01112C70
// Asura_Physics_Ragdoll_CollisionObject::GetSupportPoint
Asura_AVector3 Asura_Physics_Ragdoll_CollisionObject::GetSupportPoint(const Asura_AVector3 &xAxis) const
{
    Asura_AVector3 xExtents = m_pxDesc->GetCollisionExtents();
    if (m_pxDesc->GetCollisionProxyType() == Asura_Physics_Ragdoll_Desc_CollisionObject::COLLISION_SPHERE)
    {
        Asura_AVector3 xPoint = GetPosition() - xAxis * xExtents.GetX();
        return xPoint;
    }
    else
    {
        Asura_AVector3 xCapsuleAxis = GetOrientation().GetColumn2();
        float fRadius = xExtents.GetX();
        float fHalfHeight = xExtents.GetZ();
        float fDot = xCapsuleAxis * xAxis;
        fHalfHeight = Asura_Maths::Max(fHalfHeight, fRadius);
        float fLength = (fDot > 0.0f) ? -(fHalfHeight - fRadius) : (fHalfHeight - fRadius);
        Asura_AVector3 xOffset = xCapsuleAxis * fLength;
        Asura_AVector3 xPoint = GetPosition() - (xAxis * fRadius + xOffset);
        return xPoint;
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_CollisionObject::SetDrag is line 1653, but line 1758 is the first free one
// match: 0x01112FC0
// Asura_Physics_Ragdoll_CollisionObject::SetDrag
void Asura_Physics_Ragdoll_CollisionObject::SetDrag(const float fDrag)
{
    m_fDrag = fDrag;
    SetGameTimeScaledDrag(m_fDrag, Asura_Physics_System::GetGameTimeScale());
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_CollisionObject::FindEnvironmentContacts is line 1661, but line 1769 is the first free one
// match: 0x01113040
// Asura_Physics_Ragdoll_CollisionObject::FindEnvironmentContacts
void Asura_Physics_Ragdoll_CollisionObject::FindEnvironmentContacts(Asura_Physics_Ragdoll *const pxParentRagdoll)
{
    // pdbx: partial lift (3 of 153 instructions unrecognised)
    const bool bDoCollisionFX;
    Asura_Physics_EnvironmentCache_Face *pxFace;
    float fSeparation;
    const Asura_Physics_Ragdoll_CollisionObject &xThis;
    Asura_AVector3 axContactPoints[10];
    float fPenetration;
    unsigned int uNumberOfContactPoints;
    unsigned int u;
    m_xContactClusterList.Reset();
    if (GetIgnoreEnvironment()) {
        return;
    }
    if (pxParentRagdoll->GetIgnoreEnvironment()) {
        return;
    }
    m_xEnvironmentCache.Update(m_xBroadphaseAABB, 0.100000001f);
    if (!m_xEnvironmentCache.GetFaceList()) {
        return;
    }
    Asura_Physics_MPR_Body xBody1(this);
    bDoCollisionFX = pxParentRagdoll->GetReportEnvironmentCollisionFX();
    pxFace = m_xEnvironmentCache.GetFaceList();
    for (; pxFace != NULL; pxFace = pxFace->m_pxNext) {
        Asura_Physics_Tri xTri(pxFace->m_uFaceID);
        Asura_AVector3 xNormal;
        xThis = *this;
        if (Asura_Physics_CCD::MPR_Test(xThis, xTri, xNormal, fSeparation)) {
            uNumberOfContactPoints = Asura_Physics_CCD::FindContactPoints_PrimitiveVsTri(&axContactPoints, &xBody1, xTri, xNormal);
            if (uNumberOfContactPoints == 0u) {
                continue;
            }
            Asura_AVector3 xN;
            xTri.GetUnnormalisedNormal(xN);
            if (0.0f > xNormal * xN) {
                xNormal = xNormal.operator-();
            }
            fPenetration = -fSeparation;
            u = 0u;
            for (; u < uNumberOfContactPoints; u = u + 1) {
                // unrec +0x022D: lea edx, [ebp + ecx - 0x170]
                // unrec +0x0234: push edx
                // unrec +0x0247: call 0xb0da2c
            }
            if (bDoCollisionFX) {
                pxParentRagdoll->RegisterEnvCFX(GetLinearVelocity(), axContactPoints, xNormal, pxFace->m_uFaceID);
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1722
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_ObjectPolygonFunctor::Asura_Physics_Ragdoll_ObjectPolygonFunctor is line 1749, but line 1824 is the first free one
// match: 0x011145C0
// Asura_Physics_Ragdoll_ObjectPolygonFunctor::Asura_Physics_Ragdoll_ObjectPolygonFunctor
Asura_Physics_Ragdoll_ObjectPolygonFunctor::Asura_Physics_Ragdoll_ObjectPolygonFunctor(Asura_Physics_Ragdoll_CollisionObject &xCollisionRagdoll, Asura_Physics_MPR_Body &xRagdollBody, Asura_Physics_Ragdoll *pxParentRagdoll, const Asura_CollisionMesh &xCollisionMesh, const Asura_AVector3 &xMeshPos, const Asura_AMatrix3x3 &xMeshOri, Asura_Physics_RigidBodyInstance *pxMeshObject, Asura_Physics_Solver_Data *pxSolver)
    : m_xCollisionRagdoll(xCollisionRagdoll), m_xRagdollBody(xRagdollBody), m_pxParentRagdoll(pxParentRagdoll), m_xCollisionMesh(xCollisionMesh), m_xMeshPos(xMeshPos), m_xMeshOri(xMeshOri), m_pxMeshObject(pxMeshObject), m_pxSolver(pxSolver)
{
} // pdbx: the closing brace's line entry is line 1750
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_ObjectPolygonFunctor::operator() is line 1753, but line 1831 is the first free one
// match: 0x01119C40
// Asura_Physics_Ragdoll_ObjectPolygonFunctor::operator()
void Asura_Physics_Ragdoll_ObjectPolygonFunctor::operator()(const unsigned int uPolyIndex)
{
    Asura_Physics_Tri xTri;
    m_xCollisionMesh.GetVertices(xTri.GetVertexArray(), uPolyIndex, true);
    ProcessTriangle(xTri);
    if (m_xCollisionMesh.IsQuad(uPolyIndex)) {
        m_xCollisionMesh.GetVertices(xTri.GetVertexArray(), uPolyIndex, false);
        ProcessTriangle(xTri);
    }
} // pdbx: the closing brace's line entry is line 1763
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_ObjectPolygonFunctor::ProcessTriangle is line 1766, but line 1844 is the first free one
// match: 0x01119D50
// Asura_Physics_Ragdoll_ObjectPolygonFunctor::ProcessTriangle
void Asura_Physics_Ragdoll_ObjectPolygonFunctor::ProcessTriangle(Asura_Physics_Tri &xTri)
{
    float fSeparation;
    Asura_Bounding_Box xTriAABB;
    const bool bDoCollisionFX;
    const float fPenetration;
    const float fVERTICAL_BOUNDARY;
    const float fGravityDotNormal;
    xTri.Transform(m_xMeshOri, m_xMeshPos);
    xTri.GetBoundingBox(xTriAABB);
    if (!m_xCollisionRagdoll.m_xBroadphaseAABB.Intersects(xTriAABB)) {
        return;
    }
    Asura_Physics_MPR_Body xBody2(&xTri);
    Asura_AVector3 xNormal;
    if (Asura_Physics_CCD::MPR_Test(m_xRagdollBody, xBody2, xNormal, fSeparation, false)) {
        if (m_pxMeshObject->IsAsleep()) {
            if (m_pxParentRagdoll->ShouldWakePartner()) {
                m_pxMeshObject->WakeUp();
            }
        }
        if (m_pxParentRagdoll->IsAsleep()) {
            if (m_pxMeshObject->ShouldWakePartner()) {
                m_pxParentRagdoll->WakeUp();
            }
        }
        Asura_AVector3 xContactPoint = m_xRagdollBody.GetSupportPoint(xNormal, false);
        Asura_AVector3 xN;
        xTri.GetUnnormalisedNormal(xN);
        if (0.0f > xNormal * xN) {
            xNormal = xNormal.operator-();
        }
        fPenetration = -fSeparation;
        Asura_AVector3 xRelA = xContactPoint - m_xCollisionRagdoll.GetPosition();
        Asura_AVector3 xRelB = xContactPoint - m_pxMeshObject->GetCentreOfMass();
        m_pxSolver->AddPairingContact<Asura_Physics_Ragdoll_CollisionObject,Asura_Physics_RigidBodyInstance>(&m_xCollisionRagdoll, xRelA, m_pxMeshObject, xRelB, xNormal, fPenetration);
        m_pxParentRagdoll->SetIsInContactWithObject(true);
        bDoCollisionFX = m_pxParentRagdoll->GetReportObjectCollisionFX();
        if (bDoCollisionFX) {
            m_pxParentRagdoll->RegisterEntityCFX(m_xCollisionRagdoll.GetLinearVelocity(), xContactPoint, xNormal, m_pxMeshObject->GetAssociatedEntityGuid(), m_pxMeshObject->GetHandle());
        }
        if (m_pxMeshObject->HasOwnRestFrame()) {
            fGravityDotNormal = xNormal.GetY();
            fVERTICAL_BOUNDARY = 0.707106769f;
            if (-fVERTICAL_BOUNDARY > fGravityDotNormal) {
                m_pxParentRagdoll->LinkToRestFrame(m_pxMeshObject->GetOwnedRestFrame());
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1834
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_CollisionObject::GetBoundingBoxInOtherObjectSpace is line 1865, but line 1897 is the first free one
// match: 0x01113930
// Asura_Physics_Ragdoll_CollisionObject::GetBoundingBoxInOtherObjectSpace
void Asura_Physics_Ragdoll_CollisionObject::GetBoundingBoxInOtherObjectSpace(Asura_Bounding_Box &xBox, const Asura_AVector3 &xPos, const Asura_AMatrix3x3 &xOri) const
{
    const Asura_AVector3 &xExtents;
    const float fRadius;
    const float fHalfHeight;
    const float fLength;
    xExtents = m_pxDesc->GetCollisionExtents();
    fRadius = xExtents.GetX();
    if (m_pxDesc->GetCollisionProxyType() != Asura_Physics_Ragdoll_Desc_CollisionObject::COLLISION_SPHERE) {
    } else {
        Asura_AVector3 xRelPosition = xOri.ApplyTranspose(GetPosition() - xPos);
        xBox.SetToPoint(Asura_Vector_3(xRelPosition));
        xBox.Grow(fRadius);
        return;
    }
    fHalfHeight = xExtents.GetZ();
    fLength = Asura_Maths::Max<float>(0.0f, fHalfHeight - fRadius);
    Asura_AVector3 xCapsuleAxis = GetOrientation().GetColumn2();
    Asura_AVector3 xOffset = xCapsuleAxis * fLength;
    Asura_AVector3 xPoint1 = GetPosition() + xOffset;
    Asura_AVector3 xPoint2 = GetPosition() - xOffset;
    Asura_AVector3 xRelPosition1 = xOri.ApplyTranspose(xPoint1 - xPos);
    Asura_AVector3 xRelPosition2 = xOri.ApplyTranspose(xPoint2 - xPos);
    xBox.SetToPoint(Asura_Vector_3(xRelPosition1));
    xBox.Set(Asura_Vector_3(xRelPosition2));
    xBox.Grow(fRadius);
} // pdbx: the closing brace's line entry is line 1912
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_CollisionObject::FindObjectContacts is line 1916, but line 1927 is the first free one
// match: 0x01113CB0
// Asura_Physics_Ragdoll_CollisionObject::FindObjectContacts
void Asura_Physics_Ragdoll_CollisionObject::FindObjectContacts(Asura_Physics_Ragdoll *const pxParentRagdoll, Asura_Physics_Solver_Data *const pxSolver)
{
    // pdbx: partial lift (1 of 260 instructions unrecognised)
    const bool bDoCollisionFX;
    const Asura_Physics_Broadphase_Entry *pxFirstEntry;
    static const float fVERTICAL_BOUNDARY;
    const Asura_Physics_Broadphase_Entry *pxEntry;
    const Asura_Physics_RigidBodyDefinition *pxDefn;
    Asura_Physics_RigidBodyInstance *const pxObject;
    static unsigned char ucIgnore;
    const bool bSetupOK;
    const Asura_CollisionMesh *pxMesh;
    Asura_Bounding_Box xRagdollBBInMeshSpace;
    Asura_AVector3 xPos;
    Asura_AMatrix3x3 xOri;
    const Asura_StaticBVH &xPolyTree;
    float fSeparation;
    float fPenetration;
    const float fGravityDotNormal;
    if (GetIgnoreObjects()) {
        return;
    }
    pxFirstEntry = pxParentRagdoll->GetCollisionList();
    if (pxFirstEntry == NULL) {
        return;
    }
    Asura_Physics_MPR_Body xCollisionObjectMPRBody(this);
    bDoCollisionFX = pxParentRagdoll->GetReportObjectCollisionFX();
    pxEntry = pxFirstEntry;
    for (; pxEntry != NULL; pxEntry = pxEntry->GetNextEntry()) {
        pxObject = pxEntry->GetInstance();
        if (pxObject == NULL) {
            continue;
        }
        if (pxParentRagdoll->ShouldIgnoreObject(pxObject)) {
            continue;
        }
        pxDefn = pxObject->GetDefinition();
        if (pxDefn == NULL) {
            AsuraAssert_CheckForInitialise();
            if (ucIgnore != g_ucAssertIgnoreCounter && pxDefn == NULL) {
                bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\physics\\asura_physics_ragdoll.cpp", 1916 + 34, "pxDefn", &ucIgnore);
                if (bSetupOK) {
                    if (Asura_AssertfFired("Found physics object for entity %d which wasn't initialised in project code - skipping", pxObject->GetAssociatedEntityGuid())) {
                        // unrec +0x0137: int3
                    }
                }
            }
            continue;
        }
        if (pxObject->GetCollisionProxy() == Asura_Physics_RigidBodyInstance::COLLISION_PROXY_POLYGONAL) {
            pxMesh = pxDefn->GetCollisionMesh();
            if (pxMesh == NULL) {
                continue;
            }
            xOri.m_xC0.m_fX = pxObject->GetOrientation().m_xC0.m_fX;
            xPos.m_fX = pxObject->GetRenderingPosition().m_fX;
            xPos.m_fY = pxObject->GetRenderingPosition().m_fY;
            xPos.m_fZ = pxObject->GetRenderingPosition().m_fZ;
            xPos.m_fW = pxObject->GetRenderingPosition().m_fW;
            pxObject->GetRenderingPosition();
            GetBoundingBoxInOtherObjectSpace(xRagdollBBInMeshSpace, xPos, xOri);
            Asura_Physics_Ragdoll_ObjectPolygonFunctor xFindObjectPolyFunctor(*this, xCollisionObjectMPRBody, pxParentRagdoll, *pxMesh, xPos, xOri, pxObject, pxSolver);
            xPolyTree = pxMesh->GetPolyTree();
            xPolyTree.TestAABB<Asura_Physics_Ragdoll_ObjectPolygonFunctor>(xRagdollBBInMeshSpace, xFindObjectPolyFunctor);










































        } else {

            Asura_Physics_MPR_Body xBody2(pxObject);

            Asura_AVector3 xNormal;


            if (Asura_Physics_CCD::MPR_Test(xCollisionObjectMPRBody, xBody2, xNormal, fSeparation, false)) {


                if (pxObject->IsAsleep()) {
                    if (pxParentRagdoll->ShouldWakePartner()) {
                        pxObject->WakeUp();
                    }
                }
                if (pxParentRagdoll->IsAsleep()) {
                    if (pxObject->ShouldWakePartner()) {
                        pxParentRagdoll->WakeUp();
                    }
                }
                Asura_AVector3 xContactPoint = xCollisionObjectMPRBody.GetSupportPoint(xNormal, false);
                fPenetration = -fSeparation;
                Asura_AVector3 xRelA = xContactPoint - GetPosition();
                Asura_AVector3 xRelB = xContactPoint - pxObject->GetCentreOfMass();
                pxSolver->AddPairingContact<Asura_Physics_Ragdoll_CollisionObject,Asura_Physics_RigidBodyInstance>(this, xRelA, pxObject, xRelB, xNormal, fPenetration);
                pxParentRagdoll->SetIsInContactWithObject(true);
                if (bDoCollisionFX) {
                    pxParentRagdoll->RegisterEntityCFX(GetLinearVelocity(), xContactPoint, xNormal, pxObject->GetAssociatedEntityGuid(), pxObject->GetHandle());
                }
                if (pxObject->HasOwnRestFrame()) {

                    fGravityDotNormal = xNormal.GetY();


                    if (-fVERTICAL_BOUNDARY > fGravityDotNormal) {

                        pxParentRagdoll->LinkToRestFrame(pxObject->GetOwnedRestFrame());
                    }
                }
            }
        }
    }
}





































































































































































// match: 0x01114660
// Asura_Physics_Ragdoll_CollisionObject::FindRagdollContacts
void Asura_Physics_Ragdoll_CollisionObject::FindRagdollContacts(Asura_Physics_Ragdoll *const pxParentRagdoll, Asura_Physics_Solver_Data *const pxSolver)
{
    Asura_Physics_Island *const pxIsland;
    static unsigned char ucIgnore;
    Asura_Physics_Island_RagdollNode *pxOtherRagdollNode;
    Asura_Physics_Ragdoll *const pxOtherRagdoll;
    const unsigned int uObjectCount;
    unsigned int uObject;
    Asura_Physics_Ragdoll_CollisionObject &xOtherObject;
    float fSeparation;
    float fPenetration;
    Asura_Physics_MPR_Body xCollisionObjectMPRBody(this);
    pxIsland = pxParentRagdoll->GetIsland();
    ASURA_ASSERT(pxIsland, "Unexpected NULL physics island");
    if (pxIsland == NULL) {
        return;
    }
    pxOtherRagdollNode = pxIsland->GetFirstRagdollNode();
    for (; pxOtherRagdollNode != NULL; pxOtherRagdollNode = pxOtherRagdollNode->m_pxNextNode) {
        pxOtherRagdoll = pxOtherRagdollNode->m_pxData;
        ASURA_ASSERT(pxOtherRagdoll, "Unexpected NULL ragdoll pointer in island");
        if (pxOtherRagdoll != NULL && pxOtherRagdoll != pxParentRagdoll) {
            uObjectCount = pxOtherRagdoll->GetNumberOfObjects();

            uObject = 0u;
            for (; uObject < uObjectCount; uObject = uObject + 1) {
                xOtherObject = pxOtherRagdoll->GetCollisionObject(uObject);




                Asura_Physics_MPR_Body xOtherBody(&xOtherObject);

                Asura_AVector3 xNormal;


                if (Asura_Physics_CCD::MPR_Test(xCollisionObjectMPRBody, xOtherBody, xNormal, fSeparation, false)) {

                    Asura_AVector3 xContactPoint = xCollisionObjectMPRBody.GetSupportPoint(xNormal, false);
                    fPenetration = -fSeparation;

                    Asura_AVector3 xRelA = xContactPoint - GetPosition();
                    Asura_AVector3 xRelB = xContactPoint - xOtherObject.GetPosition();

                    pxSolver->AddPairingContact<Asura_Physics_Ragdoll_CollisionObject,Asura_Physics_Ragdoll_CollisionObject>(this, xRelA, &xOtherObject, xRelB, xNormal, fPenetration);
                }








            }
        }

    }
}










// match: 0x01114FF0
// Asura_Physics_Ragdoll_ObjectIterator::Asura_Physics_Ragdoll_ObjectIterator
Asura_Physics_Ragdoll_ObjectIterator::Asura_Physics_Ragdoll_ObjectIterator(Asura_Physics_Island_RagdollNode *const pxRagdollNode, const unsigned int uIndex)
    : m_pxRagdollNode(pxRagdollNode), m_uIndex(uIndex), m_uIndexMax(0u)
{
    static unsigned char ucIgnore;
    ASURA_ASSERT(pxRagdollNode && pxRagdollNode->m_pxData, "Invalid ragdoll list node passed as argument");
    if (pxRagdollNode != NULL && pxRagdollNode->m_pxData != NULL) {

        m_uIndexMax = pxRagdollNode->m_pxData->GetNumberOfObjects();
    }

    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter && m_uIndex >= m_uIndexMax) {
        if (Asura_AssertFired("c:\\sourcecode\\asura_root\\asura\\independent\\physics\\asura_physics_ragdoll.cpp", 2329, "m_uIndex < m_uIndexMax", "Invalid collision object index passed as argument", &ucIgnore)) {
        }
    }
} // pdbx: the closing brace's line entry is line 2330
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_ObjectIterator::Asura_Physics_Ragdoll_ObjectIterator is line 2336, but line 2334 is the first free one
// match: 0x01115150
// Asura_Physics_Ragdoll_ObjectIterator::Asura_Physics_Ragdoll_ObjectIterator
Asura_Physics_Ragdoll_ObjectIterator::Asura_Physics_Ragdoll_ObjectIterator(const Asura_Physics_Ragdoll_ObjectIterator &xOther)
    : m_pxRagdollNode(xOther.m_pxRagdollNode), m_uIndex(xOther.m_uIndex), m_uIndexMax(xOther.m_uIndexMax)
{ }
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_ObjectIterator::operator++ is line 2340, but line 2340 is the first free one
// match: 0x011151C0
// Asura_Physics_Ragdoll_ObjectIterator::operator++
Asura_Physics_Ragdoll_ObjectIterator &Asura_Physics_Ragdoll_ObjectIterator::operator++()
{
    if (IsIterating()) {
        ASURA_ASSERT(m_uIndex < m_uIndexMax, "Invalid collision object index");
        m_uIndex = m_uIndex + 1;
        if (m_uIndex >= m_uIndexMax) {

            NextRagdoll();
        }
    }

    return *this;
}
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_ObjectIterator::NextRagdoll is line 2359, but line 2356 is the first free one
// match: 0x011152B0
// Asura_Physics_Ragdoll_ObjectIterator::NextRagdoll
void Asura_Physics_Ragdoll_ObjectIterator::NextRagdoll()
{
    if (IsIterating()) {
        m_pxRagdollNode = m_pxRagdollNode->m_pxNextNode;
        if (m_pxRagdollNode != NULL) {

            m_uIndexMax = m_pxRagdollNode->m_pxData->GetNumberOfObjects();
            m_uIndex = 0u;

        }
    }
} // pdbx: the closing brace's line entry is line 2370
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_ObjectIterator::IsIterating is line 2373, but line 2371 is the first free one
// match: 0x01115350
// Asura_Physics_Ragdoll_ObjectIterator::IsIterating
bool Asura_Physics_Ragdoll_ObjectIterator::IsIterating() const
{
    return m_pxRagdollNode != NULL;
} // pdbx: the closing brace's line entry is line 2375
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_ObjectIterator::GetData is line 2377, but line 2378 is the first free one
// match: 0x011153A0
// Asura_Physics_Ragdoll_ObjectIterator::GetData
Asura_Physics_Ragdoll_CollisionObject &Asura_Physics_Ragdoll_ObjectIterator::GetData()
{ return m_pxRagdollNode->m_pxData->GetCollisionObject(m_uIndex); }
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_ObjectIterator::GetRagdoll is line 2380, but line 2383 is the first free one
// match: 0x01115400
// Asura_Physics_Ragdoll_ObjectIterator::GetRagdoll
Asura_Physics_Ragdoll *Asura_Physics_Ragdoll_ObjectIterator::GetRagdoll()
{ return m_pxRagdollNode->m_pxData; }
// pdbx: overlap: the first line entry of Asura_Physics_Ragdoll_System::FindRagdollContacts is line 2391, but line 2388 is the first free one
// match: 0x01114A90
// Asura_Physics_Ragdoll_System::FindRagdollContacts
void Asura_Physics_Ragdoll_System::FindRagdollContacts(Asura_Physics_Island *const pxIsland, Asura_Physics_Solver_Data *const pxSolver)
{
    // pdbx: partial lift (2 of 200 instructions unrecognised)
    Asura_Physics_Island_RagdollNode *const pxFirstRagdoll;
    Asura_Physics_Ragdoll *const pxOuterRagdoll;
    Asura_Physics_Ragdoll_CollisionObject &xOuterObject;
    static unsigned char ucIgnore;
    Asura_Physics_Ragdoll *const pxInnerRagdoll;
    Asura_Physics_Ragdoll_CollisionObject &xInnerObject;
    float fSeparation;
    float fPenetration;
    pxFirstRagdoll = pxIsland->GetFirstRagdollNode();
    if (pxFirstRagdoll != NULL) {
        Asura_Physics_Ragdoll_ObjectIterator xOuterItr(pxFirstRagdoll, 0u);
        // unrec +0x0053: jmp 0x1114aed
        xOuterItr.operator++();
        while (xOuterItr.IsIterating()) {
            xOuterObject = xOuterItr.GetData();
            if (xOuterObject.GetIgnoreObjects()) {
                continue;
            }
            pxOuterRagdoll = xOuterItr.GetRagdoll();
            ASURA_ASSERT(pxOuterRagdoll, "Unexpected NULL ragdoll pointer");
            if (!pxOuterRagdoll->GetIgnoreRagdolls()) {
                Asura_Physics_MPR_Body xOuterBody(&xOuterObject);
                Asura_Physics_Ragdoll_ObjectIterator xInnerItr(xOuterItr);
                // unrec +0x011A: jmp 0x1114bb7
                xInnerItr.operator++();
                while (xInnerItr.IsIterating()) {
                    xInnerObject = xInnerItr.GetData();
                    pxInnerRagdoll = xInnerItr.GetRagdoll();
                    ASURA_ASSERT(pxInnerRagdoll, "Unexpected NULL ragdoll pointer");


                    if (!pxOuterRagdoll->ShouldIgnoreObject(&xInnerObject, pxInnerRagdoll)) {

                        Asura_Physics_MPR_Body xInnerBody(&xInnerObject);

                        Asura_AVector3 xNormal;


                        if (Asura_Physics_CCD::MPR_Test(xOuterBody, xInnerBody, xNormal, fSeparation, false)) {

                            Asura_AVector3 xContactPoint = xOuterBody.GetSupportPoint(xNormal, false);
                            fPenetration = -fSeparation;

                            Asura_AVector3 xRelA = xContactPoint - xOuterObject.GetPosition();
                            Asura_AVector3 xRelB = xContactPoint - xInnerObject.GetPosition();

                            pxSolver->AddPairingContact<Asura_Physics_Ragdoll_CollisionObject,Asura_Physics_Ragdoll_CollisionObject>(&xOuterObject, xRelA, &xInnerObject, xRelB, xNormal, fPenetration);


                            if (pxInnerRagdoll->IsAsleep()) {
                                if (pxOuterRagdoll->ShouldWakePartner()) {
                                    pxInnerRagdoll->WakeUp();
                                }
                            }
                            if (pxOuterRagdoll->IsAsleep()) {
                                if (pxInnerRagdoll->ShouldWakePartner()) {
                                    pxOuterRagdoll->WakeUp();
                                }
                            }
                        }
                    }

                }
            }


            xOuterObject.FindObjectContacts(xOuterItr.GetRagdoll(), pxSolver);

        }
    }
} // pdbx: the closing brace's line entry is line 2464

// match: 0x01115440
// Asura_Physics_Ragdoll_Constraint::Asura_Physics_Ragdoll_Constraint
Asura_Physics_Ragdoll_Constraint::Asura_Physics_Ragdoll_Constraint(const Asura_AVector3 &xConstraintWorldPosition, const Asura_AMatrix3x3 &xConstraintWorldOrientation, const Asura_Physics_Ragdoll *const pxRagdoll, const unsigned int uCollisionObjectIndex)
    : m_uObjectIndex(uCollisionObjectIndex)
{
    Asura_AMatrix3x3 xInverseBodyOrientation;
    if (pxRagdoll != NULL) {
        xInverseBodyOrientation.m_xC0.m_fX = pxRagdoll->GetObjectOrientation(uCollisionObjectIndex).m_xC0.m_fX;
        xInverseBodyOrientation.Transpose();

        SetRelativePosition(xConstraintWorldPosition - pxRagdoll->GetObjectPosition(uCollisionObjectIndex) * xInverseBodyOrientation);
        SetRelativeJointSpace(xConstraintWorldOrientation * xInverseBodyOrientation);
    }

    Reposition(xConstraintWorldPosition, xConstraintWorldOrientation);
}

// pdbx: globals the PDB places in Asura_Physics_Ragdoll.obj (their lines are not recorded):
//   0x01994164  const float fASURA_RAGDOLL_ALLOWED_JOINT_SEPERATION_THRESHOLD;
//   0x01994168  const float fASURA_RAGDOLL_DEFAULT_COLLOBJECT_DRAG;
//   0x0199416C  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x01994170  const float fHIGH_PENETRATION_THRESHOLD;
//   0x01994174  const float fTOTAL_TIME_IN_CONTACT_BEFORE_SLEEPING;
//   0x01994178  const float fTOTAL_TIME_MOTIONLESS_BEFORE_SLEEPING;
//   0x01994184  const float LargeFloat;
//   0x01994188  const float Pi;
//   0x0199418C  const float fSQRT_2;
//   0x01A2FBE0  float dvs_fRagdollAnimationInheritance;
//   0x01A2FBE4  bool dbg_bInheritBoneVelocities;
//   0x01A2FBE8  float dbg_fDefaultCollisionObjectDrag;
//   0x01BD1754  unsigned int g_uDebugRenderCategory;
//   0x01BD1758  Asura_Task_Queue<Asura_Physics_RagdollList> *g_pxRagdollUpdateTask;
//   0x01BD175C  Asura_Physics_RagdollList *g_pxRagdollUpdateList;
//   0x01BD1772  unsigned char ucIgnore;
//   0x01BD1773  unsigned char ucIgnore;
//   0x01BD1774  const float fONE_OVER_SQRT_2;
//   0x01BD1778  const float fASURA_CONE_TWIST_CONSTRAINT_MIN_SWING_LIMIT;
//   0x01BD177C  const float fASURA_CONE_TWIST_CONSTRAINT_MIN_TWIST_LIMIT;

// pdbx: functions the PDB places in Asura_Physics_Ragdoll.obj whose lines are in other files (or that have none):
//   0x011100D0  Asura_Animation::IncrementNumTimerUpdates  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:590
//   0x01110070  Asura_Hierarchy_TweenStore_BoneData::SetOrientation  c:\sourcecode\asura_root\asura\independent\animation\asura_hierarchy_tween.h:260
//   0x0111AD10  Asura_TemplateHashTree<Asura_Physics_Ragdoll_Description>::Asura_TemplateHashTree<Asura_Physics_Ragdoll_Description>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtree.h:873
//   0x01115880  Asura_TemplateHashTree<Asura_Physics_Ragdoll_Description>::GetDataByHash  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtree.h:876
//   0x011165E0  Asura_TemplateTree_Node<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>::Asura_TemplateTree_Node<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:140
//   0x01117060  Asura_TemplateTree_Node<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>::UpdateBalanceFactorAndDepth  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:165
//   0x0111AD70  Asura_TemplateTree<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>::Asura_TemplateTree<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:258
//   0x0111AE60  Asura_TemplateTree<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>::~Asura_TemplateTree<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:262
//   0x011158E0  Asura_TemplateTree<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>::Reset  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:278
//   0x01115F30  Asura_TemplateTree<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>::GetData  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:285
//   0x01115950  Asura_TemplateTree<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>::AddNode  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:446
//   0x01116030  Asura_TemplateTree<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>::FreeAll  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:706
//   0x011166F0  Asura_TemplateTree<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>::FreeAllRecursive  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:734
//   0x011167C0  Asura_TemplateTree<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>::FindNode  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:748
//   0x01116EE0  Asura_TemplateTree<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>::Compare  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:975
//   0x01117510  Asura_TemplateTree<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>::RotateOnceLeft  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:995
//   0x01117600  Asura_TemplateTree<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>::RotateOnceRight  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1013
//   0x011176F0  Asura_TemplateTree<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>::RotateTwiceLeft  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1035
//   0x01117880  Asura_TemplateTree<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>::RotateTwiceRight  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1060
//   0x01116F80  Asura_TemplateTree<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>::ReBalance  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1088
//   0x01116880  Asura_TemplateTree<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>::Insert  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1129
//   0x01116270  Asura_TemplateTree<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>::Insert  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1331
//   0x011171C0  Asura_TrackingHandlePool_Node<Asura_Physics_Ragdoll>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:707
//   0x01117A10  Asura_TrackingHandlePool_Node<Asura_Physics_Ragdoll>::Asura_TrackingHandlePool_Node<Asura_Physics_Ragdoll>  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:730
//   0x01116B30  Asura_TrackingHandlePool_Node<Asura_Physics_Ragdoll>::~Asura_TrackingHandlePool_Node<Asura_Physics_Ragdoll>  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:738
//   0x01116C80  Asura_TrackingHandlePool_Node<Asura_Physics_Ragdoll>::Allocate  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:745
//   0x01116D40  Asura_TrackingHandlePool_Node<Asura_Physics_Ragdoll>::Deallocate  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:757
//   0x01116300  Asura_TrackingHandlePool_Iterator<Asura_Physics_Ragdoll>::GetCurrentHandle  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:880
//   0x0111AC10  Asura_TrackingHandlePool<Asura_Physics_Ragdoll>::Asura_TrackingHandlePool<Asura_Physics_Ragdoll>  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:908
//   0x0111AC70  Asura_TrackingHandlePool<Asura_Physics_Ragdoll>::~Asura_TrackingHandlePool<Asura_Physics_Ragdoll>  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:917
//   0x01116350  Asura_TrackingHandlePool<Asura_Physics_Ragdoll>::Reset  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:927
//   0x011163F0  Asura_TrackingHandlePool<Asura_Physics_Ragdoll>::Allocate  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:933
//   0x011164A0  Asura_TrackingHandlePool<Asura_Physics_Ragdoll>::Deallocate  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:963
//   0x011169F0  Asura_TrackingHandlePool<Asura_Physics_Ragdoll>::AddANewPool  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:1040
//   0x0111A9C0  Asura_MempoolFactory_Template<Asura_Physics_Ragdoll>::Asura_MempoolFactory_Template<Asura_Physics_Ragdoll>  c:\sourcecode\asura_root\asura\independent\core\asura_mempoolfactory_template.h:31
//   0x0111AAF0  Asura_MempoolFactory_Template<Asura_Physics_Ragdoll>::~Asura_MempoolFactory_Template<Asura_Physics_Ragdoll>  c:\sourcecode\asura_root\asura\independent\core\asura_mempoolfactory_template.h:39
//   0x011156D0  Asura_MempoolFactory_Template<Asura_Physics_Ragdoll>::Reset  c:\sourcecode\asura_root\asura\independent\core\asura_mempoolfactory_template.h:49
//   0x011157C0  Asura_MempoolFactory_Template<Asura_Physics_Ragdoll>::CreateInstance  c:\sourcecode\asura_root\asura\independent\core\asura_mempoolfactory_template.h:70
//   0x01115820  Asura_MempoolFactory_Template<Asura_Physics_Ragdoll>::DestroyInstance  c:\sourcecode\asura_root\asura\independent\core\asura_mempoolfactory_template.h:76
//   0x01119950  Asura_StaticBVH::TestAABB<Asura_Physics_Ragdoll_ObjectPolygonFunctor>  c:\sourcecode\asura_root\asura\independent\core\asura_staticbvh.h:166
//   0x01115B60  Asura_Task_Queue<Asura_Physics_RagdollList>::Asura_Task_Queue<Asura_Physics_RagdollList>  c:\sourcecode\asura_root\asura\independent\core\threads\asura_task_queue.h:26
//   0x01115E60  Asura_Task_Queue<Asura_Physics_RagdollList>::~Asura_Task_Queue<Asura_Physics_RagdollList>  c:\sourcecode\asura_root\asura\independent\core\threads\asura_task_queue.h:32
//   0x01115BE0  Asura_Task_Queue<Asura_Physics_RagdollList>::SetHeadOfQueue  c:\sourcecode\asura_root\asura\independent\core\threads\asura_task_queue.h:43
//   0x01115C30  Asura_Task_Queue<Asura_Physics_RagdollList>::OnSubmissionCallback  c:\sourcecode\asura_root\asura\independent\core\threads\asura_task_queue.h:52
//   0x01115C70  Asura_Task_Queue<Asura_Physics_RagdollList>::DoTaskCallback  c:\sourcecode\asura_root\asura\independent\core\threads\asura_task_queue.h:54
//   0x01114580  Asura_CollisionMesh::GetPolyTree  c:\sourcecode\asura_root\asura\independent\mesh\asura_collisionmesh.h:358
//   0x01112850  Asura_Physics_System::GetGravityScalar  c:\sourcecode\asura_root\asura\independent\physics\asura_physics.h:163
//   0x0111A1C0  Asura_Physics_Tri::GetBoundingBox  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ccd.h:195
//   0x01113550  Asura_Physics_ContactCluster::AddContactPosition  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_contactcluster.h:76
//   0x01111B30  Asura_Physics_ContactCluster_List::Asura_Physics_ContactCluster_List  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_contactcluster.h:136
//   0x0110E210  Asura_Physics_ContactCluster_List::~Asura_Physics_ContactCluster_List  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_contactcluster.h:140
//   0x0110F020  Asura_Physics_ContactCluster_List::Reset  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_contactcluster.h:145
//   0x0110E260  Asura_Physics_ContactCluster_List::Destroy  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_contactcluster.h:150
//   0x0110F070  Asura_Physics_ContactCluster_List::GetFirstCluster  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_contactcluster.h:166
//   0x01113430  Asura_Physics_ContactCluster_List::AddContactPosition  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_contactcluster.h:171
//   0x01114A50  Asura_Physics_Island::GetFirstRagdollNode  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_island.h:158
//   0x0110BD10  Asura_Physics_Ragdoll_CFX_Reporter::Reset  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:58
//   0x011137B0  Asura_Physics_Ragdoll_CFX_Reporter::RegisterContactWithEnv  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:63
//   0x01114490  Asura_Physics_Ragdoll_CFX_Reporter::RegisterContactWithEntity  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:83
//   0x0110BDF0  Asura_Physics_Ragdoll::GetReportEnvironmentCollisionFX  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:141
//   0x0110BE40  Asura_Physics_Ragdoll::GetReportObjectCollisionFX  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:144
//   0x01114310  Asura_Physics_Ragdoll::ShouldWakePartner  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:198
//   0x011143A0  Asura_Physics_Ragdoll::IsMoving  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:214
//   0x01114FA0  Asura_Physics_Ragdoll::GetIgnoreRagdolls  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:253
//   0x011136F0  Asura_Physics_Ragdoll::GetIgnoreEnvironment  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:261
//   0x0110F170  Asura_Physics_Ragdoll::GetIsInContactWithObject  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:269
//   0x0110BCB0  Asura_Physics_Ragdoll::ResetCFX  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:306
//   0x0110BD60  Asura_Physics_Ragdoll::ReportCFX  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:310
//   0x01113740  Asura_Physics_Ragdoll::RegisterEnvCFX  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:317
//   0x01114420  Asura_Physics_Ragdoll::RegisterEntityCFX  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:322
//   0x0110F1C0  Asura_Physics_Ragdoll::ClearCollisionList  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:355
//   0x0110F4A0  Asura_Physics_Ragdoll::GetCollisionList  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:360
//   0x01119910  Asura_Physics_Ragdoll_CollisionObject::GetBodyState  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:543
//   0x01110030  Asura_Physics_Ragdoll_CollisionObject::GetOrientation  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:547
//   0x011138A0  Asura_Physics_Ragdoll_CollisionObject::GetLinearVelocity  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:553
//   0x0110F220  Asura_Physics_Ragdoll_CollisionObject::GetAngularVelocity  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:554
//   0x01119520  Asura_Physics_Ragdoll_CollisionObject::GetWorldInvInertiaTensor  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:556
//   0x01110E20  Asura_Physics_Ragdoll_CollisionObject::ApplyImpulseAtRelativePosition  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:569
//   0x01110B20  Asura_Physics_Ragdoll_CollisionObject::ApplyImpulse  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:580
//   0x01110BE0  Asura_Physics_Ragdoll_CollisionObject::GetInvMass  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:591
//   0x01111720  Asura_Physics_Ragdoll_CollisionObject::GetDrag  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:593
//   0x0110EC60  Asura_Physics_Ragdoll_CollisionObject::GetIgnoreObjects  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:597
//   0x011138E0  Asura_Physics_Ragdoll_CollisionObject::GetIgnoreEnvironment  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:601
//   0x0110F260  Asura_Physics_Ragdoll_CollisionObject::ApplyPendingImpulse  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:656
//   0x01112B80  Asura_Physics_Ragdoll_CollisionObject::SetGameTimeScaledDrag  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:666
//   0x0110C820  Asura_Physics_Ragdoll_Description::GetNumberOfHierarchyNodes  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:44
//   0x0110DE50  Asura_Physics_Ragdoll_Description::GetNumberOfCollisionObjects  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:45
//   0x0110F0B0  Asura_Physics_Ragdoll_Description::GetNumberOfJoints  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:46
//   0x0110C610  Asura_Physics_Ragdoll_Description::SetName  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:56
//   0x0110FE50  Asura_Physics_Ragdoll_Desc_HierarchyNode::GetRelativeOrientation  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:125
//   0x0110FE90  Asura_Physics_Ragdoll_Desc_HierarchyNode::GetRelativePosition  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:126
//   0x0110DE90  Asura_Physics_Ragdoll_Desc_HierarchyNode::GetCollisionObject  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:127
//   0x0110DED0  Asura_Physics_Ragdoll_Desc_CollisionObject::GetRelativeOrientation  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:203
//   0x0110DF10  Asura_Physics_Ragdoll_Desc_CollisionObject::GetRelativePosition  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:204
//   0x011106D0  Asura_Physics_Ragdoll_Desc_CollisionObject::GetCollisionExtents  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:206
//   0x0110DF50  Asura_Physics_Ragdoll_Desc_CollisionObject::GetHierarchyNode  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:208
//   0x01110710  Asura_Physics_Ragdoll_Desc_CollisionObject::GetCollisionProxyType  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:210
//   0x01112A90  Asura_Physics_Ragdoll_Desc_CollisionObject::GetInvInertiaTensor  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:212
//   0x01110C40  Asura_Physics_Ragdoll_Desc_CollisionObject::GetInvMass  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:214
//   0x0110DF90  Asura_Physics_Ragdoll_Desc_CollisionObject::GetDrag  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:216
//   0x011192A0  Asura_Physics_Ragdoll_Desc_Joint::IsValid  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:315
//   0x0110F0F0  Asura_Physics_Ragdoll_Desc_Joint::GetObjectA  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:320
//   0x0110F130  Asura_Physics_Ragdoll_Desc_Joint::GetObjectB  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:321
//   0x01119320  Asura_Physics_Ragdoll_Desc_Joint::GetPositionRelativeToA  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:324
//   0x01119360  Asura_Physics_Ragdoll_Desc_Joint::GetPositionRelativeToB  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:325
//   0x011193A0  Asura_Physics_Ragdoll_Desc_Joint::GetJointSpaceRelativeToA  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:328
//   0x011193E0  Asura_Physics_Ragdoll_Desc_Joint::GetJointSpaceRelativeToB  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:329
//   0x01119420  Asura_Physics_Ragdoll_Desc_Joint::GetSwingLimitX  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:334
//   0x01119460  Asura_Physics_Ragdoll_Desc_Joint::GetSwingLimitY  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:335
//   0x011194A0  Asura_Physics_Ragdoll_Desc_Joint::GetTwistLimit  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:336
//   0x011194E0  Asura_Physics_Ragdoll_Desc_Joint::GetSeparationLimit  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll_description.h:338
//   0x01110120  Asura_Physics_RestFrame::IsMoving  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_restframe.h:52
//   0x018C7D80  `dynamic initializer for 'fASURA_CONE_TWIST_CONSTRAINT_MIN_SWING_LIMIT''  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_solver.h:31
//   0x018C7DD0  `dynamic initializer for 'fASURA_CONE_TWIST_CONSTRAINT_MIN_TWIST_LIMIT''  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_solver.h:32
//   0x01119560  Asura_Physics_Solver_ConeTwistConstraint::CalculateAngularJacobian  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_solver.h:298
//   0x011197A0  Asura_Physics_Solver_Data::AddPairingContact<Asura_Physics_Ragdoll_CollisionObject,Asura_Physics_RigidBodyInstance>  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_solver.h:836
//   0x0111A270  Asura_Physics_Solver_Data::AddPairingContact<Asura_Physics_Ragdoll_CollisionObject,Asura_Physics_Ragdoll_CollisionObject>  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_solver.h:836
//   0x0111A780  Asura_Physics_Solver_Data::FindSolverBody<Asura_Physics_Ragdoll_CollisionObject>  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_solver.h:881
//   0x01119630  ApproxAbsArcTan2  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_solver.h:1225
//   0x01117F10  Asura_Physics_SetupConeTwistConstraint<Asura_Physics_Ragdoll_Desc_Joint,Asura_Physics_Ragdoll_CollisionObject>  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_solver.h:1252
//   0x01115670  Asura_Physics_Constraint_RigidBodyData::SetRelativeJointSpace  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint.h:54
//   0x011155B0  Asura_Physics_Constraint_OneBody::SetRelativePosition  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint.h:245
//   0x01115610  Asura_Physics_Constraint_OneBody::SetRelativeJointSpace  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint.h:246
//   0x0111A590  Asura_Physics_Constraint_ListNode<Asura_Physics_Ragdoll_Constraint>::Asura_Physics_Constraint_ListNode<Asura_Physics_Ragdoll_Constraint>  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:34
//   0x0111A600  Asura_Physics_Constraint_ListNode<Asura_Physics_Ragdoll_Constraint>::GetNext  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:37
//   0x0111A640  Asura_Physics_Constraint_ListNode<Asura_Physics_Ragdoll_Constraint>::GetPrev  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:38
//   0x0111A680  Asura_Physics_Constraint_ListNode<Asura_Physics_Ragdoll_Constraint>::SetNext  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:40
//   0x0111A6D0  Asura_Physics_Constraint_ListNode<Asura_Physics_Ragdoll_Constraint>::SetPrev  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:41
//   0x01117A70  Asura_Physics_Constraint_List<Asura_Physics_Ragdoll_Constraint>::Asura_Physics_Constraint_List<Asura_Physics_Ragdoll_Constraint>  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:91
//   0x01117AC0  Asura_Physics_Constraint_List<Asura_Physics_Ragdoll_Constraint>::~Asura_Physics_Constraint_List<Asura_Physics_Ragdoll_Constraint>  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:105
//   0x01117B10  Asura_Physics_Constraint_List<Asura_Physics_Ragdoll_Constraint>::PushFront  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:126
//   0x01117C20  Asura_Physics_Constraint_List<Asura_Physics_Ragdoll_Constraint>::Erase  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:178
//   0x0111A940  Asura_Physics_Constraint_List<Asura_Physics_Ragdoll_Constraint>::Find  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:207
//   0x0111A720  Asura_Physics_Constraint_List<Asura_Physics_Ragdoll_Constraint>::Contains  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:217
//   0x01117DE0  Asura_Physics_Constraint_List<Asura_Physics_Ragdoll_Constraint>::Clear  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:223
//   0x01110750  Asura_Primitive_Render::DrawCapsuleWorld  c:\sourcecode\asura_root\asura\independent\rendering\asura_primitive_render.h:608
//   0x0110E660  _mm_asura_hadd3_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:74
//   0x0110F2F0  _mm_asura_zero_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:92
//   0x0110DFD0  _mm_asura_loadu3_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:99
//   0x01112550  Asura_AMatrix3x3::Tilde  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:948
//   0x01112670  Asura_AMatrix3x3::Orthogonalise  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:957
//   0x01112750  Asura_AMatrix3x3::Add  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:972
//   0x0111A3E0  Asura_Atomic::CompareAndSwapPointer<Asura_Physics_RagdollList>  c:\sourcecode\asura_root\asura\pc\core\asura_platform_atomic.h:20
//   0x01112C10  Asura_Maths::Power  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:38
//   0x0110E760  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x0111A460  Asura_Maths::Max<unsigned short>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x011127E0  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x011124F0  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:68
//   0x01119230  Asura_Maths::Sign  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:85
//   0x01116200  Asura_Maths::GetCeilLog2  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:131
//   0x0110FF70  Asura_Maths::Sine  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:189
//   0x0110FFD0  Asura_Maths::ArcCosine  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:208
//   0x0110FED0  Asura_Maths::Sqrt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:249
//   0x018C7D30  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x0110C1C0  Asura_Physics_RagdollList::`scalar deleting destructor'  (no line entries)
//   0x0110E0E0  Asura_Physics_Ragdoll_CollisionObject::`vector deleting destructor'  (no line entries)
//   0x0110E1A0  Asura_Physics_Ragdoll_CollisionObject::~Asura_Physics_Ragdoll_CollisionObject  (no line entries)
//   0x01111B80  Asura_Physics_BodyState::Asura_Physics_BodyState  (no line entries)
//   0x01115D80  Asura_TemplateTree_Node<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>::`scalar deleting destructor'  (no line entries)
//   0x01115DF0  Asura_Task_Queue<Asura_Physics_RagdollList>::`scalar deleting destructor'  (no line entries)
//   0x01115ED0  Asura_TemplateTree_Node<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>::~Asura_TemplateTree_Node<unsigned int,Asura_Physics_Ragdoll_Description,Asura_TemplateTree_DefaultCompareFunction>  (no line entries)
//   0x01116680  Asura_TrackingHandlePool_Node<Asura_Physics_Ragdoll>::`scalar deleting destructor'  (no line entries)
//   0x01116DC0  Asura_Physics_Ragdoll::`vector deleting destructor'  (no line entries)
//   0x01116E80  Asura_Physics_Ragdoll::~Asura_Physics_Ragdoll  (no line entries)
//   0x01117420  Asura_Physics_Ragdoll::Asura_Physics_Ragdoll  (no line entries)
//   0x011174A0  Asura_Physics_Ragdoll_CFX_Reporter::Asura_Physics_Ragdoll_CFX_Reporter  (no line entries)
//   0x0111A4D0  Asura_Physics_Constraint_ListNode<Asura_Physics_Ragdoll_Constraint>::`scalar deleting destructor'  (no line entries)
//   0x0111A540  Asura_Physics_Constraint_ListNode<Asura_Physics_Ragdoll_Constraint>::~Asura_Physics_Constraint_ListNode<Asura_Physics_Ragdoll_Constraint>  (no line entries)
//   0x0111AA80  Asura_MempoolFactory_Template<Asura_Physics_Ragdoll>::`scalar deleting destructor'  (no line entries)
//   0x0111ABA0  Asura_TrackingHandlePool<Asura_Physics_Ragdoll>::`scalar deleting destructor'  (no line entries)
//   0x0111AE10  Asura_TemplateHashTree<Asura_Physics_Ragdoll_Description>::~Asura_TemplateHashTree<Asura_Physics_Ragdoll_Description>  (no line entries)
//   0x01900630  `dynamic atexit destructor for 'Asura_Physics_Ragdoll_System::s_xFactory''  (no line entries)
//   0x01900680  `dynamic atexit destructor for 'Asura_Physics_Ragdoll_System::s_xRagdollDescriptionTree''  (no line entries)
