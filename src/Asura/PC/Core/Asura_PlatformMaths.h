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
const float DegToRadConstant = Pi / 180.0f;
const float RadToDegConstant = 180.0f / Pi;
// match: 0x0134FB60
static inline float DegToRad(float deg) {
    return deg * DegToRadConstant;
}
// match: 0x0115BA20
static inline float RadToDeg(float fRad) {
    return fRad * RadToDegConstant;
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

static inline float Abs(float f)
{
    return fabsf(f);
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
static inline float ArcTangent(float x, float y)
{
    return atan2f(x, y);
}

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












// match: 0x011E5410
static inline int FloatToInt_Chop(float f)
{
    return _mm_cvttss_si32(_mm_load_ss(&f));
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

}










































































































// match: 0x00CA2250
inline Asura_Vector_2::Asura_Vector_2(const Asura_Vector_2 &v)
{
    x = v.x;
    y = v.y;
}















































































































































// match: 0x01186F30
inline Asura_Vector_3::Asura_Vector_3(const float *fPtr)
{
    x = fPtr[0];
    y = fPtr[1];
    z = fPtr[2];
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

























// match: 0x00B3D2F0
inline float Asura_Vector_3::Magnitude() const
{
    return Asura_Maths::Sqrt(x * x + y * y + z * z);
}




















// match: 0x00BD93B0
inline Asura_Euler_3::Asura_Euler_3(float x0, float y0, float z0)
{
    x = x0;
    y = y0;
    z = z0;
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
