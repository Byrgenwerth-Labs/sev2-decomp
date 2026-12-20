#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_Iterator_RandomAccessData.h"

template <class T>
struct Asura_Collection_Param {
    typedef const T &Type;
};

template <>
struct Asura_Collection_Param<int> {
    typedef const int Type;
};

template <>
struct Asura_Collection_Param<unsigned int> {
    typedef const unsigned int Type;
};

template <class T>
struct Asura_Collection_Param<T *> {
    typedef T *const Type;
};

template <class T>
class Asura_Collection_Vector : public Asura_Collection {
public:
    typedef Asura_Collection_Vector<T> THIS_CLASS;
    typedef Asura_Collection PARENT;
    typedef T DataType;
    typedef T SerialisationDataType;
    typedef Asura_Iterator_RandomAccess<THIS_CLASS> Iterator;
    typedef Asura_ConstIterator_RandomAccess<THIS_CLASS> ConstIterator;
    typedef Asura_ConstIterator_RandomAccess<THIS_CLASS> SaveIterator;

    Asura_Collection_Vector(const Asura_Collection_Vector<T> &);
    Asura_Collection_Vector(const unsigned int, Asura_CollectionHelper_Allocation * = 0);
    Asura_Collection_Vector(Asura_CollectionHelper_Allocation * = 0);
    ~Asura_Collection_Vector();
    Asura_Collection_Vector<T> &operator=(const Asura_Collection_Vector<T> &);
    bool operator==(const Asura_Collection_Vector<T> &) const;

    bool Reserve(const unsigned int);
    void Release();
    bool PushBack(typename Asura_Collection_Param<T>::Type);
    bool PushFront(typename Asura_Collection_Param<T>::Type);
    bool Insert(typename Asura_Collection_Param<T>::Type);
    void Clear();
    bool PopBack();
    bool PopFront();
    const T *GetBack() const;
    T *GetBack();
    const T *GetFront() const;
    T *GetFront();
    const T &operator[](const unsigned int) const;
    T &operator[](const unsigned int);
    bool IsIndexValid(const unsigned int) const;
    bool Contains(typename Asura_Collection_Param<T>::Type) const;
    unsigned int GetSize() const;
    unsigned int GetCapacity() const;
    bool IsEmpty() const;
    bool IsFull() const;
    ConstIterator BeginIteration() const;
    Iterator BeginIteration();
    ConstIterator GetBegin() const;
    Iterator GetBegin();
    ConstIterator GetEnd() const;
    Iterator GetEnd();

private:
    unsigned int m_uCapacity;
    unsigned int m_uSize;
    T *m_pxData;
};
