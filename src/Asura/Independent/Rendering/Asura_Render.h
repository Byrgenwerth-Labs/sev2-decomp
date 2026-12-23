#pragma once

#include "Core/Asura_Maths.h"
#include "Rendering/Asura_Overlay_Quad.h"
#include "Rendering/Asura_RenderStates.h"
#include "Camera/Asura_Camera.h"
#include "Rendering/Asura_Viewport.h"

enum ASURA_RENDERSTYLE_ID {
    ASURA_RENDERSTYLE_NORMAL = 0,
    ASURA_RENDERSTYLE_GRAPHICNOVEL = 1
};

enum ASURA_RENDER_SYSTEMS {
    ASURA_RENDER_SYSTEM_SKYBOX = 0,
    ASURA_RENDER_SYSTEM_ENV = 1,
    ASURA_RENDER_SYSTEM_ENV_FORWARD = 2,
    ASURA_RENDER_SYSTEM_OBJECTS = 3,
    ASURA_RENDER_SYSTEM_BOTANICALS = 4,
    ASURA_RENDER_SYSTEM_CARPET = 5,
    ASURA_RENDER_SYSTEM_INSTANCES = 6,
    ASURA_RENDER_SYSTEM_WATER = 7,
    ASURA_RENDER_SYSTEM_SHADOWS = 8,
    ASURA_RENDER_SYSTEM_BEAMS = 9,
    ASURA_RENDER_SYSTEM_DECALS = 10,
    ASURA_RENDER_SYSTEM_PHOTONS = 11,
    ASURA_RENDER_SYSTEM_PROJECTORS = 12,
    ASURA_RENDER_SYSTEM_PFX = 13,
    ASURA_RENDER_SYSTEM_CORONAS = 14,
    ASURA_RENDER_SYSTEM_LIGHTSHAFTS = 15,
    ASURA_RENDER_SYSTEM_FOG = 16,
    ASURA_RENDER_SYSTEM_FSFX = 17,
    ASURA_RENDER_SYSTEM_GUI = 18,
    ASURA_RENDER_SYSTEM_HUD = 19,
    ASURA_RENDER_SYSTEM_CLEARSCREEN = 20,
    ASURA_RENDER_SYSTEM_CSM = 21,
    ASURA_RENDER_SYSTEM_HDRBLOOM = 22,
    ASURA_RENDER_SYSTEM_SSAO = 23,
    ASURA_RENDER_SYSTEM_WEATHER = 24,
    ASURA_RENDER_NUM_SYSTEMS = 25
};

enum ASURA_RENDER_TTYPE {
    ASURA_RENDER_TTYPE_ENV = 0,
    ASURA_RENDER_TTYPE_ENVGLUE = 1,
    ASURA_RENDER_TTYPE_SELF = 2,
    ASURA_RENDER_TTYPE_HIER = 3,
    ASURA_RENDER_TTYPE_SKIN = 4,
    ASURA_RENDER_TTYPE_OBJ = 5,
    ASURA_RENDER_TTYPE_GLS = 6,
    ASURA_RENDER_TTYPE_WAT = 7,
    ASURA_RENDER_TTYPE_SHA = 8,
    ASURA_RENDER_TTYPE_PFX = 9,
    ASURA_RENDER_TTYPE_OTHER = 10,
    ASURA_RENDER_TTYPE_COUNT = 11
};

class Asura_Render {
    enum ScreenBorderType {
        SCREEN_BORDER_DISABLED = 0,
        SCREEN_BORDER_ACTUAL_SIZE = 1,
        SCREEN_BORDER_STRETCH_TO_FIT = 2,
        MAX_SCREEN_BORDER_TYPES = 3
    };
public:
    static void Initialise();
    static void EarlyShutdown();
    static void LateShutdown();
    static void Reset();
    static void BeginFrame();
    static void EndFrame();













































    // match: 0x00F80CA0
    static void ClearZBuffer() { Platform_ClearZBuffer(); }
    // match: 0x00D43C70
    // Asura_Render::FlushDisplay
    static void FlushDisplay() { Platform_FlushDisplay(); }
    static void ClearScreen(unsigned int);
    static void ApplyToneMapping();
    static bool IsCurrentlyHDR();
    static bool *GetShowHDRRegionVar();
    // match: 0x00CB0A70
    static void BeginMRT() { Platform_BeginMRT(); }
    // match: 0x00CB0AC0
    static void EndMRT() { Platform_EndMRT(); }
    static void DebugClearScreenToCyclingColour();



