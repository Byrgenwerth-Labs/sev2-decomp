#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Items/Weapons/Sniper2_RangedWeapon_ClientEffectsHandler.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "SpecialFX/Pfx/Sniper2_GlintPFX_Effect.h"
#include "Collections/Deprecated/Asura_HashTable.h"
#include "Core/Asura_Spline.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Handle.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "Physics/Asura_Physics_Object.h"
#include "Physics/Asura_Physics_CollisionReport.h"
#include "Shakes/Asura_Shake_System.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ClientEntity_Turret.h"
#include "Core/Sniper2_Game_Core.h"
#include "Network/Sniper2_Player.h"
#include "Camera/Sniper2_Bullet_Camera.h"
#include "Camera/Sniper2_Actor_Camera.h"
#include "Entity/PhysicalObject/Asura_PhysicalObject_AttachmentManager.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Inventory/Sniper2_AmmoStore.h"
#include "Inventory/Sniper2_Inventory_Group.h"
#include "Core/Sniper2_Settings.h"
#include "Core/Sniper2_Maths.h"
#include "Blueprint/Sniper2_Blueprint.h"
#include "Inventory/Sniper2_InventoryItem_Messages.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ServerEntity_Turret.h"
#include "Actor/Sniper2_Actor_InputHandler.h"
#include "Entity/Container/Sniper2_ClientEntity_Container.h"
#include "Actor/Sniper2_Actor_HUDPromptHandler.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_Projectile_Messages.h"
#include "Entity/Damage/Sniper2_EntityDamage_RequestVictim.h"
#include "Network/Sniper2_Message_Compression.h"
#include "Entity/Sniper2_Messages.h"
// data: 0x01A38DAC
float dbg_fSpreadLerpRate = 0.2f;
// data: 0x01A38DB0
float dbg_fReleaseFireTime = 0.3f;
// data: 0x01A38DB4
int dbg_iErrorCountMax = 4;
// data: 0x01A38DB8
float dbg_fStartRange = 0.5f;
// data: 0x01A38DBC
float dbg_fPredThrowHoldAmount = 0.4f;
// data: 0x01A38DC0
float dbg_fImpulseAmount = 100.0f;
// data: 0x01A38DC4
float dbg_fRicochetSoundRange = 10.0f;
// data: 0x01A38DC8
float dbg_fAmmoClipEmitterMaxTime = 5.0f;
// data: 0x01A38DCC
unsigned int dbg_uMaxAmmoClips = 1;
// data: 0x01A38DD0
unsigned int dbg_uMaxBulletCasings = 10;
// data: 0x01A38DD4
float dbg_fWhizzbyMagSqFromEyesForMassage = 0.25f;
// data: 0x01A38DD8
float dbg_fLineSegmentProportionModifier = 0.33f;
// data: 0x01A38DDC
float dvs_fClickCycleTime = 0.3f;
// data: 0x01A38DE0
float dvs_fShotLOSStep = 50.0f;
// data: 0x01A38DE4
float dvs_fDeflectionUpDamp = 0.1f;
// data: 0x01A38DE8
float dvs_fMinBulletVel = 25.0f;
// data: 0x01A38DEC
float dvs_fSniper2_PlayerShotFromCameraParametric = 1.0f;
// data: 0x01A38DF0
float dvs_fSniper2_AimBehindThreshold = 0.7f;
// data: 0x01A38DF4
float dvs_fSniper2_HeadAimCheckRadius = 0.1f;
// data: 0x01A38DF8
float dvs_fSniper2_MaxClipVelocity = 2.0f;
// data: 0x01E673E4
bool dvs_bRubberBullets = false;
// data: 0x01E673E5
bool dvs_bNoSpread = false;
// data: 0x01E673E6
bool dvs_bInstantHit = false;
// data: 0x01E673E7
bool dvs_bAlwaysSynchroniseMultiplayerBulletCam = false;
// data: 0x01E673E8
bool dvs_bShowScoreBreakdowns = false;











// data: 0x01E67410
float dbg_fAcceptRangeVarience = dbg_fStartRange / dbg_iErrorCountMax;

struct VictimScoreBreakdown {
    float fBaseScore;
    float fMovingTargetMultiplier;
    float fRangeMultiplier;
    float fHitLocationMultiplier;
    float fFinalScore;
};

struct OverallScoreBreakdown {
    static const unsigned int uMaxVictims = 4;
    unsigned int uShotTicket;
    VictimScoreBreakdown axVictimBreakdowns[uMaxVictims];
    unsigned int uNumVictims;
    float fTotalScoreFromVictims;
    float fDifficultyMultiplier;
    float fWeaponMultiplier;
    float fKillStreakMultiplier;
    float fMultiKillMultiplier;
    float fFinalScore;
    float fBaseAdjustedBulletCamScore;
    float fBulletCamRecentSequenceMultiplier;
    float fBulletCamEmptyLungMultiplier;
    float fFinalBulletCamScore;
    float fPreviousScoreThreshold;
    float fNewScoreThreshold;
    unsigned int uFinalScoreForStats;
};

// data: 0x01E672C8
OverallScoreBreakdown g_xCurrentScoreBreakdownForDisplay;
// data: 0x01E67358
OverallScoreBreakdown g_xOverallScoreBreakdownForLastShot;















// data: 0x01E673EA
bool Sniper2_InventoryWeapon_RangedWeapon::s_bScoreParamsLoaded = false;
// data: 0x01E673EC
int Sniper2_InventoryWeapon_RangedWeapon::s_iShowFinalBulletPath = 0;















































































































// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::CreateClientEffectsHandler is line 274, but line 274 is the first free one

// match: 0x016C59A0
// Sniper2_InventoryWeapon_RangedWeapon::GetClientRangedWeapon
const Sniper2_InventoryWeapon_RangedWeapon *Sniper2_InventoryWeapon_RangedWeapon::GetClientRangedWeapon() const
{
    ASURA_ASSERT(GetParentSystem().IsServerSide(), "trying to get the corresponding client weapon from a non-server weapon");
    const unsigned int uOwnerGuid = GetParentSystem().GetOwnerGuid();
    const Sniper2_ClientEntity_PhysicalObject *pxClient = Sniper2_ClientEntity_PhysicalObject::FindEntity(uOwnerGuid, true);
    if (pxClient != NULL) {

        const Sniper2_Inventory_System *pxInventorySystem = pxClient->GetInventorySystem();
        if (pxInventorySystem != NULL) {

            const unsigned int uGroupHash = m_xParentGroup.GetHash();
            const Sniper2_Inventory_Group *pxWeaponGroup = pxInventorySystem->GetGroup(uGroupHash);
            if (pxWeaponGroup != NULL) {

                const unsigned int uItemHash = GetItemBlueprintHash();
                return static_cast<const Sniper2_InventoryWeapon_RangedWeapon *>(pxWeaponGroup->GetItem(uItemHash));
            }
        }
    }
    return NULL;
}

// match: 0x016C5B00
// Sniper2_InventoryWeapon_RangedWeapon::CreateClientEffectsHandler
Sniper2_RangedWeapon_ClientEffectsHandler *Sniper2_InventoryWeapon_RangedWeapon::CreateClientEffectsHandler()
{
    Asura_AnimationAttachment *pxAnimAttachment = NULL;
    if (GetParentSystem().GetParentClient() != NULL) {

        const Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = GetParentSystem().GetParentClient()->GetAttachmentManager();
        if (pxAttachmentManager != NULL) {

            pxAnimAttachment = pxAttachmentManager->GetAnimationAttachment(GetAttachmentID());
        }
    }

    return new Sniper2_RangedWeapon_ClientEffectsHandler(*this, m_uBlueprintHash, pxAnimAttachment);
}

// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::RestartEffectActorAnim is line 289, but line 295 is the first free one
// match: 0x016C5C40
// Sniper2_InventoryWeapon_RangedWeapon::RestartEffectActorAnim
void Sniper2_InventoryWeapon_RangedWeapon::RestartEffectActorAnim(Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect, float fTimer)
{
    if (m_pxClientEffectsHandler != NULL) {
        m_pxClientEffectsHandler->PlayActorAnim(eEffect, fTimer);
    }
} // pdbx: the closing brace's line entry is line 294
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::OnStateChange is line 298, but line 304 is the first free one


































































































































































// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::UpdateClientState is line 462, but line 467 is the first free one



















































































































































































































































































































































































































































// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::SkipClientState is line 897, but line 910 is the first free one
// match: 0x016C7860
// Sniper2_InventoryWeapon_RangedWeapon::SkipClientState
void Sniper2_InventoryWeapon_RangedWeapon::SkipClientState()
{
    Sniper2_Inventory_Item::State eCurrentState;

    eCurrentState = GetCurrentState();
    const unsigned int uUsageType = GetCurrentUsageType();
    Sniper2_InventoryItem_Weapon::SkipClientState();
    if (eCurrentState != Sniper2_Inventory_Item::USING) {
        if (eCurrentState != Sniper2_Inventory_Item::END_USING) {
            return;
        }
        if (!GetDestinationState()) {
            RequestNextInactiveState();
        } else {
            RequestNextIdlingState();
        }
        return;
    }
    if (uUsageType != 1u) {
        if (uUsageType != 2u) {
            if (uUsageType != 3u) {
                return;
            }
            if (m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_ANY)) {
                m_pxClientEffectsHandler->StopEffect(true);
            }
            m_uBurstBulletsToFire = 0u;
            if (GetParentSystem().IsMaster()) {
                RequestIdling(false, 0u);
            }
            return;
        }

        if (GetParentSystem().IsMaster()) {

            RequestIdling(false, 0u);
        }

        return;
    }




    if (m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_RELOAD_ROUND)) {

        m_pxClientEffectsHandler->StopEffect(true);
    }

    if (GetParentSystem().IsMaster()) {

        if (RequestIdling(false, 0u)) {

            m_bReloadHandled = false;





















        }
    }
} // pdbx: the closing brace's line entry is line 990
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetSkin is line 992, but line 991 is the first free one

























// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::AttachItem is line 1011, but line 1017 is the first free one

