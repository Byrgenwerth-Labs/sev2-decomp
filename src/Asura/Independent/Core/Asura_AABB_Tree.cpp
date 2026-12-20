#include "Core/Asura_AABB_Tree.h"
#include "Core/Asura_Maths.h"
#include "FileAccess/Asura_FileAccess.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01930164
static const float g_fCompressionScale = 128.0f;
// data: 0x01930168
static const float g_fInvCompressionScale = 1.0f / 128.0f;

// data: 0x01A44FA4
unsigned short *Asura_AABB_Tree_Creator::OldObjectSet = NULL;
// data: 0x01A44FA0
unsigned short *Asura_AABB_Tree_Creator::NewObjectSet = NULL;
// data: 0x01A44F9C
unsigned char *Asura_AABB_Tree_Creator::ToRightBitfield = NULL;
// data: 0x01A44F98
const Asura_Vector_3 *Asura_AABB_Tree_Creator::LeafCentre = NULL;
// data: 0x01A44F94
const Asura_Bounding_Box *Asura_AABB_Tree_Creator::LeafAABB = NULL;
// data: 0x01A44F90
Asura_AABB_Tree *Asura_AABB_Tree_Creator::Tree = NULL;
// data: 0x01A44F8C
unsigned short Asura_AABB_Tree_Creator::NodeIndex = 0;

// match: 0x00C6E2B0
// Asura_AABB_Tree::Asura_AABB_Tree
Asura_AABB_Tree::Asura_AABB_Tree()
{
    Nodes = NULL;
}

// match: 0x00C6E320
// Asura_AABB_Tree::~Asura_AABB_Tree
Asura_AABB_Tree::~Asura_AABB_Tree()
{
    delete[] Nodes;
    Nodes = NULL;
}

// match: 0x00C6E390
// Asura_AABB_Tree::TestTree
void Asura_AABB_Tree::TestTree(const Asura_Bounding_Box &xBB, bool (__cdecl *pfnOutputCallback)(unsigned short))
{
    OutputCallback = pfnOutputCallback;
    TestBB = &xBB;
    if (Nodes == NULL) {
        if (TestBB->Intersects(RootBoundingBox)) {
            OutputCallback(0);
        }
    } else {
        TestNode(0, RootBoundingBox);
    }
}

// match: 0x00C6E450
// Asura_AABB_Tree::TestTree
void Asura_AABB_Tree::TestTree(const Asura_Bounding_Box &xBB, Asura_AABB_Tree_Searcher &xSearchClass) const
{
    if (Nodes != NULL) {
        TestNode(0, RootBoundingBox, xBB, xSearchClass);
    } else {
        if (xBB.Intersects(RootBoundingBox)) {
            xSearchClass.VisitNode(0);
        }
    }
}

