#pragma once

#include "Physics/Asura_Physics_BodyState.h"
#include "Physics/Asura_Physics_Broadphase.h"
#include "Physics/Asura_Physics_ContactCluster.h"
#include "Physics/Asura_Physics_EnvironmentCache.h"
#include "Physics/Asura_Physics_Ragdoll_Description.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "Physics/Constraints/Asura_Physics_Constraint.h"
#include "Physics/Constraints/Asura_Physics_Constraint_List.h"

class Asura_AMatrix3x3;
class Asura_AVector3;
class Asura_Animation;
class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_CollisionMesh;
class Asura_Matrix_3x3;
#include "Core/Asura_MempoolFactory_Template.h"
#include "Collections/Deprecated/Asura_List.h"
class Asura_Physics_Island;
class Asura_Physics_Island_RagdollNode;
class Asura_Physics_MPR_Body;
class Asura_Physics_RagdollList;
class Asura_Physics_Ragdoll_CollisionObject;
class Asura_Physics_Ragdoll_Constraint;
class Asura_Physics_RestFrame;
class Asura_Physics_Solver_Body;
class Asura_Physics_Solver_ConeTwistConstraint;
class Asura_Physics_Solver_Data;
class Asura_Physics_Solver_SingleBodyConstraint;
class Asura_Physics_Tri;
class Asura_String;
template <typename T> class Asura_TemplateHashTree;
template <typename T> class Asura_TrackingHandlePool_Iterator;
class Asura_Vector_3;













// pdbx: 0x5D23, 64 bytes
class Asura_Physics_Ragdoll_CFX_Reporter {
public:



    // match: 0x0110BD10
    void Reset()
    {
        m_fVelocityDotNormal = 0.0f;
    }
    // match: 0x011137B0
    void RegisterContactWithEnv(const Asura_AVector3 &xUnscaledVelocity, const Asura_AVector3 &xPosition, const Asura_AVector3 &xNormal, unsigned int uEnvironmentFaceID)
    {


        float fVelocityDotNormal;
        fVelocityDotNormal = -xUnscaledVelocity * xNormal;

        if (fVelocityDotNormal > m_fVelocityDotNormal) {

            m_xUnscaledVelocity = xUnscaledVelocity;
            m_xPosition = xPosition;
            m_xNormal = xNormal;
            m_uEnvironmentFaceID = uEnvironmentFaceID;
            m_fVelocityDotNormal = fVelocityDotNormal;

            m_uHitEntity = 0u;
            m_iHitEntityPhysicsHandle = -1;
        }
    }
    // match: 0x01114490
    void RegisterContactWithEntity(const Asura_AVector3 &xUnscaledVelocity, const Asura_AVector3 &xPosition, const Asura_AVector3 &xNormal, unsigned int uHitEntity, const int iHitEntityPhysicsHandle)
    {


        float fVelocityDotNormal;
        fVelocityDotNormal = -xUnscaledVelocity * xNormal;

        if (fVelocityDotNormal > m_fVelocityDotNormal) {

            m_xUnscaledVelocity = xUnscaledVelocity;
            m_xPosition = xPosition;
            m_xNormal = xNormal;
            m_fVelocityDotNormal = fVelocityDotNormal;
            m_uHitEntity = uHitEntity;
            m_iHitEntityPhysicsHandle = iHitEntityPhysicsHandle;

            m_uEnvironmentFaceID = 0u;
        }
    }
    void CreateReports(unsigned int uEntityGuid) const;
private:
    /* 0x0000 */ Asura_AVector3 m_xUnscaledVelocity;
    /* 0x0010 */ Asura_AVector3 m_xPosition;
    /* 0x0020 */ Asura_AVector3 m_xNormal;
    /* 0x0030 */ unsigned int m_uEnvironmentFaceID;
    /* 0x0034 */ unsigned int m_uHitEntity;
    /* 0x0038 */ int m_iHitEntityPhysicsHandle;
    /* 0x003C */ float m_fVelocityDotNormal;
};









