#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"
#include "Actor/Sniper2_Actor_AnimationHandler.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Sniper2_Animation_BodyRig.h"
#include "Animation/Sniper2_AnimFlags.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Actor_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Sniper2_MoveData_Animation.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"









// data: 0x01A35200
static float dbg_fEnterCoverAnimPortion = 0.5f;
// data: 0x01A35204
static float dbg_fEnterCoverBackAnimPortion = 0.4f;
// data: 0x01A35208
static float dbg_fCoverWalkSpeed = 1.0f;
// data: 0x01A3520C
static float dbg_fCoverRunSpeed = 1.767f;
// data: 0x01A35210
static float dbg_fCoverWalkDist = 1.0f;
// data: 0x01A35214
static float dbg_fRestartAimAnim = 0.275f;



// match: 0x015B7C80
Sniper2_Move_EnterCover::Sniper2_Move_EnterCover(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash()) {
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_ENTER_COVER;
    SetPlayInMovementGroup(false);
    SetParametricTimes(0.0f, 1.0f);
    SetLeaveAnimAtEnd(true);
    SetTweenData(0.1f, 0.15f, true);
    m_bSupportCanTweenFlag = true;
    if (m_pxSniper2AnimationData != NULL) {



        m_pxSniper2AnimationData->SetHoldStateOverride(SNIPER2_MOVESPEED_BEGIN, SNIPER2_AIM_LOW, SNIPER2_MOVESTATE_COVER_MID, 0u, 0u);
    }
}


// data: 0x01E646F0
static float dbg_fLimitForBackwardMove = Asura_Maths::DegToRad(120.0f);

