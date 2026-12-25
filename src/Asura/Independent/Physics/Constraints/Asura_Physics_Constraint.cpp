#include "Physics/Constraints/Asura_Physics_Constraint.h"
#include "Physics/Asura_Physics.h"
#include "Physics/Asura_Physics_BodyState.h"
#include "Physics/Asura_Physics_Island.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "Physics/Asura_Physics_Solver.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Primitive_Render.h"

// data: 0x019959A4
const float uDBG_RENDER_CROSS_SIZE = 0.2f;














// match: 0x0113B920
Asura_Physics_Constraint_RigidBodyData::Asura_Physics_Constraint_RigidBodyData()
    : m_xRelativeJointSpace(Asura_Maths::IdentityAMatrix3x3)
    , m_xRelativePosition(Asura_Maths::ZeroAVector3)
    , m_iHandle(-1)
{}


// match: 0x0113B9B0
Asura_Physics_Constraint_RigidBodyData &Asura_Physics_Constraint_RigidBodyData::operator=(const Asura_Physics_Constraint_RigidBodyData &xOther)
{
    m_xRelativeJointSpace = xOther.GetRelativeJointSpace();
    m_xRelativePosition = xOther.GetRelativePosition();
    m_iHandle = xOther.GetHandle();
    return *this;
}


// match: 0x0113BA80
Asura_Physics_RigidBodyInstance *Asura_Physics_Constraint_RigidBodyData::FindRigidBodyInstance() const
{
    if (m_iHandle != -1)
    {
        return Asura_Physics_RigidBodyInstance::GetInstancePointer(m_iHandle);
    }
    return NULL;
}


// match: 0x0113BAF0
void Asura_Physics_Constraint_RigidBodyData::Initialise(const Asura_AVector3 &xConstraintWorldPosition, const Asura_AMatrix3x3 &xConstraintWorldOrientation, const int iPhysicsHandle)
{
    m_iHandle = iPhysicsHandle;
    if (m_iHandle != -1)
    {
        Asura_Physics_RigidBodyInstance *const pxInstance = FindRigidBodyInstance();
        if (pxInstance != NULL)
        {
            Asura_AMatrix3x3 xInverseBodyOrientation = pxInstance->GetOrientation();
            xInverseBodyOrientation.Transpose();
            m_xRelativePosition = (xConstraintWorldPosition - pxInstance->GetCentreOfMass()) * xInverseBodyOrientation;
            m_xRelativeJointSpace = xConstraintWorldOrientation * xInverseBodyOrientation;
        }
    }
}





// match: 0x0113BCD0
void Asura_Physics_Constraint_RigidBodyData::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << CURRENT_CHUNK_VERSION;
    xStream << m_xRelativeJointSpace;
    xStream << m_xRelativePosition;
}



// match: 0x0113BD50
void Asura_Physics_Constraint_RigidBodyData::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uChunkVersion = 0;
    xStream >> uChunkVersion;
    if (uChunkVersion == CURRENT_CHUNK_VERSION)
    {
        xStream >> m_xRelativeJointSpace;
        xStream >> m_xRelativePosition;
    }
}




// match: 0x0113BE20
bool Asura_Physics_Constraint_RigidBodyData::IsAsleep() const
{
    Asura_Physics_RigidBodyInstance *const pxInstance = FindRigidBodyInstance();

    ASURA_ASSERTF(pxInstance, "Failed to find Physics rigid body with handle %i", GetHandle());
    if (pxInstance != NULL)
    {
        return pxInstance->IsAsleep();
    }
    return true;
}




// match: 0x0113BF10
void Asura_Physics_Constraint_RigidBodyData::AddConstraint(Asura_Physics_Constraint *const pxConstraint)
{
    if (m_iHandle != -1)
    {
        Asura_Physics_RigidBodyInstance *const pxInstance = FindRigidBodyInstance();
        if (pxInstance != NULL)
        {
            pxInstance->AddConstraint(pxConstraint);
        }
    }
}



// match: 0x0113BF90
void Asura_Physics_Constraint_RigidBodyData::RemoveConstraint(const Asura_Physics_Constraint *const pxConstraint)
{
    if (m_iHandle != -1)
    {
        Asura_Physics_RigidBodyInstance *const pxInstance = FindRigidBodyInstance();
        if (pxInstance != NULL)
        {
            pxInstance->RemoveConstraint(pxConstraint);
        }
    }
}




// match: 0x0113C010
Asura_Physics_Constraint::Asura_Physics_Constraint()
    : m_fHealth(0.0f)
    , m_fImpulseThreshold(20.0f)
    , m_fLOSSphereRadius(0.0f)
    , m_fSeparationLimit(0.001f)
    , m_fSwingLimitX(Pi)
    , m_fSwingLimitY(Pi)
    , m_fTwistLimitZ(Pi)
    , m_uFlags(0)
    , m_bDestroyed(0)
    , m_bIsValid(0)
    , m_bAsleep(1)
{}












