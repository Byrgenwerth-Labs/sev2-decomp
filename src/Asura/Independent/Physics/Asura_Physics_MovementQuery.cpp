#include "Physics/Asura_Physics_MovementQuery.h"
#include "Physics/Asura_Physics.h"
#include "Physics/Asura_Physics_Broadphase.h"
#include "Physics/Asura_Physics_CCD.h"
#include "Physics/Asura_Physics_CollisionMesh.h"
#include "Physics/Asura_Physics_Environment.h"
#include "Physics/Asura_Physics_EnvironmentCache.h"
#include "Physics/Asura_Physics_Object.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "Physics/Asura_Physics_RigidBodyDefinition.h"
#include "Mesh/Asura_Mesh_PolygonFlags.h"
#include "Rendering/Asura_Colour.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Debugging/Asura_Logfile.h"

// data: 0x01993538
const float fAXIALLYALIGNED_DIST_THRESHOLD = 0.005f;
// data: 0x0199353C
const float fVERTICAL_BOUNDARY = 0.707106769f;


































// match: 0x010F4750
Asura_Physics_MovementQuery::Asura_Physics_MovementQuery(const Asura_AVector3 &xStartPosition, const Asura_AVector3 &xDisplacement, const Asura_OBB &xOBB, Asura_Physics_MovementQuery::ASURA_PMQ_COLLISION_PROXY eCollisionProxy, unsigned short usFlagsToIgnore, bool bStopAtFirstCollision, bool bCollideWithStaticObjects, bool bCollideWithExternalControlObjects, bool bCollideWithActorObjects, bool bCollideWithEnvironment, bool bCollideWithDynamicObjects, unsigned int uCollisionGroups, unsigned int uCollisionGroupsToCollideWith)
    : m_xStartPosition(xStartPosition), m_xDisplacement(xDisplacement), m_xOBB(xOBB) {
    m_eCollisionProxy = eCollisionProxy;
    m_iFirstHandleToIgnore = -1;
    m_iSecondHandleToIgnore = -1;
    m_usFlagsToIgnore = usFlagsToIgnore;
    m_bStopAtFirstCollision = bStopAtFirstCollision;
    m_bCollideWithStaticObjects = bCollideWithStaticObjects;
    m_bCollideWithExternalControlObjects = bCollideWithExternalControlObjects;
    m_bCollideWithActorObjects = bCollideWithActorObjects;
    m_bCollideWithEnvironment = bCollideWithEnvironment;
    m_bCollideWithDynamicObjects = bCollideWithDynamicObjects;
    m_bAllowCollisionsWithRenderMesh = false;
    m_bIgnoreInitialOverlapIfMovingAway = false;
    m_uCollisionGroups = uCollisionGroups;
    m_uCollisionGroupsToCollideWith = uCollisionGroupsToCollideWith;
}