// match: 0x015B7ED0
bool Sniper2_Move_EnterCover::Start(const Asura_Msg_Move *pxStartMsg) {
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_ENTER_COVER;


    m_bForceStationaryEnd = false;
    m_bEnsureUpToDateFinish = false;

    const Sniper2_Msg_MoveStart *pxMsg = static_cast<const Sniper2_Msg_MoveStart *>(pxStartMsg);
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    Asura_Matrix_3x3 xOri = xActor.GetCurrentOrientation();
    Asura_Vector_3 xFacing(xOri.e13, 0.0f, xOri.e33);
    xFacing.Normalise();

    Asura_Vector_3 xDiff = xActor.GetCurrentPosition() - pxMsg->GetPosition();
    float fDist = xDiff.Magnitude();

    m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
    Asura_Maths::OrientationFromDirection(xOri, pxMsg->GetBaseDirection());
    m_pxSniper2OrientationInterpolation->SetFinal(xOri);
    m_pxSniper2OrientationInterpolation->SetDuration(GetAnimationDuration() * 0.2f);
    m_pxSniper2OrientationInterpolation->SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::SUBTRACT_MOVEMENT_OFFSET);

    m_pxSniper2PositionInterpolation = new Asura_MoveData_PositionInterpolation;
    m_pxSniper2PositionInterpolation->SetFinal(pxMsg->GetPosition());

    unsigned int uParamID = 0u;
    float fDotProduct = xFacing * pxMsg->GetBaseDirection();
    if (xActor.IsEmergedFromCover()) {

        m_pxSniper2PositionInterpolation->SetDuration(GetAnimationDuration() * 0.2f);
        m_pxSniper2PositionInterpolation->SetMovementOffsetOperation(Asura_MoveData_PositionInterpolation::SUBTRACT_MOVEMENT_OFFSET);
        m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_COVER_RETURN;

        if (xActor.IsEmergedTop()) {

            if (xActor.IsPlayer()) {

                if (fDotProduct >= Asura_Maths::Cosine(dbg_fLimitForBackwardMove)) {

                    m_pxSniper2PositionInterpolation->SetMovementOffsetOperation(Asura_MoveData_PositionInterpolation::STRETCH_MOVEMENT_OFFSET);
                    uParamID = uSNIPER2_BP_PARAM_ENTERCOVER_BACK_ANIM;

                } else {

                    Asura_Vector_3 xCP = xFacing ^ pxMsg->GetBaseDirection();


                    if (fDotProduct < -0.999f) {

                        xActor.GetLookDirection(xCP);
                        xCP.y = 0.0f;
                        xCP.Normalise();
                        xCP = xCP ^ pxMsg->GetBaseDirection();
                    }
                    if (xCP.y < 0.0f) {

                        uParamID = uSNIPER2_BP_PARAM_EMERGE_TOCOVER_PLAYER_ALT_ANIM;

                    } else {

                        uParamID = uSNIPER2_BP_PARAM_EMERGE_TOCOVER_PLAYER_ANIM;
                    }
                }

            } else {

                uParamID = uSNIPER2_BP_PARAM_ENTERCOVER_CROUCHED_ANIM;
            }

        } else if (xActor.IsEmergedRight()) {

            uParamID = uSNIPER2_BP_PARAM_EMERGE_TOCOVER_RIGHT_ANIM;

        } else {

            uParamID = uSNIPER2_BP_PARAM_EMERGE_TOCOVER_LEFT_ANIM;
        }

    } else {

        float fDurationPortion = dbg_fEnterCoverAnimPortion;
        if ((xActor.GetMovementSpeed() == SNIPER2_MOVESPEED_MEDIUM || fDist > 1.0f) && fDotProduct <= 0.0f) {

            if (xActor.IsStandUp()) {

                uParamID = uSNIPER2_BP_PARAM_RUN_TO_COVER_ANIM;

            } else {

                uParamID = uSNIPER2_BP_PARAM_RUN_TO_COVER_CROUCHED_ANIM;


            }

        } else if (fDotProduct > 0.0f) {

            fDurationPortion = dbg_fEnterCoverBackAnimPortion;
            uParamID = uSNIPER2_BP_PARAM_ENTERCOVER_BACK_ANIM;
        }
        else if (xActor.IsStandUp()) {

            uParamID = uSNIPER2_BP_PARAM_ENTERCOVER_ANIM;

        } else {

            uParamID = uSNIPER2_BP_PARAM_ENTERCOVER_CROUCHED_ANIM;
        }


        m_pxSniper2PositionInterpolation->SetDuration(GetAnimationDuration() * fDurationPortion);
        m_pxSniper2PositionInterpolation->SetMovementOffsetOperation(Asura_MoveData_PositionInterpolation::STRETCH_MOVEMENT_OFFSET);
    }

    if (!SetAnimHashIDFromMovesBlueprint(uParamID)) {

        return false;
    }

    m_eCoverState = SNIPER2_COVER_BEGIN_ENTER;
    if (xActor.IsLocalPlayer() && !xActor.IsEmergedFromCover()) {

        xActor.SetStanceCoverTransitionPending(SNIPER2_NUM_STANCES);
        xActor.SetCoverState(SNIPER2_COVER_BEGIN_ENTER);
    }

    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();
    if (pxAnimHandler != NULL) {

        pxAnimHandler->StopAllFlinches(false);
    }

    return Sniper2_Move::Start(pxStartMsg);
}
// match: 0x015B8900
bool Sniper2_Move_EnterCover::ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const
{
    if (Sniper2_Move::ShouldEndMoveEarly(xOwner)) {

        return (m_eCoverState != SNIPER2_COVER_BEGIN_ENTER);

    } else {

        return !xOwner.IsInCover(false);
    }
}
// match: 0x015B8990
Sniper2_CoverState Sniper2_Move_EnterCover::GetCoverStateOverride() const
{


    if (m_eCoverState != SNIPER2_COVER_BEGIN_ENTER) {

        return SNIPER2_COVER_NONE;

    } else {

        return m_eCoverState;
    }
}
// match: 0x015B89E0
Asura_Move *Sniper2_Move_EnterCover::Update()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    if (!xActor.IsInCover(true) && m_bCanFinishEarly) {

        m_eCoverState = SNIPER2_COVER_NONE;
    }

    if (m_eCoverState == SNIPER2_COVER_BEGIN_ENTER) {

        Sniper2_CoverState eNewState = m_eCoverState;
        if (IsEnterCover() && GetAnimationParametricTimer() > 0.5f)

            eNewState = SNIPER2_COVER_FACE_MIDDLE;

        else if (IsCoverReturn() && (m_bCanFinishEarly || GetAnimationParametricTimer() > 0.5f)) {

            Sniper2_CoverState eCurrent = xActor.GetCoverState(true);
            if (eCurrent == SNIPER2_COVER_EMERGED_RIGHT)

                eNewState = SNIPER2_COVER_END_RIGHT;

            else if (eCurrent == SNIPER2_COVER_EMERGED_LEFT) {

                eNewState = SNIPER2_COVER_END_LEFT;

            } else {

                eNewState = SNIPER2_COVER_FACE_MIDDLE;
            }
        }
        if (xActor.IsLocalPlayer() && m_eCoverState != eNewState) {

            if (xActor.IsInCover(true))

                xActor.SetCoverState(eNewState);

            else if (!xActor.IsCrouching()) {

                xActor.SetStance(SNIPER2_CROUCH, true);
            }
        }
        m_eCoverState = eNewState;
    }

    return Sniper2_Move::Update();
}
// match: 0x015B8C00
void Sniper2_Move_EnterCover::Finish()
{
    if (m_bFinishEarly) {

        m_bForceStationaryEnd = true;
        m_bEnsureUpToDateFinish = true;
    }



    int xHandle = ASURA_INVALID_HANDLE;
    if (IsThereUnexpectedCollisions(xHandle)) {

        Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
        xActor.SetEmergencyIgnorePhysicsHandle(xHandle);
    }

    Sniper2_Move::Finish();
}
// match: 0x015B8D10
bool Sniper2_Move_EnterCover::GetForcedMovementInput(Asura_Vector_3 &xDirection, Sniper2_MovementSpeed &eSpeed) const
{
    xDirection.Zero();
    eSpeed = SNIPER2_MOVESPEED_BEGIN;
    return true;
}



