#pragma once
#include "Physics/Asura_Physics_CollisionReport.h"
class Asura_AVector3;
class Asura_Bounding_Box;
class Asura_Collision_Object;
class Asura_Euler_3;
class Asura_Matrix_3x3;
template <typename T> class Asura_MempoolFactory_Template;
class Asura_Physics_EnvironmentCollisionReport;
class Asura_Physics_ObjectCollisionReport;
class Asura_Physics_RestFrame;
class Asura_Physics_RigidBodyInstance;
class Asura_Quat;
class Asura_Vector_3;

// guess: ASURA_PHYSICS_OBJECT_TYPE: read by 293 modules; narrowest common header (293 readers)
// pdbx: 0x4854, 4 bytes
enum ASURA_PHYSICS_OBJECT_TYPE {
    ASURA_PHYSICS_OBJECT_STATIC = 0,
    ASURA_PHYSICS_OBJECT_ACTOR = 1,
    ASURA_PHYSICS_OBJECT_DYNAMIC = 2,
    ASURA_PHYSICS_OBJECT_EXTERNALCONTROL = 3,
    NUM_ASURA_PHYSICS_OBJECT_TYPES = 4,
};

// pdbx: 0x234AC, 68 bytes
class Asura_Physics_Object {
public:
    enum AXIS_CONSTRAINT_ID {
        AXIS_CONSTRAINT_NONE = 0,
        AXIS_CONSTRAINT_Y_AXIS = 1,
        AXIS_CONSTRAINT_ALL_AXES = 2,
        AXIS_CONSTRAINT_SELF_RIGHTING = 3,
        NUM_AXIS_CONTRAINT_IDS = 4,
    };
    enum COLLISION_PROXY {
        COLLISION_PROXY_OBB = 0,
        COLLISION_PROXY_SPHERE = 1,
        COLLISION_PROXY_SPHERESTACK = 2,
        COLLISION_PROXY_POLYGONAL = 3,
        NUM_COLLISION_PROXIES = 4,
    };
    static void Reset();
    static Asura_Physics_Object *Create(ASURA_PHYSICS_OBJECT_TYPE eType);
    static void Destroy(Asura_Physics_Object *pxObject);
    static void SetDefaultFlagsOfPolysToIgnoreCallback(unsigned short (__cdecl *pfnCallback)());



















    // match: 0x00BA0460
    ASURA_PHYSICS_OBJECT_TYPE GetType() const { return m_eType; }
    void ChangeType(ASURA_PHYSICS_OBJECT_TYPE eType);




