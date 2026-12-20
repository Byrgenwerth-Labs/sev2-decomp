#pragma once

#include "Collections/Asura_Collection_LinkedList.h"

struct Asura_CollectionTag_UnsortedData;
template <typename T> class Asura_Collection_DeferredOp_Base;
template <typename T1, typename T2> class Asura_Pair;
class Asura_String;

// pdbx: class template (4 instances in PDB)
template <typename T>
class Asura_Collection_DeferredOpMediator_Base {
public:
    typedef T CollectionType;
    bool BeginIteration();
    bool EndIteration();
    bool IsIterating() const;
    void SetCollection(T *);
    T *GetCollection();
    const T *GetCollection() const;
    typedef Asura_Collection_DeferredOp_Base<T> DeferredOp;
    typedef Asura_Collection_LinkedList<Asura_Collection_DeferredOp_Base<T> *> DeferredOpCollection;
protected:
    /* 0x0000 */ T *m_pxCollection;
    /* 0x0004 */ unsigned int m_uNumIterations;
    /* 0x0008 */ Asura_Collection_LinkedList<Asura_Collection_DeferredOp_Base<T> *> m_xDeferredOperations;
    Asura_Collection_DeferredOpMediator_Base();
private:
    Asura_Collection_DeferredOpMediator_Base(const Asura_Collection_DeferredOpMediator_Base<T> &);
protected:
    ~Asura_Collection_DeferredOpMediator_Base();
private:
    Asura_Collection_DeferredOpMediator_Base<T> &operator=(const Asura_Collection_DeferredOpMediator_Base<T> &);
};

// pdbx: class template (3 instances in PDB)
template <typename T>
class Asura_Collection_DeferredOp_Base {
public:
    virtual ~Asura_Collection_DeferredOp_Base(); // vtable +0x00
    virtual bool PerformOperation(T &) = 0; // vtable +0x04
protected:
    Asura_Collection_DeferredOp_Base();
    Asura_Collection_DeferredOp_Base(const Asura_Collection_DeferredOp_Base<T> &);
    Asura_Collection_DeferredOp_Base<T> &operator=(const Asura_Collection_DeferredOp_Base<T> &);
};

// pdbx: class template (3 instances in PDB)
template <typename T>
class Asura_Collection_DeferredOp_Clear : public Asura_Collection_DeferredOp_Base<T> {
public:
    Asura_Collection_DeferredOp_Clear();
private:
    Asura_Collection_DeferredOp_Clear(const Asura_Collection_DeferredOp_Clear<T> &);
public:
    virtual bool PerformOperation(T &);
private:
    Asura_Collection_DeferredOp_Clear<T> &operator=(const Asura_Collection_DeferredOp_Clear<T> &);
};

// pdbx: class template (2 instances in PDB)
template <typename T1, typename T2>
class Asura_Collection_DeferredOp_Data : public Asura_Collection_DeferredOp_Base<T1> {
protected:
    /* 0x0004 */ const T2 m_xData;
    Asura_Collection_DeferredOp_Data(const T2 &);
private:
    Asura_Collection_DeferredOp_Data();
    Asura_Collection_DeferredOp_Data(const Asura_Collection_DeferredOp_Data<T1, T2> &);
    Asura_Collection_DeferredOp_Data<T1, T2> &operator=(const Asura_Collection_DeferredOp_Data<T1, T2> &);
};

// pdbx: class template (2 instances in PDB)
template <typename T1, typename T2>
class Asura_Collection_DeferredOp_EraseData : public Asura_Collection_DeferredOp_Data<T1, T2> {
public:
    Asura_Collection_DeferredOp_EraseData(T2);
private:
    Asura_Collection_DeferredOp_EraseData();
    Asura_Collection_DeferredOp_EraseData(const Asura_Collection_DeferredOp_EraseData<T1, T2> &);
public:
    virtual bool PerformOperation(T1 &);
    typedef Asura_Collection_DeferredOp_Data<T1, T2> PARENT;
private:
    Asura_Collection_DeferredOp_EraseData<T1, T2> &operator=(const Asura_Collection_DeferredOp_EraseData<T1, T2> &);
};

