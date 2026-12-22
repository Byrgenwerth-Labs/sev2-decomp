#include "Physics/Asura_Physics_Environment.h"
#include "Physics/Asura_Physics_EnvironmentCache.h"
#include "Core/Asura_StaticBVH.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "Core/Asura_GeneralPurposeFunctors.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Asura_Collection_SortedVector.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Mesh/Asura_Mesh_PolygonFlags.h"

// data: 0x01BD152C
unsigned int Asura_Physics_Environment::s_uTotalNumberOfPolys;
// data: 0x01BD1530
Asura_Physics_Environment_Poly *Asura_Physics_Environment::s_pxPolys;
// data: 0x01BD1534
Asura_Physics_Environment_EdgeFlags *Asura_Physics_Environment::s_pxEdgeFlags;
// data: 0x01BD1538
unsigned int Asura_Physics_Environment::s_uTotalNumberOfVertices;
// data: 0x01BD153C
Asura_Physics_Environment_Vertex *Asura_Physics_Environment::s_pxVertices;
// data: 0x01BD1544
Asura_StaticBVH Asura_Physics_Environment::s_xPolyBVH;

























// match: 0x010EDF00
void Asura_Physics_Environment::Initialise()
{
}

// match: 0x010EDF30
void Asura_Physics_Environment::Reset()
{
    Shutdown();
    Initialise();
}
// match: 0x010EDF80
void Asura_Physics_Environment::Shutdown()
{
    delete[] s_pxPolys;
    s_pxPolys = NULL;
    delete[] s_pxEdgeFlags;
    s_pxEdgeFlags = NULL;
    delete[] s_pxVertices;
    s_pxVertices = NULL;

    s_uTotalNumberOfPolys = 0;
    s_uTotalNumberOfVertices = 0;

    s_xPolyBVH.Reset();
}










// match: 0x010EE070
bool Asura_Physics_Environment::ReadFromChunkStream(Asura_Chunk_Stream &xStream, int iVersion)
{
    Reset();

    xStream >> s_uTotalNumberOfPolys;
    xStream >> s_uTotalNumberOfVertices;


    s_pxPolys = new Asura_Physics_Environment_Poly[s_uTotalNumberOfPolys];
    xStream.Read(sizeof(Asura_Physics_Environment_Poly) * s_uTotalNumberOfPolys, s_pxPolys);


    s_pxEdgeFlags = new Asura_Physics_Environment_EdgeFlags[s_uTotalNumberOfPolys];
    xStream.Read(sizeof(Asura_Physics_Environment_EdgeFlags) * s_uTotalNumberOfPolys, s_pxEdgeFlags);


    s_pxVertices = new Asura_Physics_Environment_Vertex[s_uTotalNumberOfVertices];
    for (unsigned int u = 0; u < s_uTotalNumberOfVertices; ++u)
    {
        s_pxVertices[u].ReadFromChunkStream(xStream);
    }

    s_xPolyBVH.ReadFromChunkStream(xStream);

    return true;
}






// match: 0x010EE320
void Asura_Physics_Environment_Vertex::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Vector_3 xPosition;
    xStream >> xPosition;
    m_xPosition = Asura_AVector3(xPosition);
}

#define X 0
#define Y 1
#define Z 2

#define CROSS(dest,v1,v2) \
          dest[0]=v1[1]*v2[2]-v1[2]*v2[1]; \
          dest[1]=v1[2]*v2[0]-v1[0]*v2[2]; \
          dest[2]=v1[0]*v2[1]-v1[1]*v2[0];

#define DOT(v1,v2) (v1[0]*v2[0]+v1[1]*v2[1]+v1[2]*v2[2])

#define SUB(dest,v1,v2) \
          dest[0]=v1[0]-v2[0]; \
          dest[1]=v1[1]-v2[1]; \
          dest[2]=v1[2]-v2[2];

#define FINDMINMAX(x0,x1,x2,min,max) \
  min = max = x0;   \
  if(x1<min) min=x1;\
  if(x1>max) max=x1;\
  if(x2<min) min=x2;\
  if(x2>max) max=x2;

