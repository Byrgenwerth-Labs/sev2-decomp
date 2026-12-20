#pragma once

struct Asura_CollectionTag_UnsortedData {};
struct Asura_IteratorTag_Forward {};
struct Asura_IteratorTag_Bidirectional : public Asura_IteratorTag_Forward {};

template<class Iterator> class Asura_CollectionIterator_Factory;

template <typename IteratorType, typename AdapterDataType>
class Asura_IteratorAdapter_KeyDataPair : public IteratorType {
public:
    typedef Asura_IteratorAdapter_KeyDataPair<IteratorType, AdapterDataType> THIS_CLASS;
    typedef IteratorType PARENT;
    typedef AdapterDataType DataType;
    Asura_IteratorAdapter_KeyDataPair();
    Asura_IteratorAdapter_KeyDataPair(const THIS_CLASS &);
    Asura_IteratorAdapter_KeyDataPair(const IteratorType &);
    THIS_CLASS &operator=(const THIS_CLASS &);
    AdapterDataType *GetDataPointer();
    AdapterDataType &GetData();
};
