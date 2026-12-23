#pragma once
#include "Physics/Asura_Physics_BodyState.h"
#include "Physics/Asura_Physics_ContactCluster.h"
#include "Physics/Asura_Physics_EnvironmentCache.h"
#include "Physics/Constraints/Asura_Physics_Constraint_List.h"
class Asura_AMatrix3x3;
class Asura_AVector3;
class Asura_Bounding_Box;
class Asura_Physics_Constraint;
class Asura_Physics_EnvironmentCollisionReport;
class Asura_Physics_Island;
class Asura_Physics_ObjectCollisionReport;
class Asura_Physics_RestFrame;
class Asura_Physics_RigidBodyDefinition;
#include "Core/Asura_Mempool.h"
class Asura_Vector_3;
// pdbx: 0x234BA, 432 bytes
class Asura_Physics_RigidBodyInstance {
    friend class Asura_Physics_Solver;
    friend class Asura_Physics_Pairing;
    friend class Asura_Physics_Constraint_TwoBody;
    friend class Asura_Physics_System;
    friend class Asura_Physics_Object;
public:
    enum COLLISION_PROXY {
        COLLISION_PROXY_OBB = 0,
        COLLISION_PROXY_SPHERE = 1,
        COLLISION_PROXY_SPHERESTACK = 2,
        COLLISION_PROXY_POLYGONAL = 3,
    };
    typedef Asura_Physics_Constraint_List<Asura_Physics_Constraint *> ConstraintListType;
    static int CreateDynamicInstance();
    static int CreateStaticInstance();
    static int CreateExternallyControlledInstance();
    static int CreateVehicle(const Asura_Bounding_Box &xBB);
    static void Destroy(const int iHandle);
    void FlushCachedData();
    static void FlushCachedDataForAllInstances();
    static Asura_Physics_RigidBodyInstance *GetInstancePointer(int iHandle);
 // match: 0x010CFA30
    bool IsIgnore() const { return m_bIgnore; }
 // match: 0x010D0AD0
    bool IsDynamic() const { return !IsStatic() && !IsExternallyControlled(); }
 // match: 0x010CFA80
    bool IsActor() const { return m_bActor; }
 // match: 0x010D0B60
    bool IsExternallyControlled() const { return m_bExternallyControlled; }
 // match: 0x010D0BB0
    bool IsStatic() const { return m_bStatic; }
 // match: 0x010CFAD0
    bool IsAsleep() const { return m_bAsleep; }
    bool IsWideAwake() const;
 // match: 0x0110A920
    bool ShouldWakePartner() const { return (!m_bMotionless && !m_bAsleep); }
    bool HasContacts() const;
    bool HasConstraints() const;































































