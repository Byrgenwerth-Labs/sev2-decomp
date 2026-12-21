#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"
#include "Actor/Sniper2_Actor_InputHandler.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "Animation/IK/Asura_Animation_IK_Solver.h"
#include "Animation/Sniper2_Animation_BodyRig.h"
#include "Core/Asura_Maths.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Actor_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Sniper2_MoveData_Animation.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ClientEntity_Turret.h"
#include "Inventory/Sniper2_Inventory_Item.h"
#include "Physics/Asura_Physics_MovementQuery.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Animation/Sniper2_AnimationEvent_System.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Actor/Sniper2_Turret_AnimationHandler.h"
#include "Actor/Sniper2_Actor_HUDPromptHandler.h"
// data: 0x01A34FD4
static float dbg_fMaxIdleSpeed = 1.25f;
// data: 0x01A34FD8
static float dbg_fMaxSlowSpeed = 2.0f;
// data: 0x01A34FDC
static float dbg_fMaxMediumSpeed = 6.0f;
// data: 0x01A34FE0
static float dbg_fSmallMovement = 0.01f;
// data: 0x01A34FE4
static float dbg_fMovementInputToExitEarlySquared = 0.81f;
// data: 0x01A34FE8
static float dbg_fGrabbedUnmakeRagdollTween_Default = 0.5f;
// data: 0x01A34FEC
static float dbg_fGrabbedUnmakeRagdollTween_MaxDurationProportion = 0.75f;
// data: 0x01A34FF0
static float dbg_fDropBodyTweenInTime = 0.1f;
// data: 0x01A34FF4
static float dbg_fDropBodyTweenOutTime = 0.2f;
// data: 0x01A34FF8
static float dbg_fDroppedTweenInTime = 0.1f;
// data: 0x01A34FFC
static float dbg_fDroppedFromRagdollTweenInTime = 0.2f;
// data: 0x01A35000
static float dbg_fDroppedTweenOutTime = 0.2f;
// data: 0x01A35004
static float dbg_fSafeChangeTimer = 0.375f;
// data: 0x01A35008
static float dbg_fTransitionAnimationMovementInputOverrideMinCosAngleDifference = 0.707f;

















// match: 0x0159C550
Sniper2_Move::Sniper2_Move(Asura_Movement_System &xParentSystem, const unsigned int uMoveHash)
    : Asura_Move(xParentSystem, uMoveHash), m_pxSniper2AnimationData(NULL), m_eAimUsageForMove(Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET), m_xTargetAimDirection(Asura_Maths::ZeroVector3), m_fAimDirectionLimitAngle(Asura_Maths::Deg180 / 3.0f), m_eMoveType(Sniper2_Actor_MoveTestsHandler::SNIPER2_NONE), m_eCoverState(SNIPER2_COVER_NONE), m_eDefaultForcedMovementSpeed(SNIPER2_MOVESPEED_BEGIN), m_uSniperMoveFlags(0u)
{
    m_bHoldAnimsAllowed = true; m_bEnsureAnimationFinishesCalled = false;
    m_pxSniper2OrientationInterpolation = NULL;
    m_pxSniper2PositionInterpolation = NULL;
}
// match: 0x0159C6E0
Sniper2_Move::~Sniper2_Move()
{
    delete m_pxSniper2AnimationData;
    delete m_pxSniper2PositionInterpolation;
    delete m_pxSniper2OrientationInterpolation;
}




// match: 0x0159C870
bool Sniper2_Move::GetForcedMovementInput(Asura_Vector_3 &xDirection, Sniper2_MovementSpeed &eSpeed) const
{
    Asura_Vector_3 xVel;
    m_xParentSystem.GetCurrentMoveVelocity(xVel);
    xVel.y = 0.0f;
    if (9.99999975e-05f > xVel.MagnitudeSquared()) {
        xDirection.Zero();
        eSpeed = SNIPER2_MOVESPEED_BEGIN;
    } else {
        xDirection = xVel;
        xDirection.Normalise();
        eSpeed = m_eDefaultForcedMovementSpeed;
    }
    return true;
}








// match: 0x0159CA20
const Sniper2_Actor_AnimStateData *Sniper2_Move::GetCurrentAnimStateOverride() const
{
    if (m_pxSniper2AnimationData != NULL) {
        return m_pxSniper2AnimationData->GetCurrentAnimStateOverride();
    } else {
        return NULL;
    }
}




// match: 0x0159CA90
void Sniper2_Move::HandleAnimFlags(unsigned int uAllAnimsFlags)
{

    const unsigned int uFootstepFlags = GetAnimFlagsForLastFrame() & 15;
    Sniper2_AnimationEvent_System::TriggerEventsFromFlags(&GetSniper2ParentSystem().GetActorOwner(), uFootstepFlags);
}
// match: 0x0159CB10
bool Sniper2_Move::ShouldStart() const
{
    return true;

}
// match: 0x0159CB50
bool Sniper2_Move::Start(const Asura_Msg_Move *pxStartMsg)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    if (!Asura_Move::Start(pxStartMsg)) {
        return false;
    }
    if (m_pxSniper2AnimationData != NULL) {
        if (m_pxSniper2AnimationData->HasValidAnimation()) {
            InitialiseAnimation(*m_pxSniper2AnimationData, NULL);
        }
    }
    if (m_pxSniper2PositionInterpolation != NULL) {
        m_pxSniper2PositionInterpolation->SetInitial(xActor.GetCurrentPosition());
        InitialisePositionInterpolation(*m_pxSniper2PositionInterpolation);
    }
    if (m_pxSniper2OrientationInterpolation != NULL) {
        m_pxSniper2OrientationInterpolation->SetInitial(xActor.GetCurrentOrientation());
        m_pxSniper2OrientationInterpolation->SetSingularityHintAxis(Asura_AVector3(0.0f, -1.0f, 0.0f));
        InitialiseOrientationInterpolation(*m_pxSniper2OrientationInterpolation);
    }
    if (GetPositionUsage() == Asura_Move::POSITION_SET_DIRECTLY) {
        ActivateExternalControlPhysics();
    }
    if (!xActor.IsAIActor()) {
        xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, m_eAimUsageForMove);
        xActor.SetTargetAimDirection(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Asura_AVector3(m_xTargetAimDirection));
        xActor.SetAimDirectionLimitAngle(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_ALL, m_fAimDirectionLimitAngle);
    }
    m_bCanFinishEarly = false;
    m_bFinishEarly = false;
    m_bRequestFinishEarly = false;
    return true;
}


















// match: 0x0159D090
bool Sniper2_Move::StartAnimation()
{
    if (Asura_Move::StartAnimation()) {
        Asura_AVector3 xVelocity;
        if (m_pxSniper2AnimationData != NULL && m_pxSniper2AnimationData->CalculateVelocity(m_pxSniper2AnimationData->GetParametricEndTime(), xVelocity)) {
            xVelocity.SetY(0.0f);
            const float fSpeedSquared = xVelocity.MagnitudeSquared();
            if (dbg_fMaxIdleSpeed * dbg_fMaxIdleSpeed > fSpeedSquared) {
                m_eDefaultForcedMovementSpeed = SNIPER2_MOVESPEED_BEGIN;
            } else {
                if (dbg_fMaxSlowSpeed * dbg_fMaxSlowSpeed > fSpeedSquared) {
                    m_eDefaultForcedMovementSpeed = SNIPER2_MOVESPEED_SLOW;
                } else {
                    if (dbg_fMaxMediumSpeed * dbg_fMaxMediumSpeed > fSpeedSquared) {
                        m_eDefaultForcedMovementSpeed = SNIPER2_MOVESPEED_MEDIUM;
                    } else {
                        m_eDefaultForcedMovementSpeed = SNIPER2_MOVESPEED_FAST;
                    }
                }
            }
        }
        return true;
    }
    return false;
}






// match: 0x0159D390
bool Sniper2_Move::UpdateAnimation(const float fTimeStep)
{
    bool bOK = Asura_Move::UpdateAnimation(fTimeStep);


    if (m_pxSniper2AnimationData != NULL) {

        Asura_MoveData::State eCurrentState = m_pxSniper2AnimationData->GetState();

        switch (eCurrentState) {
        case Asura_MoveData::STARTING:
        case Asura_MoveData::UPDATING: {


            if (m_pxSniper2AnimationData->AlwaysReCalculateFinalMovementOffset()) {

                Asura_AVector3 xLSMOPosition;
                Asura_Quat xLSMOOrientation;



                Asura_AVector3 *pxLSMOPosition = (GetPositionInterpolationData() && GetPositionInterpolationData()->GetMovementOffsetOperation()) ? &xLSMOPosition : NULL;


                Asura_Quat *pxLSMOOrientation = (GetOrientationInterpolationData() && GetOrientationInterpolationData()->GetMovementOffsetOperation()) ? &xLSMOOrientation : NULL;


                if (pxLSMOOrientation != NULL || pxLSMOPosition != NULL) {

                    if (m_pxSniper2AnimationData->CalculateMovementOffset(1.0f, pxLSMOPosition, pxLSMOOrientation)) {

                        if (pxLSMOOrientation != NULL) {

                            SetParentSystemLSMOFinalOrientation(xLSMOOrientation);
                        }

                        if (pxLSMOPosition != NULL) {

                            SetParentSystemLSMOFinalPosition(xLSMOPosition);
                        }
                    }
                }
            }
        } break;
        default: {
            break;
        }
        }
    }




    return bOK;
}

// match: 0x0159D6B0
void Sniper2_Move::Reset()
{
    Asura_Move::Reset();
    delete m_pxSniper2PositionInterpolation;
    delete m_pxSniper2OrientationInterpolation;
    m_pxSniper2PositionInterpolation = NULL;
    m_pxSniper2OrientationInterpolation = NULL;


    m_bEnsureAnimationFinishesCalled = false;

}
// match: 0x0159D7F0
void Sniper2_Move::ActivateExternalControlPhysics()
{
    Sniper2_Actor_PhysicsObjectHandler *pxPhysicsHandler = NULL;
    Sniper2_ClientEntity_Actor &xClient = GetSniper2ParentSystem().GetActorOwner();
    Sniper2_ServerEntity_Actor *pxServer = Sniper2_ServerEntity_Actor::FindEntity(GetParentSystem().GetOwnerGuid());
    const bool bAIControl = pxServer ? pxServer->GetBrain() != NULL : false;
    if (bAIControl) {
        pxPhysicsHandler = pxServer->GetPhysicsObjectHandler();
    } else {
        pxPhysicsHandler = xClient.GetPhysicsObjectHandler();
    }
    if (pxPhysicsHandler != NULL) {
        pxPhysicsHandler->EnableExternalControlPhysics(Sniper2_Actor_PhysicsObjectHandler::ECREQ_MOVE);
    }
}









