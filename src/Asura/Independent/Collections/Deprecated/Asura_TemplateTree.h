#pragma once

#include "Core/Asura_Maths.h"
#include "Debugging/Asura_LogFile.h"
class Asura_Chunk_Stream;

struct Asura_TemplateTree_DefaultCompareFunction {
    // match: 0x00B7E2C0
    template <class KEY>
    static int Compare(const KEY xKey1, const KEY xKey2)
    {
        if (xKey1 > xKey2)
        {
            return 1;
        }
        else if (xKey1 < xKey2)
        {
            return -1;
        }
        else
        {
            return 0;
        }
    }
};
template <class KEY, class DATA, class COMPARE_CLASS>
class Asura_TemplateTree;

template <class KEY, class DATA, class COMPARE_CLASS>
class Asura_TemplateTree_Node {
    friend class Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>;
    template <typename T1, typename T2, typename T3> friend class Asura_TemplateTree_Iterator; template <typename T1, typename T2, typename T3> friend class Asura_TemplateTree_ConstIterator;    Asura_TemplateTree_Node(const Asura_TemplateTree_Node &);
    Asura_TemplateTree_Node();
    Asura_TemplateTree_Node &operator=(const Asura_TemplateTree_Node &);

public:






























































    // match: 0x00F6AC10
    Asura_TemplateTree_Node(const KEY xKey, Asura_Chunk_Stream &xStream)
        : m_xKey(xKey), m_xData(xKey, xStream), m_pxLower(NULL), m_pxHigher(NULL),
          m_sBalanceFactor(0), m_usDepth(0)
    {
    }

    // match: 0x00FF4420
    Asura_TemplateTree_Node(const KEY xKey)
        : m_xKey(xKey), m_pxLower(NULL), m_pxHigher(NULL),
          m_sBalanceFactor(0), m_usDepth(0)
    {
    }

    // match: 0x0140E110
    Asura_TemplateTree_Node(const KEY xKey, const DATA xData)
        : m_xKey(xKey), m_xData(xData), m_pxLower(NULL), m_pxHigher(NULL),
          m_sBalanceFactor(0), m_usDepth(0)
    {
    }

    short CalculateBalanceFactor() const;
    unsigned short CalculateDepth() const;
    // match: 0x00BDC8F0
    void UpdateBalanceFactorAndDepth()
    {
        const unsigned short usLeftDepth = (m_pxLower == NULL) ? 1 : (m_pxLower->m_usDepth + 1);
        const unsigned short usRightDepth = (m_pxHigher == NULL) ? 1 : (m_pxHigher->m_usDepth + 1);
        m_sBalanceFactor = static_cast<short>(usRightDepth) - static_cast<short>(usLeftDepth);
        m_usDepth = Asura_Maths::Max<unsigned short>(usLeftDepth, usRightDepth);
    }

protected:
    float CalculateCulmulativeDepthOfNodes(const unsigned short) const;

private:
    KEY m_xKey;
    DATA m_xData;
    Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *m_pxLower;
    Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *m_pxHigher;
    short m_sBalanceFactor;
    unsigned short m_usDepth;
};

template <class KEY, class DATA, class COMPARE_CLASS = Asura_TemplateTree_DefaultCompareFunction>
class Asura_TemplateTree {
public:
    typedef void __cdecl TraverseFunction(KEY, DATA *);
    typedef bool __cdecl TraverseWithUserDataFunction(KEY, DATA *, void *);
    typedef void __cdecl TraverseFunction_Const(KEY, const DATA *);
    typedef bool __cdecl TraverseWithUserDataFunction_Const(KEY, const DATA *, void *);
private:


    Asura_TemplateTree(const Asura_TemplateTree &);

public:
    // match: 0x00BDBA90
    Asura_TemplateTree()
    {
        m_pxFirstRoot = NULL;
        m_iNumberOfNodes = 0;
        m_bTraversalInProgress = false;
        m_uIterationCount = 0;
        m_pxDeletionKeyList = NULL;
        m_uNumberOfNodesToDelete = 0;
        m_pxParentTree = NULL;
        m_bAutoBalancing = true;
    }
    // match: 0x00BDB620
    ~Asura_TemplateTree()
    {
        FreeAll();
    }
    Asura_TemplateTree &operator=(const Asura_TemplateTree &);
    void Reset();






    // match: 0x00BDBB30
    DATA *GetData(const KEY xSearchKey, const bool bSearchParentTree = true) const
    {
        Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> **ppxNode = FindNode(xSearchKey);
        if (!ppxNode)
        {
            if (m_pxParentTree && bSearchParentTree)
            {
                return m_pxParentTree->GetData(xSearchKey, true);
            }
            else
            {
                return NULL;
            }
        }
        else
        {
            Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxNode = (ppxNode == NULL) ? NULL : *ppxNode;
            DATA *pxData = (pxNode == NULL) ? NULL : &pxNode->m_xData;
            return pxData;
        }
    }