// match: 0x0113C120
Asura_Physics_Constraint &Asura_Physics_Constraint::operator=(const Asura_Physics_Constraint &xOther)
{
    m_fHealth = xOther.GetHealth();
    m_fImpulseThreshold = xOther.GetImpulseThreshold();
    m_fLOSSphereRadius = xOther.GetLOSSphereRadius();
    m_fSeparationLimit = xOther.GetSeparationLimit();
    m_fSwingLimitX = xOther.GetSwingLimitX();
    m_fSwingLimitY = xOther.GetSwingLimitY();
    m_fTwistLimitZ = xOther.GetTwistLimit();
    m_uFlags = xOther.m_uFlags;
    m_bDestroyed = xOther.IsDestroyed();
    m_bIsValid = xOther.IsValid();
    m_bAsleep = xOther.IsAsleep();
    return *this;
}
// match: 0x0113C470
void Asura_Physics_Constraint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << CURRENT_CHUNK_VERSION;
    xStream << m_fImpulseThreshold;
    xStream << m_fHealth;
    xStream << m_fImpulseThreshold;
    xStream << m_fLOSSphereRadius;
    xStream << m_fSeparationLimit;
    xStream << m_fSwingLimitX;
    xStream << m_fSwingLimitY;
    xStream << m_fTwistLimitZ;
    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
    xFlagsBitfield.Add(m_bIsDestructible, 1);
    xFlagsBitfield.Add(m_bUseSwingLimitX, 1);
    xFlagsBitfield.Add(m_bUseSwingLimitY, 1);
    xFlagsBitfield.Add(m_bUseTwistLimitZ, 1);
    xFlagsBitfield.Add(m_bUseCombinedSwing, 1);
    xFlagsBitfield.Add(m_bUseDamageHealth, 1);
    xFlagsBitfield.Add(m_bUseDamageImpulse, 1);
    xStream << xFlagsBitfield;
}

// match: 0x0113C6A0
void Asura_Physics_Constraint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uChunkVersion = 0;
    xStream >> uChunkVersion;
    if (uChunkVersion == CURRENT_CHUNK_VERSION)
    {
        xStream >> m_fImpulseThreshold;
        xStream >> m_fHealth;
        xStream >> m_fImpulseThreshold;
        xStream >> m_fLOSSphereRadius;
        xStream >> m_fSeparationLimit;
        xStream >> m_fSwingLimitX;
        xStream >> m_fSwingLimitY;
        xStream >> m_fTwistLimitZ;
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
        xStream >> xFlagsBitfield;
    }
}















// match: 0x0113C830
Asura_Physics_Constraint_OneBody::Asura_Physics_Constraint_OneBody()
{}

// match: 0x0113C8C0
Asura_Physics_Constraint_OneBody::~Asura_Physics_Constraint_OneBody()
{
    m_xBody.RemoveConstraint(this);
}
// match: 0x0113C970
Asura_Physics_Constraint_OneBody::Asura_Physics_Constraint_OneBody(const Asura_AVector3 &xConstraintWorldPosition, const Asura_AMatrix3x3 &xConstraintWorldOrientation, const int iHandle)
{
    Initialise(xConstraintWorldPosition, xConstraintWorldOrientation, iHandle);
}


// match: 0x0113CA10
Asura_Physics_Constraint_OneBody &Asura_Physics_Constraint_OneBody::operator=(const Asura_Physics_Constraint_OneBody &xOther)
{
    Asura_Physics_Constraint::operator=(xOther);
    m_xBody.RemoveConstraint(this);
    m_xBody = xOther.m_xBody;
    m_xBody.AddConstraint(this);
    m_xWorldPosition = xOther.m_xWorldPosition;
    m_xWorldOrientation = xOther.m_xWorldOrientation;
    return *this;
}





// match: 0x0113CAE0
void Asura_Physics_Constraint_OneBody::Initialise(const Asura_AVector3 &xConstraintWorldPosition, const Asura_AMatrix3x3 &xConstraintWorldOrientation, const int iPhysicsHandle)
{
    m_xBody.RemoveConstraint(this);
    m_xBody.Initialise(xConstraintWorldPosition, xConstraintWorldOrientation, iPhysicsHandle);
    m_xBody.AddConstraint(this);
    m_xWorldPosition = xConstraintWorldPosition;
    m_xWorldOrientation = xConstraintWorldOrientation;
    m_bIsValid = m_xBody.IsValid();
}




// match: 0x0113CC20
void Asura_Physics_Constraint_OneBody::SetWorldSpacePosAndOri(const Asura_AVector3 &xConstraintWorldPosition, const Asura_AMatrix3x3 &xConstraintWorldOrientation)
{
    Initialise(xConstraintWorldPosition, xConstraintWorldOrientation, GetHandle());
}


