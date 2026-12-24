#include "Physics/Asura_Physics_RigidBody.h"
#include "Physics/Asura_Physics_RigidBodyDefinition.h"
#include "Physics/Asura_Physics.h"
#include "Physics/Asura_Physics_Pairing.h"
#include "Physics/Asura_Physics_RestFrame.h"
#include "Physics/Asura_Physics_Environment.h"
#include "Physics/Asura_Physics_Broadphase.h"
#include "Physics/Asura_Physics_MovementQuery.h"
#include "Physics/Asura_Physics_CollisionReport.h"
#include "Physics/Asura_Physics_CollisionFX_Report.h"
#include "Physics/Asura_Physics_CCD.h"
#include "Physics/Constraints/Asura_Physics_Constraint.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Entity/Asura_Entity_System.h"
#include "Camera/Asura_Camera.h"
#include "Interface/Asura_CommandConsole.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Physics/Asura_Physics_CollisionMesh.h"
#include "Entity/Asura_Entity.h"
// data: 0x01994AB4
static const float fTWIST_FRICTION_SCALE = 0.1f;
// data: 0x01994AB8
static const float fMOTIONLESS_SPEED_THRESHOLD = 0.005f;
// data: 0x01994ABC
static const float fMOTIONLESS_ANGULAR_SPEED_THRESHOLD = 0.005f;
// data: 0x01994AC0
static const float fMOTIONLESS_TIME_THRESHOLD = 0.75f;
static const float fAXIALLYALIGNED_DIST_THRESHOLD = 0.005f;
// data: 0x01994AC8
static const float fAXIALLYALIGNED_MOVEMENT_THRESHOLD = 0.00001f;
// data: 0x01994ACC
static const float fPRECOLLISION_MOVEMENT_THRESHOLD = 0.0001f;
// data: 0x01994AD0
static const float fPOSTCOLLISION_MOVEMENT_THRESHOLD = 0.00001f;
// data: 0x01994AD4
static const float fVERTICAL_BOUNDARY = 0.707106769f;
// data: 0x01994AD8
static const float fEDGE_AS_FLOOR_THRESHOLD = 0.9848f;

static const float fDEFAULT_AIR_DRAG = 0.999f;

static const float fDEFAULT_ELASTICITY = 0.5f;

static const float fDEFAULT_FRICTION = 1.0f;

static const float fDEFAULT_ANGULAR_DRAG = 0.99f;
// data: 0x01994AEC
static const float fSELF_RIGHTING_CONSTRAINT = 0.195090294f;
// data: 0x01994AF0
static const float fASURA_PHYSICS_ACTOR_MOVEMENT_DEADZONE = 0.0004f;
// data: 0x01994AF4
static const float fACTOR_SLIDE_OFF_MOVEMENT_OVERRIDE_SPEED = 0.025f;
// data: 0x01994AF8
static const float fACTOR_SLIDE_OFF_JUMP_SPEED_LIMIT = 10.0f;
// data: 0x01A2FC3C
static bool dbg_bDrawEdges = true;
// data: 0x01A2FC3D
static bool dbg_bPhysicsCullDebugRender = true;
// data: 0x01A2FC40
static float dbg_fActorVehicle_MaxSquareExtent = 2.0f;
// data: 0x01A2FC44
static float dbg_fActorVehicle_AngularVelModifier = 0.8f;
// data: 0x01A2FC48
static float dbg_fActorVehicle_CoMDistanceShift = 0.75f;
// data: 0x01A2FC4C
static float dbg_fActorVehicle_GroundingSpeed = 0.005f;
// data: 0x01A2FC50
static float dbg_fActorVehicle_GroundTestDistanceModifier = 0.026f;
// data: 0x01A2FC54
static float dbg_fActorVehicle_GroundTestDistanceDelta = 0.001f;
// data: 0x01A2FC58
static float dbg_fActorVehicle_GroundAlignmentDeadZone = 0.0005f;
// data: 0x01A2FC5C
static float dbg_fActorVehicle_UpDistance = 0.01f;
// data: 0x01A2FC60
static float dbg_fActorVehicle_DownDistance = 0.025f;
// data: 0x01A2FC64
static float dbg_fActorVehicle_AngleTestX = 0.005f;
// data: 0x01A2FC68
static float dbg_fActorVehicle_AngleTestZ = 0.005f;
// data: 0x01A2FC6C
static float dbg_fActorVehicle_CoMDistanceShiftZ = 0.5f;
// data: 0x01A2FC70
static float dbg_fActorVehicle_SelfRightingDeltaAng = 0.006f;
// data: 0x01A2FC74
static float dbg_fActorVehicle_SelfRightingCosine = 0.5f;
// data: 0x01A2FC78
static float dbg_fActorVehicle_SelfRightingSine = 0.866f;
// data: 0x01A2FC7C
static float dbg_fPhysicsMaxDebugRenderDist = 50.0f;
// data: 0x01BD17E8
static bool dbg_bOnlyUseLinearProjection = false;
// data: 0x01BD17EC
static float dbg_fActorVehicle_CoMDistanceShiftY = 0.0f;

// match: 0x0112DA40
static void Render4VectorLine(const Asura_AVector3 &xV0, const Asura_AVector3 &xV1, unsigned int uColour) {
    Asura_Primitive_Render::DrawLineWorld(xV0, xV1, uColour);
}
// match: 0x0112DAA0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
static void RenderEllipsoid(const Asura_AVector3 &xPosition, float fRadiusX, float fRadiusY, const unsigned int uARGB, const Asura_AMatrix3x3 *pxOrientation) {
    const int iNumSegments = 8;
    const int iNumSlices = 4;
    Asura_AVector3 *pxVertices = new Asura_AVector3[(iNumSlices + 1) * iNumSegments];
    Asura_AVector3 *pxVertex = pxVertices;


    for (int iSlice = 0; iSlice <= iNumSlices; ++iSlice) {

        const float xSliceAngle = static_cast<float>(iSlice) * Asura_Maths::Deg180 / static_cast<float>(iNumSlices);
        const float fSliceRadius = Asura_Maths::Sine(xSliceAngle) * fRadiusX;
        const float fY = Asura_Maths::Cosine(xSliceAngle) * fRadiusY;


        for (int iSegment = 0; iSegment < iNumSegments; ++iSegment) {

            const float xAngle = static_cast<float>(iSegment) * Asura_Maths::Deg360 / static_cast<float>(iNumSegments);
            const float fX = Asura_Maths::Sine(xAngle) * fSliceRadius;
            const float fZ = Asura_Maths::Cosine(xAngle) * fSliceRadius;

            *pxVertex = Asura_AVector3(fX, fY, fZ);

            if (pxOrientation) {

                *pxVertex = *pxVertex * *pxOrientation;
            }

            *pxVertex += xPosition;


            ++pxVertex;
        }
    }


    for (int iSlice = 1; iSlice < iNumSlices; ++iSlice) {


        for (int iSegment = 0; iSegment < iNumSegments; ++iSegment) {

            const int iStartVertex = iSlice * iNumSegments + iSegment;
            const int iEndVertex = iSlice * iNumSegments + (iSegment + 1) % iNumSegments;


            Render4VectorLine(pxVertices[iStartVertex], pxVertices[iEndVertex], uARGB);
        }
    }


    for (int iSegment = 0; iSegment < iNumSegments; ++iSegment) {


        for (int iSlice = 0; iSlice < iNumSlices; ++iSlice) {

            const int iStartVertex = iSlice * iNumSegments + iSegment;
            const int iEndVertex = (iSlice + 1) * iNumSegments + iSegment;


            Render4VectorLine(pxVertices[iStartVertex], pxVertices[iEndVertex], uARGB);
        }
    }


    delete[] pxVertices;
}


// match: 0x0112DF80
static void RenderContactPoint(const Asura_AVector3 &xCentre, const Asura_AVector3 &xNormal) {
    Asura_AVector3 xOffsetX(0.025f, 0.0f, 0.0f);
    Asura_AVector3 xOffsetY(0.0f, 0.025f, 0.0f);
    Asura_AVector3 xOffsetZ(0.0f, 0.0f, 0.025f);
    {
        Asura_AVector3 xV0 = xCentre;
        Asura_AVector3 xV1 = xCentre;
        xV0 -= xOffsetX;
        xV1 += xOffsetX;
        Render4VectorLine(xV0, xV1, 0xFFFFFF00);
    }
    {
        Asura_AVector3 xV0 = xCentre;
        Asura_AVector3 xV1 = xCentre;
        xV0 -= xOffsetY;
        xV1 += xOffsetY;
        Render4VectorLine(xV0, xV1, 0xFFFFFF00);
    }
    {
        Asura_AVector3 xV0 = xCentre;
        Asura_AVector3 xV1 = xCentre;
        xV0 -= xOffsetZ;
        xV1 += xOffsetZ;
        Render4VectorLine(xV0, xV1, 0xFFFFFF00);
    }

    {
        Asura_AVector3 xV0 = xCentre;
        Asura_AVector3 xV1 = xCentre + xNormal * 0.1f;
        Render4VectorLine(xV0, xV1, 0xFFFFFF00);
    }
}


// data: 0x01BD1818
Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance> Asura_Physics_RigidBodyInstance::s_xInstancePool(8, 0);

// data: 0x01BD1824
Asura_ResizingMempool g_xObjectCollisionReportsPool(16u, sizeof(Asura_Physics_ObjectCollisionReport), __FILE__, __LINE__);
Asura_ResizingMempool g_xEnvironmentCollisionReportsPool(16u, sizeof(Asura_Physics_EnvironmentCollisionReport), __FILE__, __LINE__); // data: 0x01BD1858

// data: 0x01BD17F0
Asura_Physics_RigidBodyInstance *Asura_Physics_RigidBodyInstance::s_pxDynamicList = NULL;
// data: 0x01BD17F4
Asura_Physics_RigidBodyInstance *Asura_Physics_RigidBodyInstance::s_pxExternallyControlledList = NULL;
// data: 0x01BD17F8
Asura_Physics_RigidBodyInstance *Asura_Physics_RigidBodyInstance::s_pxStaticList = NULL;







































































































































































































































































// match: 0x0111D100
void Asura_Physics_RigidBodyInstance::Initialise()
{
    Asura_Physics_RigidBodyInstance::s_pxDynamicList = NULL;
    Asura_Physics_RigidBodyInstance::s_pxExternallyControlledList = NULL;
    Asura_Physics_RigidBodyInstance::s_pxStaticList = NULL;
}
// match: 0x0111D160
void Asura_Physics_RigidBodyInstance::Reset()
{
    ASURA_ASSERT(s_pxDynamicList == 0, "Code bug: list error");
    ASURA_ASSERT(s_pxExternallyControlledList == 0, "Code bug: list error");
    ASURA_ASSERT(s_pxStaticList == 0, "Code bug: list error");
    Asura_Physics_RigidBodyInstance::s_xInstancePool.Reset();
    Asura_Physics_RigidBodyInstance::s_pxDynamicList = NULL;
    Asura_Physics_RigidBodyInstance::s_pxExternallyControlledList = NULL;
    Asura_Physics_RigidBodyInstance::s_pxStaticList = NULL;

    Asura_Physics_RigidBodyInstance::ResetAllCollisionReports();
}



// match: 0x0111D300
void Asura_Physics_RigidBodyInstance::Shutdown()
{
    Asura_Physics_RigidBodyInstance::Reset();
}
// match: 0x0111D350
void Asura_Physics_RigidBodyInstance::ResetAllCollisionReports()
{
    g_xObjectCollisionReportsPool.ForceReset();
    g_xEnvironmentCollisionReportsPool.ForceReset();
}


// match: 0x0111D3B0
void Asura_Physics_RigidBodyInstance::InitialiseInstanceAfterCreation(int iHandle) {
    m_iHandle = iHandle;
    m_uEntityGuid = 999;

    m_fInvMass = 1.0f;

    m_pxObjectCollisionReports = NULL;
    m_pxEnvironmentCollisionReports = NULL;

    m_pxIsland = NULL;
    m_pxRestFrame = NULL;

    m_xBodyState.m_xWorldInvInertiaTensor.Zero();
    m_xInvInertiaTensorDiagonal.Zero();
    m_xBodyState.m_xAngularVelocity.Zero();
    m_xBodyState.m_xLinearVelocity.Zero();

    m_xBodyState.m_xCentreOfMass.Zero();
    m_xBodyState.m_xPreviousCentreOfMass.Zero();


    m_xInstancePosition.Zero();

    m_xBoundingBox.Reset();

    m_xBodyState.m_xOrientation.Identity();

    m_pxObjectVertexPosition = NULL;
    m_pxObjectVertexPrevPosition = NULL;

    m_pxDefinition = NULL;

    m_xEnvironmentCache.Reset();

    m_fTimeMotionless = 0.0f;
    m_bAsleep = true;
    m_bHasAwakePartner = false;
    m_bMotionless = false;

    m_bExternallyControlled = false;

    m_bHasHitSomething = false;
    m_bHasHitAnObject = false;
    m_bIsSupported = false;

    m_bIgnore = false;
    m_iHandleToIgnore = -1;

    m_xForceEffect.Zero();
    m_xJumpVelocity.Zero();
    m_fGravityScale = 1.0f;
    m_xOwnGravityDirection = Asura_AVector3(0.0f, 1.0f, 0.0f);
    m_fElasticity = fDEFAULT_ELASTICITY;
    m_fFriction = fDEFAULT_FRICTION;
    m_fDrag = fDEFAULT_AIR_DRAG;
    m_fAngularDrag = fDEFAULT_ANGULAR_DRAG;


    m_fLastGameTimeScale = 1.0f;
    m_fGameTimeScaledDrag = m_fDrag;
    m_fGameTimeScaledAngularDrag = m_fAngularDrag;


    m_bAxiallyAligned = false;
    m_bStatic = false;
    m_bActor = false;
    m_bActor_MoveAsVehicle = false;
    m_bActor_DontPushActors = false;
    m_bOwnsRestFrame = false;

    m_eCollisionProxy = COLLISION_PROXY_OBB;

    m_bLockYAxisToBeVertical = false;
    m_bSelfRighting = false;
    m_bIgnoreDynamicObjects = false;
    m_bIgnoreExternalControlObjects = false;

    m_bFeelsGravity = true;
    m_bUseOwnGravityDirection = false;
    m_bActor_SuperSlidy = true;
    m_bActor_TreatSteepSlopesAsVertical = false;
    m_bActorsSlideOffMe = false;
    m_bActorsDontPushMe = false;

    m_bReactToEnvironmentCollisions = true;
    m_bReactToObjectCollisions = true;
    m_bActor_SuperSlidyOnFloor = true;

    m_bReportObjectCollisions = false;
    m_bReportEnvironmentCollisions = false;
    m_bReportObjectCollisionFX = false;
    m_bReportEnvironmentCollisionFX = false;
    m_bReportedEnvCollisionFXThisFrame = false;

    m_usPolyFlagsToReturnForActorCollision = 0;
    m_usNotWalkableSurfaceFlags = 0;
    m_bAllSurfacesWalkable = false;

    ClearCollisionReports();

    ASURA_ASSERT(m_xConstraintList.IsEmpty(), "Code bug: constraint list not empty on object creation");

    m_pxRestFrame = NULL;

    m_uCollisionGroupsBelongedTo = 0xFFFFFFFF;
    m_uCollisionGroupsToCollideWith = 0xFFFFFFFF;




}
// match: 0x0111DC10
void Asura_Physics_RigidBodyInstance::SetInvMass(float fInvMass)
{
    ASURA_ASSERTF(fInvMass > 0.0f, "Setting rigid body instance (belonging to entity %d) mass to infinite. There should no longer be any reason to do this.", m_uEntityGuid);
    m_fInvMass = fInvMass;
    CalculateInvInertiaTensorDiagonal();
}
// match: 0x0111DD00
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Physics_RigidBodyInstance::CalculateInvInertiaTensorDiagonal() {
    if (!GetDefinition()) {

        m_xInvInertiaTensorDiagonal.Zero();
        CalculateWorldInvInertiaTensor();
        return;
    }

    const float fInvMass = GetInvMass(true);







































    const float fMIN_EXTENT = 0.05f;

    switch (m_eCollisionProxy) {






    case COLLISION_PROXY_SPHERE:
        {
            const Asura_Physics_RigidBodyInstance &xThis = *this;
            Asura_Physics_SphereGroup xSphereStack(xThis);
            const float fSphereRadius = Asura_Maths::Max<float>(xSphereStack.GetSphereRadius(), fMIN_EXTENT);
            const float fSphereRadiusSquared = fSphereRadius * fSphereRadius;

            const float fInvInertia = 2.5f * fInvMass / fSphereRadiusSquared;

            m_xInvInertiaTensorDiagonal = Asura_AVector3(fInvInertia, fInvInertia, fInvInertia);

            break;
        }

    default:
        {
            const float fMin = fMIN_EXTENT;

            const float fX = Asura_Maths::Max<float>(GetDefinition()->GetOBBHalfExtentsX(), fMin);
            const float fY = Asura_Maths::Max<float>(GetDefinition()->GetOBBHalfExtentsY(), fMin);
            const float fZ = Asura_Maths::Max<float>(GetDefinition()->GetOBBHalfExtentsZ(), fMin);

            const float fXSquared = fX * fX;
            const float fYSquared = fY * fY;
            const float fZSquared = fZ * fZ;



            float fMassConst = 3.0f * fInvMass;

            float fInvIX = fMassConst / (fYSquared + fZSquared);
            float fInvIY = fMassConst / (fXSquared + fZSquared);
            float fInvIZ = fMassConst / (fXSquared + fYSquared);

            m_xInvInertiaTensorDiagonal = Asura_AVector3(fInvIX, fInvIY, fInvIZ);
        }
    }




    CalculateWorldInvInertiaTensor();
}
// match: 0x0111E130
void Asura_Physics_RigidBodyInstance::CalculateWorldInvInertiaTensor()
{


    if ((IsActor() && !GetActorMoveAsVehicle()) || IsExternallyControlled() || IsStatic()) {

        m_xBodyState.m_xWorldInvInertiaTensor.Zero();

    } else {



        Asura_AMatrix3x3 xM(m_xInvInertiaTensorDiagonal.GetX(), 0.0f, 0.0f, 0.0f, m_xInvInertiaTensorDiagonal.GetY(), 0.0f, 0.0f, 0.0f, m_xInvInertiaTensorDiagonal.GetZ());

        Asura_AMatrix3x3 xO = m_xBodyState.m_xOrientation;
        xO.Transpose();

        m_xBodyState.m_xWorldInvInertiaTensor = xO * xM * m_xBodyState.m_xOrientation;
    }
}

// match: 0x0111E300
void Asura_Physics_RigidBodyInstance::UpdateGameTimeScaledDrag()
{
    static const float fEpsilon = 0.00001f;

    const float fGameTimeScale = Asura_Physics_System::GetGameTimeScale();

    if (Asura_Maths::Abs(fGameTimeScale - m_fLastGameTimeScale) > fEpsilon) {

        CalculateGameTimeScaledLinearDrag(fGameTimeScale);
        CalculateGameTimeScaledAngularDrag(fGameTimeScale);

        m_fLastGameTimeScale = fGameTimeScale;
    }
}

// match: 0x0111E420
void Asura_Physics_RigidBodyInstance::CalculateGameTimeScaledLinearDrag(float fGameTimeScale)
{
    m_fGameTimeScaledDrag = Asura_Maths::Power(GetDrag(), fGameTimeScale);
}
// match: 0x0111E500
void Asura_Physics_RigidBodyInstance::CalculateGameTimeScaledAngularDrag(float fGameTimeScale)
{
    m_fGameTimeScaledAngularDrag = Asura_Maths::Power(GetAngularDrag(), fGameTimeScale);
}


// match: 0x0111E580
const Asura_AMatrix3x3 &Asura_Physics_RigidBodyInstance::GetInvInertiaTensorDiagonal() const
{
    return m_xBodyState.m_xWorldInvInertiaTensor;
} // pdbx: the closing brace's line entry is line 794
// match: 0x0111E5C0
void Asura_Physics_RigidBodyInstance::GetRestFrameDisplacement(Asura_Vector_3 &xDisplacement) const
{
    if (m_pxRestFrame != NULL) {
        m_pxRestFrame->GetDisplacement(xDisplacement);
        return;
    }
    xDisplacement = Asura_Maths::ZeroVector3;
} // pdbx: the closing brace's line entry is line 806



