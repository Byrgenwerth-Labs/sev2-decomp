#pragma once

#include "Collections/Asura_CollectionHelper_Iteration.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_Pair.h"
#include "Core/Asura_Atomic.h"

template <typename TIterator> class Asura_IteratorAdapter_DeferredOp;































// vtable: 0x019A8E4C
// vtable: 0x019A8E58
// vtable: 0x019A8E64
template <typename TCollection>
class Asura_Collection_DeferredOp_Base {
public:



    // match: 0x012CA630
    virtual ~Asura_Collection_DeferredOp_Base() {}
    virtual bool PerformOperation(TCollection &xCollection) = 0;
protected:
    Asura_Collection_DeferredOp_Base(const Asura_Collection_DeferredOp_Base<TCollection> &);



    // match: 0x012CAD40
    Asura_Collection_DeferredOp_Base() {}
    Asura_Collection_DeferredOp_Base<TCollection> &operator=(const Asura_Collection_DeferredOp_Base<TCollection> &);
};







// vtable: 0x019A8DC8
// vtable: 0x019A8DF8
// vtable: 0x019A8E28
template <typename TCollection>
class Asura_Collection_DeferredOp_Clear : public Asura_Collection_DeferredOp_Base<TCollection> {
    Asura_Collection_DeferredOp_Clear(const Asura_Collection_DeferredOp_Clear<TCollection> &);
    Asura_Collection_DeferredOp_Clear<TCollection> &operator=(const Asura_Collection_DeferredOp_Clear<TCollection> &);
public:



    // match: 0x012C9780
    Asura_Collection_DeferredOp_Clear() {}


    // match: 0x012C97E0
    virtual bool PerformOperation(TCollection &xCollection) { xCollection.Clear(); return true; }
};















// vtable: 0x019A8E88
template <typename TCollection, typename TKey>
class Asura_Collection_DeferredOp_Key : public Asura_Collection_DeferredOp_Base<TCollection> {
protected:
    TKey m_xKey;
private:
    Asura_Collection_DeferredOp_Key(const Asura_Collection_DeferredOp_Key<TCollection, TKey> &);
    Asura_Collection_DeferredOp_Key();
    Asura_Collection_DeferredOp_Key<TCollection, TKey> &operator=(const Asura_Collection_DeferredOp_Key<TCollection, TKey> &);
protected:






    // match: 0x012CAF30
    Asura_Collection_DeferredOp_Key(TKey xKey) : m_xKey(xKey) {}
};















// vtable: 0x019A8E70
// vtable: 0x019A8E7C
template <typename TCollection, typename TData>
class Asura_Collection_DeferredOp_Data : public Asura_Collection_DeferredOp_Base<TCollection> {
protected:
    const TData m_xData;
private:
    Asura_Collection_DeferredOp_Data(const Asura_Collection_DeferredOp_Data<TCollection, TData> &);
    Asura_Collection_DeferredOp_Data();
    Asura_Collection_DeferredOp_Data<TCollection, TData> &operator=(const Asura_Collection_DeferredOp_Data<TCollection, TData> &);
protected:






    // match: 0x012CAD90
    Asura_Collection_DeferredOp_Data(const TData &xData) : m_xData(xData) {}
};













// vtable: 0x019A8E34
template <typename TCollection, typename TKey>
class Asura_Collection_DeferredOp_EraseKey : public Asura_Collection_DeferredOp_Key<TCollection, TKey> {
    Asura_Collection_DeferredOp_EraseKey(const Asura_Collection_DeferredOp_EraseKey<TCollection, TKey> &);
    Asura_Collection_DeferredOp_EraseKey();
    Asura_Collection_DeferredOp_EraseKey<TCollection, TKey> &operator=(const Asura_Collection_DeferredOp_EraseKey<TCollection, TKey> &);
public:
    typedef Asura_Collection_DeferredOp_Key<TCollection, TKey> PARENT;




    // match: 0x012C9F60
    Asura_Collection_DeferredOp_EraseKey(TKey xKey) : PARENT(xKey) {}


    // match: 0x012C9FD0
    virtual bool PerformOperation(TCollection &xCollection) { return xCollection.Erase(this->m_xKey); }
};