// match: 0x0113CCF0
void Asura_Physics_Constraint_OneBody::SetHandle(const int iHandle)
{
    Initialise(GetPosition(), GetOrientation(), iHandle);
}


// match: 0x0113CE50
void Asura_Physics_Constraint_OneBody::Reposition(const Asura_AVector3 &xPosition, const Asura_AMatrix3x3 &xOrientation)
{
    m_xWorldPosition = xPosition;
    m_xWorldOrientation = xOrientation;
}


// match: 0x0113CED0
void Asura_Physics_Constraint_OneBody::DebugRender() const
{
    Asura_Physics_RigidBodyInstance *const pxInstance = m_xBody.FindRigidBodyInstance();
    if (pxInstance != NULL)
    {
        const unsigned int uRenderColour = IsAsleep() ? 0xFFFF00FF : 0xFF00FFFF;
        Asura_Vector_3 xBodyWorldPosition(pxInstance->GetCentreOfMass() + (m_xBody.GetRelativePosition() * pxInstance->GetOrientation()));
        Asura_Matrix_3x3 xWorldOrientation(Asura_Maths::IdentityMatrix3x3);
        m_xWorldOrientation.ToMat3(xWorldOrientation);
        Asura_Primitive_Render::DrawCrossWorld(xBodyWorldPosition, uRenderColour, uDBG_RENDER_CROSS_SIZE);
        Asura_Primitive_Render::DrawLineWorld(xBodyWorldPosition, Asura_Vector_3(m_xWorldPosition), uRenderColour);
    }
}











// match: 0x0113D160
void Asura_Physics_Constraint_OneBody::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_Physics_Constraint::WriteToChunkStream(xStream);
    xStream << CURRENT_CHUNK_VERSION;
    m_xBody.WriteToChunkStream(xStream);
    xStream << m_xWorldPosition;
    xStream << m_xWorldOrientation;
}





// match: 0x0113D200
void Asura_Physics_Constraint_OneBody::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Physics_Constraint::ReadFromChunkStream(xStream);
    unsigned int uChunkVersion = 0;
    xStream >> uChunkVersion;
    if (uChunkVersion == CURRENT_CHUNK_VERSION)
    {
        m_xBody.ReadFromChunkStream(xStream);
        xStream >> m_xWorldPosition;
        xStream >> m_xWorldOrientation;
    }
}






// match: 0x0113D300
void Asura_Physics_Constraint_OneBody::AssignSameIsland()
{
    Asura_Physics_RigidBodyInstance *pxInstance = m_xBody.FindRigidBodyInstance();
    if (pxInstance != NULL)
    {
        Asura_Physics_Island *pxIsland = pxInstance->GetIsland();
        if (pxIsland == NULL)
        {
            pxIsland = Asura_Physics_Island::Create();
            pxIsland->Add(pxInstance);
        }
        if (pxIsland != NULL)
        {
            pxIsland->Add(this);
            if (pxInstance->IsAsleep())
            {
                pxInstance->WakeUp();
                pxIsland->RequestWakeAllObjects();
            }
        }
    }
}










// match: 0x0113D470
void Asura_Physics_Constraint_OneBody::Update()
{
    if (!IsAsleep() && IsValid())
    {
        AssignSameIsland();
        if (m_bIsDestructible)
        {
            Asura_Physics_RigidBodyInstance *const pxInstance = FindRigidBodyInstance();




            ASURA_ASSERTF(pxInstance, "Failed to find Physics rigid body with handle %i", GetHandle());
            if (pxInstance != NULL)
            {
                Asura_AVector3 xVelocity = Asura_Maths::ZeroAVector3;
                pxInstance->CalculateVelocityOfRelativePointOnBody(m_xBody.GetRelativePosition(), xVelocity);
                const float fPhysicsTimeScale = 1.0f / Asura_Physics_System::GetTimeSlice();
                const float fImpulseThresholdSq = m_fImpulseThreshold * m_fImpulseThreshold;
                const float fImpulseMagnitudeSq = (xVelocity.MagnitudeSquared() * fPhysicsTimeScale) * fPhysicsTimeScale;
                if (fImpulseMagnitudeSq > fImpulseThresholdSq)
                {
                    if (m_bUseDamageHealth)
                    {
                        m_fHealth -= Asura_Maths::Sqrt(fImpulseThresholdSq);
                    }
                    else
                    {
                        m_bDestroyed = 1;
                    }
                }
                if (m_bUseDamageHealth && m_fHealth <= 0.0f)
                {
                    m_bDestroyed = 1;
                    m_fHealth = 0.0f;
                }
            }
        }
        m_bAsleep = 1;
    }
}








