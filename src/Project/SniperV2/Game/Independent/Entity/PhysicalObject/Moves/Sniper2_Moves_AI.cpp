#include "Entity/PhysicalObject/Moves/Sniper2_Moves_AI.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Asura_Timers.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Actor_Movement_System.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ClientEntity_Vehicle.h"
#include "Entity/PhysicalObject/Vehicle/Tank/Sniper2_ServerVehicle_Tank.h"
#include "Entity/PhysicalObject/Vehicle/Truck/Sniper2_ClientVehicle_Truck.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
// data: 0x01A350F0
static float dbg_fCrouchSpeed = 1.5f;
// data: 0x01A350F4
static float dbg_fStandSpeed = 2.3f;
// data: 0x01A350F8
static float dbg_fTimeStep = 0.01f;
// data: 0x01A350FC
static float dbg_fLerpDuration = 0.2f;
// match: 0x015AC790
Sniper2_Move_MoveWithTargetPosAndOri::Sniper2_Move_MoveWithTargetPosAndOri(Asura_Movement_System &xParentSystem) : PARENT(xParentSystem, GetStaticHash())
{
    m_uSniperMoveFlags |= 512;
    m_uSniperMoveFlags |= 2048;
}
// match: 0x015AC970
Sniper2_Move_MoveWithTargetPosAndOri::Sniper2_Move_MoveWithTargetPosAndOri(Asura_Movement_System &xParentSystem, unsigned int uMoveID)
    : PARENT(xParentSystem, uMoveID)
{
    m_uSniperMoveFlags |= 512;
    m_uSniperMoveFlags |= 2048;
}



// match: 0x015ACA10
bool Sniper2_Move_MoveWithTargetPosAndOri::Start(const Asura_Msg_Move *pxStartMsg)
{
    const Sniper2_Msg_AIMoveStart_WithTargetPosAndOri *pxMsg = static_cast<const Sniper2_Msg_AIMoveStart_WithTargetPosAndOri *>(pxStartMsg);
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

    if (pxMsg != NULL) {

        if (pxMsg->GetAnimHashID()) {

            SetAnimHash(pxMsg->GetAnimHashID());
            SetLeaveAnimAtEnd(pxMsg->GetLeaveAnimAtEnd());
            SetTweenData(pxMsg->GetTweenInTime(), pxMsg->GetTweenOutTime(), pxMsg->GetIsAnimatedTween());
            SetAnimFlags(0x8000000);
            SetPlayInMovementGroup(pxMsg->GetShouldPlayInMoveGroup());

            if (m_pxSniper2AnimationData != NULL) {




                m_pxSniper2AnimationData->SetHoldStateOverride(pxMsg->GetMovementSpeed(), SNIPER2_AIM_LOW, pxMsg->GetMovementState(), 0, 0);
            }
        }

        m_uSniperMoveFlags |= 16;

        float fInterpolationDuration = pxMsg->GetUseAnimDuration() ? GetAnimationDuration() : pxMsg->GetInterpolationDuration();

        ASURA_ASSERT(!pxMsg->GetTargetOrientation().AnyComponentIsNaN(), "Invalid target orientation for move.\n");

        m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
        m_pxSniper2OrientationInterpolation->SetFinal(pxMsg->GetTargetOrientation());
        m_pxSniper2OrientationInterpolation->SetMovementOffsetOperation(pxMsg->GetOriMovementType());
        m_pxSniper2OrientationInterpolation->SetDuration(fInterpolationDuration);
        m_pxSniper2OrientationInterpolation->SetInitial(xActor.GetCurrentOrientation());

        ASURA_ASSERT(!pxMsg->GetTargetPosition().AnyComponentIsNaN(), "Invalid target position for move");

        m_pxSniper2PositionInterpolation = new Asura_MoveData_PositionInterpolation;
        m_pxSniper2PositionInterpolation->SetInitial(xActor.GetCurrentPosition());
        m_pxSniper2PositionInterpolation->SetDuration(fInterpolationDuration);
        m_pxSniper2PositionInterpolation->SetFinal(pxMsg->GetTargetPosition());
        m_pxSniper2PositionInterpolation->SetMovementOffsetOperation(pxMsg->GetPosMovementType());
        if (xActor.IsPlayer()) {

            if (!GetAnimHash()) {
                Asura_AVector3 xMove = m_pxSniper2PositionInterpolation->GetFinal() - m_pxSniper2PositionInterpolation->GetInitial();
                float fTime = xMove.Magnitude();

                if (xActor.IsStandUp()) {

                    fTime /= dbg_fStandSpeed;
                } else {
                    fTime /= dbg_fCrouchSpeed;
                }

                m_pxSniper2PositionInterpolation->SetDuration(fTime);
            }
        }
        SetLoopAtEnd(pxMsg->GetIsLooped());
    }

    bool bRet = PARENT::Start(pxStartMsg);

    return bRet;
}





// match: 0x015AD880
bool Sniper2_Move_MoveWithTargetPosAndOri::GetForcedMovementInput(Asura_Vector_3 &xDirection, Sniper2_MovementSpeed &eSpeed) const
{
    const Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    if (xActor.IsPlayer()) {

        xDirection.Zero();
        if (m_pxSniper2PositionInterpolation != NULL) {

            Asura_AVector3 xMovement = m_pxSniper2PositionInterpolation->GetFinal() - m_pxSniper2PositionInterpolation->GetInitial();
            xMovement.Normalise();
            xDirection = Asura_Vector_3(xMovement);
        }

        eSpeed = SNIPER2_MOVESPEED_SLOW;
        return true;
    } else {

        return PARENT::GetForcedMovementInput(xDirection, eSpeed);
    }
}
// match: 0x015AD9E0
void Sniper2_Move_MoveWithTargetPosAndOri::Finish()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_NOT_USED);

    PARENT::Finish();
}
// match: 0x015ADA60
Sniper2_Move_AICover::Sniper2_Move_AICover(Asura_Movement_System &xParentSystem, unsigned int uMoveID)
    : PARENT(xParentSystem, uMoveID)
{
}
// match: 0x015ADBD0
Sniper2_Move_AICover_Enter::Sniper2_Move_AICover_Enter(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
}
// match: 0x015ADD40
Sniper2_Move_AICover_EnterHigh::Sniper2_Move_AICover_EnterHigh(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
}
// match: 0x015ADEB0
Sniper2_Move_AICover_In::Sniper2_Move_AICover_In(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
}
// match: 0x015AE020
bool Sniper2_Move_AICover_In::Start(const Asura_Msg_Move *pxStartMsg)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x29B7D08B, 0x2B361DD2);
    if (pxBlueprint != NULL) {

        unsigned int uAnimHash = pxBlueprint->GetParameterAsHash(0x6704B93F, 0);
        if (uAnimHash != 0) {

            SetAnimHash(uAnimHash);
            SetLeaveAnimAtEnd(true);
            SetTweenData(0.0f, 0.0f, false);
            SetAnimFlags(0x8000000);
            SetPlayInMovementGroup(true);

            if (m_pxSniper2AnimationData != NULL) {




                m_pxSniper2AnimationData->SetHoldStateOverride(SNIPER2_MOVESPEED_BEGIN, SNIPER2_AIM_LOW, SNIPER2_MOVESTATE_COVER_MID, 0, 0);
            }

            m_uSniperMoveFlags |= 16;

            SetLoopAtEnd(true);
        }
    }

    bool bRet = PARENT::Start(pxStartMsg);

    return bRet;
}