// vtable: 0x019A8DD4
// vtable: 0x019A8E04
template <typename TCollection, typename TData>
class Asura_Collection_DeferredOp_EraseData : public Asura_Collection_DeferredOp_Data<TCollection, TData> {
    Asura_Collection_DeferredOp_EraseData(const Asura_Collection_DeferredOp_EraseData<TCollection, TData> &);
    Asura_Collection_DeferredOp_EraseData();
    Asura_Collection_DeferredOp_EraseData<TCollection, TData> &operator=(const Asura_Collection_DeferredOp_EraseData<TCollection, TData> &);
public:
    typedef Asura_Collection_DeferredOp_Data<TCollection, TData> PARENT;




    // match: 0x012C9840
    Asura_Collection_DeferredOp_EraseData(TData xData) : PARENT(xData) {}


    // match: 0x012C98B0
    virtual bool PerformOperation(TCollection &xCollection) { return xCollection.FindAndErase(this->m_xData); }
};
















































// vtable: 0x019A8E40
template <typename TCollection, typename TKey, typename TData>
class Asura_Collection_DeferredOp_InsertKeyData : public Asura_Collection_DeferredOp_Key<TCollection, TKey> {
    const TData &m_xData;
    Asura_Collection_DeferredOp_InsertKeyData(const Asura_Collection_DeferredOp_InsertKeyData<TCollection, TKey, TData> &);
    Asura_Collection_DeferredOp_InsertKeyData();
    Asura_Collection_DeferredOp_InsertKeyData<TCollection, TKey, TData> &operator=(const Asura_Collection_DeferredOp_InsertKeyData<TCollection, TKey, TData> &);
public:
    typedef Asura_Collection_DeferredOp_Key<TCollection, TKey> PARENT;





    // match: 0x012CA030
    Asura_Collection_DeferredOp_InsertKeyData(TKey xKey, const TData &xData) : PARENT(xKey), m_xData(xData) {}


    // match: 0x012CA0A0
    virtual bool PerformOperation(TCollection &xCollection) { return xCollection.Insert(this->m_xKey, m_xData); }
};

















// vtable: 0x019A8DEC
// vtable: 0x019A8E1C
template <typename TCollection, typename TData>
class Asura_Collection_DeferredOp_PushBackData : public Asura_Collection_DeferredOp_Data<TCollection, TData> {
    Asura_Collection_DeferredOp_PushBackData(const Asura_Collection_DeferredOp_PushBackData<TCollection, TData> &);
    Asura_Collection_DeferredOp_PushBackData();
    Asura_Collection_DeferredOp_PushBackData<TCollection, TData> &operator=(const Asura_Collection_DeferredOp_PushBackData<TCollection, TData> &);
public:
    typedef Asura_Collection_DeferredOp_Data<TCollection, TData> PARENT;




    // match: 0x012C99E0
    Asura_Collection_DeferredOp_PushBackData(const TData &xData) : PARENT(xData) {}


    // match: 0x012C9A50
    virtual bool PerformOperation(TCollection &xCollection) { return xCollection.PushBack(this->m_xData); }
};














// vtable: 0x019A8DE0
// vtable: 0x019A8E10
template <typename TCollection, typename TData>
class Asura_Collection_DeferredOp_PushFrontData : public Asura_Collection_DeferredOp_Data<TCollection, TData> {
    Asura_Collection_DeferredOp_PushFrontData(const Asura_Collection_DeferredOp_PushFrontData<TCollection, TData> &);
    Asura_Collection_DeferredOp_PushFrontData();
    Asura_Collection_DeferredOp_PushFrontData<TCollection, TData> &operator=(const Asura_Collection_DeferredOp_PushFrontData<TCollection, TData> &);
public:
    typedef Asura_Collection_DeferredOp_Data<TCollection, TData> PARENT;




    // match: 0x012C9910
    Asura_Collection_DeferredOp_PushFrontData(const TData &xData) : PARENT(xData) {}


    // match: 0x012C9980
    virtual bool PerformOperation(TCollection &xCollection) { return xCollection.PushFront(this->m_xData); }
};

















template <typename TCollection>
class Asura_Collection_DeferredOpMediator_Base {
public:
    typedef TCollection CollectionType;
    typedef Asura_Collection_DeferredOp_Base<TCollection> DeferredOp;
    typedef Asura_Collection_LinkedList<DeferredOp *> DeferredOpCollection;

