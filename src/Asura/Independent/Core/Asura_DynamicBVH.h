#pragma once

template <typename T> class Asura_DynamicBVH_Node;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;

// pdbx: class template (8 instances in PDB)
template <typename T>
class Asura_DynamicBVH {
public:
    Asura_DynamicBVH();
    ~Asura_DynamicBVH();
    void Reset();
    template<class B, class I> void CreateOrRefit(I &xIt);
    template<class B, class I> void CreateOrRefit(B &xBBRetrievalWrapper, I &xIt);
    template<class F> void TestVisibility(F &xCBFunctor) const;
    void RemoveObject(const T *);
    void TestRay(const Asura_LOS_InputData &, Asura_LOS_OutputData &) const;
    unsigned int GetNumberOfLeaves() const;
    unsigned int GetMaxDepth() const;
    void SetLeafObjectDeallocator(void (__cdecl *)(T *));
private:
    template<class B, class I> void Create(B &xBBRetrievalWrapper, I &xIt);
    template<class B> void Refit(B &xBBRetrievalWrapper);
    /* 0x0000 */ Asura_DynamicBVH_Node<T> *m_pxTree;
    /* 0x0004 */ unsigned int m_uNumberOfLeaves;
    /* 0x0008 */ unsigned int m_uNumberOfNodes;
    /* 0x000C */ unsigned int m_uMaxDepth;
    /* 0x0010 */ unsigned int m_uLastRefitStamp;
    /* 0x0014 */ unsigned int m_uNumberOfRefits;
    /* 0x0018 */ unsigned int m_uMaxNumberOfRefits;
    /* 0x001C */ void (__cdecl *m_pfnLeafObjectDeallocator)(T *);
};

// guess: Asura_DynamicBVH_ConstructionLeaf: read by 7 modules; narrowest common header (586 readers)
// pdbx: class template (8 instances in PDB)
template <typename T>
class Asura_DynamicBVH_ConstructionLeaf {
public:
    /* 0x0000 */ Asura_Bounding_Box m_xAABB;
    /* 0x0018 */ Asura_Vector_3 m_xCentre;
    /* 0x0024 */ T *m_pxLeafObject;
};

// guess: Asura_DynamicBVH_ConstructionStack: read by 7 modules; narrowest common header (586 readers)
// pdbx: class template (8 instances in PDB)
template <typename T>
class Asura_DynamicBVH_ConstructionStack {
public:
    /* 0x0000 */ Asura_DynamicBVH_Node<T> *m_pxNode;
    /* 0x0004 */ unsigned int m_uStartIndex;
    /* 0x0008 */ unsigned int m_uEndIndex;
};

// guess: Asura_DynamicBVH_Node: read by 18 modules; narrowest common header (586 readers)
// pdbx: class template (8 instances in PDB)
template <typename T>
class Asura_DynamicBVH_Node {
public:
    /* 0x0000 */ Asura_Bounding_Box m_xAABB;
    /* 0x0018 */ unsigned int m_uLeftChild;
    /* 0x001C */ T *m_pxLeafObject;
    /* 0x0020 */ unsigned int m_uVisibilityFrameStamp;
};

// pdbx: class templates owned here that were not generalised:
//   Asura_DynamicBVH_TestRayFunctor_LOS (1 instance: only 1 complete instance (cannot distinguish template parameter from fixed types))
