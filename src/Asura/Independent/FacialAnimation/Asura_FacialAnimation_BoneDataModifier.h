#pragma once

#include "Animation/Asura_Animation_BoneDataModifier.h"

class Asura_Animation;

// vtable: 0x019BB68C
class Asura_FacialAnimation_BoneDataModifier : public Asura_Animation_BoneDataModifier {
public:
    Asura_FacialAnimation_BoneDataModifier(Asura_Animation *pxAnimation, const unsigned int uFaceHash);
    // match: 0x013D9F80
    virtual ~Asura_FacialAnimation_BoneDataModifier() {}
    virtual void UpdateBoneData(const int iFirstBone, const int iLastBone);
    void SetAnimatedParameters(const float fEyeBlend, const float fLeftRight, const float fUpDown, const float fFocus, const float fClose, const float fSquint, const float fBalance);
    typedef Asura_Animation_BoneDataModifier PARENT;
private:
    /* 0x0010 */ unsigned int m_uFaceHash;
    /* 0x0014 */ Asura_Quat m_xEyeParentRestPoseQuatOS;
    /* 0x0024 */ float m_fEyeBlend;
    /* 0x0028 */ float m_fLeftRight;
    /* 0x002C */ float m_fUpDown;
    /* 0x0030 */ float m_fFocus;
    /* 0x0034 */ float m_fClose;
    /* 0x0038 */ float m_fSquint;
    /* 0x003C */ float m_fBalance;
};
