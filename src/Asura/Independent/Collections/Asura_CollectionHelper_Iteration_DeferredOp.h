#pragma once

#include "Collections/Asura_Collection_LinkedList.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"
#include "Core/Asura_Atomic.h"

struct Asura_CollectionTag_SortedKeyData;
template <typename T1, typename T2> class Asura_Pair;
class Asura_String;
template <typename TBaseIter> class Asura_IteratorAdapter_DeferredOp;
template <typename T> class Asura_UnsortedCollectionAdapter_DeferredOp;
template <typename T> class Asura_SortedCollectionAdapter_DeferredOp;





























// vtable: 0x019A8E4C
// vtable: 0x019A8E58
// vtable: 0x019A8E64
template <typename T>
class Asura_Collection_DeferredOp_Base {
public:



    // match: 0x012CA630
    virtual ~Asura_Collection_DeferredOp_Base() {} // vtable +0x00
    virtual bool PerformOperation(T &) = 0; // vtable +0x04


protected:

    // match: 0x012CAD40
    Asura_Collection_DeferredOp_Base() {}
    Asura_Collection_DeferredOp_Base(const Asura_Collection_DeferredOp_Base<T> &);
    Asura_Collection_DeferredOp_Base<T> &operator=(const Asura_Collection_DeferredOp_Base<T> &);
};









// vtable: 0x019A8DC8
// vtable: 0x019A8DF8
// vtable: 0x019A8E28
template <typename T>
class Asura_Collection_DeferredOp_Clear : public Asura_Collection_DeferredOp_Base<T> {
public:


    // match: 0x012C9780
    Asura_Collection_DeferredOp_Clear() {}


    // match: 0x012C97E0
    virtual bool PerformOperation(T &xCollection) { xCollection.Clear(); return true; }
private:
    Asura_Collection_DeferredOp_Clear(const Asura_Collection_DeferredOp_Clear<T> &);
    Asura_Collection_DeferredOp_Clear<T> &operator=(const Asura_Collection_DeferredOp_Clear<T> &);
};



















// vtable: 0x019A8E88
template <typename T1, typename KeyType>
class Asura_Collection_DeferredOp_Key : public Asura_Collection_DeferredOp_Base<T1> {
protected:
    /* 0x0004 */ KeyType m_xKey;




    // match: 0x012CAF30
    Asura_Collection_DeferredOp_Key(KeyType xKey) : m_xKey(xKey) {}
private:
    Asura_Collection_DeferredOp_Key();
    Asura_Collection_DeferredOp_Key(const Asura_Collection_DeferredOp_Key<T1, KeyType> &);
    Asura_Collection_DeferredOp_Key<T1, KeyType> &operator=(const Asura_Collection_DeferredOp_Key<T1, KeyType> &);
};


















// vtable: 0x019A8E70
// vtable: 0x019A8E7C
template <typename T1, typename T2>
class Asura_Collection_DeferredOp_Data : public Asura_Collection_DeferredOp_Base<T1> {
protected:
    /* 0x0004 */ const T2 m_xData;




    // match: 0x012CAD90
    Asura_Collection_DeferredOp_Data(const T2 &xData) : m_xData(xData) {}
private:
    Asura_Collection_DeferredOp_Data();
    Asura_Collection_DeferredOp_Data(const Asura_Collection_DeferredOp_Data<T1, T2> &);
    Asura_Collection_DeferredOp_Data<T1, T2> &operator=(const Asura_Collection_DeferredOp_Data<T1, T2> &);
};











// vtable: 0x019A8E34
template <typename T1, typename KeyType>
class Asura_Collection_DeferredOp_EraseKey : public Asura_Collection_DeferredOp_Key<T1, KeyType> {
    Asura_Collection_DeferredOp_EraseKey();
    Asura_Collection_DeferredOp_EraseKey(const Asura_Collection_DeferredOp_EraseKey<T1, KeyType> &);
public:




    // match: 0x012C9F60
    Asura_Collection_DeferredOp_EraseKey(KeyType xKey) : PARENT(xKey) {}


    // match: 0x012C9FD0
    virtual bool PerformOperation(T1 &xCollection) { return xCollection.Erase(this->m_xKey); }
    typedef Asura_Collection_DeferredOp_Key<T1, KeyType> PARENT;
private:
    Asura_Collection_DeferredOp_EraseKey<T1, KeyType> &operator=(const Asura_Collection_DeferredOp_EraseKey<T1, KeyType> &);
};














// vtable: 0x019A8DD4
// vtable: 0x019A8E04
template <typename T1, typename T2>
class Asura_Collection_DeferredOp_EraseData : public Asura_Collection_DeferredOp_Data<T1, T2> {
public:






    // match: 0x012C9840
    Asura_Collection_DeferredOp_EraseData(T2 xData) : PARENT(xData) {}


    // match: 0x012C98B0
    virtual bool PerformOperation(T1 &xCollection) { return xCollection.FindAndErase(this->m_xData); }
    typedef Asura_Collection_DeferredOp_Data<T1, T2> PARENT;
private:
    Asura_Collection_DeferredOp_EraseData();
    Asura_Collection_DeferredOp_EraseData(const Asura_Collection_DeferredOp_EraseData<T1, T2> &);
    Asura_Collection_DeferredOp_EraseData<T1, T2> &operator=(const Asura_Collection_DeferredOp_EraseData<T1, T2> &);
};
















































// vtable: 0x019A8E40
template <typename T1, typename KeyType, typename T2>
class Asura_Collection_DeferredOp_InsertKeyData : public Asura_Collection_DeferredOp_Key<T1, KeyType> {
    Asura_Collection_DeferredOp_InsertKeyData(const Asura_Collection_DeferredOp_InsertKeyData<T1, KeyType, T2> &);
    Asura_Collection_DeferredOp_InsertKeyData();
public:



    // match: 0x012CA030
    Asura_Collection_DeferredOp_InsertKeyData(KeyType xKey, const T2 &xData) : PARENT(xKey), m_xData(xData) {}


    // match: 0x012CA0A0
    virtual bool PerformOperation(T1 &xCollection) { return xCollection.Insert(this->m_xKey, m_xData); }
    typedef Asura_Collection_DeferredOp_Key<T1, KeyType> PARENT;
private:
    /* 0x0008 */ const T2 &m_xData;
    Asura_Collection_DeferredOp_InsertKeyData<T1, KeyType, T2> &operator=(const Asura_Collection_DeferredOp_InsertKeyData<T1, KeyType, T2> &);
};















// vtable: 0x019A8DEC
// vtable: 0x019A8E1C
template <typename T1, typename T2>
class Asura_Collection_DeferredOp_PushBackData : public Asura_Collection_DeferredOp_Data<T1, T2> {
public:






    // match: 0x012C99E0
    Asura_Collection_DeferredOp_PushBackData(const T2 &xData) : PARENT(xData) {}


    // match: 0x012C9A50
    virtual bool PerformOperation(T1 &xCollection) { return xCollection.PushBack(this->m_xData); }
    typedef Asura_Collection_DeferredOp_Data<T1, T2> PARENT;
private:
    Asura_Collection_DeferredOp_PushBackData();
    Asura_Collection_DeferredOp_PushBackData(const Asura_Collection_DeferredOp_PushBackData<T1, T2> &);
    Asura_Collection_DeferredOp_PushBackData<T1, T2> &operator=(const Asura_Collection_DeferredOp_PushBackData<T1, T2> &);
};











// vtable: 0x019A8DE0
// vtable: 0x019A8E10
template <typename T1, typename T2>
class Asura_Collection_DeferredOp_PushFrontData : public Asura_Collection_DeferredOp_Data<T1, T2> {
public:






    // match: 0x012C9910
    Asura_Collection_DeferredOp_PushFrontData(const T2 &xData) : PARENT(xData) {}


    // match: 0x012C9980
    virtual bool PerformOperation(T1 &xCollection) { return xCollection.PushFront(this->m_xData); }
    typedef Asura_Collection_DeferredOp_Data<T1, T2> PARENT;
private:
    Asura_Collection_DeferredOp_PushFrontData();
    Asura_Collection_DeferredOp_PushFrontData(const Asura_Collection_DeferredOp_PushFrontData<T1, T2> &);
    Asura_Collection_DeferredOp_PushFrontData<T1, T2> &operator=(const Asura_Collection_DeferredOp_PushFrontData<T1, T2> &);
};

















template <typename T>
class Asura_Collection_DeferredOpMediator_Base {
public:
    typedef T CollectionType;
    bool BeginIteration();
    bool EndIteration();






    // match: 0x012B1FD0
    bool IsIterating() const { return m_uNumIterations > 0; }
    // match: 0x0128F4C0
    void SetCollection(T *pxCollection) { m_pxCollection = pxCollection; }
    const T *GetCollection() const;
    T *GetCollection();
    typedef Asura_Collection_DeferredOp_Base<T> DeferredOp;
    typedef Asura_Collection_LinkedList<Asura_Collection_DeferredOp_Base<T> *> DeferredOpCollection;
protected:
    /* 0x0000 */ T *m_pxCollection;
    /* 0x0004 */ unsigned int m_uNumIterations;
    /* 0x0008 */ Asura_Collection_LinkedList<Asura_Collection_DeferredOp_Base<T> *> m_xDeferredOperations;





