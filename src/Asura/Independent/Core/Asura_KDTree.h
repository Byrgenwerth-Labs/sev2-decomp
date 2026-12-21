#pragma once

#include "Core/Asura_Maths.h"
#include "Core/Memory/Asura_Mem.h"
#include "Debugging/Asura_Assert.h"


template <typename T, typename TPosition, int DIM>
class Asura_KDTree {
public:














































    // match: 0x00DD8C80
    Asura_KDTree() : m_pxTree(NULL), m_pbNodeValid(NULL), m_uNumItems(0u) {}
    // match: 0x00DD8F80
    ~Asura_KDTree() { Reset(); }

    template <typename AF>
    void Create(AF &xAccessFunctor);
    template <typename EQ>
    void SetNodeValid(const T &xData, const bool bValid, EQ &xAccessFunctor);
    void Reset();

    struct Node {
        TPosition m_xPosition;
        T m_xData;
    };
    struct IndexDistanceSq;

private:
    template <typename AF>
    void SplitArray(AF &xAccessFunctor, const unsigned int uTreeIndex, Node **ppxRawArray, const unsigned int uStartIndex, const unsigned int uEndIndex, const unsigned int uDepth);
    template <typename AF>
    void PartitionArray(AF &xAccessFunctor, Node **ppxRawArray, const unsigned int uStartIndex, const unsigned int uEndIndex, const unsigned int uMedianIndex, const unsigned int uDepth);
    void LogResult(const unsigned int, const unsigned int, const float, IndexDistanceSq *, unsigned int &, unsigned int &) const;

    Node *m_pxTree;
    bool *m_pbNodeValid;
    unsigned int m_uNumItems;
};





































// match: 0x00DD7E50
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
template <typename T, typename TPosition, int DIM>
template <typename AF>
void Asura_KDTree<T, TPosition, DIM>::Create(AF &xAccessFunctor)
{


    Reset();

    m_uNumItems = xAccessFunctor.GetNumItems();


    m_pxTree = new Node[m_uNumItems];
    if (m_pxTree == NULL)
    {
        return;
    }
    m_pbNodeValid = new bool[m_uNumItems];
    if (m_pbNodeValid == NULL)
    {
        return;
    }
    if (m_uNumItems != 0u)
    {
        Asura_Mem::Set(m_pbNodeValid, 1, m_uNumItems);
    }
    Node *pxWorkingNodes = new Node[m_uNumItems + 1];
    if (pxWorkingNodes == NULL)
    {
        delete[] m_pxTree;
        m_pxTree = NULL;
        m_uNumItems = 0u;
        return;
    }
    Node **ppxWorkingNodePointers = new Node *[m_uNumItems + 1];
    if (ppxWorkingNodePointers == NULL)
    {
        delete[] m_pxTree;
        m_pxTree = NULL;
        m_uNumItems = 0u;
        delete[] pxWorkingNodes;
        return;
    }
    unsigned int uIndex = 1u;
    xAccessFunctor.BeginIteration();
    while (xAccessFunctor.IsIterating() && uIndex <= m_uNumItems)
    {
        xAccessFunctor.GetCurrentItem(pxWorkingNodes[uIndex].m_xData);
        xAccessFunctor.GetItemPosition(pxWorkingNodes[uIndex].m_xData, pxWorkingNodes[uIndex].m_xPosition);
        ppxWorkingNodePointers[uIndex] = &pxWorkingNodes[uIndex];
        ++uIndex;
        xAccessFunctor.Next();
    }
    xAccessFunctor.EndIteration();
    if (uIndex < m_uNumItems + 1)
    {
        ASURA_ASSERT(false, "Asura_KDTree::Create - could not fetch all necessary items");
        delete[] m_pxTree;
        m_pxTree = NULL;
        m_uNumItems = 0u;
        delete[] pxWorkingNodes;
        delete[] ppxWorkingNodePointers;
        return;
    }


    SplitArray(xAccessFunctor, 1u, ppxWorkingNodePointers, 1u, m_uNumItems, 0u);
    delete[] pxWorkingNodes;
    delete[] ppxWorkingNodePointers;
}





