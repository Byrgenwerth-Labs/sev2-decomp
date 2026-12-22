#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_CollectionHelper_Allocation.h"
#include "Collections/Asura_CollectionHelper_Iteration.h"
#include "Collections/Asura_Iterator_BinaryTreeData.h"
#include "Collections/Asura_Pair.h"
#include "Core/Asura_GeneralPurposeFunctors.h"
#include "Core/Asura_Maths.h"
#include <new>

class Asura_Chunk_Stream;


template <class KeyType, class DataType, class CmpType = Asura_GeneralPurposeFunctors::LessThan<KeyType> >
class Asura_CollectionNode_BinaryTree;








































template <class KeyT, class DataT, class CmpT = Asura_GeneralPurposeFunctors::LessThan<KeyT> >
class Asura_Collection_BinaryTree : public Asura_Collection {
    template <class TCollection, class TData> friend class Asura_ConstIterator_BinaryTree; // guess: it reads m_pxFirstRoot


public:

    typedef Asura_Collection PARENT;
    typedef Asura_Collection_BinaryTree<KeyT, DataT, CmpT> THIS_CLASS;
    typedef Asura_CollectionNode_BinaryTree<KeyT, DataT, CmpT> Node;
    typedef KeyT KeyType;
    typedef DataT DataType;
    typedef CmpT CmpType;
    typedef Asura_Pair<KeyT, DataT> SerialisationDataType;
    typedef Asura_CollectionTag_SortedKeyData CategoryType;
    typedef Asura_Iterator_BinaryTree<THIS_CLASS, DataT> Iterator;
    typedef Asura_ConstIterator_BinaryTree<THIS_CLASS, DataT> ConstIterator;
    typedef Asura_ConstIterator_BinaryTree<THIS_CLASS, SerialisationDataType> SaveIterator;













    Asura_Collection_BinaryTree(Asura_CollectionHelper_Allocation *pxAllocator = NULL);
    Asura_Collection_BinaryTree(const Asura_Collection_BinaryTree &xOther);


    // match: 0x00BEA360
    ~Asura_Collection_BinaryTree() { Clear(); }

    Asura_Collection_BinaryTree &operator=(const Asura_Collection_BinaryTree &xOther);








    bool Insert(const SerialisationDataType &xData);
    bool Insert(typename Asura_Collection_Param<KeyType>::Type xKey, typename Asura_Collection_Param<DataType>::Type xData);
    Iterator InsertReturningIterator(const SerialisationDataType &xData);
    Iterator InsertReturningIterator(typename Asura_Collection_Param<KeyType>::Type xKey, typename Asura_Collection_Param<DataType>::Type xData);

    void Clear();
    bool Erase(Iterator &xIterator);
    bool Erase(typename Asura_Collection_Param<KeyType>::Type xKey);








    Iterator FindIterator(typename Asura_Collection_Param<KeyType>::Type xKey);
    ConstIterator FindIterator(typename Asura_Collection_Param<KeyType>::Type xKey) const;
    bool Contains(typename Asura_Collection_Param<KeyType>::Type xKey) const;










    // match: 0x012916A0
    unsigned int GetSize() const { return m_iNumberOfNodes; }
    // match: 0x00CBEAC0
    bool IsEmpty() const { return m_iNumberOfNodes == 0; }

    Iterator BeginIteration();
    ConstIterator BeginIteration() const;
    Iterator GetBegin();
    ConstIterator GetBegin() const;
    Iterator GetEnd();
    ConstIterator GetEnd() const;
    SaveIterator BeginSaveIteration() const;

    void SetAutoBalancing(const bool bSet);
    bool IsAutoBalancing() const;




private:

    Node *m_pxFirstRoot;
    int m_iNumberOfNodes;
    bool m_bAutoBalancing;

    Node *AllocateNode(typename Asura_Collection_Param<KeyType>::Type xKey, typename Asura_Collection_Param<DataType>::Type xData);
    void DeallocateNode(Node *pxNode);
    Node **FindNode(typename Asura_Collection_Param<KeyType>::Type xKey) const;
    Node *InsertReturningNode(typename Asura_Collection_Param<KeyType>::Type xKey, typename Asura_Collection_Param<DataType>::Type xData);
    Node *UnlinkNode(typename Asura_Collection_Param<KeyType>::Type xKey);

};


















