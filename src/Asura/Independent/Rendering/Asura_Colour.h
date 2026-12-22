#pragma once

#include "Core/Asura_Maths.h"

class Asura_RGBA {
public:






















    // match: 0x00B6F9A0
    Asura_RGBA() { }
    // match: 0x00B7B8E0
    Asura_RGBA(const Asura_RGBA &xOther) { m_fR = xOther.m_fR; m_fG = xOther.m_fG; m_fB = xOther.m_fB; m_fA = xOther.m_fA; }
    // match: 0x00B7B790
    Asura_RGBA(float fR, float fG, float fB, float fA) { m_fR = fR; m_fG = fG; m_fB = fB; m_fA = fA; }
    // match: 0x00F8DEE0
    Asura_RGBA(unsigned int uRGB, unsigned int uAlpha) { FromUIntARGB((uAlpha << 24) | uRGB); }
    // match: 0x00B7B670
    Asura_RGBA(unsigned int uARGB) { FromUIntARGB(uARGB); }

    // match: 0x00B70450
    Asura_RGBA &operator=(const Asura_RGBA &xOther) { m_fR = xOther.m_fR; m_fG = xOther.m_fG; m_fB = xOther.m_fB; m_fA = xOther.m_fA; return *this; }



    // match: 0x00DB6910
    Asura_RGBA operator+(const Asura_RGBA &c) const {
        return Asura_RGBA(m_fR + c.m_fR, m_fG + c.m_fG, m_fB + c.m_fB, m_fA + c.m_fA);
    }
    // match: 0x00DB62C0
    Asura_RGBA operator-(const Asura_RGBA &c) const {
        return Asura_RGBA(m_fR - c.m_fR, m_fG - c.m_fG, m_fB - c.m_fB, m_fA - c.m_fA);
    }
    // match: 0x00B7B6D0
    Asura_RGBA operator*(float fScale) const { return Asura_RGBA(m_fR * fScale, m_fG * fScale, m_fB * fScale, m_fA * fScale); }


    // match: 0x00B7B810
    Asura_RGBA operator+=(const Asura_RGBA &xOther) { m_fR += xOther.m_fR; m_fG += xOther.m_fG; m_fB += xOther.m_fB; m_fA += xOther.m_fA; return *this; }
    Asura_RGBA operator-=(const Asura_RGBA &);







    // match: 0x00B7B960
    Asura_RGBA operator*=(float fScale) { m_fR *= fScale; m_fG *= fScale; m_fB *= fScale; m_fA *= fScale; return *this; }



    // match: 0x00DBD4D0
    bool operator==(const Asura_RGBA &c) const {
        return m_fR == c.m_fR && m_fG == c.m_fG && m_fB == c.m_fB && m_fA == c.m_fA;
    }
    // match: 0x00DBD590
    bool operator!=(const Asura_RGBA &c) const {
        return m_fR != c.m_fR || m_fG != c.m_fG || m_fB != c.m_fB || m_fA != c.m_fA;
    }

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
    // match: 0x011EB0B0
    float GetLuminance() const
    {
        return 0.3f * m_fR + 0.59f * m_fG + 0.11f * m_fB;
    }
    // match: 0x011EAF90
    void ClampLuminance(float fMaxLuminance)
    {
        ASURA_ASSERT(fMaxLuminance > 0.0f, "Luminance can't be -ve");

        const float fLum = GetLuminance();

        if (fLum > fMaxLuminance)
        {
            const float fScale = fMaxLuminance / fLum;

            m_fR *= fScale;
            m_fG *= fScale;
            m_fB *= fScale;
        }
    }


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
    // match: 0x00B7BD20
    Asura_RGBA &FromUIntARGB(unsigned int uARGB) { m_fB = static_cast<int>(uARGB & 0xff) / 255.0f; uARGB >>= 8; m_fG = static_cast<int>(uARGB & 0xff) / 255.0f; uARGB >>= 8; m_fR = static_cast<int>(uARGB & 0xff) / 255.0f; uARGB >>= 8; m_fA = static_cast<int>(uARGB & 0xff) / 255.0f; return *this; }








    // match: 0x00FA6810
    Asura_RGBA &FromUIntRGBA(unsigned int uRGBA) {
        m_fA = static_cast<int>(uRGBA & 0xff) / 255.0f;
        uRGBA >>= 8;
        m_fB = static_cast<int>(uRGBA & 0xff) / 255.0f;
        uRGBA >>= 8;
        m_fG = static_cast<int>(uRGBA & 0xff) / 255.0f;
        uRGBA >>= 8;
        m_fR = static_cast<int>(uRGBA & 0xff) / 255.0f;
        return *this;
    }
    unsigned int ToUIntABGR(bool) const;
    unsigned int ToUIntRGBA(bool bClamp) const;

    float m_fR;
    float m_fG;
    float m_fB;
    float m_fA;
};
// match: 0x00FD3D40
inline unsigned int Asura_RGBA::ToUIntRGBA(bool bClamp) const
{
    unsigned int uColour;

    if (bClamp)
    {
        uColour = Asura_Maths::FloatToInt(Asura_Maths::ClampToRange(m_fR, 0.0f, 1.0f) * 255.0f); uColour <<= 8;
        uColour += Asura_Maths::FloatToInt(Asura_Maths::ClampToRange(m_fG, 0.0f, 1.0f) * 255.0f); uColour <<= 8;
        uColour += Asura_Maths::FloatToInt(Asura_Maths::ClampToRange(m_fB, 0.0f, 1.0f) * 255.0f); uColour <<= 8;
        uColour += Asura_Maths::FloatToInt(Asura_Maths::ClampToRange(m_fA, 0.0f, 1.0f) * 255.0f);
    }
    else
    {
        uColour = Asura_Maths::FloatToInt(m_fR * 255.0f); uColour <<= 8;
        uColour += Asura_Maths::FloatToInt(m_fG * 255.0f); uColour <<= 8;
        uColour += Asura_Maths::FloatToInt(m_fB * 255.0f); uColour <<= 8;
        uColour += Asura_Maths::FloatToInt(m_fA * 255.0f);
    }

    return uColour;
}
