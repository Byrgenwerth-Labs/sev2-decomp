#include <float.h>
#include <math.h>

#include "Core/Asura_String.h"
#include "Debugging/Asura_RenderAnalysis.h"
#include "Rendering/Asura_DeferredShading.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Overlay_Quad.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Viewport.h"

// data: 0x01BA0760
bool Asura_RenderAnalysis::s_abModeFlags[8];
// data: 0x01BA0768
Asura_RenderAnalysis::ModeEnum Asura_RenderAnalysis::s_eMode = Asura_RenderAnalysis::OFF;
// data: 0x01A2D398
float Asura_RenderAnalysis::s_fPFXAnalysisOpacity = 0.025f;

// data: 0x01BA0780
static const Asura_RGBA g_axHeatCols[6] = {
    Asura_RGBA(0xFF000000),
    Asura_RGBA(0xFF0000FF),
    Asura_RGBA(0xFF00FF00),
    Asura_RGBA(0xFFFFFF00),
    Asura_RGBA(0xFFFF0000),
    Asura_RGBA(0xFFFFFFFF)
};

// data: 0x01BA07E0
static const Asura_RGBA g_axPFXHeatCols[4] = {
    Asura_RGBA(0xFF00FF00),
    Asura_RGBA(0xFFFFFF00),
    Asura_RGBA(0xFFFF8000),
    Asura_RGBA(0xFFFF0000)
};

// data: 0x01A2D39C
static int g_iNumHeatCols = 6;
// data: 0x01A2D3A0
static const Asura_RGBA *g_pxSelectedHeatMap = g_axHeatCols;
// data: 0x01BA076C
static float g_fHeatMin = 0.0f;
// data: 0x01A2D3A4
static float g_fHeatMax = 1.0f;
// data: 0x01BA0770
static float g_fHeatDisplayMin = 0.0f;
// data: 0x01A2D3A8
static float g_fHeatDisplayRange = 1.0f;
// data: 0x01A2D3AC
static bool g_bHeatAdaptive = true;
// data: 0x01BA0774
static const char *g_szHeatKeyHeading = NULL;
// data: 0x01BA0778
static bool g_bStencilOff = false;

// match: 0x00D65C40
// Asura_RenderAnalysis::ModeSelector
void Asura_RenderAnalysis::ModeSelector()
{
    s_abModeFlags[s_eMode] = !s_abModeFlags[s_eMode];
    ModeEnum eNewMode = NUM_MODES;
    for (int i = 0; i < NUM_MODES; ++i) {
        if (s_abModeFlags[i]) {
            eNewMode = static_cast<ModeEnum>(i);
        }
    }
    if (eNewMode == s_eMode) {
        eNewMode = OFF;
    }
    if (eNewMode == NUM_MODES) {
        eNewMode = s_eMode;
    }
    if (eNewMode != s_eMode) {
        if (s_eMode == LIGHTING_COMPLEXITY) {
            g_bStencilOff = !Asura_DeferredShading::GetUseStencilBuffer();
        }
        if (eNewMode == LIGHTING_COMPLEXITY) {
            Asura_DeferredShading::SetUseStencilBuffer(!g_bStencilOff);
        } else {
            Asura_DeferredShading::SetUseStencilBuffer(true);
        }
        s_eMode = eNewMode;
        ResetHeatMap();
        Platform_ChangeMode(eNewMode);
    }
    for (int i = 0; i < NUM_MODES; ++i) {
        s_abModeFlags[i] = (i == s_eMode);
    }
}

// match: 0x00D65E60
// Asura_RenderAnalysis::EndFrame
void Asura_RenderAnalysis::EndFrame()
{
    ModeSelector();
    if (g_fHeatMax > g_fHeatMin) {
        g_fHeatDisplayMin = Asura_Maths::Lerp(g_fHeatDisplayMin, g_fHeatMin, 0.1f);
        g_fHeatDisplayRange = Asura_Maths::Lerp(g_fHeatDisplayRange, g_fHeatMax - g_fHeatMin, 0.1f);
    }
    g_fHeatMin = FLT_MAX;
    g_fHeatMax = -FLT_MAX;
}

