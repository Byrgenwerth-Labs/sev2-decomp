#pragma once

class Asura_AMatrix3x3;
class Asura_AVector3;
class Asura_Bounding_Box;
class Asura_OBB;
class Asura_Physics_CollisionData;
class Asura_Physics_EnvironmentCache;
class Asura_Physics_MovementQuery;
class Asura_Physics_Ragdoll_CollisionObject;
class Asura_Physics_RigidBodyInstance;

// pdbx: 0x119CF, 48 bytes
class Asura_Physics_Tri {
public:
    Asura_Physics_Tri();
    Asura_Physics_Tri(const unsigned int uFaceID);
    Asura_Physics_Tri(const Asura_AVector3 &xVertex0, const Asura_AVector3 &xVertex1, const Asura_AVector3 &xVertex2);
    void GetUnnormalisedNormal(Asura_AVector3 &xNormal) const;
    void GetNormal(Asura_AVector3 &xNormal) const;
    void GetEdge0(Asura_AVector3 &xEdge) const;
    void GetEdge1(Asura_AVector3 &xEdge) const;
    void GetEdge2(Asura_AVector3 &xEdge) const;
    Asura_AVector3 GetCentre() const;
    Asura_AVector3 *GetVertexArray();
    const Asura_AVector3 *GetVertexArray() const;
    void Transform(const Asura_AMatrix3x3 &xOri, const Asura_AVector3 &xPos);
    void GetCentreAndHalfExtentAlongAxis(const Asura_AVector3 &xAxis, float &fCentre, float &fHalfExtent) const;
    unsigned int GetSupportFeature(Asura_AVector3 *pxSupportPoints, const Asura_AVector3 &xAxis) const;
    Asura_AVector3 GetSupportPoint(const Asura_AVector3 &xAxis) const;
    void GetBoundingBox(Asura_Bounding_Box &xBox);
private:
    /* 0x0000 */ Asura_AVector3 m_xV[3];
};

// pdbx: 0x23799, 48 bytes
class Asura_Physics_MPR_Body {
public:
    Asura_Physics_MPR_Body(const Asura_Physics_RigidBodyInstance *pxBody);
    Asura_Physics_MPR_Body(const Asura_Physics_RigidBodyInstance *pxBody, const Asura_AVector3 &xStartPosition, const Asura_AVector3 &xEndPosition);
    Asura_Physics_MPR_Body(const Asura_Physics_Tri *pxTri);
    Asura_Physics_MPR_Body(const Asura_Physics_Ragdoll_CollisionObject *pxObject);
    Asura_Physics_MPR_Body(const Asura_Physics_MovementQuery &xInput, const Asura_AVector3 &xStartPosition, const Asura_AVector3 &xEndPosition);
    Asura_AVector3 GetSupportPoint(const Asura_AVector3 &xAxis, bool bPreviousPosition) const;
    Asura_AVector3 GetSweptSupportPoint(const Asura_AVector3 &xAxis, const Asura_AVector3 &xSweep) const;
    Asura_AVector3 GetCentre() const;
    Asura_AVector3 GetPreviousCentre() const;
    Asura_AVector3 GetLargestHalfExtent() const;
    void SetCentre(const Asura_AVector3 &xCentre);
private:
    /* 0x0000 */ Asura_AVector3 m_xStart;
    /* 0x0010 */ Asura_AVector3 m_xEnd;
    /* 0x0020 */ const Asura_Physics_RigidBodyInstance *m_pxBody;
    /* 0x0024 */ const Asura_Physics_Tri *m_pxTri;
    /* 0x0028 */ const Asura_Physics_Ragdoll_CollisionObject *m_pxRagdollObject;
    /* 0x002C */ const Asura_Physics_MovementQuery *m_pxMovementQuery;
};

