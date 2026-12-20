#include "Camera/Asura_Camera.h"
#include "Interface/Asura_CommandConsole.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Viewport.h"
#include "Rendering/Asura_Primitive_Render.h"











// data: 0x01A44290
static bool g_bShowCameraPosAndOri;

// data: 0x01A44298
static float dbg_fDefaultFOV = 0.375f * Pi;








// match: 0x00C0E2E0
Asura_CameraData::Asura_CameraData()
{
    m_uEntityToIgnore = 0u;
    m_bIsActive = true;



    m_xPosition.Zero();
    m_xOrientation.Identity();
    m_xOriEuler.Zero();
    m_xOriQuat.Identity();

    Platform_InitialiseNearFarClip();












    m_xHDRSettings.SetToDefaults();

}
// match: 0x00C0E670
void Asura_CameraData::SetPosition(const Asura_Vector_3 &xNewPos)
{
    m_xPosition = xNewPos;










    m_xFrustum.PositionChanged(xNewPos);

}
// match: 0x00C0E770
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_CameraData::UpdateFrustumPlanes() {






    Asura_Vector_3 xCameraUp(m_xOrientation.e12, m_xOrientation.e22, m_xOrientation.e32);
    Asura_Vector_3 xCameraRight(m_xOrientation.e11, m_xOrientation.e21, m_xOrientation.e31);
    Asura_Vector_3 xCameraForward(m_xOrientation.e13, m_xOrientation.e23, m_xOrientation.e33);
    Asura_Quat xRotation;
    Asura_Vector_3 xPlane;




























    m_xFrustum.SetPlaneNormal(Asura_Frustum_Planes::PLANE_NEAR, -xCameraForward);



    xRotation.FromRotation(-m_xHalfFieldOfViewX, xCameraUp);
    xPlane = xRotation.RotateVector(xCameraForward);
    m_xFrustum.SetPlaneNormal(Asura_Frustum_Planes::PLANE_LEFT, xPlane ^ xCameraUp);




    xRotation.FromRotation(m_xHalfFieldOfViewX, xCameraUp);
    xPlane = xRotation.RotateVector(xCameraForward);
    m_xFrustum.SetPlaneNormal(Asura_Frustum_Planes::PLANE_RIGHT, xPlane ^ -xCameraUp);




    xRotation.FromRotation(-m_xHalfFieldOfViewY, xCameraRight);
    xPlane = xRotation.RotateVector(xCameraForward);
    m_xFrustum.SetPlaneNormal(Asura_Frustum_Planes::PLANE_BOTTOM, xPlane ^ xCameraRight);




    xRotation.FromRotation(m_xHalfFieldOfViewY, xCameraRight);
    xPlane = xRotation.RotateVector(xCameraForward);
    m_xFrustum.SetPlaneNormal(Asura_Frustum_Planes::PLANE_TOP, xPlane ^ -xCameraRight);


    m_xFrustum.PositionChanged(m_xPosition);



    for (unsigned int u = 0; u < Asura_Frustum_Planes::NUM_PLANES; ++u)
    {
        m_xFrustum.DoAbsPlaneNormal(static_cast<Asura_Frustum_Planes::Plane>(u));
    }
}
// match: 0x00C0ED00
void Asura_CameraData::SetOrientation(const Asura_Matrix_3x3 &xNewOrientation)
{
    m_xOrientation = xNewOrientation;
    m_xOriEuler.FromMatrix(xNewOrientation);
    m_xOriQuat.FromMatrix(xNewOrientation);

    UpdateFrustumPlanes();
}
// match: 0x00C0ED90
void Asura_CameraData::SetOrientation(const Asura_Euler_3 &xNewOri)
{
    xNewOri.ToMatrix(m_xOrientation);
    m_xOriEuler = xNewOri;
    m_xOriQuat.FromMatrix(m_xOrientation);

    UpdateFrustumPlanes();
}
// match: 0x00C0EE30
void Asura_CameraData::SetOrientation(const Asura_Quat &xNewOri)
{
    xNewOri.ToMatrix(m_xOrientation);
    m_xOriEuler.FromMatrix(m_xOrientation);
    m_xOriQuat = xNewOri;

    UpdateFrustumPlanes();
}
// match: 0x00C0F1D0
void Asura_CameraData::SetHorizontalFieldOfView(float fHorizontalFOV, float fNormalisedXOverYAspectRatio)
{
    const float fXOverYAspectRatio = fNormalisedXOverYAspectRatio * Asura_Camera::s_fPhysicalScreenXOverYAspectRatio;


    m_fXOverYAspectRatio = fXOverYAspectRatio;
    m_fYOverXAspectRatio = 1.0f / fXOverYAspectRatio;


    m_xHalfFieldOfViewX = fHorizontalFOV * 0.5f;
    m_fTanHalfFovX = Asura_Maths::Tangent(m_xHalfFieldOfViewX);
    m_fOneOverTanHalfFovX = 1.0f / m_fTanHalfFovX;
    m_fOneOverCosHalfFovX = 1.0f / Asura_Maths::Cosine(m_xHalfFieldOfViewX);


    m_xHalfFieldOfViewY = Asura_Maths::ArcTangent(m_fTanHalfFovX, m_fXOverYAspectRatio);
    m_fTanHalfFovY = Asura_Maths::Tangent(m_xHalfFieldOfViewY);
    m_fOneOverTanHalfFovY = 1.0f / m_fTanHalfFovY;
    m_fOneOverCosHalfFovY = 1.0f / Asura_Maths::Cosine(m_xHalfFieldOfViewY);


    m_fLODMetric = Asura_Camera::s_fOneOverTanHalfStandardFOV / m_fOneOverTanHalfFovX;


    UpdateFrustumPlanes();
}
// match: 0x00C0F790
void Asura_CameraData::SetVerticalFieldOfView(float fVerticalFOV, float fNormalisedXOverYAspectRatio)
{
    const float fXOverYAspectRatio = fNormalisedXOverYAspectRatio * Asura_Camera::s_fPhysicalScreenXOverYAspectRatio;


    m_fXOverYAspectRatio = fXOverYAspectRatio;
    m_fYOverXAspectRatio = 1.0f / fXOverYAspectRatio;


    m_xHalfFieldOfViewY = fVerticalFOV * 0.5f;
    m_fTanHalfFovY = Asura_Maths::Tangent(m_xHalfFieldOfViewY);
    m_fOneOverTanHalfFovY = 1.0f / m_fTanHalfFovY;
    m_fOneOverCosHalfFovY = 1.0f / Asura_Maths::Cosine(m_xHalfFieldOfViewY);


    m_xHalfFieldOfViewX = Asura_Maths::ArcTangent(m_fTanHalfFovY, m_fYOverXAspectRatio);
    m_fTanHalfFovX = Asura_Maths::Tangent(m_xHalfFieldOfViewX);
    m_fOneOverTanHalfFovX = 1.0f / m_fTanHalfFovX;
    m_fOneOverCosHalfFovX = 1.0f / Asura_Maths::Cosine(m_xHalfFieldOfViewX);


    m_fLODMetric = Asura_Camera::s_fOneOverTanHalfStandardFOV / m_fOneOverTanHalfFovX;


    UpdateFrustumPlanes();
}