// match: 0x0111E640
int Asura_Physics_RigidBodyInstance::CreateDynamicInstance()
{
    int iHandle = Asura_Physics_RigidBodyInstance::s_xInstancePool.Allocate();

    if (iHandle == -1) {

        return iHandle;
    }

    Asura_Physics_RigidBodyInstance *pxInstance = Asura_Physics_RigidBodyInstance::s_xInstancePool.GetPointer(iHandle);

    if (pxInstance == NULL) {

        ASURA_ASSERT(pxInstance, "Out of memory?");
        return -1;
    }

    pxInstance->AddToList(&Asura_Physics_RigidBodyInstance::s_pxDynamicList);

    pxInstance->InitialiseInstanceAfterCreation(iHandle);

    return iHandle;
}
// match: 0x0111E750
int Asura_Physics_RigidBodyInstance::CreateStaticInstance()
{
    int iHandle = Asura_Physics_RigidBodyInstance::s_xInstancePool.Allocate();

    if (iHandle == -1) {

        return iHandle;
    }

    Asura_Physics_RigidBodyInstance *pxInstance = Asura_Physics_RigidBodyInstance::s_xInstancePool.GetPointer(iHandle);

    if (pxInstance == NULL) {

        ASURA_ASSERT(pxInstance, "Out of memory?");
        return -1;
    }

    pxInstance->AddToList(&Asura_Physics_RigidBodyInstance::s_pxStaticList);

    pxInstance->InitialiseInstanceAfterCreation(iHandle);

    pxInstance->m_bStatic = true;


    Asura_Physics_Broadphase_System::NotifyOfChangeToStaticObjects();

    return iHandle;
}
// match: 0x0111E880
int Asura_Physics_RigidBodyInstance::CreateExternallyControlledInstance()
{
    int iHandle = Asura_Physics_RigidBodyInstance::s_xInstancePool.Allocate();

    if (iHandle == -1) {

        return iHandle;
    }

    Asura_Physics_RigidBodyInstance *pxInstance = Asura_Physics_RigidBodyInstance::s_xInstancePool.GetPointer(iHandle);

    if (pxInstance == NULL) {

        ASURA_ASSERT(pxInstance, "Out of memory?");
        return -1;
    }

    pxInstance->AddToList(&Asura_Physics_RigidBodyInstance::s_pxExternallyControlledList);

    pxInstance->InitialiseInstanceAfterCreation(iHandle);

    pxInstance->m_bExternallyControlled = true;

    return iHandle;
}

// match: 0x0111E9A0
int Asura_Physics_RigidBodyInstance::CreateVehicle(const Asura_Bounding_Box &xBB)
{
    ASURA_ASSERT(false, "Code bug: this method is deprecated");
    return -1;
}
// match: 0x0111EA50
void Asura_Physics_RigidBodyInstance::Destroy(const int iHandle)
{
    Asura_Physics_RigidBodyInstance *pxInstance = Asura_Physics_RigidBodyInstance::GetInstancePointer(iHandle);

    if (pxInstance == NULL) return;

    pxInstance->RemoveFromCurrentList();



    if (pxInstance->m_pxRestFrame != NULL) {

        if (pxInstance->HasOwnRestFrame()) {

            Asura_Physics_RestFrame::Destroy(pxInstance->m_pxRestFrame);

        } else {

            pxInstance->UnlinkFromRestFrame();
        }
    }




    Asura_Physics_Pairing::RemovePairingsUsingInstance(pxInstance);

    if (pxInstance->m_pxDefinition != NULL) {



        delete pxInstance->m_pxDefinition;
        pxInstance->m_pxDefinition = NULL;
    }



    delete[] pxInstance->m_pxObjectVertexPosition;
    delete[] pxInstance->m_pxObjectVertexPrevPosition;

    pxInstance->m_pxObjectVertexPosition = NULL;
    pxInstance->m_pxObjectVertexPrevPosition = NULL;


    if (pxInstance->IsStatic()) {


        Asura_Physics_Broadphase_System::NotifyOfChangeToStaticObjects();
    }


    pxInstance->m_xConstraintList.Clear();






    Asura_Physics_RigidBodyInstance::s_xInstancePool.Deallocate(iHandle);

}
// match: 0x0111EC80
void Asura_Physics_RigidBodyInstance::FlushCachedData()
{
    m_xContactClusterList.Reset();
    m_xEnvironmentCache.Flush();


    ClearCollisionReports();
}


// match: 0x0111ED00
void Asura_Physics_RigidBodyInstance::FlushCachedDataForAllInstances()
{
    Asura_TrackingHandlePool_Iterator<Asura_Physics_RigidBodyInstance> xIt = Asura_Physics_RigidBodyInstance::s_xInstancePool.GetIterator();
    xIt.Begin();
    for (; !xIt.End(); xIt.Next()) {
        xIt.GetCurrentPointer()->FlushCachedData();
    }
} // pdbx: the closing brace's line entry is line 974
// match: 0x0111EDD0
Asura_AVector3 Asura_Physics_RigidBodyInstance::GetHalfExtents() const
{
    if (GetDefinition() == NULL) return Asura_AVector3(0.0f, 0.0f, 0.0f);

    return Asura_AVector3(GetDefinition()->GetOBBHalfExtentsX(), GetDefinition()->GetOBBHalfExtentsY(), GetDefinition()->GetOBBHalfExtentsZ());
}

// match: 0x0111EEB0
unsigned int Asura_Physics_RigidBodyInstance::GetSupportFeature(Asura_AVector3 *pxSupportPoints, const Asura_AVector3 &xAxis) const {
    switch (GetCollisionProxy()) {

    case COLLISION_PROXY_SPHERE:
        {
            *pxSupportPoints = GetCollisionMeshCentre() - xAxis * GetDefinition()->GetMaximumRadius();
            return 1;
        }

    case COLLISION_PROXY_SPHERESTACK:
        {
            *pxSupportPoints = GetCollisionMeshCentre() - xAxis * GetDefinition()->GetMaximumRadius();

            Asura_AVector3 xCapsuleAxis;
            float fRadius;
            GetDefinition()->GetSphereStackInfo(xCapsuleAxis, fRadius);

            float fHalfHeight = xCapsuleAxis.NormaliseReturningMagnitude();

            xCapsuleAxis = xCapsuleAxis * GetOrientation();

            Asura_AVector3 xOffset = xCapsuleAxis * (fHalfHeight - fRadius);

            *pxSupportPoints = GetCollisionMeshCentre() - xAxis * fRadius;

            if (xOffset * xAxis < 0.0f) {

                *pxSupportPoints += xOffset;

            } else {

                *pxSupportPoints -= xOffset;
            }

            return 1;
        }


    default:
        {
            const float fX = -xAxis * GetOrientation().GetColumn0();
            const float fY = -xAxis * GetOrientation().GetColumn1();
            const float fZ = -xAxis * GetOrientation().GetColumn2();

            Asura_AVector3 xCentre = GetCollisionMeshCentre();

            Asura_AVector3 xXOffset = GetOrientation().GetColumn0() * GetDefinition()->GetOBBHalfExtentsX();
            Asura_AVector3 xYOffset = GetOrientation().GetColumn1() * GetDefinition()->GetOBBHalfExtentsY();
            Asura_AVector3 xZOffset = GetOrientation().GetColumn2() * GetDefinition()->GetOBBHalfExtentsZ();


            const float fFaceDotThreshold = 0.9999f;

            if (Asura_Maths::Abs(fX) > fFaceDotThreshold) {

                Asura_AVector3 xCentreOfFace = xCentre + xXOffset * Asura_Maths::Sign(fX);

                pxSupportPoints[0] = xCentreOfFace + xYOffset + xZOffset;
                pxSupportPoints[1] = xCentreOfFace + xYOffset - xZOffset;
                pxSupportPoints[2] = xCentreOfFace - xYOffset - xZOffset;
                pxSupportPoints[3] = xCentreOfFace - xYOffset + xZOffset;

                return 4;

            } else if (Asura_Maths::Abs(fY) > fFaceDotThreshold) {

                Asura_AVector3 xCentreOfFace = xCentre + xYOffset * Asura_Maths::Sign(fY);

                pxSupportPoints[0] = xCentreOfFace + xXOffset + xZOffset;
                pxSupportPoints[1] = xCentreOfFace + xXOffset - xZOffset;
                pxSupportPoints[2] = xCentreOfFace - xXOffset - xZOffset;
                pxSupportPoints[3] = xCentreOfFace - xXOffset + xZOffset;

                return 4;

            } else if (Asura_Maths::Abs(fZ) > fFaceDotThreshold) {

                Asura_AVector3 xCentreOfFace = xCentre + xZOffset * Asura_Maths::Sign(fZ);

                pxSupportPoints[0] = xCentreOfFace + xYOffset + xXOffset;
                pxSupportPoints[1] = xCentreOfFace + xYOffset - xXOffset;
                pxSupportPoints[2] = xCentreOfFace - xYOffset - xXOffset;
                pxSupportPoints[3] = xCentreOfFace - xYOffset + xXOffset;

                return 4;
            }



            const float fEdgeDotThreshold = 0.0026f;

            if (Asura_Maths::Abs(fX) < fEdgeDotThreshold) {

                Asura_AVector3 xCentreOfEdge = xCentre + xYOffset * Asura_Maths::Sign(fY) + xZOffset * Asura_Maths::Sign(fZ);

                pxSupportPoints[0] = xCentreOfEdge + xXOffset;
                pxSupportPoints[1] = xCentreOfEdge - xXOffset;

                return 2;

            } else if (Asura_Maths::Abs(fY) < fEdgeDotThreshold) {

                Asura_AVector3 xCentreOfEdge = xCentre + xXOffset * Asura_Maths::Sign(fX) + xZOffset * Asura_Maths::Sign(fZ);

                pxSupportPoints[0] = xCentreOfEdge + xYOffset;
                pxSupportPoints[1] = xCentreOfEdge - xYOffset;

                return 2;

            } else if (Asura_Maths::Abs(fZ) < fEdgeDotThreshold) {

                Asura_AVector3 xCentreOfEdge = xCentre + xYOffset * Asura_Maths::Sign(fY) + xXOffset * Asura_Maths::Sign(fX);

                pxSupportPoints[0] = xCentreOfEdge + xZOffset;
                pxSupportPoints[1] = xCentreOfEdge - xZOffset;

                return 2;
            }


            *pxSupportPoints = xCentre + xXOffset * Asura_Maths::Sign(fX) + xYOffset * Asura_Maths::Sign(fY) + xZOffset * Asura_Maths::Sign(fZ);

            return 1;
        }
    }
}

// match: 0x0111FEA0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Physics_RigidBodyInstance::InitialiseFromDefinition() {
    if (IsStatic()) {


        Asura_Physics_Broadphase_System::NotifyOfChangeToStaticObjects();
    }


    m_xContactClusterList.Reset();


    m_xBodyState.m_xCentreOfMass = m_xInstancePosition + m_pxDefinition->GetOBBCentreOffset() * m_xBodyState.m_xOrientation;
    m_xBodyState.m_xPreviousCentreOfMass = m_xBodyState.m_xCentreOfMass;


    delete[] m_pxObjectVertexPosition;
    delete[] m_pxObjectVertexPrevPosition;

    const unsigned int uNumberOfObjectVertices = m_pxDefinition->m_pxObjectMesh->GetNumberOfVertices();
    m_pxObjectVertexPosition = new Asura_AVector3[uNumberOfObjectVertices];
    m_pxObjectVertexPrevPosition = new Asura_AVector3[uNumberOfObjectVertices];

    for (unsigned int u = 0; u < uNumberOfObjectVertices; ++u) {

        m_pxObjectVertexPosition[u] = m_pxDefinition->m_pxObjectMesh->GetVertexPosition(u) * m_xBodyState.m_xOrientation;
        m_pxObjectVertexPosition[u] += m_xInstancePosition;
        m_pxObjectVertexPrevPosition[u] = m_pxDefinition->m_pxObjectMesh->GetVertexPosition(u) * m_xBodyState.m_xOrientation;
        m_pxObjectVertexPrevPosition[u] += m_xInstancePosition;
    }

    m_xEnvironmentCache.Flush();

    CalculateInvInertiaTensorDiagonal();

    SetCollisionTestAABB(false);
}


// match: 0x01120350
void Asura_Physics_RigidBodyInstance::GetVelocitiesOfBody(Asura_AVector3 &xLinearVelocity, Asura_AVector3 &xAngularVelocity) const
{
    xLinearVelocity = m_xBodyState.m_xLinearVelocity;
    xAngularVelocity = m_xBodyState.m_xAngularVelocity;
} // pdbx: the closing brace's line entry is line 1156
// match: 0x01120440
Asura_AVector3 Asura_Physics_RigidBodyInstance::CalculateVelocityOfPointOnBody(const Asura_AVector3 &xPoint) const
{
    return Asura_AVector3(m_xBodyState.m_xLinearVelocity + (m_xBodyState.m_xAngularVelocity ^ (xPoint - m_xBodyState.m_xCentreOfMass)));
}
// match: 0x01120510
void Asura_Physics_RigidBodyInstance::SetVelocitiesOfBody(const Asura_AVector3 &xLinearVelocity, const Asura_AVector3 &xAngularVelocity)
{
    m_xBodyState.m_xLinearVelocity = xLinearVelocity;
    m_xBodyState.m_xAngularVelocity = xAngularVelocity;
} // pdbx: the closing brace's line entry is line 1167
// match: 0x01120590
void Asura_Physics_RigidBodyInstance::SetAngularVelocityOfBody(const Asura_AVector3 &xAngularVelocity)
{
    m_xBodyState.m_xAngularVelocity = xAngularVelocity;
} // pdbx: the closing brace's line entry is line 1172
// match: 0x011205F0
void Asura_Physics_RigidBodyInstance::SetLinearVelocityOfBody(const Asura_AVector3 &xLinearVelocity)
{
    m_xBodyState.m_xLinearVelocity = xLinearVelocity;
} // pdbx: the closing brace's line entry is line 1177

// match: 0x01120650
void Asura_Physics_RigidBodyInstance::ZeroMomentum()
{
    m_xBodyState.m_xLinearVelocity.Zero();
    m_xBodyState.m_xAngularVelocity.Zero();
    m_xJumpVelocity.Zero();
} // pdbx: the closing brace's line entry is line 1186

// match: 0x011206D0
void Asura_Physics_RigidBodyInstance::ZeroAngularMomentum()
{
    Asura_AVector3 xZeroVector;
    xZeroVector.Zero();
    SetAngularVelocityOfBody(xZeroVector);
} // pdbx: the closing brace's line entry is line 1193
// match: 0x01120780
void Asura_Physics_RigidBodyInstance::ZeroLinearMomentum()
{
    Asura_AVector3 xZeroVector;
    xZeroVector.Zero();
    SetLinearVelocityOfBody(xZeroVector);
} // pdbx: the closing brace's line entry is line 1200
// match: 0x01120830
float Asura_Physics_RigidBodyInstance::GetGravityScale() const
{
    return m_fGravityScale;
} // pdbx: the closing brace's line entry is line 1205
// match: 0x01120870
void Asura_Physics_RigidBodyInstance::SetGravityScale(float fGravityScale) {
    m_fGravityScale = fGravityScale;
} // pdbx: the closing brace's line entry is line 1209
// match: 0x011208C0
const Asura_AVector3 &Asura_Physics_RigidBodyInstance::GetGravityDirection() const
{
    if (m_bUseOwnGravityDirection) {

        return m_xOwnGravityDirection;

    } else {

        return Asura_Physics_System::GetGravityDirection();
    }
}
// match: 0x01120930
const Asura_AVector3 &Asura_Physics_RigidBodyInstance::GetOwnGravityDirection() const
{
    return m_xOwnGravityDirection;
} // pdbx: the closing brace's line entry is line 1226
// match: 0x01120970
void Asura_Physics_RigidBodyInstance::SetOwnGravityDirection(const Asura_AVector3 &xDirection)
{
    m_xOwnGravityDirection = xDirection;
    m_xOwnGravityDirection.Normalise();
} // pdbx: the closing brace's line entry is line 1233

// match: 0x011209E0
void Asura_Physics_RigidBodyInstance::SetDrag(float fDrag)
{
    m_fDrag = fDrag;









    const float fGameTimeScale = Asura_Physics_System::GetGameTimeScale();
    CalculateGameTimeScaledLinearDrag(fGameTimeScale);
    m_fLastGameTimeScale = fGameTimeScale;


}
// match: 0x01120A70
void Asura_Physics_RigidBodyInstance::SetAngularDrag(float fAngularDrag)
{
    m_fAngularDrag = fAngularDrag;









    const float fGameTimeScale = Asura_Physics_System::GetGameTimeScale();
    CalculateGameTimeScaledAngularDrag(fGameTimeScale);
    m_fLastGameTimeScale = fGameTimeScale;


}
// match: 0x01120B00
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Physics_RigidBodyInstance::MoveBase() {

    const unsigned int uNumberOfObjectVertices = m_pxDefinition->m_pxObjectMesh->GetNumberOfVertices();
    for (unsigned int u = 0; u < uNumberOfObjectVertices; ++u) {

        m_pxObjectVertexPrevPosition[u] = m_pxDefinition->m_pxObjectMesh->GetVertexPosition(u) * m_xBodyState.m_xOrientation + m_xInstancePosition;
    }

    ClearObstructionFlags();

    if (IsExternallyControlled()) { // RULE-EXCEPTION: R17, the target emits this branch with an empty body



    } else {

        MoveWithRestFrame();


        UpdateGameTimeScaledDrag();

        const float fGameTimeScale = Asura_Physics_System::GetGameTimeScale();

        m_xBodyState.m_xLinearVelocity = m_xBodyState.m_xLinearVelocity * GetGameTimeScaledDrag() + GetForceEffect() * fGameTimeScale;
        m_xBodyState.m_xAngularVelocity = m_xBodyState.m_xAngularVelocity * GetGameTimeScaledAngularDrag();








































        Asura_AVector3 xDisplacement = m_xBodyState.m_xLinearVelocity * fGameTimeScale;


        float fDistanceToTravel = xDisplacement.NormaliseReturningMagnitude();

        float fAllowedDistance = fDistanceToTravel;
        {
            const float fSphereRadius = GetDefinition()->GetMinimumRadius();
            const bool bThinObject = fSphereRadius < 0.01f;
            const float fDistThreshold = bThinObject ? 0.0f : fSphereRadius;


            if (m_bReactToEnvironmentCollisions && fDistanceToTravel > fDistThreshold) {

                m_xBoundingBox.Reset();
                m_xBoundingBox.Set(Asura_Vector_3(m_xBodyState.m_xCentreOfMass));
                m_xBoundingBox.Set(Asura_Vector_3(m_xBodyState.m_xCentreOfMass + xDisplacement * fDistanceToTravel));
                m_xBoundingBox.Grow(m_pxDefinition->GetMaximumRadius());


                m_xEnvironmentCache.Update(m_xBoundingBox, 0.1f);

                const Asura_Physics_RigidBodyInstance &xThis = *this;
                Asura_Physics_SphereGroup xSphereGroup(xThis);

                Asura_AVector3 xLastCollisionNormal;
                unsigned int uLastCollisionFaceID;
                bool bHitEdge;

                fAllowedDistance = xSphereGroup.SweptSpheresVsEnvironment(xDisplacement, fDistanceToTravel, m_xEnvironmentCache, xLastCollisionNormal, uLastCollisionFaceID, bHitEdge);


                const float fAllowedOverlap = bThinObject ? 0.0f : 0.01f;
                fAllowedDistance = Asura_Maths::Min<float>(fAllowedDistance + fAllowedOverlap, fDistanceToTravel);

                if (fAllowedDistance < fDistanceToTravel) {

                    m_bHasHitSomething = true;
                }
            }
        }

        m_xBodyState.m_xPreviousCentreOfMass = m_xBodyState.m_xCentreOfMass;
        m_xBodyState.m_xCentreOfMass += xDisplacement * fAllowedDistance;

        Asura_AMatrix3x3 xDelta;
        xDelta.Tilde(m_xBodyState.m_xAngularVelocity * fGameTimeScale);
        xDelta = m_xBodyState.m_xOrientation * xDelta;
        m_xBodyState.m_xOrientation.Add(xDelta);
        m_xBodyState.m_xOrientation.Orthogonalise();

        HandleOrientationConstraints();

        CalculateWorldInvInertiaTensor();
    }

    SetCollisionTestAABB(false);
}
// match: 0x01121310
void Asura_Physics_RigidBodyInstance::Integrate(const Asura_AVector3 &xLinearVelocity, const Asura_AVector3 &xAngularVelocity)
{
    m_xBodyState.m_xCentreOfMass += xLinearVelocity;
    Asura_AMatrix3x3 xDelta;
    xDelta.Tilde(xAngularVelocity);
    xDelta = m_xBodyState.m_xOrientation * xDelta;
    m_xBodyState.m_xOrientation.Add(xDelta);
    m_xBodyState.m_xOrientation.Orthogonalise();
    HandleOrientationConstraints();

    CalculateWorldInvInertiaTensor();
}



