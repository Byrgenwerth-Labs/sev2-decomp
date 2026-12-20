#pragma once

class Asura_Chunk_Stream;

class Asura_Affector {
public:
    void Reset();
    void ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
    void SetAsActive(const bool bFlag);
    bool IsActive() const;
    void SetPosition(const Asura_Vector_3 &);
    const Asura_Vector_3 GetPosition() const;
    const Asura_AVector3 &GetPositionA() const;
    void SetRange(const float);
    float GetRange() const;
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
