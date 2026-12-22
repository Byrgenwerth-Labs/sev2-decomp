#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Items/Weapons/Sniper2_RangedWeapon_ClientEffectsHandler.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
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
#include "Entity/Affectors/Sniper2_ClientEntity_Affector_Wind.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Core/Axon_Project_System.h"
#include "Physics/Asura_Physics.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Core/Sniper2_PlayerStats.h"
#include "Entity/PlayerInfo/Sniper2_ClientEntity_PlayerInfo.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_GenericProjectileData.h"
#include "Entity/PhysicalObject/Vehicle/Tank/Sniper2_ClientVehicle_Tank.h"
#include "Multiplayer/Sniper2_Multiplayer_Game.h"
#include "Actor/Sniper2_Actor_TaggingSystem.h"
#include "Actor/Sniper2_Actor_HeartRateHandler.h"
#include "Actor/Sniper2_Actor_HUDHandler.h"
#include "Entity/Damage/Sniper2_EntityDamage_Message_Trail.h"
#include "Entity/Damage/Sniper2_EntityDamage_Message_ApplyToEntity.h"
#include "Entity/Damage/Sniper2_EntityDamage_Message_RequestVictim.h"
#include "Entity/Damage/Sniper2_EntityDamage_Message_ApplyToEnvironment.h"
#include "Entity/Damage/Sniper2_EntityDamage_Message_RequestRadial.h"
#include "Network/Sniper2_Message_Data.h"
#include "Network/Sniper2_MessageBuffer.h"
#include "Rewards/Sniper2_Rewards_System.h"
// data: 0x01A38DAC
static float dbg_fSpreadLerpRate = 0.2f;







// data: 0x01A38DB0
static float dbg_fReleaseFireTime = 0.3f;
// data: 0x01A38DB4
static int dbg_iErrorCountMax = 4;
// data: 0x01A38DB8
static float dbg_fStartRange = 0.5f;
// data: 0x01A38DBC
static float dbg_fPredThrowHoldAmount = 0.4f;
// data: 0x01A38DC0
static float dbg_fImpulseAmount = 100.0f;
// data: 0x01A38DC4
static float dbg_fRicochetSoundRange = 10.0f;
// data: 0x01A38DC8
static float dbg_fAmmoClipEmitterMaxTime = 5.0f;
// data: 0x01A38DCC
static unsigned int dbg_uMaxAmmoClips = 1;
// data: 0x01A38DD0
static unsigned int dbg_uMaxBulletCasings = 10;
// data: 0x01A38DD4
static float dbg_fWhizzbyMagSqFromEyesForMassage = 0.25f;
// data: 0x01A38DD8
static float dbg_fLineSegmentProportionModifier = 0.33f;
// data: 0x01A38DDC
static float dvs_fClickCycleTime = 0.3f;
// data: 0x01A38DE0
static float dvs_fShotLOSStep = 50.0f;
// data: 0x01A38DE4
static float dvs_fDeflectionUpDamp = 0.1f;
// data: 0x01A38DE8
static float dvs_fMinBulletVel = 25.0f;
// data: 0x01A38DEC
static float dvs_fSniper2_PlayerShotFromCameraParametric = 1.0f;
// data: 0x01A38DF0
static float dvs_fSniper2_AimBehindThreshold = 0.7f;
// data: 0x01A38DF4
static float dvs_fSniper2_HeadAimCheckRadius = 0.1f;
// data: 0x01A38DF8
static float dvs_fSniper2_MaxClipVelocity = 2.0f;
// data: 0x01E673E4
static bool dvs_bRubberBullets = false;
// data: 0x01E673E5
static bool dvs_bNoSpread = false;
// data: 0x01E673E6
static bool dvs_bInstantHit = false;
// data: 0x01E673E7
static bool dvs_bAlwaysSynchroniseMultiplayerBulletCam = false;
// data: 0x01E673E8
static bool dvs_bShowScoreBreakdowns = false;











// data: 0x01E67410
static float dbg_fAcceptRangeVarience = dbg_fStartRange / dbg_iErrorCountMax;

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
static OverallScoreBreakdown g_xCurrentScoreBreakdownForDisplay;
// data: 0x01E67358
static OverallScoreBreakdown g_xOverallScoreBreakdownForLastShot;















// data: 0x01E673EA
bool Sniper2_InventoryWeapon_RangedWeapon::s_bScoreParamsLoaded = false;
// data: 0x01E673EC
int Sniper2_InventoryWeapon_RangedWeapon::s_iShowFinalBulletPath = 0;

























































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
Sniper2_RangedWeapon_ClientEffectsHandler *Sniper2_InventoryWeapon_RangedWeapon::CreateClientEffectsHandler() {
    Asura_AnimationAttachment *pxAnimAttachment = NULL;
    if (GetParentSystem().GetParentClient() != NULL) {

        const Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = GetParentSystem().GetParentClient()->GetAttachmentManager();
        if (pxAttachmentManager != NULL) {

            pxAnimAttachment = pxAttachmentManager->GetAnimationAttachment(GetAttachmentID());
        }
    }

    return new Sniper2_RangedWeapon_ClientEffectsHandler(*this, m_uBlueprintHash, pxAnimAttachment);
}
// match: 0x016C5C40
// Sniper2_InventoryWeapon_RangedWeapon::RestartEffectActorAnim
void Sniper2_InventoryWeapon_RangedWeapon::RestartEffectActorAnim(Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect, float fTimer) {
    if (m_pxClientEffectsHandler != NULL) {
        m_pxClientEffectsHandler->PlayActorAnim(eEffect, fTimer);
    }
}

// match: 0x016C5CC0
// Sniper2_InventoryWeapon_RangedWeapon::OnStateChange
void Sniper2_InventoryWeapon_RangedWeapon::OnStateChange(const unsigned int uOldState, const unsigned int uNewState)
{
    const unsigned int uUsageType = GetCurrentUsageType();


    switch (uOldState) {
        case Sniper2_Inventory_Item::INACTIVE:
        {

            const Sniper2_Inventory_System &xParentSystem = GetParentSystem();

            if (xParentSystem.IsClientSide()) {

                if (m_pxClientEffectsHandler != NULL) {

                    Sniper2_AmmoType *pxAmmo = GetAmmoTypePtr();
                    if (pxAmmo != NULL) {

                        pxAmmo->OverrideEffects(m_pxClientEffectsHandler);
                    }
                }
            }


            if (xParentSystem.IsServerSide() && GetEntityGuid() != 999u) {

                Sniper2_ServerEntity_PhysicalObject *pxEntity = Sniper2_ServerEntity_PhysicalObject::FindEntity(GetEntityGuid());
                if (pxEntity != NULL) {

                    pxEntity->SetThisAndClientsAsDestroyed();
                }
            }
            break;
        }
        case Sniper2_Inventory_Item::USING:
        {

            bool bInstant = uUsageType == 1u && (uNewState == Sniper2_Inventory_Item::INACTIVE || uNewState == Sniper2_Inventory_Item::IDLING);
            StopUsing(uUsageType, bInstant);
            break;
        }
        case Sniper2_Inventory_Item::BEGIN_USING:
        case Sniper2_Inventory_Item::END_USING:
        {

            if (uUsageType == 1u) {

                if (uNewState == Sniper2_Inventory_Item::INACTIVE || uNewState == Sniper2_Inventory_Item::IDLING) {

                    StopUsing(uUsageType, true);
                }
            }
            break;
        }
        default:
        {
            break;
        }
    }



    Sniper2_InventoryItem_Weapon::OnStateChange(uOldState, uNewState);


    switch (uNewState) {
        case Sniper2_Inventory_Item::INACTIVE:
        {

            if (m_pxClientEffectsHandler != NULL) {

                if (m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_ANY)) {

                    m_pxClientEffectsHandler->RemoveWeaponAnims();
                }

                m_pxClientEffectsHandler->ClearActiveWeaponData();
                m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_IDLE_STOWED);
            }
            break;
        }
        case Sniper2_Inventory_Item::ACTIVATING:
        {

            m_fCurrentSpread = GetCurrentBaseSpread();
            m_fSpreadCoolDownTimer = 0.0f;
            if (m_pxClientEffectsHandler != NULL) {

                m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_UNSTOW);
            }

            if (GetWeaponType() == SNIPER2_WT_RPG && !IsEmpty()) {

                Sniper2_ClientEntity_PhysicalObject *pxOwner = GetParentSystem().GetParentClient();
                if (pxOwner != NULL) {

                    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = pxOwner->GetAttachmentManager();
                    if (pxAttachmentManager != NULL) {

                        pxAttachmentManager->UnhideAttachment(m_uAmmoRoundAttachmentHash);
                    }
                }
            }
            break;
        }
        case Sniper2_Inventory_Item::IDLING:
        {

            if (m_pxClientEffectsHandler != NULL) {

                if (IsEmpty()) {

                    m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_IDLE_EMPTY);
                }
                else {

                    m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_IDLE);
                }
            }
            break;
        }
        case Sniper2_Inventory_Item::BEGIN_USING:
        {

            if (m_pxClientEffectsHandler != NULL) {

                if (uUsageType == 1u) {

                    m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_RELOAD_BEGIN);
                }
            }
            break;
        }
        case Sniper2_Inventory_Item::USING:
        {

            StartUsing(uUsageType);
            break;
        }
        case Sniper2_Inventory_Item::END_USING:
        {

            if (m_pxClientEffectsHandler != NULL) {


                if ((uUsageType == 3u || uUsageType == 2u) && !IsEmpty()) {

                    m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_CHAMBER);
                }
                if (uUsageType == 1u) {

                    m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_RELOAD_END);
                }
            }
            break;
        }
        default:
        {
            break;
        }
    }

}
// match: 0x016C6200
// stop: relocation CRC: ucIgnore scope 237, ours 236; one more scope before the assert, no PDB block or line entry shows whose
void Sniper2_InventoryWeapon_RangedWeapon::UpdateClientState() {
    const Sniper2_Inventory_Item::State eCurrentState = GetCurrentState();
    const unsigned int uUsageType = GetCurrentUsageType();

    Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();



    if (IsActive() && pxActor && pxActor->IsPlayer()) {

        UpdatePlayerAimData();
    }


    Sniper2_InventoryItem_Weapon::UpdateClientState();

    if (m_fSpreadCoolDownTimer > 0.0f) {

        m_fSpreadCoolDownTimer = m_fSpreadCoolDownTimer - Asura_Timers::GetGameTimeSlice();
    }
    else {

        if (m_fCurrentSpread > GetCurrentBaseSpread()) {

            m_fCurrentSpread = m_fCurrentSpread - Asura_Timers::GetGameTimeSlice() * m_fSpreadCoolDown;
            if (GetCurrentBaseSpread() > m_fCurrentSpread) {

                m_fCurrentSpread = GetCurrentBaseSpread();
            }
        }
    }

    if (GetCurrentBaseSpread() > m_fCurrentSpread) {

        m_fCurrentSpread = m_fCurrentSpread + Asura_Timers::GetGameTimeSlice() * m_fSpreadHeatUp;
        if (m_fCurrentSpread > GetCurrentBaseSpread()) {

            m_fCurrentSpread = GetCurrentBaseSpread();
        }
    }

    m_fCurrentSpread = Asura_Maths::ClampToRange<float>(m_fCurrentSpread, m_fMinSpread, m_fMaxSpread);

    if (eCurrentState != Sniper2_Inventory_Item::USING && m_fNextShotDelay > 0.0f) {

        m_fNextShotDelay = m_fNextShotDelay - Asura_Timers::GetGameTimeSlice();
    }

    switch (eCurrentState) {
        case Sniper2_Inventory_Item::IDLING:
        {

            if (GetTimeInState() > 0.0f) {

                CheckForAutomaticReload();
            }
            break;
        }
        case Sniper2_Inventory_Item::BEGIN_USING:
        {


            if (m_pxClientEffectsHandler && !m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_RELOAD_BEGIN)) {

                RequestNextUsingState();
            }
            break;
        }
        case Sniper2_Inventory_Item::END_USING:
        {




            if (GetTimeInState() > 0.0f && (m_fNextShotDelay <= 0.0f || (m_uPendingUsageType == 1u && uUsageType != 1u))) {

                bool bFinished = false;
                if (uUsageType == 1u) {


                    if (m_pxClientEffectsHandler && !m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_RELOAD_END)) {

                        bFinished = true;
                    }
                }
                else if (m_uPendingUsageType == 1u) {

                    bFinished = true;
                }
                else if (m_bRateOfFireFromAnim) {




                    if (m_pxClientEffectsHandler && !m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_SHOT) && !m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_SHOT_LAST) && !m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_CHAMBER)) {

                        bFinished = true;
                    }
                }
                else {

                    bFinished = true;
                }

                if (bFinished) {

                    if (!GetDestinationState()) {

                        RequestNextInactiveState();
                    }
                    else {

                        RequestNextIdlingState();
                    }
                }
            }

            if (pxActor && pxActor->IsLocalPlayer() && uUsageType != 1u) {

                pxActor->StartNoChangeToRunTimer();
            }

            if (m_pxClientEffectsHandler != NULL) {

                m_pxClientEffectsHandler->StopCameraShake();
            }
            break;
        }
        case Sniper2_Inventory_Item::USING:
        {





            if (GetParentSystem().IsSlave() && GetWeaponType() == SNIPER2_WT_RPG && pxActor && (uUsageType == 3u || uUsageType == 2u)) {

                Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = pxActor->GetAttachmentManager();
                if (pxAttachmentManager != NULL) {

                    pxAttachmentManager->HideAttachment(m_uAmmoRoundAttachmentHash);
                }
            }

            switch (uUsageType) {
                case 3u:
                {

                    if (GetParentSystem().IsMaster()) {


                        if (m_uBurstBulletsToFire > 0u) {

                            UpdateFiring();
                        }
                        else {

                            if (m_bRateOfFireFromAnim) {

                                if (m_pxClientEffectsHandler != NULL) {


                                    if (!m_pxClientEffectsHandler->IsWeaponAnimPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_SHOT) && !m_pxClientEffectsHandler->IsWeaponAnimPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_SHOT_LAST)) {

                                        RequestIdling(false, 0u);
                                    }
                                }
                            }
                            else {

                                m_fNextShotDelay = m_fNextShotDelay - Asura_Timers::GetGameTimeSlice();
                                if (m_pxClientEffectsHandler != NULL) {



                                    float fChamberTime = m_pxClientEffectsHandler->GetWeaponAnimDuration(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_CHAMBER) + Asura_Timers::GetGameTimeSlice();

                                    if (GetTimeInState() > 0.0f && fChamberTime >= m_fNextShotDelay) {

                                        RequestIdling(false, 0u);
                                    }
                                }
                            }
                        }
                    }
                    else {

                        if (m_uBurstBulletsToFire > 0u) {

                            UpdateFiring();
                        }
                        else {

                            if (m_pxClientEffectsHandler != NULL) {

                                if (GetTimeInState() > 0.0f) {

                                    m_uBurstBulletsToFire = 0u;
                                }
                            }
                        }
                    }


                    break;
                }
                case 2u:
                {
                    if (!StillFiring()) {

                        if (GetParentSystem().IsMaster()) {

                            if (m_pxClientEffectsHandler != NULL) {

                                m_pxClientEffectsHandler->StopCameraShake();
                            }
                        }
                        RequestIdling(false, 0u);
                    }
                    else {

                        UpdateFiring();
                    }

                    break;
                }
                case 1u:
                {

                    if (m_pxClientEffectsHandler != NULL) {

                        m_pxClientEffectsHandler->StopCameraShake();

                        unsigned int uActorFlags = m_pxClientEffectsHandler->GetActorAnimFlagsForLastFrame();
                        unsigned int uWeaponFlags = m_pxClientEffectsHandler->GetWeaponAnimFlagsForLastFrame();

                        Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = pxActor ? pxActor->GetAttachmentManager() : NULL;
                        if (pxAttachmentManager != NULL) {

                            bool bEjectFlagOnWeapon = (uWeaponFlags & 0x20000) != 0;
                            bool bEjectFlagOnActor = (uActorFlags & 0x20000) != 0;
                            if (bEjectFlagOnActor || bEjectFlagOnWeapon) {

                                pxAttachmentManager->HideAttachment(m_uAmmoClipAttachmentHash);
                                pxAttachmentManager->HideAttachment(m_uAmmoRoundAttachmentHash);

                                if (m_pxAmmoClipEmitter != NULL) {

                                    Asura_Vector_3 xClipPos;
                                    Asura_Vector_3 xLastClipPos = m_xLastWeaponClipPos;
                                    Asura_Matrix_3x3 xClipOri;
                                    bool bGotMarkerPoint = false;
                                    if (bEjectFlagOnActor) {

                                        bGotMarkerPoint = pxActor->GetMarkerLocationFromHash(0x3B33BED5, &xClipPos, &xClipOri, true, -1, false);
                                        xLastClipPos = m_xLastActorClipPos;
                                        m_bReAttachClip = true;
                                    }
                                    else if (bEjectFlagOnWeapon) {

                                        if (GetSkin()) {

                                            bGotMarkerPoint = GetSkin()->GetCachedMarkerLocationFromHash(m_uClipMarkerHash, &xClipPos, &xClipOri, true, -1);
                                        }
                                    }

                                    if (bGotMarkerPoint) {

                                        Asura_Vector_3 xClipVel(0.0f, dvs_fSniper2_MaxClipVelocity, 0.0f);
                                        if (Asura_Timers::GetGameTimeSlice() != 0.0f) {

                                            Asura_Vector_3 xClipDisplace = xClipPos - xLastClipPos;
                                            if (xClipDisplace.Magnitude() < 1.0f) {

                                                xClipVel = xClipDisplace / Asura_Timers::GetGameTimeSlice();
                                                if (xClipVel.Magnitude() > dvs_fSniper2_MaxClipVelocity) {

                                                    xClipVel.Normalise();
                                                    xClipVel *= dvs_fSniper2_MaxClipVelocity;
                                                }
                                            }
                                        }
                                        m_pxAmmoClipEmitter->Launch(xClipPos, xClipOri, xClipVel);
                                    }
                                }
                            }
                            if (Asura_Timers::GetGameTimeSlice() != 0.0f) {

                                pxActor->GetMarkerLocationFromHash(0x3B33BED5, &m_xLastActorClipPos, NULL, true, -1, true);
                                if (GetSkin()) {

                                    GetSkin()->GetCachedMarkerLocationFromHash(m_uClipMarkerHash, &m_xLastWeaponClipPos, NULL, true, -1);
                                }
                            }
                            if (uActorFlags & 0x1000000) {

                                if (!m_bReAttachClip) {

                                    if (GetWeaponType() == SNIPER2_WT_RPG) {

                                        m_uRoundMarkerHash = pxAttachmentManager->GetAttachmentMarkerID(m_uAmmoRoundAttachmentHash);
                                        pxAttachmentManager->MoveAttachment(m_uAmmoRoundAttachmentHash, 0x3B33BED5, 0u);
                                        pxAttachmentManager->UnhideAttachment(m_uAmmoRoundAttachmentHash);
                                    }
                                    else {

                                        pxAttachmentManager->MoveAttachment(m_uAmmoClipAttachmentHash, 0x3B33BED5, 0u);
                                    }
                                }
                                else {

                                    pxAttachmentManager->UnhideAttachment(m_uAmmoClipAttachmentHash);
                                    pxAttachmentManager->UnhideAttachment(m_uAmmoRoundAttachmentHash);
                                }
                            }
                            if (uActorFlags & 0x8000000) {

                                if (GetWeaponType() == SNIPER2_WT_RPG) {

                                    pxAttachmentManager->MoveAttachment(m_uAmmoRoundAttachmentHash, m_uRoundMarkerHash, 0u);
                                }
                                else {

                                    pxAttachmentManager->MoveAttachment(m_uAmmoClipAttachmentHash, m_uClipMarkerHash, 0u);
                                }
                                m_bReAttachClip = false;
                            }
                        }



                        if ((!m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_RELOAD_ROUND) || (m_pxClientEffectsHandler->GetActorAnimFlagsForLastFrame() & 0x200)) != 0) {


                            if (!m_bReloadHandled) {


                                if (GetParentSystem().IsMaster()) {

                                    DoReload();
                                }
                                m_bReloadHandled = true;
                                pxAttachmentManager->UnhideAttachment(m_uAmmoRoundAttachmentHash);
                            }
                        }

                        if (!m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_RELOAD_ROUND)) {

                            if (GetParentSystem().IsMaster()) {

                                unsigned int uAmmoAvailable = 0u;
                                Sniper2_AmmoType *pxAmmo = GetAmmoTypePtr();
                                if (pxAmmo != NULL) {

                                    uAmmoAvailable = pxAmmo->GetAmmoQuantity();
                                }
                                if (m_bSingleBulletReload && !IsFull() && uAmmoAvailable > 0u) {

                                    StartUsing(1u);
                                }
                                else {

                                    if (RequestIdling(false, 0u)) {

                                        m_bReloadHandled = false;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            break;
        }
        default:
        {
            break;
        }
    }











    if (m_bCasingToEject || m_bIsFullAuto) {


        if (m_pxClientEffectsHandler && (m_pxClientEffectsHandler->GetWeaponAnimFlagsForLastFrame() & 0x10000)) {

            m_bCasingToEject = false;
            Sniper2_ClientEntity_PhysicalObject *pxClient = GetParentSystem().GetParentClient();
            if (pxClient && m_pxCasingEmitter) {

                Asura_Vector_3 xCasingPos;
                Asura_Matrix_3x3 xCasingOri;
                Asura_Vector_3 xCasingVel(1.0f, 0.0f, 0.0f);
                unsigned int uMarkerHash = 0x36687B54;
                if (pxClient->GetMarkerLocationFromHash(uMarkerHash, &xCasingPos, &xCasingOri, true, GetAttachmentID(), false)) {

                    xCasingVel = xCasingVel.ChooseRandomDirectionInCone(Asura_Maths::DegToRad(20.0f), 0.0f);
                    xCasingVel = xCasingVel * xCasingOri;
                    xCasingVel *= 2.0f;
                    m_pxCasingEmitter->Launch(xCasingPos, xCasingOri, xCasingVel);
                }
                else {

                    ASURA_ASSERT(false, "Missing Bullet_Eject markerpoint on weapon.");
                }
            }
        }
    }



    if (pxActor && pxActor->IsPlayer() && IsActive()) {

        m_xPreviousTargetPosition = m_xTargetPosition;


        Asura_Vector_3 xFirePosition;
        Asura_Matrix_3x3 xFireOrientation;
        Asura_Vector_3 xFireDirection;
        float fRange = CalculateFiringDataForCamera(1000.0f, xFirePosition, xFireOrientation);
        xFireDirection = Asura_Vector_3(xFireOrientation.e13, xFireOrientation.e23, xFireOrientation.e33);
        m_xTargetPosition = xFirePosition + xFireDirection * fRange;
    }
}
// match: 0x016C7860
// Sniper2_InventoryWeapon_RangedWeapon::SkipClientState
void Sniper2_InventoryWeapon_RangedWeapon::SkipClientState() {
    const Sniper2_Inventory_Item::State eCurrentState = GetCurrentState();
    const unsigned int uUsageType = GetCurrentUsageType();


    Sniper2_InventoryItem_Weapon::SkipClientState();

    switch (eCurrentState) {

        case Sniper2_Inventory_Item::BEGIN_USING:
        {
            break;
        }
        case Sniper2_Inventory_Item::END_USING:
        {

            if (!GetDestinationState()) {

                RequestNextInactiveState();
            }
            else {

                RequestNextIdlingState();
            }

            break;
        }
        case Sniper2_Inventory_Item::USING:
        {

            switch (uUsageType) {
                case 3u:
                {

                    if (m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_ANY)) {

                        m_pxClientEffectsHandler->StopEffect(true);
                    }

                    m_uBurstBulletsToFire = 0u;
                    if (GetParentSystem().IsMaster()) {

                        RequestIdling(false, 0u);
                    }

                    break;
                }
                case 2u:
                {

                    if (GetParentSystem().IsMaster()) {

                        RequestIdling(false, 0u);
                    }

                    break;
                }
                case 1u:
                {


                    if (m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_RELOAD_ROUND)) {

                        m_pxClientEffectsHandler->StopEffect(true);
                    }

                    if (GetParentSystem().IsMaster()) {

                        if (RequestIdling(false, 0u)) {

                            m_bReloadHandled = false;
                        }
                    }
                }
            }
        }
    }















}
// match: 0x016C7A70
// Sniper2_InventoryWeapon_RangedWeapon::GetSkin
Asura_Animation *Sniper2_InventoryWeapon_RangedWeapon::GetSkin() {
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
}
// match: 0x016C7B90
// Sniper2_InventoryWeapon_RangedWeapon::AttachItem
void Sniper2_InventoryWeapon_RangedWeapon::AttachItem(unsigned int uBPHash, Asura_PhysicalObject_AttachmentManager &xAttachmentManager) {
    Sniper2_InventoryItem_Weapon::AttachItem(uBPHash, xAttachmentManager);

    const Asura_Blueprint *pxClipAttachBP = Asura_Blueprint_System::GetBlueprintByHashID(uBPHash, m_uAmmoClipAttachmentHash);
    if (pxClipAttachBP != NULL) {

        xAttachmentManager.AddAttachment(pxClipAttachBP, 0u, 0u, 0u);
        xAttachmentManager.ChangeAttachmentState(m_uAmmoClipAttachmentHash, Asura_ContainerState::GetOnStateHash(), 0u);
    }

    const Asura_Blueprint *pxRoundAttachBP = Asura_Blueprint_System::GetBlueprintByHashID(uBPHash, m_uAmmoRoundAttachmentHash);
    if (pxRoundAttachBP != NULL) {

        xAttachmentManager.AddAttachment(pxRoundAttachBP, 0u, 0u, 0u);
        xAttachmentManager.ChangeAttachmentState(m_uAmmoRoundAttachmentHash, Asura_ContainerState::GetOnStateHash(), 0u);
        if (IsEmpty()) {

            xAttachmentManager.HideAttachment(m_uAmmoRoundAttachmentHash);
        }
    }

    const Asura_Blueprint *pxScopeAttachBP = Asura_Blueprint_System::GetBlueprintByHashID(uBPHash, m_uScopeAttachmentHash);
    if (pxScopeAttachBP != NULL) {

        xAttachmentManager.AddAttachment(pxScopeAttachBP, 0u, 0u, 0u);
        xAttachmentManager.ChangeAttachmentState(m_uScopeAttachmentHash, Asura_ContainerState::GetOnStateHash(), 0u);
    }

    Sniper2_Inventory_System &xParentSystem = GetParentSystem();
    if (xParentSystem.IsClientSide()) {

        if (m_pxCasingEmitter == NULL) {

            Sniper2_AmmoType *pxAmmo = GetAmmoTypePtr();
            if (pxAmmo != NULL) {

                unsigned int uShellCasingHash = pxAmmo->GetShellCasingHash();
                if (uShellCasingHash == 0u) {

                    uShellCasingHash = 0x3880AD49;
                }
                unsigned int uMaxCasings = dbg_uMaxBulletCasings;
                if (GetParentSystem().IsAIActor()) {

                    uMaxCasings = 2u;
                }
                else {

                    uMaxCasings = Asura_Maths::Min<unsigned int>(uMaxCasings, GetMagazineSize());
                    uMaxCasings = Asura_Maths::Min<unsigned int>(uMaxCasings, Asura_Maths::FloatToInt_Chop(GetRateOfFire() * 5.0f));
                }
                m_pxCasingEmitter = new Sniper2_Ephemeron_Emitter(uShellCasingHash, uMaxCasings, xParentSystem.GetOwnerGuid(), true);
                m_pxCasingEmitter->SetSoundEventHash(0x94DD9381);
            }
        }

        if (m_pxAmmoClipEmitter == NULL) {

            if (pxClipAttachBP != NULL) {

                unsigned int uAmmoClipSkinHash = pxClipAttachBP->GetParameterAsHash(0x35E57D, 0u);
                if (uAmmoClipSkinHash != 0u) {

                    m_pxAmmoClipEmitter = new Sniper2_Ephemeron_Emitter(uAmmoClipSkinHash, dbg_uMaxAmmoClips, xParentSystem.GetOwnerGuid(), false);
                    m_pxAmmoClipEmitter->SetMaxTime(dbg_fAmmoClipEmitterMaxTime);
                }
            }
        }
    }

    if (m_pxClientEffectsHandler != NULL) {

        Asura_AnimationAttachment *pxWeaponAnimAttachment = NULL;

        const Sniper2_ClientEntity_PhysicalObject *pxActor = GetParentSystem().GetParentClient();
        if (pxActor != NULL) {

            const Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = pxActor->GetAttachmentManager();
            if (pxAttachmentManager != NULL) {

                pxWeaponAnimAttachment = pxAttachmentManager->GetAnimationAttachment(GetAttachmentID());
            }
        }

        m_pxClientEffectsHandler->SetWeaponAnimAttachment(pxWeaponAnimAttachment);
    }
}
// match: 0x016C82F0
// Sniper2_InventoryWeapon_RangedWeapon::DetachItem
void Sniper2_InventoryWeapon_RangedWeapon::DetachItem(Asura_PhysicalObject_AttachmentManager &xAttachmentManager) {
    xAttachmentManager.DestroyAttachment(m_uAmmoClipAttachmentHash);
    xAttachmentManager.DestroyAttachment(m_uAmmoRoundAttachmentHash);
    xAttachmentManager.DestroyAttachment(m_uScopeAttachmentHash);

    if (m_pxCasingEmitter != NULL) {

        delete m_pxCasingEmitter;
        m_pxCasingEmitter = NULL;
    }

    if (m_pxAmmoClipEmitter != NULL) {

        delete m_pxAmmoClipEmitter;
        m_pxAmmoClipEmitter = NULL;
    }

    if (m_pxClientEffectsHandler != NULL) {

        m_pxClientEffectsHandler->SetWeaponAnimAttachment(NULL);
        delete m_pxClientEffectsHandler;
        m_pxClientEffectsHandler = NULL;
    }

    Sniper2_InventoryItem_Weapon::DetachItem(xAttachmentManager);
}
// match: 0x016C8540
// Sniper2_InventoryWeapon_RangedWeapon::RenderEmitters
void Sniper2_InventoryWeapon_RangedWeapon::RenderEmitters() {
    if (m_pxCasingEmitter != NULL) {
        m_pxCasingEmitter->Render();
    }
    if (m_pxAmmoClipEmitter != NULL) {
        m_pxAmmoClipEmitter->Render();
    }
}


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
}



