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
}

// pdbx: class templates owned here that were not generalised:
//   Asura_CollectionHelper_Algorithms::CompareIterators_LessThan (1 instance: only 1 complete instance (cannot distinguish template parameter from fixed types))
//   Asura_CollectionHelper_Algorithms::CompareIterators_Comparitor (1 instance: only 1 complete instance (cannot distinguish template parameter from fixed types))
