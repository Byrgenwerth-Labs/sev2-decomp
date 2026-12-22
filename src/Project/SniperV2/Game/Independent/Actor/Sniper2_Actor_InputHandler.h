#pragma once

#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Input/Asura_ControlMap.h"
#include "Input/Asura_ControlMapping.h"

class Asura_Chunk_Stream;
class Asura_Euler_3;
class Asura_Message;
class Asura_Vector_3;
class Sniper2_ClientEntity_Actor;

// pdbx: 0x2471E, 360 bytes
class Sniper2_Actor_InputHandler {
public:
    enum INPUT_MAPPINGS {
        LOOK_LEFT_RIGHT = 0,
        LOOK_UP_DOWN = 1,
        LOOK_LEFT_RIGHT_ADS = 2,
        LOOK_UP_DOWN_ADS = 3,
        LOOK_LEFT_RIGHT_SCOPED = 4,
        LOOK_UP_DOWN_SCOPED = 5,
        LOOK_LEFT_RIGHT_TURRET = 6,
        LOOK_UP_DOWN_TURRET = 7,
        LOOK_LEFT_RIGHT_EMPTYLUNG = 8,
        LOOK_UP_DOWN_EMPTYLUNG = 9,
        FORWARDS_BACKWARDS = 10,
        STRAFE_LEFT_RIGHT = 11,
        ZOOM_IO = 12,
        ADS_OR_SCOPE = 13,
        ADS_ONLY = 14,
        BINOCULARS = 15,
        TOGGLE_PAUSED = 16,
        TOGGLE_DVS = 17,
        FREEZE_TIME_TOGGLE = 18,
        STEP_TIME = 19,
        SKIP_CUTSCENE = 20,
        SELECT_LAST_WEAPON = 21,
        SELECT_NEXT_WEAPON = 22,
        SELECT_WEAPON_RIFLE = 23,
        SELECT_WEAPON_PISTOL = 24,
        SELECT_WEAPON_OTHER = 25,
        SELECT_LAST_ITEM = 26,
        SELECT_NEXT_ITEM = 27,
        SLOW = 28,
        FAST = 29,
        TOGGLE_CROUCH = 30,
        TOGGLE_PRONE = 31,
        RELOAD = 32,
        PRIMARY_ATTACK = 33,
        PRIMARY_ATTACK_ONPRESS = 34,
        USE_ITEM = 35,
        USE_ITEM_ONPRESS = 36,
        CONTEXT_MOVES = 37,
        OBJECTIVES = 38,
        COMPASS = 39,
        MP_GAME_CHAT = 40,
        CAMERA_NEXT = 41,
        CAMERA_PREVIOUS = 42,
        RESPAWN = 43,
        EMPTY_LUNG = 44,
        INTERACT = 45,
        ENTER_EXIT_COVER = 46,
        CAMERA_OFFSET_SWAP = 47,
        MP_GAME_TEAM_CHAT = 48,
        CARRY_CORPSE = 49,
        PICKUP = 50,
        ZOOM_IN_TAP = 51,
        ZOOM_OUT_TAP = 52,
        SCOPE_ADS_TOGGLE = 53,
        SELECT_DIRECT_LAST_WEAPON = 54,
        SELECT_DIRECT_NEXT_WEAPON = 55,
        ZOOM_IN = 56,
        ZOOM_OUT = 57,
        ENVIRONMENTAL_TAG = 58,
        ADS_OR_SCOPE_TOGGLE = 59,
        ADS_ONLY_TOGGLE = 60,
        SELECT_GRENADE = 61,
        SEARCH = 62,
        BINOCULARS_TOGGLE = 63,
        NUM_INPUT_MAPPINGS = 64,
    };
    enum AIMING_TYPE {
        AT_INVALID = 0,
        AT_NOT_AIMING = 1,
        AT_ADS = 2,
        AT_SCOPE = 3,
        AT_BINOCULARS = 4,
        AT_THROW = 5,
    };
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
















































































    Sniper2_Actor_InputHandler(const unsigned int uOwnerGuid);
private:
    Sniper2_Actor_InputHandler();
    Sniper2_Actor_InputHandler(const Sniper2_Actor_InputHandler &);
public:
    ~Sniper2_Actor_InputHandler();
    void Reset();
    void UpdateCurrentControlMap();
    Asura_Message *Update(unsigned int uPuppetGuid);
    // match: 0x01684E50
    void SetOwnerPuppetGuid(unsigned int uOwnerPuppetGuid) { m_uOwnerPuppetGuid = uOwnerPuppetGuid; }
    // match: 0x015A0660
    const Asura_Vector_3 &GetMovementInput() const { return m_xMovementInput; }
    // match: 0x0171E6B0
    const Asura_Vector_3 &GetUnmodifiedInput() const { return m_xTrueInput; }
    const Asura_Euler_3 &GetLookInput() const;
    float GetControlMapValue(const unsigned int uMapping) const;
    // match: 0x0154B9D0
    bool GetInteractControlConsumed() const { return m_bInteractControlConsumed; }
    // match: 0x016D7D50
    bool GetFireControlConsumed() const { return m_bFireControlConsumed; }
    void SetFireControlConsumed() { m_bFireControlConsumed = true; } // match: 0x01725A20
    void SetInteractControlConsumed();
    Asura_ControlMap &GetMapFirstPerson();
    Asura_ControlMap &GetMapSpectator();
    Asura_ControlMap &GetMapBulletCam();
    Asura_ControlMap &GetMapCutscene();
    const Asura_ControlMap *GetCurrentControlMap() const;
    void SetControlDisabled(const unsigned int uMapping, const bool bDisabled);
    bool GetIsControlDisabled(const unsigned int uMapping) const;
    void ResetControlMappings();
    void RefreshBlueprintData();
    bool IsIdle() const;
    bool IsIdleForAutoCenter() const;
    void TriggerWeaponRecoil(float fRecoilStrength);

