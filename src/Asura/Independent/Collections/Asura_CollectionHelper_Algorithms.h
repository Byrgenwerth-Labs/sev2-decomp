#pragma once

#include "Collections/Asura_CollectionHelper_Iteration.h"
#include "Core/Asura_GeneralPurposeFunctors.h"
#include "Core/Asura_Maths.h"
#include "Collections/Asura_Pair.h"

struct Asura_CollectionTag_UnsortedData;





























namespace Asura_CollectionHelper_Algorithms {


// match: 0x012985E0
template <typename TIterator>
void SwapIteratorData(TIterator xFirst, TIterator xSecond)
{
    Asura_Maths::Swap(xFirst.GetData(), xSecond.GetData());
}





template <typename TIterator1, typename TIterator2, typename TCategory>
struct CompareIterators_LessThan;
template <typename TIterator1, typename TIterator2>
struct CompareIterators_LessThan<TIterator1, TIterator2, Asura_CollectionTag_UnsortedData> {

    // match: 0x012C9350
    bool operator()(const typename TIterator1::PARENT &xIterator1, const typename TIterator2::PARENT &xIterator2)
    {
        Asura_GeneralPurposeFunctors::LessThan<typename TIterator1::DataType> xCmp;

        return xCmp(xIterator1.GetData(), xIterator2.GetData());
    }
};







































template <typename TIterator1, typename TIterator2, typename TCmp, typename TCategory>
class CompareIterators_Comparitor;
template <typename TIterator1, typename TIterator2, typename TCmp>
class CompareIterators_Comparitor<TIterator1, TIterator2, TCmp, Asura_CollectionTag_UnsortedData> {
public:


    // match: 0x012B43E0
    CompareIterators_Comparitor(TCmp xCmp) : m_xCmp(xCmp) {}