// match: 0x016C8820
// Sniper2_InventoryWeapon_RangedWeapon::GetFakeRange
float Sniper2_InventoryWeapon_RangedWeapon::GetFakeRange(float fActualRange) {
    return Asura_Maths::Power(fActualRange, Sniper2_InventoryWeapon_RangedWeapon::s_fFakeRangePower);
}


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
void Sniper2_InventoryWeapon_RangedWeapon::InitialiseFromBlueprint() {
    if (!s_bScoreParamsLoaded) {

        const Asura_Blueprint *pxScoreBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0x72ADFECF);
        if (pxScoreBlueprint != NULL) {

            s_fGrenadeShotScore = pxScoreBlueprint->GetParameterAsFloat(0x4BB7649E, s_fGrenadeShotScore);
            s_fMovingTargetScore = pxScoreBlueprint->GetParameterAsFloat(0xE96BC77E, s_fMovingTargetScore);
            s_fScoreStep = pxScoreBlueprint->GetParameterAsFloat(0x5E67CC59, s_fScoreStep);
            s_fEmptyLungMultiplier = pxScoreBlueprint->GetParameterAsFloat(0xBE4BC22C, s_fEmptyLungMultiplier);
            for (unsigned int u = 0; u < 5; u++) {

                s_afScoreRanges[u] = pxScoreBlueprint->GetParameterAsFloat(0x3A4AE9AF + u, s_afScoreRanges[u]);
                s_afScoreRangeMultipliers[u] = pxScoreBlueprint->GetParameterAsFloat(0xDBE7F8F5 + u, s_afScoreRangeMultipliers[u]);
            }
            s_fLegScore = pxScoreBlueprint->GetParameterAsFloat(0x801FC92, s_fLegScore);
            s_fArmScore = pxScoreBlueprint->GetParameterAsFloat(0x9E4B8784, s_fArmScore);
            s_fHeadScore = pxScoreBlueprint->GetParameterAsFloat(0x8AF39980, s_fHeadScore);
            s_fChestScore = pxScoreBlueprint->GetParameterAsFloat(0x6AD31BF, s_fChestScore);
            s_fAbdoScore = pxScoreBlueprint->GetParameterAsFloat(0x90858374, s_fAbdoScore);
            s_fMultiKillMultiplier = pxScoreBlueprint->GetParameterAsFloat(0x3B4A62E9, s_fMultiKillMultiplier);
            s_uMaximumKillStreakForScore = pxScoreBlueprint->GetParameterAsUInt(0xB8B23523, s_uMaximumKillStreakForScore);
            s_fKillStreakMultiplier = pxScoreBlueprint->GetParameterAsFloat(0xB5C88922, s_fKillStreakMultiplier);

            s_fFakeRangePower = pxScoreBlueprint->GetParameterAsFloat(0x24C350E, s_fFakeRangePower);



            s_fBulletCamScoreThresholdInitialMultiplier = pxScoreBlueprint->GetParameterAsFloat(0xEE233D95, s_fBulletCamScoreThresholdInitialMultiplier);


            s_fBulletCamScoreThresholdReductionMultiplier = pxScoreBlueprint->GetParameterAsFloat(0xFB638604, s_fBulletCamScoreThresholdReductionMultiplier);


            s_fBulletCamScoreThresholdHoldTime = pxScoreBlueprint->GetParameterAsFloat(0x61E274E0, s_fBulletCamScoreThresholdHoldTime);


            s_fBulletCamScoreThresholdReductionTime = pxScoreBlueprint->GetParameterAsFloat(0xF528432B, s_fBulletCamScoreThresholdReductionTime);


            s_fBulletCamScoreThresholdZeroValue = pxScoreBlueprint->GetParameterAsFloat(0xC325F69A, s_fBulletCamScoreThresholdZeroValue);


            s_bBulletCamScoreThresholdAddNewScore = pxScoreBlueprint->GetParameterAsBool(0x55F8D301, s_bBulletCamScoreThresholdAddNewScore);



            s_fBulletCamRecentSequenceLowScoreMultiplier = pxScoreBlueprint->GetParameterAsFloat(0x480AB8D8, s_fBulletCamRecentSequenceLowScoreMultiplier);


            s_fBulletCamRecentSequenceLowScoreThreshold = pxScoreBlueprint->GetParameterAsFloat(0xCE0FC2D5, s_fBulletCamRecentSequenceLowScoreThreshold);


            s_fBulletCamRecentSequenceLowScoreDecayTime = pxScoreBlueprint->GetParameterAsFloat(0x322E5BF1, s_fBulletCamRecentSequenceLowScoreDecayTime);


            s_fBulletCamRecentSequenceHighScoreMultiplier = pxScoreBlueprint->GetParameterAsFloat(0xB94A789E, s_fBulletCamRecentSequenceHighScoreMultiplier);


            s_fBulletCamRecentSequenceHighScoreThreshold = pxScoreBlueprint->GetParameterAsFloat(0xC6CF031B, s_fBulletCamRecentSequenceHighScoreThreshold);


            s_fBulletCamRecentSequenceHighScoreDecayTime = pxScoreBlueprint->GetParameterAsFloat(0x2AED9C37, s_fBulletCamRecentSequenceHighScoreDecayTime);

            s_bScoreParamsLoaded = true;
        }
    }
    Sniper2_InventoryItem_Weapon::InitialiseFromBlueprint();

    const Asura_Blueprint *pxBlueprint = GetBlueprint();
    if (pxBlueprint != NULL) {

        const Asura_Blueprint *pxWeaponDiff = Sniper2_Settings::GetDifficultyBPWeapon();
        bool bIgnoreSingleBulletReload = Sniper2_Blueprint_Helpers::GetParameterAsBool(pxWeaponDiff, 0xF5ECE2B5, false);
        if (bIgnoreSingleBulletReload) {

            m_bSingleBulletReload = false;
        }
        else {

            m_bSingleBulletReload = pxBlueprint->GetParameterAsBool(0xC1447763, false);
        }


        m_fChestKillzoneRadius = Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxWeaponDiff, 0x8C4E4E5D, 0.15f);


        m_fGutIncapacitateRadius = Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxWeaponDiff, 0x8464A3D0, 0.15f);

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
        m_fMinSpread = Asura_Maths::DegToRad(pxBlueprint->GetParameterAsFloat(0x42091245, 0.0f));
        m_fMaxSpread = Asura_Maths::DegToRad(pxBlueprint->GetParameterAsFloat(0x13FDFBD7, 1.0f));
        m_fBaseSpread = Asura_Maths::DegToRad(pxBlueprint->GetParameterAsFloat(0x5A4D784, 1.0f));
        m_fSpreadShotBoost = Asura_Maths::DegToRad(pxBlueprint->GetParameterAsFloat(0xCEF714D6, 1.0f));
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
        m_bIsFullAuto = pxBlueprint->GetParameterAsBool(0x1C3963E8, false);
        m_fRateOfFire = pxBlueprint->GetParameterAsFloat(0xAAB7656D, 0.0f);
        m_bRateOfFireFromAnim = pxBlueprint->GetParameterAsBool(0xDA7B9D28, false);
        m_bEnableForceReload = pxBlueprint->GetParameterAsBool(0x8CB0C66D, false);
        m_bIsSilenced = pxBlueprint->GetParameterAsBool(0xE780E30D, false);
        m_fForceReloadWhenAmmoFallTo = pxBlueprint->GetParameterAsFloat(0x50FA6128, 0.0f);
        m_uNumProjectilesPerShot = pxBlueprint->GetParameterAsUInt(0xBDF7C4B3, 0u);
        m_uClickHash = pxBlueprint->GetParameterAsHash(0x8AE88296, 0u);
        m_uClickHashDirect = pxBlueprint->GetParameterAsHash(0x48D1CA41, 0u);
        unsigned int uGraphHash = pxBlueprint->GetParameterAsHash(0x1B978A2, 0u);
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
        const Asura_Blueprint *pxClipAttachBP = Asura_Blueprint_System::GetBlueprintByHashID(0x843A3731, m_uAmmoClipAttachmentHash);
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


        m_pxAISpreadVsDistanceGraph = uSpreadAIDistanceGraphID ? Asura_Blueprint_System::GetGraph<float>(0x9372777F, uSpreadAIDistanceGraphID) : NULL;

        m_fHRBoostPerShot = pxBlueprint->GetParameterAsFloat(0xE9CB929E, m_fHRBoostPerShot);

        m_uHUDImage_Hash = pxBlueprint->GetParameterAsHash(0x2D39C978, 0u);

    }
    else {
        ASURA_ASSERTF(false, "Sniper2_InventoryWeapon_RangedWeapon::InitialiseFromBlueprint - cannot find blueprint %u to initialise from.", GetItemBlueprintHash());
    }
}





// match: 0x016CA460
// Sniper2_InventoryWeapon_RangedWeapon::StartUsing
void Sniper2_InventoryWeapon_RangedWeapon::StartUsing(const unsigned int uUsageType)
{
    switch (uUsageType) {
        case 3u:
        {

            m_bAttackHeld = true;
            m_uMaxBurstBulletsToFire = Asura_Random::GetIntU(GetBurstFireMinShots(), GetBurstFireMaxShots());
            m_uBurstBulletsToFire = m_uMaxBurstBulletsToFire;
            HandleStartFiringEffects(uUsageType);


            break;
        }
        case 2u:
        {
            m_bAttackHeld = true;
            m_uBurstBulletsToFire = 0u;
            HandleStartFiringEffects(uUsageType);


            break;
        }
        case 1u:
        {
            m_bReloadHandled = false;
            m_uBurstBulletsToFire = 0u;
            HandleStartReloadEffects();
        }
    }







}

// match: 0x016CA640
// Sniper2_InventoryWeapon_RangedWeapon::HandleReload
void Sniper2_InventoryWeapon_RangedWeapon::HandleReload()
{
    Sniper2_AmmoType *pxAmmo = GetAmmoTypePtr();
    if (pxAmmo != NULL) {

        unsigned int uNewClipSize = 0u;
        unsigned int uAmmoClipMax = GetMagazineSize();
        unsigned int uAmmoCurrent = GetCurrentAmmoQuantity();

        unsigned int uAmmoStored = pxAmmo->GetAmmoQuantity();
        unsigned int uAmmoRequired = uAmmoClipMax - uAmmoCurrent;
        unsigned int uAmountToRemove = 0u;

        if (IsSingleBulletReload()) {

            uAmmoRequired = 1u;
        }

        if (uAmmoRequired > uAmmoStored && !GetParentSystem().InfiniteAmmo() && GetParentSystem().IsPlayer()) {

            uNewClipSize = uAmmoCurrent + uAmmoStored;
            uAmountToRemove = uAmmoStored;
        }
        else {

            uNewClipSize = uAmmoCurrent + uAmmoRequired;
            uAmountToRemove = uAmmoRequired;
        }

        pxAmmo->ReduceAmmoQuantity(uAmountToRemove);

        SetCurrentAmmoQuantity(uNewClipSize);
    }

    if (m_pxClientEffectsHandler != NULL) {

        if (!IsEmpty()) {

            m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_IDLE);
        }
    }
}
// match: 0x016CA850
// Sniper2_InventoryWeapon_RangedWeapon::DoReload
void Sniper2_InventoryWeapon_RangedWeapon::DoReload() {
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
}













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
}