#define AXISTEST_X01(a, b, fa, fb)			   \
	p0 = a*v0[Y] - b*v0[Z];			       	   \
	p2 = a*v2[Y] - b*v2[Z];			       	   \
        if(p0<p2) {min=p0; max=p2;} else {min=p2; max=p0;} \
	rad = fa * boxhalfsize[Y] + fb * boxhalfsize[Z];   \
	if(min>rad || max<-rad) return 0;

#define AXISTEST_X2(a, b, fa, fb)			   \
	p0 = a*v0[Y] - b*v0[Z];			           \
	p1 = a*v1[Y] - b*v1[Z];			       	   \
        if(p0<p1) {min=p0; max=p1;} else {min=p1; max=p0;} \
	rad = fa * boxhalfsize[Y] + fb * boxhalfsize[Z];   \
	if(min>rad || max<-rad) return 0;

#define AXISTEST_Y02(a, b, fa, fb)			   \
	p0 = -a*v0[X] + b*v0[Z];		      	   \
	p2 = -a*v2[X] + b*v2[Z];	       	       	   \
        if(p0<p2) {min=p0; max=p2;} else {min=p2; max=p0;} \
	rad = fa * boxhalfsize[X] + fb * boxhalfsize[Z];   \
	if(min>rad || max<-rad) return 0;

// match: 0x010EE500
int planeBoxOverlap(float normal[3], float vert[3], float maxbox[3])
{
    int q;
    float vmin[3], vmax[3], v;
    for (q = X; q <= Z; q++)
    {
        v = vert[q];
        if (normal[q] > 0.0f)
        {
            vmin[q] = -maxbox[q] - v;
            vmax[q] =  maxbox[q] - v;
        }
        else
        {
            vmin[q] =  maxbox[q] - v;
            vmax[q] = -maxbox[q] - v;
        }
    }
    if (DOT(normal, vmin) > 0.0f) return 0;
    if (DOT(normal, vmax) >= 0.0f) return 1;

    return 0;
}

#define AXISTEST_Y1(a, b, fa, fb)			   \
	p0 = -a*v0[X] + b*v0[Z];		      	   \
	p1 = -a*v1[X] + b*v1[Z];	     	       	   \
        if(p0<p1) {min=p0; max=p1;} else {min=p1; max=p0;} \
	rad = fa * boxhalfsize[X] + fb * boxhalfsize[Z];   \
	if(min>rad || max<-rad) return 0;

#define AXISTEST_Z12(a, b, fa, fb)			   \
	p1 = a*v1[X] - b*v1[Y];			           \
	p2 = a*v2[X] - b*v2[Y];			       	   \
        if(p2<p1) {min=p2; max=p1;} else {min=p1; max=p2;} \
	rad = fa * boxhalfsize[X] + fb * boxhalfsize[Y];   \
	if(min>rad || max<-rad) return 0;

#define AXISTEST_Z0(a, b, fa, fb)			   \
	p0 = a*v0[X] - b*v0[Y];				   \
	p1 = a*v1[X] - b*v1[Y];			           \
        if(p0<p1) {min=p0; max=p1;} else {min=p1; max=p0;} \
	rad = fa * boxhalfsize[X] + fb * boxhalfsize[Y];   \
	if(min>rad || max<-rad) return 0;




























