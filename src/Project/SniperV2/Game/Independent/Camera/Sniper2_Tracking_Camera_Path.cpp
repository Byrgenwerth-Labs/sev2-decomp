#include "Camera/Sniper2_Tracking_Camera_Path.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Core/Asura_Spline.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Camera/Asura_Camera.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Asura_Graph.h"
#include "Core/Asura_Graph_Store.h"
#include "Visibility/Asura_Visibility_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
























// match: 0x017977A0
// Sniper2_Tracking_Camera_Linear_Phase::Initialise
void Sniper2_Tracking_Camera_Linear_Phase::Initialise(float fStartDistance, float fEndDistance, float fCameraDisplacementStart, float fCameraDisplacementEnd)
{
    m_fDistanceStart = fStartDistance;
    m_fDistanceEnd = fEndDistance;
    m_fCameraDisplacementStart = fCameraDisplacementStart;
    m_fCameraDisplacementEnd = fCameraDisplacementEnd;
}





// match: 0x01798720
// Sniper2_Tracking_Camera_Linear_Phase::IsActive
bool Sniper2_Tracking_Camera_Linear_Phase::IsActive(float fDistance) const
{
    return (fDistance >= m_fDistanceStart && fDistance < m_fDistanceEnd);
}






// match: 0x01797820
// Sniper2_Tracking_Camera_Linear_Phase::GetCurrentOffset
float Sniper2_Tracking_Camera_Linear_Phase::GetCurrentOffset(float fDistance) const
{
    float fCameraDisplacement;
    if (fDistance < m_fDistanceStart)
    {
        fCameraDisplacement = m_fCameraDisplacementStart;
    }
    else if (fDistance >= m_fDistanceEnd)
    {
        fCameraDisplacement = m_fCameraDisplacementEnd;
    }
    else
    {
        fCameraDisplacement = (m_fCameraDisplacementEnd - m_fCameraDisplacementStart) * ((fDistance - m_fDistanceStart) / (m_fDistanceEnd - m_fDistanceStart)) + m_fCameraDisplacementStart;
    }
    return fCameraDisplacement;
}






















// match: 0x01797900
// Sniper2_Tracking_Camera_Interpolator::Initialise
void Sniper2_Tracking_Camera_Interpolator::Initialise(SNIPER2_BULLET_INTERPOLATOR_TYPE eType, SNIPER2_INTERPOLATION_FUNCTION eFunction, SNIPER2_INTERPOLATION_DIRECTION eDirection, float fDistanceStart, float fDistanceEnd, float fValueStart, float fValueEnd, bool bIgnoredByPathCorrecter, bool bMattersInPathBalance)
{
    m_eType = eType;
    m_eFunction = eFunction;
    m_eDirection = eDirection;
    m_fDistanceStart = fDistanceStart;
    m_fDistanceEnd = fDistanceEnd;
    m_fValueStart = fValueStart;
    m_fValueEnd = fValueEnd;
    m_bIgnoredByPathCorrecter = bIgnoredByPathCorrecter;
    m_bMattersInPathBalance = bMattersInPathBalance;

    ASURA_ASSERT(m_fDistanceEnd > m_fDistanceStart, "Invalid distance range");
}







// match: 0x017987A0
// Sniper2_Tracking_Camera_Interpolator::IsActive
bool Sniper2_Tracking_Camera_Interpolator::IsActive(float fDistance) const
{
    return (fDistance >= m_fDistanceStart && fDistance < m_fDistanceEnd);
}






// match: 0x017980D0
// Sniper2_Tracking_Camera_Interpolator::DoLinear
float Sniper2_Tracking_Camera_Interpolator::DoLinear(float fParam) const
{
    return (m_fValueEnd - m_fValueStart) * fParam + m_fValueStart;
}


