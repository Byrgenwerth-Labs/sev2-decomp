#pragma once

#include "Core/Asura_Maths.h"
#include "Debugging/Asura_Assert.h"

class Asura_AMatrix4x4;
class Asura_Chunk_Stream;
class Asura_MaterialResponse;
class Asura_RenderPhotonData;
class Asura_StaticBVH;

// pdbx: 0x18562, 64 bytes
class Asura_EnvironmentRenderer_Strip {
public:
    /* 0x0000 */ unsigned int m_uVertexBufferId;
    /* 0x0004 */ unsigned int m_uIndexBufferId;
    /* 0x0008 */ unsigned int m_uNumberOfVertices;
    /* 0x000C */ unsigned int m_uNumberOfIndices;
    /* 0x0010 */ unsigned int m_uStartVertex;
    /* 0x0014 */ unsigned int m_uStartIndex;
    /* 0x0018 */ unsigned int m_auMaterialResponseHashIDs[2];
    /* 0x0020 */ unsigned int m_uFlags;
    /* 0x0024 */ unsigned int m_uNumberOfTriangles;
    /* 0x0028 */ Asura_Bounding_Box m_xBoundingBox;
};

class Asura_Environment_Renderer {
    enum ASURA_ENV_RENDER_TYPE {
        ASURA_ENV_RENDER_TYPE_OPAQUE = 0,
        ASURA_ENV_RENDER_TYPE_TRANSPARENT = 1,
        ASURA_ENV_RENDER_TYPE_DECAL = 2,
        ASURA_ENV_RENDER_TYPE_OPAQUE_ALPHATEST = 3
    };
    enum ASURA_ENV_VERTEX_TYPE {
        ASURA_ENV_VERTEX_TYPE_ENV = 0,
        ASURA_ENV_VERTEX_TYPE_WATER = 1,
        ASURA_ENV_VERTEX_TYPE_SHADOW_OPAQUE = 2,
        ASURA_ENV_VERTEX_TYPE_SHADOW_ALPHA = 3,
        ASURA_ENV_VERTEX_TYPE_ZPREPASS = 4
    };
    enum ASURA_ENV_STRIP_FLAGS {
        ASURA_ENV_NO_CSM_SHADOWS = 1
    };
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void Update();
    static void RenderZPrePass();
    static void RenderOpaque();
    static void RenderTransparent();
    static void ReadStripInformation(Asura_Chunk_Stream &);
    static unsigned int GetNumberOfStrips();
    static void PrefetchStrip(unsigned int);
    static const Asura_Bounding_Box &GetBoundingBox(unsigned int);
    static const Asura_MaterialResponse *GetMaterial(unsigned int, unsigned int);
    static unsigned int GetFlags(unsigned int);
    static unsigned int GetNumberOfIndices(unsigned int);
    static unsigned int GetNumberOfVertices(unsigned int);
    static void SetTexturePriorities();



































