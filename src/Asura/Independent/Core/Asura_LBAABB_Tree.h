#pragma once

class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_Vector_3;

// pdbx: 0xF7E4, 12 bytes
class Asura_LBAABB_Tree_Double_Node {
public:
    union {
        struct {
            /* 0x0000 */ char m_cNode1LeftOffsetX;
            /* 0x0001 */ char m_cNode1LeftOffsetY;
            /* 0x0002 */ char m_cNode1LeftOffsetZ;
            /* 0x0003 */ char m_cNode1RightOffsetX;
            /* 0x0004 */ char m_cNode1RightOffsetY;
            /* 0x0005 */ char m_cNode1RightOffsetZ;
            /* 0x0006 */ char m_cNode2LeftOffsetX;
            /* 0x0007 */ char m_cNode2LeftOffsetY;
            /* 0x0008 */ char m_cNode2LeftOffsetZ;
            /* 0x0009 */ char m_cNode2RightOffsetX;
            /* 0x000A */ char m_cNode2RightOffsetY;
            /* 0x000B */ char m_cNode2RightOffsetZ;
        };
        /* 0x0000 */ char m_acElements[12];
        /* 0x0000 */ char m_aacElements[2][6];
    };
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
};




























// match: 0x00CA7C20
inline Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_LBAABB_Tree_Double_Node &xNode)
{
    xNode.ReadFromChunkStream(xStream);
    return xStream;
}

// match: 0x00CA7D20
inline Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Asura_LBAABB_Tree_Double_Node &xNode)
{
    xNode.WriteToChunkStream(xStream);
    return xStream;
}














// pdbx: 0xF801, 32 bytes
class Asura_LBAABB_Tree {
    friend class Tools_LBAABB_Tree;
public:
    // match: 0x00C42EF0
    Asura_LBAABB_Tree()
    {
        m_uNumberOfNodes = 0u;
        m_xRootBoundingBox.Reset();
        m_pxNodes = NULL;
    }
    typedef void (__cdecl *OutputCallback)(const unsigned int);
    // match: 0x013AFBA0
    void TestTreeWithPoint(const Asura_Vector_3 &xPos, void (__cdecl *pfnOutputCallback)(const unsigned int), const unsigned int uCache) const
    {
        Asura_Bounding_Box xBB;
        xBB.SetToPoint(xPos);
        TestTreeWithBB(xBB, pfnOutputCallback, uCache);
    }
    template <class Functor>
    void TestTreeWithBB(const Asura_Bounding_Box &xTestBB, Functor &xFunctor, const unsigned int uCache) const;
    void TestTreeWithBB(const Asura_Bounding_Box &xTestBB, void (__cdecl *pfnOutputCallback)(const unsigned int), const unsigned int uCache) const;
    void TestTreeWithRay(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, float *pfDistance, void (__cdecl *pfnOutputCallback)(const unsigned int), const unsigned int uCache) const;
    const Asura_Bounding_Box &GetBoundingBox() const;
    unsigned int GetNumberOfNodes() const;
    template <class Functor>
    void TestTreeWithRay(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, float *pfDistance, Functor &xFunctor, const unsigned int uCache) const;















    // match: 0x00CA5490
    unsigned int GetNumberOfDoubleNodes() const
    {
        return (m_uNumberOfNodes + 1) >> 1;
    }

    // match: 0x00C42F60
    void DeleteNodes()
    {
        delete[] m_pxNodes;
        m_pxNodes = NULL;
    }
    void ReadTreeAndNodesFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteTreeAndNodesToChunkStream(Asura_Chunk_Stream &xStream, const Asura_Vector_3 &xDisplacement) const;
    void ReadHeaderFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteHeaderToChunkStream(Asura_Chunk_Stream &xStream, const Asura_Vector_3 &xDisplacement) const;
    void ReadNodesFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteNodesToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    void TestTreeWithRay_VertDown(const Asura_Vector_3 &, float *, void (__cdecl *)(const unsigned int), const unsigned int) const;
    template <class Functor>
    void TestTreeWithRay_VertDown(const Asura_Vector_3 &xRayOrigin, float *pfDistance, Functor &xFunctor, const unsigned int uCache) const;









