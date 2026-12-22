#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_CollectionHelper_Allocation.h"


struct Asura_CollectionTag_UnsortedData;










































template <typename T>
class Asura_BitReference {
    Asura_BitReference();
public:
    Asura_BitReference(const Asura_BitReference<T> &);





    // match: 0x00B7D270
    Asura_BitReference(T &xCollection, unsigned int uIndex) : m_xCollection(xCollection), m_uBitIndex(uIndex) { }
private:
    Asura_BitReference<T> &operator=(Asura_BitReference<T> &);
public:
    // match: 0x00B7CEF0
    const Asura_BitReference<T> &operator=(bool bFlag) { m_xCollection.SetBit(m_uBitIndex, bFlag); return *this; }

    const Asura_BitReference<T> &operator&=(bool);
    const Asura_BitReference<T> &operator|=(bool);
    const Asura_BitReference<T> &operator^=(bool);














    // match: 0x00B7CF60
    operator bool() const { return m_xCollection.GetBit(m_uBitIndex); }
private:
    T &m_xCollection;
    unsigned int m_uBitIndex;
};



















template <typename T>
class Asura_Collection_BitSet_Base : public T {
public:
    typedef T PARENT;
    typedef Asura_Collection_BitSet_Base<T> THIS_CLASS;
    typedef typename T::StorageDataType StorageDataType;
    typedef bool DataType;
    typedef typename T::StorageDataType SerialisationDataType;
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



















// match: 0x0128B2F0
template <typename T>
inline const Asura_Collection_BitSet_Base<T> operator&(const Asura_Collection_BitSet_Base<T> &xA, const Asura_Collection_BitSet_Base<T> &xB)
{


    Asura_Collection_BitSet_Base<T> xTemp(xA);
    xTemp &= xB;
    return xTemp;
}

// match: 0x0128B3B0
template <typename T>
inline const Asura_Collection_BitSet_Base<T> operator|(const Asura_Collection_BitSet_Base<T> &xA, const Asura_Collection_BitSet_Base<T> &xB)
{


    Asura_Collection_BitSet_Base<T> xTemp(xA);
    xTemp |= xB;
    return xTemp;
}

// match: 0x0128B230
template <typename T>
inline const Asura_Collection_BitSet_Base<T> operator^(const Asura_Collection_BitSet_Base<T> &xA, const Asura_Collection_BitSet_Base<T> &xB)
{


    Asura_Collection_BitSet_Base<T> xTemp(xA);
    xTemp ^= xB;
    return xTemp;
}

// match: 0x0128C520
template <typename T>
inline const Asura_Collection_BitSet_Base<T> operator<<(const Asura_Collection_BitSet_Base<T> &xA, const unsigned int uShift)
{


    Asura_Collection_BitSet_Base<T> xTemp(xA);
    xTemp <<= uShift;
    return xTemp;
}

// match: 0x0128C5E0
template <typename T>
inline const Asura_Collection_BitSet_Base<T> operator>>(const Asura_Collection_BitSet_Base<T> &xA, const unsigned int uShift)
{


    Asura_Collection_BitSet_Base<T> xTemp(xA);
    xTemp >>= uShift;
    return xTemp;
}
// match: 0x0128BCB0
template <typename T>
inline const Asura_Collection_BitSet_Base<T> operator~(const Asura_Collection_BitSet_Base<T> &xA)
{


    Asura_Collection_BitSet_Base<T> xTemp(xA);
    xTemp.Invert();
    return xTemp;
}





template <int N>
class Asura_BitSet_StaticMemoryPolicy : public Asura_Collection {
public:
    static const bool Copyconstructable = true;
    typedef unsigned int StorageDataType;
protected:
    Asura_BitSet_StaticMemoryPolicy();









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
    void operator=(const Asura_BitSet_StaticMemoryPolicy<N> &xOther);
    typedef Asura_Collection PARENT;
private:
    static const unsigned int s_uStorageDataTypeSizeInBits = 32;
    static const unsigned int s_uStorageArraySize = (N + s_uStorageDataTypeSizeInBits - 1) / s_uStorageDataTypeSizeInBits;
    unsigned int m_axStorageArray[s_uStorageArraySize];
};











class Asura_BitSet_DynamicMemoryPolicy : public Asura_Collection {
public:
    typedef unsigned int StorageDataType;
    bool Reserve(unsigned int uCapacity);
    void Reset();
    static const bool Copyconstructable = true;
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
    typedef Asura_Collection PARENT;

private:
    static const unsigned int s_uStorageDataTypeSizeInBits = 32;
    unsigned int *m_pxStorageArray;
    unsigned int m_uCapacity;
    unsigned int m_uStorageArraySize;
};


























template <typename T>
class Asura_BitSet_WrapperMemoryPolicy : public Asura_Collection {
public:
    static const bool Copyconstructable = false;
    typedef T StorageDataType;
protected:
    Asura_BitSet_WrapperMemoryPolicy(const Asura_BitSet_WrapperMemoryPolicy<T> &);
    Asura_BitSet_WrapperMemoryPolicy();
    void operator=(const Asura_BitSet_WrapperMemoryPolicy<T> &);






