#include "Core/Asura_LBAABB_Tree.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "ChunkSystem/Asura_Chunk_Loaders.h"

// data: 0x01A474B8
Asura_LBAABB_Tree::StackElement Asura_LBAABB_Tree::s_axStack[2][32];
// data: 0x01A454B8
unsigned int Asura_LBAABB_Tree::s_auOutputList[2][1024];
// data: 0x019334C4
const float Asura_LBAABB_Tree::fCOMPRESSION_SCALE = 127.0f;
// data: 0x01A454B4
unsigned int *Tools_LBAABB_Tree::s_puLeafArray = NULL;
// data: 0x01A454B0
unsigned int *Tools_LBAABB_Tree::s_puLeafArraySortedInX = NULL;
// data: 0x01A454AC
unsigned int *Tools_LBAABB_Tree::s_puLeafArraySortedInY = NULL;
// data: 0x01A454A8
unsigned int *Tools_LBAABB_Tree::s_puLeafArraySortedInZ = NULL;
// data: 0x01A47BC4
const float Asura_LBAABB_Tree::fDECOMPRESSION_SCALE = 1.0f / Asura_LBAABB_Tree::fCOMPRESSION_SCALE;
// data: 0x01A454A4
const Asura_Bounding_Box *Tools_LBAABB_Tree::s_pxLeafBBs = NULL;
// data: 0x01A454A0
const Asura_Vector_3 *Tools_LBAABB_Tree::s_pxLeafCentres = NULL;
// data: 0x019334C8
const int Tools_LBAABB_Tree::iMAX_VALUE = 127;
// data: 0x019334CC
const int Tools_LBAABB_Tree::iMIN_VALUE = -128;











