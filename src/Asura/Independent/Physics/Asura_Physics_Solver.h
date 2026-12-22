#pragma once

class Asura_Physics_BodyState;
class Asura_Physics_Island;
class Asura_Physics_Ragdoll;
class Asura_Physics_Ragdoll_CollisionObject;
class Asura_Physics_RigidBodyInstance;
class Asura_Physics_ContactCluster;
class Asura_Physics_Solver_Data;
class Asura_Physics_Solver_Body;
class Asura_Physics_Solver_SingleBodyContact;
class Asura_Physics_Solver_PairingContact;
class Asura_Physics_Solver_SingleBodyConstraint;
class Asura_Physics_Solver_ConeTwistConstraint;

static const float fHIGH_PENETRATION_THRESHOLD = 0.02f;

const float fASURA_CONE_TWIST_CONSTRAINT_MIN_SWING_LIMIT = Pi / 128.0f;
const float fASURA_CONE_TWIST_CONSTRAINT_MIN_TWIST_LIMIT = Pi / 128.0f;

// pdbx: 0x17914, 128 bytes
class Asura_Physics_Solver_Body {
public:
    void Initialise(Asura_Physics_Ragdoll_CollisionObject *);
    void Initialise(Asura_Physics_RigidBodyInstance *);
    void WriteBack();
    /* 0x0000 */ Asura_AMatrix3x3 m_xInvInertiaTensor;
    /* 0x0030 */ Asura_AVector3 m_xLinearVelocity;
    /* 0x0040 */ Asura_AVector3 m_xAngularVelocity;
    /* 0x0050 */ Asura_AVector3 m_xSeparationLinearVelocity;
    /* 0x0060 */ Asura_AVector3 m_xSeparationAngularVelocity;
    /* 0x0070 */ float m_fInvMass;
    /* 0x0074 */ float m_fElasticity;
    /* 0x0078 */ float m_fFriction;
    /* 0x007C */ Asura_Physics_BodyState *m_pxParentBody;
};

// pdbx: 0x17906, 160 bytes
class Asura_Physics_Solver_SingleBodyContact {
public:
    // match: 0x01135480
    static void Solve(Asura_Physics_Solver_SingleBodyContact &xContact)
    {
        if (xContact.m_bSolveClamped)
        {
            Solve_Clamped(xContact);
        }
        else
        {
            Solve_LowPenetration(xContact);
        }
    }
    static void Solve_Clamped(Asura_Physics_Solver_SingleBodyContact &xContact);
    static void Solve_LowPenetration(Asura_Physics_Solver_SingleBodyContact &xContact);
    static void Solve_HighPenetration(Asura_Physics_Solver_SingleBodyContact &xContact);

    static float CalculateAngularJacobian(const Asura_AVector3 &xAxis, const Asura_AMatrix3x3 &xInvInertiaTensor);
    /* 0x0000 */ Asura_AVector3 m_xRel;
    /* 0x0010 */ Asura_AVector3 m_xNormal;
    /* 0x0020 */ Asura_AVector3 m_xTangent;
    /* 0x0030 */ Asura_AVector3 m_xBinormal;
    /* 0x0040 */ Asura_AVector3 m_xAngularComponent_Normal;
    /* 0x0050 */ Asura_AVector3 m_xAngularComponent_Tangent;
    /* 0x0060 */ Asura_AVector3 m_xAngularComponent_Binormal;
    /* 0x0070 */ float m_fAccumulatedImpulse_Normal;
    /* 0x0074 */ float m_fAccumulatedSeparationImpulse_Normal;
    /* 0x0078 */ float m_fInvJacobianDiagonal_Normal;
    /* 0x007C */ float m_fAccumulatedImpulse_Tangent;
    /* 0x0080 */ float m_fInvJacobianDiagonal_Tangent;
    /* 0x0084 */ float m_fAccumulatedImpulse_Binormal;
    /* 0x0088 */ float m_fInvJacobianDiagonal_Binormal;
    /* 0x008C */ float m_fPenetration;
    /* 0x0090 */ float m_fRestitution;
    /* 0x0094:0 */ unsigned int m_bSolveClamped : 1;
    /* 0x0098 */ Asura_Physics_Solver_Body *m_pxBody;

    // match: 0x011344B0
    static float CalculateJacobian(const Asura_AVector3 &xRel, const Asura_AVector3 &xAxis, const Asura_AMatrix3x3 &xInvInertiaTensor, float fInvMass)
    {
        Asura_AVector3 xDenom = xRel ^ xAxis;
        xDenom = xDenom * xInvInertiaTensor;
        xDenom = xDenom ^ xRel;
        float fInvJacobian = (xDenom * xAxis) + fInvMass;
        if (fInvJacobian != 0.0f)
        {
            fInvJacobian = 1.0f / fInvJacobian;
        }
        return fInvJacobian;
    }
};

// pdbx: 0x17922, 224 bytes
class Asura_Physics_Solver_PairingContact {
public:
    static void Solve_LowPenetration(Asura_Physics_Solver_PairingContact &xContact);
    static void Solve_HighPenetration(Asura_Physics_Solver_PairingContact &xContact);

    /* 0x0000 */ Asura_AVector3 m_xRelA;
    /* 0x0010 */ Asura_AVector3 m_xRelB;
    /* 0x0020 */ Asura_AVector3 m_xNormal;
    /* 0x0030 */ Asura_AVector3 m_xTangent;
    /* 0x0040 */ Asura_AVector3 m_xBinormal;
    /* 0x0050 */ Asura_AVector3 m_xAngularComponentBodyA_Normal;
    /* 0x0060 */ Asura_AVector3 m_xAngularComponentBodyA_Tangent;
    /* 0x0070 */ Asura_AVector3 m_xAngularComponentBodyA_Binormal;
    /* 0x0080 */ Asura_AVector3 m_xAngularComponentBodyB_Normal;
    /* 0x0090 */ Asura_AVector3 m_xAngularComponentBodyB_Tangent;
    /* 0x00A0 */ Asura_AVector3 m_xAngularComponentBodyB_Binormal;
    /* 0x00B0 */ float m_fAccumulatedImpulse_Normal;
    /* 0x00B4 */ float m_fAccumulatedSeparationImpulse_Normal;
    /* 0x00B8 */ float m_fInvJacobianDiagonal_Normal;
    /* 0x00BC */ float m_fAccumulatedImpulse_Tangent;
    /* 0x00C0 */ float m_fInvJacobianDiagonal_Tangent;
    /* 0x00C4 */ float m_fAccumulatedImpulse_Binormal;
    /* 0x00C8 */ float m_fInvJacobianDiagonal_Binormal;
    /* 0x00CC */ float m_fPenetration;
    /* 0x00D0 */ float m_fRestitution;
    /* 0x00D4 */ Asura_Physics_Solver_Body *m_pxBodyA;
    /* 0x00D8 */ Asura_Physics_Solver_Body *m_pxBodyB;

    // match: 0x01134E60
    static float CalculateJacobian(const Asura_AVector3 &xRelA, const Asura_AVector3 &xRelB, const Asura_AVector3 &xAxis, const Asura_AMatrix3x3 &xInvInertiaTensorA, float fInvMassA, const Asura_AMatrix3x3 &xInvInertiaTensorB, float fInvMassB)
    {
        Asura_AVector3 xDenomA = xRelA ^ xAxis;
        Asura_AVector3 xDenomB = xRelB ^ xAxis;
        xDenomA = xDenomA * xInvInertiaTensorA;
        xDenomB = xDenomB * xInvInertiaTensorB;
        Asura_AVector3 xDenom = (xDenomA ^ xRelA) + (xDenomB ^ xRelB);
        float fInvJacobian = (fInvMassA + fInvMassB) + (xDenom * xAxis);
        if (fInvJacobian != 0.0f)
        {
            fInvJacobian = 1.0f / fInvJacobian;
        }
        return fInvJacobian;
    }
};

