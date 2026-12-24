#pragma once

#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Rendering/asura_colour.h"
class Asura_Interpolate {
public:
    enum CURVE_TYPE {
        CURVE_NONE = 0,
        CURVE_SMOOTH_START = 1,
        CURVE_SMOOTH_END = 2,
        CURVE_HERMITE_BLEND = 3,
        NUM_CURVE_TYPES = 4,
    };
    static float GetCurveValue(float fInput, CURVE_TYPE eCurveType);
    static float GetInverseCurveValue(float fInput, CURVE_TYPE eCurveType);
    static const char *s_aszCurveTypeStrings[NUM_CURVE_TYPES];
};




























// vtable: 0x01A107D0
// vtable: 0x01954554
// vtable: 0x019CB330
// vtable: 0x019ADE6C
template <typename T>
class Asura_Interpolator {
public:
    // match: 0x01333A40
    Asura_Interpolator(const T &xInitialValue)
        : m_xStartValue(xInitialValue)
        , m_xTargetValue(xInitialValue)
        , m_xCurrentValue(xInitialValue)
        , m_fTimer(0.0f)
        , m_fDuration(0.0f)
        , m_eParametricCurve(Asura_Interpolate::CURVE_NONE)
    { }
    // match: 0x01333B10
    virtual ~Asura_Interpolator() { } // RULE-EXCEPTION: R13, class template virtual destructor present in PDB instantiations Asura_Interpolator<T>

    virtual void SetValues(const T &xStartValue, const T &xTargetValue, float fDuration);
    virtual void SetValues(const T &xStartValue, const T &xTargetValue);
    virtual void SetTargetValue(const T &xTargetValue, float fDuration);

    // match: 0x01333B50
    virtual void SetTargetValue(const T &xTargetValue) { m_xTargetValue = xTargetValue; }

    // match: 0x00E4ECB0
    void SetCurve(Asura_Interpolate::CURVE_TYPE eCurveType) { m_eParametricCurve = eCurveType; }


    virtual T UpdateTimer(bool bUnscaled);
    virtual T UpdateTimer(float fTimeStep);
    virtual T UpdateParametric(float fParametric);



    // match: 0x00CFEDC0
    const T &GetCurrentValue() const { return m_xCurrentValue; }
    const T &GetTargetValue() const { return m_xTargetValue; } // match: 0x0147A530
    const T &GetStartValue() const { return m_xStartValue; }
    float GetTimeElapsed() const { return m_fTimer; }
    float GetTimeRemaining() const { return m_fDuration - m_fTimer; }
    float GetLambda() const;
    bool HasFinished() const { return m_fTimer >= m_fDuration; }

protected:
    virtual const T &Update();
    virtual T InterpolateInternal() const = 0;

    T m_xStartValue;
    T m_xTargetValue;
    T m_xCurrentValue;
    float m_fTimer;
    float m_fDuration;
    Asura_Interpolate::CURVE_TYPE m_eParametricCurve;
};



// match: 0x01334040
template <typename T>
inline float Asura_Interpolator<T>::GetLambda() const
{
    if (m_fDuration > 0.0f) {

        return Asura_Interpolate::GetCurveValue(m_fTimer / m_fDuration, m_eParametricCurve);
    }
    return 1.0f;
}
// match: 0x01333CB0
template <typename T>
inline void Asura_Interpolator<T>::SetValues(const T &xStartValue, const T &xTargetValue, float fDuration)
{
    SetTargetValue(xTargetValue, fDuration);
    m_xStartValue = xStartValue;
}
// match: 0x01333C20
template <typename T>
inline void Asura_Interpolator<T>::SetValues(const T &xStartValue, const T &xTargetValue)
{
    SetTargetValue(xTargetValue);
    m_xStartValue = xStartValue;
}
// match: 0x01333D40
template <typename T>
inline void Asura_Interpolator<T>::SetTargetValue(const T &xTargetValue, float fDuration)
{
    m_xTargetValue = xTargetValue;
    m_xStartValue = m_xCurrentValue;
    m_fTimer = 0.0f;
    m_fDuration = fDuration;
    if (fDuration <= 0.0f) {

        m_xCurrentValue = xTargetValue;
    }
}
// match: 0x01333EF0
template <typename T>
inline T Asura_Interpolator<T>::UpdateTimer(bool bUnscaled)
{
    const float fTimeStep = bUnscaled ? Asura_Timers::GetFrameTime() : Asura_Timers::GetGameTimeSlice();
    return UpdateTimer(fTimeStep);
}
// match: 0x01333E10
template <typename T>
inline T Asura_Interpolator<T>::UpdateTimer(float fTimeStep)
{
    if (m_fDuration > 0.0f) {

        m_fTimer += fTimeStep;
        if (m_fTimer > m_fDuration) {

            m_fTimer = m_fDuration = 0.0f;
        }
    }
    return Update();
}
// match: 0x01333FA0
template <typename T>
inline T Asura_Interpolator<T>::UpdateParametric(float fParametric)
{
    m_fDuration = 1.0f;
    m_fTimer = fParametric;
    return Update();
}
// match: 0x013340D0
template <typename T>
inline const T &Asura_Interpolator<T>::Update()
{
    if (m_fDuration > 0.0f) {

        m_xCurrentValue = InterpolateInternal();
    }
    else {

        m_xCurrentValue = m_xTargetValue;
    }
    return m_xCurrentValue;
}

