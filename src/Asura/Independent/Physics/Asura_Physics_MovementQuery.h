#pragma once

class Asura_AMatrix3x3;
class Asura_AVector3;
class Asura_Euler_3;
class Asura_OBB;
class Asura_Physics_EnvironmentCache;
// pdbx: 0x246E0, 144 bytes
class Asura_Physics_MovementQuery {
public:
    enum ASURA_PMQ_COLLISION_PROXY {
        ASURA_PMQCP_OBB = 0,
        ASURA_PMQCP_SPHERE = 1,
        ASURA_PMQCP_SPHERESTACK = 2,
    };
    Asura_Physics_MovementQuery(const Asura_AVector3 &xStartPosition, const Asura_AVector3 &xDisplacement, const Asura_OBB &xOBB, Asura_Physics_MovementQuery::ASURA_PMQ_COLLISION_PROXY eCollisionProxy, unsigned short usFlagsToIgnore, bool bStopAtFirstCollision, bool bCollideWithStaticObjects, bool bCollideWithExternalControlObjects, bool bCollideWithActorObjects, bool bCollideWithEnvironment, bool bCollideWithDynamicObjects, unsigned int uCollisionGroups, unsigned int uCollisionGroupsToCollideWith);
    void SetStartPosition(const Asura_AVector3 &xStartPosition);
    const Asura_AVector3 &GetStartPosition() const;
    void SetDisplacement(const Asura_AVector3 &xDisplacement);
    const Asura_AVector3 &GetDisplacement() const;
    void SetOBB(const Asura_OBB &xOBB);
    const Asura_OBB &GetOBB() const;
    // match: 0x0172F890
    void SetCollisionProxy(Asura_Physics_MovementQuery::ASURA_PMQ_COLLISION_PROXY eProxy) { m_eCollisionProxy = eProxy; }
    // match: 0x010E7FF0
    // stop: incomplete: caller in Asura_Physics_CCD.cpp not yet reconstructed
    Asura_Physics_MovementQuery::ASURA_PMQ_COLLISION_PROXY GetCollisionProxy() const { return m_eCollisionProxy; }
    void SetStopAtFirstCollision(bool bStop);
    bool GetStopAtFirstCollision() const;
    void SetFlagsToIgnore(unsigned short usFlags);
    unsigned short GetFlagsToIgnore() const;
    void SetAllowCollisionsWithRenderMesh(bool bAllow);
    bool GetAllowCollisionsWithRenderMesh() const;
    // match: 0x0172E6A0
    void SetIgnoreInitialOverlapIfMovingAway(bool bIgnore) { m_bIgnoreInitialOverlapIfMovingAway = bIgnore; }
    // match: 0x010F6FC0
    bool GetIgnoreInitialOverlapIfMovingAway() const { return m_bIgnoreInitialOverlapIfMovingAway; }
    void SetHandleToIgnore(int iHandle);
    int GetHandleToIgnore() const;
    void SetSecondHandleToIgnore(int iHandle);
    int GetSecondHandleToIgnore() const;
    void SetCollideWithStaticObjects(bool bCollide);
    bool GetCollideWithStaticObjects() const;
    void SetCollideWithExternalControlObjects(bool bCollide);
    bool GetCollideWithExternalControlObjects() const;
    void SetCollideWithActorObjects(bool bCollide);
    bool GetCollideWithActorObjects() const;
    void SetCollideWithEnvironment(bool bCollide);
    bool GetCollideWithEnvironment() const;
    void SetCollideWithDynamicObjects(bool bCollide);
    bool GetCollideWithDynamicObjects() const;
    void SetCollisionGroups(unsigned int uGroupsBitfield);
    unsigned int GetCollisionGroups() const;
    void SetCollisionGroupsToCollideWith(unsigned int uGroupsBitfield);
    unsigned int GetCollisionGroupsToCollideWIth() const;
    ~Asura_Physics_MovementQuery();
protected:
    /* 0x0000 */ Asura_AVector3 m_xStartPosition;
    /* 0x0010 */ Asura_AVector3 m_xDisplacement;
    /* 0x0020 */ Asura_OBB m_xOBB;
    /* 0x0070 */ Asura_Physics_MovementQuery::ASURA_PMQ_COLLISION_PROXY m_eCollisionProxy;
    /* 0x0074 */ int m_iFirstHandleToIgnore;
    /* 0x0078 */ int m_iSecondHandleToIgnore;
    /* 0x007C */ unsigned short m_usFlagsToIgnore;
    /* 0x007E:0 */ unsigned short m_bStopAtFirstCollision : 1;
    /* 0x007E:1 */ unsigned short m_bCollideWithStaticObjects : 1;
    /* 0x007E:2 */ unsigned short m_bCollideWithExternalControlObjects : 1;
    /* 0x007E:3 */ unsigned short m_bCollideWithActorObjects : 1;
    /* 0x007E:4 */ unsigned short m_bCollideWithEnvironment : 1;
    /* 0x007E:5 */ unsigned short m_bCollideWithDynamicObjects : 1;
    /* 0x007E:6 */ unsigned short m_bAllowCollisionsWithRenderMesh : 1;
    /* 0x007E:7 */ unsigned short m_bIgnoreInitialOverlapIfMovingAway : 1;
    /* 0x0080 */ unsigned int m_uCollisionGroups;
    /* 0x0084 */ unsigned int m_uCollisionGroupsToCollideWith;
};
// pdbx: 0x814F, 64 bytes
class Asura_Physics_MovementQuery_Results {
public:
    Asura_Physics_MovementQuery_Results(const Asura_Physics_MovementQuery &xInput);
    const Asura_AVector3 &GetEndPosition() const;
    const Asura_AVector3 &GetAllowedDisplacement() const;
    const Asura_AVector3 &GetLastCollisionNormal() const;
    int GetLastCollidedObjectHandle() const;
    unsigned int GetLastCollisonFaceFlags() const;
    ~Asura_Physics_MovementQuery_Results();
private:
    /* 0x0000 */ Asura_AVector3 m_xAllowedDisplacement;
    /* 0x0010 */ Asura_AVector3 m_xEndPosition;
    /* 0x0020 */ Asura_AVector3 m_xLastCollisionNormal;
    /* 0x0030 */ int m_iLastCollidedObjectHandle;
    /* 0x0034 */ unsigned int m_uLastCollisionFaceFlags;
};