    bool CanAddNode() const;
    DATA *AddNode(const KEY xKey);
    DATA *AddNode(const KEY xKey, Asura_Chunk_Stream &xStream);
    DATA *AddNode(const KEY xKey, const DATA &xData);
    DATA *AddOrFindNode(const KEY xKey, bool *pbFound, const bool bSearchParents);
    bool DeleteNode(const KEY xSearchKey);
    bool Replace(const KEY xOldKey, const KEY xNewKey);
    float CalculateAverageDepthPerNode() const;
    void SetAutoBalancing(const bool bEnable);
    bool IsAutoBalancing() const;
    int GetNumberOfNodes() const;
    KEY *MakeKeyList() const;
    DATA **MakeDataList() const;
    void Traverse(TraverseWithUserDataFunction_Const *pfnFunc, void *pUserData) const;
    void Traverse(TraverseFunction_Const *pfnFunc) const;
    void Traverse(TraverseWithUserDataFunction *pfnFunc, void *pUserData);
    void Traverse(TraverseFunction *pfnFunc);
    void SetParent(Asura_TemplateTree *pxParent);
private:
    void BeginIteration();
    void EndIteration();
    template <typename T1, typename T2, typename T3> friend class Asura_TemplateTree_Iterator; template <typename T1, typename T2, typename T3> friend class Asura_TemplateTree_ConstIterator;
    void FreeAll();
    void FreeAllRecursive(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxNode);
    Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> **FindNode(const KEY xSearchKey) const;
    static bool OperatorEquTraverseCallback(KEY, const DATA *, void *);
    KEY *MakeKeyListRecursive(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *, KEY *) const;
    DATA **MakeDataListRecursive(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *, DATA **) const;
    bool TraverseRecursive(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *, TraverseWithUserDataFunction_Const *, void *) const;
    void TraverseRecursive(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *, TraverseFunction_Const *) const;
    bool TraverseRecursive(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *, TraverseWithUserDataFunction *, void *);
    void TraverseRecursive(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxNode, TraverseFunction *pfnFunc);
    void FreeDeletedNodesList();
    int Compare(const KEY xSearchKey, const Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> &xCurrentNode, const int iComparison) const;
    void RotateOnceLeft(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *&pxRoot);
    void RotateOnceRight(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *&pxRoot);
    void RotateTwiceLeft(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *&pxRoot);
    void RotateTwiceRight(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *&pxRoot);
    void ReBalance(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *&pxRoot);
    DATA *Insert(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> &xItem);
    Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *Insert(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> &xItem, Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *&pxRoot);
    Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *Unlink(const KEY xKey);
    Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *Unlink(const KEY xKey, Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *&pxRoot, const int iComparison);

    Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *m_pxFirstRoot;
    int m_iNumberOfNodes;
    mutable bool m_bTraversalInProgress;
    unsigned int m_uIterationCount;
    KEY *m_pxDeletionKeyList;
    unsigned int m_uNumberOfNodesToDelete;
    Asura_TemplateTree<KEY, DATA, COMPARE_CLASS> *m_pxParentTree;
    bool m_bAutoBalancing;
};







// match: 0x013D3C50
template <class KEY, class DATA, class COMPARE_CLASS>
Asura_TemplateTree<KEY, DATA, COMPARE_CLASS> &Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::operator=(const Asura_TemplateTree &xRHS)
{
    Reset();

    TraverseWithUserDataFunction_Const *pfnCallback = OperatorEquTraverseCallback;

    xRHS.Traverse(pfnCallback, this);
    return *this;
}
// match: 0x00BDB670
template <class KEY, class DATA, class COMPARE_CLASS>
void Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::Reset()
{
    FreeAll();
    m_iNumberOfNodes = 0;
    m_pxFirstRoot = NULL;
}




























































































// match: 0x01204580
template <class KEY, class DATA, class COMPARE_CLASS>
bool Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::CanAddNode() const
{
    return !m_bTraversalInProgress && m_uIterationCount <= 0;
}
// match: 0x0140DC40
template <class KEY, class DATA, class COMPARE_CLASS>
DATA *Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::AddNode(const KEY xKey, const DATA &xData)
{
    if (m_bTraversalInProgress)
    {
        ASURA_ASSERT(false, "Cannot add a binary-tree node during a traversal.");
        return NULL;
    }
    else if (m_uIterationCount > 0)
    {
        ASURA_ASSERT(false, "Cannot add a binary-tree node during iteration.");
        return NULL;
    }
    else
    {
        Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxNewNode = new Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS>(xKey, xData);
        DATA *pxData = Insert(*pxNewNode);


        if (!pxData)
        {
            delete pxNewNode;
            return NULL;
        }
        else
        {
            return pxData;
        }
    }
}
// match: 0x00F69100
template <class KEY, class DATA, class COMPARE_CLASS>
DATA *Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::AddNode(const KEY xKey, Asura_Chunk_Stream &xStream)
{
    if (m_bTraversalInProgress)
    {
        ASURA_ASSERT(false, "Cannot add a binary-tree node during a traversal.");
        return NULL;
    }
    else if (m_uIterationCount > 0)
    {
        ASURA_ASSERT(false, "Cannot add a binary-tree node during iteration.");
        return NULL;
    }
    else
    {
        Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxNewNode = new Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS>(xKey, xStream);
        DATA *pxData = Insert(*pxNewNode);


        if (!pxData)
        {
            delete pxNewNode;
            return NULL;
        }
        else
        {
            return pxData;
        }
    }
}
// match: 0x00FF3720
template <class KEY, class DATA, class COMPARE_CLASS>
DATA *Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::AddNode(const KEY xKey)
{
    if (m_bTraversalInProgress) {

        ASURA_ASSERT(false, "Cannot add a binary-tree node during a traversal.");
        return NULL;
    } else if (m_uIterationCount > 0) {


        ASURA_ASSERT(false, "Cannot add a binary-tree node during iteration.");
        return NULL;
    } else {


        Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxNewNode = new Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS>(xKey);
        DATA *pxData = Insert(*pxNewNode);

        if (pxData == NULL) {

            delete pxNewNode;
            return NULL;
        } else {
            return pxData;
        }
    }
}






