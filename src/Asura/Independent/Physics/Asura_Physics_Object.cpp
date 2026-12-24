#include "Physics/Asura_Physics_Object.h"
#include "Physics/Asura_Physics.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "Physics/Asura_Physics_RigidBodyDefinition.h"
#include "Physics/Asura_Physics_Broadphase.h"
#include "Core/Asura_MempoolFactory_Template.h"
#include "Core/Asura_Maths.h"
#include "Dynamics/Asura_Collision_Object.h"

#define ASURA_PHYSICS_OBJECT_SUSPICIOUS_VELOCITY_THRESHOLD 250.0f

// data: 0x01BD1638
static unsigned short (__cdecl *g_pfnDefaultFlagsOfPolysToIgnoreCallback)() = NULL;

















// data: 0x01BD16B8
Asura_MempoolFactory_Template<Asura_Physics_Object> Asura_Physics_Object::s_xFactory(16);
// match: 0x010F8FF0
void Asura_Physics_Object::Reset()
{
    s_xFactory.Reset();
}

// match: 0x010F9040
void Asura_Physics_Object::SetDefaultFlagsOfPolysToIgnoreCallback(unsigned short (__cdecl *pfnCallback)())
{
    g_pfnDefaultFlagsOfPolysToIgnoreCallback = pfnCallback;
}

// match: 0x010F9080
Asura_Physics_Object *Asura_Physics_Object::Create(ASURA_PHYSICS_OBJECT_TYPE eType)
{
    int iHandle = s_xFactory.CreateInstance();

    if (iHandle == -1) return NULL;

    Asura_Physics_Object *pxNewObject = s_xFactory.GetInstancePointer(iHandle);

    pxNewObject->m_eType = eType;
    pxNewObject->m_iHandle = iHandle;
    pxNewObject->m_pxCollisionObject = NULL;

    switch (eType)
    {
    case ASURA_PHYSICS_OBJECT_ACTOR:
        {
            pxNewObject->m_iRigidBodyHandle = Asura_Physics_RigidBodyInstance::CreateDynamicInstance();

            Asura_Physics_RigidBodyInstance *pxInstance = Asura_Physics_RigidBodyInstance::GetInstancePointer(pxNewObject->m_iRigidBodyHandle);

            pxInstance->m_bAxiallyAligned = 1;
            pxInstance->m_bActor = 1;


            pxInstance->m_fFriction = 0.0f;
            break;
        }
    case ASURA_PHYSICS_OBJECT_DYNAMIC:
        {
            pxNewObject->m_iRigidBodyHandle = Asura_Physics_RigidBodyInstance::CreateDynamicInstance();
            break;
        }
    case ASURA_PHYSICS_OBJECT_EXTERNALCONTROL:
        {
            pxNewObject->m_iRigidBodyHandle = Asura_Physics_RigidBodyInstance::CreateExternallyControlledInstance();
            break;
        }
    case ASURA_PHYSICS_OBJECT_STATIC:
        {
            pxNewObject->m_iRigidBodyHandle = Asura_Physics_RigidBodyInstance::CreateStaticInstance();
            break;
        }

    default:
        {
            pxNewObject->m_iRigidBodyHandle = -1;
            break;
        }
    }

    if (pxNewObject->m_iRigidBodyHandle != -1)
    {
        pxNewObject->m_pxRigidBodyInstance = Asura_Physics_RigidBodyInstance::GetInstancePointer(pxNewObject->m_iRigidBodyHandle);


    } else
    {
        pxNewObject->m_pxRigidBodyInstance = NULL;
    }

    ASURA_ASSERT(pxNewObject->m_pxRigidBodyInstance, "Fatal Error: Unable to allocate a rigid body!");





    ASURA_ASSERT(pxNewObject->m_iRigidBodyHandle == pxNewObject->m_pxRigidBodyInstance->GetHandle(), "Handle Mismatch!");

    pxNewObject->SetIgnore(false);

    pxNewObject->SetPosition(Asura_Maths::ZeroVector3);
    pxNewObject->SetOrientation(Asura_Maths::IdentityMatrix3x3, false);








    if (g_pfnDefaultFlagsOfPolysToIgnoreCallback != NULL)
    {
        pxNewObject->SetFlagsOfPolysToIgnore(g_pfnDefaultFlagsOfPolysToIgnoreCallback());
    }


    return pxNewObject;
}
// match: 0x010F9420
void Asura_Physics_Object::ChangeType(ASURA_PHYSICS_OBJECT_TYPE eType)
{
    if (m_eType == eType)
    {
        return;
    }

    bool bStaticsChanged = (m_eType == ASURA_PHYSICS_OBJECT_STATIC) || (eType == ASURA_PHYSICS_OBJECT_STATIC);

    m_eType = eType;

    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");


    m_pxRigidBodyInstance->m_bActor = (eType == ASURA_PHYSICS_OBJECT_ACTOR);
    m_pxRigidBodyInstance->m_bStatic = (eType == ASURA_PHYSICS_OBJECT_STATIC);
    m_pxRigidBodyInstance->m_bExternallyControlled = (eType == ASURA_PHYSICS_OBJECT_EXTERNALCONTROL);





    m_pxRigidBodyInstance->SetIsland(NULL);

    m_pxRigidBodyInstance->FlushCachedData();
    m_pxRigidBodyInstance->m_xJumpVelocity.Zero();

    m_pxRigidBodyInstance->RemoveFromCurrentList();

    switch (eType)
    {
    case ASURA_PHYSICS_OBJECT_ACTOR:
    case ASURA_PHYSICS_OBJECT_DYNAMIC:
    default:
        {
            m_pxRigidBodyInstance->AddToList(&Asura_Physics_RigidBodyInstance::GetDynamicList());



            if (m_pxRigidBodyInstance->GetInvMass(true) == 0.0f)
            {
                m_pxRigidBodyInstance->SetInvMass(1.0f);
            }

            m_pxRigidBodyInstance->WakeUp();
            break;
        }
    case ASURA_PHYSICS_OBJECT_EXTERNALCONTROL:
        {
            m_pxRigidBodyInstance->AddToList(&Asura_Physics_RigidBodyInstance::GetExternallyControlledList());





            m_pxRigidBodyInstance->WakeUp();
            break;
        }
    case ASURA_PHYSICS_OBJECT_STATIC:
        {
            m_pxRigidBodyInstance->AddToList(&Asura_Physics_RigidBodyInstance::GetStaticList());



            m_pxRigidBodyInstance->m_bAsleep = 1;
            break;
        }
    }


    m_pxRigidBodyInstance->CalculateInvInertiaTensorDiagonal();

    if (bStaticsChanged) Asura_Physics_Broadphase_System::NotifyOfChangeToStaticObjects();

    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
}