// match: 0x01121430
void Asura_Physics_RigidBodyInstance::PreMoveActor() {
    float fActorTimeDelta = Asura_Physics_System::GetActorTimeDelta();
    Asura_AVector3 xDisp = GetForceEffect() * fActorTimeDelta;

    xDisp += m_xJumpVelocity * fActorTimeDelta * Asura_Physics_System::GetTimeSlice();





    const float fGameTimeScale = Asura_Physics_System::GetGameTimeScale();
    xDisp *= fGameTimeScale;


    float fDistanceLeftToTravel = xDisp.Magnitude();




    SetCollisionTestAABB(false);
    m_xBoundingBox.Grow(fDistanceLeftToTravel);
}
// match: 0x01121580
// stop: temp layout: $T wrap (54 slots); the relocation CRC differs too, cause not found
void Asura_Physics_RigidBodyInstance::MoveActor() {
    ClearObstructionFlags();

    if (!GetActorMoveAsVehicle()) {

        m_xBodyState.m_xAngularVelocity.Zero();
        HandleOrientationConstraints();
        CalculateWorldInvInertiaTensor();
    }


    if (!m_bAxiallyAligned && m_eCollisionProxy == COLLISION_PROXY_OBB) {

        const unsigned int uNumberOfObjectVertices = m_pxDefinition->m_pxObjectMesh->GetNumberOfVertices();
        for (unsigned int u = 0; u < uNumberOfObjectVertices; ++u) {

            m_pxObjectVertexPrevPosition[u] = m_pxObjectVertexPosition[u];
        }

        m_xContactClusterList.Reset();
        TestForNewContacts();

        RelaxPositionConstraints();
    }

    float fActorTimeDelta = Asura_Physics_System::GetActorTimeDelta();
    Asura_AVector3 xDisp = GetForceEffect() * fActorTimeDelta;
    xDisp += m_xJumpVelocity * fActorTimeDelta * Asura_Physics_System::GetTimeSlice();


    const unsigned int uNumberOfObjectVertices = m_pxDefinition->m_pxObjectMesh->GetNumberOfVertices();
    for (unsigned int u = 0; u < uNumberOfObjectVertices; ++u) {

        m_pxObjectVertexPrevPosition[u] = m_pxDefinition->m_pxObjectMesh->GetVertexPosition(u) * m_xBodyState.m_xOrientation + m_xInstancePosition;
    }

    m_xBodyState.m_xPreviousCentreOfMass = m_xBodyState.m_xCentreOfMass;

    MoveWithRestFrame();



    m_xBodyState.m_xLinearVelocity = xDisp;
    m_xBodyState.m_xLinearVelocity /= Asura_Physics_System::GetActorTimeDelta();




    const float fGameTimeScale = Asura_Physics_System::GetGameTimeScale();

    const float fAxiallyAlignedMovementThreshold = fAXIALLYALIGNED_MOVEMENT_THRESHOLD * fGameTimeScale;
    const float fPreCollisionMovementThreshold = fPRECOLLISION_MOVEMENT_THRESHOLD * fGameTimeScale;
    const float fPostCollisionMovementThreshold = fPOSTCOLLISION_MOVEMENT_THRESHOLD * fGameTimeScale;


    xDisp *= fGameTimeScale;









    float fDistanceLeftToTravel = xDisp.NormaliseReturningMagnitude();


    if (fDistanceLeftToTravel < fAxiallyAlignedMovementThreshold) return;


    bool bSlidingOffActor = false;
    const bool bFalling = m_xBodyState.m_xLinearVelocity * GetGravityDirection() > 0.003f;

    Asura_Physics_Broadphase_Query xBroadphaseQuery;

    unsigned int uIterations = 0;

    Asura_Bounding_Box xActorAABB;
    {



        float fWorldSpaceExtentX = Asura_Maths::Abs(m_pxDefinition->GetOBBHalfExtentsX() * m_xBodyState.m_xOrientation.GetColumn0().GetX()) + Asura_Maths::Abs(m_pxDefinition->GetOBBHalfExtentsY() * m_xBodyState.m_xOrientation.GetColumn1().GetX()) + Asura_Maths::Abs(m_pxDefinition->GetOBBHalfExtentsZ() * m_xBodyState.m_xOrientation.GetColumn2().GetX());



        float fWorldSpaceExtentY = Asura_Maths::Abs(m_pxDefinition->GetOBBHalfExtentsX() * m_xBodyState.m_xOrientation.GetColumn0().GetY()) + Asura_Maths::Abs(m_pxDefinition->GetOBBHalfExtentsY() * m_xBodyState.m_xOrientation.GetColumn1().GetY()) + Asura_Maths::Abs(m_pxDefinition->GetOBBHalfExtentsZ() * m_xBodyState.m_xOrientation.GetColumn2().GetY());



        float fWorldSpaceExtentZ = Asura_Maths::Abs(m_pxDefinition->GetOBBHalfExtentsX() * m_xBodyState.m_xOrientation.GetColumn0().GetZ()) + Asura_Maths::Abs(m_pxDefinition->GetOBBHalfExtentsY() * m_xBodyState.m_xOrientation.GetColumn1().GetZ()) + Asura_Maths::Abs(m_pxDefinition->GetOBBHalfExtentsZ() * m_xBodyState.m_xOrientation.GetColumn2().GetZ());





        xActorAABB.MinX = -fWorldSpaceExtentX;
        xActorAABB.MaxX = fWorldSpaceExtentX;

        xActorAABB.MinY = -fWorldSpaceExtentY;
        xActorAABB.MaxY = fWorldSpaceExtentY;

        xActorAABB.MinZ = -fWorldSpaceExtentZ;
        xActorAABB.MaxZ = fWorldSpaceExtentZ;
    }

    while (fDistanceLeftToTravel > 0.0f) {




        if (++uIterations > 10) {









            m_xJumpVelocity.Zero();
            m_bIsSupported = true;
            break;
        }

        const unsigned int uMAX_NUMBER_OF_COLLISIONS_TO_RECORD = 8;

        Asura_Physics_CollisionData axCollision[uMAX_NUMBER_OF_COLLISIONS_TO_RECORD];
        unsigned int uNumberOfCollisions = 0;
        Asura_Physics_RigidBodyInstance *pxObstacleHit = NULL;

        float fDistanceAllowed = 0.0f;


        switch (m_eCollisionProxy) {


        case COLLISION_PROXY_OBB:
        default:
            {

                m_xBoundingBox.Reset();

                {

                    m_xBoundingBox = xActorAABB;
                    m_xBoundingBox.Displace(Asura_Vector_3(m_xBodyState.m_xCentreOfMass));

                    Asura_AVector3 xSweep = xDisp * fDistanceLeftToTravel;

                    if (xSweep.GetX() > 0.0f) {

                        m_xBoundingBox.MaxX += xSweep.GetX();

                    } else {

                        m_xBoundingBox.MinX += xSweep.GetX();
                    }

                    if (xSweep.GetY() > 0.0f) {

                        m_xBoundingBox.MaxY += xSweep.GetY();

                    } else {

                        m_xBoundingBox.MinY += xSweep.GetY();
                    }

                    if (xSweep.GetZ() > 0.0f) {

                        m_xBoundingBox.MaxZ += xSweep.GetZ();

                    } else {

                        m_xBoundingBox.MinZ += xSweep.GetZ();
                    }

                }

                m_xEnvironmentCache.Update(m_xBoundingBox, 0.1f);

                float fTimeToImpact = 1.0f;

                if (m_xEnvironmentCache.GetFaceList()) {

                    Asura_AVector3 xCentre = m_xBodyState.m_xCentreOfMass;

                    Asura_AVector3 xVelocity = xDisp * fDistanceLeftToTravel;

                    Asura_OBB xOBB(GetHalfExtents(), xCentre, GetOrientation());

                    for (Asura_Physics_EnvironmentCache_Face *pxFace = m_xEnvironmentCache.GetFaceList(); pxFace; pxFace = pxFace->m_pxNext) {

                        Asura_Physics_Tri xTri(pxFace->m_uFaceID);

                        Asura_AVector3 xNormal;
                        bool bHitEdge;

                        float fHitTime = Asura_Physics_CCD::FindTimeOfIntersection_SweptOBBVsTri(xOBB, xVelocity, xTri, xNormal, pxFace->m_uLastSeparationPlane, bHitEdge, true);

                        if (fHitTime < -0.1f) {




                            m_xJumpVelocity.Zero();
                            m_bIsSupported = true;
                            UnlinkFromRestFrame();
                            m_bHasHitSomething = true;





                            Asura_AVector3 xSeparationAxis;
                            float fPenetration;

                            if (Asura_Physics_CCD::DoesOBBIntersectTri(xOBB, xTri, fPenetration, xSeparationAxis)) {


                                const float fSAFE_PENETRATION_TO_REMOVE = 0.003f;




                                const float fMIN_PENETRATION = 0.001f;

                                if (fPenetration < fSAFE_PENETRATION_TO_REMOVE) {

                                    m_xBodyState.m_xCentreOfMass += xSeparationAxis * Asura_Maths::Max<float>(fMIN_PENETRATION, fPenetration);
                                }
                            }

                            SetCollisionTestAABB(false);
                            m_xBodyState.m_xLinearVelocity = m_xBodyState.m_xCentreOfMass - m_xBodyState.m_xPreviousCentreOfMass;
                            m_xBodyState.m_xLinearVelocity /= Asura_Physics_System::GetActorTimeDelta();

                            return;
                        }

                        const float fTIME_EPSILON = 0.0001f;
                        if (uNumberOfCollisions && Asura_Maths::Abs(fHitTime - fTimeToImpact) < fTIME_EPSILON) {

                            if (uNumberOfCollisions < uMAX_NUMBER_OF_COLLISIONS_TO_RECORD) {

                                axCollision[uNumberOfCollisions].m_bIsEdge = bHitEdge;
                                axCollision[uNumberOfCollisions].m_uPolyFlags = Asura_Physics_Environment::GetFaceFlags(pxFace->m_uFaceID);
                                axCollision[uNumberOfCollisions].m_uPolyID = pxFace->m_uFaceID;
                                axCollision[uNumberOfCollisions].m_xNormal = xNormal;
                                fTimeToImpact = Asura_Maths::Min<float>(fHitTime, fTimeToImpact);

                                ++uNumberOfCollisions;

                            }
                        } else if (fHitTime < fTimeToImpact) {

                            fTimeToImpact = fHitTime;
                            axCollision[0].m_bIsEdge = bHitEdge;
                            axCollision[0].m_uPolyFlags = Asura_Physics_Environment::GetFaceFlags(pxFace->m_uFaceID);
                            axCollision[0].m_uPolyID = pxFace->m_uFaceID;
                            axCollision[0].m_xNormal = xNormal;
                            uNumberOfCollisions = 1;
                        }

                    }
                }

                if (fTimeToImpact < 1.0f) {



                    fDistanceAllowed = Asura_Maths::Max<float>(fTimeToImpact * fDistanceLeftToTravel - fAXIALLYALIGNED_DIST_THRESHOLD, 0.0f);

                } else {

                    fDistanceAllowed = fDistanceLeftToTravel;
                }

                break;
            }
        case COLLISION_PROXY_SPHERE:
        case COLLISION_PROXY_SPHERESTACK:
            {

                m_xBoundingBox.Reset();

                m_xBoundingBox.Set(Asura_Vector_3(m_xBodyState.m_xCentreOfMass));
                m_xBoundingBox.Set(Asura_Vector_3(m_xBodyState.m_xCentreOfMass + xDisp * fDistanceLeftToTravel));
                m_xBoundingBox.Grow(m_pxDefinition->GetMaximumRadius());


                m_xEnvironmentCache.Update(m_xBoundingBox, 0.1f);

                const Asura_Physics_RigidBodyInstance &xThis = *this;
                Asura_Physics_SphereGroup xSphereStack(xThis);

                fDistanceAllowed = xSphereStack.SweptSpheresVsEnvironment(xDisp, fDistanceLeftToTravel, m_xEnvironmentCache, axCollision, uNumberOfCollisions, uMAX_NUMBER_OF_COLLISIONS_TO_RECORD);
            }
        }
        if (fDistanceAllowed > 0.0f) {


            const bool bCollideWithExternals = !m_bIgnoreExternalControlObjects;
            const bool bCollideWithActors = !m_bIgnoreDynamicObjects && GetActorDontPushActors();
            const bool bCollideWithDynamics = bCollideWithActors;

            xBroadphaseQuery.MakeQuery_StandardActorMovement(m_xBoundingBox, bCollideWithExternals, bCollideWithActors, bCollideWithDynamics);

            Asura_AVector3 xRelativeVelocity = xDisp * fDistanceAllowed;

            Asura_OBB xInstanceOBB(GetHalfExtents(), m_xBodyState.m_xCentreOfMass, GetOrientation());

            Asura_Physics_MPR_Body xBody1(this, m_xBodyState.m_xCentreOfMass, m_xBodyState.m_xCentreOfMass + xRelativeVelocity);

            float fTimeToImpact = 1.0f;

            for (const Asura_Physics_Broadphase_Entry *pxEntry = xBroadphaseQuery.GetFirstEntry(); pxEntry; pxEntry = pxEntry->GetNextEntry()) {

                Asura_Physics_RigidBodyInstance *pxObstacle = pxEntry->GetInstance();

                if (!CollisionGroupsAllowCollision(pxObstacle)) continue;

                if (pxObstacle == this || pxObstacle->GetHandle() == GetHandleToIgnore() || pxObstacle->GetHandleToIgnore() == GetHandle()) continue;

                if (pxObstacle->GetIgnoreDynamicObjects()) continue;


                switch (pxObstacle->GetCollisionProxy()) {

                default:
                    {

                        Asura_AVector3 xNormal;








                        bool bIgnoreInitialOverlap = false;


                        bool bIntersect;



                        if (GetCollisionProxy() == COLLISION_PROXY_OBB && pxObstacle->GetCollisionProxy() == COLLISION_PROXY_OBB) {

                            Asura_OBB xObstacleOBB(pxObstacle->GetHalfExtents(), pxObstacle->m_xBodyState.m_xCentreOfMass, pxObstacle->GetOrientation());

                            bIntersect = Asura_Physics_CCD::FindTimeOfIntersection_SweptOBBVsOBB(xInstanceOBB, xObstacleOBB, xRelativeVelocity, fTimeToImpact, xNormal, bIgnoreInitialOverlap);

                        } else {

                            Asura_Physics_MPR_Body xBody2(pxObstacle, pxObstacle->GetCentreOfMass(), pxObstacle->GetCentreOfMass());


                            float fRewindTime;



                            bIntersect = Asura_Physics_CCD::Swept_MPR_Test_BinarySearch(xBody1, xBody2, xNormal, fRewindTime);


                            if (bIntersect) {




                                const float fEpsilon = 0.0f;



                                if (xDisp * xNormal > fEpsilon) {

                                    bIntersect = false;

                                } else {

                                    if (fRewindTime == 1.0f) {


                                        fTimeToImpact = 0.0f;

































                                    } else {

                                        float fTime = 1.0f - fRewindTime;

                                        if (fTime < fTimeToImpact) {

                                            fTimeToImpact = fTime;

                                        } else {

                                            bIntersect = false;
                                        }
                                    }
                                }
                            }
                        }

                        if (bIntersect) {

                            xNormal.Normalise();
                            axCollision[0].m_bIsEdge = false;
                            axCollision[0].m_uPolyFlags = pxObstacle->GetPolyFlagsToReturnForActorCollision();
                            axCollision[0].m_uPolyID = 0xFFFFFFFF;
                            axCollision[0].m_xNormal = xNormal;
                            uNumberOfCollisions = 1;

                            pxObstacleHit = pxObstacle;
                        }
                        break;
                    }
                case COLLISION_PROXY_POLYGONAL:
                    {
                        if (!pxObstacle->GetDefinition()) {

                            break;
                        }

                        const Asura_CollisionMesh *pxMesh = pxObstacle->GetDefinition()->GetCollisionMesh();

                        if (!pxMesh) {

                            ASURA_ASSERTF(false, "Polygonal Proxy object has no collision mesh - associated Guid is %d", pxObstacle->GetAssociatedEntityGuid());
                            break;
                        }

                        Asura_Physics_CollisionMesh_Iterator xTriIterator(pxMesh);
                        Asura_Physics_Tri xTri;
                        for (xTriIterator.AccessFirstTri(); xTriIterator.GetCurrentTri(xTri); xTriIterator.AccessNextTri()) {



                            xTri.Transform(pxObstacle->m_xBodyState.m_xOrientation, pxObstacle->m_xInstancePosition);

                            unsigned int uFirstPlane = 0;
                            Asura_AVector3 xAxisUsed;
                            bool bHitEdge = false;


                            float fHitTime;

                            if (GetCollisionProxy() == COLLISION_PROXY_OBB) {

                                fHitTime = Asura_Physics_CCD::FindTimeOfIntersection_SweptOBBVsTri(xInstanceOBB, xRelativeVelocity, xTri, xAxisUsed, uFirstPlane, bHitEdge, true);

                            } else {

                                Asura_Physics_MPR_Body xBody2(&xTri);
                                float fRewindTime;
                                float fPenetration;

                                bool bIntersect = Asura_Physics_CCD::Swept_MPR_Test(xBody1, xBody2, xAxisUsed, fRewindTime, fPenetration);

                                const float fEpsilon = -0.0001f;























































                                if (bIntersect && xDisp * xAxisUsed < fEpsilon) {

                                    fHitTime = 1.0f - fRewindTime;

                                } else {


                                    fHitTime = 2.0f;
                                }
                            }

                            if (fHitTime < 0.0f) {




                                fTimeToImpact = -1.0f; break;
                            } else {


                                if (fHitTime < fTimeToImpact || (fHitTime == fTimeToImpact && xAxisUsed * xDisp < axCollision[0].m_xNormal * xDisp)) {


                                    fTimeToImpact = fHitTime;

                                    axCollision[0].m_bIsEdge = bHitEdge;
                                    axCollision[0].m_uPolyFlags = pxObstacle->GetPolyFlagsToReturnForActorCollision() | xTriIterator.GetFlagsOfCurrentTri();
                                    axCollision[0].m_uPolyID = 0xFFFFFFFF;
                                    axCollision[0].m_xNormal = xAxisUsed;
                                    uNumberOfCollisions = 1;

                                    pxObstacleHit = pxObstacle;
                                }
                            }

                        }
                    }
                }

            }
            if (fTimeToImpact < 0.0f) {

                fDistanceAllowed = 0.0f;

            } else if (fTimeToImpact < 1.0f) {

                fDistanceAllowed = Asura_Maths::Max<float>(fTimeToImpact * fDistanceAllowed - fAXIALLYALIGNED_DIST_THRESHOLD, 0.0f);

                ASURA_ASSERT(pxObstacleHit, "Code bug: null pointer");

                if (pxObstacleHit) {

                    if (pxObstacleHit->IsAsleep()) pxObstacleHit->WakeUp();
                    AddObjectCollisionReport(pxObstacleHit);
                    pxObstacleHit->AddObjectCollisionReport(this);


                    if (pxObstacleHit->HasOwnRestFrame()) {

                        const float fNormalDotGravity = axCollision[0].m_xNormal * GetGravityDirection();

                        if (!HasOwnRestFrame() && fNormalDotGravity < -fVERTICAL_BOUNDARY) {

                            LinkToRestFrame(pxObstacleHit->m_pxRestFrame);
                        }
                    }
                }
            }
        }


        if (fDistanceAllowed > 0.0f) {

            Asura_AVector3 xAllowedDisplacement = xDisp * fDistanceAllowed;

            m_xBodyState.m_xCentreOfMass += xAllowedDisplacement;


            fDistanceLeftToTravel -= fDistanceAllowed;
        }




        if (fDistanceLeftToTravel < fPreCollisionMovementThreshold) break;


        m_bHasHitSomething = true;


        if (!uNumberOfCollisions) break;

        unsigned int uBestCollision = 0;

        for (unsigned int u = 0; u < uNumberOfCollisions; ++u) {


            if (axCollision[u].m_uPolyID != 0xFFFFFFFF) {


                AddEnvironmentCollisionReport(axCollision[u].m_uPolyID, axCollision[u].m_xNormal, m_xBodyState.m_xCentreOfMass);
                UnlinkFromRestFrame();
            }


            if (!axCollision[u].m_bIsEdge && axCollision[uBestCollision].m_bIsEdge) {

                uBestCollision = u;


            } else if (axCollision[uBestCollision].m_xNormal * xDisp > axCollision[u].m_xNormal * xDisp && axCollision[u].m_bIsEdge == axCollision[uBestCollision].m_bIsEdge) {

                uBestCollision = u;
            }

        }


        Asura_AVector3 xLastCollisionNormal = axCollision[uBestCollision].m_xNormal;

        const Asura_AVector3 &xGravityDirection = GetGravityDirection();
        float fNormalDotGravity = xLastCollisionNormal * xGravityDirection;

        if (pxObstacleHit) {



            if (pxObstacleHit->GetActorsSlideOffMe() && fNormalDotGravity < -fVERTICAL_BOUNDARY) {


                Asura_AVector3 xForceEffectParallelToGravity = xGravityDirection * (xGravityDirection * m_xForceEffect);
                Asura_AVector3 xForceEffectPerpToGravity = m_xForceEffect - xForceEffectParallelToGravity;

                if (xForceEffectPerpToGravity.MagnitudeSquared() >= fACTOR_SLIDE_OFF_MOVEMENT_OVERRIDE_SPEED * fACTOR_SLIDE_OFF_MOVEMENT_OVERRIDE_SPEED) {

                    xDisp = xForceEffectPerpToGravity;
                    xDisp.Normalise();
                    fNormalDotGravity = 0.0f;
                    bSlidingOffActor = true;

                } else {

                    Asura_AVector3 xDirectionToSlideOff = GetCentreOfMass() - pxObstacleHit->GetCentreOfMass();

                    xDirectionToSlideOff = xDirectionToSlideOff - xGravityDirection * (xDirectionToSlideOff * xGravityDirection);



                    if (xDirectionToSlideOff.NormaliseReturningMagnitude() > 0.0f) {

                        xDisp = xDirectionToSlideOff;
                        fNormalDotGravity = 0.0f;
                        bSlidingOffActor = true;
                    }
                }


                if (bSlidingOffActor) {

                    Asura_AVector3 xJumpVelocityParallelToGravity = xGravityDirection * (xGravityDirection * m_xJumpVelocity);
                    Asura_AVector3 xJumpVelocityPerpToGravity = m_xJumpVelocity - xJumpVelocityParallelToGravity;
                    if (xJumpVelocityParallelToGravity.MagnitudeSquared() > fACTOR_SLIDE_OFF_JUMP_SPEED_LIMIT * fACTOR_SLIDE_OFF_JUMP_SPEED_LIMIT) {

                        xJumpVelocityParallelToGravity.Normalise();
                        xJumpVelocityParallelToGravity *= fACTOR_SLIDE_OFF_JUMP_SPEED_LIMIT;
                        m_xJumpVelocity = xJumpVelocityPerpToGravity + xJumpVelocityParallelToGravity;
                    }
                }
            }
        }


        bool bFloorFlagSet = GetAllSurfacesWalkable();



        if (axCollision[uBestCollision].m_bIsEdge) {

            if (m_eCollisionProxy == COLLISION_PROXY_OBB && uNumberOfCollisions == 1) { // RULE-EXCEPTION: R17, the target emits this branch with an empty body





            } else {

                unsigned int uFlags = axCollision[uBestCollision].m_uPolyFlags;


                for (unsigned int u = 0; u < uNumberOfCollisions; ++u) {




                    if (axCollision[u].m_bIsEdge) {

                        uFlags &= axCollision[u].m_uPolyFlags;
                    }
                }
                if (bFloorFlagSet) {

                    bFloorFlagSet = (uFlags & GetNotWalkableSurfaceFlags()) == 0;


                } else {

                    bFloorFlagSet = (uFlags & 16) != 0;
                }
            }

        } else {

            if (bFloorFlagSet) {

                bFloorFlagSet = (axCollision[uBestCollision].m_uPolyFlags & GetNotWalkableSurfaceFlags()) == 0;


            } else {

                bFloorFlagSet = (axCollision[uBestCollision].m_uPolyFlags & 16) != 0;
            }
        }






        const float fAngleThreshold = axCollision[uBestCollision].m_bIsEdge ? -fEDGE_AS_FLOOR_THRESHOLD : -fVERTICAL_BOUNDARY;

        if (bFloorFlagSet || fNormalDotGravity < fAngleThreshold) {

            m_bIsInContactWithFloor = true;
            m_bIsSupported = true;
            m_xJumpVelocity.Zero();
        }





        if (m_bIsInContactWithFloor) {

            Asura_AVector3 xForceEffectParallelToGravity = xGravityDirection * (xGravityDirection * m_xForceEffect);
            Asura_AVector3 xForceEffectPerpToGravity = m_xForceEffect - xForceEffectParallelToGravity;

            if (xForceEffectPerpToGravity.MagnitudeSquared() < 2.0f * fASURA_PHYSICS_ACTOR_MOVEMENT_DEADZONE * fASURA_PHYSICS_ACTOR_MOVEMENT_DEADZONE) {

                break;
            }
        }



        if (bFloorFlagSet && fNormalDotGravity < fVERTICAL_BOUNDARY && fNormalDotGravity > -fVERTICAL_BOUNDARY) {

            Asura_AVector3 xDispParallelToGravity = xGravityDirection * (xGravityDirection * xDisp);
            Asura_AVector3 xDispPerpToGravity = xDisp - xDispParallelToGravity;
            Asura_AVector3 xAdditionalDisp = xGravityDirection * -30.0f;

            xDisp = xDispPerpToGravity + xAdditionalDisp;
            xDisp.Normalise();
        }



        const float fDot = -xDisp * xLastCollisionNormal;


        if (fDot > 0.0f) {



            Asura_AVector3 xDirectionAdjust = xLastCollisionNormal * fDot * 1.01f;


            m_xJumpVelocity -= xLastCollisionNormal * (m_xJumpVelocity * xLastCollisionNormal);

            if (bFalling && !m_bIsSupported) {

                float fFallComponent = m_xJumpVelocity * GetGravityDirection();


                if (fFallComponent >= 0.0f && fFallComponent < 0.001f) {

                    m_bIsSupported = true;
                    m_xJumpVelocity.Zero();
                }
            }

            xDisp += xDirectionAdjust;



            if (GetActorShouldTreatSteepSlopesAsVertical()) {



                const bool bUpwardsSlope = fNormalDotGravity < 0.0f && fNormalDotGravity > -fVERTICAL_BOUNDARY && !bFloorFlagSet;

                if (bUpwardsSlope && xDisp * xGravityDirection < 0.0f) {


                    xDisp -= xDirectionAdjust;



                    xLastCollisionNormal -= xGravityDirection * fNormalDotGravity;
                    const float fMagnitude = xLastCollisionNormal.NormaliseReturningMagnitude();


                    if (fMagnitude > 0.01f) {

                        xDisp -= xLastCollisionNormal * ((xDisp * xLastCollisionNormal) * 1.01f);

                    } else {

                        break;
                    }
                }
            }
        }


        const float fMagnitude = xDisp.NormaliseReturningMagnitude();




        if (fMagnitude < fPostCollisionMovementThreshold) {

            break;
        }

        if (!GetActorIsSuperSlidy() && !(bFloorFlagSet && GetActorSuperSlidyOnFloor())) {

            fDistanceLeftToTravel *= fMagnitude;
        }

    }


    m_xBodyState.m_xLinearVelocity = m_xBodyState.m_xCentreOfMass - m_xBodyState.m_xPreviousCentreOfMass;
    m_xBodyState.m_xLinearVelocity /= Asura_Physics_System::GetActorTimeDelta();



    if (fGameTimeScale != 0.0f) {

        m_xBodyState.m_xLinearVelocity /= fGameTimeScale;
    }



    if (bSlidingOffActor) {

        m_bIsSupported = false;
        m_bIsInContactWithFloor = false;

    } else if (m_bHasHitSomething && bFalling && !m_bIsSupported) {


        float fFallComponent = m_xBodyState.m_xLinearVelocity * GetGravityDirection();
        if (fFallComponent >= 0.0f && fFallComponent < 0.001f) {

            m_bIsSupported = true;
            m_xJumpVelocity.Zero();
        }
    }


    if (GetActorMoveAsVehicle() && Asura_Physics_System::GetUseNewVehicleMethod()) {




        Asura_AVector3 xHalfExtent = GetHalfExtents();


        Asura_AVector3 xCentreOfMassOffset(0.0f, xHalfExtent.GetY() * dbg_fActorVehicle_CoMDistanceShiftY, xHalfExtent.GetZ() * dbg_fActorVehicle_CoMDistanceShiftZ);

        Asura_AVector3 xStartPosition = m_xBodyState.m_xCentreOfMass - GetGravityDirection() * dbg_fActorVehicle_UpDistance;
        Asura_AVector3 xDisplacement = GetGravityDirection() * dbg_fActorVehicle_DownDistance;
        Asura_OBB xOBB(xHalfExtent, Asura_Maths::ZeroAVector3, GetOrientation());


        ASURA_ASSERT(GetCollisionProxy() != COLLISION_PROXY_SPHERE, "Vehicle code called with COLLISION_PROXY_SPHERE. Does nothing!");
        ASURA_ASSERT(GetCollisionProxy() != COLLISION_PROXY_POLYGONAL, "Vehicle code called with COLLISION_PROXY_POLYGONAL. Untested!");

        Asura_Physics_MovementQuery::ASURA_PMQ_COLLISION_PROXY eProxy;
        switch (GetCollisionProxy()) {
        default:
            {
                eProxy = Asura_Physics_MovementQuery::ASURA_PMQCP_OBB;
                break;
            }
        case COLLISION_PROXY_SPHERE: case COLLISION_PROXY_SPHERESTACK:
            {
                eProxy = Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERESTACK;
            }
        }


        Asura_Physics_VehicleQuery xQuery(xStartPosition, xDisplacement, xOBB, eProxy, m_xEnvironmentCache, GetCollisionGroups(), GetCollisionGroupsToCollideWith());

        const float fAngleX = Asura_Physics_System::GetActorTimeDelta() * dbg_fActorVehicle_AngleTestX * fGameTimeScale;
        const float fAngleZ = Asura_Physics_System::GetActorTimeDelta() * dbg_fActorVehicle_AngleTestZ * fGameTimeScale;


        Asura_Physics_VehicleQuery_Results xResults0(xQuery);
        const float fAllowed0 = xResults0.GetDistanceAllowed();
        float fMaxAllowed = fAllowed0;

        if (fMaxAllowed < dbg_fActorVehicle_DownDistance) {



            const float fEpsilonDistance = 0.005f;



            if (m_bReactToEnvironmentCollisions && fMaxAllowed > 0.0f && fMaxAllowed < dbg_fActorVehicle_UpDistance + fEpsilonDistance) {

                RegisterCollision(xResults0.GetLastCollisionNormal());
            }


            Asura_Euler_3 xEulerAngle1(fAngleX, 0.0f, 0.0f);
            Asura_AMatrix3x3 xOrient1 = GetOrientation();
            xQuery.AdjustOrientation(xOrient1, xEulerAngle1, xCentreOfMassOffset);
            Asura_AVector3 xMove1 = xQuery.GetOBB().GetCentre();
            Asura_Physics_VehicleQuery_Results xResults1(xQuery);
            const float fAllowed1 = xResults1.GetDistanceAllowed();


            Asura_Euler_3 xEulerAngle2(-fAngleX, 0.0f, 0.0f);
            Asura_AMatrix3x3 xOrient2 = GetOrientation();
            xQuery.AdjustOrientation(xOrient2, xEulerAngle2, xCentreOfMassOffset);
            Asura_AVector3 xMove2 = xQuery.GetOBB().GetCentre();
            Asura_Physics_VehicleQuery_Results xResults2(xQuery);
            const float fAllowed2 = xResults2.GetDistanceAllowed();

            if (fAllowed1 > fMaxAllowed && fAllowed1 >= fAllowed2) {

                m_xBodyState.m_xOrientation = xOrient1;
                m_xBodyState.m_xCentreOfMass += xMove1;
                fMaxAllowed = fAllowed1;

            } else if (fAllowed2 > fMaxAllowed) {

                m_xBodyState.m_xOrientation = xOrient2;
                m_xBodyState.m_xCentreOfMass += xMove2;
                fMaxAllowed = fAllowed2;
            }


            Asura_Euler_3 xEulerAngle3(0.0f, 0.0f, fAngleZ);
            Asura_AMatrix3x3 xOrient3 = GetOrientation();
            xQuery.AdjustOrientation(xOrient3, xEulerAngle3, Asura_Maths::ZeroAVector3);
            Asura_Physics_VehicleQuery_Results xResults3(xQuery);
            const float fAllowed3 = xResults3.GetDistanceAllowed();


            Asura_Euler_3 xEulerAngle4(0.0f, 0.0f, -fAngleZ);
            Asura_AMatrix3x3 xOrient4 = GetOrientation();
            xQuery.AdjustOrientation(xOrient4, xEulerAngle4, Asura_Maths::ZeroAVector3);
            Asura_Physics_VehicleQuery_Results xResults4(xQuery);
            const float fAllowed4 = xResults4.GetDistanceAllowed();

            if (fAllowed3 > fMaxAllowed && fAllowed3 >= fAllowed4) {

                m_xBodyState.m_xOrientation = xOrient3;

            } else if (fAllowed4 > fMaxAllowed) {

                m_xBodyState.m_xOrientation = xOrient4;
            }
        }


        Asura_AMatrix3x3 xDelta;
        xDelta.Tilde(m_xBodyState.m_xAngularVelocity * fGameTimeScale * fActorTimeDelta);
        xDelta = m_xBodyState.m_xOrientation * xDelta;
        m_xBodyState.m_xOrientation.Add(xDelta);
        m_xBodyState.m_xOrientation.Orthogonalise();
        m_xBodyState.m_xAngularVelocity.Zero();


        SetCollisionTestAABB(false);
        HandleOrientationConstraints();
        CalculateWorldInvInertiaTensor();
    }
    else if (GetActorMoveAsVehicle()) {

        const float fMaxExtent = Asura_Maths::Max<float>(GetDefinition()->GetOBBHalfExtentsX(), GetDefinition()->GetOBBHalfExtentsZ());
        const Asura_AVector3 &xGravityDirection = GetGravityDirection();

        m_xBodyState.m_xLinearVelocity = xGravityDirection * dbg_fActorVehicle_GroundingSpeed;



        m_xBodyState.m_xCentreOfMass += xGravityDirection * dbg_fActorVehicle_GroundTestDistanceModifier * fMaxExtent;

        SetCollisionTestAABB(true);



        for (unsigned int u = 0; u < uNumberOfObjectVertices; ++u) {

            m_pxObjectVertexPosition[u] = m_pxDefinition->m_pxObjectMesh->GetVertexPosition(u) * m_xBodyState.m_xOrientation + m_xInstancePosition;
        }

        TestForNewContacts_ObjectVertices();
        TestForNewContacts_EnvironmentVertices();
        TestForNewContacts_Edges();






        CalculateAllCollisionResponses(false);


        m_xContactClusterList.Reset();



        m_xBodyState.m_xCentreOfMass -= xGravityDirection * (dbg_fActorVehicle_GroundTestDistanceModifier * fMaxExtent + dbg_fActorVehicle_GroundTestDistanceDelta * fGameTimeScale);
        SetCollisionTestAABB(false);


        m_xBodyState.m_xAngularVelocity = m_xBodyState.m_xAngularVelocity - xGravityDirection * (m_xBodyState.m_xAngularVelocity * xGravityDirection);

        Asura_AVector3 xAngDelta = m_xBodyState.m_xAngularVelocity;

        float fAngSpeed = xAngDelta.NormaliseReturningMagnitude();

        fAngSpeed -= dbg_fActorVehicle_GroundAlignmentDeadZone;
        if (fAngSpeed > 0.0f) {

            const float fRotationScale = Asura_Maths::Max<float>(dbg_fActorVehicle_MaxSquareExtent, fMaxExtent * fMaxExtent) * fAngSpeed;

            xAngDelta *= fRotationScale;

            Asura_AMatrix3x3 xDelta;
            xDelta.Tilde(xAngDelta);
            xDelta = m_xBodyState.m_xOrientation * xDelta;
            m_xBodyState.m_xOrientation.Add(xDelta);
            m_xBodyState.m_xOrientation.Orthogonalise();
        }
        m_xBodyState.m_xAngularVelocity *= dbg_fActorVehicle_AngularVelModifier;

        HandleOrientationConstraints();

        CalculateWorldInvInertiaTensor();

    } else {

        SetCollisionTestAABB(false);
    }
}
// match: 0x01125760
void Asura_Physics_RigidBodyInstance::SetOrientation(const Asura_AMatrix3x3 &xNewOrientation, bool bRotateAroundCentreOfMass)
{
    if (IsStatic()) {
        Asura_Physics_Broadphase_System::NotifyOfChangeToStaticObjects();
    } else {
        if (IsExternallyControlled()) {
            WakeUp();
        }
    }
    if (bRotateAroundCentreOfMass) {
        m_xBodyState.m_xOrientation = xNewOrientation;
        CalculateRenderingPosition();
        CalculateWorldInvInertiaTensor();
        if (m_pxDefinition == NULL) {
            return;
        }
    } else {
        CalculateRenderingPosition();
        m_xBodyState.m_xOrientation = xNewOrientation;
        CalculateWorldInvInertiaTensor();
        if (m_pxDefinition == NULL) {
            return;
        }
        Asura_AVector3 xOldOffset = m_xBodyState.m_xPreviousCentreOfMass - m_xBodyState.m_xCentreOfMass;
        m_xBodyState.m_xCentreOfMass = m_xInstancePosition + m_pxDefinition->GetOBBCentreOffset() * m_xBodyState.m_xOrientation;
        m_xBodyState.m_xPreviousCentreOfMass = xOldOffset + m_xBodyState.m_xCentreOfMass;
    }
    SetCollisionTestAABB(false);
} // pdbx: the closing brace's line entry is line 2590