// match: 0x0159D940
void Sniper2_Move::DeactivateExternalControlPhysics()
{
    Sniper2_Actor_PhysicsObjectHandler *pxPhysicsHandler = NULL;
    Sniper2_ClientEntity_Actor &xClient = GetSniper2ParentSystem().GetActorOwner();
    Sniper2_ServerEntity_Actor *pxServer = Sniper2_ServerEntity_Actor::FindEntity(GetParentSystem().GetOwnerGuid());
    const bool bAIControl = pxServer ? pxServer->GetBrain() != NULL : false;
    if (bAIControl) {
        pxPhysicsHandler = pxServer->GetPhysicsObjectHandler();
    } else {
        pxPhysicsHandler = xClient.GetPhysicsObjectHandler();
    }
    if (pxPhysicsHandler != NULL) {
        pxPhysicsHandler->DisableExternalControlPhysics(Sniper2_Actor_PhysicsObjectHandler::ECREQ_MOVE, m_bForceStationaryEnd);
    }
}













// match: 0x0159DA60
bool Sniper2_Move::IsThereUnexpectedCollisions(int &xHandle)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    if (xActor.IsLocalPlayer() && xActor.GetPhysicsObject() && xActor.GetPhysicsObject()->GetCollisionObject()) {

        Asura_AMatrix3x3 xOriA(xActor.GetCurrentOrientation());
        Asura_OBB xOBB(xActor.GetPhysicsObject()->GetCollisionObject()->GetBoundingBox(), xOriA);
        Asura_AVector3 xStart(xActor.GetCurrentPosition());
        Asura_AVector3 xDisplacement = xOriA.GetColumn2() * dbg_fSmallMovement;
        Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERESTACK, 4, true, false, false, false, true, false, 0xFFFFFFFFu, 0xFFFFFFFFu);
        xMoveQuery.SetHandleToIgnore(xActor.GetPhysicsObjectHandle());
        xMoveQuery.SetCollideWithEnvironment(false);
        xMoveQuery.SetAllowCollisionsWithRenderMesh(false);
        xMoveQuery.SetCollideWithStaticObjects(false);
        xMoveQuery.SetCollideWithDynamicObjects(true);
        xMoveQuery.SetCollideWithActorObjects(true);
        xMoveQuery.SetCollideWithExternalControlObjects(true);
        xMoveQuery.SetFlagsToIgnore(xActor.GetFlagsToIgnore());

        Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);

        xHandle = xMoveResults.GetLastCollidedObjectHandle();
        return xHandle != -1;
    }

    return false;
}
// match: 0x0159DE60
bool Sniper2_Move::SetAnimHashIDFromMovesBlueprint(unsigned int uAnimBPParam)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    {

        Asura_Blueprint *pxBlue = Asura_Blueprint_System::GetBlueprintByHashID(0x29B7D08B, xActor.GetMovesBPHashID());
        if (pxBlue == NULL && xActor.IsDead()) {


            pxBlue = Asura_Blueprint_System::GetBlueprintByHashID(0x29B7D08B, 0x3FC08A29);
        }

        if (pxBlue != NULL) {

            unsigned int uAnimHashID = pxBlue->GetParameterAsHash(uAnimBPParam, 0u);
            if (uAnimHashID != 0u) {

                SetAnimHash(uAnimHashID);
                return true;

            } else {

                char szState[64];
                if (xActor.GetAnimationHandler()) {

                    xActor.GetAnimationHandler()->GetCurrentStateDescription(szState);

                } else {

                    Asura_StringUtil::Copy(szState, "Unknown", 64u);
                }




                ASURA_ASSERTF(false, "Move Anim not set in blueprint!\n Blueprint: %08X, State: %s", pxBlue->GetHashID(), szState);

                return false;
            }

        } else {

            ASURA_ASSERT(false, "Unable to get Moves blueprint, move will not start");
            return false;
        }
    }




}
// match: 0x0159E120
bool Sniper2_Move::SetMoveParamsFromBlueprint(const Sniper2_Msg_MoveStart *pxMsg)
{
    Asura_Blueprint *pxBlue = pxMsg ? Asura_Blueprint_System::GetBlueprintByHashID(0x43563E73, pxMsg->GetMoveBPHashID()) : NULL;
    if (pxBlue != NULL) {

        SetParametricTimes(0.0f, 1.0f);

        float fDistanceFromObject = pxBlue->GetParameterAsFloat(0x175B182A, 0.0f);
        float fLeftOffsetFromObject = pxBlue->GetParameterAsFloat(0xE0AE400F, 0.0f);
        float fForwardMovement = pxBlue->GetParameterAsFloat(0xE33B7BC6, 0.0f);
        float fHeightChange = pxBlue->GetParameterAsFloat(0xE7C735C8, 0.0f);
        float fDuration = pxBlue->GetParameterAsFloat(0x1FDF5DCF, 1.0f);
        Asura_Quat xRotate(Asura_Euler_3(0.0f, Asura_Maths::Deg90, 0.0f));
        Asura_Vector_3 xLeftDir = xRotate.RotateVector(pxMsg->GetBaseDirection());
        Asura_Vector_3 xFinalPosition = pxMsg->GetPosition() - pxMsg->GetBaseDirection() * (fForwardMovement - fDistanceFromObject);
        xFinalPosition += xLeftDir * fLeftOffsetFromObject;
        xFinalPosition.y -= fHeightChange;

        m_pxSniper2PositionInterpolation = new Asura_MoveData_PositionInterpolation;
        m_pxSniper2PositionInterpolation->SetDuration(GetAnimationDuration() * fDuration);

        m_pxSniper2PositionInterpolation->SetFinal(xFinalPosition);
        m_pxSniper2PositionInterpolation->SetMovementOffsetOperation(Asura_MoveData_PositionInterpolation::SUBTRACT_MOVEMENT_OFFSET);

        Asura_Matrix_3x3 xOri;
        Asura_Vector_3 xFacing = -pxMsg->GetBaseDirection();
        Asura_Maths::OrientationFromDirection(xOri, xFacing);

        m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
        m_pxSniper2OrientationInterpolation->SetDuration(GetAnimationDuration() * fDuration);
        m_pxSniper2OrientationInterpolation->SetFinal(xOri);

        return true;

    } else {

        ASURA_ASSERT(false, "Unable to get Moves param blueprint, move will not start");
        return false;
    }
}
// match: 0x0159E8A0
void Sniper2_Move::TeleportWeaponToStorageMarkerPoint()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.TeleportWeaponToStorageMarkerPoint(false);
}
// match: 0x0159E920
void Sniper2_Move::DrawWeaponFromMarkerPoint()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.DrawWeaponFromMarkerPoint(false);
}
// match: 0x0159E9A0
void Sniper2_Move::InterruptReloadIfReloading()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();


    if (xActor.GetCurrentWeapon() && xActor.GetCurrentWeapon()->IsUsing(false) && xActor.GetCurrentWeapon()->GetCurrentUsageType() == 1u) {

        xActor.GetCurrentWeapon()->RequestEndUsage(true, 0u);
    }
}
// match: 0x0159EB10
Asura_Move *Sniper2_Move::Update()
{
    StartAnimation();

    if (m_bSupportCanTweenFlag) {

        const unsigned int uAnimFlags = GetAnimFlagsForLastFrame();
        if (uAnimFlags & 0x8000) {

            m_bCanFinishEarly = true;
        }
    }

    return Asura_Move::Update();
}


// match: 0x0159EBC0
void Sniper2_Move::UpdateStates(const float fTimeStep)
{
    if (m_bSupportCanTweenFlag && (m_bCanFinishEarly || m_bRequestFinishEarly)) {

        const Sniper2_ClientEntity_Actor &xOwner = GetSniper2ParentSystem().GetActorOwner();
        if (m_bRequestFinishEarly || ShouldEndMoveEarly(xOwner)) {

            m_bFinishEarly = true;
        }
    }

    Asura_Move::UpdateStates(fTimeStep);
}
// match: 0x0159ECB0
bool Sniper2_Move::HasFinished() const
{
    if (m_bSupportCanTweenFlag) {
        return m_bFinishEarly || Asura_Move::HasFinished();
    } else {
        return Asura_Move::HasFinished();
    }
}



// match: 0x0159ED60
void Sniper2_Move::Finish()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_NOT_USED);

    if (m_pxSniper2AnimationData != NULL && m_pxSniper2AnimationData->GetPlayInMovementGroup()) {


        xActor.ChangeWeaponLoweredTimer();
    }

    if (m_bEnsureUpToDateFinish) {

        if (xActor.GetPhysicsObjectHandler()) {

            Asura_Quat xUpToDateOri;
            GetSniper2ParentSystem().GetCurrentMoveOrientation(xUpToDateOri);
            Asura_AVector3 xUpToDatePos;
            GetSniper2ParentSystem().GetCurrentMovePosition(xUpToDatePos);
            xActor.GetPhysicsObjectHandler()->CalculateMovementUsingOrientationAndPosition(0.0f, xUpToDateOri, xUpToDatePos, !IsGravityIgnored());
        }
    }



    if ((!GetNextMove() || GetPositionUsage() == Asura_Move::POSITION_SET_DIRECTLY) && !xActor.IsDead()) {

        DeactivateExternalControlPhysics();
    }


    if (!xActor.IsDead() && m_pxSniper2AnimationData != NULL && m_pxSniper2AnimationData->GetLeaveAnimAtEnd() && 0.0f >= m_pxSniper2AnimationData->GetTweenOutDuration() && !GetNextMove() && !IsOrphanedAnimHandledExternally()) {

        ASURA_ASSERTF(m_bEnsureAnimationFinishesCalled, "Finishing a move ( hash: 0x%08X, name: \"%s\" ) which leaves its anim at end and does not tween it out, but there's no next move set\n, this could end up leaving an anim hanging around with no handle to it's controller!!", GetHash(), GetName());
    }

    if (m_bSupportCanTweenFlag && m_bFinishEarly) {

        TweenOutAnimation();
    }

    Asura_Move::Finish();
}
// match: 0x0159F1A0
void Sniper2_Move::Abort()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_NOT_USED);

    xActor.ChangeWeaponLoweredTimer();



    if (GetPositionUsage() == Asura_Move::POSITION_SET_DIRECTLY && !xActor.IsDead()) {

        DeactivateExternalControlPhysics();
    }

    if (m_bSupportCanTweenFlag && !xActor.IsDead() && !xActor.IsDestroyed()) {

        TweenOutAnimation();
    }


    if (m_pxSniper2AnimationData != NULL

        && m_pxSniper2AnimationData->GetLeaveAnimAtEnd() && 0.0f >= m_pxSniper2AnimationData->GetTweenOutDuration()) {

        EnsureAnimationFinishes(true);
    }


    Asura_Move::Abort();
}
// match: 0x0159F300
void Sniper2_Move::TweenOutAnimation()
{
    if (m_pxSniper2AnimationData == NULL) {
        return;
    }
    Asura_AnimationController_Animation *pxAnim = m_pxSniper2AnimationData->GetAnimationController();
    if (pxAnim == NULL) {
        return;
    }
    const float fParametricTime = pxAnim->GetParametricTimer();
    const float fAnimDuration = pxAnim->GetDuration();
    const float fActualTime = fParametricTime * fAnimDuration;
    const float fTweenOutDuration = m_pxSniper2AnimationData->GetUseAnimatedTween() ? m_pxSniper2AnimationData->GetTweenOutDuration() : 0.0f;
    if (fAnimDuration - fTweenOutDuration > fActualTime || m_bLoopAtEnd) {
        float fTargetParametric = fParametricTime;
        if (fTweenOutDuration != 0.0f) {
            fTargetParametric = (fActualTime + fTweenOutDuration) / fAnimDuration;
        }
        pxAnim->SetParametricTargetTime(fTargetParametric);
    }
}





