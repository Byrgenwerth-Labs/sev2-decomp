#include "SpecialFX/Pfx/Asura_PFX_RenderQueue.h"
#include "SpecialFX/Pfx/Asura_PFX_Source.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_Atomic.h"
#include "Core/Asura_SortAndSearch.h"

// data: 0x01BEE707
static bool g_bTextureSort = false;
















// match: 0x011FA6F0
// Asura_PFX_RenderQueue::Asura_PFX_RenderQueue
Asura_PFX_RenderQueue::Asura_PFX_RenderQueue(const unsigned int uMaxEntries)
    : m_pxEntries(NULL)
    , m_uMaxEntries(uMaxEntries)
    , m_uNumEntries(0)
{
    m_pxEntries = new Asura_PFX_RenderQueue_Entry[uMaxEntries];
}
// match: 0x011FA860
// Asura_PFX_RenderQueue::~Asura_PFX_RenderQueue
Asura_PFX_RenderQueue::~Asura_PFX_RenderQueue()
{ delete[] m_pxEntries; }
// match: 0x011FA8D0
// Asura_PFX_RenderQueue::AddToQueue
void Asura_PFX_RenderQueue::AddToQueue(Asura_PFX_Source *pxSource, unsigned int uSourceIndex)
{
    const unsigned int uEntry = Asura_Atomic::Increment(m_uNumEntries) - 1;
    if (uEntry >= m_uMaxEntries)
    {
        ASURA_ASSERT(0, "Too many PFX sources this frame");
        return;
    }
    ASURA_ASSERT(pxSource, "Null source passed to Asura_PFX_RenderQueue::AddToQueue");
    if (pxSource == NULL)
    {
        return;
    }

    const unsigned int uSortKey = pxSource->GetRenderSortKey(uSourceIndex);
    Asura_PFX_RenderQueue_Entry &xEntry = m_pxEntries[uEntry];
    xEntry.m_pxSource = pxSource;
    xEntry.m_uSortKey = uSortKey;
}

// match: 0x011FAA60
// Asura_PFX_RenderQueue::Render
void Asura_PFX_RenderQueue::Render()
{
    if (m_uNumEntries == 0)
    {
        return;
    }

    m_uNumEntries = Asura_Maths::Min<unsigned int>(m_uNumEntries, m_uMaxEntries);
    Asura_SortAndSearch::Quicksort<Asura_PFX_RenderQueue_Entry>(m_pxEntries, m_uNumEntries, CompareEntries);

    unsigned int uFirstNonHeatHaze = 0;
    while (uFirstNonHeatHaze < m_uNumEntries)
    {
        const unsigned int uSortKey = m_pxEntries[uFirstNonHeatHaze].m_uSortKey;
        if ((uSortKey & 0x0C000000) != 0x0C000000)
        {
            break;
        }
        ++uFirstNonHeatHaze;
    }

    RenderInternal(uFirstNonHeatHaze);
    m_uNumEntries = uFirstNonHeatHaze;
}

// match: 0x011FAB60
// Asura_PFX_RenderQueue::RenderHeatHaze
void Asura_PFX_RenderQueue::RenderHeatHaze()
{
    RenderInternal(0);
    m_uNumEntries = 0;
}
// match: 0x011FABC0
// Asura_PFX_RenderQueue::RenderInternal
void Asura_PFX_RenderQueue::RenderInternal(const unsigned int uFirstSource)
{

    for (unsigned int u = uFirstSource; u < m_uNumEntries; ++u)
    {
        Asura_PFX_Source *pxSource = m_pxEntries[u].m_pxSource;
        ASURA_ASSERT(pxSource, "Missing source after sort");
        if (pxSource != NULL)
        {
            pxSource->Render();
        }
    }
}

// match: 0x011FACD0
// Asura_PFX_RenderQueue::CalculateSortKey
unsigned int Asura_PFX_RenderQueue::CalculateSortKey(const Asura_Vector_3 &xPos, ASURA_TRANSLUCENCY_MODE eTranslucency, const int iTextureHandle, const bool bRenderEarly, unsigned int uSourceIndex)
{
    unsigned int uHighBits = 0;
    if (eTranslucency == ASURA_TRANSLUCENCY_SPECIAL_HEATHAZE)
    {
        uHighBits = 0x0C000000;
    }
    if (eTranslucency == ASURA_TRANSLUCENCY_OFF)
    {
        uHighBits = 0x08000000;
    }
    else if (bRenderEarly)
    {
        uHighBits = 0x04000000;
    }

    const Asura_CameraData &xCameraData = Asura_Camera::GetCameraData(0);
    Asura_Vector_3 xDelta = xCameraData.m_xPosition - xPos;
    const float fDistance = xDelta.Magnitude();
    const float fMaximumDist = 10000.0f;
    const float fProportion = Asura_Maths::ClampToRange<float>(fDistance, 0.0f, fMaximumDist) * (1.0f / fMaximumDist);

    if (g_bTextureSort)
    {
        const int iTexture = iTextureHandle & 0x3FFF;
        const unsigned int uMaxDist = 0xFFFF;
        const unsigned int uDist = static_cast<unsigned int>(static_cast<float>(uMaxDist) * fProportion);
        return (iTexture << 16) | uHighBits | uDist;
    }
    else
    {
        const unsigned int uMaxDist = 0x3FFFFF;
        const unsigned int uDist = static_cast<unsigned int>(static_cast<float>(uMaxDist) * fProportion);
        return (uDist << 8) | uHighBits | (0xFF - uSourceIndex);
    }
}

// match: 0x011FAF40
// Asura_PFX_RenderQueue::CompareEntries
int Asura_PFX_RenderQueue::CompareEntries(const void *pData1, const void *pData2)
{
    const Asura_PFX_RenderQueue_Entry *pxEntry1 = static_cast<const Asura_PFX_RenderQueue_Entry *>(pData1);
    const Asura_PFX_RenderQueue_Entry *pxEntry2 = static_cast<const Asura_PFX_RenderQueue_Entry *>(pData2);
    const unsigned int uKey1 = pxEntry1->m_uSortKey;
    const unsigned int uKey2 = pxEntry2->m_uSortKey;
    const int iDiff = uKey2 - uKey1;
    return iDiff != 0 ? iDiff : reinterpret_cast<int>(pxEntry1->m_pxSource) - reinterpret_cast<int>(pxEntry2->m_pxSource); // RULE-EXCEPTION: R4, original tie-breaks equal sort keys by raw pointer difference
}
