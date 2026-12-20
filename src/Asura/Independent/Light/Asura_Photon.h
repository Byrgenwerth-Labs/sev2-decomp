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

// pdbx: 0x126AC, 4 bytes, vtable 0x0195C2D0
class Asura_PhotonFunctor {
public:
    virtual ~Asura_PhotonFunctor(); // vtable +0x00
    virtual void Execute(Asura_Photon &) = 0; // vtable +0x04
protected:
    Asura_PhotonFunctor();
private:
    Asura_PhotonFunctor(const Asura_PhotonFunctor &);
    Asura_PhotonFunctor &operator=(const Asura_PhotonFunctor &);
};

// pdbx: 0x249F1, 460 bytes
class Asura_Photon {
public:
    void SetAsActive(const bool bFlag);
    bool IsActive() const;
    bool IsTooFaintToRender() const;
    void SetPosition(const Asura_Vector_3 &xPosition);
    const Asura_Vector_3 &GetPosition() const;
    void SetColours(const float fRed, const float fGreen, const float fBlue);
    float GetRedComponent() const;
    float GetGreenComponent() const;
    float GetBlueComponent() const;
    const float *GetRGB() const;
    void SetRange(const float fMin, const float fMax);
    float GetMaxRange() const;
    // match: 0x01149200
    float GetMinRange() const { return m_fMinRange; }
    bool HasCorona() const;
    void SetCorona(bool);
    int GetHandle() const;
    const Asura_ShadowParameters &GetShadowParameters() const;
    void SetShadowParameters(const Asura_ShadowParameters &xParams);
    void SetFalloffScale(float fScale);
    void SetFalloffPower(float fPower);
    float GetFalloffScale() const;
    float GetFalloffPower() const;
    bool GetCustomLightVolumeEnable() const;
    void SetCustomLightVolumeEnable(bool bEnable);
    void SetCustomLightVolume(const Asura_Bounding_Box &xBB);
    void SetCustomLightVolumeOrient(const Asura_Quat &xOrient);
    const Asura_Bounding_Box &GetCustomLightVolume() const;
    const Asura_Quat &GetCustomLightVolumeOrient() const;
    bool IsPointInCustomVolume(const Asura_Vector_3 &xWorldSpacePoint, float fAdjust) const;
    bool IsPointInLightVolume(const Asura_Vector_3 &xWorldSpacePoint, float fScale, float fAdjust) const;
    void SetIsDirectional(bool bEnable);
    bool GetIsDirectional() const;
    void SetIsProjector(bool bEnable);
    bool GetIsProjector() const;
    void SetIsSpotLight(bool);
    bool GetIsSpotlight() const;
    void SetIsSunlight(bool bSun);
    bool GetIsSunlight() const;
    // match: 0x01145BF0
    unsigned int GetFlags() const { return m_uFlags; }
    const Asura_Vector_3 GetLightDirection() const;
    void SetOrientation(const Asura_Matrix_3x3 &xOrient);
    const Asura_Matrix_3x3 &GetOrientation() const;
    bool GetDistanceFadeEnable() const;
    float GetDistanceFadeStart() const;
    float GetDistanceFadeDist() const;
    void SetLimitAnglesEnabled(bool bEnable);
    bool GetLimitAnglesEnabled() const;
    void SetFOV(float fFoV);
    void SetAngularFalloff(float fInnerAngle, float fOuterAngle);
    // match: 0x01149240
    float GetFoV() const { return m_fFoV; }
    float GetAngularFalloffOffset() const;
    float GetAngularFalloffScale() const;
    float GetArcCosLimitAngle(unsigned int uNumSides) const;
    unsigned int GetSphereLOD(unsigned int uSphereLodCount) const;
    void SetProjCubeTextureIndex(int iIdx);
    int GetProjCubeTextureIndex() const;
    void SetProjCubeBlurredTextureIndex(int iIdx);
    int GetProjCubeBlurredTextureIndex() const;
    void SetProjCubeLerpDist(float fDist);
    float GetProjCubeLerpDist() const;
    void SetDistanceFade(bool bEnable, float fStart, float fDist);
    void RenderLightVolume(unsigned int uColour, bool bShowText) const;
    void RenderFrustum(unsigned int uColour, bool bShowText) const;
    bool IsVisible() const;
    void SetPreRenderFunctor(Asura_PhotonFunctor *pxFunctor);
    void ExecutePreRenderFunctor();
    bool HasPreRenderFunctor() const;
    bool GetLightIntensityAtPoint(const Asura_Vector_3 &xTestPoint, float &fR, float &fG, float &fB) const;
    const Asura_Bounding_Box &GetAABB() const;
private:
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
    /* 0x00B8 */ Asura_Bounding_Box m_xBB;
    /* 0x00D0 */ bool m_bBBValid;
public:
    void SetTextureIndex(int);
    void SetFalloffTextureIndex(int);
    void SetDetailTextureIndex(int);
    void SetScale(float);
    void SetIntensity(float fIntensity);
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
    float GetIntensity() const;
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
    static Asura_Photon *GetSunlightPhoton();
protected:
    static void SetSunlightPhoton(Asura_Photon *pxSunlight);
private:
    static Asura_TrackingHandlePool<Asura_Photon> *s_pxDynamicPhotonList;
    static Asura_Photon *s_pxSunlight;
    static void Platform_ProjectorShadersInitialise();
    static void Platform_ProjectorShadersShutdown();
    static void Platform_ProjectorShadersReset();
};

