#pragma once

#include <math.h>
#include <xmmintrin.h>

#include "Core/Asura_HalfFloat.h"
#include "Core/Asura_Reference_VectorMaths.h"
#include "Core/Asura_PC_VectorMaths.h"


























namespace Asura_Maths {
// match: 0x00D674E0
static inline float Power(float fVal, float fPower)
{

    return powf(fVal, fPower);
}

// match: 0x0134FB60
static inline float DegToRad(float deg) {
    return deg * DegToRadConstant;
}
// match: 0x0115BA20
static inline float RadToDeg(float rad)
{
    return rad * RadToDegConstant;
}


// match: 0x00CE7EE0
template <typename T>
static inline T Max(const T &tA, const T &tB)
{
    return (tA > tB) ? tA : tB;
}
// match: 0x00CE5F00
template <typename T>
static inline T Min(const T &tA, const T &tB)
{
    return (tA < tB) ? tA : tB;
}
// match: 0x00B5F3B0
static inline float Abs(float f)
{
    return fabsf(f);
}
// match: 0x012F57D0
static inline int Abs(int a)
{
    if (a < 0) {

        return -a;

    } else {

        return a;
    }
}
// match: 0x012F6AF0
static inline float Sign(float a)
{
    if (a > 0.0f) {

        return 1.0f;

    } else if (a < 0.0f) {

        return -1.0f;

    } else {

        return 0.0f;
    }
}
// match: 0x012F6B60
static inline int Sign(int a)
{
    if (a > 0) {

        return 1;

    } else if (a < 0) {

        return -1;

    } else {

        return 0;
    }
}
// match: 0x01302A70
static inline unsigned int GetFloorLog2(unsigned int uValue)
{
    unsigned int uLog2 = 0;
    unsigned int uNext = 2;

    while (uNext <= uValue)
    {
        uNext <<= 1;
        ++uLog2;
    }

    return uLog2;
}
// match: 0x00BE1660
static inline unsigned int GetCeilLog2(unsigned int uValue)
{
    unsigned int uLog2 = 0;
    unsigned int uCmp = 1;

    while (uCmp < uValue)
    {
        uCmp <<= 1;
        uLog2++;
    }

    return uLog2;
}
// match: 0x01302E70
static inline unsigned int GetFloorPow2(unsigned int uValueOld)
{
    if (uValueOld <= 1) {

        return uValueOld;
    }

    unsigned int uNShift = 0;
    unsigned int uValue = uValueOld;

    for (; uValue; uValue >>= 1, ++uNShift) {}

    unsigned int uValueNew = 1u << (uNShift - 1);
    if (uValueOld < uValueNew) {

        uValueNew >>= 1;
    }

    return uValueNew;
}
// match: 0x01303110
static inline unsigned int GetCeilPow2(unsigned int uValueOld)
{
    if (uValueOld <= 1) {

        return uValueOld;
    }

    unsigned int uNShift = 0;
    unsigned int uValue = uValueOld;

    for (; uValue; uValue >>= 1, ++uNShift) {}

    unsigned int uValueNew = 1u << (uNShift - 1);
    if (uValueNew < uValueOld) {

        uValueNew <<= 1;
    }

    return uValueNew;
}


// match: 0x0115CD60
static inline float Sine(float angle)
{
    return sinf(angle);
}
// match: 0x0115CDC0
static inline float Cosine(float angle)
{
    return cosf(angle);
}
// match: 0x0115BC20
static inline float Tangent(float angle)
{
    return tanf(angle);
}
// match: 0x0115BAC0
static inline float ArcSine(float sine)
{
    return asinf(sine);
}
// match: 0x0134FD60
static inline float ArcCosine(float cosine) {
    return acosf(cosine);
}
// match: 0x0115BB20
static inline float ArcTangent(float x, float y) {
    return atan2f(x, y);
}
// match: 0x00BD29A0
// RULE-EXCEPTION: R18, original PC x86 SinCos helper uses inline __asm fsincos (PDB flags 0x228)
static inline void SinCos(float fAngle, float &fOutputSine, float &fOutputCos)
{
    float c;
    float s;
    __asm
    {






        fld fAngle
        fsincos
        fstp c
        fstp s
    }

    fOutputCos = c;
    fOutputSine = s;

}


// match: 0x0134FE90
static inline void SinCos2(float fAngle1, float fAngle2, float &fOutputSine1, float &fOutputCos1, float &fOutputSine2, float &fOutputCos2) {
    SinCos(fAngle1, fOutputSine1, fOutputCos1);
    SinCos(fAngle2, fOutputSine2, fOutputCos2);
}

// match: 0x0115BB80
static inline float Sqrt(float f)
{





    _mm_store_ss(&f, _mm_sqrt_ss(_mm_load_ss(&f)));
    return f;

}

// match: 0x01350C40
static inline float InvSqrt(float f) {



    _mm_store_ss(&f, _mm_sqrt_ss(_mm_load_ss(&f)));
    f = 1.0f / f;

    return f;
}


// match: 0x00D6BB90
static inline int FloatToInt(float f)
{
    return _mm_cvtss_si32(_mm_load_ss(&f));
}






// match: 0x01244390
static inline int FloatToInt_Near(float f)
{
    return _mm_cvtss_si32(_mm_load_ss(&f));
}

// match: 0x011E5410
static inline int FloatToInt_Chop(float f)
{
    return _mm_cvttss_si32(_mm_load_ss(&f));
}

// match: 0x01211E70
static inline int FloatToInt_Ceil(float f)
{
    return FloatToInt(ceilf(f));
}



// match: 0x00CE8140
static inline double FtoD(float f)
{
    return f;
}






// match: 0x011718C0
static inline float Floor(float f)
{
    return floorf(f);
}

// match: 0x00D67640
static inline float Ceil(float f)
{
    return ceilf(f);
}

// match: 0x01171860
static inline float Round(float f)
{
    return Floor(f + 0.5f);
}

// match: 0x013014B0
static inline float FloatMod(float fX, float fY)
{
    ASURA_ASSERT(Asura_Maths::Abs(fY) > 1.0e-30f, "tiny or zero (invalid) argument to fmodf");
    return fmodf(fX, fY);
}

// match: 0x00CFF1A0
static inline float AngleToRange(float fAngle, float fMin, float fMax)
{

    const float fRange = fMax - fMin;

    const float fReturnAngle = fmodf(fAngle, fRange);

    if (fReturnAngle < fMin) { return fReturnAngle + fRange; }

    if (fReturnAngle >= fMax) { return fReturnAngle - fRange; }

    return fReturnAngle;
}
// match: 0x00CFF120
static inline float RadiansToZeroCentredRange(float fRadians) { return AngleToRange(fRadians, -Pi, Pi); }

}

