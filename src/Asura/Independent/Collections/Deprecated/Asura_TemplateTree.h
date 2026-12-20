#pragma once

class Asura_Chunk_Stream;
template <typename T1, typename T2, typename T3> class Asura_TemplateTree_Node;

// pdbx: 0x3553, 1 bytes
struct Asura_TemplateTree_DefaultCompareFunction {
};

// pdbx: 0x1E3F5, 1 bytes
struct Asura_TemplateTree_FastCompareFunction31Bit {
};

// pdbx: class template (52 instances in PDB)
template <typename T1, typename T2, typename T3>
class Asura_TemplateTree {
public:
    typedef void __cdecl TraverseFunction(T1, T2 *);
    typedef bool __cdecl TraverseWithUserDataFunction(T1, T2 *, void *);
    typedef void __cdecl TraverseFunction_Const(T1, const T2 *);
    typedef bool __cdecl TraverseWithUserDataFunction_Const(T1, const T2 *, void *);
    Asura_TemplateTree();
private:
    Asura_TemplateTree(const Asura_TemplateTree<T1, T2, T3> &);
public:
    ~Asura_TemplateTree();
    Asura_TemplateTree<T1, T2, T3> &operator=(const Asura_TemplateTree<T1, T2, T3> &);
    void Reset();
    T2 *GetData(const T1, const bool) const;
    bool CanAddNode() const;
    T2 *AddNode(const T1, const T2 &);
    T2 *AddNode(const T1, Asura_Chunk_Stream &);
    T2 *AddNode(const T1);
    T2 *AddOrFindNode(const T1, bool *, const bool);
    bool DeleteNode(const T1);
    bool Replace(const T1, const T1);
    float CalculateAverageDepthPerNode() const;
    void SetAutoBalancing(const bool);
    bool IsAutoBalancing() const;
    int GetNumberOfNodes() const;
    T1 *MakeKeyList() const;
    T2 **MakeDataList() const;
    void Traverse(void (__cdecl *)(T1, T2 *));
    void Traverse(bool (__cdecl *)(T1, T2 *, void *), void *);
    void Traverse(void (__cdecl *)(T1, const T2 *)) const;
    void Traverse(bool (__cdecl *)(T1, const T2 *, void *), void *) const;
    void SetParent(Asura_TemplateTree<T1, T2, T3> *);
private:
    void BeginIteration();
    void EndIteration();
    void FreeAll();
    void FreeAllRecursive(Asura_TemplateTree_Node<T1, T2, T3> *);
    Asura_TemplateTree_Node<T1, T2, T3> **FindNode(const T1) const;
    static bool OperatorEquTraverseCallback(T1, const T2 *, void *);
    T1 *MakeKeyListRecursive(Asura_TemplateTree_Node<T1, T2, T3> *, T1 *) const;
    T2 **MakeDataListRecursive(Asura_TemplateTree_Node<T1, T2, T3> *, T2 **) const;
    void TraverseRecursive(Asura_TemplateTree_Node<T1, T2, T3> *, void (__cdecl *)(T1, T2 *));
    bool TraverseRecursive(Asura_TemplateTree_Node<T1, T2, T3> *, bool (__cdecl *)(T1, T2 *, void *), void *);
    void TraverseRecursive(Asura_TemplateTree_Node<T1, T2, T3> *, void (__cdecl *)(T1, const T2 *)) const;
    bool TraverseRecursive(Asura_TemplateTree_Node<T1, T2, T3> *, bool (__cdecl *)(T1, const T2 *, void *), void *) const;
    void FreeDeletedNodesList();
    int Compare(const T1, const Asura_TemplateTree_Node<T1, T2, T3> &, const int) const;
    void RotateOnceLeft(Asura_TemplateTree_Node<T1, T2, T3> *&);
    void RotateOnceRight(Asura_TemplateTree_Node<T1, T2, T3> *&);
    void RotateTwiceLeft(Asura_TemplateTree_Node<T1, T2, T3> *&);
    void RotateTwiceRight(Asura_TemplateTree_Node<T1, T2, T3> *&);
    void ReBalance(Asura_TemplateTree_Node<T1, T2, T3> *&);
    Asura_TemplateTree_Node<T1, T2, T3> *Insert(Asura_TemplateTree_Node<T1, T2, T3> &, Asura_TemplateTree_Node<T1, T2, T3> *&);
    T2 *Insert(Asura_TemplateTree_Node<T1, T2, T3> &);
    Asura_TemplateTree_Node<T1, T2, T3> *Unlink(const T1, Asura_TemplateTree_Node<T1, T2, T3> *&, const int);
    Asura_TemplateTree_Node<T1, T2, T3> *Unlink(const T1);
    /* 0x0000 */ Asura_TemplateTree_Node<T1, T2, T3> *m_pxFirstRoot;
    /* 0x0004 */ int m_iNumberOfNodes;
    /* 0x0008 */ bool m_bTraversalInProgress;
    /* 0x000C */ T1 m_uIterationCount;
    /* 0x0010 */ T1 *m_pxDeletionKeyList;
    /* 0x0014 */ T1 m_uNumberOfNodesToDelete;
    /* 0x0018 */ Asura_TemplateTree<T1, T2, T3> *m_pxParentTree;
    /* 0x001C */ bool m_bAutoBalancing;
};