    bool BeginIteration();
    bool EndIteration();








    // match: 0x012B1FD0
    bool IsIterating() const { return m_uNumIterations > 0; }
    // match: 0x0128F4C0
    void SetCollection(TCollection *pxCollection) { m_pxCollection = pxCollection; }
    const TCollection *GetCollection() const;
    TCollection *GetCollection();
protected:
    TCollection *m_pxCollection;
    unsigned int m_uNumIterations;
    DeferredOpCollection m_xDeferredOperations;







    // match: 0x01294510
    Asura_Collection_DeferredOpMediator_Base() : m_pxCollection(NULL), m_uNumIterations(0) {}
    ~Asura_Collection_DeferredOpMediator_Base();
private:
    Asura_Collection_DeferredOpMediator_Base(const Asura_Collection_DeferredOpMediator_Base<TCollection> &);
    Asura_Collection_DeferredOpMediator_Base<TCollection> &operator=(const Asura_Collection_DeferredOpMediator_Base<TCollection> &);
};











template <typename TCollection>
class Asura_SortedCollection_DeferredOpMediator : public Asura_Collection_DeferredOpMediator_Base<TCollection> {
public:
    typedef Asura_SortedCollection_DeferredOpMediator<TCollection> THIS_CLASS;
    typedef Asura_Collection_DeferredOpMediator_Base<TCollection> PARENT;
    typedef TCollection CollectionType;
    typedef typename TCollection::KeyType KeyType;
    typedef typename TCollection::DataType DataType;
    typedef typename TCollection::SerialisationDataType SerialisationDataType;
    typedef Asura_Collection_DeferredOp_Base<TCollection> DeferredOp;
    typedef Asura_Collection_LinkedList<DeferredOp *> DeferredOpCollection;








    // match: 0x01291BA0
    Asura_SortedCollection_DeferredOpMediator() {}

    bool RegisterOperation_Clear();
    bool RegisterOperation_Erase(const KeyType &xKey);
    bool RegisterOperation_Insert(const KeyType &xKey, const DataType &xData);
    bool RegisterOperation_Insert(const SerialisationDataType &xData);
private:
    Asura_SortedCollection_DeferredOpMediator(const THIS_CLASS &);
    THIS_CLASS &operator=(const THIS_CLASS &);
};
















template <typename TCollection>
class Asura_UnsortedCollection_DeferredOpMediator : public Asura_Collection_DeferredOpMediator_Base<TCollection> {
public:
    typedef Asura_UnsortedCollection_DeferredOpMediator<TCollection> THIS_CLASS;
    typedef Asura_Collection_DeferredOpMediator_Base<TCollection> PARENT;
    typedef TCollection CollectionType;
    typedef typename TCollection::DataType DataType;
    typedef Asura_Collection_DeferredOp_Base<TCollection> DeferredOp;
    typedef Asura_Collection_LinkedList<DeferredOp *> DeferredOpCollection;










    // match: 0x0128F460
    Asura_UnsortedCollection_DeferredOpMediator() {}

    bool RegisterOperation_Clear();
    bool RegisterOperation_Erase(const DataType &xData);
    bool RegisterOperation_Insert(typename TCollection::Iterator &xIterator, const DataType &xData);
    bool RegisterOperation_PushFront(const DataType &xData);
    bool RegisterOperation_PushBack(const DataType &xData);
private:
    Asura_UnsortedCollection_DeferredOpMediator(const THIS_CLASS &);
    THIS_CLASS &operator=(const THIS_CLASS &);
};




































template <typename TCollection>
class Asura_SortedCollectionAdapter_DeferredOp : public TCollection {
public:
    typedef Asura_SortedCollectionAdapter_DeferredOp<TCollection> THIS_CLASS;
    typedef TCollection PARENT;
    typedef typename TCollection::KeyType KeyType;
    typedef typename TCollection::DataType DataType;
    typedef typename TCollection::SerialisationDataType SerialisationDataType;
    typedef typename TCollection::CategoryType CategoryType;
    typedef Asura_IteratorAdapter_DeferredOp<typename TCollection::Iterator> Iterator;
    typedef Asura_IteratorAdapter_DeferredOp<typename TCollection::ConstIterator> ConstIterator;
    typedef Asura_IteratorAdapter_DeferredOp<typename TCollection::SaveIterator> SaveIterator;
    typedef Asura_SortedCollection_DeferredOpMediator<TCollection> DeferredOpMediator;
    typedef typename Asura_Collection_Vector_Param<KeyType>::Type KeyParamType;