// match: 0x00CA4B00
Tools_LBAABB_Tree::Tools_LBAABB_Tree(const unsigned int uNumberOfLeaves, const Asura_Bounding_Box *pxLeafBBs, const Asura_Vector_3 *pxLeafCentres)
    : m_pxNodes(NULL)
    , m_uNumberOfNodes(uNumberOfLeaves - 1)
    , m_pxRunTimeTree(NULL)
    , m_puLeafTranslationArray(NULL)
{

    m_xRootBoundingBox.Reset();

    if (uNumberOfLeaves == 0u)
    {
        ASURA_ASSERT(false, "Trying to make a tree with zero leaves");
    }

    else if (m_uNumberOfNodes == 0u)
    {
        m_xRootBoundingBox = pxLeafBBs[0];


        m_pxRunTimeTree = new Asura_LBAABB_Tree;

        m_pxRunTimeTree->m_uNumberOfNodes = m_uNumberOfNodes;
        m_pxRunTimeTree->m_xRootBoundingBox = m_xRootBoundingBox;
        m_pxRunTimeTree->m_pxNodes = NULL;
        m_puLeafTranslationArray = new unsigned int[1];
        m_puLeafTranslationArray[0] = 0u;
    }
    else
    {
        m_pxNodes = new TreeNode[m_uNumberOfNodes];

        for (unsigned int u = 0u; u < m_uNumberOfNodes; ++u)
        {
            TreeNode &xNode = m_pxNodes[u];

            const unsigned int uLeft = (u << 1) + 1u;

            if (uLeft >= m_uNumberOfNodes)
            {
                xNode.m_uLeftIndex = 0xFFFFFFFFu;
                xNode.m_bLeftIsLeaf = true;
            }
            else
            {
                xNode.m_uLeftIndex = uLeft;
                xNode.m_bLeftIsLeaf = false;
            }

            const unsigned int uRight = (u << 1) + 2u;

            if (uRight >= m_uNumberOfNodes)
            {
                xNode.m_uRightIndex = 0xFFFFFFFFu;
                xNode.m_bRightIsLeaf = true;
            }
            else
            {
                xNode.m_uRightIndex = uRight;
                xNode.m_bRightIsLeaf = false;
            }
        }

        for (unsigned int u = m_uNumberOfNodes; u > 0u; --u)
        {
            TreeNode &xNode = m_pxNodes[u - 1u];

            if (xNode.m_bLeftIsLeaf)
            {
                xNode.m_uNumberOfLeavesToLeft = 1u;
            }
            else
            {
                unsigned int uLeftNode = xNode.m_uLeftIndex;
                xNode.m_uNumberOfLeavesToLeft = m_pxNodes[uLeftNode].m_uNumberOfLeavesToLeft + m_pxNodes[uLeftNode].m_uNumberOfLeavesToRight;
            }


            if (xNode.m_bRightIsLeaf)
            {
                xNode.m_uNumberOfLeavesToRight = 1u;
            }
            else
            {
                unsigned int uRightNode = xNode.m_uRightIndex;
                xNode.m_uNumberOfLeavesToRight = m_pxNodes[uRightNode].m_uNumberOfLeavesToLeft + m_pxNodes[uRightNode].m_uNumberOfLeavesToRight;
            }
        }

        s_pxLeafBBs = pxLeafBBs;
        s_pxLeafCentres = pxLeafCentres;

        s_puLeafArraySortedInX = new unsigned int[uNumberOfLeaves];
        s_puLeafArraySortedInY = new unsigned int[uNumberOfLeaves];
        s_puLeafArraySortedInZ = new unsigned int[uNumberOfLeaves];

        s_puLeafArray = new unsigned int[uNumberOfLeaves];

        for (unsigned int u = 0u; u < uNumberOfLeaves; ++u)
        {
            s_puLeafArray[u] = u;

            m_xRootBoundingBox.Set(s_pxLeafBBs[u]);
        }



        m_pxRunTimeTree = new Asura_LBAABB_Tree;

        m_pxRunTimeTree->m_uNumberOfNodes = m_uNumberOfNodes;
        m_pxRunTimeTree->m_xRootBoundingBox = m_xRootBoundingBox;
        ASURA_ASSERT(m_pxRunTimeTree->GetNumberOfDoubleNodes() != 0, "Should have already exitted this function");
        m_pxRunTimeTree->m_pxNodes = (m_pxRunTimeTree->GetNumberOfDoubleNodes() > 0u) ? new Asura_LBAABB_Tree_Double_Node[m_pxRunTimeTree->GetNumberOfDoubleNodes()] : NULL;


        SortNodes(0u, 0u, m_uNumberOfNodes, m_xRootBoundingBox);

        delete[] s_puLeafArraySortedInX;
        delete[] s_puLeafArraySortedInY;
        delete[] s_puLeafArraySortedInZ;
        delete[] s_puLeafArray;

        m_puLeafTranslationArray = new unsigned int[uNumberOfLeaves];

        for (unsigned int u = 0u; u < m_uNumberOfNodes; ++u)
        {
            TreeNode &xNode = m_pxNodes[u];

            if (xNode.m_bLeftIsLeaf)
            {
                unsigned int uIndex = (u << 1) + 1u - m_uNumberOfNodes;

                m_puLeafTranslationArray[uIndex] = xNode.m_uLeftIndex;
            }
            if (xNode.m_bRightIsLeaf)
            {
                unsigned int uIndex = (u << 1) + 2u - m_uNumberOfNodes;

                m_puLeafTranslationArray[uIndex] = xNode.m_uRightIndex;
            }
        }
        delete[] m_pxNodes;
        m_pxNodes = NULL;
    }
}
// match: 0x00CA54E0
Tools_LBAABB_Tree::~Tools_LBAABB_Tree()
{
    delete m_pxRunTimeTree;
}
// match: 0x00CA5550
void Tools_LBAABB_Tree::SortNodes(const unsigned int uCurrentNode, const unsigned int uStartLeaf, const unsigned int uEndLeaf, const Asura_Bounding_Box &xParentBB)
{
    TreeNode &xNode = m_pxNodes[uCurrentNode];

    const unsigned int uRequiredLeavesToLeft = xNode.m_uNumberOfLeavesToLeft;

    const unsigned int uNumberOfLeaves = uEndLeaf - uStartLeaf + 1u;

    ASURA_ASSERT(uRequiredLeavesToLeft + xNode.m_uNumberOfLeavesToRight == uNumberOfLeaves, "Leaves mismatch");



    Asura_Mem::Copy(&s_puLeafArraySortedInX[uStartLeaf], &s_puLeafArray[uStartLeaf], uNumberOfLeaves * sizeof(unsigned int));
    Asura_Mem::Copy(&s_puLeafArraySortedInY[uStartLeaf], &s_puLeafArray[uStartLeaf], uNumberOfLeaves * sizeof(unsigned int));
    Asura_Mem::Copy(&s_puLeafArraySortedInZ[uStartLeaf], &s_puLeafArray[uStartLeaf], uNumberOfLeaves * sizeof(unsigned int));

    qsort(&s_puLeafArraySortedInX[uStartLeaf], uNumberOfLeaves, sizeof(unsigned int), CompareForLeavesInX);
    qsort(&s_puLeafArraySortedInY[uStartLeaf], uNumberOfLeaves, sizeof(unsigned int), CompareForLeavesInY);
    qsort(&s_puLeafArraySortedInZ[uStartLeaf], uNumberOfLeaves, sizeof(unsigned int), CompareForLeavesInZ);
    Asura_Bounding_Box xLeftBB[3];
    Asura_Bounding_Box xRightBB[3];
    Asura_Bounding_Box xNodeBB;
    xNodeBB.Reset();

    for (unsigned int v = 0u; v < 3u; ++v)
    {
        xLeftBB[v].Reset();
        xRightBB[v].Reset();
    }

    for (unsigned int u = uStartLeaf; u < uStartLeaf + uRequiredLeavesToLeft; ++u)
    {



        xLeftBB[0].Set(s_pxLeafBBs[s_puLeafArraySortedInX[u]]);
        xLeftBB[1].Set(s_pxLeafBBs[s_puLeafArraySortedInY[u]]);
        xLeftBB[2].Set(s_pxLeafBBs[s_puLeafArraySortedInZ[u]]);
    }

    for (unsigned int u = uStartLeaf + uRequiredLeavesToLeft; u <= uEndLeaf; ++u)
    {
        xRightBB[0].Set(s_pxLeafBBs[s_puLeafArraySortedInX[u]]);
        xRightBB[1].Set(s_pxLeafBBs[s_puLeafArraySortedInY[u]]);
        xRightBB[2].Set(s_pxLeafBBs[s_puLeafArraySortedInZ[u]]);
    }

    xNodeBB.Set(xLeftBB[0]);
    xNodeBB.Set(xRightBB[0]);

    float afScore[3];

    for (int i = 0; i < 3; ++i)
    {
        Asura_LBAABB_Tree_Double_Node &xTempNode = m_pxRunTimeTree->m_pxNodes[uCurrentNode >> 1];
        char *pcArrayPointer = xTempNode.m_aacElements[uCurrentNode & 1];
        FillRuntimeNode(xParentBB, xLeftBB[i], xRightBB[i], pcArrayPointer);
        Asura_Bounding_Box xTempEstimatedLeftBB = xParentBB;
        Asura_Bounding_Box xTempEstimatedRightBB = xParentBB;
        Asura_LBAABB_Tree::AdjustBoundingBoxes(pcArrayPointer, xTempEstimatedLeftBB, xTempEstimatedRightBB);
















        afScore[i] = xTempEstimatedLeftBB.GetSurfaceArea() * xTempEstimatedLeftBB.GetSurfaceArea() + xTempEstimatedRightBB.GetSurfaceArea() * xTempEstimatedRightBB.GetSurfaceArea();

    }
    unsigned int uBestAxis = 2u;
    if (afScore[0] < afScore[1])
    {
        if (afScore[0] < afScore[2])
        {
            uBestAxis = 0u;
        }
    }
    else if (afScore[1] < afScore[2])
    {
        uBestAxis = 1u;
    }

    switch (uBestAxis)
    {
    default:

    {
        Asura_Mem::Copy(&s_puLeafArray[uStartLeaf], &s_puLeafArraySortedInX[uStartLeaf], uNumberOfLeaves * sizeof(unsigned int));
        break;
    }
    case 1u:
    {
        Asura_Mem::Copy(&s_puLeafArray[uStartLeaf], &s_puLeafArraySortedInY[uStartLeaf], uNumberOfLeaves * sizeof(unsigned int));
        break;
    }
    case 2u:
    {
        Asura_Mem::Copy(&s_puLeafArray[uStartLeaf], &s_puLeafArraySortedInZ[uStartLeaf], uNumberOfLeaves * sizeof(unsigned int));
        break;
    }
    }

    Asura_LBAABB_Tree_Double_Node &xRTNode = m_pxRunTimeTree->m_pxNodes[uCurrentNode >> 1];


    char *pcArrayPointer = xRTNode.m_aacElements[uCurrentNode & 1];
    FillRuntimeNode(xParentBB, xLeftBB[uBestAxis], xRightBB[uBestAxis], pcArrayPointer);


    Asura_Bounding_Box xRTEstimatedLeftBB = xParentBB;
    Asura_Bounding_Box xRTEstimatedRightBB = xParentBB;
    Asura_LBAABB_Tree::AdjustBoundingBoxes(pcArrayPointer, xRTEstimatedLeftBB, xRTEstimatedRightBB);

    if (!xRTEstimatedLeftBB.Contains(xLeftBB[uBestAxis]) || !xRTEstimatedRightBB.Contains(xRightBB[uBestAxis]))
    {




        if (xRTEstimatedLeftBB.MinX > xLeftBB[uBestAxis].MinX) --pcArrayPointer[0];
        else if (xRTEstimatedLeftBB.MaxX < xLeftBB[uBestAxis].MaxX) ++pcArrayPointer[0];

        if (xRTEstimatedLeftBB.MinY > xLeftBB[uBestAxis].MinY) --pcArrayPointer[1];
        else if (xRTEstimatedLeftBB.MaxY < xLeftBB[uBestAxis].MaxY) ++pcArrayPointer[1];

        if (xRTEstimatedLeftBB.MinZ > xLeftBB[uBestAxis].MinZ) --pcArrayPointer[2];
        else if (xRTEstimatedLeftBB.MaxZ < xLeftBB[uBestAxis].MaxZ) ++pcArrayPointer[2];

        if (xRTEstimatedRightBB.MinX > xRightBB[uBestAxis].MinX) --pcArrayPointer[3];
        else if (xRTEstimatedRightBB.MaxX < xRightBB[uBestAxis].MaxX) ++pcArrayPointer[3];

        if (xRTEstimatedRightBB.MinY > xRightBB[uBestAxis].MinY) --pcArrayPointer[4];
        else if (xRTEstimatedRightBB.MaxY < xRightBB[uBestAxis].MaxY) ++pcArrayPointer[4];

        if (xRTEstimatedRightBB.MinZ > xRightBB[uBestAxis].MinZ) --pcArrayPointer[5];
        else if (xRTEstimatedRightBB.MaxZ < xRightBB[uBestAxis].MaxZ) ++pcArrayPointer[5];


        xRTEstimatedLeftBB = xParentBB;
        xRTEstimatedRightBB = xParentBB;
        Asura_LBAABB_Tree::AdjustBoundingBoxes(pcArrayPointer, xRTEstimatedLeftBB, xRTEstimatedRightBB);


        ASURA_ASSERTF(xRTEstimatedLeftBB.Contains(xLeftBB[uBestAxis]), "Error calculating LBAABB tree.\n (%f %f) (%f %f) (%f %f)\n (%f %f) (%f %f) (%f %f)",
            xRTEstimatedLeftBB.MinX, xRTEstimatedLeftBB.MaxX, xRTEstimatedLeftBB.MinY, xRTEstimatedLeftBB.MaxY, xRTEstimatedLeftBB.MinZ, xRTEstimatedLeftBB.MaxZ,
            xLeftBB[uBestAxis].MinX, xLeftBB[uBestAxis].MaxX, xLeftBB[uBestAxis].MinY, xLeftBB[uBestAxis].MaxY, xLeftBB[uBestAxis].MinZ, xLeftBB[uBestAxis].MaxZ);


        ASURA_ASSERTF(xRTEstimatedRightBB.Contains(xRightBB[uBestAxis]), "Error calculating LBAABB tree.\n (%f %f) (%f %f) (%f %f)\n (%f %f) (%f %f) (%f %f)",
            xRTEstimatedRightBB.MinX, xRTEstimatedRightBB.MaxX, xRTEstimatedRightBB.MinY, xRTEstimatedRightBB.MaxY, xRTEstimatedRightBB.MinZ, xRTEstimatedRightBB.MaxZ,
            xRightBB[uBestAxis].MinX, xRightBB[uBestAxis].MaxX, xRightBB[uBestAxis].MinY, xRightBB[uBestAxis].MaxY, xRightBB[uBestAxis].MinZ, xRightBB[uBestAxis].MaxZ);
    }







    const int iMaxIterations = 16;
    for (int j = 0; j < iMaxIterations; ++j)
    {
        bool bBreak = true;
        for (int i = 0; i < 3; ++i)
        {
            char acTempArray[6];
            for (int k = 0; k < 6; ++k)
            {
                acTempArray[k] = pcArrayPointer[k];
            }
            acTempArray[i] = static_cast<char>(Asura_Maths::ClampToRange<int>(acTempArray[i] + Asura_Maths::Sign(acTempArray[i]), iMIN_VALUE, iMAX_VALUE));
            acTempArray[i + 3] = static_cast<char>(Asura_Maths::ClampToRange<int>(acTempArray[i + 3] + Asura_Maths::Sign(acTempArray[i + 3]), iMIN_VALUE, iMAX_VALUE));

            xRTEstimatedLeftBB = xParentBB;
            xRTEstimatedRightBB = xParentBB;
            Asura_LBAABB_Tree::AdjustBoundingBoxes(acTempArray, xRTEstimatedLeftBB, xRTEstimatedRightBB);

            if (xRTEstimatedLeftBB.Contains(xLeftBB[uBestAxis]))
            {
                if (pcArrayPointer[i] != acTempArray[i])
                {
                    pcArrayPointer[i] = acTempArray[i];
                    bBreak = false;
                }
            }

            if (xRTEstimatedRightBB.Contains(xRightBB[uBestAxis]))
            {
                if (pcArrayPointer[i + 3] != acTempArray[i + 3])
                {
                    pcArrayPointer[i + 3] = acTempArray[i + 3];
                    bBreak = false;
                }
            }
        }
        if (bBreak)
        {
            break;
        }
        else
        {



            ASURA_ASSERT(j < iMaxIterations - 1, "Original estimate far too conservative. May be caused by geometry very far away from the origin.");
        }
    }


    xRTEstimatedLeftBB = xRTEstimatedRightBB = xParentBB;
    Asura_LBAABB_Tree::AdjustBoundingBoxes(pcArrayPointer, xRTEstimatedLeftBB, xRTEstimatedRightBB);

    ASURA_ASSERTF(xRTEstimatedLeftBB.Contains(xLeftBB[uBestAxis]), "Error calculating LBAABB tree.\n (%f %f) (%f %f) (%f %f)\n (%f %f) (%f %f) (%f %f)",
        xRTEstimatedLeftBB.MinX, xRTEstimatedLeftBB.MaxX, xRTEstimatedLeftBB.MinY, xRTEstimatedLeftBB.MaxY, xRTEstimatedLeftBB.MinZ, xRTEstimatedLeftBB.MaxZ,
        xLeftBB[uBestAxis].MinX, xLeftBB[uBestAxis].MaxX, xLeftBB[uBestAxis].MinY, xLeftBB[uBestAxis].MaxY, xLeftBB[uBestAxis].MinZ, xLeftBB[uBestAxis].MaxZ);

    ASURA_ASSERTF(xRTEstimatedRightBB.Contains(xRightBB[uBestAxis]), "Error calculating LBAABB tree.\n (%f %f) (%f %f) (%f %f)\n (%f %f) (%f %f) (%f %f)",
        xRTEstimatedRightBB.MinX, xRTEstimatedRightBB.MaxX, xRTEstimatedRightBB.MinY, xRTEstimatedRightBB.MaxY, xRTEstimatedRightBB.MinZ, xRTEstimatedRightBB.MaxZ,
        xRightBB[uBestAxis].MinX, xRightBB[uBestAxis].MaxX, xRightBB[uBestAxis].MinY, xRightBB[uBestAxis].MaxY, xRightBB[uBestAxis].MinZ, xRightBB[uBestAxis].MaxZ);

    if (!xNode.m_bLeftIsLeaf)
    {
        SortNodes(xNode.m_uLeftIndex, uStartLeaf, uStartLeaf + uRequiredLeavesToLeft - 1u, xRTEstimatedLeftBB);
    }
    else
    {
        ASURA_ASSERT(uRequiredLeavesToLeft == 1, "more than one leaf left");
        xNode.m_uLeftIndex = s_puLeafArray[uStartLeaf];
    }


    if (!xNode.m_bRightIsLeaf)
    {
        SortNodes(xNode.m_uRightIndex, uStartLeaf + uRequiredLeavesToLeft, uEndLeaf, xRTEstimatedRightBB);
    }
    else
    {
        ASURA_ASSERT(uStartLeaf + uRequiredLeavesToLeft == uEndLeaf, "more than one leaf left");
        xNode.m_uRightIndex = s_puLeafArray[uEndLeaf];
    }


}
// match: 0x00CA76C0
int Tools_LBAABB_Tree::CompareForLeavesInX(const void *pC1, const void *pC2)
{
    const unsigned int uIndex1 = *static_cast<const unsigned int *>(pC1);
    const unsigned int uIndex2 = *static_cast<const unsigned int *>(pC2);
    const Asura_Vector_3 &xV1 = s_pxLeafCentres[uIndex1];
    const Asura_Vector_3 &xV2 = s_pxLeafCentres[uIndex2];
    if (xV1.x > xV2.x) {
        return 1;
    }
    if (xV1.x < xV2.x) {
        return -1;
    }
    return 0;
}