// match: 0x01125960
void Asura_Physics_RigidBodyInstance::SetPosition(const Asura_AVector3 &xNewPosition) {
    if (IsStatic()) {


        Asura_Physics_Broadphase_System::NotifyOfChangeToStaticObjects();
    }


    if (!IsExternallyControlled()) {


        FlushCachedData();


        Asura_Physics_Pairing::RemovePairingsUsingInstance(this);

    } else {



        WakeUp();
    }

    m_xInstancePosition = xNewPosition;


    if (!m_pxDefinition) {

        return;
    }

    m_xBodyState.m_xPreviousCentreOfMass = m_xBodyState.m_xCentreOfMass;
    m_xBodyState.m_xCentreOfMass = m_xInstancePosition + m_pxDefinition->GetOBBCentreOffset() * m_xBodyState.m_xOrientation;


    if (m_eCollisionProxy == COLLISION_PROXY_OBB) {

        const unsigned int uNumberOfObjectVertices = m_pxDefinition->m_pxObjectMesh->GetNumberOfVertices();
        for (unsigned int u = 0; u < uNumberOfObjectVertices; ++u) {

            m_pxObjectVertexPosition[u] = m_pxDefinition->m_pxObjectMesh->GetVertexPosition(u) * m_xBodyState.m_xOrientation + m_xInstancePosition;
        }
    }


    {
        Asura_AVector3 xDisplacement = m_xBodyState.m_xCentreOfMass - m_xBodyState.m_xPreviousCentreOfMass;
        const float fMaxDistSquared = 257.0f * 257.0f;
        const bool bMovingTooFar = xDisplacement.MagnitudeSquared() >= fMaxDistSquared;
        if (bMovingTooFar) {


            const Asura_Entity *pxEntity = Asura_Entity_Server::FindEntity(GetAssociatedEntityGuid(), true);









            ASURA_ASSERTF(false, "Code Bug: Object was just moved across a very large distance via SetPosition(). \nEntity guid is %d.Classification %s\n Old centre of mass = %.02f,%.02f,%.02f\nNew centre of mass = %.02f,%.02f,%.02f", GetAssociatedEntityGuid(), pxEntity ? Asura_Network::GetEntityClassificationDesc(pxEntity->GetClassification()) : "unknown", Asura_Maths::FtoD(m_xBodyState.m_xPreviousCentreOfMass.GetX()), Asura_Maths::FtoD(m_xBodyState.m_xPreviousCentreOfMass.GetY()), Asura_Maths::FtoD(m_xBodyState.m_xPreviousCentreOfMass.GetZ()), Asura_Maths::FtoD(m_xBodyState.m_xCentreOfMass.GetX()), Asura_Maths::FtoD(m_xBodyState.m_xCentreOfMass.GetY()), Asura_Maths::FtoD(m_xBodyState.m_xCentreOfMass.GetZ()));



            m_xBodyState.m_xPreviousCentreOfMass = m_xBodyState.m_xCentreOfMass;
        }
    }


    SetCollisionTestAABB(false);

}


