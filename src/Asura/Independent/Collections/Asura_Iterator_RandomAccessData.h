#pragma once

template <class CollectionType>
class Asura_Iterator_RandomAccess;

template <class CollectionType>
class Asura_ConstIterator_RandomAccess {
public:
    typedef Asura_ConstIterator_RandomAccess<CollectionType> THIS_CLASS;
    typedef typename CollectionType::DataType DataType;

    bool operator==(const THIS_CLASS &) const;
    bool operator!=(const THIS_CLASS &) const;
    void Next();
    void Previous();
    const CollectionType *GetCollection() const;
    const DataType *GetDataPointer() const;
    const DataType &GetData() const;
    bool IsIterating() const;
    bool IsDone() const;
    bool IsValid() const;
    bool IsInvalid() const;

protected:
    union {
        const CollectionType *m_pxConstCollection;
        CollectionType *m_pxCollection;
    };
    unsigned int m_uCurrent;
};

template <class CollectionType>
class Asura_Iterator_RandomAccess : public Asura_ConstIterator_RandomAccess<CollectionType> {
public:
    typedef Asura_Iterator_RandomAccess<CollectionType> THIS_CLASS;
    typedef Asura_ConstIterator_RandomAccess<CollectionType> PARENT;
    typedef typename CollectionType::DataType DataType;

    Asura_Iterator_RandomAccess();
    Asura_Iterator_RandomAccess(const THIS_CLASS &);
    THIS_CLASS &operator=(const THIS_CLASS &);
    DataType *GetDataPointer() const;
    DataType &GetData() const;
};
