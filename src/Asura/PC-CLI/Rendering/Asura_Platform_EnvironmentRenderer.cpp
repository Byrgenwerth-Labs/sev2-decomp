#include "Rendering/Asura_Environment_Renderer.h"














// match: 0x013E9370
unsigned int Asura_Environment_Renderer::Platform_GetNumberOfStrips()
{
    return 0;
}
// match: 0x013E93A0
void Asura_Environment_Renderer::Platform_PrefetchStrip(unsigned int uStrip) {}
// match: 0x013E93D0
const Asura_Bounding_Box &Asura_Environment_Renderer::Platform_GetBoundingBox(unsigned int uStrip)
{
    static Asura_Bounding_Box s_xBoundBox;
    return s_xBoundBox;
}
// match: 0x013E9410
const Asura_MaterialResponse *Asura_Environment_Renderer::Platform_GetMaterial(unsigned int uStrip, unsigned int uPass)
{
    return 0;
}

// match: 0x013E9440
bool Asura_Environment_Renderer::Platform_PreRenderSetup(const ASURA_ENV_RENDER_TYPE eRenderType) { return false; }
// match: 0x013E9470
void Asura_Environment_Renderer::Platform_PassSpecificRenderSetup(const ASURA_ENV_RENDER_TYPE eRenderType) {}
// match: 0x013E94A0
void Asura_Environment_Renderer::Platform_PostRenderCleanup(const ASURA_ENV_RENDER_TYPE eRenderType) {}
// match: 0x013E94D0
bool Asura_Environment_Renderer::Platform_PerStripSetup(const ASURA_ENV_RENDER_TYPE eRenderType, const Asura_MaterialResponse *pxMaterial1, const Asura_EnvironmentRenderer_Strip *pxStrip, unsigned int uStripNumber) { return false; }
// match: 0x013E9500
void Asura_Environment_Renderer::Platform_RenderOpaqueStrip(
    const Asura_EnvironmentRenderer_Strip *pxStrip,
    const Asura_MaterialResponse *pxMaterial1,
    const Asura_MaterialResponse *pxMaterial2,
    const Asura_MaterialResponse *&pxLastRenderedMaterial1,
    const Asura_MaterialResponse *&pxLastRenderedMaterial2, unsigned int uStripNumber) {}
// match: 0x013E9530
void Asura_Environment_Renderer::Platform_PerStripRender(
    const ASURA_ENV_RENDER_TYPE eRenderType,
    const Asura_EnvironmentRenderer_Strip *pxStrip,
    const Asura_MaterialResponse *pxMaterial1,
    const Asura_MaterialResponse *pxMaterial2,
    const Asura_MaterialResponse *&pxLastRenderedMaterial1,
    const Asura_MaterialResponse *&pxLastRenderedMaterial2, unsigned int uStripNumber) {}
// match: 0x013E9560
void Asura_Environment_Renderer::Platform_BindIndexBuffer(unsigned int uIndexBufferID) {}
// match: 0x013E9590
void Asura_Environment_Renderer::Platform_BindVertexBuffer(unsigned int uVertexBufferID, ASURA_ENV_VERTEX_TYPE eVertexType) {}
// match: 0x013E95C0
bool Asura_Environment_Renderer::Platform_ZPrePassSetup() { return false; }
// match: 0x013E95F0
void Asura_Environment_Renderer::Platform_ZPrePassCleanup() {}
// match: 0x013E9620
void Asura_Environment_Renderer::Platform_ZPrePassRender(const Asura_EnvironmentRenderer_Strip *pxStrip, unsigned int uStripNumber) {}
// match: 0x013E9650
bool Asura_Environment_Renderer::Platform_RenderWaterSetup() { return false; }
// match: 0x013E9680
bool Asura_Environment_Renderer::Platform_RenderWaterStrip(
    const Asura_EnvironmentRenderer_Strip *pxStrip, const Asura_MaterialResponse *pxMaterial1, const Asura_MaterialResponse *pxMaterial2, const unsigned int uStripIndex) { return false; }
// match: 0x013E96B0
void Asura_Environment_Renderer::Platform_RenderWaterCleanup() {}
// match: 0x013E96E0
bool Asura_Environment_Renderer::Platform_ShadowPreRenderSetup(
    const Asura_RenderPhotonData *pxRenderData,
    Asura_AMatrix4x4 *pxViewProjectionMatrix, bool bIsCubeMap) { return false; }
// match: 0x013E9710
bool Asura_Environment_Renderer::Platform_ShadowSetupPass(ASURA_ENV_VERTEX_TYPE ePassVertexType, bool bIsCSM, Asura_AMatrix4x4 *pxViewProjectionMatrix) { return false; }
// match: 0x013E9740
void Asura_Environment_Renderer::Platform_RenderShadowStrip(
    const Asura_EnvironmentRenderer_Strip *pxStrip,
    const Asura_MaterialResponse *pxMaterial1, const unsigned int uStripIndex, ASURA_ENV_VERTEX_TYPE ePassVertexType, bool bIsCSM) {}
// match: 0x013E9770
void Asura_Environment_Renderer::Platform_RenderShadowCleanup(bool bAlphaSetup, bool bIsCSM) {}
