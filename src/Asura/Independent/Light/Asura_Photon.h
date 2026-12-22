#pragma once

#include "Shadows/Asura_Shadow_System.h"
#include "Visibility/Asura_Visibility_System.h"

class Asura_Bounding_Box;
template <typename T> class Asura_DynamicBVH;
class Asura_Matrix_3x3;
class Asura_Photon;
class Asura_Quat;
template <typename T> class Asura_TrackingHandlePool;
template <typename T> class Asura_TrackingHandlePool_Iterator;
class Asura_Vector_3;
// vtable: 0x0195C2D0
class Asura_PhotonFunctor {
public:
    // match: 0x00EB4420
    virtual ~Asura_PhotonFunctor() { } // match: 0x00EB4420 // vtable +0x00
    virtual void Execute(Asura_Photon &) = 0; // vtable +0x04
protected:
    // match: 0x00EB4360
    Asura_PhotonFunctor() { }
private:
    Asura_PhotonFunctor(const Asura_PhotonFunctor &);
    Asura_PhotonFunctor &operator=(const Asura_PhotonFunctor &);
};
// pdbx: 0x249F1, 460 bytes
class Asura_Photon {
public:
    void SetAsActive(const bool bFlag);




















































    // match: 0x010244C0
    bool IsActive() const { return m_bActive; }
    bool IsTooFaintToRender() const;
    void SetPosition(const Asura_Vector_3 &xPosition) { m_xPosition = xPosition; m_bBBValid = false; } // match: 0x00B9B6B0
    int GetProjCubeTextureIndex() const;
    int GetProjCubeBlurredTextureIndex() const;
    const float *GetRGB() const;
    bool IsPointInCustomVolume(const Asura_Vector_3 &xWorldSpacePoint, float fAdjust) const;
    bool IsPointInLightVolume(const Asura_Vector_3 &xWorldSpacePoint, float fScale, float fAdjust) const;
    // match: 0x00EB4220
    void SetIsProjector(bool bEnable) { m_bIsProjector = bEnable; m_bBBValid = false; }
    void SetIsSpotLight(bool);
    void SetAngularFalloff(float fInnerAngle, float fOuterAngle);
    float GetAngularFalloffScale() const;
    // match: 0x00DB5420
    const Asura_Vector_3 &GetPosition() const {
        return m_xPosition;
    }
    float GetArcCosLimitAngle(unsigned int uNumSides) const;
    unsigned int GetSphereLOD(unsigned int uSphereLodCount) const;
    // match: 0x00DB4F00
    void SetColours(const float fRed, const float fGreen, const float fBlue) {
        m_afRGB[0] = fRed;
        m_afRGB[1] = fGreen;
        m_afRGB[2] = fBlue;
    }
    // match: 0x01020450
    float GetRedComponent() const {
        return m_afRGB[0];
    }
    // match: 0x01020490
    float GetGreenComponent() const {
        return m_afRGB[1];
    }
    // match: 0x010204D0
    float GetBlueComponent() const {
        return m_afRGB[2];
    }


    // match: 0x00DB3620
    void SetRange(const float fMin, const float fMax) {
        m_fMinRange = fMin;
        m_fMaxRange = fMax;
        m_bBBValid = false; }
    // match: 0x01022800
    float GetMaxRange() const { return m_fMaxRange; }
    // match: 0x01149200
    float GetMinRange() const { return m_fMinRange; }
    bool HasCorona() const;
    void SetCorona(bool);
    float GetProjCubeLerpDist() const;
    void RenderLightVolume(unsigned int uColour, bool bShowText) const;
    void RenderFrustum(unsigned int uColour, bool bShowText) const;

    // match: 0x00DB36F0
    void SetFalloffScale(float fScale) { m_fFalloffScale = fScale; }
    // match: 0x00DB3790
    void SetCustomLightVolumeEnable(bool bEnable) { m_bUsingCustomLightVolume = bEnable; m_bBBValid = false; }
    // match: 0x00DB5340
    int GetHandle() const {
        return m_iHandle;
    }
    bool IsVisible() const;
    // match: 0x01022840
    const Asura_ShadowParameters &GetShadowParameters() const {
        return m_xShadowParams;
    }

