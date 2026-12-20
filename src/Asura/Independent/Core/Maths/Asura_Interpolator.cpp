#include "Core/Maths/Asura_Interpolator.h"
#include "Rendering/Asura_Colour.h"

// data: 0x01A2CFE0
const char *Asura_Interpolate::s_aszCurveTypeStrings[Asura_Interpolate::NUM_CURVE_TYPES] = {
    "Linear",
    "Smooth Start",
    "Smooth End",
    "Smooth Start & End",
};




// match: 0x00CFD810
float Asura_Interpolate::GetCurveValue(float fInput, Asura_Interpolate::CURVE_TYPE eCurveType)
{
    float fCurveValue = fInput;
    switch (eCurveType) {
    default:
        ASURA_ASSERT(0, "Unknown curve type");
        break;
    case CURVE_NONE:
        break;
    case CURVE_SMOOTH_START:
        fCurveValue = fInput * fInput;
        break;
    case CURVE_SMOOTH_END:
        fCurveValue = (2.0f - fInput) * fInput;
        break;
    case CURVE_HERMITE_BLEND:
        fCurveValue = fInput * fInput * (3.0f - 2.0f * fInput);
        break;
    }


    return fCurveValue;
}


// match: 0x00CFD970
float Asura_Interpolate::GetInverseCurveValue(float fInput, Asura_Interpolate::CURVE_TYPE eCurveType)
{
    float fInvCurveValue = fInput;
    switch (eCurveType) {
    default:
        ASURA_ASSERT(0, "Unknown curve type");
        break;

    case CURVE_NONE:
        break;

    case CURVE_SMOOTH_START:
        fInvCurveValue = Asura_Maths::Sqrt(fInput);
        break;

    case CURVE_SMOOTH_END:
        fInvCurveValue = 1.0f - Asura_Maths::Sqrt(1.0f - fInput);
        break;

    case CURVE_HERMITE_BLEND:
        fInvCurveValue = Asura_Maths::Cosine((Asura_Maths::ArcTangent(2.0f * Asura_Maths::Sqrt(fInput - fInput * fInput), 1.0f - 2.0f * fInput) - Asura_Maths::Deg360) * 0.333333f) + 0.5f;
        break;
    }

    return fInvCurveValue;
}














// match: 0x00CFDB50
template <>
float Asura_Interpolator_Lerp<float>::Interpolate(const float &fValue0, const float &fValue1, const float fParametric)
{
    return Asura_Maths::Lerp(fValue0, fValue1, fParametric);
}
// match: 0x00CFDBC0
template <>
int Asura_Interpolator_Lerp<int>::Interpolate(const int &iValue0, const int &iValue1, const float fParametric)
{
    return Asura_Maths::Lerp(iValue0, iValue1, fParametric);
}
// match: 0x00CFDC20
template <>
Asura_Vector_2 Asura_Interpolator_Lerp<Asura_Vector_2>::Interpolate(const Asura_Vector_2 &xValue0, const Asura_Vector_2 &xValue1, const float fParametric)
{
    Asura_Vector_2 xReturnValue(xValue0);
    xReturnValue.Lerp(xValue1, fParametric);
    return xReturnValue;
}
// match: 0x00CFDE80
template <>
Asura_Vector_3 Asura_Interpolator_Lerp<Asura_Vector_3>::Interpolate(const Asura_Vector_3 &xValue0, const Asura_Vector_3 &xValue1, const float fParametric)
{
    Asura_Vector_3 xReturnValue(xValue0);
    xReturnValue.Lerp(xValue1, fParametric);
    return xReturnValue;
}
// match: 0x00CFDF40
template <>
Asura_RGBA Asura_Interpolator_Lerp<Asura_RGBA>::Interpolate(const Asura_RGBA &xValue0, const Asura_RGBA &xValue1, const float fParametric)
{
    return xValue0.Lerp(xValue1, fParametric);
}
// match: 0x00CFE0D0
template <>
Asura_Euler_3 Asura_Interpolator_Lerp<Asura_Euler_3>::Interpolate(const Asura_Euler_3 &xValue0, const Asura_Euler_3 &xValue1, const float fParametric)
{
    const float fOneMinusParam = 1.0f - fParametric;
    return xValue0 * fOneMinusParam + xValue1 * fParametric;
}


// match: 0x00CFE1F0
void Asura_Interpolator_WrappedEulerLerp::SetTargetWithAngularVelocity(const Asura_Euler_3 &xTarget, float fAngularVelocity)
{
    if (fAngularVelocity <= 0.0f) {
        SetTargetValue(xTarget, 0.0f);
    } else {
        Asura_Euler_3 xEulerDiff = xTarget - GetCurrentValue();
        xEulerDiff.y = Asura_Maths::RadiansToZeroCentredRange(xEulerDiff.y);
        const float fDuration = Asura_Maths::Sqrt(xEulerDiff.MagnitudeSquared()) / fAngularVelocity;
        SetTargetValue(xTarget, fDuration);
    }
}



