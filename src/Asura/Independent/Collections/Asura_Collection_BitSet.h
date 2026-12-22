#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_CollectionHelper_Allocation.h"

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































































































































































































































































































































    // match: 0x00B6A9C0
    unsigned int *GetStorage() { return m_pxStorageArray; }
    // match: 0x00B6A800
    const unsigned int *GetStorage() const { return m_pxStorageArray; }
    // match: 0x00B6A650
    unsigned int GetCapacityImplementation() const { return m_uCapacity; }
    // match: 0x00B6A840
    unsigned int GetUnderlyingDataSizeInBits() const { return s_uStorageDataTypeSizeInBits; }
    // match: 0x00B6A690
    unsigned int GetStorageSize() const { return m_uStorageArraySize; }
    bool AllocateCapacity(unsigned int uCapacity, bool bCopyData, bool bClearData);
public:
    typedef Asura_Collection PARENT;
private:
    static const unsigned int s_uStorageDataTypeSizeInBits = 32;
    /* 0x0004 */ unsigned int *m_pxStorageArray;
    /* 0x0008 */ unsigned int m_uCapacity;
    /* 0x000C */ unsigned int m_uStorageArraySize;
};
// pdbx: class template (10 instances in PDB)
template <typename T>
class Asura_BitReference {
public:
    // match: 0x00B7D270
    Asura_BitReference(T &xCollection, unsigned int uIndex) : m_xCollection(xCollection), m_uBitIndex(uIndex) { }
    Asura_BitReference(const Asura_BitReference<T> &);
private:
    Asura_BitReference();
public:
    // match: 0x00B7CEF0
    const Asura_BitReference<T> &operator=(bool bFlag) { m_xCollection.SetBit(m_uBitIndex, bFlag); return *this; }
private:
    Asura_BitReference<T> &operator=(Asura_BitReference<T> &);
public:
    const Asura_BitReference<T> &operator&=(bool);
    const Asura_BitReference<T> &operator|=(bool);
    const Asura_BitReference<T> &operator^=(bool);
    // match: 0x00B7CF60
    operator bool() const { return m_xCollection.GetBit(m_uBitIndex); }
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
    // match: 0x00B7F800
    Asura_BitSet_StaticMemoryPolicy() : Asura_Collection(NULL) { for (unsigned int u = 0; u < GetStorageSize(); u++) { m_axStorageArray[u] = 0; } }
    // match: 0x00B7E520
    unsigned int *GetStorage() { return m_axStorageArray; }
    // match: 0x00B7E560
    const unsigned int *GetStorage() const { return m_axStorageArray; }
    // match: 0x00B7E6C0
    unsigned int GetCapacityImplementation() const { return N; }
    // match: 0x00B7E5A0
    unsigned int GetUnderlyingDataSizeInBits() const { return s_uStorageDataTypeSizeInBits; }
    // match: 0x00B7E5E0
    unsigned int GetStorageSize() const { return s_uStorageArraySize; }
    // match: 0x00B7F890
    void operator=(const Asura_BitSet_StaticMemoryPolicy<N> &xOther) { for (unsigned int u = 0; u < GetStorageSize(); u++) { m_axStorageArray[u] = xOther.m_axStorageArray[u]; } }
public:
    typedef Asura_Collection PARENT;
private:
    static const unsigned int s_uStorageDataTypeSizeInBits = 32;
    static const unsigned int s_uStorageArraySize = (N + s_uStorageDataTypeSizeInBits - 1) / s_uStorageDataTypeSizeInBits;
    /* 0x0004 */ unsigned int m_axStorageArray[s_uStorageArraySize];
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
    // match: 0x00B7CD80
    Asura_BitReference<Asura_Collection_BitSet_Base<T> > operator[](const unsigned int uIndex) { return Asura_BitReference<Asura_Collection_BitSet_Base<T> >(*this, uIndex); }
    // match: 0x00B6B1A0
    unsigned int GetSize() const { return this->GetCapacityImplementation(); }
    // match: 0x00B6B1F0
    unsigned int GetCapacity() const { return this->GetCapacityImplementation(); }
    bool IsFull() const;
    bool IsEmpty() const;
    // match: 0x00B6B240
    bool IsIndexValid(const int iIndex) const { return iIndex >= 0 && static_cast<unsigned int>(iIndex) < GetCapacity(); }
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
    // match: 0x00B7DF60
    Asura_Collection_BitSet() { }
    // match: 0x00B7DFC0
    Asura_Collection_BitSet<N> &operator=(const Asura_Collection_BitSet<N> &xOther) { PARENT::operator=(xOther); return *this; }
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
// match: 0x00B6A330
template <typename T>
inline Asura_Collection_BitSet_Base<T>::Asura_Collection_BitSet_Base()
{
}
// match: 0x00B6A410
template <typename T>
inline Asura_Collection_BitSet_Base<T>::~Asura_Collection_BitSet_Base()
{
}
// match: 0x00B6A4C0
template <typename T>
inline Asura_Collection_BitSet_Base<T> &Asura_Collection_BitSet_Base<T>::operator=(const Asura_Collection_BitSet_Base<T> &xOther)
{
    PARENT::operator=(xOther);
    return *this;
}























































































// match: 0x00B6A6D0
template <typename T>
inline bool Asura_Collection_BitSet_Base<T>::GetBit(unsigned int uIndex) const
{
    ASURA_ASSERT(( uIndex < GetSize() && GetSize() != 0 ), "Asura_Collection_BitSet_Base::Get illegal index");
    if (!IsIndexValid(uIndex)) {
        return false;
    }
    unsigned int uOffset = uIndex / this->GetUnderlyingDataSizeInBits();
    unsigned int uBit = 1 << (uIndex & (this->GetUnderlyingDataSizeInBits() - 1));
    return (this->GetStorage()[uOffset] & uBit) != 0;
}

// match: 0x00B6A880
template <typename T>
inline void Asura_Collection_BitSet_Base<T>::SetBit(unsigned int uIndex, bool bValue)
{
    ASURA_ASSERT(( uIndex < GetSize() && GetSize() != 0 ), "Asura_Collection_BitSet_Base::Set illegal index");
    if (!IsIndexValid(uIndex)) {
        return;
    }
    unsigned int uOffset = uIndex / this->GetUnderlyingDataSizeInBits();
    unsigned int uBitIndex = uIndex & (this->GetUnderlyingDataSizeInBits() - 1);
    this->GetStorage()[uOffset] = (this->GetStorage()[uOffset] & ~(1 << uBitIndex)) | (bValue << uBitIndex);
}


// match: 0x00B6AA00
template <typename T>
inline void Asura_Collection_BitSet_Base<T>::SetAllBits(bool bValue)
{
    if (this->GetStorage()) {
        unsigned int nBlocks = this->GetStorageSize() - 1;
        for (unsigned int u = 0; u < nBlocks; ++u) {
            this->GetStorage()[u] = 0;
            if (bValue) {
                this->GetStorage()[u] = ~this->GetStorage()[u];
            }
        }
        if (this->GetStorageSize() * this->GetUnderlyingDataSizeInBits() != GetCapacity()) {
            unsigned int uMask = (1 << (GetCapacity() % this->GetUnderlyingDataSizeInBits())) - 1;
            unsigned int uUnMask = ~uMask;
            this->GetStorage()[this->GetStorageSize() - 1] &= uUnMask;
        } else {
            this->GetStorage()[this->GetStorageSize() - 1] = 0;
        }
    }
}



























































// match: 0x00B6A390
inline Asura_BitSet_DynamicMemoryPolicy::Asura_BitSet_DynamicMemoryPolicy()
    : PARENT(NULL), m_pxStorageArray(NULL), m_uCapacity(0), m_uStorageArraySize(0)
{
}









// match: 0x00B6A460
inline Asura_BitSet_DynamicMemoryPolicy::~Asura_BitSet_DynamicMemoryPolicy()
{
    Reset();
}




// match: 0x00B6A520
inline void Asura_BitSet_DynamicMemoryPolicy::operator=(const Asura_BitSet_DynamicMemoryPolicy &xOther)
{
    if (this == &xOther) {
        return;
    }

    if (!AllocateCapacity(xOther.GetCapacityImplementation(), false, false)) {


        ASURA_ASSERT(false, "Asura_BitSet_DynamicMemoryPolicy failed to allocate memory");
        return;
    }

    for (unsigned int u = 0; u < GetStorageSize(); ++u) {
        m_pxStorageArray[u] = xOther.m_pxStorageArray[u];
    }
}



// match: 0x00B5BFF0
inline bool Asura_BitSet_DynamicMemoryPolicy::Reserve(unsigned int uCapacity)
{
    return AllocateCapacity(uCapacity, true, false);
}
// match: 0x00B5B240
inline void Asura_BitSet_DynamicMemoryPolicy::Reset()
{
    if (m_pxAllocator == NULL) {
        delete[] m_pxStorageArray;
    } else {
        m_pxAllocator->DeallocateArray<unsigned int>(m_pxStorageArray);
    }

    m_pxStorageArray = NULL;
    m_uCapacity = 0;
    m_uStorageArraySize = 0;
}


// match: 0x00B5AFE0
inline bool Asura_BitSet_DynamicMemoryPolicy::AllocateCapacity(unsigned int uCapacity, bool bCopyData, bool bClearData)
{
    unsigned int uNewStorageSize = (uCapacity + 31) >> 5;
    if (uNewStorageSize > m_uStorageArraySize) {
        unsigned int *pxNewStorageArray = NULL;
        if (m_pxAllocator == NULL) {





            pxNewStorageArray = new unsigned int[uNewStorageSize];
        } else {
            m_pxAllocator->AllocateArray<unsigned int>(m_pxStorageArray, uNewStorageSize);
        }



        ASURA_ASSERT(pxNewStorageArray, "Asura_BitSet_DynamicMemoryPolicy failed to allcoate bit map sotrage");
        if (pxNewStorageArray == NULL) {
            return false;
        }

        if (bCopyData) {
            for (unsigned int u = 0; u < m_uStorageArraySize; ++u) {
                pxNewStorageArray[u] = m_pxStorageArray[u];
            }
            for (unsigned int u = m_uStorageArraySize; u < uNewStorageSize; ++u) {
                pxNewStorageArray[u] = 0;
            }
        }

        Reset();

        m_pxStorageArray = pxNewStorageArray;
        m_uStorageArraySize = uNewStorageSize;
    }

    m_uCapacity = Asura_Maths::Max(m_uCapacity, uCapacity);

    if (bClearData) {
        for (unsigned int u = 0; u < m_uStorageArraySize; ++u) {
            m_pxStorageArray[u] = 0;
        }
    }

    return true;
}



















// match: 0x00B5AE90
inline Asura_Collection_Dynamic_BitSet::Asura_Collection_Dynamic_BitSet(unsigned int uCapacity, Asura_CollectionHelper_Allocation *pxAllocator)
{
    SetAllocator(pxAllocator);
    AllocateCapacity(uCapacity, false, true);
}

// match: 0x00B5BD60
inline Asura_Collection_Dynamic_BitSet &Asura_Collection_Dynamic_BitSet::operator=(const Asura_Collection_Dynamic_BitSet &xOther)
{
    PARENT::operator=(xOther);
    return *this;
}
