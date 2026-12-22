#pragma once

class Asura_AVector4;
class Asura_Vector_3;
class Asura_HalfFloat;
class Asura_AMatrix3x3;
class Asura_Matrix_3x3;

namespace Asura_Maths {
static inline float Abs(float f);
static inline void SinCos(float fAngle, float &fOutputSine, float &fOutputCos);
static inline float Tangent(float angle);
static inline float Sqrt(float f);
template <typename T> static inline T Max(const T &tA, const T &tB);
template <typename T> static inline T Min(const T &tA, const T &tB);
}























































// match: 0x01395190
static inline __m128 _mm_asura_hadd3_ps(const __m128 afQ)
{
    return _mm_add_ss(
        _mm_shuffle_ps(afQ, afQ, _MM_SHUFFLE(0, 0, 0, 0)),
        _mm_add_ss(
            _mm_shuffle_ps(afQ, afQ, _MM_SHUFFLE(1, 1, 1, 1)),
            _mm_shuffle_ps(afQ, afQ, _MM_SHUFFLE(2, 2, 2, 2))));
}









// match: 0x00E50D20
static inline __m128 _mm_asura_zero_ps()
{
    __m128 afZero = _mm_setzero_ps();
    return afZero;
}

// match: 0x01223720
static inline __m128 _mm_asura_loadu3_ps(const float *const afV)
{

    __m128 afX = _mm_load_ss(afV);
    __m128 afY = _mm_load_ss(afV + 1);
    __m128 afZ = _mm_load_ss(afV + 2);

    return _mm_shuffle_ps(_mm_movelh_ps(afX, afY), afZ, _MM_SHUFFLE(3, 0, 2, 0));
}

// match: 0x01364210
static inline __m128 _mm_asura_loadnsu3_ps(const float afV0, const float afV1, const float afV2)
{
    __m128 afX = _mm_load_ss(&afV0);
    __m128 afY = _mm_load_ss(&afV1);
    __m128 afZ = _mm_load_ss(&afV2);

    return _mm_shuffle_ps(_mm_movelh_ps(afX, afY), afZ, _MM_SHUFFLE(3, 0, 2, 0));
}



// match: 0x0135C620
static inline void _mm_asura_storeu3_ps(float *const afV, const __m128 afQ)
{

    __m128 xY = _mm_shuffle_ps(afQ, afQ, _MM_SHUFFLE(3, 3, 3, 1));
    __m128 xZ = _mm_movehl_ps(afQ, afQ);

    _mm_store_ss(afV, afQ);
    _mm_store_ss(afV + 1, xY);
    _mm_store_ss(afV + 2, xZ);
}















// match: 0x0135C4B0
static inline __m128 _mm_asura_load3_ps(const float *const afV)
{









    return _mm_asura_loadu3_ps(afV);

}


// match: 0x0135C5A0
static inline void _mm_asura_store3_ps(float *const afV, __m128 afQ)
{






    _mm_asura_storeu3_ps(afV, afQ);

}








class Asura_AVector3 {
    friend class Asura_Quat;
    friend class Asura_AMatrix3x3;
    friend class Asura_Vector_3;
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



























    // match: 0x00B3C150
    Asura_AVector3()
    {




    }
    Asura_AVector3(const float fX, const float fY, const float fZ)
    {









        m_afQ = _mm_set_ps(0.0f, fZ, fY, fX);
    }
    // match: 0x00B3C240
    void Zero()
    {
        m_afQ = _mm_asura_zero_ps();
    }
    // match: 0x00B3C350
    Asura_AVector3(const Asura_Vector_3 &xV) {

        m_afQ = _mm_asura_loadu3_ps(&xV.x);
    }






    // match: 0x00BCEA40
    void operator=(const Asura_Vector_3 &xV)
    {
        m_afQ = _mm_asura_loadu3_ps(&xV.x);
    }
    // match: 0x00BABCC0
    void operator=(const Asura_AVector3 &xV)
    {
        m_afQ = xV.m_afQ;
    }
    // match: 0x00BD0DB0
    float GetX() const { return m_fX; }
    // match: 0x00BCEAE0
    float GetY() const { return m_fY; }
    // match: 0x00B3C620
    float GetZ() const { return m_fZ; }
    // match: 0x00CC5CD0
    void SetX(const float fX) { m_fX = fX; }
    // match: 0x00CC5D20
    void SetY(const float fY) { m_fY = fY; }
    // match: 0x00CC5D70
    void SetZ(const float fZ) { m_fZ = fZ; }
    // match: 0x00CC60D0
    float GetElement(const unsigned int fI) const { return m_afV[fI]; }
    // match: 0x0135CBA0
    void SetElement(const unsigned int fI, const float fN)
    {
        m_afV[fI] = fN;
    }
    // match: 0x0135C410
    void LoadAligned(const float afT[3])
    {
        m_afQ = _mm_asura_load3_ps(afT);
    }
    // match: 0x0135C530
    void StoreAligned(float afT[3]) const
    {
        _mm_asura_store3_ps(afT, m_afQ);
    }
    // match: 0x0135C700
    void LoadUnaligned(const float afT[3])
    {
        m_afQ = _mm_asura_loadu3_ps(afT);
    }
    // match: 0x0135CBF0
    void StoreUnaligned(float afT[3]) const
    {
        _mm_asura_storeu3_ps(afT, m_afQ);
    }
    // match: 0x0135CC60
    void StoreAlignedHalf(Asura_HalfFloat afT[3]) const
    {
        afT[0] = m_fX;
        afT[1] = m_fY;
        afT[2] = m_fZ;
    }

    __m128 GetM128() const;







    // match: 0x00BD3450
    Asura_AVector3 operator-() const { Asura_AVector3 xO; xO.m_afQ = _mm_sub_ps(_mm_asura_zero_ps(), m_afQ); return xO; }

    Asura_AVector3 operator*(const Asura_AMatrix3x3 &) const;
    Asura_AVector3 operator*(const Asura_Matrix_3x3 &) const;





    // match: 0x00B3C500
    void operator+=(const Asura_AVector3 &xV)
    {
        m_afQ = _mm_add_ps(m_afQ, xV.m_afQ);
    }
    // match: 0x010E4E90
    void operator-=(const Asura_AVector3 &xV)
    {
        m_afQ = _mm_sub_ps(m_afQ, xV.m_afQ);
    }
    // match: 0x00BABD20
    void operator*=(const float fN)
    {
        m_afQ = _mm_mul_ps(m_afQ, _mm_set1_ps(fN));
    }
    // match: 0x0135CDB0
    void operator*=(const Asura_AVector3 &xV)
    {
        m_afQ = _mm_mul_ps(m_afQ, xV.m_afQ);
    }
    // match: 0x00E53130
    void operator/=(const float fN)
    {






        m_afQ = _mm_div_ps(m_afQ, _mm_set1_ps(fN));

    }




    // match: 0x00BAC250
    Asura_AVector3 operator+(const Asura_AVector3 &xV) const
    {
        Asura_AVector3 xO;
        xO.m_afQ = _mm_add_ps(m_afQ, xV.m_afQ);
        return xO;
    }
    // match: 0x00BCEB20
    Asura_AVector3 operator-(const Asura_AVector3 &xV) const
    {
        Asura_AVector3 xO;
        xO.m_afQ = _mm_sub_ps(m_afQ, xV.m_afQ);
        return xO;
    }




    // match: 0x00BAC330
    Asura_AVector3 operator*(const float fN) const
    {
        Asura_AVector3 xO;
        xO.m_afQ = _mm_mul_ps(m_afQ, _mm_set1_ps(fN));
        return xO;
    }
    // match: 0x010D5230
    Asura_AVector3 operator/(const float fN) const
    {
        Asura_AVector3 xO;





        xO.m_afQ = _mm_div_ps(m_afQ, _mm_set1_ps(fN));

        return xO;
    }

    // match: 0x00BAC430
    float operator*(const Asura_AVector3 &xV) const
    {
        float fN;

        _mm_store_ss(&fN, _mm_asura_hadd3_ps(_mm_mul_ps(m_afQ, xV.m_afQ)));
        return fN;
    }

    // match: 0x00BAC520
    Asura_AVector3 operator^(const Asura_AVector3 &xV) const
    {
        Asura_AVector3 xO;




        xO.m_afQ = _mm_sub_ps(
            _mm_mul_ps(
                _mm_shuffle_ps(m_afQ, m_afQ, _MM_SHUFFLE(3, 0, 2, 1)),
                _mm_shuffle_ps(xV.m_afQ, xV.m_afQ, _MM_SHUFFLE(3, 1, 0, 2))),
            _mm_mul_ps(
                _mm_shuffle_ps(m_afQ, m_afQ, _MM_SHUFFLE(3, 1, 0, 2)),
                _mm_shuffle_ps(xV.m_afQ, xV.m_afQ, _MM_SHUFFLE(3, 0, 2, 1))));

        return xO;
    }























    // match: 0x010E87E0
    bool operator==(const Asura_AVector3 &xV) const
    {
        return (_mm_movemask_ps(_mm_cmpeq_ps(m_afQ, xV.m_afQ)) & 7) == 7;
    }
    // match: 0x00BD2820
    bool operator!=(const Asura_AVector3 &xV) const
    {
        return (_mm_movemask_ps(_mm_cmpneq_ps(m_afQ, xV.m_afQ)) & 7) != 0;
    }

    // match: 0x00BD28C0
    bool ApproximatelyEquals(const Asura_AVector3 &xV, const float fFuzz = 0.000001f) const
    {
        Asura_AVector3 xDelta = *this - xV;

        return xDelta.MagnitudeSquared() < fFuzz;
    }




    // match: 0x0135EDA0
    bool operator>(const Asura_AVector3 &xV) const
    {
        return (_mm_movemask_ps(_mm_cmpgt_ps(m_afQ, xV.m_afQ)) & 7) == 7;
    }
    // match: 0x0135EE40
    bool operator<(const Asura_AVector3 &xV) const
    {
        return (_mm_movemask_ps(_mm_cmplt_ps(m_afQ, xV.m_afQ)) & 7) == 7;
    }
    // match: 0x0135EEE0
    bool operator>=(const Asura_AVector3 &xV) const
    {
        return (_mm_movemask_ps(_mm_cmpge_ps(m_afQ, xV.m_afQ)) & 7) == 7;
    }
    // match: 0x0135EF80
    bool operator<=(const Asura_AVector3 &xV) const
    {
        return (_mm_movemask_ps(_mm_cmple_ps(m_afQ, xV.m_afQ)) & 7) == 7;
    }




    // match: 0x00BAC6C0
    float MagnitudeSquared() const
    {
        float fN;
        _mm_store_ss(&fN, _mm_asura_hadd3_ps(_mm_mul_ps(m_afQ, m_afQ)));
        return fN;
    }

    // match: 0x00BCED00
    float Magnitude() const {
        float fN;

        _mm_store_ss(&fN, _mm_sqrt_ss(_mm_asura_hadd3_ps(_mm_mul_ps(m_afQ, m_afQ))));
        return fN;
    }

