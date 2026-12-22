#include "Actor/Sniper2_Actor_PhysicsObjectHandler.h"
#include "Animation/Asura_Animation_BlendError_LogEntry.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_PlatformMaths.h"
#include "Core/Asura_Timers.h"
#include "Core/Maths/Asura_Interpolator.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Settings.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/Asura_PosAndOriInterpolator.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Network/Sniper2_Player.h"
#include "Mesh/Asura_CollisionMesh.h"
#include "Network/Asura_Network.h"
#include "Physics/Asura_Physics_Broadphase.h"
#include "Physics/Asura_Physics_CollisionReport.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "Physics/Asura_Physics.h"
#include "Animation/Asura_AnimationBlend.h"
// data: 0x01A08B14
static const float fASURA_PHYSICS_GRAVITY = 10.0f;
// data: 0x01A08B20
static const float fSNIPER2_INTERSECTION_TOLERANCE = 0.01f;


// data: 0x01A39AA4
static float dbg_fActorOnGroundLOSDistance = 0.1f;
// data: 0x01A39AA8
static float dbg_fLastReorientationDuration = 0.125f;
// data: 0x01A39AAC
static float dbg_fMaxClampedTimeStep = 0.05f;
// data: 0x01A39AB0
static float fSNIPER2_MOVE_PLAYER_JUMPFACTOR_XZ = 8.0f;
// data: 0x01A39AB4
static float fSNIPER2_MOVE_PLAYER_JUMPFACTOR_Y = 2.0f;


























// match: 0x01738FA0
Sniper2_Actor_PhysicsObjectHandler::Sniper2_Actor_PhysicsObjectHandler(const unsigned int uOwnerGuid, Sniper2_Actor_PhysicsObjectHandler::TYPE eType, const Asura_Collision_Object &xCollisionObject, Asura_Physics_Object::COLLISION_PROXY eCollisionProxy, const unsigned short usFlagsToIgnore)
    : m_pxPhysicsObject(NULL)
    , m_uOwnerGuid(uOwnerGuid)
    , m_usFlagsToIgnore(usFlagsToIgnore)
    , m_fReorientingTimer(0.0f)
    , m_ucExternalControlRequests(0)
    , m_ucSurfaceNormalRequests(0)
{
    Reset(eType, xCollisionObject, eCollisionProxy, usFlagsToIgnore);
    Initialise(m_pxPhysicsObject);
}











// match: 0x01739100
Sniper2_Actor_PhysicsObjectHandler::~Sniper2_Actor_PhysicsObjectHandler()
{
    Asura_Physics_Object::Destroy(m_pxPhysicsObject);
}


// match: 0x01739170
void Sniper2_Actor_PhysicsObjectHandler::Initialise(Asura_Physics_Object *pxPhysicsObject)
{
    m_pxPhysicsObject = pxPhysicsObject;

    if (m_pxPhysicsObject != NULL) {
        m_pxPhysicsObject->SetReportObjectCollisions(true);
        m_pxPhysicsObject->SetActorIsSuperSlidy(false);
    }

    m_eDefaultPhysicsObjectType = (m_pxPhysicsObject != NULL) ? m_pxPhysicsObject->GetType() : ASURA_PHYSICS_OBJECT_EXTERNALCONTROL;
    m_xOrientationPassedIntoPhysics.Identity();
}









// match: 0x01739240
void Sniper2_Actor_PhysicsObjectHandler::EnableExternalControlPhysics(Sniper2_Actor_PhysicsObjectHandler::ExternalControlRequester eRequester)
{
    ASURA_ASSERTF(eRequester < NUM_ECREQ, "Invalid external control requester (%d)\n", eRequester);
    if (!m_ucExternalControlRequests && m_pxPhysicsObject != NULL) {
        if (m_eDefaultPhysicsObjectType == NUM_ASURA_PHYSICS_OBJECT_TYPES) {
            m_eDefaultPhysicsObjectType = m_pxPhysicsObject->GetType();




            ASURA_ASSERT(m_eDefaultPhysicsObjectType != NUM_ASURA_PHYSICS_OBJECT_TYPES, "Sniper2_Actor_PhysicsObjectHandler::EnableExternalControlPhysics - bad physics object type");
        }
        m_pxPhysicsObject->ChangeType(ASURA_PHYSICS_OBJECT_EXTERNALCONTROL);
    }
    m_ucExternalControlRequests |= (1 << eRequester);
}