// match: 0x016CABF0
// Sniper2_InventoryWeapon_RangedWeapon::UpdateFiring
void Sniper2_InventoryWeapon_RangedWeapon::UpdateFiring()
{
    Sniper2_ClientEntity_PhysicalObject *pxClient = GetParentSystem().GetParentClient();
    ASURA_ASSERT(pxClient, "No client actor found");
    if (pxClient == NULL) {

        return;
    }

    unsigned int uUsageType = GetCurrentUsageType();

    if (uUsageType < 2u || uUsageType >= 4u) {

        return;
    }

    UpdateFireEffects(uUsageType);

    float fTimeSliceRemaining = Asura_Timers::GetGameTimeSlice();

    unsigned int uShotsToFire = 0u;

    while (fTimeSliceRemaining > 0.0f) {

        if (m_fNextShotDelay > 0.0f) {

            if (m_fNextShotDelay > fTimeSliceRemaining) {

                m_fNextShotDelay -= fTimeSliceRemaining;
                fTimeSliceRemaining = 0.0f;

            }
            else {
                fTimeSliceRemaining -= m_fNextShotDelay;
                m_fNextShotDelay = 0.0f;
            }
        }
        if (m_fNextShotDelay <= 0.0f) {


            if (GetCurrentAmmoQuantity()) {

                if (m_bRateOfFireFromAnim && IsFullAuto()) {

                    m_fNextShotDelay = m_pxClientEffectsHandler->GetWeaponAnimDuration(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_SHOT);
                }
                else if (!m_bRateOfFireFromAnim) {

                    m_fNextShotDelay = 1.0f / GetRateOfFire();
                }


                Sniper2_ClientEntity_Actor *pxClientActor = GetParentSystem().GetParentClientActor();

                if (pxClientActor != NULL) {


                    if (!pxClientActor->IsMounted()) {

                        DecreaseAmmoQuantity(1u);
                    }
                }

                if (IsEmpty() && m_pxClientEffectsHandler && !m_bRateOfFireFromAnim) {

                    float fChamberDuration = m_pxClientEffectsHandler->GetWeaponAnimDuration(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_CHAMBER);
                    m_fNextShotDelay -= fChamberDuration;
                }
                uShotsToFire++;
                if (m_uBurstBulletsToFire != 0u) {

                    m_uBurstBulletsToFire--;
                }
                if (!IsFullAuto() && m_uBurstBulletsToFire == 0u) {


                    fTimeSliceRemaining = 0.0f;
                }

            }
            else {

                m_fNextShotDelay = dvs_fClickCycleTime;

                if (GetParentSystem().IsClientSide()) {

                    const Asura_Sound_Event *pxSoundEvent = NULL;
                    if (IsOwnerLocalPlayer()) {

                        pxSoundEvent = Asura_Sound_Event_Storage::FindEvent(GetClickHashDirect());

                    }
                    else {
                        pxSoundEvent = Asura_Sound_Event_Storage::FindEvent(GetClickHash());
                    }
                    if (pxSoundEvent != NULL) {

                        Asura_Vector_3 xFirePosition(Asura_Maths::ZeroVector3);

                        if (pxClient->GetMarkerLocationFromHash(0x1A7D2, &xFirePosition, NULL, true, 0xFFFFFFFFu, false)) {

                            Asura_Sound_Event_System::PlayEvent(pxSoundEvent, NULL, &xFirePosition, 1.0f, GetParentSystem().GetOwnerGuid(), 1.0f);
                        }
                    }
                }

                if (GetParentSystem().IsMaster()) {

                    RequestEndUsage(false, 0u);
                }
                fTimeSliceRemaining = 0.0f;
            }
        }
    }

    if (uShotsToFire == 0u) {

        return;
    }

    m_bCasingToEject = true;

    if (GetParentSystem().IsMaster()) {

        const unsigned int uMuzMP = GetBulletStartMarker();
        Asura_Vector_3 xFirePosition;
        Asura_Vector_3 xFireDirection;
        Asura_Matrix_3x3 xMuzzleOri;
        float fRange;
        unsigned int uTargetGuid = 999u;



        float fAISpreadDistanceToTargetMultiplier = 1.0f;
        float fAISpreadTargetInCoverMultiplier = 1.0f;
        float fAIDifficultyWeaponSpreadMultiplier = 1.0f;

        unsigned int uOwnerActorGuid = GetParentSystem().GetOwnerGuid();



        if (pxClient->GetClassification() == 0x8018) {

            const Sniper2_ServerEntity_Turret *pxServerTurret = Sniper2_ServerEntity_Turret::FindEntity(pxClient->GetGuid());
            if (pxServerTurret != NULL) {


                uOwnerActorGuid = pxServerTurret->GetOccupierGuid();
            }
        }

        const Sniper2_ServerEntity_Actor *pxServerActor = Sniper2_ServerEntity_Actor::FindEntity(uOwnerActorGuid);
        if (pxServerActor && pxServerActor->IsAIActor() && pxServerActor->GetProjectBrain()) {

            const unsigned int uAITargetGuid = pxServerActor->GetProjectBrain()->GetBestTargetGuid();

            if (uAITargetGuid != 999u) {

                fAISpreadDistanceToTargetMultiplier = GetAISpreadDistanceToTargetMultiplier(uAITargetGuid, pxServerActor->GetPosition());
                fAISpreadTargetInCoverMultiplier = GetAISpreadTargetInCoverMultiplier(uAITargetGuid);
            }
        }


        const Asura_Blueprint *pxAIDiff = Sniper2_Settings::GetDifficultyBPAI();
        if (pxAIDiff != NULL) {

            fAIDifficultyWeaponSpreadMultiplier = Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxAIDiff, 0x95651C1B, 1.0f);
        }





        CalculateFiringData(uMuzMP, GetMaxRange(), xFirePosition, xFireDirection, xMuzzleOri, fRange, &uTargetGuid);

        for (unsigned int u = 0u; u < uShotsToFire; u++) {

            float fClosenessMin = dbg_fStartRange;
            int iErrorCount = 0;
            Asura_LinkList<Asura_Vector_2> xShotList;

            while (xShotList.Size() < GetNumProjectilesPerShot()) {

                Asura_Vector_2 xRandomDir;
                do {

                    if (iErrorCount > dbg_iErrorCountMax) {

                        iErrorCount = 0;
                        fClosenessMin -= dbg_fAcceptRangeVarience;
                    }
                    xRandomDir.RandomVector();

                } while (!IsRoomToFire(xShotList, xRandomDir, fClosenessMin, iErrorCount));

                xShotList.Push_Back(xRandomDir);
            }

            unsigned int uShotItr = 0u;
            while (xShotList.Size() > 0u) {

                Asura_Vector_3 xShotDirection(xFireDirection);
                if (xShotList.Front()) {

                    float fSpread = GetCurrentSpread();
                    if (pxClient && pxClient->IsPlayer()) {

                        Sniper2_ClientEntity_Actor *pxClientActor = GetParentSystem().GetParentClientActor();

                        if (pxClientActor != NULL) {

                            Sniper2_Actor_Camera *pxCamera = pxClientActor->GetActorCamera();

                            if (pxCamera != NULL) {



                                if (pxCamera->GetCurrentMode() == Sniper2_Actor_Camera::FIRST_PERSON_CAM || dvs_bNoSpread) {

                                    fSpread = 0.0f;
                                }
                            }
                        }

                    }

                    else if (pxServerActor && pxServerActor->IsAISniper() && !GetWeaponSlot()) {

                        fSpread = 0.0f;

                    }
                    else {
                        fSpread *= fAISpreadDistanceToTargetMultiplier;
                        fSpread *= fAISpreadTargetInCoverMultiplier;
                        fSpread *= fAIDifficultyWeaponSpreadMultiplier;
                    }


                    xShotDirection = Sniper2_Maths::OffsetDirectionInCone(xShotDirection, xShotList.Front()->Data(), fSpread);

                    xShotList.PopFront();

                }
                else {

                    xShotList.Clear();
                    break;
                }

                FireShot(xShotDirection);

                uShotItr++;
            }

            if (m_bModifyShotBoost) {

                m_fCurrentSpread += m_fSpreadShotBoost * GetCurrentSpreadMultiplier();

            }
            else {
                m_fCurrentSpread += m_fSpreadShotBoost;
            }
            if (m_fCurrentSpread > m_fMaxSpread) {

                m_fCurrentSpread = m_fMaxSpread;
            }
            m_fSpreadCoolDownTimer = m_fSpreadCoolDownDelayTime;
        }
    }

    HandleFireShotEffects(uUsageType);
}
// match: 0x016CBB40
// Sniper2_InventoryWeapon_RangedWeapon::IsOwnerLocalPlayer
bool Sniper2_InventoryWeapon_RangedWeapon::IsOwnerLocalPlayer() const {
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
    const Sniper2_Inventory_System &xParentSystem = m_xParentGroup.GetParentSystem();

    if (m_pxClientEffectsHandler != NULL) {

        m_pxClientEffectsHandler->DoScopeGlint();
    }
    else if (xParentSystem.IsServerSide()) {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(32870, 0u, 0, NULL);


        if (pxMessage != NULL) {

            const unsigned int uOwnerGuid = xParentSystem.GetOwnerGuid();
            pxMessage->SetFromGuid(uOwnerGuid);
            pxMessage->SetToGuid(2u);

            Asura_Network::Send(pxMessage, true, true);
        }
    }
    else {

        ASURA_ASSERT(false, "No Client effects handler and we are not Server side, glint can not play!!");
    }
}
// match: 0x016CC1A0
// Sniper2_InventoryWeapon_RangedWeapon::HandleStartReloadEffects
void Sniper2_InventoryWeapon_RangedWeapon::HandleStartReloadEffects() {
    if (m_pxClientEffectsHandler != NULL) {

        Sniper2_ClientEntity_PhysicalObject *pxOwner = GetParentSystem().GetParentClient();
        ASURA_ASSERT(pxOwner != NULL, "No client owner");
        if (pxOwner != NULL) {

            if (GetCurrentAmmoQuantity() == 0.0f) {

                m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_RELOAD_ROUND_EMPTY);
            }
            else {

                m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_RELOAD_ROUND);
            }
        }
    }

}
// match: 0x016CC2F0
// Sniper2_InventoryWeapon_RangedWeapon::HandleStopReloadEffects
void Sniper2_InventoryWeapon_RangedWeapon::HandleStopReloadEffects(bool bInstant) {
    if (m_pxClientEffectsHandler != NULL) {

        Sniper2_ClientEntity_PhysicalObject *pxOwner = GetParentSystem().GetParentClient();
        ASURA_ASSERT(pxOwner != NULL, "No client owner");
        if (pxOwner != NULL) {

            m_pxClientEffectsHandler->StopEffect(bInstant);
        }

        Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = pxOwner ? pxOwner->GetAttachmentManager() : NULL;
        if (bInstant && pxAttachmentManager != NULL) {

            m_bReAttachClip = false;
            pxAttachmentManager->MoveAttachment(m_uAmmoClipAttachmentHash, m_uClipMarkerHash, 0u);
            if (!pxAttachmentManager->IsAttachmentLinked(m_uAmmoClipAttachmentHash)) {

                pxAttachmentManager->UnhideAttachment(m_uAmmoClipAttachmentHash);
            }


            if (GetWeaponType() == SNIPER2_WT_RPG && m_uRoundMarkerHash != 0u) {

                if (pxAttachmentManager->GetAttachmentMarkerID(m_uAmmoRoundAttachmentHash) != m_uRoundMarkerHash) {

                    pxAttachmentManager->MoveAttachment(m_uAmmoRoundAttachmentHash, m_uRoundMarkerHash, 0u);
                    pxAttachmentManager->HideAttachment(m_uAmmoRoundAttachmentHash);
                }
            }
        }
    }
}
// match: 0x016CC530
// Sniper2_InventoryWeapon_RangedWeapon::GetCurrentCameraFOV
float Sniper2_InventoryWeapon_RangedWeapon::GetCurrentCameraFOV() const {
    if (GetParentSystem().IsPlayer()) {
        if (GetParentSystem().GetParentClientActor()) {
            if (GetParentSystem().GetParentClientActor()->GetActorCamera()) {
                return GetParentSystem().GetParentClientActor()->GetActorCamera()->GetCameraFOV();
            }
        }
    }
    return m_fWeaponZoomMin;
}
// match: 0x016CC650
// Sniper2_InventoryWeapon_RangedWeapon::GetCurrentCameraFOVScaledForGraph
float Sniper2_InventoryWeapon_RangedWeapon::GetCurrentCameraFOVScaledForGraph() const {
    float fScaledZoom = (Asura_Maths::RadToDeg(GetCurrentCameraFOV()) - m_fWeaponZoomMax) / (m_fWeaponZoomMin - m_fWeaponZoomMax);



    if (fScaledZoom > 1.0f) {
        return 1.0f;
    } else {
        if (0.0f > fScaledZoom) {
            return 0.0f;
        }
    }
    return fScaledZoom;
}
// match: 0x016CC740
// Sniper2_InventoryWeapon_RangedWeapon::HandleStartFiringEffects
void Sniper2_InventoryWeapon_RangedWeapon::HandleStartFiringEffects(const unsigned int uUsageType) {
    if (m_pxClientEffectsHandler == NULL) {

        return;
    }

    if (!IsEmpty()) {

        const float fRecoil = m_pxWeaponRecoil ? m_pxWeaponRecoil->GetValueAtTime(GetCurrentCameraFOVScaledForGraph()) : 0.0f;
        m_pxClientEffectsHandler->DoWeaponRecoilGrunt(fRecoil);
        m_fGruntTimer = 1.0f;

        m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_BEGIN);
    }
    m_bStartedFireLoop = false;
}

// match: 0x016CC880
// Sniper2_InventoryWeapon_RangedWeapon::HandleFireShotEffects
void Sniper2_InventoryWeapon_RangedWeapon::HandleFireShotEffects(const unsigned int uUsageType)
{
    bool bScopedMode = false;

    Sniper2_ClientEntity_Actor *pxClientActor = GetParentSystem().GetParentClientActor();
    if (pxClientActor != NULL) {

        Sniper2_Actor_InputHandler *pxInputHandler = pxClientActor->GetInputHandler();
        if (pxInputHandler != NULL) {


            bScopedMode = pxInputHandler->IsScoped();

            Sniper2_Actor_Camera *pxCamera = pxClientActor->GetActorCamera();
            if (pxCamera != NULL) {

                if (pxCamera->GetCurrentMode() == Sniper2_Actor_Camera::FIRST_PERSON_CAM) {

                    const float fRecoil = m_pxWeaponRecoil ? m_pxWeaponRecoil->GetValueAtTime(GetCurrentCameraFOVScaledForGraph()) : 0.0f;
                    pxInputHandler->TriggerWeaponRecoil(fRecoil);
                }
            }
        }
    }

    if (m_pxClientEffectsHandler == NULL) {

        return;
    }




    const Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();

    if (!bScopedMode || (pxPlayer && pxPlayer->IsBulletCamActive() && !pxPlayer->GetBulletCamera().IsHandlingMuzzleFlash(GetParentSystem().GetOwnerGuid()))) {

        m_pxClientEffectsHandler->DoMuzzleFlash(0u);
    }

    if (IsEmpty()) {

        m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_SHOT_LAST);
    }
    else {

        m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_SHOT);
    }

    m_pxClientEffectsHandler->DoRecoilCameraShake(GetParentSystem().GetOwnerGuid());

    if (IsEmpty()) {

        m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_IDLE_EMPTY);
    }
}
// match: 0x016CCB40
// Sniper2_InventoryWeapon_RangedWeapon::UpdateFireEffects
void Sniper2_InventoryWeapon_RangedWeapon::UpdateFireEffects(const unsigned int uUsageType) {
    if (m_pxClientEffectsHandler == NULL) {

        return;
    }





    if (!IsEmpty() && !m_bStartedFireLoop && !m_pxClientEffectsHandler->IsWeaponAnimPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_BEGIN)) {

        m_bStartedFireLoop = true;
        m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_LOOP);
    }

    m_pxClientEffectsHandler->UpdateEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_LOOP);

    if (uUsageType == 2u && !IsEmpty()) {

        m_fGruntTimer = Asura_Maths::Max<float>(0.0f, m_fGruntTimer - Asura_Timers::GetGameTimeSlice());
        if (m_fGruntTimer == 0.0f) {

            const float fRecoil = m_pxWeaponRecoil ? m_pxWeaponRecoil->GetValueAtTime(GetCurrentCameraFOVScaledForGraph()) : 0.0f;
            m_pxClientEffectsHandler->DoWeaponRecoilGrunt(fRecoil);
            m_fGruntTimer = 1.0f;
        }
    }
}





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
void Sniper2_InventoryWeapon_RangedWeapon::ChangeItemLocation(const unsigned int uNewMarkerPointID) {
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
}
// match: 0x016CCFB0
// Sniper2_InventoryWeapon_RangedWeapon::IsAttachIDCritical
bool Sniper2_InventoryWeapon_RangedWeapon::IsAttachIDCritical(unsigned int uAttachID) const {
    if (GetWeaponType() == SNIPER2_WT_RPG) {
        return uAttachID == m_uAmmoRoundAttachmentHash;
    } return false;
}


// match: 0x016CD030
// Sniper2_InventoryWeapon_RangedWeapon::GetCriticalInventoryItem
unsigned int Sniper2_InventoryWeapon_RangedWeapon::GetCriticalInventoryItem() const {
    if (GetWeaponType() == SNIPER2_WT_RPG) {
        return GetPrimaryProjectile();
    } return 0u;
}


// match: 0x016CD0E0
// Sniper2_InventoryWeapon_RangedWeapon::PlayEffectAsMuzzleFlash
void Sniper2_InventoryWeapon_RangedWeapon::PlayEffectAsMuzzleFlash(unsigned int uEffectHash) {
    if (m_pxClientEffectsHandler != NULL) {
        m_pxClientEffectsHandler->DoMuzzleFlash(uEffectHash); }
}


// match: 0x016CD150
// Sniper2_InventoryWeapon_RangedWeapon::NeedsRenderingWithEntity
bool Sniper2_InventoryWeapon_RangedWeapon::NeedsRenderingWithEntity() const {
    return (m_pxCasingEmitter != NULL && m_pxCasingEmitter->NeedsRender()) || (m_pxAmmoClipEmitter != NULL && m_pxAmmoClipEmitter->NeedsRender());
}

// match: 0x016CD250
// Sniper2_InventoryWeapon_RangedWeapon::RenderWithEntity
void Sniper2_InventoryWeapon_RangedWeapon::RenderWithEntity() {
    RenderEmitters();
}
// match: 0x016CD2A0
// Sniper2_InventoryWeapon_RangedWeapon::CalculateFiringData
void Sniper2_InventoryWeapon_RangedWeapon::CalculateFiringData(unsigned int uMuzMP, float fMaxRange, Asura_Vector_3 &xFirePosition, Asura_Vector_3 &xFireDirection, Asura_Matrix_3x3 &xMuzzleOri, float &fRange, unsigned int *puTargetGuid)
{
    if (puTargetGuid != NULL) {

        *puTargetGuid = 999u;
    }

    Sniper2_ClientEntity_PhysicalObject *pxClient = GetParentSystem().GetParentClient();

    if (uMuzMP == 0u) {

        xFirePosition = *Asura_Camera::GetPosition();
        xMuzzleOri = *Asura_Camera::GetOrientation(); }

    else if (pxClient != NULL) {

        if (!pxClient->GetMarkerLocationFromHash(uMuzMP, &xFirePosition, &xMuzzleOri, true, 0xFFFFFFFFu, false)) {

            xFirePosition = pxClient->GetCurrentPosition();
            xMuzzleOri = pxClient->GetCurrentOrientation();
        }
    }

    if (pxClient != NULL) {

        Sniper2_ClientEntity_Turret *pxTurret = Sniper2_ClientEntity_Turret::FindEntity(pxClient->GetGuid());
        if (pxTurret && pxTurret->IsOccupied()) {

            pxClient = Sniper2_ClientEntity_PhysicalObject::FindEntity(pxTurret->GetOccupierGuid(), true);
            Sniper2_ClientEntity_Actor *pxActor = static_cast<Sniper2_ClientEntity_Actor *>(pxClient);
            if (pxActor && pxActor->IsPlayer()) {

                Asura_Vector_3 xLookDirection;
                pxActor->GetLookDirection(xLookDirection);
                if (!pxTurret->IsDirectionInFieldOfFire(xLookDirection)) {



                    xFireDirection = xMuzzleOri.GetColumn2();
                    fRange = fMaxRange;
                    return;
                }
            }
        }
    }

    if (pxClient && pxClient->IsPlayer()) {

        ASURA_ASSERT(pxClient->IsLocalPlayer(), "non local player trying to use local camera for weapon");
        Asura_Matrix_3x3 xFireOrientation;
        fRange = CalculateFiringDataForCamera(fMaxRange, xFirePosition, xFireOrientation);
        xFireDirection = Asura_Vector_3(xFireOrientation.e13, xFireOrientation.e23, xFireOrientation.e33);

    }
    else {







        Asura_Vector_3 xWeaponAimDir = xMuzzleOri.GetColumn2();
        xWeaponAimDir.Normalise();

        const Sniper2_ServerEntity_Actor *pxServerActor = Sniper2_ServerEntity_Actor::FindEntity(GetParentSystem().GetOwnerGuid());



        if (pxServerActor != NULL) {

            const bool bIsAISniperUsingRifle = pxServerActor->IsAISniper() && !GetWeaponSlot();

            Asura_Vector_3 xActorAimDir(pxServerActor->GetAimDirection());



            if (bIsAISniperUsingRifle && pxServerActor->GetProjectBrain()) {

                pxServerActor->GetProjectBrain()->GetAISniperShotAimDir(xFirePosition, xActorAimDir);
            }

            xActorAimDir.Normalise();


            if (bIsAISniperUsingRifle) {



                Asura_Vector_3 xActorAimDirZeroY(xActorAimDir.x, 0.0f, xActorAimDir.z);
                Asura_Vector_3 xWeaponAimDirZeroY(xWeaponAimDir.x, 0.0f, xWeaponAimDir.z);

                xActorAimDirZeroY.Normalise();
                xWeaponAimDirZeroY.Normalise();

                const float fDot = xActorAimDirZeroY * xWeaponAimDirZeroY;


                if (fDot > 0.984807014f) {


                    xWeaponAimDir = xActorAimDir;
                }

            }
            else {
                const float fDot = xActorAimDir * xWeaponAimDir;

                if (fDot > 0.996194005f) {


                    xWeaponAimDir = xActorAimDir;
                }
            }
        }

        xFireDirection = xWeaponAimDir;
        fRange = fMaxRange;
    }
}




// match: 0x016CD980
// Sniper2_InventoryWeapon_RangedWeapon::CalculateFiringTarget
float Sniper2_InventoryWeapon_RangedWeapon::CalculateFiringTarget(const float fMaxRange, const Asura_Vector_3 &xFirePosition, const Asura_Matrix_3x3 &xFireOrientation, Asura_Vector_3 &xTargetPosition) const
{
    xTargetPosition = xFirePosition;




    Asura_LOS_InputData xInputLOS(xFirePosition, xFireOrientation.GetColumn2(), GetParentSystem().GetOwnerGuid(), fMaxRange);
    const Asura_LOS_OutputData *pxLOSOutputData = Asura_LOS::TestAgainstEverything(&xInputLOS);
    const float fRange = pxLOSOutputData->m_fDistanceToIntersection;

    xTargetPosition += xFireOrientation.GetColumn2() * fRange;

    return fRange;
}