    // match: 0x011E5C20
    static void BeginSkyboxRendering() {
        Platform_BeginSkyboxRendering();
    }
    // match: 0x011E5C70
    static void EndSkyboxRendering() {
        Platform_EndSkyboxRendering();
    }
    // match: 0x00D43CC0
    static void AllowFullScreenRendering() { Platform_AllowFullScreenRendering(); }
    static bool SetVideoMode(int, int, bool);





    // match: 0x00F80CF0
    static void ApplyCameraSettings()
    {
        if (Asura_Camera::HasCameraChanged() || Asura_Viewport::HasChanged() || Asura_Camera::GetNumberOfCameras() > 1) {
            Platform_ApplyCameraSettings();
            Asura_Camera::ResetCameraChanged();
            Asura_Viewport::ResetChanged();
        }
    }
    static void RenderLine(const Asura_Vector_3 &, const Asura_Vector_3 &, unsigned int);
    static void RenderLine(const Asura_AVector3 &, const Asura_AVector3 &, unsigned int);
    static void Render2DLine(float, float, float, float, unsigned int);
    static void Render2DLine(const Asura_Vector_2 &, const Asura_Vector_2 &, unsigned int);
    static void RenderRect(const Asura_Bounding_Rectangle &, unsigned int);
    static void RenderBB(const Asura_Bounding_Box &, const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const unsigned int);
    static void RenderAxes(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const float, const float);
    static void RenderAxes(const Asura_AVector3 &, const Asura_AMatrix3x3 &, const float, const float);
    static void RenderTestCard();



















    // match: 0x01022B70
    static void SetEnableBatchedLineRendering(bool bEnable) { s_bEnableBatchedLineRendering = bEnable; }


    // match: 0x01022BB0
    static bool GetEnableBatchedLineRendering() { return s_bEnableBatchedLineRendering; }
    static ASURA_RENDERSTYLE_ID GetRenderStyle();
    static void SetRenderStyle(ASURA_RENDERSTYLE_ID);
    static bool GetEnableScreenClear();
    static void SetEnableScreenClear(bool);
    static bool GetPatchesOn();
    static void SetPatchesOn(bool);
    static int GetPatchesSubdivLevel();
    static void SetPatchesSubdivLevel(int);
    static bool GetStaticSubdivision();
    static void SetStaticSubdivision(bool);

































    // match: 0x00D33E80
    static bool GetCutsceneHasCameraControl() {
        return s_bCutsceneHasCameraControl;
    }
    // match: 0x00D28CF0
    static void SetCutsceneHasCameraControl(bool b) {
        s_bCutsceneHasCameraControl = b;
    }
    // match: 0x00C10210
    static bool ShouldRenderMirrored() {
        return s_bRenderMirrored;
    }
    static void SetRenderMirrored(bool);
    static void SetRenderForWidescreen(bool);
    static bool ShouldRenderForWidescreen();
    static void SetSystemEnabled(const ASURA_RENDER_SYSTEMS, const bool);
















    // match: 0x00BC8660
    static bool IsSystemEnabled(ASURA_RENDER_SYSTEMS eSystem) { return s_abSystemEnabled[eSystem]; }
    static void AddToTrianglesRendered(const int, const int, const ASURA_RENDER_TTYPE);
    static void AddToTriPassesRendered(int);
    static void AddToPatchesRendered(int);
    static bool IsRendering();

    static int GetNumberOfTrianglesRendered(ASURA_RENDER_TTYPE);
    static int GetNumTriPassesRendered();
    static int GetNumPatchesRendered();
    static void AddToSkinHierarchiesOutOfView(unsigned int);
    static unsigned int GetSkinHierarchiesOutOfViewThisFrame();






















    // match: 0x00D29CC0
    static int GetNumberOfTrianglesRendered()
    {

        unsigned int uTris = 0;
        for (int i = 0; i < ASURA_RENDER_TTYPE_COUNT; i++)
            uTris += s_aiNumberOfTrianglesRendered[i];
        return uTris;



    }


