// match: 0x010F99E0
void Asura_Physics_Object::Destroy(Asura_Physics_Object *pxObject)
{
    if (pxObject == NULL) {
        return;
    }
    if (pxObject->m_iRigidBodyHandle != -1) {
        Asura_Physics_RigidBodyInstance::Destroy(pxObject->m_iRigidBodyHandle);
    }
    s_xFactory.DestroyInstance(pxObject->m_iHandle);
}







// match: 0x010F9A60
const Asura_Vector_3 &Asura_Physics_Object::GetPosition() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_xPosition = m_pxRigidBodyInstance->GetRenderingPosition();
    return m_xPosition;
}


// match: 0x010F9B30
const Asura_Matrix_3x3 &Asura_Physics_Object::GetOrientation() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    if (m_pxRigidBodyInstance->m_bAxiallyAligned) {
        return m_xOrientation;
    } else {
        m_pxRigidBodyInstance->GetOrientation().ToMat3(m_xOrientation);
        return m_xOrientation;
    }
}




// match: 0x010F9C30
const Asura_Vector_3 &Asura_Physics_Object::GetLinImpulse() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    static Asura_Vector_3 xVel;
    xVel = m_pxRigidBodyInstance->GetCentreOfMass() - m_pxRigidBodyInstance->GetPreviousCentreOfMass();
    xVel /= Asura_Physics_System::GetTimeSlice();
    const float fGameTimeScale = Asura_Physics_System::GetGameTimeScale();
    if (fGameTimeScale != 0.0f) {
        xVel /= fGameTimeScale;
    }
    return xVel;
}








// match: 0x010F9DE0
const Asura_Bounding_Box &Asura_Physics_Object::GetBoundingBox() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->m_xBoundingBox;
}

// match: 0x010F9EA0
void Asura_Physics_Object::SetPosition(const Asura_Vector_3 &xPosition)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    if (m_pxRigidBodyInstance->IsExternallyControlled()) {
        m_pxRigidBodyInstance->SetPosition(Asura_AVector3(xPosition));
    } else {
        m_pxRigidBodyInstance->TeleportTo(Asura_AVector3(xPosition));
    }
}






// match: 0x010F9FB0
void Asura_Physics_Object::TeleportTo(const Asura_Vector_3 &xPosition)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->TeleportTo(Asura_AVector3(xPosition));
}

