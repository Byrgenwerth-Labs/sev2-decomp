#pragma once

#include "Core/Asura_BitPacker.h"

































class Asura_CompressedFloat {
public:
    // match: 0x011D8BE0
    Asura_CompressedFloat(float fMin, float fMax, unsigned int uNumBits)
        : m_uData(0), m_fMin(fMin), m_fMax(fMax), m_uNumBits(uNumBits)
    {}
    // match: 0x011D8F80
    float GetMin() const { return m_fMin; }
    // match: 0x011D8FC0
    float GetMax() const { return m_fMax; }
    // match: 0x011D8CD0
    unsigned int GetNumberOfBits() const { return m_uNumBits; }
    // match: 0x011D9000
    unsigned int GetNumBins() const { return 1u << GetNumberOfBits(); }
    // match: 0x011D8C60
    void Pack(Asura_BitPacker &xBitPacker) const
    {
        xBitPacker.Pack(m_uData, GetNumberOfBits());
    }
    // match: 0x011D95D0
    void Unpack(Asura_BitUnpacker &xUnpacker)
    {
        m_uData = xUnpacker.Unpack(GetNumberOfBits());
    }

    void FromFloat(float fValue, bool bAssertIfOutOfRange);
    void ToFloat(float &fValue) const;
private:
    unsigned int m_uData;
    float m_fMin;
    float m_fMax;
    unsigned int m_uNumBits;
};



// match: 0x011D8D10
inline void Asura_CompressedFloat::FromFloat(float fValue, bool bAssertIfOutOfRange)
{
    const unsigned int uNumBins = GetNumBins();
    const float fRange = GetMax() - GetMin();

    ASURA_ASSERT(uNumBins>2, "Asura_CompressedFloat: Too few bins!");
    ASURA_ASSERT(fRange>0.0f, "Asura_CompressedFloat: Range must be positive!");

    ASURA_ASSERT((fValue>=GetMin() && fValue<=GetMax()) || !bAssertIfOutOfRange, "Asura_CompressedFloat: Float out of range!");

    if (fValue <= GetMin()) {

        m_uData = 0;
    }
    else if (fValue >= GetMax()) {

        m_uData = uNumBins - 1;
    }
    else {

        const float fFraction = (fValue - GetMin()) / fRange;
        m_uData = Asura_Maths::FloatToInt_Chop(fFraction * (uNumBins - 2) + 1.0f);
    }
}
// match: 0x011D9640
inline void Asura_CompressedFloat::ToFloat(float &fValue) const
{
    const unsigned int uNumBins = GetNumBins();
    const float fRange = GetMax() - GetMin();

    ASURA_ASSERT(m_uData<uNumBins, "Asura_CompressedFloat: Invalid bin number!");

    if (m_uData == 0) {

        fValue = GetMin();
    }
    else if (m_uData >= uNumBins - 1) {

        fValue = GetMax();
    }
    else {

        const float fFraction = (m_uData - 0.5f) / (uNumBins - 2);
        fValue = fFraction * fRange + GetMin();
    }
}
