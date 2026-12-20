#pragma once

#include "Vehicle/Sniper2_Vehicle_AnimationHandler.h"

class Asura_AnimationController_Animation;
class Asura_Message;
class Sniper2_ClientEntity_Vehicle;

// guess: Sniper2_PassengerCar_AnimationHandler: out-of-line functions in Sniper2_PassengerCar_AnimationHandler.cpp (20)
// pdbx: 0xEA90, 144 bytes, vtable 0x01A10818
class Sniper2_PassengerCar_AnimationHandler : public Sniper2_Vehicle_AnimationHandler {
public:
    typedef Sniper2_Vehicle_AnimationHandler PARENT;
    Sniper2_PassengerCar_AnimationHandler(Sniper2_ClientEntity_Vehicle &xOwner);
    virtual ~Sniper2_PassengerCar_AnimationHandler();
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
    void PlayExhaustStartupPFX();
    void PlayDoorAnim(unsigned int uAnimHashID, bool bDoorIsLeft, bool bDoorIsBack);
    /* 0x0014 */ Asura_AnimationController_Animation *m_pxIdleAnimController;
    /* 0x0018 */ Asura_AnimationController_Animation *m_pxBackLeftWheelAnimController;
    /* 0x001C */ Asura_AnimationController_Animation *m_pxBackRightWheelAnimController;
    /* 0x0020 */ Asura_AnimationController_Animation *m_pxFrontLeftWheelAnimController;
    /* 0x0024 */ Asura_AnimationController_Animation *m_pxFrontRightWheelAnimController;
    /* 0x0028 */ Asura_AnimationController_Animation *m_pxFrontWheelsTurnAnimController;
    /* 0x002C */ Asura_AnimationController_Animation *m_pxFrontLeftDoorAnimController;
    /* 0x0030 */ Asura_AnimationController_Animation *m_pxFrontRightDoorAnimController;
    /* 0x0034 */ Asura_AnimationController_Animation *m_pxBackLeftDoorAnimController;
    /* 0x0038 */ Asura_AnimationController_Animation *m_pxBackRightDoorAnimController;
    /* 0x003C */ Asura_AnimationController_Animation *m_pxMoveAnimController;
    /* 0x0040 */ Sniper2_Vehicle_BoneDataModifier_Tracks *m_pxFrontLeftWheelModifier;
    /* 0x0044 */ Sniper2_Vehicle_BoneDataModifier_Tracks *m_pxFrontRightWheelModifier;
    /* 0x0048 */ Sniper2_Vehicle_BoneDataModifier_Tracks *m_pxBackLeftWheelModifier;
    /* 0x004C */ Sniper2_Vehicle_BoneDataModifier_Tracks *m_pxBackRightWheelModifier;
    /* 0x0050 */ float m_fWheelsAnimDuration;
    /* 0x0054 */ float m_fMaxVelocity;
    /* 0x0058 */ bool m_bIsDestroyed;
    /* 0x005C */ unsigned int m_uExhaustLeftMarkerPoint;
    /* 0x0060 */ unsigned int m_uExhaustRightMarkerPoint;
    /* 0x0064 */ unsigned int m_uExhaustLeftPFXHandle;
    /* 0x0068 */ unsigned int m_uExhaustRightPFXHandle;
    /* 0x006C */ bool m_bPlaying;
    /* 0x0070 */ unsigned int m_uLeftFrontWheelPFXMarkerPoint;
    /* 0x0074 */ unsigned int m_uLeftFrontWheelPFXHandle;
    /* 0x0078 */ unsigned int m_uLeftBackWheelPFXMarkerPoint;
    /* 0x007C */ unsigned int m_uLeftBackWheelPFXHandle;
    /* 0x0080 */ unsigned int m_uRightFrontWheelPFXMarkerPoint;
    /* 0x0084 */ unsigned int m_uRightFrontWheelPFXHandle;
    /* 0x0088 */ unsigned int m_uRightBackWheelPFXMarkerPoint;
    /* 0x008C */ unsigned int m_uRightBackWheelPFXHandle;
};
