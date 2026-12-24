#pragma once

#include "Core/Asura_Maths.h"
#include "Rendering/Asura_Frustum.h"
#include "Debugging/Asura_RenderAnalysis.h"
class Asura_AMatrix4x4;
class Asura_Animation;
class Asura_Photon;
class Asura_RenderPhotonData;
class Asura_Vector_2;
class Asura_Vector_3;

class Asura_DeferredShading {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void Update();
    static void Render();
    static void RenderDebugOutput();
    static void AddConsoleCommands();
    static bool IsShowingDeferredBuffers();
    static bool IsRenderingPhotonOutlines();
    static bool IsShowingProjectorFrustums();
    static bool IsShowingLightingComplexity();
    static bool IsUsingZBufferOptimization();
    // match: 0x00D65DE0
    // Asura_DeferredShading::GetUseStencilBuffer
    static bool GetUseStencilBuffer() { return s_bUseStencilBuffer; }
    // match: 0x00D65E20
    // Asura_DeferredShading::SetUseStencilBuffer
    static void SetUseStencilBuffer(bool bUse) { s_bUseStencilBuffer = bUse; }
    static bool GetShowStencils();
    static void SetShowDeferredBuffers(bool);
    static void SetRenderPhotonOutlines(bool);
    static void CalculateSphereData(const int, const int, int &);
    static void CreateSphere(Asura_Vector_3 *, const int, const int, const int, const float);
    static void CalculateIndexedSphereData(const int, const int, int &, int &);
    static void CreateIndexedSphere(Asura_Vector_2 *, const int, unsigned short *, const int, const int, const int);
    static void CalculateIndexedSphereSegmentData(const int, const int, int &, int &);
    static void CreateIndexedSphereSegment(Asura_Vector_3 *, const int, unsigned short *, const int, const int, const int);
    static const unsigned short *GetCubeIndices();
    static unsigned int GetNumCubeIndices();
    static const Asura_Vector_3 *GetCubeVertices();
    static unsigned int GetNumCubeVertices();

private:
    static void Platform_Initialise();
    static void Platform_Shutdown();
    static void Platform_Reset();
    static void Platform_RenderDebugOutput();
    static void Platform_BeginRender();
    static void Platform_EndRender();
    static void AddPhoton(Asura_Photon &);
    static void AddProjector(Asura_Photon &);
    static void Platform_BeginRenderPhotons();
    static void Platform_EndRenderPhotons();
    static void Platform_RenderPhoton(const Asura_RenderPhotonData &);
    static void Platform_BeginRenderProjectors();
    static void Platform_EndRenderProjectors();
    static void Platform_RenderProjector(const Asura_RenderPhotonData &);
    static Asura_Vector_3 GetPointOnSphere(float, float);

    static bool s_bShowingPhotonOutlines;
    static bool s_bShowProjectorFrustums;
    static bool s_bShowLightingComplexity;
    static bool s_bUseZBufferOptimization;
    static bool s_bUseStencilBuffer;
    static bool s_bShowStencils;
};

// pdbx: 0x185A7, 4 bytes
class Asura_EnvShadowCaster {
public:
    // match: 0x0114E130
    unsigned int GetPrimitivesID() const { return m_usPrimitivesID; }
    // match: 0x0114E170
    bool ShouldRenderForCubemapFace(int iFace) const { return (m_usCubemapFrustaFlags & (1 << iFace)) != 0; }
    // match: 0x01147DC0
    void Set(unsigned int uPrimitivesID, unsigned int uCubeMapFrustaFlags)
    {
        m_usPrimitivesID = static_cast<unsigned short>(uPrimitivesID);
        m_usCubemapFrustaFlags = static_cast<unsigned short>(uCubeMapFrustaFlags);
    }
private:
    /* 0x0000 */ unsigned short m_usPrimitivesID;
    /* 0x0002 */ unsigned short m_usCubemapFrustaFlags;
};

// pdbx: 0x185B0, 8 bytes
class Asura_ObjShadowCaster {
public:
    // match: 0x01147950
    Asura_Animation *GetAnimation() const
    {
        return m_pxAnimation;
    }
    bool ShouldRenderForCubemapFace(int iFace) const;
    // match: 0x011477D0
    void Set(Asura_Animation *pxAnimation, unsigned int uCubeMapFrustaFlags)
    {
        m_pxAnimation = pxAnimation;
        m_uCubemapFrustaFlags = uCubeMapFrustaFlags;
    }
private:
    /* 0x0000 */ Asura_Animation *m_pxAnimation;
    /* 0x0004 */ unsigned int m_uCubemapFrustaFlags;
};

