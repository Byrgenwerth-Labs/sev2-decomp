#pragma once

#include "Collections/Asura_Collection.h"

class Asura_CollectionHelper_Allocation;
struct Asura_CollectionTag_UnsortedData;

// pdbx: 0x2D76, 16 bytes
class Asura_BitSet_DynamicMemoryPolicy : public Asura_Collection {
public:
    typedef unsigned int StorageDataType;
    bool Reserve(unsigned int uCapacity);
    void Reset();
    static const bool Copyconstructable;
protected:
    Asura_BitSet_DynamicMemoryPolicy();
    Asura_BitSet_DynamicMemoryPolicy(const Asura_BitSet_DynamicMemoryPolicy &xOther);
    ~Asura_BitSet_DynamicMemoryPolicy();
    void operator=(const Asura_BitSet_DynamicMemoryPolicy &xOther);
    unsigned int *GetStorage();
    const unsigned int *GetStorage() const;
    unsigned int GetCapacityImplementation() const;
    unsigned int GetUnderlyingDataSizeInBits() const;
    unsigned int GetStorageSize() const;
    bool AllocateCapacity(unsigned int uCapacity, bool bCopyData, bool bClearData);
public:
    typedef Asura_Collection PARENT;
private:
    static const unsigned int s_uStorageDataTypeSizeInBits;
    /* 0x0004 */ unsigned int *m_pxStorageArray;
    /* 0x0008 */ unsigned int m_uCapacity;
    /* 0x000C */ unsigned int m_uStorageArraySize;
};

// pdbx: class template (10 instances in PDB)
template <typename T>
class Asura_BitReference {
public:
    Asura_BitReference(T &, unsigned int);
    Asura_BitReference(const Asura_BitReference<T> &);
private:
    Asura_BitReference();
public:
    const Asura_BitReference<T> &operator=(bool);
private:
    Asura_BitReference<T> &operator=(Asura_BitReference<T> &);
public:
    const Asura_BitReference<T> &operator&=(bool);
    const Asura_BitReference<T> &operator|=(bool);
    const Asura_BitReference<T> &operator^=(bool);
    operator bool() const;
private:
    /* 0x0000 */ T &m_xCollection;
    /* 0x0004 */ unsigned int m_uBitIndex;
};

// pdbx: class template (7 instances in PDB)
template <int N>
class Asura_BitSet_StaticMemoryPolicy : public Asura_Collection {
public:
    static const bool Copyconstructable;
    typedef unsigned int StorageDataType;
protected:
    Asura_BitSet_StaticMemoryPolicy();
    unsigned int *GetStorage();
    const unsigned int *GetStorage() const;
    unsigned int GetCapacityImplementation() const;
    unsigned int GetUnderlyingDataSizeInBits() const;
    unsigned int GetStorageSize() const;
    void operator=(const Asura_BitSet_StaticMemoryPolicy<N> &);
public:
    typedef Asura_Collection PARENT;
private:
    static const unsigned int s_uStorageDataTypeSizeInBits;
    static const unsigned int s_uStorageArraySize;
    /* 0x0004 */ unsigned int m_axStorageArray[4];
};

// pdbx: class template (2 instances in PDB); trait-varying methods omitted
template <typename T>
class Asura_BitSet_WrapperMemoryPolicy : public Asura_Collection {
public:
    static const bool Copyconstructable;
    typedef T StorageDataType;
protected:
    Asura_BitSet_WrapperMemoryPolicy();
    Asura_BitSet_WrapperMemoryPolicy(const Asura_BitSet_WrapperMemoryPolicy<T> &);
    void operator=(const Asura_BitSet_WrapperMemoryPolicy<T> &);
    T *GetStorage();
    const T *GetStorage() const;
public:
    typedef Asura_Collection PARENT;
private:
    static const T s_uStorageDataTypeSizeInBits;
    /* 0x0004 */ T *m_pxStorageArray;
    /* 0x0008 */ unsigned int m_uCapacity;
    /* 0x000C */ unsigned int m_uStorageArraySize;
    // pdbx: omitted 4 method(s) with varying/trait-dependent signatures
};

