#pragma once

#include "Collections/Asura_CollectionHelper_Iteration.h"

// guess: C, T and Node denote the collection, data and node types in the PDB instantiations.
template<class C, class T, class Node> class Asura_Iterator_List;

template<class C, class T, class Node>
class Asura_ConstIterator_List {
public:
    typedef Asura_ConstIterator_List<C, T, Node> THIS_CLASS;
    typedef C CollectionType;
    typedef T DataType;
    typedef Asura_IteratorTag_Bidirectional CategoryType;

    Asura_ConstIterator_List(const THIS_CLASS &);
    THIS_CLASS &operator=(const THIS_CLASS &);
    void Next();
    void Previous();
    const THIS_CLASS &operator++();
    THIS_CLASS operator++(int);
    const THIS_CLASS &operator--();
    THIS_CLASS operator--(int);
    const DataType &GetData() const;
    const DataType *GetDataPointer() const;
    bool IsIterating() const;
    bool IsDone() const;
    bool IsValid() const;
    bool IsInvalid() const;
    Node *GetCurrentNode();
    bool operator==(const THIS_CLASS &) const;
    bool operator!=(const THIS_CLASS &) const;

protected:
    Asura_ConstIterator_List(const bool, const CollectionType &);
    Asura_ConstIterator_List(const bool, const CollectionType &, const bool);
    Asura_ConstIterator_List(const CollectionType &, Node &);
    const CollectionType *m_pxCollection;
    Node *m_pxCurrentNode;

private:
    Asura_ConstIterator_List();
};