// pdbx: 0x246ED, 160 bytes
class Asura_Physics_VehicleQuery : public Asura_Physics_MovementQuery {
public:
    Asura_Physics_VehicleQuery(const Asura_AVector3 &xStartPosition, const Asura_AVector3 &xDisplacement, const Asura_OBB &xOBB, Asura_Physics_MovementQuery::ASURA_PMQ_COLLISION_PROXY eCollisionProxy, const Asura_Physics_EnvironmentCache &xEnvironmentCache, unsigned int uCollisionGroups, unsigned int uCollisionGroupsToCollideWith);
    // match: 0x010F8E90
    const Asura_Physics_EnvironmentCache &GetEnvCache() const { return m_xEnvironmentCache; }
    void AdjustOrientation(Asura_AMatrix3x3 &xOrientation, const Asura_Euler_3 &xEulerDelta, const Asura_AVector3 &xCentreOfMassOffset);
private:
    /* 0x0090 */ const Asura_Physics_EnvironmentCache &m_xEnvironmentCache;
};

// pdbx: 0x246FC, 48 bytes
class Asura_Physics_VehicleQuery_Results {
public:
    Asura_Physics_VehicleQuery_Results(const Asura_Physics_VehicleQuery &xInput);
    float GetDistanceAllowed() const;
    const Asura_AVector3 &GetLastCollisionNormal() const;
protected:
    /* 0x0000 */ float m_fDistanceAllowed;
    /* 0x0010 */ Asura_AVector3 m_xEndPosition;
    /* 0x0020 */ Asura_AVector3 m_xLastCollisionNormal;
};





















// match: 0x00DA3A20
inline Asura_Physics_MovementQuery::~Asura_Physics_MovementQuery() { }


































// match: 0x00DA3A60
inline const Asura_AVector3 &Asura_Physics_MovementQuery_Results::GetEndPosition() const { return m_xEndPosition; }
// match: 0x00E29ED0
inline const Asura_AVector3 &Asura_Physics_MovementQuery_Results::GetAllowedDisplacement() const { return m_xAllowedDisplacement; }
// match: 0x016BB7C0
inline const Asura_AVector3 &Asura_Physics_MovementQuery_Results::GetLastCollisionNormal() const { return m_xLastCollisionNormal; }
// match: 0x0159DE20
inline int Asura_Physics_MovementQuery_Results::GetLastCollidedObjectHandle() const { return m_iLastCollidedObjectHandle; }
// match: 0x01721620
inline unsigned int Asura_Physics_MovementQuery_Results::GetLastCollisonFaceFlags() const { return m_uLastCollisionFaceFlags; }
// match: 0x00DA3AA0
inline Asura_Physics_MovementQuery_Results::~Asura_Physics_MovementQuery_Results() { }









































// match: 0x01125630
inline float Asura_Physics_VehicleQuery_Results::GetDistanceAllowed() const { return m_fDistanceAllowed; }
// match: 0x01125670
inline const Asura_AVector3 &Asura_Physics_VehicleQuery_Results::GetLastCollisionNormal() const { return m_xLastCollisionNormal; }