// match: 0x0159F4D0
void Sniper2_Move::EnsureAnimationFinishes(bool bStartTweenImmediately)
{


    if (m_pxSniper2AnimationData != NULL) {


        const float fTweenOutDuration = m_pxSniper2AnimationData->GetTweenOutDuration();

        if (0.0f >= fTweenOutDuration && m_pxSniper2AnimationData->GetLeaveAnimAtEnd()) {

            const float fTweenInDuration = m_pxSniper2AnimationData->GetTweenInDuration();
            const bool bAnimatedTween = m_pxSniper2AnimationData->GetUseAnimatedTween();


            m_pxSniper2AnimationData->SetTweenData(fTweenInDuration, 0.2f, true);
            m_pxSniper2AnimationData->UpdateTweenData();
            if (bStartTweenImmediately) {

                TweenOutAnimation();
            }
            m_pxSniper2AnimationData->SetTweenData(fTweenInDuration, fTweenOutDuration, bAnimatedTween);
        }
    }


    m_bEnsureAnimationFinishesCalled = true;

}

// match: 0x0159F6E0
void Sniper2_Move::SetAnimHash(const unsigned int uHash)
{
    if (m_pxSniper2AnimationData != NULL) {

        m_pxSniper2AnimationData->SetAnimHash(uHash);

    } else {

        m_pxSniper2AnimationData = new Sniper2_MoveData_Animation(GetSniper2ParentSystem().GetActorOwner(), uHash, 0u, 32768u, 0u);
    }
}
// match: 0x0159F7F0
void Sniper2_Move::SetAnimFlags(const unsigned int uFlagsToSet)
{
    if (m_pxSniper2AnimationData == NULL) {

        m_pxSniper2AnimationData = new Sniper2_MoveData_Animation(GetSniper2ParentSystem().GetActorOwner(), 0u, 0u, 32768u, 0u);

    }
    m_pxSniper2AnimationData->SetAnimFlags(uFlagsToSet);
}
// match: 0x0159F930
void Sniper2_Move::SetAnimPriority(const unsigned int uPriority)
{
    if (m_pxSniper2AnimationData == NULL) {

        m_pxSniper2AnimationData = new Sniper2_MoveData_Animation(GetSniper2ParentSystem().GetActorOwner(), 0u, 0u, 32768u, 0u);

    }
    m_pxSniper2AnimationData->SetAnimPriority(uPriority);
}
// match: 0x0159FA70
void Sniper2_Move::SetGroupControllerHash(const unsigned int uHash)
{
    if (m_pxSniper2AnimationData == NULL) {

        m_pxSniper2AnimationData = new Sniper2_MoveData_Animation(GetSniper2ParentSystem().GetActorOwner(), 0u, 0u, 32768u, 0u);

    }
    m_pxSniper2AnimationData->SetControllerGroupHash(uHash);
}
// match: 0x0159FBB0
void Sniper2_Move::SetBodyGroupControllerHash()
{
}
// match: 0x0159FBF0
void Sniper2_Move::SetLeaveAnimAtEnd(const bool bValue)
{
    if (m_pxSniper2AnimationData == NULL) {

        m_pxSniper2AnimationData = new Sniper2_MoveData_Animation(GetSniper2ParentSystem().GetActorOwner(), 0u, 0u, 32768u, 0u);

    }
    m_pxSniper2AnimationData->SetLeaveAnimAtEnd(bValue);
}
// match: 0x0159FCE0
void Sniper2_Move::SetWaitForCompletion(const bool bValue)
{
    if (m_pxSniper2AnimationData == NULL) {

        m_pxSniper2AnimationData = new Sniper2_MoveData_Animation(GetSniper2ParentSystem().GetActorOwner(), 0u, 0u, 32768u, 0u);

    }
    m_pxSniper2AnimationData->SetWaitForCompletion(bValue);
}
// match: 0x0159FE30
void Sniper2_Move::SetDontCalculateVelocity(const bool bValue)
{
    if (m_pxSniper2AnimationData == NULL) {

        m_pxSniper2AnimationData = new Sniper2_MoveData_Animation(GetSniper2ParentSystem().GetActorOwner(), 0u, 0u, 32768u, 0u);

    }
    m_pxSniper2AnimationData->SetDontCalculateVelocity(bValue);
}
// match: 0x0159FF80
void Sniper2_Move::SetDontCalculateAngularVelocity(const bool bValue)
{
    if (m_pxSniper2AnimationData == NULL) {

        m_pxSniper2AnimationData = new Sniper2_MoveData_Animation(GetSniper2ParentSystem().GetActorOwner(), 0u, 0u, 32768u, 0u);

    }
    m_pxSniper2AnimationData->SetDontCalculateAngularVelocity(bValue);
}
// match: 0x015A00D0
void Sniper2_Move::SetTweenData(const float fTweenInDuration, const float fTweenOutDuration, const bool bAnimatedTween)
{
    if (m_pxSniper2AnimationData == NULL) {

        m_pxSniper2AnimationData = new Sniper2_MoveData_Animation(GetSniper2ParentSystem().GetActorOwner(), 0u, 0u, 32768u, 0u);

    }
    m_pxSniper2AnimationData->SetTweenData(fTweenInDuration, fTweenOutDuration, bAnimatedTween);
}
// match: 0x015A01D0
void Sniper2_Move::SetParametricTimes(const float fStartTime, const float fEndTime)
{
    if (m_pxSniper2AnimationData == NULL) {

        m_pxSniper2AnimationData = new Sniper2_MoveData_Animation(GetSniper2ParentSystem().GetActorOwner(), 0u, 0u, 32768u, 0u);

    }
    m_pxSniper2AnimationData->SetParametricTimes(fStartTime, fEndTime);
}
// match: 0x015A0330
void Sniper2_Move::SetPlayInMovementGroup(const bool bValue)
{
    if (m_pxSniper2AnimationData == NULL) {

        m_pxSniper2AnimationData = new Sniper2_MoveData_Animation(GetSniper2ParentSystem().GetActorOwner(), 0u, 0u, 32768u, 0u);

    }
    m_pxSniper2AnimationData->SetPlayInMovementGroup(bValue);
}
// match: 0x015A0470
void Sniper2_Move::ClearAnimFlags(const unsigned int uFlagsToClear)
{
    if (m_pxSniper2AnimationData == NULL) {

        m_pxSniper2AnimationData = new Sniper2_MoveData_Animation(GetSniper2ParentSystem().GetActorOwner(), 0u, 0u, 32768u, 0u);

    }
    m_pxSniper2AnimationData->ClearAnimFlags(uFlagsToClear);
}
// match: 0x015A05B0
bool Sniper2_Move::ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const
{
    const Sniper2_Actor_InputHandler *pxInputHandler = xOwner.GetInputHandler();
    return pxInputHandler != NULL && pxInputHandler->GetMovementInput().MagnitudeSquared() >= dbg_fMovementInputToExitEarlySquared;
}






// match: 0x015A06A0
Sniper2_Generic_Move::Sniper2_Generic_Move(Asura_Movement_System &xParentSystem, const unsigned int uHash)
    : Sniper2_Move(xParentSystem, uHash), m_fTweenInDuration(0.2f), m_fTweenOutDuration(0.2f), m_bAnimatedTween(true), m_bWeaponUnholstered(false)
{
}
// match: 0x015A08C0
bool Sniper2_Generic_Move::Start(const Asura_Msg_Move *pxStartMsg, bool bIgnoreCover)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    const Sniper2_Msg_MoveStart *pxMsg = static_cast<const Sniper2_Msg_MoveStart *>(pxStartMsg);

    if (pxMsg == NULL) {

        return false;
    }

    if (!SetAnimHashIDFromMovesBlueprint(pxMsg->GetAnimParamHashID())) {

        return false;
    }

    if (pxMsg->GetMoveBPHashID()) {

        if (!SetMoveParamsFromBlueprint(pxMsg)) {

            return false;
        }
    }

    if (pxMsg->GetTeleportWeaponOnStart()) {

        TeleportWeaponToStorageMarkerPoint();

    } else {

        InterruptReloadIfReloading();
    }

    SetTweenData(m_fTweenInDuration, m_fTweenOutDuration, m_bAnimatedTween);

    if (xActor.IsInCover(false) && !bIgnoreCover) {

        m_eCoverState = SNIPER2_COVER_BEGIN_EXIT;
    }

    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();
    if (pxAnimHandler != NULL) {

        pxAnimHandler->StopAllFlinches(false);
        pxAnimHandler->DisableIKSolver();
    }

    m_bWeaponUnholstered = false;

    return Sniper2_Move::Start(pxStartMsg);
}
// match: 0x015A0B10
Asura_Move *Sniper2_Generic_Move::Update()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    if (xActor.IsBeginningExitCover() && GetParametricTimer() >= 0.5f) {

        m_eCoverState = SNIPER2_COVER_END_EXIT;
    }

    if (!m_bWeaponUnholstered && m_pxSniper2AnimationData != NULL && m_pxSniper2AnimationData->GetAnimationController()) {

        const unsigned int uFlags = m_pxSniper2AnimationData->GetAnimationController()->GetFlagsForLastFrame();
        if (uFlags & 0x100) {

            if (xActor.GetCurrentWeapon() && xActor.GetCurrentWeapon()->IsWeaponHolstered()) {

                DrawWeaponFromMarkerPoint();
                m_bWeaponUnholstered = true;
            }
        }
    }

    return Sniper2_Move::Update();
}
// match: 0x015A0DD0
void Sniper2_Generic_Move::MakeCleanFinish()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    if (!xActor.IsDead()) {

        Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();
        if (pxAnimHandler != NULL) {

            pxAnimHandler->EnableIKSolver();
        }

        m_eCoverState = SNIPER2_COVER_NONE;

        if (!m_bWeaponUnholstered && xActor.GetCurrentWeapon() && xActor.GetCurrentWeapon()->IsWeaponHolstered()) {

            DrawWeaponFromMarkerPoint();
        }
    }
}
// match: 0x015A0F10
void Sniper2_Generic_Move::Abort()
{
    Sniper2_Move::Abort();
    MakeCleanFinish();
}
// match: 0x015A0F70
void Sniper2_Generic_Move::Finish()
{
    Sniper2_Move::Finish();
    MakeCleanFinish();
}