 // match: 0x010CFB20
    bool IsMeshDefinitionInvalid()
    {
        if (m_pxDefinition == NULL)
        {
            ASURA_ASSERTF(m_pxDefinition, "Rigid body definition not yet set for object with handle 0x%x (entity guid %u). Flagging as ignore.", m_iHandle, m_uEntityGuid);
            m_bIgnore = 1;
        }
        return m_pxDefinition == NULL;
    }
    const Asura_AVector3 &GetForceEffect() const;
 // match: 0x00E310E0
    const Asura_AMatrix3x3 &GetOrientation() const { return m_xBodyState.m_xOrientation; }
    const Asura_AVector3 &GetRenderingPosition() const;
 // match: 0x00EB9AE0
    const Asura_AVector3 &GetCentreOfMass() const { return m_xBodyState.m_xCentreOfMass; }
 // match: 0x010E6830
    const Asura_AVector3 &GetPreviousCentreOfMass() const { return m_xBodyState.m_xPreviousCentreOfMass; }
 // match: 0x00E31120
    const Asura_AVector3 &GetCollisionMeshCentre() const { return m_xBodyState.m_xCentreOfMass; }
    Asura_AVector3 GetHalfExtents() const;
    unsigned int GetSupportFeature(Asura_AVector3 *pxSupportPoints, const Asura_AVector3 &xAxis) const;
 // match: 0x010E4E50
    const Asura_Physics_RigidBodyDefinition *GetDefinition() const { return m_pxDefinition; }
    float GetInvMass(bool bReturnEffectiveValue) const;
    const Asura_AMatrix3x3 &GetInvInertiaTensorDiagonal() const;
    void SetOrientation(const Asura_AMatrix3x3 &xNewOrientation, bool bRotateAroundCentreOfMass);
    void SetPosition(const Asura_AVector3 &xNewPosition);
    void TeleportTo(const Asura_AVector3 &xNewPosition);
    void WakeUp();
    void Sleep();
    void SetIgnore(bool bIgnore);
    void SetActorIsSuperSlidy(bool bSuperSlidy);
    bool GetActorIsSuperSlidy() const;
    void SetActorSuperSlidyOnFloor(bool bSuperSlidy);
    bool GetActorSuperSlidyOnFloor() const;
    void SetActorShouldTreatSteepSlopesAsVertical(bool bVertical);
    bool GetActorShouldTreatSteepSlopesAsVertical() const;
    void SetActorMoveAsVehicle(bool bMoveAsVehicle);
 // match: 0x010D0C00
    bool GetActorMoveAsVehicle() const { return m_bActor_MoveAsVehicle; }
    void SetActorDontPushActors(bool bDontPushActors);
    bool GetActorDontPushActors() const;
    void SetLockYAxisToBeVertical(bool);
    void SetAllSurfacesWalkable(bool bSet);
    bool GetAllSurfacesWalkable() const;
    void SetNotWalkableSurfaceFlags(unsigned short usFlags);
    unsigned short GetNotWalkableSurfaceFlags() const;
    void SetPolyFlagsToReturnForActorCollision(unsigned short usFlags);
    unsigned short GetPolyFlagsToReturnForActorCollision() const;
    void SetInvMass(float fInvMass);
    void ApplyJumpVelocityChange(const Asura_AVector3 &);
    void ApplyVelocityChange(const Asura_AVector3 &xDelta);
    void ApplyAngularVelocityChange(const Asura_AVector3 &xDelta);
    void ApplyVelocityChangeAtRelativePosition(const Asura_AVector3 &xRel, const Asura_AVector3 &xDelta);
    void ApplyImpulseAtRelativePosition(const Asura_AVector3 &xRel, const Asura_AVector3 &xImpulse);
    void GetVelocitiesOfBody(Asura_AVector3 &xLinearVelocity, Asura_AVector3 &xAngularVelocity) const;
    Asura_AVector3 CalculateVelocityOfPointOnBody(const Asura_AVector3 &xPoint) const;
 // match: 0x01105030
    void CalculateVelocityOfRelativePointOnBody(const Asura_AVector3 &xRelPoint, Asura_AVector3 &xVelocity) const
    {
        xVelocity = m_xBodyState.m_xLinearVelocity + (m_xBodyState.m_xAngularVelocity ^ xRelPoint);
    }
    void SetVelocitiesOfBody(const Asura_AVector3 &xLinearVelocity, const Asura_AVector3 &xAngularVelocity);
    void SetAngularVelocityOfBody(const Asura_AVector3 &xAngularVelocity);
    void SetLinearVelocityOfBody(const Asura_AVector3 &xLinearVelocity);
 // match: 0x011426B0
    const Asura_AMatrix3x3 &GetWorldInvInertiaTensor() const { return m_xBodyState.m_xWorldInvInertiaTensor; }
    void ZeroMomentum();
    void ZeroAngularMomentum();
    void ZeroLinearMomentum();
    float GetGravityScale() const;
    void SetGravityScale(float fGravityScale);
    const Asura_AVector3 &GetGravityDirection() const;
    const Asura_AVector3 &GetOwnGravityDirection() const;
    void SetOwnGravityDirection(const Asura_AVector3 &xDirection);
 // match: 0x010CFC40
    bool GetUseOwnGravityDirection() const { return m_bUseOwnGravityDirection; }
    void SetUseOwnGravityDirection(bool bUseOwnGravityDirection);
    float GetElasticity() const;
    void SetElasticity(float fElasticity);
    float GetFriction() const;
    void SetFriction(float fFriction);
    float GetDrag() const;
    void SetDrag(float fDrag);
    float GetAngularDrag() const;
    void SetAngularDrag(float fAngularDrag);
    float GetGameTimeScaledDrag() const;
    float GetGameTimeScaledAngularDrag() const;
    void InitialiseFromDefinition();
    void MoveBase();
    void PreMoveActor();
    void MoveActor();
    void Integrate(const Asura_AVector3 &xLinearVelocity, const Asura_AVector3 &xAngularVelocity);
    void TestForNewContacts();
    void TestForNewContacts_SphereStack();
    void TestForNewContacts_OBB();
    void TestForNewContacts_ObjectVertices();
    void TestForNewContacts_EnvironmentVertices();
    void TestForNewContacts_Edges();
    void CalculateCollisionResponses(const Asura_Physics_ContactCluster *pxCluster, bool bInelastic);
    void RelaxPositionConstraints();
    void CalculateAllCollisionResponses(bool bInelastic);
    void AddContactPosition(const Asura_AVector3 &xPosition, const Asura_AVector3 &xNormal, float fPenetration);
    void PositionProjection(const Asura_AVector3 &xDisplacement, const Asura_AVector3 axContacts[], unsigned int uNumberOfContacts);
    void RegisterCollision(const Asura_AVector3 &xNormal);
    void ClearObstructionFlags();
    void CalculateRenderingPosition() const;
    void CheckSleepStatus();
 // match: 0x010F93E0
    static Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance> *GetPool() { return &s_xInstancePool; }
 // match: 0x010D0C50
    Asura_Physics_RigidBodyInstance *GetNextInstance() const { return m_pxNextInstance; }
 // match: 0x010D7380
    Asura_Physics_RigidBodyInstance *GetNext() const { return m_pxNextInstance; }







































































































