// match: 0x00C0FDF0
bool Asura_CameraData::HasHDRSettingsChanged(const Asura_CameraData::HDRSettings &xHDRSettings) const
{

    return true;
}

// match: 0x00C10F10
bool Asura_CameraData::HasHorizontalFieldOfViewChanged(float fHorizontalFOV, float fNormalisedXOverYAspectRatio) const
{

    return true;
}
// match: 0x00C10FE0
bool Asura_CameraData::HasVerticalFieldOfViewChanged(float fVerticalFOV, float fNormalisedXOverYAspectRatio) const
{

    return true;
}
// match: 0x00C0FE30
bool Asura_CameraData::HasViewingAreaChanged(const Asura_ViewingArea &xArea) const
{
    return m_xViewingArea.m_fHeight != xArea.m_fHeight ||
           m_xViewingArea.m_fWidth != xArea.m_fWidth ||
           m_xViewingArea.m_fXOffset != xArea.m_fXOffset ||
           m_xViewingArea.m_fYOffset != xArea.m_fYOffset;
}
// match: 0x00C0FA00
bool Asura_CameraData::HasChanged(const Asura_CameraData &xOther) const
{

    // The FOV check passes this camera's LOD metric.
    if (HasPositionChanged(xOther.m_xPosition, false) ||
        HasOrientationChanged(xOther.m_xOriQuat) ||
        HasFarClipChanged(xOther.m_fFarClip) ||
        HasNearClipChanged(xOther.m_fNearClip) ||
        HasHDRSettingsChanged(xOther.m_xHDRSettings) ||
        HasFieldOfViewChanged(m_fLODMetric) ||
        HasViewingAreaChanged(xOther.m_xViewingArea)) {
        return true;
    }
    else {
        return false;
    }


}
// match: 0x00C0FF00
bool Asura_CameraData::ProjectWorldCoordsToScreenSpace(Asura_Vector_3 &xPosition, const bool bInPixels) const
{








    xPosition = m_xOrientation.ApplyTranspose(xPosition - m_xPosition);

    if (xPosition.z != 0.0f) {

        float fOneOverZ = 0.5f / xPosition.z;

        if (Asura_Render::ShouldRenderMirrored()) {

            xPosition.x = -xPosition.x;
        }

        xPosition.x = xPosition.x * m_fOneOverTanHalfFovX * fOneOverZ + 0.5f;
        xPosition.y = xPosition.y * m_fOneOverTanHalfFovX * m_fXOverYAspectRatio * fOneOverZ + 0.5f;
    }
    else {

        xPosition.x = 0.5f;
        xPosition.y = 0.5f;
    }


    const bool bOnScreen = xPosition.x >= 0.0f && xPosition.x <= 1.0f &&
                           xPosition.y >= 0.0f && xPosition.y <= 1.0f;

    if (bInPixels) {

        const Asura_Vector_2 &xSubPixelOffset = Asura_Render::GetSubPixelOffset();

        xPosition.x = xPosition.x * m_xViewingArea.m_fWidth + m_xViewingArea.m_fXOffset;
        xPosition.x = static_cast<float>(Asura_Viewport::GetWidth()) * xPosition.x;
        xPosition.x += xSubPixelOffset.x;

        xPosition.y = xPosition.y * m_xViewingArea.m_fHeight + m_xViewingArea.m_fYOffset;
        xPosition.y = static_cast<float>(Asura_Viewport::GetHeight()) * xPosition.y;
        xPosition.y += xSubPixelOffset.y;
    }

    return bOnScreen;


}


























