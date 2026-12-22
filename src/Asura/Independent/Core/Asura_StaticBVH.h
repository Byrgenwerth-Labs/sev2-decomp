#pragma once
#include "Visibility/Asura_Visibility_System.h"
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
    // match: 0x00B596F0
    Asura_StaticBVH() : m_pxNodes(NULL), m_uNumberOfNodes(0), m_uFirstNodeWithLeaves(0) {}
    // match: 0x00B598A0
    ~Asura_StaticBVH() { Reset(); }
    void Reset();
    unsigned int GetFirstNodeWithLeaves() const;
    // match: 0x00B41580
    unsigned int GetNumberOfNodes() const { return m_uNumberOfNodes; }
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    const Asura_StaticBVH_Node &GetNode(unsigned int uNode) const;
    template<typename T> void TestAABB(const Asura_Bounding_Box &xAABB, T &tFunctor) const;
    template<typename T> void TestRay(T &tFunctor) const;
    template<typename T> void TestVisibility(T &tFunctor) const;

private:
    void FixUpImplicitChildren();
    Asura_StaticBVH_Node *m_pxNodes;
    unsigned int m_uNumberOfNodes;
    unsigned int m_uFirstNodeWithLeaves;
    static const unsigned int s_uChunkVersion;
};


























































































// match: 0x010F1560
template <typename T>
void Asura_StaticBVH::TestAABB(const Asura_Bounding_Box &xAABB, T &tFunctor) const
{
    if (!m_pxNodes) return;

    Asura_Mem::Prefetch128Bytes(m_pxNodes, 0);


    Asura_QuadAABB xTestAABB;
    xTestAABB.Set(xAABB);


    unsigned int auNodeStack[128];
    unsigned int uNodeStackIdx = 0;

    auNodeStack[uNodeStackIdx++] = 0;

    while (uNodeStackIdx)
    {


        unsigned int uNode = auNodeStack[--uNodeStackIdx];

        const Asura_StaticBVH_Node &xNode = m_pxNodes[uNode];

        unsigned int uIntersections = xNode.m_xQuadAABB.TestAABBs(xTestAABB);


        for (unsigned int u = 0; u < 4; ++u)
        {
            if (uIntersections & (1 << u))
            {
                unsigned int uNumberOfLeaves = xNode.m_axLeafData[u].m_uNumberOfLeaves;
                unsigned int uChild = xNode.m_axLeafData[u].m_uStartLeafIndex;

                if (uNumberOfLeaves)
                {


                    do
                    {
                        tFunctor(uChild++);
                    }
                    while (--uNumberOfLeaves);
                }
                else if (uChild)
                {
                    Asura_Mem::Prefetch128Bytes(&m_pxNodes[uChild], 0);
                    auNodeStack[uNodeStackIdx++] = uChild;
                }
            }
        }
    }
}

















































// match: 0x010F18B0
template <typename T>
void Asura_StaticBVH::TestRay(T &tFunctor) const
{
    if (!m_pxNodes) return;

    Asura_Mem::Prefetch128Bytes(m_pxNodes, 0);

    Asura_Ray xRay(tFunctor.GetRayOrigin(), tFunctor.GetRayDirection());


    unsigned int auNodeStack[128];
    unsigned int uNodeStackIdx = 0;

    auNodeStack[uNodeStackIdx++] = 0;

    while (uNodeStackIdx)
    {


        unsigned int uNode = auNodeStack[--uNodeStackIdx];

        const Asura_StaticBVH_Node &xNode = m_pxNodes[uNode];

        unsigned int uIntersections = xNode.m_xQuadAABB.TestRay(xRay, tFunctor.GetCurrentMaxDistance());


        for (unsigned int u = 0; u < 4; ++u)
        {
            if (uIntersections & (1 << u))
            {
                unsigned int uNumberOfLeaves = xNode.m_axLeafData[u].m_uNumberOfLeaves;
                unsigned int uChild = xNode.m_axLeafData[u].m_uStartLeafIndex;

                if (uNumberOfLeaves)
                {


                    do
                    {
                        tFunctor(uChild++);
                    }
                    while (--uNumberOfLeaves);
                }
                else if (uChild)
                {
                    Asura_Mem::Prefetch128Bytes(&m_pxNodes[uChild], 0);
                    auNodeStack[uNodeStackIdx++] = uChild;
                }
            }
        }
    }
}

