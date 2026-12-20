#pragma once

class Asura_AVector4;
class Asura_Vector_3;
class Asura_HalfFloat;
class Asura_AMatrix3x3;
class Asura_Matrix_3x3;

namespace Asura_Maths {
static inline float Abs(float f);
static inline void SinCos(float fAngle, float &fOutputSine, float &fOutputCos);
}



























































// match: 0x01395190
static inline __m128 _mm_asura_hadd3_ps(const __m128 afQ)
{


    return _mm_add_ss(_mm_shuffle_ps(afQ, afQ, _MM_SHUFFLE(0, 0, 0, 0)),
                      _mm_add_ss(_mm_shuffle_ps(afQ, afQ, _MM_SHUFFLE(1, 1, 1, 1)),
                                 _mm_shuffle_ps(afQ, afQ, _MM_SHUFFLE(2, 2, 2, 2))));
}









// match: 0x00E50D20
static inline __m128 _mm_asura_zero_ps()
{
    __m128 afZero = _mm_setzero_ps();
    return afZero;
}

























static inline void _mm_asura_storeu3_ps(float *const afV, const __m128 afQ)
{
    __m128 xY = _mm_shuffle_ps(afQ, afQ, _MM_SHUFFLE(3, 3, 3, 1));
    __m128 xZ = _mm_movehl_ps(afQ, afQ);
    _mm_store_ss(afV, afQ);
    _mm_store_ss(afV + 1, xY);
    _mm_store_ss(afV + 2, xZ);
}




class Asura_AVector3 {
    friend class Asura_Quat;
    union {
        struct {
            float m_fX;
            float m_fY;
            float m_fZ;
            float m_fW;
        };
        float m_afV[4];
        __m128 m_afQ;
    };
public:
    Asura_AVector3(const Asura_AVector4 &);
    Asura_AVector3(const Asura_Vector_3 &);
    // addr: 0x00B3C190
    Asura_AVector3(const float, const float, const float);
    Asura_AVector3();
    void Zero();
    void operator=(const Asura_AVector3 &);
    void operator=(const Asura_Vector_3 &);
    float GetX() const;
    float GetY() const;
    float GetZ() const;
    void SetX(const float);
    void SetY(const float);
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
    float MagnitudeSquared() const;
    float Magnitude() const;
    void Normalise();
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




































// match: 0x00B3C240
// stop: the retained Asura_Affector_System.obj copy calls its own static _mm_asura_zero_ps.
inline void Asura_AVector3::Zero()
{
    m_afQ = _mm_asura_zero_ps();
}
































































































































































// match: 0x00BAC430
// stop: shared +0x5D calls module 745's static _mm_asura_hadd3_ps. Linker kept module 1350's copy. Both CRCs agree.
inline float Asura_AVector3::operator*(const Asura_AVector3 &xV) const
{
    float fN;

    _mm_store_ss(&fN, _mm_asura_hadd3_ps(_mm_mul_ps(m_afQ, xV.m_afQ)));
    return fN;
}
























































































inline float Asura_AVector3::MagnitudeSquared() const
{
    float fN;
    _mm_store_ss(&fN, _mm_asura_hadd3_ps(_mm_mul_ps(m_afQ, m_afQ)));
    return fN;
}
// match: 0x00BCED00
// stop: the retained Asura_Animation_IK_Chain.obj copy calls its own static _mm_asura_hadd3_ps.
inline float Asura_AVector3::Magnitude() const
{
    float fN;

    _mm_store_ss(&fN, _mm_sqrt_ss(_mm_asura_hadd3_ps(_mm_mul_ps(m_afQ, m_afQ))));
    return fN;
}

inline void Asura_AVector3::Normalise()
{
    ASURA_ASSERT(MagnitudeSquared() > 0.0f, "Attempting to normalise zero-length vector");
    __m128 afMag = _mm_asura_hadd3_ps(_mm_mul_ps(m_afQ, m_afQ));
    afMag = _mm_rsqrt_ss(afMag);
    m_afQ = _mm_mul_ps(m_afQ, _mm_shuffle_ps(afMag, afMag, 0));
}


































































































































































































































































































































































































































































































































































































































































































































































































inline void Asura_Quat::FromRotation(float fAngle, const Asura_AVector3 &xAxis)
{





    ASURA_ASSERTF(fAngle == 0.0f || Asura_Maths::Abs(xAxis.MagnitudeSquared() - 1.0f) < 0.0001f,
        "axis should be normalised, mag. sq. is %.6f", xAxis.MagnitudeSquared());
    float fSine;
    Asura_Maths::SinCos(fAngle * 0.5f, fSine, w);
    __m128 afQ = _mm_mul_ps(xAxis.m_afQ, _mm_set1_ps(fSine));
    _mm_asura_storeu3_ps(&x, afQ);
}