// match: 0x016CDAB0
// Sniper2_InventoryWeapon_RangedWeapon::CalculateFiringDataForCamera
float Sniper2_InventoryWeapon_RangedWeapon::CalculateFiringDataForCamera(const float fMaxRange, Asura_Vector_3 &xFirePosition, Asura_Matrix_3x3 &xFireOrientation) const
{
    GetShotStartPosition(xFirePosition, NULL, false);
    Asura_Vector_3 xGunFirePosition;
    GetShotStartPosition(xGunFirePosition, NULL, true);

    Sniper2_ClientEntity_Actor *pxClient = GetParentSystem().GetParentClientActor();
    if (pxClient == NULL) {

        Sniper2_ClientEntity_Turret *pxTurret = Sniper2_ClientEntity_Turret::FindEntity(GetParentSystem().GetOwnerGuid());
        if (pxTurret && pxTurret->IsOccupied()) {

            pxClient = Sniper2_ClientEntity_Actor::FindEntity(pxTurret->GetOccupierGuid());
        }
    }
    if (pxClient == NULL) {

        return fMaxRange;
    }

    float fRange;
    Asura_Vector_3 xTargetPosition;
    Asura_Vector_3 xCameraPosition(*Asura_Camera::GetPosition());
    Asura_Matrix_3x3 xCameraOrientation(*Asura_Camera::GetOrientation());
    fRange = CalculateFiringTarget(fMaxRange, xCameraPosition, xCameraOrientation, xTargetPosition);

    Asura_Vector_3 xFireDirectionFromGun = xTargetPosition - xGunFirePosition;
    xFireDirectionFromGun.Normalise();
    if (xFireDirectionFromGun * xCameraOrientation.GetColumn2() < dvs_fSniper2_AimBehindThreshold) {

        fRange = CalculateFiringTarget(fMaxRange, xGunFirePosition, xCameraOrientation, xTargetPosition);
    }

    Asura_Vector_3 xFireDirection = xTargetPosition - xFirePosition;
    fRange = xFireDirection.Normalise();
    Asura_Maths::OrientationFromDirection(xFireOrientation, xFireDirection);


    if (!pxClient->GetInputHandler() || !pxClient->GetInputHandler()->IsScoped()) {
        unsigned int uHitGuid;


        Asura_Vector_3 xLookDir = Asura_Camera::GetOrientation()->GetColumn2();

        if (Sniper2_ClientEntity_Actor::TestRayAgainstTargetingSpheres(*Asura_Camera::GetPosition(), xLookDir, m_fMaxAutoTargetRange, pxClient->GetGuid(), &uHitGuid, NULL, NULL)) {

            Sniper2_ClientEntity_Actor *pxTarget = Sniper2_ClientEntity_Actor::FindEntity(uHitGuid);
            if (pxTarget != NULL) {

                bool bHeadShot = false;
                if (pxTarget->GetAnimation()) {

                    const Asura_Animation_ModelSpaceTransforms &xTransforms = pxTarget->GetAnimation()->GetCachedModelSpaceTransforms();
                    Asura_AMatrix4x4 xBoneTransform;
                    xTransforms.GetBaseTransform().Apply(xTransforms.GetBoneTransform(10u), xBoneTransform);
                    const Asura_Bounding_Box *pxBB = pxTarget->GetAnimation()->GetBoneBB(10u);
                    if (pxBB != NULL) {

                        Asura_Vector_3 xHeadPos = pxBB->CalculateCentre();
                        Asura_Matrix_3x3 xBoneOri;
                        xBoneTransform.ToMatrix(xBoneOri);
                        xHeadPos = xHeadPos * xBoneOri + xBoneTransform.GetTranslation();
                        if (Asura_Maths::RayIntersectsSphere(*Asura_Camera::GetPosition(), xLookDir, xHeadPos, dvs_fSniper2_HeadAimCheckRadius, NULL, false)) {

                            bHeadShot = true;
                        }
                    }
                }
                if (!bHeadShot) {

                    Asura_Vector_3 xChestPos;
                    pxTarget->GetChestPosition(xChestPos, false);
                    Asura_Vector_3 xDirectionToTarget = xChestPos - xFirePosition;
                    float fTargetRange = xDirectionToTarget.Normalise();
                    if (xDirectionToTarget * xLookDir > m_fMinAutoTargetDP) {

                        Asura_Maths::OrientationFromDirection(xFireOrientation, xDirectionToTarget);
                        return fTargetRange;
                    }
                }
            }
        }
    }
    return fRange;
}
// match: 0x016CE260
// Sniper2_InventoryWeapon_RangedWeapon::CalculateAimPoint
void Sniper2_InventoryWeapon_RangedWeapon::CalculateAimPoint(Asura_Vector_3 &xAimPoint, const Asura_Vector_3 &xTargetVelocity) const {
    Sniper2_ClientEntity_PhysicalObject *pxOwner = GetParentSystem().GetParentClient();
    if (pxOwner == NULL) {

        return;
    }
    Asura_Vector_3 xStartPos(0.0f, 0.0f, 0.0f);
    GetShotStartPosition(xStartPos, NULL, false);
    float fRange = (xAimPoint - xStartPos).Magnitude();
    float fTime = 1.0f;
    if (m_fMuzzleVelocity > 0.0f) {

        fTime = fRange / m_fMuzzleVelocity;
    }


    xAimPoint += xTargetVelocity * fTime;

    Asura_Vector_3 xDirection = xAimPoint - xStartPos;
    fRange = xDirection.Normalise();

    float fDistance = 0.0f;
    Asura_Vector_3 xCurrentPos = xStartPos;
    float fMuzzleVelocity = m_fMuzzleVelocity;
    while (fRange > fDistance) {

        float fNextLOSRange = dvs_fShotLOSStep;
        fNextLOSRange = Asura_Maths::Min<float>(fNextLOSRange, fRange - fDistance);
        fDistance += FindBulletImpact(xCurrentPos, xDirection, fNextLOSRange, &fMuzzleVelocity, NULL, false);
    }

    xAimPoint += xAimPoint - xCurrentPos;
}
// match: 0x016CE560
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Sniper2_InventoryWeapon_RangedWeapon::FireShot
void Sniper2_InventoryWeapon_RangedWeapon::FireShot(const Asura_Vector_3 &xShotDirection) {
    if (GetParentSystem().IsPlayer()) {

        Sniper2_Rewards_System::HandleEvent(0x1D110663, GetWeaponType());
    }
    if (GetWeaponType() == SNIPER2_WT_RPG) {

        SendCreateProjectileMessage(xShotDirection);
        return;
    }
    Sniper2_BulletPathNode axPoints[20];
    unsigned int uPoints = 0u;
    float fStrengthLeft = GetPenetrationStrength();

    float fScore = 0.0f;

    Asura_Mem::Set(&g_xOverallScoreBreakdownForLastShot, 0, sizeof(g_xOverallScoreBreakdownForLastShot));


    Asura_Vector_3 xOrigin;
    unsigned int uBulletStartMarker = GetBulletStartMarker();
    GetShotStartPosition(xOrigin, NULL, false);
    m_pxClientEffectsHandler->GetMuzzleLocation(&axPoints[0].m_xPos, NULL);
    axPoints[0].m_eType = Sniper2_BulletPathNode::START;
    uPoints = 1u;
    Asura_Vector_3 xCurrentPos(xOrigin);
    Asura_Vector_3 xCurrentPath(xShotDirection);
    float fDistance = 0.0f;
    Asura_LOS_OutputData xLastImpact;
    xLastImpact.Reset(GetMaxRange());
    float fVelocity = m_fMuzzleVelocity;
    bool bScoped = false;

    if (GetParentSystem().IsPlayer()) {



        if (GetParentSystem().GetParentClientActor() && GetParentSystem().GetParentClientActor()->GetInputHandler() && GetParentSystem().GetParentClientActor()->GetInputHandler()->IsScoped()) {

            bScoped = true;
        }


        Sniper2_ClientEntity_PhysicalObject::SetPredictiveLOS(xOrigin, m_fMuzzleVelocity, !GetWeaponSlot() && bScoped);
    }

    unsigned int uOwnerGuid = GetParentSystem().GetOwnerGuid();
    const Sniper2_ClientEntity_PhysicalObject *pxParentClient = GetParentSystem().GetParentClient();
    if (pxParentClient->GetClassification() == 0x8018) {

        const Sniper2_ClientEntity_Turret *pxTurret = static_cast<const Sniper2_ClientEntity_Turret *>(pxParentClient);
        uOwnerGuid = pxTurret->GetOccupierGuid();
        Sniper2_ClientEntity_PhysicalObject::SetLOSIgnoreGuid(uOwnerGuid);
    }


    Sniper2_AmmoType *pxAmmo = GetAmmoTypePtr();

    ASURA_ASSERT(pxAmmo, "weapon has no ammo type - won't work properly");

    unsigned int uDamageType = 0u;
    unsigned int uCollisionTypeHash = 0u;
    unsigned int uRicochetCollisionTypeHash = 0u;
    unsigned int uExitCollisionTypeHash = 0u;
    float fDamageModifier = 1.0f;
    float fImpulseStrength = 0.0f;
    if (pxAmmo != NULL) {

        uDamageType = pxAmmo->GetImpactDamageTypeHash();
        uCollisionTypeHash = pxAmmo->GetCollisionTypeHash();
        uRicochetCollisionTypeHash = pxAmmo->GetRicochetCollisionTypeHash();
        uExitCollisionTypeHash = pxAmmo->GetExitCollisionTypeHash();
        fDamageModifier = pxAmmo->GetDamageModifier();
        fImpulseStrength = pxAmmo->GetImpulseStrength();
    }
    if (bScoped) {

        uDamageType = 0x9C83BF41;
    }

    float fScoreDifficultyMultiplier = GetScoreMultiplierForDifficulty();

    const Asura_Blueprint *pxAIDiff = Sniper2_Settings::GetDifficultyBPAI();

    float fAIToPlayerScale = Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxAIDiff, 0x71E27A9F, 1.0f);
    float fPlayerToAIScale = Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxAIDiff, 0x65B3B5D0, 1.0f);


    bool bIsExplosive = false;


    Asura_Blueprint *pxDamageBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x9643CB29, uDamageType);

    if (pxDamageBlueprint != NULL) {

        bIsExplosive = pxDamageBlueprint->GetParameterAsBool(0xE2AF55FB, false);
    }


    bool bPenetrate = GetParentSystem().IsPlayer();

    bool bCanRicochet = GetParentSystem().IsPlayer() && !GetWeaponSlot();
    bool bHasRicocheted = false;
    bool bHasHitEnt = false;
    bool bIncrementStreak = false;


    bool bBallistics = GetParentSystem().IsPlayer();

    bool bHit = false;

    unsigned int uShotTicket = 0u;

    if (GetParentSystem().IsPlayer()) {

        uShotTicket = Sniper2_MessageBuffer::TakeShotTicket();
    }

    g_xOverallScoreBreakdownForLastShot.uShotTicket = uShotTicket;





    unsigned int uBestBulletCamBlueprint = 0u;
    float fBestMinDistanceForBulletCam = LargeFloat;

    unsigned int uKills = 0u;
    unsigned int uActorKills = 0u;
    unsigned int uFirstActorKill = 999u;
    unsigned int uKillsAfterFirstBCFatalHit = 0u;
    unsigned int uHostileKills = 0u;



    bool bSyncBulletCam = dvs_bAlwaysSynchroniseMultiplayerBulletCam && Sniper2_Settings::IsMultiPlayer();

    do {

        float fNextLOSRange = LargeFloat;
        if (bBallistics) {

            fNextLOSRange = dvs_fShotLOSStep;
        }
        fNextLOSRange = Asura_Maths::Min<float>(fNextLOSRange, GetMaxRange() - fDistance);

        fDistance += FindBulletImpact(xCurrentPos, xCurrentPath, fNextLOSRange, bBallistics ? &fVelocity : NULL, &xLastImpact, true);
        axPoints[uPoints].m_xPos = xCurrentPos;

        if (xLastImpact.m_uHitEntity || xLastImpact.m_bHitEnvironment) {

            if (bIsExplosive) {



















                Sniper2_EntityDamage_RequestRadial xRadialDamage(xCurrentPos, uDamageType, GetItemBlueprintHash(), GetParentSystem().GetOwnerGuid(), 0u, Asura_Timers::GetServerAbsoluteTime(), m_fRadialDamageAtNearRange, m_fRadialImpulseAtNearRange, GetParentSystem().GetOwnerGuid(), m_fRadialNearRange, m_fRadialFarRange, true, 0u, GetParentSystem().GetOwnerGuid(), false, uShotTicket);

                unsigned int uHitGuid = 999u;

                if (xLastImpact.m_uHitEntity != 0u) {

                    uHitGuid = xLastImpact.m_uHitEntity;
                }

                Sniper2_Message_EntityDamage_RequestRadial::Send(xRadialDamage, GetParentSystem().GetOwnerGuid(), 0.0f, 0u);











                Sniper2_EntityDamage_ApplyToEnvironment xDamage(uDamageType, GetItemBlueprintHash(), 100.0f, uOwnerGuid, Asura_Timers::GetServerAbsoluteTime(), xCurrentPos, xCurrentPath, xLastImpact.m_xNormal, xLastImpact.m_uMaterialResponseHashID, xLastImpact.m_usPolyFlags, uCollisionTypeHash, 999u, 0u);

                float fImpactTime = fDistance / m_fMuzzleVelocity;

                Sniper2_Message_EntityDamage_ApplyToEnvironment::Send(xDamage, uOwnerGuid, 0u, fImpactTime, uPoints);

                fStrengthLeft = 0.0f;
            }
            else {

                bHit = true;
                bool bRicochet = false;

                float fImpactTime = 0.0f;

                if (GetParentSystem().IsPlayer() && m_fMuzzleVelocity != 0.0f && !dvs_bInstantHit) {

                    fImpactTime = fDistance / m_fMuzzleVelocity;
                }

                Asura_Vector_3 xExitPoint(xCurrentPos);
                Asura_Vector_3 xExitNormal = -xLastImpact.m_xNormal;
                Asura_Vector_3 xExitPath(xCurrentPath);
                bool bHasExitPoint = false;
                float fImpactStrength = 0.0f;
                float fMaterialStrength = 20.0f;
                float fMaterialStrengthPerMetre = 100.0f;
                float fRicochetDamp = 1.0f;
                float fRicochetMinAngle = 0.5f;
                float fRicochetMaxAngle = 1.0f;
                float fDeflectionStrength = 0.3f;






                GetSurfaceParametersForBulletImpact_FromMaterial(xLastImpact.m_uMaterialResponseHashID, &fMaterialStrength, &fMaterialStrengthPerMetre, &fRicochetDamp, &fRicochetMinAngle, &fRicochetMaxAngle, &fDeflectionStrength);

                Sniper2_ClientEntity_PhysicalObject *pxVictim = NULL;
                Sniper2_ClientEntity_Container *pxVictimCont = NULL;
                const Sniper2_DetailedLOS_Result *pxDetailedLOS_Result = NULL;
                if (xLastImpact.m_uHitEntity != 0u) {

                    axPoints[uPoints].m_eType = Sniper2_BulletPathNode::HITENT;

                    axPoints[uPoints].m_uHitBoneID = xLastImpact.m_iHitBoneID != -1 ? xLastImpact.m_iHitBoneID : 78;
                    axPoints[uPoints].m_uEntity = xLastImpact.m_uHitEntity;

                    pxVictim = Sniper2_ClientEntity_PhysicalObject::FindEntity(xLastImpact.m_uHitEntity, true);
                    if (pxVictim != NULL) {

                        pxDetailedLOS_Result = pxVictim->GetLastDetailedLOS_Result();

                        if (pxDetailedLOS_Result && pxDetailedLOS_Result->m_uFrameStamp != Asura_Timers::GetFrameNumber()) {


                            pxDetailedLOS_Result = NULL;
                        }
                    }
                    pxVictimCont = Sniper2_ClientEntity_Container::FindEntity(xLastImpact.m_uHitEntity);
                }
                if (xLastImpact.m_bHitEnvironment) {

                    axPoints[uPoints].m_eType = Sniper2_BulletPathNode::HITENV;
                    axPoints[uPoints].m_uEnvMaterialHash = xLastImpact.m_uMaterialResponseHashID;
                }

                Asura_LOS_OutputData xExitImpact;
                xExitImpact.Reset(dvs_fShotLOSStep);

                if (bPenetrate) {

                    float fDot = xLastImpact.m_xNormal * xCurrentPath;
                    if (pxDetailedLOS_Result != NULL) {

                        if (xLastImpact.m_iHitAttachmentID != -1) {


                            if (m_fMaxHeadshotRange >= 0.0f && fDistance > m_fMaxHeadshotRange) {

                                bRicochet = true;
                            }
                        }
                        if (!bRicochet) {

                            if (pxDetailedLOS_Result->m_bBoneHit) {


                                const Sniper2_DetailedLOS_BoneSurfaceIntersection *pxImpact = pxDetailedLOS_Result->GetFirstBoneImpact();

                                if (pxImpact != NULL) {








                                    GetSurfaceParametersForBulletImpact_FromSurface(pxImpact->m_uSurface, &fMaterialStrength, &fMaterialStrengthPerMetre, &fRicochetDamp, &fRicochetMinAngle, &fRicochetMaxAngle, &fDeflectionStrength);
                                }
                            }
                            float fThickness = (pxDetailedLOS_Result->m_xFinalExitPoint - xCurrentPos).Magnitude();
                            fImpactStrength = fMaterialStrengthPerMetre * fThickness + fMaterialStrength;
                            if (fStrengthLeft > fImpactStrength) {

                                xExitPoint = pxDetailedLOS_Result->m_xFinalExitPoint + xCurrentPath * 0.01f;
                                bHasExitPoint = true;

                            }
                            else {
                                fImpactStrength = GetPenetrationStrength();
                            }
                        }

                    }
                    else {

                        if (bCanRicochet) {


                            float fAngle = Asura_Maths::ArcCosine(-fDot);

                            if (dvs_bRubberBullets || (fDot < 0.0f && fAngle > fRicochetMaxAngle)) {

                                bRicochet = true; }

                            else if (fDot < 0.0f && fAngle > fRicochetMinAngle) {


                                float fChance = (fAngle - fRicochetMinAngle) / (fRicochetMaxAngle - fRicochetMinAngle);
                                if (Asura_Random::GetFloat() < fChance) {

                                    bRicochet = true;
                                }
                            }
                        }
                        if (!bRicochet) {


                            if (xLastImpact.m_usPolyFlags & 1) {


                                xExitPoint += xCurrentPath * 0.01f;
                                fImpactStrength = fMaterialStrength;
                                bHasExitPoint = true;
                                xExitImpact = xLastImpact;
                                xExitImpact.m_xNormal *= -1.0f; }

                            else if (fMaterialStrength / 2.0f > fStrengthLeft) {

                                fImpactStrength = GetPenetrationStrength();

                            }
                            else {

                                float fMaxThickness = dvs_fShotLOSStep;
                                if (fMaterialStrength > 0.0f) {


                                    fMaxThickness = Asura_Maths::Min<float>(fMaxThickness, (fStrengthLeft - fMaterialStrength / 2.0f) / (fMaterialStrengthPerMetre / 2.0f));
                                }
                                Asura_LOS_InputData xLOSSettings(xCurrentPos + xCurrentPath * 0.01f, xCurrentPath, GetParentSystem().GetOwnerGuid(), fMaxThickness);

                                xLOSSettings.m_bIncludeBackfacing = true;

                                xExitImpact = *Asura_LOS::TestAgainstEverything(&xLOSSettings);

                                bool bHitSame = xLastImpact.m_uHitEntity == xExitImpact.m_uHitEntity;


                                if (!xExitImpact.m_bHitEnvironment && !xExitImpact.m_uHitEntity) {

                                    fImpactStrength = GetPenetrationStrength();

                                }

                                else if (bHitSame && ((xExitImpact.m_usPolyFlags & 1) || xExitImpact.m_xNormal * xCurrentPath > 0.0f)) {

                                    float fExitStrength = 20.0f;
                                    float fExitStrengthPerMetre = 100.0f;
                                    GetSurfaceParametersForBulletImpact_FromMaterial(xExitImpact.m_uMaterialResponseHashID, &fExitStrength, &fExitStrengthPerMetre, NULL, NULL, NULL, NULL);

                                    fImpactStrength = (fMaterialStrength + fExitStrength) / 2.0f + (fMaterialStrengthPerMetre + fExitStrengthPerMetre) * xExitImpact.m_fDistanceToIntersection / 2.0f;
                                    if (fStrengthLeft > fImpactStrength) {

                                        xExitPoint += xCurrentPath * (xExitImpact.m_fDistanceToIntersection + 0.01f);
                                        bHasExitPoint = true;
                                    }

                                }
                                else {
                                    fImpactStrength = xExitImpact.m_fDistanceToIntersection * fMaterialStrengthPerMetre + fMaterialStrength;
                                    if (fStrengthLeft > fImpactStrength) {

                                        xExitPoint += xCurrentPath * (xExitImpact.m_fDistanceToIntersection - 0.01f);
                                    }
                                }
                            }
                        }
                    }
                    if (bRicochet) {

                        bHasRicocheted = true;
                        axPoints[uPoints].m_eType = Sniper2_BulletPathNode::RICOCHET;
                        Asura_Vector_3 xRicochet(xLastImpact.m_xNormal);
                        xRicochet *= -fDot * 2.0f;
                        xRicochet += xCurrentPath;
                        xRicochet.Normalise();
                        if (!dvs_bRubberBullets) {


                            fImpactStrength = -fDot * fRicochetDamp;
                        }
                        xExitPath = xRicochet;
                        xExitPoint -= xCurrentPath * 0.01f;
                    }
                    bCanRicochet = false;
                }

                const Sniper2_ClientEntity_Actor *pxActorVictim = Sniper2_ClientEntity_Actor::FindEntity(xLastImpact.m_uHitEntity);
                bool bMakeSilent = false;

                if (xLastImpact.m_uHitEntity != 0u) {

                    bHasHitEnt = true;
                    float fDamageAmount = GetDamage() * fDamageModifier;
                    bool bFleshHit = true;

                    if (bRicochet || (pxDetailedLOS_Result && !pxDetailedLOS_Result->m_bBoneHit)) {

                        if (pxActorVictim != NULL) {

                            fDamageAmount = 0.0f;
                        }
                        bFleshHit = false;
                    }


                    if (pxVictim && pxVictim->IsPlayer() && GetParentSystem().IsAIActor()) {

                        fDamageAmount *= fAIToPlayerScale;
                    }


                    if (pxVictim && pxVictim->IsAIActor() && GetParentSystem().IsPlayer()) {

                        fDamageAmount *= fPlayerToAIScale;
                    }
                    if (GetPenetrationStrength() != 0.0f) {

                        fDamageAmount *= fStrengthLeft / GetPenetrationStrength();
                    }
                    for (unsigned int u = 0u; u < uPoints; u++) {


                        if (axPoints[u].m_eType == Sniper2_BulletPathNode::HITENT && axPoints[u].m_uEntity == xLastImpact.m_uHitEntity) {


                            fDamageAmount = 0.0f;
                            break;
                        }
                    }

                    float fScoreForKill = 0.0f;

                    VictimScoreBreakdown &xVictimScoreBreakdown = g_xOverallScoreBreakdownForLastShot.axVictimBreakdowns[Asura_Maths::Min<unsigned int>(g_xOverallScoreBreakdownForLastShot.uNumVictims, OverallScoreBreakdown::uMaxVictims - 1)];




                    unsigned int uVictimBulletCamBlueprintOverride = 0u;

                    axPoints[uPoints].m_xNormal = xLastImpact.m_xNormal;

                    bool bHeadShot = false;
                    bool bGutShot = false;
                    bool bGrenadeShot = false;
                    bool bGrenadeKill = false;
                    bool bFatalChestShot = false;

                    if (pxActorVictim != NULL) {





                        if (!GetWeaponSlot() && bScoped && GetParentSystem().IsPlayer() && pxDetailedLOS_Result && pxDetailedLOS_Result->m_iFirstAttachID != -1) {

                            Sniper2_Inventory_System *pxInventorySystem = pxActorVictim->GetInventorySystem();
                            if (pxInventorySystem != NULL) {

                                Sniper2_Inventory_Item *pxItem = pxInventorySystem->GetItemByCriticalAttachID(pxDetailedLOS_Result->m_iFirstAttachID);
                                if (pxItem != NULL) {

                                    bGrenadeShot = true;

                                    if (!pxActorVictim->IsDead() && !pxActorVictim->IsIncapacitated()) {

                                        bGrenadeKill = true;

                                        bIncrementStreak = true;

                                        fScoreForKill = s_fGrenadeShotScore;

                                        xVictimScoreBreakdown.fBaseScore = fScoreForKill;
                                    }


                                    Sniper2_Rewards_System::HandleEvent(0x8E1F9148, Asura_Maths::FloatToInt_Chop(fDistance * 100.0f));
                                    Sniper2_Rewards_System::HandleEvent(0x664C29C9, 7);
                                    unsigned int uInventoryHash = pxItem->GetCriticalInventoryItem();

                                    const Sniper2_GenericProjectileData *pxGPD = Sniper2_GenericProjectileData::GetDataByHash(uInventoryHash, 0x2D6282F8, uInventoryHash);
                                    fDamageAmount = 0.0f;
                                    fImpactStrength = GetPenetrationStrength();
                                    bHasExitPoint = false;

                                    Asura_Vector_3 xExplosionPoint(xCurrentPos);

                                    if (xLastImpact.m_iHitAttachmentID != pxDetailedLOS_Result->m_iFirstAttachID && uPoints > 0u) {





                                        Asura_Vector_3 xStartPoint = uPoints == 1u ? xOrigin : axPoints[uPoints - 1].m_xPos;
                                        xExplosionPoint = axPoints[uPoints].m_xPos - xStartPoint;
                                        xExplosionPoint.Normalise();

                                        xExplosionPoint = xStartPoint + xExplosionPoint * pxDetailedLOS_Result->m_fFirstAttachDist;


                                        axPoints[uPoints].m_xPos = xExplosionPoint;
                                    }



















                                    Sniper2_EntityDamage_RequestRadial xRadialDamage(xExplosionPoint, pxGPD->GetRadialDamageType(), uInventoryHash, GetParentSystem().GetOwnerGuid(), 0u, Asura_Timers::GetServerAbsoluteTime(), pxGPD->GetRadialDamageAtNearRange(), pxGPD->GetRadialImpulseAtNearRange(), 0u, pxGPD->GetRadialNearRange(), pxGPD->GetRadialFarRange(), true, 0u, GetParentSystem().GetOwnerGuid(), false, uShotTicket);

                                    Sniper2_Message_EntityDamage_RequestRadial::Send(xRadialDamage, GetParentSystem().GetOwnerGuid(), fImpactTime, uPoints);













                                    Sniper2_EntityDamage_ApplyToEnvironment xDamage(pxGPD->GetRadialDamageType(), uInventoryHash, 100.0f, uOwnerGuid, Asura_Timers::GetServerAbsoluteTime(), xExplosionPoint, xCurrentPath, xLastImpact.m_xNormal, xLastImpact.m_uMaterialResponseHashID, xLastImpact.m_usPolyFlags, pxGPD->GetExplosionFX(), 999u, pxGPD->GetCameraShakeHash());

                                    Sniper2_Message_EntityDamage_ApplyToEnvironment::Send(xDamage, uOwnerGuid, 0u, fImpactTime, uPoints);

                                    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_INVENTORY_REMOVE_ITEM, sizeof(Sniper2_Message_InventoryItem), 0, NULL);
                                    if (pxMessage != NULL) {

                                        Sniper2_Message_InventoryItem *pxData = static_cast<Sniper2_Message_InventoryItem *>(pxMessage->GetData());
                                        if (pxData != NULL) {

                                            pxData->SetGroupHash(pxItem->GetParentGroup().GetHash());
                                            pxData->SetItemHash(pxItem->GetItemBlueprintHash());
                                        }

                                        pxMessage->SetToGuid(pxActorVictim->GetGuid());
                                        pxMessage->SetFromGuid(GetParentSystem().GetOwnerGuid());
                                        pxMessage->UseGuaranteedDelivery();

                                        Sniper2_MessageBuffer::Send(pxMessage, fImpactTime, uPoints);
                                    }

                                    const Asura_Blueprint *pxBlueprint = pxItem->GetBlueprint();
                                    if (pxBlueprint != NULL) {



                                        uVictimBulletCamBlueprintOverride = pxBlueprint->GetParameterAsHash(0x3C3875A6, 0u);
                                    }
                                }
                            }
                        }


                        if (GetParentSystem().IsPlayer() && pxDetailedLOS_Result && !bRicochet) {

                            bool bFatalShot = false;
                            const unsigned int uWeaponType = GetWeaponSlot();

                            if (m_fMaxHeadshotRange >= fDistance || m_fMaxHeadshotRange < 0.0f) {



                                bHeadShot = pxDetailedLOS_Result->m_pbBonesHit[10] || pxDetailedLOS_Result->m_pbBonesHit[9];
                            }

                            float fDistanceToIntersect;
                            Asura_Vector_3 xShotDir = pxDetailedLOS_Result->m_xFinalExitPoint - xCurrentPos;
                            xShotDir.Normalise();


                            const bool bWeaponIsSniperRifleOrPistol = uWeaponType == 0u || uWeaponType == 1u;


                            if (!bHeadShot && bWeaponIsSniperRifleOrPistol) {



                                if (pxDetailedLOS_Result->m_pbBonesHit[3] || pxDetailedLOS_Result->m_pbBonesHit[4]) {

                                    Asura_Vector_3 xChestFatalHitZone;
                                    if (pxActorVictim->GetMarkerLocationFromHash(0x888689A5, &xChestFatalHitZone, NULL, true, 0xFFFFFFFFu, false)) {




                                        bFatalChestShot = Asura_Maths::RayIntersectsSphere(xCurrentPos, xShotDir, xChestFatalHitZone, m_fChestKillzoneRadius, &fDistanceToIntersect, false);
                                    }
                                }



                                if (pxDetailedLOS_Result->m_pbBonesHit[2] || pxDetailedLOS_Result->m_pbBonesHit[1]) {

                                    if (!bFatalChestShot) {

                                        Asura_Vector_3 xGutIncapacitateZone;
                                        if (pxActorVictim->GetMarkerLocationFromHash(0x888689A4, &xGutIncapacitateZone, NULL, true, 0xFFFFFFFFu, false)) {




                                            bGutShot = Asura_Maths::RayIntersectsSphere(xCurrentPos, xShotDir, xGutIncapacitateZone, m_fGutIncapacitateRadius, &fDistanceToIntersect, false);
                                        }
                                    }
                                }
                            }


                            if (bHeadShot || bFatalChestShot || bGutShot) {

                                fDamageAmount = Sniper2_Compression::GetMaxDamage();
                                bFatalShot = true;

                                if (bHeadShot && bScoped) {

                                    Sniper2_Rewards_System::HandleEvent(0xBD8CB8DA, Asura_Maths::FloatToInt_Chop(fDistance * 100.0f));
                                }
                            }

                            if (!bFatalShot) {

                                fDamageAmount *= GetDamageResistanceForLocations(pxDetailedLOS_Result, uDamageType);
                            }
                        }
                    }

                    bool bTankDriverHit = false;




                    if (pxVictim && !GetWeaponSlot() && GetParentSystem().IsPlayer() && xLastImpact.m_iHitAttachmentID != -1) {

                        const Asura_Animation *pxAnim = pxVictim->GetAnimation();
                        if (pxAnim != NULL) {

                            const Asura_AnimationAttachment *pxAttach = pxAnim->GetAttachmentByID(xLastImpact.m_iHitAttachmentID);
                            if (pxAttach != NULL) {

                                int iMarkerIndex = pxAttach->GetMarkerPointIndex();
                                const Asura_Hierarchy_Skin *pxSkin = pxAnim->GetSkin(0u);
                                if (pxSkin != NULL) {

                                    unsigned int uMarkerHash = pxSkin->GetMarkerPointHashID(iMarkerIndex);
                                    if (pxVictim->IsAttachWeakSpot(uMarkerHash)) {

                                        fImpactStrength = GetPenetrationStrength();
                                        fDamageAmount = Sniper2_Compression::GetMaxDamage();
                                        uDamageType = 0x3B20F7B1;
                                        if (bScoped) {

                                            uDamageType = 0x6B9A27BA;
                                        }
                                        if (pxVictim->GetClassification() == 0x8017) {

                                            Sniper2_Rewards_System::HandleEvent(0x1ABE3CFE, 0);
                                        }
                                    }
                                }
                            }
                        }


                        bTankDriverHit = xLastImpact.m_iHitAttachmentID == 0x5841BB6B;
                        if (bTankDriverHit) {



                            const Sniper2_ClientVehicle_Tank *pxTank = Sniper2_ClientVehicle_Tank::FindEntity(xLastImpact.m_uHitEntity);
                            if (!pxTank || pxTank->GetIsDriverKilled()) {

                                bTankDriverHit = false;

                            }
                            else {
                                const Asura_Blueprint *pxBlueprint = pxVictim->GetBlueprint();
                                if (pxBlueprint != NULL) {



                                    uVictimBulletCamBlueprintOverride = pxBlueprint->GetParameterAsHash(0x5400FEE, 0u);
                                    fImpactStrength = GetPenetrationStrength();
                                    bHasExitPoint = false;

                                }
                                else {
                                    bTankDriverHit = false;
                                }
                            }
                        }
                    }

                    bool bBulletCamDeath = false;

                    bool bKill = false;


                    float fFinalDamageAmount = Sniper2_EntityDamage_RequestVictim::GetDamageResistanceForEntity(xLastImpact.m_uHitEntity, uDamageType) * fDamageAmount;







                    if (pxVictim && pxParentClient && !pxVictim->IsDead() && (bTankDriverHit || fFinalDamageAmount >= pxVictim->GetHealth()) && pxVictim->IsDestructible() && pxVictim->GetAllegianceBPHashID() != pxParentClient->GetAllegianceBPHashID() && (!pxActorVictim || !pxActorVictim->IsIncapacitated())) {

                        bKill = true;
                        uKills++;
                        if (uBestBulletCamBlueprint != 0u) {

                            uKillsAfterFirstBCFatalHit++;
                        }
                        if (pxVictim->IsHostileToPlayer(true)) {

                            uHostileKills++;
                        }


                        if (GetWeaponSlot() == 1u && IsSilenced()) {

                            bMakeSilent = true;
                        }

                        const Asura_Blueprint *pxVictimBP = pxVictim->GetBlueprint();

                        if (pxVictimBP != NULL) {


                            const unsigned int uScoreParam = bTankDriverHit ? 0x2788F062 : 0x6833E92;
                            fScoreForKill = pxVictimBP->GetParameterAsFloat(uScoreParam, 0.0f);

                            xVictimScoreBreakdown.fBaseScore = fScoreForKill;
                        }


                        if (pxActorVictim != NULL) {

                            if (pxActorVictim->IsIncapacitated()) {

                                fScoreForKill = 0.0f;

                                xVictimScoreBreakdown.fBaseScore = fScoreForKill;


                            }
                            else {
                                bIncrementStreak = true;
                            }
                            if (uActorKills == 0u) {

                                uFirstActorKill = xLastImpact.m_uHitEntity;
                            }
                            uActorKills++;
                            axPoints[uPoints].m_bActorKill = true;


                            if (GetParentSystem().IsPlayer() && bScoped) {

                                if (pxActorVictim->GetMovementSpeed() >= SNIPER2_MOVESPEED_MEDIUM) {

                                    Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_SNIPEKILLS_MOVING, 1u);
                                }

                                Asura_Hashed_List_It<Sniper2_Tag> xListItr(&Sniper2_Tag::GetList(), true);
                                for (; !xListItr.Done(); xListItr.Next()) {

                                    const Sniper2_Tag *pxTag = xListItr.GetCurrent();
                                    xListItr.Next();

                                    if (pxTag->GetGuid() == xLastImpact.m_uHitEntity) {

                                        if (pxTag->GetTaggedByBuddy()) {

                                            Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_SNIPEKILLS_COOPTAGGED, 1u);

                                        }
                                        else {
                                            Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_SNIPEKILLS_SOLOTAGGED, 1u);
                                        }
                                        break;
                                    }
                                }

                                if (bHasRicocheted && bHeadShot) {

                                    Sniper2_Rewards_System::HandleEvent(0x9D869B15, 0);
                                }


                                if (GetParentSystem().GetParentClientActor() && GetParentSystem().GetParentClientActor()->GetSoundMasked()) {

                                    Sniper2_Rewards_System::HandleEvent(0xA9A20669, 0);
                                }
                            }
                        }
                    }

                    if (pxParentClient->IsLocalPlayer()) {

                        Sniper2_HUD_ShotScoreTracker::Reset();
                    }

                    if (bHeadShot) {

                        Sniper2_HUD_ShotScoreTracker::TrackShotLocationShot(Sniper2_HUD_ShotScoreTracker::SL_HEAD); }

                    else if (bGrenadeKill) {

                        Sniper2_HUD_ShotScoreTracker::TrackShotLocationShot(Sniper2_HUD_ShotScoreTracker::SL_GRENADE); }

                    else if (bFatalChestShot) {

                        Sniper2_HUD_ShotScoreTracker::TrackShotLocationShot(Sniper2_HUD_ShotScoreTracker::SL_VITAL_ORGAN);
                    }


                    if (pxVictim != NULL) {


                        float fMovingTargetMultiplier = 1.0f + (xShotDirection ^ pxVictim->GetSmoothedVelocity()).Magnitude() * s_fMovingTargetScore;
                        fScoreForKill *= fMovingTargetMultiplier;

                        xVictimScoreBreakdown.fMovingTargetMultiplier = fMovingTargetMultiplier;


                        if (pxParentClient->IsLocalPlayer()) {

                            Sniper2_HUD_ShotScoreTracker::TrackMovingTargetShot(pxVictim->GetSmoothedVelocity().Magnitude());
                        }
                    }
                    {


                        float fRangeMultiplier = GetScoreMultiplierForRange(fDistance);
                        fScoreForKill *= fRangeMultiplier;

                        xVictimScoreBreakdown.fRangeMultiplier = fRangeMultiplier;


                        if (pxParentClient->IsLocalPlayer()) {

                            const float fFakeDistance = GetFakeRange(fDistance);
                            Sniper2_HUD_ShotScoreTracker::TrackDistanceShot(fFakeDistance);
                        }
                    }


                    if (pxActorVictim != NULL) {

                        if (pxDetailedLOS_Result != NULL) {

                            float fHitLocationMultiplier = GetScoreMultiplierForLocations(pxDetailedLOS_Result);
                            fScoreForKill *= fHitLocationMultiplier;

                            xVictimScoreBreakdown.fHitLocationMultiplier = fHitLocationMultiplier;
                        }
                    }


                    if (fScoreForKill > 0.0f) {

                        fScore += fScoreForKill;

                        xVictimScoreBreakdown.fFinalScore = fScoreForKill;
                        g_xOverallScoreBreakdownForLastShot.uNumVictims++;
                    }



                    unsigned int uVictimBulletCamBlueprintHash = 0u;
                    if (pxVictim != NULL) {

                        uVictimBulletCamBlueprintHash = pxVictim->GetBulletCamBlueprintHash(); }

                    else if (pxVictimCont != NULL) {

                        const Asura_Container_Blueprint *pxBPCont = NULL;



                        const Asura_ClientContainerInstance *pxHitMesh = pxVictimCont->FindFromUniqueID(xLastImpact.m_iHitAttachmentID);
                        if (pxHitMesh != NULL) {


                            const Asura_ClientContainerInstance_Collection *pxHitParent = pxHitMesh->GetParentCollection();
                            if (pxHitParent != NULL) {

                                pxBPCont = pxHitParent->FindBlueprint(0x4B4DE38D, false);
                            }
                        }


                        if (pxBPCont == NULL) {

                            pxBPCont = pxVictimCont->FindBlueprint(0x4B4DE38D, false);
                        }


                        if (pxBPCont != NULL) {

                            uVictimBulletCamBlueprintHash = pxBPCont->GetBlueprintHash();
                        }
                    }


                    const Asura_Blueprint *pxBCBP = Asura_Blueprint_System::GetBlueprintByHashID(0x4B4DE38D, uVictimBulletCamBlueprintHash);
                    float fVictimMinDistanceForBulletCam = LargeFloat;
                    if (pxBCBP != NULL) {


                        fVictimMinDistanceForBulletCam = pxBCBP->GetParameterAsFloat(0x6512250D, LargeFloat);
                    }

                    float fMinDistanceForBulletCam = Asura_Maths::Min<float>(fBestMinDistanceForBulletCam, fVictimMinDistanceForBulletCam);






                    if (s_bEnableBulletCam && !bGutShot && !GetWeaponSlot() && GetParentSystem().IsPlayer() && bScoped && fDistance > fMinDistanceForBulletCam) {


                        axPoints[uPoints].m_pxDetailedEntityHit = new Sniper2_BulletPathNode_DetailedEntityHit;
                        axPoints[uPoints].m_pxDetailedEntityHit->m_xPredictedEntityPos = axPoints[uPoints].m_xPos;
                        if (pxVictim != NULL) {


                            axPoints[uPoints].m_pxDetailedEntityHit->m_xPredictedEntityPos = pxVictim->GetCurrentPosition(); }

                        else if (pxVictimCont != NULL) {


                            axPoints[uPoints].m_pxDetailedEntityHit->m_xPredictedEntityPos = pxVictimCont->GetCurrentPosition();
                        }

                        axPoints[uPoints].m_pxDetailedEntityHit->m_iImpactAttachID = xLastImpact.m_iHitAttachmentID;
                        if (pxDetailedLOS_Result != NULL) {


                            axPoints[uPoints].m_pxDetailedEntityHit->m_uImpactSurface = pxDetailedLOS_Result->m_uImpactSurface;

                            axPoints[uPoints].m_pxDetailedEntityHit->m_uExitSurface = pxDetailedLOS_Result->m_uExitSurface;
                            axPoints[uPoints].m_pxDetailedEntityHit->CopyBoneIntersections(pxDetailedLOS_Result);

                            axPoints[uPoints].m_pxDetailedEntityHit->m_iExitAttachID = pxDetailedLOS_Result->m_iExitAttachID;
                        }

                        axPoints[uPoints].m_pxDetailedEntityHit->m_uImpactCollisionType = bRicochet ? uRicochetCollisionTypeHash : uCollisionTypeHash;
                        axPoints[uPoints].m_pxDetailedEntityHit->m_uExitCollisionType = uExitCollisionTypeHash;


                        if (Sniper2_Settings::IsMultiPlayer()) {


                            if (pxBCBP && pxBCBP->GetParameterAsBool(0xB93A8DA4, false)) {

                                bSyncBulletCam = true;
                            }
                        }


                        if ((bKill || bGrenadeKill || bTankDriverHit) && pxVictim && pxVictim->GetDoBulletCam()) {

                            axPoints[uPoints].m_bBCFatalHit = true;

                            if (bGrenadeKill) {



                                for (unsigned int u = 0u; u < uPoints; u++) {


                                    if (axPoints[u].m_bBCFatalHit && axPoints[u].m_uEntity == axPoints[uPoints].m_uEntity) {

                                        axPoints[u].m_bBCFatalHit = false;
                                    }
                                }

                                if (uKillsAfterFirstBCFatalHit == 0u) {



                                    uBestBulletCamBlueprint = 0u;
                                }
                            }



                            const Asura_Vector_3 &xPredictedPos = Sniper2_ClientEntity_PhysicalObject::GetLastPredictiveLOSHitEntityPos();
                            if (xPredictedPos.ApproximatelyEquals(pxVictim->GetCurrentPosition(), 0.000001f)) {


                                if (uBestBulletCamBlueprint == 0u) {

                                    if (uVictimBulletCamBlueprintOverride == 0u) {

                                        uBestBulletCamBlueprint = pxVictim->GetBulletCamBlueprintHash();

                                    }
                                    else {
                                        uBestBulletCamBlueprint = uVictimBulletCamBlueprintOverride;
                                    }
                                    fBestMinDistanceForBulletCam = fMinDistanceForBulletCam;
                                }
                                axPoints[uPoints].m_pxDetailedEntityHit->m_xPredictedEntityPos = xPredictedPos;
                                bBulletCamDeath = true;

                            }
                            else {
                                const Asura_Physics_Object *pxPhysObj = pxVictim->GetPhysicsObject();
                                if (pxPhysObj == NULL) {



                                    const Sniper2_ServerEntity_PhysicalObject *pxServer = Sniper2_ServerEntity_PhysicalObject::FindEntity(xLastImpact.m_uHitEntity);
                                    if (pxServer != NULL) {

                                        pxPhysObj = pxServer->GetPhysicsObject();
                                    }
                                }
                                if (pxPhysObj != NULL) {

                                    const Asura_Collision_Object *pxCollObj = pxPhysObj->GetCollisionObject();
                                    if (pxCollObj != NULL) {




                                        if (Asura_Physics_System::CanPlaceObjectAt(xPredictedPos, pxVictim->GetCurrentOrientation(), *pxCollObj, pxPhysObj->GetFlagsOfPolysToIgnore(), pxPhysObj->GetHandle(), 0xFFFF, true, true)) {


                                            if (uBestBulletCamBlueprint == 0u) {

                                                if (uVictimBulletCamBlueprintOverride == 0u) {

                                                    uBestBulletCamBlueprint = pxVictim->GetBulletCamBlueprintHash();

                                                }
                                                else {
                                                    uBestBulletCamBlueprint = uVictimBulletCamBlueprintOverride;
                                                }
                                                fBestMinDistanceForBulletCam = fMinDistanceForBulletCam;
                                            }

                                            axPoints[uPoints].m_pxDetailedEntityHit->m_xPredictedEntityPos = xPredictedPos;
                                            bBulletCamDeath = true;
                                        }
                                    }
                                }
                            }


                            if (Sniper2_Settings::IsMultiPlayer()) {


                                if (Sniper2_Settings::IsAsymmetricalCoop()) {

                                    if (pxVictim->HasBeenTagged()) {


                                        const Sniper2_Tag *pxTag = Sniper2_Tag::FindEntity(pxVictim->GetGuid());
                                        if (pxTag && pxTag->GetTaggedByBuddy() && pxTag->GetUseTagBulletCam()) {

                                            bSyncBulletCam = true;
                                        }
                                    }
                                }
                            }
                        }
                        if (pxVictimCont != NULL) {

                            bool bHitBefore = false;
                            for (unsigned int u = 0u; u < uPoints; u++) {


                                if (axPoints[u].m_bBCFatalHit && axPoints[u].m_uEntity == axPoints[uPoints].m_uEntity) {

                                    bHitBefore = true;
                                    break;
                                }
                            }
                            if (!bHitBefore) {

                                if (uVictimBulletCamBlueprintHash != 0u) {



                                    const Asura_ClientContainerInstance *pxHitMesh = pxVictimCont->FindFromUniqueID(xLastImpact.m_iHitAttachmentID);
                                    if (pxHitMesh != NULL) {


                                        const Asura_ClientContainerInstance_Collection *pxHitParent = pxHitMesh->GetParentCollection();
                                        if (pxHitParent != NULL) {


                                            const Asura_ClientContainerInstance_Health *pxHealth = pxHitParent->FindHealth(true);
                                            if (pxHealth && fFinalDamageAmount >= pxHealth->GetHealth()) {

                                                if (uBestBulletCamBlueprint == 0u) {

                                                    uBestBulletCamBlueprint = uVictimBulletCamBlueprintHash;
                                                    fBestMinDistanceForBulletCam = fMinDistanceForBulletCam;
                                                }
                                                axPoints[uPoints].m_bBCFatalHit = true;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }

                    unsigned int uImpactSurfaceHash = 0u;


                    const Asura_MaterialResponse *pxMaterial = Asura_MaterialResponse_System::GetMaterialByHashID(xLastImpact.m_uMaterialResponseHashID, true);

                    if (pxMaterial != NULL) {

                        uImpactSurfaceHash = pxMaterial->GetSurfaceTypeHash();
                    }

                    if (uImpactSurfaceHash == 0u) {



                        if (xLastImpact.m_iHitAttachmentID == -1 && pxActorVictim) {

                            uImpactSurfaceHash = 0x2E39A2;

                        }
                        else {
                            uImpactSurfaceHash = 0x62FAB07;
                        }
                    }




                    if (!bRicochet && pxDetailedLOS_Result && pxDetailedLOS_Result->m_bBoneHit && xLastImpact.m_iHitAttachmentID != -1) {



                        const Sniper2_DetailedLOS_BoneSurfaceIntersection *pxImpact = pxDetailedLOS_Result->GetFirstBoneImpact();

                        if (pxImpact != NULL) {













                            Sniper2_EntityDamage_ApplyExit_ToEntity xNewExitEffect(uDamageType, GetItemBlueprintHash(), xLastImpact.m_uHitEntity, GetImpactSurface(pxImpact->m_uSurface, bHeadShot, axPoints[uPoints].m_bActorKill), uOwnerGuid, Asura_Timers::GetServerAbsoluteTime(), pxImpact->m_xPosition, xCurrentPath, pxImpact->m_xNormal, uCollisionTypeHash, 999u, uShotTicket);


                            Sniper2_Message_EntityDamage_ApplyExit_ToEntity::Send(xNewExitEffect, uOwnerGuid, xLastImpact.m_uHitEntity, fImpactTime, uPoints);
                        }
                    }

























                    Sniper2_EntityDamage_RequestVictim xDamage(uDamageType, GetItemBlueprintHash(), fDamageAmount, uOwnerGuid, uBulletStartMarker, Asura_Timers::GetServerAbsoluteTime(), xLastImpact.m_uHitEntity, xCurrentPos, xCurrentPath, xLastImpact.m_xNormal, GetImpactSurface(uImpactSurfaceHash, bHeadShot, axPoints[uPoints].m_bActorKill), bRicochet ? uRicochetCollisionTypeHash : uCollisionTypeHash, bMakeSilent, fImpulseStrength, xLastImpact.m_iHitBoneID, 999u, xLastImpact.m_iHitAttachmentID, false, -1, bBulletCamDeath, bScoped, bHeadShot, bGutShot, uShotTicket);

                    Sniper2_Message_EntityDamage_RequestVictim::Send(xDamage, uOwnerGuid, uOwnerGuid, fImpactTime, true, uPoints);
                    if (bHasExitPoint) {

                        unsigned int uExitSurface = uImpactSurfaceHash;
                        Asura_Vector_3 xExitFXPoint(xExitPoint);


                        if (!bRicochet && pxDetailedLOS_Result && pxDetailedLOS_Result->m_bBoneHit) {


                            const Sniper2_DetailedLOS_BoneSurfaceIntersection *pxExit = pxDetailedLOS_Result->GetLastBoneExit();

                            if (pxExit != NULL) {

                                xExitFXPoint = pxExit->m_xPosition;
                                xExitNormal = pxExit->m_xNormal;
                                uExitSurface = pxExit->m_uSurface;
                            }
                        }













                        Sniper2_EntityDamage_ApplyExit_ToEntity xNewExitEffect(uDamageType, GetItemBlueprintHash(), xLastImpact.m_uHitEntity, GetImpactSurface(uExitSurface, bHeadShot, axPoints[uPoints].m_bActorKill), uOwnerGuid, Asura_Timers::GetServerAbsoluteTime(), xExitFXPoint, xExitPath, xExitNormal, uExitCollisionTypeHash, 999u, uShotTicket);



                        Sniper2_Message_EntityDamage_ApplyExit_ToEntity::Send(xNewExitEffect, uOwnerGuid, xLastImpact.m_uHitEntity, fImpactTime, uPoints);

                        if (uPoints < 19u) {

                            uPoints++;
                            axPoints[uPoints].m_xPos = xExitPoint;
                            axPoints[uPoints].m_eType = Sniper2_BulletPathNode::EXITENT;
                            axPoints[uPoints].m_uEntity = xLastImpact.m_uHitEntity;
                            if (pxDetailedLOS_Result != NULL) {

                                axPoints[uPoints].m_xPos = pxDetailedLOS_Result->m_xFinalExitPoint;


                                const Sniper2_DetailedLOS_BoneSurfaceIntersection *pxExit = pxDetailedLOS_Result->GetLastBoneExit();

                                if (pxExit != NULL) {



                                    axPoints[uPoints].m_uHitBoneID = pxExit->m_iBoneID != -1 ? pxExit->m_iBoneID : 78;
                                    axPoints[uPoints].m_xNormal = pxExit->m_xNormal;

                                }
                                else {
                                    axPoints[uPoints].m_uHitBoneID = 78;
                                }

                            }
                            else {
                                axPoints[uPoints].m_uHitBoneID = 78;
                            }
                        }
                    }
                }

                if (!bMakeSilent) {

                    unsigned int uSoundType = 3u;
                    if (!GetWeaponSlot()) {

                        uSoundType = 0x10003;
                    }







                    Axon_Project_System::RegisterSound(uOwnerGuid, &xCurrentPos, uSoundType, dbg_fRicochetSoundRange);
                }

                if (xLastImpact.m_bHitEnvironment) {











                    Sniper2_EntityDamage_ApplyToEnvironment xDamage(uDamageType, GetItemBlueprintHash(), 100.0f, uOwnerGuid, Asura_Timers::GetServerAbsoluteTime(), xCurrentPos, xCurrentPath, xLastImpact.m_xNormal, xLastImpact.m_uMaterialResponseHashID, xLastImpact.m_usPolyFlags, bRicochet ? uRicochetCollisionTypeHash : uCollisionTypeHash, 999u, 0u);

                    Sniper2_Message_EntityDamage_ApplyToEnvironment::Send(xDamage, uOwnerGuid, 0u, fImpactTime, uPoints);

                    axPoints[uPoints].m_xNormal = xLastImpact.m_xNormal;

                    if (bHasExitPoint) {











                        Sniper2_EntityDamage_ApplyToEnvironment xExitDamage(uDamageType, GetItemBlueprintHash(), 100.0f, uOwnerGuid, Asura_Timers::GetServerAbsoluteTime(), xExitPoint, -xCurrentPath, xExitImpact.m_xNormal, xExitImpact.m_uMaterialResponseHashID, xExitImpact.m_usPolyFlags, uExitCollisionTypeHash, 999u, 0u);

                        Sniper2_Message_EntityDamage_ApplyToEnvironment::Send(xExitDamage, uOwnerGuid, 0u, fImpactTime, uPoints);

                        if (uPoints < 19u) {

                            uPoints++;
                            axPoints[uPoints].m_xPos = xExitPoint;
                            axPoints[uPoints].m_eType = Sniper2_BulletPathNode::EXITENV;
                            axPoints[uPoints].m_uEnvMaterialHash = xExitImpact.m_uMaterialResponseHashID;
                            axPoints[uPoints].m_xNormal = xExitImpact.m_xNormal;
                        }
                    }

                }


                fDistance += (xExitPoint - xCurrentPos).Magnitude();
                xCurrentPos = xExitPoint;
                xCurrentPath = xExitPath;

                if (fImpactStrength > 0.0f) {


                    if (fDeflectionStrength != 0.0f) {

                        Asura_Vector_3 xDeflection;
                        xDeflection.RandomDirection();
                        if (bRicochet) {

                            if (xDeflection * xLastImpact.m_xNormal < 0.0f) {


                                xDeflection *= -1.0f;
                            }

                        }
                        else {
                            if (xDeflection * xCurrentPath < 0.0f) {


                                xDeflection *= -1.0f;
                            }
                        }
                        if (xDeflection.y < 0.0f) {


                            xDeflection.y *= dvs_fDeflectionUpDamp;
                        }
                        xCurrentPath = xCurrentPath * fStrengthLeft + xDeflection * fImpactStrength * fDeflectionStrength;
                    }
                    xCurrentPath.Normalise();


                    fVelocity = Asura_Maths::Max<float>(dvs_fMinBulletVel, fVelocity / fStrengthLeft * (fStrengthLeft - fImpactStrength));


                    fStrengthLeft -= fImpactStrength;
                }
            }
        }

        uPoints++;




    } while (uPoints < 20u && (bPenetrate || !bHit) && fStrengthLeft > 0.0f && fDistance < GetMaxRange());

    Sniper2_ClientEntity_PhysicalObject::UnsetPredictiveLOS();
    Sniper2_ClientEntity_PhysicalObject::UnsetLOSIgnoreGuid();


    if (s_iShowFinalBulletPath != 0) {




        Asura_DebugLineRender_LineSet *pxLineSet = Asura_DebugLineRender::CreateTimedLineSet(2048u, s_fPathLineLifeTime, 0.5f);

        for (unsigned int u = 0u; u < uPoints; u++) {







            unsigned int uARGB = 0xFF000000 + (Asura_Random::GetIntU(0u, 255u) << 16) + (Asura_Random::GetIntU(0u, 255u) << 8) + Asura_Random::GetIntU(0u, 255u);

            if (u > 0u) {

                pxLineSet->AddLine(axPoints[u].m_xPos, axPoints[u - 1].m_xPos, uARGB);
            }
            pxLineSet->AddSphere(axPoints[u].m_xPos, 0.1f, uARGB, 8u, 4u);
        }
        Asura_Matrix_3x3 xStartOri;
        Asura_Vector_3 xStartPos;
        const Sniper2_ClientEntity_PhysicalObject *pxClientActor = GetParentSystem().GetParentClient();

        pxClientActor->GetMarkerLocationFromHash(0x1A7D2, &xStartPos, &xStartOri, true, 0xFFFFFFFFu, false);

        pxLineSet->AddAxis(xStartPos, xStartOri, 1.0f, 1.0f);
    }


    if (GetParentSystem().IsPlayer()) {

        if (bScoped) {

            Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_SNIPESHOTSFIRED, 1u);

            Sniper2_Rewards_System::HandleEvent(0xB4D1595D, uActorKills);
        }
        if (!bHasHitEnt) {

            Sniper2_Rewards_System::HandleEvent(0xF2FAF815, 0);
        }
    }

    float fMultiKillMultiplier = GetScoreMultiplierForMultiKill(uKills);
    float fReportedScore;
    {



        g_xOverallScoreBreakdownForLastShot.fTotalScoreFromVictims = fScore;


        fScore *= m_fScoreMultiplier;
        float fKillStreakMultiplier = GetScoreMultiplierForKillStreak(GetParentSystem().GetStreak());
        fReportedScore = fScore * fKillStreakMultiplier * fScoreDifficultyMultiplier;


        g_xOverallScoreBreakdownForLastShot.fDifficultyMultiplier = fScoreDifficultyMultiplier;
        g_xOverallScoreBreakdownForLastShot.fWeaponMultiplier = m_fScoreMultiplier;
        g_xOverallScoreBreakdownForLastShot.fKillStreakMultiplier = fKillStreakMultiplier;
        g_xOverallScoreBreakdownForLastShot.fMultiKillMultiplier = fMultiKillMultiplier;
        g_xOverallScoreBreakdownForLastShot.fFinalScore = fReportedScore * fMultiKillMultiplier;
    }



    if (Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_KILL_TALLY) {


        if (Sniper2_Multiplayer_Game::GetRemainingHostileAI() <= static_cast<int>(uHostileKills)) {

            bSyncBulletCam = true;
        }
    }


    float fBaseAdjustedBulletCamScore = fScore * fMultiKillMultiplier;
    float fFinalBulletCamScore = AdjustBulletCamScore(fBaseAdjustedBulletCamScore);
    float fBulletCamEmptyLungMultiplier = 1.0f;


    if (GetParentSystem().GetParentClientActor() && GetParentSystem().GetParentClientActor()->GetHeartRateHandler() && GetParentSystem().GetParentClientActor()->GetHeartRateHandler()->GetIsEmptyLung()) {

        fBulletCamEmptyLungMultiplier = s_fEmptyLungMultiplier;
        fFinalBulletCamScore *= fBulletCamEmptyLungMultiplier;
    }

    if (uBestBulletCamBlueprint != 0u) {


        const Asura_Blueprint *pxBCBP = Asura_Blueprint_System::GetBlueprintByHashID(0x4B4DE38D, uBestBulletCamBlueprint);
        Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();

        if (pxPlayer && pxBCBP) {


            g_xOverallScoreBreakdownForLastShot.fBaseAdjustedBulletCamScore = fBaseAdjustedBulletCamScore;
            g_xOverallScoreBreakdownForLastShot.fBulletCamEmptyLungMultiplier = fBulletCamEmptyLungMultiplier;
            g_xOverallScoreBreakdownForLastShot.fFinalBulletCamScore = fFinalBulletCamScore;
            g_xOverallScoreBreakdownForLastShot.fPreviousScoreThreshold = pxPlayer->GetBulletCamThreshold();

            g_xOverallScoreBreakdownForLastShot.fBulletCamRecentSequenceMultiplier = pxPlayer->GetCurrentBulletCamScoreMultiplier();


            const bool bIgnoreThreshold = pxBCBP->GetParameterAsBool(0x73D1506B, false);

            if (pxPlayer->CanActivateBulletCam(fFinalBulletCamScore, bIgnoreThreshold)) {

                if (uKillsAfterFirstBCFatalHit > 0u) {



                    const Sniper2_ClientEntity_Actor *pxFirstVictim = Sniper2_ClientEntity_Actor::FindEntity(uFirstActorKill);
                    if (pxFirstVictim != NULL) {


                        unsigned int uOverrideBlueprint = pxFirstVictim->GetMultikillBulletCamBlueprint(uKillsAfterFirstBCFatalHit + 1);
                        if (uOverrideBlueprint != 0u) {

                            uBestBulletCamBlueprint = uOverrideBlueprint;
                        }
                    }
                }

                if (Sniper2_Bullet_Camera::IsPathValid(axPoints, uPoints)) {

                    if (pxParentClient->IsLocalPlayer()) {

                        const Sniper2_ClientEntity_Actor *pxClientActor = GetParentSystem().GetParentClientActor();
                        if (pxClientActor != NULL) {



                            pxPlayer->SetBulletCamera(pxClientActor->GetActorCamera(), axPoints, uPoints, uOwnerGuid, uShotTicket, uBestBulletCamBlueprint, fFinalBulletCamScore, bSyncBulletCam);
                        }

                        Sniper2_HUD_ShotScoreTracker::TrackMultiKillShot(uKills);
                        if (pxPlayer->IsBulletCamActive()) {

                            Sniper2_HUD_ShotScoreTracker::QualifyShot(fReportedScore);
                        }
                    }
                }
            }


            g_xOverallScoreBreakdownForLastShot.fNewScoreThreshold = pxPlayer->GetBulletCamThreshold();
        }
    }


    if (GetParentSystem().IsPlayer()) {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_KILLSCORE, sizeof(Sniper2_Message_KillScore), 0, NULL);
        if (pxMessage != NULL) {

            Sniper2_Message_KillScore *pxData = static_cast<Sniper2_Message_KillScore *>(pxMessage->GetData());
            pxData->m_uShotTicket = uShotTicket;
            pxData->m_bIsScoped = bScoped;
            pxData->m_fScore = fReportedScore;
            pxData->m_uKills = uKills;
            pxMessage->UseGuaranteedDelivery();
            pxMessage->SetToGuid(uOwnerGuid);

            Asura_Network::Send(pxMessage, true, true);
        }
    }

    if (bIncrementStreak) {

        GetParentSystem().IncrementStreak();
    }
    if (!bHasHitEnt) {

        GetParentSystem().ResetStreak();
    }

    if (m_fHRBoostPerShot >= 0.0f) {

        Sniper2_ClientEntity_PhysicalObject *pxClient = GetParentSystem().GetParentClient();
        Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();

        if (pxClient != NULL) {

            Sniper2_ClientEntity_Turret *pxTurret = Sniper2_ClientEntity_Turret::FindEntity(pxClient->GetGuid());
            if (pxTurret && pxTurret->IsOccupied()) {

                pxActor = Sniper2_ClientEntity_Actor::FindEntity(pxTurret->GetOccupierGuid());
            }
        }

        if (pxActor && pxActor->GetHeartRateHandler()) {

            pxActor->GetHeartRateHandler()->BoostHeartRate(m_fHRBoostPerShot);
        }
    }

    if (pxAmmo != NULL) {

        Sniper2_BulletTrail_Data xTrailData;
        xTrailData.m_uPoints = uPoints;
        xTrailData.m_xDirection = xShotDirection;
        xTrailData.m_uPFXHash = pxAmmo->GetTrailPFXHash();
        xTrailData.m_uRicochetPFXHash = pxAmmo->GetTrailRicochetPFXHash();

        if (xTrailData.m_uPFXHash != 0u) {

            xTrailData.m_uRicochet = Sniper2_BulletTrail_Manager::ConvertNodesToPositions(axPoints, uPoints, xTrailData.m_axPos);



            if (!uBestBulletCamBlueprint && !GetParentSystem().IsPlayer()) {



                Sniper2_BulletTrail_Manager::AddNewTrail(xShotDirection, xTrailData.m_axPos, uPoints, xTrailData.m_uRicochet, xTrailData.m_uPFXHash, xTrailData.m_uRicochetPFXHash);
            }


            if (!uBestBulletCamBlueprint || !bSyncBulletCam) {

                Sniper2_EntityDamage_Message_Trail::Send(xTrailData, uOwnerGuid, 0.0f);
            }
        }


        Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_PlayerInfo> xPlayerIt(Sniper2_ClientEntity_PlayerInfo::GetList(), true);
        for (; !xPlayerIt.Done(); xPlayerIt.Next()) {

            const Sniper2_ClientEntity_PlayerInfo *pxPlayerToTest = xPlayerIt.GetCurrent();


            if (pxPlayerToTest && GetParentSystem().GetOwnerGuid() != pxPlayerToTest->GetPuppetGuid()) {

                const Sniper2_ClientEntity_Actor *pxPlayerActorToTest = Sniper2_ClientEntity_Actor::FindEntity(pxPlayerToTest->GetPuppetGuid());

                if (pxPlayerActorToTest != NULL) {

                    CheckAndHandleWhizzBy(pxPlayerActorToTest, axPoints, uPoints);
                }
            }
        }


        Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_Actor> xAIActorIt(Sniper2_ClientEntity_Actor::GetList(), true);
        for (; !xAIActorIt.Done(); xAIActorIt.Next()) {

            const Sniper2_ClientEntity_Actor *pxAIActorToTest = xAIActorIt.GetCurrent();






            if (pxAIActorToTest && pxAIActorToTest->IsEntityActive() && pxAIActorToTest->IsAIActor() && pxAIActorToTest->GetGuid() != GetParentSystem().GetOwnerGuid() && !pxAIActorToTest->IsDead()) {

                CheckAndHandleWhizzBy(pxAIActorToTest, axPoints, uPoints);
            }
        }
    }
}
// match: 0x016D4CC0
// Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForRange
float Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForRange(float fRange) {
    float fMultiplier = s_afScoreRangeMultipliers[4];
    for (unsigned int u = 0; u + 1 < 5; u++) {

        if (s_afScoreRanges[u] > fRange) {

            float fLowerRange = 0.0f;
            if (u > 0) {

                fLowerRange = s_afScoreRanges[u - 1];
            }
            float fParametric = fRange - fLowerRange;
            fParametric /= s_afScoreRanges[u] - fLowerRange;

            float fLowerMultiplier = 1.0f;
            if (u > 0) {

                fLowerMultiplier = s_afScoreRangeMultipliers[u - 1];
            }
            fMultiplier = (s_afScoreRangeMultipliers[u] - fLowerMultiplier) * fParametric;
            fMultiplier += fLowerMultiplier;
            break;
        }
    }
    return fMultiplier;
}
// match: 0x016D4E20
// Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForLocations
float Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForLocations(const Sniper2_DetailedLOS_Result *pxDetailedLOS) {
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
}