// pdbx: class template (2 instances in PDB)
template <typename T1, typename T2>
class Asura_Collection_DeferredOp_PushBackData : public Asura_Collection_DeferredOp_Data<T1, T2> {
public:
    Asura_Collection_DeferredOp_PushBackData(const T2 &);
private:
    Asura_Collection_DeferredOp_PushBackData();
    Asura_Collection_DeferredOp_PushBackData(const Asura_Collection_DeferredOp_PushBackData<T1, T2> &);
public:
    virtual bool PerformOperation(T1 &);
    typedef Asura_Collection_DeferredOp_Data<T1, T2> PARENT;
private:
    Asura_Collection_DeferredOp_PushBackData<T1, T2> &operator=(const Asura_Collection_DeferredOp_PushBackData<T1, T2> &);
};

// pdbx: class template (2 instances in PDB)
template <typename T1, typename T2>
class Asura_Collection_DeferredOp_PushFrontData : public Asura_Collection_DeferredOp_Data<T1, T2> {
public:
    Asura_Collection_DeferredOp_PushFrontData(const T2 &);
private:
    Asura_Collection_DeferredOp_PushFrontData();
    Asura_Collection_DeferredOp_PushFrontData(const Asura_Collection_DeferredOp_PushFrontData<T1, T2> &);
public:
    virtual bool PerformOperation(T1 &);
    typedef Asura_Collection_DeferredOp_Data<T1, T2> PARENT;
private:
    Asura_Collection_DeferredOp_PushFrontData<T1, T2> &operator=(const Asura_Collection_DeferredOp_PushFrontData<T1, T2> &);
};

// pdbx: class template (2 instances in PDB)
template <typename T>
class Asura_SortedCollection_DeferredOpMediator : public Asura_Collection_DeferredOpMediator_Base<T> {
public:
    typedef Asura_SortedCollection_DeferredOpMediator<T> THIS_CLASS;
    typedef Asura_Collection_DeferredOpMediator_Base<T> PARENT;
    typedef T CollectionType;
    typedef unsigned int KeyType;
    typedef Asura_String DataType;
    typedef Asura_Pair<unsigned int, Asura_String> SerialisationDataType;
    Asura_SortedCollection_DeferredOpMediator();
private:
    Asura_SortedCollection_DeferredOpMediator(const Asura_SortedCollection_DeferredOpMediator<T> &);
public:
    bool RegisterOperation_Clear();
    bool RegisterOperation_Erase(const unsigned int &);
    bool RegisterOperation_Insert(const Asura_Pair<unsigned int, Asura_String> &);
    bool RegisterOperation_Insert(const unsigned int &, const Asura_String &);
    typedef Asura_Collection_DeferredOp_Base<T> DeferredOp;
    typedef Asura_Collection_LinkedList<Asura_Collection_DeferredOp_Base<T> *> DeferredOpCollection;
private:
    Asura_SortedCollection_DeferredOpMediator<T> &operator=(const Asura_SortedCollection_DeferredOpMediator<T> &);
};

// pdbx: class template (2 instances in PDB); trait-varying methods omitted
template <typename T>
class Asura_SortedCollectionAdapter_DeferredOp : public T {
public:
    typedef Asura_SortedCollectionAdapter_DeferredOp<T> THIS_CLASS;
    typedef T PARENT;
    typedef unsigned int KeyType;
    typedef Asura_String DataType;
    typedef Asura_Pair<unsigned int, Asura_String> SerialisationDataType;
    Asura_SortedCollectionAdapter_DeferredOp();
    Asura_SortedCollectionAdapter_DeferredOp(const Asura_SortedCollectionAdapter_DeferredOp<T> &);
    Asura_SortedCollectionAdapter_DeferredOp<T> &operator=(const Asura_SortedCollectionAdapter_DeferredOp<T> &);
    bool Insert(const Asura_Pair<unsigned int, Asura_String> &);
    bool Insert(const unsigned int, const Asura_String &);
    void Clear();
    bool Erase(const unsigned int);
    typedef Asura_SortedCollection_DeferredOpMediator<T> DeferredOpMediator;
protected:
    /* 0x0010 */ Asura_SortedCollection_DeferredOpMediator<T> m_xDeferredOpMediator;
    // pdbx: omitted 12 method(s) with varying/trait-dependent signatures
};

