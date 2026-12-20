#pragma once

class Asura_Chunk_Stream;
class Asura_EffectVolume_EntityParameters;















// vtable: 0x019A39D0
class Asura_EffectVolume_Camera_EntityData {
public:
    void Update(const Asura_Vector_3 &);
    // match: 0x01219900
    void ReduceCurrentStrength(float fReduceStrength)
    {
        m_fCurrentStrength -= fReduceStrength;
        if (m_fCurrentStrength < 0.0f) {
            m_fCurrentStrength = 0.0f;
        }
    }
    // match: 0x01219980
    float GetCurrentStrength() { return m_fCurrentStrength; }
    // match: 0x01219560
    void SetGuid(unsigned int uGuid) { m_uGuid = uGuid; }
    // match: 0x012199C0
    unsigned int GetGuid() { return m_uGuid; }
    // match: 0x01219300
    void SetPriority(unsigned int uPriority) { m_uPriority = uPriority; }
    bool ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
    // match: 0x01219A00
    bool IsKeepingAlive() { return m_bKeepAlive; }
    // match: 0x01219A40
    static int CompareEntityDataPriority(Asura_EffectVolume_Camera_EntityData *const &pxLED, Asura_EffectVolume_Camera_EntityData *const &pxRED) { return pxLED->m_uPriority - pxRED->m_uPriority; }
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