    // match: 0x01294510
    Asura_Collection_DeferredOpMediator_Base() : m_pxCollection(NULL), m_uNumIterations(0) {}
private:
    Asura_Collection_DeferredOpMediator_Base(const Asura_Collection_DeferredOpMediator_Base<T> &);
protected:
    ~Asura_Collection_DeferredOpMediator_Base();
private:
    Asura_Collection_DeferredOpMediator_Base<T> &operator=(const Asura_Collection_DeferredOpMediator_Base<T> &);
};












template <typename T>
class Asura_SortedCollection_DeferredOpMediator : public Asura_Collection_DeferredOpMediator_Base<T> {
public:
    typedef Asura_SortedCollection_DeferredOpMediator<T> THIS_CLASS;
    typedef Asura_Collection_DeferredOpMediator_Base<T> PARENT;
    typedef T CollectionType;
    typedef typename T::KeyType KeyType;
    typedef typename T::DataType DataType;
    typedef typename T::SerialisationDataType SerialisationDataType;







    // match: 0x01291BA0
    Asura_SortedCollection_DeferredOpMediator() {}
private:
    Asura_SortedCollection_DeferredOpMediator(const Asura_SortedCollection_DeferredOpMediator<T> &);
public:
    bool RegisterOperation_Clear();
    bool RegisterOperation_Erase(const KeyType &);
    bool RegisterOperation_Insert(const SerialisationDataType &);
    bool RegisterOperation_Insert(const KeyType &, const DataType &);
    typedef Asura_Collection_DeferredOp_Base<T> DeferredOp;
    typedef Asura_Collection_LinkedList<Asura_Collection_DeferredOp_Base<T> *> DeferredOpCollection;
private:
    Asura_SortedCollection_DeferredOpMediator<T> &operator=(const Asura_SortedCollection_DeferredOpMediator<T> &);
};
















template <typename T>
class Asura_UnsortedCollection_DeferredOpMediator : public Asura_Collection_DeferredOpMediator_Base<T> {
public:
    typedef Asura_UnsortedCollection_DeferredOpMediator<T> THIS_CLASS;
    typedef Asura_Collection_DeferredOpMediator_Base<T> PARENT;
    typedef T CollectionType;
    typedef typename T::DataType DataType;
private:
    Asura_UnsortedCollection_DeferredOpMediator(const Asura_UnsortedCollection_DeferredOpMediator<T> &);
public:






    // match: 0x0128F460
    Asura_UnsortedCollection_DeferredOpMediator() {}
    bool RegisterOperation_Clear();
    bool RegisterOperation_Erase(const DataType &);
    bool RegisterOperation_Insert(typename T::Iterator &, const DataType &);
    bool RegisterOperation_PushFront(const DataType &);
    bool RegisterOperation_PushBack(const DataType &);
    typedef Asura_Collection_DeferredOp_Base<T> DeferredOp;
    typedef Asura_Collection_LinkedList<Asura_Collection_DeferredOp_Base<T> *> DeferredOpCollection;
private:
    Asura_UnsortedCollection_DeferredOpMediator<T> &operator=(const Asura_UnsortedCollection_DeferredOpMediator<T> &);
};



















































template <typename T>
class Asura_SortedCollectionAdapter_DeferredOp : public T {
public:
    typedef Asura_SortedCollectionAdapter_DeferredOp<T> THIS_CLASS;
    typedef T PARENT;
    typedef typename T::KeyType KeyType;
    typedef typename T::DataType DataType;
    typedef typename T::SerialisationDataType SerialisationDataType;
    typedef Asura_CollectionTag_SortedKeyData CategoryType;
    typedef Asura_IteratorAdapter_DeferredOp<typename T::Iterator> Iterator;
    typedef Asura_IteratorAdapter_DeferredOp<typename T::ConstIterator> ConstIterator;
    typedef Asura_IteratorAdapter_DeferredOp<typename T::SaveIterator> SaveIterator;

    Asura_SortedCollectionAdapter_DeferredOp();
    template <typename TParameter> explicit Asura_SortedCollectionAdapter_DeferredOp(TParameter xParameter);
    Asura_SortedCollectionAdapter_DeferredOp(const Asura_SortedCollectionAdapter_DeferredOp<T> &);
    Asura_SortedCollectionAdapter_DeferredOp<T> &operator=(const Asura_SortedCollectionAdapter_DeferredOp<T> &);
    bool Insert(const KeyType, const DataType &);
    bool Insert(const SerialisationDataType &);
    Iterator InsertReturningIterator(const KeyType, const DataType &);
    Iterator InsertReturningIterator(const SerialisationDataType &);
    void Clear();
    bool Erase(const KeyType);
    bool Erase(Iterator &);
    ConstIterator FindIterator(const KeyType) const;











