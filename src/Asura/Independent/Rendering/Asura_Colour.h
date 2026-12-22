#pragma once

#include "Core/Asura_Maths.h"

class Asura_RGBA {
public:
    Asura_RGBA();
    Asura_RGBA(const Asura_RGBA &xOther);
    Asura_RGBA(float fR, float fG, float fB, float fA);
    // match: 0x00F8DEE0
    Asura_RGBA(unsigned int uRGB, unsigned int uAlpha) { FromUIntARGB((uAlpha << 24) | uRGB); }
    Asura_RGBA(unsigned int uARGB);

    Asura_RGBA &operator=(const Asura_RGBA &xOther);
    Asura_RGBA operator+(const Asura_RGBA &c) const;
    Asura_RGBA operator-(const Asura_RGBA &c) const;
    Asura_RGBA operator*(float fScale) const;
    Asura_RGBA operator+=(const Asura_RGBA &xOther);
    Asura_RGBA operator-=(const Asura_RGBA &);
    Asura_RGBA operator*=(float fScale);
    bool operator==(const Asura_RGBA &c) const;
    bool operator!=(const Asura_RGBA &c) const;
    // match: 0x00F89F30
    void Zero() { m_fR = m_fG = m_fB = m_fA = 0.0f; }
    // match: 0x00D66600
    // Asura_RGBA::Set
    void Set(float fR, float fG, float fB, float fA)
    {
        m_fR = fR, m_fG = fG, m_fB = fB, m_fA = fA;
    }
    // match: 0x0101F030
    void Clamp()
    {
        m_fR = Asura_Maths::ClampToRange(m_fR, 0.0f, 1.0f);
        m_fG = Asura_Maths::ClampToRange(m_fG, 0.0f, 1.0f);
        m_fB = Asura_Maths::ClampToRange(m_fB, 0.0f, 1.0f);
        m_fA = Asura_Maths::ClampToRange(m_fA, 0.0f, 1.0f);
    }
    float GetLuminance() const;
    void ClampLuminance(float fMaxLuminance);
    // match: 0x00CFDFA0
    Asura_RGBA Lerp(const Asura_RGBA &xOther, float fValue) const
    {
        return Asura_RGBA((1.0f - fValue) * m_fR + xOther.m_fR * fValue, (1.0f - fValue) * m_fG + xOther.m_fG * fValue, (1.0f - fValue) * m_fB + xOther.m_fB * fValue, (1.0f - fValue) * m_fA + xOther.m_fA * fValue);
    }
    // match: 0x00D663F0
    // Asura_RGBA::Lerp
    void Lerp(const Asura_RGBA &xA, const Asura_RGBA &xB, float fValue)
    {
        m_fR = (xB.m_fR - xA.m_fR) * fValue + xA.m_fR;
        m_fG = (xB.m_fG - xA.m_fG) * fValue + xA.m_fG;
        m_fB = (xB.m_fB - xA.m_fB) * fValue + xA.m_fB;
        m_fA = (xB.m_fA - xA.m_fA) * fValue + xA.m_fA;
    }


    // match: 0x00B7BA20
    // Asura_RGBA::ToUIntARGB
    unsigned int ToUIntARGB(bool bClamp) const
    {
        unsigned int uColour;
        if (bClamp) {
            uColour = Asura_Maths::FloatToInt(Asura_Maths::ClampToRange(m_fA, 0.0f, 1.0f) * 255.0f);
            uColour <<= 8;
            uColour += Asura_Maths::FloatToInt(Asura_Maths::ClampToRange(m_fR, 0.0f, 1.0f) * 255.0f);
            uColour <<= 8;
            uColour += Asura_Maths::FloatToInt(Asura_Maths::ClampToRange(m_fG, 0.0f, 1.0f) * 255.0f);
            uColour <<= 8;
            uColour += Asura_Maths::FloatToInt(Asura_Maths::ClampToRange(m_fB, 0.0f, 1.0f) * 255.0f);
        } else {
            uColour = Asura_Maths::FloatToInt(m_fA * 255.0f);
            uColour <<= 8;
            uColour += Asura_Maths::FloatToInt(m_fR * 255.0f);
            uColour <<= 8;
            uColour += Asura_Maths::FloatToInt(m_fG * 255.0f);
            uColour <<= 8;
            uColour += Asura_Maths::FloatToInt(m_fB * 255.0f);
        }
        return uColour;
    }

    Asura_RGBA &FromUIntARGB(unsigned int uARGB);
    Asura_RGBA &FromUIntRGBA(unsigned int uRGBA);
    unsigned int ToUIntABGR(bool) const;
    unsigned int ToUIntRGBA(bool bClamp) const;

    float m_fR;
    float m_fG;
    float m_fB;
    float m_fA;
};

// match: 0x00DBD4D0
inline bool Asura_RGBA::operator==(const Asura_RGBA &c) const
{
    return m_fR == c.m_fR && m_fG == c.m_fG && m_fB == c.m_fB && m_fA == c.m_fA;
}

// match: 0x00DBD590
inline bool Asura_RGBA::operator!=(const Asura_RGBA &c) const
{
    return m_fR != c.m_fR || m_fG != c.m_fG || m_fB != c.m_fB || m_fA != c.m_fA;
}

// match: 0x00DB6910
inline Asura_RGBA Asura_RGBA::operator+(const Asura_RGBA &c) const
{
    return Asura_RGBA(m_fR + c.m_fR, m_fG + c.m_fG, m_fB + c.m_fB, m_fA + c.m_fA);
}

// match: 0x00DB62C0
inline Asura_RGBA Asura_RGBA::operator-(const Asura_RGBA &c) const
{
    return Asura_RGBA(m_fR - c.m_fR, m_fG - c.m_fG, m_fB - c.m_fB, m_fA - c.m_fA);
}
