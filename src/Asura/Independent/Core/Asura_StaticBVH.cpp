#include "Core/Asura_StaticBVH.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01938B0C
const unsigned int Asura_StaticBVH::s_uChunkVersion = 2;












































// match: 0x00CDD0B0
void Asura_StaticBVH::Reset()
{
    Asura_DeallocateAlign(m_pxNodes, __FILE__, __LINE__);
    m_pxNodes = NULL;

    m_uNumberOfNodes = 0;
    m_uFirstNodeWithLeaves = 0;
}

// match: 0x00CDD140
const Asura_StaticBVH_Node &Asura_StaticBVH::GetNode(unsigned int uNode) const
{
    ASURA_ASSERT(uNode < m_uNumberOfNodes, "Code bug: invalid index");
    return m_pxNodes[uNode];
}




// match: 0x00CDD200
bool Asura_StaticBVH::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{

    Reset();

    Asura_Chunk_Stream_ReadHelper<1> xReadHelper(xStream);

    if (!xReadHelper.ReadAndCheckVersion(s_uChunkVersion)) { return false; }


    xReadHelper.Read(1, m_uNumberOfNodes);
    xReadHelper.Read(2, m_uFirstNodeWithLeaves);

    if (m_uNumberOfNodes > 0) {

        const unsigned int uSizeToRead = m_uNumberOfNodes * sizeof(Asura_StaticBVH_Node);

        m_pxNodes = static_cast<Asura_StaticBVH_Node *>(Asura_AllocateAlign(uSizeToRead, ASURA_ALIGN_128_BYTE, __FILE__, __LINE__, 0));

        if (m_pxNodes == NULL) {

            xStream.Skip(uSizeToRead);
            return false;
        }

        xReadHelper.ReadRaw(1, uSizeToRead, m_pxNodes);

        if (xReadHelper.GetVersion() == 1) {





            FixUpImplicitChildren();



            m_uFirstNodeWithLeaves = (m_uNumberOfNodes - 1) / 4;
        }
    }

    return true;

}
// match: 0x00CDD3C0
void Asura_StaticBVH::FixUpImplicitChildren()
{





    for (unsigned int uNode = 0; uNode < m_uNumberOfNodes; ++uNode) {

        Asura_StaticBVH_Node &xNode = m_pxNodes[uNode];

        for (unsigned int u = 0; u < 4; ++u) {

            unsigned int uChild = uNode * 4 + 1 + u;



            if (!xNode.m_axLeafData[u].m_uNumberOfLeaves) {



                if (uChild > m_uNumberOfNodes) { uChild = 0; }
                xNode.m_axLeafData[u].m_uStartLeafIndex = uChild;
            }
        }
    }
}


































