// match: 0x015B8D70
Sniper2_Move_ExitCover::Sniper2_Move_ExitCover(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash()) {
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_EXIT_COVER;
    SetPlayInMovementGroup(false);
    SetParametricTimes(0.0f, 1.0f);
    SetLeaveAnimAtEnd(true);
    SetTweenData(0.15f, 0.2f, false);
    m_bSupportCanTweenFlag = true;
}

// match: 0x015B8FA0
bool Sniper2_Move_ExitCover::Start(const Asura_Msg_Move *pxStartMsg) {

    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    const Sniper2_Msg_MoveStart *pxMsg = static_cast<const Sniper2_Msg_MoveStart *>(pxStartMsg);


    m_bForceStationaryEnd = false;
    m_bEnsureUpToDateFinish = false;

    unsigned int uParamID = pxMsg->GetAnimParamHashID();
    if (uParamID == 0u) {

        if (xActor.IsEmergedFromCover()) {

            uParamID = uSNIPER2_BP_PARAM_CROUCH_TO_STAND_ANIM;

        } else {

            if (xActor.GetMovementSpeed() != SNIPER2_MOVESPEED_BEGIN || pxMsg->GetBaseDirection().GetZ() != 0.0f) {

                if (pxMsg->GetBaseDirection().GetZ() > 0.0f)

                    uParamID = uSNIPER2_BP_PARAM_COVER_TORUN_CROUCHED_F_ANIM;

                else if (pxMsg->GetBaseDirection().GetZ() < 0.0f) {

                    uParamID = uSNIPER2_BP_PARAM_COVER_TORUN_CROUCHED_B_ANIM;

                } else {

                    uParamID = uSNIPER2_BP_PARAM_COVER_TORUN_CROUCHED_ANIM;
                }

            } else {

                uParamID = uSNIPER2_BP_PARAM_EXITCOVER_CROUCHED_ANIM;
            }
        }
    }

    if (!SetAnimHashIDFromMovesBlueprint(uParamID)) {

        return false;
    }

    m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
    m_pxSniper2OrientationInterpolation->SetDuration(GetAnimationDuration() * 0.2f);
    m_pxSniper2OrientationInterpolation->SetFinal(xActor.GetCurrentOrientation());
    m_pxSniper2OrientationInterpolation->SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::ADD_MOVEMENT_OFFSET);

    m_pxSniper2PositionInterpolation = new Asura_MoveData_PositionInterpolation;
    m_pxSniper2PositionInterpolation->SetDuration(GetAnimationDuration() * 0.2f);
    m_pxSniper2PositionInterpolation->SetFinal(xActor.GetCurrentPosition());
    m_pxSniper2PositionInterpolation->SetMovementOffsetOperation(Asura_MoveData_PositionInterpolation::ADD_MOVEMENT_OFFSET);

    if (pxMsg->GetPosition().Magnitude() != 0.0f) {

        m_pxSniper2PositionInterpolation->SetFinal(pxMsg->GetPosition());
        m_pxSniper2PositionInterpolation->SetMovementOffsetOperation(Asura_MoveData_PositionInterpolation::SUBTRACT_MOVEMENT_OFFSET);
    }

    m_eCoverState = SNIPER2_COVER_BEGIN_EXIT;

    return Sniper2_Move::Start(pxStartMsg);
}
// match: 0x015B93B0
bool Sniper2_Move_ExitCover::ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const
{
    return Sniper2_Move::ShouldEndMoveEarly(xOwner) || xOwner.GetStanceCoverTransitionPending() != SNIPER2_NUM_STANCES;
}
// match: 0x015B9450
void Sniper2_Move_ExitCover::Finish()
{
    if (m_bFinishEarly) {

        m_bForceStationaryEnd = true;
        m_bEnsureUpToDateFinish = true;
    }

    Sniper2_Move::Finish();

    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    if (xActor.IsLocalPlayer() && xActor.GetStanceCoverTransitionPending() != SNIPER2_NUM_STANCES) {

        xActor.SetStance(xActor.GetStanceCoverTransitionPending(), false);
    }
}
// match: 0x015B9560
Asura_Move *Sniper2_Move_ExitCover::Update()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    if (GetAnimationParametricTimer() > 0.325f && xActor.IsBeginningExitCover()) {

        m_eCoverState = SNIPER2_COVER_END_EXIT;
    }

    Asura_Move *pxReturn = Sniper2_Move::Update();

    return pxReturn;
}








