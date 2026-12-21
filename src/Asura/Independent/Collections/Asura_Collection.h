#pragma once

#include "Collections/Asura_CollectionHelper_Allocation.h"
#include "Collections/Asura_CollectionHelper_Iteration.h"

template <class T>
struct Asura_Collection_Param {
    typedef const T &Type;
};

template <>
struct Asura_Collection_Param<int> {
    typedef const int Type;
};

template <>
struct Asura_Collection_Param<unsigned int> {
    typedef const unsigned int Type;
};

template <class T>
struct Asura_Collection_Param<T *> {
    typedef T *const Type;
};

class Asura_Collection {
public:
    void SetAllocator(Asura_CollectionHelper_Allocation *);

protected:
    Asura_Collection(const Asura_Collection &);
    Asura_Collection(Asura_CollectionHelper_Allocation *);
    ~Asura_Collection();
    Asura_Collection &operator=(const Asura_Collection &);
    Asura_CollectionHelper_Allocation *m_pxAllocator;

private:
    Asura_Collection();
};

template <typename T>
class Asura_ReferenceWrapper {
public:
    // match: 0x00C3E950
    Asura_ReferenceWrapper(T &xData) : m_pxReference(&xData) {}
    // match: 0x00C3EB30
    Asura_ReferenceWrapper(const Asura_ReferenceWrapper<T> &xOther) : m_pxReference(xOther.m_pxReference) {}
    operator T &() { return *m_pxReference; }
    operator const T &() const { return *m_pxReference; }
private:
    T *m_pxReference;
};





































































































































template <typename T, bool bSmall = (sizeof(T) <= sizeof(void *))>
struct Asura_CollectionParamType { typedef const T &Type; };
template <typename T>
struct Asura_CollectionParamType<T, true> { typedef const T Type; };
template <typename T> struct Asura_CollectionParamType<Asura_ReferenceWrapper<T>, true> { typedef const Asura_ReferenceWrapper<T> &Type; }; // guess: the PDB passes every Asura_ReferenceWrapper by const reference (AllocateNode, Insert), Asura_ConstReferenceWrapper by value
template <typename T>
class Asura_ConstReferenceWrapper {
public:
    // match: 0x00CBA070
    Asura_ConstReferenceWrapper(const T &xData) : m_xData(xData) {}
    // match: 0x00CBB4E0
    Asura_ConstReferenceWrapper(const Asura_ConstReferenceWrapper<T> &xOther) : m_xData(xOther.m_xData) {}
    operator T const &() const { return m_xData; }
    bool operator==(const Asura_ConstReferenceWrapper<T> &xOther) const { return &m_xData == &xOther.m_xData; }
private:
    Asura_ConstReferenceWrapper &operator=(const Asura_ConstReferenceWrapper &);
    const T &m_xData;
};




























































































































// match: 0x00B4CF10
inline Asura_Collection::~Asura_Collection() {}

// match: 0x00B4CE60
inline Asura_Collection::Asura_Collection(Asura_CollectionHelper_Allocation *pxAllocator) : m_pxAllocator(pxAllocator) {}
inline Asura_Collection::Asura_Collection(const Asura_Collection &xOther) : m_pxAllocator(xOther.m_pxAllocator) {}

// match: 0x00B5AF10
inline void Asura_Collection::SetAllocator(Asura_CollectionHelper_Allocation *pxAllocator)
{
    if (m_pxAllocator == NULL || pxAllocator == NULL) {
        m_pxAllocator = pxAllocator;
    } else {





        ASURA_ASSERT(false, "Trying to set a collection allocator a second time");
    }
}
