#pragma once

template <class CollectionType>
class Asura_Iterator_RandomAccess;

template <class TCollection>
class Asura_ConstIterator_RandomAccess {
public:
    typedef Asura_ConstIterator_RandomAccess<TCollection> THIS_CLASS;
    typedef TCollection CollectionType;
    typedef typename TCollection::DataType DataType;

    Asura_ConstIterator_RandomAccess();
    Asura_ConstIterator_RandomAccess(const Asura_ConstIterator_RandomAccess<TCollection> &);
    bool operator==(const THIS_CLASS &) const;
    bool operator!=(const THIS_CLASS &) const;
    void Next();
    void Previous();
    const TCollection *GetCollection() const;
    const DataType *GetDataPointer() const;
    const DataType &GetData() const;
    bool IsIterating() const;
    bool IsDone() const;
    bool IsValid() const;
    bool IsInvalid() const;

protected:
    union {
        const TCollection *m_pxConstCollection;
        TCollection *m_pxCollection;
    };
    unsigned int m_uCurrent;
};

template <class TCollection>
class Asura_Iterator_RandomAccess : public Asura_ConstIterator_RandomAccess<TCollection> {
public:
    typedef Asura_Iterator_RandomAccess<TCollection> THIS_CLASS;
    typedef Asura_ConstIterator_RandomAccess<TCollection> PARENT;
    typedef TCollection CollectionType;
    typedef typename TCollection::DataType DataType;

    Asura_Iterator_RandomAccess();
    Asura_Iterator_RandomAccess(const Asura_Iterator_RandomAccess<TCollection> &);
    THIS_CLASS &operator=(const THIS_CLASS &);
    DataType *GetDataPointer() const;
    DataType &GetData() const;
};