// match: 0x0113D8C0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Physics_Constraint_OneBody::SetupConeTwist(Asura_Physics_Solver_SingleBodyConstraint &xConstraint, Asura_Physics_Solver_Body *pxBody)
{
    if (pxBody != NULL && pxBody->m_pxParentBody != NULL)
    {
        xConstraint.m_pxBody = pxBody;

        Asura_Physics_BodyState *const pxBodyState = pxBody->m_pxParentBody;


        Asura_AVector3 xRelativePosition = m_xBody.GetRelativePosition() * pxBodyState->m_xOrientation;

        Asura_AVector3 xDisplacement = (xRelativePosition + pxBodyState->m_xCentreOfMass) - m_xWorldPosition;

        const float fDistance = xDisplacement.NormaliseReturningMagnitude();

        Asura_AVector3 xTargetVelocity = xDisplacement * Asura_Maths::Max<float>(0.0f, fDistance - m_fSeparationLimit);

        xConstraint.m_xRelativePosition = xRelativePosition;
        xConstraint.m_xTargetVelocity = xTargetVelocity;

        xConstraint.m_bDoSwingX = 0;
        xConstraint.m_bDoSwingY = 0;
        xConstraint.m_bDoTwistZ = 0;

        const float fPhysicsTimeStep = Asura_Physics_System::GetTimeSlice();

        if ((m_bUseSwingLimitX || m_bUseSwingLimitY || m_bUseTwistLimitZ) && pxBodyState != NULL)





        {
            Asura_AMatrix3x3 xBodySpace = m_xBody.GetRelativeJointSpace() * pxBodyState->m_xOrientation;
            Asura_AMatrix3x3 xWorldSpace = GetOrientation();







            Asura_AVector3 xBodyAxisX = xBodySpace.GetColumn0();
            Asura_AVector3 xBodyAxisY = xBodySpace.GetColumn1();
            Asura_AVector3 xBodyAxisZ = xBodySpace.GetColumn2();

            Asura_AVector3 xWorldAxisX = xWorldSpace.GetColumn0();
            Asura_AVector3 xWorldAxisY = xWorldSpace.GetColumn1();
            Asura_AVector3 xWorldAxisZ = xWorldSpace.GetColumn2();



            float fXZ = xBodyAxisX * xWorldAxisZ;
            float fYZ = xBodyAxisY * xWorldAxisZ;
            float fZZ = xBodyAxisZ * xWorldAxisZ;

            float fSwingX = ApproxAbsArcTan2(fYZ, fZZ);
            float fSwingY = ApproxAbsArcTan2(fXZ, fZZ);

            bool bUseCombinedSwing = m_bUseCombinedSwing && m_bUseSwingLimitX && m_bUseSwingLimitY && (Asura_Maths::Max<float>(m_fSwingLimitX, m_fSwingLimitY) < 2.0f * Asura_Maths::Min<float>(m_fSwingLimitX, m_fSwingLimitY));

            if (bUseCombinedSwing)
            {
                xConstraint.m_fSwingErrorY = 0.0f;
                xConstraint.m_bDoSwingY = 0;


                const float fRcpSqdLimitX = 1.0f / (m_fSwingLimitX * m_fSwingLimitX);
                const float fRcpSqdLimitY = 1.0f / (m_fSwingLimitY * m_fSwingLimitY);

                float fEllipse = ((fSwingX * fSwingX) * fRcpSqdLimitX) + ((fSwingY * fSwingY) * fRcpSqdLimitY);

                if (fEllipse > 1.0f)
                {
                    xConstraint.m_fSwingErrorX = Asura_Maths::Min<float>(1.0f, Asura_Maths::Sqrt(fEllipse) - 1.0f) * fPhysicsTimeStep;
                    xConstraint.m_fSwingAccumulatedImpulseX = 0.0f;


                    Asura_AVector3 xAxis = xWorldAxisZ ^ ((xBodyAxisX * fXZ) + (xBodyAxisY * fYZ));
                    xAxis.Normalise();

                    if (fZZ < 0.0f) { xAxis = -xAxis; }

                    xConstraint.m_xSwingAxisX = xAxis;
                    xConstraint.m_fSwingInvJacobianDiagonalX = Asura_Physics_Solver_SingleBodyConstraint::CalculateAngularJacobian(xAxis, pxBodyState->m_xWorldInvInertiaTensor);
                    xConstraint.m_bDoSwingX = 1;
                }
                else
                {
                    xConstraint.m_fSwingErrorX = 0.0f;
                    xConstraint.m_bDoSwingX = 0;
                }
            }
            else

            {
                if (m_bUseSwingLimitX && fSwingX > m_fSwingLimitX)
                {
                    xConstraint.m_fSwingErrorX = Asura_Maths::Min<float>(1.0f, (fSwingX / m_fSwingLimitX) - 1.0f) * fPhysicsTimeStep;
                    xConstraint.m_fSwingAccumulatedImpulseX = 0.0f;

                    Asura_AVector3 xAxis = xWorldAxisZ ^ xBodyAxisY;
                    xAxis.Normalise();

                    if ((fZZ < 0.0f) != (fYZ < 0.0f))
                    {
                        xAxis = -xAxis;
                    }

                    xConstraint.m_xSwingAxisX = xAxis;
                    xConstraint.m_fSwingInvJacobianDiagonalX = Asura_Physics_Solver_SingleBodyConstraint::CalculateAngularJacobian(xAxis, pxBodyState->m_xWorldInvInertiaTensor);
                    xConstraint.m_bDoSwingX = 1;
                }
                else
                {
                    xConstraint.m_fSwingErrorX = 0.0f;
                    xConstraint.m_bDoSwingX = 0;
                }


                if (m_bUseSwingLimitY && fSwingY > m_fSwingLimitY)
                {
                    xConstraint.m_fSwingErrorY = Asura_Maths::Min<float>(1.0f, (fSwingY / m_fSwingLimitY) - 1.0f) * fPhysicsTimeStep;
                    xConstraint.m_fSwingAccumulatedImpulseY = 0.0f;

                    Asura_AVector3 xAxis = xWorldAxisZ ^ xBodyAxisX;
                    xAxis.Normalise();

                    if ((fZZ < 0.0f) != (fXZ < 0.0f))
                    {
                        xAxis = -xAxis;
                    }

                    xConstraint.m_xSwingAxisY = xAxis;
                    xConstraint.m_fSwingInvJacobianDiagonalY = Asura_Physics_Solver_SingleBodyConstraint::CalculateAngularJacobian(xAxis, pxBodyState->m_xWorldInvInertiaTensor);
                    xConstraint.m_bDoSwingY = 1;
                }
                else
                {
                    xConstraint.m_fSwingErrorY = 0.0f;
                    xConstraint.m_bDoSwingY = 0;
                }
            }


            if (m_bUseTwistLimitZ)

            {
                Asura_Quat xZeroTwist;
                xZeroTwist.RotationFromAToB(xWorldAxisZ, xBodyAxisZ);


                Asura_AVector3 xZeroTwistAxisX = xZeroTwist.RotateVector(xWorldAxisX);



                float fDotXY = xZeroTwistAxisX * xBodyAxisY;
                float fTwist = ApproxAbsArcTan2(fDotXY, xZeroTwistAxisX * xBodyAxisX);

                if (fTwist >= m_fTwistLimitZ)
                {
                    xConstraint.m_fTwistError = Asura_Maths::Min<float>(1.001f, fTwist - m_fTwistLimitZ);
                    xConstraint.m_fAccumulatedTwistImpulse = 0.0f;

                    float fSign = Asura_Maths::Sign(fDotXY);
                    Asura_AVector3 xAxis = xBodyAxisZ * fSign;

                    xConstraint.m_xTwistAxis = xAxis;
                    xConstraint.m_fTwistInvJacobianDiagonal = Asura_Physics_Solver_SingleBodyConstraint::CalculateAngularJacobian(xAxis, pxBodyState->m_xWorldInvInertiaTensor);
                    xConstraint.m_bDoTwistZ = 1;

                } else {

                    xConstraint.m_fTwistError = 0.0f;
                    xConstraint.m_bDoTwistZ = 0;
                }
            }
        }
    }
}
// match: 0x0113EAC0
void Asura_Physics_Constraint_OneBody::ResetConeTwistConstraint(Asura_Physics_Solver_SingleBodyConstraint &xConstraint)
{
    xConstraint.m_xAngularTransformBody = Asura_Maths::IdentityAMatrix3x3;
    xConstraint.m_xRelativePosition = Asura_Maths::ZeroAVector3;
    xConstraint.m_xTargetVelocity = Asura_Maths::ZeroAVector3;
    xConstraint.m_xSwingAxisX = Asura_Maths::ZeroAVector3;
    xConstraint.m_xSwingAxisY = Asura_Maths::ZeroAVector3;
    xConstraint.m_xTwistAxis = Asura_Maths::ZeroAVector3;

    xConstraint.m_fInvJacobianX = 0.0f;
    xConstraint.m_fInvJacobianY = 0.0f;
    xConstraint.m_fInvJacobianZ = 0.0f;

    xConstraint.m_fSwingErrorX = 0.0f;
    xConstraint.m_fSwingAccumulatedImpulseX = 0.0f;
    xConstraint.m_fSwingInvJacobianDiagonalX = 0.0f;

    xConstraint.m_fSwingErrorY = 0.0f;
    xConstraint.m_fSwingAccumulatedImpulseY = 0.0f;
    xConstraint.m_fSwingInvJacobianDiagonalY = 0.0f;

    xConstraint.m_fTwistError = 0.0f;
    xConstraint.m_fAccumulatedTwistImpulse = 0.0f;
    xConstraint.m_fTwistInvJacobianDiagonal = 0.0f;

    xConstraint.m_pxBody = NULL;

    xConstraint.m_bDoSwingX = 0;
    xConstraint.m_bDoSwingY = 0;
    xConstraint.m_bDoTwistZ = 0;
}