// pdbx: 0x5AB9, 224 bytes
class Asura_Physics_Ragdoll {
    friend class Asura_Physics_Solver; friend class Asura_Physics_Ragdoll_System;
public:
    typedef Asura_Physics_Constraint_List<Asura_Physics_Ragdoll_Constraint> ConstraintListType;
    typedef Asura_Physics_Constraint_ListNode<Asura_Physics_Ragdoll_Constraint> ConstraintNodeType;
    void Initialise(Asura_Animation *pxAnim, const Asura_Physics_Ragdoll_Description *pxDesc, const Asura_Vector_3 &xAnimPos, const Asura_Matrix_3x3 &xAnimOri, float fTweenDuration);
    void Shutdown();
    void Update();
    void ZeroMomentum();
    void ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;







    // match: 0x0174ACC0
    void SetReportEnvironmentCollisionFX(bool bReport) { m_bReportEnvironmentCollisionFX = bReport; }
    bool GetReportEnvironmentCollisionFX() const { return m_bReportEnvironmentCollisionFX; } // match: 0x0110BDF0
    void SetReportObjectCollisionFX(bool);
    // match: 0x0110BE40
    bool GetReportObjectCollisionFX() const { return m_bReportObjectCollisionFX; }

    // match: 0x0174AD20
    void SetAssociatedEntityGuid(unsigned int uGuid) { m_uEntityGuid = uGuid; }
    unsigned int GetAssociatedEntityGuid() const { return m_uEntityGuid; } // match: 0x010DBE10

    const Asura_Physics_Ragdoll_Description *GetRagdollDescription() const;
    const Asura_Bounding_Box &GetBoundingBox() const;
    const Asura_Bounding_Box &GetBroadphaseAABB() const;
    void GetRenderingPosition(Asura_Vector_3 &xPosition) const;
    void GetRenderingOrientation(Asura_Matrix_3x3 &xOrientation) const;
    const Asura_Physics_Ragdoll_CollisionObject &GetCollisionObject(const unsigned int uIndex) const;
    Asura_Physics_Ragdoll_CollisionObject &GetCollisionObject(const unsigned int uIndex);
    const Asura_AVector3 &GetObjectPosition(const unsigned int uIndex) const;
    const Asura_AMatrix3x3 &GetObjectOrientation(const unsigned int uIndex) const;
    unsigned int GetNumberOfObjects() const;
    unsigned int FindNearestObject(const Asura_AVector3 &xPosition) const;











    void ApplyImpulseToAll(const Asura_AVector3 &xImpulse, const bool bIgnoreMass);
    void ApplyImpulseToNearbyNodes(const Asura_AVector3 &xPosition, const Asura_AVector3 &xImpulse);
    void ApplyImpulseToNearestObject(const Asura_AVector3 &xPosition, const Asura_AVector3 &xImpulse);

    // match: 0x00E60670
    void ApplyImpulseToAll(const Asura_Vector_3 &xImpulse, const bool bIgnoreMass) { ApplyImpulseToAll(Asura_AVector3(xImpulse), bIgnoreMass); }
    void ApplyImpulseToNearbyNodes(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xImpulse) { ApplyImpulseToNearbyNodes(Asura_AVector3(xPosition), Asura_AVector3(xImpulse)); } // match: 0x00E60800
    void ApplyImpulseToNearestObject(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xImpulse) { ApplyImpulseToNearestObject(Asura_AVector3(xPosition), Asura_AVector3(xImpulse)); } // match: 0x0155A340
    void SetDrag(float fDrag);
    void SetDrag(float fDrag, unsigned int uIndex);
    float GetDrag(unsigned int uIndex) const;

