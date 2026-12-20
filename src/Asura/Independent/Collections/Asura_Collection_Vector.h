#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_CollectionHelper_Iteration.h"

class Asura_CollectionHelper_Allocation;
template <typename T> class Asura_ConstIterator_RandomAccess;
template <typename T> class Asura_Iterator_RandomAccess;

// pdbx: class template (89 instances in PDB); trait-varying methods omitted
template <typename T>
class Asura_Collection_Vector : public Asura_Collection {
public:
    typedef Asura_Collection_Vector<T> THIS_CLASS;
    typedef Asura_Collection PARENT;
    typedef T DataType;
    typedef T SerialisationDataType;
    typedef Asura_CollectionTag_UnsortedData CategoryType;
    typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<T> > Iterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T> > ConstIterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T> > SaveIterator;
    Asura_Collection_Vector(Asura_CollectionHelper_Allocation *);
    Asura_Collection_Vector(const unsigned int, Asura_CollectionHelper_Allocation *);
    Asura_Collection_Vector(const Asura_Collection_Vector<T> &);
    ~Asura_Collection_Vector();
    Asura_Collection_Vector<T> &operator=(const Asura_Collection_Vector<T> &);
    bool operator==(const Asura_Collection_Vector<T> &) const;
    bool Reserve(const unsigned int);
    void Release();
    void Clear();
    bool PopBack();
    bool PopFront();
    bool Erase(Asura_Iterator_RandomAccess<Asura_Collection_Vector<T> > &);
    bool EraseIndex(const unsigned int);
    T *GetBack();
    const T *GetBack() const;
    T *GetFront();
    const T *GetFront() const;
    T &operator[](const unsigned int);
    const T &operator[](const unsigned int) const;
    bool IsIndexValid(const unsigned int) const;
    unsigned int GetSize() const;
    unsigned int GetCapacity() const;
    bool IsEmpty() const;
    bool IsFull() const;
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<T> > GetBegin();
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T> > GetBegin() const;
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<T> > GetEnd();
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T> > GetEnd() const;
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<T> > BeginIteration();
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T> > BeginIteration() const;
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T> > BeginSaveIteration() const;
private:
    /* 0x0004 */ unsigned int m_uCapacity;
    /* 0x0008 */ unsigned int m_uSize;
    /* 0x000C */ T *m_pxData;
    T *Allocate(const unsigned int);
    void Deallocate(T *&);
    T *GetPointerToBegin();
    const T *GetPointerToBegin() const;
    T *GetPointerToEnd();
    const T *GetPointerToEnd() const;
    static T *ElementDestructor(T *, const unsigned int);
    // pdbx: omitted 15 method(s) with varying/trait-dependent signatures
};

// guess: Asura_IteratorTag_RandomAccess: read by 14 modules; narrowest common header (826 readers)
// pdbx: 0x31AD, 1 bytes
struct Asura_IteratorTag_RandomAccess : public Asura_IteratorTag_Bidirectional {
};