// match: 0x00CDD4D0
void Asura_StaticBVH_Creator::CollapseTree(const unsigned int uConstructionNode, const unsigned int uNewNode)
{



















    const unsigned int uLeft = uConstructionNode * 2 + 1;
    const unsigned int uRight = uConstructionNode * 2 + 2;

    ASURA_ASSERT(uLeft<m_uNumberOfConstructionNodes && uRight<=m_uNumberOfConstructionNodes, "Code bug: node out of range");

    const Asura_StaticBVH_ConstructionNode &xLeftNode = m_pxConstructionNode[uLeft];
    const Asura_StaticBVH_ConstructionNode &xRightNode = m_pxConstructionNode[uRight];
    Asura_StaticBVH_Node &xNode = m_pxFinalNodes[uNewNode];

    m_uNumberOfNodes = Asura_Maths::Max(uNewNode + 1, m_uNumberOfNodes);
    // BUG: the original assert compares the estimate to itself.
    ASURA_ASSERT(m_uEstimatedNumberOfNodes >= m_uEstimatedNumberOfNodes, "Code bug: node estimate wrong");


    for (unsigned int u = 0; u < 4; ++u) {

        xNode.m_axLeafData[u].m_uNumberOfLeaves = 0;
        xNode.m_axLeafData[u].m_uStartLeafIndex = 0;
        xNode.m_auVisStamps[u] = 0;
    }

    if (xLeftNode.IsLeaf()) {



        ASURA_ASSERT(xRightNode.IsLeaf(), "Code bug: expect this to be a leaf");

        xNode.m_axLeafData[0].m_uStartLeafIndex = xLeftNode.m_uLeafIndex;
        xNode.m_axLeafData[0].m_uNumberOfLeaves = 1;
        xNode.m_axLeafData[1].m_uStartLeafIndex = xRightNode.m_uLeafIndex;
        xNode.m_axLeafData[1].m_uNumberOfLeaves = 1;

        Asura_Bounding_Box xUnusedAABB;
        xUnusedAABB.Reset();

        xNode.m_xQuadAABB.Set(xLeftNode.m_xAABB, xRightNode.m_xAABB, xUnusedAABB, xUnusedAABB);

    } else if (xRightNode.IsLeaf()) {



        const unsigned int uLeftLeft = uLeft * 2 + 1;
        const Asura_StaticBVH_ConstructionNode &xLeftLeftNode = m_pxConstructionNode[uLeftLeft];
        const Asura_StaticBVH_ConstructionNode &xLeftRightNode = m_pxConstructionNode[uLeftLeft + 1];

        ASURA_ASSERT(xLeftLeftNode.IsLeaf(), "Code bug: expect this to be a leaf");
        ASURA_ASSERT(xLeftRightNode.IsLeaf(), "Code bug: expect this to be a leaf");


        xNode.m_axLeafData[0].m_uStartLeafIndex = xLeftLeftNode.m_uLeafIndex;
        xNode.m_axLeafData[0].m_uNumberOfLeaves = 1;
        xNode.m_axLeafData[1].m_uStartLeafIndex = xLeftRightNode.m_uLeafIndex;
        xNode.m_axLeafData[1].m_uNumberOfLeaves = 1;
        xNode.m_axLeafData[2].m_uStartLeafIndex = xRightNode.m_uLeafIndex;
        xNode.m_axLeafData[2].m_uNumberOfLeaves = 1;

        Asura_Bounding_Box xUnusedAABB;
        xUnusedAABB.Reset();

        xNode.m_xQuadAABB.Set(xLeftLeftNode.m_xAABB, xLeftRightNode.m_xAABB,
                             xRightNode.m_xAABB, xUnusedAABB);

    } else {











        unsigned int uGrandchildNode = uConstructionNode * 4 + 3;

        xNode.m_xQuadAABB.Set(m_pxConstructionNode[uGrandchildNode].m_xAABB,
                             m_pxConstructionNode[uGrandchildNode + 1].m_xAABB,
                             m_pxConstructionNode[uGrandchildNode + 2].m_xAABB,
                             m_pxConstructionNode[uGrandchildNode + 3].m_xAABB);


        for (unsigned int u = 0; u < 4; ++u) {

            unsigned int uLeafIndex = m_pxConstructionNode[uGrandchildNode + u].m_uLeafIndex;

            if (uLeafIndex != 0xFFFFFFFF) {

                xNode.m_axLeafData[u].m_uStartLeafIndex = uLeafIndex;
                xNode.m_axLeafData[u].m_uNumberOfLeaves = 1;

            } else {
                CollapseTree(uGrandchildNode + u, uNewNode * 4 + 1 + u);
            }
        }
    }
}
// match: 0x00CDDC90
// stop: REFERENT both CRCs exact, 12 assertion statics but only 11 ucIgnore records in PDB (missing 0x01B7BF2A at line 548)
void Asura_StaticBVH_Creator::CollapseTree_BottomUp()
{

































    unsigned int uNumberOfQuadNodes = 0;

    for (unsigned int u = m_uNumberOfConstructionNodes; u > 0; ) {

        Asura_StaticBVH_ConstructionNode &xNode = m_pxConstructionNode[--u];

        unsigned int uLeaves = xNode.m_uNumberOfLeavesToLeft + xNode.m_uNumberOfLeavesToRight;


        if (uLeaves < 3) continue; // RULE-EXCEPTION: R35, braces on the four continue guards change the assertion scopes and relocation CRC.




        const unsigned int uLeft = u * 2 + 1;
        const unsigned int uRight = u * 2 + 2;

        ASURA_ASSERT(uLeft<m_uNumberOfConstructionNodes && uRight<=m_uNumberOfConstructionNodes, "Code bug: node out of range");

        const Asura_StaticBVH_ConstructionNode &xLeftNode = m_pxConstructionNode[uLeft];
        const Asura_StaticBVH_ConstructionNode &xRightNode = m_pxConstructionNode[uRight];

        if (u && xLeftNode.IsQuadNode() && xRightNode.IsQuadNode()) continue;


        xNode.m_uQuadNode = uNumberOfQuadNodes++;

        ASURA_ASSERT(m_uEstimatedNumberOfNodes >= uNumberOfQuadNodes, "Code bug");
    }


    for (unsigned int u = 0; u < m_uNumberOfConstructionNodes; ++u) {

        Asura_StaticBVH_ConstructionNode &xNode = m_pxConstructionNode[u];

        if (!xNode.IsQuadNode()) continue;

        xNode.m_uQuadNode = uNumberOfQuadNodes - xNode.m_uQuadNode - 1;
    }

    m_uNumberOfNodes = 0;

    for (unsigned int u = 0; u < m_uNumberOfConstructionNodes; ++u) {

        Asura_StaticBVH_ConstructionNode &xNode = m_pxConstructionNode[u];

        if (!xNode.IsQuadNode()) continue;

        Asura_StaticBVH_Node &xQuadNode = m_pxFinalNodes[m_uNumberOfNodes++];


        for (unsigned int v = 0; v < 4; ++v) {

            xQuadNode.m_axLeafData[v].m_uNumberOfLeaves = 0;
            xQuadNode.m_axLeafData[v].m_uStartLeafIndex = 0;
            xQuadNode.m_auVisStamps[v] = 0;
        }

        const unsigned int uLeft = u * 2 + 1;
        const unsigned int uRight = u * 2 + 2;

        ASURA_ASSERT(uLeft<m_uNumberOfConstructionNodes && uRight<=m_uNumberOfConstructionNodes, "Code bug: node out of range");

        const Asura_StaticBVH_ConstructionNode &xLeftNode = m_pxConstructionNode[uLeft];
        const Asura_StaticBVH_ConstructionNode &xRightNode = m_pxConstructionNode[uRight];

        Asura_Bounding_Box axAABB[4];











        if (xLeftNode.IsQuadNode()) {


            axAABB[0] = xLeftNode.m_xAABB;
            axAABB[1].Reset();

            xQuadNode.m_axLeafData[0].m_uStartLeafIndex = xLeftNode.m_uQuadNode;

        } else if (xLeftNode.IsLeaf()) {


            axAABB[0] = xLeftNode.m_xAABB;
            axAABB[1].Reset();

            xQuadNode.m_axLeafData[0].m_uNumberOfLeaves = 1;
            xQuadNode.m_axLeafData[0].m_uStartLeafIndex = xLeftNode.m_uLeafIndex;

        } else {

            const unsigned int uLeftLeft = uLeft * 2 + 1;
            const Asura_StaticBVH_ConstructionNode &xLeftLeftNode = m_pxConstructionNode[uLeftLeft];
            const Asura_StaticBVH_ConstructionNode &xLeftRightNode = m_pxConstructionNode[uLeftLeft + 1];

            axAABB[0] = xLeftLeftNode.m_xAABB;
            axAABB[1] = xLeftRightNode.m_xAABB;


            if (xLeftLeftNode.IsLeaf()) {

                ASURA_ASSERT(xLeftRightNode.IsLeaf(), "Code bug: expect this to be a leaf");

                xQuadNode.m_axLeafData[0].m_uStartLeafIndex = xLeftLeftNode.m_uLeafIndex;
                xQuadNode.m_axLeafData[0].m_uNumberOfLeaves = 1;
                xQuadNode.m_axLeafData[1].m_uStartLeafIndex = xLeftRightNode.m_uLeafIndex;
                xQuadNode.m_axLeafData[1].m_uNumberOfLeaves = 1;

            } else {

                ASURA_ASSERT(xLeftLeftNode.m_uQuadNode, "Code bug: expect quad node");
                ASURA_ASSERT(xLeftRightNode.m_uQuadNode, "Code bug: expect quad node");

                xQuadNode.m_axLeafData[0].m_uStartLeafIndex = xLeftLeftNode.m_uQuadNode;
                xQuadNode.m_axLeafData[0].m_uNumberOfLeaves = 0;
                xQuadNode.m_axLeafData[1].m_uStartLeafIndex = xLeftRightNode.m_uQuadNode;
                xQuadNode.m_axLeafData[1].m_uNumberOfLeaves = 0;
            }
        }

        if (xRightNode.IsQuadNode()) {


            axAABB[2] = xRightNode.m_xAABB;
            axAABB[3].Reset();

            xQuadNode.m_axLeafData[2].m_uStartLeafIndex = xRightNode.m_uQuadNode;

        } else if (xRightNode.IsLeaf()) {


            axAABB[2] = xRightNode.m_xAABB;
            axAABB[3].Reset();

            xQuadNode.m_axLeafData[2].m_uNumberOfLeaves = 1;
            xQuadNode.m_axLeafData[2].m_uStartLeafIndex = xRightNode.m_uLeafIndex;

        } else {

            const unsigned int uRightLeft = uRight * 2 + 1;
            const Asura_StaticBVH_ConstructionNode &xRightLeftNode = m_pxConstructionNode[uRightLeft];
            const Asura_StaticBVH_ConstructionNode &xRightRightNode = m_pxConstructionNode[uRightLeft + 1];

            axAABB[2] = xRightLeftNode.m_xAABB;
            axAABB[3] = xRightRightNode.m_xAABB;


            if (xRightLeftNode.IsLeaf()) {

                ASURA_ASSERT(xRightRightNode.IsLeaf(), "Code bug: expect this to be a leaf");

                xQuadNode.m_axLeafData[2].m_uStartLeafIndex = xRightLeftNode.m_uLeafIndex;
                xQuadNode.m_axLeafData[2].m_uNumberOfLeaves = 1;
                xQuadNode.m_axLeafData[3].m_uStartLeafIndex = xRightRightNode.m_uLeafIndex;
                xQuadNode.m_axLeafData[3].m_uNumberOfLeaves = 1;

            } else {

                ASURA_ASSERT(xRightLeftNode.m_uQuadNode, "Code bug: expect quad node");
                ASURA_ASSERT(xRightRightNode.m_uQuadNode, "Code bug: expect quad node");

                xQuadNode.m_axLeafData[2].m_uStartLeafIndex = xRightLeftNode.m_uQuadNode;
                xQuadNode.m_axLeafData[2].m_uNumberOfLeaves = 0;
                xQuadNode.m_axLeafData[3].m_uStartLeafIndex = xRightRightNode.m_uQuadNode;
                xQuadNode.m_axLeafData[3].m_uNumberOfLeaves = 0;
            }
        }

        xQuadNode.m_xQuadAABB.Set(axAABB[0], axAABB[1], axAABB[2], axAABB[3]);


        for (unsigned int v = 0; v < 4; ++v) {

            unsigned int uChild = xQuadNode.m_axLeafData[v].m_uStartLeafIndex;

            if (xQuadNode.m_axLeafData[v].m_uNumberOfLeaves) {

                ASURA_ASSERT(uChild < m_uNumberOfLeaves, "Code bug");

            } else {

                ASURA_ASSERT(uChild < uNumberOfQuadNodes, "Code bug");
            }
        }


    }

    ASURA_ASSERT(m_uNumberOfNodes == uNumberOfQuadNodes, "Code bug");




}