// guess: Asura_PhotonAABBFunctor: out-of-line functions in Asura_Photon.cpp (5)
// pdbx: 0x1D8F8, 16 bytes
class Asura_PhotonAABBFunctor {
public:
    Asura_PhotonAABBFunctor(const Asura_Bounding_Box &xAABB, const Asura_Photon **ppxPhotonArray, unsigned int uArraySize);
private:
    Asura_PhotonAABBFunctor(const Asura_PhotonAABBFunctor &);
public:
    bool ShouldStop() const;
    unsigned int GetNumPhotons() const;
    void operator()(Asura_Photon &xPhoton);
    void AddPhoton(const Asura_Photon &xPhoton);
private:
    Asura_PhotonAABBFunctor &operator=(const Asura_PhotonAABBFunctor &);
    /* 0x0000 */ const Asura_Photon **m_ppxPhotons;
    /* 0x0004 */ const unsigned int m_uMaxPhotons;
    /* 0x0008 */ const Asura_Bounding_Box &m_xAABB;
    /* 0x000C */ unsigned int m_uNumPhotons;
};

// guess: Asura_Photon_Iterator: out-of-line functions in Asura_Photon.cpp (9)
// pdbx: 0x1D8C5, 8 bytes
class Asura_Photon_Iterator {
public:
    Asura_Photon_Iterator(Asura_TrackingHandlePool<Asura_Photon> *pxPhotonPool, bool bCacheSun);
    ~Asura_Photon_Iterator();
    void Next();
    void Begin();
    void Restart();
    bool End() const;
    Asura_Photon *GetCurrentPointer() const;
    bool Done() const;
    Asura_Photon *GetCurrent() const;
private:
    /* 0x0000 */ Asura_TrackingHandlePool_Iterator<Asura_Photon> *m_pxIterator;
    /* 0x0004 */ bool m_bCacheSun;
    /* 0x0005 */ bool m_bCacheSunRequested;
    /* 0x0006 */ bool m_bBegan;
    /* 0x0007 */ bool m_bEnded;
};

// guess: DynamicPhotonBVH_BBRetrievalWrapper: out-of-line functions in Asura_Photon.cpp (1)
// pdbx: 0x1D8E7, 1 bytes
class DynamicPhotonBVH_BBRetrievalWrapper {
public:
    static void GetAABB(const Asura_Photon &xPhoton, Asura_Bounding_Box &xAABB);
};
