#pragma once

class Asura_AVector4;
class Asura_Vector_3;
class Asura_HalfFloat;
class Asura_AMatrix3x3;
class Asura_Matrix_3x3;
































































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
















class Asura_AVector3 {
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






























































































// match: 0x00BCED00
// stop: the retained Asura_Animation_IK_Chain.obj copy calls its own static _mm_asura_hadd3_ps.
inline float Asura_AVector3::Magnitude() const
{
    float fN;

    _mm_store_ss(&fN, _mm_sqrt_ss(_mm_asura_hadd3_ps(_mm_mul_ps(m_afQ, m_afQ))));
    return fN;
}

class Asura_AVector4 {
public:
    Asura_AVector4(const Asura_Vector_3 &, const float);
    Asura_AVector4(const Asura_AVector3 &, const float);
    Asura_AVector4(const Asura_AVector4 &);
    Asura_AVector4(const float, const float, const float, const float);
    Asura_AVector4(const float);
    Asura_AVector4();
    void ZeroW0();
    void ZeroW1();
    void SelectGE(const Asura_AVector4 &, const Asura_AVector4 &, const Asura_AVector4 &, const Asura_AVector4 &);
    void SelectGT(const Asura_AVector4 &, const Asura_AVector4 &, const Asura_AVector4 &, const Asura_AVector4 &);
    void SelectLE(const Asura_AVector4 &, const Asura_AVector4 &, const Asura_AVector4 &, const Asura_AVector4 &);
    void SelectLT(const Asura_AVector4 &, const Asura_AVector4 &, const Asura_AVector4 &, const Asura_AVector4 &);
    void SelectEQ(const Asura_AVector4 &, const Asura_AVector4 &, const Asura_AVector4 &, const Asura_AVector4 &);
    void SelectNE(const Asura_AVector4 &, const Asura_AVector4 &, const Asura_AVector4 &, const Asura_AVector4 &);
    void LoadAligned(const float *);
    void LoadUnaligned(const float *);
    void StoreAligned(float *) const;
    void StoreUnaligned(float *) const;
    void StoreAlignedHalf(Asura_HalfFloat *) const;
    Asura_AVector4 ComponentwiseProduct(const Asura_AVector4 &) const;
    float DotProduct3(const Asura_AVector4 &) const;
    float DotProduct4(const Asura_AVector4 &) const;
    float MagnitudeSquared() const;
    float Magnitude() const;
    void Normalise();
    float NormaliseReturningMagnitude();
    void ApproximateNormalise();
    float ApproximateNormaliseReturningMagnitude();
    void Floor();
    void Ceiling();
    void Lerp(const Asura_AVector4 &, const Asura_AVector4 &, const float);
    void Lerp(const Asura_AVector4 &, const float);
    void operator=(const Asura_AVector4 &);
    void operator+=(const Asura_AVector4 &);
    void operator-=(const Asura_AVector4 &);
    void operator*=(const float);
    void operator/=(const float);
    Asura_AVector4 operator-(const Asura_AVector4 &) const;
    Asura_AVector4 operator-() const;
    Asura_AVector4 operator+(const Asura_AVector4 &) const;
    Asura_AVector4 operator^(const Asura_AVector4 &) const;
    Asura_AVector4 operator*(const float) const;
    float operator*(const Asura_AVector4 &) const;
    Asura_AVector4 operator/(const float) const;
    bool operator==(const Asura_AVector4 &) const;
    bool ApproximatelyEquals(const Asura_AVector4 &, const float) const;
    bool operator!=(const Asura_AVector4 &) const;
    bool operator>=(const Asura_AVector4 &) const;
    bool operator<=(const Asura_AVector4 &) const;
    void Max(const Asura_AVector4 &, const Asura_AVector4 &);
    void Min(const Asura_AVector4 &, const Asura_AVector4 &);
    float GetX() const;
    float GetY() const;
    float GetZ() const;
    float GetW() const;
    void SetX(const float);
    void SetY(const float);
    void SetZ(const float);
    void SetW(const float);
    float GetElement(const unsigned int) const;
    void SetElement(const unsigned int, const float);
    void SetElements(const float, const float, const float, const float);
private:
    union {
        float m_afElements[4];
        struct {
            float m_fX;
            float m_fY;
            float m_fZ;
            float m_fW;
        };
    };
};

class Asura_Quat;

class Asura_AMatrix4x4 {
public:
    Asura_AMatrix4x4(const Asura_Quat &, const Asura_Vector_3 &);
    Asura_AMatrix4x4(const Asura_Matrix_3x3 &, const Asura_Vector_3 &);
    Asura_AMatrix4x4(const Asura_AMatrix4x4 &);
    Asura_AMatrix4x4(float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float);
    Asura_AMatrix4x4();
    void Identity();
    void Zero();
    void ToMatrix(Asura_Matrix_3x3 &) const;
    void FromMatrix(const Asura_Matrix_3x3 &);
    Asura_Vector_3 GetTranslation() const;
    void SetTranslation(const Asura_AVector4 &);
    void SetTranslation(const Asura_AVector3 &);
    void SetTranslation(const Asura_Vector_3 &);
    Asura_AVector3 GetATranslation() const;
    Asura_AVector4 GetA4Translation() const;
    void Apply(const Asura_AMatrix4x4 &, Asura_AMatrix4x4 &) const;
    Asura_AVector4 Apply(const Asura_AVector4 &) const;
    void ApplyToArray(const Asura_AMatrix4x4 *, const unsigned int, Asura_AMatrix4x4 *) const;
    void ApplyToArray(const Asura_AVector4 *, const unsigned int, Asura_AVector4 *) const;
    float Cofactor(const unsigned int, const unsigned int) const;
    float Determinant() const;
    void Invert(Asura_AMatrix4x4 &) const;
    void Invert();
    void InvertOrthogonal(Asura_AMatrix4x4 &) const;
    void InvertOrthogonal();
    void Transpose(Asura_AMatrix4x4 &) const;
    void Transpose();
    Asura_AMatrix4x4 operator-() const;
    Asura_AMatrix4x4 operator*(const float) const;
    Asura_AMatrix4x4 operator/(const float) const;
    void operator=(const Asura_AMatrix4x4 &);
    void operator*=(const float);
    void operator/=(const float);
    bool operator==(const Asura_AMatrix4x4 &) const;
    bool ApproximatelyEquals(const Asura_AMatrix4x4 &, float) const;
    bool operator!=(const Asura_AMatrix4x4 &) const;
    float GetElement(const unsigned int, const unsigned int) const;
    void SetElement(const unsigned int, const unsigned int, const float);
    Asura_AVector4 GetColumn(const unsigned int) const;
    Asura_AVector4 GetColumn0() const;
    Asura_AVector4 GetColumn1() const;
    Asura_AVector4 GetColumn2() const;
    Asura_AVector4 GetColumn3() const;
    void SetColumn(const unsigned int, const Asura_AVector4 &);
    void SetColumn0(const Asura_AVector4 &);
    void SetColumn1(const Asura_AVector4 &);
    void SetColumn2(const Asura_AVector4 &);
    void SetColumn3(const Asura_AVector4 &);
    Asura_AVector4 GetRow(const unsigned int) const;
    Asura_AVector4 GetRow0() const;
    Asura_AVector4 GetRow1() const;
    Asura_AVector4 GetRow2() const;
    Asura_AVector4 GetRow3() const;
    void SetRow(const unsigned int, const Asura_AVector4 &);
    void SetRow0(const Asura_AVector4 &);
    void SetRow1(const Asura_AVector4 &);
    void SetRow2(const Asura_AVector4 &);
    void SetRow3(const Asura_AVector4 &);
    void SetColumns(const Asura_AVector4 &, const Asura_AVector4 &, const Asura_AVector4 &, const Asura_AVector4 &);
    void SetRows(const Asura_AVector4 &, const Asura_AVector4 &, const Asura_AVector4 &, const Asura_AVector4 &);
    void LoadColsAligned(const float *);
    void LoadRowsAligned(const float *);
    void LoadColsUnaligned(const float *);
    void LoadRowsUnaligned(const float *);
    void StoreColsAligned(float *) const;
    void StoreRowsAligned(float *) const;
    void StoreColsUnaligned(float *) const;
    void StoreRowsUnaligned(float *) const;
    void SetPerspectiveForLH(const float, const float, const float, const float);
    void SetOrthographicForLH(const float, const float, const float, const float);
private:
    Asura_AVector4 m_axColumns[4];
};