// match: 0x015A0FD0
Sniper2_Move_Prone_EdgeTurn::Sniper2_Move_Prone_EdgeTurn(Asura_Movement_System &xParentSystem)
    : Sniper2_Move(xParentSystem, Sniper2_Move_Prone_EdgeTurn::GetStaticHash())
{
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_PRONE_TURN;
    m_eAimUsageForMove = Sniper2_ClientEntity_Actor::AIM_DIRECTION_NOT_USED;
    m_bWeaponUsageAllowed = true;
    m_bStanceChangeAllowed = true;
}
// match: 0x015A11C0
bool Sniper2_Move_Prone_EdgeTurn::Start(const Asura_Msg_Move *pxStartMsg)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    const Sniper2_Msg_MoveStart *pxMsg = static_cast<const Sniper2_Msg_MoveStart *>(pxStartMsg);
    if (pxMsg == NULL) {

        return false;
    }

    Sniper2_Vertebrate_AnimationHandler *pxHandler = xActor.GetAnimationHandler();
    Sniper2_Animation_BodyRig *pxRig = pxHandler ? pxHandler->GetBodyRig() : NULL;
    if (pxRig == NULL) {

        ASURA_ASSERT(false, "Prone Turn Edge Move: could not get body rig!");
        return false;
    }

    unsigned int uAnimHash = 0;
    if ((pxMsg->GetBaseDirection() ^ pxMsg->GetSecondaryDirection()) * Asura_Vector_3(0.0f, 1.0f, 0.0f) > 0.0f) {

        uAnimHash = pxRig->GetTurnLeft90AnimHash();

    } else {

        uAnimHash = pxRig->GetTurnRight90AnimHash();
    }

    SetAnimHash(uAnimHash);
    SetTweenData(0.1f, 0.1f, true);

    m_pxSniper2PositionInterpolation = new Asura_MoveData_PositionInterpolation;
    m_pxSniper2PositionInterpolation->SetDuration(GetAnimationDuration());
    m_pxSniper2PositionInterpolation->SetFinal(pxMsg->GetPosition());

    m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
    m_pxSniper2OrientationInterpolation->SetDuration(GetAnimationDuration() * 0.2f);
    m_pxSniper2OrientationInterpolation->SetFinal(xActor.GetCurrentOrientation());

    m_pxSniper2OrientationInterpolation->SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::ADD_MOVEMENT_OFFSET);

    return Sniper2_Move::Start(pxStartMsg);
}

// match: 0x015A1650
Sniper2_Move_GrabBody::Sniper2_Move_GrabBody(Asura_Movement_System &xParentSystem)
    : Sniper2_Move(xParentSystem, Sniper2_Move_GrabBody::GetStaticHash())
{
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_GRAB_BODY;
}
// match: 0x015A1810
bool Sniper2_Move_GrabBody::Start(const Asura_Msg_Move *pxStartMsg)
{
    SetLeaveAnimAtEnd(true);

    SetTweenData(0.2f, 0.0f, true);

    const Sniper2_Msg_MoveStart *pxMsg = static_cast<const Sniper2_Msg_MoveStart *>(pxStartMsg);
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    if (pxMsg == NULL) {

        return false;
    }


    const Asura_Blueprint *pxMoveBP = Asura_Blueprint_System::GetBlueprintByHashID(0x43563E73, pxMsg->GetMoveBPHashID());
    if (pxMoveBP == NULL) {

        return false;
    }

    xActor.SetStance(SNIPER2_STAND, true);

    const unsigned int uAnimHash = pxMoveBP->GetParameterAsHash(0x50942464, 0u);
    SetAnimHash(uAnimHash);

    TeleportWeaponToStorageMarkerPoint();
    Asura_Matrix_3x3 xOri;
    Asura_Maths::OrientationFromDirection(xOri, pxMsg->GetBaseDirection());



    Asura_Vector_3 xOffset(pxMoveBP->GetParameterAsFloat(0x4488FEC4, 0.0f), pxMoveBP->GetParameterAsFloat(0x4488FEC5, 0.0f), pxMoveBP->GetParameterAsFloat(0x4488FEC6, 0.0f));

    Asura_Vector_3 xTargetPos = pxMsg->GetPosition() + xOffset * xOri;


    const float fRotationDeg = pxMoveBP->GetParameterAsFloat(0x46445523, 0.0f);
    Asura_Euler_3 xRotationEuler(0.0f, Asura_Maths::DegToRad(fRotationDeg), 0.0f);
    Asura_Matrix_3x3 xRotationMat;
    xRotationEuler.ToMatrix(xRotationMat);
    xOri = xRotationMat * xOri;

    m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
    m_pxSniper2OrientationInterpolation->SetFinal(xOri);

    m_pxSniper2OrientationInterpolation->SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::ADD_MOVEMENT_OFFSET);

    float fInterpolationDuration = 0.3f;
    m_pxSniper2OrientationInterpolation->SetDuration(GetAnimationDuration() * fInterpolationDuration);

    m_pxSniper2PositionInterpolation = new Asura_MoveData_PositionInterpolation;
    m_pxSniper2PositionInterpolation->SetDuration(GetAnimationDuration() * fInterpolationDuration);
    m_pxSniper2PositionInterpolation->SetFinal(xTargetPos);

    m_pxSniper2PositionInterpolation->SetMovementOffsetOperation(Asura_MoveData_PositionInterpolation::ADD_MOVEMENT_OFFSET);






    xActor.SetCarryingBodyGuid(pxMsg->GetTargetGuidForMove());

    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_START, sizeof(Sniper2_Msg_MoveStart), 0, NULL);
    if (pxMessage != NULL) {

        Sniper2_Msg_MoveStart *pxData = static_cast<Sniper2_Msg_MoveStart *>(pxMessage->GetData());

        pxData->Clear();
        pxData->SetTargetPosition(pxMsg->GetPosition());
        pxData->SetTargetBaseDirection(pxMsg->GetBaseDirection());
        pxData->SetTargetSecondaryDirection(Asura_Maths::ZeroVector3);
        pxData->SetMoveBPHashID(pxMsg->GetMoveBPHashID());
        pxData->SetTargetGuidForMove(xActor.GetGuid());
        pxData->SetMoveID(Sniper2_Move_Grabbed::GetStaticHash());
        pxMessage->SetFromGuid(xActor.GetGuid());
        pxMessage->SetToGuid(pxMsg->GetTargetGuidForMove());

        Sniper2_ClientEntity_Actor *pxTarget = Sniper2_ClientEntity_Actor::FindEntity(pxMsg->GetTargetGuidForMove());
        if (pxTarget != NULL) {

            pxTarget->HandleMessage(pxMessage);
        }

        Asura_Network::DestroyMessage(pxMessage);
    }






    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = GetSniper2ParentSystem().GetActorOwner().GetAnimationHandler();
    if (pxAnimHandler != NULL) {

        pxAnimHandler->StopAllFlinches(false);
    }




    Sniper2_Move_PickupBody *pxNextMove = static_cast<Sniper2_Move_PickupBody *>(GetParentSystem().GetMove(Sniper2_Move_PickupBody::GetStaticHash()));
    if (pxNextMove != NULL) {

        pxNextMove->SetPickupBlueprint(pxMsg->GetMoveBPHashID());
    }

    return Sniper2_Move::Start(pxStartMsg);
}
// match: 0x015A2140
Asura_Move *Sniper2_Move_GrabBody::Update()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    if (!xActor.IsCarryingBody() && GetAnimationParametricTimer() > 0.5f) {

        xActor.SetIsCarryingBody(true);
    }

    return Sniper2_Move::Update();
}

// match: 0x015A21E0
Sniper2_Move_Grabbed::Sniper2_Move_Grabbed(Asura_Movement_System &xParentSystem)
    : Sniper2_Move(xParentSystem, Sniper2_Move_Grabbed::GetStaticHash())
{
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_GRABBED;
}



// match: 0x015A2360
bool Sniper2_Move_Grabbed::Start(const Asura_Msg_Move *pxStartMsg)
{
    const Sniper2_Msg_MoveStart *pxMsg = static_cast<const Sniper2_Msg_MoveStart *>(pxStartMsg);

    if (pxMsg == NULL) {

        ASURA_ASSERT(false, "Sniper2_Move_Grabbed::Start - Could not get start message pointers");
        return false;
    }


    const Asura_Blueprint *pxMoveBP = Asura_Blueprint_System::GetBlueprintByHashID(0x43563E73, pxMsg->GetMoveBPHashID());
    if (pxMoveBP == NULL) {

        return false;
    }

    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();


    const unsigned int uAnimHash = pxMoveBP->GetParameterAsHash(0x1BA0DD29, 0u);
    SetAnimHash(uAnimHash);



    if (xActor.GetBeingCarriedByGuid() != 999u && xActor.GetBeingCarriedByGuid() != pxMsg->GetTargetGuidForMove()) {


        Sniper2_ClientEntity_Actor *pxOldCarrier = Sniper2_ClientEntity_Actor::FindEntity(xActor.GetBeingCarriedByGuid());
        if (pxOldCarrier != NULL) {

            if (pxOldCarrier->IsMoveInProgress()) {

                pxOldCarrier->GetMovementSystem()->AbortCurrentMove(false, false);
            }

            if (pxOldCarrier->IsWeaponHolstered()) {

                pxOldCarrier->DrawWeaponFromMarkerPoint(false);
            }

            pxOldCarrier->SetIsCarryingBody(false);
            pxOldCarrier->SetCarryingBodyGuid(999u);
        }
    }

    xActor.SetCarryState(SNIPER2_CARRY_GRABBED);
    xActor.SetBeingCarriedByGuid(pxMsg->GetTargetGuidForMove());
    Asura_Entity_Client::AddToUpdateableClientList(&xActor);


    Sniper2_ServerEntity_Actor *pxServerActor = Sniper2_ServerEntity_Actor::FindEntity(xActor.GetGuid());
    if (pxServerActor != NULL) {

        pxServerActor->SetSkipUpdatingCheck(true);
        pxServerActor->StartUpdating();
    }

    Asura_Matrix_3x3 xTargetOri;
    Asura_Maths::OrientationFromDirection(xTargetOri, pxMsg->GetBaseDirection());

    if (xActor.IsRagdoll()) {


        Asura_AnimationFromPose_RootPosAndOriFunctor_FixedLocation xFunctor(pxMsg->GetPosition(), Asura_Quat(xTargetOri));

        xActor.UnmakeRagdoll(&xFunctor);


        float fTweenInTime = dbg_fGrabbedUnmakeRagdollTween_Default;
        const Asura_Hierarchy_Anim *pxAnim = Asura_Animation_System::GetAnimByHash(uAnimHash);
        if (pxAnim != NULL) {


            fTweenInTime = Asura_Maths::Min<float>(fTweenInTime, pxAnim->GetDuration() * dbg_fGrabbedUnmakeRagdollTween_MaxDurationProportion);
        }

        SetTweenData(fTweenInTime, 0.0f, true);
    } else {


        SetTweenData(0.2f, 0.0f, true);

        xActor.UnmakeRagdoll(NULL);
    }

    m_pxSniper2PositionInterpolation = new Asura_MoveData_PositionInterpolation;
    m_pxSniper2PositionInterpolation->SetDuration(0.0f);
    m_pxSniper2PositionInterpolation->SetFinal(pxMsg->GetPosition());

    m_pxSniper2PositionInterpolation->SetMovementOffsetOperation(Asura_MoveData_PositionInterpolation::ADD_MOVEMENT_OFFSET);

    m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
    m_pxSniper2OrientationInterpolation->SetDuration(0.1f);
    m_pxSniper2OrientationInterpolation->SetFinal(xTargetOri);

    m_pxSniper2OrientationInterpolation->SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::ADD_MOVEMENT_OFFSET);




    Sniper2_Move_Pickedup *pxNextMove = static_cast<Sniper2_Move_Pickedup *>(GetParentSystem().GetMove(Sniper2_Move_Pickedup::GetStaticHash()));
    if (pxNextMove != NULL) {

        pxNextMove->SetPickupBlueprint(pxMsg->GetMoveBPHashID());
    }

    return Sniper2_Move::Start(pxStartMsg);
}


