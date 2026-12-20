#pragma once

class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_LBAABB_Tree_Double_Node;
class Asura_Vector_3;

// pdbx: 0xF801, 32 bytes
class Asura_LBAABB_Tree {
public:
    enum {
        ASURA_LBAABB_LEFT_OFFSET_X = 0,
        ASURA_LBAABB_LEFT_OFFSET_Y = 1,
        ASURA_LBAABB_LEFT_OFFSET_Z = 2,
        ASURA_LBAABB_RIGHT_OFFSET_X = 3,
        ASURA_LBAABB_RIGHT_OFFSET_Y = 4,
        ASURA_LBAABB_RIGHT_OFFSET_Z = 5,
    };
    struct StackElement {
        /* 0x0000 */ unsigned int m_uIndex;
        /* 0x0004 */ Asura_Bounding_Box m_xBB;
    };
    // match: 0x00C42EF0
    Asura_LBAABB_Tree()
    {
        m_uNumberOfNodes = 0;
        m_xRootBoundingBox.Reset();
        m_pxNodes = NULL;
    }
    typedef void (__cdecl *OutputCallback)(const unsigned int);
    void TestTreeWithPoint(const Asura_Vector_3 &xPos, void (__cdecl *pfnOutputCallback)(const unsigned int), const unsigned int uCache) const;
    void TestTreeWithBB(const Asura_Bounding_Box &xTestBB, void (__cdecl *pfnOutputCallback)(const unsigned int), const unsigned int uCache) const;
    void TestTreeWithRay(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, float *pfDistance, void (__cdecl *pfnOutputCallback)(const unsigned int), const unsigned int uCache) const;
    const Asura_Bounding_Box &GetBoundingBox() const;
    unsigned int GetNumberOfNodes() const;
    unsigned int GetNumberOfDoubleNodes() const;
    void DeleteNodes();
    void ReadTreeAndNodesFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteTreeAndNodesToChunkStream(Asura_Chunk_Stream &xStream, const Asura_Vector_3 &xDisplacement) const;
    void ReadHeaderFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteHeaderToChunkStream(Asura_Chunk_Stream &xStream, const Asura_Vector_3 &xDisplacement) const;
    void ReadNodesFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteNodesToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    void TestTreeWithRay_VertDown(const Asura_Vector_3 &, float *, void (__cdecl *)(const unsigned int), const unsigned int) const;
    static void AdjustBoundingBoxes(const char *pcArray, Asura_Bounding_Box &xLeftBB, Asura_Bounding_Box &xRightBB);
    /* 0x0000 */ unsigned int m_uNumberOfNodes;
    /* 0x0004 */ Asura_Bounding_Box m_xRootBoundingBox;
    /* 0x001C */ Asura_LBAABB_Tree_Double_Node *m_pxNodes;
public:
private:
    static const unsigned int uNUM_CACHES;
    static const unsigned int uMAX_STACK_DEPTH;
    static const unsigned int uMAX_BB_TEST_OUTPUT;
    static Asura_LBAABB_Tree::StackElement s_axStack[2][32];
    static unsigned int s_auOutputList[2][1024];
    static const float fCOMPRESSION_SCALE;
    static const float fDECOMPRESSION_SCALE;
};

// pdbx: 0xF809, 4 bytes
class Asura_LBBAABBTree_TestFunctor {
public:
    Asura_LBBAABBTree_TestFunctor(void (__cdecl *pfnCallback)(const unsigned int));
    void VisitNode(unsigned int uIndex);
private:
    /* 0x0000 */ void (__cdecl *m_pfnCallback)(const unsigned int);
};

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
    static void FillRuntimeNode(const Asura_Bounding_Box &xParentBB, const Asura_Bounding_Box &xLeftBB, const Asura_Bounding_Box &xRightBB, char *pcArray);
public:
private:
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

// guess: Asura_LBAABB_Tree_Double_Node: out-of-line functions in Asura_LBAABB_Tree.cpp (2)
// pdbx: 0xF7E4, 12 bytes
class Asura_LBAABB_Tree_Double_Node {
public:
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
    union {
        /* 0x000B */ char m_cNode2RightOffsetZ;
        /* 0x0000 */ char m_acElements[12];
        /* 0x0000 */ char m_aacElements[2][6];
    };
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
};

// match: 0x00C42F60
inline void Asura_LBAABB_Tree::DeleteNodes()
{
    delete[] m_pxNodes;
    m_pxNodes = NULL;
}