    // match: 0x00CA7030
    static void AdjustBoundingBoxes(const char *pcArray, Asura_Bounding_Box &xLeftBB, Asura_Bounding_Box &xRightBB)
    {
        const float fXMultiplier = (xLeftBB.MaxX - xLeftBB.MinX) * fDECOMPRESSION_SCALE;
        const float fYMultiplier = (xLeftBB.MaxY - xLeftBB.MinY) * fDECOMPRESSION_SCALE;
        const float fZMultiplier = (xLeftBB.MaxZ - xLeftBB.MinZ) * fDECOMPRESSION_SCALE;
        const float fLeftOffsetX = static_cast<float>(pcArray[ASURA_LBAABB_LEFT_OFFSET_X]) * fXMultiplier;
        const float fLeftOffsetY = static_cast<float>(pcArray[ASURA_LBAABB_LEFT_OFFSET_Y]) * fYMultiplier;
        const float fLeftOffsetZ = static_cast<float>(pcArray[ASURA_LBAABB_LEFT_OFFSET_Z]) * fZMultiplier;
        xLeftBB.m_fElement[static_cast<unsigned char>(pcArray[ASURA_LBAABB_LEFT_OFFSET_X]) >> 7] += fLeftOffsetX;
        xLeftBB.m_fElement[2 + (static_cast<unsigned char>(pcArray[ASURA_LBAABB_LEFT_OFFSET_Y]) >> 7)] += fLeftOffsetY;
        xLeftBB.m_fElement[4 + (static_cast<unsigned char>(pcArray[ASURA_LBAABB_LEFT_OFFSET_Z]) >> 7)] += fLeftOffsetZ;
        const float fRightOffsetX = static_cast<float>(pcArray[ASURA_LBAABB_RIGHT_OFFSET_X]) * fXMultiplier;
        const float fRightOffsetY = static_cast<float>(pcArray[ASURA_LBAABB_RIGHT_OFFSET_Y]) * fYMultiplier;
        const float fRightOffsetZ = static_cast<float>(pcArray[ASURA_LBAABB_RIGHT_OFFSET_Z]) * fZMultiplier;
        xRightBB.m_fElement[static_cast<unsigned char>(pcArray[ASURA_LBAABB_RIGHT_OFFSET_X]) >> 7] += fRightOffsetX;
        xRightBB.m_fElement[2 + (static_cast<unsigned char>(pcArray[ASURA_LBAABB_RIGHT_OFFSET_Y]) >> 7)] += fRightOffsetY;
        xRightBB.m_fElement[4 + (static_cast<unsigned char>(pcArray[ASURA_LBAABB_RIGHT_OFFSET_Z]) >> 7)] += fRightOffsetZ;
    }
    /* 0x0000 */ unsigned int m_uNumberOfNodes;
    /* 0x0004 */ Asura_Bounding_Box m_xRootBoundingBox;
    /* 0x001C */ Asura_LBAABB_Tree_Double_Node *m_pxNodes;
    struct StackElement {
        /* 0x0000 */ unsigned int m_uIndex;
        /* 0x0004 */ Asura_Bounding_Box m_xBB;
    };
    enum {
        ASURA_LBAABB_LEFT_OFFSET_X = 0,
        ASURA_LBAABB_LEFT_OFFSET_Y = 1,
        ASURA_LBAABB_LEFT_OFFSET_Z = 2,
        ASURA_LBAABB_RIGHT_OFFSET_X = 3,
        ASURA_LBAABB_RIGHT_OFFSET_Y = 4,
        ASURA_LBAABB_RIGHT_OFFSET_Z = 5,
    };
    static const unsigned int uNUM_CACHES = 2u;
    static const unsigned int uMAX_STACK_DEPTH = 32u;
    static const unsigned int uMAX_BB_TEST_OUTPUT = 1024u;
    static Asura_LBAABB_Tree::StackElement s_axStack[2][32];
    static unsigned int s_auOutputList[2][1024];
    static const float fCOMPRESSION_SCALE;
    static const float fDECOMPRESSION_SCALE;
};






















