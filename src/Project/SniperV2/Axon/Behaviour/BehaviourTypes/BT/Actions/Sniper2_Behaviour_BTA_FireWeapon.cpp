#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_FireWeapon.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_ReloadWeapon.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_FireWeapon.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Maths.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/PhysicalObject/Actor/Sniper2_Actor_BrainInterface.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Render.h"

// data: 0x01A31ED0
static float dbg_fTimeBetweenRifleShots = 2.0f;
// data: 0x01A31ED4
static float dbg_fTimeDelayToAllowWeaponAim = 1.0f;
// data: 0x01A31ED8
static float dbg_fSMGMinBurstFireTime = 0.5f;
// data: 0x01A31EDC
static float dbg_fSMGMaxBurstFireTime = 1.5f;

// data: 0x01A31EE0
static const char *s_aszStateStrings[4] = {
    "UPDATE_STATE_UNSET",
    "UPDATE_STATE_IDLE",
    "UPDATE_STATE_RELOADING",
    "UPDATE_STATE_FIREING"
};




























// match: 0x01488380
Sniper2_Behaviour_BTA_FireWeapon::Sniper2_Behaviour_BTA_FireWeapon(Axon_Brain &xBrain)
    : Axon_Behaviour_BTA_Base(SNIPER2_BEHAVIOUR_TYPE_BTA_FIREWEAPON, xBrain), m_uTargetGuid(ASURA_GUID_UNREGISTERED), m_bWeaponFiring(false), m_bExitOnReload(false), m_fShotDelayTimer(0.0f), m_bHasPlayedGlintEffect(false), m_bEndUseRequested(false), m_bWasAimingOnEntry(false), m_eUpdateState(UPDATE_STATE_IDLE), m_fWeaponIdleTime(0.0f)
{
}
// match: 0x01488520
bool Sniper2_Behaviour_BTA_FireWeapon::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_FIREWEAPON) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x014885A0
// stop: relocation CRC: bytes identical, one more label-producing construct than the original (match.exe: $LN base -1, our $LN12..$LN15 vs the target's $LN11..$LN14)
bool Sniper2_Behaviour_BTA_FireWeapon::Activate() {
    bool bOk = Axon_Behaviour::Activate();

    if (bOk)
    {
        const Axon_BehaviourParams &xParams = GetParams();
        if (xParams.IsBaseOrDerivativeOf(SNIPER2_BEHAVIOUR_TYPE_BTA_FIREWEAPON))
        {
            const Sniper2_BehaviourParams_BTA_FireWeapon &xFWParams = static_cast<const Sniper2_BehaviourParams_BTA_FireWeapon &>(xParams);

            Asura_Any_Type xAnyType;
            Asura_GuidAndUserData xGuidAndType;
            if (xFWParams.m_xTargetValue.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty))
            {
                if (xAnyType.CopyTo<Asura_GuidAndUserData>(xGuidAndType))
                {
                    m_uTargetGuid = xGuidAndType.m_uGuid;
                }
            }

            m_bExitOnReload = xFWParams.m_bExitOnReload;
        }
        else
        {
            m_uTargetGuid = GetProjectBrain().GetBestTargetGuid();
        }
    }

    if (!bOk)
    {
        SetInError(true);
        SetFinished(true);
    }
    else
    {
        m_bWasAimingOnEntry = GetProjectBrain().GetActor().IsAiming();
        if (!m_bWasAimingOnEntry)
        {
            GetProjectBrain().GetActor().SetAiming(true);

            m_fWeaponIdleTime = dbg_fTimeDelayToAllowWeaponAim;
        }
        else
        {
            m_fWeaponIdleTime = 0.0f;
        }
    }

    m_bWeaponFiring = false;
    m_eUpdateState = UPDATE_STATE_IDLE;
    m_fShotDelayTimer = 0.0f;
    m_bHasPlayedGlintEffect = false;
    m_bEndUseRequested = false;

    return bOk;
}





