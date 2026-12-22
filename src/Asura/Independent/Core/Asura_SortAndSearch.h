#pragma once

#include <stdlib.h>
#include <string.h>
#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "UnitTest/Asura_UnitTest.h"
#include "Collections/Asura_CollectionHelper_Algorithms.h"
template <typename T> class Asura_ConstReferenceWrapper;
template <typename T1, typename T2, typename T3> class Asura_Iterator_HashTable;
template <typename T1, typename T2, typename T3> class Asura_Iterator_List;
class Asura_ResizingMempool;

// pdbx: 0x82AB, 1 bytes
class Asura_SortAndSearch {
public:
    // match: 0x00CD94C0
    template <typename T>
    static int SortAscending(const void *pData1, const void *pData2)
    {
        const T &xData1 = *static_cast<const T *>(pData1);
        const T &xData2 = *static_cast<const T *>(pData2);

        if (xData1 < xData2) return -1;
        if (xData1 > xData2) return 1;
        return 0;
    }
    // match: 0x00CD9530
    template <typename T>
    static int SortDescending(const void *pData1, const void *pData2)
    {
        const T &xData1 = *static_cast<const T *>(pData1);
        const T &xData2 = *static_cast<const T *>(pData2);

        if (xData1 < xData2) return 1;
        if (xData1 > xData2) return -1;
        return 0;
    }
    // match: 0x00CD95A0
    template <typename T>
    static int SortAscendingByHashID(const void *pData1, const void *pData2)
    {
        const T &xData1 = *static_cast<const T *>(pData1);
        const T &xData2 = *static_cast<const T *>(pData2);

        if (xData1->GetHashID() < xData2->GetHashID()) return -1;
        if (xData1->GetHashID() > xData2->GetHashID()) return 1;
        return 0;
    }
    // match: 0x00CD93D0
    static int SortStringsCaseInsensitive(const void *p1, const void *p2)
    {
        const char *szOne = *static_cast<const char *const *>(p1);
        const char *szTwo = *static_cast<const char *const *>(p2);
        return stricmp(szOne, szTwo);
    }

    // match: 0x00CD9450
    static int SortStringsCaseSensitive(const void *p1, const void *p2)
    {
        const char *szOne = *static_cast<const char *const *>(p1);
        const char *szTwo = *static_cast<const char *const *>(p2);
        return strcmp(szOne, szTwo);
    }
    // match: 0x00CD9640
    template <typename T>
    static void Quicksort(T *const axData, unsigned int uNumElements, int (__cdecl *CompareElements)(const void *, const void *))
    {
        qsort(axData, uNumElements, sizeof(T), CompareElements);
    }
    static void Qsort(void *pData, unsigned int uNumElements, unsigned int uElementSize, int (__cdecl *CompareElements)(const void *, const void *));
    static int SortAscendingInt(const void *pData1, const void *pData2);
    static int SortDescendingInt(const void *pData1, const void *pData2);
    static int SortAscendingFloat(const void *pData1, const void *pData2);
    static int SortDescendingFloat(const void *pData1, const void *pData2);
    static int SortAscendingUint(const void *pData1, const void *pData2);
    static int SortDescendingUint(const void *pData1, const void *pData2);
};