// match: 0x010FA090
void Asura_Physics_Object::SetOrientation(const Asura_Quat &xOrient)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    if (m_pxRigidBodyInstance->m_bAxiallyAligned) {
        xOrient.ToMatrix(m_xOrientation);
    } else {
        Asura_AMatrix3x3 xTemp;
        xOrient.ToMatrix(xTemp);
        m_pxRigidBodyInstance->SetOrientation(xTemp, false);
    }
}





// match: 0x010FA1E0
void Asura_Physics_Object::SetOrientation(const Asura_Matrix_3x3 &xOrient, bool bRotateAroundCentreOfMass)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    if (m_pxRigidBodyInstance->m_bAxiallyAligned) {
        m_xOrientation = xOrient;
    } else {
        Asura_AMatrix3x3 xTemp;
        xTemp.FromMat3(xOrient);
        m_pxRigidBodyInstance->SetOrientation(xTemp, bRotateAroundCentreOfMass);
    }
}




// match: 0x010FA330
void Asura_Physics_Object::SetAxisConstraint(Asura_Physics_Object::AXIS_CONSTRAINT_ID eAxisConstraint)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    switch (eAxisConstraint) {
    default:
        m_pxRigidBodyInstance->m_bAxiallyAligned = 0;
        m_pxRigidBodyInstance->m_bLockYAxisToBeVertical = 0;
        m_pxRigidBodyInstance->m_bSelfRighting = 0;
        break;
    case AXIS_CONSTRAINT_Y_AXIS:
        m_pxRigidBodyInstance->m_bAxiallyAligned = 0;
        m_pxRigidBodyInstance->m_bLockYAxisToBeVertical = 1;
        m_pxRigidBodyInstance->m_bSelfRighting = 0;
        break;
    case AXIS_CONSTRAINT_ALL_AXES:
        m_pxRigidBodyInstance->m_bAxiallyAligned = 1;
        m_pxRigidBodyInstance->m_bLockYAxisToBeVertical = 0;
        m_pxRigidBodyInstance->m_bSelfRighting = 0;
        break;
    case AXIS_CONSTRAINT_SELF_RIGHTING:
        m_pxRigidBodyInstance->m_bAxiallyAligned = 0;
        m_pxRigidBodyInstance->m_bLockYAxisToBeVertical = 0;
        m_pxRigidBodyInstance->m_bSelfRighting = 1;
        break;
    }
}











// match: 0x010FA5E0
Asura_Physics_Object::AXIS_CONSTRAINT_ID Asura_Physics_Object::GetAxisConstraint() const
{
    if (m_pxRigidBodyInstance != NULL) {
        if (m_pxRigidBodyInstance->m_bAxiallyAligned) {
            return AXIS_CONSTRAINT_ALL_AXES;
        } else if (m_pxRigidBodyInstance->m_bLockYAxisToBeVertical) {
            return AXIS_CONSTRAINT_Y_AXIS;
        } else if (m_pxRigidBodyInstance->m_bSelfRighting) {
            return AXIS_CONSTRAINT_SELF_RIGHTING;
        }
    }
    return AXIS_CONSTRAINT_NONE;
}







// match: 0x010FA690
void Asura_Physics_Object::SetLinVelocity(const Asura_Vector_3 &xLinVelocity)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    const float fDeltaTime = Asura_Physics_System::GetTimeSlice();
    if (m_pxRigidBodyInstance->m_bActor) {









        ASURA_ASSERTF(xLinVelocity.MagnitudeSquared() < (ASURA_PHYSICS_OBJECT_SUSPICIOUS_VELOCITY_THRESHOLD * ASURA_PHYSICS_OBJECT_SUSPICIOUS_VELOCITY_THRESHOLD ), "Suspiciously large velocity for entity %d.", m_pxRigidBodyInstance->GetAssociatedEntityGuid());
        m_pxRigidBodyInstance->m_xForceEffect = xLinVelocity * fDeltaTime;
    } else {
        Asura_AVector3 xScaledLinearVelocity(xLinVelocity);
        xScaledLinearVelocity *= fDeltaTime;
        m_pxRigidBodyInstance->SetLinearVelocityOfBody(xScaledLinearVelocity);
    }
    m_pxRigidBodyInstance->WakeUp();
}





// match: 0x010FA8C0
void Asura_Physics_Object::SetAngVelocity(const Asura_Vector_3 &xAngVelocity)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    const float fDeltaTime = Asura_Physics_System::GetTimeSlice();
    Asura_AVector3 xScaledAngularVelocity(xAngVelocity);
    xScaledAngularVelocity *= fDeltaTime;
    m_pxRigidBodyInstance->SetAngularVelocityOfBody(xScaledAngularVelocity);
    m_pxRigidBodyInstance->WakeUp();
}



