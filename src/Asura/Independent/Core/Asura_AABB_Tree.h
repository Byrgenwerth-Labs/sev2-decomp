#pragma once

struct Asura_AABB_Tree_Node;
class Asura_AABB_Tree_Searcher {
public:
    virtual ~Asura_AABB_Tree_Searcher() { }
    virtual bool VisitNode(const unsigned short) = 0;
};
class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_Vector_3;

// guess: Asura_AABB_Tree: out-of-line functions in Asura_AABB_Tree.cpp (15)
// pdbx: 0x18EF0, 68 bytes
class Asura_AABB_Tree {
    friend class Asura_AABB_Tree_Creator;
public:
    Asura_AABB_Tree();
    ~Asura_AABB_Tree();
    void TestTree(const Asura_Bounding_Box &xBB, bool (__cdecl *pfnOutputCallback)(unsigned short));
    void TestTree(const Asura_Bounding_Box &xBB, Asura_AABB_Tree_Searcher &xSearchClass) const;
    void TestTreeWithRay(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, float *pfDistance, bool (__cdecl *pfnRayTestCallback)(const unsigned int));
    void Traverse(bool (__cdecl *pfnBBCallback)(const Asura_Bounding_Box &));
    /* 0x0000 */ Asura_AABB_Tree_Node *Nodes;
    /* 0x0004 */ Asura_Bounding_Box RootBoundingBox;
    static Asura_AABB_Tree *LoadTree(int schemaVersion, int hFileHandle, int iNodeCount);
private:
    bool TestNode(int nodeIndex, const Asura_Bounding_Box &xParentBB) const;
    bool TestNode(int iNodeIndex, const Asura_Bounding_Box &xParentBB, const Asura_Bounding_Box &xTestBB, Asura_AABB_Tree_Searcher &xSearchClass) const;
    bool OutputAll(int nodeIndex) const;
    bool OutputAll(int iNodeIndex, Asura_AABB_Tree_Searcher &xSearchClass) const;
    bool OutputAll(int iNodeIndex, const Asura_Bounding_Box &xParentBB) const;
    bool TestNodeWithRay(const unsigned int uNodeIndex, const Asura_Bounding_Box &xParentBB);
    bool RayIntersectsAABB(const Asura_Vector_3 &xAlpha, const Asura_Vector_3 &xOneOverBeta, const Asura_Bounding_Box &xAABB, float &fDistance) const;
    static void SetBoundingBoxes(const Asura_AABB_Tree_Node &xNode, const Asura_Bounding_Box &xParentBB, Asura_Bounding_Box &leftBB, Asura_Bounding_Box &rightBB);
    /* 0x001C */ bool (__cdecl *OutputCallback)(unsigned short);
    /* 0x0020 */ const Asura_Bounding_Box *TestBB;
    /* 0x0024 */ float *m_pfMaxDistance;
    /* 0x0028 */ const Asura_Vector_3 *m_pxRayOrigin;
    /* 0x002C */ const Asura_Vector_3 *m_pxRayDirection;
    /* 0x0030 */ Asura_Vector_3 m_xOneOverRayDirection;
    /* 0x003C */ bool (__cdecl *m_pfnRayTestCallback)(const unsigned int);
    /* 0x0040 */ bool (__cdecl *m_pfnBBCallback)(const Asura_Bounding_Box &);
};

// guess: Asura_AABB_Tree_Creator: out-of-line functions in Asura_AABB_Tree.cpp (2)
// pdbx: 0x21E91, 1 bytes
class Asura_AABB_Tree_Creator {
public:
    static Asura_AABB_Tree *Create(int iNumObjs, bool (__cdecl *pfnPopulateArraysCallback)(unsigned int, Asura_Bounding_Box *, Asura_Vector_3 *));
protected:
    static void SortObjectsIntoNodes(int start, int end, const Asura_Bounding_Box &xParentBB, const Asura_Bounding_Box &xEstimatedBB);
    static unsigned short *OldObjectSet;
    static unsigned short *NewObjectSet;
    static unsigned char *ToRightBitfield;
    static const Asura_Vector_3 *LeafCentre;
    static const Asura_Bounding_Box *LeafAABB;
    static Asura_AABB_Tree *Tree;
    static unsigned short NodeIndex;
};

// guess: Asura_AABB_Tree_Node: out-of-line functions in Asura_AABB_Tree.cpp (2)
// pdbx: 0x18EF9, 12 bytes
struct Asura_AABB_Tree_Node {
    /* 0x0000 */ unsigned char uChildMinX;
    /* 0x0001 */ unsigned char uChildMinY;
    /* 0x0002 */ unsigned char uChildMinZ;
    /* 0x0003 */ unsigned char uChildMaxX;
    /* 0x0004 */ unsigned char uChildMaxY;
    /* 0x0005 */ unsigned char uChildMaxZ;
    /* 0x0006 */ unsigned short LeftIndex;
    /* 0x0008 */ unsigned short RightIndex;
    union {
        /* 0x000A */ unsigned char m_ucFlags;
        struct {
            /* 0x000A:0 */ unsigned char MinXBelongsToLeft : 1;
            /* 0x000A:1 */ unsigned char MinYBelongsToLeft : 1;
            /* 0x000A:2 */ unsigned char MinZBelongsToLeft : 1;
            /* 0x000A:3 */ unsigned char MaxXBelongsToLeft : 1;
            /* 0x000A:4 */ unsigned char MaxYBelongsToLeft : 1;
            /* 0x000A:5 */ unsigned char MaxZBelongsToLeft : 1;
            /* 0x000A:6 */ unsigned char LeftIsLeaf : 1;
            /* 0x000A:7 */ unsigned char RightIsLeaf : 1;
        };
    };
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
};