    // match: 0x01133410
    Asura_Physics_Constraint_ListNode<Asura_Physics_Ragdoll_Constraint> *GetFirstConstraint() { return m_xConstraintList.GetFirstNode(); }
    Asura_Physics_Constraint_ListNode<Asura_Physics_Ragdoll_Constraint> *AddConstraint(const Asura_Physics_Ragdoll_Constraint &xConstraint);
    bool HasAnyConstraints() const;
    void RemoveConstraint(Asura_Physics_Constraint_ListNode<Asura_Physics_Ragdoll_Constraint> *const pxConstraintNode);
    void ClearConstraints();






    // match: 0x00E5FB30
    bool IsAsleep() const { return m_bAsleep; }
    bool ShouldWakePartner() const { return IsMoving() && !IsAsleep(); } // match: 0x01114310

    // match: 0x010D0E10
    bool IsIgnore() const { return false; }
    bool IsStatic() const;
    bool IsDynamic() const { return true; } // match: 0x010DDA00
    bool IsExternallyControlled() const;
    // match: 0x010D0E50
    Asura_Physics_Island *GetIsland() const { return m_pxIsland; }
    void SetIsland(Asura_Physics_Island *const pxIsland);
    void CreateIsland();
    void FindEnvironmentContacts(Asura_Physics_Solver_Data *const, Asura_Physics_Solver_Body *);



    // match: 0x011143A0
    bool IsMoving() const { return m_fTimeMotionless == 0.0f; }
    bool IsInContactWithSomething() const;




    // match: 0x00E5F8A0
    float GetTimeSinceCreation() const { return m_fTimeSinceCreation; }


    // match: 0x00B99080
    void WakeUp()
    {
        m_bAsleep = false;
        m_fTimeMotionless = 0.0f;
        m_fTimeInContact = 0.0f;
        m_usNearbyObjectCountWhenAsleep = 0;
        m_bHasUpdatedAnimOnceWhileAsleep = false;
    }
    void Sleep();



    // match: 0x0174AD70
    unsigned short GetFlagsOfPolysToIgnore() const { return m_usFlagsOfPolysToIgnore; }
    void SetFlagsOfPolysToIgnore(const unsigned short usFlags);

    // match: 0x010D0E90
    bool GetIgnoreStaticObjects() const { return m_bIgnoreStaticObjects; }
    void SetIgnoreStaticObjects(bool);

    // match: 0x010D0EE0
    bool GetIgnoreExternalControlObjects() const { return m_bIgnoreExternalControlObjects; }
    void SetIgnoreExternalControlObjects(bool);

    // match: 0x010D0F30
    bool GetIgnoreDynamicObjects() const { return m_bIgnoreDynamicObjects; }
    void SetIgnoreDynamicObjects(bool);
    // match: 0x01114FA0
    bool GetIgnoreRagdolls() const { return m_bIgnoreRagdolls; }
    void SetIgnoreRagdolls(bool);

    // match: 0x010DCF80
    bool GetIgnoreActorObjects() const { return m_bIgnoreActorObjects; }
    void SetIgnoreActorObjects(bool);

    // match: 0x011136F0
    bool GetIgnoreEnvironment() const { return m_bIgnoreEnvironment; }
    void SetIgnoreEnvironment(bool bIgnore) { m_bIgnoreEnvironment = bIgnore; } // match: 0x00B99B90

    bool GetWakeOnContact() const;

    // match: 0x0155B670
    void SetWakeOnContact(bool bWake) { m_bWakeOnContact = bWake; }
    // match: 0x0110F170
    bool GetIsInContactWithObject() const { return m_bIsInContactWithObject; }
    void SetIsInContactWithObject(bool bFlag) { m_bIsInContactWithObject = bFlag; } // match: 0x010D0F80
    int GetHandleToIgnore() const;
    void SetHandleToIgnore(int);
    void DebugRender();



    // match: 0x00B991E0
    Asura_Animation *GetAnimation() const { return m_pxAnim; }





