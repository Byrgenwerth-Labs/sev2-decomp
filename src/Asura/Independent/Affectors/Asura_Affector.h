#pragma once

class Asura_Chunk_Stream;

class Asura_Affector {
public:
    // match: 0x00B37C70
    void Reset()
    {
        m_uFlags = 0;
        m_bActive = 1;
        m_fRange = 1.0f;
        m_fStrength = 1.0f;
        m_xPosition.Zero();
    }
    void ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
    void SetAsActive(const bool bFlag);
    // match: 0x00B37780
    bool IsActive() const { return m_bActive; }
    void SetPosition(const Asura_Vector_3 &);
    // match: 0x00B38500
    const Asura_Vector_3 GetPosition() const { return Asura_Vector_3(m_xPosition); }
    const Asura_AVector3 &GetPositionA() const;
    void SetRange(const float);
    // match: 0x00B38560
    float GetRange() const { return m_fRange; }
    void SetStrength(const float);
    float GetStrength() const;
    void SetFlags(const unsigned int);
    unsigned int GetFlags() const;
    Asura_Affector &operator=(const Asura_Affector &);

private:
    Asura_AVector3 m_xPosition;
    float m_fRange;
    float m_fStrength;
    union {
        unsigned int m_uFlags;
        struct {
            unsigned int m_bActive : 1;
        };
    };
};

// match: 0x00DAA2F0
inline void Asura_Affector::SetAsActive(const bool bFlag)
{
    m_bActive = bFlag;
}
