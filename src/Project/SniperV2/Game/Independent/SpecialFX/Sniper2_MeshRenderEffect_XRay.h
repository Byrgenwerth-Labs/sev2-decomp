#pragma once

#include "SpecialFX/Sniper2_MeshRenderEffect.h"
#include "Core/Asura_Maths.h"


// vtable: 0x019FF4B8
class Sniper2_MeshRenderEffect_XRay : public Sniper2_MeshRenderEffect {
public:
    Sniper2_MeshRenderEffect_XRay();
    static void Initialise();
    static void Shutdown();
    // match: 0x01695A80
    // Sniper2_MeshRenderEffect_XRay::GetType
    virtual SNIPER2_MESHRENDEREFFECT_TYPE GetType() const { return SNIPER2_MESHRENDEREFFECT_XRAY; }
    void SetBulletPosition(const Asura_Vector_3 &, const Asura_Matrix_3x3 &);
    void SetBulletOrigin(const Asura_Vector_3 &);
    void SetInnerPosition(const Asura_Vector_3 &, const Asura_Matrix_3x3 &);
    void SetInnerOrigin(const Asura_Vector_3 &);
    void SetInnerSphereScaleFactor(float);
    void SetBulletHasHit(bool);
    void SetBulletAnimation(Asura_Animation *);
    void SetSphereScaleFactor(float);
    float GetInnerSphereScaleFactor() const;
    float GetSphereScaleFactor() const;
    const Asura_Vector_3 &GetBulletPosition() const;
    static float GetBlackSphereScaleFactor();
    static float GetSphereFadeWidth();
    static float GetSphereFadeOffset();
    static float GetSphereFadePower();
    static float GetSHMultiplier();
    static float GetSHCameraMultiplier();
    static float GetSHOffset();
protected:
    Asura_Matrix_3x3 m_xBulletOriMatrix;
    Asura_Matrix_3x3 m_xInnerOriMatrix;
    Asura_Vector_3 m_xBulletPosition;
    Asura_Vector_3 m_xBulletOrigin;
    Asura_Vector_3 m_xInnerPosition;
    Asura_Vector_3 m_xInnerOrigin;
    bool m_bBulletHasHit;
    bool m_bBulletEnableInner;
    Asura_Animation *m_pxBulletSkin;
    float m_fSphereScaleFactor;
    float m_fInnerSphereScaleFactor;
    static float dvs_fBlackSphereScaleFactor;
    static float dvs_fDefaultSphereScaleFactor;
    static float dvs_fSphereFadeWidth;
    static float dvs_fSphereFadeOffset;
    static float dvs_fSphereFadePower;
    static float dvs_fSHMultiplier;
    static float dvs_fSHCameraMultiplier;
    static float dvs_fSHOffset;
    static float dvs_fInnerCapsuleFactor;
    static float dvs_fInnerSphereFadeWidth;
    static float dvs_fInnerSphereFadeOffset;
    static float dvs_fInnerSphereFadePower;
    static float dvs_fInnerSphereFadeGradient;
    static float dvs_fInnerSphereColourR;
    static float dvs_fInnerSphereColourG;
    static float dvs_fInnerSphereColourB;
    static bool dvs_bStencilToSkin;
    static bool dvs_bResetDepthToOuterskin;
    static bool dvs_bRenderSkeleton;
    static bool dvs_bBulletRespectsDepth;
    static bool dvs_bSoftEdge;
    static bool dvs_bIntersectCapsuleToSkin;
    static bool dvs_bIntersectInnerCapsule;
};

// match: 0x01777CD0
inline void Sniper2_MeshRenderEffect_XRay::SetBulletPosition(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    m_xBulletPosition = xPosition;
    m_xBulletOriMatrix = xOrientation;
    SetInnerPosition(xPosition, xOrientation);

}

// match: 0x017765A0
inline void Sniper2_MeshRenderEffect_XRay::SetBulletOrigin(const Asura_Vector_3 &xOrigin)
{
    m_xBulletOrigin = xOrigin;
    SetInnerOrigin(m_xBulletOrigin);
}

// match: 0x01777D50
inline void Sniper2_MeshRenderEffect_XRay::SetInnerPosition(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    m_xInnerPosition = xPosition;
    m_xInnerOriMatrix = xOrientation;

}

// match: 0x01776610
inline void Sniper2_MeshRenderEffect_XRay::SetInnerOrigin(const Asura_Vector_3 &xOrigin)
{
    m_xInnerOrigin = xOrigin;
}

// match: 0x01777DC0
inline void Sniper2_MeshRenderEffect_XRay::SetBulletAnimation(Asura_Animation *pxBulletSkin)
{
    m_pxBulletSkin = pxBulletSkin;
}

// match: 0x01776670
inline void Sniper2_MeshRenderEffect_XRay::SetInnerSphereScaleFactor(float fScaleFactor)
{
    m_fInnerSphereScaleFactor = fScaleFactor;

    m_bBulletEnableInner = m_fInnerSphereScaleFactor > 0.0f;
}

// match: 0x01777E10
inline void Sniper2_MeshRenderEffect_XRay::SetSphereScaleFactor(float fScaleFactor)
{
    m_fSphereScaleFactor = fScaleFactor;
}