// match: 0x014888C0
void Sniper2_Behaviour_BTA_FireWeapon::Deactivate()
{
    Sniper2_Behaviour_BTA_ReloadWeapon *pxReload = static_cast<Sniper2_Behaviour_BTA_ReloadWeapon *>(Axon_Behaviour::GetChildWithType(this, SNIPER2_BEHAVIOUR_TYPE_BTA_RELOADWEAPON, false));
    if (pxReload != NULL)
    {
        DestroyChildWithType(SNIPER2_BEHAVIOUR_TYPE_BTA_RELOADWEAPON, true, false);
    }

    GetProjectBrain().GetActor().SetAiming(m_bWasAimingOnEntry);

    if (GetProjectBrain().GetActor().IsDead() && m_bWeaponFiring)
    {
        Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = GetProjectBrain().GetActor().GetCurrentWeapon();
        if (pxCurrentWeapon != NULL)
        {
            pxCurrentWeapon->RequestEndUsage(false, 0u);
        }
    }

    Axon_Behaviour::Deactivate();
}




// match: 0x01488A30
bool Sniper2_Behaviour_BTA_FireWeapon::CanTerminate() const
{
    return !m_bWeaponFiring || GetProjectBrain().IsReactingToGrenade();
}
// match: 0x01488B10
void Sniper2_Behaviour_BTA_FireWeapon::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_FireWeapon::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 2u)
    {
        xStream >> m_uTargetGuid;
        xStream >> m_bExitOnReload;
    }
    else
    {
        Axon_MetaValue xTargetValue;
        xTargetValue.ReadFromChunkStream(xStream);
        Asura_Any_Type xAnyType;
        Asura_GuidAndUserData xGuidAndType;
        if (xTargetValue.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_GuidAndUserData>(xGuidAndType))
        {
            m_uTargetGuid = xGuidAndType.m_uGuid;
        }
        else
        {
            m_uTargetGuid = GetProjectBrain().GetBestTargetGuid();
        }

        xStream >> m_uTargetGuid;
    }
}

// match: 0x01488D80
void Sniper2_Behaviour_BTA_FireWeapon::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_uTargetGuid;
    xStream << m_bExitOnReload;
}
// match: 0x01488E10
void Sniper2_Behaviour_BTA_FireWeapon::PerFrameUpdate(const float fTimeslice)
{
    const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = GetProjectBrain().GetActor().GetCurrentWeapon();
    const Asura_ServerEntity_PhysicalObject *pxPhysicalObjectTarget = Asura_ServerEntity_PhysicalObject::FindEntity(m_uTargetGuid);

    if (pxPhysicalObjectTarget != NULL)
    {
        if (pxPhysicalObjectTarget->IsDead())
        {
            bool bExitOnDead = true;
            const Axon_BehaviourParams &xParams = GetParams();
            if (xParams.IsBaseOrDerivativeOf(SNIPER2_BEHAVIOUR_TYPE_BTA_FIREWEAPON))
            {
                const Sniper2_BehaviourParams_BTA_FireWeapon &xFWParams = static_cast<const Sniper2_BehaviourParams_BTA_FireWeapon &>(xParams);
                bExitOnDead = xFWParams.m_bExitOnTargetDead;
            }
            if (bExitOnDead)
            {
                SetInError(true);
                SetFinished(true);
            }
        }
    }

    if (pxCurrentWeapon == NULL)
    {
        m_bWeaponFiring = false;
        SetInError(true);
        SetFinished(true);
    }

    if (NeedToReload())
    {
        if (IsWeaponIdle())
        {
            m_bWeaponFiring = false;
            SwitchToState(UPDATE_STATE_RELOADING);
        }
    }

    switch (m_eUpdateState)
    {
    case UPDATE_STATE_IDLE:
        m_fWeaponIdleTime -= fTimeslice;
        if (0.0f > m_fWeaponIdleTime)
        {
            if (CheckFire())
            {
                SwitchToState(UPDATE_STATE_FIRING);
            }
        }
        break;
    case UPDATE_STATE_RELOADING:
        {
            Sniper2_Behaviour_BTA_ReloadWeapon *pxReloadBTA = static_cast<Sniper2_Behaviour_BTA_ReloadWeapon *>(Axon_Behaviour::GetChildWithType(this, SNIPER2_BEHAVIOUR_TYPE_BTA_RELOADWEAPON, false));
            if (pxReloadBTA != NULL)
            {
                if (pxReloadBTA->IsFinished())
                {
                    DestroyChildWithType(SNIPER2_BEHAVIOUR_TYPE_BTA_RELOADWEAPON, true, false);
                    if (pxCurrentWeapon != NULL && pxCurrentWeapon->GetWeaponSlot() == 0)
                    {
                        m_fWeaponIdleTime = dbg_fTimeBetweenRifleShots;
                    }
                    else
                    {
                        m_fWeaponIdleTime = 0.0f;
                    }
                    SwitchToState(UPDATE_STATE_IDLE);
                }
            }
            else
            {
                pxReloadBTA = static_cast<Sniper2_Behaviour_BTA_ReloadWeapon *>(CreateChildWithType(SNIPER2_BEHAVIOUR_TYPE_BTA_RELOADWEAPON, NULL, true));
                if (pxReloadBTA == NULL)
                {
                    SetFinished(true);
                    SetInError(true);
                    SwitchToState(UPDATE_STATE_IDLE);
                }
            }
        }
        break;
    case UPDATE_STATE_FIRING:
        DoFireing(fTimeslice);
        break;
    default:
        m_bWeaponFiring = false;
        SetFinished(true);
        SetInError(false);
        break;
    }

    Axon_Behaviour::PerFrameUpdate(fTimeslice);
}


















