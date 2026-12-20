#pragma once

#include "Core/Asura_Timers.h"

template <typename T>
class Sniper2_Interpolator {
public:
    Sniper2_Interpolator(const T &xInitialValue, float fInitialTime);
    Sniper2_Interpolator();
    // RULE-EXCEPTION: R13, template destructor ~Sniper2_Interpolator<T> is named with template arguments in the PDB
    virtual ~Sniper2_Interpolator() { }

    void Update(const T &xNewValue, float fTime);
    void GetCurrent(T &xOutValue) const;
    void Reset(const T &xNewValue, float fTime);
    virtual void Interpolate(const T &xFromVal, const T &xToVal, const float fFromTime, const float fToTime, const float fCurrentTime, T &xOutVal) const;

private:
    T m_axValues[2];
    float m_afTimes[2];
    T m_xCurrentValue;
    unsigned int m_uFrameStamp;
    unsigned int m_uNextSlot;
};

class Sniper2_Angle_Interpolator : public Sniper2_Interpolator<float> {
public:
    typedef Sniper2_Interpolator<float> PARENT;

    Sniper2_Angle_Interpolator(const float &xInitialValue, float fInitialTime);
    Sniper2_Angle_Interpolator();
    virtual ~Sniper2_Angle_Interpolator();
    virtual void Interpolate(const float &xFromVal, const float &xToVal, const float fFromTime, const float fToTime, const float fCurrentTime, float &xOutVal) const;
};

// vtable: 0x019D59D4
class Sniper2_Direction_Interpolator : public Sniper2_Interpolator<Asura_AVector3> {
public:
    typedef Sniper2_Interpolator<Asura_AVector3> PARENT;

    Sniper2_Direction_Interpolator(const Asura_AVector3 &xInitialValue, float fInitialTime);
    Sniper2_Direction_Interpolator() { }
    virtual ~Sniper2_Direction_Interpolator() { }
    virtual void Interpolate(const Asura_AVector3 &xFromVal, const Asura_AVector3 &xToVal, const float fFromTime, const float fToTime, const float fCurrentTime, Asura_AVector3 &xOutVal) const;
};
