#pragma once

#include "Core/Asura_MaterialResponse_System.h"

class Asura_AVector3;
class Asura_Bounding_Box;
class Asura_Chunk_Stream;
template <typename T1, typename T2, typename T3> class Asura_Collection_SortedVector;
class Asura_Collision_Object;
namespace Asura_GeneralPurposeFunctors { template <typename T> struct LessThan; }
class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_Matrix_3x3;
class Asura_Physics_EnvironmentCache;
class Asura_Physics_Environment_EdgeFlags;
class Asura_StaticBVH;
class Asura_Vector_3;

// guess: Asura_Physics_Environment_EdgeFlags: read by 1 modules; narrowest common header (15 readers)
// pdbx: 0x13FAC, 1 bytes
class Asura_Physics_Environment_EdgeFlags {
public:
    union {
        struct {
            /* 0x0000:0 */ unsigned char m_bEdge0IsConvex : 1;
            /* 0x0000:1 */ unsigned char m_bEdge1IsConvex : 1;
            /* 0x0000:2 */ unsigned char m_bEdge2IsConvex : 1;
            /* 0x0000:3 */ unsigned char m_bEdge3IsConvex : 1;
            /* 0x0000:4 */ unsigned char m_bVertex0IsConvex : 1;
            /* 0x0000:5 */ unsigned char m_bVertex1IsConvex : 1;
            /* 0x0000:6 */ unsigned char m_bVertex2IsConvex : 1;
            /* 0x0000:7 */ unsigned char m_bVertex3IsConvex : 1;
        };
        /* 0x0000 */ unsigned char m_ucFlags;
    };
};





























// pdbx: 0x13CFE, 16 bytes
class Asura_Physics_Environment_Poly {
public:

    // match: 0x00BD38C0
    unsigned int GetVertexID0() const // match: 0x00BD38C0
    {
        unsigned int uIndex = m_usVertexID0_High;
        return (uIndex << 16) + m_usVertexID0_Low;
    }
    // match: 0x00BD3920
    unsigned int GetVertexID1() const // match: 0x00BD3920
    {
        unsigned int uIndex = m_usVertexID1_High;
        return (uIndex << 16) + m_usVertexID1_Low;
    }
    // match: 0x00BD3990
    unsigned int GetVertexID2() const // match: 0x00BD3990
    {
        unsigned int uIndex = m_usVertexID2_High;
        return (uIndex << 16) + m_usVertexID2_Low;
    }
    // match: 0x00BD3A00
    unsigned int GetVertexID3() const // match: 0x00BD3A00
    {
        unsigned int uIndex = m_usVertexID3_High;
        return (uIndex << 16) + m_usVertexID3_Low;
    }

    bool IsQuad() const { return GetVertexID3() != 0xFFFFF; } // match: 0x010EFC10

    unsigned short GetPolyFlags() const { return m_usPolyFlags; } // match: 0x00BD36B0

    unsigned int GetMaterialHash() const { return m_uMaterialID; } // match: 0x00BD36F0
private:
    /* 0x0000 */ unsigned short m_usVertexID0_Low;
    /* 0x0002 */ unsigned short m_usVertexID1_Low;
    /* 0x0004 */ unsigned short m_usVertexID2_Low;
    /* 0x0006 */ unsigned short m_usVertexID3_Low;
    union {
        struct {
            /* 0x0008:0 */ unsigned short m_usVertexID0_High : 4;
            /* 0x0008:4 */ unsigned short m_usVertexID1_High : 4;
            /* 0x0008:8 */ unsigned short m_usVertexID2_High : 4;
            /* 0x0008:12 */ unsigned short m_usVertexID3_High : 4;
        };
        /* 0x0008 */ unsigned short m_usHighBits;
    };
    /* 0x000A */ unsigned short m_usPolyFlags;
    /* 0x000C */ unsigned int m_uMaterialID;
};

// pdbx: 0x13D1D, 8 bytes
class Asura_Physics_Environment_LOSPenetrationData {
public:
    Asura_Physics_Environment_LOSPenetrationData(float fDistance, const unsigned int uFaceIndex);
    Asura_Physics_Environment_LOSPenetrationData(const Asura_Physics_Environment_LOSPenetrationData &xOther);
private:
    Asura_Physics_Environment_LOSPenetrationData();
public:
    Asura_Physics_Environment_LOSPenetrationData &operator=(const Asura_Physics_Environment_LOSPenetrationData &);
    bool operator<(const Asura_Physics_Environment_LOSPenetrationData &xOther) const;
    float GetDistance() const;
    unsigned int GetFaceIndex() const;
private:
    /* 0x0000 */ float m_fDistance;
    /* 0x0004 */ unsigned int m_uFaceIndex;
};