// match: 0x0114FA60
template <typename T>
void Asura_StaticBVH::TestVisibility(T &tFunctor) const
{
    if (!m_pxNodes) return;

    Asura_Mem::Prefetch128Bytes(m_pxNodes, 0);

    unsigned int auNodeStack[128];
    unsigned int uNodeStackIdx = 0;
    const unsigned int uCurrentFrameStamp = Asura_Timers::GetFrameNumber();

    auNodeStack[uNodeStackIdx] = 0;
    ++uNodeStackIdx;

    while (uNodeStackIdx) {
        unsigned int uNode = auNodeStack[--uNodeStackIdx];
        Asura_StaticBVH_Node &xNode = m_pxNodes[uNode];

        for (unsigned int u = 0; u < 4; ++u) {
            Asura_Bounding_Box xAABB;
            xNode.m_xQuadAABB.GetAABB(xAABB, u);

            unsigned int uNumberOfLeaves = xNode.m_axLeafData[u].m_uNumberOfLeaves;
            unsigned int uChild = xNode.m_axLeafData[u].m_uStartLeafIndex;

            if (Asura_Camera::IsAABBInFrustum(xAABB)) {
                if (xNode.m_auVisStamps[u] < uCurrentFrameStamp) {
                    bool bIsLeaf = (uNumberOfLeaves != 0);
                    if (!Asura_Visibility_System::IsAABBVisible(xAABB, false, bIsLeaf)) {
                        continue;
                    }
                    xNode.m_auVisStamps[u] = uCurrentFrameStamp + Asura_Random::GetIntU(10, 20);
                }

                if (uNumberOfLeaves) {
                    do {
                        tFunctor(uChild++);
                    } while (--uNumberOfLeaves);
                } else if (uChild) {
                    Asura_Mem::Prefetch128Bytes(&m_pxNodes[uChild], 0);
                    auNodeStack[uNodeStackIdx++] = uChild;
                }
            }
        }
    }
}













