// match: 0x00C2B4A0
template <class KEY, class DATA, class COMPARE_CLASS>
DATA *Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::AddOrFindNode(const KEY xKey, bool *pbDidExist, const bool bSearchParentTree)
{
    DATA *pxExistingData = GetData(xKey, bSearchParentTree);
    const bool bDidExist = (pxExistingData != NULL);
    if (pbDidExist != NULL)
    {
        *pbDidExist = bDidExist;
    }
    if (bDidExist)
    {
        return pxExistingData;
    }
    else
    {
        return AddNode(xKey);
    }
}


// match: 0x00BDB8D0
template <class KEY, class DATA, class COMPARE_CLASS>
bool Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::DeleteNode(const KEY xSearchKey)
{
    if (m_bTraversalInProgress || m_uIterationCount > 0)
    {
        if (!m_pxDeletionKeyList)
        {
            m_pxDeletionKeyList = new KEY[m_iNumberOfNodes];
        }
        m_pxDeletionKeyList[m_uNumberOfNodesToDelete] = xSearchKey;
        m_uNumberOfNodesToDelete++;
        return true;
    }
    else
    {
        Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxNode = Unlink(xSearchKey);
        if (!pxNode)
        {
            return false;
        }
        else
        {
            delete pxNode;
            return true;
        }
    }
}
// match: 0x00D46EF0
template <class KEY, class DATA, class COMPARE_CLASS>
bool Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::Replace(const KEY xOldKey, const KEY xNewKey)
{
    if (m_bTraversalInProgress)
    {
        ASURA_ASSERT(false, "Cannot replace a binary-tree node during a traversal.");
        return false;
    }
    else if (m_uIterationCount > 0)
    {
        ASURA_ASSERT(false, "Cannot replace a binary-tree node during iteration.");
        return false;
    }
    else
    {

        if (GetData(xNewKey, true))
        {
            return false;
        }
        else
        {

            Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxRenamedNode = Unlink(xOldKey);

            if (pxRenamedNode == NULL)
            {
                return false;
            }
            else
            {

                pxRenamedNode->m_xKey = xNewKey;

                {
                    DATA *pxData = Insert(*pxRenamedNode);


                    return pxData != NULL;
                }
            }
        }
    }
}

























// match: 0x00FF3930
template <class KEY, class DATA, class COMPARE_CLASS>
int Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::GetNumberOfNodes() const { return m_iNumberOfNodes; }

// match: 0x00FF40A0
template <class KEY, class DATA, class COMPARE_CLASS>
KEY *Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::MakeKeyList() const
{
    if (m_pxFirstRoot == NULL) {

        return NULL;
    } else {




        KEY *axKeyIDs = new KEY[m_iNumberOfNodes];


        MakeKeyListRecursive(m_pxFirstRoot, axKeyIDs);
        return axKeyIDs;
    }
}

// match: 0x00FF46F0
template <class KEY, class DATA, class COMPARE_CLASS>
KEY *Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::MakeKeyListRecursive(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxNode, KEY *pxKeyList) const
{
    if (pxNode->m_pxLower != NULL) {
        pxKeyList = MakeKeyListRecursive(pxNode->m_pxLower, pxKeyList);
    }
    if (pxNode->m_pxHigher != NULL) {
        pxKeyList = MakeKeyListRecursive(pxNode->m_pxHigher, pxKeyList);
    }
    *pxKeyList = pxNode->m_xKey;
    ++pxKeyList;
    return pxKeyList;
}



// match: 0x00BE00B0
template <class KEY, class DATA, class COMPARE_CLASS>
void Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::Traverse(TraverseFunction *pfnFunc)
{
    m_bTraversalInProgress = true;
    if (m_pxFirstRoot) TraverseRecursive(m_pxFirstRoot, pfnFunc);
    FreeDeletedNodesList();
    m_bTraversalInProgress = false;
}


// match: 0x00CEDAA0
template <class KEY, class DATA, class COMPARE_CLASS>
void Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::Traverse(TraverseWithUserDataFunction *pfnFunc, void *pUserData)
{
    m_bTraversalInProgress = true;
    if (m_pxFirstRoot) TraverseRecursive(m_pxFirstRoot, pfnFunc, pUserData);
    FreeDeletedNodesList();
    m_bTraversalInProgress = false;
}








// match: 0x013D4340
template <class KEY, class DATA, class COMPARE_CLASS>
void Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::Traverse(TraverseWithUserDataFunction_Const *pfnFunc, void *pUserData) const
{
    m_bTraversalInProgress = true;
    if (m_pxFirstRoot) TraverseRecursive(m_pxFirstRoot, pfnFunc, pUserData);
    ASURA_ASSERT(m_pxDeletionKeyList == NULL, "Cannot delete during const traversal!");
    m_bTraversalInProgress = false;
}