// match: 0x015AE180
Sniper2_Move_AICover_InHigh::Sniper2_Move_AICover_InHigh(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
}
// match: 0x015AE2F0
bool Sniper2_Move_AICover_InHigh::Start(const Asura_Msg_Move *pxStartMsg)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x29B7D08B, 0x3B8BB2E4);
    if (pxBlueprint != NULL) {

        unsigned int uAnimHash = pxBlueprint->GetParameterAsHash(0xCA91C3AF, 0);
        if (uAnimHash != 0) {

            SetAnimHash(uAnimHash);
            SetLeaveAnimAtEnd(true);
            SetTweenData(0.0f, 0.0f, false);
            SetAnimFlags(0x8000000);
            SetPlayInMovementGroup(true);

            if (m_pxSniper2AnimationData != NULL) {




                m_pxSniper2AnimationData->SetHoldStateOverride(SNIPER2_MOVESPEED_BEGIN, SNIPER2_AIM_LOW, SNIPER2_MOVESTATE_BEGIN, 0, 0);
            }

            m_uSniperMoveFlags |= 16;

            SetLoopAtEnd(true);
        }
    }

    bool bRet = PARENT::Start(pxStartMsg);

    return bRet;
}

// match: 0x015AE450
Sniper2_Move_AICover_Return::Sniper2_Move_AICover_Return(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
}

// match: 0x015AE5C0
Sniper2_Move_AICover_ReturnHigh::Sniper2_Move_AICover_ReturnHigh(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
}



// match: 0x015AE730
Sniper2_Move_VehiclePassengerIdle::Sniper2_Move_VehiclePassengerIdle(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash()), m_uSteerControllerHash(0), m_bStartTimerAdjusted(true)
{
    m_uSniperMoveFlags &= ~0x100;
    m_uSniperMoveFlags &= ~0x400;
}

// match: 0x015AE930
bool Sniper2_Move_VehiclePassengerIdle::Start(const Asura_Msg_Move *pxStartMsg)
{
    m_uSteerControllerHash = 0;
    m_bStartTimerAdjusted = false;

    const Sniper2_Msg_MoveStart_VehiclePassengerIdle *pxMsg = static_cast<const Sniper2_Msg_MoveStart_VehiclePassengerIdle *>(pxStartMsg);

    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

    unsigned int uAnimHash = pxMsg->GetAnimHashID();

    if (uAnimHash != 0) {

        SetAnimHash(uAnimHash);
        SetLeaveAnimAtEnd(true);
        SetLoopAtEnd(true);
        SetTweenData(0.0f, 0.0f, true);
        SetPlayInMovementGroup(true);
        SetAlwaysCheckNextMoves(true);
        TeleportWeaponToStorageMarkerPoint();
    }


    if (xActor.GetIsTruckDriver()) {

        Asura_Blueprint *pxBlueprint = xActor.GetBlueprint();

        if (pxBlueprint != NULL) {

            unsigned int uSteerAnimHash = pxBlueprint->GetParameterAsHash(0xC0590194, 0);

            if (uSteerAnimHash != 0) {

                Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend(1.0f);
                Asura_AnimationController_Animation *pxSteerAnimController = xActor.GetAnimationHandler()->GetAnimation()->CreateControllerAnimation(0x90005, 1, uSteerAnimHash, pxBlend, NULL);
                pxSteerAnimController->Pause();
                pxSteerAnimController->SetParametricTimer(0.5f, true);
                m_uSteerControllerHash = pxSteerAnimController->GetControllerHash();
            }
        }
    }

    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();

    if (pxAnimHandler != NULL) {

        pxAnimHandler->StopAllFlinches(false);
        pxAnimHandler->DisableIKSolver();
    }

    bool bRet = PARENT::Start(pxStartMsg);

    return bRet;
}

// match: 0x015AEC90
bool Sniper2_Move_VehiclePassengerIdle::StartAnimation()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    bool bOK = PARENT::StartAnimation();

    if (xActor.GetAnimation() && !m_bStartTimerAdjusted) {

        unsigned int uControllerHash = GetAnimationControllerHash();
        Asura_AnimationController_Animation *pxController = xActor.GetAnimation()->GetControllerAnimationFromHash(uControllerHash);

        if (pxController != NULL) {

            m_bStartTimerAdjusted = true;

            float fParametricTime = Asura_Random::GetFloat(0.0f, 1.0f);
            fParametricTime = Asura_Maths::ClampToRange(fParametricTime, 0.0f, 1.0f);
            pxController->SetParametricTimer(fParametricTime, true);
        }
    }

    return bOK;
}

// match: 0x015AF010
Asura_Move *Sniper2_Move_VehiclePassengerIdle::Update()
{
    return PARENT::Update();
}