// match: 0x015A2CA0
Sniper2_Move_PickupBody::Sniper2_Move_PickupBody(Asura_Movement_System &xParentSystem)
    : Sniper2_Move(xParentSystem, Sniper2_Move_PickupBody::GetStaticHash()), m_uPickupBlueprint(0u)
{
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_PICKUP_BODY;
    m_bSuppressStartMessage = true;
    m_bSupportCanTweenFlag = true;
}
// match: 0x015A2E50
bool Sniper2_Move_PickupBody::Start(const Asura_Msg_Move *pxStartMsg)
{

    const Asura_Blueprint *pxMoveBP = Asura_Blueprint_System::GetBlueprintByHashID(0x43563E73, m_uPickupBlueprint);
    if (pxMoveBP == NULL) {

        return false;
    }


    const unsigned int uAnimHash = pxMoveBP->GetParameterAsHash(0xA89D4714, 0u);
    SetAnimHash(uAnimHash);

    SetLeaveAnimAtEnd(false);
    SetTweenData(0.100000001f, 0.200000003f, true);

    m_pxSniper2PositionInterpolation = new Asura_MoveData_PositionInterpolation;
    m_pxSniper2PositionInterpolation->SetDuration(0.0f);
    Asura_AVector3 xPos;
    GetParentSystem().GetCurrentMovePosition(xPos);
    m_pxSniper2PositionInterpolation->SetFinal(xPos);

    m_pxSniper2PositionInterpolation->SetMovementOffsetOperation(Asura_MoveData_PositionInterpolation::ADD_MOVEMENT_OFFSET);

    m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
    m_pxSniper2OrientationInterpolation->SetDuration(0.0f);
    Asura_Quat xTargetOri;
    GetParentSystem().GetCurrentMoveOrientation(xTargetOri);
    m_pxSniper2OrientationInterpolation->SetFinal(xTargetOri);

    m_pxSniper2OrientationInterpolation->SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::ADD_MOVEMENT_OFFSET);

    return Sniper2_Move::Start(pxStartMsg);
}
// match: 0x015A31A0
void Sniper2_Move_PickupBody::Finish()
{
    DeactivateExternalControlPhysics();
    Sniper2_Move::Finish();
}
// match: 0x015A3200
void Sniper2_Move_PickupBody::UpdateStates(const float fTimeStep)
{
    bool bAlreadyFinishedEarly = m_bFinishEarly;

    Sniper2_Move::UpdateStates(fTimeStep);

    if (!bAlreadyFinishedEarly && m_bFinishEarly) {


        Sniper2_ClientEntity_Actor *pxCarryingTarget = Sniper2_ClientEntity_Actor::FindEntity(GetSniper2ParentSystem().GetActorOwner().GetCarryingBodyGuid());
        if (pxCarryingTarget != NULL && pxCarryingTarget->IsMoveInProgress()) {

            static_cast<Sniper2_Actor_Movement_System *>(pxCarryingTarget->GetMovementSystem())->RequestMoveFinish();
        }
    }
}

// match: 0x015A3310
Sniper2_Move_Pickedup::Sniper2_Move_Pickedup(Asura_Movement_System &xParentSystem)
    : Sniper2_Move(xParentSystem, Sniper2_Move_Pickedup::GetStaticHash())
{
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_PICKEDUP;
    SetPositionUsage(Asura_Move::POSITION_SET_DIRECTLY);
    SetOrientationUsage(Asura_Move::ORIENTATION_SET_DIRECTLY);
    m_bSuppressStartMessage = true;
    m_bSupportCanTweenFlag = true;
}
// match: 0x015A34D0
bool Sniper2_Move_Pickedup::Start(const Asura_Msg_Move *pxStartMsg)
{

    const Asura_Blueprint *pxMoveBP = Asura_Blueprint_System::GetBlueprintByHashID(0x43563E73, m_uPickupBlueprint);
    if (pxMoveBP == NULL) {

        return false;
    }


    const unsigned int uAnimHash = pxMoveBP->GetParameterAsHash(0x27372727, 0u);
    SetAnimHash(uAnimHash);

    SetLeaveAnimAtEnd(true);
    SetTweenData(0.100000001f, 0.0f, true);

    m_pxSniper2PositionInterpolation = new Asura_MoveData_PositionInterpolation;
    m_pxSniper2PositionInterpolation->SetDuration(0.0f);
    Asura_AVector3 xPos;
    GetParentSystem().GetCurrentMovePosition(xPos);
    m_pxSniper2PositionInterpolation->SetFinal(xPos);

    m_pxSniper2PositionInterpolation->SetMovementOffsetOperation(Asura_MoveData_PositionInterpolation::ADD_MOVEMENT_OFFSET);

    m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
    m_pxSniper2OrientationInterpolation->SetDuration(0.0f);
    Asura_Quat xTargetOri;
    GetParentSystem().GetCurrentMoveOrientation(xTargetOri);
    m_pxSniper2OrientationInterpolation->SetFinal(xTargetOri);

    m_pxSniper2OrientationInterpolation->SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::ADD_MOVEMENT_OFFSET);

    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetCarryState(SNIPER2_CARRY_PICKEDUP);

    return Sniper2_Move::Start(pxStartMsg);
}
// match: 0x015A37B0
void Sniper2_Move_Pickedup::Finish()
{
    Sniper2_Move::Finish();

    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetCarryState(SNIPER2_CARRY_CARRIED);
}

// match: 0x015A3830
Sniper2_Move_Carried::Sniper2_Move_Carried(Asura_Movement_System &xParentSystem)
    : Sniper2_Move(xParentSystem, Sniper2_Move_Carried::GetStaticHash())
{
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_PICKEDUP;
    m_bSuppressStartMessage = true;
}
// match: 0x015A39C0
bool Sniper2_Move_Carried::Start(const Asura_Msg_Move *pxStartMsg)
{
    if (!SetAnimHashIDFromMovesBlueprint(0x1661BDB9)) {

        return false;
    }

    SetAnimFlags(0x10000);
    float fTweenInDuration = pxStartMsg ? 0.0f : 0.1f;
    SetTweenData(fTweenInDuration, 0.0f, true);
    SetLeaveAnimAtEnd(true);

    return Sniper2_Move::Start(pxStartMsg);
}
// match: 0x015A3AB0
Asura_Move *Sniper2_Move_Carried::Update()
{
    Asura_Move *pxReturn = Sniper2_Move::Update();



    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    GetParentSystem().SetCurrentMovePosition(xActor.GetCurrentPosition());
    GetParentSystem().SetCurrentMoveOrientation(xActor.GetCurrentOrientation());

    return pxReturn;
}

// match: 0x015A3BC0
Sniper2_Move_DropBody::Sniper2_Move_DropBody(Asura_Movement_System &xParentSystem)
    : Sniper2_Move(xParentSystem, Sniper2_Move_DropBody::GetStaticHash())
{
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_DROP_BODY;
    m_bSupportCanTweenFlag = true;
}



// match: 0x015A3D90
bool Sniper2_Move_DropBody::Start(const Asura_Msg_Move *pxStartMsg)
{
    const Sniper2_Msg_MoveStart *pxMsg = static_cast<const Sniper2_Msg_MoveStart *>(pxStartMsg);
    if (pxMsg == NULL) { return false; }

    if (!SetAnimHashIDFromMovesBlueprint(pxMsg->GetAnimParamHashID())) {

        return false;
    }

    SetTweenData(dbg_fDropBodyTweenInTime, dbg_fDropBodyTweenOutTime, true);







    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_START, sizeof(Sniper2_Msg_MoveStart), 0, NULL);
    if (pxMessage != NULL) {

        Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
        Sniper2_Msg_MoveStart *pxData = static_cast<Sniper2_Msg_MoveStart *>(pxMessage->GetData());

        pxData->Clear();
        pxData->SetTargetPosition(pxMsg->GetPosition());
        pxData->SetTargetBaseDirection(pxMsg->GetSecondaryDirection());
        pxData->SetTargetSecondaryDirection(Asura_Maths::ZeroVector3);
        pxData->SetTargetGuidForMove(xActor.GetGuid());
        pxData->SetMoveID(Sniper2_Move_Dropped::GetStaticHash());
        pxMessage->SetFromGuid(xActor.GetGuid());
        pxMessage->SetToGuid(pxMsg->GetTargetGuidForMove());
        if (pxMsg->GetAnimParamHashID() == 0x8E398EB5) {

            pxData->SetAnimParamHashID(0xDC07AA3A);

        } else {

            pxData->SetAnimParamHashID(0x965F8A31);
        }

        Sniper2_ClientEntity_Actor *pxTarget = Sniper2_ClientEntity_Actor::FindEntity(pxMsg->GetTargetGuidForMove());
        if (pxTarget != NULL) {

            pxTarget->HandleMessage(pxMessage);
        }

        Asura_Network::DestroyMessage(pxMessage);
    }

    return Sniper2_Move::Start(pxStartMsg);
}
// match: 0x015A4010
Asura_Move *Sniper2_Move_DropBody::Update()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    if (xActor.IsCarryingBody() && GetAnimationParametricTimer() > 0.5f) {

        xActor.SetIsCarryingBody(false);
    }

    return Sniper2_Move::Update();
}
// match: 0x015A40B0
void Sniper2_Move_DropBody::Finish()
{
    DrawWeaponFromMarkerPoint();
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetCarryingBodyGuid(999u);
    Sniper2_Move::Finish();
}


// match: 0x015A4130
void Sniper2_Move_DropBody::Abort()
{
    DrawWeaponFromMarkerPoint();
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetCarryingBodyGuid(999u);
    Sniper2_Move::Abort();
}




// match: 0x015A41B0
Sniper2_Move_Dropped::Sniper2_Move_Dropped(Asura_Movement_System &xParentSystem)
    : Sniper2_Move(xParentSystem, Sniper2_Move_Dropped::GetStaticHash()), m_uCarrierDropAnim(0u)
{
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_DROPPED;
    SetPositionUsage(Asura_Move::POSITION_SET_DIRECTLY);
    SetOrientationUsage(Asura_Move::ORIENTATION_SET_DIRECTLY);
}