// match: 0x010EE700
int triBoxOverlap(float boxcenter[3], float boxhalfsize[3], float triverts[3][3])
{
    float v0[3], v1[3], v2[3];
    float min, max, p0, p1, p2, rad, fex, fey, fez;
    float normal[3], e0[3], e1[3], e2[3];

    SUB(v0, triverts[0], boxcenter);
    SUB(v1, triverts[1], boxcenter);
    SUB(v2, triverts[2], boxcenter);

    SUB(e0, v1, v0);
    SUB(e1, v2, v1);
    SUB(e2, v0, v2);

    fex = Asura_Maths::Abs(e0[X]);
    fey = Asura_Maths::Abs(e0[Y]);
    fez = Asura_Maths::Abs(e0[Z]);
    AXISTEST_X01(e0[Z], e0[Y], fez, fey);
    AXISTEST_Y02(e0[Z], e0[X], fez, fex);
    AXISTEST_Z12(e0[Y], e0[X], fey, fex);

    fex = Asura_Maths::Abs(e1[X]);
    fey = Asura_Maths::Abs(e1[Y]);
    fez = Asura_Maths::Abs(e1[Z]);
    AXISTEST_X01(e1[Z], e1[Y], fez, fey);
    AXISTEST_Y02(e1[Z], e1[X], fez, fex);
    AXISTEST_Z0(e1[Y], e1[X], fey, fex);

    fex = Asura_Maths::Abs(e2[X]);
    fey = Asura_Maths::Abs(e2[Y]);
    fez = Asura_Maths::Abs(e2[Z]);
    AXISTEST_X2(e2[Z], e2[Y], fez, fey);
    AXISTEST_Y1(e2[Z], e2[X], fez, fex);
    AXISTEST_Z12(e2[Y], e2[X], fey, fex);

    FINDMINMAX(v0[X], v1[X], v2[X], min, max);
    if (min > boxhalfsize[X] || max < -boxhalfsize[X]) return 0;

    FINDMINMAX(v0[Y], v1[Y], v2[Y], min, max);
    if (min > boxhalfsize[Y] || max < -boxhalfsize[Y]) return 0;

    FINDMINMAX(v0[Z], v1[Z], v2[Z], min, max);
    if (min > boxhalfsize[Z] || max < -boxhalfsize[Z]) return 0;

    CROSS(normal, e0, e1);
    if (!planeBoxOverlap(normal, v0, boxhalfsize)) return 0;

    return 1;
}































// match: 0x010EF800
Asura_CacheFillFunctor::Asura_CacheFillFunctor(Asura_Physics_EnvironmentCache *pxCache) : m_pxCache(pxCache)
{
}
// match: 0x010F1850
void Asura_CacheFillFunctor::operator()(unsigned int uPolyIndex)
{
    Asura_Physics_Environment::AddPolyToCache(uPolyIndex, m_pxCache);
}






// match: 0x010EF700
void Asura_Physics_Environment::FillCache(Asura_Physics_EnvironmentCache *pxCache)
{
    if (!s_uTotalNumberOfPolys) return;

    Asura_CacheFillFunctor xCache(pxCache);
    s_xPolyBVH.TestAABB(pxCache->GetCacheBoundingBox(), xCache);
}