// match: 0x016D4F80
// Sniper2_InventoryWeapon_RangedWeapon::GetDamageResistanceForLocations
float Sniper2_InventoryWeapon_RangedWeapon::GetDamageResistanceForLocations(const Sniper2_DetailedLOS_Result *pxDetailedLOS, unsigned int uDamageType) {
    const Asura_Blueprint *pxWeaponDiff = Sniper2_Settings::GetDifficultyBPWeapon();

    unsigned int uHeadDamageResistance = Sniper2_Blueprint_Helpers::GetParameterAsHash(pxWeaponDiff, 0x3596B2C8, 0u);
    unsigned int uChestDamageResistance = Sniper2_Blueprint_Helpers::GetParameterAsHash(pxWeaponDiff, 0xF19D69E9, 0u);
    unsigned int uGutDamageResistance = Sniper2_Blueprint_Helpers::GetParameterAsHash(pxWeaponDiff, 0x1D2FEA2E, 0u);
    unsigned int uArmDamageResistance = Sniper2_Blueprint_Helpers::GetParameterAsHash(pxWeaponDiff, 0xC8D6E744, 0u);
    unsigned int uLegDamageResistance = Sniper2_Blueprint_Helpers::GetParameterAsHash(pxWeaponDiff, 0xBFC56AF6, 0u);

    float fResistance = 0.0f;
    for (unsigned int u = 0; u < pxDetailedLOS->m_uNumBones; u++) {

        if (pxDetailedLOS->m_pbBonesHit[u]) {

            float fMultiplier = 1.0f;
            SNIPER2_BODY_PART eBodyPart = Sniper2_ClientEntity_Actor::GetBodyPartFromBoneID(u);
            if (eBodyPart <= SNIPER2_BODY_PART_LEFT_LOWERLEG) {

                fMultiplier = Sniper2_EntityDamage_RequestVictim::GetDamageResistanceFromBP(uLegDamageResistance, uDamageType);
            }
            else if (eBodyPart <= SNIPER2_BODY_PART_LEFT_LOWERARM) {

                fMultiplier = Sniper2_EntityDamage_RequestVictim::GetDamageResistanceFromBP(uArmDamageResistance, uDamageType);
            }
            else if (eBodyPart == SNIPER2_BODY_PART_HEAD) {

                fMultiplier = Sniper2_EntityDamage_RequestVictim::GetDamageResistanceFromBP(uHeadDamageResistance, uDamageType);
            }
            else if (eBodyPart == SNIPER2_BODY_PART_CHEST) {

                fMultiplier = Sniper2_EntityDamage_RequestVictim::GetDamageResistanceFromBP(uChestDamageResistance, uDamageType);
            }
            else {

                fMultiplier = Sniper2_EntityDamage_RequestVictim::GetDamageResistanceFromBP(uGutDamageResistance, uDamageType);
            }
            if (fMultiplier > fResistance) {

                fResistance = fMultiplier;
            }
        }
    }
    return fResistance;
}
// match: 0x016D5190
// Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForMultiKill
float Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForMultiKill(unsigned int uKills) {
    if (uKills >= 1u) {
        uKills = uKills - 1;
    }
    return 1.0f + uKills * Sniper2_InventoryWeapon_RangedWeapon::s_fMultiKillMultiplier;
}


