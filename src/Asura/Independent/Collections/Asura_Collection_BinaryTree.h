#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_Pair.h"
#include "Collections/Asura_Iterator_BinaryTreeData.h"
#include "Collections/Asura_CollectionHelper_Allocation.h"
#include "Collections/Asura_CollectionHelper_Iteration.h"
#include "Core/Asura_GeneralPurposeFunctors.h"
#include "Core/Asura_Maths.h"
#include <new>

class Asura_Chunk_Stream;

template <class KeyType, class DataType, class CmpType = Asura_GeneralPurposeFunctors::LessThan<KeyType> >
class Asura_CollectionNode_BinaryTree {
public:
    typedef Asura_Pair<KeyType, DataType> KeyDataPair;
    typedef Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType> Node;

    Asura_CollectionNode_BinaryTree(const KeyType xKey, Asura_Chunk_Stream &xStream);
    // match: 0x00BF2680
    Asura_CollectionNode_BinaryTree(const KeyType xKey, typename Asura_CollectionParamType<DataType>::Type xData)
        : m_xKeyDataPair(xKey, xData), m_pxLower(NULL), m_pxHigher(NULL), m_sBalanceFactor(0), m_usDepth(0)
    {
    }
    Asura_CollectionNode_BinaryTree(const KeyType xKey)
        : m_xKeyDataPair(xKey, DataType()), m_pxLower(NULL), m_pxHigher(NULL), m_sBalanceFactor(0), m_usDepth(0)
    {
    }

    short CalculateBalanceFactor() const;
    unsigned short CalculateDepth() const
    {
        unsigned short usLowerDepth = m_pxLower ? m_pxLower->m_usDepth : 0;
        unsigned short usHigherDepth = m_pxHigher ? m_pxHigher->m_usDepth : 0;
        return static_cast<unsigned short>(Asura_Maths::Max<unsigned short>(usLowerDepth, usHigherDepth) + 1);
    }

    // match: 0x00BEBAF0
    void UpdateBalanceFactorAndDepth()
    {
        const unsigned short usLeftDepth = (m_pxLower == NULL) ? 0 : (m_pxLower->m_usDepth + 1);
        const unsigned short usRightDepth = (m_pxHigher == NULL) ? 0 : (m_pxHigher->m_usDepth + 1);
        m_sBalanceFactor = static_cast<short>(usRightDepth) - static_cast<short>(usLeftDepth);
        m_usDepth = Asura_Maths::Max<unsigned short>(usLeftDepth, usRightDepth);
    }

    float CalculateCulmulativeDepthOfNodes(const unsigned short) const;

    bool Compare(const Node &xOther) const;

    static Node **Find(const KeyType xKey, const Node *pxRoot)
    {
        const Node *const *ppxCurrent = &pxRoot;
        while (*ppxCurrent != NULL) {
            const int iResult = (*ppxCurrent)->Compare(xKey, 0);
            if (iResult < 0) {
                ppxCurrent = &((*ppxCurrent)->m_pxLower);
            } else if (iResult > 0) {
                ppxCurrent = &((*ppxCurrent)->m_pxHigher);
            } else {
                return const_cast<Node **>(ppxCurrent);
            }
        }
        return NULL;
    }