// match: 0x00C6E500
// Asura_AABB_Tree::SetBoundingBoxes
void Asura_AABB_Tree::SetBoundingBoxes(const Asura_AABB_Tree_Node &xNode, const Asura_Bounding_Box &xParentBB, Asura_Bounding_Box &leftBB, Asura_Bounding_Box &rightBB)
{
    const float fParentBBWidth = (xParentBB.MaxX - xParentBB.MinX) * g_fInvCompressionScale;
    const float fParentBBHeight = (xParentBB.MaxY - xParentBB.MinY) * g_fInvCompressionScale;
    const float fParentBBDepth = (xParentBB.MaxZ - xParentBB.MinZ) * g_fInvCompressionScale;

    const float fParentBBMinX = xParentBB.MinX;
    const float bbMinX = fParentBBMinX + (float)xNode.uChildMinX * fParentBBWidth;
    if (xNode.MinXBelongsToLeft) {
        leftBB.MinX = bbMinX;
        rightBB.MinX = fParentBBMinX;
    } else {
        leftBB.MinX = fParentBBMinX;
        rightBB.MinX = bbMinX;
    }

    const float fParentBBMaxX = xParentBB.MaxX;
    const float bbMaxX = fParentBBMaxX - (float)xNode.uChildMaxX * fParentBBWidth;
    if (xNode.MaxXBelongsToLeft) {
        leftBB.MaxX = bbMaxX;
        rightBB.MaxX = fParentBBMaxX;
    } else {
        leftBB.MaxX = fParentBBMaxX;
        rightBB.MaxX = bbMaxX;
    }

    const float fParentBBMinY = xParentBB.MinY;
    const float bbMinY = fParentBBMinY + (float)xNode.uChildMinY * fParentBBHeight;
    if (xNode.MinYBelongsToLeft) {
        leftBB.MinY = bbMinY;
        rightBB.MinY = fParentBBMinY;
    } else {
        leftBB.MinY = fParentBBMinY;
        rightBB.MinY = bbMinY;
    }

    const float fParentBBMaxY = xParentBB.MaxY;
    const float bbMaxY = fParentBBMaxY - (float)xNode.uChildMaxY * fParentBBHeight;
    if (xNode.MaxYBelongsToLeft) {
        leftBB.MaxY = bbMaxY;
        rightBB.MaxY = fParentBBMaxY;
    } else {
        leftBB.MaxY = fParentBBMaxY;
        rightBB.MaxY = bbMaxY;
    }

    const float fParentBBMinZ = xParentBB.MinZ;
    const float bbMinZ = fParentBBMinZ + (float)xNode.uChildMinZ * fParentBBDepth;
    if (xNode.MinZBelongsToLeft) {
        leftBB.MinZ = bbMinZ;
        rightBB.MinZ = fParentBBMinZ;
    } else {
        leftBB.MinZ = fParentBBMinZ;
        rightBB.MinZ = bbMinZ;
    }

    const float fParentBBMaxZ = xParentBB.MaxZ;
    const float bbMaxZ = fParentBBMaxZ - (float)xNode.uChildMaxZ * fParentBBDepth;
    if (xNode.MaxZBelongsToLeft) {
        leftBB.MaxZ = bbMaxZ;
        rightBB.MaxZ = fParentBBMaxZ;
    } else {
        leftBB.MaxZ = fParentBBMaxZ;
        rightBB.MaxZ = bbMaxZ;
    }
}

// match: 0x00C6E920
// Asura_AABB_Tree::TestNode
bool Asura_AABB_Tree::TestNode(int nodeIndex, const Asura_Bounding_Box &xParentBB) const
{
    Asura_Bounding_Box leftBB;
    Asura_Bounding_Box rightBB;
    const Asura_AABB_Tree_Node &node = Nodes[nodeIndex];
    SetBoundingBoxes(node, xParentBB, leftBB, rightBB);

    if (TestBB->Intersects(leftBB)) {
        if (node.LeftIsLeaf) {
            if (!OutputCallback(node.LeftIndex)) {
                return false;
            }
        } else {
            if (TestBB->Contains(leftBB)) {
                if (!OutputAll(node.LeftIndex)) {
                    return false;
                }
            } else {
                if (!TestNode(node.LeftIndex, leftBB)) {
                    return false;
                }
            }
        }
    }

    if (TestBB->Intersects(rightBB)) {
        if (node.RightIsLeaf) {
            if (!OutputCallback(node.RightIndex)) {
                return false;
            }
        } else {
            if (TestBB->Contains(rightBB)) {
                if (!OutputAll(node.RightIndex)) {
                    return false;
                }
            } else {
                if (!TestNode(node.RightIndex, rightBB)) {
                    return false;
                }
            }
        }
    }

    return true;
}

