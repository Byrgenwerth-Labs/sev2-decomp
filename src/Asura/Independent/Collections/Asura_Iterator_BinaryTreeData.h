#pragma once

namespace Asura_CollectionHelper_Algorithms {
namespace Implementation {

template <class KeyType, class DataType, class NodeType>
class BinaryTree_StackElement {
public:
    enum State {
        NO_NODES_VISITED = 0,
        LOWER_NODE_VISITED = 1,
        NODE_VISITED = 2,
        HIGHER_NODE_VISITED = 3,
        MAX_STATES = 4
    };

    BinaryTree_StackElement() : m_pxNode(NULL), m_eState(NO_NODES_VISITED) {}
    BinaryTree_StackElement(NodeType *pxNode) : m_pxNode(pxNode), m_eState(NO_NODES_VISITED) {}
    BinaryTree_StackElement &operator=(const BinaryTree_StackElement &xOther)
    {
        m_pxNode = xOther.m_pxNode;
        m_eState = xOther.m_eState;
        return *this;
    }

    NodeType *VisitLowerNode()
    {
        m_eState = LOWER_NODE_VISITED;
        return m_pxNode->GetLowerNode();
    }
    NodeType *VisitNode()
    {
        m_eState = NODE_VISITED;
        return m_pxNode;
    }
    NodeType *VisitHigherNode()
    {
        m_eState = HIGHER_NODE_VISITED;
        return m_pxNode->GetHigherNode();
    }

    void GetData(DataType *&pxData) { m_pxNode->GetData(pxData); }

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
    bool IsIterating() const { return m_pxCurrentElement != NULL; }
    bool IsValid() const { return IsIterating(); }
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

    DataType *GetDataPointer() const
    {
        DataType *pxData;
        m_pxCurrentElement->GetData(pxData);
        return pxData;
    }

protected:
    Asura_Iterator_BinaryTree(const bool bValid, CollectionType &xCollection) : PARENT(bValid, xCollection) {}
    // match: 0x00BF2340
    Asura_Iterator_BinaryTree(CollectionType &xCollection, NodeType &xInitialNode) : PARENT(xCollection, xInitialNode) {}
};




























































































































































































template <class CollectionType, class ValueType>
inline Asura_ConstIterator_BinaryTree<CollectionType, ValueType>::Asura_ConstIterator_BinaryTree(const CollectionType &xCollection, NodeType &xInitialNode)
    : m_pxCollection(&xCollection), m_uNumNodes(0)
{
    NodeType *pxNode = m_pxCollection->m_pxFirstRoot;


    if (pxNode == NULL) {


        m_pxCurrentElement = NULL;


    } else {
        bool bLoop = true;

        while (bLoop) {


            m_pxCurrentElement = &m_xNodeStack[m_uNumNodes];
            m_xNodeStack[m_uNumNodes++] = pxNode;

            if (pxNode->Compare(xInitialNode)) {

                pxNode = m_pxCurrentElement->VisitLowerNode();

            } else if (xInitialNode.Compare(*pxNode)) {


                pxNode = m_pxCurrentElement->VisitHigherNode();

            } else {


                if (&xInitialNode == pxNode) {

                    m_pxCurrentElement->VisitNode();

                } else {


                    ASURA_ASSERT(false, "Found our expected key, but this is not the expected node!");
                    m_pxCurrentElement = NULL;
                }

                bLoop = false;

            }

            if (pxNode == NULL) {
                ASURA_ASSERT(false, "Unexpectedly reached the end of the tree - couldn't find specified node.");
                m_pxCurrentElement = NULL;
                bLoop = false;
            }

        }
    }
}

template <class CollectionType, class ValueType>
inline Asura_ConstIterator_BinaryTree<CollectionType, ValueType>::Asura_ConstIterator_BinaryTree(const bool bValid, const CollectionType &xCollection)
    : m_pxCollection(&xCollection), m_uNumNodes(0)
{
    if (bValid) {
        NodeType *pxNode = m_pxCollection->m_pxFirstRoot;
        if (pxNode == NULL) {
            m_pxCurrentElement = NULL;
        } else {
            bool bLoop = true;
            while (bLoop) {
                m_pxCurrentElement = &m_xNodeStack[m_uNumNodes];
                m_xNodeStack[m_uNumNodes++] = pxNode;
                pxNode = m_pxCurrentElement->VisitLowerNode();
                if (pxNode == NULL) {
                    m_pxCurrentElement->VisitNode();
                    bLoop = false;
                }
            }
        }
        return;
    }
    m_pxCurrentElement = NULL;
}