// pdbx: class template (10 instances in PDB)
template <typename T>
class Asura_Collection_BitSet_Base : public T {
public:
    typedef T PARENT;
    typedef Asura_Collection_BitSet_Base<T> THIS_CLASS;
    typedef bool DataType;
    typedef Asura_CollectionTag_UnsortedData CategoryType;
    Asura_Collection_BitSet_Base();
    ~Asura_Collection_BitSet_Base();
    Asura_Collection_BitSet_Base<T> &operator=(const Asura_Collection_BitSet_Base<T> &);
    bool GetBit(unsigned int) const;
    void SetBit(unsigned int, bool);
    void SetAllBits(bool);
    void Invert();
    bool operator[](const unsigned int) const;
    Asura_BitReference<Asura_Collection_BitSet_Base<T> > operator[](const unsigned int);
    unsigned int GetSize() const;
    unsigned int GetCapacity() const;
    bool IsFull() const;
    bool IsEmpty() const;
    bool IsIndexValid(const int) const;
    const Asura_Collection_BitSet_Base<T> &operator&=(const Asura_Collection_BitSet_Base<T> &);
    const Asura_Collection_BitSet_Base<T> &operator|=(const Asura_Collection_BitSet_Base<T> &);
    const Asura_Collection_BitSet_Base<T> &operator^=(const Asura_Collection_BitSet_Base<T> &);
    const Asura_Collection_BitSet_Base<T> &operator<<=(const unsigned int);
    const Asura_Collection_BitSet_Base<T> &operator>>=(const unsigned int);
    bool operator==(const Asura_Collection_BitSet_Base<T> &);
    bool operator!=(const Asura_Collection_BitSet_Base<T> &);
};

// pdbx: 0x2D8B, 16 bytes
class Asura_Collection_Dynamic_BitSet : public Asura_Collection_BitSet_Base<Asura_BitSet_DynamicMemoryPolicy> {
public:
    typedef Asura_Collection_BitSet_Base<Asura_BitSet_DynamicMemoryPolicy> PARENT;
    Asura_Collection_Dynamic_BitSet(unsigned int uCapacity, Asura_CollectionHelper_Allocation *pxAllocator);
    Asura_Collection_Dynamic_BitSet &operator=(const Asura_Collection_Dynamic_BitSet &xOther);
    Asura_Collection_Dynamic_BitSet &operator=(const Asura_Collection_BitSet_Base<Asura_BitSet_DynamicMemoryPolicy> &xOther);
};

// pdbx: class template (7 instances in PDB)
template <int N>
class Asura_Collection_BitSet : public Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<N> > {
public:
    typedef Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<N> > PARENT;
    Asura_Collection_BitSet();
    Asura_Collection_BitSet<N> &operator=(const Asura_Collection_BitSet<N> &);
    Asura_Collection_BitSet<N> &operator=(const Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<N> > &);
};

// pdbx: class template (2 instances in PDB)
template <typename T>
class Asura_Collection_Wrapper_BitSet : public Asura_Collection_BitSet_Base<Asura_BitSet_WrapperMemoryPolicy<T> > {
public:
    typedef Asura_Collection_BitSet_Base<Asura_BitSet_WrapperMemoryPolicy<T> > PARENT;
    Asura_Collection_Wrapper_BitSet(T *, unsigned int);
private:
    Asura_Collection_Wrapper_BitSet(const Asura_Collection_Wrapper_BitSet<T> &);
public:
    Asura_Collection_Wrapper_BitSet<T> &operator=(const Asura_Collection_Wrapper_BitSet<T> &);
    Asura_Collection_Wrapper_BitSet<T> &operator=(const Asura_Collection_BitSet_Base<Asura_BitSet_WrapperMemoryPolicy<T> > &);
};