// match: 0x015AF060
void Sniper2_Move_VehiclePassengerIdle::UpdateDriverStates()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    Asura_AnimationController_Animation *pxSteerAnimController = xActor.GetAnimationHandler()->GetAnimation()->GetControllerAnimationFromHash(m_uSteerControllerHash);

    if (pxSteerAnimController != NULL) {

        Sniper2_ClientEntity_Vehicle *pxVehicle = Sniper2_ClientEntity_Vehicle::FindEntity(xActor.GetVehicleGuid());

        if (pxVehicle != NULL) {

            float fMoveAngle = pxVehicle->GetMovementAngle();
            float fParametricTimer = pxSteerAnimController->GetParametricTimer();

            if (fMoveAngle > 0.1f) {

                fParametricTimer -= Asura_Timers::GetGameTimeScale() * dbg_fTimeStep;

            } else if (-0.1f > fMoveAngle) {

                fParametricTimer += Asura_Timers::GetGameTimeScale() * dbg_fTimeStep;

            } else {

                if (fParametricTimer > 0.5f) {

                    fParametricTimer -= Asura_Timers::GetGameTimeScale() * dbg_fTimeStep;
                    if (0.5f > fParametricTimer) fParametricTimer = 0.5f;
                }
                else if (0.5f > fParametricTimer) {

                    fParametricTimer += Asura_Timers::GetGameTimeScale() * dbg_fTimeStep;
                    if (fParametricTimer > 0.5f) fParametricTimer = 0.5f;
                }
            }

            fParametricTimer = Asura_Maths::ClampToRange(fParametricTimer, 0.0f, 1.0f);

            pxSteerAnimController->SetParametricTimer(fParametricTimer, true);
        }

    } else {

        Sniper2_ClientEntity_Vehicle *pxVehicle = Sniper2_ClientEntity_Vehicle::FindEntity(xActor.GetVehicleGuid());

        if (pxVehicle != NULL) {

            Asura_Blueprint *pxBlueprint = pxVehicle->GetBlueprint();

            if (pxBlueprint != NULL) {

                unsigned int uSteerAnimHash = pxBlueprint->GetParameterAsHash(0xC0590194, 0);

                if (uSteerAnimHash != 0) {

                    Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend(1.0f);

                    pxSteerAnimController = xActor.GetAnimationHandler()->GetAnimation()->CreateControllerAnimation(0x9000D, 1, uSteerAnimHash, pxBlend, NULL);
                    pxSteerAnimController->Pause();
                    pxSteerAnimController->SetParametricTimer(0.5f, true);
                    TeleportWeaponToStorageMarkerPoint();
                    m_uSteerControllerHash = pxSteerAnimController->GetControllerHash();
                }
            }
        }
    }
}

// match: 0x015AF460
void Sniper2_Move_VehiclePassengerIdle::UpdateStates(const float fTimeStep)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    if (xActor.GetIsTruckDriver() || xActor.GetIsCarDriver()) {

        UpdateDriverStates();
    }

    PARENT::UpdateStates(fTimeStep);
}

// match: 0x015AF500
void Sniper2_Move_VehiclePassengerIdle::Finish()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_NOT_USED);
    PARENT::Finish();

    if (m_uSteerControllerHash != 999) {

        if (xActor.GetAnimationHandler()->GetAnimation() && xActor.GetAnimationHandler()->GetAnimation()->GetControllerAnimationFromHash(m_uSteerControllerHash)) {

            xActor.GetAnimationHandler()->GetAnimation()->DestroyController(m_uSteerControllerHash);
        }
        m_uSteerControllerHash = 0;
    }
}

// match: 0x015AF640
void Sniper2_Move_VehiclePassengerIdle::Abort()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_NOT_USED);
    PARENT::Finish();

    if (m_uSteerControllerHash != 999) {

        if (xActor.GetAnimationHandler()->GetAnimation() && xActor.GetAnimationHandler()->GetAnimation()->GetControllerAnimationFromHash(m_uSteerControllerHash)) {

            xActor.GetAnimationHandler()->GetAnimation()->DestroyController(m_uSteerControllerHash);
        }
        m_uSteerControllerHash = 0;
    }
}




// match: 0x015AF780
Sniper2_Move_VehiclePassengerDismount::Sniper2_Move_VehiclePassengerDismount(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash()), m_bShouldDrawWeapon(true)
{
    m_uSniperMoveFlags &= ~0x400;
}




// match: 0x015AF950
bool Sniper2_Move_VehiclePassengerDismount::ShouldStart() const
{
    const Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    if (xActor.ShouldDismountVehicle()) {

        return true;
    }

    return false;
}


// match: 0x015AFA10
bool Sniper2_Move_VehiclePassengerDismount::Start(const Asura_Msg_Move *pxStartMsg)
{
    m_uSniperMoveFlags &= ~0x400;
    m_bShouldDrawWeapon = true;

    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

    if (xActor.GetVehicleDismountAnim()) {

        SetAnimHash(xActor.GetVehicleDismountAnim());
        SetLeaveAnimAtEnd(true);
        SetTweenData(0.1f, 0.1f, false);
        SetPlayInMovementGroup(true);
        SetPositionUsage(Asura_Move::POSITION_SET_DIRECTLY);

        if (m_pxSniper2AnimationData != NULL) {

            m_pxSniper2AnimationData->SetHoldStateOverride(SNIPER2_MOVESPEED_BEGIN, SNIPER2_AIM_NEUTRAL, SNIPER2_MOVESTATE_BEGIN, 0, 0);
        }
    }

    m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
    m_pxSniper2OrientationInterpolation->SetFinal(xActor.GetCurrentOrientation());
    m_pxSniper2OrientationInterpolation->SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::ADD_MOVEMENT_OFFSET);
    m_pxSniper2OrientationInterpolation->SetDuration(dbg_fLerpDuration);
    m_pxSniper2OrientationInterpolation->SetInitial(xActor.GetCurrentOrientation());

    m_uSniperMoveFlags &= ~0x10;

    Asura_Blueprint *pxActorBlueprint = xActor.GetBlueprint();

    if (pxActorBlueprint != NULL) {

        m_bShouldDrawWeapon = pxActorBlueprint->GetParameterAsBool(0x664CBE53, true);
    }

    return PARENT::Start(pxStartMsg);
}


// match: 0x015AFD00
void Sniper2_Move_VehiclePassengerDismount::Abort()
{
    PARENT::Abort();
}


// match: 0x015AFD50
Asura_Move *Sniper2_Move_VehiclePassengerDismount::Update()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();

    if (pxAnimHandler != NULL) {

        pxAnimHandler->StopAllFlinches(false);
        pxAnimHandler->DisableIKSolver();
    }

    if (m_bShouldDrawWeapon) {

        if (xActor.GetAnimation() &&

            (xActor.GetAnimation()->GetFlagsForAllAnimsLastFrame() & 0x100)) {

            m_uSniperMoveFlags |= 0x400;
            xActor.DrawWeaponFromMarkerPoint(false);
        }
    }


    return PARENT::Update();
}


// match: 0x015AFEE0
bool Sniper2_Move_VehiclePassengerDismount::ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &/*xOwner*/) const
{
    return true;
}


// match: 0x015AFF20
void Sniper2_Move_VehiclePassengerDismount::Finish()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();

    if (pxAnimHandler != NULL) {

        pxAnimHandler->EnableIKSolver();
    }

    if (m_bShouldDrawWeapon) {

        if (xActor.IsWeaponHolstered()) {

            xActor.DrawWeaponFromMarkerPoint(false);
        }
    }

    PARENT::Finish();
}