// match: 0x015B9610
Sniper2_Move_Cover_CornerTurn::Sniper2_Move_Cover_CornerTurn(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash()), m_xFinalDir(0.0f, 0.0f, 0.0f), m_xInitialPos(0.0f, 0.0f, 0.0f), m_xFinalPos(0.0f, 0.0f, 0.0f), m_fSpeed(0.0f), m_bSpecialPosInterpFinished(false) {
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_COVER_CORNERING;
}
// match: 0x015B9870
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Sniper2_Move_Cover_CornerTurn::Start(const Asura_Msg_Move *pxStartMsg)

{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    const Asura_Matrix_3x3 xOri = xActor.GetCurrentOrientation();
    Asura_Vector_3 xFacing(xOri.e13, 0.0f, xOri.e33);
    xFacing.Normalise();

    const Sniper2_Msg_MoveStart *pxMsg = static_cast<const Sniper2_Msg_MoveStart *>(pxStartMsg);
    m_xInitialPos = xActor.GetCurrentPosition();
    m_xFinalPos = pxMsg->GetPosition();
    Asura_Vector_3 xTravel = m_xFinalPos - m_xInitialPos;

    m_fSpeed = dbg_fCoverRunSpeed;
    m_eSpeed = SNIPER2_MOVESPEED_MEDIUM;
    if (Asura_Maths::Abs(xFacing * pxMsg->GetBaseDirection()) < 0.1f) {

        m_fSpeed = dbg_fCoverWalkSpeed;
        m_eSpeed = SNIPER2_MOVESPEED_SLOW;
    }

    if (xActor.GetMovementSpeed() != SNIPER2_MOVESPEED_BEGIN) {

        m_eSpeed = Asura_Maths::Min(m_eSpeed, xActor.GetMovementSpeed());
    }

    Asura_Matrix_3x3 xTargetOri;
    Asura_Maths::OrientationFromDirection(xTargetOri, pxMsg->GetBaseDirection());
    if (xActor.IsFacingRightInCover()) {

        m_xFinalDir = Asura_AVector3(xTargetOri.e11, xTargetOri.e21, xTargetOri.e31);

    } else {

        m_xFinalDir = -Asura_AVector3(xTargetOri.e11, xTargetOri.e21, xTargetOri.e31);
    }


    m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
    m_pxSniper2OrientationInterpolation->SetDuration(xTravel.Magnitude() / m_fSpeed);
    m_pxSniper2OrientationInterpolation->SetFinal(xTargetOri);

    m_bSpecialPosInterpFinished = false;
    SetPositionUsage(Asura_Move::POSITION_SET_DIRECTLY);
    return Sniper2_Move::Start(pxStartMsg);
}
// match: 0x015B9EA0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Move_Cover_CornerTurn::SpecialUpdatePos(const float fTimeStep) {
    if (m_pxSniper2OrientationInterpolation != NULL) {

        Asura_MoveData::State eCurrentState = m_pxSniper2OrientationInterpolation->GetState();

        switch (eCurrentState) {

        case Asura_MoveData::WAITING: {

            break;
        }
        case Asura_MoveData::STARTING:
        case Asura_MoveData::UPDATING:
        case Asura_MoveData::FINISHED: {


            const float fDistance = m_fSpeed * fTimeStep;
            Asura_Vector_3 xCurrent;
            GetParentSystem().GetCurrentMovePosition(xCurrent);

            if (!m_bSpecialPosInterpFinished) {

                Asura_Vector_3 xDirection = m_xFinalPos - m_xInitialPos;
                xDirection.Normalise();
                Asura_Vector_3 xRemaining = m_xFinalPos - xCurrent;

                const float fMagnitude = xRemaining.Magnitude();

                if (fMagnitude > fDistance) {

                    xCurrent = xCurrent + xDirection * fDistance;
                    GetParentSystem().SetCurrentMovePosition(xCurrent);
                    GetParentSystem().SetCurrentMoveVelocity(xDirection * m_fSpeed);
                    m_bSpecialPosInterpFinished = false;

                } else {

                    xCurrent = xCurrent + xDirection * fMagnitude + m_xFinalDir * (fDistance - fMagnitude);
                    GetParentSystem().SetCurrentMovePosition(xCurrent);
                    GetParentSystem().SetCurrentMoveVelocity(m_xFinalDir * m_fSpeed);
                    m_bSpecialPosInterpFinished = true;
                }

            } else {

                xCurrent = xCurrent + m_xFinalDir * fDistance;
                GetParentSystem().SetCurrentMovePosition(xCurrent);
                GetParentSystem().SetCurrentMoveVelocity(m_xFinalDir * m_fSpeed);
            }
            break;
        }

        default: {

            ASURA_ASSERT(false, "Unexpected state for the position-interpolation in this move.");
        }
        }
    }

}
// match: 0x015BA2F0
Asura_Move *Sniper2_Move_Cover_CornerTurn::Update()
{
    Asura_Move *pxMove = Sniper2_Move::Update();


    if (!HasFinished()) {

        SpecialUpdatePos(Asura_Timers::GetGameTimeSlice());
    }

    return pxMove;
}
// match: 0x015BA380
bool Sniper2_Move_Cover_CornerTurn::HasFinished() const
{
    return Sniper2_Move::HasFinished() && m_bSpecialPosInterpFinished;
}