// pdbx: 0xF809, 4 bytes
class Asura_LBBAABBTree_TestFunctor {
public:
    // match: 0x013AFD00
    Asura_LBBAABBTree_TestFunctor(void (__cdecl *pfnCallback)(const unsigned int)) : m_pfnCallback(pfnCallback) { }
    // match: 0x013B2770
    void VisitNode(unsigned int uIndex)
    {
        if (m_pfnCallback) {
            m_pfnCallback(uIndex);
        }
    }
private:
    /* 0x0000 */ void (__cdecl *m_pfnCallback)(const unsigned int);
};

// match: 0x013B2320
template <class Functor>
inline void Asura_LBAABB_Tree::TestTreeWithBB(const Asura_Bounding_Box &xTestBB, Functor &xFunctor, const unsigned int uCache) const
{
    if (m_uNumberOfNodes == 0u) {
        if (xTestBB.Intersects(m_xRootBoundingBox)) {
            xFunctor.VisitNode(0u);
        }
        return;
    }
    {
        StackElement *pxStack = s_axStack[uCache];
        pxStack->m_uIndex = 0u;
        pxStack->m_xBB = m_xRootBoundingBox;
        pxStack++;
        unsigned int uNumberOfResults = 0u;
        while (pxStack != s_axStack[uCache]) {
            pxStack--;
            const unsigned int uNodeIndex = pxStack->m_uIndex;
            Asura_Bounding_Box xLeftBB = pxStack->m_xBB;
            const Asura_LBAABB_Tree_Double_Node &xNode = m_pxNodes[uNodeIndex >> 1];
            AdjustBoundingBoxes(xNode.m_aacElements[uNodeIndex & 1], xLeftBB, pxStack->m_xBB);
            const bool bIntersectsLeft = xTestBB.Intersects(xLeftBB);
            const bool bIntersectsRight = xTestBB.Intersects(pxStack->m_xBB);
            if (bIntersectsRight) {
                const unsigned int uRightIndex = (uNodeIndex << 1) + 2u;
                if (uRightIndex >= m_uNumberOfNodes) {
                    if (uNumberOfResults == uMAX_BB_TEST_OUTPUT) {
                        do {
                            xFunctor.VisitNode(s_auOutputList[uCache][--uNumberOfResults]);
                        } while (uNumberOfResults != 0u);
                    }
                    const unsigned int uLeaf = uRightIndex - m_uNumberOfNodes;
                    s_auOutputList[uCache][uNumberOfResults++] = uLeaf;
                } else {
                    pxStack->m_uIndex = uRightIndex;
                    pxStack++;
                    if (bIntersectsLeft) {
                        pxStack->m_uIndex = uRightIndex - 1u;
                        pxStack->m_xBB = xLeftBB;
                        pxStack++;
                    }
                    continue;
                }
            }
            if (bIntersectsLeft) {
                const unsigned int uLeftIndex = (uNodeIndex << 1) + 1u;
                if (uLeftIndex >= m_uNumberOfNodes) {
                    if (uNumberOfResults == uMAX_BB_TEST_OUTPUT) {
                        do {
                            xFunctor.VisitNode(s_auOutputList[uCache][--uNumberOfResults]);
                        } while (uNumberOfResults != 0u);
                    }
                    const unsigned int uLeaf = uLeftIndex - m_uNumberOfNodes;
                    s_auOutputList[uCache][uNumberOfResults++] = uLeaf;
                } else {
                    pxStack->m_uIndex = uLeftIndex;
                    pxStack->m_xBB = xLeftBB;
                    pxStack++;
                }
            }
        }
        while (uNumberOfResults--) {
            xFunctor.VisitNode(s_auOutputList[uCache][uNumberOfResults]);
        }
    }
}










































// match: 0x013AFC50
inline void Asura_LBAABB_Tree::TestTreeWithBB(const Asura_Bounding_Box &xTestBB, void (__cdecl *pfnOutputCallback)(const unsigned int), const unsigned int uCache) const
{
    Asura_LBBAABBTree_TestFunctor xFunctor(pfnOutputCallback);
    TestTreeWithBB<Asura_LBBAABBTree_TestFunctor>(xTestBB, xFunctor, uCache);
}








