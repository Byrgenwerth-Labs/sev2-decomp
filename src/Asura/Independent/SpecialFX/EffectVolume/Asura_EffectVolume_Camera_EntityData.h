#pragma once

class Asura_Chunk_Stream;
class Asura_EffectVolume_EntityParameters;















// vtable: 0x019A39D0
class Asura_EffectVolume_Camera_EntityData {
public:
    void Update(const Asura_Vector_3 &);
    void ReduceCurrentStrength(float);
    float GetCurrentStrength();
    void SetGuid(unsigned int);
    unsigned int GetGuid();
    void SetPriority(unsigned int);
    bool ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
    bool IsKeepingAlive();
    static int CompareEntityDataPriority(Asura_EffectVolume_Camera_EntityData *const &, Asura_EffectVolume_Camera_EntityData *const &);
    Asura_EffectVolume_Camera_EntityData();
    virtual ~Asura_EffectVolume_Camera_EntityData();

protected:
    void UpdateCurrentStrength(bool, bool, const Asura_EffectVolume_EntityParameters *, const Asura_Vector_3 &);

private:
    unsigned int m_uGuid;
    unsigned int m_uPriority;
    float m_fCurrentStrength;
    bool m_bKeepAlive;
    static const unsigned int s_uChunkVersion;
};
