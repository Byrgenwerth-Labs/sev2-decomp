#pragma once

#include "Camera/Asura_Frustum_Planes.h"
#include "Network/Asura_Guid.h"

#define ASURA_MAX_NO_OF_CAMERAS 4

class Asura_ViewingArea {
public:
    float m_fWidth;
    float m_fHeight;
    float m_fXOffset;
    float m_fYOffset;

































    // match: 0x00C0E540
    Asura_ViewingArea()
        : m_fWidth(1.0f), m_fHeight(1.0f), m_fXOffset(0.0f), m_fYOffset(0.0f)
    {}



    // match: 0x00C111E0
    Asura_ViewingArea(float fXOffset, float fYOffset, float fWidth, float fHeight)
        : m_fWidth(fWidth), m_fHeight(fHeight), m_fXOffset(fXOffset), m_fYOffset(fYOffset)
    {}
    float GetAspectRatio() const;
    float GetInvAspectRatio() const;
};

class Asura_CameraData {
public:
    Asura_CameraData();
    void SetPosition(const Asura_Vector_3 &);
    void SetOrientation(const Asura_Quat &);
    void SetOrientation(const Asura_Euler_3 &);
    void SetOrientation(const Asura_Matrix_3x3 &);
    void SetNearClip(const float);
    void SetFarClip(const float);
    void SetHorizontalFieldOfView(float, float);
    void SetVerticalFieldOfView(float, float);
    bool ProjectWorldCoordsToScreenSpace(Asura_Vector_3 &, const bool) const;
    Asura_Vector_3 m_xPosition;
    Asura_Matrix_3x3 m_xOrientation;
    Asura_Euler_3 m_xOriEuler;
    Asura_Quat m_xOriQuat;
    Asura_ViewingArea m_xViewingArea;
    Asura_Frustum_Planes m_xFrustum;
    float m_fFarClip;
    float m_fNearClip;
    float m_fXOverYAspectRatio;
    float m_fYOverXAspectRatio;
    float m_xHalfFieldOfViewX;
    float m_fOneOverCosHalfFovX;
    float m_fTanHalfFovX;
    float m_fOneOverTanHalfFovX;
    float m_xHalfFieldOfViewY;
    float m_fOneOverCosHalfFovY;
    float m_fTanHalfFovY;
    float m_fOneOverTanHalfFovY;
    float m_fLODMetric;
    unsigned int m_uEntityToIgnore;
    bool m_bIsActive;

    class HDRSettings {
    public:
        void SetToDefaults();
        Asura_Bounding_Rectangle m_xRegion;
        float m_fKeyValue;
        float m_fAdaptationRate;
        float m_fMinLuminance;
        float m_fMaxLuminance;
        float m_fWhitePoint;
        float m_fBlackPoint;
        float m_fFixedLuminance;
        bool m_bDynamicExposure;
        bool m_bBloomEnabled;
        float m_fBloomCutoff;
        float m_fBloomStrength;
        float m_fBloomRadius;
        int m_iBloomBlurPasses;
        float m_fBloomBlurAlphaBlend;
    };
    HDRSettings m_xHDRSettings;
    // match: 0x01681430
    void ResetNearFarClip() { Platform_InitialiseNearFarClip(); }
private:
    friend class Asura_Camera;
































