// match: 0x00CA7760
int Tools_LBAABB_Tree::CompareForLeavesInY(const void *pC1, const void *pC2)
{
    const unsigned int uIndex1 = *static_cast<const unsigned int *>(pC1);
    const unsigned int uIndex2 = *static_cast<const unsigned int *>(pC2);
    const Asura_Vector_3 &xV1 = s_pxLeafCentres[uIndex1];
    const Asura_Vector_3 &xV2 = s_pxLeafCentres[uIndex2];
    if (xV1.y > xV2.y) {
        return 1;
    }
    if (xV1.y < xV2.y) {
        return -1;
    }
    return 0;
}

// match: 0x00CA7810
int Tools_LBAABB_Tree::CompareForLeavesInZ(const void *pC1, const void *pC2)
{
    const unsigned int uIndex1 = *static_cast<const unsigned int *>(pC1);
    const unsigned int uIndex2 = *static_cast<const unsigned int *>(pC2);
    const Asura_Vector_3 &xV1 = s_pxLeafCentres[uIndex1];
    const Asura_Vector_3 &xV2 = s_pxLeafCentres[uIndex2];
    if (xV1.z > xV2.z) {
        return 1;
    }
    if (xV1.z < xV2.z) {
        return -1;
    }
    return 0;
}

// match: 0x00CA78C0
void Asura_LBAABB_Tree_Double_Node::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_ReadFromStream_Array_Wrapper<char> xArrayWrapper(12u, m_acElements);
    xStream >> xArrayWrapper;
}
// match: 0x00CA7970
void Asura_LBAABB_Tree_Double_Node::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_WriteToStream_Array_Wrapper<char> xArrayWrapper(12u, m_acElements);
    xStream << xArrayWrapper;
}
// match: 0x00CA7A20
void Asura_LBAABB_Tree::ReadHeaderFromChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream >> m_uNumberOfNodes;
    xStream >> m_xRootBoundingBox;
}
// match: 0x00CA7A90
void Asura_LBAABB_Tree::WriteHeaderToChunkStream(Asura_Chunk_Stream &xStream, const Asura_Vector_3 &xDisplacement) const
{
    xStream << m_uNumberOfNodes;

    Asura_Bounding_Box xBB = m_xRootBoundingBox;
    xBB.Displace(xDisplacement);
    xStream << xBB;
}
// match: 0x00CA7B80
void Asura_LBAABB_Tree::ReadNodesFromChunkStream(Asura_Chunk_Stream &xStream)
{
    const unsigned int uNumNodes = GetNumberOfDoubleNodes();

    for (unsigned int n = 0u; n < uNumNodes; ++n)
    {
        xStream >> m_pxNodes[n];
    }
    Asura_ChunkLoading_System::YieldBackgroundProcessing();
}
// match: 0x00CA7C80
void Asura_LBAABB_Tree::WriteNodesToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const unsigned int uNumNodes = GetNumberOfDoubleNodes();

    for (unsigned int n = 0u; n < uNumNodes; ++n)

        xStream << m_pxNodes[n];

}
// match: 0x00CA7D80
void Asura_LBAABB_Tree::ReadTreeAndNodesFromChunkStream(Asura_Chunk_Stream &xStream)
{
    ReadHeaderFromChunkStream(xStream);

    const unsigned int uNumNodes = GetNumberOfDoubleNodes();

    if (uNumNodes > 0u)
    {
        m_pxNodes = new Asura_LBAABB_Tree_Double_Node[uNumNodes];
        ReadNodesFromChunkStream(xStream);
    }
    else
    {
        m_pxNodes = NULL;
    }
}
// match: 0x00CA7E60
void Asura_LBAABB_Tree::WriteTreeAndNodesToChunkStream(Asura_Chunk_Stream &xStream, const Asura_Vector_3 &xDisplacement) const
{
    WriteHeaderToChunkStream(xStream, xDisplacement);
    WriteNodesToChunkStream(xStream);
}