// match: 0x00D66100
// Asura_RenderAnalysis::SetHeatRange
void Asura_RenderAnalysis::SetHeatRange(bool bAdaptive, float fMin, float fMax, const char *szKeyHeading)
{
    if (IsMode(PFX_COMPLEXITY)) {
        g_pxSelectedHeatMap = g_axPFXHeatCols;
        g_iNumHeatCols = 4;
    } else {
        g_pxSelectedHeatMap = g_axHeatCols;
        g_iNumHeatCols = 6;
    }

    g_bHeatAdaptive = bAdaptive;
    g_fHeatMin = fMin;
    g_fHeatMax = fMax;
    g_fHeatDisplayMin = fMin;
    g_fHeatDisplayRange = fMax - fMin;
    g_szHeatKeyHeading = szKeyHeading;
}

// match: 0x00D66240
// stop: CRC static-init guard $S1 vs $S4 (missing earlier header statics; data CRC exact)
// Asura_RenderAnalysis::GetHeatColour
const Asura_RGBA &Asura_RenderAnalysis::GetHeatColour(float fValue)
{
    if (g_bHeatAdaptive) {
        if (fValue < g_fHeatMin) {
            g_fHeatMin = fValue;
        }
        if (fValue > g_fHeatMax) {
            g_fHeatMax = fValue;
        }
    }

    fValue = (static_cast<float>(g_iNumHeatCols) - 1.0f) * (fValue - g_fHeatDisplayMin) / g_fHeatDisplayRange;

    if (fValue <= 0.0f) {
        return g_pxSelectedHeatMap[0];
    } else if (fValue >= static_cast<float>(g_iNumHeatCols - 1)) {
        return g_pxSelectedHeatMap[g_iNumHeatCols - 1];
    } else {
        static Asura_RGBA xCol;
        xCol.Lerp(g_pxSelectedHeatMap[static_cast<int>(fValue)], g_pxSelectedHeatMap[static_cast<int>(fValue) + 1], fValue - static_cast<float>(static_cast<int>(fValue)));
        return xCol;
    }
}

// match: 0x00D664E0
// stop: CRC static-init guard $S2 vs $S5 (missing earlier header statics; data CRC exact)
// Asura_RenderAnalysis::GetHeatPFXColour
const Asura_RGBA &Asura_RenderAnalysis::GetHeatPFXColour(bool bHeatHaze)
{
    float fIntensity = bHeatHaze ? Asura_Maths::Min(GetPFXAnalysisOpacity() * 10.0f, 1.0f) : GetPFXAnalysisOpacity();
    static Asura_RGBA xCol;
    xCol.Set(fIntensity, fIntensity, fIntensity, 1.0f);
    return xCol;
}

// match: 0x00D666C0
// Asura_RenderAnalysis::RenderLegend
void Asura_RenderAnalysis::RenderLegend()
{
    if (IsMode(PFX_COMPLEXITY)) {
        const float fSW = static_cast<float>(Asura_Viewport::GetWidth());
        const float fSH = static_cast<float>(Asura_Viewport::GetHeight());
        const float fX = fSW * 0.9f;
        const float fY = fSH * 0.1f;
        const float fH = fSH * 0.035f;

        Asura_Overlay_Quad xQuad;
        xQuad.TranslucencyMode = ASURA_TRANSLUCENCY_OFF;
        xQuad.m_eTextureOp = ASURA_TEXTUREOP_DIFFUSE;
        xQuad.TextureIndex = -1;

        unsigned int uNormalLayers = (s_fPFXAnalysisOpacity < 0.0001f) ? 0 : Asura_Maths::Max(static_cast<unsigned int>(Asura_Maths::Ceil(1.0f / s_fPFXAnalysisOpacity)), 1u);
        unsigned int uHeatHazeLayers = (s_fPFXAnalysisOpacity < 0.0001f) ? 0 : Asura_Maths::Max(static_cast<unsigned int>(Asura_Maths::Ceil(1.0f / (s_fPFXAnalysisOpacity * 10.0f))), 1u);

        Asura_Font_System::Print(fX, fY, 0xFFFFFFFF, 0x1028, "Normal PFX (%d levels)", uNormalLayers);
        Asura_Font_System::Print(fX, fY + fH, 0xFFFFFFFF, 0x1028, "HeatHaze (%d levels)", uHeatHazeLayers);

        Asura_Render::FlushDisplay();
    } else {
        RenderHeatKey();
    }
}


























