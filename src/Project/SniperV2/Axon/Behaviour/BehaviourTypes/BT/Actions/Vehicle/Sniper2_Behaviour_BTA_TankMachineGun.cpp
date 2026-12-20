#include "Sniper2_Behaviour_BTA_TankMachineGun.h"
#include "Animation/Asura_Hierarchy.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Timers.h"
#include "Core/BrainTypes/Sniper2_Brain_Vehicle.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Entity/Locations/ShootAt/Sniper2_ServerEntity_ShootAt.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Vehicle/Tank/Sniper2_ServerVehicle_Tank.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/Sniper2_Knowledge_System_Vehicle.h"
#include "Network/Asura_GUID.h"
#include "Rendering/Asura_Font_System.h"



































// match: 0x014A1360
Sniper2_Behaviour_BTA_TankMachineGun::Sniper2_Behaviour_BTA_TankMachineGun(Sniper2_Brain_Vehicle &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_TANKMACHINEGUN, xBrain), m_xVehicleBrain(xBrain), m_pxTank(NULL), m_xMGGunPos(Asura_Maths::ZeroVector3), m_xMGGunForward(Asura_Maths::ZeroVector3), m_xMGGunUp(Asura_Maths::ZeroVector3), m_xMGGunLeft(Asura_Maths::ZeroVector3), m_xMGPivotPos(Asura_Maths::ZeroVector3), m_xMGPivotForward(Asura_Maths::ZeroVector3), m_xMGPivotLeft(Asura_Maths::ZeroVector3), m_xAimFor(Asura_Maths::ZeroVector3), m_bFiring(false), m_fFiringTimer(0.0f)
{
}



// match: 0x014A1580
bool Sniper2_Behaviour_BTA_TankMachineGun::Activate()
{
    bool bOK = Axon_Behaviour::Activate();
    m_pxTank = static_cast<Sniper2_ServerVehicle_Tank *>(GetVehicleBrain().GetOwnerVehicle());

    UpdateMarkerPointsData();

    Asura_Matrix_3x3 xOri;
    if (m_pxTank->GetMarkerLocationFromHash(0x2BFA215D, &m_xMGPivotPos, &xOri, true, -1, true)) {
        Asura_Vector_3 xAimDir(xOri.e13, xOri.e23, xOri.e33);
        xAimDir = m_xMGPivotPos + xAimDir;
        m_pxTank->SetMGAimDirection(xAimDir);
    }

    return bOK;
}










// match: 0x014A17B0
bool Sniper2_Behaviour_BTA_TankMachineGun::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_TANKMACHINEGUN) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}


// match: 0x014A1830
void Sniper2_Behaviour_BTA_TankMachineGun::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_FindPositionBehindNode::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}


// match: 0x014A1960
void Sniper2_Behaviour_BTA_TankMachineGun::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}


// match: 0x014A19D0
void Sniper2_Behaviour_BTA_TankMachineGun::PerFrameUpdate(const float fTimeslice)
{
    UpdateMarkerPointsData();

    if (GetVehicleBrain().GetBestMGKnowledge() && GetVehicleBrain().GetBestMGKnowledge()->GetGuid() != ASURA_GUID_UNREGISTERED) {
        if (IsThreatInFrontOfTank()) {
            bool bShouldAim = CalculateAimPoint();
            if (bShouldAim) {
                if (MGIsPointingAtTarget()) {
                    ShootMG();
                }
            }
        } else {
            m_xAimFor = m_xMGGunPos + m_xMGGunForward;
            if (m_pxTank != NULL) {
                m_pxTank->SetMGAimDirection(m_xMGPivotForward);
            }
        }
    }
}













// match: 0x014A1B10
bool Sniper2_Behaviour_BTA_TankMachineGun::IsThreatInFrontOfTank()
{
    if (GetVehicleBrain().GetMGBodyShootAtGuid() != ASURA_GUID_UNREGISTERED) {
        return true;
    }

    if (GetVehicleBrain().GetBestMGKnowledge()) {
        Asura_ServerEntity_PhysicalObject *pxThreat = Asura_ServerEntity_PhysicalObject::FindEntity(GetVehicleBrain().GetBestMGKnowledge()->GetGuid());
        if (pxThreat != NULL) {
            return GetVehicleBrain().GetKnowledgeSystem()->IsMGThreatInBodyFOV();
        }
    }

    return false;
}






// match: 0x014A1BE0
void Sniper2_Behaviour_BTA_TankMachineGun::Update(const float fTimeslice)
{
}


// match: 0x014A1C20
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Behaviour_BTA_TankMachineGun::UpdateMarkerPointsData()
{
    m_pxTank = static_cast<Sniper2_ServerVehicle_Tank *>(GetVehicleBrain().GetOwnerVehicle());
    if (m_pxTank != NULL) {
        Asura_Matrix_3x3 xMuzzleOri;
        Asura_Matrix_3x3 xTurretPivotOri;

        if (m_pxTank->GetMarkerLocationFromHash(0x3AF3ADEB, &m_xMGGunPos, &xMuzzleOri, true, -1, true)) {
            m_xMGGunForward = xMuzzleOri.GetColumn2();
            m_xMGGunUp = xMuzzleOri.GetColumn1();
            m_xMGGunLeft = xMuzzleOri.GetColumn0();
        }

        if (m_pxTank->GetMarkerLocationFromHash(0x2BFA215D, &m_xMGPivotPos, &xTurretPivotOri, true, -1, true)) {
            m_xMGPivotForward = Asura_Vector_3(xTurretPivotOri.e13, xTurretPivotOri.e23, xTurretPivotOri.e33);
            m_xMGPivotLeft = Asura_Vector_3(xTurretPivotOri.e11, xTurretPivotOri.e21, xTurretPivotOri.e31);
        }
    }
}