    // match: 0x00BD08E0
    void Normalise() {
        ASURA_ASSERT(this->MagnitudeSquared() != 0.0f, "trying to Normalise Zero vector");










        __m128 afMag = _mm_sqrt_ss(_mm_asura_hadd3_ps(_mm_mul_ps(m_afQ, m_afQ)));

        m_afQ = _mm_div_ps(m_afQ, _mm_shuffle_ps(afMag, afMag, _MM_SHUFFLE(0, 0, 0, 0)));

    }
    // match: 0x00BABDD0
    float NormaliseReturningMagnitude()
    {


        __m128 afMag = _mm_sqrt_ss(_mm_asura_hadd3_ps(_mm_mul_ps(m_afQ, m_afQ)));


        if (_mm_ucomineq_ss(afMag, _mm_cmpneq_ss(afMag, afMag))) {








            m_afQ = _mm_div_ps(m_afQ, _mm_shuffle_ps(afMag, afMag, _MM_SHUFFLE(0, 0, 0, 0)));
        }





        {
            float fMag;
            _mm_store_ss(&fMag, afMag);
            return fMag;
        }

    }
    void ApproximateNormalise();
    float ApproximateNormaliseReturningMagnitude();
    void Max(const Asura_AVector3 &, const Asura_AVector3 &);
    void Min(const Asura_AVector3 &, const Asura_AVector3 &);










































    // match: 0x0135F020
    void Floor()
    {
        m_fX = floorf(m_fX);
        m_fY = floorf(m_fY);
        m_fZ = floorf(m_fZ);
    }
    // match: 0x0135F0C0
    void Ceiling()
    {
        m_fX = ceilf(m_fX);
        m_fY = ceilf(m_fY);
        m_fZ = ceilf(m_fZ);
    }
    // match: 0x01216C40
    void Lerp(const Asura_AVector3 &xTo, const float fWeight)
    {
        const float fFromWeight = 1.0f - fWeight;


        m_fX = m_fX * fFromWeight + xTo.m_fX * fWeight;
        m_fY = m_fY * fFromWeight + xTo.m_fY * fWeight;
        m_fZ = m_fZ * fFromWeight + xTo.m_fZ * fWeight;
    }
    // match: 0x00D56D20
    void Lerp(const Asura_AVector3 &xFrom, const Asura_AVector3 &xTo, const float fWeight)
    {
        const float fFromWeight = 1.0f - fWeight;


        m_fX = xFrom.m_fX * fFromWeight + xTo.m_fX * fWeight;
        m_fY = xFrom.m_fY * fFromWeight + xTo.m_fY * fWeight;
        m_fZ = xFrom.m_fZ * fFromWeight + xTo.m_fZ * fWeight;
    }



























    // match: 0x0135F160
    void SelectGE(const Asura_AVector3 &xLHS, const Asura_AVector3 &xRHS,
                  const Asura_AVector3 &xTrue, const Asura_AVector3 &xFalse)
    {
        __m128 aiMask = _mm_cmpge_ps(xLHS.m_afQ, xRHS.m_afQ);


        m_afQ = _mm_or_ps(
            _mm_and_ps(aiMask, xTrue.m_afQ),
            _mm_andnot_ps(aiMask, xFalse.m_afQ));
    }




    // match: 0x0135F260
    void SelectGT(const Asura_AVector3 &xLHS, const Asura_AVector3 &xRHS,
                  const Asura_AVector3 &xTrue, const Asura_AVector3 &xFalse)
    {
        __m128 aiMask = _mm_cmpgt_ps(xLHS.m_afQ, xRHS.m_afQ);


        m_afQ = _mm_or_ps(
            _mm_and_ps(aiMask, xTrue.m_afQ),
            _mm_andnot_ps(aiMask, xFalse.m_afQ));
    }




    // match: 0x0135F360
    void SelectLE(const Asura_AVector3 &xLHS, const Asura_AVector3 &xRHS,
                  const Asura_AVector3 &xTrue, const Asura_AVector3 &xFalse)
    {
        __m128 aiMask = _mm_cmple_ps(xLHS.m_afQ, xRHS.m_afQ);


        m_afQ = _mm_or_ps(
            _mm_and_ps(aiMask, xTrue.m_afQ),
            _mm_andnot_ps(aiMask, xFalse.m_afQ));
    }




    // match: 0x0135F460
    void SelectLT(const Asura_AVector3 &xLHS, const Asura_AVector3 &xRHS,
                  const Asura_AVector3 &xTrue, const Asura_AVector3 &xFalse)
    {
        __m128 aiMask = _mm_cmplt_ps(xLHS.m_afQ, xRHS.m_afQ);


        m_afQ = _mm_or_ps(
            _mm_and_ps(aiMask, xTrue.m_afQ),
            _mm_andnot_ps(aiMask, xFalse.m_afQ));
    }




    // match: 0x0135F560
    void SelectEQ(const Asura_AVector3 &xLHS, const Asura_AVector3 &xRHS,
                  const Asura_AVector3 &xTrue, const Asura_AVector3 &xFalse)
    {
        __m128 aiMask = _mm_cmpeq_ps(xLHS.m_afQ, xRHS.m_afQ);


        m_afQ = _mm_or_ps(
            _mm_and_ps(aiMask, xTrue.m_afQ),
            _mm_andnot_ps(aiMask, xFalse.m_afQ));
    }




    // match: 0x0135F660
    void SelectNE(const Asura_AVector3 &xLHS, const Asura_AVector3 &xRHS,
                  const Asura_AVector3 &xTrue, const Asura_AVector3 &xFalse)
    {
        __m128 aiMask = _mm_cmpneq_ps(xLHS.m_afQ, xRHS.m_afQ);


        m_afQ = _mm_or_ps(
            _mm_and_ps(aiMask, xTrue.m_afQ),
            _mm_andnot_ps(aiMask, xFalse.m_afQ));
    }
};






// match: 0x00B3C5A0
inline Asura_Vector_3::Asura_Vector_3(const Asura_AVector3 &xV)
{
    _mm_storel_pi((__m64 *)&x, xV.m_afQ);
    z = xV.GetZ();
}


// match: 0x00CAD470
inline void Asura_Vector_3::operator=(const Asura_AVector3 &xV)
{
    _mm_storel_pi((__m64 *)&x, xV.m_afQ);
    z = xV.GetZ();

}











class Asura_AMatrix3x3 {
    friend class Asura_AVector3;
    Asura_AVector3 m_xC0;
    Asura_AVector3 m_xC1;
    Asura_AVector3 m_xC2;
public:
    // match: 0x00D5ED10
    Asura_AMatrix3x3()
    {
    }
    // match: 0x00B98EB0
    Asura_AMatrix3x3(const Asura_Matrix_3x3 &xMat3)
    {

        FromMat3(xMat3);
    }
    // match: 0x0111DBA0
    void Zero()
    {
        m_xC0.Zero();
        m_xC1.Zero();
        m_xC2.Zero();
    }
    // match: 0x00DA5F00
    // stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
    void Identity() {
        __m128 af0010 = _mm_set_ps(0.0f, 1.0f, 0.0f, 0.0f);

        m_xC0.m_afQ = _mm_shuffle_ps(af0010, af0010, _MM_SHUFFLE(0, 0, 0, 2));
        m_xC1.m_afQ = _mm_shuffle_ps(af0010, af0010, _MM_SHUFFLE(0, 0, 2, 0));
        m_xC2.m_afQ = af0010;
    }
    // match: 0x00CC63E0
    Asura_AMatrix3x3(const float e11, const float e12, const float e13,
                     const float e21, const float e22, const float e23,
                     const float e31, const float e32, const float e33)
    {










        m_xC0 = Asura_AVector3(e11, e21, e31);
        m_xC1 = Asura_AVector3(e12, e22, e32);
        m_xC2 = Asura_AVector3(e13, e23, e33);
    }
    // match: 0x010F7890
    Asura_AMatrix3x3(const Asura_AVector3 &xC0, const Asura_AVector3 &xC1, const Asura_AVector3 &xC2)
    {




        m_xC0 = xC0;
        m_xC1 = xC1;
        m_xC2 = xC2;
    }




    // match: 0x00C61B50
    Asura_AVector3 GetColumn0() const { return m_xC0; }
    // match: 0x00C61C60
    Asura_AVector3 GetColumn1() const { return m_xC1; }
    // match: 0x00C61CD0
    Asura_AVector3 GetColumn2() const { return m_xC2; }
    // match: 0x00CC6120
    Asura_AVector3 GetColumn(unsigned int u) const {
        return (&m_xC0)[u];
    }

    // match: 0x00CC6050
    float GetElement(const unsigned int uR, const unsigned int uC) const {
        return GetColumn(uC).GetElement(uR);
    }
    // match: 0x00C61EE0
    void SetColumn0(const Asura_AVector3 &xC0) { m_xC0 = xC0; }
    // match: 0x00C61F40
    void SetColumn1(const Asura_AVector3 &xC1) { m_xC1 = xC1; }
    // match: 0x00C61FA0
    void SetColumn2(const Asura_AVector3 &xC2) { m_xC2 = xC2; }


    // match: 0x00CC5F40
    void ToMat3(Asura_Matrix_3x3 &xM3) const
    {
        xM3.e11 = GetElement(0u, 0u);
        xM3.e12 = GetElement(0u, 1u);
        xM3.e13 = GetElement(0u, 2u);

        xM3.e21 = GetElement(1u, 0u);
        xM3.e22 = GetElement(1u, 1u);
        xM3.e23 = GetElement(1u, 2u);

        xM3.e31 = GetElement(2u, 0u);
        xM3.e32 = GetElement(2u, 1u);
        xM3.e33 = GetElement(2u, 2u);
    }
    void FromMat3(const Asura_Matrix_3x3 &);
    bool operator==(const Asura_AMatrix3x3 &) const;
    bool operator!=(const Asura_AMatrix3x3 &) const;
    Asura_AMatrix3x3 operator*(const float) const;
    Asura_AMatrix3x3 operator*(const Asura_AMatrix3x3 &) const;
    void Tilde(const Asura_AVector3 &);
    void Orthogonalise();
    void Add(const Asura_AMatrix3x3 &);
    void Transpose();
    Asura_AVector3 ApplyTranspose(const Asura_AVector3 &) const;
};
// match: 0x00B98F30
inline void Asura_AMatrix3x3::FromMat3(const Asura_Matrix_3x3 &xM3)
{
    m_xC0.m_afQ = _mm_set_ps(0.0f, xM3.e31, xM3.e21, xM3.e11);
    m_xC1.m_afQ = _mm_set_ps(0.0f, xM3.e32, xM3.e22, xM3.e12);
    m_xC2.m_afQ = _mm_set_ps(0.0f, xM3.e33, xM3.e23, xM3.e13);
}
// match: 0x012448A0
inline bool Asura_AMatrix3x3::operator==(const Asura_AMatrix3x3 &xM) const
{
    return m_xC0 == xM.m_xC0 && m_xC1 == xM.m_xC1 && m_xC2 == xM.m_xC2;
}
// match: 0x01363760
inline bool Asura_AMatrix3x3::operator!=(const Asura_AMatrix3x3 &xM) const
{
    return m_xC0 != xM.m_xC0 || m_xC1 != xM.m_xC1 || m_xC2 != xM.m_xC2;
}
// match: 0x010F77E0
inline Asura_AMatrix3x3 Asura_AMatrix3x3::operator*(const Asura_AMatrix3x3 &xM) const
{
    return Asura_AMatrix3x3(m_xC0 * xM, m_xC1 * xM, m_xC2 * xM);
}
// match: 0x01129E10
inline Asura_AMatrix3x3 Asura_AMatrix3x3::operator*(const float fN) const
{
    return Asura_AMatrix3x3(m_xC0 * fN, m_xC1 * fN, m_xC2 * fN);
}




// match: 0x01112550
inline void Asura_AMatrix3x3::Tilde(const Asura_AVector3 &xVector)
{
    m_xC0 = Asura_AVector3(0.0f, xVector.GetZ(), -xVector.GetY());
    m_xC1 = Asura_AVector3(-xVector.GetZ(), 0.0f, xVector.GetX());
    m_xC2 = Asura_AVector3(xVector.GetY(), -xVector.GetX(), 0.0f);
}


