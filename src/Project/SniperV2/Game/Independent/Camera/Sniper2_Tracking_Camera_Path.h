#pragma once
#include "Core/Asura_Spline.h"
#include "Entity/Damage/Sniper2_EntityDamage_Apply.h"
template <typename T> class Asura_Spline;
class Asura_Vector_3;
// guess: SNIPER2_BULLET_INTERPOLATOR_TYPE: read by 66 modules; narrowest common header (66 readers)
// pdbx: 0xB11B, 4 bytes
enum SNIPER2_BULLET_INTERPOLATOR_TYPE {
    SNIPER2_INTERPOLATOR_ANGLE = 0,
    SNIPER2_INTERPOLATOR_FOV = 1,
    SNIPER2_NUM_INTERPOLATOR_TYPES = 2,
};

// guess: SNIPER2_INTERPOLATION_DIRECTION: read by 66 modules; narrowest common header (66 readers)
// pdbx: 0xB11F, 4 bytes
enum SNIPER2_INTERPOLATION_DIRECTION {
    SNIPER2_INTERP_DIR_SYMMETRIC = 0,
    SNIPER2_INTERP_DIR_POSITIVE_TIME = 1,
    SNIPER2_INTERP_DIR_NEGATIVE_TIME = 2,
};

// guess: SNIPER2_INTERPOLATION_FUNCTION: read by 66 modules; narrowest common header (66 readers)
// pdbx: 0xB11D, 4 bytes
enum SNIPER2_INTERPOLATION_FUNCTION {
    SNIPER2_INTERPOLATION_LINEAR = 0,
    SNIPER2_INTERPOLATION_C1 = 1,
    SNIPER2_INTERPOLATION_C2 = 2,
    SNIPER2_INTERPOLATION_C1POW = 3,
    SNIPER2_INTERPOLATION_C2POW = 4,
};

// pdbx: 0xB12C, 32 bytes
class Sniper2_Tracking_Camera_Interpolator {
public:
    void Initialise(SNIPER2_BULLET_INTERPOLATOR_TYPE eType, SNIPER2_INTERPOLATION_FUNCTION eFunction, SNIPER2_INTERPOLATION_DIRECTION eDirection, float fDistanceStart, float fDistanceEnd, float fValueStart, float fValueEnd, bool bIgnoredByPathCorrecter, bool bMattersInPathBalance);
    bool IsActive(float fDistance) const;
    float GetCurrentValue(float fDistance) const;
    SNIPER2_BULLET_INTERPOLATOR_TYPE GetType() const;
    float GetMaxInRange(float fMinDistance, float fMaxDistance);
    float GetMinInRange(float fMinDistance, float fMaxDistance);
    bool IsIgnoredByPathCorrecter() const;
    bool GetMattersInPathBalance() const;
    float GetValueEnd() const;
    float GetValueStart() const;
    float GetDistanceStart() const;
    float GetDistanceEnd() const;
    void SetValueStart(float fValue);
    void SetValueEnd(float fValue);
protected:
    float DoLinear(float fParam) const;
    /* 0x0000 */ SNIPER2_BULLET_INTERPOLATOR_TYPE m_eType;
    /* 0x0004 */ SNIPER2_INTERPOLATION_FUNCTION m_eFunction;
    /* 0x0008 */ SNIPER2_INTERPOLATION_DIRECTION m_eDirection;
    /* 0x000C */ float m_fDistanceStart;
    /* 0x0010 */ float m_fDistanceEnd;
    /* 0x0014 */ float m_fValueStart;
    /* 0x0018 */ float m_fValueEnd;
    /* 0x001C */ bool m_bIgnoredByPathCorrecter;
    /* 0x001D */ bool m_bMattersInPathBalance;
};