// data: 0x01A2C5A0
Asura_CameraData *Asura_Camera::s_pxCurrentCamera = s_axCameraStorage;
// data: 0x01A2C5A4
int Asura_Camera::s_iNumberOfCameras = 1;
// data: 0x01A2C5A8
unsigned int Asura_Camera::s_uCameraIndex = 0xffff;
// data: 0x01A2C5AC
float Asura_Camera::s_fPhysicalScreenXOverYAspectRatio = 4.0f / 3.0f;
// data: 0x01A2C5B0
bool Asura_Camera::s_bCameraHasChanged = true;
// data: 0x01A2C5B4
float Asura_Camera::s_fOneOverTanHalfStandardFOV = 1.3032254f;
// data: 0x01A44291
unsigned char Asura_Camera::s_ucCameraIndexBitFlag;








// data: 0x01A442A0
Asura_CameraData Asura_Camera::s_axCameraStorage[ASURA_MAX_NO_OF_CAMERAS];









// match: 0x00C10290
void Asura_CameraData::HDRSettings::SetToDefaults()
{


    m_xRegion.Set(-0.9f, -0.9f, 0.9f, 0.9f);




    m_fKeyValue = 0.18f;
    m_fAdaptationRate = 0.5f;
    m_fMinLuminance = 0.2f;
    m_fMaxLuminance = 10.0f;
    m_fWhitePoint = 3.0f;
    m_fBlackPoint = 0.0f;

    m_fFixedLuminance = 0.18f;
    m_bDynamicExposure = true;


    m_bBloomEnabled = true;
    m_fBloomCutoff = 2.5f;
    m_fBloomStrength = 0.1f;
    m_fBloomRadius = 0.6f;
    m_iBloomBlurPasses = 6;
    m_fBloomBlurAlphaBlend = 0.85f;
}




// match: 0x00C10490
void Asura_Camera::AddConsoleVars()
{

    Asura_CommandConsole::AddVar(L"Camera.ShowPosAndOri", &g_bShowCameraPosAndOri);

}