// match: 0x01125E20
void Asura_Physics_RigidBodyInstance::TeleportTo(const Asura_AVector3 &xNewPosition) {
    if (m_xInstancePosition == xNewPosition) {

        return;
    }

    if (IsStatic()) {


        Asura_Physics_Broadphase_System::NotifyOfChangeToStaticObjects();
    }


    if (!IsExternallyControlled()) {


        FlushCachedData();


        Asura_Physics_Pairing::RemovePairingsUsingInstance(this);

    } else {



        WakeUp();
    }

    m_xInstancePosition = xNewPosition;


    if (!m_pxDefinition) {

        return;
    }

    m_xBodyState.m_xCentreOfMass = m_xInstancePosition + m_pxDefinition->GetOBBCentreOffset() * m_xBodyState.m_xOrientation;
    m_xBodyState.m_xPreviousCentreOfMass = m_xBodyState.m_xCentreOfMass;


    if (m_eCollisionProxy == COLLISION_PROXY_OBB) {

        const unsigned int uNumberOfObjectVertices = m_pxDefinition->m_pxObjectMesh->GetNumberOfVertices();
        for (unsigned int u = 0; u < uNumberOfObjectVertices; ++u) {

            m_pxObjectVertexPosition[u] = m_pxDefinition->m_pxObjectMesh->GetVertexPosition(u) * m_xBodyState.m_xOrientation + m_xInstancePosition;
        }
    }


    SetCollisionTestAABB(false);

}


// match: 0x01126050
void Asura_Physics_RigidBodyInstance::WakeUp()
{

    if (IsStatic()) return;

    m_bAsleep = false;
    m_fTimeMotionless = 0.0f;


    for (Asura_Physics_Constraint_ListNode<Asura_Physics_Constraint *> *pxConstraintNode = m_xConstraintList.GetFirstNode();
         pxConstraintNode != NULL;
         pxConstraintNode = pxConstraintNode->GetNext()) {

        pxConstraintNode->GetData()->WakeUp();
    }

}


// match: 0x01126120
bool Asura_Physics_RigidBodyInstance::HasContacts() const
{
    return false;
} // pdbx: the closing brace's line entry is line 2749



// match: 0x01126160
void Asura_Physics_RigidBodyInstance::TestForNewContacts() {



    SetCollisionTestAABB(true);


    switch (m_eCollisionProxy) {






    case COLLISION_PROXY_OBB:
    default:
        {
            if (!GetDefinition()) return;
            unsigned int uNumberOfObjectVertices = m_pxDefinition->m_pxObjectMesh->GetNumberOfVertices();
            for (unsigned int u = 0; u < uNumberOfObjectVertices; ++u) {

                m_pxObjectVertexPosition[u] = m_pxDefinition->m_pxObjectMesh->GetVertexPosition(u) * m_xBodyState.m_xOrientation + m_xInstancePosition;
            }

            TestForNewContacts_ObjectVertices();
            TestForNewContacts_EnvironmentVertices();
            TestForNewContacts_Edges();

            break;
        }
    case COLLISION_PROXY_SPHERE:
    case COLLISION_PROXY_SPHERESTACK:
        {
            if (!GetDefinition()) return;
            TestForNewContacts_SphereStack();
        }
    }


}

// match: 0x011262E0
void Asura_Physics_RigidBodyInstance::TestForNewContacts_OBB() {

    if (m_xEnvironmentCache.GetFaceList()) {

        Asura_AVector3 xCentre = m_xBodyState.m_xCentreOfMass;
        Asura_AVector3 xHalfExtents = GetHalfExtents();

        Asura_OBB xOBB(xHalfExtents, xCentre, GetOrientation());

        for (Asura_Physics_EnvironmentCache_Face *pxFace = m_xEnvironmentCache.GetFaceList(); pxFace; pxFace = pxFace->m_pxNext) {

            Asura_Physics_Tri xTri(pxFace->m_uFaceID);

            Asura_AVector3 xNormal;
            float fPenetration;

            if (Asura_Physics_CCD::DoesOBBIntersectTri(xOBB, xTri, fPenetration, xNormal)) {

                Asura_AVector3 axContactPoints[10];


                unsigned int uNumberOfContactPoints = Asura_Physics_CCD::FindContactPoints_PrimitiveVsTri(axContactPoints, this, xTri, xNormal);

                for (unsigned int u = 0; u < uNumberOfContactPoints; ++u) {


                    Asura_AVector3 xRel = axContactPoints[u] - m_xBodyState.m_xCentreOfMass;

                    ASURA_ASSERT(xRel.Magnitude() < 3.0f, "Code bug: force point far from object");

                    if (xRel.Magnitude() > 3.0f) {

                        uNumberOfContactPoints = Asura_Physics_CCD::FindContactPoints_PrimitiveVsTri(axContactPoints, this, xTri, xNormal);
                    }


                    AddContactPosition(axContactPoints[u], xNormal, fPenetration);
                }

                if (uNumberOfContactPoints) {


                    AddEnvironmentCollisionReport(pxFace->m_uFaceID, xNormal, axContactPoints[0]);
                }
            }


        }
    }
}


// match: 0x01126720
void Asura_Physics_RigidBodyInstance::TestForNewContacts_SphereStack() {
    const Asura_Physics_RigidBodyInstance &xThis = *this;
    Asura_Physics_SphereGroup xSphereStack(xThis);

    const float fSphereRadius = xSphereStack.GetSphereRadius();
    const float fSphereRadiusSquared = fSphereRadius * fSphereRadius;

    const bool bIsSphereStack = xSphereStack.GetNumberOfSpheres() > 1;

    Asura_AVector3 xPrimaryAxis;
    xPrimaryAxis.Zero();
    float fPrimaryAxisLength = 0.0f;

    if (bIsSphereStack) {

        float fX = GetHalfExtents().GetX();
        float fY = GetHalfExtents().GetY();
        float fZ = GetHalfExtents().GetZ();

        if (fX > fY) {

            if (fX > fZ) {


                xPrimaryAxis.SetX(1.0f);
                fPrimaryAxisLength = fX;

            } else {

                xPrimaryAxis.SetZ(1.0f);
                fPrimaryAxisLength = fZ;
            }
        } else {
            if (fY > fZ) {


                xPrimaryAxis.SetY(1.0f);
                fPrimaryAxisLength = fY;

            } else {

                xPrimaryAxis.SetZ(1.0f);
                fPrimaryAxisLength = fZ;
            }
        }
        xPrimaryAxis = xPrimaryAxis * GetOrientation();
    }



    for (Asura_Physics_EnvironmentCache_Face *pxFace = m_xEnvironmentCache.GetFaceList(); pxFace; pxFace = pxFace->m_pxNext) {

        const Asura_AVector3 &xPV0 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 0);
        const Asura_AVector3 &xPV1 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 1);
        const Asura_AVector3 &xPV2 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 2);

        Asura_AVector3 xNormal = (xPV1 - xPV0) ^ (xPV2 - xPV0);
        xNormal.Normalise();


        for (unsigned int v = 0; v < xSphereStack.GetNumberOfSpheres(); ++v) {

            bool bFacingTowards;
            float fHitDistance;

            if (Asura_Physics_System::RayIntersectsTri(xSphereStack.GetSphereCentres()[v], -xNormal, xPV0, xPV1, xPV2, bFacingTowards, fHitDistance)) {

                if (fHitDistance >= 0.0f && bFacingTowards) {

                    const float fPenetration = fSphereRadius - fHitDistance;

                    if (fPenetration > 0.0f) {

                        Asura_AVector3 xCollisionPoint = xSphereStack.GetSphereCentres()[v] - xNormal * fHitDistance;

                        AddEnvironmentCollisionReport(pxFace->m_uFaceID, xNormal, xCollisionPoint);

                        AddContactPosition(xCollisionPoint, xNormal, fPenetration);
                    }
                }
            }

        }


        if (bIsSphereStack) {

            bool bFacingTowards;
            float fHitDistance;

            if (Asura_Physics_System::RayIntersectsTri(m_xBodyState.m_xCentreOfMass, xPrimaryAxis, xPV0, xPV1, xPV2, bFacingTowards, fHitDistance)) {

                if (fHitDistance >= 0.0f && bFacingTowards) {

                    const float fPenetration = fPrimaryAxisLength - fHitDistance;

                    if (fPenetration > 0.0f) {

                        Asura_AVector3 xCollisionPoint = m_xBodyState.m_xCentreOfMass + xPrimaryAxis * fHitDistance;

                        AddEnvironmentCollisionReport(pxFace->m_uFaceID, -xPrimaryAxis, xCollisionPoint);

                        AddContactPosition(xCollisionPoint, -xPrimaryAxis, fPenetration);

                    }
                } else if (fHitDistance < 0.0f && !bFacingTowards) {

                    const float fPenetration = fPrimaryAxisLength + fHitDistance;

                    if (fPenetration > 0.0f) {

                        Asura_AVector3 xCollisionPoint = m_xBodyState.m_xCentreOfMass + xPrimaryAxis * fHitDistance;

                        AddEnvironmentCollisionReport(pxFace->m_uFaceID, xPrimaryAxis, xCollisionPoint);

                        AddContactPosition(xCollisionPoint, xPrimaryAxis, fPenetration);
                    }
                }
            }
        }

    }

    for (Asura_Physics_EnvironmentCache_Edge *pxEdge = m_xEnvironmentCache.GetEdgeList(); pxEdge; pxEdge = pxEdge->m_pxNext) {

        const Asura_AVector3 &xEdgeV0 = Asura_Physics_Environment::GetVertex(pxEdge->m_uEdgeVertex0ID);
        const Asura_AVector3 &xEdgeV1 = Asura_Physics_Environment::GetVertex(pxEdge->m_uEdgeVertex1ID);


        for (unsigned int v = 0; v < xSphereStack.GetNumberOfSpheres(); ++v) {

            Asura_AVector3 xPointOnEdge;
            Asura_AVector3 xSphereCentre = xSphereStack.GetSphereCentres()[v];

            Asura_Maths::GetNearestPointOnLineSegment<Asura_AVector3>(xEdgeV0, xEdgeV1, xSphereCentre, xPointOnEdge);

            Asura_AVector3 xDisplacement = xSphereCentre - xPointOnEdge;

            float fDistanceSquared = xDisplacement.MagnitudeSquared();

            if (fDistanceSquared > 0.0f && fDistanceSquared < fSphereRadiusSquared) {

                const float fDistance = xDisplacement.NormaliseReturningMagnitude();

                const float fPenetration = fSphereRadius - fDistance;

                AddContactPosition(xPointOnEdge, xDisplacement, fPenetration);
            }
        }

    }

}

// match: 0x01127260
void Asura_Physics_RigidBodyInstance::TestForNewContacts_ObjectVertices() {
    const Asura_Physics_EnvironmentCache_Face *pxFace = m_xEnvironmentCache.GetFaceList();

    if (!pxFace) return;

    while (pxFace) {

        float fDistance;
        bool bFacingTowards;


        const Asura_AVector3 &xV0 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 0);
        const Asura_AVector3 &xV1 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 1);
        const Asura_AVector3 &xV2 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 2);

        if (!Asura_Physics_Environment::DoesFaceIntersectAABB(xV0, xV1, xV2, m_xBoundingBox)) {

            pxFace = pxFace->m_pxNext;
            continue;
        }

        Asura_AVector3 xNormal = (xV1 - xV0) ^ (xV2 - xV0);
        xNormal.Normalise();


        for (unsigned int u = 0; u < m_pxDefinition->m_pxObjectMesh->GetNumberOfVertices(); ++u) {

            Asura_AVector3 xVertexNormal = m_pxDefinition->m_pxObjectMesh->GetVertexNormal(u) * m_xBodyState.m_xOrientation;

            if (xVertexNormal * xNormal < -0.1f) {
                {

                    const Asura_AVector3 &xEnd = m_pxObjectVertexPosition[u];

                    Asura_AVector3 xStart = m_pxObjectVertexPrevPosition[u];

                    Asura_AVector3 xDisp = xEnd - xStart;
                    xStart -= xDisp;
                    const float fLength = xDisp.NormaliseReturningMagnitude() * 2.0f;
                    if (fLength != 0.0f) {




                        float fPenetration = -(xEnd - xV0) * xNormal;

                        if (fPenetration >= 0.0f) {


                            bool bIntersect = Asura_Physics_System::RayIntersectsTri(xStart, xDisp, xV0, xV1, xV2, bFacingTowards, fDistance);

                            if (bIntersect && bFacingTowards && fDistance >= 0.0f && fDistance <= fLength) {

                                Asura_AVector3 xContactPoint = xEnd;

                                AddEnvironmentCollisionReport(pxFace->m_uFaceID, xNormal, xContactPoint);
                                AddContactPosition(xContactPoint, xNormal, fPenetration);


                                continue;
                            }
                        }
                    }
                }



                {
                    const Asura_AVector3 &xEnd = m_pxObjectVertexPosition[u];

                    float fPenetration = -(xEnd - xV0) * xNormal;

                    if (fPenetration >= 0.0f) {

                        const Asura_AVector3 &xStart = GetCollisionMeshCentre();

                        Asura_AVector3 xDisp = xEnd - xStart;
                        const float fLength = xDisp.NormaliseReturningMagnitude();
                        if (fLength == 0.0f) {

                            continue;
                        }

                        bool bIntersect = Asura_Physics_System::RayIntersectsTri(xStart, xDisp, xV0, xV1, xV2, bFacingTowards, fDistance);

                        if (bIntersect && bFacingTowards && fDistance >= 0.0f && fDistance <= fLength) {

                            Asura_AVector3 xContactPoint = xEnd;

                            AddEnvironmentCollisionReport(pxFace->m_uFaceID, xNormal, xContactPoint);
                            AddContactPosition(xContactPoint, xNormal, fPenetration);

                            continue;
                        }
                    }
                }
            }

        }

        pxFace = pxFace->m_pxNext;
    }

}

// match: 0x011279C0
void Asura_Physics_RigidBodyInstance::TestForNewContacts_Edges() {


    Asura_AVector3 xObjectCentre = GetCollisionMeshCentre();


    const Asura_Physics_RigidBody_ObjectMesh *pxObjectMesh = m_pxDefinition->m_pxObjectMesh;

    for (unsigned int u = 0; u < pxObjectMesh->GetNumberOfEdges(); ++u) {

        const Asura_Physics_RigidBody_ObjectEdge &xEdge = pxObjectMesh->GetEdge(u);

        const Asura_AVector3 &xEdge0 = m_pxObjectVertexPosition[xEdge.GetFirstVertexIndex()];
        const Asura_AVector3 &xEdge1 = m_pxObjectVertexPosition[xEdge.GetSecondVertexIndex()];

        Asura_Physics_EnvironmentCache_Edge *pxEdge = m_xEnvironmentCache.GetEdgeList();

        while (pxEdge) {

            const Asura_AVector3 &xStart = Asura_Physics_Environment::GetVertex(pxEdge->m_uEdgeVertex0ID);
            const Asura_AVector3 &xEnd = Asura_Physics_Environment::GetVertex(pxEdge->m_uEdgeVertex1ID);

            if (!Asura_Physics_Environment::DoesEdgeIntersectAABB(xStart, xEnd, m_xBoundingBox)) {

                pxEdge = pxEdge->m_pxNext;
                continue;
            }


            Asura_AVector3 xDisp = xEnd - xStart;
            float fLength = xDisp.NormaliseReturningMagnitude();
            ASURA_ASSERT(fLength != 0.0f, "invalid vector passed to Normalise");









            float fDistance;
            bool bFacingTowards;


            bool bIntersect = Asura_Physics_System::RayIntersectsTri(xStart, xDisp, xEdge0, xEdge1, xObjectCentre, bFacingTowards, fDistance);





























            if (bIntersect && fDistance >= 0.0f && fDistance <= fLength) {

                float fAlongObjectEdge;
                float fAlongEnvEdge;
                if (Asura_Physics_System::SmallestVectorBetweenTwoLines(xEdge0, xEdge1, xStart, xEnd, fAlongObjectEdge, fAlongEnvEdge)) {

                    ASURA_ASSERTF(fAlongObjectEdge>=0.0f && fAlongObjectEdge<=1.0f, "object edge: %d", Asura_Maths::FtoD(fAlongObjectEdge));
                    ASURA_ASSERTF(fAlongEnvEdge>=0.0f && fAlongEnvEdge<=1.0f, "env edge: %d", Asura_Maths::FtoD(fAlongEnvEdge));


                    Asura_AVector3 xEnvironmentPoint = xStart + (xEnd - xStart) * fAlongEnvEdge;



                    Asura_AVector3 xContactPoint = xEdge0 + (xEdge1 - xEdge0) * fAlongObjectEdge;

                    Asura_AVector3 xNormal = (xEnd - xStart) ^ (xEdge1 - xEdge0);
                    xNormal.Normalise();

                    Asura_AVector3 xEdgeNormal = xEdge.GetNormal() * m_xBodyState.m_xOrientation;

                    if (xNormal * xEdgeNormal > 0.0f) {

                        xNormal = -xNormal;
                    }

                    const float fPenetration = (xEnvironmentPoint - xContactPoint) * xNormal;


                    if (fPenetration > 0.0f) {

                        AddContactPosition(xContactPoint, xNormal, fPenetration);
                    }
                }
            }




            pxEdge = pxEdge->m_pxNext;

        }

    }

}
// match: 0x011282A0
// stop: 1-byte DIFF in the RTC descriptor: the lifetime-extended temporary is named $S1, the target's $S4
void Asura_Physics_RigidBodyInstance::TestForNewContacts_EnvironmentVertices() {


    Asura_Physics_EnvironmentCache_Vertex *pxVertex = m_xEnvironmentCache.GetVertexList();
    const Asura_Physics_RigidBody_ObjectMesh *pxMesh = m_pxDefinition->m_pxObjectMesh;

    while (pxVertex) {

        const Asura_AVector3 &xVertexPosition = Asura_Physics_Environment::GetVertex(pxVertex->m_uVertexID);

        if (!m_xBoundingBox.Contains(reinterpret_cast<const Asura_Vector_3 &>(xVertexPosition))) { // RULE-EXCEPTION: R4, the target passes the Asura_AVector3 itself, without a converting temporary

            pxVertex = pxVertex->m_pxNext;
            continue;
        }






        bool bPenetration = true;

        float fLeastPenetration = Asura_Maths::LargeFloat;
        unsigned int uLeastPenetratedFace = 0;

        for (unsigned int u = 0; u < pxMesh->GetNumberOfFaces(); ++u) {

            Asura_AVector3 xFaceNormal;
            GetInstanceFaceNormal(xFaceNormal, u);

            const Asura_AVector3 &xPointOnFacePosition = GetPositionOnInstanceFace(u, 0);

            float fPenetration = (xPointOnFacePosition - xVertexPosition) * xFaceNormal;

            if (fPenetration < 0.0f) {


                bPenetration = false;
                break;

            } else {

                if (fPenetration < fLeastPenetration) {

                    fLeastPenetration = fPenetration;
                    uLeastPenetratedFace = u;
                }
            }
        }

        if (bPenetration) {


            Asura_AVector3 xNormal;

            GetInstanceFaceNormal(xNormal, uLeastPenetratedFace);

            Asura_AVector3 xContactPoint = xVertexPosition;
            AddContactPosition(xContactPoint, -xNormal, fLeastPenetration);
        }


        pxVertex = pxVertex->m_pxNext;
    }

}





































































































































































































































































































































