// guess: Sniper2_Tracking_Camera_Linear_Phase: out-of-line functions in Sniper2_Tracking_Camera_Path.cpp (3)
// pdbx: 0x249E7, 16 bytes
class Sniper2_Tracking_Camera_Linear_Phase {
public:
    void Initialise(float fStartDistance, float fEndDistance, float fCameraDisplacementStart, float fCameraDisplacementEnd);
    bool IsActive(float fDistance) const;
    float GetCurrentOffset(float fDistance) const;
protected:
    /* 0x0000 */ float m_fDistanceStart;
    /* 0x0004 */ float m_fDistanceEnd;
    /* 0x0008 */ float m_fCameraDisplacementStart;
    /* 0x000C */ float m_fCameraDisplacementEnd;
};

// guess: Sniper2_Tracking_Camera_Path: out-of-line functions in Sniper2_Tracking_Camera_Path.cpp (8)
// pdbx: 0x249EB, 1 bytes
class Sniper2_Tracking_Camera_Path {
public:
    static bool SetupPath(Asura_Spline<Asura_Vector_3> *pxBulletPathSpline, const Asura_Vector_3 &xStartPosition, const Asura_Vector_3 &xDirection, float fDistance);
    static Asura_Vector_3 GetPosition(bool bCamera, float fDistance);
    static float GetFieldOfView(float fDistance);
    static void DeleteBulletPathSpline();
    static float GetMaxInterpolationValueInRange(SNIPER2_BULLET_INTERPOLATOR_TYPE eType, float fStartDistance, float fEndDistance);
    static float GetMinInterpolationValueInRange(SNIPER2_BULLET_INTERPOLATOR_TYPE eType, float fStartDistance, float fEndDistance);
    static void ResetPhasesAndInterpolators();
    static void AddLinearPhase(float fStartDistance, float fEndDistance, float fCameraDisplacementStart, float fCameraDisplacementEnd);
    static void AddInterpolator(SNIPER2_BULLET_INTERPOLATOR_TYPE eType, SNIPER2_INTERPOLATION_FUNCTION eFunction, SNIPER2_INTERPOLATION_DIRECTION eDirection, float fDistanceStart, float fDistanceEnd, float fValueStart, float fValueEnd, bool bIgnoredByPathCorrecter, bool bMattersInPathBalance);
protected:
    static int s_iNumPhases;
    static int s_iNumInterpolators;
    static Sniper2_Tracking_Camera_Linear_Phase s_axLinearPhases[10];
    static Sniper2_Tracking_Camera_Interpolator s_axInterpolators[15];
    static Asura_Vector_3 s_xStartPosition;
    static Asura_Vector_3 s_xDirection;
    static float s_fTotalDistance;
    static Asura_Spline<Asura_Vector_3> *s_pxBulletPathSpline;
    static float s_fBulletPathSplineLength;
    static float s_fLastOffsetDistance;
    static float s_fLastOffsetAngle;
    static float s_fLastFOV;
};












// match: 0x017986E0
inline SNIPER2_BULLET_INTERPOLATOR_TYPE Sniper2_Tracking_Camera_Interpolator::GetType() const { return m_eType; }



// match: 0x0179C320
inline bool Sniper2_Tracking_Camera_Interpolator::IsIgnoredByPathCorrecter() const { return m_bIgnoredByPathCorrecter; }
// match: 0x0179C360
inline bool Sniper2_Tracking_Camera_Interpolator::GetMattersInPathBalance() const { return m_bMattersInPathBalance; }
// match: 0x0179C820
inline float Sniper2_Tracking_Camera_Interpolator::GetValueEnd() const { return m_fValueEnd; }
// match: 0x0179C860
inline float Sniper2_Tracking_Camera_Interpolator::GetValueStart() const { return m_fValueStart; }
// match: 0x0179D6B0
inline float Sniper2_Tracking_Camera_Interpolator::GetDistanceStart() const { return m_fDistanceStart; }
// match: 0x0179D6F0
inline float Sniper2_Tracking_Camera_Interpolator::GetDistanceEnd() const { return m_fDistanceEnd; }
// match: 0x0179C8A0
inline void Sniper2_Tracking_Camera_Interpolator::SetValueStart(float fValue) { m_fValueStart = fValue; }
// match: 0x0179C8F0
inline void Sniper2_Tracking_Camera_Interpolator::SetValueEnd(float fValue) { m_fValueEnd = fValue; }
