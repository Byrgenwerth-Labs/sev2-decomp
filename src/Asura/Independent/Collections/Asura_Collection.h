#pragma once

#include "Collections/Asura_CollectionHelper_Allocation.h"
#include "Collections/Asura_CollectionHelper_Iteration.h"

template <typename T> class Asura_ConstReferenceWrapper;
// guess: a collection's functions take a built-in type, a pointer or an Asura_ConstReferenceWrapper by value and any other type by const reference
template <class T> struct Asura_Collection_Param { typedef const T &Type; };
template <class T> struct Asura_Collection_Param<T *> { typedef T *const Type; };
template <class T> struct Asura_Collection_Param<Asura_ConstReferenceWrapper<T> > { typedef const Asura_ConstReferenceWrapper<T> Type; };
template <> struct Asura_Collection_Param<bool> { typedef const bool Type; };
template <> struct Asura_Collection_Param<char> { typedef const char Type; };
template <> struct Asura_Collection_Param<unsigned char> { typedef const unsigned char Type; };
template <> struct Asura_Collection_Param<short> { typedef const short Type; };
template <> struct Asura_Collection_Param<unsigned short> { typedef const unsigned short Type; };
template <> struct Asura_Collection_Param<int> { typedef const int Type; };
template <> struct Asura_Collection_Param<unsigned int> { typedef const unsigned int Type; };
template <> struct Asura_Collection_Param<long> { typedef const long Type; };
template <> struct Asura_Collection_Param<unsigned long> { typedef const unsigned long Type; };
template <> struct Asura_Collection_Param<float> { typedef const float Type; };
template <> struct Asura_Collection_Param<double> { typedef const double Type; };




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
    Asura_ReferenceWrapper(T &xData) : m_xData(xData) {}
    // match: 0x00C3EB30
    Asura_ReferenceWrapper(const Asura_ReferenceWrapper<T> &xOther) : m_xData(xOther.m_xData) {}
    operator T &() { return m_xData; } // match: 0x00C3E9A0
    operator const T &() const { return m_xData; } // match: 0x00EBDD80
private:
    Asura_ReferenceWrapper();
    Asura_ReferenceWrapper &operator=(const Asura_ReferenceWrapper &);
    T &m_xData;
};










































































































template <typename T>
class Asura_ConstReferenceWrapper {
public:
    // match: 0x00CBA070
    Asura_ConstReferenceWrapper(const T &xData) : m_xData(xData) {}
    // match: 0x00CBB4E0
    Asura_ConstReferenceWrapper(const Asura_ConstReferenceWrapper<T> &xOther) : m_xData(xOther.m_xData) {}


    operator T const &() const { return m_xData; } // match: 0x00BBEFF0
    // match: 0x018023D0
    bool operator==(const Asura_ConstReferenceWrapper<T> &xOther) const { return m_xData == xOther.m_xData; }
private:
    Asura_ConstReferenceWrapper();
    Asura_ConstReferenceWrapper &operator=(const Asura_ConstReferenceWrapper &);
    const T &m_xData;
};
























































































































// match: 0x00B4CF10
inline Asura_Collection::~Asura_Collection() {}














// match: 0x00B4CE60
inline Asura_Collection::Asura_Collection(Asura_CollectionHelper_Allocation *pxAllocator) : m_pxAllocator(pxAllocator) {}
// match: 0x00BBFBE0
inline Asura_Collection::Asura_Collection(const Asura_Collection &xOther) : m_pxAllocator(xOther.m_pxAllocator) {}







// match: 0x00F31000
inline Asura_Collection &Asura_Collection::operator=(const Asura_Collection &xOther)
{
    m_pxAllocator = xOther.m_pxAllocator;

    return *this;
}



// match: 0x00B5AF10
inline void Asura_Collection::SetAllocator(Asura_CollectionHelper_Allocation *pxAllocator)
{
    if (m_pxAllocator == NULL || pxAllocator == NULL) {
        m_pxAllocator = pxAllocator;
    } else {





        ASURA_ASSERT(false, "Trying to set a collection allocator a second time");
    }
}
