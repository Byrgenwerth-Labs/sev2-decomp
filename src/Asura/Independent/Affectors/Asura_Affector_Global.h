#pragma once

class Asura_Chunk_Stream;

class Asura_Affector_Global {
public:
    // match: 0x00B37EB0
    void Reset()
    {
        m_uFlags = 0;
        m_bActive = 1;
        m_fStrength = 1.0f;
        m_fResponseScale = 1.0f;
    }
    void ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
    Asura_Affector_Global &operator=(const Asura_Affector_Global &);
    // match: 0x00DAB460
    void SetAsActive(const bool bActive) { m_bActive = bActive; }
    // match: 0x00B377C0
    bool IsActive() const { return m_bActive; }
    void SetStrength(const float);
    // match: 0x00B37800
    float GetStrength() const { return m_fStrength; }
    void SetResponseScale(const float);
    // match: 0x00B37840
    float GetResponseScale() const { return m_fResponseScale; }

protected:
    union {
        unsigned int m_uFlags;
        struct {
            unsigned int m_bActive : 1;
        };
    };
    float m_fStrength;
    float m_fResponseScale;
};