// match: 0x015B0030
Sniper2_Move_VehiclePassengerDismountStand::Sniper2_Move_VehiclePassengerDismountStand(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
    m_uSniperMoveFlags &= ~0x400;
}


// match: 0x015B0240
Asura_Move *Sniper2_Move_VehiclePassengerDismountStand::Update()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();

    if (pxAnimHandler != NULL) {

        pxAnimHandler->StopAllFlinches(false);
        pxAnimHandler->DisableIKSolver();
    }

    return PARENT::Update();
}


// match: 0x015B0300
bool Sniper2_Move_VehiclePassengerDismountStand::ShouldStart() const
{
    const Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    if (xActor.ShouldTrooperDismountVehicleBack()) {

        return true;
    }

    return false;
}


// match: 0x015B03C0
bool Sniper2_Move_VehiclePassengerDismountStand::Start(const Asura_Msg_Move *pxStartMsg)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

    if (xActor.GetTrooperDismountStandAnim()) {

        SetAnimHash(xActor.GetTrooperDismountStandAnim());
        SetLeaveAnimAtEnd(true);
        SetTweenData(0.1f, 0.1f, true);
        SetPlayInMovementGroup(true);
        SetPositionUsage(Asura_Move::POSITION_SET_DIRECTLY);

        if (m_pxSniper2AnimationData != NULL) {

            m_pxSniper2AnimationData->SetHoldStateOverride(SNIPER2_MOVESPEED_BEGIN, SNIPER2_AIM_NEUTRAL, SNIPER2_MOVESTATE_BEGIN, 0, 0);
        }
    }

    m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
    m_pxSniper2OrientationInterpolation->SetFinal(xActor.GetCurrentOrientation());
    m_pxSniper2OrientationInterpolation->SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::ADD_MOVEMENT_OFFSET);
    m_pxSniper2OrientationInterpolation->SetDuration(dbg_fLerpDuration);
    m_pxSniper2OrientationInterpolation->SetInitial(xActor.GetCurrentOrientation());

    m_uSniperMoveFlags &= ~0x10;
    m_uSniperMoveFlags &= ~0x2;

    return PARENT::Start(pxStartMsg);
}



// match: 0x015B0660
Sniper2_Move_VehiclePassengerDismountLand::Sniper2_Move_VehiclePassengerDismountLand(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
    m_uSniperMoveFlags &= ~0x400;
    m_uSniperMoveFlags |= 512;
    m_uSniperMoveFlags |= 2048;
}


// match: 0x015B0850
bool Sniper2_Move_VehiclePassengerDismountLand::Start(const Asura_Msg_Move *pxStartMsg)
{
    m_uSniperMoveFlags &= ~0x400;

    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

    if (xActor.GetTrooperDismountExitLandAnim()) {

        SetAnimHash(xActor.GetTrooperDismountExitLandAnim());
        SetLeaveAnimAtEnd(true);
        SetTweenData(0.1f, 0.2f, true);
        SetPlayInMovementGroup(true);

        if (m_pxSniper2AnimationData != NULL) {

            m_pxSniper2AnimationData->SetHoldStateOverride(SNIPER2_MOVESPEED_BEGIN, SNIPER2_AIM_NEUTRAL, SNIPER2_MOVESTATE_BEGIN, 0, 0);
        }
    }

    Sniper2_ClientEntity_Vehicle *pxVehicle = Sniper2_ClientEntity_Vehicle::FindEntity(xActor.GetVehicleGuid());

    if (pxVehicle == NULL) return false;

    Asura_Vector_3 xPos;
    Asura_Matrix_3x3 xOri;

    if (pxVehicle->GetWorldSpaceMarkerPoint(xActor.GetDismountExitMarkerHash(), &xPos, &xOri)) {

        m_pxSniper2PositionInterpolation = new Asura_MoveData_PositionInterpolation;
        m_pxSniper2PositionInterpolation->SetFinal(xPos);
        m_pxSniper2PositionInterpolation->SetMovementOffsetOperation(Asura_MoveData_PositionInterpolation::SUBTRACT_MOVEMENT_OFFSET);
        m_pxSniper2PositionInterpolation->SetDuration(0.2f);
        m_pxSniper2PositionInterpolation->SetInitial(xActor.GetCurrentPosition());
    }

    m_uSniperMoveFlags &= ~0x10;

    return PARENT::Start(pxStartMsg);
}


// match: 0x015B0BB0
Asura_Move *Sniper2_Move_VehiclePassengerDismountLand::Update()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();

    if (pxAnimHandler != NULL) {

        pxAnimHandler->StopAllFlinches(false);
        pxAnimHandler->DisableIKSolver();
    }

    if (xActor.GetAnimation() &&

        (xActor.GetAnimation()->GetFlagsForAllAnimsLastFrame() & 0x100)) {

        m_uSniperMoveFlags |= 0x400;
        xActor.DrawWeaponFromMarkerPoint(false);
    }


    return PARENT::Update();
}



// match: 0x015B0D30
bool Sniper2_Move_VehiclePassengerDismountLand::ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &/*xOwner*/) const
{
    return true;
}


// match: 0x015B0D70
void Sniper2_Move_VehiclePassengerDismountLand::Finish()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();

    if (pxAnimHandler != NULL) {

        pxAnimHandler->EnableIKSolver();
    }

    if (xActor.IsWeaponHolstered()) {

        xActor.DrawWeaponFromMarkerPoint(false);
    }

    PARENT::Finish();
}



// match: 0x015B0E70
Sniper2_Move_VehiclePassengerDismountLandSide::Sniper2_Move_VehiclePassengerDismountLandSide(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
    m_uSniperMoveFlags &= ~0x400;
    m_uSniperMoveFlags |= 512;
    m_uSniperMoveFlags |= 2048;
}


// match: 0x015B1060
bool Sniper2_Move_VehiclePassengerDismountLandSide::Start(const Asura_Msg_Move *pxStartMsg)
{
    m_uSniperMoveFlags &= ~0x400;

    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

    if (xActor.GetTrooperDismountExitLandAnim()) {

        SetAnimHash(xActor.GetTrooperDismountExitLandAnim());
        SetLeaveAnimAtEnd(true);
        SetTweenData(0.1f, 0.2f, true);
        SetPlayInMovementGroup(true);

        if (m_pxSniper2AnimationData != NULL) {

            m_pxSniper2AnimationData->SetHoldStateOverride(SNIPER2_MOVESPEED_BEGIN, SNIPER2_AIM_NEUTRAL, SNIPER2_MOVESTATE_BEGIN, 0, 0);
        }
    }

    m_uSniperMoveFlags &= ~0x10;

    return PARENT::Start(pxStartMsg);
}