namespace Asura_Maths {
// match: 0x01307950
static inline float RadiansToZeroMinimumRange(float fRadians)
{
    return AngleToRange(fRadians, 0.0f, Pi * 2.0f);
}
// match: 0x01301C80
static inline bool IsNaN(const float fNum)
{
    return fNum != fNum;
}
}
// match: 0x00B76120
inline void Asura_Matrix_3x3::Transpose() {
    float t;

    t = e12;
    e12 = e21;
    e21 = t;

    t = e13;
    e13 = e31;
    e31 = t;

    t = e23;
    e23 = e32;
    e32 = t;
}
// match: 0x00B761F0
inline Asura_Vector_3 Asura_Matrix_3x3::ApplyTranspose(const Asura_Vector_3 &xVec) const
{


    return Asura_Vector_3(e11 * xVec.x + e21 * xVec.y + e31 * xVec.z, e12 * xVec.x + e22 * xVec.y + e32 * xVec.z, e13 * xVec.x + e23 * xVec.y + e33 * xVec.z);
}
// match: 0x00B709F0
inline void Asura_Matrix_3x3::Identity()
{
    e11 = e22 = e33 = 1.0f;
    e12 = e13 = e21 = e23 = e31 = e32 = 0.0f;
}
// match: 0x00B74D40
inline Asura_Matrix_3x3 Asura_Matrix_3x3::operator*(const Asura_Matrix_3x3 &m) const
{
    Asura_Matrix_3x3 result;

    result.e11 = e11 * m.e11 + e12 * m.e21 + e13 * m.e31;
    result.e21 = e21 * m.e11 + e22 * m.e21 + e23 * m.e31;
    result.e31 = e31 * m.e11 + e32 * m.e21 + e33 * m.e31;

    result.e12 = e11 * m.e12 + e12 * m.e22 + e13 * m.e32;
    result.e22 = e21 * m.e12 + e22 * m.e22 + e23 * m.e32;
    result.e32 = e31 * m.e12 + e32 * m.e22 + e33 * m.e32;

    result.e13 = e11 * m.e13 + e12 * m.e23 + e13 * m.e33;
    result.e23 = e21 * m.e13 + e22 * m.e23 + e23 * m.e33;
    result.e33 = e31 * m.e13 + e32 * m.e23 + e33 * m.e33;

    return result;
}

// match: 0x01315C40
inline Asura_Matrix_3x3 Asura_Matrix_3x3::operator*(const float s) const
{
    Asura_Matrix_3x3 result;

    result.e11 = e11 * s;
    result.e21 = e21 * s;
    result.e31 = e31 * s;

    result.e12 = e12 * s;
    result.e22 = e22 * s;
    result.e32 = e32 * s;

    result.e13 = e13 * s;
    result.e23 = e23 * s;
    result.e33 = e33 * s;

    return result;
}

// match: 0x00CA2250
inline Asura_Vector_2::Asura_Vector_2(const Asura_Vector_2 &v)
{
    x = v.x;
    y = v.y;
}
// match: 0x00B7BE90
inline Asura_Vector_2::Asura_Vector_2(float x0, float y0)
{
    x = x0;
    y = y0;
}










// match: 0x00F71F10
inline Asura_Vector_2 Asura_Vector_2::operator*(float fScale) const {
    return Asura_Vector_2(x * fScale, y * fScale);
}
// match: 0x00D5C520
inline Asura_Vector_2 Asura_Vector_2::operator+(const Asura_Vector_2 &v) const
{
    return Asura_Vector_2(x + v.x, y + v.y);
}
// match: 0x00D57F00
inline void Asura_Vector_2::operator+=(const Asura_Vector_2 &v) {
    x += v.x;
    y += v.y;
}

// match: 0x00F71FA0
inline Asura_Vector_2 Asura_Vector_2::operator-(const Asura_Vector_2 &v) const {
    return Asura_Vector_2(x - v.x, y - v.y);
}

// match: 0x00F8AFE0
inline void Asura_Vector_2::operator-=(const Asura_Vector_2 &xOther) {
    x -= xOther.x;
    y -= xOther.y;
}




// match: 0x01308900
inline void Asura_Vector_2::operator/=(float f)
{
    float fInv = 1.0f / f;
    x *= fInv;
    y *= fInv;
}

// match: 0x0103DB00
inline bool Asura_Vector_2::operator==(const Asura_Vector_2 &v) const {
    return x == v.x && y == v.y;
}