// match: 0x013B5B70
template <class Functor>
inline void Asura_LBAABB_Tree::TestTreeWithRay(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, float *pfDistance, Functor &xFunctor, const unsigned int uCache) const
{
    Asura_Vector_3 xOneOverBeta;


    for (int i = 0; i < 3; ++i) {

        const float fBETAEPSILON = 1e-6f;


        if (Asura_Maths::Abs(xRayDirection[i]) < fBETAEPSILON) {

            xOneOverBeta[i] = 0.0f;

        } else {

            xOneOverBeta[i] = 1.0f / xRayDirection[i];
        }
    }

    if (m_uNumberOfNodes == 0u) {

        float fDistance = *pfDistance;
        if (m_xRootBoundingBox.DoesRayIntersect_NoDivisions(xRayOrigin, xOneOverBeta, fDistance)) {

            xFunctor.VisitNode(0u);
        }

        return;
    }
    if (xRayDirection.y == 1.0f) {




        TestTreeWithRay_VertDown(xRayOrigin, pfDistance, xFunctor, uCache);
        return;
    }


    StackElement *pxStack = s_axStack[uCache];

    pxStack->m_uIndex = 0u;
    pxStack->m_xBB = m_xRootBoundingBox;
    pxStack++;

    while (pxStack != s_axStack[uCache]) {

        pxStack--;



        Asura_Bounding_Box xRightBB = pxStack->m_xBB;

        const unsigned int uNodeIndex = pxStack->m_uIndex;
        const Asura_LBAABB_Tree_Double_Node &xNode = m_pxNodes[uNodeIndex >> 1];
        AdjustBoundingBoxes(xNode.m_aacElements[uNodeIndex & 1], pxStack->m_xBB, xRightBB);

        float fLeftDistance = *pfDistance;
        bool bLeftHit = pxStack->m_xBB.DoesRayIntersect_NoDivisions(xRayOrigin, xOneOverBeta, fLeftDistance);

        float fRightDistance = *pfDistance;
        bool bRightHit = xRightBB.DoesRayIntersect_NoDivisions(xRayOrigin, xOneOverBeta, fRightDistance);

        const unsigned int uLeftIndex = pxStack->m_uIndex * 2 + 1;
        const unsigned int uRightIndex = uLeftIndex + 1;

        const bool bLeftFirst = bLeftHit && bRightHit && fLeftDistance < fRightDistance;


        if (bLeftFirst && uLeftIndex >= m_uNumberOfNodes) {

            const unsigned int uLeaf = uLeftIndex - m_uNumberOfNodes;
            xFunctor.VisitNode(uLeaf);


            bLeftHit = false;

            bRightHit &= (fRightDistance < *pfDistance);
        }


        if (bRightHit && uRightIndex >= m_uNumberOfNodes) {

            const unsigned int uLeaf = uRightIndex - m_uNumberOfNodes;
            xFunctor.VisitNode(uLeaf);


            bRightHit = false;


            bLeftHit &= (fLeftDistance < *pfDistance);
        }


        if (bLeftHit && !bLeftFirst) {


            if (uLeftIndex >= m_uNumberOfNodes) {

                const unsigned int uLeaf = uLeftIndex - m_uNumberOfNodes;
                xFunctor.VisitNode(uLeaf);

                continue;


            } else {

                pxStack->m_uIndex = uLeftIndex;
                pxStack++;
            }
        }

        if (bRightHit) {



            pxStack->m_uIndex = uRightIndex;
            (pxStack + 1)->m_xBB = pxStack->m_xBB;
            pxStack->m_xBB = xRightBB;
            pxStack++;
        }


        if (bLeftHit && bLeftFirst) {

            pxStack->m_uIndex = uLeftIndex;
            pxStack++;
        }
    }
}
// match: 0x013B48B0
inline void Asura_LBAABB_Tree::TestTreeWithRay(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, float *pfDistance, void (__cdecl *pfnOutputCallback)(const unsigned int), const unsigned int uCache) const
{
    Asura_LBBAABBTree_TestFunctor xFunctor(pfnOutputCallback);

    TestTreeWithRay<Asura_LBBAABBTree_TestFunctor>(xRayOrigin, xRayDirection, pfDistance, xFunctor, uCache);
}