// match: 0x016D5200
// Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForKillStreak
float Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForKillStreak(unsigned int uStreak) {
    uStreak = Asura_Maths::Min<unsigned int>(uStreak, Sniper2_InventoryWeapon_RangedWeapon::s_uMaximumKillStreakForScore); return 1.0f + uStreak * Sniper2_InventoryWeapon_RangedWeapon::s_fKillStreakMultiplier;
}


// match: 0x016D5290
// Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForDifficulty
float Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForDifficulty() {
    float fScoreDifficultyMultiplier = 1.0f;

    const Asura_Blueprint *pxAIDiff = Sniper2_Settings::GetDifficultyBPAI();
    fScoreDifficultyMultiplier *= Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxAIDiff, 0x97E32DD3, 1.0f);

    const Asura_Blueprint *pxWeaponDiff = Sniper2_Settings::GetDifficultyBPWeapon();
    fScoreDifficultyMultiplier *= Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxWeaponDiff, 0x97E32DD3, 1.0f);

    const Asura_Blueprint *pxTacticalDiff = Sniper2_Settings::GetDifficultyBPTactical();
    fScoreDifficultyMultiplier *= Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxTacticalDiff, 0x97E32DD3, 1.0f);

    return fScoreDifficultyMultiplier;
}
// match: 0x016D5370
// Sniper2_InventoryWeapon_RangedWeapon::AdjustBulletCamScore
float Sniper2_InventoryWeapon_RangedWeapon::AdjustBulletCamScore(float fBaseScore) {
    float fAdjustedScore;
    const Sniper2_Player *pxPlayer;
    fAdjustedScore = fBaseScore;
    pxPlayer = Sniper2_Game_Core::GetPlayer();
    if (pxPlayer != NULL) {
        fAdjustedScore = pxPlayer->GetCurrentBulletCamScoreMultiplier() * fAdjustedScore;
    }
    return fAdjustedScore;
}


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
}



