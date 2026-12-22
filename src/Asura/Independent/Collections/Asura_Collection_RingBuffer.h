#pragma once

#include "Collections/Asura_Collection.h"

class Asura_CollectionHelper_Allocation;
struct Asura_CollectionTag_UnsortedData;
template <typename T> class Asura_ConstIterator_RingBuffer;
template <typename T> class Asura_Iterator_RingBuffer;

// pdbx: class template (2 instances in PDB); trait-varying methods omitted
template <typename T>
class Asura_Collection_RingBuffer : public Asura_Collection {
public:
    typedef Asura_Collection PARENT;
    typedef Asura_Collection_RingBuffer<T> THIS_CLASS;
    typedef T DataType;
    typedef Asura_CollectionTag_UnsortedData CategoryType;
    typedef Asura_Iterator_RingBuffer<Asura_Collection_RingBuffer<T> > Iterator;
    typedef Asura_ConstIterator_RingBuffer<Asura_Collection_RingBuffer<T> > ConstIterator;
    typedef Asura_ConstIterator_RingBuffer<Asura_Collection_RingBuffer<T> > SaveIterator;
    Asura_Collection_RingBuffer(Asura_CollectionHelper_Allocation *);
    Asura_Collection_RingBuffer(const unsigned int, Asura_CollectionHelper_Allocation *);
    Asura_Collection_RingBuffer(const Asura_Collection_RingBuffer<T> &);
    ~Asura_Collection_RingBuffer();
    Asura_Collection_RingBuffer<T> &operator=(const Asura_Collection_RingBuffer<T> &);
    bool Reserve(const unsigned int);
    void Release();
    void Clear();
    bool PopBack();
    bool PopFront();
    T *GetBack();
    const T *GetBack() const;
    T *GetFront();
    const T *GetFront() const;
    T &operator[](const unsigned int);
    const T &operator[](const unsigned int) const;
    unsigned int GetSize() const;
    unsigned int GetCapacity() const;
    bool IsEmpty() const;
    bool IsFull() const;
    bool IsIndexValid(const unsigned int) const;
    Asura_Iterator_RingBuffer<Asura_Collection_RingBuffer<T> > GetBegin();
    Asura_ConstIterator_RingBuffer<Asura_Collection_RingBuffer<T> > GetBegin() const;
    Asura_Iterator_RingBuffer<Asura_Collection_RingBuffer<T> > GetEnd();
    Asura_ConstIterator_RingBuffer<Asura_Collection_RingBuffer<T> > GetEnd() const;
    Asura_Iterator_RingBuffer<Asura_Collection_RingBuffer<T> > BeginIteration();
    Asura_ConstIterator_RingBuffer<Asura_Collection_RingBuffer<T> > BeginIteration() const;
    Asura_ConstIterator_RingBuffer<Asura_Collection_RingBuffer<T> > BeginSaveIteration() const;
private:
    /* 0x0004 */ T *m_pxData;
    /* 0x0008 */ unsigned int m_uCapacity;
    /* 0x000C */ unsigned int m_uSize;
    /* 0x0010 */ unsigned int m_uFront;
    /* 0x0014 */ unsigned int m_uBack;
    void Increment(unsigned int &) const;
    void Decrement(unsigned int &) const;
    void *AllocBuffer(const unsigned int);
    void DeallocBuffer(T *&, const unsigned int);
    void ElementDestruct(T *);
    // pdbx: omitted 6 method(s) with varying/trait-dependent signatures
};