// match: 0x017393D0
void Sniper2_Actor_PhysicsObjectHandler::SetExtCtrlRequests(const unsigned int uRequests)
{
    ASURA_ASSERT(static_cast<u_char>(uRequests) < (1 << NUM_ECREQ), "Invalid flags set in physics external control requests!\n");
    m_ucExternalControlRequests = static_cast<unsigned char>(uRequests);
    if (m_ucExternalControlRequests && m_pxPhysicsObject != NULL) {
        if (m_eDefaultPhysicsObjectType == NUM_ASURA_PHYSICS_OBJECT_TYPES) {
            m_eDefaultPhysicsObjectType = m_pxPhysicsObject->GetType();



            ASURA_ASSERT(m_eDefaultPhysicsObjectType != NUM_ASURA_PHYSICS_OBJECT_TYPES, "Sniper2_Actor_PhysicsObjectHandler::EnableExternalControlPhysics - bad physics object type");
        }
        m_pxPhysicsObject->ChangeType(ASURA_PHYSICS_OBJECT_EXTERNALCONTROL);
    }
}







// match: 0x01739530
void Sniper2_Actor_PhysicsObjectHandler::DisableExternalControlPhysics(Sniper2_Actor_PhysicsObjectHandler::ExternalControlRequester eRequester, bool bForceStationary)
{
    ASURA_ASSERTF(eRequester < NUM_ECREQ, "Invalid external control requester (%d)\n", eRequester);
    m_ucExternalControlRequests &= ~(1 << eRequester);
    if (!m_ucExternalControlRequests && m_pxPhysicsObject != NULL) {



        ASURA_ASSERT(m_eDefaultPhysicsObjectType != NUM_ASURA_PHYSICS_OBJECT_TYPES, "Sniper2_Actor_PhysicsObjectHandler::DisableExternalControlPhysics - bad physics object type");
        m_pxPhysicsObject->ChangeType(m_eDefaultPhysicsObjectType);
        m_pxPhysicsObject->SetReportObjectCollisions(true);
        Asura_Vector_3 xCurrentVel(m_pxPhysicsObject->GetLinVelocity());
        if (m_eDefaultPhysicsObjectType == ASURA_PHYSICS_OBJECT_ACTOR) {
            float fDownValue = Asura_Maths::Max(xCurrentVel.y, 0.0f);
            xCurrentVel.y = 0.0f;
            m_pxPhysicsObject->ApplyImpulse(Asura_Vector_3(0.0f, fDownValue, 0.0f), true);
        }
        Sniper2_ClientEntity_Actor *pxOwner = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerGuid);
        if (pxOwner != NULL && pxOwner->IsVaulting() && pxOwner->IsFalling()) {
            xCurrentVel.y = Asura_Maths::Max(Asura_Timers::GetGameTimeSlice() * fASURA_PHYSICS_GRAVITY, xCurrentVel.y);
        }
        if (bForceStationary) {
            m_pxPhysicsObject->SetPosition(m_pxPhysicsObject->GetPosition());
        } else {
            m_pxPhysicsObject->SetLinVelocity(xCurrentVel);
        }
    }
}














