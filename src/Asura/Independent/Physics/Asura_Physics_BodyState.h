#pragma once
#include "ProjectSettings/Asura_PhysicsConfiguration.h"
class Asura_AVector3;

// pdbx: 0x58F8, 160 bytes
class Asura_Physics_BodyState {
public:
    // match: 0x01139390
    void Integrate(const Asura_AVector3 &xLinearVelocity, const Asura_AVector3 &xAngularVelocity)
    {
        m_xCentreOfMass += xLinearVelocity;
        Asura_AMatrix3x3 xDelta;
        xDelta.Tilde(xAngularVelocity);
        xDelta = m_xOrientation * xDelta;
        m_xOrientation.Add(xDelta);
        m_xOrientation.Orthogonalise();
    }
    /* 0x0000 */ Asura_AMatrix3x3 m_xWorldInvInertiaTensor;
    /* 0x0030 */ Asura_AMatrix3x3 m_xOrientation;
    /* 0x0060 */ Asura_AVector3 m_xCentreOfMass;
    /* 0x0070 */ Asura_AVector3 m_xPreviousCentreOfMass;
    /* 0x0080 */ Asura_AVector3 m_xLinearVelocity;
    /* 0x0090 */ Asura_AVector3 m_xAngularVelocity;
};