    // match: 0x012C93F0
    bool operator()(const typename TIterator1::PARENT &xIterator1, const typename TIterator2::PARENT &xIterator2)
    {
        return m_xCmp(xIterator1.GetData(), xIterator2.GetData());
    }
private:
    TCmp m_xCmp;
};

















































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















































































































// match: 0x0104ACB0
template <typename TItr, typename TKey, typename TComparisonFunctor>
TItr BinarySearch(const TItr &xBegin, const TItr &xEnd, const TKey &xKey, const TComparisonFunctor &xComparisonFunctor)
{





    TItr xRtn = LowerBound(xBegin, xEnd, xKey, xComparisonFunctor);








    if (xRtn.IsIterating() && xComparisonFunctor(xKey, xRtn.GetData()))
    {
        xRtn = xEnd;
    }

    return xRtn;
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


// match: 0x0129D770
template <typename TItr1, typename TItr2, typename TCmp>
bool Equal(const TItr1 &xStart1, const TItr1 &xEnd1, const TItr2 &xStart2, TCmp xCmp)
{
    TItr2 xIt2(xStart2);


    for (TItr1 xIt1(xStart1); xIt1 != xEnd1; xIt1.Next(), xIt2.Next()) {


        if (xIt2.IsInvalid() || !xCmp(xIt1.GetData(), xIt2.GetData())) {
            return false;
        }
    }


    return true;
}
















































































































// match: 0x00BF1600
template <typename TCollection, typename TData>
inline bool Shift(TCollection &xCollection, const unsigned int uCapacity, const unsigned int uBegin, const unsigned int uEnd, const int iShift)
{
    if (uBegin > uEnd)
    {
        ASURA_ASSERT(false, "Invalid range specified");
        return false;
    }
    else
    {
        if (iShift == 0)
        {
            return true;
        }
        else
        {
            const int iMinIndex = uBegin + iShift;
            const int iMaxIndex = uEnd + iShift;

            if (iShift < 0 && iMinIndex < 0)
            {
                ASURA_ASSERT(false, "Shift value outside of array-bounds.");
                return false;
            }
            else if (iShift > 0 && iMaxIndex > static_cast<int>(uCapacity))
            {
                ASURA_ASSERT(false, "Shift value outside of array-bounds.");
                return false;
            }
            else
            {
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






namespace Implementation {
template <typename TCategory, typename TCollection, typename TIterator>
struct InsertDataHeldByIterator;
template <typename TCollection, typename TIterator>
struct InsertDataHeldByIterator<Asura_CollectionTag_UnsortedData, TCollection, TIterator> {






    // match: 0x012C9AB0
    bool operator()(TCollection &xCollection, const TIterator &xIterator)
    {
        return xCollection.Insert(xIterator.GetData());
    }
};

































// match: 0x012CE540
template <typename TIterator, typename TCollection>
void Copy(const TIterator &xBeginIterator, const TIterator &xEndIterator, TCollection &xResult)
{
    InsertDataHeldByIterator<typename TCollection::CategoryType, TCollection, TIterator> xInsert;

    for (TIterator xIterator(xBeginIterator); xIterator != xEndIterator; xIterator.Next())
    {
        xInsert(xResult, xIterator);
    }
}





// match: 0x012CE420
template <typename TIterator, typename TIteratorCmp>
void AdvanceIteratorAndVerifyOrder(TIterator &xIterator, TIteratorCmp xIteratorCmp)
{

    TIterator xOldIterator(xIterator);


    xIterator.Next();
    if (xIterator.IsValid())
    {
        ASURA_ASSERT(!xIteratorCmp(xIterator, xOldIterator), "Iterator is not from a sorted-collection.");
    }




}


















































































































































































// match: 0x012BDB70
template <typename TIterator1, typename TIterator2, typename TCollection, typename TIteratorCmp>
void Union_Sorted(const TIterator1 &xBeginIterator1, const TIterator1 &xEndIterator1, const TIterator2 &xBeginIterator2, const TIterator2 &xEndIterator2, TCollection &xResult, TIteratorCmp xIteratorCmp)
{
    InsertDataHeldByIterator<typename TCollection::CategoryType, TCollection, TIterator1> xInsert;
    TIterator1 xIterator1(xBeginIterator1);
    TIterator2 xIterator2(xBeginIterator2);


    while (xIterator1 != xEndIterator1 && xIterator2 != xEndIterator2)
    {
        if (xIteratorCmp(xIterator1, xIterator2))
        {
            xInsert(xResult, xIterator1);
            AdvanceIteratorAndVerifyOrder(xIterator1, xIteratorCmp);
        }
        else if (xIteratorCmp(xIterator2, xIterator1))
        {
            xInsert(xResult, xIterator2);
            AdvanceIteratorAndVerifyOrder(xIterator2, xIteratorCmp);
        }
        else
        {

            xInsert(xResult, xIterator1);
            AdvanceIteratorAndVerifyOrder(xIterator1, xIteratorCmp);
            AdvanceIteratorAndVerifyOrder(xIterator2, xIteratorCmp);
        }
    }


    if (xIterator1 != xEndIterator1)
    {
        Copy(xIterator1, xEndIterator1, xResult);
    }
    else if (xIterator2 != xEndIterator2)
    {
        Copy(xIterator2, xEndIterator2, xResult);
    }
}



// match: 0x012BE340
template <typename TIterator1, typename TIterator2, typename TIteratorCmp>
bool Includes_Sorted(const TIterator1 &xBeginIterator1, const TIterator1 &xEndIterator1, const TIterator2 &xBeginIterator2, const TIterator2 &xEndIterator2, TIteratorCmp xIteratorCmp)
{
    TIterator1 xIterator1(xBeginIterator1);
    TIterator2 xIterator2(xBeginIterator2);


    while (xIterator1 != xEndIterator1 && xIterator2 != xEndIterator2)
    {
        if (xIteratorCmp(xIterator1, xIterator2))
        {

            AdvanceIteratorAndVerifyOrder(xIterator1, xIteratorCmp);
        }
        else if (xIteratorCmp(xIterator2, xIterator1))
        {


            return false;
        }
        else
        {
            AdvanceIteratorAndVerifyOrder(xIterator1, xIteratorCmp);
            AdvanceIteratorAndVerifyOrder(xIterator2, xIteratorCmp);
        }

    }

    return xIterator2 == xEndIterator2;
}
}


































































































































// match: 0x0129D2C0
template <typename TIterator1, typename TIterator2, typename TCollection>
void Union_Sorted(const TIterator1 &xBeginIterator1, const TIterator1 &xEndIterator1, const TIterator2 &xBeginIterator2, const TIterator2 &xEndIterator2, TCollection &xResult)
{
    CompareIterators_LessThan<TIterator1, TIterator2, typename TCollection::CategoryType> xIteratorCmp;

    Implementation::Union_Sorted(xBeginIterator1, xEndIterator1, xBeginIterator2, xEndIterator2, xResult, xIteratorCmp);
}



// match: 0x0129D6B0
template <typename TIterator1, typename TIterator2, typename TCollection, typename TCmp>
void Union_Sorted(const TIterator1 &xBeginIterator1, const TIterator1 &xEndIterator1, const TIterator2 &xBeginIterator2, const TIterator2 &xEndIterator2, TCollection &xResult, TCmp xCmp)
{
    CompareIterators_Comparitor<TIterator1, TIterator2, TCmp, typename TCollection::CategoryType> xIteratorCmp(xCmp);

    Implementation::Union_Sorted(xBeginIterator1, xEndIterator1, xBeginIterator2, xEndIterator2, xResult, xIteratorCmp);
}






// match: 0x0129D890
template <typename TIterator1, typename TIterator2>
bool Includes_Sorted(const TIterator1 &xBeginIterator1, const TIterator1 &xEndIterator1, const TIterator2 &xBeginIterator2, const TIterator2 &xEndIterator2)
{
    CompareIterators_LessThan<TIterator1, TIterator2, typename TIterator1::CollectionType::CategoryType> xIteratorCmp;

    return Implementation::Includes_Sorted(xBeginIterator1, xEndIterator1, xBeginIterator2, xEndIterator2, xIteratorCmp);
}


































// match: 0x0129DA50
template <typename TIterator, typename TCollection, typename TTransform>
TTransform Transform(const TIterator &xBeginIterator, const TIterator &xEndIterator, TCollection &xResult, TTransform xTransform)
{
    for (TIterator xIterator(xBeginIterator); xIterator != xEndIterator; xIterator.Next())
    {
        xResult.Insert(xTransform(xIterator.GetData()));
    }
    return xTransform;
}



































































// match: 0x012CB820
template <typename TIterator>
void InsertionSort(const TIterator &xStart, const TIterator &xEnd)
{
    if (xStart != xEnd)
    {
        TIterator xIter(xStart);

        xIter.Next();
        while (xIter != xEnd)
        {
            TIterator xIterPrev(xIter);
            xIterPrev.Previous();

            if (xIter.GetData() < xIterPrev.GetData())
            {
                typename TIterator::DataType xVal(xIter.GetData());
                for (; xIter != xStart && xVal < xIterPrev.GetData(); xIter.Previous(), xIterPrev.Previous())
                {
                    xIter.GetData() = xIterPrev.GetData();
                }

                xIter.GetData() = xVal;
            }

            xIter.Next();
        }
    }
}



































namespace Implementation {


// match: 0x012DE8C0
template <typename TIterator>
void Impl_PushHeap(const TIterator &xStart, int iHole, int iTop, typename TIterator::DataType xData)
{
    for (int iIndex = (iHole - 1) / 2;
        iTop < iHole && (xStart + iIndex).GetData() < xData;
        iIndex = (iHole - 1) / 2)
    {
        (xStart + iHole).GetData() = (xStart + iIndex).GetData();
        iHole = iIndex;
    }

    (xStart + iHole).GetData() = xData;
}















// match: 0x012DCE70
template <typename TIterator>
void Impl_AdjustHeap(const TIterator &xStart, int iHole, int iBottom, typename TIterator::DataType xData)
{
    int iTop = iHole;
    int iIndex = 2 * iHole + 2;
    for (; iIndex < iBottom; iIndex = 2 * iIndex + 2)
    {
        if ((xStart + iIndex).GetData() < (xStart + iIndex - 1).GetData())
        {
            --iIndex;
        }
        (xStart + iHole).GetData() = (xStart + iIndex).GetData();
        iHole = iIndex;
    }


    if (iIndex == iBottom)
    {
        (xStart + iHole).GetData() = (xStart + iBottom - 1).GetData();
        iHole = iBottom - 1;
    }

    Impl_PushHeap(xStart, iHole, iTop, xData);
}
}


























// match: 0x012DA400
template <typename TIterator>
void MakeHeap(const TIterator &xStart, const TIterator &xEnd)
{
    const int iBottom = xEnd - xStart;

    for (int iHole = iBottom / 2 - 1; iHole >= 0; --iHole)
    {
        Implementation::Impl_AdjustHeap(xStart, iHole, iBottom, (xStart + iHole).GetData());
    }
}



































// match: 0x012DD060
template <typename TIterator>
void PopHeap(TIterator xStart, TIterator xEnd)
{
    if (xEnd - xStart <= 1)
    {
        return;
    }
    typename TIterator::DataType xValue((xEnd - 1).GetData());
    (xEnd - 1).GetData() = xStart.GetData();
    Implementation::Impl_AdjustHeap(xStart, 0, xEnd - 1 - xStart, xValue);
}












// match: 0x012DA4D0
template <typename TIterator>
void SortHeap(TIterator xStart, TIterator xEnd)
{
    for (; xEnd - xStart > 1; xEnd.Previous())
    {
        PopHeap(xStart, xEnd);
    }
}












namespace Implementation {



// match: 0x012DE780
template <typename TIterator>
void Impl_Median3(TIterator xStart, TIterator xMid, TIterator xEnd)
{
    if (xMid.GetData() < xStart.GetData())
    {
        SwapIteratorData(xMid, xStart);
    }

    if (xEnd.GetData() < xMid.GetData())
    {
        SwapIteratorData(xEnd, xMid);
    }

    if (xMid.GetData() < xStart.GetData())
    {
        SwapIteratorData(xMid, xStart);
    }
}






















// match: 0x012DCC80
template <typename TIterator>
void Impl_Median(TIterator xStart, TIterator xMid, TIterator xEnd)
{
    if (xEnd - xStart > 40)
    {
        const unsigned int iStep = (xEnd - xStart + 1) / 8;
        Impl_Median3(xStart, xStart + iStep, xStart + 2 * iStep);
        Impl_Median3(xMid - iStep, xMid, xMid + iStep);
        Impl_Median3(xEnd - 2 * iStep, xEnd - iStep, xStart);
        Impl_Median3(xStart + iStep, xMid, xEnd - iStep);
    }
    else
    {
        Impl_Median3(xStart, xMid, xEnd);
    }
}


















// match: 0x012D9DE0
template <typename TIterator>
Asura_Pair<TIterator, TIterator> Impl_QuickSortPartition(TIterator xStart, TIterator xEnd)
{
    TIterator xPivotStart = xStart + (xEnd - xStart) / 2;
    Impl_Median(xStart, xPivotStart, xEnd - 1);
    TIterator xPivotEnd = xPivotStart + 1;

    while (
        xStart != xPivotStart &&
        !(xPivotStart.GetData() < (xPivotStart - 1).GetData()) &&
        !((xPivotStart - 1).GetData() < xPivotStart.GetData()))
    {
        xPivotStart.Previous();
    }

    while (xPivotEnd != xEnd &&
        !(xPivotEnd.GetData() < xPivotStart.GetData()) &&
        !(xPivotStart.GetData() < xPivotEnd.GetData()))
    {
        xPivotEnd.Next();
    }

    TIterator xScanForward(xPivotEnd);
    TIterator xScanBackward(xPivotStart);

    while (true)
    {


        for (; xScanForward != xEnd; xScanForward.Next())
        {
            if (xPivotStart.GetData() < xScanForward.GetData())
            { // RULE-EXCEPTION: R17, target +0x01B5 is a jmp to the end of the loop body

            }
            else if (xScanForward.GetData() < xPivotStart.GetData())
            {
                break;
            }
            else
            {
                SwapIteratorData(xScanForward, xPivotEnd);
                xPivotEnd.Next();
            }
        }

        for (; xStart != xScanBackward; xScanBackward.Previous())
        {
            if ((xScanBackward - 1).GetData() < xPivotStart.GetData())
            { // RULE-EXCEPTION: R17, target +0x025B is a jmp to the end of the loop body

            }
            else if (xPivotStart.GetData() < (xScanBackward - 1).GetData())
            {
                break;
            }
            else
            {
                SwapIteratorData(xScanBackward - 1, xPivotStart);
                xPivotStart.Previous();
            }
        }

        if (xScanBackward == xStart && xScanForward == xEnd)
        {
            return Asura_Pair<TIterator, TIterator>(xPivotStart, xPivotEnd);
        }


        if (xScanBackward == xStart)
        {
            if (xScanForward != xPivotEnd)
            {
                SwapIteratorData(xPivotStart, xPivotEnd);
                xPivotEnd.Next();
            }
            SwapIteratorData(xPivotStart, xScanForward);
            xPivotStart.Next();
            xScanForward.Next();
        }
        else if (xScanForward == xEnd)
        {
            xScanBackward.Previous();
            xPivotStart.Previous();
            if (xScanBackward != xPivotStart)
            {
                SwapIteratorData(xScanBackward, xPivotEnd);
            }
            xPivotEnd.Previous();
            SwapIteratorData(xPivotStart, xPivotEnd);
        }
        else
        {
            xScanBackward.Previous();
            SwapIteratorData(xScanForward, xScanBackward);
            xScanForward.Next();
        }
    }
}




// match: 0x012CE1E0
template <typename TIterator>
void Impl_QuickSort(TIterator xStart, TIterator xEnd, int iMaxPartition)
{
    int iDelta;
    while ((iDelta = xEnd - xStart) > 32 && iMaxPartition > 0)
    {
        iMaxPartition /= 2, iMaxPartition += iMaxPartition / 2;
        Asura_Pair<TIterator, TIterator> xMidPair = Impl_QuickSortPartition(xStart, xEnd);
        if (xMidPair.GetValue1() - xStart > xEnd - xMidPair.GetValue2())
        {
            Impl_QuickSort(xStart, xMidPair.GetValue1(), iMaxPartition);
            xStart = xMidPair.GetValue2();
        }
        else
        {
            Impl_QuickSort(xMidPair.GetValue2(), xEnd, iMaxPartition);
            xEnd = xMidPair.GetValue1();
        }
    }


    if (iDelta > 32)
    {
        MakeHeap(xStart, xEnd);
        SortHeap(xStart, xEnd);
    }
    else if (iDelta > 1)
    {
        InsertionSort(xStart, xEnd);
    }
}






































































































































// match: 0x012BDAF0
template <typename TIterator>
void Sort(TIterator &xStart, TIterator &xEnd, Asura_IteratorTag_RandomAccess)
{
    Impl_QuickSort(xStart, xEnd, xStart - xEnd);
}






// match: 0x012B9A70
template <typename TIterator>
void Sort(TIterator &xStart, TIterator &xEnd, Asura_IteratorTag_Bidirectional)
{
    InsertionSort(xStart, xEnd);
}
}






// match: 0x01298420
template <typename TIterator>
void Sort(TIterator xStart, TIterator xEnd)
{
    Implementation::Sort(xStart, xEnd, typename TIterator::CategoryType());
}
}