// match: 0x017398D0
Sniper2_Actor_PhysicsObjectHandler::GROUNDTYPE Sniper2_Actor_PhysicsObjectHandler::PerformOnGroundCheck() const
{
    GROUNDTYPE eType = GT_OFF_GROUND;
    if (m_pxPhysicsObject->IsSupported()) {
        eType = GT_ON_FLOOR;
        const Asura_Physics_EnvironmentCollisionReport *pxCollision = m_pxPhysicsObject->GetEnvironmentCollisionReportList();
        while (pxCollision != NULL && eType == GT_ON_FLOOR) {
            if (pxCollision->GetPolyFlags() & 0x2000) {
                eType = GT_ON_STAIRS;
            }
            pxCollision = pxCollision->GetNextReport();
        }
    } else if (!m_pxPhysicsObject->FeelsGravity()) {
        eType = GT_ON_FLOOR;
    }
    return eType;
}








// match: 0x017399C0
Asura_Physics_Object::COLLISION_PROXY Sniper2_Actor_PhysicsObjectHandler::GetActorCollisionProxy(unsigned short usActorClassification, bool bIsPlayer)
{
    switch (usActorClassification) {
    default: {


        ASURA_ASSERT(false, "Unexpected actor classification, will use an OBB collision proxy.");
        return Asura_Physics_Object::COLLISION_PROXY_OBB;
    }
    case 32790:
    case 32791:
    case 32797:
    case 32798:
        return Asura_Physics_Object::COLLISION_PROXY_OBB;
    case 32769:
        if (bIsPlayer) {
            return Asura_Physics_Object::COLLISION_PROXY_SPHERESTACK;
        } else {
            return Asura_Physics_Object::COLLISION_PROXY_OBB;
        }
    case 32792:
        return Asura_Physics_Object::COLLISION_PROXY_OBB;
    }
}



















// match: 0x01739B10
void Sniper2_Actor_PhysicsObjectHandler::UpdateFromInterpolator(const Asura_PosAndOriInterpolator &xInterpolator)
{
    Asura_Vector_3 xCurrentPosition;
    Asura_Vector_3 xVelocity;
    Asura_Matrix_3x3 xOrientation;

    xInterpolator.GetCurrentPosition(xCurrentPosition, xVelocity);
    xInterpolator.GetCurrentOrientation(xOrientation);

    if (Sniper2_Settings::IsMultiPlayer() && Sniper2_Settings::GetExternalNetworkActive() && m_pxPhysicsObject != NULL) {
        if (!CanMoveWithoutIntersectingLocalPlayer(xCurrentPosition, xOrientation, true)) {
            if (m_pxPhysicsObject->GetCollisionProxy() == Asura_Physics_Object::COLLISION_PROXY_SPHERESTACK) {
                m_pxPhysicsObject->SetOrientation(xOrientation, false);
            }
            m_pxPhysicsObject->SetLinVelocity(xVelocity);
            return;
        }
    }
    m_pxPhysicsObject->SetPosition(xCurrentPosition);
    m_pxPhysicsObject->SetOrientation(xOrientation, false);
    m_pxPhysicsObject->SetLinVelocity(xVelocity);
}






















// match: 0x01739CE0
void Sniper2_Actor_PhysicsObjectHandler::UpdateInterpolator(Asura_PosAndOriInterpolator &xInterpolator, bool bTeleport) const
{
    const float fServerTime = Asura_Timers::GetServerAbsoluteTime();
    const unsigned int uNumPhysicsUpdates = Asura_Physics_System::GetPhysicsUpdateCount();
    if (m_uLastNumPhysicsUpdates != uNumPhysicsUpdates) {
        Asura_Vector_3 xCurrentPosition;
        Asura_Vector_3 xCurrentVelocity;
        xCurrentPosition = m_pxPhysicsObject->GetPosition();
        xCurrentVelocity = m_pxPhysicsObject->GetLinVelocity();
        if (bTeleport) {
            xInterpolator.TeleportTo(xCurrentPosition, m_pxPhysicsObject->GetOrientation());
        } else {
            Asura_Quat xCurrentOrientation;
            xCurrentOrientation.FromMatrix(m_pxPhysicsObject->GetOrientation());

            const float fPhysicsTimeLeft = Asura_Physics_System::GetTimeLeft();
            const float fDataTime = fServerTime - fPhysicsTimeLeft;

            xInterpolator.ProcessNewData(xCurrentPosition, xCurrentOrientation, fDataTime, &xCurrentVelocity);
        }

        m_uLastNumPhysicsUpdates = uNumPhysicsUpdates;
    }
}


