    // match: 0x01294EC0
    Iterator FindIterator(const KeyType xKey) { return Iterator(m_xDeferredOpMediator, PARENT::FindIterator(xKey)); }
    ConstIterator BeginIteration() const;
    Iterator BeginIteration();
    ConstIterator GetBegin() const;






    // match: 0x01291B20
    Iterator GetBegin() { return Iterator(m_xDeferredOpMediator, PARENT::GetBegin()); }
    ConstIterator GetEnd() const;
    // match: 0x012B2380
    Iterator GetEnd() { return Iterator(m_xDeferredOpMediator, PARENT::GetEnd()); }

    // match: 0x012B64A0
    SaveIterator BeginSaveIteration() const { return SaveIterator(m_xDeferredOpMediator, PARENT::BeginSaveIteration()); }
    typedef Asura_SortedCollection_DeferredOpMediator<T> DeferredOpMediator;
protected:
    // guess: mutable, the const BeginSaveIteration passes it to the iterator's non-const reference
    /* 0x0010 */ mutable Asura_SortedCollection_DeferredOpMediator<T> m_xDeferredOpMediator;
};



































template <typename T>
class Asura_UnsortedCollectionAdapter_DeferredOp : public T {
public:
    typedef Asura_UnsortedCollectionAdapter_DeferredOp<T> THIS_CLASS;
    typedef T PARENT;
    typedef typename T::DataType DataType;
    typedef typename T::SerialisationDataType SerialisationDataType;
    typedef Asura_CollectionTag_UnsortedData CategoryType;
    typedef Asura_IteratorAdapter_DeferredOp<typename T::Iterator> Iterator;
    typedef Asura_IteratorAdapter_DeferredOp<typename T::ConstIterator> ConstIterator;
    typedef Asura_IteratorAdapter_DeferredOp<typename T::SaveIterator> SaveIterator;

    Asura_UnsortedCollectionAdapter_DeferredOp();
    template <typename TParameter> explicit Asura_UnsortedCollectionAdapter_DeferredOp(TParameter xParameter);
    Asura_UnsortedCollectionAdapter_DeferredOp(const Asura_UnsortedCollectionAdapter_DeferredOp<T> &);
    Asura_UnsortedCollectionAdapter_DeferredOp<T> &operator=(const Asura_UnsortedCollectionAdapter_DeferredOp<T> &);
    bool PushBack(const DataType &);
    bool PushFront(const DataType &);
    bool Insert(Iterator &, const DataType &);













    // match: 0x012944B0
    bool Insert(const DataType &xData) { return PushBack(xData); }
    void Clear();
    bool PopBack();
    bool PopFront();
    bool Erase(Iterator &);
    ConstIterator FindIterator(const DataType &) const;

















    // match: 0x0128F360
    Iterator FindIterator(const DataType &xTarget) { return Iterator(m_xDeferredOpMediator, PARENT::FindIterator(xTarget)); }
    ConstIterator BeginIteration() const;
    Iterator BeginIteration();
    ConstIterator GetBegin() const;






    // match: 0x0128F3E0
    Iterator GetBegin() { return Iterator(m_xDeferredOpMediator, PARENT::GetBegin()); }
    ConstIterator GetEnd() const;
    // match: 0x012B1F50
    Iterator GetEnd() { return Iterator(m_xDeferredOpMediator, PARENT::GetEnd()); }

    // match: 0x012B60D0
    SaveIterator BeginSaveIteration() const { return SaveIterator(m_xDeferredOpMediator, PARENT::BeginSaveIteration()); }
    typedef Asura_UnsortedCollection_DeferredOpMediator<T> DeferredOpMediator;
protected:
    // guess: mutable, the const BeginSaveIteration passes it to the iterator's non-const reference
    /* 0x0020 */ mutable Asura_UnsortedCollection_DeferredOpMediator<T> m_xDeferredOpMediator;
};










template <typename TBaseIter>
class Asura_IteratorAdapter_DeferredOp : public TBaseIter {
public:
    typedef Asura_IteratorAdapter_DeferredOp<TBaseIter> THIS_CLASS;
    typedef TBaseIter PARENT;
    typedef typename TBaseIter::CollectionType CollectionType;
    typedef typename TBaseIter::DataType DataType;
    typedef Asura_Collection_DeferredOpMediator_Base<CollectionType> DeferredOpMediator;

