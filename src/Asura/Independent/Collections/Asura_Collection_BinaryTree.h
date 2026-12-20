#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_Pair.h"
#include "Collections/Asura_Iterator_BinaryTreeData.h"
#include "Core/Asura_GeneralPurposeFunctors.h"

class Asura_Chunk_Stream;

template <class KeyType, class DataType, class CmpType = Asura_GeneralPurposeFunctors::LessThan<KeyType> >
class Asura_CollectionNode_BinaryTree {
public:
    typedef Asura_Pair<KeyType, DataType> KeyDataPair;
    typedef Asura_CollectionNode_BinaryTree<KeyType, DataType, CmpType> Node;

    unsigned short CalculateDepth() const
    {
        unsigned short usLowerDepth = m_pxLower ? m_pxLower->m_usDepth : 0;
        unsigned short usHigherDepth = m_pxHigher ? m_pxHigher->m_usDepth : 0;
        return static_cast<unsigned short>(Asura_Maths::Max<unsigned short>(usLowerDepth, usHigherDepth) + 1);
    }

private:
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
        : Asura_Collection(pxAllocator), m_pxRoot(0), m_iNumberOfNodes(0), m_bAutoBalancing(true)
    {
    }
    ~Asura_Collection_BinaryTree() {}

    ConstIterator FindIterator(const KeyType) const;

private:
    Node *m_pxRoot;
    int m_iNumberOfNodes;
    bool m_bAutoBalancing;
};