// match: 0x00D66A10
// stop: MATCH? repeated ucIgnore statics (tool gap; data CRC exact)
// Asura_RenderAnalysis::RenderHeatKey
void Asura_RenderAnalysis::RenderHeatKey()
{
    if (!g_szHeatKeyHeading) {
        return;
    }

    const float fSW = static_cast<float>(Asura_Viewport::GetWidth());
    const float fSH = static_cast<float>(Asura_Viewport::GetHeight());
    const float fX = fSW * 0.9f;
    const float fY = fSH * 0.1f;
    const float fW = fSW * 0.017f;
    const float fH = fSH * 0.8f;

    Asura_Overlay_Quad xQuad;
    xQuad.TranslucencyMode = ASURA_TRANSLUCENCY_OFF;
    xQuad.m_eTextureOp = ASURA_TEXTUREOP_DIFFUSE;
    xQuad.TextureIndex = -1;

    float fD = fH / static_cast<float>(g_iNumHeatCols - 1);
    unsigned int uLastCol = g_pxSelectedHeatMap[0].ToUIntARGB(false);
    for (int i = 1; i < g_iNumHeatCols; ++i) {
        unsigned int uCol = g_pxSelectedHeatMap[i].ToUIntARGB(false);
        xQuad.SetGouraudColour(uCol, uCol, uLastCol, uLastCol);
        xQuad.SetRectXY(fX, fY + fH - static_cast<float>(i) * fD, fW, fD);
        xQuad.Render(true);
        uLastCol = uCol;
    }

    const float fNumSlices = 10.0f;
    float fExp = log10f(g_fHeatDisplayRange / fNumSlices);
    fExp = floor(fExp);
    float fSlice = Asura_Maths::Power(10.0f, fExp) * 2.5f;
    int iDecPlaces = 1 - static_cast<int>(fExp);
    if (g_fHeatDisplayRange / fSlice > fNumSlices) {
        fSlice = Asura_Maths::Power(10.0f, fExp) * 10.0f;
        iDecPlaces = -1 - static_cast<int>(fExp);
    }






    ASURA_ASSERT(g_fHeatDisplayRange/fSlice <= fNumSlices, "Ben Maths fail!");
    iDecPlaces = Asura_Maths::ClampToRange(iDecPlaces, 0, 5);
    char szFormat[6];
    Asura_PrintfToBfr(szFormat, "%%1.%df", 6, true, iDecPlaces);

    Asura_Font_System::SetFont(0);
    for (float f = ceil(g_fHeatDisplayMin / fSlice) * fSlice; f <= g_fHeatDisplayMin + g_fHeatDisplayRange; f += fSlice) {
        float fYY = (fY + fH) - ((f - g_fHeatDisplayMin) * fH) / g_fHeatDisplayRange;
        Asura_Font_System::Print(fX + fW + 5.0f, fYY, 0xFFFFFFFF, 0x1040, szFormat, f);
        Asura_Render::Render2DLine(fX - 2.0f, fYY, fX + fW + 2.0f, fYY, 0xFFFFFFFF);
    }

    Asura_Font_System::Print(fSW, fSH, 0xFFFFFFFF, 0x28, g_szHeatKeyHeading);
    Asura_Render::FlushDisplay();
}

// match: 0x00D67080
// Asura_RenderAnalysis::ResetHeatMap
void Asura_RenderAnalysis::ResetHeatMap()
{
    g_fHeatMin = 0.0f;
    g_fHeatMax = 1.0f;
    g_fHeatDisplayMin = 0.0f;
    g_fHeatDisplayRange = 1.0f;
    g_bHeatAdaptive = true;
    g_szHeatKeyHeading = NULL;
}

// match: 0x00D67120
// Asura_RenderAnalysis::GetNumHeatColor
unsigned int Asura_RenderAnalysis::GetNumHeatColor()
{
    return g_iNumHeatCols;
}