    // match: 0x00BF2520
    static Node *Insert(const bool bAutoBalance, Node &xItem, Node *&pxRoot)
    {
        if (pxRoot == NULL) {
            pxRoot = &xItem;
            return NULL;
        } else {
            const unsigned short usOldDepth = pxRoot->m_usDepth;
            const int iResult = pxRoot->Compare(xItem.GetKey(), 0);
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

    // match: 0x00CBE3B0
    static Node *Unlink(const bool bAutoBalance, const KeyType xKey, Node *&pxRoot, const int iComparison)
    {
        if (pxRoot == NULL) {
            return NULL;
        } else {
            const unsigned short usOldDepth = pxRoot->m_usDepth;
            const int iResult = pxRoot->Compare(xKey, iComparison);
            Node *pxFoundData = NULL;
            if (iResult < 0) {
                pxFoundData = Unlink(bAutoBalance, xKey, pxRoot->m_pxLower, iComparison);
                if (pxFoundData == NULL) {
                    return NULL;
                }
            } else if (iResult > 0) {
                pxFoundData = Unlink(bAutoBalance, xKey, pxRoot->m_pxHigher, iComparison);
                if (pxFoundData == NULL) {
                    return NULL;
                }
            } else {
                pxFoundData = pxRoot;
                if (pxRoot->m_pxLower == NULL && pxRoot->m_pxHigher == NULL) {
                    pxRoot = NULL;
                    return pxFoundData;
                } else if (pxRoot->m_pxLower == NULL || pxRoot->m_pxHigher == NULL) {
                    Node *pxToUnlink = pxRoot;
                    Node *pxHigher = pxRoot->m_pxHigher;
                    pxRoot = (pxHigher == NULL) ? pxRoot->m_pxLower : pxHigher;
                    pxToUnlink->m_pxLower = NULL;
                    pxToUnlink->m_pxHigher = NULL;
                    return pxFoundData;
                } else {
                    Node *pxToUnlink = Unlink(bAutoBalance, xKey, pxRoot->m_pxHigher, -1);
                    pxRoot = pxToUnlink;
                    pxToUnlink->m_pxLower = pxFoundData->m_pxLower;
                    pxToUnlink->m_pxHigher = pxFoundData->m_pxHigher;
                    pxFoundData->m_pxLower = NULL;
                    pxFoundData->m_pxHigher = NULL;
                }
            }
            if (bAutoBalance) {
                pxRoot->UpdateBalanceFactorAndDepth();
                if (pxRoot->m_usDepth != usOldDepth) {
                    ReBalance(pxRoot);
                }
            }
            return pxFoundData;
        }
    }
    // match: 0x00BE4B20
    KeyType GetKey() const { return m_xKeyDataPair.GetValue1(); }
    void GetData(const KeyDataPair *&pxData) const { pxData = &m_xKeyDataPair; }
    void GetData(KeyDataPair *&pxData) { pxData = &m_xKeyDataPair; }
    void GetData(const DataType *&pxData) const { pxData = m_xKeyDataPair.GetPointer2(); }
    // match: 0x00C40340
    void GetData(DataType *&pxData) { pxData = m_xKeyDataPair.GetPointer2(); }
    const DataType &GetData() const { return m_xKeyDataPair.GetValue2(); }
    DataType &GetData() { return m_xKeyDataPair.GetValue2(); }
    const DataType *GetDataPointer() const { return m_xKeyDataPair.GetPointer2(); }
    DataType *GetDataPointer() { return m_xKeyDataPair.GetPointer2(); }
    const Node *GetLowerNode() const { return m_pxLower; }
    // match: 0x00BE6480
    Node *GetLowerNode() { return m_pxLower; }
    const Node *GetHigherNode() const { return m_pxHigher; }
    // match: 0x00BE64C0
    Node *GetHigherNode() { return m_pxHigher; }
private:
    Asura_CollectionNode_BinaryTree(const Asura_CollectionNode_BinaryTree &);
    Asura_CollectionNode_BinaryTree();
    Asura_CollectionNode_BinaryTree &operator=(const Asura_CollectionNode_BinaryTree &);
    int Compare(const KeyType xKey, const int iComparison) const
    {
        if (iComparison == 0) {
            CmpType xCompare;
            if (xCompare(xKey, m_xKeyDataPair.GetValue1())) {
                return -1;
            }
            if (xCompare(m_xKeyDataPair.GetValue1(), xKey)) {
                return 1;
            }
            return 0;
        }
        if (iComparison < 0) {
            return m_pxLower != NULL ? -1 : 0;
        }
        return m_pxHigher != NULL ? 1 : 0;
    }
    // match: 0x00CBFF80
    static void RotateOnceLeft(Node *&pxRoot)
    {
        Node *pxOldRoot = pxRoot;
        if (pxOldRoot->m_pxHigher == NULL) {














































































































































































            ASURA_ASSERT(false, "Unexpected NULL pointer in Asura_CollectionNode_BinaryTree");
            return;
        }
        pxRoot = pxOldRoot->m_pxHigher;
        pxOldRoot->m_pxHigher = pxRoot->m_pxLower;
        pxRoot->m_pxLower = pxOldRoot;
        pxOldRoot->UpdateBalanceFactorAndDepth();
        pxRoot->UpdateBalanceFactorAndDepth();
    }

    // match: 0x00CC0080
    static void RotateOnceRight(Node *&pxRoot)
    {
        Node *pxOldRoot = pxRoot;
        if (pxOldRoot->m_pxLower == NULL) {









            ASURA_ASSERT(false, "Unexpected NULL pointer in Asura_CollectionNode_BinaryTree");
            return;
        }
        pxRoot = pxOldRoot->m_pxLower;
        pxOldRoot->m_pxLower = pxRoot->m_pxHigher;
        pxRoot->m_pxHigher = pxOldRoot;
        pxOldRoot->UpdateBalanceFactorAndDepth();
        pxRoot->UpdateBalanceFactorAndDepth();
    }
    // match: 0x00CC0180
    // stop: byte-identical; relocation CRC differs on local static ucIgnore scope numbering
    static void RotateTwiceLeft(Node *&pxRoot)
    {
        Node *pxOldRoot = pxRoot;
        Node *pxOldOtherDirectionSubTree = pxRoot->m_pxHigher;
        if (pxOldRoot->m_pxHigher->m_pxLower == NULL) {













            ASURA_ASSERT(false, "Unexpected NULL pointer in Asura_CollectionNode_BinaryTree");
            return;
        }
        if (pxOldOtherDirectionSubTree == NULL) {
            ASURA_ASSERT(false, "Unexpected NULL pointer in Asura_CollectionNode_BinaryTree");
            return;
        }
        pxRoot = pxOldRoot->m_pxHigher->m_pxLower;
        pxOldRoot->m_pxHigher = pxRoot->m_pxLower;
        pxRoot->m_pxLower = pxOldRoot;
        pxOldOtherDirectionSubTree->m_pxLower = pxRoot->m_pxHigher;
        pxRoot->m_pxHigher = pxOldOtherDirectionSubTree;
        pxRoot->m_pxLower->UpdateBalanceFactorAndDepth();
        pxRoot->m_pxHigher->UpdateBalanceFactorAndDepth();
        pxRoot->UpdateBalanceFactorAndDepth();
    }
    // match: 0x00CC0330
    // stop: byte-identical; relocation CRC differs on local static ucIgnore scope numbering
    static void RotateTwiceRight(Node *&pxRoot)
    {
        Node *pxOldRoot = pxRoot;
        Node *pxOldOtherDirectionSubTree = pxRoot->m_pxLower;
        if (pxOldRoot->m_pxLower->m_pxHigher == NULL) {











            ASURA_ASSERT(false, "Unexpected NULL pointer in Asura_CollectionNode_BinaryTree");
            return;
        }
        if (pxOldOtherDirectionSubTree == NULL) {
            ASURA_ASSERT(false, "Unexpected NULL pointer in Asura_CollectionNode_BinaryTree");
            return;
        }
        pxRoot = pxOldRoot->m_pxLower->m_pxHigher;
        pxOldRoot->m_pxLower = pxRoot->m_pxHigher;
        pxRoot->m_pxHigher = pxOldRoot;
        pxOldOtherDirectionSubTree->m_pxHigher = pxRoot->m_pxLower;
        pxRoot->m_pxLower = pxOldOtherDirectionSubTree;
        pxRoot->m_pxLower->UpdateBalanceFactorAndDepth();
        pxRoot->m_pxHigher->UpdateBalanceFactorAndDepth();
        pxRoot->UpdateBalanceFactorAndDepth();
    }

    // match: 0x00CBF480
    static void ReBalance(Node *&pxRoot)
    {
        if (pxRoot->m_sBalanceFactor < -1) {
            if (pxRoot->m_pxLower->m_sBalanceFactor > 1) {
                RotateTwiceRight(pxRoot);
            } else {
                RotateOnceRight(pxRoot);
            }
        } else if (pxRoot->m_sBalanceFactor > 1) {
            if (pxRoot->m_pxHigher->m_sBalanceFactor < -1) {
                RotateTwiceLeft(pxRoot);
            } else {
                RotateOnceLeft(pxRoot);
            }
        }
    }

    Asura_Pair<KeyType, DataType> m_xKeyDataPair;
    Asura_CollectionNode_BinaryTree *m_pxLower;
    Asura_CollectionNode_BinaryTree *m_pxHigher;
    short m_sBalanceFactor;
    unsigned short m_usDepth;
};

template <class KeyT, class DataT, class CmpT = Asura_GeneralPurposeFunctors::LessThan<KeyT> >
class Asura_Collection_BinaryTree : public Asura_Collection {
    friend class Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<KeyT, DataT, CmpT>, DataT>;
    friend class Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<KeyT, DataT, CmpT>, Asura_Pair<KeyT, DataT> >;
    friend class Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<KeyT, DataT, CmpT>, DataT>;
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

    Asura_Collection_BinaryTree(const Asura_Collection_BinaryTree &xOther);
    // match: 0x00CC0EF0
    Asura_Collection_BinaryTree(Asura_CollectionHelper_Allocation *pxAllocator = NULL)
        : Asura_Collection(pxAllocator), m_pxFirstRoot(NULL), m_iNumberOfNodes(0), m_bAutoBalancing(true)
    {
    }
    // match: 0x00BEA360
    ~Asura_Collection_BinaryTree() { Clear(); }
    Asura_Collection_BinaryTree &operator=(const Asura_Collection_BinaryTree &xOther);

    bool Insert(const KeyType xKey, typename Asura_CollectionParamType<DataType>::Type xData) { return InsertReturningNode(xKey, xData) != NULL; }
    bool Insert(const SerialisationDataType &xPair) { return Insert(xPair.GetValue1(), xPair.GetValue2()); }

    // match: 0x00BF2100
    Iterator InsertReturningIterator(const KeyType xKey, typename Asura_CollectionParamType<DataType>::Type xData)
    {
        Node *pxNewNode = InsertReturningNode(xKey, xData);
        return Asura_CollectionIterator_Factory<Iterator>::Create(*this, pxNewNode);
    }
    Iterator InsertReturningIterator(const SerialisationDataType &xPair)
    {
        return InsertReturningIterator(xPair.GetValue1(), xPair.GetValue2());
    }

    // match: 0x00CBB100
    void Clear()
    {
        const bool bAutoBalancing = m_bAutoBalancing;
        SetAutoBalancing(false);
        for (Iterator xIterator = BeginIteration(); xIterator.IsIterating(); Erase(xIterator)) {
        }
        m_pxFirstRoot = NULL;
        m_iNumberOfNodes = 0;
        SetAutoBalancing(bAutoBalancing);
    }

    // match: 0x00CBB210
    bool Erase(const KeyType xKey)
    {
        Node *pxNode = UnlinkNode(xKey);
        if (pxNode == NULL) {
            return false;
        } else {
            DeallocateNode(pxNode);
            return true;
        }
    }

    // match: 0x00CBC880
    bool Erase(Iterator &xIterator)
    {
        if (xIterator.IsValid()) {
            const KeyType xKey = xIterator.GetKey();
            xIterator.Next();
            return Erase(xKey);
        } else {
            return false;
        }
    }

    ConstIterator FindIterator(const KeyType xKey) const
    {
        Node **ppxNode = FindNode(xKey);
        return Asura_CollectionIterator_Factory<ConstIterator>::Create(*this, ppxNode != NULL ? *ppxNode : NULL);
    }
    Iterator FindIterator(const KeyType xKey)
    {
        Node **ppxNode = FindNode(xKey);
        return Asura_CollectionIterator_Factory<Iterator>::Create(*this, ppxNode != NULL ? *ppxNode : NULL);
    }

    bool Contains(const KeyType xKey) const { return FindNode(xKey) != NULL; }
    unsigned int GetSize() const { return static_cast<unsigned int>(m_iNumberOfNodes); }
    // match: 0x00CBEAC0
    bool IsEmpty() const { return m_iNumberOfNodes == 0; }
    // match: 0x00F1FB80
    ConstIterator BeginIteration() const { return Asura_CollectionIterator_Factory<ConstIterator>::Create(*this); }
    // match: 0x00CBC910
    Iterator BeginIteration() { return Asura_CollectionIterator_Factory<Iterator>::Create(*this); }
    ConstIterator GetBegin() const { return BeginIteration(); }
    Iterator GetBegin() { return BeginIteration(); }
    ConstIterator GetEnd() const { return Asura_CollectionIterator_Factory<ConstIterator>::CreateEnd(*this); }
    Iterator GetEnd() { return Asura_CollectionIterator_Factory<Iterator>::CreateEnd(*this); }
    SaveIterator BeginSaveIteration() const { return Asura_CollectionIterator_Factory<SaveIterator>::Create(*this); }

    // match: 0x00CBC970
    void SetAutoBalancing(const bool bSet)
    {
        if (bSet && !m_bAutoBalancing && m_iNumberOfNodes > 0) {







































































































































































































































































































































































































































































































            ASURA_ASSERT(false, "Cannot set a template-tree to autobalance if it already contains unbalanced data.");
            return;
        }
        m_bAutoBalancing = bSet;
    }
    bool IsAutoBalancing() const { return m_bAutoBalancing; }
private:
    // match: 0x00BF23A0
    // stop: temp layout ($T wrap)
    Node *AllocateNode(const KeyType xKey, typename Asura_CollectionParamType<DataType>::Type xData)
    {
        Node *pxNewNode;
        if (m_pxAllocator == NULL) {






            pxNewNode = new Node(xKey, xData);
        } else {
            m_pxAllocator->Allocate<Node>(pxNewNode);
            if (pxNewNode != NULL) {
#include "Core/Asura_MemoryManagement_DebugOff.h"
                new (pxNewNode) Node(xKey, xData);
#include "Core/Asura_MemoryManagement_DebugOn.h"
            }
        }
        return pxNewNode;
    }

    // match: 0x00CBCA50
    void DeallocateNode(Node *pxNode)
    {
        if (pxNode != NULL) {
            if (m_pxAllocator == NULL) {
                delete pxNode;
                return;
            }
            pxNode->~Node();
            m_pxAllocator->Deallocate<Node>(pxNode);
        }
    }
    // match: 0x00BE3B90
    Node **FindNode(const KeyType xKey) const { return Node::Find(xKey, m_pxFirstRoot); }

    // match: 0x00BF21E0
    Node *InsertReturningNode(const KeyType xKey, typename Asura_CollectionParamType<DataType>::Type xData)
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

    // match: 0x00CBCBF0
    Node *UnlinkNode(const KeyType xKey)
    {
        Node *pxNode = Node::Unlink(m_bAutoBalancing, xKey, m_pxFirstRoot, 0);
        if (pxNode == NULL) {
            return NULL;
        } else {
            --m_iNumberOfNodes;
            return pxNode;
        }
    }

    Node *m_pxFirstRoot;
    int m_iNumberOfNodes;
    bool m_bAutoBalancing;
};
