#include "Camera/Sniper2_Spectator_Camera.h"

#include "Actor/Sniper2_Actor_InputHandler.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/Damage/Sniper2_EntityDamage_Apply.h"
#include "Entity/Locations/Sniper2_ClientEntity_ViewPoint.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_ClientProjectile_GenericProjectile.h"
#include "Entity/PlayerInfo/Sniper2_ClientEntity_PlayerInfo.h"
#include "Multiplayer/Sniper2_Multiplayer_Game.h"
#include "Network/Sniper2_Player.h"























// match: 0x01793330
Sniper2_Spectator_Camera::Sniper2_Spectator_Camera(unsigned int uOwnerGuid)
    : Sniper2_Actor_Camera(uOwnerGuid),
      m_uSpectatorCamGuid(999u),
      m_uTrackingActorGuid(999u),
      m_fTrackingTargetHiddenTimer(0.0f),
      m_fTrackTargetTimer(0.0f),
      m_eSpectatorMode(NUM_CAM_MODES),
      m_bGetNextCam(false),
      m_bGetPreviousCam(false),
      m_eDeathCamPhase(NUM_MODES),
      m_fDeathCamLookBodyTimer(0.0f),
      m_fDeathCamLookAttackerTimer(0.0f),
      m_fDeathCamDistLimitForZoom(0.0f),
      m_fDeathCamZoomLevel(0.0f),
      m_fDeathCamZoomSpeed(0.0f),
      m_fDeathCamTurnSpeed(0.0f),
      m_xDeathCamLastGoodDir(0.0f, 0.0f, 0.0f)
{
}
// match: 0x01793550
Sniper2_Spectator_Camera::Sniper2_Spectator_Camera(const Sniper2_Actor_Camera &xExistingCam)
    : Sniper2_Actor_Camera(xExistingCam)
{
    m_uSpectatorCamGuid = 999u;
    m_uTrackingActorGuid = 999u;
    m_fTrackingTargetHiddenTimer = 0.0f;
    m_fTrackTargetTimer = 0.0f;
    m_eSpectatorMode = NUM_CAM_MODES;
    m_bGetNextCam = false;
    m_bGetPreviousCam = false;
    m_eDeathCamPhase = NUM_MODES;
    m_fDeathCamLookBodyTimer = 0.0f;
    m_fDeathCamLookAttackerTimer = 0.0f;
    m_fDeathCamDistLimitForZoom = 0.0f;
    m_fDeathCamZoomLevel = 0.0f;
    m_fDeathCamZoomSpeed = 0.0f;
    m_fDeathCamTurnSpeed = 0.0f;
    m_xDeathCamLastGoodDir.Zero();
}
// match: 0x017936F0
Sniper2_Spectator_Camera::~Sniper2_Spectator_Camera()
{
}
// match: 0x01793750
void Sniper2_Spectator_Camera::InitialiseDeathCam(const Sniper2_EntityDamage_ApplyToEntity &xDamage, Sniper2_Spectator_Camera::DeathCam_Phase ePhase)
{
    if (m_eSpectatorMode == NUM_CAM_MODES) {
        m_eDeathCamPhase = ePhase;
        m_eSpectatorMode = DEATH_CAM;
        Sniper2_ClientEntity_Actor *pxAttacker = Sniper2_ClientEntity_Actor::FindEntity(xDamage.GetAttackerGuid());
        if (pxAttacker == NULL) {
            Sniper2_ClientProjectile_GenericProjectile *pxProjSource = Sniper2_ClientProjectile_GenericProjectile::FindEntity(xDamage.GetAttackerGuid());
            if (pxProjSource != NULL) {
                m_uTrackingActorGuid = pxProjSource->GetOwnerGuid();
            } else {
                m_uTrackingActorGuid = xDamage.GetAttackerGuid();
            }
        } else {
            m_uTrackingActorGuid = xDamage.GetAttackerGuid();
        }
        Asura_Blueprint *pxDeathCamBlue = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1u, 0xF647AE99u);
        if (pxDeathCamBlue != NULL) {
            m_fDeathCamLookBodyTimer = pxDeathCamBlue->GetParameterAsFloat(0x172FA28Eu, 2.0f);
            m_fDeathCamLookAttackerTimer = pxDeathCamBlue->GetParameterAsFloat(0x50E365AEu, 2.0f);
            m_fDeathCamZoomLevel = Asura_Maths::DegToRad(pxDeathCamBlue->GetParameterAsFloat(0x8F78CEB7u, 50.0f));
            m_fDeathCamZoomSpeed = pxDeathCamBlue->GetParameterAsFloat(0x8FE0337Au, 1.0f);
            m_fDeathCamTurnSpeed = pxDeathCamBlue->GetParameterAsFloat(0x4777343Cu, 2.0f);
            m_fDeathCamDistLimitForZoom = pxDeathCamBlue->GetParameterAsFloat(0xC1B762C1u, 5.0f);
        }
        m_fTrackTargetTimer = m_fDeathCamLookBodyTimer;
    }
}