// match: 0x013B6290
template <class Functor>
inline void Asura_LBAABB_Tree::TestTreeWithRay_VertDown(const Asura_Vector_3 &xRayOrigin, float *pfDistance, Functor &xFunctor, const unsigned int uCache) const
{
    StackElement *pxStack = s_axStack[uCache];

    pxStack->m_uIndex = 0u;
    pxStack->m_xBB = m_xRootBoundingBox;
    pxStack++;

    while (pxStack != s_axStack[uCache]) {

        pxStack--;



        Asura_Bounding_Box xRightBB = pxStack->m_xBB;

        const unsigned int uNodeIndex = pxStack->m_uIndex;
        const Asura_LBAABB_Tree_Double_Node &xNode = m_pxNodes[uNodeIndex >> 1];
        AdjustBoundingBoxes(xNode.m_aacElements[uNodeIndex & 1], pxStack->m_xBB, xRightBB);

        float fLeftDistance = *pfDistance;
        bool bLeftHit = pxStack->m_xBB.DoesRayIntersectVertDown(xRayOrigin, fLeftDistance);

        float fRightDistance = *pfDistance;
        bool bRightHit = xRightBB.DoesRayIntersectVertDown(xRayOrigin, fRightDistance);

        const unsigned int uLeftIndex = pxStack->m_uIndex * 2 + 1;
        const unsigned int uRightIndex = uLeftIndex + 1;

        const bool bLeftFirst = bLeftHit && bRightHit && fLeftDistance < fRightDistance;


        if (bLeftFirst && uLeftIndex >= m_uNumberOfNodes) {

            const unsigned int uLeaf = uLeftIndex - m_uNumberOfNodes;
            xFunctor.VisitNode(uLeaf);


            bLeftHit = false;

            bRightHit &= (fRightDistance < *pfDistance);
        }



        if (bRightHit && uRightIndex >= m_uNumberOfNodes) {

            const unsigned int uLeaf = uRightIndex - m_uNumberOfNodes;
            xFunctor.VisitNode(uLeaf);


            bRightHit = false;


            bLeftHit &= (fLeftDistance < *pfDistance);
        }


        if (bLeftHit && !bLeftFirst) {


            if (uLeftIndex >= m_uNumberOfNodes) {

                const unsigned int uLeaf = uLeftIndex - m_uNumberOfNodes;
                xFunctor.VisitNode(uLeaf);

                continue;


            } else {

                pxStack->m_uIndex = uLeftIndex;
                pxStack++;
            }
        }

        if (bRightHit) {



            pxStack->m_uIndex = uRightIndex;
            (pxStack + 1)->m_xBB = pxStack->m_xBB;
            pxStack->m_xBB = xRightBB;
            pxStack++;
        }


        if (bLeftHit && bLeftFirst) {

            pxStack->m_uIndex = uLeftIndex;
            pxStack++;
        }
    }
}


































