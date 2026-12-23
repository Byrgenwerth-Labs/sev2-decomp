#pragma once

#include "Collections/Deprecated/Asura_HashTree.h"

class Asura_AMatrix3x3;
class Asura_AVector3;
class Asura_Bounding_Box;
class Asura_Frustum;
class Asura_Matrix_3x3;
class Asura_OBB;
class Asura_Quat;
template <typename T> class Asura_TemplateHashTree;
class Asura_Vector_2;
class Asura_Vector_3;

// pdbx: 0x11803, 1 bytes
class Asura_Primitive_Render {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static unsigned int RegisterCategory(const char *szCategoryName, bool bEnabled);
    static void EnableCategory(unsigned int uHashId, bool bFlag);
    static bool IsCategoryActive(unsigned int uHashId);
    static void Render();
    static void Update();
    static void SetActive(const bool bActive);
    static bool IsActive();
    // match: 0x0115DC10
    static bool GetUseVectorFont() { return s_bUseVectorFont; }
    // match: 0x0115DC50
    static float GetVectorFontWidth() { return s_fVectorFontWidth; }
    // match: 0x0115DC90
    static float GetVectorFontWHRatio() { return s_fVectorFontWHRatio; }
    static float GetDebugFontWidth();
    static float GetDebugFontHeight();
    static void SetRenderParams(float fTime, unsigned int uCategory, bool bUseZbuffer);
    static unsigned int GetCurrentCategoryHash();
    // match: 0x00E87A50
    static void UseDefaultRenderParams() { SetRenderParams(0.0f, 0, true); }
    static void DrawSphereWorld(const Asura_Vector_3 &xCentre, const float fRadius, const unsigned int uARGB, const unsigned int uNumSegments, const unsigned int uNumSlices);
    static void DrawCapsuleWorld(const Asura_Vector_3 &, const Asura_Vector_3 &, const float, const unsigned int);
    static void DrawCapsuleWorld(const Asura_AVector3 &, const Asura_Quat &, const Asura_AVector3 &, const unsigned int);
    static void DrawCapsuleWorld(const Asura_AVector3 &xPosition, const Asura_AMatrix3x3 &xOrientation, const Asura_AVector3 &xExtents, const unsigned int uARGB);
    static void DrawCircleScreen(const Asura_Vector_2 &, const float, const unsigned int, const bool, const unsigned int);
    static void DrawLineWorld(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xEnd, const unsigned int uARGB);
    static void DrawLineWorld(const Asura_AVector3 &xStart, const Asura_AVector3 &xEnd, const unsigned int uARGB);
    static void DrawLineScreen(const Asura_Vector_2 &xStart, const Asura_Vector_2 &xEnd, const unsigned int uARGB);
    static void DrawLineScreenRelative(const Asura_Vector_2 &xStart, const Asura_Vector_2 &xEnd, const unsigned int uARGB);
    static void DrawArrowWorld(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xEnd, const unsigned int uARGB, const float fHeadProportion, const float fCrossSize);
    static void DrawArrowScreen(const Asura_Vector_2 &, const Asura_Vector_2 &, const unsigned int, const float, const float);
    static void DrawCrossWorld(const Asura_Vector_3 &xPosition, const unsigned int uARGB, const float fSize);
    static void DrawCrossScreen(const Asura_Vector_2 &, const float, const unsigned int);
    static void DrawOBBWorld(const Asura_OBB &xOBB, const unsigned int uARGB);
    static void DrawTextWorld(const Asura_Vector_3 &xPos, const unsigned int uARGB, const char *const szFmtText, ...);
    static void DrawTextWorld(const Asura_Vector_3 &xPos, const unsigned int uARGB, const float fScale, const unsigned int uFormat, const char *const szFmtText, ...);
    static void DrawTextWorld(const Asura_Vector_3 &xPos, const unsigned int uARGB, const int iFontHandle, const float fScale, const unsigned int uFormat, const char *const szFmtText, ...);
    static void DrawAxisWorld(const Asura_Vector_3 &, const Asura_Quat &, const float, const float);
    static void DrawAxisWorld(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const float fSize, const float fAlpha);
    static void DrawBoundingBoxWorld(const Asura_Bounding_Box &xBB, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const unsigned int uARGB);
    static void DrawBoundingBoxWorld(const Asura_OBB &, const Asura_Vector_3 &, const Asura_Quat &, const unsigned int);
    static void DrawBoundingBoxWorld(const Asura_Bounding_Box &xBB, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const unsigned int uARGB);
    static void DrawBoundingBoxWorld(const Asura_OBB &, const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const unsigned int);
    static void DrawEllipsoidWorld(const Asura_Vector_3 &, const Asura_Quat &, const Asura_Vector_3 &, const unsigned int, const unsigned int, const unsigned int);
    static void DrawEllipsoidWorld(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const Asura_Vector_3 &, const unsigned int, const unsigned int, const unsigned int);
    static void DrawFrustumWorld(const Asura_Frustum &, const Asura_Vector_3 &, const Asura_Quat &, const unsigned int);
    static void DrawFrustumWorld(const Asura_Frustum &, const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const unsigned int);
    static void DrawCylinderWorld(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, float fHeight, float fRadius, unsigned int uNumSegments, const unsigned int uARGB);
    static void DrawCylinderWorld(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, float, float, unsigned int, const unsigned int);
    static void DrawRectangleScreen(const Asura_Vector_2 &xStart, const Asura_Vector_2 &xEnd, const unsigned int uARGB);
    static void DrawQuadScreen(const Asura_Vector_2 &, const Asura_Vector_2 &, const Asura_Vector_2 &, const Asura_Vector_2 &, const unsigned int, const bool);
    static void DrawTextScreen(const Asura_Vector_2 &xPos, const unsigned int uARGB, const char *const szFmtText, ...);
    static void DrawTextScreenAbs(const Asura_Vector_2 &xPosition, const unsigned int uARGB, const char *const szFmtText, ...);
    static void DrawConsoleText(const char *const szFmtText, ...);
    static void DrawConsoleText(const unsigned int uARGB, const char *const szFmtText, ...);
    static void Printf(const char *const szFmtText, ...);
    static int GetFontHandle();
private:
    static bool s_bActive;
    static bool s_bUseVectorFont;
    static float s_fVectorFontWidth;
    static float s_fVectorFontWHRatio;
    static Asura_TemplateHashTree<bool> s_xCategoryTree;
    static unsigned int s_uCurrentCategoryHash;
    static float s_fTime;
    static bool s_bUseZBuffer;
    static int s_iFontHandle;
    static void Internal_AddSphere(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xCentre, const float fRadius, const unsigned int uARGB, const unsigned int uNumSegments, const unsigned int uNumSlices);
    static void Internal_AddLine(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xStart, const Asura_Vector_3 &xEnd, const unsigned int uARGB);
    static void Internal_AddArrow(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xStart, const Asura_Vector_3 &xEnd, const unsigned int uARGB, const float fHeadProportion, const float fCrossSize);
    static void Internal_AddCross(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xPosition, const unsigned int uARGB, const float fSize);
    static void Internal_AddOBB(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_OBB &xOBB, const unsigned int uARGB);
    static void Internal_AddAxis(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const float fSize, const float fAlpha);
    static void Internal_AddBoundingBox(const bool bWorldSpace, const bool bIgnoreZBuffer, Asura_Vector_3 xMin, Asura_Vector_3 xMax, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const unsigned int uARGB);
    static void Internal_AddEllipsoid(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xCentre, const Asura_Quat &xOrientation, const Asura_Vector_3 &xRadii, const unsigned int uARGB, const unsigned int uNumSegments, const unsigned int uNumSlices);
    static void Internal_AddFrustum(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Frustum &xFrustum, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const unsigned int uARGB);
    static void Internal_AddCylinder(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, float fHeight, float fRadius, unsigned int uNumSegments, const unsigned int uARGB);
    static void Internal_AddCapsule(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const Asura_Vector_3 &xExtents, const unsigned int uARGB);
    static void Internal_AddRectangle(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_2 &xStart, const Asura_Vector_2 &xEnd, const unsigned int uARGB);
    static void Internal_AddQuad(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_2 &xTopLeft, const Asura_Vector_2 &xTopRight, const Asura_Vector_2 &xBottomRight, const Asura_Vector_2 &xBottomLeft, const unsigned int uARGB);
    static void Internal_AddConsoleString(const char *const szText, const unsigned int uARGB);
    static void Internal_AddDebugString(const bool bWorldSpace, const bool bIgnoreZBuffer, const char *const szText, const Asura_Vector_3 &xPos, const unsigned int uARGB);
    static void Internal_AddFontString(const bool bWorldSpace, const bool bIgnoreZBuffer, const char *const szText, const Asura_Vector_3 &xPos, const unsigned int uARGB, const int iFontHandle, const float fScale, const unsigned int uFormat);
};