// pdbx: 0x1793C, 192 bytes
class Asura_Physics_Solver_SingleBodyConstraint {
public:
    // match: 0x01135950
    // stop: temp layout: $T wrap (13 slots, frame +0x10)
    static void Solve(Asura_Physics_Solver_SingleBodyConstraint &xContact)
    {
        Asura_Physics_Solver_Body &xBody = *xContact.m_pxBody;
        Asura_AMatrix3x3 xMatrix = xContact.m_xAngularTransformBody;
        Asura_AVector3 xBody_LinearVelocity = xBody.m_xLinearVelocity;
        Asura_AVector3 xBody_AngularVelocity = xBody.m_xAngularVelocity;
        const float fInvMass = xBody.m_fInvMass;

        Asura_AVector3 xVelocity = xContact.m_xTargetVelocity + xBody_LinearVelocity + (xBody_AngularVelocity ^ xContact.m_xRelativePosition);
        const float fImpulseX = xVelocity.GetX() * xContact.m_fInvJacobianX;
        const float fImpulseY = xVelocity.GetY() * xContact.m_fInvJacobianY;
        const float fImpulseZ = xVelocity.GetZ() * xContact.m_fInvJacobianZ;
        Asura_AVector3 xImpulse(fImpulseX, fImpulseY, fImpulseZ);

        xBody_LinearVelocity -= xImpulse * fInvMass;
        xBody_AngularVelocity -= xImpulse * xMatrix;

        if (xContact.m_bDoSwingX || xContact.m_bDoSwingY || xContact.m_bDoTwistZ)
        {
            Asura_AMatrix3x3 xBodyInvInertiaTensor = xBody.m_xInvInertiaTensor;
            if (xContact.m_bDoSwingX)
            {
                Asura_AVector3 xRelativeAngularVelocity = xBody_AngularVelocity;
                float fRelativeSpeed = xContact.m_xSwingAxisX * xRelativeAngularVelocity;
                float fImpulse = (xContact.m_fSwingErrorX - fRelativeSpeed) * xContact.m_fSwingInvJacobianDiagonalX;
                float fOldImpulse = xContact.m_fSwingAccumulatedImpulseX;
                xContact.m_fSwingAccumulatedImpulseX = Asura_Maths::Max<float>(0.0f, fOldImpulse + fImpulse);
                fImpulse = xContact.m_fSwingAccumulatedImpulseX - fOldImpulse;
                Asura_AVector3 xImpulse = xContact.m_xSwingAxisX * fImpulse;
                xBody_AngularVelocity += xImpulse * xBodyInvInertiaTensor;
            }
            if (xContact.m_bDoSwingY)
            {
                Asura_AVector3 xRelativeAngularVelocity = xBody_AngularVelocity;
                float fRelativeSpeed = xContact.m_xSwingAxisY * xRelativeAngularVelocity;
                float fImpulse = (xContact.m_fSwingErrorY - fRelativeSpeed) * xContact.m_fSwingInvJacobianDiagonalY;
                float fOldImpulse = xContact.m_fSwingAccumulatedImpulseY;
                xContact.m_fSwingAccumulatedImpulseY = Asura_Maths::Max<float>(0.0f, fOldImpulse + fImpulse);
                fImpulse = xContact.m_fSwingAccumulatedImpulseY - fOldImpulse;
                Asura_AVector3 xImpulse = xContact.m_xSwingAxisY * fImpulse;
                xBody_AngularVelocity += xImpulse * xBodyInvInertiaTensor;
            }
            if (xContact.m_bDoTwistZ)
            {
                Asura_AVector3 xRelativeAngularVelocity = xBody_AngularVelocity;
                float fRelativeSpeed = (xContact.m_xTwistAxis * xRelativeAngularVelocity) * 1.0f;
                float fImpulse = (xContact.m_fTwistError - fRelativeSpeed) * xContact.m_fTwistInvJacobianDiagonal;
                float fOldImpulse = xContact.m_fAccumulatedTwistImpulse;
                xContact.m_fAccumulatedTwistImpulse = Asura_Maths::Max<float>(0.0f, fOldImpulse + fImpulse);
                fImpulse = xContact.m_fAccumulatedTwistImpulse - fOldImpulse;
                Asura_AVector3 xImpulse = xContact.m_xTwistAxis * fImpulse;
                xBody_AngularVelocity += xImpulse * xBodyInvInertiaTensor;
            }
        }

        xBody.m_xLinearVelocity = xBody_LinearVelocity;
        xBody.m_xAngularVelocity = xBody_AngularVelocity;
    }

    // match: 0x011354F0
    void CalculateJacobians()
    {
        Asura_AVector3 xAxisX(1.0f, 0.0f, 0.0f);
        Asura_AVector3 xAxisY(0.0f, 1.0f, 0.0f);
        Asura_AVector3 xAxisZ(0.0f, 0.0f, 1.0f);

        m_fInvJacobianX = CalculateJacobian(m_xRelativePosition, xAxisX, m_pxBody->m_xInvInertiaTensor, m_pxBody->m_fInvMass);
        m_fInvJacobianY = CalculateJacobian(m_xRelativePosition, xAxisY, m_pxBody->m_xInvInertiaTensor, m_pxBody->m_fInvMass);
        m_fInvJacobianZ = CalculateJacobian(m_xRelativePosition, xAxisZ, m_pxBody->m_xInvInertiaTensor, m_pxBody->m_fInvMass);

        Asura_AVector3 xBodyAngularComponentX = (m_xRelativePosition ^ xAxisX) * m_pxBody->m_xInvInertiaTensor;
        Asura_AVector3 xBodyAngularComponentY = (m_xRelativePosition ^ xAxisY) * m_pxBody->m_xInvInertiaTensor;
        Asura_AVector3 xBodyAngularComponentZ = (m_xRelativePosition ^ xAxisZ) * m_pxBody->m_xInvInertiaTensor;

        m_xAngularTransformBody = Asura_AMatrix3x3(xBodyAngularComponentX, xBodyAngularComponentY, xBodyAngularComponentZ);
    }

    /* 0x0000 */ Asura_AMatrix3x3 m_xAngularTransformBody;
    /* 0x0030 */ Asura_AVector3 m_xRelativePosition;
    /* 0x0040 */ Asura_AVector3 m_xTargetVelocity;
    /* 0x0050 */ Asura_AVector3 m_xSwingAxisX;
    /* 0x0060 */ Asura_AVector3 m_xSwingAxisY;
    /* 0x0070 */ Asura_AVector3 m_xTwistAxis;
    /* 0x0080 */ float m_fInvJacobianX;
    /* 0x0084 */ float m_fInvJacobianY;
    /* 0x0088 */ float m_fInvJacobianZ;
    /* 0x008C */ float m_fSwingErrorX;
    /* 0x0090 */ float m_fSwingAccumulatedImpulseX;
    /* 0x0094 */ float m_fSwingInvJacobianDiagonalX;
    /* 0x0098 */ float m_fSwingErrorY;
    /* 0x009C */ float m_fSwingAccumulatedImpulseY;
    /* 0x00A0 */ float m_fSwingInvJacobianDiagonalY;
    /* 0x00A4 */ float m_fTwistError;
    /* 0x00A8 */ float m_fAccumulatedTwistImpulse;
    /* 0x00AC */ float m_fTwistInvJacobianDiagonal;
    /* 0x00B0 */ Asura_Physics_Solver_Body *m_pxBody;
    /* 0x00B4:0 */ unsigned int m_bDoSwingX : 1;
    /* 0x00B4:1 */ unsigned int m_bDoSwingY : 1;
    /* 0x00B4:2 */ unsigned int m_bDoTwistZ : 1;

    static float CalculateAngularJacobian(const Asura_AVector3 &, const Asura_AMatrix3x3 &);

    // match: 0x01135830
    static float CalculateJacobian(const Asura_AVector3 &xRel, const Asura_AVector3 &xAxis, const Asura_AMatrix3x3 &xInvInertiaTensor, float fInvMass)
    {
        Asura_AVector3 xDenom = xRel ^ xAxis;
        xDenom = xDenom * xInvInertiaTensor;
        xDenom = xDenom ^ xRel;
        float fInvJacobian = (xDenom * xAxis) + fInvMass;
        if (fInvJacobian != 0.0f)
        {
            fInvJacobian = 1.0f / fInvJacobian;
        }
        return fInvJacobian;
    }
};