// match: 0x010FAA10
void Asura_Physics_Object::SetVelocities(const Asura_Vector_3 &xLinVelocity, const Asura_Vector_3 &xAngVelocity)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    const float fDeltaTime = Asura_Physics_System::GetTimeSlice();
    Asura_AVector3 xScaledAngularVelocity(xAngVelocity);
    Asura_AVector3 xScaledLinearVelocity(xLinVelocity);
    xScaledAngularVelocity *= fDeltaTime;
    xScaledLinearVelocity *= fDeltaTime;
    m_pxRigidBodyInstance->SetVelocitiesOfBody(xScaledLinearVelocity, xScaledAngularVelocity);
    m_pxRigidBodyInstance->WakeUp();
}




// match: 0x010FABB0
void Asura_Physics_Object::GetVelocities(Asura_Vector_3 &xLinVelocity, Asura_Vector_3 &xAngVelocity) const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    const float fDeltaTime = Asura_Physics_System::GetTimeSlice();
    Asura_AVector3 xUnscaledAngularVelocity;
    Asura_AVector3 xUnscaledLinearVelocity;
    m_pxRigidBodyInstance->GetVelocitiesOfBody(xUnscaledLinearVelocity, xUnscaledAngularVelocity);
    xUnscaledAngularVelocity /= fDeltaTime;
    xUnscaledLinearVelocity /= fDeltaTime;
    xLinVelocity = xUnscaledLinearVelocity;
    xAngVelocity = xUnscaledAngularVelocity;
}






// match: 0x010FAD60
void Asura_Physics_Object::SetHandleToIgnore(int iHandle)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->m_iHandleToIgnore = iHandle;
}

// match: 0x010FAE20
int Asura_Physics_Object::GetHandleToIgnore() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Rigid body instance not allocated!");
    return m_pxRigidBodyInstance ? m_pxRigidBodyInstance->m_iHandleToIgnore : -1;
}

// match: 0x010FAF00
void Asura_Physics_Object::SetCollisionObject(const Asura_Collision_Object *pxCollision)
{
    if (m_pxCollisionObject == pxCollision)
        return;

    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");

    ASURA_ASSERTF(pxCollision->GetBoundingRadius() > 0.001f, "Physics Object belonging to entity '%d' has a tiny collision object.", GetAssociatedEntityGuid());
    m_pxCollisionObject = pxCollision;
    if (m_pxRigidBodyInstance->m_pxDefinition != NULL) {
        delete m_pxRigidBodyInstance->m_pxDefinition;
    }




    m_pxRigidBodyInstance->m_pxDefinition = new Asura_Physics_RigidBodyDefinition(pxCollision);
    m_pxRigidBodyInstance->InitialiseFromDefinition();
}
// match: 0x010FB330
Asura_Physics_Object::COLLISION_PROXY Asura_Physics_Object::GetCollisionProxy() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return static_cast<COLLISION_PROXY>(m_pxRigidBodyInstance->GetCollisionProxy());
}







// match: 0x010FB3F0
void Asura_Physics_Object::SetCollisionProxy(Asura_Physics_Object::COLLISION_PROXY eProxyType)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    Asura_Physics_RigidBodyInstance::COLLISION_PROXY eInternalProxy = static_cast<Asura_Physics_RigidBodyInstance::COLLISION_PROXY>(eProxyType);
    if (eInternalProxy == m_pxRigidBodyInstance->GetCollisionProxy()) {
        return;
    }
    m_pxRigidBodyInstance->SetCollisionProxy(eInternalProxy);
    m_pxRigidBodyInstance->FlushCachedData();
}















// match: 0x010FB550
void Asura_Physics_Object::SetupVehicle(const Asura_Bounding_Box &, const Asura_AVector3 *)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
}



// match: 0x010FB600
void Asura_Physics_Object::ApplyImpulse(const Asura_Vector_3 &xImpulse, bool bIgnoreMass)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    if (!m_pxRigidBodyInstance->IsDynamic()) {
        return;
    }
    if (m_pxRigidBodyInstance->m_bActor) {
        Asura_AVector3 xScaledImpulse(xImpulse);
        if (!bIgnoreMass) {
            xScaledImpulse *= m_pxRigidBodyInstance->GetInvMass(true);
        }
        m_pxRigidBodyInstance->m_xJumpVelocity += xScaledImpulse;
    } else {
        Asura_AVector3 xScaledImpulse = Asura_AVector3(xImpulse) * Asura_Physics_System::GetTimeSlice();
        if (!bIgnoreMass) {
            xScaledImpulse *= m_pxRigidBodyInstance->GetInvMass(true);
        }
        m_pxRigidBodyInstance->ApplyVelocityChange(xScaledImpulse);
        m_pxRigidBodyInstance->WakeUp();
    }
}