// match: 0x010EF850
void Asura_Physics_Environment::AddPolyToCache(const unsigned int uPolyIndex, Asura_Physics_EnvironmentCache *pxCache)
{
    ASURA_ASSERT(s_uTotalNumberOfPolys > uPolyIndex, "Code bug: invalid index");

    const Asura_Physics_Environment_Poly &xPoly = s_pxPolys[uPolyIndex];
    const unsigned short usIgnoreFlags = pxCache->GetFlagsOfPolysToIgnore();

    if (xPoly.GetPolyFlags() & usIgnoreFlags) return;
    if (Asura_MaterialResponse_System::GetCurrentPolygonFlags(xPoly.GetMaterialHash()) & usIgnoreFlags) return;

    if (pxCache->HasMatchingMaterialResponseID())
    {
        if (pxCache->GetMatchingMaterialResponseID() != xPoly.GetMaterialHash()) return;
    }

    bool bFaceAdded = false;
    unsigned int uFaceIndex = uPolyIndex << 1;

    if (DoesFaceIntersectAABB(uFaceIndex, pxCache->GetCacheBoundingBox()))
    {
        pxCache->AddFaceToCache(uFaceIndex);
        bFaceAdded = true;
    }

    if (xPoly.IsQuad())
    {
        if (DoesFaceIntersectAABB(uFaceIndex + 1, pxCache->GetCacheBoundingBox()))
        {
            pxCache->AddFaceToCache(uFaceIndex + 1);
            bFaceAdded = true;
        }
    }

    if (!bFaceAdded || pxCache->GetFacesOnly()) return;

    const Asura_Physics_Environment_EdgeFlags &xEdgeFlags = s_pxEdgeFlags[uPolyIndex];
    if (xEdgeFlags.m_ucFlags == 0) return;

    const unsigned int uVertex0Index = xPoly.GetVertexID0();
    const unsigned int uVertex1Index = xPoly.GetVertexID1();
    const unsigned int uVertex2Index = xPoly.GetVertexID2();
    const unsigned int uVertex3Index = xPoly.GetVertexID3();

    if (xEdgeFlags.m_bEdge0IsConvex)
    {
        pxCache->AddEdgeToCache(uVertex0Index, uVertex1Index);
    }
    if (xEdgeFlags.m_bEdge1IsConvex)
    {
        pxCache->AddEdgeToCache(uVertex1Index, uVertex2Index);
    }
    if (xEdgeFlags.m_bEdge2IsConvex)
    {
        if (xPoly.IsQuad())
        {
            pxCache->AddEdgeToCache(uVertex2Index, uVertex3Index);
        }
        else
        {
            pxCache->AddEdgeToCache(uVertex2Index, uVertex0Index);
        }
    }
    if (xEdgeFlags.m_bEdge3IsConvex)
    {
        pxCache->AddEdgeToCache(uVertex3Index, uVertex0Index);
    }

    if (xEdgeFlags.m_bVertex0IsConvex)
    {
        pxCache->AddVertexToCache(uVertex0Index);
    }
    if (xEdgeFlags.m_bVertex1IsConvex)
    {
        pxCache->AddVertexToCache(uVertex1Index);
    }
    if (xEdgeFlags.m_bVertex2IsConvex)
    {
        pxCache->AddVertexToCache(uVertex2Index);
    }
    if (xEdgeFlags.m_bVertex3IsConvex)
    {
        pxCache->AddVertexToCache(uVertex3Index);
    }
}






























// match: 0x010EFD90
bool Asura_Physics_Environment::DoesFaceIntersectAABB(const unsigned int uFaceID, const Asura_Bounding_Box &xTestBB)
{
    const Asura_AVector3 &xV0 = GetFaceVertex(uFaceID, 0);
    const Asura_AVector3 &xV1 = GetFaceVertex(uFaceID, 1);
    const Asura_AVector3 &xV2 = GetFaceVertex(uFaceID, 2);

    float fTriVerts[3][3];
    fTriVerts[0][0] = xV0.GetX(); fTriVerts[0][1] = xV0.GetY(); fTriVerts[0][2] = xV0.GetZ();
    fTriVerts[1][0] = xV1.GetX(); fTriVerts[1][1] = xV1.GetY(); fTriVerts[1][2] = xV1.GetZ();
    fTriVerts[2][0] = xV2.GetX(); fTriVerts[2][1] = xV2.GetY(); fTriVerts[2][2] = xV2.GetZ();

    float boxcenter[3];
    boxcenter[0] = (xTestBB.MaxX + xTestBB.MinX) * 0.5f;
    boxcenter[1] = (xTestBB.MaxY + xTestBB.MinY) * 0.5f;
    boxcenter[2] = (xTestBB.MaxZ + xTestBB.MinZ) * 0.5f;

    float boxhalfsize[3];
    boxhalfsize[0] = (xTestBB.MaxX - xTestBB.MinX) * 0.5f;
    boxhalfsize[1] = (xTestBB.MaxY - xTestBB.MinY) * 0.5f;
    boxhalfsize[2] = (xTestBB.MaxZ - xTestBB.MinZ) * 0.5f;

    return triBoxOverlap(boxcenter, boxhalfsize, fTriVerts) != 0;
}




