#pragma once

#include "Collections/Asura_CollectionHelper_Iteration.h"
#include <new>

struct Asura_IteratorTag_Forward;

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
    // match: 0x00BE5D80
    BinaryTree_StackElement() : m_pxNode(NULL), m_eState(NO_NODES_VISITED) {}
    // match: 0x00BE5DD0
    BinaryTree_StackElement(NodeType *pxNode) : m_pxNode(pxNode), m_eState(NO_NODES_VISITED) {}
    BinaryTree_StackElement(const BinaryTree_StackElement &xOther) : m_pxNode(xOther.m_pxNode), m_eState(xOther.m_eState) {}
    // match: 0x00BE5E30
    BinaryTree_StackElement &operator=(const BinaryTree_StackElement &xOther)
    {
        m_pxNode = xOther.m_pxNode;
        m_eState = xOther.m_eState;
        return *this;
    }
    // match: 0x00BE5E90
    NodeType *VisitLowerNode()
    {
        m_eState = LOWER_NODE_VISITED;
        return m_pxNode->GetLowerNode();
    }
    // match: 0x00BE5EF0
    NodeType *VisitNode()
    {
        m_eState = NODE_VISITED;
        return m_pxNode;
    }
    // match: 0x00BE5F40
    NodeType *VisitHigherNode()
    {
        m_eState = HIGHER_NODE_VISITED;
        return m_pxNode->GetHigherNode();
    }
    const NodeType *GetNode() const { return m_pxNode; }
    NodeType *GetNode() { return m_pxNode; }
    // match: 0x00CBD160
    KeyType GetKey() { return m_pxNode->GetKey(); }
    // match: 0x00C402E0
    void GetData(DataType *&pxData) { m_pxNode->GetData(pxData); }
    // match: 0x00BE3990
    void GetData(const DataType *&pxData) const { m_pxNode->GetData(pxData); }
    bool HasNotVisitedAnyNodes() const { return m_eState == NO_NODES_VISITED; }
    // match: 0x00CBEB10
    bool HasVisitedLowerNode() const { return m_eState >= LOWER_NODE_VISITED; }
    // match: 0x00CBEB60
    bool HasVisitedNode() const { return m_eState >= NODE_VISITED; }
    // match: 0x00CBEBB0
    bool HasVisitedHigherNode() const { return m_eState >= HIGHER_NODE_VISITED; }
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
    friend class Asura_CollectionIterator_Factory<Asura_ConstIterator_BinaryTree<CollectionType, ValueType> >;
public:
    typedef Asura_ConstIterator_BinaryTree<CollectionType, ValueType> THIS_CLASS;
    typedef typename CollectionType::Node NodeType;
    typedef typename CollectionType::KeyType KeyType;
    typedef ValueType DataType;
    typedef Asura_IteratorTag_Forward CategoryType;
    typedef Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<KeyType, DataType, NodeType> StackElement;

    Asura_ConstIterator_BinaryTree(const Asura_ConstIterator_BinaryTree &xOther)
        : m_pxCollection(xOther.m_pxCollection), m_uNumNodes(xOther.m_uNumNodes), m_pxCurrentElement(NULL)
    {
        for (unsigned int i = 0; i < m_uNumNodes; ++i) {
            m_xNodeStack[i] = xOther.m_xNodeStack[i];
        }
        if (m_uNumNodes > 0) {
            m_pxCurrentElement = &m_xNodeStack[m_uNumNodes - 1];
        }
    }

    Asura_ConstIterator_BinaryTree &operator=(const Asura_ConstIterator_BinaryTree &xOther)
    {
        m_pxCollection = xOther.m_pxCollection;
        m_uNumNodes = xOther.m_uNumNodes;
        for (unsigned int i = 0; i < m_uNumNodes; ++i) {
            m_xNodeStack[i] = xOther.m_xNodeStack[i];
        }
        m_pxCurrentElement = m_uNumNodes > 0 ? &m_xNodeStack[m_uNumNodes - 1] : NULL;
        return *this;
    }

    // match: 0x00CBDFA0
    void Next()
    {
        bool bLookingForNode = true;
        while (bLookingForNode && m_pxCurrentElement != NULL) {
            if (m_pxCurrentElement->HasVisitedHigherNode()) {
                --m_uNumNodes;
                m_pxCurrentElement = m_uNumNodes > 0u ? &m_xNodeStack[m_uNumNodes - 1] : NULL;
            } else if (m_pxCurrentElement->HasVisitedNode()) {
                NodeType *pxHigherNode = m_pxCurrentElement->VisitHigherNode();
                if (pxHigherNode != NULL) {
                    m_pxCurrentElement = &m_xNodeStack[m_uNumNodes];
                    m_xNodeStack[m_uNumNodes++] = pxHigherNode;
                }
            } else if (m_pxCurrentElement->HasVisitedLowerNode()) {
                m_pxCurrentElement->VisitNode();
                bLookingForNode = false;
            } else {
                NodeType *pxLowerNode = m_pxCurrentElement->VisitLowerNode();
                if (pxLowerNode != NULL) {
                    m_pxCurrentElement = &m_xNodeStack[m_uNumNodes];
                    m_xNodeStack[m_uNumNodes++] = pxLowerNode;
                }
            }
        }
    }

    Asura_ConstIterator_BinaryTree operator++(int)
    {
        Asura_ConstIterator_BinaryTree xTemp(*this);
        Next();
        return xTemp;
    }
    const Asura_ConstIterator_BinaryTree &operator++()
    {
        Next();
        return *this;
    }
    // match: 0x00CBCE00
    KeyType GetKey() const { return m_pxCurrentElement->GetKey(); }
    // match: 0x00BE3800
    const DataType &GetData() const
    {
        const DataType *pxData;
        m_pxCurrentElement->GetData(pxData);
        return *pxData;
    }
    const DataType *GetDataPointer() const
    {
        const DataType *pxData;
        m_pxCurrentElement->GetData(pxData);
        return pxData;
    }
    // match: 0x00BE3940
    bool IsIterating() const { return m_pxCurrentElement != NULL; }
    bool IsDone() const { return m_pxCurrentElement == NULL; }
    // match: 0x00BE38A0
    bool IsValid() const { return IsIterating(); }
    bool IsInvalid() const { return !IsIterating(); }

    bool operator==(const Asura_ConstIterator_BinaryTree &xOther) const
    {
        if (m_pxCollection != xOther.m_pxCollection) {
            return false;
        }
        if (m_pxCurrentElement == NULL && xOther.m_pxCurrentElement == NULL) {
            return true;
        }
        if (m_pxCurrentElement == NULL || xOther.m_pxCurrentElement == NULL) {
            return false;
        }
        return m_pxCurrentElement->GetNode() == xOther.m_pxCurrentElement->GetNode();
    }
    bool operator!=(const Asura_ConstIterator_BinaryTree &xOther) const { return !(*this == xOther); }

