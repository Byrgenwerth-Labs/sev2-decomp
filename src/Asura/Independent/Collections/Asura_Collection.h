#pragma once

#include "Collections/Asura_CollectionHelper_Allocation.h"
#include "Collections/Asura_CollectionHelper_Iteration.h"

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








































































































































template <typename T, bool bSmall = (sizeof(T) <= sizeof(void *))>
struct Asura_CollectionParamType { typedef const T &Type; };
template <typename T>
struct Asura_CollectionParamType<T, true> { typedef const T Type; };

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
inline Asura_Collection::Asura_Collection(Asura_CollectionHelper_Allocation *pxAllocator)
    : m_pxAllocator(pxAllocator)
{
}
