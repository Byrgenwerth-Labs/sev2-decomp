#pragma once

#include <math.h>
#include <xmmintrin.h>

#include "Core/Asura_HalfFloat.h"
#include "Core/Asura_Reference_VectorMaths.h"
#include "Core/Asura_PC_VectorMaths.h"












































namespace Asura_Maths {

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

// match: 0x011E5410
static inline int FloatToInt_Chop(float f)
{
    return _mm_cvttss_si32(_mm_load_ss(&f));
}

static inline float Sqrt(float f)
{
    _mm_store_ss(&f, _mm_sqrt_ss(_mm_load_ss(&f)));
    return f;
}

static inline int FloatToInt_Near(float f)
{
    return _mm_cvtss_si32(_mm_load_ss(&f));
}

static inline float Abs(float f)
{
    return fabsf(f);
}

static inline float Cosine(float f)
{
    return cosf(f);
}

}
