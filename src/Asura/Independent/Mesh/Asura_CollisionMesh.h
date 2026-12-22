#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_StaticBVH.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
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
    // match: 0x0102B8A0
    bool IsQuad() const { return m_usVertexID[3] != 0xFFFF; }
    /* 0x0000 */ unsigned short m_usVertexID[4];
};

// vtable: 0x019778C4
// pdbx: 0x234BC, 80 bytes, vtable 0x019778C4
class Asura_CollisionMesh : public Asura_Collision_Object {
public:
    class PolyTree_TestRayFunctor;
    class PolyTree_CreationFunctor;
    class PolyTree_TestRayFunctor {
    public:
        // match: 0x0102C170
        PolyTree_TestRayFunctor(const Asura_CollisionMesh &xCollisionMesh, const Asura_Vector_3 &xAlpha, const Asura_Vector_3 &xBeta, const unsigned int uFlagsToIgnore, float &fMaxDistance) : m_xCollisionMesh(xCollisionMesh), m_xAlpha(xAlpha), m_xBeta(xBeta), m_uFlagsToIgnore(uFlagsToIgnore), m_fMaxDistance(fMaxDistance), m_bHitPoly(false) {}
    private:
        PolyTree_TestRayFunctor();
        PolyTree_TestRayFunctor(const Asura_CollisionMesh::PolyTree_TestRayFunctor &);
    public:
        // match: 0x0102F560
        float GetCurrentMaxDistance() const { return m_fMaxDistance; }
        // match: 0x0102F5A0
        const Asura_Vector_3 &GetRayOrigin() const { return m_xAlpha; }
        // match: 0x0102F5E0
        const Asura_Vector_3 &GetRayDirection() const { return m_xBeta; }
        void operator()(const unsigned int uIndex);
        // match: 0x0102C1F0
        bool DidHitPoly() const { return m_bHitPoly; }
        // match: 0x0102C230
        unsigned int GetHitPolyIndex() const { return m_uHitPolyIndex; }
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
        // match: 0x0102F070
        unsigned int GetNumberOfItems() const { return m_uNumberOfPolys; }
        // match: 0x0102F0B0
        void GetAABB(const unsigned int uItemIndex, Asura_Bounding_Box &xAABB) const { xAABB = m_xPolyBBs[uItemIndex]; }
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
    // match: 0x0102A9C0
    virtual bool LOSTest(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrient, const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const
    {
        if (pxInput->m_bBoundingSphereOnly)
        {
            return LOSTestSphere(xPosition, pxInput, pxOutput);
        }
        else if (pxInput->m_bBoundingBoxOnly)
        {
            return LOSTestRotatedBB(xPosition, xOrient, pxInput, pxOutput);
        }
        else
        {
            return LOSTestPolygons(xPosition, xOrient, pxInput, pxOutput);
        }
    }
    // match: 0x0102AA90
    virtual const Asura_CollisionMesh *GetMesh() const { return this; }
    // match: 0x00BBB960
    unsigned int GetNumberOfPolys() const { return m_uNumberOfPolys; }
    unsigned int GetNumberOfVertices() const { return m_uNumberOfVertices; } // match: 0x010E7ED0






































    // match: 0x0102C730
    int GetNumVerticesInPoly(unsigned int uPolyIndex) const
    {
        ASURA_ASSERTF(uPolyIndex<m_uNumberOfPolys, "Invalid polygon-index %d (max %d)", uPolyIndex, m_uNumberOfPolys);
        return m_pxPolys[uPolyIndex].IsQuad() ? 4 : 3;
    }
    // match: 0x0102C820
    bool IsQuad(unsigned int uPolyIndex) const
    {
        ASURA_ASSERTF(uPolyIndex<m_uNumberOfPolys, "Invalid polygon-index %d (max %d)", uPolyIndex, m_uNumberOfPolys);
        return m_pxPolys[uPolyIndex].IsQuad();
    }

    // match: 0x0102C900
    void GetVertices(Asura_Vector_3 *const axVertexArray, unsigned int uPolyIndex) const
    {
        ASURA_ASSERTF(uPolyIndex<m_uNumberOfPolys, "Invalid polygon-index %d (max %d)", uPolyIndex, m_uNumberOfPolys);
        const Asura_CollisionMesh_Poly &xPoly = m_pxPolys[uPolyIndex];
        axVertexArray[0] = m_pxVertices[xPoly.m_usVertexID[0]];
        axVertexArray[1] = m_pxVertices[xPoly.m_usVertexID[1]];
        axVertexArray[2] = m_pxVertices[xPoly.m_usVertexID[2]];
        if (xPoly.IsQuad())
        {
            axVertexArray[3] = m_pxVertices[xPoly.m_usVertexID[3]];
        }
    }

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
    // stop: incomplete: caller in Asura_Physics_CCD.cpp not yet reconstructed
    const Asura_Vector_3 &GetVertex(unsigned int uIndex) const {
        ASURA_ASSERTF(uIndex<m_uNumberOfVertices, "Invalid vertex-index %d (max %d)", uIndex, m_uNumberOfVertices);
        return m_pxVertices[uIndex];
    }
    unsigned int GetVertexIndex(unsigned int, unsigned int) const;







    // match: 0x0102BFE0
    void GetNormal(unsigned int uPolyIndex, Asura_Vector_3 &xOutput) const
    {
        ASURA_ASSERTF(uPolyIndex<m_uNumberOfPolys, "Invalid polygon-index %d (max %d)", uPolyIndex, m_uNumberOfPolys);
        const Asura_Vector_3 &xV0 = m_pxVertices[m_pxPolys[uPolyIndex].m_usVertexID[0]];
        const Asura_Vector_3 &xV1 = m_pxVertices[m_pxPolys[uPolyIndex].m_usVertexID[1]];
        const Asura_Vector_3 &xV2 = m_pxVertices[m_pxPolys[uPolyIndex].m_usVertexID[2]];
        xOutput = (xV1 - xV0) ^ (xV2 - xV0);
        xOutput.Normalise();
    }
    // match: 0x0102B8F0
    short GetFlags(unsigned int uPolyIndex) const
    {
        unsigned short usFlags = (m_pusPolygonFlags != NULL) ? m_pusPolygonFlags[uPolyIndex] : m_usOverallFlags;
        const unsigned int uMaterialResponseHashID = GetMaterialResponseHashID(uPolyIndex);
        const unsigned short usMaterialFlags = Asura_MaterialResponse_System::GetCurrentPolygonFlags(uMaterialResponseHashID);
        usFlags |= usMaterialFlags;
        return usFlags;
    }
    short GetFlagsIgnoringAnim(unsigned int) const;
    unsigned short GetOverallFlags() const;
    short GetOverallMaterial() const;
    short GetMaterialID(unsigned int) const;
    unsigned int GetOverallMaterialResponse() const;

















































    // match: 0x0102B9C0
    unsigned int GetMaterialResponseHashID(unsigned int uPolyIndex) const
    {
        ASURA_ASSERTF(uPolyIndex<m_uNumberOfPolys, "Invalid polygon-index %d (max %d)", uPolyIndex, m_uNumberOfPolys);
        return (m_puMaterialResponseHashIDs != NULL) ? m_puMaterialResponseHashIDs[uPolyIndex] : m_uOverallMaterialResponse;
    }
    virtual int FillPolyArray(int iMaxNumber, Asura_Collision_Poly *&pxPolyPtr, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 *pxOrient) const;
    void SetAllMaterialIDs(short iMaterialID);
    void SetAllMaterialResponseHashIDs(unsigned int uMaterialResponseHashID);
    const Asura_Vector_3 *GetVertexArray();
    // match: 0x01114580
    const Asura_StaticBVH &GetPolyTree() const { return m_xPolyTree; }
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
// match: 0x0102FF60
inline Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_CollisionMesh_Poly &xPoly)
{
    Asura_ReadFromStream_Array_Wrapper<unsigned short> xArrayWrapper(4, xPoly.m_usVertexID);
    xStream >> xArrayWrapper;
    return xStream;
}