// match: 0x010FB880
void Asura_Physics_Object::ApplyImpulse(const Asura_Vector_3 &xImpulse, const Asura_Vector_3 &xPosition, bool bIgnoreMass)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    if (!m_pxRigidBodyInstance->IsDynamic()) {
        return;
    }
    Asura_AVector3 xScaledImpulse = Asura_AVector3(xImpulse) * Asura_Physics_System::GetTimeSlice();
    Asura_AVector3 xRelPosition(xPosition);
    xRelPosition -= m_pxRigidBodyInstance->GetCentreOfMass();
    if (bIgnoreMass) {
        m_pxRigidBodyInstance->ApplyVelocityChangeAtRelativePosition(xRelPosition, xScaledImpulse);
    } else {
        m_pxRigidBodyInstance->ApplyImpulseAtRelativePosition(xRelPosition, xScaledImpulse);
    }
    m_pxRigidBodyInstance->WakeUp();
}








// match: 0x010FBC10
void Asura_Physics_Object::ApplyRotationalImpulse(const Asura_Euler_3 &xAngularVelocity, bool bIgnoreMass)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    if (!m_pxRigidBodyInstance->IsDynamic()) {
        return;
    }
    Asura_AVector3 xScaledAngularVelocity(xAngularVelocity.x, xAngularVelocity.y, xAngularVelocity.z);
    xScaledAngularVelocity *= Asura_Physics_System::GetTimeSlice();
    if (!bIgnoreMass) {
        xScaledAngularVelocity *= m_pxRigidBodyInstance->GetInvMass(true);
    }
    m_pxRigidBodyInstance->ApplyAngularVelocityChange(xScaledAngularVelocity);
    m_pxRigidBodyInstance->WakeUp();
}



// match: 0x010FBE20
void Asura_Physics_Object::GetActorJumpVelocity(Asura_Vector_3 &xJumpVelocity) const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");


    ASURA_ASSERT(m_pxRigidBodyInstance->m_bActor, "Code Bug: This method only valid for ACTORS");
    xJumpVelocity = m_pxRigidBodyInstance->m_xJumpVelocity;
}

// match: 0x010FBF50
void Asura_Physics_Object::SetActorJumpVelocity(const Asura_Vector_3 &xJumpVelocity)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");


    ASURA_ASSERT(m_pxRigidBodyInstance->m_bActor, "Code Bug: This method only valid for ACTORS");
    m_pxRigidBodyInstance->m_xJumpVelocity = xJumpVelocity;
}

// match: 0x010FC080
void Asura_Physics_Object::ZeroMomentum()
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->ZeroMomentum();
}

// match: 0x010FC140
void Asura_Physics_Object::ZeroAngularMomentum()
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->ZeroAngularMomentum();
}

// match: 0x010FC200
void Asura_Physics_Object::ZeroLinearMomentum()
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->ZeroLinearMomentum();
}

// match: 0x010FC2C0
bool Asura_Physics_Object::IsAsleep() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->IsAsleep();
}

// match: 0x010FC380
void Asura_Physics_Object::WakeUp()
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->WakeUp();
}

// match: 0x010FC440
void Asura_Physics_Object::Sleep()
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->Sleep();
}

// match: 0x010FC550
bool Asura_Physics_Object::IsIgnore() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->IsIgnore();
}

// match: 0x010FC610
void Asura_Physics_Object::SetIgnore(bool bIgnore)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetIgnore(bIgnore);
}


// match: 0x010FC6D0
bool Asura_Physics_Object::FeelsGravity() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->m_bFeelsGravity;
}

// match: 0x010FC790
void Asura_Physics_Object::SetFeelsGravity(bool bFeelsGravity)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->m_bFeelsGravity = bFeelsGravity;
    if (!bFeelsGravity) {
        m_pxRigidBodyInstance->m_xJumpVelocity.Zero();
    }
}















// match: 0x010FC890
bool Asura_Physics_Object::GetActorIsSuperSlidy() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetActorIsSuperSlidy();
}
// match: 0x010FC9A0
void Asura_Physics_Object::SetActorIsSuperSlidy(bool bSuperSlidy)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetActorIsSuperSlidy(bSuperSlidy);
}