// match: 0x015A4360
bool Sniper2_Move_Dropped::Start(const Asura_Msg_Move *pxStartMsg)
{
    const Sniper2_Msg_MoveStart *pxMsg = static_cast<const Sniper2_Msg_MoveStart *>(pxStartMsg);
    if (pxMsg == NULL) { return false; }

    if (!SetAnimHashIDFromMovesBlueprint(pxMsg->GetAnimParamHashID())) {

        return false;
    }


    SetTweenData(dbg_fDroppedTweenInTime, dbg_fDroppedTweenOutTime, true);

    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetCarryState(SNIPER2_CARRY_DROPPED);

    Asura_Vector_3 xTargetPos(xActor.GetCurrentPosition());
    Asura_Matrix_3x3 xTargetOri(xActor.GetCurrentOrientation());
    Asura_Vector_3 xCurrentPos(xActor.GetCurrentPosition());
    Asura_Matrix_3x3 xCurrentOri(xActor.GetCurrentOrientation());


    const Sniper2_ClientEntity_Actor *pxCarrier = Sniper2_ClientEntity_Actor::FindEntity(xActor.GetBeingCarriedByGuid());

    bool bHasMarkerLocation = false;
    if (pxCarrier != NULL) {


        if (pxCarrier->GetCurrentAnimStateData() && pxCarrier->GetAnimationHandler()) {



            const Asura_Blueprint *pxBlue = Asura_Blueprint_System::GetBlueprintByHashID(0x29B7D08B, pxCarrier->GetMovesBPHashID());
            if (pxBlue != NULL) {


                m_uCarrierDropAnim = pxBlue->GetParameterAsHash(0x8E398EB5, 0u);
                if (m_uCarrierDropAnim != 0u) {


                    pxCarrier->GetAnimationHandler()->PredictMarkerLocationAtParametricTime(m_uCarrierDropAnim, 0x888689A5, 0.0f, xTargetPos, xTargetOri, false);
                }
            }
        }



        bHasMarkerLocation = pxCarrier->GetMarkerLocationFromHash(0x888689A5, &xCurrentPos, &xCurrentOri, true, -1, false);
    }

    if (xActor.IsRagdoll()) {


        if (bHasMarkerLocation) {


            Asura_AnimationFromPose_RootPosAndOriFunctor_FixedLocation xFunctor(xCurrentPos, Asura_Quat(xCurrentOri));

            xActor.UnmakeRagdoll(&xFunctor);
        } else {


            xActor.UnmakeRagdoll(NULL);
        }

        SetTweenData(dbg_fDroppedFromRagdollTweenInTime, dbg_fDroppedTweenOutTime, true);
    }

    m_pxSniper2PositionInterpolation = new Asura_MoveData_PositionInterpolation;

    m_pxSniper2PositionInterpolation->SetDuration(dbg_fDropBodyTweenInTime);
    m_pxSniper2PositionInterpolation->SetFinal(xTargetPos);

    m_pxSniper2PositionInterpolation->SetMovementOffsetOperation(Asura_MoveData_PositionInterpolation::ADD_MOVEMENT_OFFSET);

    m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
    m_pxSniper2OrientationInterpolation->SetDuration(dbg_fDropBodyTweenInTime);
    m_pxSniper2OrientationInterpolation->SetFinal(xTargetOri);

    m_pxSniper2OrientationInterpolation->SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::ADD_MOVEMENT_OFFSET);

    bool bStart = Sniper2_Move::Start(pxStartMsg);


    m_xParentSystem.SetCurrentMovePosition(xCurrentPos);
    m_xParentSystem.SetCurrentMoveOrientation(xCurrentOri);

    return bStart;
}
// match: 0x015A49D0
bool Sniper2_Move_Dropped::HasFinished() const
{
    const Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    const Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();
    if (pxAnimHandler != NULL && pxAnimHandler->IsRagdoll()) {

        return true;

    } else {

        return Sniper2_Move::HasFinished();
    }
}
// match: 0x015A4B20
void Sniper2_Move_Dropped::Finish()
{
    Sniper2_Move::Finish();
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetBeingCarriedByGuid(999u);
    xActor.SetCarryState(SNIPER2_NUM_CARRY_STATES);
}

// match: 0x015A4BB0
void Sniper2_Move_Dropped::Abort()
{
    Sniper2_Move::Abort();
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetBeingCarriedByGuid(999u);
    xActor.SetCarryState(SNIPER2_NUM_CARRY_STATES);
}

// match: 0x015A4C40
void Sniper2_Move_Dropped::UpdateStates(const float fTimeStep)
{
    const Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    const Sniper2_ClientEntity_Actor *pxCarrier = Sniper2_ClientEntity_Actor::FindEntity(xActor.GetBeingCarriedByGuid());
    if (pxCarrier != NULL) {
        if (pxCarrier->GetAnimationHandler() && m_uCarrierDropAnim != 0u) {
            Asura_Vector_3 xTargetPos;
            Asura_Matrix_3x3 xTargetOri;
            pxCarrier->GetAnimationHandler()->PredictMarkerLocationAtParametricTime(m_uCarrierDropAnim, 0x888689A5, 0.0f, xTargetPos, xTargetOri, false);
            m_pxSniper2PositionInterpolation->SetFinal(xTargetPos);
            m_pxSniper2OrientationInterpolation->SetFinal(xTargetOri);
        }
    }
    Sniper2_Move::UpdateStates(fTimeStep);
}








// match: 0x015A4DF0
Sniper2_Move_StealthKill::Sniper2_Move_StealthKill(Asura_Movement_System &xParentSystem)
    : Sniper2_Move(xParentSystem, Sniper2_Move_StealthKill::GetStaticHash())
{
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_STEALTH_KILL;
}
// match: 0x015A4F70
bool Sniper2_Move_StealthKill::Start(const Asura_Msg_Move *pxStartMsg)
{
    const Sniper2_Msg_MoveStart *pxMsg = static_cast<const Sniper2_Msg_MoveStart *>(pxStartMsg);
    if (pxMsg == NULL) { return false; }

    if (!SetAnimHashIDFromMovesBlueprint(pxMsg->GetAnimParamHashID())) {

        return false;
    }

    SetTweenData(0.2f, 0.2f, true);

    if (!SetMoveParamsFromBlueprint(pxMsg)) {

        return false;
    }

    TeleportWeaponToStorageMarkerPoint();
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();

    if (pxAnimHandler != NULL) {

        pxAnimHandler->StopAllFlinches(false);
    }


    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_START, sizeof(Sniper2_Msg_MoveStart), 0, NULL);
    if (pxMessage != NULL) {

        Sniper2_Msg_MoveStart *pxData = static_cast<Sniper2_Msg_MoveStart *>(pxMessage->GetData());

        pxData->Clear();
        pxData->SetTargetPosition(pxMsg->GetPosition());
        pxData->SetTargetBaseDirection(pxMsg->GetBaseDirection());
        pxData->SetTargetSecondaryDirection(Asura_Maths::ZeroVector3);
        pxData->SetTargetGuidForMove(xActor.GetGuid());
        pxData->SetMoveID(Sniper2_Move_StealthKilled::GetStaticHash());
        if (pxMsg->GetAnimParamHashID() == 0x5DBB8516) {

            pxData->SetAnimParamHashID(0x1E9B9257);

        } else {

            pxData->SetAnimParamHashID(0x7A15D0EA);
        }
        pxMessage->SetFromGuid(xActor.GetGuid());
        pxMessage->SetToGuid(pxMsg->GetTargetGuidForMove());
        Sniper2_ClientEntity_Actor *pxTarget = Sniper2_ClientEntity_Actor::FindEntity(pxMsg->GetTargetGuidForMove());
        if (pxTarget != NULL) {

            pxTarget->HandleMessage(pxMessage);
        }

        Asura_Network::DestroyMessage(pxMessage);
    }

    return Sniper2_Move::Start(pxStartMsg);
}
// match: 0x015A5250
void Sniper2_Move_StealthKill::Finish()
{
    Sniper2_Move::Finish();
    DrawWeaponFromMarkerPoint();
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetStealthKillTargetGuid(999u);
    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();
    if (pxAnimHandler != NULL) {

        pxAnimHandler->DisableIKRootBoneShifting();
    }
}

// match: 0x015A5400
Sniper2_Move_StealthKilled::Sniper2_Move_StealthKilled(Asura_Movement_System &xParentSystem)
    : Sniper2_Move(xParentSystem, Sniper2_Move_StealthKilled::GetStaticHash())
{
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_STEALTH_KILL;
    SetPositionUsage(Asura_Move::POSITION_SET_DIRECTLY);
    SetOrientationUsage(Asura_Move::ORIENTATION_SET_DIRECTLY);
}
// match: 0x015A55A0
bool Sniper2_Move_StealthKilled::Start(const Asura_Msg_Move *pxStartMsg)
{
    const Sniper2_Msg_MoveStart *pxMsg = static_cast<const Sniper2_Msg_MoveStart *>(pxStartMsg);
    if (pxMsg == NULL) { return false; }

    if (!SetAnimHashIDFromMovesBlueprint(pxMsg->GetAnimParamHashID())) {

        return false;
    }

    SetAnimPriority(256u);

    SetTweenData(0.2f, 0.2f, true);
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetStealthKillerGuid(pxMsg->GetTargetGuidForMove());
    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();
    if (pxAnimHandler != NULL && xActor.GetCurrentPosition().GetY() - pxMsg->GetPosition().GetY() < 0.0f) {

        pxAnimHandler->ShiftRootBoneInIKSolver(pxMsg->GetPosition().GetY() - xActor.GetCurrentPosition().GetY());
    }

    return Sniper2_Move::Start(pxStartMsg);
}
// match: 0x015A58D0
bool Sniper2_Move_StealthKilled::HasFinished() const
{
    const Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    const Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();
    if (pxAnimHandler != NULL && pxAnimHandler->IsRagdoll()) {

        return true;

    } else {

        return Sniper2_Move::HasFinished();
    }
}
// match: 0x015A5990
void Sniper2_Move_StealthKilled::Finish()
{
    Sniper2_Move::Finish();
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetStealthKillerGuid(999u);
    if (xActor.GetAnimationHandler()) {




        Asura_Animation *pxAnim = xActor.GetAnimationHandler()->GetAnimation();
        if (pxAnim != NULL) {

            Asura_AnimationController_Group &xRootGroup = pxAnim->GetRootControllerGroup();
            xRootGroup.DestroyAllChildControllers();
        }
    }
}





// match: 0x015A5A70
Sniper2_Move_StanceTransition::Sniper2_Move_StanceTransition(Asura_Movement_System &xParentSystem, const unsigned int uHash)
    : Sniper2_Move(xParentSystem, uHash), m_eTargetMovementSpeed(SNIPER2_MOVESPEED_BEGIN), m_xTargetMovementDirection(Asura_Maths::ZeroVector3)
{
    m_eAimUsageForMove = Sniper2_ClientEntity_Actor::AIM_DIRECTION_LIMIT;
    m_bWeaponUsageAllowed = true;
    m_bSupportCanTweenFlag = true;
    SetLeaveAnimAtEnd(true);
}
// match: 0x015A5C00
Asura_Move *Sniper2_Move_StanceTransition::Update()
{
    Asura_Move *pxReturn = Sniper2_Move::Update();

    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    if ((m_bCanFinishEarly || GetAnimationParametricTimer() > dbg_fSafeChangeTimer) && !xActor.IsStanceValidForAnimState()) {

        xActor.SetStanceValidForAnimState(true);
    }

    GetParentSystem().SetCurrentMoveOrientation(xActor.GetCurrentOrientation());
    GetParentSystem().SetCurrentMovePosition(xActor.GetCurrentPosition());
    Asura_Vector_3 xVel;
    xActor.GetCurrentVelocity(xVel);
    GetParentSystem().SetCurrentMoveVelocity(xVel);

    return pxReturn;
}
// match: 0x015A5E30
void Sniper2_Move_StanceTransition::Abort()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    if (!xActor.IsStanceValidForAnimState()) {
        xActor.SetStanceValidForAnimState(true);
    }
    Sniper2_Move::Abort();
}