// pdbx: 0x17930, 256 bytes
class Asura_Physics_Solver_ConeTwistConstraint {
public:
    // match: 0x011368E0
    // stop: temp layout: $T wrap (19 slots, frame +0x10)
    static void Solve(Asura_Physics_Solver_ConeTwistConstraint &xContact)
    {
        Asura_Physics_Solver_Body &xBodyA = *xContact.m_pxBodyA;
        Asura_Physics_Solver_Body &xBodyB = *xContact.m_pxBodyB;
        Asura_AMatrix3x3 xMatrixA = xContact.m_xAngularTransformBodyA;
        Asura_AMatrix3x3 xMatrixB = xContact.m_xAngularTransformBodyB;
        Asura_AVector3 xBodyA_LinearVelocity = xBodyA.m_xLinearVelocity;
        Asura_AVector3 xBodyA_AngularVelocity = xBodyA.m_xAngularVelocity;
        Asura_AVector3 xBodyB_LinearVelocity = xBodyB.m_xLinearVelocity;
        Asura_AVector3 xBodyB_AngularVelocity = xBodyB.m_xAngularVelocity;

        Asura_AVector3 xVelocityA = xBodyA_LinearVelocity + (xBodyA_AngularVelocity ^ xContact.m_xRelA);
        Asura_AVector3 xVelocityB = xBodyB_LinearVelocity + (xBodyB_AngularVelocity ^ xContact.m_xRelB);
        Asura_AVector3 xImpulse = (xContact.m_xTargetVelocity * s_fLinearPositionCoefficient) - ((xVelocityA - xVelocityB) * s_fLinearVelocityCoefficient);
        xImpulse.SetX(xImpulse.GetX() * xContact.m_fInvJacobianX);
        xImpulse.SetY(xImpulse.GetY() * xContact.m_fInvJacobianY);
        xImpulse.SetZ(xImpulse.GetZ() * xContact.m_fInvJacobianZ);

        Asura_AVector3 xAngularImpulseA = xImpulse * xMatrixA;
        Asura_AVector3 xAngularImpulseB = xImpulse * xMatrixB;

        const float fInvMassA = xBodyA.m_fInvMass;
        const float fInvMassB = xBodyB.m_fInvMass;

        xBodyA_LinearVelocity += xImpulse * fInvMassA;
        xBodyB_LinearVelocity -= xImpulse * fInvMassB;
        xBodyA_AngularVelocity += xAngularImpulseA;
        xBodyB_AngularVelocity -= xAngularImpulseB;

        if (xContact.m_bDoSwingX || xContact.m_bDoTwistZ)
        {
            Asura_AMatrix3x3 xBodyAInvInertiaTensor = xBodyA.m_xInvInertiaTensor;
            Asura_AMatrix3x3 xBodyBInvInertiaTensor = xBodyB.m_xInvInertiaTensor;

            if (xContact.m_bDoSwingX)
            {
                Asura_AVector3 xRelativeAngularVelocity = xBodyA_AngularVelocity - xBodyB_AngularVelocity;
                float fRelativeSpeed = xContact.m_xSwingAxisX * xRelativeAngularVelocity;
                float fImpulse = ((xContact.m_fSwingErrorX * s_fAngularPositionCoefficient) - (fRelativeSpeed * s_fAngularVelocityCoefficient)) * xContact.m_fSwingInvJacobianDiagonalX;
                float fOldImpulse = xContact.m_fSwingAccumulatedImpulseX;
                xContact.m_fSwingAccumulatedImpulseX = Asura_Maths::Max<float>(0.0f, fOldImpulse + fImpulse);
                fImpulse = xContact.m_fSwingAccumulatedImpulseX - fOldImpulse;
                Asura_AVector3 xImpulse = xContact.m_xSwingAxisX * fImpulse;
                xBodyA_AngularVelocity += xImpulse * xBodyAInvInertiaTensor;
                xBodyB_AngularVelocity -= xImpulse * xBodyBInvInertiaTensor;
            }
            if (xContact.m_bDoSwingY)
            {
                Asura_AVector3 xRelativeAngularVelocity = xBodyA_AngularVelocity - xBodyB_AngularVelocity;
                float fRelativeSpeed = xContact.m_xSwingAxisY * xRelativeAngularVelocity;
                float fImpulse = ((xContact.m_fSwingErrorY * s_fAngularPositionCoefficient) - (fRelativeSpeed * s_fAngularVelocityCoefficient)) * xContact.m_fSwingInvJacobianDiagonalY;
                float fOldImpulse = xContact.m_fSwingAccumulatedImpulseY;
                xContact.m_fSwingAccumulatedImpulseY = Asura_Maths::Max<float>(0.0f, fOldImpulse + fImpulse);
                fImpulse = xContact.m_fSwingAccumulatedImpulseY - fOldImpulse;
                Asura_AVector3 xImpulse = xContact.m_xSwingAxisY * fImpulse;
                xBodyA_AngularVelocity += xImpulse * xBodyAInvInertiaTensor;
                xBodyB_AngularVelocity -= xImpulse * xBodyBInvInertiaTensor;
            }
            if (xContact.m_bDoTwistZ)
            {
                Asura_AVector3 xRelativeAngularVelocity = xBodyA_AngularVelocity - xBodyB_AngularVelocity;
                float fRelativeSpeed = xContact.m_xTwistAxis * xRelativeAngularVelocity;
                float fImpulse = ((xContact.m_fTwistError * s_fAngularPositionCoefficient) - (fRelativeSpeed * s_fAngularVelocityCoefficient)) * xContact.m_fTwistInvJacobianDiagonal;
                float fOldImpulse = xContact.m_fAccumulatedTwistImpulse;
                xContact.m_fAccumulatedTwistImpulse = Asura_Maths::Max<float>(0.0f, fOldImpulse + fImpulse);
                fImpulse = xContact.m_fAccumulatedTwistImpulse - fOldImpulse;
                Asura_AVector3 xImpulse = xContact.m_xTwistAxis * fImpulse;
                xBodyA_AngularVelocity += xImpulse * xBodyAInvInertiaTensor;
                xBodyB_AngularVelocity -= xImpulse * xBodyBInvInertiaTensor;
            }
        }

        xBodyA.m_xLinearVelocity = xBodyA_LinearVelocity;
        xBodyA.m_xAngularVelocity = xBodyA_AngularVelocity;
        xBodyB.m_xLinearVelocity = xBodyB_LinearVelocity;
        xBodyB.m_xAngularVelocity = xBodyB_AngularVelocity;
    }

    // match: 0x011361F0
    void CalculateJacobians()
    {
        Asura_AVector3 xAxisX(1.0f, 0.0f, 0.0f);
        Asura_AVector3 xAxisY(0.0f, 1.0f, 0.0f);
        Asura_AVector3 xAxisZ(0.0f, 0.0f, 1.0f);

        m_fInvJacobianX = CalculateJacobian(m_xRelA, m_xRelB, xAxisX, m_pxBodyA->m_xInvInertiaTensor, m_pxBodyA->m_fInvMass, m_pxBodyB->m_xInvInertiaTensor, m_pxBodyB->m_fInvMass);
        m_fInvJacobianY = CalculateJacobian(m_xRelA, m_xRelB, xAxisY, m_pxBodyA->m_xInvInertiaTensor, m_pxBodyA->m_fInvMass, m_pxBodyB->m_xInvInertiaTensor, m_pxBodyB->m_fInvMass);
        m_fInvJacobianZ = CalculateJacobian(m_xRelA, m_xRelB, xAxisZ, m_pxBodyA->m_xInvInertiaTensor, m_pxBodyA->m_fInvMass, m_pxBodyB->m_xInvInertiaTensor, m_pxBodyB->m_fInvMass);

        Asura_AVector3 xBodyAAngularComponentX = (m_xRelA ^ xAxisX) * m_pxBodyA->m_xInvInertiaTensor;
        Asura_AVector3 xBodyAAngularComponentY = (m_xRelA ^ xAxisY) * m_pxBodyA->m_xInvInertiaTensor;
        Asura_AVector3 xBodyAAngularComponentZ = (m_xRelA ^ xAxisZ) * m_pxBodyA->m_xInvInertiaTensor;
        Asura_AVector3 xBodyBAngularComponentX = (m_xRelB ^ xAxisX) * m_pxBodyB->m_xInvInertiaTensor;
        Asura_AVector3 xBodyBAngularComponentY = (m_xRelB ^ xAxisY) * m_pxBodyB->m_xInvInertiaTensor;
        Asura_AVector3 xBodyBAngularComponentZ = (m_xRelB ^ xAxisZ) * m_pxBodyB->m_xInvInertiaTensor;

        m_xAngularTransformBodyA = Asura_AMatrix3x3(xBodyAAngularComponentX, xBodyAAngularComponentY, xBodyAAngularComponentZ);
        m_xAngularTransformBodyB = Asura_AMatrix3x3(xBodyBAngularComponentX, xBodyBAngularComponentY, xBodyBAngularComponentZ);
    }

