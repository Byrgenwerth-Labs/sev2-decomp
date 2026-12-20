#pragma once

class Asura_Chunk_Stream;
class Asura_StaticBVH_ConstructionNode;
class Asura_StaticBVH_ConstructionLeaf;

class Asura_StaticBVH_Node {
public:
    Asura_QuadAABB m_xQuadAABB;
    union {
        struct {
            unsigned int m_uNumberOfLeaves : 8;
            unsigned int m_uStartLeafIndex : 24;
        } m_axLeafData[4];
        unsigned int m_auLeafData[4];
    };
    unsigned int m_auVisStamps[4];
};
































class Asura_StaticBVH {
    friend class Asura_StaticBVH_Creator;
public:
    Asura_StaticBVH();
    ~Asura_StaticBVH();
    void Reset();
    unsigned int GetFirstNodeWithLeaves() const;
    unsigned int GetNumberOfNodes() const;
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    const Asura_StaticBVH_Node &GetNode(unsigned int uNode) const;

    template<typename T> void TestAABB(const Asura_Bounding_Box &xAABB, T &tFunctor) const;
    template<typename T> void TestRay(T &tFunctor) const;
    template<typename T> void TestVisibility(T *tFunctor) const;

private:
    void FixUpImplicitChildren();
    Asura_StaticBVH_Node *m_pxNodes;
    unsigned int m_uNumberOfNodes;
    unsigned int m_uFirstNodeWithLeaves;
    static const unsigned int s_uChunkVersion;
};




















































































































































































































































































































































class Asura_StaticBVH_Creator {
public:
    template<typename T> Asura_StaticBVH_Creator(Asura_StaticBVH &xBVH, T &tHelper, bool bUseLeafThresholdAndReorder);
    ~Asura_StaticBVH_Creator();

private:
    void SplitNode(const unsigned int uNode, const unsigned int uStartLeaf, const unsigned int uEndLeaf);
    void CollapseTree(const unsigned int uConstructionNode, const unsigned int uNewNode);
    void CollapseTreeWithThreshold(const unsigned int uConstructionNode, const unsigned int uNewNode);
    void CollapseTree_BottomUp();
    void GetLeavesForNewOrder(unsigned int uConstructionNode);
    void SortLeavesOnAxis(const unsigned int uAxis, const unsigned int uStartLeaf, const unsigned int uNumberOfLeaves);

    unsigned int m_uNumberOfLeaves;
    unsigned int m_uNumberOfNodes;
    unsigned int m_uEstimatedNumberOfNodes;
    unsigned int m_uNumberOfConstructionNodes;
    Asura_StaticBVH_ConstructionNode *m_pxConstructionNode;
    Asura_StaticBVH_ConstructionLeaf *m_pxConstructionLeaf;
    Asura_StaticBVH_Node *m_pxFinalNodes;
    unsigned int m_uNewOrderIndex;
    unsigned int *m_puNewLeafOrder;
    unsigned int m_uLeafThreshold;
};












































class Asura_StaticBVH_ConstructionLeaf {
public:
    Asura_Vector_3 m_xCentre;
    unsigned int m_uIndex;
    Asura_Bounding_Box m_xAABB;
};

class Asura_StaticBVH_ConstructionNode {
public:
    Asura_Bounding_Box m_xAABB;
    unsigned int m_uNumberOfLeavesToLeft;
    unsigned int m_uNumberOfLeavesToRight;
    unsigned int m_uLeafIndex;
    unsigned int m_uQuadNode;



    // match: 0x00CDED60
    bool IsQuadNode() const { return m_uQuadNode != 0xFFFFFFFF; }
    // match: 0x00CDDC40
    bool IsLeaf() const { return m_uLeafIndex != 0xFFFFFFFF; }
};