// match: 0x010FCAD0
bool Asura_Physics_Object::GetActorSuperSlidyOnFloor() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetActorSuperSlidyOnFloor();
}

// match: 0x010FCBE0
void Asura_Physics_Object::SetActorSuperSlidyOnFloor(bool bSuperSlidy)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetActorSuperSlidyOnFloor(bSuperSlidy);
}












// match: 0x010FCD00
bool Asura_Physics_Object::GetActorShouldTreatSteepSlopesAsVertical() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetActorShouldTreatSteepSlopesAsVertical();
}
// match: 0x010FCE10
void Asura_Physics_Object::SetActorShouldTreatSteepSlopesAsVertical(bool bTreatAsVertical)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetActorShouldTreatSteepSlopesAsVertical(bTreatAsVertical);
}

// match: 0x010FCF40
bool Asura_Physics_Object::GetActorMoveAsVehicle() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetActorMoveAsVehicle();
}
// match: 0x010FD000
void Asura_Physics_Object::SetActorMoveAsVehicle(bool bMoveAsVehicle)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetActorMoveAsVehicle(bMoveAsVehicle);
}

// match: 0x010FD130
bool Asura_Physics_Object::GetActorDontPushActors() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetActorDontPushActors();
}
// match: 0x010FD240
void Asura_Physics_Object::SetActorDontPushActors(bool bDontPushActors)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetActorDontPushActors(bDontPushActors);
}




// match: 0x010FD370
bool Asura_Physics_Object::GetActorsShouldSlideOffMe() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetActorsSlideOffMe();
}

// match: 0x010FD480
void Asura_Physics_Object::SetActorsShouldSlideOffMe(bool bSlide)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetActorsSlideOffMe(bSlide);
}




// match: 0x010FD5B0
bool Asura_Physics_Object::GetActorsDontPushMe() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetActorsDontPushMe();
}

// match: 0x010FD670
void Asura_Physics_Object::SetActorsDontPushMe(bool bDontPush)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetActorsDontPushMe(bDontPush);
}

// match: 0x010FD7A0
bool Asura_Physics_Object::ShouldReactToEnvironmentCollisions() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->ShouldReactToEnvironmentCollisions();
}

// match: 0x010FD8B0
void Asura_Physics_Object::SetShouldReactToEnvironmentCollisions(bool bIgnore)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetShouldReactToEnvironmentCollisions(bIgnore);
}

// match: 0x010FD9D0
bool Asura_Physics_Object::ShouldReactToObjectCollisions() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->ShouldReactToObjectCollisions();
}

// match: 0x010FDAE0
void Asura_Physics_Object::SetShouldReactToObjectCollisions(bool bIgnore)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetShouldReactToObjectCollisions(bIgnore);
}




// match: 0x010FDC00
bool Asura_Physics_Object::ReportObjectCollisions() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetReportObjectCollisions();
}

// match: 0x010FDD50
void Asura_Physics_Object::SetReportObjectCollisions(bool bReport)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetReportObjectCollisions(bReport);
}


// match: 0x010FDE80
const Asura_Physics_ObjectCollisionReport *Asura_Physics_Object::GetObjectCollisionReportList() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetObjectCollisionReportList();
}



// match: 0x010FDF40
bool Asura_Physics_Object::ReportEnvironmentCollisions() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetReportEnvironmentCollisions();
}

// match: 0x010FE090
void Asura_Physics_Object::SetReportEnvironmentCollisions(bool bReport)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetReportEnvironmentCollisions(bReport);
}



// match: 0x010FE1C0
const Asura_Physics_EnvironmentCollisionReport *Asura_Physics_Object::GetEnvironmentCollisionReportList() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetEnvironmentCollisionReportList();
}


// match: 0x010FE2C0
void Asura_Physics_Object::SetReportObjectCollisionFX(bool bReport)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetReportObjectCollisionFX(bReport);
}

// match: 0x010FE3F0
bool Asura_Physics_Object::GetReportObjectCollisionFX() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetReportObjectCollisionFX();
}


// match: 0x010FE540
void Asura_Physics_Object::SetReportEnvironmentCollisionFX(bool bReport)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetReportEnvironmentCollisionFX(bReport);
}
// match: 0x010FE670
bool Asura_Physics_Object::GetReportEnvironmentCollisionFX() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetReportEnvironmentCollisionFX();
}


// match: 0x010FE7C0
unsigned int Asura_Physics_Object::GetAssociatedEntityGuid() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetAssociatedEntityGuid();
}

