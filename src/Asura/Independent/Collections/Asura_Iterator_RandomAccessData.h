#pragma once

#include "Collections/Asura_CollectionHelper_Iteration.h"
#include "Core/Asura_Maths.h"

template <class CollectionType>
class Asura_Iterator_RandomAccess;

template <class TCollection>
class Asura_ConstIterator_RandomAccess {
    friend class Asura_CollectionIterator_Factory<Asura_ConstIterator_RandomAccess<TCollection> >;
public:
    typedef Asura_ConstIterator_RandomAccess<TCollection> THIS_CLASS;
    typedef TCollection CollectionType;
    typedef typename CollectionType::DataType DataType;
    typedef typename CollectionType::DataType DataTypeWithConst;
    typedef Asura_IteratorTag_RandomAccess CategoryType;

    Asura_ConstIterator_RandomAccess(const Asura_ConstIterator_RandomAccess<TCollection> &xOther);
protected:
    Asura_ConstIterator_RandomAccess(const bool bValid, const CollectionType &xCollection);
    Asura_ConstIterator_RandomAccess(const CollectionType &xCollection, const DataType &xInitialData);
private:
    Asura_ConstIterator_RandomAccess();
public:
    THIS_CLASS &operator=(const THIS_CLASS &xOther);




































    // match: 0x012936B0
    bool operator==(const THIS_CLASS &xOther) const { return m_pxConstCollection == xOther.m_pxConstCollection && m_uCurrent == xOther.m_uCurrent; }
    // match: 0x012B2BF0
    bool operator!=(const THIS_CLASS &xOther) const { return m_pxConstCollection != xOther.m_pxConstCollection || m_uCurrent != xOther.m_uCurrent; }
    int operator-(const THIS_CLASS &xOther) const;


    // match: 0x012B2950
    const THIS_CLASS &operator+=(const unsigned int uOffset) { Increment(uOffset); return *this; }
    // match: 0x012B29B0
    const THIS_CLASS &operator-=(const unsigned int uOffset) { Decrement(uOffset); return *this; }
    // match: 0x00C19600
    THIS_CLASS operator+(const unsigned int uOffset) const { THIS_CLASS xResult(*this); xResult.Increment(uOffset); return xResult; }
    // match: 0x012B2AD0
    THIS_CLASS operator-(const unsigned int uOffset) const { THIS_CLASS xResult(*this); xResult.Decrement(uOffset); return xResult; }
    const THIS_CLASS &operator++();
    THIS_CLASS operator++(int);
    const THIS_CLASS &operator--();
    THIS_CLASS operator--(int);




    // match: 0x00D228B0
    void Next() { Increment(1u); }
    // match: 0x010F2D30
    void Previous() { Decrement(1u); }
    const CollectionType *GetCollection() const;
    const DataType *GetDataPointer() const;

    // match: 0x00D22910
    const DataType &GetData() const { return (*m_pxConstCollection)[m_uCurrent]; }
    // match: 0x00D22970
    bool IsIterating() const { return m_uCurrent < m_pxConstCollection->GetSize(); }
    // match: 0x00D229D0
    bool IsDone() const { return !IsIterating(); }
    // match: 0x00D04510
    bool IsValid() const { return IsIterating(); }
    // match: 0x00D13610
    bool IsInvalid() const { return !IsIterating(); }
protected:
    union {
        const CollectionType *m_pxConstCollection;
        CollectionType *m_pxCollection;
    };
    unsigned int m_uCurrent;
    void Increment(const unsigned int uOffset);
    void Decrement(const unsigned int uOffset);
};



















template <class TCollection>
class Asura_Iterator_RandomAccess : public Asura_ConstIterator_RandomAccess<TCollection> {
    friend class Asura_CollectionIterator_Factory<Asura_Iterator_RandomAccess<TCollection> >;
public:
    typedef Asura_Iterator_RandomAccess<TCollection> THIS_CLASS;
    typedef Asura_ConstIterator_RandomAccess<TCollection> PARENT;
    typedef TCollection CollectionType;
    typedef typename TCollection::DataType DataType;
    typedef const DataType DataTypeWithConst;














    // match: 0x00D02160
    Asura_Iterator_RandomAccess(const Asura_Iterator_RandomAccess<TCollection> &xOther) : PARENT(xOther) {}
    THIS_CLASS &operator=(const THIS_CLASS &xOther);



    // match: 0x00D044B0
    int operator-(const THIS_CLASS &xOther) const { return PARENT::operator-(xOther); }

