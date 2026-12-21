#include "Sniper2_Behaviour_BTA_CarTurret.h"
#include "Animation/Asura_Hierarchy.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Vehicle/Sniper2_BehaviourParams_BTA_CarTurret.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Core/BrainTypes/Sniper2_Brain_Vehicle.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Locations/ShootAt/Sniper2_ServerEntity_ShootAt.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Vehicle/ArmouredCar/Sniper2_ServerVehicle_ArmouredCar.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/Sniper2_Knowledge_System_Vehicle.h"
#include "Network/Asura_GUID.h"
#include "Network/Asura_Message.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/SNIPER2_ENTITY_EVENT.h"
#include "Rendering/Asura_Font_System.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"





// data: 0x01A327A4
static float dbg_fAimTimeout = 3.0f;


















// match: 0x0149F530
Sniper2_Behaviour_BTA_CarTurret::Sniper2_Behaviour_BTA_CarTurret(Sniper2_Brain_Vehicle &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_CARTURRET, xBrain), m_xVehicleBrain(xBrain), m_pxCar(NULL), m_xTankGunPos(Asura_Maths::ZeroVector3), m_xTankGunForward(Asura_Maths::ZeroVector3), m_xTankGunUp(Asura_Maths::ZeroVector3), m_xTurretPivotPos(Asura_Maths::ZeroVector3), m_xTurretPivotForward(Asura_Maths::ZeroVector3), m_xTurretPivotLeft(Asura_Maths::ZeroVector3), m_xAimFor(Asura_Maths::ZeroVector3), m_fTime(0.0f), m_bOnlyFireOnMessage(false), m_bShouldAim(false), m_bEventFired(false), m_bMGFiring(false), m_fMGFiringTimer(0.0f)
{

}


// match: 0x0149F770
bool Sniper2_Behaviour_BTA_CarTurret::Activate()
{
    bool bOK = Axon_Behaviour::Activate();

    m_pxCar = static_cast<Sniper2_ServerVehicle_ArmouredCar *>(GetVehicleBrain().GetOwnerVehicle());

    const Axon_BehaviourParams &xParams = GetParams();

    if (xParams.IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTA_CARTURRET)) {

        const Sniper2_BehaviourParams_BTA_CarTurret &xTTParams = static_cast<const Sniper2_BehaviourParams_BTA_CarTurret &>(xParams);

        m_bOnlyFireOnMessage = xTTParams.m_bOnlyFireOnMessage;
    }

    m_bShouldAim = false;
    m_bEventFired = false;

    Asura_Matrix_3x3 xOri;

    if (m_pxCar->GetMarkerLocationFromHash(0x11147152, &m_xTurretPivotPos, &xOri, true, -1, true)) {

        Asura_Vector_3 xAimDir(xOri.e13, xOri.e23, xOri.e33);

        xAimDir = m_xTurretPivotPos + xAimDir;

        m_pxCar->SetTurretAimDirection(xAimDir);
    }

    return bOK;
}


// match: 0x0149FA10
bool Sniper2_Behaviour_BTA_CarTurret::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_CARTURRET) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}


// match: 0x0149FA90
void Sniper2_Behaviour_BTA_CarTurret::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_FindPositionBehindNode::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 2) {

        bool bDummy;
        xStream >> m_bOnlyFireOnMessage;
        xStream >> bDummy;
    }
    else if (uVersion == 3) {

        xStream >> m_bOnlyFireOnMessage;
    }
}


// match: 0x0149FC20
void Sniper2_Behaviour_BTA_CarTurret::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_bOnlyFireOnMessage;
}