// match: 0x016C7A70
// Sniper2_InventoryWeapon_RangedWeapon::GetSkin
Asura_Animation *Sniper2_InventoryWeapon_RangedWeapon::GetSkin()
{
    // pdbx: partial lift (5 of 35 instructions unrecognised)
    Asura_AnimationAttachment *pxWeaponAnimAttachment;
    const Sniper2_ClientEntity_PhysicalObject *pxActor;
    const Asura_PhysicalObject_AttachmentManager *pxAttachmentManager;
    pxWeaponAnimAttachment = NULL;
    pxActor = GetParentSystem().GetParentClient();
    if (pxActor != NULL) {
        pxAttachmentManager = pxActor->GetAttachmentManager();
        if (pxAttachmentManager != NULL) {
            pxWeaponAnimAttachment = pxAttachmentManager->GetAnimationAttachment(GetAttachmentID());
            if (pxWeaponAnimAttachment != NULL) {
                return pxWeaponAnimAttachment->GetAttachedAnimation();
            }
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 1009









































































// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::DetachItem is line 1100, but line 1102 is the first free one
// match: 0x016C82F0
// Sniper2_InventoryWeapon_RangedWeapon::DetachItem
void Sniper2_InventoryWeapon_RangedWeapon::DetachItem(Asura_PhysicalObject_AttachmentManager &xAttachmentManager)
{
    // pdbx: partial lift (3 of 95 instructions unrecognised)
    xAttachmentManager.DestroyAttachment(m_uAmmoClipAttachmentHash);
    xAttachmentManager.DestroyAttachment(m_uAmmoRoundAttachmentHash);
    xAttachmentManager.DestroyAttachment(m_uScopeAttachmentHash);
    if (m_pxCasingEmitter != NULL) {
        if (m_pxCasingEmitter != NULL) {
            m_pxCasingEmitter->~Sniper2_Ephemeron_Emitter();
            // unrec +0x00A6: mov dword ptr [ebp - 0x118], eax
        } else {
        }
        m_pxCasingEmitter = NULL;
    }
    if (m_pxAmmoClipEmitter != NULL) { if (m_pxAmmoClipEmitter != NULL) {
            m_pxAmmoClipEmitter->~Sniper2_Ephemeron_Emitter(); // unrec +0x0112: mov dword ptr [ebp - 0x118], eax
        } else {
        } m_pxAmmoClipEmitter = NULL;
    } if (m_pxClientEffectsHandler != NULL) {
        m_pxClientEffectsHandler->SetWeaponAnimAttachment(NULL); if (m_pxClientEffectsHandler != NULL) {
            m_pxClientEffectsHandler->~Sniper2_RangedWeapon_ClientEffectsHandler(); // unrec +0x018E: mov dword ptr [ebp - 0x118], eax
        } else {
        } m_pxClientEffectsHandler = NULL;
    } Sniper2_InventoryItem_Weapon::DetachItem(xAttachmentManager);
} // pdbx: the closing brace's line entry is line 1125
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::RenderEmitters is line 1128, but line 1138 is the first free one
// match: 0x016C8540
// Sniper2_InventoryWeapon_RangedWeapon::RenderEmitters
void Sniper2_InventoryWeapon_RangedWeapon::RenderEmitters()
{
    if (m_pxCasingEmitter != NULL) {
        m_pxCasingEmitter->Render();
    }
    if (m_pxAmmoClipEmitter != NULL) {
        m_pxAmmoClipEmitter->Render();
    }
} // pdbx: the closing brace's line entry is line 1137
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::AddConsoleCmdsAndVars is line 1141, but line 1150 is the first free one

// match: 0x016C85D0
// Sniper2_InventoryWeapon_RangedWeapon::AddConsoleCmdsAndVars
void Sniper2_InventoryWeapon_RangedWeapon::AddConsoleCmdsAndVars()
{
    Asura_CommandConsole::AddVar(L"Sniper2.Weapon.ShowBulletPath", &Sniper2_InventoryWeapon_RangedWeapon::s_iShowFinalBulletPath, 0, 1);
    Asura_CommandConsole::AddVar(L"Sniper2.Weapon.BulletPathLifetime", &Sniper2_InventoryWeapon_RangedWeapon::s_fPathLineLifeTime, 0.0f, 500.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Weapon.EnableBulletCam", &Sniper2_InventoryWeapon_RangedWeapon::s_bEnableBulletCam);
    Asura_CommandConsole::AddVar(L"Sniper2.Weapon.ClickCycleTime", &dvs_fClickCycleTime, 0.0f, 10.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Weapon.ShotLOSStep", &dvs_fShotLOSStep, 0.0f, 1000.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Weapon.RubberBullets", &dvs_bRubberBullets);
    Asura_CommandConsole::AddVar(L"Sniper2.Weapon.DeflectionUpDamp", &dvs_fDeflectionUpDamp, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Weapon.MinBulletVel", &dvs_fMinBulletVel, 0.0f, 1000.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Weapon.NoSpread", &dvs_bNoSpread);
    Asura_CommandConsole::AddVar(L"Sniper2.Weapon.InstantHit", &dvs_bInstantHit);
    Asura_CommandConsole::AddVar(L"Sniper2.Weapon.ShowScoreBreakdowns", &dvs_bShowScoreBreakdowns);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.MultiplayerAlwaysSyncs", &dvs_bAlwaysSynchroniseMultiplayerBulletCam);
    Asura_CommandConsole::AddVar(L"Sniper2.Weapon.PlayerShotFromCameraParametric", &dvs_fSniper2_PlayerShotFromCameraParametric, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Weapon.AimBehindThreshold", &dvs_fSniper2_AimBehindThreshold, -1.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Weapon.HeadAimCheckRadius", &dvs_fSniper2_HeadAimCheckRadius, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Weapon.MaxClipVelocity", &dvs_fSniper2_MaxClipVelocity, 0.0f, 100.0f);
} // pdbx: the closing brace's line entry is line 1161
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetFakeRange is line 1164, but line 1172 is the first free one

// match: 0x016C8820
// Sniper2_InventoryWeapon_RangedWeapon::GetFakeRange
float Sniper2_InventoryWeapon_RangedWeapon::GetFakeRange(float fActualRange)
{
    return Asura_Maths::Power(fActualRange, Sniper2_InventoryWeapon_RangedWeapon::s_fFakeRangePower);
} // pdbx: the closing brace's line entry is line 1166

// data: 0x01A38DFC
bool Sniper2_InventoryWeapon_RangedWeapon::s_bEnableBulletCam = true;
// data: 0x01A38E00
float Sniper2_InventoryWeapon_RangedWeapon::s_fFakeRangePower = 1.05f;
// data: 0x01A38E04
float Sniper2_InventoryWeapon_RangedWeapon::s_fPathLineLifeTime = 30.0f;
// data: 0x01A38E08
float Sniper2_InventoryWeapon_RangedWeapon::s_fGrenadeShotScore = 1.0f;
// data: 0x01A38E0C
float Sniper2_InventoryWeapon_RangedWeapon::s_fMovingTargetScore = 1.0f;
// data: 0x01A38E10
float Sniper2_InventoryWeapon_RangedWeapon::s_fScoreStep = 5.0f;
// data: 0x01A38E14
float Sniper2_InventoryWeapon_RangedWeapon::s_fEmptyLungMultiplier = 1.5f;
// data: 0x01A38E18
float Sniper2_InventoryWeapon_RangedWeapon::s_afScoreRanges[5] = { 50.0f, 100.0f, 150.0f, 200.0f, 300.0f };
// data: 0x01A38E2C
float Sniper2_InventoryWeapon_RangedWeapon::s_afScoreRangeMultipliers[5] = { 1.0f, 20.0f, 40.0f, 100.0f, 100.0f };
// data: 0x01A38E40
float Sniper2_InventoryWeapon_RangedWeapon::s_fLegScore = 1.5f;
// data: 0x01A38E44
float Sniper2_InventoryWeapon_RangedWeapon::s_fArmScore = 1.0f;
// data: 0x01A38E48
float Sniper2_InventoryWeapon_RangedWeapon::s_fHeadScore = 3.0f;
// data: 0x01A38E4C
float Sniper2_InventoryWeapon_RangedWeapon::s_fChestScore = 2.5f;
// data: 0x01A38E50
float Sniper2_InventoryWeapon_RangedWeapon::s_fAbdoScore = 2.0f;
// data: 0x01A38E54
float Sniper2_InventoryWeapon_RangedWeapon::s_fMultiKillMultiplier = 0.5f;
// data: 0x01A38E58
unsigned int Sniper2_InventoryWeapon_RangedWeapon::s_uMaximumKillStreakForScore = 4;
// data: 0x01A38E5C
float Sniper2_InventoryWeapon_RangedWeapon::s_fKillStreakMultiplier = 0.5f;
// data: 0x01A38E60
float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamScoreThresholdInitialMultiplier = 1.0f;
// data: 0x01A38E64
float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamScoreThresholdReductionMultiplier = 0.5f;
// data: 0x01A38E68
float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamScoreThresholdHoldTime = 15.0f;
// data: 0x01A38E6C
float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamScoreThresholdReductionTime = 3.0f;
// data: 0x01A38E70
float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamScoreThresholdZeroValue = 100.0f;
// data: 0x01A38E74
float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceLowScoreMultiplier = 0.9f;
// data: 0x01A38E78
float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceLowScoreThreshold = 100.0f;
// data: 0x01A38E7C
float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceLowScoreDecayTime = 4.0f;
// data: 0x01A38E80
float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceHighScoreMultiplier = 0.5f;
// data: 0x01A38E84
float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceHighScoreThreshold = 500.0f;
// data: 0x01A38E88
float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceHighScoreDecayTime = 10.0f;
// data: 0x01E673E9
bool Sniper2_InventoryWeapon_RangedWeapon::s_bBulletCamScoreThresholdAddNewScore = false;















// match: 0x016C88E0
// Sniper2_InventoryWeapon_RangedWeapon::Sniper2_InventoryWeapon_RangedWeapon
Sniper2_InventoryWeapon_RangedWeapon::Sniper2_InventoryWeapon_RangedWeapon(Sniper2_Inventory_Group &xParentGroup, const unsigned int uBlueprintHash)
    : Sniper2_InventoryItem_Weapon(SNIPER2_INVENTORYITEMTYPE_WEAPON_RANGED, xParentGroup, uBlueprintHash), m_pxClientEffectsHandler(NULL), m_pxCasingEmitter(NULL), m_pxAmmoClipEmitter(NULL), m_bAttackHeld(true), m_uBurstBulletsToFire(0u), m_uMaxBurstBulletsToFire(1u), m_xLastActorClipPos(Asura_Maths::ZeroVector3), m_xLastWeaponClipPos(Asura_Maths::ZeroVector3), m_xWeaponADSOffsetProne(Asura_Maths::ZeroVector3), m_xWeaponADSOffsetCrouch(Asura_Maths::ZeroVector3), m_xWeaponADSOffsetCrouchMoving(Asura_Maths::ZeroVector3), m_xWeaponADSOffsetStand(Asura_Maths::ZeroVector3), m_xFirstImpact(Asura_Maths::ZeroVector3), m_xTargetPosition(Asura_Maths::ZeroVector3), m_xPreviousTargetPosition(Asura_Maths::ZeroVector3), m_fGruntTimer(0.0f), m_bStartedFireLoop(false), m_bReAttachClip(false), m_bReloadHandled(false), m_bCasingToEject(false), m_uBPHashProjectile(0u), m_uAmmoClipAttachmentHash(0u), m_uClipMarkerHash(0u), m_uAmmoRoundAttachmentHash(0u), m_uRoundMarkerHash(0u), m_uScopeAttachmentHash(0u), m_uPickupWeaponBlueprintHash(0u), m_uPickupAmmoBlueprintHash(0u), m_fMinSpread(0.0f), m_fMaxSpread(0.300000012f), m_fBaseSpread(0.100000001f), m_fCurrentSpread(0.100000001f), m_fSpreadShotBoost(0.0299999993f), m_fSpreadHeatUp(0.300000012f), m_fSpreadCoolDown(0.300000012f), m_fSpreadCoolDownTimer(0.0f), m_fSpreadCoolDownDelayTime(0.25f), m_fProneSpreadModifier(0.300000012f), m_fCrouchSpreadModifier(0.600000024f), m_fStandSpreadModifier(1.0f), m_fWalkSpreadModifier(2.0f), m_fRunSpreadModifier(4.0f), m_fADSSpreadModifier(0.5f), m_bModifyShotBoost(false), m_fRateOfFire(1.0f), m_bRateOfFireFromAnim(false), m_uCurrentAmmoQuantity(10u), m_uMagazineSize(10u), m_uNumProjectilesPerShot(1u), m_uClickHash(0u), m_uClickHashDirect(0u), m_pxWeaponRecoil(NULL), m_uAmmoType(0u), m_fNextShotDelay(0.0f), m_fMuzzleVelocity(300.0f), m_fMaxHeadshotRange(0.0f), m_fScoreMultiplier(1.0f), m_bSingleBulletReload(false), m_uBurstFireMinShots(1u), m_uBurstFireMaxShots(1u), m_fForceReloadWhenAmmoFallTo(0.0f), m_fRadialDamageAtNearRange(0.0f), m_fRadialImpulseAtNearRange(0.0f), m_fRadialNearRange(0.0f), m_fRadialFarRange(0.0f), m_pxAISpreadVsDistanceGraph(NULL), m_fAISpreadMaxDistance(200.0f), m_fAISpreadInCoverModifier(1.0f), m_fHRBoostPerShot(1.0f), m_fChestKillzoneRadius(0.150000006f), m_fGutIncapacitateRadius(0.150000006f), m_uFlags(0u), m_bIsReloading(false), m_bCanReload(true)
{


    SetStateAsValid(Sniper2_Inventory_Item::BEGIN_USING);
    SetStateAsValid(Sniper2_Inventory_Item::END_USING);

}

// match: 0x016C9150
// Sniper2_InventoryWeapon_RangedWeapon::~Sniper2_InventoryWeapon_RangedWeapon
Sniper2_InventoryWeapon_RangedWeapon::~Sniper2_InventoryWeapon_RangedWeapon()
{
    delete m_pxClientEffectsHandler;
    delete m_pxCasingEmitter;
    delete m_pxAmmoClipEmitter;
}
// match: 0x016C92F0
// Sniper2_InventoryWeapon_RangedWeapon::PostLoadInitialise
void Sniper2_InventoryWeapon_RangedWeapon::PostLoadInitialise() {
    Sniper2_InventoryItem_Weapon::PostLoadInitialise();

    if (GetParentSystem().IsClientSide()) {

        if (m_pxClientEffectsHandler == NULL) {

            m_pxClientEffectsHandler = CreateClientEffectsHandler();
        }
        if (m_pxClientEffectsHandler != NULL) {


            m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_IDLE_STOWED);
        }
    }
}
// match: 0x016C93C0
// Sniper2_InventoryWeapon_RangedWeapon::CreateWeaponFromBlueprint
Sniper2_InventoryWeapon_RangedWeapon *Sniper2_InventoryWeapon_RangedWeapon::CreateWeaponFromBlueprint(unsigned int uBPHash, Sniper2_Inventory_Group &xWeaponGroup)
{
    Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = new Sniper2_InventoryWeapon_RangedWeapon(xWeaponGroup, uBPHash);

    pxWeapon->InitialiseFromBlueprint();

    return pxWeapon;
}
// match: 0x016C9490
// Sniper2_InventoryWeapon_RangedWeapon::InitialiseFromBlueprint
void Sniper2_InventoryWeapon_RangedWeapon::InitialiseFromBlueprint()
{
    // pdbx: partial lift (16 of 842 instructions unrecognised)
    const Asura_Blueprint *pxBlueprint;
    const Asura_Blueprint *pxScoreBlueprint;
    unsigned int u;
    bool bIgnoreSingleBulletReload;
    unsigned int uGraphHash;
    const Asura_Blueprint *pxWeaponDiff;
    const Asura_Blueprint *pxClipAttachBP;

    static unsigned char ucIgnore;

    if (!Sniper2_InventoryWeapon_RangedWeapon::s_bScoreParamsLoaded) {
        pxScoreBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0x72ADFECF);
        if (pxScoreBlueprint != NULL) {
            Sniper2_InventoryWeapon_RangedWeapon::s_fGrenadeShotScore = pxScoreBlueprint->GetParameterAsFloat(0x4BB7649E, Sniper2_InventoryWeapon_RangedWeapon::s_fGrenadeShotScore);
            Sniper2_InventoryWeapon_RangedWeapon::s_fMovingTargetScore = pxScoreBlueprint->GetParameterAsFloat(0xE96BC77E, Sniper2_InventoryWeapon_RangedWeapon::s_fMovingTargetScore);
            Sniper2_InventoryWeapon_RangedWeapon::s_fScoreStep = pxScoreBlueprint->GetParameterAsFloat(0x5E67CC59, Sniper2_InventoryWeapon_RangedWeapon::s_fScoreStep);
            Sniper2_InventoryWeapon_RangedWeapon::s_fEmptyLungMultiplier = pxScoreBlueprint->GetParameterAsFloat(0xBE4BC22C, Sniper2_InventoryWeapon_RangedWeapon::s_fEmptyLungMultiplier);
            u = 0u;
            for (; u < 5u; u = u + 1) {
                Sniper2_InventoryWeapon_RangedWeapon::s_afScoreRanges[u] = pxScoreBlueprint->GetParameterAsFloat(u + 0x3A4AE9AF, Sniper2_InventoryWeapon_RangedWeapon::s_afScoreRanges[u]);
                Sniper2_InventoryWeapon_RangedWeapon::s_afScoreRangeMultipliers[u] = pxScoreBlueprint->GetParameterAsFloat(u - 0x2418070B, Sniper2_InventoryWeapon_RangedWeapon::s_afScoreRangeMultipliers[u]);
            }
            Sniper2_InventoryWeapon_RangedWeapon::s_fLegScore = pxScoreBlueprint->GetParameterAsFloat(0x801FC92, Sniper2_InventoryWeapon_RangedWeapon::s_fLegScore);
            Sniper2_InventoryWeapon_RangedWeapon::s_fArmScore = pxScoreBlueprint->GetParameterAsFloat(0x9E4B8784, Sniper2_InventoryWeapon_RangedWeapon::s_fArmScore);
            Sniper2_InventoryWeapon_RangedWeapon::s_fHeadScore = pxScoreBlueprint->GetParameterAsFloat(0x8AF39980, Sniper2_InventoryWeapon_RangedWeapon::s_fHeadScore);
            Sniper2_InventoryWeapon_RangedWeapon::s_fChestScore = pxScoreBlueprint->GetParameterAsFloat(0x6AD31BF, Sniper2_InventoryWeapon_RangedWeapon::s_fChestScore);
            Sniper2_InventoryWeapon_RangedWeapon::s_fAbdoScore = pxScoreBlueprint->GetParameterAsFloat(0x90858374, Sniper2_InventoryWeapon_RangedWeapon::s_fAbdoScore);
            Sniper2_InventoryWeapon_RangedWeapon::s_fMultiKillMultiplier = pxScoreBlueprint->GetParameterAsFloat(0x3B4A62E9, Sniper2_InventoryWeapon_RangedWeapon::s_fMultiKillMultiplier);
            Sniper2_InventoryWeapon_RangedWeapon::s_uMaximumKillStreakForScore = pxScoreBlueprint->GetParameterAsUInt(0xB8B23523, Sniper2_InventoryWeapon_RangedWeapon::s_uMaximumKillStreakForScore);
            Sniper2_InventoryWeapon_RangedWeapon::s_fKillStreakMultiplier = pxScoreBlueprint->GetParameterAsFloat(0xB5C88922, Sniper2_InventoryWeapon_RangedWeapon::s_fKillStreakMultiplier);
            Sniper2_InventoryWeapon_RangedWeapon::s_fFakeRangePower = pxScoreBlueprint->GetParameterAsFloat(0x24C350E, Sniper2_InventoryWeapon_RangedWeapon::s_fFakeRangePower);
            Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamScoreThresholdInitialMultiplier = pxScoreBlueprint->GetParameterAsFloat(0xEE233D95, Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamScoreThresholdInitialMultiplier);
            Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamScoreThresholdReductionMultiplier = pxScoreBlueprint->GetParameterAsFloat(0xFB638604, Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamScoreThresholdReductionMultiplier);
            Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamScoreThresholdHoldTime = pxScoreBlueprint->GetParameterAsFloat(0x61E274E0, Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamScoreThresholdHoldTime);
            Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamScoreThresholdReductionTime = pxScoreBlueprint->GetParameterAsFloat(0xF528432B, Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamScoreThresholdReductionTime);
            Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamScoreThresholdZeroValue = pxScoreBlueprint->GetParameterAsFloat(0xC325F69A, Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamScoreThresholdZeroValue);
            Sniper2_InventoryWeapon_RangedWeapon::s_bBulletCamScoreThresholdAddNewScore = pxScoreBlueprint->GetParameterAsBool(0x55F8D301, Sniper2_InventoryWeapon_RangedWeapon::s_bBulletCamScoreThresholdAddNewScore);
            Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceLowScoreMultiplier = pxScoreBlueprint->GetParameterAsFloat(0x480AB8D8, Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceLowScoreMultiplier);
            Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceLowScoreThreshold = pxScoreBlueprint->GetParameterAsFloat(0xCE0FC2D5, Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceLowScoreThreshold);
            Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceLowScoreDecayTime = pxScoreBlueprint->GetParameterAsFloat(0x322E5BF1, Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceLowScoreDecayTime);
            Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceHighScoreMultiplier = pxScoreBlueprint->GetParameterAsFloat(0xB94A789E, Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceHighScoreMultiplier);
            Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceHighScoreThreshold = pxScoreBlueprint->GetParameterAsFloat(0xC6CF031B, Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceHighScoreThreshold);
            Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceHighScoreDecayTime = pxScoreBlueprint->GetParameterAsFloat(0x2AED9C37, Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceHighScoreDecayTime);
            Sniper2_InventoryWeapon_RangedWeapon::s_bScoreParamsLoaded = true;
        }
    }
    Sniper2_InventoryItem_Weapon::InitialiseFromBlueprint();
    pxBlueprint = GetBlueprint();
    if (pxBlueprint != NULL) {
        pxWeaponDiff = Sniper2_Settings::GetDifficultyBPWeapon();
        bIgnoreSingleBulletReload = Sniper2_Blueprint_Helpers::GetParameterAsBool(pxWeaponDiff, 0xF5ECE2B5, false);
        if (bIgnoreSingleBulletReload) {
            m_bSingleBulletReload = false;
        } else {
            m_bSingleBulletReload = pxBlueprint->GetParameterAsBool(0xC1447763, false);
        }
        m_fChestKillzoneRadius = Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxWeaponDiff, 0x8C4E4E5D, 0.150000006f);
        m_fGutIncapacitateRadius = Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxWeaponDiff, 0x8464A3D0, 0.150000006f);
        m_xWeaponADSOffsetProne.x = pxBlueprint->GetParameterAsFloat(0xD351C48A, 0.0f);
        m_xWeaponADSOffsetProne.y = pxBlueprint->GetParameterAsFloat(0xB4E3A269, 0.0f);
        m_xWeaponADSOffsetProne.z = pxBlueprint->GetParameterAsFloat(0x96758048, 0.0f);
        m_xWeaponADSOffsetCrouch.x = pxBlueprint->GetParameterAsFloat(0x18F5684E, 0.0f);
        m_xWeaponADSOffsetCrouch.y = pxBlueprint->GetParameterAsFloat(0x973EAD, 0.0f);
        m_xWeaponADSOffsetCrouch.z = pxBlueprint->GetParameterAsFloat(0xE839150C, 0.0f);
        m_xWeaponADSOffsetEmergedLeft.x = pxBlueprint->GetParameterAsFloat(0x49978CD0, 0.0f);
        m_xWeaponADSOffsetEmergedLeft.y = pxBlueprint->GetParameterAsFloat(0x93C92611, 0.0f);
        m_xWeaponADSOffsetEmergedLeft.z = pxBlueprint->GetParameterAsFloat(0xDDFABF52, 0.0f);
        m_xWeaponADSOffsetCrouchMoving.x = pxBlueprint->GetParameterAsFloat(0x3D98CADA, 0.0f);
        m_xWeaponADSOffsetCrouchMoving.y = pxBlueprint->GetParameterAsFloat(0x399A59B9, 0.0f);
        m_xWeaponADSOffsetCrouchMoving.z = pxBlueprint->GetParameterAsFloat(0x359BE898, 0.0f);
        m_xWeaponADSOffsetStand.x = pxBlueprint->GetParameterAsFloat(0x1F3BF26, 0.0f);
        m_xWeaponADSOffsetStand.y = pxBlueprint->GetParameterAsFloat(0xCF9E20E7, 0.0f);
        m_xWeaponADSOffsetStand.z = pxBlueprint->GetParameterAsFloat(0x9D4882A8, 0.0f);
        m_uBulletFirePosMarkerHash = pxBlueprint->GetParameterAsHash(0x3A2380F6, 0u);
        m_bCanReload = pxBlueprint->GetParameterAsBool(0x3600E569, true);
        // unrec +0x0637: push ecx
        // unrec +0x0638: fstp dword ptr [esp]
        // unrec +0x063B: call 0x16c76a0
        // unrec +0x0646: fstp dword ptr [eax + 0x118]
        // unrec +0x065F: push ecx
        // unrec +0x0660: fstp dword ptr [esp]
        // unrec +0x0663: call 0x16c76a0
        // unrec +0x066E: fstp dword ptr [eax + 0x11c]
        // unrec +0x0687: push ecx
        // unrec +0x0688: fstp dword ptr [esp]
        // unrec +0x068B: call 0x16c76a0
        // unrec +0x0696: fstp dword ptr [eax + 0x120]
        // unrec +0x06AF: push ecx
        // unrec +0x06B0: fstp dword ptr [esp]
        // unrec +0x06B3: call 0x16c76a0
        // unrec +0x06BE: fstp dword ptr [eax + 0x128]
        m_fSpreadHeatUp = pxBlueprint->GetParameterAsFloat(0x9E05EFBE, 1.0f);
        m_fSpreadCoolDown = pxBlueprint->GetParameterAsFloat(0x554CD5DE, 1.0f);
        m_fSpreadCoolDownDelayTime = pxBlueprint->GetParameterAsFloat(0x12F4DE65, 1.0f);
        m_fProneSpreadModifier = pxBlueprint->GetParameterAsFloat(0xA434E780, 1.0f);
        m_fCrouchSpreadModifier = pxBlueprint->GetParameterAsFloat(0xCC3922DE, 1.0f);
        m_fStandSpreadModifier = pxBlueprint->GetParameterAsFloat(0xA45FE232, 1.0f);
        m_fWalkSpreadModifier = pxBlueprint->GetParameterAsFloat(0x265737ED, 1.0f);
        m_fRunSpreadModifier = pxBlueprint->GetParameterAsFloat(0x1A02BFE7, 1.0f);
        m_fADSSpreadModifier = pxBlueprint->GetParameterAsFloat(0x1A027E0C, 1.0f);
        m_bModifyShotBoost = pxBlueprint->GetParameterAsBool(0xA858679C, false);
        m_uFlags = m_uFlags & 0xFFFFFFFE | pxBlueprint->GetParameterAsBool(0x1C3963E8, false) & 1;
        m_fRateOfFire = pxBlueprint->GetParameterAsFloat(0xAAB7656D, 0.0f);
        m_bRateOfFireFromAnim = pxBlueprint->GetParameterAsBool(0xDA7B9D28, false);
        m_uFlags = m_uFlags & 0xFFFFFFFD | (pxBlueprint->GetParameterAsBool(0x8CB0C66D, false) & 1) << 1;
        m_uFlags = m_uFlags & 0xFFFFFFFB | (pxBlueprint->GetParameterAsBool(0xE780E30D, false) & 1) << 2;
        m_fForceReloadWhenAmmoFallTo = pxBlueprint->GetParameterAsFloat(0x50FA6128, 0.0f);
        m_uNumProjectilesPerShot = pxBlueprint->GetParameterAsUInt(0xBDF7C4B3, 0u);
        m_uClickHash = pxBlueprint->GetParameterAsHash(0x8AE88296, 0u);
        m_uClickHashDirect = pxBlueprint->GetParameterAsHash(0x48D1CA41, 0u);
        uGraphHash = pxBlueprint->GetParameterAsHash(0x1B978A2, 0u);
        if (uGraphHash != 0u) {
            m_pxWeaponRecoil = Asura_Blueprint_System::GetGraph<float>(0x9372777F, uGraphHash);
        }
        m_uBurstFireMinShots = pxBlueprint->GetParameterAsUInt(0x38928185, 0u);
        m_uBurstFireMaxShots = pxBlueprint->GetParameterAsUInt(0xA876B17, 0u);
        m_uMagazineSize = pxBlueprint->GetParameterAsUInt(0x1DFDA195, 10u);
        m_uAmmoType = pxBlueprint->GetParameterAsHash(0xA2AC3708, 0u);
        m_fMuzzleVelocity = pxBlueprint->GetParameterAsFloat(0xDA28923E, 300.0f);
        m_fRadialDamageAtNearRange = pxBlueprint->GetParameterAsFloat(0x3E470834, 0.0f);
        m_fRadialImpulseAtNearRange = pxBlueprint->GetParameterAsFloat(0x66D5678C, 0.0f);
        m_fRadialNearRange = pxBlueprint->GetParameterAsFloat(0xEAE512D6, 0.0f);
        m_fRadialFarRange = pxBlueprint->GetParameterAsFloat(0x5C3EDFA5, 0.0f);
        m_fMaxHeadshotRange = pxBlueprint->GetParameterAsFloat(0x475035BF, 0.0f);
        m_fScoreMultiplier = pxBlueprint->GetParameterAsFloat(0x97E32DD3, 1.0f);
        SetCurrentAmmoQuantity(m_uMagazineSize);
        m_uBPHashProjectile = pxBlueprint->GetParameterAsHash(0x3E123CA3, 3u);
        m_uAmmoClipAttachmentHash = pxBlueprint->GetParameterAsHash(0xA3C6D6C1, 0u);
        pxClipAttachBP = Asura_Blueprint_System::GetBlueprintByHashID(0x843A3731, m_uAmmoClipAttachmentHash);
        if (pxClipAttachBP != NULL) {
            m_uClipMarkerHash = pxClipAttachBP->GetParameterAsHash(0xE875596, 0u);
        }
        m_uAmmoRoundAttachmentHash = pxBlueprint->GetParameterAsHash(0xBDA2FCA3, 0u);
        m_uScopeAttachmentHash = pxBlueprint->GetParameterAsHash(0xC80FBE77, 0u);
        m_uPickupWeaponBlueprintHash = pxBlueprint->GetParameterAsHash(0x5E55B5FB, 0u);
        m_uPickupAmmoBlueprintHash = pxBlueprint->GetParameterAsHash(0x62FD9289, 0u);
        m_fAISpreadInCoverModifier = pxBlueprint->GetParameterAsFloat(0xC2CF3763, 1.0f);
        m_fAISpreadMaxDistance = pxBlueprint->GetParameterAsFloat(0x46E3066E, 200.0f);
        const unsigned int uSpreadAIDistanceGraphID = pxBlueprint->GetParameterAsHash(0x2AF0EE4E, 0u);
        if (uSpreadAIDistanceGraphID != 0u) {
        } else {
        }
        m_pxAISpreadVsDistanceGraph = NULL;
        m_fHRBoostPerShot = pxBlueprint->GetParameterAsFloat(0xE9CB929E, m_fHRBoostPerShot);
        m_uHUDImage_Hash = pxBlueprint->GetParameterAsHash(0x2D39C978, 0u);
        return;
    }
    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter && (1 & 1) != 0) {
        const bool bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\inventory\\items\\weapons\\sniper2_inventoryweapon_rangedweapon.cpp", 1291 + 183, "false", &ucIgnore);
        if (bSetupOK) {
            if (Asura_AssertfFired("Sniper2_InventoryWeapon_RangedWeapon::InitialiseFromBlueprint - cannot find blueprint %u to initialise from.", GetItemBlueprintHash())) {
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1476
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::StartUsing is line 1485, but line 1516 is the first free one






// match: 0x016CA460
// Sniper2_InventoryWeapon_RangedWeapon::StartUsing
void Sniper2_InventoryWeapon_RangedWeapon::StartUsing(const unsigned int uUsageType)
{
    if (uUsageType != 1u) {
        if (uUsageType != 2u) {
            if (uUsageType != 3u) {
                return;
            }
            m_bAttackHeld = true;
            m_uMaxBurstBulletsToFire = Asura_Random::GetIntU(GetBurstFireMinShots(), GetBurstFireMaxShots());
            m_uBurstBulletsToFire = m_uMaxBurstBulletsToFire;
            HandleStartFiringEffects(uUsageType);
            return;
        }
        m_bAttackHeld = true;
        m_uBurstBulletsToFire = 0u;
        HandleStartFiringEffects(uUsageType);
        return;
    }
    m_bReloadHandled = false;
    m_uBurstBulletsToFire = 0u;
    HandleStartReloadEffects();
} // pdbx: the closing brace's line entry is line 1521
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::HandleReload is line 1526, but line 1541 is the first free one
















// match: 0x016CA640
// Sniper2_InventoryWeapon_RangedWeapon::HandleReload
void Sniper2_InventoryWeapon_RangedWeapon::HandleReload()
{
    Sniper2_AmmoType *pxAmmo;
    unsigned int uAmmoCurrent;
    unsigned int uAmmoRequired;
    unsigned int uAmmoClipMax;
    unsigned int uAmmoStored;
    unsigned int uNewClipSize;
    unsigned int uAmountToRemove;
    pxAmmo = GetAmmoTypePtr();
    if (pxAmmo != NULL) {
        uNewClipSize = 0u;
        uAmmoClipMax = GetMagazineSize();
        uAmmoCurrent = GetCurrentAmmoQuantity();
        uAmmoStored = pxAmmo->GetAmmoQuantity();
        uAmmoRequired = uAmmoClipMax - uAmmoCurrent;
        uAmountToRemove = 0u;
        if (IsSingleBulletReload()) {
            uAmmoRequired = 1u;
        }
        if (uAmmoRequired > uAmmoStored) {
            if (!GetParentSystem().InfiniteAmmo()) {
                if (GetParentSystem().IsPlayer()) {
                    uNewClipSize = uAmmoCurrent + uAmmoStored;
                    uAmountToRemove = uAmmoStored;
                } else {
                    uNewClipSize = uAmmoCurrent + uAmmoRequired;
                    uAmountToRemove = uAmmoRequired;
                }
                pxAmmo->ReduceAmmoQuantity(uAmountToRemove);
                SetCurrentAmmoQuantity(uNewClipSize);
                if (m_pxClientEffectsHandler != NULL) {
                    if (!IsEmpty()) {
                        m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_IDLE);
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1566
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::DoReload is line 1569, but line 1584 is the first free one




















// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::IsRoomToFire is line 1610, but line 1613 is the first free one

// match: 0x016CA850
// Sniper2_InventoryWeapon_RangedWeapon::DoReload
void Sniper2_InventoryWeapon_RangedWeapon::DoReload()
{
    Asura_Message *pxMessage;
    Sniper2_Message_InventoryItem_Reload *pxData;
    Sniper2_AmmoType *pxAmmo;
    if (GetParentSystem().IsMaster()) {
        HandleReload();
        pxMessage = Asura_Network::CreateMessage(32839, 12u, 0, NULL);
        if (pxMessage != NULL) {
            pxData = static_cast<Sniper2_Message_InventoryItem_Reload *>(pxMessage->GetData());
            if (pxData != NULL) {
                pxData->SetGroupHash(m_xParentGroup.GetHash());
                pxData->SetItemHash(m_uBlueprintHash);
                pxData->SetRoundsInGun(static_cast<unsigned short>(GetCurrentAmmoQuantity()));
                pxAmmo = GetAmmoTypePtr();
                if (pxAmmo != NULL) {
                    pxData->SetRoundsInReserve(static_cast<unsigned short>(pxAmmo->GetAmmoQuantity()));
                }
            }
            pxMessage->SetToGuid(GetParentSystem().GetOwnerGuid());
            pxMessage->SetFromGuid(GetParentSystem().GetOwnerGuid());
            pxMessage->UseGuaranteedDelivery();
            Asura_Network::Send(pxMessage, true, true);
        }
    }
} // pdbx: the closing brace's line entry is line 1597

// match: 0x016CAA90
// Sniper2_InventoryWeapon_RangedWeapon::IsRoomToFire
bool Sniper2_InventoryWeapon_RangedWeapon::IsRoomToFire(Asura_LinkList<Asura_Vector_2> &xList, Asura_Vector_2 &xVec, float &fMinRange, int &iErrorCount)
{
    Asura_ListElt<Asura_Vector_2> *pxCur;
    unsigned int u;
    pxCur = xList.Front();
    u = 0u;
    for (; u < xList.Size(); u = u + 1) {
        if (pxCur != NULL) {
            Asura_Vector_2 xCurVec(pxCur->Data());
            Asura_Vector_2 xTemp = xVec - xCurVec;
            if (fMinRange > xTemp.Magnitude()) {
                iErrorCount = iErrorCount + 1;
                return false;
            }
            if (pxCur->Next()) {
                pxCur = pxCur->Next();
            } else {
                break;
            }
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 1638






































































































































































































































































































// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::IsOwnerLocalPlayer is line 1920, but line 1933 is the first free one































// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::HandleMessage is line 1948, but line 1965 is the first free one



























































// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::StopUsing is line 2020, but line 2025 is the first free one

// match: 0x016CBB40
// Sniper2_InventoryWeapon_RangedWeapon::IsOwnerLocalPlayer
bool Sniper2_InventoryWeapon_RangedWeapon::IsOwnerLocalPlayer() const
{
    const Sniper2_ClientEntity_PhysicalObject *pxClient = GetParentSystem().GetParentClient();
    Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();

    if (pxClient != NULL) {

        Sniper2_ClientEntity_Turret *pxTurret = Sniper2_ClientEntity_Turret::FindEntity(pxClient->GetGuid());
        if (pxTurret != NULL && pxTurret->IsOccupied()) {

            pxActor = Sniper2_ClientEntity_Actor::FindEntity(pxTurret->GetOccupierGuid());
        }
    }

    if (pxActor != NULL && pxActor->IsLocalPlayer()) {

        return true;
    }

    return false;
}

// match: 0x016CBCA0
// Sniper2_InventoryWeapon_RangedWeapon::HandleMessage
bool Sniper2_InventoryWeapon_RangedWeapon::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case SNIPER2_MSGID_INVENTORY_ITEM_RELOAD: {


        if (m_fLastMessageTimestamp > pxMessage->GetSentTime()) {

            return true;
        }

        if (GetParentSystem().IsSlave()) {

            const Sniper2_Message_InventoryItem_Reload *pxData = static_cast<const Sniper2_Message_InventoryItem_Reload *>(pxMessage->GetData());
            if (pxData != NULL) {

                SetCurrentAmmoQuantity(pxData->GetRoundsInGun());
                Sniper2_AmmoType *pxAmmo = GetAmmoTypePtr();
                if (pxAmmo != NULL) {

                    pxAmmo->SetAmmoQuantity(pxData->GetRoundsInReserve());
                }
                m_fLastMessageTimestamp = pxMessage->GetSentTime();
            }
        }

        return true;
    }




    case SNIPER2_MSGID_PLAY_GLINT_EFFECT: {

        if (GetWeaponType() == SNIPER2_WT_RIFLE) {

            PlayGlintEffect();
            return true;

        } else {

            return false;
        }
    }



    case SNIPER2_MSGID_INVENTORY_REMOVE_ITEM: {

        SetCurrentAmmoQuantity(0u);

        if (GetParentSystem().IsClientSide() && GetWeaponType() == SNIPER2_WT_RPG) {

            Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();

            Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = pxActor != NULL ? pxActor->GetAttachmentManager() : NULL;
            if (pxAttachmentManager != NULL) {

                pxAttachmentManager->HideAttachment(m_uAmmoRoundAttachmentHash);
            }
        }

        return true;
    }
    }


    return Sniper2_Inventory_Item::HandleMessage(pxMessage);
}

// match: 0x016CBF90
// Sniper2_InventoryWeapon_RangedWeapon::StopUsing
void Sniper2_InventoryWeapon_RangedWeapon::StopUsing(const unsigned int uUsageType, bool bInstant)
{

    switch (uUsageType) {
    case UT_FULL_AUTO_PRIMARY:
    case UT_N_BULLET_BURST_PRIMARY: {


        HandleStopFiringEffects(uUsageType);

        break;
    }
    case UT_RELOAD_ALL: {

        HandleStopReloadEffects(bInstant);
        break;
    }
    }





}







// match: 0x016CC040
// Sniper2_InventoryWeapon_RangedWeapon::PlayGlintEffect
void Sniper2_InventoryWeapon_RangedWeapon::PlayGlintEffect() const
{

    Asura_Message *pxMessage;

    static unsigned char ucIgnore;
    const Sniper2_Inventory_System &xParentSystem = m_xParentGroup.GetParentSystem();
    if (m_pxClientEffectsHandler != NULL) {
        m_pxClientEffectsHandler->DoScopeGlint();
        return;
    }
    if (xParentSystem.IsServerSide()) {
        pxMessage = Asura_Network::CreateMessage(32870, 0u, 0, NULL);
        if (pxMessage != NULL) {

            const unsigned int uOwnerGuid = xParentSystem.GetOwnerGuid();
            pxMessage->SetFromGuid(uOwnerGuid);
            pxMessage->SetToGuid(2u);
            Asura_Network::Send(pxMessage, true, true); }
        return; }
    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter && (1 & 1) != 0) {
        if (Asura_AssertFired("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\inventory\\items\\weapons\\sniper2_inventoryweapon_rangedweapon.cpp", 2048 + 23, "false", "No Client effects handler and we are not Server side, glint can not play!!", &ucIgnore)) {
        } }
} // pdbx: the closing brace's line entry is line 2073
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::HandleStartReloadEffects is line 2076, but line 2076 is the first free one
// match: 0x016CC1A0
// Sniper2_InventoryWeapon_RangedWeapon::HandleStartReloadEffects
void Sniper2_InventoryWeapon_RangedWeapon::HandleStartReloadEffects()
{
    Sniper2_ClientEntity_PhysicalObject *pxOwner;
    static unsigned char ucIgnore;
    if (m_pxClientEffectsHandler != NULL) {
        pxOwner = GetParentSystem().GetParentClient();
        ASURA_ASSERT(pxOwner != NULL, "No client owner");
        if (pxOwner != NULL) {
            if (GetCurrentAmmoQuantity() == 0.0f) {
                m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_RELOAD_ROUND_EMPTY);
                return;
            }
            m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_RELOAD_ROUND);
        }
    }
} // pdbx: the closing brace's line entry is line 2094
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::HandleStopReloadEffects is line 2097, but line 2095 is the first free one


// match: 0x016CC2F0
// Sniper2_InventoryWeapon_RangedWeapon::HandleStopReloadEffects
void Sniper2_InventoryWeapon_RangedWeapon::HandleStopReloadEffects(bool bInstant)
{
    // pdbx: partial lift (5 of 106 instructions unrecognised)
    Sniper2_ClientEntity_PhysicalObject *pxOwner;
    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager;
    if (m_pxClientEffectsHandler != NULL) {
        pxOwner = GetParentSystem().GetParentClient();
        ASURA_ASSERT(pxOwner != NULL, "No client owner");
        if (pxOwner != NULL) {
            m_pxClientEffectsHandler->StopEffect(bInstant);
        }
        if (pxOwner != NULL) {
            // unrec +0x00B1: mov ecx, dword ptr [eax + 4]
            // unrec +0x00B4: mov edx, dword ptr [ecx + 8]
            // unrec +0x00BA: lea ecx, [eax + edx + 4]
            // unrec +0x00BE: call 0xadf316
            // unrec +0x00C3: mov dword ptr [ebp - 0xe8], eax
        } else {
        }
        pxAttachmentManager = NULL;
        if (bInstant && pxAttachmentManager != NULL) {
            m_bReAttachClip = false;
            pxAttachmentManager->MoveAttachment(m_uAmmoClipAttachmentHash, m_uClipMarkerHash, 0u);
            if (!pxAttachmentManager->IsAttachmentLinked(m_uAmmoClipAttachmentHash)) {
                pxAttachmentManager->UnhideAttachment(m_uAmmoClipAttachmentHash);
            }
            if (GetWeaponType() == SNIPER2_WT_RPG && m_uRoundMarkerHash != 0u) { if (pxAttachmentManager->GetAttachmentMarkerID(m_uAmmoRoundAttachmentHash) != m_uRoundMarkerHash) {
                    pxAttachmentManager->MoveAttachment(m_uAmmoRoundAttachmentHash, m_uRoundMarkerHash, 0u); pxAttachmentManager->HideAttachment(m_uAmmoRoundAttachmentHash);
                } }
        } }
} // pdbx: the closing brace's line entry is line 2128
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetCurrentCameraFOV is line 2131, but line 2133 is the first free one
// match: 0x016CC530
// Sniper2_InventoryWeapon_RangedWeapon::GetCurrentCameraFOV
float Sniper2_InventoryWeapon_RangedWeapon::GetCurrentCameraFOV() const
{
    if (GetParentSystem().IsPlayer()) {
        if (GetParentSystem().GetParentClientActor()) {
            if (GetParentSystem().GetParentClientActor()->GetActorCamera()) {
                return GetParentSystem().GetParentClientActor()->GetActorCamera()->GetCameraFOV();
            }
        }
    }
    return m_fWeaponZoomMin;
} // pdbx: the closing brace's line entry is line 2140
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetCurrentCameraFOVScaledForGraph is line 2143, but line 2147 is the first free one






// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::HandleStartFiringEffects is line 2159, but line 2169 is the first free one

// match: 0x016CC650
// Sniper2_InventoryWeapon_RangedWeapon::GetCurrentCameraFOVScaledForGraph
float Sniper2_InventoryWeapon_RangedWeapon::GetCurrentCameraFOVScaledForGraph() const
{
    float fScaledZoom = (Asura_Maths::RadToDeg(GetCurrentCameraFOV()) - m_fWeaponZoomMax) / (m_fWeaponZoomMin - m_fWeaponZoomMax);






    if (fScaledZoom > 1.0f) {
        return 1.0f;
    } else {
        if (0.0f > fScaledZoom) {
            return 0.0f;
        }
    }
    return fScaledZoom;
} // pdbx: the closing brace's line entry is line 2156

// match: 0x016CC740
// Sniper2_InventoryWeapon_RangedWeapon::HandleStartFiringEffects
void Sniper2_InventoryWeapon_RangedWeapon::HandleStartFiringEffects(const unsigned int uUsageType)
{
    // pdbx: partial lift (4 of 46 instructions unrecognised)
    float fRecoil;
    if (m_pxClientEffectsHandler == NULL) {
        return;
    }
    if (!IsEmpty()) {
        if (m_pxWeaponRecoil != NULL) { // unrec +0x0069: push ecx
            // unrec +0x006A: fstp dword ptr [esp]
            // unrec +0x0076: call 0xaf0715
            // unrec +0x007B: fstp dword ptr [ebp - 0xdc]
        } else { }
        fRecoil = 0.0f; m_pxClientEffectsHandler->DoWeaponRecoilGrunt(fRecoil);
        m_fGruntTimer = 1.0f; m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_BEGIN);
    } m_bStartedFireLoop = false;
} // pdbx: the closing brace's line entry is line 2174
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::HandleFireShotEffects is line 2179, but line 2194 is the first free one
// match: 0x016CC880
// Sniper2_InventoryWeapon_RangedWeapon::HandleFireShotEffects
void Sniper2_InventoryWeapon_RangedWeapon::HandleFireShotEffects(const unsigned int uUsageType)
{
    // pdbx: partial lift (4 of 127 instructions unrecognised)
    Sniper2_ClientEntity_Actor *pxClientActor;
    bool bScopedMode;
    const Sniper2_Player *pxPlayer;
    Sniper2_Actor_InputHandler *pxInputHandler;
    Sniper2_Actor_Camera *pxCamera;
    float fRecoil;
    bScopedMode = false;
    pxClientActor = GetParentSystem().GetParentClientActor();
    if (pxClientActor != NULL) {
        pxInputHandler = pxClientActor->GetInputHandler();
        if (pxInputHandler != NULL) {
            bScopedMode = pxInputHandler->IsScoped();
            pxCamera = pxClientActor->GetActorCamera();
            if (pxCamera != NULL) {
                if (pxCamera->GetCurrentMode() == Sniper2_Actor_Camera::FIRST_PERSON_CAM) {
                    if (m_pxWeaponRecoil != NULL) {
                        // unrec +0x00A6: push ecx
                        // unrec +0x00A7: fstp dword ptr [esp]
                        // unrec +0x00B3: call 0xaf0715
                        // unrec +0x00B8: fstp dword ptr [ebp - 0x118]
                    } else {
                    }
                    fRecoil = 0.0f;
                    pxInputHandler->TriggerWeaponRecoil(fRecoil);
                }
            }
        }
    }
    if (m_pxClientEffectsHandler == NULL) {
        return;
    }
    pxPlayer = Sniper2_Game_Core::GetPlayer();
    if (bScopedMode) {
        if (pxPlayer != NULL) {
            if (pxPlayer->IsBulletCamActive()) {
                if (!pxPlayer->GetBulletCamera().IsHandlingMuzzleFlash(GetParentSystem().GetOwnerGuid())) {
                    m_pxClientEffectsHandler->DoMuzzleFlash(0u);
                }
            }
        }
        if (IsEmpty()) {
            m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_SHOT_LAST);
        } else {
            m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_SHOT);
        }
        m_pxClientEffectsHandler->DoRecoilCameraShake(GetParentSystem().GetOwnerGuid());
        if (IsEmpty()) {
            m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_IDLE_EMPTY);
        }
    }
} // pdbx: the closing brace's line entry is line 2233
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::UpdateFireEffects is line 2236, but line 2251 is the first free one
// match: 0x016CCB40
// Sniper2_InventoryWeapon_RangedWeapon::UpdateFireEffects
void Sniper2_InventoryWeapon_RangedWeapon::UpdateFireEffects(const unsigned int uUsageType)
{
    // pdbx: partial lift (4 of 94 instructions unrecognised)
    float fRecoil;
    if (m_pxClientEffectsHandler == NULL) {
        return;
    }
    if (!IsEmpty() && !m_bStartedFireLoop) {
        if (!m_pxClientEffectsHandler->IsWeaponAnimPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_BEGIN)) {
            m_bStartedFireLoop = true;
            m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_LOOP);
        }
    }
    m_pxClientEffectsHandler->UpdateEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_LOOP);
    if (uUsageType == 2u) {
        if (!IsEmpty()) {
            m_fGruntTimer = Asura_Maths::Max<float>(0.0f, m_fGruntTimer - Asura_Timers::GetGameTimeSlice());
            if (m_fGruntTimer == 0.0f) {
                if (m_pxWeaponRecoil != NULL) {
                    // unrec +0x013A: push ecx
                    // unrec +0x013B: fstp dword ptr [esp]
                    // unrec +0x0147: call 0xaf0715
                    // unrec +0x014C: fstp dword ptr [ebp - 0xf4]
                } else {
                }
                fRecoil = 0.0f;
                m_pxClientEffectsHandler->DoWeaponRecoilGrunt(fRecoil);
                m_fGruntTimer = 1.0f;
            }
        }
    }
} // pdbx: the closing brace's line entry is line 2264
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::HandleStopFiringEffects is line 2273, but line 2286 is the first free one

























// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::ChangeItemLocation is line 2292, but line 2312 is the first free one











// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::IsAttachIDCritical is line 2314, but line 2338 is the first free one

// match: 0x016CCD60
// Sniper2_InventoryWeapon_RangedWeapon::HandleStopFiringEffects
void Sniper2_InventoryWeapon_RangedWeapon::HandleStopFiringEffects(const unsigned int uUsageType)
{
    if (m_pxClientEffectsHandler != NULL) {

        bool bIsMovingWithRifle = false;
        Sniper2_ClientEntity_Actor *pxClientActor = GetParentSystem().GetParentClientActor();
        if (pxClientActor != NULL) {

            bIsMovingWithRifle = GetWeaponSlot() == 0 && pxClientActor->IsProned() && pxClientActor->GetMovementSpeed() != SNIPER2_MOVESPEED_IDLE;
        }


        if (m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_LOOP) || m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_BEGIN) || bIsMovingWithRifle) {

            m_pxClientEffectsHandler->StopEffect(bIsMovingWithRifle);
        }
    }
}

// match: 0x016CCEC0
// Sniper2_InventoryWeapon_RangedWeapon::ChangeItemLocation
void Sniper2_InventoryWeapon_RangedWeapon::ChangeItemLocation(const unsigned int uNewMarkerPointID)
{
    Asura_AnimationAttachment *pxWeaponAnimAttachment;
    const Sniper2_ClientEntity_PhysicalObject *pxActor;
    const Asura_PhysicalObject_AttachmentManager *pxAttachmentManager;
    Sniper2_Inventory_Item::ChangeItemLocation(uNewMarkerPointID);
    if (m_pxClientEffectsHandler != NULL) {
        pxWeaponAnimAttachment = NULL;
        pxActor = GetParentSystem().GetParentClient();
        if (pxActor != NULL) {
            pxAttachmentManager = pxActor->GetAttachmentManager();




            if (pxAttachmentManager != NULL) {
                pxWeaponAnimAttachment = pxAttachmentManager->GetAnimationAttachment(GetAttachmentID());
            }
        }
        m_pxClientEffectsHandler->SetWeaponAnimAttachment(pxWeaponAnimAttachment);
    }
} // pdbx: the closing brace's line entry is line 2311