// pdbx: class template (2 instances in PDB); trait-varying methods omitted
template <typename T>
class Asura_UnsortedCollection_DeferredOpMediator : public Asura_Collection_DeferredOpMediator_Base<T> {
public:
    typedef Asura_UnsortedCollection_DeferredOpMediator<T> THIS_CLASS;
    typedef Asura_Collection_DeferredOpMediator_Base<T> PARENT;
    typedef T CollectionType;
    typedef Asura_String DataType;
    Asura_UnsortedCollection_DeferredOpMediator();
private:
    Asura_UnsortedCollection_DeferredOpMediator(const Asura_UnsortedCollection_DeferredOpMediator<T> &);
public:
    bool RegisterOperation_Clear();
    bool RegisterOperation_Erase(const Asura_String &);
    bool RegisterOperation_PushFront(const Asura_String &);
    bool RegisterOperation_PushBack(const Asura_String &);
    typedef Asura_Collection_DeferredOp_Base<T> DeferredOp;
    typedef Asura_Collection_LinkedList<Asura_Collection_DeferredOp_Base<T> *> DeferredOpCollection;
private:
    Asura_UnsortedCollection_DeferredOpMediator<T> &operator=(const Asura_UnsortedCollection_DeferredOpMediator<T> &);
    // pdbx: omitted 1 method(s) with varying/trait-dependent signatures
};

// pdbx: class template (2 instances in PDB); trait-varying methods omitted
template <typename T>
class Asura_UnsortedCollectionAdapter_DeferredOp : public T {
public:
    typedef Asura_UnsortedCollectionAdapter_DeferredOp<T> THIS_CLASS;
    typedef T PARENT;
    typedef Asura_String DataType;
    typedef Asura_String SerialisationDataType;
    typedef Asura_CollectionTag_UnsortedData CategoryType;
    Asura_UnsortedCollectionAdapter_DeferredOp();
    Asura_UnsortedCollectionAdapter_DeferredOp(const Asura_UnsortedCollectionAdapter_DeferredOp<T> &);
    Asura_UnsortedCollectionAdapter_DeferredOp<T> &operator=(const Asura_UnsortedCollectionAdapter_DeferredOp<T> &);
    bool PushBack(const Asura_String &);
    bool PushFront(const Asura_String &);
    bool Insert(const Asura_String &);
    void Clear();
    bool PopBack();
    bool PopFront();
    typedef Asura_UnsortedCollection_DeferredOpMediator<T> DeferredOpMediator;
protected:
    /* 0x0020 */ Asura_UnsortedCollection_DeferredOpMediator<T> m_xDeferredOpMediator;
    // pdbx: omitted 11 method(s) with varying/trait-dependent signatures
};

// pdbx: class templates owned here that were not generalised:
//   Asura_IteratorAdapter_DeferredOp (7 instances: data member 'm_pxMediator' type does not generalise consistently)
//   Asura_Collection_DeferredOp_Key (1 instance: only 1 complete instance (cannot distinguish template parameter from fixed types))
//   Asura_Collection_DeferredOp_InsertKeyData (1 instance: only 1 complete instance (cannot distinguish template parameter from fixed types))
//   Asura_Collection_DeferredOp_EraseKey (1 instance: only 1 complete instance (cannot distinguish template parameter from fixed types))