// match: 0x00DD8670
template <typename T, typename TPosition, int DIM>
template <typename AF>
void Asura_KDTree<T, TPosition, DIM>::SplitArray(AF &xAccessFunctor, const unsigned int uTreeIndex, Node **ppxRawArray, const unsigned int uStartIndex, const unsigned int uEndIndex, const unsigned int uDepth)
{
    const unsigned int uArrayLength = uEndIndex - uStartIndex + 1;
    if (uArrayLength == 0u) { return; }

    else

    if (uArrayLength == 1u)
    {

        const unsigned int uNodeIndex = uTreeIndex - 1;
        ASURA_ASSERT(uNodeIndex < m_uNumItems, "");
        m_pxTree[uNodeIndex] = *ppxRawArray[uStartIndex];
    }
    else
    {


        unsigned int uMedianIndex = 1u;
        while ((uMedianIndex << 2) <= uArrayLength)
        {
            uMedianIndex += uMedianIndex;
        }
        if ((uMedianIndex * 3) <= uArrayLength)
        {
            uMedianIndex += uMedianIndex;
            uMedianIndex += uStartIndex - 1;
        }
        else
        {
            uMedianIndex = uEndIndex - uMedianIndex + 1;
        }


        PartitionArray(xAccessFunctor, ppxRawArray, uStartIndex, uEndIndex, uMedianIndex, uDepth);


        const unsigned int uNodeIndex = uTreeIndex - 1;
        ASURA_ASSERT(uNodeIndex < m_uNumItems, "");
        m_pxTree[uNodeIndex] = *ppxRawArray[uMedianIndex];



        SplitArray(xAccessFunctor, uTreeIndex << 1, ppxRawArray, uStartIndex, uMedianIndex - 1, uDepth + 1);

        SplitArray(xAccessFunctor, (uTreeIndex << 1) + 1, ppxRawArray, uMedianIndex + 1, uEndIndex, uDepth + 1);
    }
}





// match: 0x00DD8960
template <typename T, typename TPosition, int DIM>
template <typename AF>
void Asura_KDTree<T, TPosition, DIM>::PartitionArray(AF &xAccessFunctor, Node **ppxRawArray, const unsigned int uStartIndex, const unsigned int uEndIndex, const unsigned int uMedianIndex, const unsigned int uDepth)
{
    const unsigned int uSplitAxis = uDepth % 3;




    unsigned int uLeft = uStartIndex;
    unsigned int uRight = uEndIndex;

    while (uRight > uLeft)
    {

        const float f = ppxRawArray[uRight]->m_xPosition.GetElement(uSplitAxis);

        unsigned int i = uLeft - 1;
        unsigned int j = uRight;


        for (;;)
        {
            while (f > ppxRawArray[++i]->m_xPosition.GetElement(uSplitAxis)) { }

            while (f < ppxRawArray[--j]->m_xPosition.GetElement(uSplitAxis) && j > uLeft) { }

            if (i >= j) break;


            Node *pxInnerTemp = ppxRawArray[i];
            ppxRawArray[i] = ppxRawArray[j];
            ppxRawArray[j] = pxInnerTemp;
        }


        Node *pxOuterTemp = ppxRawArray[i];
        ppxRawArray[i] = ppxRawArray[uRight];
        ppxRawArray[uRight] = pxOuterTemp;


        if (i >= uMedianIndex)
        {
            uRight = i - 1;
        }

        if (i <= uMedianIndex)
        {
            uLeft = i + 1;
        }
    }
}
// match: 0x00DD7BF0
template <typename T, typename TPosition, int DIM>
void Asura_KDTree<T, TPosition, DIM>::Reset()
{
    delete[] m_pxTree;
    m_pxTree = NULL;
    delete[] m_pbNodeValid;
    m_pbNodeValid = NULL;
    m_uNumItems = 0u;
}
// match: 0x00DD7CA0
template <typename T, typename TPosition, int DIM>
template <typename EQ>
void Asura_KDTree<T, TPosition, DIM>::SetNodeValid(const T &xData, const bool bValid, EQ &xAccessFunctor)
{
    if (m_pxTree == NULL || m_pbNodeValid == NULL)
    {
        return;
    }

    for (unsigned int u = 0; u < m_uNumItems; ++u)
    {
        if (xAccessFunctor.AreEqual(xData, m_pxTree[u].m_xData))
        {
            m_pbNodeValid[u] = bValid;
            return;
        }
    }
}