// guess: Asura_AnimationMessage_SyncTimerTo: read by 2 modules; narrowest common header (48 readers)
// pdbx: 0x22B36, 8 bytes
struct Asura_AnimationMessage_SyncTimerTo {
    /* 0x0000 */ unsigned int m_uToAnimationHash;
    /* 0x0004 */ float m_fTimeStep;
};




































































// match: 0x00B72950
inline void Asura_Primitive_Render::SetRenderParams(float fTime, unsigned int uCategory, bool bUseZbuffer) {
    s_fTime = fTime; s_uCurrentCategoryHash = uCategory; s_bUseZBuffer = bUseZbuffer;
}





// match: 0x01167050
inline void Asura_Primitive_Render::SetActive(const bool bActive) { s_bActive = bActive; }

// match: 0x00B7C1F0
inline bool Asura_Primitive_Render::IsActive() { return s_bActive; }



// match: 0x00B729B0
inline void Asura_Primitive_Render::DrawSphereWorld(const Asura_Vector_3 &xCentre, const float fRadius, const unsigned int uARGB, const unsigned int uNumSegments, const unsigned int uNumSlices)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash, true);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled))
    {
        return;
    }

    const bool bWorldSpace = true;
    const bool bIgnoreZBuffer = !s_bUseZBuffer;
    Internal_AddSphere(bWorldSpace, bIgnoreZBuffer, xCentre, fRadius, uARGB, uNumSegments, uNumSlices);
}














































































































