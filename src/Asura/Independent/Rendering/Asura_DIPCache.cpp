#include "Rendering/Asura_DIPCache.h"
































// match: 0x0114AA10
Asura_DIPCache::Asura_DIPCache()
    : m_pfnCallback(NULL), m_uCallbackData(0)
{
    m_uBufferMaxCount = 0;
    m_uBufferUsedCount = 0;
}

// match: 0x0114AA80
Asura_DIPCache::Asura_DIPCache(const Render_Callback pfnCallback, const unsigned int uCallbackData)
    : m_pfnCallback(pfnCallback), m_uCallbackData(uCallbackData)
{
    m_uBufferMaxCount = 0;
    m_uBufferUsedCount = 0;
}
// match: 0x0114AAF0
bool Asura_DIPCache::SetCallback(const Render_Callback pfnCallback, const unsigned int uCallbackData)
{
    m_pfnCallback = pfnCallback;
    m_uCallbackData = uCallbackData;
    return true;
}
// match: 0x0114AB40
bool Asura_DIPCache::AddBufferPointers(Asura_DIPCache_Batch *pxBuffers, Asura_DIPCache_Batch **ppxBuffers, const unsigned int uBufferSize)
{
    m_pxBufferStart = NULL;
    m_pxBatchBuffers = pxBuffers;
    m_ppxBatchBuffers = ppxBuffers;
    m_uBufferMaxCount = uBufferSize;

    return true;
}
// match: 0x0114ABB0
void Asura_DIPCache::Clear()
{
    m_uBufferUsedCount = 0;
    m_pxBufferStart = NULL;
}
// match: 0x0114AC00
Asura_DIPCache_Batch *Asura_DIPCache::GetNextBatch()
{
    if (m_uBufferMaxCount <= m_uBufferUsedCount) {

        ASURA_ASSERTF(false, "DIP Cache Buffer is not big enough. Present size of %d Batches", m_uBufferMaxCount);
        return NULL;
    }

    Asura_DIPCache_Batch *pxBatch = &m_pxBatchBuffers[m_uBufferUsedCount];
    m_uBufferUsedCount++;
    return pxBatch;
}
// match: 0x0114AD10
// stop: MATCH? the two block-local ucIgnore statics share a name in .bss and cannot be resolved individually.
bool Asura_DIPCache::AddDIP(const Asura_DIPCache_DIPData &xData)
{
    if (xData.m_uIndexBufferStop == xData.m_uIndexBufferStart) {

        return true;
    }
    Asura_DIPCache_Batch **ppxBatchInsert = &m_pxBufferStart;

    while (*ppxBatchInsert) {

        bool bFound = false;
        Asura_DIPCache_Batch &xBatch = **ppxBatchInsert;


        if (xData.m_uVertexBufferOffset < xBatch.m_xData.m_uVertexBufferOffset) {

            ppxBatchInsert = &xBatch.m_pxLower;
            continue;
        }
        if (xData.m_uIndexBufferStop < xBatch.m_xData.m_uIndexBufferStart) {

            ppxBatchInsert = &xBatch.m_pxLower;
            continue;
        }


        if (xBatch.m_xData.m_uVertexBufferOffset < xData.m_uVertexBufferOffset) {

            ppxBatchInsert = &xBatch.m_pxHigher;
            continue;
        }
        if (xBatch.m_xData.m_uIndexBufferStop < xData.m_uIndexBufferStart) {

            ppxBatchInsert = &xBatch.m_pxHigher;
            continue;
        }

        if (xBatch.m_xData.m_uIndexBufferStart == xData.m_uIndexBufferStop) {

            xBatch.m_xData.m_uIndexBufferStart = xData.m_uIndexBufferStart;
            bFound = true;

        } else {

            if (xData.m_uIndexBufferStart == xBatch.m_xData.m_uIndexBufferStop) {

                xBatch.m_xData.m_uIndexBufferStop = xData.m_uIndexBufferStop;
                bFound = true;
            }
        }

        if (bFound == true) {

            ASURA_ASSERT(xBatch.m_xData.m_uVertexBufferOffset == xData.m_uVertexBufferOffset, "Cannot merge these to Batches as the offsets are different");

            xBatch.m_xData.m_uVertexBufferStart = Asura_Maths::Min(xBatch.m_xData.m_uVertexBufferStart, xData.m_uVertexBufferStart);
            xBatch.m_xData.m_uVertexBufferStop = Asura_Maths::Max(xBatch.m_xData.m_uVertexBufferStop, xData.m_uVertexBufferStop);
            return true;
        }

        ASURA_ASSERT(false, "Asura_DIPCache overlapping draws, this is not supported");
        return false;
    }

    {
        Asura_DIPCache_Batch *pxBatch = GetNextBatch();
        if (!pxBatch) {

            return false;
        }

        pxBatch->m_xData = xData;
        pxBatch->m_pxLower = NULL;
        pxBatch->m_pxHigher = NULL;

        *ppxBatchInsert = pxBatch;
    }
    return true;
}
// match: 0x0114B000
// stop: MATCH? the three block-local ucIgnore statics share a name in .bss and cannot be resolved individually.
bool Asura_DIPCache::Render()
{
    ASURA_ASSERT(NULL != this->m_pfnCallback, "The callback function pointer is not setup");

    Asura_DIPCache_DIPData xDIPData;

    xDIPData.m_uIndexBufferStart = 0;
    xDIPData.m_uIndexBufferStop = 0;
    xDIPData.m_uVertexBufferOffset = 0;
    xDIPData.m_uVertexBufferStart = 0;
    xDIPData.m_uVertexBufferStop = 0;

    unsigned int uBufferSize = 1;
    m_ppxBatchBuffers[0] = m_pxBufferStart;

    while (uBufferSize > 0) {

        const unsigned int uBufferIndex = uBufferSize - 1;
        Asura_DIPCache_Batch *pxBatch = m_ppxBatchBuffers[uBufferIndex];

        if (!pxBatch) {

            --uBufferSize;
            continue;
        }

        if (pxBatch->m_pxLower) {

            ASURA_ASSERT(uBufferSize < this->m_uBufferMaxCount, "DIPCache has over flown");
            m_ppxBatchBuffers[uBufferSize] = pxBatch->m_pxLower;
            pxBatch->m_pxLower = NULL;
            ++uBufferSize;
            continue;
        }

        bool bExtend = false;

        if (xDIPData.m_uVertexBufferOffset == pxBatch->m_xData.m_uVertexBufferOffset) {

            if (xDIPData.m_uIndexBufferStop == pxBatch->m_xData.m_uIndexBufferStart) {

                xDIPData.m_uIndexBufferStop = pxBatch->m_xData.m_uIndexBufferStop;
                bExtend = true;

            } else {

                if (pxBatch->m_xData.m_uIndexBufferStop == xDIPData.m_uIndexBufferStart) {

                    xDIPData.m_uIndexBufferStart = pxBatch->m_xData.m_uIndexBufferStart;
                    bExtend = true;
                }
            }
        }
        if (bExtend == true) {

            xDIPData.m_uVertexBufferStart = Asura_Maths::Min(xDIPData.m_uVertexBufferStart, pxBatch->m_xData.m_uVertexBufferStart);
            xDIPData.m_uVertexBufferStop = Asura_Maths::Max(xDIPData.m_uVertexBufferStop, pxBatch->m_xData.m_uVertexBufferStop);

        } else {

            if (xDIPData.m_uIndexBufferStart != xDIPData.m_uIndexBufferStop) {

                m_pfnCallback(xDIPData, m_uCallbackData);
            }
            xDIPData = pxBatch->m_xData;
        }

        --uBufferSize;

        if (pxBatch->m_pxHigher) {

            ASURA_ASSERT(uBufferSize < this->m_uBufferMaxCount, "DIPCache has over flown");
            m_ppxBatchBuffers[uBufferSize] = pxBatch->m_pxHigher;
            pxBatch->m_pxHigher = NULL;
            ++uBufferSize;
            continue;
        }
    }

    if (xDIPData.m_uIndexBufferStart != xDIPData.m_uIndexBufferStop) {

        m_pfnCallback(xDIPData, m_uCallbackData);
    }

    return true;
}
// match: 0x0114B3E0
bool Asura_DIPCache::IsEmpty() const
{
    return !m_pxBufferStart || m_pxBufferStart->m_xData.m_uIndexBufferStart == m_pxBufferStart->m_xData.m_uIndexBufferStop;
}