// match: 0x01112670
inline void Asura_AMatrix3x3::Orthogonalise()
{

    m_xC1.Normalise();


    m_xC2 -= m_xC1 * (m_xC2 * m_xC1);
    m_xC2.Normalise();


    m_xC0 = m_xC1 ^ m_xC2;

}

// match: 0x01112750
inline void Asura_AMatrix3x3::Add(const Asura_AMatrix3x3 &xM)
{
    m_xC0 += xM.m_xC0;
    m_xC1 += xM.m_xC1;
    m_xC2 += xM.m_xC2;
}
// match: 0x00E30650
inline void Asura_AMatrix3x3::Transpose()
{

    __m128 C4 = _mm_asura_zero_ps();

    _MM_TRANSPOSE4_PS(m_xC0.m_afQ, m_xC1.m_afQ, m_xC2.m_afQ, C4);
}


// match: 0x00E30590
inline Asura_AVector3 Asura_AMatrix3x3::ApplyTranspose(const Asura_AVector3 &xV) const
{
    Asura_AMatrix3x3 xT = *this;

    xT.Transpose();

    return xV * xT;
}



// match: 0x00D56E00
// Asura_AVector3::operator*
inline Asura_AVector3 Asura_AVector3::operator*(const Asura_AMatrix3x3 &xM) const
{
    Asura_AVector3 xO;
    xO.m_afQ = _mm_add_ps(
        _mm_mul_ps(_mm_shuffle_ps(m_afQ, m_afQ, _MM_SHUFFLE(0, 0, 0, 0)), xM.m_xC0.m_afQ),
        _mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(m_afQ, m_afQ, _MM_SHUFFLE(1, 1, 1, 1)), xM.m_xC1.m_afQ),
            _mm_mul_ps(_mm_shuffle_ps(m_afQ, m_afQ, _MM_SHUFFLE(2, 2, 2, 2)), xM.m_xC2.m_afQ)));
    return xO;
}













// match: 0x00E5D110
inline Asura_AVector3 Asura_AVector3::operator*(const Asura_Matrix_3x3 &xM) const
{
    __m128 afC0 = _mm_asura_loadnsu3_ps(xM.e11, xM.e21, xM.e31);
    __m128 afC1 = _mm_asura_loadnsu3_ps(xM.e12, xM.e22, xM.e32);
    __m128 afC2 = _mm_asura_loadnsu3_ps(xM.e13, xM.e23, xM.e33);

    Asura_AVector3 xO;





    xO.m_afQ = _mm_add_ps(
        _mm_mul_ps(_mm_shuffle_ps(m_afQ, m_afQ, _MM_SHUFFLE(0, 0, 0, 0)), afC0),
        _mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(m_afQ, m_afQ, _MM_SHUFFLE(1, 1, 1, 1)), afC1),
            _mm_mul_ps(_mm_shuffle_ps(m_afQ, m_afQ, _MM_SHUFFLE(2, 2, 2, 2)), afC2)));

    return xO;
}






class Asura_SoA_Float {
    friend class Asura_SoA_Vector_3;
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



    // match: 0x01346280
    Asura_SoA_Float() { }
    // match: 0x01346040
    Asura_SoA_Float(const float fN) {

        m_afQ = _mm_set1_ps(fN);
    }
    // match: 0x013460E0
    Asura_SoA_Float(const float fV0, const float fV1, const float fV2, const float fV3) {



        m_afQ = _mm_set_ps(fV3, fV2, fV1, fV0);
    }
    // match: 0x013462C0
    Asura_SoA_Float(const Asura_SoA_Float &xB) {

        m_afQ = xB.m_afQ;
    }
    // match: 0x01346610
    void operator=(const Asura_SoA_Float &xB)
    {
        m_afQ = xB.m_afQ;
    }
    // match: 0x01346190
    Asura_SoA_Float operator+(const Asura_SoA_Float &xB) const
    {
        Asura_SoA_Float xO;
        xO.m_afQ = _mm_add_ps(m_afQ, xB.m_afQ);
        return xO;
    }
    Asura_SoA_Float operator*(const float) const;






    // match: 0x01346330
    Asura_SoA_Float operator*(const Asura_SoA_Float &xB) const
    {
        Asura_SoA_Float xO;

        xO.m_afQ = _mm_mul_ps(m_afQ, xB.m_afQ);

        return xO;
    }
    // match: 0x01346420
    bool operator==(const Asura_SoA_Float &xB) const
    {
        return _mm_movemask_ps(_mm_cmpeq_ps(m_afQ, xB.m_afQ)) == 0xf;
    }
    // match: 0x013464C0
    bool operator!=(const Asura_SoA_Float &xB) const
    {
        return _mm_movemask_ps(_mm_cmpneq_ps(m_afQ, xB.m_afQ)) != 0;
    }
};

class Asura_SoA_Vector_3 {
    Asura_SoA_Float m_xX;
    Asura_SoA_Float m_xY;
    Asura_SoA_Float m_xZ;
public:

    Asura_SoA_Vector_3();


    // match: 0x01346560
    Asura_SoA_Vector_3(const Asura_SoA_Float &xX, const Asura_SoA_Float &xY, const Asura_SoA_Float &xZ)
    {





        m_xX = xX;
        m_xY = xY;
        m_xZ = xZ;
    }

    Asura_SoA_Vector_3(const Asura_SoA_Vector_3 &);





    // match: 0x01346670
    Asura_SoA_Vector_3 &operator=(const Asura_SoA_Vector_3 &xB)
    {
        m_xX = xB.m_xX;

        m_xY = xB.m_xY;
        m_xZ = xB.m_xZ;

        return *this;
    }



    // match: 0x01346700
    Asura_SoA_Float GetXXXX() const { return m_xX; }
    // match: 0x01346760
    Asura_SoA_Float GetYYYY() const { return m_xY; }
    // match: 0x013467C0
    Asura_SoA_Float GetZZZZ() const { return m_xZ; }



    // match: 0x01346820
    Asura_SoA_Float operator*(const Asura_SoA_Vector_3 &xB) const
    {
        Asura_SoA_Float xO;

        xO.m_afQ = _mm_add_ps(
            _mm_mul_ps(m_xX.m_afQ, xB.m_xX.m_afQ),
            _mm_add_ps(
                _mm_mul_ps(m_xY.m_afQ, xB.m_xY.m_afQ),
                _mm_mul_ps(m_xZ.m_afQ, xB.m_xZ.m_afQ)
            ));

        return xO;
    }





    // match: 0x01346980
    const Asura_SoA_Vector_3 operator*(const Asura_AMatrix3x3 &xM) const
    {
        Asura_SoA_Float xOutX;
        Asura_SoA_Float xOutY;
        Asura_SoA_Float xOutZ;

        {
            Asura_AVector3 xC0 = xM.GetColumn0();

            Asura_SoA_Float xM11(xC0.GetX());
            Asura_SoA_Float xM21(xC0.GetY());
            Asura_SoA_Float xM31(xC0.GetZ());

            xOutX = m_xX * xM11;
            xOutY = m_xX * xM21;
            xOutZ = m_xX * xM31;
        }

        {
            Asura_AVector3 xC1 = xM.GetColumn1();

            Asura_SoA_Float xM12(xC1.GetX());
            Asura_SoA_Float xM22(xC1.GetY());
            Asura_SoA_Float xM32(xC1.GetZ());

            xOutX = xOutX + m_xY * xM12;
            xOutY = xOutY + m_xY * xM22;
            xOutZ = xOutZ + m_xY * xM32;
        }

        {
            Asura_AVector3 xC2 = xM.GetColumn2();

            Asura_SoA_Float xM13(xC2.GetX());
            Asura_SoA_Float xM23(xC2.GetY());
            Asura_SoA_Float xM33(xC2.GetZ());

            xOutX = xOutX + m_xZ * xM13;
            xOutY = xOutY + m_xZ * xM23;
            xOutZ = xOutZ + m_xZ * xM33;
        }

        return Asura_SoA_Vector_3(xOutX, xOutY, xOutZ);
    }
};
// match: 0x00D60860
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
inline void Asura_Quat::ToMatrix(Asura_AMatrix3x3 &m) const {


    float s = 2.0f;

    float xs = x * s;
    float ys = y * s;
    float zs = z * s;

    float wx = w * xs;
    float wy = w * ys;
    float wz = w * zs;

    float xx = x * xs;
    float xy = x * ys;
    float xz = x * zs;

    float yy = y * ys;
    float yz = y * zs;
    float zz = z * zs;

    m.SetColumn0(Asura_AVector3(1.0f - (yy + zz), xy + wz, xz - wy));
    m.SetColumn1(Asura_AVector3(xy - wz, 1.0f - (xx + zz), yz + wx));
    m.SetColumn2(Asura_AVector3(xz + wy, yz - wx, 1.0f - (xx + yy)));
}
// match: 0x00D60B20
inline void Asura_Quat::FromMatrix(const Asura_AMatrix3x3 &xM4)
{
    Asura_Matrix_3x3 xM3;
    xM4.ToMat3(xM3);
    FromMatrix(xM3);
}










// match: 0x00BAC050
inline Asura_AVector3 Asura_Quat::RotateVector(const Asura_AVector3 &xP) const
{

    Asura_AVector3 xQV(x, y, z);
    const float fQVMagSq = xQV.MagnitudeSquared();

    Asura_AVector3 xR1 = (xQV ^ xP) * (2.0f * w);
    Asura_AVector3 xR2 = xQV * (2.0f * (xQV * xP));
    Asura_AVector3 xR3 = xP * (w * w - fQVMagSq);

    return Asura_AVector3(xR1 + xR2 + xR3);
}


// match: 0x00BAC7A0
inline void Asura_Quat::FromRotation(const float fAngle, const Asura_AVector3 &xAxis)
{

    float fSine;



    ASURA_ASSERTF(fAngle == 0.0f || Asura_Maths::Abs(xAxis.MagnitudeSquared() - 1.0f) < 0.0001f, "axis should be normalised, mag. sq. is %.6f", xAxis.MagnitudeSquared());

    Asura_Maths::SinCos(fAngle * 0.5f, fSine, w);

    __m128 afQ = _mm_mul_ps(xAxis.m_afQ, _mm_set1_ps(fSine));
    _mm_asura_storeu3_ps(&this->x, afQ);
}



class Asura_AVector4 {
public:
    Asura_AVector4(const Asura_Vector_3 &, const float);
    Asura_AVector4(const Asura_AVector3 &, const float);
    Asura_AVector4(const Asura_AVector4 &);
    Asura_AVector4(const float, const float, const float, const float);
    Asura_AVector4(const float);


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
    Asura_AVector4();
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
    bool ApproximatelyEquals(const Asura_AVector4 &, const float = 0.000001f) const;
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


class Asura_AMatrix4x4 {
public:

    Asura_AMatrix4x4();
    Asura_AMatrix4x4(const Asura_Quat &, const Asura_Vector_3 &);
    Asura_AMatrix4x4(const Asura_Matrix_3x3 &, const Asura_Vector_3 &);
    Asura_AMatrix4x4(const Asura_AMatrix4x4 &);
    Asura_AMatrix4x4(const float fE11, const float fE12, const float fE13, const float fE14, const float fE21, const float fE22, const float fE23, const float fE24, const float fE31, const float fE32, const float fE33, const float fE34, const float fE41, const float fE42, const float fE43, const float fE44);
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
    bool ApproximatelyEquals(const Asura_AMatrix4x4 &, float = 0.000001f) const;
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


inline Asura_AVector4 operator*(const Asura_AVector4 &xVec, const Asura_AMatrix4x4 &xMat);



















































































// match: 0x01379B20
inline Asura_AVector4 operator*(const float fScale, const Asura_AVector4 &xOther)
{
    return xOther * fScale;
}
// match: 0x00B81500
inline Asura_AVector4 operator*(const Asura_AVector4 &xVec, const Asura_AMatrix4x4 &xMat)
{
    return xMat.Apply(xVec);
}

// match: 0x01382AF0
inline Asura_AMatrix4x4 operator*(const Asura_AMatrix4x4 &xM1, const Asura_AMatrix4x4 &xM2)
{
    Asura_AMatrix4x4 xResult;

    xM2.Apply(xM1, xResult);
    return xResult;
}




// match: 0x00B81000
inline Asura_AVector4::Asura_AVector4()
{
}













// match: 0x00B811B0
inline Asura_AVector4::Asura_AVector4(const float fX, const float fY, const float fZ, const float fW)
{
    m_afElements[0] = fX;
    m_afElements[1] = fY;
    m_afElements[2] = fZ;
    m_afElements[3] = fW;
}
// match: 0x00B8AA30
inline Asura_AVector4::Asura_AVector4(const Asura_AVector4 &xOther)
    : m_fX(xOther.m_fX), m_fY(xOther.m_fY), m_fZ(xOther.m_fZ), m_fW(xOther.m_fW)
{
}


// match: 0x0137C960
inline Asura_AVector4::Asura_AVector4(const Asura_AVector3 &xOther, const float fW)
    : m_fX(xOther.GetX()), m_fY(xOther.GetY()), m_fZ(xOther.GetZ()), m_fW(fW)
{
}




// match: 0x00B80F20
inline Asura_AVector4::Asura_AVector4(const Asura_Vector_3 &xOther, const float fW)
{
    m_afElements[0] = xOther.x;
    m_afElements[1] = xOther.y;
    m_afElements[2] = xOther.z;
    m_afElements[3] = fW;
}
// match: 0x01379B80
inline void Asura_AVector4::ZeroW0()
{
    m_afElements[0] = m_afElements[1] = m_afElements[2] = m_afElements[3] = 0.0f;
}
// match: 0x00B81560
inline void Asura_AVector4::ZeroW1()
{
    m_afElements[0] = m_afElements[1] = m_afElements[2] = 0.0f;
    m_afElements[3] = 1.0f;
}
// match: 0x01379C10
inline void Asura_AVector4::SelectGE(const Asura_AVector4 &xLHS, const Asura_AVector4 &xRHS, const Asura_AVector4 &xTrue, const Asura_AVector4 &xFalse)
{
    m_afElements[0] = xLHS.m_afElements[0] >= xRHS.m_afElements[0] ? xTrue.m_afElements[0] : xFalse.m_afElements[0];
    m_afElements[1] = xLHS.m_afElements[1] >= xRHS.m_afElements[1] ? xTrue.m_afElements[1] : xFalse.m_afElements[1];
    m_afElements[2] = xLHS.m_afElements[2] >= xRHS.m_afElements[2] ? xTrue.m_afElements[2] : xFalse.m_afElements[2];
    m_afElements[3] = xLHS.m_afElements[3] >= xRHS.m_afElements[3] ? xTrue.m_afElements[3] : xFalse.m_afElements[3];
}
// match: 0x01379D90
inline void Asura_AVector4::SelectGT(const Asura_AVector4 &xLHS, const Asura_AVector4 &xRHS, const Asura_AVector4 &xTrue, const Asura_AVector4 &xFalse)
{
    m_afElements[0] = xLHS.m_afElements[0] > xRHS.m_afElements[0] ? xTrue.m_afElements[0] : xFalse.m_afElements[0];
    m_afElements[1] = xLHS.m_afElements[1] > xRHS.m_afElements[1] ? xTrue.m_afElements[1] : xFalse.m_afElements[1];
    m_afElements[2] = xLHS.m_afElements[2] > xRHS.m_afElements[2] ? xTrue.m_afElements[2] : xFalse.m_afElements[2];
    m_afElements[3] = xLHS.m_afElements[3] > xRHS.m_afElements[3] ? xTrue.m_afElements[3] : xFalse.m_afElements[3];
}
// match: 0x0137A380
inline void Asura_AVector4::SelectLE(const Asura_AVector4 &xLHS, const Asura_AVector4 &xRHS, const Asura_AVector4 &xTrue, const Asura_AVector4 &xFalse)
{
    m_afElements[0] = xLHS.m_afElements[0] <= xRHS.m_afElements[0] ? xTrue.m_afElements[0] : xFalse.m_afElements[0];
    m_afElements[1] = xLHS.m_afElements[1] <= xRHS.m_afElements[1] ? xTrue.m_afElements[1] : xFalse.m_afElements[1];
    m_afElements[2] = xLHS.m_afElements[2] <= xRHS.m_afElements[2] ? xTrue.m_afElements[2] : xFalse.m_afElements[2];
    m_afElements[3] = xLHS.m_afElements[3] <= xRHS.m_afElements[3] ? xTrue.m_afElements[3] : xFalse.m_afElements[3];
}
// match: 0x0137A500
inline void Asura_AVector4::SelectLT(const Asura_AVector4 &xLHS, const Asura_AVector4 &xRHS, const Asura_AVector4 &xTrue, const Asura_AVector4 &xFalse)
{
    m_afElements[0] = xLHS.m_afElements[0] < xRHS.m_afElements[0] ? xTrue.m_afElements[0] : xFalse.m_afElements[0];
    m_afElements[1] = xLHS.m_afElements[1] < xRHS.m_afElements[1] ? xTrue.m_afElements[1] : xFalse.m_afElements[1];
    m_afElements[2] = xLHS.m_afElements[2] < xRHS.m_afElements[2] ? xTrue.m_afElements[2] : xFalse.m_afElements[2];
    m_afElements[3] = xLHS.m_afElements[3] < xRHS.m_afElements[3] ? xTrue.m_afElements[3] : xFalse.m_afElements[3];
}

// match: 0x0137A680
inline void Asura_AVector4::SelectEQ(const Asura_AVector4 &xLHS, const Asura_AVector4 &xRHS, const Asura_AVector4 &xTrue, const Asura_AVector4 &xFalse)
{
    m_afElements[0] = xLHS.m_afElements[0] == xRHS.m_afElements[0] ? xTrue.m_afElements[0] : xFalse.m_afElements[0];
    m_afElements[1] = xLHS.m_afElements[1] == xRHS.m_afElements[1] ? xTrue.m_afElements[1] : xFalse.m_afElements[1];
    m_afElements[2] = xLHS.m_afElements[2] == xRHS.m_afElements[2] ? xTrue.m_afElements[2] : xFalse.m_afElements[2];
    m_afElements[3] = xLHS.m_afElements[3] == xRHS.m_afElements[3] ? xTrue.m_afElements[3] : xFalse.m_afElements[3];
}

// match: 0x0137A820
inline void Asura_AVector4::SelectNE(const Asura_AVector4 &xLHS, const Asura_AVector4 &xRHS, const Asura_AVector4 &xTrue, const Asura_AVector4 &xFalse)
{
    m_afElements[0] = xLHS.m_afElements[0] != xRHS.m_afElements[0] ? xTrue.m_afElements[0] : xFalse.m_afElements[0];
    m_afElements[1] = xLHS.m_afElements[1] != xRHS.m_afElements[1] ? xTrue.m_afElements[1] : xFalse.m_afElements[1];
    m_afElements[2] = xLHS.m_afElements[2] != xRHS.m_afElements[2] ? xTrue.m_afElements[2] : xFalse.m_afElements[2];
    m_afElements[3] = xLHS.m_afElements[3] != xRHS.m_afElements[3] ? xTrue.m_afElements[3] : xFalse.m_afElements[3];
}
// match: 0x00B81230
inline void Asura_AVector4::operator=(const Asura_AVector4 &xOther)
{
    m_afElements[0] = xOther.m_afElements[0];
    m_afElements[1] = xOther.m_afElements[1];
    m_afElements[2] = xOther.m_afElements[2];
    m_afElements[3] = xOther.m_afElements[3];
}
// match: 0x0137A9C0
inline void Asura_AVector4::LoadAligned(const float *pfFloats)
{
    m_afElements[0] = pfFloats[0];
    m_afElements[1] = pfFloats[1];
    m_afElements[2] = pfFloats[2];
    m_afElements[3] = pfFloats[3];
}
// match: 0x0137AA30
inline void Asura_AVector4::LoadUnaligned(const float *pfFloats)
{
    m_afElements[0] = pfFloats[0];
    m_afElements[1] = pfFloats[1];
    m_afElements[2] = pfFloats[2];
    m_afElements[3] = pfFloats[3];
}
// match: 0x0137AAA0
inline void Asura_AVector4::StoreAligned(float *pfFloats) const
{
    pfFloats[0] = m_afElements[0];
    pfFloats[1] = m_afElements[1];
    pfFloats[2] = m_afElements[2];
    pfFloats[3] = m_afElements[3];
}
// match: 0x0137AB10
inline void Asura_AVector4::StoreUnaligned(float *pfFloats) const
{
    pfFloats[0] = m_afElements[0];
    pfFloats[1] = m_afElements[1];
    pfFloats[2] = m_afElements[2];
    pfFloats[3] = m_afElements[3];
}
// match: 0x0137AB80
inline void Asura_AVector4::StoreAlignedHalf(Asura_HalfFloat *pxHalves) const
{
    pxHalves[0] = m_afElements[0];
    pxHalves[1] = m_afElements[1];
    pxHalves[2] = m_afElements[2];
    pxHalves[3] = m_afElements[3];
}
// match: 0x0137B0A0
inline Asura_AVector4 Asura_AVector4::ComponentwiseProduct(const Asura_AVector4 &xOther) const
{
    return Asura_AVector4(m_afElements[0] * xOther.m_afElements[0], m_afElements[1] * xOther.m_afElements[1], m_afElements[2] * xOther.m_afElements[2], m_afElements[3] * xOther.m_afElements[3]);
}
// match: 0x0137B160
inline float Asura_AVector4::DotProduct3(const Asura_AVector4 &xOther) const
{
    return (m_afElements[0] * xOther.m_afElements[0]) + (m_afElements[1] * xOther.m_afElements[1]) + (m_afElements[2] * xOther.m_afElements[2]);
}
// match: 0x00B81300
inline float Asura_AVector4::DotProduct4(const Asura_AVector4 &xOther) const
{
    return (m_afElements[0] * xOther.m_afElements[0]) + (m_afElements[1] * xOther.m_afElements[1]) + (m_afElements[2] * xOther.m_afElements[2]) + (m_afElements[3] * xOther.m_afElements[3]);
}
// match: 0x0137B1D0
inline float Asura_AVector4::MagnitudeSquared() const
{
    return (m_afElements[0] * m_afElements[0]) + (m_afElements[1] * m_afElements[1]) + (m_afElements[2] * m_afElements[2]) + (m_afElements[3] * m_afElements[3]);
}
// match: 0x0137B250
inline float Asura_AVector4::Magnitude() const
{
    return Asura_Maths::Sqrt(MagnitudeSquared());
}
// match: 0x0137B2B0
inline void Asura_AVector4::Normalise()
{
    const float fMagnitude = Magnitude();

    *this /= fMagnitude;
}
// match: 0x0137B320
inline float Asura_AVector4::NormaliseReturningMagnitude()
{
    const float fMagnitude = Magnitude();

    if (fMagnitude == 0.0f) {

        return 0.0f;

    } else {

        *this /= fMagnitude;
        return fMagnitude;
    }
}










// match: 0x0137B3B0
inline void Asura_AVector4::Floor()
{
    m_afElements[0] = floorf(m_afElements[0]);
    m_afElements[1] = floorf(m_afElements[1]);
    m_afElements[2] = floorf(m_afElements[2]);
    m_afElements[3] = floorf(m_afElements[3]);
}
// match: 0x0137B470
inline void Asura_AVector4::Ceiling()
{
    m_afElements[0] = ceilf(m_afElements[0]);
    m_afElements[1] = ceilf(m_afElements[1]);
    m_afElements[2] = ceilf(m_afElements[2]);
    m_afElements[3] = ceilf(m_afElements[3]);
}
















// match: 0x0137B530
inline void Asura_AVector4::operator+=(const Asura_AVector4 &xOther)
{
    m_afElements[0] += xOther.m_afElements[0];
    m_afElements[1] += xOther.m_afElements[1];
    m_afElements[2] += xOther.m_afElements[2];
    m_afElements[3] += xOther.m_afElements[3];
}
// match: 0x00B815F0
inline void Asura_AVector4::operator-=(const Asura_AVector4 &xOther)
{
    m_afElements[0] -= xOther.m_afElements[0];
    m_afElements[1] -= xOther.m_afElements[1];
    m_afElements[2] -= xOther.m_afElements[2];
    m_afElements[3] -= xOther.m_afElements[3];
}
// match: 0x0137B830
inline void Asura_AVector4::operator*=(const float fScale)
{
    m_afElements[0] *= fScale;
    m_afElements[1] *= fScale;
    m_afElements[2] *= fScale;
    m_afElements[3] *= fScale;
}
// match: 0x0137B8D0
inline void Asura_AVector4::operator/=(const float fScale)
{
    m_afElements[0] /= fScale;
    m_afElements[1] /= fScale;
    m_afElements[2] /= fScale;
    m_afElements[3] /= fScale;
}
// match: 0x0137B970
inline Asura_AVector4 Asura_AVector4::operator-() const
{
    return Asura_AVector4(-m_afElements[0], -m_afElements[1], -m_afElements[2], -m_afElements[3]);
}
// match: 0x0137BA30
inline Asura_AVector4 Asura_AVector4::operator+(const Asura_AVector4 &xOther) const
{
    return Asura_AVector4(m_afElements[0] + xOther.m_afElements[0], m_afElements[1] + xOther.m_afElements[1], m_afElements[2] + xOther.m_afElements[2], m_afElements[3] + xOther.m_afElements[3]);
}
// match: 0x0137BAF0
inline Asura_AVector4 Asura_AVector4::operator-(const Asura_AVector4 &xOther) const
{
    return Asura_AVector4(m_afElements[0] - xOther.m_afElements[0], m_afElements[1] - xOther.m_afElements[1], m_afElements[2] - xOther.m_afElements[2], m_afElements[3] - xOther.m_afElements[3]);
}
// match: 0x0137BBB0
inline Asura_AVector4 Asura_AVector4::operator^(const Asura_AVector4 &xOther) const
{
    return Asura_AVector4(m_afElements[1] * xOther.m_afElements[2] - m_afElements[2] * xOther.m_afElements[1], m_afElements[2] * xOther.m_afElements[0] - m_afElements[0] * xOther.m_afElements[2], m_afElements[0] * xOther.m_afElements[1] - m_afElements[1] * xOther.m_afElements[0], 0.0f);
}
// match: 0x00B812A0
inline float Asura_AVector4::operator*(const Asura_AVector4 &xOther) const
{
    return DotProduct4(xOther);
}
// match: 0x0137BCB0
inline Asura_AVector4 Asura_AVector4::operator*(const float fScale) const
{
    return Asura_AVector4(m_afElements[0] * fScale, m_afElements[1] * fScale, m_afElements[2] * fScale, m_afElements[3] * fScale);
}
// match: 0x0137BFD0
inline Asura_AVector4 Asura_AVector4::operator/(const float fScale) const
{
    return Asura_AVector4(m_afElements[0] / fScale, m_afElements[1] / fScale, m_afElements[2] / fScale, m_afElements[3] / fScale);
}
// match: 0x0137C090
inline bool Asura_AVector4::operator==(const Asura_AVector4 &xOther) const
{
    return (m_afElements[0] == xOther.m_afElements[0]) && (m_afElements[1] == xOther.m_afElements[1]) && (m_afElements[2] == xOther.m_afElements[2]) && (m_afElements[3] == xOther.m_afElements[3]);
}
// match: 0x0137C150
inline bool Asura_AVector4::ApproximatelyEquals(const Asura_AVector4 &xOther, const float fEpsilon) const
{
    const Asura_AVector4 xDifference = *this - xOther;

    return xDifference.MagnitudeSquared() < fEpsilon;
}
// match: 0x0137C230
inline bool Asura_AVector4::operator!=(const Asura_AVector4 &xOther) const
{
    return (m_afElements[0] != xOther.m_afElements[0]) || (m_afElements[1] != xOther.m_afElements[1]) || (m_afElements[2] != xOther.m_afElements[2]) || (m_afElements[3] != xOther.m_afElements[3]);
}










// match: 0x0137C2F0
inline void Asura_AVector4::Max(const Asura_AVector4 &xV1, const Asura_AVector4 &xV2)
{
    m_afElements[0] = Asura_Maths::Max(xV1.m_afElements[0], xV2.m_afElements[0]);
    m_afElements[1] = Asura_Maths::Max(xV1.m_afElements[1], xV2.m_afElements[1]);
    m_afElements[2] = Asura_Maths::Max(xV1.m_afElements[2], xV2.m_afElements[2]);
    m_afElements[3] = Asura_Maths::Max(xV1.m_afElements[3], xV2.m_afElements[3]);
}
// match: 0x0137C3C0
inline void Asura_AVector4::Min(const Asura_AVector4 &xV1, const Asura_AVector4 &xV2)
{
    m_afElements[0] = Asura_Maths::Min(xV1.m_afElements[0], xV2.m_afElements[0]);
    m_afElements[1] = Asura_Maths::Min(xV1.m_afElements[1], xV2.m_afElements[1]);
    m_afElements[2] = Asura_Maths::Min(xV1.m_afElements[2], xV2.m_afElements[2]);
    m_afElements[3] = Asura_Maths::Min(xV1.m_afElements[3], xV2.m_afElements[3]);
}
// match: 0x00B79B20
inline float Asura_AVector4::GetX() const
{
    return m_afElements[0];
}
// match: 0x00B79B60
inline float Asura_AVector4::GetY() const
{
    return m_afElements[1];
}
// match: 0x00B79BA0
inline float Asura_AVector4::GetZ() const { return m_afElements[2]; }


// match: 0x00C62670
inline float Asura_AVector4::GetW() const
{
    return m_afElements[3];
}
// match: 0x0137C9F0
inline void Asura_AVector4::SetX(const float fX)
{
    m_afElements[0] = fX;
}
// match: 0x0137CA40
inline void Asura_AVector4::SetY(const float fY)
{
    m_afElements[1] = fY;
}
// match: 0x0137CA90
inline void Asura_AVector4::SetZ(const float fZ)
{
    m_afElements[2] = fZ;
}
// match: 0x00B816A0
inline void Asura_AVector4::SetW(const float fW)
{
    m_afElements[3] = fW;
}
// match: 0x00B81820
inline float Asura_AVector4::GetElement(const unsigned int uIndex) const
{
    return m_afElements[uIndex];
}
// match: 0x00C12360
inline void Asura_AVector4::SetElement(const unsigned int uIndex, const float fValue)
{
    m_afElements[uIndex] = fValue;
}
// match: 0x00B816F0
inline void Asura_AVector4::SetElements(const float fX, const float fY, const float fZ, const float fW)
{
    m_fX = fX;
    m_fY = fY;
    m_fZ = fZ;
    m_fW = fW;
}




// match: 0x00B80FA0
inline Asura_AMatrix4x4::Asura_AMatrix4x4()
{
}




// match: 0x00CC6500
inline Asura_AMatrix4x4::Asura_AMatrix4x4(const float fE11, const float fE12, const float fE13, const float fE14, const float fE21, const float fE22, const float fE23, const float fE24, const float fE31, const float fE32, const float fE33, const float fE34, const float fE41, const float fE42, const float fE43, const float fE44) { m_axColumns[0].SetElements(fE11, fE21, fE31, fE41); m_axColumns[1].SetElements(fE12, fE22, fE32, fE42); m_axColumns[2].SetElements(fE13, fE23, fE33, fE43); m_axColumns[3].SetElements(fE14, fE24, fE34, fE44); }





// match: 0x00B89590
inline Asura_AMatrix4x4::Asura_AMatrix4x4(const Asura_AMatrix4x4 &xOther)
{
    m_axColumns[0] = xOther.m_axColumns[0];
    m_axColumns[1] = xOther.m_axColumns[1];
    m_axColumns[2] = xOther.m_axColumns[2];
    m_axColumns[3] = xOther.m_axColumns[3];
}
// match: 0x00B89F20
inline Asura_AMatrix4x4::Asura_AMatrix4x4(const Asura_Matrix_3x3 &xRotation, const Asura_Vector_3 &xPosition)
{
    m_axColumns[0].SetElements(xRotation.e11, xRotation.e21, xRotation.e31, 0.0f);
    m_axColumns[1].SetElements(xRotation.e12, xRotation.e22, xRotation.e32, 0.0f);
    m_axColumns[2].SetElements(xRotation.e13, xRotation.e23, xRotation.e33, 0.0f);
    m_axColumns[3].SetElements(xPosition.GetX(), xPosition.GetY(), xPosition.GetZ(), 1.0f);
}
// match: 0x00B8A650
inline Asura_AMatrix4x4::Asura_AMatrix4x4(const Asura_Quat &xRotation, const Asura_Vector_3 &xPosition)
{
    const float fS = 2.0f;

    const float fXS = xRotation.x * fS;
    const float fYS = xRotation.y * fS;
    const float fZS = xRotation.z * fS;

    const float fWX = xRotation.w * fXS;
    const float fWY = xRotation.w * fYS;
    const float fWZ = xRotation.w * fZS;

    const float fXX = xRotation.x * fXS;
    const float fXY = xRotation.x * fYS;
    const float fXZ = xRotation.x * fZS;

    const float fYY = xRotation.y * fYS;
    const float fYZ = xRotation.y * fZS;
    const float fZZ = xRotation.z * fZS;


    m_axColumns[0].SetElements(1.0f - (fYY + fZZ), fXY + fWZ, fXZ - fWY, 0.0f);
    m_axColumns[1].SetElements(fXY - fWZ, 1.0f - (fXX + fZZ), fYZ + fWX, 0.0f);
    m_axColumns[2].SetElements(fXZ + fWY, fYZ - fWX, 1.0f - (fXX + fYY), 0.0f);
    m_axColumns[3].SetElements(xPosition.GetX(), xPosition.GetY(), xPosition.GetZ(), 1.0f);
}
// match: 0x0137F280
inline void Asura_AMatrix4x4::SetColumns(const Asura_AVector4 &xCol0, const Asura_AVector4 &xCol1, const Asura_AVector4 &xCol2, const Asura_AVector4 &xCol3)
{
    m_axColumns[0] = xCol0;
    m_axColumns[1] = xCol1;
    m_axColumns[2] = xCol2;
    m_axColumns[3] = xCol3;
}
// match: 0x0137F310
inline void Asura_AMatrix4x4::SetRows(const Asura_AVector4 &xRow0, const Asura_AVector4 &xRow1, const Asura_AVector4 &xRow2, const Asura_AVector4 &xRow3)
{
    SetRow0(xRow0);
    SetRow1(xRow1);
    SetRow2(xRow2);
    SetRow3(xRow3);
}
// match: 0x00B8A130
inline void Asura_AMatrix4x4::Identity()
{
    m_axColumns[0].SetElements(1.0f, 0.0f, 0.0f, 0.0f);
    m_axColumns[1].SetElements(0.0f, 1.0f, 0.0f, 0.0f);
    m_axColumns[2].SetElements(0.0f, 0.0f, 1.0f, 0.0f);
    m_axColumns[3].ZeroW1();
}
// match: 0x01384600
inline void Asura_AMatrix4x4::Zero()
{
    m_axColumns[0].ZeroW0();
    m_axColumns[1].ZeroW0();
    m_axColumns[2].ZeroW0();
    m_axColumns[3].ZeroW0();
}
// match: 0x00BA93C0
inline void Asura_AMatrix4x4::ToMatrix(Asura_Matrix_3x3 &xOrientation) const
{
    xOrientation.e11 = m_axColumns[0].GetX();
    xOrientation.e21 = m_axColumns[0].GetY();
    xOrientation.e31 = m_axColumns[0].GetZ();

    xOrientation.e12 = m_axColumns[1].GetX();
    xOrientation.e22 = m_axColumns[1].GetY();
    xOrientation.e32 = m_axColumns[1].GetZ();

    xOrientation.e13 = m_axColumns[2].GetX();
    xOrientation.e23 = m_axColumns[2].GetY();
    xOrientation.e33 = m_axColumns[2].GetZ();
}
// match: 0x0138A320
inline void Asura_AMatrix4x4::FromMatrix(const Asura_Matrix_3x3 &xOrientation)
{
    m_axColumns[0].SetElements(xOrientation.e11, xOrientation.e21, xOrientation.e31, 0.0f);
    m_axColumns[1].SetElements(xOrientation.e12, xOrientation.e22, xOrientation.e32, 0.0f);
    m_axColumns[2].SetElements(xOrientation.e13, xOrientation.e23, xOrientation.e33, 0.0f);
    m_axColumns[3].ZeroW1();
}

// match: 0x00B79A90
inline Asura_Vector_3 Asura_AMatrix4x4::GetTranslation() const {
    return Asura_Vector_3(m_axColumns[3].GetX(), m_axColumns[3].GetY(), m_axColumns[3].GetZ());
}





// match: 0x01389F20
inline Asura_AVector3 Asura_AMatrix4x4::GetATranslation() const
{
    return Asura_AVector3(m_axColumns[3].GetX(), m_axColumns[3].GetY(), m_axColumns[3].GetZ());
}
// match: 0x01389FB0
inline void Asura_AMatrix4x4::SetTranslation(const Asura_AVector3 &xTranslation)
{
    m_axColumns[3].SetElements(xTranslation.GetX(), xTranslation.GetY(), xTranslation.GetZ(), 1.0f);
}
// match: 0x0138A040
inline Asura_AVector4 Asura_AMatrix4x4::GetA4Translation() const
{
    return m_axColumns[3];
}
// match: 0x0138A0A0
inline void Asura_AMatrix4x4::SetTranslation(const Asura_AVector4 &xTranslation)
{
    m_axColumns[3] = xTranslation;
}
// match: 0x0137FBB0
inline Asura_AMatrix4x4 Asura_AMatrix4x4::operator-() const
{
    Asura_AMatrix4x4 xTemp;

    xTemp.SetColumns(-m_axColumns[0], -m_axColumns[1], -m_axColumns[2], -m_axColumns[3]);
    return xTemp;
}
// match: 0x00B81040
inline Asura_AVector4 Asura_AMatrix4x4::Apply(const Asura_AVector4 &xInput) const
{
    Asura_AVector4 axRows[4];
    axRows[0] = GetRow0();
    axRows[1] = GetRow1();
    axRows[2] = GetRow2();
    axRows[3] = GetRow3();
    return Asura_AVector4(axRows[0] * xInput, axRows[1] * xInput, axRows[2] * xInput, axRows[3] * xInput);
}




// match: 0x01381E00
inline void Asura_AMatrix4x4::ApplyToArray(const Asura_AVector4 *pxInput, const unsigned int uNumElements, Asura_AVector4 *pxOutput) const
{
    Asura_AVector4 axRows[4];


    axRows[0] = GetRow0();
    axRows[1] = GetRow1();
    axRows[2] = GetRow2();
    axRows[3] = GetRow3();

    for (unsigned int u = 0; u < uNumElements; ++u, ++pxInput, ++pxOutput) {


        pxOutput->SetElements(axRows[0] * *pxInput, axRows[1] * *pxInput, axRows[2] * *pxInput, axRows[3] * *pxInput);
    }
}
// match: 0x00B8A210
inline void Asura_AMatrix4x4::Apply(const Asura_AMatrix4x4 &xInput, Asura_AMatrix4x4 &xOutput) const
{
    Asura_AVector4 axRows[4];
    Asura_AVector4 axColumns[4];


    axRows[0] = GetRow0();
    axRows[1] = GetRow1();
    axRows[2] = GetRow2();
    axRows[3] = GetRow3();
    axColumns[0] = xInput.GetColumn0();
    axColumns[1] = xInput.GetColumn1();
    axColumns[2] = xInput.GetColumn2();
    axColumns[3] = xInput.GetColumn3();


    xOutput.SetColumn0(Asura_AVector4(axColumns[0] * axRows[0], axColumns[0] * axRows[1], axColumns[0] * axRows[2], axColumns[0] * axRows[3]));
    xOutput.SetColumn1(Asura_AVector4(axColumns[1] * axRows[0], axColumns[1] * axRows[1], axColumns[1] * axRows[2], axColumns[1] * axRows[3]));
    xOutput.SetColumn2(Asura_AVector4(axColumns[2] * axRows[0], axColumns[2] * axRows[1], axColumns[2] * axRows[2], axColumns[2] * axRows[3]));
    xOutput.SetColumn3(Asura_AVector4(axColumns[3] * axRows[0], axColumns[3] * axRows[1], axColumns[3] * axRows[2], axColumns[3] * axRows[3]));
}
// match: 0x013832B0
inline void Asura_AMatrix4x4::ApplyToArray(const Asura_AMatrix4x4 *pxInput, const unsigned int uNumElements, Asura_AMatrix4x4 *pxOutput) const
{
    Asura_AVector4 axRows[4];


    axRows[0] = GetRow0();
    axRows[1] = GetRow1();
    axRows[2] = GetRow2();
    axRows[3] = GetRow3();

    for (unsigned int u = 0; u < uNumElements; ++u, ++pxInput, ++pxOutput) {

        Asura_AVector4 axColumns[4];


        axColumns[0] = pxInput->GetColumn0();
        axColumns[1] = pxInput->GetColumn1();
        axColumns[2] = pxInput->GetColumn2();
        axColumns[3] = pxInput->GetColumn3();


        pxOutput->SetColumn0(Asura_AVector4(axColumns[0] * axRows[0], axColumns[0] * axRows[1], axColumns[0] * axRows[2], axColumns[0] * axRows[3]));
        pxOutput->SetColumn1(Asura_AVector4(axColumns[1] * axRows[0], axColumns[1] * axRows[1], axColumns[1] * axRows[2], axColumns[1] * axRows[3]));
        pxOutput->SetColumn2(Asura_AVector4(axColumns[2] * axRows[0], axColumns[2] * axRows[1], axColumns[2] * axRows[2], axColumns[2] * axRows[3]));
        pxOutput->SetColumn3(Asura_AVector4(axColumns[3] * axRows[0], axColumns[3] * axRows[1], axColumns[3] * axRows[2], axColumns[3] * axRows[3]));
    }
}
// match: 0x00C11DA0
inline float Asura_AMatrix4x4::Cofactor(const unsigned int uRow, const unsigned int uCol) const
{
    static const unsigned int aauIndices[4][3] = { {1, 2, 3}, {0, 2, 3}, {0, 1, 3}, {0, 1, 2} };
    const unsigned int *puRowsToUse = aauIndices[uRow];
    const unsigned int *puColsToUse = aauIndices[uCol];


    const float fA = GetElement(puRowsToUse[0], puColsToUse[0]);
    const float fB = GetElement(puRowsToUse[0], puColsToUse[1]);
    const float fC = GetElement(puRowsToUse[0], puColsToUse[2]);

    const float fD = GetElement(puRowsToUse[1], puColsToUse[0]);
    const float fE = GetElement(puRowsToUse[1], puColsToUse[1]);
    const float fF = GetElement(puRowsToUse[1], puColsToUse[2]);

    const float fG = GetElement(puRowsToUse[2], puColsToUse[0]);
    const float fH = GetElement(puRowsToUse[2], puColsToUse[1]);
    const float fI = GetElement(puRowsToUse[2], puColsToUse[2]);

    return (fA * fE * fI + fD * fH * fC + fG * fB * fF) -
           (fA * fH * fF + fD * fB * fI + fG * fE * fC);
}
// match: 0x00C11F80
inline float Asura_AMatrix4x4::Determinant() const
{
    const float fElement00 = GetElement(0, 0);
    const float fElement01 = GetElement(0, 1);
    const float fElement02 = GetElement(0, 2);
    const float fElement03 = GetElement(0, 3);

    const float fCofactor00 = Cofactor(0, 0);
    const float fCofactor01 = Cofactor(0, 1);
    const float fCofactor02 = Cofactor(0, 2);
    const float fCofactor03 = Cofactor(0, 3);

    return fElement00 * fCofactor00 - fElement01 * fCofactor01 + fElement02 * fCofactor02 - fElement03 * fCofactor03;
}
// match: 0x00C11B90
inline void Asura_AMatrix4x4::Invert(Asura_AMatrix4x4 &xOther) const
{
    const float fDeterminant = Determinant();
    const float fOneOverDeterminant = 1.0f / fDeterminant;
    Asura_AMatrix4x4 xResult; // NOTE: the original constructs xResult but writes directly to xOther.


    ASURA_ASSERT(fDeterminant != 0.f, "Trying to calculate the inverse of a non-invertable matrix");
    for (int iRow = 0; iRow < 4; ++iRow) {

        for (int iCol = 0; iCol < 4; ++iCol) {

            const float fSign = ((iRow + iCol) & 1) == 0 ? 1.0f : -1.0f;
            const float fCofactor = Cofactor(iRow, iCol);

            xOther.SetElement(iCol, iRow, fSign * fCofactor * fOneOverDeterminant);
        }
    }
}
// match: 0x00C11AF0
inline void Asura_AMatrix4x4::Invert()
{
    Asura_AMatrix4x4 xTemp(*this);

    xTemp.Invert(*this);
}
// match: 0x00B81380
inline void Asura_AMatrix4x4::InvertOrthogonal(Asura_AMatrix4x4 &xOther) const
{
    xOther.m_axColumns[0].SetElements(m_axColumns[0].GetX(), m_axColumns[1].GetX(), m_axColumns[2].GetX(), 0.0f);
    xOther.m_axColumns[1].SetElements(m_axColumns[0].GetY(), m_axColumns[1].GetY(), m_axColumns[2].GetY(), 0.0f);
    xOther.m_axColumns[2].SetElements(m_axColumns[0].GetZ(), m_axColumns[1].GetZ(), m_axColumns[2].GetZ(), 0.0f);
    xOther.m_axColumns[3].ZeroW1();
    xOther.m_axColumns[3] -= m_axColumns[3] * xOther;
    xOther.m_axColumns[3].SetW(1.0f);
}



// match: 0x00C12080
inline void Asura_AMatrix4x4::InvertOrthogonal()
{
    Asura_AMatrix4x4 xTemp(*this);

    xTemp.InvertOrthogonal(*this);
}
// match: 0x013816E0
inline void Asura_AMatrix4x4::Transpose(Asura_AMatrix4x4 &xOther) const
{
    xOther.SetRows(m_axColumns[0], m_axColumns[1], m_axColumns[2], m_axColumns[3]);
}
// match: 0x01381750
inline void Asura_AMatrix4x4::Transpose()
{
    Asura_AMatrix4x4 xTemp(*this);

    xTemp.Transpose(*this);
}
// match: 0x013841D0
inline Asura_AMatrix4x4 Asura_AMatrix4x4::operator*(const float fScale) const
{
    Asura_AMatrix4x4 xTemp(*this);

    xTemp.m_axColumns[0] *= fScale;
    xTemp.m_axColumns[1] *= fScale;
    xTemp.m_axColumns[2] *= fScale;
    xTemp.m_axColumns[3] *= fScale;
    return xTemp;
}












// match: 0x00B897B0
inline void Asura_AMatrix4x4::operator=(const Asura_AMatrix4x4 &xM)
{
    m_axColumns[0] = xM.m_axColumns[0];
    m_axColumns[1] = xM.m_axColumns[1];
    m_axColumns[2] = xM.m_axColumns[2];
    m_axColumns[3] = xM.m_axColumns[3];
}
// match: 0x013842C0
inline void Asura_AMatrix4x4::operator*=(const float fScale)
{
    m_axColumns[0] *= fScale;
    m_axColumns[1] *= fScale;
    m_axColumns[2] *= fScale;
    m_axColumns[3] *= fScale;
}










// match: 0x0137F3A0
inline bool Asura_AMatrix4x4::operator==(const Asura_AMatrix4x4 &xOther) const
{
    return (m_axColumns[0] == xOther.m_axColumns[0]) &&
           (m_axColumns[1] == xOther.m_axColumns[1]) &&
           (m_axColumns[2] == xOther.m_axColumns[2]) &&
           (m_axColumns[3] == xOther.m_axColumns[3]);
}
// match: 0x0137F480
inline bool Asura_AMatrix4x4::ApproximatelyEquals(const Asura_AMatrix4x4 &xOther, const float fEpsilon) const
{
    return (m_axColumns[0].ApproximatelyEquals(xOther.m_axColumns[0], fEpsilon)) &&
           (m_axColumns[1].ApproximatelyEquals(xOther.m_axColumns[1], fEpsilon)) &&
           (m_axColumns[2].ApproximatelyEquals(xOther.m_axColumns[2], fEpsilon)) &&
           (m_axColumns[3].ApproximatelyEquals(xOther.m_axColumns[3], fEpsilon));
}
// match: 0x013880C0
inline bool Asura_AMatrix4x4::operator!=(const Asura_AMatrix4x4 &xOther) const
{
    return (m_axColumns[0] != xOther.m_axColumns[0]) ||
           (m_axColumns[1] != xOther.m_axColumns[1]) ||
           (m_axColumns[2] != xOther.m_axColumns[2]) ||
           (m_axColumns[3] != xOther.m_axColumns[3]);
}
// match: 0x00C12120
inline float Asura_AMatrix4x4::GetElement(const unsigned int uRow, const unsigned int uCol) const
{
    ASURA_ASSERT(uRow <= 3, "Invalid matrix row index passed to Asura_AMatrix4x4::GetElement");
    ASURA_ASSERT(uCol <= 3, "Invalid matrix column index passed to Asura_AMatrix4x4::GetElement");
    return m_axColumns[uCol].GetElement(uRow);
}
// match: 0x00C12240
inline void Asura_AMatrix4x4::SetElement(const unsigned int uRow, const unsigned int uCol, const float fValue)
{
    ASURA_ASSERT(uRow <= 3, "Invalid matrix row index passed to Asura_AMatrix4x4::SetElement");
    ASURA_ASSERT(uCol <= 3, "Invalid matrix column index passed to Asura_AMatrix4x4::SetElement");
    m_axColumns[uCol].SetElement(uRow, fValue);
}
// match: 0x0137F590
inline Asura_AVector4 Asura_AMatrix4x4::GetColumn(const unsigned int uColumnIndex) const
{
    ASURA_ASSERT(uColumnIndex <= 3, "Invalid matrix column index passed to Asura_AMatrix4x4::GetColumn");
    return m_axColumns[uColumnIndex];
}
// match: 0x00B8A9D0
inline Asura_AVector4 Asura_AMatrix4x4::GetColumn0() const
{
    return m_axColumns[0];
}
// match: 0x00B8AAB0
inline Asura_AVector4 Asura_AMatrix4x4::GetColumn1() const
{
    return m_axColumns[1];
}
// match: 0x00B8AB10
inline Asura_AVector4 Asura_AMatrix4x4::GetColumn2() const
{
    return m_axColumns[2];
}
// match: 0x00B8AB70
inline Asura_AVector4 Asura_AMatrix4x4::GetColumn3() const
{
    return m_axColumns[3];
}



// match: 0x00B8ABD0
inline void Asura_AMatrix4x4::SetColumn0(const Asura_AVector4 &xCol0)
{
    m_axColumns[0] = xCol0;
}
// match: 0x00B8AC30
inline void Asura_AMatrix4x4::SetColumn1(const Asura_AVector4 &xCol1)
{
    m_axColumns[1] = xCol1;
}
// match: 0x00B8AC90
inline void Asura_AMatrix4x4::SetColumn2(const Asura_AVector4 &xCol2)
{
    m_axColumns[2] = xCol2;
}
// match: 0x00B8ACF0
inline void Asura_AMatrix4x4::SetColumn3(const Asura_AVector4 &xCol3)
{
    m_axColumns[3] = xCol3;
}
// match: 0x0137F650
inline Asura_AVector4 Asura_AMatrix4x4::GetRow(const unsigned int uRowIndex) const
{
    ASURA_ASSERT(uRowIndex <= 3, "Invalid matrix row index passed to Asura_AMatrix4x4::GetRow");

    return Asura_AVector4(m_axColumns[0].GetElement(uRowIndex), m_axColumns[1].GetElement(uRowIndex), m_axColumns[2].GetElement(uRowIndex), m_axColumns[3].GetElement(uRowIndex));
}
// match: 0x00B81770
inline Asura_AVector4 Asura_AMatrix4x4::GetRow0() const
{
    return Asura_AVector4(m_axColumns[0].GetElement(0), m_axColumns[1].GetElement(0), m_axColumns[2].GetElement(0), m_axColumns[3].GetElement(0));
}
// match: 0x00B81870
inline Asura_AVector4 Asura_AMatrix4x4::GetRow1() const
{
    return Asura_AVector4(m_axColumns[0].GetElement(1), m_axColumns[1].GetElement(1), m_axColumns[2].GetElement(1), m_axColumns[3].GetElement(1));
}
// match: 0x00B81920
inline Asura_AVector4 Asura_AMatrix4x4::GetRow2() const
{
    return Asura_AVector4(m_axColumns[0].GetElement(2), m_axColumns[1].GetElement(2), m_axColumns[2].GetElement(2), m_axColumns[3].GetElement(2));
}
// match: 0x00B819D0
inline Asura_AVector4 Asura_AMatrix4x4::GetRow3() const
{
    return Asura_AVector4(m_axColumns[0].GetElement(3), m_axColumns[1].GetElement(3), m_axColumns[2].GetElement(3), m_axColumns[3].GetElement(3));
}










// match: 0x0137F760
inline void Asura_AMatrix4x4::SetRow0(const Asura_AVector4 &xRow0)
{
    m_axColumns[0].SetElement(0, xRow0.GetElement(0));
    m_axColumns[1].SetElement(0, xRow0.GetElement(1));
    m_axColumns[2].SetElement(0, xRow0.GetElement(2));
    m_axColumns[3].SetElement(0, xRow0.GetElement(3));
}
// match: 0x0137F830
inline void Asura_AMatrix4x4::SetRow1(const Asura_AVector4 &xRow1)
{
    m_axColumns[0].SetElement(1, xRow1.GetElement(0));
    m_axColumns[1].SetElement(1, xRow1.GetElement(1));
    m_axColumns[2].SetElement(1, xRow1.GetElement(2));
    m_axColumns[3].SetElement(1, xRow1.GetElement(3));
}
// match: 0x0137F900
inline void Asura_AMatrix4x4::SetRow2(const Asura_AVector4 &xRow2)
{
    m_axColumns[0].SetElement(2, xRow2.GetElement(0));
    m_axColumns[1].SetElement(2, xRow2.GetElement(1));
    m_axColumns[2].SetElement(2, xRow2.GetElement(2));
    m_axColumns[3].SetElement(2, xRow2.GetElement(3));
}
// match: 0x0137F9D0
inline void Asura_AMatrix4x4::SetRow3(const Asura_AVector4 &xRow3)
{
    m_axColumns[0].SetElement(3, xRow3.GetElement(0));
    m_axColumns[1].SetElement(3, xRow3.GetElement(1));
    m_axColumns[2].SetElement(3, xRow3.GetElement(2));
    m_axColumns[3].SetElement(3, xRow3.GetElement(3));
}
// match: 0x0138CAA0
inline void Asura_AMatrix4x4::LoadColsAligned(const float *pfFloats)
{
    m_axColumns[0].LoadAligned(pfFloats);
    m_axColumns[1].LoadAligned(pfFloats + 4);
    m_axColumns[2].LoadAligned(pfFloats + 8);
    m_axColumns[3].LoadAligned(pfFloats + 12);
}
// match: 0x0138CB40
inline void Asura_AMatrix4x4::LoadRowsAligned(const float *pfFloats)
{
    LoadColsAligned(pfFloats);
    Transpose();
}
// match: 0x0138CBA0
inline void Asura_AMatrix4x4::LoadColsUnaligned(const float *pfFloats)
{
    m_axColumns[0].LoadUnaligned(pfFloats);
    m_axColumns[1].LoadUnaligned(pfFloats + 4);
    m_axColumns[2].LoadUnaligned(pfFloats + 8);
    m_axColumns[3].LoadUnaligned(pfFloats + 12);
}
// match: 0x0138CC40
inline void Asura_AMatrix4x4::LoadRowsUnaligned(const float *pfFloats)
{
    LoadColsUnaligned(pfFloats);
    Transpose();
}
// match: 0x0138CCA0
inline void Asura_AMatrix4x4::StoreColsAligned(float *pfFloats) const
{
    m_axColumns[0].StoreAligned(pfFloats);
    m_axColumns[1].StoreAligned(pfFloats + 4);
    m_axColumns[2].StoreAligned(pfFloats + 8);
    m_axColumns[3].StoreAligned(pfFloats + 12);
}
// match: 0x0138CD40
inline void Asura_AMatrix4x4::StoreRowsAligned(float *pfFloats) const
{
    Asura_AMatrix4x4 xTemp;
    Transpose(xTemp);
    xTemp.StoreColsAligned(pfFloats);
}

// match: 0x0138CDF0
inline void Asura_AMatrix4x4::StoreColsUnaligned(float *pfFloats) const
{
    m_axColumns[0].StoreUnaligned(pfFloats);
    m_axColumns[1].StoreUnaligned(pfFloats + 4);
    m_axColumns[2].StoreUnaligned(pfFloats + 8);
    m_axColumns[3].StoreUnaligned(pfFloats + 12);
}
// match: 0x0138CE90
inline void Asura_AMatrix4x4::StoreRowsUnaligned(float *pfFloats) const
{
    Asura_AMatrix4x4 xTemp;
    Transpose(xTemp);
    xTemp.StoreColsUnaligned(pfFloats);
}


// match: 0x00C123B0
inline void Asura_AMatrix4x4::SetPerspectiveForLH(const float fFovYRadians, const float fAspectRatio, const float fZNear, const float fZFar)
{
    ASURA_ASSERT(fAspectRatio != 0.0f, "Aspect ratio is 0.");
    ASURA_ASSERTF(fZNear < fZFar, "Near z (%3.3f) must be < far z (%3.3f).", fZNear, fZFar);


    const float fH = Asura_Maths::Tangent(Pi * 0.5f - fFovYRadians * 0.5f);
    const float fW = fH / fAspectRatio;

    const float fRcpRange = 1.0f / (fZFar - fZNear);

    const float fT1 = fZFar * fRcpRange;
    const float fT2 = -fZNear * fT1;




    m_axColumns[0].SetElements(fW, 0.0f, 0.0f, 0.0f);
    m_axColumns[1].SetElements(0.0f, -fH, 0.0f, 0.0f);
    m_axColumns[2].SetElements(0.0f, 0.0f, fT1, 1.0f);
    m_axColumns[3].SetElements(0.0f, 0.0f, fT2, 0.0f);
}

// match: 0x01148BB0
inline void Asura_AMatrix4x4::SetOrthographicForLH(const float fWidth, const float fHeight, const float fZNear, const float fZFar)
{
    ASURA_ASSERT(fWidth != 0.0f && fHeight != 0, "Width or height is 0.");
    ASURA_ASSERTF(fZNear < fZFar, "Near z (%3.3f) must be < far z (%3.3f).", fZNear, fZFar);
    const float fW = 2.0f / fWidth;
    const float fH = 2.0f / fHeight;
    const float fRcpRange = 1.0f / (fZFar - fZNear);
    const float fT1 = fRcpRange;
    const float fT2 = -fZNear * fRcpRange;
    m_axColumns[0].SetElements(fW, 0.0f, 0.0f, 0.0f);
    m_axColumns[1].SetElements(0.0f, -fH, 0.0f, 0.0f);
    m_axColumns[2].SetElements(0.0f, 0.0f, fT1, 0.0f);
    m_axColumns[3].SetElements(0.0f, 0.0f, fT2, 1.0f);
}
class Asura_Bounding_Box;
class Asura_Ray {
public:














    // match: 0x00B55050
    Asura_Ray(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection)
    {
        m_xRayOriginX = _mm_set_ps1(xRayOrigin.x);
        m_xRayOriginY = _mm_set_ps1(xRayOrigin.y);
        m_xRayOriginZ = _mm_set_ps1(xRayOrigin.z);

        m_xInvRayDirX = _mm_set_ps1(1.0f / xRayDirection.x);
        m_xInvRayDirY = _mm_set_ps1(1.0f / xRayDirection.y);
        m_xInvRayDirZ = _mm_set_ps1(1.0f / xRayDirection.z);
    }




    // match: 0x00B55A50
    __m128 GetRayOriginX() const { return m_xRayOriginX; }
    // match: 0x00B55AC0
    __m128 GetRayOriginY() const { return m_xRayOriginY; }
    // match: 0x00B55B30
    __m128 GetRayOriginZ() const { return m_xRayOriginZ; }
    // match: 0x00B55BA0
    __m128 GetInvRayDirX() const { return m_xInvRayDirX; }
    // match: 0x00B55C10
    __m128 GetInvRayDirY() const { return m_xInvRayDirY; }
    // match: 0x00B55C80
    __m128 GetInvRayDirZ() const { return m_xInvRayDirZ; }
private:
    __m128 m_xRayOriginX;
    __m128 m_xRayOriginY;
    __m128 m_xRayOriginZ;
    __m128 m_xInvRayDirX;
    __m128 m_xInvRayDirY;
    __m128 m_xInvRayDirZ;
};
class Asura_QuadAABB {
public:



    // match: 0x00B54600
    void Set(const Asura_Bounding_Box &xAABB)
    {
        m_xMinX = _mm_set_ps1(xAABB.MinX);
        m_xMaxX = _mm_set_ps1(xAABB.MaxX);

        m_xMinY = _mm_set_ps1(xAABB.MinY);
        m_xMaxY = _mm_set_ps1(xAABB.MaxY);

        m_xMinZ = _mm_set_ps1(xAABB.MinZ);
        m_xMaxZ = _mm_set_ps1(xAABB.MaxZ);
    }



    // match: 0x00B4F7E0
    void Set(const Asura_Bounding_Box &xAABB0, const Asura_Bounding_Box &xAABB1, const Asura_Bounding_Box &xAABB2, const Asura_Bounding_Box &xAABB3)
    {
        m_xMinX = _mm_set_ps(xAABB3.MinX, xAABB2.MinX, xAABB1.MinX, xAABB0.MinX);
        m_xMaxX = _mm_set_ps(xAABB3.MaxX, xAABB2.MaxX, xAABB1.MaxX, xAABB0.MaxX);

        m_xMinY = _mm_set_ps(xAABB3.MinY, xAABB2.MinY, xAABB1.MinY, xAABB0.MinY);
        m_xMaxY = _mm_set_ps(xAABB3.MaxY, xAABB2.MaxY, xAABB1.MaxY, xAABB0.MaxY);

        m_xMinZ = _mm_set_ps(xAABB3.MinZ, xAABB2.MinZ, xAABB1.MinZ, xAABB0.MinZ);
        m_xMaxZ = _mm_set_ps(xAABB3.MaxZ, xAABB2.MaxZ, xAABB1.MaxZ, xAABB0.MaxZ);
    }