// match: 0x015B1190
Asura_Move *Sniper2_Move_VehiclePassengerDismountLandSide::Update()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();

    if (pxAnimHandler != NULL) {

        pxAnimHandler->StopAllFlinches(false);
        pxAnimHandler->DisableIKSolver();
    }

    if (xActor.GetAnimation() &&

        (xActor.GetAnimation()->GetFlagsForAllAnimsLastFrame() & 0x100)) {

        m_uSniperMoveFlags |= 0x400;
        xActor.DrawWeaponFromMarkerPoint(false);
    }


    return PARENT::Update();
}



// match: 0x015B1310
bool Sniper2_Move_VehiclePassengerDismountLandSide::ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &/*xOwner*/) const
{
    return true;
}


// match: 0x015B1350
void Sniper2_Move_VehiclePassengerDismountLandSide::Finish()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();

    if (pxAnimHandler != NULL) {

        pxAnimHandler->EnableIKSolver();
    }

    if (xActor.IsWeaponHolstered()) {

        xActor.DrawWeaponFromMarkerPoint(false);
    }

    PARENT::Finish();
}



// match: 0x015B1450
Sniper2_Move_VehiclePassengerDismountWalk::Sniper2_Move_VehiclePassengerDismountWalk(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
    m_uSniperMoveFlags &= ~0x400;
}


// match: 0x015B1670
bool Sniper2_Move_VehiclePassengerDismountWalk::ShouldStart() const
{




    return true;



}


// match: 0x015B16B0
Asura_Move *Sniper2_Move_VehiclePassengerDismountWalk::Update()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();

    if (pxAnimHandler != NULL) {

        pxAnimHandler->StopAllFlinches(false);
        pxAnimHandler->DisableIKSolver();
    }

    return PARENT::Update();
}


// match: 0x015B1770
bool Sniper2_Move_VehiclePassengerDismountWalk::HasFinished() const
{
    if (m_bFinished) {

        return true;

    } else {

        const bool bOrientationInterpolationFinished = m_pxSniper2OrientationInterpolation == NULL || m_pxSniper2OrientationInterpolation->IsFinished();
        const bool bPositionInterpolationFinished = m_pxSniper2PositionInterpolation == NULL || m_pxSniper2PositionInterpolation->IsFinished();

        return bOrientationInterpolationFinished && bPositionInterpolationFinished;
    }
}


// match: 0x015B1890
bool Sniper2_Move_VehiclePassengerDismountWalk::Start(const Asura_Msg_Move *pxStartMsg)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

    if (xActor.GetTrooperDismountWalkAnim()) {

        SetAnimHash(xActor.GetTrooperDismountWalkAnim());
        SetLeaveAnimAtEnd(true);
        SetTweenData(0.1f, 0.1f, false);
        SetPlayInMovementGroup(true);
        SetPositionUsage(Asura_Move::POSITION_SET_DIRECTLY);
        SetWaitForCompletion(false);
        SetLoopAtEnd(true);

        if (m_pxSniper2AnimationData != NULL) {

            m_pxSniper2AnimationData->SetHoldStateOverride(SNIPER2_MOVESPEED_BEGIN, SNIPER2_AIM_NEUTRAL, SNIPER2_MOVESTATE_BEGIN, 0, 0);
        }
    }

    Sniper2_ClientEntity_Vehicle *pxVehicle = Sniper2_ClientEntity_Vehicle::FindEntity(xActor.GetVehicleGuid());

    if (pxVehicle != NULL) {

        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xOri;

        if (pxVehicle->GetWorldSpaceMarkerPoint(xActor.GetWalkToExitMarkerHash(), &xPos, &xOri)) {

            m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
            m_pxSniper2OrientationInterpolation->SetFinal(xOri);
            m_pxSniper2OrientationInterpolation->SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::IGNORE_MOVEMENT_OFFSET);
            m_pxSniper2OrientationInterpolation->SetDuration(0.25f);
            m_pxSniper2OrientationInterpolation->SetInitial(xActor.GetCurrentOrientation());

            float fDist = (xActor.GetCurrentPosition() - xPos).Magnitude();

            float fDuration = fDist / 1.66f;

            m_xDestination = xPos;
            m_pxSniper2PositionInterpolation = new Asura_MoveData_PositionInterpolation;
            m_pxSniper2PositionInterpolation->SetFinal(xPos);
            m_pxSniper2PositionInterpolation->SetMovementOffsetOperation(Asura_MoveData_PositionInterpolation::IGNORE_MOVEMENT_OFFSET);
            m_pxSniper2PositionInterpolation->SetDuration(fDuration);
            m_pxSniper2PositionInterpolation->SetInitial(xActor.GetCurrentPosition());
        }
    }

    m_uSniperMoveFlags &= ~0x10;

    return PARENT::Start(pxStartMsg);
}




// match: 0x015B1D70
Sniper2_Move_VehiclePassengerDismountJump::Sniper2_Move_VehiclePassengerDismountJump(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
    m_uSniperMoveFlags &= ~0x400;
}


// match: 0x015B1F80
Asura_Move *Sniper2_Move_VehiclePassengerDismountJump::Update()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();

    if (pxAnimHandler != NULL) {

        pxAnimHandler->StopAllFlinches(false);
        pxAnimHandler->DisableIKSolver();
    }

    return PARENT::Update();
}


// match: 0x015B2040
bool Sniper2_Move_VehiclePassengerDismountJump::ShouldStart() const
{
    return true;
}


// match: 0x015B2080
bool Sniper2_Move_VehiclePassengerDismountJump::Start(const Asura_Msg_Move *pxStartMsg)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

    if (xActor.GetTrooperDismountExitBackAnim()) {

        SetAnimHash(xActor.GetTrooperDismountExitBackAnim());
        SetLeaveAnimAtEnd(true);
        SetTweenData(0.2f, 0.1f, false);
        SetPlayInMovementGroup(true);
        SetPositionUsage(Asura_Move::POSITION_SET_DIRECTLY);

        if (m_pxSniper2AnimationData != NULL) {

            m_pxSniper2AnimationData->SetHoldStateOverride(SNIPER2_MOVESPEED_BEGIN, SNIPER2_AIM_NEUTRAL, SNIPER2_MOVESTATE_BEGIN, 0, 0);
        }
    }

    Sniper2_ClientEntity_Vehicle *pxVehicle = Sniper2_ClientEntity_Vehicle::FindEntity(xActor.GetVehicleGuid());

    if (pxVehicle == NULL) return false;

    Asura_Vector_3 xPos;
    Asura_Matrix_3x3 xOri;

    if (pxVehicle->GetWorldSpaceMarkerPoint(xActor.GetDismountExitMarkerHash(), &xPos, &xOri)) {

        m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
        m_pxSniper2OrientationInterpolation->SetFinal(xOri);
        m_pxSniper2OrientationInterpolation->SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::IGNORE_MOVEMENT_OFFSET);
        m_pxSniper2OrientationInterpolation->SetDuration(dbg_fLerpDuration);
        m_pxSniper2OrientationInterpolation->SetInitial(xActor.GetCurrentOrientation());

        m_pxSniper2PositionInterpolation = new Asura_MoveData_PositionInterpolation;
        m_pxSniper2PositionInterpolation->SetFinal(xActor.GetCurrentPosition());
        m_pxSniper2PositionInterpolation->SetMovementOffsetOperation(Asura_MoveData_PositionInterpolation::ADD_MOVEMENT_OFFSET);
        m_pxSniper2PositionInterpolation->SetDuration(0.2f);
        m_pxSniper2PositionInterpolation->SetInitial(xActor.GetCurrentPosition());
    }

    m_uSniperMoveFlags &= ~0x10;

    return PARENT::Start(pxStartMsg);
}