// match: 0x011285F0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Physics_RigidBodyInstance::CalculateCollisionResponses(const Asura_Physics_ContactCluster *pxCluster, bool bInelastic) {
    if (IsActor() && !GetActorMoveAsVehicle()) return;

    Asura_AVector3 xCentreOfMass;

    CalculateCollisionResponseCentreOfMass(xCentreOfMass);

    float fFriction = Asura_Maths::Min<float>(m_fFriction, 1.0f);

    const Asura_AVector3 &xNormal = pxCluster->GetContactNormal();

    const unsigned int uMAX_NUMBER_OF_CONTACTS = 15;
    const unsigned int uNumberOfContacts = Asura_Maths::Min<unsigned int>(pxCluster->GetNumberOfContacts(), uMAX_NUMBER_OF_CONTACTS);

    VelocityContact axContact[uMAX_NUMBER_OF_CONTACTS];

    Asura_AVector3 xCentre;

    xCentre.Zero();
    float fNumVerts = 0.0f;
    float fFrictionNormalImpulse = 0.0f;

    Asura_AMatrix3x3 xInvInertiaTensor = GetInvInertiaTensorDiagonal();

    for (unsigned int u = 0; u < uNumberOfContacts; ++u) {

        VelocityContact &xContact = axContact[u];

        xContact.m_xRel = pxCluster->GetContactPosition(u) - xCentreOfMass;

        {
            Asura_AVector3 xDenom = axContact[u].m_xRel ^ xNormal;

            xDenom = xDenom * xInvInertiaTensor;

            xDenom = xDenom ^ axContact[u].m_xRel;

            xContact.m_fInvNormalDenom = GetInvMass(true) + xDenom * xNormal;

            if (xContact.m_fInvNormalDenom != 0.0f) {

                xContact.m_fInvNormalDenom = 1.0f / xContact.m_fInvNormalDenom;
            }
        }


        Asura_AVector3 xVelocity;

        CalculateVelocityOfRelativePointOnBody(xContact.m_xRel, xVelocity);

        float fNormalVelocity = xVelocity * xNormal;




        if (fNormalVelocity < 0.0f) {

            float fElasticity = bInelastic ? 0.0f : GetElasticity();

            if (fNormalVelocity > -0.01f) fElasticity = 0.0f;


            xContact.m_fRequiredNormalSpeed = -fNormalVelocity * fElasticity;

            fFrictionNormalImpulse += -fNormalVelocity * (1.0f + fElasticity) * xContact.m_fInvNormalDenom;

            xCentre += pxCluster->GetContactPosition(u);
            fNumVerts += 1.0f;

        } else {

            xContact.m_fRequiredNormalSpeed = fNormalVelocity;
        }


    }


    unsigned int uNumberOfIterations = uNumberOfContacts == 1 ? 1 : 10;

    for (unsigned int uIterations = 0; uIterations < uNumberOfIterations; ++uIterations) {

        for (unsigned int u = 0; u < uNumberOfContacts; ++u) {

            VelocityContact &xContact = axContact[u];


            Asura_AVector3 xVelocity;
            CalculateVelocityOfRelativePointOnBody(xContact.m_xRel, xVelocity);

            float fNormalVelocity = xVelocity * xNormal;


            if (xContact.m_fInvNormalDenom > 0.0f) {

                float fNumerator = xContact.m_fRequiredNormalSpeed - fNormalVelocity;

                float fNormalImpulse = fNumerator * xContact.m_fInvNormalDenom;

                Asura_AVector3 xImpulse = xNormal * fNormalImpulse;

                ApplyImpulseAtRelativePosition(xContact.m_xRel, xImpulse);
            }

        }
    }


    if (m_xBodyState.m_xAngularVelocity.Magnitude() < 0.0001f) {

        m_xBodyState.m_xAngularVelocity.Zero();
    }

    if (fNumVerts != 0.0f) {

        xCentre /= fNumVerts;
        fFrictionNormalImpulse /= fNumVerts;

        Asura_AVector3 xVelocity = CalculateVelocityOfPointOnBody(xCentre);
        Asura_AVector3 xRel = xCentre - xCentreOfMass;
        float fNormalVelocity = xVelocity * xNormal;

        Asura_AVector3 xTangent = xVelocity - xNormal * fNormalVelocity;
        float fTangentialSpeed = xTangent.NormaliseReturningMagnitude();

        if (fTangentialSpeed > 0.0001f) {

            Asura_AVector3 xDenom = xRel ^ xTangent;

            xDenom = xDenom * xInvInertiaTensor;

            xDenom = xDenom ^ xRel;

            float fDenominator = GetInvMass(true) + xDenom * xTangent;



            float fFrictionImpulse = fTangentialSpeed / fDenominator;

            fFrictionImpulse = Asura_Maths::Min<float>(fFrictionImpulse, Asura_Maths::Abs(fFrictionNormalImpulse) * GetFriction());

            Asura_AVector3 xImpulse = -xTangent * fFrictionImpulse;

            ApplyImpulseAtRelativePosition(xRel, xImpulse);

            m_xBodyState.m_xAngularVelocity = m_xBodyState.m_xAngularVelocity - xNormal * ((m_xBodyState.m_xAngularVelocity * xNormal) * fFriction * fTWIST_FRICTION_SCALE);
        }
    }


    if (m_xBodyState.m_xAngularVelocity.Magnitude() < 0.0001f) {

        m_xBodyState.m_xAngularVelocity.Zero();
    }
    if (m_xBodyState.m_xLinearVelocity.Magnitude() < 0.0001f) {

        m_xBodyState.m_xLinearVelocity.Zero();
    }



}

// match: 0x01129340
void Asura_Physics_RigidBodyInstance::CalculateAllCollisionResponses(bool bInelastic) {
    if (IsActor() && !GetActorMoveAsVehicle()) return;

    Asura_AVector3 xCentreOfMass;

    CalculateCollisionResponseCentreOfMass(xCentreOfMass);

    const unsigned int uMAX_NUMBER_OF_CONTACTS = 50;

    VelocityContact axContact[uMAX_NUMBER_OF_CONTACTS];
    unsigned int uContactsSoFar = 0;

    for (const Asura_Physics_ContactCluster *pxCluster = m_xContactClusterList.GetFirstCluster(); pxCluster; pxCluster = pxCluster->GetNextCluster()) {

        unsigned int uNumberOfContacts = pxCluster->GetNumberOfContacts();

        const Asura_AVector3 &xNormal = pxCluster->GetContactNormal();

        Asura_AMatrix3x3 xInvInertiaTensor = GetInvInertiaTensorDiagonal();

        for (unsigned int u = 0; u < uNumberOfContacts; ++u) {


            if (u + uContactsSoFar >= uMAX_NUMBER_OF_CONTACTS) {

                uContactsSoFar = uMAX_NUMBER_OF_CONTACTS;
                break;
            }

            VelocityContact &xContact = axContact[u + uContactsSoFar];

            xContact.m_xNormal = xNormal;

            xContact.m_xRel = pxCluster->GetContactPosition(u) - xCentreOfMass;

            {
                Asura_AVector3 xDenom = xContact.m_xRel ^ xNormal;

                xDenom = xDenom * xInvInertiaTensor;

                xDenom = xDenom ^ xContact.m_xRel;

                xContact.m_fInvNormalDenom = GetInvMass(true) + xDenom * xNormal;

                if (xContact.m_fInvNormalDenom != 0.0f) {

                    xContact.m_fInvNormalDenom = 1.0f / xContact.m_fInvNormalDenom;
                }
            }


            Asura_AVector3 xVelocity;

            CalculateVelocityOfRelativePointOnBody(xContact.m_xRel, xVelocity);

            float fNormalVelocity = xVelocity * xNormal;




            if (fNormalVelocity < 0.0f) {

                float fElasticity = bInelastic ? 0.0f : GetElasticity();

                if (fNormalVelocity > -0.01f) fElasticity = 0.0f;


                xContact.m_fRequiredNormalSpeed = -fNormalVelocity * fElasticity;


            } else {

                xContact.m_fRequiredNormalSpeed = fNormalVelocity;
            }

        }

        if (uContactsSoFar >= uMAX_NUMBER_OF_CONTACTS) break;

        uContactsSoFar += pxCluster->GetNumberOfContacts();
    }

    unsigned int uTotalNumberOfContacts = uContactsSoFar;

    unsigned int uNumberOfIterations = uTotalNumberOfContacts == 1 ? 1 : 10;

    for (unsigned int uIterations = 0; uIterations < uNumberOfIterations; ++uIterations) {

        for (unsigned int u = 0; u < uTotalNumberOfContacts; ++u) {

            VelocityContact &xContact = axContact[u];


            Asura_AVector3 xVelocity;
            CalculateVelocityOfRelativePointOnBody(xContact.m_xRel, xVelocity);

            float fNormalVelocity = xVelocity * xContact.m_xNormal;


            if (xContact.m_fInvNormalDenom > 0.0f) {

                float fNumerator = xContact.m_fRequiredNormalSpeed - fNormalVelocity;

                float fNormalImpulse = fNumerator * xContact.m_fInvNormalDenom;

                Asura_AVector3 xImpulse = xContact.m_xNormal * fNormalImpulse;

                ApplyImpulseAtRelativePosition(xContact.m_xRel, xImpulse);
            }

        }

    }

    if (m_xBodyState.m_xAngularVelocity.Magnitude() < 0.0001f) {

        m_xBodyState.m_xAngularVelocity.Zero();
    }
    if (m_xBodyState.m_xLinearVelocity.Magnitude() < 0.0001f) {

        m_xBodyState.m_xLinearVelocity.Zero();
    }
}


// match: 0x01129AF0
void Asura_Physics_RigidBodyInstance::PositionProjection(const Asura_AVector3 &xDisplacement, const Asura_AVector3 axContacts[], unsigned int uNumberOfContacts) {
    bool bUseLinearProjection = IsActor() || dbg_bOnlyUseLinearProjection;

    if (bUseLinearProjection) {

        m_xBodyState.m_xCentreOfMass += xDisplacement;

    } else {

        Asura_AVector3 xPoint;
        xPoint.Zero();

        for (unsigned int u = 0; u < uNumberOfContacts; ++u) {

            xPoint += axContacts[u];
        }
        xPoint /= static_cast<float>(uNumberOfContacts);

        Asura_AVector3 xRel = xPoint - m_xBodyState.m_xCentreOfMass;







        Asura_AVector3 xLinImpulse = xDisplacement * 0.5f;

        Asura_AVector3 xAngImpulse = (xRel ^ (xDisplacement * 0.1f)) * (GetInvInertiaTensorDiagonal() * (1.0f / GetInvMass(true)));

        m_xBodyState.m_xCentreOfMass += xLinImpulse;

        Asura_AMatrix3x3 xDelta;
        xDelta.Tilde(xAngImpulse);
        xDelta = m_xBodyState.m_xOrientation * xDelta;
        m_xBodyState.m_xOrientation.Add(xDelta);
        m_xBodyState.m_xOrientation.Orthogonalise();

        HandleOrientationConstraints();

        CalculateWorldInvInertiaTensor();
    }
}


// match: 0x01129ED0
void Asura_Physics_RigidBodyInstance::RelaxPositionConstraints() {


    for (unsigned int uIterations = 1; uIterations < 10; ++uIterations) {

        bool bNoPenetrations = true;

        float fMaxPenetration = 0.0f;


        for (const Asura_Physics_ContactCluster *pxCluster = m_xContactClusterList.GetFirstCluster(); pxCluster; pxCluster = pxCluster->GetNextCluster()) {

            const Asura_AVector3 &xNormal = pxCluster->GetContactNormal();

            float fPenetration = pxCluster->GetPlanePenetrationConstant() - m_xBodyState.m_xCentreOfMass * xNormal;

            if (fPenetration > 0.0f) {

                Asura_AVector3 xDisplacement = xNormal * (fPenetration + 0.0002f) * 0.5f;

                PositionProjection(xDisplacement, &pxCluster->GetContactPosition(0), pxCluster->GetNumberOfContacts());

                bNoPenetrations = false;
                fMaxPenetration = Asura_Maths::Max<float>(fPenetration, fMaxPenetration);
            }

        }

        if (bNoPenetrations) break;



        if (!IsActor() && fMaxPenetration < 0.05f) break;
    }






















































}
// match: 0x0112A170
void Asura_Physics_RigidBodyInstance::AddContactPosition(const Asura_AVector3 &xPosition, const Asura_AVector3 &xNormal, float fPenetration)
{
    if (m_bReactToEnvironmentCollisions) {

        RegisterCollision(xNormal);

        m_xContactClusterList.AddContactPosition(m_xBodyState.m_xCentreOfMass, xPosition, xNormal, fPenetration);
    }
}


// match: 0x0112A210
void Asura_Physics_RigidBodyInstance::RegisterCollision(const Asura_AVector3 &xNormal)
{
    const float fNormalDotGravity = xNormal * GetGravityDirection();


    if (-fVERTICAL_BOUNDARY > fNormalDotGravity) {

        m_bIsInContactWithFloor = true;
        m_bIsSupported = true;
    }


    m_bHasHitSomething = true;
}
// match: 0x0112A2F0
void Asura_Physics_RigidBodyInstance::ClearObstructionFlags()
{
    if (Asura_Physics_System::IsFirstUpdateThisFrame()) {

        m_bHasHitSomething = false;
        m_bHasHitAnObject = false;
        m_bIsSupported = false;

        m_bWasInContactWithFloor = m_bIsInContactWithFloor;
        m_bIsInContactWithFloor = false;
    }
}
// match: 0x0112A400
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Physics_RigidBodyInstance::HandleOrientationConstraints() {
    if (m_bAxiallyAligned) {

        m_xBodyState.m_xOrientation.Identity();

    } else if (m_bLockYAxisToBeVertical) {


        Asura_AVector3 xDown(0.0f, 1.0f, 0.0f);



        Asura_AVector3 xForwards = m_xBodyState.m_xOrientation.GetColumn2();
        xForwards.SetY(0.0f);
        float fMagnitude = xForwards.NormaliseReturningMagnitude();

        Asura_AVector3 xRight;

        if (fMagnitude > 0.0f) {


            xRight = xDown ^ xForwards;

        } else {

            xRight = m_xBodyState.m_xOrientation.GetColumn0();
            xRight.SetY(0.0f);
            xRight.Normalise();


            xForwards = xRight ^ xDown;
        }



        m_xBodyState.m_xOrientation.SetColumn0(xRight);
        m_xBodyState.m_xOrientation.SetColumn1(xDown);
        m_xBodyState.m_xOrientation.SetColumn2(xForwards);

    } else if (m_bSelfRighting) {

        Asura_AVector3 xUpwards(0.0f, 1.0f, 0.0f);

        Asura_AVector3 xInstanceUp = m_xBodyState.m_xOrientation.GetColumn1();

        Asura_Quat xQuat;

        xQuat.RotationFromAToB(xUpwards, xInstanceUp);

        Asura_AMatrix3x3 xToUpright;

        xQuat.ToMatrix(xToUpright);
        xToUpright.Transpose();


        xQuat.x = Asura_Maths::ClampToRange<float>(xQuat.x, -fSELF_RIGHTING_CONSTRAINT, +fSELF_RIGHTING_CONSTRAINT);
        xQuat.y = Asura_Maths::ClampToRange<float>(xQuat.y, -fSELF_RIGHTING_CONSTRAINT, +fSELF_RIGHTING_CONSTRAINT);
        xQuat.z = Asura_Maths::ClampToRange<float>(xQuat.z, -fSELF_RIGHTING_CONSTRAINT, +fSELF_RIGHTING_CONSTRAINT);
        xQuat.w = Asura_Maths::Sqrt(1.0f - (xQuat.x * xQuat.x + xQuat.y * xQuat.y + xQuat.z * xQuat.z));

        Asura_AMatrix3x3 xToConstraint;
        xQuat.ToMatrix(xToConstraint);

        m_xBodyState.m_xOrientation = m_xBodyState.m_xOrientation * xToUpright * xToConstraint;

    } else if (m_bActor_MoveAsVehicle && Asura_Physics_System::GetUseNewVehicleMethod()) {



        Asura_AVector3 xDownwards = Asura_Physics_System::GetGravityDirection();
        Asura_AVector3 xInstanceDown = m_xBodyState.m_xOrientation.GetColumn1();

        const float fDot = xInstanceDown * xDownwards;
        if (fDot < dbg_fActorVehicle_SelfRightingCosine) {

            Asura_Quat xQuat;
            xQuat.RotationFromAToB(xDownwards, xInstanceDown);

            Asura_AVector3 xAxisSineHalfAngle(xQuat.x, xQuat.y, xQuat.z);
            const float fSineHalfAngle = xAxisSineHalfAngle.NormaliseReturningMagnitude();
            if (fSineHalfAngle != 0.0f) {


                const float fGameTimeScale = Asura_Physics_System::GetGameTimeScale();





                float fDeltaAngle = dbg_fActorVehicle_SelfRightingDeltaAng * fGameTimeScale * Asura_Physics_System::GetActorTimeDelta();



                const float fMaxAngle = (dbg_fActorVehicle_SelfRightingCosine - fDot) / dbg_fActorVehicle_SelfRightingSine;
                fDeltaAngle = Asura_Maths::ClampToRange<float>(fDeltaAngle, 0.0f, fMaxAngle);

                xAxisSineHalfAngle *= fDeltaAngle * 0.5f;


                xQuat.x = xAxisSineHalfAngle.GetX();
                xQuat.y = xAxisSineHalfAngle.GetY();
                xQuat.z = xAxisSineHalfAngle.GetZ();
                xQuat.w = Asura_Maths::Sqrt(1.0f - (xQuat.x * xQuat.x + xQuat.y * xQuat.y + xQuat.z * xQuat.z));

                Asura_AMatrix3x3 xTowardsUpright;
                xQuat.ToMatrix(xTowardsUpright);
                xTowardsUpright.Transpose();

                m_xBodyState.m_xOrientation = m_xBodyState.m_xOrientation * xTowardsUpright;
            }
        }
    }
}