// match: 0x00C6EBA0
// Asura_AABB_Tree::TestNode
bool Asura_AABB_Tree::TestNode(int iNodeIndex, const Asura_Bounding_Box &xParentBB, const Asura_Bounding_Box &xTestBB, Asura_AABB_Tree_Searcher &xSearchClass) const
{
    Asura_Bounding_Box xLeftBB;
    Asura_Bounding_Box xRightBB;
    const Asura_AABB_Tree_Node &xNode = Nodes[iNodeIndex];
    SetBoundingBoxes(xNode, xParentBB, xLeftBB, xRightBB);

    if (xTestBB.Intersects(xLeftBB)) {
        if (xNode.LeftIsLeaf) {
            if (!xSearchClass.VisitNode(xNode.LeftIndex)) {
                return false;
            }
        } else {
            if (xTestBB.Contains(xLeftBB)) {
                if (!OutputAll(xNode.LeftIndex, xSearchClass)) {
                    return false;
                }
            } else {
                if (!TestNode(xNode.LeftIndex, xLeftBB, xTestBB, xSearchClass)) {
                    return false;
                }
            }
        }
    }

    if (xTestBB.Intersects(xRightBB)) {
        if (xNode.RightIsLeaf) {
            if (!xSearchClass.VisitNode(xNode.RightIndex)) {
                return false;
            }
        } else {
            if (xTestBB.Contains(xRightBB)) {
                if (!OutputAll(xNode.RightIndex, xSearchClass)) {
                    return false;
                }
            } else {
                if (!TestNode(xNode.RightIndex, xRightBB, xTestBB, xSearchClass)) {
                    return false;
                }
            }
        }
    }

    return true;
}
// match: 0x00C6EE30
// stop: relocation CRC only ($LN label numbering; bytes identical)
// Asura_AABB_Tree::TestTreeWithRay
void Asura_AABB_Tree::TestTreeWithRay(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, float *pfDistance, bool (__cdecl *pfnRayTestCallback)(const unsigned int))
{
    m_pfMaxDistance = pfDistance;
    m_pxRayOrigin = &xRayOrigin;
    m_pxRayDirection = &xRayDirection;
    m_pfnRayTestCallback = pfnRayTestCallback;

    const float fEPSILON = 1.0e-6f;
    m_xOneOverRayDirection.x = (Asura_Maths::Abs(xRayDirection.x) < fEPSILON) ? 0.0f : (1.0f / xRayDirection.x);
    m_xOneOverRayDirection.y = (Asura_Maths::Abs(xRayDirection.y) < fEPSILON) ? 0.0f : (1.0f / xRayDirection.y);
    m_xOneOverRayDirection.z = (Asura_Maths::Abs(xRayDirection.z) < fEPSILON) ? 0.0f : (1.0f / xRayDirection.z);

    if (Nodes == NULL) {
        float fDistance = *m_pfMaxDistance;
        if (RayIntersectsAABB(*m_pxRayOrigin, m_xOneOverRayDirection, RootBoundingBox, fDistance)) {
            m_pfnRayTestCallback(0);
        }
    } else {
        TestNodeWithRay(0, RootBoundingBox);
    }
}
// match: 0x00C6F0B0
// stop: relocation CRC only ($LN label numbering; bytes identical)
// Asura_AABB_Tree::TestNodeWithRay
bool Asura_AABB_Tree::TestNodeWithRay(const unsigned int uNodeIndex, const Asura_Bounding_Box &xParentBB)
{
    Asura_Bounding_Box xLeftBB;
    Asura_Bounding_Box xRightBB;
    const Asura_AABB_Tree_Node &xNode = Nodes[uNodeIndex];
    SetBoundingBoxes(xNode, xParentBB, xLeftBB, xRightBB);

    float fLeftDistance = *m_pfMaxDistance;
    bool bLeftHit = RayIntersectsAABB(*m_pxRayOrigin, m_xOneOverRayDirection, xLeftBB, fLeftDistance);

    float fRightDistance = *m_pfMaxDistance;
    bool bRightHit = RayIntersectsAABB(*m_pxRayOrigin, m_xOneOverRayDirection, xRightBB, fRightDistance);

    bool bLeftFirst = false;
    if (bLeftHit && bRightHit && fRightDistance > fLeftDistance) {
        bLeftFirst = true;
    }

    if (bLeftHit && bLeftFirst) {
        if (xNode.LeftIsLeaf) {
            if (!m_pfnRayTestCallback(xNode.LeftIndex)) {
                return false;
            }
        } else {
            if (!TestNodeWithRay(xNode.LeftIndex, xLeftBB)) {
                return false;
            }
        }
    }

    if (bRightHit && fRightDistance > *m_pfMaxDistance) {
        bRightHit = false;
    }

    if (bRightHit) {
        if (xNode.RightIsLeaf) {
            if (!m_pfnRayTestCallback(xNode.RightIndex)) {
                return false;
            }
        } else {
            if (!TestNodeWithRay(xNode.RightIndex, xRightBB)) {
                return false;
            }
        }
    }

    if (bLeftHit && fLeftDistance > *m_pfMaxDistance) {
        bLeftHit = false;
    }

    if (bLeftHit && !bLeftFirst) {
        if (xNode.LeftIsLeaf) {
            if (!m_pfnRayTestCallback(xNode.LeftIndex)) {
                return false;
            }
        } else {
            if (!TestNodeWithRay(xNode.LeftIndex, xLeftBB)) {
                return false;
            }
        }
    }

    return true;
}