template <class KeyType, class DataType, class CmpType>
class Asura_CollectionNode_BinaryTree {


public:

    typedef Asura_Pair<KeyType, DataType> KeyDataPair;

    Asura_CollectionNode_BinaryTree(typename Asura_Collection_Param<KeyType>::Type xKey);
    Asura_CollectionNode_BinaryTree(typename Asura_Collection_Param<KeyType>::Type xKey, typename Asura_Collection_Param<DataType>::Type xData);
    Asura_CollectionNode_BinaryTree(typename Asura_Collection_Param<KeyType>::Type xKey, Asura_Chunk_Stream &xStream);



    short CalculateBalanceFactor() const;
    unsigned short CalculateDepth() const;
    void UpdateBalanceFactorAndDepth();
    float CalculateCulmulativeDepthOfNodes(const unsigned short) const;



    bool Compare(const Asura_CollectionNode_BinaryTree &xOther) const;




    static Asura_CollectionNode_BinaryTree **Find(typename Asura_Collection_Param<KeyType>::Type xKey, const Asura_CollectionNode_BinaryTree *pxRoot);
    static Asura_CollectionNode_BinaryTree *Insert(const bool bAutoBalance, Asura_CollectionNode_BinaryTree &xItem, Asura_CollectionNode_BinaryTree *&pxRoot);
    static Asura_CollectionNode_BinaryTree *Unlink(const bool bAutoBalance, typename Asura_Collection_Param<KeyType>::Type xKey, Asura_CollectionNode_BinaryTree *&pxRoot, const int iComparison);












    // match: 0x00BE4B20
    KeyType GetKey() const { return m_xKeyDataPair.GetValue1(); }

    DataType &GetData();
    const DataType &GetData() const;

    void GetData(KeyDataPair *&pxPair);
    // match: 0x00C40340
    void GetData(DataType *&pxData) { pxData = m_xKeyDataPair.GetPointer2(); }
    // match: 0x00BE3A40
    void GetData(const DataType *&pxData) const { pxData = m_xKeyDataPair.GetPointer2(); }
    // match: 0x012B7300
    void GetData(const KeyDataPair *&pxPair) const { pxPair = &m_xKeyDataPair; }
    // match: 0x00BE6480
    Asura_CollectionNode_BinaryTree *GetLowerNode() { return m_pxLower; }
    // match: 0x00BE64C0
    Asura_CollectionNode_BinaryTree *GetHigherNode() { return m_pxHigher; }
    const Asura_CollectionNode_BinaryTree *GetLowerNode() const;
    const Asura_CollectionNode_BinaryTree *GetHigherNode() const;
    DataType *GetDataPointer();
    const DataType *GetDataPointer() const;

    typedef Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType> Node;





private:

    Asura_Pair<KeyType, DataType> m_xKeyDataPair;
    Asura_CollectionNode_BinaryTree *m_pxLower;
    Asura_CollectionNode_BinaryTree *m_pxHigher;
    short m_sBalanceFactor;
    unsigned short m_usDepth;

    Asura_CollectionNode_BinaryTree();
    Asura_CollectionNode_BinaryTree(const Asura_CollectionNode_BinaryTree &);
    Asura_CollectionNode_BinaryTree &operator=(const Asura_CollectionNode_BinaryTree &);

    static void RotateOnceLeft(Asura_CollectionNode_BinaryTree *&pxRoot);
    static void RotateOnceRight(Asura_CollectionNode_BinaryTree *&pxRoot);
    static void RotateTwiceLeft(Asura_CollectionNode_BinaryTree *&pxRoot);
    static void RotateTwiceRight(Asura_CollectionNode_BinaryTree *&pxRoot);
    static void ReBalance(Asura_CollectionNode_BinaryTree *&pxRoot);

    int Compare(typename Asura_Collection_Param<KeyType>::Type xKey, const int iComparison) const;

};















// match: 0x00BF2680
template <class KeyType, class DataType, class CmpType>
Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType>::Asura_CollectionNode_BinaryTree(typename Asura_Collection_Param<KeyType>::Type xKey, typename Asura_Collection_Param<DataType>::Type xData)
    : m_xKeyDataPair(xKey, xData)
    , m_pxLower(NULL)
    , m_pxHigher(NULL)
    , m_sBalanceFactor(0)
    , m_usDepth(0)