// match: 0x0149FCA0
void Sniper2_Behaviour_BTA_CarTurret::PerFrameUpdate(const float fTimeslice)
{
    CheckForTargetChange();

    UpdateMarkerPointsData();

    if (!m_bOnlyFireOnMessage) {

        if (GetVehicleBrain().GetBestTurretKnowledge() && GetVehicleBrain().GetBestTurretKnowledge()->GetGuid() != ASURA_GUID_UNREGISTERED) {


            m_bShouldAim = CalculateAimPoint();

            if (m_bShouldAim) {

                AimAtTarget();

                if (IsTurretPointingAtTarget()) {

                    if (IsTankGunPointingAtTarget()) {

                        FireShot();
                    }
                }
            }
        }
        else {


            ReturnTurretToCentre();
        }
    }
    else {


        m_bShouldAim = CalculateAimPoint();

        if (m_bShouldAim) {

            AimAtTarget();
        }
        else {

            ReturnTurretToCentre();
        }
    }

    if (m_pxCar != NULL) {

        m_pxCar->SetAimDirection(m_xTankGunForward);
    }

    if (m_bShouldAim) {

        if (IsTurretPointingAtTarget() && IsTankGunPointingAtTarget()) {

            if (!m_bEventFired) {

                if (m_pxCar != NULL) {

                    m_pxCar->SendMessagesForEvent(SNIPER2_ENTITY_EVENT_TANK_TURRETIS_POINTING_AT_THREAT);
                    m_bEventFired = true;
                    GetVehicleBrain().GetKnowledgeSystem()->SetTargetChanged(false);
                }
            }
        }
    }
}


// match: 0x0149FF90
void Sniper2_Behaviour_BTA_CarTurret::CheckForTargetChange()
{
    if (m_bEventFired) {

        if (GetVehicleBrain().GetKnowledgeSystem()->GetTargetChanged()) {

            m_bEventFired = false;
            GetVehicleBrain().GetKnowledgeSystem()->SetTargetChanged(false);
        }
    }
}


// match: 0x014A0080
bool Sniper2_Behaviour_BTA_CarTurret::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case SNIPER2_MSGID_FIRE_TANK_GUN:
    {

        FireShot();

        return true;

        break;
    }
    default:

        return Axon_Behaviour::HandleMessage(pxMessage);
    }

}


// match: 0x014A0110
void Sniper2_Behaviour_BTA_CarTurret::FireShot()
{
    if (m_pxCar != NULL) {

        Sniper2_InventoryWeapon_RangedWeapon *pxGun = m_pxCar->GetMainGun();
        if (pxGun != NULL) {

            if (pxGun->IsIdling(true)) {

                pxGun->RequestBeginUsage(Sniper2_InventoryWeapon_RangedWeapon::UT_N_BULLET_BURST_PRIMARY, Sniper2_Inventory_Item::TT_NONE);
            }
        }

        pxGun = NULL;
        pxGun = m_pxCar->GetSecondaryGun();

        if (pxGun != NULL) {

            if (pxGun->IsIdling(true)) {

                if (m_bMGFiring) {

                    m_fMGFiringTimer = Asura_Random::GetFloat(GetVehicleBrain().GetBurstFireMinPause(), GetVehicleBrain().GetBurstFireMaxPause());
                    m_bMGFiring = false;
                }

                m_fMGFiringTimer -= Asura_Timers::GetGameTimeSlice();

                if (0.0f >= m_fMGFiringTimer) {

                    pxGun->RequestBeginUsage(Sniper2_InventoryWeapon_RangedWeapon::UT_N_BULLET_BURST_PRIMARY, Sniper2_Inventory_Item::TT_NONE);
                }
            }
            else {

                m_bMGFiring = true;
            }
        }
    }
}


// match: 0x014A0320
void Sniper2_Behaviour_BTA_CarTurret::Update(const float fTimeslice)
{

}