    // match: 0x00BC86A0
    static void AddToSmoothSkinsRendered(unsigned int uCount) { s_uNumSmoothSkinsRendered += uCount; }
    // match: 0x00BC86E0
    static void AddToHierarchiesRendered(unsigned int uCount) { s_uNumHierarchiesRendered += uCount; }
    static void AddToShapesRendered(unsigned int);
    static unsigned int GetSmoothSkinsRenderedThisFrame();
    static unsigned int GetHierarchiesRenderedThisFrame();
    static unsigned int GetShapesRenderedThisFrame();
    static Asura_Overlay_Quad Overlay;
    static Asura_Render_States CurrentStates;








    // match: 0x00D6A2D0
    static void SetSubPixelOffset(const Asura_Vector_2 &xOffset) { s_xSubPixelOffset = xOffset; }
    // match: 0x00C10250
    static const Asura_Vector_2 &GetSubPixelOffset() { return s_xSubPixelOffset; }

    // match: 0x00D6A320
    static void EnableHiResScreenshotMode() { s_bEnableHiResScreenshotMode = true; }
    // match: 0x00D6A360
    static void DisableHiResScreenshotMode() { s_bEnableHiResScreenshotMode = false; }
    static bool IsHiResScreenshotModeEnabled() { return s_bEnableHiResScreenshotMode; } // match: 0x00BBBC00
    static void EnableMipMapping();
    static void DisableMipMapping();
    static bool IsMipMappingDisabled();
    static void PrepareToRenderFirstPersonMesh();
    static void FinishRenderFirstPersonMesh();
    static bool IsInProtectedRenderCode();
    static void SetSafeArea(const Asura_Bounding_Rectangle &);
    static const Asura_Bounding_Rectangle &GetSafeArea();
    // match: 0x0112DA00
    static bool GetWireframe() { return s_bWireframe; }
    static void SetWireframe(const bool);

private:
    static void Platform_Initialise();
    static void Platform_EarlyShutdown();
    static void Platform_LateShutdown();
    static void Platform_Reset();
    static void Platform_BeginFrame();
    static void Platform_EndFrame();
    static void Platform_ClearZBuffer();
    static void Platform_FlushDisplay();
    static void Platform_AllowFullScreenRendering();
    static bool Platform_SetVideoMode(int, int, bool);
    static void Platform_ApplyCameraSettings();
    static void Platform_RenderLine(const Asura_Vector_3 &, const Asura_Vector_3 &, unsigned int);
    static void Platform_Render2DLine(const Asura_Vector_2 &, const Asura_Vector_2 &, unsigned int);
    static void PlatformProject_Initialise();
    static void Platform_PrepareToRenderFirstPersonMesh();
    static void Platform_FinishRenderFirstPersonMesh();
    static void Platform_BeginDebugRender();
    static void Platform_EndDebugRender();
    static void Platform_ApplyToneMapping();
    static void Platform_BeginMRT();
    static void Platform_EndMRT();
    static void Platform_EndOpaqueMRTRender();
    static void Platform_BeginSkyboxRendering();
    static void Platform_EndSkyboxRendering();
    static void CheckInFrame();
    static bool s_bEnableHiResScreenshotMode;
    static bool s_bDisableMipMaps;
    static bool s_bEnableBatchedLineRendering;
    static bool s_bPatchesOn;
    static int s_iPatchesSubdivLevel;
    static bool s_bStaticSubdivision;
    static ASURA_RENDERSTYLE_ID s_eRenderStyle;
    static bool s_bCutsceneHasCameraControl;
    static bool s_bRenderMirrored;
    static bool s_bRenderForWidescreen;
    static bool s_bCurrentlyRendering;
    static bool s_bWireframe;
    static int s_aiNumberOfTrianglesRendered[11];
    static int s_iNumTriPassesRendered;
    static int s_iNumberOfPatchesRendered;
    static unsigned int s_uNumSkinHierarchiesOutOfView;
    static unsigned int s_uNumSmoothSkinsRendered;
    static unsigned int s_uNumHierarchiesRendered;
    static unsigned int s_uNumShapesRendered;
    static Asura_Bounding_Rectangle s_xSafeArea;
    static Asura_Vector_2 s_xSubPixelOffset;
    static bool s_abSystemEnabled[25];
    static const wchar_t *s_aszSystemEnableDVSName[25];
    static void SetInProtectedRenderCode(bool);
    static bool s_bInProtectedRenderCode;
    static bool m_bIsCurrentlyHDR;
};