    // match: 0x0171E6F0
    bool IsRunningAgainstWall() const { return m_bRunningAtWall; }
    Sniper2_MovementSpeed GetInputSpeed() const { return static_cast<Sniper2_MovementSpeed>(m_eInputSpeed); } // match: 0x0171E740
    // match: 0x0154BA20
    bool IsAimingDownSights() const { return m_eCurrentAim == AT_ADS; }
    // match: 0x0154BA70
    bool LookingThroughBins() const { return m_eCurrentAim == AT_BINOCULARS; }
    // match: 0x0154BAC0
    bool IsScoped() const { return m_eCurrentAim == AT_SCOPE; }
    // match: 0x01554980
    void SetIsUsingSpectatorOrKillCam(bool bUse) { m_bUsingSpectatorOrKillCam = bUse; }
    // match: 0x01681550
    bool IsUsingSpectatorOrKillCam() { return m_bUsingSpectatorOrKillCam; }
    static void AddConsoleVars();
    // match: 0x015537D0
    void RequestAimType(Sniper2_Actor_InputHandler::AIMING_TYPE eType) { m_eRequestedAim = eType; }

    // match: 0x01684B50
    void ForceAimType(Sniper2_Actor_InputHandler::AIMING_TYPE eType) { SetAimType(eType); m_eRequestedAim = eType; }
    // match: 0x01684BC0
    void ClearPendingWeaponChange() { m_uCycledWeapon = 0; m_fWeaponCycleTimer = 0.0f; }