// match: 0x01797A30
// Sniper2_Tracking_Camera_Interpolator::GetCurrentValue
float Sniper2_Tracking_Camera_Interpolator::GetCurrentValue(float fDistance) const
{
    if (fDistance < m_fDistanceStart) return m_fValueStart;
    if (fDistance >= m_fDistanceEnd) return m_fValueEnd;

    float fDistanceParameter = (fDistance - m_fDistanceStart) / (m_fDistanceEnd - m_fDistanceStart);

    switch (m_eFunction)
    {
    case SNIPER2_INTERPOLATION_LINEAR:
    {
        return DoLinear(fDistanceParameter);
    }
    case SNIPER2_INTERPOLATION_C1:
    {
        return DoLinear(fDistanceParameter * fDistanceParameter * (3.0f - fDistanceParameter * 2.0f));
    }
    case SNIPER2_INTERPOLATION_C2:
    {
        return DoLinear(fDistanceParameter * fDistanceParameter * fDistanceParameter * ((fDistanceParameter * 6.0f + -15.0f) * fDistanceParameter + 10.0f));
    }
    case SNIPER2_INTERPOLATION_C1POW:
    {
        if (m_eDirection == SNIPER2_INTERP_DIR_POSITIVE_TIME)
        {
            return DoLinear(Asura_Maths::Sqrt(fDistanceParameter * fDistanceParameter * (3.0f - fDistanceParameter * 2.0f)));
        }
        else if (m_eDirection == SNIPER2_INTERP_DIR_NEGATIVE_TIME)
        {
            fDistanceParameter = 1.0f - fDistanceParameter;
            const float fParam = Asura_Maths::Sqrt(fDistanceParameter * fDistanceParameter * (3.0f - fDistanceParameter * 2.0f));
            return (m_fValueStart - m_fValueEnd) * fParam + m_fValueEnd;
        }
        else if (m_eDirection == SNIPER2_INTERP_DIR_SYMMETRIC)
        {











            ASURA_ASSERT(false, "Invalid interpolation direction with this function");
        }
        else
        {
            ASURA_ASSERT(false, "Unrecognised interpolation direction");
        }
        return DoLinear(fDistanceParameter);
    }
    case SNIPER2_INTERPOLATION_C2POW:
    {
        if (m_eDirection == SNIPER2_INTERP_DIR_POSITIVE_TIME)
        {
            return DoLinear(Asura_Maths::Sqrt(fDistanceParameter * fDistanceParameter * fDistanceParameter * ((fDistanceParameter * 6.0f + -15.0f) * fDistanceParameter + 10.0f)));
        }
        else if (m_eDirection == SNIPER2_INTERP_DIR_NEGATIVE_TIME)
        {
            fDistanceParameter = 1.0f - fDistanceParameter;
            const float fParam = Asura_Maths::Sqrt(fDistanceParameter * fDistanceParameter * fDistanceParameter * ((fDistanceParameter * 6.0f + -15.0f) * fDistanceParameter + 10.0f));
            return (m_fValueStart - m_fValueEnd) * fParam + m_fValueEnd;
        }
        else if (m_eDirection == SNIPER2_INTERP_DIR_SYMMETRIC)
        {









            ASURA_ASSERT(false, "Invalid interpolation direction with this function");
        }
        else
        {
            ASURA_ASSERT(false, "Unrecognised interpolation direction");
        }
        return DoLinear(fDistanceParameter);
    }
    default:
    {


        ASURA_ASSERT(false, "Unrecognised interpolation function");
        return m_fValueStart;
    }
    }
}












// match: 0x01798930
// Sniper2_Tracking_Camera_Interpolator::GetMaxInRange
float Sniper2_Tracking_Camera_Interpolator::GetMaxInRange(float fMinDistance, float fMaxDistance)
{
    if (fMaxDistance < m_fDistanceStart || fMinDistance >= m_fDistanceEnd)
    {
        return 0.0f;
    }
    if (fMinDistance < m_fDistanceStart)
    {
        fMinDistance = m_fDistanceStart;
    }
    if (fMaxDistance > m_fDistanceEnd)
    {
        fMaxDistance = m_fDistanceEnd;
    }
    float fValue1 = GetCurrentValue(fMinDistance);
    float fValue2 = GetCurrentValue(fMaxDistance);
    return Asura_Maths::Max<float>(fValue1, fValue2);
}






// match: 0x01798B80
// Sniper2_Tracking_Camera_Interpolator::GetMinInRange
float Sniper2_Tracking_Camera_Interpolator::GetMinInRange(float fMinDistance, float fMaxDistance)
{
    if (fMaxDistance < m_fDistanceStart || fMinDistance >= m_fDistanceEnd)
    {
        return 0.0f;
    }
    if (fMinDistance < m_fDistanceStart)
    {
        fMinDistance = m_fDistanceStart;
    }
    if (fMaxDistance > m_fDistanceEnd)
    {
        fMaxDistance = m_fDistanceEnd;
    }
    float fValue1 = GetCurrentValue(fMinDistance);
    float fValue2 = GetCurrentValue(fMaxDistance);
    return Asura_Maths::Min<float>(fValue1, fValue2);
}