// match: 0x0112AE00
void Asura_Physics_RigidBodyInstance::SetCollisionTestAABB(bool bUpdateEnvCache) {

    m_xBoundingBox.Reset();

    if (!GetDefinition()) return;

    switch (m_eCollisionProxy) {



    case COLLISION_PROXY_SPHERE:
    case COLLISION_PROXY_SPHERESTACK:
        {
            m_xBoundingBox.Set(Asura_Vector_3(m_xBodyState.m_xCentreOfMass));
            m_xBoundingBox.Set(Asura_Vector_3(m_xBodyState.m_xPreviousCentreOfMass));
            m_xBoundingBox.Grow(m_pxDefinition->GetMaximumRadius());

            break;
        }
    default:
        {
            CalculateRenderingPosition();










            {
                float fWorldSpaceExtentX = Asura_Maths::Abs(m_pxDefinition->GetOBBHalfExtentsX() * m_xBodyState.m_xOrientation.GetColumn0().GetX()) + Asura_Maths::Abs(m_pxDefinition->GetOBBHalfExtentsY() * m_xBodyState.m_xOrientation.GetColumn1().GetX()) + Asura_Maths::Abs(m_pxDefinition->GetOBBHalfExtentsZ() * m_xBodyState.m_xOrientation.GetColumn2().GetX());



                float fWorldSpaceExtentY = Asura_Maths::Abs(m_pxDefinition->GetOBBHalfExtentsX() * m_xBodyState.m_xOrientation.GetColumn0().GetY()) + Asura_Maths::Abs(m_pxDefinition->GetOBBHalfExtentsY() * m_xBodyState.m_xOrientation.GetColumn1().GetY()) + Asura_Maths::Abs(m_pxDefinition->GetOBBHalfExtentsZ() * m_xBodyState.m_xOrientation.GetColumn2().GetY());



                float fWorldSpaceExtentZ = Asura_Maths::Abs(m_pxDefinition->GetOBBHalfExtentsX() * m_xBodyState.m_xOrientation.GetColumn0().GetZ()) + Asura_Maths::Abs(m_pxDefinition->GetOBBHalfExtentsY() * m_xBodyState.m_xOrientation.GetColumn1().GetZ()) + Asura_Maths::Abs(m_pxDefinition->GetOBBHalfExtentsZ() * m_xBodyState.m_xOrientation.GetColumn2().GetZ());





                m_xBoundingBox.MinX = Asura_Maths::Min<float>(m_xBodyState.m_xCentreOfMass.GetX(), m_xBodyState.m_xPreviousCentreOfMass.GetX()) - fWorldSpaceExtentX;
                m_xBoundingBox.MaxX = Asura_Maths::Max<float>(m_xBodyState.m_xCentreOfMass.GetX(), m_xBodyState.m_xPreviousCentreOfMass.GetX()) + fWorldSpaceExtentX;

                m_xBoundingBox.MinY = Asura_Maths::Min<float>(m_xBodyState.m_xCentreOfMass.GetY(), m_xBodyState.m_xPreviousCentreOfMass.GetY()) - fWorldSpaceExtentY;
                m_xBoundingBox.MaxY = Asura_Maths::Max<float>(m_xBodyState.m_xCentreOfMass.GetY(), m_xBodyState.m_xPreviousCentreOfMass.GetY()) + fWorldSpaceExtentY;

                m_xBoundingBox.MinZ = Asura_Maths::Min<float>(m_xBodyState.m_xCentreOfMass.GetZ(), m_xBodyState.m_xPreviousCentreOfMass.GetZ()) - fWorldSpaceExtentZ;
                m_xBoundingBox.MaxZ = Asura_Maths::Max<float>(m_xBodyState.m_xCentreOfMass.GetZ(), m_xBodyState.m_xPreviousCentreOfMass.GetZ()) + fWorldSpaceExtentZ;
            }
        }
    }



    if (bUpdateEnvCache) {


        m_xEnvironmentCache.Update(m_xBoundingBox, 0.1f);
    }
}
// match: 0x0112B490
void Asura_Physics_RigidBodyInstance::CalculateRenderingPosition() const
{
    if (m_pxDefinition == NULL) return;

    m_xInstancePosition = m_xBodyState.m_xCentreOfMass - m_pxDefinition->GetOBBCentreOffset() * m_xBodyState.m_xOrientation;
}
// match: 0x0112B550
bool Asura_Physics_RigidBodyInstance::IsWideAwake() const
{

    if (IsStatic()) return false;

    if (m_pxRestFrame != NULL) return true;

    return m_bHasAwakePartner || fMOTIONLESS_TIME_THRESHOLD > m_fTimeMotionless;
}

// match: 0x0112B620
void Asura_Physics_RigidBodyInstance::CheckSleepStatus() {
    if (!IsAsleep()) {



        const float fGameTimeScale = Asura_Physics_System::GetGameTimeScale();
        const float fScaledMotionlessSpeedThreshold = fMOTIONLESS_SPEED_THRESHOLD * fGameTimeScale;
        Asura_AVector3 xDisplacement = m_xBodyState.m_xCentreOfMass - m_xBodyState.m_xPreviousCentreOfMass;


        if (xDisplacement.MagnitudeSquared() < fScaledMotionlessSpeedThreshold * fScaledMotionlessSpeedThreshold && m_xBodyState.m_xAngularVelocity.MagnitudeSquared() < fMOTIONLESS_ANGULAR_SPEED_THRESHOLD * fMOTIONLESS_ANGULAR_SPEED_THRESHOLD) {

            m_fTimeMotionless += Asura_Physics_System::GetTimeSlice() * fGameTimeScale;
            m_bMotionless = true;

        } else {

            m_fTimeMotionless = 0.0f;
            m_bMotionless = false;
        }

















        if (!IsWideAwake()) {


            ZeroMomentum();


            FlushCachedData();

            m_bAsleep = true;
        }


        if (!m_bAsleep && !m_xConstraintList.IsEmpty()) {

            for (Asura_Physics_Constraint_ListNode<Asura_Physics_Constraint *> *pxConstraintNode = m_xConstraintList.GetFirstNode();

            pxConstraintNode; pxConstraintNode = pxConstraintNode->GetNext()) {

                pxConstraintNode->GetData()->WakeUp();
            }
        }
    }

}

// match: 0x0112B870
const Asura_AVector3 Asura_Physics_RigidBodyInstance::GetPositionOnInstanceFace(unsigned int uFace, unsigned int uVertex)
{
    return m_pxObjectVertexPosition[m_pxDefinition->m_pxObjectMesh->GetVertexIndexOnFace(uFace, uVertex)];
}
// match: 0x0112B960
void Asura_Physics_RigidBodyInstance::GetInstanceFaceNormal(Asura_AVector3 &xNormal, const unsigned int uFace) {
    xNormal = m_pxDefinition->m_pxObjectMesh->GetFaceNormal(uFace) * m_xBodyState.m_xOrientation;
} // pdbx: the closing brace's line entry is line 4398

// match: 0x0112BA40
void Asura_Physics_RigidBodyInstance::GetExtentsAlongAxis(const Asura_AVector3 &xAxis, float &fMin, float &fMax) const {



    const float fHalfExtent = Asura_Maths::Abs(xAxis * GetOrientation().GetColumn0()) * GetDefinition()->GetOBBHalfExtentsX() + Asura_Maths::Abs(xAxis * GetOrientation().GetColumn1()) * GetDefinition()->GetOBBHalfExtentsY() + Asura_Maths::Abs(xAxis * GetOrientation().GetColumn2()) * GetDefinition()->GetOBBHalfExtentsZ();

    const float fProjectedCentre = GetCollisionMeshCentre() * xAxis;

    fMin = fProjectedCentre - fHalfExtent;
    fMax = fProjectedCentre + fHalfExtent;
}
// match: 0x0112BC00
void Asura_Physics_RigidBodyInstance::GetCentreAndHalfExtentAlongAxis(const Asura_AVector3 &xAxis, float &fCentre, float &fHalfExtent) const
{



    fHalfExtent = Asura_Maths::Abs(xAxis * GetOrientation().GetColumn0()) * GetDefinition()->GetOBBHalfExtentsX() + Asura_Maths::Abs(xAxis * GetOrientation().GetColumn1()) * GetDefinition()->GetOBBHalfExtentsY() + Asura_Maths::Abs(xAxis * GetOrientation().GetColumn2()) * GetDefinition()->GetOBBHalfExtentsZ();

    fCentre = GetCollisionMeshCentre() * xAxis;
}
// match: 0x0112BDA0
void Asura_Physics_RigidBodyInstance::SetIgnore(bool bIgnore)
{
    m_bIgnore = bIgnore;




    if (bIgnore) {

        FlushCachedData();
    }



    if (IsStatic()) {

        Asura_Physics_Broadphase_System::NotifyOfChangeToStaticObjects();
    }
}
// match: 0x0112BE40
void Asura_Physics_RigidBodyInstance::SetUseAsRestFrame(bool bUseAsRestFrame) {
    if (bUseAsRestFrame) {

        if (m_bOwnsRestFrame) { // RULE-EXCEPTION: R17, the target jumps from this empty block past its else




        } else {


            UnlinkFromRestFrame();


            CreateOwnRestFrame();
        }

    } else {

        if (m_bOwnsRestFrame) {

            DestroyOwnRestFrame();
        }
    }
}
// match: 0x0112BEE0
void Asura_Physics_RigidBodyInstance::LinkToRestFrame(Asura_Physics_RestFrame *pxRestFrame) {
    if (m_pxRestFrame == pxRestFrame) {
        return;
    }
    UnlinkFromRestFrame();
    pxRestFrame->Link();
    m_pxRestFrame = pxRestFrame;
} // pdbx: the closing brace's line entry is line 4476
// match: 0x0112BF60
void Asura_Physics_RigidBodyInstance::UnlinkFromRestFrame()
{
    if (m_pxRestFrame != NULL) {
        if (!HasOwnRestFrame()) {
            m_pxRestFrame->Unlink();
            m_pxRestFrame = NULL;
        }
    }
} // pdbx: the closing brace's line entry is line 4485
// match: 0x0112BFF0
void Asura_Physics_RigidBodyInstance::MoveWithRestFrame() {
    if (m_pxRestFrame == NULL || HasOwnRestFrame()) {

        return;
    }

    if (Asura_Physics_System::IsFirstUpdateThisFrame()) {

        m_pxRestFrame->TransformPosition(m_xBodyState.m_xCentreOfMass);
        m_pxRestFrame->TransformOrientation(m_xBodyState.m_xOrientation);
    }

    UnlinkFromRestFrame();
}
// match: 0x0112C0B0
void Asura_Physics_RigidBodyInstance::CreateOwnRestFrame()
{
    m_pxRestFrame = Asura_Physics_RestFrame::Create(this);
    m_uAllBitFlags = m_uAllBitFlags | 1024;
} // pdbx: the closing brace's line entry is line 4507
// match: 0x0112C130
void Asura_Physics_RigidBodyInstance::DestroyOwnRestFrame()
{
    Asura_Physics_RestFrame::Destroy(m_pxRestFrame);
    m_pxRestFrame = NULL;
    m_uAllBitFlags = m_uAllBitFlags & 0xFFFFFBFF;
} // pdbx: the closing brace's line entry is line 4514
// match: 0x0112C1C0
bool Asura_Physics_RigidBodyInstance::HasRestFrameFrom(const Asura_Physics_RigidBodyInstance *pxOtherInstance) const
{
    ASURA_ASSERT(pxOtherInstance, "Asura_Physics_RigidBodyInstance::HasRestFrameFrom - other instance is null");
    if (pxOtherInstance == this && m_bOwnsRestFrame) {

        return true;
    }
    if (!m_bOwnsRestFrame && m_pxRestFrame != NULL && pxOtherInstance != NULL) {

        if (pxOtherInstance->m_bOwnsRestFrame && pxOtherInstance->m_pxRestFrame == m_pxRestFrame) {

            return true;
        }
    }
    return false;
}
// match: 0x0112C2F0
Asura_Physics_RestFrame *Asura_Physics_RigidBodyInstance::GetOwnedRestFrame() const
{
    return m_bOwnsRestFrame ? m_pxRestFrame : NULL;
}
// match: 0x0112C370
bool Asura_Physics_RigidBodyInstance::HasMatchingRestFrame(const Asura_Physics_RestFrame *pxRestFrame) const
{
    ASURA_ASSERT(pxRestFrame, "Asura_Physics_RigidBodyInstance::HasMatchingRestFrame - rest frame is null");

    return pxRestFrame != NULL && pxRestFrame == m_pxRestFrame;
}


// match: 0x0112C450
void Asura_Physics_RigidBodyInstance::ClearCollisionReports()
{
    m_pxObjectCollisionReports = NULL;
    m_pxEnvironmentCollisionReports = NULL;
    m_uAllBitFlags = m_uAllBitFlags & 0xFFF7FFFF;
} // pdbx: the closing brace's line entry is line 4554


// match: 0x0112C4D0
void Asura_Physics_RigidBodyInstance::AddObjectCollisionReport(const Asura_Physics_RigidBodyInstance *xCollidee)
{

    m_bHasHitSomething = true;
    m_bHasHitAnObject = true;

    if (!GetReportObjectCollisions()) return;




    {
        const Asura_Physics_ObjectCollisionReport *pxReport = m_pxObjectCollisionReports;

        while (pxReport != NULL) {


            if (pxReport->GetPhysicsHandle() == xCollidee->GetHandle()) return;

            pxReport = pxReport->GetNextReport();
        }
    }



    Asura_Physics_ObjectCollisionReport *pxReport = static_cast<Asura_Physics_ObjectCollisionReport *>(g_xObjectCollisionReportsPool.Allocate());

    if (pxReport == NULL) {

        ASURA_ASSERT(pxReport, "Code bug: out of memory?");
        return;
    }



    pxReport->m_uEntityGuid = xCollidee->GetAssociatedEntityGuid();
    pxReport->m_iPhysicsHandle = xCollidee->GetHandle();

    pxReport->m_pxNextReport = m_pxObjectCollisionReports;
    m_pxObjectCollisionReports = pxReport;
}
// match: 0x0112C6F0
void Asura_Physics_RigidBodyInstance::AddEnvironmentCollisionReport(unsigned int uFaceID, const Asura_AVector3 &xNormal, const Asura_AVector3 &xPosition)
{

    m_bHasHitSomething = true;


    if (GetReportEnvironmentCollisionFX() && !m_bReportedEnvCollisionFXThisFrame) {

        m_bReportedEnvCollisionFXThisFrame = true;


        Asura_AVector3 xVel = m_xBodyState.m_xCentreOfMass - m_xBodyState.m_xPreviousCentreOfMass;
        xVel /= Asura_Physics_System::GetTimeSlice();
        if (IsActor()) {

            xVel /= Asura_Physics_System::GetActorTimeDelta();
        }

        Asura_Physics_CollisionFX_Report_System::AddReport(xPosition, xVel, xNormal, GetAssociatedEntityGuid(), GetHandle(), uFaceID);
    }


    if (!GetReportEnvironmentCollisions()) return;




    {
        const Asura_Physics_EnvironmentCollisionReport *pxReport = m_pxEnvironmentCollisionReports;

        while (pxReport != NULL) {


            if (pxReport->GetFaceID() == uFaceID) return;

            pxReport = pxReport->GetNextReport();
        }
    }



    Asura_Physics_EnvironmentCollisionReport *pxReport = static_cast<Asura_Physics_EnvironmentCollisionReport *>(g_xEnvironmentCollisionReportsPool.Allocate());

    if (pxReport == NULL) {

        ASURA_ASSERT(pxReport, "Code bug: out of memory?");
        return;
    }


    pxReport->m_uFaceID = uFaceID;
    pxReport->m_xNormal = xNormal;


    pxReport->m_pxNextReport = m_pxEnvironmentCollisionReports;
    m_pxEnvironmentCollisionReports = pxReport;
}
// match: 0x0112CA00
void Asura_Physics_RigidBodyInstance::AddConstraint(Asura_Physics_Constraint *const pxConstraint)
{
    m_xConstraintList.PushFront(pxConstraint);
} // pdbx: the closing brace's line entry is line 4659
// match: 0x0112CA60
void Asura_Physics_RigidBodyInstance::RemoveConstraint(const Asura_Physics_Constraint *const pxConstraint)
{
    for (Asura_Physics_Constraint_ListNode<Asura_Physics_Constraint *> *pxItr = m_xConstraintList.GetFirstNode(); pxItr != NULL; pxItr = pxItr->GetNext()) {

        if (pxItr->GetData() == pxConstraint) {

            m_xConstraintList.Erase(pxItr);
            return;
        }
    }

}
// match: 0x0112CB10
void Asura_Physics_RigidBodyInstance::ClearConstraints() {
    m_xConstraintList.Clear();
} // pdbx: the closing brace's line entry is line 4676
// match: 0x0112CB70
void Asura_Physics_RigidBodyInstance::CalculateCollisionResponseCentreOfMass(Asura_AVector3 &xCentreOfMass) const
{

    if (IsActor() && GetActorMoveAsVehicle()) {


        CalculateRenderingPosition();



        xCentreOfMass = m_xBodyState.m_xCentreOfMass + m_xBodyState.m_xOrientation.GetColumn1() * m_pxDefinition->GetOBBHalfExtentsY() + m_xBodyState.m_xOrientation.GetColumn2() * (m_pxDefinition->GetOBBHalfExtentsZ() * dbg_fActorVehicle_CoMDistanceShift);

    } else {

        xCentreOfMass = m_xBodyState.m_xCentreOfMass;
    }
}


// match: 0x0112E3B0
static void RenderBoundingBox(const Asura_Bounding_Box &xBB, const unsigned int uColour) {
    Asura_Primitive_Render::DrawBoundingBoxWorld(xBB, Asura_Maths::ZeroVector3, Asura_Maths::IdentityQuat, uColour);
}