// match: 0x0113ED00
Asura_Physics_Constraint_OneBody Asura_Physics_Constraint_OneBody::Create(Asura_Chunk_Stream &xStream)
{
    Asura_Physics_Constraint_OneBody xConstraint;
    xConstraint.ReadFromChunkStream(xStream);
    return xConstraint;
}






// match: 0x0113EDD0
Asura_Physics_Constraint_TwoBody::Asura_Physics_Constraint_TwoBody()
{}



// match: 0x0113EE50
Asura_Physics_Constraint_TwoBody::Asura_Physics_Constraint_TwoBody(const Asura_AVector3 &xConstraintWorldPosition, const Asura_AMatrix3x3 &xConstraintWorldOrientation, const int iHandleA, const int iHandleB)
{
    Initialise(xConstraintWorldPosition, xConstraintWorldOrientation, iHandleA, iHandleB);
}


// match: 0x0113EEF0
Asura_Physics_Constraint_TwoBody::~Asura_Physics_Constraint_TwoBody()
{
    m_xBodyA.RemoveConstraint(this);
    m_xBodyB.RemoveConstraint(this);
}


// match: 0x0113EF70
Asura_Physics_Constraint_TwoBody &Asura_Physics_Constraint_TwoBody::operator=(const Asura_Physics_Constraint_TwoBody &xOther)
{
    Asura_Physics_Constraint::operator=(xOther);
    m_xBodyA.RemoveConstraint(this);
    m_xBodyA = xOther.m_xBodyA;
    m_xBodyA.AddConstraint(this);
    m_xBodyB.RemoveConstraint(this);
    m_xBodyB = xOther.m_xBodyB;
    m_xBodyB.AddConstraint(this);
    return *this;
}





