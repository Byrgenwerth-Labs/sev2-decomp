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
float dbg_fAcceptRangeVarience; // dynamic initializer 0x018F15B0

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





















































































// match: 0x016C59A0
// Sniper2_InventoryWeapon_RangedWeapon::GetClientRangedWeapon
const Sniper2_InventoryWeapon_RangedWeapon *Sniper2_InventoryWeapon_RangedWeapon::GetClientRangedWeapon() const
{
    const Sniper2_ClientEntity_PhysicalObject *pxClient;

    const Sniper2_Inventory_System *pxInventorySystem;

    const Sniper2_Inventory_Group *pxWeaponGroup;

    ASURA_ASSERT(GetParentSystem().IsServerSide(), "trying to get the corresponding client weapon from a non-server weapon");
    const unsigned int uOwnerGuid = GetParentSystem().GetOwnerGuid();
    pxClient = Sniper2_ClientEntity_PhysicalObject::FindEntity(uOwnerGuid, true);
    if (pxClient != NULL) {
        pxInventorySystem = pxClient->GetInventorySystem();
        if (pxInventorySystem != NULL) {
            const unsigned int uGroupHash = m_xParentGroup.GetHash();
            pxWeaponGroup = pxInventorySystem->GetGroup(uGroupHash);
            if (pxWeaponGroup != NULL) {
                const unsigned int uItemHash = GetItemBlueprintHash();
                return pxWeaponGroup->GetItem(uItemHash);
            }
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 271
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::CreateClientEffectsHandler is line 274, but line 274 is the first free one
// match: 0x016C5B00
// Sniper2_InventoryWeapon_RangedWeapon::CreateClientEffectsHandler
Sniper2_RangedWeapon_ClientEffectsHandler *Sniper2_InventoryWeapon_RangedWeapon::CreateClientEffectsHandler()
{
    // pdbx: partial lift (5 of 51 instructions unrecognised)
    Asura_AnimationAttachment *pxAnimAttachment;
    const Asura_PhysicalObject_AttachmentManager *pxAttachmentManager;
    pxAnimAttachment = NULL;
    if (GetParentSystem().GetParentClient()) {
        // unrec +0x0058: mov ecx, dword ptr [eax + 4]
        // unrec +0x005B: mov edx, dword ptr [ecx + 8]
        // unrec +0x0064: lea ecx, [eax + edx + 4]
        // unrec +0x0068: call 0xadf316
        // unrec +0x006D: mov dword ptr [ebp - 0x20], eax
        if (pxAttachmentManager != NULL) {
            pxAnimAttachment = pxAttachmentManager->GetAnimationAttachment(GetAttachmentID());
        }
    }
    return new Sniper2_RangedWeapon_ClientEffectsHandler(*this, m_uBlueprintHash, pxAnimAttachment);
} // pdbx: the closing brace's line entry is line 286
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
// match: 0x016C5CC0
// Sniper2_InventoryWeapon_RangedWeapon::OnStateChange
void Sniper2_InventoryWeapon_RangedWeapon::OnStateChange(const unsigned int uOldState, const unsigned int uNewState)
{
    // pdbx: partial lift (13 of 252 instructions unrecognised)


    Sniper2_AmmoType *pxAmmo;
    Sniper2_ServerEntity_PhysicalObject *pxEntity;
    bool bInstant;
    Sniper2_ClientEntity_PhysicalObject *pxOwner;
    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager;
    const unsigned int uUsageType = GetCurrentUsageType();
    if (uOldState <= 7u) {
        // unrec +0x004A: jmp dword ptr [ecx*4 + 0x16c6074]
        const Sniper2_Inventory_System &xParentSystem = GetParentSystem();
        if (xParentSystem.IsClientSide() && m_pxClientEffectsHandler != NULL) {
            pxAmmo = GetAmmoTypePtr();
            if (pxAmmo != NULL) {
                pxAmmo->OverrideEffects(m_pxClientEffectsHandler);
            }
        }
        if (xParentSystem.IsServerSide()) {
            if (GetEntityGuid() != 999u) {
                pxEntity = Sniper2_ServerEntity_PhysicalObject::FindEntity(GetEntityGuid());
                if (pxEntity != NULL) {
                    // unrec +0x00D5: mov ecx, dword ptr [eax + 4]
                    // unrec +0x00D8: mov edx, dword ptr [ecx + 4]
                    // unrec +0x00DE: lea ecx, [eax + edx + 4]
                    // unrec +0x00E2: call 0xb16f87
                }
            }
        }
        // unrec +0x00E7: jmp 0x16c5e32
        if (uUsageType == 1u) {
            if (uNewState != 0u) {
                bInstant = uNewState == 3u;
                StopUsing(uUsageType, bInstant);
                // unrec +0x013F: jmp 0x16c5e32
                if (uUsageType == 1u) {
                    if (uNewState != 0u) {
                        if (uNewState == 3u) {
                            StopUsing(uUsageType, true);
                        }









                        Sniper2_InventoryItem_Weapon::OnStateChange(uOldState, uNewState);


                        if (uNewState <= 7u) {
                            // unrec +0x019E: jmp dword ptr [ecx*4 + 0x16c6094]


                            if (m_pxClientEffectsHandler != NULL) {

                                if (m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_ANY)) {

                                    m_pxClientEffectsHandler->RemoveWeaponAnims();
                                }

                                m_pxClientEffectsHandler->ClearActiveWeaponData();
                                m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_IDLE_STOWED);
                            }
                            return;




                            m_fCurrentSpread = GetCurrentBaseSpread();
                            m_fSpreadCoolDownTimer = 0.0f;
                            if (m_pxClientEffectsHandler != NULL) {

                                m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_UNSTOW);
                            }

                            if (GetWeaponType() == SNIPER2_WT_RPG) {
                                if (!IsEmpty()) {
                                    pxOwner = GetParentSystem().GetParentClient();
                                    if (pxOwner != NULL) {

                                        // unrec +0x027E: mov ecx, dword ptr [eax + 4]
                                        // unrec +0x0281: mov edx, dword ptr [ecx + 8]
                                        // unrec +0x0287: lea ecx, [eax + edx + 4]
                                        // unrec +0x028B: call 0xadf316
                                        // unrec +0x0290: mov dword ptr [ebp - 0x5c], eax
                                        if (pxAttachmentManager != NULL) {
                                            pxAttachmentManager->UnhideAttachment(m_uAmmoRoundAttachmentHash);
                                        }
                                    }
                                }
                            }
                            return;
                            if (m_pxClientEffectsHandler != NULL) {

                                if (IsEmpty()) {

                                    m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_IDLE_EMPTY);

                                } else {

                                    m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_IDLE);
                                }
                            }
                            return;




                            if (m_pxClientEffectsHandler != NULL && uUsageType == 1u) {



                                m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_RELOAD_BEGIN);
                            }

                            return;




                            StartUsing(uUsageType);
                            return;




                            if (m_pxClientEffectsHandler != NULL) {


                                if (uUsageType != 3u) {
                                    if (uUsageType == 2u) {
                                        if (!IsEmpty()) {
                                            m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_CHAMBER);
                                        }
                                    }
                                    if (uUsageType == 1u) {
                                        m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_RELOAD_END);








                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 459
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::UpdateClientState is line 462, but line 467 is the first free one
// match: 0x016C6200
// Sniper2_InventoryWeapon_RangedWeapon::UpdateClientState
void Sniper2_InventoryWeapon_RangedWeapon::UpdateClientState()
{
    // pdbx: partial lift (86 of 1049 instructions unrecognised)
    Sniper2_Inventory_Item::State eCurrentState;

    Sniper2_ClientEntity_Actor *pxActor;
    bool bFinished;
    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager;
    float fChamberTime;
    unsigned int uActorFlags;
    unsigned int uWeaponFlags;
    bool bEjectFlagOnWeapon;
    bool bEjectFlagOnActor;
    bool bGotMarkerPoint;
    Sniper2_AmmoType *pxAmmo;
    unsigned int uAmmoAvailable;
    Sniper2_ClientEntity_PhysicalObject *pxClient;
    unsigned int uMarkerHash;
    static unsigned char ucIgnore;
    float fRange;
    eCurrentState = GetCurrentState();
    const unsigned int uUsageType = GetCurrentUsageType();
    pxActor = GetParentSystem().GetParentClientActor();
    if (IsActive() && pxActor != NULL) {
        if (pxActor->IsPlayer()) {
            UpdatePlayerAimData();
        }
    }
    Sniper2_InventoryItem_Weapon::UpdateClientState();
    if (m_fSpreadCoolDownTimer > 0.0f) {
        m_fSpreadCoolDownTimer = m_fSpreadCoolDownTimer - Asura_Timers::GetGameTimeSlice();
    } else {
        if (m_fCurrentSpread > GetCurrentBaseSpread()) {
            m_fCurrentSpread = m_fCurrentSpread - Asura_Timers::GetGameTimeSlice() * m_fSpreadCoolDown;
            // unrec +0x0102: fxch st(1)
            // unrec +0x0104: fcompi st(1)
            // unrec +0x0106: fstp st(0)
            // unrec +0x0108: jbe 0x16c631b
            m_fCurrentSpread = GetCurrentBaseSpread();
        }
    }
    // unrec +0x012C: fxch st(1)
    // unrec +0x012E: fcompi st(1)
    // unrec +0x0130: fstp st(0)
    // unrec +0x0132: jbe 0x16c637c
    m_fCurrentSpread = Asura_Timers::GetGameTimeSlice() * m_fSpreadHeatUp + m_fCurrentSpread;
    if (m_fCurrentSpread > GetCurrentBaseSpread()) {
        m_fCurrentSpread = GetCurrentBaseSpread();
    }
    m_fCurrentSpread = Asura_Maths::ClampToRange<float>(m_fCurrentSpread, m_fMinSpread, m_fMaxSpread);
    if (eCurrentState != Sniper2_Inventory_Item::USING && m_fNextShotDelay > 0.0f) {
        m_fNextShotDelay = m_fNextShotDelay - Asura_Timers::GetGameTimeSlice();
    }
    if (eCurrentState - 3 <= Sniper2_Inventory_Item::END_IDLING) {
        // unrec +0x0206: jmp dword ptr [edx*4 + 0x16c7264]
        // unrec +0x0217: fxch st(1)
        // unrec +0x0219: fcompi st(1)
        // unrec +0x021B: fstp st(0)
        // unrec +0x021D: jbe 0x16c6438
        CheckForAutomaticReload();
        // unrec +0x0238: jmp 0x16c6e2c
        if (m_pxClientEffectsHandler != NULL) {
            if (!m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_RELOAD_BEGIN)) {
                RequestNextUsingState();
            }
        }
        // unrec +0x0268: jmp 0x16c6e2c
        // unrec +0x0277: fxch st(1)
        // unrec +0x0279: fcompi st(1)
        // unrec +0x027B: fstp st(0)
        // unrec +0x027D: jbe 0x16c6592
        if (0.0f < m_fNextShotDelay) {
            if ((m_uUsageFlags >> 8 & 15) == 1u && uUsageType != 1u) {
                bFinished = false;
                if (uUsageType == 1u) {
                    if (m_pxClientEffectsHandler != NULL) {
                        if (!m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_RELOAD_END)) {
                            bFinished = true;
                        }
                    }
                } else {
                    if ((m_uUsageFlags >> 8 & 15) == 1u) {
                        bFinished = true;
                    } else {
                        if (m_bRateOfFireFromAnim) {
                            if (m_pxClientEffectsHandler != NULL) {
                                if (!m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_SHOT)) {
                                    if (!m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_SHOT_LAST)) {
                                        if (!m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_CHAMBER)) {
                                            bFinished = true;
                                        }
                                    }
                                }
                            }
                        } else {
                            bFinished = true;
                        }
                    }
                }
                if (bFinished) {
                    if (!GetDestinationState()) {
                        RequestNextInactiveState();
                    } else {
                        RequestNextIdlingState();
                    }
                }
            }

            if (pxActor != NULL) {
                if (pxActor->IsLocalPlayer() && uUsageType != 1u) {
                    pxActor->StartNoChangeToRunTimer();
                }
            }
            if (m_pxClientEffectsHandler != NULL) {

                m_pxClientEffectsHandler->StopCameraShake();
            }
            // unrec +0x03EE: jmp 0x16c6e2c








            if (GetParentSystem().IsSlave()) {
                if (GetWeaponType() == SNIPER2_WT_RPG && pxActor != NULL) {
                    if (uUsageType != 3u) {
                        if (uUsageType == 2u) {
                            // unrec +0x042B: mov ecx, dword ptr [eax + 4]
                            // unrec +0x042E: mov edx, dword ptr [ecx + 8]
                            // unrec +0x0434: lea ecx, [eax + edx + 4]
                            // unrec +0x0438: call 0xadf316
                            // unrec +0x043D: mov dword ptr [ebp - 0x44], eax
                            if (pxAttachmentManager != NULL) {
                                pxAttachmentManager->HideAttachment(m_uAmmoRoundAttachmentHash);
                            }
                        }
                        if (uUsageType != 1u) {
                            if (uUsageType != 2u) {
                                if (uUsageType != 3u) {
                                } else {
                                    if (GetParentSystem().IsMaster()) {
                                        if (m_uBurstBulletsToFire > 0u) {
                                            UpdateFiring();
                                        } else {

                                            if (m_bRateOfFireFromAnim) {

                                                if (m_pxClientEffectsHandler != NULL) {


                                                    if (!m_pxClientEffectsHandler->IsWeaponAnimPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_SHOT)) {
                                                        if (!m_pxClientEffectsHandler->IsWeaponAnimPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_SHOT_LAST)) {
                                                            RequestIdling(false, 0u);
                                                        }
                                                    }
                                                }
                                            } else {

                                                m_fNextShotDelay = m_fNextShotDelay - Asura_Timers::GetGameTimeSlice();
                                                if (m_pxClientEffectsHandler != NULL) {



                                                    fChamberTime = Asura_Timers::GetGameTimeSlice() + m_pxClientEffectsHandler->GetWeaponAnimDuration(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_CHAMBER);

                                                    // unrec +0x0563: fxch st(1)
                                                    // unrec +0x0565: fcompi st(1)
                                                    // unrec +0x0567: fstp st(0)
                                                    // unrec +0x0569: jbe 0x16c6788
                                                    if (fChamberTime >= m_fNextShotDelay) {
                                                        RequestIdling(false, 0u);
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (m_uBurstBulletsToFire > 0u) {
                                            UpdateFiring();

                                        } else {

                                            if (m_pxClientEffectsHandler != NULL) {

                                                // unrec +0x05B6: fxch st(1)
                                                // unrec +0x05B8: fcompi st(1)
                                                // unrec +0x05BA: fstp st(0)
                                                // unrec +0x05BC: jbe 0x16c67cb
                                                m_uBurstBulletsToFire = 0u;
                                            }
                                        }
                                    }

                                    // unrec +0x05CB: jmp 0x16c6e2c



                                    if (!StillFiring()) {

                                        if (GetParentSystem().IsMaster() && m_pxClientEffectsHandler != NULL) {



                                            m_pxClientEffectsHandler->StopCameraShake();
                                        }

                                        RequestIdling(false, 0u);

                                    } else {

                                        UpdateFiring();
                                    }

                                    // unrec +0x0636: jmp 0x16c6e2c




                                    if (m_pxClientEffectsHandler != NULL) {

                                        m_pxClientEffectsHandler->StopCameraShake();

                                        uActorFlags = m_pxClientEffectsHandler->GetActorAnimFlagsForLastFrame();
                                        uWeaponFlags = m_pxClientEffectsHandler->GetWeaponAnimFlagsForLastFrame();

                                        if (pxActor != NULL) {
                                            // unrec +0x0684: mov ecx, dword ptr [eax + 4]
                                            // unrec +0x0687: mov edx, dword ptr [ecx + 8]
                                            // unrec +0x068D: lea ecx, [eax + edx + 4]
                                            // unrec +0x0691: call 0xadf316
                                            // unrec +0x0696: mov dword ptr [ebp - 0x338], eax
                                        } else {
                                        }
                                        pxAttachmentManager = NULL;
                                        if (pxAttachmentManager != NULL) {
                                            bEjectFlagOnWeapon = (uWeaponFlags & 0x20000) != 0;
                                            bEjectFlagOnActor = (uActorFlags & 0x20000) != 0;
                                            if (!bEjectFlagOnActor) {
                                                if (bEjectFlagOnWeapon) {
                                                    pxAttachmentManager->HideAttachment(m_uAmmoClipAttachmentHash);
                                                    pxAttachmentManager->HideAttachment(m_uAmmoRoundAttachmentHash);
                                                    if (m_pxAmmoClipEmitter != NULL) {
                                                        Asura_Vector_3 xClipPos;
                                                        Asura_Vector_3 xLastClipPos(m_xLastWeaponClipPos);
                                                        Asura_Matrix_3x3 xClipOri;
                                                        bGotMarkerPoint = false;
                                                        if (bEjectFlagOnActor) {
                                                            // unrec +0x0783: mov eax, dword ptr [edx + 4]
                                                            // unrec +0x0786: mov ecx, dword ptr [eax + 8]
                                                            // unrec +0x078C: lea ecx, [edx + ecx + 4]
                                                            // unrec +0x0790: call 0xae371d
                                                            // unrec +0x0795: mov byte ptr [ebp - 0xe9], al
                                                            xLastClipPos = m_xLastActorClipPos;
                                                            m_bReAttachClip = true;
                                                        } else {
                                                            if (bEjectFlagOnWeapon) {
                                                                if (GetSkin()) {
                                                                    bGotMarkerPoint = GetSkin()->GetCachedMarkerLocationFromHash(m_uClipMarkerHash, &xClipPos, &xClipOri, true, -1);
                                                                }
                                                            }
                                                        }
                                                        if (bGotMarkerPoint) {
                                                            Asura_Vector_3 xClipVel(0.0f, dvs_fSniper2_MaxClipVelocity, 0.0f);
                                                            // unrec +0x0859: fxch st(1)
                                                            // unrec +0x085B: fucompi st(1)
                                                            // unrec +0x085D: fstp st(0)
                                                            // unrec +0x085F: lahf
                                                            // unrec +0x0860: test ah, 0x44
                                                            // unrec +0x0863: jnp 0x16c6af7
                                                            Asura_Vector_3 xClipDisplace = xClipPos - xLastClipPos;
                                                            if (1.0f > xClipDisplace.Magnitude()) {
                                                                // unrec +0x089A: push ecx
                                                                // unrec +0x089B: fstp dword ptr [esp]
                                                                // unrec +0x08AB: call 0xb1f402
                                                                // unrec +0x08B0: push eax
                                                                // unrec +0x08B7: call 0xae681e
                                                                // unrec +0x08CD: fxch st(1)
                                                                // unrec +0x08CF: fcompi st(1)
                                                                // unrec +0x08D1: fstp st(0)
                                                                // unrec +0x08D3: jbe 0x16c6af7
                                                                xClipVel *= dvs_fSniper2_MaxClipVelocity;
                                                            }
                                                            m_pxAmmoClipEmitter->Launch(xClipPos, xClipOri, xClipVel);
                                                        }
                                                    }
                                                }
                                                // unrec +0x0921: fxch st(1)
                                                // unrec +0x0923: fucompi st(1)
                                                // unrec +0x0925: fstp st(0)
                                                // unrec +0x0927: lahf
                                                // unrec +0x0928: test ah, 0x44
                                                // unrec +0x092B: jnp 0x16c6bb2
                                                // unrec +0x094A: mov edx, dword ptr [ecx + 4]
                                                // unrec +0x094D: mov eax, dword ptr [edx + 8]
                                                // unrec +0x0953: lea ecx, [ecx + eax + 4]
                                                // unrec +0x0957: call 0xae371d
                                                if (GetSkin()) {
                                                    GetSkin()->GetCachedMarkerLocationFromHash(m_uClipMarkerHash, &m_xLastWeaponClipPos, NULL, true, -1);
                                                }
                                                // unrec +0x09BA: je 0x16c6c62
                                                if (!m_bReAttachClip) {
                                                    if (GetWeaponType() == SNIPER2_WT_RPG) {
                                                        m_uRoundMarkerHash = pxAttachmentManager->GetAttachmentMarkerID(m_uAmmoRoundAttachmentHash);
                                                        pxAttachmentManager->MoveAttachment(m_uAmmoRoundAttachmentHash, 0x3B33BED5, 0u);
                                                        pxAttachmentManager->UnhideAttachment(m_uAmmoRoundAttachmentHash);
                                                    } else {
                                                        pxAttachmentManager->MoveAttachment(m_uAmmoClipAttachmentHash, 0x3B33BED5, 0u);
                                                    }
                                                } else {
                                                    pxAttachmentManager->UnhideAttachment(m_uAmmoClipAttachmentHash);
                                                    pxAttachmentManager->UnhideAttachment(m_uAmmoRoundAttachmentHash);
                                                }
                                                // unrec +0x0A6A: je 0x16c6cc1
                                                if (GetWeaponType() == SNIPER2_WT_RPG) {
                                                    pxAttachmentManager->MoveAttachment(m_uAmmoRoundAttachmentHash, m_uRoundMarkerHash, 0u);
                                                } else {
                                                    pxAttachmentManager->MoveAttachment(m_uAmmoClipAttachmentHash, m_uClipMarkerHash, 0u);
                                                }
                                                m_bReAttachClip = false;

                                                if (m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_RELOAD_ROUND)) {
                                                    // unrec +0x0AEB: jne 0x16c6cf9
                                                } else {
                                                }
                                                if (1 != 0 && !m_bReloadHandled) {

                                                    if (GetParentSystem().IsMaster()) {

                                                        DoReload();
                                                    }
                                                    m_bReloadHandled = true;
                                                    pxAttachmentManager->UnhideAttachment(m_uAmmoRoundAttachmentHash);
                                                }


                                                if (!m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_RELOAD_ROUND)) {

                                                    if (GetParentSystem().IsMaster()) {

                                                        uAmmoAvailable = 0u;
                                                        pxAmmo = GetAmmoTypePtr();
                                                        if (pxAmmo != NULL) {

                                                            uAmmoAvailable = pxAmmo->GetAmmoQuantity();
                                                        }
                                                        if (m_bSingleBulletReload) {
                                                            if (!IsFull() && uAmmoAvailable > 0u) {
                                                                StartUsing(1u);

                                                            } else {

                                                                if (RequestIdling(false, 0u)) {

                                                                    m_bReloadHandled = false;
                                                                }
                                                            }























                                                            if (!m_bCasingToEject) {
                                                                // unrec +0x0C46: je 0x16c701a
                                                            }
                                                            if (m_pxClientEffectsHandler != NULL) {
                                                                // unrec +0x0C6F: je 0x16c701a
                                                                m_bCasingToEject = false;
                                                                pxClient = GetParentSystem().GetParentClient();
                                                                if (pxClient != NULL && m_pxCasingEmitter != NULL) {

                                                                    Asura_Vector_3 xCasingPos;
                                                                    Asura_Matrix_3x3 xCasingOri;
                                                                    Asura_Vector_3 xCasingVel(1.0f, 0.0f, 0.0f);
                                                                    uMarkerHash = 0x36687B54;
                                                                    // unrec +0x0D16: mov ecx, dword ptr [eax + 4]
                                                                    // unrec +0x0D19: mov edx, dword ptr [ecx + 8]
                                                                    // unrec +0x0D22: lea ecx, [eax + edx + 4]
                                                                    // unrec +0x0D26: call 0xae371d
                                                                    // unrec +0x0D2B: movzx ecx, al
                                                                    // unrec +0x0D2E: test ecx, ecx
                                                                    // unrec +0x0D30: je 0x16c6fcb
                                                                    // unrec +0x0D5B: call 0xb0ebc0
                                                                    // unrec +0x0D60: push eax
                                                                    // unrec +0x0D67: call 0xae681e
                                                                    xCasingVel = xCasingVel * xCasingOri;
                                                                    xCasingVel *= 2.0f;
                                                                    m_pxCasingEmitter->Launch(xCasingPos, xCasingOri, xCasingVel);
                                                                    // unrec +0x0DC9: jmp 0x16c701a
                                                                    ASURA_ASSERT(false, "Missing Bullet_Eject markerpoint on weapon.");
                                                                }
                                                            }
                                                            if (pxActor != NULL) {
                                                                if (pxActor->IsPlayer()) {
                                                                    if (IsActive()) {
                                                                        m_xPreviousTargetPosition = m_xTargetPosition;

                                                                        Asura_Vector_3 xFirePosition;
                                                                        Asura_Matrix_3x3 xFireOrientation;
                                                                        Asura_Vector_3 xFireDirection;
                                                                        fRange = CalculateFiringDataForCamera(1000.0f, xFirePosition, xFireOrientation);
                                                                        xFireDirection = Asura_Vector_3(xFireOrientation.e13, xFireOrientation.e23, xFireOrientation.e33);
                                                                        m_xTargetPosition = xFirePosition + xFireDirection * fRange;
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 894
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
        // unrec +0x0045: mov ecx, dword ptr [eax + 4]
        // unrec +0x0048: mov edx, dword ptr [ecx + 8]
        // unrec +0x004E: lea ecx, [eax + edx + 4]
        // unrec +0x0052: call 0xb14449
        // unrec +0x0057: mov dword ptr [ebp - 0x2c], eax
        if (pxAttachmentManager != NULL) {
            pxWeaponAnimAttachment = pxAttachmentManager->GetAnimationAttachment(GetAttachmentID());
            if (pxWeaponAnimAttachment != NULL) {
                return pxWeaponAnimAttachment->GetAttachedAnimation();
            }
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 1009
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::AttachItem is line 1011, but line 1017 is the first free one
// match: 0x016C7B90
// Sniper2_InventoryWeapon_RangedWeapon::AttachItem
void Sniper2_InventoryWeapon_RangedWeapon::AttachItem(unsigned int uBPHash, Asura_PhysicalObject_AttachmentManager &xAttachmentManager)
{
    // pdbx: partial lift (11 of 286 instructions unrecognised)
    const Asura_Blueprint *pxScopeAttachBP;
    Sniper2_Inventory_System &xParentSystem;
    const Asura_Blueprint *pxRoundAttachBP;
    const Asura_Blueprint *pxClipAttachBP;
    Sniper2_AmmoType *pxAmmo;
    unsigned int uMaxCasings;
    unsigned int uShellCasingHash;
    unsigned int uAmmoClipSkinHash;
    Asura_AnimationAttachment *pxWeaponAnimAttachment;
    const Sniper2_ClientEntity_PhysicalObject *pxActor;
    const Asura_PhysicalObject_AttachmentManager *pxAttachmentManager;
    Sniper2_InventoryItem_Weapon::AttachItem(uBPHash, xAttachmentManager);
    pxClipAttachBP = Asura_Blueprint_System::GetBlueprintByHashID(uBPHash, m_uAmmoClipAttachmentHash);
    if (pxClipAttachBP != NULL) {
        xAttachmentManager.AddAttachment(pxClipAttachBP, 0u, 0u, 0u);
        xAttachmentManager.ChangeAttachmentState(m_uAmmoClipAttachmentHash, Asura_ContainerState::GetOnStateHash(), 0u);
    }
    pxRoundAttachBP = Asura_Blueprint_System::GetBlueprintByHashID(uBPHash, m_uAmmoRoundAttachmentHash);
    if (pxRoundAttachBP != NULL) {
        xAttachmentManager.AddAttachment(pxRoundAttachBP, 0u, 0u, 0u);
        xAttachmentManager.ChangeAttachmentState(m_uAmmoRoundAttachmentHash, Asura_ContainerState::GetOnStateHash(), 0u);
        if (IsEmpty()) {
            xAttachmentManager.HideAttachment(m_uAmmoRoundAttachmentHash);
        }
    }
    pxScopeAttachBP = Asura_Blueprint_System::GetBlueprintByHashID(uBPHash, m_uScopeAttachmentHash);
    if (pxScopeAttachBP != NULL) {
        xAttachmentManager.AddAttachment(pxScopeAttachBP, 0u, 0u, 0u);
        xAttachmentManager.ChangeAttachmentState(m_uScopeAttachmentHash, Asura_ContainerState::GetOnStateHash(), 0u);
    }
    xParentSystem = GetParentSystem();
    if (xParentSystem.IsClientSide()) {
        if (m_pxCasingEmitter == NULL) {
            pxAmmo = GetAmmoTypePtr();
            if (pxAmmo != NULL) {
                uShellCasingHash = pxAmmo->GetShellCasingHash();
                if (uShellCasingHash == 0u) {
                    uShellCasingHash = 0x3880AD49;
                }
                uMaxCasings = dbg_uMaxBulletCasings;
                if (GetParentSystem().IsAIActor()) {
                    uMaxCasings = 2u;
                } else {
                    uMaxCasings = Asura_Maths::Min<unsigned int>(uMaxCasings, GetMagazineSize());
                    // unrec +0x0232: push ecx
                    // unrec +0x0233: fstp dword ptr [esp]
                    // unrec +0x0236: call 0x16c8100
                    // unrec +0x023E: mov dword ptr [ebp - 0x170], eax
                    // unrec +0x024F: call 0x16db790
                    // unrec +0x0257: mov dword ptr [ebp - 0x5c], eax
                }
                m_pxCasingEmitter = new Sniper2_Ephemeron_Emitter(uShellCasingHash, uMaxCasings, xParentSystem.GetOwnerGuid(), true);
                m_pxCasingEmitter->SetSoundEventHash(0x94DD9381);
            }
        }
        if (m_pxAmmoClipEmitter == NULL && pxClipAttachBP != NULL) {
            uAmmoClipSkinHash = pxClipAttachBP->GetParameterAsHash(0x35E57D, 0u);
            if (uAmmoClipSkinHash != 0u) {
                m_pxAmmoClipEmitter = new Sniper2_Ephemeron_Emitter(uAmmoClipSkinHash, dbg_uMaxAmmoClips, xParentSystem.GetOwnerGuid(), false);
                m_pxAmmoClipEmitter->SetMaxTime(dbg_fAmmoClipEmitterMaxTime);
            }
        }
    }
    if (m_pxClientEffectsHandler != NULL) {
        pxWeaponAnimAttachment = NULL;
        pxActor = GetParentSystem().GetParentClient();
        if (pxActor != NULL) {
            // unrec +0x03BC: mov ecx, dword ptr [eax + 4]
            // unrec +0x03BF: mov edx, dword ptr [ecx + 8]
            // unrec +0x03C5: lea ecx, [eax + edx + 4]
            // unrec +0x03C9: call 0xb14449
            // unrec +0x03CE: mov dword ptr [ebp - 0x8c], eax
            if (pxAttachmentManager != NULL) {
                pxWeaponAnimAttachment = pxAttachmentManager->GetAnimationAttachment(GetAttachmentID());
            }
        }
        m_pxClientEffectsHandler->SetWeaponAnimAttachment(pxWeaponAnimAttachment);
    }
} // pdbx: the closing brace's line entry is line 1097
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
    if (m_pxAmmoClipEmitter != NULL) {
        if (m_pxAmmoClipEmitter != NULL) {
            m_pxAmmoClipEmitter->~Sniper2_Ephemeron_Emitter();
            // unrec +0x0112: mov dword ptr [ebp - 0x118], eax
        } else {
        }
        m_pxAmmoClipEmitter = NULL;
    }
    if (m_pxClientEffectsHandler != NULL) {
        m_pxClientEffectsHandler->SetWeaponAnimAttachment(NULL);
        if (m_pxClientEffectsHandler != NULL) {
            m_pxClientEffectsHandler->~Sniper2_RangedWeapon_ClientEffectsHandler();
            // unrec +0x018E: mov dword ptr [ebp - 0x118], eax
        } else {
        }
        m_pxClientEffectsHandler = NULL;
    }
    Sniper2_InventoryItem_Weapon::DetachItem(xAttachmentManager);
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
    : Sniper2_InventoryItem_Weapon(SNIPER2_INVENTORYITEMTYPE_WEAPON_RANGED, xParentGroup, uBlueprintHash), m_pxClientEffectsHandler(NULL), m_pxCasingEmitter(NULL), m_pxAmmoClipEmitter(NULL), m_bAttackHeld(true), m_uBurstBulletsToFire(0u), m_uMaxBurstBulletsToFire(1u), m_xLastActorClipPos(Asura_Maths::ZeroVector3), m_xLastWeaponClipPos(Asura_Maths::ZeroVector3), m_xWeaponADSOffsetProne(Asura_Maths::ZeroVector3), m_xWeaponADSOffsetCrouch(Asura_Maths::ZeroVector3), m_xWeaponADSOffsetCrouchMoving(Asura_Maths::ZeroVector3), m_xWeaponADSOffsetStand(Asura_Maths::ZeroVector3), m_xFirstImpact(Asura_Maths::ZeroVector3), m_xTargetPosition(Asura_Maths::ZeroVector3), m_xPreviousTargetPosition(Asura_Maths::ZeroVector3)
{
    m_fGruntTimer = 0.0f;
    m_bStartedFireLoop = false;
    m_bReAttachClip = false;
    m_bReloadHandled = false;
    m_bCasingToEject = false;
    m_uBPHashProjectile = 0u;
    m_uAmmoClipAttachmentHash = 0u;
    m_uClipMarkerHash = 0u;
    m_uAmmoRoundAttachmentHash = 0u;
    m_uRoundMarkerHash = 0u;
    m_uScopeAttachmentHash = 0u;
    m_uPickupWeaponBlueprintHash = 0u;
    m_uPickupAmmoBlueprintHash = 0u;
    m_fMinSpread = 0.0f;
    m_fMaxSpread = 0.300000012f;
    m_fBaseSpread = 0.100000001f;
    m_fCurrentSpread = 0.100000001f;
    m_fSpreadShotBoost = 0.0299999993f;
    m_fSpreadHeatUp = 0.300000012f;
    m_fSpreadCoolDown = 0.300000012f;
    m_fSpreadCoolDownTimer = 0.0f;
    m_fSpreadCoolDownDelayTime = 0.25f;
    m_fProneSpreadModifier = 0.300000012f;
    m_fCrouchSpreadModifier = 0.600000024f;
    m_fStandSpreadModifier = 1.0f;
    m_fWalkSpreadModifier = 2.0f;
    m_fRunSpreadModifier = 4.0f;
    m_fADSSpreadModifier = 0.5f;
    m_bModifyShotBoost = false;
    m_fRateOfFire = 1.0f;
    m_bRateOfFireFromAnim = false;
    m_uCurrentAmmoQuantity = 10u;
    m_uMagazineSize = 10u;
    m_uNumProjectilesPerShot = 1u;
    m_uClickHash = 0u;
    m_uClickHashDirect = 0u;
    m_pxWeaponRecoil = NULL;
    m_uAmmoType = 0u;
    m_fNextShotDelay = 0.0f;
    m_fMuzzleVelocity = 300.0f;
    m_fMaxHeadshotRange = 0.0f;
    m_fScoreMultiplier = 1.0f;
    m_bSingleBulletReload = false;
    m_uBurstFireMinShots = 1u;
    m_uBurstFireMaxShots = 1u;
    m_fForceReloadWhenAmmoFallTo = 0.0f;
    m_fRadialDamageAtNearRange = 0.0f;
    m_fRadialImpulseAtNearRange = 0.0f;
    m_fRadialNearRange = 0.0f;
    m_fRadialFarRange = 0.0f;
    m_pxAISpreadVsDistanceGraph = NULL;
    m_fAISpreadMaxDistance = 200.0f;
    m_fAISpreadInCoverModifier = 1.0f;
    m_fHRBoostPerShot = 1.0f;
    m_fChestKillzoneRadius = 0.150000006f;
    m_fGutIncapacitateRadius = 0.150000006f;
    m_uFlags = 0u;
    m_bIsReloading = false;
    m_bCanReload = true;
    SetStateAsValid(Sniper2_Inventory_Item::BEGIN_USING);
    SetStateAsValid(Sniper2_Inventory_Item::END_USING);
} // pdbx: the closing brace's line entry is line 1251
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::~Sniper2_InventoryWeapon_RangedWeapon is line 1256, but line 1307 is the first free one
// match: 0x016C9150
// Sniper2_InventoryWeapon_RangedWeapon::~Sniper2_InventoryWeapon_RangedWeapon
Sniper2_InventoryWeapon_RangedWeapon::~Sniper2_InventoryWeapon_RangedWeapon()
{
    // pdbx: partial lift (3 of 61 instructions unrecognised)
    if (m_pxClientEffectsHandler != NULL) {
        m_pxClientEffectsHandler->~Sniper2_RangedWeapon_ClientEffectsHandler();
        // unrec +0x006D: mov dword ptr [ebp - 0x118], eax
    } else {
    }
    if (m_pxCasingEmitter != NULL) {
        m_pxCasingEmitter->~Sniper2_Ephemeron_Emitter();
        // unrec +0x00C0: mov dword ptr [ebp - 0x118], eax
    } else {
    }
    if (m_pxAmmoClipEmitter != NULL) {
        m_pxAmmoClipEmitter->~Sniper2_Ephemeron_Emitter();
        // unrec +0x0113: mov dword ptr [ebp - 0x118], eax
    } else {
    }
} // pdbx: the closing brace's line entry is line 1260
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::PostLoadInitialise is line 1263, but line 1329 is the first free one
// match: 0x016C92F0
// Sniper2_InventoryWeapon_RangedWeapon::PostLoadInitialise
void Sniper2_InventoryWeapon_RangedWeapon::PostLoadInitialise()
{
    Sniper2_InventoryItem_Weapon::PostLoadInitialise();
    if (GetParentSystem().IsClientSide()) {
        if (m_pxClientEffectsHandler == NULL) {
            m_pxClientEffectsHandler = CreateClientEffectsHandler();
        }
        if (m_pxClientEffectsHandler != NULL) {
            m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_IDLE_STOWED);
        }
    }
} // pdbx: the closing brace's line entry is line 1278
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::CreateWeaponFromBlueprint is line 1282, but line 1344 is the first free one
// match: 0x016C93C0
// Sniper2_InventoryWeapon_RangedWeapon::CreateWeaponFromBlueprint
Sniper2_InventoryWeapon_RangedWeapon *Sniper2_InventoryWeapon_RangedWeapon::CreateWeaponFromBlueprint(unsigned int uBPHash, Sniper2_Inventory_Group &xWeaponGroup)
{
    Sniper2_InventoryWeapon_RangedWeapon *pxWeapon;
    pxWeapon = new Sniper2_InventoryWeapon_RangedWeapon(xWeaponGroup, uBPHash);
    pxWeapon->InitialiseFromBlueprint();
    return pxWeapon;
} // pdbx: the closing brace's line entry is line 1288
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::InitialiseFromBlueprint is line 1291, but line 1354 is the first free one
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
            pxData = pxMessage->GetData();
            if (pxData != NULL) {
                pxData->SetGroupHash(m_xParentGroup.GetHash());
                pxData->SetItemHash(m_uBlueprintHash);
                pxData->SetRoundsInGun(GetCurrentAmmoQuantity());
                pxAmmo = GetAmmoTypePtr();
                if (pxAmmo != NULL) {
                    pxData->SetRoundsInReserve(pxAmmo->GetAmmoQuantity());
                }
            }
            pxMessage->SetToGuid(GetParentSystem().GetOwnerGuid());
            pxMessage->SetFromGuid(GetParentSystem().GetOwnerGuid());
            pxMessage->UseGuaranteedDelivery();
            Asura_Network::Send(pxMessage, true, true);
        }
    }
} // pdbx: the closing brace's line entry is line 1597
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::IsRoomToFire is line 1610, but line 1613 is the first free one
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



// match: 0x016CABF0
// Sniper2_InventoryWeapon_RangedWeapon::UpdateFiring
void Sniper2_InventoryWeapon_RangedWeapon::UpdateFiring()
{
    // pdbx: partial lift (42 of 622 instructions unrecognised)
    unsigned int uShotsToFire;
    float fTimeSliceRemaining;
    unsigned int uUsageType;
    Sniper2_ClientEntity_PhysicalObject *pxClient;
    static unsigned char ucIgnore;
    Sniper2_ClientEntity_Actor *pxClientActor;
    float fChamberDuration;
    const Asura_Sound_Event *pxSoundEvent;
    float fRange;
    float fAIDifficultyWeaponSpreadMultiplier;
    unsigned int uTargetGuid;
    unsigned int uOwnerActorGuid;

    float fAISpreadDistanceToTargetMultiplier;
    const Sniper2_ServerEntity_Actor *pxServerActor;
    float fAISpreadTargetInCoverMultiplier;
    const Asura_Blueprint *pxAIDiff;
    const Sniper2_ServerEntity_Turret *pxServerTurret;

    unsigned int u;
    int iErrorCount;
    unsigned int uShotItr;
    float fClosenessMin;
    float fSpread;
    Sniper2_Actor_Camera *pxCamera;
    pxClient = GetParentSystem().GetParentClient();
    ASURA_ASSERT(pxClient, "No client actor found");
    if (pxClient == NULL) {
        return;
    }
    uUsageType = GetCurrentUsageType();
    if (uUsageType >= 2u) {
        if (uUsageType >= 4u) {
            return;
        }
        UpdateFireEffects(uUsageType);
        fTimeSliceRemaining = Asura_Timers::GetGameTimeSlice();
        uShotsToFire = 0u;
        while (fTimeSliceRemaining > 0.0f) {
            if (m_fNextShotDelay > 0.0f) {
                if (m_fNextShotDelay > fTimeSliceRemaining) {
                    m_fNextShotDelay = m_fNextShotDelay - fTimeSliceRemaining;
                    fTimeSliceRemaining = 0.0f;
                } else {
                    fTimeSliceRemaining = fTimeSliceRemaining - m_fNextShotDelay;
                    m_fNextShotDelay = 0.0f;
                }
            }
            if (0.0f >= m_fNextShotDelay) {
                if (GetCurrentAmmoQuantity()) {
                    if (m_bRateOfFireFromAnim) {
                        if (IsFullAuto()) {
                            m_fNextShotDelay = m_pxClientEffectsHandler->GetWeaponAnimDuration(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_SHOT);
                        } else {
                            if (!m_bRateOfFireFromAnim) {
                                m_fNextShotDelay = GetRateOfFire() / 1.0f;
                            }
                        }
                        pxClientActor = GetParentSystem().GetParentClientActor();
                        if (pxClientActor != NULL) {
                            if (!pxClientActor->IsMounted()) {
                                DecreaseAmmoQuantity(1u);
                            }
                        }
                        if (IsEmpty() && m_pxClientEffectsHandler != NULL && !m_bRateOfFireFromAnim) {
                            fChamberDuration = m_pxClientEffectsHandler->GetWeaponAnimDuration(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_CHAMBER);
                            m_fNextShotDelay = m_fNextShotDelay - fChamberDuration;
                        }
                        uShotsToFire = uShotsToFire + 1;
                        if (m_uBurstBulletsToFire != 0u) {
                            m_uBurstBulletsToFire = m_uBurstBulletsToFire - 1;
                        }
                        if (!IsFullAuto() && m_uBurstBulletsToFire == 0u) {
                            fTimeSliceRemaining = 0.0f;
                        }

                        // unrec +0x02E8: jmp 0x16caff5


                        m_fNextShotDelay = dvs_fClickCycleTime;

                        if (GetParentSystem().IsClientSide()) {

                            pxSoundEvent = NULL;
                            if (IsOwnerLocalPlayer()) {

                                pxSoundEvent = Asura_Sound_Event_Storage::FindEvent(GetClickHashDirect());

                            } else {

                                pxSoundEvent = Asura_Sound_Event_Storage::FindEvent(GetClickHash());
                            }
                            if (pxSoundEvent != NULL) {

                                Asura_Vector_3 xFirePosition(Asura_Maths::ZeroVector3);

                                // unrec +0x0381: mov edx, dword ptr [ecx + 4]
                                // unrec +0x0384: mov eax, dword ptr [edx + 8]
                                // unrec +0x038A: lea ecx, [ecx + eax + 4]
                                // unrec +0x038E: call 0xae371d
                                // unrec +0x0393: movzx edx, al
                                // unrec +0x0396: test edx, edx
                                // unrec +0x0398: je 0x16cafb8
                                Asura_Sound_Event_System::PlayEvent(pxSoundEvent, NULL, &xFirePosition, 1.0f, GetParentSystem().GetOwnerGuid(), 1.0f);
                            }
                        }
                        if (GetParentSystem().IsMaster()) {
                            RequestEndUsage(false, 0u);
                        }
                        fTimeSliceRemaining = 0.0f;
                        // unrec +0x0405: jmp 0x16cacc2

                        if (uShotsToFire == 0u) {

                            return;
                        }

                        m_bCasingToEject = true;

                        if (GetParentSystem().IsMaster()) {

                            const unsigned int uMuzMP = GetBulletStartMarker();
                            Asura_Vector_3 xFirePosition;
                            Asura_Vector_3 xFireDirection;
                            Asura_Matrix_3x3 xMuzzleOri;

                            uTargetGuid = 999u;



                            fAISpreadDistanceToTargetMultiplier = 1.0f;
                            fAISpreadTargetInCoverMultiplier = 1.0f;
                            fAIDifficultyWeaponSpreadMultiplier = 1.0f;

                            uOwnerActorGuid = GetParentSystem().GetOwnerGuid();



                            // unrec +0x04B7: mov ecx, dword ptr [eax + 4]
                            // unrec +0x04BA: mov edx, dword ptr [ecx + 4]
                            // unrec +0x04C0: lea ecx, [eax + edx + 4]
                            // unrec +0x04C4: call 0xb00be7
                            // unrec +0x04C9: movzx ecx, ax
                            // unrec +0x04CC: cmp ecx, 0x8018
                            // unrec +0x04D2: jne 0x16cb102
                            // unrec +0x04D7: mov ecx, dword ptr [eax + 4]
                            // unrec +0x04DA: mov edx, dword ptr [ecx + 4]
                            // unrec +0x04E0: lea ecx, [eax + edx + 4]
                            // unrec +0x04E4: call 0xb249d4
                            // unrec +0x04E9: push eax
                            // unrec +0x04EA: call 0xb07ce9
                            // unrec +0x04F2: mov dword ptr [ebp - 0x124], eax
                            if (pxServerTurret != NULL) {
                                uOwnerActorGuid = pxServerTurret->GetOccupierGuid();
                            }
                            pxServerActor = Sniper2_ServerEntity_Actor::FindEntity(uOwnerActorGuid);
                            if (pxServerActor != NULL) {
                                if (pxServerActor->IsAIActor()) {
                                    if (pxServerActor->GetProjectBrain()) {
                                        const unsigned int uAITargetGuid = pxServerActor->GetProjectBrain()->GetBestTargetGuid();
                                        if (uAITargetGuid != 999u) {
                                            // unrec +0x0598: mov ecx, dword ptr [eax + 4]
                                            // unrec +0x059B: mov edx, dword ptr [ecx + 8]
                                            // unrec +0x05A4: mov ecx, dword ptr [eax + 4]
                                            // unrec +0x05A7: mov eax, dword ptr [ecx + 8]
                                            // unrec +0x05B0: lea ecx, [ecx + eax + 4]
                                            // unrec +0x05BA: mov edx, dword ptr [eax + edx + 4]
                                            // unrec +0x05C0: mov eax, dword ptr [edx + 0xc]
                                            // unrec +0x05C3: call eax
                                            // unrec +0x05CC: push eax
                                            // unrec +0x05D7: call 0xb2061d
                                            // unrec +0x05DC: fstp dword ptr [ebp - 0xf4]
                                            fAISpreadTargetInCoverMultiplier = GetAISpreadTargetInCoverMultiplier(uAITargetGuid);
                                        }
                                    }
                                }
                            }
                            pxAIDiff = Sniper2_Settings::GetDifficultyBPAI();
                            if (pxAIDiff != NULL) {
                                fAIDifficultyWeaponSpreadMultiplier = Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxAIDiff, 0x95651C1B, 1.0f);
                            }
                            // unrec +0x0656: push ecx
                            // unrec +0x0657: fstp dword ptr [esp]
                            // unrec +0x0661: call 0xb0b308
                            u = 0u;
                            for (; u < uShotsToFire; u = u + 1) {
                                fClosenessMin = dbg_fStartRange;
                                iErrorCount = 0;
                                Asura_LinkList<Asura_Vector_2> xShotList;
                                while (xShotList.Size() < GetNumProjectilesPerShot()) {
                                    Asura_Vector_2 xRandomDir;
                                    if (iErrorCount > dbg_iErrorCountMax) {
                                        iErrorCount = 0;
                                        fClosenessMin = fClosenessMin - dbg_fAcceptRangeVarience;
                                    }
                                    xRandomDir.RandomVector();
                                    // unrec +0x0741: je 0x16cb2cd
                                    xShotList.Push_Back(xRandomDir);
                                }
                                uShotItr = 0u;
                                while (xShotList.Size() > 0) {
                                    Asura_Vector_3 xShotDirection(xFireDirection);
                                    if (xShotList.Front()) {
                                        fSpread = GetCurrentSpread();
                                        if (pxClient != NULL) {
                                            if (pxClient->IsPlayer()) {
                                                pxClientActor = GetParentSystem().GetParentClientActor();
                                                if (pxClientActor != NULL) {

                                                    pxCamera = pxClientActor->GetActorCamera();

                                                    if (pxCamera != NULL) {



                                                        if (pxCamera->GetCurrentMode() != Sniper2_Actor_Camera::FIRST_PERSON_CAM) {
                                                            if (dvs_bNoSpread) {
                                                                fSpread = 0.0f;
                                                            }



                                                            // unrec +0x0848: jmp 0x16cb4be

                                                            if (pxServerActor != NULL) {
                                                                if (pxServerActor->IsAISniper()) {
                                                                    if (!GetWeaponSlot()) {
                                                                        fSpread = 0.0f;
                                                                    } else {

                                                                        fSpread = fSpread * fAISpreadDistanceToTargetMultiplier;
                                                                        fSpread = fSpread * fAISpreadTargetInCoverMultiplier;
                                                                        fSpread = fSpread * fAIDifficultyWeaponSpreadMultiplier;
                                                                    }


                                                                    xShotDirection = Sniper2_Maths::OffsetDirectionInCone(xShotDirection, xShotList.Front()->Data(), fSpread);

                                                                    xShotList.PopFront();

                                                                    // unrec +0x0918: jmp 0x16cb517


                                                                    xShotList.Clear();
                                                                    break;


                                                                    FireShot(xShotDirection);

                                                                    uShotItr = uShotItr + 1;
                                                                    // unrec +0x0945: jmp 0x16cb354

                                                                    if (m_bModifyShotBoost) {

                                                                        m_fCurrentSpread = GetCurrentSpreadMultiplier() * m_fSpreadShotBoost + m_fCurrentSpread;

                                                                    } else {

                                                                        m_fCurrentSpread = m_fCurrentSpread + m_fSpreadShotBoost;
                                                                    }
                                                                    if (m_fCurrentSpread > m_fMaxSpread) {

                                                                        m_fCurrentSpread = m_fMaxSpread;
                                                                    }
                                                                    m_fSpreadCoolDownTimer = m_fSpreadCoolDownDelayTime;
                                                                    // unrec +0x09E4: jmp 0x16cb262


                                                                    HandleFireShotEffects(uUsageType);
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1917
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::IsOwnerLocalPlayer is line 1920, but line 1933 is the first free one
// match: 0x016CBB40
// Sniper2_InventoryWeapon_RangedWeapon::IsOwnerLocalPlayer
bool Sniper2_InventoryWeapon_RangedWeapon::IsOwnerLocalPlayer() const
{
    // pdbx: partial lift (7 of 51 instructions unrecognised)
    const Sniper2_ClientEntity_PhysicalObject *pxClient;
    Sniper2_ClientEntity_Actor *pxActor;
    Sniper2_ClientEntity_Turret *pxTurret;
    pxClient = GetParentSystem().GetParentClient();
    pxActor = GetParentSystem().GetParentClientActor();
    if (pxClient != NULL) {
        // unrec +0x0050: mov ecx, dword ptr [eax + 4]
        // unrec +0x0053: mov edx, dword ptr [ecx + 4]
        // unrec +0x0059: lea ecx, [eax + edx + 4]
        // unrec +0x005D: call 0xb249d4
        // unrec +0x0062: push eax
        // unrec +0x0063: call 0xae740d
        // unrec +0x006B: mov dword ptr [ebp - 0x2c], eax
        if (pxTurret != NULL) {
            if (pxTurret->IsOccupied()) {
                pxActor = Sniper2_ClientEntity_Actor::FindEntity(pxTurret->GetOccupierGuid());
            }
        }
    }
    if (pxActor != NULL) {
        if (pxActor->IsLocalPlayer()) {
            return true;
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 1939
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::HandleMessage is line 1948, but line 1965 is the first free one
// match: 0x016CBCA0
// Sniper2_InventoryWeapon_RangedWeapon::HandleMessage
bool Sniper2_InventoryWeapon_RangedWeapon::HandleMessage(const Asura_Message *pxMessage)
{
    // pdbx: partial lift (6 of 123 instructions unrecognised)
    const Sniper2_Message_InventoryItem_Reload *pxData;
    Sniper2_AmmoType *pxAmmo;
    Sniper2_ClientEntity_Actor *pxActor;
    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager;
    if (pxMessage->GetMsgID() != 32839) {
        if (pxMessage->GetMsgID() != 32851) {
            if (pxMessage->GetMsgID() != 32870) {
                // unrec +0x0060: jmp 0x16cbe6d
                if (m_fLastMessageTimestamp > pxMessage->GetSentTime()) {
                    return true;
                }
                if (GetParentSystem().IsSlave()) {
                    pxData = pxMessage->GetData();
                    if (pxData != NULL) {
                        SetCurrentAmmoQuantity(pxData->GetRoundsInGun());
                        pxAmmo = GetAmmoTypePtr();
                        if (pxAmmo != NULL) {
                            pxAmmo->SetAmmoQuantity(pxData->GetRoundsInReserve());
                        }
                        m_fLastMessageTimestamp = pxMessage->GetSentTime();
                    }
                }
                return true;
            }
            if (GetWeaponType() == SNIPER2_WT_RIFLE) {
                PlayGlintEffect();
                return true;
            } else {
                return false;
            }
        }
        SetCurrentAmmoQuantity(0u);
        if (GetParentSystem().IsClientSide()) {
            if (GetWeaponType() == SNIPER2_WT_RPG) {
                pxActor = GetParentSystem().GetParentClientActor();
                if (pxActor != NULL) {
                    // unrec +0x0184: mov ecx, dword ptr [eax + 4]
                    // unrec +0x0187: mov edx, dword ptr [ecx + 8]
                    // unrec +0x018D: lea ecx, [eax + edx + 4]
                    // unrec +0x0191: call 0xadf316
                    // unrec +0x0196: mov dword ptr [ebp - 0x100], eax
                } else {
                }
                pxAttachmentManager = NULL;
                if (pxAttachmentManager != NULL) {
                    pxAttachmentManager->HideAttachment(m_uAmmoRoundAttachmentHash);
                }
            }
        }
        return true;
        Sniper2_Inventory_Item::HandleMessage(pxMessage);
    }
    return Sniper2_Inventory_Item::HandleMessage(pxMessage);
} // pdbx: the closing brace's line entry is line 2009
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::StopUsing is line 2020, but line 2025 is the first free one
// match: 0x016CBF90
// Sniper2_InventoryWeapon_RangedWeapon::StopUsing
void Sniper2_InventoryWeapon_RangedWeapon::StopUsing(const unsigned int uUsageType, bool bInstant)
{
    if (uUsageType != 1u) {
        if (uUsageType > 1u) {
            if (uUsageType > 3u) {
                return;
            }
            HandleStopFiringEffects(uUsageType);
            return;
            HandleStopReloadEffects(bInstant);



        }
    }
} // pdbx: the closing brace's line entry is line 2043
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

            Asura_Network::Send(pxMessage, true, true);
        }

        return;
    }
    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter && (1 & 1) != 0) {
        if (Asura_AssertFired("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\inventory\\items\\weapons\\sniper2_inventoryweapon_rangedweapon.cpp", 2048 + 23, "false", "No Client effects handler and we are not Server side, glint can not play!!", &ucIgnore)) {
        }
    }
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
            if (GetWeaponType() == SNIPER2_WT_RPG && m_uRoundMarkerHash != 0u) {
                if (pxAttachmentManager->GetAttachmentMarkerID(m_uAmmoRoundAttachmentHash) != m_uRoundMarkerHash) {
                    pxAttachmentManager->MoveAttachment(m_uAmmoRoundAttachmentHash, m_uRoundMarkerHash, 0u);
                    pxAttachmentManager->HideAttachment(m_uAmmoRoundAttachmentHash);
                }
            }
        }
    }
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
// match: 0x016CC650
// Sniper2_InventoryWeapon_RangedWeapon::GetCurrentCameraFOVScaledForGraph
float Sniper2_InventoryWeapon_RangedWeapon::GetCurrentCameraFOVScaledForGraph() const
{
    // pdbx: partial lift (6 of 26 instructions unrecognised)
    float fScaledZoom;
    // unrec +0x002B: push ecx
    // unrec +0x002C: fstp dword ptr [esp]
    // unrec +0x002F: call 0x16cc700
    // unrec +0x003A: fsub dword ptr [eax + 0x60]
    // unrec +0x0049: fdivp st(1)
    // unrec +0x004B: fstp dword ptr [ebp - 0x14]
    if (fScaledZoom > 1.0f) {
        return 1.0f;
    } else {
        if (0.0f > fScaledZoom) {
            return 0.0f;
        }
    }
    return fScaledZoom;
} // pdbx: the closing brace's line entry is line 2156
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::HandleStartFiringEffects is line 2159, but line 2169 is the first free one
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
        if (m_pxWeaponRecoil != NULL) {
            // unrec +0x0069: push ecx
            // unrec +0x006A: fstp dword ptr [esp]
            // unrec +0x0076: call 0xaf0715
            // unrec +0x007B: fstp dword ptr [ebp - 0xdc]
        } else {
        }
        fRecoil = 0.0f;
        m_pxClientEffectsHandler->DoWeaponRecoilGrunt(fRecoil);
        m_fGruntTimer = 1.0f;
        m_pxClientEffectsHandler->PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_BEGIN);
    }
    m_bStartedFireLoop = false;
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
// match: 0x016CCD60
// Sniper2_InventoryWeapon_RangedWeapon::HandleStopFiringEffects
void Sniper2_InventoryWeapon_RangedWeapon::HandleStopFiringEffects(const unsigned int uUsageType)
{
    Sniper2_ClientEntity_Actor *pxClientActor;
    bool bIsMovingWithRifle;
    if (m_pxClientEffectsHandler != NULL) {
        bIsMovingWithRifle = false;
        pxClientActor = GetParentSystem().GetParentClientActor();
        if (pxClientActor != NULL) {
            if (!GetWeaponSlot()) {
                if (pxClientActor->IsProned()) {
                    bIsMovingWithRifle = pxClientActor->GetMovementSpeed();
                    if (!m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_LOOP)) {
                        if (!m_pxClientEffectsHandler->IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_BEGIN)) {
                            if (bIsMovingWithRifle) {
                                m_pxClientEffectsHandler->StopEffect(bIsMovingWithRifle);
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 2289
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::ChangeItemLocation is line 2292, but line 2312 is the first free one
// match: 0x016CCEC0
// Sniper2_InventoryWeapon_RangedWeapon::ChangeItemLocation
void Sniper2_InventoryWeapon_RangedWeapon::ChangeItemLocation(const unsigned int uNewMarkerPointID)
{
    // pdbx: partial lift (5 of 35 instructions unrecognised)
    Asura_AnimationAttachment *pxWeaponAnimAttachment;
    const Sniper2_ClientEntity_PhysicalObject *pxActor;
    const Asura_PhysicalObject_AttachmentManager *pxAttachmentManager;
    Sniper2_Inventory_Item::ChangeItemLocation(uNewMarkerPointID);
    if (m_pxClientEffectsHandler != NULL) {
        pxWeaponAnimAttachment = NULL;
        pxActor = GetParentSystem().GetParentClient();
        if (pxActor != NULL) {
            // unrec +0x005D: mov ecx, dword ptr [eax + 4]
            // unrec +0x0060: mov edx, dword ptr [ecx + 8]
            // unrec +0x0066: lea ecx, [eax + edx + 4]
            // unrec +0x006A: call 0xb14449
            // unrec +0x006F: mov dword ptr [ebp - 0x2c], eax
            if (pxAttachmentManager != NULL) {
                pxWeaponAnimAttachment = pxAttachmentManager->GetAnimationAttachment(GetAttachmentID());
            }
        }
        m_pxClientEffectsHandler->SetWeaponAnimAttachment(pxWeaponAnimAttachment);
    }
} // pdbx: the closing brace's line entry is line 2311
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::IsAttachIDCritical is line 2314, but line 2338 is the first free one
// match: 0x016CCFB0
// Sniper2_InventoryWeapon_RangedWeapon::IsAttachIDCritical
bool Sniper2_InventoryWeapon_RangedWeapon::IsAttachIDCritical(unsigned int uAttachID) const
{
    if (GetWeaponType() == SNIPER2_WT_RPG) {
        return uAttachID == m_uAmmoRoundAttachmentHash;
    }
    return false;
} // pdbx: the closing brace's line entry is line 2320
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetCriticalInventoryItem is line 2323, but line 2348 is the first free one
// match: 0x016CD030
// Sniper2_InventoryWeapon_RangedWeapon::GetCriticalInventoryItem
unsigned int Sniper2_InventoryWeapon_RangedWeapon::GetCriticalInventoryItem() const
{
    if (GetWeaponType() == SNIPER2_WT_RPG) {
        return GetPrimaryProjectile();
    }
    return 0u;
} // pdbx: the closing brace's line entry is line 2329
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::PlayEffectAsMuzzleFlash is line 2332, but line 2358 is the first free one
// match: 0x016CD0E0
// Sniper2_InventoryWeapon_RangedWeapon::PlayEffectAsMuzzleFlash
void Sniper2_InventoryWeapon_RangedWeapon::PlayEffectAsMuzzleFlash(unsigned int uEffectHash)
{
    if (m_pxClientEffectsHandler != NULL) {
        m_pxClientEffectsHandler->DoMuzzleFlash(uEffectHash);
    }
} // pdbx: the closing brace's line entry is line 2337
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::NeedsRenderingWithEntity is line 2340, but line 2367 is the first free one
// match: 0x016CD150
// Sniper2_InventoryWeapon_RangedWeapon::NeedsRenderingWithEntity
bool Sniper2_InventoryWeapon_RangedWeapon::NeedsRenderingWithEntity() const
{
    if (m_pxCasingEmitter != NULL) {
        if (!m_pxCasingEmitter->NeedsRender()) {
            if (m_pxAmmoClipEmitter != NULL) {
            }
        }
    }
    return m_pxAmmoClipEmitter->NeedsRender();
} // pdbx: the closing brace's line entry is line 2343
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::RenderWithEntity is line 2346, but line 2380 is the first free one
// match: 0x016CD250
// Sniper2_InventoryWeapon_RangedWeapon::RenderWithEntity
void Sniper2_InventoryWeapon_RangedWeapon::RenderWithEntity()
{
    RenderEmitters();
} // pdbx: the closing brace's line entry is line 2348
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::CalculateFiringData is line 2352, but line 2387 is the first free one
// match: 0x016CD2A0
// Sniper2_InventoryWeapon_RangedWeapon::CalculateFiringData
void Sniper2_InventoryWeapon_RangedWeapon::CalculateFiringData(unsigned int uMuzMP, float fMaxRange, Asura_Vector_3 &xFirePosition, Asura_Vector_3 &xFireDirection, Asura_Matrix_3x3 &xMuzzleOri, float &fRange, unsigned int *puTargetGuid)
{
    // pdbx: partial lift (34 of 334 instructions unrecognised)
    Sniper2_ClientEntity_PhysicalObject *pxClient;
    Sniper2_ClientEntity_Turret *pxTurret;
    Sniper2_ClientEntity_Actor *pxActor;
    static unsigned char ucIgnore;
    const Sniper2_ServerEntity_Actor *pxServerActor;


    if (puTargetGuid != NULL) {
        *puTargetGuid = 999u;
    }
    pxClient = GetParentSystem().GetParentClient();
    if (uMuzMP == 0u) {
        xFirePosition = *Asura_Camera::GetPosition();
        xMuzzleOri = *Asura_Camera::GetOrientation();
    } else {
        if (pxClient != NULL) {
            // unrec +0x008A: mov ecx, dword ptr [eax + 4]
            // unrec +0x008D: mov edx, dword ptr [ecx + 8]
            // unrec +0x0093: lea ecx, [eax + edx + 4]
            // unrec +0x0097: call 0xae371d
            // unrec +0x009C: movzx ecx, al
            // unrec +0x009F: test ecx, ecx
            // unrec +0x00A1: jne 0x16cd3b1
            // unrec +0x00A6: mov ecx, dword ptr [eax + 4]
            // unrec +0x00A9: mov edx, dword ptr [ecx + 8]
            // unrec +0x00AF: mov ecx, dword ptr [eax + 4]
            // unrec +0x00B2: mov eax, dword ptr [ecx + 8]
            // unrec +0x00B8: lea ecx, [ecx + eax + 4]
            // unrec +0x00BF: mov edx, dword ptr [eax + edx + 4]
            // unrec +0x00C5: mov eax, dword ptr [edx + 4]
            // unrec +0x00C8: call eax
            // unrec +0x00D1: push eax
            // unrec +0x00D5: call 0xae681e
            // unrec +0x00DD: mov ecx, dword ptr [eax + 4]
            // unrec +0x00E0: mov edx, dword ptr [ecx + 8]
            // unrec +0x00E6: mov ecx, dword ptr [eax + 4]
            // unrec +0x00E9: mov eax, dword ptr [ecx + 8]
            // unrec +0x00EF: lea ecx, [ecx + eax + 4]
            // unrec +0x00F6: mov edx, dword ptr [eax + edx + 4]
            // unrec +0x00FC: mov eax, dword ptr [edx + 8]
            // unrec +0x00FF: call eax
            // unrec +0x0108: push eax
            // unrec +0x010C: call 0xae07bb
        }
    }
    if (pxClient != NULL) {
        // unrec +0x011E: mov ecx, dword ptr [eax + 4]
        // unrec +0x0121: mov edx, dword ptr [ecx + 4]
        // unrec +0x0127: lea ecx, [eax + edx + 4]
        // unrec +0x012B: call 0xb249d4
        // unrec +0x0130: push eax
        // unrec +0x0131: call 0xae740d
        // unrec +0x0139: mov dword ptr [ebp - 0x20], eax
        if (pxTurret != NULL) {
            if (pxTurret->IsOccupied()) {
                pxClient = Sniper2_ClientEntity_PhysicalObject::FindEntity(pxTurret->GetOccupierGuid(), true);
                pxActor = pxClient;
                if (pxActor != NULL) {
                    if (pxActor->IsPlayer()) {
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
        }
    }
    if (pxClient != NULL) {
        if (pxClient->IsPlayer()) {
            ASURA_ASSERT(pxClient->IsLocalPlayer(), "non local player trying to use local camera for weapon");
            Asura_Matrix_3x3 xFireOrientation;
            fRange = CalculateFiringDataForCamera(fMaxRange, xFirePosition, xFireOrientation);
            xFireDirection = Asura_Vector_3(xFireOrientation.e13, xFireOrientation.e23, xFireOrientation.e33);
            return;
        }
    }
    Asura_Vector_3 xWeaponAimDir = xMuzzleOri.GetColumn2();
    pxServerActor = Sniper2_ServerEntity_Actor::FindEntity(GetParentSystem().GetOwnerGuid());
    if (pxServerActor != NULL) {
        if (pxServerActor->IsAISniper()) {
            const bool bIsAISniperUsingRifle = !GetWeaponSlot();
            Asura_Vector_3 xActorAimDir(pxServerActor->GetAimDirection());
            if (bIsAISniperUsingRifle) {
                if (pxServerActor->GetProjectBrain()) {
                    pxServerActor->GetProjectBrain()->GetAISniperShotAimDir(xFirePosition, xActorAimDir);
                }
            }
            if (bIsAISniperUsingRifle) {
                Asura_Vector_3 xActorAimDirZeroY(xActorAimDir.x, 0.0f, xActorAimDir.z);
                Asura_Vector_3 xWeaponAimDirZeroY(xWeaponAimDir.x, 0.0f, xWeaponAimDir.z);
                const float fDot = xActorAimDirZeroY * xWeaponAimDirZeroY;
                if (fDot > 0.984807014f) {
                    xWeaponAimDir = xActorAimDir;
                }
            } else {
                fDot = xActorAimDir * xWeaponAimDir;
                if (fDot > 0.996194005f) {
                    xWeaponAimDir = xActorAimDir;
                }
            }
            xFireDirection = xWeaponAimDir;
            fRange = fMaxRange;
        }
    }
} // pdbx: the closing brace's line entry is line 2470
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
// match: 0x016CDAB0
// Sniper2_InventoryWeapon_RangedWeapon::CalculateFiringDataForCamera
float Sniper2_InventoryWeapon_RangedWeapon::CalculateFiringDataForCamera(const float fMaxRange, Asura_Vector_3 &xFirePosition, Asura_Matrix_3x3 &xFireOrientation) const
{
    // pdbx: partial lift (45 of 314 instructions unrecognised)
    float fRange;
    Sniper2_ClientEntity_Actor *pxClient;
    Sniper2_ClientEntity_Turret *pxTurret;
    unsigned int uHitGuid;
    Sniper2_ClientEntity_Actor *pxTarget;
    bool bHeadShot;
    const Asura_Animation_ModelSpaceTransforms &xTransforms;
    const Asura_Bounding_Box *pxBB;
    float fTargetRange;
    GetShotStartPosition(xFirePosition, NULL, false);
    Asura_Vector_3 xGunFirePosition;
    GetShotStartPosition(xGunFirePosition, NULL, true);
    pxClient = GetParentSystem().GetParentClientActor();
    if (pxClient == NULL) {
        pxTurret = Sniper2_ClientEntity_Turret::FindEntity(GetParentSystem().GetOwnerGuid());
        if (pxTurret != NULL) {
            if (pxTurret->IsOccupied()) {
                pxClient = Sniper2_ClientEntity_Actor::FindEntity(pxTurret->GetOccupierGuid());
            }
        }
    }
    if (pxClient == NULL) {
        return fMaxRange;
    }
    Asura_Vector_3 xTargetPosition;
    Asura_Vector_3 xCameraPosition(*Asura_Camera::GetPosition());
    Asura_Matrix_3x3 xCameraOrientation(*Asura_Camera::GetOrientation());
    fRange = CalculateFiringTarget(fMaxRange, xCameraPosition, xCameraOrientation, xTargetPosition);
    Asura_Vector_3 xFireDirectionFromGun = xTargetPosition - xGunFirePosition;
    if (dvs_fSniper2_AimBehindThreshold > xFireDirectionFromGun * xCameraOrientation.GetColumn2()) {
        fRange = CalculateFiringTarget(fMaxRange, xGunFirePosition, xCameraOrientation, xTargetPosition);
    }
    Asura_Vector_3 xFireDirection = xTargetPosition - xFirePosition;
    fRange = xFireDirection.Normalise();
    Asura_Maths::OrientationFromDirection(xFireOrientation, xFireDirection);
    if (pxClient->GetInputHandler()) {
        if (!pxClient->GetInputHandler()->IsScoped()) {
            Asura_Vector_3 xLookDir = Asura_Camera::GetOrientation()->GetColumn2();
            // unrec +0x01E3: mov edx, dword ptr [ecx + 4]
            // unrec +0x01E6: mov eax, dword ptr [edx + 4]
            // unrec +0x01EC: lea ecx, [ecx + eax + 4]
            // unrec +0x01F0: call 0xb249d4
            // unrec +0x01F5: push eax
            // unrec +0x0210: call 0xafb43a
            // unrec +0x0218: movzx ecx, al
            // unrec +0x021B: test ecx, ecx
            // unrec +0x021D: je 0x16cdf4d
            pxTarget = Sniper2_ClientEntity_Actor::FindEntity(uHitGuid);
            if (pxTarget != NULL) {
                bHeadShot = false;
                // unrec +0x0252: mov ecx, dword ptr [eax + 4]
                // unrec +0x0255: mov edx, dword ptr [ecx + 8]
                // unrec +0x025E: mov ecx, dword ptr [eax + 4]
                // unrec +0x0261: mov eax, dword ptr [ecx + 8]
                // unrec +0x026A: lea ecx, [ecx + eax + 4]
                // unrec +0x0274: mov edx, dword ptr [eax + edx + 4]
                // unrec +0x027A: mov eax, dword ptr [edx + 0x48]
                // unrec +0x027D: call eax
                // unrec +0x0286: test eax, eax
                // unrec +0x0288: je 0x16cdeba
                // unrec +0x0294: mov ecx, dword ptr [eax + 4]
                // unrec +0x0297: mov edx, dword ptr [ecx + 8]
                // unrec +0x02A0: mov ecx, dword ptr [eax + 4]
                // unrec +0x02A3: mov eax, dword ptr [ecx + 8]
                // unrec +0x02AC: lea ecx, [ecx + eax + 4]
                // unrec +0x02B6: mov edx, dword ptr [eax + edx + 4]
                // unrec +0x02BC: mov eax, dword ptr [edx + 0x48]
                // unrec +0x02BF: call eax
                // unrec +0x02C8: mov ecx, eax
                // unrec +0x02CA: call 0xae069e
                // unrec +0x02CF: mov dword ptr [ebp - 0x100], eax
                Asura_AMatrix4x4 xBoneTransform;
                xTransforms.GetBaseTransform().Apply(xTransforms.GetBoneTransform(10u), xBoneTransform);
                // unrec +0x030F: mov ecx, dword ptr [eax + 4]
                // unrec +0x0312: mov edx, dword ptr [ecx + 8]
                // unrec +0x031B: mov ecx, dword ptr [eax + 4]
                // unrec +0x031E: mov eax, dword ptr [ecx + 8]
                // unrec +0x0327: lea ecx, [ecx + eax + 4]
                // unrec +0x0331: mov edx, dword ptr [eax + edx + 4]
                // unrec +0x0337: mov eax, dword ptr [edx + 0x48]
                // unrec +0x033A: call eax
                // unrec +0x0343: mov ecx, eax
                // unrec +0x0345: call 0xaf3659
                // unrec +0x034A: mov dword ptr [ebp - 0x154], eax
                if (pxBB != NULL) {
                    Asura_Vector_3 xHeadPos = pxBB->CalculateCentre();
                    Asura_Matrix_3x3 xBoneOri;
                    xBoneTransform.ToMatrix(xBoneOri);
                    xHeadPos = xHeadPos * xBoneOri + xBoneTransform.GetTranslation();
                    if (Asura_Maths::RayIntersectsSphere(*Asura_Camera::GetPosition(), xLookDir, xHeadPos, dvs_fSniper2_HeadAimCheckRadius, NULL, false)) {
                        bHeadShot = true;
                    }
                }
                if (!bHeadShot) {
                    Asura_Vector_3 xChestPos;
                    pxTarget->GetChestPosition(xChestPos, false);
                    Asura_Vector_3 xDirectionToTarget = xChestPos - xFirePosition;
                    fTargetRange = xDirectionToTarget.Normalise();
                    // unrec +0x047A: fxch st(1)
                    // unrec +0x047C: fcompi st(1)
                    // unrec +0x047E: fstp st(0)
                    // unrec +0x0480: jbe 0x16cdf4d
                    Asura_Maths::OrientationFromDirection(xFireOrientation, xDirectionToTarget);
                    return fTargetRange;
                }
            }
        }
    }
    return fRange;
} // pdbx: the closing brace's line entry is line 2580
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::CalculateAimPoint is line 2583, but line 2632 is the first free one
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
    fRange = xAimPoint - xStartPos.Magnitude();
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
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::FireShot is line 2619, but line 2667 is the first free one
// match: 0x016CE560
// Sniper2_InventoryWeapon_RangedWeapon::FireShot
void Sniper2_InventoryWeapon_RangedWeapon::FireShot(const Asura_Vector_3 &xShotDirection)
{
    // pdbx: partial lift (487 of 4030 instructions unrecognised)
    float fBulletCamEmptyLungMultiplier;
    float fBaseAdjustedBulletCamScore;
    unsigned int uExitCollisionTypeHash;
    unsigned int uKills;
    unsigned int uHostileKills;
    unsigned int uBestBulletCamBlueprint;
    float fReportedScore;
    unsigned int uDamageType;
    unsigned int uFirstActorKill;
    float fDamageModifier;
    float fBestMinDistanceForBulletCam;
    unsigned int uBulletStartMarker;
    Sniper2_AmmoType *pxAmmo;
    unsigned int uRicochetCollisionTypeHash;
    Sniper2_BulletPathNode axPoints[20];
    unsigned int uOwnerGuid;
    float fImpulseStrength;
    float fFinalBulletCamScore;
    unsigned int uPoints;
    float fDistance;
    float fVelocity;
    const Sniper2_ClientEntity_PhysicalObject *pxParentClient;
    bool bHit;
    unsigned int uShotTicket;
    unsigned int uActorKills;
    unsigned int uKillsAfterFirstBCFatalHit;
    bool bScoped;
    float fPlayerToAIScale;
    bool bIsExplosive;
    bool bCanRicochet;
    float fScoreDifficultyMultiplier;
    Asura_Blueprint *pxDamageBlueprint;
    bool bHasHitEnt;
    bool bIncrementStreak;
    bool bBallistics;
    float fMultiKillMultiplier;
    unsigned int uCollisionTypeHash;
    const Asura_Blueprint *pxAIDiff;
    bool bPenetrate;
    bool bSyncBulletCam;
    float fStrengthLeft;
    float fScore;
    float fAIToPlayerScale;
    bool bHasRicocheted;
    const Sniper2_ClientEntity_Turret *pxTurret;
    static unsigned char ucIgnore;
    float fNextLOSRange;
    Sniper2_EntityDamage_RequestRadial xRadialDamage;
    float fImpactTime;
    unsigned int uHitGuid;
    Sniper2_EntityDamage_ApplyToEnvironment xDamage;
    float fRicochetMaxAngle;
    float fDeflectionStrength;
    bool bHasExitPoint;
    float fRicochetMinAngle;
    float fImpactStrength;
    Sniper2_ClientEntity_Container *pxVictimCont;
    float fMaterialStrength;
    const Sniper2_DetailedLOS_Result *pxDetailedLOS_Result;
    float fMaterialStrengthPerMetre;
    bool bMakeSilent;
    bool bRicochet;
    const Sniper2_ClientEntity_Actor *pxActorVictim;
    Sniper2_ClientEntity_PhysicalObject *pxVictim;
    float fRicochetDamp;
    float fDot;
    float fThickness;
    const Sniper2_DetailedLOS_BoneSurfaceIntersection *pxImpact;
    float fAngle;
    float fChance;
    float fMaxThickness;
    bool bHitSame;
    float fExitStrengthPerMetre;
    float fExitStrength;
    Asura_Vector_3 xRicochet;
    bool bFatalChestShot;
    bool bBulletCamDeath;
    VictimScoreBreakdown &xVictimScoreBreakdown;
    bool bGrenadeKill;
    bool bTankDriverHit;
    unsigned int uVictimBulletCamBlueprintOverride;
    float fDamageAmount;
    bool bGutShot;
    bool bFleshHit;
    float fFinalDamageAmount;
    unsigned int uVictimBulletCamBlueprintHash;
    float fVictimMinDistanceForBulletCam;
    float fScoreForKill;
    float fMinDistanceForBulletCam;
    bool bGrenadeShot;
    bool bKill;
    const Asura_MaterialResponse *pxMaterial;
    const Asura_Blueprint *pxBCBP;
    unsigned int uImpactSurfaceHash;
    bool bHeadShot;
    unsigned int u;
    Sniper2_Inventory_System *pxInventorySystem;
    Sniper2_Inventory_Item *pxItem;
    const Asura_Blueprint *pxBlueprint;
    const Sniper2_GenericProjectileData *pxGPD;
    unsigned int uInventoryHash;
    Asura_Message *pxMessage;
    Sniper2_Message_InventoryItem *pxData;

    float fDistanceToIntersect;
    bool bFatalShot;

    const Asura_Animation *pxAnim;
    const Asura_AnimationAttachment *pxAttach;
    const Asura_Hierarchy_Skin *pxSkin;
    int iMarkerIndex;
    unsigned int uMarkerHash;
    const Sniper2_ClientVehicle_Tank *pxTank;
    const Asura_Blueprint *pxVictimBP;
    const unsigned int uScoreParam;
    const Sniper2_Tag *pxTag;
    float fMovingTargetMultiplier;
    float fRangeMultiplier;

    float fHitLocationMultiplier;
    const Asura_ClientContainerInstance *pxHitMesh;
    const Asura_Container_Blueprint *pxBPCont;
    const Asura_ClientContainerInstance_Collection *pxHitParent;

    const Asura_Physics_Object *pxPhysObj;
    const Sniper2_ServerEntity_PhysicalObject *pxServer;
    const Asura_Collision_Object *pxCollObj;
    bool bHitBefore;
    const Asura_ClientContainerInstance_Health *pxHealth;
    Sniper2_EntityDamage_ApplyExit_ToEntity xNewExitEffect;
    unsigned int uExitSurface;
    const Sniper2_DetailedLOS_BoneSurfaceIntersection *pxExit;
    unsigned int uSoundType;
    Sniper2_EntityDamage_ApplyToEnvironment xExitDamage;
    const Sniper2_ClientEntity_PhysicalObject *pxClientActor;
    Asura_DebugLineRender_LineSet *pxLineSet;
    unsigned int uARGB;
    float fKillStreakMultiplier;
    Sniper2_Player *pxPlayer;

    const Sniper2_ClientEntity_Actor *pxFirstVictim;
    unsigned int uOverrideBlueprint;
    Sniper2_ClientEntity_PhysicalObject *pxClient;
    Sniper2_ClientEntity_Actor *pxActor;
    const Sniper2_ClientEntity_PlayerInfo *pxPlayerToTest;
    const Sniper2_ClientEntity_Actor *pxPlayerActorToTest;
    const Sniper2_ClientEntity_Actor *pxAIActorToTest;
    if (GetParentSystem().IsPlayer()) {
        Sniper2_Rewards_System::HandleEvent(0x1D110663, GetWeaponType());
    }
    if (GetWeaponType() == SNIPER2_WT_RPG) {
        SendCreateProjectileMessage(xShotDirection);
        return;
    }
    uPoints = 0u;
    fStrengthLeft = GetPenetrationStrength();
    fScore = 0.0f;
    Asura_Mem::Set(&g_xOverallScoreBreakdownForLastShot, 0, 140u);
    Asura_Vector_3 xOrigin;
    uBulletStartMarker = GetBulletStartMarker();
    GetShotStartPosition(xOrigin, NULL, false);
    m_pxClientEffectsHandler->GetMuzzleLocation(&axPoints, NULL);
    // unrec +0x0127: mov eax, dword ptr [ebp - 0x2c8]
    // unrec +0x012D: and eax, 0xfffffff8
    // unrec +0x0130: or eax, 1
    // unrec +0x0133: mov dword ptr [ebp - 0x2c8], eax
    uPoints = 1u;
    Asura_Vector_3 xCurrentPos(xOrigin);
    Asura_Vector_3 xCurrentPath(xShotDirection);
    fDistance = 0.0f;
    Asura_LOS_OutputData xLastImpact;
    // unrec +0x0187: push ecx
    // unrec +0x0188: fstp dword ptr [esp]
    // unrec +0x0191: call 0xaf9400
    fVelocity = m_fMuzzleVelocity;
    bScoped = false;
    if (GetParentSystem().IsPlayer()) {
        if (GetParentSystem().GetParentClientActor()) {
            if (GetParentSystem().GetParentClientActor()->GetInputHandler()) {
                if (GetParentSystem().GetParentClientActor()->GetInputHandler()->IsScoped()) {
                    bScoped = true;
                }
            }
        }
        if (!GetWeaponSlot() && bScoped) {
        } else {
        }
        Sniper2_ClientEntity_PhysicalObject::SetPredictiveLOS(xOrigin, m_fMuzzleVelocity, false);
    }
    uOwnerGuid = GetParentSystem().GetOwnerGuid();
    pxParentClient = GetParentSystem().GetParentClient();
    // unrec +0x029D: mov ecx, dword ptr [eax + 4]
    // unrec +0x02A0: mov edx, dword ptr [ecx + 4]
    // unrec +0x02A9: lea ecx, [eax + edx + 4]
    // unrec +0x02AD: call 0xb00be7
    // unrec +0x02B2: movzx ecx, ax
    // unrec +0x02B5: cmp ecx, 0x8018
    // unrec +0x02BB: jne 0x16ce849
    pxTurret = pxParentClient;
    uOwnerGuid = pxTurret->GetOccupierGuid();
    Sniper2_ClientEntity_PhysicalObject::SetLOSIgnoreGuid(uOwnerGuid);
    pxAmmo = GetAmmoTypePtr();
    ASURA_ASSERT(pxAmmo, "weapon has no ammo type - won't work properly");
    uDamageType = 0u;
    uCollisionTypeHash = 0u;
    uRicochetCollisionTypeHash = 0u;
    uExitCollisionTypeHash = 0u;
    fDamageModifier = 1.0f;
    fImpulseStrength = 0.0f;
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
    fScoreDifficultyMultiplier = Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForDifficulty();
    pxAIDiff = Sniper2_Settings::GetDifficultyBPAI();
    fAIToPlayerScale = Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxAIDiff, 0x71E27A9F, 1.0f);
    fPlayerToAIScale = Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxAIDiff, 0x65B3B5D0, 1.0f);
    bIsExplosive = false;
    pxDamageBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x9643CB29, uDamageType);
    if (pxDamageBlueprint != NULL) {
        bIsExplosive = pxDamageBlueprint->GetParameterAsBool(0xE2AF55FB, false);
    }
    bPenetrate = GetParentSystem().IsPlayer();
    if (GetParentSystem().IsPlayer()) {
        bCanRicochet = !GetWeaponSlot();
        bHasRicocheted = false;
        bHasHitEnt = false;
        bIncrementStreak = false;
        bBallistics = GetParentSystem().IsPlayer();
        bHit = false;
        uShotTicket = 0u;
        if (GetParentSystem().IsPlayer()) {
            uShotTicket = Sniper2_MessageBuffer::TakeShotTicket();
        }
        g_xOverallScoreBreakdownForLastShot.uShotTicket = uShotTicket;
        uBestBulletCamBlueprint = 0u;
        fBestMinDistanceForBulletCam = LargeFloat;
        uKills = 0u;
        uActorKills = 0u;
        uFirstActorKill = 999u;
        uKillsAfterFirstBCFatalHit = 0u;
        uHostileKills = 0u;
        if (dvs_bAlwaysSynchroniseMultiplayerBulletCam) {
            bSyncBulletCam = Sniper2_Settings::IsMultiPlayer();
            fNextLOSRange = LargeFloat;
            if (bBallistics) {
                fNextLOSRange = dvs_fShotLOSStep;
            }
            fNextLOSRange = Asura_Maths::Min<float>(fNextLOSRange, GetMaxRange() - fDistance);
            // unrec +0x0662: and ecx, edx
            // unrec +0x0664: push ecx
            // unrec +0x0680: call 0xb0e9c7
            // unrec +0x0685: fadd dword ptr [ebp - 0x358]
            // unrec +0x068B: fstp dword ptr [ebp - 0x358]
            // unrec +0x06A1: lea ecx, [ebp + ecx - 0x2e0]
            // unrec +0x06A8: call 0xae681e
            if (xLastImpact.m_uHitEntity == 0u) {
                if (xLastImpact.m_bHitEnvironment) {
                    if (bIsExplosive) {
                        // unrec +0x073A: push ecx
                        // unrec +0x073B: fstp dword ptr [esp]
                        // unrec +0x076D: call 0xb1aa24
                        uHitGuid = 999u;
                        if (xLastImpact.m_uHitEntity != 0u) {
                            uHitGuid = xLastImpact.m_uHitEntity;
                        }
                        Sniper2_Message_EntityDamage_RequestRadial::Send(xRadialDamage, GetParentSystem().GetOwnerGuid(), 0.0f, 0u);
                        // unrec +0x07EF: push ecx
                        // unrec +0x07F0: fstp dword ptr [esp]
                        // unrec +0x081A: call 0xb0ae85
                        fImpactTime = fDistance / m_fMuzzleVelocity;
                        Sniper2_Message_EntityDamage_ApplyToEnvironment::Send(xDamage, uOwnerGuid, 0u, fImpactTime, uPoints);
                        fStrengthLeft = 0.0f;
                    } else {
                        bHit = true;
                        bRicochet = false;
                        fImpactTime = 0.0f;
                        if (GetParentSystem().IsPlayer() && m_fMuzzleVelocity != 0.0f && !dvs_bInstantHit) {
                            fImpactTime = fDistance / m_fMuzzleVelocity;
                        }
                        Asura_Vector_3 xExitPoint(xCurrentPos);
                        Asura_Vector_3 xExitNormal = (null).operator-();
                        Asura_Vector_3 xExitPath(xCurrentPath);
                        bHasExitPoint = false;
                        fImpactStrength = 0.0f;
                        fMaterialStrength = 20.0f;
                        fMaterialStrengthPerMetre = 100.0f;
                        fRicochetDamp = 1.0f;
                        fRicochetMinAngle = 0.5f;
                        fRicochetMaxAngle = 1.0f;
                        fDeflectionStrength = 0.300000012f;
                        GetSurfaceParametersForBulletImpact_FromMaterial(xLastImpact.m_uMaterialResponseHashID, &fMaterialStrength, &fMaterialStrengthPerMetre, &fRicochetDamp, &fRicochetMinAngle, &fRicochetMaxAngle, &fDeflectionStrength);
                        pxVictim = NULL;
                        pxVictimCont = NULL;
                        pxDetailedLOS_Result = NULL;
                        if (xLastImpact.m_uHitEntity != 0u) {
                            // unrec +0x0A1A: mov ecx, dword ptr [ebp + eax - 0x2c8]
                            // unrec +0x0A21: and ecx, 0xfffffff8
                            // unrec +0x0A24: or ecx, 5
                            // unrec +0x0A30: mov dword ptr [ebp + edx - 0x2c8], ecx
                            if (xLastImpact.m_iHitBoneID != -1) {
                            } else {
                            }
                            // unrec +0x0A6D: mov eax, dword ptr [ebp + ecx - 0x2c8]
                            // unrec +0x0A74: and eax, 0xfffffc07
                            // unrec +0x0A79: or eax, edx
                            // unrec +0x0A84: mov dword ptr [ebp + ecx - 0x2c8], eax
                            // unrec +0x0A9A: mov dword ptr [ebp + eax - 0x2c4], ecx
                            pxVictim = Sniper2_ClientEntity_PhysicalObject::FindEntity(xLastImpact.m_uHitEntity, true);
                            if (pxVictim != NULL) {
                                pxDetailedLOS_Result = pxVictim->GetLastDetailedLOS_Result();
                                if (pxDetailedLOS_Result != NULL) {
                                    if (pxDetailedLOS_Result->m_uFrameStamp != Asura_Timers::GetFrameNumber()) {
                                        pxDetailedLOS_Result = NULL;
                                    }
                                }
                            }
                            pxVictimCont = Sniper2_ClientEntity_Container::FindEntity(xLastImpact.m_uHitEntity);
                        }
                        if (xLastImpact.m_bHitEnvironment) {
                            // unrec +0x0B1E: mov ecx, dword ptr [ebp + eax - 0x2c8]
                            // unrec +0x0B25: and ecx, 0xfffffff8
                            // unrec +0x0B28: or ecx, 2
                            // unrec +0x0B34: mov dword ptr [ebp + edx - 0x2c8], ecx
                            // unrec +0x0B4A: mov dword ptr [ebp + eax - 0x2c4], ecx
                        }
                        Asura_LOS_OutputData xExitImpact;
                        xExitImpact.Reset(dvs_fShotLOSStep);
                        if (bPenetrate) {
                            fDot = (null).operator*(xCurrentPath);
                            if (pxDetailedLOS_Result != NULL) {
                                if (xLastImpact.m_iHitAttachmentID != -1 && m_fMaxHeadshotRange >= 0.0f && fDistance > m_fMaxHeadshotRange) {
                                    bRicochet = true;
                                }
                                if (!bRicochet) {
                                    if (pxDetailedLOS_Result->m_bBoneHit) {
                                        pxImpact = pxDetailedLOS_Result->GetFirstBoneImpact();
                                        if (pxImpact != NULL) {
                                            GetSurfaceParametersForBulletImpact_FromSurface(pxImpact->m_uSurface, &fMaterialStrength, &fMaterialStrengthPerMetre, &fRicochetDamp, &fRicochetMinAngle, &fRicochetMaxAngle, &fDeflectionStrength);
                                        }
                                    }
                                    fThickness = pxDetailedLOS_Result->operator-(xCurrentPos).Magnitude();
                                    fImpactStrength = fMaterialStrengthPerMetre * fThickness + fMaterialStrength;
                                    if (fStrengthLeft > fImpactStrength) {
                                        xExitPoint = pxDetailedLOS_Result->operator+(xCurrentPath * 0.00999999978f);
                                        bHasExitPoint = true;
                                    } else {
                                        fImpactStrength = GetPenetrationStrength();
                                    }
                                }
                            } else {
                                if (bCanRicochet) {
                                    fAngle = Asura_Maths::ArcCosine(-fDot);
                                    if (!dvs_bRubberBullets) {
                                        if (0.0f > fDot && fAngle > fRicochetMaxAngle) {
                                            bRicochet = true;
                                        } else {
                                            if (0.0f > fDot && fAngle > fRicochetMinAngle) {
                                                fChance = (fAngle - fRicochetMinAngle) / (fRicochetMaxAngle - fRicochetMinAngle);
                                                if (fChance > Asura_Random::GetFloat()) {
                                                    bRicochet = true;
                                                }
                                            }
                                        }
                                        if (!bRicochet) {
                                            // unrec +0x0DF6: je 0x16cf3c3
                                            xExitPoint += xCurrentPath * 0.00999999978f;
                                            fImpactStrength = fMaterialStrength;
                                            bHasExitPoint = true;
                                            xExitImpact = xLastImpact;
                                            (null).operator*=(-1.0f);
                                            // unrec +0x0E5E: jmp 0x16cf6c1
                                            if (fMaterialStrength / 2.0f > fStrengthLeft) {
                                                fImpactStrength = GetPenetrationStrength();
                                            } else {
                                                fMaxThickness = dvs_fShotLOSStep;
                                                if (fMaterialStrength > 0.0f) {
                                                    fMaxThickness = Asura_Maths::Min<float>(fMaxThickness, (fStrengthLeft - fMaterialStrength / 2.0f) / (fMaterialStrengthPerMetre / 2.0f));
                                                }
                                                Asura_LOS_InputData xLOSSettings(xCurrentPos + xCurrentPath * 0.00999999978f, xCurrentPath, GetParentSystem().GetOwnerGuid(), fMaxThickness);
                                                xLOSSettings.m_uFlags = xLOSSettings.m_uFlags | 8;
                                                xExitImpact = *Asura_LOS::TestAgainstEverything(&xLOSSettings);
                                                bHitSame = xLastImpact.m_uHitEntity == xExitImpact.m_uHitEntity;
                                                if (!xExitImpact.m_bHitEnvironment && xExitImpact.m_uHitEntity == 0u) {
                                                    fImpactStrength = GetPenetrationStrength();
                                                } else {
                                                    if (bHitSame) {
                                                        // unrec +0x1003: jne 0x16cf585
                                                        // unrec +0x1019: fxch st(1)
                                                        // unrec +0x101B: fcompi st(1)
                                                        // unrec +0x101D: fstp st(0)
                                                        // unrec +0x101F: jbe 0x16cf65c
                                                        fExitStrength = 20.0f;
                                                        fExitStrengthPerMetre = 100.0f;
                                                        GetSurfaceParametersForBulletImpact_FromMaterial(xExitImpact.m_uMaterialResponseHashID, &fExitStrength, &fExitStrengthPerMetre, NULL, NULL, NULL, NULL);
                                                        fImpactStrength = (fMaterialStrength + fExitStrength) / 2.0f + (fMaterialStrengthPerMetre + fExitStrengthPerMetre) * xExitImpact.m_fDistanceToIntersection / 2.0f;
                                                        if (fStrengthLeft > fImpactStrength) {
                                                            xExitPoint += xCurrentPath * xExitImpact.m_fDistanceToIntersection + 0.00999999978f;
                                                            bHasExitPoint = true;
                                                        }
                                                    } else {
                                                        fImpactStrength = xExitImpact.m_fDistanceToIntersection * fMaterialStrengthPerMetre + fMaterialStrength;
                                                        if (fStrengthLeft > fImpactStrength) {
                                                            xExitPoint += xCurrentPath * xExitImpact.m_fDistanceToIntersection - 0.00999999978f;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                        if (bRicochet) {
                                            bHasRicocheted = true;
                                            // unrec +0x1180: mov ecx, dword ptr [ebp + eax - 0x2c8]
                                            // unrec +0x1187: and ecx, 0xfffffff8
                                            // unrec +0x118A: or ecx, 4
                                            // unrec +0x1196: mov dword ptr [ebp + edx - 0x2c8], ecx
                                            // unrec +0x11AA: call 0xb0a4b2
                                            xRicochet *= -fDot * 2.0f;
                                            xRicochet += xCurrentPath;
                                            if (!dvs_bRubberBullets) {
                                                fImpactStrength = -fDot * fRicochetDamp;
                                            }
                                            xExitPath = xRicochet;
                                            xExitPoint -= xCurrentPath * 0.00999999978f;
                                        }
                                        bCanRicochet = false;
                                        pxActorVictim = Sniper2_ClientEntity_Actor::FindEntity(xLastImpact.m_uHitEntity);
                                        bMakeSilent = false;
                                        if (xLastImpact.m_uHitEntity != 0u) {
                                            bHasHitEnt = true;
                                            fDamageAmount = GetDamage() * fDamageModifier;
                                            bFleshHit = true;
                                            if (!bRicochet) {
                                                if (pxDetailedLOS_Result != NULL && !pxDetailedLOS_Result->m_bBoneHit) {
                                                    if (pxActorVictim != NULL) {
                                                        fDamageAmount = 0.0f;
                                                    }
                                                    bFleshHit = false;
                                                }
                                                if (pxVictim != NULL) {
                                                    if (pxVictim->IsPlayer()) {
                                                        if (GetParentSystem().IsAIActor()) {
                                                            fDamageAmount = fDamageAmount * fAIToPlayerScale;
                                                        }
                                                    }
                                                }
                                                if (pxVictim != NULL) {
                                                    if (pxVictim->IsAIActor()) {
                                                        if (GetParentSystem().IsPlayer()) {
                                                            fDamageAmount = fDamageAmount * fPlayerToAIScale;
                                                        }
                                                    }
                                                }
                                                // unrec +0x13CE: fxch st(1)
                                                // unrec +0x13D0: fucompi st(1)
                                                // unrec +0x13D2: fstp st(0)
                                                // unrec +0x13D4: lahf
                                                // unrec +0x13D5: test ah, 0x44
                                                // unrec +0x13D8: jnp 0x16cf965
                                                fDamageAmount = fStrengthLeft / GetPenetrationStrength() * fDamageAmount;
                                                u = 0u;
                                                for (; u < uPoints; u = u + 1) {
                                                    // unrec +0x1437: mov ecx, dword ptr [ebp + eax - 0x2c8]
                                                    // unrec +0x143E: and ecx, 7
                                                    // unrec +0x1441: cmp ecx, 5
                                                    // unrec +0x1444: jne 0x16cf9d0
                                                    // unrec +0x144F: mov ecx, dword ptr [ebp + eax - 0x2c4]
                                                    // unrec +0x1456: cmp ecx, dword ptr [ebp - 0x384]
                                                    // unrec +0x145C: jne 0x16cf9d0
                                                    fDamageAmount = 0.0f;
                                                    break;
                                                }
                                                fScoreForKill = 0.0f;
                                                xVictimScoreBreakdown = Asura_Maths::Min<unsigned int>(0x1E673AC, 3) * 20 + 0x1E6735C;
                                                uVictimBulletCamBlueprintOverride = 0u;
                                                // unrec +0x14C8: lea ecx, [ebp + ecx - 0x2d4]
                                                // unrec +0x14CF: call 0xae681e
                                                bHeadShot = false;
                                                bGutShot = false;
                                                bGrenadeShot = false;
                                                bGrenadeKill = false;
                                                bFatalChestShot = false;
                                                if (pxActorVictim != NULL) {
                                                    if (!GetWeaponSlot() && bScoped) {
                                                        if (GetParentSystem().IsPlayer() && pxDetailedLOS_Result != NULL && pxDetailedLOS_Result->m_iFirstAttachID != -1) {
                                                            pxInventorySystem = pxActorVictim->GetInventorySystem();
                                                            if (pxInventorySystem != NULL) {
                                                                pxItem = pxInventorySystem->GetItemByCriticalAttachID(pxDetailedLOS_Result->m_iFirstAttachID);
                                                                if (pxItem != NULL) {
                                                                    bGrenadeShot = true;
                                                                    // unrec +0x15BE: mov ecx, dword ptr [eax + 4]
                                                                    // unrec +0x15C1: mov edx, dword ptr [ecx + 8]
                                                                    // unrec +0x15CA: lea ecx, [eax + edx + 4]
                                                                    // unrec +0x15CE: call 0xb040d5
                                                                    // unrec +0x15D3: movzx ecx, al
                                                                    // unrec +0x15D6: test ecx, ecx
                                                                    // unrec +0x15D8: jne 0x16cfb90
                                                                    if (!pxActorVictim->IsIncapacitated()) {
                                                                        bGrenadeKill = true;
                                                                        bIncrementStreak = true;
                                                                        fScoreForKill = Sniper2_InventoryWeapon_RangedWeapon::s_fGrenadeShotScore;
                                                                        xVictimScoreBreakdown.fBaseScore = fScoreForKill;
                                                                    }
                                                                    Sniper2_Rewards_System::HandleEvent(0x8E1F9148, Asura_Maths::FloatToInt_Chop(fDistance * 100.0f));
                                                                    Sniper2_Rewards_System::HandleEvent(0x664C29C9, 7);
                                                                    uInventoryHash = pxItem->GetCriticalInventoryItem();
                                                                    pxGPD = Sniper2_GenericProjectileData::GetDataByHash(uInventoryHash, 0x2D6282F8, uInventoryHash);
                                                                    fDamageAmount = 0.0f;
                                                                    fImpactStrength = GetPenetrationStrength();
                                                                    bHasExitPoint = false;
                                                                    Asura_Vector_3 xExplosionPoint(xCurrentPos);
                                                                    if (xLastImpact.m_iHitAttachmentID != pxDetailedLOS_Result->m_iFirstAttachID && uPoints > 0u) {
                                                                        if (uPoints == 1u) {
                                                                        } else {
                                                                            // unrec +0x173B: lea edx, [ebp + ecx - 0x2e0]
                                                                            // unrec +0x1742: mov dword ptr [ebp - 0x1338], edx
                                                                        }
                                                                        Asura_Vector_3 xStartPoint(xOrigin);
                                                                        // unrec +0x177D: lea ecx, [ebp + edx - 0x2e0]
                                                                        // unrec +0x1784: call 0xb18f08
                                                                        // unrec +0x1789: push eax
                                                                        // unrec +0x1790: call 0xae681e
                                                                        xExplosionPoint = xStartPoint + xExplosionPoint * pxDetailedLOS_Result->m_fFirstAttachDist;
                                                                        // unrec +0x17F0: lea ecx, [ebp + ecx - 0x2e0]
                                                                        // unrec +0x17F7: call 0xae681e
                                                                    }
                                                                    // unrec +0x1824: push ecx
                                                                    // unrec +0x1825: fstp dword ptr [esp]
                                                                    // unrec +0x1833: push ecx
                                                                    // unrec +0x1834: fstp dword ptr [esp]
                                                                    // unrec +0x1844: push ecx
                                                                    // unrec +0x1845: fstp dword ptr [esp]
                                                                    // unrec +0x1853: push ecx
                                                                    // unrec +0x1854: fstp dword ptr [esp]
                                                                    // unrec +0x185C: push ecx
                                                                    // unrec +0x185D: fstp dword ptr [esp]
                                                                    // unrec +0x1892: call 0xb1aa24
                                                                    Sniper2_Message_EntityDamage_RequestRadial::Send(xRadialDamage, GetParentSystem().GetOwnerGuid(), fImpactTime, uPoints);
                                                                    // unrec +0x190D: push ecx
                                                                    // unrec +0x190E: fstp dword ptr [esp]
                                                                    // unrec +0x193B: call 0xb0ae85
                                                                    Sniper2_Message_EntityDamage_ApplyToEnvironment::Send(xDamage, uOwnerGuid, 0u, fImpactTime, uPoints);
                                                                    pxMessage = Asura_Network::CreateMessage(32851, 8u, 0, NULL);
                                                                    if (pxMessage != NULL) {
                                                                        pxData = pxMessage->GetData();
                                                                        if (pxData != NULL) {
                                                                            pxData->SetGroupHash(pxItem->GetParentGroup().GetHash());
                                                                            pxData->SetItemHash(pxItem->GetItemBlueprintHash());
                                                                        }
                                                                        // unrec +0x19E4: mov ecx, dword ptr [eax + 4]
                                                                        // unrec +0x19E7: mov edx, dword ptr [ecx + 4]
                                                                        // unrec +0x19F0: lea ecx, [eax + edx + 4]
                                                                        // unrec +0x19F4: call 0xb249d4
                                                                        // unrec +0x19F9: push eax
                                                                        // unrec +0x1A00: call 0xb19c23
                                                                        pxMessage->SetFromGuid(GetParentSystem().GetOwnerGuid());
                                                                        pxMessage->UseGuaranteedDelivery();
                                                                        Sniper2_MessageBuffer::Send(pxMessage, fImpactTime, uPoints);
                                                                    }
                                                                    pxBlueprint = pxItem->GetBlueprint();
                                                                    if (pxBlueprint != NULL) {
                                                                        uVictimBulletCamBlueprintOverride = pxBlueprint->GetParameterAsHash(0x3C3875A6, 0u);
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                    if (GetParentSystem().IsPlayer() && pxDetailedLOS_Result != NULL && !bRicochet) {
                                                        bFatalShot = false;
                                                        const unsigned int uWeaponType = GetWeaponSlot();
                                                        if (m_fMaxHeadshotRange < fDistance) {
                                                            if (0.0f > m_fMaxHeadshotRange) {
                                                                if (!pxDetailedLOS_Result->m_pbBonesHit[10] && !pxDetailedLOS_Result->m_pbBonesHit[9]) {
                                                                } else {
                                                                }
                                                                bHeadShot = true;
                                                            }
                                                            Asura_Vector_3 xShotDir = pxDetailedLOS_Result->operator-(xCurrentPos);
                                                            if (uWeaponType != 0u && uWeaponType != 1u) {
                                                            } else {
                                                            }
                                                            const bool bWeaponIsSniperRifleOrPistol = true;
                                                            if (!bHeadShot && bWeaponIsSniperRifleOrPistol) {
                                                                if (!pxDetailedLOS_Result->m_pbBonesHit[3]) {
                                                                    if (pxDetailedLOS_Result->m_pbBonesHit[4]) {
                                                                        Asura_Vector_3 xChestFatalHitZone;
                                                                        // unrec +0x1C14: mov edx, dword ptr [ecx + 4]
                                                                        // unrec +0x1C17: mov eax, dword ptr [edx + 8]
                                                                        // unrec +0x1C20: lea ecx, [ecx + eax + 4]
                                                                        // unrec +0x1C24: call 0xae371d
                                                                        // unrec +0x1C29: movzx edx, al
                                                                        // unrec +0x1C2C: test edx, edx
                                                                        // unrec +0x1C2E: je 0x16d01c9
                                                                        bFatalChestShot = Asura_Maths::RayIntersectsSphere(xCurrentPos, xShotDir, xChestFatalHitZone, m_fChestKillzoneRadius, &fDistanceToIntersect, false);
                                                                    }
                                                                    if (!pxDetailedLOS_Result->m_pbBonesHit[2]) {
                                                                        if (pxDetailedLOS_Result->m_pbBonesHit[1] && !bFatalChestShot) {
                                                                            Asura_Vector_3 xGutIncapacitateZone;
                                                                            // unrec +0x1CBF: mov edx, dword ptr [ecx + 4]
                                                                            // unrec +0x1CC2: mov eax, dword ptr [edx + 8]
                                                                            // unrec +0x1CCB: lea ecx, [ecx + eax + 4]
                                                                            // unrec +0x1CCF: call 0xae371d
                                                                            // unrec +0x1CD4: movzx edx, al
                                                                            // unrec +0x1CD7: test edx, edx
                                                                            // unrec +0x1CD9: je 0x16d0274
                                                                            bGutShot = Asura_Maths::RayIntersectsSphere(xCurrentPos, xShotDir, xGutIncapacitateZone, m_fGutIncapacitateRadius, &fDistanceToIntersect, false);
                                                                        }
                                                                        if (!bHeadShot && !bFatalChestShot) {
                                                                            if (bGutShot) {
                                                                                fDamageAmount = Sniper2_Compression::GetMaxDamage();
                                                                                bFatalShot = true;
                                                                                if (bHeadShot && bScoped) {
                                                                                    Sniper2_Rewards_System::HandleEvent(0xBD8CB8DA, Asura_Maths::FloatToInt_Chop(fDistance * 100.0f));
                                                                                }
                                                                            }
                                                                            if (!bFatalShot) {
                                                                                fDamageAmount = Sniper2_InventoryWeapon_RangedWeapon::GetDamageResistanceForLocations(pxDetailedLOS_Result, uDamageType) * fDamageAmount;
                                                                            }
                                                                            bTankDriverHit = false;
                                                                            if (pxVictim != NULL) {
                                                                                if (!GetWeaponSlot()) {
                                                                                    if (GetParentSystem().IsPlayer() && xLastImpact.m_iHitAttachmentID != -1) {
                                                                                        // unrec +0x1E07: mov ecx, dword ptr [eax + 4]
                                                                                        // unrec +0x1E0A: mov edx, dword ptr [ecx + 8]
                                                                                        // unrec +0x1E13: mov ecx, dword ptr [eax + 4]
                                                                                        // unrec +0x1E16: mov eax, dword ptr [ecx + 8]
                                                                                        // unrec +0x1E1F: lea ecx, [ecx + eax + 4]
                                                                                        // unrec +0x1E29: mov edx, dword ptr [eax + edx + 4]
                                                                                        // unrec +0x1E2F: mov eax, dword ptr [edx + 0x48]
                                                                                        // unrec +0x1E32: call eax
                                                                                        // unrec +0x1E3B: mov dword ptr [ebp - 0xa00], eax
                                                                                        if (pxAnim != NULL) {
                                                                                            pxAttach = pxAnim->GetAttachmentByID(xLastImpact.m_iHitAttachmentID);
                                                                                            if (pxAttach != NULL) {
                                                                                                iMarkerIndex = pxAttach->GetMarkerPointIndex();
                                                                                                pxSkin = pxAnim->GetSkin(0u);
                                                                                                if (pxSkin != NULL) {
                                                                                                    uMarkerHash = pxSkin->GetMarkerPointHashID(iMarkerIndex);
                                                                                                    if (pxVictim->IsAttachWeakSpot(uMarkerHash)) {
                                                                                                        fImpactStrength = GetPenetrationStrength();
                                                                                                        fDamageAmount = Sniper2_Compression::GetMaxDamage();
                                                                                                        uDamageType = 0x3B20F7B1;
                                                                                                        if (bScoped) {
                                                                                                            uDamageType = 0x6B9A27BA;
                                                                                                        }
                                                                                                        // unrec +0x1F35: mov ecx, dword ptr [eax + 4]
                                                                                                        // unrec +0x1F38: mov edx, dword ptr [ecx + 4]
                                                                                                        // unrec +0x1F41: lea ecx, [eax + edx + 4]
                                                                                                        // unrec +0x1F45: call 0xb00be7
                                                                                                        // unrec +0x1F4A: movzx ecx, ax
                                                                                                        // unrec +0x1F4D: cmp ecx, 0x8017
                                                                                                        // unrec +0x1F53: jne 0x16d04c4
                                                                                                        Sniper2_Rewards_System::HandleEvent(0x1ABE3CFE, 0);
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                        bTankDriverHit = xLastImpact.m_iHitAttachmentID == 0x5841BB6B;
                                                                                        if (bTankDriverHit) {
                                                                                            pxTank = Sniper2_ClientVehicle_Tank::FindEntity(xLastImpact.m_uHitEntity);
                                                                                            if (pxTank != NULL) {
                                                                                                if (pxTank->GetIsDriverKilled()) {
                                                                                                    bTankDriverHit = false;
                                                                                                } else {
                                                                                                    // unrec +0x1FC7: mov ecx, dword ptr [eax + 4]
                                                                                                    // unrec +0x1FCA: mov edx, dword ptr [ecx + 4]
                                                                                                    // unrec +0x1FD3: lea ecx, [eax + edx + 4]
                                                                                                    // unrec +0x1FD7: call 0xaea7fc
                                                                                                    // unrec +0x1FDC: mov dword ptr [ebp - 0xa48], eax
                                                                                                    if (pxBlueprint != NULL) {
                                                                                                        uVictimBulletCamBlueprintOverride = pxBlueprint->GetParameterAsHash(0x5400FEE, 0u);
                                                                                                        fImpactStrength = GetPenetrationStrength();
                                                                                                        bHasExitPoint = false;
                                                                                                    } else {
                                                                                                        bTankDriverHit = false;
                                                                                                    }
                                                                                                }
                                                                                                bBulletCamDeath = false;
                                                                                                bKill = false;
                                                                                                fFinalDamageAmount = Sniper2_EntityDamage_RequestVictim::GetDamageResistanceForEntity(xLastImpact.m_uHitEntity, uDamageType) * fDamageAmount;







                                                                                                if (pxVictim != NULL && pxParentClient != NULL) {
                                                                                                    // unrec +0x2082: mov ecx, dword ptr [eax + 4]
                                                                                                    // unrec +0x2085: mov edx, dword ptr [ecx + 8]
                                                                                                    // unrec +0x208E: lea ecx, [eax + edx + 4]
                                                                                                    // unrec +0x2092: call 0xb040d5
                                                                                                    // unrec +0x2097: movzx ecx, al
                                                                                                    // unrec +0x209A: test ecx, ecx
                                                                                                    // unrec +0x209C: jne 0x16d09c0
                                                                                                    if (!bTankDriverHit) {
                                                                                                        // unrec +0x20B3: mov ecx, dword ptr [eax + 4]
                                                                                                        // unrec +0x20B6: mov edx, dword ptr [ecx + 8]
                                                                                                        // unrec +0x20BF: mov ecx, dword ptr [eax + 4]
                                                                                                        // unrec +0x20C2: mov eax, dword ptr [ecx + 8]
                                                                                                        // unrec +0x20CB: lea ecx, [ecx + eax + 4]
                                                                                                        // unrec +0x20D5: mov edx, dword ptr [eax + edx + 4]
                                                                                                        // unrec +0x20DB: mov eax, dword ptr [edx + 0x40]
                                                                                                        // unrec +0x20DE: call eax
                                                                                                        // unrec +0x20ED: fcompi st(1)
                                                                                                        // unrec +0x20EF: fstp st(0)
                                                                                                        // unrec +0x20F1: jb 0x16d09c0
                                                                                                    }
                                                                                                    if (pxVictim->IsDestructible()) {
                                                                                                        if (pxVictim->GetAllegianceBPHashID() != pxParentClient->GetAllegianceBPHashID()) {
                                                                                                            if (pxActorVictim != NULL) {
                                                                                                                if (!pxActorVictim->IsIncapacitated()) {
                                                                                                                    bKill = true;
                                                                                                                    uKills = uKills + 1;
                                                                                                                    if (uBestBulletCamBlueprint != 0u) {
                                                                                                                        uKillsAfterFirstBCFatalHit = uKillsAfterFirstBCFatalHit + 1;
                                                                                                                    }
                                                                                                                    if (pxVictim->IsHostileToPlayer(true)) {
                                                                                                                        uHostileKills = uHostileKills + 1;
                                                                                                                    }
                                                                                                                    if (GetWeaponSlot() == 1u) {
                                                                                                                        if (IsSilenced()) {
                                                                                                                            bMakeSilent = true;
                                                                                                                        }
                                                                                                                    }
                                                                                                                    // unrec +0x21EE: mov ecx, dword ptr [eax + 4]
                                                                                                                    // unrec +0x21F1: mov edx, dword ptr [ecx + 4]
                                                                                                                    // unrec +0x21FA: lea ecx, [eax + edx + 4]
                                                                                                                    // unrec +0x21FE: call 0xaea7fc
                                                                                                                    // unrec +0x2203: mov dword ptr [ebp - 0xa78], eax
                                                                                                                    if (pxVictimBP != NULL) {
                                                                                                                        // unrec +0x221D: and eax, 0x2105b1d0
                                                                                                                        // unrec +0x2222: add eax, 0x6833e92
                                                                                                                        // unrec +0x2227: mov dword ptr [ebp - 0xa84], eax
                                                                                                                        fScoreForKill = pxVictimBP->GetParameterAsFloat(uScoreParam, 0.0f);
                                                                                                                        xVictimScoreBreakdown.fBaseScore = fScoreForKill;
                                                                                                                    }
                                                                                                                    if (pxActorVictim != NULL) {
                                                                                                                        if (pxActorVictim->IsIncapacitated()) {
                                                                                                                            fScoreForKill = 0.0f;
                                                                                                                            xVictimScoreBreakdown.fBaseScore = fScoreForKill;
                                                                                                                        } else {
                                                                                                                            bIncrementStreak = true;
                                                                                                                        }
                                                                                                                        if (uActorKills == 0u) {
                                                                                                                            uFirstActorKill = xLastImpact.m_uHitEntity;
                                                                                                                        }
                                                                                                                        uActorKills = uActorKills + 1;
                                                                                                                        // unrec +0x22E8: mov ecx, dword ptr [ebp + eax - 0x2c8]
                                                                                                                        // unrec +0x22EF: or ecx, 0x800
                                                                                                                        // unrec +0x22FE: mov dword ptr [ebp + edx - 0x2c8], ecx
                                                                                                                        if (GetParentSystem().IsPlayer() && bScoped) {
                                                                                                                            if (pxActorVictim->GetMovementSpeed() >= SNIPER2_MOVESPEED_MEDIUM) {
                                                                                                                                Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_SNIPEKILLS_MOVING, 1u);
                                                                                                                            }
                                                                                                                            Asura_Hashed_List_It<Sniper2_Tag> xListItr(&Sniper2_Tag::GetList(), true);
                                                                                                                            for (; !xListItr.Done(); xListItr.Next()) {
                                                                                                                                pxTag = xListItr.GetCurrent();
                                                                                                                                xListItr.Next();
                                                                                                                                pxTag->GetGuid();
                                                                                                                                if (pxTag->GetGuid() == xLastImpact.m_uHitEntity) {
                                                                                                                                    pxTag->GetTaggedByBuddy();
                                                                                                                                    // unrec +0x23D1: je 0x16d0941
                                                                                                                                    Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_SNIPEKILLS_COOPTAGGED, 1u);
                                                                                                                                    // unrec +0x23DF: jmp 0x16d094d
                                                                                                                                    Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_SNIPEKILLS_SOLOTAGGED, 1u);
                                                                                                                                    break;
                                                                                                                                }
                                                                                                                            }
                                                                                                                            if (bHasRicocheted && bHeadShot) {
                                                                                                                                Sniper2_Rewards_System::HandleEvent(0x9D869B15, 0);
                                                                                                                            }
                                                                                                                            if (GetParentSystem().GetParentClientActor()) {
                                                                                                                                if (GetParentSystem().GetParentClientActor()->GetSoundMasked()) {
                                                                                                                                    Sniper2_Rewards_System::HandleEvent(0xA9A20669, 0);
                                                                                                                                }
                                                                                                                            }
                                                                                                                        }
                                                                                                                    }
                                                                                                                }
                                                                                                                if (pxParentClient->IsLocalPlayer()) {

                                                                                                                    Sniper2_HUD_ShotScoreTracker::Reset();
                                                                                                                }

                                                                                                                if (bHeadShot) {

                                                                                                                    Sniper2_HUD_ShotScoreTracker::TrackShotLocationShot(Sniper2_HUD_ShotScoreTracker::SL_HEAD);
                                                                                                                } else {
                                                                                                                    if (bGrenadeKill) {

                                                                                                                        Sniper2_HUD_ShotScoreTracker::TrackShotLocationShot(Sniper2_HUD_ShotScoreTracker::SL_GRENADE);
                                                                                                                    } else {
                                                                                                                        if (bFatalChestShot) {

                                                                                                                            Sniper2_HUD_ShotScoreTracker::TrackShotLocationShot(Sniper2_HUD_ShotScoreTracker::SL_VITAL_ORGAN);
                                                                                                                        }
                                                                                                                    }
                                                                                                                }
                                                                                                                if (pxVictim != NULL) {


                                                                                                                    fMovingTargetMultiplier = 1.0f + xShotDirection ^ pxVictim->GetSmoothedVelocity().Magnitude() * Sniper2_InventoryWeapon_RangedWeapon::s_fMovingTargetScore;
                                                                                                                    fScoreForKill = fScoreForKill * fMovingTargetMultiplier;

                                                                                                                    xVictimScoreBreakdown.fMovingTargetMultiplier = fMovingTargetMultiplier;


                                                                                                                    if (pxParentClient->IsLocalPlayer()) {

                                                                                                                        // unrec +0x256A: push ecx
                                                                                                                        // unrec +0x256B: fstp dword ptr [esp]
                                                                                                                        // unrec +0x256E: call 0xb008b3
                                                                                                                    }
                                                                                                                }

                                                                                                                fRangeMultiplier = Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForRange(fDistance);
                                                                                                                fScoreForKill = fScoreForKill * fRangeMultiplier;

                                                                                                                xVictimScoreBreakdown.fRangeMultiplier = fRangeMultiplier;


                                                                                                                if (pxParentClient->IsLocalPlayer()) {

                                                                                                                    const float fFakeDistance = Sniper2_InventoryWeapon_RangedWeapon::GetFakeRange(fDistance);
                                                                                                                    Sniper2_HUD_ShotScoreTracker::TrackDistanceShot(fFakeDistance);
                                                                                                                }



                                                                                                                if (pxActorVictim != NULL && pxDetailedLOS_Result != NULL) {



                                                                                                                    fHitLocationMultiplier = Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForLocations(pxDetailedLOS_Result);
                                                                                                                    fScoreForKill = fScoreForKill * fHitLocationMultiplier;

                                                                                                                    xVictimScoreBreakdown.fHitLocationMultiplier = fHitLocationMultiplier;
                                                                                                                }



                                                                                                                if (fScoreForKill > 0.0f) {

                                                                                                                    fScore = fScore + fScoreForKill;

                                                                                                                    xVictimScoreBreakdown.fFinalScore = fScoreForKill;
                                                                                                                    g_xOverallScoreBreakdownForLastShot.uNumVictims = g_xOverallScoreBreakdownForLastShot.uNumVictims + 1;
                                                                                                                }



                                                                                                                uVictimBulletCamBlueprintHash = 0u;
                                                                                                                if (pxVictim != NULL) {

                                                                                                                    uVictimBulletCamBlueprintHash = pxVictim->GetBulletCamBlueprintHash();
                                                                                                                } else {
                                                                                                                    if (pxVictimCont != NULL) {

                                                                                                                        pxBPCont = NULL;



                                                                                                                        pxHitMesh = pxVictimCont->FindFromUniqueID(xLastImpact.m_iHitAttachmentID);
                                                                                                                        if (pxHitMesh != NULL) {


                                                                                                                            pxHitParent = pxHitMesh->GetParentCollection();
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
                                                                                                                }

                                                                                                                pxBCBP = Asura_Blueprint_System::GetBlueprintByHashID(0x4B4DE38D, uVictimBulletCamBlueprintHash);
                                                                                                                fVictimMinDistanceForBulletCam = LargeFloat;
                                                                                                                if (pxBCBP != NULL) {


                                                                                                                    fVictimMinDistanceForBulletCam = pxBCBP->GetParameterAsFloat(0x6512250D, LargeFloat);
                                                                                                                }

                                                                                                                fMinDistanceForBulletCam = Asura_Maths::Min<float>(fBestMinDistanceForBulletCam, fVictimMinDistanceForBulletCam);






                                                                                                                if (Sniper2_InventoryWeapon_RangedWeapon::s_bEnableBulletCam && !bGutShot) {
                                                                                                                    if (!GetWeaponSlot()) {
                                                                                                                        if (GetParentSystem().IsPlayer() && bScoped && fDistance > fMinDistanceForBulletCam) {
                                                                                                                            // unrec +0x28A1: mov dword ptr [ebp + ecx - 0x2c0], edx
                                                                                                                            // unrec +0x28B1: lea ecx, [ebp + eax - 0x2e0]
                                                                                                                            // unrec +0x28B8: push ecx
                                                                                                                            // unrec +0x28C2: mov ecx, dword ptr [ebp + edx - 0x2c0]
                                                                                                                            // unrec +0x28C9: call 0xae681e
                                                                                                                            if (pxVictim != NULL) {
                                                                                                                                // unrec +0x28DD: mov ecx, dword ptr [eax + 4]
                                                                                                                                // unrec +0x28E0: mov edx, dword ptr [ecx + 8]
                                                                                                                                // unrec +0x28E9: mov ecx, dword ptr [eax + 4]
                                                                                                                                // unrec +0x28EC: mov eax, dword ptr [ecx + 8]
                                                                                                                                // unrec +0x28F5: lea ecx, [ecx + eax + 4]
                                                                                                                                // unrec +0x28FF: mov edx, dword ptr [eax + edx + 4]
                                                                                                                                // unrec +0x2905: mov eax, dword ptr [edx + 4]
                                                                                                                                // unrec +0x2908: call eax
                                                                                                                                // unrec +0x2911: push eax
                                                                                                                                // unrec +0x291B: mov ecx, dword ptr [ebp + ecx - 0x2c0]
                                                                                                                                // unrec +0x2922: call 0xae681e
                                                                                                                            } else {
                                                                                                                                if (pxVictimCont != NULL) {
                                                                                                                                    // unrec +0x2958: mov ecx, dword ptr [ebp + ecx - 0x2c0]
                                                                                                                                    // unrec +0x295F: call 0xae681e
                                                                                                                                }
                                                                                                                            }
                                                                                                                            // unrec +0x296D: mov ecx, dword ptr [ebp + eax - 0x2c0]
                                                                                                                            // unrec +0x297A: mov dword ptr [ecx + 0x1c], edx
                                                                                                                            if (pxDetailedLOS_Result != NULL) {
                                                                                                                                // unrec +0x298F: mov ecx, dword ptr [ebp + eax - 0x2c0]
                                                                                                                                // unrec +0x299F: mov dword ptr [ecx + 0xc], eax
                                                                                                                                // unrec +0x29AB: mov ecx, dword ptr [ebp + eax - 0x2c0]
                                                                                                                                // unrec +0x29BB: mov dword ptr [ecx + 0x10], eax
                                                                                                                                // unrec +0x29CE: mov ecx, dword ptr [ebp + ecx - 0x2c0]
                                                                                                                                // unrec +0x29D5: call 0xaf08ff
                                                                                                                                // unrec +0x29E3: mov ecx, dword ptr [ebp + eax - 0x2c0]
                                                                                                                                // unrec +0x29F3: mov dword ptr [ecx + 0x20], eax
                                                                                                                            }
                                                                                                                            if (bRicochet) {
                                                                                                                            } else {
                                                                                                                            }
                                                                                                                            // unrec +0x2A24: mov ecx, dword ptr [ebp + eax - 0x2c0]
                                                                                                                            // unrec +0x2A31: mov dword ptr [ecx + 0x14], edx
                                                                                                                            // unrec +0x2A3D: mov ecx, dword ptr [ebp + eax - 0x2c0]
                                                                                                                            // unrec +0x2A4A: mov dword ptr [ecx + 0x18], edx
                                                                                                                            if (Sniper2_Settings::IsMultiPlayer() && pxBCBP != NULL) {
                                                                                                                                if (pxBCBP->GetParameterAsBool(0xB93A8DA4, false)) {
                                                                                                                                    bSyncBulletCam = true;
                                                                                                                                }
                                                                                                                            }
                                                                                                                            if (!bKill && !bGrenadeKill) {
                                                                                                                                if (bTankDriverHit && pxVictim != NULL) {
                                                                                                                                    // unrec +0x2AC4: je 0x16d13a6
                                                                                                                                    // unrec +0x2AD3: mov ecx, dword ptr [ebp + eax - 0x2c8]
                                                                                                                                    // unrec +0x2ADA: or ecx, 0x400
                                                                                                                                    // unrec +0x2AE9: mov dword ptr [ebp + edx - 0x2c8], ecx
                                                                                                                                    // unrec +0x2AF9: je 0x16d10fd
                                                                                                                                    u = 0u;
                                                                                                                                    // unrec +0x2B09: jmp 0x16d107a
                                                                                                                                    u = u + 1;
                                                                                                                                    // unrec +0x2B26: jae 0x16d10ea
                                                                                                                                    // unrec +0x2B31: mov ecx, dword ptr [ebp + eax - 0x2c8]
                                                                                                                                    // unrec +0x2B38: shr ecx, 0xa
                                                                                                                                    // unrec +0x2B3B: and ecx, 1
                                                                                                                                    // unrec +0x2B3E: je 0x16d10e8
                                                                                                                                    // unrec +0x2B52: mov edx, dword ptr [ebp + eax - 0x2c4]
                                                                                                                                    // unrec +0x2B59: cmp edx, dword ptr [ebp + ecx - 0x2c4]
                                                                                                                                    // unrec +0x2B60: jne 0x16d10e8
                                                                                                                                    // unrec +0x2B6B: mov ecx, dword ptr [ebp + eax - 0x2c8]
                                                                                                                                    // unrec +0x2B72: and ecx, 0xfffffbff
                                                                                                                                    // unrec +0x2B81: mov dword ptr [ebp + edx - 0x2c8], ecx
                                                                                                                                    // unrec +0x2B88: jmp 0x16d106b
                                                                                                                                    // unrec +0x2B91: jne 0x16d10fd
                                                                                                                                    uBestBulletCamBlueprint = 0u;
                                                                                                                                    const Asura_Vector_3 &xPredictedPos = Sniper2_ClientEntity_PhysicalObject::GetLastPredictiveLOSHitEntityPos();
                                                                                                                                    // unrec +0x2BB8: mov ecx, dword ptr [eax + 4]
                                                                                                                                    // unrec +0x2BBB: mov edx, dword ptr [ecx + 8]
                                                                                                                                    // unrec +0x2BC4: mov ecx, dword ptr [eax + 4]
                                                                                                                                    // unrec +0x2BC7: mov eax, dword ptr [ecx + 8]
                                                                                                                                    // unrec +0x2BD0: lea ecx, [ecx + eax + 4]
                                                                                                                                    // unrec +0x2BDA: mov edx, dword ptr [eax + edx + 4]
                                                                                                                                    // unrec +0x2BE0: mov eax, dword ptr [edx + 4]
                                                                                                                                    // unrec +0x2BE3: call eax
                                                                                                                                    // unrec +0x2BEC: push eax
                                                                                                                                    // unrec +0x2BF3: call 0xb1c581
                                                                                                                                    // unrec +0x2BF8: movzx ecx, al
                                                                                                                                    // unrec +0x2BFB: test ecx, ecx
                                                                                                                                    // unrec +0x2BFD: je 0x16d11c8
                                                                                                                                    // unrec +0x2C06: jne 0x16d11a0
                                                                                                                                    // unrec +0x2C0F: jne 0x16d1184
                                                                                                                                    uBestBulletCamBlueprint = pxVictim->GetBulletCamBlueprintHash();
                                                                                                                                    // unrec +0x2C22: jmp 0x16d1190
                                                                                                                                    uBestBulletCamBlueprint = uVictimBulletCamBlueprintOverride;
                                                                                                                                    fBestMinDistanceForBulletCam = fMinDistanceForBulletCam;
                                                                                                                                    // unrec +0x2C50: mov ecx, dword ptr [ebp + ecx - 0x2c0]
                                                                                                                                    // unrec +0x2C57: call 0xae681e
                                                                                                                                    bBulletCamDeath = true;
                                                                                                                                    // unrec +0x2C63: jmp 0x16d131e
                                                                                                                                    pxPhysObj = pxVictim->GetPhysicsObject();
                                                                                                                                    // unrec +0x2C80: jne 0x16d1211
                                                                                                                                    pxServer = Sniper2_ServerEntity_PhysicalObject::FindEntity(xLastImpact.m_uHitEntity);
                                                                                                                                    // unrec +0x2C9E: je 0x16d1211
                                                                                                                                    pxPhysObj = pxServer->GetPhysicsObject();
                                                                                                                                    // unrec +0x2CB8: je 0x16d131e
                                                                                                                                    pxCollObj = pxPhysObj->GetCollisionObject();
                                                                                                                                    // unrec +0x2CD6: je 0x16d131e



                                                                                                                                    // unrec +0x2D0D: mov eax, dword ptr [edx + 4]
                                                                                                                                    // unrec +0x2D10: mov ecx, dword ptr [eax + 8]
                                                                                                                                    // unrec +0x2D19: mov eax, dword ptr [edx + 4]
                                                                                                                                    // unrec +0x2D1C: mov edx, dword ptr [eax + 8]
                                                                                                                                    // unrec +0x2D25: lea edx, [eax + edx + 4]
                                                                                                                                    // unrec +0x2D2F: mov eax, dword ptr [eax + ecx + 4]
                                                                                                                                    // unrec +0x2D35: mov ecx, edx
                                                                                                                                    // unrec +0x2D37: mov edx, dword ptr [eax + 8]
                                                                                                                                    // unrec +0x2D3A: call edx
                                                                                                                                    // unrec +0x2D43: push eax
                                                                                                                                    // unrec +0x2D4B: call 0xb1dc92
                                                                                                                                    // unrec +0x2D53: movzx ecx, al
                                                                                                                                    // unrec +0x2D56: test ecx, ecx
                                                                                                                                    // unrec +0x2D58: je 0x16d131e
                                                                                                                                    // unrec +0x2D61: jne 0x16d12fb
                                                                                                                                    // unrec +0x2D6A: jne 0x16d12df
                                                                                                                                    uBestBulletCamBlueprint = pxVictim->GetBulletCamBlueprintHash();
                                                                                                                                    // unrec +0x2D7D: jmp 0x16d12eb
                                                                                                                                    uBestBulletCamBlueprint = uVictimBulletCamBlueprintOverride;
                                                                                                                                    fBestMinDistanceForBulletCam = fMinDistanceForBulletCam;
                                                                                                                                    // unrec +0x2DAB: mov ecx, dword ptr [ebp + ecx - 0x2c0]
                                                                                                                                    // unrec +0x2DB2: call 0xae681e
                                                                                                                                    bBulletCamDeath = true;

                                                                                                                                    // unrec +0x2DC8: je 0x16d13a6


                                                                                                                                    // unrec +0x2DD4: je 0x16d13a6

                                                                                                                                    // unrec +0x2DE6: je 0x16d13a6


                                                                                                                                    // unrec +0x2DEE: mov ecx, dword ptr [eax + 4]
                                                                                                                                    // unrec +0x2DF1: mov edx, dword ptr [ecx + 4]
                                                                                                                                    // unrec +0x2DFA: lea ecx, [eax + edx + 4]
                                                                                                                                    // unrec +0x2DFE: call 0xb249d4
                                                                                                                                    // unrec +0x2E03: push eax
                                                                                                                                    // unrec +0x2E04: call 0xb24853
                                                                                                                                    // unrec +0x2E0C: mov dword ptr [ebp - 0xb74], eax
                                                                                                                                    // unrec +0x2E19: je 0x16d13a6
                                                                                                                                    pxTag->GetTaggedByBuddy();
                                                                                                                                    // unrec +0x2E2B: je 0x16d13a6
                                                                                                                                    // unrec +0x2E3D: je 0x16d13a6
                                                                                                                                    bSyncBulletCam = true;
                                                                                                                                }
                                                                                                                                if (pxVictimCont != NULL) {
                                                                                                                                    bHitBefore = false;
                                                                                                                                    u = 0u;
                                                                                                                                    // unrec +0x2E64: jmp 0x16d13d5
                                                                                                                                    u = u + 1;
                                                                                                                                    // unrec +0x2E81: jae 0x16d1428
                                                                                                                                    // unrec +0x2E8C: mov ecx, dword ptr [ebp + eax - 0x2c8]
                                                                                                                                    // unrec +0x2E93: shr ecx, 0xa
                                                                                                                                    // unrec +0x2E96: and ecx, 1
                                                                                                                                    // unrec +0x2E99: je 0x16d1426
                                                                                                                                    // unrec +0x2EAD: mov edx, dword ptr [ebp + eax - 0x2c4]
                                                                                                                                    // unrec +0x2EB4: cmp edx, dword ptr [ebp + ecx - 0x2c4]
                                                                                                                                    // unrec +0x2EBB: jne 0x16d1426
                                                                                                                                    bHitBefore = true;
                                                                                                                                    // unrec +0x2EC4: jmp 0x16d1428
                                                                                                                                    // unrec +0x2EC6: jmp 0x16d13c6
                                                                                                                                    // unrec +0x2ED1: jne 0x16d1501
                                                                                                                                    // unrec +0x2EDE: je 0x16d1501
                                                                                                                                    pxHitMesh = pxVictimCont->FindFromUniqueID(xLastImpact.m_iHitAttachmentID);
                                                                                                                                    // unrec +0x2F03: je 0x16d1501
                                                                                                                                    pxHitParent = pxHitMesh->GetParentCollection();
                                                                                                                                    // unrec +0x2F21: je 0x16d1501
                                                                                                                                    pxHealth = pxHitParent->FindHealth(true);
                                                                                                                                    // unrec +0x2F3D: je 0x16d1501
                                                                                                                                    // unrec +0x2F54: jb 0x16d1501
                                                                                                                                    // unrec +0x2F5D: jne 0x16d14db

                                                                                                                                    uBestBulletCamBlueprint = uVictimBulletCamBlueprintHash;
                                                                                                                                    fBestMinDistanceForBulletCam = fMinDistanceForBulletCam;

                                                                                                                                    // unrec +0x2F84: mov ecx, dword ptr [ebp + eax - 0x2c8]
                                                                                                                                    // unrec +0x2F8B: or ecx, 0x400
                                                                                                                                    // unrec +0x2F9A: mov dword ptr [ebp + edx - 0x2c8], ecx
                                                                                                                                }





                                                                                                                                uImpactSurfaceHash = 0u;


                                                                                                                                pxMaterial = Asura_MaterialResponse_System::GetMaterialByHashID(xLastImpact.m_uMaterialResponseHashID, true);

                                                                                                                                if (pxMaterial != NULL) {

                                                                                                                                    uImpactSurfaceHash = pxMaterial->GetSurfaceTypeHash();
                                                                                                                                }

                                                                                                                                if (uImpactSurfaceHash == 0u) {



                                                                                                                                    // unrec +0x2FEC: jne 0x16d1563





                                                                                                                                }






                                                                                                                                if (!bRicochet && pxDetailedLOS_Result != NULL && pxDetailedLOS_Result->m_bBoneHit && xLastImpact.m_iHitAttachmentID != -1) {



                                                                                                                                    pxImpact = pxDetailedLOS_Result->GetFirstBoneImpact();

                                                                                                                                    // unrec +0x3060: je 0x16d168e













                                                                                                                                    // unrec +0x3096: push ecx
                                                                                                                                    // unrec +0x3097: fstp dword ptr [esp]
                                                                                                                                    // unrec +0x30AA: mov ecx, dword ptr [ebp + eax - 0x2c8]
                                                                                                                                    // unrec +0x30B1: shr ecx, 0xb
                                                                                                                                    // unrec +0x30B4: and ecx, 1
                                                                                                                                    // unrec +0x30B7: push ecx
                                                                                                                                    // unrec +0x30CD: call 0xaf68b3
                                                                                                                                    // unrec +0x30D2: push eax
                                                                                                                                    // unrec +0x30F0: call 0xb102b3
                                                                                                                                    Sniper2_Message_EntityDamage_ApplyExit_ToEntity::Send(xNewExitEffect, uOwnerGuid, xLastImpact.m_uHitEntity, fImpactTime, uPoints);
                                                                                                                                }




















                                                                                                                                if (bRicochet) {
                                                                                                                                } else {
                                                                                                                                }
                                                                                                                                // unrec +0x31B3: mov ecx, dword ptr [ebp + eax - 0x2c8]
                                                                                                                                // unrec +0x31BA: shr ecx, 0xb
                                                                                                                                // unrec +0x31BD: and ecx, 1
                                                                                                                                // unrec +0x31C0: push ecx
                                                                                                                                // unrec +0x31D3: call 0xaf68b3
                                                                                                                                // unrec +0x31D8: push eax
                                                                                                                                // unrec +0x31FA: push ecx
                                                                                                                                // unrec +0x31FB: fstp dword ptr [esp]
                                                                                                                                // unrec +0x322C: call 0xb1ad9e
                                                                                                                                Sniper2_Message_EntityDamage_RequestVictim::Send(xDamage, uOwnerGuid, uOwnerGuid, fImpactTime, true, uPoints);
                                                                                                                                if (bHasExitPoint) {
                                                                                                                                    uExitSurface = uImpactSurfaceHash;
                                                                                                                                    Asura_Vector_3 xExitFXPoint(xExitPoint);
                                                                                                                                    // unrec +0x3297: jne 0x16d1860
                                                                                                                                    // unrec +0x32A0: je 0x16d1860
                                                                                                                                    // unrec +0x32AE: je 0x16d1860
                                                                                                                                    pxExit = pxDetailedLOS_Result->GetLastBoneExit();
                                                                                                                                    // unrec +0x32C8: je 0x16d1860
                                                                                                                                    xExitFXPoint = *pxExit;
                                                                                                                                    xExitNormal = pxExit->m_xNormal;
                                                                                                                                    uExitSurface = pxExit->m_uSurface;










                                                                                                                                    // unrec +0x332D: push ecx
                                                                                                                                    // unrec +0x332E: fstp dword ptr [esp]
                                                                                                                                    // unrec +0x3341: mov ecx, dword ptr [ebp + eax - 0x2c8]
                                                                                                                                    // unrec +0x3348: shr ecx, 0xb
                                                                                                                                    // unrec +0x334B: and ecx, 1
                                                                                                                                    // unrec +0x334E: push ecx
                                                                                                                                    // unrec +0x3361: call 0xaf68b3
                                                                                                                                    // unrec +0x3366: push eax
                                                                                                                                    // unrec +0x3384: call 0xb102b3
                                                                                                                                    Sniper2_Message_EntityDamage_ApplyExit_ToEntity::Send(xNewExitEffect, uOwnerGuid, xLastImpact.m_uHitEntity, fImpactTime, uPoints);
                                                                                                                                    // unrec +0x33BE: jae 0x16d1aa4
                                                                                                                                    uPoints = uPoints + 1;
                                                                                                                                    // unrec +0x33E3: lea ecx, [ebp + ecx - 0x2e0]
                                                                                                                                    // unrec +0x33EA: call 0xae681e
                                                                                                                                    // unrec +0x33F8: mov ecx, dword ptr [ebp + eax - 0x2c8]
                                                                                                                                    // unrec +0x33FF: and ecx, 0xfffffff8
                                                                                                                                    // unrec +0x3402: or ecx, 6
                                                                                                                                    // unrec +0x340E: mov dword ptr [ebp + edx - 0x2c8], ecx
                                                                                                                                    // unrec +0x3424: mov dword ptr [ebp + eax - 0x2c4], ecx
                                                                                                                                    // unrec +0x3432: je 0x16d1a78
                                                                                                                                    // unrec +0x3448: lea ecx, [ebp + ecx - 0x2e0]
                                                                                                                                    // unrec +0x344F: call 0xae681e
                                                                                                                                    pxExit = pxDetailedLOS_Result->GetLastBoneExit();
                                                                                                                                    // unrec +0x346C: je 0x16d1a4a
                                                                                                                                    // unrec +0x3478: je 0x16d19eb
                                                                                                                                    // unrec +0x3489: jmp 0x16d19f5
                                                                                                                                    // unrec +0x34AA: mov edx, dword ptr [ebp + eax - 0x2c8]
                                                                                                                                    // unrec +0x34B1: and edx, 0xfffffc07
                                                                                                                                    // unrec +0x34B7: or edx, ecx
                                                                                                                                    // unrec +0x34C2: mov dword ptr [ebp + eax - 0x2c8], edx
                                                                                                                                    // unrec +0x34DC: lea ecx, [ebp + ecx - 0x2d4]
                                                                                                                                    // unrec +0x34E3: call 0xae681e
                                                                                                                                    // unrec +0x34E8: jmp 0x16d1a76
                                                                                                                                    // unrec +0x34F3: mov ecx, dword ptr [ebp + eax - 0x2c8]
                                                                                                                                    // unrec +0x34FA: and ecx, 0xfffffc07
                                                                                                                                    // unrec +0x3500: or ecx, 0x270
                                                                                                                                    // unrec +0x350F: mov dword ptr [ebp + edx - 0x2c8], ecx
                                                                                                                                    // unrec +0x3516: jmp 0x16d1aa4
                                                                                                                                    // unrec +0x3521: mov ecx, dword ptr [ebp + eax - 0x2c8]
                                                                                                                                    // unrec +0x3528: and ecx, 0xfffffc07
                                                                                                                                    // unrec +0x352E: or ecx, 0x270
                                                                                                                                    // unrec +0x353D: mov dword ptr [ebp + edx - 0x2c8], ecx
                                                                                                                                }
                                                                                                                                if (!bMakeSilent) {
                                                                                                                                    uSoundType = 3u;
                                                                                                                                    // unrec +0x3579: jne 0x16d1ae5
                                                                                                                                    uSoundType = 0x10003;






                                                                                                                                    Axon_Project_System::RegisterSound(uOwnerGuid, &xCurrentPos, uSoundType, dbg_fRicochetSoundRange);
                                                                                                                                }

                                                                                                                                if (xLastImpact.m_bHitEnvironment) {











                                                                                                                                    // unrec +0x35C4: je 0x16d1b34
                                                                                                                                    // unrec +0x35D2: jmp 0x16d1b40
                                                                                                                                    // unrec +0x3617: push ecx
                                                                                                                                    // unrec +0x3618: fstp dword ptr [esp]
                                                                                                                                    // unrec +0x3642: call 0xb0ae85
                                                                                                                                    Sniper2_Message_EntityDamage_ApplyToEnvironment::Send(xDamage, uOwnerGuid, 0u, fImpactTime, uPoints);
                                                                                                                                    // unrec +0x3680: lea ecx, [ebp + ecx - 0x2d4]
                                                                                                                                    // unrec +0x3687: call 0xae681e
                                                                                                                                    // unrec +0x3695: je 0x16d1d32









                                                                                                                                    // unrec +0x36DE: push ecx
                                                                                                                                    // unrec +0x36DF: fstp dword ptr [esp]
                                                                                                                                    // unrec +0x3709: call 0xb0ae85
                                                                                                                                    Sniper2_Message_EntityDamage_ApplyToEnvironment::Send(xExitDamage, uOwnerGuid, 0u, fImpactTime, uPoints);
                                                                                                                                    // unrec +0x373E: jae 0x16d1d27

                                                                                                                                    uPoints = uPoints + 1;
                                                                                                                                    // unrec +0x3763: lea ecx, [ebp + ecx - 0x2e0]
                                                                                                                                    // unrec +0x376A: call 0xae681e
                                                                                                                                    // unrec +0x3778: mov ecx, dword ptr [ebp + eax - 0x2c8]
                                                                                                                                    // unrec +0x377F: and ecx, 0xfffffff8
                                                                                                                                    // unrec +0x3782: or ecx, 3
                                                                                                                                    // unrec +0x378E: mov dword ptr [ebp + edx - 0x2c8], ecx
                                                                                                                                    // unrec +0x37A4: mov dword ptr [ebp + eax - 0x2c4], ecx
                                                                                                                                    // unrec +0x37BB: lea ecx, [ebp + ecx - 0x2d4]
                                                                                                                                    // unrec +0x37C2: call 0xae681e
                                                                                                                                }
                                                                                                                                fDistance = xExitPoint - xCurrentPos.Magnitude() + fDistance;
                                                                                                                                xCurrentPos = xExitPoint;
                                                                                                                                xCurrentPath = xExitPath;

                                                                                                                                if (fImpactStrength > 0.0f) {


                                                                                                                                    // unrec +0x3855: jnp 0x16d1ed0

                                                                                                                                    Asura_Vector_3 xDeflection;
                                                                                                                                    xDeflection.RandomDirection();
                                                                                                                                    // unrec +0x387A: je 0x16d1e0d

                                                                                                                                    // unrec +0x3889: call 0xb02d48
                                                                                                                                    // unrec +0x3890: fcompi st(1)
                                                                                                                                    // unrec +0x3892: fstp st(0)
                                                                                                                                    // unrec +0x3894: jbe 0x16d1e0b
                                                                                                                                    xDeflection *= -1.0f;

                                                                                                                                    // unrec +0x38AB: jmp 0x16d1e3c

                                                                                                                                    // unrec +0x38C5: jbe 0x16d1e3c


                                                                                                                                    xDeflection *= -1.0f;


                                                                                                                                    // unrec +0x38EB: jbe 0x16d1e65


                                                                                                                                    xDeflection.y = xDeflection.y * dvs_fDeflectionUpDamp;

                                                                                                                                    xCurrentPath = xCurrentPath * fStrengthLeft + xDeflection * fImpactStrength * fDeflectionStrength;




                                                                                                                                    fVelocity = Asura_Maths::Max<float>(dvs_fMinBulletVel, fVelocity / fStrengthLeft * (fStrengthLeft - fImpactStrength));


                                                                                                                                    fStrengthLeft = fStrengthLeft - fImpactStrength;
                                                                                                                                }



                                                                                                                                uPoints = uPoints + 1;




                                                                                                                                if (uPoints < 20u) {
                                                                                                                                    // unrec +0x39FC: jne 0x16d1f69
                                                                                                                                    // unrec +0x3A07: jne 0x16d1f94
                                                                                                                                    // unrec +0x3A18: jbe 0x16d1f94
                                                                                                                                    // unrec +0x3A28: fxch st(1)
                                                                                                                                    // unrec +0x3A2A: fcompi st(1)
                                                                                                                                    // unrec +0x3A2C: fstp st(0)
                                                                                                                                    // unrec +0x3A2E: ja 0x16ceb4d
                                                                                                                                }
                                                                                                                                Sniper2_ClientEntity_PhysicalObject::UnsetPredictiveLOS();
                                                                                                                                Sniper2_ClientEntity_PhysicalObject::UnsetLOSIgnoreGuid();
                                                                                                                                if (Sniper2_InventoryWeapon_RangedWeapon::s_iShowFinalBulletPath != 0) {
                                                                                                                                    pxLineSet = Asura_DebugLineRender::CreateTimedLineSet(2048u, Sniper2_InventoryWeapon_RangedWeapon::s_fPathLineLifeTime, 0.5f);
                                                                                                                                    u = 0u;
                                                                                                                                    // unrec +0x3A7C: jmp 0x16d1fed
                                                                                                                                    u = u + 1;
                                                                                                                                    // unrec +0x3A99: jae 0x16d20b9




                                                                                                                                    // unrec +0x3AC5: lea esi, [esi + eax - 0x1000000]
                                                                                                                                    // unrec +0x3ADB: add esi, eax
                                                                                                                                    // unrec +0x3ADD: mov dword ptr [ebp - 0xe2c], esi
                                                                                                                                    // unrec +0x3AEA: jbe 0x16d2083
                                                                                                                                    // unrec +0x3AFF: lea edx, [ebp + ecx - 0x2e0]
                                                                                                                                    // unrec +0x3B06: push edx
                                                                                                                                    // unrec +0x3B10: lea ecx, [ebp + eax - 0x2e0]
                                                                                                                                    // unrec +0x3B17: push ecx
                                                                                                                                    // unrec +0x3B1E: call 0xae194f
                                                                                                                                    // unrec +0x3B41: lea edx, [ebp + ecx - 0x2e0]
                                                                                                                                    // unrec +0x3B48: push edx
                                                                                                                                    // unrec +0x3B4F: call 0xb23d18
                                                                                                                                    // unrec +0x3B54: jmp 0x16d1fde
                                                                                                                                    Asura_Matrix_3x3 xStartOri;
                                                                                                                                    Asura_Vector_3 xStartPos;
                                                                                                                                    pxClientActor = GetParentSystem().GetParentClient();
                                                                                                                                    // unrec +0x3BA3: mov eax, dword ptr [edx + 4]
                                                                                                                                    // unrec +0x3BA6: mov ecx, dword ptr [eax + 8]
                                                                                                                                    // unrec +0x3BAF: lea ecx, [edx + ecx + 4]
                                                                                                                                    // unrec +0x3BB3: call 0xae371d
                                                                                                                                    pxLineSet->AddAxis(xStartPos, xStartOri, 1.0f, 1.0f);
                                                                                                                                }
                                                                                                                                if (GetParentSystem().IsPlayer()) {
                                                                                                                                    // unrec +0x3BFC: je 0x16d217e
                                                                                                                                    Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_SNIPESHOTSFIRED, 1u);
                                                                                                                                    Sniper2_Rewards_System::HandleEvent(0xB4D1595D, uActorKills);
                                                                                                                                    // unrec +0x3C27: jne 0x16d2198

                                                                                                                                    Sniper2_Rewards_System::HandleEvent(0xF2FAF815, 0);
                                                                                                                                }


                                                                                                                                fMultiKillMultiplier = Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForMultiKill(uKills);





                                                                                                                                g_xOverallScoreBreakdownForLastShot.fTotalScoreFromVictims = fScore;


                                                                                                                                fScore = fScore * m_fScoreMultiplier;
                                                                                                                                fKillStreakMultiplier = Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForKillStreak(GetParentSystem().GetStreak());
                                                                                                                                fReportedScore = fScore * fKillStreakMultiplier * fScoreDifficultyMultiplier;


                                                                                                                                g_xOverallScoreBreakdownForLastShot.fDifficultyMultiplier = fScoreDifficultyMultiplier;
                                                                                                                                g_xOverallScoreBreakdownForLastShot.fWeaponMultiplier = m_fScoreMultiplier;
                                                                                                                                g_xOverallScoreBreakdownForLastShot.fKillStreakMultiplier = fKillStreakMultiplier;
                                                                                                                                g_xOverallScoreBreakdownForLastShot.fMultiKillMultiplier = fMultiKillMultiplier;
                                                                                                                                g_xOverallScoreBreakdownForLastShot.fFinalScore = fReportedScore * fMultiKillMultiplier;




                                                                                                                                if (Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_KILL_TALLY) {


                                                                                                                                    // unrec +0x3D26: jg 0x16d228f

                                                                                                                                    bSyncBulletCam = true;
                                                                                                                                }



                                                                                                                                fBaseAdjustedBulletCamScore = fScore * fMultiKillMultiplier;
                                                                                                                                fFinalBulletCamScore = Sniper2_InventoryWeapon_RangedWeapon::AdjustBulletCamScore(fBaseAdjustedBulletCamScore);
                                                                                                                                fBulletCamEmptyLungMultiplier = 1.0f;


                                                                                                                                if (GetParentSystem().GetParentClientActor()) {
                                                                                                                                    // unrec +0x3D9A: je 0x16d2348
                                                                                                                                    // unrec +0x3DBE: je 0x16d2348
                                                                                                                                    fBulletCamEmptyLungMultiplier = Sniper2_InventoryWeapon_RangedWeapon::s_fEmptyLungMultiplier;
                                                                                                                                    fFinalBulletCamScore = fFinalBulletCamScore * fBulletCamEmptyLungMultiplier;
                                                                                                                                }
                                                                                                                                if (uBestBulletCamBlueprint != 0u) {


                                                                                                                                    pxBCBP = Asura_Blueprint_System::GetBlueprintByHashID(0x4B4DE38D, uBestBulletCamBlueprint);
                                                                                                                                    pxPlayer = Sniper2_Game_Core::GetPlayer();

                                                                                                                                    // unrec +0x3E21: je 0x16d2587
                                                                                                                                    // unrec +0x3E2E: je 0x16d2587

                                                                                                                                    g_xOverallScoreBreakdownForLastShot.fBaseAdjustedBulletCamScore = fBaseAdjustedBulletCamScore;
                                                                                                                                    g_xOverallScoreBreakdownForLastShot.fBulletCamEmptyLungMultiplier = fBulletCamEmptyLungMultiplier;
                                                                                                                                    g_xOverallScoreBreakdownForLastShot.fFinalBulletCamScore = fFinalBulletCamScore;
                                                                                                                                    g_xOverallScoreBreakdownForLastShot.fPreviousScoreThreshold = pxPlayer->GetBulletCamThreshold();

                                                                                                                                    g_xOverallScoreBreakdownForLastShot.fBulletCamRecentSequenceMultiplier = pxPlayer->GetCurrentBulletCamScoreMultiplier();


                                                                                                                                    const bool bIgnoreThreshold = pxBCBP->GetParameterAsBool(0x73D1506B, false);

                                                                                                                                    // unrec +0x3EC0: je 0x16d2576

                                                                                                                                    // unrec +0x3ECD: jbe 0x16d247d



                                                                                                                                    pxFirstVictim = Sniper2_ClientEntity_Actor::FindEntity(uFirstActorKill);
                                                                                                                                    // unrec +0x3EEB: je 0x16d247d


                                                                                                                                    uOverrideBlueprint = pxFirstVictim->GetMultikillBulletCamBlueprint(uKillsAfterFirstBCFatalHit + 1);
                                                                                                                                    // unrec +0x3F0F: je 0x16d247d

                                                                                                                                    uBestBulletCamBlueprint = uOverrideBlueprint;




                                                                                                                                    // unrec +0x3F38: je 0x16d2576

                                                                                                                                    // unrec +0x3F5F: je 0x16d2576

                                                                                                                                    pxClientActor = GetParentSystem().GetParentClientActor();
                                                                                                                                    // unrec +0x3F81: je 0x16d2543



                                                                                                                                    pxPlayer->SetBulletCamera(pxClientActor->GetActorCamera(), &axPoints, uPoints, uOwnerGuid, uShotTicket, uBestBulletCamBlueprint, fFinalBulletCamScore, bSyncBulletCam);


                                                                                                                                    Sniper2_HUD_ShotScoreTracker::TrackMultiKillShot(uKills);
                                                                                                                                    // unrec +0x4002: je 0x16d2576

                                                                                                                                    Sniper2_HUD_ShotScoreTracker::QualifyShot(fReportedScore);






                                                                                                                                    g_xOverallScoreBreakdownForLastShot.fNewScoreThreshold = pxPlayer->GetBulletCamThreshold();
                                                                                                                                }



                                                                                                                                if (GetParentSystem().IsPlayer()) {

                                                                                                                                    pxMessage = Asura_Network::CreateMessage(32891, 16u, 0, NULL);
                                                                                                                                    // unrec +0x4061: je 0x16d2647

                                                                                                                                    pxData = pxMessage->GetData();
                                                                                                                                    pxData->m_uShotTicket = uShotTicket;
                                                                                                                                    pxData->m_bIsScoped = bScoped;
                                                                                                                                    pxData->m_fScore = fReportedScore;
                                                                                                                                    pxData->m_uKills = uKills;
                                                                                                                                    pxMessage->UseGuaranteedDelivery();
                                                                                                                                    pxMessage->SetToGuid(uOwnerGuid);

                                                                                                                                    Asura_Network::Send(pxMessage, true, true);
                                                                                                                                }


                                                                                                                                if (bIncrementStreak) {

                                                                                                                                    GetParentSystem().IncrementStreak();
                                                                                                                                }
                                                                                                                                if (!bHasHitEnt) {

                                                                                                                                    GetParentSystem().ResetStreak();
                                                                                                                                }

                                                                                                                                if (m_fHRBoostPerShot >= 0.0f) {

                                                                                                                                    pxClient = GetParentSystem().GetParentClient();
                                                                                                                                    pxActor = GetParentSystem().GetParentClientActor();

                                                                                                                                    // unrec +0x4164: je 0x16d2725

                                                                                                                                    // unrec +0x416C: mov ecx, dword ptr [eax + 4]
                                                                                                                                    // unrec +0x416F: mov edx, dword ptr [ecx + 4]
                                                                                                                                    // unrec +0x4178: lea ecx, [eax + edx + 4]
                                                                                                                                    // unrec +0x417C: call 0xb249d4
                                                                                                                                    // unrec +0x4181: push eax
                                                                                                                                    // unrec +0x4182: call 0xae740d
                                                                                                                                    // unrec +0x418A: mov dword ptr [ebp - 0xf44], eax
                                                                                                                                    // unrec +0x4197: je 0x16d2725
                                                                                                                                    // unrec +0x41A9: je 0x16d2725
                                                                                                                                    pxActor = Sniper2_ClientEntity_Actor::FindEntity(pxTurret->GetOccupierGuid());
                                                                                                                                    // unrec +0x41CC: je 0x16d275c
                                                                                                                                    // unrec +0x41DB: je 0x16d275c
                                                                                                                                    pxActor->GetHeartRateHandler()->BoostHeartRate(m_fHRBoostPerShot);
                                                                                                                                }
                                                                                                                                if (pxAmmo != NULL) {
                                                                                                                                    Sniper2_BulletTrail_Data xTrailData;
                                                                                                                                    xTrailData.m_uPoints = uPoints;
                                                                                                                                    (null).operator=(xShotDirection);
                                                                                                                                    xTrailData.m_uPFXHash = pxAmmo->GetTrailPFXHash();
                                                                                                                                    xTrailData.m_uRicochetPFXHash = pxAmmo->GetTrailRicochetPFXHash();

                                                                                                                                    // unrec +0x4258: je 0x16d285f

                                                                                                                                    // unrec +0x4273: call 0xb1c3dd
                                                                                                                                    // unrec +0x427B: mov dword ptr [ebp - 0x1054], eax


                                                                                                                                    // unrec +0x4288: jne 0x16d282f
                                                                                                                                    // unrec +0x429E: jne 0x16d282f


                                                                                                                                    // unrec +0x42C7: call 0xaf7754



                                                                                                                                    // unrec +0x42D6: je 0x16d2843
                                                                                                                                    // unrec +0x42E1: jne 0x16d285f
                                                                                                                                    Sniper2_EntityDamage_Message_Trail::Send(xTrailData, uOwnerGuid, 0.0f);




                                                                                                                                    Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_PlayerInfo> xPlayerIt(Sniper2_ClientEntity_PlayerInfo::GetList(), true);
                                                                                                                                    // unrec +0x4312: jmp 0x16d287f
                                                                                                                                    xPlayerIt.Next();
                                                                                                                                    // unrec +0x432F: jne 0x16d2910
                                                                                                                                    pxPlayerToTest = xPlayerIt.GetCurrent();

                                                                                                                                    // unrec +0x4349: je 0x16d290b
                                                                                                                                    // unrec +0x4369: je 0x16d290b
                                                                                                                                    pxPlayerActorToTest = Sniper2_ClientEntity_Actor::FindEntity(pxPlayerToTest->GetPuppetGuid());

                                                                                                                                    // unrec +0x438C: je 0x16d290b

                                                                                                                                    CheckAndHandleWhizzBy(pxPlayerActorToTest, &axPoints, uPoints);


                                                                                                                                    // unrec +0x43AB: jmp 0x16d2874


                                                                                                                                    Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_Actor> xAIActorIt(Sniper2_ClientEntity_Actor::GetList(), true);
                                                                                                                                    // unrec +0x43C3: jmp 0x16d2930
                                                                                                                                    xAIActorIt.Next();
                                                                                                                                    // unrec +0x43E0: jne 0x16d2a21
                                                                                                                                    pxAIActorToTest = xAIActorIt.GetCurrent();





                                                                                                                                    // unrec +0x43FE: je 0x16d2a1c
                                                                                                                                    // unrec +0x440A: mov ecx, dword ptr [eax + 4]
                                                                                                                                    // unrec +0x440D: mov edx, dword ptr [ecx + 4]
                                                                                                                                    // unrec +0x4416: lea ecx, [eax + edx + 4]
                                                                                                                                    // unrec +0x441A: call 0xae9578
                                                                                                                                    // unrec +0x441F: movzx ecx, al
                                                                                                                                    // unrec +0x4422: test ecx, ecx
                                                                                                                                    // unrec +0x4424: je 0x16d2a1c
                                                                                                                                    // unrec +0x444B: je 0x16d2a1c
                                                                                                                                    // unrec +0x4453: mov ecx, dword ptr [eax + 4]
                                                                                                                                    // unrec +0x4456: mov edx, dword ptr [ecx + 4]
                                                                                                                                    // unrec +0x445F: lea ecx, [eax + edx + 4]
                                                                                                                                    // unrec +0x4463: call 0xb249d4
                                                                                                                                    // unrec +0x4468: mov esi, eax
                                                                                                                                    // unrec +0x4479: cmp esi, eax
                                                                                                                                    // unrec +0x447B: je 0x16d2a1c
                                                                                                                                    // unrec +0x4483: mov ecx, dword ptr [eax + 4]
                                                                                                                                    // unrec +0x4486: mov edx, dword ptr [ecx + 8]
                                                                                                                                    // unrec +0x448F: lea ecx, [eax + edx + 4]
                                                                                                                                    // unrec +0x4493: call 0xb040d5
                                                                                                                                    // unrec +0x4498: movzx ecx, al
                                                                                                                                    // unrec +0x449B: test ecx, ecx
                                                                                                                                    // unrec +0x449D: jne 0x16d2a1c
                                                                                                                                    CheckAndHandleWhizzBy(pxAIActorToTest, &axPoints, uPoints);
                                                                                                                                    // unrec +0x44BC: jmp 0x16d2925
                                                                                                                                }
                                                                                                                            }
                                                                                                                        }
                                                                                                                    }
                                                                                                                }
                                                                                                            }
                                                                                                        }
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 4311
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
            }
            fParametric = fRange - fLowerRange;
            fParametric = fParametric / (Sniper2_InventoryWeapon_RangedWeapon::s_afScoreRanges[u] - fLowerRange);
            fLowerMultiplier = 1.0f;
            if (u > 0u) {
                // unrec +0x00CA: movss xmm0, dword ptr [eax*4 + 0x1a38e28]
                // unrec +0x00D3: movss dword ptr [ebp - 0x38], xmm0
            }
            fMultiplier = (Sniper2_InventoryWeapon_RangedWeapon::s_afScoreRangeMultipliers[u] - fLowerMultiplier) * fParametric;
            fMultiplier = fMultiplier + fLowerMultiplier;
            break;
        }
    }
    return fMultiplier;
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
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForMultiKill is line 4426, but line 4486 is the first free one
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
    uStreak = Asura_Maths::Min<unsigned int>(uStreak, Sniper2_InventoryWeapon_RangedWeapon::s_uMaximumKillStreakForScore);
    return 1.0f + uStreak * Sniper2_InventoryWeapon_RangedWeapon::s_fKillStreakMultiplier;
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
    fScoreDifficultyMultiplier = Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxWeaponDiff, 0x97E32DD3, 1.0f) * fScoreDifficultyMultiplier;
    pxTacticalDiff = Sniper2_Settings::GetDifficultyBPTactical();
    fScoreDifficultyMultiplier = Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxTacticalDiff, 0x97E32DD3, 1.0f) * fScoreDifficultyMultiplier;
    return fScoreDifficultyMultiplier;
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
// match: 0x016D5460
// Sniper2_InventoryWeapon_RangedWeapon::CheckAndHandleWhizzBy
void Sniper2_InventoryWeapon_RangedWeapon::CheckAndHandleWhizzBy(const Sniper2_ClientEntity_Actor *pxActorToCheck, const Sniper2_BulletPathNode *pxPoints, const unsigned int uPoints)
{
    // pdbx: partial lift (16 of 261 instructions unrecognised)

    float fNearest;
    bool bWasHit;
    unsigned int u;
    float fProportion;
    float fDistanceToLine;

    Asura_Message *pxMessage;
    Sniper2_Message_Near_Miss_Message *pxData;
    if (pxActorToCheck != NULL) {
        Asura_Vector_3 xHeadPos;
        pxActorToCheck->GetEyesPosition(xHeadPos, true);
        fNearest = LargeFloat;
        bWasHit = false;
        Asura_Vector_3 xNearPos(Asura_Maths::ZeroVector3);
        Asura_Vector_3 xMassagedNearPos(Asura_Maths::ZeroVector3);
        u = 1u;
        for (; u < uPoints; u = u + 1) {
            // unrec +0x0095: mov edx, dword ptr [ecx + eax + 0x18]
            // unrec +0x0099: and edx, 7
            // unrec +0x009C: cmp edx, 5
            // unrec +0x009F: jne 0x16d552e
            // unrec +0x00AA: mov ecx, dword ptr [eax + 4]
            // unrec +0x00AD: mov edx, dword ptr [ecx + 4]
            // unrec +0x00B3: lea ecx, [eax + edx + 4]
            // unrec +0x00B7: call 0xb249d4
            // unrec +0x00BF: cmp dword ptr [ecx + esi + 0x1c], eax
            // unrec +0x00C3: jne 0x16d552e
            bWasHit = true;
            break;
            fProportion = Sniper2_Maths::GetClosestPointOnLine((u - 1) * 36 + pxPoints, u * 36 + pxPoints, xHeadPos);
            Asura_Vector_3 xPointOnLine;
            Sniper2_Maths::GetPositionFromLineAndParameter((u - 1) * 36 + pxPoints, u * 36 + pxPoints, fProportion, xPointOnLine);
            Asura_Vector_3 xMassagedPointOnLine(xPointOnLine);
            if (pxActorToCheck->IsAIActor()) {
                Asura_Vector_3 xPointOnLineAtEyeHeight(xPointOnLine.x, xHeadPos.y, xPointOnLine.z);
                const float fDistanceFromEyesSq = xPointOnLineAtEyeHeight - xHeadPos.MagnitudeSquared();
                if (dbg_fWhizzbyMagSqFromEyesForMassage > fDistanceFromEyesSq) {
                    if (0.5f > fProportion) {
                        Sniper2_Maths::GetPositionFromLineAndParameter((u - 1) * 36 + pxPoints, u * 36 + pxPoints, fProportion + dbg_fLineSegmentProportionModifier, xMassagedPointOnLine);
                    } else {
                        Sniper2_Maths::GetPositionFromLineAndParameter((u - 1) * 36 + pxPoints, u * 36 + pxPoints, fProportion - dbg_fLineSegmentProportionModifier, xMassagedPointOnLine);
                    }
                }
                xMassagedPointOnLine.y = xHeadPos.y;
            }
            fDistanceToLine = xPointOnLine - xHeadPos.Magnitude();
            if (fNearest > fDistanceToLine) {
                fNearest = fDistanceToLine;
                xNearPos = xPointOnLine;
                xMassagedNearPos = xMassagedPointOnLine;
            }
        }
        if (pxActorToCheck->IsAIActor()) {
        } else {
        }
        const float fWhizzByRadius = m_fWhizzByRadius;
        if (!bWasHit && fWhizzByRadius > fNearest) {
            pxMessage = Asura_Network::CreateMessage(32872, 28u, 0, NULL);
            if (pxMessage != NULL) {
                pxData = pxMessage->GetData();
                pxData->m_uSoundEventHash = m_pxClientEffectsHandler->GetClientData()->m_uBulletBySoundHash;
                m_pxClientEffectsHandler->GetClientData();
                pxData->m_fVolume = 1.0f;
                pxData->m_bUsePosition = true;
                pxData->m_xPosition = xMassagedNearPos;
                pxData->m_uShooter = GetParentSystem().GetOwnerGuid();
                pxMessage->SetFromGuid(pxData->m_uShooter);
                // unrec +0x03CB: mov ecx, dword ptr [eax + 4]
                // unrec +0x03CE: mov edx, dword ptr [ecx + 4]
                // unrec +0x03D4: lea ecx, [eax + edx + 4]
                // unrec +0x03D8: call 0xb249d4
                // unrec +0x03DD: push eax
                // unrec +0x03E4: call 0xb19c23
                pxMessage->UseGuaranteedDelivery();
                Asura_Network::Send(pxMessage, true, true);
            }
        }
    }
} // pdbx: the closing brace's line entry is line 4572
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::FindBulletImpact is line 4580, but line 4637 is the first free one
// match: 0x016D5AC0
// Sniper2_InventoryWeapon_RangedWeapon::FindBulletImpact
float Sniper2_InventoryWeapon_RangedWeapon::FindBulletImpact(Asura_Vector_3 &xPos, Asura_Vector_3 &xDirection, float fMaxRange, float *pfVelocity, Asura_LOS_OutputData *pxLastImpact, bool bPerformLOS) const
{
    float fDistance;
    bool bWind;
    float fTime;
    const Asura_Blueprint *pxWeaponDiff;
    Sniper2_AmmoType *pxAmmo;
    bool bGravity;
    float fWindDP;
    float fDrift;
    float fWindSpeed;
    float fDriftDueToWind;
    float fBulletGravity;
    const Asura_LOS_OutputData *pxImpact;
    float fProportion;
    Asura_Vector_3 xLOSVector(xDirection);
    Asura_Vector_3 xInitVelocity(Asura_Maths::ZeroVector3);
    Asura_Vector_3 xTargetVelocity(Asura_Maths::ZeroVector3);
    if (pfVelocity != NULL) {
        fTime = fMaxRange / *pfVelocity;
        xInitVelocity = xDirection * *pfVelocity;
        xTargetVelocity = xInitVelocity;
        pxAmmo = GetAmmoTypePtr();
        pxWeaponDiff = Sniper2_Settings::GetDifficultyBPWeapon();
        bWind = Sniper2_Blueprint_Helpers::GetParameterAsBool(pxWeaponDiff, 0x8837EEB1, true);
        if (bWind) {
            Asura_Vector_3 xWindVelocity(Sniper2_ClientEntity_Affector_Wind::GetVelocity());
            fWindSpeed = xWindVelocity.Normalise();
            fDrift = 1.0f;
            if (pxAmmo != NULL) {
                fDrift = pxAmmo->GetWindDrift();
            }
            fDriftDueToWind = fWindSpeed * fDrift;
            Asura_Matrix_3x3 xOri;
            Asura_Maths::OrientationFromDirection(xOri, xDirection);
            Asura_Vector_3 xRight(xOri.e11, xOri.e21, xOri.e31);
            fWindDP = xRight * xWindVelocity;
            xTargetVelocity += xRight * fDriftDueToWind * fWindDP * fTime;
        }
        bGravity = Sniper2_Blueprint_Helpers::GetParameterAsBool(pxWeaponDiff, 0xA5344705, true);
        if (bGravity) {
            fBulletGravity = 10.0f;
            if (pxAmmo != NULL) {
                fBulletGravity = pxAmmo->GetBulletGravity();
            }
            xTargetVelocity.y = fBulletGravity * fTime + xTargetVelocity.y;
        }
        xLOSVector = xInitVelocity + xTargetVelocity * 0.5f;
    }
    fDistance = fMaxRange;
    if (bPerformLOS) {
        Asura_LOS_InputData xLOSSettings(xPos, xLOSVector, GetParentSystem().GetOwnerGuid(), fMaxRange);
        pxImpact = Asura_LOS::TestAgainstEverything(&xLOSSettings);
        fDistance = pxImpact->m_fDistanceToIntersection;
        if (pxLastImpact != NULL) {
            pxLastImpact->operator=(*pxImpact);
        }
    } else {
        if (pxLastImpact != NULL) {
            pxLastImpact->Reset(fMaxRange);
        }
    }
    if (pfVelocity != NULL) {
        fProportion = fDistance / fMaxRange;
        xDirection = xTargetVelocity * fProportion + xInitVelocity * 1.0f - fProportion;
        *pfVelocity = xDirection.Normalise();
    }
    xPos += xLOSVector * fDistance;
    return fDistance;
} // pdbx: the closing brace's line entry is line 4679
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
// match: 0x016D6260
// Sniper2_InventoryWeapon_RangedWeapon::UpdatePlayerAimData
void Sniper2_InventoryWeapon_RangedWeapon::UpdatePlayerAimData()
{
    // pdbx: partial lift (18 of 176 instructions unrecognised)
    Sniper2_ClientEntity_Actor *pxClientActor;
    Sniper2_Actor_InputHandler *pxInputHandler;
    float fShotDistance;
    float fVelocity;
    float fNextLOSRange;
    Asura_LOS_InputData xLOSInput;
    const Asura_LOS_OutputData *pxLOSOutput;
    pxClientActor = GetParentSystem().GetParentClientActor();
    pxInputHandler = pxClientActor->GetInputHandler();
    if (pxInputHandler != NULL) {
        Asura_Vector_3 xReticleDir;
        Asura_Camera::GetForwardVector(xReticleDir, false);
        Asura_Vector_3 xReticleStart(*Asura_Camera::GetPosition());
        fShotDistance = 0.0f;
        if (pxInputHandler->IsScoped()) {
            Asura_Vector_3 xCurrentPos(xReticleStart);
            Asura_Vector_3 xCurrentPath(xReticleDir);
            fVelocity = m_fMuzzleVelocity;
            Asura_LOS_OutputData xLastImpact;
            // unrec +0x00CC: push ecx
            // unrec +0x00CD: fstp dword ptr [esp]
            // unrec +0x00D6: call 0xaf9400
            // unrec +0x00E6: fxch st(1)
            // unrec +0x00E8: fcompi st(1)
            // unrec +0x00EA: fstp st(0)
            // unrec +0x00EC: jbe 0x16d63c2
            while (!xLastImpact.m_bHitEnvironment && xLastImpact.m_uHitEntity == 0u) {
                fNextLOSRange = Asura_Maths::Min<float>(dvs_fShotLOSStep, GetMaxRange() - fShotDistance);
                fShotDistance = FindBulletImpact(xCurrentPos, xCurrentPath, fNextLOSRange, &fVelocity, &xLastImpact, true) + fShotDistance;
            }
            m_xFirstImpact = xCurrentPos;
        }
        if (!pxInputHandler->IsScoped()) {
            if (pxInputHandler->LookingThroughBins()) {
                if (pxClientActor->GetFocusHistory().HistoryCanBeUpdated()) {
                    if (!pxClientActor->GetFocusHistory().GetFocusFromReticleThisFrame()) {
                        if (fShotDistance > 0.0f) {
                            // unrec +0x01DF: fxch st(1)
                            // unrec +0x01E1: fcompi st(1)
                            // unrec +0x01E3: fstp st(0)
                            // unrec +0x01E5: jbe 0x16d645d
                            pxClientActor->GetFocusHistory().AddValueToFocusHistory(fShotDistance);
                        }
                    } else {
                        // unrec +0x020A: push ecx
                        // unrec +0x020B: fstp dword ptr [esp]
                        // unrec +0x022C: call 0xaf40d6
                        xLOSInput.m_uFlags = xLOSInput.m_uFlags | 2;
                        pxLOSOutput = Asura_LOS::TestAgainstEverything(&xLOSInput);
                        // unrec +0x0265: fxch st(1)
                        // unrec +0x0267: fcompi st(1)
                        // unrec +0x0269: fstp st(0)
                        // unrec +0x026B: jbe 0x16d64e8
                        pxClientActor->GetFocusHistory().AddValueToFocusHistory(pxLOSOutput->m_fDistanceToIntersection);
                    }
                    pxClientActor->GetFocusHistory().ToggleFocusFromReticle();
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 4789
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetShotStartPosition is line 4792, but line 4812 is the first free one
// match: 0x016D6A20
// Sniper2_InventoryWeapon_RangedWeapon::GetShotStartPosition
void Sniper2_InventoryWeapon_RangedWeapon::GetShotStartPosition(Asura_Vector_3 &xStartPos, Asura_Matrix_3x3 *pxStartOri, bool bForceGun) const
{
    // pdbx: partial lift (39 of 182 instructions unrecognised)
    unsigned int uMarkerPoint;
    const Sniper2_ClientEntity_PhysicalObject *pxClientActor;
    static unsigned char ucIgnore;

    uMarkerPoint = GetBulletStartMarker();
    if (uMarkerPoint == 0u) {
        xStartPos = *Asura_Camera::GetPosition();
        if (pxStartOri != NULL) {
            pxStartOri->operator=(*Asura_Camera::GetOrientation());
        }
        return;
    }
    pxClientActor = GetParentSystem().GetParentClient();
    if (pxClientActor != NULL) {
        // unrec +0x008C: mov ecx, dword ptr [eax + 4]
        // unrec +0x008F: mov edx, dword ptr [ecx + 8]
        // unrec +0x0095: lea ecx, [eax + edx + 4]
        // unrec +0x0099: call 0xae371d
        // unrec +0x009E: movzx ecx, al
        // unrec +0x00A1: test ecx, ecx
        // unrec +0x00A3: jne 0x16d6bbe
        AsuraAssert_CheckForInitialise();
        if (ucIgnore != g_ucAssertIgnoreCounter && (1 & 1) != 0) {
            const bool bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\inventory\\items\\weapons\\sniper2_inventoryweapon_rangedweapon.cpp", 4792 + 17, "false", &ucIgnore);
            if (bSetupOK) {
                // unrec +0x00F7: mov ecx, dword ptr [eax + 4]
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
        }
        // unrec +0x012D: mov ecx, dword ptr [eax + 4]
        // unrec +0x0130: mov edx, dword ptr [ecx + 8]
        // unrec +0x0136: mov ecx, dword ptr [eax + 4]
        // unrec +0x0139: mov eax, dword ptr [ecx + 8]
        // unrec +0x013F: lea ecx, [ecx + eax + 4]
        // unrec +0x0146: mov edx, dword ptr [eax + edx + 4]
        // unrec +0x014C: mov eax, dword ptr [edx + 4]
        // unrec +0x014F: call eax
        // unrec +0x0158: push eax
        // unrec +0x015C: call 0xae681e
        if (pxStartOri != NULL) {
            // unrec +0x016A: mov ecx, dword ptr [eax + 4]
            // unrec +0x016D: mov edx, dword ptr [ecx + 8]
            // unrec +0x0173: mov ecx, dword ptr [eax + 4]
            // unrec +0x0176: mov eax, dword ptr [ecx + 8]
            // unrec +0x017C: lea ecx, [ecx + eax + 4]
            // unrec +0x0183: mov edx, dword ptr [eax + edx + 4]
            // unrec +0x0189: mov eax, dword ptr [edx + 8]
            // unrec +0x018C: call eax
            // unrec +0x0195: push eax
            // unrec +0x0199: call 0xae07bb
        }
        if (!bForceGun) {
            if (GetParentSystem().IsPlayer()) {
                if (GetWeaponType() != SNIPER2_WT_RPG) {
                    if (GetWeaponType() != SNIPER2_WT_MG) {
                        xStartPos -= *Asura_Camera::GetPosition();
                        xStartPos = Asura_Camera::GetOrientation()->ApplyTranspose(xStartPos);
                        xStartPos.x = (1.0f - dvs_fSniper2_PlayerShotFromCameraParametric) * xStartPos.x;
                        xStartPos.y = (1.0f - dvs_fSniper2_PlayerShotFromCameraParametric) * xStartPos.y;
                        xStartPos = Asura_Camera::GetPosition()->operator+(xStartPos * *Asura_Camera::GetOrientation());
                        if (pxStartOri != NULL) {
                            pxStartOri->operator=(*Asura_Camera::GetOrientation());
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 4832
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetSurfaceParametersForBulletImpact_FromMaterial is line 4841, but line 4897 is the first free one
// match: 0x016D6D80
// Sniper2_InventoryWeapon_RangedWeapon::GetSurfaceParametersForBulletImpact_FromMaterial
void Sniper2_InventoryWeapon_RangedWeapon::GetSurfaceParametersForBulletImpact_FromMaterial(unsigned int uMaterialID, float *pfPenetrationStrength, float *pfPenetrationStrengthPerMetre, float *pfRicochetDampen, float *pfRicochetMinAngle, float *pfRicochetMaxAngle, float *pfDeflectionStrength)
{
    const Asura_MaterialResponse *pxMaterial;
    unsigned int uSurfaceTypeID;
    pxMaterial = Asura_MaterialResponse_System::GetMaterialByHashID(uMaterialID, true);
    uSurfaceTypeID = 0u;
    if (pxMaterial != NULL) {
        uSurfaceTypeID = pxMaterial->GetSurfaceTypeHash();
        GetSurfaceParametersForBulletImpact_FromSurface(uSurfaceTypeID, pfPenetrationStrength, pfPenetrationStrengthPerMetre, pfRicochetDampen, pfRicochetMinAngle, pfRicochetMaxAngle, pfDeflectionStrength);
    }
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
        pxData = pxMessage->GetData();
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
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::ShouldAllowReload is line 4959, but line 5010 is the first free one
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
// match: 0x016D75C0
// Sniper2_InventoryWeapon_RangedWeapon::ProcessPlayerInput
void Sniper2_InventoryWeapon_RangedWeapon::ProcessPlayerInput(const Sniper2_ClientEntity_Actor &xActor)
{
    // pdbx: partial lift (25 of 426 instructions unrecognised)

    const Sniper2_Actor_InputHandler *pxInputHandler;
    bool bNoShootingAllowed;

    const Sniper2_Actor_Camera *pxCamera;
    bool bAllowReload;
    float fChamberDuration;
    bool bIdle;
    pxInputHandler = xActor.GetInputHandler();
    if (pxInputHandler == NULL) {
        return;
    }
    // unrec +0x0045: fxch st(1)
    // unrec +0x0047: fcompi st(1)
    // unrec +0x0049: fstp st(0)
    // unrec +0x004B: jbe 0x16d7628
    m_bAttackHeld = !pxInputHandler->GetFireControlConsumed();
    // unrec +0x008D: fxch st(1)
    // unrec +0x008F: fcompi st(1)
    // unrec +0x0091: fstp st(0)
    // unrec +0x0093: jbe 0x16d766d
    const bool bAttackTap = !pxInputHandler->GetFireControlConsumed();
    // unrec +0x00C9: fxch st(1)
    // unrec +0x00CB: fcompi st(1)
    // unrec +0x00CD: fstp st(0)
    // unrec +0x00CF: jbe 0x16d769a
    // unrec +0x00D8: jmp 0x16d76a1
    const bool bReload = false;
    Asura_Vector_3 xVel;
    // unrec +0x00FB: mov edx, dword ptr [ecx + 4]
    // unrec +0x00FE: mov eax, dword ptr [edx + 8]
    // unrec +0x0104: mov edx, dword ptr [ecx + 4]
    // unrec +0x0107: mov ecx, dword ptr [edx + 8]
    // unrec +0x010D: lea ecx, [edx + ecx + 4]
    // unrec +0x0114: mov eax, dword ptr [edx + eax + 4]
    // unrec +0x0118: mov edx, dword ptr [eax + 0xc]
    // unrec +0x011B: call edx
    if (xActor.IsMoveInProgress()) {
        if (xActor.DoesMoveAllowWeaponUsage()) {
            if (xActor.IsInCover(false)) {
                if (xActor.IsEmergedFromCover()) {
                    bNoShootingAllowed = xActor.GetMovementSpeed() == SNIPER2_MOVESPEED_FAST;
                    if (GetWeaponType() == SNIPER2_WT_RPG) {
                        pxCamera = xActor.GetActorCamera();
                        if (pxCamera != NULL) {
                            if (pxCamera->GetCurrentMode() != Sniper2_Actor_Camera::ADS_CAM) {
                                bNoShootingAllowed = true;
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
                                    m_uUsageFlags = m_uUsageFlags & 0xFFF0FFFF;
                                }
                            }
                            if (bNoShootingAllowed) {
                                if (IsUsing(false)) {
                                    if (GetCurrentUsageType() != 1u) {
                                        StopUsing(GetCurrentUsageType(), false);
                                        if (!GetWeaponSlot()) {
                                            if (xActor.IsProned() && m_pxClientEffectsHandler != NULL) {
                                                if (GetItemCurrentLocation() != m_auLocations[1]) {
                                                    ChangeItemLocation(m_auLocations[1]);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            // unrec +0x0358: fxch st(1)
                            // unrec +0x035A: fcompi st(1)
                            // unrec +0x035C: fstp st(0)
                            // unrec +0x035E: jbe 0x16d7b54
                            bIdle = GetCurrentState() == Sniper2_Inventory_Item::IDLING;
                            if (ShouldAllowReload()) {
                                if (xActor.IsMoveInProgress()) {
                                    if (xActor.DoesMoveAllowWeaponUsage()) {
                                        if (xActor.GetMovementSpeed() != SNIPER2_MOVESPEED_FAST) {
                                            bAllowReload = !xActor.IsMounted();
                                            fChamberDuration = 0.0f;
                                            if (m_pxClientEffectsHandler != NULL) {
                                                fChamberDuration = m_pxClientEffectsHandler->GetWeaponAnimDuration(Sniper2_RangedWeapon_ClientEffectsHandler::EFFECT_FIRE_CHAMBER);
                                            }
                                            if (!bIdle) {
                                                if (IsUsing(false) && (m_uUsageFlags & 15) == 3u) {
                                                    if (fChamberDuration <= m_fNextShotDelay) {
                                                        bAllowReload = false;
                                                    }
                                                    if (bReload && bAllowReload) {
                                                        if (CanReload()) {
                                                            if (!IsFull()) {
                                                                RequestUsing(1u, 0u);
                                                                m_bIsReloading = true;
                                                                return;
                                                            }
                                                        }
                                                    }
                                                    if (bIdle && !bNoShootingAllowed) {
                                                        if (IsFullAuto()) {
                                                            if (!bAttackTap) {
                                                                if (m_bAttackHeld) {
                                                                    if (GetCurrentAmmoQuantity()) {
                                                                        RequestUsing(2u, 0u);
                                                                    }
                                                                }
                                                                return;
                                                                if (bAttackTap) {
                                                                    RequestUsing(3u, 0u);
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 5094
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
                    return false;
                }
            }
        }
    }
    return m_bAttackHeld;
} // pdbx: the closing brace's line entry is line 5109
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetIgnoreNearbyObstructions is line 5112, but line 5191 is the first free one
// match: 0x016D7E80
// Sniper2_InventoryWeapon_RangedWeapon::GetIgnoreNearbyObstructions
bool Sniper2_InventoryWeapon_RangedWeapon::GetIgnoreNearbyObstructions() const
{
    if (IsUsing(false)) {
    }
    return GetCurrentUsageType() == 1u;
} // pdbx: the closing brace's line entry is line 5114
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::CheckForAutomaticReload is line 5117, but line 5200 is the first free one
// match: 0x016D7F10
// Sniper2_InventoryWeapon_RangedWeapon::CheckForAutomaticReload
void Sniper2_InventoryWeapon_RangedWeapon::CheckForAutomaticReload()
{


    Sniper2_AmmoType *pxAmmo;
    bool bPrimaryAmmoAvailable;
    const Sniper2_Inventory_System &xParentSystem = GetParentSystem();
    if (xParentSystem.IsMaster()) {
        if (xParentSystem.IsAIActor()) {
            return;
        }
        const float fTimeInState = GetTimeInState();
        if (fTimeInState >= 0.100000001f) {
            if (ReadyToAutoReloadNow()) {
                pxAmmo = GetAmmoTypePtr();
                if (pxAmmo != NULL) {
                    bPrimaryAmmoAvailable = pxAmmo->GetAmmoQuantity() >= 1.0f;
                    if (!bPrimaryAmmoAvailable) {
                        if (GetParentSystem().InfiniteAmmo()) {
                            RequestUsing(1u, 0u);
                            m_bIsReloading = true;
                            Sniper2_Actor_HUDPromptHandler::AddCodeControlledTutorialPrompt(HP_ID_RELOAD, 999u);
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 5145
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::ReadFromChunkStream is line 5148, but line 5232 is the first free one
// match: 0x016D80B0
// Sniper2_InventoryWeapon_RangedWeapon::ReadFromChunkStream
void Sniper2_InventoryWeapon_RangedWeapon::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<4> xHelper(xStream);
    if (!xHelper.ReadAndCheckVersion(6u, -1)) {
        return;
    }
    Sniper2_Inventory_Item::ReadFromChunkStream(xStream);
    xHelper.Read<unsigned int>(4u, m_uMaxBurstBulletsToFire);
    xHelper.Read<unsigned int>(5u, m_uAmmoType, 0u);
    xHelper.Read<unsigned int>(6u, m_uCurrentAmmoQuantity);
} // pdbx: the closing brace's line entry is line 5160
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::WriteToChunkStream is line 5163, but line 5246 is the first free one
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
    xStream << m_uAmmoType;
    xStream << m_uCurrentAmmoQuantity;
} // pdbx: the closing brace's line entry is line 5180
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::ReadFromClientCreateStream is line 5183, but line 5267 is the first free one
// match: 0x016D8310
// Sniper2_InventoryWeapon_RangedWeapon::ReadFromClientCreateStream
void Sniper2_InventoryWeapon_RangedWeapon::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream)
{
    Sniper2_InventoryItem_Weapon::ReadFromClientCreateStream(xStream);
    xStream >> m_uMaxBurstBulletsToFire;
    xStream >> m_uAmmoType;
    xStream >> m_uCurrentAmmoQuantity;
} // pdbx: the closing brace's line entry is line 5189
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::GetCurrentBaseSpread is line 5192, but line 5277 is the first free one
// match: 0x016D83B0
// Sniper2_InventoryWeapon_RangedWeapon::GetCurrentBaseSpread
float Sniper2_InventoryWeapon_RangedWeapon::GetCurrentBaseSpread() const
{
    float fSpread;
    fSpread = m_fBaseSpread;
    fSpread = GetCurrentSpreadMultiplier() * fSpread;
    return Asura_Maths::ClampToRange<float>(fSpread, m_fMinSpread, m_fMaxSpread);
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
    // pdbx: partial lift (3 of 25 instructions unrecognised)
    if (m_pxAISpreadVsDistanceGraph != NULL) {
        // unrec +0x0084: fstp dword ptr [esp]
        // unrec +0x0090: call 0xaf0715
        // unrec +0x0095: jmp 0x16d8739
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
                const float fDistanceToTarget = xAITargetPos - xFirerPos.Magnitude();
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
            }
        }
    }
    return 1.0f;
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
    Sniper2_AmmoStore *pxAmmoStore;
    pxAmmoStore = GetParentSystem().GetAmmoStore();
    if (pxAmmoStore != NULL) {
        return pxAmmoStore->GetAmmoType(GetAmmoType());
    }
    return NULL;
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
        }
    }
    if (bFillGun && uCollected < uQuantity) {
        uNewClipSize = Asura_Maths::Min<unsigned int>(GetCurrentAmmoQuantity() + uQuantity - uCollected, GetMagazineSize());
        uCollected = uNewClipSize - GetCurrentAmmoQuantity() + uCollected;
        SetCurrentAmmoQuantity(uNewClipSize);
    }
    return uCollected;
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
    }
    return true;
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
    m_uCurrentAmmoQuantity = Asura_Maths::Min<unsigned int>(m_uCurrentAmmoQuantity + uQuantity, m_uMagazineSize);
    return m_uCurrentAmmoQuantity;
} // pdbx: the closing brace's line entry is line 5379
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::DecreaseAmmoQuantity is line 5382, but line 5472 is the first free one
// match: 0x016D8FA0
// Sniper2_InventoryWeapon_RangedWeapon::DecreaseAmmoQuantity
unsigned int Sniper2_InventoryWeapon_RangedWeapon::DecreaseAmmoQuantity(const unsigned int uQuantity)
{
    if (m_uCurrentAmmoQuantity > uQuantity) {
        m_uCurrentAmmoQuantity = m_uCurrentAmmoQuantity - uQuantity;
    } else {
        m_uCurrentAmmoQuantity = 0u;
    }
    return m_uCurrentAmmoQuantity;
} // pdbx: the closing brace's line entry is line 5392
// pdbx: overlap: the first line entry of Sniper2_InventoryWeapon_RangedWeapon::ReadyToAutoReloadNow is line 5395, but line 5484 is the first free one
// match: 0x016D9020
// Sniper2_InventoryWeapon_RangedWeapon::ReadyToAutoReloadNow
bool Sniper2_InventoryWeapon_RangedWeapon::ReadyToAutoReloadNow() const
{
    // pdbx: partial lift (4 of 27 instructions unrecognised)
    if (GetEnableForceReloadFlag()) {
        // unrec +0x0075: fxch st(1)
        // unrec +0x0077: fcompi st(1)
        // unrec +0x0079: fstp st(0)
        // unrec +0x007B: jb 0x16d90a1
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
// match: 0x016D9370
// Sniper2_InventoryWeapon_RangedWeapon::RenderScoreBreakdown
void Sniper2_InventoryWeapon_RangedWeapon::RenderScoreBreakdown()
{
    // pdbx: partial lift (4 of 208 instructions unrecognised)

    int iX;

    int iY;
    unsigned int u;

    if (dvs_bShowScoreBreakdowns) {
        if (g_xCurrentScoreBreakdownForDisplay.uShotTicket == 0u) {
            return;
        }
        Asura_Primitive_Render::SetRenderParams(0.0f, 0xDF420949, false);
        const float fFontWidth = Asura_Primitive_Render::GetDebugFontWidth();
        const float fFontHeight = Asura_Primitive_Render::GetDebugFontHeight();
        iX = 1;
        iY = 8;
        // unrec +0x00FD: call 0xafa3be
        iY = iY + 1;
        Asura_Primitive_Render::DrawTextScreenAbs(Asura_Vector_2((float)iX * fFontWidth, (float)iY * fFontHeight), -1, "(stored in stats as %u)", g_xCurrentScoreBreakdownForDisplay.uFinalScoreForStats);
        iY = iY + 1;
        if (g_xCurrentScoreBreakdownForDisplay.fFinalBulletCamScore > 0.0f) {
            // unrec +0x01E0: call 0xafa3be
            iY = iY + 1;
            // unrec +0x0244: call 0xafa3be
        }
        iY = iY + 1;
        Asura_Primitive_Render::DrawTextScreenAbs(Asura_Vector_2((float)iX * fFontWidth, (float)iY * fFontHeight), -1, "Victim breakdown (%u total):", g_xCurrentScoreBreakdownForDisplay.uNumVictims);
        iY = iY + 1;
        iX = iX + 4;
        u = 0u;
        for (; u < g_xCurrentScoreBreakdownForDisplay.uNumVictims; u = u + 1) {
            const VictimScoreBreakdown &xVictimBreakdown = u * 20 + 0x1E672CC;
            // unrec +0x035D: call 0xafa3be
            iY = iY + 1;
        }
    }
} // pdbx: the closing brace's line entry is line 5510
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
    : m_xPredictedEntityPos(xCopyFrom), m_uImpactSurface(xCopyFrom.m_uImpactSurface), m_uExitSurface(xCopyFrom.m_uExitSurface), m_uImpactCollisionType(xCopyFrom.m_uImpactCollisionType), m_uExitCollisionType(xCopyFrom.m_uExitCollisionType), m_iImpactAttachID(xCopyFrom.m_iImpactAttachID), m_iExitAttachID(xCopyFrom.m_iExitAttachID), m_xBoneIntersections(NULL)
{
    const Sniper2_DetailedLOS_BoneSurfaceIntersection *pxCurrent;
    Sniper2_DetailedLOS_BoneSurfaceIntersection *pxNew;
    Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > xIterator = xCopyFrom.BeginBoneIntersectionIteration();
    while (!xIterator.IsDone()) {
        xIterator.GetData();
        pxCurrent = xIterator.GetData();
        if (pxCurrent != NULL) {
            pxNew = new Sniper2_DetailedLOS_BoneSurfaceIntersection;
            Asura_Mem::Copy(pxNew, pxCurrent, 40u);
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
// match: 0x016D9B80
// Sniper2_BulletPathNode_DetailedEntityHit::GetFirstBoneImpact
const Sniper2_DetailedLOS_BoneSurfaceIntersection *Sniper2_BulletPathNode_DetailedEntityHit::GetFirstBoneImpact() const
{
    const Sniper2_DetailedLOS_BoneSurfaceIntersection *const *ppxFirst;
    ppxFirst = m_xBoneIntersections.GetFront();
    if (ppxFirst != NULL && *ppxFirst != NULL && !*ppxFirst->m_bIsExit) {
        return *ppxFirst;
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 5574
// pdbx: overlap: the first line entry of Sniper2_BulletPathNode_DetailedEntityHit::GetLastBoneExit is line 5577, but line 5635 is the first free one
// match: 0x016D9C10
// Sniper2_BulletPathNode_DetailedEntityHit::GetLastBoneExit
const Sniper2_DetailedLOS_BoneSurfaceIntersection *Sniper2_BulletPathNode_DetailedEntityHit::GetLastBoneExit() const
{
    const Sniper2_DetailedLOS_BoneSurfaceIntersection *const *ppxLast;
    ppxLast = m_xBoneIntersections.GetBack();
    if (ppxLast != NULL && *ppxLast != NULL && *ppxLast->m_bIsExit) {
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
            Asura_Mem::Copy(pxNew, pxCurrent, 40u);
            m_xBoneIntersections.PushBack(pxNew);
        }
        xIterator.Next();
    }
} // pdbx: the closing brace's line entry is line 5611
// pdbx: overlap: the first line entry of Sniper2_BulletPathNode_DetailedEntityHit::PackBoneIntersections is line 5614, but line 5676 is the first free one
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
            Sniper2_Compression::PackPositionVector(xBitPacker, *pxCurrent);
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
// pdbx: overlap: the first line entry of Sniper2_BulletPathNode_DetailedEntityHit::UnpackBoneIntersections is line 5645, but line 5709 is the first free one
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
        Sniper2_Compression::UnpackPositionVector(xBitUnpacker, *pxNew);
        Sniper2_Compression::UnpackUnitVector(xBitUnpacker, pxNew->m_xNormal);
        Sniper2_Compression::UnpackHashID(xBitUnpacker, pxNew->m_uSurface);
        Sniper2_Compression::UnpackInt(xBitUnpacker, pxNew->m_iBoneID);
        Sniper2_Compression::UnpackFloat(xBitUnpacker, pxNew->m_fDistanceToIntersection);
        Sniper2_Compression::UnpackBool(xBitUnpacker, pxNew->m_bIsExit);
        m_xBoneIntersections.PushBack(pxNew);
    }
} // pdbx: the closing brace's line entry is line 5674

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