    // match: 0x014DE520
    bool SetBonePosition(const unsigned int uBoneID, const Asura_Vector_3 &xPosition) { return false; }
    // match: 0x0174ADC0
    void SetCollisionGroups(unsigned int uGroups) { m_uCollisionGroupsBelongedTo = uGroups; }
    unsigned int GetCollisionGroups() const { return m_uCollisionGroupsBelongedTo; } // match: 0x010DD0E0
    // match: 0x0174AE10
    void SetCollisionGroupsToCollideWith(unsigned int uGroups) { m_uCollisionGroupsToCollideWith = uGroups; }
    unsigned int GetCollisionGroupsToCollideWith() const { return m_uCollisionGroupsToCollideWith; } // match: 0x010DD120

    // match: 0x010DCFD0
    bool CollisionGroupsAllowCollision(const Asura_Physics_RigidBodyInstance *pxRigidBody) const
    {

        if ((GetCollisionGroupsToCollideWith() & pxRigidBody->GetCollisionGroups()) == 0) { return false; }


        return (GetCollisionGroups() & pxRigidBody->GetCollisionGroupsToCollideWith()) != 0;
    }


    // match: 0x0110BCB0
    void ResetCFX()
    {
        m_xCFXReporter.Reset();
    }
    // match: 0x0110BD60
    void ReportCFX() {
        if (GetReportEnvironmentCollisionFX() || GetReportObjectCollisionFX()) {

            m_xCFXReporter.CreateReports(GetAssociatedEntityGuid());
        }
    }
    // match: 0x01113740
    void RegisterEnvCFX(const Asura_AVector3 &xUnscaledVelocity, const Asura_AVector3 &xPosition, const Asura_AVector3 &xNormal, unsigned int uEnvironmentFaceID) {
        m_xCFXReporter.RegisterContactWithEnv(xUnscaledVelocity, xPosition, xNormal, uEnvironmentFaceID);
    }
    // match: 0x01114420
    void RegisterEntityCFX(const Asura_AVector3 &xUnscaledVelocity, const Asura_AVector3 &xPosition, const Asura_AVector3 &xNormal, unsigned int uHitGuid, const int iHitPhysicsHandle)
    {
        m_xCFXReporter.RegisterContactWithEntity(xUnscaledVelocity, xPosition, xNormal, uHitGuid, iHitPhysicsHandle);
    }
    void LinkToRestFrame(Asura_Physics_RestFrame *pxRestFrame);
    void MoveWithRestFrame();



    // match: 0x010DCE40
    bool ShouldIgnoreObject(const Asura_Physics_RigidBodyInstance *pxObject) const
    {
        if (pxObject->GetHandle() == m_iHandleToIgnore) { return true; }

        if (!CollisionGroupsAllowCollision(pxObject)) { return true; }

        if (GetIgnoreActorObjects() && pxObject->IsActor()) { return true; }
        if (GetIgnoreStaticObjects() && pxObject->IsStatic()) { return true; }
        if (GetIgnoreExternalControlObjects() && pxObject->IsExternallyControlled()) { return true; }
        if (GetIgnoreDynamicObjects() && pxObject->IsDynamic()) { return true; }

        return false;
    }
    bool ShouldIgnoreObject(const Asura_Physics_Ragdoll *) const;
    bool ShouldIgnoreObject(const Asura_Physics_Ragdoll_CollisionObject *const pxObject, const Asura_Physics_Ragdoll *const pxParentRagdoll) const;