// match: 0x010FE880
void Asura_Physics_Object::SetAssociatedEntityGuid(unsigned int uGuid)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetAssociatedEntityGuid(uGuid);
}

// match: 0x010FE990
bool Asura_Physics_Object::GetUseOwnGravityDirection() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetUseOwnGravityDirection();
}

// match: 0x010FEA50
void Asura_Physics_Object::SetUseOwnGravityDirection(bool bUseOwnGravityDirection)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetUseOwnGravityDirection(bUseOwnGravityDirection);
}

// match: 0x010FEB80
const Asura_AVector3 &Asura_Physics_Object::GetOwnGravityDirection() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetOwnGravityDirection();
}

// match: 0x010FEC40
void Asura_Physics_Object::SetOwnGravityDirection(const Asura_AVector3 &xDirection)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetOwnGravityDirection(xDirection);
}

// match: 0x010FED00
const Asura_AVector3 &Asura_Physics_Object::GetGravityDirection() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetGravityDirection();
}



// match: 0x010FEDC0
float Asura_Physics_Object::GetGravityScale() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetGravityScale();
}

// match: 0x010FEE80
void Asura_Physics_Object::SetGravityScale(float fGravityScale)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetGravityScale(fGravityScale);
}

// match: 0x010FEF40
float Asura_Physics_Object::GetElasticity() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetElasticity();
}

// match: 0x010FF040
void Asura_Physics_Object::SetElasticity(float fElasticity)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    fElasticity = Asura_Maths::Max(0.0f, fElasticity);
    fElasticity = Asura_Maths::Min(1.0f, fElasticity);
    m_pxRigidBodyInstance->SetElasticity(fElasticity);
}


// match: 0x010FF1B0
float Asura_Physics_Object::GetDrag() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return 1.0f - m_pxRigidBodyInstance->GetDrag();
}

// match: 0x010FF2B0
void Asura_Physics_Object::SetDrag(float fDrag)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    fDrag = 1.0f - fDrag;
    fDrag = Asura_Maths::Max(0.0f, fDrag);
    fDrag = Asura_Maths::Min(1.0f, fDrag);
    m_pxRigidBodyInstance->SetDrag(fDrag);
}


// match: 0x010FF3F0
unsigned int Asura_Physics_Object::GetSupportFeature(Asura_AVector3 *pxSupportPoints, const Asura_AVector3 &xAxis) const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetSupportFeature(pxSupportPoints, xAxis);
}

// match: 0x010FF4B0
float Asura_Physics_Object::GetAngularDrag() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return 1.0f - m_pxRigidBodyInstance->GetAngularDrag();
}

// match: 0x010FF5B0
void Asura_Physics_Object::SetAngularDrag(float fAngularDrag)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    fAngularDrag = 1.0f - fAngularDrag;
    fAngularDrag = Asura_Maths::Max(0.0f, fAngularDrag);
    fAngularDrag = Asura_Maths::Min(1.0f, fAngularDrag);
    m_pxRigidBodyInstance->SetAngularDrag(fAngularDrag);
}



// match: 0x010FF6F0
float Asura_Physics_Object::GetFriction() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetFriction();
}

// match: 0x010FF7F0
void Asura_Physics_Object::SetFriction(float fFriction)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    fFriction = Asura_Maths::Max(0.0f, fFriction);
    m_pxRigidBodyInstance->SetFriction(fFriction);
}


// match: 0x010FF930
bool Asura_Physics_Object::IsInContactWithFloor() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->m_bIsInContactWithFloor;
}

// match: 0x010FF9F0
bool Asura_Physics_Object::HasHitSomething() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");


    ASURA_ASSERTF(!m_pxRigidBodyInstance->IsStatic(), "Code Bug: The flag is not valid for static objects, guid '%u'", GetAssociatedEntityGuid());
    return m_pxRigidBodyInstance->HasHitSomething();
}

// match: 0x010FFB90
bool Asura_Physics_Object::IsSupported() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");


    ASURA_ASSERTF(!m_pxRigidBodyInstance->IsStatic(), "Code Bug: The flag is not valid for static objects, guid '%u'", GetAssociatedEntityGuid());
    return m_pxRigidBodyInstance->IsSupported();
}

// match: 0x010FFD30
bool Asura_Physics_Object::HasHitAnObject() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");


    ASURA_ASSERTF(!m_pxRigidBodyInstance->IsStatic(), "Code Bug: The flag is not valid for static objects, guid '%u'", GetAssociatedEntityGuid());
    return m_pxRigidBodyInstance->HasHitAnObject();
}