    // guess: friends, the adapters and the converting operator call the protected constructor
    template <typename TOtherIter> friend class Asura_IteratorAdapter_DeferredOp;
    friend class Asura_SortedCollectionAdapter_DeferredOp<CollectionType>;
    friend class Asura_UnsortedCollectionAdapter_DeferredOp<CollectionType>;

    Asura_IteratorAdapter_DeferredOp();
protected:
    Asura_IteratorAdapter_DeferredOp(DeferredOpMediator &xMediator, const PARENT &xIterator);
public:
    Asura_IteratorAdapter_DeferredOp(const Asura_IteratorAdapter_DeferredOp<TBaseIter> &);
    ~Asura_IteratorAdapter_DeferredOp();











    // match: 0x012B2650
    Asura_IteratorAdapter_DeferredOp<TBaseIter> &operator=(const Asura_IteratorAdapter_DeferredOp<TBaseIter> &xOther) { PARENT::operator=(xOther); return *this; }
    Asura_IteratorAdapter_DeferredOp<TBaseIter> operator-(const unsigned int) const;
    // match: 0x012B3020
    int operator-(const Asura_IteratorAdapter_DeferredOp<TBaseIter> &xOther) const { return PARENT::operator-(xOther); }
    const Asura_IteratorAdapter_DeferredOp<TBaseIter> &operator+=(const unsigned int);
    const Asura_IteratorAdapter_DeferredOp<TBaseIter> &operator-=(const unsigned int);
    Asura_IteratorAdapter_DeferredOp<TBaseIter> operator+(const unsigned int) const;
    Asura_IteratorAdapter_DeferredOp<TBaseIter> operator++(int);
    const Asura_IteratorAdapter_DeferredOp<TBaseIter> &operator++();
    Asura_IteratorAdapter_DeferredOp<TBaseIter> operator--(int);
    const Asura_IteratorAdapter_DeferredOp<TBaseIter> &operator--();
protected:
    /* 0x0008 */ DeferredOpMediator *m_pxMediator;
    void RegisterIteration();
    void UnregisterIteration();
public:




    // match: 0x01298F50
    template <typename TOtherBaseIter>
    operator Asura_IteratorAdapter_DeferredOp<TOtherBaseIter>() const {

        return Asura_IteratorAdapter_DeferredOp<TOtherBaseIter>(*m_pxMediator, *this);
    }
};


namespace Asura_CollectionHelper_Serialisation {
namespace Implementation {
template <class T>
struct BeginReadingCollection<Asura_UnsortedCollectionAdapter_DeferredOp<T> > : public BeginReadingCollection<T> {};
template <class T>
struct BeginReadingCollection<Asura_SortedCollectionAdapter_DeferredOp<T> > : public BeginReadingCollection<T> {};
template <class T>
struct EndReadingCollection<Asura_UnsortedCollectionAdapter_DeferredOp<T> > : public EndReadingCollection<T> {};
template <class T>
struct EndReadingCollection<Asura_SortedCollectionAdapter_DeferredOp<T> > : public EndReadingCollection<T> {};
template <class T>
struct BeginWritingCollection<Asura_UnsortedCollectionAdapter_DeferredOp<T> > : public BeginWritingCollection<T> {};
template <class T>
struct BeginWritingCollection<Asura_SortedCollectionAdapter_DeferredOp<T> > : public BeginWritingCollection<T> {};
template <class T>
struct EndWritingCollection<Asura_UnsortedCollectionAdapter_DeferredOp<T> > : public EndWritingCollection<T> {};
template <class T>
struct EndWritingCollection<Asura_SortedCollectionAdapter_DeferredOp<T> > : public EndWritingCollection<T> {};
template <class T, class DataType>
struct InsertReadDataIntoCollection<Asura_UnsortedCollectionAdapter_DeferredOp<T>, DataType> : public InsertReadDataIntoCollection<T, DataType> {};
template <class T, class DataType>
struct InsertReadDataIntoCollection<Asura_SortedCollectionAdapter_DeferredOp<T>, DataType> : public InsertReadDataIntoCollection<T, DataType> {};
} // namespace Implementation
} // namespace Asura_CollectionHelper_Serialisation










// match: 0x0126A640
template <typename T>
Asura_Collection_DeferredOpMediator_Base<T>::~Asura_Collection_DeferredOpMediator_Base()
{
    ASURA_ASSERT((m_uNumIterations == 0), "Iterations are still in progress when destroying collection.");
}



