#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_Collection_SortedVector.h"
#include "Collections/Asura_CollectionHelper_Iteration.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"
#include "Collections/Asura_Iterator_RandomAccessData.h"
#include "Collections/Asura_Pair.h"
#include "Core/Asura_GeneralPurposeFunctors.h"

class Asura_CollectionHelper_Allocation;
struct Asura_CollectionTag_SortedKeyData;
template <typename T> class Asura_Collection_Vector;
template <typename T> class Asura_ConstIterator_RandomAccess;
namespace Asura_GeneralPurposeFunctors { template <typename T> struct LessThan; }
template <typename T1, typename T2> class Asura_IteratorAdapter_KeyDataPair;
template <typename T> class Asura_Iterator_RandomAccess;
template <typename T1, typename T2> struct Asura_Pair_ReadFirst;

















template <typename T1, typename T2, typename T3, typename T4>
class Asura_Map_CompareKey {
public:



    // match: 0x00D049E0
    bool operator()(const T1 &xLhs, const T1 &xRhs) const
    {
        return m_xCmp(m_xReadKey(xLhs), m_xReadKey(xRhs));
    }
    // match: 0x00E28C00
    bool operator()(const T1 &xLhs, const T2 &xRhs) const
    {
        return m_xCmp(m_xReadKey(xLhs), xRhs);
    }
    // match: 0x00E27720
    bool operator()(const T2 &xLhs, const T1 &xRhs) const
    {
        return m_xCmp(xLhs, m_xReadKey(xRhs));
    }
private:
    /* 0x0000 */ T4 m_xCmp;
    /* 0x0001 */ T3 m_xReadKey;
};




template <typename T1, typename T2>
class Asura_Collection_MultiMap : public Asura_Collection {
public:
    typedef Asura_Collection PARENT;
    typedef Asura_Pair<T1, T2> KeyDataPair;
    typedef Asura_Collection_SortedVector<T1, Asura_Pair<T1, T2>, Asura_Map_CompareKey<Asura_Pair<T1, T2>, T1, Asura_Pair_ReadFirst<Asura_Pair<T1, T2>, T1>, Asura_GeneralPurposeFunctors::LessThan<T1> > > MyCollection;
    typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > > MyIterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > > MyConstIterator;
    typedef T1 KeyType;
    typedef T2 DataType;
    typedef Asura_Pair<T1, T2> SerialisationDataType;
    typedef Asura_Map_CompareKey<Asura_Pair<T1, T2>, T1, Asura_Pair_ReadFirst<Asura_Pair<T1, T2>, T1>, Asura_GeneralPurposeFunctors::LessThan<T1> > CmpType;
    typedef Asura_CollectionTag_SortedKeyData CategoryType;
    typedef Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> Iterator;
    typedef Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, const T2> ConstIterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > > SaveIterator;

    Asura_Collection_MultiMap(Asura_CollectionHelper_Allocation *pxAllocator = 0);
    Asura_Collection_MultiMap(const unsigned int uCapacity, Asura_CollectionHelper_Allocation *pxAllocator = 0);
    Asura_Collection_MultiMap(const Asura_Collection_MultiMap<T1, T2> &);
    Asura_Collection_MultiMap<T1, T2> &operator=(const Asura_Collection_MultiMap<T1, T2> &);
    bool Insert(typename Asura_Collection_Vector_Param<T1>::Type xKey, typename Asura_Collection_Vector_Param<T2>::Type xData);
    bool Insert(const Asura_Pair<T1, T2> &);
    Iterator InsertReturningIterator(const Asura_Pair<T1, T2> &);
    Iterator InsertReturningIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey, typename Asura_Collection_Vector_Param<T2>::Type xData);
    Iterator FindIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey);
    ConstIterator FindIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey) const;
    bool Contains(typename Asura_Collection_Vector_Param<T1>::Type xKey) const;
    bool Erase(Iterator &xIterator);
    bool Erase(typename Asura_Collection_Vector_Param<T1>::Type xKey);
    T2 *GetBack();
    const T2 *GetBack() const;
    T2 *GetFront();
    const T2 *GetFront() const;
    Iterator BeginIteration();
    ConstIterator BeginIteration() const;
    SaveIterator BeginSaveIteration() const;
    ConstIterator GetBegin() const;
    ConstIterator GetEnd() const;





















    // match: 0x00E256E0
    void Reserve(const unsigned int uCapacity) { m_xMyCollection.Reserve(uCapacity); }

    // match: 0x01048900
    void Release() { m_xMyCollection.Release(); }




















    // match: 0x00D00EC0
    void Clear() { m_xMyCollection.Clear(); }






























    // match: 0x00E25740
    unsigned int GetSize() const { return m_xMyCollection.GetSize(); }
    // match: 0x00E257A0
    unsigned int GetCapacity() const { return m_xMyCollection.GetCapacity(); }
    // match: 0x01290A10
    bool IsEmpty() const { return m_xMyCollection.IsEmpty(); }
    // match: 0x01290A70
    bool IsFull() const { return m_xMyCollection.IsFull(); }






    // match: 0x00D00F20
    Iterator GetBegin() { Iterator xIterator(m_xMyCollection.GetBegin()); return xIterator; }
    // match: 0x017B87B0
    Iterator GetEnd() { Iterator xIterator(m_xMyCollection.GetEnd()); return xIterator; }

