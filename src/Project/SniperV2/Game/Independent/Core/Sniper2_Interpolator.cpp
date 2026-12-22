#include "Core/Sniper2_Interpolator.h"













// match: 0x014FC940
void Sniper2_Angle_Interpolator::Interpolate(const float &xFromVal, const float &xToVal, const float fFromTime, const float fToTime, const float fCurrentTime, float &xOutVal) const
{
    const float fDiff = xToVal - xFromVal;
    float fTo = xToVal;
    if (fDiff < -Pi)
    {
        fTo += 2.0f * Pi;
    }
    else if (fDiff > Pi)
    {
        fTo -= 2.0f * Pi;
    }
    float fParametric = Asura_Maths::ClampToRange<float>((fCurrentTime - fToTime) / (fToTime - fFromTime), 0.0f, 1.0f);
    xOutVal = (1.0f - fParametric) * xFromVal;
    xOutVal += fTo * fParametric;
}
// match: 0x014FCAE0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Direction_Interpolator::Interpolate(const Asura_AVector3 &xFromVal, const Asura_AVector3 &xToVal, const float fFromTime, const float fToTime, const float fCurrentTime, Asura_AVector3 &xOutVal) const
{
    Asura_AVector3 xRet;
    Asura_Quat xRot;
    Asura_AVector3 xAxis;
    xRot.RotationFromAToB(xFromVal, xToVal);
    float fAngle = xRot.ToRotation(xAxis);
    fAngle *= Asura_Maths::ClampToRange<float>((fCurrentTime - fToTime) / (fToTime - fFromTime), 0.0f, 1.0f);
    xRot.FromRotation(fAngle, xAxis);
    xOutVal = xRot.RotateVector(xFromVal);
}