// match: 0x00C104F0
void Asura_Camera::DebugRender()
{
    if (g_bShowCameraPosAndOri) {

        Asura_Primitive_Render::SetRenderParams(0.0f, 0, true);

        Asura_Vector_2 xPos(0.05f, 0.05f);
        const unsigned int uARGB = 0xffffff80;
        const Asura_Vector_3 *pxPos = GetPosition();
        const Asura_Euler_3 *pxOriEuler = GetOriEuler();

        Asura_Primitive_Render::DrawTextScreen(xPos, uARGB,
            "Cam pos=(%.1f, %.1f, %.1f) ori=(%.1f, %.1f, %.1f)",
            pxPos->x, pxPos->y, pxPos->z,
            Asura_Maths::RadToDeg(pxOriEuler->x), Asura_Maths::RadToDeg(pxOriEuler->y),
            Asura_Maths::RadToDeg(pxOriEuler->z));
    }
}


// match: 0x00C106F0
void Asura_Camera::SetPhysicalScreenAspectRatio(float fXOverYAspectRatio)
{
    s_fPhysicalScreenXOverYAspectRatio = fXOverYAspectRatio;
}
// match: 0x00C10730
void Asura_Camera::SetPosition(const Asura_Vector_3 &xNewPosition, bool bAllowAnyChange)
{
    if (s_pxCurrentCamera->HasPositionChanged(xNewPosition, bAllowAnyChange)) {

        s_bCameraHasChanged = true;
        s_pxCurrentCamera->SetPosition(xNewPosition);
    }
}
// match: 0x00C107B0
void Asura_Camera::SetOrientation(const Asura_Matrix_3x3 &xNewOrientation, bool bAllowAnyChange)
{
    if (s_pxCurrentCamera->HasOrientationChanged(xNewOrientation, bAllowAnyChange)) {

        s_bCameraHasChanged = true;
        s_pxCurrentCamera->SetOrientation(xNewOrientation);
    }
}
// match: 0x00C10B50
void Asura_Camera::SetOrientation(const Asura_Quat &xNewOri)
{
    if (s_pxCurrentCamera->HasOrientationChanged(xNewOri)) {

        s_bCameraHasChanged = true;
        s_pxCurrentCamera->SetOrientation(xNewOri);
    }
}
// match: 0x00C10BD0
void Asura_Camera::SetOrientation(const Asura_Euler_3 &xNewOri)
{
    if (s_pxCurrentCamera->HasOrientationChanged(xNewOri)) {

        s_bCameraHasChanged = true;
        s_pxCurrentCamera->SetOrientation(xNewOri);
    }
}
// match: 0x00C10D00
void Asura_Camera::SetFarClip(const float fDistance)
{
    if (s_pxCurrentCamera->HasFarClipChanged(fDistance)) {

        s_bCameraHasChanged = true;
        s_pxCurrentCamera->m_fFarClip = fDistance;
    }
}
// match: 0x00C10D80
void Asura_Camera::SetNearClip(const float fDistance)
{
    if (s_pxCurrentCamera->HasNearClipChanged(fDistance)) {

        s_bCameraHasChanged = true;
        s_pxCurrentCamera->m_fNearClip = fDistance;
    }
}
// match: 0x00C10E00
void Asura_Camera::SetHorizontalFieldOfView(float fHorizontalFOV, float fNormalisedXOverYAspectRatio)
{
    ASURA_ASSERT(fHorizontalFOV > 0.f && fNormalisedXOverYAspectRatio > 0.f, "Bad values for field of view");

    if (s_pxCurrentCamera->HasHorizontalFieldOfViewChanged(fHorizontalFOV, fNormalisedXOverYAspectRatio)) {

        s_bCameraHasChanged = true;
        s_pxCurrentCamera->SetHorizontalFieldOfView(fHorizontalFOV, fNormalisedXOverYAspectRatio);
    }
}
// match: 0x00C10F50
void Asura_Camera::SetVerticalFieldOfView(float fVerticalFOV, float fNormalisedXOverYAspectRatio)
{
    if (s_pxCurrentCamera->HasVerticalFieldOfViewChanged(fVerticalFOV, fNormalisedXOverYAspectRatio)) {

        s_bCameraHasChanged = true;
        s_pxCurrentCamera->SetVerticalFieldOfView(fVerticalFOV, fNormalisedXOverYAspectRatio);
    }
}
// match: 0x00C11020
void Asura_Camera::SetStandardFOV(float fStdFOV)
{
    s_fOneOverTanHalfStandardFOV = 1.0f / Asura_Maths::Tangent(0.5f * fStdFOV);
}
// match: 0x00C11090
void Asura_Camera::SetViewingArea(const Asura_ViewingArea &xArea)
{
    if (s_pxCurrentCamera->HasViewingAreaChanged(xArea)) {

        s_bCameraHasChanged = true;
        s_pxCurrentCamera->m_xViewingArea = xArea;
    }
}
// match: 0x00C11120
void Asura_Camera::SetViewingArea(float fWidth, float fHeight, float fXOffset, float fYOffset)
{
    Asura_ViewingArea xViewingArea(fXOffset, fYOffset, fWidth, fHeight);

    SetViewingArea(xViewingArea);
}
// match: 0x00C113A0
void Asura_Camera::SetToDefaults()
{
    s_bCameraHasChanged = true;
    s_pxCurrentCamera->m_xViewingArea.m_fWidth = s_pxCurrentCamera->m_xViewingArea.m_fHeight = 1.0f;
    s_pxCurrentCamera->m_xViewingArea.m_fXOffset = s_pxCurrentCamera->m_xViewingArea.m_fYOffset = 0.0f;





    SetVerticalFieldOfView(dbg_fDefaultFOV, 1.0f);




    s_pxCurrentCamera->m_uEntityToIgnore = 0u;


    s_pxCurrentCamera->m_xHDRSettings.SetToDefaults();

}
// match: 0x00C11490
void Asura_Camera::SetEntityToIgnore(unsigned int guid)
{
    ASURA_ASSERT(guid != ASURA_GUID_UNREGISTERED, "By setting the entity to ignore to ASURA_GUID_UNREGISTERED, you will be preventing lots of guid-free things from drawing, e.g. Cutscene actors. Was this your intention?");
    s_pxCurrentCamera->m_uEntityToIgnore = guid;
}
// match: 0x00C11540
void Asura_Camera::SetNumberOfCameras(int number) {
    ASURA_ASSERT(number>0 && number<=ASURA_MAX_NO_OF_CAMERAS, "camera count out of range");
    s_iNumberOfCameras = number;
}
// match: 0x00C115F0
void Asura_Camera::SetCameraActiveStatus(bool isActive) {
    s_pxCurrentCamera->m_bIsActive = isActive;
}
// match: 0x00C11630
bool Asura_Camera::ProjectWorldCoordsToScreenSpace(Asura_Vector_3 &xPosition, const bool bInPixels)
{
    return s_pxCurrentCamera->ProjectWorldCoordsToScreenSpace(xPosition, bInPixels);
}






