// match: 0x017939D0
// stop: relocation CRC 0x8617DC87 vs 0xEB359759 (exact bytes; $LN label numbering in loop)
void Sniper2_Spectator_Camera::UpdateFollowPlayer()
{
    if (!m_bIsFollowCam) {
        m_bIsFollowCam = true;
    }
    Sniper2_Settings::Team eMyTeam = Sniper2_Settings::SNIPER2_NUM_TEAMS;
    Sniper2_ClientEntity_PlayerInfo *pxLocalPlayer = Sniper2_ClientEntity_PlayerInfo::FindEntity(Sniper2_Game_Core::GetPlayerGuid());
    if (pxLocalPlayer != NULL) {
        eMyTeam = pxLocalPlayer->GetMultiplayerTeam();
        Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
        if (pxPlayer != NULL && pxPlayer->IsLocalPlayer(m_uOwnerGuid)) {
            if (pxPlayer->GetInputHandler() && pxPlayer->GetRespawnTimeSecs() == 0.0f && pxLocalPlayer->GetAllowToRespawn()) {
                if (pxPlayer->GetInputHandler()->GetControlMapValue(0x2B) != 0.0f) {
                    pxPlayer->RequestRespawn();
                }
            }
        }
    }
    if (m_uSpectatorCamGuid == 999u || m_bGetNextCam || m_bGetPreviousCam) {
        Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_PlayerInfo> xPlayerIt(Sniper2_ClientEntity_PlayerInfo::GetList(), true);
        bool bValidPlayerFound = false;
        unsigned int uPreviousGuid = 999u;
        unsigned int uLastValidGuid = 999u;
        bool bGetLast = false;
        while (!xPlayerIt.Done() && !bValidPlayerFound && Sniper2_Multiplayer_Game::GetNumPlayersForTeam(eMyTeam) > 1u) {
            const Sniper2_ClientEntity_PlayerInfo *pxPlayer = xPlayerIt.GetCurrent();
            if (m_uSpectatorCamGuid == 999u) {
                Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(pxPlayer->GetPuppetGuid());
                if (pxActor != NULL && pxActor->IsEntityActive() && !pxActor->IsDead() && pxPlayer->GetPuppetGuid() != m_uOwnerGuid && pxPlayer->GetMultiplayerTeam() == eMyTeam) {
                    m_uSpectatorCamGuid = pxPlayer->GetPuppetGuid();
                    bValidPlayerFound = true;
                } else {
                    xPlayerIt.Next();
                    if (m_bGetNextCam && xPlayerIt.Done()) {
                        xPlayerIt.Restart();
                    }
                }
            } else if (!bGetLast) {
                if (pxPlayer->GetPuppetGuid() == m_uSpectatorCamGuid) {
                    if (m_bGetNextCam) {
                        m_uSpectatorCamGuid = 999u;
                        xPlayerIt.Next();
                    } else if (m_bGetPreviousCam) {
                        if (uPreviousGuid != 999u) {
                            m_uSpectatorCamGuid = uPreviousGuid;
                        } else {
                            bGetLast = true;
                        }
                    }
                } else {
                    Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(m_uSpectatorCamGuid);
                    if (pxActor != NULL && pxActor->IsEntityActive() && !pxActor->IsDead() && m_uSpectatorCamGuid != m_uOwnerGuid && pxPlayer->GetMultiplayerTeam() == eMyTeam) {
                        uPreviousGuid = pxPlayer->GetPuppetGuid();
                    }
                    xPlayerIt.Next();
                }
            } else {
                uPreviousGuid = pxPlayer->GetPuppetGuid();
                Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(uPreviousGuid);
                if (pxActor != NULL && pxActor->IsEntityActive() && !pxActor->IsDead() && uPreviousGuid != m_uOwnerGuid && pxPlayer->GetMultiplayerTeam() == eMyTeam) {
                    uLastValidGuid = uPreviousGuid;
                }
                xPlayerIt.Next();
                if (xPlayerIt.Done() && uLastValidGuid != 999u) {
                    m_uSpectatorCamGuid = uLastValidGuid;
                }
            }
        }
    }
    if (m_uSpectatorCamGuid != 999u) {
        unsigned int uBackup = m_uOwnerGuid;
        m_uOwnerGuid = m_uSpectatorCamGuid;
        Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerGuid);
        if (pxActor != NULL && !pxActor->IsDead()) {
            if (pxActor->IsMoveInProgress()) {
                Asura_Matrix_3x3 xOri(pxActor->GetCurrentOrientation());
                SetDirectionToOrientTo(Asura_Vector_3(xOri.e13, xOri.e23, xOri.e33));
            }
            PARENT::Update();
        } else if (pxActor != NULL && pxActor->IsDead()) {
            Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = pxActor->GetAnimationHandler();
            if (pxAnimHandler != NULL && pxAnimHandler->IsRagDollAsleep()) {
                m_uSpectatorCamGuid = 999u;
            }
        } else {
            m_uSpectatorCamGuid = 999u;
        }
        m_uOwnerGuid = uBackup;
    }
}

















