// match: 0x0113F050
void Asura_Physics_Constraint_TwoBody::Initialise(const Asura_AVector3 &xConstraintWorldPosition, const Asura_AMatrix3x3 &xConstraintWorldOrientation, const int iHandleA, const int iHandleB)
{
    m_xBodyA.RemoveConstraint(this);
    m_xBodyA.Initialise(xConstraintWorldPosition, xConstraintWorldOrientation, iHandleA);
    m_xBodyA.AddConstraint(this);
    m_xBodyB.RemoveConstraint(this);
    m_xBodyB.Initialise(xConstraintWorldPosition, xConstraintWorldOrientation, iHandleB);
    m_xBodyB.AddConstraint(this);
    m_bIsValid = m_xBodyA.IsValid() && m_xBodyB.IsValid();
}




// match: 0x0113F1A0
void Asura_Physics_Constraint_TwoBody::SetWorldSpacePosAndOri(const Asura_AVector3 &xConstraintWorldPosition, const Asura_AMatrix3x3 &xConstraintWorldOrientation)
{
    Initialise(xConstraintWorldPosition, xConstraintWorldOrientation, GetHandleA(), GetHandleB());
}


// match: 0x0113F2E0
void Asura_Physics_Constraint_TwoBody::DebugRender() const
{
    Asura_Physics_RigidBodyInstance *const pxInstanceA = FindRigidBodyInstanceA();
    Asura_Physics_RigidBodyInstance *const pxInstanceB = FindRigidBodyInstanceB();
    if (pxInstanceA != NULL && pxInstanceB != NULL)
    {
        const unsigned int uRenderColour = IsAsleep() ? 0xFFFF00FF : 0xFF00FFFF;



        ASURA_ASSERTF(pxInstanceA, "Failed to find Physics rigid body with handle %i", GetHandleA());
        Asura_Vector_3 xWorldPositionA(Asura_Maths::ZeroVector3);
        if (pxInstanceA != NULL)
        {
            xWorldPositionA = pxInstanceA->GetCentreOfMass() + (GetPositionRelativeToA() * pxInstanceA->GetOrientation());
            Asura_Primitive_Render::DrawCrossWorld(xWorldPositionA, uRenderColour, uDBG_RENDER_CROSS_SIZE);
        }






        ASURA_ASSERTF(pxInstanceB, "Failed to find Physics rigid body with handle %i", GetHandleB());
        Asura_Vector_3 xWorldPositionB(Asura_Maths::ZeroVector3);
        if (pxInstanceB != NULL)
        {
            xWorldPositionB = pxInstanceB->GetCentreOfMass() + (GetPositionRelativeToB() * pxInstanceB->GetOrientation());
            Asura_Primitive_Render::DrawCrossWorld(xWorldPositionB, uRenderColour, uDBG_RENDER_CROSS_SIZE);
        }
        Asura_Primitive_Render::DrawLineWorld(xWorldPositionA, xWorldPositionB, uRenderColour);
    }
}









