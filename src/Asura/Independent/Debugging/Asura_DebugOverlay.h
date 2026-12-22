#pragma once

#include "Core/Asura_StringBuffer.h"
#include "Debugging/Asura_DebugOverlay_Modes.h"
class Asura_AVector3;
class Asura_Bounding_Box;
class Asura_Frustum;
class Asura_Matrix_3x3;
class Asura_OBB;
class Asura_Quat;
class Asura_Vector_2;
class Asura_Vector_3;

// pdbx: 0x83BF, 1 bytes
class Asura_DebugOverlay {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static bool RegisterMode(const char *const szName, const int iMode, void (__cdecl *pCallbackFn)(void *const), void *const pxUserData);
    static bool SelectMode(const int iMode);
    static void CycleDebugMode(const int iIncrement);
    static void Render();
    static void Update();
    static bool ModeIsRegistered(const int iMode);
    static void DrawSphereWorld(const int, const Asura_Vector_3 &, const float, const unsigned int, const unsigned int, const unsigned int);
    static void DrawLineWorld(const int, const Asura_Vector_3 &, const Asura_Vector_3 &, const unsigned int);
    static void DrawLineWorld(const int, const Asura_AVector3 &, const Asura_AVector3 &, const unsigned int);
    static void DrawArrowWorld(const int, const Asura_Vector_3 &, const Asura_Vector_3 &, const unsigned int, const float, const float);
    static void DrawCrossWorld(const int, const Asura_Vector_3 &, const unsigned int, const float);
    static void DrawOBBWorld(const int, const Asura_OBB &, const unsigned int);
    static void DrawTextWorld(const int iMode, const Asura_Vector_3 &xPos, const unsigned int uARGB, const char *const szFmtText, ...);
    static void DrawAxisWorld(const int, const Asura_Vector_3 &, const Asura_Quat &, const float, const float);
    static void DrawAxisWorld(const int, const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const float, const float);
    static void DrawBoundingBoxWorld(const int, const Asura_Bounding_Box &, const Asura_Vector_3 &, const Asura_Quat &, const unsigned int);
    static void DrawBoundingBoxWorld(const int, const Asura_Bounding_Box &, const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const unsigned int);
    static void DrawFrustumWorld(const int, const Asura_Frustum &, const Asura_Vector_3 &, const Asura_Quat &, const unsigned int);
    static void DrawFrustumWorld(const int, const Asura_Frustum &, const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const unsigned int);
    static void DrawTextScreen(const int iMode, const Asura_Vector_2 &xPos, const unsigned int uARGB, const char *const szFmtText, ...);
    static void DrawConsoleText(const int iMode, const char *const szFmtText, ...);
    static void DrawConsoleText(const int iMode, const unsigned int uARGB, const char *const szFmtText, ...);
    static void Printf(const int iMode, const char *const szFmtText, ...);


































    // match: 0x00D57E00
    static bool GetUseVectorFont() { return s_bUseVectorFont; }
    // match: 0x00D57E40
    static float GetVectorFontWidth() { return s_fVectorFontWidth; }
    // match: 0x00D57E80
    static float GetVectorFontWHRatio() { return s_fVectorFontWHRatio; }
    static void SetActive(const bool bActive);
    static bool IsActive();
    static int GetCurrentMode();
private:
    static int s_iCurrentMode;
    static bool s_bActive;
    static bool s_bUseVectorFont;
    static float s_fVectorFontWidth;
    static float s_fVectorFontWHRatio;
    static void AddSphere(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xCentre, const float fRadius, const unsigned int uARGB, const unsigned int uNumSegments, const unsigned int uNumSlices);
    static void AddLine(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xStart, const Asura_Vector_3 &xEnd, const unsigned int uARGB);
    static void AddArrow(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xStart, const Asura_Vector_3 &xEnd, const unsigned int uARGB, const float fHeadProportion, const float fCrossSize);
    static void AddCross(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xPosition, const unsigned int uARGB, const float fSize);
    static void AddOBB(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_OBB &xOBB, const unsigned int uARGB);
    static void AddAxis(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const float fSize, const float fAlpha);
    static void AddBoundingBox(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Bounding_Box &xBB, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const unsigned int uARGB);
    static void AddFrustum(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Frustum &xFrustum, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const unsigned int uARGB);
    static void AddConsoleString(const char *const szText, const unsigned int uARGB);
    static void AddDebugString(const bool bWorldSpace, const bool bIgnoreZBuffer, const char *const szText, const Asura_Vector_3 &xPos, const unsigned int uARGB);
};

// guess: Asura_DebugOverlayData::Asura_DebugOverlayMode: out-of-line functions in Asura_DebugOverlay.cpp (1)
namespace Asura_DebugOverlayData {
// pdbx: 0x202E4, 76 bytes
struct Asura_DebugOverlayMode {
    void Initialise();
    /* 0x0000 */ Asura_StringBuffer<64> m_xName;
    /* 0x0040 */ void (__cdecl *m_pDoDebugFunc)(void *const);
    /* 0x0044 */ int m_iMode;
    /* 0x0048 */ void *m_pxUserData;
};
}



































// match: 0x00D5D9E0
inline void Asura_DebugOverlay::SetActive(const bool bActive) { s_bActive = bActive; }

// match: 0x00D5DA20
inline bool Asura_DebugOverlay::IsActive() { return s_bActive; }
// match: 0x00D57A70
inline int Asura_DebugOverlay::GetCurrentMode() { return s_iCurrentMode; }