    Asura_SortedCollectionAdapter_DeferredOp();
    template <typename TParameter> explicit Asura_SortedCollectionAdapter_DeferredOp(TParameter xParameter);
    Asura_SortedCollectionAdapter_DeferredOp(const THIS_CLASS &xOther);
    THIS_CLASS &operator=(const THIS_CLASS &xOther);

    bool Insert(KeyParamType xKey, const DataType &xData);
    bool Insert(const SerialisationDataType &xData);
    Iterator InsertReturningIterator(KeyParamType xKey, const DataType &xData);
    Iterator InsertReturningIterator(const SerialisationDataType &xData);
    void Clear();
    bool Erase(KeyParamType xKey);
    bool Erase(Iterator &xIterator);

    ConstIterator FindIterator(KeyParamType xKey) const;






















    // match: 0x01294EC0
    Iterator FindIterator(KeyParamType xKey) { return Iterator(m_xDeferredOpMediator, PARENT::FindIterator(xKey)); }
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
protected:
    mutable DeferredOpMediator m_xDeferredOpMediator;
};



























template <typename TCollection>
class Asura_UnsortedCollectionAdapter_DeferredOp : public TCollection {
public:
    typedef Asura_UnsortedCollectionAdapter_DeferredOp<TCollection> THIS_CLASS;
    typedef TCollection PARENT;
    typedef typename TCollection::DataType DataType;
    typedef typename TCollection::SerialisationDataType SerialisationDataType;
    typedef typename TCollection::CategoryType CategoryType;
    typedef Asura_IteratorAdapter_DeferredOp<typename TCollection::Iterator> Iterator;
    typedef Asura_IteratorAdapter_DeferredOp<typename TCollection::ConstIterator> ConstIterator;
    typedef Asura_IteratorAdapter_DeferredOp<typename TCollection::SaveIterator> SaveIterator;
    typedef Asura_UnsortedCollection_DeferredOpMediator<TCollection> DeferredOpMediator;

    Asura_UnsortedCollectionAdapter_DeferredOp();
    template <typename TParameter> explicit Asura_UnsortedCollectionAdapter_DeferredOp(TParameter xParameter);
    Asura_UnsortedCollectionAdapter_DeferredOp(const THIS_CLASS &xOther);
    THIS_CLASS &operator=(const THIS_CLASS &xOther);

    bool PushBack(const DataType &xData);
    bool PushFront(const DataType &xData);
    bool Insert(Iterator &xIterator, const DataType &xData);





















    // match: 0x012944B0
    bool Insert(const DataType &xData) { return PushBack(xData); }
    void Clear();
    bool PopBack();
    bool PopFront();
    bool Erase(Iterator &xIterator);
    ConstIterator FindIterator(const DataType &xTarget) const;

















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
protected:
    mutable DeferredOpMediator m_xDeferredOpMediator;
};















template <typename TIterator>
class Asura_IteratorAdapter_DeferredOp : public TIterator {
    template <typename TOtherIterator> friend class Asura_IteratorAdapter_DeferredOp;
    template <typename TCollection> friend class Asura_SortedCollectionAdapter_DeferredOp;
    template <typename TCollection> friend class Asura_UnsortedCollectionAdapter_DeferredOp;
public:
    typedef Asura_IteratorAdapter_DeferredOp<TIterator> THIS_CLASS;
    typedef TIterator PARENT;
    typedef typename TIterator::CollectionType CollectionType;
    typedef typename TIterator::DataType DataType;
    typedef Asura_Collection_DeferredOpMediator_Base<CollectionType> DeferredOpMediator;

    Asura_IteratorAdapter_DeferredOp();
    Asura_IteratorAdapter_DeferredOp(const THIS_CLASS &xOther);
    ~Asura_IteratorAdapter_DeferredOp();













    // match: 0x012B2650
    THIS_CLASS &operator=(const THIS_CLASS &xOther) { PARENT::operator=(xOther); return *this; }

    // match: 0x012B3020
    int operator-(const THIS_CLASS &xOther) const { return PARENT::operator-(xOther); }