// match: 0x016D5460
// Sniper2_InventoryWeapon_RangedWeapon::CheckAndHandleWhizzBy
void Sniper2_InventoryWeapon_RangedWeapon::CheckAndHandleWhizzBy(const Sniper2_ClientEntity_Actor *pxActorToCheck, const Sniper2_BulletPathNode *pxPoints, const unsigned int uPoints)
{
    if (pxActorToCheck != NULL) {

        Asura_Vector_3 xHeadPos;
        pxActorToCheck->GetEyesPosition(xHeadPos, true);
        float fNearest = LargeFloat;
        bool bWasHit = false;
        Asura_Vector_3 xNearPos(Asura_Maths::ZeroVector3);



        Asura_Vector_3 xMassagedNearPos(Asura_Maths::ZeroVector3);
        for (unsigned int u = 1u; u < uPoints; u++) {


            if (pxPoints[u].m_eType == Sniper2_BulletPathNode::HITENT && pxPoints[u].m_uEntity == pxActorToCheck->GetGuid()) {

                bWasHit = true;
                break;
            }

            float fProportion = Sniper2_Maths::GetClosestPointOnLine(pxPoints[u - 1].m_xPos, pxPoints[u].m_xPos, xHeadPos);

            Asura_Vector_3 xPointOnLine;
            Sniper2_Maths::GetPositionFromLineAndParameter(pxPoints[u - 1].m_xPos, pxPoints[u].m_xPos, fProportion, xPointOnLine);
            Asura_Vector_3 xMassagedPointOnLine(xPointOnLine);





            if (pxActorToCheck->IsAIActor()) {

                Asura_Vector_3 xPointOnLineAtEyeHeight(xPointOnLine.x, xHeadPos.y, xPointOnLine.z);
                const float fDistanceFromEyesSq = (xPointOnLineAtEyeHeight - xHeadPos).MagnitudeSquared();
                if (fDistanceFromEyesSq < dbg_fWhizzbyMagSqFromEyesForMassage) {

                    if (fProportion < 0.5f) {

                        Sniper2_Maths::GetPositionFromLineAndParameter(pxPoints[u - 1].m_xPos, pxPoints[u].m_xPos, fProportion + dbg_fLineSegmentProportionModifier, xMassagedPointOnLine);

                    }
                    else {
                        Sniper2_Maths::GetPositionFromLineAndParameter(pxPoints[u - 1].m_xPos, pxPoints[u].m_xPos, fProportion - dbg_fLineSegmentProportionModifier, xMassagedPointOnLine);
                    }
                }
                xMassagedPointOnLine.y = xHeadPos.y;
            }

            float fDistanceToLine = (xPointOnLine - xHeadPos).Magnitude();
            if (fDistanceToLine < fNearest) {

                fNearest = fDistanceToLine;
                xNearPos = xPointOnLine;
                xMassagedNearPos = xMassagedPointOnLine;
            }
        }

        const float fWhizzByRadius = pxActorToCheck->IsAIActor() ? m_fAIWhizzByRadius : m_fWhizzByRadius;
        if (!bWasHit && fNearest < fWhizzByRadius) {

            Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_NEAR_MISS_MESSAGE, sizeof(Sniper2_Message_Near_Miss_Message), 0, NULL);
            if (pxMessage != NULL) {

                Sniper2_Message_Near_Miss_Message *pxData = static_cast<Sniper2_Message_Near_Miss_Message *>(pxMessage->GetData());

                pxData->m_uSoundEventHash = m_pxClientEffectsHandler->GetClientData()->m_uBulletBySoundHash;
                pxData->m_fVolume = 1.0f;
                pxData->m_bUsePosition = true;
                pxData->m_xPosition = xMassagedNearPos;
                pxData->m_uShooter = GetParentSystem().GetOwnerGuid();

                pxMessage->SetFromGuid(pxData->m_uShooter);
                pxMessage->SetToGuid(pxActorToCheck->GetGuid());
                pxMessage->UseGuaranteedDelivery();


                Asura_Network::Send(pxMessage, true, true);
            }
        }
    }
}




// match: 0x016D5AC0
// Sniper2_InventoryWeapon_RangedWeapon::FindBulletImpact
float Sniper2_InventoryWeapon_RangedWeapon::FindBulletImpact(Asura_Vector_3 &xPos, Asura_Vector_3 &xDirection, float fMaxRange, float *pfVelocity, Asura_LOS_OutputData *pxLastImpact, bool bPerformLOS) const
{
    Asura_Vector_3 xLOSVector(xDirection);
    Asura_Vector_3 xInitVelocity(Asura_Maths::ZeroVector3);
    Asura_Vector_3 xTargetVelocity(Asura_Maths::ZeroVector3);
    if (pfVelocity != NULL) {



        float fTime = fMaxRange / *pfVelocity;
        xInitVelocity = xDirection * *pfVelocity;
        xTargetVelocity = xInitVelocity;

        Sniper2_AmmoType *pxAmmo = GetAmmoTypePtr();

        const Asura_Blueprint *pxWeaponDiff = Sniper2_Settings::GetDifficultyBPWeapon();


        bool bWind = Sniper2_Blueprint_Helpers::GetParameterAsBool(pxWeaponDiff, 0x8837EEB1, true);

        if (bWind) {

            Asura_Vector_3 xWindVelocity(Sniper2_ClientEntity_Affector_Wind::GetVelocity());

            float fWindSpeed = xWindVelocity.Normalise();


            float fDrift = 1.0f;
            if (pxAmmo != NULL) {

                fDrift = pxAmmo->GetWindDrift();
            }


            float fDriftDueToWind = fWindSpeed * fDrift;


            Asura_Matrix_3x3 xOri;
            Asura_Maths::OrientationFromDirection(xOri, xDirection);


            Asura_Vector_3 xRight(xOri.e11, xOri.e21, xOri.e31);



            float fWindDP = xRight * xWindVelocity;

            xTargetVelocity += xRight * fDriftDueToWind * fWindDP * fTime;
        }


        bool bGravity = Sniper2_Blueprint_Helpers::GetParameterAsBool(pxWeaponDiff, 0xA5344705, true);

        if (bGravity) {

            float fBulletGravity = 10.0f;
            if (pxAmmo != NULL) {

                fBulletGravity = pxAmmo->GetBulletGravity();
            }
            xTargetVelocity.y += fBulletGravity * fTime;
        }

        xLOSVector = (xInitVelocity + xTargetVelocity) * 0.5f;
        xLOSVector.Normalise();
    }

    float fDistance = fMaxRange;
    if (bPerformLOS) {

        Asura_LOS_InputData xLOSSettings(xPos, xLOSVector, GetParentSystem().GetOwnerGuid(), fMaxRange);

        const Asura_LOS_OutputData *pxImpact = Asura_LOS::TestAgainstEverything(&xLOSSettings);

        fDistance = pxImpact->m_fDistanceToIntersection;

        if (pxLastImpact != NULL) {

            *pxLastImpact = *pxImpact;
        }
    }
    else if (pxLastImpact != NULL) {

        pxLastImpact->Reset(fMaxRange);
    }

    if (pfVelocity != NULL) {


        float fProportion = fDistance / fMaxRange;

        xDirection = xTargetVelocity * fProportion + xInitVelocity * (1.0f - fProportion);

        *pfVelocity = xDirection.Normalise();
    }


    xPos += xLOSVector * fDistance;

    return fDistance;
}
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
}








// match: 0x016D61F0
// Sniper2_InventoryWeapon_RangedWeapon::GetMaxRange
float Sniper2_InventoryWeapon_RangedWeapon::GetMaxRange() const {
    if (!GetWeaponSlot()) {

        return dvs_fShotLOSStep * 20.0f;
    }
    return 500.0f;
}
// match: 0x016D6260
// Sniper2_InventoryWeapon_RangedWeapon::UpdatePlayerAimData
void Sniper2_InventoryWeapon_RangedWeapon::UpdatePlayerAimData() {
    Sniper2_ClientEntity_Actor *pxClientActor = GetParentSystem().GetParentClientActor();

    Sniper2_Actor_InputHandler *pxInputHandler = pxClientActor->GetInputHandler();

    if (pxInputHandler != NULL) {

        Asura_Vector_3 xReticleDir;
        Asura_Camera::GetForwardVector(xReticleDir, false);
        Asura_Vector_3 xReticleStart(*Asura_Camera::GetPosition());
        float fShotDistance = 0.0f;
        if (pxInputHandler->IsScoped()) {


            Asura_Vector_3 xCurrentPos(xReticleStart);
            Asura_Vector_3 xCurrentPath(xReticleDir);

            float fVelocity = m_fMuzzleVelocity;

            Asura_LOS_OutputData xLastImpact;
            xLastImpact.Reset(GetMaxRange());



            while (fShotDistance < GetMaxRange() && !xLastImpact.m_bHitEnvironment && xLastImpact.m_uHitEntity == 0u) {

                float fNextLOSRange = Asura_Maths::Min<float>(dvs_fShotLOSStep, GetMaxRange() - fShotDistance);

                fShotDistance += FindBulletImpact(xCurrentPos, xCurrentPath, fNextLOSRange, &fVelocity, &xLastImpact, true);
            }
            m_xFirstImpact = xCurrentPos;
        }
        if (pxInputHandler->IsScoped() || pxInputHandler->LookingThroughBins()) {


            if (pxClientActor->GetFocusHistory().HistoryCanBeUpdated()) {



                if (!pxClientActor->GetFocusHistory().GetFocusFromReticleThisFrame()) {




                    if (fShotDistance > 0.0f && fShotDistance < GetMaxRange()) {

                        pxClientActor->GetFocusHistory().AddValueToFocusHistory(fShotDistance);
                    }

                }
                else {

                    Asura_LOS_InputData xLOSInput(xReticleStart, xReticleDir, GetParentSystem().GetOwnerGuid(), GetMaxRange());
                    xLOSInput.m_bBoundingSphereOnly = true;
                    const Asura_LOS_OutputData *pxLOSOutput = Asura_LOS::TestAgainstEverything(&xLOSInput);

                    if (pxLOSOutput->m_fDistanceToIntersection < GetMaxRange()) {

                        pxClientActor->GetFocusHistory().AddValueToFocusHistory(pxLOSOutput->m_fDistanceToIntersection);
                    }
                }

                pxClientActor->GetFocusHistory().ToggleFocusFromReticle();
            }
        }
    }
}
// match: 0x016D6A20
// Sniper2_InventoryWeapon_RangedWeapon::GetShotStartPosition
void Sniper2_InventoryWeapon_RangedWeapon::GetShotStartPosition(Asura_Vector_3 &xStartPos, Asura_Matrix_3x3 *pxStartOri, bool bForceGun) const {
    unsigned int uMarkerPoint = GetBulletStartMarker();
    if (uMarkerPoint == 0u) {


        xStartPos = *Asura_Camera::GetPosition();
        if (pxStartOri != NULL) {

            *pxStartOri = *Asura_Camera::GetOrientation();
        }
        return;
    }
    const Sniper2_ClientEntity_PhysicalObject *pxClientActor = GetParentSystem().GetParentClient();
    if (pxClientActor != NULL) {

        if (!pxClientActor->GetMarkerLocationFromHash(uMarkerPoint, &xStartPos, pxStartOri, true, 0xFFFFFFFFu, false)) {

            ASURA_ASSERTF(false, "Unable to get marker point 0x%08X in skin 0x%08X for damage request", uMarkerPoint, pxClientActor->GetSkinInstance().GetSkinHashID());

            xStartPos = pxClientActor->GetCurrentPosition();
            if (pxStartOri != NULL) {

                *pxStartOri = pxClientActor->GetCurrentOrientation();
            }
        }


        if (!bForceGun && GetParentSystem().IsPlayer() && GetWeaponType() != SNIPER2_WT_RPG && GetWeaponType() != SNIPER2_WT_MG) {

            xStartPos -= *Asura_Camera::GetPosition();
            xStartPos = Asura_Camera::GetOrientation()->ApplyTranspose(xStartPos);
            xStartPos.x = (1.0f - dvs_fSniper2_PlayerShotFromCameraParametric) * xStartPos.x;
            xStartPos.y = (1.0f - dvs_fSniper2_PlayerShotFromCameraParametric) * xStartPos.y;
            xStartPos = *Asura_Camera::GetPosition() + xStartPos * *Asura_Camera::GetOrientation();
            if (pxStartOri != NULL) {

                *pxStartOri = *Asura_Camera::GetOrientation();
            }
        }
    }
}





// match: 0x016D6D80
// Sniper2_InventoryWeapon_RangedWeapon::GetSurfaceParametersForBulletImpact_FromMaterial
void Sniper2_InventoryWeapon_RangedWeapon::GetSurfaceParametersForBulletImpact_FromMaterial(unsigned int uMaterialID, float *pfPenetrationStrength, float *pfPenetrationStrengthPerMetre, float *pfRicochetDampen, float *pfRicochetMinAngle, float *pfRicochetMaxAngle, float *pfDeflectionStrength)
{
    const Asura_MaterialResponse *pxMaterial; unsigned int uSurfaceTypeID;
    pxMaterial = Asura_MaterialResponse_System::GetMaterialByHashID(uMaterialID, true); uSurfaceTypeID = 0u;
    if (pxMaterial != NULL) { uSurfaceTypeID = pxMaterial->GetSurfaceTypeHash();
        GetSurfaceParametersForBulletImpact_FromSurface(uSurfaceTypeID, pfPenetrationStrength, pfPenetrationStrengthPerMetre, pfRicochetDampen, pfRicochetMinAngle, pfRicochetMaxAngle, pfDeflectionStrength); }
}
















// match: 0x016D6E30
// Sniper2_InventoryWeapon_RangedWeapon::GetSurfaceParametersForBulletImpact_FromSurface
void Sniper2_InventoryWeapon_RangedWeapon::GetSurfaceParametersForBulletImpact_FromSurface(unsigned int uSurfaceTypeID, float *pfPenetrationStrength, float *pfPenetrationStrengthPerMetre, float *pfRicochetDampen, float *pfRicochetMinAngle, float *pfRicochetMaxAngle, float *pfDeflectionStrength)
{
    if (uSurfaceTypeID != 0u) {


        Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xAC705D67, uSurfaceTypeID);
        if (pxBlueprint != NULL) {

            Asura_Value xValue;

            if (pfPenetrationStrength && pxBlueprint->GetParameterValueByHashID(0xD47D6827, xValue)) {

                *pfPenetrationStrength = xValue.GetFloatValue();
            }

            if (pfPenetrationStrengthPerMetre && pxBlueprint->GetParameterValueByHashID(0x85137739, xValue)) {

                *pfPenetrationStrengthPerMetre = xValue.GetFloatValue();
            }

            if (pfRicochetDampen && pxBlueprint->GetParameterValueByHashID(0xAA831F4, xValue)) {

                *pfRicochetDampen = xValue.GetFloatValue();
            }

            if (pfRicochetMinAngle && pxBlueprint->GetParameterValueByHashID(0xB17780DF, xValue)) {

                *pfRicochetMinAngle = Asura_Maths::DegToRad(xValue.GetFloatValue());
            }

            if (pfRicochetMaxAngle && pxBlueprint->GetParameterValueByHashID(0x1B561D0D, xValue)) {

                *pfRicochetMaxAngle = Asura_Maths::DegToRad(xValue.GetFloatValue());
            }

            if (pfDeflectionStrength && pxBlueprint->GetParameterValueByHashID(0xB7FB44E1, xValue)) {

                *pfDeflectionStrength = xValue.GetFloatValue();
            }
        }
    }
}

// match: 0x016D7060
// Sniper2_InventoryWeapon_RangedWeapon::SendCreateProjectileMessage
void Sniper2_InventoryWeapon_RangedWeapon::SendCreateProjectileMessage(const Asura_Vector_3 &xShotDirection)
{
    unsigned int uOwnerGuid = GetParentSystem().GetOwnerGuid();
    Asura_Message *pxMessage = Asura_Network::CreateMessage(32831, 60u, 0, NULL);
    ASURA_ASSERT(pxMessage != NULL, "Unable to create message");
    if (pxMessage != NULL) {

        Asura_Vector_3 xOrigin;
        Asura_Quat xOrientation;
        Asura_Matrix_3x3 xOriMat;


        GetShotStartPosition(xOrigin, NULL, false);


        Asura_Maths::OrientationFromDirection(xOriMat, xShotDirection);
        xOrientation.FromMatrix(xOriMat);

        Sniper2_Message_CreateGenericProjectile *pxData = static_cast<Sniper2_Message_CreateGenericProjectile *>(pxMessage->GetData());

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


        Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();

        Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = pxActor ? pxActor->GetAttachmentManager() : NULL;
        if (pxAttachmentManager != NULL) {

            pxAttachmentManager->HideAttachment(m_uAmmoRoundAttachmentHash);
        }
    }
}


// match: 0x016D7430
// Sniper2_InventoryWeapon_RangedWeapon::ShouldAllowReload
bool Sniper2_InventoryWeapon_RangedWeapon::ShouldAllowReload() {

    bool bAllowReload = false;
    const bool bPrimaryNotFull = !IsFull();


    Sniper2_AmmoType *pxAmmo = GetAmmoTypePtr();
    if (pxAmmo != NULL) {

        bool bPrimaryAmmoAvailable = pxAmmo->GetAmmoQuantity() >= 1.0f;
        bAllowReload = bPrimaryNotFull && bPrimaryAmmoAvailable;
    }

    bAllowReload |= (GetParentSystem().InfiniteAmmo() || GetParentSystem().IsAIActor()) && bPrimaryNotFull;


    return bAllowReload;
}
// match: 0x016D75C0
// Sniper2_InventoryWeapon_RangedWeapon::ProcessPlayerInput
void Sniper2_InventoryWeapon_RangedWeapon::ProcessPlayerInput(const Sniper2_ClientEntity_Actor &xActor) {
    const Sniper2_Actor_InputHandler *pxInputHandler = xActor.GetInputHandler();

    if (pxInputHandler == NULL) {

        return;
    }


    m_bAttackHeld = pxInputHandler->GetControlMapValue(Sniper2_Actor_InputHandler::PRIMARY_ATTACK) > 0.0f && !pxInputHandler->GetFireControlConsumed();

    const bool bAttackTap = pxInputHandler->GetControlMapValue(Sniper2_Actor_InputHandler::PRIMARY_ATTACK_ONPRESS) > 0.0f && !pxInputHandler->GetFireControlConsumed();
    const bool bReload = pxInputHandler->GetControlMapValue(Sniper2_Actor_InputHandler::RELOAD) > 0.0f;

    Asura_Vector_3 xVel;
    xActor.GetCurrentVelocity(xVel);


    bool bNoShootingAllowed = (xActor.IsMoveInProgress() && !xActor.DoesMoveAllowWeaponUsage()) || (xActor.IsInCover(false) && !xActor.IsEmergedFromCover()) || xActor.GetMovementSpeed() == SNIPER2_MOVESPEED_FAST;
    if (GetWeaponType() == SNIPER2_WT_RPG) {


        const Sniper2_Actor_Camera *pxCamera = xActor.GetActorCamera();


        if (!pxCamera || pxCamera->GetCurrentMode() != Sniper2_Actor_Camera::ADS_CAM) {

            bNoShootingAllowed = true;
        }
    }

    if (bNoShootingAllowed) {

        m_bAttackHeld = false;
    }


    if (IsReloading()) {

        if (GetCurrentUsageType() != 1u) {

            m_bIsReloading = false;
        }


        if (m_bAttackHeld && m_bSingleBulletReload && m_uCurrentAmmoQuantity != 0u) {

            RequestEndUsage(false, 0u);
            m_uPreviousUsageType = 0u;
        }
    }

    if (bNoShootingAllowed && IsUsing(false) && GetCurrentUsageType() != 1u) {

        StopUsing(GetCurrentUsageType(), false);
        if (!GetWeaponSlot() && xActor.IsProned() && m_pxClientEffectsHandler) {

            if (GetItemCurrentLocation() != m_auLocations[1]) {

                ChangeItemLocation(m_auLocations[1]);
            }
        }
    }


    if (GetTimeInState() > 0.0f) {

        bool bIdle = GetCurrentState() == Sniper2_Inventory_Item::IDLING;


        bool bAllowReload = ShouldAllowReload() && (!xActor.IsMoveInProgress() || xActor.DoesMoveAllowWeaponUsage()) && xActor.GetMovementSpeed() != SNIPER2_MOVESPEED_FAST && !xActor.IsMounted();

        float fChamberDuration = 0.0f;
        if (m_pxClientEffectsHandler != NULL) {

            fChamberDuration = m_pxClientEffectsHandler->GetWeaponAnimDuration(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_CHAMBER);
        }





        if (!bIdle && !(IsUsing(false) && m_uCurrentUsageType == 3u && fChamberDuration > m_fNextShotDelay)) {

            bAllowReload = false;
        }



        if (bReload && bAllowReload && CanReload() && !IsFull()) {

            RequestUsing(1u, 0u);

            m_bIsReloading = true; }


        else if (bIdle && !bNoShootingAllowed) {

            if (IsFullAuto()) {


                if (bAttackTap || (m_bAttackHeld && GetCurrentAmmoQuantity())) {

                    RequestUsing(2u, 0u);
                }

            }

            else if (bAttackTap) {

                RequestUsing(3u, 0u);
            }
        }
    }
}

// match: 0x016D7DA0
// Sniper2_InventoryWeapon_RangedWeapon::StillFiring
bool Sniper2_InventoryWeapon_RangedWeapon::StillFiring() const {
    const Sniper2_ClientEntity_Actor *pxClientActor;
    if (GetParentSystem().IsMaster()) {
        pxClientActor = GetParentSystem().GetParentClientActor();
        if (pxClientActor != NULL) {
            if (pxClientActor->IsMoveInProgress()) {
                if (!pxClientActor->DoesMoveAllowWeaponUsage()) {
                    return false; }
            } }
    } return m_bAttackHeld;
}


// match: 0x016D7E80
// Sniper2_InventoryWeapon_RangedWeapon::GetIgnoreNearbyObstructions
bool Sniper2_InventoryWeapon_RangedWeapon::GetIgnoreNearbyObstructions() const {
    return IsUsing(false) && GetCurrentUsageType() == 1u;
}
// match: 0x016D7F10
// Sniper2_InventoryWeapon_RangedWeapon::CheckForAutomaticReload
void Sniper2_InventoryWeapon_RangedWeapon::CheckForAutomaticReload() {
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
void Sniper2_InventoryWeapon_RangedWeapon::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    Asura_Chunk_Stream_ReadHelper<4> xHelper(xStream);
    if (!xHelper.ReadAndCheckVersion(6u)) {
        return;
    }
    Sniper2_Inventory_Item::ReadFromChunkStream(xStream);
    xHelper.Read<unsigned int>(4u, m_uMaxBurstBulletsToFire);
    xHelper.Read<unsigned int>(5u, m_uAmmoType, 0u);
    xHelper.Read<unsigned int>(6u, m_uCurrentAmmoQuantity);
}



// match: 0x016D81C0
// Sniper2_InventoryWeapon_RangedWeapon::WriteToChunkStream
void Sniper2_InventoryWeapon_RangedWeapon::WriteToChunkStream(Asura_Chunk_Stream &xStream) const {
    xStream << 6u;
    Sniper2_Inventory_Item::WriteToChunkStream(xStream);
    xStream << m_uMaxBurstBulletsToFire;
    xStream << m_uAmmoType;
    xStream << m_uCurrentAmmoQuantity;
}


// match: 0x016D8270
// Sniper2_InventoryWeapon_RangedWeapon::WriteToClientCreateStream
void Sniper2_InventoryWeapon_RangedWeapon::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const {
    Sniper2_InventoryItem_Weapon::WriteToClientCreateStream(xStream);
    xStream << m_uMaxBurstBulletsToFire;
    xStream << m_uAmmoType; xStream << m_uCurrentAmmoQuantity;
}


