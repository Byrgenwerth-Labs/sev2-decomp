#include "Physics/Asura_Physics_EnvironmentCache.h"
#include "Physics/Asura_Physics_Environment.h"
#include "Core/Asura_Mempool.h"

// data: 0x01BD155C
unsigned int Asura_Physics_EnvironmentCache::s_uNumberOfCacheUpdates = 0;











// data: 0x01BD1564
static Asura_ResizingMempool g_xFacePool(32, sizeof(Asura_Physics_EnvironmentCache_Face), __FILE__, __LINE__);
static Asura_ResizingMempool g_xEdgePool(32, sizeof(Asura_Physics_EnvironmentCache_Edge), __FILE__, __LINE__); // data: 0x01BD1598
static Asura_ResizingMempool g_xVertexPool(32, sizeof(Asura_Physics_EnvironmentCache_Vertex), __FILE__, __LINE__); // data: 0x01BD15CC

// match: 0x010F38B0
// Asura_Physics_EnvironmentCache_Face::Create
Asura_Physics_EnvironmentCache_Face *Asura_Physics_EnvironmentCache_Face::Create() { return static_cast<Asura_Physics_EnvironmentCache_Face *>(g_xFacePool.Allocate()); }

// match: 0x010F3900
// Asura_Physics_EnvironmentCache_Face::Destroy
void Asura_Physics_EnvironmentCache_Face::Destroy(Asura_Physics_EnvironmentCache_Face *pxFace) { g_xFacePool.Deallocate(pxFace); }

// match: 0x010F3950
// Asura_Physics_EnvironmentCache_Edge::Create
Asura_Physics_EnvironmentCache_Edge *Asura_Physics_EnvironmentCache_Edge::Create() { return static_cast<Asura_Physics_EnvironmentCache_Edge *>(g_xEdgePool.Allocate()); }

// match: 0x010F39A0
// Asura_Physics_EnvironmentCache_Edge::Destroy
void Asura_Physics_EnvironmentCache_Edge::Destroy(Asura_Physics_EnvironmentCache_Edge *pxEdge) { g_xEdgePool.Deallocate(pxEdge); }

// match: 0x010F39F0
// Asura_Physics_EnvironmentCache_Vertex::Create
Asura_Physics_EnvironmentCache_Vertex *Asura_Physics_EnvironmentCache_Vertex::Create() { return static_cast<Asura_Physics_EnvironmentCache_Vertex *>(g_xVertexPool.Allocate()); }

// match: 0x010F3A40
// Asura_Physics_EnvironmentCache_Vertex::Destroy
void Asura_Physics_EnvironmentCache_Vertex::Destroy(Asura_Physics_EnvironmentCache_Vertex *pxVertex) { g_xVertexPool.Deallocate(pxVertex); }







// match: 0x010F3A90
// Asura_Physics_EnvironmentCache::Update
void Asura_Physics_EnvironmentCache::Update(const Asura_Bounding_Box &xObjectBB, const float fBBExpansionMargin)
{
    if (m_xCacheBoundingBox.Contains(xObjectBB))
        return;

    Asura_Vector_3 xExtents = xObjectBB.CalculateExtents();
    const float fMaxDimension = Asura_Maths::Max<float>(Asura_Maths::Max<float>(xExtents.GetX(), xExtents.GetY()), xExtents.GetZ());
    if (fMaxDimension > 257.0f || xExtents.AnyComponentIsNaN())
    {


        ASURA_ASSERTF(false, "Asura_Physics_EnvironmentCache::Update: Very large AABB being used (max length %.02f metres).", Asura_Maths::FtoD(fMaxDimension));
        return;
    }

    m_xCacheBoundingBox = xObjectBB;
    if (fBBExpansionMargin > 0.0f)
    {
        m_xCacheBoundingBox.Grow(fBBExpansionMargin);
    }

    PruneCache();
    Asura_Physics_Environment::FillCache(this);
    ++s_uNumberOfCacheUpdates;
}

