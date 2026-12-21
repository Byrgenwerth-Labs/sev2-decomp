#pragma once

#include "Collections/Asura_CollectionHelper_Iteration.h"
#include "Core/Asura_GeneralPurposeFunctors.h"
// pdbx: class template (2 instances in PDB)
namespace Asura_CollectionHelper_Algorithms {
namespace Implementation {
template <typename T1, typename T2, typename T3>
struct InsertDataHeldByIterator {
    bool operator()(T2 &, const T3 &);
};
}
// match: 0x00C92B40
template <typename TItr, typename TKey, typename TComparisonFunctor>
TItr LowerBound(const TItr &xBegin, const TItr &xEnd, const TKey &xKey, const TComparisonFunctor &xComparisonFunctor, Asura_IteratorTag_Forward)
{
    TItr xItr(xBegin);
    if (xItr.IsIterating()) {
        for (; xItr != xEnd && xComparisonFunctor(xItr.GetData(), xKey); xItr.Next()) {}
    }
    return xItr;
}
// match: 0x00C92620
template <typename TItr, typename TKey, typename TComparisonFunctor>
TItr LowerBound(const TItr &xBegin, const TItr &xEnd, const TKey &xKey, const TComparisonFunctor &xComparisonFunctor)
{
    return LowerBound(xBegin, xEnd, xKey, xComparisonFunctor, typename TItr::CategoryType());
}
// match: 0x00F31520
template <typename TItr>
TItr LowerBound(const TItr &xBegin, const TItr &xEnd, const typename TItr::DataType &xKey)
{
    return LowerBound(xBegin, xEnd, xKey, Asura_GeneralPurposeFunctors::LessThan<typename TItr::DataType>());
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
// match: 0x0104ACB0
template <typename TItr, typename TKey, typename TComparisonFunctor>
TItr BinarySearch(const TItr &xBegin, const TItr &xEnd, const TKey &xKey, const TComparisonFunctor &xComparisonFunctor)
{
    TItr xRtn = LowerBound(xBegin, xEnd, xKey, xComparisonFunctor);
    if (xRtn.IsIterating() && xComparisonFunctor(xKey, xRtn.GetData())) {
        xRtn = xEnd;
    }
    return xRtn;
}
}






















































































































namespace Asura_CollectionHelper_Algorithms {
template <typename TItr>
TItr Find(const TItr &xBegin, const TItr &xEnd, const typename TItr::DataType &xKey)
{
    return Find(xBegin, xEnd, xKey, Asura_GeneralPurposeFunctors::Equal<typename TItr::DataType>());
}

// match: 0x00BF97D0
template <typename TItr, typename TKey, typename TComparisonFunctor>
TItr Find(const TItr &xBegin, const TItr &xEnd, const TKey &xKey, const TComparisonFunctor &xComparisonFunctor)
{
    TItr xItr(xBegin);
    if (xBegin.IsIterating()) {
        for (; xItr != xEnd && !xComparisonFunctor(xItr.GetData(), xKey); xItr.Next()) {}



    }
    return xItr;
}
}









































































































































































































































































































































































































































namespace Asura_CollectionHelper_Algorithms {
// match: 0x00BF1600
template <typename TCollection, typename TData>
inline bool Shift(TCollection &xCollection, const unsigned int uCapacity, const unsigned int uBegin, const unsigned int uEnd, const int iShift)
{
    if (uBegin > uEnd) {
        ASURA_ASSERT(false, "Invalid range specified");
        return false;
    } else {
        if (iShift == 0) {
            return true;
        } else {
            const int iMinIndex = uBegin + iShift;
            const int iMaxIndex = uEnd + iShift;







            if (iShift < 0 && iMinIndex < 0) {
                ASURA_ASSERT(false, "Shift value outside of array-bounds.");
                return false;
            } else if (iShift > 0 && iMaxIndex > static_cast<int>(uCapacity)) {


                ASURA_ASSERT(false, "Shift value outside of array-bounds.");
                return false;
            } else {
                void *pxSource = &xCollection[uBegin];
                void *pxDest = &xCollection[iMinIndex];
                const unsigned int uNumIndices = uEnd - uBegin;
                const unsigned int uSize = uNumIndices * sizeof(TData);

                Asura_Mem::Move(pxDest, pxSource, uSize);
                return true;
            }
        }
    }
}

// match: 0x00D04740
template <typename TIterator, typename TKey, typename TCompare>
inline TIterator LowerBound(const TIterator &xBegin, const TIterator &xEnd, const TKey &xKey, const TCompare &xComparisonFunctor, Asura_IteratorTag_RandomAccess)
{
    TIterator xItr(xBegin);
    if (xItr.IsIterating()) {
        TIterator xLow(xBegin);
        TIterator xHigh(xEnd);
        unsigned int xLength = xHigh - xLow;
        do {
            xItr = xLow + (xLength >> 1);
            if (xComparisonFunctor(xItr.GetData(), xKey)) {
                xLow = xItr;
            } else {
                xHigh = xItr;
            }
            xLength = xHigh - xLow;
        } while (xLength > 1u);

        if (xComparisonFunctor(xLow.GetData(), xKey)) {
            xItr = xHigh;
        } else {
            xItr = xLow;
        }
    }
    return xItr;
}

namespace Implementation {
template <typename TIterator>
void Sort(TIterator xStart, TIterator xEnd, Asura_IteratorTag_RandomAccess);
}

template <typename TIterator>
inline void Sort(TIterator xStart, TIterator xEnd)
{
    Implementation::Sort(xStart, xEnd, typename TIterator::CategoryType());
}
}