// match: 0x01794190
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Spectator_Camera::UpdateViewPoint()
{
    if (m_uSpectatorCamGuid == 999u || m_bGetNextCam || m_bGetPreviousCam) {
        m_uTrackingActorGuid = 999u;
        m_bFirstUpdate = true;
        Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_ViewPoint> xViewIt(Sniper2_ClientEntity_ViewPoint::GetList(), true);
        unsigned int uPreviousGuid = 999u;
        unsigned int uLastValidGuid = 999u;
        bool bGetLast = false;
        bool bViewPointFound = false;
        while (!xViewIt.Done() && !bViewPointFound && Sniper2_ClientEntity_ViewPoint::GetList()->GetNumEntries() > 0) {
            const Sniper2_ClientEntity_ViewPoint *pxView = xViewIt.GetCurrent();
            if (m_uSpectatorCamGuid == 999u) {
                if (pxView != NULL && pxView->IsEntityActive()) {
                    m_uSpectatorCamGuid = pxView->GetGuid();
                    bViewPointFound = true;
                } else {
                    xViewIt.Next();
                    if (m_bGetNextCam && xViewIt.Done()) {
                        xViewIt.Restart();
                    }
                }
            } else if (!bGetLast) {
                if (pxView->GetGuid() == m_uSpectatorCamGuid) {
                    if (m_bGetNextCam) {
                        m_uSpectatorCamGuid = 999u;
                        xViewIt.Next();
                    } else if (m_bGetPreviousCam) {
                        if (uPreviousGuid != 999u) {
                            m_uSpectatorCamGuid = uPreviousGuid;
                        } else {
                            bGetLast = true;
                        }
                    }
                } else {
                    if (pxView != NULL && pxView->IsEntityActive()) {
                        uPreviousGuid = pxView->GetGuid();
                    }
                    xViewIt.Next();
                }
            } else {
                uPreviousGuid = pxView->GetGuid();
                if (pxView != NULL && pxView->IsEntityActive()) {
                    uLastValidGuid = uPreviousGuid;
                }
                xViewIt.Next();
                if (xViewIt.Done() && uLastValidGuid != 999u) {
                    m_uSpectatorCamGuid = uLastValidGuid;
                }
            }
        }
    }
    if (m_uSpectatorCamGuid != 999u) {
        Sniper2_ClientEntity_ViewPoint *pxView = Sniper2_ClientEntity_ViewPoint::FindEntity(m_uSpectatorCamGuid);
        if (pxView != NULL) {
            SetCameraPosition(pxView->GetPosition());
            Asura_Matrix_3x3 xOri(pxView->GetOrientation());
            if (pxView->CanTrackPasserBy()) {
                UpdateTracking(pxView, xOri);
            }
            Asura_Euler_3 xEuler;
            xEuler.FromMatrix(xOri);
            if (m_bFirstUpdate) {
                SetCameraOrientation(xOri);
                SetCameraEuler(xEuler);
                m_xCameraEuler = xEuler;
                m_bFirstUpdate = false;
            } else {
                UpdateCameraOri(xEuler, Asura_Maths::ClampToRange<float>(2.0f * Asura_Timers::GetGameTimeSlice(), 0.001f, 1.0f));
            }
        }
    }
}


































