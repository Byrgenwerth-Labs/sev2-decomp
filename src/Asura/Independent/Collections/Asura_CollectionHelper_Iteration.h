#pragma once

struct Asura_CollectionTag_UnsortedData {};
struct Asura_IteratorTag_Forward {};
struct Asura_IteratorTag_Bidirectional : public Asura_IteratorTag_Forward {};
struct Asura_IteratorTag_RandomAccess : public Asura_IteratorTag_Bidirectional {};

template<class Iterator> class Asura_CollectionIterator_Factory;

template <typename TBaseIter, typename TData>
class Asura_IteratorAdapter_KeyDataPair : public TBaseIter {
public:
    typedef Asura_IteratorAdapter_KeyDataPair<TBaseIter, TData> THIS_CLASS;
    typedef TBaseIter PARENT;
    typedef typename TBaseIter::CollectionType CollectionType;
    typedef typename TBaseIter::DataType KeyDataPairType;
    typedef typename KeyDataPairType::Type1 KeyType;
    typedef TData DataType;

    // match: 0x00D01CC0
    Asura_IteratorAdapter_KeyDataPair(const Asura_IteratorAdapter_KeyDataPair<TBaseIter, TData> &xOther) : PARENT(xOther) {}
    // match: 0x00D01C60
    Asura_IteratorAdapter_KeyDataPair(const TBaseIter &xIterator) : PARENT(xIterator) {}
    Asura_IteratorAdapter_KeyDataPair<TBaseIter, TData> &operator=(const Asura_IteratorAdapter_KeyDataPair<TBaseIter, TData> &);
    // match: 0x00D01740
    KeyType GetKey() { return PARENT::GetData().GetValue1(); }
    TData *GetDataPointer();
    // match: 0x00D017A0
    TData &GetData() { return PARENT::GetData().GetValue2(); }
};




















































template<class Iterator>
class Asura_CollectionIterator_Factory {
public:
    // match: 0x00CF3200
    template<class Collection>
    static Iterator CreateInvalid(Collection &xCollection)
    {
        return Iterator(false, xCollection);
    }

    // match: 0x00D25510
    template<class Collection>
    static Iterator Create(Collection &xCollection)
    {
        const bool bEmpty = xCollection.IsEmpty();
        return Iterator(!bEmpty, xCollection);
    }

    // match: 0x00D258F0
    template<class Collection, class InitialData>
    static Iterator Create(Collection &xCollection, InitialData *pxInitial)
    {
        if (pxInitial == NULL) {
            return Iterator(false, xCollection);
        } else {
            return Iterator(xCollection, *pxInitial);
        }
    }
};