 // match: 0x010F9810
    void RemoveFromCurrentList()
    {
        if (m_pxNextInstance != NULL) {
            m_pxNextInstance->m_ppxPrevInstanceNextPointer = m_ppxPrevInstanceNextPointer;
        }
        ASURA_ASSERT(m_ppxPrevInstanceNextPointer, "Code bug: list error");

        if (m_ppxPrevInstanceNextPointer != NULL) {

            *m_ppxPrevInstanceNextPointer = m_pxNextInstance;
        }
    }
 // match: 0x010F9910
    void AddToList(Asura_Physics_RigidBodyInstance **ppxListHead)
    {
        if (*ppxListHead != NULL) {
            (*ppxListHead)->m_ppxPrevInstanceNextPointer = &m_pxNextInstance;
        }
        m_pxNextInstance = *ppxListHead;
        m_ppxPrevInstanceNextPointer = ppxListHead;
        *ppxListHead = this;
    }
 // match: 0x010D0C90
    static Asura_Physics_RigidBodyInstance *&GetDynamicList() { return s_pxDynamicList; }
 // match: 0x010D0CD0
    static Asura_Physics_RigidBodyInstance *&GetExternallyControlledList() { return s_pxExternallyControlledList; }
 // match: 0x010D0D10
    static Asura_Physics_RigidBodyInstance *&GetStaticList() { return s_pxStaticList; }
    const Asura_AVector3 GetPositionOnInstanceFace(unsigned int uFace, unsigned int uVertex);
    void GetInstanceFaceNormal(Asura_AVector3 &xNormal, const unsigned int uFace);
    unsigned short GetFlagsOfPolysToIgnore() const;
    void SetFlagsOfPolysToIgnore(const unsigned short usFlagsOfPolysToIgnore);
    void GetExtentsAlongAxis(const Asura_AVector3 &xAxis, float &fMin, float &fMax) const;
    void GetCentreAndHalfExtentAlongAxis(const Asura_AVector3 &xAxis, float &fCentre, float &fHalfExtent) const;
    bool HasHitSomething() const;
    bool HasHitAnObject() const;
    bool IsSupported() const;
 // match: 0x010D0D50
    Asura_Physics_Island *GetIsland() { return m_pxIsland; }
 // match: 0x010CFC90
    void SetIsland(Asura_Physics_Island *pxIsland) { m_pxIsland = pxIsland; }
    // match: 0x00E31160
    int GetHandle() const { return m_iHandle; }
    void SetHandleToIgnore(int);
    // match: 0x00E311A0
    int GetHandleToIgnore() const { return m_iHandleToIgnore; }
    void SetAssociatedEntityGuid(unsigned int uGuid);
 // match: 0x00D89C90
    unsigned int GetAssociatedEntityGuid() const { return m_uEntityGuid; }
 // match: 0x010E4F30
    Asura_Physics_RigidBodyInstance::COLLISION_PROXY GetCollisionProxy() const { return m_eCollisionProxy; }
    void SetCollisionProxy(Asura_Physics_RigidBodyInstance::COLLISION_PROXY eProxyType);
    void SetUseAsRestFrame(bool bUseAsRestFrame);
 // match: 0x0110A9A0
    bool HasOwnRestFrame() const { return m_bOwnsRestFrame; }
    void LinkToRestFrame(Asura_Physics_RestFrame *pxRestFrame);
    void UnlinkFromRestFrame();
    void MoveWithRestFrame();
    void CreateOwnRestFrame();
    void DestroyOwnRestFrame();
    bool HasRestFrame() const;
    void GetRestFrameDisplacement(Asura_Vector_3 &xDisplacement) const;
    bool HasRestFrameFrom(const Asura_Physics_RigidBodyInstance *pxOtherInstance) const;
    Asura_Physics_RestFrame *GetOwnedRestFrame() const;
    bool HasMatchingRestFrame(const Asura_Physics_RestFrame *pxRestFrame) const;
    bool ShouldReactToEnvironmentCollisions() const;
    void SetShouldReactToEnvironmentCollisions(bool bIgnore);
    bool ShouldReactToObjectCollisions() const;
    void SetShouldReactToObjectCollisions(bool bIgnore);
    void SetReportObjectCollisions(bool bReport);
    bool GetReportObjectCollisions() const;
    void SetReportEnvironmentCollisions(bool bReport);
    bool GetReportEnvironmentCollisions() const;
    void SetReportObjectCollisionFX(bool bReport);
    bool GetReportObjectCollisionFX() const;
    void SetReportEnvironmentCollisionFX(bool bReport);
    bool GetReportEnvironmentCollisionFX() const;
    void SetActorsSlideOffMe(bool bSlide);
    bool GetActorsSlideOffMe() const;
    void SetActorsDontPushMe(bool bDontPush);
 // match: 0x010D9800
    bool GetActorsDontPushMe() const { return m_bActorsDontPushMe; }
    void SetIgnoreDynamicObjects(bool);
 // match: 0x010D9850
    bool GetIgnoreDynamicObjects() const { return m_bIgnoreDynamicObjects; }
 // match: 0x010D0D90
    const Asura_Physics_ObjectCollisionReport *GetObjectCollisionReportList() const { return m_pxObjectCollisionReports; }
    const Asura_Physics_EnvironmentCollisionReport *GetEnvironmentCollisionReportList() const;
    void ClearCollisionReports();
    void AddObjectCollisionReport(const Asura_Physics_RigidBodyInstance *xCollidee);
 // match: 0x010D0DD0
    const Asura_Bounding_Box &GetBroadphaseAABB() const { return m_xBoundingBox; }
    void SetCollisionGroups(unsigned int uGroups);
 // match: 0x010DD060
    unsigned int GetCollisionGroups() const { return m_uCollisionGroupsBelongedTo; }
    void SetCollisionGroupsToCollideWith(unsigned int uGroups);
 // match: 0x010DD0A0
    unsigned int GetCollisionGroupsToCollideWith() const { return m_uCollisionGroupsToCollideWith; }
 // match: 0x011034C0
    bool CollisionGroupsAllowCollision(const Asura_Physics_RigidBodyInstance *pxOther) const
    {
        if ((GetCollisionGroupsToCollideWith() & pxOther->GetCollisionGroups()) == 0)
        {
            return false;
        }
        return (GetCollisionGroups() & pxOther->GetCollisionGroupsToCollideWith()) != 0;
    }
    void AddConstraint(Asura_Physics_Constraint *const pxConstraint);
    void RemoveConstraint(const Asura_Physics_Constraint *const pxConstraint);
    void ClearConstraints();
    Asura_Physics_BodyState *GetBodyState();
    Asura_AVector3 GetLargestHalfExtent() const;
private:
    void CalculateCollisionResponseCentreOfMass(Asura_AVector3 &xCentreOfMass) const;
    void AddEnvironmentCollisionReport(unsigned int uFaceID, const Asura_AVector3 &xNormal, const Asura_AVector3 &xPosition);
    void SetCollisionTestAABB(bool bUpdateEnvCache);
    void HandleOrientationConstraints();
    void CalculateInvInertiaTensorDiagonal();
    void CalculateWorldInvInertiaTensor();
    void UpdateGameTimeScaledDrag();
    void CalculateGameTimeScaledLinearDrag(float fGameTimeScale);
    void CalculateGameTimeScaledAngularDrag(float fGameTimeScale);
    /* 0x0000 */ Asura_Physics_BodyState m_xBodyState;
    /* 0x00A0 */ Asura_AVector3 m_xOwnGravityDirection;
    /* 0x00B0 */ Asura_AVector3 m_xForceEffect;
    /* 0x00C0 */ Asura_AVector3 m_xInvInertiaTensorDiagonal;
    /* 0x00D0 */ Asura_AVector3 m_xJumpVelocity;
    /* 0x00E0 */ mutable Asura_AVector3 m_xInstancePosition;
    /* 0x00F0 */ Asura_Physics_RigidBodyInstance *m_pxNextInstance;
    /* 0x00F4 */ Asura_Physics_RigidBodyInstance **m_ppxPrevInstanceNextPointer;
    /* 0x00F8 */ unsigned short m_usPolyFlagsToReturnForActorCollision;
    /* 0x00FA */ unsigned short m_usNotWalkableSurfaceFlags;
    union {
        struct {
            /* 0x00FC:0 */ unsigned int m_bAllSurfacesWalkable : 1;
            /* 0x00FC:1 */ unsigned int m_bAsleep : 1;
            /* 0x00FC:2 */ unsigned int m_bIgnore : 1;
            /* 0x00FC:3 */ unsigned int m_bHasAwakePartner : 1;
            /* 0x00FC:4 */ unsigned int m_bMotionless : 1;
            /* 0x00FC:5 */ unsigned int m_bStatic : 1;
            /* 0x00FC:6 */ unsigned int m_bExternallyControlled : 1;
            /* 0x00FC:7 */ unsigned int m_bActor : 1;
            /* 0x00FC:8 */ unsigned int m_bActor_MoveAsVehicle : 1;
            /* 0x00FC:9 */ unsigned int m_bActor_DontPushActors : 1;
            /* 0x00FC:10 */ unsigned int m_bOwnsRestFrame : 1;
            /* 0x00FC:11 */ unsigned int m_bActorsSlideOffMe : 1;
            /* 0x00FC:12 */ unsigned int m_bActorsDontPushMe : 1;
            /* 0x00FC:13 */ unsigned int m_bActor_SuperSlidy : 1;
            /* 0x00FC:14 */ unsigned int m_bActor_TreatSteepSlopesAsVertical : 1;
            /* 0x00FC:15 */ unsigned int m_bReportObjectCollisions : 1;
            /* 0x00FC:16 */ unsigned int m_bReportEnvironmentCollisions : 1;
            /* 0x00FC:17 */ unsigned int m_bReportObjectCollisionFX : 1;
            /* 0x00FC:18 */ unsigned int m_bReportEnvironmentCollisionFX : 1;
            /* 0x00FC:19 */ unsigned int m_bReportedEnvCollisionFXThisFrame : 1;
            /* 0x00FC:20 */ unsigned int m_bAxiallyAligned : 1;
            /* 0x00FC:21 */ unsigned int m_bLockYAxisToBeVertical : 1;
            /* 0x00FC:22 */ unsigned int m_bSelfRighting : 1;
            /* 0x00FC:23 */ unsigned int m_bIgnoreExternalControlObjects : 1;
            /* 0x00FC:24 */ unsigned int m_bIgnoreDynamicObjects : 1;
            /* 0x00FC:25 */ unsigned int m_bWasInContactWithFloor : 1;
            /* 0x00FC:26 */ unsigned int m_bIsInContactWithFloor : 1;
            /* 0x00FC:27 */ unsigned int m_bHasHitSomething : 1;
            /* 0x00FC:28 */ unsigned int m_bHasHitAnObject : 1;
            /* 0x00FC:29 */ unsigned int m_bIsSupported : 1;
            /* 0x00FC:30 */ unsigned int m_bFeelsGravity : 1;
            /* 0x00FC:31 */ unsigned int m_bUseOwnGravityDirection : 1;
        };
        /* 0x00FC */ unsigned int m_uAllBitFlags;
    };
    union {
        struct {
            /* 0x0100:0 */ unsigned int m_bReactToEnvironmentCollisions : 1;
            /* 0x0100:1 */ unsigned int m_bReactToObjectCollisions : 1;
            /* 0x0100:2 */ unsigned int m_bActor_SuperSlidyOnFloor : 1;
        };
        /* 0x0100 */ unsigned int m_uAllBitFlags2;
    };
    /* 0x0104 */ float m_fGravityScale;
    /* 0x0108 */ float m_fElasticity;
    /* 0x010C */ float m_fFriction;
    /* 0x0110 */ float m_fDrag;
    /* 0x0114 */ float m_fAngularDrag;
    /* 0x0118 */ float m_fLastGameTimeScale;
    /* 0x011C */ float m_fGameTimeScaledDrag;
    /* 0x0120 */ float m_fGameTimeScaledAngularDrag;
    /* 0x0124 */ Asura_Physics_RigidBodyInstance::COLLISION_PROXY m_eCollisionProxy;
    /* 0x0128 */ Asura_Physics_RigidBodyDefinition *m_pxDefinition;
    /* 0x012C */ Asura_AVector3 *m_pxObjectVertexPosition;
    /* 0x0130 */ Asura_AVector3 *m_pxObjectVertexPrevPosition;
    /* 0x0134 */ Asura_Physics_EnvironmentCache m_xEnvironmentCache;
    /* 0x0160 */ Asura_Bounding_Box m_xBoundingBox;
    /* 0x0178 */ float m_fTimeMotionless;
    /* 0x017C */ int m_iHandle;
    /* 0x0180 */ int m_iHandleToIgnore;
    /* 0x0184 */ unsigned int m_uEntityGuid;
    /* 0x0188 */ Asura_Physics_ObjectCollisionReport *m_pxObjectCollisionReports;
    /* 0x018C */ Asura_Physics_EnvironmentCollisionReport *m_pxEnvironmentCollisionReports;
    /* 0x0190 */ float m_fInvMass;
    /* 0x0194 */ Asura_Physics_Island *m_pxIsland;
    /* 0x0198 */ Asura_Physics_RestFrame *m_pxRestFrame;
    /* 0x019C */ Asura_Physics_ContactCluster_List m_xContactClusterList;
    /* 0x01A0 */ Asura_Physics_Constraint_List<Asura_Physics_Constraint *> m_xConstraintList;
    /* 0x01A8 */ unsigned int m_uCollisionGroupsBelongedTo;
    /* 0x01AC */ unsigned int m_uCollisionGroupsToCollideWith;
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void ResetAllCollisionReports();
    void DebuggingRender();
    Asura_Physics_RigidBodyInstance();
    ~Asura_Physics_RigidBodyInstance();
    void InitialiseInstanceAfterCreation(int iHandle);
    static Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance> s_xInstancePool;
    static Asura_Physics_RigidBodyInstance *s_pxDynamicList;
    static Asura_Physics_RigidBodyInstance *s_pxExternallyControlledList;
    static Asura_Physics_RigidBodyInstance *s_pxStaticList;
    friend class Asura_TrackingHandlePool_Node<Asura_Physics_RigidBodyInstance>;
public:
};
 // match: 0x010F9380