// match: 0x00CEEFF0
template <class KEY, class DATA, class COMPARE_CLASS>
void Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::BeginIteration()
{
    m_uIterationCount = m_uIterationCount + 1;
}
// match: 0x00CEE920
template <class KEY, class DATA, class COMPARE_CLASS>
void Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::EndIteration()
{
    if (m_uIterationCount == 0u) {

        ASURA_ASSERT(false, "Mismatch between call to \"BeginIteration()\" and \"EndIteration\".");

        return;
    }
    m_uIterationCount = m_uIterationCount - 1;

    if (m_uIterationCount == 0u) {

        FreeDeletedNodesList();

    }
}
// match: 0x00BDBC30
template <class KEY, class DATA, class COMPARE_CLASS> void Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::FreeAll()
{
    ASURA_ASSERT((m_uIterationCount == 0), "This binary-tree is still being iterated over.");


    const int iDepth = (m_pxFirstRoot == NULL) ? 0 : m_pxFirstRoot->m_usDepth;
    const int iNumNodesLog2 = Asura_Maths::GetCeilLog2(m_iNumberOfNodes);







    ASURA_ASSERTF((iDepth <= ((iNumNodesLog2 * 2) + 1)), "Binary-tree is very unbalanced (m_iNumberOfNodes = %d, iDepth = %d, iNumNodesLog2 = %d)", m_iNumberOfNodes, iDepth, iNumNodesLog2);


    if (m_pxFirstRoot) FreeAllRecursive(m_pxFirstRoot);

    delete[] m_pxDeletionKeyList;
    m_pxDeletionKeyList = NULL;
    m_uNumberOfNodesToDelete = 0;




}
// match: 0x00BDC200
template <class KEY, class DATA, class COMPARE_CLASS> void Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::FreeAllRecursive(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxNode)
{
    if (pxNode->m_pxLower)
    {
        FreeAllRecursive(pxNode->m_pxLower);
    }
    if (pxNode->m_pxHigher)
    {
        FreeAllRecursive(pxNode->m_pxHigher);
    }

    delete pxNode;
}
// match: 0x00BDC2B0
template <class KEY, class DATA, class COMPARE_CLASS> Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> **Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::FindNode(const KEY xSearchKey) const
{
    Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> **ppxNode = const_cast<Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> **>(&m_pxFirstRoot);


    while (ppxNode)
    {
        Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxNode = *ppxNode;

        if (!pxNode)
        {

            return NULL;
        }
        else
        {
            const int iCompare = COMPARE_CLASS::Compare(xSearchKey, pxNode->m_xKey);

            if (iCompare < 0)
            {
                ppxNode = &pxNode->m_pxLower;
            }
            else if (iCompare > 0)
            {
                ppxNode = &pxNode->m_pxHigher;
            }
            else
            {
                return ppxNode;
            }
        }
    }


    return NULL;
}
// match: 0x013D4490
template <class KEY, class DATA, class COMPARE_CLASS> bool Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::OperatorEquTraverseCallback(KEY xKey, const DATA *pxData, void *pUserData)
{
    Asura_TemplateTree *pxLHS = static_cast<Asura_TemplateTree *>(pUserData);

    pxLHS->AddNode(xKey, *pxData);

    return true;
}































// match: 0x00BE0540
template <class KEY, class DATA, class COMPARE_CLASS>
void Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::TraverseRecursive(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxNode, TraverseFunction *pfnFunc)
{
    if (pxNode->m_pxLower)
    {
        TraverseRecursive(pxNode->m_pxLower, pfnFunc);
    }
    if (pxNode->m_pxHigher)
    {
        TraverseRecursive(pxNode->m_pxHigher, pfnFunc);
    }

    pfnFunc(pxNode->m_xKey, &pxNode->m_xData);
}
// match: 0x00CEE430
template <class KEY, class DATA, class COMPARE_CLASS> bool Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::TraverseRecursive(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxNode, TraverseWithUserDataFunction *pfnFunc, void *pUserData)
{
    if (pxNode->m_pxLower != NULL)
    {
        if (!TraverseRecursive(pxNode->m_pxLower, pfnFunc, pUserData)) return false;
    }
    if (pxNode->m_pxHigher != NULL)
    {
        if (!TraverseRecursive(pxNode->m_pxHigher, pfnFunc, pUserData)) return false;
    }

    return pfnFunc(pxNode->m_xKey, &pxNode->m_xData, pUserData);
}














// match: 0x013D4D20
template <class KEY, class DATA, class COMPARE_CLASS>
bool Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::TraverseRecursive(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxNode, TraverseWithUserDataFunction_Const *pfnFunc, void *pUserData) const
{
    if (pxNode->m_pxLower != NULL)
    {
        if (!TraverseRecursive(pxNode->m_pxLower, pfnFunc, pUserData)) return false;
    }
    if (pxNode->m_pxHigher != NULL)
    {
        if (!TraverseRecursive(pxNode->m_pxHigher, pfnFunc, pUserData)) return false;
    }

    return pfnFunc(pxNode->m_xKey, &pxNode->m_xData, pUserData);
}


































