// match: 0x00C6F470
// Asura_AABB_Tree::OutputAll
bool Asura_AABB_Tree::OutputAll(int nodeIndex) const
{
    Asura_AABB_Tree_Node &node = Nodes[nodeIndex];
    if (node.LeftIsLeaf) {
        if (!OutputCallback(node.LeftIndex)) {
            return false;
        }
    } else {
        if (!OutputAll(node.LeftIndex)) {
            return false;
        }
    }

    if (node.RightIsLeaf) {
        if (!OutputCallback(node.RightIndex)) {
            return false;
        }
    } else {
        if (!OutputAll(node.RightIndex)) {
            return false;
        }
    }

    return true;
}

// match: 0x00C6F5B0
// Asura_AABB_Tree::OutputAll
bool Asura_AABB_Tree::OutputAll(int iNodeIndex, Asura_AABB_Tree_Searcher &xSearchClass) const
{
    const Asura_AABB_Tree_Node &xNode = Nodes[iNodeIndex];
    if (xNode.LeftIsLeaf) {
        if (!xSearchClass.VisitNode(xNode.LeftIndex)) {
            return false;
        }
    } else {
        if (!OutputAll(xNode.LeftIndex, xSearchClass)) {
            return false;
        }
    }

    if (xNode.RightIsLeaf) {
        if (!xSearchClass.VisitNode(xNode.RightIndex)) {
            return false;
        }
    } else {
        if (!OutputAll(xNode.RightIndex, xSearchClass)) {
            return false;
        }
    }

    return true;
}

// match: 0x00C6F700
// Asura_AABB_Tree::Traverse
void Asura_AABB_Tree::Traverse(bool (__cdecl *pfnBBCallback)(const Asura_Bounding_Box &))
{
    m_pfnBBCallback = pfnBBCallback;
    if (Nodes == NULL) {
        m_pfnBBCallback(RootBoundingBox);
    } else {
        OutputAll(0, RootBoundingBox);
    }
}

// match: 0x00C6F7A0
// Asura_AABB_Tree::OutputAll
bool Asura_AABB_Tree::OutputAll(int iNodeIndex, const Asura_Bounding_Box &xParentBB) const
{
    const Asura_AABB_Tree_Node &xNode = Nodes[iNodeIndex];
    Asura_Bounding_Box xLeftBB;
    Asura_Bounding_Box xRightBB;
    SetBoundingBoxes(xNode, xParentBB, xLeftBB, xRightBB);

    if (xNode.LeftIsLeaf) {
        if (!m_pfnBBCallback(xLeftBB)) {
            return false;
        }
    } else {
        if (!OutputAll(xNode.LeftIndex, xLeftBB)) {
            return false;
        }
    }

    if (xNode.RightIsLeaf) {
        if (!m_pfnBBCallback(xRightBB)) {
            return false;
        }
    } else {
        if (!OutputAll(xNode.RightIndex, xRightBB)) {
            return false;
        }
    }

    return true;
}












































































