// match: 0x010F4970
void Asura_Physics_MovementQuery::SetStartPosition(const Asura_AVector3 &xStartPosition) { m_xStartPosition = xStartPosition; }
// match: 0x010F49D0
const Asura_AVector3 &Asura_Physics_MovementQuery::GetStartPosition() const { return m_xStartPosition; }
// match: 0x010F4A10
void Asura_Physics_MovementQuery::SetOBB(const Asura_OBB &xOBB) { m_xOBB = xOBB; }
// match: 0x010F4B00
const Asura_OBB &Asura_Physics_MovementQuery::GetOBB() const { return m_xOBB; }
// match: 0x010F4B40
void Asura_Physics_MovementQuery::SetDisplacement(const Asura_AVector3 &xDisplacement) { m_xDisplacement = xDisplacement; }
// match: 0x010F4BA0
const Asura_AVector3 &Asura_Physics_MovementQuery::GetDisplacement() const { return m_xDisplacement; }
// match: 0x010F4BE0
void Asura_Physics_MovementQuery::SetStopAtFirstCollision(bool bStop) { m_bStopAtFirstCollision = bStop; }
// match: 0x010F4C40
bool Asura_Physics_MovementQuery::GetStopAtFirstCollision() const { return m_bStopAtFirstCollision; }
// match: 0x010F4C90
void Asura_Physics_MovementQuery::SetFlagsToIgnore(unsigned short usFlags) { m_usFlagsToIgnore = usFlags; }
// match: 0x010F4CE0
unsigned short Asura_Physics_MovementQuery::GetFlagsToIgnore() const { return m_usFlagsToIgnore; }
// match: 0x010F4D20
void Asura_Physics_MovementQuery::SetAllowCollisionsWithRenderMesh(bool bAllow) { m_bAllowCollisionsWithRenderMesh = bAllow; }
// match: 0x010F4D90
bool Asura_Physics_MovementQuery::GetAllowCollisionsWithRenderMesh() const { return m_bAllowCollisionsWithRenderMesh; }
// match: 0x010F4DE0
void Asura_Physics_MovementQuery::SetHandleToIgnore(int iHandle) { m_iFirstHandleToIgnore = iHandle; }
// match: 0x010F4E30
int Asura_Physics_MovementQuery::GetHandleToIgnore() const { return m_iFirstHandleToIgnore; }
// match: 0x010F4E70
void Asura_Physics_MovementQuery::SetSecondHandleToIgnore(int iHandle) { m_iSecondHandleToIgnore = iHandle; }
// match: 0x010F4EC0
int Asura_Physics_MovementQuery::GetSecondHandleToIgnore() const { return m_iSecondHandleToIgnore; }
// match: 0x010F4F00
void Asura_Physics_MovementQuery::SetCollideWithStaticObjects(bool bCollide) { m_bCollideWithStaticObjects = bCollide; }
// match: 0x010F4F70
bool Asura_Physics_MovementQuery::GetCollideWithStaticObjects() const { return m_bCollideWithStaticObjects; }
// match: 0x010F4FC0
void Asura_Physics_MovementQuery::SetCollideWithExternalControlObjects(bool bCollide) { m_bCollideWithExternalControlObjects = bCollide; }
// match: 0x010F5030
bool Asura_Physics_MovementQuery::GetCollideWithExternalControlObjects() const { return m_bCollideWithExternalControlObjects; }
// match: 0x010F5080
void Asura_Physics_MovementQuery::SetCollideWithActorObjects(bool bCollide) { m_bCollideWithActorObjects = bCollide; }
// match: 0x010F50F0
bool Asura_Physics_MovementQuery::GetCollideWithActorObjects() const { return m_bCollideWithActorObjects; }
// match: 0x010F5140
void Asura_Physics_MovementQuery::SetCollideWithEnvironment(bool bCollide) { m_bCollideWithEnvironment = bCollide; }
// match: 0x010F51B0
bool Asura_Physics_MovementQuery::GetCollideWithEnvironment() const { return m_bCollideWithEnvironment; }
// match: 0x010F5200
void Asura_Physics_MovementQuery::SetCollideWithDynamicObjects(bool bCollide) { m_bCollideWithDynamicObjects = bCollide; }
// match: 0x010F5270
bool Asura_Physics_MovementQuery::GetCollideWithDynamicObjects() const { return m_bCollideWithDynamicObjects; }
// match: 0x010F52C0
void Asura_Physics_MovementQuery::SetCollisionGroups(unsigned int uGroupsBitfield) { m_uCollisionGroups = uGroupsBitfield; }
// match: 0x010F5310
unsigned int Asura_Physics_MovementQuery::GetCollisionGroups() const { return m_uCollisionGroups; }
// match: 0x010F5350
void Asura_Physics_MovementQuery::SetCollisionGroupsToCollideWith(unsigned int uGroupsBitfield) { m_uCollisionGroupsToCollideWith = uGroupsBitfield; }
// match: 0x010F53A0
unsigned int Asura_Physics_MovementQuery::GetCollisionGroupsToCollideWIth() const { return m_uCollisionGroupsToCollideWith; }





























































