// guess: Asura_Physics_CCD: out-of-line functions in Asura_Physics_CCD.cpp (17)
// pdbx: 0x23E7C, 1 bytes
class Asura_Physics_CCD {
public:
    static unsigned int FindContactPointsFromSupportFeatures(Asura_AVector3 *pxContactPointsForA, Asura_AVector3 *pxContactPointsForB, const Asura_Physics_RigidBodyInstance *pxInstanceA, const Asura_Physics_RigidBodyInstance *pxInstanceB, const Asura_AVector3 &xAxis);
    static bool FindPenetration_OBBVsOBB(const Asura_OBB &xObjectA, const Asura_OBB &xObjectB, float &fPenetration, Asura_AVector3 &xAxis);
    static bool FindTimeOfIntersection_SweptOBBVsOBB(const Asura_OBB &xObjectA, const Asura_OBB &xObjectB, const Asura_AVector3 &xRelativeVelocity, float &fTimeToImpact, Asura_AVector3 &xAxisUsed, bool bIgnoreInitialOverlap);
    static float FindTimeOfIntersection_SweptOBBVsTri(const Asura_OBB &xOBB, const Asura_AVector3 &xVelocity, const Asura_Physics_Tri &xTri, Asura_AVector3 &xAxisUsed, unsigned int &uFirstPlane, bool &bHitEdge, bool bCheckVelocityVsNormal);
    static bool DoesOBBIntersectTri(const Asura_OBB &xOBB, const Asura_Physics_Tri &xTri, float &fPenetration, Asura_AVector3 &xPenetrationAxis);
    static bool DoesOBBIntersectTri(const Asura_OBB &xOBB, const Asura_Physics_Tri &xTri);
    static bool DoesOBBIntersectSphere(const Asura_OBB &xOBB, const Asura_AVector3 &xSphereCentre, const float fRadius, float &fPenetration, Asura_AVector3 &xPenetrationAxis);
    static bool FindPenetration_SphereVsTri(const Asura_Physics_Tri &xTri, const Asura_AVector3 &xSphereCentre, const float fRadius, float &fPenetration, Asura_AVector3 &xPenetrationAxis, Asura_AVector3 &xContactPoint);
    static unsigned int FindContactPoints_PrimitiveVsTri(Asura_AVector3 *pxContactPointsForPrimitive, const Asura_Physics_RigidBodyInstance *pxInstance, const Asura_Physics_Tri &xTri, const Asura_AVector3 &xAxis);
    static unsigned int FindContactPoints_PrimitiveVsTri(Asura_AVector3 *pxContactPointsForPrimitive, const Asura_Physics_MPR_Body *pxPrimitive, const Asura_Physics_Tri &xTri, const Asura_AVector3 &xAxis);
    static unsigned int FindContactPoints_PrimitiveVsTri(Asura_AVector3 *pxContactPointsForPrimitive, Asura_AVector3 *pxContactPointsForTri, const Asura_Physics_RigidBodyInstance *pxInstance, const Asura_Physics_Tri &xTri, const Asura_AVector3 &xAxis);
    static bool MPR_Test(const Asura_Physics_MPR_Body &xBody1, const Asura_Physics_MPR_Body &xBody2, Asura_AVector3 &xAxis, float &fSeparation, bool bWarmStart);
    static bool MPR_Test(const Asura_Physics_Ragdoll_CollisionObject &xBody1, const Asura_Physics_Tri &xBody2, Asura_AVector3 &xAxis, float &fSeparation);
    static bool Swept_MPR_Test(const Asura_Physics_MPR_Body &xBody1, const Asura_Physics_MPR_Body &xBody2, Asura_AVector3 &xAxis, float &fRewindTime, float &fPenetration);
    static bool Swept_MPR_Test(const Asura_Physics_MPR_Body &xBody1, const Asura_Physics_MPR_Body &xBody2, Asura_AVector3 &xAxis);
    static bool Swept_MPR_Test_BinarySearch(Asura_Physics_MPR_Body &xBody1, const Asura_Physics_MPR_Body &xBody2, Asura_AVector3 &xAxis, float &fRewindTime);
private:
    static Asura_AVector3 GetInitialVector(const Asura_Physics_MPR_Body &xBody1, const Asura_Physics_MPR_Body &xBody2, const bool bSwept);
};

// guess: Asura_Physics_SphereGroup: out-of-line functions in Asura_Physics_CCD.cpp (8)
// pdbx: 0x1CEE2, 80 bytes
class Asura_Physics_SphereGroup {
public:
    Asura_Physics_SphereGroup(const Asura_Physics_RigidBodyInstance &xInstance);
    Asura_Physics_SphereGroup(const Asura_OBB &xOBB, bool bSphereStack);
    unsigned int GetNumberOfSpheres() const;
    const Asura_AVector3 *GetSphereCentres() const;
    float GetSphereRadius() const;
    void Displace(const Asura_AVector3 &xDisplacement);
    float SweptSpheresVsEnvironment(const Asura_AVector3 &xDirection, const float fDistance, const Asura_Physics_EnvironmentCache &xEnvCache, Asura_AVector3 &xLastCollisionNormal, unsigned int &uLastCollisionFaceID, bool &bHitEdge);
    float SweptSpheresVsEnvironment(const Asura_AVector3 &xDirection, const float fDistance, const Asura_Physics_EnvironmentCache &xEnvCache, Asura_Physics_CollisionData *pxCollisionData, unsigned int &uNumberOfCollisions, unsigned int uMaxNumberOfCollisionsToRecord);
private:
    /* 0x0000 */ unsigned int m_uNumberOfSpheres;
    /* 0x0004 */ float m_fRadius;
    /* 0x0010 */ Asura_AVector3 m_axSphereCentres[4];
};

// match: 0x010F7050
inline Asura_Physics_Tri::Asura_Physics_Tri()
{
}

// match: 0x010ED600
inline Asura_Physics_Tri::Asura_Physics_Tri(const Asura_AVector3 &xVertex0, const Asura_AVector3 &xVertex1, const Asura_AVector3 &xVertex2)
{
    m_xV[0] = xVertex0;
    m_xV[1] = xVertex1;
    m_xV[2] = xVertex2;
}

// match: 0x010ECC20
inline Asura_AVector3 *Asura_Physics_Tri::GetVertexArray()
{
    return m_xV;
}

// match: 0x010F70B0
inline void Asura_Physics_Tri::Transform(const Asura_AMatrix3x3 &xOri, const Asura_AVector3 &xPos)
{
    for (unsigned int u = 0; u < 3; u++) {
        m_xV[u] = (m_xV[u] * xOri) + xPos;
    }
}
