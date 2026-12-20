#pragma once

#include "Camera/Sniper2_Actor_Camera.h"

class Asura_Matrix_3x3;
class Asura_Vector_3;
class Sniper2_ClientEntity_ViewPoint;
class Sniper2_EntityDamage_ApplyToEntity;

// guess: Sniper2_Dynamic_Audio_State: read by 61 modules; narrowest common header (61 readers)
// pdbx: 0xB251, 4 bytes
enum Sniper2_Dynamic_Audio_State {
    PASSIVE = 0,
    SUSPICIOUS = 1,
    ALERT = 2,
    ATTACKING = 3,
    NUM_DYNAMIC_AUDIO_STATES = 4,
};

// guess: Sniper2_Spectator_Camera: out-of-line functions in Sniper2_Spectator_Camera.cpp (10)
// pdbx: 0x247B0, 1116 bytes, vtable 0x01A0DA74
class Sniper2_Spectator_Camera : public Sniper2_Actor_Camera {
public:
    enum Spectator_Mode {
        FOLLOW_CAM = 0,
        VIEWPOINT_CAM = 1,
        DEATH_CAM = 2,
        NUM_CAM_MODES = 3,
    };
    enum DeathCam_Phase {
        LOOK_AT_CORPSE = 0,
        LOOK_AT_CORPSE_AFTER_BC = 1,
        TRACK_KILLER = 2,
        CORPSE_CAM = 3,
        NUM_MODES = 4,
    };
    Sniper2_Spectator_Camera(unsigned int uOwnerGuid);
    Sniper2_Spectator_Camera(const Sniper2_Actor_Camera &xExistingCam);
    virtual ~Sniper2_Spectator_Camera();
    virtual void Update();
    void InitialiseDeathCam(const Sniper2_EntityDamage_ApplyToEntity &xDamage, Sniper2_Spectator_Camera::DeathCam_Phase ePhase);
protected:
    void UpdateFollowPlayer();
    void UpdateViewPoint();
    void UpdateDeathCam();
private:
    void UpdateTracking(const Sniper2_ClientEntity_ViewPoint *pxView, Asura_Matrix_3x3 &xOrientation);
    bool IsVectorInViewVolume(const Asura_Matrix_3x3 &xViewOri, const Asura_Vector_3 &xDirection);
    /* 0x041C */ unsigned int m_uSpectatorCamGuid;
    /* 0x0420 */ unsigned int m_uTrackingActorGuid;
    /* 0x0424 */ float m_fTrackingTargetHiddenTimer;
    /* 0x0428 */ float m_fTrackTargetTimer;
    /* 0x042C */ Sniper2_Spectator_Camera::Spectator_Mode m_eSpectatorMode;
    /* 0x0430 */ bool m_bGetNextCam;
    /* 0x0431 */ bool m_bGetPreviousCam;
    /* 0x0434 */ Sniper2_Spectator_Camera::DeathCam_Phase m_eDeathCamPhase;
    /* 0x0438 */ float m_fDeathCamLookBodyTimer;
    /* 0x043C */ float m_fDeathCamLookAttackerTimer;
    /* 0x0440 */ float m_fDeathCamDistLimitForZoom;
    /* 0x0444 */ float m_fDeathCamZoomLevel;
    /* 0x0448 */ float m_fDeathCamZoomSpeed;
    /* 0x044C */ float m_fDeathCamTurnSpeed;
    /* 0x0450 */ Asura_Vector_3 m_xDeathCamLastGoodDir;
public:
    typedef Sniper2_Actor_Camera PARENT;
};