// match: 0x00BDBF50
template <class KEY, class DATA, class COMPARE_CLASS>
void Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::FreeDeletedNodesList()
{
    if (m_pxDeletionKeyList)
    {
        for (unsigned int u = 0; u < m_uNumberOfNodesToDelete; u++)
        {
            const KEY xKey = m_pxDeletionKeyList[u];
            Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxNode = Unlink(xKey);

            delete pxNode;
        }

        delete[] m_pxDeletionKeyList;
        m_pxDeletionKeyList = NULL;
        m_uNumberOfNodesToDelete = 0;
    }
}






// match: 0x00BDC770
template <class KEY, class DATA, class COMPARE_CLASS>
int Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::Compare(const KEY xSearchKey, const Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> &xCurrentNode, const int iComparison) const
{
    if (iComparison < 0)
    {
        return (xCurrentNode.m_pxLower == NULL) ? 0 : -1;
    }
    else if (iComparison > 0)
    {
        return (xCurrentNode.m_pxHigher == NULL) ? 0 : 1;
    }
    else
    {
        return COMPARE_CLASS::Compare(xSearchKey, xCurrentNode.m_xKey);
    }
}




// match: 0x00BDCA50
template <class KEY, class DATA, class COMPARE_CLASS>
void Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::RotateOnceLeft(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *&pxRoot)
{
    Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxOldRoot = pxRoot;
    ASURA_ASSERT(pxOldRoot->m_pxHigher, "Unexpected NULL pointer in TemplateTree_Node");
    pxRoot = pxOldRoot->m_pxHigher;
    pxOldRoot->m_pxHigher = pxRoot->m_pxLower;
    pxRoot->m_pxLower = pxOldRoot;
    pxOldRoot->UpdateBalanceFactorAndDepth();
    pxRoot->UpdateBalanceFactorAndDepth();
}






// match: 0x00BDCB40
template <class KEY, class DATA, class COMPARE_CLASS>
void Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::RotateOnceRight(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *&pxRoot)
{
    Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxOldRoot = pxRoot;
    ASURA_ASSERT(pxOldRoot->m_pxLower, "Unexpected NULL pointer in TemplateTree_Node");
    pxRoot = pxOldRoot->m_pxLower;
    pxOldRoot->m_pxLower = pxRoot->m_pxHigher;
    pxRoot->m_pxHigher = pxOldRoot;
    pxOldRoot->UpdateBalanceFactorAndDepth();
    pxRoot->UpdateBalanceFactorAndDepth();
}










// match: 0x00BDCC30
template <class KEY, class DATA, class COMPARE_CLASS>
void Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::RotateTwiceLeft(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *&pxRoot)
{
    Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxOldRoot = pxRoot;
    Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxOldOtherDirectionSubTree = pxRoot->m_pxHigher;
    ASURA_ASSERT(pxOldRoot->m_pxHigher->m_pxLower, "Unexpected NULL pointer in TemplateTree_Node");
    ASURA_ASSERT(pxOldOtherDirectionSubTree, "Unexpected NULL pointer in TemplateTree_Node");
    pxRoot = pxOldRoot->m_pxHigher->m_pxLower;
    pxOldRoot->m_pxHigher = pxRoot->m_pxLower;
    pxRoot->m_pxLower = pxOldRoot;
    pxOldOtherDirectionSubTree->m_pxLower = pxRoot->m_pxHigher;
    pxRoot->m_pxHigher = pxOldOtherDirectionSubTree;
    pxOldRoot->UpdateBalanceFactorAndDepth();
    pxOldOtherDirectionSubTree->UpdateBalanceFactorAndDepth();
    pxRoot->UpdateBalanceFactorAndDepth();
}








// match: 0x00BDCDC0
template <class KEY, class DATA, class COMPARE_CLASS>
void Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::RotateTwiceRight(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *&pxRoot)
{
    Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxOldRoot = pxRoot;
    Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxOldOtherDirectionSubTree = pxRoot->m_pxLower;
    ASURA_ASSERT(pxOldRoot->m_pxLower->m_pxHigher, "Unexpected NULL pointer in TemplateTree_Node");
    ASURA_ASSERT(pxOldOtherDirectionSubTree, "Unexpected NULL pointer in TemplateTree_Node");
    pxRoot = pxOldRoot->m_pxLower->m_pxHigher;
    pxOldRoot->m_pxLower = pxRoot->m_pxHigher;
    pxRoot->m_pxHigher = pxOldRoot;
    pxOldOtherDirectionSubTree->m_pxHigher = pxRoot->m_pxLower;
    pxRoot->m_pxLower = pxOldOtherDirectionSubTree;
    pxOldRoot->UpdateBalanceFactorAndDepth();
    pxOldOtherDirectionSubTree->UpdateBalanceFactorAndDepth();
    pxRoot->UpdateBalanceFactorAndDepth();
}
// match: 0x00BDC810
template <class KEY, class DATA, class COMPARE_CLASS>
void Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::ReBalance(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *&pxRoot)
{
    if (pxRoot->m_sBalanceFactor < -1)
    {
        if (pxRoot->m_pxLower->m_sBalanceFactor > 1)
        {
            RotateTwiceRight(pxRoot);
        }
        else
        {
            RotateOnceRight(pxRoot);
        }
    }
    else if (pxRoot->m_sBalanceFactor > 1)
    {
        if (pxRoot->m_pxHigher->m_sBalanceFactor < -1)
        {
            RotateTwiceLeft(pxRoot);
        }
        else
        {
            RotateOnceLeft(pxRoot);
        }
    }
}
























