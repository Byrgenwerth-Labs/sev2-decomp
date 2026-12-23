#pragma once
#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Physics/Asura_Physics_Object.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Inventory/Items/Sniper2_InventoryItem_Trap.h"
template <int N> struct ASURA_STATIC_ASSERTION_FAILURE;
class Asura_AVector3;
class Asura_Collision_Object;
class Asura_Matrix_3x3;
class Asura_OBB;
class Asura_PosAndOriInterpolator;
class Asura_Quat;
class Asura_Vector_3;
// vtable: 0x01A08B38
class Sniper2_Actor_PhysicsObjectHandler {
public:
    enum ExternalControlRequester {
        ECREQ_GAMESCENE = 0,
        ECREQ_MOVE = 1,
        ECREQ_MESSAGE = 2,
        NUM_ECREQ = 3,
    };
    enum TYPE {
        TYPE_FREE_AI = 0,
        TYPE_PLAYER = 1,
        TYPE_REMOTE_CLIENT = 2,
        TYPE_COUNT = 3,
    };
    enum GROUNDTYPE {
        GT_OFF_GROUND = 0,
        GT_ON_FLOOR = 1,
        GT_ON_STAIRS = 2,
        GT_COUNT = 3,
    };
    static ASURA_STATIC_ASSERTION_FAILURE<1> ASURA_STATIC_ASSERT_FAILED_10;
    Sniper2_Actor_PhysicsObjectHandler(const unsigned int uOwnerGuid, Sniper2_Actor_PhysicsObjectHandler::TYPE eType, const Asura_Collision_Object &xCollisionObject, Asura_Physics_Object::COLLISION_PROXY eCollisionProxy, const unsigned short usFlagsToIgnore);
private:
    Sniper2_Actor_PhysicsObjectHandler();
    Sniper2_Actor_PhysicsObjectHandler(const Sniper2_Actor_PhysicsObjectHandler &);
public:
    virtual ~Sniper2_Actor_PhysicsObjectHandler(); // vtable +0x00
    void UpdateFromInterpolator(const Asura_PosAndOriInterpolator &xInterpolator);
    void UpdateInterpolator(Asura_PosAndOriInterpolator &xInterpolator, bool bTeleport) const;
    bool AdjustVelocityToFloor(const float fTimeStep, const Asura_AVector3 &xInputVelocity, Asura_AVector3 &xOutputVelocity);
    void EnableExternalControlPhysics(Sniper2_Actor_PhysicsObjectHandler::ExternalControlRequester eRequester);
    void DisableExternalControlPhysics(Sniper2_Actor_PhysicsObjectHandler::ExternalControlRequester eRequester, bool bForceStationary);
    void CalculateMovementUsingAngAndLinVelocity(const float fTimeStep, const Asura_AVector3 &xCurrentAngVelocityAxis, const float fCurrentAngVelocityAngle, const Asura_AVector3 &xCurrentLinVelocity, bool bFeelsGravity, bool bIsAI);
    void CalculateMovementUsingOrientationAndLinVelocity(const float fTimeStep, const Asura_Quat &xCurrentOrientation, const Asura_AVector3 &xCurrentLinVelocity, bool bFeelsGravity);
    void CalculateMovementUsingOrientationAndPosition(const float fTimeStep, const Asura_Quat &xCurrentOrientation, const Asura_AVector3 &xCurrentPosition, bool bFeelsGravity);
    // match: 0x01547DC0
    Asura_Physics_Object *GetPhysicsObject() { return m_pxPhysicsObject; }
    // match: 0x016FC4F0
    const Asura_Physics_Object *GetPhysicsObject() const { return m_pxPhysicsObject; }
    // match: 0x014DA8B0
    bool IsReorienting() const { return m_fReorientingTimer > 0.0f; }
    // match: 0x0157A460
    unsigned int GetExtCtrlRequests() const { return m_ucExternalControlRequests; }
    // match: 0x0170FEE0
    const Asura_Quat &GetOrientationPassedIntoPhysics() const { return m_xOrientationPassedIntoPhysics; }
    void SetExtCtrlRequests(const unsigned int uRequests);
    // match: 0x01559310
    void SetOrientationPassedIntoPhysics(const Asura_Matrix_3x3 &xOri) { m_xOrientationPassedIntoPhysics.FromMatrix(xOri); }
    void SetSettingsForStance(Sniper2_ActorStance eStance);
    void Initialise(Asura_Physics_Object *pxPhysicsObject);
    void ChangeCollisionObject(const Asura_Collision_Object &xCollisionObject, Asura_Physics_Object::COLLISION_PROXY eCollisionProxy);
    void Reset(Sniper2_Actor_PhysicsObjectHandler::TYPE eType, const Asura_Collision_Object &xCollisionObject, Asura_Physics_Object::COLLISION_PROXY eCollisionProxy, const unsigned short usFlagsToIgnore);
    void ResetUsingWorldSpaceOrientation(const Asura_Quat &xOrientation);
    // match: 0x0155AE00
    void ResetUsingWorldSpaceOrientation(const Asura_Matrix_3x3 &xOrientation) { Asura_Quat xQuat(xOrientation); ResetUsingWorldSpaceOrientation(xQuat); }
    Sniper2_Actor_PhysicsObjectHandler::GROUNDTYPE PerformOnGroundCheck() const;
    unsigned short GetFlagsToIgnore() const;
    static Asura_Physics_Object::COLLISION_PROXY GetActorCollisionProxy(unsigned short usActorClassification, bool bIsPlayer);
    bool CanMoveWithoutIntersectingLocalPlayer(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, bool bApplyImpulseToLocalPlayer) const;
    bool DoesIntersectCylinderCylinder(const Asura_OBB &xOBB0, const Asura_OBB &xOBB1, Asura_AVector3 &xDirection, float &fDistance, float &fMinDistance) const;
    bool DoesIntersectOBBOBB(const Asura_OBB &xOBB0, const Asura_OBB &xOBB1, Asura_AVector3 &xDirection, float &fDistance, float &fMinDistance) const;
private:
    /* 0x0004 */ Asura_Physics_Object *m_pxPhysicsObject;
    /* 0x0008 */ ASURA_PHYSICS_OBJECT_TYPE m_eDefaultPhysicsObjectType;
    /* 0x000C */ Asura_Quat m_xOrientationPassedIntoPhysics;
    /* 0x001C */ unsigned int m_uOwnerGuid;
    /* 0x0020 */ unsigned short m_usFlagsToIgnore;
    /* 0x0024 */ mutable unsigned int m_uLastNumPhysicsUpdates;
    /* 0x0028 */ float m_fReorientingTimer;
    /* 0x002C */ unsigned char m_ucExternalControlRequests;
    /* 0x002D */ unsigned char m_ucSurfaceNormalRequests;
    Sniper2_Actor_PhysicsObjectHandler &operator=(const Sniper2_Actor_PhysicsObjectHandler &);
};
