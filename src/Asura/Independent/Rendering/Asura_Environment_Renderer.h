#pragma once

class Asura_AMatrix4x4;
class Asura_Chunk_Stream;
class Asura_EnvironmentRenderer_Strip;
class Asura_MaterialResponse;
class Asura_RenderPhotonData;
class Asura_StaticBVH;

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
    static Asura_EnvironmentRenderer_Strip &GetStrip(unsigned int);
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
