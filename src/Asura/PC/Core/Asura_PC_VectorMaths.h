#pragma once






































































// match: 0x01131BE0
static inline __m128 _mm_asura_hadd3_ps(const __m128 afQ)
{
    return _mm_add_ss(
        _mm_shuffle_ps(afQ, afQ, _MM_SHUFFLE(0, 0, 0, 0)),
        _mm_add_ss(
            _mm_shuffle_ps(afQ, afQ, _MM_SHUFFLE(1, 1, 1, 1)),
            _mm_shuffle_ps(afQ, afQ, _MM_SHUFFLE(2, 2, 2, 2))));
}
















// match: 0x01131AD0
static inline __m128 _mm_asura_loadu3_ps(const float *const afV)
{

    __m128 afX = _mm_load_ss(&afV[0]);
    __m128 afY = _mm_load_ss(&afV[1]);
    __m128 afZ = _mm_load_ss(&afV[2]);

    return _mm_shuffle_ps(_mm_movelh_ps(afX, afY), afZ, _MM_SHUFFLE(3, 0, 2, 0));
}








class Asura_AVector4;
class Asura_AMatrix3x3;
class Asura_HalfFloat;

class Asura_AVector3 {
    union {
        // The PDB overlays the named coordinates and the array at offset zero.
        __pragma(warning(push))
        __pragma(warning(disable: 4201))
        struct {
            float m_fX;
            float m_fY;
            float m_fZ;
            float m_fW;
        };
        __pragma(warning(pop))
        float m_afV[4];
        __m128 m_afQ;
    };

public:
    Asura_AVector3(const Asura_AVector4 &);
    Asura_AVector3(const Asura_Vector_3 &);
    // addr: 0x00B3C190
    Asura_AVector3(const float, const float, const float);
    // addr: 0x00B3C150
    Asura_AVector3();
    void Zero();
























































































































    // The linker kept IK_Chain's copy calling its own static _mm_asura_loadu3_ps.
    void operator=(const Asura_Vector_3 &xV)
    {
        m_afQ = _mm_asura_loadu3_ps(&xV.x);
    }

    void operator=(const Asura_AVector3 &xV)
    {
        m_afQ = xV.m_afQ;
    }

    float GetX() const;
    float GetY() const;
    float GetZ() const;
    // addr: 0x00CC5CD0
    void SetX(const float);
    // addr: 0x00CC5D20
    void SetY(const float);
    // addr: 0x00CC5D70
    void SetZ(const float);
    float GetElement(const unsigned int) const;
    void SetElement(const unsigned int, const float);
    void LoadAligned(const float *);
    void StoreAligned(float *) const;
    void LoadUnaligned(const float *);
    void StoreUnaligned(float *) const;
    void StoreAlignedHalf(Asura_HalfFloat *) const;
    __m128 GetM128() const;
    // addr: 0x00BCEB20
    Asura_AVector3 operator-(const Asura_AVector3 &) const;
    Asura_AVector3 operator-() const;
    void operator+=(const Asura_AVector3 &);
    void operator-=(const Asura_AVector3 &);
    void operator*=(const Asura_AVector3 &);
    void operator*=(const float);
    void operator/=(const float);
    // addr: 0x00BAC250
    Asura_AVector3 operator+(const Asura_AVector3 &) const;
    Asura_AVector3 operator*(const Asura_AMatrix3x3 &) const;
    Asura_AVector3 operator*(const Asura_Matrix_3x3 &) const;
    float operator*(const Asura_AVector3 &) const;
    Asura_AVector3 operator*(const float) const;
    Asura_AVector3 operator/(const float) const;
    // addr: 0x00BAC520
    Asura_AVector3 operator^(const Asura_AVector3 &) const;
    bool operator==(const Asura_AVector3 &) const;
    bool operator!=(const Asura_AVector3 &) const;
    bool ApproximatelyEquals(const Asura_AVector3 &, const float) const;
    bool operator>(const Asura_AVector3 &) const;
    bool operator<(const Asura_AVector3 &) const;
    bool operator>=(const Asura_AVector3 &) const;
    bool operator<=(const Asura_AVector3 &) const;


































































































































































































    // match: 0x00BAC6C0
    float MagnitudeSquared() const
    {
        float fN;
        _mm_store_ss(&fN, _mm_asura_hadd3_ps(_mm_mul_ps(m_afQ, m_afQ)));
        return fN;
    }

    float Magnitude() const;





    // match: 0x00BD08E0
    // stop: the linker kept IK_Chain's copy calling its own static _mm_asura_hadd3_ps.
    void Normalise()
    {
        ASURA_ASSERT(this->MagnitudeSquared() != 0.0f, "trying to Normalise Zero vector");










        __m128 afMag = _mm_sqrt_ss(_mm_asura_hadd3_ps(_mm_mul_ps(m_afQ, m_afQ)));

        m_afQ = _mm_div_ps(m_afQ, _mm_shuffle_ps(afMag, afMag, _MM_SHUFFLE(0, 0, 0, 0)));

    }

    float NormaliseReturningMagnitude();
    void ApproximateNormalise();
    float ApproximateNormaliseReturningMagnitude();
    void Floor();
    void Ceiling();
    void Lerp(const Asura_AVector3 &, const Asura_AVector3 &, const float);
    void Lerp(const Asura_AVector3 &, const float);
    void Max(const Asura_AVector3 &, const Asura_AVector3 &);
    void Min(const Asura_AVector3 &, const Asura_AVector3 &);
    void SelectGE(const Asura_AVector3 &, const Asura_AVector3 &, const Asura_AVector3 &, const Asura_AVector3 &);
    void SelectGT(const Asura_AVector3 &, const Asura_AVector3 &, const Asura_AVector3 &, const Asura_AVector3 &);
    void SelectLE(const Asura_AVector3 &, const Asura_AVector3 &, const Asura_AVector3 &, const Asura_AVector3 &);
    void SelectLT(const Asura_AVector3 &, const Asura_AVector3 &, const Asura_AVector3 &, const Asura_AVector3 &);
    void SelectEQ(const Asura_AVector3 &, const Asura_AVector3 &, const Asura_AVector3 &, const Asura_AVector3 &);
    void SelectNE(const Asura_AVector3 &, const Asura_AVector3 &, const Asura_AVector3 &, const Asura_AVector3 &);
};
