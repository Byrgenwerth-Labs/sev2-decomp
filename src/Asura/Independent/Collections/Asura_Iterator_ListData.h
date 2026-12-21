#pragma once

#include "Collections/Asura_CollectionHelper_Iteration.h"

// guess: C, T and Node denote the collection, data and node types in the PDB instantiations.
template<class C, class T, class Node> class Asura_Iterator_List;

template<class C, class T, class Node>
class Asura_ConstIterator_List {
public:
    typedef Asura_ConstIterator_List<C, T, Node> THIS_CLASS;
    friend class Asura_CollectionIterator_Factory<THIS_CLASS>;
    typedef C CollectionType;
    typedef T DataType;
    typedef Asura_IteratorTag_Bidirectional CategoryType;
    // match: 0x00C93810
    Asura_ConstIterator_List(const THIS_CLASS &xOther)
        : m_pxCollection(xOther.m_pxCollection), m_pxCurrentNode(xOther.m_pxCurrentNode) {}
    THIS_CLASS &operator=(const THIS_CLASS &xOther)
    {
        if (this != &xOther) {
            m_pxCollection = xOther.m_pxCollection;
            m_pxCurrentNode = xOther.m_pxCurrentNode;
        }
        return *this;
    }
    void Next() { m_pxCurrentNode = m_pxCurrentNode->GetNext(); }
    void Previous() { m_pxCurrentNode = m_pxCurrentNode->GetPrevious(); }
    const THIS_CLASS &operator++();
    THIS_CLASS operator++(int);
    const THIS_CLASS &operator--();
    THIS_CLASS operator--(int);
    const DataType &GetData() const { return m_pxCurrentNode->GetData(); }
    const DataType *GetDataPointer() const { return m_pxCurrentNode->GetDataPointer(); }
    bool IsIterating() const { return GetDataPointer() != NULL; }
    bool IsDone() const { return !GetDataPointer(); }
    bool IsValid() const;
    bool IsInvalid() const;
    Node *GetCurrentNode() { return m_pxCurrentNode; }
    bool operator==(const THIS_CLASS &) const;
    // match: 0x00C938D0
    bool operator!=(const THIS_CLASS &xRHS) const { return m_pxCollection != xRHS.m_pxCollection || m_pxCurrentNode != xRHS.m_pxCurrentNode; }
protected:
    Asura_ConstIterator_List(const bool, const CollectionType &);
    Asura_ConstIterator_List(const bool, const CollectionType &, const bool);
    // match: 0x00C936D0
    Asura_ConstIterator_List(const CollectionType &xCollection, Node &xNode) : m_pxCollection(&xCollection), m_pxCurrentNode(&xNode) {}
    const CollectionType *m_pxCollection;
    Node *m_pxCurrentNode;
private:
    Asura_ConstIterator_List();
};
























































































































// match: 0x00C93720
template<class C, class T, class Node>
Asura_ConstIterator_List<C, T, Node>::Asura_ConstIterator_List(const bool bValid, const CollectionType &xCollection)
    : m_pxCollection(&xCollection), m_pxCurrentNode(xCollection.GetFrontSentinel()->GetNext())
{
}

template<class C, class T, class Node>
class Asura_Iterator_List : public Asura_ConstIterator_List<C, T, Node> {
public:
    typedef Asura_Iterator_List<C, T, Node> THIS_CLASS;
    typedef Asura_ConstIterator_List<C, T, Node> PARENT;
    friend class Asura_CollectionIterator_Factory<THIS_CLASS>;
    typedef C CollectionType;
    typedef T DataType;
    typedef Asura_IteratorTag_Bidirectional CategoryType;
    // match: 0x00C92F20
    Asura_Iterator_List(const THIS_CLASS &xOther) : PARENT(xOther) {}
    THIS_CLASS &operator=(const THIS_CLASS &xOther)
    {
        PARENT::operator=(xOther);
        return *this;
    }
    THIS_CLASS operator++(int);
    const THIS_CLASS &operator++();
    THIS_CLASS operator--(int);
    const THIS_CLASS &operator--();
    DataType &GetData() const { return this->m_pxCurrentNode->GetData(); }
    DataType *GetDataPointer() const;

protected:
    Asura_Iterator_List(CollectionType &xCollection, Node &xNode) : PARENT(xCollection, xNode) {}
    Asura_Iterator_List(const bool, CollectionType &, const bool);
    Asura_Iterator_List(const bool bValid, CollectionType &xCollection) : PARENT(bValid, xCollection) {}

private:
    Asura_Iterator_List();
};
