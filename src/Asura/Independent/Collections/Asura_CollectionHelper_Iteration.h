#pragma once

struct Asura_CollectionTag_UnsortedData {};
struct Asura_IteratorTag_Forward {};
struct Asura_IteratorTag_Bidirectional : public Asura_IteratorTag_Forward {};

template<class Iterator> class Asura_CollectionIterator_Factory {
public:































































    template<class Collection>
    static Iterator Create(Collection &xCollection)
    {
        const bool bEmpty = xCollection.IsEmpty();

        return Iterator(!bEmpty, xCollection);
    }

    template<class Collection, class Node>
    static Iterator Create(Collection &xCollection, Node *pxInitial)
    {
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
    typedef TData DataType;

    Asura_IteratorAdapter_KeyDataPair();
    Asura_IteratorAdapter_KeyDataPair(const Asura_IteratorAdapter_KeyDataPair<TBaseIter, TData> &);
    explicit Asura_IteratorAdapter_KeyDataPair(const TBaseIter &);
    Asura_IteratorAdapter_KeyDataPair<TBaseIter, TData> &operator=(const Asura_IteratorAdapter_KeyDataPair<TBaseIter, TData> &);
    template <typename TOtherBaseIter>
    operator Asura_IteratorAdapter_KeyDataPair<TOtherBaseIter, const TData>() const
    {
        return Asura_IteratorAdapter_KeyDataPair<TOtherBaseIter, const TData>(*this);
    }
    KeyType GetKey();
    TData *GetDataPointer();
    TData &GetData();
};
