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
    Asura_ReferenceWrapper(T &xReference) : m_pxReference(&xReference) {}
    Asura_ReferenceWrapper(const Asura_ReferenceWrapper<T> &xOther) : m_pxReference(xOther.m_pxReference) {}
    operator T &() { return *m_pxReference; }
private:
    T *m_pxReference;
};






















































































































































































































































































// match: 0x00B4CF10
inline Asura_Collection::~Asura_Collection() {}












// match: 0x00B4CE60
inline Asura_Collection::Asura_Collection(Asura_CollectionHelper_Allocation *pxAllocator)
    : m_pxAllocator(pxAllocator)
{
}

inline Asura_Collection::Asura_Collection(const Asura_Collection &xOther)
    : m_pxAllocator(xOther.m_pxAllocator)
{
}