// match: 0x010FFED0
bool Asura_Physics_Object::IsIgnoreDynamicObjects() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->m_bIgnoreDynamicObjects;
}



// match: 0x010FFF90
void Asura_Physics_Object::SetIgnoreDynamicObjects(bool bNewSetting)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->m_bIgnoreDynamicObjects = bNewSetting;
}

// match: 0x01100070
bool Asura_Physics_Object::IsIgnoreExternalControlObjects() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->m_bIgnoreExternalControlObjects;
}



// match: 0x01100130
void Asura_Physics_Object::SetIgnoreExternalControlObjects(bool bNewSetting)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->m_bIgnoreExternalControlObjects = bNewSetting;
}

// match: 0x01100210
unsigned short Asura_Physics_Object::GetFlagsOfPolysToIgnore() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetFlagsOfPolysToIgnore();
}
// match: 0x01100330
void Asura_Physics_Object::SetFlagsOfPolysToIgnore(const unsigned short usFlagsOfPolysToIgnore)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetFlagsOfPolysToIgnore(usFlagsOfPolysToIgnore);
}














// match: 0x01100480
float Asura_Physics_Object::GetInvMass(bool bReturnEffectiveValue) const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetInvMass(bReturnEffectiveValue);
}
// match: 0x01100540
void Asura_Physics_Object::SetInvMass(float fInvMass)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetInvMass(fInvMass);
}


// match: 0x01100600
void Asura_Physics_Object::SetUseAsRestFrame(bool bUseAsRestFrame)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetUseAsRestFrame(bUseAsRestFrame);
}
// match: 0x011006C0
bool Asura_Physics_Object::HasRestFrame() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->HasRestFrame();
}
// match: 0x01100850
bool Asura_Physics_Object::HasRestFrameFrom(const Asura_Physics_Object *pxOtherObject) const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    ASURA_ASSERT(pxOtherObject, "Asura_Physics_Object::HasRestFrameFrom - other object is null");
    if (pxOtherObject != NULL) {

        ASURA_ASSERT(pxOtherObject->m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
        return m_pxRigidBodyInstance->HasRestFrameFrom(pxOtherObject->m_pxRigidBodyInstance);
    }
    return false;
}
// match: 0x01100AF0
const Asura_Physics_RestFrame *Asura_Physics_Object::GetOwnedRestFrame() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetOwnedRestFrame();
}
// match: 0x01100BB0
bool Asura_Physics_Object::HasMatchingRestFrame(const Asura_Physics_RestFrame *pxRestFrame) const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->HasMatchingRestFrame(pxRestFrame);
}


// match: 0x01100C70
unsigned int Asura_Physics_Object::GetCollisionGroups() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetCollisionGroups();
}
// match: 0x01100D30
void Asura_Physics_Object::SetCollisionGroups(unsigned int uGroupsBitfield)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetCollisionGroups(uGroupsBitfield);
}
// match: 0x01100E40
unsigned int Asura_Physics_Object::GetCollisionGroupsToCollideWith() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetCollisionGroupsToCollideWith();
}
// match: 0x01100F00
void Asura_Physics_Object::SetCollisionGroupsToCollideWith(unsigned int uGroupsBitfield)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetCollisionGroupsToCollideWith(uGroupsBitfield);
}
// match: 0x01101010
void Asura_Physics_Object::SetAllSurfacesWalkable(bool bSet)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetAllSurfacesWalkable(bSet);
}
// match: 0x01101130
bool Asura_Physics_Object::GetAllSurfacesWalkable() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetAllSurfacesWalkable();
}
// match: 0x01101240
void Asura_Physics_Object::SetNotWalkableSurfaceFlags(unsigned short usFlags)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetNotWalkableSurfaceFlags(usFlags);
}
// match: 0x01101350
unsigned short Asura_Physics_Object::GetNotWalkableSurfaceFlags() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetNotWalkableSurfaceFlags();
}
// match: 0x01101460
void Asura_Physics_Object::SetPolyFlagsToReturnForActorCollision(unsigned short usFlags)
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    m_pxRigidBodyInstance->SetPolyFlagsToReturnForActorCollision(usFlags);
}
// match: 0x01101570
unsigned short Asura_Physics_Object::GetPolyFlagsToReturnForActorCollision() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetPolyFlagsToReturnForActorCollision();
}


// match: 0x01101680
const Asura_AVector3 &Asura_Physics_Object::GetCentreOfMass() const
{
    ASURA_ASSERT(m_pxRigidBodyInstance, "Fatal error: Rigid body instance not allocated!");
    return m_pxRigidBodyInstance->GetCentreOfMass();
}
