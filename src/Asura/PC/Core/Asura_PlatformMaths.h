#pragma once

#include <math.h>
#include <xmmintrin.h>

#include "Core/Asura_HalfFloat.h"
#include "Core/Asura_Reference_VectorMaths.h"
#include "Core/Asura_PC_VectorMaths.h"












































namespace Asura_Maths {
    // The PDB records Max<unsigned int> and Min<unsigned int> as instances of these templates.
    template<class T>
    static inline T Max(const T &tA, const T &tB)
    {
        return tA > tB ? tA : tB;
    }

    template<class T>
    static inline T Min(const T &tA, const T &tB)
    {
        return tA < tB ? tA : tB;
    }
}























































































































namespace Asura_Maths {
    // match: 0x011E8180
    static inline float Sine(float angle)
    {
        return sinf(angle);
    }
    // match: 0x011E81E0
    static inline float Cosine(float angle)
    {
        return cosf(angle);
    }









    // match: 0x011E8240
    static inline float ArcCosine(float cosine)
    {
        return acosf(cosine);
    }
    // match: 0x011E82A0
    static inline float ArcTangent(float x, float y) {
        return atan2f(x, y);
    }
}