// match: 0x01794A30
// stop: relocation CRC 0xBA7CC6F9 vs 0xF448D456 (exact bytes; $LN/ucIgnore label numbering in switch)
void Sniper2_Spectator_Camera::UpdateDeathCam()
{
    Asura_Matrix_3x3 xAimOri;
    switch (m_eDeathCamPhase) {
    case LOOK_AT_CORPSE:
    case LOOK_AT_CORPSE_AFTER_BC:
        {
            if (m_eCurrentMode != Sniper2_Actor_Camera::THIRD_PERSON_CAM) {
                if (m_bInTransition) {
                    m_ePreviousMode = m_eCurrentMode;
                }
                m_eCurrentMode = Sniper2_Actor_Camera::THIRD_PERSON_CAM;
            } else {
                Sniper2_ClientEntity_Actor *pxOwnerActor = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerGuid);
                if (m_bInTransition) {
                    if (pxOwnerActor != NULL) {
                        TransitionCameraModes(*pxOwnerActor);
                    }
                } else {
                    xAimOri = GetCameraOrientation();
                    if (m_fCameraFOV != m_fDefaultCameraFOV) {
                        m_fCameraFOV = m_fDefaultCameraFOV;
                        if (pxOwnerActor != NULL) {
                            Asura_Vector_3 xActorPos(pxOwnerActor->GetCurrentPosition());
                            if (pxOwnerActor->IsCrouching()) {
                                m_xCameraOffset = m_xCameraOffsetCrouching;
                                m_xPivotOffset = m_xPivotOffsetCrouching;
                                m_xCollisionPoint = m_xCollisionPointCrouching;
                            } else if (pxOwnerActor->IsProned()) {
                                m_xCameraOffset = m_xCameraOffsetProne;
                                m_xPivotOffset = m_xPivotOffsetProne;
                                m_xCollisionPoint = m_xCollisionPointProne;
                            } else {
                                m_xCameraOffset = m_xCameraOffsetStanding;
                                m_xPivotOffset = m_xPivotOffsetStanding;
                                m_xCollisionPoint = m_xCollisionPointStanding;
                            }
                            Asura_Vector_3 xPivotPoint = xActorPos + (m_xPivotOffset * pxOwnerActor->GetCurrentOrientation());
                            Asura_Vector_3 xDesiredOffsetPos = xPivotPoint + ((m_xCameraOffset - m_xPivotOffset) * m_xCameraOrientation);
                            Asura_Vector_3 xCollisionPoint = xActorPos + m_xCollisionPoint;
                            float fAllowedDistance;
                            Asura_Vector_3 xCollisionDirection;
                            UpdatePhysics(*pxOwnerActor, xCollisionPoint, xDesiredOffsetPos, xCollisionDirection, fAllowedDistance);
                            SetCameraPosition(xCollisionPoint + (xCollisionDirection * fAllowedDistance));
                        }
                    }
                    if (m_fTrackTargetTimer >= 0.0f) {
                        unsigned int uAttackerBackup = m_uTrackingActorGuid;
                        m_uTrackingActorGuid = m_uOwnerGuid;
                        UpdateTracking(NULL, xAimOri);
                        m_fTrackTargetTimer -= Asura_Timers::GetGameTimeSlice();
                        m_uTrackingActorGuid = uAttackerBackup;
                        if (pxOwnerActor != NULL) {
                            Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = pxOwnerActor->GetAnimationHandler();
                            if (pxAnimHandler != NULL && !pxAnimHandler->IsRagDollAsleep() && m_xCameraEuler.x > Pi / 4.0f) {
                                Asura_Vector_3 xActorPos(pxOwnerActor->GetCurrentPosition());
                                Asura_Vector_3 xPivotPoint = xActorPos + (m_xPivotOffset * pxOwnerActor->GetCurrentOrientation());
                                Asura_Vector_3 xDesiredOffsetPos = xPivotPoint + ((m_xCameraOffset - m_xPivotOffset) * xAimOri);
                                Asura_Vector_3 xCollisionPoint = xActorPos + m_xCollisionPoint;
                                float fAllowedDistance;
                                Asura_Vector_3 xCollisionDirection;
                                UpdatePhysics(*pxOwnerActor, xCollisionPoint, xDesiredOffsetPos, xCollisionDirection, fAllowedDistance);
                                InterpolatePosition(xCollisionPoint, xCollisionDirection, xDesiredOffsetPos, fAllowedDistance);
                            }
                        }
                    } else {
                        if (m_eDeathCamPhase == LOOK_AT_CORPSE_AFTER_BC) {
                            m_eDeathCamPhase = NUM_MODES;
                            m_eSpectatorMode = FOLLOW_CAM;
                        } else if (m_uTrackingActorGuid != m_uOwnerGuid) {
                            m_eDeathCamPhase = TRACK_KILLER;
                            m_fTrackTargetTimer = m_fDeathCamLookAttackerTimer;
                            m_bFirstUpdate = true;
                        } else {
                            m_eDeathCamPhase = CORPSE_CAM;
                            m_uTrackingActorGuid = 999u;
                            m_fTrackTargetTimer = 0.0f;
                            m_fTrackingTargetHiddenTimer = 0.0f;
                            m_fCameraFOV = m_fDefaultCameraFOV;
                        }
                    }
                }
            }
        }
        break;

    case TRACK_KILLER:
        {
            Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
            if (pxPlayer != NULL && pxPlayer->IsLocalPlayer(m_uOwnerGuid)) {
                if (pxPlayer->GetInputHandler() && pxPlayer->GetRespawnTimeSecs() == 0.0f) {
                    Sniper2_ClientEntity_PlayerInfo *pxLocalPlayer = Sniper2_ClientEntity_PlayerInfo::FindEntity(Sniper2_Game_Core::GetPlayerGuid());
                    if (pxLocalPlayer != NULL && pxLocalPlayer->GetAllowToRespawn()) {
                        if (pxPlayer->GetInputHandler()->GetControlMapValue(0x2B) != 0.0f) {
                            pxPlayer->RequestRespawn();
                            break;
                        }
                    }
                }
            }
            if (m_fTrackTargetTimer >= 0.0f) {
                xAimOri = GetCameraOrientation();
                UpdateTracking(NULL, xAimOri);
                m_fTrackTargetTimer -= Asura_Timers::GetGameTimeSlice();
                Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(m_uTrackingActorGuid);
                float fDist = 999.0f;
                if (pxActor != NULL) {
                    Asura_Vector_3 xDiff = pxActor->GetCurrentPosition() - GetCameraPosition();
                    fDist = xDiff.Magnitude();
                }
                if (m_fCameraFOV != m_fDeathCamZoomLevel && (m_fDeathCamLookAttackerTimer - m_fTrackTargetTimer) >= 2.0f && fDist > m_fDeathCamDistLimitForZoom) {
                    m_fCameraFOV = Asura_Maths::Lerp(m_fCameraFOV, m_fDeathCamZoomLevel, m_fDeathCamZoomSpeed);
                } else if (m_fCameraFOV != m_fDefaultCameraFOV && fDist < m_fDeathCamDistLimitForZoom) {
                    m_fCameraFOV = Asura_Maths::Lerp(m_fCameraFOV, m_fDefaultCameraFOV, 0.3f);
                }
            } else {
                m_eDeathCamPhase = CORPSE_CAM;
                m_uTrackingActorGuid = 999u;
                m_fTrackTargetTimer = 0.0f;
                m_fTrackingTargetHiddenTimer = 0.0f;
                m_fCameraFOV = m_fDefaultCameraFOV;
            }
        }
        break;

    case CORPSE_CAM:
        {
            if (Sniper2_Settings::IsTeamGameType(4)) {
                m_eDeathCamPhase = NUM_MODES;
                m_eSpectatorMode = FOLLOW_CAM;
            } else {
                Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
                if (pxPlayer != NULL && pxPlayer->IsLocalPlayer(m_uOwnerGuid)) {
                    if (pxPlayer->GetInputHandler()) {
                        Asura_Euler_3 xInputOrientation(pxPlayer->GetInputHandler()->GetControlMapValue(1), pxPlayer->GetInputHandler()->GetControlMapValue(0), 0.0f);
                        m_xCameraEuler = GetCameraEuler() + (xInputOrientation * Asura_Timers::GetGameTimeSlice());
                        if (m_xCameraEuler.x > Pi / 2.0f) {
                            m_xCameraEuler.x = Pi / 2.0f;
                        } else if (m_xCameraEuler.x < -Pi / 2.0f) {
                            m_xCameraEuler.x = -Pi / 2.0f;
                        }
                        m_xCameraEuler.ToMatrix(m_xCameraOrientation);
                        Sniper2_ClientEntity_PlayerInfo *pxLocalPlayer = Sniper2_ClientEntity_PlayerInfo::FindEntity(Sniper2_Game_Core::GetPlayerGuid());
                        if (pxLocalPlayer != NULL && pxLocalPlayer->GetAllowToRespawn()) {
                            if (pxPlayer->GetInputHandler()->GetControlMapValue(0x2B) != 0.0f && pxPlayer->GetRespawnTimeSecs() == 0.0f) {
                                pxPlayer->RequestRespawn();
                            }
                        }
                    }
                }
            }
        }
        break;

    default:










































































        ASURA_ASSERT(false, "Unknow Spectator Camera Mode in Update()");
        break;
    }
    if (m_eDeathCamPhase != CORPSE_CAM) {
        Asura_Euler_3 xCamEuler;
        xCamEuler.FromMatrix(xAimOri);
        float fRateBoost = Asura_Maths::Abs(xCamEuler.x - m_xCameraEuler.x);
        UpdateCameraOri(xCamEuler, Asura_Maths::ClampToRange<float>((m_fDeathCamTurnSpeed + fRateBoost) * Asura_Timers::GetGameTimeSlice(), 0.001f, 1.0f));
    }
}