// pdbx: 0x23E5A, 1732 bytes
class Asura_RenderPhotonData {
public:
    float GetDistanceFade() const;
    float GetShadowStrength() const;
    // match: 0x01145930
    const Asura_Photon &GetPhoton() const { return m_xPhoton; }
    // match: 0x01148B30
    const Asura_Photon &GetProjector() const { return m_xPhoton; }
    const Asura_Vector_3 &GetLightPosition() const;
    const Asura_Matrix_3x3 &GetOrientation() const;
    Asura_Vector_3 GetLightDirection() const;
    bool HasObjectShadows() const;
    bool HasEnvironmentShadows() const;
    bool HasCubeMapShadowMap() const;
    bool HasInstanceShadows() const;
    void GetViewMatrix(Asura_AMatrix4x4 &) const;
    void GetProjMatrix(Asura_AMatrix4x4 &) const;
    void GetViewProjMatrix(Asura_AMatrix4x4 &) const;
    // match: 0x01148B70
    const Asura_Frustum &GetFrustum() const { return m_xFrustum; }
    void GetViewMatrixForFace(unsigned int, Asura_AMatrix4x4 &) const;
    void GetProjMatrixForFace(Asura_AMatrix4x4 &) const;
    void FirstShadowCaster() const;
    const Asura_ObjShadowCaster *GetCurrentShadowCaster() const;
    void NextShadowCaster() const;
    unsigned int GetNumberOfShadowCasters() const;
    void FirstEnvShadowCaster() const;
    const Asura_EnvShadowCaster *GetCurrentEnvShadowCaster() const;
    void NextEnvShadowCaster() const;
    unsigned int GetNumberOfEnvShadowCasters() const;
    void FirstInstanceShadowCaster() const;
    const Asura_EnvShadowCaster *GetCurrentInstanceShadowCaster() const;
    void NextInstanceShadowCaster() const;
    unsigned int GetNumberOfInstanceShadowCasters() const;
    bool HasReachedMaxNumberOfShadowCasters() const;
    void AddShadowCaster(Asura_Animation *);
    void RemoveShadowCaster(Asura_Animation *);
    void AddEnvironmentShadowCaster(unsigned int, const Asura_Bounding_Box &);
    void AddInstanceShadowCaster(unsigned int, const Asura_Bounding_Box &);
    Asura_RenderPhotonData(const Asura_Photon &, float, float);
    ~Asura_RenderPhotonData();
    // match: 0x01145F80
    Asura_RenderPhotonData *GetNext() const { return m_pxNext; }
protected:
    int CalculateCubemapFrustaFlags(const Asura_Bounding_Box &) const;
    /* 0x0000 */ const Asura_Photon &m_xPhoton;
    /* 0x0004 */ Asura_RenderPhotonData *m_pxNext;
    /* 0x0008 */ float m_fShadowStrength;
    /* 0x000C */ Asura_Vector_3 m_xLightCentre;
    /* 0x0018 */ float m_fDistanceFade;
    /* 0x001C */ Asura_Frustum m_xFrustum;
    enum {
        MAX_SHADOW_CASTERS = 64,
    };
    /* 0x002C */ unsigned int m_uNumberOfShadowCasters;
    /* 0x0030 */ mutable unsigned int m_uIteratorIndex;
    /* 0x0034 */ Asura_ObjShadowCaster m_axShadowCasters[64];
    enum {
        MAX_ENV_SHADOW_CASTERS = 256,
    };
    /* 0x0234 */ unsigned int m_uNumberOfEnvShadowCasters;
    /* 0x0238 */ mutable unsigned int m_uEnvIteratorIndex;
    /* 0x023C */ Asura_EnvShadowCaster m_axEnvShadowCasters[256];
    enum {
        MAX_INSTANCE_SHADOW_CASTERS = 32,
    };
    /* 0x063C */ unsigned int m_uNumberOfInstanceShadowCasters;
    /* 0x0640 */ mutable unsigned int m_uInstanceIteratorIndex;
    /* 0x0644 */ Asura_EnvShadowCaster m_axInstanceShadowCasters[32];
};