    // match: 0x00DCBCC0
    int GetHandle() const
    {
        return m_iRigidBodyHandle;
    }
    const Asura_Vector_3 &GetPosition() const;
    void SetPosition(const Asura_Vector_3 &xPosition);
    void TeleportTo(const Asura_Vector_3 &xPosition);
    const Asura_Matrix_3x3 &GetOrientation() const;
    void SetOrientation(const Asura_Matrix_3x3 &xOrient, bool bRotateAroundCentreOfMass);
    void SetOrientation(const Asura_Quat &xOrient);
    // match: 0x015C6F00
    void SetOrientationFromDir(const Asura_Vector_3 &xDir)
    {
        Asura_Matrix_3x3 xOrient;

        Asura_Maths::OrientationFromDirection(xOrient, xDir);
        SetOrientation(xOrient, false);
    }
    void SetOrientationFromEuler(const Asura_Euler_3 &);
    Asura_Physics_Object::AXIS_CONSTRAINT_ID GetAxisConstraint() const;
    void SetAxisConstraint(Asura_Physics_Object::AXIS_CONSTRAINT_ID eAxisConstraint);
    Asura_Physics_Object::COLLISION_PROXY GetCollisionProxy() const;
    void SetCollisionProxy(Asura_Physics_Object::COLLISION_PROXY eProxyType);
    const Asura_Bounding_Box &GetBoundingBox() const;
    // match: 0x00E29E90
    const Asura_Collision_Object *GetCollisionObject() const { return m_pxCollisionObject; }
    void SetCollisionObject(const Asura_Collision_Object *pxCollision);
    void SetLinVelocity(const Asura_Vector_3 &xLinVelocity);
    void SetAngVelocity(const Asura_Vector_3 &xAngVelocity);
    void SetVelocities(const Asura_Vector_3 &xLinVelocity, const Asura_Vector_3 &xAngVelocity);
    void GetVelocities(Asura_Vector_3 &xLinVelocity, Asura_Vector_3 &xAngVelocity) const;
    void GetActorJumpVelocity(Asura_Vector_3 &xJumpVelocity) const;
    void SetActorJumpVelocity(const Asura_Vector_3 &xJumpVelocity);
    void ZeroMomentum();
    void ZeroLinearMomentum();
    void ZeroAngularMomentum();
    void ApplyImpulse(const Asura_Vector_3 &xImpulse, bool bIgnoreMass);
    void ApplyImpulse(const Asura_Vector_3 &xImpulse, const Asura_Vector_3 &xPosition, bool bIgnoreMass);
    void ApplyRotationalImpulse(const Asura_Euler_3 &xAngularVelocity, bool bIgnoreMass);
    void SetupVehicle(const Asura_Bounding_Box &xBB, const Asura_AVector3 *pxBasePositions);
    bool IsAsleep() const;
    void WakeUp();
    void Sleep();
    bool IsIgnore() const;
    void SetIgnore(bool bIgnore);
    bool FeelsGravity() const;
    void SetFeelsGravity(bool bFeelsGravity);
    bool GetActorIsSuperSlidy() const;
    void SetActorIsSuperSlidy(bool bSuperSlidy);
    bool GetActorSuperSlidyOnFloor() const;
    void SetActorSuperSlidyOnFloor(bool bSuperSlidy);
    bool GetActorShouldTreatSteepSlopesAsVertical() const;
    void SetActorShouldTreatSteepSlopesAsVertical(bool bTreatAsVertical);
    bool GetActorMoveAsVehicle() const;
    void SetActorMoveAsVehicle(bool bMoveAsVehicle);
    bool GetActorDontPushActors() const;
    void SetActorDontPushActors(bool bDontPushActors);
    bool GetActorsShouldSlideOffMe() const;
    void SetActorsShouldSlideOffMe(bool bSlide);
    bool GetActorsDontPushMe() const;
    void SetActorsDontPushMe(bool bDontPush);
    bool ShouldReactToEnvironmentCollisions() const;
    void SetShouldReactToEnvironmentCollisions(bool bIgnore);
    bool ShouldReactToObjectCollisions() const;
    void SetShouldReactToObjectCollisions(bool bIgnore);
    bool ReportObjectCollisions() const;
    void SetReportObjectCollisions(bool bReport);
    const Asura_Physics_ObjectCollisionReport *GetObjectCollisionReportList() const;
    bool ReportEnvironmentCollisions() const;
    void SetReportEnvironmentCollisions(bool bReport);
    const Asura_Physics_EnvironmentCollisionReport *GetEnvironmentCollisionReportList() const;
    void SetReportObjectCollisionFX(bool bReport);
    bool GetReportObjectCollisionFX() const;
    void SetReportEnvironmentCollisionFX(bool bReport);
    bool GetReportEnvironmentCollisionFX() const;
    unsigned int GetAssociatedEntityGuid() const;
    void SetAssociatedEntityGuid(unsigned int uGuid);
    bool GetUseOwnGravityDirection() const;
    void SetUseOwnGravityDirection(bool bUseOwnGravityDirection);
    const Asura_AVector3 &GetOwnGravityDirection() const;
    void SetOwnGravityDirection(const Asura_AVector3 &xDirection);
    const Asura_AVector3 &GetGravityDirection() const;
    unsigned int GetSupportFeature(Asura_AVector3 *pxSupportPoints, const Asura_AVector3 &xAxis) const;
    float GetGravityScale() const;
    void SetGravityScale(float fGravityScale);
    float GetElasticity() const;
    void SetElasticity(float fElasticity);
    float GetFriction() const;
    void SetFriction(float fFriction);
    float GetDrag() const;
    void SetDrag(float fDrag);
    float GetAngularDrag() const;
    void SetAngularDrag(float fAngularDrag);
    bool IsInContactWithFloor() const;
    bool HasHitSomething() const;
    bool IsSupported() const;
    bool HasHitAnObject() const;
    bool IsOnlyCollideWithEnvironmentAndStaticObjects() const;
    // match: 0x00E2ADC0
    void SetOnlyCollideWithEnvironmentAndStaticObjects(bool bNewSetting)
    {
        SetIgnoreDynamicObjects(bNewSetting);
        SetIgnoreExternalControlObjects(bNewSetting);
    }
    void SetIgnoreDynamicObjects(bool bNewSetting);
    bool IsIgnoreDynamicObjects() const;
    void SetIgnoreExternalControlObjects(bool bNewSetting);
    bool IsIgnoreExternalControlObjects() const;
    unsigned short GetFlagsOfPolysToIgnore() const;
    void SetFlagsOfPolysToIgnore(const unsigned short usFlagsOfPolysToIgnore);
    float GetInvMass(bool bReturnEffectiveValue) const;
    void SetInvMass(float fInvMass);
    void SetUseAsRestFrame(bool bUseAsRestFrame);
    bool HasRestFrame() const;
    bool HasRestFrameFrom(const Asura_Physics_Object *pxOtherObject) const;
    const Asura_Physics_RestFrame *GetOwnedRestFrame() const;
    bool HasMatchingRestFrame(const Asura_Physics_RestFrame *pxRestFrame) const;
    unsigned int GetCollisionGroups() const;
    void SetCollisionGroups(unsigned int uGroupsBitfield);
    unsigned int GetCollisionGroupsToCollideWith() const;
    void SetCollisionGroupsToCollideWith(unsigned int uGroupsBitfield);
    void SetHandleToIgnore(int iHandle);
    bool IsInContactWithNearlyFloor() const;
    // match: 0x00E2B6F0
    void SetLinImpulse(const Asura_Vector_3 &xImpulse) { ApplyImpulse(xImpulse, true); }
    const Asura_Vector_3 &GetLinImpulse() const;
    // match: 0x00E2B7E0
    const Asura_Vector_3 &GetLinVelocity() const { return GetLinImpulse(); }
    int GetHandleToIgnore() const;
    void SetOnlyCollideWithEnvironment(bool);
    void SetAllSurfacesWalkable(bool bSet);
    bool GetAllSurfacesWalkable() const;
    void SetNotWalkableSurfaceFlags(unsigned short usFlags);
    unsigned short GetNotWalkableSurfaceFlags() const;
    void SetPolyFlagsToReturnForActorCollision(unsigned short usFlags);
    unsigned short GetPolyFlagsToReturnForActorCollision() const;
    const Asura_AVector3 &GetCentreOfMass() const;
    // match: 0x01541AD0
    const Asura_Physics_RigidBodyInstance *GetRigidBodyInstance() const { return m_pxRigidBodyInstance; }
private:
    static Asura_MempoolFactory_Template<Asura_Physics_Object> s_xFactory;
    /* 0x0000 */ ASURA_PHYSICS_OBJECT_TYPE m_eType;
    /* 0x0004 */ int m_iHandle;
    /* 0x0008 */ int m_iRigidBodyHandle;
    /* 0x000C */ Asura_Physics_RigidBodyInstance *m_pxRigidBodyInstance;
    /* 0x0010 */ const Asura_Collision_Object *m_pxCollisionObject;
    /* 0x0014 */ mutable Asura_Vector_3 m_xPosition;
    /* 0x0020 */ mutable Asura_Matrix_3x3 m_xOrientation;
};