// match: 0x0140E190
template <class KEY, class DATA, class COMPARE_CLASS>
Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::Insert(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> &xItem, Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *&pxRoot)
{

    if (!pxRoot) {


        pxRoot = &xItem;
        xItem.UpdateBalanceFactorAndDepth();
        return NULL;
    }
    else {


        const unsigned short usOldDepth = pxRoot->m_usDepth;

        int iResult = Compare(xItem.m_xKey, *pxRoot, 0);
        Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxFound = NULL;


        if (iResult < 0) {


            pxFound = Insert(xItem, pxRoot->m_pxLower);

            if (pxFound) {


                return pxFound;
            }
        }
        else if (iResult > 0) {


            pxFound = Insert(xItem, pxRoot->m_pxHigher);

            if (pxFound) {


                return pxFound;
            }
        }
        else {


            return pxRoot;
        }


        if (m_bAutoBalancing) {


            pxRoot->UpdateBalanceFactorAndDepth();





            if (pxRoot->m_usDepth != usOldDepth) {

                ReBalance(pxRoot);
            }
        }


        return NULL;
    }
}






// match: 0x00BDC4E0
template <class KEY, class DATA, class COMPARE_CLASS>
Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::Unlink(const KEY xKey, Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *&pxRoot, const int iComparison)
{
    if (!pxRoot)
    {
        return NULL;
    }
    else
    {
        const unsigned short usOldDepth = pxRoot->m_usDepth;
        int iResult = Compare(xKey, *pxRoot, iComparison);
        Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxFoundData = NULL;
        if (iResult < 0)
        {
            pxFoundData = Unlink(xKey, pxRoot->m_pxLower, iComparison);
            if (!pxFoundData)
            {
                return NULL;
            }
        }
        else if (iResult > 0)
        {
            pxFoundData = Unlink(xKey, pxRoot->m_pxHigher, iComparison);
            if (!pxFoundData)
            {
                return NULL;
            }
        }
        else
        {
            pxFoundData = pxRoot;
            if (!pxRoot->m_pxLower && !pxRoot->m_pxHigher)
            {
                pxRoot = NULL;
                return pxFoundData;
            }
            else if (!pxRoot->m_pxLower || !pxRoot->m_pxHigher)
            {
                Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxToUnlink = pxRoot;
                Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxHigher = pxRoot->m_pxHigher;
                pxRoot = (pxHigher == NULL) ? pxRoot->m_pxLower : pxHigher;
                pxToUnlink->m_pxLower = NULL;
                pxToUnlink->m_pxHigher = NULL;
                return pxFoundData;
            }
            else
            {
                Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxToUnlink = Unlink(xKey, pxRoot->m_pxHigher, -1);
                pxRoot = pxToUnlink;
                pxToUnlink->m_pxLower = pxFoundData->m_pxLower;
                pxToUnlink->m_pxHigher = pxFoundData->m_pxHigher;
                pxFoundData->m_pxLower = NULL;
                pxFoundData->m_pxHigher = NULL;
            }
        }

        if (m_bAutoBalancing)
        {
            pxRoot->UpdateBalanceFactorAndDepth();
            if (pxRoot->m_usDepth != usOldDepth)
            {
                ReBalance(pxRoot);
            }
        }
        return pxFoundData;
    }
}



























































// match: 0x0140E080
template <class KEY, class DATA, class COMPARE_CLASS>
DATA *Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::Insert(Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> &xItem)
{
    Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxExistingNode = Insert(xItem, m_pxFirstRoot);


    if (!pxExistingNode) {

        m_iNumberOfNodes++;



        return &xItem.m_xData;
    }
    else {

        return NULL;
    }
}
// match: 0x011990D0
template <class KEY, class DATA, class COMPARE_CLASS>
Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *Asura_TemplateTree<KEY, DATA, COMPARE_CLASS>::Unlink(const KEY xKey)
{
    Asura_TemplateTree_Node<KEY, DATA, COMPARE_CLASS> *pxNode = Unlink(xKey, m_pxFirstRoot, 0);
    if (!pxNode)
    {
        return NULL;
    }
    else
    {
        pxNode->m_pxLower = NULL;
        pxNode->m_pxHigher = NULL;
        m_iNumberOfNodes--;
        return pxNode;
    }
}
// pdbx: 0x1E3F5, 1 bytes
struct Asura_TemplateTree_FastCompareFunction31Bit {
    // match: 0x00F3B010
    template <typename T>
    static int Compare(const T xKey1, const T xKey2)
    {
        return static_cast<int>(xKey2 - xKey1);
    }
};

