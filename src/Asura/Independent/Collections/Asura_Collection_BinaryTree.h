#pragma once

#include "Collections/Asura_Collection.h"

class Asura_CollectionHelper_Allocation;
struct Asura_CollectionTag_SortedKeyData;
template <typename T1, typename T2> class Asura_ConstIterator_BinaryTree;
template <typename T1, typename T2> class Asura_Iterator_BinaryTree;
template <typename T1, typename T2> class Asura_Pair;

// pdbx: class template (16 instances in PDB); trait-varying methods omitted
template <typename T1, typename T2, typename T3>
class Asura_CollectionNode_BinaryTree {
public:
    typedef Asura_Pair<T1, T2> KeyDataPair;
private:
    Asura_CollectionNode_BinaryTree();
    Asura_CollectionNode_BinaryTree(const Asura_CollectionNode_BinaryTree<T1, T2, T3> &);
public:
    short CalculateBalanceFactor() const;
    unsigned short CalculateDepth() const;
    void UpdateBalanceFactorAndDepth();
    float CalculateCulmulativeDepthOfNodes(const unsigned short) const;
    bool Compare(const Asura_CollectionNode_BinaryTree<T1, T2, T3> &) const;
    static Asura_CollectionNode_BinaryTree<T1, T2, T3> *Insert(const bool, Asura_CollectionNode_BinaryTree<T1, T2, T3> &, Asura_CollectionNode_BinaryTree<T1, T2, T3> *&);
    T1 GetKey() const;
    T2 &GetData();
    const T2 &GetData() const;
    void GetData(T2 *&);
    void GetData(const T2 *&) const;
    void GetData(Asura_Pair<T1, T2> *&);
    void GetData(const Asura_Pair<T1, T2> *&) const;
    T2 *GetDataPointer();
    const T2 *GetDataPointer() const;
    Asura_CollectionNode_BinaryTree<T1, T2, T3> *GetLowerNode();
    const Asura_CollectionNode_BinaryTree<T1, T2, T3> *GetLowerNode() const;
    Asura_CollectionNode_BinaryTree<T1, T2, T3> *GetHigherNode();
    const Asura_CollectionNode_BinaryTree<T1, T2, T3> *GetHigherNode() const;
    typedef Asura_CollectionNode_BinaryTree<T1, T2, T3> Node;
private:
    /* 0x0000 */ Asura_Pair<T1, T2> m_xKeyDataPair;
    /* 0x0008 */ Asura_CollectionNode_BinaryTree<T1, T2, T3> *m_pxLower;
    /* 0x000C */ Asura_CollectionNode_BinaryTree<T1, T2, T3> *m_pxHigher;
    /* 0x0010 */ short m_sBalanceFactor;
    /* 0x0012 */ unsigned short m_usDepth;
    Asura_CollectionNode_BinaryTree<T1, T2, T3> &operator=(const Asura_CollectionNode_BinaryTree<T1, T2, T3> &);
    static void RotateOnceLeft(Asura_CollectionNode_BinaryTree<T1, T2, T3> *&);
    static void RotateOnceRight(Asura_CollectionNode_BinaryTree<T1, T2, T3> *&);
    static void RotateTwiceLeft(Asura_CollectionNode_BinaryTree<T1, T2, T3> *&);
    static void RotateTwiceRight(Asura_CollectionNode_BinaryTree<T1, T2, T3> *&);
    static void ReBalance(Asura_CollectionNode_BinaryTree<T1, T2, T3> *&);
    // pdbx: omitted 6 method(s) with varying/trait-dependent signatures
};

// pdbx: class template (16 instances in PDB); trait-varying methods omitted
template <typename T1, typename T2, typename T3>
class Asura_Collection_BinaryTree : public Asura_Collection {
public:
    typedef Asura_Collection PARENT;
    typedef Asura_Collection_BinaryTree<T1, T2, T3> THIS_CLASS;
    typedef Asura_CollectionNode_BinaryTree<T1, T2, T3> Node;
    typedef T1 KeyType;
    typedef T2 DataType;
    typedef T3 CmpType;
    typedef Asura_Pair<T1, T2> SerialisationDataType;
    typedef Asura_CollectionTag_SortedKeyData CategoryType;
    typedef Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<T1, T2, T3>, T2> Iterator;
    typedef Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<T1, T2, T3>, T2> ConstIterator;
    typedef Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<T1, T2, T3>, Asura_Pair<T1, T2> > SaveIterator;
    Asura_Collection_BinaryTree(Asura_CollectionHelper_Allocation *);
    Asura_Collection_BinaryTree(const Asura_Collection_BinaryTree<T1, T2, T3> &);
    ~Asura_Collection_BinaryTree();
    Asura_Collection_BinaryTree<T1, T2, T3> &operator=(const Asura_Collection_BinaryTree<T1, T2, T3> &);
    bool Insert(const Asura_Pair<T1, T2> &);
    Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<T1, T2, T3>, T2> InsertReturningIterator(const Asura_Pair<T1, T2> &);
    void Clear();
    bool Erase(Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<T1, T2, T3>, T2> &);
    bool IsEmpty() const;
    Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<T1, T2, T3>, T2> BeginIteration();
    Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<T1, T2, T3>, T2> BeginIteration() const;
    Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<T1, T2, T3>, T2> GetBegin();
    Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<T1, T2, T3>, T2> GetBegin() const;
    Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<T1, T2, T3>, T2> GetEnd();
    Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<T1, T2, T3>, T2> GetEnd() const;
    Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<T1, T2, T3>, Asura_Pair<T1, T2> > BeginSaveIteration() const;
    void SetAutoBalancing(const bool);
    bool IsAutoBalancing() const;
private:
    /* 0x0004 */ Asura_CollectionNode_BinaryTree<T1, T2, T3> *m_pxFirstRoot;
    /* 0x0008 */ int m_iNumberOfNodes;
    /* 0x000C */ bool m_bAutoBalancing;
    void DeallocateNode(Asura_CollectionNode_BinaryTree<T1, T2, T3> *);
    // pdbx: omitted 11 method(s) with varying/trait-dependent signatures
};