    // match: 0x0110F1C0
    void ClearCollisionList()
    {
        m_xCollisionList.Reset();
    }
    // match: 0x0110F4A0
    const Asura_Physics_Broadphase_Entry *GetCollisionList()
    {
        return m_xCollisionList.GetFirstEntry();
    }
    void AddToCollisionList(Asura_Physics_Ragdoll *);
    // match: 0x010DD160
    void AddToCollisionList(Asura_Physics_RigidBodyInstance *pxInstance)
    {
        m_xCollisionList.AddEntry(pxInstance);
    }
    void CheckForObjectsWakingUs();
private:
    void UpdateAnimation();
    void UpdateBoundingBox();
    void UpdateBroadphaseAABB();
    void SetupConeTwist(Asura_Physics_Solver_ConeTwistConstraint &xConstraint, const Asura_Physics_Ragdoll_Desc_Joint &xJoint, Asura_Physics_Solver_Body *pxBodies);
    void SetupConstraint(Asura_Physics_Solver_SingleBodyConstraint &xSolverConstraint, Asura_Physics_Ragdoll_Constraint &xPhysicsConstraint, Asura_Physics_Solver_Body *pxBody);
    void CheckSleepiness();
    void UnlinkFromRestFrame();
    void GetWorldSpaceBones(const Asura_Vector_3 &xBaseOffset, const Asura_Vector_3 &xAnimPos, const Asura_Matrix_3x3 &xAnimOri, Asura_Vector_3 *pxPositions, Asura_Matrix_3x3 *pxOrientations) const;
    /* 0x0000 */ Asura_Animation *m_pxAnim;
    /* 0x0004 */ const Asura_Physics_Ragdoll_Description *m_pxRagdollDesc;
    /* 0x0008 */ Asura_Bounding_Box m_xBoundingBox;
    /* 0x0020 */ Asura_Bounding_Box m_xBroadphaseAABB;
    /* 0x0038 */ Asura_Physics_Constraint_List<Asura_Physics_Ragdoll_Constraint> m_xConstraintList;
    /* 0x0040 */ Asura_Physics_Ragdoll_CollisionObject *m_pxCollisionObjects;
    /* 0x0044 */ Asura_Matrix_3x3 *m_pxNodeOrientations;
    /* 0x0048 */ Asura_Vector_3 *m_pxNodePositions;
    /* 0x004C */ Asura_Physics_Island *m_pxIsland;
    /* 0x0050 */ Asura_Physics_Broadphase_Query m_xCollisionList;
    /* 0x0054:0 */ unsigned int m_bAsleep : 1;
    /* 0x0054:1 */ unsigned int m_bHasUpdatedAnimOnceWhileAsleep : 1;
    /* 0x0054:2 */ unsigned int m_bReportEnvironmentCollisionFX : 1;
    /* 0x0054:3 */ unsigned int m_bReportObjectCollisionFX : 1;
    /* 0x0054:4 */ unsigned int m_bIgnoreEnvironment : 1;
    /* 0x0054:5 */ unsigned int m_bIgnoreStaticObjects : 1;
    /* 0x0054:6 */ unsigned int m_bIgnoreExternalControlObjects : 1;
    /* 0x0054:7 */ unsigned int m_bIgnoreDynamicObjects : 1;
    /* 0x0054:8 */ unsigned int m_bIgnoreActorObjects : 1;
    /* 0x0054:9 */ unsigned int m_bIgnoreRagdolls : 1;
    /* 0x0054:10 */ unsigned int m_bWakeOnContact : 1;
    /* 0x0054:11 */ unsigned int m_bIsInContactWithObject : 1;
    /* 0x0058 */ unsigned int m_uEntityGuid;
    /* 0x005C */ float m_fTimeMotionless;
    /* 0x0060 */ float m_fTimeInContact;
    /* 0x0064 */ float m_fTimeSinceCreation;
    /* 0x0070 */ Asura_Physics_Ragdoll_CFX_Reporter m_xCFXReporter;
    /* 0x00B0 */ Asura_Physics_RestFrame *m_pxRestFrame;
    /* 0x00B4 */ unsigned short m_usFlagsOfPolysToIgnore;
    /* 0x00B6 */ unsigned short m_usNearbyObjectCountWhenAsleep;
    /* 0x00B8 */ int m_iHandleToIgnore;
    /* 0x00BC */ unsigned int m_uCollisionGroupsBelongedTo;
    /* 0x00C0 */ unsigned int m_uCollisionGroupsToCollideWith;
    /* 0x00C4 */ Asura_Matrix_3x3 *m_pxInitialNodeOrientations;
    /* 0x00C8 */ Asura_Vector_3 *m_pxInitialNodePositions;
    /* 0x00CC */ float m_fTweenTime;
    /* 0x00D0 */ float m_fTweenDuration;
};