// match: 0x00FAFA40
inline bool Asura_Vector_2::operator!=(const Asura_Vector_2 &v) const {
    return x != v.x || y != v.y;
}

// match: 0x00F8B050
inline float Asura_Vector_2::operator*(const Asura_Vector_2 &xOther) const
{
    return (x * xOther.x) + (y * xOther.y);
}






























// match: 0x01218D00
inline Asura_Vector_2 &Asura_Vector_2::RandomVector(Asura_RandomGenerator *pxRNG)
{
    do {
        x = pxRNG->GetFloat(-1.0f, 1.0f);
        y = pxRNG->GetFloat(-1.0f, 1.0f);
    } while (x * x + y * y > 1.0f);
    return *this;
}







// match: 0x01218DD0
inline Asura_Vector_2 &Asura_Vector_2::RandomDirection(Asura_RandomGenerator *pxRNG)
{
    float fLength2;
    do {
        x = pxRNG->GetFloat(-1.0f, 1.0f);
        y = pxRNG->GetFloat(-1.0f, 1.0f);
        fLength2 = x * x + y * y;
    } while (fLength2 > 1.0f || 0.01f > fLength2);
    fLength2 = 1.0f / Asura_Maths::Sqrt(fLength2);
    x *= fLength2;
    y *= fLength2;
    return *this;
}



// match: 0x00F8B0B0
inline float Asura_Vector_2::MagnitudeSquared() const
{
    return (x * x) + (y * y);
}

// match: 0x00C97080
inline void Asura_Vector_2::Zero() {
    x = y = 0.0f;
}



// match: 0x01186F30
inline Asura_Vector_3::Asura_Vector_3(const float *fPtr)
{
    x = fPtr[0];
    y = fPtr[1];
    z = fPtr[2];
}
// match: 0x00B3FAD0
inline Asura_Vector_3::Asura_Vector_3(const Asura_Vector_3 &v)
{
    x = v.x;
    y = v.y;
    z = v.z;
}
// match: 0x00B3D1A0
inline Asura_Vector_3::Asura_Vector_3(float x0, float y0, float z0)
{
    x = x0;
    y = y0;
    z = z0;
}

// match: 0x00B3BF10
inline void Asura_Vector_3::operator=(const Asura_Vector_3 &v)
{
    x = v.x;
    y = v.y;
    z = v.z;
}
// match: 0x00B67370
inline void Asura_Vector_3::operator+=(const Asura_Vector_3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
}
// match: 0x00B76330
inline void Asura_Vector_3::operator-=(const Asura_Vector_3 &v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
}
// match: 0x00B40C30
inline void Asura_Vector_3::operator*=(float f) {
    x *= f;
    y *= f;
    z *= f;
}
// match: 0x00B61AB0
inline void Asura_Vector_3::operator/=(float f) {
    float fInv = 1.0f / f;
    x *= fInv;
    y *= fInv;
    z *= fInv;
}

// match: 0x00B67F80
inline Asura_Vector_3 Asura_Vector_3::operator-() const
{
    return Asura_Vector_3(-x, -y, -z);
}

// match: 0x00B3DC30
inline Asura_Vector_3 Asura_Vector_3::operator+(const Asura_Vector_3 &v) const
{
    return Asura_Vector_3(x + v.x, y + v.y, z + v.z);
}
// match: 0x00B3D0F0
inline Asura_Vector_3 Asura_Vector_3::operator-(const Asura_Vector_3 &v) const {
    return Asura_Vector_3(x - v.x, y - v.y, z - v.z);
}
// match: 0x00B3EAF0
inline Asura_Vector_3 Asura_Vector_3::operator*(float f) const {
    return Asura_Vector_3(x * f, y * f, z * f);
}
// match: 0x00B75990
inline Asura_Vector_3 Asura_Vector_3::operator/(float f) const {
    float fInv = 1.0f / f;
    return Asura_Vector_3(x * fInv, y * fInv, z * fInv);
}
// match: 0x00B40CC0
inline Asura_Vector_3 Asura_Vector_3::operator^(const Asura_Vector_3 &v) const
{
    return Asura_Vector_3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
}
// match: 0x00B3DFF0
inline float Asura_Vector_3::operator*(const Asura_Vector_3 &v) const
{
    return x * v.x + y * v.y + z * v.z;
}
// match: 0x00B3F950
inline Asura_Vector_3 Asura_Vector_3::operator*(const Asura_Matrix_3x3 &m) const
{
    Asura_Vector_3 result;

    result.x = m.e11 * x + m.e12 * y + m.e13 * z;
    result.y = m.e21 * x + m.e22 * y + m.e23 * z;
    result.z = m.e31 * x + m.e32 * y + m.e33 * z;

    return result;
}
// match: 0x00B5EEB0
inline bool Asura_Vector_3::operator==(const Asura_Vector_3 &v) const {
    return x == v.x && y == v.y && z == v.z;
}
// match: 0x00B3FB40
inline bool Asura_Vector_3::ApproximatelyEquals(const Asura_Vector_3 &v, float epsilon) const
{
    Asura_Vector_3 delta;
    delta.x = x - v.x;
    delta.y = y - v.y;
    delta.z = z - v.z;

    return delta.x * delta.x + delta.y * delta.y + delta.z * delta.z < epsilon;

}
// match: 0x00B617C0
inline bool Asura_Vector_3::operator!=(const Asura_Vector_3 &v) const {
    return !(x == v.x && y == v.y && z == v.z);
}