    // match: 0x00C0FB40
    bool HasPositionChanged(const Asura_Vector_3 &xPosition, bool bAllowAnyChange) const { return bAllowAnyChange ? m_xPosition != xPosition : !m_xPosition.ApproximatelyEquals(xPosition, 1.0e-6f); }
    // match: 0x00C10830
    bool HasOrientationChanged(const Asura_Matrix_3x3 &xOrientation, bool bAllowAnyChange) const { return bAllowAnyChange ? m_xOrientation != xOrientation : !m_xOrientation.ApproximatelyEquals(xOrientation, 1.0e-6f); }
    // match: 0x00C10C50
    bool HasOrientationChanged(const Asura_Euler_3 &xOrientation) const { return m_xOriEuler.x != xOrientation.x || m_xOriEuler.y != xOrientation.y || m_xOriEuler.z != xOrientation.z; }
    // match: 0x00C0FBF0
    bool HasOrientationChanged(const Asura_Quat &xOrientation) const { return !m_xOriQuat.ApproximatelyEquals(xOrientation, 1.0e-6f); }
    // match: 0x00C0FC70
    bool HasNearClipChanged(const float fNearClip) const { return m_fNearClip != fNearClip; }
    // match: 0x00C0FCF0
    bool HasFarClipChanged(const float fFarClip) const { return m_fFarClip != fFarClip; }
    bool HasHorizontalFieldOfViewChanged(float, float) const;
    bool HasVerticalFieldOfViewChanged(float, float) const;
    // match: 0x00C0FD70
    bool HasFieldOfViewChanged(const float fLODMetric) const { return fLODMetric != m_fLODMetric; }
    bool HasViewingAreaChanged(const Asura_ViewingArea &) const;
    bool HasHDRSettingsChanged(const HDRSettings &) const;
    bool HasChanged(const Asura_CameraData &) const;
    void UpdateFrustumPlanes();
    void Platform_InitialiseNearFarClip();
};

class Asura_Bounding_Box;
class Asura_AMatrix4x4;

class Asura_Camera {
public:










    // match: 0x00CEB390
    static void SetCameraIndex(unsigned int uCamIdx)
    {
        ASURA_ASSERT(uCamIdx < static_cast<u_int>(s_iNumberOfCameras), "");

        if (uCamIdx == s_uCameraIndex) return;

        s_pxCurrentCamera = &s_axCameraStorage[uCamIdx];
        s_uCameraIndex = uCamIdx;
        s_ucCameraIndexBitFlag = static_cast<unsigned char>(1 << uCamIdx);
        s_bCameraHasChanged = true;
    }
    static void SetToDefaults();
    static void SetPosition(const Asura_Vector_3 &, bool);
    static void SetOrientation(const Asura_Matrix_3x3 &, bool);
    static void SetOrientation(const Asura_Euler_3 &);
    static void SetOrientation(const Asura_Quat &);
    static void SetFarClip(const float);
    static void SetNearClip(const float);





    // match: 0x016813E0
    static void ResetNearFarClip() { s_pxCurrentCamera->ResetNearFarClip(); }
    static void SetHorizontalFieldOfView(float, float);
    static void SetVerticalFieldOfView(float, float);






    // match: 0x00F80B40
    static void SetFieldOfView(float fHorizontalFOV, float fNormalisedXOverYAspectRatio) { SetHorizontalFieldOfView(fHorizontalFOV, fNormalisedXOverYAspectRatio); }
    static void SetStandardFOV(float);
    static void SetViewingArea(float, float, float, float);
    static void SetViewingArea(const Asura_ViewingArea &);
    static void SetEntityToIgnore(unsigned int);
    static void SetNumberOfCameras(int);
    static void SetCameraActiveStatus(bool);
    // guess: uncalled inline in L258..290 gap (absent from Asura_Camera.cpp); assignment synthesizes
    // Asura_Frustum_Planes::operator= ($S1..$S3); private HasChanged has 0 binary xrefs, sibling setters set s_bCameraHasChanged = true
    static void SetCameraData(unsigned int uCamIdx, const Asura_CameraData &xCameraData)
    {
        if (s_axCameraStorage[uCamIdx].HasChanged(xCameraData)) {
            s_bCameraHasChanged = true;
            s_axCameraStorage[uCamIdx] = xCameraData;
        }
    }
    // guess: sibling uncalled inline to SetCameraData (L258..290 gap); HasChanged + assignment + s_bCameraHasChanged = true
    static void SetCurrentCameraData(const Asura_CameraData &xCameraData)
    {
        if (s_pxCurrentCamera->HasChanged(xCameraData)) {
            s_bCameraHasChanged = true;
            *s_pxCurrentCamera = xCameraData;
        }
    }