protected:
    /* 0x0004 */ MyCollection m_xMyCollection;
};


template <typename T1, typename T2>
class Asura_Collection_Map : public Asura_Collection {
public:
    typedef Asura_Collection PARENT;
    typedef Asura_Collection_MultiMap<T1, T2> MyCollection;
    typedef T1 KeyType;
    typedef T2 DataType;
    typedef Asura_Pair<T1, T2> SerialisationDataType;
    typedef Asura_Map_CompareKey<Asura_Pair<T1, T2>, T1, Asura_Pair_ReadFirst<Asura_Pair<T1, T2>, T1>, Asura_GeneralPurposeFunctors::LessThan<T1> > CmpType;
    typedef Asura_CollectionTag_SortedKeyData CategoryType;
    typedef Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> Iterator;
    typedef Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, const T2> ConstIterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > > SaveIterator;

    Asura_Collection_Map(Asura_CollectionHelper_Allocation *pxAllocator = NULL);
    Asura_Collection_Map(const unsigned int uCapacity, Asura_CollectionHelper_Allocation *pxAllocator = NULL);
    Asura_Collection_Map(const Asura_Collection_Map<T1, T2> &);
    Asura_Collection_Map<T1, T2> &operator=(const Asura_Collection_Map<T1, T2> &);
    bool Insert(const Asura_Pair<T1, T2> &);
    bool Insert(typename Asura_Collection_Vector_Param<T1>::Type xKey, typename Asura_Collection_Vector_Param<T2>::Type xData);
    Iterator InsertReturningIterator(const Asura_Pair<T1, T2> &);
    Iterator InsertReturningIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey, typename Asura_Collection_Vector_Param<T2>::Type xData);
    const T2 *GetBack() const;
    const T2 *GetFront() const;
    ConstIterator GetBegin() const;
    ConstIterator GetEnd() const;






























    // match: 0x00E242E0
    void Reserve(const unsigned int uCapacity) { m_xMyCollection.Reserve(uCapacity); }

    // match: 0x010480F0
    void Release() { m_xMyCollection.Release(); }




















    // match: 0x01048150
    void Clear() { m_xMyCollection.Clear(); }

    // match: 0x010826E0
    bool Erase(Iterator &xIterator) { return m_xMyCollection.Erase(xIterator); }

    // match: 0x00E24340
    bool Erase(typename Asura_Collection_Vector_Param<T1>::Type xKey) { return m_xMyCollection.Erase(xKey); }





    // match: 0x01291020
    T2 *GetBack() { return m_xMyCollection.GetBack(); }


    // match: 0x01291080
    T2 *GetFront() { return m_xMyCollection.GetFront(); }






    // match: 0x010481B0
    Iterator FindIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey) { return m_xMyCollection.FindIterator(xKey); }
    // match: 0x00E243A0
    ConstIterator FindIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey) const { return m_xMyCollection.FindIterator(xKey); }
    // match: 0x00E24410
    bool Contains(typename Asura_Collection_Vector_Param<T1>::Type xKey) const { return m_xMyCollection.Contains(xKey); }

    // match: 0x00E24470
    unsigned int GetSize() const { return m_xMyCollection.GetSize(); }
    // match: 0x00E244D0
    unsigned int GetCapacity() const { return m_xMyCollection.GetCapacity(); }
    // match: 0x012911A0
    bool IsEmpty() const { return m_xMyCollection.IsEmpty(); }
    // match: 0x01291200
    bool IsFull() const { return m_xMyCollection.IsFull(); }


    // match: 0x010482F0
    Iterator BeginIteration() { return m_xMyCollection.BeginIteration(); }
    // match: 0x01048350
    ConstIterator BeginIteration() const { return m_xMyCollection.BeginIteration(); }
    // match: 0x012B6320
    SaveIterator BeginSaveIteration() const { return m_xMyCollection.BeginSaveIteration(); }
    // match: 0x01291260
    Iterator GetBegin() { return m_xMyCollection.GetBegin(); }
    // match: 0x012B2320
    Iterator GetEnd() { return m_xMyCollection.GetEnd(); }