// match: 0x01739F60
void Sniper2_Actor_PhysicsObjectHandler::CalculateMovementUsingOrientationAndLinVelocity(const float fTimeStep, const Asura_Quat &xCurrentOrientation, const Asura_AVector3 &xCurrentLinVelocity, bool bFeelsGravity)
{
    const float fClampedTimeStep = Asura_Maths::Min(fTimeStep, dbg_fMaxClampedTimeStep);
    Asura_AVector3 xNewWSLinVelocity(xCurrentLinVelocity);


    ASURA_ASSERT((xCurrentLinVelocity.Magnitude() < 250.0f), "Suspiciously large velocity");
    if (!m_pxPhysicsObject->GetActorMoveAsVehicle()) {
        AdjustVelocityToFloor(fClampedTimeStep, xCurrentLinVelocity, xNewWSLinVelocity);



        ASURA_ASSERT((xNewWSLinVelocity.Magnitude() < 250.0f), "xNewWSLinVelocity is too large.");
    }
    m_xOrientationPassedIntoPhysics = xCurrentOrientation;
    m_pxPhysicsObject->SetOrientation(xCurrentOrientation);
    m_pxPhysicsObject->SetFeelsGravity(bFeelsGravity);
    m_pxPhysicsObject->SetLinVelocity(Asura_Vector_3(xNewWSLinVelocity));

    if (m_pxPhysicsObject->GetType() == ASURA_PHYSICS_OBJECT_EXTERNALCONTROL) {
        m_pxPhysicsObject->SetPosition(m_pxPhysicsObject->GetPosition() + Asura_Vector_3(xNewWSLinVelocity) * fClampedTimeStep);
    }
}
















// match: 0x0173A390
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Actor_PhysicsObjectHandler::CalculateMovementUsingAngAndLinVelocity(const float fTimeStep, const Asura_AVector3 &xCurrentAngVelocityAxis, const float fCurrentAngVelocityAngle, const Asura_AVector3 &xCurrentLinVelocity, bool bFeelsGravity, bool bIsAI)
{
    const float fClampedTimeStep = Asura_Maths::Min(fTimeStep, dbg_fMaxClampedTimeStep);
    const float fRotation = fCurrentAngVelocityAngle * fClampedTimeStep;
    Asura_Quat xRotation;
    xRotation.Identity();
    if (fRotation != 0.0f) {
        xRotation.FromRotation(fRotation, xCurrentAngVelocityAxis);
    }
    Asura_Quat xCurrentWSOrientation(m_pxPhysicsObject->GetOrientation());
    xCurrentWSOrientation = xCurrentWSOrientation * xRotation;
    xCurrentWSOrientation.Normalise();
    Asura_AVector3 xCurrentWSLinVelocity(xCurrentLinVelocity);
    if (bIsAI) {
        xCurrentWSLinVelocity = xCurrentWSOrientation.RotateVector(xCurrentLinVelocity);
    }
    CalculateMovementUsingOrientationAndLinVelocity(fClampedTimeStep, xCurrentWSOrientation, xCurrentWSLinVelocity, bFeelsGravity);
}















