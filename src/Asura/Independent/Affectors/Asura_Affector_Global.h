#pragma once

class Asura_Chunk_Stream;

class Asura_Affector_Global {
public:
    void Reset();
    void ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
    Asura_Affector_Global &operator=(const Asura_Affector_Global &);

    void SetAsActive(const bool bActive);
    bool IsActive() const;
    void SetStrength(const float);
    float GetStrength() const;
    void SetResponseScale(const float);
    float GetResponseScale() const;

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
