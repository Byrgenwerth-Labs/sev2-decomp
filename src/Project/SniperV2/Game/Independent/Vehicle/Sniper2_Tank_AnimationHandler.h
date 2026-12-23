#pragma once

#include "Blueprint/Asura_Blueprint.h"
#include "Core/Maths/Asura_Interpolator.h"
#include "Vehicle/Sniper2_Vehicle_AnimationHandler.h"

class Asura_Animation;
class Asura_AnimationController_Animation;
class Asura_Message;
class Sniper2_ClientEntity_Vehicle;















































// vtable: 0x01A109C0
class Sniper2_Tank_AnimationHandler : public Sniper2_Vehicle_AnimationHandler {
public:
    enum TurretAnimDirection {
        TURRET_DIRECTION_NONE = 0,
        TURRET_DIRECTION_LEFT = 1,
        TURRET_DIRECTION_RIGHT = 2,
    };
    typedef Sniper2_Vehicle_AnimationHandler PARENT;
    Sniper2_Tank_AnimationHandler(Sniper2_ClientEntity_Vehicle &xOwner);
    virtual ~Sniper2_Tank_AnimationHandler();
    virtual void Initialise();
    virtual void Shutdown();
    virtual void HandleMessage(const Asura_Message *pxMessage);
    virtual void UpdateSkin();
    virtual void Reset();
    virtual void Update();
    virtual void Render() const;
    virtual void DestroyBoneDataModifiers();
    // match: 0x015E5340
    float GetTurretCurrentTime() const { return m_fCurrentTime; }
    virtual void RenderDebugInfo();
private:
    void UpdateTrackAnims();
    void UpdateWheelAnims();
    void UpdateTurretTurnAnims();
    void UpdateTurretGunElevationAnims();
    void UpdateMGAnims();
    void UpdateHatchAnims();
    void UpdateMoveAnim();
    float GetAnimationTime(float fTargetTime);
    float GetSecondaryAnimationTime();
    void PlayExhaustStartupPFX();
    /* 0x0014 */ Asura_Animation *m_pxLeftTracksAnim;
    /* 0x0018 */ Asura_Animation *m_pxRightTracksAnim;
    /* 0x001C */ Sniper2_Vehicle_BoneDataModifier_Tracks *m_pxLeftTracksModifier;
    /* 0x0020 */ Sniper2_Vehicle_BoneDataModifier_Tracks *m_pxRightTracksModifier;
    /* 0x0024 */ float m_fTargetTime;
    /* 0x0028 */ float m_fCurrentTime;
    /* 0x002C */ float m_fSecondaryTargetTime;
    /* 0x0030 */ float m_fTurretSpeed;
    /* 0x0034 */ Asura_AnimationController_Animation *m_pxIdleAnimController;
    /* 0x0038 */ Asura_AnimationController_Animation *m_pxTurretAnimController;
    /* 0x003C */ Asura_AnimationController_Animation *m_pxTurretElevationAnimController;
    /* 0x0040 */ Asura_AnimationController_Animation *m_pxLeftTracksAnimController;
    /* 0x0044 */ Asura_AnimationController_Animation *m_pxRightTracksAnimController;
    /* 0x0048 */ Asura_AnimationController_Animation *m_pxScndryWpnAnimControllerRtoL;
    /* 0x004C */ Asura_AnimationController_Animation *m_pxScndryWpnAnimControllerDtoU;
    /* 0x0050 */ Asura_AnimationController_Animation *m_pxHatchAnimController;
    /* 0x0054 */ Asura_AnimationController_Animation *m_pxMoveAnimController;
    /* 0x0058 */ unsigned int m_uHatchOpenAnimHash;
    /* 0x005C */ unsigned int m_uHatchOpenIdleAnimHash;
    /* 0x0060 */ unsigned int m_uHatchCloseAnimHash;
    /* 0x0064 */ float m_fWheelsAnimDuration;
    /* 0x0068 */ float m_fCurrentElevation;
    /* 0x006C */ float m_fCurrentMGHorizontalPosition;
    /* 0x0070 */ float m_fCurrentMGVerticalPosition;
    /* 0x0074 */ float m_fMinGunElevation;
    /* 0x0078 */ Sniper2_Tank_AnimationHandler::TurretAnimDirection m_eCurrentDirectionState;
    /* 0x007C */ Sniper2_Tank_AnimationHandler::TurretAnimDirection m_eTargetDirectionState;
    /* 0x0080 */ Sniper2_Tank_AnimationHandler::TurretAnimDirection m_eLastDirectionState;
    /* 0x0084 */ unsigned int m_uLeftTracksPFXMarkerPoint;
    /* 0x0088 */ unsigned int m_uRightTracksPFXMarkerPoint;
    /* 0x008C */ unsigned int m_uExhaustLeftMarkerPoint;
    /* 0x0090 */ unsigned int m_uExhaustRightMarkerPoint;
    /* 0x0094 */ unsigned int m_uLeftTracksPFXHandle;
    /* 0x0098 */ unsigned int m_uRightTracksPFXHandle;
    /* 0x009C */ unsigned int m_uExhaustLeftPFXHandle;
    /* 0x00A0 */ unsigned int m_uExhaustRightPFXHandle;
    /* 0x00A4 */ bool m_bPlaying;
    /* 0x00A8 */ float m_fMainGunCentreOffset;
    /* 0x00AC */ float m_fMainGunHalfFireCone;
    /* 0x00B0 */ float m_fSecGunCentreOffset;
    /* 0x00B4 */ float m_fSecGunHalfFireConeVertical;
    /* 0x00B8 */ float m_fSecGunHalfFireConeHorizontal;
    /* 0x00BC */ bool m_bIsDestroyed;
    /* 0x00C0 */ Asura_Interpolator_Lerp<float> m_fAimTime;
};


























// vtable: 0x01A10C40
class Sniper2_Blueprint_ParameterEnumerator_TrackWheels : public Asura_Blueprint_ParameterEnumerator_ByHash {
public:
    Sniper2_Blueprint_ParameterEnumerator_TrackWheels(Sniper2_Vehicle_BoneDataModifier_Tracks &xModifier);

    // match: 0x017CEE50
    virtual void BeginEnumeration() {}
    virtual bool Enumerate(const unsigned int uIndex, const unsigned int uNameHash, const Asura_Value &xValue);
    // match: 0x017CEE90
    virtual void EndEnumeration(const bool bSuccess) {}
private:
    /* 0x0004 */ Sniper2_Vehicle_BoneDataModifier_Tracks &m_xModifier;
public:
    typedef Asura_Blueprint_ParameterEnumerator_ByHash PARENT;
};