inline Asura_Physics_RigidBodyInstance *Asura_Physics_RigidBodyInstance::GetInstancePointer(int iHandle)
{
    return GetPool()->GetPointer(iHandle);
}

 // match: 0x010E8030
inline const Asura_AVector3 &Asura_Physics_RigidBodyInstance::GetRenderingPosition() const
{
    CalculateRenderingPosition();
    return m_xInstancePosition;
}
 // match: 0x010F9760
inline float Asura_Physics_RigidBodyInstance::GetInvMass(bool bReturnEffectiveValue) const
{
    return (bReturnEffectiveValue && (m_bStatic || m_bExternallyControlled)) ? 0.0f : m_fInvMass;
}
 // match: 0x010FC500
inline void Asura_Physics_RigidBodyInstance::Sleep()
{
    m_bAsleep = 1;
}
 // match: 0x010FCA60
inline void Asura_Physics_RigidBodyInstance::SetActorIsSuperSlidy(bool bSuperSlidy) { m_bActor_SuperSlidy = bSuperSlidy; }
 // match: 0x010FC950
inline bool Asura_Physics_RigidBodyInstance::GetActorIsSuperSlidy() const { return m_bActor_SuperSlidy; }
 // match: 0x010FCCA0
inline void Asura_Physics_RigidBodyInstance::SetActorSuperSlidyOnFloor(bool bSuperSlidy) { m_bActor_SuperSlidyOnFloor = bSuperSlidy; }
 // match: 0x010FCB90
