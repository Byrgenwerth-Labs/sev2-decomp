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
    // match: 0x00C92D40
    THIS_CLASS &operator=(const THIS_CLASS &xOther)
    {
        if (this != &xOther) {
            m_pxCollection = xOther.m_pxCollection;
            m_pxCurrentNode = xOther.m_pxCurrentNode;
        }
        return *this;
    }
    // match: 0x00C93870
    void Next() { m_pxCurrentNode = m_pxCurrentNode->GetNext(); }
    // match: 0x0179A530
    void Previous() { m_pxCurrentNode = m_pxCurrentNode->GetPrevious(); }
    const THIS_CLASS &operator++();
    THIS_CLASS operator++(int);
    const THIS_CLASS &operator--();
    THIS_CLASS operator--(int);
    // match: 0x00B69720
    const DataType &GetData() const { return m_pxCurrentNode->GetData(); }
    // match: 0x00C933E0
    const DataType *GetDataPointer() const { return m_pxCurrentNode->GetDataPointer(); }
    // match: 0x00C930A0
    bool IsIterating() const { return GetDataPointer() != NULL; }
    // match: 0x00C98200
    bool IsDone() const { return !GetDataPointer(); }
    bool IsValid() const;
    bool IsInvalid() const;
    // match: 0x00C93100
    Node *GetCurrentNode() { return m_pxCurrentNode; }
    bool operator==(const THIS_CLASS &) const;
    // match: 0x00C938D0
    bool operator!=(const THIS_CLASS &xRHS) const { return m_pxCollection != xRHS.m_pxCollection || m_pxCurrentNode != xRHS.m_pxCurrentNode; }
protected:
    Asura_ConstIterator_List(const bool, const CollectionType &);
    Asura_ConstIterator_List(const bool, const CollectionType &, const bool);
    // match: 0x00C936D0
    Asura_ConstIterator_List(const CollectionType &xCollection, Node &xInitialNode) : m_pxCollection(&xCollection), m_pxCurrentNode(&xInitialNode) {}
    const CollectionType *m_pxCollection;
    Node *m_pxCurrentNode;
private:
    Asura_ConstIterator_List();
};










// match: 0x00CB1B20
inline const Asura_FunctionSequencerT<void>::FunctionNode<void> &Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > >::GetData() const { return m_pxCurrentNode->GetData(); }

// match: 0x00CB22E0
inline bool Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > >::IsIterating() const { return GetDataPointer() != NULL; }
// match: 0x00CB2290
inline bool Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > >::IsValid() const { return IsIterating(); }


// match: 0x00CB3C90
inline Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > *Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > >::GetCurrentNode() { return m_pxCurrentNode; }




















































// match: 0x00CB3110
inline Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > &Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > >::operator=(const Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > &xOther)
{
    Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > >::operator=(xOther);
    return *this;
}







// match: 0x00CB2440
inline Asura_FunctionSequencerT<void>::FunctionNode<void> &Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > >::GetData() const { return m_pxCurrentNode->GetData(); }




// match: 0x00CB3CD0
inline Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > >::Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > >(const bool bValid, Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> > &xCollection)
    : Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > >(bValid, xCollection)
{ }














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
    // match: 0x00C92780
    THIS_CLASS &operator=(const THIS_CLASS &xOther)
    {
        PARENT::operator=(xOther);
        return *this;
    }
    THIS_CLASS operator++(int);
    const THIS_CLASS &operator++();
    THIS_CLASS operator--(int);
    const THIS_CLASS &operator--();
    // match: 0x00C92F80
    DataType &GetData() const { return this->m_pxCurrentNode->GetData(); }
    DataType *GetDataPointer() const;
protected:
    // match: 0x00C93040
    Asura_Iterator_List(CollectionType &xCollection, Node &xInitialNode) : PARENT(xCollection, xInitialNode) {}
    Asura_Iterator_List(const bool, CollectionType &, const bool);
    // match: 0x00C92FE0
    Asura_Iterator_List(const bool bValid, CollectionType &xCollection) : PARENT(bValid, xCollection) {}

private:
    Asura_Iterator_List();
};









// match: 0x00CB3840
inline Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > &Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > >::operator=(const Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > &xOther)
{
    if (&m_pxCollection != &xOther) {

        m_pxCollection = xOther.m_pxCollection;
        m_pxCurrentNode = xOther.m_pxCurrentNode;
    }

    return *this;
}




// match: 0x00CB1F30
inline void Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > >::Next()
{
    m_pxCurrentNode = m_pxCurrentNode->GetNext();
}