// match: 0x00CDEDB0
void Asura_StaticBVH_Creator::CollapseTreeWithThreshold(const unsigned int uConstructionNode, const unsigned int uNewNode)
{
















    // BUG: the original assert compares the estimate to itself.
    m_uNumberOfNodes = Asura_Maths::Max(uNewNode + 1, m_uNumberOfNodes);
    ASURA_ASSERT(m_uEstimatedNumberOfNodes >= m_uEstimatedNumberOfNodes, "Code bug: node estimate wrong");

    Asura_StaticBVH_Node &xNode = m_pxFinalNodes[uNewNode];


    for (unsigned int u = 0; u < 4; ++u) {

        xNode.m_axLeafData[u].m_uNumberOfLeaves = 0;
        xNode.m_axLeafData[u].m_uStartLeafIndex = 0;
        xNode.m_auVisStamps[u] = 0;
    }









    unsigned int uGrandchildNode = uConstructionNode * 4 + 3;

    xNode.m_xQuadAABB.Set(m_pxConstructionNode[uGrandchildNode].m_xAABB,
                         m_pxConstructionNode[uGrandchildNode + 1].m_xAABB,
                         m_pxConstructionNode[uGrandchildNode + 2].m_xAABB,
                         m_pxConstructionNode[uGrandchildNode + 3].m_xAABB);



    for (unsigned int u = 0; u < 4; ++u) {

        const Asura_StaticBVH_ConstructionNode &xGCNode = m_pxConstructionNode[uGrandchildNode + u];

        unsigned int uNumberOfLeaves = xGCNode.m_uNumberOfLeavesToLeft + xGCNode.m_uNumberOfLeavesToRight;

        if (uNumberOfLeaves <= m_uLeafThreshold) {

            xNode.m_axLeafData[u].m_uStartLeafIndex = m_uNewOrderIndex;
            xNode.m_axLeafData[u].m_uNumberOfLeaves = uNumberOfLeaves;

            GetLeavesForNewOrder(uGrandchildNode + u);

        } else {

            CollapseTreeWithThreshold(uGrandchildNode + u, uNewNode * 4 + 1 + u);
        }
    }
}
// match: 0x00CDF080
void Asura_StaticBVH_Creator::GetLeavesForNewOrder(unsigned int uConstructionNode)
{
    unsigned int uLeafIndex = m_pxConstructionNode[uConstructionNode].m_uLeafIndex;

    if (uLeafIndex != 0xFFFFFFFF) {

        ASURA_ASSERT(m_uNewOrderIndex < m_uNumberOfLeaves, "Code bug: leaf reordering error");
        m_puNewLeafOrder[m_uNewOrderIndex++] = uLeafIndex;

    } else {

        GetLeavesForNewOrder(uConstructionNode * 2 + 1);
        GetLeavesForNewOrder(uConstructionNode * 2 + 2);
    }
}