inline bool Asura_Physics_RigidBodyInstance::GetActorSuperSlidyOnFloor() const { return m_bActor_SuperSlidyOnFloor; }

 // match: 0x010FCED0
inline void Asura_Physics_RigidBodyInstance::SetActorShouldTreatSteepSlopesAsVertical(bool bVertical) { m_bActor_TreatSteepSlopesAsVertical = bVertical; }

 // match: 0x010FCDC0
inline bool Asura_Physics_RigidBodyInstance::GetActorShouldTreatSteepSlopesAsVertical() const { return m_bActor_TreatSteepSlopesAsVertical; }

 // match: 0x010FD0C0
inline void Asura_Physics_RigidBodyInstance::SetActorMoveAsVehicle(bool bMoveAsVehicle) { m_bActor_MoveAsVehicle = bMoveAsVehicle; }

 // match: 0x010FD300
inline void Asura_Physics_RigidBodyInstance::SetActorDontPushActors(bool bDontPushActors) { m_bActor_DontPushActors = bDontPushActors; }

 // match: 0x010FD1F0
inline bool Asura_Physics_RigidBodyInstance::GetActorDontPushActors() const { return m_bActor_DontPushActors; }

 // match: 0x011010D0
inline void Asura_Physics_RigidBodyInstance::SetAllSurfacesWalkable(bool bSet) { m_bAllSurfacesWalkable = bSet; }

 // match: 0x011011F0