    // match: 0x00B82920
    static const Asura_Vector_3 *GetPosition() { return &s_pxCurrentCamera->m_xPosition; }
    static const Asura_Matrix_3x3 *GetOrientation() { return &s_pxCurrentCamera->m_xOrientation; } // match: 0x00C13240
    // match: 0x00C10670
    static const Asura_Euler_3 *GetOriEuler() { return &s_pxCurrentCamera->m_xOriEuler; }
    static const Asura_ViewingArea *GetViewingArea() { return &s_pxCurrentCamera->m_xViewingArea; } // match: 0x00F80BA0
    // match: 0x00C119D0
    static float GetFarClip() { return s_pxCurrentCamera->m_fFarClip; }
    // match: 0x00C11A10
    static float GetNearClip() { return s_pxCurrentCamera->m_fNearClip; }
    static bool HasNearClipChanged(const float fNearClip) { return s_pxCurrentCamera->HasNearClipChanged(fNearClip); } // guess: delegates to Asura_CameraData::HasNearClipChanged like ResetNearFarClip (L298..301 gap)
    static bool HasFarClipChanged(const float fFarClip) { return s_pxCurrentCamera->HasFarClipChanged(fFarClip); } // guess: delegates to Asura_CameraData::HasFarClipChanged like ResetNearFarClip (L298..301 gap)
    // match: 0x00F80BE0
    static float GetHorizontalFieldOfView() { return s_pxCurrentCamera->m_xHalfFieldOfViewX * 2.0f; }
    // match: 0x00B82960
    static float GetVerticalFieldOfView() { return s_pxCurrentCamera->m_xHalfFieldOfViewY * 2.0f; }
    static float GetXOverYAspectRatio() { return s_pxCurrentCamera->m_fXOverYAspectRatio; } // guess: direct field getter like GetTanHalfFovX/GetFarClip (L304..309 gap)
    static float GetYOverXAspectRatio() { return s_pxCurrentCamera->m_fYOverXAspectRatio; } // guess: direct field getter like GetTanHalfFovY/GetNearClip (L304..309 gap)
    // match: 0x01145530
    static float GetTanHalfFovX() { return s_pxCurrentCamera->m_fTanHalfFovX; }
    // match: 0x01145570
    static float GetTanHalfFovY() { return s_pxCurrentCamera->m_fTanHalfFovY; }
    // match: 0x013A41D0
    static float GetOneOverTanHalfFovX() { return s_pxCurrentCamera->m_fOneOverTanHalfFovX; }
    // match: 0x013A4210
    static float GetOneOverTanHalfFovY() { return s_pxCurrentCamera->m_fOneOverTanHalfFovY; }
    static float GetDistanceToNearPlaneCorner();





















    // match: 0x00BBBB70
    static float GetLODMetric(unsigned int uCameraIndex = s_uCameraIndex) { return s_axCameraStorage[uCameraIndex].m_fLODMetric; }




















    // match: 0x010263A0
    static float GetLODMetricForSphere(const Asura_Vector_3 &xPos, float fRadius, unsigned int uCameraIndex = s_uCameraIndex) {
        Asura_Vector_3 xDisp = xPos - s_axCameraStorage[uCameraIndex].m_xPosition;
        float fDist = Asura_Maths::Max<float>(1.0e-5f, xDisp.Magnitude());
        return (fRadius / fDist) * s_axCameraStorage[uCameraIndex].m_fOneOverTanHalfFovY;
    }
    // match: 0x00B406B0
    static const Asura_CameraData &GetCameraData(unsigned int uCamIdx) { return s_axCameraStorage[uCamIdx]; }
    static const Asura_CameraData &GetCurrentCameraData() { return *s_pxCurrentCamera; } // guess: current-camera sibling to GetCameraData (L368..374 gap)
    static unsigned int GetEntityToIgnore() { return s_pxCurrentCamera->m_uEntityToIgnore; } // guess: direct field getter matching SetEntityToIgnore (L368..374 gap)
    // match: 0x00CEB480
    static int GetNumberOfCameras() { return s_iNumberOfCameras; }
    static bool IsCameraActive(unsigned int);
    // match: 0x00E5FF30
    static bool IsCameraActive() { return s_pxCurrentCamera->m_bIsActive; }










