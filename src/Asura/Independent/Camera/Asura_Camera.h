#pragma once

#include "Camera/Asura_Frustum_Planes.h"
#include "Network/Asura_Guid.h"

class Asura_ViewingArea {
public:
    float m_fWidth;
    float m_fHeight;
    float m_fXOffset;
    float m_fYOffset;
    Asura_ViewingArea(float, float, float, float);
    Asura_ViewingArea();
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
    void ResetNearFarClip();
private:
    bool HasPositionChanged(const Asura_Vector_3 &, bool) const;
    bool HasOrientationChanged(const Asura_Quat &) const;
    bool HasOrientationChanged(const Asura_Euler_3 &) const;
    bool HasOrientationChanged(const Asura_Matrix_3x3 &, bool) const;
    bool HasNearClipChanged(const float) const;
    bool HasFarClipChanged(const float) const;
    bool HasHorizontalFieldOfViewChanged(float, float) const;
    bool HasVerticalFieldOfViewChanged(float, float) const;
    bool HasFieldOfViewChanged(const float) const;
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
    static void SetCameraIndex(unsigned int);
    static void SetToDefaults();
    static void SetPosition(const Asura_Vector_3 &, bool);
    static void SetOrientation(const Asura_Quat &);
    static void SetOrientation(const Asura_Euler_3 &);
    static void SetOrientation(const Asura_Matrix_3x3 &, bool);
    static void SetFarClip(const float);
    static void SetNearClip(const float);
    static void ResetNearFarClip();
    static void SetHorizontalFieldOfView(float, float);
    static void SetVerticalFieldOfView(float, float);
    static void SetFieldOfView(float, float);
    static void SetStandardFOV(float);
    static void SetViewingArea(const Asura_ViewingArea &);
    static void SetViewingArea(float, float, float, float);
    static void SetEntityToIgnore(unsigned int);
    static void SetNumberOfCameras(int);
    static void SetCameraActiveStatus(bool);
    static void SetCameraData(unsigned int, const Asura_CameraData &);
    static void SetCurrentCameraData(const Asura_CameraData &);
    static const Asura_Vector_3 *GetPosition();
    static const Asura_Matrix_3x3 *GetOrientation();
    static const Asura_Euler_3 *GetOriEuler();
    static const Asura_ViewingArea *GetViewingArea();
    static float GetFarClip();
    static float GetNearClip();
    static bool HasNearClipChanged(const float);
    static bool HasFarClipChanged(const float);
    static float GetHorizontalFieldOfView();
    static float GetVerticalFieldOfView();
    static float GetXOverYAspectRatio();
    static float GetYOverXAspectRatio();
    static float GetTanHalfFovX();
    static float GetTanHalfFovY();
    // match: 0x013A41D0
    static float GetOneOverTanHalfFovX() { return s_pxCurrentCamera->m_fOneOverTanHalfFovX; }
    // match: 0x013A4210
    static float GetOneOverTanHalfFovY() { return s_pxCurrentCamera->m_fOneOverTanHalfFovY; }
    static float GetDistanceToNearPlaneCorner();
    static float GetLODMetric(unsigned int);
    static float GetLODMetricForSphere(const Asura_Vector_3 &, float, unsigned int);
    static const Asura_CameraData &GetCameraData(unsigned int);
    static const Asura_CameraData &GetCurrentCameraData();
    static unsigned int GetEntityToIgnore();
    static int GetNumberOfCameras();
    static bool IsCameraActive(unsigned int);
    static bool IsCameraActive();
    static unsigned char GetCameraIndexBitFlag();
    static unsigned int GetCameraIndex();
    static const Asura_Frustum_Planes *GetFrustumPlanes();
    static bool IsSphereInFrustum(const Asura_Vector_3 &, const float);
    static bool IsSphereInFrustumForCameraIndex(const Asura_Vector_3 &, const float, unsigned int);
    static bool IsAABBInFrustum(const Asura_Bounding_Box &, unsigned int &, unsigned int);
    static bool IsAABBInFrustum(const Asura_Bounding_Box &);
    static bool IsAABBInFrustumForCameraIndex(const Asura_Bounding_Box &, unsigned int);
    static void GetForwardVector(Asura_Vector_3 &, bool);
    static void GetRightVector(Asura_Vector_3 &, bool);
    static void GetUpVector(Asura_Vector_3 &);
    static bool ProjectWorldCoordsToScreenSpace(Asura_Vector_3 &, const bool);
    static void SetPhysicalScreenAspectRatio(float);
    static float GetPhysicalScreenAspectRatio();
    static void ResetCameraChanged();
    static void SetCameraChanged();
    static bool HasCameraChanged();
    static float FindAdjustedMinDistSqdFromCam(const Asura_Vector_3 &, unsigned int);
    static void GetViewMatrix(Asura_AMatrix4x4 &);
    static void GetInvViewMatrix(Asura_AMatrix4x4 &);
    static void GetProjectionMatrix(Asura_AMatrix4x4 &);
    static void GetInvProjectionMatrix(Asura_AMatrix4x4 &);
    static void GetHDRSettings(Asura_CameraData::HDRSettings &);
    static void SetHDRSettings(const Asura_CameraData::HDRSettings &);
    static void AddConsoleVars();
    static void DebugRender();
private:
    static Asura_CameraData s_axCameraStorage[4];
    static Asura_CameraData *s_pxCurrentCamera;
    static unsigned char s_ucCameraIndexBitFlag;
    static unsigned int s_uCameraIndex;
    static int s_iNumberOfCameras;
    static float s_fPhysicalScreenXOverYAspectRatio;
    static bool s_bCameraHasChanged;
    static float s_fOneOverTanHalfStandardFOV;
};
