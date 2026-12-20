#pragma once

#include "Collections/Asura_CollectionHelper_Iteration.h"

// pdbx: class template (2 instances in PDB)
namespace Asura_CollectionHelper_Algorithms {
namespace Implementation {
template <typename T1, typename T2, typename T3>
struct InsertDataHeldByIterator {
    bool operator()(T2 &, const T3 &);
};
}

template <typename TItr, typename TKey, typename TComparisonFunctor>
TItr LowerBound(const TItr &xBegin, const TItr &xEnd, const TKey &xKey, const TComparisonFunctor &xComparisonFunctor, Asura_IteratorTag_Forward)
{
    TItr xItr(xBegin);
    if (xItr.IsIterating()) {
        for (; xItr != xEnd && xComparisonFunctor(xItr.GetData(), xKey); xItr.Next()) {}
    }
    return xItr;
}

template <typename TItr, typename TKey, typename TComparisonFunctor>
TItr LowerBound(const TItr &xBegin, const TItr &xEnd, const TKey &xKey, const TComparisonFunctor &xComparisonFunctor)
{
    return LowerBound(xBegin, xEnd, xKey, xComparisonFunctor, typename TItr::CategoryType());
}

// match: 0x00D132B0
template <typename TItr1, typename TItr2>
bool Equal(const TItr1 &xStart1, const TItr1 &xEnd1, const TItr2 &xStart2)
{
    TItr2 xIt2(xStart2);
    for (TItr1 xIt1(xStart1); xIt1 != xEnd1; xIt1.Next(), xIt2.Next()) {
        if (xIt2.IsInvalid() || xIt1.GetData() != xIt2.GetData()) {
            return false;
        }
    }
    return true;
}
}

// pdbx: class templates owned here that were not generalised:
//   Asura_CollectionHelper_Algorithms::CompareIterators_LessThan (1 instance: only 1 complete instance (cannot distinguish template parameter from fixed types))
//   Asura_CollectionHelper_Algorithms::CompareIterators_Comparitor (1 instance: only 1 complete instance (cannot distinguish template parameter from fixed types))
