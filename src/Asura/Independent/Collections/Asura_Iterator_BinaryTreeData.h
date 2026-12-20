#pragma once

namespace Asura_CollectionHelper_Algorithms {
namespace Implementation {

template <class KeyType, class DataType, class NodeType>
class BinaryTree_StackElement {
public:
    enum State {
        STATE_NONE = 0,
        STATE_LOWER = 1,
        STATE_NODE = 2,
        STATE_HIGHER = 3
    };

private:
    NodeType *m_pxNode;
    State m_eState;
};

}
}

template <class CollectionType, class ValueType>
class Asura_Iterator_BinaryTree;

template <class CollectionType, class ValueType>
class Asura_ConstIterator_BinaryTree {
public:
    typedef Asura_ConstIterator_BinaryTree<CollectionType, ValueType> THIS_CLASS;
    typedef typename CollectionType::Node NodeType;
    typedef typename CollectionType::KeyType KeyType;
    typedef ValueType DataType;
    typedef Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<KeyType, DataType, NodeType> StackElement;

    const DataType &GetData() const;
    const DataType *GetDataPointer() const;
    bool IsValid() const;
    bool IsInvalid() const;

protected:
    Asura_ConstIterator_BinaryTree(const bool bValid, const CollectionType &xCollection);
    Asura_ConstIterator_BinaryTree(const CollectionType &xCollection, NodeType &xInitialNode);

    const CollectionType *m_pxCollection;
    unsigned int m_uNumNodes;
    StackElement *m_pxCurrentElement;
    StackElement m_xNodeStack[32];
};

template <class CollectionType, class ValueType>
class Asura_Iterator_BinaryTree : public Asura_ConstIterator_BinaryTree<CollectionType, ValueType> {
    friend class Asura_CollectionIterator_Factory<Asura_Iterator_BinaryTree<CollectionType, ValueType> >;
public:
    typedef Asura_Iterator_BinaryTree<CollectionType, ValueType> THIS_CLASS;
    typedef Asura_ConstIterator_BinaryTree<CollectionType, ValueType> PARENT;
    typedef typename CollectionType::Node NodeType;
    typedef ValueType DataType;

protected:
    Asura_Iterator_BinaryTree(const bool bValid, CollectionType &xCollection) : PARENT(bValid, xCollection) {}
    // match: 0x00BF2340
    Asura_Iterator_BinaryTree(CollectionType &xCollection, NodeType &xInitialNode) : PARENT(xCollection, xInitialNode) {}
};
