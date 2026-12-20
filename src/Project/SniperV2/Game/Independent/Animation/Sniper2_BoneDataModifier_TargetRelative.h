#pragma once

#include "Animation/Asura_Animation_BoneDataModifier.h"

class Asura_Animation;
class Asura_Vector_3;

// guess: Sniper2_BoneDataModifier_TargetRelative: out-of-line functions in Sniper2_BoneDataModifier_TargetRelative.cpp (6)
// pdbx: 0x16991, 60 bytes, vtable 0x019D63DC
class Sniper2_BoneDataModifier_TargetRelative : public Asura_Animation_BoneDataModifier {
public:
    Sniper2_BoneDataModifier_TargetRelative(Asura_Animation *pxAnimation, const Asura_Vector_3 &xRelativeOSTargetPosition, const unsigned int uNumBones, const int *const aiBone, const bool bRescale);
    virtual ~Sniper2_BoneDataModifier_TargetRelative();
    void SetOSTargetPosition(const Asura_Vector_3 &);
    void TweenIn(const float fTweenTime);
    void TweenOut(const float fTweenTime);
    virtual void UpdateTimers(const float fTime);
    virtual void UpdateBoneData(const int iFirstBone, const int iLastBone);
    typedef Asura_Animation_BoneDataModifier PARENT;
private:
    /* 0x0010 */ const Asura_Vector_3 &m_xRelativeOSTargetPosition;
    /* 0x0014 */ Asura_Vector_3 m_xCurrentOSTargetPosition;
    /* 0x0020 */ Asura_Vector_3 *m_axRestPoseOSBonePos;
    /* 0x0024 */ const int *m_aiBone;
    /* 0x0028 */ unsigned int m_uNumBones;
    /* 0x002C */ unsigned int m_uNumTimerUpdatesAtLastBoneUpdate;
    /* 0x0030 */ float m_fBlend;
    /* 0x0034 */ float m_fInvTweenTime;
    union {
        /* 0x0038 */ unsigned int m_uFlags;
        struct {
            /* 0x0038:0 */ unsigned int m_bTweenIn : 1;
            /* 0x0038:1 */ unsigned int m_bRescale : 1;
        };
    };
};