// match: 0x010F53E0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (39 bytes differ, all [ebp-0x808..-0x9d0] temp slots; same relocations)
Asura_Physics_MovementQuery_Results::Asura_Physics_MovementQuery_Results(const Asura_Physics_MovementQuery &xInput)
{
    Asura_AVector3 xDirection = xInput.GetDisplacement();
    float fDistanceLeftToTravel = 0.0f;
    if (!xDirection.ApproximatelyEquals(Asura_Maths::ZeroAVector3, 0.000001f))
    {
        fDistanceLeftToTravel = xDirection.NormaliseReturningMagnitude();
    }

    unsigned short usFlagsToIgnore = xInput.GetFlagsToIgnore();







    ASURA_ASSERT(usFlagsToIgnore != 0, "Code bug: flags to ignore is blank, which means all render and collision mesh is being tested.");
    if (!xInput.GetAllowCollisionsWithRenderMesh())
    {






        ASURA_ASSERT((usFlagsToIgnore & AsuraPolygonFlag_NoCollisions), "Code bug: testing against render mesh. If this is intentional you must explicitly call SetAllowCollisionsWithRenderMesh(). Note testing against render mesh is extremely slow and so should not be done lightly.");
        usFlagsToIgnore |= AsuraPolygonFlag_NoCollisions;
    }

    bool bCheckVelocityVsNormal = xInput.GetIgnoreInitialOverlapIfMovingAway();
    Asura_Physics_EnvironmentCache xEnvironmentCache;
    xEnvironmentCache.SetFlagsOfPolysToIgnore(usFlagsToIgnore);

    m_xEndPosition = xInput.GetStartPosition();
    m_xAllowedDisplacement.Zero();
    m_xLastCollisionNormal.Zero();
    m_iLastCollidedObjectHandle = -1;
    m_uLastCollisionFaceFlags = 0;

    unsigned int uIterations = 0;
    const unsigned int uMAX_NUMBER_OF_ITERATIONS_FOR_ACTOR_MOVEMENT = 10;
    const bool bEnvironmentCollisions = xInput.GetCollideWithEnvironment();
    const bool bObjectCollisions = xInput.GetCollideWithStaticObjects() || xInput.GetCollideWithExternalControlObjects() || xInput.GetCollideWithActorObjects() || xInput.GetCollideWithDynamicObjects();
    const unsigned int uDebugInfoColourInput = 0x4F00FFFF;
    const unsigned int uDebugInfoColourOutput = 0xFFFF0000;

    if (Asura_Physics_System::GetDisplayMovementQueries())
    {
        if (!Asura_Primitive_Render::IsActive())
        {
            ASURA_OUTPUT_TO_DEBUGGER("Physics.RenderMovementQueries: Primitive rendering is not enabled.\n");
        }
        Asura_Primitive_Render::SetRenderParams(5.0f, 0xDDA266B0, true);
        Asura_OBB xDebugBB = xInput.GetOBB();
        xDebugBB.SetCentre(xInput.GetStartPosition() + xDebugBB.GetCentre());
        Asura_Primitive_Render::DrawOBBWorld(xDebugBB, uDebugInfoColourInput);
    }

    while (fDistanceLeftToTravel > 0.0f)
    {
        uIterations++;
        if (uIterations > uMAX_NUMBER_OF_ITERATIONS_FOR_ACTOR_MOVEMENT)
        {
            break;
        }

        unsigned int uLastCollisionFaceID = 0xFFFFFFFF;
        m_uLastCollisionFaceFlags = 0;
        bool bStuck = false;

        Asura_AVector3 xVelocity = xDirection * fDistanceLeftToTravel;
        Asura_AVector3 xCentreEndPosition = m_xEndPosition + xInput.GetOBB().GetCentre();

        Asura_Bounding_Box xBoundingBox;
        xBoundingBox.Reset();
        xBoundingBox.Set(Asura_Vector_3(xCentreEndPosition));
        xBoundingBox.Set(Asura_Vector_3(xCentreEndPosition + xVelocity));
        xBoundingBox.Grow(xInput.GetOBB().GetMaximumHalfExtent());

        if (Asura_Physics_System::GetDisplayMovementQueries())
        {
            Asura_RGBA xColour(uDebugInfoColourOutput);
            xColour.m_fA = (uIterations / uMAX_NUMBER_OF_ITERATIONS_FOR_ACTOR_MOVEMENT) * 0.25f + 0.5f;
            Asura_Primitive_Render::DrawBoundingBoxWorld(xBoundingBox, Asura_Maths::ZeroVector3, Asura_Maths::IdentityMatrix3x3, xColour.ToUIntARGB(true));
        }

        float fDistanceAllowed = fDistanceLeftToTravel;
        if (bEnvironmentCollisions)
        {
            xEnvironmentCache.Update(xBoundingBox, 0.0f);
            switch (xInput.GetCollisionProxy())
            {
            case Asura_Physics_MovementQuery::ASURA_PMQCP_OBB:
            default:
                {
                    float fTimeToImpact = 1.0f;
                    if (xEnvironmentCache.GetFaceList() != NULL)
                    {
                        Asura_OBB xMovementOBB = xInput.GetOBB();
                        xMovementOBB.SetCentre(m_xEndPosition + xInput.GetOBB().GetCentre());
                        for (Asura_Physics_EnvironmentCache_Face *pxFace = xEnvironmentCache.GetFaceList(); pxFace != NULL; pxFace = pxFace->m_pxNext)
                        {
                            Asura_Physics_Tri xTri(pxFace->m_uFaceID);
                            Asura_AVector3 xNormal;
                            bool bHitEdge;
                            float fHitTime = Asura_Physics_CCD::FindTimeOfIntersection_SweptOBBVsTri(xMovementOBB, xVelocity, xTri, xNormal, pxFace->m_uLastSeparationPlane, bHitEdge, bCheckVelocityVsNormal);
                            if (fHitTime < -0.1f)
                            {
                                xTri.GetNormal(m_xLastCollisionNormal);
                                uLastCollisionFaceID = pxFace->m_uFaceID;
                                if (uLastCollisionFaceID != 0xFFFFFFFF)
                                {
                                    m_uLastCollisionFaceFlags = Asura_Physics_Environment::GetFaceFlags(uLastCollisionFaceID);
                                }
                                return;
                            }
                            if (fHitTime < fTimeToImpact)
                            {
                                fTimeToImpact = fHitTime;
                                uLastCollisionFaceID = pxFace->m_uFaceID;
                                m_xLastCollisionNormal = xNormal;
                            }
                            if (fTimeToImpact == 0.0f)
                            {
                                break;
                            }
                        }
                    }
                    if (fTimeToImpact < 1.0f)
                    {
                        fDistanceAllowed = Asura_Maths::Max<float>(fTimeToImpact * fDistanceLeftToTravel - fAXIALLYALIGNED_DIST_THRESHOLD, 0.0f);
                    }
                    else
                    {
                        fDistanceAllowed = fDistanceLeftToTravel;
                    }
                }
                break;

            case Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE:
            case Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERESTACK:
                {
                    Asura_OBB xMovementOBB = xInput.GetOBB();
                    xMovementOBB.SetCentre(m_xEndPosition + xInput.GetOBB().GetCentre());
                    bool bSphereStack = (xInput.GetCollisionProxy() == Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERESTACK);
                    Asura_Physics_SphereGroup xSphereStack(xMovementOBB, bSphereStack);
                    bool bHitEdge;
                    fDistanceAllowed = xSphereStack.SweptSpheresVsEnvironment(xDirection, fDistanceLeftToTravel, xEnvironmentCache, m_xLastCollisionNormal, uLastCollisionFaceID, bHitEdge);
                }
                break;
            }
        }

        if (bObjectCollisions && fDistanceAllowed > 0.0f)
        {
            Asura_Physics_Broadphase_Query xBroadphaseQuery;
            xBroadphaseQuery.MakeQuery(xBoundingBox, xInput.GetCollideWithStaticObjects(), xInput.GetCollideWithExternalControlObjects(), xInput.GetCollideWithActorObjects(), xInput.GetCollideWithDynamicObjects());

            Asura_OBB xMovementOBB = xInput.GetOBB();
            xMovementOBB.SetCentre(m_xEndPosition + xInput.GetOBB().GetCentre());
            Asura_AVector3 xRelativeVelocity = xDirection * fDistanceAllowed;
            Asura_Physics_MPR_Body xBody1(xInput, xCentreEndPosition, xCentreEndPosition + xRelativeVelocity);

            float fTimeToImpact = 1.0f;
            Asura_Physics_RigidBodyInstance *pxObstacleHit = NULL;

            for (const Asura_Physics_Broadphase_Entry *pxEntry = xBroadphaseQuery.GetFirstEntry(); pxEntry != NULL; pxEntry = pxEntry->GetNextEntry())
            {
                Asura_Physics_RigidBodyInstance *pxObstacle = pxEntry->GetInstance();
                if ((xInput.GetCollisionGroupsToCollideWIth() & pxObstacle->GetCollisionGroups()) == 0)
                {
                    continue;
                }
                if ((xInput.GetCollisionGroups() & pxObstacle->GetCollisionGroupsToCollideWith()) == 0)
                {
                    continue;
                }
                if (pxObstacle->GetHandle() == xInput.GetHandleToIgnore() || pxObstacle->GetHandle() == xInput.GetSecondHandleToIgnore())
                {
                    continue;
                }
                if (pxObstacle->GetDefinition() == NULL)
                {
                    continue;
                }

                switch (pxObstacle->GetCollisionProxy())
                {
                default:
                    {
                        Asura_AVector3 xNormal;
                        if (xInput.GetCollisionProxy() == Asura_Physics_MovementQuery::ASURA_PMQCP_OBB)
                        {
                            Asura_OBB xObstacleOBB(pxObstacle->GetHalfExtents(), pxObstacle->GetCentreOfMass(), pxObstacle->GetOrientation());
                            float fNewTimeToImpact = fTimeToImpact;
                            if (Asura_Physics_CCD::FindTimeOfIntersection_SweptOBBVsOBB(xMovementOBB, xObstacleOBB, xRelativeVelocity, fNewTimeToImpact, xNormal, false))
                            {
                                if (!bCheckVelocityVsNormal || (xDirection * xNormal) <= 0.0f)
                                {
                                    fTimeToImpact = fNewTimeToImpact;
                                    uLastCollisionFaceID = 0xFFFFFFFF;
                                    pxObstacleHit = pxObstacle;
                                    m_xLastCollisionNormal = xNormal;
                                    m_xLastCollisionNormal.Normalise();
                                    m_iLastCollidedObjectHandle = pxObstacle->GetHandle();
                                }
                            }
                        }
                        else
                        {
                            Asura_Physics_MPR_Body xBody2(pxObstacle, pxObstacle->GetCentreOfMass(), pxObstacle->GetCentreOfMass());
                            float fRewindTime;
                            bool bIntersect = Asura_Physics_CCD::Swept_MPR_Test_BinarySearch(xBody1, xBody2, xNormal, fRewindTime);
                            if (bIntersect)
                            {
                                if (bCheckVelocityVsNormal && (xDirection * xNormal) > 0.0f)
                                {
                                    bIntersect = false;
                                }
                                else if (fRewindTime == 1.0f)
                                {
                                    fTimeToImpact = 0.0f;
                                }
                                else
                                {
                                    float fTime = 1.0f - fRewindTime;
                                    if (fTime < fTimeToImpact)
                                    {
                                        fTimeToImpact = fTime;
                                    }
                                    else
                                    {
                                        bIntersect = false;
                                    }
                                }
                            }
                            if (bIntersect)
                            {
                                uLastCollisionFaceID = 0xFFFFFFFF;
                                pxObstacleHit = pxObstacle;
                                m_xLastCollisionNormal = xNormal;
                                m_xLastCollisionNormal.Normalise();
                                m_iLastCollidedObjectHandle = pxObstacle->GetHandle();
                            }
                        }
                    }
                    break;
                case Asura_Physics_RigidBodyInstance::COLLISION_PROXY_POLYGONAL:
                    {
                        const Asura_CollisionMesh *pxMesh = pxObstacle->GetDefinition()->GetCollisionMesh();
                        if (pxMesh == NULL)
                        {



























































                        ASURA_ASSERTF(false, "Polygonal Proxy\tobject has no collision\tmesh - associated Guid is %d", pxObstacle->GetAssociatedEntityGuid());
                        }
                        else
                        {
                            unsigned short usFlagsOfHitPoly = 0;
                            Asura_Physics_CollisionMesh_Iterator xTriIterator(pxMesh);
                            Asura_Physics_Tri xTri;
                            for (xTriIterator.AccessFirstTri(); xTriIterator.GetCurrentTri(xTri); xTriIterator.AccessNextTri())
                            {
                                xTri.Transform(pxObstacle->GetOrientation(), pxObstacle->GetRenderingPosition());
                                unsigned int uFirstPlane = 0;
                                Asura_AVector3 xAxisUsed;
                                bool bHitEdge = false;
                                float fHitTime;
                                if (xInput.GetCollisionProxy() == Asura_Physics_MovementQuery::ASURA_PMQCP_OBB)
                                {
                                    fHitTime = Asura_Physics_CCD::FindTimeOfIntersection_SweptOBBVsTri(xMovementOBB, xRelativeVelocity, xTri, xAxisUsed, uFirstPlane, bHitEdge, bCheckVelocityVsNormal);
                                }
                                else
                                {
                                    Asura_Physics_MPR_Body xBody2(&xTri);
                                    float fRewindTime;
                                    float fPenetration;
                                    bool bIntersect = Asura_Physics_CCD::Swept_MPR_Test(xBody1, xBody2, xAxisUsed, fRewindTime, fPenetration);
                                    const float fEpsilon = -0.0001f;
                                    if (bIntersect && (!bCheckVelocityVsNormal || (xDirection * xAxisUsed) < fEpsilon))
                                    {
                                        fHitTime = 1.0f - fRewindTime;
                                    }
                                    else
                                    {
                                        fHitTime = 2.0f;
                                    }
                                }

                                if (fHitTime <= 0.0f)
                                {
                                    fTimeToImpact = -1.0f;
                                    bStuck = true;
                                    m_iLastCollidedObjectHandle = pxObstacle->GetHandle();
                                    xTri.GetNormal(m_xLastCollisionNormal);
                                    usFlagsOfHitPoly = xTriIterator.GetFlagsOfCurrentTri();
                                    break;
                                }
                                else if (fHitTime < fTimeToImpact || (fHitTime == fTimeToImpact && (xAxisUsed * xVelocity) < (m_xLastCollisionNormal * xVelocity)))
                                {
                                    fTimeToImpact = fHitTime;
                                    m_xLastCollisionNormal = xAxisUsed;
                                    usFlagsOfHitPoly = xTriIterator.GetFlagsOfCurrentTri();
                                    pxObstacleHit = pxObstacle;
                                    m_iLastCollidedObjectHandle = pxObstacle->GetHandle();
                                }
                            }
                            m_uLastCollisionFaceFlags = usFlagsOfHitPoly;
                        }
                    }
                    break;
                }
            }

            if (fTimeToImpact < 0.0f)
            {
                fDistanceAllowed = 0.0f;
            }
            else if (fTimeToImpact < 1.0f)
            {
                fDistanceAllowed = Asura_Maths::Max<float>(fTimeToImpact * fDistanceAllowed - fAXIALLYALIGNED_DIST_THRESHOLD, 0.0f);



















            ASURA_ASSERT(pxObstacleHit, "Code bug:\tnull pointer");
            }

            if (pxObstacleHit != NULL && Asura_Physics_System::GetDisplayMovementQueries())
            {
                Asura_OBB xOBB(pxObstacleHit->GetHalfExtents(), pxObstacleHit->GetCentreOfMass(), pxObstacleHit->GetOrientation());
                Asura_Primitive_Render::DrawOBBWorld(xOBB, uDebugInfoColourOutput);
            }
        }

        if (bStuck)
        {
            break;
        }

        if (fDistanceAllowed > 0.0f)
        {
            Asura_AVector3 xAllowedDisplacement = xDirection * fDistanceAllowed;
            m_xEndPosition += xAllowedDisplacement;
            m_xAllowedDisplacement += xAllowedDisplacement;
            fDistanceLeftToTravel -= fDistanceAllowed;
        }

        if (uLastCollisionFaceID != 0xFFFFFFFF)
        {
            m_uLastCollisionFaceFlags = Asura_Physics_Environment::GetFaceFlags(uLastCollisionFaceID);
        }

        if (xInput.GetStopAtFirstCollision())
        {
            break;
        }

        if (fDistanceLeftToTravel < 0.0001f)
        {
            break;
        }

        bCheckVelocityVsNormal = true;
        const float fLastCollisionNormalY = m_xLastCollisionNormal.GetY();
        if ((fLastCollisionNormalY < -fVERTICAL_BOUNDARY || (m_uLastCollisionFaceFlags & 0x10) != 0)
            && xInput.GetDisplacement().GetX() == 0.0f && xInput.GetDisplacement().GetZ() == 0.0f)
        {
            break;
        }

        if (fLastCollisionNormalY < fVERTICAL_BOUNDARY && fLastCollisionNormalY > -fVERTICAL_BOUNDARY && (m_uLastCollisionFaceFlags & 0x10) != 0)
        {
            xDirection.SetY(-30.0f);
            xDirection.Normalise();
        }

        const float fDot = (-xDirection) * m_xLastCollisionNormal;
        if (fDot > 0.0f)
        {
            xDirection += m_xLastCollisionNormal * fDot * 1.01f;
        }

        const float fMagnitude = xDirection.NormaliseReturningMagnitude();
        if (fMagnitude < 0.1f)
        {
            break;
        }
    }

    if (Asura_Physics_System::GetDisplayMovementQueries())
    {
        Asura_Primitive_Render::DrawArrowWorld(Asura_Vector_3(xInput.GetStartPosition()), Asura_Vector_3(m_xEndPosition), uDebugInfoColourOutput, 0.125f, 0.125f);
        Asura_Primitive_Render::SetRenderParams(0.0f, 0, true);
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_VehicleQuery::Asura_Physics_VehicleQuery is line 743, but line 747 is the first free one
// match: 0x010F7510
// Asura_Physics_VehicleQuery::Asura_Physics_VehicleQuery
Asura_Physics_VehicleQuery::Asura_Physics_VehicleQuery(const Asura_AVector3 &xStartPosition, const Asura_AVector3 &xDisplacement, const Asura_OBB &xOBB, Asura_Physics_MovementQuery::ASURA_PMQ_COLLISION_PROXY eCollisionProxy, const Asura_Physics_EnvironmentCache &xEnvironmentCache, unsigned int uCollisionGroups, unsigned int uCollisionGroupsToCollideWith)
    : Asura_Physics_MovementQuery(xStartPosition, xDisplacement, xOBB, eCollisionProxy, 4, true, true, false, false, true, false, uCollisionGroups, uCollisionGroupsToCollideWith), m_xEnvironmentCache(xEnvironmentCache)
{
} // pdbx: the closing brace's line entry is line 744
// pdbx: overlap: the first line entry of Asura_Physics_VehicleQuery::AdjustOrientation is line 750, but line 754 is the first free one
// match: 0x010F75B0
// Asura_Physics_VehicleQuery::AdjustOrientation
void Asura_Physics_VehicleQuery::AdjustOrientation(Asura_AMatrix3x3 &xOrientation, const Asura_Euler_3 &xEulerDelta, const Asura_AVector3 &xCentreOfMassOffset)
{
    Asura_AVector3 xCOM0 = xCentreOfMassOffset * xOrientation;
    Asura_Matrix_3x3 xDeltaMat;
    xEulerDelta.ToMatrix(xDeltaMat);
    Asura_AMatrix3x3 xDeltaMatrix(xDeltaMat);
    xOrientation = xDeltaMatrix * xOrientation;
    m_xOBB.SetOrientation(xOrientation);
    Asura_AVector3 xCOM1 = xCentreOfMassOffset * xOrientation;

    Asura_AVector3 xDeltaCOM = xCOM0 - xCOM1;
    m_xOBB.SetCentre(xDeltaCOM);
}






















































// match: 0x010F7940
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (16 bytes differ, all [ebp-0x764..-0x820] temp slots; same relocations)
Asura_Physics_VehicleQuery_Results::Asura_Physics_VehicleQuery_Results(const Asura_Physics_VehicleQuery &xInput)
    : m_fDistanceAllowed(0.0f)
{
    m_xEndPosition = xInput.GetStartPosition();
    m_xLastCollisionNormal.Zero();

    Asura_AVector3 xDirection = xInput.GetDisplacement();
    if (xDirection.ApproximatelyEquals(Asura_Maths::ZeroAVector3, 0.000001f))
    {
        return;
    }

    const Asura_Physics_EnvironmentCache &xEnvironmentCache = xInput.GetEnvCache();
    float fDistanceLeftToTravel = xDirection.NormaliseReturningMagnitude();
    bool bCheckVelocityVsNormal = xInput.GetIgnoreInitialOverlapIfMovingAway();

    const bool bEnvironmentCollisions = xInput.GetCollideWithEnvironment();
    const bool bObjectCollisions = xInput.GetCollideWithStaticObjects() || xInput.GetCollideWithExternalControlObjects() || xInput.GetCollideWithActorObjects() || xInput.GetCollideWithDynamicObjects();
    const unsigned int uDebugInfoColourInput = 0x4F00FFFF;
    const unsigned int uDebugInfoColourOutput = 0xFFFF0000;

    if (Asura_Physics_System::GetDisplayVehicleQueries())
    {
        if (!Asura_Primitive_Render::IsActive())
        {
            ASURA_OUTPUT_TO_DEBUGGER("Physics.RenderVehicleQueries: Primitive rendering is not enabled.\n");
        }
        Asura_Primitive_Render::SetRenderParams(1.0f, 0xDDA266B0, true);
        Asura_OBB xDebugBB = xInput.GetOBB();
        xDebugBB.SetCentre(xInput.GetStartPosition() + xDebugBB.GetCentre());
        Asura_Primitive_Render::DrawOBBWorld(xDebugBB, uDebugInfoColourInput);
    }

    unsigned int uLastCollisionFaceID = 0xFFFFFFFF;
    bool bStuck = false;

    Asura_AVector3 xVelocity = xDirection * fDistanceLeftToTravel;
    Asura_AVector3 xCentreEndPosition = m_xEndPosition + xInput.GetOBB().GetCentre();

    float fDistanceAllowed = fDistanceLeftToTravel;
    if (bEnvironmentCollisions)
    {
        switch (xInput.GetCollisionProxy())
        {
        case Asura_Physics_MovementQuery::ASURA_PMQCP_OBB:
        default:
            {
                float fTimeToImpact = 1.0f;
                if (xEnvironmentCache.GetFaceList() != NULL)
                {
                    Asura_OBB xMovementOBB = xInput.GetOBB();
                    xMovementOBB.SetCentre(xCentreEndPosition);
                    for (Asura_Physics_EnvironmentCache_Face *pxFace = xEnvironmentCache.GetFaceList(); pxFace != NULL; pxFace = pxFace->m_pxNext)
                    {
                        Asura_Physics_Tri xTri(pxFace->m_uFaceID);
                        Asura_AVector3 xNormal;
                        bool bHitEdge;
                        float fHitTime = Asura_Physics_CCD::FindTimeOfIntersection_SweptOBBVsTri(xMovementOBB, xVelocity, xTri, xNormal, pxFace->m_uLastSeparationPlane, bHitEdge, bCheckVelocityVsNormal);
                        if (fHitTime < -0.1f)
                        {
                            xTri.GetNormal(m_xLastCollisionNormal);
                            return;
                        }
                        if (fHitTime < fTimeToImpact)
                        {
                            fTimeToImpact = fHitTime;
                            uLastCollisionFaceID = pxFace->m_uFaceID;
                            m_xLastCollisionNormal = xNormal;
                        }
                        if (fTimeToImpact == 0.0f)
                        {
                            break;
                        }
                    }
                }
                if (fTimeToImpact < 1.0f)
                {
                    fDistanceAllowed = Asura_Maths::Max<float>(fTimeToImpact * fDistanceLeftToTravel - fAXIALLYALIGNED_DIST_THRESHOLD, 0.0f);
                }
                else
                {
                    fDistanceAllowed = fDistanceLeftToTravel;
                }
            }
            break;

        case Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE:
        case Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERESTACK:
            {
                Asura_OBB xMovementOBB = xInput.GetOBB();
                xMovementOBB.SetCentre(xCentreEndPosition);
                bool bSphereStack = (xInput.GetCollisionProxy() == Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERESTACK);
                Asura_Physics_SphereGroup xSphereStack(xMovementOBB, bSphereStack);
                bool bHitEdge;
                fDistanceAllowed = xSphereStack.SweptSpheresVsEnvironment(xDirection, fDistanceLeftToTravel, xEnvironmentCache, m_xLastCollisionNormal, uLastCollisionFaceID, bHitEdge);
            }
            break;
        }
    }

    if (bObjectCollisions && fDistanceAllowed > 0.0f)
    {
        const Asura_Bounding_Box &xBoundingBox = xInput.GetEnvCache().GetCacheBoundingBox();
        Asura_Physics_Broadphase_Query xBroadphaseQuery;
        xBroadphaseQuery.MakeQuery(xBoundingBox, xInput.GetCollideWithStaticObjects(), xInput.GetCollideWithExternalControlObjects(), xInput.GetCollideWithActorObjects(), xInput.GetCollideWithDynamicObjects());

        Asura_OBB xMovementOBB = xInput.GetOBB();
        xMovementOBB.SetCentre(xCentreEndPosition);
        Asura_AVector3 xRelativeVelocity = xDirection * fDistanceAllowed;
        Asura_Physics_MPR_Body xBody1(xInput, xCentreEndPosition, xCentreEndPosition + xRelativeVelocity);

        float fTimeToImpact = 1.0f;
        Asura_Physics_RigidBodyInstance *pxObstacleHit = NULL;

        for (const Asura_Physics_Broadphase_Entry *pxEntry = xBroadphaseQuery.GetFirstEntry(); pxEntry != NULL; pxEntry = pxEntry->GetNextEntry())
        {
            Asura_Physics_RigidBodyInstance *pxObstacle = pxEntry->GetInstance();
            if ((xInput.GetCollisionGroupsToCollideWIth() & pxObstacle->GetCollisionGroups()) == 0)
            {
                continue;
            }
            if ((xInput.GetCollisionGroups() & pxObstacle->GetCollisionGroupsToCollideWith()) == 0)
            {
                continue;
            }
            if (pxObstacle->GetHandle() == xInput.GetHandleToIgnore() || pxObstacle->GetHandle() == xInput.GetSecondHandleToIgnore())
            {
                continue;
            }
            if (pxObstacle->GetDefinition() == NULL)
            {
                continue;
            }

            switch (pxObstacle->GetCollisionProxy())
            {
            default:
                {
                    Asura_AVector3 xNormal;
                    if (xInput.GetCollisionProxy() == Asura_Physics_MovementQuery::ASURA_PMQCP_OBB)
                    {
                        Asura_OBB xObstacleOBB(pxObstacle->GetHalfExtents(), pxObstacle->GetCentreOfMass(), pxObstacle->GetOrientation());
                        float fNewTimeToImpact = fTimeToImpact;
                        if (Asura_Physics_CCD::FindTimeOfIntersection_SweptOBBVsOBB(xMovementOBB, xObstacleOBB, xRelativeVelocity, fNewTimeToImpact, xNormal, false))
                        {
                            if (!bCheckVelocityVsNormal || (xDirection * xNormal) <= 0.0f)
                            {
                                fTimeToImpact = fNewTimeToImpact;
                                uLastCollisionFaceID = 0xFFFFFFFF;
                                pxObstacleHit = pxObstacle;
                                m_xLastCollisionNormal = xNormal;
                                m_xLastCollisionNormal.Normalise();
                            }
                        }
                    }
                    else
                    {
                        Asura_Physics_MPR_Body xBody2(pxObstacle, pxObstacle->GetCentreOfMass(), pxObstacle->GetCentreOfMass());
                        float fRewindTime;
                        bool bIntersect = Asura_Physics_CCD::Swept_MPR_Test_BinarySearch(xBody1, xBody2, xNormal, fRewindTime);
                        if (bIntersect)
                        {
                            if (bCheckVelocityVsNormal && (xDirection * xNormal) > 0.0f)
                            {
                                bIntersect = false;
                            }
                            else if (fRewindTime == 1.0f)
                            {
                                fTimeToImpact = 0.0f;
                            }
                            else
                            {
                                float fTime = 1.0f - fRewindTime;
                                if (fTime < fTimeToImpact)
                                {
                                    fTimeToImpact = fTime;
                                }
                                else
                                {
                                    bIntersect = false;
                                }
                            }
                        }
                        if (bIntersect)
                        {
                            uLastCollisionFaceID = 0xFFFFFFFF;
                            pxObstacleHit = pxObstacle;
                            m_xLastCollisionNormal = xNormal;
                            m_xLastCollisionNormal.Normalise();
                        }
                    }
                }
                break;
            case Asura_Physics_RigidBodyInstance::COLLISION_PROXY_POLYGONAL:
                {
                    const Asura_CollisionMesh *pxMesh = pxObstacle->GetDefinition()->GetCollisionMesh();
                    if (pxMesh == NULL)
                    {































































                        ASURA_ASSERTF(false, "Polygonal Proxy\tobject has no collision\tmesh - associated Guid is %d", pxObstacle->GetAssociatedEntityGuid());
                    }
                    else
                    {
                        unsigned short usFlagsOfHitPoly = 0;
                        Asura_Physics_CollisionMesh_Iterator xTriIterator(pxMesh);
                        Asura_Physics_Tri xTri;
                        for (xTriIterator.AccessFirstTri(); xTriIterator.GetCurrentTri(xTri); xTriIterator.AccessNextTri())
                        {
                            xTri.Transform(pxObstacle->GetOrientation(), pxObstacle->GetRenderingPosition());
                            unsigned int uFirstPlane = 0;
                            Asura_AVector3 xAxisUsed;
                            bool bHitEdge = false;
                            float fHitTime;
                            if (xInput.GetCollisionProxy() == Asura_Physics_MovementQuery::ASURA_PMQCP_OBB)
                            {
                                fHitTime = Asura_Physics_CCD::FindTimeOfIntersection_SweptOBBVsTri(xMovementOBB, xRelativeVelocity, xTri, xAxisUsed, uFirstPlane, bHitEdge, bCheckVelocityVsNormal);
                            }
                            else
                            {
                                Asura_Physics_MPR_Body xBody2(&xTri);
                                float fRewindTime;
                                float fPenetration;
                                bool bIntersect = Asura_Physics_CCD::Swept_MPR_Test(xBody1, xBody2, xAxisUsed, fRewindTime, fPenetration);
                                const float fEpsilon = -0.0001f;
                                if (bIntersect && (!bCheckVelocityVsNormal || (xDirection * xAxisUsed) < fEpsilon))
                                {
                                    fHitTime = 1.0f - fRewindTime;
                                }
                                else
                                {
                                    fHitTime = 2.0f;
                                }
                            }

                            if (fHitTime <= 0.0f)
                            {
                                fTimeToImpact = -1.0f;
                                bStuck = true;
                                xTri.GetNormal(m_xLastCollisionNormal);
                                break;
                            }
                            else if (fHitTime < fTimeToImpact || (fHitTime == fTimeToImpact && (xAxisUsed * xVelocity) < (m_xLastCollisionNormal * xVelocity)))
                            {
                                fTimeToImpact = fHitTime;
                                m_xLastCollisionNormal = xAxisUsed;
                                usFlagsOfHitPoly = xTriIterator.GetFlagsOfCurrentTri();
                                pxObstacleHit = pxObstacle;
                            }
                        }
                    }
                }
                break;
            }
        }

        if (fTimeToImpact < 0.0f)
        {
            fDistanceAllowed = 0.0f;
        }
        else if (fTimeToImpact < 1.0f)
        {
            fDistanceAllowed = Asura_Maths::Max<float>(fTimeToImpact * fDistanceAllowed - fAXIALLYALIGNED_DIST_THRESHOLD, 0.0f);





















            ASURA_ASSERT(pxObstacleHit, "Code bug:\tnull pointer");
        }

        if (pxObstacleHit != NULL && Asura_Physics_System::GetDisplayVehicleQueries())
        {
            Asura_OBB xOBB(pxObstacleHit->GetHalfExtents(), pxObstacleHit->GetCentreOfMass(), pxObstacleHit->GetOrientation());
            Asura_Primitive_Render::DrawOBBWorld(xOBB, uDebugInfoColourOutput);
        }
    }

    if (!bStuck)
    {
        if (fDistanceAllowed > 0.0f)
        {
            Asura_AVector3 xAllowedDisplacement = xDirection * fDistanceAllowed;
            m_xEndPosition += xAllowedDisplacement;
        }
        m_fDistanceAllowed = fDistanceAllowed;
    }

    if (Asura_Physics_System::GetDisplayVehicleQueries())
    {
        Asura_Primitive_Render::DrawArrowWorld(Asura_Vector_3(xInput.GetStartPosition()), Asura_Vector_3(m_xEndPosition), uDebugInfoColourOutput, 0.125f, 0.125f);
        Asura_Primitive_Render::SetRenderParams(0.0f, 0, true);
    }
}