// match: 0x0173A760
void Sniper2_Actor_PhysicsObjectHandler::CalculateMovementUsingOrientationAndPosition(const float fTimeStep, const Asura_Quat &xCurrentOrientation, const Asura_AVector3 &xCurrentPosition, bool bFeelsGravity)
{

    ASURA_ASSERT(m_pxPhysicsObject->GetType() == ASURA_PHYSICS_OBJECT_EXTERNALCONTROL, "Sniper2_Actor_PhysicsObjectHandler::CalculateMovementUsingOrientationAndPosition - object should be external control");

    m_pxPhysicsObject->SetOrientation(xCurrentOrientation);
    m_xOrientationPassedIntoPhysics = xCurrentOrientation;
    m_pxPhysicsObject->SetFeelsGravity(bFeelsGravity);
    m_pxPhysicsObject->SetPosition(Asura_Vector_3(xCurrentPosition));
}








// match: 0x0173A880
void Sniper2_Actor_PhysicsObjectHandler::ResetUsingWorldSpaceOrientation(const Asura_Quat &xOrientation)
{
    m_xOrientationPassedIntoPhysics = xOrientation;
}













// match: 0x0173A8E0
void Sniper2_Actor_PhysicsObjectHandler::Reset(Sniper2_Actor_PhysicsObjectHandler::TYPE eType, const Asura_Collision_Object &xCollisionObject, Asura_Physics_Object::COLLISION_PROXY eCollisionProxy, const unsigned short usFlagsToIgnore)
{
    m_usFlagsToIgnore = usFlagsToIgnore;
    if (m_pxPhysicsObject == NULL) {
        m_pxPhysicsObject = (eType == TYPE_REMOTE_CLIENT)
            ? Asura_Physics_Object::Create(ASURA_PHYSICS_OBJECT_EXTERNALCONTROL)
            : Asura_Physics_Object::Create(ASURA_PHYSICS_OBJECT_ACTOR);
    } else {
        switch (eType) {
        case TYPE_FREE_AI:
        case TYPE_PLAYER: {
            m_pxPhysicsObject->ChangeType(ASURA_PHYSICS_OBJECT_ACTOR);
        } break;
        case TYPE_REMOTE_CLIENT: {
            m_pxPhysicsObject->ChangeType(ASURA_PHYSICS_OBJECT_EXTERNALCONTROL);
        } break;
        default: {












            ASURA_ASSERT(false, "Unexpected type for physics-object handler.");
        } break;
        }
    }

    m_eDefaultPhysicsObjectType = (m_pxPhysicsObject != NULL) ? m_pxPhysicsObject->GetType() : ASURA_PHYSICS_OBJECT_EXTERNALCONTROL;
    m_uLastNumPhysicsUpdates = 0xFFFFFFFF;

    m_pxPhysicsObject->SetIgnore(true);
    m_pxPhysicsObject->SetAxisConstraint(Asura_Physics_Object::AXIS_CONSTRAINT_Y_AXIS);
    m_pxPhysicsObject->SetCollisionObject(&xCollisionObject);
    m_pxPhysicsObject->SetCollisionProxy(eCollisionProxy);
    m_pxPhysicsObject->SetAssociatedEntityGuid(m_uOwnerGuid);
    m_pxPhysicsObject->SetActorsShouldSlideOffMe(true);
    m_pxPhysicsObject->SetFlagsOfPolysToIgnore(m_usFlagsToIgnore);

    if (eType == TYPE_REMOTE_CLIENT && Asura_Network::IsServer() && Sniper2_Settings::IsMultiPlayer()) {
        m_pxPhysicsObject->SetShouldReactToObjectCollisions(false);
    }

    m_pxPhysicsObject->SetActorSuperSlidyOnFloor(false);
}










// match: 0x0173AB60
void Sniper2_Actor_PhysicsObjectHandler::ChangeCollisionObject(const Asura_Collision_Object &xCollisionObject, Asura_Physics_Object::COLLISION_PROXY eCollisionProxy)
{
    m_pxPhysicsObject->SetCollisionObject(&xCollisionObject);
    m_pxPhysicsObject->SetCollisionProxy(eCollisionProxy);
}