// match: 0x015BA410
bool Sniper2_Move_Cover_CornerTurn::GetForcedMovementInput(Asura_Vector_3 &xDirection, Sniper2_MovementSpeed &eSpeed) const
{
    const Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    const Asura_Matrix_3x3 &xOri = xActor.GetCurrentOrientation();
    xDirection.x = xOri.e11;
    xDirection.y = xOri.e21;
    xDirection.z = xOri.e31;
    Asura_Vector_3 xMovingDir = m_xFinalPos - m_xInitialPos;
    xMovingDir.Normalise();
    if (xDirection * xMovingDir < 0.0f) {

        xDirection = -xDirection;
    }
    eSpeed = m_eSpeed;

    return true;
}

// match: 0x015BA590
Sniper2_Move_Cover_StopAtEnd::Sniper2_Move_Cover_StopAtEnd(Asura_Movement_System &xParentSystem)

    : PARENT(xParentSystem, GetStaticHash()) {
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_COVER_END;
}

// match: 0x015BA750
bool Sniper2_Move_Cover_StopAtEnd::Start(const Asura_Msg_Move *pxStartMsg)

{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    const Sniper2_Msg_MoveStart *pxMsg = static_cast<const Sniper2_Msg_MoveStart *>(pxStartMsg);
    if (pxMsg == NULL) {

        return false;
    }

    unsigned int uParamHashID = uSNIPER2_BP_PARAM_COVER_STEP_LEFT_ANIM;
    if (xActor.IsFacingLeftInCover()) {

        uParamHashID = uSNIPER2_BP_PARAM_COVER_STEP_RIGHT_ANIM;
    }

    if (!SetAnimHashIDFromMovesBlueprint(uParamHashID)) {

        return false;
    }

    Asura_Vector_3 xTravel = pxMsg->GetPosition() - xActor.GetCurrentPosition();
    SetParametricTimes(0.0f, xTravel.Magnitude() / dbg_fCoverWalkDist);
    float fAnimDuration = GetAnimationDuration() * (xTravel.Magnitude() / dbg_fCoverWalkDist);
    float fTweenTime = Asura_Maths::Min(0.2f, fAnimDuration * 0.4f);
    SetTweenData(fTweenTime, fTweenTime, true);

    m_pxSniper2PositionInterpolation = new Asura_MoveData_PositionInterpolation;
    m_pxSniper2PositionInterpolation->SetDuration(fAnimDuration);
    m_pxSniper2PositionInterpolation->SetFinal(pxMsg->GetPosition());

    return Sniper2_Move::Start(pxStartMsg);
}