// match: 0x015B24B0
Sniper2_Move_VehiclePassengerDismountJumpSide::Sniper2_Move_VehiclePassengerDismountJumpSide(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
    m_uSniperMoveFlags &= ~0x400;
}


// match: 0x015B26C0
Asura_Move *Sniper2_Move_VehiclePassengerDismountJumpSide::Update()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();

    if (pxAnimHandler != NULL) {

        pxAnimHandler->StopAllFlinches(false);
        pxAnimHandler->DisableIKSolver();
    }

    return PARENT::Update();
}


// match: 0x015B2780
bool Sniper2_Move_VehiclePassengerDismountJumpSide::ShouldStart() const
{
    const Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    if (xActor.ShouldTrooperDismountVehicleSide()) {

        return true;
    }

    return false;
}


// match: 0x015B2840
bool Sniper2_Move_VehiclePassengerDismountJumpSide::Start(const Asura_Msg_Move *pxStartMsg)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

    if (xActor.GetTrooperDismountExitOverAnim()) {

        SetAnimHash(xActor.GetTrooperDismountExitOverAnim());
        SetLeaveAnimAtEnd(true);
        SetTweenData(0.2f, 0.1f, false);
        SetPlayInMovementGroup(true);
        SetPositionUsage(Asura_Move::POSITION_SET_DIRECTLY);

        if (m_pxSniper2AnimationData != NULL) {

            m_pxSniper2AnimationData->SetHoldStateOverride(SNIPER2_MOVESPEED_BEGIN, SNIPER2_AIM_NEUTRAL, SNIPER2_MOVESTATE_BEGIN, 0, 0);
        }
    }

    Sniper2_ClientEntity_Vehicle *pxVehicle = Sniper2_ClientEntity_Vehicle::FindEntity(xActor.GetVehicleGuid());

    if (pxVehicle == NULL) return false;

    Asura_Vector_3 xPos;
    Asura_Matrix_3x3 xOri;


    m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
    m_pxSniper2OrientationInterpolation->SetFinal(xActor.GetCurrentOrientation());
    m_pxSniper2OrientationInterpolation->SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::ADD_MOVEMENT_OFFSET);
    m_pxSniper2OrientationInterpolation->SetDuration(dbg_fLerpDuration);
    m_pxSniper2OrientationInterpolation->SetInitial(xActor.GetCurrentOrientation());

    m_pxSniper2PositionInterpolation = new Asura_MoveData_PositionInterpolation;
    m_pxSniper2PositionInterpolation->SetFinal(xActor.GetCurrentPosition());
    m_pxSniper2PositionInterpolation->SetMovementOffsetOperation(Asura_MoveData_PositionInterpolation::ADD_MOVEMENT_OFFSET);
    m_pxSniper2PositionInterpolation->SetDuration(0.2f);
    m_pxSniper2PositionInterpolation->SetInitial(xActor.GetCurrentPosition());

    m_uSniperMoveFlags &= ~0x10;

    return PARENT::Start(pxStartMsg);
}

// match: 0x015B2C80
Sniper2_Move_TankCommanderIdle::Sniper2_Move_TankCommanderIdle(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
    m_uSniperMoveFlags &= ~0x400;
}

// match: 0x015B2E90
bool Sniper2_Move_TankCommanderIdle::Start(const Asura_Msg_Move *pxStartMsg)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

    if (xActor.GetTankCommanderIdleAnim()) {

        SetAnimHash(xActor.GetTankCommanderIdleAnim());
        SetLeaveAnimAtEnd(true);
        SetLoopAtEnd(true);
        SetTweenData(0.0f, 0.0f, false);
        SetAlwaysCheckNextMoves(true);
        SetPlayInMovementGroup(true);
        TeleportWeaponToStorageMarkerPoint();
    }

    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();

    if (pxAnimHandler != NULL) {

        pxAnimHandler->StopAllFlinches(false);
        pxAnimHandler->DisableIKSolver();
    }

    bool bRet = PARENT::Start(pxStartMsg);

    return bRet;
}

// match: 0x015B3020
void Sniper2_Move_TankCommanderIdle::Finish()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_NOT_USED);
    PARENT::Finish();
}

// match: 0x015B30A0
Sniper2_Move_TankCommanderEmerge::Sniper2_Move_TankCommanderEmerge(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
    m_uSniperMoveFlags &= ~0x400;
}

// match: 0x015B32B0
bool Sniper2_Move_TankCommanderEmerge::ShouldStart() const
{
    const Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    return xActor.ShouldEmerge();
}

// match: 0x015B3360
bool Sniper2_Move_TankCommanderEmerge::Start(const Asura_Msg_Move *pxStartMsg)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

    xActor.SetShouldEmerge(false);

    if (xActor.GetTankCommanderEmergeAnim()) {

        SetAnimHash(xActor.GetTankCommanderEmergeAnim());
        SetTweenData(0.0f, 0.0f, false);
        SetLeaveAnimAtEnd(true);
        SetPlayInMovementGroup(true);
    }

    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();

    if (pxAnimHandler != NULL) {

        pxAnimHandler->StopAllFlinches(false);
        pxAnimHandler->DisableIKSolver();
    }

    bool bRet = PARENT::Start(pxStartMsg);

    return bRet;
}

// match: 0x015B3530
void Sniper2_Move_TankCommanderEmerge::Finish()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_NOT_USED);

    if (xActor.GetParentGuid() != 999) {

        Sniper2_ServerVehicle_Tank *pxTank = Sniper2_ServerVehicle_Tank::FindEntity(xActor.GetParentGuid());

        if (pxTank != NULL) {

            pxTank->CommanderIsEmerged();
        }
    }

    PARENT::Finish();
}


