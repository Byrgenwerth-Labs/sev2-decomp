#pragma once

#include "Rendering/Asura_Colour.h"

class Asura_RenderAnalysis {
public:
    enum ModeEnum {
        OFF = 0,
        DEFERRED_BUFFERS = 1,
        CSM_SHADOW_ONLY = 2,
        LIGHTING_COMPLEXITY = 3,
        SHADOW_COMPLEXITY = 4,
        SHADER_COMPLEXITY = 5,
        TEXTURE_STREAMING = 6,
        PFX_COMPLEXITY = 7,
        NUM_MODES = 8
    };

    static bool s_abModeFlags[8];
    static void Initialise();
    static void Shutdown();
    static void EndFrame();

    // match: 0x00D661F0
    // Asura_RenderAnalysis::IsMode
    static bool IsMode(Asura_RenderAnalysis::ModeEnum eMode)
    {
        return s_eMode == eMode;
    }

    // match: 0x00D66680
    // Asura_RenderAnalysis::GetPFXAnalysisOpacity
    static float GetPFXAnalysisOpacity() { return s_fPFXAnalysisOpacity; }

    static const Asura_RGBA &GetHeatPFXColour(bool bHeatHaze);
    static const Asura_RGBA &GetHeatColour(float fValue);
    static unsigned int GetNumHeatColor();
    static void SetHeatRange(bool bAdaptive, float fMin, float fMax, const char *szKeyHeading);
    static void RenderLegend();
    static void ResetHeatMap();
    static void RenderHeatKey();

private:
    static void ModeSelector();
    static void Platform_Initialise();
    static void Platform_Shutdown();
    static void Platform_ChangeMode(Asura_RenderAnalysis::ModeEnum eMode);

    static Asura_RenderAnalysis::ModeEnum s_eMode;
    static float s_fPFXAnalysisOpacity;
};