// pdbx: 0x5ED5, 1 bytes
class Asura_Physics_Ragdoll_System {
    friend class Asura_Ragdoll_Broadphase_Query;
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void TriggerRagdollUpdate();
    static void FinishRagdollUpdate();
    static void UpdateAnimations();
    static void DebugRender();
    static const Asura_Physics_Ragdoll_Description *GetRagdollDescription(const unsigned int uHashID);
    static Asura_Physics_Ragdoll_Description *GetRagdollDescription(const Asura_String &xName);
    static int CreateRagdoll(const Asura_Physics_Ragdoll_Description &xRagdollDesc, Asura_Animation *pxAnim, const Asura_Vector_3 &xAnimPos, const Asura_Matrix_3x3 &xAnimOri, float fTweenDuration);
    static void DestroyRagdoll(const int iHandle);
    static Asura_Physics_Ragdoll_Description *CreateNewRagdollDescription(const Asura_String &xName);




























































    // match: 0x00B996B0
    static Asura_Physics_Ragdoll *GetRagdollPointer(const int iHandle) {
        return s_xFactory.GetInstancePointer(iHandle);
    }

    // match: 0x010D0FE0
    static Asura_TrackingHandlePool_Iterator<Asura_Physics_Ragdoll> GetIterator()
    {
        return s_xFactory.GetPool()->GetIterator();
    }
    static unsigned int GetNumberOfActiveRagdolls();
    static unsigned int GetNumberOfRagdolls();
    static float GetTimeSlice();
    static void FindRagdollContacts(Asura_Physics_Island *const pxIsland, Asura_Physics_Solver_Data *const pxSolver);
private:
    static void UpdateRagdollThread(Asura_Physics_RagdollList *pxEntry);
    static Asura_MempoolFactory_Template<Asura_Physics_Ragdoll> s_xFactory;
public:
    typedef Asura_TemplateHashTree<Asura_Physics_Ragdoll_Description> RagdollDescriptionTree;
private:
    static Asura_TemplateHashTree<Asura_Physics_Ragdoll_Description> s_xRagdollDescriptionTree;
};



















// pdbx: 0x5E44, 288 bytes
class Asura_Physics_Ragdoll_CollisionObject {
public:

    Asura_Physics_Ragdoll_CollisionObject();


    // match: 0x01119910
    Asura_Physics_BodyState *GetBodyState() { return &m_xBodyState; }
    const Asura_Physics_BodyState *GetBodyState() const;

    // match: 0x01110030
    const Asura_AMatrix3x3 &GetOrientation() const { return m_xBodyState.m_xOrientation; }
    // match: 0x010E6B80
    const Asura_AVector3 &GetCentreOfMass() const { return m_xBodyState.m_xCentreOfMass; }
    const Asura_AVector3 &GetPosition() const { return GetCentreOfMass(); } // match: 0x010E6B30
    const Asura_AVector3 &GetPreviousPosition() const { return m_xBodyState.m_xPreviousCentreOfMass; } // match: 0x010E6BC0
    // match: 0x011138A0
    const Asura_AVector3 &GetLinearVelocity() const { return m_xBodyState.m_xLinearVelocity; }
    const Asura_AVector3 &GetAngularVelocity() const { return m_xBodyState.m_xAngularVelocity; } // match: 0x0110F220
    // match: 0x01119520
    const Asura_AMatrix3x3 &GetWorldInvInertiaTensor() const { return m_xBodyState.m_xWorldInvInertiaTensor; }