    // match: 0x00DB3690
    void SetShadowParameters(const Asura_ShadowParameters &xParams) {
        m_xShadowParams = xParams;
    }

    // match: 0x00DB3740
    void SetFalloffPower(float fPower) { m_fFalloffPower = fPower; }
    // match: 0x01024500
    float GetFalloffScale() const { return m_fFalloffScale; }
    // match: 0x01024540
    float GetFalloffPower() const { return m_fFalloffPower; }
    // match: 0x01022880
    bool GetCustomLightVolumeEnable() const { return m_bUsingCustomLightVolume; }
    // match: 0x00DB3800
    void SetCustomLightVolume(const Asura_Bounding_Box &xBB) { m_xCustomLightVolume = xBB; m_bBBValid = false; }

    // match: 0x010228D0
    const Asura_Bounding_Box &GetCustomLightVolume() const { return m_xCustomLightVolume; }
    // match: 0x01022910
    const Asura_Quat &GetCustomLightVolumeOrient() const { return m_xCustomLightVolumeOrient; }
    // match: 0x00DB3880
    void SetCustomLightVolumeOrient(const Asura_Quat &xOrient) { m_xCustomLightVolumeOrient = xOrient; m_bBBValid = false; }

    // match: 0x0101FD80
    bool GetIsDirectional() const { return m_bIsDirectional; }
    // match: 0x00DB38F0
    void SetIsDirectional(bool bEnable) { m_bIsDirectional = bEnable; m_bBBValid = false; }
    // match: 0x00DB4F70
    bool GetIsProjector() const { return m_bIsProjector; }
    // match: 0x00DB4FC0
    bool GetIsSpotlight() const { return m_bIsSpotlight; }
    // match: 0x00DB3960
    void SetIsSunlight(bool bSun) { m_bIsSunlight = bSun; m_bBBValid = false; }
    // match: 0x01022950
    bool GetIsSunlight() const { return m_bIsSunlight; }

    // match: 0x01145BF0
    unsigned int GetFlags() const { return m_uFlags; }
    // match: 0x01024580
    const Asura_Vector_3 GetLightDirection() const {
        Asura_Vector_3 xDir;
        xDir.x = -m_xOrient.e13;
        xDir.y = -m_xOrient.e23;
        xDir.z = -m_xOrient.e33;
        return xDir;
    }
    // match: 0x00B9B720
    void SetOrientation(const Asura_Matrix_3x3 &xOrient) { m_xOrient = xOrient; m_bBBValid = false; }
    // match: 0x00DB5500
    const Asura_Matrix_3x3 &GetOrientation() const { return m_xOrient; }
    // match: 0x010229A0
    bool GetDistanceFadeEnable() const { return m_bDistanceFadeEnable; }
    // match: 0x010229E0
    float GetDistanceFadeStart() const { return m_fDistanceFadeStart; }
    // match: 0x01022A20
    float GetDistanceFadeDist() const { return m_fDistanceFadeDist; }

    // match: 0x010235E0
    bool GetLimitAnglesEnabled() const { return m_bHasAngularLimits; }
    // match: 0x00DB4460
    void SetLimitAnglesEnabled(bool bEnable) { m_bHasAngularLimits = bEnable; m_bBBValid = false; }
    // match: 0x01149240
    float GetFoV() const { return m_fFoV; }
    // match: 0x01023DD0
    float GetAngularFalloffOffset() const { return m_fAngularFalloffOffset; }
    // match: 0x00DB39D0
    void SetProjCubeTextureIndex(int iIdx) { m_iProjCubeTextureIndex = iIdx; }

    // match: 0x00DB3A20
    void SetProjCubeBlurredTextureIndex(int iIdx) { m_iProjCubeBlurredTextureIndex = iIdx; }