protected:
    Asura_ConstIterator_BinaryTree() : m_pxCollection(NULL), m_uNumNodes(0), m_pxCurrentElement(NULL) {}

    Asura_ConstIterator_BinaryTree(const CollectionType &xCollection, NodeType &xNode)
        : m_pxCollection(&xCollection), m_uNumNodes(0), m_pxCurrentElement(NULL)
    {
        m_pxCurrentElement = &m_xNodeStack[m_uNumNodes];
        m_xNodeStack[m_uNumNodes++] = StackElement(&xNode);
        m_pxCurrentElement->VisitNode();
    }

    Asura_ConstIterator_BinaryTree(const bool bValid, const CollectionType &xCollection);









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
    typedef typename CollectionType::KeyType KeyType;
    typedef ValueType DataType;
    typedef Asura_IteratorTag_Forward CategoryType;

    Asura_Iterator_BinaryTree(const Asura_Iterator_BinaryTree &xOther) : PARENT(xOther) {}
    Asura_Iterator_BinaryTree &operator=(const Asura_Iterator_BinaryTree &xOther)
    {
        PARENT::operator=(xOther);
        return *this;
    }
    Asura_Iterator_BinaryTree operator++(int)
    {
        Asura_Iterator_BinaryTree xTemp(*this);
        this->Next();
        return xTemp;
    }
    const Asura_Iterator_BinaryTree &operator++()
    {
        this->Next();
        return *this;
    }
    // match: 0x00CB9CF0
    DataType &GetData() const
    {
        DataType *pxData;
        this->m_pxCurrentElement->GetData(pxData);
        return *pxData;
    }
    // match: 0x00C401A0
    DataType *GetDataPointer() const
    {
        DataType *pxData;
        this->m_pxCurrentElement->GetData(pxData);
        return pxData;
    }
protected:
    Asura_Iterator_BinaryTree() : PARENT() {}
    // match: 0x00BF2340
    Asura_Iterator_BinaryTree(CollectionType &xCollection, NodeType &xInitialNode) : PARENT(xCollection, xInitialNode) {}
    // match: 0x00BEAF20
    Asura_Iterator_BinaryTree(const bool bValid, CollectionType &xCollection) : PARENT(bValid, xCollection) {}
};

// match: 0x00E46790
template <class CollectionType, class ValueType>
Asura_ConstIterator_BinaryTree<CollectionType, ValueType>::Asura_ConstIterator_BinaryTree(const bool bValid, const CollectionType &xCollection)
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
    } else {
        m_pxCurrentElement = NULL;
    }
}