// match: 0x015BAB20
Sniper2_Move_CoverEmerge::Sniper2_Move_CoverEmerge(Asura_Movement_System &xParentSystem)

    : PARENT(xParentSystem, GetStaticHash()) {
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_COVER_EMERGE;
    m_bSupportCanTweenFlag = true;
    SetPlayInMovementGroup(false);
    SetParametricTimes(0.0f, 1.0f);
    SetLeaveAnimAtEnd(true);
    SetTweenData(0.15f, 0.1f, true);
}
// match: 0x015BAD50
bool Sniper2_Move_CoverEmerge::Start(const Asura_Msg_Move *pxStartMsg)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    const Sniper2_Msg_MoveStart *pxMsg = static_cast<const Sniper2_Msg_MoveStart *>(pxStartMsg);
    if (pxMsg == NULL) {

        return false;
    }

    m_bWeaponUsageAllowed = false;
    m_eAimUsageForMove = Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET;

    unsigned int uParamID = 0u;

    if (xActor.IsAtEndOfCover() && pxMsg->GetSecondaryDirection().z == 1.0f) {



        m_bIsRight = false;
        m_bIsLeft = false;
        uParamID = uSNIPER2_BP_PARAM_COVER_EMERGE_TOP_ANIM;

    } else {

        m_bIsRight = xActor.IsAtEndOfCover() && xActor.IsFacingRightInCover();
        m_bIsLeft = xActor.IsAtEndOfCover() && xActor.IsFacingLeftInCover();
        if (m_bIsLeft) {

            uParamID = uSNIPER2_BP_PARAM_COVER_EMERGE_LEFT_ANIM;

        } else if (m_bIsRight) {

            uParamID = uSNIPER2_BP_PARAM_COVER_EMERGE_RIGHT_ANIM;

        } else {

            uParamID = uSNIPER2_BP_PARAM_COVER_EMERGE_TOP_ANIM;
        }
    }

    if (uParamID == uSNIPER2_BP_PARAM_COVER_EMERGE_TOP_ANIM && xActor.IsPlayer()) {

        Asura_Vector_3 xLookDir;
        xActor.GetLookDirection(xLookDir);
        xLookDir.y = 0.0f;
        xLookDir.Normalise();
        Asura_Vector_3 xCP = xLookDir ^ pxMsg->GetBaseDirection();
        if (xCP.y > 0.0f) {

            uParamID = uSNIPER2_BP_PARAM_COVER_EMERGETOP_PLAYERALT_ANIM;

        } else {

            uParamID = uSNIPER2_BP_PARAM_COVER_EMERGETOP_PLAYER_ANIM;
        }
    }

    if (!SetAnimHashIDFromMovesBlueprint(uParamID)) {

        return false;
    }

    m_eCoverState = SNIPER2_COVER_EMERGING;

    m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
    m_pxSniper2OrientationInterpolation->SetDuration(GetAnimationDuration() * 0.2f);
    m_pxSniper2OrientationInterpolation->SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::ADD_MOVEMENT_OFFSET);
    m_pxSniper2OrientationInterpolation->SetFinal(xActor.GetCurrentOrientation());

    m_pxSniper2PositionInterpolation = new Asura_MoveData_PositionInterpolation;
    m_pxSniper2PositionInterpolation->SetDuration(GetAnimationDuration() * 0.2f);
    m_pxSniper2PositionInterpolation->SetFinal(xActor.GetCurrentPosition());
    m_pxSniper2PositionInterpolation->SetMovementOffsetOperation(Asura_MoveData_PositionInterpolation::ADD_MOVEMENT_OFFSET);

    bool bRet = Sniper2_Move::Start(pxStartMsg);

    m_xTargetAimDirection = pxMsg->GetBaseDirection();

    return bRet;
}
// match: 0x015BB300
bool Sniper2_Move_CoverEmerge::ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const
{
    bool bTurnRequired = false;
    if (xOwner.GetAnimationHandler() != NULL && xOwner.GetAnimationHandler()->GetBodyRig() != NULL) {

        bTurnRequired = xOwner.GetAnimationHandler()->GetBodyRig()->IsTurnRequiredForEmerged();
    }


    return (!xOwner.IsInCover(false) || bTurnRequired);
}