// match: 0x00CDF1A0
void Asura_StaticBVH_Creator::SplitNode(const unsigned int uNode, const unsigned int uStartLeaf, const unsigned int uEndLeaf)
{
    Asura_StaticBVH_ConstructionNode &xNode = m_pxConstructionNode[uNode];

    const unsigned int uRequiredLeavesToLeft = xNode.m_uNumberOfLeavesToLeft;
    const unsigned int uNumberOfLeaves = uEndLeaf - uStartLeaf + 1;

    ASURA_ASSERT(uRequiredLeavesToLeft + xNode.m_uNumberOfLeavesToRight == uNumberOfLeaves, "Code bug: Leaves mismatch");

    if (uNumberOfLeaves == 1) {


        xNode.m_uLeafIndex = m_pxConstructionLeaf[uStartLeaf].m_uIndex;
        xNode.m_xAABB = m_pxConstructionLeaf[uStartLeaf].m_xAABB;
        return;
    }















    unsigned int uBestAxis = 0;
    float fBestScore = LargeFloat;

    for (unsigned int uAxis = 0; uAxis < 3; ++uAxis) {

        Asura_Bounding_Box xLeftAABB;
        Asura_Bounding_Box xRightAABB;

        xLeftAABB.Reset();
        xRightAABB.Reset();


        SortLeavesOnAxis(uAxis, uStartLeaf, uNumberOfLeaves);

        for (unsigned int u = uStartLeaf; u < uStartLeaf + uRequiredLeavesToLeft; ++u) {

            xLeftAABB.Set(m_pxConstructionLeaf[u].m_xAABB);
        }

        for (unsigned int u = uStartLeaf + uRequiredLeavesToLeft; u <= uEndLeaf; ++u) {

            xRightAABB.Set(m_pxConstructionLeaf[u].m_xAABB);
        }

        float fLeftSA = xLeftAABB.GetSurfaceArea();
        float fRightSA = xRightAABB.GetSurfaceArea();
        float fScore = fLeftSA * fLeftSA + fRightSA * fRightSA;

        if (fScore < fBestScore) {

            uBestAxis = uAxis;
            fBestScore = fScore;
        }
    }





    if (uBestAxis != 2) {

        SortLeavesOnAxis(uBestAxis, uStartLeaf, uNumberOfLeaves);
    }

    unsigned int uLeftNode = uNode * 2 + 1;
    unsigned int uRightNode = uNode * 2 + 2;

    if (uLeftNode >= m_uNumberOfConstructionNodes || uRightNode >= m_uNumberOfConstructionNodes) {

        ASURA_ASSERT(false, "Code bug: failed to detect leaf node");
        return;
    }

    SplitNode(uLeftNode, uStartLeaf, uStartLeaf + uRequiredLeavesToLeft - 1);
    SplitNode(uRightNode, uStartLeaf + uRequiredLeavesToLeft, uEndLeaf);


}