// match: 0x016D8310
// Sniper2_InventoryWeapon_RangedWeapon::ReadFromClientCreateStream
void Sniper2_InventoryWeapon_RangedWeapon::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream) {
    Sniper2_InventoryItem_Weapon::ReadFromClientCreateStream(xStream);
    xStream >> m_uMaxBurstBulletsToFire;
    xStream >> m_uAmmoType; xStream >> m_uCurrentAmmoQuantity;
}


// match: 0x016D83B0
// Sniper2_InventoryWeapon_RangedWeapon::GetCurrentBaseSpread
float Sniper2_InventoryWeapon_RangedWeapon::GetCurrentBaseSpread() const {
    float fSpread;
    fSpread = m_fBaseSpread;
    fSpread = GetCurrentSpreadMultiplier() * fSpread; return Asura_Maths::ClampToRange<float>(fSpread, m_fMinSpread, m_fMaxSpread);
}


// match: 0x016D8480
// Sniper2_InventoryWeapon_RangedWeapon::GetCurrentSpreadMultiplier
float Sniper2_InventoryWeapon_RangedWeapon::GetCurrentSpreadMultiplier() const {
    float fSpreadMultiplier = 1.0f;

    Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();
    if (pxActor != NULL) {


        if (pxActor->IsProned()) {

            fSpreadMultiplier *= m_fProneSpreadModifier;
        }
        else if (pxActor->IsCrouching()) {

            fSpreadMultiplier *= m_fCrouchSpreadModifier;
        }
        else {

            fSpreadMultiplier *= m_fStandSpreadModifier;
        }

        if (pxActor->GetMovementSpeed() == SNIPER2_MOVESPEED_SLOW) {

            fSpreadMultiplier *= m_fWalkSpreadModifier;
        }
        else if (pxActor->GetMovementSpeed() >= SNIPER2_MOVESPEED_MEDIUM) {

            fSpreadMultiplier *= m_fRunSpreadModifier;
        }

        if (pxActor->IsPlayer()) {

            Sniper2_Actor_Camera *pxCamera = pxActor->GetActorCamera();

            if (pxCamera != NULL) {

                if (pxCamera->GetCurrentMode() == Sniper2_Actor_Camera::ADS_CAM) {

                    fSpreadMultiplier *= m_fADSSpreadModifier;
                }
            }
        }
    }

    return fSpreadMultiplier;
}
// match: 0x016D86A0
// Sniper2_InventoryWeapon_RangedWeapon::GetAISpreadVsDistanceModifier
float Sniper2_InventoryWeapon_RangedWeapon::GetAISpreadVsDistanceModifier(const float fDistance) const {
    if (m_pxAISpreadVsDistanceGraph != NULL) {
        return m_pxAISpreadVsDistanceGraph->GetValueAtTime(Asura_Maths::ClampToRange(fDistance / m_fAISpreadMaxDistance, 0.0f, 1.0f));
    }
    return 1.0f;
}





// match: 0x016D8780
// Sniper2_InventoryWeapon_RangedWeapon::GetAISpreadDistanceToTargetMultiplier
float Sniper2_InventoryWeapon_RangedWeapon::GetAISpreadDistanceToTargetMultiplier(const unsigned int uTargetGuid, const Asura_Vector_3 &xFirerPos) const
{
    const Asura_Entity_Server *pxAIServerTarget = Asura_Entity_Server::FindEntity(uTargetGuid, true);

    if (pxAIServerTarget != NULL) {

        Asura_Any_Type xAnyType;
        Asura_Vector_3 xAITargetPos;

        if (pxAIServerTarget->GetProperty(0x2A6AF24, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Vector_3>(xAITargetPos)) {

            const float fDistanceToTarget = (xAITargetPos - xFirerPos).Magnitude();

            return GetAISpreadVsDistanceModifier(fDistanceToTarget);
        }
    }

    return 1.0f;
}
// match: 0x016D8910
// Sniper2_InventoryWeapon_RangedWeapon::GetAISpreadTargetInCoverMultiplier
float Sniper2_InventoryWeapon_RangedWeapon::GetAISpreadTargetInCoverMultiplier(const unsigned int uTargetGuid) const {
    const Sniper2_ClientEntity_Actor *pxAIClientTarget;
    pxAIClientTarget = Sniper2_ClientEntity_Actor::FindEntity(uTargetGuid);
    if (pxAIClientTarget != NULL) {
        if (pxAIClientTarget->IsInCover(false)) {
            if (!pxAIClientTarget->IsEmergedFromCover()) {
                return GetAISpreadInCoverModifier();
            } }
    } return 1.0f;
}

// match: 0x016D89F0
// Sniper2_InventoryWeapon_RangedWeapon::ReadyToFire
bool Sniper2_InventoryWeapon_RangedWeapon::ReadyToFire() const
{
    if (GetCurrentAmmoQuantity()) {
        return Sniper2_InventoryItem_Weapon::ReadyToFire();
    }
    return false;
}


// match: 0x016D8A70
// Sniper2_InventoryWeapon_RangedWeapon::GetBlueprint
const Asura_Blueprint *Sniper2_InventoryWeapon_RangedWeapon::GetBlueprint() const {
    return Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, GetItemBlueprintHash());
}
// match: 0x016D8AD0
// Sniper2_InventoryWeapon_RangedWeapon::GetAmmoTypePtr
Sniper2_AmmoType *Sniper2_InventoryWeapon_RangedWeapon::GetAmmoTypePtr() const {
    Sniper2_AmmoStore *pxAmmoStore; pxAmmoStore = GetParentSystem().GetAmmoStore();
    if (pxAmmoStore != NULL) { return pxAmmoStore->GetAmmoType(GetAmmoType());
    } return NULL;
}



// match: 0x016D8B70
// Sniper2_InventoryWeapon_RangedWeapon::IncreaseQuantityFromPickup
unsigned int Sniper2_InventoryWeapon_RangedWeapon::IncreaseQuantityFromPickup(const unsigned int uQuantity, const bool bFillGun) {
    unsigned int uCollected = 0u;
    Sniper2_AmmoStore *pxAmmoStore = GetParentSystem().GetAmmoStore();
    if (pxAmmoStore != NULL) {

        unsigned int uQuantityBefore = 0u;
        Sniper2_AmmoType *pxAmmo = GetAmmoTypePtr();
        if (pxAmmo != NULL) {

            uQuantityBefore = pxAmmo->GetAmmoQuantity();
        }
        pxAmmoStore->AddAmmoQuantity(uQuantity, GetAmmoType());
        pxAmmo = GetAmmoTypePtr();
        if (pxAmmo != NULL) {

            uCollected = pxAmmo->GetAmmoQuantity() - uQuantityBefore;
        }
    }
    if (bFillGun && uCollected < uQuantity) {

        unsigned int uNewClipSize = Asura_Maths::Min<unsigned int>(GetCurrentAmmoQuantity() + uQuantity - uCollected, GetMagazineSize());
        uCollected += uNewClipSize - GetCurrentAmmoQuantity();
        SetCurrentAmmoQuantity(uNewClipSize);
    }
    return uCollected;
}
// match: 0x016D8D50
// Sniper2_InventoryWeapon_RangedWeapon::CanIncreaseFromPickup
bool Sniper2_InventoryWeapon_RangedWeapon::CanIncreaseFromPickup(const bool bFillGun) {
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
}


// match: 0x016D8E90
// Sniper2_InventoryWeapon_RangedWeapon::SetCurrentAmmoQuantity
void Sniper2_InventoryWeapon_RangedWeapon::SetCurrentAmmoQuantity(const unsigned int uQuantity) {
    m_uCurrentAmmoQuantity = Asura_Maths::Min<unsigned int>(uQuantity, m_uMagazineSize);
}
// match: 0x016D8F00
// Sniper2_InventoryWeapon_RangedWeapon::IncreaseAmmoQuantity
unsigned int Sniper2_InventoryWeapon_RangedWeapon::IncreaseAmmoQuantity(const unsigned int uQuantity) {
    m_uCurrentAmmoQuantity = Asura_Maths::Min<unsigned int>(m_uCurrentAmmoQuantity + uQuantity, m_uMagazineSize); return m_uCurrentAmmoQuantity;
}

// match: 0x016D8FA0
// Sniper2_InventoryWeapon_RangedWeapon::DecreaseAmmoQuantity
unsigned int Sniper2_InventoryWeapon_RangedWeapon::DecreaseAmmoQuantity(const unsigned int uQuantity) {
    if (m_uCurrentAmmoQuantity > uQuantity) {
        m_uCurrentAmmoQuantity = m_uCurrentAmmoQuantity - uQuantity;
    } else { m_uCurrentAmmoQuantity = 0u;
    } return m_uCurrentAmmoQuantity;
}





// match: 0x016D9020
// Sniper2_InventoryWeapon_RangedWeapon::ReadyToAutoReloadNow
bool Sniper2_InventoryWeapon_RangedWeapon::ReadyToAutoReloadNow() const {
    if (GetEnableForceReloadFlag() && GetCurrentAmmoQuantity() <= GetForceReloadWhenAmmoFallTo()) {
        return true;
    }
    return false;
}


// match: 0x016D9170
// Sniper2_InventoryWeapon_RangedWeapon::PlayZoomSound
void Sniper2_InventoryWeapon_RangedWeapon::PlayZoomSound(bool bZoomInSound) {
    if (m_pxClientEffectsHandler != NULL) {

        Sniper2_ClientEntity_PhysicalObject *pxOwner = GetParentSystem().GetParentClient();
        ASURA_ASSERT(pxOwner != NULL, "No client owner");
        if (pxOwner != NULL) {

            Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffectType = Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_ZOOM_OUT;
            if (bZoomInSound) {

                eEffectType = Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_ZOOM_IN;
            }

            m_pxClientEffectsHandler->PlayEffect(eEffectType);
        }
    }
}
// match: 0x016D9280
// Sniper2_InventoryWeapon_RangedWeapon::PlayWeaponSound
void Sniper2_InventoryWeapon_RangedWeapon::PlayWeaponSound(Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect) {
    if (m_pxClientEffectsHandler != NULL) {
        m_pxClientEffectsHandler->PlaySound(eEffect, 1.0f);
    }
}


// match: 0x016D9300
// Sniper2_InventoryWeapon_RangedWeapon::SetupScoreBreakdown
void Sniper2_InventoryWeapon_RangedWeapon::SetupScoreBreakdown(unsigned int uFinalScoreForStats, unsigned int uShotTicket)
{
    if (!dvs_bShowScoreBreakdowns || g_xOverallScoreBreakdownForLastShot.uShotTicket != uShotTicket) {

        return;
    }

    g_xCurrentScoreBreakdownForDisplay = g_xOverallScoreBreakdownForLastShot;
    g_xCurrentScoreBreakdownForDisplay.uFinalScoreForStats = uFinalScoreForStats;
}
// match: 0x016D9370
// Sniper2_InventoryWeapon_RangedWeapon::RenderScoreBreakdown
void Sniper2_InventoryWeapon_RangedWeapon::RenderScoreBreakdown() {
    if (!dvs_bShowScoreBreakdowns || g_xCurrentScoreBreakdownForDisplay.uShotTicket == 0u) {

        return;
    }


    Asura_Primitive_Render::SetRenderParams(0.0f, 0xDF420949, false);


    const float fFontWidth = Asura_Primitive_Render::GetDebugFontWidth();
    const float fFontHeight = Asura_Primitive_Render::GetDebugFontHeight();
    int iX = 1;
    int iY = 8;









    Asura_Primitive_Render::DrawTextScreenAbs(Asura_Vector_2(iX * fFontWidth, iY * fFontHeight), 0xFFFFFFFFu, "Final score = %.2f = %.2f (base) * %.2f (diff) * %.2f (wpn) * %.2f (streak) * %.2f (mkill)", g_xCurrentScoreBreakdownForDisplay.fFinalScore, g_xCurrentScoreBreakdownForDisplay.fTotalScoreFromVictims, g_xCurrentScoreBreakdownForDisplay.fDifficultyMultiplier, g_xCurrentScoreBreakdownForDisplay.fWeaponMultiplier, g_xCurrentScoreBreakdownForDisplay.fKillStreakMultiplier, g_xCurrentScoreBreakdownForDisplay.fMultiKillMultiplier);
    iY++;

    Asura_Primitive_Render::DrawTextScreenAbs(Asura_Vector_2(iX * fFontWidth, iY * fFontHeight), 0xFFFFFFFFu, "(stored in stats as %u)", g_xCurrentScoreBreakdownForDisplay.uFinalScoreForStats);
    iY++;

    if (g_xCurrentScoreBreakdownForDisplay.fFinalBulletCamScore > 0.0f) {






        Asura_Primitive_Render::DrawTextScreenAbs(Asura_Vector_2(iX * fFontWidth, iY * fFontHeight), 0xFFFFFFFFu, "Bullet cam score = %.2f = %.2f (base * wpn * mkill) * %.2f (lung) * %.2f (recent seq)", g_xCurrentScoreBreakdownForDisplay.fFinalBulletCamScore, g_xCurrentScoreBreakdownForDisplay.fBaseAdjustedBulletCamScore, g_xCurrentScoreBreakdownForDisplay.fBulletCamEmptyLungMultiplier, g_xCurrentScoreBreakdownForDisplay.fBulletCamRecentSequenceMultiplier);
        iY++;



        Asura_Primitive_Render::DrawTextScreenAbs(Asura_Vector_2(iX * fFontWidth, iY * fFontHeight), 0xFFFFFFFFu, "  Previous threshold = %.2f; New threshold = %.2f", g_xCurrentScoreBreakdownForDisplay.fPreviousScoreThreshold, g_xCurrentScoreBreakdownForDisplay.fNewScoreThreshold);
    }
    iY++;

    Asura_Primitive_Render::DrawTextScreenAbs(Asura_Vector_2(iX * fFontWidth, iY * fFontHeight), 0xFFFFFFFFu, "Victim breakdown (%u total):", g_xCurrentScoreBreakdownForDisplay.uNumVictims);
    iY++;

    iX += 4;

    for (unsigned int u = 0u; u < g_xCurrentScoreBreakdownForDisplay.uNumVictims; u++) {

        const VictimScoreBreakdown &xVictimBreakdown = g_xCurrentScoreBreakdownForDisplay.axVictimBreakdowns[u];







        Asura_Primitive_Render::DrawTextScreenAbs(Asura_Vector_2(iX * fFontWidth, iY * fFontHeight), 0xFFFFFFFFu, "%u.  %.1f = %.1f (base) * %.1f (move) * %.1f (range) * %.1f (loc)", u, xVictimBreakdown.fFinalScore, xVictimBreakdown.fBaseScore, xVictimBreakdown.fMovingTargetMultiplier, xVictimBreakdown.fRangeMultiplier, xVictimBreakdown.fHitLocationMultiplier);
        iY++;
    }
}









// match: 0x016D97E0
// Sniper2_BulletPathNode_DetailedEntityHit::Sniper2_BulletPathNode_DetailedEntityHit
Sniper2_BulletPathNode_DetailedEntityHit::Sniper2_BulletPathNode_DetailedEntityHit()
    : m_xPredictedEntityPos(Asura_Maths::ZeroVector3), m_uImpactSurface(0u), m_uExitSurface(0u), m_uImpactCollisionType(0u), m_uExitCollisionType(0u), m_iImpactAttachID(-1), m_iExitAttachID(-1), m_xBoneIntersections(NULL)
{
}
// match: 0x016D98A0
// Sniper2_BulletPathNode_DetailedEntityHit::Sniper2_BulletPathNode_DetailedEntityHit
Sniper2_BulletPathNode_DetailedEntityHit::Sniper2_BulletPathNode_DetailedEntityHit(const Sniper2_BulletPathNode_DetailedEntityHit &xCopyFrom)
    : m_xPredictedEntityPos(xCopyFrom.m_xPredictedEntityPos)
    , m_uImpactSurface(xCopyFrom.m_uImpactSurface)
    , m_uExitSurface(xCopyFrom.m_uExitSurface)
    , m_uImpactCollisionType(xCopyFrom.m_uImpactCollisionType)
    , m_uExitCollisionType(xCopyFrom.m_uExitCollisionType)
    , m_iImpactAttachID(xCopyFrom.m_iImpactAttachID)
    , m_iExitAttachID(xCopyFrom.m_iExitAttachID)
{

    Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > xIterator = xCopyFrom.BeginBoneIntersectionIteration();

    while (!xIterator.IsDone()) {

        const Sniper2_DetailedLOS_BoneSurfaceIntersection *pxCurrent = xIterator.GetData();
        if (pxCurrent != NULL) {

            Sniper2_DetailedLOS_BoneSurfaceIntersection *pxNew = new Sniper2_DetailedLOS_BoneSurfaceIntersection;
            Asura_Mem::Copy(pxNew, pxCurrent, sizeof(Sniper2_DetailedLOS_BoneSurfaceIntersection));
            m_xBoneIntersections.PushBack(pxNew);
        }
        xIterator.Next();
    }
}
// match: 0x016D9A80
// Sniper2_BulletPathNode_DetailedEntityHit::~Sniper2_BulletPathNode_DetailedEntityHit
Sniper2_BulletPathNode_DetailedEntityHit::~Sniper2_BulletPathNode_DetailedEntityHit() {

    Asura_Iterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > xIterator = m_xBoneIntersections.BeginIteration();

    while (!xIterator.IsDone()) {

        Sniper2_DetailedLOS_BoneSurfaceIntersection *pxCurrent = xIterator.GetData();

        delete pxCurrent;
        m_xBoneIntersections.Erase(xIterator);
    }
}
// match: 0x016D9B80
// Sniper2_BulletPathNode_DetailedEntityHit::GetFirstBoneImpact
const Sniper2_DetailedLOS_BoneSurfaceIntersection *Sniper2_BulletPathNode_DetailedEntityHit::GetFirstBoneImpact() const {
    const Sniper2_DetailedLOS_BoneSurfaceIntersection *const *ppxFirst;
    ppxFirst = m_xBoneIntersections.GetFront();
    if (ppxFirst != NULL && *ppxFirst != NULL && !(*ppxFirst)->m_bIsExit) {
        return *ppxFirst;
    }
    return NULL;
}

// match: 0x016D9C10
// Sniper2_BulletPathNode_DetailedEntityHit::GetLastBoneExit
const Sniper2_DetailedLOS_BoneSurfaceIntersection *Sniper2_BulletPathNode_DetailedEntityHit::GetLastBoneExit() const {
    const Sniper2_DetailedLOS_BoneSurfaceIntersection *const *ppxLast;
    ppxLast = m_xBoneIntersections.GetBack();
    if (ppxLast != NULL && *ppxLast != NULL && (*ppxLast)->m_bIsExit) {
        return *ppxLast;
    }
    return NULL;
}

// match: 0x016D9CA0
// Sniper2_BulletPathNode_DetailedEntityHit::BeginBoneIntersectionIteration
Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > Sniper2_BulletPathNode_DetailedEntityHit::BeginBoneIntersectionIteration() const
{
    return m_xBoneIntersections.BeginIteration();
}
// match: 0x016D9D00
// Sniper2_BulletPathNode_DetailedEntityHit::CopyBoneIntersections
void Sniper2_BulletPathNode_DetailedEntityHit::CopyBoneIntersections(const Sniper2_DetailedLOS_Result *pxLOSResult) {
    if (pxLOSResult == NULL) { return; }


    Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > xIterator = pxLOSResult->BeginBoneIntersectionIteration();

    while (!xIterator.IsDone()) {

        const Sniper2_DetailedLOS_BoneSurfaceIntersection *pxCurrent = xIterator.GetData();
        if (pxCurrent != NULL) {

            Sniper2_DetailedLOS_BoneSurfaceIntersection *pxNew = new Sniper2_DetailedLOS_BoneSurfaceIntersection;
            Asura_Mem::Copy(pxNew, pxCurrent, sizeof(Sniper2_DetailedLOS_BoneSurfaceIntersection));
            m_xBoneIntersections.PushBack(pxNew);
        }
        xIterator.Next();
    }
}
// match: 0x016D9E70
// Sniper2_BulletPathNode_DetailedEntityHit::PackBoneIntersections
void Sniper2_BulletPathNode_DetailedEntityHit::PackBoneIntersections(Asura_BitPacker &xBitPacker) {
    unsigned int uNumIntersections = m_xBoneIntersections.GetSize();
    Sniper2_Compression::PackUInt(xBitPacker, uNumIntersections);


    Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > xIterator = BeginBoneIntersectionIteration();


    unsigned int uActualCount = 0;

    while (!xIterator.IsDone()) {

        const Sniper2_DetailedLOS_BoneSurfaceIntersection *pxCurrent = xIterator.GetData();
        if (pxCurrent != NULL) {

            Sniper2_Compression::PackPositionVector(xBitPacker, pxCurrent->m_xPosition);
            Sniper2_Compression::PackUnitVector(xBitPacker, pxCurrent->m_xNormal);
            Sniper2_Compression::PackHashID(xBitPacker, pxCurrent->m_uSurface);
            Sniper2_Compression::PackInt(xBitPacker, pxCurrent->m_iBoneID);
            Sniper2_Compression::PackFloat(xBitPacker, pxCurrent->m_fDistanceToIntersection);
            Sniper2_Compression::PackBool(xBitPacker, pxCurrent->m_bIsExit);

            uActualCount++;
        }

        xIterator.Next();
    }
    ASURA_ASSERT(uActualCount == uNumIntersections, "Bone intersection packing count mismatch.");
}
// match: 0x016DA070
// Sniper2_BulletPathNode_DetailedEntityHit::UnpackBoneIntersections
void Sniper2_BulletPathNode_DetailedEntityHit::UnpackBoneIntersections(Asura_BitUnpacker &xBitUnpacker) {


    Asura_Iterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > xIterator = m_xBoneIntersections.BeginIteration();

    while (!xIterator.IsDone()) {

        Sniper2_DetailedLOS_BoneSurfaceIntersection *pxCurrent = xIterator.GetData();

        delete pxCurrent;
        m_xBoneIntersections.Erase(xIterator);
    }


    unsigned int uNumIntersections;
    Sniper2_Compression::UnpackUInt(xBitUnpacker, uNumIntersections);
    for (unsigned int u = 0; u < uNumIntersections; u++) {

        Sniper2_DetailedLOS_BoneSurfaceIntersection *pxNew = new Sniper2_DetailedLOS_BoneSurfaceIntersection;

        Sniper2_Compression::UnpackPositionVector(xBitUnpacker, pxNew->m_xPosition);
        Sniper2_Compression::UnpackUnitVector(xBitUnpacker, pxNew->m_xNormal);
        Sniper2_Compression::UnpackHashID(xBitUnpacker, pxNew->m_uSurface);
        Sniper2_Compression::UnpackInt(xBitUnpacker, pxNew->m_iBoneID);
        Sniper2_Compression::UnpackFloat(xBitUnpacker, pxNew->m_fDistanceToIntersection);
        Sniper2_Compression::UnpackBool(xBitUnpacker, pxNew->m_bIsExit);

        m_xBoneIntersections.PushBack(pxNew);
    }
}