// match: 0x01795EB0
// stop: relocation CRC 0xE641CE34 vs 0x2069D3DF (exact bytes; ucIgnore scope 20 vs 18)
void Sniper2_Spectator_Camera::Update()
{
    if (m_eSpectatorMode == NUM_CAM_MODES) {
        m_eSpectatorMode = VIEWPOINT_CAM;
    }
    Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
    if (pxPlayer != NULL) {
        if (pxPlayer->IsLocalPlayer(m_uOwnerGuid)) {
            if (pxPlayer->GetInputHandler()) {
                if (m_eSpectatorMode != DEATH_CAM) {
                    m_bGetNextCam = pxPlayer->GetInputHandler()->GetControlMapValue(0x29) != 0.0f;
                    m_bGetPreviousCam = pxPlayer->GetInputHandler()->GetControlMapValue(0x2A) != 0.0f;
                }
            }
        }
    }
    switch (m_eSpectatorMode) {
    case FOLLOW_CAM:
        UpdateFollowPlayer();
        break;
    case VIEWPOINT_CAM:
        UpdateViewPoint();
        break;
    case DEATH_CAM:
        UpdateDeathCam();
        break;
    default:












        ASURA_ASSERT(false, "Unknow Spectator Camera Mode");
        break;
    }
}

// match: 0x017960E0
// stop: relocation CRC 0x3096957F vs 0x6F654E6C (exact bytes; $LN label numbering in nested conditionals)
void Sniper2_Spectator_Camera::UpdateTracking(const Sniper2_ClientEntity_ViewPoint *pxView, Asura_Matrix_3x3 &xOrientation)
{
    Asura_Matrix_3x3 xViewOri;
    Asura_Vector_3 xLookAtDir(0.0f, 0.0f, 0.0f);
    Asura_Vector_3 xTrackDir(0.0f, 0.0f, 0.0f);
    if (m_eSpectatorMode == VIEWPOINT_CAM) {
        xViewOri = pxView->GetOrientation();
        xLookAtDir = Asura_Vector_3(xViewOri.e13, xViewOri.e23, xViewOri.e33);
        xLookAtDir.Normalise();
    }
    float fDistForFinalLOSTest = 999.0f;
    Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(m_uTrackingActorGuid);
    if (m_fTrackingTargetHiddenTimer > 2.0f && m_eDeathCamPhase != TRACK_KILLER) {
        m_fTrackingTargetHiddenTimer = 0.0f;
        m_uTrackingActorGuid = 999u;
    } else if (pxActor == NULL) {
        m_uTrackingActorGuid = 999u;
    } else {
        Asura_Vector_3 xMarkerPos;
        pxActor->GetMarkerLocationFromHash(0xE5A85D03u, &xMarkerPos, NULL, true, -1, false);
        if (pxActor->IsDead()) {
            Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = pxActor->GetAnimationHandler();
            if (pxAnimHandler != NULL && pxAnimHandler->IsRagDollAsleep()) {
                if (m_eSpectatorMode != DEATH_CAM) {
                    m_uTrackingActorGuid = 999u;
                } else {
                    xTrackDir = xMarkerPos - GetCameraPosition();
                    fDistForFinalLOSTest = xTrackDir.Normalise();
                }
            } else if (pxAnimHandler != NULL) {
                xTrackDir = xMarkerPos - GetCameraPosition();
                fDistForFinalLOSTest = xTrackDir.Normalise();
            }
        } else {
            Asura_Vector_3 xDirection = xMarkerPos - GetCameraPosition();
            fDistForFinalLOSTest = xDirection.Normalise();
            if (m_eSpectatorMode == VIEWPOINT_CAM) {
                if (IsVectorInViewVolume(pxView->GetOrientation(), xDirection)) {
                    xTrackDir = xDirection;
                } else {
                    m_uTrackingActorGuid = 999u;
                    fDistForFinalLOSTest = 999.0f;
                }
            } else {
                xTrackDir = xDirection;
                if (m_bFirstUpdate && m_eDeathCamPhase == TRACK_KILLER) {
                    m_xDeathCamLastGoodDir = xTrackDir;
                    m_bFirstUpdate = false;
                }
            }
        }
    }
    if (Sniper2_ClientEntity_PlayerInfo::GetList()->GetNumEntries() > 1 && m_uTrackingActorGuid == 999u && m_eSpectatorMode == VIEWPOINT_CAM) {
        Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_PlayerInfo> xPlayerIt(Sniper2_ClientEntity_PlayerInfo::GetList(), true);
        float fNearest = 999.0f;
        while (!xPlayerIt.Done()) {
            const Sniper2_ClientEntity_PlayerInfo *pxPlayer = xPlayerIt.GetCurrent();
            Sniper2_ClientEntity_Actor *pxActor2 = Sniper2_ClientEntity_Actor::FindEntity(pxPlayer->GetPuppetGuid());
            if (pxActor2 != NULL && pxActor2->GetGuid() != m_uOwnerGuid) {
                bool bCheckThisActor = false;
                if (!pxActor2->IsDead()) {
                    bCheckThisActor = true;
                } else {
                    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = pxActor2->GetAnimationHandler();
                    if (pxAnimHandler != NULL && !pxAnimHandler->IsRagDollAsleep()) {
                        bCheckThisActor = true;
                    }
                }
                if (bCheckThisActor) {
                    Asura_Vector_3 xMarkerPos;
                    pxActor2->GetMarkerLocationFromHash(0xE5A85D03u, &xMarkerPos, NULL, true, -1, false);
                    Asura_Vector_3 xDirection = xMarkerPos - pxView->GetPosition();
                    float fDist = xDirection.Normalise();
                    if (fDist < fNearest) {
                        if (IsVectorInViewVolume(pxView->GetOrientation(), xDirection)) {
                            Asura_LOS_InputData xInput(pxView->GetPosition(), xDirection, m_uOwnerGuid, fDist + 0.25f);
                            Asura_LOS_OutputData xOutput(*Asura_LOS::TestAgainstEverything(&xInput));
                            if (!xOutput.m_bHitEnvironment && xOutput.m_uHitEntity == pxActor2->GetGuid()) {
                                m_uTrackingActorGuid = pxActor2->GetGuid();
                                fNearest = fDist;
                                xTrackDir = xDirection;
                            }
                        }
                    }
                }
            }
            xPlayerIt.Next();
        }
        fDistForFinalLOSTest = fNearest;
    }
    if (m_uTrackingActorGuid != 999u) {
        if (m_eSpectatorMode == VIEWPOINT_CAM || m_eDeathCamPhase == TRACK_KILLER) {
            Asura_LOS_InputData xInput(m_xCameraPosition, xTrackDir, m_uOwnerGuid, fDistForFinalLOSTest + 0.25f);
            xInput.m_uFlags |= 1u;
            Asura_LOS_OutputData xOutput(*Asura_LOS::TestAgainstEverything(&xInput));
            if (xOutput.m_bHitEnvironment || xOutput.m_uHitEntity != m_uTrackingActorGuid) {
                if (pxActor != NULL) {
                    Asura_Vector_3 xMarkerPos;
                    pxActor->GetMarkerLocationFromHash(0xE5A85D04u, &xMarkerPos, NULL, true, -1, false);
                    xInput.m_xDirection = xMarkerPos - m_xCameraPosition;
                    fDistForFinalLOSTest = xInput.m_xDirection.Normalise() + 0.25f;
                    xInput.m_fInitialMaximumRange = fDistForFinalLOSTest;
                    xOutput = Asura_LOS_OutputData(*Asura_LOS::TestAgainstEverything(&xInput));
                    if (xOutput.m_bHitEnvironment || xOutput.m_uHitEntity != m_uTrackingActorGuid) {
                        m_fTrackingTargetHiddenTimer += Asura_Timers::GetGameTimeSlice();
                    } else {
                        m_fTrackingTargetHiddenTimer = 0.0f;
                        m_xDeathCamLastGoodDir = xTrackDir;
                    }
                } else {
                    m_fTrackingTargetHiddenTimer += Asura_Timers::GetGameTimeSlice();
                }
            } else {
                m_fTrackingTargetHiddenTimer = 0.0f;
                m_xDeathCamLastGoodDir = xTrackDir;
            }
        }
        if (m_eSpectatorMode == VIEWPOINT_CAM || m_eDeathCamPhase == LOOK_AT_CORPSE) {
            Asura_Maths::OrientationFromDirection(xOrientation, xTrackDir);
        } else if (m_eDeathCamPhase == TRACK_KILLER) {
            Asura_Maths::OrientationFromDirection(xOrientation, m_xDeathCamLastGoodDir);
        }
    }
}




































