// pdbx: class template (7 instances in PDB)
template <typename T1, typename T2, typename T3>
class Asura_TemplateTree_ConstIterator {
public:
    Asura_TemplateTree_ConstIterator(const Asura_TemplateTree<T1, T2, T3> &);
private:
    Asura_TemplateTree_ConstIterator();
    Asura_TemplateTree_ConstIterator(const Asura_TemplateTree_ConstIterator<T1, T2, T3> &);
public:
    ~Asura_TemplateTree_ConstIterator();
    void Restart();
    bool Done() const;
    void Next();
    const T2 *GetCurrent() const;
    T1 GetCurrentKey() const;
protected:
    void Begin();
    void End();
    void FillItemArray(const Asura_TemplateTree_Node<T1, T2, T3> *);
private:
    /* 0x0000 */ Asura_TemplateTree<T1, T2, T3> &m_xTree;
    /* 0x0004 */ const Asura_TemplateTree_Node<T1, T2, T3> **m_ppxNodes;
    /* 0x0008 */ T1 m_uNumNodes;
    /* 0x000C */ T1 m_uCurrentNode;
    Asura_TemplateTree_ConstIterator<T1, T2, T3> &operator=(const Asura_TemplateTree_ConstIterator<T1, T2, T3> &);
};

// pdbx: class template (13 instances in PDB)
template <typename T1, typename T2, typename T3>
class Asura_TemplateTree_Iterator {
public:
    Asura_TemplateTree_Iterator(Asura_TemplateTree<T1, T2, T3> &);
private:
    Asura_TemplateTree_Iterator();
    Asura_TemplateTree_Iterator(const Asura_TemplateTree_Iterator<T1, T2, T3> &);
public:
    ~Asura_TemplateTree_Iterator();
    void Restart();
    bool Done() const;
    void Next();
    T2 *GetCurrent() const;
    T1 GetCurrentKey() const;
protected:
    void Begin();
    void End();
    void FillItemArray(Asura_TemplateTree_Node<T1, T2, T3> *);
private:
    /* 0x0000 */ Asura_TemplateTree<T1, T2, T3> &m_xTree;
    /* 0x0004 */ Asura_TemplateTree_Node<T1, T2, T3> **m_ppxNodes;
    /* 0x0008 */ T1 m_uNumNodes;
    /* 0x000C */ T1 m_uCurrentNode;
    /* 0x0010 */ bool m_bIterating;
    Asura_TemplateTree_Iterator<T1, T2, T3> &operator=(const Asura_TemplateTree_Iterator<T1, T2, T3> &);
};

// pdbx: class template (52 instances in PDB)
template <typename T1, typename T2, typename T3>
class Asura_TemplateTree_Node {
public:
    Asura_TemplateTree_Node(const T1, const T2);
    Asura_TemplateTree_Node(const T1, Asura_Chunk_Stream &);
    Asura_TemplateTree_Node(const T1);
private:
    Asura_TemplateTree_Node();
    Asura_TemplateTree_Node(const Asura_TemplateTree_Node<T1, T2, T3> &);
public:
    short CalculateBalanceFactor() const;
    unsigned short CalculateDepth() const;
    void UpdateBalanceFactorAndDepth();
protected:
    float CalculateCulmulativeDepthOfNodes(const unsigned short) const;
private:
    /* 0x0000 */ T1 m_xKey;
    /* 0x0004 */ T2 m_xData;
    /* 0x0008 */ Asura_TemplateTree_Node<T1, T2, T3> *m_pxLower;
    /* 0x000C */ Asura_TemplateTree_Node<T1, T2, T3> *m_pxHigher;
    /* 0x0010 */ short m_sBalanceFactor;
    /* 0x0012 */ unsigned short m_usDepth;
    Asura_TemplateTree_Node<T1, T2, T3> &operator=(const Asura_TemplateTree_Node<T1, T2, T3> &);
};