    /* 0x0000 */ Asura_AMatrix3x3 m_xAngularTransformBodyA;
    /* 0x0030 */ Asura_AMatrix3x3 m_xAngularTransformBodyB;
    /* 0x0060 */ Asura_AVector3 m_xRelA;
    /* 0x0070 */ Asura_AVector3 m_xRelB;
    /* 0x0080 */ Asura_AVector3 m_xTargetVelocity;
    /* 0x0090 */ Asura_AVector3 m_xSwingAxisX;
    /* 0x00A0 */ Asura_AVector3 m_xSwingAxisY;
    /* 0x00B0 */ Asura_AVector3 m_xTwistAxis;
    /* 0x00C0 */ float m_fInvJacobianX;
    /* 0x00C4 */ float m_fInvJacobianY;
    /* 0x00C8 */ float m_fInvJacobianZ;
    /* 0x00CC */ float m_fSwingErrorX;
    /* 0x00D0 */ float m_fSwingAccumulatedImpulseX;
    /* 0x00D4 */ float m_fSwingInvJacobianDiagonalX;
    /* 0x00D8 */ float m_fSwingErrorY;
    /* 0x00DC */ float m_fSwingAccumulatedImpulseY;
    /* 0x00E0 */ float m_fSwingInvJacobianDiagonalY;
    /* 0x00E4 */ float m_fTwistError;
    /* 0x00E8 */ float m_fAccumulatedTwistImpulse;
    /* 0x00EC */ float m_fTwistInvJacobianDiagonal;
    /* 0x00F0 */ Asura_Physics_Solver_Body *m_pxBodyA;
    /* 0x00F4 */ Asura_Physics_Solver_Body *m_pxBodyB;
    /* 0x00F8:0 */ unsigned int m_bDoSwingX : 1;
    /* 0x00F8:1 */ unsigned int m_bDoSwingY : 1;
    /* 0x00F8:2 */ unsigned int m_bDoTwistZ : 1;
    static float s_fAngularPositionCoefficient;
    static float s_fAngularVelocityCoefficient;
    static float s_fLinearPositionCoefficient;
    static float s_fLinearVelocityCoefficient;

    static float CalculateAngularJacobian(const Asura_AVector3 &, const Asura_AMatrix3x3 &, const Asura_AMatrix3x3 &);

    // match: 0x01136720
    static float CalculateJacobian(const Asura_AVector3 &xRelA, const Asura_AVector3 &xRelB, const Asura_AVector3 &xAxis, const Asura_AMatrix3x3 &xInvInertiaTensorA, float fInvMassA, const Asura_AMatrix3x3 &xInvInertiaTensorB, float fInvMassB)
    {
        Asura_AVector3 xDenomA = xRelA ^ xAxis;
        Asura_AVector3 xDenomB = xRelB ^ xAxis;
        xDenomA = xDenomA * xInvInertiaTensorA;
        xDenomB = xDenomB * xInvInertiaTensorB;
        Asura_AVector3 xDenom = (xDenomA ^ xRelA) + (xDenomB ^ xRelB);
        float fInvJacobian = (fInvMassA + fInvMassB) + (xDenom * xAxis);
        if (fInvJacobian != 0.0f)
        {
            fInvJacobian = 1.0f / fInvJacobian;
        }
        return fInvJacobian;
    }
};

// pdbx: 0x1794D, 64 bytes
class Asura_Physics_Solver_Data {
public:
    // match: 0x01132F60
    void Reset()
    {
        m_uNumberOfSolverBodies = 0;
        m_uNumberOfSingleBodyContacts = 0;
        m_uNumberOfPairingContacts = 0;
        m_uNumberOfConeTwistConstraints = 0;
        m_uNumberOfSingleBodyConstraints = 0;
    }

    // match: 0x0110B670
    Asura_Physics_Solver_Body *GetBodiesArray()
    {
        void *const pSolverData = this + 1;
        return static_cast<Asura_Physics_Solver_Body *>(pSolverData);
    }

    // match: 0x011330A0
    Asura_Physics_Solver_PairingContact *GetPairingContactsArray()
    {
        return static_cast<Asura_Physics_Solver_PairingContact *>(static_cast<void *>(GetBodiesArray() + m_uNumberOfSolverBodies));
    }

    // match: 0x01133040
    Asura_Physics_Solver_SingleBodyContact *GetSingleBodyContacts()
    {
        return static_cast<Asura_Physics_Solver_SingleBodyContact *>(static_cast<void *>(GetPairingContactsArray() + m_uNumberOfPairingContacts));
    }

    // match: 0x01132FE0
    Asura_Physics_Solver_ConeTwistConstraint *GetConeTwistConstraints()
    {
        return static_cast<Asura_Physics_Solver_ConeTwistConstraint *>(static_cast<void *>(GetSingleBodyContacts() + m_uNumberOfSingleBodyContacts));
    }

    // match: 0x01133100
    Asura_Physics_Solver_SingleBodyConstraint *GetSingleBodyConstraints()
    {
        return static_cast<Asura_Physics_Solver_SingleBodyConstraint *>(static_cast<void *>(GetConeTwistConstraints() + m_uNumberOfConeTwistConstraints));
    }

    // match: 0x01133160
    unsigned int GetDataSize() const
    {
        unsigned int uBytes = m_uNumberOfSolverBodies * sizeof(Asura_Physics_Solver_Body);
        uBytes += m_uNumberOfSingleBodyContacts * sizeof(Asura_Physics_Solver_SingleBodyContact);
        uBytes += m_uNumberOfPairingContacts * sizeof(Asura_Physics_Solver_PairingContact);
        uBytes += m_uNumberOfConeTwistConstraints * sizeof(Asura_Physics_Solver_ConeTwistConstraint);
        uBytes += m_uNumberOfSingleBodyConstraints * sizeof(Asura_Physics_Solver_SingleBodyConstraint);
        return uBytes;
    }

    // match: 0x01133200
    void Finalise()
    {
        m_uDataSizeInBytes = GetDataSize();
        void *const pSolverData = this + 1;
        m_uDataAddress = reinterpret_cast<unsigned int>(pSolverData); // RULE-EXCEPTION: R4, solver stores pointer as uint32 DMA address
    }

    template <typename T>
    Asura_Physics_Solver_Body *FindSolverBody(T *const pxObject, bool bAddIfNotFound);

    template <typename T1, typename T2>
    void AddPairingContact(T1 *pxObjectA, const Asura_AVector3 &xRelA, T2 *pxObjectB, const Asura_AVector3 &xRelB, const Asura_AVector3 &xNormal, float fPenetration);

    void AddPairingContact(Asura_Physics_Solver_Body *, const Asura_AVector3 &, Asura_Physics_Solver_Body *, const Asura_AVector3 &, const Asura_AVector3 &, float);