// match: 0x0113D0A0
inline void Asura_Primitive_Render::DrawLineWorld(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xEnd, const unsigned int uARGB)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash, true);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled))
    {
        return;
    }
    const bool bWorldSpace = true;
    const bool bIgnoreZBuffer = !s_bUseZBuffer;
    Internal_AddLine(bWorldSpace, bIgnoreZBuffer, xStart, xEnd, uARGB);
}
// match: 0x010D22B0
inline void Asura_Primitive_Render::DrawLineWorld(const Asura_AVector3 &xStart, const Asura_AVector3 &xEnd, const unsigned int uARGB)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash, true);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled))
    {
        return;
    }
    Asura_Vector_3 xStart3(xStart);
    Asura_Vector_3 xEnd3(xEnd);
    const bool bWorldSpace = true;
    const bool bIgnoreZBuffer = !s_bUseZBuffer;
    Internal_AddLine(bWorldSpace, bIgnoreZBuffer, xStart3, xEnd3, uARGB);
}
// match: 0x00BB8E90
inline void Asura_Primitive_Render::DrawLineScreen(const Asura_Vector_2 &xStart, const Asura_Vector_2 &xEnd, const unsigned int uARGB)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash, true);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled))
    {
        return;
    }
    Asura_Vector_3 xStart3(xStart.x, xStart.y, 0.0f);
    Asura_Vector_3 xEnd3(xEnd.x, xEnd.y, 0.0f);
    const bool bWorldSpace = false;
    const bool bIgnoreZBuffer = true;
    Internal_AddLine(bWorldSpace, bIgnoreZBuffer, xStart3, xEnd3, uARGB);
}

// match: 0x00CAB260
inline void Asura_Primitive_Render::DrawArrowWorld(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xEnd, const unsigned int uARGB, const float fHeadProportion, const float fCrossSize)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash, true);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled))
    {
        return;
    }
    const bool bWorldSpace = true;
    const bool bIgnoreZBuffer = !s_bUseZBuffer;
    Internal_AddArrow(bWorldSpace, bIgnoreZBuffer, xStart, xEnd, uARGB, fHeadProportion, fCrossSize);
}
