    // match: 0x00DB3A70
    void SetProjCubeLerpDist(float fDist) { m_fProjCubeLerpDist = fDist; }
    // match: 0x00DB44D0
    void SetFOV(float fFoV) { m_fFoV = fFoV; m_bBBValid = false; }
    // match: 0x00DB3AC0
    void SetDistanceFade(bool bEnable, float fStart, float fDist) {
        m_fDistanceFadeStart = fStart;
        m_fDistanceFadeDist = fDist;
        m_bDistanceFadeEnable = bEnable;
    }





    // match: 0x00EB4290
    void SetPreRenderFunctor(Asura_PhotonFunctor *pxFunctor) { m_pxPreRenderFunctor = pxFunctor; }
    // match: 0x01027CB0
    void ExecutePreRenderFunctor() { if (m_pxPreRenderFunctor) m_pxPreRenderFunctor->Execute(*this); }
    // match: 0x01028C60
    bool HasPreRenderFunctor() const { return m_pxPreRenderFunctor != NULL; }
    bool GetLightIntensityAtPoint(const Asura_Vector_3 &xTestPoint, float &fR, float &fG, float &fB) const;







    // match: 0x01023630
    const Asura_Bounding_Box &GetAABB() const { if (!m_bBBValid) RecalculateBoundingBox(); return m_xBB; }
private:
    friend class Asura_Photon_System; friend class Asura_ClientEntity_DynamicLight; friend class Asura_ClientContainerInstance_Projector; // guess: the friend; its UpdateParams calls the private ResetParameters and stores private members with no accessor call
    void ResetParameters();
    void RecalculateBoundingBox() const;
    /* 0x0000 */ Asura_Vector_3 m_xPosition;
    /* 0x000C */ float m_fMinRange;
    /* 0x0010 */ float m_fMaxRange;
    /* 0x0014 */ float m_afRGB[3];
    /* 0x0020 */ int m_iHandle;
    union {
        /* 0x0024 */ unsigned int m_uFlags;
        struct {
            /* 0x0024:0 */ unsigned int m_bActive : 1;
            /* 0x0024:1 */ unsigned int m_bHasCorona : 1;
            /* 0x0024:2 */ unsigned int m_bUsingCustomLightVolume : 1;
            /* 0x0024:3 */ unsigned int m_bIsDirectional : 1;
            /* 0x0024:4 */ unsigned int m_bHasAngularLimits : 1;
            /* 0x0024:5 */ unsigned int m_bIsSunlight : 1;
            /* 0x0024:6 */ unsigned int m_bIsProjector : 1;
            /* 0x0024:7 */ unsigned int m_bIsSpotlight : 1;
        };
    };
    /* 0x0028 */ Asura_ShadowParameters m_xShadowParams;
    /* 0x0038 */ float m_fFalloffScale;
    /* 0x003C */ float m_fFalloffPower;
    /* 0x0040 */ Asura_Bounding_Box m_xCustomLightVolume;
    /* 0x0058 */ Asura_Quat m_xCustomLightVolumeOrient;
    /* 0x0068 */ float m_fDistanceFadeStart;
    /* 0x006C */ float m_fDistanceFadeDist;
    /* 0x0070 */ bool m_bDistanceFadeEnable;
    /* 0x0074 */ float m_fFoV;
    /* 0x0078 */ float m_fAngularFalloffOffset;
    /* 0x007C */ float m_fAngularFalloffScale;
    /* 0x0080 */ int m_iProjCubeTextureIndex;
    /* 0x0084 */ int m_iProjCubeBlurredTextureIndex;
    /* 0x0088 */ float m_fProjCubeLerpDist;
    /* 0x008C */ Asura_Matrix_3x3 m_xOrient;
    /* 0x00B0 */ Asura_Visibility_Query m_xVisibilityQuery;
    /* 0x00B4 */ Asura_PhotonFunctor *m_pxPreRenderFunctor;
    /* 0x00B8 */ mutable Asura_Bounding_Box m_xBB;
    /* 0x00D0 */ mutable bool m_bBBValid;
public:
    void SetTextureIndex(int);
    void SetFalloffTextureIndex(int);
    void SetDetailTextureIndex(int);
    void SetScale(float);
    // match: 0x00EB3EC0
    void SetIntensity(float fIntensity) { m_fIntensity = fIntensity; }
    void UpdateUVs();
    void UpdateVertices();
    bool PointInFrustum(Asura_Vector_3 xPoint, float fThresholdDist) const;
    float FrustumFade(Asura_Vector_3 xPoint) const;
    void GetCustomVolumeVertices(Asura_Vector_3 *pxVertices) const;
    int GetTextureIndex() const;
    int GetDetailTextureIndex() const;
    int GetFalloffTextureIndex() const;






