// match: 0x01025320
inline Asura_Vector_3 Asura_Vector_3::Vector_Multiply(const Asura_Vector_3 &v1) const {
    return Asura_Vector_3(v1.x * x, v1.y * y, v1.z * z);
}



// match: 0x01188310
inline Asura_Vector_3 &Asura_Vector_3::RandomDirection(Asura_RandomGenerator *pxRNG)
{
    float fLength2;
    do
    {




        x = pxRNG->GetFloat(-1.0f, 1.0f);
        y = pxRNG->GetFloat(-1.0f, 1.0f);
        z = pxRNG->GetFloat(-1.0f, 1.0f);

        fLength2 = x * x + y * y + z * z;

    } while (fLength2 > 1.0f || 0.01f > fLength2);

    fLength2 = 1.0f / Asura_Maths::Sqrt(fLength2);

    x *= fLength2;
    y *= fLength2;
    z *= fLength2;


    return *this;
}



// match: 0x01218FB0
inline Asura_Vector_3 &Asura_Vector_3::RandomVector(Asura_RandomGenerator *pxRNG)
{



    do {
        x = pxRNG->GetFloat(-1.0f, 1.0f);
        y = pxRNG->GetFloat(-1.0f, 1.0f);
        z = pxRNG->GetFloat(-1.0f, 1.0f);

    } while (x * x + y * y + z * z > 1.0f);


    return *this;
}

// match: 0x00B3EB90
inline float Asura_Vector_3::MagnitudeSquared() const
{
    return x * x + y * y + z * z;
}
// match: 0x00B3D2F0
inline float Asura_Vector_3::Magnitude() const
{
    return Asura_Maths::Sqrt(x * x + y * y + z * z);
}
// match: 0x00B3D210
inline float Asura_Vector_3::Normalise()
{
    const float m = Magnitude();

    if (m == 0.0f) { return m; }

    const float rm = 1.0f / m;
    x *= rm;
    y *= rm;
    z *= rm;

    return m;
}
// match: 0x00B3D670
inline void Asura_Vector_3::Zero()
{
    x = y = z = 0.0f;
}

// match: 0x00BD93B0
inline Asura_Euler_3::Asura_Euler_3(float x0, float y0, float z0)
{
    x = x0;
    y = y0;
    z = z0;
}

// match: 0x00F7FE10
inline void Asura_Euler_3::operator+=(const Asura_Euler_3 &xEuler)
{
    x += xEuler.x;
    y += xEuler.y;
    z += xEuler.z;
}
// match: 0x01319B30
inline void Asura_Euler_3::operator-=(const Asura_Euler_3 &xEuler) {
    x -= xEuler.x;
    y -= xEuler.y;
    z -= xEuler.z;
}
// match: 0x00DA48E0
inline void Asura_Euler_3::operator*=(float f)
{
    x *= f;
    y *= f;
    z *= f;
}
// match: 0x00DA4970
inline void Asura_Euler_3::operator/=(float f)
{
    float fInv = 1.0f / f;
    x *= fInv;
    y *= fInv;
    z *= fInv;
}






// match: 0x00CFF250
inline Asura_Euler_3 Asura_Euler_3::operator+(const Asura_Euler_3 &xEuler) const {
    return Asura_Euler_3(x + xEuler.x, y + xEuler.y, z + xEuler.z);
}
// match: 0x00CFF300
inline Asura_Euler_3 Asura_Euler_3::operator-(const Asura_Euler_3 &xEuler) const {
    return Asura_Euler_3(x - xEuler.x, y - xEuler.y, z - xEuler.z);
}
// match: 0x00CFF3B0
inline Asura_Euler_3 Asura_Euler_3::operator*(float f) const {
    return Asura_Euler_3(x * f, y * f, z * f);
}
// match: 0x01319BC0
inline Asura_Euler_3 Asura_Euler_3::operator/(float f) const {
    float fInv = 1.0f / f;
    return Asura_Euler_3(x * fInv, y * fInv, z * fInv);
}
// match: 0x00C0EEE0
inline void Asura_Euler_3::ToMatrix(Asura_Matrix_3x3 &m) const
{
    float s1, c1;
    float s2, c2;
    float s3, c3;



    Asura_Maths::SinCos(x, s1, c1);
    Asura_Maths::SinCos(y, s2, c2);
    Asura_Maths::SinCos(z, s3, c3);









    m.e11 = c2 * c3 + s1 * s2 * s3;
    m.e12 = -c2 * s3 + s1 * s2 * c3;
    m.e13 = c1 * s2;

    m.e21 = c1 * s3;
    m.e22 = c1 * c3;
    m.e23 = -s1;

    m.e31 = -s2 * c3 + s1 * c2 * s3;
    m.e32 = s2 * s3 + s1 * c2 * c3;
    m.e33 = c1 * c2;
}

// match: 0x00C0F560
inline void Asura_Euler_3::FromMatrix(const Asura_Matrix_3x3 &m) {
    float sx = -m.e23;

    if (sx < 1.0f) {

        if (sx > -1.0f) {


            x = Asura_Maths::ArcSine(sx);
            y = Asura_Maths::ArcTangent(m.e13, m.e33);
            z = Asura_Maths::ArcTangent(m.e21, m.e22);

        } else {








            x = -Pi * 0.5f;
            y = Asura_Maths::ArcTangent(-m.e31, m.e11);
            z = 0.0f;
        }

    } else {








        x = Pi * 0.5f;
        y = Asura_Maths::ArcTangent(m.e12, m.e32);
        z = 0.0f;
    }
}
// match: 0x00C0F990
inline void Asura_Euler_3::Zero()
{
    x = y = z = 0.0f;
}