// data: 0x01E6A468
const float fCAMERA_PATH_DEFAULT_FOV = Asura_Maths::DegToRad(46.7f);
// data: 0x01E6A440
int Sniper2_Tracking_Camera_Path::s_iNumPhases = 0;
// data: 0x01E6A444
int Sniper2_Tracking_Camera_Path::s_iNumInterpolators = 0;
// data: 0x01E6A398
Sniper2_Tracking_Camera_Linear_Phase Sniper2_Tracking_Camera_Path::s_axLinearPhases[10];
// data: 0x01E6A1B8
Sniper2_Tracking_Camera_Interpolator Sniper2_Tracking_Camera_Path::s_axInterpolators[15];
// data: 0x01E6A46C
Asura_Vector_3 Sniper2_Tracking_Camera_Path::s_xStartPosition(0.0f, 0.0f, 0.0f);
// data: 0x01E6A478
Asura_Vector_3 Sniper2_Tracking_Camera_Path::s_xDirection(0.0f, 0.0f, 0.0f);
// data: 0x01E6A448
float Sniper2_Tracking_Camera_Path::s_fTotalDistance = 0.0f;
// data: 0x01E6A44C
Asura_Spline<Asura_Vector_3> *Sniper2_Tracking_Camera_Path::s_pxBulletPathSpline = NULL;
// data: 0x01E6A450
float Sniper2_Tracking_Camera_Path::s_fBulletPathSplineLength = 0.0f;
// data: 0x01E6A454
float Sniper2_Tracking_Camera_Path::s_fLastOffsetDistance = 0.0f;
// data: 0x01E6A458
float Sniper2_Tracking_Camera_Path::s_fLastOffsetAngle = 0.0f;
// data: 0x01E6A484
float Sniper2_Tracking_Camera_Path::s_fLastFOV = fCAMERA_PATH_DEFAULT_FOV;

// match: 0x01798130
// Sniper2_Tracking_Camera_Path::SetupPath
bool Sniper2_Tracking_Camera_Path::SetupPath(Asura_Spline<Asura_Vector_3> *pxBulletPathSpline, const Asura_Vector_3 &xStartPosition, const Asura_Vector_3 &xDirection, float fDistance)
{
    s_xStartPosition = xStartPosition;
    s_xDirection = xDirection;
    s_pxBulletPathSpline = pxBulletPathSpline;

    if (s_pxBulletPathSpline != NULL)
    {
        s_fBulletPathSplineLength = s_pxBulletPathSpline->GetTotalLength();
    }

    s_fTotalDistance = fDistance;

    s_iNumPhases = 0;
    s_iNumInterpolators = 0;
    s_fLastOffsetDistance = 0.0f;
    s_fLastOffsetAngle = 0.0f;
    s_fLastFOV = fCAMERA_PATH_DEFAULT_FOV;

    return true;
}









// match: 0x01798230
// Sniper2_Tracking_Camera_Path::GetPosition
Asura_Vector_3 Sniper2_Tracking_Camera_Path::GetPosition(bool bCamera, float fDistance)
{
    if (bCamera)
    {
        for (int i = 0; i < s_iNumPhases; ++i)
        {
            if (s_axLinearPhases[i].IsActive(fDistance))
            {
                s_fLastOffsetDistance = s_axLinearPhases[i].GetCurrentOffset(fDistance);
                break;
            }
        }

        for (int i = 0; i < s_iNumInterpolators; ++i)
        {
            if (s_axInterpolators[i].IsActive(fDistance) && s_axInterpolators[i].GetType() == SNIPER2_INTERPOLATOR_ANGLE)
            {
                s_fLastOffsetAngle = s_axInterpolators[i].GetCurrentValue(fDistance);
                break;
            }
        }

        float fSin, fCos;
        Asura_Maths::SinCos(s_fLastOffsetAngle, fSin, fCos);

        Asura_Matrix_3x3 xDirOri;
        Asura_Maths::OrientationFromDirection(xDirOri, s_xDirection);

        Asura_Vector_3 xBulletPos = GetPosition(false, fDistance);

        Asura_Vector_3 xOffset(fSin, 0.0f, fCos);
        xOffset *= s_fLastOffsetDistance;
        xOffset = xOffset * xDirOri;

        return xBulletPos + xOffset;
    }
    else
    {
        Asura_Vector_3 xPositionOnSpline;

        if (fDistance <= 0.0f)
        {
            return s_xStartPosition;
        }
        if (fDistance >= s_fTotalDistance)
        {
            if (s_pxBulletPathSpline != NULL)
            {
                s_pxBulletPathSpline->GetPositionFromDistance(s_fTotalDistance, xPositionOnSpline);
                return xPositionOnSpline;
            }
            else
            {
                return s_xStartPosition + s_xDirection * s_fTotalDistance;
            }
        }

        if (s_pxBulletPathSpline != NULL)
        {
            s_pxBulletPathSpline->GetPositionFromDistance(fDistance, xPositionOnSpline);
            return xPositionOnSpline;
        }
        else
        {
            return s_xStartPosition + s_xDirection * fDistance;
        }
    }
}