// match: 0x00C6F950
// Asura_AABB_Tree::LoadTree
Asura_AABB_Tree *Asura_AABB_Tree::LoadTree(int schemaVersion, int hFileHandle, int iNodeCount)
{
    if (schemaVersion > 1) {

        ASURA_ASSERT(false, "Trying to load an AABB tree using a schema that is too new. You probably need a new build.");
        return NULL;
    }

    ASURA_ASSERT(iNodeCount, "Trying to create a tree with no nodes!");
    if (iNodeCount == 0) return NULL;

    Asura_AABB_Tree *tree = new Asura_AABB_Tree;
    ASURA_ASSERT(tree, "Could not create new AABB tree!");

    Asura_FileAccess::ReadData(hFileHandle, &tree->RootBoundingBox, sizeof(Asura_Bounding_Box), false);

    if (iNodeCount == 1) {
        return tree;
    }




    tree->Nodes = (iNodeCount > 1) ? new Asura_AABB_Tree_Node[iNodeCount - 1] : NULL;
    Asura_FileAccess::ReadData(hFileHandle, tree->Nodes, (iNodeCount - 1) * sizeof(Asura_AABB_Tree_Node), false);
    return tree;
}















































// match: 0x00C6FC00
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_AABB_Tree_Creator::Create
Asura_AABB_Tree *Asura_AABB_Tree_Creator::Create(int iNumObjs, bool (__cdecl *pfnPopulateArraysCallback)(unsigned int, Asura_Bounding_Box *, Asura_Vector_3 *))
{
    ASURA_ASSERT(iNumObjs > 0 && iNumObjs < 65536, "invalid number of objects");



    Tree = new Asura_AABB_Tree;
    if (iNumObjs > 1) {

        Tree->Nodes = new Asura_AABB_Tree_Node[iNumObjs - 1];
    }


    Asura_Bounding_Box *pxBBs = new Asura_Bounding_Box[iNumObjs];
    Asura_Vector_3 *pxCentres = new Asura_Vector_3[iNumObjs];

    bool bFilledInCentres = pfnPopulateArraysCallback(iNumObjs, pxBBs, pxCentres);
    if (!bFilledInCentres) {
        for (int i = 0; i < iNumObjs; i++) {
            pxCentres[i] = pxBBs[i].CalculateCentre();
        }
    }

    LeafAABB = pxBBs;
    LeafCentre = pxCentres;

    if (iNumObjs == 1) {
        Tree->RootBoundingBox = *LeafAABB;
    } else {
        Tree->RootBoundingBox.Reset();
        for (int i = 0; i < iNumObjs; i++) {
            Tree->RootBoundingBox.Set(LeafAABB[i]);
        }


















        OldObjectSet = new unsigned short[iNumObjs];
        NewObjectSet = new unsigned short[iNumObjs];
        ToRightBitfield = new unsigned char[iNumObjs];

        int start = 0;
        int end = iNumObjs;
        for (int i = start; i < end; i++) {
            OldObjectSet[i] = static_cast<unsigned short>(i);
        }

        NodeIndex = 0;
        SortObjectsIntoNodes(start, end, Tree->RootBoundingBox, Tree->RootBoundingBox);

        delete[] ToRightBitfield;
        delete[] NewObjectSet;
        delete[] OldObjectSet;
    }

    delete[] pxCentres;
    delete[] pxBBs;
    return Tree;
}
// match: 0x00C70180
// stop: MATCH? repeated ucIgnore statics (tool gap)
// Asura_AABB_Tree_Creator::SortObjectsIntoNodes
void Asura_AABB_Tree_Creator::SortObjectsIntoNodes(int start, int end, const Asura_Bounding_Box &xParentBB, const Asura_Bounding_Box &xEstimatedBB)
{
    Asura_AABB_Tree_Node &node = Tree->Nodes[NodeIndex];
    float score[3];
    int objectsToTheRight[3];
    int objectsToTheLeft[3];
    Asura_Bounding_Box leftBB[3];
    Asura_Bounding_Box rightBB[3];

    for (int i = 0; i < 3; i++) {
        unsigned char ucAxisBit = static_cast<unsigned char>(1 << i);
        float midpoint;
        switch (i) {
        default:
            midpoint = (xParentBB.MaxX + xParentBB.MinX) * 0.5f;
            break;
        case 1:
            midpoint = (xParentBB.MaxY + xParentBB.MinY) * 0.5f;
            break;
        case 2:
            midpoint = (xParentBB.MaxZ + xParentBB.MinZ) * 0.5f;
            break;
        }

        objectsToTheRight[i] = 0;
        objectsToTheLeft[i] = 0;
        leftBB[i].Reset();
        rightBB[i].Reset();

        for (int j = start; j < end; j++) {
            int objectIndex = OldObjectSet[j];
            if (LeafCentre[objectIndex].GetElement(i) > midpoint) {
                objectsToTheRight[i]++;
                rightBB[i].Set(LeafAABB[objectIndex]);
                ToRightBitfield[j] |= ucAxisBit;
            } else {
                objectsToTheLeft[i]++;
                leftBB[i].Set(LeafAABB[objectIndex]);
                ToRightBitfield[j] &= ~ucAxisBit;
            }
        }

        float leftVolume = 0.0f;
        float rightVolume = 0.0f;
        if (objectsToTheRight[i] != 0) {
            rightVolume = rightBB[i].GetVolume();
        }
        if (objectsToTheLeft[i] != 0) {
            leftVolume = leftBB[i].GetVolume();
        }

        score[i] = ((float)objectsToTheLeft[i] * (float)objectsToTheLeft[i] + (float)objectsToTheRight[i] * (float)objectsToTheRight[i]) * 100.0f + leftVolume + rightVolume;
    }

    int axis = 2;
    if (score[1] > score[0]) {
        if (score[2] > score[0]) {
            axis = 0;
        }
    } else {
        if (score[2] > score[1]) {
            axis = 1;
        }
    }

    if (objectsToTheLeft[axis] == 0 || objectsToTheRight[axis] == 0) {
        for (int i = start; i < end; i++) {
            NewObjectSet[i] = OldObjectSet[i];
        }
        objectsToTheLeft[axis] = 1;
        leftBB[axis].Reset();
        leftBB[axis].Set(LeafAABB[NewObjectSet[start]]);
        objectsToTheRight[axis] = end - start - 1;
        rightBB[axis].Reset();
        for (int i = start + 1; i < end; i++) {
            unsigned short objectIndex = NewObjectSet[i];
            rightBB[axis].Set(LeafAABB[objectIndex]);
        }
    } else {
        unsigned char ucAxisBit = static_cast<unsigned char>(1 << axis);
        int right = end;
        int left = start;
        for (int i = start; i < end; i++) {
            unsigned short objectIndex = OldObjectSet[i];
            if (ToRightBitfield[i] & ucAxisBit) {
                right--;
                NewObjectSet[right] = objectIndex;
            } else {
                NewObjectSet[left] = objectIndex;
                left++;
            }
        }
    }
    for (int i = start; i < end; i++) {
        OldObjectSet[i] = NewObjectSet[i];
    }













































































    ASURA_ASSERT(leftBB[axis].MaxX <= xParentBB.MaxX + 0.00001f, "");
    ASURA_ASSERT(leftBB[axis].MaxY <= xParentBB.MaxY + 0.00001f, "");
    ASURA_ASSERT(leftBB[axis].MaxZ <= xParentBB.MaxZ + 0.00001f, "");
    ASURA_ASSERT(leftBB[axis].MinX >= xParentBB.MinX - 0.00001f, "");
    ASURA_ASSERT(leftBB[axis].MinY >= xParentBB.MinY - 0.00001f, "");
    ASURA_ASSERT(leftBB[axis].MinZ >= xParentBB.MinZ - 0.00001f, "");

    ASURA_ASSERT(rightBB[axis].MaxX <= xParentBB.MaxX + 0.00001f, "");
    ASURA_ASSERT(rightBB[axis].MaxY <= xParentBB.MaxY + 0.00001f, "");
    ASURA_ASSERT(rightBB[axis].MaxZ <= xParentBB.MaxZ + 0.00001f, "");
    ASURA_ASSERT(rightBB[axis].MinX >= xParentBB.MinX - 0.00001f, "");
    ASURA_ASSERT(rightBB[axis].MinY >= xParentBB.MinY - 0.00001f, "");
    ASURA_ASSERT(rightBB[axis].MinZ >= xParentBB.MinZ - 0.00001f, "");

    float fLengthX = xEstimatedBB.MaxX - xEstimatedBB.MinX;
    float fLengthY = xEstimatedBB.MaxY - xEstimatedBB.MinY;
    float fLengthZ = xEstimatedBB.MaxZ - xEstimatedBB.MinZ;
    if (0.0f >= fLengthX) {
        fLengthX = 1e+10f;
    }
    if (0.0f >= fLengthY) {
        fLengthY = 1e+10f;
    }
    if (0.0f >= fLengthZ) {
        fLengthZ = 1e+10f;
    }

    if (leftBB[axis].MinX != xParentBB.MinX) {
        node.MinXBelongsToLeft = 1;
        node.uChildMinX = static_cast<unsigned char>(Asura_Maths::FloatToInt_Chop((leftBB[axis].MinX - xEstimatedBB.MinX) * g_fCompressionScale / fLengthX));
    } else {
        node.MinXBelongsToLeft = 0;
        node.uChildMinX = static_cast<unsigned char>(Asura_Maths::FloatToInt_Chop((rightBB[axis].MinX - xEstimatedBB.MinX) * g_fCompressionScale / fLengthX));
    }

    if (leftBB[axis].MaxX != xParentBB.MaxX) {
        node.MaxXBelongsToLeft = 1;
        node.uChildMaxX = static_cast<unsigned char>(Asura_Maths::FloatToInt_Chop((xEstimatedBB.MaxX - leftBB[axis].MaxX) * g_fCompressionScale / fLengthX));
    } else {
        node.MaxXBelongsToLeft = 0;
        node.uChildMaxX = static_cast<unsigned char>(Asura_Maths::FloatToInt_Chop((xEstimatedBB.MaxX - rightBB[axis].MaxX) * g_fCompressionScale / fLengthX));
    }

    if (leftBB[axis].MinY != xParentBB.MinY) {
        node.MinYBelongsToLeft = 1;
        node.uChildMinY = static_cast<unsigned char>(Asura_Maths::FloatToInt_Chop((leftBB[axis].MinY - xEstimatedBB.MinY) * g_fCompressionScale / fLengthY));
    } else {
        node.MinYBelongsToLeft = 0;
        node.uChildMinY = static_cast<unsigned char>(Asura_Maths::FloatToInt_Chop((rightBB[axis].MinY - xEstimatedBB.MinY) * g_fCompressionScale / fLengthY));
    }

    if (leftBB[axis].MaxY != xParentBB.MaxY) {
        node.MaxYBelongsToLeft = 1;
        node.uChildMaxY = static_cast<unsigned char>(Asura_Maths::FloatToInt_Chop((xEstimatedBB.MaxY - leftBB[axis].MaxY) * g_fCompressionScale / fLengthY));
    } else {
        node.MaxYBelongsToLeft = 0;
        node.uChildMaxY = static_cast<unsigned char>(Asura_Maths::FloatToInt_Chop((xEstimatedBB.MaxY - rightBB[axis].MaxY) * g_fCompressionScale / fLengthY));
    }

    if (leftBB[axis].MinZ != xParentBB.MinZ) {
        node.MinZBelongsToLeft = 1;
        node.uChildMinZ = static_cast<unsigned char>(Asura_Maths::FloatToInt_Chop((leftBB[axis].MinZ - xEstimatedBB.MinZ) * g_fCompressionScale / fLengthZ));
    } else {
        node.MinZBelongsToLeft = 0;
        node.uChildMinZ = static_cast<unsigned char>(Asura_Maths::FloatToInt_Chop((rightBB[axis].MinZ - xEstimatedBB.MinZ) * g_fCompressionScale / fLengthZ));
    }

    if (leftBB[axis].MaxZ != xParentBB.MaxZ) {
        node.MaxZBelongsToLeft = 1;
        node.uChildMaxZ = static_cast<unsigned char>(Asura_Maths::FloatToInt_Chop((xEstimatedBB.MaxZ - leftBB[axis].MaxZ) * g_fCompressionScale / fLengthZ));
    } else {
        node.MaxZBelongsToLeft = 0;
        node.uChildMaxZ = static_cast<unsigned char>(Asura_Maths::FloatToInt_Chop((xEstimatedBB.MaxZ - rightBB[axis].MaxZ) * g_fCompressionScale / fLengthZ));
    }

    Asura_Bounding_Box xEstimatedLeftBB;
    Asura_Bounding_Box xEstimatedRightBB;
    Asura_AABB_Tree::SetBoundingBoxes(node, xEstimatedBB, xEstimatedLeftBB, xEstimatedRightBB);

    if (objectsToTheLeft[axis] == 1) {
        node.LeftIsLeaf = 1;
        node.LeftIndex = NewObjectSet[start];
    } else {
        node.LeftIsLeaf = 0;
        node.LeftIndex = ++NodeIndex;
        SortObjectsIntoNodes(start, start + objectsToTheLeft[axis], leftBB[axis], xEstimatedLeftBB);
    }

    if (objectsToTheRight[axis] == 1) {
        node.RightIsLeaf = 1;
        node.RightIndex = NewObjectSet[end - 1];
    } else {
        node.RightIsLeaf = 0;
        node.RightIndex = ++NodeIndex;
        SortObjectsIntoNodes(start + objectsToTheLeft[axis], end, rightBB[axis], xEstimatedRightBB);
    }
}