// match: 0x00C11690
float Asura_Camera::FindAdjustedMinDistSqdFromCam(const Asura_Vector_3 &xPos, unsigned int uCamVisFlags)
{
    float fMinSqdDist = LargeFloat;

    unsigned int uCamMask = 1;

    const unsigned int uNumCams = s_iNumberOfCameras;
    for (unsigned int uCam = 0; uCam < uNumCams; ++uCam, uCamMask <<= 1) {

        if (!(uCamVisFlags & uCamMask)) { continue; }

        const Asura_CameraData &xCamData = s_axCameraStorage[uCam];
        ASURA_ASSERT(xCamData.m_bIsActive, "");

        float fDistSqd = (xPos - xCamData.m_xPosition).MagnitudeSquared();


        fDistSqd = xCamData.m_fLODMetric * xCamData.m_fLODMetric * fDistSqd;

        fMinSqdDist = Asura_Maths::Min(fDistSqd, fMinSqdDist);
    }

    return fMinSqdDist;
}
// match: 0x00C11880
void Asura_Camera::GetViewMatrix(Asura_AMatrix4x4 &xViewMatrix)
{




    GetInvViewMatrix(xViewMatrix);
    xViewMatrix.InvertOrthogonal();
}
// match: 0x00C118E0
void Asura_Camera::GetInvViewMatrix(Asura_AMatrix4x4 &xInvViewMatrix)
{





    xInvViewMatrix = Asura_AMatrix4x4(s_pxCurrentCamera->m_xOrientation, s_pxCurrentCamera->m_xPosition);
}
// match: 0x00C11950
void Asura_Camera::GetProjectionMatrix(Asura_AMatrix4x4 &xProjMatrix)
{









    xProjMatrix.SetPerspectiveForLH(GetVerticalFieldOfView(), GetPhysicalScreenAspectRatio(),
                                    GetNearClip(), GetFarClip());

}
// match: 0x00C11A90
void Asura_Camera::GetInvProjectionMatrix(Asura_AMatrix4x4 &xInvProjMatrix)
{



    GetProjectionMatrix(xInvProjMatrix);
    xInvProjMatrix.Invert();
}