    // match: 0x012B2710
    const THIS_CLASS &operator+=(const unsigned int uOffset) { this->Increment(uOffset); return *this; }
    // match: 0x012B2770
    const THIS_CLASS &operator-=(const unsigned int uOffset) { this->Decrement(uOffset); return *this; }
    // match: 0x00D04920
    THIS_CLASS operator+(const unsigned int uOffset) const { THIS_CLASS xResult(*this); xResult.Increment(uOffset); return xResult; }
    // match: 0x012B2890
    THIS_CLASS operator-(const unsigned int uOffset) const { THIS_CLASS xResult(*this); xResult.Decrement(uOffset); return xResult; }
    const THIS_CLASS &operator++();
    THIS_CLASS operator++(int);
    const THIS_CLASS &operator--();
    THIS_CLASS operator--(int);




    CollectionType *GetCollection();
    const CollectionType *GetCollection() const;

    // match: 0x00D22E30
    DataType *GetDataPointer() const { return this->m_pxCollection->GetPointerToBegin() + this->m_uCurrent; }
    // match: 0x00D22A30
    DataType &GetData() const { return *GetDataPointer(); }
private:
    Asura_Iterator_RandomAccess();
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



// match: 0x00D05000
template <class CollectionType>
inline Asura_ConstIterator_RandomAccess<CollectionType> &Asura_ConstIterator_RandomAccess<CollectionType>::operator=(const THIS_CLASS &xOther)
{
    if (this != &xOther) {

        m_pxConstCollection = xOther.m_pxConstCollection;
        m_uCurrent = xOther.m_uCurrent;
    }

    return *this;
}



// match: 0x00D046F0
template <class CollectionType>
inline int Asura_ConstIterator_RandomAccess<CollectionType>::operator-(const THIS_CLASS &xOther) const
{

    return static_cast<int>(m_uCurrent - xOther.m_uCurrent);
}




// match: 0x012D9D80
template <class CollectionType>
inline const Asura_ConstIterator_RandomAccess<CollectionType> &Asura_ConstIterator_RandomAccess<CollectionType>::operator++()
{
    Increment(1u);
    return *this;
}

// match: 0x012CC4E0
template <class CollectionType>
inline const Asura_ConstIterator_RandomAccess<CollectionType> &Asura_ConstIterator_RandomAccess<CollectionType>::operator--()
{
    Decrement(1u);
    return *this;
}




// match: 0x012D9CD0
template <class CollectionType>
inline Asura_ConstIterator_RandomAccess<CollectionType> Asura_ConstIterator_RandomAccess<CollectionType>::operator++(int)
{
    THIS_CLASS xReturn(*this);
    operator++();
    return xReturn;
}

// match: 0x012CC430
template <class CollectionType>
inline Asura_ConstIterator_RandomAccess<CollectionType> Asura_ConstIterator_RandomAccess<CollectionType>::operator--(int)
{
    THIS_CLASS xReturn(*this);
    operator--();
    return xReturn;
}
// match: 0x00D241C0
template <class CollectionType>
inline void Asura_ConstIterator_RandomAccess<CollectionType>::Increment(const unsigned int uOffset)
{
    m_uCurrent += uOffset;

}
// match: 0x010F2F40
template <class CollectionType>
inline void Asura_ConstIterator_RandomAccess<CollectionType>::Decrement(const unsigned int uOffset)
{
    m_uCurrent -= uOffset;

}





// match: 0x00D04690
template <class CollectionType>
inline Asura_Iterator_RandomAccess<CollectionType> &Asura_Iterator_RandomAccess<CollectionType>::operator=(const THIS_CLASS &xOther)
{
    PARENT::operator=(xOther);

    return *this;
}




// match: 0x0129B270
template <class CollectionType>
inline const Asura_Iterator_RandomAccess<CollectionType> &Asura_Iterator_RandomAccess<CollectionType>::operator++()
{
    this->Increment(1u);
    return *this;
}

// match: 0x012CC200
template <class CollectionType>
inline const Asura_Iterator_RandomAccess<CollectionType> &Asura_Iterator_RandomAccess<CollectionType>::operator--()
{
    this->Decrement(1u);
    return *this;
}




// match: 0x012D9C20
template <class CollectionType>
inline Asura_Iterator_RandomAccess<CollectionType> Asura_Iterator_RandomAccess<CollectionType>::operator++(int)
{
    THIS_CLASS xReturn(*this);
    operator++();
    return *this; // BUG: the original returns the advanced iterator, not xReturn
}

// match: 0x012CC150
template <class CollectionType>
inline Asura_Iterator_RandomAccess<CollectionType> Asura_Iterator_RandomAccess<CollectionType>::operator--(int)
{
    THIS_CLASS xReturn(*this);
    operator--();
    return xReturn;
}