    const THIS_CLASS &operator+=(const unsigned int uOffset);
    const THIS_CLASS &operator-=(const unsigned int uOffset);
    THIS_CLASS operator+(const unsigned int uOffset) const;
    THIS_CLASS operator-(const unsigned int uOffset) const;
    const THIS_CLASS &operator++();
    const THIS_CLASS &operator--();
    THIS_CLASS operator++(int);
    THIS_CLASS operator--(int);






    // match: 0x01298F50
    template <typename TOtherIterator>
    operator Asura_IteratorAdapter_DeferredOp<TOtherIterator>() const
    {

        return Asura_IteratorAdapter_DeferredOp<TOtherIterator>(*m_pxMediator, *this);
    }
protected:
    Asura_IteratorAdapter_DeferredOp(DeferredOpMediator &xMediator, const PARENT &xIterator);
    void RegisterIteration();
    void UnregisterIteration();

    DeferredOpMediator *m_pxMediator;
};






























// match: 0x0126A640
template <typename TCollection>
Asura_Collection_DeferredOpMediator_Base<TCollection>::~Asura_Collection_DeferredOpMediator_Base()
{
    ASURA_ASSERT((m_uNumIterations == 0), "Iterations are still in progress when destroying collection.");
}



// match: 0x012CBC90
template <typename TCollection>
bool Asura_Collection_DeferredOpMediator_Base<TCollection>::BeginIteration()
{



    Asura_Atomic::Increment(m_uNumIterations);
    return true;
}



// match: 0x012CBCF0
template <typename TCollection>
bool Asura_Collection_DeferredOpMediator_Base<TCollection>::EndIteration()
{

    if (m_uNumIterations > 0)
    {

        Asura_Atomic::Decrement(m_uNumIterations);

        if (m_uNumIterations == 0)
        {
            typename DeferredOpCollection::Iterator xIterator = m_xDeferredOperations.BeginIteration();


            while (xIterator.IsIterating())
            {
                DeferredOp *pxDeferredOperation = xIterator.GetData();

                if (pxDeferredOperation == NULL)
                {
                    m_xDeferredOperations.Erase(xIterator);
                }
                else
                {

                    if (pxDeferredOperation->PerformOperation(*m_pxCollection))
                    {
                        delete pxDeferredOperation;
                        m_xDeferredOperations.Erase(xIterator);
                    }
                    else
                    {
                        xIterator.Next();
                    }
                }
            }
        }
        return true;
    }
    else
    {
        ASURA_ASSERT(false, "Mismatch between called to BeginIteration() and EndIteration().");
        return false;
    }
}











// match: 0x012C51E0
template <typename TCollection>
bool Asura_SortedCollection_DeferredOpMediator<TCollection>::RegisterOperation_Clear()
{
    DeferredOp *pxNewOperation = new Asura_Collection_DeferredOp_Clear<TCollection>;

    if (this->m_xDeferredOperations.PushBack(pxNewOperation))
    {
        return true;
    }
    else
    {
        delete pxNewOperation;
        return false;
    }
}
// match: 0x012C5310
template <typename TCollection>
bool Asura_SortedCollection_DeferredOpMediator<TCollection>::RegisterOperation_Erase(const KeyType &xKey)
{
    DeferredOp *pxNewOperation = new Asura_Collection_DeferredOp_EraseKey<TCollection, KeyType>(xKey);

    if (this->m_xDeferredOperations.PushBack(pxNewOperation))
    {
        return true;
    }
    else
    {
        delete pxNewOperation;
        return false;
    }
}

// match: 0x012C5450
template <typename TCollection>
bool Asura_SortedCollection_DeferredOpMediator<TCollection>::RegisterOperation_Insert(const KeyType &xKey, const DataType &xData)
{
    DeferredOp *pxNewOperation = new Asura_Collection_DeferredOp_InsertKeyData<TCollection, typename TCollection::KeyType, DataType>(xKey, xData);

    if (this->m_xDeferredOperations.PushBack(pxNewOperation))
    {
        return true;
    }
    else
    {
        delete pxNewOperation;
        return false;
    }
}



























