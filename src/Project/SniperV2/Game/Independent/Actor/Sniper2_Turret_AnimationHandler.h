#pragma once

#include "Core/Maths/Asura_Interpolator.h"

class Asura_Animation;
class Asura_AnimationBlend;
class Asura_Vector_3;
class Sniper2_ClientEntity_Turret;

// guess: Sniper2_Turret_AnimationHandler: out-of-line functions in Sniper2_Turret_AnimationHandler.cpp (9)
// pdbx: 0x24A62, 160 bytes, vtable 0x01A09AA4
class Sniper2_Turret_AnimationHandler {
public:
    Sniper2_Turret_AnimationHandler(Sniper2_ClientEntity_Turret &xOwner);
private:
    Sniper2_Turret_AnimationHandler();
    Sniper2_Turret_AnimationHandler(const Sniper2_Turret_AnimationHandler &);
public:
    virtual ~Sniper2_Turret_AnimationHandler(); // vtable +0x00
    void Initialise();
    void Update();
    void Shutdown();
    Asura_Animation *GetAnimation() const;
    void PlayMountAnim();
    void PlayDismountAnim();
protected:
    unsigned int PlayAnimation(const unsigned int uAnimFlags, const unsigned int uPriority, unsigned int uAnimHashID, Asura_AnimationBlend *pxBlend) const;
    void UpdateAimAnim(const unsigned int uControllerHash, const unsigned int uGroupHash, const float fTargetTimer);
    /* 0x0004 */ Sniper2_ClientEntity_Turret &m_xOwnerTurret;
    /* 0x0008 */ int m_iRagdollHandle;
    /* 0x000C */ float m_fMoveAngle;
    /* 0x0010 */ float m_fSpeedParametric;
    /* 0x0014 */ float m_fDUParam;
    /* 0x0018 */ float m_fRLParam;
private:
    /* 0x001C */ float m_fLastFadeParametric;
    /* 0x0020 */ float m_fBoneDataUpdateTweenTimer;
    /* 0x0024 */ float m_fDefaultDirectionBlendTweenTime;
    /* 0x0028 */ unsigned int m_uSkinHash;
    /* 0x002C */ unsigned int m_uWeaponMountHash;
    /* 0x0030 */ unsigned int m_uWeaponDismountHash;
    /* 0x0034 */ unsigned int m_uWeaponMountedIdleHash;
    /* 0x0038 */ unsigned int m_uWeaponUnmountedIdleHash;
    /* 0x003C */ unsigned int m_uWeaponDUHash;
    /* 0x0040 */ unsigned int m_uWeaponRLHash;
    /* 0x0044 */ unsigned int m_uRLAimGroupHash;
    /* 0x0048 */ unsigned int m_uDUAimGroupHash;
    /* 0x004C */ unsigned int m_uWeaponDUAACAHash;
    /* 0x0050 */ unsigned int m_uWeaponRLAACAHash;
    /* 0x0054 */ unsigned int m_uWeaponIdleAACAHash;
    /* 0x0058 */ Asura_Animation *m_pxAnimation;
    /* 0x005C */ Asura_Interpolator_RotateVector<Asura_Vector_3> m_xSmoothedMoveDirection;
    Sniper2_Turret_AnimationHandler &operator=(const Sniper2_Turret_AnimationHandler &);
};