    // match: 0x00B54760
    unsigned int TestAABBs(const Asura_QuadAABB &xOther) const
    {
        const __m128 xMinX = _mm_max_ps(m_xMinX, xOther.m_xMinX);
        const __m128 xMinY = _mm_max_ps(m_xMinY, xOther.m_xMinY);
        const __m128 xMinZ = _mm_max_ps(m_xMinZ, xOther.m_xMinZ);
        const __m128 xMaxX = _mm_min_ps(m_xMaxX, xOther.m_xMaxX);
        const __m128 xMaxY = _mm_min_ps(m_xMaxY, xOther.m_xMaxY);
        const __m128 xMaxZ = _mm_min_ps(m_xMaxZ, xOther.m_xMaxZ);

        const __m128 xResultX = _mm_cmpge_ps(xMaxX, xMinX);
        const __m128 xResultY = _mm_cmpge_ps(xMaxY, xMinY);
        const __m128 xResultZ = _mm_cmpge_ps(xMaxZ, xMinZ);

        const __m128 xResult = _mm_and_ps(_mm_and_ps(xResultX, xResultY), xResultZ);

        return _mm_movemask_ps(xResult) & 0xf;
    }










    // match: 0x00B551E0
    unsigned int TestRay(const Asura_Ray &xRay, float fMaxDistance) const
    {
        const __m128 xRayOriginX = xRay.GetRayOriginX();
        const __m128 xRayOriginY = xRay.GetRayOriginY();
        const __m128 xRayOriginZ = xRay.GetRayOriginZ();
        const __m128 xInvRayDirX = xRay.GetInvRayDirX();
        const __m128 xInvRayDirY = xRay.GetInvRayDirY();
        const __m128 xInvRayDirZ = xRay.GetInvRayDirZ();

        const __m128 xZero = _mm_setzero_ps();
        __m128 xMin = xZero;
        __m128 xMax = _mm_set_ps1(fMaxDistance);

        {
            const __m128 xF0 = _mm_sub_ps(m_xMinX, xRayOriginX);
            const __m128 xF1 = _mm_sub_ps(m_xMaxX, xRayOriginX);

            __m128 xP0 = _mm_mul_ps(xF0, xInvRayDirX);
            __m128 xP1 = _mm_mul_ps(xF1, xInvRayDirX);

            xP0 = _mm_and_ps(xP0, _mm_cmpneq_ps(xF0, xZero));
            xP1 = _mm_and_ps(xP1, _mm_cmpneq_ps(xF1, xZero));

            const __m128 xMinX = _mm_min_ps(xP0, xP1);
            const __m128 xMaxX = _mm_max_ps(xP0, xP1);

            xMin = _mm_max_ps(xMin, xMinX);
            xMax = _mm_min_ps(xMax, xMaxX);
        }

        {
            const __m128 xF0 = _mm_sub_ps(m_xMinY, xRayOriginY);
            const __m128 xF1 = _mm_sub_ps(m_xMaxY, xRayOriginY);

            __m128 xP0 = _mm_mul_ps(xF0, xInvRayDirY);
            __m128 xP1 = _mm_mul_ps(xF1, xInvRayDirY);

            xP0 = _mm_and_ps(xP0, _mm_cmpneq_ps(xF0, xZero));
            xP1 = _mm_and_ps(xP1, _mm_cmpneq_ps(xF1, xZero));

            const __m128 xMinY = _mm_min_ps(xP0, xP1);
            const __m128 xMaxY = _mm_max_ps(xP0, xP1);

            xMin = _mm_max_ps(xMin, xMinY);
            xMax = _mm_min_ps(xMax, xMaxY);
        }

        {
            const __m128 xF0 = _mm_sub_ps(m_xMinZ, xRayOriginZ);
            const __m128 xF1 = _mm_sub_ps(m_xMaxZ, xRayOriginZ);

            __m128 xP0 = _mm_mul_ps(xF0, xInvRayDirZ);
            __m128 xP1 = _mm_mul_ps(xF1, xInvRayDirZ);

            xP0 = _mm_and_ps(xP0, _mm_cmpneq_ps(xF0, xZero));
            xP1 = _mm_and_ps(xP1, _mm_cmpneq_ps(xF1, xZero));

            const __m128 xMinZ = _mm_min_ps(xP0, xP1);
            const __m128 xMaxZ = _mm_max_ps(xP0, xP1);

            xMin = _mm_max_ps(xMin, xMinZ);
            xMax = _mm_min_ps(xMax, xMaxZ);
        }

        const __m128 xResult = _mm_cmpge_ps(xMax, xMin);

        return _mm_movemask_ps(xResult) & 0xf;
    }
    void GetAABB(Asura_Bounding_Box &, unsigned int) const;
private:
    __m128 m_xMinX;
    __m128 m_xMinY;
    __m128 m_xMinZ;
    __m128 m_xMaxX;
    __m128 m_xMaxY;
    __m128 m_xMaxZ;
};
Asura_AVector4 operator*(const Asura_AVector4 &, const Asura_AMatrix4x4 &);























// match: 0x0114FDD0
inline void Asura_QuadAABB::GetAABB(Asura_Bounding_Box &xAABB, unsigned int uIndex) const
{
    float *pfValues = const_cast<float *>(m_xMinX.m128_f32);
    xAABB.MinX = pfValues[uIndex];
    xAABB.MinY = pfValues[uIndex + 4];
    xAABB.MinZ = pfValues[uIndex + 8];
    xAABB.MaxX = pfValues[uIndex + 12];
    xAABB.MaxY = pfValues[uIndex + 16];
    xAABB.MaxZ = pfValues[uIndex + 20];
}
