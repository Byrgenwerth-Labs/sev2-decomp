#pragma once

#include "Collections/Asura_CollectionHelper_Iteration.h"
#include <new>

template <class TCollection, class TData>
class Asura_Iterator_BinaryTree;





























namespace Asura_CollectionHelper_Algorithms {
namespace Implementation {


template <class KeyType, class DataType, class NodeType>
class BinaryTree_StackElement {



    enum State {
        NO_NODES_VISITED = 0,
        LOWER_NODE_VISITED = 1,
        NODE_VISITED = 2,
        HIGHER_NODE_VISITED = 3,
        MAX_STATES = 4
    };




public:

    // match: 0x00BE5D80
    BinaryTree_StackElement() : m_pxNode(NULL), m_eState(NO_NODES_VISITED) {}
    // match: 0x00BE5DD0
    BinaryTree_StackElement(NodeType *pxNode) : m_pxNode(pxNode), m_eState(NO_NODES_VISITED) {}
    BinaryTree_StackElement(const BinaryTree_StackElement &xOther);
    // match: 0x00BE5E30
    BinaryTree_StackElement &operator=(const BinaryTree_StackElement &xOther) { m_pxNode = xOther.m_pxNode; m_eState = xOther.m_eState; return *this; }

    // match: 0x00BE5E90
    NodeType *VisitLowerNode() { m_eState = LOWER_NODE_VISITED; return m_pxNode->GetLowerNode(); }
    // match: 0x00BE5EF0
    NodeType *VisitNode() { m_eState = NODE_VISITED; return m_pxNode; }
    // match: 0x00BE5F40
    NodeType *VisitHigherNode() { m_eState = HIGHER_NODE_VISITED; return m_pxNode->GetHigherNode(); }
    // match: 0x012C9260
    NodeType *GetNode() { return m_pxNode; }
    // match: 0x00CBD160
    KeyType GetKey() { return m_pxNode->GetKey(); }
    // match: 0x00BE3990
    void GetData(const DataType *&pxData) const { m_pxNode->GetData(pxData); }
    // match: 0x00C402E0
    void GetData(DataType *&pxData) { m_pxNode->GetData(pxData); }
    // match: 0x00CBEB10
    bool HasVisitedLowerNode() const { return m_eState >= LOWER_NODE_VISITED; }
    // match: 0x00CBEB60
    bool HasVisitedNode() const { return m_eState >= NODE_VISITED; }
    // match: 0x00CBEBB0
    bool HasVisitedHigherNode() const { return m_eState >= HIGHER_NODE_VISITED; }
    bool HasNotVisitedAnyNodes() const;
    const NodeType *GetNode() const;
private:

    NodeType *m_pxNode;
    State m_eState;

};

}
}





template <class TCollection, class TData>
class Asura_ConstIterator_BinaryTree {
    friend class Asura_CollectionIterator_Factory<Asura_ConstIterator_BinaryTree<TCollection, TData> >; // guess: it calls the protected constructors

public:

    typedef Asura_ConstIterator_BinaryTree<TCollection, TData> THIS_CLASS;
    typedef TCollection CollectionType;
    typedef TData DataType;
    typedef typename CollectionType::KeyType KeyType;
    typedef Asura_IteratorTag_Forward CategoryType;















    Asura_ConstIterator_BinaryTree(const Asura_ConstIterator_BinaryTree &xOther);
    Asura_ConstIterator_BinaryTree &operator=(const Asura_ConstIterator_BinaryTree &xOther);

    void Next();
    const Asura_ConstIterator_BinaryTree &operator++();
    Asura_ConstIterator_BinaryTree operator++(int);




    // match: 0x00CBCE00
    KeyType GetKey() const { return m_pxCurrentElement->GetKey(); }
    // match: 0x00BE3800
    const DataType &GetData() const { const DataType *pxData; m_pxCurrentElement->GetData(pxData); return *pxData; }
    // match: 0x00ED4DE0
    const DataType *GetDataPointer() const { const DataType *pxData; m_pxCurrentElement->GetData(pxData); return pxData; }
    // match: 0x00BE3940
    bool IsIterating() const { return m_pxCurrentElement != NULL; }
    // match: 0x01293C40
    bool IsDone() const { return m_pxCurrentElement == NULL; }
    // match: 0x00BE38A0
    bool IsValid() const { return IsIterating(); }
    bool IsInvalid() const;
    bool operator==(const Asura_ConstIterator_BinaryTree &xRHS) const;
    bool operator!=(const Asura_ConstIterator_BinaryTree &xRHS) const;



protected:

    typedef typename CollectionType::Node NodeType;
    typedef Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<KeyType, DataType, NodeType> StackElement;

    Asura_ConstIterator_BinaryTree(const bool bValid, const CollectionType &xCollection);
    Asura_ConstIterator_BinaryTree(const CollectionType &xCollection, NodeType &xInitialNode);

    const CollectionType *m_pxCollection;
    unsigned int m_uNumNodes;
    StackElement *m_pxCurrentElement;
    StackElement m_xNodeStack[32];

private:

    Asura_ConstIterator_BinaryTree();

};






template <class TCollection, class TData>
class Asura_Iterator_BinaryTree : public Asura_ConstIterator_BinaryTree<TCollection, TData> {
    friend class Asura_CollectionIterator_Factory<Asura_Iterator_BinaryTree<TCollection, TData> >; // guess: it calls the protected constructors


public:

    typedef Asura_Iterator_BinaryTree<TCollection, TData> THIS_CLASS;
    typedef Asura_ConstIterator_BinaryTree<TCollection, TData> PARENT;
    typedef TCollection CollectionType;
    typedef TData DataType;
    typedef typename CollectionType::KeyType KeyType;
    typedef Asura_IteratorTag_Forward CategoryType;







    // match: 0x012B3620
    Asura_Iterator_BinaryTree(const Asura_Iterator_BinaryTree &xOther) : PARENT(xOther) {}

    // match: 0x00ED4C40
    Asura_Iterator_BinaryTree &operator=(const Asura_Iterator_BinaryTree &xOther) { PARENT::operator=(xOther); return *this; }

    const Asura_Iterator_BinaryTree &operator++();
    Asura_Iterator_BinaryTree operator++(int);





    // match: 0x00CB9CF0
    DataType &GetData() const { DataType *pxData; this->m_pxCurrentElement->GetData(pxData); return *pxData; }
    // match: 0x00C401A0
    DataType *GetDataPointer() const { DataType *pxData; this->m_pxCurrentElement->GetData(pxData); return pxData; }


protected:

    typedef typename CollectionType::Node NodeType;


    // match: 0x00BEAF20
    Asura_Iterator_BinaryTree(const bool bValid, CollectionType &xCollection) : PARENT(bValid, xCollection) {}
    // match: 0x00BF2340
    Asura_Iterator_BinaryTree(CollectionType &xCollection, NodeType &xInitialNode) : PARENT(xCollection, xInitialNode) {}

private:

    Asura_Iterator_BinaryTree();

};











// match: 0x00E46790
template <class TCollection, class TData>
Asura_ConstIterator_BinaryTree<TCollection, TData>::Asura_ConstIterator_BinaryTree(const bool bValid, const CollectionType &xCollection)
    : m_pxCollection(&xCollection)
    , m_uNumNodes(0)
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

// match: 0x00C40A60
template <class TCollection, class TData>
Asura_ConstIterator_BinaryTree<TCollection, TData>::Asura_ConstIterator_BinaryTree(const CollectionType &xCollection, NodeType &xInitialNode)
    : m_pxCollection(&xCollection)
    , m_uNumNodes(0)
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



// match: 0x00EF24E0
template <class TCollection, class TData>
Asura_ConstIterator_BinaryTree<TCollection, TData>::Asura_ConstIterator_BinaryTree(const Asura_ConstIterator_BinaryTree &xOther)
    : m_pxCollection(xOther.m_pxCollection)
    , m_uNumNodes(xOther.m_uNumNodes)
    , m_pxCurrentElement((m_uNumNodes > 0) ? &m_xNodeStack[m_uNumNodes - 1] : NULL)
{

    for (unsigned int u = 0; u < m_uNumNodes; u++) {

        m_xNodeStack[u] = xOther.m_xNodeStack[u];
    }
}