// match: 0x010F3DA0
// Asura_Physics_EnvironmentCache::Update
void Asura_Physics_EnvironmentCache::Update(const Asura_Bounding_Box &xObjectBB, const float fDisp, const Asura_AVector3 &xDirection)
{
    if (m_xCacheBoundingBox.Contains(xObjectBB))
    {
        return;
    }

    Asura_Bounding_Box xProjectedBB = xObjectBB;
    m_xCacheBoundingBox = xProjectedBB;
    m_xCacheBoundingBox.Grow(0.1f);

    const float fProjectionDistance = Asura_Maths::Min<float>(fDisp * 10.0f, 0.5f);
    Asura_AVector3 xDisp = xDirection * fProjectionDistance;

    const float fVelX = xDirection.GetX();
    if (fVelX > 0.0f)
    {
        m_xCacheBoundingBox.MaxX += xDisp.GetX();
    }
    else if (fVelX < 0.0f)
    {
        m_xCacheBoundingBox.MinX += xDisp.GetX();
    }

    const float fVelY = xDirection.GetY();
    if (fVelY > 0.0f)
    {
        m_xCacheBoundingBox.MaxY += xDisp.GetY();
    }
    else if (fVelY < 0.0f)
    {
        m_xCacheBoundingBox.MinY += xDisp.GetY();
    }

    const float fVelZ = xDirection.GetZ();
    if (fVelZ > 0.0f)
    {
        m_xCacheBoundingBox.MaxZ += xDisp.GetZ();
    }
    else if (fVelZ < 0.0f)
    {
        m_xCacheBoundingBox.MinZ += xDisp.GetZ();
    }

    PruneCache();
    Asura_Physics_Environment::FillCache(this);
    ++s_uNumberOfCacheUpdates;
}

// match: 0x010F40A0
// Asura_Physics_EnvironmentCache::Flush
void Asura_Physics_EnvironmentCache::Flush()
{
    Asura_Physics_EnvironmentCache_Face *pxCacheFace = m_pxFaceList;
    while (pxCacheFace != NULL)
    {
        Asura_Physics_EnvironmentCache_Face *pxNext = pxCacheFace->m_pxNext;
        Asura_Physics_EnvironmentCache_Face::Destroy(pxCacheFace);
        pxCacheFace = pxNext;
    }

    Asura_Physics_EnvironmentCache_Edge *pxCacheEdge = m_pxEdgeList;
    while (pxCacheEdge != NULL)
    {
        Asura_Physics_EnvironmentCache_Edge *pxNext = pxCacheEdge->m_pxNext;
        Asura_Physics_EnvironmentCache_Edge::Destroy(pxCacheEdge);
        pxCacheEdge = pxNext;
    }

    Asura_Physics_EnvironmentCache_Vertex *pxCacheVertex = m_pxVertexList;
    while (pxCacheVertex != NULL)
    {
        Asura_Physics_EnvironmentCache_Vertex *pxNext = pxCacheVertex->m_pxNext;
        Asura_Physics_EnvironmentCache_Vertex::Destroy(pxCacheVertex);
        pxCacheVertex = pxNext;
    }

    m_pxFaceList = NULL;
    m_pxEdgeList = NULL;
    m_pxVertexList = NULL;
    m_xCacheBoundingBox.Reset();
}

// match: 0x010F41C0
// Asura_Physics_EnvironmentCache::Reset
void Asura_Physics_EnvironmentCache::Reset()
{
    Flush();
    m_uMatchingMaterialResponseID = 0;
    m_bFacesOnly = 0;
    m_usFlagsOfPolysToIgnore = 4;
}

// match: 0x010F4250
// Asura_Physics_EnvironmentCache::AddFaceToCache
void Asura_Physics_EnvironmentCache::AddFaceToCache(unsigned int uFaceID)
{
    Asura_Physics_EnvironmentCache_Face *pxCacheFace = m_pxFaceList;
    while (pxCacheFace != NULL)
    {
        if (pxCacheFace->m_uFaceID == uFaceID)
        {
            return;
        }
        pxCacheFace = pxCacheFace->m_pxNext;
    }

    Asura_Physics_EnvironmentCache_Face *pxNewCacheFace = Asura_Physics_EnvironmentCache_Face::Create();
    if (pxNewCacheFace != NULL)
    {
        pxNewCacheFace->m_uFaceID = uFaceID;
        pxNewCacheFace->m_pxNext = m_pxFaceList;
        pxNewCacheFace->m_pxContact = NULL;
        pxNewCacheFace->m_uLastSeparationPlane = 0;
        m_pxFaceList = pxNewCacheFace;
    }
}