// guess: Asura_CacheFillFunctor: out-of-line functions in Asura_Physics_Environment.cpp (2)
// pdbx: 0x1CFC9, 4 bytes
class Asura_CacheFillFunctor {
public:
    Asura_CacheFillFunctor(Asura_Physics_EnvironmentCache *pxCache);
    void operator()(unsigned int uPolyIndex);
private:
    /* 0x0000 */ Asura_Physics_EnvironmentCache *m_pxCache;
};

// guess: Asura_PenetrationRayTestFunctor: out-of-line functions in Asura_Physics_Environment.cpp (7)
// pdbx: 0x1CFE3, 12 bytes
class Asura_PenetrationRayTestFunctor {
public:
    Asura_PenetrationRayTestFunctor(const Asura_LOS_InputData *pxInputData, Asura_Collection_SortedVector<Asura_Physics_Environment_LOSPenetrationData,Asura_Physics_Environment_LOSPenetrationData,Asura_GeneralPurposeFunctors::LessThan<Asura_Physics_Environment_LOSPenetrationData> > &xPenetrationData);
    const Asura_Vector_3 &GetRayOrigin() const;
    const Asura_Vector_3 &GetRayDirection() const;
    float GetCurrentMaxDistance() const;
    void operator()(unsigned int uIndex);
    void RegisterHit(unsigned int uPolyIndex, unsigned int uFaceIndex, float fDistance);
    const Asura_LOS_InputData *GetInputData() const;
private:
    /* 0x0000 */ unsigned int m_uHitPoly;
    /* 0x0004 */ const Asura_LOS_InputData *m_pxInputData;
    /* 0x0008 */ Asura_Collection_SortedVector<Asura_Physics_Environment_LOSPenetrationData,Asura_Physics_Environment_LOSPenetrationData,Asura_GeneralPurposeFunctors::LessThan<Asura_Physics_Environment_LOSPenetrationData> > &m_xPenetrationData;
};

// guess: Asura_RayTestFunctor: out-of-line functions in Asura_Physics_Environment.cpp (9)
// pdbx: 0x1CFD7, 16 bytes
class Asura_RayTestFunctor {
public:
    Asura_RayTestFunctor(const Asura_LOS_InputData *pxInputData, Asura_LOS_OutputData *pxOutputData);
    const Asura_Vector_3 &GetRayOrigin() const;
    const Asura_Vector_3 &GetRayDirection() const;
    float GetCurrentMaxDistance() const;
    void operator()(unsigned int uIndex);
    void RegisterHit(unsigned int uPolyIndex, unsigned int uFaceIndex, float fDistance);
    bool HasHitSomething() const;
    unsigned int GetHitPoly() const;
    unsigned int GetFaceIndex() const;
    const Asura_LOS_InputData *GetInputData() const;
private:
    /* 0x0000 */ unsigned int m_uHitPoly;
    /* 0x0004 */ unsigned int m_uFaceIndex;
    /* 0x0008 */ const Asura_LOS_InputData *m_pxInputData;
    /* 0x000C */ Asura_LOS_OutputData *m_pxOutputData;
};






// pdbx: 0x13D0B, 16 bytes
class Asura_Physics_Environment_Vertex {
public:
    // match: 0x00BD3A70
    const Asura_AVector3 &GetPosition() const
    {
        return m_xPosition;
    }
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
private:
    /* 0x0000 */ Asura_AVector3 m_xPosition;
};










































// match: 0x010F2B60
inline Asura_Physics_Environment_LOSPenetrationData::Asura_Physics_Environment_LOSPenetrationData(float fDistance, const unsigned int uFaceIndex)
{
    m_fDistance = fDistance;
    m_uFaceIndex = uFaceIndex;
}
// match: 0x00CAFAC0
inline Asura_Physics_Environment_LOSPenetrationData::Asura_Physics_Environment_LOSPenetrationData(const Asura_Physics_Environment_LOSPenetrationData &xOther)
{
    m_fDistance = xOther.m_fDistance;
    m_uFaceIndex = xOther.m_uFaceIndex;
} // pdbx: the closing brace's line entry is line 251







// match: 0x010F2BC0
inline bool Asura_Physics_Environment_LOSPenetrationData::operator<(const Asura_Physics_Environment_LOSPenetrationData &xOther) const { return m_fDistance < xOther.m_fDistance; }

// match: 0x00CAD1D0
inline float Asura_Physics_Environment_LOSPenetrationData::GetDistance() const { return m_fDistance; }
inline unsigned int Asura_Physics_Environment_LOSPenetrationData::GetFaceIndex() const { return m_uFaceIndex; } // match: 0x00CAD210


