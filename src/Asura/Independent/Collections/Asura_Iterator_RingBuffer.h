#pragma once

#include "Collections/Asura_CollectionHelper_Iteration.h"

template <typename T> class Asura_Collection_RingBuffer;

template <class TCollection>
class Asura_ConstIterator_RingBuffer {
    // guess: the collection's GetBegin and GetEnd reach the protected constructor
    friend class Asura_Collection_RingBuffer<typename TCollection::DataType>;
public:
    typedef Asura_ConstIterator_RingBuffer<TCollection> THIS_CLASS;
    typedef TCollection CollectionType;
    typedef typename CollectionType::DataType DataType;
    typedef typename CollectionType::DataType DataTypeWithConst;
    typedef Asura_IteratorTag_Forward CategoryType;

    Asura_ConstIterator_RingBuffer(const Asura_ConstIterator_RingBuffer<TCollection> &xOther);
protected:
    Asura_ConstIterator_RingBuffer(const CollectionType &xCollection, const unsigned int uInitialIndex);
private:
    Asura_ConstIterator_RingBuffer();
public:
    THIS_CLASS &operator=(const THIS_CLASS &xOther);
    bool operator==(const THIS_CLASS &xOther) const;
    bool operator!=(const THIS_CLASS &xOther) const;







































    // match: 0x01265850
    void Next() { ++m_uCurrent; }

    const CollectionType *GetCollection() const;
    const DataType *GetDataPointer() const;

    // match: 0x012658A0
    const DataType &GetData() const { return (*m_pxConstCollection)[m_uCurrent]; }
    // match: 0x012B2550
    bool IsIterating() const { return m_uCurrent < m_pxConstCollection->GetSize(); }
    bool IsDone() const;
    bool IsValid() const;
    bool IsInvalid() const;
protected:
    union {
        const CollectionType *m_pxConstCollection;
        CollectionType *m_pxCollection;
    };
    unsigned int m_uCurrent;
};












































template <class TCollection>
class Asura_Iterator_RingBuffer : public Asura_ConstIterator_RingBuffer<TCollection> {
    // guess: the collection's GetBegin and GetEnd reach the protected constructor
    friend class Asura_Collection_RingBuffer<typename TCollection::DataType>;
public:
    typedef Asura_Iterator_RingBuffer<TCollection> THIS_CLASS;
    typedef Asura_ConstIterator_RingBuffer<TCollection> PARENT;
    typedef TCollection CollectionType;
    typedef typename TCollection::DataType DataType;
    typedef const typename TCollection::DataType DataTypeWithConst;
protected:





    // match: 0x01293370
    Asura_Iterator_RingBuffer(const CollectionType &xCollection, const unsigned int uInitialIndex) : PARENT(xCollection, uInitialIndex) {}
private:
    Asura_Iterator_RingBuffer();
public:
    Asura_Iterator_RingBuffer(const Asura_Iterator_RingBuffer<TCollection> &);
    THIS_CLASS &operator=(const THIS_CLASS &xOther);
    bool operator==(const THIS_CLASS &) const;
    bool operator!=(const THIS_CLASS &) const;
    CollectionType *GetCollection();
    const CollectionType *GetCollection() const;
    DataType *GetDataPointer() const;
    DataType &GetData() const;
};







// match: 0x012B1DE0
template <class TCollection>
inline Asura_ConstIterator_RingBuffer<TCollection>::Asura_ConstIterator_RingBuffer(const CollectionType &xCollection, const unsigned int uInitialIndex)
    : m_pxConstCollection(&xCollection), m_uCurrent(uInitialIndex)
{
}




// match: 0x0128E830
template <class TCollection>
inline Asura_ConstIterator_RingBuffer<TCollection>::Asura_ConstIterator_RingBuffer(const Asura_ConstIterator_RingBuffer<TCollection> &xOther)
    : m_pxConstCollection(xOther.m_pxConstCollection), m_uCurrent(xOther.m_uCurrent)
{
}






















// match: 0x0128E890
template <class TCollection>
inline bool Asura_ConstIterator_RingBuffer<TCollection>::operator!=(const THIS_CLASS &xOther) const
{
    ASURA_ASSERT(xOther.m_pxCollection == m_pxCollection, "Comparing two iterators of different containers");

    return m_uCurrent != xOther.m_uCurrent;
}
