#pragma once

#include "Collections/Asura_CollectionHelper_Iteration.h"
#include "Core/Asura_Maths.h"

template <class CollectionType>
class Asura_Iterator_RandomAccess;

template <class CollectionType>
class Asura_ConstIterator_RandomAccess {
    friend class Asura_CollectionIterator_Factory<Asura_ConstIterator_RandomAccess<CollectionType> >;
public:
    typedef Asura_ConstIterator_RandomAccess<CollectionType> THIS_CLASS;
    typedef typename CollectionType::DataType DataType;

    Asura_ConstIterator_RandomAccess(const Asura_ConstIterator_RandomAccess<CollectionType> &xOther);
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















































// match: 0x00D228B0
template <class CollectionType>
inline void Asura_ConstIterator_RandomAccess<CollectionType>::Next() { Increment(1u); }




// match: 0x00D22910
template <class CollectionType>
inline const typename CollectionType::DataType &Asura_ConstIterator_RandomAccess<CollectionType>::GetData() const { return (*m_pxConstCollection)[m_uCurrent]; }
// match: 0x00D22970
template <class CollectionType>
inline bool Asura_ConstIterator_RandomAccess<CollectionType>::IsIterating() const { return m_uCurrent < m_pxConstCollection->GetSize(); }
// match: 0x00D229D0
template <class CollectionType>
inline bool Asura_ConstIterator_RandomAccess<CollectionType>::IsDone() const { return !IsIterating(); }
















































































template <class TCollection>
class Asura_Iterator_RandomAccess : public Asura_ConstIterator_RandomAccess<TCollection> {
    friend class Asura_CollectionIterator_Factory<Asura_Iterator_RandomAccess<TCollection> >;
public:
    typedef Asura_Iterator_RandomAccess<TCollection> THIS_CLASS;
    typedef Asura_ConstIterator_RandomAccess<TCollection> PARENT;
    typedef TCollection CollectionType;
    typedef typename TCollection::DataType DataType;

    // match: 0x00D02160
    Asura_Iterator_RandomAccess(const Asura_Iterator_RandomAccess<TCollection> &xOther) : PARENT(xOther) {}
    // match: 0x00D22E30
    DataType *GetDataPointer() const { return this->m_pxCollection->GetPointerToBegin() + this->m_uCurrent; }
    // match: 0x00D22A30
    DataType &GetData() const { return *GetDataPointer(); }

protected:
    // match: 0x00D25BF0
    Asura_Iterator_RandomAccess(const bool bValid, TCollection &xCollection) : PARENT(bValid, xCollection) {}
    // match: 0x00D25C50
    Asura_Iterator_RandomAccess(TCollection &xCollection, DataType &xInitialData) : PARENT(xCollection, xInitialData) {}
};








// match: 0x00D26FB0
template <class CollectionType>
inline Asura_ConstIterator_RandomAccess<CollectionType>::Asura_ConstIterator_RandomAccess(const bool bValid, const CollectionType &xCollection)
    : m_pxConstCollection(&xCollection), m_uCurrent(bValid ? 0u : xCollection.GetCapacity())
{
}

// match: 0x00D26E40
template <class CollectionType>
inline Asura_ConstIterator_RandomAccess<CollectionType>::Asura_ConstIterator_RandomAccess(const CollectionType &xCollection, const DataType &xInitialData)
    : m_pxConstCollection(&xCollection), m_uCurrent(0u)
{
    unsigned int uOffset = static_cast<unsigned int>(&xInitialData - xCollection.GetPointerToBegin());
    // line 227:
    ASURA_ASSERT(uOffset <= static_cast< size_t >( xCollection.GetSize() ), "Iterator position out of bounds");

    uOffset = Asura_Maths::ClampToRange<unsigned int>(uOffset, 0u, xCollection.GetSize());

    m_uCurrent = uOffset;
}







// match: 0x00D24160
template <class CollectionType>
inline Asura_ConstIterator_RandomAccess<CollectionType>::Asura_ConstIterator_RandomAccess(const Asura_ConstIterator_RandomAccess<CollectionType> &xOther)
    : m_pxConstCollection(xOther.m_pxConstCollection), m_uCurrent(xOther.m_uCurrent)
{
}


































































// match: 0x00D241C0
template <class CollectionType>
inline void Asura_ConstIterator_RandomAccess<CollectionType>::Increment(const unsigned int uOffset)
{
    m_uCurrent += uOffset;
}