// match: 0x00B76590
inline Asura_Quat::Asura_Quat(float x0, float y0, float z0, float w0)
{
    x = x0;
    y = y0;
    z = z0;
    w = w0;
}
// match: 0x00B43910
inline void Asura_Quat::Identity()
{
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
    w = 1.0f;
}
// match: 0x00B7A530
inline void Asura_Quat::Invert()
{
    x = -x;
    y = -y;
    z = -z;
}
// match: 0x00BAAFF0
inline Asura_Quat Asura_Quat::operator*(float f) const
{
    return Asura_Quat(x * f, y * f, z * f, w * f);
}
// match: 0x0131BAA0
inline Asura_Quat Asura_Quat::operator-() const
{
    return Asura_Quat(-x, -y, -z, -w);
}
// match: 0x00BAB0B0
inline Asura_Quat Asura_Quat::operator+(const Asura_Quat &q) const
{
    return Asura_Quat(x + q.x, y + q.y, z + q.z, w + q.w);
}
// match: 0x00BD0300
inline bool Asura_Quat::ApproximatelyEquals(const Asura_Quat &q, float epsilon) const
{
    float cos_omega = q.w * w + q.x * x + q.y * y + q.z * z;
    return Asura_Maths::Abs(cos_omega) >= 1.0f - epsilon;
}

// match: 0x00C87760
inline bool Asura_Quat::operator==(const Asura_Quat &q) const {
    return x == q.x && y == q.y && z == q.z && w == q.w;
}
// match: 0x00BBD3E0
inline float Asura_Quat::MagnitudeSquared() const
{
    return (x * x) + (y * y) + (z * z) + (w * w);
}
// match: 0x00B3FDF0
inline void Asura_Quat::ToMatrix(Asura_Matrix_3x3 &m) const
{
    float s, xs, ys, zs, wx, wy, wz, xx, xy, xz, yy, yz, zz;

    s = 2.0f;

    xs = x * s;
    ys = y * s;
    zs = z * s;

    wx = w * xs;
    wy = w * ys;
    wz = w * zs;

    xx = x * xs;
    xy = x * ys;
    xz = x * zs;

    yy = y * ys;
    yz = y * zs;
    zz = z * zs;

    m.e11 = 1.0f - (yy + zz);
    m.e21 = xy + wz;
    m.e31 = xz - wy;

    m.e12 = xy - wz;
    m.e22 = 1.0f - (xx + zz);
    m.e32 = yz + wx;

    m.e13 = xz + wy;
    m.e23 = yz - wx;
    m.e33 = 1.0f - (xx + yy);
}
// match: 0x00BD9420
inline void Asura_Quat::ToEuler(Asura_Euler_3 &xEuler) const
{




    float fXX = x * x;
    float fYY = y * y;
    float fZZ = z * z;

    float fXY = x * y;
    float fXZ = x * z;
    float fYZ = y * z;
    float fWX = w * x;
    float fWY = w * y;
    float fWZ = w * z;





    float fSineX = (fWX - fYZ) * 2.0f;

    if (fSineX <= -1.0f)
    {
        xEuler.x = -Pi * 0.5f;
    }
    else if (fSineX >= 1.0f)
    {
        xEuler.x = Pi * 0.5f;
    }
    else
    {
        xEuler.x = Asura_Maths::ArcSine(fSineX);
    }



    xEuler.y = Asura_Maths::ArcTangent((fXZ + fWY) * 2.0f, 1.0f - (fXX + fYY) * 2.0f);

    xEuler.z = Asura_Maths::ArcTangent((fXY + fWZ) * 2.0f, 1.0f - (fXX + fZZ) * 2.0f);
}

// match: 0x00BD9860
inline void Asura_Quat::FromEuler(const Asura_Euler_3 &e)
{
    float fCx, fCy, fCz, fSx, fSy, fSz;
    Asura_Maths::SinCos(e.x * 0.5f, fSx, fCx);
    Asura_Maths::SinCos(e.y * 0.5f, fSy, fCy);
    Asura_Maths::SinCos(e.z * 0.5f, fSz, fCz);


    w = fCx * fCy * fCz + fSx * fSy * fSz;
    x = fSx * fCy * fCz + fCx * fSy * fSz;
    y = fCx * fSy * fCz - fSx * fCy * fSz;
    z = fCx * fCy * fSz - fSx * fSy * fCz;
}



// match: 0x00B439A0
inline void Asura_Quat::FromMatrix(const Asura_Matrix_3x3 &m)
{
    const int X = 0;
    const int Y = 1;
    const int Z = 2;
    const int W = 3;



    const int nxt[3] = { Y, Z,
                         X };

    float trace;
    float s;
    trace = m[X][X] + m[Y][Y] + m[Z][Z];

    if (trace > 0.0f) {

        s = Asura_Maths::Sqrt(trace + 1.0f);
        w = s * 0.5f;
        s = 0.5f / s;

        x = (m[Z][Y] - m[Y][Z]) * s;
        y = (m[X][Z] - m[Z][X]) * s;
        z = (m[Y][X] - m[X][Y]) * s;

    } else {

        int i, j, k;
        float q[4];

        i = X;
        if (m[Y][Y] > m[X][X]) { i = Y; }
        if (m[Z][Z] > m[i][i]) { i = Z; }
        j = nxt[i];
        k = nxt[j];

        s = Asura_Maths::Sqrt(m[i][i] - (m[j][j] + m[k][k]) + 1.0f);

        q[i] = s * 0.5f;
        s = 0.5f / s;
        q[W] = (m[k][j] - m[j][k]) * s;
        q[j] = (m[j][i] + m[i][j]) * s;
        q[k] = (m[k][i] + m[i][k]) * s;

        x = q[X];
        y = q[Y];
        z = q[Z];
        w = q[W];
    }
}