    void Integrate();
    void ZeroMomentum();
    void CalculateWorldInvInertiaTensor();
    void UpdateGameTimeScaledDrag();





    // match: 0x01110E20
    void ApplyImpulseAtRelativePosition(const Asura_AVector3 &xRel, const Asura_AVector3 &xImpulse)
    {
        m_xPendingLinearImpulse += xImpulse * GetInvMass();
        m_xPendingAngularImpulse += (xRel ^ xImpulse) * m_xBodyState.m_xWorldInvInertiaTensor;
    }

    void ApplyImpulse(const Asura_AVector3 &);


    // match: 0x01110B20
    // stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
    void ApplyImpulse(const Asura_AVector3 &xImpulse, const bool bIgnoreMass)
    {
        m_xPendingLinearImpulse += bIgnoreMass ? xImpulse : xImpulse * GetInvMass();
    }

    void CalculateVelocityOfRelativePointOnBody(const Asura_AVector3 &, Asura_AVector3 &) const;





    // match: 0x01110BE0
    float GetInvMass() const { return m_pxDesc->GetInvMass(); }
    // match: 0x01111720
    float GetDrag() const { return m_fDrag; }
    void SetDrag(const float fDrag);

    // match: 0x0110EC60
    bool GetIgnoreObjects() const { return m_bIgnoreObjects; }
    void SetIgnoreObjects(const bool);

    // match: 0x011138E0
    bool GetIgnoreEnvironment() const { return m_bIgnoreEnvironment; }
    void SetIgnoreEnvironment(const bool);

    void FindEnvironmentContacts(Asura_Physics_Ragdoll *pxParentRagdoll);
    void FindObjectContacts(Asura_Physics_Ragdoll *const pxParentRagdoll, Asura_Physics_Solver_Data *const pxSolver);
    void FindRagdollContacts(Asura_Physics_Ragdoll *const pxParentRagdoll, Asura_Physics_Solver_Data *const pxSolver);
    Asura_AVector3 GetSupportPoint(const Asura_AVector3 &xAxis) const;
    void GetBoundingBoxInOtherObjectSpace(Asura_Bounding_Box &xBox, const Asura_AVector3 &xPos, const Asura_AMatrix3x3 &xOri) const;

    /* 0x0000 */ Asura_AVector3 m_xPendingLinearImpulse;
    /* 0x0010 */ Asura_AVector3 m_xPendingAngularImpulse;
    /* 0x0020 */ Asura_Physics_BodyState m_xBodyState;
    /* 0x00C0 */ Asura_Physics_ContactCluster_List m_xContactClusterList;
    /* 0x00C4 */ Asura_Physics_EnvironmentCache m_xEnvironmentCache;
    /* 0x00F0 */ Asura_Bounding_Box m_xBroadphaseAABB;
    /* 0x0108 */ float m_fDrag;
    /* 0x010C */ float m_fLastGameTimeScale;
    /* 0x0110 */ float m_fGameTimeScaledDrag;
    /* 0x0114 */ const Asura_Physics_Ragdoll_Desc_CollisionObject *m_pxDesc;
    union {
        struct {
            /* 0x0118:0 */ unsigned int m_bIgnoreObjects : 1;
            /* 0x0118:1 */ unsigned int m_bIgnoreEnvironment : 1;
        };
        /* 0x0118 */ unsigned int m_uAllBitFlags;
    };



























    // match: 0x0110F260
    void ApplyPendingImpulse()
    {
        m_xBodyState.m_xLinearVelocity += m_xPendingLinearImpulse;
        m_xBodyState.m_xAngularVelocity += m_xPendingAngularImpulse;

        m_xPendingLinearImpulse.Zero();
        m_xPendingAngularImpulse.Zero();
    }
private:
    // match: 0x01112B80
    void SetGameTimeScaledDrag(const float fUnscaledDrag, const float fGameTimeScale)
    {

        m_fGameTimeScaledDrag = Asura_Maths::Power(fUnscaledDrag, fGameTimeScale);

        m_fLastGameTimeScale = fGameTimeScale;

    }
};