// match: 0x012CBC90
template <typename T>
bool Asura_Collection_DeferredOpMediator_Base<T>::BeginIteration()
{



    Asura_Atomic::Increment(m_uNumIterations);
    return true;
}



// match: 0x012CBCF0
template <typename T>
bool Asura_Collection_DeferredOpMediator_Base<T>::EndIteration()
{

    if (m_uNumIterations > 0) {


        Asura_Atomic::Decrement(m_uNumIterations);

        if (m_uNumIterations == 0) {

            typename DeferredOpCollection::Iterator xIterator = m_xDeferredOperations.BeginIteration();


            while (xIterator.IsIterating()) {

                DeferredOp *pxDeferredOperation = xIterator.GetData();

                if (pxDeferredOperation == NULL) {

                    m_xDeferredOperations.Erase(xIterator);

                } else {


                    if (pxDeferredOperation->PerformOperation(*m_pxCollection)) {

                        delete pxDeferredOperation;
                        m_xDeferredOperations.Erase(xIterator);

                    } else {

                        xIterator.Next();
                    }
                }
            }
        }
        return true;

    } else {

        ASURA_ASSERT(false, "Mismatch between called to BeginIteration() and EndIteration().");
        return false;
    }
}












// match: 0x012C51E0
template <typename T>
bool Asura_SortedCollection_DeferredOpMediator<T>::RegisterOperation_Clear() {
    typename PARENT::DeferredOp *pxNewOperation = new Asura_Collection_DeferredOp_Clear<T>;

    if (this->m_xDeferredOperations.PushBack(pxNewOperation)) {

        return true;

    } else {

        delete pxNewOperation;
        return false;
    }
}

// match: 0x012C5310
template <typename T>
bool Asura_SortedCollection_DeferredOpMediator<T>::RegisterOperation_Erase(const KeyType &xKey) {
    typename PARENT::DeferredOp *pxNewOperation = new Asura_Collection_DeferredOp_EraseKey<T, KeyType>(xKey);

    if (this->m_xDeferredOperations.PushBack(pxNewOperation)) {

        return true;

    } else {

        delete pxNewOperation;
        return false;
    }
}


// match: 0x012C5450
template <typename T>
bool Asura_SortedCollection_DeferredOpMediator<T>::RegisterOperation_Insert(const KeyType &xKey, const DataType &xData) {
    typename PARENT::DeferredOp *pxNewOperation = new Asura_Collection_DeferredOp_InsertKeyData<T, typename T::KeyType, DataType>(xKey, xData);

    if (this->m_xDeferredOperations.PushBack(pxNewOperation)) {

        return true;

    } else {

        delete pxNewOperation;
        return false;
    }
}




























// match: 0x012B9DD0
template <typename T>
bool Asura_UnsortedCollection_DeferredOpMediator<T>::RegisterOperation_Clear() {
    typename PARENT::DeferredOp *pxNewOperation = new Asura_Collection_DeferredOp_Clear<T>;

    if (this->m_xDeferredOperations.PushBack(pxNewOperation)) {

        return true;

    } else {

        delete pxNewOperation;
        return false;
    }
}

// match: 0x012B9F00
template <typename T>
bool Asura_UnsortedCollection_DeferredOpMediator<T>::RegisterOperation_Erase(const DataType &xData) {
    typename PARENT::DeferredOp *pxNewOperation = new Asura_Collection_DeferredOp_EraseData<T, DataType>(xData);

    if (this->m_xDeferredOperations.PushBack(pxNewOperation)) {

        return true;

    } else {

        delete pxNewOperation;
        return false;
    }
}









// match: 0x012BA170
template <typename T>
bool Asura_UnsortedCollection_DeferredOpMediator<T>::RegisterOperation_PushBack(const DataType &xData) {
    typename PARENT::DeferredOp *pxNewOperation = new Asura_Collection_DeferredOp_PushBackData<T, DataType>(xData);

    if (this->m_xDeferredOperations.PushBack(pxNewOperation)) {

        return true;

    } else {

        delete pxNewOperation;
        return false;
    }
}

// match: 0x012BA040
template <typename T>
bool Asura_UnsortedCollection_DeferredOpMediator<T>::RegisterOperation_PushFront(const DataType &xData) {
    typename PARENT::DeferredOp *pxNewOperation = new Asura_Collection_DeferredOp_PushFrontData<T, DataType>(xData);

    if (this->m_xDeferredOperations.PushBack(pxNewOperation)) {

        return true;

    } else {

        delete pxNewOperation;
        return false;
    }
}