    // match: 0x01725A80
    Sniper2_Actor_InputHandler::AIMING_TYPE GetRequestedAim() const { return m_eRequestedAim; }
    unsigned short GetKeyOrAxisForControl(unsigned int uControlID, unsigned int &uCurrentControllerIndex, ASURA_CONTROL_MAPPING_TYPES &eControlType, bool &bIsAxis, bool bUseAxisNegativeID) const;
    unsigned short GetKeyOrAxisForControl(const Asura_ControlMapping &xCurrentMapping, ASURA_CONTROL_MAPPING_TYPES &eControlType, bool &bIsAxis, bool bUseAxisNegativeID) const;
    static unsigned int GetControlMappingHash(unsigned int uIndex);
    void PopControlsIfNecessary();
    void LockZoom(unsigned int uTarget, float fCone);
    void LockCamera(unsigned int uTarget, float fCone);
    void UnlockCamera();
    void WriteToChunkStream(Asura_Chunk_Stream &xChunkStream);
    void ReadFromChunkStream(Asura_Chunk_Stream &xChunkStream);
protected:
    void PushControlsIfNecessary(Asura_ControlMap *pxControlMap);
    /* 0x0000 */ unsigned int m_uOwnerGuid;
    /* 0x0004 */ unsigned int m_uOwnerPuppetGuid;
    /* 0x0008 */ Asura_Vector_3 m_xMovementInput;
    /* 0x0014 */ Asura_Vector_3 m_xTrueInput;
    /* 0x0020 */ Asura_Euler_3 m_xLookInput;
    static float s_fSavedTimeScale;
    /* 0x002C */ Asura_ControlMap m_xMapFirstPerson;
    /* 0x0048 */ Asura_ControlMap m_xMapCutscene;
    /* 0x0064 */ Asura_ControlMap m_xMapSpectatorCam;
    /* 0x0080 */ Asura_ControlMap m_xMapBulletCam;
    /* 0x009C */ Asura_ControlMap *m_pxCurrentControlMap;
    /* 0x00A0 */ bool m_abControlDisableFlags[64];
    /* 0x00E0 */ float m_fTurnSize;
    /* 0x00E4 */ Asura_Vector_2 m_xScopeWobbleOffset;
    /* 0x00EC */ float m_fScopeWobbleXPhase;
    /* 0x00F0 */ float m_fScopeWobbleYPhase;
    /* 0x00F4 */ float m_fScopeWobbleScale;
    /* 0x00F8 */ float m_fScopeWobblePause;
    /* 0x00FC */ float m_fScopeRecoil;
    /* 0x0100 */ Asura_Vector_2 m_xScopeKick;
    /* 0x0108 */ Asura_Vector_2 m_xScopeKickVelocity;
    /* 0x0110 */ float m_fScopeKickLastHealth;
    static float s_fScopeTurnInputThreshold;
    static float s_fScopeTurnAngleThreshold;
    static float s_fScopeWobbleResumeDelay;
    static float s_fScopeStandRecoilBoost;
    static float s_fScopeHRRecoilBoost;
    static float s_fScopeDamageKickMin;
    static float s_fScopeDamageKickMax;
    static float s_fScopeSpring;
    static float s_fScopeDamp;
    static float s_fScopeXFreq;
    static float s_fScopeXFreqHRBoost;
    static float s_fScopeXFreqStandBoost;
    static float s_fScopeYFreq;
    static float s_fScopeYFreqHRBoost;
    static float s_fScopeYFreqStandBoost;
    static float s_fScopeXAmp;
    static float s_fScopeXAmpHRBoost;
    static float s_fScopeYAmp;
    static float s_fTimeInLockedAirlock;
    /* 0x0114 */ Asura_Vector_2 m_xScopeMomentum;
    /* 0x011C */ Sniper2_Actor_InputHandler::AIMING_TYPE m_eCurrentAim;
    /* 0x0120 */ Sniper2_Actor_InputHandler::AIMING_TYPE m_ePreviousAim;
    /* 0x0124 */ float m_fTimeInAim;
    /* 0x0128 */ Sniper2_Actor_InputHandler::AIMING_TYPE m_eRequestedAim;
    /* 0x012C */ bool m_bScopeADSToggled;
    /* 0x012D */ bool m_bScopeToggled;
    /* 0x012E */ bool m_bADSToggled;
    /* 0x012F */ bool m_bBinsToggled;
    /* 0x0130 */ float m_fCurrentWeaponZoom;
    /* 0x0134 */ unsigned int m_uCycledWeapon;
    /* 0x0138 */ float m_fWeaponCycleTimer;
    /* 0x013C */ bool m_bLockCamera;
    /* 0x013D */ bool m_bLockZoom;
    /* 0x0140 */ unsigned int m_uLockZoomTarget;
    /* 0x0144 */ float m_fLockZoomCone;
    /* 0x0148 */ bool m_bUsingSpectatorOrKillCam;
    /* 0x014C */ float m_fSprintTimer;
    /* 0x0150 */ float m_fMaxSprintTime;
    /* 0x0154 */ float m_fSprintCoolDownTime;
    /* 0x0158 */ float m_fSprintCoolDownTimer;
    /* 0x015C */ float m_fSprintCameraTurnSpeedReduction;
    /* 0x0160 */ bool m_bSprintCoolDown;
    void UpdateLookInput(Sniper2_ClientEntity_Actor &xClient);
    void UpdateMovementInput(Sniper2_ClientEntity_Actor &xClient);
    void UpdateMovement(Sniper2_ClientEntity_Actor &xClient);
    void UpdateWeapons(Sniper2_ClientEntity_Actor &xClient);
    void UpdateItems(Sniper2_ClientEntity_Actor &xClient);
    void UpdateAiming(Sniper2_ClientEntity_Actor &xClient);
    void UpdateScopeDrift(Asura_Euler_3 &xAim, Sniper2_ClientEntity_Actor &xClient);
    void UpdateZoom(Sniper2_ClientEntity_Actor &xClient);
    void ResetLookAndMovement();
    void ResetScopeDrift();
    void ResetZoom();
    void UpdateInteractions(Sniper2_ClientEntity_Actor &xClient);
    float GetZoomLookSpeedModifier(Sniper2_ClientEntity_Actor &xClient);
    Asura_Message *CreatePlayerCommandMessageToServer(const Sniper2_ClientEntity_Actor &xClient) const;
    void Platform_InitialiseControlMap();
    const Asura_ControlMapping *Platform_GetCorrectControlMapping(unsigned int uControlID, unsigned int &uCurrentControllerIndex) const;
    static unsigned int s_auInputMappingHashes[64];
private:
    union {
        /* 0x0164 */ unsigned int m_uFlags;
        struct {
            /* 0x0164:0 */ unsigned int m_bInvertedLook : 1;
            /* 0x0164:1 */ unsigned int m_eInputSpeed : 3;
            /* 0x0164:4 */ unsigned int m_bRunningAtWall : 1;
            /* 0x0164:5 */ unsigned int m_bProneAcknowledged : 1;
            /* 0x0164:6 */ unsigned int m_bInteractControlConsumed : 1;
            /* 0x0164:7 */ unsigned int m_bFireControlConsumed : 1;
        };
    };
    Sniper2_Actor_InputHandler &operator=(const Sniper2_Actor_InputHandler &);
    void SetAimType(Sniper2_Actor_InputHandler::AIMING_TYPE eType);
    static float s_fBaseTurnSpeed;
    static float s_fLookAssistFarRange;
    static float s_fLookAssistNearRange;
    static float s_fLookAssistOuterMultiplier;
    static float s_fLookAssistInnerMultiplier;
    static bool s_bDefaultZoomEnabled;
    static bool s_bRunAtWallEnabled;
    static float s_fAnimatorTurnSpeedScaleX;
    static float s_fAnimatorTurnSpeedScaleY;
public:
};
