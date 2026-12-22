#pragma once

class Asura_Euler_3;
template <typename T> class Asura_Graph;
class Asura_Matrix_3x3;
class Asura_Vector_3;
class Sniper2_ClientEntity_Actor;

// pdbx: 0x24793, 1052 bytes, vtable 0x01A0B8C0
class Sniper2_Actor_Camera {
public:
    enum Camera_Mode {
        THIRD_PERSON_CAM = 0,
        FIRST_PERSON_CAM = 1,
        ADS_CAM = 2,
        THROW_CAM = 3,
        NUM_CAM_MODES = 4,
    };
    Sniper2_Actor_Camera(unsigned int uOwnerGuid);
    Sniper2_Actor_Camera(const Sniper2_Actor_Camera &xOther);
    virtual ~Sniper2_Actor_Camera(); // vtable +0x00
    void Initialise(const Sniper2_Actor_Camera &xOther);
    virtual void Update(); // vtable +0x04
    void UpdateCameraOri(Asura_Euler_3 &xNewEuler, float fInterpRate);
    // match: 0x0170FCF0
    // Sniper2_Actor_Camera::SwapXOffset
    void SwapXOffset() { m_bXOffsetSwapped = !m_bXOffsetSwapped; }
    void SetSwapXOffset(bool);
    void SetScopePinchFOVAngleAndTime(const float fPinchFOVAngle, const float fPinchFOVTime);
    void SetEmergedReturnPosAndOri(const Asura_Vector_3 &xReturnPos, const Asura_Matrix_3x3 &xReturnOri);
    void InitialiseTransition(bool bUseTransition);
    // match: 0x0176E2D0
    void SetOwnerGuid(const unsigned int uGuid) { m_uOwnerGuid = uGuid; }
    void SetCurrentMode(Sniper2_Actor_Camera::Camera_Mode eMode, bool bUseTransition);
    void SetCameraPosition(const Asura_Vector_3 &xPos);
    void SetCameraEuler(const Asura_Euler_3 &xEuler);
    void SetCameraOrientation(const Asura_Matrix_3x3 &xOri);
    // match: 0x015BBC40
    void SetFallHeightOffset(const float fHeight) { m_fFallHeightOffset = fHeight; }
    void SetDirectionToOrientTo(const Asura_Vector_3 &xDirection);
    void SetZoomScale(const float fZoomScale, bool bInstant);
    void SetOffsetPosition(const Asura_Vector_3 &);
    // match: 0x0176E320
    void SetFollowCam(bool bIsActive) { m_bIsFollowCam = bIsActive; }
    // match: 0x0176E370
    void SetRemoteCam(bool bIsActive) { m_bIsRemoteCam = bIsActive; }
    float GetCurrentZoom() const;
    float GetMaxZoom() const;
    // match: 0x0176DFD0
    unsigned int GetOwnerGuid() const { return m_uOwnerGuid; }
    // match: 0x016CBB00
    Sniper2_Actor_Camera::Camera_Mode GetCurrentMode() const { return m_eCurrentMode; }
    // match: 0x01714E70
    // Sniper2_Actor_Camera::GetPreviousMode
    Sniper2_Actor_Camera::Camera_Mode GetPreviousMode() const { return m_ePreviousMode; }
    float GetCameraFOV() const { return m_fCameraFOV; } // match: 0x0156CE40
    // match: 0x01716110
    // Sniper2_Actor_Camera::GetDefaultCameraFOV
    float GetDefaultCameraFOV() const { return m_fDefaultCameraFOV; }
    float GetMoveEulerY() const;
    float GetCamHeightFactor() const;
    float GetPeekAngleLimit() const;
    const Asura_Euler_3 &GetCameraEuler() const { return m_xCameraEuler; } // match: 0x0154BB10
    // match: 0x014F2960
    const Asura_Vector_3 &GetCameraPosition() const { return m_xCameraPosition; }
    // match: 0x014F29A0
    const Asura_Matrix_3x3 &GetCameraOrientation() const { return m_xCameraOrientation; }
    virtual bool GetCameraNearClipOverride(float *pfNearClip) const; // vtable +0x08
    bool GetAudioListenerPositionOverride(Asura_Vector_3 *pxListenerPos) const;
    // match: 0x01673740
    bool IsInTransition() const { return m_bInTransition; }
    // match: 0x01714EB0
    // Sniper2_Actor_Camera::GetTransitionProgression
    float GetTransitionProgression() const { return m_fADSProgression; }
    bool GetInScopeTransition() const;
    bool GetInADSTransition() const;
    const Asura_Vector_3 &GetCameraDirection() const { return m_xCameraDirection; } // match: 0x0155B4C0
    const Asura_Vector_3 &GetPreviousCameraDirection() const { return m_xPreviousCameraDirection; } // match: 0x01570EA0
    void SetCameraDirection(const Asura_Vector_3 &xDirection);
    void InitialiseCameraDirection(const Asura_Vector_3 &xDirection);
    void PostSetCamera();
    const Asura_Vector_3 &GetOffsetDelta() const;
    static void AddConsoleCmdsAndVars();
protected:
    void TransitionCameraModes(const Sniper2_ClientEntity_Actor &xOwnerActor);
    void UpdateThirdPerson(const Sniper2_ClientEntity_Actor &xOwnerActor);
    void UpdateFirstPerson(const Sniper2_ClientEntity_Actor &xOwnerActor);
    void UpdateBulletCam(const Sniper2_ClientEntity_Actor &);
    void UpdateADSCam(const Sniper2_ClientEntity_Actor &xOwnerActor);
    const Asura_Vector_3 GetFirstPersonCameraOffset(const Sniper2_ClientEntity_Actor &xActor) const;
    void InterpolatePosition(const Asura_Vector_3 &xCollisionPoint, const Asura_Vector_3 &xDesiredCollDir, const Asura_Vector_3 &xDesiredOffsetPos, float fAllowedDist);
    void UpdateScopePinchFOV();
    void UpdatePhysics(const Sniper2_ClientEntity_Actor &xOwnerActor, const Asura_Vector_3 &xCollisionPoint, const Asura_Vector_3 &xDesiredOffsetPos, Asura_Vector_3 &xDirection, float &fAllowedDist) const;
    float GetZoomFromScale();
    static bool Cmd_SetCameraGuid(unsigned int uGuid, bool bInterrogate, bool bHelp);
    static bool Cmd_UseRemoteCamera(bool bActivate, bool bInterrogate, bool bHelp);
    static void SetFollowGuid(unsigned int uGuid, bool bFollowLookDirection);
    /* 0x0004 */ unsigned int m_uOwnerGuid;
    /* 0x0008 */ bool m_bFirstUpdate;
    /* 0x0009 */ bool m_bInTransition;
    /* 0x000A */ bool m_bTransitionFirstUpdate;
    /* 0x000B */ bool m_bXOffsetSwapped;
    /* 0x000C */ bool m_bEmergedRight;
    /* 0x000D */ bool m_bEmergedTop;
    /* 0x000E */ bool m_bJustReturnedToCover;
    /* 0x0010 */ Sniper2_Actor_Camera::Camera_Mode m_eCurrentMode;
    /* 0x0014 */ Sniper2_Actor_Camera::Camera_Mode m_ePreviousMode;
    /* 0x0018 */ float m_fHeightInterpRate;
    /* 0x001C */ float m_fCollisionInterpInRate;
    /* 0x0020 */ float m_fCollisionInterpOutRate;
    /* 0x0024 */ float m_fDefaultCameraFOV;
    /* 0x0028 */ float m_fCameraFOV;
    /* 0x002C */ float m_fCamDistToCollPoint;
    /* 0x0030 */ float m_fMaxCamHeightIncrease;
    /* 0x0034 */ float m_fPeekAngleLimit;
    /* 0x0038 */ float m_fZoomScale;
    /* 0x003C */ float m_fTransitionTimer;
    /* 0x0040 */ float m_fADSProgression;
    /* 0x0044 */ float m_fMinZoom;
    /* 0x0048 */ float m_fMaxZoom;
    /* 0x004C */ float m_fADSZoom;
    /* 0x0050 */ float m_fCurrentZoom;
    /* 0x0054 */ Asura_Graph<float> *m_pxScopeZoomCurve;
    /* 0x0058 */ Asura_Graph<float> *m_pxBinocularsZoomCurve;
    /* 0x005C */ float m_fFallHeightOffset;
    /* 0x0060 */ Asura_Vector_3 m_xCameraDirection;
    /* 0x006C */ Asura_Vector_3 m_xPreviousCameraDirection;
    /* 0x0078 */ Asura_Vector_3 m_xPivotOffset;
    /* 0x0084 */ Asura_Vector_3 m_xPivotOffsetCrouching;
    /* 0x0090 */ Asura_Vector_3 m_xPivotOffsetStanding;
    /* 0x009C */ Asura_Vector_3 m_xPivotOffsetFalling;
    /* 0x00A8 */ Asura_Vector_3 m_xPivotOffsetProne;
    /* 0x00B4 */ Asura_Vector_3 m_xPivotOffsetCover;
    /* 0x00C0 */ Asura_Vector_3 m_xPivotOffsetPeeking;
    /* 0x00CC */ Asura_Vector_3 m_xPivotOffsetMounted;
    /* 0x00D8 */ Asura_Vector_3 m_xPivotOffsetADS;
    /* 0x00E4 */ Asura_Vector_3 m_xPivotOffsetADSCrouching;
    /* 0x00F0 */ Asura_Vector_3 m_xPivotOffsetADSStanding;
    /* 0x00FC */ Asura_Vector_3 m_xPivotOffsetADSProne;
    /* 0x0108 */ Asura_Vector_3 m_xPivotOffsetIncapacitated;
    /* 0x0114 */ Asura_Vector_3 m_xPivotOffsetThrow;
    /* 0x0120 */ Asura_Vector_3 m_xPivotOffsetThrowCrouch;
    /* 0x012C */ Asura_Vector_3 m_xPivotOffsetThrowProne;
    /* 0x0138 */ Asura_Vector_3 m_xLastCameraOffset;
    /* 0x0144 */ Asura_Vector_3 m_xCameraOffset;
    /* 0x0150 */ Asura_Vector_3 m_xCameraOffsetCrouching;
    /* 0x015C */ Asura_Vector_3 m_xCameraOffsetCrouchMoving;
    /* 0x0168 */ Asura_Vector_3 m_xCameraOffsetStanding;
    /* 0x0174 */ Asura_Vector_3 m_xCameraOffsetFalling;
    /* 0x0180 */ Asura_Vector_3 m_xCameraOffsetProne;
    /* 0x018C */ Asura_Vector_3 m_xCameraOffsetCover;
    /* 0x0198 */ Asura_Vector_3 m_xCameraOffsetPeeking;
    /* 0x01A4 */ Asura_Vector_3 m_xCameraOffsetMounted;
    /* 0x01B0 */ Asura_Vector_3 m_xCameraOffsetADS;
    /* 0x01BC */ Asura_Vector_3 m_xCameraOffsetADSCrouching;
    /* 0x01C8 */ Asura_Vector_3 m_xCameraOffsetADSEmergedLeft;
    /* 0x01D4 */ Asura_Vector_3 m_xCameraOffsetADSCrouchMoving;
    /* 0x01E0 */ Asura_Vector_3 m_xCameraOffsetADSStanding;
    /* 0x01EC */ Asura_Vector_3 m_xCameraOffsetADSProne;
    /* 0x01F8 */ Asura_Vector_3 m_xCameraOffsetFP;
    /* 0x0204 */ Asura_Vector_3 m_xCameraOffsetFPCrouching;
    /* 0x0210 */ Asura_Vector_3 m_xCameraOffsetFPStanding;
    /* 0x021C */ Asura_Vector_3 m_xCameraOffsetFPProne;
    /* 0x0228 */ Asura_Vector_3 m_xCameraOffsetIncapacitated;
    /* 0x0234 */ Asura_Vector_3 m_xCameraOffsetWindow;
    /* 0x0240 */ Asura_Vector_3 m_xCameraOffsetThrow;
    /* 0x024C */ Asura_Vector_3 m_xCameraOffsetThrowCrouch;
    /* 0x0258 */ Asura_Vector_3 m_xCameraOffsetThrowProne;
    /* 0x0264 */ Asura_Vector_3 m_xCameraPosition;
    /* 0x0270 */ Asura_Vector_3 m_xTransitionStartPos;
    /* 0x027C */ Asura_Vector_3 m_xCurrentOffset;
    /* 0x0288 */ Asura_Vector_3 m_xPreviousOffset;
    /* 0x0294 */ Asura_Vector_3 m_xOffsetDelta;
    /* 0x02A0 */ float m_fPreviousCameraFOV;
    /* 0x02A4 */ bool m_bOffsetEmerged;
    /* 0x02A5 */ bool m_bOffsetWasEmerged;
    /* 0x02A8 */ Asura_Vector_3 m_xCollisionPoint;
    /* 0x02B4 */ Asura_Vector_3 m_xCollisionPointCrouching;
    /* 0x02C0 */ Asura_Vector_3 m_xCollisionPointCrouchMoving;
    /* 0x02CC */ Asura_Vector_3 m_xCollisionPointStanding;
    /* 0x02D8 */ Asura_Vector_3 m_xCollisionPointFalling;
    /* 0x02E4 */ Asura_Vector_3 m_xCollisionPointProne;
    /* 0x02F0 */ Asura_Vector_3 m_xCollisionPointMounted;
    /* 0x02FC */ Asura_Vector_3 m_xCollisionPointIncapacitated;
    /* 0x0308 */ Asura_Vector_3 m_xOffsetPeekingRight;
    /* 0x0314 */ Asura_Vector_3 m_xOffsetPeekingLeft;
    /* 0x0320 */ Asura_Vector_3 m_xMoveNormal;
    /* 0x032C */ Asura_Vector_3 m_xMoveDirection;
    /* 0x0338 */ Asura_Vector_3 m_xEmergedCoverReturnPoint;
    /* 0x0344 */ Asura_Matrix_3x3 m_xEmergedCoverReturnOrientation;
    /* 0x0368 */ Asura_Vector_3 m_xCoverRestPoint;
    /* 0x0374 */ Asura_Euler_3 m_xMoveCamEuler;
    /* 0x0380 */ Asura_Euler_3 m_xCameraEuler;
    /* 0x038C */ Asura_Euler_3 m_xNewCameraEuler;
    /* 0x0398 */ Asura_Matrix_3x3 m_xCameraOrientation;
    /* 0x03BC */ bool m_bIsFollowCam;
    /* 0x03BD */ bool m_bIsRemoteCam;
    /* 0x03C0 */ float m_fPinchFOVAngle;
    /* 0x03C4 */ float m_fPinchFOVTime;
    /* 0x03C8 */ float m_fPinchFOVTimer;
    /* 0x03CC */ float m_fPinchFOVStoredOldFOV;
    /* 0x03D0 */ float m_fMaxRunSpeed;
    /* 0x03D4 */ float m_fMinRunSpeed;
    /* 0x03D8 */ float m_fLastSprintBOBFOVAdjust;
    /* 0x03DC */ float m_fSprintBOBAmountX;
    /* 0x03E0 */ float m_fSprintBOBAmountY;
    /* 0x03E4 */ float m_fSprintBOBAmountZ;
    /* 0x03E8 */ float m_fSprintBOBFOVPinch;
    /* 0x03EC */ Asura_Vector_3 m_xSprintCameraOffset;
    /* 0x03F8 */ float m_fSprintBOBFOVDelay;
    /* 0x03FC */ float m_fSprintBOBFOVDelayTimer;
    /* 0x0400 */ float m_fSprintBOBFOVTimeIn;
    /* 0x0404 */ float m_fSprintBOBFOVTimer;
    /* 0x0408 */ float m_fZoomLerpRate;
    /* 0x040C */ float m_fCameraTransitionTime;
    /* 0x0410 */ float m_fADS_CameraTransitionTimeStationary;
    /* 0x0414 */ float m_fFP_CameraTransitionTimeStationary;
    /* 0x0418 */ float m_fFP_CameraTransitionTimeMoving;
};

// match: 0x01777690
inline void Sniper2_Actor_Camera::SetCameraPosition(const Asura_Vector_3 &xPos) { m_xCameraPosition = xPos; }

// match: 0x017776F0
inline void Sniper2_Actor_Camera::SetCameraOrientation(const Asura_Matrix_3x3 &xOri) { m_xCameraOrientation = xOri; }