// match: 0x00CDF710
static int SortLeavesInX(const void *pC1, const void *pC2)
{
    const Asura_StaticBVH_ConstructionLeaf *pxLeaf1 = static_cast<const Asura_StaticBVH_ConstructionLeaf *>(pC1);
    const Asura_StaticBVH_ConstructionLeaf *pxLeaf2 = static_cast<const Asura_StaticBVH_ConstructionLeaf *>(pC2);

    const Asura_Vector_3 &xV1 = pxLeaf1->m_xCentre;
    const Asura_Vector_3 &xV2 = pxLeaf2->m_xCentre;

    if (xV1.x > xV2.x) {
        return 1;
    }
    if (xV1.x < xV2.x) {
        return -1;
    }
    return 0;
}
// match: 0x00CDF7A0
static int SortLeavesInY(const void *pC1, const void *pC2)
{
    const Asura_StaticBVH_ConstructionLeaf *pxLeaf1 = static_cast<const Asura_StaticBVH_ConstructionLeaf *>(pC1);
    const Asura_StaticBVH_ConstructionLeaf *pxLeaf2 = static_cast<const Asura_StaticBVH_ConstructionLeaf *>(pC2);
    const Asura_Vector_3 &xV1 = pxLeaf1->m_xCentre;
    const Asura_Vector_3 &xV2 = pxLeaf2->m_xCentre;

    if (xV1.y > xV2.y) {
        return 1;
    }
    if (xV1.y < xV2.y) {
        return -1;
    }
    return 0;
}
// match: 0x00CDF830
static int SortLeavesInZ(const void *pC1, const void *pC2)
{
    const Asura_StaticBVH_ConstructionLeaf *pxLeaf1 = static_cast<const Asura_StaticBVH_ConstructionLeaf *>(pC1);
    const Asura_StaticBVH_ConstructionLeaf *pxLeaf2 = static_cast<const Asura_StaticBVH_ConstructionLeaf *>(pC2);
    const Asura_Vector_3 &xV1 = pxLeaf1->m_xCentre;
    const Asura_Vector_3 &xV2 = pxLeaf2->m_xCentre;

    if (xV1.z > xV2.z) {
        return 1;
    }
    if (xV1.z < xV2.z) {
        return -1;
    }
    return 0;
}
// match: 0x00CDF600
void Asura_StaticBVH_Creator::SortLeavesOnAxis(const unsigned int uAxis, const unsigned int uStartLeaf, const unsigned int uNumberOfLeaves)
{
    switch (uAxis) {
    default:
    case 0:

        qsort(&m_pxConstructionLeaf[uStartLeaf], uNumberOfLeaves, sizeof(Asura_StaticBVH_ConstructionLeaf), SortLeavesInX);
        break;

    case 1:

        qsort(&m_pxConstructionLeaf[uStartLeaf], uNumberOfLeaves, sizeof(Asura_StaticBVH_ConstructionLeaf), SortLeavesInY);
        break;

    case 2:

        qsort(&m_pxConstructionLeaf[uStartLeaf], uNumberOfLeaves, sizeof(Asura_StaticBVH_ConstructionLeaf), SortLeavesInZ);
        break;
    }

}