// match: 0x0173ABD0
void Sniper2_Actor_PhysicsObjectHandler::SetSettingsForStance(Sniper2_ActorStance eStance)
{
    if (eStance == SNIPER2_PRONE || eStance == SNIPER2_INCAPACITATED) {
        m_pxPhysicsObject->SetActorMoveAsVehicle(true);
        m_pxPhysicsObject->SetAxisConstraint(Asura_Physics_Object::AXIS_CONSTRAINT_NONE);
        if (eStance == SNIPER2_INCAPACITATED) {
            m_pxPhysicsObject->SetCollisionGroups(16u);
        }
    } else {
        m_pxPhysicsObject->SetActorMoveAsVehicle(false);
        m_pxPhysicsObject->SetAxisConstraint(Asura_Physics_Object::AXIS_CONSTRAINT_Y_AXIS);
        m_pxPhysicsObject->SetCollisionGroups(2u);
    }
}



// match: 0x0173ACA0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Sniper2_Actor_PhysicsObjectHandler::AdjustVelocityToFloor(const float fTimeStep, const Asura_AVector3 &xInputVelocity, Asura_AVector3 &xOutputVelocity)
{
    if (m_fReorientingTimer > 0.0f) {
        m_fReorientingTimer -= fTimeStep;
    }
    xOutputVelocity = xInputVelocity;
    const Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerGuid);
    if (pxActor != NULL) {
        Asura_Vector_3 xDown(0.0f, 1.0f, 0.0f);
        Asura_LOS_InputData xLOSIn(pxActor->GetCurrentPosition() - (xDown * 0.1f), xDown, m_uOwnerGuid, 1.0f, true, pxActor->GetFlagsToIgnore());
        const Asura_LOS_OutputData *pxLOSOut = Asura_LOS::TestAgainstEnvironment(&xLOSIn);
        Asura_Vector_3 xFloorNormal;
        xFloorNormal.Zero();
        if (pxLOSOut->m_bHitEnvironment) {
            xFloorNormal = pxLOSOut->m_xNormal;
        }
        if (-xFloorNormal.GetY() > 0.642f) {
            Asura_Quat xRot;
            xRot.RotationFromAToB(-xDown, xFloorNormal);
            xOutputVelocity = xRot.RotateVector(xInputVelocity);
        }
    }
    return true;
}











// match: 0x0173AF70
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Sniper2_Actor_PhysicsObjectHandler::CanMoveWithoutIntersectingLocalPlayer(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, bool bApplyImpulseToLocalPlayer) const
{
    if (m_pxPhysicsObject == NULL) {
        return true;
    }
    const Asura_Collision_Object *pxCollision = m_pxPhysicsObject->GetCollisionObject();
    if (pxCollision == NULL) {
        return true;
    }
    const Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
    if (pxPlayer == NULL) {
        return true;
    }
    const unsigned int uPuppetGuid = pxPlayer->GetPuppetGuid();
    const bool bIsThisOBB = (m_pxPhysicsObject->GetCollisionProxy() == Asura_Physics_Object::COLLISION_PROXY_OBB);
    Asura_Bounding_Box xAABB = pxCollision->GetBoundingBox();
    Asura_OBB xThisOBB(xAABB, Asura_AVector3(xPosition), Asura_AMatrix3x3(xOrientation));
    xAABB.Displace(xPosition);
    Asura_Physics_Broadphase_Query xQuery;
    xQuery.MakeQuery(xAABB, false, false, true, false);
    for (const Asura_Physics_Broadphase_Entry *pxEntry = xQuery.GetFirstEntry(); pxEntry != NULL; pxEntry = pxEntry->GetNextEntry()) {
        Asura_Physics_RigidBodyInstance *pxRigidBody = pxEntry->GetInstance();
        if (pxRigidBody == NULL || pxRigidBody->GetAssociatedEntityGuid() != uPuppetGuid) {
            continue;
        }
        if (pxRigidBody->GetHandleToIgnore() == m_pxPhysicsObject->GetHandle()) {
            continue;
        }
        if (m_pxPhysicsObject->GetHandleToIgnore() == pxRigidBody->GetHandle()) {
            continue;
        }
        if ((pxRigidBody->GetCollisionGroups() & m_pxPhysicsObject->GetCollisionGroupsToCollideWith()) == 0) {
            continue;
        }
        if ((m_pxPhysicsObject->GetCollisionGroups() & pxRigidBody->GetCollisionGroupsToCollideWith()) == 0) {
            continue;
        }

        const bool bIsPlayerOBB = (pxRigidBody->GetCollisionProxy() == Asura_Physics_Object::COLLISION_PROXY_OBB);
        const Asura_AVector3 &xCentre = pxRigidBody->GetCentreOfMass();
        Asura_OBB xPlayerOBB(pxRigidBody->GetHalfExtents(), xCentre, pxRigidBody->GetOrientation());

        float fDistance = 0.0f;
        float fMinDistance = 1.0f;
        Asura_AVector3 xDirection;
        xDirection.Zero();
        bool bIntersect = false;

        if (!bIsPlayerOBB && !bIsThisOBB) {
            bIntersect = DoesIntersectCylinderCylinder(xThisOBB, xPlayerOBB, xDirection, fDistance, fMinDistance);
        } else {
            bIntersect = DoesIntersectOBBOBB(xThisOBB, xPlayerOBB, xDirection, fDistance, fMinDistance);
        }

        return !bIntersect;
    }
    return true;
}












































