{
}
























// match: 0x00BEBAF0
template <class KeyType, class DataType, class CmpType>
void Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType>::UpdateBalanceFactorAndDepth()
{
    const unsigned short usLeftDepth = (m_pxLower == NULL) ? 0 : (m_pxLower->m_usDepth + 1);
    const unsigned short usRightDepth = (m_pxHigher == NULL) ? 0 : (m_pxHigher->m_usDepth + 1);

    m_sBalanceFactor = static_cast<short>(usRightDepth) - static_cast<short>(usLeftDepth);
    m_usDepth = Asura_Maths::Max<unsigned short>(usLeftDepth, usRightDepth);
}


























// match: 0x00CBFF80
template <class KeyType, class DataType, class CmpType>
void Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType>::RotateOnceLeft(Asura_CollectionNode_BinaryTree *&pxRoot)
{
    Asura_CollectionNode_BinaryTree *pxOldRoot = pxRoot;

    if (pxOldRoot->m_pxHigher == NULL) {

        ASURA_ASSERT(false, "Unexpected NULL pointer in Asura_CollectionNode_BinaryTree");

    } else {


        pxRoot = pxOldRoot->m_pxHigher;


        pxOldRoot->m_pxHigher = pxRoot->m_pxLower;
        pxRoot->m_pxLower = pxOldRoot;


        pxOldRoot->UpdateBalanceFactorAndDepth();
        pxRoot->UpdateBalanceFactorAndDepth();
    }
}
// match: 0x00CC0080
template <class KeyType, class DataType, class CmpType>
void Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType>::RotateOnceRight(Asura_CollectionNode_BinaryTree *&pxRoot)
{
    Asura_CollectionNode_BinaryTree *pxOldRoot = pxRoot;

    if (pxOldRoot->m_pxLower == NULL) {

        ASURA_ASSERT(false, "Unexpected NULL pointer in Asura_CollectionNode_BinaryTree");

    } else {


        pxRoot = pxOldRoot->m_pxLower;


        pxOldRoot->m_pxLower = pxRoot->m_pxHigher;
        pxRoot->m_pxHigher = pxOldRoot;


        pxOldRoot->UpdateBalanceFactorAndDepth();
        pxRoot->UpdateBalanceFactorAndDepth();
    }
}




// match: 0x00CC0180
template <class KeyType, class DataType, class CmpType>
void Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType>::RotateTwiceLeft(Asura_CollectionNode_BinaryTree *&pxRoot)
{
    Asura_CollectionNode_BinaryTree *pxOldRoot = pxRoot;
    Asura_CollectionNode_BinaryTree *pxOldOtherDirectionSubTree = pxRoot->m_pxHigher;

    if (pxOldRoot->m_pxHigher->m_pxLower == NULL) {

        ASURA_ASSERT(false, "Unexpected NULL pointer in Asura_CollectionNode_BinaryTree");

    } else if (pxOldOtherDirectionSubTree == NULL) {

        ASURA_ASSERT(false, "Unexpected NULL pointer in Asura_CollectionNode_BinaryTree");

    } else {


        pxRoot = pxOldRoot->m_pxHigher->m_pxLower;


        pxOldRoot->m_pxHigher = pxRoot->m_pxLower;
        pxRoot->m_pxLower = pxOldRoot;


        pxOldOtherDirectionSubTree->m_pxLower = pxRoot->m_pxHigher;
        pxRoot->m_pxHigher = pxOldOtherDirectionSubTree;


        pxRoot->m_pxLower->UpdateBalanceFactorAndDepth();
        pxRoot->m_pxHigher->UpdateBalanceFactorAndDepth();
        pxRoot->UpdateBalanceFactorAndDepth();
    }
}
// match: 0x00CC0330
template <class KeyType, class DataType, class CmpType>
void Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType>::RotateTwiceRight(Asura_CollectionNode_BinaryTree *&pxRoot)
{
    Asura_CollectionNode_BinaryTree *pxOldRoot = pxRoot;
    Asura_CollectionNode_BinaryTree *pxOldOtherDirectionSubTree = pxRoot->m_pxLower;

    if (pxOldRoot->m_pxLower->m_pxHigher == NULL) {

        ASURA_ASSERT(false, "Unexpected NULL pointer in Asura_CollectionNode_BinaryTree");

    } else if (pxOldOtherDirectionSubTree == NULL) {

        ASURA_ASSERT(false, "Unexpected NULL pointer in Asura_CollectionNode_BinaryTree");

    } else {


        pxRoot = pxOldRoot->m_pxLower->m_pxHigher;


        pxOldRoot->m_pxLower = pxRoot->m_pxHigher;
        pxRoot->m_pxHigher = pxOldRoot;


        pxOldOtherDirectionSubTree->m_pxHigher = pxRoot->m_pxLower;
        pxRoot->m_pxLower = pxOldOtherDirectionSubTree;


        pxRoot->m_pxLower->UpdateBalanceFactorAndDepth();
        pxRoot->m_pxHigher->UpdateBalanceFactorAndDepth();
        pxRoot->UpdateBalanceFactorAndDepth();
    }
}