// match: 0x010F0000
bool Asura_Physics_Environment::DoesFaceIntersectOBB(const unsigned int uFaceID, const Asura_Collision_Object &xTestObject, const Asura_Vector_3 &xObjectPosition, const Asura_Matrix_3x3 &xObjectOrientation)
{
    Asura_AVector3 xV0 = GetFaceVertex(uFaceID, 0);
    Asura_AVector3 xV1 = GetFaceVertex(uFaceID, 1);
    Asura_AVector3 xV2 = GetFaceVertex(uFaceID, 2);

    Asura_AVector3 xCentre = (xV0 + xV1 + xV2) / 3.0f;

    xV0 -= xCentre;
    xV1 -= xCentre;
    xV2 -= xCentre;

    Asura_AVector3 xPos(xObjectPosition);
    xPos -= xCentre;

    Asura_AMatrix3x3 xTransposedOri;
    xTransposedOri.FromMat3(xObjectOrientation);
    xTransposedOri.Transpose();

    xV0 = xV0 * xTransposedOri;
    xV1 = xV1 * xTransposedOri;
    xV2 = xV2 * xTransposedOri;
    xPos = xPos * xTransposedOri;

    float fTriVerts[3][3];
    fTriVerts[0][0] = xV0.GetX(); fTriVerts[0][1] = xV0.GetY(); fTriVerts[0][2] = xV0.GetZ();
    fTriVerts[1][0] = xV1.GetX(); fTriVerts[1][1] = xV1.GetY(); fTriVerts[1][2] = xV1.GetZ();
    fTriVerts[2][0] = xV2.GetX(); fTriVerts[2][1] = xV2.GetY(); fTriVerts[2][2] = xV2.GetZ();

    Asura_Bounding_Box xTestBB = xTestObject.GetBoundingBox();

    float boxcenter[3];
    boxcenter[0] = (xTestBB.MaxX + xTestBB.MinX) * 0.5f + xPos.GetX();
    boxcenter[1] = (xTestBB.MaxY + xTestBB.MinY) * 0.5f + xPos.GetY();
    boxcenter[2] = (xTestBB.MaxZ + xTestBB.MinZ) * 0.5f + xPos.GetZ();

    float boxhalfsize[3];
    boxhalfsize[0] = (xTestBB.MaxX - xTestBB.MinX) * 0.5f;
    boxhalfsize[1] = (xTestBB.MaxY - xTestBB.MinY) * 0.5f;
    boxhalfsize[2] = (xTestBB.MaxZ - xTestBB.MinZ) * 0.5f;

    return triBoxOverlap(boxcenter, boxhalfsize, fTriVerts) != 0;
}






// match: 0x010F09B0
Asura_RayTestFunctor::Asura_RayTestFunctor(const Asura_LOS_InputData *pxInputData, Asura_LOS_OutputData *pxOutputData)
{
    m_uHitPoly = 0xFFFFFFFF;
    m_pxInputData = pxInputData;
    m_pxOutputData = pxOutputData;
}
// match: 0x010F1BC0
const Asura_Vector_3 &Asura_RayTestFunctor::GetRayOrigin() const
{
    return m_pxInputData->m_xOrigin;
}
// match: 0x010F1C00
const Asura_Vector_3 &Asura_RayTestFunctor::GetRayDirection() const
{
    return m_pxInputData->m_xDirection;
}
// match: 0x010F1C40
float Asura_RayTestFunctor::GetCurrentMaxDistance() const
{
    return m_pxOutputData->m_fDistanceToIntersection;
}
// match: 0x010F1C80
void Asura_RayTestFunctor::operator()(unsigned int uIndex)
{
    Asura_Physics_Environment::TestPoly(uIndex, *this);
}
// match: 0x010F2130
void Asura_RayTestFunctor::RegisterHit(unsigned int uPolyIndex, unsigned int uFaceIndex, float fDistance)
{
    m_uHitPoly = uPolyIndex;
    m_uFaceIndex = uFaceIndex;
    m_pxOutputData->m_fDistanceToIntersection = fDistance;
}
// match: 0x010F0A10
bool Asura_RayTestFunctor::HasHitSomething() const
{
    return m_uHitPoly != 0xFFFFFFFF;
}
// match: 0x010F0A60
unsigned int Asura_RayTestFunctor::GetHitPoly() const
{
    return m_uHitPoly;
}