// match: 0x015A5EC0
void Sniper2_Move_StanceTransition::Finish()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    if (!xActor.IsStanceValidForAnimState()) {
        xActor.SetStanceValidForAnimState(true);
    }
    Sniper2_Move::Finish();
}



// match: 0x015A5F50
bool Sniper2_Move_StanceTransition::GetForcedMovementInput(Asura_Vector_3 &xDirection, Sniper2_MovementSpeed &eSpeed) const
{
    Sniper2_Move::GetForcedMovementInput(xDirection, eSpeed);
    if (xDirection.Magnitude() != 0.0f) {

        eSpeed = GetSniper2ParentSystem().GetActorOwner().GetMovementSpeed();
    }

    return !m_bCanFinishEarly;
}



// match: 0x015A6030
Sniper2_Move_ResuscitationStart::Sniper2_Move_ResuscitationStart(Asura_Movement_System &xParentSystem)
    : Sniper2_Move(xParentSystem, Sniper2_Move_ResuscitationStart::GetStaticHash()), m_bReadyToFinish(false)
{
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_RESUSCITATE;
    AddNextMove(Sniper2_Move_ResuscitationLoop::GetStaticHash());
    AddNextMove(Sniper2_Move_ResuscitationEnd::GetStaticHash());
}

// match: 0x015A6220
bool Sniper2_Move_ResuscitationStart::Start(const Asura_Msg_Move *pxStartMsg)
{
    if (!SetAnimHashIDFromMovesBlueprint(0x2A6DE81B)) {
        return false;
    }
    m_bReadyToFinish = false;
    SetTweenData(0.200000003f, 0.0f, true);
    SetLeaveAnimAtEnd(true);
    TeleportWeaponToStorageMarkerPoint();
    return Sniper2_Move::Start(pxStartMsg);
}




// match: 0x015A62E0
void Sniper2_Move_ResuscitationStart::UpdateStates(const float fTimeStep)
{
    const Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    if (!xActor.IsResuscitating() || xActor.IsResuscitationComplete()) {

        m_bReadyToFinish = true;
    }

    Sniper2_Move::UpdateStates(fTimeStep);
}
// match: 0x015A63D0
void Sniper2_Move_ResuscitationStart::Finish()
{
    if (!GetNextMove()) {
        DrawWeaponFromMarkerPoint();
        EnsureAnimationFinishes(true);
    }
    Sniper2_Move::Finish();
}




// match: 0x015A6450
void Sniper2_Move_ResuscitationStart::Abort()
{
    DrawWeaponFromMarkerPoint();
    Sniper2_Move::Abort();
}

// match: 0x015A64B0
bool Sniper2_Move_ResuscitationStart::HasFinished() const
{
    if (m_bReadyToFinish) {
        return true;
    }
    return Sniper2_Move::HasFinished();
}






// match: 0x015A6520
Sniper2_Move_ResuscitationLoop::Sniper2_Move_ResuscitationLoop(Asura_Movement_System &xParentSystem)
    : Sniper2_Move(xParentSystem, Sniper2_Move_ResuscitationLoop::GetStaticHash()), m_bReadyToFinish(false)
{
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_RESUSCITATE;
    AddNextMove(Sniper2_Move_ResuscitationEnd::GetStaticHash());
}

// match: 0x015A66C0
bool Sniper2_Move_ResuscitationLoop::ShouldStart() const
{
    const Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();



    if (!xActor.IsResuscitating() || xActor.IsResuscitationComplete()) {

        return false;
    }

    return Sniper2_Move::ShouldStart();
}
// match: 0x015A6750
bool Sniper2_Move_ResuscitationLoop::Start(const Asura_Msg_Move *pxStartMsg)
{
    if (!SetAnimHashIDFromMovesBlueprint(0x35D2D7C2)) {
        return false;
    }
    m_bReadyToFinish = false;
    SetAnimFlags(0x10000);
    SetTweenData(0.100000001f, 0.0f, true);
    SetLeaveAnimAtEnd(true);
    return Sniper2_Move::Start(pxStartMsg);
}



// match: 0x015A6810
void Sniper2_Move_ResuscitationLoop::UpdateStates(const float fTimeStep)
{
    const Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    if (!xActor.IsResuscitating() || xActor.IsResuscitationComplete()) {

        m_bReadyToFinish = true;
    }

    Sniper2_Move::UpdateStates(fTimeStep);
}
// match: 0x015A68C0
void Sniper2_Move_ResuscitationLoop::Finish()
{
    if (!GetNextMove()) {
        DrawWeaponFromMarkerPoint();
        EnsureAnimationFinishes(true);
    }
    Sniper2_Move::Finish();
}




// match: 0x015A6940
void Sniper2_Move_ResuscitationLoop::Abort()
{
    DrawWeaponFromMarkerPoint();
    Sniper2_Move::Abort();
}

// match: 0x015A69A0
bool Sniper2_Move_ResuscitationLoop::HasFinished() const
{
    if (m_bReadyToFinish) {
        return true;
    }
    return Sniper2_Move::HasFinished();
}





// match: 0x015A6A10
Sniper2_Move_ResuscitationEnd::Sniper2_Move_ResuscitationEnd(Asura_Movement_System &xParentSystem)
    : Sniper2_Move(xParentSystem, Sniper2_Move_ResuscitationEnd::GetStaticHash()), m_bWeaponUnholstered(false)
{
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_RESUSCITATE;
    m_bSupportCanTweenFlag = true;
}
// match: 0x015A6BB0
bool Sniper2_Move_ResuscitationEnd::ShouldStart() const
{
    const Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    if (!xActor.IsResuscitationComplete()) {
        return false;
    }
    return Sniper2_Move::ShouldStart();
}



// match: 0x015A6C30
bool Sniper2_Move_ResuscitationEnd::Start(const Asura_Msg_Move *pxStartMsg)
{
    if (!SetAnimHashIDFromMovesBlueprint(0xCFD2237B)) {
        return false;
    }
    SetTweenData(0.200000003f, 0.200000003f, true);
    SetLeaveAnimAtEnd(true);
    TeleportWeaponToStorageMarkerPoint();
    m_bWeaponUnholstered = false;
    GetSniper2ParentSystem().GetActorOwner().ClearResuscitationCompleteFlag();
    return Sniper2_Move::Start(pxStartMsg);
}






// match: 0x015A6D60
void Sniper2_Move_ResuscitationEnd::UpdateStates(const float fTimeStep)
{
    if (!m_bWeaponUnholstered && m_pxSniper2AnimationData != NULL && m_pxSniper2AnimationData->GetAnimationController()) {

        const unsigned int uFlags = m_pxSniper2AnimationData->GetAnimationController()->GetFlagsForLastFrame();
        if (uFlags & 0x100) {

            Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

            if (xActor.GetCurrentWeapon() && xActor.GetCurrentWeapon()->IsWeaponHolstered()) {

                DrawWeaponFromMarkerPoint();
                m_bWeaponUnholstered = true;
            }
        }
    }

    Sniper2_Move::UpdateStates(fTimeStep);
}
// match: 0x015A6EF0
void Sniper2_Move_ResuscitationEnd::Finish()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    if (!m_bWeaponUnholstered && xActor.GetCurrentWeapon() && xActor.GetCurrentWeapon()->IsWeaponHolstered()) {

        DrawWeaponFromMarkerPoint();
    }

    Sniper2_Move::Finish();
}
// match: 0x015A6FC0
void Sniper2_Move_ResuscitationEnd::Abort()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    if (!m_bWeaponUnholstered && xActor.GetCurrentWeapon() && xActor.GetCurrentWeapon()->IsWeaponHolstered()) {

        DrawWeaponFromMarkerPoint();
    }

    Sniper2_Move::Abort();
}



// match: 0x015A7090
Sniper2_Move_SearchCorpse::Sniper2_Move_SearchCorpse(Asura_Movement_System &xParentSystem)
    : Sniper2_Move(xParentSystem, Sniper2_Move_SearchCorpse::GetStaticHash())
{
    m_uParamHashID = 0x22330324;
    m_bSearched = false;
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_SEARCH_CORPSE;
    m_bSupportCanTweenFlag = true;
}
// match: 0x015A7280
bool Sniper2_Move_SearchCorpse::Start(const Asura_Msg_Move *pxStartMsg)
{
    const Sniper2_Msg_MoveStart *pxMsg = static_cast<const Sniper2_Msg_MoveStart *>(pxStartMsg);

    if (pxMsg == NULL || !SetAnimHashIDFromMovesBlueprint(m_uParamHashID)) {

        return false;
    }

    m_bSearched = false;

    SetTweenData(0.3f, 0.2f, true);

    m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
    m_pxSniper2OrientationInterpolation->SetDuration(0.75f);
    m_pxSniper2OrientationInterpolation->SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::IGNORE_MOVEMENT_OFFSET);

    Asura_Matrix_3x3 xOri;
    Asura_Maths::OrientationFromDirection(xOri, pxMsg->GetBaseDirection());
    m_pxSniper2OrientationInterpolation->SetFinal(xOri);

    return Sniper2_Move::Start(pxStartMsg);
}
// match: 0x015A7450
Asura_Move *Sniper2_Move_SearchCorpse::Update()
{
    if (!m_bSearched) {

        Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
        if (xActor.GetAnimation()) {

            if (xActor.GetAnimation()->GetFlagsForAllAnimsLastFrame() & 0x200) {

                xActor.OnCorpseSearched();
                m_bSearched = true;
            }
        }
    }
    return Sniper2_Move::Update();
}
// match: 0x015A7570
void Sniper2_Move_SearchCorpse::Finish()
{
    if (!m_bSearched) {

        Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
        xActor.OnCorpseSearched();
        m_bSearched = true;
    }

    Sniper2_Move::Finish();
}



// match: 0x015A7600
Sniper2_Move_UseCrate::Sniper2_Move_UseCrate(Asura_Movement_System &xParentSystem)
    : Sniper2_Move(xParentSystem, Sniper2_Move_UseCrate::GetStaticHash())
{
    m_uParamHashID = 0xEF57FA9C;
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_USE_CRATE;
    m_bSupportCanTweenFlag = true;
}
// match: 0x015A77A0
bool Sniper2_Move_UseCrate::Start(const Asura_Msg_Move *pxStartMsg)
{
    const Sniper2_Msg_MoveStart *pxMsg = static_cast<const Sniper2_Msg_MoveStart *>(pxStartMsg);

    if (pxMsg == NULL || !SetAnimHashIDFromMovesBlueprint(m_uParamHashID)) {

        return false;
    }

    SetTweenData(0.3f, 0.2f, true);

    m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
    m_pxSniper2OrientationInterpolation->SetDuration(0.75f);
    m_pxSniper2OrientationInterpolation->SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::IGNORE_MOVEMENT_OFFSET);

    Asura_Matrix_3x3 xOri;
    Asura_Maths::OrientationFromDirection(xOri, pxMsg->GetBaseDirection());
    m_pxSniper2OrientationInterpolation->SetFinal(xOri);

    return Sniper2_Move::Start(pxStartMsg);
}
// match: 0x015A7960
Asura_Move *Sniper2_Move_UseCrate::Update()
{
    return Sniper2_Move::Update();
}
// match: 0x015A79B0
void Sniper2_Move_UseCrate::Finish()
{
    Sniper2_Move::Finish();
}




