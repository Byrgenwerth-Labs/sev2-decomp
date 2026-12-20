#pragma once

#include "Collections/Asura_CollectionHelper_Iteration.h"

template <class CollectionType>
class Asura_Iterator_RandomAccess;

template <class CollectionType>
class Asura_ConstIterator_RandomAccess {
    friend class Asura_CollectionIterator_Factory<Asura_ConstIterator_RandomAccess<CollectionType> >;
public:
    typedef Asura_ConstIterator_RandomAccess<CollectionType> THIS_CLASS;
    typedef typename CollectionType::DataType DataType;

    bool operator==(const THIS_CLASS &) const;
    bool operator!=(const THIS_CLASS &) const;
    void Next();
    void Previous();
    const CollectionType *GetCollection() const;
    const DataType *GetDataPointer() const;
    const DataType &GetData() const;
    bool IsIterating() const;
    bool IsDone() const;
    bool IsValid() const;
    bool IsInvalid() const;

protected:
    Asura_ConstIterator_RandomAccess(const bool bValid, const CollectionType &xCollection);
    Asura_ConstIterator_RandomAccess(const CollectionType &xCollection, const DataType &xInitialData);
    void Increment(const unsigned int uOffset);

    union {
        const CollectionType *m_pxConstCollection;
        CollectionType *m_pxCollection;
    };
    unsigned int m_uCurrent;
};















































// match: 0x01211710
template <class CollectionType>
inline void Asura_ConstIterator_RandomAccess<CollectionType>::Next()
{ Increment(1); }




// match: 0x01211770
template <class CollectionType>
inline const typename Asura_ConstIterator_RandomAccess<CollectionType>::DataType &Asura_ConstIterator_RandomAccess<CollectionType>::GetData() const
{ return m_pxConstCollection->operator[](m_uCurrent); }
// match: 0x012117D0
template <class CollectionType>
inline bool Asura_ConstIterator_RandomAccess<CollectionType>::IsIterating() const
{ return m_uCurrent < m_pxConstCollection->GetSize(); }
// match: 0x00D4F190
template <class CollectionType>
inline bool Asura_ConstIterator_RandomAccess<CollectionType>::IsDone() const
{ return !IsIterating(); }










































































template <class CollectionType>
class Asura_Iterator_RandomAccess : public Asura_ConstIterator_RandomAccess<CollectionType> {
    friend class Asura_CollectionIterator_Factory<Asura_Iterator_RandomAccess<CollectionType> >;
public:
    typedef Asura_Iterator_RandomAccess<CollectionType> THIS_CLASS;
    typedef Asura_ConstIterator_RandomAccess<CollectionType> PARENT;
    typedef typename CollectionType::DataType DataType;

    // match: 0x00D4F2E0
    DataType *GetDataPointer() const { return this->m_pxCollection->GetPointerToBegin() + this->m_uCurrent; }
    // match: 0x00D4F0E0
    DataType &GetData() const { return *GetDataPointer(); }

protected:
    // match: 0x00D4FB70
    Asura_Iterator_RandomAccess(const bool bValid, CollectionType &xCollection)
        : PARENT(bValid, xCollection) {}
    // match: 0x00D4FBD0
    Asura_Iterator_RandomAccess(CollectionType &xCollection, DataType &xInitialData)
        : PARENT(xCollection, xInitialData) {}
};












// match: 0x01211C70
template <class CollectionType>
Asura_ConstIterator_RandomAccess<CollectionType>::Asura_ConstIterator_RandomAccess(const bool bValid, const CollectionType &xCollection)
    : m_pxConstCollection(&xCollection), m_uCurrent(bValid ? 0 : xCollection.GetCapacity())
{
}



// match: 0x01211B00
template <class CollectionType>
Asura_ConstIterator_RandomAccess<CollectionType>::Asura_ConstIterator_RandomAccess(const CollectionType &xCollection, const DataType &xInitialData)
    : m_pxConstCollection(&xCollection), m_uCurrent(0)
{
    unsigned int uOffset = static_cast<unsigned int>(&xInitialData - xCollection.GetPointerToBegin());
    ASURA_ASSERT(uOffset <= static_cast< size_t >( xCollection.GetSize() ), "Iterator position out of bounds");

    uOffset = Asura_Maths::ClampToRange<unsigned int>(uOffset, 0, xCollection.GetSize());

    m_uCurrent = uOffset;
}












































































// match: 0x01211910
template <class CollectionType>
inline void Asura_ConstIterator_RandomAccess<CollectionType>::Increment(const unsigned int uOffset)
{
    m_uCurrent += uOffset;
}