// match: 0x01284950
template <typename T>
Asura_SortedCollectionAdapter_DeferredOp<T>::Asura_SortedCollectionAdapter_DeferredOp() {
    m_xDeferredOpMediator.SetCollection(this);
}


// match: 0x012891C0
template <typename T> template <typename TParameter>
Asura_SortedCollectionAdapter_DeferredOp<T>::Asura_SortedCollectionAdapter_DeferredOp(TParameter xParameter) : PARENT(xParameter) {
    m_xDeferredOpMediator.SetCollection(this);
}













// match: 0x012AAD50
template <typename T>
Asura_SortedCollectionAdapter_DeferredOp<T>::Asura_SortedCollectionAdapter_DeferredOp(const Asura_SortedCollectionAdapter_DeferredOp<T> &xOther) : PARENT(xOther) {
    m_xDeferredOpMediator.SetCollection(this);
}




// match: 0x012AADD0
template <typename T>
Asura_SortedCollectionAdapter_DeferredOp<T> &Asura_SortedCollectionAdapter_DeferredOp<T>::operator=(const Asura_SortedCollectionAdapter_DeferredOp<T> &xOther) {
    if (this != &xOther) {

        PARENT::operator=(xOther);
    }
    return *this;
}
































// match: 0x012AAE40
template <typename T>
bool Asura_SortedCollectionAdapter_DeferredOp<T>::Insert(const KeyType xKey, const DataType &xData) {
    if (m_xDeferredOpMediator.IsIterating()) {

        return m_xDeferredOpMediator.RegisterOperation_Insert(xKey, xData);

    } else {

        return PARENT::Insert(xKey, xData);
    }
}



















// match: 0x012AAED0
template <typename T>
void Asura_SortedCollectionAdapter_DeferredOp<T>::Clear() {
    if (m_xDeferredOpMediator.IsIterating()) {

        m_xDeferredOpMediator.RegisterOperation_Clear();

    } else {

        PARENT::Clear();
    }
}














// match: 0x012AAF50
template <typename T>
bool Asura_SortedCollectionAdapter_DeferredOp<T>::Erase(Iterator &xIterator) {
    if (xIterator.IsValid()) {

        if (m_xDeferredOpMediator.IsIterating()) {

            const KeyType xKey = xIterator.GetKey();

            return m_xDeferredOpMediator.RegisterOperation_Erase(xKey);

        } else {

            return PARENT::Erase(xIterator);

        }
    } else {

        return false;
    }
}












// match: 0x0126A6F0
template <typename T>
Asura_UnsortedCollectionAdapter_DeferredOp<T>::Asura_UnsortedCollectionAdapter_DeferredOp() {
    m_xDeferredOpMediator.SetCollection(this);
}


// match: 0x0129E640
template <typename T> template <typename TParameter>
Asura_UnsortedCollectionAdapter_DeferredOp<T>::Asura_UnsortedCollectionAdapter_DeferredOp(TParameter xParameter) : PARENT(xParameter) {
    m_xDeferredOpMediator.SetCollection(this);
}













// match: 0x01298730
template <typename T>
Asura_UnsortedCollectionAdapter_DeferredOp<T>::Asura_UnsortedCollectionAdapter_DeferredOp(const Asura_UnsortedCollectionAdapter_DeferredOp<T> &xOther) : PARENT(xOther) {
    m_xDeferredOpMediator.SetCollection(this);
}




// match: 0x012987B0
template <typename T>
Asura_UnsortedCollectionAdapter_DeferredOp<T> &Asura_UnsortedCollectionAdapter_DeferredOp<T>::operator=(const Asura_UnsortedCollectionAdapter_DeferredOp<T> &xOther) {
    if (this != &xOther) {

        PARENT::operator=(xOther);
    }
    return *this;
}




// match: 0x01298820
template <typename T>
bool Asura_UnsortedCollectionAdapter_DeferredOp<T>::PushBack(const DataType &xData) {
    if (m_xDeferredOpMediator.IsIterating()) {

        return m_xDeferredOpMediator.RegisterOperation_PushBack(xData);

    } else {

        return PARENT::PushBack(xData);
    }
}

// match: 0x012988B0
template <typename T>
bool Asura_UnsortedCollectionAdapter_DeferredOp<T>::PushFront(const DataType &xData) {
    if (m_xDeferredOpMediator.IsIterating()) {

        return m_xDeferredOpMediator.RegisterOperation_PushFront(xData);

    } else {

        return PARENT::PushFront(xData);
    }
}


















// match: 0x01298940
template <typename T>
void Asura_UnsortedCollectionAdapter_DeferredOp<T>::Clear() {
    if (m_xDeferredOpMediator.IsIterating()) {

        m_xDeferredOpMediator.RegisterOperation_Clear();

    } else {

        PARENT::Clear();
    }
}

