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
};