// match: 0x015B3660
Sniper2_Move_TankCommanderEmergedIdle::Sniper2_Move_TankCommanderEmergedIdle(Asura_Movement_System &xParentSystem) : PARENT(xParentSystem, GetStaticHash())
{
    m_uSniperMoveFlags &= ~0x400;
    m_uSniperMoveFlags |= 256;
}

// match: 0x015B3880
bool Sniper2_Move_TankCommanderEmergedIdle::Start(const Asura_Msg_Move *pxStartMsg)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

    if (xActor.GetTankCommanderEmergedIdleAnim()) {

        SetAnimHash(xActor.GetTankCommanderEmergedIdleAnim());
        SetLeaveAnimAtEnd(true);
        SetLoopAtEnd(true);
        SetTweenData(0.0f, 0.0f, false);
        SetPlayInMovementGroup(true);
        SetAlwaysCheckNextMoves(true);
    }

    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();

    if (pxAnimHandler != NULL) {

        pxAnimHandler->StopAllFlinches(false);
        pxAnimHandler->DisableIKSolver();
    }

    bool bRet = PARENT::Start(pxStartMsg);

    return bRet;
}

// match: 0x015B3A10
void Sniper2_Move_TankCommanderEmergedIdle::Finish()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_NOT_USED);
    PARENT::Finish();
}

// match: 0x015B3A90
Sniper2_Move_TankCommanderUnemerge::Sniper2_Move_TankCommanderUnemerge(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
    m_uSniperMoveFlags &= ~0x400;
}

// match: 0x015B3CA0
bool Sniper2_Move_TankCommanderUnemerge::ShouldStart() const
{
    const Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    return xActor.ShouldUnemerge();
}

// match: 0x015B3D50
bool Sniper2_Move_TankCommanderUnemerge::Start(const Asura_Msg_Move *pxStartMsg)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

    xActor.SetShouldUnemerge(false);

    if (xActor.GetTankCommanderUnemergeAnim()) {

        SetAnimHash(xActor.GetTankCommanderUnemergeAnim());
        SetTweenData(0.0f, 0.0f, false);
        SetLeaveAnimAtEnd(true);
        SetPlayInMovementGroup(true);
    }

    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();

    if (pxAnimHandler != NULL) {

        pxAnimHandler->StopAllFlinches(false);
        pxAnimHandler->DisableIKSolver();
    }

    bool bRet = PARENT::Start(pxStartMsg);

    return bRet;
}

// match: 0x015B3F20
void Sniper2_Move_TankCommanderUnemerge::Finish()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_NOT_USED);

    if (xActor.GetParentGuid() != 999) {

        Sniper2_ServerVehicle_Tank *pxTank = Sniper2_ServerVehicle_Tank::FindEntity(xActor.GetParentGuid());

        if (pxTank != NULL) {

            pxTank->CommanderIsUnemerged();
        }
    }

    PARENT::Finish();
}


// match: 0x015B4050
Sniper2_Move_AITurn::Sniper2_Move_AITurn(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
    m_uSniperMoveFlags &= ~0x100;
}


// data: 0x01E646B0
static float dbg_fTurn45Limit = Asura_Maths::DegToRad(67.5f);
// data: 0x01E646B4
static float dbg_fTurn90Limit = Asura_Maths::DegToRad(135.0f);
// match: 0x015B4220
bool Sniper2_Move_AITurn::Start(const Asura_Msg_Move *pxStartMsg)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    const Sniper2_Msg_MoveStart_AITurn *pxMsgData = static_cast<const Sniper2_Msg_MoveStart_AITurn *>(pxStartMsg);

    if (pxMsgData == NULL) {

        return false;
    }

    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);



    const float fTurnAngle = pxMsgData->GetTurnAngle();
    ASURA_ASSERT(!Asura_Maths::IsNaN( fTurnAngle ), "Invalid turn angle for move.\n");

    const float fAbsTurnAngle = Asura_Maths::Abs(fTurnAngle);
    float fTurnAnimAngle = 0.0f;
    unsigned int uTurnAnimHash = 0;

    const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = xActor.GetCurrentWeapon();

    if (pxWeapon == NULL) {

        return false;
    }

    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();
    if (pxAnimHandler == NULL) {

        return false;
    }


    const Sniper2_Actor_AnimStateData *pxAnimStateData = pxAnimHandler->GetAnimStateData(pxWeapon->GetItemBlueprintHash(), pxAnimHandler->GetCurrentAimingState(), pxAnimHandler->GetCurrentMovementState(), 0, 0, 0);

    if (pxAnimStateData == NULL) {

        return false;
    }

    if (dbg_fTurn45Limit > fAbsTurnAngle) {

        fTurnAnimAngle = Asura_Maths::Deg90 * 0.5f;
        uTurnAnimHash = 0.0f > fTurnAngle ? pxAnimStateData->GetTurn45LeftAnimHash() : pxAnimStateData->GetTurn45RightAnimHash();

    } else if (dbg_fTurn90Limit > fAbsTurnAngle) {

        fTurnAnimAngle = Asura_Maths::Deg90;
        uTurnAnimHash = 0.0f > fTurnAngle ? pxAnimStateData->GetTurn90LeftAnimHash() : pxAnimStateData->GetTurn90RightAnimHash();

    } else {

        fTurnAnimAngle = Asura_Maths::Deg180;
        uTurnAnimHash = 0.0f > fTurnAngle ? pxAnimStateData->GetTurn180LeftAnimHash() : pxAnimStateData->GetTurn180RightAnimHash();
    }

    if (uTurnAnimHash != 0) {

        SetAnimHash(uTurnAnimHash);
        SetTweenData(0.2f, 0.2f, true);
        SetLeaveAnimAtEnd(true);
        SetPlayInMovementGroup(true);
        SetAnimFlags(0x8000000);

    } else {


        return false;
    }

    pxAnimHandler->StopAllFlinches(false);
    pxAnimHandler->DisableIKSolver();

    Asura_Quat xQuat;
    Asura_Matrix_3x3 xOurOri = xActor.GetCurrentOrientation();

    m_uSniperMoveFlags |= 1;

    xQuat.FromMatrix(xOurOri);
    xQuat.FromRotation(fTurnAngle, xOurOri.GetColumn1());
    Asura_Vector_3 xFinal = xQuat.RotateVector(xOurOri.GetColumn2());

    Asura_Matrix_3x3 xFinalOri;

    Asura_Maths::OrientationFromDirection(xFinalOri, xFinal);

    xActor.SetMovementSpeed(SNIPER2_MOVESPEED_BEGIN);

    if (m_pxSniper2AnimationData != NULL) {

        m_pxSniper2AnimationData->SetHoldStateOverride(SNIPER2_MOVESPEED_BEGIN, SNIPER2_AIMINGSTATE_BEGIN, SNIPER2_MOVESTATE_BEGIN, 0, 0);
    }

    ASURA_ASSERT(!xFinalOri.AnyComponentIsNaN(), "Invalid target orientation for move.\n");

    m_pxSniper2OrientationInterpolation = new Asura_MoveData_OrientationInterpolation;
    m_pxSniper2OrientationInterpolation->SetFinal(xFinalOri);
    m_pxSniper2OrientationInterpolation->SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::STRETCH_MOVEMENT_OFFSET);
    m_pxSniper2OrientationInterpolation->SetDuration(GetAnimationDuration() * 0.2f);


    bool bRet = PARENT::Start(pxStartMsg);

    return bRet;
}

