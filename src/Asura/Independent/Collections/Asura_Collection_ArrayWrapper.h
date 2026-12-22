#pragma once
#include "Collections/Asura_Collection.h"
#include "Collections/Asura_CollectionHelper_Iteration.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"

struct Asura_CollectionTag_UnsortedData;
template <typename T> class Asura_ConstIterator_RandomAccess;
template <typename T> class Asura_Iterator_RandomAccess;


template <typename T1, int N1>
class Asura_Collection_ArrayWrapper {
public:
    typedef Asura_Collection_ArrayWrapper<T1, N1> THIS_CLASS;
    typedef T1 DataType;
    typedef T1 SerialisationDataType;
    typedef Asura_CollectionTag_UnsortedData CategoryType;
    typedef Asura_Iterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> > Iterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> > ConstIterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> > SaveIterator;
    T1 *GetBack();
    const T1 *GetBack() const;




























































    // match: 0x017AE500
    T1 *GetFront() { return (N1 == 0) ? NULL : &m_xData[0]; }
    // match: 0x017B2EB0
    const T1 *GetFront() const { return (N1 == 0) ? NULL : &m_xData[0]; }













    ConstIterator FindIterator(typename Asura_Collection_Param<T1>::Type) const;
    Iterator FindIterator(typename Asura_Collection_Param<T1>::Type);
    int FindIndex(typename Asura_Collection_Param<T1>::Type) const;
    bool Contains(typename Asura_Collection_Param<T1>::Type) const;
    bool IsIndexValid(const int) const;


    // match: 0x01264B30
    unsigned int GetSize() const { return N1; }
    // match: 0x017AF170
    unsigned int GetCapacity() const { return N1; }
    // match: 0x012C8CA0
    bool IsEmpty() const { return N1 == 0; }
    bool IsFull() const;

    Asura_Iterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> > BeginIteration();
    Asura_ConstIterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> > BeginIteration() const;
    Asura_ConstIterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> > GetBegin() const;
    Asura_Iterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> > GetEnd();
    Asura_ConstIterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> > GetEnd() const;



















private:
    // match: 0x01292330
    T1 *GetPointerToBegin() { return m_xData; }

    // match: 0x012C8CE0
    const T1 *GetPointerToBegin() const { return m_xData; }
    T1 *GetPointerToEnd();
    const T1 *GetPointerToEnd() const;
public:
    friend class Asura_ConstIterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> >; // guess: friends, the iterators call the private GetPointerToBegin
    friend class Asura_Iterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> >;




    // match: 0x017AFF10
    Asura_Collection_ArrayWrapper() {
    }





    // match: 0x01289240
    Asura_Collection_ArrayWrapper(const Asura_Collection_ArrayWrapper<T1, N1> &xOther) {
        if (xOther.GetCapacity() > GetCapacity()) {

            ASURA_ASSERT(false, "Cant copy this array wrapper over, its too large.");

        } else {

            for (unsigned int u = 0; u < xOther.GetCapacity(); u++) {

                m_xData[u] = xOther[u];
            }
        }
    }




    // match: 0x017AFF90
    ~Asura_Collection_ArrayWrapper()
    {
    }





    // match: 0x012893D0
    Asura_Collection_ArrayWrapper<T1, N1> &operator=(const Asura_Collection_ArrayWrapper<T1, N1> &xOther) {

        if (this != &xOther) {

            if (xOther.GetCapacity() > GetCapacity()) {

                ASURA_ASSERT(false, "Cant copy this array wrapper over, its too large.");

            } else {

                for (unsigned int u = 0; u < xOther.GetCapacity(); u++) {

                    m_xData[u] = xOther[u];
                }
            }
        }

        return *this;
    }

    // match: 0x017AE560
    T1 &operator[](const unsigned int uIndex)
    {
        if (uIndex >= GetCapacity())
        {
            ASURA_ASSERT(false, "ArrayWrapper index out of range, returning first element");
            return m_xData[0];
        }
        else
        {
            return m_xData[uIndex];
        }
    }

    // match: 0x012894F0
    const T1 &operator[](const unsigned int uIndex) const
    {
        if (uIndex >= GetCapacity())
        {
            ASURA_ASSERT(false, "ArrayWrapper index out of range, returning first element");
            return m_xData[0];
        }
        else
        {
            return m_xData[uIndex];
        }
    }

private:
    /* 0x0000 */ T1 m_xData[N1];
public:














    // match: 0x012B0C90
    Asura_ConstIterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> > BeginSaveIteration() const {
        return Asura_CollectionIterator_Factory<ConstIterator>::Create(*this);
    }


    // match: 0x01289690
    Asura_Iterator_RandomAccess<Asura_Collection_ArrayWrapper<T1, N1> > GetBegin() {
        return Asura_CollectionIterator_Factory<Iterator>::Create(*this, GetPointerToBegin());
    }

};

namespace Asura_CollectionHelper_Serialisation {
namespace Implementation {
template <class T1, int N1>
struct BeginReadingCollection<Asura_Collection_ArrayWrapper<T1, N1> > {










































































    // match: 0x01295960
    bool operator()(Asura_Collection_ArrayWrapper<T1, N1> &xCollection, const unsigned int uNumElements) {
        if (uNumElements == N1) {

            return true;

        } else {

            ASURA_ASSERT(false, "Mismatch between capacity and number of elements when reading an \"Asura_Collection_ArrayWrapper\" - all data will be lost!");
            return false;
        }
    }
};
template <class T1, int N1, class DataType>
struct InsertReadDataIntoCollection<Asura_Collection_ArrayWrapper<T1, N1>, DataType> {





    // match: 0x01295A20
    bool operator()(Asura_Collection_ArrayWrapper<T1, N1> &xCollection, const unsigned int uIndex, const DataType &xData) {
        xCollection[uIndex] = xData;
        return true;
    }
};
}
}