// vtable: 0x01A107A0
template <typename T>
class Asura_Interpolator_Lerp : public Asura_Interpolator<T> {
    typedef Asura_Interpolator<T> PARENT;
public:
    // match: 0x017C5000
    Asura_Interpolator_Lerp(const T &xInitialValue) : PARENT(xInitialValue) { }
    static T Interpolate(const T &xValue0, const T &xValue1, const float fParametric);
    // match: 0x00D341D0
    static T Interpolate(const T &xValue0, const T &xValue1, const float fParametric, Asura_Interpolate::CURVE_TYPE eCurveType)
    {
        return Interpolate(xValue0, xValue1, Asura_Interpolate::GetCurveValue(fParametric, eCurveType));
    }
protected:
    // match: 0x017C5070
    virtual T InterpolateInternal() const {
        return Interpolate(this->m_xStartValue, this->m_xTargetValue, this->GetLambda());
    }
};

// vtable: 0x019ADE30
class Asura_Interpolator_WrappedEulerLerp : public Asura_Interpolator<Asura_Euler_3> {
    typedef Asura_Interpolator<Asura_Euler_3> PARENT;
public:
    // match: 0x01331730
    Asura_Interpolator_WrappedEulerLerp(const Asura_Euler_3 &xInitialValue) : PARENT(xInitialValue) { }
    void SetTargetWithAngularVelocity(const Asura_Euler_3 &xTarget, float fAngularVelocity);
    static Asura_Euler_3 Interpolate(const Asura_Euler_3 &xValue0, const Asura_Euler_3 &xValue1, const float fParametric);
    static Asura_Euler_3 Interpolate(const Asura_Euler_3 &xValue0, const Asura_Euler_3 &xValue1, const float fParametric, Asura_Interpolate::CURVE_TYPE eCurveType);




protected:
    // match: 0x013317A0
    virtual Asura_Euler_3 InterpolateInternal() const { return Interpolate(m_xStartValue, m_xTargetValue, GetLambda()); }
};

// vtable: 0x019540F0
class Asura_Interpolator_Slerp : public Asura_Interpolator<Asura_Quat> {
    typedef Asura_Interpolator<Asura_Quat> PARENT;
public:
    // match: 0x00E4C980
    Asura_Interpolator_Slerp(const Asura_Quat &xInitialValue) : PARENT(xInitialValue) { }
    static Asura_Quat Interpolate(const Asura_Quat &xValue0, const Asura_Quat &xValue1, const float fParametric);
    static Asura_Quat Interpolate(const Asura_Quat &xValue0, const Asura_Quat &xValue1, const float fParametric, Asura_Interpolate::CURVE_TYPE eCurveType);
protected:


    // match: 0x00E4C9F0
    virtual Asura_Quat InterpolateInternal() const
    {
        return Interpolate(m_xStartValue, m_xTargetValue, GetLambda());
    }
};

class Asura_Interpolator_NLerp : public Asura_Interpolator<Asura_Quat> {
    typedef Asura_Interpolator<Asura_Quat> PARENT;
public:
    Asura_Interpolator_NLerp(const Asura_Quat &xInitialValue) : PARENT(xInitialValue) { }
    static Asura_Quat Interpolate(const Asura_Quat &xValue0, const Asura_Quat &xValue1, const float fParametric);
    static Asura_Quat Interpolate(const Asura_Quat &xValue0, const Asura_Quat &xValue1, const float fParametric, Asura_Interpolate::CURVE_TYPE eCurveType);
protected:
    virtual Asura_Quat InterpolateInternal() const
    {
        return Interpolate(m_xStartValue, m_xTargetValue, GetLambda());
    }
};






// vtable: 0x019CB300
template <typename T>
class Asura_Interpolator_RotateVector : public Asura_Interpolator<T> {
    typedef Asura_Interpolator<T> PARENT;
public:
    Asura_Interpolator_RotateVector(const T &xInitialValue) : PARENT(xInitialValue), m_xRotationQuat(Asura_Maths::IdentityQuat) { } // match: 0x0147A350
    virtual void SetTargetValue(const T &xTargetValue, float fDuration);
    virtual void SetTargetValue(const T &xTargetValue);
    void SetTargetWithAngularVelocity(const T &xTarget, float fAngularVelocity);
    void SetTargetWithAngularVelocity(const T &xTarget, float fMinAngle, float fMinAngVel, float fMaxAngle, float fMaxAngVel);
protected:
    virtual const T &Update();
    float GetAngleBetweenVectors(const T &xValue0, const T &xValue1) const;









    // match: 0x0147A3F0
    virtual T InterpolateInternal() const { return this->m_xCurrentValue; }
    Asura_Quat m_xRotationQuat;
};





template <typename T>
class Asura_Interpolator_RotateMatrix : public Asura_Interpolator<T> {
    typedef Asura_Interpolator<T> PARENT;
public:
    Asura_Interpolator_RotateMatrix(const T &xInitialValue) : PARENT(xInitialValue) { }
    static T Interpolate(const T &xValue0, const T &xValue1, const float fParametric);
    // match: 0x00D34250
    static T Interpolate(const T &xValue0, const T &xValue1, const float fParametric, Asura_Interpolate::CURVE_TYPE eCurveType)
    {
        return Interpolate(xValue0, xValue1, Asura_Interpolate::GetCurveValue(fParametric, eCurveType));
    }
protected:
    virtual T InterpolateInternal() const
    {
        return Interpolate(this->m_xStartValue, this->m_xTargetValue, this->GetLambda());
    }
};