    // match: 0x00E16350
    static unsigned char GetCameraIndexBitFlag()
    {
        return s_ucCameraIndexBitFlag;
    }


    // match: 0x00BBBBC0
    static unsigned int GetCameraIndex() { return s_uCameraIndex; }
    // match: 0x00D8F550
    static const Asura_Frustum_Planes *GetFrustumPlanes() { return &s_pxCurrentCamera->m_xFrustum; }
    static bool IsSphereInFrustum(const Asura_Vector_3 &, const float);
    static bool IsSphereInFrustumForCameraIndex(const Asura_Vector_3 &, const float, unsigned int);
    static bool IsAABBInFrustum(const Asura_Bounding_Box &, unsigned int &, unsigned int);
    static bool IsAABBInFrustum(const Asura_Bounding_Box &xAABB);
    static bool IsAABBInFrustumForCameraIndex(const Asura_Bounding_Box &, unsigned int);

























    // match: 0x00CEAD70
    static void GetForwardVector(Asura_Vector_3 &xFwdVec, bool bIgnoreUp)
    {
        if (bIgnoreUp)
        {
            xFwdVec.x = s_pxCurrentCamera->m_xOrientation.e13;
            xFwdVec.y = 0.0f;
            xFwdVec.z = s_pxCurrentCamera->m_xOrientation.e33;

            xFwdVec.Normalise();

            ASURA_ASSERT(false == xFwdVec.ApproximatelyEquals( Asura_Vector_3( 0.0f, 0.0f, 0.0f ) ), "(RMS) Error - Camera was looking straight up!");

            return;
        }
        xFwdVec.x = s_pxCurrentCamera->m_xOrientation.e13;
        xFwdVec.y = s_pxCurrentCamera->m_xOrientation.e23;
        xFwdVec.z = s_pxCurrentCamera->m_xOrientation.e33;

    }

    // match: 0x0176CBF0
    static void GetRightVector(Asura_Vector_3 &xRightVec, bool bIgnoreUp)
    {
        if (bIgnoreUp) {

            xRightVec.x = Asura_Camera::s_pxCurrentCamera->m_xOrientation.e11;
            xRightVec.y = 0.0f;
            xRightVec.z = Asura_Camera::s_pxCurrentCamera->m_xOrientation.e31;

            xRightVec.Normalise();

            ASURA_ASSERT(false == xRightVec.ApproximatelyEquals( Asura_Vector_3( 0.0f, 0.0f, 0.0f ) ), "(RMS) Error - Camera right vector was straight up!");

            return;
        }
        xRightVec.x = Asura_Camera::s_pxCurrentCamera->m_xOrientation.e11;
        xRightVec.y = Asura_Camera::s_pxCurrentCamera->m_xOrientation.e21;
        xRightVec.z = Asura_Camera::s_pxCurrentCamera->m_xOrientation.e31;

    }

    // guess: sibling to GetForwardVector (e13/e23/e33) and GetRightVector (e11/e21/e31) in L467..508 gap; no bIgnoreUp parameter
    static void GetUpVector(Asura_Vector_3 &xUpVec)
    {
        xUpVec.x = Asura_Camera::s_pxCurrentCamera->m_xOrientation.e12;
        xUpVec.y = Asura_Camera::s_pxCurrentCamera->m_xOrientation.e22;
        xUpVec.z = Asura_Camera::s_pxCurrentCamera->m_xOrientation.e32;
    }
    static bool ProjectWorldCoordsToScreenSpace(Asura_Vector_3 &, const bool);
    static void SetPhysicalScreenAspectRatio(float);





