// match: 0x010F2190
const Asura_LOS_InputData *Asura_RayTestFunctor::GetInputData() const { return m_pxInputData; }















// match: 0x010F0B50
Asura_PenetrationRayTestFunctor::Asura_PenetrationRayTestFunctor(const Asura_LOS_InputData *pxInputData, Asura_Physics_Environment::LOSPenetrationData &xPenetrationData) : m_uHitPoly(0xFFFFFFFF), m_pxInputData(pxInputData), m_xPenetrationData(xPenetrationData) { }

// match: 0x010F24E0
const Asura_Vector_3 &Asura_PenetrationRayTestFunctor::GetRayOrigin() const
{
    return m_pxInputData->m_xOrigin;
}
// match: 0x010F2520
const Asura_Vector_3 &Asura_PenetrationRayTestFunctor::GetRayDirection() const
{
    return m_pxInputData->m_xDirection;
}
// match: 0x010F2560
float Asura_PenetrationRayTestFunctor::GetCurrentMaxDistance() const
{
    return m_pxInputData->m_fInitialMaximumRange;
}
// match: 0x010F25A0
void Asura_PenetrationRayTestFunctor::operator()(unsigned int uIndex)
{
    Asura_Physics_Environment::TestPoly(uIndex, *this);
}
// match: 0x010F2A00
void Asura_PenetrationRayTestFunctor::RegisterHit(unsigned int uPolyIndex, unsigned int uFaceIndex, float fDistance)
{
    Asura_Physics_Environment_LOSPenetrationData xLOSPenetrationData(fDistance, uFaceIndex);

    if (m_xPenetrationData.IsFull())
    {
        Asura_Physics_Environment::LOSPenetrationData::Iterator xIterator = m_xPenetrationData.GetEnd();
        xIterator.Previous();
        if (xLOSPenetrationData < xIterator.GetData())
        {
            m_xPenetrationData.Erase(xIterator);
            m_xPenetrationData.Insert(xLOSPenetrationData);
        }
    }
    else
    {
        m_xPenetrationData.Insert(xLOSPenetrationData);
    }
}

// match: 0x010F2C30
const Asura_LOS_InputData *Asura_PenetrationRayTestFunctor::GetInputData() const { return m_pxInputData; }

// match: 0x010F1CE0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
template <typename T>
void Asura_Physics_Environment::TestPoly(const unsigned int uPolyIndex, T &tFunctor)
{
    ASURA_ASSERT(s_uTotalNumberOfPolys > uPolyIndex, "Code bug: invalid index");

    const Asura_Physics_Environment_Poly &xPoly = s_pxPolys[uPolyIndex];
    const unsigned short sFlags = xPoly.GetPolyFlags() | Asura_MaterialResponse_System::GetCurrentPolygonFlags(xPoly.GetMaterialHash());
    const Asura_LOS_InputData *pxInputData = tFunctor.GetInputData();

    unsigned int uPolyFlagsToTestFor = pxInputData->m_uPolyFlagsToTestFor;
    if (uPolyFlagsToTestFor != 0xFFFFFFFF)
    {
        if (!(sFlags & uPolyFlagsToTestFor)) return;
    }
    if (sFlags & pxInputData->m_uPolyFlagsToIgnore) return;

    const unsigned int uVertex0Index = xPoly.GetVertexID0();
    const unsigned int uVertex1Index = xPoly.GetVertexID1();
    const unsigned int uVertex2Index = xPoly.GetVertexID2();

    const bool bDoubleSided = (sFlags & 1) || pxInputData->GetIncludeBackfacingTris();

    bool bFacingToward;
    float fDistance = Asura_Maths::RayIntersectsTri(Asura_AVector3(tFunctor.GetRayOrigin()), Asura_AVector3(tFunctor.GetRayDirection()), s_pxVertices[uVertex0Index].GetPosition(), s_pxVertices[uVertex1Index].GetPosition(), s_pxVertices[uVertex2Index].GetPosition(), bFacingToward);

    const float fNearDistance = 0.0f;
    const float fFarDistance = tFunctor.GetCurrentMaxDistance();

    unsigned int uFaceIndex = uPolyIndex << 1;

    if (fDistance >= fNearDistance && fDistance < fFarDistance)
    {
        if (bFacingToward || bDoubleSided)
        {
            tFunctor.RegisterHit(uPolyIndex, uFaceIndex, fDistance);
        }
        return;
    }

    if (xPoly.IsQuad())
    {
        const unsigned int uVertex3Index = xPoly.GetVertexID3();
        fDistance = Asura_Maths::RayIntersectsTri(Asura_AVector3(tFunctor.GetRayOrigin()), Asura_AVector3(tFunctor.GetRayDirection()), s_pxVertices[uVertex2Index].GetPosition(), s_pxVertices[uVertex3Index].GetPosition(), s_pxVertices[uVertex0Index].GetPosition(), bFacingToward);
        if (fDistance >= fNearDistance && fDistance < fFarDistance)
        {
            if (bFacingToward || bDoubleSided)
            {
                tFunctor.RegisterHit(uPolyIndex, uFaceIndex + 1, fDistance);
            }
        }
    }
}
























