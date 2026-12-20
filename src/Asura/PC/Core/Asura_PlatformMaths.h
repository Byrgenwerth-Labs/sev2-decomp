#pragma once

#include <math.h>
#include <xmmintrin.h>

#include "Core/Asura_HalfFloat.h"
#include "Core/Asura_Reference_VectorMaths.h"
#include "Core/Asura_PC_VectorMaths.h"



















































namespace Asura_Maths {

// match: 0x0134FB60
static inline float DegToRad(float deg)
{
    return deg * DegToRadConstant;
}

// match: 0x0134FBA0
static inline float RadToDeg(float rad)
{
    return rad * RadToDegConstant;
}

// addr: 0x01A488C0
extern const Asura_AVector3 ZeroAVector3;

// match: 0x01393F40
static inline float Power(float fBase, float fExponent)
{
    return powf(fBase, fExponent);
}
template <typename T>
static inline T Max(const T &tA, const T &tB)
{
    return (tA > tB) ? tA : tB;
}
template <typename T>
static inline T Min(const T &tA, const T &tB)
{
    return (tA < tB) ? tA : tB;
}
}




























































































































































































































namespace Asura_Maths {

// match: 0x0134FBE0
static inline float Sine(float angle)
{
    return sinf(angle);
}

// match: 0x0134FC40
static inline float Cosine(float angle)
{
    return cosf(angle);
}

// match: 0x0134FCA0
static inline float Tangent(float angle)
{
    return tanf(angle);
}

// match: 0x0134FD00
static inline float ArcSine(float sine)
{
    return asinf(sine);
}

// match: 0x0134FD60
static inline float ArcCosine(float cosine)
{
    return acosf(cosine);
}

// match: 0x0134FDC0
static inline float ArcTangent(float x, float y)
{
    return atan2f(x, y);
}

// match: 0x0134FE20
static inline void SinCos(float fAngle, float &fOutputSine, float &fOutputCos)
{
    float c;
    float s;
    // RULE-EXCEPTION: R18, original uses __asm fsincos (PDB line table maps 4 consecutive lines to fld/fsincos/fstp/fstp)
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
static inline void SinCos2(float fAngle1, float fAngle2, float &fOutputSine1, float &fOutputCos1, float &fOutputSine2, float &fOutputCos2)
{
    SinCos(fAngle1, fOutputSine1, fOutputCos1);
    SinCos(fAngle2, fOutputSine2, fOutputCos2);
}

// match: 0x01350690
static inline float Sqrt(float f)
{
    _mm_store_ss(&f, _mm_sqrt_ss(_mm_load_ss(&f)));
    return f;
}

// match: 0x01350C40
static inline float InvSqrt(float f)
{
    _mm_store_ss(&f, _mm_sqrt_ss(_mm_load_ss(&f)));
    f = 1.0f / f;
    return f;
}

// match: 0x011E5410
static inline int FloatToInt_Chop(float f)
{
    return _mm_cvttss_si32(_mm_load_ss(&f));
}

}
