#pragma once

#include "Core/Maths/Asura_Interpolator.h"
#include "Vehicle/Sniper2_Vehicle_AnimationHandler.h"

class Asura_AnimationController_Animation;
class Asura_Message;
class Sniper2_ClientEntity_Vehicle;

// guess: Sniper2_ArmouredCar_AnimationHandler: out-of-line functions in Sniper2_ArmouredCar_AnimationHandler.cpp (23)
// pdbx: 0xEAEA, 216 bytes, vtable 0x01A10518
class Sniper2_ArmouredCar_AnimationHandler : public Sniper2_Vehicle_AnimationHandler {
public:
    enum TurretAnimDirection {
        TURRET_DIRECTION_NONE = 0,
        TURRET_DIRECTION_LEFT = 1,
        TURRET_DIRECTION_RIGHT = 2,
    };
    typedef Sniper2_Vehicle_AnimationHandler PARENT;
    Sniper2_ArmouredCar_AnimationHandler(Sniper2_ClientEntity_Vehicle &xOwner);
    virtual ~Sniper2_ArmouredCar_AnimationHandler();
    virtual void Initialise();
    virtual void Shutdown();
    virtual void UpdateSkin();
    virtual void Reset();
    virtual void Update();
    virtual void Render() const;
    virtual void HandleMessage(const Asura_Message *pxMessage);
    virtual void DestroyBoneDataModifiers();
    virtual void RenderDebugInfo();
private:
    void UpdateWheelMoveAnims();
    void PauseWheelAnims();
    void PlayWheelAnims();
    void SetWheelAnimDuration(float fDuration);
    void UpdateWheelTurnAnims();
    void StopTurnAnims();
    void UpdateMoveAnim();
    void UpdateTurretGunElevationAnims();
    void UpdateTurretTurnAnims();
    float GetAnimationTime(float fTargetTime);
    float GetSecondaryAnimationTime();
    void PlayExhaustStartupPFX();
    /* 0x0014 */ Asura_AnimationController_Animation *m_pxIdleAnimController;
    /* 0x0018 */ Asura_AnimationController_Animation *m_pxBackLeftWheelAnimController;
    /* 0x001C */ Asura_AnimationController_Animation *m_pxBackRightWheelAnimController;
    /* 0x0020 */ Asura_AnimationController_Animation *m_pxFrontLeftWheelAnimController;
    /* 0x0024 */ Asura_AnimationController_Animation *m_pxFrontRightWheelAnimController;
    /* 0x0028 */ Asura_AnimationController_Animation *m_pxFrontWheelsTurnAnimController;
    /* 0x002C */ Sniper2_Vehicle_BoneDataModifier_Tracks *m_pxFrontLeftWheelModifier;
    /* 0x0030 */ Sniper2_Vehicle_BoneDataModifier_Tracks *m_pxFrontRightWheelModifier;
    /* 0x0034 */ Sniper2_Vehicle_BoneDataModifier_Tracks *m_pxBackLeftWheelModifier;
    /* 0x0038 */ Sniper2_Vehicle_BoneDataModifier_Tracks *m_pxBackRightWheelModifier;
    /* 0x003C */ Asura_AnimationController_Animation *m_pxTurretAnimController;
    /* 0x0040 */ Asura_AnimationController_Animation *m_pxTurretElevationAnimController;
    /* 0x0044 */ Asura_AnimationController_Animation *m_pxSecTurretElevationAnimController;
    /* 0x0048 */ Asura_AnimationController_Animation *m_pxMoveAnimController;
    /* 0x004C */ Sniper2_ArmouredCar_AnimationHandler::TurretAnimDirection m_eCurrentDirectionState;
    /* 0x0050 */ Sniper2_ArmouredCar_AnimationHandler::TurretAnimDirection m_eTargetDirectionState;
    /* 0x0054 */ Sniper2_ArmouredCar_AnimationHandler::TurretAnimDirection m_eLastDirectionState;
    /* 0x0058 */ float m_fWheelsAnimDuration;
    /* 0x005C */ float m_fMaxVelocity;
    /* 0x0060 */ float m_fTurretSpeed;
    /* 0x0064 */ float m_fMinGunElevation;
    /* 0x0068 */ float m_fMainGunCentreOffset;
    /* 0x006C */ float m_fMainGunHalfFireCone;
    /* 0x0070 */ float m_fSecGunCentreOffset;
    /* 0x0074 */ float m_fSecGunHalfFireCone;
    /* 0x0078 */ float m_fTargetTime;
    /* 0x007C */ float m_fCurrentTime;
    /* 0x0080 */ float m_fSecondaryTargetTime;
    /* 0x0084 */ Asura_Interpolator_Lerp<float> m_fAimTime;
    /* 0x00A0 */ unsigned int m_uExhaustLeftMarkerPoint;
    /* 0x00A4 */ unsigned int m_uExhaustRightMarkerPoint;
    /* 0x00A8 */ unsigned int m_uExhaustLeftPFXHandle;
    /* 0x00AC */ unsigned int m_uExhaustRightPFXHandle;
    /* 0x00B0 */ bool m_bPlaying;
    /* 0x00B4 */ unsigned int m_uLeftFrontWheelPFXMarkerPoint;
    /* 0x00B8 */ unsigned int m_uLeftFrontWheelPFXHandle;
    /* 0x00BC */ unsigned int m_uLeftBackWheelPFXMarkerPoint;
    /* 0x00C0 */ unsigned int m_uLeftBackWheelPFXHandle;
    /* 0x00C4 */ unsigned int m_uRightFrontWheelPFXMarkerPoint;
    /* 0x00C8 */ unsigned int m_uRightFrontWheelPFXHandle;
    /* 0x00CC */ unsigned int m_uRightBackWheelPFXMarkerPoint;
    /* 0x00D0 */ unsigned int m_uRightBackWheelPFXHandle;
    /* 0x00D4 */ bool m_bIsDestroyed;
};