    // match: 0x01293090
    T *GetStorage() { return m_pxStorageArray; }
    // match: 0x012930D0
    const T *GetStorage() const { return m_pxStorageArray; }
    // match: 0x01265B70
    unsigned int GetCapacityImplementation() const { return m_uCapacity; }
    // match: 0x01293110
    unsigned int GetUnderlyingDataSizeInBits() const { return s_uStorageDataTypeSizeInBits; }
    // match: 0x01293150
    unsigned int GetStorageSize() const { return m_uStorageArraySize; }
    void Wrap(T *pxMemory, unsigned int uCapacity);
    typedef Asura_Collection PARENT;

private:
    static const unsigned int s_uStorageDataTypeSizeInBits = sizeof(T) * 8;
    T *m_pxStorageArray;
    unsigned int m_uCapacity;
    unsigned int m_uStorageArraySize;
};






class Asura_Collection_Dynamic_BitSet : public Asura_Collection_BitSet_Base<Asura_BitSet_DynamicMemoryPolicy> {
public:
    typedef Asura_Collection_BitSet_Base<Asura_BitSet_DynamicMemoryPolicy> PARENT;
    Asura_Collection_Dynamic_BitSet(unsigned int uCapacity = 0, Asura_CollectionHelper_Allocation *pxAllocator = NULL); // guess: the values: AStarData's copy constructor (0x00B5B2F0) default-constructs its member with 0, 0
    Asura_Collection_Dynamic_BitSet &operator=(const Asura_Collection_BitSet_Base<Asura_BitSet_DynamicMemoryPolicy> &xOther);
    Asura_Collection_Dynamic_BitSet &operator=(const Asura_Collection_Dynamic_BitSet &xOther);
};
template <int N>
class Asura_Collection_BitSet : public Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<N> > {
public:
    typedef Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<N> > PARENT;
    Asura_Collection_BitSet();
    Asura_Collection_BitSet<N> &operator=(const Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<N> > &);
    Asura_Collection_BitSet<N> &operator=(const Asura_Collection_BitSet<N> &xOther);
};
template <typename T>
class Asura_Collection_Wrapper_BitSet : public Asura_Collection_BitSet_Base<Asura_BitSet_WrapperMemoryPolicy<T> > {
    typedef Asura_Collection_BitSet_Base<Asura_BitSet_WrapperMemoryPolicy<T> > PARENT;
    Asura_Collection_Wrapper_BitSet(const Asura_Collection_Wrapper_BitSet<T> &);
public:
    Asura_Collection_Wrapper_BitSet(T *, unsigned int);
    Asura_Collection_Wrapper_BitSet<T> &operator=(const Asura_Collection_BitSet_Base<Asura_BitSet_WrapperMemoryPolicy<T> > &);
    Asura_Collection_Wrapper_BitSet<T> &operator=(const Asura_Collection_Wrapper_BitSet<T> &);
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
// match: 0x01265E70
template <typename T>
inline const Asura_Collection_BitSet_Base<T> &Asura_Collection_BitSet_Base<T>::operator|=(const Asura_Collection_BitSet_Base<T> &xOther)
{
    for (unsigned int u = 0u; u < this->GetStorageSize(); ++u) {

        this->GetStorage()[u] |= xOther.GetStorage()[u];
    }
    return *this;
}
// match: 0x01265F30
template <typename T>
inline const Asura_Collection_BitSet_Base<T> &Asura_Collection_BitSet_Base<T>::operator^=(const Asura_Collection_BitSet_Base<T> &xOther)
{
    for (unsigned int u = 0u; u < this->GetStorageSize(); ++u) {

        this->GetStorage()[u] ^= xOther.GetStorage()[u];
    }
    return *this;
}
// match: 0x01265DB0
template <typename T>
inline const Asura_Collection_BitSet_Base<T> &Asura_Collection_BitSet_Base<T>::operator&=(const Asura_Collection_BitSet_Base<T> &xOther)
{
    for (unsigned int u = 0u; u < this->GetStorageSize(); ++u) {

        this->GetStorage()[u] &= xOther.GetStorage()[u];
    }
    return *this;
}

// match: 0x01265FF0
template <typename T>
inline const Asura_Collection_BitSet_Base<T> &Asura_Collection_BitSet_Base<T>::operator<<=(const unsigned int uShiftSize)
{
    if (uShiftSize > 0) {

        for (int i = this->GetStorageSize() - 1; i >= 0; --i) {

            unsigned int uNext = 0u;
            if (i > 0) {


                uNext = this->GetStorage()[i - 1] >> (this->GetUnderlyingDataSizeInBits() - uShiftSize);
            }


            this->GetStorage()[i] <<= uShiftSize;
            this->GetStorage()[i] |= uNext;
        }
    }
    return *this;
}

// match: 0x01266120
template <typename T>
inline const Asura_Collection_BitSet_Base<T> &Asura_Collection_BitSet_Base<T>::operator>>=(const unsigned int uShiftSize)
{
    if (uShiftSize > 0) {

        for (unsigned int i = 0u; i < this->GetStorageSize(); ++i) {

            unsigned int uNext = 0u;
            if (i < this->GetStorageSize() - 1) {


                uNext = this->GetStorage()[i + 1] & ((1 << uShiftSize) - 1);
            }

            this->GetStorage()[i] >>= uShiftSize;
            this->GetStorage()[i] |= uNext << (this->GetUnderlyingDataSizeInBits() - uShiftSize);
        }
    }
    return *this;
}
// match: 0x01266270
template <typename T>
inline bool Asura_Collection_BitSet_Base<T>::operator==(const Asura_Collection_BitSet_Base<T> &xOther)
{

    unsigned int uBlocks = this->GetStorageSize() - 1;


    for (unsigned int u = 0u; u < uBlocks; ++u) {

        if (this->GetStorage()[u] != xOther.GetStorage()[u]) {

            return false;
        }
    }


    if (this->GetStorageSize() * this->GetUnderlyingDataSizeInBits() != GetCapacity()) {

        StorageDataType uMask = (1 << (GetCapacity() % this->GetUnderlyingDataSizeInBits())) - 1;
        if ((this->GetStorage()[this->GetStorageSize() - 1] & uMask) ^ (xOther.GetStorage()[this->GetStorageSize() - 1] & uMask)) {

            return false;
        }
    } else {
        if (this->GetStorage()[this->GetStorageSize() - 1] != xOther.GetStorage()[this->GetStorageSize() - 1]) {

            return false;
        }
    }
    return true;
}
// match: 0x01266410
template <typename T>
inline bool Asura_Collection_BitSet_Base<T>::operator!=(const Asura_Collection_BitSet_Base<T> &xOther)
{
    return !operator==(xOther);
}


// match: 0x01295F40
template <typename T>
inline void Asura_Collection_BitSet_Base<T>::Invert()
{
    Asura_Collection_BitSet_Base<T> xTemp;
    for (unsigned int u = 0u; u < this->GetStorageSize(); ++u) {

        this->GetStorage()[u] = ~this->GetStorage()[u];
    }
}
// match: 0x00B6A6D0
template <typename T>
inline bool Asura_Collection_BitSet_Base<T>::GetBit(unsigned int uIndex) const
{
    ASURA_ASSERT(( uIndex < GetSize() && GetSize() != 0 ), "Asura_Collection_BitSet_Base::Get illegal index");

    if (!IsIndexValid(uIndex)) { return false; }

    unsigned int uOffset = uIndex / this->GetUnderlyingDataSizeInBits();
    unsigned int uBit = 1 << (uIndex & (this->GetUnderlyingDataSizeInBits() - 1));

    return (this->GetStorage()[uOffset] & uBit) != 0;
}
// match: 0x00B6A880
template <typename T>
inline void Asura_Collection_BitSet_Base<T>::SetBit(unsigned int uIndex, bool bValue)
{
    ASURA_ASSERT(( uIndex < GetSize() && GetSize() != 0 ), "Asura_Collection_BitSet_Base::Set illegal index");


    if (!IsIndexValid(uIndex)) { return; }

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

        for (unsigned int u = 0u; u < nBlocks; ++u) {

            this->GetStorage()[u] = 0;
            if (bValue) {

                this->GetStorage()[u] = ~this->GetStorage()[u];
            }
        }

        if (this->GetStorageSize() * this->GetUnderlyingDataSizeInBits() != GetCapacity()) {

            StorageDataType uMask = (1 << (GetCapacity() % this->GetUnderlyingDataSizeInBits())) - 1;
            StorageDataType uUnMask = ~uMask;
            this->GetStorage()[this->GetStorageSize() - 1] &= uUnMask; // BUG: the original only clears the last block, for bValue true as well

        } else {

            this->GetStorage()[this->GetStorageSize() - 1] = 0; // BUG: for bValue true as well
        }
    }
}





// match: 0x00B7F800
template <int N>
inline Asura_BitSet_StaticMemoryPolicy<N>::Asura_BitSet_StaticMemoryPolicy() : PARENT(NULL)
{
    for (unsigned int u = 0u; u < GetStorageSize(); ++u) {

        m_axStorageArray[u] = 0;
    }
}

// match: 0x00B7F890
template <int N>
inline void Asura_BitSet_StaticMemoryPolicy<N>::operator=(const Asura_BitSet_StaticMemoryPolicy<N> &xOther)
{
    for (unsigned int u = 0u; u < GetStorageSize(); ++u) {

        m_axStorageArray[u] = xOther.m_axStorageArray[u];
    }
}





// match: 0x00B7DF60
template <int N>
inline Asura_Collection_BitSet<N>::Asura_Collection_BitSet()
{
}
// match: 0x00B7DFC0
template <int N>
inline Asura_Collection_BitSet<N> &Asura_Collection_BitSet<N>::operator=(const Asura_Collection_BitSet<N> &xOther)
{
    PARENT::operator=(xOther);
    return *this;
}
// match: 0x0128A150
template <int N>
inline Asura_Collection_BitSet<N> &Asura_Collection_BitSet<N>::operator=(const Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<N> > &xOther)
{
    PARENT::operator=(xOther);
    return *this;
}







// match: 0x00B6A390
inline Asura_BitSet_DynamicMemoryPolicy::Asura_BitSet_DynamicMemoryPolicy()
    : PARENT(NULL), m_pxStorageArray(NULL), m_uCapacity(0), m_uStorageArraySize(0)
{
}



// match: 0x0125C570
inline Asura_BitSet_DynamicMemoryPolicy::Asura_BitSet_DynamicMemoryPolicy(const Asura_BitSet_DynamicMemoryPolicy &xOther)
    : PARENT(xOther), m_pxStorageArray(NULL), m_uCapacity(0), m_uStorageArraySize(0)
{
    operator=(xOther);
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
    unsigned int uNewStorageSize = (uCapacity + s_uStorageDataTypeSizeInBits - 1) / s_uStorageDataTypeSizeInBits;

    if (uNewStorageSize > m_uStorageArraySize) {


        unsigned int *pxNewStorageArray = NULL;
        if (m_pxAllocator == NULL) {


            pxNewStorageArray = new unsigned int[uNewStorageSize];

        } else {

            m_pxAllocator->AllocateArray<unsigned int>(m_pxStorageArray, uNewStorageSize); // BUG: the original allocates into m_pxStorageArray, not pxNewStorageArray, so the assert below fires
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

// match: 0x0125C450
inline Asura_Collection_Dynamic_BitSet &Asura_Collection_Dynamic_BitSet::operator=(const Asura_Collection_BitSet_Base<Asura_BitSet_DynamicMemoryPolicy> &xOther)
{
    PARENT::operator=(xOther);
    return *this;
}








// match: 0x012C7420
template <typename T>
inline Asura_BitSet_WrapperMemoryPolicy<T>::Asura_BitSet_WrapperMemoryPolicy() : PARENT(NULL), m_pxStorageArray(NULL), m_uCapacity(0), m_uStorageArraySize(0)
{
}
// match: 0x012C74A0
template <typename T>
inline void Asura_BitSet_WrapperMemoryPolicy<T>::operator=(const Asura_BitSet_WrapperMemoryPolicy<T> &xOther)
{
    ASURA_ASSERT(m_uCapacity == xOther.m_uCapacity, "Only copy between equal size is supported");
    if (m_uCapacity != xOther.m_uCapacity) {

        return;
    }

    for (unsigned int u = 0u; u < m_uStorageArraySize - 1; ++u) {

        m_pxStorageArray[u] = xOther.m_pxStorageArray[u];
    }

    if (m_uStorageArraySize * s_uStorageDataTypeSizeInBits != m_uCapacity) {

        T uMask = (1 << (m_uCapacity % s_uStorageDataTypeSizeInBits)) - 1;
        T uUnMask = ~uMask;

        m_pxStorageArray[m_uStorageArraySize - 1] = (m_pxStorageArray[m_uStorageArraySize - 1] & uUnMask) | (xOther.GetStorage()[GetStorageSize() - 1] & uMask);

    } else {

        m_pxStorageArray[GetStorageSize() - 1] = xOther.m_pxStorageArray[GetStorageSize() - 1];
    }
}

// match: 0x012B1630
template <typename T>
inline void Asura_BitSet_WrapperMemoryPolicy<T>::Wrap(T *pxMemory, unsigned int uCapacity)
{
    ASURA_ASSERT(m_pxStorageArray == NULL, "Wrapping is called twice");
    m_pxStorageArray = pxMemory;
    m_uCapacity = uCapacity;
    m_uStorageArraySize = (uCapacity + s_uStorageDataTypeSizeInBits - 1) / s_uStorageDataTypeSizeInBits;
}





// match: 0x0128D1A0
template <typename T>
inline Asura_Collection_Wrapper_BitSet<T>::Asura_Collection_Wrapper_BitSet(T *pxMemory, unsigned int uCapacity)
{
    this->Wrap(pxMemory, uCapacity);
}
// match: 0x0128D210
template <typename T>
inline Asura_Collection_Wrapper_BitSet<T> &Asura_Collection_Wrapper_BitSet<T>::operator=(const Asura_Collection_Wrapper_BitSet<T> &xOther)
{
    PARENT::operator=(xOther);
    return *this;
}