// match: 0x00C71850
// Asura_AABB_Tree_Node::ReadFromChunkStream
void Asura_AABB_Tree_Node::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_ReadFromStream_Bitfield_Wrapper<unsigned char> xFlagsBitfield(m_ucFlags);
    xStream >> uChildMinX;
    xStream >> uChildMinY;
    xStream >> uChildMinZ;
    xStream >> uChildMaxX;
    xStream >> uChildMaxY;
    xStream >> uChildMaxZ;
    xStream >> LeftIndex;
    xStream >> RightIndex;
    xStream >> xFlagsBitfield;
    xStream.Skip2BytePadding();
}

// match: 0x00C71A10
// Asura_AABB_Tree_Node::WriteToChunkStream
void Asura_AABB_Tree_Node::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_WriteToStream_Bitfield_Wrapper<unsigned char> xFlagsBitfield(m_ucFlags);
    xFlagsBitfield.Add(MinXBelongsToLeft, 1);
    xFlagsBitfield.Add(MinYBelongsToLeft, 1);
    xFlagsBitfield.Add(MinZBelongsToLeft, 1);
    xFlagsBitfield.Add(MaxXBelongsToLeft, 1);
    xFlagsBitfield.Add(MaxYBelongsToLeft, 1);
    xFlagsBitfield.Add(MaxZBelongsToLeft, 1);
    xFlagsBitfield.Add(LeftIsLeaf, 1);
    xFlagsBitfield.Add(RightIsLeaf, 1);
    xStream << uChildMinX;
    xStream << uChildMinY;
    xStream << uChildMinZ;
    xStream << uChildMaxX;
    xStream << uChildMaxY;
    xStream << uChildMaxZ;
    xStream << LeftIndex;
    xStream << RightIndex;
    xStream << xFlagsBitfield;
    xStream.Write2BytePadding();
}

