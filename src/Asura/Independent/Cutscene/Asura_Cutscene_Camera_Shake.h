#pragma once

class Asura_Chunk_Stream;
class Asura_Matrix_3x3;

// pdbx: 0x14690, 28 bytes
class Asura_Cutscene_Camera_Shake {
public:
    enum {
        CHUNK_VERSION = 2,
    };
    Asura_Cutscene_Camera_Shake();
    Asura_Cutscene_Camera_Shake &operator=(const Asura_Cutscene_Camera_Shake &xFrom);
    void CopyFrom(const Asura_Cutscene_Camera_Shake &xFrom);
    void Lerp(const Asura_Cutscene_Camera_Shake &xInput1, const Asura_Cutscene_Camera_Shake &xInput2, float fLambda);
    void ApplyShake(float fTime, float fSpeed, Asura_Matrix_3x3 &xOrientation) const;
    void SaveToChunk(char *&pcChunkBuffer) const;
    void LoadFromChunk(int iFileHandle);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    float GetFrequency() const;
    float GetPitch() const;
    float GetYaw() const;
    // match: 0x00D2CD80
    ~Asura_Cutscene_Camera_Shake() {}
    float GetRoll() const;
    float GetSpeedScale() const;
    float GetMinScale() const;
    void SetFrequency(float);
    void SetPitch(float);
    void SetYaw(float);
    void SetRoll(float);
    void SetSpeedScale(float);
    void SetMinScale(float);






    // match: 0x00D39C60
    // Asura_Cutscene_Camera_Shake::IsEnabled
    bool IsEnabled() const { return static_cast<bool>(m_bEnabled); }
    void SetEnabled(bool);
protected:
    /* 0x0000 */ float m_fFrequency;
    /* 0x0004 */ float m_fPitch;
    /* 0x0008 */ float m_fYaw;
    /* 0x000C */ float m_fRoll;
    /* 0x0010 */ float m_fSpeedScale;
    /* 0x0014 */ float m_fMinScale;
    union {
        /* 0x0018 */ unsigned int m_uFlags;
        /* 0x0018:0 */ unsigned int m_bEnabled : 1;
    };
public:
};
