#pragma once

#include "Core/Asura_Timers.h"
// vtable: 0x019D5B1C
template <typename T>
class Sniper2_Interpolator {
public:
    Sniper2_Interpolator(const T &xInitialValue, float fInitialTime);
    Sniper2_Interpolator();





















    // RULE-EXCEPTION: R13, template destructor ~Sniper2_Interpolator<T> is named with template arguments in the PDB
    // match: 0x014DD280
    virtual ~Sniper2_Interpolator() { }

    void Update(const T &xNewValue, float fTime);
    void GetCurrent(T &xOutValue) const;
    void Reset(const T &xNewValue, float fTime);
    virtual void Interpolate(const T &xFromVal, const T &xToVal, const float fFromTime, const float fToTime, const float fCurrentTime, T &xOutVal) const;

private:
    T m_axValues[2];
    float m_afTimes[2];
    mutable T m_xCurrentValue; // mutable: the const GetCurrent writes it
    mutable unsigned int m_uFrameStamp; // mutable: the const GetCurrent writes it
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
    // match: 0x014D80E0
    Sniper2_Direction_Interpolator() { }
    // match: 0x014D81B0
    virtual ~Sniper2_Direction_Interpolator() { }
    virtual void Interpolate(const Asura_AVector3 &xFromVal, const Asura_AVector3 &xToVal, const float fFromTime, const float fToTime, const float fCurrentTime, Asura_AVector3 &xOutVal) const;
};





// match: 0x01576010
template <typename T>
Sniper2_Interpolator<T>::Sniper2_Interpolator(const T &xInitialValue, float fInitialTime) : m_xCurrentValue(xInitialValue), m_uFrameStamp(0), m_uNextSlot(1)

{
    m_afTimes[0] = fInitialTime < 0.0f ? Asura_Timers::GetServerAbsoluteTime() : fInitialTime;
    m_axValues[0] = xInitialValue;
    for (unsigned int uItr = 1; uItr < 2; ++uItr) {

        m_afTimes[uItr] = -1.0f;
    }
}

// match: 0x014DD500
template <typename T>
Sniper2_Interpolator<T>::Sniper2_Interpolator()
    : m_uFrameStamp(0), m_uNextSlot(0)
{
    for (unsigned int uItr = 0; uItr < 2; uItr++)
    {
        m_afTimes[uItr] = -1.0f;
    }
}
// match: 0x014DD5D0
template <typename T>
void Sniper2_Interpolator<T>::Update(const T &xNewValue, float fTime)
{
    if (fTime < 0.0f) {

        fTime = Asura_Timers::GetServerAbsoluteTime();
    }
    unsigned int uPrevSlot = m_uNextSlot - 1;
    if (uPrevSlot >= 2) {

        uPrevSlot = 1;
    }

    if (fTime > m_afTimes[uPrevSlot]) {

        m_afTimes[m_uNextSlot] = fTime;
        m_axValues[m_uNextSlot] = xNewValue;

        if (++m_uNextSlot == 2) {

            m_uNextSlot = 0;
        }
    }
}
// match: 0x014DD6D0
template <typename T>
void Sniper2_Interpolator<T>::GetCurrent(T &xOutValue) const
{
    if (m_uFrameStamp != Asura_Timers::GetFrameNumber()) {

        m_uFrameStamp = Asura_Timers::GetFrameNumber();
        const float fTime = Asura_Timers::GetServerAbsoluteTime();
        unsigned int uPrevSlot = m_uNextSlot - 1;
        if (uPrevSlot >= 2) {

            uPrevSlot = 1;
        }

        ASURA_ASSERT(m_afTimes[ uPrevSlot ] > 0.0f, "No data in interpolator");
        if (m_afTimes[uPrevSlot] > 0.0f) {

            bool bDone = false;
            for (unsigned int uItr = m_uNextSlot; uItr != uPrevSlot && !bDone; ) {

                if (m_afTimes[uItr] > 0.0f && m_afTimes[uItr] > fTime - 5.0f) {

                    Interpolate(m_axValues[uItr], m_axValues[uPrevSlot], m_afTimes[uItr], m_afTimes[uPrevSlot], fTime, m_xCurrentValue);
                    bDone = true;
                }

                if (++uItr == 2) {

                    uItr = 0;
                }
            }

            if (!bDone) {


                m_xCurrentValue = m_axValues[uPrevSlot];
            }
        }
    }
    xOutValue = m_xCurrentValue;
}
// match: 0x014DD930
template <typename T>
void Sniper2_Interpolator<T>::Reset(const T &xNewValue, float fTime)
{
    m_xCurrentValue = xNewValue;
    m_axValues[0] = xNewValue;
    m_afTimes[0] = fTime < 0.0f ? Asura_Timers::GetServerAbsoluteTime() : fTime;
    for (unsigned int uItr = 1; uItr < 2; uItr++) {

        m_afTimes[uItr] = -1.0f;
    }
    m_uNextSlot = 1;
}
// match: 0x014DDA30
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
template <typename T>
void Sniper2_Interpolator<T>::Interpolate(const T &xFromVal, const T &xToVal, const float fFromTime, const float fToTime, const float fCurrentTime, T &xOutVal) const {
    float fParametric = Asura_Maths::ClampToRange<float>((fCurrentTime - fToTime) / (fToTime - fFromTime), 0.0f, 1.0f);
    xOutVal = xFromVal * (1.0f - fParametric);
    xOutVal = xOutVal + xToVal * fParametric;
}