// match: 0x00CFE330
Asura_Euler_3 Asura_Interpolator_WrappedEulerLerp::Interpolate(const Asura_Euler_3 &xValue0, const Asura_Euler_3 &xValue1, const float fParametric)
{
    Asura_Euler_3 xRet;
    xRet.x = Asura_Maths::Lerp(xValue0.x, xValue1.x, fParametric);
    float fTarget = xValue1.y;
    while (fTarget - xValue0.y < -Asura_Maths::Deg180) {
        fTarget = xValue1.y + Asura_Maths::Deg360;
    }
    while (fTarget - xValue0.y > Asura_Maths::Deg180) {
        fTarget = xValue1.y - Asura_Maths::Deg360;
    }
    xRet.y = Asura_Maths::RadiansToZeroCentredRange(Asura_Maths::Lerp(xValue0.y, fTarget, fParametric));
    xRet.z = Asura_Maths::Lerp(xValue0.z, xValue1.z, fParametric);
    return xRet;
}
















// match: 0x00CFE4F0
Asura_Quat Asura_Interpolator_Slerp::Interpolate(const Asura_Quat &xValue0, const Asura_Quat &xValue1, const float fParametric)
{
    Asura_Quat xReturnValue(xValue0);
    xReturnValue.Slerp(xValue1, fParametric);
    return xReturnValue;
}


// match: 0x00CFE5D0
Asura_Quat Asura_Interpolator_NLerp::Interpolate(const Asura_Quat &xValue0, const Asura_Quat &xValue1, const float fParametric)
{
    Asura_Quat xReturnValue;
    xReturnValue.NLerp(xValue0, xValue1, fParametric);
    return xReturnValue;
}


// match: 0x00CFE6A0
template <>
float Asura_Interpolator_RotateVector<Asura_Vector_3>::GetAngleBetweenVectors(const Asura_Vector_3 &xValue0, const Asura_Vector_3 &xValue1) const
{
    const float fDotProduct = xValue0 * xValue1;
    return Asura_Maths::ArcCosine(fDotProduct);
}
// match: 0x00CFE710
template <>
void Asura_Interpolator_RotateVector<Asura_Vector_3>::SetTargetValue(const Asura_Vector_3 &xTargetValue)
{
    m_xStartValue = m_xCurrentValue;
    m_xTargetValue = xTargetValue;
    m_xRotationQuat.RotationFromAToB(m_xStartValue, m_xTargetValue);
}

// match: 0x00CFE7A0
template <>
void Asura_Interpolator_RotateVector<Asura_Vector_3>::SetTargetValue(const Asura_Vector_3 &xTargetValue, float fDuration)
{
    m_fTimer = 0.0f;
    m_fDuration = fDuration;
    SetTargetValue(xTargetValue);
}
// match: 0x00CFE830
template <>
void Asura_Interpolator_RotateVector<Asura_Vector_3>::SetTargetWithAngularVelocity(const Asura_Vector_3 &xTarget, float fAngularVelocity)
{
    ASURA_ASSERT(fAngularVelocity > 0.f, "Need an angular velocity in order to rotate");
    float fDuration = 0.0f;
    if (fAngularVelocity > 0.0f) {
        const float fAngle = GetAngleBetweenVectors(xTarget, m_xCurrentValue);
        fDuration = fAngle / fAngularVelocity;
    }
    SetTargetValue(xTarget, fDuration);
}


// match: 0x00CFE960
template <>
void Asura_Interpolator_RotateVector<Asura_Vector_3>::SetTargetWithAngularVelocity(const Asura_Vector_3 &xTarget, float fMinAngle, float fMinAngVel, float fMaxAngle, float fMaxAngVel)
{
    const float fAngle = GetAngleBetweenVectors(xTarget, m_xCurrentValue);
    const float fScale = (Asura_Maths::Abs(fAngle) - fMinAngle) / (fMaxAngle - fMinAngle);
    const float fRotationParametric = Asura_Maths::ClampToRange<float>(fScale, 0.0f, 1.0f);
    const float fAngVel = Asura_Maths::Lerp(fMinAngVel, fMaxAngVel, fRotationParametric);
    SetTargetWithAngularVelocity(xTarget, fAngVel);
}

// match: 0x00CFEAB0
template <>
const Asura_Vector_3 &Asura_Interpolator_RotateVector<Asura_Vector_3>::Update()
{
    if (m_fDuration > 0.0f) {
        Asura_Quat xRotation;
        xRotation.Slerp(Asura_Maths::IdentityQuat, m_xRotationQuat, GetLambda());
        m_xCurrentValue = xRotation.RotateVector(m_xStartValue);
    } else {
        m_xCurrentValue = m_xTargetValue;
    }
    return m_xCurrentValue;
}





// match: 0x00CFEBD0
template <>
Asura_Matrix_3x3 Asura_Interpolator_RotateMatrix<Asura_Matrix_3x3>::Interpolate(const Asura_Matrix_3x3 &xValue0, const Asura_Matrix_3x3 &xValue1, const float fParametric)
{
    Asura_Quat xQuat0(xValue0);
    Asura_Quat xQuat1(xValue1);
    Asura_Quat xResultQuat = Asura_Interpolator_Slerp::Interpolate(xQuat0, xQuat1, fParametric);
    Asura_Matrix_3x3 xResult;
    xResultQuat.ToMatrix(xResult);
    return xResult;
}