// match: 0x014A0360
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Behaviour_BTA_CarTurret::UpdateMarkerPointsData()
{
    m_pxCar = static_cast<Sniper2_ServerVehicle_ArmouredCar *>(GetVehicleBrain().GetOwnerVehicle());

    if (m_pxCar != NULL) {

        Asura_Matrix_3x3 xMuzzleOri;
        Asura_Matrix_3x3 xTurretPivotOri;

        if (m_pxCar->GetMarkerLocationFromHash(0xACC75FA6, &m_xTankGunPos, &xMuzzleOri, true, -1, true)) {

            m_xTankGunForward = xMuzzleOri.GetColumn2();
            m_xTankGunUp = xMuzzleOri.GetColumn1();
        }

        if (m_pxCar->GetMarkerLocationFromHash(0x11147152, &m_xTurretPivotPos, &xTurretPivotOri, true, -1, true)) {

            m_xTurretPivotForward = Asura_Vector_3(xTurretPivotOri.e13, xTurretPivotOri.e23, xTurretPivotOri.e33);
            m_xTurretPivotLeft = Asura_Vector_3(xTurretPivotOri.e11, xTurretPivotOri.e21, xTurretPivotOri.e31);
        }
    }
}


// match: 0x014A05B0
bool Sniper2_Behaviour_BTA_CarTurret::IsTurretPointingAtTarget()
{
    Asura_Vector_3 xGunForward(m_xTankGunForward);
    xGunForward.y = 0.0f;

    Asura_Vector_3 xDirection = m_xAimFor - m_xTurretPivotPos;
    xDirection.y = 0.0f;

    xGunForward.Normalise();
    xDirection.Normalise();

    if (xGunForward.ApproximatelyEquals(xDirection, 0.002f)) {

        return true;
    }
    else {

        return false;
    }
}


// match: 0x014A0790
bool Sniper2_Behaviour_BTA_CarTurret::IsTankGunPointingAtTarget()
{
    Asura_Vector_3 xGunForward(m_xTankGunForward);

    Asura_Vector_3 xDirection = m_xAimFor - m_xTankGunPos;

    xGunForward.Normalise();
    xDirection.Normalise();

    if (xGunForward.ApproximatelyEquals(xDirection, 0.02f)) {

        return true;
    }
    else {

        if (GetVehicleBrain().GetTurretShootAtGuid() != ASURA_GUID_UNREGISTERED) {

            Sniper2_ServerEntity_ShootAt *pxShootAt = Sniper2_ServerEntity_ShootAt::FindEntity(GetVehicleBrain().GetTurretShootAtGuid());

            if (pxShootAt != NULL) {

                if (!pxShootAt->GetShootAtPlayer() && !pxShootAt->GetShouldShootAtLinkedEntity()) {

                    return false;
                }
            }
        }

        if (GetVehicleBrain().GetBestTurretKnowledge() && GetVehicleBrain().GetBestTurretKnowledge()->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_CURRENT) {

            Sniper2_ServerEntity_Actor *pxTargetActor = Sniper2_ServerEntity_Actor::FindEntity(GetVehicleBrain().GetBestTurretKnowledge()->GetGuid());

            if (pxTargetActor == NULL) {

                return false;
            }
            else {

                Asura_Vector_3 xEyes;

                pxTargetActor->GetEyesPosition(xEyes, true);


                xDirection = xEyes - m_xTankGunPos;
                xDirection.Normalise();

                if (xGunForward.ApproximatelyEquals(xDirection, 0.02f)) {

                    return true;
                }
            }
        }
    }

    return false;
}