// match: 0x014A1E90
bool Sniper2_Behaviour_BTA_TankMachineGun::MGIsPointingAtTarget()
{
    Asura_Vector_3 xGunForward(m_xMGGunForward);
    Asura_Vector_3 xDirection = m_xAimFor - m_xMGGunPos;
    xGunForward.Normalise();
    xDirection.Normalise();

    if (xGunForward.ApproximatelyEquals(xDirection, 0.02f)) {
        return true;
    } else {
        if (GetVehicleBrain().GetTurretShootAtGuid() != ASURA_GUID_UNREGISTERED) {
            Sniper2_ServerEntity_ShootAt *pxShootAt = Sniper2_ServerEntity_ShootAt::FindEntity(GetVehicleBrain().GetTurretShootAtGuid());
            if (pxShootAt != NULL) {
                if (!pxShootAt->GetShootAtPlayer() && !pxShootAt->GetShouldShootAtLinkedEntity()) {
                    return false;
                }
            }
        }

        if (GetVehicleBrain().GetBestTurretKnowledge() && GetVehicleBrain().GetBestTurretKnowledge()->m_uStateInformation == 1) {
            Sniper2_ServerEntity_Actor *pxTargetActor = Sniper2_ServerEntity_Actor::FindEntity(GetVehicleBrain().GetBestTurretKnowledge()->GetGuid());
            if (pxTargetActor == NULL) {
                return false;
            } else {
                Asura_Vector_3 xEyes;
                pxTargetActor->GetEyesPosition(xEyes, true);
                xDirection = xEyes - m_xMGGunPos;
                xDirection.Normalise();
                if (xGunForward.ApproximatelyEquals(xDirection, 0.02f)) {
                    return true;
                }
            }
        }
    }

    return false;
}




















// match: 0x014A21D0
void Sniper2_Behaviour_BTA_TankMachineGun::ShootMG()
{
    if (m_pxTank != NULL) {
        Sniper2_InventoryWeapon_RangedWeapon *pxGun = m_pxTank->GetSecondaryGun();
        if (pxGun != NULL) {
            if (pxGun->IsIdling(true)) {
                if (m_bFiring) {
                    m_fFiringTimer = Asura_Random::GetFloat(GetVehicleBrain().GetBurstFireMinPause(), GetVehicleBrain().GetBurstFireMaxPause());
                    m_bFiring = false;
                }
                m_fFiringTimer -= Asura_Timers::GetGameTimeSlice();
                if (m_fFiringTimer <= 0.0f) {
                    pxGun->RequestBeginUsage(3, 0);
                }
            } else {
                m_bFiring = true;
            }
        }
    }
}












// match: 0x014A2320
bool Sniper2_Behaviour_BTA_TankMachineGun::CalculateAimPoint()
{
    if (GetVehicleBrain().GetMGBodyShootAtGuid() != ASURA_GUID_UNREGISTERED) {
        Sniper2_ServerEntity_ShootAt *pxShootAt = Sniper2_ServerEntity_ShootAt::FindEntity(GetVehicleBrain().GetMGBodyShootAtGuid());
        if (pxShootAt != NULL) {
            if (!pxShootAt->GetShootAtPlayer() && !pxShootAt->GetShouldShootAtLinkedEntity()) {
                m_xAimFor = pxShootAt->GetPosition();
                if (m_pxTank != NULL) {
                    Asura_Vector_3 xAimDir = m_xAimFor - m_xMGPivotPos;
                    m_pxTank->SetMGAimDirection(xAimDir);
                    return true;
                }
            }
        }
    }

    if (GetVehicleBrain().GetBestMGKnowledge() && GetVehicleBrain().GetBestMGKnowledge()->m_uStateInformation == 1) {
        Sniper2_ServerEntity_PhysicalObject *pxTarget = Sniper2_ServerEntity_PhysicalObject::FindEntity(GetVehicleBrain().GetBestMGKnowledge()->GetGuid());
        if (pxTarget != NULL) {
            if (pxTarget->GetClassification() == SNIPER2_ENTITYCLASS_ACTOR) {
                Sniper2_ServerEntity_Actor *pxTargetActor = static_cast<Sniper2_ServerEntity_Actor *>(pxTarget);
                if (pxTargetActor != NULL) {
                    pxTargetActor->GetChestPosition(m_xAimFor, true);
                }
            } else {
                m_xAimFor = pxTarget->GetPosition();
            }
        } else {
            m_xAimFor = m_xMGPivotPos + m_xMGPivotForward;
        }

        if (m_pxTank != NULL) {
            Asura_Vector_3 xAimDir = m_xAimFor - m_xMGPivotPos;
            m_pxTank->SetMGAimDirection(xAimDir);
            return true;
        }
    }

    return false;
}






















// match: 0x014A2620
void Sniper2_Behaviour_BTA_TankMachineGun::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 2u, "A: Tank Machine Gun");
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
    Asura_DebugLineRender::AddArrow(m_xMGGunPos, m_xMGGunPos + m_xMGGunForward * 10.0f, 0xFFFFFF00, 0.125f, 0.0f);
    Asura_DebugLineRender::AddArrow(m_xMGPivotPos, m_xMGPivotPos + m_xMGPivotForward * 10.0f, 0xFFFF00FF, 0.125f, 0.0f);
    Asura_DebugLineRender::AddSphere(m_xMGPivotPos, 0.25f, 0xFFFFFFFF, 4, 4);
}
