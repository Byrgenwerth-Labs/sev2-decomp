#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_StaticBVH.h"
#include "Dynamics/Asura_Collision_Object.h"

class Asura_AVector3;
class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_Collision_Poly;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_Matrix_3x3;
class Asura_Mesh;
class Asura_Vector_3;

// pdbx: 0x64E3, 8 bytes
class Asura_CollisionMesh_Poly {
public:
    bool IsQuad() const;
    /* 0x0000 */ unsigned short m_usVertexID[4];
};

// pdbx: 0x234BC, 80 bytes, vtable 0x019778C4
class Asura_CollisionMesh : public Asura_Collision_Object {
public:
    class PolyTree_TestRayFunctor;
    class PolyTree_CreationFunctor;
    class PolyTree_TestRayFunctor {
    public:
        PolyTree_TestRayFunctor(const Asura_CollisionMesh &xCollisionMesh, const Asura_Vector_3 &xAlpha, const Asura_Vector_3 &xBeta, const unsigned int uFlagsToIgnore, float &fMaxDistance);
    private:
        PolyTree_TestRayFunctor();
        PolyTree_TestRayFunctor(const Asura_CollisionMesh::PolyTree_TestRayFunctor &);
    public:
        float GetCurrentMaxDistance() const;
        const Asura_Vector_3 &GetRayOrigin() const;
        const Asura_Vector_3 &GetRayDirection() const;
        void operator()(const unsigned int uIndex);
        bool DidHitPoly() const;
        unsigned int GetHitPolyIndex() const;
    private:
        /* 0x0000 */ const Asura_CollisionMesh &m_xCollisionMesh;
        /* 0x0004 */ const Asura_Vector_3 &m_xAlpha;
        /* 0x0008 */ const Asura_Vector_3 &m_xBeta;
        /* 0x000C */ const unsigned int m_uFlagsToIgnore;
        /* 0x0010 */ float &m_fMaxDistance;
        /* 0x0014 */ bool m_bHitPoly;
        /* 0x0018 */ unsigned int m_uHitPolyIndex;
        Asura_CollisionMesh::PolyTree_TestRayFunctor &operator=(const Asura_CollisionMesh::PolyTree_TestRayFunctor &);
    };
    class PolyTree_CreationFunctor {
    public:
        PolyTree_CreationFunctor(Asura_CollisionMesh &xCollisionMesh);
    private:
        PolyTree_CreationFunctor();
        PolyTree_CreationFunctor(const Asura_CollisionMesh::PolyTree_CreationFunctor &);
    public:
        unsigned int GetNumberOfItems() const;
        void GetAABB(const unsigned int uItemIndex, Asura_Bounding_Box &xAABB) const;
        void ReorderItems(unsigned int *puNewOrder);
    private:
        /* 0x0000 */ Asura_CollisionMesh &m_xCollisionMesh;
        /* 0x0004 */ unsigned int m_uNumberOfPolys;
        /* 0x0008 */ Asura_Collection_Vector<Asura_CollisionMesh_Poly> m_xPolys;
        /* 0x0018 */ Asura_Collection_Vector<unsigned short> m_xPolygonFlags;
        /* 0x0028 */ Asura_Collection_Vector<unsigned int> m_xMaterialResponseHashIDs;
        /* 0x0038 */ Asura_Collection_Vector<short> m_xMaterialIDs;
        /* 0x0048 */ Asura_Collection_Vector<Asura_Bounding_Box> m_xPolyBBs;
        /* 0x0058 */ Asura_Collection_Vector<Asura_Vector_3> m_xPolyCentres;
        Asura_CollisionMesh::PolyTree_CreationFunctor &operator=(const Asura_CollisionMesh::PolyTree_CreationFunctor &);
    };
    Asura_CollisionMesh();
    Asura_CollisionMesh(const char *&pcChunkBuffer);
    virtual ~Asura_CollisionMesh();
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, bool bConvertMaterialIDs, int *piOutputVersion);
    bool LOSTestPolygons(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrient, const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const;
    virtual bool LOSTest(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrient, const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const;
    virtual const Asura_CollisionMesh *GetMesh() const;
    unsigned int GetNumberOfPolys() const;
    // match: 0x010E7ED0
    unsigned int GetNumberOfVertices() const { return m_uNumberOfVertices; }
    int GetNumVerticesInPoly(unsigned int uPolyIndex) const;
    bool IsQuad(unsigned int uPolyIndex) const;
    void GetVertices(Asura_Vector_3 *axVertexArray, unsigned int uPolyIndex) const;




























































































    // match: 0x010ECA00
    void GetVertices(Asura_AVector3 *const axVertexArray, unsigned int uPolyIndex, bool bGetFirstTriOfQuad) const
    {
        ASURA_ASSERTF(uPolyIndex<m_uNumberOfPolys, "Invalid polygon-index %d (max %d)", uPolyIndex, m_uNumberOfPolys);

        const Asura_CollisionMesh_Poly &xPoly = m_pxPolys[uPolyIndex];

        if (bGetFirstTriOfQuad) {

            axVertexArray[0] = m_pxVertices[xPoly.m_usVertexID[0]];
            axVertexArray[1] = m_pxVertices[xPoly.m_usVertexID[1]];
            axVertexArray[2] = m_pxVertices[xPoly.m_usVertexID[2]];

        } else {

            ASURA_ASSERT(xPoly.IsQuad(), "Code bug: poly isn't a quad");
            axVertexArray[0] = m_pxVertices[xPoly.m_usVertexID[2]];
            axVertexArray[1] = m_pxVertices[xPoly.m_usVertexID[3]];
            axVertexArray[2] = m_pxVertices[xPoly.m_usVertexID[0]];

        }
    }
    // match: 0x010E7F10
    const Asura_Vector_3 &GetVertex(unsigned int uIndex) const {
        ASURA_ASSERTF(uIndex<m_uNumberOfVertices, "Invalid vertex-index %d (max %d)", uIndex, m_uNumberOfVertices);
        return m_pxVertices[uIndex];
    }
    unsigned int GetVertexIndex(unsigned int, unsigned int) const;
    void GetNormal(unsigned int uPolyIndex, Asura_Vector_3 &xOutput) const;
    short GetFlags(unsigned int uPolyIndex) const;
    short GetFlagsIgnoringAnim(unsigned int) const;
    unsigned short GetOverallFlags() const;
    short GetOverallMaterial() const;
    short GetMaterialID(unsigned int) const;
    unsigned int GetOverallMaterialResponse() const;
    unsigned int GetMaterialResponseHashID(unsigned int uPolyIndex) const;
    virtual int FillPolyArray(int iMaxNumber, Asura_Collision_Poly *&pxPolyPtr, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 *pxOrient) const;
    void SetAllMaterialIDs(short iMaterialID);
    void SetAllMaterialResponseHashIDs(unsigned int uMaterialResponseHashID);
    const Asura_Vector_3 *GetVertexArray();
    const Asura_StaticBVH &GetPolyTree() const;
private:
    /* 0x0028 */ unsigned int m_uNumberOfVertices;
    /* 0x002C */ Asura_Vector_3 *m_pxVertices;
    /* 0x0030 */ unsigned int m_uNumberOfPolys;
    /* 0x0034 */ Asura_CollisionMesh_Poly *m_pxPolys;
    /* 0x0038 */ unsigned short *m_pusPolygonFlags;
    /* 0x003C */ Asura_StaticBVH m_xPolyTree;
    /* 0x0048 */ unsigned int *m_puMaterialResponseHashIDs;
    /* 0x004C */ short *m_psMaterialIDs;
    bool UpdatePolygonFromMesh(const Asura_Mesh *, const unsigned int, const unsigned int, const bool, int *, bool &, bool &);
    bool RayIntersectsPolygon(const Asura_Vector_3 &xAlpha, const Asura_Vector_3 &xBeta, const unsigned int uPolyIndex, const unsigned int uFlagsToIgnore, float &fMaxDistance) const;
public:
};