// match: 0x014A0A70
bool Sniper2_Behaviour_BTA_CarTurret::CalculateAimPoint()
{
    if (GetVehicleBrain().GetTurretShootAtGuid() != ASURA_GUID_UNREGISTERED) {

        Sniper2_ServerEntity_ShootAt *pxShootAt = Sniper2_ServerEntity_ShootAt::FindEntity(GetVehicleBrain().GetTurretShootAtGuid());

        if (pxShootAt != NULL) {

            if (!pxShootAt->GetShootAtPlayer() && !pxShootAt->GetShouldShootAtLinkedEntity()) {

                m_xAimFor = pxShootAt->GetPosition();
                if (m_pxCar != NULL) {

                    Asura_Vector_3 xAimDir = m_xAimFor - m_xTurretPivotPos;
                    m_pxCar->SetTurretAimDirection(xAimDir);
                }
                return true;
            }
        }
    }

    if (GetVehicleBrain().GetBestTurretKnowledge() && GetVehicleBrain().GetBestTurretKnowledge()->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_CURRENT) {


        Sniper2_ServerEntity_PhysicalObject *pxTarget = Sniper2_ServerEntity_PhysicalObject::FindEntity(GetVehicleBrain().GetBestTurretKnowledge()->GetGuid());

        if (pxTarget != NULL) {

            if (pxTarget->GetClassification() == SNIPER2_ENTITYCLASS_ACTOR) {

                m_xAimFor = GetVehicleBrain().GetBestTurretKnowledge()->m_xPosition;
            }
            else if (pxTarget->GetClassification() == SNIPER2_ENTITYCLASS_TANK) {

                Sniper2_ServerVehicle_ArmouredCar *pxTargetTank = static_cast<Sniper2_ServerVehicle_ArmouredCar *>(pxTarget);

                if (pxTargetTank != NULL) {

                    pxTargetTank->GetTurretPivotPosition(m_xAimFor);
                }
            }
            else {

                m_xAimFor = pxTarget->GetPosition();
            }

            if (m_pxCar != NULL) {

                Asura_Vector_3 xAimDir = m_xAimFor - m_xTurretPivotPos;
                m_pxCar->SetTurretAimDirection(xAimDir);
                return true;
            }
        }

        if (m_pxCar != NULL) {

            Asura_Vector_3 xAimDir = m_xAimFor - m_xTurretPivotPos;
            m_pxCar->SetTurretAimDirection(xAimDir);
            return true;
        }
    }

    return false;
}


// match: 0x014A0DE0
void Sniper2_Behaviour_BTA_CarTurret::AimAtTarget()
{
    if (m_pxCar != NULL) {

        Asura_Vector_3 xDirToAimPoint = m_xAimFor - m_xTurretPivotPos;
        float fDistOrigToPlane = 0.0f;
        float fDistToPlane = 0.0f;



        xDirToAimPoint.Normalise();

        fDistOrigToPlane = m_xTurretPivotLeft * m_xTurretPivotPos;

        fDistToPlane = fDistOrigToPlane - m_xTurretPivotLeft * m_xAimFor;

        bool bIsToTheLeft;
        if (0.0f >= fDistToPlane) {
            bIsToTheLeft = false;
        } else {
            bIsToTheLeft = true;
        }

        Asura_Vector_3 xTempCannonForwards(m_xTurretPivotForward);
        xTempCannonForwards.y = 0.0f;
        xDirToAimPoint.y = 0.0f;


        xTempCannonForwards.Normalise();
        xDirToAimPoint.Normalise();


        float fCosOfAngleToAimTo = xTempCannonForwards * xDirToAimPoint;


        m_fTime = Asura_Maths::ArcCosine(fCosOfAngleToAimTo) / Asura_Maths::Deg180;

        m_pxCar->SetTimeToPlayTurretAnimUntil(m_fTime);
        m_pxCar->SetTurretAnimDirectionIsLeft(bIsToTheLeft);
    }
}


// match: 0x014A1110
void Sniper2_Behaviour_BTA_CarTurret::ReturnTurretToCentre()
{
    if (m_pxCar != NULL) {

        m_pxCar->SetTimeToPlayTurretAnimUntil(0.0f);
        m_pxCar->SetTurretAnimDirectionIsLeft(true);
        m_pxCar->SetTurretAimDirection(m_xTurretPivotForward);
    }
}



// match: 0x014A11A0
void Sniper2_Behaviour_BTA_CarTurret::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);


    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 2u, "A: Car Turret");
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;

    Asura_DebugLineRender::AddArrow(m_xTankGunPos, m_xTankGunPos + m_xTankGunForward * 10.0f, 0xFFFFFF00, 0.125f, 0.0f);
    Asura_DebugLineRender::AddArrow(m_xTurretPivotPos, m_xTurretPivotPos + m_xTurretPivotForward * 10.0f, 0xFFFF00FF, 0.125f, 0.0f);

    Asura_DebugLineRender::AddSphere(m_xTurretPivotPos, 0.25f, 0xFFFFFFFF, 4, 4);
}