// match: 0x0113F620
void Asura_Physics_Constraint_TwoBody::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_Physics_Constraint::WriteToChunkStream(xStream);
    xStream << CURRENT_CHUNK_VERSION;
    m_xBodyA.WriteToChunkStream(xStream);
    m_xBodyB.WriteToChunkStream(xStream);
}




// match: 0x0113F6B0
void Asura_Physics_Constraint_TwoBody::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Physics_Constraint::ReadFromChunkStream(xStream);
    m_xBodyA.RemoveConstraint(this);
    m_xBodyB.RemoveConstraint(this);
    unsigned int uChunkVersion = 0;
    xStream >> uChunkVersion;
    if (uChunkVersion == CURRENT_CHUNK_VERSION)
    {
        m_xBodyA.ReadFromChunkStream(xStream);
        m_xBodyB.ReadFromChunkStream(xStream);
    }
}






// match: 0x0113F7C0
void Asura_Physics_Constraint_TwoBody::AssignSameIsland()
{
    Asura_Physics_RigidBodyInstance *pxInstanceA = FindRigidBodyInstanceA();
    Asura_Physics_RigidBodyInstance *pxInstanceB = FindRigidBodyInstanceB();

    ASURA_ASSERTF(pxInstanceA, "Failed to find Rigid body with handle %i", GetHandleA());
    ASURA_ASSERTF(pxInstanceB, "Failed to find Rigid body with handle %i", GetHandleB());
    if (pxInstanceA != NULL && pxInstanceB != NULL)
    {
        Asura_Physics_Island::AssignSameIsland<Asura_Physics_RigidBodyInstance, Asura_Physics_RigidBodyInstance>(pxInstanceA, pxInstanceB);
        Asura_Physics_Island *const pxIsland = pxInstanceA->GetIsland() ? pxInstanceA->GetIsland() : pxInstanceB->GetIsland();





        ASURA_ASSERT(pxIsland, "Failed to Assign Constraint to Island");
        if (pxIsland != NULL)
        {
            pxIsland->Add(this);
            if (pxInstanceA->IsAsleep() || pxInstanceB->IsAsleep())
            {
                pxInstanceA->WakeUp();
                pxInstanceB->WakeUp();
                pxIsland->RequestWakeAllObjects();
            }
        }
    }
}





// match: 0x0113FAB0
void Asura_Physics_Constraint_TwoBody::Update()
{
    if (!IsAsleep() && IsValid())
    {
        AssignSameIsland();
        if (m_bIsDestructible)
        {
            Asura_Physics_RigidBodyInstance *const pxInstanceA = FindRigidBodyInstanceA();
            Asura_Physics_RigidBodyInstance *const pxInstanceB = FindRigidBodyInstanceB();




            ASURA_ASSERTF(pxInstanceA, "Failed to find Physics rigid body with handle %i", GetHandleA());
            ASURA_ASSERTF(pxInstanceB, "Failed to find Physics rigid body with handle %i", GetHandleB());
            if (pxInstanceA != NULL && pxInstanceB != NULL)
            {
                Asura_AVector3 xVelocityA = Asura_Maths::ZeroAVector3;
                Asura_AVector3 xVelocityB = Asura_Maths::ZeroAVector3;
                pxInstanceA->CalculateVelocityOfRelativePointOnBody(m_xBodyA.GetRelativePosition(), xVelocityA);
                pxInstanceB->CalculateVelocityOfRelativePointOnBody(m_xBodyB.GetRelativePosition(), xVelocityB);
                const float fPhysicsTimeScale = 1.0f / Asura_Physics_System::GetTimeSlice();
                const float fImpulseThresholdSq = m_fImpulseThreshold * m_fImpulseThreshold;
                const float fImpulseMagnitudeSq = ((xVelocityB - xVelocityA).MagnitudeSquared() * fPhysicsTimeScale) * fPhysicsTimeScale;
                if (fImpulseMagnitudeSq > fImpulseThresholdSq)
                {
                    if (m_bUseDamageHealth)
                    {
                        m_fHealth -= Asura_Maths::Sqrt(fImpulseThresholdSq);
                    }
                    else
                    {
                        m_bDestroyed = 1;
                    }
                }
                if (m_bUseDamageHealth && m_fHealth <= 0.0f)
                {
                    m_bDestroyed = 1;
                    m_fHealth = 0.0f;
                }
            }
        }
        m_bAsleep = 1;
    }
}









// match: 0x0113FE90
void Asura_Physics_Constraint_TwoBody::SetHandleA(int iHandle)
{
    m_xBodyA.RemoveConstraint(this);
    m_xBodyA.SetHandle(iHandle);
    m_xBodyA.AddConstraint(this);
    m_bIsValid = m_xBodyA.IsValid() && m_xBodyB.IsValid();
}