// match: 0x012B9DD0
template <typename TCollection>
bool Asura_UnsortedCollection_DeferredOpMediator<TCollection>::RegisterOperation_Clear()
{
    DeferredOp *pxNewOperation = new Asura_Collection_DeferredOp_Clear<TCollection>;

    if (this->m_xDeferredOperations.PushBack(pxNewOperation))
    {
        return true;
    }
    else
    {
        delete pxNewOperation;
        return false;
    }
}
// match: 0x012B9F00
template <typename TCollection>
bool Asura_UnsortedCollection_DeferredOpMediator<TCollection>::RegisterOperation_Erase(const DataType &xData)
{
    DeferredOp *pxNewOperation = new Asura_Collection_DeferredOp_EraseData<TCollection, DataType>(xData);

    if (this->m_xDeferredOperations.PushBack(pxNewOperation))
    {
        return true;
    }
    else
    {
        delete pxNewOperation;
        return false;
    }
}








// match: 0x012BA170
template <typename TCollection>
bool Asura_UnsortedCollection_DeferredOpMediator<TCollection>::RegisterOperation_PushBack(const DataType &xData)
{
    DeferredOp *pxNewOperation = new Asura_Collection_DeferredOp_PushBackData<TCollection, DataType>(xData);

    if (this->m_xDeferredOperations.PushBack(pxNewOperation))
    {
        return true;
    }
    else
    {
        delete pxNewOperation;
        return false;
    }
}
// match: 0x012BA040
template <typename TCollection>
bool Asura_UnsortedCollection_DeferredOpMediator<TCollection>::RegisterOperation_PushFront(const DataType &xData)
{
    DeferredOp *pxNewOperation = new Asura_Collection_DeferredOp_PushFrontData<TCollection, DataType>(xData);

    if (this->m_xDeferredOperations.PushBack(pxNewOperation))
    {
        return true;
    }
    else
    {
        delete pxNewOperation;
        return false;
    }
}











// match: 0x01284950
template <typename TCollection>
Asura_SortedCollectionAdapter_DeferredOp<TCollection>::Asura_SortedCollectionAdapter_DeferredOp()
{
    m_xDeferredOpMediator.SetCollection(this);
}
// match: 0x012891C0
template <typename TCollection> template <typename TParameter>
Asura_SortedCollectionAdapter_DeferredOp<TCollection>::Asura_SortedCollectionAdapter_DeferredOp(TParameter xParameter)
    : PARENT(xParameter)
{
    m_xDeferredOpMediator.SetCollection(this);
}











// match: 0x012AAD50
template <typename TCollection>
Asura_SortedCollectionAdapter_DeferredOp<TCollection>::Asura_SortedCollectionAdapter_DeferredOp(const THIS_CLASS &xOther)
    : PARENT(xOther)
{
    m_xDeferredOpMediator.SetCollection(this);
}



// match: 0x012AADD0
template <typename TCollection>
Asura_SortedCollectionAdapter_DeferredOp<TCollection> &Asura_SortedCollectionAdapter_DeferredOp<TCollection>::operator=(const THIS_CLASS &xOther)
{
    if (this != &xOther)
    {
        PARENT::operator=(xOther);
    }
    return *this;
}































// match: 0x012AAE40
template <typename TCollection>
bool Asura_SortedCollectionAdapter_DeferredOp<TCollection>::Insert(KeyParamType xKey, const DataType &xData)
{
    if (m_xDeferredOpMediator.IsIterating())
    {
        return m_xDeferredOpMediator.RegisterOperation_Insert(xKey, xData);
    }
    else
    {
        return PARENT::Insert(xKey, xData);
    }
}


















// match: 0x012AAED0
template <typename TCollection>
void Asura_SortedCollectionAdapter_DeferredOp<TCollection>::Clear()
{
    if (m_xDeferredOpMediator.IsIterating())
    {
        m_xDeferredOpMediator.RegisterOperation_Clear();
    }
    else
    {
        PARENT::Clear();
    }
}













// match: 0x012AAF50
template <typename TCollection>
bool Asura_SortedCollectionAdapter_DeferredOp<TCollection>::Erase(Iterator &xIterator)
{
    if (xIterator.IsValid())
    {
        if (m_xDeferredOpMediator.IsIterating())
        {
            const KeyType xKey = xIterator.GetKey();

            return m_xDeferredOpMediator.RegisterOperation_Erase(xKey);
        }
        else
        {
            return PARENT::Erase(xIterator);
        }
    }
    else
    {
        return false;
    }
}