template <> int Asura_SortAndSearch::SortAscending<int>(const void *pData1, const void *pData2);
template <> int Asura_SortAndSearch::SortDescending<int>(const void *pData1, const void *pData2);
template <> int Asura_SortAndSearch::SortAscending<float>(const void *pData1, const void *pData2);
template <> int Asura_SortAndSearch::SortDescending<float>(const void *pData1, const void *pData2);
// vtable: 0x01A12E70
// pdbx: class template (2 instances in PDB)
template <typename T1, typename T2>
class Asura_AStarSearch {
public:
    struct AStarNode {
        AStarNode(const T1 &xNode);
        /* 0x0000 */ const T1 &m_xNode;
        /* 0x0004 */ float m_fCostToHere;
        /* 0x0008 */ float m_fCostToGoal;
        /* 0x000C */ float m_fTotalCost;
        /* 0x0010 */ bool m_bInOpenList;
        /* 0x0014 */ AStarNode *m_pxParent;
    };
    class CmpAStarNodeCosts;
    class ConversionNodeHashFunctor;
    Asura_AStarSearch(const unsigned int);
    virtual ~Asura_AStarSearch(); // vtable +0x00
    typedef Asura_Collection_LinkedList<Asura_ConstReferenceWrapper<T1> > RouteCollection;
    bool Search(const T1 &, Asura_Collection_LinkedList<Asura_ConstReferenceWrapper<T1> > &);
protected:
    virtual bool InitialiseSearch(); // vtable +0x04
    virtual void ShutdownSearch(); // vtable +0x08
    virtual bool GetNumberOfLinks(const T1 &, unsigned int &) = 0; // vtable +0x0C
    virtual bool CanUseLink(const T1 &, const unsigned int) = 0; // vtable +0x10
    virtual bool GetLinkedNode(const T1 &, const unsigned int, const T1 *&) = 0; // vtable +0x14
    virtual float EstimateCostToGoal(const T1 &) = 0; // vtable +0x18
    virtual float CalculateTraversalCost(const T1 &, const unsigned int, const T1 &) = 0; // vtable +0x1C
    virtual bool GoalAchieved(const T1 &) = 0; // vtable +0x20
    AStarNode *GetAStarNode(const T1 &);
    AStarNode *CreateAStarNode(const T1 &);
    void DestroyAStarNode(AStarNode *);
    void InsertNodeInOpenList(AStarNode *);
    AStarNode *PopOpenListHead();
public:
    typedef Asura_Iterator_List<Asura_Collection_LinkedList<AStarNode *>, AStarNode *, Asura_CollectionNode_DoublyLinkedList_Base<AStarNode *> > OpenNodesIterator;
private:
    /* 0x0004 */ Asura_Collection_LinkedList<AStarNode *> m_xOpenList;
public:
    typedef Asura_Iterator_HashTable<Asura_Collection_HashTable<Asura_ConstReferenceWrapper<T1>, AStarNode *, ConversionNodeHashFunctor>, AStarNode *, Asura_CollectionNode_HashTable<Asura_ConstReferenceWrapper<T1>, AStarNode *> > AllNodesIterator;
private:
    /* 0x0024 */ Asura_Collection_HashTable<Asura_ConstReferenceWrapper<T1>, AStarNode *, ConversionNodeHashFunctor> m_xNodeCollection;
    static Asura_ResizingMempool s_xAStarNodeMempool;
};

// guess: Asura_SortAndSearch_HashIDUnitTestClass: out-of-line functions in Asura_SortAndSearch.cpp (2)
// pdbx: 0x211F4, 4 bytes
class Asura_SortAndSearch_HashIDUnitTestClass {
public:
    // match: 0x00CD8F70
    unsigned int GetHashID() const { return m_uHashID; }
    // match: 0x00CD8FB0
    void SetHashID(unsigned int uHashID) { m_uHashID = uHashID; }
private:
    /* 0x0000 */ unsigned int m_uHashID;
};

// guess: QuicksortSortAndSearchTest: out-of-line functions in Asura_SortAndSearch.cpp (2)
// pdbx: 0x211EC, 24 bytes, vtable 0x01938990
// vtable: 0x01938990
class QuicksortSortAndSearchTest : public Asura_UnitTest_Test {
public:
    typedef Asura_UnitTest_Test PARENT;
    // match: 0x00CD9870
    QuicksortSortAndSearchTest() : PARENT("Quicksort: SortAndSearch") {}
protected:
    virtual void PerformTest();
};

// guess: QuicksortStringsSortAndSearchTest: out-of-line functions in Asura_SortAndSearch.cpp (2)
// pdbx: 0x211DE, 24 bytes, vtable 0x019389C8
// vtable: 0x019389C8
class QuicksortStringsSortAndSearchTest : public Asura_UnitTest_Test {
public:
    typedef Asura_UnitTest_Test PARENT;
    // match: 0x00CD9A90
    QuicksortStringsSortAndSearchTest() : PARENT("QuicksortStrings: SortAndSearch") {}
protected:
    virtual void PerformTest();
};
// guess: Asura_ResizingMempool for the s_xAStarNodeMempool definition at line 330 (the target's initializer passes asura_sortandsearch.h, 330)
#include "Core/Asura_MemPool.h"



















