inline bool Asura_Physics_RigidBodyInstance::GetAllSurfacesWalkable() const { return m_bAllSurfacesWalkable; }

 // match: 0x01101300
inline void Asura_Physics_RigidBodyInstance::SetNotWalkableSurfaceFlags(unsigned short usFlags) { m_usNotWalkableSurfaceFlags = usFlags; }

 // match: 0x01101410
inline unsigned short Asura_Physics_RigidBodyInstance::GetNotWalkableSurfaceFlags() const { return m_usNotWalkableSurfaceFlags; }

 // match: 0x01101520
inline void Asura_Physics_RigidBodyInstance::SetPolyFlagsToReturnForActorCollision(unsigned short usFlags) { m_usPolyFlagsToReturnForActorCollision = usFlags; }

 // match: 0x01101630
inline unsigned short Asura_Physics_RigidBodyInstance::GetPolyFlagsToReturnForActorCollision() const { return m_usPolyFlagsToReturnForActorCollision; }

 // match: 0x010FB820
inline void Asura_Physics_RigidBodyInstance::ApplyVelocityChange(const Asura_AVector3 &xDelta)
{
    m_xBodyState.m_xLinearVelocity += xDelta;
}

 // match: 0x010FBDC0
inline void Asura_Physics_RigidBodyInstance::ApplyAngularVelocityChange(const Asura_AVector3 &xDelta)
{
    m_xBodyState.m_xAngularVelocity += xDelta;
}

 // match: 0x010FBA50
