#pragma once

#include "Collections/Asura_Collection.h"
#include "UnitTest/Asura_UnitTest.h"

class Asura_CollectionHelper_Allocation;
struct Asura_CollectionTag_UnsortedData;
template <typename T> class Asura_ConstIterator_RingBuffer;
template <typename T> class Asura_Iterator_RingBuffer;

// pdbx: class template (2 instances in PDB); trait-varying methods omitted
template <typename T>
class Asura_Collection_RingBuffer : public Asura_Collection {
public:
    typedef Asura_Collection PARENT;
    typedef Asura_Collection_RingBuffer<T> THIS_CLASS;
    typedef T DataType;
    typedef Asura_CollectionTag_UnsortedData CategoryType;
    typedef Asura_Iterator_RingBuffer<Asura_Collection_RingBuffer<T> > Iterator;
    typedef Asura_ConstIterator_RingBuffer<Asura_Collection_RingBuffer<T> > ConstIterator;
    typedef Asura_ConstIterator_RingBuffer<Asura_Collection_RingBuffer<T> > SaveIterator;
    Asura_Collection_RingBuffer(Asura_CollectionHelper_Allocation *);
    Asura_Collection_RingBuffer(const unsigned int, Asura_CollectionHelper_Allocation *);
    Asura_Collection_RingBuffer(const Asura_Collection_RingBuffer<T> &);
    ~Asura_Collection_RingBuffer();
    Asura_Collection_RingBuffer<T> &operator=(const Asura_Collection_RingBuffer<T> &);
    bool Reserve(const unsigned int);
    void Release();
    void Clear();
    bool PopBack();
    bool PopFront();
    T *GetBack();
    const T *GetBack() const;
    T *GetFront();
    const T *GetFront() const;
    T &operator[](const unsigned int);
    const T &operator[](const unsigned int) const;
    unsigned int GetSize() const;
    unsigned int GetCapacity() const;
    bool IsEmpty() const;
    bool IsFull() const;
    bool IsIndexValid(const unsigned int) const;
    Asura_Iterator_RingBuffer<Asura_Collection_RingBuffer<T> > GetBegin();
    Asura_ConstIterator_RingBuffer<Asura_Collection_RingBuffer<T> > GetBegin() const;
    Asura_Iterator_RingBuffer<Asura_Collection_RingBuffer<T> > GetEnd();
    Asura_ConstIterator_RingBuffer<Asura_Collection_RingBuffer<T> > GetEnd() const;
    Asura_Iterator_RingBuffer<Asura_Collection_RingBuffer<T> > BeginIteration();
    Asura_ConstIterator_RingBuffer<Asura_Collection_RingBuffer<T> > BeginIteration() const;
    Asura_ConstIterator_RingBuffer<Asura_Collection_RingBuffer<T> > BeginSaveIteration() const;
private:
    /* 0x0004 */ T *m_pxData;
    /* 0x0008 */ unsigned int m_uCapacity;
    /* 0x000C */ unsigned int m_uSize;
    /* 0x0010 */ unsigned int m_uFront;
    /* 0x0014 */ unsigned int m_uBack;
    void Increment(unsigned int &) const;
    void Decrement(unsigned int &) const;
    void *AllocBuffer(const unsigned int);
    void DeallocBuffer(T *&, const unsigned int);
    void ElementDestruct(T *);
    // pdbx: omitted 6 method(s) with varying/trait-dependent signatures
};

// guess: Asura_UnitTestHelper_Erase: read by 1 modules; narrowest common header (2 readers)
// pdbx: class template (10 instances in PDB); trait-varying methods omitted
template <typename T1, typename T2>
class Asura_UnitTestHelper_Erase {
    // pdbx: omitted 1 method(s) with varying/trait-dependent signatures
};

// guess: Asura_UnitTestHelper_FindIterator: read by 1 modules; narrowest common header (2 readers)
// pdbx: class template (10 instances in PDB); trait-varying methods omitted
template <typename T1, typename T2>
class Asura_UnitTestHelper_FindIterator {
    // pdbx: omitted 1 method(s) with varying/trait-dependent signatures
};

