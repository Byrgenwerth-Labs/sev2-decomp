#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_Iterator_RandomAccessData.h"

template <class T>
class Asura_Collection_Vector : public Asura_Collection {
    friend class Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T> >;
    friend class Asura_Iterator_RandomAccess<Asura_Collection_Vector<T> >;
public:
    typedef Asura_Collection_Vector<T> THIS_CLASS;
    typedef Asura_Collection PARENT;
    typedef T DataType;
    typedef T SerialisationDataType;
    typedef Asura_Iterator_RandomAccess<THIS_CLASS> Iterator;
    typedef Asura_ConstIterator_RandomAccess<THIS_CLASS> ConstIterator;
    typedef Asura_ConstIterator_RandomAccess<THIS_CLASS> SaveIterator;

    Asura_Collection_Vector(const Asura_Collection_Vector<T> &xOther);
    Asura_Collection_Vector(const unsigned int, Asura_CollectionHelper_Allocation * = 0);
    Asura_Collection_Vector(Asura_CollectionHelper_Allocation *pxAllocator = 0);
    ~Asura_Collection_Vector();
    Asura_Collection_Vector<T> &operator=(const Asura_Collection_Vector<T> &xOther);
    bool operator==(const Asura_Collection_Vector<T> &) const;

    bool Reserve(const unsigned int);
    void Release();
    bool PushBack(const T &);
    bool PushFront(const T);
    void Clear();
    bool PopBack();
    bool PopFront();
    const T &operator[](const unsigned int uIndex) const;
    T &operator[](const unsigned int);
    bool IsIndexValid(const unsigned int uIndex) const;
    unsigned int GetSize() const;
    unsigned int GetCapacity() const;
    bool IsEmpty() const;
    bool IsFull() const;
    ConstIterator GetBegin() const;
    Iterator GetBegin();
    ConstIterator GetEnd() const;
    Iterator GetEnd();

private:
    const T *GetPointerToBegin() const;
    void Deallocate(T *&pxDataArray);

    unsigned int m_uCapacity;
    unsigned int m_uSize;
    T *m_pxData;
};















































































































// match: 0x01210640
template <class T>
inline const T &Asura_Collection_Vector<T>::operator[](const unsigned int uIndex) const
{ ASURA_ASSERT(IsIndexValid(uIndex), "Index out of range"); return m_pxData[uIndex]; }











// match: 0x01210A10
template <class T>
inline bool Asura_Collection_Vector<T>::IsIndexValid(const unsigned int uIndex) const
{ return uIndex < m_uSize; }



// match: 0x012116D0
template <class T>
inline unsigned int Asura_Collection_Vector<T>::GetCapacity() const
{ return m_uCapacity; }















































// match: 0x01211A40
template <class T>
inline const T *Asura_Collection_Vector<T>::GetPointerToBegin() const
{ return m_pxData; }


















// match: 0x01211410
template <class T>
Asura_Collection_Vector<T>::Asura_Collection_Vector(Asura_CollectionHelper_Allocation *pxAllocator)
    : PARENT(pxAllocator), m_uCapacity(0), m_uSize(0), m_pxData(NULL)
{
}


























// match: 0x012112F0
template <class T>
Asura_Collection_Vector<T>::Asura_Collection_Vector(const Asura_Collection_Vector<T> &xOther)
    : PARENT(xOther), m_uCapacity(0), m_uSize(0), m_pxData(NULL)
{
    Reserve(xOther.GetCapacity());
    for (ConstIterator xIterator = xOther.GetBegin(); xIterator.IsIterating(); xIterator.Next()) {
        PushBack(xIterator.GetData());
    }
}






// match: 0x01211490
template <class T>
Asura_Collection_Vector<T>::~Asura_Collection_Vector()
{
    Release();
}




// match: 0x012114F0
template <class T>
Asura_Collection_Vector<T> &Asura_Collection_Vector<T>::operator=(const Asura_Collection_Vector<T> &xOther)
{
    if (this != &xOther) {
        Clear();
        Reserve(xOther.GetCapacity());
        for (ConstIterator xIterator = xOther.GetBegin(); xIterator.IsIterating(); xIterator.Next()) {
            PushBack(xIterator.GetData());
        }
    }
    return *this;
}












































































// match: 0x01211830
template <class T>
void Asura_Collection_Vector<T>::Release()
{
    Clear();
    Deallocate(m_pxData);
    m_uCapacity = 0;
}


















// match: 0x012118A0
template <class T>
typename Asura_Collection_Vector<T>::ConstIterator Asura_Collection_Vector<T>::GetBegin() const
{
    return Asura_CollectionIterator_Factory<ConstIterator>::Create(*this, GetPointerToBegin());
}