    // match: 0x00C11A50
    static float GetPhysicalScreenAspectRatio() { return s_fPhysicalScreenXOverYAspectRatio; }
    // match: 0x00F80D70
    static void ResetCameraChanged() { s_bCameraHasChanged = false; }
    static void SetCameraChanged() { s_bCameraHasChanged = true; } // guess: 1-line slot L512 between ResetCameraChanged (L511) and HasCameraChanged (L513)
    // match: 0x00F80DB0
    static bool HasCameraChanged() { return s_bCameraHasChanged; }
    static float FindAdjustedMinDistSqdFromCam(const Asura_Vector_3 &, unsigned int);
    static void GetViewMatrix(Asura_AMatrix4x4 &);
    static void GetInvViewMatrix(Asura_AMatrix4x4 &);
    static void GetProjectionMatrix(Asura_AMatrix4x4 &);
    static void GetInvProjectionMatrix(Asura_AMatrix4x4 &);
    // match: 0x00D41960
    static void GetHDRSettings(Asura_CameraData::HDRSettings &xSettings) { xSettings = s_pxCurrentCamera->m_xHDRSettings; }
    // match: 0x00D417C0
    static void SetHDRSettings(const Asura_CameraData::HDRSettings &xSettings) { s_pxCurrentCamera->m_xHDRSettings = xSettings; }
    static void AddConsoleVars();
    static void DebugRender();
private:
    friend class Asura_CameraData;
    static Asura_CameraData s_axCameraStorage[ASURA_MAX_NO_OF_CAMERAS];
    static Asura_CameraData *s_pxCurrentCamera;
    static unsigned char s_ucCameraIndexBitFlag;
    static unsigned int s_uCameraIndex;
    static int s_iNumberOfCameras;
    static float s_fPhysicalScreenXOverYAspectRatio;
    static bool s_bCameraHasChanged;
    static float s_fOneOverTanHalfStandardFOV;
};
// match: 0x0117D610
// Asura_Camera::IsCameraActive
inline bool Asura_Camera::IsCameraActive(unsigned int uCameraIndex)
{
    return s_axCameraStorage[uCameraIndex].m_bIsActive;
}


















// match: 0x00E70450
inline bool Asura_Camera::IsSphereInFrustum(const Asura_Vector_3 &xCentre, const float fRadius)
{
    Asura_Vector_3 xViewSpacePos = Asura_Camera::GetOrientation()->ApplyTranspose(xCentre - *Asura_Camera::GetPosition());


    if (xViewSpacePos.z + fRadius >= 0.0f) {

        const float fR = fRadius * s_pxCurrentCamera->m_fOneOverCosHalfFovX;
        const float fZ = xViewSpacePos.z * s_pxCurrentCamera->m_fTanHalfFovX;


        if (Asura_Maths::Abs(xViewSpacePos.x) <= fR + fZ) {

            const float fZ2 = fZ * s_pxCurrentCamera->m_fYOverXAspectRatio;

            const float fR2 = fRadius * s_pxCurrentCamera->m_fOneOverCosHalfFovY;


            if (Asura_Maths::Abs(xViewSpacePos.y) <= fR2 + fZ2) {

                return true;
            }
        }
    }

    return false;
}



// guess: camera-index sibling to IsSphereInFrustum (L561..586) using GetCameraData(uCamera) like IsAABBInFrustumForCameraIndex (L679..697), in L587..617 gap
inline bool Asura_Camera::IsSphereInFrustumForCameraIndex(const Asura_Vector_3 &xCentre, const float fRadius, unsigned int uCamera)
{
    const Asura_CameraData &xCameraData = GetCameraData(uCamera);
    Asura_Vector_3 xViewSpacePos = xCameraData.m_xOrientation.ApplyTranspose(xCentre - xCameraData.m_xPosition);
    if (xViewSpacePos.z + fRadius >= 0.0f) {
        const float fR = fRadius * xCameraData.m_fOneOverCosHalfFovX;
        const float fZ = xViewSpacePos.z * xCameraData.m_fTanHalfFovX;
        if (Asura_Maths::Abs(xViewSpacePos.x) <= fR + fZ) {
            const float fZ2 = fZ * xCameraData.m_fYOverXAspectRatio;
            const float fR2 = fRadius * xCameraData.m_fOneOverCosHalfFovY;
            if (Asura_Maths::Abs(xViewSpacePos.y) <= fR2 + fZ2) {
                return true;
            }
        }
    }
    return false;
}








