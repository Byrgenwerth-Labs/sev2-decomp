#pragma once

struct Asura_CollectionTag_UnsortedData;
template <typename T> class Asura_ConstIterator_RandomAccess;
template <typename T> class Asura_Iterator_RandomAccess;

// pdbx: class template (8 instances in PDB); trait-varying methods omitted
template <typename T1, int N1>
class Asura_Collection_ArrayWrapper {
public:
    typedef Asura_Collection_ArrayWrapper<T1, N1> THIS_CLASS;
    typedef T1 DataType;
    typedef T1 SerialisationDataType;
    typedef Asura_CollectionTag_UnsortedData CategoryType;
    typedef Asura_Iterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> > Iterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> > ConstIterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> > SaveIterator;
    Asura_Collection_ArrayWrapper();
    Asura_Collection_ArrayWrapper(const Asura_Collection_ArrayWrapper<T1, N1> &);
    ~Asura_Collection_ArrayWrapper();
    Asura_Collection_ArrayWrapper<T1, N1> &operator=(const Asura_Collection_ArrayWrapper<T1, N1> &);
    T1 *GetBack();
    const T1 *GetBack() const;
    T1 *GetFront();
    const T1 *GetFront() const;
    T1 &operator[](const unsigned int);
    const T1 &operator[](const unsigned int) const;
    bool IsIndexValid(const int) const;
    unsigned int GetSize() const;
    unsigned int GetCapacity() const;
    bool IsEmpty() const;
    bool IsFull() const;
    Asura_Iterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> > BeginIteration();
    Asura_ConstIterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> > BeginIteration() const;
    Asura_ConstIterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> > BeginSaveIteration() const;
    Asura_Iterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> > GetBegin();
    Asura_ConstIterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> > GetBegin() const;
    Asura_Iterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> > GetEnd();
    Asura_ConstIterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> > GetEnd() const;
private:
    /* 0x0000 */ T1 m_xData[N1];
    T1 *GetPointerToBegin();
    const T1 *GetPointerToBegin() const;
    T1 *GetPointerToEnd();
    const T1 *GetPointerToEnd() const;
    // pdbx: omitted 4 method(s) with varying/trait-dependent signatures
};
