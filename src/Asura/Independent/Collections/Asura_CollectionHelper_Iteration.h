#pragma once

struct Asura_CollectionTag_UnsortedData {};
struct Asura_IteratorTag_Forward {};
struct Asura_IteratorTag_Bidirectional : public Asura_IteratorTag_Forward {};

template<class Iterator>
class Asura_CollectionIterator_Factory {
public:
























































    // match: 0x00CBBC00
    template <class Collection>
    static Iterator CreateInvalid(Collection &xCollection)
    {
        return Iterator(false, xCollection);
    }

    // match: 0x00D4FAB0
    template <class Collection>
    static Iterator Create(Collection &xCollection)
    {
        const bool bIsEmpty = xCollection.IsEmpty();
        return Iterator(!bIsEmpty, xCollection);
    }



    // match: 0x01211A80
    template <class Collection, class Data>
    static Iterator Create(Collection &xCollection, Data *pxInitial)
    {
        if (pxInitial == NULL) {
            return Iterator(false, xCollection);
        } else {
            return Iterator(xCollection, *pxInitial);
        }
    }
};
