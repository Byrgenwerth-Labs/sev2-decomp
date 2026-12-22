#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"
#include "Camera/Sniper2_Actor_Camera.h"
#include "Core/Asura_Maths.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Actor_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Sniper2_MoveData_Animation.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
























// match: 0x015BB760
// Sniper2_Move_Fall::Sniper2_Move_Fall
Sniper2_Move_Fall::Sniper2_Move_Fall(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_FALL;
    m_uSniperMoveFlags |= 1;
    m_eAimUsageForMove = Sniper2_ClientEntity_Actor::AIM_DIRECTION_LIMIT;
}
// match: 0x015BB940
bool Sniper2_Move_Fall::Start(const Asura_Msg_Move *pxStartMsg)
{
    unsigned int uAnimHash = 0;
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    if (xActor.IsLocalPlayer() && xActor.IsInCover(false))
    {

        xActor.SetCoverState(SNIPER2_COVER_NONE);
        uAnimHash = 0xD4A44EEA;
    }

    if (uAnimHash == 0) {

        if (!SetAnimHashIDFromMovesBlueprint(0x7E6B1855)) {

            return false;
        }

    } else {

        SetAnimHash(uAnimHash);
    }

    SetGravityIgnored(false);
    SetAnimFlags(0x10000);
    SetTweenData(0.2f, 0.1f, true);
    SetLeaveAnimAtEnd(true);
    m_pxSniper2AnimationData->RequestAnimationDuration(2.0f);

    m_eAimUsageForMove = Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET;

    if (xActor.IsPlayer()) {




        if (!xActor.IsLocalPlayer()) {

            if (!xActor.IsFalling()) {

                xActor.SetFalling(true);
                xActor.OnBeginFalling();
            }

        } else {

            if (xActor.IsProned()) {

                xActor.SetStance(SNIPER2_STAND, true);
            }

            Sniper2_Actor_Camera *pxCamera = xActor.GetActorCamera();
            if (pxCamera != NULL) {

                pxCamera->SetFallHeightOffset(-2.0f);
            }
        }
    }

    return PARENT::Start(pxStartMsg);
}
// match: 0x015BBC90
void Sniper2_Move_Fall::UpdateStates(const float fTimeStep)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    if (!xActor.IsFalling()) {

        m_uSniperMoveFlags |= 8;
    }

    PARENT::UpdateStates(fTimeStep);
}
// match: 0x015BBD40
Asura_Move *Sniper2_Move_Fall::Update()
{
    Asura_Move *pxReturn = PARENT::Update();



    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    GetParentSystem().SetCurrentMovePosition(xActor.GetCurrentPosition());
    GetParentSystem().SetCurrentMoveOrientation(xActor.GetCurrentOrientation());
    Asura_Vector_3 xVel;
    xActor.GetCurrentVelocity(xVel);
    GetParentSystem().SetCurrentMoveVelocity(xVel);

    return pxReturn;
}

// match: 0x015BC090
// Sniper2_Move_Impact::Sniper2_Move_Impact
Sniper2_Move_Impact::Sniper2_Move_Impact(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash()), m_eLandingForFallType(SNIPER2_NUM_FALL_TYPES)
{
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_FALL;
    m_uSniperMoveFlags |= 1;
    m_eAimUsageForMove = Sniper2_ClientEntity_Actor::AIM_DIRECTION_LIMIT;
}
// match: 0x015BC280
bool Sniper2_Move_Impact::ShouldStart() const
{

    const Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    return !xActor.IsFallingToDeath();
}
// match: 0x015BC300
bool Sniper2_Move_Impact::Start(const Asura_Msg_Move *pxStartMsg)
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();

    unsigned int uParamID = 0;

    if (xActor.IsCrouching()) {

        uParamID = 0xF3F71472;

    } else {

        uParamID = 0x675A9406;
    }

    Sniper2_Fall_Type eFall = xActor.GetFallType();
    uParamID += eFall;

    if (!SetAnimHashIDFromMovesBlueprint(uParamID)) {

        return false;
    }

    m_fMinHeight = Sniper2_ClientEntity_Actor::GetImpactCameraOffset(eFall);

    SetTweenData(0.1f, 0.1f, true);
    SetLeaveAnimAtEnd(true);

    return PARENT::Start(pxStartMsg);
}
// match: 0x015BC480
Asura_Move *Sniper2_Move_Impact::Update()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    if (xActor.IsLocalPlayer() && m_fMinHeight != 0.0f) {

        float fTimer = GetParametricTimer();
        float fHeight = 0.0f;
        if (fTimer > 0.5f) {

            fHeight = Asura_Maths::Lerp(m_fMinHeight, -2.0f, (fTimer - 0.5f) / 0.5f);

        } else {

            fHeight = Asura_Maths::Lerp(-2.0f, m_fMinHeight, fTimer / 0.5f);
        }

        Sniper2_Actor_Camera *pxCamera = xActor.GetActorCamera();
        if (pxCamera != NULL) {

            pxCamera->SetFallHeightOffset(fHeight);
        }
    }
    return PARENT::Update();
}