// match: 0x016CCFB0
// Sniper2_InventoryWeapon_RangedWeapon::IsAttachIDCritical
bool Sniper2_InventoryWeapon_RangedWeapon::IsAttachIDCritical(unsigned int uAttachID) const
{
    if (GetWeaponType() == SNIPER2_WT_RPG) {
        return uAttachID == m_uAmmoRoundAttachmentHash;
    } return false;
} // pdbx: the closing brace's line entry is line 2320
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetCriticalInventoryItem is line 2323, but line 2348 is the first free one
// match: 0x016CD030
// Sniper2_InventoryWeapon_RangedWeapon::GetCriticalInventoryItem
unsigned int Sniper2_InventoryWeapon_RangedWeapon::GetCriticalInventoryItem() const
{
    if (GetWeaponType() == SNIPER2_WT_RPG) {
        return GetPrimaryProjectile();
    } return 0u;
} // pdbx: the closing brace's line entry is line 2329
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::PlayEffectAsMuzzleFlash is line 2332, but line 2358 is the first free one
// match: 0x016CD0E0
// Sniper2_InventoryWeapon_RangedWeapon::PlayEffectAsMuzzleFlash
void Sniper2_InventoryWeapon_RangedWeapon::PlayEffectAsMuzzleFlash(unsigned int uEffectHash)
{
    if (m_pxClientEffectsHandler != NULL) {
        m_pxClientEffectsHandler->DoMuzzleFlash(uEffectHash); }
} // pdbx: the closing brace's line entry is line 2337
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::NeedsRenderingWithEntity is line 2340, but line 2367 is the first free one
// match: 0x016CD150
// Sniper2_InventoryWeapon_RangedWeapon::NeedsRenderingWithEntity
bool Sniper2_InventoryWeapon_RangedWeapon::NeedsRenderingWithEntity() const
{
    return (m_pxCasingEmitter != NULL && m_pxCasingEmitter->NeedsRender()) || (m_pxAmmoClipEmitter != NULL && m_pxAmmoClipEmitter->NeedsRender());
} // pdbx: the closing brace's line entry is line 2343
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::RenderWithEntity is line 2346, but line 2380 is the first free one
// match: 0x016CD250
// Sniper2_InventoryWeapon_RangedWeapon::RenderWithEntity
void Sniper2_InventoryWeapon_RangedWeapon::RenderWithEntity()
{
    RenderEmitters();
} // pdbx: the closing brace's line entry is line 2348
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::CalculateFiringData is line 2352, but line 2387 is the first free one
























































































































// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::CalculateFiringTarget is line 2478, but line 2502 is the first free one



// match: 0x016CD980
// Sniper2_InventoryWeapon_RangedWeapon::CalculateFiringTarget
float Sniper2_InventoryWeapon_RangedWeapon::CalculateFiringTarget(const float fMaxRange, const Asura_Vector_3 &xFirePosition, const Asura_Matrix_3x3 &xFireOrientation, Asura_Vector_3 &xTargetPosition) const
{

    const Asura_LOS_OutputData *pxLOSOutputData;
    xTargetPosition = xFirePosition;
    Asura_LOS_InputData xInputLOS(xFirePosition, xFireOrientation.GetColumn2(), GetParentSystem().GetOwnerGuid(), fMaxRange);
    pxLOSOutputData = Asura_LOS::TestAgainstEverything(&xInputLOS);
    const float fRange = pxLOSOutputData->m_fDistanceToIntersection;
    xTargetPosition += xFireOrientation.GetColumn2() * fRange;
    return fRange;
} // pdbx: the closing brace's line entry is line 2491
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::CalculateFiringDataForCamera is line 2497, but line 2516 is the first free one



















































































































// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::CalculateAimPoint is line 2583, but line 2632 is the first free one


































// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::FireShot is line 2619, but line 2667 is the first free one

// match: 0x016CE260
// Sniper2_InventoryWeapon_RangedWeapon::CalculateAimPoint
void Sniper2_InventoryWeapon_RangedWeapon::CalculateAimPoint(Asura_Vector_3 &xAimPoint, const Asura_Vector_3 &xTargetVelocity) const
{
    float fRange;
    float fTime;
    Sniper2_ClientEntity_PhysicalObject *pxOwner;
    float fMuzzleVelocity;
    float fDistance;
    float fNextLOSRange;
    pxOwner = GetParentSystem().GetParentClient();
    if (pxOwner == NULL) {
        return;
    }
    Asura_Vector_3 xStartPos(0.0f, 0.0f, 0.0f);
    GetShotStartPosition(xStartPos, NULL, false);
    fRange = (xAimPoint - xStartPos).Magnitude();
    fTime = 1.0f;
    if (m_fMuzzleVelocity > 0.0f) {
        fTime = fRange / m_fMuzzleVelocity;
    }
    xAimPoint += xTargetVelocity * fTime;
    Asura_Vector_3 xDirection = xAimPoint - xStartPos;
    fRange = xDirection.Normalise();
    fDistance = 0.0f;
    Asura_Vector_3 xCurrentPos(xStartPos);
    fMuzzleVelocity = m_fMuzzleVelocity;
    while (fRange > fDistance) {
        fNextLOSRange = dvs_fShotLOSStep;
        fNextLOSRange = Asura_Maths::Min<float>(fNextLOSRange, fRange - fDistance);
        fDistance = FindBulletImpact(xCurrentPos, xDirection, fNextLOSRange, &fMuzzleVelocity, NULL, false) + fDistance;
    }
    xAimPoint += xAimPoint - xCurrentPos;
} // pdbx: the closing brace's line entry is line 2615



































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForRange is line 4314, but line 4362 is the first free one
// match: 0x016D4CC0
// Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForRange
float Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForRange(float fRange)
{
    // pdbx: partial lift (4 of 49 instructions unrecognised)
    float fMultiplier;
    unsigned int u;
    float fParametric;
    float fLowerMultiplier;
    float fLowerRange;
    fMultiplier = Sniper2_InventoryWeapon_RangedWeapon::s_afScoreRangeMultipliers[4];
    u = 0u;
    for (; u + 1 < 5u; u = u + 1) {
        if (Sniper2_InventoryWeapon_RangedWeapon::s_afScoreRanges[u] > fRange) {
            fLowerRange = 0.0f;
            if (u > 0u) {
                // unrec +0x0078: movss xmm0, dword ptr [eax*4 + 0x1a38e14]
                // unrec +0x0081: movss dword ptr [ebp - 0x20], xmm0
            } fParametric = fRange - fLowerRange;
            fParametric = fParametric / (Sniper2_InventoryWeapon_RangedWeapon::s_afScoreRanges[u] - fLowerRange); fLowerMultiplier = 1.0f;
            if (u > 0u) { // unrec +0x00CA: movss xmm0, dword ptr [eax*4 + 0x1a38e28]
                // unrec +0x00D3: movss dword ptr [ebp - 0x38], xmm0
            }
            fMultiplier = (Sniper2_InventoryWeapon_RangedWeapon::s_afScoreRangeMultipliers[u] - fLowerMultiplier) * fParametric; fMultiplier = fMultiplier + fLowerMultiplier;
            break; }
    } return fMultiplier;
} // pdbx: the closing brace's line entry is line 4339
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForLocations is line 4342, but line 4396 is the first free one
// match: 0x016D4E20
// Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForLocations
float Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForLocations(const Sniper2_DetailedLOS_Result *pxDetailedLOS)
{
    float fMaxMultiplier;
    unsigned int u;
    float fMultiplier;
    SNIPER2_BODY_PART eBodyPart;
    fMaxMultiplier = 1.0f;
    u = 0u;
    for (; u < pxDetailedLOS->m_uNumBones; u = u + 1) {
        if (pxDetailedLOS->m_pbBonesHit[u]) {
            fMultiplier = 1.0f;
            eBodyPart = Sniper2_ClientEntity_Actor::GetBodyPartFromBoneID(u);
            if (eBodyPart <= SNIPER2_BODY_PART_LEFT_LOWERLEG) {
                fMultiplier = Sniper2_InventoryWeapon_RangedWeapon::s_fLegScore;
            } else {
                if (eBodyPart <= SNIPER2_BODY_PART_LEFT_LOWERARM) {
                    fMultiplier = Sniper2_InventoryWeapon_RangedWeapon::s_fArmScore;
                } else {
                    if (eBodyPart == SNIPER2_BODY_PART_HEAD) {
                        fMultiplier = Sniper2_InventoryWeapon_RangedWeapon::s_fHeadScore;
                    } else {
                        if (eBodyPart == SNIPER2_BODY_PART_CHEST) {
                            fMultiplier = Sniper2_InventoryWeapon_RangedWeapon::s_fChestScore;
                        } else {
                            fMultiplier = Sniper2_InventoryWeapon_RangedWeapon::s_fAbdoScore;
                        }
                    }
                }
            }
            if (fMultiplier > fMaxMultiplier) {
                fMaxMultiplier = fMultiplier;
            }
        }
    }
    return fMaxMultiplier;
} // pdbx: the closing brace's line entry is line 4377
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetDamageResistanceForLocations is line 4380, but line 4435 is the first free one






































// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForMultiKill is line 4426, but line 4486 is the first free one

// match: 0x016D4F80
// Sniper2_InventoryWeapon_RangedWeapon::GetDamageResistanceForLocations
float Sniper2_InventoryWeapon_RangedWeapon::GetDamageResistanceForLocations(const Sniper2_DetailedLOS_Result *pxDetailedLOS, unsigned int uDamageType)
{
    unsigned int uLegDamageResistance;
    const Asura_Blueprint *pxWeaponDiff;
    float fResistance;
    unsigned int uGutDamageResistance;
    unsigned int uArmDamageResistance;
    unsigned int uChestDamageResistance;
    unsigned int uHeadDamageResistance;
    unsigned int u;
    float fMultiplier;
    SNIPER2_BODY_PART eBodyPart;
    pxWeaponDiff = Sniper2_Settings::GetDifficultyBPWeapon();
    uHeadDamageResistance = Sniper2_Blueprint_Helpers::GetParameterAsHash(pxWeaponDiff, 0x3596B2C8, 0u);
    uChestDamageResistance = Sniper2_Blueprint_Helpers::GetParameterAsHash(pxWeaponDiff, 0xF19D69E9, 0u);
    uGutDamageResistance = Sniper2_Blueprint_Helpers::GetParameterAsHash(pxWeaponDiff, 0x1D2FEA2E, 0u);
    uArmDamageResistance = Sniper2_Blueprint_Helpers::GetParameterAsHash(pxWeaponDiff, 0xC8D6E744, 0u);
    uLegDamageResistance = Sniper2_Blueprint_Helpers::GetParameterAsHash(pxWeaponDiff, 0xBFC56AF6, 0u);
    fResistance = 0.0f;
    u = 0u;
    for (; u < pxDetailedLOS->m_uNumBones; u = u + 1) {
        if (pxDetailedLOS->m_pbBonesHit[u]) {
            fMultiplier = 1.0f;
            eBodyPart = Sniper2_ClientEntity_Actor::GetBodyPartFromBoneID(u);
            if (eBodyPart <= SNIPER2_BODY_PART_LEFT_LOWERLEG) {
                fMultiplier = Sniper2_EntityDamage_RequestVictim::GetDamageResistanceFromBP(uLegDamageResistance, uDamageType);
            } else {
                if (eBodyPart <= SNIPER2_BODY_PART_LEFT_LOWERARM) {
                    fMultiplier = Sniper2_EntityDamage_RequestVictim::GetDamageResistanceFromBP(uArmDamageResistance, uDamageType);
                } else {
                    if (eBodyPart == SNIPER2_BODY_PART_HEAD) {
                        fMultiplier = Sniper2_EntityDamage_RequestVictim::GetDamageResistanceFromBP(uHeadDamageResistance, uDamageType);
                    } else {
                        if (eBodyPart == SNIPER2_BODY_PART_CHEST) {
                            fMultiplier = Sniper2_EntityDamage_RequestVictim::GetDamageResistanceFromBP(uChestDamageResistance, uDamageType);
                        } else {
                            fMultiplier = Sniper2_EntityDamage_RequestVictim::GetDamageResistanceFromBP(uGutDamageResistance, uDamageType);
                        }
                    }
                }
            }
            if (fMultiplier > fResistance) {
                fResistance = fMultiplier;
            }
        }
    }
    return fResistance;
} // pdbx: the closing brace's line entry is line 4423

// match: 0x016D5190
// Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForMultiKill
float Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForMultiKill(unsigned int uKills)
{
    if (uKills >= 1u) {
        uKills = uKills - 1;
    }
    return 1.0f + uKills * Sniper2_InventoryWeapon_RangedWeapon::s_fMultiKillMultiplier;
} // pdbx: the closing brace's line entry is line 4433
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForKillStreak is line 4436, but line 4496 is the first free one
// match: 0x016D5200
// Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForKillStreak
float Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForKillStreak(unsigned int uStreak)
{
    uStreak = Asura_Maths::Min<unsigned int>(uStreak, Sniper2_InventoryWeapon_RangedWeapon::s_uMaximumKillStreakForScore); return 1.0f + uStreak * Sniper2_InventoryWeapon_RangedWeapon::s_fKillStreakMultiplier;
} // pdbx: the closing brace's line entry is line 4440
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForDifficulty is line 4443, but line 4504 is the first free one
// match: 0x016D5290
// Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForDifficulty
float Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForDifficulty()
{
    const Asura_Blueprint *pxWeaponDiff;
    const Asura_Blueprint *pxTacticalDiff;
    float fScoreDifficultyMultiplier;
    const Asura_Blueprint *pxAIDiff;
    fScoreDifficultyMultiplier = 1.0f;
    pxAIDiff = Sniper2_Settings::GetDifficultyBPAI();
    fScoreDifficultyMultiplier = Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxAIDiff, 0x97E32DD3, 1.0f) * fScoreDifficultyMultiplier;
    pxWeaponDiff = Sniper2_Settings::GetDifficultyBPWeapon();
    fScoreDifficultyMultiplier = Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxWeaponDiff, 0x97E32DD3, 1.0f) * fScoreDifficultyMultiplier; pxTacticalDiff = Sniper2_Settings::GetDifficultyBPTactical();
    fScoreDifficultyMultiplier = Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxTacticalDiff, 0x97E32DD3, 1.0f) * fScoreDifficultyMultiplier; return fScoreDifficultyMultiplier;
} // pdbx: the closing brace's line entry is line 4456
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::AdjustBulletCamScore is line 4459, but line 4522 is the first free one
// match: 0x016D5370
// Sniper2_InventoryWeapon_RangedWeapon::AdjustBulletCamScore
float Sniper2_InventoryWeapon_RangedWeapon::AdjustBulletCamScore(float fBaseScore)
{
    float fAdjustedScore;
    const Sniper2_Player *pxPlayer;
    fAdjustedScore = fBaseScore;
    pxPlayer = Sniper2_Game_Core::GetPlayer();
    if (pxPlayer != NULL) {
        fAdjustedScore = pxPlayer->GetCurrentBulletCamScoreMultiplier() * fAdjustedScore;
    }
    return fAdjustedScore;
} // pdbx: the closing brace's line entry is line 4470
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetImpactSurface is line 4474, but line 4536 is the first free one

// match: 0x016D53F0
// Sniper2_InventoryWeapon_RangedWeapon::GetImpactSurface
unsigned int Sniper2_InventoryWeapon_RangedWeapon::GetImpactSurface(const unsigned int uSurface, const bool bHeadshot, const bool bFatal)
{
    if (uSurface == 0x2E39A2) {
        if (bHeadshot) {
            return 0xBD8CB8DA;
        }
        if (bFatal) {
            return 0x5CB3504;
        }
    }
    return uSurface;
} // pdbx: the closing brace's line entry is line 4487
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::CheckAndHandleWhizzBy is line 4491, but line 4551 is the first free one





















































































// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::FindBulletImpact is line 4580, but line 4637 is the first free one









































































































// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetBulletStartMarker is line 4683, but line 4710 is the first free one


// match: 0x016D60E0
// Sniper2_InventoryWeapon_RangedWeapon::GetBulletStartMarker
unsigned int Sniper2_InventoryWeapon_RangedWeapon::GetBulletStartMarker() const
{
    const Sniper2_ClientEntity_Actor *pxClientActor;
    pxClientActor = GetParentSystem().GetParentClientActor();
    if (pxClientActor != NULL) {
        if (pxClientActor->IsLocalPlayer()) {
            if (pxClientActor->GetInputHandler()) {
                if (pxClientActor->GetInputHandler()->IsScoped()) {
                    return 0u;
                }
            }
        }
    } else {
        if (Sniper2_ClientEntity_Turret::FindEntity(GetParentSystem().GetOwnerGuid())) {
            return 0x1A7D2;
        }
    }
    if (m_uBulletFirePosMarkerHash != 0u) {
        return m_uBulletFirePosMarkerHash;
    }
    return 0xF650EB61;
} // pdbx: the closing brace's line entry is line 4711






// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetMaxRange is line 4714, but line 4735 is the first free one
// match: 0x016D61F0
// Sniper2_InventoryWeapon_RangedWeapon::GetMaxRange
float Sniper2_InventoryWeapon_RangedWeapon::GetMaxRange() const
{
    if (!GetWeaponSlot()) {
        return dvs_fShotLOSStep * 20.0f;
    }
    return 500.0f;
} // pdbx: the closing brace's line entry is line 4720
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::UpdatePlayerAimData is line 4723, but line 4745 is the first free one



































































// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetShotStartPosition is line 4792, but line 4812 is the first free one
// match: 0x016D6A20
// Sniper2_InventoryWeapon_RangedWeapon::GetShotStartPosition
void Sniper2_InventoryWeapon_RangedWeapon::GetShotStartPosition(Asura_Vector_3 &xStartPos, Asura_Matrix_3x3 *pxStartOri, bool bForceGun) const
{
    // pdbx: partial lift (39 of 182 instructions unrecognised)
    unsigned int uMarkerPoint;
    const Sniper2_ClientEntity_PhysicalObject *pxClientActor; static unsigned char ucIgnore;
    uMarkerPoint = GetBulletStartMarker();
    if (uMarkerPoint == 0u) { xStartPos = *Asura_Camera::GetPosition();
        if (pxStartOri != NULL) { pxStartOri->operator=(*Asura_Camera::GetOrientation());
        } return;
    } pxClientActor = GetParentSystem().GetParentClient();
    if (pxClientActor != NULL) { // unrec +0x008C: mov ecx, dword ptr [eax + 4]
        // unrec +0x008F: mov edx, dword ptr [ecx + 8]
        // unrec +0x0095: lea ecx, [eax + edx + 4]
        // unrec +0x0099: call 0xae371d
        // unrec +0x009E: movzx ecx, al
        // unrec +0x00A1: test ecx, ecx
        // unrec +0x00A3: jne 0x16d6bbe
        AsuraAssert_CheckForInitialise();
        if (ucIgnore != g_ucAssertIgnoreCounter && (1 & 1) != 0) {
            const bool bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\inventory\\items\\weapons\\sniper2_inventoryweapon_rangedweapon.cpp", 4792 + 17, "false", &ucIgnore);
            if (bSetupOK) { // unrec +0x00F7: mov ecx, dword ptr [eax + 4]
                // unrec +0x00FA: mov edx, dword ptr [ecx + 8]
                // unrec +0x0100: lea ecx, [eax + edx + 4]
                // unrec +0x0104: call 0xae7606
                // unrec +0x0109: mov ecx, eax
                // unrec +0x010B: call 0xae1620
                // unrec +0x0110: push eax
                // unrec +0x011A: call 0xaff8c8
                // unrec +0x0122: movzx edx, al
                // unrec +0x0125: test edx, edx
                // unrec +0x0127: je 0x16d6b4a
                // unrec +0x0129: int3
            }
        } // unrec +0x012D: mov ecx, dword ptr [eax + 4]
        // unrec +0x0130: mov edx, dword ptr [ecx + 8]
        // unrec +0x0136: mov ecx, dword ptr [eax + 4]
        // unrec +0x0139: mov eax, dword ptr [ecx + 8]
        // unrec +0x013F: lea ecx, [ecx + eax + 4]
        // unrec +0x0146: mov edx, dword ptr [eax + edx + 4]
        // unrec +0x014C: mov eax, dword ptr [edx + 4]
        // unrec +0x014F: call eax
        // unrec +0x0158: push eax
        // unrec +0x015C: call 0xae681e
        if (pxStartOri != NULL) { // unrec +0x016A: mov ecx, dword ptr [eax + 4]
            // unrec +0x016D: mov edx, dword ptr [ecx + 8]
            // unrec +0x0173: mov ecx, dword ptr [eax + 4]
            // unrec +0x0176: mov eax, dword ptr [ecx + 8]
            // unrec +0x017C: lea ecx, [ecx + eax + 4]
            // unrec +0x0183: mov edx, dword ptr [eax + edx + 4]
            // unrec +0x0189: mov eax, dword ptr [edx + 8]
            // unrec +0x018C: call eax
            // unrec +0x0195: push eax
            // unrec +0x0199: call 0xae07bb
        } if (!bForceGun) {
            if (GetParentSystem().IsPlayer()) { if (GetWeaponType() != SNIPER2_WT_RPG) {
                    if (GetWeaponType() != SNIPER2_WT_MG) { xStartPos -= *Asura_Camera::GetPosition();
                        xStartPos = Asura_Camera::GetOrientation()->ApplyTranspose(xStartPos); xStartPos.x = (1.0f - dvs_fSniper2_PlayerShotFromCameraParametric) * xStartPos.x;
                        xStartPos.y = (1.0f - dvs_fSniper2_PlayerShotFromCameraParametric) * xStartPos.y; xStartPos = Asura_Camera::GetPosition()->operator+(xStartPos * *Asura_Camera::GetOrientation());
                        if (pxStartOri != NULL) { pxStartOri->operator=(*Asura_Camera::GetOrientation());
                        } }
                } }
        } }
} // pdbx: the closing brace's line entry is line 4832
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetSurfaceParametersForBulletImpact_FromMaterial is line 4841, but line 4897 is the first free one
// match: 0x016D6D80
// Sniper2_InventoryWeapon_RangedWeapon::GetSurfaceParametersForBulletImpact_FromMaterial
void Sniper2_InventoryWeapon_RangedWeapon::GetSurfaceParametersForBulletImpact_FromMaterial(unsigned int uMaterialID, float *pfPenetrationStrength, float *pfPenetrationStrengthPerMetre, float *pfRicochetDampen, float *pfRicochetMinAngle, float *pfRicochetMaxAngle, float *pfDeflectionStrength)
{
    const Asura_MaterialResponse *pxMaterial; unsigned int uSurfaceTypeID;
    pxMaterial = Asura_MaterialResponse_System::GetMaterialByHashID(uMaterialID, true); uSurfaceTypeID = 0u;
    if (pxMaterial != NULL) { uSurfaceTypeID = pxMaterial->GetSurfaceTypeHash();
        GetSurfaceParametersForBulletImpact_FromSurface(uSurfaceTypeID, pfPenetrationStrength, pfPenetrationStrengthPerMetre, pfRicochetDampen, pfRicochetMinAngle, pfRicochetMaxAngle, pfDeflectionStrength); }
} // pdbx: the closing brace's line entry is line 4857
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetSurfaceParametersForBulletImpact_FromSurface is line 4866, but line 4911 is the first free one
// match: 0x016D6E30
// Sniper2_InventoryWeapon_RangedWeapon::GetSurfaceParametersForBulletImpact_FromSurface
void Sniper2_InventoryWeapon_RangedWeapon::GetSurfaceParametersForBulletImpact_FromSurface(unsigned int uSurfaceTypeID, float *pfPenetrationStrength, float *pfPenetrationStrengthPerMetre, float *pfRicochetDampen, float *pfRicochetMinAngle, float *pfRicochetMaxAngle, float *pfDeflectionStrength)
{
    // pdbx: partial lift (8 of 106 instructions unrecognised)
    Asura_Blueprint *pxBlueprint;
    if (uSurfaceTypeID != 0u) {
        pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xAC705D67, uSurfaceTypeID);
        if (pxBlueprint != NULL) {
            Asura_Value xValue;
            if (pfPenetrationStrength != NULL) {
                if (pxBlueprint->GetParameterValueByHashID(0xD47D6827, xValue)) {
                    *pfPenetrationStrength = xValue.GetFloatValue();
                }
            }
            if (pfPenetrationStrengthPerMetre != NULL) {
                if (pxBlueprint->GetParameterValueByHashID(0x85137739, xValue)) {
                    *pfPenetrationStrengthPerMetre = xValue.GetFloatValue();
                }
            }
            if (pfRicochetDampen != NULL) {
                if (pxBlueprint->GetParameterValueByHashID(0xAA831F4, xValue)) {
                    *pfRicochetDampen = xValue.GetFloatValue();
                }
            }
            if (pfRicochetMinAngle != NULL) {
                if (pxBlueprint->GetParameterValueByHashID(0xB17780DF, xValue)) {
                    // unrec +0x00FA: push ecx
                    // unrec +0x00FB: fstp dword ptr [esp]
                    // unrec +0x00FE: call 0x16c76a0
                    // unrec +0x0109: fstp dword ptr [eax]
                }
            }
            if (pfRicochetMaxAngle != NULL) {
                if (pxBlueprint->GetParameterValueByHashID(0x1B561D0D, xValue)) {
                    // unrec +0x0131: push ecx
                    // unrec +0x0132: fstp dword ptr [esp]
                    // unrec +0x0135: call 0x16c76a0
                    // unrec +0x0140: fstp dword ptr [eax]
                }
            }
            if (pfDeflectionStrength != NULL) {
                if (pxBlueprint->GetParameterValueByHashID(0xB7FB44E1, xValue)) {
                    *pfDeflectionStrength = xValue.GetFloatValue();
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 4907
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::SendCreateProjectileMessage is line 4911, but line 4961 is the first free one

















// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::ShouldAllowReload is line 4959, but line 5010 is the first free one

// match: 0x016D7060
// Sniper2_InventoryWeapon_RangedWeapon::SendCreateProjectileMessage
void Sniper2_InventoryWeapon_RangedWeapon::SendCreateProjectileMessage(const Asura_Vector_3 &xShotDirection)
{
    // pdbx: partial lift (5 of 128 instructions unrecognised)
    unsigned int uOwnerGuid;
    Asura_Message *pxMessage;
    static unsigned char ucIgnore;
    Sniper2_Message_CreateGenericProjectile *pxData;
    Sniper2_ClientEntity_Actor *pxActor;
    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager;
    uOwnerGuid = GetParentSystem().GetOwnerGuid();
    pxMessage = Asura_Network::CreateMessage(32831, 60u, 0, NULL);
    ASURA_ASSERT(pxMessage != NULL, "Unable to create message");
    if (pxMessage != NULL) {
        Asura_Vector_3 xOrigin;
        Asura_Quat xOrientation;
        Asura_Matrix_3x3 xOriMat;
        GetShotStartPosition(xOrigin, NULL, false);
        Asura_Maths::OrientationFromDirection(xOriMat, xShotDirection);
        xOrientation.FromMatrix(xOriMat);
        pxData = static_cast<Sniper2_Message_CreateGenericProjectile *>(pxMessage->GetData());
        pxData->SetProjectileHash(GetPrimaryProjectile());
        pxData->SetPosition(xOrigin);
        pxData->SetActorVelocity(Asura_Maths::ZeroVector3);
        pxData->SetDamageScale(1.0f);
        pxData->SetLaunch(true);
        pxData->SetOrientation(xOrientation);
        pxData->SetTargetGuid(999u);
        pxData->SetExplodeImmediately(false);
        pxMessage->SetToGuid(uOwnerGuid);
        pxMessage->SetFromGuid(uOwnerGuid);
        Asura_Network::Send(pxMessage, true, true);
        pxActor = GetParentSystem().GetParentClientActor();
        if (pxActor != NULL) {
            // unrec +0x01BA: mov ecx, dword ptr [eax + 4]
            // unrec +0x01BD: mov edx, dword ptr [ecx + 8]
            // unrec +0x01C6: lea ecx, [eax + edx + 4]
            // unrec +0x01CA: call 0xadf316
            // unrec +0x01CF: mov dword ptr [ebp - 0x164], eax
        } else {
        }
        pxAttachmentManager = NULL;
        if (pxAttachmentManager != NULL) {
            pxAttachmentManager->HideAttachment(m_uAmmoRoundAttachmentHash);
        }
    }
} // pdbx: the closing brace's line entry is line 4956

// match: 0x016D7430
// Sniper2_InventoryWeapon_RangedWeapon::ShouldAllowReload
bool Sniper2_InventoryWeapon_RangedWeapon::ShouldAllowReload()
{
    bool bAllowReload;

    Sniper2_AmmoType *pxAmmo;
    bool bPrimaryAmmoAvailable;
    bAllowReload = false;
    const bool bPrimaryNotFull = IsFull() == IsFull();
    pxAmmo = GetAmmoTypePtr();
    if (pxAmmo != NULL) {
        bPrimaryAmmoAvailable = pxAmmo->GetAmmoQuantity() >= 1.0f;
        if (bPrimaryNotFull && bPrimaryAmmoAvailable) {
        } else {
        }
        bAllowReload = false;
    }
    if (!GetParentSystem().InfiniteAmmo()) {
        if (GetParentSystem().IsAIActor() && bPrimaryNotFull) {
        } else {
        }
        bAllowReload = bAllowReload | 0;
    }
    return bAllowReload;
} // pdbx: the closing brace's line entry is line 4976
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::ProcessPlayerInput is line 4979, but line 5037 is the first free one














































































































// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::StillFiring is line 5097, but line 5173 is the first free one
// match: 0x016D7DA0
// Sniper2_InventoryWeapon_RangedWeapon::StillFiring
bool Sniper2_InventoryWeapon_RangedWeapon::StillFiring() const
{
    const Sniper2_ClientEntity_Actor *pxClientActor;
    if (GetParentSystem().IsMaster()) {
        pxClientActor = GetParentSystem().GetParentClientActor();
        if (pxClientActor != NULL) {
            if (pxClientActor->IsMoveInProgress()) {
                if (!pxClientActor->DoesMoveAllowWeaponUsage()) {
                    return false; }
            } }
    } return m_bAttackHeld;
} // pdbx: the closing brace's line entry is line 5109
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetIgnoreNearbyObstructions is line 5112, but line 5191 is the first free one
// match: 0x016D7E80
// Sniper2_InventoryWeapon_RangedWeapon::GetIgnoreNearbyObstructions
bool Sniper2_InventoryWeapon_RangedWeapon::GetIgnoreNearbyObstructions() const
{
    return IsUsing(false) && GetCurrentUsageType() == 1u;
} // pdbx: the closing brace's line entry is line 5114
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::CheckForAutomaticReload is line 5117, but line 5200 is the first free one































// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::ReadFromChunkStream is line 5148, but line 5232 is the first free one








// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::WriteToChunkStream is line 5163, but line 5246 is the first free one

// match: 0x016D7F10
// Sniper2_InventoryWeapon_RangedWeapon::CheckForAutomaticReload
void Sniper2_InventoryWeapon_RangedWeapon::CheckForAutomaticReload()
{
    const Sniper2_Inventory_System &xParentSystem = GetParentSystem();

    if (xParentSystem.IsMaster()) {


        if (xParentSystem.IsAIActor()) {

            return;
        }

        const float fTimeInState = GetTimeInState();
        if (fTimeInState >= 0.1f && ReadyToAutoReloadNow()) {

            Sniper2_AmmoType *pxAmmo = GetAmmoTypePtr();
            if (pxAmmo != NULL) {

                bool bPrimaryAmmoAvailable = pxAmmo->GetAmmoQuantity() >= 1.0f;
                if (bPrimaryAmmoAvailable || GetParentSystem().InfiniteAmmo()) {

                    RequestUsing(1u, 0u);
                    m_bIsReloading = true;
                    Sniper2_Actor_HUDPromptHandler::AddCodeControlledTutorialPrompt(HP_ID_RELOAD, 999u);
                }
            }
        }
    }

}

// match: 0x016D80B0
// Sniper2_InventoryWeapon_RangedWeapon::ReadFromChunkStream
void Sniper2_InventoryWeapon_RangedWeapon::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<4> xHelper(xStream);
    if (!xHelper.ReadAndCheckVersion(6u)) {
        return;
    }
    Sniper2_Inventory_Item::ReadFromChunkStream(xStream);
    xHelper.Read<unsigned int>(4u, m_uMaxBurstBulletsToFire);
    xHelper.Read<unsigned int>(5u, m_uAmmoType, 0u);
    xHelper.Read<unsigned int>(6u, m_uCurrentAmmoQuantity);
} // pdbx: the closing brace's line entry is line 5160

// match: 0x016D81C0
// Sniper2_InventoryWeapon_RangedWeapon::WriteToChunkStream
void Sniper2_InventoryWeapon_RangedWeapon::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 6u;
    Sniper2_Inventory_Item::WriteToChunkStream(xStream);
    xStream << m_uMaxBurstBulletsToFire;
    xStream << m_uAmmoType;
    xStream << m_uCurrentAmmoQuantity;
} // pdbx: the closing brace's line entry is line 5171
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::WriteToClientCreateStream is line 5174, but line 5257 is the first free one
// match: 0x016D8270
// Sniper2_InventoryWeapon_RangedWeapon::WriteToClientCreateStream
void Sniper2_InventoryWeapon_RangedWeapon::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    Sniper2_InventoryItem_Weapon::WriteToClientCreateStream(xStream);
    xStream << m_uMaxBurstBulletsToFire;
    xStream << m_uAmmoType; xStream << m_uCurrentAmmoQuantity;
} // pdbx: the closing brace's line entry is line 5180
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::ReadFromClientCreateStream is line 5183, but line 5267 is the first free one
// match: 0x016D8310
// Sniper2_InventoryWeapon_RangedWeapon::ReadFromClientCreateStream
void Sniper2_InventoryWeapon_RangedWeapon::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream)
{
    Sniper2_InventoryItem_Weapon::ReadFromClientCreateStream(xStream);
    xStream >> m_uMaxBurstBulletsToFire;
    xStream >> m_uAmmoType; xStream >> m_uCurrentAmmoQuantity;
} // pdbx: the closing brace's line entry is line 5189
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetCurrentBaseSpread is line 5192, but line 5277 is the first free one
// match: 0x016D83B0
// Sniper2_InventoryWeapon_RangedWeapon::GetCurrentBaseSpread
float Sniper2_InventoryWeapon_RangedWeapon::GetCurrentBaseSpread() const
{
    float fSpread;
    fSpread = m_fBaseSpread;
    fSpread = GetCurrentSpreadMultiplier() * fSpread; return Asura_Maths::ClampToRange<float>(fSpread, m_fMinSpread, m_fMaxSpread);
} // pdbx: the closing brace's line entry is line 5198
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetCurrentSpreadMultiplier is line 5201, but line 5287 is the first free one
// match: 0x016D8480
// Sniper2_InventoryWeapon_RangedWeapon::GetCurrentSpreadMultiplier
float Sniper2_InventoryWeapon_RangedWeapon::GetCurrentSpreadMultiplier() const
{
    Sniper2_ClientEntity_Actor *pxActor;
    float fSpreadMultiplier;
    Sniper2_Actor_Camera *pxCamera;
    fSpreadMultiplier = 1.0f;
    pxActor = GetParentSystem().GetParentClientActor();
    if (pxActor != NULL) {
        if (pxActor->IsProned()) {
            fSpreadMultiplier = fSpreadMultiplier * m_fProneSpreadModifier;
        } else {
            if (pxActor->IsCrouching()) {
                fSpreadMultiplier = fSpreadMultiplier * m_fCrouchSpreadModifier;
            } else {
                fSpreadMultiplier = fSpreadMultiplier * m_fStandSpreadModifier;
            }
        }
        if (pxActor->GetMovementSpeed() == SNIPER2_MOVESPEED_SLOW) {
            fSpreadMultiplier = fSpreadMultiplier * m_fWalkSpreadModifier;
        } else {
            if (pxActor->GetMovementSpeed() >= SNIPER2_MOVESPEED_MEDIUM) {
                fSpreadMultiplier = fSpreadMultiplier * m_fRunSpreadModifier;
            }
        }
        if (pxActor->IsPlayer()) {
            pxCamera = pxActor->GetActorCamera();
            if (pxCamera != NULL) {
                if (pxCamera->GetCurrentMode() == Sniper2_Actor_Camera::ADS_CAM) {
                    fSpreadMultiplier = fSpreadMultiplier * m_fADSSpreadModifier;
                }
            }
        }
    }
    return fSpreadMultiplier;
} // pdbx: the closing brace's line entry is line 5245






// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetAISpreadVsDistanceModifier is line 5248, but line 5325 is the first free one



// match: 0x016D86A0
// Sniper2_InventoryWeapon_RangedWeapon::GetAISpreadVsDistanceModifier
float Sniper2_InventoryWeapon_RangedWeapon::GetAISpreadVsDistanceModifier(const float fDistance) const
{
    if (m_pxAISpreadVsDistanceGraph != NULL) {
        return m_pxAISpreadVsDistanceGraph->GetValueAtTime(Asura_Maths::ClampToRange(fDistance / m_fAISpreadMaxDistance, 0.0f, 1.0f));
    }
    return 1.0f;
} // pdbx: the closing brace's line entry is line 5255
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetAISpreadDistanceToTargetMultiplier is line 5262, but line 5338 is the first free one

// match: 0x016D8780
// Sniper2_InventoryWeapon_RangedWeapon::GetAISpreadDistanceToTargetMultiplier
float Sniper2_InventoryWeapon_RangedWeapon::GetAISpreadDistanceToTargetMultiplier(const unsigned int uTargetGuid, const Asura_Vector_3 &xFirerPos) const
{
    const Asura_Entity_Server *pxAIServerTarget;

    pxAIServerTarget = Asura_Entity_Server::FindEntity(uTargetGuid, true);
    if (pxAIServerTarget != NULL) {
        Asura_Any_Type xAnyType;
        Asura_Vector_3 xAITargetPos;
        if (pxAIServerTarget->GetProperty(0x2A6AF24, xAnyType, Asura_Any_Type::s_xEmpty)) {
            if (xAnyType.CopyTo<Asura_Vector_3>(xAITargetPos)) {
                const float fDistanceToTarget = (xAITargetPos - xFirerPos).Magnitude();
                return GetAISpreadVsDistanceModifier(fDistanceToTarget);
            }
        }
    }
    return 1.0f;
} // pdbx: the closing brace's line entry is line 5279



// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetAISpreadTargetInCoverMultiplier is line 5282, but line 5358 is the first free one
// match: 0x016D8910
// Sniper2_InventoryWeapon_RangedWeapon::GetAISpreadTargetInCoverMultiplier
float Sniper2_InventoryWeapon_RangedWeapon::GetAISpreadTargetInCoverMultiplier(const unsigned int uTargetGuid) const
{
    const Sniper2_ClientEntity_Actor *pxAIClientTarget;
    pxAIClientTarget = Sniper2_ClientEntity_Actor::FindEntity(uTargetGuid);
    if (pxAIClientTarget != NULL) {
        if (pxAIClientTarget->IsInCover(false)) {
            if (!pxAIClientTarget->IsEmergedFromCover()) {
                return GetAISpreadInCoverModifier();
            } }
    } return 1.0f;
} // pdbx: the closing brace's line entry is line 5291
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::ReadyToFire is line 5296, but line 5374 is the first free one
// match: 0x016D89F0
// Sniper2_InventoryWeapon_RangedWeapon::ReadyToFire
bool Sniper2_InventoryWeapon_RangedWeapon::ReadyToFire() const
{
    if (GetCurrentAmmoQuantity()) {
        return Sniper2_InventoryItem_Weapon::ReadyToFire();
    }
    return false;
} // pdbx: the closing brace's line entry is line 5303
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetBlueprint is line 5306, but line 5384 is the first free one
// match: 0x016D8A70
// Sniper2_InventoryWeapon_RangedWeapon::GetBlueprint
const Asura_Blueprint *Sniper2_InventoryWeapon_RangedWeapon::GetBlueprint() const
{
    return Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, GetItemBlueprintHash());
} // pdbx: the closing brace's line entry is line 5308
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetAmmoTypePtr is line 5311, but line 5391 is the first free one
// match: 0x016D8AD0
// Sniper2_InventoryWeapon_RangedWeapon::GetAmmoTypePtr
Sniper2_AmmoType *Sniper2_InventoryWeapon_RangedWeapon::GetAmmoTypePtr() const
{
    Sniper2_AmmoStore *pxAmmoStore; pxAmmoStore = GetParentSystem().GetAmmoStore();
    if (pxAmmoStore != NULL) { return pxAmmoStore->GetAmmoType(GetAmmoType());
    } return NULL;
} // pdbx: the closing brace's line entry is line 5318
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::IncreaseQuantityFromPickup is line 5321, but line 5403 is the first free one
// match: 0x016D8B70
// Sniper2_InventoryWeapon_RangedWeapon::IncreaseQuantityFromPickup
unsigned int Sniper2_InventoryWeapon_RangedWeapon::IncreaseQuantityFromPickup(const unsigned int uQuantity, const bool bFillGun)
{
    Sniper2_AmmoStore *pxAmmoStore;
    unsigned int uCollected;
    Sniper2_AmmoType *pxAmmo;
    unsigned int uQuantityBefore;
    unsigned int uNewClipSize;
    uCollected = 0u;
    pxAmmoStore = GetParentSystem().GetAmmoStore();
    if (pxAmmoStore != NULL) {
        uQuantityBefore = 0u;
        pxAmmo = GetAmmoTypePtr();
        if (pxAmmo != NULL) {
            uQuantityBefore = pxAmmo->GetAmmoQuantity();
        }
        pxAmmoStore->AddAmmoQuantity(uQuantity, GetAmmoType());
        pxAmmo = GetAmmoTypePtr();
        if (pxAmmo != NULL) {
            uCollected = pxAmmo->GetAmmoQuantity() - uQuantityBefore;
        } }
    if (bFillGun && uCollected < uQuantity) { uNewClipSize = Asura_Maths::Min<unsigned int>(GetCurrentAmmoQuantity() + uQuantity - uCollected, GetMagazineSize());
        uCollected = uNewClipSize - GetCurrentAmmoQuantity() + uCollected; SetCurrentAmmoQuantity(uNewClipSize);
    } return uCollected;
} // pdbx: the closing brace's line entry is line 5346
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::CanIncreaseFromPickup is line 5349, but line 5434 is the first free one
// match: 0x016D8D50
// Sniper2_InventoryWeapon_RangedWeapon::CanIncreaseFromPickup
bool Sniper2_InventoryWeapon_RangedWeapon::CanIncreaseFromPickup(const bool bFillGun)
{
    Sniper2_AmmoStore *pxAmmoStore;
    Sniper2_AmmoType *pxAmmo;
    pxAmmoStore = GetParentSystem().GetAmmoStore();
    if (pxAmmoStore != NULL) {
        pxAmmo = GetAmmoTypePtr();
        if (pxAmmo != NULL) {
            if (pxAmmo->IsFull()) {
                if (bFillGun) {
                    if (GetCurrentAmmoQuantity() < GetMagazineSize()) {
                        return true;
                    }
                }
                return false;
            }
        }
    } return true;
} // pdbx: the closing brace's line entry is line 5368
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::SetCurrentAmmoQuantity is line 5371, but line 5457 is the first free one
// match: 0x016D8E90
// Sniper2_InventoryWeapon_RangedWeapon::SetCurrentAmmoQuantity
void Sniper2_InventoryWeapon_RangedWeapon::SetCurrentAmmoQuantity(const unsigned int uQuantity)
{
    m_uCurrentAmmoQuantity = Asura_Maths::Min<unsigned int>(uQuantity, m_uMagazineSize);
} // pdbx: the closing brace's line entry is line 5373
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::IncreaseAmmoQuantity is line 5376, but line 5464 is the first free one
// match: 0x016D8F00
// Sniper2_InventoryWeapon_RangedWeapon::IncreaseAmmoQuantity
unsigned int Sniper2_InventoryWeapon_RangedWeapon::IncreaseAmmoQuantity(const unsigned int uQuantity)
{
    m_uCurrentAmmoQuantity = Asura_Maths::Min<unsigned int>(m_uCurrentAmmoQuantity + uQuantity, m_uMagazineSize); return m_uCurrentAmmoQuantity;
} // pdbx: the closing brace's line entry is line 5379
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::DecreaseAmmoQuantity is line 5382, but line 5472 is the first free one
// match: 0x016D8FA0
// Sniper2_InventoryWeapon_RangedWeapon::DecreaseAmmoQuantity
unsigned int Sniper2_InventoryWeapon_RangedWeapon::DecreaseAmmoQuantity(const unsigned int uQuantity)
{
    if (m_uCurrentAmmoQuantity > uQuantity) {
        m_uCurrentAmmoQuantity = m_uCurrentAmmoQuantity - uQuantity;
    } else { m_uCurrentAmmoQuantity = 0u;
    } return m_uCurrentAmmoQuantity;
} // pdbx: the closing brace's line entry is line 5392
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::ReadyToAutoReloadNow is line 5395, but line 5484 is the first free one
// match: 0x016D9020
// Sniper2_InventoryWeapon_RangedWeapon::ReadyToAutoReloadNow
bool Sniper2_InventoryWeapon_RangedWeapon::ReadyToAutoReloadNow() const
{
    if (GetEnableForceReloadFlag() && GetCurrentAmmoQuantity() <= GetForceReloadWhenAmmoFallTo()) {
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 5402
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::PlayZoomSound is line 5405, but line 5499 is the first free one
// match: 0x016D9170
// Sniper2_InventoryWeapon_RangedWeapon::PlayZoomSound
void Sniper2_InventoryWeapon_RangedWeapon::PlayZoomSound(bool bZoomInSound)
{
    Sniper2_ClientEntity_PhysicalObject *pxOwner;
    Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffectType;
    if (m_pxClientEffectsHandler != NULL) {
        pxOwner = GetParentSystem().GetParentClient();
        ASURA_ASSERT(pxOwner != NULL, "No client owner");
        if (pxOwner != NULL) {
            eEffectType = Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_ZOOM_OUT;
            if (bZoomInSound) {
                eEffectType = Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_ZOOM_IN;
            }
            m_pxClientEffectsHandler->PlayEffect(eEffectType);
        }
    }
} // pdbx: the closing brace's line entry is line 5421
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::PlayWeaponSound is line 5424, but line 5518 is the first free one
// match: 0x016D9280
// Sniper2_InventoryWeapon_RangedWeapon::PlayWeaponSound
void Sniper2_InventoryWeapon_RangedWeapon::PlayWeaponSound(Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect)
{
    if (m_pxClientEffectsHandler != NULL) {
        m_pxClientEffectsHandler->PlaySound(eEffect, 1.0f);
    }
} // pdbx: the closing brace's line entry is line 5429
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::SetupScoreBreakdown is line 5434, but line 5527 is the first free one

// match: 0x016D9300
// Sniper2_InventoryWeapon_RangedWeapon::SetupScoreBreakdown
void Sniper2_InventoryWeapon_RangedWeapon::SetupScoreBreakdown(unsigned int uFinalScoreForStats, unsigned int uShotTicket)
{
    if (dvs_bShowScoreBreakdowns) {
        if (g_xOverallScoreBreakdownForLastShot.uShotTicket != uShotTicket) {
            return;
        }
        g_xCurrentScoreBreakdownForDisplay.uShotTicket = g_xOverallScoreBreakdownForLastShot.uShotTicket;
        g_xCurrentScoreBreakdownForDisplay.uFinalScoreForStats = uFinalScoreForStats;
    }
} // pdbx: the closing brace's line entry is line 5442
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::RenderScoreBreakdown is line 5445, but line 5540 is the first free one





























































// pdbx: overlap: the first line entry of Sniper2_BulletPathNode_DetailedEntityHit::Sniper2_BulletPathNode_DetailedEntityHit is line 5522, but line 5582 is the first free one












// match: 0x016D97E0
// Sniper2_BulletPathNode_DetailedEntityHit::Sniper2_BulletPathNode_DetailedEntityHit
Sniper2_BulletPathNode_DetailedEntityHit::Sniper2_BulletPathNode_DetailedEntityHit()
    : m_xPredictedEntityPos(Asura_Maths::ZeroVector3), m_uImpactSurface(0u), m_uExitSurface(0u), m_uImpactCollisionType(0u), m_uExitCollisionType(0u), m_iImpactAttachID(-1), m_iExitAttachID(-1), m_xBoneIntersections(NULL)
{
} // pdbx: the closing brace's line entry is line 5523
// pdbx: overlap: the first line entry of Sniper2_BulletPathNode_DetailedEntityHit::Sniper2_BulletPathNode_DetailedEntityHit is line 5534, but line 5589 is the first free one

// match: 0x016D98A0
// Sniper2_BulletPathNode_DetailedEntityHit::Sniper2_BulletPathNode_DetailedEntityHit
Sniper2_BulletPathNode_DetailedEntityHit::Sniper2_BulletPathNode_DetailedEntityHit(const Sniper2_BulletPathNode_DetailedEntityHit &xCopyFrom)
    : m_xPredictedEntityPos(xCopyFrom.m_xPredictedEntityPos), m_uImpactSurface(xCopyFrom.m_uImpactSurface), m_uExitSurface(xCopyFrom.m_uExitSurface), m_uImpactCollisionType(xCopyFrom.m_uImpactCollisionType), m_uExitCollisionType(xCopyFrom.m_uExitCollisionType), m_iImpactAttachID(xCopyFrom.m_iImpactAttachID), m_iExitAttachID(xCopyFrom.m_iExitAttachID), m_xBoneIntersections(NULL)
{
    const Sniper2_DetailedLOS_BoneSurfaceIntersection *pxCurrent;
    Sniper2_DetailedLOS_BoneSurfaceIntersection *pxNew;
    Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > xIterator = xCopyFrom.BeginBoneIntersectionIteration();
    while (!xIterator.IsDone()) {
        xIterator.GetData();
        pxCurrent = xIterator.GetData();
        if (pxCurrent != NULL) {
            pxNew = new Sniper2_DetailedLOS_BoneSurfaceIntersection;
            Asura_Mem::Copy(pxNew, pxCurrent, sizeof(Sniper2_DetailedLOS_BoneSurfaceIntersection));
            m_xBoneIntersections.PushBack(pxNew);
        }
        xIterator.Next();
    }
} // pdbx: the closing brace's line entry is line 5549



// pdbx: overlap: the first line entry of Sniper2_BulletPathNode_DetailedEntityHit::~Sniper2_BulletPathNode_DetailedEntityHit is line 5552, but line 5609 is the first free one
// match: 0x016D9A80
// Sniper2_BulletPathNode_DetailedEntityHit::~Sniper2_BulletPathNode_DetailedEntityHit
Sniper2_BulletPathNode_DetailedEntityHit::~Sniper2_BulletPathNode_DetailedEntityHit()
{
    Sniper2_DetailedLOS_BoneSurfaceIntersection *pxCurrent;
    Asura_Iterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > xIterator = m_xBoneIntersections.BeginIteration();
    while (!xIterator.IsDone()) {
        xIterator.GetData();
        pxCurrent = xIterator.GetData();
        operator delete(pxCurrent);
        m_xBoneIntersections.Erase(xIterator);
    }
} // pdbx: the closing brace's line entry is line 5563
// pdbx: overlap: the first line entry of Sniper2_BulletPathNode_DetailedEntityHit::GetFirstBoneImpact is line 5566, but line 5623 is the first free one











// pdbx: overlap: the first line entry of Sniper2_BulletPathNode_DetailedEntityHit::GetLastBoneExit is line 5577, but line 5635 is the first free one

// match: 0x016D9B80
// Sniper2_BulletPathNode_DetailedEntityHit::GetFirstBoneImpact
const Sniper2_DetailedLOS_BoneSurfaceIntersection *Sniper2_BulletPathNode_DetailedEntityHit::GetFirstBoneImpact() const
{
    const Sniper2_DetailedLOS_BoneSurfaceIntersection *const *ppxFirst;
    ppxFirst = m_xBoneIntersections.GetFront();
    if (ppxFirst != NULL && *ppxFirst != NULL && !(*ppxFirst)->m_bIsExit) {
        return *ppxFirst;
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 5574

// match: 0x016D9C10
// Sniper2_BulletPathNode_DetailedEntityHit::GetLastBoneExit
const Sniper2_DetailedLOS_BoneSurfaceIntersection *Sniper2_BulletPathNode_DetailedEntityHit::GetLastBoneExit() const
{
    const Sniper2_DetailedLOS_BoneSurfaceIntersection *const *ppxLast;
    ppxLast = m_xBoneIntersections.GetBack();
    if (ppxLast != NULL && *ppxLast != NULL && (*ppxLast)->m_bIsExit) {
        return *ppxLast;
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 5585

// pdbx: overlap: the first line entry of Sniper2_BulletPathNode_DetailedEntityHit::BeginBoneIntersectionIteration is line 5589, but line 5647 is the first free one
// match: 0x016D9CA0
// Sniper2_BulletPathNode_DetailedEntityHit::BeginBoneIntersectionIteration
Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > Sniper2_BulletPathNode_DetailedEntityHit::BeginBoneIntersectionIteration() const
{
    return m_xBoneIntersections.BeginIteration();
} // pdbx: the closing brace's line entry is line 5591
// pdbx: overlap: the first line entry of Sniper2_BulletPathNode_DetailedEntityHit::CopyBoneIntersections is line 5594, but line 5654 is the first free one





















// pdbx: overlap: the first line entry of Sniper2_BulletPathNode_DetailedEntityHit::PackBoneIntersections is line 5614, but line 5676 is the first free one
































// pdbx: overlap: the first line entry of Sniper2_BulletPathNode_DetailedEntityHit::UnpackBoneIntersections is line 5645, but line 5709 is the first free one





























// pdbx: globals the PDB places in Sniper2_InventoryWeapon_RangedWeapon.obj (their lines are not recorded):
//   0x01A02E04  const float fASURA_PFX_PHYSICS_FRAMERATE;
//   0x01A02E08  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x01A02E0C  const float LargeFloat;
//   0x01A02E10  const float Pi;
//   0x01A02E14  const float fSQRT_2;
//   0x01A38D28  float dbg_fOverLoadTimeout;
//   0x01A38D2C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_INITIAL;
//   0x01A38D30  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_FINAL;
//   0x01A38D34  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_INITIAL;
//   0x01A38D38  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_FINAL;
//   0x01A38D3C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_INITIAL;
//   0x01A38D40  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_FINAL;
//   0x01A38D44  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_LOOKATBULLET;
//   0x01A38D48  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TRACKBULLET;
//   0x01A38D4C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_PREHIT;
//   0x01A38D50  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_INTERNAL;
//   0x01A38D54  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_POSTEXIT;
//   0x01A38D58  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_DURATION;
//   0x01A38D5C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_IMPACTTIME;
//   0x01A38D60  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_EXITTIME;
//   0x01A38D64  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_CAMERA;
//   0x01A38D68  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_TIMESCALE;
//   0x01A38D6C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_DURATION;
//   0x01A38D70  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MAXSCORE;
//   0x01A38D74  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MINSCORE;
//   0x01A38D78  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_WEIGHT;
//   0x01A38D7C  unsigned int g_auFixedStats[4][3];
//   0x01A38DAC  float dbg_fSpreadLerpRate;
//   0x01A38DB0  float dbg_fReleaseFireTime;
//   0x01A38DB4  int dbg_iErrorCountMax;
//   0x01A38DB8  float dbg_fStartRange;
//   0x01A38DBC  float dbg_fPredThrowHoldAmount;
//   0x01A38DC0  float dbg_fImpulseAmount;
//   0x01A38DC4  float dbg_fRicochetSoundRange;
//   0x01A38DC8  float dbg_fAmmoClipEmitterMaxTime;
//   0x01A38DCC  unsigned int dbg_uMaxAmmoClips;
//   0x01A38DD0  unsigned int dbg_uMaxBulletCasings;
//   0x01A38DD4  float dbg_fWhizzbyMagSqFromEyesForMassage;
//   0x01A38DD8  float dbg_fLineSegmentProportionModifier;
//   0x01A38DDC  float dvs_fClickCycleTime;
//   0x01A38DE0  float dvs_fShotLOSStep;
//   0x01A38DE4  float dvs_fDeflectionUpDamp;
//   0x01A38DE8  float dvs_fMinBulletVel;
//   0x01A38DEC  float dvs_fSniper2_PlayerShotFromCameraParametric;
//   0x01A38DF0  float dvs_fSniper2_AimBehindThreshold;
//   0x01A38DF4  float dvs_fSniper2_HeadAimCheckRadius;
//   0x01A38DF8  float dvs_fSniper2_MaxClipVelocity;
//   0x01A38DFC  bool Sniper2_InventoryWeapon_RangedWeapon::s_bEnableBulletCam;
//   0x01A38E00  float Sniper2_InventoryWeapon_RangedWeapon::s_fFakeRangePower;
//   0x01A38E04  float Sniper2_InventoryWeapon_RangedWeapon::s_fPathLineLifeTime;
//   0x01A38E08  float Sniper2_InventoryWeapon_RangedWeapon::s_fGrenadeShotScore;
//   0x01A38E0C  float Sniper2_InventoryWeapon_RangedWeapon::s_fMovingTargetScore;
//   0x01A38E10  float Sniper2_InventoryWeapon_RangedWeapon::s_fScoreStep;
//   0x01A38E14  float Sniper2_InventoryWeapon_RangedWeapon::s_fEmptyLungMultiplier;
//   0x01A38E18  float Sniper2_InventoryWeapon_RangedWeapon::s_afScoreRanges[5];
//   0x01A38E2C  float Sniper2_InventoryWeapon_RangedWeapon::s_afScoreRangeMultipliers[5];
//   0x01A38E40  float Sniper2_InventoryWeapon_RangedWeapon::s_fLegScore;
//   0x01A38E44  float Sniper2_InventoryWeapon_RangedWeapon::s_fArmScore;
//   0x01A38E48  float Sniper2_InventoryWeapon_RangedWeapon::s_fHeadScore;
//   0x01A38E4C  float Sniper2_InventoryWeapon_RangedWeapon::s_fChestScore;
//   0x01A38E50  float Sniper2_InventoryWeapon_RangedWeapon::s_fAbdoScore;
//   0x01A38E54  float Sniper2_InventoryWeapon_RangedWeapon::s_fMultiKillMultiplier;
//   0x01A38E58  unsigned int Sniper2_InventoryWeapon_RangedWeapon::s_uMaximumKillStreakForScore;
//   0x01A38E5C  float Sniper2_InventoryWeapon_RangedWeapon::s_fKillStreakMultiplier;
//   0x01A38E60  float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamScoreThresholdInitialMultiplier;
//   0x01A38E64  float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamScoreThresholdReductionMultiplier;
//   0x01A38E68  float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamScoreThresholdHoldTime;
//   0x01A38E6C  float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamScoreThresholdReductionTime;
//   0x01A38E70  float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamScoreThresholdZeroValue;
//   0x01A38E74  float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceLowScoreMultiplier;
//   0x01A38E78  float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceLowScoreThreshold;
//   0x01A38E7C  float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceLowScoreDecayTime;
//   0x01A38E80  float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceHighScoreMultiplier;
//   0x01A38E84  float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceHighScoreThreshold;
//   0x01A38E88  float Sniper2_InventoryWeapon_RangedWeapon::s_fBulletCamRecentSequenceHighScoreDecayTime;
//   0x01E672C8  OverallScoreBreakdown g_xCurrentScoreBreakdownForDisplay;
//   0x01E67358  OverallScoreBreakdown g_xOverallScoreBreakdownForLastShot;
//   0x01E673E4  bool dvs_bRubberBullets;
//   0x01E673E5  bool dvs_bNoSpread;
//   0x01E673E6  bool dvs_bInstantHit;
//   0x01E673E7  bool dvs_bAlwaysSynchroniseMultiplayerBulletCam;
//   0x01E673E8  bool dvs_bShowScoreBreakdowns;
//   0x01E673E9  bool Sniper2_InventoryWeapon_RangedWeapon::s_bBulletCamScoreThresholdAddNewScore;
//   0x01E673EA  bool Sniper2_InventoryWeapon_RangedWeapon::s_bScoreParamsLoaded;
//   0x01E673EC  int Sniper2_InventoryWeapon_RangedWeapon::s_iShowFinalBulletPath;
//   0x01E67400  const float Deg90;
//   0x01E67404  const float fASURA_PFX_PHYSICS_TIMESLICE;
//   0x01E67408  const float fONE_OVER_SQRT_2;
//   0x01E6740C  const float fSNIPER2_KNOWLEDGE_INVALID_TIMER;
//   0x01E67414  const float DegToRadConstant;
//   0x01E67418  const float RadToDegConstant;
//   0x01E67460  void (__cdecl *Asura_LinkList<Asura_Vector_2>::s_pMemReturnFuncPtr)(void *);
//   0x01E67468  void *(__cdecl *Asura_LinkList<Asura_Vector_2>::s_pMemSupplyFuncPtr)();

// pdbx: functions the PDB places in Sniper2_InventoryWeapon_RangedWeapon.obj whose lines are in other files (or that have none):
//   0x016DB910  Asura_Chunk_Stream_MinVersionHelper<4>::IsVersionGuaranteed  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_chunk_stream.h:867
//   0x016DB6D0  Asura_Chunk_Stream_MinVersionHelper<4>::IsVersionSupported  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_chunk_stream.h:868
//   0x016DAA60  Asura_Chunk_Stream_ReadHelper<4>::Asura_Chunk_Stream_ReadHelper<4>  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_chunk_stream.h:895
//   0x016DB190  Asura_Chunk_Stream_ReadHelper<4>::SetAndCheckVersion  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_chunk_stream.h:904
//   0x016DAAC0  Asura_Chunk_Stream_ReadHelper<4>::ReadAndCheckVersion  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_chunk_stream.h:913
//   0x016DB800  Asura_Chunk_Stream_ReadHelper<4>::Read<unsigned int>  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_chunk_stream.h:924
//   0x016DB890  Asura_Chunk_Stream_ReadHelper<4>::Read<unsigned int>  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_chunk_stream.h:956
//   0x016DB550  Asura_Chunk_Stream_ReadHelper<4>::CheckVersion  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_chunk_stream.h:1043
//   0x016DA2D0  Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:149
//   0x016DB710  Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>::PushBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:562
//   0x016DAB70  Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:64
//   0x018F1610  `dynamic initializer for 'Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode,Sniper2_TacticalAStar_GenerateNodeHash>::s_xAStarNodeMempool''  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:82
//   0x016DB390  Asura_ListElt<Asura_Vector_2>::Asura_ListElt<Asura_Vector_2>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:47
//   0x016DA670  Asura_ListElt<Asura_Vector_2>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:53
//   0x016DA6B0  Asura_ListElt<Asura_Vector_2>::Data  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:56
//   0x016DB440  Asura_ListElt<Asura_Vector_2>::SetData  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:59
//   0x016DB0E0  Asura_ListElt<Asura_Vector_2>::~Asura_ListElt<Asura_Vector_2>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:62
//   0x016DB490  Asura_ListElt<Asura_Vector_2>::SetNext  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:68
//   0x016DB4F0  Asura_ListElt<Asura_Vector_2>::SetPrev  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:73
//   0x016DA370  Asura_LinkList<Asura_Vector_2>::Asura_LinkList<Asura_Vector_2>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:101
//   0x016DA3D0  Asura_LinkList<Asura_Vector_2>::~Asura_LinkList<Asura_Vector_2>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:113
//   0x016DA420  Asura_LinkList<Asura_Vector_2>::Clear  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:126
//   0x016DA530  Asura_LinkList<Asura_Vector_2>::Push_Back  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:160
//   0x016DAE50  Asura_LinkList<Asura_Vector_2>::PushBack  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:162
//   0x016DA590  Asura_LinkList<Asura_Vector_2>::Front  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:181
//   0x016DA5D0  Asura_LinkList<Asura_Vector_2>::PopFront  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:184
//   0x016DAFA0  Asura_LinkList<Asura_Vector_2>::Remove  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:247
//   0x016DA630  Asura_LinkList<Asura_Vector_2>::Size  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:359
//   0x016DAC40  Asura_Hashed_List<Sniper2_Tag>::FindObject  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:193
//   0x016DA310  Asura_Hashed_List<Sniper2_Tag>::FindEntity  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:222
//   0x016DB200  Asura_Hashed_List<Sniper2_Tag>::GetHashIndex  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:227
//   0x016DB250  Asura_Hashed_List<Sniper2_Tag>::FlushDeletedNodes  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:235
//   0x016DAD30  Asura_Hashed_List<Sniper2_Tag>::StartIteration  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:273
//   0x016DAD80  Asura_Hashed_List<Sniper2_Tag>::FinishIteration  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:278
//   0x016DA6F0  Asura_Hashed_List_It<Sniper2_Tag>::Asura_Hashed_List_It<Sniper2_Tag>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:310
//   0x016DA7C0  Asura_Hashed_List_It<Sniper2_Tag>::~Asura_Hashed_List_It<Sniper2_Tag>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:332
//   0x016DA820  Asura_Hashed_List_It<Sniper2_Tag>::GetCurrent  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:338
//   0x016DA8D0  Asura_Hashed_List_It<Sniper2_Tag>::Next  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:347
//   0x016DAA10  Asura_Hashed_List_It<Sniper2_Tag>::Done  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:370
//   0x016DB120  Asura_Hashed_List_It<Sniper2_Tag>::Restart  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:374
//   0x018F13D0  Asura_Maths::`dynamic initializer for 'Deg90''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:162
//   0x018F1420  Asura_Maths::`dynamic initializer for 'DegToRadConstant''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:167
//   0x018F1470  Asura_Maths::`dynamic initializer for 'RadToDegConstant''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:168
//   0x016D68C0  Asura_Maths::ApproximatelyEquals  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:303
//   0x016DB950  Asura_Maths::Lerp  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:385
//   0x016C7B50  Asura_ClientEntity_PhysicalObject::GetAttachmentManager  c:\sourcecode\asura_root\asura\independent\entity\physicalobject\asura_cliententity_physicalobject.h:148
//   0x018F1510  `dynamic initializer for 'fASURA_PFX_PHYSICS_TIMESLICE''  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_enums.h:74
//   0x016C8880  Asura_Maths::Power  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:38
//   0x016C76A0  Asura_Maths::DegToRad  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:44
//   0x016CC700  Asura_Maths::RadToDeg  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:49
//   0x016C7780  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x016C77F0  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x016DB790  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x016D4900  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:68
//   0x016D41C0  Asura_Maths::ArcCosine  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:208
//   0x016C76E0  Asura_Maths::Sqrt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:249
//   0x016C8100  Asura_Maths::FloatToInt_Chop  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:291
//   0x018F14C0  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x018F1560  `dynamic initializer for 'fSNIPER2_KNOWLEDGE_INVALID_TIMER''  c:\sourcecode\asura_root\project\sniperv2\axon\knowledge\sniper2_knowledge.h:30
//   0x016D46C0  Sniper2_Actor_HeartRateHandler::BoostHeartRate  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_heartratehandler.h:44
//   0x016D45C0  Sniper2_HUD_ShotScoreTracker::TrackDistanceShot  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:150
//   0x016D4600  Sniper2_HUD_ShotScoreTracker::TrackMovingTargetShot  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:152
//   0x016D4640  Sniper2_HUD_ShotScoreTracker::TrackShotLocationShot  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:153
//   0x016D4680  Sniper2_HUD_ShotScoreTracker::TrackMultiKillShot  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:154
//   0x016D7D50  Sniper2_Actor_InputHandler::GetFireControlConsumed  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_inputhandler.h:193
//   0x016D4720  Sniper2_Tag::GetTaggedByBuddy  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_taggingsystem.h:78
//   0x016D4760  Sniper2_Tag::GetGuid  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_taggingsystem.h:79
//   0x016DA9D0  Sniper2_Tag::IsDestroyed  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_taggingsystem.h:80
//   0x016D47A0  Sniper2_Tag::FindEntity  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_taggingsystem.h:89
//   0x016D4800  Sniper2_Tag::GetList  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_taggingsystem.h:90
//   0x016CBB00  Sniper2_Actor_Camera::GetCurrentMode  c:\sourcecode\asura_root\project\sniperv2\game\independent\camera\sniper2_actor_camera.h:80
//   0x016D4840  Sniper2_EntityDamage_ApplyExit_ToEntity::Sniper2_EntityDamage_ApplyExit_ToEntity  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\damage\sniper2_entitydamage_apply.h:312
//   0x016D66B0  Sniper2_Focus_History::HistoryCanBeUpdated  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:153
//   0x016D6730  Sniper2_Focus_History::AddValueToFocusHistory  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:167
//   0x016D6950  Sniper2_Focus_History::ToggleFocusFromReticle  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:198
//   0x016D69A0  Sniper2_Focus_History::GetFocusFromReticleThisFrame  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:204
//   0x016D4530  Sniper2_ClientEntity_Actor::GetHeartRateHandler  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:499
//   0x016D69E0  Sniper2_ClientEntity_Actor::GetFocusHistory  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:740
//   0x016D4570  Sniper2_ClientEntity_Actor::GetSoundMasked  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:852
//   0x016D7380  Sniper2_Message_CreateGenericProjectile::SetActorVelocity  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\projectile\sniper2_projectile_messages.h:111
//   0x016D73E0  Sniper2_Message_CreateGenericProjectile::SetTargetGuid  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\projectile\sniper2_projectile_messages.h:114
//   0x016D4460  Sniper2_ClientEntity_PhysicalObject::IsDestructible  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\sniper2_cliententity_physicalobject.h:158
//   0x016D44B0  Sniper2_ClientEntity_PhysicalObject::GetLastPredictiveLOSHitEntityPos  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\sniper2_cliententity_physicalobject.h:182
//   0x016D44F0  Sniper2_ClientEntity_PhysicalObject::GetLastDetailedLOS_Result  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\sniper2_cliententity_physicalobject.h:184
//   0x016CBC50  Sniper2_ClientEntity_Turret::IsOccupied  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\turret\sniper2_cliententity_turret.h:49
//   0x016D4960  Sniper2_ClientVehicle_Tank::GetIsDriverKilled  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\vehicle\tank\sniper2_clientvehicle_tank.h:108
//   0x016D4260  Sniper2_BulletPathNode::Sniper2_BulletPathNode  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:140
//   0x016D4300  Sniper2_BulletPathNode::~Sniper2_BulletPathNode  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:143
//   0x016CBA00  Sniper2_InventoryWeapon_RangedWeapon::GetCurrentSpread  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:237
//   0x016D89B0  Sniper2_InventoryWeapon_RangedWeapon::GetAISpreadInCoverModifier  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:240
//   0x016D7D10  Sniper2_InventoryWeapon_RangedWeapon::CanReload  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:246
//   0x016CD0A0  Sniper2_InventoryWeapon_RangedWeapon::GetPrimaryProjectile  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:257
//   0x016C8270  Sniper2_InventoryWeapon_RangedWeapon::GetRateOfFire  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:259
//   0x016CA5C0  Sniper2_InventoryWeapon_RangedWeapon::GetBurstFireMinShots  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:261
//   0x016CA600  Sniper2_InventoryWeapon_RangedWeapon::GetBurstFireMaxShots  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:262
//   0x016D90E0  Sniper2_InventoryWeapon_RangedWeapon::GetForceReloadWhenAmmoFallTo  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:264
//   0x016CBA40  Sniper2_InventoryWeapon_RangedWeapon::GetNumProjectilesPerShot  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:266
//   0x016D9120  Sniper2_InventoryWeapon_RangedWeapon::GetEnableForceReloadFlag  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:269
//   0x016CBA80  Sniper2_InventoryWeapon_RangedWeapon::GetClickHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:271
//   0x016CBAC0  Sniper2_InventoryWeapon_RangedWeapon::GetClickHashDirect  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:272
//   0x016C8F30  Sniper2_InventoryWeapon_RangedWeapon::GetAmmoType  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:276
//   0x016C8F70  Sniper2_InventoryWeapon_RangedWeapon::GetCurrentAmmoQuantity  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:279
//   0x016C8FB0  Sniper2_InventoryWeapon_RangedWeapon::GetMagazineSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:283
//   0x016C8FF0  Sniper2_InventoryWeapon_RangedWeapon::IsEmpty  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:284
//   0x016C9040  Sniper2_InventoryWeapon_RangedWeapon::IsFull  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:285
//   0x016CA810  Sniper2_InventoryWeapon_RangedWeapon::IsSingleBulletReload  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:293
//   0x016D4410  Sniper2_InventoryWeapon_RangedWeapon::IsSilenced  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:295
//   0x016C90A0  Sniper2_InventoryWeapon_RangedWeapon::GetClientEffectsHandler  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:311
//   0x016C8180  Sniper2_RangedWeapon_ClientEffectsHandler::SetWeaponAnimAttachment  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_rangedweapon_clienteffectshandler.h:129
//   0x016D5A80  Sniper2_RangedWeapon_ClientEffectsHandler::GetClientData  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_rangedweapon_clienteffectshandler.h:220
//   0x016C81D0  Sniper2_Ephemeron_Emitter::SetMaxTime  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_rangedweapon_clienteffectshandler.h:235
//   0x016C8220  Sniper2_Ephemeron_Emitter::SetSoundEventHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_rangedweapon_clienteffectshandler.h:238
//   0x016CD210  Sniper2_Ephemeron_Emitter::NeedsRender  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_rangedweapon_clienteffectshandler.h:245
//   0x016D8E40  Sniper2_AmmoType::IsFull  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_ammostore.h:54
//   0x016D49A0  Sniper2_AmmoType::GetImpactDamageTypeHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_ammostore.h:58
//   0x016D49E0  Sniper2_AmmoType::GetCollisionTypeHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_ammostore.h:61
//   0x016D4A20  Sniper2_AmmoType::GetRicochetCollisionTypeHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_ammostore.h:64
//   0x016D4A60  Sniper2_AmmoType::GetExitCollisionTypeHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_ammostore.h:67
//   0x016D4AA0  Sniper2_AmmoType::GetTrailPFXHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_ammostore.h:70
//   0x016D4AE0  Sniper2_AmmoType::GetTrailRicochetPFXHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_ammostore.h:73
//   0x016C82B0  Sniper2_AmmoType::GetShellCasingHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_ammostore.h:82
//   0x016D6060  Sniper2_AmmoType::GetWindDrift  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_ammostore.h:96
//   0x016D60A0  Sniper2_AmmoType::GetBulletGravity  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_ammostore.h:99
//   0x016D4B20  Sniper2_AmmoType::GetDamageModifier  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_ammostore.h:102
//   0x016D4B60  Sniper2_AmmoType::GetImpulseStrength  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_ammostore.h:129
//   0x016D4220  Sniper2_Inventory_Item::GetParentGroup  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_inventory_item.h:134
//   0x016C61C0  Sniper2_Inventory_Item::GetEntityGuid  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_inventory_item.h:146
//   0x016D4BA0  Sniper2_Inventory_System::GetStreak  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_inventory_system.h:118
//   0x016D4BE0  Sniper2_Inventory_System::IncrementStreak  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_inventory_system.h:119
//   0x016D4C30  Sniper2_Inventory_System::ResetStreak  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_inventory_system.h:120
//   0x016CA9F0  Sniper2_Message_InventoryItem_Reload::SetRoundsInGun  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_inventoryitem_messages.h:61
//   0x016CBF10  Sniper2_Message_InventoryItem_Reload::GetRoundsInGun  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_inventoryitem_messages.h:62
//   0x016CAA40  Sniper2_Message_InventoryItem_Reload::SetRoundsInReserve  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_inventoryitem_messages.h:64
//   0x016CBF50  Sniper2_Message_InventoryItem_Reload::GetRoundsInReserve  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_inventoryitem_messages.h:65
//   0x016CCB00  Sniper2_Player::GetBulletCamera  c:\sourcecode\asura_root\project\sniperv2\game\independent\network\sniper2_player.h:88
//   0x016D4C80  Sniper2_Player::GetBulletCamThreshold  c:\sourcecode\asura_root\project\sniperv2\game\independent\network\sniper2_player.h:125
//   0x016C90E0  Sniper2_InventoryWeapon_RangedWeapon::`scalar deleting destructor'  (no line entries)
//   0x016D43A0  Sniper2_BulletPathNode_DetailedEntityHit::`scalar deleting destructor'  (no line entries)
//   0x016DABD0  Asura_ListElt<Asura_Vector_2>::`scalar deleting destructor'  (no line entries)
//   0x019105C0  `dynamic atexit destructor for 'Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode,Sniper2_TacticalAStar_GenerateNodeHash>::s_xAStarNodeMempool''  (no line entries)
// match: 0x016D9D00
// Sniper2_BulletPathNode_DetailedEntityHit::CopyBoneIntersections
void Sniper2_BulletPathNode_DetailedEntityHit::CopyBoneIntersections(const Sniper2_DetailedLOS_Result *pxLOSResult)
{
    const Sniper2_DetailedLOS_BoneSurfaceIntersection *pxCurrent;
    Sniper2_DetailedLOS_BoneSurfaceIntersection *pxNew;
    if (pxLOSResult == NULL) {
        return;
    }
    Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > xIterator = pxLOSResult->BeginBoneIntersectionIteration();
    while (!xIterator.IsDone()) {
        xIterator.GetData();
        pxCurrent = xIterator.GetData();
        if (pxCurrent != NULL) {
            pxNew = new Sniper2_DetailedLOS_BoneSurfaceIntersection;
            Asura_Mem::Copy(pxNew, pxCurrent, sizeof(Sniper2_DetailedLOS_BoneSurfaceIntersection));
            m_xBoneIntersections.PushBack(pxNew);
        }
        xIterator.Next();
    }
} // pdbx: the closing brace's line entry is line 5611

// match: 0x016D9E70
// Sniper2_BulletPathNode_DetailedEntityHit::PackBoneIntersections
void Sniper2_BulletPathNode_DetailedEntityHit::PackBoneIntersections(Asura_BitPacker &xBitPacker)
{
    unsigned int uActualCount;
    unsigned int uNumIntersections;
    const Sniper2_DetailedLOS_BoneSurfaceIntersection *pxCurrent;
    static unsigned char ucIgnore;
    uNumIntersections = m_xBoneIntersections.GetSize();
    Sniper2_Compression::PackUInt(xBitPacker, uNumIntersections);
    Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > xIterator = BeginBoneIntersectionIteration();
    uActualCount = 0u;
    while (!xIterator.IsDone()) {
        xIterator.GetData();
        pxCurrent = xIterator.GetData();
        if (pxCurrent != NULL) {
            Sniper2_Compression::PackPositionVector(xBitPacker, pxCurrent->m_xPosition);
            Sniper2_Compression::PackUnitVector(xBitPacker, pxCurrent->m_xNormal);
            Sniper2_Compression::PackHashID(xBitPacker, pxCurrent->m_uSurface);
            Sniper2_Compression::PackInt(xBitPacker, pxCurrent->m_iBoneID);
            Sniper2_Compression::PackFloat(xBitPacker, pxCurrent->m_fDistanceToIntersection);
            Sniper2_Compression::PackBool(xBitPacker, pxCurrent->m_bIsExit);
            uActualCount = uActualCount + 1;
        }
        xIterator.Next();
    }
    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter && uActualCount != uNumIntersections) {
        if (Asura_AssertFired("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\inventory\\items\\weapons\\sniper2_inventoryweapon_rangedweapon.cpp", 5614 + 27, "uActualCount == uNumIntersections", "Bone intersection packing count mismatch.", &ucIgnore)) {
        }
    }
} // pdbx: the closing brace's line entry is line 5642

// match: 0x016DA070
// Sniper2_BulletPathNode_DetailedEntityHit::UnpackBoneIntersections
void Sniper2_BulletPathNode_DetailedEntityHit::UnpackBoneIntersections(Asura_BitUnpacker &xBitUnpacker)
{
    unsigned int uNumIntersections;
    Sniper2_DetailedLOS_BoneSurfaceIntersection *pxCurrent;
    unsigned int u;
    Sniper2_DetailedLOS_BoneSurfaceIntersection *pxNew;
    Asura_Iterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > xIterator = m_xBoneIntersections.BeginIteration();
    while (!xIterator.IsDone()) {
        xIterator.GetData();
        pxCurrent = xIterator.GetData();
        operator delete(pxCurrent);
        m_xBoneIntersections.Erase(xIterator);
    }
    Sniper2_Compression::UnpackUInt(xBitUnpacker, uNumIntersections);
    u = 0u;
    for (; u < uNumIntersections; u = u + 1) {
        pxNew = new Sniper2_DetailedLOS_BoneSurfaceIntersection;
        Sniper2_Compression::UnpackPositionVector(xBitUnpacker, pxNew->m_xPosition);
        Sniper2_Compression::UnpackUnitVector(xBitUnpacker, pxNew->m_xNormal);
        Sniper2_Compression::UnpackHashID(xBitUnpacker, pxNew->m_uSurface);
        Sniper2_Compression::UnpackInt(xBitUnpacker, pxNew->m_iBoneID);
        Sniper2_Compression::UnpackFloat(xBitUnpacker, pxNew->m_fDistanceToIntersection);
        Sniper2_Compression::UnpackBool(xBitUnpacker, pxNew->m_bIsExit);
        m_xBoneIntersections.PushBack(pxNew);
    }
} // pdbx: the closing brace's line entry is line 5674

