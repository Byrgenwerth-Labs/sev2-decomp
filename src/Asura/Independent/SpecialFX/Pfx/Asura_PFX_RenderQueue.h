#pragma once

#include "Rendering/Asura_RenderStates.h"

class Asura_PFX_Source;
class Asura_Vector_3;

// pdbx: 0x1C29A, 8 bytes
struct Asura_PFX_RenderQueue_Entry {
    // match: 0x011FA810
    // Asura_PFX_RenderQueue_Entry::Asura_PFX_RenderQueue_Entry
    Asura_PFX_RenderQueue_Entry()
        : m_pxSource(NULL), m_uSortKey(0)
    {}
    /* 0x0000 */ Asura_PFX_Source *m_pxSource;
    /* 0x0004 */ unsigned int m_uSortKey;
};

// pdbx: 0x1C2AA, 12 bytes
class Asura_PFX_RenderQueue {
public:
    Asura_PFX_RenderQueue(const unsigned int uMaxEntries);
    ~Asura_PFX_RenderQueue();
    void AddToQueue(Asura_PFX_Source *pxSource, unsigned int uSourceIndex);
    void Render();
    void RenderHeatHaze();
    bool IsEmpty() const;
    bool IsFull() const;
    void Clear();
    static unsigned int CalculateSortKey(const Asura_Vector_3 &xPos, ASURA_TRANSLUCENCY_MODE eTranslucency, const int iTextureHandle, const bool bRenderEarly, unsigned int uSourceIndex);
private:
    void RenderInternal(const unsigned int uFirstSource);
    static int CompareEntries(const void *pData1, const void *pData2);
    /* 0x0000 */ Asura_PFX_RenderQueue_Entry *m_pxEntries;
    /* 0x0004 */ unsigned int m_uMaxEntries;
    /* 0x0008 */ unsigned int m_uNumEntries;
};



// match: 0x01203220
inline bool Asura_PFX_RenderQueue::IsEmpty() const { return m_uNumEntries == 0u; }
// match: 0x012028E0
inline bool Asura_PFX_RenderQueue::IsFull() const { return m_uNumEntries >= m_uMaxEntries; }
// match: 0x01202930
inline void Asura_PFX_RenderQueue::Clear() { m_uNumEntries = 0u; }
