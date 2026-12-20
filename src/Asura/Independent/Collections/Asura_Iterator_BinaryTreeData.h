#pragma once

template <typename T1, typename T2> class Asura_ConstIterator_BinaryTree;
struct Asura_IteratorTag_Forward;

// pdbx: class template (16 instances in PDB); trait-varying methods omitted
namespace Asura_CollectionHelper_Algorithms { namespace Implementation {
template <typename T1, typename T2, typename T3>
class BinaryTree_StackElement {
public:
    enum State {
        NO_NODES_VISITED = 0,
        LOWER_NODE_VISITED = 1,
        NODE_VISITED = 2,
        HIGHER_NODE_VISITED = 3,
        MAX_STATES = 4,
    };
    Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<T1, T2, T3> &operator=(const Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<T1, T2, T3> &);
    T3 *VisitLowerNode();
    T3 *VisitNode();
    T3 *VisitHigherNode();
    T3 *GetNode();
    const T3 *GetNode() const;
    T1 GetKey();
    void GetData(const T2 *&) const;
    void GetData(T2 *&);
    bool HasNotVisitedAnyNodes() const;
    bool HasVisitedLowerNode() const;
    bool HasVisitedNode() const;
    bool HasVisitedHigherNode() const;
private:
    /* 0x0000 */ T3 *m_pxNode;
    /* 0x0004 */ State m_eState;
    // pdbx: omitted 3 method(s) with varying/trait-dependent signatures
};
} }

// pdbx: class template (15 instances in PDB); trait-varying methods omitted
template <typename T1, typename T2>
class Asura_Iterator_BinaryTree : public Asura_ConstIterator_BinaryTree<T1, T2> {
public:
    typedef Asura_Iterator_BinaryTree<T1, T2> THIS_CLASS;
    typedef Asura_ConstIterator_BinaryTree<T1, T2> PARENT;
    typedef T1 CollectionType;
    typedef T2 DataType;
    typedef Asura_IteratorTag_Forward CategoryType;
    Asura_Iterator_BinaryTree<T1, T2> &operator=(const Asura_Iterator_BinaryTree<T1, T2> &);
    const Asura_Iterator_BinaryTree<T1, T2> &operator++();
    Asura_Iterator_BinaryTree<T1, T2> operator++(int);
    T2 &GetData() const;
    T2 *GetDataPointer() const;
    // pdbx: omitted 4 method(s) with varying/trait-dependent signatures
};

// pdbx: class templates owned here that were not generalised:
//   Asura_ConstIterator_BinaryTree (16 instances: data member 'm_pxCurrentElement' type does not generalise consistently)