// match: 0x00CBF480
template <class KeyType, class DataType, class CmpType>
void Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType>::ReBalance(Asura_CollectionNode_BinaryTree *&pxRoot)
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










// match: 0x00E47430
template <class KeyType, class DataType, class CmpType>
int Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType>::Compare(typename Asura_Collection_Param<KeyType>::Type xKey, const int iComparison) const
{
    if (iComparison < 0) {

        return (m_pxLower != NULL) ? -1 : 0;

    } else if (iComparison > 0) {

        return (m_pxHigher != NULL) ? 1 : 0;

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
// match: 0x00C41190
template <class KeyType, class DataType, class CmpType>
bool Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType>::Compare(const Asura_CollectionNode_BinaryTree &xOther) const
{
    typename Asura_Collection_Param<KeyType>::Type xKey = xOther.GetKey();
    const int iResult = Compare(xKey, 0);

    return iResult < 0;
}




// match: 0x00C40920
template <class KeyType, class DataType, class CmpType>
Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType> **Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType>::Find(typename Asura_Collection_Param<KeyType>::Type xKey, const Asura_CollectionNode_BinaryTree *pxRoot)
{
    Asura_CollectionNode_BinaryTree **ppxNode = const_cast<Asura_CollectionNode_BinaryTree **>(&pxRoot);


    while (ppxNode != NULL) {

        Asura_CollectionNode_BinaryTree *pxNode = *ppxNode;

        if (pxNode == NULL) {


            return NULL;

        } else {

            CmpType xCompare;

            if (xCompare(xKey, pxNode->GetKey())) {

                ppxNode = &pxNode->m_pxLower;

            } else if (xCompare(pxNode->GetKey(), xKey)) {

                ppxNode = &pxNode->m_pxHigher;

            } else {

                return ppxNode;
            }
        }
    }


    return NULL;
}








// match: 0x00BF2520
template <class KeyType, class DataType, class CmpType>
Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType> *Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType>::Insert(const bool bAutoBalance, Asura_CollectionNode_BinaryTree &xItem, Asura_CollectionNode_BinaryTree *&pxRoot)
{

    if (pxRoot == NULL) {


        pxRoot = &xItem;
        return NULL;

    } else {

        const unsigned short usOldDepth = pxRoot->m_usDepth;
        const int iResult = pxRoot->Compare(xItem.GetKey(), 0);
        Asura_CollectionNode_BinaryTree *pxFound = NULL;


        if (iResult < 0) {


            pxFound = Insert(bAutoBalance, xItem, pxRoot->m_pxLower);

            if (pxFound != NULL) {


                return pxFound;
            }
        }
        else if (iResult > 0) {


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
template <class KeyType, class DataType, class CmpType>
Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType> *Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType>::Unlink(const bool bAutoBalance, typename Asura_Collection_Param<KeyType>::Type xKey, Asura_CollectionNode_BinaryTree *&pxRoot, const int iComparison)
{

    if (pxRoot == NULL) {


        return NULL;

    } else {

        const unsigned short usOldDepth = pxRoot->m_usDepth;
        const int iResult = pxRoot->Compare(xKey, iComparison);
        Asura_CollectionNode_BinaryTree *pxFoundData = NULL;


        if (iResult < 0) {


            pxFoundData = Unlink(bAutoBalance, xKey, pxRoot->m_pxLower, iComparison);

            if (pxFoundData == NULL) {


                return NULL;
            }
        }
        else if (iResult > 0) {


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

                Asura_CollectionNode_BinaryTree *pxToUnlink = pxRoot;
                Asura_CollectionNode_BinaryTree *pxHigher = pxRoot->m_pxHigher;


                pxRoot = (pxHigher == NULL) ? pxRoot->m_pxLower : pxHigher;


                pxToUnlink->m_pxLower = NULL;
                pxToUnlink->m_pxHigher = NULL;
                return pxFoundData;

            } else {





                Asura_CollectionNode_BinaryTree *pxToUnlink = Unlink(bAutoBalance, xKey, pxRoot->m_pxHigher, -1);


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




// match: 0x00CC0EF0
template <class KeyT, class DataT, class CmpT>
Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Asura_Collection_BinaryTree(Asura_CollectionHelper_Allocation *pxAllocator)
    : PARENT(pxAllocator)
    , m_pxFirstRoot(NULL)
    , m_iNumberOfNodes(0)
    , m_bAutoBalancing(true)

{
}
// match: 0x012A7C40
template <class KeyT, class DataT, class CmpT>
Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Asura_Collection_BinaryTree(const Asura_Collection_BinaryTree &xOther)
    : PARENT(xOther)
    , m_pxFirstRoot(NULL)
    , m_iNumberOfNodes(0)
    , m_bAutoBalancing(true)
{
    *this = xOther;
}



// match: 0x012A7CD0
template <class KeyT, class DataT, class CmpT>
Asura_Collection_BinaryTree<KeyT, DataT, CmpT> &Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::operator=(const Asura_Collection_BinaryTree &xOther)
{

    if (this != &xOther) {


        Clear();


        for (ConstIterator xIterator = xOther.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

            typename Asura_Collection_Param<KeyType>::Type xKey = xIterator.GetKey();
            typename Asura_Collection_Param<DataType>::Type xData = xIterator.GetData();

            Insert(xKey, xData);
        }
    }
    return *this;
}



// match: 0x00CBC910
template <class KeyT, class DataT, class CmpT>
typename Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Iterator Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::BeginIteration()
{
    return Asura_CollectionIterator_Factory<Iterator>::Create(*this);
}
// match: 0x00F1FB80
template <class KeyT, class DataT, class CmpT>
typename Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::ConstIterator Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::BeginIteration() const
{
    return Asura_CollectionIterator_Factory<ConstIterator>::Create(*this);
}
// match: 0x00EF15A0
template <class KeyT, class DataT, class CmpT>
typename Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Iterator Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::GetBegin()
{
    return Asura_CollectionIterator_Factory<Iterator>::Create(*this);
}
// match: 0x00EF1540
template <class KeyT, class DataT, class CmpT>
typename Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::ConstIterator Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::GetBegin() const
{
    return Asura_CollectionIterator_Factory<ConstIterator>::Create(*this);
}
// match: 0x012C46F0
template <class KeyT, class DataT, class CmpT>
typename Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Iterator Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::GetEnd()
{
    return Asura_CollectionIterator_Factory<Iterator>::CreateInvalid(*this);
}






// match: 0x012C4750
template <class KeyT, class DataT, class CmpT>
typename Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::SaveIterator Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::BeginSaveIteration() const
{
    return Asura_CollectionIterator_Factory<SaveIterator>::Create(*this);
}




// match: 0x00BF21E0
template <class KeyT, class DataT, class CmpT>
typename Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Node *Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::InsertReturningNode(typename Asura_Collection_Param<KeyType>::Type xKey, typename Asura_Collection_Param<DataType>::Type xData)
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

// match: 0x00ED6C10
template <class KeyT, class DataT, class CmpT>
bool Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Insert(typename Asura_Collection_Param<KeyType>::Type xKey, typename Asura_Collection_Param<DataType>::Type xData)
{
    Node *pxNewNode = InsertReturningNode(xKey, xData);

    return pxNewNode != NULL;
}

// match: 0x00BF2100
template <class KeyT, class DataT, class CmpT>
typename Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Iterator Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::InsertReturningIterator(typename Asura_Collection_Param<KeyType>::Type xKey, typename Asura_Collection_Param<DataType>::Type xData)
{
    Node *pxNewNode = InsertReturningNode(xKey, xData);

    return Asura_CollectionIterator_Factory<Iterator>::Create(*this, pxNewNode);
}
// match: 0x012C4590
template <class KeyT, class DataT, class CmpT>
bool Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Insert(const SerialisationDataType &xData)
{
    typename Asura_Collection_Param<KeyType>::Type xKey = xData.GetValue1();
    const DataType *pxData = xData.GetPointer2();

    return Insert(xKey, *pxData);
}












// match: 0x00CBCBF0
template <class KeyT, class DataT, class CmpT>
typename Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Node *Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::UnlinkNode(typename Asura_Collection_Param<KeyType>::Type xKey)
{
    Node *pxNode = Node::Unlink(m_bAutoBalancing, xKey, m_pxFirstRoot, 0);


    if (pxNode == NULL) {

        return NULL;

    } else {


        --m_iNumberOfNodes;
        return pxNode;
    }
}
// match: 0x00CBB210
template <class KeyT, class DataT, class CmpT>
bool Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Erase(typename Asura_Collection_Param<KeyType>::Type xKey)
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
template <class KeyT, class DataT, class CmpT>
bool Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Erase(Iterator &xIterator)
{
    if (xIterator.IsValid()) {

        typename Asura_Collection_Param<KeyType>::Type xKey = xIterator.GetKey();

        xIterator.Next();
        return Erase(xKey);

    } else {

        return false;
    }
}
// match: 0x00CBB100
template <class KeyT, class DataT, class CmpT>
void Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Clear()
{
    const bool bAutoBalancing = m_bAutoBalancing;



    SetAutoBalancing(false);
    {

        for (Iterator xIterator = BeginIteration(); xIterator.IsIterating(); Erase(xIterator)) {}


        m_pxFirstRoot = NULL;
        m_iNumberOfNodes = 0;
    }
    SetAutoBalancing(bAutoBalancing);
}



// match: 0x00BE3B90
template <class KeyT, class DataT, class CmpT>
typename Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Node **Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::FindNode(typename Asura_Collection_Param<KeyType>::Type xKey) const
{
    return Node::Find(xKey, m_pxFirstRoot);
}
// match: 0x00C404D0
template <class KeyT, class DataT, class CmpT>
typename Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Iterator Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::FindIterator(typename Asura_Collection_Param<KeyType>::Type xKey)
{
    Node **ppxNode = FindNode(xKey);
    Node *pxNode = (ppxNode == NULL) ? NULL : *ppxNode;

    return Asura_CollectionIterator_Factory<Iterator>::Create(*this, pxNode);
}
// match: 0x00BE3AE0
template <class KeyT, class DataT, class CmpT>
typename Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::ConstIterator Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::FindIterator(typename Asura_Collection_Param<KeyType>::Type xKey) const
{
    Node **ppxNode = FindNode(xKey);
    Node *pxNode = (ppxNode == NULL) ? NULL : *ppxNode;

    return Asura_CollectionIterator_Factory<ConstIterator>::Create(*this, pxNode);
}











// match: 0x00CBC970
template <class KeyT, class DataT, class CmpT>
void Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::SetAutoBalancing(const bool bSet)
{
    if (bSet && !m_bAutoBalancing && m_iNumberOfNodes > 0) {

        ASURA_ASSERT(false, "Cannot set a template-tree to autobalance if it already contains unbalanced data.");

    } else {

        m_bAutoBalancing = bSet;
    }
}



// match: 0x00BF23A0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
template <class KeyT, class DataT, class CmpT>
typename Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::Node *Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::AllocateNode(typename Asura_Collection_Param<KeyType>::Type xKey, typename Asura_Collection_Param<DataType>::Type xData)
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
template <class KeyT, class DataT, class CmpT>
void Asura_Collection_BinaryTree<KeyT, DataT, CmpT>::DeallocateNode(Node *pxNode)
{
    if (pxNode != NULL) {

        if (m_pxAllocator == NULL) {

            delete pxNode;

        } else {

            pxNode->~Node();
            m_pxAllocator->Deallocate<Node>(pxNode);
        }
    }
}