// match: 0x00D8F270
inline bool Asura_Camera::IsAABBInFrustum(const Asura_Bounding_Box &xAABB, unsigned int &uOutClipMask, unsigned int uInClipMask)
{
    const Asura_Frustum_Planes *pxPlanes = GetFrustumPlanes();
    Asura_Vector_3 xCentre = xAABB.CalculateCentre();
    Asura_Vector_3 xHalfDiagonal = xAABB.GetMax() - xCentre;

    uOutClipMask = 0;


    uInClipMask &= 31;

    unsigned int uPlaneBit = 1;
    unsigned int uPlaneIndex = 0;

    while (uPlaneBit <= uInClipMask)
    {
        if (uPlaneBit & uInClipMask)
        {
            const Asura_Frustum_Planes::Plane ePlane = static_cast<Asura_Frustum_Planes::Plane>(uPlaneIndex);
            const float fCentreProjection = pxPlanes->GetPlaneConstant(ePlane) - xCentre * pxPlanes->GetPlaneNormal(ePlane);

            const float fDiagonalProjection = xHalfDiagonal * pxPlanes->GetAbsPlaneNormal(ePlane);

            if (fCentreProjection + fDiagonalProjection < 0.0f)
            {

                return false;
            }


            if (fCentreProjection - fDiagonalProjection < 0.0f) { uOutClipMask |= uPlaneBit; }
        }

        uPlaneBit += uPlaneBit;
        ++uPlaneIndex;
    }

    return true;
}

// match: 0x00E5FF70
inline bool Asura_Camera::IsAABBInFrustum(const Asura_Bounding_Box &xAABB)
{
    const Asura_Frustum_Planes *pxPlanes = GetFrustumPlanes();
    Asura_Vector_3 xCentre = xAABB.CalculateCentre();
    Asura_Vector_3 xHalfDiagonal = xAABB.GetMax() - xCentre;

    const unsigned int uNumberOfPlanes = 5;
    for (unsigned int uPlaneIndex = 0; uPlaneIndex < uNumberOfPlanes; ++uPlaneIndex)
    {
        const Asura_Frustum_Planes::Plane ePlane = static_cast<Asura_Frustum_Planes::Plane>(uPlaneIndex);
        const float fCentreProjection = pxPlanes->GetPlaneConstant(ePlane) - xCentre * pxPlanes->GetPlaneNormal(ePlane);

        const float fDiagonalProjection = xHalfDiagonal * pxPlanes->GetAbsPlaneNormal(ePlane);

        if (fCentreProjection + fDiagonalProjection < 0.0f) { return false; }
    }

    return true;
}
// match: 0x011F0920
inline bool Asura_Camera::IsAABBInFrustumForCameraIndex(const Asura_Bounding_Box &xAABB, unsigned int uCamera)
{
    const Asura_CameraData &xCameraData = GetCameraData(uCamera);
    const Asura_Frustum_Planes *pxPlanes = &xCameraData.m_xFrustum;
    Asura_Vector_3 xCentre = xAABB.CalculateCentre();
    Asura_Vector_3 xHalfDiagonal = xAABB.GetMax() - xCentre;

    const unsigned int uNumberOfPlanes = 5;
    for (unsigned int uPlaneIndex = 0; uPlaneIndex < uNumberOfPlanes; ++uPlaneIndex)
    {
        const Asura_Frustum_Planes::Plane ePlane = static_cast<Asura_Frustum_Planes::Plane>(uPlaneIndex);
        const float fCentreProjection = pxPlanes->GetPlaneConstant(ePlane) - xCentre * pxPlanes->GetPlaneNormal(ePlane);

        const float fDiagonalProjection = xHalfDiagonal * pxPlanes->GetAbsPlaneNormal(ePlane);

        if (fCentreProjection + fDiagonalProjection < 0.0f) { return false; }
    }

    return true;
}