// match: 0x0113FFD0
void Asura_Physics_Constraint_TwoBody::SetHandleB(int iHandle)
{
    m_xBodyB.RemoveConstraint(this);
    m_xBodyB.SetHandle(iHandle);
    m_xBodyB.AddConstraint(this);
    m_bIsValid = m_xBodyA.IsValid() && m_xBodyB.IsValid();
}



// match: 0x011400D0
bool Asura_Physics_Constraint_TwoBody::SetupConeTwist(Asura_Physics_Solver_ConeTwistConstraint &xConstraint, Asura_Physics_Solver_Data *const pxSolver)
{
    if (!IsValid())
    {
        return false;
    }
    Asura_Physics_RigidBodyInstance *const pxInstanceA = FindRigidBodyInstanceA();
    Asura_Physics_RigidBodyInstance *const pxInstanceB = FindRigidBodyInstanceB();


    ASURA_ASSERTF(pxInstanceA, "Failed to find Rigid body with handle %i", GetHandleA());
    ASURA_ASSERTF(pxInstanceB, "Failed to find Rigid body with handle %i", GetHandleB());
    if (pxInstanceA != NULL && pxInstanceB != NULL)
    {
        if (pxInstanceA->IsAsleep()) pxInstanceA->m_bHasAwakePartner = 1;
        if (pxInstanceB->IsAsleep()) pxInstanceB->m_bHasAwakePartner = 1;
        Asura_Physics_Solver_Body *const pxBodyA = pxSolver->FindSolverBody(FindRigidBodyInstanceA(), false);
        Asura_Physics_Solver_Body *const pxBodyB = pxSolver->FindSolverBody(FindRigidBodyInstanceB(), false);



        ASURA_ASSERT(pxBodyA && pxBodyB, "Failed to find solver body referenced by constraint");
        Asura_Physics_SetupConeTwistConstraint(xConstraint, *this, *pxInstanceA, pxBodyA, *pxInstanceB, pxBodyB);
        return true;
    }
    return false;
}


// match: 0x01140390
Asura_Physics_Constraint_TwoBody Asura_Physics_Constraint_TwoBody::Create(Asura_Chunk_Stream &xStream)
{
    Asura_Physics_Constraint_TwoBody xConstraint;
    xConstraint.ReadFromChunkStream(xStream);
    return xConstraint;
}

// data: 0x01BD1A1C
int Asura_Physics_Constraint_System::m_uNextFreeHandle = 0;

// data: 0x01BD1A28
Asura_Physics_Constraint_Collection<Asura_Physics_Constraint_OneBody> Asura_Physics_Constraint_System::s_xOneBodyCollection;

// data: 0x01BD1A3C
Asura_Physics_Constraint_Collection<Asura_Physics_Constraint_TwoBody> Asura_Physics_Constraint_System::s_xTwoBodyCollection;

// match: 0x01140460
void Asura_Physics_Constraint_System::Initialise()
{
    Reset();
}


// match: 0x011404B0
void Asura_Physics_Constraint_System::Shutdown()
{
    Reset();
}


// match: 0x01140500
void Asura_Physics_Constraint_System::Reset()
{
    s_xOneBodyCollection.Clear();
    s_xTwoBodyCollection.Clear();
    m_uNextFreeHandle = 0;
}



// match: 0x01140570
void Asura_Physics_Constraint_System::DebugRender()
{
    for (OneBodyIterator xItr = s_xOneBodyCollection.GetBegin(); xItr.IsIterating(); xItr.Next())
    {
        xItr.GetData().DebugRender();
    }
    for (TwoBodyIterator xItr = s_xTwoBodyCollection.GetBegin(); xItr.IsIterating(); xItr.Next())
    {
        xItr.GetData().DebugRender();
    }
}



// match: 0x01140690
void Asura_Physics_Constraint_System::Update()
{
    s_xOneBodyCollection.EraseDestroyedEntries();
    s_xTwoBodyCollection.EraseDestroyedEntries();
    for (TwoBodyIterator xItr = s_xTwoBodyCollection.GetBegin(); xItr.IsIterating(); xItr.Next())
    {
        xItr.GetData().Update();
    }
    for (OneBodyIterator xItr = s_xOneBodyCollection.GetBegin(); xItr.IsIterating(); xItr.Next())
    {
        xItr.GetData().Update();
    }
}




// match: 0x011407C0
void Asura_Physics_Constraint_System::CountOneBody(unsigned int &uTotal, unsigned int &uActive, unsigned int &uAwake)
{
    s_xOneBodyCollection.Count(uTotal, uActive, uAwake);
}


// match: 0x01140820
void Asura_Physics_Constraint_System::CountTwoBody(unsigned int &uTotal, unsigned int &uActive, unsigned int &uAwake)
{
    s_xTwoBodyCollection.Count(uTotal, uActive, uAwake);
}
