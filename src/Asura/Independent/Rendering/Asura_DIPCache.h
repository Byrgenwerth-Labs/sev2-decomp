#pragma once

class Asura_DIPCache_DIPData {
public:
    void Set(const unsigned int, const unsigned int, const unsigned int, const unsigned int, const unsigned int);
    unsigned int GetIndexBufferStart() const;
    unsigned int GetIndexBufferStop() const;
    unsigned int GetVertexBufferStart() const;
    unsigned int GetVertexBufferStop() const;
    unsigned int GetVertexBufferOffset() const;
private:
    friend class Asura_DIPCache;

    unsigned int m_uVertexBufferOffset;
    unsigned int m_uVertexBufferStart;
    unsigned int m_uVertexBufferStop;
    unsigned int m_uIndexBufferStart;
    unsigned int m_uIndexBufferStop;
};

class Asura_DIPCache_Batch {
public:
    Asura_DIPCache_Batch *m_pxLower;
    Asura_DIPCache_Batch *m_pxHigher;
    Asura_DIPCache_DIPData m_xData;
};

class Asura_DIPCache {
public:
    typedef bool (__cdecl *Render_Callback)(const Asura_DIPCache_DIPData &, const unsigned int);
protected:
    Asura_DIPCache(const Render_Callback, const unsigned int);
    Asura_DIPCache();
    bool AddBufferPointers(Asura_DIPCache_Batch *, Asura_DIPCache_Batch **, const unsigned int);
public:
    void Clear();
    bool AddDIP(const Asura_DIPCache_DIPData &);
    bool Render();
    bool SetCallback(const Render_Callback, const unsigned int);
    bool IsEmpty() const;
private:
    Asura_DIPCache_Batch *GetNextBatch();
    unsigned int m_uBufferMaxCount;
    unsigned int m_uBufferUsedCount;
    Asura_DIPCache_Batch *m_pxBufferStart;
    Asura_DIPCache_Batch *m_pxBatchBuffers;
    Asura_DIPCache_Batch **m_ppxBatchBuffers;
    Render_Callback m_pfnCallback;
    unsigned int m_uCallbackData;
};