// match: 0x01798820
// Sniper2_Tracking_Camera_Path::GetMaxInterpolationValueInRange
float Sniper2_Tracking_Camera_Path::GetMaxInterpolationValueInRange(SNIPER2_BULLET_INTERPOLATOR_TYPE eType, float fStartDistance, float fEndDistance)
{
    int iValidCount = 0;
    float fMax = -LargeFloat;
    for (int i = 0; i < s_iNumInterpolators; ++i)
    {
        if (s_axInterpolators[i].GetType() == eType)
        {
            float fMaxValue = s_axInterpolators[i].GetMaxInRange(fStartDistance, fEndDistance);
            if (fMaxValue > fMax)
            {
                fMax = fMaxValue;
            }
            iValidCount++;
        }
    }
    if (iValidCount == 0)
    {
        return 0.0f;
    }
    return fMax;
}






// match: 0x01798A80
// Sniper2_Tracking_Camera_Path::GetMinInterpolationValueInRange
float Sniper2_Tracking_Camera_Path::GetMinInterpolationValueInRange(SNIPER2_BULLET_INTERPOLATOR_TYPE eType, float fStartDistance, float fEndDistance)
{
    int iValidCount = 0;
    float fMin = LargeFloat;
    for (int i = 0; i < s_iNumInterpolators; ++i)
    {
        if (s_axInterpolators[i].GetType() == eType)
        {
            float fMinValue = s_axInterpolators[i].GetMinInRange(fStartDistance, fEndDistance);
            if (fMinValue < fMin)
            {
                fMin = fMinValue;
            }
            iValidCount++;
        }
    }
    if (iValidCount == 0)
    {
        return 0.0f;
    }
    return fMin;
}






// match: 0x01798CD0
// Sniper2_Tracking_Camera_Path::GetFieldOfView
float Sniper2_Tracking_Camera_Path::GetFieldOfView(float fDistance)
{
    for (int i = 0; i < s_iNumInterpolators; ++i)
    {
        if (s_axInterpolators[i].IsActive(fDistance))
        {
            if (s_axInterpolators[i].GetType() == SNIPER2_INTERPOLATOR_FOV)
            {
                s_fLastFOV = s_axInterpolators[i].GetCurrentValue(fDistance);
                break;
            }
        }
    }
    return s_fLastFOV;
}

// match: 0x01798DB0
// Sniper2_Tracking_Camera_Path::ResetPhasesAndInterpolators
void Sniper2_Tracking_Camera_Path::ResetPhasesAndInterpolators()
{
    s_iNumPhases = 0;
    s_iNumInterpolators = 0;
}

// match: 0x01798E00
// Sniper2_Tracking_Camera_Path::AddLinearPhase
void Sniper2_Tracking_Camera_Path::AddLinearPhase(float fStartDistance, float fEndDistance, float fCameraDisplacementStart, float fCameraDisplacementEnd)
{
    if (s_iNumPhases < 10)
    {
        s_axLinearPhases[s_iNumPhases++].Initialise(fStartDistance, fEndDistance, fCameraDisplacementStart, fCameraDisplacementEnd);
    }
}

// match: 0x01798EB0
// Sniper2_Tracking_Camera_Path::AddInterpolator
void Sniper2_Tracking_Camera_Path::AddInterpolator(SNIPER2_BULLET_INTERPOLATOR_TYPE eType, SNIPER2_INTERPOLATION_FUNCTION eFunction, SNIPER2_INTERPOLATION_DIRECTION eDirection, float fDistanceStart, float fDistanceEnd, float fValueStart, float fValueEnd, bool bIgnoredByPathCorrecter, bool bMattersInPathBalance)
{
    if (s_iNumInterpolators < 15)
    {
        s_axInterpolators[s_iNumInterpolators++].Initialise(eType, eFunction, eDirection, fDistanceStart, fDistanceEnd, fValueStart, fValueEnd, bIgnoredByPathCorrecter, bMattersInPathBalance);
    }
}