protected:
    /* 0x0004 */ MyCollection m_xMyCollection;
};










// match: 0x00E26A60
template <typename T1, typename T2>
Asura_Collection_MultiMap<T1, T2>::Asura_Collection_MultiMap(Asura_CollectionHelper_Allocation *pxAllocator) : PARENT(NULL), m_xMyCollection(pxAllocator)
{
}



// match: 0x00D05AA0
template <typename T1, typename T2>
Asura_Collection_MultiMap<T1, T2>::Asura_Collection_MultiMap(const unsigned int uCapacity, Asura_CollectionHelper_Allocation *pxAllocator) : PARENT(NULL), m_xMyCollection(uCapacity, pxAllocator)
{
}


// match: 0x012A2F30
template <typename T1, typename T2>
Asura_Collection_MultiMap<T1, T2>::Asura_Collection_MultiMap(const Asura_Collection_MultiMap<T1, T2> &xOther) : PARENT(xOther), m_xMyCollection(xOther.m_xMyCollection)
{
}



// match: 0x012A3010
template <typename T1, typename T2>
Asura_Collection_MultiMap<T1, T2> &Asura_Collection_MultiMap<T1, T2>::operator=(const Asura_Collection_MultiMap<T1, T2> &xOther)
{

    if (this != &xOther) {

        PARENT::operator=(xOther);
        m_xMyCollection = xOther.m_xMyCollection;
    }
    return *this;
}



// match: 0x010495D0
template <typename T1, typename T2>
typename Asura_Collection_MultiMap<T1, T2>::Iterator Asura_Collection_MultiMap<T1, T2>::BeginIteration()
{
    MyIterator xIterator = m_xMyCollection.BeginIteration();

    return Iterator(xIterator);
}
// match: 0x01049520
template <typename T1, typename T2>
typename Asura_Collection_MultiMap<T1, T2>::ConstIterator Asura_Collection_MultiMap<T1, T2>::BeginIteration() const
{
    MyConstIterator xIterator = m_xMyCollection.BeginIteration();

    return ConstIterator(xIterator);
}
// match: 0x012C1D80
template <typename T1, typename T2>
typename Asura_Collection_MultiMap<T1, T2>::SaveIterator Asura_Collection_MultiMap<T1, T2>::BeginSaveIteration() const
{
    SaveIterator xIterator = m_xMyCollection.BeginSaveIteration();

    return xIterator;
}




// match: 0x00D02640
template <typename T1, typename T2>
bool Asura_Collection_MultiMap<T1, T2>::Insert(typename Asura_Collection_Vector_Param<T1>::Type xKey, typename Asura_Collection_Vector_Param<T2>::Type xData)
{
    Asura_Pair<T1, T2> xPair(xKey, xData);

    return m_xMyCollection.Insert(xPair);
}

// match: 0x012A3150
template <typename T1, typename T2>
typename Asura_Collection_MultiMap<T1, T2>::Iterator Asura_Collection_MultiMap<T1, T2>::InsertReturningIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey, typename Asura_Collection_Vector_Param<T2>::Type xData)
{
    Asura_Pair<T1, T2> xPair(xKey, xData);
    MyIterator xIterator = m_xMyCollection.InsertReturningIterator(xPair);

    return Iterator(xIterator);
}
// match: 0x012C1CC0
template <typename T1, typename T2>
bool Asura_Collection_MultiMap<T1, T2>::Insert(const Asura_Pair<T1, T2> &xData)
{
    return m_xMyCollection.Insert(xData);
}











// match: 0x00E26080
template <typename T1, typename T2>
bool Asura_Collection_MultiMap<T1, T2>::Erase(typename Asura_Collection_Vector_Param<T1>::Type xKey)
{
    return m_xMyCollection.Erase(xKey);
}
// match: 0x00D02700
template <typename T1, typename T2>
bool Asura_Collection_MultiMap<T1, T2>::Erase(Iterator &xIterator)
{
    return m_xMyCollection.Erase(xIterator);
}



// match: 0x012A32A0
template <typename T1, typename T2>
T2 *Asura_Collection_MultiMap<T1, T2>::GetBack()
{
    Asura_Pair<T1, T2> *pxPair = m_xMyCollection.GetBack();

    return pxPair == NULL ? NULL : pxPair->GetPointer2();
}