    /* 0x0000 */ unsigned int m_uNumberOfSolverBodies;
    /* 0x0004 */ unsigned int m_uNumberOfPairingContacts;
    /* 0x0008 */ unsigned int m_uNumberOfSingleBodyContacts;
    /* 0x000C */ unsigned int m_uNumberOfConeTwistConstraints;
    /* 0x0010 */ unsigned int m_uNumberOfSingleBodyConstraints;
    /* 0x0014 */ unsigned int m_uDataSizeInBytes;
    /* 0x0018 */ unsigned int m_uUseClampedContactSolver;
    /* 0x001C */ unsigned int m_uDummy0;
    /* 0x0020 */ float m_fAngularPositionCoefficient;
    /* 0x0024 */ float m_fAngularVelocityCoefficient;
    /* 0x0028 */ float m_fLinearPositionCoefficient;
    /* 0x002C */ float m_fLinearVelocityCoefficient;
    union {
        /* 0x0030 */ unsigned int m_uBlockFreeAddress;
        /* 0x0030 */ unsigned int m_auDummy1[2];
    };
    union {
        /* 0x0038 */ unsigned int m_uDataAddress;
        /* 0x0038 */ unsigned int m_auDummy2[2];
    };
};
// match: 0x01137540
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
inline void Asura_Physics_Solver_PairingContact::Solve_LowPenetration(Asura_Physics_Solver_PairingContact &xContact)
{
    Asura_Physics_Solver_Body &xBodyA = *xContact.m_pxBodyA;
    Asura_Physics_Solver_Body &xBodyB = *xContact.m_pxBodyB;

    Asura_AVector3 xImpactVelocity = xBodyA.m_xLinearVelocity + (xBodyA.m_xAngularVelocity ^ xContact.m_xRelA);
    xImpactVelocity -= xBodyB.m_xLinearVelocity + (xBodyB.m_xAngularVelocity ^ xContact.m_xRelB);

    float fNormalVelocity = xImpactVelocity * xContact.m_xNormal;
    float fPenetrationCorrection = (xContact.m_fPenetration < fHIGH_PENETRATION_THRESHOLD) ? xContact.m_fPenetration : 0.0f;
    float fVelocityCorrection = xContact.m_fRestitution - fNormalVelocity;
    float fNormalImpulse = (fPenetrationCorrection + fVelocityCorrection) * xContact.m_fInvJacobianDiagonal_Normal;

    float fOldNormalImpulse = xContact.m_fAccumulatedImpulse_Normal;
    xContact.m_fAccumulatedImpulse_Normal = Asura_Maths::Max<float>(0.0f, fOldNormalImpulse + fNormalImpulse);
    fNormalImpulse = xContact.m_fAccumulatedImpulse_Normal - fOldNormalImpulse;

    xBodyA.m_xLinearVelocity += xContact.m_xNormal * fNormalImpulse * xBodyA.m_fInvMass;
    xBodyA.m_xAngularVelocity += xContact.m_xAngularComponentBodyA_Normal * fNormalImpulse;
    xBodyB.m_xLinearVelocity -= xContact.m_xNormal * fNormalImpulse * xBodyB.m_fInvMass;
    xBodyB.m_xAngularVelocity -= xContact.m_xAngularComponentBodyB_Normal * fNormalImpulse;

    fNormalImpulse = xContact.m_fAccumulatedImpulse_Normal;
    if (fNormalImpulse > 0.0f)
    {
        float fFriction = xBodyA.m_fFriction * xBodyB.m_fFriction;
        float fFrictionLimit = fNormalImpulse * fFriction;

        {
            Asura_AVector3 xVelocity = xBodyA.m_xLinearVelocity + (xBodyA.m_xAngularVelocity ^ xContact.m_xRelA);
            xVelocity -= xBodyB.m_xLinearVelocity + (xBodyB.m_xAngularVelocity ^ xContact.m_xRelB);

            float fTangentialVelocity = xVelocity * xContact.m_xTangent;
            float fImpulse = -fTangentialVelocity * xContact.m_fInvJacobianDiagonal_Tangent;
            float fOldTangentialImpulse = xContact.m_fAccumulatedImpulse_Tangent;
            xContact.m_fAccumulatedImpulse_Tangent = fOldTangentialImpulse + fImpulse;
            xContact.m_fAccumulatedImpulse_Tangent = Asura_Maths::Max<float>(xContact.m_fAccumulatedImpulse_Tangent, -fFrictionLimit);
            xContact.m_fAccumulatedImpulse_Tangent = Asura_Maths::Min<float>(xContact.m_fAccumulatedImpulse_Tangent, +fFrictionLimit);
            fImpulse = xContact.m_fAccumulatedImpulse_Tangent - fOldTangentialImpulse;

            xBodyA.m_xLinearVelocity += xContact.m_xTangent * fImpulse * xBodyA.m_fInvMass;
            xBodyA.m_xAngularVelocity += xContact.m_xAngularComponentBodyA_Tangent * fImpulse;
            xBodyB.m_xLinearVelocity -= xContact.m_xTangent * fImpulse * xBodyB.m_fInvMass;
            xBodyB.m_xAngularVelocity -= xContact.m_xAngularComponentBodyB_Tangent * fImpulse;
        }

        {
            Asura_AVector3 xVelocity = xBodyA.m_xLinearVelocity + (xBodyA.m_xAngularVelocity ^ xContact.m_xRelA);
            xVelocity -= xBodyB.m_xLinearVelocity + (xBodyB.m_xAngularVelocity ^ xContact.m_xRelB);

            float fTangentialVelocity = xVelocity * xContact.m_xBinormal;
            float fImpulse = -fTangentialVelocity * xContact.m_fInvJacobianDiagonal_Binormal;
            float fOldTangentialImpulse = xContact.m_fAccumulatedImpulse_Binormal;
            xContact.m_fAccumulatedImpulse_Binormal = fOldTangentialImpulse + fImpulse;
            xContact.m_fAccumulatedImpulse_Binormal = Asura_Maths::Max<float>(xContact.m_fAccumulatedImpulse_Binormal, -fFrictionLimit);
            xContact.m_fAccumulatedImpulse_Binormal = Asura_Maths::Min<float>(xContact.m_fAccumulatedImpulse_Binormal, +fFrictionLimit);
            fImpulse = xContact.m_fAccumulatedImpulse_Binormal - fOldTangentialImpulse;

            xBodyA.m_xLinearVelocity += xContact.m_xBinormal * fImpulse * xBodyA.m_fInvMass;
            xBodyA.m_xAngularVelocity += xContact.m_xAngularComponentBodyA_Binormal * fImpulse;
            xBodyB.m_xLinearVelocity -= xContact.m_xBinormal * fImpulse * xBodyB.m_fInvMass;
            xBodyB.m_xAngularVelocity -= xContact.m_xAngularComponentBodyB_Binormal * fImpulse;
        }
    }
}
// match: 0x01137E70
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
inline void Asura_Physics_Solver_PairingContact::Solve_HighPenetration(Asura_Physics_Solver_PairingContact &xContact)
{
    Asura_Physics_Solver_Body &xBodyA = *xContact.m_pxBodyA;
    Asura_Physics_Solver_Body &xBodyB = *xContact.m_pxBodyB;

    Asura_AVector3 xVelocity = xBodyA.m_xSeparationLinearVelocity + (xBodyA.m_xSeparationAngularVelocity ^ xContact.m_xRelA);
    xVelocity -= xBodyB.m_xSeparationLinearVelocity + (xBodyB.m_xSeparationAngularVelocity ^ xContact.m_xRelB);

    float fNormalVelocity = xVelocity * xContact.m_xNormal;
    float fPenetrationCorrection = Asura_Maths::Max<float>(xContact.m_fPenetration, xContact.m_fRestitution);
    float fVelocityCorrection = -fNormalVelocity;
    float fNormalImpulse = (fPenetrationCorrection + fVelocityCorrection) * xContact.m_fInvJacobianDiagonal_Normal;

    float fOldNormalImpulse = xContact.m_fAccumulatedSeparationImpulse_Normal;
    xContact.m_fAccumulatedSeparationImpulse_Normal = Asura_Maths::Max<float>(0.0f, fOldNormalImpulse + fNormalImpulse);
    fNormalImpulse = xContact.m_fAccumulatedSeparationImpulse_Normal - fOldNormalImpulse;

    xBodyA.m_xSeparationLinearVelocity += xContact.m_xNormal * fNormalImpulse * xBodyA.m_fInvMass;
    xBodyA.m_xSeparationAngularVelocity += xContact.m_xAngularComponentBodyA_Normal * fNormalImpulse;
    xBodyB.m_xSeparationLinearVelocity -= xContact.m_xNormal * fNormalImpulse * xBodyB.m_fInvMass;
    xBodyB.m_xSeparationAngularVelocity -= xContact.m_xAngularComponentBodyB_Normal * fNormalImpulse;
}
// match: 0x01138170
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
inline void Asura_Physics_Solver_SingleBodyContact::Solve_Clamped(Asura_Physics_Solver_SingleBodyContact &xContact)
{
    Asura_Physics_Solver_Body *pxBody = xContact.m_pxBody;
    Asura_AVector3 xImpactVelocity = pxBody->m_xLinearVelocity + (pxBody->m_xAngularVelocity ^ xContact.m_xRel);
    float fNormalVelocity = xImpactVelocity * xContact.m_xNormal;
    float fPenetrationCorrection = Asura_Maths::Min<float>(xContact.m_fPenetration, 0.01f);
    float fVelocityCorrection = xContact.m_fRestitution - fNormalVelocity;
    float fNormalImpulse = (fPenetrationCorrection + fVelocityCorrection) * xContact.m_fInvJacobianDiagonal_Normal;

    float fOldNormalImpulse = xContact.m_fAccumulatedImpulse_Normal;
    xContact.m_fAccumulatedImpulse_Normal = Asura_Maths::Max<float>(0.0f, fOldNormalImpulse + fNormalImpulse);
    fNormalImpulse = xContact.m_fAccumulatedImpulse_Normal - fOldNormalImpulse;

    pxBody->m_xLinearVelocity += xContact.m_xNormal * fNormalImpulse * pxBody->m_fInvMass;
    pxBody->m_xAngularVelocity += xContact.m_xAngularComponent_Normal * fNormalImpulse;

    fNormalImpulse = xContact.m_fAccumulatedImpulse_Normal;
    if (fNormalImpulse > 0.0f)
    {
        float fFriction = pxBody->m_fFriction;
        float fFrictionLimit = fNormalImpulse * fFriction;

        {
            Asura_AVector3 xVelocity = pxBody->m_xLinearVelocity + (pxBody->m_xAngularVelocity ^ xContact.m_xRel);
            float fTangentialVelocity = xVelocity * xContact.m_xTangent;
            float fImpulse = -fTangentialVelocity * xContact.m_fInvJacobianDiagonal_Tangent;
            float fOldTangentialImpulse = xContact.m_fAccumulatedImpulse_Tangent;
            xContact.m_fAccumulatedImpulse_Tangent = fOldTangentialImpulse + fImpulse;
            xContact.m_fAccumulatedImpulse_Tangent = Asura_Maths::Max<float>(xContact.m_fAccumulatedImpulse_Tangent, -fFrictionLimit);
            xContact.m_fAccumulatedImpulse_Tangent = Asura_Maths::Min<float>(xContact.m_fAccumulatedImpulse_Tangent, +fFrictionLimit);
            fImpulse = xContact.m_fAccumulatedImpulse_Tangent - fOldTangentialImpulse;

            pxBody->m_xLinearVelocity += xContact.m_xTangent * fImpulse * pxBody->m_fInvMass;
            pxBody->m_xAngularVelocity += xContact.m_xAngularComponent_Tangent * fImpulse;
        }

        {
            Asura_AVector3 xVelocity = pxBody->m_xLinearVelocity + (pxBody->m_xAngularVelocity ^ xContact.m_xRel);
            float fTangentialVelocity = xVelocity * xContact.m_xBinormal;
            float fImpulse = -fTangentialVelocity * xContact.m_fInvJacobianDiagonal_Binormal;
            float fOldTangentialImpulse = xContact.m_fAccumulatedImpulse_Binormal;
            xContact.m_fAccumulatedImpulse_Binormal = fOldTangentialImpulse + fImpulse;
            xContact.m_fAccumulatedImpulse_Binormal = Asura_Maths::Max<float>(xContact.m_fAccumulatedImpulse_Binormal, -fFrictionLimit);
            xContact.m_fAccumulatedImpulse_Binormal = Asura_Maths::Min<float>(xContact.m_fAccumulatedImpulse_Binormal, +fFrictionLimit);
            fImpulse = xContact.m_fAccumulatedImpulse_Binormal - fOldTangentialImpulse;

            pxBody->m_xLinearVelocity += xContact.m_xBinormal * fImpulse * pxBody->m_fInvMass;
            pxBody->m_xAngularVelocity += xContact.m_xAngularComponent_Binormal * fImpulse;
        }
    }
}
// match: 0x011387D0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
inline void Asura_Physics_Solver_SingleBodyContact::Solve_LowPenetration(Asura_Physics_Solver_SingleBodyContact &xContact)
{
    Asura_Physics_Solver_Body *pxBody = xContact.m_pxBody;
    Asura_AVector3 xImpactVelocity = pxBody->m_xLinearVelocity + (pxBody->m_xAngularVelocity ^ xContact.m_xRel);
    float fNormalVelocity = xImpactVelocity * xContact.m_xNormal;
    float fPenetrationCorrection = (xContact.m_fPenetration < fHIGH_PENETRATION_THRESHOLD) ? xContact.m_fPenetration : 0.0f;
    float fVelocityCorrection = xContact.m_fRestitution - fNormalVelocity;
    float fNormalImpulse = (fPenetrationCorrection + fVelocityCorrection) * xContact.m_fInvJacobianDiagonal_Normal;

    float fOldNormalImpulse = xContact.m_fAccumulatedImpulse_Normal;
    xContact.m_fAccumulatedImpulse_Normal = Asura_Maths::Max<float>(0.0f, fOldNormalImpulse + fNormalImpulse);
    fNormalImpulse = xContact.m_fAccumulatedImpulse_Normal - fOldNormalImpulse;

    pxBody->m_xLinearVelocity += xContact.m_xNormal * fNormalImpulse * pxBody->m_fInvMass;
    pxBody->m_xAngularVelocity += xContact.m_xAngularComponent_Normal * fNormalImpulse;

    fNormalImpulse = xContact.m_fAccumulatedImpulse_Normal;
    if (fNormalImpulse > 0.0f)
    {
        float fFriction = pxBody->m_fFriction;
        float fFrictionLimit = fNormalImpulse * fFriction;

        {
            Asura_AVector3 xVelocity = pxBody->m_xLinearVelocity + (pxBody->m_xAngularVelocity ^ xContact.m_xRel);
            float fTangentialVelocity = xVelocity * xContact.m_xTangent;
            float fImpulse = -fTangentialVelocity * xContact.m_fInvJacobianDiagonal_Tangent;
            float fOldTangentialImpulse = xContact.m_fAccumulatedImpulse_Tangent;
            xContact.m_fAccumulatedImpulse_Tangent = fOldTangentialImpulse + fImpulse;
            xContact.m_fAccumulatedImpulse_Tangent = Asura_Maths::Max<float>(xContact.m_fAccumulatedImpulse_Tangent, -fFrictionLimit);
            xContact.m_fAccumulatedImpulse_Tangent = Asura_Maths::Min<float>(xContact.m_fAccumulatedImpulse_Tangent, +fFrictionLimit);
            fImpulse = xContact.m_fAccumulatedImpulse_Tangent - fOldTangentialImpulse;

            pxBody->m_xLinearVelocity += xContact.m_xTangent * fImpulse * pxBody->m_fInvMass;
            pxBody->m_xAngularVelocity += xContact.m_xAngularComponent_Tangent * fImpulse;
        }

        {
            Asura_AVector3 xVelocity = pxBody->m_xLinearVelocity + (pxBody->m_xAngularVelocity ^ xContact.m_xRel);
            float fTangentialVelocity = xVelocity * xContact.m_xBinormal;
            float fImpulse = -fTangentialVelocity * xContact.m_fInvJacobianDiagonal_Binormal;
            float fOldTangentialImpulse = xContact.m_fAccumulatedImpulse_Binormal;
            xContact.m_fAccumulatedImpulse_Binormal = fOldTangentialImpulse + fImpulse;
            xContact.m_fAccumulatedImpulse_Binormal = Asura_Maths::Max<float>(xContact.m_fAccumulatedImpulse_Binormal, -fFrictionLimit);
            xContact.m_fAccumulatedImpulse_Binormal = Asura_Maths::Min<float>(xContact.m_fAccumulatedImpulse_Binormal, +fFrictionLimit);
            fImpulse = xContact.m_fAccumulatedImpulse_Binormal - fOldTangentialImpulse;

            pxBody->m_xLinearVelocity += xContact.m_xBinormal * fImpulse * pxBody->m_fInvMass;
            pxBody->m_xAngularVelocity += xContact.m_xAngularComponent_Binormal * fImpulse;
        }
    }
}
// match: 0x01138E50
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
inline void Asura_Physics_Solver_SingleBodyContact::Solve_HighPenetration(Asura_Physics_Solver_SingleBodyContact &xContact)
{
    Asura_Physics_Solver_Body *pxBody = xContact.m_pxBody;
    Asura_AVector3 xVelocity = pxBody->m_xSeparationLinearVelocity + (pxBody->m_xSeparationAngularVelocity ^ xContact.m_xRel);
    float fNormalVelocity = xVelocity * xContact.m_xNormal;
    float fPenetrationCorrection = Asura_Maths::Max<float>(xContact.m_fPenetration, xContact.m_fRestitution);
    float fVelocityCorrection = -fNormalVelocity;
    float fNormalImpulse = (fPenetrationCorrection + fVelocityCorrection) * xContact.m_fInvJacobianDiagonal_Normal;

    float fOldNormalImpulse = xContact.m_fAccumulatedSeparationImpulse_Normal;
    xContact.m_fAccumulatedSeparationImpulse_Normal = Asura_Maths::Max<float>(0.0f, fOldNormalImpulse + fNormalImpulse);
    fNormalImpulse = xContact.m_fAccumulatedSeparationImpulse_Normal - fOldNormalImpulse;

    pxBody->m_xSeparationLinearVelocity += xContact.m_xNormal * fNormalImpulse * pxBody->m_fInvMass;
    pxBody->m_xSeparationAngularVelocity += xContact.m_xAngularComponent_Normal * fNormalImpulse;
}