// match: 0x010F05A0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (4 temp slots circularly shifted: 12B Asura_Vector_3 temp wrapped past three 16B Asura_AVector3 temps; same relocations)
bool Asura_Physics_Environment::FindPolyInLOS(const Asura_LOS_InputData *pxInputData, Asura_LOS_OutputData *pxOutputData)
{
    if (!s_uTotalNumberOfPolys) return false;

    Asura_RayTestFunctor xRayTest(pxInputData, pxOutputData);
    s_xPolyBVH.TestRay(xRayTest);

    if (xRayTest.HasHitSomething())
    {
        const Asura_Physics_Environment_Poly &xPoly = s_pxPolys[xRayTest.GetHitPoly()];

        const unsigned int uVertex0Index = xPoly.GetVertexID0();
        const unsigned int uVertex1Index = xPoly.GetVertexID1();
        const unsigned int uVertex2Index = xPoly.GetVertexID2();

        const Asura_AVector3 &xV0 = s_pxVertices[uVertex0Index].GetPosition();
        const Asura_AVector3 &xV1 = s_pxVertices[uVertex1Index].GetPosition();
        const Asura_AVector3 &xV2 = s_pxVertices[uVertex2Index].GetPosition();

        Asura_AVector3 xNormal = (xV1 - xV0) ^ (xV2 - xV0);
        xNormal.Normalise();

        pxOutputData->m_xNormal = xNormal;

        pxOutputData->m_usPolyFlags = xPoly.GetPolyFlags() | Asura_MaterialResponse_System::GetCurrentPolygonFlags(xPoly.GetMaterialHash());

        if ((pxOutputData->m_usPolyFlags & 1) && (Asura_Vector_3(xNormal) * pxInputData->m_xDirection) > 0.0f)
        {
            pxOutputData->m_xNormal = -xNormal;
        }

        pxOutputData->m_uMaterialResponseHashID = xPoly.GetMaterialHash();

        return true;
    }

    return false;
}

















// match: 0x010F0AA0
void Asura_Physics_Environment::FindALLPolysInLOSPenetration(const Asura_LOS_InputData *pxInputData, LOSPenetrationData &xLOSPenetrationData)
{
    if (!s_uTotalNumberOfPolys) return;

    Asura_PenetrationRayTestFunctor xRayTest(pxInputData, xLOSPenetrationData);
    s_xPolyBVH.TestRay(xRayTest);
}