// pdbx: 0xF81B, 40 bytes
class Tools_LBAABB_Tree {
public:
    struct TreeNode {
        /* 0x0000 */ unsigned int m_uLeftIndex;
        /* 0x0004 */ unsigned int m_uRightIndex;
        /* 0x0008 */ unsigned int m_uNumberOfLeavesToLeft;
        /* 0x000C */ unsigned int m_uNumberOfLeavesToRight;
        /* 0x0010 */ bool m_bLeftIsLeaf;
        /* 0x0011 */ bool m_bRightIsLeaf;
    };
    static unsigned int *CreateRunTimeTree(Asura_LBAABB_Tree &, const unsigned int, const Asura_Bounding_Box *, const Asura_Vector_3 *);
private:
    Tools_LBAABB_Tree(const unsigned int uNumberOfLeaves, const Asura_Bounding_Box *pxLeafBBs, const Asura_Vector_3 *pxLeafCentres);
    ~Tools_LBAABB_Tree();
    void SortNodes(const unsigned int uCurrentNode, const unsigned int uStartLeaf, const unsigned int uEndLeaf, const Asura_Bounding_Box &xParentBB);
    // match: 0x00CA72B0
    static void FillRuntimeNode(const Asura_Bounding_Box &xParentBB, const Asura_Bounding_Box &xLeftBB, const Asura_Bounding_Box &xRightBB, char *pcArray)
    {
        int iLeftValues[3];
        int iRightValues[3];
        for (int i = 0; i < 3; ++i) {
            int iMinElement = i << 1;
            int iMaxElement = iMinElement + 1;
            float fParentDiff = xParentBB.m_fElement[iMaxElement] - xParentBB.m_fElement[iMinElement];
            if (fParentDiff < 0.001f) {
                fParentDiff = LargeFloat;
            }
            {
                float fLeftNeg = (xParentBB.m_fElement[iMaxElement] - xLeftBB.m_fElement[iMaxElement]) / fParentDiff;
                float fLeftPos = (xLeftBB.m_fElement[iMinElement] - xParentBB.m_fElement[iMinElement]) / fParentDiff;
                float fValue = (fLeftNeg > fLeftPos) ? -fLeftNeg : fLeftPos;
                iLeftValues[i] = Asura_Maths::FloatToInt_Chop(fValue * Asura_LBAABB_Tree::fCOMPRESSION_SCALE);
            }
            {
                float fRightNeg = (xParentBB.m_fElement[iMaxElement] - xRightBB.m_fElement[iMaxElement]) / fParentDiff;
                float fRightPos = (xRightBB.m_fElement[iMinElement] - xParentBB.m_fElement[iMinElement]) / fParentDiff;
                float fValue = (fRightNeg > fRightPos) ? -fRightNeg : fRightPos;
                iRightValues[i] = Asura_Maths::FloatToInt_Chop(fValue * Asura_LBAABB_Tree::fCOMPRESSION_SCALE);
            }
        }
        const int iTempMin = iMIN_VALUE + 2;
        const int iTempMax = iMAX_VALUE - 1;
        pcArray[0] = static_cast<char>(Asura_Maths::ClampToRange<int>(iLeftValues[0], iTempMin, iTempMax));
        pcArray[1] = static_cast<char>(Asura_Maths::ClampToRange<int>(iLeftValues[1], iTempMin, iTempMax));
        pcArray[2] = static_cast<char>(Asura_Maths::ClampToRange<int>(iLeftValues[2], iTempMin, iTempMax));
        pcArray[3] = static_cast<char>(Asura_Maths::ClampToRange<int>(iRightValues[0], iTempMin, iTempMax));
        pcArray[4] = static_cast<char>(Asura_Maths::ClampToRange<int>(iRightValues[1], iTempMin, iTempMax));
        pcArray[5] = static_cast<char>(Asura_Maths::ClampToRange<int>(iRightValues[2], iTempMin, iTempMax));
    }
    /* 0x0000 */ Tools_LBAABB_Tree::TreeNode *m_pxNodes;
    /* 0x0004 */ unsigned int m_uNumberOfNodes;
    /* 0x0008 */ Asura_Bounding_Box m_xRootBoundingBox;
    /* 0x0020 */ Asura_LBAABB_Tree *m_pxRunTimeTree;
    /* 0x0024 */ unsigned int *m_puLeafTranslationArray;
    static int CompareForLeavesInX(const void *pC1, const void *pC2);
    static int CompareForLeavesInY(const void *pC1, const void *pC2);
    static int CompareForLeavesInZ(const void *pC1, const void *pC2);
    static unsigned int *s_puLeafArray;
    static unsigned int *s_puLeafArraySortedInX;
    static unsigned int *s_puLeafArraySortedInY;
    static unsigned int *s_puLeafArraySortedInZ;
    static const Asura_Bounding_Box *s_pxLeafBBs;
    static const Asura_Vector_3 *s_pxLeafCentres;
    static const int iMAX_VALUE;
    static const int iMIN_VALUE;
};