// pdbx: 0x5E4F, 208 bytes
class Asura_Physics_Ragdoll_Constraint : public Asura_Physics_Constraint_OneBody {
public:
    typedef Asura_Physics_Constraint_OneBody PARENT;
    Asura_Physics_Ragdoll_Constraint(const Asura_AVector3 &xConstraintWorldPosition, const Asura_AMatrix3x3 &xConstraintWorldOrientation, const Asura_Physics_Ragdoll *const pxRagdoll, const unsigned int uCollisionObjectIndex);







    // match: 0x01133470
    unsigned int GetObjectIndex() const { return m_uObjectIndex; }
    void SetObjectIndex(const unsigned int);
private:
    /* 0x00C0 */ unsigned int m_uObjectIndex;
};

// guess: Asura_Physics_RagdollList: out-of-line functions in Asura_Physics_Ragdoll.cpp (4)
// pdbx: 0x1CF62, 8 bytes
class Asura_Physics_RagdollList {
public:
    Asura_Physics_RagdollList(Asura_Physics_Ragdoll *pxRagdoll, Asura_Physics_RagdollList *pxList);
    ~Asura_Physics_RagdollList();
    Asura_Physics_RagdollList *GetNext() const;
    Asura_Physics_Ragdoll *GetRagdoll() const;
private:
    /* 0x0000 */ Asura_Physics_Ragdoll *m_pxRagdoll;
    /* 0x0004 */ Asura_Physics_RagdollList *m_pxNext;
};

// guess: Asura_Physics_Ragdoll_ObjectPolygonFunctor: out-of-line functions in Asura_Physics_Ragdoll.cpp (3)
// pdbx: 0x1CF83, 32 bytes
class Asura_Physics_Ragdoll_ObjectPolygonFunctor {
public:
    Asura_Physics_Ragdoll_ObjectPolygonFunctor(Asura_Physics_Ragdoll_CollisionObject &xCollisionRagdoll, Asura_Physics_MPR_Body &xRagdollBody, Asura_Physics_Ragdoll *pxParentRagdoll, const Asura_CollisionMesh &xCollisionMesh, const Asura_AVector3 &xMeshPos, const Asura_AMatrix3x3 &xMeshOri, Asura_Physics_RigidBodyInstance *pxMeshObject, Asura_Physics_Solver_Data *pxSolver);
private:
    Asura_Physics_Ragdoll_ObjectPolygonFunctor();
    Asura_Physics_Ragdoll_ObjectPolygonFunctor(const Asura_Physics_Ragdoll_ObjectPolygonFunctor &);
public:
    void operator()(const unsigned int uPolyIndex);
    void ProcessTriangle(Asura_Physics_Tri &xTri);
private:
    /* 0x0000 */ Asura_Physics_Ragdoll_CollisionObject &m_xCollisionRagdoll;
    /* 0x0004 */ Asura_Physics_MPR_Body &m_xRagdollBody;
    /* 0x0008 */ Asura_Physics_Ragdoll *m_pxParentRagdoll;
    /* 0x000C */ const Asura_CollisionMesh &m_xCollisionMesh;
    /* 0x0010 */ const Asura_AVector3 &m_xMeshPos;
    /* 0x0014 */ const Asura_AMatrix3x3 &m_xMeshOri;
    /* 0x0018 */ Asura_Physics_RigidBodyInstance *m_pxMeshObject;
    /* 0x001C */ Asura_Physics_Solver_Data *m_pxSolver;
    Asura_Physics_Ragdoll_ObjectPolygonFunctor &operator=(const Asura_Physics_Ragdoll_ObjectPolygonFunctor &);
};