inline void Asura_Physics_RigidBodyInstance::ApplyVelocityChangeAtRelativePosition(const Asura_AVector3 &xRel, const Asura_AVector3 &xDelta)
{
    m_xBodyState.m_xLinearVelocity += xDelta;
    if (GetInvMass(true) != 0.0f) {
        m_xBodyState.m_xAngularVelocity += ((xRel ^ xDelta) * GetInvInertiaTensorDiagonal()) / GetInvMass(true);
    }
}

 // match: 0x010FBB40
inline void Asura_Physics_RigidBodyInstance::ApplyImpulseAtRelativePosition(const Asura_AVector3 &xRel, const Asura_AVector3 &xImpulse)
{
    m_xBodyState.m_xLinearVelocity += xImpulse * GetInvMass(true);
    m_xBodyState.m_xAngularVelocity += (xRel ^ xImpulse) * GetInvInertiaTensorDiagonal();
}

 // match: 0x010FEB10
inline void Asura_Physics_RigidBodyInstance::SetUseOwnGravityDirection(bool bUseOwnGravityDirection) { m_bUseOwnGravityDirection = bUseOwnGravityDirection; }

 // match: 0x010FF000
inline float Asura_Physics_RigidBodyInstance::GetElasticity() const { return m_fElasticity; }

 // match: 0x010FF160
inline void Asura_Physics_RigidBodyInstance::SetElasticity(float fElasticity) { m_fElasticity = fElasticity; }

 // match: 0x010FF7B0
inline float Asura_Physics_RigidBodyInstance::GetFriction() const { return m_fFriction; }

 // match: 0x010FF8E0
inline void Asura_Physics_RigidBodyInstance::SetFriction(float fFriction) { m_fFriction = fFriction; }

 // match: 0x010FF270
inline float Asura_Physics_RigidBodyInstance::GetDrag() const { return m_fDrag; }

 // match: 0x010FF570
inline float Asura_Physics_RigidBodyInstance::GetAngularDrag() const { return m_fAngularDrag; }

 // match: 0x011002D0
inline unsigned short Asura_Physics_RigidBodyInstance::GetFlagsOfPolysToIgnore() const
{
    return m_xEnvironmentCache.GetFlagsOfPolysToIgnore();
}

 // match: 0x011003F0
inline void Asura_Physics_RigidBodyInstance::SetFlagsOfPolysToIgnore(const unsigned short usFlagsOfPolysToIgnore)
{
    if (usFlagsOfPolysToIgnore != GetFlagsOfPolysToIgnore()) {
        m_xEnvironmentCache.SetFlagsOfPolysToIgnore(usFlagsOfPolysToIgnore);
        m_xEnvironmentCache.Flush();
    }
}

 // match: 0x010FFB40
inline bool Asura_Physics_RigidBodyInstance::HasHitSomething() const { return m_bHasHitSomething; }

 // match: 0x010FFE80
inline bool Asura_Physics_RigidBodyInstance::HasHitAnObject() const { return m_bHasHitAnObject; }

 // match: 0x010FFCE0
inline bool Asura_Physics_RigidBodyInstance::IsSupported() const { return m_bIsSupported; }

 // match: 0x010FE940
inline void Asura_Physics_RigidBodyInstance::SetAssociatedEntityGuid(unsigned int uGuid) { m_uEntityGuid = uGuid; }

 // match: 0x010FB4E0
inline void Asura_Physics_RigidBodyInstance::SetCollisionProxy(Asura_Physics_RigidBodyInstance::COLLISION_PROXY eProxyType)
{
    m_eCollisionProxy = eProxyType;
    CalculateInvInertiaTensorDiagonal();
    SetCollisionTestAABB(false);
}

 // match: 0x01100780