// match: 0x00D7BF10
inline void Asura_Primitive_Render::DrawCrossWorld(const Asura_Vector_3 &xPosition, const unsigned int uARGB, const float fSize)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash, true);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled))
    {
        return;
    }
    const bool bWorldSpace = true;
    const bool bIgnoreZBuffer = !s_bUseZBuffer;
    Internal_AddCross(bWorldSpace, bIgnoreZBuffer, xPosition, uARGB, fSize);
}

// match: 0x010F73B0
inline void Asura_Primitive_Render::DrawOBBWorld(const Asura_OBB &xOBB, const unsigned int uARGB)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled))
    {
        return;
    }
    const bool bWorldSpace = true;
    const bool bIgnoreZBuffer = !s_bUseZBuffer;
    Internal_AddOBB(bWorldSpace, bIgnoreZBuffer, xOBB, uARGB);
}














// match: 0x00B72B60
inline void Asura_Primitive_Render::DrawBoundingBoxWorld(const Asura_Bounding_Box &xBB, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const unsigned int uARGB)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash, true);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled))
    {
        return;
    }
    const bool bWorldSpace = true;
    const bool bIgnoreZBuffer = !s_bUseZBuffer;
    Internal_AddBoundingBox(bWorldSpace, bIgnoreZBuffer, xBB.GetMin(), xBB.GetMax(), xPosition, xOrientation, uARGB);
}



















































// match: 0x013AC6B0
inline void Asura_Primitive_Render::DrawCylinderWorld(const Asura_Vector_3 &xPosition,
    const Asura_Quat &xOrientation, float fHeight, float fRadius,
    unsigned int uNumSegments, const unsigned int uARGB)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled))
    {
        return;
    }
    const bool bWorldSpace = true;
    const bool bIgnoreZBuffer = !s_bUseZBuffer;
    Internal_AddCylinder(bWorldSpace, bIgnoreZBuffer, xPosition, xOrientation, fHeight, fRadius, uNumSegments, uARGB);
}
















// match: 0x00B7C230
inline void Asura_Primitive_Render::DrawAxisWorld(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const float fSize, const float fAlpha)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash, true);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled))
    {
        return;
    }
    const bool bWorldSpace = true;
    const bool bIgnoreZBuffer = !s_bUseZBuffer;
    Asura_Quat xQuat;
    xQuat.FromMatrix(xOrientation);
    Internal_AddAxis(bWorldSpace, bIgnoreZBuffer, xPosition, xQuat, fSize, fAlpha);
}
// match: 0x010D23E0
inline void Asura_Primitive_Render::DrawBoundingBoxWorld(const Asura_Bounding_Box &xBB, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const unsigned int uARGB)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash, true);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled))
    {
        return;
    }
    const bool bWorldSpace = true;
    const bool bIgnoreZBuffer = !s_bUseZBuffer;
    Asura_Quat xQuat;
    xQuat.FromMatrix(xOrientation);
    Internal_AddBoundingBox(bWorldSpace, bIgnoreZBuffer, xBB.GetMin(), xBB.GetMax(), xPosition, xQuat, uARGB);
}














































// match: 0x01110750
inline void Asura_Primitive_Render::DrawCapsuleWorld(const Asura_AVector3 &xPosition, const Asura_AMatrix3x3 &xOrientation, const Asura_AVector3 &xExtents, const unsigned int uARGB)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash, true);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled)) {

        return;
    }
    Asura_Vector_3 xPos3(xPosition);
    Asura_Vector_3 xExtents3(xExtents);
    const bool bWorldSpace = true;
    const bool bIgnoreZBuffer = !s_bUseZBuffer;
    Asura_Quat xQuat;
    xQuat.FromMatrix(xOrientation);
    Internal_AddCapsule(bWorldSpace, bIgnoreZBuffer, xPos3, xQuat, xExtents3, uARGB);
}
// match: 0x011730E0
inline void Asura_Primitive_Render::DrawRectangleScreen(const Asura_Vector_2 &xStart, const Asura_Vector_2 &xEnd, const unsigned int uARGB)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled))
    {
        return;
    }

    const bool bWorldSpace = false;
    const bool bIgnoreZBuffer = true;

    Internal_AddRectangle(bWorldSpace, bIgnoreZBuffer, xStart, xEnd, uARGB);
}








