// match: 0x012A3330
template <typename T1, typename T2>
T2 *Asura_Collection_MultiMap<T1, T2>::GetFront()
{
    Asura_Pair<T1, T2> *pxPair = m_xMyCollection.GetFront();

    return pxPair == NULL ? NULL : pxPair->GetPointer2();
}











// match: 0x01049470
template <typename T1, typename T2>
typename Asura_Collection_MultiMap<T1, T2>::Iterator Asura_Collection_MultiMap<T1, T2>::FindIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey)
{
    MyIterator xIterator = m_xMyCollection.FindIterator(xKey);

    return Iterator(xIterator);
}
// match: 0x00E260E0
template <typename T1, typename T2>
typename Asura_Collection_MultiMap<T1, T2>::ConstIterator Asura_Collection_MultiMap<T1, T2>::FindIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey) const
{
    MyConstIterator xIterator = m_xMyCollection.FindIterator(xKey);

    return ConstIterator(xIterator);
}
// match: 0x00E26190
template <typename T1, typename T2>
bool Asura_Collection_MultiMap<T1, T2>::Contains(typename Asura_Collection_Vector_Param<T1>::Type xKey) const
{
    return m_xMyCollection.Contains(xKey);
}






// match: 0x00E261F0
template <typename T1, typename T2>
Asura_Collection_Map<T1, T2>::Asura_Collection_Map(Asura_CollectionHelper_Allocation *pxAllocator) : PARENT(NULL), m_xMyCollection(pxAllocator)
{
}



// match: 0x01084AB0
template <typename T1, typename T2>
Asura_Collection_Map<T1, T2>::Asura_Collection_Map(const unsigned int uCapacity, Asura_CollectionHelper_Allocation *pxAllocator) : PARENT(NULL), m_xMyCollection(uCapacity, pxAllocator)
{
}


// match: 0x012A57D0
template <typename T1, typename T2>
Asura_Collection_Map<T1, T2>::Asura_Collection_Map(const Asura_Collection_Map<T1, T2> &xOther) : PARENT(xOther), m_xMyCollection(xOther.m_xMyCollection)
{
}



// match: 0x012A58B0
template <typename T1, typename T2>
Asura_Collection_Map<T1, T2> &Asura_Collection_Map<T1, T2>::operator=(const Asura_Collection_Map<T1, T2> &xOther)
{
    if (this != &xOther) {

        PARENT::operator=(xOther);
        m_xMyCollection = xOther.m_xMyCollection;
    }
    return *this;
}





// match: 0x00E26260
template <typename T1, typename T2>
bool Asura_Collection_Map<T1, T2>::Insert(typename Asura_Collection_Vector_Param<T1>::Type xKey, typename Asura_Collection_Vector_Param<T2>::Type xData)
{
    if (m_xMyCollection.Contains(xKey)) {

        return false;

    } else {

        return m_xMyCollection.Insert(xKey, xData);
    }
}

// match: 0x012A59C0
template <typename T1, typename T2>
typename Asura_Collection_Map<T1, T2>::Iterator Asura_Collection_Map<T1, T2>::InsertReturningIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey, typename Asura_Collection_Vector_Param<T2>::Type xData)
{
    if (m_xMyCollection.Contains(xKey)) {

        return m_xMyCollection.GetEnd();

    } else {

        return m_xMyCollection.InsertReturningIterator(xKey, xData);
    }
}
// match: 0x012C3400
template <typename T1, typename T2>
bool Asura_Collection_Map<T1, T2>::Insert(const Asura_Pair<T1, T2> &xData)
{
    if (m_xMyCollection.Contains(xData.GetValue1())) {

        return false;

    } else {

        return m_xMyCollection.Insert(xData);
    }
}
























namespace Asura_CollectionHelper_Serialisation {
namespace Implementation {





template <typename T1, typename T2>
struct BeginReadingCollection<Asura_Collection_Map<T1, T2> > {
    // match: 0x012B6C40
    bool operator()(Asura_Collection_Map<T1, T2> &xCollection, const unsigned int uNumElements)
    {
        const unsigned int uCurrentSize = xCollection.GetSize();


        xCollection.Reserve(uCurrentSize + uNumElements);
        return true;
    }
};




template <typename T1, typename T2>
struct BeginReadingCollection<Asura_Collection_MultiMap<T1, T2> > {
    // match: 0x012B6AB0
    bool operator()(Asura_Collection_MultiMap<T1, T2> &xCollection, const unsigned int uNumElements)
    {
        const unsigned int uCurrentSize = xCollection.GetSize();


        xCollection.Reserve(uCurrentSize + uNumElements);
        return true;
    }
};
}
}