// match: 0x00C11260
inline void Asura_Quat::FromRotation(float angle, const Asura_Vector_3 &axis)
{
    angle *= 0.5f;
    float s = Asura_Maths::Sine(angle);
    x = axis.x * s;
    y = axis.y * s;
    z = axis.z * s;
    w = Asura_Maths::Cosine(angle);
}

// match: 0x00B750F0
inline Asura_Vector_3 Asura_Quat::RotateVector(const Asura_Vector_3 &xPoint) const {
















    Asura_Vector_3 xQuatVector(x, y, z);

    return Asura_Vector_3(((xQuatVector ^ xPoint) * w + xQuatVector * (xQuatVector * xPoint) + xPoint * (w * w - 0.5f)) * 2.0f);
}
// match: 0x00B763C0
inline Asura_Quat Asura_Quat::operator*(const Asura_Quat &q) const
{
    Asura_Vector_3 v1(x, y, z);
    Asura_Vector_3 v2(q.x, q.y, q.z);
    Asura_Vector_3 temp = v1 * q.w + v2 * w + (v1 ^ v2);

    return Asura_Quat(temp.x, temp.y, temp.z, w * q.w - (v1 * v2));
}
// match: 0x00BAB170
inline void Asura_Quat::Normalise()
{
    const float m = Asura_Maths::Sqrt(x * x + y * y + z * z + w * w);

    if (m > 0.0f)
    {
        const float rm = 1.0f / m;
        x *= rm;
        y *= rm;
        z *= rm;
        w *= rm;
    }
}
// match: 0x00BAB2C0
inline float Asura_Quat::Dot(const Asura_Quat &q2) const
{
    return x * q2.x + y * q2.y + z * q2.z + w * q2.w;
}

// match: 0x00BAAC70
inline void Asura_Quat::Slerp(const Asura_Quat &input1, const Asura_Quat &input2, float l)
{
    float sclp;
    float sclq;
    float cosom;
    float omega;
    float sinom;
    bool bNegateInput2;
    cosom = input1.Dot(input2);

    if (cosom > 0.0f) {

        bNegateInput2 = false;


    } else {

        bNegateInput2 = true;
        cosom = -cosom;
    }

    if (cosom < 0.999450684f) {

        omega = Asura_Maths::ArcCosine(cosom);
        sinom = Asura_Maths::Sine(omega);

        sclp = Asura_Maths::Sine((1.0f - l) * omega) / sinom;
        sclq = Asura_Maths::Sine(l * omega) / sinom;


    } else {

        sclp = 1.0f - l;
        sclq = l;
    }

    if (bNegateInput2) { sclq = -sclq; }

    *this = input1 * sclp + input2 * sclq;
    Normalise();

}
// match: 0x00BAD630
inline void Asura_Quat::NLerp(const Asura_Quat &xInput1, const Asura_Quat &xInput2, float fDist)
{


    float fCosOmega = xInput1.Dot(xInput2);
    float fSign = fCosOmega >= 0.0f ? 1.0f : -1.0f;
    *this = xInput1 * (1.0f - fDist) + xInput2 * (fDist * fSign);
    Normalise();
}
























// match: 0x00C32D10
inline void Asura_Comp_Quat::ToQuat(Asura_Quat &xQuat) const
{
    float yaw = ((m_uBits & 0x1ff00000) >> 20) * 0.00613592332f;
    if (yaw > 1.5708f) { yaw = 1.5708f; }
    float pitch = ((m_uBits & 0x000ff800) >> 11) * 0.00613592332f;
    if (pitch > 1.5708f) { pitch = 1.5708f; }
    xQuat.w = (m_uBits & 0x7ff) * (1.0f / 1024.0f);
    if (xQuat.w >= 1.0f) {

        xQuat.x = 0.0f;
        xQuat.y = 0.0f;
        xQuat.z = 0.0f;
        xQuat.w = 1.0f;
    }
    else {

        float fCosPitch = Asura_Maths::Cosine(pitch);
        xQuat.x = Asura_Maths::Sine(yaw) * fCosPitch;
        xQuat.y = Asura_Maths::Sine(pitch);
        xQuat.z = Asura_Maths::Cosine(yaw) * fCosPitch;
        if (m_uBits & 0x80000000) { xQuat.x = -xQuat.x; }
        if (m_uBits & 0x40000000) { xQuat.y = -xQuat.y; }
        if (m_uBits & 0x20000000) { xQuat.z = -xQuat.z; }
        float length = Asura_Maths::Sqrt(1.0f - xQuat.w * xQuat.w);
        xQuat.x *= length;
        xQuat.y *= length;
        xQuat.z *= length;
    }
}


