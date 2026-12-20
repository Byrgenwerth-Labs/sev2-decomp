#pragma once

#include "Core/Asura_Maths.h"

class Asura_CompressedVector3_Base {
    friend class Asura_Chunk_Stream;
protected:
    unsigned int m_uCompressedData;
};













































// guess: template parameters inferred from shifts, scaling and clamping in the four instantiations.
template <unsigned int uBitsX, unsigned int uBitsY, unsigned int uBitsZ,
          unsigned int uOffsetX, unsigned int uOffsetY, unsigned int uOffsetZ,
          unsigned int uRangeX, unsigned int uRangeY, unsigned int uRangeZ,
          bool bSigned, bool bClamp>
class Asura_CompressedVector3 : public Asura_CompressedVector3_Base {
public:
    Asura_CompressedVector3();
    Asura_CompressedVector3(unsigned int);

    // match: 0x01365B60
    Asura_CompressedVector3(const float fX, const float fY, const float fZ)
    {

        Compress(fX, fY, fZ);
    }

    Asura_CompressedVector3(const Asura_Vector_3 &);
    Asura_CompressedVector3(const Asura_AVector3 &);
    Asura_CompressedVector3(const Asura_CompressedVector3 &);

    Asura_CompressedVector3 &operator=(const Asura_Vector_3 &);
    Asura_CompressedVector3 &operator=(const Asura_AVector3 &);
    Asura_CompressedVector3 &operator=(const Asura_CompressedVector3 &);

























    // match: 0x01365BD0
    void Extract(float &fX, float &fY, float &fZ) const
    {
        const float fCompressionScaleX = static_cast<float>((1u << (uBitsX - bSigned)) - 1);
        const float fCompressionScaleY = static_cast<float>((1u << (uBitsY - bSigned)) - 1);
        const float fCompressionScaleZ = static_cast<float>((1u << (uBitsZ - bSigned)) - 1);

        if (bSigned) {

            fX = uRangeX * (static_cast<float>(static_cast<int>(m_uCompressedData << (32 - uOffsetX - uBitsX)) >> (32 - uBitsX)) * (1.0f / fCompressionScaleX));
            fY = uRangeY * (static_cast<float>(static_cast<int>(m_uCompressedData << (32 - uOffsetY - uBitsY)) >> (32 - uBitsY)) * (1.0f / fCompressionScaleY));
            fZ = uRangeZ * (static_cast<float>(static_cast<int>(m_uCompressedData << (32 - uOffsetZ - uBitsZ)) >> (32 - uBitsZ)) * (1.0f / fCompressionScaleZ));

        } else {

            fX = uRangeX * (static_cast<float>((m_uCompressedData << (32 - uOffsetX - uBitsX)) >> (32 - uBitsX)) * (1.0f / fCompressionScaleX));
            fY = uRangeY * (static_cast<float>((m_uCompressedData << (32 - uOffsetY - uBitsY)) >> (32 - uBitsY)) * (1.0f / fCompressionScaleY));
            fZ = uRangeZ * (static_cast<float>((m_uCompressedData << (32 - uOffsetZ - uBitsZ)) >> (32 - uBitsZ)) * (1.0f / fCompressionScaleZ));
        }
    }

    void Extract(Asura_Vector_3 &) const;
    void Extract(Asura_AVector3 &) const;











    // match: 0x01365DB0
    unsigned int GetCompressedData() const
    {
        return m_uCompressedData;
    }

protected:
    // match: 0x013665B0
    void Compress(float fX, float fY, float fZ)
    {
        fX *= 1.0f / uRangeX;
        fY *= 1.0f / uRangeY;
        fZ *= 1.0f / uRangeZ;

        if (bClamp) {

            if (bSigned) {

                fX = Asura_Maths::ClampToRange(fX, -1.0f, 1.0f);
                fY = Asura_Maths::ClampToRange(fY, -1.0f, 1.0f);
                fZ = Asura_Maths::ClampToRange(fZ, -1.0f, 1.0f);

            } else {

                fX = Asura_Maths::ClampToRange(fX, 0.0f, 1.0f);
                fY = Asura_Maths::ClampToRange(fY, 0.0f, 1.0f);
                fZ = Asura_Maths::ClampToRange(fZ, 0.0f, 1.0f);
            }
        }

        const unsigned int uMaskX = (1u << uBitsX) - 1;
        const unsigned int uMaskY = (1u << uBitsY) - 1;
        const unsigned int uMaskZ = (1u << uBitsZ) - 1;

        const float fCompressionScaleX = static_cast<float>((1u << (uBitsX - bSigned)) - 1);
        const float fCompressionScaleY = static_cast<float>((1u << (uBitsY - bSigned)) - 1);
        const float fCompressionScaleZ = static_cast<float>((1u << (uBitsZ - bSigned)) - 1);

        const unsigned int uCompressedX = Asura_Maths::FloatToInt_Near(fX * fCompressionScaleX) & uMaskX;
        const unsigned int uCompressedY = Asura_Maths::FloatToInt_Near(fY * fCompressionScaleY) & uMaskY;
        const unsigned int uCompressedZ = Asura_Maths::FloatToInt_Near(fZ * fCompressionScaleZ) & uMaskZ;

        m_uCompressedData = (uCompressedX << uOffsetX) | (uCompressedY << uOffsetY) | (uCompressedZ << uOffsetZ);
    }
};