class Asura_Physics_Solver {
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void Begin();
    static void End();
    static void BeginFrame();
    static void EndFrame();
    static void SolveIsland(Asura_Physics_Island *);
    static void SolveRagdoll(Asura_Physics_Ragdoll *);
    static void AddEnvironmentContacts(Asura_Physics_Solver_Data *, Asura_Physics_Ragdoll_CollisionObject *, Asura_Physics_Solver_Body *);
    static void AddEnvironmentContacts(Asura_Physics_Solver_Data *, Asura_Physics_RigidBodyInstance *, Asura_Physics_Solver_Body *, const Asura_Physics_ContactCluster *);
    static void Reference_SolveAllContacts(Asura_Physics_Solver_Data *);
    static void AddContact(Asura_Physics_Solver_SingleBodyContact &, Asura_Physics_Solver_Body *, const Asura_AVector3 &, const Asura_AVector3 &, float);
private:
    static void Platform_Initialise();
    static void Platform_Shutdown();
    static void Platform_Begin();
    static void Platform_End();
    static void Platform_BeginFrame();
    static void Platform_EndFrame();
    static unsigned char *Platform_GetSolverBuffer();
    static unsigned int Platform_GetSolverBufferSize();
    static bool Platform_SolveAllContacts(Asura_Physics_Solver_Data *);
};






















































