// match: 0x01243EE0
inline void Asura_Comp_Quat::FromQuat(const Asura_Quat &xQuat)
{
    Asura_Vector_3 v;
    v.x = xQuat.x;
    v.y = xQuat.y;
    v.z = xQuat.z;
    v.Normalise();

    if (xQuat.w > 0.0f) {

        m_uBits = (xQuat.x > 0.0f ? 0 : 1) << 31;
        m_uBits |= (xQuat.y > 0.0f ? 0 : 1) << 30;
        m_uBits |= (xQuat.z > 0.0f ? 0 : 1) << 29;

    } else {

        m_uBits = (xQuat.x < 0.0f ? 0 : 1) << 31;
        m_uBits |= (xQuat.y < 0.0f ? 0 : 1) << 30;
        m_uBits |= (xQuat.z < 0.0f ? 0 : 1) << 29;
    }

    unsigned int yaw = Asura_Maths::FloatToInt_Near(Asura_Maths::ArcTangent(Asura_Maths::Abs(v.x), Asura_Maths::Abs(v.z)) * (512.0f / 3.14159265f));
    m_uBits |= (yaw << 20) & 0x1FF00000;

    unsigned int pitch = Asura_Maths::FloatToInt_Near(Asura_Maths::ArcSine(Asura_Maths::Abs(v.y)) * (512.0f / 3.14159265f));
    m_uBits |= (pitch << 11) & 0x000FF800;

    unsigned int w = Asura_Maths::FloatToInt_Near(Asura_Maths::Abs(xQuat.w) * 1024.0f);
    m_uBits |= w & 0x7FF;
}




const float fSQRT_2 = 1.41421356f;
const float fONE_OVER_SQRT_2 = 1.0f / fSQRT_2;

// match: 0x00B40060
inline void Asura_Comp_Quat_Fast::ToQuat(Asura_Quat &xQuat) const {

    const unsigned int uOffset = m_uBits & 3;

    const float fValue0 = ((m_uBits & 0xffc00000) >> 22) * ((fONE_OVER_SQRT_2 * 2.0f) / 1022.0f) - fONE_OVER_SQRT_2;
    const float fValue1 = ((m_uBits & 0x003ff000) >> 12) * ((fONE_OVER_SQRT_2 * 2.0f) / 1022.0f) - fONE_OVER_SQRT_2;
    const float fValue2 = ((m_uBits & 0x00000ffc) >> 2) * ((fONE_OVER_SQRT_2 * 2.0f) / 1022.0f) - fONE_OVER_SQRT_2;

    const float fValue3Squared = 1.0f - fValue0 * fValue0 - fValue1 * fValue1 - fValue2 * fValue2;
    const float fValue3 = fValue3Squared > 0.0f ? Asura_Maths::Sqrt(fValue3Squared) : 0.0f;

    float *const pfArray = &xQuat.x;
    pfArray[uOffset & 3] = fValue0;
    pfArray[(uOffset + 1) & 3] = fValue1;
    pfArray[(uOffset + 2) & 3] = fValue2;
    pfArray[(uOffset + 3) & 3] = fValue3;
}

// match: 0x00BBCED0
inline void Asura_Comp_Quat_Fast::FromQuat(const Asura_Quat &xQuat) {

    const float fEpsilon = 0.01f;
    const float fMagnitude = xQuat.MagnitudeSquared();
    ASURA_ASSERT((1.f - fEpsilon) < fMagnitude && fMagnitude < (1.f + fEpsilon), "Quat must be normalised");


    Asura_Quat xAbsQuat(Asura_Maths::Abs(xQuat.x), Asura_Maths::Abs(xQuat.y), Asura_Maths::Abs(xQuat.z), Asura_Maths::Abs(xQuat.w));
    const float fLargestValue = Asura_Maths::Max(Asura_Maths::Max(xAbsQuat.x, xAbsQuat.y), Asura_Maths::Max(xAbsQuat.z, xAbsQuat.w));
    if (fLargestValue == xAbsQuat.x) { m_uBits = 1; }
    else if (fLargestValue == xAbsQuat.y) { m_uBits = 2; }
    else if (fLargestValue == xAbsQuat.z) { m_uBits = 3; }
    else if (fLargestValue == xAbsQuat.w) { m_uBits = 0; }

    float fValue0, fValue1, fValue2, fValue3;
    const float *pfArray = &xQuat.x;
    fValue0 = pfArray[m_uBits & 3];
    fValue1 = pfArray[(m_uBits + 1) & 3];
    fValue2 = pfArray[(m_uBits + 2) & 3];
    fValue3 = pfArray[(m_uBits + 3) & 3];

    if (fValue3 < 0.0f) {

        fValue0 = -fValue0;
        fValue1 = -fValue1;
        fValue2 = -fValue2;
    }




    m_uBits |= Asura_Maths::FloatToInt_Near((fONE_OVER_SQRT_2 + fValue0) * (fSQRT_2 * 1022.0f / 2.0f)) << 22;
    m_uBits |= Asura_Maths::FloatToInt_Near((fONE_OVER_SQRT_2 + fValue1) * (fSQRT_2 * 1022.0f / 2.0f)) << 12;
    m_uBits |= Asura_Maths::FloatToInt_Near((fONE_OVER_SQRT_2 + fValue2) * (fSQRT_2 * 1022.0f / 2.0f)) << 2;
}









































































// match: 0x00B4F710
inline Asura_Vector_3 Asura_Bounding_Box::CalculateCentre() const
{


    return Asura_Vector_3((MinX + MaxX) * 0.5f, (MinY + MaxY) * 0.5f, (MinZ + MaxZ) * 0.5f);
}

