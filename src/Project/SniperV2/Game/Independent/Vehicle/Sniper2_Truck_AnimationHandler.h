#pragma once

#include "Vehicle/Sniper2_Vehicle_AnimationHandler.h"

class Asura_AnimationController_Animation;
class Asura_Message;
class Sniper2_ClientEntity_Vehicle;

// guess: Sniper2_Truck_AnimationHandler: out-of-line functions in Sniper2_Truck_AnimationHandler.cpp (20)
// pdbx: 0xDE86, 128 bytes, vtable 0x01A10C6C
class Sniper2_Truck_AnimationHandler : public Sniper2_Vehicle_AnimationHandler {
public:
    typedef Sniper2_Vehicle_AnimationHandler PARENT;
    Sniper2_Truck_AnimationHandler(Sniper2_ClientEntity_Vehicle &xOwner);
    virtual ~Sniper2_Truck_AnimationHandler();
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
    void PlayDoorAnim(unsigned int uAnimHashID, bool bDoorIsLeft);
    void PlayExhaustStartupPFX();
    /* 0x0014 */ Asura_AnimationController_Animation *m_pxIdleAnimController;
    /* 0x0018 */ Asura_AnimationController_Animation *m_pxBackLeftWheelAnimController;
    /* 0x001C */ Asura_AnimationController_Animation *m_pxBackRightWheelAnimController;
    /* 0x0020 */ Asura_AnimationController_Animation *m_pxFrontLeftWheelAnimController;
    /* 0x0024 */ Asura_AnimationController_Animation *m_pxFrontRightWheelAnimController;
    /* 0x0028 */ Asura_AnimationController_Animation *m_pxFrontWheelsTurnAnimController;
    /* 0x002C */ Asura_AnimationController_Animation *m_pxLeftDoorTurnAnimController;
    /* 0x0030 */ Asura_AnimationController_Animation *m_pxRightDoorTurnAnimController;
    /* 0x0034 */ Asura_AnimationController_Animation *m_pxMoveAnimController;
    /* 0x0038 */ Sniper2_Vehicle_BoneDataModifier_Tracks *m_pxFrontLeftWheelModifier;
    /* 0x003C */ Sniper2_Vehicle_BoneDataModifier_Tracks *m_pxFrontRightWheelModifier;
    /* 0x0040 */ Sniper2_Vehicle_BoneDataModifier_Tracks *m_pxBackLeftWheelModifier;
    /* 0x0044 */ Sniper2_Vehicle_BoneDataModifier_Tracks *m_pxBackRightWheelModifier;
    /* 0x0048 */ float m_fWheelsAnimDuration;
    /* 0x004C */ float m_fMaxVelocity;
    /* 0x0050 */ float m_bIsDestroyed;
    /* 0x0054 */ unsigned int m_uExhaustLeftMarkerPoint;
    /* 0x0058 */ unsigned int m_uExhaustLeftPFXHandle;
    /* 0x005C */ bool m_bPlaying;
    /* 0x0060 */ unsigned int m_uLeftFrontWheelPFXMarkerPoint;
    /* 0x0064 */ unsigned int m_uLeftFrontWheelPFXHandle;
    /* 0x0068 */ unsigned int m_uLeftBackWheelPFXMarkerPoint;
    /* 0x006C */ unsigned int m_uLeftBackWheelPFXHandle;
    /* 0x0070 */ unsigned int m_uRightFrontWheelPFXMarkerPoint;
    /* 0x0074 */ unsigned int m_uRightFrontWheelPFXHandle;
    /* 0x0078 */ unsigned int m_uRightBackWheelPFXMarkerPoint;
    /* 0x007C */ unsigned int m_uRightBackWheelPFXHandle;
};