// match: 0x0112CCD0
void Asura_Physics_RigidBodyInstance::DebuggingRender() {



    Asura_Camera::SetCameraIndex(0);

    if (dbg_bPhysicsCullDebugRender) {


        if (!Asura_Camera::IsAABBInFrustum(m_xBoundingBox)) {

            return;
        }


        if (dbg_fPhysicsMaxDebugRenderDist > 0.0f) {

            const Asura_Vector_3 *pxCamPos = Asura_Camera::GetPosition();
            if (m_xBoundingBox.GetSqdMinDistFromPoint(*pxCamPos) > dbg_fPhysicsMaxDebugRenderDist * dbg_fPhysicsMaxDebugRenderDist) {

                return;
            }
        }
    }



    const Asura_Physics_RigidBody_ObjectMesh &xMesh = *m_pxDefinition->m_pxObjectMesh;


    if (Asura_Physics_System::GetDisplayBroadPhaseBBs()) {

        RenderBoundingBox(m_xBoundingBox, 0xFFFFFFFF);
    }

    if (Asura_Physics_System::GetDisplayDebugEnvCaches()) {

        RenderBoundingBox(m_xEnvironmentCache.GetCacheBoundingBox(), 0xFFFF8921);
    }



































    if (dbg_bDrawEdges || Asura_Render::GetWireframe()) {

        unsigned int uDiffuse = 0xFFFF0000;



        if (IsIgnore()) {

            uDiffuse = 0xFF00007F;

        } else if (IsStatic()) {

            uDiffuse = 0xFF00FF00;

        } else if (IsAsleep()) {

            uDiffuse = 0xFFFF00FF;

        } else if (IsExternallyControlled()) {

            uDiffuse = 0xFF00FFFF;

        } else if (IsActor()) {

            uDiffuse = 0xFFFFFF00;
        }



        switch (m_eCollisionProxy) {

        default:
            {

                Asura_Vector_3 axBoxVertices[8];










                axBoxVertices[0] = Asura_Vector_3(m_xEnvironmentCache.GetCacheBoundingBox().MinX, m_xEnvironmentCache.GetCacheBoundingBox().MinY, m_xEnvironmentCache.GetCacheBoundingBox().MinZ);
                axBoxVertices[1] = Asura_Vector_3(m_xEnvironmentCache.GetCacheBoundingBox().MinX, m_xEnvironmentCache.GetCacheBoundingBox().MinY, m_xEnvironmentCache.GetCacheBoundingBox().MaxZ);
                axBoxVertices[2] = Asura_Vector_3(m_xEnvironmentCache.GetCacheBoundingBox().MinX, m_xEnvironmentCache.GetCacheBoundingBox().MaxY, m_xEnvironmentCache.GetCacheBoundingBox().MinZ);
                axBoxVertices[3] = Asura_Vector_3(m_xEnvironmentCache.GetCacheBoundingBox().MinX, m_xEnvironmentCache.GetCacheBoundingBox().MaxY, m_xEnvironmentCache.GetCacheBoundingBox().MaxZ);
                axBoxVertices[4] = Asura_Vector_3(m_xEnvironmentCache.GetCacheBoundingBox().MaxX, m_xEnvironmentCache.GetCacheBoundingBox().MinY, m_xEnvironmentCache.GetCacheBoundingBox().MinZ);
                axBoxVertices[5] = Asura_Vector_3(m_xEnvironmentCache.GetCacheBoundingBox().MaxX, m_xEnvironmentCache.GetCacheBoundingBox().MinY, m_xEnvironmentCache.GetCacheBoundingBox().MaxZ);
                axBoxVertices[6] = Asura_Vector_3(m_xEnvironmentCache.GetCacheBoundingBox().MaxX, m_xEnvironmentCache.GetCacheBoundingBox().MaxY, m_xEnvironmentCache.GetCacheBoundingBox().MinZ);
                axBoxVertices[7] = Asura_Vector_3(m_xEnvironmentCache.GetCacheBoundingBox().MaxX, m_xEnvironmentCache.GetCacheBoundingBox().MaxY, m_xEnvironmentCache.GetCacheBoundingBox().MaxZ);

                if (m_pxDefinition) {

                    const unsigned int uNumberOfObjectVertices = m_pxDefinition->m_pxObjectMesh->GetNumberOfVertices();
                    for (unsigned int u = 0; u < uNumberOfObjectVertices; ++u) {

                        m_pxObjectVertexPosition[u] = m_pxDefinition->m_pxObjectMesh->GetVertexPosition(u) * m_xBodyState.m_xOrientation + m_xInstancePosition;
                    }
                }

                for (unsigned int u = 0; u < xMesh.GetNumberOfEdges(); ++u) {

                    const Asura_Physics_RigidBody_ObjectEdge &xEdge = xMesh.GetEdge(u);
                    unsigned int uIndex0 = xEdge.GetFirstVertexIndex();
                    unsigned int uIndex1 = xEdge.GetSecondVertexIndex();

                    Asura_AVector3 xV0 = m_pxObjectVertexPosition[uIndex0];
                    Asura_AVector3 xV1 = m_pxObjectVertexPosition[uIndex1];



                    Render4VectorLine(xV0, xV1, uDiffuse);
                }
                break;
            }
        case COLLISION_PROXY_SPHERE:
            {
                const Asura_Physics_RigidBodyInstance &xThis = *this;
                Asura_Physics_SphereGroup xStack(xThis);

                float fRadius = xStack.GetSphereRadius();

                RenderEllipsoid(xStack.GetSphereCentres()[0], fRadius, fRadius, uDiffuse, &GetOrientation());

                break;
            }
        case COLLISION_PROXY_SPHERESTACK:
            {
                const Asura_Physics_RigidBodyInstance &xThis = *this;
                Asura_Physics_SphereGroup xStack(xThis);

                float fRadius = xStack.GetSphereRadius();

                for (unsigned int u = 0; u < xStack.GetNumberOfSpheres(); ++u) {

                    RenderEllipsoid(xStack.GetSphereCentres()[u], fRadius, fRadius, uDiffuse, NULL);
                }
                break;
            }
        case COLLISION_PROXY_POLYGONAL:
            {
                if (GetDefinition()->HasCollisionMesh()) {

                    Asura_Physics_CollisionMesh_Iterator xTriIterator(GetDefinition()->GetCollisionMesh());

                    Asura_Physics_Tri xTri;

                    for (xTriIterator.AccessFirstTri(); xTriIterator.GetCurrentTri(xTri); xTriIterator.AccessNextTri()) {

                        xTri.Transform(m_xBodyState.m_xOrientation, m_xInstancePosition);

                        const Asura_AVector3 *pxVertices = xTri.GetVertexArray();

                        Render4VectorLine(pxVertices[0], pxVertices[1], uDiffuse);
                        Render4VectorLine(pxVertices[1], pxVertices[2], uDiffuse);
                        Render4VectorLine(pxVertices[2], pxVertices[0], uDiffuse);
                    }

                }
            }
        }
    }


    for (const Asura_Physics_ContactCluster *pxCluster = m_xContactClusterList.GetFirstCluster(); pxCluster; pxCluster = pxCluster->GetNextCluster()) {

        const Asura_AVector3 &xNormal = pxCluster->GetContactNormal();

        for (unsigned int u = 0; u < pxCluster->GetNumberOfContacts(); ++u) {

            RenderContactPoint(pxCluster->GetContactPosition(u), xNormal);
        }
    }









































    const Asura_Physics_EnvironmentCache_Edge *pxEdge = m_xEnvironmentCache.GetEdgeList();

    while (pxEdge) {

        const Asura_AVector3 &xEdgeV0 = Asura_Physics_Environment::GetVertex(pxEdge->m_uEdgeVertex0ID);
        const Asura_AVector3 &xEdgeV1 = Asura_Physics_Environment::GetVertex(pxEdge->m_uEdgeVertex1ID);


        Asura_Primitive_Render::DrawLineWorld(xEdgeV0, xEdgeV1, 0xFFFF00FF);



        pxEdge = pxEdge->m_pxNext;
    }






























}



// match: 0x0112E410
unsigned short Asura_Physics_EnvironmentCollisionReport::GetPolyFlags() const
{
    return Asura_Physics_Environment::GetFaceFlags(m_uFaceID);
} // pdbx: the closing brace's line entry is line 5011


































































































// match: 0x0112E470
Asura_AVector3 Asura_Physics_RigidBodyInstance::GetLargestHalfExtent() const
{

    if (m_pxDefinition != NULL && m_eCollisionProxy == COLLISION_PROXY_OBB) {

        const float fHalfExtentX = m_pxDefinition->GetOBBHalfExtentsX();
        const float fHalfExtentY = m_pxDefinition->GetOBBHalfExtentsY();
        const float fHalfExtentZ = m_pxDefinition->GetOBBHalfExtentsZ();

        if (fHalfExtentX >= fHalfExtentY) {

            if (fHalfExtentX >= fHalfExtentZ) {

                Asura_AVector3 xXOffset = GetOrientation().GetColumn0() * fHalfExtentX;
                return xXOffset;
            }

        } else {

            if (fHalfExtentY >= fHalfExtentZ) {

                Asura_AVector3 xYOffset = GetOrientation().GetColumn1() * fHalfExtentY;
                return xYOffset;
            }
        }

        Asura_AVector3 xZOffset = GetOrientation().GetColumn2() * fHalfExtentZ;
        return xZOffset;
    }


    return Asura_Maths::ZeroAVector3;
}































































































// pdbx: globals the PDB places in Asura_Physics_RigidBody.obj (their lines are not recorded):
//   0x01994AB4  const float fTWIST_FRICTION_SCALE;
//   0x01994AB8  const float fMOTIONLESS_SPEED_THRESHOLD;
//   0x01994ABC  const float fMOTIONLESS_ANGULAR_SPEED_THRESHOLD;
//   0x01994AC0  const float fMOTIONLESS_TIME_THRESHOLD;
//   0x01994AC4  const float fAXIALLYALIGNED_DIST_THRESHOLD;
//   0x01994AC8  const float fAXIALLYALIGNED_MOVEMENT_THRESHOLD;
//   0x01994ACC  const float fPRECOLLISION_MOVEMENT_THRESHOLD;
//   0x01994AD0  const float fPOSTCOLLISION_MOVEMENT_THRESHOLD;
//   0x01994AD4  const float fVERTICAL_BOUNDARY;
//   0x01994AD8  const float fEDGE_AS_FLOOR_THRESHOLD;
//   0x01994ADC  const float fDEFAULT_AIR_DRAG;
//   0x01994AE0  const float fDEFAULT_ELASTICITY;
//   0x01994AE4  const float fDEFAULT_FRICTION;
//   0x01994AE8  const float fDEFAULT_ANGULAR_DRAG;
//   0x01994AEC  const float fSELF_RIGHTING_CONSTRAINT;
//   0x01994AF0  const float fASURA_PHYSICS_ACTOR_MOVEMENT_DEADZONE;
//   0x01994AF4  const float fACTOR_SLIDE_OFF_MOVEMENT_OVERRIDE_SPEED;
//   0x01994AF8  const float fACTOR_SLIDE_OFF_JUMP_SPEED_LIMIT;
//   0x01994B00  const float LargeFloat;
//   0x01994B04  const float Pi;
//   0x01A2FC3C  bool dbg_bDrawEdges;
//   0x01A2FC3D  bool dbg_bPhysicsCullDebugRender;
//   0x01A2FC40  float dbg_fActorVehicle_MaxSquareExtent;
//   0x01A2FC44  float dbg_fActorVehicle_AngularVelModifier;
//   0x01A2FC48  float dbg_fActorVehicle_CoMDistanceShift;
//   0x01A2FC4C  float dbg_fActorVehicle_GroundingSpeed;
//   0x01A2FC50  float dbg_fActorVehicle_GroundTestDistanceModifier;
//   0x01A2FC54  float dbg_fActorVehicle_GroundTestDistanceDelta;
//   0x01A2FC58  float dbg_fActorVehicle_GroundAlignmentDeadZone;
//   0x01A2FC5C  float dbg_fActorVehicle_UpDistance;
//   0x01A2FC60  float dbg_fActorVehicle_DownDistance;
//   0x01A2FC64  float dbg_fActorVehicle_AngleTestX;
//   0x01A2FC68  float dbg_fActorVehicle_AngleTestZ;
//   0x01A2FC6C  float dbg_fActorVehicle_CoMDistanceShiftZ;
//   0x01A2FC70  float dbg_fActorVehicle_SelfRightingDeltaAng;
//   0x01A2FC74  float dbg_fActorVehicle_SelfRightingCosine;
//   0x01A2FC78  float dbg_fActorVehicle_SelfRightingSine;
//   0x01A2FC7C  float dbg_fPhysicsMaxDebugRenderDist;
//   0x01BD17E8  bool dbg_bOnlyUseLinearProjection;
//   0x01BD17EC  float dbg_fActorVehicle_CoMDistanceShiftY;
//   0x01BD17F0  Asura_Physics_RigidBodyInstance *Asura_Physics_RigidBodyInstance::s_pxDynamicList;
//   0x01BD17F4  Asura_Physics_RigidBodyInstance *Asura_Physics_RigidBodyInstance::s_pxExternallyControlledList;
//   0x01BD17F8  Asura_Physics_RigidBodyInstance *Asura_Physics_RigidBodyInstance::s_pxStaticList;
//   0x01BD1810  const float Deg180;
//   0x01BD1814  const float Deg360;
// pdbx: functions the PDB places in Asura_Physics_RigidBody.obj whose lines are in other files (or that have none):
//   0x018C7F30  Asura_Maths::`dynamic initializer for 'Deg180''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:163
//   0x018C7F80  Asura_Maths::`dynamic initializer for 'Deg360''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:165
//   0x0112F500  Asura_TrackingHandlePool_Node<Asura_Physics_RigidBodyInstance>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:707
//   0x0112F840  Asura_TrackingHandlePool_Node<Asura_Physics_RigidBodyInstance>::Asura_TrackingHandlePool_Node<Asura_Physics_RigidBodyInstance>  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:730
//   0x0112F130  Asura_TrackingHandlePool_Node<Asura_Physics_RigidBodyInstance>::~Asura_TrackingHandlePool_Node<Asura_Physics_RigidBodyInstance>  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:738
//   0x0112F280  Asura_TrackingHandlePool_Node<Asura_Physics_RigidBodyInstance>::Allocate  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:745
//   0x0112F340  Asura_TrackingHandlePool_Node<Asura_Physics_RigidBodyInstance>::Deallocate  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:757
//   0x0112F0B0  Asura_TrackingHandlePool_Iterator<Asura_Physics_RigidBodyInstance>::Asura_TrackingHandlePool_Iterator<Asura_Physics_RigidBodyInstance>  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:813
//   0x0112EB70  Asura_TrackingHandlePool_Iterator<Asura_Physics_RigidBodyInstance>::Begin  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:828
//   0x0112ECB0  Asura_TrackingHandlePool_Iterator<Asura_Physics_RigidBodyInstance>::End  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:856
//   0x0112ED40  Asura_TrackingHandlePool_Iterator<Asura_Physics_RigidBodyInstance>::Next  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:861
//   0x0112EE40  Asura_TrackingHandlePool_Iterator<Asura_Physics_RigidBodyInstance>::GetCurrentPointer  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:885
//   0x0112FF70  Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance>::Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance>  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:908
//   0x0112FFD0  Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance>::~Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance>  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:917
//   0x0112E7B0  Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance>::GetIterator  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:922
//   0x0112E810  Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance>::Reset  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:927
//   0x0112E8B0  Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance>::Allocate  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:933
//   0x0112E960  Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance>::Deallocate  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:963
//   0x0112EF70  Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance>::AddANewPool  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:1040
//   0x011255F0  Asura_Physics_System::GetUseNewVehicleMethod  c:\sourcecode\asura_root\asura\independent\physics\asura_physics.h:55
//   0x0112D980  Asura_Physics_System::GetDisplayDebugEnvCaches  c:\sourcecode\asura_root\asura\independent\physics\asura_physics.h:71
//   0x0112D9C0  Asura_Physics_System::GetDisplayBroadPhaseBBs  c:\sourcecode\asura_root\asura\independent\physics\asura_physics.h:76
//   0x0112C670  Asura_Physics_ObjectCollisionReport::GetPhysicsHandle  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_collisionreport.h:32
//   0x0112C6B0  Asura_Physics_ObjectCollisionReport::GetNextReport  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_collisionreport.h:37
//   0x0112C980  Asura_Physics_EnvironmentCollisionReport::GetFaceID  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_collisionreport.h:61
//   0x0112C9C0  Asura_Physics_EnvironmentCollisionReport::GetNextReport  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_collisionreport.h:82
//   0x011291A0  Asura_Physics_ContactCluster::GetNumberOfContacts  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_contactcluster.h:25
//   0x011291E0  Asura_Physics_ContactCluster::GetContactNormal  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_contactcluster.h:30
//   0x01129220  Asura_Physics_ContactCluster::GetContactPosition  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_contactcluster.h:35
//   0x01129AB0  Asura_Physics_ContactCluster::GetNextCluster  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_contactcluster.h:55
//   0x0112A130  Asura_Physics_ContactCluster::GetPlanePenetrationConstant  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_contactcluster.h:60
//   0x01125630  Asura_Physics_VehicleQuery_Results::GetDistanceAllowed  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_movementquery.h:227
//   0x01125670  Asura_Physics_VehicleQuery_Results::GetLastCollisionNormal  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_movementquery.h:228
//   0x0112EAA0  Asura_MempoolHashListTemplate<Asura_Physics_Pairing>::RemoveNodesUsingInstance  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_pairing.h:159
//   0x0111EC30  Asura_Physics_Pairing::RemovePairingsUsingInstance  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_pairing.h:245
//   0x011211E0  Asura_Physics_RigidBodyInstance::GetForceEffect  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbody.h:134
//   0x01121220  Asura_Physics_RigidBodyInstance::GetGameTimeScaledDrag  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbody.h:304
//   0x01121260  Asura_Physics_RigidBodyInstance::GetGameTimeScaledAngularDrag  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbody.h:305
//   0x0112F760  Asura_Physics_RigidBodyInstance::Asura_Physics_RigidBodyInstance  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbody.h:828
//   0x0112F480  Asura_Physics_RigidBodyInstance::~Asura_Physics_RigidBodyInstance  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbody.h:829
//   0x01128150  Asura_Physics_RigidBody_ObjectEdge::GetNormal  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:26
//   0x01128190  Asura_Physics_RigidBody_ObjectEdge::GetFirstVertexIndex  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:31
//   0x011281D0  Asura_Physics_RigidBody_ObjectEdge::GetSecondVertexIndex  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:36
//   0x01120280  Asura_Physics_RigidBody_ObjectMesh::GetNumberOfVertices  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:80
//   0x011202C0  Asura_Physics_RigidBody_ObjectMesh::GetVertexPosition  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:85
//   0x01127970  Asura_Physics_RigidBody_ObjectMesh::GetVertexNormal  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:90
//   0x01128210  Asura_Physics_RigidBody_ObjectMesh::GetNumberOfEdges  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:97
//   0x01128250  Asura_Physics_RigidBody_ObjectMesh::GetEdge  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:102
//   0x011285B0  Asura_Physics_RigidBody_ObjectMesh::GetNumberOfFaces  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:109
//   0x0112B910  Asura_Physics_RigidBody_ObjectMesh::GetVertexIndexOnFace  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:114
//   0x0112B9F0  Asura_Physics_RigidBody_ObjectMesh::GetFaceNormal  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:119
//   0x01120310  Asura_Physics_RigidBodyDefinition::GetOBBCentreOffset  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:200
//   0x0112D930  Asura_Physics_RigidBodyDefinition::HasCollisionMesh  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:204
//   0x0112FD50  Asura_Physics_Constraint_ListNode<Asura_Physics_Constraint *>::Asura_Physics_Constraint_ListNode<Asura_Physics_Constraint *>  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:34
//   0x0112EE80  Asura_Physics_Constraint_ListNode<Asura_Physics_Constraint *>::GetData  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:36
//   0x0112EEC0  Asura_Physics_Constraint_ListNode<Asura_Physics_Constraint *>::GetNext  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:37
//   0x0112FDB0  Asura_Physics_Constraint_ListNode<Asura_Physics_Constraint *>::GetPrev  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:38
//   0x0112FDF0  Asura_Physics_Constraint_ListNode<Asura_Physics_Constraint *>::SetNext  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:40
//   0x0112FE40  Asura_Physics_Constraint_ListNode<Asura_Physics_Constraint *>::SetPrev  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:41
//   0x0112E720  Asura_Physics_Constraint_List<Asura_Physics_Constraint *>::GetFirstNode  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:67
//   0x0112E760  Asura_Physics_Constraint_List<Asura_Physics_Constraint *>::IsEmpty  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:78
//   0x0112F8A0  Asura_Physics_Constraint_List<Asura_Physics_Constraint *>::Asura_Physics_Constraint_List<Asura_Physics_Constraint *>  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:91
//   0x0112F8F0  Asura_Physics_Constraint_List<Asura_Physics_Constraint *>::~Asura_Physics_Constraint_List<Asura_Physics_Constraint *>  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:105
//   0x0112F940  Asura_Physics_Constraint_List<Asura_Physics_Constraint *>::PushFront  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:126
//   0x0112FA50  Asura_Physics_Constraint_List<Asura_Physics_Constraint *>::Erase  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:178
//   0x0112FEF0  Asura_Physics_Constraint_List<Asura_Physics_Constraint *>::Find  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:207
//   0x0112FE90  Asura_Physics_Constraint_List<Asura_Physics_Constraint *>::Contains  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:217
//   0x0112FBE0  Asura_Physics_Constraint_List<Asura_Physics_Constraint *>::Clear  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:223
//   0x0112DA00  Asura_Render::GetWireframe  c:\sourcecode\asura_root\asura\independent\rendering\asura_render.h:383
//   0x0111FDA0  _mm_asura_hadd3_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:74
//   0x0111DB20  _mm_asura_zero_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:92
//   0x0111DBA0  Asura_AMatrix3x3::Zero  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:818
//   0x01129E10  Asura_AMatrix3x3::operator*  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:938
//   0x0111E4A0  Asura_Maths::Power  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:38
//   0x011203D0  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x011212A0  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x0112FCE0  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x0111E3C0  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:68
//   0x0111FD30  Asura_Maths::Sign  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:85
//   0x0112DEC0  Asura_Maths::Sine  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:189
//   0x0112DF20  Asura_Maths::Cosine  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:194
//   0x0112AD60  Asura_Maths::Sqrt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:249
//   0x01125DE0  Asura_Maths::FtoD  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:305
//   0x011256B0  Asura_Physics_CollisionData::Asura_Physics_CollisionData  (no line entries)
//   0x01125710  Asura_Physics_VehicleQuery::~Asura_Physics_VehicleQuery  (no line entries)
//   0x011292E0  VelocityContact::VelocityContact  (no line entries)
//   0x0112EF00  Asura_TrackingHandlePool_Node<Asura_Physics_RigidBodyInstance>::`scalar deleting destructor'  (no line entries)
//   0x0112F3C0  Asura_Physics_RigidBodyInstance::`vector deleting destructor'  (no line entries)
//   0x019006D0  `dynamic atexit destructor for 'Asura_Physics_RigidBodyInstance::s_xInstancePool''  (no line entries)
//   0x01900720  `dynamic atexit destructor for 'g_xObjectCollisionReportsPool''  (no line entries)
//   0x01900770  `dynamic atexit destructor for 'g_xEnvironmentCollisionReportsPool''  (no line entries)
