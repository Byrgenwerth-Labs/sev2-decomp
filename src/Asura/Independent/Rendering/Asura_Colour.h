#pragma once

#include "Core/Asura_Maths.h"

class Asura_RGBA {
public:
    Asura_RGBA();
    Asura_RGBA(const Asura_RGBA &xOther);
    Asura_RGBA(float fR, float fG, float fB, float fA);
    Asura_RGBA(unsigned int uRGB, unsigned int uAlpha);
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
    void Zero();
    void Set(float fR, float fG, float fB, float fA);
    void Clamp();
    float GetLuminance() const;
    void ClampLuminance(float fMaxLuminance);
    Asura_RGBA Lerp(const Asura_RGBA &xOther, float fValue) const;
    void Lerp(const Asura_RGBA &xA, const Asura_RGBA &xB, float fValue);

    // match: 0x00B7BA20
    // stop: SHARED REFERENT module-local helper copy (tool gap)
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