// pdbx: 0x13D3C, 1 bytes
class Asura_Physics_Environment {
public:
    typedef Asura_Collection_SortedVector<Asura_Physics_Environment_LOSPenetrationData,Asura_Physics_Environment_LOSPenetrationData,Asura_GeneralPurposeFunctors::LessThan<Asura_Physics_Environment_LOSPenetrationData> > LOSPenetrationData;
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static bool ReadFromChunkStream(Asura_Chunk_Stream &xStream, int iVersion);
    static bool FindPolyInLOS(const Asura_LOS_InputData *pxInputData, Asura_LOS_OutputData *pxOutputData);
    static void FindALLPolysInLOSPenetration(const Asura_LOS_InputData *pxInputData, Asura_Collection_SortedVector<Asura_Physics_Environment_LOSPenetrationData,Asura_Physics_Environment_LOSPenetrationData,Asura_GeneralPurposeFunctors::LessThan<Asura_Physics_Environment_LOSPenetrationData> > &xLOSPenetrationData);





























    // match: 0x00BD35C0
    static unsigned short GetFaceFlags(unsigned int uFaceID)
    {
        const Asura_Physics_Environment_Poly &xPoly = s_pxPolys[uFaceID >> 1];

        return static_cast<unsigned short>(xPoly.GetPolyFlags() | Asura_MaterialResponse_System::GetCurrentPolygonFlags(xPoly.GetMaterialHash()));
    }












    // match: 0x00CAD250
    static unsigned int GetFaceMaterialResponse(unsigned int uFaceID)
    {
        return s_pxPolys[uFaceID >> 1].GetMaterialHash();
    }

    // match: 0x00CAD2B0
    static void CalculateFaceNormal(unsigned int uFaceID, Asura_Vector_3 &xNormal)
    {
        const Asura_Physics_Environment_Poly &xPoly = s_pxPolys[uFaceID >> 1];

        const Asura_AVector3 &xV0 = s_pxVertices[xPoly.GetVertexID0()].GetPosition();
        const Asura_AVector3 &xV1 = s_pxVertices[xPoly.GetVertexID1()].GetPosition();
        const Asura_AVector3 &xV2 = s_pxVertices[xPoly.GetVertexID2()].GetPosition();

        xNormal = (xV1 - xV0) ^ (xV2 - xV0);
        xNormal.Normalise();
    }

    // match: 0x00BD3730
    static const Asura_AVector3 &GetFaceVertex(unsigned int uFaceID, unsigned int uVertex)
    {
        ASURA_ASSERT((uFaceID>>1) < s_uTotalNumberOfPolys, "Code bug: invalid vertex");

        const bool bSecondTriOfQuad = uFaceID & 1;

        if (bSecondTriOfQuad)
        {
            uVertex = (uVertex + 2) & 3;
        }

        const Asura_Physics_Environment_Poly &xPoly = s_pxPolys[uFaceID >> 1];

        switch (uVertex)
        {
        default:
            {

                return s_pxVertices[xPoly.GetVertexID0()].GetPosition();
            }
        case 1:
            {
                return s_pxVertices[xPoly.GetVertexID1()].GetPosition();
            }
        case 2:
            {
                return s_pxVertices[xPoly.GetVertexID2()].GetPosition();
            }
        case 3:
            {
                return s_pxVertices[xPoly.GetVertexID3()].GetPosition();
            }
        }
    }
    // match: 0x010D3B10
    static const Asura_AVector3 &GetVertex(unsigned int uVertexID)
    {
        ASURA_ASSERT(uVertexID < s_uTotalNumberOfVertices, "Code bug: invalid vertex");
        return s_pxVertices[uVertexID].GetPosition();
    }
    static bool DoesFaceIntersectAABB(const Asura_AVector3 &xV0, const Asura_AVector3 &xV1, const Asura_AVector3 &xV2, const Asura_Bounding_Box &xTestBB);
    static bool DoesFaceIntersectAABB(const unsigned int uFaceID, const Asura_Bounding_Box &xTestBB);
    static bool DoesEdgeIntersectAABB(const Asura_AVector3 &xEdge0, const Asura_AVector3 &xEdge1, const Asura_Bounding_Box &xTestBB);
    static bool DoesFaceIntersectOBB(const unsigned int uFaceID, const Asura_Collision_Object &xTestObject, const Asura_Vector_3 &xObjectPosition, const Asura_Matrix_3x3 &xObjectOrientation);
    static void FillCache(Asura_Physics_EnvironmentCache *pxCache);
    static void AddPolyToCache(const unsigned int uPolyIndex, Asura_Physics_EnvironmentCache *pxCache);
    template <typename T> static void TestPoly(const unsigned int uPolyIndex, T &tFunctor);
private:
    static unsigned int s_uTotalNumberOfPolys;
    static Asura_Physics_Environment_Poly *s_pxPolys;
    static Asura_Physics_Environment_EdgeFlags *s_pxEdgeFlags;
    static unsigned int s_uTotalNumberOfVertices;
    static Asura_Physics_Environment_Vertex *s_pxVertices;
    static Asura_StaticBVH s_xPolyBVH;
};
