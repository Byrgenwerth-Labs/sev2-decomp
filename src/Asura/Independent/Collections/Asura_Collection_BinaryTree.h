#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_Pair.h"
#include "Collections/Asura_Iterator_BinaryTreeData.h"
#include "Core/Asura_GeneralPurposeFunctors.h"
#include <new>
#ifdef new
#define ASURA_BINARYTREE_RESTORE_DEBUG_NEW
#include "Core/Asura_MemoryManagement_DebugOff.h"
#endif
class Asura_Chunk_Stream;

template <class KeyType, class DataType, class CmpType = Asura_GeneralPurposeFunctors::LessThan<KeyType> >
class Asura_CollectionNode_BinaryTree {
public:
    typedef Asura_Pair<KeyType, DataType> KeyDataPair;
    typedef Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType> Node;

    // match: 0x00BF2680
    Asura_CollectionNode_BinaryTree(const KeyType xKey, DataType xData)
        : m_xKeyDataPair(xKey, xData), m_pxLower(NULL), m_pxHigher(NULL), m_sBalanceFactor(0), m_usDepth(0)
    {
    }

    KeyType GetKey() const { return m_xKeyDataPair.GetValue1(); }
    // match: 0x00BEBAF0
    void UpdateBalanceFactorAndDepth()
    {
        const unsigned short usLeftDepth = (m_pxLower == NULL) ? 0 : m_pxLower->m_usDepth + 1;
        const unsigned short usRightDepth = (m_pxHigher == NULL) ? 0 : m_pxHigher->m_usDepth + 1;
        m_sBalanceFactor = static_cast<short>(static_cast<short>(usRightDepth) - static_cast<short>(usLeftDepth));
        m_usDepth = Asura_Maths::Max<unsigned short>(usLeftDepth, usRightDepth);
    }
    static Node *Insert(const bool bAutoBalance, Node &xItem, Node *&pxRoot);
    static Node **Find(const KeyType xKey, const Node *pxRoot);
    void GetData(DataType *&pxData);
    bool Compare(const Node &xOther) const;
    Node *GetLowerNode() { return m_pxLower; }
    Node *GetHigherNode() { return m_pxHigher; }

    unsigned short CalculateDepth() const
    {
        unsigned short usLowerDepth = m_pxLower ? m_pxLower->m_usDepth : 0;
        unsigned short usHigherDepth = m_pxHigher ? m_pxHigher->m_usDepth : 0;
        return static_cast<unsigned short>(Asura_Maths::Max<unsigned short>(usLowerDepth, usHigherDepth) + 1);
    }

private:
    int Compare(const KeyType xKey, const int iComparison = 0) const;
    static void ReBalance(Node *&pxRoot);
    Asura_CollectionNode_BinaryTree(const Asura_CollectionNode_BinaryTree &);
    Asura_CollectionNode_BinaryTree();
    Asura_CollectionNode_BinaryTree &operator=(const Asura_CollectionNode_BinaryTree &);

    Asura_Pair<KeyType, DataType> m_xKeyDataPair;
    Asura_CollectionNode_BinaryTree *m_pxLower;
    Asura_CollectionNode_BinaryTree *m_pxHigher;
    short m_sBalanceFactor;
    unsigned short m_usDepth;
};

template <class KeyT, class DataT, class CmpT = Asura_GeneralPurposeFunctors::LessThan<KeyT> >
class Asura_Collection_BinaryTree : public Asura_Collection {
    friend class Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<KeyT, DataT, CmpT>, DataT>;
public:
    typedef Asura_Collection PARENT;
    typedef Asura_Collection_BinaryTree<KeyT, DataT, CmpT> THIS_CLASS;
    typedef Asura_CollectionNode_BinaryTree<KeyT, DataT, CmpT> Node;
    typedef KeyT KeyType;
    typedef DataT DataType;
    typedef CmpT CmpType;
    typedef Asura_Pair<KeyT, DataT> SerialisationDataType;
    typedef Asura_Iterator_BinaryTree<THIS_CLASS, DataT> Iterator;
    typedef Asura_ConstIterator_BinaryTree<THIS_CLASS, DataT> ConstIterator;
    typedef Asura_ConstIterator_BinaryTree<THIS_CLASS, SerialisationDataType> SaveIterator;

    Asura_Collection_BinaryTree(Asura_CollectionHelper_Allocation *pxAllocator = 0)
        : Asura_Collection(pxAllocator), m_pxFirstRoot(0), m_iNumberOfNodes(0), m_bAutoBalancing(true)
    {
    }
    // match: 0x00BEA360
    ~Asura_Collection_BinaryTree() { Clear(); }

    void Clear();
    Iterator FindIterator(const KeyType xKey);
    ConstIterator FindIterator(const KeyType) const;
    Iterator InsertReturningIterator(const KeyType xKey, DataType xData);
    Node *GetRootNode() const { return m_pxFirstRoot; }

private:
    Node **FindNode(const KeyType xKey) const;
    Node *InsertReturningNode(const KeyType xKey, DataType xData);
    Node *AllocateNode(const KeyType xKey, DataType xData);
    void DeallocateNode(Node *pxNode);

    Node *m_pxFirstRoot;
    int m_iNumberOfNodes;
    bool m_bAutoBalancing;
};