// match: 0x010F4320
// Asura_Physics_EnvironmentCache::AddEdgeToCache
void Asura_Physics_EnvironmentCache::AddEdgeToCache(unsigned int uVertex0Index, unsigned int uVertex1Index)
{
    Asura_Physics_EnvironmentCache_Edge *pxCacheEdge = m_pxEdgeList;
    const Asura_AVector3 &xEdge0 = Asura_Physics_Environment::GetVertex(uVertex0Index);
    const Asura_AVector3 &xEdge1 = Asura_Physics_Environment::GetVertex(uVertex1Index);
    if (!Asura_Physics_Environment::DoesEdgeIntersectAABB(xEdge0, xEdge1, m_xCacheBoundingBox))
    {
        return;
    }

    while (pxCacheEdge != NULL)
    {
        if (pxCacheEdge->m_uEdgeVertex0ID == uVertex0Index && pxCacheEdge->m_uEdgeVertex1ID == uVertex1Index)
        {
            return;
        }
        if (pxCacheEdge->m_uEdgeVertex0ID == uVertex1Index && pxCacheEdge->m_uEdgeVertex1ID == uVertex0Index)
        {
            return;
        }
        pxCacheEdge = pxCacheEdge->m_pxNext;
    }

    Asura_Physics_EnvironmentCache_Edge *pxNewCacheEdge = Asura_Physics_EnvironmentCache_Edge::Create();
    if (pxNewCacheEdge != NULL)
    {
        pxNewCacheEdge->m_uEdgeVertex0ID = uVertex0Index;
        pxNewCacheEdge->m_uEdgeVertex1ID = uVertex1Index;
        pxNewCacheEdge->m_pxContact = NULL;
        pxNewCacheEdge->m_pxNext = m_pxEdgeList;
        m_pxEdgeList = pxNewCacheEdge;
    }
}

// match: 0x010F4460
// Asura_Physics_EnvironmentCache::AddVertexToCache
void Asura_Physics_EnvironmentCache::AddVertexToCache(unsigned int uVertexID)
{
    Asura_Physics_EnvironmentCache_Vertex *pxCacheVertex = m_pxVertexList;
    while (pxCacheVertex != NULL)
    {
        if (pxCacheVertex->m_uVertexID == uVertexID)
        {
            return;
        }
        pxCacheVertex = pxCacheVertex->m_pxNext;
    }

    Asura_Physics_EnvironmentCache_Vertex *pxNewCacheVertex = Asura_Physics_EnvironmentCache_Vertex::Create();
    if (pxNewCacheVertex != NULL)
    {
        pxNewCacheVertex->m_uVertexID = uVertexID;
        pxNewCacheVertex->m_pxContact = NULL;
        pxNewCacheVertex->m_pxNext = m_pxVertexList;
        m_pxVertexList = pxNewCacheVertex;
    }
}

// match: 0x010F4520
// Asura_Physics_EnvironmentCache::PruneCache
void Asura_Physics_EnvironmentCache::PruneCache()
{
    Asura_Physics_EnvironmentCache_Face **ppxCacheFace = &m_pxFaceList;
    while (*ppxCacheFace != NULL)
    {
        Asura_Physics_EnvironmentCache_Face *pxCacheFace = *ppxCacheFace;
        if (pxCacheFace->m_pxContact == NULL)
        {
            *ppxCacheFace = pxCacheFace->m_pxNext;
            Asura_Physics_EnvironmentCache_Face::Destroy(pxCacheFace);
        }
        else
        {
            ppxCacheFace = &pxCacheFace->m_pxNext;
        }
    }

    Asura_Physics_EnvironmentCache_Edge **ppxCacheEdge = &m_pxEdgeList;
    while (*ppxCacheEdge != NULL)
    {
        Asura_Physics_EnvironmentCache_Edge *pxCacheEdge = *ppxCacheEdge;
        if (pxCacheEdge->m_pxContact == NULL)
        {
            *ppxCacheEdge = pxCacheEdge->m_pxNext;
            Asura_Physics_EnvironmentCache_Edge::Destroy(pxCacheEdge);
        }
        else
        {
            ppxCacheEdge = &pxCacheEdge->m_pxNext;
        }
    }

    Asura_Physics_EnvironmentCache_Vertex **ppxCacheVertex = &m_pxVertexList;
    while (*ppxCacheVertex != NULL)
    {
        Asura_Physics_EnvironmentCache_Vertex *pxCacheVertex = *ppxCacheVertex;
        if (pxCacheVertex->m_pxContact == NULL)
        {
            *ppxCacheVertex = pxCacheVertex->m_pxNext;
            Asura_Physics_EnvironmentCache_Vertex::Destroy(pxCacheVertex);
        }
        else
        {
            ppxCacheVertex = &pxCacheVertex->m_pxNext;
        }
    }
}