// match: 0x0126A6F0
template <typename TCollection>
Asura_UnsortedCollectionAdapter_DeferredOp<TCollection>::Asura_UnsortedCollectionAdapter_DeferredOp()
{
    m_xDeferredOpMediator.SetCollection(this);
}
// match: 0x0129E640
template <typename TCollection> template <typename TParameter>
Asura_UnsortedCollectionAdapter_DeferredOp<TCollection>::Asura_UnsortedCollectionAdapter_DeferredOp(TParameter xParameter)
    : PARENT(xParameter)
{
    m_xDeferredOpMediator.SetCollection(this);
}











// match: 0x01298730
template <typename TCollection>
Asura_UnsortedCollectionAdapter_DeferredOp<TCollection>::Asura_UnsortedCollectionAdapter_DeferredOp(const THIS_CLASS &xOther)
    : PARENT(xOther)
{
    m_xDeferredOpMediator.SetCollection(this);
}



// match: 0x012987B0
template <typename TCollection>
Asura_UnsortedCollectionAdapter_DeferredOp<TCollection> &Asura_UnsortedCollectionAdapter_DeferredOp<TCollection>::operator=(const THIS_CLASS &xOther)
{
    if (this != &xOther)
    {
        PARENT::operator=(xOther);
    }
    return *this;
}



// match: 0x01298820
template <typename TCollection>
bool Asura_UnsortedCollectionAdapter_DeferredOp<TCollection>::PushBack(const DataType &xData)
{
    if (m_xDeferredOpMediator.IsIterating())
    {
        return m_xDeferredOpMediator.RegisterOperation_PushBack(xData);
    }
    else
    {
        return PARENT::PushBack(xData);
    }
}
// match: 0x012988B0
template <typename TCollection>
bool Asura_UnsortedCollectionAdapter_DeferredOp<TCollection>::PushFront(const DataType &xData)
{
    if (m_xDeferredOpMediator.IsIterating())
    {
        return m_xDeferredOpMediator.RegisterOperation_PushFront(xData);
    }
    else
    {
        return PARENT::PushFront(xData);
    }
}

















// match: 0x01298940
template <typename TCollection>
void Asura_UnsortedCollectionAdapter_DeferredOp<TCollection>::Clear()
{
    if (m_xDeferredOpMediator.IsIterating())
    {
        m_xDeferredOpMediator.RegisterOperation_Clear();
    }
    else
    {
        PARENT::Clear();
    }
}
// match: 0x012989C0
template <typename TCollection>
bool Asura_UnsortedCollectionAdapter_DeferredOp<TCollection>::Erase(Iterator &xIterator)
{
    if (xIterator.IsValid())
    {
        if (m_xDeferredOpMediator.IsIterating())
        {
            const DataType &xData = xIterator.GetData();

            return m_xDeferredOpMediator.RegisterOperation_Erase(xData);
        }
        else
        {
            return PARENT::Erase(xIterator);
        }
    }
    else
    {
        return false;
    }
}











// match: 0x012BA3C0
template <typename TIterator>
void Asura_IteratorAdapter_DeferredOp<TIterator>::RegisterIteration()
{
    m_pxMediator->BeginIteration();
}
// match: 0x012BA420
template <typename TIterator>
void Asura_IteratorAdapter_DeferredOp<TIterator>::UnregisterIteration()
{
    m_pxMediator->EndIteration();
}




// match: 0x01298D50
template <typename TIterator>
Asura_IteratorAdapter_DeferredOp<TIterator>::Asura_IteratorAdapter_DeferredOp(const THIS_CLASS &xOther)
    : PARENT(xOther), m_pxMediator(xOther.m_pxMediator)
{
    RegisterIteration();
}


// match: 0x01298CE0
template <typename TIterator>
Asura_IteratorAdapter_DeferredOp<TIterator>::Asura_IteratorAdapter_DeferredOp(DeferredOpMediator &xMediator, const PARENT &xIterator)
    : PARENT(xIterator), m_pxMediator(&xMediator)
{
    RegisterIteration();
}



// match: 0x01298DD0
template <typename TIterator>
Asura_IteratorAdapter_DeferredOp<TIterator>::~Asura_IteratorAdapter_DeferredOp()
{
    UnregisterIteration();
}