// match: 0x00ED6D00
template <class TCollection, class TData>
Asura_ConstIterator_BinaryTree<TCollection, TData> &Asura_ConstIterator_BinaryTree<TCollection, TData>::operator=(const Asura_ConstIterator_BinaryTree &xOther)
{
    if (this != &xOther) {

        m_pxCollection = xOther.m_pxCollection;
        m_uNumNodes = xOther.m_uNumNodes;
        m_pxCurrentElement = (m_uNumNodes > 0) ? &m_xNodeStack[m_uNumNodes - 1] : NULL;


        for (unsigned int u = 0; u < m_uNumNodes; u++) {

            m_xNodeStack[u] = xOther.m_xNodeStack[u];
        }
    }
    return *this;
}



// match: 0x00CBDFA0
template <class TCollection, class TData>
void Asura_ConstIterator_BinaryTree<TCollection, TData>::Next()
{
    bool bLookingForNode = true;


    while (bLookingForNode && m_pxCurrentElement != NULL) {

        if (m_pxCurrentElement->HasVisitedHigherNode()) {


            --m_uNumNodes;
            m_pxCurrentElement = (m_uNumNodes > 0) ? &m_xNodeStack[m_uNumNodes - 1] : NULL;

        } else if (m_pxCurrentElement->HasVisitedNode()) {

            NodeType *pxHigherNode = m_pxCurrentElement->VisitHigherNode();


            if (pxHigherNode != NULL) {


                m_pxCurrentElement = &m_xNodeStack[m_uNumNodes];
                m_xNodeStack[m_uNumNodes++] = pxHigherNode;
            }
        }
        else if (m_pxCurrentElement->HasVisitedLowerNode()) {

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




// match: 0x012C49A0
template <class TCollection, class TData>
const Asura_ConstIterator_BinaryTree<TCollection, TData> &Asura_ConstIterator_BinaryTree<TCollection, TData>::operator++()
{
    Next();
    return *this;
}




// match: 0x012C48E0
template <class TCollection, class TData>
Asura_ConstIterator_BinaryTree<TCollection, TData> Asura_ConstIterator_BinaryTree<TCollection, TData>::operator++(int)
{
    THIS_CLASS xReturn(*this);
    ++(*this);
    return xReturn;
}



// match: 0x012C4A00
template <class TCollection, class TData>
bool Asura_ConstIterator_BinaryTree<TCollection, TData>::operator==(const Asura_ConstIterator_BinaryTree &xRHS) const
{
    if (m_pxCollection == xRHS.m_pxCollection) {

        if (m_pxCurrentElement == NULL) {

            return xRHS.m_pxCurrentElement == NULL;

        } else if (xRHS.m_pxCurrentElement == NULL) {

            return false;

        } else {

            return m_pxCurrentElement->GetNode() == xRHS.m_pxCurrentElement->GetNode();
        }

    } else {

        return false;
    }
}
// match: 0x012C4AC0
template <class TCollection, class TData>
bool Asura_ConstIterator_BinaryTree<TCollection, TData>::operator!=(const Asura_ConstIterator_BinaryTree &xRHS) const
{
    if (m_pxCollection == xRHS.m_pxCollection) {

        if (m_pxCurrentElement == NULL) {

            return xRHS.m_pxCurrentElement != NULL;

        } else if (xRHS.m_pxCurrentElement == NULL) {

            return true;

        } else {

            return m_pxCurrentElement->GetNode() != xRHS.m_pxCurrentElement->GetNode();
        }

    } else {

        return true;
    }
}










// match: 0x012C4E80
template <class TCollection, class TData>
const Asura_Iterator_BinaryTree<TCollection, TData> &Asura_Iterator_BinaryTree<TCollection, TData>::operator++()
{
    this->Next();
    return *this;
}




// match: 0x012C4DC0
template <class TCollection, class TData>
Asura_Iterator_BinaryTree<TCollection, TData> Asura_Iterator_BinaryTree<TCollection, TData>::operator++(int)
{
    THIS_CLASS xReturn(*this);
    ++(*this);
    return xReturn;
}