// pdbx: class template (7 instances in PDB)
template <typename T1, typename T2, typename T3 = Asura_TemplateTree_DefaultCompareFunction>
class Asura_TemplateTree_ConstIterator {
public:
    Asura_TemplateTree_ConstIterator(const Asura_TemplateTree<T1, T2, T3> &);
private:
    Asura_TemplateTree_ConstIterator();
    Asura_TemplateTree_ConstIterator(const Asura_TemplateTree_ConstIterator<T1, T2, T3> &);
public:
    ~Asura_TemplateTree_ConstIterator();
    void Restart();
    bool Done() const;
    void Next();
    const T2 *GetCurrent() const;
    T1 GetCurrentKey() const;
protected:
    void Begin();
    void End();
    void FillItemArray(const Asura_TemplateTree_Node<T1, T2, T3> *);
private:
    /* 0x0000 */ Asura_TemplateTree<T1, T2, T3> &m_xTree;
    /* 0x0004 */ const Asura_TemplateTree_Node<T1, T2, T3> **m_ppxNodes;
    /* 0x0008 */ unsigned int m_uNumNodes;
    /* 0x000C */ unsigned int m_uCurrentNode;
    Asura_TemplateTree_ConstIterator<T1, T2, T3> &operator=(const Asura_TemplateTree_ConstIterator<T1, T2, T3> &);
};

// pdbx: class template (13 instances in PDB)
template <typename T1, typename T2, typename T3>
class Asura_TemplateTree_Iterator {
public:
    Asura_TemplateTree_Iterator(Asura_TemplateTree<T1, T2, T3> &);
private:
    Asura_TemplateTree_Iterator();
    Asura_TemplateTree_Iterator(const Asura_TemplateTree_Iterator<T1, T2, T3> &);
public:
    ~Asura_TemplateTree_Iterator();
    void Restart();
    bool Done() const;
    void Next();
    T2 *GetCurrent() const;
    T1 GetCurrentKey() const;
protected:
    void Begin();
    void End();
    void FillItemArray(Asura_TemplateTree_Node<T1, T2, T3> *);
private:
    /* 0x0000 */ Asura_TemplateTree<T1, T2, T3> &m_xTree;
    /* 0x0004 */ Asura_TemplateTree_Node<T1, T2, T3> **m_ppxNodes;
    /* 0x0008 */ unsigned int m_uNumNodes;
    /* 0x000C */ unsigned int m_uCurrentNode;
    /* 0x0010 */ bool m_bIterating;
    Asura_TemplateTree_Iterator<T1, T2, T3> &operator=(const Asura_TemplateTree_Iterator<T1, T2, T3> &);
};









































































































































































































// match: 0x00CEE6D0
template <typename T1, typename T2, typename T3>
Asura_TemplateTree_Iterator<T1, T2, T3>::Asura_TemplateTree_Iterator(Asura_TemplateTree<T1, T2, T3> &xTree)
    : m_xTree(xTree), m_ppxNodes(NULL), m_uNumNodes(0u), m_uCurrentNode(0u), m_bIterating(false)
{
    Begin();
}
// match: 0x00CEDB90
template <typename T1, typename T2, typename T3>
Asura_TemplateTree_Iterator<T1, T2, T3>::~Asura_TemplateTree_Iterator()
{
    End();
}





// match: 0x00CEDBE0
template <typename T1, typename T2, typename T3>
bool Asura_TemplateTree_Iterator<T1, T2, T3>::Done() const
{
    return m_ppxNodes == NULL;
}
// match: 0x00CEDC30
template <typename T1, typename T2, typename T3>
void Asura_TemplateTree_Iterator<T1, T2, T3>::Next()
{
    m_uCurrentNode = m_uCurrentNode + 1;
    if (m_uCurrentNode == m_uNumNodes) {
        End();
    }
}
// match: 0x00CEDCB0
template <typename T1, typename T2, typename T3>
T2 *Asura_TemplateTree_Iterator<T1, T2, T3>::GetCurrent() const
{
    if (m_ppxNodes == NULL) {
        return NULL;
    } else {
        return &m_ppxNodes[m_uCurrentNode]->m_xData;
    }
}

// match: 0x016B2020
template <typename T1, typename T2, typename T3>
T1 Asura_TemplateTree_Iterator<T1, T2, T3>::GetCurrentKey() const
{
    if (m_ppxNodes == NULL) {

        return 0;

    } else {

        return m_ppxNodes[m_uCurrentNode]->m_xKey;
    }
}
// match: 0x00CEEDA0
template <typename T1, typename T2, typename T3>
void Asura_TemplateTree_Iterator<T1, T2, T3>::Begin()
{
    if (!m_bIterating) {

        m_uCurrentNode = 0u;
        m_uNumNodes = m_xTree.GetNumberOfNodes();

        if (m_uNumNodes == 0u) {

            m_ppxNodes = NULL;

        } else {

            if (m_xTree.m_pxFirstRoot == NULL) {

                ASURA_ASSERT(false, "Template-tree believes it has nodes but has no first root.");
                m_ppxNodes = NULL;

            } else {

                m_xTree.BeginIteration();

                m_ppxNodes = new Asura_TemplateTree_Node<T1, T2, T3> *[m_uNumNodes];

                FillItemArray(m_xTree.m_pxFirstRoot);


                if (m_uCurrentNode < m_uNumNodes) {

                    ASURA_ASSERT(false, "Template-tree iterator filled fewer nodes than the tree claimed it had.");
                    m_uNumNodes = m_uCurrentNode;
                }

                m_uCurrentNode = 0u;
            }
        }

        m_bIterating = true;
    }
}
// match: 0x00CEE760
template <typename T1, typename T2, typename T3>
void Asura_TemplateTree_Iterator<T1, T2, T3>::End()
{
    if (m_bIterating && m_ppxNodes != NULL) {

        delete[] m_ppxNodes;

        m_ppxNodes = NULL;
        m_uCurrentNode = 0u;
        m_uNumNodes = 0u;

        m_xTree.EndIteration();

        m_bIterating = false;
    }
}
// match: 0x00CEF450
template <typename T1, typename T2, typename T3>
void Asura_TemplateTree_Iterator<T1, T2, T3>::FillItemArray(Asura_TemplateTree_Node<T1, T2, T3> *pxNode)
{
    Asura_TemplateTree_Node<T1, T2, T3> *pxLower = pxNode->m_pxLower;
    Asura_TemplateTree_Node<T1, T2, T3> *pxHigher = pxNode->m_pxHigher;

    if (pxLower != NULL) {
        FillItemArray(pxLower);
    }

    ASURA_ASSERT(m_uCurrentNode < m_uNumNodes, "Trying to fill more items into binary-tree iterator array than there's space for. Skipping.");
    if (m_uCurrentNode < m_uNumNodes) {
        m_ppxNodes[m_uCurrentNode] = pxNode;
        m_uCurrentNode = m_uCurrentNode + 1;
    }
    if (pxHigher != NULL) {
        FillItemArray(pxHigher);
    }
}



