class Asura_StaticBVH_Creator {
public:
    template<typename T> Asura_StaticBVH_Creator(Asura_StaticBVH &xBVH, T &tHelper, bool bUseLeafThresholdAndReorder);
    // match: 0x00B45CB0
    ~Asura_StaticBVH_Creator() {}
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













// match: 0x0102E560
template <typename T>
Asura_StaticBVH_Creator::Asura_StaticBVH_Creator(Asura_StaticBVH &xBVH, T &tHelper, bool bUseLeafThresholdAndReorder)
{
    xBVH.Reset();

    m_uNumberOfLeaves = tHelper.GetNumberOfItems();
    m_uLeafThreshold = 3;
    m_uNewOrderIndex = 0;
    m_uNumberOfNodes = 0;

    if (m_uNumberOfLeaves == 0) return;

    if (m_uNumberOfLeaves <= 4)
    {
        xBVH.m_uNumberOfNodes = 1;
        xBVH.m_pxNodes = static_cast<Asura_StaticBVH_Node *>(Asura_AllocateAlign(sizeof(Asura_StaticBVH_Node), ASURA_ALIGN_128_BYTE, __FILE__, __LINE__, 0));

        Asura_StaticBVH_Node &xNode = xBVH.m_pxNodes[0];


        Asura_Bounding_Box axAABB[4];
        for (unsigned int u = 0; u < 4; ++u)
        {
            if (u < m_uNumberOfLeaves)
            {
                tHelper.GetAABB(u, axAABB[u]);
                xNode.m_axLeafData[u].m_uNumberOfLeaves = 1;
                xNode.m_axLeafData[u].m_uStartLeafIndex = u;
            }
            else
            {
                axAABB[u].Reset();
                xNode.m_axLeafData[u].m_uNumberOfLeaves = 0;
                xNode.m_axLeafData[u].m_uStartLeafIndex = 0;
            }
            xNode.m_auVisStamps[u] = 0;
        }

        xNode.m_xQuadAABB.Set(axAABB[0], axAABB[1], axAABB[2], axAABB[3]);

        if (bUseLeafThresholdAndReorder)
        {
            unsigned int axNewOrder[4] = { 0, 1, 2, 3 };
            tHelper.ReorderItems(axNewOrder);
        }
        return;
    }



    m_pxConstructionLeaf = new Asura_StaticBVH_ConstructionLeaf[m_uNumberOfLeaves];



    m_uNumberOfConstructionNodes = (m_uNumberOfLeaves * 2) - 1;
    m_pxConstructionNode = new Asura_StaticBVH_ConstructionNode[m_uNumberOfConstructionNodes];









    {
        unsigned int uUpperLeaves = 4;
        while (m_uNumberOfLeaves > uUpperLeaves)
        {
            uUpperLeaves <<= 2;
        }
        m_uEstimatedNumberOfNodes = (uUpperLeaves - 1) / 3;
    }



    {
        unsigned int uMemRequired = m_uEstimatedNumberOfNodes * sizeof(Asura_StaticBVH_Node);
        m_pxFinalNodes = static_cast<Asura_StaticBVH_Node *>(Asura_AllocateAlign(uMemRequired, ASURA_ALIGN_128_BYTE, __FILE__, __LINE__, 0));
    }






    for (unsigned int uIndex = 0; uIndex < m_uNumberOfLeaves; ++uIndex)
    {
        Asura_Bounding_Box xAABB;
        tHelper.GetAABB(uIndex, xAABB);

        m_pxConstructionLeaf[uIndex].m_xAABB = xAABB;
        m_pxConstructionLeaf[uIndex].m_xCentre = xAABB.CalculateCentre();
        m_pxConstructionLeaf[uIndex].m_uIndex = uIndex;
    }










    for (unsigned int u = m_uNumberOfConstructionNodes; u > 0; )
    {
        Asura_StaticBVH_ConstructionNode &xNode = m_pxConstructionNode[--u];
        xNode.m_uLeafIndex = 0xFFFFFFFF;
        xNode.m_uQuadNode = 0xFFFFFFFF;

        const unsigned int uLeft = (u * 2) + 1;

        if (uLeft >= m_uNumberOfConstructionNodes)
        {
            xNode.m_uNumberOfLeavesToLeft = 1;
            xNode.m_uNumberOfLeavesToRight = 0;
        }
        else
        {



            ASURA_ASSERT(uLeft+1 < m_uNumberOfConstructionNodes, "Code bug: balancing error");


            Asura_StaticBVH_ConstructionNode &xLeftNode = m_pxConstructionNode[uLeft];
            xNode.m_uNumberOfLeavesToLeft = xLeftNode.m_uNumberOfLeavesToLeft + xLeftNode.m_uNumberOfLeavesToRight;


            Asura_StaticBVH_ConstructionNode &xRightNode = m_pxConstructionNode[uLeft + 1];
            xNode.m_uNumberOfLeavesToRight = xRightNode.m_uNumberOfLeavesToLeft + xRightNode.m_uNumberOfLeavesToRight;
        }
    }




    SplitNode(0, 0, m_uNumberOfLeaves - 1);


    for (unsigned int u = m_uNumberOfConstructionNodes; u > 0; )
    {
        Asura_StaticBVH_ConstructionNode &xNode = m_pxConstructionNode[--u];
        const unsigned int uLeft = (u * 2) + 1;


        if (uLeft < m_uNumberOfConstructionNodes)
        {
            Asura_StaticBVH_ConstructionNode &xLeftNode = m_pxConstructionNode[uLeft];
            Asura_StaticBVH_ConstructionNode &xRightNode = m_pxConstructionNode[uLeft + 1];

            xNode.m_xAABB = xLeftNode.m_xAABB;
            xNode.m_xAABB.Set(xRightNode.m_xAABB);
        }
    }











    if (bUseLeafThresholdAndReorder)
    {
        m_puNewLeafOrder = new unsigned int[m_uNumberOfLeaves];
        CollapseTreeWithThreshold(0, 0);
        tHelper.ReorderItems(m_puNewLeafOrder);
        delete[] m_puNewLeafOrder;
    }
    else
    {
        CollapseTree_BottomUp();
    }


    {
        unsigned int uMemRequired = m_uNumberOfNodes * sizeof(Asura_StaticBVH_Node);

        xBVH.m_uNumberOfNodes = m_uNumberOfNodes;
        xBVH.m_pxNodes = static_cast<Asura_StaticBVH_Node *>(Asura_AllocateAlign(uMemRequired, ASURA_ALIGN_128_BYTE, __FILE__, __LINE__, 0));

        Asura_Mem::Copy(xBVH.m_pxNodes, m_pxFinalNodes, uMemRequired);

        for (unsigned int u = 0; u < m_uNumberOfNodes; ++u)
        {




            unsigned int uLeaves = m_pxFinalNodes[u].m_axLeafData[0].m_uNumberOfLeaves + m_pxFinalNodes[u].m_axLeafData[1].m_uNumberOfLeaves + m_pxFinalNodes[u].m_axLeafData[2].m_uNumberOfLeaves + m_pxFinalNodes[u].m_axLeafData[3].m_uNumberOfLeaves;
            if (uLeaves)
            {
                xBVH.m_uFirstNodeWithLeaves = u;
                break;
            }
        }
    }

    if (bUseLeafThresholdAndReorder)
    {
        xBVH.FixUpImplicitChildren();
    }



    Asura_DeallocateAlign(m_pxFinalNodes, __FILE__, __LINE__);
    delete[] m_pxConstructionNode;
    delete[] m_pxConstructionLeaf;

    m_puNewLeafOrder = NULL;
    m_pxFinalNodes = NULL;
    m_pxConstructionNode = NULL;
    m_pxConstructionLeaf = NULL;
}