    // match: 0x01145100
    const Asura_Vector_3 *GetVertices() const { return m_axVertices; }
    // match: 0x01148E50
    float GetScale() const { return m_fScale; }
    // match: 0x01148E90
    float GetUVAspect() const { return m_fUVAspect; }
    // match: 0x010232C0
    float GetIntensity() const { return m_fIntensity; }
    float GetUScrollOfs() const;
    float GetVScrollOfs() const;
    float GetUScrollSpeed() const;
    float GetVScrollSpeed() const;
    float GetUScrollRange() const;
    float GetVScrollRange() const;
    float GetDetailTextureScaleX() const;
    float GetDetailTextureScaleY() const;
private:
    /* 0x00D4 */ float m_fUVAspect;
    /* 0x00D8 */ float m_fScale;
    /* 0x00DC */ float m_fDetailTextureScaleX;
    /* 0x00E0 */ float m_fDetailTextureScaleY;
    /* 0x00E4 */ float m_fIntensity;
    /* 0x00E8 */ int m_iTextureIndex;
    /* 0x00EC */ int m_iFalloffTextureIndex;
    /* 0x00F0 */ int m_iDetailTextureIndex;
    /* 0x00F4 */ float m_fUScrollSpeed;
    /* 0x00F8 */ float m_fVScrollSpeed;
    /* 0x00FC */ float m_fUScrollRange;
    /* 0x0100 */ float m_fVScrollRange;
    /* 0x0104 */ float m_fUScrollOfs;
    /* 0x0108 */ float m_fVScrollOfs;
    /* 0x010C */ Asura_Vector_3 m_axVertices[8];
    /* 0x016C */ Asura_Vector_3 m_axPlaneNormals[6];
    /* 0x01B4 */ float m_afPlaneConstants[6];
};

// pdbx: 0x126FF, 1 bytes
class Asura_Photon_System {
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static Asura_Photon *CreatePhoton();
    static void DestroyPhoton(const Asura_Photon *pxPhoton);
    static Asura_Photon *GetPhotonPointer(int iHandle);
    static void TraverseAll(void (__cdecl *pfnCallback)(Asura_Photon *), const bool bIncludeStaticPhotons, const bool bIncludeDynamicPhotons);
    static void TraverseAll(void (__cdecl *pfnCallback)(Asura_Photon *, void *), void *pData, const bool bIncludeStaticPhotons, const bool bIncludeDynamicPhotons);
    static void UpdatePhotonBVH();
    static const Asura_DynamicBVH<Asura_Photon> *GetPhotonBVH();
    static void FinishedWithPhotonBVH();
    static Asura_TrackingHandlePool<Asura_Photon> *GetDynamicPhotonList();
    static unsigned int GetLightsForAABB(const Asura_Bounding_Box &xAABB, const Asura_Photon **ppxPhotonArray, unsigned int uArraySize);



















































    // match: 0x01020510
    static Asura_Photon *GetSunlightPhoton() { return s_pxSunlight; }
protected:
    friend class Asura_Photon_Iterator;
    // match: 0x01028CB0
    static void SetSunlightPhoton(Asura_Photon *pxSunlight) { s_pxSunlight = pxSunlight; }
private:
    static Asura_TrackingHandlePool<Asura_Photon> *s_pxDynamicPhotonList;
    static Asura_Photon *s_pxSunlight;
    static void Platform_ProjectorShadersInitialise();
    static void Platform_ProjectorShadersShutdown();
    static void Platform_ProjectorShadersReset();
};