// match: 0x00F39520
template <typename T1, typename T2, typename T3>
Asura_TemplateTree_ConstIterator<T1, T2, T3>::Asura_TemplateTree_ConstIterator(const Asura_TemplateTree<T1, T2, T3> &xTree)
    : m_xTree(const_cast<Asura_TemplateTree<T1, T2, T3> &>(xTree)), m_ppxNodes(NULL), m_uNumNodes(0u), m_uCurrentNode(0u)
{
    Begin();
}
// match: 0x00F395B0
template <typename T1, typename T2, typename T3>
Asura_TemplateTree_ConstIterator<T1, T2, T3>::~Asura_TemplateTree_ConstIterator()
{
    End();
}








// match: 0x00F39600
template <typename T1, typename T2, typename T3>
bool Asura_TemplateTree_ConstIterator<T1, T2, T3>::Done() const
{
    return m_ppxNodes == NULL;
}
// match: 0x00F39650
template <typename T1, typename T2, typename T3>
void Asura_TemplateTree_ConstIterator<T1, T2, T3>::Next()
{
    m_uCurrentNode = m_uCurrentNode + 1;

    if (m_uCurrentNode == m_uNumNodes) {

        End();
    }
}
// match: 0x016B1A90
template <typename T1, typename T2, typename T3> const T2 *Asura_TemplateTree_ConstIterator<T1, T2, T3>::GetCurrent() const {
    if (m_ppxNodes == NULL) {

        return NULL;

    } else {

        return &m_ppxNodes[m_uCurrentNode]->m_xData;
    }
}
// match: 0x00F69D60
template <typename T1, typename T2, typename T3>
T1 Asura_TemplateTree_ConstIterator<T1, T2, T3>::GetCurrentKey() const
{
    if (m_ppxNodes == NULL) {
        return 0;
    } else {
        return m_ppxNodes[m_uCurrentNode]->m_xKey;
    }
}

// match: 0x00F39E00
template <typename T1, typename T2, typename T3>
void Asura_TemplateTree_ConstIterator<T1, T2, T3>::Begin()
{
    m_uCurrentNode = 0u;
    m_uNumNodes = m_xTree.GetNumberOfNodes();

    if (m_uNumNodes == 0u) {

        m_ppxNodes = NULL;
        return;
    }
    m_xTree.BeginIteration();

    m_ppxNodes = new const Asura_TemplateTree_Node<T1, T2, T3> *[m_uNumNodes];

    if (m_xTree.m_pxFirstRoot != NULL) {

        FillItemArray(m_xTree.m_pxFirstRoot);
    }

    m_uCurrentNode = 0u;
}
// match: 0x00F39F10
template <typename T1, typename T2, typename T3>
void Asura_TemplateTree_ConstIterator<T1, T2, T3>::End()
{
    if (m_ppxNodes != NULL) {

        delete[] m_ppxNodes;

        m_ppxNodes = NULL;
        m_uCurrentNode = 0u;
        m_uNumNodes = 0u;

        m_xTree.EndIteration();
    }
}
// match: 0x00F3A670
template <typename T1, typename T2, typename T3>
void Asura_TemplateTree_ConstIterator<T1, T2, T3>::FillItemArray(const Asura_TemplateTree_Node<T1, T2, T3> *pxNode)
{
    const Asura_TemplateTree_Node<T1, T2, T3> *pxLower = pxNode->m_pxLower;
    const Asura_TemplateTree_Node<T1, T2, T3> *pxHigher = pxNode->m_pxHigher;
    if (pxLower != NULL) {
        FillItemArray(pxLower);
    }

    m_ppxNodes[m_uCurrentNode] = pxNode;
    m_uCurrentNode = m_uCurrentNode + 1;
    if (pxHigher != NULL) {

        FillItemArray(pxHigher);
    }
}
