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