inline bool Asura_Physics_RigidBodyInstance::HasRestFrame() const { return m_pxRestFrame != NULL; }

 // match: 0x010FD860
inline bool Asura_Physics_RigidBodyInstance::ShouldReactToEnvironmentCollisions() const { return m_bReactToEnvironmentCollisions; }

 // match: 0x010FD970
inline void Asura_Physics_RigidBodyInstance::SetShouldReactToEnvironmentCollisions(bool bIgnore) { m_bReactToEnvironmentCollisions = bIgnore; }

 // match: 0x010FDA90
inline bool Asura_Physics_RigidBodyInstance::ShouldReactToObjectCollisions() const { return m_bReactToObjectCollisions; }

 // match: 0x010FDBA0
inline void Asura_Physics_RigidBodyInstance::SetShouldReactToObjectCollisions(bool bIgnore) { m_bReactToObjectCollisions = bIgnore; }

 // match: 0x010FDE10
inline void Asura_Physics_RigidBodyInstance::SetReportObjectCollisions(bool bReport) { m_bReportObjectCollisions = bReport; }

 // match: 0x010FDCC0
inline bool Asura_Physics_RigidBodyInstance::GetReportObjectCollisions() const { return m_bReportObjectCollisions && !IsStatic(); }

 // match: 0x010FE150
inline void Asura_Physics_RigidBodyInstance::SetReportEnvironmentCollisions(bool bReport) { m_bReportEnvironmentCollisions = bReport; }

 // match: 0x010FE000
inline bool Asura_Physics_RigidBodyInstance::GetReportEnvironmentCollisions() const { return m_bReportEnvironmentCollisions && !IsStatic(); }

 // match: 0x010FE380
inline void Asura_Physics_RigidBodyInstance::SetReportObjectCollisionFX(bool bReport) { m_bReportObjectCollisionFX = bReport; }

 // match: 0x010FE4B0
inline bool Asura_Physics_RigidBodyInstance::GetReportObjectCollisionFX() const { return m_bReportObjectCollisionFX && !IsStatic(); }

 // match: 0x010FE600
inline void Asura_Physics_RigidBodyInstance::SetReportEnvironmentCollisionFX(bool bReport) { m_bReportEnvironmentCollisionFX = bReport; }

 // match: 0x010FE730
inline bool Asura_Physics_RigidBodyInstance::GetReportEnvironmentCollisionFX() const { return m_bReportEnvironmentCollisionFX && !IsStatic(); }

 // match: 0x010FD540
inline void Asura_Physics_RigidBodyInstance::SetActorsSlideOffMe(bool bSlide) { m_bActorsSlideOffMe = bSlide; }

 // match: 0x010FD430
inline bool Asura_Physics_RigidBodyInstance::GetActorsSlideOffMe() const { return m_bActorsSlideOffMe; }

 // match: 0x010FD730
inline void Asura_Physics_RigidBodyInstance::SetActorsDontPushMe(bool bDontPush) { m_bActorsDontPushMe = bDontPush; }

 // match: 0x010FE280
inline const Asura_Physics_EnvironmentCollisionReport *Asura_Physics_RigidBodyInstance::GetEnvironmentCollisionReportList() const { return m_pxEnvironmentCollisionReports; }

 // match: 0x01100DF0
inline void Asura_Physics_RigidBodyInstance::SetCollisionGroups(unsigned int uGroups) { m_uCollisionGroupsBelongedTo = uGroups; }

 // match: 0x01100FC0
inline void Asura_Physics_RigidBodyInstance::SetCollisionGroupsToCollideWith(unsigned int uGroups) { m_uCollisionGroupsToCollideWith = uGroups; }

 // match: 0x011211E0
inline const Asura_AVector3 &Asura_Physics_RigidBodyInstance::GetForceEffect() const { return m_xForceEffect; }

 // match: 0x01121220
inline float Asura_Physics_RigidBodyInstance::GetGameTimeScaledDrag() const { return m_fGameTimeScaledDrag; }

 // match: 0x01121260
inline float Asura_Physics_RigidBodyInstance::GetGameTimeScaledAngularDrag() const { return m_fGameTimeScaledAngularDrag; }

 // match: 0x0112F760
inline Asura_Physics_RigidBodyInstance::Asura_Physics_RigidBodyInstance() {}

 // match: 0x0112F480
inline Asura_Physics_RigidBodyInstance::~Asura_Physics_RigidBodyInstance() {}















// match: 0x0110B380
inline Asura_Physics_BodyState *Asura_Physics_RigidBodyInstance::GetBodyState()
{
    return &m_xBodyState;
}