// match: 0x0110B210
template <typename T1, typename T2> inline void Asura_Physics_Solver_Data::AddPairingContact(T1 *pxObjectA, const Asura_AVector3 &xRelA, T2 *pxObjectB, const Asura_AVector3 &xRelB, const Asura_AVector3 &xNormal, float fPenetration)
{
    Asura_Physics_Solver_Body *const pxBodyA = FindSolverBody(pxObjectA, false);
    Asura_Physics_Solver_Body *const pxBodyB = FindSolverBody(pxObjectB, false);

    ASURA_ASSERT(pxBodyA->m_pxParentBody == pxObjectA->GetBodyState(), "Solver body mismatch");
    ASURA_ASSERT(pxBodyB->m_pxParentBody == pxObjectB->GetBodyState(), "Solver body mismatch");

    AddPairingContact(pxBodyA, xRelA, pxBodyB, xRelB, xNormal, fPenetration);
}


































// match: 0x0110B4B0
template <typename T> inline Asura_Physics_Solver_Body *Asura_Physics_Solver_Data::FindSolverBody(T *const pxObject, bool bAddIfNotFound)
{
    Asura_Physics_Solver_Body *pxBodies = GetBodiesArray();

    ASURA_ASSERT(pxObject, "Code bug: passed in a null pointer");




    for (unsigned int u = 0; u < m_uNumberOfSolverBodies; u++)
    {
        if (pxBodies[u].m_pxParentBody == pxObject->GetBodyState())
        {
            return &pxBodies[u];
        }
    }


    if (bAddIfNotFound)
    {
        pxBodies[m_uNumberOfSolverBodies].Initialise(pxObject);


        return &pxBodies[m_uNumberOfSolverBodies++];
    }
    ASURA_ASSERT(false, "Code bug: body not found");



    return pxBodies;
}

// match: 0x0113E850
inline float Asura_Physics_Solver_SingleBodyConstraint::CalculateAngularJacobian(const Asura_AVector3 &xAxis, const Asura_AMatrix3x3 &xInvInertiaTensor)
{
    float fDenom = xAxis * (xAxis * xInvInertiaTensor);
    if (fDenom != 0.0f)
    {
        fDenom = 1.0f / fDenom;
    }
    return fDenom;
}

// match: 0x01119560
inline float Asura_Physics_Solver_ConeTwistConstraint::CalculateAngularJacobian(const Asura_AVector3 &xAxis, const Asura_AMatrix3x3 &xInvInertiaTensorA, const Asura_AMatrix3x3 &xInvInertiaTensorB)
{


    float fDenom = xAxis * (xAxis * xInvInertiaTensorA) + xAxis * (xAxis * xInvInertiaTensorB);

    if (fDenom != 0.0f)
    {
        fDenom = 1.0f / fDenom;
    }

    return fDenom;
}

// match: 0x0113E8F0
static inline float ApproxAbsArcTan2(float fY, float fX)
{
    float fAbsY = Asura_Maths::Abs(fY);
    float fAngle = Pi * 0.25f;
    if (fX >= 0.0f)
    {
        float fRatio = (fX - fAbsY) / (fAbsY + fX);
        fAngle = (1.0f - fRatio) * fAngle;
    }
    else
    {
        float fRatio = (fX + fAbsY) / (fAbsY - fX);
        fAngle = (3.0f - fRatio) * fAngle;
    }

    float f = ((fY * fY) + (fX * fX)) * 100.0f;
    f = f / (f + 1.0f);
    fAngle = fAngle * f;
    return fAngle;
}

































































































































































































































































