// match: 0x015B4AD0
bool Sniper2_Move_AITurn::ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &/*xOwner*/) const
{
    return true;
}

// match: 0x015B4B10
void Sniper2_Move_AITurn::Finish()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_NOT_USED);
    PARENT::Finish();
}


// match: 0x015B4B90
Sniper2_Move_VehicleDeath::Sniper2_Move_VehicleDeath(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
    m_uSniperMoveFlags &= ~0x400;
}

// match: 0x015B4D60
bool Sniper2_Move_VehicleDeath::Start(const Asura_Msg_Move *pxStartMsg)
{
    const Sniper2_Message_VehicleDeath *pxData = static_cast<const Sniper2_Message_VehicleDeath *>(pxStartMsg);

    if (pxData != NULL) {

        unsigned int uAnimHash = pxData->m_uDeathAnimHashID;
        unsigned int uNextAnimHash = pxData->m_uDeathIdleAnimHashID;

        Sniper2_Move_VehicleDeathIdle *pxNextMove = static_cast<Sniper2_Move_VehicleDeathIdle *>(GetNextMove());

        if (pxNextMove != NULL) {

            pxNextMove->SetDeathIdleAnim(uNextAnimHash);
        }

        Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

        xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

        if (uAnimHash != 0) {

            SetAnimHash(uAnimHash);
            SetLeaveAnimAtEnd(true);
            SetLoopAtEnd(false);
            SetTweenData(0.2f, 0.0f, false);
            SetPlayInMovementGroup(true);
        }

        Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();

        if (pxAnimHandler != NULL) {

            pxAnimHandler->StopAllFlinches(false);
            pxAnimHandler->DisableIKSolver();
        }
    }

    return PARENT::Start(pxStartMsg);
}

// match: 0x015B4F30
void Sniper2_Move_VehicleDeath::Finish()
{

}
// match: 0x015B4F70
void Sniper2_Move_VehicleDeath::Abort()
{
    PARENT::Abort();
}


// match: 0x015B4FC0
Sniper2_Move_VehicleDeathIdle::Sniper2_Move_VehicleDeathIdle(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
    m_uSniperMoveFlags &= ~0x400;
}

// match: 0x015B5190
bool Sniper2_Move_VehicleDeathIdle::Start(const Asura_Msg_Move *pxStartMsg)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

    if (m_uDeathIdleAnim != 0) {

        SetAnimHash(m_uDeathIdleAnim);
        SetLeaveAnimAtEnd(true);
        SetLoopAtEnd(false);
        SetTweenData(0.0f, 0.0f, false);
        SetPlayInMovementGroup(true);
    }

    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();

    if (pxAnimHandler != NULL) {

        pxAnimHandler->StopAllFlinches(false);
        pxAnimHandler->DisableIKSolver();
    }

    return PARENT::Start(pxStartMsg);
}


// match: 0x015B52D0
Sniper2_Move_VehicleDeathIdleFromCheckPoint::Sniper2_Move_VehicleDeathIdleFromCheckPoint(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
    m_uSniperMoveFlags &= ~0x400;
}

// match: 0x015B54A0
bool Sniper2_Move_VehicleDeathIdleFromCheckPoint::Start(const Asura_Msg_Move *pxStartMsg)
{
    const Sniper2_Message_VehicleDeathIdleFromCheckpoint *pxData = static_cast<const Sniper2_Message_VehicleDeathIdleFromCheckpoint *>(pxStartMsg);

    if (pxData != NULL) {

        Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

        xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

        if (pxData->m_uDeathIdleAnimHashID != 0) {

            SetAnimHash(pxData->m_uDeathIdleAnimHashID);
            SetLeaveAnimAtEnd(true);
            SetLoopAtEnd(false);
            SetTweenData(0.0f, 0.0f, false);
            SetPlayInMovementGroup(true);
        }

        Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();

        if (pxAnimHandler != NULL) {

            pxAnimHandler->StopAllFlinches(false);
            pxAnimHandler->DisableIKSolver();
        }
    }

    return PARENT::Start(pxStartMsg);
}


// match: 0x015B55E0
Sniper2_Move_VehicleDeathSpecial::Sniper2_Move_VehicleDeathSpecial(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
    m_uSniperMoveFlags &= ~0x400;
}

// match: 0x015B5770
bool Sniper2_Move_VehicleDeathSpecial::Start(const Asura_Msg_Move *pxStartMsg)
{
    const Sniper2_Message_VehicleDeathSpecial *pxData = static_cast<const Sniper2_Message_VehicleDeathSpecial *>(pxStartMsg);

    if (pxData != NULL) {

        unsigned int uAnimHash = pxData->m_uDeathAnimHashID;

        Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

        xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

        if (uAnimHash != 0) {

            SetAnimHash(uAnimHash);
            SetLeaveAnimAtEnd(true);
            SetLoopAtEnd(false);
            SetTweenData(0.2f, 0.0f, false);
            SetPlayInMovementGroup(true);
        }

        Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = xActor.GetAnimationHandler();

        if (pxAnimHandler != NULL) {

            pxAnimHandler->StopAllFlinches(false);
            pxAnimHandler->DisableIKSolver();
        }
    }

    return PARENT::Start(pxStartMsg);
}

// match: 0x015B58C0
void Sniper2_Move_VehicleDeathSpecial::Finish()
{
    PARENT::Finish();

    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    if (xActor.GetAnimationHandler()) {

        xActor.GetAnimationHandler()->MakeRagdoll(xActor.GetCurrentPosition(), xActor.GetCurrentOrientation(), Asura_Maths::ZeroVector3, Asura_Maths::ZeroVector3);
    }
}