// match: 0x012989C0
template <typename T>
bool Asura_UnsortedCollectionAdapter_DeferredOp<T>::Erase(Iterator &xIterator) {
    if (xIterator.IsValid()) {

        if (m_xDeferredOpMediator.IsIterating()) {

            const DataType &xData = xIterator.GetData();

            return m_xDeferredOpMediator.RegisterOperation_Erase(xData);

        } else {

            return PARENT::Erase(xIterator);
        }

    } else {

        return false;
    }
}












// match: 0x012BA3C0
template <typename TBaseIter>
void Asura_IteratorAdapter_DeferredOp<TBaseIter>::RegisterIteration() {
    m_pxMediator->BeginIteration();
}

// match: 0x012BA420
template <typename TBaseIter>
void Asura_IteratorAdapter_DeferredOp<TBaseIter>::UnregisterIteration() {
    m_pxMediator->EndIteration();
}






// match: 0x01298D50
template <typename TBaseIter>
Asura_IteratorAdapter_DeferredOp<TBaseIter>::Asura_IteratorAdapter_DeferredOp(const Asura_IteratorAdapter_DeferredOp<TBaseIter> &xOther) : PARENT(xOther), m_pxMediator(xOther.m_pxMediator) {
    RegisterIteration();
}




// match: 0x01298CE0
template <typename TBaseIter>
Asura_IteratorAdapter_DeferredOp<TBaseIter>::Asura_IteratorAdapter_DeferredOp(DeferredOpMediator &xMediator, const PARENT &xIterator) : PARENT(xIterator), m_pxMediator(&xMediator) {
    RegisterIteration();
}




// match: 0x01298DD0
template <typename TBaseIter>
Asura_IteratorAdapter_DeferredOp<TBaseIter>::~Asura_IteratorAdapter_DeferredOp() {
    UnregisterIteration();
}





// match: 0x012BED60
template <typename TBaseIter>
const Asura_IteratorAdapter_DeferredOp<TBaseIter> &Asura_IteratorAdapter_DeferredOp<TBaseIter>::operator+=(const unsigned int uOffset) {
    PARENT::operator+=(uOffset);
    return *this;
}


// match: 0x012BEDC0
template <typename TBaseIter>
const Asura_IteratorAdapter_DeferredOp<TBaseIter> &Asura_IteratorAdapter_DeferredOp<TBaseIter>::operator-=(const unsigned int uOffset) {
    PARENT::operator-=(uOffset);
    return *this;
}


// match: 0x012BEE20
template <typename TBaseIter>
Asura_IteratorAdapter_DeferredOp<TBaseIter> Asura_IteratorAdapter_DeferredOp<TBaseIter>::operator+(const unsigned int uOffset) const {
    Asura_IteratorAdapter_DeferredOp<TBaseIter> xResult(*this);
    xResult += uOffset;
    return xResult;
}


// match: 0x012BECA0
template <typename TBaseIter>
Asura_IteratorAdapter_DeferredOp<TBaseIter> Asura_IteratorAdapter_DeferredOp<TBaseIter>::operator-(const unsigned int uOffset) const {
    Asura_IteratorAdapter_DeferredOp<TBaseIter> xResult(*this);
    xResult -= uOffset;
    return xResult;
}





// match: 0x01298E20
template <typename TBaseIter>
const Asura_IteratorAdapter_DeferredOp<TBaseIter> &Asura_IteratorAdapter_DeferredOp<TBaseIter>::operator++() {
    PARENT::operator++();
    return *this;
}


// match: 0x012BA360
template <typename TBaseIter>
const Asura_IteratorAdapter_DeferredOp<TBaseIter> &Asura_IteratorAdapter_DeferredOp<TBaseIter>::operator--() {
    PARENT::operator--();
    return *this;
}





// match: 0x012C5610
template <typename TBaseIter>
Asura_IteratorAdapter_DeferredOp<TBaseIter> Asura_IteratorAdapter_DeferredOp<TBaseIter>::operator++(int) {
    Asura_IteratorAdapter_DeferredOp<TBaseIter> xReturn(*this);
    ++(*this);
    return xReturn;
}


// match: 0x012BA2A0
template <typename TBaseIter>
Asura_IteratorAdapter_DeferredOp<TBaseIter> Asura_IteratorAdapter_DeferredOp<TBaseIter>::operator--(int) {
    Asura_IteratorAdapter_DeferredOp<TBaseIter> xReturn(*this);
    --(*this);
    return xReturn;
}