    // match: 0x0114E640
    static Asura_EnvironmentRenderer_Strip &GetStrip(unsigned int uStrip)
    {
        ASURA_ASSERT(uStrip<s_uNumberOfStrips, "Code bug: invalid strip");
        return s_pxEnvironmentStrips[uStrip];
    }
    static bool RenderToShadowCubemap(const Asura_RenderPhotonData &, Asura_AMatrix4x4 *, int);
    static void RenderToShadowProjector(const Asura_RenderPhotonData &, Asura_AMatrix4x4 *);
    static void RenderToCSMShadow(const unsigned int, Asura_AMatrix4x4 *);
    static void GetStripOrderInformation();
    static const Asura_StaticBVH *GetEnvironmentBVH();
    static unsigned char *GetStripCSMVisArray();
    static void CreateBVH();
    static void UpdateVisibilityOfStrips();
private:
    static void RenderWater();
    static void RenderEnvironment(const ASURA_ENV_RENDER_TYPE);
    static bool IsStripVisibleFromCurrentCamera(const unsigned int);
    static void DoVisibilityTask();
    static unsigned int s_uNumberOfStrips;
    static Asura_EnvironmentRenderer_Strip *s_pxEnvironmentStrips;
    static unsigned int s_uStripVisibilityQueryFrameCount;
    static unsigned int s_uNumStripsForVisibility;
    static unsigned char *s_pucStripVisibility;
    static unsigned char *s_pucStripCSMVis;
    static Asura_StaticBVH *s_pxPrimitivesBVH;
    static unsigned int Platform_GetNumberOfStrips();
    static void Platform_PrefetchStrip(unsigned int);
    static const Asura_Bounding_Box &Platform_GetBoundingBox(unsigned int);
    static const Asura_MaterialResponse *Platform_GetMaterial(unsigned int, unsigned int);
    static void MarkStripAsVisible(unsigned int);
    static void Platform_RenderOpaqueStrip(const Asura_EnvironmentRenderer_Strip *, const Asura_MaterialResponse *, const Asura_MaterialResponse *, const Asura_MaterialResponse *&, const Asura_MaterialResponse *&, unsigned int);
    static bool Platform_PreRenderSetup(const ASURA_ENV_RENDER_TYPE);
    static void Platform_PassSpecificRenderSetup(const ASURA_ENV_RENDER_TYPE);
    static void Platform_PostRenderCleanup(const ASURA_ENV_RENDER_TYPE);
    static bool Platform_PerStripSetup(const ASURA_ENV_RENDER_TYPE, const Asura_MaterialResponse *, const Asura_EnvironmentRenderer_Strip *, unsigned int);
    static void Platform_PerStripRender(const ASURA_ENV_RENDER_TYPE, const Asura_EnvironmentRenderer_Strip *, const Asura_MaterialResponse *, const Asura_MaterialResponse *, const Asura_MaterialResponse *&, const Asura_MaterialResponse *&, unsigned int);
    static void Platform_BindIndexBuffer(unsigned int);
    static void Platform_BindVertexBuffer(unsigned int, ASURA_ENV_VERTEX_TYPE);
    static void Render_ZPrePassSolidAlphaTestStrips();
public:
private:
    static bool Platform_ZPrePassSetup();
    static void Platform_ZPrePassCleanup();
    static void Platform_ZPrePassRender(const Asura_EnvironmentRenderer_Strip *, unsigned int);
    static bool Platform_RenderWaterSetup();
    static bool Platform_RenderWaterStrip(const Asura_EnvironmentRenderer_Strip *, const Asura_MaterialResponse *, const Asura_MaterialResponse *, const unsigned int);
    static void Platform_RenderWaterCleanup();
    static bool Platform_ShadowPreRenderSetup(const Asura_RenderPhotonData *, Asura_AMatrix4x4 *, bool);
    static bool Platform_ShadowSetupPass(ASURA_ENV_VERTEX_TYPE, bool, Asura_AMatrix4x4 *);
    static void Platform_RenderShadowStrip(const Asura_EnvironmentRenderer_Strip *, const Asura_MaterialResponse *, const unsigned int, ASURA_ENV_VERTEX_TYPE, bool);
    static void Platform_RenderShadowCleanup(bool, bool);
    static bool IsOpaqueStrip(unsigned int);
    static bool IsSolidAlphaTestStrip(unsigned int);
    static bool IsWaterStrip(unsigned int);
    static bool IsDecalStrip(unsigned int);
    static bool IsTransparentStrip(unsigned int);
    static bool ShouldStripCastShadow(unsigned int);
    static bool s_bEnvironmentZPrePassed;
    static unsigned int s_uNumberOfStripsRendered;
    static unsigned int s_uNumOpaqueStrips;
    static unsigned int s_uNumSolidAlphaStrips;
    static unsigned int s_uNumDecalStrips;
    static unsigned int s_uNumWaterStrips;
    static unsigned int s_uNumTransparentStrips;
    static unsigned int s_uFirstSolidAlphaStrip;
    static unsigned int s_uEndSolidAlphaStrips;
    static unsigned int s_uFirstDecalStrip;
    static unsigned int s_uFirstTransDecalStrip;
    static unsigned int s_uEndDecalStrips;
    static unsigned int s_uFirstWaterStrip;
    static unsigned int s_uEndWaterStrips;
    static unsigned int s_uFirstTransparentStrip;
    static unsigned int s_uEndTransparentStrips;
    static bool s_bStripInformationGathered;
    static bool s_bRefractiveStripsVisible;
};

// match: 0x0114E0F0
inline bool Asura_Environment_Renderer::IsOpaqueStrip(unsigned int uStripNo)
{
    return uStripNo < s_uNumOpaqueStrips;
}

// match: 0x0114D7F0
inline bool Asura_Environment_Renderer::IsSolidAlphaTestStrip(unsigned int uStripNo)
{
    return (uStripNo >= s_uFirstSolidAlphaStrip && uStripNo < s_uEndSolidAlphaStrips);
}

// match: 0x0114D860
inline bool Asura_Environment_Renderer::IsDecalStrip(unsigned int uStripNo)
{
    return (uStripNo >= s_uFirstDecalStrip && uStripNo < s_uEndDecalStrips);
}

// match: 0x0114E050
inline bool Asura_Environment_Renderer::ShouldStripCastShadow(unsigned int uStripNo)
{
    return IsOpaqueStrip(uStripNo) || IsSolidAlphaTestStrip(uStripNo);
}