// match: 0x01796D30
bool Sniper2_Spectator_Camera::IsVectorInViewVolume(const Asura_Matrix_3x3 &xViewOri, const Asura_Vector_3 &xDirection)
{
    Asura_Vector_3 xLookDir(xViewOri.e13, xViewOri.e23, xViewOri.e33);
    float fVerticalFOV = Asura_Maths::Cosine(Asura_Camera::GetVerticalFieldOfView() / 2.0f);
    float fHorizontalFOV = Asura_Maths::Cosine(Asura_Camera::GetHorizontalFieldOfView() / 2.0f);
    Asura_Vector_3 xDirectionPlanar(xDirection);
    xDirectionPlanar.y = 0.0f;
    xDirectionPlanar.Normalise();
    Asura_Vector_3 xLookAtPlanar(xLookDir);
    xLookAtPlanar.y = 0.0f;
    xLookAtPlanar.Normalise();
    if (xLookAtPlanar * xDirectionPlanar < fHorizontalFOV) {
        return false;
    } else {
        Asura_Vector_3 xLocalX(xViewOri.e11, xViewOri.e21, xViewOri.e31);
        xLocalX.Normalise();
        xDirectionPlanar = xDirection - (xLocalX * (xDirection * xLocalX));
        xDirectionPlanar.Normalise();
        if (xLookDir * xDirectionPlanar < fVerticalFOV) {
            return false;
        } else {
            return true;
        }
    }
}