// match: 0x01489200
// stop: incomplete: ours 119 bytes to the target's 133; the target reads the assignment's destination into the switch selector before the store (switch (m_eUpdateState = eNextState) emits only the store) and tables three dispatch jumps
void Sniper2_Behaviour_BTA_FireWeapon::SwitchToState(Sniper2_Behaviour_BTA_FireWeapon::WeaponUpdateState eNextState)
{
    switch (m_eUpdateState = eNextState)
    {
    case UPDATE_STATE_UNSET:
    case UPDATE_STATE_IDLE:
    case UPDATE_STATE_FIRING:
        break;
    case UPDATE_STATE_RELOADING:
        if (m_bExitOnReload)
        {
            SwitchToState(UPDATE_STATE_IDLE);
            SetFinished(true);
        }
        break;
    }
}









































// match: 0x014892B0
// stop: incomplete: ours 962 bytes to the target's 974; the target's early exits join an inner label (+0x128) where ours reach the function end, so the tail after the guard block is structured differently
void Sniper2_Behaviour_BTA_FireWeapon::DoFireing(const float fTimeslice)
{
    Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = GetProjectBrain().GetActor().GetCurrentWeapon();
    const Asura_ServerEntity_PhysicalObject *pxPhysicalObjectTarget = Asura_ServerEntity_PhysicalObject::FindEntity(m_uTargetGuid);

    if (IsWeaponIdle() && !m_bWeaponFiring)
    {
        if (CheckFire())
        {
            if (pxCurrentWeapon != NULL)
            {
                if (pxCurrentWeapon->GetWeaponType() == SNIPER2_WT_RIFLE && !m_bHasPlayedGlintEffect)
                {
                    if (Sniper2_Settings::IsGlintEnabled())
                    {
                        GetProjectBrain().SniperDoGlint();
                        m_fShotDelayTimer = Sniper2_Settings::GetDifficultyGlintDelay();
                    }
                    m_bHasPlayedGlintEffect = true;
                }
                else
                {
                    if (m_fShotDelayTimer > 0.0f)
                    {
                        m_fShotDelayTimer -= fTimeslice;
                    }
                    else
                    {
                        Shoot();
                    }
                }

                SwitchToState(UPDATE_STATE_IDLE);
                return;
            }

            if (m_bWeaponFiring)
            {
                if (IsWeaponIdle())
                {
                    m_bWeaponFiring = false;

                    if (GetProjectBrain().GetActor().IsAISniper() && pxCurrentWeapon != NULL)
                    {
                        if (pxCurrentWeapon->GetWeaponSlot() == 0)
                        {
                            if (GetProjectBrain().HasForcedTarget())
                            {
                                if (GetProjectBrain().IsForcedTargetAnActor())
                                {
                                    GetProjectBrain().DecrementNumInitialMisses();
                                    GetProjectBrain().DecrementNumShotsBeforeRelocate();
                                }
                                m_fWeaponIdleTime = GetProjectBrain().GetSniperTimeDelayBetweenShots();

                                float fDistanceToTarget = 50.0f;
                                if (pxPhysicalObjectTarget != NULL)
                                {
                                    fDistanceToTarget = (pxPhysicalObjectTarget->GetPosition() - GetProjectBrain().GetActor().GetPosition()).Magnitude();
                                }

                                float fMinBurstPauseTime = 1.0f;
                                float fMaxBurstPauseTime = 2.0f;
                                if (pxCurrentWeapon->GetWeaponType() == SNIPER2_WT_MG)
                                {
                                    GetProjectBrain().GetBurstFireTurretMinAndMaxPause(fMinBurstPauseTime, fMaxBurstPauseTime, fDistanceToTarget);
                                }
                                else
                                {
                                    GetProjectBrain().GetBurstFireMinAndMaxPause(fMinBurstPauseTime, fMaxBurstPauseTime, fDistanceToTarget);
                                }
                                m_fWeaponIdleTime = Asura_Random::GetFloat(fMinBurstPauseTime, fMaxBurstPauseTime);
                                SwitchToState(UPDATE_STATE_IDLE);
                                return;
                            }

                            if (!m_bEndUseRequested)
                            {
                                if (IsFriendlyInFieldOfFire() && pxCurrentWeapon != NULL)
                                {
                                    pxCurrentWeapon->RequestEndUsage(false, 0u);
                                    m_bEndUseRequested = true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

// match: 0x01489860
bool Sniper2_Behaviour_BTA_FireWeapon::IsWeaponIdle() const
{
    const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = GetProjectBrain().GetActor().GetCurrentWeapon();
    return pxCurrentWeapon != NULL && pxCurrentWeapon->IsIdling(true);
}

// match: 0x01489930
bool Sniper2_Behaviour_BTA_FireWeapon::CheckFire() const
{
    if (GetAmmoCount() == 0.0f)
    {
        return false;
    }
    if (IsFriendlyInFieldOfFire())
    {
        return false;
    }

    const Asura_ServerEntity_PhysicalObject *pxPhysicalObjectTarget = Asura_ServerEntity_PhysicalObject::FindEntity(m_uTargetGuid);
    if (pxPhysicalObjectTarget != NULL)
    {
        if (pxPhysicalObjectTarget->IsDead())
        {
            bool bExitOnDead = true;
            const Axon_BehaviourParams &xParams = GetParams();
            if (xParams.IsBaseOrDerivativeOf(SNIPER2_BEHAVIOUR_TYPE_BTA_FIREWEAPON))
            {
                const Sniper2_BehaviourParams_BTA_FireWeapon &xFWParams = static_cast<const Sniper2_BehaviourParams_BTA_FireWeapon &>(xParams);
                bExitOnDead = xFWParams.m_bExitOnTargetDead;
            }
            if (bExitOnDead)
            {
                return false;
            }
        }
    }
    return true;
}

// match: 0x01489A80
unsigned int Sniper2_Behaviour_BTA_FireWeapon::GetAmmoCount() const
{
    const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = GetProjectBrain().GetActor().GetCurrentWeapon();
    if (pxCurrentWeapon != NULL)
    {
        return pxCurrentWeapon->GetCurrentAmmoQuantity();
    }
    return 0u;
}


// match: 0x01489B40
float Sniper2_Behaviour_BTA_FireWeapon::GetWeaponsMaxRange() const
{
    const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = GetProjectBrain().GetActor().GetCurrentWeapon();
    if (pxCurrentWeapon != NULL)
    {
        return pxCurrentWeapon->GetMaxRange();
    }
    return 1.0f;
}





// match: 0x01489BE0
void Sniper2_Behaviour_BTA_FireWeapon::Shoot()
{
    Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = GetProjectBrain().GetActor().GetCurrentWeapon();
    if (pxCurrentWeapon != NULL)
    {
        if (GetAmmoCount() > 0.0f)
        {
            if (IsWeaponIdle())
            {
                Sniper2InventoryItemType eItemType = pxCurrentWeapon->GetItemType();
                if (eItemType == SNIPER2_INVENTORYITEMTYPE_WEAPON_RANGED)
                {
                    bool bFullAuto = false;
                    if (pxCurrentWeapon->IsFullAuto())
                    {
                        const Axon_BehaviourParams &xParams = GetParams();
                        if (xParams.IsBaseOrDerivativeOf(SNIPER2_BEHAVIOUR_TYPE_BTA_FIREWEAPON))
                        {
                            const Sniper2_BehaviourParams_BTA_FireWeapon &xFWParams = static_cast<const Sniper2_BehaviourParams_BTA_FireWeapon &>(xParams);
                            bFullAuto = xFWParams.m_bFullAuto;
                        }
                    }
                    if (bFullAuto)
                    {
                        pxCurrentWeapon->RequestBeginUsage(2u, 0u);
                    }
                    else
                    {
                        pxCurrentWeapon->RequestBeginUsage(3u, 0u);
                    }

                    m_bWeaponFiring = true;
                    m_fShotDelayTimer = 0.0f;
                    m_bHasPlayedGlintEffect = false;
                    m_bEndUseRequested = false;
                }
            }
        }
    }
}






// match: 0x01489E40
bool Sniper2_Behaviour_BTA_FireWeapon::NeedToReload() const
{
    if (GetAmmoCount() == 0.0f && m_eUpdateState != UPDATE_STATE_RELOADING)
    {
        return true;
    }
    return false;
}

// match: 0x01489ED0
bool Sniper2_Behaviour_BTA_FireWeapon::GetWeaponMuzzlePositionAndOrientation(Asura_Vector_3 *xPosition, Asura_Matrix_3x3 *xOrientation) const
{
    bool bFoundMarker = false;
    bFoundMarker = GetProjectBrain().GetInterface().GetMarkerLocationFromHash(0x1A7D2, xPosition, xOrientation, true, -1);
    if (!bFoundMarker)
    {
        const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = GetProjectBrain().GetActor().GetCurrentWeapon();
        if (pxCurrentWeapon != NULL)
        {
            const unsigned int uAttachmentID = pxCurrentWeapon->GetAttachmentID();
            bFoundMarker = GetProjectBrain().GetInterface().GetMarkerLocationFromHash(0x1A7D2, xPosition, xOrientation, true, uAttachmentID);
        }
    }
    return bFoundMarker;
}



















// match: 0x0148A030
// stop: incomplete: ours 960 bytes to the target's 944; the closing return false materialises a return temp in ours where the target computes it after the iterator's destructor (xor al,al)
bool Sniper2_Behaviour_BTA_FireWeapon::IsFriendlyInFieldOfFire() const
{
    Asura_Vector_3 xMuzzlePosition;
    Asura_Matrix_3x3 xMuzzleOri;
    if (!GetWeaponMuzzlePositionAndOrientation(&xMuzzlePosition, &xMuzzleOri))
    {
        return false;
    }

    const unsigned int uOurAllegiance = GetProjectBrain().GetActor().GetAllegianceBPHashID();
    const float fFriendlyFireRange = GetProjectBrain().GetFriendlyFireRange();
    const float fSineHalfHorizontalConeAngle = GetProjectBrain().GetFriendlyFireSineHalfHorizontalConeAngle();
    const float fSineHalfVerticalConeAngle = GetProjectBrain().GetFriendlyFireSineHalfVerticalConeAngle();

    float fDistToTarget = LargeFloat;
    const Asura_ServerEntity_PhysicalObject *pxPhysicalObjectTarget = Asura_ServerEntity_PhysicalObject::FindEntity(m_uTargetGuid);
    if (pxPhysicalObjectTarget != NULL)
    {
        Asura_Vector_3 xMuzToTargetVec = pxPhysicalObjectTarget->GetPosition() - xMuzzlePosition;
        fDistToTarget = xMuzToTargetVec.Magnitude();
    }

    Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_Actor> xItI(Sniper2_ServerEntity_Actor::GetList(), true);
    for (; !xItI.Done(); xItI.Next())
    {
        const Sniper2_ServerEntity_Actor *pxCurrent = xItI.GetCurrent();
        if (pxCurrent != NULL && pxCurrent->IsEntityActive() && pxCurrent->IsAIActor() && pxCurrent->GetAllegianceBPHashID() == uOurAllegiance && !pxCurrent->IsDead()) {
            Asura_Vector_3 xFriendlyChestPos;
            pxCurrent->GetChestPosition(xFriendlyChestPos, true);

            Asura_Vector_3 xTestPosition = xMuzzleOri.ApplyTranspose(xFriendlyChestPos - xMuzzlePosition);
            const float fTestDist = xTestPosition.Magnitude();


            if (fTestDist > fDistToTarget && fTestDist > fFriendlyFireRange)
            {
                continue;
            }

            if (0.0f > xTestPosition.z)
            {
                continue;
            }
            if (Asura_Maths::Abs(xTestPosition.x) / fTestDist >= fSineHalfHorizontalConeAngle)
            {
                continue;
            }

            if (Asura_Maths::Abs(xTestPosition.y) / fTestDist >= fSineHalfVerticalConeAngle)
            {

                continue;
            }

            return true;
        }
    }
    return false;
}






// match: 0x0148A640
void Sniper2_Behaviour_BTA_FireWeapon::SetTarget(const unsigned int uTargetGuid)
{
    m_uTargetGuid = uTargetGuid;
}










// match: 0x0148A690
void Sniper2_Behaviour_BTA_FireWeapon::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: Fire Weapon at target: 0x%08X, state %s ", m_uTargetGuid, s_aszStateStrings[m_eUpdateState]);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
    RenderDebugGunAimLine();
}



// match: 0x0148A790
void Sniper2_Behaviour_BTA_FireWeapon::RenderDebugGunAimLine()
{
    Asura_Vector_3 xMuzPosition;
    Asura_Matrix_3x3 xGunOri;
    if (GetWeaponMuzzlePositionAndOrientation(&xMuzPosition, &xGunOri))
    {
        Asura_Vector_3 xGunFwd(xGunOri.e13, xGunOri.e23, xGunOri.e33);
        const float fWeaponRange = GetWeaponsMaxRange();
        Asura_LOS_InputData xInput(xMuzPosition, xGunFwd, GetProjectBrain().GetOwnerGuid(), fWeaponRange, false);
        const Asura_LOS_OutputData *pxOutput = Asura_LOS::TestAgainstEverything(&xInput);
        if (pxOutput->m_bHitEnvironment || pxOutput->m_uHitEntity != 0u)
        {
            Asura_Vector_3 xHitPosition;
            xHitPosition = xMuzPosition + xGunFwd * pxOutput->m_fDistanceToIntersection;
            Asura_Render::RenderLine(xMuzPosition, xHitPosition, 0x80FFFF00);
        }
    }
}