// match: 0x01141390
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
template <typename TJoint, typename TBody>
inline void Asura_Physics_SetupConeTwistConstraint(Asura_Physics_Solver_ConeTwistConstraint &xConstraint, const TJoint &xJoint, const TBody &xObjectA, Asura_Physics_Solver_Body *const pxBodyA, const TBody &xObjectB, Asura_Physics_Solver_Body *const pxBodyB)
{
    ASURA_ASSERT(xJoint.IsValid(), "Joint not valid");

    xConstraint.m_pxBodyA = pxBodyA;
    xConstraint.m_pxBodyB = pxBodyB;


    Asura_AVector3 xRelA = xJoint.GetPositionRelativeToA() * xObjectA.GetOrientation();
    Asura_AVector3 xRelB = xJoint.GetPositionRelativeToB() * xObjectB.GetOrientation();

    Asura_AVector3 xDisplacement = (xRelB + xObjectB.GetCentreOfMass()) - (xRelA + xObjectA.GetCentreOfMass());

    const float fDistance = xDisplacement.NormaliseReturningMagnitude();

    xConstraint.m_xRelA = xRelA;
    xConstraint.m_xRelB = xRelB;
    xConstraint.m_xTargetVelocity = xDisplacement * Asura_Maths::Max<float>(fDistance - xJoint.GetSeparationLimit(), 0.0f);






    Asura_AMatrix3x3 xJA = xJoint.GetJointSpaceRelativeToA() * xObjectA.GetOrientation();
    Asura_AMatrix3x3 xJB = xJoint.GetJointSpaceRelativeToB() * xObjectB.GetOrientation();








    Asura_AVector3 xJAAxisX = xJA.GetColumn0();
    Asura_AVector3 xJAAxisY = xJA.GetColumn1();
    Asura_AVector3 xJAAxisZ = xJA.GetColumn2();

    Asura_AVector3 xJBAxisX = xJB.GetColumn0();

    Asura_AVector3 xJBAxisZ = xJB.GetColumn2();



    float fXZ = xJAAxisX * xJBAxisZ;
    float fYZ = xJAAxisY * xJBAxisZ;
    float fZZ = xJAAxisZ * xJBAxisZ;

    float fSwingX = ApproxAbsArcTan2(fXZ, fZZ);
    float fSwingY = ApproxAbsArcTan2(fYZ, fZZ);


    float fSignX = (fXZ >= 0.0f) ? 1.0f : -1.0f;
    Asura_AVector3 xSwingAxisX = xJBAxisZ ^ (xJAAxisX * fSignX);
    xSwingAxisX.Normalise();

    if (fZZ < 0.0f) { xSwingAxisX = -xSwingAxisX; }


    const float fSignY = (fYZ >= 0.0f) ? 1.0f : -1.0f;
    Asura_AVector3 xSwingAxisY = xJBAxisZ ^ (xJAAxisY * fSignY);
    xSwingAxisY.Normalise();

    if (fZZ < 0.0f) { xSwingAxisY = -xSwingAxisY; }

    const float fSwingLimitX = Asura_Maths::Max<float>(fASURA_CONE_TWIST_CONSTRAINT_MIN_SWING_LIMIT, xJoint.GetSwingLimitX());
    const float fSwingLimitY = Asura_Maths::Max<float>(fASURA_CONE_TWIST_CONSTRAINT_MIN_SWING_LIMIT, xJoint.GetSwingLimitY());


    bool bUseCombinedSwing = Asura_Maths::Max<float>(fSwingLimitX, fSwingLimitY) < 2.0f * Asura_Maths::Min<float>(fSwingLimitX, fSwingLimitY);

    if (bUseCombinedSwing)

    {
        xConstraint.m_fSwingErrorY = 0.0f;
        xConstraint.m_bDoSwingY = 0;


        const float fRcpSqdLimitX = 1.0f / (fSwingLimitX * fSwingLimitX);
        const float fRcpSqdLimitY = 1.0f / (fSwingLimitY * fSwingLimitY);

        const float fSwingRatio = fSwingX / fSwingY;
        const float fSwingLimitXSq = 1.0f / (((fSwingRatio * fSwingRatio) * fRcpSqdLimitY) + fRcpSqdLimitX);

        const float fElipseSwingLimitSq = ((fSwingLimitXSq * fSwingRatio) * fSwingRatio) + fSwingLimitXSq;
        const float fElipseSwingSq = (fSwingX * fSwingX) + (fSwingY * fSwingY);

        if (fElipseSwingSq > fElipseSwingLimitSq)

        {
            Asura_AVector3 xAxis = xJBAxisZ ^ ((xJAAxisX * fXZ) + (xJAAxisY * fYZ));
            xAxis.Normalise();

            if (fZZ < 0.0f) { xAxis = -xAxis; }

            float fError = Asura_Maths::Sqrt(fElipseSwingSq) - Asura_Maths::Sqrt(fElipseSwingLimitSq);

            const float fScaledError = fError / Asura_Physics_System::s_fRagdollJointAlpha;

            xConstraint.m_fSwingErrorX = Asura_Maths::Min<float>(fScaledError * fScaledError, fError);

            xConstraint.m_xSwingAxisX = xAxis;
            xConstraint.m_fSwingInvJacobianDiagonalX = Asura_Physics_Solver_ConeTwistConstraint::CalculateAngularJacobian(xAxis, xObjectA.GetWorldInvInertiaTensor(), xObjectB.GetWorldInvInertiaTensor());
            xConstraint.m_fSwingAccumulatedImpulseX = 0.0f;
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
        if (fSwingX > fSwingLimitX)


        {
            float fError = fSwingX - fSwingLimitX;

            const float fScaledError = fError / Asura_Physics_System::s_fRagdollJointAlpha;

            xConstraint.m_fSwingErrorX = Asura_Maths::Min<float>((fScaledError * fScaledError) * fScaledError, fError);


            float fSign = (fXZ >= 0.0f) ? 1.0f : -1.0f;

            xConstraint.m_fSwingAccumulatedImpulseX = 0.0f;
            Asura_AVector3 xAxis = xJBAxisZ ^ (xJAAxisX * fSign);
            xAxis.Normalise();

            if (fZZ < 0.0f) { xAxis = -xAxis; }

            xConstraint.m_xSwingAxisX = xAxis;
            xConstraint.m_fSwingInvJacobianDiagonalX = Asura_Physics_Solver_ConeTwistConstraint::CalculateAngularJacobian(xAxis, xObjectA.GetWorldInvInertiaTensor(), xObjectB.GetWorldInvInertiaTensor());
            xConstraint.m_bDoSwingX = 1;
        }
        else
        {
            xConstraint.m_fSwingErrorX = 0.0f;
            xConstraint.m_bDoSwingX = 0;
        }

        if (fSwingY > fSwingLimitY)


        {
            float fError = fSwingY - fSwingLimitY;

            const float fScaledError = fError / Asura_Physics_System::s_fRagdollJointAlpha;

            xConstraint.m_fSwingErrorY = Asura_Maths::Min<float>((fScaledError * fScaledError) * fScaledError, fError);


            float fSign = (fYZ >= 0.0f) ? 1.0f : -1.0f;

            xConstraint.m_fSwingAccumulatedImpulseY = 0.0f;
            Asura_AVector3 xAxis = xJBAxisZ ^ (xJAAxisY * fSign);
            xAxis.Normalise();

            if (fZZ < 0.0f) { xAxis = -xAxis; }

            xConstraint.m_xSwingAxisY = xAxis;
            xConstraint.m_fSwingInvJacobianDiagonalY = Asura_Physics_Solver_ConeTwistConstraint::CalculateAngularJacobian(xAxis, xObjectA.GetWorldInvInertiaTensor(), xObjectB.GetWorldInvInertiaTensor());
            xConstraint.m_bDoSwingY = 1;
        }
        else
        {
            xConstraint.m_fSwingErrorY = 0.0f;
            xConstraint.m_bDoSwingY = 0;
        }
    }











































    Asura_Quat xZeroTwist;
    xZeroTwist.RotationFromAToB(xJBAxisZ, xJAAxisZ);


    Asura_AVector3 xZeroTwistAxisX = xZeroTwist.RotateVector(xJBAxisX);



    float fDotXY = xZeroTwistAxisX * xJAAxisY;
    float fTwist = ApproxAbsArcTan2(fDotXY, xZeroTwistAxisX * xJAAxisX);

    const float fTwistLimit = Asura_Maths::Max<float>(fASURA_CONE_TWIST_CONSTRAINT_MIN_TWIST_LIMIT, xJoint.GetTwistLimit());

    if (fTwist > fTwistLimit)


    {
        float fError = fTwist - fTwistLimit;

        const float fScaledError = fError / Asura_Physics_System::s_fRagdollJointAlpha;

        xConstraint.m_fTwistError = Asura_Maths::Min<float>((fScaledError * fScaledError) * fScaledError, fError);





        float fSign = Asura_Maths::Sign(fDotXY);
        Asura_AVector3 xAxis = (xJAAxisZ + xJBAxisZ) * fSign;
        xAxis.Normalise();

        xConstraint.m_xTwistAxis = xAxis;
        xConstraint.m_fTwistInvJacobianDiagonal = Asura_Physics_Solver_ConeTwistConstraint::CalculateAngularJacobian(xAxis, xObjectA.GetWorldInvInertiaTensor(), xObjectB.GetWorldInvInertiaTensor());
        xConstraint.m_fAccumulatedTwistImpulse = 0.0f;
        xConstraint.m_bDoTwistZ = 1;
    }
    else
    {
        xConstraint.m_fTwistError = 0.0f;
        xConstraint.m_bDoTwistZ = 0;
    }

}
