#pragma once

#include "Camera/Asura_Frustum_Planes.h"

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