// match: 0x012BED60
template <typename TIterator>
const Asura_IteratorAdapter_DeferredOp<TIterator> &Asura_IteratorAdapter_DeferredOp<TIterator>::operator+=(const unsigned int uOffset)
{
    PARENT::operator+=(uOffset);
    return *this;
}

// match: 0x012BEDC0
template <typename TIterator>
const Asura_IteratorAdapter_DeferredOp<TIterator> &Asura_IteratorAdapter_DeferredOp<TIterator>::operator-=(const unsigned int uOffset)
{
    PARENT::operator-=(uOffset);
    return *this;
}

// match: 0x012BEE20
template <typename TIterator>
Asura_IteratorAdapter_DeferredOp<TIterator> Asura_IteratorAdapter_DeferredOp<TIterator>::operator+(const unsigned int uOffset) const
{
    THIS_CLASS xResult(*this);
    xResult += uOffset;
    return xResult;
}

// match: 0x012BECA0
template <typename TIterator>
Asura_IteratorAdapter_DeferredOp<TIterator> Asura_IteratorAdapter_DeferredOp<TIterator>::operator-(const unsigned int uOffset) const
{
    THIS_CLASS xResult(*this);
    xResult -= uOffset;
    return xResult;
}




// match: 0x01298E20
template <typename TIterator>
const Asura_IteratorAdapter_DeferredOp<TIterator> &Asura_IteratorAdapter_DeferredOp<TIterator>::operator++()
{
    PARENT::operator++();
    return *this;
}

// match: 0x012BA360
template <typename TIterator>
const Asura_IteratorAdapter_DeferredOp<TIterator> &Asura_IteratorAdapter_DeferredOp<TIterator>::operator--()
{
    PARENT::operator--();
    return *this;
}




// match: 0x012C5610
template <typename TIterator>
Asura_IteratorAdapter_DeferredOp<TIterator> Asura_IteratorAdapter_DeferredOp<TIterator>::operator++(int)
{
    THIS_CLASS xReturn(*this);
    ++*this;
    return xReturn;
}

// match: 0x012BA2A0
template <typename TIterator>
Asura_IteratorAdapter_DeferredOp<TIterator> Asura_IteratorAdapter_DeferredOp<TIterator>::operator--(int)
{
    THIS_CLASS xReturn(*this);
    --*this;
    return xReturn;
}

namespace Asura_CollectionHelper_Serialisation {
namespace Implementation {

template <typename TCollection>
struct BeginWritingCollection<Asura_UnsortedCollectionAdapter_DeferredOp<TCollection> > : public BeginWritingCollection<TCollection> {
};

template <typename TCollection>
struct EndWritingCollection<Asura_UnsortedCollectionAdapter_DeferredOp<TCollection> > : public EndWritingCollection<TCollection> {
};

template <typename TCollection>
struct BeginReadingCollection<Asura_UnsortedCollectionAdapter_DeferredOp<TCollection> > : public BeginReadingCollection<TCollection> {
};

template <typename TCollection>
struct EndReadingCollection<Asura_UnsortedCollectionAdapter_DeferredOp<TCollection> > : public EndReadingCollection<TCollection> {
};

template <typename TCollection, typename TData>
struct InsertReadDataIntoCollection<Asura_UnsortedCollectionAdapter_DeferredOp<TCollection>, TData> : public InsertReadDataIntoCollection<TCollection, TData> {
};

template <typename TCollection>
struct BeginWritingCollection<Asura_SortedCollectionAdapter_DeferredOp<TCollection> > : public BeginWritingCollection<TCollection> {
};

template <typename TCollection>
struct EndWritingCollection<Asura_SortedCollectionAdapter_DeferredOp<TCollection> > : public EndWritingCollection<TCollection> {
};

template <typename TCollection>
struct BeginReadingCollection<Asura_SortedCollectionAdapter_DeferredOp<TCollection> > : public BeginReadingCollection<TCollection> {
};

template <typename TCollection>
struct EndReadingCollection<Asura_SortedCollectionAdapter_DeferredOp<TCollection> > : public EndReadingCollection<TCollection> {
};

template <typename TCollection, typename TData>
struct InsertReadDataIntoCollection<Asura_SortedCollectionAdapter_DeferredOp<TCollection>, TData> : public InsertReadDataIntoCollection<TCollection, TData> {
};
}
}