// match: 0x017FECE0
template <typename T1, typename T2>
inline Asura_AStarSearch<T1, T2>::Asura_AStarSearch(const unsigned int uLogBase2NumNodes) : m_xNodeCollection(1 << uLogBase2NumNodes) {}
// match: 0x017FED70
template <typename T1, typename T2> inline Asura_AStarSearch<T1, T2>::~Asura_AStarSearch() {}







// match: 0x017FEDE0
template <typename T1, typename T2> inline bool Asura_AStarSearch<T1, T2>::InitialiseSearch() { return true; }










































// match: 0x01802430
template <typename T1, typename T2> inline Asura_AStarSearch<T1, T2>::AStarNode::AStarNode(const T1 &xNode) : m_xNode(xNode), m_fCostToHere(LargeFloat), m_fCostToGoal(0.0f), m_fTotalCost(0.0f), m_bInOpenList(false), m_pxParent(NULL) {}








template <typename T1, typename T2>
class Asura_AStarSearch<T1, T2>::CmpAStarNodeCosts {
public:
    // match: 0x01803520
    bool operator()(const AStarNode *pxLHS, const AStarNode *pxRHS) const

    {
        return pxLHS->m_fTotalCost < pxRHS->m_fTotalCost;
    }
};






template <typename T1, typename T2>
class Asura_AStarSearch<T1, T2>::ConversionNodeHashFunctor {
public:
    // match: 0x01803590
    unsigned int operator()(Asura_ConstReferenceWrapper<T1> xNodeWrapper, unsigned int uLN2BucketSize)

    {
        const T1 &xNode = xNodeWrapper;
        return T2()(xNode);
    }
};



