// match: 0x015BB410
Asura_Move *Sniper2_Move_CoverEmerge::Update()
{
    if (m_pxSniper2AnimationData != NULL && m_pxSniper2AnimationData->GetAnimationController() != NULL) {

        const unsigned int uFlags = m_pxSniper2AnimationData->GetAnimationController()->GetFlagsForLastFrame();
        Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
        if (!xActor.IsInCover(true)) {

            m_eCoverState = SNIPER2_COVER_NONE;
        }

        if (GetAnimationParametricTimer() > dbg_fRestartAimAnim && !xActor.IsEmergedFromCover() && m_eCoverState == SNIPER2_COVER_EMERGING) {

            Sniper2_CoverState eNewState;
            if (m_bIsRight)

                eNewState = SNIPER2_COVER_EMERGED_RIGHT;

            else if (m_bIsLeft) {

                eNewState = SNIPER2_COVER_EMERGED_LEFT;

            } else {

                eNewState = SNIPER2_COVER_EMERGED_TOP;
            }
            if (xActor.IsLocalPlayer()) {

                xActor.SetCoverState(eNewState);
            }
            m_eCoverState = eNewState;
            m_eAimUsageForMove = Sniper2_ClientEntity_Actor::AIM_DIRECTION_LIMIT;
            if (!xActor.IsAIActor()) {


                xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, m_eAimUsageForMove);

                xActor.SetTargetAimDirection(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Asura_AVector3(m_xTargetAimDirection));


                xActor.SetAimDirectionLimitAngle(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_ALL, m_fAimDirectionLimitAngle);
            }
        }

        if (uFlags & SNIPER2_ANIMFLAG_CAN_TWEEN) {

            m_bWeaponUsageAllowed = true;
        }
    }
    return Sniper2_Move::Update();
}