// match: 0x00C71CE0
// Asura_AABB_Tree::RayIntersectsAABB
bool Asura_AABB_Tree::RayIntersectsAABB(const Asura_Vector_3 &xAlpha, const Asura_Vector_3 &xOneOverBeta, const Asura_Bounding_Box &xAABB, float &fDistance) const
{
    float fMax = fDistance;
    fDistance = 0.0f;

    const Asura_Vector_3 xMin(xAABB.MinX, xAABB.MinY, xAABB.MinZ);
    const Asura_Vector_3 xMax(xAABB.MaxX, xAABB.MaxY, xAABB.MaxZ);

    for (int i = 0; i < 3; i++) {
        const float fOneOverBeta = xOneOverBeta[i];
        if (fOneOverBeta != 0.0f) {
            float fDist1 = (xMin[i] - xAlpha[i]) * fOneOverBeta;
            float fDist2 = (xMax[i] - xAlpha[i]) * fOneOverBeta;
            Asura_Maths::Sort<float>(fDist1, fDist2);
            fDistance = Asura_Maths::Max<float>(fDist1, fDistance);
            fMax = Asura_Maths::Min<float>(fDist2, fMax);
            if (fDistance > fMax) {
                return false;
            }
        } else {
            if (xAlpha[i] < xMin[i] || xAlpha[i] > xMax[i]) {
                return false;
            }
        }
    }

    return true;
}