template <typename T1, typename T2>
Asura_ResizingMempool Asura_AStarSearch<T1, T2>::s_xAStarNodeMempool(341, sizeof(AStarNode), __FILE__, __LINE__);
// match: 0x017FF7A0
template <typename T1, typename T2>
inline bool Asura_AStarSearch<T1, T2>::Search(const T1 &xSourceNode, Asura_Collection_LinkedList<Asura_ConstReferenceWrapper<T1> > &xRoute)
{
    AStarNode *pxAStarNode = NULL;

    if (InitialiseSearch()) {

        pxAStarNode = GetAStarNode(xSourceNode);
        if (pxAStarNode != NULL) {

            pxAStarNode->m_fCostToHere = 0.0f;
            pxAStarNode->m_fCostToGoal = EstimateCostToGoal(pxAStarNode->m_xNode);
            pxAStarNode->m_fTotalCost = pxAStarNode->m_fCostToHere + pxAStarNode->m_fCostToGoal;
            InsertNodeInOpenList(pxAStarNode);
        }
    }

    while ((pxAStarNode = PopOpenListHead()) != NULL) {

        const T1 &xNode = pxAStarNode->m_xNode;


        if (GoalAchieved(xNode)) {

            break;
        }


        unsigned int uNumLinks = 0;
        if (!GetNumberOfLinks(pxAStarNode->m_xNode, uNumLinks)) {

            uNumLinks = 0;
        }
        for (unsigned int u = 0; u < uNumLinks; ++u) {


            if (!CanUseLink(xNode, u)) {

                continue;
            }

            const T1 *pxTargetNode = NULL;
            if (!GetLinkedNode(xNode, u, pxTargetNode) || pxTargetNode == NULL) {

                continue;
            }

            AStarNode *pxLinkedAStarNode = GetAStarNode(*pxTargetNode);
            if (pxLinkedAStarNode == NULL) {

                continue;
            }






            const float fCostToHere = pxAStarNode->m_fCostToHere + CalculateTraversalCost(xNode, u, *pxTargetNode);




            if (fCostToHere >= pxLinkedAStarNode->m_fCostToHere) {

                continue;
            }

            pxLinkedAStarNode->m_fCostToHere = fCostToHere;
            pxLinkedAStarNode->m_fCostToGoal = EstimateCostToGoal(*pxTargetNode);
            pxLinkedAStarNode->m_fTotalCost = pxLinkedAStarNode->m_fCostToHere + pxLinkedAStarNode->m_fCostToGoal;
            pxLinkedAStarNode->m_pxParent = pxAStarNode;

            InsertNodeInOpenList(pxLinkedAStarNode);
        }
    }


    const bool bOk = pxAStarNode != NULL;
    while (pxAStarNode != NULL) {

        xRoute.PushFront(pxAStarNode->m_xNode);
        pxAStarNode = pxAStarNode->m_pxParent;
    }

    ShutdownSearch();
    return bOk;
}
// match: 0x014453C0
template <typename T1, typename T2>
inline void Asura_AStarSearch<T1, T2>::ShutdownSearch()
{
    m_xOpenList.Clear();

    for (AllNodesIterator xIter = m_xNodeCollection.BeginIteration(); xIter.IsIterating(); xIter.Next()) {

        DestroyAStarNode(xIter.GetData());
    }
    m_xNodeCollection.Clear();
}
// match: 0x01800AB0
template <typename T1, typename T2>
inline typename Asura_AStarSearch<T1, T2>::AStarNode *Asura_AStarSearch<T1, T2>::GetAStarNode(const T1 &xNode)
{


    AStarNode **ppxAStarNodeEntry = m_xNodeCollection.Find(xNode);
    if (ppxAStarNodeEntry != NULL) {

        return *ppxAStarNodeEntry;

    } else {

        AStarNode *pxAStarNode = CreateAStarNode(xNode);
        if (pxAStarNode != NULL) {

            if (!m_xNodeCollection.Insert(xNode, pxAStarNode)) {

                DestroyAStarNode(pxAStarNode);
                pxAStarNode = NULL;
            }
        }
        return pxAStarNode;
    }
}
#include "Core/Asura_MemoryManagement_DebugOff.h"
// match: 0x01801EE0
template <typename T1, typename T2>
inline typename Asura_AStarSearch<T1, T2>::AStarNode *Asura_AStarSearch<T1, T2>::CreateAStarNode(const T1 &xNode)
{
    void *pMemory = s_xAStarNodeMempool.Allocate();
    if (pMemory != NULL) {

        return new (pMemory) AStarNode(xNode);

    } else {

        return NULL;
    }
}
#include "Core/Asura_MemoryManagement_DebugOn.h"
// match: 0x01446300
template <typename T1, typename T2>
inline void Asura_AStarSearch<T1, T2>::DestroyAStarNode(AStarNode *pxAStarNode)
{

    s_xAStarNodeMempool.Deallocate(pxAStarNode);
}
// match: 0x01800BF0
template <typename T1, typename T2>
inline void Asura_AStarSearch<T1, T2>::InsertNodeInOpenList(AStarNode *pxAStarNode)
{
    if (pxAStarNode->m_bInOpenList) {


        m_xOpenList.FindAndErase(pxAStarNode);
    }






    OpenNodesIterator xIter = Asura_CollectionHelper_Algorithms::LowerBound(m_xOpenList.GetBegin(), m_xOpenList.GetEnd(), pxAStarNode, CmpAStarNodeCosts());
    m_xOpenList.Insert(xIter, pxAStarNode);
    pxAStarNode->m_bInOpenList = true;
}
// match: 0x01800D10
template <typename T1, typename T2>
inline typename Asura_AStarSearch<T1, T2>::AStarNode *Asura_AStarSearch<T1, T2>::PopOpenListHead()
{
    AStarNode *const *const ppxAStarNode = m_xOpenList.GetFront();
    if (ppxAStarNode != NULL) {

        AStarNode *const pxAStarNode = *ppxAStarNode;
        m_xOpenList.PopFront();
        pxAStarNode->m_bInOpenList = false;
        return pxAStarNode;

    } else {

        return NULL;
    }
}
