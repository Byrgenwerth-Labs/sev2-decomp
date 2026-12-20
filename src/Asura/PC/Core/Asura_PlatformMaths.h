#pragma once

#include <math.h>
#include <xmmintrin.h>

#include "Core/Asura_HalfFloat.h"
#include "Core/Asura_Reference_VectorMaths.h"
#include "Core/Asura_PC_VectorMaths.h"



















































namespace Asura_Maths {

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

// match: 0x011E5410
static inline int FloatToInt_Chop(float f)
{
    return _mm_cvttss_si32(_mm_load_ss(&f));
}

}