// match: 0x015A7A00
Sniper2_Move_Mount::Sniper2_Move_Mount(Asura_Movement_System &xParentSystem)
    : Sniper2_Move(xParentSystem, Sniper2_Move_Mount::GetStaticHash()), m_uTurretGuid(999u)
{
    m_uParamHashID = 0x892B4CE9;
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_MOUNT;
    m_eAimUsageForMove = Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET;
    m_bSupportCanTweenFlag = true;
}

// match: 0x015A7C00
bool Sniper2_Move_Mount::Start(const Asura_Msg_Move *pxStartMsg)
{
    const Sniper2_Msg_MoveStart *pxMsg = static_cast<const Sniper2_Msg_MoveStart *>(pxStartMsg);
    if (pxMsg == NULL) {

        return false;
    }

    m_uTurretGuid = pxMsg->GetTargetGuidForMove();
    Sniper2_ClientEntity_Turret *pxTurret = Sniper2_ClientEntity_Turret::FindEntity(m_uTurretGuid);
    if (pxTurret != NULL) {

        SetAnimHash(pxTurret->GetActorMountAnim());
    }

    if (!GetAnimHash()) {

        if (!SetAnimHashIDFromMovesBlueprint(m_uParamHashID)) {

            return false;
        }
    }

    SetTweenData(0.2f, 0.2f, true);


    TeleportWeaponToStorageMarkerPoint();

    const float fInterpolationDuration = 0.3f;

    m_pxSniper2PositionInterpolation = new Asura_MoveData_PositionInterpolation;
    m_pxSniper2PositionInterpolation->SetDuration(GetAnimationDuration() * fInterpolationDuration);
    m_pxSniper2PositionInterpolation->SetFinal(pxMsg->GetPosition());
    m_pxSniper2PositionInterpolation->SetMovementOffsetOperation(Asura_MoveData_PositionInterpolation::SUBTRACT_MOVEMENT_OFFSET);

    m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
    m_pxSniper2OrientationInterpolation->SetDuration(GetAnimationDuration() * fInterpolationDuration);
    m_pxSniper2OrientationInterpolation->SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::SUBTRACT_MOVEMENT_OFFSET);

    Asura_Matrix_3x3 xOri;
    Asura_Maths::OrientationFromDirection(xOri, pxMsg->GetBaseDirection());
    m_pxSniper2OrientationInterpolation->SetFinal(xOri);

    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();
    if (pxAnimHandler != NULL) {

        pxAnimHandler->StopAllFlinches(false);
    }

    if (pxTurret != NULL) {

        pxTurret->SetOccupierGuid(xActor.GetGuid());
        if (pxTurret->GetTurretAnimationHandler()) {

            pxTurret->GetTurretAnimationHandler()->PlayMountAnim();
        }
    }

    return Sniper2_Move::Start(pxStartMsg);
}
// match: 0x015A80E0
Asura_Move *Sniper2_Move_Mount::Update()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    if (GetAnimationParametricTimer() > 0.5f && !xActor.IsMounted()) {

        xActor.SetOccupiedTurretGuid(m_uTurretGuid);
        xActor.SetTargetTurretGuid(999u);

        if (xActor.IsLocalPlayer()) {

            Sniper2_Actor_HUDPromptHandler::AddActionPromptForMove(Sniper2_Actor_MoveTestsHandler::SNIPER2_DISMOUNT, NULL, xActor.GetOccupiedTurretGuid());
        }
    }

    int xHandle = -1;
    if (IsThereUnexpectedCollisions(xHandle)) {




        Abort();
    }

    return Sniper2_Move::Update();
}
// match: 0x015A8250
void Sniper2_Move_Mount::Abort()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.ForceDismountTurret();
    DrawWeaponFromMarkerPoint();
    Sniper2_ClientEntity_Turret *pxTurret = Sniper2_ClientEntity_Turret::FindEntity(m_uTurretGuid);
    if (pxTurret != NULL) {
        pxTurret->SetOccupierGuid(999u);
    }
    Sniper2_Move::Abort();
}



// match: 0x015A8300
void Sniper2_Move_Mount::Finish()
{
    Sniper2_Move::Finish();

    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    Sniper2_ClientEntity_Turret *pxTurret = Sniper2_ClientEntity_Turret::FindEntity(xActor.GetOccupiedTurretGuid());
    if (pxTurret != NULL) {

        if (xActor.IsAIActor()) {

            Asura_Matrix_3x3 xTurretOri(pxTurret->GetCurrentOrientation());
            xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVEMENTSTATE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_LIMIT);

            xActor.SetTargetAimDirection(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVEMENTSTATE, Asura_AVector3(xTurretOri.e13, xTurretOri.e23, xTurretOri.e33));

            xActor.SetAimDirectionLimitAngle(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVEMENTSTATE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_UP, pxTurret->GetMaxVerticalAngle() * 0.5f);

            xActor.SetAimDirectionLimitAngle(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVEMENTSTATE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_DOWN, pxTurret->GetMaxVerticalAngle() * 0.5f);

            xActor.SetAimDirectionLimitAngle(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVEMENTSTATE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_LEFT, pxTurret->GetMaxHorizontalAngle() * 0.5f);

            xActor.SetAimDirectionLimitAngle(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVEMENTSTATE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RIGHT, pxTurret->GetMaxHorizontalAngle() * 0.5f);
        }

        Sniper2_Vertebrate_AnimationHandler *pxHandler = xActor.GetAnimationHandler();
        if (pxHandler != NULL) {

            pxHandler->RequestIKSolverReinitialisation();
        }
    }
}



// match: 0x015A85D0
Sniper2_Move_Turret_Turn::Sniper2_Move_Turret_Turn(Asura_Movement_System &xParentSystem)
    : Sniper2_Move(xParentSystem, Sniper2_Move_Turret_Turn::GetStaticHash())
{
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_TURRET_TURN;
    m_eAimUsageForMove = Sniper2_ClientEntity_Actor::AIM_DIRECTION_NOT_USED;
    m_bWeaponUsageAllowed = true;
}
// match: 0x015A8770
bool Sniper2_Move_Turret_Turn::Start(const Asura_Msg_Move *pxStartMsg)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    const Sniper2_Msg_MoveStart *pxMsg = static_cast<const Sniper2_Msg_MoveStart *>(pxStartMsg);
    if (pxMsg == NULL) {

        return false;
    }

    Sniper2_Vertebrate_AnimationHandler *pxHandler = xActor.GetAnimationHandler();
    Sniper2_Animation_BodyRig *pxRig = pxHandler != NULL ? pxHandler->GetBodyRig() : NULL;
    if (pxRig == NULL) {

        ASURA_ASSERT(false, "Turret Turn Move: could not get body rig!");
        return false;
    }


    unsigned int uAnimHash = pxMsg->GetAnimParamHashID();

    SetAnimHash(uAnimHash);
    SetAnimPriority(0x2C000);
    SetTweenData(0.1f, 0.1f, true);

    m_pxSniper2PositionInterpolation = new Asura_MoveData_PositionInterpolation;
    m_pxSniper2PositionInterpolation->SetDuration(GetAnimationDuration() * 0.2f);
    m_pxSniper2PositionInterpolation->SetFinal(xActor.GetCurrentPosition());

    m_pxSniper2PositionInterpolation->SetMovementOffsetOperation(Asura_MoveData_PositionInterpolation::ADD_MOVEMENT_OFFSET);

    m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
    m_pxSniper2OrientationInterpolation->SetDuration(GetAnimationDuration() * 0.2f);
    m_pxSniper2OrientationInterpolation->SetFinal(xActor.GetCurrentOrientation());

    m_pxSniper2OrientationInterpolation->SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::ADD_MOVEMENT_OFFSET);

    return Sniper2_Move::Start(pxStartMsg);
}




// match: 0x015A8AE0
Sniper2_Move_Dismount::Sniper2_Move_Dismount(Asura_Movement_System &xParentSystem)
    : Sniper2_Move(xParentSystem, Sniper2_Move_Dismount::GetStaticHash()), m_uTurretGuid(999u)
{
    m_uParamHashID = 0x9E22DD7B;
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_DISMOUNT;
    m_bSupportCanTweenFlag = true;
}
// match: 0x015A8CD0
bool Sniper2_Move_Dismount::Start(const Asura_Msg_Move *pxStartMsg)
{
    Sniper2_ClientEntity_Turret *pxTurret;
    m_uTurretGuid = GetSniper2ParentSystem().GetActorOwner().GetOccupiedTurretGuid();
    pxTurret = Sniper2_ClientEntity_Turret::FindEntity(m_uTurretGuid);
    if (pxTurret != NULL) {
        SetAnimHash(pxTurret->GetActorDismountAnim());
    }
    if (!GetAnimHash()) {
        if (!SetAnimHashIDFromMovesBlueprint(m_uParamHashID)) {
            return false;
        }
    }
    SetTweenData(0.200000003f, 0.200000003f, true);
    if (pxTurret != NULL) {
        if (pxTurret->GetTurretAnimationHandler()) {
            pxTurret->GetTurretAnimationHandler()->PlayDismountAnim();
        }
    }
    return Sniper2_Move::Start(pxStartMsg);
}




// match: 0x015A8E50
Asura_Move *Sniper2_Move_Dismount::Update()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    if (GetAnimationParametricTimer() > 0.5f && xActor.IsMounted()) {

        if (xActor.IsLocalPlayer()) {

            Sniper2_Actor_HUDPromptHandler::RemovePrompt(HP_ID_DISMOUNT_TURRET, xActor.GetOccupiedTurretGuid());
        }

        xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVEMENTSTATE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_NOT_USED);


        xActor.SetTargetTurretGuid(xActor.GetOccupiedTurretGuid());
        xActor.SetOccupiedTurretGuid(999u);
        Sniper2_Vertebrate_AnimationHandler *pxHandler = xActor.GetAnimationHandler();
        if (pxHandler != NULL) {

            pxHandler->RequestIKSolverReinitialisation();
        }
    }

    if (m_pxSniper2AnimationData != NULL && m_pxSniper2AnimationData->GetAnimationController()) {

        const unsigned int uFlags = m_pxSniper2AnimationData->GetAnimationController()->GetFlagsForLastFrame();
        if (uFlags & 0x100) {

            if (xActor.GetCurrentWeapon() && xActor.GetCurrentWeapon()->IsWeaponHolstered()) {

                DrawWeaponFromMarkerPoint();
            }
        }
    }

    return Sniper2_Move::Update();
}
// match: 0x015A9090
void Sniper2_Move_Dismount::Finish()
{
    Sniper2_ClientEntity_Turret *pxTurret;
    pxTurret = Sniper2_ClientEntity_Turret::FindEntity(m_uTurretGuid);
    if (pxTurret != NULL) {
        pxTurret->SetOccupierGuid(999u);
    }
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetTargetTurretGuid(999u);
    Sniper2_Move::Finish();
}