// guess: Asura_UnitTestHelper_GetExpectedHash: read by 1 modules; narrowest common header (2 readers)
// pdbx: class template (10 instances in PDB); trait-varying methods omitted
template <typename T1, typename T2>
class Asura_UnitTestHelper_GetExpectedHash {
    // pdbx: omitted 1 method(s) with varying/trait-dependent signatures
};

// guess: Asura_UnitTestHelper_GetExpectedString: read by 1 modules; narrowest common header (2 readers)
// pdbx: class template (10 instances in PDB); trait-varying methods omitted
template <typename T1, typename T2>
class Asura_UnitTestHelper_GetExpectedString {
    // pdbx: omitted 1 method(s) with varying/trait-dependent signatures
};

// guess: Asura_UnitTestHelper_GetNumberStringIndex: read by 1 modules; narrowest common header (2 readers)
// pdbx: class template (10 instances in PDB); trait-varying methods omitted
template <typename T1, typename T2>
class Asura_UnitTestHelper_GetNumberStringIndex {
    // pdbx: omitted 1 method(s) with varying/trait-dependent signatures
};

// guess: Asura_UnitTestHelper_Insert: read by 1 modules; narrowest common header (2 readers)
// pdbx: class template (10 instances in PDB); trait-varying methods omitted
template <typename T1, typename T2>
class Asura_UnitTestHelper_Insert {
    // pdbx: omitted 1 method(s) with varying/trait-dependent signatures
};

// guess: Asura_UnitTestHelper_InsertReturningIterator: read by 1 modules; narrowest common header (2 readers)
// pdbx: class template (10 instances in PDB); trait-varying methods omitted
template <typename T1, typename T2>
class Asura_UnitTestHelper_InsertReturningIterator {
    // pdbx: omitted 1 method(s) with varying/trait-dependent signatures
};

// guess: Asura_UnitTest_Collection: read by 1 modules; narrowest common header (2 readers)
// pdbx: class template (10 instances in PDB)
template <typename T1, typename T2>
class Asura_UnitTest_Collection : public Asura_UnitTest_Test {
protected:
    /* 0x0018 */ Asura_UnitTestHelper_Erase<T1, T2> m_xErase;
    /* 0x0019 */ Asura_UnitTestHelper_FindIterator<T1, T2> m_xFindIterator;
    /* 0x001A */ Asura_UnitTestHelper_Insert<T1, T2> m_xInsert;
    /* 0x001B */ Asura_UnitTestHelper_InsertReturningIterator<T1, T2> m_xInsertReturningIterator;
    /* 0x001C */ Asura_UnitTestHelper_GetNumberStringIndex<T1, T2> m_xGetNumberStringIndex;
    /* 0x001D */ Asura_UnitTestHelper_GetExpectedHash<T1, T2> m_xGetExpectedHash;
    /* 0x001E */ Asura_UnitTestHelper_GetExpectedString<T1, T2> m_xGetExpectedString;
    Asura_UnitTest_Collection(const char *);
private:
    Asura_UnitTest_Collection();
    Asura_UnitTest_Collection(const Asura_UnitTest_Collection<T1, T2> &);
protected:
    void InitialiseEmpty(T1 &);
    void InitialiseFull(T1 &);
    void TestClear(T1 &);
    void TestSerialisation(T1 &, const bool);
    void TestReserveSizeAndCapacity(T1 &);
    void TestIterators(T1 &);
    void TestExpectedOrder(T1 &);
    void TestGetFrontAndBack(T1 &);
    void TestErase(T1 &);
    void TestInsert(T1 &);
    void TestInsertReturningIterator(T1 &);
    void TestFind(T1 &);
    void TestPushPop(T1 &);
    void TestAlgorithmSort(T1 &);
    void TestCopy(T1 &);
    void TestUnion();
    void TestIncludes();
    void TestSwap(T1 &);
    void TestTransform();
public:
    typedef Asura_UnitTest_Test PARENT;
private:
    Asura_UnitTest_Collection<T1, T2> &operator=(const Asura_UnitTest_Collection<T1, T2> &);
};
