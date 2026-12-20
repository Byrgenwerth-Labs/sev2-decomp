#include "Debugging/Asura_DebugText.h"
#include "Interface/Asura_CommandConsole.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Overlay_Quad.h"
#include "Rendering/Asura_Render.h"

// data: 0x01A3100C
bool Asura_Render::s_abSystemEnabled[ASURA_RENDER_NUM_SYSTEMS] = {
    false, false, true, false, false,
    false, false, true, false, false,
    false, true, false, false, false,
    false, false, false, false, false,
    false, false, false, false, false
};
// data: 0x01A31025
bool Asura_Render::s_bStaticSubdivision = true;
// data: 0x01A31026
bool Asura_Render::s_bEnableBatchedLineRendering = true;
// data: 0x01A31028
int Asura_Render::s_iPatchesSubdivLevel = 3;

// data: 0x01E5F600
Asura_Render_States Asura_Render::CurrentStates;
// data: 0x01E5F664
unsigned int Asura_Render::s_uNumSkinHierarchiesOutOfView = 0;
// data: 0x01E5F668
unsigned int Asura_Render::s_uNumSmoothSkinsRendered = 0;
// data: 0x01E5F66C
unsigned int Asura_Render::s_uNumHierarchiesRendered = 0;
// data: 0x01E5F670
int Asura_Render::s_aiNumberOfTrianglesRendered[ASURA_RENDER_TTYPE_COUNT];
// data: 0x01E5F69C
bool Asura_Render::s_bCutsceneHasCameraControl = false;
// data: 0x01E5F69D
bool Asura_Render::s_bPatchesOn = false;
// data: 0x01E5F69E
bool Asura_Render::s_bRenderMirrored = false;
// data: 0x01E5F69F
bool Asura_Render::s_bRenderForWidescreen = false;
// data: 0x01E5F6A0
ASURA_RENDERSTYLE_ID Asura_Render::s_eRenderStyle = ASURA_RENDERSTYLE_NORMAL;
// data: 0x01E5F6A4
int Asura_Render::s_iNumTriPassesRendered = 0;
// data: 0x01E5F6A8
int Asura_Render::s_iNumberOfPatchesRendered = 0;
// data: 0x01E5F6AC
bool Asura_Render::s_bCurrentlyRendering = false;
// data: 0x01E5F6AD
bool Asura_Render::s_bWireframe = false;
// data: 0x01E5F6AE
bool Asura_Render::m_bIsCurrentlyHDR = false;
// data: 0x01E5F6AF
bool Asura_Render::s_bEnableHiResScreenshotMode = false;
// data: 0x01E5F6B0
bool Asura_Render::s_bDisableMipMaps = false;

// match: 0x013E9800
float Asura_Font_System::GetPlatformYScaleFactor()
{
    return 1.0f;
}

// data: 0x01E5F6B4
Asura_Vector_2 Asura_Render::s_xSubPixelOffset(0.0f, 0.0f);

// match: 0x013E9830
void Asura_Render::EarlyShutdown()
{
}

// match: 0x013E9860
void Asura_Render::LateShutdown()
{
}

// data: 0x01E5F6C0
Asura_Overlay_Quad Asura_Render::Overlay;

// match: 0x013E9890
void Asura_Render::ClearScreen(unsigned int uRGBA)
{
}

// match: 0x013E98C0
void Asura_Render::RenderLine(const Asura_Vector_3 &, const Asura_Vector_3 &, unsigned int)
{
}

// match: 0x013E98F0
void Asura_Render::Render2DLine(float, float, float, float, unsigned int)
{
}

// match: 0x013E9920
void Asura_Render::Render2DLine(const Asura_Vector_2 &, const Asura_Vector_2 &, unsigned int)
{
}

// match: 0x013E9950
void Asura_Render::RenderBB(const Asura_Bounding_Box &, const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const unsigned int)
{
}

// match: 0x013E9980
void Asura_Overlay_Quad::Platform_Render()
{
}

// match: 0x013E99C0
void Asura_Render::Platform_EarlyShutdown()
{
}

// match: 0x013E99F0
void Asura_Render::Platform_LateShutdown()
{
}

// match: 0x013E9A20
void Asura_Render::Platform_AllowFullScreenRendering()
{
}

// match: 0x013E9A50
void Asura_Render::Platform_ApplyCameraSettings()
{
}

// match: 0x013E9A80
void Asura_Render::BeginFrame()
{
}

// match: 0x013E9AB0
void Asura_Render::EndFrame()
{
    Asura_DebugText::RenderAll();
}

// match: 0x013E9B00
void Asura_Render::Platform_FlushDisplay()
{
}

// match: 0x013E9B30
void Asura_Render::Initialise()
{
    Asura_CommandConsole::AddVar(L"Render.Enable.HUD", &s_abSystemEnabled[16]);
}

// match: 0x013E9B90
void Asura_Render::Platform_ClearZBuffer()
{
}

// match: 0x013E9BC0
void Asura_Render::Reset()
{
}

// match: 0x013E9BF0
void Asura_Render::RenderLine(const Asura_AVector3 &xPoint1, const Asura_AVector3 &xPoint2, unsigned int uColour)
{
}

// match: 0x013E9C20
bool Asura_Render::Platform_SetVideoMode(int, int, bool)
{
    return true;
}

// match: 0x013E9C50
void Asura_Render::Platform_BeginSkyboxRendering()
{
}

// match: 0x013E9C80
void Asura_Render::Platform_EndSkyboxRendering()
{
}

// match: 0x013E9CB0
void Asura_Render::Platform_EndMRT()
{
}

// match: 0x013E9CE0
void Asura_Render::ApplyToneMapping()
{
}

// match: 0x013E9D10
void Asura_Render::Platform_ApplyToneMapping()
{
}

// match: 0x013E9D40
void Asura_Render::RenderAxes(const Asura_Vector_3 &xCentre, const Asura_Matrix_3x3 &xOrient, const float fSize, const float fAlpha)
{
}

// match: 0x013E9D70
void Asura_Render::Platform_BeginMRT()
{
}

// match: 0x013E9DA0
bool Asura_Render::SetVideoMode(int iWidth, int iHeight, bool bFSAA)
{
    return true;
}

// match: 0x013E9DD0
void Asura_Render::Platform_PrepareToRenderFirstPersonMesh()
{
}

// match: 0x013E9E00
void Asura_Render::Platform_FinishRenderFirstPersonMesh()
{
}

// match: 0x013E9E30
void Asura_Render::Platform_BeginDebugRender()
{
}

// match: 0x013E9E60
void Asura_Render::Platform_EndDebugRender()
{
}