// match: 0x00B3BF80
inline void Asura_Bounding_Box::Reset()
{

    MinX = LargeFloat;
    MinY = LargeFloat;
    MinZ = LargeFloat;

    MaxX = -LargeFloat;
    MaxY = -LargeFloat;
    MaxZ = -LargeFloat;
}
// match: 0x00B43EB0
inline void Asura_Bounding_Box::Set(const Asura_Vector_3 &v)
{
    if (v.x > MaxX) MaxX = v.x;
    if (v.y > MaxY) MaxY = v.y;
    if (v.z > MaxZ) MaxZ = v.z;

    if (v.x < MinX) MinX = v.x;
    if (v.y < MinY) MinY = v.y;
    if (v.z < MinZ) MinZ = v.z;
}
// match: 0x00B4F600
inline void Asura_Bounding_Box::Set(const Asura_Bounding_Box &bb)
{
    if (bb.MaxX > MaxX) MaxX = bb.MaxX;
    if (bb.MaxY > MaxY) MaxY = bb.MaxY;
    if (bb.MaxZ > MaxZ) MaxZ = bb.MaxZ;

    if (bb.MinX < MinX) MinX = bb.MinX;
    if (bb.MinY < MinY) MinY = bb.MinY;
    if (bb.MinZ < MinZ) MinZ = bb.MinZ;
}






// match: 0x00B80830
inline Asura_Vector_3 Asura_Bounding_Box::CalculateExtents() const
{
    return Asura_Vector_3(MaxX - MinX, MaxY - MinY, MaxZ - MinZ);
}

// match: 0x00CD3F70
inline bool Asura_Bounding_Box::Contains(const Asura_Vector_3 &point) const
{
    if (point.x >= MinX && point.x <= MaxX &&
        point.y >= MinY && point.y <= MaxY &&
        point.z >= MinZ && point.z <= MaxZ) {
        return true;
    }
    return false;

}









// match: 0x01326B40
inline bool Asura_Bounding_Box::Intersects(const Asura_Bounding_Box &b, const Asura_Vector_3 &offset) const
{
    if (MaxX >= b.MinX + offset.x && b.MaxX + offset.x >= MinX &&
        MaxY >= b.MinY + offset.y && b.MaxY + offset.y >= MinY &&
        MaxZ >= b.MinZ + offset.z && b.MaxZ + offset.z >= MinZ) {

        return true;
    } else {
        return false;
    }
}
// match: 0x00B3C050
inline bool Asura_Bounding_Box::IntersectsSphere(const Asura_Vector_3 &centre, const float radius) const {
    if (MaxX >= centre.x - radius && centre.x + radius >= MinX &&
        MaxY >= centre.y - radius && centre.y + radius >= MinY &&
        MaxZ >= centre.z - radius && centre.z + radius >= MinZ)

        return true;
    else
        return false;
}























// match: 0x00B42E20
inline void Asura_Bounding_Box::Displace(const Asura_Vector_3 &displacement)
{
    MaxX += displacement.x;
    MinX += displacement.x;
    MaxY += displacement.y;
    MinY += displacement.y;
    MaxZ += displacement.z;
    MinZ += displacement.z;
}




// match: 0x00BCB900
inline float Asura_RandomGenerator::GetFloat()
{
    return static_cast<int>(GetIntU()) / 2147483648.0f;
}
// match: 0x00BCB830
inline float Asura_RandomGenerator::GetFloat(float fMin, float fMax)
{
    ASURA_ASSERT(fMax >= fMin, "Asura_RandomGenerator::GetFloat: fMax<fMin");

    return GetFloat() * (fMax - fMin) + fMin;
}
// match: 0x00BF2AA0
inline int Asura_RandomGenerator::GetInt(int iMin, int iMax)
{






    ASURA_ASSERT(iMax >= iMin, "Asura_RandomGenerator::GetInt: iMax<iMin");
    if (iMax < iMin) iMax = iMin;

    return GetIntU() % (iMax - iMin + 1) + iMin;
}
// match: 0x00BF2A40
inline unsigned int Asura_RandomGenerator::GetIntU(unsigned int uMin, unsigned int uMax)
{
    return GetInt(uMin, uMax);
}






// match: 0x01322310
inline Asura_Complex &Asura_Complex::operator*=(const Asura_Complex &xOther)
{

    float fAC = m_fR * xOther.m_fR;
    float fAD = m_fR * xOther.m_fI;
    float fBC = m_fI * xOther.m_fR;
    float fBD = m_fI * xOther.m_fI;
    m_fR = fAC - fBD;
    m_fI = fAD + fBC;
    return *this;
}
// match: 0x01321970
inline Asura_Complex &Asura_Complex::operator+=(const Asura_Complex &xOther)
{
    m_fR += xOther.m_fR;
    m_fI += xOther.m_fI;
    return *this;
}
// match: 0x01321E20
inline Asura_Complex &Asura_Complex::operator-=(const Asura_Complex &xOther)
{
    m_fR -= xOther.m_fR;
    m_fI -= xOther.m_fI;
    return *this;
}
// match: 0x01322090
inline Asura_Complex Asura_Complex::operator*(const Asura_Complex &xOther) const
{
    return Asura_Complex(m_fR * xOther.m_fR - m_fI * xOther.m_fI, m_fR * xOther.m_fI + m_fI * xOther.m_fR);
}
// match: 0x01321720
inline Asura_Complex Asura_Complex::operator+(const Asura_Complex &xOther) const
{
    return Asura_Complex(m_fR + xOther.m_fR, m_fI + xOther.m_fI);
}
// match: 0x01321BE0
inline Asura_Complex Asura_Complex::operator-(const Asura_Complex &xOther) const
{
    return Asura_Complex(m_fR - xOther.m_fR, m_fI - xOther.m_fI);
}

// match: 0x00C5E350
inline void Asura_Comp_Quat::SetBits(unsigned int uBits) { m_uBits = uBits; }
// match: 0x00C5E4F0
inline void Asura_Comp_Quat_Fast::SetBits(unsigned int uBits) { m_uBits = uBits; }
