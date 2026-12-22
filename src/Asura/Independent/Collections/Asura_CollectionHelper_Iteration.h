#pragma once

struct Asura_CollectionTag_SortedData {};
struct Asura_CollectionTag_SortedKeyData : public Asura_CollectionTag_SortedData {};
struct Asura_CollectionTag_UnsortedData {};
struct Asura_CollectionTag_UnsortedKeyData : public Asura_CollectionTag_UnsortedData {};
struct Asura_IteratorTag_Forward {};
struct Asura_IteratorTag_Bidirectional : public Asura_IteratorTag_Forward {};
struct Asura_IteratorTag_RandomAccess : public Asura_IteratorTag_Bidirectional {};

template<class Iterator> class Asura_CollectionIterator_Factory {
    Asura_CollectionIterator_Factory();
    Asura_CollectionIterator_Factory(const Asura_CollectionIterator_Factory<Iterator> &);
    ~Asura_CollectionIterator_Factory();
    Asura_CollectionIterator_Factory<Iterator> &operator=(const Asura_CollectionIterator_Factory<Iterator> &);
public:

















































    // match: 0x00CF3200
    template<class Collection>
    static Iterator CreateInvalid(Collection &xCollection) {
        return Iterator(false, xCollection);
    }

    // match: 0x00D25510
    template<class Collection>
    static Iterator Create(Collection &xCollection) {
        const bool bEmpty = xCollection.IsEmpty();

        return Iterator(!bEmpty, xCollection);
    }


    // match: 0x00D258F0
    template<class Collection, class Node>
    static Iterator Create(Collection &xCollection, Node *pxInitial) {
        if (!pxInitial) {


            return Iterator(false, xCollection);

        } else {


            return Iterator(xCollection, *pxInitial);
        }
    }
};

template <typename TBaseIter, typename TData>
class Asura_IteratorAdapter_KeyDataPair : public TBaseIter {
public:
    typedef Asura_IteratorAdapter_KeyDataPair<TBaseIter, TData> THIS_CLASS;
    typedef TBaseIter PARENT;
    typedef typename TBaseIter::CollectionType CollectionType;
    typedef typename TBaseIter::DataType KeyDataPairType;
    typedef typename KeyDataPairType::Type1 KeyType;
    typedef typename KeyDataPairType::Type2 DataType;
private:
    Asura_IteratorAdapter_KeyDataPair();
protected:
    Asura_IteratorAdapter_KeyDataPair(CollectionType &xCollection, const KeyDataPairType &xData);
    Asura_IteratorAdapter_KeyDataPair(const bool bValid, const CollectionType &xCollection);
public:










    // guess: explicit: Asura_NetDebug's copy-initialisations (0x010472B0, 0x01047420) call the conversion operator below
    // match: 0x00D01C60
    explicit Asura_IteratorAdapter_KeyDataPair(const TBaseIter &xIterator) : PARENT(xIterator) {}
    // match: 0x00D01CC0
    Asura_IteratorAdapter_KeyDataPair(const Asura_IteratorAdapter_KeyDataPair<TBaseIter, TData> &xOther) : PARENT(xOther) {}

    // match: 0x017A75F0
    Asura_IteratorAdapter_KeyDataPair<TBaseIter, TData> &operator=(const Asura_IteratorAdapter_KeyDataPair<TBaseIter, TData> &xOther) { PARENT::operator=(xOther); return *this; }
    // match: 0x01049B60
    template <typename TOtherBaseIter>
    operator Asura_IteratorAdapter_KeyDataPair<TOtherBaseIter, const TData>() const {

        return Asura_IteratorAdapter_KeyDataPair<TOtherBaseIter, const TData>(*this);
    }

    // match: 0x00D01740
    KeyType GetKey() { return PARENT::GetData().GetValue1(); }
    TData *GetDataPointer();
    // match: 0x00D017A0
    TData &GetData() { return PARENT::GetData().GetValue2(); }
};
