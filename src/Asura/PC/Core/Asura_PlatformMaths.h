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
static inline float ArcSine(float x)
{
    return asinf(x);
}

// match: 0x0115BB20
static inline float ArcTangent(float x, float y)
{
    return atan2f(x, y);
}

// match: 0x0115BB80
static inline float Sqrt(float f)
{
    _mm_store_ss(&f, _mm_sqrt_ss(_mm_load_ss(&f)));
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