// match: 0x00BF2520
template <class KeyType, class DataType, class CmpType>
inline typename Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType>::Node *
Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType>::Insert(const bool bAutoBalance, Node &xItem, Node *&pxRoot)
{
    if (pxRoot == NULL) {
        pxRoot = &xItem;
        return NULL;
    } else {
        const unsigned short usOldDepth = pxRoot->m_usDepth;
        const int iResult = pxRoot->Compare(xItem.GetKey());
        Node *pxFound = NULL;

        if (iResult < 0) {
            pxFound = Insert(bAutoBalance, xItem, pxRoot->m_pxLower);
            if (pxFound != NULL) {
                return pxFound;
            }
        } else if (iResult > 0) {
            pxFound = Insert(bAutoBalance, xItem, pxRoot->m_pxHigher);
            if (pxFound != NULL) {
                return pxFound;
            }
        } else {
            return pxRoot;
        }

        if (bAutoBalance) {
            pxRoot->UpdateBalanceFactorAndDepth();
            if (pxRoot->m_usDepth != usOldDepth) {
                ReBalance(pxRoot);
            }
        }

        return NULL;
    }
}

// match: 0x00BF2100
template <class KeyT, class DataT, class CmpT>
inline typename Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Iterator
Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::InsertReturningIterator(const KeyType xKey, DataType xData)
{
    Node *pxNewNode = InsertReturningNode(xKey, xData);
    return Asura_CollectionIterator_Factory<Iterator>::Create(*this, pxNewNode);
}

// match: 0x00BF21E0
template <class KeyT, class DataT, class CmpT>
inline typename Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Node *
Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::InsertReturningNode(const KeyType xKey, DataType xData)
{
    Node *pxNewNode = AllocateNode(xKey, xData);
    if (pxNewNode == NULL) {
        return NULL;
    } else {
        Node *pxExistingNode = Node::Insert(m_bAutoBalancing, *pxNewNode, m_pxFirstRoot);
        if (pxExistingNode == NULL) {
            ++m_iNumberOfNodes;
            return pxNewNode;
        } else {
            DeallocateNode(pxNewNode);
            return NULL;
        }
    }
}
























































































































































































































































































































































































































































































































































































































































































































































































































































































template <class KeyType, class DataType, class CmpType>
inline void Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType>::GetData(DataType *&pxData)
{
    pxData = m_xKeyDataPair.GetPointer2();
}

template <class KeyType, class DataType, class CmpType>
inline bool Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType>::Compare(const Node &xOther) const
{
    const KeyType xKey = xOther.GetKey();
    const int iResult = Compare(xKey, 0);
    return iResult < 0;
}

template <class KeyType, class DataType, class CmpType>
inline int Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType>::Compare(const KeyType xKey, const int iComparison) const
{
    if (iComparison < 0) {
        return m_pxLower ? -1 : 0;
    } else if (iComparison > 0) {
        return m_pxHigher ? 1 : 0;
    } else {
        CmpType xCompare;
        if (xCompare(xKey, GetKey())) {
            return -1;
        } else if (xCompare(GetKey(), xKey)) {
            return 1;
        } else {
            return 0;
        }
    }
}

template <class KeyType, class DataType, class CmpType>
inline typename Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType>::Node **
Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType>::Find(const KeyType xKey, const Node *pxRoot)
{
    Node **ppxNode = (Node **)&pxRoot;
    while (ppxNode != NULL) {
        Node *pxNode = *ppxNode;
        if (pxNode == NULL) {
            return NULL;
        } else {
            CmpType xCompare;
            if (xCompare(xKey, pxNode->GetKey())) {
                ppxNode = &pxNode->m_pxLower;
            } else {
                if (xCompare(pxNode->GetKey(), xKey)) {
                    ppxNode = &pxNode->m_pxHigher;
                } else {
                    return ppxNode;
                }
            }
        }
    }
    return NULL;
}

template <class KeyT, class DataT, class CmpT>
inline typename Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Node **
Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::FindNode(const KeyType xKey) const
{
    return Node::Find(xKey, m_pxFirstRoot);
}

template <class KeyT, class DataT, class CmpT>
inline typename Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Iterator
Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::FindIterator(const KeyType xKey)
{
    Node **ppxNode = FindNode(xKey);
    Node *pxNode = (ppxNode == NULL) ? NULL : *ppxNode;
    return Asura_CollectionIterator_Factory<Iterator>::Create(*this, pxNode);
}




// match: 0x00BF23A0
template <class KeyT, class DataT, class CmpT>
inline typename Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Node *
Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::AllocateNode(const KeyType xKey, DataType xData)
{
    Node *pxNewNode;
    if (m_pxAllocator == NULL) {
        pxNewNode = new (__FILE__, __LINE__, 0) Node(xKey, xData);
    } else {
        m_pxAllocator->Allocate(pxNewNode);
        if (pxNewNode != NULL) {
            new (pxNewNode) Node(xKey, xData);
        }
    }
    return pxNewNode;
}

#ifdef ASURA_BINARYTREE_RESTORE_DEBUG_NEW
#undef ASURA_BINARYTREE_RESTORE_DEBUG_NEW
#include "Core/Asura_MemoryManagement_DebugOn.h"
#endif