// match: 0x0173B610
bool Sniper2_Actor_PhysicsObjectHandler::DoesIntersectCylinderCylinder(const Asura_OBB &xOBB0, const Asura_OBB &xOBB1, Asura_AVector3 &xDirection, float &fDistance, float &fMinDistance) const
{
    float fRadius0 = 1.0f;
    Asura_AVector3 xCentre0 = xOBB0.GetCentre();
    Asura_AVector3 xAxis0;
    xOBB0.GetPrimaryAxisAndItsRadius(xAxis0, fRadius0);
    const float fHalfHeight0 = xAxis0.NormaliseReturningMagnitude();
    const float fMinY0 = xCentre0.GetY() - fHalfHeight0;
    const float fMaxY0 = xCentre0.GetY() + fHalfHeight0;

    float fRadius1 = 1.0f;
    Asura_AVector3 xCentre1 = xOBB1.GetCentre();
    Asura_AVector3 xAxis1;
    xOBB1.GetPrimaryAxisAndItsRadius(xAxis1, fRadius1);
    const float fHalfHeight1 = xAxis1.NormaliseReturningMagnitude();
    const float fMinY1 = xCentre1.GetY() - fHalfHeight1;
    const float fMaxY1 = xCentre1.GetY() + fHalfHeight1;

    xDirection = xCentre1 - xCentre0;
    xDirection.SetY(0.0f);
    fDistance = 0.0f;
    fMinDistance = fRadius0 + fRadius1 + fSNIPER2_INTERSECTION_TOLERANCE;
    if (fMinY0 > fMaxY1 || fMinY1 > fMaxY0) {
        return false;
    }
    fDistance = xDirection.NormaliseReturningMagnitude();
    if (fMinDistance > fDistance) {
        return true;
    }
    return false;
}















// match: 0x0173B920
bool Sniper2_Actor_PhysicsObjectHandler::DoesIntersectOBBOBB(const Asura_OBB &xOBB0, const Asura_OBB &xOBB1, Asura_AVector3 &xDirection, float &fDistance, float &fMinDistance) const
{
    const bool bIntersect = xOBB0.Intersects(xOBB1);
    if (bIntersect) {
        xDirection = xOBB1.GetCentre() - xOBB0.GetCentre();
        fDistance = xDirection.NormaliseReturningMagnitude();
        fMinDistance = xOBB0.GetMinimumHalfExtent() + xOBB1.GetMinimumHalfExtent();
    }
    return bIntersect;
}