// match: 0x010F0BB0
bool Asura_Physics_Environment::DoesFaceIntersectAABB(const Asura_AVector3 &xV0, const Asura_AVector3 &xV1, const Asura_AVector3 &xV2, const Asura_Bounding_Box &xTestBB)
{
    float fTriVerts[3][3];
    fTriVerts[0][0] = xV0.GetX(); fTriVerts[0][1] = xV0.GetY(); fTriVerts[0][2] = xV0.GetZ();
    fTriVerts[1][0] = xV1.GetX(); fTriVerts[1][1] = xV1.GetY(); fTriVerts[1][2] = xV1.GetZ();
    fTriVerts[2][0] = xV2.GetX(); fTriVerts[2][1] = xV2.GetY(); fTriVerts[2][2] = xV2.GetZ();

    float boxcenter[3];
    boxcenter[0] = (xTestBB.MaxX + xTestBB.MinX) * 0.5f;
    boxcenter[1] = (xTestBB.MaxY + xTestBB.MinY) * 0.5f;
    boxcenter[2] = (xTestBB.MaxZ + xTestBB.MinZ) * 0.5f;

    float boxhalfsize[3];
    boxhalfsize[0] = (xTestBB.MaxX - xTestBB.MinX) * 0.5f;
    boxhalfsize[1] = (xTestBB.MaxY - xTestBB.MinY) * 0.5f;
    boxhalfsize[2] = (xTestBB.MaxZ - xTestBB.MinZ) * 0.5f;

    return triBoxOverlap(boxcenter, boxhalfsize, fTriVerts) != 0;
}


// match: 0x010F0DE0
bool Asura_Physics_Environment::DoesEdgeIntersectAABB(const Asura_AVector3 &xEdge0, const Asura_AVector3 &xEdge1, const Asura_Bounding_Box &xTestBB)
{
    Asura_AVector3 xBoxExtents, xDiff, xDir, fAWdU;
    Asura_AVector3 xBBCentre(xTestBB.CalculateCentre());

    xDir.SetX((xEdge1.GetX() - xEdge0.GetX()) * 0.5f);
    xBoxExtents.SetX(xTestBB.MaxX - xBBCentre.GetX());
    xDiff.SetX(((xEdge1.GetX() + xEdge0.GetX()) * 0.5f) - xBBCentre.GetX());
    fAWdU.SetX(Asura_Maths::Abs(xDir.GetX()));
    if (Asura_Maths::Abs(xDiff.GetX()) > xBoxExtents.GetX() + fAWdU.GetX()) return false;

    xDir.SetY((xEdge1.GetY() - xEdge0.GetY()) * 0.5f);
    xBoxExtents.SetY(xTestBB.MaxY - xBBCentre.GetY());
    xDiff.SetY(((xEdge1.GetY() + xEdge0.GetY()) * 0.5f) - xBBCentre.GetY());
    fAWdU.SetY(Asura_Maths::Abs(xDir.GetY()));
    if (Asura_Maths::Abs(xDiff.GetY()) > xBoxExtents.GetY() + fAWdU.GetY()) return false;

    xDir.SetZ((xEdge1.GetZ() - xEdge0.GetZ()) * 0.5f);
    xBoxExtents.SetZ(xTestBB.MaxZ - xBBCentre.GetZ());
    xDiff.SetZ(((xEdge1.GetZ() + xEdge0.GetZ()) * 0.5f) - xBBCentre.GetZ());
    fAWdU.SetZ(Asura_Maths::Abs(xDir.GetZ()));
    if (Asura_Maths::Abs(xDiff.GetZ()) > xBoxExtents.GetZ() + fAWdU.GetZ()) return false;

    const float f0 = xDir.GetY() * xDiff.GetZ() - xDir.GetZ() * xDiff.GetY();
    if (Asura_Maths::Abs(f0) > xBoxExtents.GetY() * fAWdU.GetZ() + xBoxExtents.GetZ() * fAWdU.GetY()) return false;

    const float f1 = xDir.GetZ() * xDiff.GetX() - xDir.GetX() * xDiff.GetZ();
    if (Asura_Maths::Abs(f1) > xBoxExtents.GetX() * fAWdU.GetZ() + xBoxExtents.GetZ() * fAWdU.GetX()) return false;

    const float f2 = xDir.GetX() * xDiff.GetY() - xDir.GetY() * xDiff.GetX();
    if (Asura_Maths::Abs(f2) > xBoxExtents.GetX() * fAWdU.GetY() + xBoxExtents.GetY() * fAWdU.GetX()) return false;

    return true;
}
